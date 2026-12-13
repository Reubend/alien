// [Alien pure view (ts) | 66 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Encode a 3-register ARMv8 instruction word `(base | rm<<16 | rn<<5 | rd)` as `(raw-u32 w)`. */
// local
function xaR4aR3(base: unknown, rd: unknown, rn: unknown, rm: unknown): unknown {
  return [sym("raw-u32"), (base | (al_wrap((rm << 16n)) | (al_wrap((rn << 5n)) | rd)))];
}

/** Encode a 2-register ARMv8 instruction word `(base | rn<<5 | rd)` as `(raw-u32 w)`. */
// local
function xaR4aR2(base: unknown, rd: unknown, rn: unknown): unknown {
  return [sym("raw-u32"), (base | (al_wrap((rn << 5n)) | rd))];
}

/** Emit one NEON 16B/iter byte-op loop onto reversed accumulator `acc` (x1=dst, x2=a, x3=b, x4=cnt16). */
// local
function xaR4aByteOpArm(acc: unknown, lhead: unknown, ins: unknown, ldone: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), lhead], __th_1);
  const __th_3 = cons(xaR4aR2(1019282432n, 0n, 2n), __th_2);
  const __th_4 = cons(xaR4aR2(1019282432n, 1n, 3n), __th_3);
  const __th_5 = cons(ins, __th_4);
  const __th_6 = cons(xaR4aR2(1015088128n, 0n, 1n), __th_5);
  const __th_7 = cons([sym("sub-i"), 4n, 4n, 16n], __th_6);
  const __th_8 = cons([sym("cbnz"), 4n, lhead], __th_7);
  return cons([sym("b"), ldone], __th_8);
}

/** Emit `rt_r4_byte_op_hw(x0=op, x1=dst, x2=a, x3=b, x4=cnt16, x5=mode) -> x0=0`. */
// local
function xaR4aByteOpIr(lbl: unknown): unknown {
  const a0 = (() => {
    const __th_1 = [[sym("lbl"), lbl]];
    const __th_2 = cons([sym("cmp-i"), 0n, 0n], __th_1);
    const __th_3 = cons([sym("bcond"), "eq", ".Lr4b_0"], __th_2);
    const __th_4 = cons([sym("cmp-i"), 0n, 1n], __th_3);
    const __th_5 = cons([sym("bcond"), "eq", ".Lr4b_1"], __th_4);
    const __th_6 = cons([sym("cmp-i"), 0n, 2n], __th_5);
    const __th_7 = cons([sym("bcond"), "eq", ".Lr4b_2"], __th_6);
    const __th_8 = cons([sym("cmp-i"), 0n, 3n], __th_7);
    const __th_9 = cons([sym("bcond"), "eq", ".Lr4b_3"], __th_8);
    const __th_10 = cons([sym("cmp-i"), 0n, 4n], __th_9);
    const __th_11 = cons([sym("bcond"), "eq", ".Lr4b_4"], __th_10);
    return cons([sym("b"), ".Lr4b_5"], __th_11);
  })();
  const a1 = xaR4aByteOpArm(a0, ".Lr4b_0", [sym("v-add"), sym("b16"), 0n, 0n, 1n], ".Lr4b_done");
  const a2 = xaR4aByteOpArm(a1, ".Lr4b_1", [sym("v-sub"), sym("b16"), 0n, 0n, 1n], ".Lr4b_done");
  const a3 = xaR4aByteOpArm(a2, ".Lr4b_2", xaR4aR3(1847591936n, 0n, 0n, 1n), ".Lr4b_done");
  const a4 = xaR4aByteOpArm(a3, ".Lr4b_3", xaR4aR3(1847620608n, 0n, 0n, 1n), ".Lr4b_done");
  const a5 = xaR4aByteOpArm(a4, ".Lr4b_4", xaR4aR3(1847618560n, 0n, 0n, 1n), ".Lr4b_done");
  const a6 = xaR4aByteOpArm(a5, ".Lr4b_5", xaR4aR3(1847616512n, 0n, 0n, 1n), ".Lr4b_done");
  return reverse(
    (() => {
      const __th_1 = a6;
      const __th_2 = cons([sym("lbl"), ".Lr4b_done"], __th_1);
      const __th_3 = cons([sym("movz"), 0n, 0n, 0n], __th_2);
      const __th_4 = cons([sym("str-x"), 31n, 28n, 224n], __th_3);
      return cons([sym("ret")], __th_4);
    })()
  );
}

/**
 * Emit `rt_r4_swizzle4_hw(x0=dst, x1=src, x2=perm, x3=cnt_px4, x4=mode) -> x0=0`.
 * Builds 16B TBL index mask (`[sp..sp+15]`) and OR-0xff mask (`[sp+16..sp+31]`), then runs NEON 4 px/iter.
 */
// local
function xaR4aSwizzle4Ir(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("sub-i"), 31n, 31n, 32n], __th_1);
      const __th_3 = cons([sym("add-i"), 17n, 31n, 0n], __th_2);
      const __th_4 = cons([sym("movz"), 5n, 0n, 0n], __th_3);
      const __th_5 = cons([sym("lbl"), ".Lr4sw_m"], __th_4);
      const __th_6 = cons([sym("ubfm"), 6n, 5n, 0n, 1n], __th_5);
      const __th_7 = cons([sym("add-r"), 7n, 6n, 6n], __th_6);
      const __th_8 = cons([sym("add-r"), 7n, 7n, 6n], __th_7);
      const __th_9 = cons([sym("lsrv"), 8n, 2n, 7n], __th_8);
      const __th_10 = cons([sym("ubfm"), 8n, 8n, 0n, 2n], __th_9);
      const __th_11 = cons([sym("ubfm"), 9n, 5n, 2n, 63n], __th_10);
      const __th_12 = cons([sym("ubfm"), 9n, 9n, 62n, 61n], __th_11);
      const __th_13 = cons([sym("cmp-i"), 8n, 4n], __th_12);
      const __th_14 = cons([sym("bcond"), "ge", ".Lr4sw_c"], __th_13);
      const __th_15 = cons([sym("add-r"), 8n, 8n, 9n], __th_14);
      const __th_16 = cons([sym("add-r"), 10n, 17n, 5n], __th_15);
      const __th_17 = cons([sym("str-b"), 8n, 10n, 0n], __th_16);
      const __th_18 = cons([sym("str-b"), 31n, 10n, 16n], __th_17);
      const __th_19 = cons([sym("b"), ".Lr4sw_n"], __th_18);
      const __th_20 = cons([sym("lbl"), ".Lr4sw_c"], __th_19);
      const __th_21 = cons([sym("movz"), 11n, 255n, 0n], __th_20);
      const __th_22 = cons([sym("add-r"), 10n, 17n, 5n], __th_21);
      const __th_23 = cons([sym("str-b"), 11n, 10n, 0n], __th_22);
      const __th_24 = cons([sym("cmp-i"), 8n, 5n], __th_23);
      const __th_25 = cons([sym("bcond"), "eq", ".Lr4sw_ff"], __th_24);
      const __th_26 = cons([sym("str-b"), 31n, 10n, 16n], __th_25);
      const __th_27 = cons([sym("b"), ".Lr4sw_n"], __th_26);
      const __th_28 = cons([sym("lbl"), ".Lr4sw_ff"], __th_27);
      const __th_29 = cons([sym("str-b"), 11n, 10n, 16n], __th_28);
      const __th_30 = cons([sym("lbl"), ".Lr4sw_n"], __th_29);
      const __th_31 = cons([sym("add-i"), 5n, 5n, 1n], __th_30);
      const __th_32 = cons([sym("cmp-i"), 5n, 16n], __th_31);
      const __th_33 = cons([sym("bcond"), "lo", ".Lr4sw_m"], __th_32);
      const __th_34 = cons([sym("ldr-q"), 1n, 31n, 0n], __th_33);
      const __th_35 = cons([sym("ldr-q"), 2n, 31n, 16n], __th_34);
      const __th_36 = cons([sym("lbl"), ".Lr4sw_lp"], __th_35);
      const __th_37 = cons(xaR4aR2(1019282432n, 0n, 1n), __th_36);
      const __th_38 = cons(xaR4aR3(1308622848n, 0n, 0n, 1n), __th_37);
      const __th_39 = cons([sym("v-orr"), sym("b16"), 0n, 0n, 2n], __th_38);
      const __th_40 = cons(xaR4aR2(1015088128n, 0n, 0n), __th_39);
      const __th_41 = cons([sym("sub-i"), 3n, 3n, 4n], __th_40);
      const __th_42 = cons([sym("cbnz"), 3n, ".Lr4sw_lp"], __th_41);
      const __th_43 = cons([sym("add-i"), 31n, 31n, 32n], __th_42);
      const __th_44 = cons([sym("movz"), 0n, 0n, 0n], __th_43);
      const __th_45 = cons([sym("str-x"), 31n, 28n, 224n], __th_44);
      return cons([sym("ret")], __th_45);
    })()
  );
}

/**
 * Emit `rt_r4_deinterleave_hw(x0=dst, x1=dstr, x2=src, x3=ch, x4=cnt16, x5=mode) -> x0=0`.
 * Native ARMv8 NEON `ld2`/`ld3`/`ld4` 16 pixels/iter.
 */
// local
function xaR4aDeinterleaveIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("add-r"), 6n, 0n, 1n], __th_1);
      const __th_3 = cons([sym("add-r"), 7n, 6n, 1n], __th_2);
      const __th_4 = cons([sym("add-r"), 8n, 7n, 1n], __th_3);
      const __th_5 = cons([sym("cmp-i"), 3n, 2n], __th_4);
      const __th_6 = cons([sym("bcond"), "eq", ".Lr4d_2"], __th_5);
      const __th_7 = cons([sym("cmp-i"), 3n, 3n], __th_6);
      const __th_8 = cons([sym("bcond"), "eq", ".Lr4d_3"], __th_7);
      const __th_9 = cons([sym("lbl"), ".Lr4d_4"], __th_8);
      const __th_10 = cons(xaR4aR2(1289682944n, 0n, 2n), __th_9);
      const __th_11 = cons(xaR4aR2(1015088128n, 0n, 0n), __th_10);
      const __th_12 = cons(xaR4aR2(1015088128n, 1n, 6n), __th_11);
      const __th_13 = cons(xaR4aR2(1015088128n, 2n, 7n), __th_12);
      const __th_14 = cons(xaR4aR2(1015088128n, 3n, 8n), __th_13);
      const __th_15 = cons([sym("sub-i"), 4n, 4n, 16n], __th_14);
      const __th_16 = cons([sym("cbnz"), 4n, ".Lr4d_4"], __th_15);
      const __th_17 = cons([sym("b"), ".Lr4d_ok"], __th_16);
      const __th_18 = cons([sym("lbl"), ".Lr4d_2"], __th_17);
      const __th_19 = cons(xaR4aR2(1289715712n, 0n, 2n), __th_18);
      const __th_20 = cons(xaR4aR2(1015088128n, 0n, 0n), __th_19);
      const __th_21 = cons(xaR4aR2(1015088128n, 1n, 6n), __th_20);
      const __th_22 = cons([sym("sub-i"), 4n, 4n, 16n], __th_21);
      const __th_23 = cons([sym("cbnz"), 4n, ".Lr4d_2"], __th_22);
      const __th_24 = cons([sym("b"), ".Lr4d_ok"], __th_23);
      const __th_25 = cons([sym("lbl"), ".Lr4d_3"], __th_24);
      const __th_26 = cons(xaR4aR2(1289699328n, 0n, 2n), __th_25);
      const __th_27 = cons(xaR4aR2(1015088128n, 0n, 0n), __th_26);
      const __th_28 = cons(xaR4aR2(1015088128n, 1n, 6n), __th_27);
      const __th_29 = cons(xaR4aR2(1015088128n, 2n, 7n), __th_28);
      const __th_30 = cons([sym("sub-i"), 4n, 4n, 16n], __th_29);
      const __th_31 = cons([sym("cbnz"), 4n, ".Lr4d_3"], __th_30);
      const __th_32 = cons([sym("lbl"), ".Lr4d_ok"], __th_31);
      const __th_33 = cons([sym("movz"), 0n, 0n, 0n], __th_32);
      const __th_34 = cons([sym("str-x"), 31n, 28n, 224n], __th_33);
      return cons([sym("ret")], __th_34);
    })()
  );
}

/**
 * Emit `rt_r4_interleave_hw(x0=dst, x1=src, x2=sstr, x3=ch, x4=cnt16, x5=mode) -> x0=0`.
 * Native ARMv8 NEON `st2`/`st3`/`st4` 16 pixels/iter.
 */
// local
function xaR4aInterleaveIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("add-r"), 6n, 1n, 2n], __th_1);
      const __th_3 = cons([sym("add-r"), 7n, 6n, 2n], __th_2);
      const __th_4 = cons([sym("add-r"), 8n, 7n, 2n], __th_3);
      const __th_5 = cons([sym("cmp-i"), 3n, 2n], __th_4);
      const __th_6 = cons([sym("bcond"), "eq", ".Lr4i_2"], __th_5);
      const __th_7 = cons([sym("cmp-i"), 3n, 3n], __th_6);
      const __th_8 = cons([sym("bcond"), "eq", ".Lr4i_3"], __th_7);
      const __th_9 = cons([sym("lbl"), ".Lr4i_4"], __th_8);
      const __th_10 = cons(xaR4aR2(1019282432n, 0n, 1n), __th_9);
      const __th_11 = cons(xaR4aR2(1019282432n, 1n, 6n), __th_10);
      const __th_12 = cons(xaR4aR2(1019282432n, 2n, 7n), __th_11);
      const __th_13 = cons(xaR4aR2(1019282432n, 3n, 8n), __th_12);
      const __th_14 = cons(xaR4aR2(1285488640n, 0n, 0n), __th_13);
      const __th_15 = cons([sym("sub-i"), 4n, 4n, 16n], __th_14);
      const __th_16 = cons([sym("cbnz"), 4n, ".Lr4i_4"], __th_15);
      const __th_17 = cons([sym("b"), ".Lr4i_ok"], __th_16);
      const __th_18 = cons([sym("lbl"), ".Lr4i_2"], __th_17);
      const __th_19 = cons(xaR4aR2(1019282432n, 0n, 1n), __th_18);
      const __th_20 = cons(xaR4aR2(1019282432n, 1n, 6n), __th_19);
      const __th_21 = cons(xaR4aR2(1285521408n, 0n, 0n), __th_20);
      const __th_22 = cons([sym("sub-i"), 4n, 4n, 16n], __th_21);
      const __th_23 = cons([sym("cbnz"), 4n, ".Lr4i_2"], __th_22);
      const __th_24 = cons([sym("b"), ".Lr4i_ok"], __th_23);
      const __th_25 = cons([sym("lbl"), ".Lr4i_3"], __th_24);
      const __th_26 = cons(xaR4aR2(1019282432n, 0n, 1n), __th_25);
      const __th_27 = cons(xaR4aR2(1019282432n, 1n, 6n), __th_26);
      const __th_28 = cons(xaR4aR2(1019282432n, 2n, 7n), __th_27);
      const __th_29 = cons(xaR4aR2(1285505024n, 0n, 0n), __th_28);
      const __th_30 = cons([sym("sub-i"), 4n, 4n, 16n], __th_29);
      const __th_31 = cons([sym("cbnz"), 4n, ".Lr4i_3"], __th_30);
      const __th_32 = cons([sym("lbl"), ".Lr4i_ok"], __th_31);
      const __th_33 = cons([sym("movz"), 0n, 0n, 0n], __th_32);
      const __th_34 = cons([sym("str-x"), 31n, 28n, 224n], __th_33);
      return cons([sym("ret")], __th_34);
    })()
  );
}

/** Emit NEON lane-loader for `rt_r4_macc_u8_hw`: loads 16 u8s from `[x9]` with stride `x10` into `v16`. */
// local
function xaR4aMaccLoad(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("cmp-i"), 10n, 1n], __th_1);
  const __th_3 = cons([sym("bcond"), "eq", ".Lr4m_s1"], __th_2);
  const __th_4 = cons([sym("add-i"), 11n, 10n, 4n], __th_3);
  const __th_5 = cons([sym("cbz"), 11n, ".Lr4m_sm4"], __th_4);
  const __th_6 = cons([sym("add-i"), 11n, 10n, 2n], __th_5);
  const __th_7 = cons([sym("cbz"), 11n, ".Lr4m_sm2"], __th_6);
  const __th_8 = cons([sym("cmp-i"), 10n, 0n], __th_7);
  const __th_9 = cons([sym("bcond"), "eq", ".Lr4m_s0"], __th_8);
  const __th_10 = cons([sym("cmp-i"), 10n, 2n], __th_9);
  const __th_11 = cons([sym("bcond"), "eq", ".Lr4m_s2"], __th_10);
  const __th_12 = cons([sym("cmp-i"), 10n, 3n], __th_11);
  const __th_13 = cons([sym("bcond"), "eq", ".Lr4m_s3"], __th_12);
  const __th_14 = cons(xaR4aR2(1289682944n, 16n, 9n), __th_13);
  const __th_15 = cons([sym("b"), ".Lr4m_ld"], __th_14);
  const __th_16 = cons([sym("lbl"), ".Lr4m_s1"], __th_15);
  const __th_17 = cons(xaR4aR2(1019282432n, 16n, 9n), __th_16);
  const __th_18 = cons([sym("b"), ".Lr4m_ld"], __th_17);
  const __th_19 = cons([sym("lbl"), ".Lr4m_sm4"], __th_18);
  const __th_20 = cons(xaR4aR2(1019282432n, 16n, 9n), __th_19);
  const __th_21 = cons(xaR4aR3(1308622848n, 16n, 16n, 7n), __th_20);
  const __th_22 = cons([sym("b"), ".Lr4m_ld"], __th_21);
  const __th_23 = cons([sym("lbl"), ".Lr4m_sm2"], __th_22);
  const __th_24 = cons(xaR4aR2(4232086528n, 16n, 9n), __th_23);
  const __th_25 = cons(xaR4aR3(1308637184n, 16n, 16n, 16n), __th_24);
  const __th_26 = cons([sym("b"), ".Lr4m_ld"], __th_25);
  const __th_27 = cons([sym("lbl"), ".Lr4m_s0"], __th_26);
  const __th_28 = cons([sym("ldr-b"), 11n, 9n, 0n], __th_27);
  const __th_29 = cons(xaR4aR2(1308691456n, 16n, 11n), __th_28);
  const __th_30 = cons([sym("b"), ".Lr4m_ld"], __th_29);
  const __th_31 = cons([sym("lbl"), ".Lr4m_s2"], __th_30);
  const __th_32 = cons(xaR4aR2(1289715712n, 16n, 9n), __th_31);
  const __th_33 = cons([sym("b"), ".Lr4m_ld"], __th_32);
  const __th_34 = cons([sym("lbl"), ".Lr4m_s3"], __th_33);
  const __th_35 = cons(xaR4aR2(1289699328n, 16n, 9n), __th_34);
  return cons([sym("lbl"), ".Lr4m_ld"], __th_35);
}

/**
 * Emit `rt_r4_macc_u8_hw(x0=dst, x1=ptrs, x2=spec, x3=cnt16, x4=mode) -> x0=0`.
 * Unified 32-bit NEON `mla.4s` handling all |c_k| <= 65535 and all st_k in {0,1,2,3,4,-2,-4} at 16 B/iter.
 */
// local
function xaR4aMaccU8Ir(lbl: unknown): unknown {
  const a0 = xaBeA64EmitImm64Onto(
    6n,
    1012760212052510728n,
    xaBeA64EmitImm64Onto(
      5n,
      434038829347897344n,
      cons([sym("sub-i"), 31n, 31n, 48n], [[sym("lbl"), lbl]])
    )
  );
  const a1 = (() => {
    const __th_1 = a0;
    const __th_2 = cons([sym("add-i"), 17n, 31n, 0n], __th_1);
    const __th_3 = cons([sym("str-x"), 5n, 31n, 32n], __th_2);
    const __th_4 = cons([sym("str-x"), 6n, 31n, 40n], __th_3);
    const __th_5 = cons([sym("ldr-q"), 7n, 31n, 32n], __th_4);
    const __th_6 = cons([sym("ldr-x"), 5n, 1n, 0n], __th_5);
    const __th_7 = cons([sym("str-x"), 5n, 31n, 0n], __th_6);
    const __th_8 = cons([sym("ldr-x"), 5n, 1n, 8n], __th_7);
    const __th_9 = cons([sym("str-x"), 5n, 31n, 8n], __th_8);
    const __th_10 = cons([sym("ldr-x"), 5n, 1n, 16n], __th_9);
    const __th_11 = cons([sym("str-x"), 5n, 31n, 16n], __th_10);
    const __th_12 = cons([sym("ldr-x"), 5n, 1n, 24n], __th_11);
    const __th_13 = cons([sym("str-x"), 5n, 31n, 24n], __th_12);
    const __th_14 = cons([sym("ldr-x"), 5n, 2n, 80n], __th_13);
    const __th_15 = cons(xaR4aR2(1308888064n, 5n, 5n), __th_14);
    const __th_16 = cons([sym("ldr-x"), 6n, 2n, 88n], __th_15);
    const __th_17 = cons([sym("sub-r"), 6n, 31n, 6n], __th_16);
    const __th_18 = cons(xaR4aR2(1308888064n, 6n, 6n), __th_17);
    const __th_19 = cons([sym("ldr-x"), 12n, 2n, 0n], __th_18);
    const __th_20 = cons([sym("lbl"), ".Lr4m_out"], __th_19);
    const __th_21 = cons([sym("v-mov"), 0n, 5n], __th_20);
    const __th_22 = cons([sym("v-mov"), 1n, 5n], __th_21);
    const __th_23 = cons([sym("v-mov"), 2n, 5n], __th_22);
    const __th_24 = cons([sym("v-mov"), 3n, 5n], __th_23);
    const __th_25 = cons([sym("movz"), 8n, 0n, 0n], __th_24);
    const __th_26 = cons([sym("lbl"), ".Lr4m_in"], __th_25);
    const __th_27 = cons([sym("ubfm"), 13n, 8n, 61n, 60n], __th_26);
    const __th_28 = cons([sym("add-r"), 14n, 17n, 13n], __th_27);
    const __th_29 = cons([sym("ldr-x"), 9n, 14n, 0n], __th_28);
    const __th_30 = cons([sym("add-r"), 15n, 2n, 13n], __th_29);
    return cons([sym("ldr-x"), 10n, 15n, 48n], __th_30);
  })();
  const a2 = xaR4aMaccLoad(a1);
  return reverse(
    (() => {
      const __th_1 = a2;
      const __th_2 = cons([sym("str-x"), 9n, 14n, 0n], __th_1);
      const __th_3 = cons([sym("ldr-x"), 11n, 15n, 16n], __th_2);
      const __th_4 = cons(xaR4aR2(1308888064n, 4n, 11n), __th_3);
      const __th_5 = cons(xaR4aR2(789095424n, 21n, 16n), __th_4);
      const __th_6 = cons(xaR4aR2(1862837248n, 22n, 16n), __th_5);
      const __th_7 = cons(xaR4aR2(789619712n, 17n, 21n), __th_6);
      const __th_8 = cons([sym("v-mla"), sym("s4"), 0n, 17n, 4n], __th_7);
      const __th_9 = cons(xaR4aR2(1863361536n, 18n, 21n), __th_8);
      const __th_10 = cons([sym("v-mla"), sym("s4"), 1n, 18n, 4n], __th_9);
      const __th_11 = cons(xaR4aR2(789619712n, 19n, 22n), __th_10);
      const __th_12 = cons([sym("v-mla"), sym("s4"), 2n, 19n, 4n], __th_11);
      const __th_13 = cons(xaR4aR2(1863361536n, 20n, 22n), __th_12);
      const __th_14 = cons([sym("v-mla"), sym("s4"), 3n, 20n, 4n], __th_13);
      const __th_15 = cons([sym("add-i"), 8n, 8n, 1n], __th_14);
      const __th_16 = cons([sym("cmp-r"), 8n, 12n], __th_15);
      const __th_17 = cons([sym("bcond"), "lo", ".Lr4m_in"], __th_16);
      const __th_18 = cons(xaR4aR3(1319126016n, 0n, 0n, 6n), __th_17);
      const __th_19 = cons(xaR4aR3(1319126016n, 1n, 1n, 6n), __th_18);
      const __th_20 = cons(xaR4aR3(1319126016n, 2n, 2n, 6n), __th_19);
      const __th_21 = cons(xaR4aR3(1319126016n, 3n, 3n, 6n), __th_20);
      const __th_22 = cons(xaR4aR2(241256448n, 0n, 0n), __th_21);
      const __th_23 = cons(xaR4aR2(1314998272n, 0n, 1n), __th_22);
      const __th_24 = cons(xaR4aR2(241256448n, 2n, 2n), __th_23);
      const __th_25 = cons(xaR4aR2(1314998272n, 2n, 3n), __th_24);
      const __th_26 = cons(xaR4aR2(773924864n, 0n, 0n), __th_25);
      const __th_27 = cons(xaR4aR2(1847666688n, 0n, 2n), __th_26);
      const __th_28 = cons(xaR4aR2(1015088128n, 0n, 0n), __th_27);
      const __th_29 = cons([sym("sub-i"), 3n, 3n, 16n], __th_28);
      const __th_30 = cons([sym("cbnz"), 3n, ".Lr4m_out"], __th_29);
      const __th_31 = cons([sym("add-i"), 31n, 31n, 48n], __th_30);
      const __th_32 = cons([sym("movz"), 0n, 0n, 0n], __th_31);
      const __th_33 = cons([sym("str-x"), 31n, 28n, 224n], __th_32);
      return cons([sym("ret")], __th_33);
    })()
  );
}

/**
 * Emit `rt_r4_resample_h_hw(x0=dst16, x1=src, x2=tidx, x3=tw, x4=toff, x5=params) -> x0=0`.
 * NEON ch==4 horizontal resampler with exact 64-bit `smlal`/`smlal2` accumulators + deterministic clamp_i32.
 */
// local
function xaR4aResampleHIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("sub-i"), 31n, 31n, 32n], __th_1);
      const __th_3 = cons([sym("add-i"), 17n, 31n, 0n], __th_2);
      const __th_4 = cons([sym("ldr-x"), 6n, 5n, 0n], __th_3);
      const __th_5 = cons([sym("ldr-x"), 7n, 5n, 16n], __th_4);
      const __th_6 = cons([sym("ldr-x"), 8n, 5n, 24n], __th_5);
      const __th_7 = cons([sym("ldr-x"), 9n, 5n, 32n], __th_6);
      const __th_8 = cons([sym("movz"), 10n, 0n, 0n], __th_7);
      const __th_9 = cons([sym("lbl"), ".Lr4rh_d"], __th_8);
      const __th_10 = cons([sym("cmp-r"), 10n, 6n], __th_9);
      const __th_11 = cons([sym("bcond"), "hs", ".Lr4rh_ok"], __th_10);
      const __th_12 = cons([sym("ubfm"), 11n, 10n, 61n, 60n], __th_11);
      const __th_13 = cons([sym("add-r"), 11n, 4n, 11n], __th_12);
      const __th_14 = cons([sym("ldr-x"), 12n, 11n, 0n], __th_13);
      const __th_15 = cons([sym("ldr-x"), 13n, 11n, 8n], __th_14);
      const __th_16 = cons([sym("v-movi0"), 0n], __th_15);
      const __th_17 = cons([sym("v-movi0"), 1n], __th_16);
      const __th_18 = cons([sym("lbl"), ".Lr4rh_t"], __th_17);
      const __th_19 = cons([sym("cmp-r"), 12n, 13n], __th_18);
      const __th_20 = cons([sym("bcond"), "hs", ".Lr4rh_fin"], __th_19);
      const __th_21 = cons([sym("ubfm"), 14n, 12n, 61n, 60n], __th_20);
      const __th_22 = cons([sym("add-r"), 15n, 2n, 14n], __th_21);
      const __th_23 = cons([sym("ldr-x"), 15n, 15n, 0n], __th_22);
      const __th_24 = cons([sym("ubfm"), 15n, 15n, 62n, 61n], __th_23);
      const __th_25 = cons([sym("add-r"), 15n, 1n, 15n], __th_24);
      const __th_26 = cons(xaR4aR2(3175088128n, 2n, 15n), __th_25);
      const __th_27 = cons(xaR4aR2(789095424n, 2n, 2n), __th_26);
      const __th_28 = cons(xaR4aR2(789619712n, 2n, 2n), __th_27);
      const __th_29 = cons([sym("add-r"), 15n, 3n, 14n], __th_28);
      const __th_30 = cons([sym("ldr-x"), 15n, 15n, 0n], __th_29);
      const __th_31 = cons(xaR4aR2(1308888064n, 3n, 15n), __th_30);
      const __th_32 = cons(xaR4aR3(245399552n, 0n, 2n, 3n), __th_31);
      const __th_33 = cons(xaR4aR3(1319141376n, 1n, 2n, 3n), __th_32);
      const __th_34 = cons([sym("add-i"), 12n, 12n, 1n], __th_33);
      const __th_35 = cons([sym("b"), ".Lr4rh_t"], __th_34);
      const __th_36 = cons([sym("lbl"), ".Lr4rh_fin"], __th_35);
      const __th_37 = cons([sym("str-q"), 0n, 31n, 0n], __th_36);
      const __th_38 = cons([sym("str-q"), 1n, 31n, 16n], __th_37);
      const __th_39 = cons([sym("movz"), 12n, 0n, 0n], __th_38);
      const __th_40 = cons([sym("lbl"), ".Lr4rh_c"], __th_39);
      const __th_41 = cons([sym("ubfm"), 14n, 12n, 61n, 60n], __th_40);
      const __th_42 = cons([sym("add-r"), 14n, 17n, 14n], __th_41);
      const __th_43 = cons([sym("ldr-x"), 15n, 14n, 0n], __th_42);
      const __th_44 = cons([sym("cbnz"), 7n, ".Lr4rh_div"], __th_43);
      const __th_45 = cons([sym("add-r"), 15n, 15n, 8n], __th_44);
      const __th_46 = cons([sym("asrv"), 15n, 15n, 9n], __th_45);
      const __th_47 = cons([sym("b"), ".Lr4rh_cl"], __th_46);
      const __th_48 = cons([sym("lbl"), ".Lr4rh_div"], __th_47);
      const __th_49 = cons([sym("ubfm"), 15n, 15n, 56n, 55n], __th_48);
      const __th_50 = cons([sym("add-r"), 15n, 15n, 8n], __th_49);
      const __th_51 = cons([sym("udiv"), 15n, 15n, 9n], __th_50);
      const __th_52 = cons([sym("lbl"), ".Lr4rh_cl"], __th_51);
      const __th_53 = cons([sym("movn"), 16n, 0n, 0n], __th_52);
      const __th_54 = cons([sym("ubfm"), 16n, 16n, 33n, 32n], __th_53);
      const __th_55 = cons([sym("cmp-r"), 15n, 16n], __th_54);
      const __th_56 = cons([sym("bcond"), "ge", ".Lr4rh_hi"], __th_55);
      const __th_57 = cons([sym("mov-rr"), 15n, 16n], __th_56);
      const __th_58 = cons([sym("lbl"), ".Lr4rh_hi"], __th_57);
      const __th_59 = cons([sym("movz"), 16n, 32767n, 1n], __th_58);
      const __th_60 = cons([sym("movk"), 16n, 65535n, 0n], __th_59);
      const __th_61 = cons([sym("cmp-r"), 15n, 16n], __th_60);
      const __th_62 = cons([sym("bcond"), "le", ".Lr4rh_st"], __th_61);
      const __th_63 = cons([sym("mov-rr"), 15n, 16n], __th_62);
      const __th_64 = cons([sym("lbl"), ".Lr4rh_st"], __th_63);
      const __th_65 = cons([sym("ubfm"), 14n, 10n, 62n, 61n], __th_64);
      const __th_66 = cons([sym("add-r"), 14n, 14n, 12n], __th_65);
      const __th_67 = cons([sym("ubfm"), 14n, 14n, 62n, 61n], __th_66);
      const __th_68 = cons([sym("add-r"), 14n, 0n, 14n], __th_67);
      const __th_69 = cons([sym("str-w"), 15n, 14n, 0n], __th_68);
      const __th_70 = cons([sym("add-i"), 12n, 12n, 1n], __th_69);
      const __th_71 = cons([sym("cmp-i"), 12n, 4n], __th_70);
      const __th_72 = cons([sym("bcond"), "lo", ".Lr4rh_c"], __th_71);
      const __th_73 = cons([sym("add-i"), 10n, 10n, 1n], __th_72);
      const __th_74 = cons([sym("b"), ".Lr4rh_d"], __th_73);
      const __th_75 = cons([sym("lbl"), ".Lr4rh_ok"], __th_74);
      const __th_76 = cons([sym("add-i"), 31n, 31n, 32n], __th_75);
      const __th_77 = cons([sym("movz"), 0n, 0n, 0n], __th_76);
      const __th_78 = cons([sym("str-x"), 31n, 28n, 224n], __th_77);
      return cons([sym("ret")], __th_78);
    })()
  );
}

/**
 * Emit `rt_r4_resample_v16_hw(x0=dst, x1=hbuf, x2=hstr, x3=tidx, x4=tw, x5=desc) -> x0=0`.
 * NEON vertical resampler with exact 64-bit `smlal`/`smlal2` accumulators for all i32 hbuf values.
 */
// local
function xaR4aResampleV16Ir(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("sub-i"), 31n, 31n, 32n], __th_1);
      const __th_3 = cons([sym("add-i"), 17n, 31n, 0n], __th_2);
      const __th_4 = cons([sym("ldr-x"), 6n, 5n, 8n], __th_3);
      const __th_5 = cons([sym("ldr-x"), 7n, 5n, 32n], __th_4);
      const __th_6 = cons([sym("ldr-x"), 8n, 5n, 40n], __th_5);
      const __th_7 = cons([sym("ldr-x"), 9n, 5n, 48n], __th_6);
      const __th_8 = cons([sym("ldr-x"), 10n, 5n, 56n], __th_7);
      const __th_9 = cons([sym("movz"), 11n, 0n, 0n], __th_8);
      const __th_10 = cons([sym("lbl"), ".Lr4rv_k"], __th_9);
      const __th_11 = cons([sym("cmp-r"), 11n, 6n], __th_10);
      const __th_12 = cons([sym("bcond"), "hs", ".Lr4rv_ok"], __th_11);
      const __th_13 = cons([sym("ldr-x"), 12n, 5n, 16n], __th_12);
      const __th_14 = cons([sym("ldr-x"), 13n, 5n, 24n], __th_13);
      const __th_15 = cons([sym("v-movi0"), 0n], __th_14);
      const __th_16 = cons([sym("v-movi0"), 1n], __th_15);
      const __th_17 = cons([sym("lbl"), ".Lr4rv_t"], __th_16);
      const __th_18 = cons([sym("cmp-r"), 12n, 13n], __th_17);
      const __th_19 = cons([sym("bcond"), "hs", ".Lr4rv_fin"], __th_18);
      const __th_20 = cons([sym("ubfm"), 14n, 12n, 61n, 60n], __th_19);
      const __th_21 = cons([sym("add-r"), 15n, 3n, 14n], __th_20);
      const __th_22 = cons([sym("ldr-x"), 15n, 15n, 0n], __th_21);
      const __th_23 = cons([sym("sub-r"), 15n, 15n, 7n], __th_22);
      const __th_24 = cons([sym("mul"), 15n, 15n, 2n], __th_23);
      const __th_25 = cons([sym("add-r"), 15n, 15n, 11n], __th_24);
      const __th_26 = cons([sym("ubfm"), 15n, 15n, 62n, 61n], __th_25);
      const __th_27 = cons([sym("add-r"), 15n, 1n, 15n], __th_26);
      const __th_28 = cons([sym("ldr-q"), 2n, 15n, 0n], __th_27);
      const __th_29 = cons([sym("add-r"), 15n, 4n, 14n], __th_28);
      const __th_30 = cons([sym("ldr-x"), 15n, 15n, 0n], __th_29);
      const __th_31 = cons(xaR4aR2(1308888064n, 3n, 15n), __th_30);
      const __th_32 = cons(xaR4aR3(245399552n, 0n, 2n, 3n), __th_31);
      const __th_33 = cons(xaR4aR3(1319141376n, 1n, 2n, 3n), __th_32);
      const __th_34 = cons([sym("add-i"), 12n, 12n, 1n], __th_33);
      const __th_35 = cons([sym("b"), ".Lr4rv_t"], __th_34);
      const __th_36 = cons([sym("lbl"), ".Lr4rv_fin"], __th_35);
      const __th_37 = cons([sym("str-q"), 0n, 31n, 0n], __th_36);
      const __th_38 = cons([sym("str-q"), 1n, 31n, 16n], __th_37);
      const __th_39 = cons([sym("movz"), 12n, 0n, 0n], __th_38);
      const __th_40 = cons([sym("lbl"), ".Lr4rv_c"], __th_39);
      const __th_41 = cons([sym("ubfm"), 14n, 12n, 61n, 60n], __th_40);
      const __th_42 = cons([sym("add-r"), 14n, 17n, 14n], __th_41);
      const __th_43 = cons([sym("ldr-x"), 15n, 14n, 0n], __th_42);
      const __th_44 = cons([sym("add-r"), 15n, 15n, 9n], __th_43);
      const __th_45 = cons([sym("cbnz"), 8n, ".Lr4rv_div"], __th_44);
      const __th_46 = cons([sym("asrv"), 15n, 15n, 10n], __th_45);
      const __th_47 = cons([sym("b"), ".Lr4rv_cl"], __th_46);
      const __th_48 = cons([sym("lbl"), ".Lr4rv_div"], __th_47);
      const __th_49 = cons([sym("cmp-i"), 15n, 0n], __th_48);
      const __th_50 = cons([sym("bcond"), "gt", ".Lr4rv_dp"], __th_49);
      const __th_51 = cons([sym("movz"), 15n, 0n, 0n], __th_50);
      const __th_52 = cons([sym("b"), ".Lr4rv_cl"], __th_51);
      const __th_53 = cons([sym("lbl"), ".Lr4rv_dp"], __th_52);
      const __th_54 = cons([sym("udiv"), 15n, 15n, 10n], __th_53);
      const __th_55 = cons([sym("lbl"), ".Lr4rv_cl"], __th_54);
      const __th_56 = cons([sym("cmp-i"), 15n, 0n], __th_55);
      const __th_57 = cons([sym("bcond"), "ge", ".Lr4rv_hi"], __th_56);
      const __th_58 = cons([sym("movz"), 15n, 0n, 0n], __th_57);
      const __th_59 = cons([sym("lbl"), ".Lr4rv_hi"], __th_58);
      const __th_60 = cons([sym("cmp-i"), 15n, 255n], __th_59);
      const __th_61 = cons([sym("bcond"), "le", ".Lr4rv_st"], __th_60);
      const __th_62 = cons([sym("movz"), 15n, 255n, 0n], __th_61);
      const __th_63 = cons([sym("lbl"), ".Lr4rv_st"], __th_62);
      const __th_64 = cons([sym("add-r"), 14n, 11n, 12n], __th_63);
      const __th_65 = cons([sym("add-r"), 14n, 0n, 14n], __th_64);
      const __th_66 = cons([sym("str-b"), 15n, 14n, 0n], __th_65);
      const __th_67 = cons([sym("add-i"), 12n, 12n, 1n], __th_66);
      const __th_68 = cons([sym("cmp-i"), 12n, 4n], __th_67);
      const __th_69 = cons([sym("bcond"), "lo", ".Lr4rv_c"], __th_68);
      const __th_70 = cons([sym("add-i"), 11n, 11n, 4n], __th_69);
      const __th_71 = cons([sym("b"), ".Lr4rv_k"], __th_70);
      const __th_72 = cons([sym("lbl"), ".Lr4rv_ok"], __th_71);
      const __th_73 = cons([sym("add-i"), 31n, 31n, 32n], __th_72);
      const __th_74 = cons([sym("movz"), 0n, 0n, 0n], __th_73);
      const __th_75 = cons([sym("str-x"), 31n, 28n, 224n], __th_74);
      return cons([sym("ret")], __th_75);
    })()
  );
}

/** Dispatch R4 hand-assembled AArch64 NEON `a64-media-hw` routines by name (returns nil if not an R4 leaf). */
export function xaA64R4MediaLeafIr(fname: unknown, lbl: unknown): unknown {
  if (al_equal(fname, "rt_r4_byte_op_hw")) {
    return xaR4aByteOpIr(lbl);
  } else if (al_equal(fname, "rt_r4_swizzle4_hw")) {
    return xaR4aSwizzle4Ir(lbl);
  } else if (al_equal(fname, "rt_r4_deinterleave_hw")) {
    return xaR4aDeinterleaveIr(lbl);
  } else if (al_equal(fname, "rt_r4_interleave_hw")) {
    return xaR4aInterleaveIr(lbl);
  } else if (al_equal(fname, "rt_r4_macc_u8_hw")) {
    return xaR4aMaccU8Ir(lbl);
  } else if (al_equal(fname, "rt_r4_resample_h_hw")) {
    return xaR4aResampleHIr(lbl);
  } else if (al_equal(fname, "rt_r4_resample_v16_hw")) {
    return xaR4aResampleV16Ir(lbl);
  } else {
    return xaA64R5MediaLeafIr(fname, lbl);
  }
}

/** Swap an ARMv8 relational condition code for operand-reversed `cmp b, a` (`nil` for non-relational `mi`/`pl`/`vs`/`vc`). */
export function xaBeA64SwapRelCc(cc: unknown): unknown {
  if ((al_equal(cc, "eq") || al_equal(cc, "e"))) {
    return "eq";
  } else if (al_equal(cc, "ne")) {
    return "ne";
  } else if ((al_equal(cc, "lt") || al_equal(cc, "l"))) {
    return "gt";
  } else if ((al_equal(cc, "gt") || al_equal(cc, "g"))) {
    return "lt";
  } else if (al_equal(cc, "le")) {
    return "ge";
  } else if (al_equal(cc, "ge")) {
    return "le";
  } else if ((al_equal(cc, "lo") || al_equal(cc, "cc") || al_equal(cc, "b"))) {
    return "hi";
  } else if ((al_equal(cc, "hi") || al_equal(cc, "a"))) {
    return "lo";
  } else if ((al_equal(cc, "ls") || al_equal(cc, "be"))) {
    return "hs";
  } else if ((al_equal(cc, "hs") || al_equal(cc, "cs") || al_equal(cc, "ae"))) {
    return "ls";
  } else {
    return null;
  }
}

/** Fold `(ubfm/sbfm d rn ...) + (cmp-r d other) + <single rel-CC consumer>` -> `(cmp-r-{lsl|lsr|asr} other rn k) + <swapped consumer>`. */
export function xaBeA64PpFoldShiftCmpL(ins: unknown, i1: unknown, tail_2: unknown, lblM: unknown, linM: unknown, flagM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  if (((tail_2 === null) || (flagM === null) || (!(al_eq(head(i1), sym("cmp-r")))))) {
    return null;
  } else {
    const d = nth(1n, ins);
    const rn = nth(2n, ins);
    const sk = xaBeA64PeepShiftKind(ins);
    if (((sk === null) ||
      (!(d < 31n)) ||
      (!(rn < 31n)) ||
      (!(al_equal(nth(1n, i1), d))) ||
      al_equal(nth(2n, i1), d) ||
      (!(nth(2n, i1) < 31n)))) {
      return null;
    } else {
      const other = nth(2n, i1);
      const i2 = head(tail_2);
      const tail2 = tail(tail_2);
      const op2 = head(i2);
      const cop = (() => {
        switch (head(sk)) {
          case sym("lsl"):
          {
            return sym("cmp-r-lsl");
          }
          case sym("lsr"):
          {
            return sym("cmp-r-lsr");
          }
          default:
          {
            return sym("cmp-r-asr");
          }
        }
      })();
      const ncmp = [cop, other, rn, tail(sk)];
      if (al_eq(op2, sym("bcond"))) {
        const scc = xaBeA64SwapRelCc(nth(1n, i2));
        const tgt = nth(2n, i2);
        if (((!(scc === null)) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail2, tgt, flagM)) &&
          al_truthy(xaBeA64PpDeadAtLblP(d, tgt, lblM, linM)) &&
          al_truthy(xaBeA64PpDeadAfterP(d, tail2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
          return cons([ncmp, [sym("bcond"), scc, tgt]], tail2);
        } else {
          return null;
        }
      } else if (al_eq(op2, sym("cset"))) {
        const scc = xaBeA64SwapRelCc(nth(2n, i2));
        if (((!(scc === null)) &&
          al_truthy(xaBeA64PeepFlagsDeadNextP(tail2, flagM, 16n)) &&
          (al_equal(nth(1n, i2), d) ||
            al_truthy(xaBeA64PpDeadAfterP(d, tail2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))))) {
          return cons([ncmp, [sym("cset"), nth(1n, i2), scc]], tail2);
        } else {
          return null;
        }
      } else if ((al_eq(op2, sym("csel")) ||
        al_eq(op2, sym("csinc")) ||
        al_eq(op2, sym("csinv")) ||
        al_eq(op2, sym("csneg")) ||
        al_eq(op2, sym("fcsel-d")))) {
        const scc = xaBeA64SwapRelCc(nth(4n, i2));
        const isFp = al_eq(op2, sym("fcsel-d"));
        const readsD = (al_bool((!al_truthy(isFp))) && (al_equal(nth(2n, i2), d) || al_equal(nth(3n, i2), d)));
        if (((!(scc === null)) &&
          (!al_truthy(readsD)) &&
          al_truthy(xaBeA64PeepFlagsDeadNextP(tail2, flagM, 16n)) &&
          (((!al_truthy(isFp)) && al_equal(nth(1n, i2), d)) ||
            al_truthy(xaBeA64PpDeadAfterP(d, tail2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))))) {
          return cons([ncmp, [op2, nth(1n, i2), nth(2n, i2), nth(3n, i2), scc]], tail2);
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** True when `mid` is a pure non-flag, non-store, non-branch op safe to hoist across `(shift/mul d r1 [r2])`. */
// local
function xaBeA64PpG1SinkMidP(mid: unknown, d: unknown, r1: unknown, r2: unknown): unknown {
  const op = head(mid);
  return (
    al_truthy((() => {
      switch (op) {
        case sym("movz"):
        case sym("movn"):
        case sym("mov-rr"):
        case sym("add-i"):
        case sym("sub-i"):
        case sym("add-i12"):
        case sym("sub-i12"):
        case sym("add-r"):
        case sym("sub-r"):
        case sym("and-r"):
        case sym("bic-r"):
        case sym("orr-r"):
        case sym("eor-r"):
        case sym("orn-r"):
        case sym("and-bm"):
        case sym("and-bm0"):
        case sym("orr-bm"):
        case sym("orr-bm0"):
        case sym("eor-bm"):
        case sym("eor-bm0"):
        case sym("ubfm"):
        case sym("sbfm"):
        case sym("neg-r"):
        case sym("mvn-r"):
        case sym("mul"):
        case sym("lslv"):
        case sym("lsrv"):
        case sym("asrv"):
        case sym("ror-i32"):
        case sym("ror-i64"):
        case sym("ldr-x"):
        case sym("ldur-x"):
        case sym("ldr-w"):
        case sym("ldur-w"):
        case sym("ldrsw-x"):
        case sym("ldursw-x"):
        case sym("ldr-h"):
        case sym("ldur-h"):
        case sym("ldrsh-x"):
        case sym("ldursh-x"):
        case sym("ldr-b"):
        case sym("ldur-b"):
        case sym("ldrsb-x"):
        case sym("ldursb-x"):
        case sym("ldr-d"):
        case sym("ldur-d"):
        case sym("ldr-s"):
        case sym("ldur-s"):
        case sym("ldr-q"):
        case sym("ldur-q"):
        case sym("ldr-rx"):
        case sym("ldr-rw"):
        case sym("ldrsw-rx"):
        case sym("ldr-rh"):
        case sym("ldrsh-rx"):
        case sym("ldr-rb"):
        case sym("ldrsb-rx"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())
      ? (() => {
        const ud = xaBeA64PeepLiveUd(mid, 0n, 0n, null);
        if ((ud === 536870911n)) {
          return null;
        } else {
          const u = (ud & 536870911n);
          const df = (ud >> 29n);
          return (
            al_bool(((u & al_wrap((1n << (d & 63n)))) === 0n)) &&
            (
              al_bool(((df & al_wrap((1n << (d & 63n)))) === 0n)) &&
              (
                al_bool(((df & al_wrap((1n << (r1 & 63n)))) === 0n)) &&
                (al_bool((r2 < 0n)) || al_bool(((df & al_wrap((1n << (r2 & 63n)))) === 0n)))
              )
            )
          );
        }
      })()
      : null
  );
}

/** Fold `(mul d ma mb)` + `(add-r/sub-r ...)` into 1-insn `(madd/msub ...)` when `d` is overwritten or dead. */
export function xaBeA64PpFoldMulOne(ins: unknown, i1: unknown, tail_2: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  if ((!(al_eq(head(ins), sym("mul")) &&
    (al_eq(head(i1), sym("add-r")) || al_eq(head(i1), sym("sub-r"))) &&
    (nth(1n, ins) < 31n) &&
    (nth(2n, ins) < 31n) &&
    (nth(3n, ins) < 31n) &&
    (nth(1n, i1) < 31n) &&
    (nth(2n, i1) < 31n) &&
    (nth(3n, i1) < 31n) &&
    (al_equal(nth(1n, i1), nth(1n, ins)) ||
      al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))))) {
    return null;
  } else {
    const d = nth(1n, ins);
    const ma = nth(2n, ins);
    const mb = nth(3n, ins);
    const dst = nth(1n, i1);
    const x = nth(2n, i1);
    const y = nth(3n, i1);
    if ((al_eq(head(i1), sym("add-r")) && (x === d) && (!(y === d)))) {
      return cons([sym("madd"), dst, ma, mb, y], tail_2);
    } else if ((al_eq(head(i1), sym("add-r")) && (y === d) && (!(x === d)))) {
      return cons([sym("madd"), dst, ma, mb, x], tail_2);
    } else if ((al_eq(head(i1), sym("sub-r")) && (y === d) && (!(x === d)))) {
      return cons([sym("msub"), dst, ma, mb, x], tail_2);
    } else {
      return null;
    }
  }
}

/** Fold `(mov-rr r s)` into register-offset load OR store `(ldr/str-r* rt rn rm sb)` when `r` is overwritten or dead. */
export function xaBeA64PpFoldMovMemrx(r: unknown, s: unknown, i1: unknown, tail_2: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  const op1 = head(i1);
  if (al_truthy((() => {
    switch (op1) {
      case sym("ldr-rx"):
      case sym("ldr-rw"):
      case sym("ldrsw-rx"):
      case sym("ldr-rh"):
      case sym("ldrsh-rx"):
      case sym("ldr-rb"):
      case sym("ldrsb-rx"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    const rt = nth(1n, i1);
    const rn = nth(2n, i1);
    const rm = nth(3n, i1);
    const sb = nth(4n, i1);
    if ((((rn === r) || (rm === r)) &&
      ((rt === r) ||
        al_truthy(xaBeA64PpDeadAfterP(r, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))))) {
      return cons([op1, rt, ((rn === r) ? s : rn), ((rm === r) ? s : rm), sb], tail_2);
    } else {
      return null;
    }
  } else if (al_truthy((() => {
    switch (op1) {
      case sym("str-rx"):
      case sym("str-rw"):
      case sym("str-rh"):
      case sym("str-rb"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    const rt = nth(1n, i1);
    const rn = nth(2n, i1);
    const rm = nth(3n, i1);
    const sb = nth(4n, i1);
    if ((((rt === r) || (rn === r) || (rm === r)) &&
      al_truthy(xaBeA64PpDeadAfterP(r, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
      return cons([op1, ((rt === r) ? s : rt), ((rn === r) ? s : rn), ((rm === r) ? s : rm), sb], tail_2);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Single-instruction Wave-2 extensions for `xa-be-a64-pp-ext-rule`: single-bit `and-bm + cbz/cbnz -> tbz/tbnz`,
 * all-width `movz 0 + str* -> str* xzr/wzr`, and `movz 0 + cmp-r/eor-bm`.
 */
export function xaBeA64PpExtRuleW2(ins: unknown, i1: unknown, tail_2: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  const op = head(ins);
  const op1 = head(i1);
  if ((al_eq(op, sym("and-bm")) &&
    al_equal(nth(4n, ins), 0n) &&
    (nth(1n, ins) < 31n) &&
    (nth(2n, ins) < 31n) &&
    (al_eq(op1, sym("cbz")) || al_eq(op1, sym("cbnz"))) &&
    al_equal(nth(1n, i1), nth(1n, ins)) &&
    al_truthy(xaBeA64PpDeadAtLblP(nth(1n, ins), nth(2n, i1), lblM, linM)) &&
    al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
    const bit = (al_wrap((64n - nth(3n, ins))) & 63n);
    return cons([(al_eq(op1, sym("cbnz")) ? sym("tbnz") : sym("tbz")), nth(2n, ins), bit, nth(2n, i1)], tail_2);
  } else if ((al_eq(op, sym("movz")) &&
    al_equal(nth(2n, ins), 0n) &&
    al_equal(nth(3n, ins), 0n) &&
    (nth(1n, ins) < 29n) &&
    al_truthy((() => {
      switch (op1) {
        case sym("str-x"):
        case sym("stur-x"):
        case sym("str-w"):
        case sym("stur-w"):
        case sym("str-h"):
        case sym("stur-h"):
        case sym("str-b"):
        case sym("stur-b"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })()) &&
    al_equal(nth(1n, i1), nth(1n, ins)) &&
    (!(al_equal(nth(2n, i1), nth(1n, ins)))) &&
    al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
    return cons([op1, 31n, nth(2n, i1), nth(3n, i1)], tail_2);
  } else if ((al_eq(op, sym("movz")) &&
    al_equal(nth(2n, ins), 0n) &&
    al_equal(nth(3n, ins), 0n) &&
    (nth(1n, ins) < 29n) &&
    al_truthy((() => {
      switch (op1) {
        case sym("str-rx"):
        case sym("str-rw"):
        case sym("str-rh"):
        case sym("str-rb"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })()) &&
    al_equal(nth(1n, i1), nth(1n, ins)) &&
    (!(al_equal(nth(2n, i1), nth(1n, ins)))) &&
    (!(al_equal(nth(3n, i1), nth(1n, ins)))) &&
    al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
    return cons([op1, 31n, nth(2n, i1), nth(3n, i1), nth(4n, i1)], tail_2);
  } else if ((al_eq(op, sym("movz")) &&
    al_equal(nth(2n, ins), 0n) &&
    al_equal(nth(3n, ins), 0n) &&
    (nth(1n, ins) < 29n) &&
    al_eq(op1, sym("cmp-r")) &&
    al_equal(nth(2n, i1), nth(1n, ins)) &&
    (!(al_equal(nth(1n, i1), nth(1n, ins)))) &&
    (nth(1n, i1) < 31n) &&
    al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
    return cons([sym("cmp-i"), nth(1n, i1), 0n], tail_2);
  } else if ((al_eq(op, sym("movz")) &&
    al_equal(nth(2n, ins), 0n) &&
    al_equal(nth(3n, ins), 0n) &&
    (nth(1n, ins) < 29n) &&
    (al_eq(op1, sym("eor-bm")) || al_eq(op1, sym("eor-bm0"))) &&
    al_equal(nth(2n, i1), nth(1n, ins)) &&
    (nth(1n, i1) < 29n) &&
    (al_equal(nth(1n, i1), nth(1n, ins)) ||
      al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))))) {
    return cons(
      [
        (al_eq(op1, sym("eor-bm")) ? sym("orr-bm") : sym("orr-bm0")),
        nth(1n, i1),
        31n,
        nth(3n, i1),
        nth(4n, i1)
      ],
      tail_2
    );
  } else {
    return null;
  }
}

/** Fold `(cset c cc); <0..2 flag-preserving ops not touching c>; (add-r dst a b)` (where a or b == c) -> `<ops>; (csinc dst other other (inv cc))`. */
// local
function xaBeA64PpFoldCsetAdd(c: unknown, cc: unknown, xs: unknown, mids: unknown, rem: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const i0 = head(xs);
    const tail_2 = tail(xs);
    if ((al_eq(head(i0), sym("add-r")) &&
      (nth(1n, i0) < 31n) &&
      (nth(2n, i0) < 31n) &&
      (nth(3n, i0) < 31n) &&
      ((nth(2n, i0) === c) || (nth(3n, i0) === c)))) {
      const dst = nth(1n, i0);
      const a = nth(2n, i0);
      const b = nth(3n, i0);
      const other = (((b === c) && (!(a === c))) ? a : (((a === c) && (!(b === c))) ? b : -1n));
      if (((other >= 0n) &&
        ((dst === c) ||
          al_truthy(xaBeA64PpDeadAfterP(c, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))))) {
        return cons(xaAppendFast(reverse(mids), [[sym("csinc"), dst, other, other, xaBeA64InvertCc(cc)]]), tail_2);
      } else {
        return null;
      }
    } else if (((rem > 0n) && al_truthy(xaBeA64PpG1SinkMidP(i0, c, c, -1n)))) {
      return xaBeA64PpFoldCsetAdd(c, cc, tail_2, cons(i0, mids), al_wrap((rem - 1n)), lblM, linM, callUseM, singleRetP, rawMvP);
    } else {
      return null;
    }
  }
}

/**
 * Multi-instruction Wave-2 post-peephole fusions: left-operand shifted `cmp`, gap-1 `shift/mul/mov-rr`, and `cset..add -> csinc`.
 * Returns `(out-xs . tail)` (strictly shorter than consumed input) or nil.
 */
export function xaBeA64PpExtMulti(ins: unknown, r1: unknown, lblM: unknown, linM: unknown, flagM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  if ((r1 === null)) {
    return null;
  } else {
    const op = head(ins);
    const i1 = head(r1);
    const tail_2 = tail(r1);
    if ((al_eq(op, sym("cset")) && (nth(1n, ins) < 29n) && (xaBeA64CcCode(nth(2n, ins)) < 14n))) {
      return xaBeA64PpFoldCsetAdd(nth(1n, ins), nth(2n, ins), r1, null, 2n, lblM, linM, callUseM, singleRetP, rawMvP);
    } else if ((al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm")))) {
      const cl = xaBeA64PpFoldShiftCmpL(ins, i1, tail_2, lblM, linM, flagM, callUseM, singleRetP, rawMvP);
      if ((!(cl === null))) {
        return cl;
      } else if ((pairp(tail_2) &&
        (nth(1n, ins) < 29n) &&
        (nth(2n, ins) < 29n) &&
        (!(xaBeA64PeepShiftKind(ins) === null)) &&
        al_truthy(xaBeA64PpG1SinkMidP(i1, nth(1n, ins), nth(2n, ins), -1n)))) {
        const f1 = xaBeA64PpFoldShiftPub(ins, head(tail_2), tail(tail_2), lblM, linM, callUseM, singleRetP, rawMvP);
        if ((!(f1 === null))) {
          return cons([i1, head(f1)], tail(f1));
        } else {
          const f2 = xaBeA64PpFoldShiftCmpL(ins, head(tail_2), tail(tail_2), lblM, linM, flagM, callUseM, singleRetP, rawMvP);
          if ((!(f2 === null))) {
            return cons(cons(i1, head(f2)), tail(f2));
          } else {
            return null;
          }
        }
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("mul")) &&
      pairp(tail_2) &&
      (nth(1n, ins) < 29n) &&
      (nth(2n, ins) < 29n) &&
      (nth(3n, ins) < 29n) &&
      al_truthy(xaBeA64PpG1SinkMidP(i1, nth(1n, ins), nth(2n, ins), nth(3n, ins))))) {
      const fm = xaBeA64PpFoldMulOne(ins, head(tail_2), tail(tail_2), lblM, linM, callUseM, singleRetP, rawMvP);
      if ((!(fm === null))) {
        return cons([i1, head(fm)], tail(fm));
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("mov-rr")) &&
      pairp(tail_2) &&
      (nth(1n, ins) < 29n) &&
      (nth(2n, ins) < 29n) &&
      (!(nth(1n, ins) === nth(2n, ins))) &&
      al_truthy(xaBeA64PpG1SinkMidP(i1, nth(1n, ins), nth(2n, ins), -1n)))) {
      const fm = xaBeA64PpFoldMovMemrx(nth(1n, ins), nth(2n, ins), head(tail_2), tail(tail_2), lblM, linM, callUseM, singleRetP, rawMvP);
      if ((!(fm === null))) {
        return cons([i1, head(fm)], tail(fm));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Fast intra-block reverse/duplicate copy cleanup (`mov A, B; mov B, A` -> `mov A, B`, `mov A, A` -> drop). */
// local
function xaBeA64PpCleanRevMovLoop(xs: unknown, prevD: unknown, prevS: unknown, acc: unknown, chg: unknown): unknown {
  if ((xs === null)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const ins = head(xs);
    if ((al_eq(head(ins), sym("mov-rr")) && (nth(1n, ins) < 31n) && (nth(2n, ins) < 31n))) {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      if ((d === s)) {
        return xaBeA64PpCleanRevMovLoop(tail(xs), prevD, prevS, acc, true);
      } else if (((prevD >= 0n) && (((d === prevS) && (s === prevD)) || ((d === prevD) && (s === prevS))))) {
        return xaBeA64PpCleanRevMovLoop(tail(xs), prevD, prevS, acc, true);
      } else {
        return xaBeA64PpCleanRevMovLoop(tail(xs), d, s, cons(ins, acc), chg);
      }
    } else {
      return xaBeA64PpCleanRevMovLoop(tail(xs), -1n, -1n, cons(ins, acc), chg);
    }
  }
}

/** Clean trivial redundant/reverse `mov-rr` pairs exposed by frame-reload forwarding (returns `xs` eq-identical if unchanged). */
export function xaBeA64PpCleanRevMov(xs: unknown): unknown {
  const r = xaBeA64PpCleanRevMovLoop(xs, -1n, -1n, null, null);
  if ((r === null)) {
    return xs;
  } else {
    return r;
  }
}

/** Gap-1 `ldp` load pairing: `(ldr/ldur r0 b o0); mid; (ldr/ldur r2 b o2)` -> `(ldp-off rlo rhi b q); mid`, or nil. */
export function xaBeA64PpGap1Load(xs: unknown, fpOnly: unknown, safeMin: unknown): unknown {
  if ((!(pairp(xs) && pairp(tail(xs)) && pairp(tail(tail(xs)))))) {
    return null;
  } else {
    const i0 = nth(0n, xs);
    const i1 = nth(1n, xs);
    const i2 = nth(2n, xs);
    const tail_2 = tail(tail(tail(xs)));
    const m0 = xaBeA64PeepMemInfo(i0);
    const m2 = xaBeA64PeepMemInfo(i2);
    if ((!((!(m0 === null)) &&
      (!(m2 === null)) &&
      al_eq(nth(0n, m0), sym("x")) &&
      al_eq(nth(0n, m2), sym("x")) &&
      al_truthy(nth(1n, m0)) &&
      al_truthy(nth(1n, m2)) &&
      (nth(3n, m0) === nth(3n, m2))))) {
      return null;
    } else {
      const r0 = nth(2n, m0);
      const r2 = nth(2n, m2);
      const b = nth(3n, m0);
      const o0 = nth(4n, m0);
      const o2 = nth(4n, m2);
      const fwd = al_bool((o2 === al_wrap((o0 + 8n))));
      const rev = (al_bool((!al_truthy(fwd))) && al_bool((o0 === al_wrap((o2 + 8n)))));
      const lo = (al_truthy(fwd) ? o0 : o2);
      const okAl = (al_truthy((al_truthy(fwd) ? fwd : rev)) ? al_bool(((lo & 7n) === 0n)) : null);
      const q = (al_truthy(okAl) ? al_div(lo, 8n) : 999n);
      const midOk = (
        al_truthy(okAl)
          ? (
            (q >= -64n)
              ? (
                (q <= 63n)
                  ? (
                    ((!al_truthy(fpOnly)) || (b === 29n))
                      ? (
                        (!(r0 === r2))
                          ? (
                            (r0 < 29n)
                              ? (
                                (r2 < 29n)
                                  ? (
                                    (b < 30n)
                                      ? (
                                        (!(b === 16n))
                                          ? (
                                            (!(b === 17n))
                                              ? (
                                                (!(r0 === b))
                                                  ? (
                                                    (!(r2 === b))
                                                      ? al_or(
                                                        xaBeA64PeepPureRegMidP(i1),
                                                        () => (
                                                          (b === 29n)
                                                            ? (
                                                              (lo >= safeMin)
                                                                ? (
                                                                  (lo < -16n)
                                                                    ? (
                                                                      al_truthy((() => {
                                                                        switch (head(i1)) {
                                                                          case sym("str-x"):
                                                                          case sym("stur-x"):
                                                                          case sym("str-w"):
                                                                          case sym("stur-w"):
                                                                          case sym("str-h"):
                                                                          case sym("stur-h"):
                                                                          case sym("str-b"):
                                                                          case sym("stur-b"):
                                                                          {
                                                                            return true;
                                                                          }
                                                                          default:
                                                                          {
                                                                            return null;
                                                                          }
                                                                        }
                                                                      })())
                                                                        ? (
                                                                          al_bool((nth(2n, i1) < 29n)) &&
                                                                          (al_bool((!(nth(2n, i1) === 16n))) && al_bool((!(nth(2n, i1) === 17n))))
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
      if ((!al_truthy(midOk))) {
        return null;
      } else {
        const ud = xaBeA64PeepLiveUd(i1, 0n, 0n, null);
        if ((ud === 536870911n)) {
          return null;
        } else {
          const u = (ud & 536870911n);
          const df0 = (ud >> 29n);
          const df = (
            (al_eq(head(i1), sym("movk")) && (nth(1n, i1) < 29n))
              ? (df0 | al_wrap((1n << (nth(1n, i1) & 63n))))
              : df0
          );
          if ((((u & al_wrap((1n << (r2 & 63n)))) === 0n) &&
            ((df & al_wrap((1n << (r2 & 63n)))) === 0n) &&
            ((df & al_wrap((1n << (b & 63n)))) === 0n))) {
            const rlo = (al_truthy(fwd) ? r0 : r2);
            const rhi = (al_truthy(fwd) ? r2 : r0);
            return cons(tail_2, [[sym("ldp-off"), rlo, rhi, b, q], i1]);
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Scan up to `rem` straight-line prologue ops for an overwriting `(stur-x/str-x rNew 29 o1|o2)` after `(stp-off rA rB 29 q)`. */
// local
function xaBeA64DfpScan(xs: unknown, o1: unknown, o2: unknown, wmask: unknown, seen: unknown, rem: unknown, prev: unknown): unknown {
  if (((xs === null) || (rem <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) && al_equal(nth(2n, ins), 29n))) {
      const rv = nth(1n, ins);
      const off = nth(3n, ins);
      if ((!((off & 7n) === 0n))) {
        return null;
      } else if ((((off === o1) || (off === o2)) &&
        ((seen.get(off) ?? null) === null) &&
        (rv < 29n) &&
        (!(rv === 16n)) &&
        (!(rv === 17n)) &&
        ((wmask & al_wrap((1n << (rv & 63n)))) === 0n))) {
        return [off, rv, xaRevPrepend(prev, tail(xs))];
      } else {
        return xaBeA64DfpScan(tail(xs), o1, o2, wmask, mapPut(seen, off, true), al_wrap((rem - 1n)), cons(ins, prev));
      }
    } else if ((al_eq(op, sym("stp-off")) && al_equal(nth(3n, ins), 29n))) {
      const s1 = al_wrap((nth(4n, ins) * 8n));
      return xaBeA64DfpScan(tail(xs), o1, o2, wmask, mapPut(mapPut(seen, s1, true), al_wrap((s1 + 8n)), true), al_wrap((rem - 1n)), cons(ins, prev));
    } else if ((al_eq(op, sym("mov-rr")) && (nth(1n, ins) < 29n) && (nth(2n, ins) < 31n))) {
      return xaBeA64DfpScan(tail(xs), o1, o2, (wmask | al_wrap((1n << (nth(1n, ins) & 63n)))), seen, al_wrap((rem - 1n)), cons(ins, prev));
    } else {
      return null;
    }
  }
}

/**
 * Fold dead prologue `nil`-slot stores strictly within the initial frame setup (after `stp-pre 29 30 31 -2; mov-rr 29 31`,
 * stopping permanently at the first call/branch/label so post-call `[A-CSP]` GC-slot nil scrubs are NEVER altered).
 */
// local
function xaBeA64DfpLoop(xs: unknown, safeMin: unknown, mode: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((mode === 2n)) {
    return xaRevPrepend(acc, xs);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((mode === 0n)) {
      if ((al_eq(op, sym("stp-pre")) &&
        al_equal(nth(1n, ins), 29n) &&
        al_equal(nth(2n, ins), 30n) &&
        al_equal(nth(3n, ins), 31n) &&
        pairp(tail(xs)) &&
        al_equal(head(tail(xs)), [sym("mov-rr"), 29n, 31n]))) {
        return xaBeA64DfpLoop(tail(tail(xs)), safeMin, 1n, cons(head(tail(xs)), cons(ins, acc)));
      } else {
        return xaBeA64DfpLoop(tail(xs), safeMin, 0n, cons(ins, acc));
      }
    } else if (al_truthy((() => {
      switch (op) {
        case sym("bl"):
        case sym("blr"):
        case sym("svc"):
        case sym("lbl"):
        case sym("b"):
        case sym("b-far"):
        case sym("bcond"):
        case sym("bcond-far"):
        case sym("cbz"):
        case sym("cbnz"):
        case sym("tbz"):
        case sym("tbnz"):
        case sym("br"):
        case sym("ret"):
        case sym("brk"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return xaRevPrepend(acc, xs);
    } else if ((al_eq(op, sym("stp-off")) && al_equal(nth(3n, ins), 29n))) {
      const ra = nth(1n, ins);
      const rb = nth(2n, ins);
      const q = nth(4n, ins);
      const o1 = al_wrap((q * 8n));
      const o2 = al_wrap((o1 + 8n));
      const c1 = (al_bool((ra === 16n)) && (al_bool((o1 >= safeMin)) && al_bool((o1 < -16n))));
      const c2 = (al_bool((rb === 16n)) && (al_bool((o2 >= safeMin)) && al_bool((o2 < -16n))));
      if ((!(al_truthy(c1) || al_truthy(c2)))) {
        return xaBeA64DfpLoop(tail(xs), safeMin, 1n, cons(ins, acc));
      } else {
        const m = xaBeA64DfpScan(tail(xs), (al_truthy(c1) ? o1 : 999999n), (al_truthy(c2) ? o2 : 999999n), 0n, new Map(), 10n, null);
        if ((m === null)) {
          return xaBeA64DfpLoop(tail(xs), safeMin, 1n, cons(ins, acc));
        } else {
          const mo = nth(0n, m);
          const rv = nth(1n, m);
          const nins = [sym("stp-off"), ((mo === o1) ? rv : ra), ((mo === o2) ? rv : rb), 29n, q];
          return xaBeA64DfpLoop(cons(nins, nth(2n, m)), safeMin, 1n, acc);
        }
      }
    } else {
      return xaBeA64DfpLoop(tail(xs), safeMin, 1n, cons(ins, acc));
    }
  }
}

/** Run entry-prologue-only dead private frame-slot `nil`-store folding when `safe-min < -16` (preserves all post-call `[A-CSP]` scrubs). */
export function xaBeA64PpFoldDeadFpSt(xs: unknown, safeMin: unknown): unknown {
  if ((safeMin >= -16n)) {
    return xs;
  } else {
    return xaBeA64DfpLoop(xs, safeMin, 0n, null);
  }
}

/** Build `lbl -> list-of-jump-indices` map across IR vector `v[0..n)`. */
export function xaBeA64CdJsrc(v: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const tgt = xaBeA64LhJmpTgt(al_vec_ref(v, i));
    return xaBeA64CdJsrc(v, al_wrap((i + 1n)), n, ((tgt === null) ? m : mapPut(m, tgt, cons(i, (m.has(tgt) ? (m.get(tgt) ?? null) : null)))));
  }
}

/** True when instruction `ins` is a pure non-call, non-store op allowed inside a cold negative-index adjustment block. */
// local
function xaBeA64CdOpOkP(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("add-r"):
    case sym("sub-r"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("cmp-r"):
    case sym("cmp-i"):
    case sym("cmn-i"):
    case sym("mov-rr"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("movz"):
    case sym("movn"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when instruction `ins` is an unconditional terminator preventing fallthrough into the following label. */
// local
function xaBeA64CdUncondP(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("b"):
    case sym("b-far"):
    case sym("ret"):
    case sym("br"):
    case sym("brk"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Walk backward from `k` (up to `rem` steps) to find the opening `(lbl clbl)` of a pure cold side-block, accumulating `(use . def)`. */
// local
function xaBeA64CdScanBack(v: unknown, k: unknown, rem: unknown, uM: unknown, dM: unknown): unknown {
  if (((k < 0n) || (rem <= 0n))) {
    return null;
  } else if (al_eq(head(al_vec_ref(v, k)), sym("lbl"))) {
    if (((k > 0n) && al_truthy(xaBeA64CdUncondP(al_vec_ref(v, al_wrap((k - 1n))))))) {
      return [head(tail(al_vec_ref(v, k))), uM, dM];
    } else {
      return null;
    }
  } else if (al_truthy(xaBeA64CdOpOkP(al_vec_ref(v, k)))) {
    const ud = xaBeA64PeepLiveUd(al_vec_ref(v, k), 0n, 0n, null);
    if ((ud === 536870911n)) {
      return null;
    } else {
      return xaBeA64CdScanBack(v, al_wrap((k - 1n)), al_wrap((rem - 1n)), (uM | (ud & 536870911n)), (dM | (ud >> 29n)));
    }
  } else {
    return null;
  }
}

/**
 * Verify external jump `j` targeting `ret-pos` in `[in-s..in-e]` is a single-entry pure cold diamond entered strictly
 * from `[in-s..src-hi]`. Returns `(list use-m def-m ft-tgt)` or nil.
 */
export function xaBeA64ColdDiamInfo(v: unknown, j: unknown, n: unknown, inS: unknown, srcHi: unknown, jcnt: unknown, jsrc: unknown): unknown {
  const jins = al_vec_ref(v, j);
  const jud = xaBeA64PeepLiveUd(jins, 0n, 0n, null);
  const sb = (
    (jud === 536870911n)
      ? null
      : xaBeA64CdScanBack(v, al_wrap((j - 1n)), 8n, (jud & 536870911n), (jud >> 29n))
  );
  if ((sb === null)) {
    return null;
  } else {
    const clbl = nth(0n, sb);
    const srcs = (jsrc.has(clbl) ? (jsrc.get(clbl) ?? null) : null);
    if ((!(jcnt.has(clbl) &&
      ((jcnt.get(clbl) ?? null) === 1n) &&
      pairp(srcs) &&
      (tail(srcs) === null) &&
      (head(srcs) >= inS) &&
      (head(srcs) <= srcHi)))) {
      return null;
    } else {
      const jop = head(jins);
      if (al_eq(jop, sym("b"))) {
        return [nth(1n, sb), nth(2n, sb), null];
      } else if (((al_wrap((j + 1n)) < n) && al_eq(head(al_vec_ref(v, al_wrap((j + 1n)))), sym("b")))) {
        return [nth(1n, sb), nth(2n, sb), head(tail(al_vec_ref(v, al_wrap((j + 1n)))))];
      } else if (((al_wrap((j + 2n)) < n) &&
        al_eq(head(al_vec_ref(v, al_wrap((j + 1n)))), sym("bl")) &&
        al_truthy(xaBeA64AbTrapP(head(tail(al_vec_ref(v, al_wrap((j + 1n))))))) &&
        al_eq(head(al_vec_ref(v, al_wrap((j + 2n)))), sym("brk")))) {
        return [nth(1n, sb), nth(2n, sb), null];
      } else {
        return null;
      }
    }
  }
}

/**
 * Verify every jump in `js` targeting a label inside `[in-s..in-e]` is either internal or a valid pure cold diamond.
 * Returns `(list extra-use extra-def extra-ex-m)` or nil.
 */
export function xaBeA64CdCheckJumps(v: unknown, js: unknown, n: unknown, inS: unknown, inE: unknown, srcHi: unknown, jcnt: unknown, jsrc: unknown, lblM: unknown, linM: unknown, eu: unknown, ed: unknown, ex: unknown): unknown {
  if ((js === null)) {
    return [eu, ed, ex];
  } else {
    const j = head(js);
    if (((j >= inS) && (j <= inE))) {
      return xaBeA64CdCheckJumps(v, tail(js), n, inS, inE, srcHi, jcnt, jsrc, lblM, linM, eu, ed, ex);
    } else {
      const ci = xaBeA64ColdDiamInfo(v, j, n, inS, srcHi, jcnt, jsrc);
      if ((ci === null)) {
        return null;
      } else {
        const et = nth(2n, ci);
        return xaBeA64CdCheckJumps(v, tail(js), n, inS, inE, srcHi, jcnt, jsrc, lblM, linM, (eu | nth(0n, ci)), (ed | nth(1n, ci)), ((et === null) ? ex : (ex | xaBeA64LhLiveAt(et, lblM, linM))));
      }
    }
  }
}

/** Verify every label in `llist` inside `[h..be]` receives jumps ONLY from `[h..be]` or valid pure cold diamonds. */
export function xaBeA64LhCheckEntries(v: unknown, llist: unknown, n: unknown, h: unknown, be: unknown, jcnt: unknown, jsrc: unknown, lblM: unknown, linM: unknown, eu: unknown, ed: unknown, ex: unknown): unknown {
  if ((llist === null)) {
    return [eu, ed, ex];
  } else {
    const l = head(llist);
    const js = (jsrc.has(l) ? (jsrc.get(l) ?? null) : null);
    const r = xaBeA64CdCheckJumps(v, js, n, h, be, be, jcnt, jsrc, lblM, linM, eu, ed, ex);
    if ((r === null)) {
      return null;
    } else {
      return xaBeA64LhCheckEntries(v, tail(llist), n, h, be, jcnt, jsrc, lblM, linM, nth(0n, r), nth(1n, r), nth(2n, r));
    }
  }
}

/** True when instruction `ins` terminates a call-free segment (allows `lbl` when verified as a cold diamond). */
// local
function xaBeA64SbBarrierP(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("bl"):
    case sym("blr"):
    case sym("svc"):
    case sym("b"):
    case sym("b-far"):
    case sym("br"):
    case sym("ret"):
    case sym("brk"):
    case sym("stp-pre"):
    case sym("ldp-post"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("adr-ldr-x"):
    case sym("adr-str-x"):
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
 * Compute OR of all `use|def` GPR masks and non-diamond conditional-branch target live-in masks across `v[i..end]`,
 * including cold-diamond `use|def|exit` masks for any verified cold-diamond `(lbl ...)` inside `[i..end]`.
 */
// local
function xaBeA64SbBusy(v: unknown, i: unknown, end: unknown, n: unknown, segS: unknown, jcnt: unknown, jsrc: unknown, lblM: unknown, linM: unknown, mask: unknown): unknown {
  if ((i > end)) {
    return mask;
  } else {
    const ins = al_vec_ref(v, i);
    if (al_eq(head(ins), sym("lbl"))) {
      const l = head(tail(ins));
      const js = (jsrc.has(l) ? (jsrc.get(l) ?? null) : null);
      const ci = xaBeA64CdCheckJumps(v, js, n, segS, end, al_wrap((i - 1n)), jcnt, jsrc, lblM, linM, 0n, 0n, 0n);
      if ((ci === null)) {
        return 536870911n;
      } else {
        return xaBeA64SbBusy(v, al_wrap((i + 1n)), end, n, segS, jcnt, jsrc, lblM, linM, (mask | (nth(0n, ci) | (nth(1n, ci) | nth(2n, ci)))));
      }
    } else {
      const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
      if ((ud === 536870911n)) {
        return 536870911n;
      } else {
        const u = (ud & 536870911n);
        const d0 = (ud >> 29n);
        const d = (
          (al_eq(head(ins), sym("movk")) && (nth(1n, ins) < 29n))
            ? (d0 | al_wrap((1n << (nth(1n, ins) & 63n))))
            : d0
        );
        const tgt = xaBeA64LhJmpTgt(ins);
        const tm = ((tgt === null) ? 0n : xaBeA64LhLiveAt(tgt, lblM, linM));
        return xaBeA64SbBusy(v, al_wrap((i + 1n)), end, n, segS, jcnt, jsrc, lblM, linM, (mask | (u | (d | tm))));
      }
    }
  }
}

/** True when `base` is never written anywhere in `v[i..end]` or in any cold diamond re-entering `v[i..end]`. */
// local
function xaBeA64SbBaseInvP(v: unknown, i: unknown, end: unknown, n: unknown, segS: unknown, jcnt: unknown, jsrc: unknown, lblM: unknown, linM: unknown, base: unknown): unknown {
  if ((i > end)) {
    return true;
  } else {
    const ins = al_vec_ref(v, i);
    if (al_eq(head(ins), sym("lbl"))) {
      const l = head(tail(ins));
      const js = (jsrc.has(l) ? (jsrc.get(l) ?? null) : null);
      const ci = xaBeA64CdCheckJumps(v, js, n, segS, end, al_wrap((i - 1n)), jcnt, jsrc, lblM, linM, 0n, 0n, 0n);
      if (((ci === null) || (!((nth(1n, ci) & al_wrap((1n << (base & 63n)))) === 0n)))) {
        return null;
      } else {
        return xaBeA64SbBaseInvP(v, al_wrap((i + 1n)), end, n, segS, jcnt, jsrc, lblM, linM, base);
      }
    } else {
      const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
      if ((ud === 536870911n)) {
        return null;
      } else {
        const d0 = (ud >> 29n);
        const d = (
          (al_eq(head(ins), sym("movk")) && (nth(1n, ins) < 29n))
            ? (d0 | al_wrap((1n << (nth(1n, ins) & 63n))))
            : d0
        );
        if ((!((d & al_wrap((1n << (base & 63n)))) === 0n))) {
          return null;
        } else {
          return xaBeA64SbBaseInvP(v, al_wrap((i + 1n)), end, n, segS, jcnt, jsrc, lblM, linM, base);
        }
      }
    }
  }
}

/** Flush active runs matching `def-m` (`def-m < 0` flushes all) into `done` when they have `>= 2` positions. */
// local
function xaBeA64SbFlush(ks: unknown, defM: unknown, active: unknown, done: unknown): unknown {
  if ((ks === null)) {
    return cons(active, done);
  } else {
    const k = head(ks);
    const ent = (active.get(k) ?? null);
    const base = head(ent);
    const ps = tail(ent);
    const hit = (al_bool((defM < 0n)) || al_bool((!((defM & al_wrap((1n << (base & 63n)))) === 0n))));
    if ((!al_truthy(hit))) {
      return xaBeA64SbFlush(tail(ks), defM, active, done);
    } else {
      const done1 = ((pairp(ps) && pairp(tail(ps))) ? cons(cons(base, reverse(ps)), done) : done);
      return xaBeA64SbFlush(tail(ks), defM, mapDel(active, k), done1);
    }
  }
}

/** Scan segment `v[i..end]` collecting candidate `(op base disp)` runs `(base . asc-pos-list)`, breaking on base writes. */
// local
function xaBeA64SbCollect(v: unknown, i: unknown, end: unknown, n: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown, active: unknown, done: unknown): unknown {
  if ((i > end)) {
    return tail(xaBeA64SbFlush(mapKeys(active), -1n, active, done));
  } else {
    const ins = al_vec_ref(v, i);
    const op = head(ins);
    const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
    const d0 = ((ud === 536870911n) ? 536870911n : (ud >> 29n));
    const d = (
      ((!(ud === 536870911n)) && al_eq(op, sym("movk")) && (nth(1n, ins) < 29n))
        ? (d0 | al_wrap((1n << (nth(1n, ins) & 63n))))
        : d0
    );
    const hit = (
      (al_eq(op, sym("add-i")) || al_eq(op, sym("sub-i")))
        ? (
          al_equal(nth(1n, ins), 16n)
            ? (
              (nth(2n, ins) < 29n)
                ? (
                  (!(nth(2n, ins) === 16n))
                    ? (
                      (!(nth(2n, ins) === 17n))
                        ? (
                          (i < end)
                            ? (() => {
                              const nx = al_vec_ref(v, al_wrap((i + 1n)));
                              return (
                                al_truthy(xaBeA64LhRegoffOpP(head(nx)))
                                  ? (
                                    al_equal(nth(2n, nx), 16n)
                                      ? (
                                        (!(al_equal(nth(3n, nx), 16n)))
                                          ? (
                                            ((!al_truthy(xaBeA64LhRegoffStP(head(nx)))) || (!(al_equal(nth(1n, nx), 16n))))
                                              ? al_or(
                                                (
                                                  al_truthy((() => {
                                                    switch (head(nx)) {
                                                      case sym("ldr-rx"):
                                                      case sym("ldr-rw"):
                                                      case sym("ldrsw-rx"):
                                                      case sym("ldr-rh"):
                                                      case sym("ldrsh-rx"):
                                                      case sym("ldr-rb"):
                                                      case sym("ldrsb-rx"):
                                                      {
                                                        return true;
                                                      }
                                                      default:
                                                      {
                                                        return null;
                                                      }
                                                    }
                                                  })())
                                                    ? al_equal(nth(1n, nx), 16n)
                                                    : null
                                                ),
                                                () => (() => {
                                                  const p2 = al_wrap((i + 2n));
                                                  const e2 = ((al_wrap((p2 + 130n)) < n) ? al_wrap((p2 + 130n)) : n);
                                                  return xaBeA64PpDeadAfterP(
                                                    16n,
                                                    xaBeA64LhVecTail(v, p2, e2, null),
                                                    lblM,
                                                    linM,
                                                    callUseM,
                                                    singleRetP,
                                                    singleRetP,
                                                    rawMvP,
                                                    128n
                                                  );
                                                })()
                                              )
                                              : null
                                          )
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
    );
    if (al_truthy(hit)) {
      const base = nth(2n, ins);
      const disp = nth(3n, ins);
      const k = ((al_eq(op, sym("add-i")) ? "+" : "-") + (al_str(base) + (":" + al_str(disp))));
      const prev = (active.get(k) ?? null);
      const ps1 = cons(i, ((prev === null) ? null : tail(prev)));
      const nx = al_vec_ref(v, al_wrap((i + 1n)));
      const nxUd = xaBeA64PeepLiveUd(nx, 0n, 0n, null);
      const nxD = ((nxUd === 536870911n) ? 536870911n : (nxUd >> 29n));
      const a1 = mapPut(active, k, cons(base, ps1));
      const fl = xaBeA64SbFlush(mapKeys(a1), nxD, a1, done);
      return xaBeA64SbCollect(v, al_wrap((i + 2n)), end, n, lblM, linM, callUseM, singleRetP, rawMvP, head(fl), tail(fl));
    } else {
      const fl = ((d === 0n) ? cons(active, done) : xaBeA64SbFlush(mapKeys(active), d, active, done));
      return xaBeA64SbCollect(v, al_wrap((i + 1n)), end, n, lblM, linM, callUseM, singleRetP, rawMvP, head(fl), tail(fl));
    }
  }
}

/** Find first caller-saved GPR `r in [0..15]` not in `busy-m` and proven dead after non-empty `tail`. */
// local
function xaBeA64SbFindFree(r: unknown, busyM: unknown, tail_2: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  if (((r >= 16n) || (tail_2 === null))) {
    return -1n;
  } else if ((((busyM & al_wrap((1n << (r & 63n)))) === 0n) &&
    al_truthy(xaBeA64PpDeadAfterP(r, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
    return r;
  } else {
    return xaBeA64SbFindFree(al_wrap((r + 1n)), busyM, tail_2, lblM, linM, callUseM, singleRetP, rawMvP);
  }
}

/** Last element of a non-empty list `xs`. */
// local
function xaBeA64SbLast(xs: unknown): unknown {
  if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xaBeA64SbLast(tail(xs));
  }
}

/** Mark all subsequent run indices `ps` into `drop-m` pointing to hoisted reg `xt`. */
// local
function xaBeA64SbMarkDrops(ps: unknown, xt: unknown, dropM: unknown): unknown {
  if ((ps === null)) {
    return dropM;
  } else {
    return xaBeA64SbMarkDrops(tail(ps), xt, mapPut(dropM, head(ps), xt));
  }
}

/** Assign free caller-saved GPRs `x0..x15` to collected segment runs, returning `(list first-m drop-m seg-used)`. */
// local
function xaBeA64SbAssign(runs: unknown, v: unknown, n: unknown, segS: unknown, jcnt: unknown, jsrc: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown, segUsed: unknown, firstM: unknown, dropM: unknown): unknown {
  if ((runs === null)) {
    return [firstM, dropM, segUsed];
  } else {
    const run = head(runs);
    const base = head(run);
    const ps = tail(run);
    const p0 = head(ps);
    const pl = xaBeA64SbLast(ps);
    if ((!(al_truthy(xaBeA64SbBaseInvP(v, p0, pl, n, p0, jcnt, jsrc, lblM, linM, base))))) {
      return xaBeA64SbAssign(tail(runs), v, n, segS, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, segUsed, firstM, dropM);
    } else {
      const busy = (segUsed | xaBeA64SbBusy(v, p0, al_wrap((pl + 1n)), n, p0, jcnt, jsrc, lblM, linM, 0n));
      const p2 = al_wrap((pl + 2n));
      const e2 = ((al_wrap((p2 + 36n)) < n) ? al_wrap((p2 + 36n)) : n);
      const tail_2 = ((p2 < n) ? xaBeA64LhVecTail(v, p2, e2, null) : null);
      const xt = xaBeA64SbFindFree(0n, busy, tail_2, lblM, linM, callUseM, singleRetP, rawMvP);
      if ((xt < 0n)) {
        return xaBeA64SbAssign(tail(runs), v, n, segS, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, segUsed, firstM, dropM);
      } else {
        return xaBeA64SbAssign(tail(runs), v, n, segS, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, (segUsed | al_wrap((1n << (xt & 63n)))), mapPut(firstM, p0, xt), xaBeA64SbMarkDrops(tail(ps), xt, dropM));
      }
    }
  }
}

/** Find end index of the maximal barrier-free segment starting at `seg-s`, crossing only unreferenced or cold-diamond labels. */
// local
function xaBeA64SbSegEnd(v: unknown, i: unknown, segS: unknown, n: unknown, jcnt: unknown, jsrc: unknown, lblM: unknown, linM: unknown): unknown {
  if ((i >= n)) {
    return al_wrap((i - 1n));
  } else if (al_truthy(xaBeA64SbBarrierP(al_vec_ref(v, i)))) {
    return al_wrap((i - 1n));
  } else if (((i > segS) && al_eq(head(al_vec_ref(v, i)), sym("lbl")))) {
    const l = head(tail(al_vec_ref(v, i)));
    const js = (jsrc.has(l) ? (jsrc.get(l) ?? null) : null);
    if (((js === null) ||
      (!(xaBeA64CdCheckJumps(v, js, n, segS, al_wrap((i - 1n)), al_wrap((i - 1n)), jcnt, jsrc, lblM, linM, 0n, 0n, 0n) === null)))) {
      return xaBeA64SbSegEnd(v, al_wrap((i + 1n)), segS, n, jcnt, jsrc, lblM, linM);
    } else {
      return al_wrap((i - 1n));
    }
  } else {
    return xaBeA64SbSegEnd(v, al_wrap((i + 1n)), segS, n, jcnt, jsrc, lblM, linM);
  }
}

/** Walk all call-free segments of `v[0..n)` (crossing verified cold negative-index diamonds) collecting `(first-m . drop-m)`. */
// local
function xaBeA64SbWalk(v: unknown, i: unknown, n: unknown, jcnt: unknown, jsrc: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown, firstM: unknown, dropM: unknown): unknown {
  if ((i >= n)) {
    return cons(firstM, dropM);
  } else if (al_truthy(xaBeA64SbBarrierP(al_vec_ref(v, i)))) {
    return xaBeA64SbWalk(v, al_wrap((i + 1n)), n, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, firstM, dropM);
  } else {
    const e = xaBeA64SbSegEnd(v, i, i, n, jcnt, jsrc, lblM, linM);
    if ((al_wrap((e - i)) < 3n)) {
      return xaBeA64SbWalk(v, al_wrap((e + 1n)), n, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, firstM, dropM);
    } else {
      const runs = xaBeA64SbCollect(v, i, e, n, lblM, linM, callUseM, singleRetP, rawMvP, new Map(), null);
      if ((runs === null)) {
        return xaBeA64SbWalk(v, al_wrap((e + 1n)), n, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, firstM, dropM);
      } else {
        const as = xaBeA64SbAssign(runs, v, n, i, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, 0n, firstM, dropM);
        return xaBeA64SbWalk(v, al_wrap((e + 1n)), n, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, nth(0n, as), nth(1n, as));
      }
    }
  }
}

/** Emit rewritten IR from `v[0..n)` using `(first-m, drop-m)`. */
// local
function xaBeA64SbEmit(v: unknown, i: unknown, n: unknown, firstM: unknown, dropM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(v, i);
    if ((firstM.has(i) && (al_wrap((i + 1n)) < n))) {
      const xt = (firstM.get(i) ?? null);
      const nx = al_vec_ref(v, al_wrap((i + 1n)));
      return xaBeA64SbEmit(v, al_wrap((i + 2n)), n, firstM, dropM, cons(
        [head(nx), nth(1n, nx), xt, nth(3n, nx), nth(4n, nx)],
        cons([head(ins), xt, nth(2n, ins), nth(3n, ins)], acc)
      ));
    } else if ((dropM.has(i) && (al_wrap((i + 1n)) < n))) {
      const xt = (dropM.get(i) ?? null);
      const nx = al_vec_ref(v, al_wrap((i + 1n)));
      return xaBeA64SbEmit(v, al_wrap((i + 2n)), n, firstM, dropM, cons([head(nx), nth(1n, nx), xt, nth(3n, nx), nth(4n, nx)], acc));
    } else {
      return xaBeA64SbEmit(v, al_wrap((i + 1n)), n, firstM, dropM, cons(ins, acc));
    }
  }
}

/** Intra-segment call-free base-offset hoisting across verified cold negative-index diamonds (100% veneer-safe & GC-safe). */
export function xaBeA64PpHoistSegBase(ir: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  const v = xaAirListToVec(ir);
  const n = al_len(v);
  if ((n < 6n)) {
    return ir;
  } else {
    const ix = xaBeA64LhIndexPub(v, 0n, n, new Map(), new Map());
    const jsrc = xaBeA64CdJsrc(v, 0n, n, new Map());
    const rw = xaBeA64SbWalk(v, 0n, n, tail(ix), jsrc, lblM, linM, callUseM, singleRetP, rawMvP, new Map(), new Map());
    if ((al_len(head(rw)) === 0n)) {
      return ir;
    } else {
      return xaBeA64SbEmit(v, 0n, n, head(rw), tail(rw), null);
    }
  }
}

/** Selftest helper: run full `xa-be-a64-post-peep-ex` on synthetic IR with `safe-min = -128` and `fp-only = nil`. */
// local
function xaBeA64W2Pp(ir: unknown): unknown {
  return xaBeA64PostPeepEx(ir, null, true, null, -128n, null);
}

/** Wave-2 Track B unit selftest part 1: left-shift cmp, gap-1 mul/mov/cset-add, tbz, zero-store, gap-1 ldp, rev-mov, prologue fold. */
// local
function xaBeA64Wave2SelftestA(): unknown {
  const scOk = xaBeA64W2Pp([
    [sym("ubfm"), 3n, 1n, 60n, 59n],
    [sym("cmp-r"), 3n, 2n],
    [sym("bcond"), "lt", 10n],
    [sym("movz"), 0n, 1n, 0n],
    [sym("ret")],
    [sym("lbl"), 10n],
    [sym("movz"), 0n, 2n, 0n],
    [sym("ret")]
  ]);
  const scMi = xaBeA64W2Pp([
    [sym("ubfm"), 3n, 1n, 60n, 59n],
    [sym("cmp-r"), 3n, 2n],
    [sym("bcond"), "mi", 10n],
    [sym("movz"), 0n, 1n, 0n],
    [sym("ret")],
    [sym("lbl"), 10n],
    [sym("movz"), 0n, 2n, 0n],
    [sym("ret")]
  ]);
  const scLv = xaBeA64W2Pp([
    [sym("ubfm"), 3n, 1n, 60n, 59n],
    [sym("cmp-r"), 3n, 2n],
    [sym("bcond"), "lt", 10n],
    [sym("movz"), 0n, 1n, 0n],
    [sym("ret")],
    [sym("lbl"), 10n],
    [sym("mov-rr"), 0n, 3n],
    [sym("ret")]
  ]);
  const scCs = xaBeA64W2Pp([
    [sym("ubfm"), 3n, 1n, 60n, 59n],
    [sym("cmp-r"), 3n, 2n],
    [sym("csel"), 0n, 3n, 2n, "lt"],
    [sym("ret")]
  ]);
  const mgOk = xaBeA64W2Pp([[sym("mul"), 3n, 1n, 2n], [sym("ldr-x"), 6n, 7n, 8n], [sym("sub-r"), 0n, 6n, 3n], [sym("ret")]]);
  const mgHz = xaBeA64W2Pp([[sym("mul"), 3n, 1n, 2n], [sym("ldr-x"), 1n, 7n, 8n], [sym("sub-r"), 0n, 6n, 3n], [sym("ret")]]);
  const mvOk = xaBeA64W2Pp([
    [sym("mov-rr"), 3n, 4n],
    [sym("movz"), 9n, 5n, 0n],
    [sym("str-rx"), 9n, 3n, 5n, 0n],
    [sym("movz"), 0n, 0n, 0n],
    [sym("ret")]
  ]);
  const caOk = xaBeA64W2Pp([
    [sym("adds-r"), 0n, 0n, 9n],
    [sym("cset"), 9n, "cs"],
    [sym("add-r"), 8n, 8n, 10n],
    [sym("add-r"), 8n, 8n, 9n],
    [sym("add-r"), 0n, 0n, 8n],
    [sym("ret")]
  ]);
  const tbOk = xaBeA64W2Pp([
    [sym("and-bm"), 3n, 1n, 63n, 0n],
    [sym("cbz"), 3n, 10n],
    [sym("movz"), 0n, 1n, 0n],
    [sym("ret")],
    [sym("lbl"), 10n],
    [sym("movz"), 0n, 2n, 0n],
    [sym("ret")]
  ]);
  const tbLv = xaBeA64W2Pp([
    [sym("and-bm"), 3n, 1n, 63n, 0n],
    [sym("cbz"), 3n, 10n],
    [sym("movz"), 0n, 1n, 0n],
    [sym("ret")],
    [sym("lbl"), 10n],
    [sym("mov-rr"), 0n, 3n],
    [sym("ret")]
  ]);
  const zsOk = xaBeA64W2Pp([[sym("movz"), 3n, 0n, 0n], [sym("str-w"), 3n, 1n, 4n], [sym("movz"), 0n, 0n, 0n], [sym("ret")]]);
  const zsHz = xaBeA64W2Pp([[sym("movz"), 3n, 0n, 0n], [sym("str-x"), 3n, 3n, 8n], [sym("movz"), 0n, 0n, 0n], [sym("ret")]]);
  const glOk = xaBeA64PpRePair(
    [[sym("ldr-x"), 1n, 3n, 0n], [sym("movz"), 5n, 7n, 0n], [sym("ldr-x"), 2n, 3n, 8n], [sym("ret")]],
    null,
    -128n
  );
  const glMk = xaBeA64PpRePair(
    [[sym("ldr-x"), 1n, 3n, 0n], [sym("movk"), 3n, 1n, 16n], [sym("ldr-x"), 2n, 3n, 8n], [sym("ret")]],
    null,
    -128n
  );
  const glEq = xaBeA64PpRePair(
    [[sym("ldr-x"), 1n, 3n, 0n], [sym("movz"), 5n, 7n, 0n], [sym("ldr-x"), 1n, 3n, 8n], [sym("ret")]],
    null,
    -128n
  );
  const glLr = xaBeA64PpRePair(
    [
      [sym("ldr-x"), 1n, 30n, 0n],
      [sym("add-i"), 30n, 30n, 8n],
      [sym("ldr-x"), 2n, 30n, 8n],
      [sym("ret")]
    ],
    null,
    -128n
  );
  const gsSp = xaBeA64PpRePair(
    [
      [sym("str-x"), 1n, 31n, 0n],
      [sym("ldur-x"), 2n, 29n, -32n],
      [sym("str-x"), 2n, 31n, 8n],
      [sym("ret")]
    ],
    null,
    -128n
  );
  const rmOk = xaBeA64PpCleanRevMov([[sym("mov-rr"), 1n, 2n], [sym("mov-rr"), 2n, 1n], [sym("mov-rr"), 3n, 3n], [sym("ret")]]);
  const dfOk = xaBeA64PpFoldDeadFpSt([
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("stp-off"), 16n, 19n, 29n, -6n],
    [sym("stur-x"), 0n, 29n, -48n],
    [sym("ret")]
  ], -128n);
  const dfAc = xaBeA64PpFoldDeadFpSt([
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("bl"), "rt_b_vec_ref"],
    [sym("stp-off"), 16n, 2n, 29n, -4n],
    [sym("stur-x"), 3n, 29n, -32n],
    [sym("ret")]
  ], -128n);
  const dfUa = xaBeA64PpFoldDeadFpSt([
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("stp-off"), 16n, 19n, 29n, -6n],
    [sym("stur-x"), 5n, 29n, -44n],
    [sym("stur-x"), 0n, 29n, -48n],
    [sym("ret")]
  ], -128n);
  const fpSp = xaBeA64PpFwdFpReloads(
    [
      [sym("lbl"), "f"],
      [sym("stur-x"), 1n, 29n, -32n],
      [sym("str-x"), 2n, 31n, 0n],
      [sym("ldur-x"), 3n, 29n, -32n],
      [sym("ret")]
    ],
    -128n
  );
  const fpSp2 = xaBeA64PpFwdFpReloads(
    [
      [sym("lbl"), "f"],
      [sym("stur-x"), 1n, 29n, -32n],
      [sym("stp-off"), 2n, 4n, 31n, 0n],
      [sym("ldur-x"), 3n, 29n, -32n],
      [sym("ret")]
    ],
    -128n
  );
  const fpUa = xaBeA64PpFwdFpReloads(
    [
      [sym("lbl"), "f"],
      [sym("stur-x"), 1n, 29n, -32n],
      [sym("stur-x"), 2n, 29n, -28n],
      [sym("ldur-x"), 3n, 29n, -32n],
      [sym("ret")]
    ],
    -128n
  );
  return (
    al_truthy(xaBeA64IrHasOpP(scOk, sym("cmp-r-lsl")))
      ? (
        (!(al_truthy(xaBeA64IrHasOpP(scMi, sym("cmp-r-lsl")))))
          ? (
            (!(al_truthy(xaBeA64IrHasOpP(scLv, sym("cmp-r-lsl")))))
              ? (
                (!(al_truthy(xaBeA64IrHasOpP(scCs, sym("cmp-r-lsl")))))
                  ? (
                    al_truthy(xaBeA64IrHasOpP(mgOk, sym("msub")))
                      ? (
                        (!(al_truthy(xaBeA64IrHasOpP(mgHz, sym("msub")))))
                          ? (
                            al_truthy(xaBeA64IrHasExactOpP(mvOk, [sym("str-rx"), 9n, 4n, 5n, 0n]))
                              ? (
                                al_truthy(xaBeA64IrHasExactOpP(caOk, [sym("csinc"), 8n, 8n, 8n, "cc"]))
                                  ? (
                                    al_truthy(xaBeA64IrHasExactOpP(tbOk, [sym("tbz"), 1n, 1n, 10n]))
                                      ? (
                                        (!(al_truthy(xaBeA64IrHasOpP(tbLv, sym("tbz")))))
                                          ? (
                                            al_truthy(xaBeA64IrHasExactOpP(zsOk, [sym("str-w"), 31n, 1n, 4n]))
                                              ? (
                                                (!(al_truthy(xaBeA64IrHasExactOpP(zsHz, [sym("str-x"), 31n, 3n, 8n]))))
                                                  ? (
                                                    al_truthy(xaBeA64IrHasExactOpP(glOk, [sym("ldp-off"), 1n, 2n, 3n, 0n]))
                                                      ? (
                                                        (!(al_truthy(xaBeA64IrHasOpP(glMk, sym("ldp-off")))))
                                                          ? (
                                                            (!(al_truthy(xaBeA64IrHasOpP(glEq, sym("ldp-off")))))
                                                              ? (
                                                                (!(al_truthy(xaBeA64IrHasOpP(glLr, sym("ldp-off")))))
                                                                  ? (
                                                                    (!(al_truthy(xaBeA64IrHasOpP(gsSp, sym("stp-off")))))
                                                                      ? (
                                                                        al_equal(rmOk, [[sym("mov-rr"), 1n, 2n], [sym("ret")]])
                                                                          ? (
                                                                            al_truthy(xaBeA64IrHasExactOpP(dfOk, [sym("stp-off"), 0n, 19n, 29n, -6n]))
                                                                              ? (
                                                                                al_truthy(xaBeA64IrHasExactOpP(dfAc, [sym("stp-off"), 16n, 2n, 29n, -4n]))
                                                                                  ? (
                                                                                    al_truthy(xaBeA64IrHasExactOpP(dfUa, [sym("stp-off"), 16n, 19n, 29n, -6n]))
                                                                                      ? (
                                                                                        al_truthy(xaBeA64IrHasExactOpP(fpSp, [sym("ldur-x"), 3n, 29n, -32n]))
                                                                                          ? (
                                                                                            al_truthy(xaBeA64IrHasExactOpP(fpSp2, [sym("ldur-x"), 3n, 29n, -32n]))
                                                                                              ? xaBeA64IrHasExactOpP(fpUa, [sym("ldur-x"), 3n, 29n, -32n])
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

/** Wave-2 Track B unit selftest part 2: cold-diamond segment and loop base hoisting (positive + hostile-negative). */
// local
function xaBeA64Wave2SelftestB(): unknown {
  const sbOk = xaBeA64W2Pp([
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldr-rx"), 2n, 16n, 3n, 0n],
    [sym("cbz"), 2n, 20n],
    [sym("lbl"), 10n],
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldr-rx"), 4n, 16n, 5n, 0n],
    [sym("add-r"), 0n, 2n, 4n],
    [sym("ret")],
    [sym("lbl"), 20n],
    [sym("add-r"), 2n, 2n, 6n],
    [sym("cbnz"), 2n, 10n],
    [sym("b"), 30n],
    [sym("lbl"), 30n],
    [sym("movz"), 0n, 0n, 0n],
    [sym("ret")]
  ]);
  const sbSk = xaBeA64W2Pp([
    [sym("cbz"), 1n, 10n],
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldr-rx"), 2n, 16n, 3n, 0n],
    [sym("lbl"), 10n],
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldr-rx"), 4n, 16n, 5n, 0n],
    [sym("add-r"), 0n, 2n, 4n],
    [sym("ret")]
  ]);
  const sbWb = xaBeA64W2Pp([
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldr-rx"), 2n, 16n, 3n, 0n],
    [sym("cbz"), 2n, 20n],
    [sym("lbl"), 10n],
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldr-rx"), 4n, 16n, 5n, 0n],
    [sym("add-r"), 0n, 2n, 4n],
    [sym("ret")],
    [sym("lbl"), 20n],
    [sym("add-i"), 0n, 0n, 8n],
    [sym("b"), 10n]
  ]);
  const sbFp = xaBeA64W2Pp([
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldr-rd"), 16n, 16n, 3n, 0n],
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldr-rd"), 17n, 16n, 5n, 0n],
    [sym("mov-rr"), 0n, 16n],
    [sym("ret")]
  ]);
  const lhCd = xaBeA64W2Pp([
    [sym("movz"), 9n, 0n, 0n],
    [sym("lbl"), 1n],
    [sym("cmp-r"), 9n, 3n],
    [sym("bcond"), "cs", 20n],
    [sym("lbl"), 11n],
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldr-rx"), 2n, 16n, 9n, 0n],
    [sym("add-r"), 4n, 4n, 2n],
    [sym("add-i"), 9n, 9n, 1n],
    [sym("cmp-i"), 9n, 100n],
    [sym("bcond"), "lt", 1n],
    [sym("mov-rr"), 0n, 4n],
    [sym("ret")],
    [sym("lbl"), 20n],
    [sym("add-r"), 9n, 9n, 3n],
    [sym("cmp-r"), 9n, 3n],
    [sym("bcond"), "lo", 11n],
    [sym("bl"), "rt_prim_oob"],
    [sym("brk"), 0n]
  ]);
  return (
    (!(al_truthy(xaBeA64IrHasExactOpP(sbOk, [sym("add-i"), 16n, 0n, 11n]))))
      ? (
        al_truthy(xaBeA64IrHasExactOpP(sbSk, [sym("add-i"), 16n, 0n, 11n]))
          ? (
            al_truthy(xaBeA64IrHasExactOpP(sbWb, [sym("add-i"), 16n, 0n, 11n]))
              ? (
                al_truthy(xaBeA64IrHasExactOpP(sbFp, [sym("add-i"), 16n, 0n, 11n]))
                  ? al_bool((!(al_truthy(xaBeA64IrHasExactOpP(lhCd, [sym("add-i"), 16n, 0n, 11n])))))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Run both parts of the Wave-2 Track B AArch64 unit selftest. */
export function xaBeA64Wave2Selftest(): unknown {
  return (al_truthy(xaBeA64Wave2SelftestA()) ? xaBeA64Wave2SelftestB() : null);
}

/** Emit AArch64 VP8 32-bit big-endian bool refill (`rev w0, w0`) into MSB-aligned (x24=val, x26=bits, x23=src_p, x22=s_lim). */
// local
function xaR5aVp8Refill(minb: unknown, leof: unknown, lbl: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("cmp-i"), 26n, minb], __th_1);
  const __th_3 = cons([sym("bcond"), "ge", lbl], __th_2);
  const __th_4 = cons([sym("cmp-r"), 23n, 22n], __th_3);
  const __th_5 = cons([sym("bcond"), "hi", leof], __th_4);
  const __th_6 = cons([sym("ldr-w"), 0n, 23n, 0n], __th_5);
  const __th_7 = cons([sym("raw-u32"), 1522534400n], __th_6);
  const __th_8 = cons([sym("movz"), 1n, 24n, 0n], __th_7);
  const __th_9 = cons([sym("sub-r"), 1n, 1n, 26n], __th_8);
  const __th_10 = cons([sym("lslv"), 0n, 0n, 1n], __th_9);
  const __th_11 = cons([sym("orr-r"), 24n, 24n, 0n], __th_10);
  const __th_12 = cons([sym("add-i"), 26n, 26n, 32n], __th_11);
  const __th_13 = cons([sym("add-i"), 23n, 23n, 4n], __th_12);
  return cons([sym("lbl"), lbl], __th_13);
}

/**
 * Emit single-branch ARMv8 VP8 bool bit decode using 1-cycle `clz w1, w25` (zero stack LUTs!).
 * Input: x0=prob (1..255); jumps to lzero on bit=0, falls through on bit=1. Clobbers x0, x1.
 */
// local
function xaR5aVp8BitJ0(lzero: unknown, lone: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("mul"), 0n, 0n, 25n], __th_1);
  const __th_3 = cons([sym("ubfm"), 0n, 0n, 8n, 63n], __th_2);
  const __th_4 = cons([sym("ubfm"), 1n, 24n, 56n, 63n], __th_3);
  const __th_5 = cons([sym("cmp-r"), 1n, 0n], __th_4);
  const __th_6 = cons([sym("bcond"), "hi", lone], __th_5);
  const __th_7 = cons([sym("add-i"), 25n, 0n, 1n], __th_6);
  const __th_8 = cons([sym("raw-u32"), 1522537249n], __th_7);
  const __th_9 = cons([sym("sub-i"), 1n, 1n, 24n], __th_8);
  const __th_10 = cons([sym("lslv"), 25n, 25n, 1n], __th_9);
  const __th_11 = cons([sym("sub-i"), 25n, 25n, 1n], __th_10);
  const __th_12 = cons([sym("lslv"), 24n, 24n, 1n], __th_11);
  const __th_13 = cons([sym("sub-r"), 26n, 26n, 1n], __th_12);
  const __th_14 = cons([sym("b"), lzero], __th_13);
  const __th_15 = cons([sym("lbl"), lone], __th_14);
  const __th_16 = cons([sym("sub-r"), 25n, 25n, 0n], __th_15);
  const __th_17 = cons([sym("add-i"), 0n, 0n, 1n], __th_16);
  const __th_18 = cons([sym("ubfm"), 0n, 0n, 8n, 7n], __th_17);
  const __th_19 = cons([sym("sub-r"), 24n, 24n, 0n], __th_18);
  const __th_20 = cons([sym("raw-u32"), 1522537249n], __th_19);
  const __th_21 = cons([sym("sub-i"), 1n, 1n, 24n], __th_20);
  const __th_22 = cons([sym("lslv"), 25n, 25n, 1n], __th_21);
  const __th_23 = cons([sym("sub-i"), 25n, 25n, 1n], __th_22);
  const __th_24 = cons([sym("lslv"), 24n, 24n, 1n], __th_23);
  return cons([sym("sub-r"), 26n, 26n, 1n], __th_24);
}

/**
 * Emit AArch64 whole-row VP8 Partition 0 intra-mode bool decoder `.Lr5a_vp8_p0` (`rt_r5_vp8_lpf_hw` bits16..19 == 9).
 * Entry: x0=0x90000|(send<<20), x1=v8tab, x2=s_base, x3=p0_off. Writes meta[mb_w*20] into v8tab[1456..], atomic top commit!
 */
export function xaR5aVp8P0RowOnto(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_vp8_p0"], __th_1);
  const __th_3 = cons([sym("sub-i"), 31n, 31n, 144n], __th_2);
  const __th_4 = cons([sym("str-x"), 19n, 31n, 64n], __th_3);
  const __th_5 = cons([sym("str-x"), 20n, 31n, 72n], __th_4);
  const __th_6 = cons([sym("str-x"), 21n, 31n, 80n], __th_5);
  const __th_7 = cons([sym("str-x"), 22n, 31n, 88n], __th_6);
  const __th_8 = cons([sym("str-x"), 23n, 31n, 96n], __th_7);
  const __th_9 = cons([sym("str-x"), 24n, 31n, 104n], __th_8);
  const __th_10 = cons([sym("str-x"), 25n, 31n, 112n], __th_9);
  const __th_11 = cons([sym("str-x"), 26n, 31n, 120n], __th_10);
  const __th_12 = cons([sym("str-x"), 27n, 31n, 128n], __th_11);
  const __th_13 = cons([sym("mov-rr"), 19n, 1n], __th_12);
  const __th_14 = cons([sym("add-r"), 20n, 1n, 3n], __th_13);
  const __th_15 = cons([sym("str-x"), 2n, 31n, 0n], __th_14);
  const __th_16 = cons([sym("ubfm"), 0n, 0n, 20n, 63n], __th_15);
  const __th_17 = cons([sym("add-r"), 22n, 2n, 0n], __th_16);
  const __th_18 = cons([sym("sub-i"), 22n, 22n, 4n], __th_17);
  const __th_19 = cons([sym("ldr-x"), 23n, 20n, 0n], __th_18);
  const __th_20 = cons([sym("add-r"), 23n, 23n, 2n], __th_19);
  const __th_21 = cons([sym("ldr-x"), 24n, 20n, 8n], __th_20);
  const __th_22 = cons([sym("ldr-x"), 25n, 20n, 16n], __th_21);
  const __th_23 = cons([sym("sub-i"), 25n, 25n, 1n], __th_22);
  const __th_24 = cons([sym("ldr-x"), 26n, 20n, 24n], __th_23);
  const __th_25 = cons([sym("movn"), 1n, 6n, 0n], __th_24);
  const __th_26 = cons([sym("cmp-r"), 26n, 1n], __th_25);
  const __th_27 = cons([sym("bcond"), "ge", ".Lr5ap_shi"], __th_26);
  const __th_28 = cons([sym("movz"), 24n, 0n, 0n], __th_27);
  const __th_29 = cons([sym("b"), ".Lr5ap_shd"], __th_28);
  const __th_30 = cons([sym("lbl"), ".Lr5ap_shi"], __th_29);
  const __th_31 = cons([sym("movz"), 1n, 56n, 0n], __th_30);
  const __th_32 = cons([sym("sub-r"), 1n, 1n, 26n], __th_31);
  const __th_33 = cons([sym("lslv"), 24n, 24n, 1n], __th_32);
  const __th_34 = cons([sym("lbl"), ".Lr5ap_shd"], __th_33);
  const __th_35 = cons([sym("str-x"), 23n, 31n, 24n], __th_34);
  const __th_36 = cons([sym("str-x"), 24n, 31n, 32n], __th_35);
  const __th_37 = cons([sym("str-x"), 25n, 31n, 40n], __th_36);
  const __th_38 = cons([sym("str-x"), 26n, 31n, 48n], __th_37);
  const __th_39 = cons([sym("ldr-x"), 27n, 20n, 32n], __th_38);
  const __th_40 = cons([sym("ldr-x"), 0n, 20n, 40n], __th_39);
  const __th_41 = cons([sym("str-x"), 0n, 31n, 8n], __th_40);
  const __th_42 = cons([sym("str-w"), 31n, 31n, 60n], __th_41);
  const __th_43 = cons([sym("str-x"), 31n, 31n, 16n], __th_42);
  const __th_44 = cons([sym("add-i"), 21n, 19n, 1456n], __th_43);
  const __th_45 = cons([sym("lbl"), ".Lr5ap_mlp"], __th_44);
  const __th_46 = cons([sym("ldr-x"), 0n, 31n, 16n], __th_45);
  const __th_47 = cons([sym("ldr-x"), 1n, 31n, 8n], __th_46);
  const __th_48 = cons([sym("cmp-r"), 0n, 1n], __th_47);
  const __th_49 = cons([sym("bcond"), "hs", ".Lr5ap_ok"], __th_48);
  const __th_50 = cons([sym("add-i"), 6n, 20n, 984n], __th_49);
  const __th_51 = cons([sym("ldr-rw"), 7n, 6n, 0n, 1n], __th_50);
  const __th_52 = cons([sym("str-w"), 7n, 31n, 56n], __th_51);
  const __th_53 = xaR5aVp8Refill(21n, ".Lr5ap_eof", ".Lr5ap_rfa", __th_52);
  const __th_54 = cons([sym("movz"), 2n, 0n, 0n], __th_53);
  const __th_55 = cons([sym("ubfm"), 0n, 27n, 0n, 0n], __th_54);
  const __th_56 = cons([sym("cbz"), 0n, ".Lr5ap_segd"], __th_55);
  const __th_57 = cons([sym("ubfm"), 0n, 27n, 16n, 23n], __th_56);
  const __th_58 = xaR5aVp8BitJ0(".Lr5ap_sega", ".Lr5ap_psg", __th_57);
  const __th_59 = cons([sym("ubfm"), 0n, 27n, 32n, 39n], __th_58);
  const __th_60 = cons([sym("b"), ".Lr5ap_segb"], __th_59);
  const __th_61 = cons([sym("lbl"), ".Lr5ap_sega"], __th_60);
  const __th_62 = cons([sym("ubfm"), 0n, 27n, 24n, 31n], __th_61);
  const __th_63 = xaR5aVp8BitJ0(".Lr5ap_sga", ".Lr5ap_psa", __th_62);
  const __th_64 = cons([sym("movz"), 2n, 1n, 0n], __th_63);
  const __th_65 = cons([sym("b"), ".Lr5ap_segd"], __th_64);
  const __th_66 = cons([sym("lbl"), ".Lr5ap_sga"], __th_65);
  const __th_67 = cons([sym("movz"), 2n, 0n, 0n], __th_66);
  const __th_68 = cons([sym("b"), ".Lr5ap_segd"], __th_67);
  const __th_69 = cons([sym("lbl"), ".Lr5ap_segb"], __th_68);
  const __th_70 = xaR5aVp8BitJ0(".Lr5ap_sgb", ".Lr5ap_psb", __th_69);
  const __th_71 = cons([sym("movz"), 2n, 3n, 0n], __th_70);
  const __th_72 = cons([sym("b"), ".Lr5ap_segd"], __th_71);
  const __th_73 = cons([sym("lbl"), ".Lr5ap_sgb"], __th_72);
  const __th_74 = cons([sym("movz"), 2n, 2n, 0n], __th_73);
  const __th_75 = cons([sym("lbl"), ".Lr5ap_segd"], __th_74);
  const __th_76 = cons([sym("str-b"), 2n, 21n, 0n], __th_75);
  const __th_77 = cons([sym("movz"), 2n, 0n, 0n], __th_76);
  const __th_78 = cons([sym("ubfm"), 0n, 27n, 1n, 1n], __th_77);
  const __th_79 = cons([sym("cbz"), 0n, ".Lr5ap_skd"], __th_78);
  const __th_80 = cons([sym("ubfm"), 0n, 27n, 8n, 15n], __th_79);
  const __th_81 = xaR5aVp8BitJ0(".Lr5ap_skz", ".Lr5ap_psk", __th_80);
  const __th_82 = cons([sym("movz"), 2n, 1n, 0n], __th_81);
  const __th_83 = cons([sym("b"), ".Lr5ap_skd"], __th_82);
  const __th_84 = cons([sym("lbl"), ".Lr5ap_skz"], __th_83);
  const __th_85 = cons([sym("movz"), 2n, 0n, 0n], __th_84);
  const __th_86 = cons([sym("lbl"), ".Lr5ap_skd"], __th_85);
  const __th_87 = cons([sym("str-b"), 2n, 21n, 1n], __th_86);
  const __th_88 = xaR5aVp8Refill(21n, ".Lr5ap_eof", ".Lr5ap_rfy", __th_87);
  const __th_89 = cons([sym("movz"), 0n, 145n, 0n], __th_88);
  const __th_90 = xaR5aVp8BitJ0(".Lr5ap_i4", ".Lr5ap_pym", __th_89);
  const __th_91 = cons([sym("str-b"), 31n, 21n, 2n], __th_90);
  const __th_92 = cons([sym("movz"), 0n, 156n, 0n], __th_91);
  const __th_93 = xaR5aVp8BitJ0(".Lr5ap_yma", ".Lr5ap_pya", __th_92);
  const __th_94 = cons([sym("movz"), 0n, 128n, 0n], __th_93);
  const __th_95 = cons([sym("b"), ".Lr5ap_ymb"], __th_94);
  const __th_96 = cons([sym("lbl"), ".Lr5ap_yma"], __th_95);
  const __th_97 = cons([sym("movz"), 0n, 163n, 0n], __th_96);
  const __th_98 = xaR5aVp8BitJ0(".Lr5ap_ymz", ".Lr5ap_pyb", __th_97);
  const __th_99 = cons([sym("movz"), 2n, 2n, 0n], __th_98);
  const __th_100 = cons([sym("b"), ".Lr5ap_ymst"], __th_99);
  const __th_101 = cons([sym("lbl"), ".Lr5ap_ymz"], __th_100);
  const __th_102 = cons([sym("movz"), 2n, 0n, 0n], __th_101);
  const __th_103 = cons([sym("b"), ".Lr5ap_ymst"], __th_102);
  const __th_104 = cons([sym("lbl"), ".Lr5ap_ymb"], __th_103);
  const __th_105 = xaR5aVp8BitJ0(".Lr5ap_ymc", ".Lr5ap_pyc", __th_104);
  const __th_106 = cons([sym("movz"), 2n, 1n, 0n], __th_105);
  const __th_107 = cons([sym("b"), ".Lr5ap_ymst"], __th_106);
  const __th_108 = cons([sym("lbl"), ".Lr5ap_ymc"], __th_107);
  const __th_109 = cons([sym("movz"), 2n, 3n, 0n], __th_108);
  const __th_110 = cons([sym("lbl"), ".Lr5ap_ymst"], __th_109);
  const __th_111 = cons([sym("str-b"), 2n, 21n, 4n], __th_110);
  const __th_112 = cons([sym("orr-r-lsl"), 2n, 2n, 2n, 8n], __th_111);
  const __th_113 = cons([sym("orr-r-lsl"), 2n, 2n, 2n, 16n], __th_112);
  const __th_114 = cons([sym("str-w"), 2n, 31n, 60n], __th_113);
  const __th_115 = cons([sym("b"), ".Lr5ap_uv"], __th_114);
  const __th_116 = cons([sym("lbl"), ".Lr5ap_i4"], __th_115);
  const __th_117 = cons([sym("movz"), 0n, 1n, 0n], __th_116);
  const __th_118 = cons([sym("str-b"), 0n, 21n, 2n], __th_117);
  const __th_119 = cons([sym("movz"), 8n, 0n, 0n], __th_118);
  const __th_120 = cons([sym("lbl"), ".Lr5ap_blp"], __th_119);
  const __th_121 = cons([sym("cmp-i"), 8n, 16n], __th_120);
  const __th_122 = cons([sym("bcond"), "hs", ".Lr5ap_uv"], __th_121);
  const __th_123 = cons([sym("ubfm"), 0n, 8n, 0n, 1n], __th_122);
  const __th_124 = cons([sym("add-i"), 6n, 31n, 56n], __th_123);
  const __th_125 = cons([sym("ldr-rb"), 7n, 6n, 0n, 0n], __th_124);
  const __th_126 = cons([sym("cbnz"), 0n, ".Lr5ap_lmok"], __th_125);
  const __th_127 = cons([sym("ubfm"), 1n, 8n, 2n, 3n], __th_126);
  const __th_128 = cons([sym("add-i"), 6n, 31n, 60n], __th_127);
  const __th_129 = cons([sym("ldr-rb"), 9n, 6n, 1n, 0n], __th_128);
  const __th_130 = cons([sym("lbl"), ".Lr5ap_lmok"], __th_129);
  const __th_131 = cons([sym("add-r-lsl"), 0n, 7n, 7n, 2n], __th_130);
  const __th_132 = cons([sym("add-r"), 0n, 0n, 0n], __th_131);
  const __th_133 = cons([sym("add-r"), 0n, 0n, 9n], __th_132);
  const __th_134 = cons([sym("add-r-lsl"), 7n, 0n, 0n, 3n], __th_133);
  const __th_135 = cons([sym("add-r"), 7n, 7n, 20n], __th_134);
  const __th_136 = cons([sym("add-i"), 7n, 7n, 64n], __th_135);
  const __th_137 = xaR5aVp8Refill(8n, ".Lr5ap_eof", ".Lr5ap_rf0", __th_136);
  const __th_138 = cons([sym("ldr-b"), 0n, 7n, 0n], __th_137);
  const __th_139 = xaR5aVp8BitJ0(".Lr5ap_bmdc", ".Lr5ap_pb0", __th_138);
  const __th_140 = cons([sym("movz"), 10n, 1n, 0n], __th_139);
  const __th_141 = cons([sym("lbl"), ".Lr5ap_tlp"], __th_140);
  const __th_142 = xaR5aVp8Refill(8n, ".Lr5ap_eof", ".Lr5ap_rfb", __th_141);
  const __th_143 = cons([sym("ldr-rb"), 0n, 7n, 10n, 0n], __th_142);
  const __th_144 = xaR5aVp8BitJ0(".Lr5ap_bmz", ".Lr5ap_bmo", __th_143);
  const __th_145 = cons([sym("add-i"), 6n, 20n, 965n], __th_144);
  const __th_146 = cons([sym("add-r-lsl"), 6n, 6n, 10n, 1n], __th_145);
  const __th_147 = cons([sym("ldr-b"), 10n, 6n, 0n], __th_146);
  const __th_148 = cons([sym("b"), ".Lr5ap_bmg"], __th_147);
  const __th_149 = cons([sym("lbl"), ".Lr5ap_bmz"], __th_148);
  const __th_150 = cons([sym("add-i"), 6n, 20n, 964n], __th_149);
  const __th_151 = cons([sym("add-r-lsl"), 6n, 6n, 10n, 1n], __th_150);
  const __th_152 = cons([sym("ldr-b"), 10n, 6n, 0n], __th_151);
  const __th_153 = cons([sym("lbl"), ".Lr5ap_bmg"], __th_152);
  const __th_154 = cons([sym("sbfm"), 10n, 10n, 0n, 7n], __th_153);
  const __th_155 = cons([sym("cmp-i"), 10n, 0n], __th_154);
  const __th_156 = cons([sym("bcond"), "gt", ".Lr5ap_tlp"], __th_155);
  const __th_157 = cons([sym("sub-r"), 9n, 31n, 10n], __th_156);
  const __th_158 = cons([sym("b"), ".Lr5ap_bmst"], __th_157);
  const __th_159 = cons([sym("lbl"), ".Lr5ap_bmdc"], __th_158);
  const __th_160 = cons([sym("movz"), 9n, 0n, 0n], __th_159);
  const __th_161 = cons([sym("lbl"), ".Lr5ap_bmst"], __th_160);
  const __th_162 = cons([sym("add-i"), 6n, 21n, 4n], __th_161);
  const __th_163 = cons([sym("str-rb"), 9n, 6n, 8n, 0n], __th_162);
  const __th_164 = cons([sym("ubfm"), 0n, 8n, 0n, 1n], __th_163);
  const __th_165 = cons([sym("add-i"), 6n, 31n, 56n], __th_164);
  const __th_166 = cons([sym("str-rb"), 9n, 6n, 0n, 0n], __th_165);
  const __th_167 = cons([sym("cmp-i"), 0n, 3n], __th_166);
  const __th_168 = cons([sym("bcond"), "ne", ".Lr5ap_bnx"], __th_167);
  const __th_169 = cons([sym("ubfm"), 1n, 8n, 2n, 3n], __th_168);
  const __th_170 = cons([sym("add-i"), 6n, 31n, 60n], __th_169);
  const __th_171 = cons([sym("str-rb"), 9n, 6n, 1n, 0n], __th_170);
  const __th_172 = cons([sym("lbl"), ".Lr5ap_bnx"], __th_171);
  const __th_173 = cons([sym("add-i"), 8n, 8n, 1n], __th_172);
  const __th_174 = cons([sym("b"), ".Lr5ap_blp"], __th_173);
  const __th_175 = cons([sym("lbl"), ".Lr5ap_uv"], __th_174);
  const __th_176 = xaR5aVp8Refill(21n, ".Lr5ap_eof", ".Lr5ap_rfc", __th_175);
  const __th_177 = cons([sym("movz"), 0n, 142n, 0n], __th_176);
  const __th_178 = xaR5aVp8BitJ0(".Lr5ap_uvz", ".Lr5ap_pua", __th_177);
  const __th_179 = cons([sym("movz"), 0n, 114n, 0n], __th_178);
  const __th_180 = xaR5aVp8BitJ0(".Lr5ap_uvv", ".Lr5ap_pub", __th_179);
  const __th_181 = cons([sym("movz"), 0n, 183n, 0n], __th_180);
  const __th_182 = xaR5aVp8BitJ0(".Lr5ap_uvh", ".Lr5ap_puc", __th_181);
  const __th_183 = cons([sym("movz"), 2n, 1n, 0n], __th_182);
  const __th_184 = cons([sym("b"), ".Lr5ap_uvst"], __th_183);
  const __th_185 = cons([sym("lbl"), ".Lr5ap_uvz"], __th_184);
  const __th_186 = cons([sym("movz"), 2n, 0n, 0n], __th_185);
  const __th_187 = cons([sym("b"), ".Lr5ap_uvst"], __th_186);
  const __th_188 = cons([sym("lbl"), ".Lr5ap_uvv"], __th_187);
  const __th_189 = cons([sym("movz"), 2n, 2n, 0n], __th_188);
  const __th_190 = cons([sym("b"), ".Lr5ap_uvst"], __th_189);
  const __th_191 = cons([sym("lbl"), ".Lr5ap_uvh"], __th_190);
  const __th_192 = cons([sym("movz"), 2n, 3n, 0n], __th_191);
  const __th_193 = cons([sym("lbl"), ".Lr5ap_uvst"], __th_192);
  const __th_194 = cons([sym("str-b"), 2n, 21n, 3n], __th_193);
  const __th_195 = cons([sym("add-i"), 21n, 21n, 20n], __th_194);
  const __th_196 = cons([sym("ldr-x"), 0n, 31n, 16n], __th_195);
  const __th_197 = cons([sym("add-i"), 0n, 0n, 1n], __th_196);
  const __th_198 = cons([sym("str-x"), 0n, 31n, 16n], __th_197);
  const __th_199 = cons([sym("b"), ".Lr5ap_mlp"], __th_198);
  const __th_200 = cons([sym("lbl"), ".Lr5ap_eof"], __th_199);
  const __th_201 = cons([sym("ldr-x"), 23n, 31n, 24n], __th_200);
  const __th_202 = cons([sym("ldr-x"), 24n, 31n, 32n], __th_201);
  const __th_203 = cons([sym("ldr-x"), 25n, 31n, 40n], __th_202);
  const __th_204 = cons([sym("ldr-x"), 26n, 31n, 48n], __th_203);
  const __th_205 = cons([sym("movz"), 7n, 2n, 0n], __th_204);
  const __th_206 = cons([sym("b"), ".Lr5ap_fin"], __th_205);
  const __th_207 = cons([sym("lbl"), ".Lr5ap_ok"], __th_206);
  const __th_208 = cons([sym("movz"), 0n, 0n, 0n], __th_207);
  const __th_209 = cons([sym("ldr-x"), 1n, 31n, 8n], __th_208);
  const __th_210 = cons([sym("add-i"), 6n, 19n, 1456n], __th_209);
  const __th_211 = cons([sym("add-i"), 8n, 20n, 984n], __th_210);
  const __th_212 = cons([sym("lbl"), ".Lr5ap_cmtlp"], __th_211);
  const __th_213 = cons([sym("cmp-r"), 0n, 1n], __th_212);
  const __th_214 = cons([sym("bcond"), "hs", ".Lr5ap_cmtdn"], __th_213);
  const __th_215 = cons([sym("ldr-b"), 2n, 6n, 2n], __th_214);
  const __th_216 = cons([sym("cbnz"), 2n, ".Lr5ap_cmti"], __th_215);
  const __th_217 = cons([sym("ldr-b"), 2n, 6n, 4n], __th_216);
  const __th_218 = cons([sym("orr-r-lsl"), 2n, 2n, 2n, 8n], __th_217);
  const __th_219 = cons([sym("orr-r-lsl"), 2n, 2n, 2n, 16n], __th_218);
  const __th_220 = cons([sym("b"), ".Lr5ap_cmtst"], __th_219);
  const __th_221 = cons([sym("lbl"), ".Lr5ap_cmti"], __th_220);
  const __th_222 = cons([sym("ldr-w"), 2n, 6n, 16n], __th_221);
  const __th_223 = cons([sym("lbl"), ".Lr5ap_cmtst"], __th_222);
  const __th_224 = cons([sym("str-w"), 2n, 8n, 0n], __th_223);
  const __th_225 = cons([sym("add-i"), 6n, 6n, 20n], __th_224);
  const __th_226 = cons([sym("add-i"), 8n, 8n, 4n], __th_225);
  const __th_227 = cons([sym("add-i"), 0n, 0n, 1n], __th_226);
  const __th_228 = cons([sym("b"), ".Lr5ap_cmtlp"], __th_227);
  const __th_229 = cons([sym("lbl"), ".Lr5ap_cmtdn"], __th_228);
  const __th_230 = cons([sym("movz"), 7n, 1n, 0n], __th_229);
  const __th_231 = cons([sym("lbl"), ".Lr5ap_fin"], __th_230);
  const __th_232 = cons([sym("movn"), 1n, 6n, 0n], __th_231);
  const __th_233 = cons([sym("cmp-r"), 26n, 1n], __th_232);
  const __th_234 = cons([sym("bcond"), "ge", ".Lr5ap_sho"], __th_233);
  const __th_235 = cons([sym("movz"), 24n, 0n, 0n], __th_234);
  const __th_236 = cons([sym("b"), ".Lr5ap_shod"], __th_235);
  const __th_237 = cons([sym("lbl"), ".Lr5ap_sho"], __th_236);
  const __th_238 = cons([sym("movz"), 1n, 56n, 0n], __th_237);
  const __th_239 = cons([sym("sub-r"), 1n, 1n, 26n], __th_238);
  const __th_240 = cons([sym("lsrv"), 24n, 24n, 1n], __th_239);
  const __th_241 = cons([sym("lbl"), ".Lr5ap_shod"], __th_240);
  const __th_242 = cons([sym("ldr-x"), 2n, 31n, 0n], __th_241);
  const __th_243 = cons([sym("sub-r"), 23n, 23n, 2n], __th_242);
  const __th_244 = cons([sym("add-i"), 25n, 25n, 1n], __th_243);
  const __th_245 = cons([sym("str-x"), 23n, 20n, 0n], __th_244);
  const __th_246 = cons([sym("str-x"), 24n, 20n, 8n], __th_245);
  const __th_247 = cons([sym("str-x"), 25n, 20n, 16n], __th_246);
  const __th_248 = cons([sym("str-x"), 26n, 20n, 24n], __th_247);
  const __th_249 = cons([sym("str-x"), 7n, 20n, 56n], __th_248);
  const __th_250 = cons([sym("ldr-x"), 19n, 31n, 64n], __th_249);
  const __th_251 = cons([sym("ldr-x"), 20n, 31n, 72n], __th_250);
  const __th_252 = cons([sym("ldr-x"), 21n, 31n, 80n], __th_251);
  const __th_253 = cons([sym("ldr-x"), 22n, 31n, 88n], __th_252);
  const __th_254 = cons([sym("ldr-x"), 23n, 31n, 96n], __th_253);
  const __th_255 = cons([sym("ldr-x"), 24n, 31n, 104n], __th_254);
  const __th_256 = cons([sym("ldr-x"), 25n, 31n, 112n], __th_255);
  const __th_257 = cons([sym("ldr-x"), 26n, 31n, 120n], __th_256);
  const __th_258 = cons([sym("ldr-x"), 27n, 31n, 128n], __th_257);
  const __th_259 = cons([sym("add-i"), 31n, 31n, 144n], __th_258);
  const __th_260 = cons([sym("movz"), 0n, 1n, 0n], __th_259);
  return cons([sym("b"), ".Lr5l_exit"], __th_260);
}

/**
 * Emit AArch64 whole-plane / sliding-window VP8 NEON LPF `.Lr5a_vp8_lpfp` (`rt_r5_vp8_lpf_hw` bits16..19 == 11).
 * Calls `.Lr5l_sub` directly in registers (0 AIR FFI overhead per edge!), supports is_y=0/1 and paired U+V!
 * Entry: x0=0xB0000|(is_y<<20)|(mbw<<21)|(rows<<32)|(ft<<43)|(paired<<44), x1=base_p, x2=stride, x3=mp_b.
 */
export function xaR5aVp8LpfPlaneOnto(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_vp8_lpfp"], __th_1);
  const __th_3 = cons([sym("sub-i"), 31n, 31n, 128n], __th_2);
  const __th_4 = cons([sym("str-x"), 19n, 31n, 32n], __th_3);
  const __th_5 = cons([sym("str-x"), 20n, 31n, 40n], __th_4);
  const __th_6 = cons([sym("str-x"), 21n, 31n, 48n], __th_5);
  const __th_7 = cons([sym("str-x"), 22n, 31n, 56n], __th_6);
  const __th_8 = cons([sym("str-x"), 23n, 31n, 64n], __th_7);
  const __th_9 = cons([sym("str-x"), 24n, 31n, 72n], __th_8);
  const __th_10 = cons([sym("str-x"), 25n, 31n, 80n], __th_9);
  const __th_11 = cons([sym("str-x"), 26n, 31n, 88n], __th_10);
  const __th_12 = cons([sym("str-x"), 27n, 31n, 96n], __th_11);
  const __th_13 = cons([sym("str-x"), 30n, 31n, 104n], __th_12);
  const __th_14 = cons([sym("mov-rr"), 19n, 1n], __th_13);
  const __th_15 = cons([sym("mov-rr"), 20n, 2n], __th_14);
  const __th_16 = cons([sym("mov-rr"), 21n, 3n], __th_15);
  const __th_17 = cons([sym("ubfm"), 22n, 0n, 20n, 20n], __th_16);
  const __th_18 = cons([sym("add-i"), 22n, 22n, 1n], __th_17);
  const __th_19 = cons([sym("ubfm"), 22n, 22n, 61n, 60n], __th_18);
  const __th_20 = cons([sym("ubfm"), 23n, 0n, 21n, 31n], __th_19);
  const __th_21 = cons([sym("ubfm"), 24n, 0n, 32n, 42n], __th_20);
  const __th_22 = cons([sym("ubfm"), 25n, 0n, 43n, 43n], __th_21);
  const __th_23 = cons([sym("ubfm"), 26n, 0n, 44n, 44n], __th_22);
  const __th_24 = cons([sym("add-i"), 26n, 26n, 1n], __th_23);
  const __th_25 = cons([sym("movz"), 27n, 0n, 0n], __th_24);
  const __th_26 = cons([sym("lbl"), ".Lr5alp_pl"], __th_25);
  const __th_27 = cons([sym("cmp-r"), 27n, 26n], __th_26);
  const __th_28 = cons([sym("bcond"), "hs", ".Lr5alp_dn"], __th_27);
  const __th_29 = cons([sym("mul"), 6n, 22n, 20n], __th_28);
  const __th_30 = cons([sym("add-r-lsl"), 7n, 6n, 6n, 1n], __th_29);
  const __th_31 = cons([sym("mul"), 7n, 7n, 27n], __th_30);
  const __th_32 = cons([sym("add-r"), 7n, 19n, 7n], __th_31);
  const __th_33 = cons([sym("str-x"), 7n, 31n, 0n], __th_32);
  const __th_34 = cons([sym("str-x"), 31n, 31n, 8n], __th_33);
  const __th_35 = cons([sym("lbl"), ".Lr5alp_ylp"], __th_34);
  const __th_36 = cons([sym("ldr-x"), 6n, 31n, 8n], __th_35);
  const __th_37 = cons([sym("cmp-r"), 6n, 24n], __th_36);
  const __th_38 = cons([sym("bcond"), "hs", ".Lr5alp_pnx"], __th_37);
  const __th_39 = cons([sym("mul"), 7n, 22n, 20n], __th_38);
  const __th_40 = cons([sym("mul"), 7n, 7n, 6n], __th_39);
  const __th_41 = cons([sym("ldr-x"), 8n, 31n, 0n], __th_40);
  const __th_42 = cons([sym("add-r"), 8n, 8n, 7n], __th_41);
  const __th_43 = cons([sym("str-x"), 8n, 31n, 16n], __th_42);
  const __th_44 = cons([sym("str-x"), 31n, 31n, 24n], __th_43);
  const __th_45 = cons([sym("lbl"), ".Lr5alp_xlp"], __th_44);
  const __th_46 = cons([sym("ldr-x"), 6n, 31n, 24n], __th_45);
  const __th_47 = cons([sym("cmp-r"), 6n, 23n], __th_46);
  const __th_48 = cons([sym("bcond"), "hs", ".Lr5alp_ynx"], __th_47);
  const __th_49 = cons([sym("ldr-x"), 7n, 31n, 8n], __th_48);
  const __th_50 = cons([sym("mul"), 7n, 7n, 23n], __th_49);
  const __th_51 = cons([sym("add-r"), 7n, 7n, 6n], __th_50);
  const __th_52 = cons([sym("ubfm"), 7n, 7n, 62n, 61n], __th_51);
  const __th_53 = cons([sym("add-r"), 7n, 21n, 7n], __th_52);
  const __th_54 = cons([sym("ldr-b"), 8n, 7n, 0n], __th_53);
  const __th_55 = cons([sym("cbz"), 8n, ".Lr5alp_xnx"], __th_54);
  const __th_56 = cons([sym("ldr-b"), 9n, 7n, 1n], __th_55);
  const __th_57 = cons([sym("ldr-b"), 10n, 7n, 2n], __th_56);
  const __th_58 = cons([sym("ldr-b"), 11n, 7n, 3n], __th_57);
  const __th_59 = cons([sym("add-r-lsl"), 12n, 9n, 8n, 1n], __th_58);
  const __th_60 = cons([sym("ubfm"), 13n, 12n, 48n, 47n], __th_59);
  const __th_61 = cons([sym("orr-r-lsl"), 13n, 13n, 9n, 8n], __th_60);
  const __th_62 = cons([sym("orr-r"), 13n, 13n, 10n], __th_61);
  const __th_63 = cons([sym("add-i"), 12n, 12n, 4n], __th_62);
  const __th_64 = cons([sym("ubfm"), 14n, 12n, 48n, 47n], __th_63);
  const __th_65 = cons([sym("orr-r-lsl"), 14n, 14n, 9n, 8n], __th_64);
  const __th_66 = cons([sym("orr-r"), 14n, 14n, 10n], __th_65);
  const __th_67 = cons([sym("ldr-x"), 15n, 31n, 16n], __th_66);
  const __th_68 = cons([sym("mul"), 6n, 6n, 22n], __th_67);
  const __th_69 = cons([sym("add-r"), 15n, 15n, 6n], __th_68);
  const __th_70 = cons([sym("str-x"), 15n, 31n, 112n], __th_69);
  const __th_71 = cons([sym("orr-r-lsl"), 13n, 13n, 14n, 24n], __th_70);
  const __th_72 = cons([sym("orr-r-lsl"), 13n, 13n, 11n, 48n], __th_71);
  const __th_73 = cons([sym("str-x"), 13n, 31n, 120n], __th_72);
  const __th_74 = cons([sym("ldr-x"), 6n, 31n, 24n], __th_73);
  const __th_75 = cons([sym("cbz"), 6n, ".Lr5alp_vi"], __th_74);
  const __th_76 = cons([sym("ubfm"), 0n, 22n, 60n, 59n], __th_75);
  const __th_77 = cons([sym("add-i"), 0n, 0n, 1n], __th_76);
  const __th_78 = cons([sym("mov-rr"), 1n, 15n], __th_77);
  const __th_79 = cons([sym("mov-rr"), 2n, 20n], __th_78);
  const __th_80 = cons([sym("mov-rr"), 3n, 14n], __th_79);
  const __th_81 = cons([sym("bl"), ".Lr5l_sub"], __th_80);
  const __th_82 = cons([sym("lbl"), ".Lr5alp_vi"], __th_81);
  const __th_83 = cons([sym("ldr-x"), 13n, 31n, 120n], __th_82);
  const __th_84 = cons([sym("ubfm"), 11n, 13n, 48n, 55n], __th_83);
  const __th_85 = cons([sym("cbnz"), 11n, ".Lr5alp_hm"], __th_84);
  const __th_86 = cons([sym("ubfm"), 0n, 22n, 60n, 59n], __th_85);
  const __th_87 = cons([sym("add-i"), 0n, 0n, 3n], __th_86);
  const __th_88 = cons([sym("ldr-x"), 1n, 31n, 112n], __th_87);
  const __th_89 = cons([sym("add-i"), 1n, 1n, 4n], __th_88);
  const __th_90 = cons([sym("mov-rr"), 2n, 20n], __th_89);
  const __th_91 = cons([sym("ubfm"), 3n, 13n, 0n, 23n], __th_90);
  const __th_92 = cons([sym("bl"), ".Lr5l_sub"], __th_91);
  const __th_93 = cons([sym("cmp-i"), 22n, 16n], __th_92);
  const __th_94 = cons([sym("bcond"), "ne", ".Lr5alp_hm"], __th_93);
  const __th_95 = cons([sym("ubfm"), 0n, 22n, 60n, 59n], __th_94);
  const __th_96 = cons([sym("add-i"), 0n, 0n, 3n], __th_95);
  const __th_97 = cons([sym("ldr-x"), 1n, 31n, 112n], __th_96);
  const __th_98 = cons([sym("add-i"), 1n, 1n, 8n], __th_97);
  const __th_99 = cons([sym("mov-rr"), 2n, 20n], __th_98);
  const __th_100 = cons([sym("ldr-x"), 3n, 31n, 120n], __th_99);
  const __th_101 = cons([sym("ubfm"), 3n, 3n, 0n, 23n], __th_100);
  const __th_102 = cons([sym("bl"), ".Lr5l_sub"], __th_101);
  const __th_103 = cons([sym("ubfm"), 0n, 22n, 60n, 59n], __th_102);
  const __th_104 = cons([sym("add-i"), 0n, 0n, 3n], __th_103);
  const __th_105 = cons([sym("ldr-x"), 1n, 31n, 112n], __th_104);
  const __th_106 = cons([sym("add-i"), 1n, 1n, 12n], __th_105);
  const __th_107 = cons([sym("mov-rr"), 2n, 20n], __th_106);
  const __th_108 = cons([sym("ldr-x"), 3n, 31n, 120n], __th_107);
  const __th_109 = cons([sym("ubfm"), 3n, 3n, 0n, 23n], __th_108);
  const __th_110 = cons([sym("bl"), ".Lr5l_sub"], __th_109);
  const __th_111 = cons([sym("lbl"), ".Lr5alp_hm"], __th_110);
  const __th_112 = cons([sym("ldr-x"), 6n, 31n, 8n], __th_111);
  const __th_113 = cons([sym("orr-r"), 6n, 6n, 25n], __th_112);
  const __th_114 = cons([sym("cbz"), 6n, ".Lr5alp_hi"], __th_113);
  const __th_115 = cons([sym("ubfm"), 0n, 22n, 60n, 59n], __th_114);
  const __th_116 = cons([sym("ldr-x"), 1n, 31n, 112n], __th_115);
  const __th_117 = cons([sym("mov-rr"), 2n, 20n], __th_116);
  const __th_118 = cons([sym("ldr-x"), 3n, 31n, 120n], __th_117);
  const __th_119 = cons([sym("ubfm"), 3n, 3n, 24n, 47n], __th_118);
  const __th_120 = cons([sym("bl"), ".Lr5l_sub"], __th_119);
  const __th_121 = cons([sym("lbl"), ".Lr5alp_hi"], __th_120);
  const __th_122 = cons([sym("ldr-x"), 13n, 31n, 120n], __th_121);
  const __th_123 = cons([sym("ubfm"), 11n, 13n, 48n, 55n], __th_122);
  const __th_124 = cons([sym("cbnz"), 11n, ".Lr5alp_xnx"], __th_123);
  const __th_125 = cons([sym("ubfm"), 0n, 22n, 60n, 59n], __th_124);
  const __th_126 = cons([sym("add-i"), 0n, 0n, 2n], __th_125);
  const __th_127 = cons([sym("ldr-x"), 1n, 31n, 112n], __th_126);
  const __th_128 = cons([sym("add-r-lsl"), 1n, 1n, 20n, 2n], __th_127);
  const __th_129 = cons([sym("mov-rr"), 2n, 20n], __th_128);
  const __th_130 = cons([sym("ubfm"), 3n, 13n, 0n, 23n], __th_129);
  const __th_131 = cons([sym("bl"), ".Lr5l_sub"], __th_130);
  const __th_132 = cons([sym("cmp-i"), 22n, 16n], __th_131);
  const __th_133 = cons([sym("bcond"), "ne", ".Lr5alp_xnx"], __th_132);
  const __th_134 = cons([sym("ubfm"), 0n, 22n, 60n, 59n], __th_133);
  const __th_135 = cons([sym("add-i"), 0n, 0n, 2n], __th_134);
  const __th_136 = cons([sym("ldr-x"), 1n, 31n, 112n], __th_135);
  const __th_137 = cons([sym("add-r-lsl"), 1n, 1n, 20n, 3n], __th_136);
  const __th_138 = cons([sym("mov-rr"), 2n, 20n], __th_137);
  const __th_139 = cons([sym("ldr-x"), 3n, 31n, 120n], __th_138);
  const __th_140 = cons([sym("ubfm"), 3n, 3n, 0n, 23n], __th_139);
  const __th_141 = cons([sym("bl"), ".Lr5l_sub"], __th_140);
  const __th_142 = cons([sym("ubfm"), 0n, 22n, 60n, 59n], __th_141);
  const __th_143 = cons([sym("add-i"), 0n, 0n, 2n], __th_142);
  const __th_144 = cons([sym("ldr-x"), 1n, 31n, 112n], __th_143);
  const __th_145 = cons([sym("add-r-lsl"), 1n, 1n, 20n, 3n], __th_144);
  const __th_146 = cons([sym("add-r-lsl"), 1n, 1n, 20n, 2n], __th_145);
  const __th_147 = cons([sym("mov-rr"), 2n, 20n], __th_146);
  const __th_148 = cons([sym("ldr-x"), 3n, 31n, 120n], __th_147);
  const __th_149 = cons([sym("ubfm"), 3n, 3n, 0n, 23n], __th_148);
  const __th_150 = cons([sym("bl"), ".Lr5l_sub"], __th_149);
  const __th_151 = cons([sym("lbl"), ".Lr5alp_xnx"], __th_150);
  const __th_152 = cons([sym("ldr-x"), 6n, 31n, 24n], __th_151);
  const __th_153 = cons([sym("add-i"), 6n, 6n, 1n], __th_152);
  const __th_154 = cons([sym("str-x"), 6n, 31n, 24n], __th_153);
  const __th_155 = cons([sym("b"), ".Lr5alp_xlp"], __th_154);
  const __th_156 = cons([sym("lbl"), ".Lr5alp_ynx"], __th_155);
  const __th_157 = cons([sym("ldr-x"), 6n, 31n, 8n], __th_156);
  const __th_158 = cons([sym("add-i"), 6n, 6n, 1n], __th_157);
  const __th_159 = cons([sym("str-x"), 6n, 31n, 8n], __th_158);
  const __th_160 = cons([sym("b"), ".Lr5alp_ylp"], __th_159);
  const __th_161 = cons([sym("lbl"), ".Lr5alp_pnx"], __th_160);
  const __th_162 = cons([sym("add-i"), 27n, 27n, 1n], __th_161);
  const __th_163 = cons([sym("b"), ".Lr5alp_pl"], __th_162);
  const __th_164 = cons([sym("lbl"), ".Lr5alp_dn"], __th_163);
  const __th_165 = cons([sym("ldr-x"), 19n, 31n, 32n], __th_164);
  const __th_166 = cons([sym("ldr-x"), 20n, 31n, 40n], __th_165);
  const __th_167 = cons([sym("ldr-x"), 21n, 31n, 48n], __th_166);
  const __th_168 = cons([sym("ldr-x"), 22n, 31n, 56n], __th_167);
  const __th_169 = cons([sym("ldr-x"), 23n, 31n, 64n], __th_168);
  const __th_170 = cons([sym("ldr-x"), 24n, 31n, 72n], __th_169);
  const __th_171 = cons([sym("ldr-x"), 25n, 31n, 80n], __th_170);
  const __th_172 = cons([sym("ldr-x"), 26n, 31n, 88n], __th_171);
  const __th_173 = cons([sym("ldr-x"), 27n, 31n, 96n], __th_172);
  const __th_174 = cons([sym("ldr-x"), 30n, 31n, 104n], __th_173);
  const __th_175 = cons([sym("add-i"), 31n, 31n, 128n], __th_174);
  const __th_176 = cons([sym("movz"), 0n, 1n, 0n], __th_175);
  return cons([sym("b"), ".Lr5l_exit"], __th_176);
}

/** Emit branchless ARMv8 VP8 bool bit decode returning 0/1 in x2 using 1-cycle `clz w1, w25`. Clobbers x0, x1, x2, x6. */
// local
function xaR5aVp8BoolVal(pfx: unknown, acc: unknown): unknown {
  const lo = (pfx + "_o");
  const ld = (pfx + "_d");
  const __th_1 = acc;
  const __th_2 = cons([sym("mul"), 0n, 0n, 25n], __th_1);
  const __th_3 = cons([sym("ubfm"), 0n, 0n, 8n, 63n], __th_2);
  const __th_4 = cons([sym("ubfm"), 1n, 24n, 56n, 63n], __th_3);
  const __th_5 = cons([sym("cmp-r"), 1n, 0n], __th_4);
  const __th_6 = cons([sym("bcond"), "hi", lo], __th_5);
  const __th_7 = cons([sym("add-i"), 25n, 0n, 1n], __th_6);
  const __th_8 = cons([sym("movz"), 2n, 0n, 0n], __th_7);
  const __th_9 = cons([sym("b"), ld], __th_8);
  const __th_10 = cons([sym("lbl"), lo], __th_9);
  const __th_11 = cons([sym("sub-r"), 25n, 25n, 0n], __th_10);
  const __th_12 = cons([sym("add-i"), 0n, 0n, 1n], __th_11);
  const __th_13 = cons([sym("ubfm"), 0n, 0n, 8n, 7n], __th_12);
  const __th_14 = cons([sym("sub-r"), 24n, 24n, 0n], __th_13);
  const __th_15 = cons([sym("movz"), 2n, 1n, 0n], __th_14);
  const __th_16 = cons([sym("lbl"), ld], __th_15);
  const __th_17 = cons([sym("raw-u32"), 1522537249n], __th_16);
  const __th_18 = cons([sym("sub-i"), 1n, 1n, 24n], __th_17);
  const __th_19 = cons([sym("lslv"), 25n, 25n, 1n], __th_18);
  const __th_20 = cons([sym("sub-i"), 25n, 25n, 1n], __th_19);
  const __th_21 = cons([sym("lslv"), 24n, 24n, 1n], __th_20);
  return cons([sym("sub-r"), 26n, 26n, 1n], __th_21);
}

/**
 * Emit exact RFC 6386 single-block VP8 token decoder `.Lr5a_vf_dec` (called by branch from Lr5a_vp8_res).
 * Inputs: x8=first_k(0/1), x9=ctx*11, x10=probs_base, x20=v8tab, x22=s_lim, x23=src_p, x24=val, x25=rng_m1, x26=bits.
 * Stack [sp+120]=cptr, [sp+128]=dq_dc, [sp+136]=dq_ac. Returns eob in x8 via `.Lr5a_vf_bret` (or jumps `.Lr5a_vf_eof`).
 */
// local
function xaR5aVp8DecBlk(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_vf_dec"], __th_1);
  const __th_3 = xaR5aVp8Refill(22n, ".Lr5a_vf_eof", ".Lr5a_vd_rff", __th_2);
  const __th_4 = cons([sym("add-i"), 7n, 20n, 1328n], __th_3);
  const __th_5 = cons([sym("ldr-rb"), 7n, 7n, 8n, 0n], __th_4);
  const __th_6 = cons([sym("add-r"), 7n, 7n, 9n], __th_5);
  const __th_7 = cons([sym("add-r"), 7n, 7n, 10n], __th_6);
  const __th_8 = cons([sym("ldr-b"), 0n, 7n, 0n], __th_7);
  const __th_9 = xaR5aVp8BitJ0(".Lr5a_vf_bret", ".Lr5a_vd_pzf", __th_8);
  const __th_10 = cons([sym("ldr-x"), 1n, 31n, 120n], __th_9);
  const __th_11 = cons([sym("str-x"), 31n, 1n, 0n], __th_10);
  const __th_12 = cons([sym("str-x"), 31n, 1n, 8n], __th_11);
  const __th_13 = cons([sym("str-x"), 31n, 1n, 16n], __th_12);
  const __th_14 = cons([sym("str-x"), 31n, 1n, 24n], __th_13);
  const __th_15 = cons([sym("b"), ".Lr5a_vd_cbpa"], __th_14);
  const __th_16 = cons([sym("lbl"), ".Lr5a_vd_cblp"], __th_15);
  const __th_17 = cons([sym("cmp-i"), 8n, 16n], __th_16);
  const __th_18 = cons([sym("bcond"), "hs", ".Lr5a_vf_bret"], __th_17);
  const __th_19 = xaR5aVp8Refill(22n, ".Lr5a_vf_eof", ".Lr5a_vd_rfa", __th_18);
  const __th_20 = cons([sym("add-i"), 7n, 20n, 1328n], __th_19);
  const __th_21 = cons([sym("ldr-rb"), 7n, 7n, 8n, 0n], __th_20);
  const __th_22 = cons([sym("add-r"), 7n, 7n, 9n], __th_21);
  const __th_23 = cons([sym("add-r"), 7n, 7n, 10n], __th_22);
  const __th_24 = cons([sym("ldr-b"), 0n, 7n, 0n], __th_23);
  const __th_25 = xaR5aVp8BitJ0(".Lr5a_vf_bret", ".Lr5a_vd_pza", __th_24);
  const __th_26 = cons([sym("lbl"), ".Lr5a_vd_cbpa"], __th_25);
  const __th_27 = cons([sym("ldr-b"), 0n, 7n, 1n], __th_26);
  const __th_28 = xaR5aVp8BitJ0(".Lr5a_vd_cbz", ".Lr5a_vd_pzb", __th_27);
  const __th_29 = cons([sym("ldr-b"), 0n, 7n, 2n], __th_28);
  const __th_30 = xaR5aVp8BitJ0(".Lr5a_vd_cbone", ".Lr5a_vd_pzc", __th_29);
  const __th_31 = cons([sym("movz"), 9n, 22n, 0n], __th_30);
  const __th_32 = cons([sym("b"), ".Lr5a_vd_cbgea"], __th_31);
  const __th_33 = cons([sym("lbl"), ".Lr5a_vd_cbz"], __th_32);
  const __th_34 = cons([sym("add-i"), 8n, 8n, 1n], __th_33);
  const __th_35 = cons([sym("cmp-i"), 8n, 16n], __th_34);
  const __th_36 = cons([sym("bcond"), "hs", ".Lr5a_vf_bret"], __th_35);
  const __th_37 = xaR5aVp8Refill(15n, ".Lr5a_vf_eof", ".Lr5a_vd_rfe", __th_36);
  const __th_38 = cons([sym("add-i"), 7n, 20n, 1328n], __th_37);
  const __th_39 = cons([sym("ldr-rb"), 7n, 7n, 8n, 0n], __th_38);
  const __th_40 = cons([sym("add-r"), 7n, 7n, 10n], __th_39);
  const __th_41 = cons([sym("b"), ".Lr5a_vd_cbpa"], __th_40);
  const __th_42 = cons([sym("lbl"), ".Lr5a_vd_cbone"], __th_41);
  const __th_43 = cons([sym("movz"), 9n, 11n, 0n], __th_42);
  const __th_44 = cons([sym("ldr-x"), 11n, 31n, 136n], __th_43);
  const __th_45 = cons([sym("cbnz"), 8n, ".Lr5a_vd_rfo"], __th_44);
  const __th_46 = cons([sym("ldr-x"), 11n, 31n, 128n], __th_45);
  const __th_47 = cons([sym("b"), ".Lr5a_vd_rfo"], __th_46);
  const __th_48 = cons([sym("lbl"), ".Lr5a_vd_cbgea"], __th_47);
  const __th_49 = xaR5aVp8Refill(22n, ".Lr5a_vf_eof", ".Lr5a_vd_rfg", __th_48);
  const __th_50 = cons([sym("ldr-b"), 0n, 7n, 3n], __th_49);
  const __th_51 = xaR5aVp8BitJ0(".Lr5a_vd_cbtfa", ".Lr5a_vd_pda", __th_50);
  const __th_52 = cons([sym("b"), ".Lr5a_vd_cbgeb"], __th_51);
  const __th_53 = cons([sym("lbl"), ".Lr5a_vd_cbtfa"], __th_52);
  const __th_54 = cons([sym("ldr-b"), 0n, 7n, 4n], __th_53);
  const __th_55 = xaR5aVp8BitJ0(".Lr5a_vd_cbtw", ".Lr5a_vd_pdb", __th_54);
  const __th_56 = cons([sym("ldr-b"), 0n, 7n, 5n], __th_55);
  const __th_57 = cons([sym("b"), ".Lr5a_vd_cbtf"], __th_56);
  const __th_58 = cons([sym("lbl"), ".Lr5a_vd_cbtw"], __th_57);
  const __th_59 = cons([sym("movz"), 11n, 2n, 0n], __th_58);
  const __th_60 = cons([sym("b"), ".Lr5a_vd_sign"], __th_59);
  const __th_61 = cons([sym("lbl"), ".Lr5a_vd_cbtf"], __th_60);
  const __th_62 = xaR5aVp8BitJ0(".Lr5a_vd_cbth", ".Lr5a_vd_pdc", __th_61);
  const __th_63 = cons([sym("movz"), 11n, 4n, 0n], __th_62);
  const __th_64 = cons([sym("b"), ".Lr5a_vd_sign"], __th_63);
  const __th_65 = cons([sym("lbl"), ".Lr5a_vd_cbth"], __th_64);
  const __th_66 = cons([sym("movz"), 11n, 3n, 0n], __th_65);
  const __th_67 = cons([sym("b"), ".Lr5a_vd_sign"], __th_66);
  const __th_68 = cons([sym("lbl"), ".Lr5a_vd_cbgeb"], __th_67);
  const __th_69 = xaR5aVp8Refill(22n, ".Lr5a_vf_eof", ".Lr5a_vd_rfb", __th_68);
  const __th_70 = cons([sym("ldr-b"), 0n, 7n, 6n], __th_69);
  const __th_71 = xaR5aVp8BitJ0(".Lr5a_vd_cbfx", ".Lr5a_vd_pdd", __th_70);
  const __th_72 = cons([sym("b"), ".Lr5a_vd_cbcat"], __th_71);
  const __th_73 = cons([sym("lbl"), ".Lr5a_vd_cbfx"], __th_72);
  const __th_74 = cons([sym("ldr-b"), 0n, 7n, 7n], __th_73);
  const __th_75 = xaR5aVp8BitJ0(".Lr5a_vd_cbfs", ".Lr5a_vd_pde", __th_74);
  const __th_76 = cons([sym("b"), ".Lr5a_vd_cbst"], __th_75);
  const __th_77 = cons([sym("lbl"), ".Lr5a_vd_cbfs"], __th_76);
  const __th_78 = cons([sym("movz"), 0n, 159n, 0n], __th_77);
  const __th_79 = xaR5aVp8BitJ0(".Lr5a_vd_cbfv", ".Lr5a_vd_pdf", __th_78);
  const __th_80 = cons([sym("movz"), 11n, 6n, 0n], __th_79);
  const __th_81 = cons([sym("b"), ".Lr5a_vd_sign"], __th_80);
  const __th_82 = cons([sym("lbl"), ".Lr5a_vd_cbfv"], __th_81);
  const __th_83 = cons([sym("movz"), 11n, 5n, 0n], __th_82);
  const __th_84 = cons([sym("b"), ".Lr5a_vd_sign"], __th_83);
  const __th_85 = cons([sym("lbl"), ".Lr5a_vd_cbst"], __th_84);
  const __th_86 = xaR5aVp8Refill(22n, ".Lr5a_vf_eof", ".Lr5a_vd_rfh", __th_85);
  const __th_87 = cons([sym("movz"), 0n, 165n, 0n], __th_86);
  const __th_88 = xaR5aVp8BoolVal(".Lr5a_vd_c2a", __th_87);
  const __th_89 = cons([sym("add-r"), 11n, 2n, 2n], __th_88);
  const __th_90 = cons([sym("add-i"), 11n, 11n, 7n], __th_89);
  const __th_91 = cons([sym("movz"), 0n, 145n, 0n], __th_90);
  const __th_92 = xaR5aVp8BoolVal(".Lr5a_vd_c2b", __th_91);
  const __th_93 = cons([sym("add-r"), 11n, 11n, 2n], __th_92);
  const __th_94 = cons([sym("b"), ".Lr5a_vd_sign"], __th_93);
  const __th_95 = cons([sym("lbl"), ".Lr5a_vd_cbcat"], __th_94);
  const __th_96 = cons([sym("ldr-b"), 0n, 7n, 8n], __th_95);
  const __th_97 = xaR5aVp8BoolVal(".Lr5a_vd_cca", __th_96);
  const __th_98 = cons([sym("mov-rr"), 12n, 2n], __th_97);
  const __th_99 = cons([sym("add-r"), 7n, 7n, 2n], __th_98);
  const __th_100 = cons([sym("ldr-b"), 0n, 7n, 9n], __th_99);
  const __th_101 = xaR5aVp8BoolVal(".Lr5a_vd_ccb", __th_100);
  const __th_102 = cons([sym("add-r-lsl"), 12n, 2n, 12n, 1n], __th_101);
  const __th_103 = cons([sym("cbnz"), 12n, ".Lr5a_vd_ctb"], __th_102);
  const __th_104 = cons([sym("movz"), 7n, 1376n, 0n], __th_103);
  const __th_105 = cons([sym("movz"), 13n, 3n, 0n], __th_104);
  const __th_106 = cons([sym("movz"), 14n, 11n, 0n], __th_105);
  const __th_107 = cons([sym("b"), ".Lr5a_vd_ctgo"], __th_106);
  const __th_108 = cons([sym("lbl"), ".Lr5a_vd_ctb"], __th_107);
  const __th_109 = cons([sym("cmp-i"), 12n, 1n], __th_108);
  const __th_110 = cons([sym("bcond"), "ne", ".Lr5a_vd_ctc"], __th_109);
  const __th_111 = cons([sym("movz"), 7n, 1380n, 0n], __th_110);
  const __th_112 = cons([sym("movz"), 13n, 4n, 0n], __th_111);
  const __th_113 = cons([sym("movz"), 14n, 19n, 0n], __th_112);
  const __th_114 = cons([sym("b"), ".Lr5a_vd_ctgo"], __th_113);
  const __th_115 = cons([sym("lbl"), ".Lr5a_vd_ctc"], __th_114);
  const __th_116 = cons([sym("cmp-i"), 12n, 2n], __th_115);
  const __th_117 = cons([sym("bcond"), "ne", ".Lr5a_vd_ctd"], __th_116);
  const __th_118 = cons([sym("movz"), 7n, 1384n, 0n], __th_117);
  const __th_119 = cons([sym("movz"), 13n, 5n, 0n], __th_118);
  const __th_120 = cons([sym("movz"), 14n, 35n, 0n], __th_119);
  const __th_121 = cons([sym("b"), ".Lr5a_vd_ctgo"], __th_120);
  const __th_122 = cons([sym("lbl"), ".Lr5a_vd_ctd"], __th_121);
  const __th_123 = cons([sym("movz"), 7n, 1392n, 0n], __th_122);
  const __th_124 = cons([sym("movz"), 13n, 11n, 0n], __th_123);
  const __th_125 = cons([sym("movz"), 14n, 67n, 0n], __th_124);
  const __th_126 = cons([sym("lbl"), ".Lr5a_vd_ctgo"], __th_125);
  const __th_127 = cons([sym("add-r"), 7n, 7n, 20n], __th_126);
  const __th_128 = cons([sym("movz"), 11n, 0n, 0n], __th_127);
  const __th_129 = cons([sym("lbl"), ".Lr5a_vd_ctlp"], __th_128);
  const __th_130 = cons([sym("cbz"), 13n, ".Lr5a_vd_ctdn"], __th_129);
  const __th_131 = cons([sym("sub-i"), 13n, 13n, 1n], __th_130);
  const __th_132 = xaR5aVp8Refill(22n, ".Lr5a_vf_eof", ".Lr5a_vd_rfc", __th_131);
  const __th_133 = cons([sym("ldr-b"), 0n, 7n, 0n], __th_132);
  const __th_134 = cons([sym("add-i"), 7n, 7n, 1n], __th_133);
  const __th_135 = xaR5aVp8BoolVal(".Lr5a_vd_ctb1", __th_134);
  const __th_136 = cons([sym("add-r-lsl"), 11n, 2n, 11n, 1n], __th_135);
  const __th_137 = cons([sym("b"), ".Lr5a_vd_ctlp"], __th_136);
  const __th_138 = cons([sym("lbl"), ".Lr5a_vd_ctdn"], __th_137);
  const __th_139 = cons([sym("add-r"), 11n, 11n, 14n], __th_138);
  const __th_140 = cons([sym("lbl"), ".Lr5a_vd_sign"], __th_139);
  const __th_141 = xaR5aVp8Refill(22n, ".Lr5a_vf_eof", ".Lr5a_vd_rfd", __th_140);
  const __th_142 = cons([sym("ldr-x"), 0n, 31n, 136n], __th_141);
  const __th_143 = cons([sym("cbnz"), 8n, ".Lr5a_vd_dq"], __th_142);
  const __th_144 = cons([sym("ldr-x"), 0n, 31n, 128n], __th_143);
  const __th_145 = cons([sym("lbl"), ".Lr5a_vd_dq"], __th_144);
  const __th_146 = cons([sym("mul"), 11n, 11n, 0n], __th_145);
  const __th_147 = cons([sym("lbl"), ".Lr5a_vd_rfo"], __th_146);
  const __th_148 = cons([sym("ubfm"), 6n, 25n, 1n, 63n], __th_147);
  const __th_149 = cons([sym("sub-r"), 0n, 25n, 6n], __th_148);
  const __th_150 = cons([sym("sub-i"), 0n, 0n, 1n], __th_149);
  const __th_151 = cons([sym("add-i"), 1n, 6n, 1n], __th_150);
  const __th_152 = cons([sym("ubfm"), 1n, 1n, 8n, 7n], __th_151);
  const __th_153 = cons([sym("cmp-r"), 24n, 1n], __th_152);
  const __th_154 = cons([sym("bcond"), "lo", ".Lr5a_vd_sp"], __th_153);
  const __th_155 = cons([sym("sub-r"), 24n, 24n, 1n], __th_154);
  const __th_156 = cons([sym("mov-rr"), 25n, 0n], __th_155);
  const __th_157 = cons([sym("sub-r"), 11n, 31n, 11n], __th_156);
  const __th_158 = cons([sym("b"), ".Lr5a_vd_sn"], __th_157);
  const __th_159 = cons([sym("lbl"), ".Lr5a_vd_sp"], __th_158);
  const __th_160 = cons([sym("mov-rr"), 25n, 6n], __th_159);
  const __th_161 = cons([sym("lbl"), ".Lr5a_vd_sn"], __th_160);
  const __th_162 = cons([sym("add-r"), 25n, 25n, 25n], __th_161);
  const __th_163 = cons([sym("add-i"), 25n, 25n, 1n], __th_162);
  const __th_164 = cons([sym("add-r"), 24n, 24n, 24n], __th_163);
  const __th_165 = cons([sym("sub-i"), 26n, 26n, 1n], __th_164);
  const __th_166 = cons([sym("add-i"), 6n, 20n, 1312n], __th_165);
  const __th_167 = cons([sym("ldr-rb"), 6n, 6n, 8n, 0n], __th_166);
  const __th_168 = cons([sym("ldr-x"), 2n, 31n, 120n], __th_167);
  const __th_169 = cons([sym("add-r-lsl"), 2n, 2n, 6n, 1n], __th_168);
  const __th_170 = cons([sym("str-h"), 11n, 2n, 0n], __th_169);
  const __th_171 = cons([sym("add-i"), 8n, 8n, 1n], __th_170);
  return cons([sym("b"), ".Lr5a_vd_cblp"], __th_171);
}

/**
 * Emit exact RFC 6386 4x4 VP8 IDCT add `.Lr5a_vi_sub(x0=cptr, x1=dst, x2=stride, x3=eob)`.
 * Frameless DC-only fast path (eob <= 1) + exact overflow-free 32-bit RFC 6386 mul1/mul2 full 4x4 IDCT!
 */
// local
function xaR5aVp8IdctOne(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_vi_sub"], __th_1);
  const __th_3 = cons([sym("ldr-h"), 4n, 0n, 0n], __th_2);
  const __th_4 = cons([sym("sbfm"), 4n, 4n, 0n, 15n], __th_3);
  const __th_5 = cons([sym("cmp-i"), 3n, 1n], __th_4);
  const __th_6 = cons([sym("bcond"), "gt", ".Lr5a_vi_full"], __th_5);
  const __th_7 = cons([sym("add-i"), 4n, 4n, 4n], __th_6);
  const __th_8 = cons([sym("sbfm"), 4n, 4n, 3n, 63n], __th_7);
  const __th_9 = cons([sym("cbz"), 4n, ".Lr5a_vi_zret"], __th_8);
  const __th_10 = cons([sym("movz"), 5n, 4n, 0n], __th_9);
  const __th_11 = cons([sym("lbl"), ".Lr5a_vi_dcr"], __th_10);
  const __th_12 = cons([sym("movz"), 6n, 0n, 0n], __th_11);
  const __th_13 = cons([sym("lbl"), ".Lr5a_vi_dcc"], __th_12);
  const __th_14 = cons([sym("ldr-rb"), 7n, 1n, 6n, 0n], __th_13);
  const __th_15 = cons([sym("add-r"), 7n, 7n, 4n], __th_14);
  const __th_16 = cons([sym("cmp-i"), 7n, 0n], __th_15);
  const __th_17 = cons([sym("bcond"), "ge", ".Lr5a_vi_d0"], __th_16);
  const __th_18 = cons([sym("movz"), 7n, 0n, 0n], __th_17);
  const __th_19 = cons([sym("lbl"), ".Lr5a_vi_d0"], __th_18);
  const __th_20 = cons([sym("cmp-i"), 7n, 255n], __th_19);
  const __th_21 = cons([sym("bcond"), "le", ".Lr5a_vi_d1"], __th_20);
  const __th_22 = cons([sym("movz"), 7n, 255n, 0n], __th_21);
  const __th_23 = cons([sym("lbl"), ".Lr5a_vi_d1"], __th_22);
  const __th_24 = cons([sym("str-rb"), 7n, 1n, 6n, 0n], __th_23);
  const __th_25 = cons([sym("add-i"), 6n, 6n, 1n], __th_24);
  const __th_26 = cons([sym("cmp-i"), 6n, 4n], __th_25);
  const __th_27 = cons([sym("bcond"), "lo", ".Lr5a_vi_dcc"], __th_26);
  const __th_28 = cons([sym("add-r"), 1n, 1n, 2n], __th_27);
  const __th_29 = cons([sym("sub-i"), 5n, 5n, 1n], __th_28);
  const __th_30 = cons([sym("cbnz"), 5n, ".Lr5a_vi_dcr"], __th_29);
  const __th_31 = cons([sym("lbl"), ".Lr5a_vi_zret"], __th_30);
  const __th_32 = cons([sym("ret")], __th_31);
  const __th_33 = cons([sym("lbl"), ".Lr5a_vi_full"], __th_32);
  const __th_34 = cons([sym("sub-i"), 31n, 31n, 64n], __th_33);
  const __th_35 = cons([sym("movz"), 14n, 20091n, 0n], __th_34);
  const __th_36 = cons([sym("movz"), 15n, 35468n, 0n], __th_35);
  const __th_37 = cons([sym("movz"), 5n, 0n, 0n], __th_36);
  const __th_38 = cons([sym("lbl"), ".Lr5a_vi_v"], __th_37);
  const __th_39 = cons([sym("add-r-lsl"), 6n, 0n, 5n, 1n], __th_38);
  const __th_40 = cons([sym("ldr-h"), 7n, 6n, 0n], __th_39);
  const __th_41 = cons([sym("sbfm"), 7n, 7n, 0n, 15n], __th_40);
  const __th_42 = cons([sym("ldr-h"), 8n, 6n, 8n], __th_41);
  const __th_43 = cons([sym("sbfm"), 8n, 8n, 0n, 15n], __th_42);
  const __th_44 = cons([sym("ldr-h"), 9n, 6n, 16n], __th_43);
  const __th_45 = cons([sym("sbfm"), 9n, 9n, 0n, 15n], __th_44);
  const __th_46 = cons([sym("ldr-h"), 10n, 6n, 24n], __th_45);
  const __th_47 = cons([sym("sbfm"), 10n, 10n, 0n, 15n], __th_46);
  const __th_48 = cons([sym("add-r"), 11n, 7n, 9n], __th_47);
  const __th_49 = cons([sym("sub-r"), 12n, 7n, 9n], __th_48);
  const __th_50 = cons([sym("mul"), 13n, 8n, 15n], __th_49);
  const __th_51 = cons([sym("sbfm"), 13n, 13n, 16n, 63n], __th_50);
  const __th_52 = cons([sym("mul"), 4n, 10n, 14n], __th_51);
  const __th_53 = cons([sym("sbfm"), 4n, 4n, 16n, 63n], __th_52);
  const __th_54 = cons([sym("add-r"), 4n, 4n, 10n], __th_53);
  const __th_55 = cons([sym("sub-r"), 13n, 13n, 4n], __th_54);
  const __th_56 = cons([sym("mul"), 7n, 8n, 14n], __th_55);
  const __th_57 = cons([sym("sbfm"), 7n, 7n, 16n, 63n], __th_56);
  const __th_58 = cons([sym("add-r"), 7n, 7n, 8n], __th_57);
  const __th_59 = cons([sym("mul"), 4n, 10n, 15n], __th_58);
  const __th_60 = cons([sym("sbfm"), 4n, 4n, 16n, 63n], __th_59);
  const __th_61 = cons([sym("add-r"), 7n, 7n, 4n], __th_60);
  const __th_62 = cons([sym("add-i"), 6n, 31n, 0n], __th_61);
  const __th_63 = cons([sym("add-r-lsl"), 6n, 6n, 5n, 2n], __th_62);
  const __th_64 = cons([sym("add-r"), 4n, 11n, 7n], __th_63);
  const __th_65 = cons([sym("str-w"), 4n, 6n, 0n], __th_64);
  const __th_66 = cons([sym("add-r"), 4n, 12n, 13n], __th_65);
  const __th_67 = cons([sym("str-w"), 4n, 6n, 16n], __th_66);
  const __th_68 = cons([sym("sub-r"), 4n, 12n, 13n], __th_67);
  const __th_69 = cons([sym("str-w"), 4n, 6n, 32n], __th_68);
  const __th_70 = cons([sym("sub-r"), 4n, 11n, 7n], __th_69);
  const __th_71 = cons([sym("str-w"), 4n, 6n, 48n], __th_70);
  const __th_72 = cons([sym("add-i"), 5n, 5n, 1n], __th_71);
  const __th_73 = cons([sym("cmp-i"), 5n, 4n], __th_72);
  const __th_74 = cons([sym("bcond"), "lo", ".Lr5a_vi_v"], __th_73);
  const __th_75 = cons([sym("movz"), 5n, 0n, 0n], __th_74);
  const __th_76 = cons([sym("lbl"), ".Lr5a_vi_h"], __th_75);
  const __th_77 = cons([sym("add-i"), 6n, 31n, 0n], __th_76);
  const __th_78 = cons([sym("add-r-lsl"), 6n, 6n, 5n, 4n], __th_77);
  const __th_79 = cons([sym("ldr-w"), 7n, 6n, 0n], __th_78);
  const __th_80 = cons([sym("sbfm"), 7n, 7n, 0n, 31n], __th_79);
  const __th_81 = cons([sym("add-i"), 7n, 7n, 4n], __th_80);
  const __th_82 = cons([sym("ldr-w"), 8n, 6n, 4n], __th_81);
  const __th_83 = cons([sym("sbfm"), 8n, 8n, 0n, 31n], __th_82);
  const __th_84 = cons([sym("ldr-w"), 9n, 6n, 8n], __th_83);
  const __th_85 = cons([sym("sbfm"), 9n, 9n, 0n, 31n], __th_84);
  const __th_86 = cons([sym("ldr-w"), 10n, 6n, 12n], __th_85);
  const __th_87 = cons([sym("sbfm"), 10n, 10n, 0n, 31n], __th_86);
  const __th_88 = cons([sym("add-r"), 11n, 7n, 9n], __th_87);
  const __th_89 = cons([sym("sub-r"), 12n, 7n, 9n], __th_88);
  const __th_90 = cons([sym("mul"), 13n, 8n, 15n], __th_89);
  const __th_91 = cons([sym("sbfm"), 13n, 13n, 16n, 63n], __th_90);
  const __th_92 = cons([sym("mul"), 4n, 10n, 14n], __th_91);
  const __th_93 = cons([sym("sbfm"), 4n, 4n, 16n, 63n], __th_92);
  const __th_94 = cons([sym("add-r"), 4n, 4n, 10n], __th_93);
  const __th_95 = cons([sym("sub-r"), 13n, 13n, 4n], __th_94);
  const __th_96 = cons([sym("mul"), 7n, 8n, 14n], __th_95);
  const __th_97 = cons([sym("sbfm"), 7n, 7n, 16n, 63n], __th_96);
  const __th_98 = cons([sym("add-r"), 7n, 7n, 8n], __th_97);
  const __th_99 = cons([sym("mul"), 4n, 10n, 15n], __th_98);
  const __th_100 = cons([sym("sbfm"), 4n, 4n, 16n, 63n], __th_99);
  const __th_101 = cons([sym("add-r"), 7n, 7n, 4n], __th_100);
  const __th_102 = cons([sym("add-r"), 8n, 11n, 7n], __th_101);
  const __th_103 = cons([sym("sbfm"), 8n, 8n, 3n, 63n], __th_102);
  const __th_104 = cons([sym("add-r"), 9n, 12n, 13n], __th_103);
  const __th_105 = cons([sym("sbfm"), 9n, 9n, 3n, 63n], __th_104);
  const __th_106 = cons([sym("sub-r"), 10n, 12n, 13n], __th_105);
  const __th_107 = cons([sym("sbfm"), 10n, 10n, 3n, 63n], __th_106);
  const __th_108 = cons([sym("sub-r"), 11n, 11n, 7n], __th_107);
  const __th_109 = cons([sym("sbfm"), 11n, 11n, 3n, 63n], __th_108);
  const __th_110 = cons([sym("ldr-b"), 4n, 1n, 0n], __th_109);
  const __th_111 = cons([sym("add-r"), 4n, 4n, 8n], __th_110);
  const __th_112 = cons([sym("cmp-i"), 4n, 0n], __th_111);
  const __th_113 = cons([sym("bcond"), "ge", ".Lr5a_vh0a"], __th_112);
  const __th_114 = cons([sym("movz"), 4n, 0n, 0n], __th_113);
  const __th_115 = cons([sym("lbl"), ".Lr5a_vh0a"], __th_114);
  const __th_116 = cons([sym("cmp-i"), 4n, 255n], __th_115);
  const __th_117 = cons([sym("bcond"), "le", ".Lr5a_vh0b"], __th_116);
  const __th_118 = cons([sym("movz"), 4n, 255n, 0n], __th_117);
  const __th_119 = cons([sym("lbl"), ".Lr5a_vh0b"], __th_118);
  const __th_120 = cons([sym("str-b"), 4n, 1n, 0n], __th_119);
  const __th_121 = cons([sym("ldr-b"), 4n, 1n, 1n], __th_120);
  const __th_122 = cons([sym("add-r"), 4n, 4n, 9n], __th_121);
  const __th_123 = cons([sym("cmp-i"), 4n, 0n], __th_122);
  const __th_124 = cons([sym("bcond"), "ge", ".Lr5a_vh1a"], __th_123);
  const __th_125 = cons([sym("movz"), 4n, 0n, 0n], __th_124);
  const __th_126 = cons([sym("lbl"), ".Lr5a_vh1a"], __th_125);
  const __th_127 = cons([sym("cmp-i"), 4n, 255n], __th_126);
  const __th_128 = cons([sym("bcond"), "le", ".Lr5a_vh1b"], __th_127);
  const __th_129 = cons([sym("movz"), 4n, 255n, 0n], __th_128);
  const __th_130 = cons([sym("lbl"), ".Lr5a_vh1b"], __th_129);
  const __th_131 = cons([sym("str-b"), 4n, 1n, 1n], __th_130);
  const __th_132 = cons([sym("ldr-b"), 4n, 1n, 2n], __th_131);
  const __th_133 = cons([sym("add-r"), 4n, 4n, 10n], __th_132);
  const __th_134 = cons([sym("cmp-i"), 4n, 0n], __th_133);
  const __th_135 = cons([sym("bcond"), "ge", ".Lr5a_vh2a"], __th_134);
  const __th_136 = cons([sym("movz"), 4n, 0n, 0n], __th_135);
  const __th_137 = cons([sym("lbl"), ".Lr5a_vh2a"], __th_136);
  const __th_138 = cons([sym("cmp-i"), 4n, 255n], __th_137);
  const __th_139 = cons([sym("bcond"), "le", ".Lr5a_vh2b"], __th_138);
  const __th_140 = cons([sym("movz"), 4n, 255n, 0n], __th_139);
  const __th_141 = cons([sym("lbl"), ".Lr5a_vh2b"], __th_140);
  const __th_142 = cons([sym("str-b"), 4n, 1n, 2n], __th_141);
  const __th_143 = cons([sym("ldr-b"), 4n, 1n, 3n], __th_142);
  const __th_144 = cons([sym("add-r"), 4n, 4n, 11n], __th_143);
  const __th_145 = cons([sym("cmp-i"), 4n, 0n], __th_144);
  const __th_146 = cons([sym("bcond"), "ge", ".Lr5a_vh3a"], __th_145);
  const __th_147 = cons([sym("movz"), 4n, 0n, 0n], __th_146);
  const __th_148 = cons([sym("lbl"), ".Lr5a_vh3a"], __th_147);
  const __th_149 = cons([sym("cmp-i"), 4n, 255n], __th_148);
  const __th_150 = cons([sym("bcond"), "le", ".Lr5a_vh3b"], __th_149);
  const __th_151 = cons([sym("movz"), 4n, 255n, 0n], __th_150);
  const __th_152 = cons([sym("lbl"), ".Lr5a_vh3b"], __th_151);
  const __th_153 = cons([sym("str-b"), 4n, 1n, 3n], __th_152);
  const __th_154 = cons([sym("add-r"), 1n, 1n, 2n], __th_153);
  const __th_155 = cons([sym("add-i"), 5n, 5n, 1n], __th_154);
  const __th_156 = cons([sym("cmp-i"), 5n, 4n], __th_155);
  const __th_157 = cons([sym("bcond"), "lo", ".Lr5a_vi_h"], __th_156);
  const __th_158 = cons([sym("add-i"), 31n, 31n, 64n], __th_157);
  return cons([sym("ret")], __th_158);
}

/** Emit exact RFC 6386 16x16 & 8x8 VP8 intra predictor `.Lr5a_psq(x0=mode, x1=dst, x2=stride, x3=sz, x4=has_top, x5=has_left)`. */
// local
function xaR5aVp8PredSq(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_psq"], __th_1);
  const __th_3 = cons([sym("cbnz"), 0n, ".Lr5a_ps_nv"], __th_2);
  const __th_4 = cons([sym("orr-r"), 6n, 4n, 5n], __th_3);
  const __th_5 = cons([sym("cbnz"), 6n, ".Lr5a_ps_dcs"], __th_4);
  const __th_6 = cons([sym("movz"), 0n, 128n, 0n], __th_5);
  const __th_7 = cons([sym("b"), ".Lr5a_ps_fill"], __th_6);
  const __th_8 = cons([sym("lbl"), ".Lr5a_ps_dcs"], __th_7);
  const __th_9 = cons([sym("movz"), 0n, 0n, 0n], __th_8);
  const __th_10 = cons([sym("cbz"), 4n, ".Lr5a_ps_dcl"], __th_9);
  const __th_11 = cons([sym("sub-r"), 6n, 1n, 2n], __th_10);
  const __th_12 = cons([sym("movz"), 7n, 0n, 0n], __th_11);
  const __th_13 = cons([sym("lbl"), ".Lr5a_ps_dct"], __th_12);
  const __th_14 = cons([sym("ldr-rb"), 8n, 6n, 7n, 0n], __th_13);
  const __th_15 = cons([sym("add-r"), 0n, 0n, 8n], __th_14);
  const __th_16 = cons([sym("add-i"), 7n, 7n, 1n], __th_15);
  const __th_17 = cons([sym("cmp-r"), 7n, 3n], __th_16);
  const __th_18 = cons([sym("bcond"), "lo", ".Lr5a_ps_dct"], __th_17);
  const __th_19 = cons([sym("lbl"), ".Lr5a_ps_dcl"], __th_18);
  const __th_20 = cons([sym("cbz"), 5n, ".Lr5a_ps_dcd"], __th_19);
  const __th_21 = cons([sym("sub-i"), 6n, 1n, 1n], __th_20);
  const __th_22 = cons([sym("movz"), 7n, 0n, 0n], __th_21);
  const __th_23 = cons([sym("lbl"), ".Lr5a_ps_dclp"], __th_22);
  const __th_24 = cons([sym("ldr-b"), 8n, 6n, 0n], __th_23);
  const __th_25 = cons([sym("add-r"), 0n, 0n, 8n], __th_24);
  const __th_26 = cons([sym("add-r"), 6n, 6n, 2n], __th_25);
  const __th_27 = cons([sym("add-i"), 7n, 7n, 1n], __th_26);
  const __th_28 = cons([sym("cmp-r"), 7n, 3n], __th_27);
  const __th_29 = cons([sym("bcond"), "lo", ".Lr5a_ps_dclp"], __th_28);
  const __th_30 = cons([sym("lbl"), ".Lr5a_ps_dcd"], __th_29);
  const __th_31 = cons([sym("and-r"), 6n, 4n, 5n], __th_30);
  const __th_32 = cons([sym("cbz"), 6n, ".Lr5a_ps_dco"], __th_31);
  const __th_33 = cons([sym("add-r"), 0n, 0n, 3n], __th_32);
  const __th_34 = cons([sym("movz"), 6n, 4n, 0n], __th_33);
  const __th_35 = cons([sym("cmp-i"), 3n, 16n], __th_34);
  const __th_36 = cons([sym("bcond"), "ne", ".Lr5a_ps_sh"], __th_35);
  const __th_37 = cons([sym("movz"), 6n, 5n, 0n], __th_36);
  const __th_38 = cons([sym("b"), ".Lr5a_ps_sh"], __th_37);
  const __th_39 = cons([sym("lbl"), ".Lr5a_ps_dco"], __th_38);
  const __th_40 = cons([sym("ubfm"), 7n, 3n, 1n, 63n], __th_39);
  const __th_41 = cons([sym("add-r"), 0n, 0n, 7n], __th_40);
  const __th_42 = cons([sym("movz"), 6n, 3n, 0n], __th_41);
  const __th_43 = cons([sym("cmp-i"), 3n, 16n], __th_42);
  const __th_44 = cons([sym("bcond"), "ne", ".Lr5a_ps_sh"], __th_43);
  const __th_45 = cons([sym("movz"), 6n, 4n, 0n], __th_44);
  const __th_46 = cons([sym("lbl"), ".Lr5a_ps_sh"], __th_45);
  const __th_47 = cons([sym("lsrv"), 0n, 0n, 6n], __th_46);
  const __th_48 = cons([sym("lbl"), ".Lr5a_ps_fill"], __th_47);
  const __th_49 = cons([sym("ubfm"), 0n, 0n, 0n, 7n], __th_48);
  const __th_50 = cons([sym("orr-r-lsl"), 0n, 0n, 0n, 8n], __th_49);
  const __th_51 = cons([sym("orr-r-lsl"), 0n, 0n, 0n, 16n], __th_50);
  const __th_52 = cons([sym("orr-r-lsl"), 0n, 0n, 0n, 32n], __th_51);
  const __th_53 = cons([sym("mov-rr"), 6n, 1n], __th_52);
  const __th_54 = cons([sym("mov-rr"), 7n, 3n], __th_53);
  const __th_55 = cons([sym("cmp-i"), 3n, 16n], __th_54);
  const __th_56 = cons([sym("bcond"), "ne", ".Lr5a_ps_f8"], __th_55);
  const __th_57 = cons([sym("lbl"), ".Lr5a_ps_f16"], __th_56);
  const __th_58 = cons([sym("str-x"), 0n, 6n, 0n], __th_57);
  const __th_59 = cons([sym("str-x"), 0n, 6n, 8n], __th_58);
  const __th_60 = cons([sym("add-r"), 6n, 6n, 2n], __th_59);
  const __th_61 = cons([sym("sub-i"), 7n, 7n, 1n], __th_60);
  const __th_62 = cons([sym("cbnz"), 7n, ".Lr5a_ps_f16"], __th_61);
  const __th_63 = cons([sym("ret")], __th_62);
  const __th_64 = cons([sym("lbl"), ".Lr5a_ps_f8"], __th_63);
  const __th_65 = cons([sym("str-x"), 0n, 6n, 0n], __th_64);
  const __th_66 = cons([sym("add-r"), 6n, 6n, 2n], __th_65);
  const __th_67 = cons([sym("sub-i"), 7n, 7n, 1n], __th_66);
  const __th_68 = cons([sym("cbnz"), 7n, ".Lr5a_ps_f8"], __th_67);
  const __th_69 = cons([sym("ret")], __th_68);
  const __th_70 = cons([sym("lbl"), ".Lr5a_ps_nv"], __th_69);
  const __th_71 = cons([sym("cmp-i"), 0n, 2n], __th_70);
  const __th_72 = cons([sym("bcond"), "ne", ".Lr5a_ps_nh"], __th_71);
  const __th_73 = cons([sym("cbnz"), 4n, ".Lr5a_ps_vt"], __th_72);
  const __th_74 = cons([sym("movz"), 0n, 127n, 0n], __th_73);
  const __th_75 = cons([sym("b"), ".Lr5a_ps_fill"], __th_74);
  const __th_76 = cons([sym("lbl"), ".Lr5a_ps_vt"], __th_75);
  const __th_77 = cons([sym("sub-r"), 8n, 1n, 2n], __th_76);
  const __th_78 = cons([sym("mov-rr"), 6n, 1n], __th_77);
  const __th_79 = cons([sym("mov-rr"), 7n, 3n], __th_78);
  const __th_80 = cons([sym("cmp-i"), 3n, 16n], __th_79);
  const __th_81 = cons([sym("bcond"), "ne", ".Lr5a_ps_v8"], __th_80);
  const __th_82 = cons([sym("ldr-q"), 0n, 8n, 0n], __th_81);
  const __th_83 = cons([sym("lbl"), ".Lr5a_ps_v16"], __th_82);
  const __th_84 = cons([sym("str-q"), 0n, 6n, 0n], __th_83);
  const __th_85 = cons([sym("add-r"), 6n, 6n, 2n], __th_84);
  const __th_86 = cons([sym("sub-i"), 7n, 7n, 1n], __th_85);
  const __th_87 = cons([sym("cbnz"), 7n, ".Lr5a_ps_v16"], __th_86);
  const __th_88 = cons([sym("ret")], __th_87);
  const __th_89 = cons([sym("lbl"), ".Lr5a_ps_v8"], __th_88);
  const __th_90 = cons([sym("ldr-x"), 0n, 8n, 0n], __th_89);
  const __th_91 = cons([sym("lbl"), ".Lr5a_ps_v8l"], __th_90);
  const __th_92 = cons([sym("str-x"), 0n, 6n, 0n], __th_91);
  const __th_93 = cons([sym("add-r"), 6n, 6n, 2n], __th_92);
  const __th_94 = cons([sym("sub-i"), 7n, 7n, 1n], __th_93);
  const __th_95 = cons([sym("cbnz"), 7n, ".Lr5a_ps_v8l"], __th_94);
  const __th_96 = cons([sym("ret")], __th_95);
  const __th_97 = cons([sym("lbl"), ".Lr5a_ps_nh"], __th_96);
  const __th_98 = cons([sym("cmp-i"), 0n, 3n], __th_97);
  const __th_99 = cons([sym("bcond"), "ne", ".Lr5a_ps_tm"], __th_98);
  const __th_100 = cons([sym("cbnz"), 5n, ".Lr5a_ps_hl"], __th_99);
  const __th_101 = cons([sym("movz"), 0n, 129n, 0n], __th_100);
  const __th_102 = cons([sym("b"), ".Lr5a_ps_fill"], __th_101);
  const __th_103 = cons([sym("lbl"), ".Lr5a_ps_hl"], __th_102);
  const __th_104 = cons([sym("mov-rr"), 6n, 1n], __th_103);
  const __th_105 = cons([sym("mov-rr"), 7n, 3n], __th_104);
  const __th_106 = cons([sym("lbl"), ".Lr5a_ps_hlp"], __th_105);
  const __th_107 = cons([sym("sub-i"), 8n, 6n, 1n], __th_106);
  const __th_108 = cons([sym("ldr-b"), 0n, 8n, 0n], __th_107);
  const __th_109 = cons([sym("orr-r-lsl"), 0n, 0n, 0n, 8n], __th_108);
  const __th_110 = cons([sym("orr-r-lsl"), 0n, 0n, 0n, 16n], __th_109);
  const __th_111 = cons([sym("orr-r-lsl"), 0n, 0n, 0n, 32n], __th_110);
  const __th_112 = cons([sym("str-x"), 0n, 6n, 0n], __th_111);
  const __th_113 = cons([sym("cmp-i"), 3n, 16n], __th_112);
  const __th_114 = cons([sym("bcond"), "ne", ".Lr5a_ps_hn"], __th_113);
  const __th_115 = cons([sym("str-x"), 0n, 6n, 8n], __th_114);
  const __th_116 = cons([sym("lbl"), ".Lr5a_ps_hn"], __th_115);
  const __th_117 = cons([sym("add-r"), 6n, 6n, 2n], __th_116);
  const __th_118 = cons([sym("sub-i"), 7n, 7n, 1n], __th_117);
  const __th_119 = cons([sym("cbnz"), 7n, ".Lr5a_ps_hlp"], __th_118);
  const __th_120 = cons([sym("ret")], __th_119);
  const __th_121 = cons([sym("lbl"), ".Lr5a_ps_tm"], __th_120);
  const __th_122 = cons([sym("movz"), 9n, 127n, 0n], __th_121);
  const __th_123 = cons([sym("cbz"), 4n, ".Lr5a_ps_tlok"], __th_122);
  const __th_124 = cons([sym("movz"), 9n, 129n, 0n], __th_123);
  const __th_125 = cons([sym("cbz"), 5n, ".Lr5a_ps_tlok"], __th_124);
  const __th_126 = cons([sym("sub-r"), 8n, 1n, 2n], __th_125);
  const __th_127 = cons([sym("sub-i"), 8n, 8n, 1n], __th_126);
  const __th_128 = cons([sym("ldr-b"), 9n, 8n, 0n], __th_127);
  const __th_129 = cons([sym("lbl"), ".Lr5a_ps_tlok"], __th_128);
  const __th_130 = cons([sym("sub-r"), 10n, 1n, 2n], __th_129);
  const __th_131 = cons([sym("mov-rr"), 6n, 1n], __th_130);
  const __th_132 = cons([sym("movz"), 7n, 0n, 0n], __th_131);
  const __th_133 = cons([sym("lbl"), ".Lr5a_ps_tmr"], __th_132);
  const __th_134 = cons([sym("movz"), 11n, 129n, 0n], __th_133);
  const __th_135 = cons([sym("cbz"), 5n, ".Lr5a_ps_tml"], __th_134);
  const __th_136 = cons([sym("sub-i"), 8n, 6n, 1n], __th_135);
  const __th_137 = cons([sym("ldr-b"), 11n, 8n, 0n], __th_136);
  const __th_138 = cons([sym("lbl"), ".Lr5a_ps_tml"], __th_137);
  const __th_139 = cons([sym("sub-r"), 11n, 11n, 9n], __th_138);
  const __th_140 = cons([sym("movz"), 12n, 0n, 0n], __th_139);
  const __th_141 = cons([sym("lbl"), ".Lr5a_ps_tmc"], __th_140);
  const __th_142 = cons([sym("movz"), 13n, 127n, 0n], __th_141);
  const __th_143 = cons([sym("cbz"), 4n, ".Lr5a_ps_tmt"], __th_142);
  const __th_144 = cons([sym("ldr-rb"), 13n, 10n, 12n, 0n], __th_143);
  const __th_145 = cons([sym("lbl"), ".Lr5a_ps_tmt"], __th_144);
  const __th_146 = cons([sym("add-r"), 13n, 13n, 11n], __th_145);
  const __th_147 = cons([sym("cmp-i"), 13n, 0n], __th_146);
  const __th_148 = cons([sym("bcond"), "ge", ".Lr5a_ps_tc0"], __th_147);
  const __th_149 = cons([sym("movz"), 13n, 0n, 0n], __th_148);
  const __th_150 = cons([sym("lbl"), ".Lr5a_ps_tc0"], __th_149);
  const __th_151 = cons([sym("cmp-i"), 13n, 255n], __th_150);
  const __th_152 = cons([sym("bcond"), "le", ".Lr5a_ps_tc1"], __th_151);
  const __th_153 = cons([sym("movz"), 13n, 255n, 0n], __th_152);
  const __th_154 = cons([sym("lbl"), ".Lr5a_ps_tc1"], __th_153);
  const __th_155 = cons([sym("str-rb"), 13n, 6n, 12n, 0n], __th_154);
  const __th_156 = cons([sym("add-i"), 12n, 12n, 1n], __th_155);
  const __th_157 = cons([sym("cmp-r"), 12n, 3n], __th_156);
  const __th_158 = cons([sym("bcond"), "lo", ".Lr5a_ps_tmc"], __th_157);
  const __th_159 = cons([sym("add-r"), 6n, 6n, 2n], __th_158);
  const __th_160 = cons([sym("add-i"), 7n, 7n, 1n], __th_159);
  const __th_161 = cons([sym("cmp-r"), 7n, 3n], __th_160);
  const __th_162 = cons([sym("bcond"), "lo", ".Lr5a_ps_tmr"], __th_161);
  return cons([sym("ret")], __th_162);
}

/** Helper emitting 1-row 4-byte store of `(r0 | r1<<8 | r2<<16 | r3<<24)` to [x1 + row*x2] for AArch64 4x4 VP8 pred. */
// local
function xaR5aP4Strow(r0: unknown, r1: unknown, r2: unknown, r3: unknown, row: unknown, acc: unknown): unknown {
  const a1 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("orr-r-lsl"), 15n, r0, r1, 8n], __th_1);
    const __th_3 = cons([sym("orr-r-lsl"), 15n, 15n, r2, 16n], __th_2);
    return cons([sym("orr-r-lsl"), 15n, 15n, r3, 24n], __th_3);
  })();
  if ((row === 0n)) {
    return cons([sym("str-w"), 15n, 1n, 0n], a1);
  } else {
    return cons([sym("str-w"), 15n, 1n, 0n], cons([sym("add-r"), 1n, 1n, 2n], a1));
  }
}

/** Helper computing avg2(b[i], b[j]) -> rd from 13-byte border at [sp+0..12] (clobbers x14, x15). */
// local
function xaR5aP4A2(rd: unknown, i: unknown, j: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("ldr-b"), rd, 31n, i], __th_1);
  const __th_3 = cons([sym("ldr-b"), 14n, 31n, j], __th_2);
  const __th_4 = cons([sym("add-r"), rd, rd, 14n], __th_3);
  const __th_5 = cons([sym("add-i"), rd, rd, 1n], __th_4);
  return cons([sym("ubfm"), rd, rd, 1n, 63n], __th_5);
}

/** Helper computing avg3(b[i], b[j], b[k]) -> rd from 13-byte border at [sp+0..12] (clobbers x14, x15). */
// local
function xaR5aP4A3(rd: unknown, i: unknown, j: unknown, k: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("ldr-b"), rd, 31n, i], __th_1);
  const __th_3 = cons([sym("ldr-b"), 14n, 31n, j], __th_2);
  const __th_4 = cons([sym("ldr-b"), 15n, 31n, k], __th_3);
  const __th_5 = cons([sym("add-r-lsl"), rd, rd, 14n, 1n], __th_4);
  const __th_6 = cons([sym("add-r"), rd, rd, 15n], __th_5);
  const __th_7 = cons([sym("add-i"), rd, rd, 2n], __th_6);
  return cons([sym("ubfm"), rd, rd, 2n, 63n], __th_7);
}

/** Emit exact RFC 6386 4x4 VP8 intra predictor `.Lr5a_p4(x0=mode, x1=dst, x2=stride, x3=flags)` part A: border + modes 0..4! */
// local
function xaR5aVp8Pred4x4A(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_p4"], __th_1);
  const __th_3 = cons([sym("sub-i"), 31n, 31n, 32n], __th_2);
  const __th_4 = cons([sym("ubfm"), 4n, 3n, 1n, 1n], __th_3);
  const __th_5 = cons([sym("cbnz"), 4n, ".Lr5a_p4_hl"], __th_4);
  const __th_6 = cons([sym("movz"), 4n, 33153n, 0n], __th_5);
  const __th_7 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 16n], __th_6);
  const __th_8 = cons([sym("str-w"), 4n, 31n, 0n], __th_7);
  const __th_9 = cons([sym("b"), ".Lr5a_p4_td"], __th_8);
  const __th_10 = cons([sym("lbl"), ".Lr5a_p4_hl"], __th_9);
  const __th_11 = cons([sym("sub-i"), 5n, 1n, 1n], __th_10);
  const __th_12 = cons([sym("ldr-b"), 6n, 5n, 0n], __th_11);
  const __th_13 = cons([sym("str-b"), 6n, 31n, 3n], __th_12);
  const __th_14 = cons([sym("add-r"), 5n, 5n, 2n], __th_13);
  const __th_15 = cons([sym("ldr-b"), 6n, 5n, 0n], __th_14);
  const __th_16 = cons([sym("str-b"), 6n, 31n, 2n], __th_15);
  const __th_17 = cons([sym("add-r"), 5n, 5n, 2n], __th_16);
  const __th_18 = cons([sym("ldr-b"), 6n, 5n, 0n], __th_17);
  const __th_19 = cons([sym("str-b"), 6n, 31n, 1n], __th_18);
  const __th_20 = cons([sym("add-r"), 5n, 5n, 2n], __th_19);
  const __th_21 = cons([sym("ldr-b"), 6n, 5n, 0n], __th_20);
  const __th_22 = cons([sym("str-b"), 6n, 31n, 0n], __th_21);
  const __th_23 = cons([sym("lbl"), ".Lr5a_p4_td"], __th_22);
  const __th_24 = cons([sym("ubfm"), 4n, 3n, 0n, 0n], __th_23);
  const __th_25 = cons([sym("cbnz"), 4n, ".Lr5a_p4_ht"], __th_24);
  const __th_26 = cons([sym("movz"), 4n, 127n, 0n], __th_25);
  const __th_27 = cons([sym("str-b"), 4n, 31n, 4n], __th_26);
  const __th_28 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 8n], __th_27);
  const __th_29 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 16n], __th_28);
  const __th_30 = cons([sym("stur-w"), 4n, 31n, 5n], __th_29);
  const __th_31 = cons([sym("stur-w"), 4n, 31n, 9n], __th_30);
  const __th_32 = cons([sym("b"), ".Lr5a_p4_go"], __th_31);
  const __th_33 = cons([sym("lbl"), ".Lr5a_p4_ht"], __th_32);
  const __th_34 = cons([sym("sub-r"), 5n, 1n, 2n], __th_33);
  const __th_35 = cons([sym("ldr-w"), 6n, 5n, 0n], __th_34);
  const __th_36 = cons([sym("stur-w"), 6n, 31n, 5n], __th_35);
  const __th_37 = cons([sym("movz"), 6n, 129n, 0n], __th_36);
  const __th_38 = cons([sym("ubfm"), 4n, 3n, 1n, 1n], __th_37);
  const __th_39 = cons([sym("cbz"), 4n, ".Lr5a_p4_ast"], __th_38);
  const __th_40 = cons([sym("sub-i"), 7n, 5n, 1n], __th_39);
  const __th_41 = cons([sym("ldr-b"), 6n, 7n, 0n], __th_40);
  const __th_42 = cons([sym("lbl"), ".Lr5a_p4_ast"], __th_41);
  const __th_43 = cons([sym("str-b"), 6n, 31n, 4n], __th_42);
  const __th_44 = cons([sym("ubfm"), 4n, 3n, 2n, 2n], __th_43);
  const __th_45 = cons([sym("cbnz"), 4n, ".Lr5a_p4_tr0"], __th_44);
  const __th_46 = cons([sym("ubfm"), 4n, 3n, 3n, 3n], __th_45);
  const __th_47 = cons([sym("cbnz"), 4n, ".Lr5a_p4_tr1"], __th_46);
  const __th_48 = cons([sym("movz"), 6n, 127n, 0n], __th_47);
  const __th_49 = cons([sym("orr-r-lsl"), 6n, 6n, 6n, 8n], __th_48);
  const __th_50 = cons([sym("orr-r-lsl"), 6n, 6n, 6n, 16n], __th_49);
  const __th_51 = cons([sym("stur-w"), 6n, 31n, 9n], __th_50);
  const __th_52 = cons([sym("b"), ".Lr5a_p4_go"], __th_51);
  const __th_53 = cons([sym("lbl"), ".Lr5a_p4_tr1"], __th_52);
  const __th_54 = cons([sym("ubfm"), 6n, 3n, 5n, 6n], __th_53);
  const __th_55 = cons([sym("ubfm"), 6n, 6n, 62n, 61n], __th_54);
  const __th_56 = cons([sym("mul"), 6n, 6n, 2n], __th_55);
  const __th_57 = cons([sym("sub-r"), 5n, 5n, 6n], __th_56);
  const __th_58 = cons([sym("ubfm"), 4n, 3n, 4n, 4n], __th_57);
  const __th_59 = cons([sym("cbnz"), 4n, ".Lr5a_p4_tr0"], __th_58);
  const __th_60 = cons([sym("ldr-b"), 6n, 5n, 3n], __th_59);
  const __th_61 = cons([sym("orr-r-lsl"), 6n, 6n, 6n, 8n], __th_60);
  const __th_62 = cons([sym("orr-r-lsl"), 6n, 6n, 6n, 16n], __th_61);
  const __th_63 = cons([sym("stur-w"), 6n, 31n, 9n], __th_62);
  const __th_64 = cons([sym("b"), ".Lr5a_p4_go"], __th_63);
  const __th_65 = cons([sym("lbl"), ".Lr5a_p4_tr0"], __th_64);
  const __th_66 = cons([sym("ldr-w"), 6n, 5n, 4n], __th_65);
  const __th_67 = cons([sym("stur-w"), 6n, 31n, 9n], __th_66);
  const __th_68 = cons([sym("lbl"), ".Lr5a_p4_go"], __th_67);
  const __th_69 = cons([sym("cbnz"), 0n, ".Lr5a_p4_m1"], __th_68);
  const __th_70 = cons([sym("ldr-b"), 4n, 31n, 0n], __th_69);
  const __th_71 = cons([sym("ldr-b"), 5n, 31n, 1n], __th_70);
  const __th_72 = cons([sym("add-r"), 4n, 4n, 5n], __th_71);
  const __th_73 = cons([sym("ldr-b"), 5n, 31n, 2n], __th_72);
  const __th_74 = cons([sym("add-r"), 4n, 4n, 5n], __th_73);
  const __th_75 = cons([sym("ldr-b"), 5n, 31n, 3n], __th_74);
  const __th_76 = cons([sym("add-r"), 4n, 4n, 5n], __th_75);
  const __th_77 = cons([sym("ldr-b"), 5n, 31n, 5n], __th_76);
  const __th_78 = cons([sym("add-r"), 4n, 4n, 5n], __th_77);
  const __th_79 = cons([sym("ldr-b"), 5n, 31n, 6n], __th_78);
  const __th_80 = cons([sym("add-r"), 4n, 4n, 5n], __th_79);
  const __th_81 = cons([sym("ldr-b"), 5n, 31n, 7n], __th_80);
  const __th_82 = cons([sym("add-r"), 4n, 4n, 5n], __th_81);
  const __th_83 = cons([sym("ldr-b"), 5n, 31n, 8n], __th_82);
  const __th_84 = cons([sym("add-r"), 4n, 4n, 5n], __th_83);
  const __th_85 = cons([sym("add-i"), 4n, 4n, 4n], __th_84);
  const __th_86 = cons([sym("ubfm"), 4n, 4n, 3n, 63n], __th_85);
  const __th_87 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 8n], __th_86);
  const __th_88 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 16n], __th_87);
  const __th_89 = cons([sym("str-w"), 4n, 1n, 0n], __th_88);
  const __th_90 = cons([sym("add-r"), 1n, 1n, 2n], __th_89);
  const __th_91 = cons([sym("str-w"), 4n, 1n, 0n], __th_90);
  const __th_92 = cons([sym("add-r"), 1n, 1n, 2n], __th_91);
  const __th_93 = cons([sym("str-w"), 4n, 1n, 0n], __th_92);
  const __th_94 = cons([sym("add-r"), 1n, 1n, 2n], __th_93);
  const __th_95 = cons([sym("str-w"), 4n, 1n, 0n], __th_94);
  const __th_96 = cons([sym("b"), ".Lr5a_p4_dn"], __th_95);
  const __th_97 = cons([sym("lbl"), ".Lr5a_p4_m1"], __th_96);
  const __th_98 = cons([sym("cmp-i"), 0n, 1n], __th_97);
  const __th_99 = cons([sym("bcond"), "ne", ".Lr5a_p4_m2"], __th_98);
  const __th_100 = cons([sym("ldr-b"), 4n, 31n, 4n], __th_99);
  const __th_101 = cons([sym("movz"), 5n, 0n, 0n], __th_100);
  const __th_102 = cons([sym("lbl"), ".Lr5a_p4_tmr"], __th_101);
  const __th_103 = cons([sym("movz"), 6n, 3n, 0n], __th_102);
  const __th_104 = cons([sym("sub-r"), 6n, 6n, 5n], __th_103);
  const __th_105 = cons([sym("add-i"), 7n, 31n, 0n], __th_104);
  const __th_106 = cons([sym("ldr-rb"), 6n, 7n, 6n, 0n], __th_105);
  const __th_107 = cons([sym("sub-r"), 6n, 6n, 4n], __th_106);
  const __th_108 = cons([sym("movz"), 8n, 0n, 0n], __th_107);
  const __th_109 = cons([sym("lbl"), ".Lr5a_p4_tmc"], __th_108);
  const __th_110 = cons([sym("add-i"), 7n, 31n, 5n], __th_109);
  const __th_111 = cons([sym("ldr-rb"), 9n, 7n, 8n, 0n], __th_110);
  const __th_112 = cons([sym("add-r"), 9n, 9n, 6n], __th_111);
  const __th_113 = cons([sym("cmp-i"), 9n, 0n], __th_112);
  const __th_114 = cons([sym("bcond"), "ge", ".Lr5a_p4_t0"], __th_113);
  const __th_115 = cons([sym("movz"), 9n, 0n, 0n], __th_114);
  const __th_116 = cons([sym("lbl"), ".Lr5a_p4_t0"], __th_115);
  const __th_117 = cons([sym("cmp-i"), 9n, 255n], __th_116);
  const __th_118 = cons([sym("bcond"), "le", ".Lr5a_p4_t1"], __th_117);
  const __th_119 = cons([sym("movz"), 9n, 255n, 0n], __th_118);
  const __th_120 = cons([sym("lbl"), ".Lr5a_p4_t1"], __th_119);
  const __th_121 = cons([sym("str-rb"), 9n, 1n, 8n, 0n], __th_120);
  const __th_122 = cons([sym("add-i"), 8n, 8n, 1n], __th_121);
  const __th_123 = cons([sym("cmp-i"), 8n, 4n], __th_122);
  const __th_124 = cons([sym("bcond"), "lo", ".Lr5a_p4_tmc"], __th_123);
  const __th_125 = cons([sym("add-r"), 1n, 1n, 2n], __th_124);
  const __th_126 = cons([sym("add-i"), 5n, 5n, 1n], __th_125);
  const __th_127 = cons([sym("cmp-i"), 5n, 4n], __th_126);
  const __th_128 = cons([sym("bcond"), "lo", ".Lr5a_p4_tmr"], __th_127);
  const __th_129 = cons([sym("b"), ".Lr5a_p4_dn"], __th_128);
  const __th_130 = cons([sym("lbl"), ".Lr5a_p4_m2"], __th_129);
  const __th_131 = cons([sym("cmp-i"), 0n, 2n], __th_130);
  const __th_132 = cons([sym("bcond"), "ne", ".Lr5a_p4_m3"], __th_131);
  const __th_133 = xaR5aP4A3(4n, 4n, 5n, 6n, __th_132);
  const __th_134 = xaR5aP4A3(5n, 5n, 6n, 7n, __th_133);
  const __th_135 = xaR5aP4A3(6n, 6n, 7n, 8n, __th_134);
  const __th_136 = xaR5aP4A3(7n, 7n, 8n, 9n, __th_135);
  const __th_137 = cons([sym("orr-r-lsl"), 4n, 4n, 5n, 8n], __th_136);
  const __th_138 = cons([sym("orr-r-lsl"), 4n, 4n, 6n, 16n], __th_137);
  const __th_139 = cons([sym("orr-r-lsl"), 4n, 4n, 7n, 24n], __th_138);
  const __th_140 = cons([sym("str-w"), 4n, 1n, 0n], __th_139);
  const __th_141 = cons([sym("add-r"), 1n, 1n, 2n], __th_140);
  const __th_142 = cons([sym("str-w"), 4n, 1n, 0n], __th_141);
  const __th_143 = cons([sym("add-r"), 1n, 1n, 2n], __th_142);
  const __th_144 = cons([sym("str-w"), 4n, 1n, 0n], __th_143);
  const __th_145 = cons([sym("add-r"), 1n, 1n, 2n], __th_144);
  const __th_146 = cons([sym("str-w"), 4n, 1n, 0n], __th_145);
  const __th_147 = cons([sym("b"), ".Lr5a_p4_dn"], __th_146);
  const __th_148 = cons([sym("lbl"), ".Lr5a_p4_m3"], __th_147);
  const __th_149 = cons([sym("cmp-i"), 0n, 3n], __th_148);
  const __th_150 = cons([sym("bcond"), "ne", ".Lr5a_p4_m4"], __th_149);
  const __th_151 = xaR5aP4A3(4n, 4n, 3n, 2n, __th_150);
  const __th_152 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 8n], __th_151);
  const __th_153 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 16n], __th_152);
  const __th_154 = cons([sym("str-w"), 4n, 1n, 0n], __th_153);
  const __th_155 = xaR5aP4A3(4n, 3n, 2n, 1n, __th_154);
  const __th_156 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 8n], __th_155);
  const __th_157 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 16n], __th_156);
  const __th_158 = cons([sym("add-r"), 1n, 1n, 2n], __th_157);
  const __th_159 = cons([sym("str-w"), 4n, 1n, 0n], __th_158);
  const __th_160 = xaR5aP4A3(4n, 2n, 1n, 0n, __th_159);
  const __th_161 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 8n], __th_160);
  const __th_162 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 16n], __th_161);
  const __th_163 = cons([sym("add-r"), 1n, 1n, 2n], __th_162);
  const __th_164 = cons([sym("str-w"), 4n, 1n, 0n], __th_163);
  const __th_165 = xaR5aP4A3(4n, 1n, 0n, 0n, __th_164);
  const __th_166 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 8n], __th_165);
  const __th_167 = cons([sym("orr-r-lsl"), 4n, 4n, 4n, 16n], __th_166);
  const __th_168 = cons([sym("add-r"), 1n, 1n, 2n], __th_167);
  const __th_169 = cons([sym("str-w"), 4n, 1n, 0n], __th_168);
  const __th_170 = cons([sym("b"), ".Lr5a_p4_dn"], __th_169);
  const __th_171 = cons([sym("lbl"), ".Lr5a_p4_m4"], __th_170);
  const __th_172 = cons([sym("cmp-i"), 0n, 4n], __th_171);
  const __th_173 = cons([sym("bcond"), "ne", ".Lr5a_p4_m5"], __th_172);
  const __th_174 = xaR5aP4A3(4n, 0n, 1n, 2n, __th_173);
  const __th_175 = xaR5aP4A3(5n, 1n, 2n, 3n, __th_174);
  const __th_176 = xaR5aP4A3(6n, 2n, 3n, 4n, __th_175);
  const __th_177 = xaR5aP4A3(7n, 3n, 4n, 5n, __th_176);
  const __th_178 = xaR5aP4A3(8n, 4n, 5n, 6n, __th_177);
  const __th_179 = xaR5aP4A3(9n, 5n, 6n, 7n, __th_178);
  const __th_180 = xaR5aP4A3(10n, 6n, 7n, 8n, __th_179);
  const __th_181 = xaR5aP4Strow(7n, 8n, 9n, 10n, 0n, __th_180);
  const __th_182 = xaR5aP4Strow(6n, 7n, 8n, 9n, 1n, __th_181);
  const __th_183 = xaR5aP4Strow(5n, 6n, 7n, 8n, 2n, __th_182);
  const __th_184 = xaR5aP4Strow(4n, 5n, 6n, 7n, 3n, __th_183);
  return cons([sym("b"), ".Lr5a_p4_dn"], __th_184);
}

/** Emit exact RFC 6386 4x4 VP8 intra predictor `.Lr5a_p4` part B: modes 5..9 (VR, LD, VL, HD, HU) + exit! */
// local
function xaR5aVp8Pred4x4B(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_p4_m5"], __th_1);
  const __th_3 = cons([sym("cmp-i"), 0n, 5n], __th_2);
  const __th_4 = cons([sym("bcond"), "ne", ".Lr5a_p4_m6"], __th_3);
  const __th_5 = xaR5aP4A2(4n, 4n, 5n, __th_4);
  const __th_6 = xaR5aP4A2(5n, 5n, 6n, __th_5);
  const __th_7 = xaR5aP4A2(6n, 6n, 7n, __th_6);
  const __th_8 = xaR5aP4A2(7n, 7n, 8n, __th_7);
  const __th_9 = xaR5aP4A3(8n, 1n, 2n, 3n, __th_8);
  const __th_10 = xaR5aP4A3(9n, 2n, 3n, 4n, __th_9);
  const __th_11 = xaR5aP4A3(10n, 3n, 4n, 5n, __th_10);
  const __th_12 = xaR5aP4A3(11n, 4n, 5n, 6n, __th_11);
  const __th_13 = xaR5aP4A3(12n, 5n, 6n, 7n, __th_12);
  const __th_14 = xaR5aP4A3(13n, 6n, 7n, 8n, __th_13);
  const __th_15 = xaR5aP4Strow(4n, 5n, 6n, 7n, 0n, __th_14);
  const __th_16 = xaR5aP4Strow(10n, 11n, 12n, 13n, 1n, __th_15);
  const __th_17 = xaR5aP4Strow(9n, 4n, 5n, 6n, 2n, __th_16);
  const __th_18 = xaR5aP4Strow(8n, 10n, 11n, 12n, 3n, __th_17);
  const __th_19 = cons([sym("b"), ".Lr5a_p4_dn"], __th_18);
  const __th_20 = cons([sym("lbl"), ".Lr5a_p4_m6"], __th_19);
  const __th_21 = cons([sym("cmp-i"), 0n, 6n], __th_20);
  const __th_22 = cons([sym("bcond"), "ne", ".Lr5a_p4_m7"], __th_21);
  const __th_23 = xaR5aP4A3(4n, 5n, 6n, 7n, __th_22);
  const __th_24 = xaR5aP4A3(5n, 6n, 7n, 8n, __th_23);
  const __th_25 = xaR5aP4A3(6n, 7n, 8n, 9n, __th_24);
  const __th_26 = xaR5aP4A3(7n, 8n, 9n, 10n, __th_25);
  const __th_27 = xaR5aP4A3(8n, 9n, 10n, 11n, __th_26);
  const __th_28 = xaR5aP4A3(9n, 10n, 11n, 12n, __th_27);
  const __th_29 = xaR5aP4A3(10n, 11n, 12n, 12n, __th_28);
  const __th_30 = xaR5aP4Strow(4n, 5n, 6n, 7n, 0n, __th_29);
  const __th_31 = xaR5aP4Strow(5n, 6n, 7n, 8n, 1n, __th_30);
  const __th_32 = xaR5aP4Strow(6n, 7n, 8n, 9n, 2n, __th_31);
  const __th_33 = xaR5aP4Strow(7n, 8n, 9n, 10n, 3n, __th_32);
  const __th_34 = cons([sym("b"), ".Lr5a_p4_dn"], __th_33);
  const __th_35 = cons([sym("lbl"), ".Lr5a_p4_m7"], __th_34);
  const __th_36 = cons([sym("cmp-i"), 0n, 7n], __th_35);
  const __th_37 = cons([sym("bcond"), "ne", ".Lr5a_p4_m8"], __th_36);
  const __th_38 = xaR5aP4A2(4n, 5n, 6n, __th_37);
  const __th_39 = xaR5aP4A2(5n, 6n, 7n, __th_38);
  const __th_40 = xaR5aP4A2(6n, 7n, 8n, __th_39);
  const __th_41 = xaR5aP4A2(7n, 8n, 9n, __th_40);
  const __th_42 = xaR5aP4A3(8n, 5n, 6n, 7n, __th_41);
  const __th_43 = xaR5aP4A3(9n, 6n, 7n, 8n, __th_42);
  const __th_44 = xaR5aP4A3(10n, 7n, 8n, 9n, __th_43);
  const __th_45 = xaR5aP4A3(11n, 8n, 9n, 10n, __th_44);
  const __th_46 = xaR5aP4A3(12n, 9n, 10n, 11n, __th_45);
  const __th_47 = xaR5aP4A3(13n, 10n, 11n, 12n, __th_46);
  const __th_48 = xaR5aP4Strow(4n, 5n, 6n, 7n, 0n, __th_47);
  const __th_49 = xaR5aP4Strow(8n, 9n, 10n, 11n, 1n, __th_48);
  const __th_50 = xaR5aP4Strow(5n, 6n, 7n, 12n, 2n, __th_49);
  const __th_51 = xaR5aP4Strow(9n, 10n, 11n, 13n, 3n, __th_50);
  const __th_52 = cons([sym("b"), ".Lr5a_p4_dn"], __th_51);
  const __th_53 = cons([sym("lbl"), ".Lr5a_p4_m8"], __th_52);
  const __th_54 = cons([sym("cmp-i"), 0n, 8n], __th_53);
  const __th_55 = cons([sym("bcond"), "ne", ".Lr5a_p4_m9"], __th_54);
  const __th_56 = xaR5aP4A2(4n, 3n, 4n, __th_55);
  const __th_57 = xaR5aP4A2(5n, 2n, 3n, __th_56);
  const __th_58 = xaR5aP4A2(6n, 1n, 2n, __th_57);
  const __th_59 = xaR5aP4A2(7n, 0n, 1n, __th_58);
  const __th_60 = xaR5aP4A3(8n, 2n, 3n, 4n, __th_59);
  const __th_61 = xaR5aP4A3(9n, 3n, 4n, 5n, __th_60);
  const __th_62 = xaR5aP4A3(10n, 4n, 5n, 6n, __th_61);
  const __th_63 = xaR5aP4A3(11n, 5n, 6n, 7n, __th_62);
  const __th_64 = xaR5aP4A3(12n, 1n, 2n, 3n, __th_63);
  const __th_65 = xaR5aP4A3(13n, 0n, 1n, 2n, __th_64);
  const __th_66 = xaR5aP4Strow(4n, 9n, 10n, 11n, 0n, __th_65);
  const __th_67 = xaR5aP4Strow(5n, 8n, 4n, 9n, 1n, __th_66);
  const __th_68 = xaR5aP4Strow(6n, 12n, 5n, 8n, 2n, __th_67);
  const __th_69 = xaR5aP4Strow(7n, 13n, 6n, 12n, 3n, __th_68);
  const __th_70 = cons([sym("b"), ".Lr5a_p4_dn"], __th_69);
  const __th_71 = cons([sym("lbl"), ".Lr5a_p4_m9"], __th_70);
  const __th_72 = xaR5aP4A2(4n, 3n, 2n, __th_71);
  const __th_73 = xaR5aP4A2(5n, 2n, 1n, __th_72);
  const __th_74 = xaR5aP4A2(6n, 1n, 0n, __th_73);
  const __th_75 = xaR5aP4A3(7n, 3n, 2n, 1n, __th_74);
  const __th_76 = xaR5aP4A3(8n, 2n, 1n, 0n, __th_75);
  const __th_77 = xaR5aP4A3(9n, 1n, 0n, 0n, __th_76);
  const __th_78 = cons([sym("ldr-b"), 10n, 31n, 0n], __th_77);
  const __th_79 = xaR5aP4Strow(4n, 7n, 5n, 8n, 0n, __th_78);
  const __th_80 = xaR5aP4Strow(5n, 8n, 6n, 9n, 1n, __th_79);
  const __th_81 = xaR5aP4Strow(6n, 9n, 10n, 10n, 2n, __th_80);
  const __th_82 = xaR5aP4Strow(10n, 10n, 10n, 10n, 3n, __th_81);
  const __th_83 = cons([sym("lbl"), ".Lr5a_p4_dn"], __th_82);
  const __th_84 = cons([sym("add-i"), 31n, 31n, 32n], __th_83);
  return cons([sym("ret")], __th_84);
}

/** Emit inline 4x4 WHT for Lr5a_vp8_res: [sp+160..191] -> tmp [sp+1024..1087] -> y2_dc [sp+160..191] + nz check! */
// local
function xaR5aVp8Wht(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("movz"), 9n, 0n, 0n], __th_1);
  const __th_3 = cons([sym("lbl"), ".Lr5a_vf_wv"], __th_2);
  const __th_4 = cons([sym("add-i"), 6n, 31n, 160n], __th_3);
  const __th_5 = cons([sym("add-r-lsl"), 6n, 6n, 9n, 1n], __th_4);
  const __th_6 = cons([sym("ldr-h"), 0n, 6n, 0n], __th_5);
  const __th_7 = cons([sym("sbfm"), 0n, 0n, 0n, 15n], __th_6);
  const __th_8 = cons([sym("ldr-h"), 1n, 6n, 8n], __th_7);
  const __th_9 = cons([sym("sbfm"), 1n, 1n, 0n, 15n], __th_8);
  const __th_10 = cons([sym("ldr-h"), 2n, 6n, 16n], __th_9);
  const __th_11 = cons([sym("sbfm"), 2n, 2n, 0n, 15n], __th_10);
  const __th_12 = cons([sym("ldr-h"), 6n, 6n, 24n], __th_11);
  const __th_13 = cons([sym("sbfm"), 6n, 6n, 0n, 15n], __th_12);
  const __th_14 = cons([sym("add-r"), 7n, 0n, 6n], __th_13);
  const __th_15 = cons([sym("sub-r"), 0n, 0n, 6n], __th_14);
  const __th_16 = cons([sym("add-r"), 8n, 1n, 2n], __th_15);
  const __th_17 = cons([sym("sub-r"), 10n, 1n, 2n], __th_16);
  const __th_18 = cons([sym("add-i"), 11n, 31n, 1024n], __th_17);
  const __th_19 = cons([sym("add-r-lsl"), 11n, 11n, 9n, 2n], __th_18);
  const __th_20 = cons([sym("add-r"), 1n, 7n, 8n], __th_19);
  const __th_21 = cons([sym("str-w"), 1n, 11n, 0n], __th_20);
  const __th_22 = cons([sym("add-r"), 1n, 0n, 10n], __th_21);
  const __th_23 = cons([sym("str-w"), 1n, 11n, 16n], __th_22);
  const __th_24 = cons([sym("sub-r"), 1n, 7n, 8n], __th_23);
  const __th_25 = cons([sym("str-w"), 1n, 11n, 32n], __th_24);
  const __th_26 = cons([sym("sub-r"), 1n, 0n, 10n], __th_25);
  const __th_27 = cons([sym("str-w"), 1n, 11n, 48n], __th_26);
  const __th_28 = cons([sym("add-i"), 9n, 9n, 1n], __th_27);
  const __th_29 = cons([sym("cmp-i"), 9n, 4n], __th_28);
  const __th_30 = cons([sym("bcond"), "lo", ".Lr5a_vf_wv"], __th_29);
  const __th_31 = cons([sym("movz"), 9n, 0n, 0n], __th_30);
  const __th_32 = cons([sym("lbl"), ".Lr5a_vf_wh"], __th_31);
  const __th_33 = cons([sym("add-i"), 11n, 31n, 1024n], __th_32);
  const __th_34 = cons([sym("add-r-lsl"), 11n, 11n, 9n, 4n], __th_33);
  const __th_35 = cons([sym("ldr-w"), 0n, 11n, 0n], __th_34);
  const __th_36 = cons([sym("sbfm"), 0n, 0n, 0n, 31n], __th_35);
  const __th_37 = cons([sym("add-i"), 0n, 0n, 3n], __th_36);
  const __th_38 = cons([sym("ldr-w"), 1n, 11n, 4n], __th_37);
  const __th_39 = cons([sym("sbfm"), 1n, 1n, 0n, 31n], __th_38);
  const __th_40 = cons([sym("ldr-w"), 2n, 11n, 8n], __th_39);
  const __th_41 = cons([sym("sbfm"), 2n, 2n, 0n, 31n], __th_40);
  const __th_42 = cons([sym("ldr-w"), 6n, 11n, 12n], __th_41);
  const __th_43 = cons([sym("sbfm"), 6n, 6n, 0n, 31n], __th_42);
  const __th_44 = cons([sym("add-r"), 7n, 0n, 6n], __th_43);
  const __th_45 = cons([sym("sub-r"), 0n, 0n, 6n], __th_44);
  const __th_46 = cons([sym("add-r"), 8n, 1n, 2n], __th_45);
  const __th_47 = cons([sym("sub-r"), 10n, 1n, 2n], __th_46);
  const __th_48 = cons([sym("add-i"), 11n, 31n, 160n], __th_47);
  const __th_49 = cons([sym("add-r-lsl"), 11n, 11n, 9n, 3n], __th_48);
  const __th_50 = cons([sym("add-r"), 1n, 7n, 8n], __th_49);
  const __th_51 = cons([sym("sbfm"), 1n, 1n, 3n, 63n], __th_50);
  const __th_52 = cons([sym("str-h"), 1n, 11n, 0n], __th_51);
  const __th_53 = cons([sym("add-r"), 1n, 0n, 10n], __th_52);
  const __th_54 = cons([sym("sbfm"), 1n, 1n, 3n, 63n], __th_53);
  const __th_55 = cons([sym("str-h"), 1n, 11n, 2n], __th_54);
  const __th_56 = cons([sym("sub-r"), 1n, 7n, 8n], __th_55);
  const __th_57 = cons([sym("sbfm"), 1n, 1n, 3n, 63n], __th_56);
  const __th_58 = cons([sym("str-h"), 1n, 11n, 4n], __th_57);
  const __th_59 = cons([sym("sub-r"), 1n, 0n, 10n], __th_58);
  const __th_60 = cons([sym("sbfm"), 1n, 1n, 3n, 63n], __th_59);
  const __th_61 = cons([sym("str-h"), 1n, 11n, 6n], __th_60);
  const __th_62 = cons([sym("add-i"), 9n, 9n, 1n], __th_61);
  const __th_63 = cons([sym("cmp-i"), 9n, 4n], __th_62);
  const __th_64 = cons([sym("bcond"), "lo", ".Lr5a_vf_wh"], __th_63);
  const __th_65 = cons([sym("ldr-x"), 0n, 31n, 160n], __th_64);
  const __th_66 = cons([sym("ldr-x"), 1n, 31n, 168n], __th_65);
  const __th_67 = cons([sym("orr-r"), 0n, 0n, 1n], __th_66);
  const __th_68 = cons([sym("ldr-x"), 1n, 31n, 176n], __th_67);
  const __th_69 = cons([sym("orr-r"), 0n, 0n, 1n], __th_68);
  const __th_70 = cons([sym("ldr-x"), 1n, 31n, 184n], __th_69);
  const __th_71 = cons([sym("orr-r"), 0n, 0n, 1n], __th_70);
  const __th_72 = cons([sym("cbz"), 0n, ".Lr5a_vf_ystart"], __th_71);
  const __th_73 = cons([sym("ldr-x"), 1n, 31n, 104n], __th_72);
  const __th_74 = cons([sym("movz"), 2n, 2n, 0n], __th_73);
  const __th_75 = cons([sym("orr-r"), 1n, 1n, 2n], __th_74);
  return cons([sym("str-x"), 1n, 31n, 104n], __th_75);
}

/** Emit per-MB recon phase `.Lr5a_vf_recon` for Lr5a_vp8_res (Y I16x16 or I4x4 + U + V pred & 4x4 IDCT!). */
// local
function xaR5aVp8Recon(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_vf_recon"], __th_1);
  const __th_3 = cons([sym("ldr-x"), 0n, 31n, 96n], __th_2);
  const __th_4 = cons([sym("cbnz"), 0n, ".Lr5a_vf_rif"], __th_3);
  const __th_5 = cons([sym("ldr-b"), 0n, 21n, 4n], __th_4);
  const __th_6 = cons([sym("ldr-x"), 1n, 31n, 64n], __th_5);
  const __th_7 = cons([sym("ldr-x"), 2n, 31n, 48n], __th_6);
  const __th_8 = cons([sym("movz"), 3n, 16n, 0n], __th_7);
  const __th_9 = cons([sym("ldr-x"), 4n, 31n, 32n], __th_8);
  const __th_10 = cons([sym("ldr-x"), 5n, 31n, 56n], __th_9);
  const __th_11 = cons([sym("cmp-i"), 5n, 0n], __th_10);
  const __th_12 = cons([sym("cset"), 5n, "ne"], __th_11);
  const __th_13 = cons([sym("bl"), ".Lr5a_psq"], __th_12);
  const __th_14 = cons([sym("ldr-x"), 0n, 31n, 104n], __th_13);
  const __th_15 = cons([sym("ubfm"), 0n, 0n, 1n, 1n], __th_14);
  const __th_16 = cons([sym("cbz"), 0n, ".Lr5a_vf_ruv"], __th_15);
  const __th_17 = cons([sym("movz"), 27n, 0n, 0n], __th_16);
  const __th_18 = cons([sym("lbl"), ".Lr5a_vf_ryl"], __th_17);
  const __th_19 = cons([sym("add-i"), 6n, 31n, 192n], __th_18);
  const __th_20 = cons([sym("ldr-rb"), 3n, 6n, 27n, 0n], __th_19);
  const __th_21 = cons([sym("add-i"), 0n, 31n, 256n], __th_20);
  const __th_22 = cons([sym("add-r-lsl"), 0n, 0n, 27n, 5n], __th_21);
  const __th_23 = cons([sym("ldr-x"), 6n, 31n, 104n], __th_22);
  const __th_24 = cons([sym("ubfm"), 6n, 6n, 0n, 0n], __th_23);
  const __th_25 = cons([sym("cbz"), 6n, ".Lr5a_vf_ryny"], __th_24);
  const __th_26 = cons([sym("add-i"), 7n, 31n, 160n], __th_25);
  const __th_27 = cons([sym("add-r-lsl"), 7n, 7n, 27n, 1n], __th_26);
  const __th_28 = cons([sym("ldr-h"), 8n, 7n, 0n], __th_27);
  const __th_29 = cons([sym("str-h"), 8n, 0n, 0n], __th_28);
  const __th_30 = cons([sym("cmp-i"), 3n, 1n], __th_29);
  const __th_31 = cons([sym("bcond"), "gt", ".Lr5a_vf_rygo"], __th_30);
  const __th_32 = cons([sym("cbz"), 8n, ".Lr5a_vf_ryn"], __th_31);
  const __th_33 = cons([sym("b"), ".Lr5a_vf_rygo"], __th_32);
  const __th_34 = cons([sym("lbl"), ".Lr5a_vf_ryny"], __th_33);
  const __th_35 = cons([sym("cmp-i"), 3n, 1n], __th_34);
  const __th_36 = cons([sym("bcond"), "le", ".Lr5a_vf_ryn"], __th_35);
  const __th_37 = cons([sym("str-h"), 31n, 0n, 0n], __th_36);
  const __th_38 = cons([sym("lbl"), ".Lr5a_vf_rygo"], __th_37);
  const __th_39 = cons([sym("ldr-x"), 2n, 31n, 48n], __th_38);
  const __th_40 = cons([sym("ldr-x"), 1n, 31n, 64n], __th_39);
  const __th_41 = cons([sym("ubfm"), 6n, 27n, 2n, 3n], __th_40);
  const __th_42 = cons([sym("ubfm"), 7n, 27n, 0n, 1n], __th_41);
  const __th_43 = cons([sym("mul"), 6n, 6n, 2n], __th_42);
  const __th_44 = cons([sym("add-r-lsl"), 1n, 1n, 6n, 2n], __th_43);
  const __th_45 = cons([sym("add-r-lsl"), 1n, 1n, 7n, 2n], __th_44);
  const __th_46 = cons([sym("bl"), ".Lr5a_vi_sub"], __th_45);
  const __th_47 = cons([sym("lbl"), ".Lr5a_vf_ryn"], __th_46);
  const __th_48 = cons([sym("add-i"), 27n, 27n, 1n], __th_47);
  const __th_49 = cons([sym("cmp-i"), 27n, 16n], __th_48);
  const __th_50 = cons([sym("bcond"), "lo", ".Lr5a_vf_ryl"], __th_49);
  const __th_51 = cons([sym("b"), ".Lr5a_vf_ruv"], __th_50);
  const __th_52 = cons([sym("lbl"), ".Lr5a_vf_rif"], __th_51);
  const __th_53 = cons([sym("movz"), 27n, 0n, 0n], __th_52);
  const __th_54 = cons([sym("lbl"), ".Lr5a_vf_ril"], __th_53);
  const __th_55 = cons([sym("ubfm"), 6n, 27n, 2n, 3n], __th_54);
  const __th_56 = cons([sym("ubfm"), 7n, 27n, 0n, 1n], __th_55);
  const __th_57 = cons([sym("ldr-x"), 3n, 31n, 32n], __th_56);
  const __th_58 = cons([sym("ubfm"), 8n, 3n, 61n, 60n], __th_57);
  const __th_59 = cons([sym("orr-r"), 3n, 3n, 8n], __th_58);
  const __th_60 = cons([sym("ldr-x"), 8n, 31n, 56n], __th_59);
  const __th_61 = cons([sym("cbz"), 8n, ".Lr5a_vf_rfl"], __th_60);
  const __th_62 = cons([sym("movz"), 9n, 2n, 0n], __th_61);
  const __th_63 = cons([sym("orr-r"), 3n, 3n, 9n], __th_62);
  const __th_64 = cons([sym("lbl"), ".Lr5a_vf_rfl"], __th_63);
  const __th_65 = cons([sym("add-i"), 8n, 8n, 1n], __th_64);
  const __th_66 = cons([sym("ldr-x"), 9n, 31n, 40n], __th_65);
  const __th_67 = cons([sym("cmp-r"), 8n, 9n], __th_66);
  const __th_68 = cons([sym("bcond"), "hs", ".Lr5a_vf_rfr"], __th_67);
  const __th_69 = cons([sym("movz"), 9n, 16n, 0n], __th_68);
  const __th_70 = cons([sym("orr-r"), 3n, 3n, 9n], __th_69);
  const __th_71 = cons([sym("lbl"), ".Lr5a_vf_rfr"], __th_70);
  const __th_72 = cons([sym("orr-r-lsl"), 3n, 3n, 6n, 5n], __th_71);
  const __th_73 = cons([sym("cbz"), 6n, ".Lr5a_vf_rsy"], __th_72);
  const __th_74 = cons([sym("movz"), 9n, 1n, 0n], __th_73);
  const __th_75 = cons([sym("orr-r"), 3n, 3n, 9n], __th_74);
  const __th_76 = cons([sym("lbl"), ".Lr5a_vf_rsy"], __th_75);
  const __th_77 = cons([sym("cbz"), 7n, ".Lr5a_vf_rsx"], __th_76);
  const __th_78 = cons([sym("movz"), 9n, 2n, 0n], __th_77);
  const __th_79 = cons([sym("orr-r"), 3n, 3n, 9n], __th_78);
  const __th_80 = cons([sym("lbl"), ".Lr5a_vf_rsx"], __th_79);
  const __th_81 = cons([sym("cmp-i"), 7n, 3n], __th_80);
  const __th_82 = cons([sym("bcond"), "hs", ".Lr5a_vf_rst"], __th_81);
  const __th_83 = cons([sym("movz"), 9n, 4n, 0n], __th_82);
  const __th_84 = cons([sym("orr-r"), 3n, 3n, 9n], __th_83);
  const __th_85 = cons([sym("lbl"), ".Lr5a_vf_rst"], __th_84);
  const __th_86 = cons([sym("add-i"), 8n, 21n, 4n], __th_85);
  const __th_87 = cons([sym("ldr-rb"), 0n, 8n, 27n, 0n], __th_86);
  const __th_88 = cons([sym("ldr-x"), 2n, 31n, 48n], __th_87);
  const __th_89 = cons([sym("ldr-x"), 1n, 31n, 64n], __th_88);
  const __th_90 = cons([sym("mul"), 8n, 6n, 2n], __th_89);
  const __th_91 = cons([sym("add-r-lsl"), 1n, 1n, 8n, 2n], __th_90);
  const __th_92 = cons([sym("add-r-lsl"), 1n, 1n, 7n, 2n], __th_91);
  const __th_93 = cons([sym("bl"), ".Lr5a_p4"], __th_92);
  const __th_94 = cons([sym("ldr-x"), 8n, 31n, 104n], __th_93);
  const __th_95 = cons([sym("ubfm"), 8n, 8n, 1n, 1n], __th_94);
  const __th_96 = cons([sym("cbz"), 8n, ".Lr5a_vf_rin"], __th_95);
  const __th_97 = cons([sym("add-i"), 8n, 31n, 192n], __th_96);
  const __th_98 = cons([sym("ldr-rb"), 3n, 8n, 27n, 0n], __th_97);
  const __th_99 = cons([sym("cbz"), 3n, ".Lr5a_vf_rin"], __th_98);
  const __th_100 = cons([sym("add-i"), 0n, 31n, 256n], __th_99);
  const __th_101 = cons([sym("add-r-lsl"), 0n, 0n, 27n, 5n], __th_100);
  const __th_102 = cons([sym("ldr-x"), 2n, 31n, 48n], __th_101);
  const __th_103 = cons([sym("ldr-x"), 1n, 31n, 64n], __th_102);
  const __th_104 = cons([sym("ubfm"), 6n, 27n, 2n, 3n], __th_103);
  const __th_105 = cons([sym("ubfm"), 7n, 27n, 0n, 1n], __th_104);
  const __th_106 = cons([sym("mul"), 8n, 6n, 2n], __th_105);
  const __th_107 = cons([sym("add-r-lsl"), 1n, 1n, 8n, 2n], __th_106);
  const __th_108 = cons([sym("add-r-lsl"), 1n, 1n, 7n, 2n], __th_107);
  const __th_109 = cons([sym("bl"), ".Lr5a_vi_sub"], __th_108);
  const __th_110 = cons([sym("lbl"), ".Lr5a_vf_rin"], __th_109);
  const __th_111 = cons([sym("add-i"), 27n, 27n, 1n], __th_110);
  const __th_112 = cons([sym("cmp-i"), 27n, 16n], __th_111);
  const __th_113 = cons([sym("bcond"), "lo", ".Lr5a_vf_ril"], __th_112);
  const __th_114 = cons([sym("lbl"), ".Lr5a_vf_ruv"], __th_113);
  const __th_115 = cons([sym("ldr-b"), 0n, 21n, 3n], __th_114);
  const __th_116 = cons([sym("ldr-x"), 1n, 31n, 72n], __th_115);
  const __th_117 = cons([sym("ldr-x"), 2n, 31n, 48n], __th_116);
  const __th_118 = cons([sym("ubfm"), 2n, 2n, 1n, 63n], __th_117);
  const __th_119 = cons([sym("movz"), 3n, 8n, 0n], __th_118);
  const __th_120 = cons([sym("ldr-x"), 4n, 31n, 32n], __th_119);
  const __th_121 = cons([sym("ldr-x"), 5n, 31n, 56n], __th_120);
  const __th_122 = cons([sym("cmp-i"), 5n, 0n], __th_121);
  const __th_123 = cons([sym("cset"), 5n, "ne"], __th_122);
  const __th_124 = cons([sym("bl"), ".Lr5a_psq"], __th_123);
  const __th_125 = cons([sym("ldr-b"), 0n, 21n, 3n], __th_124);
  const __th_126 = cons([sym("ldr-x"), 1n, 31n, 80n], __th_125);
  const __th_127 = cons([sym("ldr-x"), 2n, 31n, 48n], __th_126);
  const __th_128 = cons([sym("ubfm"), 2n, 2n, 1n, 63n], __th_127);
  const __th_129 = cons([sym("movz"), 3n, 8n, 0n], __th_128);
  const __th_130 = cons([sym("ldr-x"), 4n, 31n, 32n], __th_129);
  const __th_131 = cons([sym("ldr-x"), 5n, 31n, 56n], __th_130);
  const __th_132 = cons([sym("cmp-i"), 5n, 0n], __th_131);
  const __th_133 = cons([sym("cset"), 5n, "ne"], __th_132);
  const __th_134 = cons([sym("bl"), ".Lr5a_psq"], __th_133);
  const __th_135 = cons([sym("ldr-x"), 0n, 31n, 104n], __th_134);
  const __th_136 = cons([sym("ubfm"), 0n, 0n, 1n, 1n], __th_135);
  const __th_137 = cons([sym("cbz"), 0n, ".Lr5a_vf_mbdn"], __th_136);
  const __th_138 = cons([sym("movz"), 27n, 16n, 0n], __th_137);
  const __th_139 = cons([sym("lbl"), ".Lr5a_vf_ruvl"], __th_138);
  const __th_140 = cons([sym("add-i"), 6n, 31n, 192n], __th_139);
  const __th_141 = cons([sym("ldr-rb"), 3n, 6n, 27n, 0n], __th_140);
  const __th_142 = cons([sym("cbz"), 3n, ".Lr5a_vf_ruvn"], __th_141);
  const __th_143 = cons([sym("add-i"), 0n, 31n, 256n], __th_142);
  const __th_144 = cons([sym("add-r-lsl"), 0n, 0n, 27n, 5n], __th_143);
  const __th_145 = cons([sym("ldr-x"), 2n, 31n, 48n], __th_144);
  const __th_146 = cons([sym("ubfm"), 2n, 2n, 1n, 63n], __th_145);
  const __th_147 = cons([sym("ldr-x"), 1n, 31n, 72n], __th_146);
  const __th_148 = cons([sym("cmp-i"), 27n, 20n], __th_147);
  const __th_149 = cons([sym("bcond"), "lo", ".Lr5a_vf_ruvp"], __th_148);
  const __th_150 = cons([sym("ldr-x"), 1n, 31n, 80n], __th_149);
  const __th_151 = cons([sym("lbl"), ".Lr5a_vf_ruvp"], __th_150);
  const __th_152 = cons([sym("ubfm"), 6n, 27n, 1n, 1n], __th_151);
  const __th_153 = cons([sym("ubfm"), 7n, 27n, 0n, 0n], __th_152);
  const __th_154 = cons([sym("mul"), 6n, 6n, 2n], __th_153);
  const __th_155 = cons([sym("add-r-lsl"), 1n, 1n, 6n, 2n], __th_154);
  const __th_156 = cons([sym("add-r-lsl"), 1n, 1n, 7n, 2n], __th_155);
  const __th_157 = cons([sym("bl"), ".Lr5a_vi_sub"], __th_156);
  const __th_158 = cons([sym("lbl"), ".Lr5a_vf_ruvn"], __th_157);
  const __th_159 = cons([sym("add-i"), 27n, 27n, 1n], __th_158);
  const __th_160 = cons([sym("cmp-i"), 27n, 24n], __th_159);
  const __th_161 = cons([sym("bcond"), "lo", ".Lr5a_vf_ruvl"], __th_160);
  return cons([sym("b"), ".Lr5a_vf_mbdn"], __th_161);
}

/**
 * Emit AArch64 fused whole-row VP8 decoder `.Lr5a_vp8_res` (`rt_r5_vp8_lpf_hw` bits16..19 == 1, flt=20 mode=0).
 * Enables Alien's 3-slot L1/L2-hot streaming VP8 pipeline natively on Android ARM64 & Apple Silicon!
 */
export function xaR5aVp8ResOnto(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_vp8_res"], __th_1);
  const __th_3 = cons([sym("sub-i"), 31n, 31n, 1216n], __th_2);
  const __th_4 = cons([sym("str-x"), 19n, 31n, 1136n], __th_3);
  const __th_5 = cons([sym("str-x"), 20n, 31n, 1144n], __th_4);
  const __th_6 = cons([sym("str-x"), 21n, 31n, 1152n], __th_5);
  const __th_7 = cons([sym("str-x"), 22n, 31n, 1160n], __th_6);
  const __th_8 = cons([sym("str-x"), 23n, 31n, 1168n], __th_7);
  const __th_9 = cons([sym("str-x"), 24n, 31n, 1176n], __th_8);
  const __th_10 = cons([sym("str-x"), 25n, 31n, 1184n], __th_9);
  const __th_11 = cons([sym("str-x"), 26n, 31n, 1192n], __th_10);
  const __th_12 = cons([sym("str-x"), 27n, 31n, 1200n], __th_11);
  const __th_13 = cons([sym("str-x"), 30n, 31n, 1208n], __th_12);
  const __th_14 = cons([sym("mov-rr"), 19n, 1n], __th_13);
  const __th_15 = cons([sym("mov-rr"), 20n, 3n], __th_14);
  const __th_16 = cons([sym("str-x"), 2n, 31n, 0n], __th_15);
  const __th_17 = cons([sym("str-x"), 1n, 31n, 8n], __th_16);
  const __th_18 = cons([sym("ubfm"), 6n, 0n, 20n, 20n], __th_17);
  const __th_19 = cons([sym("str-x"), 6n, 31n, 32n], __th_18);
  const __th_20 = cons([sym("ubfm"), 7n, 0n, 21n, 31n], __th_19);
  const __th_21 = cons([sym("str-x"), 7n, 31n, 40n], __th_20);
  const __th_22 = cons([sym("ubfm"), 0n, 0n, 32n, 63n], __th_21);
  const __th_23 = cons([sym("add-r"), 22n, 2n, 0n], __th_22);
  const __th_24 = cons([sym("sub-i"), 22n, 22n, 4n], __th_23);
  const __th_25 = cons([sym("ubfm"), 8n, 7n, 60n, 59n], __th_24);
  const __th_26 = cons([sym("str-x"), 8n, 31n, 48n], __th_25);
  const __th_27 = cons([sym("add-r-lsl"), 9n, 8n, 8n, 3n], __th_26);
  const __th_28 = cons([sym("ubfm"), 9n, 9n, 61n, 60n], __th_27);
  const __th_29 = cons([sym("add-r"), 9n, 19n, 9n], __th_28);
  const __th_30 = cons([sym("str-x"), 9n, 31n, 16n], __th_29);
  const __th_31 = cons([sym("ubfm"), 10n, 7n, 63n, 62n], __th_30);
  const __th_32 = cons([sym("add-i"), 10n, 10n, 103n], __th_31);
  const __th_33 = cons([sym("ubfm"), 10n, 10n, 3n, 63n], __th_32);
  const __th_34 = cons([sym("ubfm"), 10n, 10n, 61n, 60n], __th_33);
  const __th_35 = cons([sym("add-r"), 10n, 9n, 10n], __th_34);
  const __th_36 = cons([sym("str-x"), 10n, 31n, 24n], __th_35);
  const __th_37 = cons([sym("ldr-x"), 23n, 9n, 0n], __th_36);
  const __th_38 = cons([sym("add-r"), 23n, 23n, 2n], __th_37);
  const __th_39 = cons([sym("ldr-x"), 24n, 9n, 8n], __th_38);
  const __th_40 = cons([sym("ldr-x"), 25n, 9n, 16n], __th_39);
  const __th_41 = cons([sym("sub-i"), 25n, 25n, 1n], __th_40);
  const __th_42 = cons([sym("ldr-x"), 26n, 9n, 24n], __th_41);
  const __th_43 = cons([sym("movn"), 1n, 6n, 0n], __th_42);
  const __th_44 = cons([sym("cmp-r"), 26n, 1n], __th_43);
  const __th_45 = cons([sym("bcond"), "ge", ".Lr5a_vf_shi"], __th_44);
  const __th_46 = cons([sym("movz"), 24n, 0n, 0n], __th_45);
  const __th_47 = cons([sym("b"), ".Lr5a_vf_shd"], __th_46);
  const __th_48 = cons([sym("lbl"), ".Lr5a_vf_shi"], __th_47);
  const __th_49 = cons([sym("movz"), 1n, 56n, 0n], __th_48);
  const __th_50 = cons([sym("sub-r"), 1n, 1n, 26n], __th_49);
  const __th_51 = cons([sym("lslv"), 24n, 24n, 1n], __th_50);
  const __th_52 = cons([sym("lbl"), ".Lr5a_vf_shd"], __th_51);
  const __th_53 = cons([sym("str-x"), 31n, 31n, 56n], __th_52);
  const __th_54 = cons([sym("str-x"), 31n, 31n, 232n], __th_53);
  const __th_55 = cons([sym("str-x"), 31n, 31n, 240n], __th_54);
  const __th_56 = cons([sym("lbl"), ".Lr5a_vf_mlp"], __th_55);
  const __th_57 = cons([sym("ldr-x"), 0n, 31n, 56n], __th_56);
  const __th_58 = cons([sym("ldr-x"), 1n, 31n, 40n], __th_57);
  const __th_59 = cons([sym("cmp-r"), 0n, 1n], __th_58);
  const __th_60 = cons([sym("bcond"), "hs", ".Lr5a_vf_ok"], __th_59);
  const __th_61 = cons([sym("str-x"), 23n, 31n, 1088n], __th_60);
  const __th_62 = cons([sym("str-x"), 24n, 31n, 1096n], __th_61);
  const __th_63 = cons([sym("str-x"), 25n, 31n, 1104n], __th_62);
  const __th_64 = cons([sym("str-x"), 26n, 31n, 1112n], __th_63);
  const __th_65 = cons([sym("ldr-x"), 6n, 31n, 232n], __th_64);
  const __th_66 = cons([sym("str-x"), 6n, 31n, 1120n], __th_65);
  const __th_67 = cons([sym("ldr-b"), 6n, 31n, 240n], __th_66);
  const __th_68 = cons([sym("str-x"), 6n, 31n, 1128n], __th_67);
  const __th_69 = cons([sym("add-r-lsl"), 21n, 0n, 0n, 2n], __th_68);
  const __th_70 = cons([sym("add-r-lsl"), 21n, 20n, 21n, 2n], __th_69);
  const __th_71 = cons([sym("add-i"), 21n, 21n, 1456n], __th_70);
  const __th_72 = cons([sym("ldr-x"), 7n, 31n, 48n], __th_71);
  const __th_73 = cons([sym("ubfm"), 8n, 7n, 59n, 58n], __th_72);
  const __th_74 = cons([sym("add-r-lsl"), 8n, 8n, 0n, 4n], __th_73);
  const __th_75 = cons([sym("add-r"), 8n, 8n, 19n], __th_74);
  const __th_76 = cons([sym("str-x"), 8n, 31n, 64n], __th_75);
  const __th_77 = cons([sym("ubfm"), 8n, 7n, 58n, 57n], __th_76);
  const __th_78 = cons([sym("ubfm"), 9n, 7n, 61n, 60n], __th_77);
  const __th_79 = cons([sym("sub-r"), 8n, 8n, 9n], __th_78);
  const __th_80 = cons([sym("add-r-lsl"), 8n, 8n, 0n, 3n], __th_79);
  const __th_81 = cons([sym("add-r"), 8n, 8n, 19n], __th_80);
  const __th_82 = cons([sym("str-x"), 8n, 31n, 72n], __th_81);
  const __th_83 = cons([sym("ubfm"), 8n, 7n, 58n, 57n], __th_82);
  const __th_84 = cons([sym("ubfm"), 9n, 7n, 62n, 61n], __th_83);
  const __th_85 = cons([sym("add-r"), 8n, 8n, 9n], __th_84);
  const __th_86 = cons([sym("add-r-lsl"), 8n, 8n, 0n, 3n], __th_85);
  const __th_87 = cons([sym("add-r"), 8n, 8n, 19n], __th_86);
  const __th_88 = cons([sym("str-x"), 8n, 31n, 80n], __th_87);
  const __th_89 = cons([sym("ldr-x"), 11n, 31n, 16n], __th_88);
  const __th_90 = cons([sym("add-i"), 11n, 11n, 96n], __th_89);
  const __th_91 = cons([sym("add-r-lsl"), 11n, 11n, 0n, 1n], __th_90);
  const __th_92 = cons([sym("ldr-h"), 7n, 11n, 0n], __th_91);
  const __th_93 = cons([sym("str-x"), 31n, 31n, 216n], __th_92);
  const __th_94 = cons([sym("str-x"), 31n, 31n, 224n], __th_93);
  const __th_95 = cons([sym("cbz"), 7n, ".Lr5a_vf_ntdn"], __th_94);
  const __th_96 = cons([sym("movz"), 1n, 0n, 0n], __th_95);
  const __th_97 = cons([sym("movz"), 6n, 11n, 0n], __th_96);
  const __th_98 = cons([sym("lbl"), ".Lr5a_vf_ntu"], __th_97);
  const __th_99 = cons([sym("ubfm"), 8n, 7n, 0n, 0n], __th_98);
  const __th_100 = cons([sym("cbz"), 8n, ".Lr5a_vf_nt0"], __th_99);
  const __th_101 = cons([sym("add-i"), 9n, 31n, 216n], __th_100);
  const __th_102 = cons([sym("str-rb"), 6n, 9n, 1n, 0n], __th_101);
  const __th_103 = cons([sym("lbl"), ".Lr5a_vf_nt0"], __th_102);
  const __th_104 = cons([sym("ubfm"), 7n, 7n, 1n, 63n], __th_103);
  const __th_105 = cons([sym("add-i"), 1n, 1n, 1n], __th_104);
  const __th_106 = cons([sym("cbnz"), 7n, ".Lr5a_vf_ntu"], __th_105);
  const __th_107 = cons([sym("lbl"), ".Lr5a_vf_ntdn"], __th_106);
  const __th_108 = cons([sym("ldr-b"), 0n, 21n, 2n], __th_107);
  const __th_109 = cons([sym("str-x"), 0n, 31n, 96n], __th_108);
  const __th_110 = cons([sym("str-x"), 31n, 31n, 104n], __th_109);
  const __th_111 = cons([sym("str-x"), 31n, 31n, 192n], __th_110);
  const __th_112 = cons([sym("str-x"), 31n, 31n, 200n], __th_111);
  const __th_113 = cons([sym("str-x"), 31n, 31n, 208n], __th_112);
  const __th_114 = cons([sym("ldr-b"), 1n, 21n, 1n], __th_113);
  const __th_115 = cons([sym("cbz"), 1n, ".Lr5a_vf_nosk"], __th_114);
  const __th_116 = cons([sym("str-x"), 31n, 31n, 216n], __th_115);
  const __th_117 = cons([sym("str-x"), 31n, 31n, 232n], __th_116);
  const __th_118 = cons([sym("cbnz"), 0n, ".Lr5a_vf_recon"], __th_117);
  const __th_119 = cons([sym("str-b"), 31n, 31n, 224n], __th_118);
  const __th_120 = cons([sym("str-b"), 31n, 31n, 240n], __th_119);
  const __th_121 = cons([sym("b"), ".Lr5a_vf_recon"], __th_120);
  const __th_122 = cons([sym("lbl"), ".Lr5a_vf_nosk"], __th_121);
  const __th_123 = cons([sym("ldr-b"), 0n, 21n, 0n], __th_122);
  const __th_124 = cons([sym("ubfm"), 0n, 0n, 0n, 1n], __th_123);
  const __th_125 = cons([sym("add-r-lsl"), 1n, 0n, 0n, 1n], __th_124);
  const __th_126 = cons([sym("ubfm"), 1n, 1n, 62n, 61n], __th_125);
  const __th_127 = cons([sym("add-r"), 1n, 20n, 1n], __th_126);
  const __th_128 = cons([sym("add-i"), 1n, 1n, 1408n], __th_127);
  const __th_129 = cons([sym("str-x"), 1n, 31n, 88n], __th_128);
  const __th_130 = cons([sym("ldr-x"), 0n, 31n, 96n], __th_129);
  const __th_131 = cons([sym("cbnz"), 0n, ".Lr5a_vf_ystart"], __th_130);
  const __th_132 = cons([sym("movz"), 0n, 24n, 0n], __th_131);
  const __th_133 = cons([sym("str-x"), 0n, 31n, 144n], __th_132);
  const __th_134 = cons([sym("movz"), 8n, 0n, 0n], __th_133);
  const __th_135 = cons([sym("str-x"), 8n, 31n, 112n], __th_134);
  const __th_136 = cons([sym("add-i"), 10n, 20n, 264n], __th_135);
  const __th_137 = cons([sym("add-i"), 0n, 31n, 160n], __th_136);
  const __th_138 = cons([sym("str-x"), 0n, 31n, 120n], __th_137);
  const __th_139 = cons([sym("ldr-h"), 0n, 1n, 4n], __th_138);
  const __th_140 = cons([sym("str-x"), 0n, 31n, 128n], __th_139);
  const __th_141 = cons([sym("ldr-h"), 0n, 1n, 6n], __th_140);
  const __th_142 = cons([sym("str-x"), 0n, 31n, 136n], __th_141);
  const __th_143 = cons([sym("ldr-b"), 9n, 31n, 224n], __th_142);
  const __th_144 = cons([sym("ldr-b"), 2n, 31n, 240n], __th_143);
  const __th_145 = cons([sym("add-r"), 9n, 9n, 2n], __th_144);
  const __th_146 = cons([sym("b"), ".Lr5a_vf_dec"], __th_145);
  const __th_147 = cons([sym("lbl"), ".Lr5a_vf_bret"], __th_146);
  const __th_148 = cons([sym("ldr-x"), 0n, 31n, 144n], __th_147);
  const __th_149 = cons([sym("cmp-i"), 0n, 24n], __th_148);
  const __th_150 = cons([sym("bcond"), "ne", ".Lr5a_vf_fyuv"], __th_149);
  const __th_151 = cons([sym("movz"), 6n, 0n, 0n], __th_150);
  const __th_152 = cons([sym("cbz"), 8n, ".Lr5a_vf_y20"], __th_151);
  const __th_153 = cons([sym("movz"), 6n, 11n, 0n], __th_152);
  const __th_154 = cons([sym("lbl"), ".Lr5a_vf_y20"], __th_153);
  const __th_155 = cons([sym("str-b"), 6n, 31n, 224n], __th_154);
  const __th_156 = cons([sym("str-b"), 6n, 31n, 240n], __th_155);
  const __th_157 = cons([sym("cbz"), 8n, ".Lr5a_vf_ystart"], __th_156);
  const __th_158 = cons([sym("movz"), 0n, 1n, 0n], __th_157);
  const __th_159 = cons([sym("str-x"), 0n, 31n, 104n], __th_158);
  const __th_160 = xaR5aVp8Wht(__th_159);
  const __th_161 = cons([sym("lbl"), ".Lr5a_vf_ystart"], __th_160);
  const __th_162 = cons([sym("ldr-x"), 6n, 31n, 88n], __th_161);
  const __th_163 = cons([sym("ldr-x"), 7n, 31n, 96n], __th_162);
  const __th_164 = cons([sym("movz"), 1n, 1n, 0n], __th_163);
  const __th_165 = cons([sym("mov-rr"), 10n, 20n], __th_164);
  const __th_166 = cons([sym("cbz"), 7n, ".Lr5a_vf_ysa"], __th_165);
  const __th_167 = cons([sym("movz"), 1n, 0n, 0n], __th_166);
  const __th_168 = cons([sym("add-i"), 10n, 20n, 792n], __th_167);
  const __th_169 = cons([sym("lbl"), ".Lr5a_vf_ysa"], __th_168);
  const __th_170 = cons([sym("str-x"), 1n, 31n, 112n], __th_169);
  const __th_171 = cons([sym("ldr-h"), 1n, 6n, 0n], __th_170);
  const __th_172 = cons([sym("str-x"), 1n, 31n, 128n], __th_171);
  const __th_173 = cons([sym("ldr-h"), 1n, 6n, 2n], __th_172);
  const __th_174 = cons([sym("str-x"), 1n, 31n, 136n], __th_173);
  const __th_175 = cons([sym("str-x"), 31n, 31n, 144n], __th_174);
  const __th_176 = cons([sym("lbl"), ".Lr5a_vf_blp"], __th_175);
  const __th_177 = cons([sym("ldr-x"), 0n, 31n, 144n], __th_176);
  const __th_178 = cons([sym("cmp-i"), 0n, 24n], __th_177);
  const __th_179 = cons([sym("bcond"), "hs", ".Lr5a_vf_recon"], __th_178);
  const __th_180 = cons([sym("cmp-i"), 0n, 16n], __th_179);
  const __th_181 = cons([sym("bcond"), "ne", ".Lr5a_vf_bctx"], __th_180);
  const __th_182 = cons([sym("ldr-x"), 6n, 31n, 88n], __th_181);
  const __th_183 = cons([sym("str-x"), 31n, 31n, 112n], __th_182);
  const __th_184 = cons([sym("add-i"), 10n, 20n, 528n], __th_183);
  const __th_185 = cons([sym("ldr-h"), 1n, 6n, 8n], __th_184);
  const __th_186 = cons([sym("str-x"), 1n, 31n, 128n], __th_185);
  const __th_187 = cons([sym("ldr-h"), 1n, 6n, 10n], __th_186);
  const __th_188 = cons([sym("str-x"), 1n, 31n, 136n], __th_187);
  const __th_189 = cons([sym("lbl"), ".Lr5a_vf_bctx"], __th_188);
  const __th_190 = cons([sym("add-i"), 6n, 31n, 256n], __th_189);
  const __th_191 = cons([sym("add-r-lsl"), 6n, 6n, 0n, 5n], __th_190);
  const __th_192 = cons([sym("str-x"), 6n, 31n, 120n], __th_191);
  const __th_193 = cons([sym("add-i"), 6n, 20n, 1344n], __th_192);
  const __th_194 = cons([sym("ldr-rb"), 6n, 6n, 0n, 0n], __th_193);
  const __th_195 = cons([sym("str-x"), 6n, 31n, 152n], __th_194);
  const __th_196 = cons([sym("ubfm"), 1n, 6n, 0n, 3n], __th_195);
  const __th_197 = cons([sym("add-i"), 7n, 31n, 216n], __th_196);
  const __th_198 = cons([sym("ldr-rb"), 9n, 7n, 1n, 0n], __th_197);
  const __th_199 = cons([sym("ubfm"), 1n, 6n, 4n, 7n], __th_198);
  const __th_200 = cons([sym("add-i"), 7n, 31n, 232n], __th_199);
  const __th_201 = cons([sym("ldr-rb"), 7n, 7n, 1n, 0n], __th_200);
  const __th_202 = cons([sym("add-r"), 9n, 9n, 7n], __th_201);
  const __th_203 = cons([sym("ldr-x"), 8n, 31n, 112n], __th_202);
  const __th_204 = cons([sym("b"), ".Lr5a_vf_dec"], __th_203);
  const __th_205 = cons([sym("lbl"), ".Lr5a_vf_fyuv"], __th_204);
  const __th_206 = cons([sym("add-i"), 6n, 31n, 192n], __th_205);
  const __th_207 = cons([sym("str-rb"), 8n, 6n, 0n, 0n], __th_206);
  const __th_208 = cons([sym("ldr-x"), 7n, 31n, 112n], __th_207);
  const __th_209 = cons([sym("movz"), 11n, 0n, 0n], __th_208);
  const __th_210 = cons([sym("cmp-r"), 8n, 7n], __th_209);
  const __th_211 = cons([sym("bcond"), "le", ".Lr5a_vf_fn0"], __th_210);
  const __th_212 = cons([sym("movz"), 11n, 11n, 0n], __th_211);
  const __th_213 = cons([sym("cmp-i"), 8n, 1n], __th_212);
  const __th_214 = cons([sym("bcond"), "gt", ".Lr5a_vf_fshz"], __th_213);
  const __th_215 = cons([sym("ldr-x"), 6n, 31n, 120n], __th_214);
  const __th_216 = cons([sym("ldr-h"), 6n, 6n, 0n], __th_215);
  const __th_217 = cons([sym("cbz"), 6n, ".Lr5a_vf_fn0"], __th_216);
  const __th_218 = cons([sym("lbl"), ".Lr5a_vf_fshz"], __th_217);
  const __th_219 = cons([sym("ldr-x"), 2n, 31n, 104n], __th_218);
  const __th_220 = cons([sym("movz"), 6n, 2n, 0n], __th_219);
  const __th_221 = cons([sym("orr-r"), 2n, 2n, 6n], __th_220);
  const __th_222 = cons([sym("str-x"), 2n, 31n, 104n], __th_221);
  const __th_223 = cons([sym("lbl"), ".Lr5a_vf_fn0"], __th_222);
  const __th_224 = cons([sym("ldr-x"), 6n, 31n, 152n], __th_223);
  const __th_225 = cons([sym("ubfm"), 1n, 6n, 0n, 3n], __th_224);
  const __th_226 = cons([sym("add-i"), 7n, 31n, 216n], __th_225);
  const __th_227 = cons([sym("str-rb"), 11n, 7n, 1n, 0n], __th_226);
  const __th_228 = cons([sym("ubfm"), 1n, 6n, 4n, 7n], __th_227);
  const __th_229 = cons([sym("add-i"), 7n, 31n, 232n], __th_228);
  const __th_230 = cons([sym("str-rb"), 11n, 7n, 1n, 0n], __th_229);
  const __th_231 = cons([sym("add-i"), 0n, 0n, 1n], __th_230);
  const __th_232 = cons([sym("str-x"), 0n, 31n, 144n], __th_231);
  const __th_233 = cons([sym("b"), ".Lr5a_vf_blp"], __th_232);
  const __th_234 = cons([sym("lbl"), ".Lr5a_vf_mbdn"], __th_233);
  const __th_235 = cons([sym("movz"), 7n, 0n, 0n], __th_234);
  const __th_236 = cons([sym("movz"), 1n, 0n, 0n], __th_235);
  const __th_237 = cons([sym("add-i"), 6n, 31n, 216n], __th_236);
  const __th_238 = cons([sym("lbl"), ".Lr5a_vf_pkt"], __th_237);
  const __th_239 = cons([sym("ldr-rb"), 8n, 6n, 1n, 0n], __th_238);
  const __th_240 = cons([sym("cbz"), 8n, ".Lr5a_vf_pkt0"], __th_239);
  const __th_241 = cons([sym("movz"), 9n, 1n, 0n], __th_240);
  const __th_242 = cons([sym("lslv"), 9n, 9n, 1n], __th_241);
  const __th_243 = cons([sym("orr-r"), 7n, 7n, 9n], __th_242);
  const __th_244 = cons([sym("lbl"), ".Lr5a_vf_pkt0"], __th_243);
  const __th_245 = cons([sym("add-i"), 1n, 1n, 1n], __th_244);
  const __th_246 = cons([sym("cmp-i"), 1n, 9n], __th_245);
  const __th_247 = cons([sym("bcond"), "lo", ".Lr5a_vf_pkt"], __th_246);
  const __th_248 = cons([sym("ldr-x"), 0n, 31n, 56n], __th_247);
  const __th_249 = cons([sym("ldr-x"), 11n, 31n, 16n], __th_248);
  const __th_250 = cons([sym("add-i"), 11n, 11n, 96n], __th_249);
  const __th_251 = cons([sym("add-r-lsl"), 11n, 11n, 0n, 1n], __th_250);
  const __th_252 = cons([sym("str-h"), 7n, 11n, 0n], __th_251);
  const __th_253 = cons([sym("ldr-b"), 2n, 21n, 0n], __th_252);
  const __th_254 = cons([sym("ubfm"), 2n, 2n, 0n, 1n], __th_253);
  const __th_255 = cons([sym("ldr-x"), 6n, 31n, 96n], __th_254);
  const __th_256 = cons([sym("add-r-lsl"), 2n, 6n, 2n, 1n], __th_255);
  const __th_257 = cons([sym("ldr-x"), 11n, 31n, 16n], __th_256);
  const __th_258 = cons([sym("add-i"), 11n, 11n, 64n], __th_257);
  const __th_259 = cons([sym("ldr-rw"), 2n, 11n, 2n, 1n], __th_258);
  const __th_260 = cons([sym("cbnz"), 6n, ".Lr5a_vf_lfst"], __th_259);
  const __th_261 = cons([sym("ldr-b"), 7n, 21n, 1n], __th_260);
  const __th_262 = cons([sym("cbnz"), 7n, ".Lr5a_vf_lfsk"], __th_261);
  const __th_263 = cons([sym("ldr-x"), 7n, 31n, 104n], __th_262);
  const __th_264 = cons([sym("ubfm"), 7n, 7n, 1n, 1n], __th_263);
  const __th_265 = cons([sym("cbnz"), 7n, ".Lr5a_vf_lfst"], __th_264);
  const __th_266 = cons([sym("lbl"), ".Lr5a_vf_lfsk"], __th_265);
  const __th_267 = cons([sym("movz"), 7n, 256n, 1n], __th_266);
  const __th_268 = cons([sym("orr-r"), 2n, 2n, 7n], __th_267);
  const __th_269 = cons([sym("lbl"), ".Lr5a_vf_lfst"], __th_268);
  const __th_270 = cons([sym("ldr-x"), 11n, 31n, 24n], __th_269);
  const __th_271 = cons([sym("str-rw"), 2n, 11n, 0n, 1n], __th_270);
  const __th_272 = cons([sym("add-i"), 0n, 0n, 1n], __th_271);
  const __th_273 = cons([sym("str-x"), 0n, 31n, 56n], __th_272);
  const __th_274 = cons([sym("b"), ".Lr5a_vf_mlp"], __th_273);
  const __th_275 = cons([sym("lbl"), ".Lr5a_vf_eof"], __th_274);
  const __th_276 = cons([sym("ldr-x"), 23n, 31n, 1088n], __th_275);
  const __th_277 = cons([sym("ldr-x"), 24n, 31n, 1096n], __th_276);
  const __th_278 = cons([sym("ldr-x"), 25n, 31n, 1104n], __th_277);
  const __th_279 = cons([sym("ldr-x"), 26n, 31n, 1112n], __th_278);
  const __th_280 = cons([sym("ldr-x"), 6n, 31n, 1120n], __th_279);
  const __th_281 = cons([sym("str-x"), 6n, 31n, 232n], __th_280);
  const __th_282 = cons([sym("ldr-x"), 6n, 31n, 1128n], __th_281);
  const __th_283 = cons([sym("str-b"), 6n, 31n, 240n], __th_282);
  const __th_284 = cons([sym("movz"), 7n, 2n, 0n], __th_283);
  const __th_285 = cons([sym("b"), ".Lr5a_vf_fin"], __th_284);
  const __th_286 = cons([sym("lbl"), ".Lr5a_vf_ok"], __th_285);
  const __th_287 = cons([sym("movz"), 7n, 1n, 0n], __th_286);
  const __th_288 = cons([sym("lbl"), ".Lr5a_vf_fin"], __th_287);
  const __th_289 = cons([sym("movn"), 1n, 6n, 0n], __th_288);
  const __th_290 = cons([sym("cmp-r"), 26n, 1n], __th_289);
  const __th_291 = cons([sym("bcond"), "ge", ".Lr5a_vf_sho"], __th_290);
  const __th_292 = cons([sym("movz"), 24n, 0n, 0n], __th_291);
  const __th_293 = cons([sym("b"), ".Lr5a_vf_shod"], __th_292);
  const __th_294 = cons([sym("lbl"), ".Lr5a_vf_sho"], __th_293);
  const __th_295 = cons([sym("movz"), 1n, 56n, 0n], __th_294);
  const __th_296 = cons([sym("sub-r"), 1n, 1n, 26n], __th_295);
  const __th_297 = cons([sym("lsrv"), 24n, 24n, 1n], __th_296);
  const __th_298 = cons([sym("lbl"), ".Lr5a_vf_shod"], __th_297);
  const __th_299 = cons([sym("movz"), 6n, 0n, 0n], __th_298);
  const __th_300 = cons([sym("movz"), 1n, 0n, 0n], __th_299);
  const __th_301 = cons([sym("add-i"), 8n, 31n, 232n], __th_300);
  const __th_302 = cons([sym("lbl"), ".Lr5a_vf_pkl"], __th_301);
  const __th_303 = cons([sym("ldr-rb"), 9n, 8n, 1n, 0n], __th_302);
  const __th_304 = cons([sym("cbz"), 9n, ".Lr5a_vf_pkl0"], __th_303);
  const __th_305 = cons([sym("movz"), 10n, 1n, 0n], __th_304);
  const __th_306 = cons([sym("lslv"), 10n, 10n, 1n], __th_305);
  const __th_307 = cons([sym("orr-r"), 6n, 6n, 10n], __th_306);
  const __th_308 = cons([sym("lbl"), ".Lr5a_vf_pkl0"], __th_307);
  const __th_309 = cons([sym("add-i"), 1n, 1n, 1n], __th_308);
  const __th_310 = cons([sym("cmp-i"), 1n, 9n], __th_309);
  const __th_311 = cons([sym("bcond"), "lo", ".Lr5a_vf_pkl"], __th_310);
  const __th_312 = cons([sym("ldr-x"), 11n, 31n, 16n], __th_311);
  const __th_313 = cons([sym("ldr-x"), 2n, 31n, 0n], __th_312);
  const __th_314 = cons([sym("sub-r"), 23n, 23n, 2n], __th_313);
  const __th_315 = cons([sym("add-i"), 25n, 25n, 1n], __th_314);
  const __th_316 = cons([sym("str-x"), 23n, 11n, 0n], __th_315);
  const __th_317 = cons([sym("str-x"), 24n, 11n, 8n], __th_316);
  const __th_318 = cons([sym("str-x"), 25n, 11n, 16n], __th_317);
  const __th_319 = cons([sym("str-x"), 26n, 11n, 24n], __th_318);
  const __th_320 = cons([sym("ldr-x"), 0n, 31n, 56n], __th_319);
  const __th_321 = cons([sym("str-x"), 0n, 11n, 40n], __th_320);
  const __th_322 = cons([sym("str-x"), 6n, 11n, 48n], __th_321);
  const __th_323 = cons([sym("str-x"), 7n, 11n, 56n], __th_322);
  const __th_324 = cons([sym("ldr-x"), 19n, 31n, 1136n], __th_323);
  const __th_325 = cons([sym("ldr-x"), 20n, 31n, 1144n], __th_324);
  const __th_326 = cons([sym("ldr-x"), 21n, 31n, 1152n], __th_325);
  const __th_327 = cons([sym("ldr-x"), 22n, 31n, 1160n], __th_326);
  const __th_328 = cons([sym("ldr-x"), 23n, 31n, 1168n], __th_327);
  const __th_329 = cons([sym("ldr-x"), 24n, 31n, 1176n], __th_328);
  const __th_330 = cons([sym("ldr-x"), 25n, 31n, 1184n], __th_329);
  const __th_331 = cons([sym("ldr-x"), 26n, 31n, 1192n], __th_330);
  const __th_332 = cons([sym("ldr-x"), 27n, 31n, 1200n], __th_331);
  const __th_333 = cons([sym("ldr-x"), 30n, 31n, 1208n], __th_332);
  const __th_334 = cons([sym("add-i"), 31n, 31n, 1216n], __th_333);
  const __th_335 = cons([sym("movz"), 0n, 1n, 0n], __th_334);
  const __th_336 = cons([sym("b"), ".Lr5l_exit"], __th_335);
  const __th_337 = xaR5aVp8DecBlk(__th_336);
  const __th_338 = xaR5aVp8Recon(__th_337);
  const __th_339 = xaR5aVp8IdctOne(__th_338);
  const __th_340 = xaR5aVp8PredSq(__th_339);
  const __th_341 = xaR5aVp8Pred4x4A(__th_340);
  return xaR5aVp8Pred4x4B(__th_341);
}

