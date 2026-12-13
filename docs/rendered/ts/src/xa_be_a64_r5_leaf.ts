// [Alien pure view (ts) | 105 fns, 0 structs | 0 effectful]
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
function xaR5aR3(base: unknown, rd: unknown, rn: unknown, rm: unknown): unknown {
  return [sym("raw-u32"), (base | (al_wrap((rm << 16n)) | (al_wrap((rn << 5n)) | rd)))];
}

/** Encode a 2-register ARMv8 instruction word `(base | rn<<5 | rd)` as `(raw-u32 w)`. */
// local
function xaR5aR2(base: unknown, rd: unknown, rn: unknown): unknown {
  return [sym("raw-u32"), (base | (al_wrap((rn << 5n)) | rd))];
}

/** Emit exact 2-byte (bpp==2), 3-byte (bpp==3), or 4-byte (bpp==4) store of w12 to [x1], advance by x5 (bpp). */
// local
function xaR5aPngStPx(l23: unknown, lnext: unknown, lloop: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("cmp-i"), 5n, 4n], __th_1);
  const __th_3 = cons([sym("bcond"), "ne", l23], __th_2);
  const __th_4 = cons([sym("str-w"), 12n, 1n, 0n], __th_3);
  const __th_5 = cons([sym("b"), lnext], __th_4);
  const __th_6 = cons([sym("lbl"), l23], __th_5);
  const __th_7 = cons([sym("str-h"), 12n, 1n, 0n], __th_6);
  const __th_8 = cons([sym("cmp-i"), 5n, 2n], __th_7);
  const __th_9 = cons([sym("bcond"), "eq", lnext], __th_8);
  const __th_10 = cons([sym("ubfm"), 13n, 12n, 16n, 23n], __th_9);
  const __th_11 = cons([sym("str-b"), 13n, 1n, 2n], __th_10);
  const __th_12 = cons([sym("lbl"), lnext], __th_11);
  const __th_13 = cons([sym("add-r"), 1n, 1n, 5n], __th_12);
  const __th_14 = cons([sym("add-r"), 2n, 2n, 5n], __th_13);
  const __th_15 = cons([sym("add-r"), 3n, 3n, 5n], __th_14);
  const __th_16 = cons([sym("add-r"), 6n, 6n, 5n], __th_15);
  const __th_17 = cons([sym("add-i"), 7n, 6n, 4n], __th_16);
  const __th_18 = cons([sym("cmp-r"), 7n, 4n], __th_17);
  return cons([sym("bcond"), "ls", lloop], __th_18);
}

/** Emit PNG bpp=1 tight register loops for Sub/FirstPaeth (1/6), Avg (3), FirstRowAvg (5, never loads pp), Paeth (4). */
// local
function xaR5aPngBpp1Onto(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5p_b1"], __th_1);
  const __th_3 = cons([sym("cbz"), 4n, ".Lr5p_zero"], __th_2);
  const __th_4 = cons([sym("cmp-i"), 0n, 1n], __th_3);
  const __th_5 = cons([sym("bcond"), "eq", ".Lr5p_b1sub"], __th_4);
  const __th_6 = cons([sym("cmp-i"), 0n, 6n], __th_5);
  const __th_7 = cons([sym("bcond"), "eq", ".Lr5p_b1sub"], __th_6);
  const __th_8 = cons([sym("cmp-i"), 0n, 3n], __th_7);
  const __th_9 = cons([sym("bcond"), "eq", ".Lr5p_b1avg"], __th_8);
  const __th_10 = cons([sym("cmp-i"), 0n, 5n], __th_9);
  const __th_11 = cons([sym("bcond"), "eq", ".Lr5p_b1favg"], __th_10);
  const __th_12 = cons([sym("cmp-i"), 0n, 4n], __th_11);
  const __th_13 = cons([sym("bcond"), "ne", ".Lr5p_zero"], __th_12);
  const __th_14 = cons([sym("movz"), 6n, 0n, 0n], __th_13);
  const __th_15 = cons([sym("movz"), 7n, 0n, 0n], __th_14);
  const __th_16 = cons([sym("mov-rr"), 8n, 4n], __th_15);
  const __th_17 = cons([sym("lbl"), ".Lr5p_b1plp"], __th_16);
  const __th_18 = cons([sym("ldr-b"), 9n, 3n, 0n], __th_17);
  const __th_19 = cons([sym("sub-r"), 10n, 9n, 7n], __th_18);
  const __th_20 = cons([sym("sub-r"), 11n, 6n, 7n], __th_19);
  const __th_21 = cons([sym("add-r"), 12n, 10n, 11n], __th_20);
  const __th_22 = cons([sym("cmp-i"), 10n, 0n], __th_21);
  const __th_23 = cons([sym("bcond"), "ge", ".Lr5p_b1pa"], __th_22);
  const __th_24 = cons([sym("sub-r"), 10n, 31n, 10n], __th_23);
  const __th_25 = cons([sym("lbl"), ".Lr5p_b1pa"], __th_24);
  const __th_26 = cons([sym("cmp-i"), 11n, 0n], __th_25);
  const __th_27 = cons([sym("bcond"), "ge", ".Lr5p_b1pb"], __th_26);
  const __th_28 = cons([sym("sub-r"), 11n, 31n, 11n], __th_27);
  const __th_29 = cons([sym("lbl"), ".Lr5p_b1pb"], __th_28);
  const __th_30 = cons([sym("cmp-i"), 12n, 0n], __th_29);
  const __th_31 = cons([sym("bcond"), "ge", ".Lr5p_b1pc"], __th_30);
  const __th_32 = cons([sym("sub-r"), 12n, 31n, 12n], __th_31);
  const __th_33 = cons([sym("lbl"), ".Lr5p_b1pc"], __th_32);
  const __th_34 = cons([sym("mov-rr"), 13n, 6n], __th_33);
  const __th_35 = cons([sym("cmp-r"), 11n, 10n], __th_34);
  const __th_36 = cons([sym("bcond"), "ge", ".Lr5p_b1nb"], __th_35);
  const __th_37 = cons([sym("mov-rr"), 10n, 11n], __th_36);
  const __th_38 = cons([sym("mov-rr"), 13n, 9n], __th_37);
  const __th_39 = cons([sym("lbl"), ".Lr5p_b1nb"], __th_38);
  const __th_40 = cons([sym("cmp-r"), 12n, 10n], __th_39);
  const __th_41 = cons([sym("bcond"), "ge", ".Lr5p_b1nc"], __th_40);
  const __th_42 = cons([sym("mov-rr"), 13n, 7n], __th_41);
  const __th_43 = cons([sym("lbl"), ".Lr5p_b1nc"], __th_42);
  const __th_44 = cons([sym("ldr-b"), 14n, 2n, 0n], __th_43);
  const __th_45 = cons([sym("add-r"), 13n, 13n, 14n], __th_44);
  const __th_46 = cons([sym("ubfm"), 6n, 13n, 0n, 7n], __th_45);
  const __th_47 = cons([sym("str-b"), 6n, 1n, 0n], __th_46);
  const __th_48 = cons([sym("mov-rr"), 7n, 9n], __th_47);
  const __th_49 = cons([sym("add-i"), 1n, 1n, 1n], __th_48);
  const __th_50 = cons([sym("add-i"), 2n, 2n, 1n], __th_49);
  const __th_51 = cons([sym("add-i"), 3n, 3n, 1n], __th_50);
  const __th_52 = cons([sym("sub-i"), 8n, 8n, 1n], __th_51);
  const __th_53 = cons([sym("cbnz"), 8n, ".Lr5p_b1plp"], __th_52);
  const __th_54 = cons([sym("mov-rr"), 0n, 4n], __th_53);
  const __th_55 = cons([sym("b"), ".Lr5p_ret"], __th_54);
  const __th_56 = cons([sym("lbl"), ".Lr5p_b1sub"], __th_55);
  const __th_57 = cons([sym("movz"), 6n, 0n, 0n], __th_56);
  const __th_58 = cons([sym("mov-rr"), 7n, 4n], __th_57);
  const __th_59 = cons([sym("lbl"), ".Lr5p_b1slp"], __th_58);
  const __th_60 = cons([sym("ldr-b"), 8n, 2n, 0n], __th_59);
  const __th_61 = cons([sym("add-r"), 6n, 6n, 8n], __th_60);
  const __th_62 = cons([sym("ubfm"), 6n, 6n, 0n, 7n], __th_61);
  const __th_63 = cons([sym("str-b"), 6n, 1n, 0n], __th_62);
  const __th_64 = cons([sym("add-i"), 1n, 1n, 1n], __th_63);
  const __th_65 = cons([sym("add-i"), 2n, 2n, 1n], __th_64);
  const __th_66 = cons([sym("sub-i"), 7n, 7n, 1n], __th_65);
  const __th_67 = cons([sym("cbnz"), 7n, ".Lr5p_b1slp"], __th_66);
  const __th_68 = cons([sym("mov-rr"), 0n, 4n], __th_67);
  const __th_69 = cons([sym("b"), ".Lr5p_ret"], __th_68);
  const __th_70 = cons([sym("lbl"), ".Lr5p_b1avg"], __th_69);
  const __th_71 = cons([sym("movz"), 6n, 0n, 0n], __th_70);
  const __th_72 = cons([sym("mov-rr"), 7n, 4n], __th_71);
  const __th_73 = cons([sym("lbl"), ".Lr5p_b1alp"], __th_72);
  const __th_74 = cons([sym("ldr-b"), 8n, 2n, 0n], __th_73);
  const __th_75 = cons([sym("ldr-b"), 9n, 3n, 0n], __th_74);
  const __th_76 = cons([sym("add-r"), 6n, 6n, 9n], __th_75);
  const __th_77 = cons([sym("ubfm"), 6n, 6n, 1n, 63n], __th_76);
  const __th_78 = cons([sym("add-r"), 6n, 6n, 8n], __th_77);
  const __th_79 = cons([sym("ubfm"), 6n, 6n, 0n, 7n], __th_78);
  const __th_80 = cons([sym("str-b"), 6n, 1n, 0n], __th_79);
  const __th_81 = cons([sym("add-i"), 1n, 1n, 1n], __th_80);
  const __th_82 = cons([sym("add-i"), 2n, 2n, 1n], __th_81);
  const __th_83 = cons([sym("add-i"), 3n, 3n, 1n], __th_82);
  const __th_84 = cons([sym("sub-i"), 7n, 7n, 1n], __th_83);
  const __th_85 = cons([sym("cbnz"), 7n, ".Lr5p_b1alp"], __th_84);
  const __th_86 = cons([sym("mov-rr"), 0n, 4n], __th_85);
  const __th_87 = cons([sym("b"), ".Lr5p_ret"], __th_86);
  const __th_88 = cons([sym("lbl"), ".Lr5p_b1favg"], __th_87);
  const __th_89 = cons([sym("movz"), 6n, 0n, 0n], __th_88);
  const __th_90 = cons([sym("mov-rr"), 7n, 4n], __th_89);
  const __th_91 = cons([sym("lbl"), ".Lr5p_b1flp"], __th_90);
  const __th_92 = cons([sym("ldr-b"), 8n, 2n, 0n], __th_91);
  const __th_93 = cons([sym("ubfm"), 6n, 6n, 1n, 63n], __th_92);
  const __th_94 = cons([sym("add-r"), 6n, 6n, 8n], __th_93);
  const __th_95 = cons([sym("ubfm"), 6n, 6n, 0n, 7n], __th_94);
  const __th_96 = cons([sym("str-b"), 6n, 1n, 0n], __th_95);
  const __th_97 = cons([sym("add-i"), 1n, 1n, 1n], __th_96);
  const __th_98 = cons([sym("add-i"), 2n, 2n, 1n], __th_97);
  const __th_99 = cons([sym("sub-i"), 7n, 7n, 1n], __th_98);
  const __th_100 = cons([sym("cbnz"), 7n, ".Lr5p_b1flp"], __th_99);
  const __th_101 = cons([sym("mov-rr"), 0n, 4n], __th_100);
  return cons([sym("b"), ".Lr5p_ret"], __th_101);
}

/**
 * Emit AArch64 `flt 7` (pal8 RGB24 single/multi-row, nrows=x15), `flt 8` (pal8 RGBA32), `flt 12` (i32->u8 + bpp=3 2-lit pack).
 * Entry: x1=dp, x2=rp, x3=pp, x4=rb, x5=bpp, x15=nrows (for flt 7). Uses only caller-saved x0..x17 + v0..v1!
 */
// local
function xaR5aPngExtOnto(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_pal8_rgb"], __th_1);
  const __th_3 = cons([sym("movz"), 10n, 0n, 0n], __th_2);
  const __th_4 = cons([sym("lbl"), ".Lr5a_p8_row"], __th_3);
  const __th_5 = cons([sym("cbz"), 15n, ".Lr5a_p8_go"], __th_4);
  const __th_6 = cons([sym("ldr-b"), 6n, 2n, 0n], __th_5);
  const __th_7 = cons([sym("cbnz"), 6n, ".Lr5a_p8_oob"], __th_6);
  const __th_8 = cons([sym("add-i"), 2n, 2n, 1n], __th_7);
  const __th_9 = cons([sym("lbl"), ".Lr5a_p8_go"], __th_8);
  const __th_10 = cons([sym("mov-rr"), 9n, 4n], __th_9);
  const __th_11 = cons([sym("lbl"), ".Lr5a_p8_q"], __th_10);
  const __th_12 = cons([sym("cmp-i"), 9n, 5n], __th_11);
  const __th_13 = cons([sym("bcond"), "lo", ".Lr5a_p8_t"], __th_12);
  const __th_14 = cons([sym("ldr-b"), 11n, 2n, 0n], __th_13);
  const __th_15 = cons([sym("ldr-rw"), 12n, 3n, 11n, 1n], __th_14);
  const __th_16 = cons([sym("orr-r"), 10n, 10n, 12n], __th_15);
  const __th_17 = cons([sym("str-w"), 12n, 1n, 0n], __th_16);
  const __th_18 = cons([sym("ldr-b"), 11n, 2n, 1n], __th_17);
  const __th_19 = cons([sym("ldr-rw"), 12n, 3n, 11n, 1n], __th_18);
  const __th_20 = cons([sym("orr-r"), 10n, 10n, 12n], __th_19);
  const __th_21 = cons([sym("add-i"), 6n, 1n, 3n], __th_20);
  const __th_22 = cons([sym("str-w"), 12n, 6n, 0n], __th_21);
  const __th_23 = cons([sym("ldr-b"), 11n, 2n, 2n], __th_22);
  const __th_24 = cons([sym("ldr-rw"), 12n, 3n, 11n, 1n], __th_23);
  const __th_25 = cons([sym("orr-r"), 10n, 10n, 12n], __th_24);
  const __th_26 = cons([sym("add-i"), 6n, 1n, 6n], __th_25);
  const __th_27 = cons([sym("str-w"), 12n, 6n, 0n], __th_26);
  const __th_28 = cons([sym("ldr-b"), 11n, 2n, 3n], __th_27);
  const __th_29 = cons([sym("ldr-rw"), 12n, 3n, 11n, 1n], __th_28);
  const __th_30 = cons([sym("orr-r"), 10n, 10n, 12n], __th_29);
  const __th_31 = cons([sym("add-i"), 6n, 1n, 9n], __th_30);
  const __th_32 = cons([sym("str-w"), 12n, 6n, 0n], __th_31);
  const __th_33 = cons([sym("add-i"), 2n, 2n, 4n], __th_32);
  const __th_34 = cons([sym("add-i"), 1n, 1n, 12n], __th_33);
  const __th_35 = cons([sym("sub-i"), 9n, 9n, 4n], __th_34);
  const __th_36 = cons([sym("b"), ".Lr5a_p8_q"], __th_35);
  const __th_37 = cons([sym("lbl"), ".Lr5a_p8_t"], __th_36);
  const __th_38 = cons([sym("cbz"), 9n, ".Lr5a_p8_rdn"], __th_37);
  const __th_39 = cons([sym("ldr-b"), 11n, 2n, 0n], __th_38);
  const __th_40 = cons([sym("ldr-rw"), 12n, 3n, 11n, 1n], __th_39);
  const __th_41 = cons([sym("orr-r"), 10n, 10n, 12n], __th_40);
  const __th_42 = cons([sym("str-h"), 12n, 1n, 0n], __th_41);
  const __th_43 = cons([sym("ubfm"), 13n, 12n, 16n, 23n], __th_42);
  const __th_44 = cons([sym("str-b"), 13n, 1n, 2n], __th_43);
  const __th_45 = cons([sym("add-i"), 2n, 2n, 1n], __th_44);
  const __th_46 = cons([sym("add-i"), 1n, 1n, 3n], __th_45);
  const __th_47 = cons([sym("sub-i"), 9n, 9n, 1n], __th_46);
  const __th_48 = cons([sym("b"), ".Lr5a_p8_t"], __th_47);
  const __th_49 = cons([sym("lbl"), ".Lr5a_p8_rdn"], __th_48);
  const __th_50 = cons([sym("cmp-i"), 15n, 1n], __th_49);
  const __th_51 = cons([sym("bcond"), "le", ".Lr5a_p8_end"], __th_50);
  const __th_52 = cons([sym("sub-i"), 15n, 15n, 1n], __th_51);
  const __th_53 = cons([sym("b"), ".Lr5a_p8_row"], __th_52);
  const __th_54 = cons([sym("lbl"), ".Lr5a_p8_end"], __th_53);
  const __th_55 = cons([sym("sbfm"), 10n, 10n, 0n, 31n], __th_54);
  const __th_56 = cons([sym("cmp-i"), 10n, 0n], __th_55);
  const __th_57 = cons([sym("bcond"), "lt", ".Lr5a_p8_oob"], __th_56);
  const __th_58 = cons([sym("mov-rr"), 0n, 4n], __th_57);
  const __th_59 = cons([sym("b"), ".Lr5a_ext_r"], __th_58);
  const __th_60 = cons([sym("lbl"), ".Lr5a_p8_oob"], __th_59);
  const __th_61 = cons([sym("movz"), 0n, 1n, 0n], __th_60);
  const __th_62 = cons([sym("sub-r"), 0n, 31n, 0n], __th_61);
  const __th_63 = cons([sym("b"), ".Lr5a_ext_r"], __th_62);
  const __th_64 = cons([sym("lbl"), ".Lr5a_pal8_rgba"], __th_63);
  const __th_65 = cons([sym("mov-rr"), 9n, 4n], __th_64);
  const __th_66 = cons([sym("lbl"), ".Lr5a_p8a_q"], __th_65);
  const __th_67 = cons([sym("cmp-i"), 9n, 4n], __th_66);
  const __th_68 = cons([sym("bcond"), "lo", ".Lr5a_p8a_t"], __th_67);
  const __th_69 = cons([sym("ldr-b"), 11n, 2n, 0n], __th_68);
  const __th_70 = cons([sym("ldr-rw"), 12n, 3n, 11n, 1n], __th_69);
  const __th_71 = cons([sym("str-w"), 12n, 1n, 0n], __th_70);
  const __th_72 = cons([sym("ldr-b"), 11n, 2n, 1n], __th_71);
  const __th_73 = cons([sym("ldr-rw"), 12n, 3n, 11n, 1n], __th_72);
  const __th_74 = cons([sym("str-w"), 12n, 1n, 4n], __th_73);
  const __th_75 = cons([sym("ldr-b"), 11n, 2n, 2n], __th_74);
  const __th_76 = cons([sym("ldr-rw"), 12n, 3n, 11n, 1n], __th_75);
  const __th_77 = cons([sym("str-w"), 12n, 1n, 8n], __th_76);
  const __th_78 = cons([sym("ldr-b"), 11n, 2n, 3n], __th_77);
  const __th_79 = cons([sym("ldr-rw"), 12n, 3n, 11n, 1n], __th_78);
  const __th_80 = cons([sym("str-w"), 12n, 1n, 12n], __th_79);
  const __th_81 = cons([sym("add-i"), 2n, 2n, 4n], __th_80);
  const __th_82 = cons([sym("add-i"), 1n, 1n, 16n], __th_81);
  const __th_83 = cons([sym("sub-i"), 9n, 9n, 4n], __th_82);
  const __th_84 = cons([sym("b"), ".Lr5a_p8a_q"], __th_83);
  const __th_85 = cons([sym("lbl"), ".Lr5a_p8a_t"], __th_84);
  const __th_86 = cons([sym("cbz"), 9n, ".Lr5a_p8a_end"], __th_85);
  const __th_87 = cons([sym("ldr-b"), 11n, 2n, 0n], __th_86);
  const __th_88 = cons([sym("ldr-rw"), 12n, 3n, 11n, 1n], __th_87);
  const __th_89 = cons([sym("str-w"), 12n, 1n, 0n], __th_88);
  const __th_90 = cons([sym("add-i"), 2n, 2n, 1n], __th_89);
  const __th_91 = cons([sym("add-i"), 1n, 1n, 4n], __th_90);
  const __th_92 = cons([sym("sub-i"), 9n, 9n, 1n], __th_91);
  const __th_93 = cons([sym("b"), ".Lr5a_p8a_t"], __th_92);
  const __th_94 = cons([sym("lbl"), ".Lr5a_p8a_end"], __th_93);
  const __th_95 = cons([sym("mov-rr"), 0n, 4n], __th_94);
  const __th_96 = cons([sym("b"), ".Lr5a_ext_r"], __th_95);
  const __th_97 = cons([sym("lbl"), ".Lr5a_i32u8"], __th_96);
  const __th_98 = cons([sym("cmp-i"), 5n, 0n], __th_97);
  const __th_99 = cons([sym("bcond"), "eq", ".Lr5a_i32c"], __th_98);
  const __th_100 = cons([sym("cmp-i"), 5n, 3n], __th_99);
  const __th_101 = cons([sym("bcond"), "ne", ".Lr5a_i32sw"], __th_100);
  const __th_102 = cons([sym("lbl"), ".Lr5a_i32c"], __th_101);
  const __th_103 = cons([sym("mov-rr"), 7n, 1n], __th_102);
  const __th_104 = cons([sym("mov-rr"), 9n, 4n], __th_103);
  const __th_105 = cons([sym("lbl"), ".Lr5a_i32q"], __th_104);
  const __th_106 = cons([sym("cmp-i"), 9n, 4n], __th_105);
  const __th_107 = cons([sym("bcond"), "lo", ".Lr5a_i32s"], __th_106);
  const __th_108 = cons(xaR5aR2(1019282432n, 0n, 2n), __th_107);
  const __th_109 = cons(xaR5aR2(1015088128n, 0n, 1n), __th_108);
  const __th_110 = cons([sym("sub-i"), 9n, 9n, 4n], __th_109);
  const __th_111 = cons([sym("b"), ".Lr5a_i32q"], __th_110);
  const __th_112 = cons([sym("lbl"), ".Lr5a_i32s"], __th_111);
  const __th_113 = cons([sym("cbz"), 9n, ".Lr5a_i32p2"], __th_112);
  const __th_114 = cons([sym("ldr-w"), 11n, 2n, 0n], __th_113);
  const __th_115 = cons([sym("str-w"), 11n, 1n, 0n], __th_114);
  const __th_116 = cons([sym("add-i"), 2n, 2n, 4n], __th_115);
  const __th_117 = cons([sym("add-i"), 1n, 1n, 4n], __th_116);
  const __th_118 = cons([sym("sub-i"), 9n, 9n, 1n], __th_117);
  const __th_119 = cons([sym("b"), ".Lr5a_i32s"], __th_118);
  const __th_120 = cons([sym("lbl"), ".Lr5a_i32p2"], __th_119);
  const __th_121 = cons([sym("cmp-i"), 5n, 3n], __th_120);
  const __th_122 = cons([sym("bcond"), "ne", ".Lr5a_i32dn"], __th_121);
  const __th_123 = cons([sym("movz"), 9n, 2047n, 0n], __th_122);
  const __th_124 = cons([sym("movz"), 14n, 256n, 1n], __th_123);
  const __th_125 = cons([sym("movz"), 15n, 512n, 1n], __th_124);
  const __th_126 = cons([sym("lbl"), ".Lr5a_p2lp"], __th_125);
  const __th_127 = cons([sym("ldr-rw"), 11n, 7n, 9n, 1n], __th_126);
  const __th_128 = cons([sym("sub-r"), 12n, 11n, 14n], __th_127);
  const __th_129 = cons([sym("cmp-r"), 12n, 14n], __th_128);
  const __th_130 = cons([sym("bcond"), "hs", ".Lr5a_p2nx"], __th_129);
  const __th_131 = cons([sym("ubfm"), 12n, 11n, 0n, 3n], __th_130);
  const __th_132 = cons([sym("cmp-i"), 12n, 10n], __th_131);
  const __th_133 = cons([sym("bcond"), "hi", ".Lr5a_p2nx"], __th_132);
  const __th_134 = cons([sym("lsrv"), 13n, 9n, 12n], __th_133);
  const __th_135 = cons([sym("ldr-rw"), 13n, 7n, 13n, 1n], __th_134);
  const __th_136 = cons([sym("sub-r"), 16n, 13n, 14n], __th_135);
  const __th_137 = cons([sym("cmp-r"), 16n, 14n], __th_136);
  const __th_138 = cons([sym("bcond"), "hs", ".Lr5a_p2nx"], __th_137);
  const __th_139 = cons([sym("ubfm"), 16n, 13n, 0n, 3n], __th_138);
  const __th_140 = cons([sym("add-r"), 12n, 12n, 16n], __th_139);
  const __th_141 = cons([sym("cmp-i"), 12n, 11n], __th_140);
  const __th_142 = cons([sym("bcond"), "hi", ".Lr5a_p2nx"], __th_141);
  const __th_143 = cons([sym("ubfm"), 11n, 11n, 8n, 15n], __th_142);
  const __th_144 = cons([sym("orr-r-lsl"), 12n, 12n, 11n, 8n], __th_143);
  const __th_145 = cons([sym("ubfm"), 13n, 13n, 8n, 15n], __th_144);
  const __th_146 = cons([sym("orr-r-lsl"), 12n, 12n, 13n, 16n], __th_145);
  const __th_147 = cons([sym("orr-r"), 12n, 12n, 15n], __th_146);
  const __th_148 = cons([sym("str-rw"), 12n, 7n, 9n, 1n], __th_147);
  const __th_149 = cons([sym("lbl"), ".Lr5a_p2nx"], __th_148);
  const __th_150 = cons([sym("sub-i"), 9n, 9n, 1n], __th_149);
  const __th_151 = cons([sym("cmp-i"), 9n, 0n], __th_150);
  const __th_152 = cons([sym("bcond"), "ge", ".Lr5a_p2lp"], __th_151);
  const __th_153 = cons([sym("lbl"), ".Lr5a_i32dn"], __th_152);
  const __th_154 = cons([sym("mov-rr"), 0n, 4n], __th_153);
  const __th_155 = cons([sym("b"), ".Lr5a_ext_r"], __th_154);
  const __th_156 = cons([sym("lbl"), ".Lr5a_i32sw"], __th_155);
  const __th_157 = cons([sym("mov-rr"), 9n, 4n], __th_156);
  const __th_158 = cons([sym("lbl"), ".Lr5a_swlp"], __th_157);
  const __th_159 = cons([sym("cbz"), 9n, ".Lr5a_i32dn"], __th_158);
  const __th_160 = cons([sym("ldr-w"), 11n, 2n, 0n], __th_159);
  const __th_161 = cons([sym("ubfm"), 12n, 11n, 0n, 7n], __th_160);
  const __th_162 = cons([sym("ubfm"), 13n, 11n, 8n, 15n], __th_161);
  const __th_163 = cons([sym("ubfm"), 14n, 11n, 16n, 23n], __th_162);
  const __th_164 = cons([sym("ubfm"), 15n, 11n, 24n, 31n], __th_163);
  const __th_165 = cons([sym("cmp-i"), 5n, 2n], __th_164);
  const __th_166 = cons([sym("bcond"), "ne", ".Lr5a_swnog"], __th_165);
  const __th_167 = cons([sym("add-r"), 12n, 12n, 13n], __th_166);
  const __th_168 = cons([sym("ubfm"), 12n, 12n, 0n, 7n], __th_167);
  const __th_169 = cons([sym("add-r"), 14n, 14n, 13n], __th_168);
  const __th_170 = cons([sym("ubfm"), 14n, 14n, 0n, 7n], __th_169);
  const __th_171 = cons([sym("lbl"), ".Lr5a_swnog"], __th_170);
  const __th_172 = cons([sym("orr-r-lsl"), 14n, 14n, 13n, 8n], __th_171);
  const __th_173 = cons([sym("orr-r-lsl"), 14n, 14n, 12n, 16n], __th_172);
  const __th_174 = cons([sym("orr-r-lsl"), 14n, 14n, 15n, 24n], __th_173);
  const __th_175 = cons([sym("str-w"), 14n, 1n, 0n], __th_174);
  const __th_176 = cons([sym("add-i"), 2n, 2n, 4n], __th_175);
  const __th_177 = cons([sym("add-i"), 1n, 1n, 4n], __th_176);
  const __th_178 = cons([sym("sub-i"), 9n, 9n, 1n], __th_177);
  return cons([sym("b"), ".Lr5a_swlp"], __th_178);
}

/**
 * Emit one unrolled branchless 1-lit/2-lit 11-bit lookup step for AArch64 flt 13 (x9=bb, x10=bc, x3=lt, x7=out).
 * Uses x11=entry, x12/x13 scratch, x17=0x01000000, x16=0x02000000 (hoisted once per call!).
 */
// local
function xaR5aInfLitStep(mlbl: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("ubfm"), 11n, 9n, 0n, 10n], __th_1);
  const __th_3 = cons([sym("ldr-rw"), 11n, 3n, 11n, 1n], __th_2);
  const __th_4 = cons([sym("sub-r"), 12n, 11n, 17n], __th_3);
  const __th_5 = cons([sym("cmp-r"), 12n, 16n], __th_4);
  const __th_6 = cons([sym("bcond"), "hs", mlbl], __th_5);
  const __th_7 = cons([sym("ubfm"), 12n, 11n, 0n, 3n], __th_6);
  const __th_8 = cons([sym("lsrv"), 9n, 9n, 12n], __th_7);
  const __th_9 = cons([sym("sub-r"), 10n, 10n, 12n], __th_8);
  const __th_10 = cons([sym("ubfm"), 12n, 11n, 8n, 23n], __th_9);
  const __th_11 = cons([sym("str-h"), 12n, 7n, 0n], __th_10);
  const __th_12 = cons([sym("ubfm"), 12n, 11n, 24n, 31n], __th_11);
  return cons([sym("add-r"), 7n, 7n, 12n], __th_12);
}

/**
 * Emit AArch64 `flt 13` (R5 DEFLATE fast inflate): zero stack frame (uses x0..x17 + v0), branchless 64b refill,
 * 3x unrolled 1/2-lit 11-bit lt, 2-level sec, 10-bit dt, 16B NEON match copy + dup.16b/8h/4s dist=1/2/3/4 RLE!
 * Entry: x1=dp, x2=rp(s_base), x3=pp(lt 16384B), x4=ocap. State at [x1+x4]: bp, olen, lb, ol.
 */
// local
function xaR5aInflateOnto(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_inf"], __th_1);
  const __th_3 = cons([sym("add-r"), 4n, 1n, 4n], __th_2);
  const __th_4 = cons([sym("ldr-x"), 11n, 4n, 0n], __th_3);
  const __th_5 = cons([sym("ldr-x"), 7n, 4n, 8n], __th_4);
  const __th_6 = cons([sym("ldr-x"), 6n, 4n, 16n], __th_5);
  const __th_7 = cons([sym("ldr-x"), 8n, 4n, 24n], __th_6);
  const __th_8 = cons([sym("add-r"), 7n, 1n, 7n], __th_7);
  const __th_9 = cons([sym("add-r"), 8n, 1n, 8n], __th_8);
  const __th_10 = cons([sym("ubfm"), 6n, 6n, 3n, 63n], __th_9);
  const __th_11 = cons([sym("add-r"), 6n, 2n, 6n], __th_10);
  const __th_12 = cons([sym("ubfm"), 5n, 11n, 3n, 63n], __th_11);
  const __th_13 = cons([sym("add-r"), 5n, 2n, 5n], __th_12);
  const __th_14 = cons([sym("movz"), 9n, 0n, 0n], __th_13);
  const __th_15 = cons([sym("movz"), 10n, 0n, 0n], __th_14);
  const __th_16 = cons([sym("ubfm"), 12n, 11n, 0n, 2n], __th_15);
  const __th_17 = cons([sym("cbz"), 12n, ".Lr5a_inf_go"], __th_16);
  const __th_18 = cons([sym("ldr-b"), 9n, 5n, 0n], __th_17);
  const __th_19 = cons([sym("lsrv"), 9n, 9n, 12n], __th_18);
  const __th_20 = cons([sym("movz"), 10n, 8n, 0n], __th_19);
  const __th_21 = cons([sym("sub-r"), 10n, 10n, 12n], __th_20);
  const __th_22 = cons([sym("add-i"), 5n, 5n, 1n], __th_21);
  const __th_23 = cons([sym("lbl"), ".Lr5a_inf_go"], __th_22);
  const __th_24 = cons([sym("movz"), 17n, 256n, 1n], __th_23);
  const __th_25 = cons([sym("movz"), 16n, 512n, 1n], __th_24);
  const __th_26 = cons([sym("lbl"), ".Lr5a_inf_lp"], __th_25);
  const __th_27 = cons([sym("cmp-r"), 5n, 6n], __th_26);
  const __th_28 = cons([sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_27);
  const __th_29 = cons([sym("cmp-r"), 7n, 8n], __th_28);
  const __th_30 = cons([sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_29);
  const __th_31 = cons([sym("ldr-x"), 12n, 5n, 0n], __th_30);
  const __th_32 = cons([sym("lslv"), 12n, 12n, 10n], __th_31);
  const __th_33 = cons([sym("orr-r"), 9n, 9n, 12n], __th_32);
  const __th_34 = cons([sym("movz"), 12n, 63n, 0n], __th_33);
  const __th_35 = cons([sym("sub-r"), 12n, 12n, 10n], __th_34);
  const __th_36 = cons([sym("ubfm"), 12n, 12n, 3n, 63n], __th_35);
  const __th_37 = cons([sym("add-r"), 5n, 5n, 12n], __th_36);
  const __th_38 = cons([sym("movz"), 12n, 56n, 0n], __th_37);
  const __th_39 = cons([sym("orr-r"), 10n, 10n, 12n], __th_38);
  const __th_40 = xaR5aInfLitStep(".Lr5a_inf_m0", __th_39);
  const __th_41 = xaR5aInfLitStep(".Lr5a_inf_m", __th_40);
  const __th_42 = xaR5aInfLitStep(".Lr5a_inf_m", __th_41);
  const __th_43 = cons([sym("b"), ".Lr5a_inf_lp"], __th_42);
  const __th_44 = cons([sym("lbl"), ".Lr5a_inf_m"], __th_43);
  const __th_45 = cons([sym("movz"), 12n, 2048n, 1n], __th_44);
  const __th_46 = cons([sym("cmp-r"), 11n, 12n], __th_45);
  const __th_47 = cons([sym("bcond"), "lo", ".Lr5a_inf_dn"], __th_46);
  const __th_48 = cons([sym("cmp-i"), 10n, 44n], __th_47);
  const __th_49 = cons([sym("bcond"), "hs", ".Lr5a_inf_mr"], __th_48);
  const __th_50 = cons([sym("cmp-r"), 5n, 6n], __th_49);
  const __th_51 = cons([sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_50);
  const __th_52 = cons([sym("ldr-x"), 12n, 5n, 0n], __th_51);
  const __th_53 = cons([sym("lslv"), 12n, 12n, 10n], __th_52);
  const __th_54 = cons([sym("orr-r"), 9n, 9n, 12n], __th_53);
  const __th_55 = cons([sym("movz"), 12n, 63n, 0n], __th_54);
  const __th_56 = cons([sym("sub-r"), 12n, 12n, 10n], __th_55);
  const __th_57 = cons([sym("ubfm"), 12n, 12n, 3n, 63n], __th_56);
  const __th_58 = cons([sym("add-r"), 5n, 5n, 12n], __th_57);
  const __th_59 = cons([sym("movz"), 12n, 56n, 0n], __th_58);
  const __th_60 = cons([sym("orr-r"), 10n, 10n, 12n], __th_59);
  const __th_61 = cons([sym("b"), ".Lr5a_inf_mr"], __th_60);
  const __th_62 = cons([sym("lbl"), ".Lr5a_inf_m0"], __th_61);
  const __th_63 = cons([sym("movz"), 12n, 2048n, 1n], __th_62);
  const __th_64 = cons([sym("cmp-r"), 11n, 12n], __th_63);
  const __th_65 = cons([sym("bcond"), "lo", ".Lr5a_inf_dn"], __th_64);
  const __th_66 = cons([sym("lbl"), ".Lr5a_inf_mr"], __th_65);
  const __th_67 = cons([sym("movz"), 12n, 8192n, 1n], __th_66);
  const __th_68 = cons([sym("cmp-r"), 11n, 12n], __th_67);
  const __th_69 = cons([sym("bcond"), "lo", ".Lr5a_inf_mgo"], __th_68);
  const __th_70 = cons([sym("ubfm"), 12n, 11n, 0n, 3n], __th_69);
  const __th_71 = cons([sym("cmp-i"), 12n, 1n], __th_70);
  const __th_72 = cons([sym("bcond"), "lo", ".Lr5a_inf_dn"], __th_71);
  const __th_73 = cons([sym("cmp-i"), 12n, 4n], __th_72);
  const __th_74 = cons([sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_73);
  const __th_75 = cons([sym("ubfm"), 13n, 11n, 4n, 15n], __th_74);
  const __th_76 = cons([sym("movz"), 14n, 1n, 0n], __th_75);
  const __th_77 = cons([sym("lslv"), 14n, 14n, 12n], __th_76);
  const __th_78 = cons([sym("sub-i"), 14n, 14n, 1n], __th_77);
  const __th_79 = cons([sym("ubfm"), 15n, 9n, 11n, 63n], __th_78);
  const __th_80 = cons([sym("and-r"), 15n, 15n, 14n], __th_79);
  const __th_81 = cons([sym("add-r"), 13n, 13n, 15n], __th_80);
  const __th_82 = cons([sym("cmp-i"), 13n, 3072n], __th_81);
  const __th_83 = cons([sym("bcond"), "hs", ".Lr5a_inf_dn"], __th_82);
  const __th_84 = cons([sym("ldr-rw"), 11n, 3n, 13n, 1n], __th_83);
  const __th_85 = cons([sym("movz"), 12n, 2048n, 1n], __th_84);
  const __th_86 = cons([sym("cmp-r"), 11n, 12n], __th_85);
  const __th_87 = cons([sym("bcond"), "hs", ".Lr5a_inf_mgo"], __th_86);
  const __th_88 = cons([sym("sub-r"), 12n, 11n, 17n], __th_87);
  const __th_89 = cons([sym("cmp-r"), 12n, 17n], __th_88);
  const __th_90 = cons([sym("bcond"), "hs", ".Lr5a_inf_dn"], __th_89);
  const __th_91 = cons([sym("ubfm"), 12n, 11n, 0n, 3n], __th_90);
  const __th_92 = cons([sym("cmp-i"), 12n, 12n], __th_91);
  const __th_93 = cons([sym("bcond"), "lo", ".Lr5a_inf_dn"], __th_92);
  const __th_94 = cons([sym("ubfm"), 13n, 11n, 8n, 15n], __th_93);
  const __th_95 = cons([sym("str-b"), 13n, 7n, 0n], __th_94);
  const __th_96 = cons([sym("add-i"), 7n, 7n, 1n], __th_95);
  const __th_97 = cons([sym("lsrv"), 9n, 9n, 12n], __th_96);
  const __th_98 = cons([sym("sub-r"), 10n, 10n, 12n], __th_97);
  const __th_99 = cons([sym("b"), ".Lr5a_inf_lp"], __th_98);
  const __th_100 = cons([sym("lbl"), ".Lr5a_inf_mgo"], __th_99);
  const __th_101 = cons([sym("movz"), 12n, 4096n, 1n], __th_100);
  const __th_102 = cons([sym("cmp-r"), 11n, 12n], __th_101);
  const __th_103 = cons([sym("bcond"), "hs", ".Lr5a_inf_dn"], __th_102);
  const __th_104 = cons([sym("ubfm"), 12n, 11n, 0n, 3n], __th_103);
  const __th_105 = cons([sym("cbz"), 12n, ".Lr5a_inf_dn"], __th_104);
  const __th_106 = cons([sym("ubfm"), 13n, 11n, 22n, 24n], __th_105);
  const __th_107 = cons([sym("lsrv"), 14n, 9n, 12n], __th_106);
  const __th_108 = cons([sym("add-r"), 15n, 12n, 13n], __th_107);
  const __th_109 = cons([sym("movz"), 0n, 1n, 0n], __th_108);
  const __th_110 = cons([sym("lslv"), 0n, 0n, 13n], __th_109);
  const __th_111 = cons([sym("sub-i"), 0n, 0n, 1n], __th_110);
  const __th_112 = cons([sym("and-r"), 14n, 14n, 0n], __th_111);
  const __th_113 = cons([sym("ubfm"), 11n, 11n, 13n, 21n], __th_112);
  const __th_114 = cons([sym("add-r"), 11n, 11n, 14n], __th_113);
  const __th_115 = cons([sym("sub-i"), 12n, 11n, 1n], __th_114);
  const __th_116 = cons([sym("cmp-i"), 12n, 257n], __th_115);
  const __th_117 = cons([sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_116);
  const __th_118 = cons([sym("lsrv"), 14n, 9n, 15n], __th_117);
  const __th_119 = cons([sym("ubfm"), 12n, 14n, 0n, 9n], __th_118);
  const __th_120 = cons([sym("add-i12"), 13n, 3n, 3n], __th_119);
  const __th_121 = cons([sym("ldr-rw"), 12n, 13n, 12n, 1n], __th_120);
  const __th_122 = cons([sym("sub-i"), 13n, 12n, 1n], __th_121);
  const __th_123 = cons([sym("movz"), 0n, 4096n, 1n], __th_122);
  const __th_124 = cons([sym("sub-i"), 0n, 0n, 1n], __th_123);
  const __th_125 = cons([sym("cmp-r"), 13n, 0n], __th_124);
  const __th_126 = cons([sym("bcond"), "hs", ".Lr5a_inf_dn"], __th_125);
  const __th_127 = cons([sym("ubfm"), 13n, 12n, 0n, 3n], __th_126);
  const __th_128 = cons([sym("cbz"), 13n, ".Lr5a_inf_dn"], __th_127);
  const __th_129 = cons([sym("lsrv"), 14n, 14n, 13n], __th_128);
  const __th_130 = cons([sym("ubfm"), 0n, 12n, 24n, 27n], __th_129);
  const __th_131 = cons([sym("add-r"), 15n, 15n, 13n], __th_130);
  const __th_132 = cons([sym("add-r"), 15n, 15n, 0n], __th_131);
  const __th_133 = cons([sym("cmp-r"), 15n, 10n], __th_132);
  const __th_134 = cons([sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_133);
  const __th_135 = cons([sym("movz"), 13n, 1n, 0n], __th_134);
  const __th_136 = cons([sym("lslv"), 13n, 13n, 0n], __th_135);
  const __th_137 = cons([sym("sub-i"), 13n, 13n, 1n], __th_136);
  const __th_138 = cons([sym("and-r"), 14n, 14n, 13n], __th_137);
  const __th_139 = cons([sym("ubfm"), 12n, 12n, 9n, 23n], __th_138);
  const __th_140 = cons([sym("add-r"), 12n, 12n, 14n], __th_139);
  const __th_141 = cons([sym("cbz"), 12n, ".Lr5a_inf_dn"], __th_140);
  const __th_142 = cons([sym("sub-r"), 13n, 7n, 1n], __th_141);
  const __th_143 = cons([sym("cmp-r"), 12n, 13n], __th_142);
  const __th_144 = cons([sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_143);
  const __th_145 = cons([sym("lsrv"), 9n, 9n, 15n], __th_144);
  const __th_146 = cons([sym("sub-r"), 10n, 10n, 15n], __th_145);
  const __th_147 = cons([sym("mov-rr"), 14n, 7n], __th_146);
  const __th_148 = cons([sym("add-r"), 7n, 7n, 11n], __th_147);
  const __th_149 = cons([sym("sub-r"), 13n, 14n, 12n], __th_148);
  const __th_150 = cons([sym("cmp-i"), 12n, 16n], __th_149);
  const __th_151 = cons([sym("bcond"), "lo", ".Lr5a_inf_csm"], __th_150);
  const __th_152 = cons(xaR5aR2(1019282432n, 0n, 13n), __th_151);
  const __th_153 = cons(xaR5aR2(1015088128n, 0n, 14n), __th_152);
  const __th_154 = cons([sym("cmp-i"), 11n, 16n], __th_153);
  const __th_155 = cons([sym("bcond"), "le", ".Lr5a_inf_lp"], __th_154);
  const __th_156 = cons([sym("lbl"), ".Lr5a_inf_c16"], __th_155);
  const __th_157 = cons([sym("sub-i"), 11n, 11n, 16n], __th_156);
  const __th_158 = cons(xaR5aR2(1019282432n, 0n, 13n), __th_157);
  const __th_159 = cons(xaR5aR2(1015088128n, 0n, 14n), __th_158);
  const __th_160 = cons([sym("cmp-i"), 11n, 16n], __th_159);
  const __th_161 = cons([sym("bcond"), "gt", ".Lr5a_inf_c16"], __th_160);
  const __th_162 = cons([sym("b"), ".Lr5a_inf_lp"], __th_161);
  const __th_163 = cons([sym("lbl"), ".Lr5a_inf_csm"], __th_162);
  const __th_164 = cons([sym("cmp-i"), 12n, 1n], __th_163);
  const __th_165 = cons([sym("bcond"), "ne", ".Lr5a_inf_d2"], __th_164);
  const __th_166 = cons([sym("ldr-b"), 15n, 13n, 0n], __th_165);
  const __th_167 = cons(xaR5aR2(1308691456n, 0n, 15n), __th_166);
  const __th_168 = cons([sym("b"), ".Lr5a_inf_rle"], __th_167);
  const __th_169 = cons([sym("lbl"), ".Lr5a_inf_d2"], __th_168);
  const __th_170 = cons([sym("cmp-i"), 12n, 2n], __th_169);
  const __th_171 = cons([sym("bcond"), "ne", ".Lr5a_inf_d4"], __th_170);
  const __th_172 = cons([sym("ldr-h"), 15n, 13n, 0n], __th_171);
  const __th_173 = cons(xaR5aR2(1308756992n, 0n, 15n), __th_172);
  const __th_174 = cons([sym("b"), ".Lr5a_inf_rle"], __th_173);
  const __th_175 = cons([sym("lbl"), ".Lr5a_inf_d4"], __th_174);
  const __th_176 = cons([sym("cmp-i"), 12n, 4n], __th_175);
  const __th_177 = cons([sym("bcond"), "ne", ".Lr5a_inf_d3"], __th_176);
  const __th_178 = cons([sym("ldr-w"), 15n, 13n, 0n], __th_177);
  const __th_179 = cons(xaR5aR2(1308888064n, 0n, 15n), __th_178);
  const __th_180 = cons([sym("lbl"), ".Lr5a_inf_rle"], __th_179);
  const __th_181 = cons(xaR5aR2(1015088128n, 0n, 14n), __th_180);
  const __th_182 = cons([sym("cmp-i"), 11n, 16n], __th_181);
  const __th_183 = cons([sym("bcond"), "le", ".Lr5a_inf_lp"], __th_182);
  const __th_184 = cons([sym("lbl"), ".Lr5a_inf_rlp"], __th_183);
  const __th_185 = cons([sym("sub-i"), 11n, 11n, 16n], __th_184);
  const __th_186 = cons(xaR5aR2(1015088128n, 0n, 14n), __th_185);
  const __th_187 = cons([sym("cmp-i"), 11n, 16n], __th_186);
  const __th_188 = cons([sym("bcond"), "gt", ".Lr5a_inf_rlp"], __th_187);
  const __th_189 = cons([sym("b"), ".Lr5a_inf_lp"], __th_188);
  const __th_190 = cons([sym("lbl"), ".Lr5a_inf_d3"], __th_189);
  const __th_191 = cons([sym("cmp-i"), 12n, 3n], __th_190);
  const __th_192 = cons([sym("bcond"), "ne", ".Lr5a_inf_d8"], __th_191);
  const __th_193 = cons([sym("ldr-w"), 15n, 13n, 0n], __th_192);
  const __th_194 = cons([sym("ubfm"), 15n, 15n, 0n, 23n], __th_193);
  const __th_195 = cons([sym("orr-r-lsl"), 15n, 15n, 15n, 24n], __th_194);
  const __th_196 = cons([sym("lbl"), ".Lr5a_inf_r3"], __th_195);
  const __th_197 = cons([sym("str-x"), 15n, 14n, 0n], __th_196);
  const __th_198 = cons([sym("add-i"), 14n, 14n, 6n], __th_197);
  const __th_199 = cons([sym("sub-i"), 11n, 11n, 6n], __th_198);
  const __th_200 = cons([sym("cmp-i"), 11n, 0n], __th_199);
  const __th_201 = cons([sym("bcond"), "gt", ".Lr5a_inf_r3"], __th_200);
  const __th_202 = cons([sym("b"), ".Lr5a_inf_lp"], __th_201);
  const __th_203 = cons([sym("lbl"), ".Lr5a_inf_d8"], __th_202);
  const __th_204 = cons([sym("cmp-i"), 12n, 8n], __th_203);
  const __th_205 = cons([sym("bcond"), "lo", ".Lr5a_inf_d1"], __th_204);
  const __th_206 = cons([sym("lbl"), ".Lr5a_inf_c8"], __th_205);
  const __th_207 = cons([sym("ldr-x"), 15n, 13n, 0n], __th_206);
  const __th_208 = cons([sym("str-x"), 15n, 14n, 0n], __th_207);
  const __th_209 = cons([sym("add-i"), 13n, 13n, 8n], __th_208);
  const __th_210 = cons([sym("add-i"), 14n, 14n, 8n], __th_209);
  const __th_211 = cons([sym("sub-i"), 11n, 11n, 8n], __th_210);
  const __th_212 = cons([sym("cmp-i"), 11n, 0n], __th_211);
  const __th_213 = cons([sym("bcond"), "gt", ".Lr5a_inf_c8"], __th_212);
  const __th_214 = cons([sym("b"), ".Lr5a_inf_lp"], __th_213);
  const __th_215 = cons([sym("lbl"), ".Lr5a_inf_d1"], __th_214);
  const __th_216 = cons([sym("ldr-b"), 15n, 13n, 0n], __th_215);
  const __th_217 = cons([sym("str-b"), 15n, 14n, 0n], __th_216);
  const __th_218 = cons([sym("add-i"), 13n, 13n, 1n], __th_217);
  const __th_219 = cons([sym("add-i"), 14n, 14n, 1n], __th_218);
  const __th_220 = cons([sym("sub-i"), 11n, 11n, 1n], __th_219);
  const __th_221 = cons([sym("cmp-i"), 11n, 0n], __th_220);
  const __th_222 = cons([sym("bcond"), "gt", ".Lr5a_inf_d1"], __th_221);
  const __th_223 = cons([sym("b"), ".Lr5a_inf_lp"], __th_222);
  const __th_224 = cons([sym("lbl"), ".Lr5a_inf_dn"], __th_223);
  const __th_225 = cons([sym("sub-r"), 5n, 5n, 2n], __th_224);
  const __th_226 = cons([sym("ubfm"), 5n, 5n, 61n, 60n], __th_225);
  const __th_227 = cons([sym("sub-r"), 5n, 5n, 10n], __th_226);
  const __th_228 = cons([sym("str-x"), 5n, 4n, 0n], __th_227);
  const __th_229 = cons([sym("sub-r"), 7n, 7n, 1n], __th_228);
  const __th_230 = cons([sym("str-x"), 7n, 4n, 8n], __th_229);
  const __th_231 = cons([sym("movz"), 0n, 1n, 0n], __th_230);
  return cons([sym("b"), ".Lr5a_inf_r"], __th_231);
}

/** Broadcast 32-bit signed constant `c` into NEON `vd.4s` using x14 (`movz`/`movk` + `dup.4s`). */
// local
function xaR5aDupS4Full(vd: unknown, c: unknown, acc: unknown): unknown {
  const u = (c & 4294967295n);
  const lo = (u & 65535n);
  const hi = (u >> 16n);
  const a0 = (
    (hi === 0n)
      ? cons([sym("movz"), 14n, lo, 0n], acc)
      : cons([sym("movk"), 14n, hi, 1n], cons([sym("movz"), 14n, lo, 0n], acc))
  );
  return cons(xaR5aR2(1308888064n, vd, 14n), a0);
}

/**
 * Fancy 4:2:0 chroma upsample (8+2 bytes at [r0] & [r1] -> 16 u16 pixels in v_lo.8h & v_hi.8h; optional -128 if sub128).
 * Clobbers v0, v1, v2, v3, v28, v29, v30, v31; uses hoisted v27 = 8 (8h), v26 = 128 (8h).
 */
// local
function xaR5aFancyCh(r0: unknown, r1: unknown, vLo: unknown, vHi: unknown, sub128: unknown, acc: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("ldr-d"), 0n, r0, 0n], __th_1);
    const __th_3 = cons([sym("ldr-d"), 1n, r1, 0n], __th_2);
    const __th_4 = cons(xaR5aR2(789095424n, 0n, 0n), __th_3);
    const __th_5 = cons(xaR5aR2(789095424n, 1n, 1n), __th_4);
    const __th_6 = cons([sym("v-add"), sym("h8"), 28n, 0n, 0n], __th_5);
    const __th_7 = cons([sym("v-add"), sym("h8"), 28n, 28n, 0n], __th_6);
    const __th_8 = cons([sym("v-add"), sym("h8"), 28n, 28n, 1n], __th_7);
    const __th_9 = cons([sym("add-i"), 14n, r0, 1n], __th_8);
    const __th_10 = cons([sym("add-i"), 15n, r1, 1n], __th_9);
    const __th_11 = cons([sym("ldr-d"), 0n, 14n, 0n], __th_10);
    const __th_12 = cons([sym("ldr-d"), 1n, 15n, 0n], __th_11);
    const __th_13 = cons(xaR5aR2(789095424n, 0n, 0n), __th_12);
    const __th_14 = cons(xaR5aR2(789095424n, 1n, 1n), __th_13);
    const __th_15 = cons([sym("v-add"), sym("h8"), 29n, 0n, 0n], __th_14);
    const __th_16 = cons([sym("v-add"), sym("h8"), 29n, 29n, 0n], __th_15);
    const __th_17 = cons([sym("v-add"), sym("h8"), 29n, 29n, 1n], __th_16);
    const __th_18 = cons([sym("add-i"), 14n, r0, 2n], __th_17);
    const __th_19 = cons([sym("add-i"), 15n, r1, 2n], __th_18);
    const __th_20 = cons([sym("ldr-d"), 0n, 14n, 0n], __th_19);
    const __th_21 = cons([sym("ldr-d"), 1n, 15n, 0n], __th_20);
    const __th_22 = cons(xaR5aR2(789095424n, 0n, 0n), __th_21);
    const __th_23 = cons(xaR5aR2(789095424n, 1n, 1n), __th_22);
    const __th_24 = cons([sym("v-add"), sym("h8"), 30n, 0n, 0n], __th_23);
    const __th_25 = cons([sym("v-add"), sym("h8"), 30n, 30n, 0n], __th_24);
    const __th_26 = cons([sym("v-add"), sym("h8"), 30n, 30n, 1n], __th_25);
    const __th_27 = cons([sym("v-add"), sym("h8"), 31n, 29n, 29n], __th_26);
    const __th_28 = cons([sym("v-add"), sym("h8"), 31n, 31n, 29n], __th_27);
    const __th_29 = cons([sym("v-add"), sym("h8"), 31n, 31n, 27n], __th_28);
    const __th_30 = cons([sym("v-add"), sym("h8"), 28n, 31n, 28n], __th_29);
    const __th_31 = cons(xaR5aR2(1864107008n, 28n, 28n), __th_30);
    return cons([sym("v-add"), sym("h8"), 30n, 31n, 30n], __th_31);
  })();
  const a1 = (
    al_truthy(sub128)
      ? (() => {
        const __th_1 = a0;
        const __th_2 = cons([sym("movz"), 14n, 1n, 0n], __th_1);
        const __th_3 = cons(xaR5aR2(1308756992n, 31n, 14n), __th_2);
        const __th_4 = cons([sym("v-sub"), sym("h8"), 30n, 30n, 31n], __th_3);
        return cons(xaR5aR2(1864107008n, 30n, 30n), __th_4);
      })()
      : cons(xaR5aR2(1864107008n, 30n, 30n), a0)
  );
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons(xaR5aR3(1312831488n, vLo, 28n, 30n), __th_1);
    return cons(xaR5aR3(1312847872n, vHi, 28n, 30n), __th_2);
  })();
  if (al_truthy(sub128)) {
    const __th_1 = a2;
    const __th_2 = cons([sym("v-sub"), sym("h8"), vLo, vLo, 26n], __th_1);
    return cons([sym("v-sub"), sym("h8"), vHi, vHi, 26n], __th_2);
  } else {
    return a2;
  }
}

/**
 * Convert 8 pixels (vy.8h, vcb.8h signed, vcr.8h signed) -> R/G/B in v28/v29/v30 (8h) using exact 32b JPEG BT.601!
 * Hoisted constants: v20=91881, v21=-22554, v22=-46802, v23=116130, v24=32768.
 */
// local
function xaR5aJpegYcc8(vy: unknown, vcb: unknown, vcr: unknown, acc: unknown): unknown {
  const half = ((a, isHi) => {
    const wop = (al_truthy(isHi) ? 1326490624n : 252748800n);
    const uop = (al_truthy(isHi) ? 1863361536n : 789619712n);
    const nop = (al_truthy(isHi) ? 1314998272n : 241256448n);
    const __th_1 = a;
    const __th_2 = cons(xaR5aR2(uop, 2n, vy), __th_1);
    const __th_3 = cons(xaR5aR2(wop, 3n, vcb), __th_2);
    const __th_4 = cons(xaR5aR2(wop, 31n, vcr), __th_3);
    const __th_5 = cons([sym("v-mov"), 25n, 24n], __th_4);
    const __th_6 = cons(xaR5aR3(1319146496n, 25n, 31n, 20n), __th_5);
    const __th_7 = cons(xaR5aR2(1328546816n, 25n, 25n), __th_6);
    const __th_8 = cons([sym("v-add"), sym("s4"), 25n, 25n, 2n], __th_7);
    const __th_9 = cons(xaR5aR2(nop, 28n, 25n), __th_8);
    const __th_10 = cons([sym("v-mov"), 25n, 24n], __th_9);
    const __th_11 = cons(xaR5aR3(1319146496n, 25n, 3n, 21n), __th_10);
    const __th_12 = cons(xaR5aR3(1319146496n, 25n, 31n, 22n), __th_11);
    const __th_13 = cons(xaR5aR2(1328546816n, 25n, 25n), __th_12);
    const __th_14 = cons([sym("v-add"), sym("s4"), 25n, 25n, 2n], __th_13);
    const __th_15 = cons(xaR5aR2(nop, 29n, 25n), __th_14);
    const __th_16 = cons([sym("v-mov"), 25n, 24n], __th_15);
    const __th_17 = cons(xaR5aR3(1319146496n, 25n, 3n, 23n), __th_16);
    const __th_18 = cons(xaR5aR2(1328546816n, 25n, 25n), __th_17);
    const __th_19 = cons([sym("v-add"), sym("s4"), 25n, 25n, 2n], __th_18);
    return cons(xaR5aR2(nop, 30n, 25n), __th_19);
  });
  return half(half(acc, null), true);
}

/**
 * Convert 8 pixels (vy.8h, vu.8h, vv.8h unsigned) -> R/G/B in v28/v29/v30 (8h) using exact 32b VP8 ITU-R BT.601!
 * Hoisted constants: v20=19077, v21=26149, v22=6419, v23=13320, v24=33050, v25=-14234, v26=8708, v19=255(16b).
 */
// local
function xaR5aVp8Yuv8(vy: unknown, vu: unknown, vv: unknown, acc: unknown): unknown {
  const half = ((a, isHi) => {
    const uop = (al_truthy(isHi) ? 1863361536n : 789619712n);
    const nop = (al_truthy(isHi) ? 1314998272n : 241256448n);
    const __th_1 = a;
    const __th_2 = cons(xaR5aR2(uop, 2n, vy), __th_1);
    const __th_3 = cons(xaR5aR3(1319148544n, 2n, 2n, 20n), __th_2);
    const __th_4 = cons(xaR5aR2(1329071104n, 2n, 2n), __th_3);
    const __th_5 = cons(xaR5aR2(uop, 3n, vu), __th_4);
    const __th_6 = cons(xaR5aR2(uop, 31n, vv), __th_5);
    const __th_7 = cons(xaR5aR3(1319148544n, 16n, 31n, 21n), __th_6);
    const __th_8 = cons(xaR5aR2(1329071104n, 16n, 16n), __th_7);
    const __th_9 = cons([sym("v-add"), sym("s4"), 16n, 16n, 2n], __th_8);
    const __th_10 = cons([sym("v-add"), sym("s4"), 16n, 16n, 25n], __th_9);
    const __th_11 = cons(xaR5aR2(1329202176n, 16n, 16n), __th_10);
    const __th_12 = cons(xaR5aR2(nop, 28n, 16n), __th_11);
    const __th_13 = cons(xaR5aR3(1319148544n, 16n, 3n, 22n), __th_12);
    const __th_14 = cons(xaR5aR2(1329071104n, 16n, 16n), __th_13);
    const __th_15 = cons(xaR5aR3(1319148544n, 17n, 31n, 23n), __th_14);
    const __th_16 = cons(xaR5aR2(1329071104n, 17n, 17n), __th_15);
    const __th_17 = cons([sym("v-sub"), sym("s4"), 16n, 2n, 16n], __th_16);
    const __th_18 = cons([sym("v-sub"), sym("s4"), 16n, 16n, 17n], __th_17);
    const __th_19 = cons([sym("v-add"), sym("s4"), 16n, 16n, 26n], __th_18);
    const __th_20 = cons(xaR5aR2(1329202176n, 16n, 16n), __th_19);
    const __th_21 = cons(xaR5aR2(nop, 29n, 16n), __th_20);
    const __th_22 = cons(xaR5aR3(1319148544n, 16n, 3n, 24n), __th_21);
    const __th_23 = cons(xaR5aR2(1329071104n, 16n, 16n), __th_22);
    const __th_24 = cons([sym("v-add"), sym("s4"), 16n, 16n, 2n], __th_23);
    const __th_25 = cons([sym("v-add"), sym("s4"), 16n, 16n, 18n], __th_24);
    const __th_26 = cons(xaR5aR2(1329202176n, 16n, 16n), __th_25);
    return cons(xaR5aR2(nop, 30n, 16n), __th_26);
  });
  return half(half(acc, null), true);
}

/**
 * Emit AArch64 NEON `flt 10` color kernels: bpp=11/12 (JPEG 4:2:0 RGB24 st3.16b) & bpp=14/15 (VP8 fancy RGBA32 st4.16b)!
 * bpp=12/14 accept a 32B pointer descriptor pp={u0p, u1p, v0p, v1p} for direct zero-copy planar I420 conversion!
 * Entry: x1=dp, x2=yp, x3=c0p/pp, x4=rb, x5=bpp, x15=fbm>>12. Uses only x0..x17, v0..v7, v16..v31!
 */
// local
function xaR5aColorOnto(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_color"], __th_1);
  const __th_3 = cons([sym("cmp-i"), 4n, 20n], __th_2);
  const __th_4 = cons([sym("bcond"), "lo", ".Lr5a_col_z"], __th_3);
  const __th_5 = cons([sym("sub-i"), 6n, 4n, 4n], __th_4);
  const __th_6 = cons([sym("ubfm"), 6n, 6n, 4n, 63n], __th_5);
  const __th_7 = cons([sym("ubfm"), 6n, 6n, 60n, 59n], __th_6);
  const __th_8 = cons([sym("cbz"), 6n, ".Lr5a_col_z"], __th_7);
  const __th_9 = cons([sym("ubfm"), 7n, 15n, 0n, 3n], __th_8);
  const __th_10 = cons([sym("ubfm"), 8n, 15n, 4n, 27n], __th_9);
  const __th_11 = cons([sym("cmp-i"), 5n, 11n], __th_10);
  const __th_12 = cons([sym("bcond"), "eq", ".Lr5a_c420"], __th_11);
  const __th_13 = cons([sym("cmp-i"), 5n, 12n], __th_12);
  const __th_14 = cons([sym("bcond"), "eq", ".Lr5a_c4pl"], __th_13);
  const __th_15 = cons([sym("cmp-i"), 5n, 15n], __th_14);
  const __th_16 = cons([sym("bcond"), "eq", ".Lr5a_vp8f"], __th_15);
  const __th_17 = cons([sym("cmp-i"), 5n, 14n], __th_16);
  const __th_18 = cons([sym("bcond"), "eq", ".Lr5a_vfpl"], __th_17);
  const __th_19 = cons([sym("b"), ".Lr5a_col_z"], __th_18);
  const __th_20 = cons([sym("lbl"), ".Lr5a_c4pl"], __th_19);
  const __th_21 = cons([sym("ldr-x"), 9n, 3n, 8n], __th_20);
  const __th_22 = cons([sym("ldr-x"), 10n, 3n, 16n], __th_21);
  const __th_23 = cons([sym("ldr-x"), 11n, 3n, 24n], __th_22);
  const __th_24 = cons([sym("ldr-x"), 3n, 3n, 0n], __th_23);
  const __th_25 = cons([sym("b"), ".Lr5a_c4pgo"], __th_24);
  const __th_26 = cons([sym("lbl"), ".Lr5a_c420"], __th_25);
  const __th_27 = cons([sym("mov-rr"), 9n, 3n], __th_26);
  const __th_28 = cons([sym("cmp-i"), 7n, 1n], __th_27);
  const __th_29 = cons([sym("bcond"), "ne", ".Lr5a_c4m2"], __th_28);
  const __th_30 = cons([sym("add-r"), 9n, 3n, 8n], __th_29);
  const __th_31 = cons([sym("b"), ".Lr5a_c4go"], __th_30);
  const __th_32 = cons([sym("lbl"), ".Lr5a_c4m2"], __th_31);
  const __th_33 = cons([sym("cmp-i"), 7n, 2n], __th_32);
  const __th_34 = cons([sym("bcond"), "ne", ".Lr5a_c4go"], __th_33);
  const __th_35 = cons([sym("sub-r"), 9n, 3n, 8n], __th_34);
  const __th_36 = cons([sym("lbl"), ".Lr5a_c4go"], __th_35);
  const __th_37 = cons([sym("add-r-lsl"), 10n, 3n, 8n, 3n], __th_36);
  const __th_38 = cons([sym("add-r-lsl"), 11n, 9n, 8n, 3n], __th_37);
  const __th_39 = cons([sym("lbl"), ".Lr5a_c4pgo"], __th_38);
  const __th_40 = cons([sym("add-i"), 1n, 1n, 6n], __th_39);
  const __th_41 = cons([sym("add-i"), 2n, 2n, 2n], __th_40);
  const __th_42 = cons([sym("mov-rr"), 12n, 6n], __th_41);
  const __th_43 = xaR5aDupS4Full(20n, 91881n, __th_42);
  const __th_44 = xaR5aDupS4Full(21n, -22554n, __th_43);
  const __th_45 = xaR5aDupS4Full(22n, -46802n, __th_44);
  const __th_46 = xaR5aDupS4Full(23n, 116130n, __th_45);
  const __th_47 = xaR5aDupS4Full(24n, 32768n, __th_46);
  const __th_48 = cons([sym("movz"), 14n, 128n, 0n], __th_47);
  const __th_49 = cons(xaR5aR2(1308756992n, 26n, 14n), __th_48);
  const __th_50 = cons([sym("movz"), 14n, 8n, 0n], __th_49);
  const __th_51 = cons(xaR5aR2(1308756992n, 27n, 14n), __th_50);
  const __th_52 = cons([sym("lbl"), ".Lr5a_c4lp"], __th_51);
  const __th_53 = xaR5aFancyCh(3n, 9n, 4n, 5n, true, __th_52);
  const __th_54 = xaR5aFancyCh(10n, 11n, 6n, 7n, true, __th_53);
  const __th_55 = cons(xaR5aR2(1019282432n, 0n, 2n), __th_54);
  const __th_56 = cons(xaR5aR2(1862837248n, 1n, 0n), __th_55);
  const __th_57 = cons(xaR5aR2(789095424n, 0n, 0n), __th_56);
  const __th_58 = xaR5aJpegYcc8(0n, 4n, 6n, __th_57);
  const __th_59 = cons(xaR5aR2(773924864n, 16n, 28n), __th_58);
  const __th_60 = cons(xaR5aR2(773924864n, 17n, 29n), __th_59);
  const __th_61 = cons(xaR5aR2(773924864n, 18n, 30n), __th_60);
  const __th_62 = xaR5aJpegYcc8(1n, 5n, 7n, __th_61);
  const __th_63 = cons(xaR5aR2(1847666688n, 16n, 28n), __th_62);
  const __th_64 = cons(xaR5aR2(1847666688n, 17n, 29n), __th_63);
  const __th_65 = cons(xaR5aR2(1847666688n, 18n, 30n), __th_64);
  const __th_66 = cons([sym("raw-u32"), 1285505072n], __th_65);
  const __th_67 = cons([sym("add-i"), 3n, 3n, 8n], __th_66);
  const __th_68 = cons([sym("add-i"), 9n, 9n, 8n], __th_67);
  const __th_69 = cons([sym("add-i"), 10n, 10n, 8n], __th_68);
  const __th_70 = cons([sym("add-i"), 11n, 11n, 8n], __th_69);
  const __th_71 = cons([sym("sub-i"), 12n, 12n, 16n], __th_70);
  const __th_72 = cons([sym("cbnz"), 12n, ".Lr5a_c4lp"], __th_71);
  const __th_73 = cons([sym("mov-rr"), 0n, 6n], __th_72);
  const __th_74 = cons([sym("b"), ".Lr5a_col_r"], __th_73);
  const __th_75 = cons([sym("lbl"), ".Lr5a_vfpl"], __th_74);
  const __th_76 = cons([sym("ldr-x"), 9n, 3n, 8n], __th_75);
  const __th_77 = cons([sym("ldr-x"), 10n, 3n, 16n], __th_76);
  const __th_78 = cons([sym("ldr-x"), 11n, 3n, 24n], __th_77);
  const __th_79 = cons([sym("ldr-x"), 3n, 3n, 0n], __th_78);
  const __th_80 = cons([sym("b"), ".Lr5a_vfpgo"], __th_79);
  const __th_81 = cons([sym("lbl"), ".Lr5a_vp8f"], __th_80);
  const __th_82 = cons([sym("mov-rr"), 9n, 3n], __th_81);
  const __th_83 = cons([sym("cmp-i"), 7n, 1n], __th_82);
  const __th_84 = cons([sym("bcond"), "ne", ".Lr5a_vfm2"], __th_83);
  const __th_85 = cons([sym("add-r"), 9n, 3n, 8n], __th_84);
  const __th_86 = cons([sym("b"), ".Lr5a_vfgo"], __th_85);
  const __th_87 = cons([sym("lbl"), ".Lr5a_vfm2"], __th_86);
  const __th_88 = cons([sym("cmp-i"), 7n, 2n], __th_87);
  const __th_89 = cons([sym("bcond"), "ne", ".Lr5a_vfgo"], __th_88);
  const __th_90 = cons([sym("sub-r"), 9n, 3n, 8n], __th_89);
  const __th_91 = cons([sym("lbl"), ".Lr5a_vfgo"], __th_90);
  const __th_92 = cons([sym("add-r-lsl"), 14n, 8n, 8n, 2n], __th_91);
  const __th_93 = cons([sym("add-r"), 14n, 14n, 14n], __th_92);
  const __th_94 = cons([sym("add-r"), 10n, 3n, 14n], __th_93);
  const __th_95 = cons([sym("add-r"), 11n, 9n, 14n], __th_94);
  const __th_96 = cons([sym("lbl"), ".Lr5a_vfpgo"], __th_95);
  const __th_97 = cons([sym("add-i"), 1n, 1n, 8n], __th_96);
  const __th_98 = cons([sym("add-i"), 2n, 2n, 2n], __th_97);
  const __th_99 = cons([sym("mov-rr"), 12n, 6n], __th_98);
  const __th_100 = xaR5aDupS4Full(20n, 19077n, __th_99);
  const __th_101 = xaR5aDupS4Full(21n, 26149n, __th_100);
  const __th_102 = xaR5aDupS4Full(22n, 6419n, __th_101);
  const __th_103 = xaR5aDupS4Full(23n, 13320n, __th_102);
  const __th_104 = xaR5aDupS4Full(24n, 33050n, __th_103);
  const __th_105 = xaR5aDupS4Full(25n, -14234n, __th_104);
  const __th_106 = xaR5aDupS4Full(26n, 8708n, __th_105);
  const __th_107 = cons([sym("movz"), 14n, 8n, 0n], __th_106);
  const __th_108 = cons(xaR5aR2(1308756992n, 27n, 14n), __th_107);
  const __th_109 = cons([sym("raw-u32"), 1325918195n], __th_108);
  const __th_110 = cons([sym("lbl"), ".Lr5a_vflp"], __th_109);
  const __th_111 = cons([sym("cmp-i"), 7n, 3n], __th_110);
  const __th_112 = cons([sym("bcond"), "eq", ".Lr5a_vfnr"], __th_111);
  const __th_113 = xaR5aFancyCh(3n, 9n, 4n, 5n, null, __th_112);
  const __th_114 = xaR5aFancyCh(10n, 11n, 6n, 7n, null, __th_113);
  const __th_115 = cons([sym("b"), ".Lr5a_vfcv"], __th_114);
  const __th_116 = cons([sym("lbl"), ".Lr5a_vfnr"], __th_115);
  const __th_117 = cons([sym("add-i"), 14n, 3n, 1n], __th_116);
  const __th_118 = cons([sym("ldr-d"), 4n, 14n, 0n], __th_117);
  const __th_119 = cons([sym("add-i"), 15n, 10n, 1n], __th_118);
  const __th_120 = cons([sym("ldr-d"), 6n, 15n, 0n], __th_119);
  const __th_121 = cons([sym("raw-u32"), 1308899460n], __th_120);
  const __th_122 = cons([sym("raw-u32"), 1309030598n], __th_121);
  const __th_123 = cons(xaR5aR2(1862837248n, 5n, 4n), __th_122);
  const __th_124 = cons(xaR5aR2(789095424n, 4n, 4n), __th_123);
  const __th_125 = cons(xaR5aR2(1862837248n, 7n, 6n), __th_124);
  const __th_126 = cons(xaR5aR2(789095424n, 6n, 6n), __th_125);
  const __th_127 = cons([sym("lbl"), ".Lr5a_vfcv"], __th_126);
  const __th_128 = cons(xaR5aR2(1019282432n, 0n, 2n), __th_127);
  const __th_129 = cons(xaR5aR2(1862837248n, 1n, 0n), __th_128);
  const __th_130 = cons(xaR5aR2(789095424n, 0n, 0n), __th_129);
  const __th_131 = xaR5aDupS4Full(18n, -17685n, __th_130);
  const __th_132 = xaR5aVp8Yuv8(0n, 4n, 6n, __th_131);
  const __th_133 = cons([sym("v-mov"), 0n, 28n], __th_132);
  const __th_134 = cons([sym("v-mov"), 4n, 29n], __th_133);
  const __th_135 = cons([sym("v-mov"), 6n, 30n], __th_134);
  const __th_136 = xaR5aVp8Yuv8(1n, 5n, 7n, __th_135);
  const __th_137 = cons(xaR5aR2(773924864n, 16n, 0n), __th_136);
  const __th_138 = cons(xaR5aR2(773924864n, 17n, 4n), __th_137);
  const __th_139 = cons(xaR5aR2(773924864n, 18n, 6n), __th_138);
  const __th_140 = cons(xaR5aR2(1847666688n, 16n, 28n), __th_139);
  const __th_141 = cons(xaR5aR2(1847666688n, 17n, 29n), __th_140);
  const __th_142 = cons(xaR5aR2(1847666688n, 18n, 30n), __th_141);
  const __th_143 = cons([sym("raw-u32"), 1285488688n], __th_142);
  const __th_144 = cons([sym("add-i"), 3n, 3n, 8n], __th_143);
  const __th_145 = cons([sym("add-i"), 9n, 9n, 8n], __th_144);
  const __th_146 = cons([sym("add-i"), 10n, 10n, 8n], __th_145);
  const __th_147 = cons([sym("add-i"), 11n, 11n, 8n], __th_146);
  const __th_148 = cons([sym("sub-i"), 12n, 12n, 16n], __th_147);
  const __th_149 = cons([sym("cbnz"), 12n, ".Lr5a_vflp"], __th_148);
  const __th_150 = cons([sym("mov-rr"), 0n, 6n], __th_149);
  return cons([sym("b"), ".Lr5a_col_r"], __th_150);
}

/**
 * Emit inline AArch64 MSB-aligned SWAR big-endian 32-bit JPEG refill into (x24=bb_msb, x25=bc) from x22=src (x23=safe_end).
 * Uses x0, x1, x2, x6 scratch; reads send_ptr from [sp+536].
 */
// local
function xaR5aJdecRefill(pfx: unknown, acc: unknown): unknown {
  const lok = (pfx + "_ok");
  const lsl = (pfx + "_sl");
  const llp = (pfx + "_lp");
  const lff = (pfx + "_ff");
  const ldb = (pfx + "_db");
  const ldn = (pfx + "_dn");
  const __th_1 = acc;
  const __th_2 = cons([sym("cmp-i"), 25n, 29n], __th_1);
  const __th_3 = cons([sym("bcond"), "hs", lok], __th_2);
  const __th_4 = cons([sym("cmp-r"), 22n, 23n], __th_3);
  const __th_5 = cons([sym("bcond"), "hi", lsl], __th_4);
  const __th_6 = cons([sym("ldr-w"), 0n, 22n, 0n], __th_5);
  const __th_7 = cons([sym("raw-u32"), 1522534400n], __th_6);
  const __th_8 = cons([sym("movz"), 6n, 65535n, 0n], __th_7);
  const __th_9 = cons([sym("movk"), 6n, 65535n, 1n], __th_8);
  const __th_10 = cons([sym("eor-r"), 6n, 0n, 6n], __th_9);
  const __th_11 = cons([sym("movz"), 1n, 257n, 0n], __th_10);
  const __th_12 = cons([sym("movk"), 1n, 257n, 1n], __th_11);
  const __th_13 = cons([sym("sub-r"), 6n, 6n, 1n], __th_12);
  const __th_14 = cons([sym("and-r"), 6n, 6n, 0n], __th_13);
  const __th_15 = cons([sym("movz"), 1n, 32896n, 0n], __th_14);
  const __th_16 = cons([sym("movk"), 1n, 32896n, 1n], __th_15);
  const __th_17 = cons([sym("and-r"), 6n, 6n, 1n], __th_16);
  const __th_18 = cons([sym("cbnz"), 6n, lsl], __th_17);
  const __th_19 = cons([sym("movz"), 1n, 32n, 0n], __th_18);
  const __th_20 = cons([sym("sub-r"), 1n, 1n, 25n], __th_19);
  const __th_21 = cons([sym("lslv"), 0n, 0n, 1n], __th_20);
  const __th_22 = cons([sym("orr-r"), 24n, 24n, 0n], __th_21);
  const __th_23 = cons([sym("add-i"), 25n, 25n, 32n], __th_22);
  const __th_24 = cons([sym("add-i"), 22n, 22n, 4n], __th_23);
  const __th_25 = cons([sym("b"), lok], __th_24);
  const __th_26 = cons([sym("lbl"), lsl], __th_25);
  const __th_27 = cons([sym("ldr-x"), 2n, 31n, 536n], __th_26);
  const __th_28 = cons([sym("lbl"), llp], __th_27);
  const __th_29 = cons([sym("cmp-i"), 25n, 52n], __th_28);
  const __th_30 = cons([sym("bcond"), "hi", ldn], __th_29);
  const __th_31 = cons([sym("cmp-r"), 22n, 2n], __th_30);
  const __th_32 = cons([sym("bcond"), "hs", ldn], __th_31);
  const __th_33 = cons([sym("ldr-b"), 0n, 22n, 0n], __th_32);
  const __th_34 = cons([sym("add-i"), 22n, 22n, 1n], __th_33);
  const __th_35 = cons([sym("cmp-i"), 0n, 255n], __th_34);
  const __th_36 = cons([sym("bcond"), "ne", lff], __th_35);
  const __th_37 = cons([sym("cmp-r"), 22n, 2n], __th_36);
  const __th_38 = cons([sym("bcond"), "hs", ldb], __th_37);
  const __th_39 = cons([sym("ldr-b"), 6n, 22n, 0n], __th_38);
  const __th_40 = cons([sym("cbnz"), 6n, ldb], __th_39);
  const __th_41 = cons([sym("add-i"), 22n, 22n, 1n], __th_40);
  const __th_42 = cons([sym("lbl"), lff], __th_41);
  const __th_43 = cons([sym("movz"), 1n, 56n, 0n], __th_42);
  const __th_44 = cons([sym("sub-r"), 1n, 1n, 25n], __th_43);
  const __th_45 = cons([sym("lslv"), 0n, 0n, 1n], __th_44);
  const __th_46 = cons([sym("orr-r"), 24n, 24n, 0n], __th_45);
  const __th_47 = cons([sym("add-i"), 25n, 25n, 8n], __th_46);
  const __th_48 = cons([sym("b"), llp], __th_47);
  const __th_49 = cons([sym("lbl"), ldb], __th_48);
  const __th_50 = cons([sym("sub-i"), 22n, 22n, 1n], __th_49);
  const __th_51 = cons([sym("lbl"), ldn], __th_50);
  return cons([sym("lbl"), lok], __th_51);
}

/** Emit inline 1..16-bit canonical JPEG Huffman slow decode from MSB-aligned x24 (tbl-off=0 for DC, 512 for AC). */
// local
function xaR5aJdecSlow(tblOff: unknown, pfx: unknown, lgot: unknown, acc: unknown): unknown {
  const llp = (pfx + "_lp");
  const lnx = (pfx + "_nx");
  const __th_1 = xaR5aJdecRefill((pfx + "_r"), acc);
  const __th_2 = cons([sym("ldr-x"), 11n, 31n, 664n], __th_1);
  const __th_3 = cons([sym("add-i"), 11n, 11n, tblOff], __th_2);
  const __th_4 = cons([sym("movz"), 6n, 1n, 0n], __th_3);
  const __th_5 = cons([sym("lbl"), llp], __th_4);
  const __th_6 = cons([sym("cmp-i"), 6n, 16n], __th_5);
  const __th_7 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_6);
  const __th_8 = cons([sym("cmp-r"), 6n, 25n], __th_7);
  const __th_9 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_8);
  const __th_10 = cons([sym("sub-i"), 2n, 6n, 1n], __th_9);
  const __th_11 = cons([sym("add-r-lsl"), 2n, 11n, 2n, 2n], __th_10);
  const __th_12 = cons([sym("ldr-w"), 9n, 2n, 0n], __th_11);
  const __th_13 = cons([sym("sbfm"), 9n, 9n, 0n, 31n], __th_12);
  const __th_14 = cons([sym("movz"), 1n, 64n, 0n], __th_13);
  const __th_15 = cons([sym("sub-r"), 1n, 1n, 6n], __th_14);
  const __th_16 = cons([sym("lsrv"), 0n, 24n, 1n], __th_15);
  const __th_17 = cons([sym("cmp-r"), 0n, 9n], __th_16);
  const __th_18 = cons([sym("bcond"), "ge", lnx], __th_17);
  const __th_19 = cons([sym("lslv"), 24n, 24n, 6n], __th_18);
  const __th_20 = cons([sym("sub-r"), 25n, 25n, 6n], __th_19);
  const __th_21 = cons([sym("ldr-w"), 9n, 2n, 64n], __th_20);
  const __th_22 = cons([sym("sbfm"), 9n, 9n, 0n, 31n], __th_21);
  const __th_23 = cons([sym("add-r"), 0n, 0n, 9n], __th_22);
  const __th_24 = cons([sym("cmp-i"), 0n, 0n], __th_23);
  const __th_25 = cons([sym("bcond"), "lt", ".Lr5a_jd_rb"], __th_24);
  const __th_26 = cons([sym("cmp-i"), 0n, 255n], __th_25);
  const __th_27 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_26);
  const __th_28 = cons([sym("add-r"), 0n, 11n, 0n], __th_27);
  const __th_29 = cons([sym("ldr-b"), 0n, 0n, 128n], __th_28);
  const __th_30 = cons([sym("b"), lgot], __th_29);
  const __th_31 = cons([sym("lbl"), lnx], __th_30);
  const __th_32 = cons([sym("add-i"), 6n, 6n, 1n], __th_31);
  return cons([sym("b"), llp], __th_32);
}

/** Emit AArch64 Baseline JPEG DC + AC Huffman decode into s32[64] at [sp+256..511] (sets x17=has_ac, [sp+672]=dc0). */
// local
function xaR5aJdecHuff(acc: unknown): unknown {
  const z0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("v-movi0"), 0n], __th_1);
    const __th_3 = cons([sym("add-i"), 6n, 31n, 256n], __th_2);
    const __th_4 = cons([sym("movz"), 7n, 16n, 0n], __th_3);
    const __th_5 = cons([sym("lbl"), ".Lr5a_jd_zlp"], __th_4);
    const __th_6 = cons(xaR5aR2(1015088128n, 0n, 6n), __th_5);
    const __th_7 = cons([sym("sub-i"), 7n, 7n, 1n], __th_6);
    const __th_8 = cons([sym("cbnz"), 7n, ".Lr5a_jd_zlp"], __th_7);
    return cons([sym("movz"), 17n, 0n, 0n], __th_8);
  })();
  const a1 = xaR5aJdecRefill(".Lr5a_jdr", z0);
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("cmp-i"), 25n, 10n], __th_1);
    const __th_3 = cons([sym("bcond"), "lo", ".Lr5a_jdc_sl"], __th_2);
    const __th_4 = cons([sym("ubfm"), 0n, 24n, 54n, 63n], __th_3);
    const __th_5 = cons([sym("ldr-x"), 11n, 31n, 656n], __th_4);
    const __th_6 = cons([sym("ldr-rw"), 0n, 11n, 0n, 1n], __th_5);
    const __th_7 = cons([sym("cbz"), 0n, ".Lr5a_jdc_sl"], __th_6);
    const __th_8 = cons([sym("ubfm"), 1n, 0n, 0n, 4n], __th_7);
    const __th_9 = cons([sym("cmp-r"), 1n, 25n], __th_8);
    const __th_10 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_9);
    const __th_11 = cons([sym("lslv"), 24n, 24n, 1n], __th_10);
    const __th_12 = cons([sym("sub-r"), 25n, 25n, 1n], __th_11);
    const __th_13 = cons([sym("ubfm"), 6n, 0n, 5n, 5n], __th_12);
    const __th_14 = cons([sym("cbz"), 6n, ".Lr5a_jdc_unf"], __th_13);
    const __th_15 = cons([sym("ubfm"), 0n, 0n, 10n, 31n], __th_14);
    const __th_16 = cons([sym("sub-i"), 0n, 0n, 2048n], __th_15);
    const __th_17 = cons([sym("b"), ".Lr5a_jdc_hv"], __th_16);
    return cons([sym("lbl"), ".Lr5a_jdc_sl"], __th_17);
  })();
  const a2s = xaR5aJdecSlow(0n, ".Lr5a_jdcs", ".Lr5a_jdc_sym", a2);
  const a2u = (() => {
    const __th_1 = a2s;
    const __th_2 = cons([sym("lbl"), ".Lr5a_jdc_unf"], __th_1);
    const __th_3 = cons([sym("ubfm"), 0n, 0n, 6n, 31n], __th_2);
    const __th_4 = cons([sym("lbl"), ".Lr5a_jdc_sym"], __th_3);
    const __th_5 = cons([sym("cmp-i"), 0n, 11n], __th_4);
    const __th_6 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_5);
    const __th_7 = cons([sym("cbz"), 0n, ".Lr5a_jdc_hv"], __th_6);
    return cons([sym("mov-rr"), 9n, 0n], __th_7);
  })();
  const a3 = xaR5aJdecRefill(".Lr5a_jd2", a2u);
  const a4 = (() => {
    const __th_1 = a3;
    const __th_2 = cons([sym("cmp-r"), 9n, 25n], __th_1);
    const __th_3 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_2);
    const __th_4 = cons([sym("movz"), 1n, 64n, 0n], __th_3);
    const __th_5 = cons([sym("sub-r"), 1n, 1n, 9n], __th_4);
    const __th_6 = cons([sym("lsrv"), 0n, 24n, 1n], __th_5);
    const __th_7 = cons([sym("cmp-i"), 24n, 0n], __th_6);
    const __th_8 = cons([sym("bcond"), "lt", ".Lr5a_jdc_p"], __th_7);
    const __th_9 = cons(xaR5aR3(2854223872n, 2n, 31n, 24n), __th_8);
    const __th_10 = cons([sym("lsrv"), 2n, 2n, 1n], __th_9);
    const __th_11 = cons([sym("sub-r"), 0n, 31n, 2n], __th_10);
    const __th_12 = cons([sym("lbl"), ".Lr5a_jdc_p"], __th_11);
    const __th_13 = cons([sym("lslv"), 24n, 24n, 9n], __th_12);
    const __th_14 = cons([sym("sub-r"), 25n, 25n, 9n], __th_13);
    const __th_15 = cons([sym("lbl"), ".Lr5a_jdc_hv"], __th_14);
    const __th_16 = cons([sym("ldr-x"), 7n, 31n, 624n], __th_15);
    const __th_17 = cons([sym("add-i"), 11n, 31n, 592n], __th_16);
    const __th_18 = cons([sym("add-r-lsl"), 11n, 11n, 7n, 3n], __th_17);
    const __th_19 = cons([sym("ldr-x"), 2n, 11n, 0n], __th_18);
    const __th_20 = cons([sym("add-r"), 0n, 0n, 2n], __th_19);
    const __th_21 = cons([sym("str-x"), 0n, 11n, 0n], __th_20);
    const __th_22 = cons([sym("ldr-x"), 15n, 31n, 648n], __th_21);
    const __th_23 = cons([sym("ldr-h"), 2n, 15n, 2n], __th_22);
    const __th_24 = cons([sym("sbfm"), 2n, 2n, 0n, 15n], __th_23);
    const __th_25 = cons([sym("mul"), 0n, 0n, 2n], __th_24);
    const __th_26 = cons([sym("add-i"), 11n, 0n, 1024n], __th_25);
    const __th_27 = cons([sym("cmp-i"), 11n, 2047n], __th_26);
    const __th_28 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_27);
    const __th_29 = cons([sym("str-x"), 0n, 31n, 672n], __th_28);
    const __th_30 = cons([sym("str-w"), 0n, 31n, 256n], __th_29);
    const __th_31 = cons([sym("movz"), 16n, 1n, 0n], __th_30);
    const __th_32 = cons([sym("ldr-x"), 10n, 31n, 656n], __th_31);
    const __th_33 = cons([sym("add-i12"), 10n, 10n, 1n], __th_32);
    const __th_34 = cons([sym("lbl"), ".Lr5a_jda_lp"], __th_33);
    const __th_35 = cons([sym("cmp-i"), 16n, 64n], __th_34);
    return cons([sym("bcond"), "hs", ".Lr5a_jda_end"], __th_35);
  })();
  const a5 = xaR5aJdecRefill(".Lr5a_ja1", a4);
  const a6 = (() => {
    const __th_1 = a5;
    const __th_2 = cons([sym("cmp-i"), 25n, 10n], __th_1);
    const __th_3 = cons([sym("bcond"), "lo", ".Lr5a_jda_sl"], __th_2);
    const __th_4 = cons([sym("ubfm"), 0n, 24n, 54n, 63n], __th_3);
    const __th_5 = cons([sym("ldr-rw"), 0n, 10n, 0n, 1n], __th_4);
    const __th_6 = cons([sym("cbz"), 0n, ".Lr5a_jda_sl"], __th_5);
    const __th_7 = cons([sym("ubfm"), 1n, 0n, 0n, 4n], __th_6);
    const __th_8 = cons([sym("cmp-r"), 1n, 25n], __th_7);
    const __th_9 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_8);
    const __th_10 = cons([sym("lslv"), 24n, 24n, 1n], __th_9);
    const __th_11 = cons([sym("sub-r"), 25n, 25n, 1n], __th_10);
    const __th_12 = cons([sym("ubfm"), 6n, 0n, 5n, 5n], __th_11);
    const __th_13 = cons([sym("cbz"), 6n, ".Lr5a_jda_unf"], __th_12);
    const __th_14 = cons([sym("ubfm"), 6n, 0n, 6n, 9n], __th_13);
    const __th_15 = cons([sym("add-r"), 16n, 16n, 6n], __th_14);
    const __th_16 = cons([sym("cmp-i"), 16n, 64n], __th_15);
    const __th_17 = cons([sym("bcond"), "hs", ".Lr5a_jd_rb"], __th_16);
    const __th_18 = cons([sym("ubfm"), 0n, 0n, 10n, 31n], __th_17);
    const __th_19 = cons([sym("sub-i"), 0n, 0n, 2048n], __th_18);
    const __th_20 = cons([sym("b"), ".Lr5a_jda_st"], __th_19);
    return cons([sym("lbl"), ".Lr5a_jda_sl"], __th_20);
  })();
  const a6s = xaR5aJdecSlow(512n, ".Lr5a_jacs", ".Lr5a_jda_sym", a6);
  const a6u = (() => {
    const __th_1 = a6s;
    const __th_2 = cons([sym("lbl"), ".Lr5a_jda_unf"], __th_1);
    const __th_3 = cons([sym("ubfm"), 0n, 0n, 6n, 31n], __th_2);
    const __th_4 = cons([sym("lbl"), ".Lr5a_jda_sym"], __th_3);
    const __th_5 = cons([sym("cbz"), 0n, ".Lr5a_jda_end"], __th_4);
    const __th_6 = cons([sym("cmp-i"), 0n, 240n], __th_5);
    const __th_7 = cons([sym("bcond"), "ne", ".Lr5a_jda_rs"], __th_6);
    const __th_8 = cons([sym("add-i"), 16n, 16n, 16n], __th_7);
    const __th_9 = cons([sym("cmp-i"), 16n, 64n], __th_8);
    const __th_10 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_9);
    const __th_11 = cons([sym("bcond"), "eq", ".Lr5a_jda_end"], __th_10);
    const __th_12 = cons([sym("b"), ".Lr5a_jda_lp"], __th_11);
    const __th_13 = cons([sym("lbl"), ".Lr5a_jda_rs"], __th_12);
    const __th_14 = cons([sym("ubfm"), 9n, 0n, 0n, 3n], __th_13);
    const __th_15 = cons([sym("cbz"), 9n, ".Lr5a_jd_rb"], __th_14);
    const __th_16 = cons([sym("cmp-i"), 9n, 11n], __th_15);
    const __th_17 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_16);
    const __th_18 = cons([sym("ubfm"), 6n, 0n, 4n, 7n], __th_17);
    const __th_19 = cons([sym("add-r"), 16n, 16n, 6n], __th_18);
    const __th_20 = cons([sym("cmp-i"), 16n, 64n], __th_19);
    return cons([sym("bcond"), "hs", ".Lr5a_jd_rb"], __th_20);
  })();
  const a7 = xaR5aJdecRefill(".Lr5a_ja2", a6u);
  const __th_1 = a7;
  const __th_2 = cons([sym("cmp-r"), 9n, 25n], __th_1);
  const __th_3 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_2);
  const __th_4 = cons([sym("movz"), 1n, 64n, 0n], __th_3);
  const __th_5 = cons([sym("sub-r"), 1n, 1n, 9n], __th_4);
  const __th_6 = cons([sym("lsrv"), 0n, 24n, 1n], __th_5);
  const __th_7 = cons([sym("cmp-i"), 24n, 0n], __th_6);
  const __th_8 = cons([sym("bcond"), "lt", ".Lr5a_jda_p"], __th_7);
  const __th_9 = cons(xaR5aR3(2854223872n, 2n, 31n, 24n), __th_8);
  const __th_10 = cons([sym("lsrv"), 2n, 2n, 1n], __th_9);
  const __th_11 = cons([sym("sub-r"), 0n, 31n, 2n], __th_10);
  const __th_12 = cons([sym("lbl"), ".Lr5a_jda_p"], __th_11);
  const __th_13 = cons([sym("lslv"), 24n, 24n, 9n], __th_12);
  const __th_14 = cons([sym("sub-r"), 25n, 25n, 9n], __th_13);
  const __th_15 = cons([sym("lbl"), ".Lr5a_jda_st"], __th_14);
  const __th_16 = cons([sym("ldr-rw"), 2n, 15n, 16n, 1n], __th_15);
  const __th_17 = cons([sym("ubfm"), 6n, 2n, 0n, 15n], __th_16);
  const __th_18 = cons([sym("sbfm"), 2n, 2n, 16n, 31n], __th_17);
  const __th_19 = cons([sym("mul"), 0n, 0n, 2n], __th_18);
  const __th_20 = cons([sym("add-i"), 11n, 0n, 1024n], __th_19);
  const __th_21 = cons([sym("cmp-i"), 11n, 2047n], __th_20);
  const __th_22 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_21);
  const __th_23 = cons([sym("add-i"), 11n, 31n, 256n], __th_22);
  const __th_24 = cons([sym("add-r-lsl"), 11n, 11n, 6n, 1n], __th_23);
  const __th_25 = cons([sym("str-w"), 0n, 11n, 0n], __th_24);
  const __th_26 = cons([sym("movz"), 17n, 1n, 0n], __th_25);
  const __th_27 = cons([sym("add-i"), 16n, 16n, 1n], __th_26);
  const __th_28 = cons([sym("b"), ".Lr5a_jda_lp"], __th_27);
  return cons([sym("lbl"), ".Lr5a_jda_end"], __th_28);
}

/**
 * Emit AArch64 NEON `flt 15 bpp=2` (Baseline 4:2:0 JPEG MCU-row decoder: fused Huffman + DC-only + NEON 8x8 IDCT!).
 * Entry: x1=dp, x2=rp, x3=pp(tab 19456B), x4=st_off, x15=fbm>>12 (bits 4..27=pw, bits 28..51=nmcu).
 */
// local
function xaR5aJdecRowOnto(acc: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("lbl"), ".Lr5a_jdec_row"], __th_1);
    const __th_3 = cons([sym("sub-i"), 31n, 31n, 768n], __th_2);
    const __th_4 = cons([sym("str-x"), 19n, 31n, 680n], __th_3);
    const __th_5 = cons([sym("str-x"), 20n, 31n, 688n], __th_4);
    const __th_6 = cons([sym("str-x"), 21n, 31n, 696n], __th_5);
    const __th_7 = cons([sym("str-x"), 22n, 31n, 704n], __th_6);
    const __th_8 = cons([sym("str-x"), 23n, 31n, 712n], __th_7);
    const __th_9 = cons([sym("str-x"), 24n, 31n, 720n], __th_8);
    const __th_10 = cons([sym("str-x"), 25n, 31n, 728n], __th_9);
    const __th_11 = cons([sym("str-x"), 26n, 31n, 736n], __th_10);
    const __th_12 = cons([sym("mov-rr"), 19n, 1n], __th_11);
    const __th_13 = cons([sym("mov-rr"), 20n, 2n], __th_12);
    const __th_14 = cons([sym("mov-rr"), 21n, 3n], __th_13);
    const __th_15 = cons([sym("ubfm"), 0n, 15n, 4n, 27n], __th_14);
    const __th_16 = cons([sym("str-x"), 0n, 31n, 512n], __th_15);
    const __th_17 = cons([sym("ubfm"), 0n, 15n, 28n, 51n], __th_16);
    const __th_18 = cons([sym("str-x"), 0n, 31n, 520n], __th_17);
    const __th_19 = cons([sym("add-r"), 8n, 19n, 4n], __th_18);
    const __th_20 = cons([sym("str-x"), 8n, 31n, 528n], __th_19);
    const __th_21 = cons([sym("ldr-x"), 22n, 8n, 0n], __th_20);
    const __th_22 = cons([sym("add-r"), 22n, 20n, 22n], __th_21);
    const __th_23 = cons([sym("ldr-x"), 24n, 8n, 8n], __th_22);
    const __th_24 = cons([sym("ldr-x"), 25n, 8n, 16n], __th_23);
    const __th_25 = cons([sym("cbnz"), 25n, ".Lr5a_jdi_sh"], __th_24);
    const __th_26 = cons([sym("movz"), 24n, 0n, 0n], __th_25);
    const __th_27 = cons([sym("b"), ".Lr5a_jdi_dn"], __th_26);
    const __th_28 = cons([sym("lbl"), ".Lr5a_jdi_sh"], __th_27);
    const __th_29 = cons([sym("movz"), 1n, 64n, 0n], __th_28);
    const __th_30 = cons([sym("sub-r"), 1n, 1n, 25n], __th_29);
    const __th_31 = cons([sym("lslv"), 24n, 24n, 1n], __th_30);
    const __th_32 = cons([sym("lbl"), ".Lr5a_jdi_dn"], __th_31);
    const __th_33 = cons([sym("ldr-x"), 0n, 8n, 24n], __th_32);
    const __th_34 = cons([sym("str-x"), 0n, 31n, 592n], __th_33);
    const __th_35 = cons([sym("ldr-x"), 0n, 8n, 32n], __th_34);
    const __th_36 = cons([sym("str-x"), 0n, 31n, 600n], __th_35);
    const __th_37 = cons([sym("ldr-x"), 0n, 8n, 40n], __th_36);
    const __th_38 = cons([sym("str-x"), 0n, 31n, 608n], __th_37);
    const __th_39 = cons([sym("ldr-x"), 0n, 8n, 56n], __th_38);
    const __th_40 = cons([sym("add-r"), 0n, 20n, 0n], __th_39);
    const __th_41 = cons([sym("str-x"), 0n, 31n, 536n], __th_40);
    const __th_42 = cons([sym("sub-i"), 23n, 0n, 4n], __th_41);
    const __th_43 = cons([sym("movz"), 26n, 0n, 0n], __th_42);
    const __th_44 = cons([sym("lbl"), ".Lr5a_jdm_lp"], __th_43);
    const __th_45 = cons([sym("ldr-x"), 1n, 31n, 520n], __th_44);
    const __th_46 = cons([sym("cmp-r"), 26n, 1n], __th_45);
    const __th_47 = cons([sym("bcond"), "hs", ".Lr5a_jd_ok"], __th_46);
    const __th_48 = cons([sym("str-x"), 22n, 31n, 544n], __th_47);
    const __th_49 = cons([sym("str-x"), 24n, 31n, 552n], __th_48);
    const __th_50 = cons([sym("str-x"), 25n, 31n, 560n], __th_49);
    const __th_51 = cons([sym("ldr-x"), 0n, 31n, 592n], __th_50);
    const __th_52 = cons([sym("str-x"), 0n, 31n, 568n], __th_51);
    const __th_53 = cons([sym("ldr-x"), 0n, 31n, 600n], __th_52);
    const __th_54 = cons([sym("str-x"), 0n, 31n, 576n], __th_53);
    const __th_55 = cons([sym("ldr-x"), 0n, 31n, 608n], __th_54);
    const __th_56 = cons([sym("str-x"), 0n, 31n, 584n], __th_55);
    const __th_57 = cons([sym("movz"), 0n, 0n, 0n], __th_56);
    const __th_58 = cons([sym("str-x"), 0n, 31n, 616n], __th_57);
    const __th_59 = cons([sym("lbl"), ".Lr5a_jdb_lp"], __th_58);
    const __th_60 = cons([sym("ldr-x"), 1n, 31n, 512n], __th_59);
    const __th_61 = cons([sym("ldr-x"), 7n, 31n, 616n], __th_60);
    const __th_62 = cons([sym("cmp-i"), 7n, 4n], __th_61);
    const __th_63 = cons([sym("bcond"), "hs", ".Lr5a_jdb_c"], __th_62);
    const __th_64 = cons([sym("add-r-lsl"), 6n, 19n, 26n, 4n], __th_63);
    const __th_65 = cons([sym("ubfm"), 2n, 7n, 0n, 0n], __th_64);
    const __th_66 = cons([sym("add-r-lsl"), 6n, 6n, 2n, 3n], __th_65);
    const __th_67 = cons([sym("cmp-i"), 7n, 2n], __th_66);
    const __th_68 = cons([sym("bcond"), "lo", ".Lr5a_jdb_y0"], __th_67);
    const __th_69 = cons([sym("add-r-lsl"), 6n, 6n, 1n, 3n], __th_68);
    const __th_70 = cons([sym("lbl"), ".Lr5a_jdb_y0"], __th_69);
    const __th_71 = cons([sym("str-x"), 6n, 31n, 632n], __th_70);
    const __th_72 = cons([sym("str-x"), 1n, 31n, 640n], __th_71);
    const __th_73 = cons([sym("movz"), 2n, 0n, 0n], __th_72);
    const __th_74 = cons([sym("str-x"), 2n, 31n, 624n], __th_73);
    const __th_75 = cons([sym("add-i12"), 2n, 21n, 4n], __th_74);
    const __th_76 = cons([sym("str-x"), 2n, 31n, 648n], __th_75);
    const __th_77 = cons([sym("str-x"), 21n, 31n, 656n], __th_76);
    const __th_78 = cons([sym("add-i12"), 2n, 21n, 4n], __th_77);
    const __th_79 = cons([sym("add-i"), 2n, 2n, 512n], __th_78);
    const __th_80 = cons([sym("str-x"), 2n, 31n, 664n], __th_79);
    const __th_81 = cons([sym("b"), ".Lr5a_jdb_go"], __th_80);
    const __th_82 = cons([sym("lbl"), ".Lr5a_jdb_c"], __th_81);
    const __th_83 = cons([sym("add-r-lsl"), 6n, 19n, 26n, 3n], __th_82);
    const __th_84 = cons([sym("add-r-lsl"), 6n, 6n, 1n, 4n], __th_83);
    const __th_85 = cons([sym("cmp-i"), 7n, 4n], __th_84);
    const __th_86 = cons([sym("bcond"), "eq", ".Lr5a_jdb_cb"], __th_85);
    const __th_87 = cons([sym("add-r-lsl"), 6n, 6n, 1n, 2n], __th_86);
    const __th_88 = cons([sym("lbl"), ".Lr5a_jdb_cb"], __th_87);
    const __th_89 = cons([sym("ubfm"), 1n, 1n, 1n, 63n], __th_88);
    const __th_90 = cons([sym("str-x"), 6n, 31n, 632n], __th_89);
    const __th_91 = cons([sym("str-x"), 1n, 31n, 640n], __th_90);
    const __th_92 = cons([sym("sub-i"), 7n, 7n, 3n], __th_91);
    const __th_93 = cons([sym("str-x"), 7n, 31n, 624n], __th_92);
    const __th_94 = cons([sym("add-i12"), 2n, 21n, 4n], __th_93);
    const __th_95 = cons([sym("add-i"), 2n, 2n, 256n], __th_94);
    const __th_96 = cons([sym("str-x"), 2n, 31n, 648n], __th_95);
    const __th_97 = cons([sym("add-i12"), 2n, 21n, 2n], __th_96);
    const __th_98 = cons([sym("str-x"), 2n, 31n, 656n], __th_97);
    const __th_99 = cons([sym("add-i12"), 2n, 21n, 4n], __th_98);
    const __th_100 = cons([sym("add-i"), 2n, 2n, 1536n], __th_99);
    const __th_101 = cons([sym("str-x"), 2n, 31n, 664n], __th_100);
    return cons([sym("lbl"), ".Lr5a_jdb_go"], __th_101);
  })();
  const a1 = xaR5aJdecHuff(a0);
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("cbnz"), 17n, ".Lr5a_jdi_fl"], __th_1);
    const __th_3 = cons([sym("ldr-x"), 0n, 31n, 672n], __th_2);
    const __th_4 = cons([sym("add-i"), 0n, 0n, 4n], __th_3);
    const __th_5 = cons([sym("sbfm"), 0n, 0n, 3n, 63n], __th_4);
    const __th_6 = cons([sym("add-i"), 0n, 0n, 128n], __th_5);
    const __th_7 = cons([sym("cmp-i"), 0n, 0n], __th_6);
    const __th_8 = cons([sym("bcond"), "ge", ".Lr5a_jdc_lo"], __th_7);
    const __th_9 = cons([sym("movz"), 0n, 0n, 0n], __th_8);
    const __th_10 = cons([sym("lbl"), ".Lr5a_jdc_lo"], __th_9);
    const __th_11 = cons([sym("cmp-i"), 0n, 255n], __th_10);
    const __th_12 = cons([sym("bcond"), "le", ".Lr5a_jdc_hi"], __th_11);
    const __th_13 = cons([sym("movz"), 0n, 255n, 0n], __th_12);
    const __th_14 = cons([sym("lbl"), ".Lr5a_jdc_hi"], __th_13);
    const __th_15 = cons(xaR5aR2(1308691456n, 0n, 0n), __th_14);
    const __th_16 = cons([sym("ldr-x"), 6n, 31n, 632n], __th_15);
    const __th_17 = cons([sym("ldr-x"), 1n, 31n, 640n], __th_16);
    const __th_18 = cons([sym("movz"), 7n, 8n, 0n], __th_17);
    const __th_19 = cons([sym("lbl"), ".Lr5a_jdc_st"], __th_18);
    const __th_20 = cons([sym("str-d"), 0n, 6n, 0n], __th_19);
    const __th_21 = cons([sym("add-r"), 6n, 6n, 1n], __th_20);
    const __th_22 = cons([sym("sub-i"), 7n, 7n, 1n], __th_21);
    const __th_23 = cons([sym("cbnz"), 7n, ".Lr5a_jdc_st"], __th_22);
    const __th_24 = cons([sym("b"), ".Lr5a_jdb_nx"], __th_23);
    return cons([sym("lbl"), ".Lr5a_jdi_fl"], __th_24);
  })();
  const a3 = xaR5aIdctPassOnto(a2, ".Lr5a_jip1", 256n, 0n, 1024n, 11n);
  const a4 = (() => {
    const __th_1 = a3;
    const __th_2 = cons([sym("movz"), 6n, 0n, 0n], __th_1);
    const __th_3 = cons([sym("lbl"), ".Lr5a_jitr"], __th_2);
    const __th_4 = cons([sym("ubfm"), 7n, 6n, 3n, 5n], __th_3);
    const __th_5 = cons([sym("ubfm"), 8n, 6n, 0n, 2n], __th_4);
    const __th_6 = cons([sym("add-i"), 10n, 31n, 0n], __th_5);
    const __th_7 = cons([sym("add-r-lsl"), 10n, 10n, 6n, 2n], __th_6);
    const __th_8 = cons([sym("ldr-w"), 11n, 10n, 0n], __th_7);
    const __th_9 = cons([sym("add-r-lsl"), 12n, 7n, 8n, 3n], __th_8);
    const __th_10 = cons([sym("add-i"), 10n, 31n, 256n], __th_9);
    const __th_11 = cons([sym("add-r-lsl"), 10n, 10n, 12n, 2n], __th_10);
    const __th_12 = cons([sym("str-w"), 11n, 10n, 0n], __th_11);
    const __th_13 = cons([sym("add-i"), 6n, 6n, 1n], __th_12);
    const __th_14 = cons([sym("cmp-i"), 6n, 64n], __th_13);
    return cons([sym("bcond"), "lo", ".Lr5a_jitr"], __th_14);
  })();
  const a5 = xaR5aIdctPassOnto(a4, ".Lr5a_jip2", 256n, 0n, 131072n, 18n);
  const __th_1 = a5;
  const __th_2 = cons([sym("ldr-x"), 0n, 31n, 632n], __th_1);
  const __th_3 = cons([sym("ldr-x"), 1n, 31n, 640n], __th_2);
  const __th_4 = cons([sym("movz"), 6n, 0n, 0n], __th_3);
  const __th_5 = cons([sym("lbl"), ".Lr5a_jist"], __th_4);
  const __th_6 = cons([sym("movz"), 7n, 0n, 0n], __th_5);
  const __th_7 = cons([sym("lbl"), ".Lr5a_jisc"], __th_6);
  const __th_8 = cons([sym("add-r-lsl"), 8n, 6n, 7n, 3n], __th_7);
  const __th_9 = cons([sym("add-i"), 9n, 31n, 0n], __th_8);
  const __th_10 = cons([sym("add-r-lsl"), 9n, 9n, 8n, 2n], __th_9);
  const __th_11 = cons([sym("ldr-w"), 10n, 9n, 0n], __th_10);
  const __th_12 = cons([sym("sbfm"), 10n, 10n, 0n, 31n], __th_11);
  const __th_13 = cons([sym("add-i"), 10n, 10n, 128n], __th_12);
  const __th_14 = cons([sym("cmp-i"), 10n, 0n], __th_13);
  const __th_15 = cons([sym("bcond"), "ge", ".Lr5a_jihi"], __th_14);
  const __th_16 = cons([sym("movz"), 10n, 0n, 0n], __th_15);
  const __th_17 = cons([sym("lbl"), ".Lr5a_jihi"], __th_16);
  const __th_18 = cons([sym("cmp-i"), 10n, 255n], __th_17);
  const __th_19 = cons([sym("bcond"), "le", ".Lr5a_jiok"], __th_18);
  const __th_20 = cons([sym("movz"), 10n, 255n, 0n], __th_19);
  const __th_21 = cons([sym("lbl"), ".Lr5a_jiok"], __th_20);
  const __th_22 = cons([sym("str-rb"), 10n, 0n, 7n, 0n], __th_21);
  const __th_23 = cons([sym("add-i"), 7n, 7n, 1n], __th_22);
  const __th_24 = cons([sym("cmp-i"), 7n, 8n], __th_23);
  const __th_25 = cons([sym("bcond"), "lo", ".Lr5a_jisc"], __th_24);
  const __th_26 = cons([sym("add-r"), 0n, 0n, 1n], __th_25);
  const __th_27 = cons([sym("add-i"), 6n, 6n, 1n], __th_26);
  const __th_28 = cons([sym("cmp-i"), 6n, 8n], __th_27);
  const __th_29 = cons([sym("bcond"), "lo", ".Lr5a_jist"], __th_28);
  const __th_30 = cons([sym("lbl"), ".Lr5a_jdb_nx"], __th_29);
  const __th_31 = cons([sym("ldr-x"), 7n, 31n, 616n], __th_30);
  const __th_32 = cons([sym("add-i"), 7n, 7n, 1n], __th_31);
  const __th_33 = cons([sym("str-x"), 7n, 31n, 616n], __th_32);
  const __th_34 = cons([sym("cmp-i"), 7n, 6n], __th_33);
  const __th_35 = cons([sym("bcond"), "lo", ".Lr5a_jdb_lp"], __th_34);
  const __th_36 = cons([sym("add-i"), 26n, 26n, 1n], __th_35);
  const __th_37 = cons([sym("b"), ".Lr5a_jdm_lp"], __th_36);
  const __th_38 = cons([sym("lbl"), ".Lr5a_jd_rb"], __th_37);
  const __th_39 = cons([sym("ldr-x"), 22n, 31n, 544n], __th_38);
  const __th_40 = cons([sym("ldr-x"), 24n, 31n, 552n], __th_39);
  const __th_41 = cons([sym("ldr-x"), 25n, 31n, 560n], __th_40);
  const __th_42 = cons([sym("ldr-x"), 0n, 31n, 568n], __th_41);
  const __th_43 = cons([sym("str-x"), 0n, 31n, 592n], __th_42);
  const __th_44 = cons([sym("ldr-x"), 0n, 31n, 576n], __th_43);
  const __th_45 = cons([sym("str-x"), 0n, 31n, 600n], __th_44);
  const __th_46 = cons([sym("ldr-x"), 0n, 31n, 584n], __th_45);
  const __th_47 = cons([sym("str-x"), 0n, 31n, 608n], __th_46);
  const __th_48 = cons([sym("movz"), 7n, 1n, 0n], __th_47);
  const __th_49 = cons([sym("b"), ".Lr5a_jd_fn"], __th_48);
  const __th_50 = cons([sym("lbl"), ".Lr5a_jd_ok"], __th_49);
  const __th_51 = cons([sym("movz"), 7n, 0n, 0n], __th_50);
  const __th_52 = cons([sym("lbl"), ".Lr5a_jd_fn"], __th_51);
  const __th_53 = cons([sym("cbnz"), 25n, ".Lr5a_jdo_sh"], __th_52);
  const __th_54 = cons([sym("movz"), 24n, 0n, 0n], __th_53);
  const __th_55 = cons([sym("b"), ".Lr5a_jdo_dn"], __th_54);
  const __th_56 = cons([sym("lbl"), ".Lr5a_jdo_sh"], __th_55);
  const __th_57 = cons([sym("movz"), 1n, 64n, 0n], __th_56);
  const __th_58 = cons([sym("sub-r"), 1n, 1n, 25n], __th_57);
  const __th_59 = cons([sym("lsrv"), 24n, 24n, 1n], __th_58);
  const __th_60 = cons([sym("lbl"), ".Lr5a_jdo_dn"], __th_59);
  const __th_61 = cons([sym("ldr-x"), 8n, 31n, 528n], __th_60);
  const __th_62 = cons([sym("sub-r"), 22n, 22n, 20n], __th_61);
  const __th_63 = cons([sym("str-x"), 22n, 8n, 0n], __th_62);
  const __th_64 = cons([sym("str-x"), 24n, 8n, 8n], __th_63);
  const __th_65 = cons([sym("str-x"), 25n, 8n, 16n], __th_64);
  const __th_66 = cons([sym("ldr-x"), 0n, 31n, 592n], __th_65);
  const __th_67 = cons([sym("str-x"), 0n, 8n, 24n], __th_66);
  const __th_68 = cons([sym("ldr-x"), 0n, 31n, 600n], __th_67);
  const __th_69 = cons([sym("str-x"), 0n, 8n, 32n], __th_68);
  const __th_70 = cons([sym("ldr-x"), 0n, 31n, 608n], __th_69);
  const __th_71 = cons([sym("str-x"), 0n, 8n, 40n], __th_70);
  const __th_72 = cons([sym("str-x"), 26n, 8n, 48n], __th_71);
  const __th_73 = cons([sym("str-x"), 7n, 8n, 56n], __th_72);
  const __th_74 = cons([sym("ldr-x"), 19n, 31n, 680n], __th_73);
  const __th_75 = cons([sym("ldr-x"), 20n, 31n, 688n], __th_74);
  const __th_76 = cons([sym("ldr-x"), 21n, 31n, 696n], __th_75);
  const __th_77 = cons([sym("ldr-x"), 22n, 31n, 704n], __th_76);
  const __th_78 = cons([sym("ldr-x"), 23n, 31n, 712n], __th_77);
  const __th_79 = cons([sym("ldr-x"), 24n, 31n, 720n], __th_78);
  const __th_80 = cons([sym("ldr-x"), 25n, 31n, 728n], __th_79);
  const __th_81 = cons([sym("ldr-x"), 26n, 31n, 736n], __th_80);
  const __th_82 = cons([sym("add-i"), 31n, 31n, 768n], __th_81);
  const __th_83 = cons([sym("movz"), 0n, 1n, 0n], __th_82);
  return cons([sym("b"), ".Lr5a_jd_r"], __th_83);
}

/**
 * Emit AArch64 64-bit JPEG Huffman bit-packer `put64` (x0=bits, x1=nbits 1..27 -> x24=bb, x25=bc, x22=out_ptr).
 * Uses SWAR 8-byte zero-0xFF fast path (`rev x0, x24` + 1x `str-x`), falling back to byte-stuffing on any 0xFF!
 */
// local
function xaR5aJencPut64(pfx: unknown, acc: unknown): unknown {
  const lfl = (pfx + "_fl");
  const lnf = (pfx + "_nf");
  const lsl = (pfx + "_sl");
  const llp = (pfx + "_lp");
  const lff = (pfx + "_ff");
  const __th_1 = acc;
  const __th_2 = cons([sym("add-r"), 2n, 25n, 1n], __th_1);
  const __th_3 = cons([sym("cmp-i"), 2n, 64n], __th_2);
  const __th_4 = cons([sym("bcond"), "hs", lfl], __th_3);
  const __th_5 = cons([sym("lslv"), 24n, 24n, 1n], __th_4);
  const __th_6 = cons([sym("orr-r"), 24n, 24n, 0n], __th_5);
  const __th_7 = cons([sym("mov-rr"), 25n, 2n], __th_6);
  const __th_8 = cons([sym("b"), lnf], __th_7);
  const __th_9 = cons([sym("lbl"), lfl], __th_8);
  const __th_10 = cons([sym("sub-i"), 2n, 2n, 64n], __th_9);
  const __th_11 = cons([sym("movz"), 6n, 64n, 0n], __th_10);
  const __th_12 = cons([sym("sub-r"), 6n, 6n, 25n], __th_11);
  const __th_13 = cons([sym("lslv"), 24n, 24n, 6n], __th_12);
  const __th_14 = cons([sym("lsrv"), 6n, 0n, 2n], __th_13);
  const __th_15 = cons([sym("orr-r"), 24n, 24n, 6n], __th_14);
  const __th_16 = cons([sym("raw-u32"), 3670019840n], __th_15);
  const __th_17 = cons([sym("movz"), 6n, 65535n, 0n], __th_16);
  const __th_18 = cons([sym("movk"), 6n, 65535n, 1n], __th_17);
  const __th_19 = cons([sym("movk"), 6n, 65535n, 2n], __th_18);
  const __th_20 = cons([sym("movk"), 6n, 65535n, 3n], __th_19);
  const __th_21 = cons([sym("eor-r"), 6n, 0n, 6n], __th_20);
  const __th_22 = cons([sym("movz"), 7n, 257n, 0n], __th_21);
  const __th_23 = cons([sym("movk"), 7n, 257n, 1n], __th_22);
  const __th_24 = cons([sym("movk"), 7n, 257n, 2n], __th_23);
  const __th_25 = cons([sym("movk"), 7n, 257n, 3n], __th_24);
  const __th_26 = cons([sym("sub-r"), 6n, 6n, 7n], __th_25);
  const __th_27 = cons([sym("and-r"), 6n, 6n, 0n], __th_26);
  const __th_28 = cons([sym("movz"), 7n, 32896n, 0n], __th_27);
  const __th_29 = cons([sym("movk"), 7n, 32896n, 1n], __th_28);
  const __th_30 = cons([sym("movk"), 7n, 32896n, 2n], __th_29);
  const __th_31 = cons([sym("movk"), 7n, 32896n, 3n], __th_30);
  const __th_32 = cons([sym("and-r"), 6n, 6n, 7n], __th_31);
  const __th_33 = cons([sym("cbnz"), 6n, lsl], __th_32);
  const __th_34 = cons([sym("str-x"), 0n, 22n, 0n], __th_33);
  const __th_35 = cons([sym("add-i"), 22n, 22n, 8n], __th_34);
  const __th_36 = cons([sym("b"), lff], __th_35);
  const __th_37 = cons([sym("lbl"), lsl], __th_36);
  const __th_38 = cons([sym("movz"), 6n, 8n, 0n], __th_37);
  const __th_39 = cons([sym("lbl"), llp], __th_38);
  const __th_40 = cons([sym("ubfm"), 7n, 0n, 0n, 7n], __th_39);
  const __th_41 = cons([sym("str-b"), 7n, 22n, 0n], __th_40);
  const __th_42 = cons([sym("add-i"), 22n, 22n, 1n], __th_41);
  const __th_43 = cons([sym("cmp-i"), 7n, 255n], __th_42);
  const __th_44 = cons([sym("bcond"), "ne", (pfx + "_n0")], __th_43);
  const __th_45 = cons([sym("str-b"), 31n, 22n, 0n], __th_44);
  const __th_46 = cons([sym("add-i"), 22n, 22n, 1n], __th_45);
  const __th_47 = cons([sym("lbl"), (pfx + "_n0")], __th_46);
  const __th_48 = cons([sym("ubfm"), 0n, 0n, 8n, 63n], __th_47);
  const __th_49 = cons([sym("sub-i"), 6n, 6n, 1n], __th_48);
  const __th_50 = cons([sym("cbnz"), 6n, llp], __th_49);
  const __th_51 = cons([sym("lbl"), lff], __th_50);
  const __th_52 = cons([sym("mov-rr"), 25n, 2n], __th_51);
  const __th_53 = cons([sym("cbz"), 2n, (pfx + "_zr")], __th_52);
  const __th_54 = cons([sym("movz"), 6n, 64n, 0n], __th_53);
  const __th_55 = cons([sym("sub-r"), 6n, 6n, 2n], __th_54);
  const __th_56 = cons([sym("lslv"), 24n, 15n, 6n], __th_55);
  const __th_57 = cons([sym("lsrv"), 24n, 24n, 6n], __th_56);
  const __th_58 = cons([sym("b"), lnf], __th_57);
  const __th_59 = cons([sym("lbl"), (pfx + "_zr")], __th_58);
  const __th_60 = cons([sym("movz"), 24n, 0n, 0n], __th_59);
  return cons([sym("lbl"), lnf], __th_60);
}

/**
 * Emit AArch64 NEON 16x16 RGB24 -> Y420 into [sp+640..1023] (Y 256B + Cb 64B + Cr 64B) using ld3.16b!
 * Reads from [x20 + x26*48], row stride [sp+1032]. Exact BT.601 + alternating +1/+2 2x2 chroma bias!
 */
// local
function xaR5aJencRgb16(acc: unknown): unknown {
  const ycc4 = ((a, isHi) => {
    const uop = (al_truthy(isHi) ? 1863361536n : 789619712n);
    const nop = (al_truthy(isHi) ? 1314998272n : 241256448n);
    const __th_1 = a;
    const __th_2 = cons(xaR5aR2(uop, 16n, 3n), __th_1);
    const __th_3 = cons(xaR5aR2(uop, 17n, 4n), __th_2);
    const __th_4 = cons(xaR5aR2(uop, 18n, 5n), __th_3);
    const __th_5 = cons([sym("v-mov"), 19n, 24n], __th_4);
    const __th_6 = cons(xaR5aR3(1319146496n, 19n, 16n, 20n), __th_5);
    const __th_7 = cons(xaR5aR3(1319146496n, 19n, 17n, 21n), __th_6);
    const __th_8 = cons(xaR5aR3(1319146496n, 19n, 18n, 22n), __th_7);
    const __th_9 = cons(xaR5aR2(1328546816n, 19n, 19n), __th_8);
    const __th_10 = cons(xaR5aR2(nop, 28n, 19n), __th_9);
    const __th_11 = cons([sym("v-mov"), 19n, 25n], __th_10);
    const __th_12 = cons(xaR5aR3(1319146496n, 19n, 16n, 26n), __th_11);
    const __th_13 = cons(xaR5aR3(1319146496n, 19n, 17n, 27n), __th_12);
    const __th_14 = cons(xaR5aR3(1319146496n, 19n, 18n, 24n), __th_13);
    const __th_15 = cons(xaR5aR2(1328546816n, 19n, 19n), __th_14);
    const __th_16 = cons(xaR5aR2(nop, 29n, 19n), __th_15);
    const __th_17 = cons([sym("v-mov"), 19n, 25n], __th_16);
    const __th_18 = cons(xaR5aR3(1319146496n, 19n, 16n, 24n), __th_17);
    const __th_19 = cons(xaR5aR3(1319146496n, 19n, 17n, 23n), __th_18);
    const __th_20 = cons(xaR5aR3(1319146496n, 19n, 18n, 31n), __th_19);
    const __th_21 = cons(xaR5aR2(1328546816n, 19n, 19n), __th_20);
    return cons(xaR5aR2(nop, 30n, 19n), __th_21);
  });
  const row8 = ((isHi, crOff, a) => {
    const uop = (al_truthy(isHi) ? 1862837248n : 789095424n);
    const qop = (al_truthy(isHi) ? 1847666688n : 773924864n);
    const __th_1 = ycc4(ycc4((() => {
      const __th_1 = a;
      const __th_2 = cons(xaR5aR2(uop, 3n, 0n), __th_1);
      const __th_3 = cons(xaR5aR2(uop, 4n, 1n), __th_2);
      return cons(xaR5aR2(uop, 5n, 2n), __th_3);
    })(), null), true);
    const __th_2 = cons(xaR5aR2(qop, 6n, 28n), __th_1);
    const __th_3 = cons(xaR5aR2(qop, 7n, 29n), __th_2);
    const __th_4 = cons(xaR5aR2(773924864n, 3n, 30n), __th_3);
    return cons([sym("str-d"), 3n, 31n, (al_truthy(isHi) ? (crOff + 8n) : crOff)], __th_4);
  });
  const __th_1 = acc;
  const __th_2 = xaR5aDupS4Full(20n, 19595n, __th_1);
  const __th_3 = xaR5aDupS4Full(21n, 38470n, __th_2);
  const __th_4 = xaR5aDupS4Full(22n, 7471n, __th_3);
  const __th_5 = xaR5aDupS4Full(23n, -27439n, __th_4);
  const __th_6 = xaR5aDupS4Full(24n, 32768n, __th_5);
  const __th_7 = xaR5aDupS4Full(25n, 8421375n, __th_6);
  const __th_8 = xaR5aDupS4Full(26n, -11059n, __th_7);
  const __th_9 = xaR5aDupS4Full(27n, -21709n, __th_8);
  const __th_10 = xaR5aDupS4Full(31n, -5329n, __th_9);
  const __th_11 = cons([sym("add-r-lsl"), 6n, 26n, 26n, 1n], __th_10);
  const __th_12 = cons([sym("add-r-lsl"), 6n, 20n, 6n, 4n], __th_11);
  const __th_13 = cons([sym("ldr-x"), 8n, 31n, 1032n], __th_12);
  const __th_14 = cons([sym("add-i"), 9n, 31n, 640n], __th_13);
  const __th_15 = cons([sym("add-i"), 10n, 31n, 896n], __th_14);
  const __th_16 = cons([sym("add-i"), 11n, 31n, 960n], __th_15);
  const __th_17 = cons([sym("movz"), 12n, 8n, 0n], __th_16);
  const __th_18 = cons([sym("lbl"), ".Lr5a_r16lp"], __th_17);
  const __th_19 = cons([sym("raw-u32"), 1279279296n], __th_18);
  const __th_20 = row8(null, 16n, __th_19);
  const __th_21 = row8(true, 16n, __th_20);
  const __th_22 = cons([sym("str-q"), 6n, 9n, 0n], __th_21);
  const __th_23 = cons([sym("str-q"), 7n, 31n, 0n], __th_22);
  const __th_24 = cons([sym("add-r"), 6n, 6n, 8n], __th_23);
  const __th_25 = cons([sym("raw-u32"), 1279279296n], __th_24);
  const __th_26 = row8(null, 48n, __th_25);
  const __th_27 = row8(true, 48n, __th_26);
  const __th_28 = cons([sym("str-q"), 6n, 9n, 16n], __th_27);
  const __th_29 = cons([sym("str-q"), 7n, 31n, 32n], __th_28);
  const __th_30 = cons([sym("add-r"), 6n, 6n, 8n], __th_29);
  const __th_31 = cons([sym("add-i"), 9n, 9n, 32n], __th_30);
  const __th_32 = cons([sym("movz"), 13n, 0n, 0n], __th_31);
  const __th_33 = cons([sym("lbl"), ".Lr5a_r16c"], __th_32);
  const __th_34 = cons([sym("add-i"), 14n, 31n, 0n], __th_33);
  const __th_35 = cons([sym("add-r-lsl"), 14n, 14n, 13n, 1n], __th_34);
  const __th_36 = cons([sym("ldr-b"), 0n, 14n, 0n], __th_35);
  const __th_37 = cons([sym("ldr-b"), 1n, 14n, 1n], __th_36);
  const __th_38 = cons([sym("add-r"), 0n, 0n, 1n], __th_37);
  const __th_39 = cons([sym("ldr-b"), 1n, 14n, 32n], __th_38);
  const __th_40 = cons([sym("add-r"), 0n, 0n, 1n], __th_39);
  const __th_41 = cons([sym("ldr-b"), 1n, 14n, 33n], __th_40);
  const __th_42 = cons([sym("add-r"), 0n, 0n, 1n], __th_41);
  const __th_43 = cons([sym("ubfm"), 1n, 13n, 0n, 0n], __th_42);
  const __th_44 = cons([sym("add-i"), 1n, 1n, 1n], __th_43);
  const __th_45 = cons([sym("add-r"), 0n, 0n, 1n], __th_44);
  const __th_46 = cons([sym("ubfm"), 0n, 0n, 2n, 63n], __th_45);
  const __th_47 = cons([sym("str-rb"), 0n, 10n, 13n, 0n], __th_46);
  const __th_48 = cons([sym("ldr-b"), 0n, 14n, 16n], __th_47);
  const __th_49 = cons([sym("ldr-b"), 1n, 14n, 17n], __th_48);
  const __th_50 = cons([sym("add-r"), 0n, 0n, 1n], __th_49);
  const __th_51 = cons([sym("ldr-b"), 1n, 14n, 48n], __th_50);
  const __th_52 = cons([sym("add-r"), 0n, 0n, 1n], __th_51);
  const __th_53 = cons([sym("ldr-b"), 1n, 14n, 49n], __th_52);
  const __th_54 = cons([sym("add-r"), 0n, 0n, 1n], __th_53);
  const __th_55 = cons([sym("ubfm"), 1n, 13n, 0n, 0n], __th_54);
  const __th_56 = cons([sym("add-i"), 1n, 1n, 1n], __th_55);
  const __th_57 = cons([sym("add-r"), 0n, 0n, 1n], __th_56);
  const __th_58 = cons([sym("ubfm"), 0n, 0n, 2n, 63n], __th_57);
  const __th_59 = cons([sym("str-rb"), 0n, 11n, 13n, 0n], __th_58);
  const __th_60 = cons([sym("add-i"), 13n, 13n, 1n], __th_59);
  const __th_61 = cons([sym("cmp-i"), 13n, 8n], __th_60);
  const __th_62 = cons([sym("bcond"), "lo", ".Lr5a_r16c"], __th_61);
  const __th_63 = cons([sym("add-i"), 10n, 10n, 8n], __th_62);
  const __th_64 = cons([sym("add-i"), 11n, 11n, 8n], __th_63);
  const __th_65 = cons([sym("sub-i"), 12n, 12n, 1n], __th_64);
  return cons([sym("cbnz"), 12n, ".Lr5a_r16lp"], __th_65);
}

/** Emit direct DC+AC Huffman encoding from zigzag s16[64] at [sp+512..639] + 64-bit nz_mask in x27. */
// local
function xaR5aJencHuff(acc: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("movz"), 0n, 0n, 0n], __th_1);
    const __th_3 = cons([sym("ubfm"), 11n, 27n, 0n, 0n], __th_2);
    const __th_4 = cons([sym("cbz"), 11n, ".Lr5a_je_dcz"], __th_3);
    const __th_5 = cons([sym("ldr-h"), 0n, 31n, 512n], __th_4);
    const __th_6 = cons([sym("sbfm"), 0n, 0n, 0n, 15n], __th_5);
    const __th_7 = cons([sym("lbl"), ".Lr5a_je_dcz"], __th_6);
    const __th_8 = cons([sym("ldr-x"), 7n, 31n, 1064n], __th_7);
    const __th_9 = cons([sym("add-i"), 11n, 31n, 1072n], __th_8);
    const __th_10 = cons([sym("add-r-lsl"), 11n, 11n, 7n, 3n], __th_9);
    const __th_11 = cons([sym("ldr-x"), 2n, 11n, 0n], __th_10);
    const __th_12 = cons([sym("str-x"), 0n, 11n, 0n], __th_11);
    const __th_13 = cons([sym("sub-r"), 0n, 0n, 2n], __th_12);
    const __th_14 = cons([sym("add-i"), 6n, 0n, 1023n], __th_13);
    const __th_15 = cons([sym("cmp-i"), 6n, 2046n], __th_14);
    const __th_16 = cons([sym("bcond"), "hi", ".Lr5a_je_dbig"], __th_15);
    const __th_17 = cons([sym("add-i12"), 11n, 21n, 1n], __th_16);
    const __th_18 = cons([sym("add-i"), 11n, 11n, 2052n], __th_17);
    const __th_19 = cons([sym("ldr-rw"), 2n, 11n, 6n, 1n], __th_18);
    const __th_20 = cons([sym("ubfm"), 1n, 2n, 16n, 31n], __th_19);
    const __th_21 = cons([sym("ubfm"), 2n, 2n, 0n, 15n], __th_20);
    const __th_22 = cons([sym("b"), ".Lr5a_je_dem"], __th_21);
    const __th_23 = cons([sym("lbl"), ".Lr5a_je_dbig"], __th_22);
    const __th_24 = cons([sym("add-i"), 6n, 0n, 2047n], __th_23);
    const __th_25 = cons([sym("cmp-i"), 6n, 4094n], __th_24);
    const __th_26 = cons([sym("bcond"), "hi", ".Lr5a_je_err"], __th_25);
    const __th_27 = cons([sym("movz"), 1n, 11n, 0n], __th_26);
    const __th_28 = cons([sym("sbfm"), 6n, 0n, 63n, 63n], __th_27);
    const __th_29 = cons([sym("add-r"), 2n, 0n, 6n], __th_28);
    const __th_30 = cons([sym("ubfm"), 2n, 2n, 0n, 10n], __th_29);
    const __th_31 = cons([sym("lbl"), ".Lr5a_je_dem"], __th_30);
    const __th_32 = cons([sym("movz"), 11n, 0n, 0n], __th_31);
    const __th_33 = cons([sym("cbz"), 7n, ".Lr5a_je_db0"], __th_32);
    const __th_34 = cons([sym("movz"), 11n, 16n, 0n], __th_33);
    const __th_35 = cons([sym("lbl"), ".Lr5a_je_db0"], __th_34);
    const __th_36 = cons([sym("add-r"), 11n, 11n, 1n], __th_35);
    const __th_37 = cons([sym("add-i"), 6n, 21n, 1792n], __th_36);
    const __th_38 = cons([sym("add-r-lsl"), 6n, 6n, 11n, 3n], __th_37);
    const __th_39 = cons([sym("ldr-w"), 0n, 6n, 0n], __th_38);
    const __th_40 = cons([sym("ldr-w"), 1n, 6n, 4n], __th_39);
    const __th_41 = cons([sym("orr-r"), 0n, 0n, 2n], __th_40);
    return cons([sym("mov-rr"), 15n, 0n], __th_41);
  })();
  const a1 = xaR5aJencPut64(".Lr5a_jedc", a0);
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("ldr-x"), 7n, 31n, 1064n], __th_1);
    const __th_3 = cons([sym("add-i12"), 10n, 21n, 3n], __th_2);
    const __th_4 = cons([sym("add-i"), 10n, 10n, 2048n], __th_3);
    const __th_5 = cons([sym("cbz"), 7n, ".Lr5a_je_ab0"], __th_4);
    const __th_6 = cons([sym("add-i"), 10n, 10n, 2048n], __th_5);
    const __th_7 = cons([sym("lbl"), ".Lr5a_je_ab0"], __th_6);
    const __th_8 = cons([sym("add-i12"), 12n, 21n, 2n], __th_7);
    const __th_9 = cons([sym("add-i"), 12n, 12n, 2048n], __th_8);
    const __th_10 = cons([sym("ubfm"), 27n, 27n, 1n, 63n], __th_9);
    const __th_11 = cons([sym("movz"), 13n, 0n, 0n], __th_10);
    const __th_12 = cons([sym("cbz"), 27n, ".Lr5a_je_aend"], __th_11);
    const __th_13 = cons([sym("lbl"), ".Lr5a_je_alp"], __th_12);
    const __th_14 = cons([sym("raw-u32"), 3670016872n], __th_13);
    const __th_15 = cons([sym("raw-u32"), 3670020360n], __th_14);
    const __th_16 = cons([sym("sub-i"), 11n, 27n, 1n], __th_15);
    const __th_17 = cons([sym("and-r"), 27n, 27n, 11n], __th_16);
    const __th_18 = cons([sym("sub-r"), 9n, 8n, 13n], __th_17);
    const __th_19 = cons([sym("add-i"), 13n, 8n, 1n], __th_18);
    const __th_20 = cons([sym("add-i"), 11n, 31n, 514n], __th_19);
    const __th_21 = cons([sym("add-r-lsl"), 11n, 11n, 8n, 1n], __th_20);
    const __th_22 = cons([sym("ldr-h"), 14n, 11n, 0n], __th_21);
    const __th_23 = cons([sym("sbfm"), 14n, 14n, 0n, 15n], __th_22);
    const __th_24 = cons([sym("lbl"), ".Lr5a_je_zrl"], __th_23);
    const __th_25 = cons([sym("cmp-i"), 9n, 16n], __th_24);
    const __th_26 = cons([sym("bcond"), "lo", ".Lr5a_je_asym"], __th_25);
    const __th_27 = cons([sym("sub-i"), 9n, 9n, 16n], __th_26);
    const __th_28 = cons([sym("ldr-w"), 0n, 10n, 1920n], __th_27);
    const __th_29 = cons([sym("ldr-w"), 1n, 10n, 1924n], __th_28);
    return cons([sym("mov-rr"), 15n, 0n], __th_29);
  })();
  const a3 = xaR5aJencPut64(".Lr5a_jezr", a2);
  const a4 = (() => {
    const __th_1 = a3;
    const __th_2 = cons([sym("b"), ".Lr5a_je_zrl"], __th_1);
    const __th_3 = cons([sym("lbl"), ".Lr5a_je_asym"], __th_2);
    const __th_4 = cons([sym("add-i"), 6n, 14n, 1023n], __th_3);
    const __th_5 = cons([sym("cmp-i"), 6n, 2046n], __th_4);
    const __th_6 = cons([sym("bcond"), "hi", ".Lr5a_je_err"], __th_5);
    const __th_7 = cons([sym("add-r-lsl"), 11n, 12n, 14n, 2n], __th_6);
    const __th_8 = cons([sym("ldr-w"), 2n, 11n, 0n], __th_7);
    const __th_9 = cons([sym("ubfm"), 1n, 2n, 16n, 31n], __th_8);
    const __th_10 = cons([sym("ubfm"), 2n, 2n, 0n, 15n], __th_9);
    const __th_11 = cons([sym("orr-r-lsl"), 11n, 1n, 9n, 4n], __th_10);
    const __th_12 = cons([sym("add-r-lsl"), 11n, 10n, 11n, 3n], __th_11);
    const __th_13 = cons([sym("ldr-w"), 0n, 11n, 0n], __th_12);
    const __th_14 = cons([sym("ldr-w"), 1n, 11n, 4n], __th_13);
    const __th_15 = cons([sym("orr-r"), 0n, 0n, 2n], __th_14);
    return cons([sym("mov-rr"), 15n, 0n], __th_15);
  })();
  const a5 = xaR5aJencPut64(".Lr5a_jeac", a4);
  const a6 = (() => {
    const __th_1 = a5;
    const __th_2 = cons([sym("cbnz"), 27n, ".Lr5a_je_alp"], __th_1);
    const __th_3 = cons([sym("lbl"), ".Lr5a_je_aend"], __th_2);
    const __th_4 = cons([sym("cmp-i"), 13n, 63n], __th_3);
    const __th_5 = cons([sym("bcond"), "ge", ".Lr5a_je_bdn"], __th_4);
    const __th_6 = cons([sym("ldr-w"), 0n, 10n, 0n], __th_5);
    const __th_7 = cons([sym("ldr-w"), 1n, 10n, 4n], __th_6);
    return cons([sym("mov-rr"), 15n, 0n], __th_7);
  })();
  return xaR5aJencPut64(".Lr5a_jeeb", a6);
}

/**
 * Emit AArch64 NEON `flt 15 mode=0/1/11` fused JPEG fast encoder (RGB24->Y420 + NEON FDCT + Quant + Direct Huffman!).
 * Entry: x1=dp(out), x2=rp(raw), x3=pp(etab 18432B), x4=nmcu, x5=mode(0/1/11), x15=fbm>>12 (bits 4..27=stride).
 */
// local
function xaR5aJencRowOnto(acc: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("lbl"), ".Lr5a_jenc_row"], __th_1);
    const __th_3 = cons([sym("sub-i"), 31n, 31n, 1216n], __th_2);
    const __th_4 = cons([sym("str-x"), 19n, 31n, 1120n], __th_3);
    const __th_5 = cons([sym("str-x"), 20n, 31n, 1128n], __th_4);
    const __th_6 = cons([sym("str-x"), 21n, 31n, 1136n], __th_5);
    const __th_7 = cons([sym("str-x"), 22n, 31n, 1144n], __th_6);
    const __th_8 = cons([sym("str-x"), 23n, 31n, 1152n], __th_7);
    const __th_9 = cons([sym("str-x"), 24n, 31n, 1160n], __th_8);
    const __th_10 = cons([sym("str-x"), 25n, 31n, 1168n], __th_9);
    const __th_11 = cons([sym("str-x"), 26n, 31n, 1176n], __th_10);
    const __th_12 = cons([sym("str-x"), 27n, 31n, 1184n], __th_11);
    const __th_13 = cons([sym("mov-rr"), 19n, 1n], __th_12);
    const __th_14 = cons([sym("mov-rr"), 20n, 2n], __th_13);
    const __th_15 = cons([sym("mov-rr"), 21n, 3n], __th_14);
    const __th_16 = cons([sym("str-x"), 5n, 31n, 1024n], __th_15);
    const __th_17 = cons([sym("ubfm"), 0n, 15n, 4n, 27n], __th_16);
    const __th_18 = cons([sym("str-x"), 0n, 31n, 1032n], __th_17);
    const __th_19 = cons([sym("str-x"), 4n, 31n, 1040n], __th_18);
    const __th_20 = cons([sym("ldr-w"), 22n, 19n, 0n], __th_19);
    const __th_21 = cons([sym("add-r"), 22n, 19n, 22n], __th_20);
    const __th_22 = cons([sym("ldr-w"), 23n, 19n, 4n], __th_21);
    const __th_23 = cons([sym("add-r"), 23n, 19n, 23n], __th_22);
    const __th_24 = cons([sym("sub-i"), 23n, 23n, 3072n], __th_23);
    const __th_25 = cons([sym("ldur-x"), 24n, 19n, 12n], __th_24);
    const __th_26 = cons([sym("ldr-w"), 25n, 19n, 20n], __th_25);
    const __th_27 = cons([sym("ldr-w"), 0n, 19n, 28n], __th_26);
    const __th_28 = cons([sym("sub-i"), 0n, 0n, 2048n], __th_27);
    const __th_29 = cons([sym("str-x"), 0n, 31n, 1072n], __th_28);
    const __th_30 = cons([sym("ldr-w"), 0n, 19n, 32n], __th_29);
    const __th_31 = cons([sym("sub-i"), 0n, 0n, 2048n], __th_30);
    const __th_32 = cons([sym("str-x"), 0n, 31n, 1080n], __th_31);
    const __th_33 = cons([sym("ldr-w"), 0n, 19n, 36n], __th_32);
    const __th_34 = cons([sym("sub-i"), 0n, 0n, 2048n], __th_33);
    const __th_35 = cons([sym("str-x"), 0n, 31n, 1088n], __th_34);
    const __th_36 = cons([sym("movz"), 26n, 0n, 0n], __th_35);
    const __th_37 = cons([sym("lbl"), ".Lr5a_jem_lp"], __th_36);
    const __th_38 = cons([sym("ldr-x"), 0n, 31n, 1040n], __th_37);
    const __th_39 = cons([sym("cmp-r"), 26n, 0n], __th_38);
    const __th_40 = cons([sym("bcond"), "hs", ".Lr5a_je_dn"], __th_39);
    const __th_41 = cons([sym("cmp-r"), 22n, 23n], __th_40);
    const __th_42 = cons([sym("bcond"), "hi", ".Lr5a_je_dn"], __th_41);
    const __th_43 = cons([sym("ldr-x"), 0n, 31n, 1024n], __th_42);
    const __th_44 = cons([sym("cmp-i"), 0n, 11n], __th_43);
    return cons([sym("bcond"), "ne", ".Lr5a_je_nrgb"], __th_44);
  })();
  const a1 = (() => {
    const __th_1 = xaR5aJencRgb16(a0);
    const __th_2 = cons([sym("lbl"), ".Lr5a_je_nrgb"], __th_1);
    const __th_3 = cons([sym("movz"), 0n, 0n, 0n], __th_2);
    const __th_4 = cons([sym("str-x"), 0n, 31n, 1056n], __th_3);
    const __th_5 = cons([sym("lbl"), ".Lr5a_jeb_lp"], __th_4);
    const __th_6 = cons([sym("ldr-x"), 5n, 31n, 1024n], __th_5);
    const __th_7 = cons([sym("ldr-x"), 7n, 31n, 1056n], __th_6);
    const __th_8 = cons([sym("cbnz"), 5n, ".Lr5a_jeb_y4"], __th_7);
    const __th_9 = cons([sym("add-r-lsl"), 6n, 20n, 26n, 3n], __th_8);
    const __th_10 = cons([sym("ldr-x"), 8n, 31n, 1032n], __th_9);
    const __th_11 = cons([sym("movz"), 0n, 0n, 0n], __th_10);
    const __th_12 = cons([sym("str-x"), 0n, 31n, 1064n], __th_11);
    const __th_13 = cons([sym("b"), ".Lr5a_jeb_ld"], __th_12);
    const __th_14 = cons([sym("lbl"), ".Lr5a_jeb_y4"], __th_13);
    const __th_15 = cons([sym("cmp-i"), 5n, 11n], __th_14);
    const __th_16 = cons([sym("bcond"), "eq", ".Lr5a_jeb_r16"], __th_15);
    const __th_17 = cons([sym("ldr-x"), 8n, 31n, 1032n], __th_16);
    const __th_18 = cons([sym("cmp-i"), 7n, 4n], __th_17);
    const __th_19 = cons([sym("bcond"), "hs", ".Lr5a_jeb_s1c"], __th_18);
    const __th_20 = cons([sym("add-r-lsl"), 6n, 20n, 26n, 4n], __th_19);
    const __th_21 = cons([sym("ubfm"), 0n, 7n, 0n, 0n], __th_20);
    const __th_22 = cons([sym("add-r-lsl"), 6n, 6n, 0n, 3n], __th_21);
    const __th_23 = cons([sym("cmp-i"), 7n, 2n], __th_22);
    const __th_24 = cons([sym("bcond"), "lo", ".Lr5a_jeb_s1y"], __th_23);
    const __th_25 = cons([sym("add-r-lsl"), 6n, 6n, 8n, 3n], __th_24);
    const __th_26 = cons([sym("lbl"), ".Lr5a_jeb_s1y"], __th_25);
    const __th_27 = cons([sym("movz"), 0n, 0n, 0n], __th_26);
    const __th_28 = cons([sym("str-x"), 0n, 31n, 1064n], __th_27);
    const __th_29 = cons([sym("b"), ".Lr5a_jeb_ld"], __th_28);
    const __th_30 = cons([sym("lbl"), ".Lr5a_jeb_s1c"], __th_29);
    const __th_31 = cons([sym("add-r-lsl"), 6n, 20n, 26n, 3n], __th_30);
    const __th_32 = cons([sym("add-r-lsl"), 6n, 6n, 8n, 4n], __th_31);
    const __th_33 = cons([sym("cmp-i"), 7n, 4n], __th_32);
    const __th_34 = cons([sym("bcond"), "eq", ".Lr5a_jeb_s1cb"], __th_33);
    const __th_35 = cons([sym("add-r-lsl"), 6n, 6n, 8n, 2n], __th_34);
    const __th_36 = cons([sym("lbl"), ".Lr5a_jeb_s1cb"], __th_35);
    const __th_37 = cons([sym("ubfm"), 8n, 8n, 1n, 63n], __th_36);
    const __th_38 = cons([sym("sub-i"), 0n, 7n, 3n], __th_37);
    const __th_39 = cons([sym("str-x"), 0n, 31n, 1064n], __th_38);
    const __th_40 = cons([sym("b"), ".Lr5a_jeb_ld"], __th_39);
    const __th_41 = cons([sym("lbl"), ".Lr5a_jeb_r16"], __th_40);
    const __th_42 = cons([sym("cmp-i"), 7n, 4n], __th_41);
    const __th_43 = cons([sym("bcond"), "hs", ".Lr5a_jeb_r16c"], __th_42);
    const __th_44 = cons([sym("add-i"), 6n, 31n, 640n], __th_43);
    const __th_45 = cons([sym("ubfm"), 0n, 7n, 0n, 0n], __th_44);
    const __th_46 = cons([sym("add-r-lsl"), 6n, 6n, 0n, 3n], __th_45);
    const __th_47 = cons([sym("cmp-i"), 7n, 2n], __th_46);
    const __th_48 = cons([sym("bcond"), "lo", ".Lr5a_jeb_r16y"], __th_47);
    const __th_49 = cons([sym("add-i"), 6n, 6n, 128n], __th_48);
    const __th_50 = cons([sym("lbl"), ".Lr5a_jeb_r16y"], __th_49);
    const __th_51 = cons([sym("movz"), 8n, 16n, 0n], __th_50);
    const __th_52 = cons([sym("movz"), 0n, 0n, 0n], __th_51);
    const __th_53 = cons([sym("str-x"), 0n, 31n, 1064n], __th_52);
    const __th_54 = cons([sym("b"), ".Lr5a_jeb_ld"], __th_53);
    const __th_55 = cons([sym("lbl"), ".Lr5a_jeb_r16c"], __th_54);
    const __th_56 = cons([sym("add-i"), 6n, 31n, 896n], __th_55);
    const __th_57 = cons([sym("cmp-i"), 7n, 4n], __th_56);
    const __th_58 = cons([sym("bcond"), "eq", ".Lr5a_jeb_r16cb"], __th_57);
    const __th_59 = cons([sym("add-i"), 6n, 6n, 64n], __th_58);
    const __th_60 = cons([sym("lbl"), ".Lr5a_jeb_r16cb"], __th_59);
    const __th_61 = cons([sym("movz"), 8n, 8n, 0n], __th_60);
    const __th_62 = cons([sym("sub-i"), 0n, 7n, 3n], __th_61);
    const __th_63 = cons([sym("str-x"), 0n, 31n, 1064n], __th_62);
    const __th_64 = cons([sym("lbl"), ".Lr5a_jeb_ld"], __th_63);
    const __th_65 = cons([sym("movz"), 10n, 0n, 0n], __th_64);
    const __th_66 = cons([sym("lbl"), ".Lr5a_jeld_r"], __th_65);
    const __th_67 = cons([sym("movz"), 11n, 0n, 0n], __th_66);
    const __th_68 = cons([sym("lbl"), ".Lr5a_jeld_c"], __th_67);
    const __th_69 = cons([sym("ldr-rb"), 0n, 6n, 11n, 0n], __th_68);
    const __th_70 = cons([sym("sub-i"), 0n, 0n, 128n], __th_69);
    const __th_71 = cons([sym("add-r-lsl"), 9n, 10n, 11n, 3n], __th_70);
    const __th_72 = cons([sym("add-i"), 12n, 31n, 256n], __th_71);
    const __th_73 = cons([sym("add-r-lsl"), 12n, 12n, 9n, 2n], __th_72);
    const __th_74 = cons([sym("str-w"), 0n, 12n, 0n], __th_73);
    const __th_75 = cons([sym("add-i"), 11n, 11n, 1n], __th_74);
    const __th_76 = cons([sym("cmp-i"), 11n, 8n], __th_75);
    const __th_77 = cons([sym("bcond"), "lo", ".Lr5a_jeld_c"], __th_76);
    const __th_78 = cons([sym("add-r"), 6n, 6n, 8n], __th_77);
    const __th_79 = cons([sym("add-i"), 10n, 10n, 1n], __th_78);
    const __th_80 = cons([sym("cmp-i"), 10n, 8n], __th_79);
    return cons([sym("bcond"), "lo", ".Lr5a_jeld_r"], __th_80);
  })();
  const a2 = xaR5aFdctPassOnto(a1, ".Lr5a_jfp1", 256n, 0n, null);
  const a3 = (() => {
    const __th_1 = a2;
    const __th_2 = cons([sym("movz"), 6n, 0n, 0n], __th_1);
    const __th_3 = cons([sym("lbl"), ".Lr5a_jftr"], __th_2);
    const __th_4 = cons([sym("ubfm"), 7n, 6n, 3n, 5n], __th_3);
    const __th_5 = cons([sym("ubfm"), 8n, 6n, 0n, 2n], __th_4);
    const __th_6 = cons([sym("add-i"), 10n, 31n, 0n], __th_5);
    const __th_7 = cons([sym("add-r-lsl"), 10n, 10n, 6n, 2n], __th_6);
    const __th_8 = cons([sym("ldr-w"), 11n, 10n, 0n], __th_7);
    const __th_9 = cons([sym("add-r-lsl"), 12n, 7n, 8n, 3n], __th_8);
    const __th_10 = cons([sym("add-i"), 10n, 31n, 256n], __th_9);
    const __th_11 = cons([sym("add-r-lsl"), 10n, 10n, 12n, 2n], __th_10);
    const __th_12 = cons([sym("str-w"), 11n, 10n, 0n], __th_11);
    const __th_13 = cons([sym("add-i"), 6n, 6n, 1n], __th_12);
    const __th_14 = cons([sym("cmp-i"), 6n, 64n], __th_13);
    return cons([sym("bcond"), "lo", ".Lr5a_jftr"], __th_14);
  })();
  const a4 = xaR5aFdctPassOnto(a3, ".Lr5a_jfp2", 256n, 0n, true);
  const a5 = (() => {
    const __th_1 = a4;
    const __th_2 = cons([sym("ldr-x"), 0n, 31n, 1064n], __th_1);
    const __th_3 = cons([sym("mov-rr"), 10n, 21n], __th_2);
    const __th_4 = cons([sym("cbz"), 0n, ".Lr5a_jeq_y"], __th_3);
    const __th_5 = cons([sym("add-i"), 10n, 10n, 384n], __th_4);
    const __th_6 = cons([sym("lbl"), ".Lr5a_jeq_y"], __th_5);
    const __th_7 = cons([sym("movz"), 27n, 0n, 0n], __th_6);
    const __th_8 = cons([sym("movz"), 6n, 0n, 0n], __th_7);
    const __th_9 = cons([sym("lbl"), ".Lr5a_jeq_lp"], __th_8);
    const __th_10 = cons([sym("add-i"), 11n, 31n, 0n], __th_9);
    const __th_11 = cons([sym("add-r-lsl"), 11n, 11n, 6n, 2n], __th_10);
    const __th_12 = cons([sym("ldr-w"), 0n, 11n, 0n], __th_11);
    const __th_13 = cons([sym("sbfm"), 0n, 0n, 0n, 31n], __th_12);
    const __th_14 = cons([sym("movz"), 12n, 0n, 0n], __th_13);
    const __th_15 = cons([sym("cmp-i"), 0n, 0n], __th_14);
    const __th_16 = cons([sym("bcond"), "ge", ".Lr5a_jeq_p"], __th_15);
    const __th_17 = cons([sym("sub-r"), 0n, 31n, 0n], __th_16);
    const __th_18 = cons([sym("movz"), 12n, 1n, 0n], __th_17);
    const __th_19 = cons([sym("lbl"), ".Lr5a_jeq_p"], __th_18);
    const __th_20 = cons([sym("add-r-lsl"), 11n, 10n, 6n, 1n], __th_19);
    const __th_21 = cons([sym("ldr-h"), 1n, 11n, 0n], __th_20);
    const __th_22 = cons([sym("ldr-h"), 2n, 11n, 128n], __th_21);
    const __th_23 = cons([sym("ldr-h"), 13n, 11n, 256n], __th_22);
    const __th_24 = cons([sym("add-r"), 0n, 0n, 1n], __th_23);
    const __th_25 = cons([sym("ubfm"), 0n, 0n, 1n, 63n], __th_24);
    const __th_26 = cons([sym("mul"), 0n, 0n, 2n], __th_25);
    const __th_27 = cons([sym("ubfm"), 0n, 0n, 16n, 63n], __th_26);
    const __th_28 = cons([sym("mul"), 0n, 0n, 13n], __th_27);
    const __th_29 = cons([sym("ubfm"), 0n, 0n, 16n, 63n], __th_28);
    const __th_30 = cons([sym("cbz"), 0n, ".Lr5a_jeq_nx"], __th_29);
    const __th_31 = cons([sym("cbz"), 12n, ".Lr5a_jeq_st"], __th_30);
    const __th_32 = cons([sym("sub-r"), 0n, 31n, 0n], __th_31);
    const __th_33 = cons([sym("lbl"), ".Lr5a_jeq_st"], __th_32);
    const __th_34 = cons([sym("add-i"), 11n, 21n, 1600n], __th_33);
    const __th_35 = cons([sym("ldr-rb"), 14n, 11n, 6n, 0n], __th_34);
    const __th_36 = cons([sym("add-i"), 11n, 31n, 512n], __th_35);
    const __th_37 = cons([sym("add-r-lsl"), 11n, 11n, 14n, 1n], __th_36);
    const __th_38 = cons([sym("str-h"), 0n, 11n, 0n], __th_37);
    const __th_39 = cons([sym("movz"), 15n, 1n, 0n], __th_38);
    const __th_40 = cons([sym("lslv"), 15n, 15n, 14n], __th_39);
    const __th_41 = cons([sym("orr-r"), 27n, 27n, 15n], __th_40);
    const __th_42 = cons([sym("lbl"), ".Lr5a_jeq_nx"], __th_41);
    const __th_43 = cons([sym("add-i"), 6n, 6n, 1n], __th_42);
    const __th_44 = cons([sym("cmp-i"), 6n, 64n], __th_43);
    return cons([sym("bcond"), "lo", ".Lr5a_jeq_lp"], __th_44);
  })();
  const a6 = xaR5aJencHuff(a5);
  const __th_1 = a6;
  const __th_2 = cons([sym("lbl"), ".Lr5a_je_bdn"], __th_1);
  const __th_3 = cons([sym("ldr-x"), 5n, 31n, 1024n], __th_2);
  const __th_4 = cons([sym("cbz"), 5n, ".Lr5a_jem_nx"], __th_3);
  const __th_5 = cons([sym("ldr-x"), 7n, 31n, 1056n], __th_4);
  const __th_6 = cons([sym("add-i"), 7n, 7n, 1n], __th_5);
  const __th_7 = cons([sym("str-x"), 7n, 31n, 1056n], __th_6);
  const __th_8 = cons([sym("cmp-i"), 7n, 6n], __th_7);
  const __th_9 = cons([sym("bcond"), "lo", ".Lr5a_jeb_lp"], __th_8);
  const __th_10 = cons([sym("lbl"), ".Lr5a_jem_nx"], __th_9);
  const __th_11 = cons([sym("add-i"), 26n, 26n, 1n], __th_10);
  const __th_12 = cons([sym("b"), ".Lr5a_jem_lp"], __th_11);
  const __th_13 = cons([sym("lbl"), ".Lr5a_je_err"], __th_12);
  const __th_14 = cons([sym("movz"), 0n, 2n, 0n], __th_13);
  const __th_15 = cons([sym("str-w"), 0n, 19n, 24n], __th_14);
  const __th_16 = cons([sym("lbl"), ".Lr5a_je_dn"], __th_15);
  const __th_17 = cons([sym("cmp-i"), 25n, 8n], __th_16);
  const __th_18 = cons([sym("bcond"), "lo", ".Lr5a_je_st"], __th_17);
  const __th_19 = cons([sym("sub-i"), 25n, 25n, 8n], __th_18);
  const __th_20 = cons([sym("lsrv"), 0n, 24n, 25n], __th_19);
  const __th_21 = cons([sym("ubfm"), 0n, 0n, 0n, 7n], __th_20);
  const __th_22 = cons([sym("str-b"), 0n, 22n, 0n], __th_21);
  const __th_23 = cons([sym("add-i"), 22n, 22n, 1n], __th_22);
  const __th_24 = cons([sym("cmp-i"), 0n, 255n], __th_23);
  const __th_25 = cons([sym("bcond"), "ne", ".Lr5a_je_dn"], __th_24);
  const __th_26 = cons([sym("str-b"), 31n, 22n, 0n], __th_25);
  const __th_27 = cons([sym("add-i"), 22n, 22n, 1n], __th_26);
  const __th_28 = cons([sym("b"), ".Lr5a_je_dn"], __th_27);
  const __th_29 = cons([sym("lbl"), ".Lr5a_je_st"], __th_28);
  const __th_30 = cons([sym("movz"), 0n, 1n, 0n], __th_29);
  const __th_31 = cons([sym("lslv"), 0n, 0n, 25n], __th_30);
  const __th_32 = cons([sym("sub-i"), 0n, 0n, 1n], __th_31);
  const __th_33 = cons([sym("and-r"), 24n, 24n, 0n], __th_32);
  const __th_34 = cons([sym("sub-r"), 22n, 22n, 19n], __th_33);
  const __th_35 = cons([sym("str-w"), 22n, 19n, 0n], __th_34);
  const __th_36 = cons([sym("stur-x"), 24n, 19n, 12n], __th_35);
  const __th_37 = cons([sym("str-w"), 25n, 19n, 20n], __th_36);
  const __th_38 = cons([sym("ldr-x"), 0n, 31n, 1072n], __th_37);
  const __th_39 = cons([sym("add-i"), 0n, 0n, 2048n], __th_38);
  const __th_40 = cons([sym("str-w"), 0n, 19n, 28n], __th_39);
  const __th_41 = cons([sym("ldr-x"), 0n, 31n, 1080n], __th_40);
  const __th_42 = cons([sym("add-i"), 0n, 0n, 2048n], __th_41);
  const __th_43 = cons([sym("str-w"), 0n, 19n, 32n], __th_42);
  const __th_44 = cons([sym("ldr-x"), 0n, 31n, 1088n], __th_43);
  const __th_45 = cons([sym("add-i"), 0n, 0n, 2048n], __th_44);
  const __th_46 = cons([sym("str-w"), 0n, 19n, 36n], __th_45);
  const __th_47 = cons([sym("str-w"), 26n, 19n, 56n], __th_46);
  const __th_48 = cons([sym("ldr-x"), 19n, 31n, 1120n], __th_47);
  const __th_49 = cons([sym("ldr-x"), 20n, 31n, 1128n], __th_48);
  const __th_50 = cons([sym("ldr-x"), 21n, 31n, 1136n], __th_49);
  const __th_51 = cons([sym("ldr-x"), 22n, 31n, 1144n], __th_50);
  const __th_52 = cons([sym("ldr-x"), 23n, 31n, 1152n], __th_51);
  const __th_53 = cons([sym("ldr-x"), 24n, 31n, 1160n], __th_52);
  const __th_54 = cons([sym("ldr-x"), 25n, 31n, 1168n], __th_53);
  const __th_55 = cons([sym("ldr-x"), 26n, 31n, 1176n], __th_54);
  const __th_56 = cons([sym("ldr-x"), 27n, 31n, 1184n], __th_55);
  const __th_57 = cons([sym("add-i"), 31n, 31n, 1216n], __th_56);
  const __th_58 = cons([sym("movz"), 0n, 1n, 0n], __th_57);
  return cons([sym("b"), ".Lr5a_je_r"], __th_58);
}

/** NEON Up (16B/iter), bpp=1 tight loops, bpp in {2,3,4} Sub/Avg/FirstAvg/Paeth, plus flt 7/8/10/12/13/15 ARM64 kernels! */
// local
function xaR5aPngUnfilterIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("ubfm"), 15n, 0n, 12n, 63n], __th_1);
      const __th_3 = cons([sym("ubfm"), 5n, 0n, 4n, 7n], __th_2);
      const __th_4 = cons([sym("ubfm"), 0n, 0n, 0n, 3n], __th_3);
      const __th_5 = cons([sym("cmp-i"), 0n, 2n], __th_4);
      const __th_6 = cons([sym("bcond"), "eq", ".Lr5p_up"], __th_5);
      const __th_7 = cons([sym("cmp-i"), 5n, 1n], __th_6);
      const __th_8 = cons([sym("bcond"), "eq", ".Lr5p_b1"], __th_7);
      const __th_9 = cons([sym("cmp-i"), 4n, 4n], __th_8);
      const __th_10 = cons([sym("bcond"), "lo", ".Lr5p_zero"], __th_9);
      const __th_11 = cons([sym("cmp-i"), 5n, 2n], __th_10);
      const __th_12 = cons([sym("bcond"), "eq", ".Lr5p_ok"], __th_11);
      const __th_13 = cons([sym("cmp-i"), 5n, 3n], __th_12);
      const __th_14 = cons([sym("bcond"), "eq", ".Lr5p_ok"], __th_13);
      const __th_15 = cons([sym("cmp-i"), 5n, 4n], __th_14);
      const __th_16 = cons([sym("bcond"), "ne", ".Lr5p_zero"], __th_15);
      const __th_17 = cons([sym("lbl"), ".Lr5p_ok"], __th_16);
      const __th_18 = cons([sym("cmp-i"), 0n, 4n], __th_17);
      const __th_19 = cons([sym("bcond"), "eq", ".Lr5p_paeth"], __th_18);
      const __th_20 = cons([sym("cmp-i"), 0n, 1n], __th_19);
      const __th_21 = cons([sym("bcond"), "eq", ".Lr5p_sub"], __th_20);
      const __th_22 = cons([sym("cmp-i"), 0n, 6n], __th_21);
      const __th_23 = cons([sym("bcond"), "eq", ".Lr5p_sub"], __th_22);
      const __th_24 = cons([sym("cmp-i"), 0n, 3n], __th_23);
      const __th_25 = cons([sym("bcond"), "eq", ".Lr5p_avg"], __th_24);
      const __th_26 = cons([sym("cmp-i"), 0n, 5n], __th_25);
      const __th_27 = cons([sym("bcond"), "eq", ".Lr5p_favg"], __th_26);
      const __th_28 = cons([sym("b"), ".Lr5p_zero"], __th_27);
      const __th_29 = cons([sym("lbl"), ".Lr5p_up"], __th_28);
      const __th_30 = cons([sym("cmp-i"), 4n, 16n], __th_29);
      const __th_31 = cons([sym("bcond"), "lo", ".Lr5p_zero"], __th_30);
      const __th_32 = cons([sym("ubfm"), 6n, 4n, 4n, 63n], __th_31);
      const __th_33 = cons([sym("ubfm"), 6n, 6n, 60n, 59n], __th_32);
      const __th_34 = cons([sym("mov-rr"), 0n, 6n], __th_33);
      const __th_35 = cons([sym("lbl"), ".Lr5p_uplp"], __th_34);
      const __th_36 = cons(xaR5aR2(1019282432n, 0n, 2n), __th_35);
      const __th_37 = cons(xaR5aR2(1019282432n, 1n, 3n), __th_36);
      const __th_38 = cons([sym("v-add"), sym("b16"), 0n, 0n, 1n], __th_37);
      const __th_39 = cons(xaR5aR2(1015088128n, 0n, 1n), __th_38);
      const __th_40 = cons([sym("sub-i"), 6n, 6n, 16n], __th_39);
      const __th_41 = cons([sym("cbnz"), 6n, ".Lr5p_uplp"], __th_40);
      const __th_42 = cons([sym("b"), ".Lr5p_ret"], __th_41);
      const __th_43 = cons([sym("lbl"), ".Lr5p_sub"], __th_42);
      const __th_44 = cons([sym("v-movi0"), 0n], __th_43);
      const __th_45 = cons([sym("movz"), 6n, 0n, 0n], __th_44);
      const __th_46 = cons([sym("lbl"), ".Lr5p_sublp"], __th_45);
      const __th_47 = cons(xaR5aR2(3175088128n, 1n, 2n), __th_46);
      const __th_48 = cons([sym("v-add"), sym("b16"), 0n, 0n, 1n], __th_47);
      const __th_49 = cons([sym("v-umov-s"), 12n, 0n, 0n], __th_48);
      const __th_50 = xaR5aPngStPx(".Lr5p_sub4", ".Lr5p_subn", ".Lr5p_sublp", __th_49);
      const __th_51 = cons([sym("mov-rr"), 0n, 6n], __th_50);
      const __th_52 = cons([sym("b"), ".Lr5p_ret"], __th_51);
      const __th_53 = cons([sym("lbl"), ".Lr5p_avg"], __th_52);
      const __th_54 = cons([sym("v-movi0"), 0n], __th_53);
      const __th_55 = cons([sym("movz"), 6n, 0n, 0n], __th_54);
      const __th_56 = cons([sym("lbl"), ".Lr5p_avglp"], __th_55);
      const __th_57 = cons(xaR5aR2(3175088128n, 1n, 2n), __th_56);
      const __th_58 = cons(xaR5aR2(3175088128n, 2n, 3n), __th_57);
      const __th_59 = cons(xaR5aR3(1847591936n, 0n, 0n, 2n), __th_58);
      const __th_60 = cons([sym("v-add"), sym("b16"), 0n, 0n, 1n], __th_59);
      const __th_61 = cons([sym("v-umov-s"), 12n, 0n, 0n], __th_60);
      const __th_62 = xaR5aPngStPx(".Lr5p_avg4", ".Lr5p_avgn", ".Lr5p_avglp", __th_61);
      const __th_63 = cons([sym("mov-rr"), 0n, 6n], __th_62);
      const __th_64 = cons([sym("b"), ".Lr5p_ret"], __th_63);
      const __th_65 = cons([sym("lbl"), ".Lr5p_favg"], __th_64);
      const __th_66 = cons([sym("v-movi0"), 0n], __th_65);
      const __th_67 = cons([sym("v-movi0"), 2n], __th_66);
      const __th_68 = cons([sym("movz"), 6n, 0n, 0n], __th_67);
      const __th_69 = cons([sym("lbl"), ".Lr5p_favglp"], __th_68);
      const __th_70 = cons(xaR5aR2(3175088128n, 1n, 2n), __th_69);
      const __th_71 = cons(xaR5aR3(1847591936n, 0n, 0n, 2n), __th_70);
      const __th_72 = cons([sym("v-add"), sym("b16"), 0n, 0n, 1n], __th_71);
      const __th_73 = cons([sym("v-umov-s"), 12n, 0n, 0n], __th_72);
      const __th_74 = xaR5aPngStPx(".Lr5p_favg4", ".Lr5p_favgn", ".Lr5p_favglp", __th_73);
      const __th_75 = cons([sym("mov-rr"), 0n, 6n], __th_74);
      const __th_76 = cons([sym("b"), ".Lr5p_ret"], __th_75);
      const __th_77 = cons([sym("lbl"), ".Lr5p_paeth"], __th_76);
      const __th_78 = cons([sym("v-movi0"), 0n], __th_77);
      const __th_79 = cons([sym("v-movi0"), 1n], __th_78);
      const __th_80 = cons([sym("movz"), 6n, 0n, 0n], __th_79);
      const __th_81 = cons([sym("lbl"), ".Lr5p_plp"], __th_80);
      const __th_82 = cons(xaR5aR2(3175088128n, 2n, 2n), __th_81);
      const __th_83 = cons(xaR5aR2(3175088128n, 3n, 3n), __th_82);
      const __th_84 = cons(xaR5aR2(789095424n, 16n, 2n), __th_83);
      const __th_85 = cons(xaR5aR2(789095424n, 17n, 3n), __th_84);
      const __th_86 = cons([sym("v-sub"), sym("h8"), 4n, 17n, 1n], __th_85);
      const __th_87 = cons([sym("v-sub"), sym("h8"), 5n, 0n, 1n], __th_86);
      const __th_88 = cons([sym("v-add"), sym("h8"), 6n, 4n, 5n], __th_87);
      const __th_89 = cons(xaR5aR2(1314961408n, 4n, 4n), __th_88);
      const __th_90 = cons(xaR5aR2(1314961408n, 5n, 5n), __th_89);
      const __th_91 = cons(xaR5aR2(1314961408n, 6n, 6n), __th_90);
      const __th_92 = cons([sym("v-smin"), sym("h8"), 7n, 4n, 5n], __th_91);
      const __th_93 = cons([sym("v-smin"), sym("h8"), 7n, 7n, 6n], __th_92);
      const __th_94 = cons([sym("v-cmeq"), sym("h8"), 18n, 4n, 7n], __th_93);
      const __th_95 = cons([sym("v-cmeq"), sym("h8"), 19n, 5n, 7n], __th_94);
      const __th_96 = cons([sym("v-bsl"), sym("b16"), 19n, 17n, 1n], __th_95);
      const __th_97 = cons([sym("v-bsl"), sym("b16"), 18n, 0n, 19n], __th_96);
      const __th_98 = cons([sym("v-add"), sym("h8"), 18n, 16n, 18n], __th_97);
      const __th_99 = cons(xaR5aR2(237053952n, 20n, 18n), __th_98);
      const __th_100 = cons(xaR5aR2(789095424n, 0n, 20n), __th_99);
      const __th_101 = cons([sym("v-mov"), 1n, 17n], __th_100);
      const __th_102 = cons([sym("v-umov-s"), 12n, 20n, 0n], __th_101);
      const __th_103 = xaR5aPngStPx(".Lr5p_p4", ".Lr5p_pn", ".Lr5p_plp", __th_102);
      const __th_104 = cons([sym("mov-rr"), 0n, 6n], __th_103);
      const __th_105 = cons([sym("b"), ".Lr5p_ret"], __th_104);
      const __th_106 = xaR5aPngBpp1Onto(__th_105);
      const __th_107 = cons([sym("lbl"), ".Lr5p_zero"], __th_106);
      const __th_108 = cons([sym("movz"), 0n, 0n, 0n], __th_107);
      const __th_109 = cons([sym("lbl"), ".Lr5p_ret"], __th_108);
      const __th_110 = cons([sym("str-x"), 31n, 28n, 224n], __th_109);
      return cons([sym("ret")], __th_110);
    })()
  );
}

/** Split per-codec AArch64 NEON R5 leaves so single-codec mobile `.so`/`.dylib` builds only link their own NEON kernels. */
// local
function xaR5aMediaExtIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("ubfm"), 15n, 0n, 12n, 63n], __th_1);
      const __th_3 = cons([sym("ubfm"), 5n, 0n, 4n, 7n], __th_2);
      const __th_4 = cons([sym("ubfm"), 0n, 0n, 0n, 3n], __th_3);
      const __th_5 = cons([sym("cmp-i"), 0n, 12n], __th_4);
      const __th_6 = cons([sym("bcond"), "eq", ".Lr5a_i32u8"], __th_5);
      const __th_7 = cons([sym("cmp-i"), 0n, 7n], __th_6);
      const __th_8 = cons([sym("bcond"), "eq", ".Lr5a_pal8_rgb"], __th_7);
      const __th_9 = cons([sym("cmp-i"), 0n, 8n], __th_8);
      const __th_10 = cons([sym("bcond"), "eq", ".Lr5a_pal8_rgba"], __th_9);
      const __th_11 = cons([sym("b"), ".Lr5a_ext_z"], __th_10);
      const __th_12 = xaR5aPngExtOnto(__th_11);
      const __th_13 = cons([sym("lbl"), ".Lr5a_ext_z"], __th_12);
      const __th_14 = cons([sym("movz"), 0n, 0n, 0n], __th_13);
      const __th_15 = cons([sym("lbl"), ".Lr5a_ext_r"], __th_14);
      const __th_16 = cons([sym("str-x"), 31n, 28n, 224n], __th_15);
      return cons([sym("ret")], __th_16);
    })()
  );
}

// local
function xaR5aInflateIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("ubfm"), 15n, 0n, 12n, 63n], __th_1);
      const __th_3 = cons([sym("ubfm"), 5n, 0n, 4n, 7n], __th_2);
      const __th_4 = cons([sym("ubfm"), 0n, 0n, 0n, 3n], __th_3);
      const __th_5 = xaR5aInflateOnto(__th_4);
      const __th_6 = cons([sym("lbl"), ".Lr5a_inf_r"], __th_5);
      const __th_7 = cons([sym("str-x"), 31n, 28n, 224n], __th_6);
      return cons([sym("ret")], __th_7);
    })()
  );
}

// local
function xaR5aColorIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("ubfm"), 15n, 0n, 12n, 63n], __th_1);
      const __th_3 = cons([sym("ubfm"), 5n, 0n, 4n, 7n], __th_2);
      const __th_4 = cons([sym("ubfm"), 0n, 0n, 0n, 3n], __th_3);
      const __th_5 = xaR5aColorOnto(__th_4);
      const __th_6 = cons([sym("lbl"), ".Lr5a_col_z"], __th_5);
      const __th_7 = cons([sym("movz"), 0n, 0n, 0n], __th_6);
      const __th_8 = cons([sym("lbl"), ".Lr5a_col_r"], __th_7);
      const __th_9 = cons([sym("str-x"), 31n, 28n, 224n], __th_8);
      return cons([sym("ret")], __th_9);
    })()
  );
}

// local
function xaR5aJdecIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("ubfm"), 15n, 0n, 12n, 63n], __th_1);
      const __th_3 = cons([sym("ubfm"), 5n, 0n, 4n, 7n], __th_2);
      const __th_4 = cons([sym("ubfm"), 0n, 0n, 0n, 3n], __th_3);
      const __th_5 = cons([sym("cmp-i"), 5n, 2n], __th_4);
      const __th_6 = cons([sym("bcond"), "ne", ".Lr5a_jd_z"], __th_5);
      const __th_7 = xaR5aJdecRowOnto(__th_6);
      const __th_8 = cons([sym("lbl"), ".Lr5a_jd_z"], __th_7);
      const __th_9 = cons([sym("movz"), 0n, 0n, 0n], __th_8);
      const __th_10 = cons([sym("lbl"), ".Lr5a_jd_r"], __th_9);
      const __th_11 = cons([sym("str-x"), 31n, 28n, 224n], __th_10);
      return cons([sym("ret")], __th_11);
    })()
  );
}

// local
function xaR5aJencIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("ubfm"), 15n, 0n, 12n, 63n], __th_1);
      const __th_3 = cons([sym("ubfm"), 5n, 0n, 4n, 7n], __th_2);
      const __th_4 = cons([sym("ubfm"), 0n, 0n, 0n, 3n], __th_3);
      const __th_5 = cons([sym("cmp-i"), 5n, 0n], __th_4);
      const __th_6 = cons([sym("bcond"), "eq", ".Lr5a_jenc_row"], __th_5);
      const __th_7 = cons([sym("cmp-i"), 5n, 1n], __th_6);
      const __th_8 = cons([sym("bcond"), "eq", ".Lr5a_jenc_row"], __th_7);
      const __th_9 = cons([sym("cmp-i"), 5n, 11n], __th_8);
      const __th_10 = cons([sym("bcond"), "ne", ".Lr5a_je_z"], __th_9);
      const __th_11 = xaR5aJencRowOnto(__th_10);
      const __th_12 = cons([sym("lbl"), ".Lr5a_je_z"], __th_11);
      const __th_13 = cons([sym("movz"), 0n, 0n, 0n], __th_12);
      const __th_14 = cons([sym("lbl"), ".Lr5a_je_r"], __th_13);
      const __th_15 = cons([sym("str-x"), 31n, 28n, 224n], __th_14);
      return cons([sym("ret")], __th_15);
    })()
  );
}

/** Emit NEON VP8L remaining serial modes 5, 6, 10 (uhadd) and 12, 13 (uxtl + sqxtun exact clamp). */
// local
function xaR5aVp8lExtOnto(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5v_m5"], __th_1);
  const __th_3 = cons([sym("mov-rr"), 0n, 3n], __th_2);
  const __th_4 = cons([sym("sub-i"), 8n, 1n, 4n], __th_3);
  const __th_5 = cons(xaR5aR2(3175088128n, 0n, 8n), __th_4);
  const __th_6 = cons([sym("lbl"), ".Lr5v_m5lp"], __th_5);
  const __th_7 = cons([sym("add-i"), 8n, 2n, 8n], __th_6);
  const __th_8 = cons(xaR5aR2(3175088128n, 1n, 8n), __th_7);
  const __th_9 = cons([sym("add-i"), 8n, 2n, 4n], __th_8);
  const __th_10 = cons(xaR5aR2(3175088128n, 2n, 8n), __th_9);
  const __th_11 = cons(xaR5aR2(3175088128n, 3n, 1n), __th_10);
  const __th_12 = cons(xaR5aR3(1847591936n, 0n, 0n, 1n), __th_11);
  const __th_13 = cons(xaR5aR3(1847591936n, 0n, 0n, 2n), __th_12);
  const __th_14 = cons([sym("v-add"), sym("b16"), 0n, 0n, 3n], __th_13);
  const __th_15 = cons(xaR5aR2(3170893824n, 0n, 1n), __th_14);
  const __th_16 = cons([sym("add-i"), 1n, 1n, 4n], __th_15);
  const __th_17 = cons([sym("add-i"), 2n, 2n, 4n], __th_16);
  const __th_18 = cons([sym("sub-i"), 3n, 3n, 1n], __th_17);
  const __th_19 = cons([sym("cbnz"), 3n, ".Lr5v_m5lp"], __th_18);
  const __th_20 = cons([sym("b"), ".Lr5v_ret"], __th_19);
  const __th_21 = cons([sym("lbl"), ".Lr5v_m6"], __th_20);
  const __th_22 = cons([sym("mov-rr"), 0n, 3n], __th_21);
  const __th_23 = cons([sym("sub-i"), 8n, 1n, 4n], __th_22);
  const __th_24 = cons(xaR5aR2(3175088128n, 0n, 8n), __th_23);
  const __th_25 = cons([sym("lbl"), ".Lr5v_m6lp"], __th_24);
  const __th_26 = cons(xaR5aR2(3175088128n, 1n, 2n), __th_25);
  const __th_27 = cons(xaR5aR2(3175088128n, 3n, 1n), __th_26);
  const __th_28 = cons(xaR5aR3(1847591936n, 0n, 0n, 1n), __th_27);
  const __th_29 = cons([sym("v-add"), sym("b16"), 0n, 0n, 3n], __th_28);
  const __th_30 = cons(xaR5aR2(3170893824n, 0n, 1n), __th_29);
  const __th_31 = cons([sym("add-i"), 1n, 1n, 4n], __th_30);
  const __th_32 = cons([sym("add-i"), 2n, 2n, 4n], __th_31);
  const __th_33 = cons([sym("sub-i"), 3n, 3n, 1n], __th_32);
  const __th_34 = cons([sym("cbnz"), 3n, ".Lr5v_m6lp"], __th_33);
  const __th_35 = cons([sym("b"), ".Lr5v_ret"], __th_34);
  const __th_36 = cons([sym("lbl"), ".Lr5v_m10"], __th_35);
  const __th_37 = cons([sym("mov-rr"), 0n, 3n], __th_36);
  const __th_38 = cons([sym("sub-i"), 8n, 1n, 4n], __th_37);
  const __th_39 = cons(xaR5aR2(3175088128n, 0n, 8n), __th_38);
  const __th_40 = cons([sym("lbl"), ".Lr5v_m10lp"], __th_39);
  const __th_41 = cons(xaR5aR2(3175088128n, 1n, 2n), __th_40);
  const __th_42 = cons([sym("add-i"), 8n, 2n, 4n], __th_41);
  const __th_43 = cons(xaR5aR2(3175088128n, 2n, 8n), __th_42);
  const __th_44 = cons([sym("add-i"), 8n, 2n, 8n], __th_43);
  const __th_45 = cons(xaR5aR2(3175088128n, 4n, 8n), __th_44);
  const __th_46 = cons(xaR5aR2(3175088128n, 3n, 1n), __th_45);
  const __th_47 = cons(xaR5aR3(1847591936n, 0n, 0n, 1n), __th_46);
  const __th_48 = cons(xaR5aR3(1847591936n, 2n, 2n, 4n), __th_47);
  const __th_49 = cons(xaR5aR3(1847591936n, 0n, 0n, 2n), __th_48);
  const __th_50 = cons([sym("v-add"), sym("b16"), 0n, 0n, 3n], __th_49);
  const __th_51 = cons(xaR5aR2(3170893824n, 0n, 1n), __th_50);
  const __th_52 = cons([sym("add-i"), 1n, 1n, 4n], __th_51);
  const __th_53 = cons([sym("add-i"), 2n, 2n, 4n], __th_52);
  const __th_54 = cons([sym("sub-i"), 3n, 3n, 1n], __th_53);
  const __th_55 = cons([sym("cbnz"), 3n, ".Lr5v_m10lp"], __th_54);
  const __th_56 = cons([sym("b"), ".Lr5v_ret"], __th_55);
  const __th_57 = cons([sym("lbl"), ".Lr5v_m12"], __th_56);
  const __th_58 = cons([sym("mov-rr"), 0n, 3n], __th_57);
  const __th_59 = cons([sym("sub-i"), 8n, 1n, 4n], __th_58);
  const __th_60 = cons(xaR5aR2(3175088128n, 0n, 8n), __th_59);
  const __th_61 = cons([sym("lbl"), ".Lr5v_m12lp"], __th_60);
  const __th_62 = cons(xaR5aR2(3175088128n, 1n, 2n), __th_61);
  const __th_63 = cons([sym("add-i"), 8n, 2n, 4n], __th_62);
  const __th_64 = cons(xaR5aR2(3175088128n, 2n, 8n), __th_63);
  const __th_65 = cons(xaR5aR2(3175088128n, 3n, 1n), __th_64);
  const __th_66 = cons(xaR5aR2(789095424n, 0n, 0n), __th_65);
  const __th_67 = cons(xaR5aR2(789095424n, 1n, 1n), __th_66);
  const __th_68 = cons(xaR5aR2(789095424n, 2n, 2n), __th_67);
  const __th_69 = cons([sym("v-add"), sym("h8"), 0n, 0n, 2n], __th_68);
  const __th_70 = cons([sym("v-sub"), sym("h8"), 0n, 0n, 1n], __th_69);
  const __th_71 = cons(xaR5aR2(773924864n, 0n, 0n), __th_70);
  const __th_72 = cons([sym("v-add"), sym("b16"), 0n, 0n, 3n], __th_71);
  const __th_73 = cons(xaR5aR2(3170893824n, 0n, 1n), __th_72);
  const __th_74 = cons([sym("add-i"), 1n, 1n, 4n], __th_73);
  const __th_75 = cons([sym("add-i"), 2n, 2n, 4n], __th_74);
  const __th_76 = cons([sym("sub-i"), 3n, 3n, 1n], __th_75);
  const __th_77 = cons([sym("cbnz"), 3n, ".Lr5v_m12lp"], __th_76);
  const __th_78 = cons([sym("b"), ".Lr5v_ret"], __th_77);
  const __th_79 = cons([sym("lbl"), ".Lr5v_m13"], __th_78);
  const __th_80 = cons([sym("mov-rr"), 0n, 3n], __th_79);
  const __th_81 = cons([sym("sub-i"), 8n, 1n, 4n], __th_80);
  const __th_82 = cons(xaR5aR2(3175088128n, 0n, 8n), __th_81);
  const __th_83 = cons([sym("lbl"), ".Lr5v_m13lp"], __th_82);
  const __th_84 = cons(xaR5aR2(3175088128n, 1n, 2n), __th_83);
  const __th_85 = cons([sym("add-i"), 8n, 2n, 4n], __th_84);
  const __th_86 = cons(xaR5aR2(3175088128n, 2n, 8n), __th_85);
  const __th_87 = cons(xaR5aR2(3175088128n, 3n, 1n), __th_86);
  const __th_88 = cons(xaR5aR3(1847591936n, 0n, 0n, 2n), __th_87);
  const __th_89 = cons(xaR5aR2(789095424n, 0n, 0n), __th_88);
  const __th_90 = cons(xaR5aR2(789095424n, 1n, 1n), __th_89);
  const __th_91 = cons([sym("v-sub"), sym("h8"), 4n, 0n, 1n], __th_90);
  const __th_92 = cons([sym("v-ushr"), sym("h8"), 5n, 4n, 15n], __th_91);
  const __th_93 = cons([sym("v-add"), sym("h8"), 4n, 4n, 5n], __th_92);
  const __th_94 = cons([sym("v-sshr"), sym("h8"), 4n, 4n, 1n], __th_93);
  const __th_95 = cons([sym("v-add"), sym("h8"), 0n, 0n, 4n], __th_94);
  const __th_96 = cons(xaR5aR2(773924864n, 0n, 0n), __th_95);
  const __th_97 = cons([sym("v-add"), sym("b16"), 0n, 0n, 3n], __th_96);
  const __th_98 = cons(xaR5aR2(3170893824n, 0n, 1n), __th_97);
  const __th_99 = cons([sym("add-i"), 1n, 1n, 4n], __th_98);
  const __th_100 = cons([sym("add-i"), 2n, 2n, 4n], __th_99);
  const __th_101 = cons([sym("sub-i"), 3n, 3n, 1n], __th_100);
  const __th_102 = cons([sym("cbnz"), 3n, ".Lr5v_m13lp"], __th_101);
  return cons([sym("b"), ".Lr5v_ret"], __th_102);
}

/**
 * Emit `rt_r5_vp8l_xform_hw(x0=opm, x1=dp, x2=pp, x3=px) -> x0=done`.
 * NEON op 0 (SubtractGreen), parallel ops 2/3/4/8/9 (4px/iter), and ALL serial ops 1,5,6,7,10,11,12,13.
 */
// local
function xaR5aVp8lXformIr(lbl: unknown): unknown {
  const a0 = (() => {
    const __th_1 = [[sym("lbl"), lbl]];
    return cons([sym("sub-i"), 31n, 31n, 16n], __th_1);
  })();
  return reverse(
    (() => {
      const __th_1 = a0;
      const __th_2 = cons([sym("ubfm"), 0n, 0n, 0n, 7n], __th_1);
      const __th_3 = cons([sym("cmp-i"), 0n, 0n], __th_2);
      const __th_4 = cons([sym("bcond"), "eq", ".Lr5v_g"], __th_3);
      const __th_5 = cons([sym("cmp-i"), 0n, 14n], __th_4);
      const __th_6 = cons([sym("bcond"), "eq", ".Lr5v_cc"], __th_5);
      const __th_7 = cons([sym("cmp-i"), 0n, 11n], __th_6);
      const __th_8 = cons([sym("bcond"), "eq", ".Lr5v_m11"], __th_7);
      const __th_9 = cons([sym("cmp-i"), 0n, 1n], __th_8);
      const __th_10 = cons([sym("bcond"), "eq", ".Lr5v_m1"], __th_9);
      const __th_11 = cons([sym("cmp-i"), 0n, 7n], __th_10);
      const __th_12 = cons([sym("bcond"), "eq", ".Lr5v_m7"], __th_11);
      const __th_13 = cons([sym("cmp-i"), 0n, 5n], __th_12);
      const __th_14 = cons([sym("bcond"), "eq", ".Lr5v_m5"], __th_13);
      const __th_15 = cons([sym("cmp-i"), 0n, 6n], __th_14);
      const __th_16 = cons([sym("bcond"), "eq", ".Lr5v_m6"], __th_15);
      const __th_17 = cons([sym("cmp-i"), 0n, 10n], __th_16);
      const __th_18 = cons([sym("bcond"), "eq", ".Lr5v_m10"], __th_17);
      const __th_19 = cons([sym("cmp-i"), 0n, 12n], __th_18);
      const __th_20 = cons([sym("bcond"), "eq", ".Lr5v_m12"], __th_19);
      const __th_21 = cons([sym("cmp-i"), 0n, 13n], __th_20);
      const __th_22 = cons([sym("bcond"), "eq", ".Lr5v_m13"], __th_21);
      const __th_23 = cons([sym("cmp-i"), 0n, 2n], __th_22);
      const __th_24 = cons([sym("bcond"), "eq", ".Lr5v_m2"], __th_23);
      const __th_25 = cons([sym("cmp-i"), 0n, 3n], __th_24);
      const __th_26 = cons([sym("bcond"), "eq", ".Lr5v_m3"], __th_25);
      const __th_27 = cons([sym("cmp-i"), 0n, 4n], __th_26);
      const __th_28 = cons([sym("bcond"), "eq", ".Lr5v_vec"], __th_27);
      const __th_29 = cons([sym("cmp-i"), 0n, 8n], __th_28);
      const __th_30 = cons([sym("bcond"), "eq", ".Lr5v_avg"], __th_29);
      const __th_31 = cons([sym("cmp-i"), 0n, 9n], __th_30);
      const __th_32 = cons([sym("bcond"), "eq", ".Lr5v_m9"], __th_31);
      const __th_33 = cons([sym("b"), ".Lr5v_zero"], __th_32);
      const __th_34 = cons([sym("lbl"), ".Lr5v_m2"], __th_33);
      const __th_35 = cons([sym("add-i"), 2n, 2n, 4n], __th_34);
      const __th_36 = cons([sym("b"), ".Lr5v_vec"], __th_35);
      const __th_37 = cons([sym("lbl"), ".Lr5v_m3"], __th_36);
      const __th_38 = cons([sym("add-i"), 2n, 2n, 8n], __th_37);
      const __th_39 = cons([sym("b"), ".Lr5v_vec"], __th_38);
      const __th_40 = cons([sym("lbl"), ".Lr5v_m9"], __th_39);
      const __th_41 = cons([sym("add-i"), 2n, 2n, 4n], __th_40);
      const __th_42 = cons([sym("b"), ".Lr5v_avg"], __th_41);
      const __th_43 = cons([sym("lbl"), ".Lr5v_g"], __th_42);
      const __th_44 = cons([sym("cmp-i"), 3n, 4n], __th_43);
      const __th_45 = cons([sym("bcond"), "lo", ".Lr5v_zero"], __th_44);
      const __th_46 = cons([sym("movz"), 5n, 65281n, 0n], __th_45);
      const __th_47 = cons([sym("movk"), 5n, 65281n, 1n], __th_46);
      const __th_48 = cons([sym("movk"), 5n, 65285n, 2n], __th_47);
      const __th_49 = cons([sym("movk"), 5n, 65285n, 3n], __th_48);
      const __th_50 = cons([sym("movz"), 6n, 65289n, 0n], __th_49);
      const __th_51 = cons([sym("movk"), 6n, 65289n, 1n], __th_50);
      const __th_52 = cons([sym("movk"), 6n, 65293n, 2n], __th_51);
      const __th_53 = cons([sym("movk"), 6n, 65293n, 3n], __th_52);
      const __th_54 = cons([sym("str-x"), 5n, 31n, 0n], __th_53);
      const __th_55 = cons([sym("str-x"), 6n, 31n, 8n], __th_54);
      const __th_56 = cons([sym("ldr-q"), 2n, 31n, 0n], __th_55);
      const __th_57 = cons([sym("ubfm"), 7n, 3n, 2n, 63n], __th_56);
      const __th_58 = cons([sym("ubfm"), 7n, 7n, 62n, 61n], __th_57);
      const __th_59 = cons([sym("mov-rr"), 0n, 7n], __th_58);
      const __th_60 = cons([sym("lbl"), ".Lr5v_glp"], __th_59);
      const __th_61 = cons([sym("ldr-q"), 0n, 1n, 0n], __th_60);
      const __th_62 = cons(xaR5aR3(1308622848n, 1n, 0n, 2n), __th_61);
      const __th_63 = cons([sym("v-add"), sym("b16"), 0n, 0n, 1n], __th_62);
      const __th_64 = cons(xaR5aR2(1015088128n, 0n, 1n), __th_63);
      const __th_65 = cons([sym("sub-i"), 7n, 7n, 4n], __th_64);
      const __th_66 = cons([sym("cbnz"), 7n, ".Lr5v_glp"], __th_65);
      const __th_67 = cons([sym("b"), ".Lr5v_ret"], __th_66);
      const __th_68 = cons([sym("lbl"), ".Lr5v_cc"], __th_67);
      const __th_69 = cons([sym("cmp-i"), 3n, 4n], __th_68);
      const __th_70 = cons([sym("bcond"), "lo", ".Lr5v_zero"], __th_69);
      const __th_71 = cons([sym("ldr-b"), 5n, 2n, 0n], __th_70);
      const __th_72 = cons([sym("sbfm"), 5n, 5n, 0n, 7n], __th_71);
      const __th_73 = cons([sym("ubfm"), 5n, 5n, 0n, 15n], __th_72);
      const __th_74 = cons(xaR5aR2(1308888064n, 3n, 5n), __th_73);
      const __th_75 = cons([sym("ldr-b"), 5n, 2n, 1n], __th_74);
      const __th_76 = cons([sym("sbfm"), 5n, 5n, 0n, 7n], __th_75);
      const __th_77 = cons([sym("ubfm"), 5n, 5n, 0n, 15n], __th_76);
      const __th_78 = cons(xaR5aR2(1308888064n, 4n, 5n), __th_77);
      const __th_79 = cons([sym("ldr-b"), 5n, 2n, 2n], __th_78);
      const __th_80 = cons([sym("sbfm"), 5n, 5n, 0n, 7n], __th_79);
      const __th_81 = cons([sym("ubfm"), 5n, 5n, 0n, 15n], __th_80);
      const __th_82 = cons(xaR5aR2(1308888064n, 5n, 5n), __th_81);
      const __th_83 = cons([sym("movz"), 5n, 255n, 1n], __th_82);
      const __th_84 = cons(xaR5aR2(1308888064n, 6n, 5n), __th_83);
      const __th_85 = cons([sym("movz"), 5n, 255n, 0n], __th_84);
      const __th_86 = cons(xaR5aR2(1308888064n, 7n, 5n), __th_85);
      const __th_87 = cons([sym("ubfm"), 7n, 3n, 2n, 63n], __th_86);
      const __th_88 = cons([sym("ubfm"), 7n, 7n, 62n, 61n], __th_87);
      const __th_89 = cons([sym("mov-rr"), 0n, 7n], __th_88);
      const __th_90 = cons([sym("lbl"), ".Lr5v_cclp"], __th_89);
      const __th_91 = cons([sym("ldr-q"), 0n, 1n, 0n], __th_90);
      const __th_92 = cons(xaR5aR2(1326973952n, 1n, 0n), __th_91);
      const __th_93 = cons(xaR5aR3(1314954240n, 2n, 1n, 3n), __th_92);
      const __th_94 = cons(xaR5aR2(1327170560n, 2n, 2n), __th_93);
      const __th_95 = cons(xaR5aR2(1328567296n, 2n, 2n), __th_94);
      const __th_96 = cons(xaR5aR3(1310727168n, 2n, 2n, 6n), __th_95);
      const __th_97 = cons([sym("v-add"), sym("b16"), 0n, 0n, 2n], __th_96);
      const __th_98 = cons(xaR5aR3(1314954240n, 1n, 1n, 4n), __th_97);
      const __th_99 = cons(xaR5aR2(1327170560n, 1n, 1n), __th_98);
      const __th_100 = cons(xaR5aR2(1326994432n, 2n, 0n), __th_99);
      const __th_101 = cons(xaR5aR2(1326973952n, 2n, 2n), __th_100);
      const __th_102 = cons(xaR5aR2(1865417728n, 2n, 2n), __th_101);
      const __th_103 = cons(xaR5aR3(1314954240n, 2n, 2n, 5n), __th_102);
      const __th_104 = cons(xaR5aR2(1327170560n, 2n, 2n), __th_103);
      const __th_105 = cons(xaR5aR3(1314948096n, 1n, 1n, 2n), __th_104);
      const __th_106 = cons(xaR5aR3(1310727168n, 1n, 1n, 7n), __th_105);
      const __th_107 = cons([sym("v-add"), sym("b16"), 0n, 0n, 1n], __th_106);
      const __th_108 = cons(xaR5aR2(1015088128n, 0n, 1n), __th_107);
      const __th_109 = cons([sym("sub-i"), 7n, 7n, 4n], __th_108);
      const __th_110 = cons([sym("cbnz"), 7n, ".Lr5v_cclp"], __th_109);
      const __th_111 = cons([sym("b"), ".Lr5v_ret"], __th_110);
      const __th_112 = cons([sym("lbl"), ".Lr5v_vec"], __th_111);
      const __th_113 = cons([sym("cmp-i"), 3n, 4n], __th_112);
      const __th_114 = cons([sym("bcond"), "lo", ".Lr5v_zero"], __th_113);
      const __th_115 = cons([sym("ubfm"), 7n, 3n, 2n, 63n], __th_114);
      const __th_116 = cons([sym("ubfm"), 7n, 7n, 62n, 61n], __th_115);
      const __th_117 = cons([sym("mov-rr"), 0n, 7n], __th_116);
      const __th_118 = cons([sym("lbl"), ".Lr5v_veclp"], __th_117);
      const __th_119 = cons([sym("ldr-q"), 0n, 1n, 0n], __th_118);
      const __th_120 = cons(xaR5aR2(1019282432n, 1n, 2n), __th_119);
      const __th_121 = cons([sym("v-add"), sym("b16"), 0n, 0n, 1n], __th_120);
      const __th_122 = cons(xaR5aR2(1015088128n, 0n, 1n), __th_121);
      const __th_123 = cons([sym("sub-i"), 7n, 7n, 4n], __th_122);
      const __th_124 = cons([sym("cbnz"), 7n, ".Lr5v_veclp"], __th_123);
      const __th_125 = cons([sym("b"), ".Lr5v_ret"], __th_124);
      const __th_126 = cons([sym("lbl"), ".Lr5v_avg"], __th_125);
      const __th_127 = cons([sym("cmp-i"), 3n, 4n], __th_126);
      const __th_128 = cons([sym("bcond"), "lo", ".Lr5v_zero"], __th_127);
      const __th_129 = cons([sym("ubfm"), 7n, 3n, 2n, 63n], __th_128);
      const __th_130 = cons([sym("ubfm"), 7n, 7n, 62n, 61n], __th_129);
      const __th_131 = cons([sym("mov-rr"), 0n, 7n], __th_130);
      const __th_132 = cons([sym("lbl"), ".Lr5v_avglp"], __th_131);
      const __th_133 = cons([sym("ldr-q"), 0n, 1n, 0n], __th_132);
      const __th_134 = cons([sym("ldr-q"), 1n, 2n, 0n], __th_133);
      const __th_135 = cons([sym("ldur-q"), 2n, 2n, 4n], __th_134);
      const __th_136 = cons(xaR5aR3(1847591936n, 1n, 1n, 2n), __th_135);
      const __th_137 = cons([sym("v-add"), sym("b16"), 0n, 0n, 1n], __th_136);
      const __th_138 = cons(xaR5aR2(1015088128n, 0n, 1n), __th_137);
      const __th_139 = cons([sym("add-i"), 2n, 2n, 16n], __th_138);
      const __th_140 = cons([sym("sub-i"), 7n, 7n, 4n], __th_139);
      const __th_141 = cons([sym("cbnz"), 7n, ".Lr5v_avglp"], __th_140);
      const __th_142 = cons([sym("b"), ".Lr5v_ret"], __th_141);
      const __th_143 = cons([sym("lbl"), ".Lr5v_m11"], __th_142);
      const __th_144 = cons([sym("mov-rr"), 0n, 3n], __th_143);
      const __th_145 = cons([sym("sub-i"), 8n, 1n, 4n], __th_144);
      const __th_146 = cons(xaR5aR2(3175088128n, 0n, 8n), __th_145);
      const __th_147 = cons([sym("lbl"), ".Lr5v_m11lp"], __th_146);
      const __th_148 = cons(xaR5aR2(3175088128n, 1n, 2n), __th_147);
      const __th_149 = cons([sym("add-i"), 8n, 2n, 4n], __th_148);
      const __th_150 = cons(xaR5aR2(3175088128n, 2n, 8n), __th_149);
      const __th_151 = cons(xaR5aR2(3175088128n, 3n, 1n), __th_150);
      const __th_152 = cons(xaR5aR3(1847620608n, 4n, 2n, 1n), __th_151);
      const __th_153 = cons(xaR5aR2(774912000n, 4n, 4n), __th_152);
      const __th_154 = cons([sym("v-umov-s"), 9n, 4n, 0n], __th_153);
      const __th_155 = cons(xaR5aR3(1847620608n, 5n, 0n, 1n), __th_154);
      const __th_156 = cons(xaR5aR2(774912000n, 5n, 5n), __th_155);
      const __th_157 = cons([sym("v-umov-s"), 10n, 5n, 0n], __th_156);
      const __th_158 = cons([sym("cmp-r"), 9n, 10n], __th_157);
      const __th_159 = cons([sym("bcond"), "lo", ".Lr5v_m11l"], __th_158);
      const __th_160 = cons([sym("v-mov"), 0n, 2n], __th_159);
      const __th_161 = cons([sym("lbl"), ".Lr5v_m11l"], __th_160);
      const __th_162 = cons([sym("v-add"), sym("b16"), 0n, 0n, 3n], __th_161);
      const __th_163 = cons(xaR5aR2(3170893824n, 0n, 1n), __th_162);
      const __th_164 = cons([sym("add-i"), 1n, 1n, 4n], __th_163);
      const __th_165 = cons([sym("add-i"), 2n, 2n, 4n], __th_164);
      const __th_166 = cons([sym("sub-i"), 3n, 3n, 1n], __th_165);
      const __th_167 = cons([sym("cbnz"), 3n, ".Lr5v_m11lp"], __th_166);
      const __th_168 = cons([sym("b"), ".Lr5v_ret"], __th_167);
      const __th_169 = cons([sym("lbl"), ".Lr5v_m1"], __th_168);
      const __th_170 = cons([sym("mov-rr"), 0n, 3n], __th_169);
      const __th_171 = cons([sym("sub-i"), 8n, 1n, 4n], __th_170);
      const __th_172 = cons(xaR5aR2(3175088128n, 0n, 8n), __th_171);
      const __th_173 = cons([sym("lbl"), ".Lr5v_m1lp"], __th_172);
      const __th_174 = cons(xaR5aR2(3175088128n, 1n, 1n), __th_173);
      const __th_175 = cons([sym("v-add"), sym("b16"), 0n, 0n, 1n], __th_174);
      const __th_176 = cons(xaR5aR2(3170893824n, 0n, 1n), __th_175);
      const __th_177 = cons([sym("add-i"), 1n, 1n, 4n], __th_176);
      const __th_178 = cons([sym("sub-i"), 3n, 3n, 1n], __th_177);
      const __th_179 = cons([sym("cbnz"), 3n, ".Lr5v_m1lp"], __th_178);
      const __th_180 = cons([sym("b"), ".Lr5v_ret"], __th_179);
      const __th_181 = cons([sym("lbl"), ".Lr5v_m7"], __th_180);
      const __th_182 = cons([sym("mov-rr"), 0n, 3n], __th_181);
      const __th_183 = cons([sym("sub-i"), 8n, 1n, 4n], __th_182);
      const __th_184 = cons(xaR5aR2(3175088128n, 0n, 8n), __th_183);
      const __th_185 = cons([sym("lbl"), ".Lr5v_m7lp"], __th_184);
      const __th_186 = cons([sym("add-i"), 8n, 2n, 4n], __th_185);
      const __th_187 = cons(xaR5aR2(3175088128n, 1n, 8n), __th_186);
      const __th_188 = cons(xaR5aR2(3175088128n, 2n, 1n), __th_187);
      const __th_189 = cons(xaR5aR3(1847591936n, 0n, 0n, 1n), __th_188);
      const __th_190 = cons([sym("v-add"), sym("b16"), 0n, 0n, 2n], __th_189);
      const __th_191 = cons(xaR5aR2(3170893824n, 0n, 1n), __th_190);
      const __th_192 = cons([sym("add-i"), 1n, 1n, 4n], __th_191);
      const __th_193 = cons([sym("add-i"), 2n, 2n, 4n], __th_192);
      const __th_194 = cons([sym("sub-i"), 3n, 3n, 1n], __th_193);
      const __th_195 = cons([sym("cbnz"), 3n, ".Lr5v_m7lp"], __th_194);
      const __th_196 = cons([sym("b"), ".Lr5v_ret"], __th_195);
      const __th_197 = xaR5aVp8lExtOnto(__th_196);
      const __th_198 = cons([sym("lbl"), ".Lr5v_zero"], __th_197);
      const __th_199 = cons([sym("movz"), 0n, 0n, 0n], __th_198);
      const __th_200 = cons([sym("lbl"), ".Lr5v_ret"], __th_199);
      const __th_201 = cons([sym("add-i"), 31n, 31n, 16n], __th_200);
      const __th_202 = cons([sym("str-x"), 31n, 28n, 224n], __th_201);
      return cons([sym("ret")], __th_202);
    })()
  );
}

/**
 * Emit `rt_r5_idct8x8_hw(x0=dp, x1=stride4, x2=cp, x3=mode) -> x0=1` (or `x0=0` if any |c| > 1023).
 * Uses 4-col NEON v-mul/v-mla in s4 (zero 16-bit pre-adds!) with exact Loeffler dot-product matrix.
 */
// local
function xaR5aIdct8x8Ir(lbl: unknown): unknown {
  const a0 = (() => {
    const __th_1 = [[sym("lbl"), lbl]];
    const __th_2 = cons([sym("sub-i"), 31n, 31n, 512n], __th_1);
    const __th_3 = cons([sym("add-i"), 4n, 31n, 256n], __th_2);
    const __th_4 = cons([sym("mov-rr"), 5n, 2n], __th_3);
    const __th_5 = cons([sym("movz"), 6n, 64n, 0n], __th_4);
    const __th_6 = cons([sym("movz"), 8n, 0n, 0n], __th_5);
    const __th_7 = cons([sym("lbl"), ".Lr5i_ld"], __th_6);
    const __th_8 = cons([sym("ldr-x"), 7n, 5n, 0n], __th_7);
    const __th_9 = cons([sym("add-i"), 9n, 7n, 1024n], __th_8);
    const __th_10 = cons([sym("orr-r"), 8n, 8n, 9n], __th_9);
    const __th_11 = cons([sym("str-w"), 7n, 4n, 0n], __th_10);
    const __th_12 = cons([sym("add-i"), 5n, 5n, 8n], __th_11);
    const __th_13 = cons([sym("add-i"), 4n, 4n, 4n], __th_12);
    const __th_14 = cons([sym("sub-i"), 6n, 6n, 1n], __th_13);
    const __th_15 = cons([sym("cbnz"), 6n, ".Lr5i_ld"], __th_14);
    const __th_16 = cons([sym("ubfm"), 8n, 8n, 11n, 63n], __th_15);
    return cons([sym("cbnz"), 8n, ".Lr5i_fail"], __th_16);
  })();
  const a1 = xaR5aIdctPassOnto(a0, ".Lr5i_p1", 256n, 0n, 1024n, 11n);
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("movz"), 6n, 0n, 0n], __th_1);
    const __th_3 = cons([sym("lbl"), ".Lr5i_tr"], __th_2);
    const __th_4 = cons([sym("ubfm"), 7n, 6n, 3n, 5n], __th_3);
    const __th_5 = cons([sym("ubfm"), 8n, 6n, 0n, 2n], __th_4);
    const __th_6 = cons([sym("ubfm"), 9n, 6n, 62n, 61n], __th_5);
    const __th_7 = cons([sym("add-i"), 10n, 31n, 0n], __th_6);
    const __th_8 = cons([sym("add-r"), 10n, 10n, 9n], __th_7);
    const __th_9 = cons([sym("ldr-w"), 11n, 10n, 0n], __th_8);
    const __th_10 = cons([sym("ubfm"), 12n, 8n, 61n, 60n], __th_9);
    const __th_11 = cons([sym("add-r"), 12n, 12n, 7n], __th_10);
    const __th_12 = cons([sym("ubfm"), 12n, 12n, 62n, 61n], __th_11);
    const __th_13 = cons([sym("add-i"), 10n, 31n, 256n], __th_12);
    const __th_14 = cons([sym("add-r"), 10n, 10n, 12n], __th_13);
    const __th_15 = cons([sym("str-w"), 11n, 10n, 0n], __th_14);
    const __th_16 = cons([sym("add-i"), 6n, 6n, 1n], __th_15);
    const __th_17 = cons([sym("cmp-i"), 6n, 64n], __th_16);
    return cons([sym("bcond"), "lo", ".Lr5i_tr"], __th_17);
  })();
  const a3 = xaR5aIdctPassOnto(a2, ".Lr5i_p2", 256n, 0n, 131072n, 18n);
  return reverse(
    (() => {
      const __th_1 = a3;
      const __th_2 = cons([sym("ubfm"), 1n, 1n, 62n, 61n], __th_1);
      const __th_3 = cons([sym("movz"), 6n, 0n, 0n], __th_2);
      const __th_4 = cons([sym("lbl"), ".Lr5i_st"], __th_3);
      const __th_5 = cons([sym("movz"), 7n, 0n, 0n], __th_4);
      const __th_6 = cons([sym("lbl"), ".Lr5i_stc"], __th_5);
      const __th_7 = cons([sym("ubfm"), 8n, 7n, 61n, 60n], __th_6);
      const __th_8 = cons([sym("add-r"), 8n, 8n, 6n], __th_7);
      const __th_9 = cons([sym("ubfm"), 8n, 8n, 62n, 61n], __th_8);
      const __th_10 = cons([sym("add-i"), 9n, 31n, 0n], __th_9);
      const __th_11 = cons([sym("add-r"), 9n, 9n, 8n], __th_10);
      const __th_12 = cons([sym("ldr-w"), 10n, 9n, 0n], __th_11);
      const __th_13 = cons([sym("sbfm"), 10n, 10n, 0n, 31n], __th_12);
      const __th_14 = cons([sym("add-i"), 10n, 10n, 128n], __th_13);
      const __th_15 = cons([sym("cmp-i"), 10n, 0n], __th_14);
      const __th_16 = cons([sym("bcond"), "ge", ".Lr5i_hi"], __th_15);
      const __th_17 = cons([sym("movz"), 10n, 0n, 0n], __th_16);
      const __th_18 = cons([sym("lbl"), ".Lr5i_hi"], __th_17);
      const __th_19 = cons([sym("cmp-i"), 10n, 255n], __th_18);
      const __th_20 = cons([sym("bcond"), "le", ".Lr5i_ok"], __th_19);
      const __th_21 = cons([sym("movz"), 10n, 255n, 0n], __th_20);
      const __th_22 = cons([sym("lbl"), ".Lr5i_ok"], __th_21);
      const __th_23 = cons([sym("add-r"), 11n, 0n, 7n], __th_22);
      const __th_24 = cons([sym("str-b"), 10n, 11n, 0n], __th_23);
      const __th_25 = cons([sym("add-i"), 7n, 7n, 1n], __th_24);
      const __th_26 = cons([sym("cmp-i"), 7n, 8n], __th_25);
      const __th_27 = cons([sym("bcond"), "lo", ".Lr5i_stc"], __th_26);
      const __th_28 = cons([sym("add-r"), 0n, 0n, 1n], __th_27);
      const __th_29 = cons([sym("add-i"), 6n, 6n, 1n], __th_28);
      const __th_30 = cons([sym("cmp-i"), 6n, 8n], __th_29);
      const __th_31 = cons([sym("bcond"), "lo", ".Lr5i_st"], __th_30);
      const __th_32 = cons([sym("movz"), 0n, 1n, 0n], __th_31);
      const __th_33 = cons([sym("b"), ".Lr5i_ret"], __th_32);
      const __th_34 = cons([sym("lbl"), ".Lr5i_fail"], __th_33);
      const __th_35 = cons([sym("movz"), 0n, 0n, 0n], __th_34);
      const __th_36 = cons([sym("lbl"), ".Lr5i_ret"], __th_35);
      const __th_37 = cons([sym("add-i"), 31n, 31n, 512n], __th_36);
      const __th_38 = cons([sym("str-x"), 31n, 28n, 224n], __th_37);
      return cons([sym("ret")], __th_38);
    })()
  );
}

/** Helper: load signed 16-bit immediate c into GPR x14 and broadcast to NEON v28.4s. */
// local
function xaR5aDupS4(vreg: unknown, c: unknown, acc: unknown): unknown {
  const a0 = (
    (c >= 0n)
      ? cons([sym("movz"), 14n, c, 0n], acc)
      : cons([sym("movn"), 14n, ((0n - c) - 1n), 0n], acc)
  );
  return cons(xaR5aR2(1308888064n, vreg, 14n), a0);
}

/** Helper: compute 4-term s4 dot product dst = c0*r0 + c1*r1 + c2*r2 + c3*r3 (uses v28, x14). */
// local
function xaR5aS4Dot4(acc: unknown, dst: unknown, r0: unknown, c0: unknown, r1: unknown, c1: unknown, r2: unknown, c2: unknown, r3: unknown, c3: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaR5aDupS4(28n, c0, __th_1);
  const __th_3 = cons([sym("v-mul"), sym("s4"), dst, r0, 28n], __th_2);
  const __th_4 = xaR5aDupS4(28n, c1, __th_3);
  const __th_5 = cons([sym("v-mla"), sym("s4"), dst, r1, 28n], __th_4);
  const __th_6 = xaR5aDupS4(28n, c2, __th_5);
  const __th_7 = cons([sym("v-mla"), sym("s4"), dst, r2, 28n], __th_6);
  const __th_8 = xaR5aDupS4(28n, c3, __th_7);
  return cons([sym("v-mla"), sym("s4"), dst, r3, 28n], __th_8);
}

/**
 * Emit one NEON 8-col (2 x 4-col) exact s4 IDCT pass from [sp+in-off] to [sp+out-off] with (bias, shift).
 * Uses ARMv8 sshr.4s (0x4F200400 | (32-shift)<<16) for exact arithmetic right shift!
 */
// local
function xaR5aIdctPassOnto(acc: unknown, pfx: unknown, inOff: unknown, outOff: unknown, bias: unknown, shift: unknown): unknown {
  const sshrBase = (1327498240n | al_wrap((al_wrap((32n - shift)) << 16n)));
  const lhead = (pfx + "_h");
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("movz"), 6n, 0n, 0n], __th_1);
    const __th_3 = cons([sym("lbl"), lhead], __th_2);
    const __th_4 = cons([sym("add-i"), 7n, 31n, inOff], __th_3);
    const __th_5 = cons([sym("add-r"), 7n, 7n, 6n], __th_4);
    const __th_6 = cons([sym("ldr-q"), 0n, 7n, 0n], __th_5);
    const __th_7 = cons([sym("ldr-q"), 1n, 7n, 32n], __th_6);
    const __th_8 = cons([sym("ldr-q"), 2n, 7n, 64n], __th_7);
    const __th_9 = cons([sym("ldr-q"), 3n, 7n, 96n], __th_8);
    const __th_10 = cons([sym("ldr-q"), 4n, 7n, 128n], __th_9);
    const __th_11 = cons([sym("ldr-q"), 5n, 7n, 160n], __th_10);
    const __th_12 = cons([sym("ldr-q"), 6n, 7n, 192n], __th_11);
    const __th_13 = cons([sym("ldr-q"), 7n, 7n, 224n], __th_12);
    const __th_14 = cons([sym("v-add"), sym("s4"), 16n, 0n, 4n], __th_13);
    const __th_15 = cons([sym("v-sub"), sym("s4"), 17n, 0n, 4n], __th_14);
    const __th_16 = xaR5aDupS4(28n, 8192n, __th_15);
    const __th_17 = cons([sym("v-mul"), sym("s4"), 16n, 16n, 28n], __th_16);
    const __th_18 = cons([sym("v-mul"), sym("s4"), 17n, 17n, 28n], __th_17);
    const __th_19 = xaR5aDupS4(28n, 4433n, __th_18);
    const __th_20 = cons([sym("v-mul"), sym("s4"), 18n, 2n, 28n], __th_19);
    const __th_21 = cons([sym("v-mul"), sym("s4"), 19n, 6n, 28n], __th_20);
    const __th_22 = xaR5aDupS4(28n, -10704n, __th_21);
    const __th_23 = cons([sym("v-mla"), sym("s4"), 18n, 6n, 28n], __th_22);
    const __th_24 = xaR5aDupS4(28n, 10703n, __th_23);
    const __th_25 = cons([sym("v-mla"), sym("s4"), 19n, 2n, 28n], __th_24);
    const __th_26 = cons([sym("v-add"), sym("s4"), 20n, 16n, 19n], __th_25);
    const __th_27 = cons([sym("v-sub"), sym("s4"), 21n, 16n, 19n], __th_26);
    const __th_28 = cons([sym("v-add"), sym("s4"), 22n, 17n, 18n], __th_27);
    return cons([sym("v-sub"), sym("s4"), 23n, 17n, 18n], __th_28);
  })();
  const a1 = xaR5aS4Dot4(a0, 24n, 7n, -11363n, 5n, 9633n, 3n, -6436n, 1n, 2260n);
  const a2 = xaR5aS4Dot4(a1, 25n, 7n, 9633n, 5n, 2261n, 3n, -11362n, 1n, 6437n);
  const a3 = xaR5aS4Dot4(a2, 26n, 7n, -6436n, 5n, -11362n, 3n, -2259n, 1n, 9633n);
  const a4 = xaR5aS4Dot4(a3, 27n, 7n, 2260n, 5n, 6437n, 3n, 9633n, 1n, 11363n);
  const a5 = (() => {
    const b0 = (
      (bias <= 65535n)
        ? cons([sym("movz"), 14n, bias, 0n], a4)
        : cons([sym("movz"), 14n, (bias >> 16n), 1n], a4)
    );
    const __th_1 = b0;
    const __th_2 = cons(xaR5aR2(1308888064n, 28n, 14n), __th_1);
    const __th_3 = cons([sym("v-add"), sym("s4"), 20n, 20n, 28n], __th_2);
    const __th_4 = cons([sym("v-add"), sym("s4"), 21n, 21n, 28n], __th_3);
    const __th_5 = cons([sym("v-add"), sym("s4"), 22n, 22n, 28n], __th_4);
    return cons([sym("v-add"), sym("s4"), 23n, 23n, 28n], __th_5);
  })();
  const __th_1 = a5;
  const __th_2 = cons([sym("add-i"), 7n, 31n, outOff], __th_1);
  const __th_3 = cons([sym("add-r"), 7n, 7n, 6n], __th_2);
  const __th_4 = cons([sym("v-add"), sym("s4"), 0n, 20n, 27n], __th_3);
  const __th_5 = cons(xaR5aR2(sshrBase, 0n, 0n), __th_4);
  const __th_6 = cons([sym("str-q"), 0n, 7n, 0n], __th_5);
  const __th_7 = cons([sym("v-sub"), sym("s4"), 0n, 20n, 27n], __th_6);
  const __th_8 = cons(xaR5aR2(sshrBase, 0n, 0n), __th_7);
  const __th_9 = cons([sym("str-q"), 0n, 7n, 224n], __th_8);
  const __th_10 = cons([sym("v-add"), sym("s4"), 0n, 22n, 26n], __th_9);
  const __th_11 = cons(xaR5aR2(sshrBase, 0n, 0n), __th_10);
  const __th_12 = cons([sym("str-q"), 0n, 7n, 32n], __th_11);
  const __th_13 = cons([sym("v-sub"), sym("s4"), 0n, 22n, 26n], __th_12);
  const __th_14 = cons(xaR5aR2(sshrBase, 0n, 0n), __th_13);
  const __th_15 = cons([sym("str-q"), 0n, 7n, 192n], __th_14);
  const __th_16 = cons([sym("v-add"), sym("s4"), 0n, 23n, 25n], __th_15);
  const __th_17 = cons(xaR5aR2(sshrBase, 0n, 0n), __th_16);
  const __th_18 = cons([sym("str-q"), 0n, 7n, 64n], __th_17);
  const __th_19 = cons([sym("v-sub"), sym("s4"), 0n, 23n, 25n], __th_18);
  const __th_20 = cons(xaR5aR2(sshrBase, 0n, 0n), __th_19);
  const __th_21 = cons([sym("str-q"), 0n, 7n, 160n], __th_20);
  const __th_22 = cons([sym("v-add"), sym("s4"), 0n, 21n, 24n], __th_21);
  const __th_23 = cons(xaR5aR2(sshrBase, 0n, 0n), __th_22);
  const __th_24 = cons([sym("str-q"), 0n, 7n, 96n], __th_23);
  const __th_25 = cons([sym("v-sub"), sym("s4"), 0n, 21n, 24n], __th_24);
  const __th_26 = cons(xaR5aR2(sshrBase, 0n, 0n), __th_25);
  const __th_27 = cons([sym("str-q"), 0n, 7n, 128n], __th_26);
  const __th_28 = cons([sym("add-i"), 6n, 6n, 16n], __th_27);
  const __th_29 = cons([sym("cmp-i"), 6n, 32n], __th_28);
  return cons([sym("bcond"), "lo", lhead], __th_29);
}

/** Emit one NEON 8-col (2 x 4-col) exact s4 FDCT pass from [sp+in-off] to [sp+out-off] (Pass 1 when p2=nil, Pass 2 when p2=t). */
// local
function xaR5aFdctPassOnto(acc: unknown, pfx: unknown, inOff: unknown, outOff: unknown, p2: unknown): unknown {
  const bias = (al_truthy(p2) ? 16384n : 1024n);
  const sh = (al_truthy(p2) ? 15n : 11n);
  const sshrAc = (1327498240n | al_wrap((al_wrap((32n - sh)) << 16n)));
  const sshr2 = (1327498240n | al_wrap((30n << 16n)));
  const shl2 = (1327518720n | al_wrap((2n << 16n)));
  const lhead = (pfx + "_h");
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("movz"), 6n, 0n, 0n], __th_1);
    const __th_3 = cons([sym("lbl"), lhead], __th_2);
    const __th_4 = cons([sym("add-i"), 7n, 31n, inOff], __th_3);
    const __th_5 = cons([sym("add-r"), 7n, 7n, 6n], __th_4);
    const __th_6 = cons([sym("ldr-q"), 0n, 7n, 0n], __th_5);
    const __th_7 = cons([sym("ldr-q"), 1n, 7n, 32n], __th_6);
    const __th_8 = cons([sym("ldr-q"), 2n, 7n, 64n], __th_7);
    const __th_9 = cons([sym("ldr-q"), 3n, 7n, 96n], __th_8);
    const __th_10 = cons([sym("ldr-q"), 4n, 7n, 128n], __th_9);
    const __th_11 = cons([sym("ldr-q"), 5n, 7n, 160n], __th_10);
    const __th_12 = cons([sym("ldr-q"), 6n, 7n, 192n], __th_11);
    const __th_13 = cons([sym("ldr-q"), 7n, 7n, 224n], __th_12);
    const __th_14 = cons([sym("v-add"), sym("s4"), 16n, 0n, 7n], __th_13);
    const __th_15 = cons([sym("v-sub"), sym("s4"), 20n, 0n, 7n], __th_14);
    const __th_16 = cons([sym("v-add"), sym("s4"), 17n, 1n, 6n], __th_15);
    const __th_17 = cons([sym("v-sub"), sym("s4"), 21n, 1n, 6n], __th_16);
    const __th_18 = cons([sym("v-add"), sym("s4"), 18n, 2n, 5n], __th_17);
    const __th_19 = cons([sym("v-sub"), sym("s4"), 22n, 2n, 5n], __th_18);
    const __th_20 = cons([sym("v-add"), sym("s4"), 19n, 3n, 4n], __th_19);
    const __th_21 = cons([sym("v-sub"), sym("s4"), 23n, 3n, 4n], __th_20);
    const __th_22 = cons([sym("v-add"), sym("s4"), 0n, 16n, 19n], __th_21);
    const __th_23 = cons([sym("v-sub"), sym("s4"), 1n, 16n, 19n], __th_22);
    const __th_24 = cons([sym("v-add"), sym("s4"), 2n, 17n, 18n], __th_23);
    const __th_25 = cons([sym("v-sub"), sym("s4"), 3n, 17n, 18n], __th_24);
    const __th_26 = cons([sym("add-i"), 7n, 31n, outOff], __th_25);
    const __th_27 = cons([sym("add-r"), 7n, 7n, 6n], __th_26);
    const __th_28 = cons([sym("v-add"), sym("s4"), 4n, 0n, 2n], __th_27);
    return cons([sym("v-sub"), sym("s4"), 5n, 0n, 2n], __th_28);
  })();
  const a1 = (
    al_truthy(p2)
      ? (() => {
        const __th_1 = a0;
        const __th_2 = xaR5aDupS4(28n, 2n, __th_1);
        const __th_3 = cons([sym("v-add"), sym("s4"), 4n, 4n, 28n], __th_2);
        const __th_4 = cons([sym("v-add"), sym("s4"), 5n, 5n, 28n], __th_3);
        const __th_5 = cons(xaR5aR2(sshr2, 4n, 4n), __th_4);
        return cons(xaR5aR2(sshr2, 5n, 5n), __th_5);
      })()
      : (() => {
        const __th_1 = a0;
        const __th_2 = cons(xaR5aR2(shl2, 4n, 4n), __th_1);
        return cons(xaR5aR2(shl2, 5n, 5n), __th_2);
      })()
  );
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("str-q"), 4n, 7n, 0n], __th_1);
    const __th_3 = cons([sym("str-q"), 5n, 7n, 128n], __th_2);
    const __th_4 = xaR5aDupS4(28n, 4433n, __th_3);
    const __th_5 = cons([sym("v-mul"), sym("s4"), 4n, 3n, 28n], __th_4);
    const __th_6 = cons([sym("v-mul"), sym("s4"), 5n, 1n, 28n], __th_5);
    const __th_7 = xaR5aDupS4(28n, 10703n, __th_6);
    const __th_8 = cons([sym("v-mla"), sym("s4"), 4n, 1n, 28n], __th_7);
    const __th_9 = xaR5aDupS4(28n, -10704n, __th_8);
    const __th_10 = cons([sym("v-mla"), sym("s4"), 5n, 3n, 28n], __th_9);
    const __th_11 = xaR5aDupS4(28n, bias, __th_10);
    const __th_12 = cons([sym("v-add"), sym("s4"), 4n, 4n, 28n], __th_11);
    const __th_13 = cons([sym("v-add"), sym("s4"), 5n, 5n, 28n], __th_12);
    const __th_14 = cons(xaR5aR2(sshrAc, 4n, 4n), __th_13);
    const __th_15 = cons(xaR5aR2(sshrAc, 5n, 5n), __th_14);
    const __th_16 = cons([sym("str-q"), 4n, 7n, 64n], __th_15);
    return cons([sym("str-q"), 5n, 7n, 192n], __th_16);
  })();
  const a3 = xaR5aS4Dot4(a2, 24n, 23n, -11363n, 22n, 9633n, 21n, -6436n, 20n, 2260n);
  const a4 = xaR5aS4Dot4(a3, 25n, 23n, 9633n, 22n, 2261n, 21n, -11362n, 20n, 6437n);
  const a5 = xaR5aS4Dot4(a4, 26n, 23n, -6436n, 22n, -11362n, 21n, -2259n, 20n, 9633n);
  const a6 = xaR5aS4Dot4(a5, 27n, 23n, 2260n, 22n, 6437n, 21n, 9633n, 20n, 11363n);
  const __th_1 = a6;
  const __th_2 = xaR5aDupS4(28n, bias, __th_1);
  const __th_3 = cons([sym("v-add"), sym("s4"), 24n, 24n, 28n], __th_2);
  const __th_4 = cons(xaR5aR2(sshrAc, 24n, 24n), __th_3);
  const __th_5 = cons([sym("str-q"), 24n, 7n, 224n], __th_4);
  const __th_6 = cons([sym("v-add"), sym("s4"), 25n, 25n, 28n], __th_5);
  const __th_7 = cons(xaR5aR2(sshrAc, 25n, 25n), __th_6);
  const __th_8 = cons([sym("str-q"), 25n, 7n, 160n], __th_7);
  const __th_9 = cons([sym("v-add"), sym("s4"), 26n, 26n, 28n], __th_8);
  const __th_10 = cons(xaR5aR2(sshrAc, 26n, 26n), __th_9);
  const __th_11 = cons([sym("str-q"), 26n, 7n, 96n], __th_10);
  const __th_12 = cons([sym("v-add"), sym("s4"), 27n, 27n, 28n], __th_11);
  const __th_13 = cons(xaR5aR2(sshrAc, 27n, 27n), __th_12);
  const __th_14 = cons([sym("str-q"), 27n, 7n, 32n], __th_13);
  const __th_15 = cons([sym("add-i"), 6n, 6n, 16n], __th_14);
  const __th_16 = cons([sym("cmp-i"), 6n, 32n], __th_15);
  return cons([sym("bcond"), "lo", lhead], __th_16);
}

/** Emit `rt_r5_fdct8x8_hw(x0=wsp, x1=coff, x2=sp, x3=stride, x4=qp, x5=rtab) -> x0=1` (zero divides, zero x16). */
// local
function xaR5aFdct8x8Ir(lbl: unknown): unknown {
  const a0 = (() => {
    const __th_1 = [[sym("lbl"), lbl]];
    const __th_2 = cons([sym("sub-i"), 31n, 31n, 512n], __th_1);
    const __th_3 = cons([sym("movz"), 6n, 0n, 0n], __th_2);
    const __th_4 = cons([sym("lbl"), ".Lr5f_ldr"], __th_3);
    const __th_5 = cons([sym("movz"), 7n, 0n, 0n], __th_4);
    const __th_6 = cons([sym("lbl"), ".Lr5f_ldc"], __th_5);
    const __th_7 = cons([sym("add-r"), 8n, 2n, 7n], __th_6);
    const __th_8 = cons([sym("ldr-b"), 9n, 8n, 0n], __th_7);
    const __th_9 = cons([sym("sub-i"), 9n, 9n, 128n], __th_8);
    const __th_10 = cons([sym("ubfm"), 10n, 7n, 61n, 60n], __th_9);
    const __th_11 = cons([sym("add-r"), 10n, 10n, 6n], __th_10);
    const __th_12 = cons([sym("ubfm"), 10n, 10n, 62n, 61n], __th_11);
    const __th_13 = cons([sym("add-i"), 11n, 31n, 256n], __th_12);
    const __th_14 = cons([sym("add-r"), 11n, 11n, 10n], __th_13);
    const __th_15 = cons([sym("str-w"), 9n, 11n, 0n], __th_14);
    const __th_16 = cons([sym("add-i"), 7n, 7n, 1n], __th_15);
    const __th_17 = cons([sym("cmp-i"), 7n, 8n], __th_16);
    const __th_18 = cons([sym("bcond"), "lo", ".Lr5f_ldc"], __th_17);
    const __th_19 = cons([sym("add-r"), 2n, 2n, 3n], __th_18);
    const __th_20 = cons([sym("add-i"), 6n, 6n, 1n], __th_19);
    const __th_21 = cons([sym("cmp-i"), 6n, 8n], __th_20);
    return cons([sym("bcond"), "lo", ".Lr5f_ldr"], __th_21);
  })();
  const a1 = xaR5aFdctPassOnto(a0, ".Lr5f_p1", 256n, 0n, null);
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("movz"), 6n, 0n, 0n], __th_1);
    const __th_3 = cons([sym("lbl"), ".Lr5f_tr"], __th_2);
    const __th_4 = cons([sym("ubfm"), 7n, 6n, 3n, 5n], __th_3);
    const __th_5 = cons([sym("ubfm"), 8n, 6n, 0n, 2n], __th_4);
    const __th_6 = cons([sym("ubfm"), 9n, 6n, 62n, 61n], __th_5);
    const __th_7 = cons([sym("add-i"), 10n, 31n, 0n], __th_6);
    const __th_8 = cons([sym("add-r"), 10n, 10n, 9n], __th_7);
    const __th_9 = cons([sym("ldr-w"), 11n, 10n, 0n], __th_8);
    const __th_10 = cons([sym("ubfm"), 12n, 8n, 61n, 60n], __th_9);
    const __th_11 = cons([sym("add-r"), 12n, 12n, 7n], __th_10);
    const __th_12 = cons([sym("ubfm"), 12n, 12n, 62n, 61n], __th_11);
    const __th_13 = cons([sym("add-i"), 10n, 31n, 256n], __th_12);
    const __th_14 = cons([sym("add-r"), 10n, 10n, 12n], __th_13);
    const __th_15 = cons([sym("str-w"), 11n, 10n, 0n], __th_14);
    const __th_16 = cons([sym("add-i"), 6n, 6n, 1n], __th_15);
    const __th_17 = cons([sym("cmp-i"), 6n, 64n], __th_16);
    return cons([sym("bcond"), "lo", ".Lr5f_tr"], __th_17);
  })();
  const a3 = xaR5aFdctPassOnto(a2, ".Lr5f_p2", 256n, 0n, true);
  return reverse(
    (() => {
      const __th_1 = a3;
      const __th_2 = cons([sym("ubfm"), 1n, 1n, 61n, 60n], __th_1);
      const __th_3 = cons([sym("add-r"), 1n, 0n, 1n], __th_2);
      const __th_4 = cons([sym("movz"), 6n, 0n, 0n], __th_3);
      const __th_5 = cons([sym("movz"), 15n, 0n, 0n], __th_4);
      const __th_6 = cons([sym("lbl"), ".Lr5f_q"], __th_5);
      const __th_7 = cons([sym("ubfm"), 7n, 6n, 62n, 61n], __th_6);
      const __th_8 = cons([sym("add-i"), 8n, 31n, 0n], __th_7);
      const __th_9 = cons([sym("add-r"), 8n, 8n, 7n], __th_8);
      const __th_10 = cons([sym("ldr-w"), 9n, 8n, 0n], __th_9);
      const __th_11 = cons([sym("sbfm"), 9n, 9n, 0n, 31n], __th_10);
      const __th_12 = cons([sym("ubfm"), 7n, 6n, 61n, 60n], __th_11);
      const __th_13 = cons([sym("add-r"), 8n, 4n, 7n], __th_12);
      const __th_14 = cons([sym("ldr-x"), 10n, 8n, 0n], __th_13);
      const __th_15 = cons([sym("movz"), 11n, 0n, 0n], __th_14);
      const __th_16 = cons([sym("cmp-i"), 9n, 0n], __th_15);
      const __th_17 = cons([sym("bcond"), "ge", ".Lr5f_pos"], __th_16);
      const __th_18 = cons([sym("sub-r"), 9n, 31n, 9n], __th_17);
      const __th_19 = cons([sym("movz"), 11n, 1n, 0n], __th_18);
      const __th_20 = cons([sym("lbl"), ".Lr5f_pos"], __th_19);
      const __th_21 = cons([sym("ubfm"), 12n, 10n, 62n, 61n], __th_20);
      const __th_22 = cons([sym("add-r"), 9n, 9n, 12n], __th_21);
      const __th_23 = cons([sym("ubfm"), 9n, 9n, 3n, 63n], __th_22);
      const __th_24 = cons([sym("add-r"), 12n, 5n, 12n], __th_23);
      const __th_25 = cons([sym("ldr-w"), 12n, 12n, 0n], __th_24);
      const __th_26 = cons([sym("mul"), 9n, 9n, 12n], __th_25);
      const __th_27 = cons([sym("ubfm"), 9n, 9n, 24n, 63n], __th_26);
      const __th_28 = cons([sym("cbz"), 11n, ".Lr5f_sgn"], __th_27);
      const __th_29 = cons([sym("sub-r"), 9n, 31n, 9n], __th_28);
      const __th_30 = cons([sym("lbl"), ".Lr5f_sgn"], __th_29);
      const __th_31 = cons([sym("ubfm"), 12n, 6n, 3n, 5n], __th_30);
      const __th_32 = cons([sym("ubfm"), 13n, 6n, 0n, 2n], __th_31);
      const __th_33 = cons([sym("add-r"), 14n, 12n, 13n], __th_32);
      const __th_34 = cons([sym("cmp-i"), 14n, 7n], __th_33);
      const __th_35 = cons([sym("bcond"), "gt", ".Lr5f_hi"], __th_34);
      const __th_36 = cons([sym("add-i"), 7n, 14n, 1n], __th_35);
      const __th_37 = cons([sym("mul"), 7n, 14n, 7n], __th_36);
      const __th_38 = cons([sym("ubfm"), 7n, 7n, 1n, 63n], __th_37);
      const __th_39 = cons([sym("ubfm"), 10n, 14n, 0n, 0n], __th_38);
      const __th_40 = cons([sym("cbnz"), 10n, ".Lr5f_lo1"], __th_39);
      const __th_41 = cons([sym("add-r"), 7n, 7n, 13n], __th_40);
      const __th_42 = cons([sym("b"), ".Lr5f_zok"], __th_41);
      const __th_43 = cons([sym("lbl"), ".Lr5f_lo1"], __th_42);
      const __th_44 = cons([sym("add-r"), 7n, 7n, 12n], __th_43);
      const __th_45 = cons([sym("b"), ".Lr5f_zok"], __th_44);
      const __th_46 = cons([sym("lbl"), ".Lr5f_hi"], __th_45);
      const __th_47 = cons([sym("movz"), 7n, 14n, 0n], __th_46);
      const __th_48 = cons([sym("sub-r"), 7n, 7n, 14n], __th_47);
      const __th_49 = cons([sym("add-i"), 8n, 7n, 1n], __th_48);
      const __th_50 = cons([sym("add-i"), 10n, 7n, 2n], __th_49);
      const __th_51 = cons([sym("mul"), 8n, 8n, 10n], __th_50);
      const __th_52 = cons([sym("ubfm"), 8n, 8n, 1n, 63n], __th_51);
      const __th_53 = cons([sym("movz"), 7n, 64n, 0n], __th_52);
      const __th_54 = cons([sym("sub-r"), 7n, 7n, 8n], __th_53);
      const __th_55 = cons([sym("sub-i"), 10n, 14n, 7n], __th_54);
      const __th_56 = cons([sym("ubfm"), 8n, 14n, 0n, 0n], __th_55);
      const __th_57 = cons([sym("cbnz"), 8n, ".Lr5f_hi1"], __th_56);
      const __th_58 = cons([sym("sub-r"), 13n, 13n, 10n], __th_57);
      const __th_59 = cons([sym("add-r"), 7n, 7n, 13n], __th_58);
      const __th_60 = cons([sym("b"), ".Lr5f_zok"], __th_59);
      const __th_61 = cons([sym("lbl"), ".Lr5f_hi1"], __th_60);
      const __th_62 = cons([sym("sub-r"), 12n, 12n, 10n], __th_61);
      const __th_63 = cons([sym("add-r"), 7n, 7n, 12n], __th_62);
      const __th_64 = cons([sym("lbl"), ".Lr5f_zok"], __th_63);
      const __th_65 = cons([sym("ubfm"), 8n, 7n, 61n, 60n], __th_64);
      const __th_66 = cons([sym("add-r"), 8n, 1n, 8n], __th_65);
      const __th_67 = cons([sym("str-x"), 9n, 8n, 0n], __th_66);
      const __th_68 = cons([sym("cbz"), 9n, ".Lr5f_nq"], __th_67);
      const __th_69 = cons([sym("cmp-r"), 7n, 15n], __th_68);
      const __th_70 = cons([sym("bcond"), "le", ".Lr5f_nq"], __th_69);
      const __th_71 = cons([sym("mov-rr"), 15n, 7n], __th_70);
      const __th_72 = cons([sym("lbl"), ".Lr5f_nq"], __th_71);
      const __th_73 = cons([sym("add-i"), 6n, 6n, 1n], __th_72);
      const __th_74 = cons([sym("cmp-i"), 6n, 64n], __th_73);
      const __th_75 = cons([sym("bcond"), "lo", ".Lr5f_q"], __th_74);
      const __th_76 = cons([sym("str-x"), 15n, 0n, 0n], __th_75);
      const __th_77 = cons([sym("add-i"), 31n, 31n, 512n], __th_76);
      const __th_78 = cons([sym("movz"), 0n, 1n, 0n], __th_77);
      const __th_79 = cons([sym("str-x"), 31n, 28n, 224n], __th_78);
      return cons([sym("ret")], __th_79);
    })()
  );
}

/** Helper: apply signed saturating delta d (v20) to u8 vector reg r (via XOR 0x80 with v29): add when add-p, else sub. */
// local
function xaR5aLpfApply(r: unknown, d: unknown, addP: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("v-eor"), sym("b16"), r, r, 29n], __th_1);
  const __th_3 = cons(xaR5aR3((al_truthy(addP) ? 1310723072n : 1310731264n), r, r, d), __th_2);
  return cons([sym("v-eor"), sym("b16"), r, r, 29n], __th_3);
}

/** Helper: compute MB filter delta v20 = sqxtn/2(sshr.8h(a_nh_lo/hi (v18/v19) * fac + 63 (v21), 7)). */
// local
function xaR5aLpfMbDelta(fac: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("movz"), 14n, fac, 0n], __th_1);
  const __th_3 = cons(xaR5aR2(1308756992n, 28n, 14n), __th_2);
  const __th_4 = cons(xaR5aR3(1314954240n, 20n, 18n, 28n), __th_3);
  const __th_5 = cons(xaR5aR3(1314954240n, 28n, 19n, 28n), __th_4);
  const __th_6 = cons([sym("v-add"), sym("h8"), 20n, 20n, 21n], __th_5);
  const __th_7 = cons([sym("v-add"), sym("h8"), 28n, 28n, 21n], __th_6);
  const __th_8 = cons(xaR5aR2(1327039488n, 20n, 20n), __th_7);
  const __th_9 = cons(xaR5aR2(1327039488n, 28n, 28n), __th_8);
  const __th_10 = cons(xaR5aR2(237062144n, 20n, 20n), __th_9);
  return cons(xaR5aR2(1310803968n, 20n, 28n), __th_10);
}

/** Helper: transpose 8x8 u8 in v0..v7 in-place (uses v16..v23; leaves rows 0..7 in v0..v7 low 64 bits). */
// local
function xaR5aLpfTr8x8(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons(xaR5aR3(1308633088n, 16n, 0n, 1n), __th_1);
  const __th_3 = cons(xaR5aR3(1308649472n, 17n, 0n, 1n), __th_2);
  const __th_4 = cons(xaR5aR3(1308633088n, 18n, 2n, 3n), __th_3);
  const __th_5 = cons(xaR5aR3(1308649472n, 19n, 2n, 3n), __th_4);
  const __th_6 = cons(xaR5aR3(1308633088n, 20n, 4n, 5n), __th_5);
  const __th_7 = cons(xaR5aR3(1308649472n, 21n, 4n, 5n), __th_6);
  const __th_8 = cons(xaR5aR3(1308633088n, 22n, 6n, 7n), __th_7);
  const __th_9 = cons(xaR5aR3(1308649472n, 23n, 6n, 7n), __th_8);
  const __th_10 = cons(xaR5aR3(1312827392n, 0n, 16n, 18n), __th_9);
  const __th_11 = cons(xaR5aR3(1312843776n, 2n, 16n, 18n), __th_10);
  const __th_12 = cons(xaR5aR3(1312827392n, 1n, 17n, 19n), __th_11);
  const __th_13 = cons(xaR5aR3(1312843776n, 3n, 17n, 19n), __th_12);
  const __th_14 = cons(xaR5aR3(1312827392n, 4n, 20n, 22n), __th_13);
  const __th_15 = cons(xaR5aR3(1312843776n, 6n, 20n, 22n), __th_14);
  const __th_16 = cons(xaR5aR3(1312827392n, 5n, 21n, 23n), __th_15);
  const __th_17 = cons(xaR5aR3(1312843776n, 7n, 21n, 23n), __th_16);
  const __th_18 = cons(xaR5aR3(1317021696n, 16n, 0n, 4n), __th_17);
  const __th_19 = cons(xaR5aR3(1317038080n, 20n, 0n, 4n), __th_18);
  const __th_20 = cons(xaR5aR3(1317021696n, 17n, 1n, 5n), __th_19);
  const __th_21 = cons(xaR5aR3(1317038080n, 21n, 1n, 5n), __th_20);
  const __th_22 = cons(xaR5aR3(1317021696n, 18n, 2n, 6n), __th_21);
  const __th_23 = cons(xaR5aR3(1317038080n, 22n, 2n, 6n), __th_22);
  const __th_24 = cons(xaR5aR3(1317021696n, 19n, 3n, 7n), __th_23);
  const __th_25 = cons(xaR5aR3(1317038080n, 23n, 3n, 7n), __th_24);
  const __th_26 = cons([sym("v-mov"), 0n, 16n], __th_25);
  const __th_27 = cons([sym("v-mov"), 1n, 17n], __th_26);
  const __th_28 = cons([sym("v-mov"), 2n, 18n], __th_27);
  const __th_29 = cons([sym("v-mov"), 3n, 19n], __th_28);
  const __th_30 = cons([sym("v-mov"), 4n, 20n], __th_29);
  const __th_31 = cons([sym("v-mov"), 5n, 21n], __th_30);
  const __th_32 = cons([sym("v-mov"), 6n, 22n], __th_31);
  return cons([sym("v-mov"), 7n, 23n], __th_32);
}

/** Helper: zero upper 8 bytes of v25 (fmask) unconditionally when eight-only, else when x4 != 16. */
// local
function xaR5aLpfMask8(eightOnly: unknown, l8: unknown, acc: unknown): unknown {
  if (al_truthy(eightOnly)) {
    return cons(xaR5aR3(1321216000n, 25n, 25n, 30n), acc);
  } else {
    const __th_1 = acc;
    const __th_2 = cons([sym("cmp-i"), 4n, 16n], __th_1);
    const __th_3 = cons([sym("bcond"), "eq", l8], __th_2);
    const __th_4 = cons(xaR5aR3(1321216000n, 25n, 25n, 30n), __th_3);
    return cons([sym("lbl"), l8], __th_4);
  }
}

/**
 * Core NEON RFC 6386 VP8 normal filter on 16 (or 8) parallel lanes in v0..v7 (p3..q3).
 * Inputs: x5=lim, x6=thresh2, x8=hev, x10=is_mb, x4=cnt. Sets x12=nonhev_any; jumps to lskip if fmask==0.
 */
// local
function xaR5aLpfCore(pfx: unknown, lskip: unknown, eightOnly: unknown, acc: unknown): unknown {
  const l8 = (pfx + "_8");
  const lin = (pfx + "_in");
  const ldone = (pfx + "_dn");
  const __th_1 = acc;
  const __th_2 = cons([sym("v-movi0"), 30n], __th_1);
  const __th_3 = cons([sym("movz"), 14n, 128n, 0n], __th_2);
  const __th_4 = cons(xaR5aR2(1308691456n, 29n, 14n), __th_3);
  const __th_5 = cons(xaR5aR3(1847620608n, 16n, 2n, 3n), __th_4);
  const __th_6 = cons(xaR5aR3(1847620608n, 17n, 4n, 5n), __th_5);
  const __th_7 = cons(xaR5aR3(1847616512n, 18n, 16n, 17n), __th_6);
  const __th_8 = cons(xaR5aR2(1308691456n, 28n, 8n), __th_7);
  const __th_9 = cons(xaR5aR3(1847602176n, 24n, 18n, 28n), __th_8);
  const __th_10 = cons([sym("v-cmeq"), sym("b16"), 24n, 24n, 30n], __th_9);
  const __th_11 = cons([sym("v-cmeq"), sym("b16"), 28n, 30n, 30n], __th_10);
  const __th_12 = cons([sym("v-eor"), sym("b16"), 24n, 24n, 28n], __th_11);
  const __th_13 = cons(xaR5aR3(1847620608n, 16n, 1n, 2n), __th_12);
  const __th_14 = cons(xaR5aR3(1847616512n, 18n, 18n, 16n), __th_13);
  const __th_15 = cons(xaR5aR3(1847620608n, 16n, 5n, 6n), __th_14);
  const __th_16 = cons(xaR5aR3(1847616512n, 18n, 18n, 16n), __th_15);
  const __th_17 = cons(xaR5aR3(1847620608n, 16n, 0n, 1n), __th_16);
  const __th_18 = cons(xaR5aR3(1847616512n, 18n, 18n, 16n), __th_17);
  const __th_19 = cons(xaR5aR3(1847620608n, 16n, 6n, 7n), __th_18);
  const __th_20 = cons(xaR5aR3(1847616512n, 18n, 18n, 16n), __th_19);
  const __th_21 = cons(xaR5aR2(1308691456n, 28n, 5n), __th_20);
  const __th_22 = cons(xaR5aR3(1847602176n, 25n, 18n, 28n), __th_21);
  const __th_23 = cons([sym("v-cmeq"), sym("b16"), 25n, 25n, 30n], __th_22);
  const __th_24 = cons(xaR5aR3(1847620608n, 16n, 3n, 4n), __th_23);
  const __th_25 = cons(xaR5aR3(1847620608n, 17n, 2n, 5n), __th_24);
  const __th_26 = cons([sym("add-i"), 14n, 6n, 1n], __th_25);
  const __th_27 = cons(xaR5aR2(1308756992n, 28n, 14n), __th_26);
  const __th_28 = cons(xaR5aR2(789095424n, 18n, 16n), __th_27);
  const __th_29 = cons(xaR5aR2(789095424n, 19n, 17n), __th_28);
  const __th_30 = cons(xaR5aR2(1326601216n, 18n, 18n), __th_29);
  const __th_31 = cons([sym("v-add"), sym("h8"), 18n, 18n, 19n], __th_30);
  const __th_32 = cons(xaR5aR3(1314927616n, 20n, 28n, 18n), __th_31);
  const __th_33 = cons(xaR5aR2(1862837248n, 18n, 16n), __th_32);
  const __th_34 = cons(xaR5aR2(1862837248n, 19n, 17n), __th_33);
  const __th_35 = cons(xaR5aR2(1326601216n, 18n, 18n), __th_34);
  const __th_36 = cons([sym("v-add"), sym("h8"), 18n, 18n, 19n], __th_35);
  const __th_37 = cons(xaR5aR3(1314927616n, 21n, 28n, 18n), __th_36);
  const __th_38 = cons(xaR5aR2(237062144n, 26n, 20n), __th_37);
  const __th_39 = cons(xaR5aR2(1310803968n, 26n, 21n), __th_38);
  const __th_40 = cons([sym("v-and"), sym("b16"), 25n, 25n, 26n], __th_39);
  const __th_41 = xaR5aLpfMask8(eightOnly, l8, __th_40);
  const __th_42 = cons(xaR5aR2(1848682496n, 28n, 25n), __th_41);
  const __th_43 = cons([sym("v-umov-s"), 14n, 28n, 0n], __th_42);
  const __th_44 = cons([sym("cbz"), 14n, lskip], __th_43);
  const __th_45 = cons(xaR5aR3(1314921472n, 26n, 25n, 24n), __th_44);
  const __th_46 = cons(xaR5aR2(1848682496n, 28n, 26n), __th_45);
  const __th_47 = cons([sym("v-umov-s"), 12n, 28n, 0n], __th_46);
  const __th_48 = cons([sym("v-eor"), sym("b16"), 18n, 2n, 29n], __th_47);
  const __th_49 = cons([sym("v-eor"), sym("b16"), 19n, 5n, 29n], __th_48);
  const __th_50 = cons(xaR5aR3(1310731264n, 20n, 18n, 19n), __th_49);
  const __th_51 = cons(xaR5aR2(252224512n, 18n, 20n), __th_50);
  const __th_52 = cons(xaR5aR2(1325966336n, 19n, 20n), __th_51);
  const __th_53 = cons([sym("movz"), 14n, 3n, 0n], __th_52);
  const __th_54 = cons(xaR5aR2(1308756992n, 28n, 14n), __th_53);
  const __th_55 = cons(xaR5aR2(789095424n, 16n, 4n), __th_54);
  const __th_56 = cons(xaR5aR2(789095424n, 20n, 3n), __th_55);
  const __th_57 = cons([sym("v-sub"), sym("h8"), 16n, 16n, 20n], __th_56);
  const __th_58 = cons(xaR5aR3(1314954240n, 16n, 16n, 28n), __th_57);
  const __th_59 = cons(xaR5aR2(1862837248n, 17n, 4n), __th_58);
  const __th_60 = cons(xaR5aR2(1862837248n, 20n, 3n), __th_59);
  const __th_61 = cons([sym("v-sub"), sym("h8"), 17n, 17n, 20n], __th_60);
  const __th_62 = cons(xaR5aR3(1314954240n, 17n, 17n, 28n), __th_61);
  const __th_63 = cons([sym("v-add"), sym("h8"), 18n, 18n, 16n], __th_62);
  const __th_64 = cons([sym("v-add"), sym("h8"), 19n, 19n, 17n], __th_63);
  const __th_65 = cons(xaR5aR2(237062144n, 27n, 18n), __th_64);
  const __th_66 = cons(xaR5aR2(1310803968n, 27n, 19n), __th_65);
  const __th_67 = cons([sym("v-and"), sym("b16"), 27n, 27n, 25n], __th_66);
  const __th_68 = cons([sym("movz"), 14n, 4n, 0n], __th_67);
  const __th_69 = cons(xaR5aR2(1308691456n, 28n, 14n), __th_68);
  const __th_70 = cons(xaR5aR3(1310723072n, 22n, 27n, 28n), __th_69);
  const __th_71 = cons(xaR5aR2(1326253056n, 22n, 22n), __th_70);
  const __th_72 = cons([sym("movz"), 14n, 3n, 0n], __th_71);
  const __th_73 = cons(xaR5aR2(1308691456n, 28n, 14n), __th_72);
  const __th_74 = cons(xaR5aR3(1310723072n, 23n, 27n, 28n), __th_73);
  const __th_75 = cons(xaR5aR2(1326253056n, 23n, 23n), __th_74);
  const __th_76 = cons([sym("cbz"), 10n, lin], __th_75);
  const __th_77 = cons(xaR5aR3(1314921472n, 26n, 27n, 24n), __th_76);
  const __th_78 = cons(xaR5aR2(252224512n, 18n, 26n), __th_77);
  const __th_79 = cons(xaR5aR2(1325966336n, 19n, 26n), __th_78);
  const __th_80 = cons([sym("movz"), 14n, 63n, 0n], __th_79);
  const __th_81 = cons(xaR5aR2(1308756992n, 21n, 14n), __th_80);
  const __th_82 = xaR5aLpfMbDelta(27n, __th_81);
  const __th_83 = cons([sym("v-mov"), 28n, 24n], __th_82);
  const __th_84 = cons([sym("v-bsl"), sym("b16"), 28n, 23n, 20n], __th_83);
  const __th_85 = xaR5aLpfApply(3n, 28n, true, __th_84);
  const __th_86 = cons([sym("v-mov"), 28n, 24n], __th_85);
  const __th_87 = cons([sym("v-bsl"), sym("b16"), 28n, 22n, 20n], __th_86);
  const __th_88 = xaR5aLpfApply(4n, 28n, null, __th_87);
  const __th_89 = cons([sym("cbz"), 12n, ldone], __th_88);
  const __th_90 = xaR5aLpfMbDelta(18n, __th_89);
  const __th_91 = xaR5aLpfApply(2n, 20n, true, __th_90);
  const __th_92 = xaR5aLpfApply(5n, 20n, null, __th_91);
  const __th_93 = xaR5aLpfMbDelta(9n, __th_92);
  const __th_94 = xaR5aLpfApply(1n, 20n, true, __th_93);
  const __th_95 = xaR5aLpfApply(6n, 20n, null, __th_94);
  const __th_96 = cons([sym("b"), ldone], __th_95);
  const __th_97 = cons([sym("lbl"), lin], __th_96);
  const __th_98 = cons(xaR5aR2(237062144n, 27n, 16n), __th_97);
  const __th_99 = cons(xaR5aR2(1310803968n, 27n, 17n), __th_98);
  const __th_100 = cons([sym("v-and"), sym("b16"), 27n, 27n, 26n], __th_99);
  const __th_101 = cons([sym("movz"), 14n, 4n, 0n], __th_100);
  const __th_102 = cons(xaR5aR2(1308691456n, 28n, 14n), __th_101);
  const __th_103 = cons(xaR5aR3(1310723072n, 20n, 27n, 28n), __th_102);
  const __th_104 = cons(xaR5aR2(1326253056n, 20n, 20n), __th_103);
  const __th_105 = cons([sym("movz"), 14n, 3n, 0n], __th_104);
  const __th_106 = cons(xaR5aR2(1308691456n, 28n, 14n), __th_105);
  const __th_107 = cons(xaR5aR3(1310723072n, 21n, 27n, 28n), __th_106);
  const __th_108 = cons(xaR5aR2(1326253056n, 21n, 21n), __th_107);
  const __th_109 = cons([sym("v-mov"), 28n, 24n], __th_108);
  const __th_110 = cons([sym("v-bsl"), sym("b16"), 28n, 23n, 21n], __th_109);
  const __th_111 = xaR5aLpfApply(3n, 28n, true, __th_110);
  const __th_112 = cons([sym("v-mov"), 28n, 24n], __th_111);
  const __th_113 = cons([sym("v-bsl"), sym("b16"), 28n, 22n, 20n], __th_112);
  const __th_114 = xaR5aLpfApply(4n, 28n, null, __th_113);
  const __th_115 = cons([sym("cbz"), 12n, ldone], __th_114);
  const __th_116 = cons([sym("movz"), 14n, 1n, 0n], __th_115);
  const __th_117 = cons(xaR5aR2(1308756992n, 28n, 14n), __th_116);
  const __th_118 = cons(xaR5aR2(252224512n, 18n, 20n), __th_117);
  const __th_119 = cons(xaR5aR2(1325966336n, 19n, 20n), __th_118);
  const __th_120 = cons([sym("v-add"), sym("h8"), 18n, 18n, 28n], __th_119);
  const __th_121 = cons([sym("v-add"), sym("h8"), 19n, 19n, 28n], __th_120);
  const __th_122 = cons(xaR5aR2(1327432704n, 18n, 18n), __th_121);
  const __th_123 = cons(xaR5aR2(1327432704n, 19n, 19n), __th_122);
  const __th_124 = cons(xaR5aR2(237062144n, 20n, 18n), __th_123);
  const __th_125 = cons(xaR5aR2(1310803968n, 20n, 19n), __th_124);
  const __th_126 = xaR5aLpfApply(2n, 20n, true, __th_125);
  const __th_127 = xaR5aLpfApply(5n, 20n, null, __th_126);
  return cons([sym("lbl"), ldone], __th_127);
}

/** Store 8 transposed V-chunk rows from v0..v7 into [x7 + r*x2]: kind 0=all-HEV (2B), 1=Inner (4B), 2=MB (6B). */
// local
function xaR5aLpfVstLoop(r: unknown, kind: unknown, acc: unknown): unknown {
  if ((r >= 8n)) {
    return acc;
  } else {
    const a0 = cons(xaR5aR2(1309162496n, 14n, r), acc);
    return xaR5aLpfVstLoop((r + 1n), kind, ((kind === 0n) ? (() => {
      const __th_1 = a0;
      const __th_2 = cons([sym("ubfm"), 14n, 14n, 24n, 63n], __th_1);
      const __th_3 = cons([sym("sub-i"), 13n, 7n, 1n], __th_2);
      const __th_4 = cons([sym("str-h"), 14n, 13n, 0n], __th_3);
      return cons([sym("add-r"), 7n, 7n, 2n], __th_4);
    })() : ((kind === 1n) ? (() => {
      const __th_1 = a0;
      const __th_2 = cons([sym("ubfm"), 14n, 14n, 16n, 63n], __th_1);
      const __th_3 = cons([sym("sub-i"), 13n, 7n, 2n], __th_2);
      const __th_4 = cons([sym("str-w"), 14n, 13n, 0n], __th_3);
      return cons([sym("add-r"), 7n, 7n, 2n], __th_4);
    })() : (() => {
      const __th_1 = a0;
      const __th_2 = cons([sym("ubfm"), 14n, 14n, 8n, 63n], __th_1);
      const __th_3 = cons([sym("sub-i"), 13n, 7n, 3n], __th_2);
      const __th_4 = cons([sym("str-w"), 14n, 13n, 0n], __th_3);
      const __th_5 = cons([sym("ubfm"), 14n, 14n, 32n, 63n], __th_4);
      const __th_6 = cons([sym("add-i"), 13n, 7n, 1n], __th_5);
      const __th_7 = cons([sym("str-h"), 14n, 13n, 0n], __th_6);
      return cons([sym("add-r"), 7n, 7n, 2n], __th_7);
    })())));
  }
}

/** Emit `rt_r5_vp8_lpf_hw(x0=mcm, x1=dp, x2=stride, x3=blh) -> x0=cnt` (VP8-only leaf: single-MB LPF + LPF-plane + P0!). */
// local
function xaR5aVp8LpfIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("ubfm"), 15n, 0n, 16n, 19n], __th_1);
      const __th_3 = cons([sym("cbnz"), 15n, ".Lr5l_ext"], __th_2);
      const __th_4 = cons([sym("lbl"), ".Lr5l_sub"], __th_3);
      const __th_5 = cons([sym("ubfm"), 4n, 0n, 4n, 11n], __th_4);
      const __th_6 = cons([sym("ubfm"), 5n, 3n, 8n, 15n], __th_5);
      const __th_7 = cons([sym("ubfm"), 6n, 3n, 16n, 23n], __th_6);
      const __th_8 = cons([sym("ubfm"), 6n, 6n, 63n, 62n], __th_7);
      const __th_9 = cons([sym("add-i"), 6n, 6n, 1n], __th_8);
      const __th_10 = cons([sym("ubfm"), 8n, 3n, 0n, 7n], __th_9);
      const __th_11 = cons([sym("ubfm"), 0n, 0n, 0n, 3n], __th_10);
      const __th_12 = cons([sym("movz"), 10n, 0n, 0n], __th_11);
      const __th_13 = cons([sym("cmp-i"), 0n, 2n], __th_12);
      const __th_14 = cons([sym("bcond"), "hs", ".Lr5l_m0"], __th_13);
      const __th_15 = cons([sym("movz"), 10n, 1n, 0n], __th_14);
      const __th_16 = cons([sym("lbl"), ".Lr5l_m0"], __th_15);
      const __th_17 = cons([sym("ubfm"), 9n, 0n, 0n, 0n], __th_16);
      const __th_18 = cons([sym("cbnz"), 9n, ".Lr5l_v"], __th_17);
      const __th_19 = cons([sym("sub-r"), 7n, 1n, 2n], __th_18);
      const __th_20 = cons([sym("sub-r"), 7n, 7n, 2n], __th_19);
      const __th_21 = cons([sym("sub-r"), 7n, 7n, 2n], __th_20);
      const __th_22 = cons([sym("sub-r"), 7n, 7n, 2n], __th_21);
      const __th_23 = cons([sym("cmp-i"), 4n, 16n], __th_22);
      const __th_24 = cons([sym("bcond"), "ne", ".Lr5l_h8ld"], __th_23);
      const __th_25 = cons([sym("ldr-q"), 0n, 7n, 0n], __th_24);
      const __th_26 = cons([sym("add-r"), 7n, 7n, 2n], __th_25);
      const __th_27 = cons([sym("ldr-q"), 1n, 7n, 0n], __th_26);
      const __th_28 = cons([sym("add-r"), 7n, 7n, 2n], __th_27);
      const __th_29 = cons([sym("ldr-q"), 2n, 7n, 0n], __th_28);
      const __th_30 = cons([sym("add-r"), 7n, 7n, 2n], __th_29);
      const __th_31 = cons([sym("ldr-q"), 3n, 7n, 0n], __th_30);
      const __th_32 = cons([sym("add-r"), 7n, 7n, 2n], __th_31);
      const __th_33 = cons([sym("ldr-q"), 4n, 7n, 0n], __th_32);
      const __th_34 = cons([sym("add-r"), 7n, 7n, 2n], __th_33);
      const __th_35 = cons([sym("ldr-q"), 5n, 7n, 0n], __th_34);
      const __th_36 = cons([sym("add-r"), 7n, 7n, 2n], __th_35);
      const __th_37 = cons([sym("ldr-q"), 6n, 7n, 0n], __th_36);
      const __th_38 = cons([sym("add-r"), 7n, 7n, 2n], __th_37);
      const __th_39 = cons([sym("ldr-q"), 7n, 7n, 0n], __th_38);
      const __th_40 = cons([sym("b"), ".Lr5l_hcore"], __th_39);
      const __th_41 = cons([sym("lbl"), ".Lr5l_h8ld"], __th_40);
      const __th_42 = cons(xaR5aR2(4248829952n, 0n, 7n), __th_41);
      const __th_43 = cons([sym("add-r"), 7n, 7n, 2n], __th_42);
      const __th_44 = cons(xaR5aR2(4248829952n, 1n, 7n), __th_43);
      const __th_45 = cons([sym("add-r"), 7n, 7n, 2n], __th_44);
      const __th_46 = cons(xaR5aR2(4248829952n, 2n, 7n), __th_45);
      const __th_47 = cons([sym("add-r"), 7n, 7n, 2n], __th_46);
      const __th_48 = cons(xaR5aR2(4248829952n, 3n, 7n), __th_47);
      const __th_49 = cons([sym("add-r"), 7n, 7n, 2n], __th_48);
      const __th_50 = cons(xaR5aR2(4248829952n, 4n, 7n), __th_49);
      const __th_51 = cons([sym("add-r"), 7n, 7n, 2n], __th_50);
      const __th_52 = cons(xaR5aR2(4248829952n, 5n, 7n), __th_51);
      const __th_53 = cons([sym("add-r"), 7n, 7n, 2n], __th_52);
      const __th_54 = cons(xaR5aR2(4248829952n, 6n, 7n), __th_53);
      const __th_55 = cons([sym("add-r"), 7n, 7n, 2n], __th_54);
      const __th_56 = cons(xaR5aR2(4248829952n, 7n, 7n), __th_55);
      const __th_57 = cons([sym("lbl"), ".Lr5l_hcore"], __th_56);
      const __th_58 = xaR5aLpfCore(".Lr5l_h", ".Lr5l_ret", null, __th_57);
      const __th_59 = cons([sym("sub-r"), 7n, 1n, 2n], __th_58);
      const __th_60 = cons([sym("sub-r"), 7n, 7n, 2n], __th_59);
      const __th_61 = cons([sym("sub-r"), 7n, 7n, 2n], __th_60);
      const __th_62 = cons([sym("cmp-i"), 4n, 16n], __th_61);
      const __th_63 = cons([sym("bcond"), "ne", ".Lr5l_h8st"], __th_62);
      const __th_64 = cons([sym("cbz"), 12n, ".Lr5l_h16hev"], __th_63);
      const __th_65 = cons([sym("cbz"), 10n, ".Lr5l_h16in"], __th_64);
      const __th_66 = cons([sym("str-q"), 1n, 7n, 0n], __th_65);
      const __th_67 = cons([sym("lbl"), ".Lr5l_h16in"], __th_66);
      const __th_68 = cons([sym("add-r"), 7n, 7n, 2n], __th_67);
      const __th_69 = cons([sym("str-q"), 2n, 7n, 0n], __th_68);
      const __th_70 = cons([sym("add-r"), 7n, 7n, 2n], __th_69);
      const __th_71 = cons([sym("str-q"), 3n, 7n, 0n], __th_70);
      const __th_72 = cons([sym("add-r"), 7n, 7n, 2n], __th_71);
      const __th_73 = cons([sym("str-q"), 4n, 7n, 0n], __th_72);
      const __th_74 = cons([sym("add-r"), 7n, 7n, 2n], __th_73);
      const __th_75 = cons([sym("str-q"), 5n, 7n, 0n], __th_74);
      const __th_76 = cons([sym("cbz"), 10n, ".Lr5l_ret"], __th_75);
      const __th_77 = cons([sym("add-r"), 7n, 7n, 2n], __th_76);
      const __th_78 = cons([sym("str-q"), 6n, 7n, 0n], __th_77);
      const __th_79 = cons([sym("b"), ".Lr5l_ret"], __th_78);
      const __th_80 = cons([sym("lbl"), ".Lr5l_h16hev"], __th_79);
      const __th_81 = cons([sym("add-r"), 7n, 7n, 2n], __th_80);
      const __th_82 = cons([sym("add-r"), 7n, 7n, 2n], __th_81);
      const __th_83 = cons([sym("str-q"), 3n, 7n, 0n], __th_82);
      const __th_84 = cons([sym("add-r"), 7n, 7n, 2n], __th_83);
      const __th_85 = cons([sym("str-q"), 4n, 7n, 0n], __th_84);
      const __th_86 = cons([sym("b"), ".Lr5l_ret"], __th_85);
      const __th_87 = cons([sym("lbl"), ".Lr5l_h8st"], __th_86);
      const __th_88 = cons([sym("cbz"), 12n, ".Lr5l_h8hev"], __th_87);
      const __th_89 = cons([sym("cbz"), 10n, ".Lr5l_h8in"], __th_88);
      const __th_90 = cons(xaR5aR2(4244635648n, 1n, 7n), __th_89);
      const __th_91 = cons([sym("lbl"), ".Lr5l_h8in"], __th_90);
      const __th_92 = cons([sym("add-r"), 7n, 7n, 2n], __th_91);
      const __th_93 = cons(xaR5aR2(4244635648n, 2n, 7n), __th_92);
      const __th_94 = cons([sym("add-r"), 7n, 7n, 2n], __th_93);
      const __th_95 = cons(xaR5aR2(4244635648n, 3n, 7n), __th_94);
      const __th_96 = cons([sym("add-r"), 7n, 7n, 2n], __th_95);
      const __th_97 = cons(xaR5aR2(4244635648n, 4n, 7n), __th_96);
      const __th_98 = cons([sym("add-r"), 7n, 7n, 2n], __th_97);
      const __th_99 = cons(xaR5aR2(4244635648n, 5n, 7n), __th_98);
      const __th_100 = cons([sym("cbz"), 10n, ".Lr5l_ret"], __th_99);
      const __th_101 = cons([sym("add-r"), 7n, 7n, 2n], __th_100);
      const __th_102 = cons(xaR5aR2(4244635648n, 6n, 7n), __th_101);
      const __th_103 = cons([sym("b"), ".Lr5l_ret"], __th_102);
      const __th_104 = cons([sym("lbl"), ".Lr5l_h8hev"], __th_103);
      const __th_105 = cons([sym("add-r"), 7n, 7n, 2n], __th_104);
      const __th_106 = cons([sym("add-r"), 7n, 7n, 2n], __th_105);
      const __th_107 = cons(xaR5aR2(4244635648n, 3n, 7n), __th_106);
      const __th_108 = cons([sym("add-r"), 7n, 7n, 2n], __th_107);
      const __th_109 = cons(xaR5aR2(4244635648n, 4n, 7n), __th_108);
      const __th_110 = cons([sym("b"), ".Lr5l_ret"], __th_109);
      const __th_111 = cons([sym("lbl"), ".Lr5l_v"], __th_110);
      const __th_112 = cons([sym("ubfm"), 11n, 4n, 3n, 63n], __th_111);
      const __th_113 = cons([sym("lbl"), ".Lr5l_vlp"], __th_112);
      const __th_114 = cons([sym("sub-i"), 7n, 1n, 4n], __th_113);
      const __th_115 = cons(xaR5aR2(4248829952n, 0n, 7n), __th_114);
      const __th_116 = cons([sym("add-r"), 7n, 7n, 2n], __th_115);
      const __th_117 = cons(xaR5aR2(4248829952n, 1n, 7n), __th_116);
      const __th_118 = cons([sym("add-r"), 7n, 7n, 2n], __th_117);
      const __th_119 = cons(xaR5aR2(4248829952n, 2n, 7n), __th_118);
      const __th_120 = cons([sym("add-r"), 7n, 7n, 2n], __th_119);
      const __th_121 = cons(xaR5aR2(4248829952n, 3n, 7n), __th_120);
      const __th_122 = cons([sym("add-r"), 7n, 7n, 2n], __th_121);
      const __th_123 = cons(xaR5aR2(4248829952n, 4n, 7n), __th_122);
      const __th_124 = cons([sym("add-r"), 7n, 7n, 2n], __th_123);
      const __th_125 = cons(xaR5aR2(4248829952n, 5n, 7n), __th_124);
      const __th_126 = cons([sym("add-r"), 7n, 7n, 2n], __th_125);
      const __th_127 = cons(xaR5aR2(4248829952n, 6n, 7n), __th_126);
      const __th_128 = cons([sym("add-r"), 7n, 7n, 2n], __th_127);
      const __th_129 = cons(xaR5aR2(4248829952n, 7n, 7n), __th_128);
      const __th_130 = xaR5aLpfTr8x8(__th_129);
      const __th_131 = xaR5aLpfCore(".Lr5l_v", ".Lr5l_vnxt", true, __th_130);
      const __th_132 = xaR5aLpfTr8x8(__th_131);
      const __th_133 = cons([sym("mov-rr"), 7n, 1n], __th_132);
      const __th_134 = cons([sym("cbz"), 12n, ".Lr5l_vhev"], __th_133);
      const __th_135 = cons([sym("cbz"), 10n, ".Lr5l_vin"], __th_134);
      const __th_136 = xaR5aLpfVstLoop(0n, 2n, __th_135);
      const __th_137 = cons([sym("b"), ".Lr5l_vnxt"], __th_136);
      const __th_138 = cons([sym("lbl"), ".Lr5l_vin"], __th_137);
      const __th_139 = xaR5aLpfVstLoop(0n, 1n, __th_138);
      const __th_140 = cons([sym("b"), ".Lr5l_vnxt"], __th_139);
      const __th_141 = cons([sym("lbl"), ".Lr5l_vhev"], __th_140);
      const __th_142 = xaR5aLpfVstLoop(0n, 0n, __th_141);
      const __th_143 = cons([sym("lbl"), ".Lr5l_vnxt"], __th_142);
      const __th_144 = cons([sym("sub-i"), 11n, 11n, 1n], __th_143);
      const __th_145 = cons([sym("cbz"), 11n, ".Lr5l_ret"], __th_144);
      const __th_146 = cons([sym("ubfm"), 14n, 2n, 61n, 60n], __th_145);
      const __th_147 = cons([sym("add-r"), 1n, 1n, 14n], __th_146);
      const __th_148 = cons([sym("b"), ".Lr5l_vlp"], __th_147);
      const __th_149 = cons([sym("lbl"), ".Lr5l_ret"], __th_148);
      const __th_150 = cons([sym("mov-rr"), 0n, 4n], __th_149);
      const __th_151 = cons([sym("str-x"), 31n, 28n, 224n], __th_150);
      const __th_152 = cons([sym("ret")], __th_151);
      const __th_153 = cons([sym("lbl"), ".Lr5l_ext"], __th_152);
      const __th_154 = cons([sym("cmp-i"), 15n, 1n], __th_153);
      const __th_155 = cons([sym("bcond"), "eq", ".Lr5a_vp8_res"], __th_154);
      const __th_156 = cons([sym("cmp-i"), 15n, 9n], __th_155);
      const __th_157 = cons([sym("bcond"), "eq", ".Lr5a_vp8_p0"], __th_156);
      const __th_158 = cons([sym("cmp-i"), 15n, 11n], __th_157);
      const __th_159 = cons([sym("bcond"), "eq", ".Lr5a_vp8_lpfp"], __th_158);
      const __th_160 = cons([sym("movz"), 0n, 0n, 0n], __th_159);
      const __th_161 = cons([sym("b"), ".Lr5l_exit"], __th_160);
      const __th_162 = xaR5aVp8ResOnto(__th_161);
      const __th_163 = xaR5aVp8P0RowOnto(__th_162);
      const __th_164 = xaR5aVp8LpfPlaneOnto(__th_163);
      const __th_165 = cons([sym("lbl"), ".Lr5l_exit"], __th_164);
      const __th_166 = cons([sym("str-x"), 31n, 28n, 224n], __th_165);
      return cons([sym("ret")], __th_166);
    })()
  );
}

/** Dispatch R5 hand-assembled AArch64 NEON `a64-media-hw` routines by name (returns nil if not an R5 leaf). */
export function xaA64R5MediaLeafIr(fname: unknown, lbl: unknown): unknown {
  if (al_equal(fname, "rt_r5_png_unfilter_hw")) {
    return xaR5aPngUnfilterIr(lbl);
  } else if (al_equal(fname, "rt_r5_media_ext_hw")) {
    return xaR5aMediaExtIr(lbl);
  } else if (al_equal(fname, "rt_r5_inflate_hw")) {
    return xaR5aInflateIr(lbl);
  } else if (al_equal(fname, "rt_r5_color_hw")) {
    return xaR5aColorIr(lbl);
  } else if (al_equal(fname, "rt_r5_jdec_hw")) {
    return xaR5aJdecIr(lbl);
  } else if (al_equal(fname, "rt_r5_jenc_hw")) {
    return xaR5aJencIr(lbl);
  } else if (al_equal(fname, "rt_r5_vp8l_xform_hw")) {
    return xaR5aVp8lXformIr(lbl);
  } else if (al_equal(fname, "rt_r5_idct8x8_hw")) {
    return xaR5aIdct8x8Ir(lbl);
  } else if (al_equal(fname, "rt_r5_fdct8x8_hw")) {
    return xaR5aFdct8x8Ir(lbl);
  } else if (al_equal(fname, "rt_r5_vp8_lpf_hw")) {
    return xaR5aVp8LpfIr(lbl);
  } else {
    return null;
  }
}

/** Load access width in bytes for simple GPR loads usable as gap-1 `x16 -> x17` middle ops, or 0. */
// local
function xaBeA64G1LoadSz(op: unknown): unknown {
  switch (op) {
    case sym("ldr-x"):
    case sym("ldur-x"):
    {
      return 8n;
    }
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    {
      return 4n;
    }
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    {
      return 2n;
    }
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    {
      return 1n;
    }
    default:
    {
      return 0n;
    }
  }
}

/** True when `ins` is a safe middle op writing `x16` that can be retargeted to `x17` and hoisted across `(str/stur 16 B o0)`. */
// local
function xaBeA64G1X16MidOkP(ins: unknown, b: unknown, o0: unknown): unknown {
  const op = head(ins);
  if ((!(al_equal(nth(1n, ins), 16n)))) {
    return null;
  } else {
    const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
    const use = (ud & 536870911n);
    if ((!((use & 131072n) === 0n))) {
      return null;
    } else {
      const lsz = xaBeA64G1LoadSz(op);
      if ((lsz > 0n)) {
        const lb = nth(2n, ins);
        const lo = nth(3n, ins);
        return (
          (al_bool((lb === 29n)) && al_bool((b === 28n))) ||
          (
            (al_bool((lb === 28n)) && al_bool((b === 29n))) ||
            (
              al_bool((lb === b)) &&
              (al_bool((al_wrap((lo + lsz)) <= o0)) || al_bool((al_wrap((o0 + 8n)) <= lo)))
            )
          )
        );
      } else if (al_truthy((() => {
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
          case sym("madd"):
          case sym("msub"):
          case sym("lslv"):
          case sym("lsrv"):
          case sym("asrv"):
          case sym("ror-i32"):
          case sym("ror-i64"):
          case sym("adr-lbl"):
          case sym("adr-lbl-add"):
          case sym("adr-ldr-x"):
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })())) {
        return true;
      } else {
        return null;
      }
    }
  }
}

/** Pair `(str/stur r0 B o0); mid; (str/stur r2 B o2)` via either gap-1 `x16 -> x17` rename or pure-op hoist, or nil. */
export function xaBeA64PairGap1Store(xs: unknown, x17Ok: unknown): unknown {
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
      (!(al_truthy(nth(1n, m0)))) &&
      (!(al_truthy(nth(1n, m2)))) &&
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
      const okAlign = (al_truthy((al_truthy(fwd) ? fwd : rev)) ? al_bool(((lo & 7n) === 0n)) : null);
      const q = (al_truthy(okAlign) ? al_div(lo, 8n) : 999n);
      const okBase = (
        al_truthy(okAlign)
          ? (
            al_bool((q >= -64n)) &&
            (
              al_bool((q <= 63n)) &&
              (
                al_bool((!(b === 16n))) &&
                (
                  al_bool((!(b === 17n))) &&
                  (
                    (al_bool((!(b === 28n))) || al_bool((lo >= 232n))) &&
                    al_bool((!((b === 29n) && (lo >= -16n) && (lo <= 8n))))
                  )
                )
              )
            )
          )
          : null
      );
      if ((!al_truthy(okBase))) {
        return null;
      } else if (((r0 === 16n) &&
        (r2 === 16n) &&
        al_truthy(xaBeA64G1X16MidOkP(i1, b, o0)) &&
        ((al_truthy(x17Ok) && al_truthy(xaBeA64PeepGprDeadInP(tail_2, 17n, 24n))) ||
          (pairp(tail_2) && al_truthy(xaBeA64PeepGprDeadInP(tail_2, 17n, 24n)))) &&
        al_truthy(xaBeA64PeepGprDeadInP(tail_2, 16n, 24n)))) {
        const i1n = cons(head(i1), cons(17n, tail(tail(i1))));
        const rlo = (al_truthy(fwd) ? 16n : 17n);
        const rhi = (al_truthy(fwd) ? 17n : 16n);
        return cons(tail_2, [i1n, [sym("stp-off"), rlo, rhi, b, q]]);
      } else if (((!(r0 === r2)) &&
        (r2 < 29n) &&
        (!(r2 === b)) &&
        al_equal(nth(1n, i1), r2) &&
        (al_truthy(xaBeA64PeepPureRegMidP(i1)) ||
          al_truthy((() => {
            const lsz = xaBeA64G1LoadSz(head(i1));
            return (
              (lsz > 0n)
                ? (() => {
                  const lb = nth(2n, i1);
                  const lo1 = nth(3n, i1);
                  return (
                    (al_bool((lb === 29n)) && al_bool((b === 28n))) ||
                    (
                      (al_bool((lb === 28n)) && al_bool((b === 29n))) ||
                      (
                        al_bool((lb === b)) &&
                        (al_bool((al_wrap((lo1 + lsz)) <= o0)) || al_bool((al_wrap((o0 + 8n)) <= lo1)))
                      )
                    )
                  );
                })()
                : null
            );
          })())))) {
        const rlo = (al_truthy(fwd) ? r0 : r2);
        const rhi = (al_truthy(fwd) ? r2 : r0);
        return cons(tail_2, [i1, [sym("stp-off"), rlo, rhi, b, q]]);
      } else if (((b === 29n) &&
        al_eq(head(i1), sym("ldp-off")) &&
        (nth(3n, i1) === 29n) &&
        al_truthy((() => {
          const ra = nth(1n, i1);
          const rb = nth(2n, i1);
          const lo1 = al_wrap((nth(4n, i1) * 8n));
          return (
            al_bool((!(ra === 29n))) &&
            (
              al_bool((!(rb === 29n))) &&
              (
                al_bool((!(ra === r2))) &&
                (
                  al_bool((!(rb === r2))) &&
                  (al_bool((al_wrap((lo1 + 16n)) <= lo)) || al_bool((al_wrap((lo + 16n)) <= lo1)))
                )
              )
            )
          );
        })()))) {
        const rlo = (al_truthy(fwd) ? r0 : r2);
        const rhi = (al_truthy(fwd) ? r2 : r0);
        return cons(tail_2, [[sym("stp-off"), rlo, rhi, 29n, q], i1]);
      } else {
        return null;
      }
    }
  }
}

/** Adjacent + safe-slot gap-1 `ldp`/`stp` pairing pass run after `post-peep` to fuse newly exposed `xzr`, spill-reload, and CSE-cleared pairs. */
// local
function xaBeA64PpRePairLoop(xs: unknown, fpOnly: unknown, safeMin: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((tail(xs) === null)) {
    return reverse(cons(head(xs), acc));
  } else {
    const i0 = head(xs);
    const i1 = head(tail(xs));
    const m0 = (al_truthy(fpOnly) ? xaBeA64PeepMemInfo(i0) : null);
    const p = (
      (al_truthy(fpOnly) && ((m0 === null) || (!(nth(3n, m0) === 29n))))
        ? null
        : xaBeA64PeepTryPairLdst(i0, i1)
    );
    if ((!(p === null))) {
      return xaBeA64PpRePairLoop(tail(tail(xs)), fpOnly, safeMin, cons(p, acc));
    } else {
      const g1 = (
        (tail(tail(xs)) === null)
          ? null
          : al_or(
            (al_truthy(fpOnly) ? null : xaBeA64PpGap1Safe(xs, safeMin)),
            () => xaBeA64PpGap1Load(xs, fpOnly, safeMin)
          )
      );
      if ((!(g1 === null))) {
        return xaBeA64PpRePairLoop(head(g1), fpOnly, safeMin, xaRevPrepend(tail(g1), acc));
      } else {
        return xaBeA64PpRePairLoop(tail(xs), fpOnly, safeMin, cons(i0, acc));
      }
    }
  }
}

/**
 * Safe gap-1 store pairing after `post-peep`: either middle op loads a private `[x29, safe-min..-16]` slot while
 * storing to heap `b != 29`, OR stores target private `[x29, safe-min..-16]` slots while middle op loads heap `lb < 29`.
 */
// local
function xaBeA64PpGap1Safe(xs: unknown, safeMin: unknown): unknown {
  const i0 = nth(0n, xs);
  const i1 = nth(1n, xs);
  const i2 = nth(2n, xs);
  const tail_2 = tail(tail(tail(xs)));
  const m0 = xaBeA64PeepMemInfo(i0);
  const m2 = xaBeA64PeepMemInfo(i2);
  const lsz = xaBeA64G1LoadSz(head(i1));
  if ((!((!(m0 === null)) &&
    (!(m2 === null)) &&
    (lsz > 0n) &&
    al_eq(nth(0n, m0), sym("x")) &&
    al_eq(nth(0n, m2), sym("x")) &&
    (!(al_truthy(nth(1n, m0)))) &&
    (!(al_truthy(nth(1n, m2)))) &&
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
    const okAlign = (al_truthy((al_truthy(fwd) ? fwd : rev)) ? al_bool(((lo & 7n) === 0n)) : null);
    const q = (al_truthy(okAlign) ? al_div(lo, 8n) : 999n);
    const lb = nth(2n, i1);
    const lo1 = nth(3n, i1);
    const disjA = (
      al_bool((b < 29n)) &&
      (
        al_bool((lb === 29n)) &&
        (
          al_bool((lo1 >= safeMin)) &&
          (al_bool((lo1 < -8n)) && (al_bool((!(b === 28n))) || al_bool((lo >= 232n))))
        )
      )
    );
    const disjB = (
      al_bool((b === 29n)) &&
      (
        al_bool((lo >= safeMin)) &&
        (
          al_bool((lo < -16n)) &&
          (al_bool((lb < 29n)) && (al_bool((!(lb === 16n))) && al_bool((!(lb === 17n)))))
        )
      )
    );
    const okBase = (
      al_truthy(okAlign)
        ? (
          (q >= -64n)
            ? (
              (q <= 63n)
                ? ((!(b === 16n)) ? ((!(b === 17n)) ? (al_truthy(disjA) ? disjA : disjB) : null) : null)
                : null
            )
            : null
        )
        : null
    );
    if ((!al_truthy(okBase))) {
      return null;
    } else if (((r0 === 16n) &&
      (r2 === 16n) &&
      al_equal(nth(1n, i1), 16n) &&
      (!(lb === 17n)) &&
      pairp(tail_2) &&
      al_truthy(xaBeA64PeepGprDeadInP(tail_2, 17n, 24n)) &&
      al_truthy(xaBeA64PeepGprDeadInP(tail_2, 16n, 24n)))) {
      const i1n = cons(head(i1), cons(17n, tail(tail(i1))));
      const rlo = (al_truthy(fwd) ? 16n : 17n);
      const rhi = (al_truthy(fwd) ? 17n : 16n);
      return cons(tail_2, [i1n, [sym("stp-off"), rlo, rhi, b, q]]);
    } else if (((!(r0 === r2)) && (r2 < 29n) && (!(r2 === b)) && al_equal(nth(1n, i1), r2))) {
      const rlo = (al_truthy(fwd) ? r0 : r2);
      const rhi = (al_truthy(fwd) ? r2 : r0);
      return cons(tail_2, [i1, [sym("stp-off"), rlo, rhi, b, q]]);
    } else {
      return null;
    }
  }
}

/** Run lightweight adjacent + safe-slot gap-1 `ldp`/`stp` pairing after `post-peep` rules. */
export function xaBeA64PpRePair(xs: unknown, fpOnly: unknown, safeMin: unknown): unknown {
  return xaBeA64PpRePairLoop(xs, fpOnly, safeMin, null);
}

/** True when opcode `op` is a pure single-GPR-def whose operand 1 can be retargeted to an immediately following `mov-rr`. */
// local
function xaBeA64PpRetgtOkOpP(op: unknown): unknown {
  switch (op) {
    case sym("movz"):
    case sym("movn"):
    case sym("add-i"):
    case sym("add-i12"):
    case sym("sub-i"):
    case sym("sub-i12"):
    case sym("add-r"):
    case sym("sub-r"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("madd"):
    case sym("msub"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("rbit"):
    case sym("clz"):
    case sym("rev"):
    case sym("rev32"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("cset"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("fmov-xd"):
    case sym("fmov-xs"):
    case sym("fcvtzs-xd"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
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
}

/** Fold `(orr-bm/orr-bm0 r 31 immr imms)` + `(and-r/orr-r/eor-r/tst-r ...)` using `r` into 1-insn `*-bm`/`*-bm0`. */
// local
function xaBeA64PpFoldBm(ins: unknown, i1: unknown, tail_2: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  const op = head(ins);
  const r = nth(1n, ins);
  const immr = nth(3n, ins);
  const imms = nth(4n, ins);
  const bm0 = al_eq(op, sym("orr-bm0"));
  const op1 = head(i1);
  if (((al_eq(op1, sym("and-r")) || al_eq(op1, sym("orr-r")) || al_eq(op1, sym("eor-r"))) &&
    (nth(1n, i1) < 31n) &&
    (nth(2n, i1) < 31n) &&
    (nth(3n, i1) < 31n))) {
    const d = nth(1n, i1);
    const a = nth(2n, i1);
    const b = nth(3n, i1);
    const other = (((b === r) && (!(a === r))) ? a : (((a === r) && (!(b === r))) ? b : -1n));
    if (((other >= 0n) &&
      ((d === r) ||
        al_truthy(xaBeA64PpDeadAfterP(r, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))))) {
      const nop = (() => {
        switch (op1) {
          case sym("and-r"):
          {
            if (al_truthy(bm0)) {
              return sym("and-bm0");
            } else {
              return sym("and-bm");
            }
          }
          case sym("orr-r"):
          {
            if (al_truthy(bm0)) {
              return sym("orr-bm0");
            } else {
              return sym("orr-bm");
            }
          }
          default:
          {
            if (al_truthy(bm0)) {
              return sym("eor-bm0");
            } else {
              return sym("eor-bm");
            }
          }
        }
      })();
      return cons([nop, d, other, immr, imms], tail_2);
    } else {
      return null;
    }
  } else if ((al_eq(op1, sym("tst-r")) && (nth(1n, i1) < 31n) && (nth(2n, i1) < 31n))) {
    const a = nth(1n, i1);
    const b = nth(2n, i1);
    const other = (((b === r) && (!(a === r))) ? a : (((a === r) && (!(b === r))) ? b : -1n));
    if (((other >= 0n) &&
      al_truthy(xaBeA64PpDeadAfterP(r, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
      return cons([(al_truthy(bm0) ? sym("tst-bm0") : sym("tst-bm")), other, immr, imms], tail_2);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Fold CFG-dead `ubfm`/`sbfm` shift + ALU/cmp/tst/`and-bm`/`sbfm` or 3-insn `lsr+lsl+orr` -> `ror-i64`. */
// local
function xaBeA64PpFoldShift(ins: unknown, i1: unknown, tail_2: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  const d = nth(1n, ins);
  const rn = nth(2n, ins);
  const op1 = head(i1);
  const sk = xaBeA64PeepShiftKind(ins);
  if (((sk === null) || (!(rn < 31n)) || (!(d < 31n)))) {
    return null;
  } else if ((al_eq(head(ins), sym("ubfm")) &&
    al_eq(op1, sym("ubfm")) &&
    pairp(tail_2) &&
    al_eq(head(head(tail_2)), sym("orr-r")) &&
    (nth(2n, i1) === rn) &&
    (!(d === rn)) &&
    (!(nth(1n, i1) === rn)) &&
    (!(d === nth(1n, i1))))) {
    const t2 = nth(1n, i1);
    const i2 = head(tail_2);
    const tail2 = tail(tail_2);
    const dst = nth(1n, i2);
    const a = nth(2n, i2);
    const b = nth(3n, i2);
    const s = (((nth(4n, ins) === 63n) &&
      (nth(3n, ins) > 0n) &&
      (nth(3n, i1) === nth(3n, ins)) &&
      (nth(4n, i1) === al_wrap((nth(3n, ins) - 1n)))) ? nth(3n, ins) : (((nth(4n, i1) === 63n) &&
      (nth(3n, i1) > 0n) &&
      (nth(3n, ins) === nth(3n, i1)) &&
      (nth(4n, ins) === al_wrap((nth(3n, i1) - 1n)))) ? nth(3n, i1) : 0n));
    if (((s > 0n) &&
      (dst < 31n) &&
      (((a === d) && (b === t2)) || ((a === t2) && (b === d))) &&
      ((dst === d) ||
        al_truthy(xaBeA64PpDeadAfterP(d, tail2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))) &&
      ((dst === t2) ||
        al_truthy(xaBeA64PpDeadAfterP(t2, tail2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))))) {
      return cons([sym("ror-i64"), dst, rn, s], tail2);
    } else {
      return null;
    }
  } else if (((al_eq(head(sk), sym("lsr")) || al_eq(head(sk), sym("asr"))) &&
    al_eq(op1, sym("and-bm")) &&
    al_equal(nth(2n, i1), d) &&
    al_equal(nth(3n, i1), 0n) &&
    (al_wrap((tail(sk) + nth(4n, i1))) <= 63n) &&
    (nth(1n, i1) < 31n) &&
    (al_equal(nth(1n, i1), d) ||
      al_truthy(xaBeA64PpDeadAfterP(d, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))))) {
    return cons([sym("ubfm"), nth(1n, i1), rn, tail(sk), al_wrap((tail(sk) + nth(4n, i1)))], tail_2);
  } else if ((al_eq(head(sk), sym("asr")) &&
    al_eq(op1, sym("sbfm")) &&
    al_equal(nth(2n, i1), d) &&
    al_equal(nth(3n, i1), 0n) &&
    (al_wrap((tail(sk) + nth(4n, i1))) <= 63n) &&
    (nth(1n, i1) < 31n) &&
    (al_equal(nth(1n, i1), d) ||
      al_truthy(xaBeA64PpDeadAfterP(d, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))))) {
    return cons([sym("sbfm"), nth(1n, i1), rn, tail(sk), al_wrap((tail(sk) + nth(4n, i1)))], tail_2);
  } else if ((al_eq(op1, sym("cmp-r")) &&
    al_equal(nth(2n, i1), d) &&
    (!(al_equal(nth(1n, i1), d))) &&
    (nth(1n, i1) < 31n) &&
    al_truthy(xaBeA64PpDeadAfterP(d, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
    return cons(
      [
        (() => {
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
        })(),
        nth(1n, i1),
        rn,
        tail(sk)
      ],
      tail_2
    );
  } else if ((al_eq(op1, sym("tst-r")) &&
    al_truthy(xaBeA64PpDeadAfterP(d, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
    const a = nth(1n, i1);
    const b = nth(2n, i1);
    const top = (() => {
      switch (head(sk)) {
        case sym("lsl"):
        {
          return sym("tst-r-lsl");
        }
        case sym("lsr"):
        {
          return sym("tst-r-lsr");
        }
        default:
        {
          return sym("tst-r-asr");
        }
      }
    })();
    if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
      return cons([top, a, rn, tail(sk)], tail_2);
    } else if ((al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
      return cons([top, b, rn, tail(sk)], tail_2);
    } else {
      return null;
    }
  } else {
    const mop = xaBeA64PeepShOp(op1, head(sk));
    if (((mop === null) ||
      (!(nth(1n, i1) < 31n)) ||
      (!(al_equal(nth(1n, i1), d) ||
        al_truthy(xaBeA64PpDeadAfterP(d, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))))) {
      return null;
    } else {
      const dst = nth(1n, i1);
      const a = nth(2n, i1);
      const b = nth(3n, i1);
      if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
        return cons([mop, dst, a, rn, tail(sk)], tail_2);
      } else if (((!(al_eq(op1, sym("sub-r")))) && al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
        return cons([mop, dst, b, rn, tail(sk)], tail_2);
      } else {
        return null;
      }
    }
  }
}

/** True when `ins` is a pure non-flag-touching op safe to cross for `cset r cc; <1..3 ops>; cmp-i r 0; csel`. */
// local
function xaBeA64PpNoflagMidP(ins: unknown, r: unknown): unknown {
  const op = head(ins);
  return (
    al_truthy((() => {
      switch (op) {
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
        case sym("movz"):
        case sym("movn"):
        case sym("movk"):
        case sym("mov-rr"):
        case sym("orr-bm"):
        case sym("orr-bm0"):
        case sym("and-bm"):
        case sym("and-bm0"):
        case sym("eor-bm"):
        case sym("eor-bm0"):
        case sym("add-i"):
        case sym("sub-i"):
        case sym("add-i12"):
        case sym("sub-i12"):
        case sym("add-r"):
        case sym("sub-r"):
        case sym("ubfm"):
        case sym("sbfm"):
        case sym("neg-r"):
        case sym("mvn-r"):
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
        const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
        const rb = al_wrap((1n << (r & 63n)));
        return (
          al_bool(((ud & rb) === 0n)) &&
          (
            al_bool((((ud >> 29n) & rb) === 0n)) &&
            al_bool((!(al_eq(op, sym("movk")) && al_equal(nth(1n, ins), r))))
          )
        );
      })()
      : null
  );
}

/** Scan across 1..3 flag-preserving ops after `(cset r cc)` for `(cmp-i r 0); (csel dst a b ne/eq)`, returning `(out-xs . tail)` or nil. */
// local
function xaBeA64PpFoldCsetGap(r: unknown, cc: unknown, xs: unknown, mids: unknown, rem: bigint, lblM: unknown, linM: unknown, flagM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return null;
  } else {
    const i0 = head(xs);
    const i1 = head(tail(xs));
    const tail_2 = tail(tail(xs));
    if ((pairp(mids) &&
      al_eq(head(i0), sym("cmp-i")) &&
      al_equal(nth(1n, i0), r) &&
      al_equal(nth(2n, i0), 0n) &&
      al_eq(head(i1), sym("csel")) &&
      (!(al_equal(nth(2n, i1), r))) &&
      (!(al_equal(nth(3n, i1), r))) &&
      (al_equal(nth(4n, i1), "ne") || al_equal(nth(4n, i1), "eq") || al_equal(nth(4n, i1), "e")) &&
      (al_equal(nth(1n, i1), r) ||
        al_truthy(xaBeA64PpDeadAfterP(r, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))) &&
      (!(flagM === null)) &&
      al_truthy(xaBeA64PeepFlagsDeadNextP(tail_2, flagM, 16n)))) {
      const eff = (al_equal(nth(4n, i1), "ne") ? cc : xaBeA64InvertCc(cc));
      return cons(
        xaAppendFast(reverse(mids), [[sym("csel"), nth(1n, i1), nth(2n, i1), nth(3n, i1), eff]]),
        tail_2
      );
    } else if (((rem > 0n) && al_truthy(xaBeA64PpNoflagMidP(i0, r)))) {
      return xaBeA64PpFoldCsetGap(r, cc, tail(xs), cons(i0, mids), al_wrap((rem - 1n)), lblM, linM, flagM, callUseM, singleRetP, rawMvP);
    } else {
      return null;
    }
  }
}

/** Public entry to `xa-be-a64-pp-fold-shift` for gap-1 shift fusion in `xa_be_a64_media_leaf.aln`. */
export function xaBeA64PpFoldShiftPub(ins: unknown, i1: unknown, tail_2: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  return xaBeA64PpFoldShift(ins, i1, tail_2, lblM, linM, callUseM, singleRetP, rawMvP);
}

/** Fold `(mov-rr r s)` into immediately following register-offset load/store `(ldr/str-r* rt rn rm sbit)`. */
// local
function xaBeA64PpFoldMovLdrx(r: unknown, s: unknown, i1: unknown, tail_2: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  return xaBeA64PpFoldMovMemrx(r, s, i1, tail_2, lblM, linM, callUseM, singleRetP, rawMvP);
}

/** CFG-liveness post-peephole extension: bitmask fold, shift-ALU/ubfx/sbfx/ror, mul->madd/msub, tst->tbz/tbnz, mov retarget/ldrx. */
export function xaBeA64PpExtRule(ins: unknown, r1: unknown, lblM: unknown, linM: unknown, flagM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  if ((r1 === null)) {
    return null;
  } else {
    const op = head(ins);
    const i1 = head(r1);
    const tail_2 = tail(r1);
    if (((al_eq(op, sym("orr-bm")) || al_eq(op, sym("orr-bm0"))) &&
      al_equal(nth(2n, ins), 31n) &&
      (nth(1n, ins) < 31n) &&
      (!(xaBeA64PpFoldBm(ins, i1, tail_2, lblM, linM, callUseM, singleRetP, rawMvP) === null)))) {
      return xaBeA64PpFoldBm(ins, i1, tail_2, lblM, linM, callUseM, singleRetP, rawMvP);
    } else if (((al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm"))) &&
      (!(xaBeA64PpFoldShift(ins, i1, tail_2, lblM, linM, callUseM, singleRetP, rawMvP) === null)))) {
      return xaBeA64PpFoldShift(ins, i1, tail_2, lblM, linM, callUseM, singleRetP, rawMvP);
    } else if ((al_eq(op, sym("mul")) &&
      (al_eq(head(i1), sym("add-r")) || al_eq(head(i1), sym("sub-r"))) &&
      (nth(1n, ins) < 31n) &&
      (nth(2n, ins) < 31n) &&
      (nth(3n, ins) < 31n) &&
      (nth(1n, i1) < 31n) &&
      (nth(2n, i1) < 31n) &&
      (nth(3n, i1) < 31n) &&
      (al_equal(nth(1n, i1), nth(1n, ins)) ||
        al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))))) {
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
    } else if ((al_eq(op, sym("tst-bm")) &&
      al_equal(nth(3n, ins), 0n) &&
      (nth(1n, ins) < 31n) &&
      al_eq(head(i1), sym("bcond")) &&
      (al_equal(nth(1n, i1), "eq") || al_equal(nth(1n, i1), "e") || al_equal(nth(1n, i1), "ne")) &&
      (!(flagM === null)) &&
      al_truthy(xaBeA64PeepFlagsDeadBothP(tail_2, nth(2n, i1), flagM)))) {
      const bit = (al_wrap((64n - nth(2n, ins))) & 63n);
      return cons(
        [(al_equal(nth(1n, i1), "ne") ? sym("tbnz") : sym("tbz")), nth(1n, ins), bit, nth(2n, i1)],
        tail_2
      );
    } else if ((al_eq(head(i1), sym("mov-rr")) &&
      al_truthy(xaBeA64PpRetgtOkOpP(op)) &&
      (nth(1n, ins) < 29n) &&
      (nth(1n, i1) < 29n) &&
      (nth(2n, i1) === nth(1n, ins)) &&
      (!(nth(1n, i1) === nth(1n, ins))) &&
      al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
      return cons(cons(op, cons(nth(1n, i1), tail(tail(ins)))), tail_2);
    } else if ((al_eq(op, sym("mov-rr")) &&
      (nth(1n, ins) < 29n) &&
      (nth(2n, ins) < 29n) &&
      (!(nth(1n, ins) === nth(2n, ins))) &&
      (!(xaBeA64PpFoldMovLdrx(nth(1n, ins), nth(2n, ins), i1, tail_2, lblM, linM, callUseM, singleRetP, rawMvP) === null)))) {
      return xaBeA64PpFoldMovLdrx(nth(1n, ins), nth(2n, ins), i1, tail_2, lblM, linM, callUseM, singleRetP, rawMvP);
    } else {
      return xaBeA64PpExtRuleW2(ins, i1, tail_2, lblM, linM, callUseM, singleRetP, rawMvP);
    }
  }
}

/** Try non-adjacent `cset r cc; <1..3 non-flag ops>; cmp-i r 0; csel` fold, returning `(out-xs . tail)` or nil. */
export function xaBeA64PpTryCsetGap(ins: unknown, r1: unknown, lblM: unknown, linM: unknown, flagM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  if ((al_eq(head(ins), sym("cset")) && (nth(1n, ins) < 29n) && (xaBeA64CcCode(nth(2n, ins)) < 14n))) {
    return xaBeA64PpFoldCsetGap(nth(1n, ins), nth(2n, ins), r1, null, 3n, lblM, linM, flagM, callUseM, singleRetP, rawMvP);
  } else {
    return null;
  }
}

/** Remove every entry `(k -> expr)` in `vm` where `k` or `expr`'s source reg is overwritten by bitmask `dm`. */
// local
function xaBeA64VcseKill(ks: unknown, dm: unknown, vm: unknown): unknown {
  if ((ks === null)) {
    return vm;
  } else {
    const k = head(ks);
    const e = (vm.get(k) ?? null);
    const hit = (
      (!((dm & al_wrap((1n << (k & 63n)))) === 0n))
        ? true
        : (
          pairp(e)
            ? (() => {
              const t0 = head(e);
              return (
                (
                  al_eq(t0, sym("add-i")) ||
                  (al_eq(t0, sym("sub-i")) || (al_eq(t0, sym("sbfm")) || al_eq(t0, sym("ubfm"))))
                ) &&
                al_bool((!((dm & al_wrap((1n << (nth(1n, e) & 63n)))) === 0n)))
              );
            })()
            : null
        )
    );
    return xaBeA64VcseKill(tail(ks), dm, (al_truthy(hit) ? mapDel(vm, k) : vm));
  }
}

/** Extract trackable pure value-number expression `(tag ...)` for GPR def `ins`, or nil. */
// local
function xaBeA64VcseExpr(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("add-i"):
    case sym("sub-i"):
    {
      if (((nth(1n, ins) < 29n) && (nth(2n, ins) < 29n) && (!(nth(1n, ins) === nth(2n, ins))))) {
        return [op, nth(2n, ins), nth(3n, ins)];
      } else {
        return null;
      }
    }
    case sym("movz"):
    case sym("movn"):
    {
      if ((nth(1n, ins) < 29n)) {
        return [op, nth(2n, ins), nth(3n, ins)];
      } else {
        return null;
      }
    }
    case sym("orr-bm"):
    case sym("orr-bm0"):
    {
      if (((nth(1n, ins) < 29n) && al_equal(nth(2n, ins), 31n))) {
        return [op, nth(3n, ins), nth(4n, ins)];
      } else {
        return null;
      }
    }
    case sym("sbfm"):
    case sym("ubfm"):
    {
      if (((nth(1n, ins) < 29n) && (nth(2n, ins) < 29n) && (!(nth(1n, ins) === nth(2n, ins))))) {
        return [op, nth(2n, ins), nth(3n, ins), nth(4n, ins)];
      } else {
        return null;
      }
    }
    default:
    {
      return null;
    }
  }
}

/** Fold `and-r`/`orr-r`/`eor-r`/`tst-r` when one operand is tracked in `vm` as an `orr-bm`/`orr-bm0` bitmask constant. */
// local
function xaBeA64VcseBmFold(ins: unknown, vm: unknown): unknown {
  const op = head(ins);
  if (((al_eq(op, sym("and-r")) || al_eq(op, sym("orr-r")) || al_eq(op, sym("eor-r"))) &&
    (nth(1n, ins) < 31n) &&
    (nth(2n, ins) < 31n) &&
    (nth(3n, ins) < 31n))) {
    const d = nth(1n, ins);
    const a = nth(2n, ins);
    const b = nth(3n, ins);
    const eb = (vm.has(b) ? (vm.get(b) ?? null) : null);
    const ea = (
      (((eb === null) || (!(al_eq(head(eb), sym("orr-bm")) || al_eq(head(eb), sym("orr-bm0"))))) &&
        vm.has(a))
        ? (vm.get(a) ?? null)
        : null
    );
    const useB = (
      pairp(eb) &&
      ((al_eq(head(eb), sym("orr-bm")) || al_eq(head(eb), sym("orr-bm0"))) && al_bool((!(a === b))))
    );
    const useA = (
      al_bool((!al_truthy(useB))) &&
      (
        pairp(ea) &&
        ((al_eq(head(ea), sym("orr-bm")) || al_eq(head(ea), sym("orr-bm0"))) && al_bool((!(a === b))))
      )
    );
    if (al_truthy(useB)) {
      const bm0 = al_eq(head(eb), sym("orr-bm0"));
      return [
        (() => {
          switch (op) {
            case sym("and-r"):
            {
              if (al_truthy(bm0)) {
                return sym("and-bm0");
              } else {
                return sym("and-bm");
              }
            }
            case sym("orr-r"):
            {
              if (al_truthy(bm0)) {
                return sym("orr-bm0");
              } else {
                return sym("orr-bm");
              }
            }
            default:
            {
              if (al_truthy(bm0)) {
                return sym("eor-bm0");
              } else {
                return sym("eor-bm");
              }
            }
          }
        })(),
        d,
        a,
        nth(1n, eb),
        nth(2n, eb)
      ];
    } else if (al_truthy(useA)) {
      const bm0 = al_eq(head(ea), sym("orr-bm0"));
      return [
        (() => {
          switch (op) {
            case sym("and-r"):
            {
              if (al_truthy(bm0)) {
                return sym("and-bm0");
              } else {
                return sym("and-bm");
              }
            }
            case sym("orr-r"):
            {
              if (al_truthy(bm0)) {
                return sym("orr-bm0");
              } else {
                return sym("orr-bm");
              }
            }
            default:
            {
              if (al_truthy(bm0)) {
                return sym("eor-bm0");
              } else {
                return sym("eor-bm");
              }
            }
          }
        })(),
        d,
        b,
        nth(1n, ea),
        nth(2n, ea)
      ];
    } else {
      return null;
    }
  } else if ((al_eq(op, sym("tst-r")) && (nth(1n, ins) < 31n) && (nth(2n, ins) < 31n))) {
    const a = nth(1n, ins);
    const b = nth(2n, ins);
    const eb = (vm.has(b) ? (vm.get(b) ?? null) : null);
    const ea = (
      (((eb === null) || (!(al_eq(head(eb), sym("orr-bm")) || al_eq(head(eb), sym("orr-bm0"))))) &&
        vm.has(a))
        ? (vm.get(a) ?? null)
        : null
    );
    if ((pairp(eb) &&
      (al_eq(head(eb), sym("orr-bm")) || al_eq(head(eb), sym("orr-bm0"))) &&
      (!(a === b)))) {
      return [(al_eq(head(eb), sym("orr-bm0")) ? sym("tst-bm0") : sym("tst-bm")), a, nth(1n, eb), nth(2n, eb)];
    } else if ((pairp(ea) &&
      (al_eq(head(ea), sym("orr-bm")) || al_eq(head(ea), sym("orr-bm0"))) &&
      (!(a === b)))) {
      return [(al_eq(head(ea), sym("orr-bm0")) ? sym("tst-bm0") : sym("tst-bm")), b, nth(1n, ea), nth(2n, ea)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Intersect two available-expression maps (`'top` is the lattice identity element). */
// local
function xaBeA64AcseMeetKeys(ks: unknown, m1: unknown, m2: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const v = (m1.get(k) ?? null);
    return xaBeA64AcseMeetKeys(tail(ks), m1, m2, ((m2.has(k) && al_equal((m2.get(k) ?? null), v)) ? mapPut(acc, k, v) : acc));
  }
}

/** Lattice meet `m1 ^ m2` for forward available-expression dataflow. */
// local
function xaBeA64AcseMeet(m1: unknown, m2: unknown): unknown {
  if (al_eq(m1, sym("top"))) {
    return m2;
  } else if (al_eq(m2, sym("top"))) {
    return m1;
  } else if (((al_len(m1) === 0n) || (al_len(m2) === 0n))) {
    return new Map();
  } else {
    return xaBeA64AcseMeetKeys(mapKeys(m1), m1, m2, new Map());
  }
}

/** True when two available-expression maps have identical key/value bindings. */
// local
function xaBeA64AcseEqKeys(ks: unknown, m1: unknown, m2: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if ((m2.has(head(ks)) && al_equal((m1.get(head(ks)) ?? null), (m2.get(head(ks)) ?? null)))) {
    return xaBeA64AcseEqKeys(tail(ks), m1, m2);
  } else {
    return null;
  }
}

/** Compare two available-expression states (`'top` or map) for fixpoint convergence. */
// local
function xaBeA64AcseStateEqP(a: unknown, b: unknown): unknown {
  if (al_eq(a, b)) {
    return true;
  } else if ((al_eq(a, sym("top")) || al_eq(b, sym("top")))) {
    return null;
  } else if ((!(al_len(a) === al_len(b)))) {
    return null;
  } else {
    return xaBeA64AcseEqKeys(mapKeys(a), a, b);
  }
}

/** Split AArch64 IR list `xs` into basic blocks `(vec-of (list insns-list succ-lbls ft-p))` + `lbl -> bid` map, or nil if `br`. */
// local
function xaBeA64AcseSplit(xs: unknown, bid: bigint, curRev: unknown, lblM: unknown, blksRev: unknown): unknown {
  if ((xs === null)) {
    const all = (pairp(curRev) ? cons([reverse(curRev), null, null], blksRev) : blksRev);
    return cons(xaAirListToVec(reverse(all)), lblM);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (al_eq(op, sym("br"))) {
      return null;
    } else if (al_eq(op, sym("lbl"))) {
      if ((curRev === null)) {
        return xaBeA64AcseSplit(r1, bid, [ins], mapPut(lblM, head(tail(ins)), bid), blksRev);
      } else {
        const nb = al_wrap((bid + 1n));
        return xaBeA64AcseSplit(r1, nb, [ins], mapPut(lblM, head(tail(ins)), nb), cons([reverse(curRev), null, true], blksRev));
      }
    } else if ((al_eq(op, sym("b")) || al_eq(op, sym("b-far")))) {
      return xaBeA64AcseSplit(r1, al_wrap((bid + 1n)), null, lblM, cons([reverse(cons(ins, curRev)), [head(tail(ins))], null], blksRev));
    } else if ((al_eq(op, sym("ret")) || al_eq(op, sym("brk")))) {
      return xaBeA64AcseSplit(r1, al_wrap((bid + 1n)), null, lblM, cons([reverse(cons(ins, curRev)), null, null], blksRev));
    } else if (al_truthy((() => {
      const tgt = xaBeA64LhJmpTgt(ins);
      return al_bool((!(tgt === null)));
    })())) {
      return xaBeA64AcseSplit(r1, al_wrap((bid + 1n)), null, lblM, cons([reverse(cons(ins, curRev)), [xaBeA64LhJmpTgt(ins)], true], blksRev));
    } else {
      return xaBeA64AcseSplit(r1, bid, cons(ins, curRev), lblM, blksRev);
    }
  }
}

/** Transfer one basic block's instruction list `insns` through available-expression map `vm`, returning `out-vm`. */
// local
function xaBeA64AcseXfer(insns: unknown, vm: unknown): unknown {
  if ((insns === null)) {
    return vm;
  } else {
    const ins = head(insns);
    const op = head(ins);
    const r1 = tail(insns);
    if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")) || al_eq(op, sym("svc")))) {
      return xaBeA64AcseXfer(r1, new Map());
    } else if (al_truthy((() => {
      const e = xaBeA64VcseExpr(ins);
      return al_bool((!(e === null)));
    })())) {
      const e = xaBeA64VcseExpr(ins);
      const d = nth(1n, ins);
      if ((vm.has(d) && al_equal((vm.get(d) ?? null), e))) {
        return xaBeA64AcseXfer(r1, vm);
      } else {
        return xaBeA64AcseXfer(r1, mapPut(xaBeA64VcseKill(mapKeys(vm), al_wrap((1n << (d & 63n))), vm), d, e));
      }
    } else {
      const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
      const dm0 = (ud >> 29n);
      const dm = (
        (al_eq(op, sym("movk")) && (nth(1n, ins) < 29n))
          ? (dm0 | al_wrap((1n << (nth(1n, ins) & 63n))))
          : dm0
      );
      const vm1 = ((ud === 536870911n) ? new Map() : ((dm === 0n) ? vm : xaBeA64VcseKill(mapKeys(vm), dm, vm)));
      return xaBeA64AcseXfer(r1, vm1);
    }
  }
}

/** Propagate `out-vm` across a basic-block boundary into `tbid`, stripping `x16`/`x17` (AArch64 veneer/A-CSP discipline). */
// local
function xaBeA64AcsePropEdge(tbid: bigint, nb: bigint, outVm: unknown, inM: unknown, chg: unknown): unknown {
  if (((tbid < 0n) || (tbid >= nb))) {
    return cons(chg, inM);
  } else {
    const safeVm = ((al_len(outVm) === 0n) ? outVm : xaBeA64VcseKill(mapKeys(outVm), 196608n, outVm));
    const old = (inM.has(tbid) ? (inM.get(tbid) ?? null) : sym("top"));
    const nw = xaBeA64AcseMeet(old, safeVm);
    if (al_truthy(xaBeA64AcseStateEqP(old, nw))) {
      return cons(chg, inM);
    } else {
      return cons(true, mapPut(inM, tbid, nw));
    }
  }
}

/** One forward sweep of Kildall available-expression dataflow over `bvec[0..nb)`. */
// local
function xaBeA64AcseSweep(bvec: unknown, i: bigint, nb: bigint, lblM: unknown, inM: unknown, chg: unknown): unknown {
  if ((i >= nb)) {
    return cons(chg, inM);
  } else {
    const st = (inM.has(i) ? (inM.get(i) ?? null) : sym("top"));
    if (al_eq(st, sym("top"))) {
      return xaBeA64AcseSweep(bvec, al_wrap((i + 1n)), nb, lblM, inM, chg);
    } else {
      const blk = al_vec_ref(bvec, i);
      const outVm = xaBeA64AcseXfer(nth(0n, blk), st);
      const succs = nth(1n, blk);
      const ftP = nth(2n, blk);
      const r1 = (
        (pairp(succs) && lblM.has(head(succs)))
          ? xaBeA64AcsePropEdge((lblM.get(head(succs)) ?? null), nb, outVm, inM, chg)
          : cons(chg, inM)
      );
      const r2 = (al_truthy(ftP) ? xaBeA64AcsePropEdge(al_wrap((i + 1n)), nb, outVm, tail(r1), head(r1)) : r1);
      return xaBeA64AcseSweep(bvec, al_wrap((i + 1n)), nb, lblM, tail(r2), head(r2));
    }
  }
}

/** Iterate available-expression dataflow to exact fixpoint (`<= rem` sweeps), returning `in-m` or nil if unconverged. */
// local
function xaBeA64AcseSolve(bvec: unknown, nb: bigint, lblM: unknown, inM: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return null;
  } else {
    const r = xaBeA64AcseSweep(bvec, 0n, nb, lblM, inM, null);
    if ((!al_truthy(head(r)))) {
      return tail(r);
    } else {
      return xaBeA64AcseSolve(bvec, nb, lblM, tail(r), al_wrap((rem - 1n)));
    }
  }
}

/** Rewrite one basic block using converged entry available-expression map `vm`, appending reversed output onto `acc`. */
// local
function xaBeA64AcseRwBlk(insns: unknown, vm: unknown, acc: unknown): unknown {
  if ((insns === null)) {
    return acc;
  } else {
    const ins = head(insns);
    const op = head(ins);
    const r1 = tail(insns);
    if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")) || al_eq(op, sym("svc")))) {
      return xaBeA64AcseRwBlk(r1, new Map(), cons(ins, acc));
    } else if (al_truthy((() => {
      const e = xaBeA64VcseExpr(ins);
      return al_bool((!(e === null)));
    })())) {
      const e = xaBeA64VcseExpr(ins);
      const d = nth(1n, ins);
      if ((vm.has(d) && al_equal((vm.get(d) ?? null), e))) {
        return xaBeA64AcseRwBlk(r1, vm, acc);
      } else {
        return xaBeA64AcseRwBlk(r1, mapPut(xaBeA64VcseKill(mapKeys(vm), al_wrap((1n << (d & 63n))), vm), d, e), cons(ins, acc));
      }
    } else if (al_truthy((() => {
      const bf = xaBeA64VcseBmFold(ins, vm);
      return al_bool((!(bf === null)));
    })())) {
      const bf = xaBeA64VcseBmFold(ins, vm);
      const dm = (xaBeA64PeepLiveUd(bf, 0n, 0n, null) >> 29n);
      const vm1 = ((dm === 0n) ? vm : xaBeA64VcseKill(mapKeys(vm), dm, vm));
      return xaBeA64AcseRwBlk(r1, vm1, cons(bf, acc));
    } else {
      const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
      const dm0 = (ud >> 29n);
      const dm = (
        (al_eq(op, sym("movk")) && (nth(1n, ins) < 29n))
          ? (dm0 | al_wrap((1n << (nth(1n, ins) & 63n))))
          : dm0
      );
      const vm1 = ((ud === 536870911n) ? new Map() : ((dm === 0n) ? vm : xaBeA64VcseKill(mapKeys(vm), dm, vm)));
      return xaBeA64AcseRwBlk(r1, vm1, cons(ins, acc));
    }
  }
}

/** Emit rewritten IR across all blocks `bvec[0..nb)` using converged `in-m`. */
// local
function xaBeA64AcseRwAll(bvec: unknown, i: bigint, nb: bigint, inM: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(bvec, i);
    const st = (inM.has(i) ? (inM.get(i) ?? null) : sym("top"));
    const vm = (al_eq(st, sym("top")) ? new Map() : st);
    return xaBeA64AcseRwAll(bvec, al_wrap((i + 1n)), nb, inM, xaBeA64AcseRwBlk(nth(0n, blk), vm, acc));
  }
}

/** Seed `in-m` with empty `(map)` for every local label whose address is taken via `adr-lbl`/`adr-lbl-add` (e.g. catch handlers). */
// local
function xaBeA64AcseSeedAdr(xs: unknown, lblM: unknown, inM: unknown): unknown {
  if ((xs === null)) {
    return inM;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const in1 = (
      ((al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-lbl-add"))) && lblM.has(nth(2n, ins)))
        ? mapPut(inM, (lblM.get(nth(2n, ins)) ?? null), new Map())
        : inM
    );
    return xaBeA64AcseSeedAdr(tail(xs), lblM, in1);
  }
}

/**
 * CFG-wide Kildall available-expression CSE (`add-i`/`sub-i`/`movz`/`orr-bm`/`sbfm`/`ubfm`) + bitmask immediate folding.
 * Eliminates redundant `add x16, base, #disp` across negative-index cold diamonds and loops, failing closed if unconverged.
 */
export function xaBeA64PpValCse(xs: unknown): unknown {
  const sp = xaBeA64AcseSplit(xs, 0n, null, new Map(), null);
  if ((sp === null)) {
    return xs;
  } else {
    const bvec = head(sp);
    const lblM = tail(sp);
    const nb = al_len(bvec);
    if (((nb === 0n) || (nb > 800n))) {
      return xs;
    } else {
      const in0 = xaBeA64AcseSeedAdr(xs, lblM, mapPut(new Map(), 0n, new Map()));
      const inM = xaBeA64AcseSolve(bvec, nb, lblM, in0, 8n);
      if ((inM === null)) {
        return xs;
      } else {
        return xaBeA64AcseRwAll(bvec, 0n, nb, inM, null);
      }
    }
  }
}

/** Collect referenced branch/address-target labels into a map, or return `nil` if indirect `br` exists. */
// local
function xaBeA64PpRefLbls(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_eq(op, sym("br"))) {
      return null;
    } else {
      const tgt = (() => {
        switch (op) {
          case sym("b"):
          case sym("b-far"):
          {
            return head(tail(ins));
          }
          case sym("adr-lbl"):
          case sym("adr-lbl-add"):
          case sym("adr-ldr-x"):
          {
            return nth(2n, ins);
          }
          case sym("adr-str-x"):
          {
            return nth(3n, ins);
          }
          default:
          {
            return xaBeA64LhJmpTgt(ins);
          }
        }
      })();
      return xaBeA64PpRefLbls(tail(xs), ((tgt === null) ? m : mapPut(m, tgt, true)));
    }
  }
}

/** Remove all `[x29, off] -> reg` entries whose mapped reg is in bitmask `def-m`. */
// local
function xaBeA64FpKillMask(ks: unknown, defM: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else if (al_truthy((() => {
    const r = (m.get(head(ks)) ?? null);
    return (numberp(r) && al_bool((!((defM & al_wrap((1n << (r & 63n)))) === 0n))));
  })())) {
    return xaBeA64FpKillMask(tail(ks), defM, mapDel(m, head(ks)));
  } else {
    return xaBeA64FpKillMask(tail(ks), defM, m);
  }
}

/** Intra-block `[x29, off]` spill/root slot reload forwarding across conditional branches and unreferenced labels (`safe-min <= off < -8`). */
// local
function xaBeA64PpFwdFpLoop(xs: unknown, refl: unknown, safeMin: unknown, fm: unknown, acc: unknown, chg: unknown): unknown {
  if ((xs === null)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((al_eq(op, sym("lbl")) && (!(refl === null)) && (!refl.has(head(tail(ins)))))) {
      return xaBeA64PpFwdFpLoop(r1, refl, safeMin, fm, cons(ins, acc), chg);
    } else if ((al_eq(op, sym("lbl")) ||
      al_eq(op, sym("bl")) ||
      al_eq(op, sym("blr")) ||
      al_eq(op, sym("svc")) ||
      al_eq(op, sym("b")) ||
      al_eq(op, sym("b-far")) ||
      al_eq(op, sym("ret")) ||
      al_eq(op, sym("br")) ||
      al_eq(op, sym("brk")))) {
      return xaBeA64PpFwdFpLoop(r1, refl, safeMin, new Map(), cons(ins, acc), chg);
    } else if (((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) &&
      (nth(2n, ins) === 29n) &&
      (nth(3n, ins) >= safeMin) &&
      (nth(3n, ins) < -8n) &&
      (nth(1n, ins) < 29n))) {
      const rd = nth(1n, ins);
      const off = nth(3n, ins);
      const hit = (fm.has(off) ? (fm.get(off) ?? null) : -1n);
      if ((hit === rd)) {
        return xaBeA64PpFwdFpLoop(r1, refl, safeMin, fm, acc, true);
      } else if ((hit >= 0n)) {
        const fm1 = xaBeA64FpKillMask(mapKeys(fm), al_wrap((1n << (rd & 63n))), fm);
        return xaBeA64PpFwdFpLoop(r1, refl, safeMin, mapPut(fm1, off, hit), cons([sym("mov-rr"), rd, hit], acc), true);
      } else {
        const fm1 = xaBeA64FpKillMask(mapKeys(fm), al_wrap((1n << (rd & 63n))), fm);
        return xaBeA64PpFwdFpLoop(r1, refl, safeMin, (((rd === 16n) || (rd === 17n)) ? fm1 : mapPut(fm1, off, rd)), cons(ins, acc), chg);
      }
    } else if (((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) && (nth(2n, ins) === 29n))) {
      const rv = nth(1n, ins);
      const off = nth(3n, ins);
      const fm1 = ((!((off & 7n) === 0n)) ? new Map() : mapDel(fm, off));
      const fm2 = (
        (((off & 7n) === 0n) &&
          (off >= safeMin) &&
          (off < -8n) &&
          (rv < 29n) &&
          (!(rv === 16n)) &&
          (!(rv === 17n)))
          ? mapPut(fm1, off, rv)
          : fm1
      );
      return xaBeA64PpFwdFpLoop(r1, refl, safeMin, fm2, cons(ins, acc), chg);
    } else if ((al_eq(op, sym("stp-off")) && (nth(3n, ins) === 29n))) {
      const rt1 = nth(1n, ins);
      const rt2 = nth(2n, ins);
      const o1 = al_wrap((nth(4n, ins) * 8n));
      const o2 = al_wrap((o1 + 8n));
      const fm1 = mapDel(mapDel(fm, o1), o2);
      const fm2 = (
        ((o1 >= safeMin) && (o1 < -8n) && (rt1 < 29n) && (!(rt1 === 16n)) && (!(rt1 === 17n)))
          ? mapPut(fm1, o1, rt1)
          : fm1
      );
      const fm3 = (
        ((o2 >= safeMin) && (o2 < -8n) && (rt2 < 29n) && (!(rt2 === 16n)) && (!(rt2 === 17n)))
          ? mapPut(fm2, o2, rt2)
          : fm2
      );
      return xaBeA64PpFwdFpLoop(r1, refl, safeMin, fm3, cons(ins, acc), chg);
    } else if ((al_eq(op, sym("ldp-off")) && (nth(3n, ins) === 29n))) {
      const rt1 = nth(1n, ins);
      const rt2 = nth(2n, ins);
      const o1 = al_wrap((nth(4n, ins) * 8n));
      const o2 = al_wrap((o1 + 8n));
      const dm = (((rt1 < 29n) ? al_wrap((1n << (rt1 & 63n))) : 0n) | ((rt2 < 29n) ? al_wrap((1n << (rt2 & 63n))) : 0n));
      const fm1 = (((rt1 === 29n) || (rt2 === 29n)) ? new Map() : xaBeA64FpKillMask(mapKeys(fm), dm, fm));
      const fm2 = (
        ((o1 >= safeMin) && (o1 < -8n) && (rt1 < 29n) && (!(rt1 === 16n)) && (!(rt1 === 17n)))
          ? mapPut(fm1, o1, rt1)
          : fm1
      );
      const fm3 = (
        ((o2 >= safeMin) && (o2 < -8n) && (rt2 < 29n) && (!(rt2 === 16n)) && (!(rt2 === 17n)))
          ? mapPut(fm2, o2, rt2)
          : fm2
      );
      return xaBeA64PpFwdFpLoop(r1, refl, safeMin, fm3, cons(ins, acc), chg);
    } else if (((al_truthy((() => {
          switch (op) {
            case sym("stur-x"):
            case sym("str-x"):
            case sym("stur-w"):
            case sym("str-w"):
            case sym("stur-h"):
            case sym("str-h"):
            case sym("stur-b"):
            case sym("str-b"):
            case sym("stur-d"):
            case sym("str-d"):
            case sym("stur-s"):
            case sym("str-s"):
            case sym("stur-q"):
            case sym("str-q"):
            case sym("str-rx"):
            case sym("str-rw"):
            case sym("str-rh"):
            case sym("str-rb"):
            case sym("str-rd"):
            case sym("str-rs"):
            case sym("str-rq"):
            case sym("stlr-x"):
            case sym("stlr-w"):
            case sym("stlr-h"):
            case sym("stlr-b"):
            {
              return true;
            }
            default:
            {
              return null;
            }
          }
        })()) &&
        ((nth(2n, ins) === 29n) || (nth(2n, ins) === 31n))) ||
      (al_truthy((() => {
          switch (op) {
            case sym("stp-off"):
            case sym("stp-d-off"):
            case sym("stp-q-off"):
            case sym("stp-pre"):
            case sym("ldp-post"):
            {
              return true;
            }
            default:
            {
              return null;
            }
          }
        })()) &&
        ((nth(3n, ins) === 29n) || (nth(3n, ins) === 31n))) ||
      al_truthy((() => {
        switch (op) {
          case sym("stlxr-x"):
          case sym("stlxr-w"):
          case sym("stlxr-h"):
          case sym("stlxr-b"):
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
          case sym("adr-str-x"):
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()))) {
      return xaBeA64PpFwdFpLoop(r1, refl, safeMin, new Map(), cons(ins, acc), chg);
    } else {
      const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
      const dm0 = (ud >> 29n);
      const dm = (
        (al_eq(op, sym("movk")) && (nth(1n, ins) < 29n))
          ? (dm0 | al_wrap((1n << (nth(1n, ins) & 63n))))
          : dm0
      );
      const fm1 = ((ud === 536870911n) ? new Map() : (((al_eq(op, sym("movk")) || al_truthy(xaBeA64PeepSingleGprDefP(op))) &&
        al_equal(nth(1n, ins), 29n)) ? new Map() : ((dm === 0n) ? fm : xaBeA64FpKillMask(mapKeys(fm), dm, fm))));
      return xaBeA64PpFwdFpLoop(r1, refl, safeMin, fm1, cons(ins, acc), chg);
    }
  }
}

/** Run intra-block `[x29, off]` frame reload forwarding when `safe-min < -8` (returns `xs` eq-identical if unchanged). */
export function xaBeA64PpFwdFpReloads(xs: unknown, safeMin: unknown): unknown {
  if ((safeMin >= -8n)) {
    return xs;
  } else {
    const r = xaBeA64PpFwdFpLoop(xs, xaBeA64PpRefLbls(xs, new Map()), safeMin, new Map(), null, null);
    if ((r === null)) {
      return xs;
    } else {
      return r;
    }
  }
}

/** True when `op` is an AArch64 register-offset load or store `(op rt rn rm sbit)`. */
export function xaBeA64LhRegoffOpP(op: unknown): unknown {
  switch (op) {
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when `op` is a register-offset store (reads `rt` as well as `rn` and `rm`). */
export function xaBeA64LhRegoffStP(op: unknown): unknown {
  switch (op) {
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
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
 * Local jump target of any direct branch (`b`/`b-far` and every conditional or `-far` form), or nil.
 * Unlike `xa-be-a64-peep-br-tgt`, unconditional jumps count, so a cold path re-entering a loop is seen.
 */
export function xaBeA64LhJmpTgt(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("b"):
    case sym("b-far"):
    {
      return head(tail(ins));
    }
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("cbz-far"):
    case sym("cbnz-far"):
    {
      return nth(2n, ins);
    }
    case sym("tbz"):
    case sym("tbnz"):
    case sym("tbz-far"):
    case sym("tbnz-far"):
    {
      return nth(3n, ins);
    }
    default:
    {
      return null;
    }
  }
}

/** Index labels (`lbl -> idx`) and jump target counts (`lbl -> count`) across IR vector `v`. */
// local
function xaBeA64LhIndex(v: unknown, i: bigint, n: bigint, lpos: unknown, jcnt: unknown): unknown {
  if ((i >= n)) {
    return cons(lpos, jcnt);
  } else {
    const ins = al_vec_ref(v, i);
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      return xaBeA64LhIndex(v, al_wrap((i + 1n)), n, mapPut(lpos, head(tail(ins)), i), jcnt);
    } else {
      const tgt = xaBeA64LhJmpTgt(ins);
      if ((!(tgt === null))) {
        return xaBeA64LhIndex(v, al_wrap((i + 1n)), n, lpos, mapPut(jcnt, tgt, al_wrap(((jcnt.has(tgt) ? (jcnt.get(tgt) ?? null) : 0n) + 1n))));
      } else {
        return xaBeA64LhIndex(v, al_wrap((i + 1n)), n, lpos, jcnt);
      }
    }
  }
}

/** Find the last backedge index `j > h` targeting `lbl`, or -1. */
// local
function xaBeA64LhLastBe(v: unknown, i: bigint, n: bigint, lbl: unknown, best: bigint): unknown {
  if ((i >= n)) {
    return best;
  } else {
    const tgt = xaBeA64LhJmpTgt(al_vec_ref(v, i));
    return xaBeA64LhLastBe(v, al_wrap((i + 1n)), n, lbl, (al_equal(tgt, lbl) ? i : best));
  }
}

/** Return live-in GPR bitmask at label `lbl` using `lbl-m` and `lin-m` (dense `i64-vec` or map), failing closed to all-live. */
export function xaBeA64LhLiveAt(lbl: unknown, lblM: unknown, linM: unknown): unknown {
  if ((!lblM.has(lbl))) {
    return 536870911n;
  } else {
    const bid = (lblM.get(lbl) ?? null);
    if ((!mapp(linM))) {
      if (((bid >= 0n) && (bid < al_len(linM)))) {
        return al_vec_ref(linM, bid);
      } else {
        return 536870911n;
      }
    } else if (linM.has(bid)) {
      return (linM.get(bid) ?? null);
    } else {
      return 536870911n;
    }
  }
}

/** Public entry to `xa-be-a64-lh-index` for cold-diamond segment base hoisting. */
export function xaBeA64LhIndexPub(v: unknown, i: unknown, n: unknown, lpos: unknown, jcnt: unknown): unknown {
  return xaBeA64LhIndex(v, i, n, lpos, jcnt);
}

/** Scan natural loop slice `v[h..be]`: verify call-free, single-entry (or pure cold diamonds), collect `(def-m touch-m exit-live cands)`. */
// local
function xaBeA64LhScanLoop(v: unknown, i: bigint, h: bigint, be: bigint, n: bigint, lpos: unknown, jcnt: unknown, jsrc: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown, defM: bigint, tchM: bigint, exM: bigint, inJcnt: unknown, llist: unknown, cands: unknown): unknown {
  if ((i > be)) {
    if ((!pairp(cands))) {
      return null;
    } else if (al_truthy(xaBeA64LhSingleEntryP(llist, jcnt, inJcnt))) {
      return [defM, tchM, exM, cands];
    } else {
      const cd = xaBeA64LhCheckEntries(v, llist, n, h, be, jcnt, jsrc, lblM, linM, 0n, 0n, 0n);
      if ((cd === null)) {
        return null;
      } else {
        return [(defM | nth(1n, cd)), (tchM | (nth(0n, cd) | nth(1n, cd))), (exM | nth(2n, cd)), cands];
      }
    }
  } else {
    const ins = al_vec_ref(v, i);
    const op = head(ins);
    if (al_truthy((() => {
      switch (op) {
        case sym("bl"):
        case sym("blr"):
        case sym("svc"):
        case sym("brk"):
        case sym("br"):
        case sym("ret"):
        case sym("adr-lbl"):
        case sym("adr-lbl-add"):
        case sym("adr-ldr-x"):
        case sym("adr-str-x"):
        case sym("b-far"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return null;
    } else {
      const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
      const u = (ud & 536870911n);
      const d0 = (ud >> 29n);
      const d = (
        (al_eq(op, sym("movk")) && (nth(1n, ins) < 29n))
          ? (d0 | al_wrap((1n << (nth(1n, ins) & 63n))))
          : d0
      );
      if ((ud === 536870911n)) {
        return null;
      } else {
        const dm1 = (defM | d);
        const tm1 = (tchM | (u | d));
        const ll1 = (al_eq(op, sym("lbl")) ? cons(head(tail(ins)), llist) : llist);
        const tgt = xaBeA64LhJmpTgt(ins);
        const tpos = (((!(tgt === null)) && lpos.has(tgt)) ? (lpos.get(tgt) ?? null) : -1n);
        const inTgt = (al_bool((tpos >= h)) && al_bool((tpos <= be)));
        const ij1 = (
          al_truthy(inTgt)
            ? mapPut(inJcnt, tgt, al_wrap(((inJcnt.has(tgt) ? (inJcnt.get(tgt) ?? null) : 0n) + 1n)))
            : inJcnt
        );
        const ex1 = (((!(tgt === null)) && (!al_truthy(inTgt))) ? (exM | xaBeA64LhLiveAt(tgt, lblM, linM)) : exM);
        const c1 = (
          ((al_eq(op, sym("add-i")) || al_eq(op, sym("sub-i"))) &&
            al_equal(nth(1n, ins), 16n) &&
            (nth(2n, ins) < 29n) &&
            (!(nth(2n, ins) === 16n)) &&
            (!(nth(2n, ins) === 17n)) &&
            (i < be) &&
            al_truthy((() => {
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
                                  const t16 = xaBeA64LhVecTail(v, p2, e2, null);
                                  return xaBeA64PpDeadAfterP(16n, t16, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 128n);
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
            })()))
            ? cons([i, op, nth(2n, ins), nth(3n, ins)], cands)
            : cands
        );
        return xaBeA64LhScanLoop(v, al_wrap((i + 1n)), h, be, n, lpos, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, dm1, tm1, ex1, ij1, ll1, c1);
      }
    }
  }
}

/** True when every label inside `[h..be]` receives 100% of its incoming jumps from inside `[h..be]` (single-entry loop). */
// local
function xaBeA64LhSingleEntryP(llist: unknown, jcnt: unknown, inJcnt: unknown): unknown {
  if ((llist === null)) {
    return true;
  } else if (al_truthy((() => {
    const l = head(llist);
    return al_bool(((jcnt.has(l) ? (jcnt.get(l) ?? null) : 0n) === (inJcnt.has(l) ? (inJcnt.get(l) ?? null) : 0n)));
  })())) {
    return xaBeA64LhSingleEntryP(tail(llist), jcnt, inJcnt);
  } else {
    return null;
  }
}

/** Build `(key -> reg)` and preheader insns for loop-invariant `(op base disp)` pairs using dead caller-saved GPRs. */
// local
function xaBeA64LhAssign(cands: unknown, defM: unknown, hLin: unknown, busyM: unknown, tail_2: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown, r: bigint, lim: bigint, km: unknown, pins: unknown): unknown {
  if (((cands === null) || (lim <= 0n) || (r >= 16n))) {
    return cons(km, reverse(pins));
  } else {
    const c = head(cands);
    const op = nth(1n, c);
    const base = nth(2n, c);
    const disp = nth(3n, c);
    const k = ((al_eq(op, sym("add-i")) ? "+" : "-") + (al_str(base) + (":" + al_str(disp))));
    if (((!((defM & al_wrap((1n << (base & 63n)))) === 0n)) ||
      ((hLin & al_wrap((1n << (base & 63n)))) === 0n) ||
      km.has(k))) {
      return xaBeA64LhAssign(tail(cands), defM, hLin, busyM, tail_2, lblM, linM, callUseM, singleRetP, rawMvP, r, lim, km, pins);
    } else {
      const fr = xaBeA64LhFindFree(r, busyM, tail_2, lblM, linM, callUseM, singleRetP, rawMvP);
      if ((fr < 0n)) {
        return cons(km, reverse(pins));
      } else {
        return xaBeA64LhAssign(tail(cands), defM, hLin, (busyM | al_wrap((1n << (fr & 63n)))), tail_2, lblM, linM, callUseM, singleRetP, rawMvP, al_wrap((fr + 1n)), al_wrap((lim - 1n)), mapPut(km, k, fr), cons([op, fr, base, disp], pins));
      }
    }
  }
}

/** Find next free caller-saved GPR `r in [r0..15]` not in `busy-m` and proven dead at loop fallthrough `tail`. */
// local
function xaBeA64LhFindFree(r: bigint, busyM: bigint, tail_2: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  if ((r >= 16n)) {
    return -1n;
  } else if ((((busyM & al_wrap((1n << (r & 63n)))) === 0n) &&
    ((tail_2 === null) ||
      al_truthy(xaBeA64PpDeadAfterP(r, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))))) {
    return r;
  } else {
    return xaBeA64LhFindFree(al_wrap((r + 1n)), busyM, tail_2, lblM, linM, callUseM, singleRetP, rawMvP);
  }
}

/** Rewrite loop slice `v[i..be]` replacing hoisted `(add-i/sub-i 16 base disp); (ldr/str-r* rt 16 rm sbit)` in `pos-m` with `xT`. */
// local
function xaBeA64LhRwSlice(v: unknown, i: bigint, be: bigint, km: unknown, posM: unknown, acc: unknown): unknown {
  if ((i > be)) {
    return acc;
  } else {
    const ins = al_vec_ref(v, i);
    const op = head(ins);
    if ((posM.has(i) && (i < be))) {
      const k = ((al_eq(op, sym("add-i")) ? "+" : "-") + (al_str(nth(2n, ins)) + (":" + al_str(nth(3n, ins)))));
      const nx = al_vec_ref(v, al_wrap((i + 1n)));
      if (km.has(k)) {
        return xaBeA64LhRwSlice(v, al_wrap((i + 2n)), be, km, posM, cons([head(nx), nth(1n, nx), (km.get(k) ?? null), nth(3n, nx), nth(4n, nx)], acc));
      } else {
        return xaBeA64LhRwSlice(v, al_wrap((i + 1n)), be, km, posM, cons(ins, acc));
      }
    } else {
      return xaBeA64LhRwSlice(v, al_wrap((i + 1n)), be, km, posM, cons(ins, acc));
    }
  }
}

/** Record verified candidate instruction indices into a fast lookup map. */
// local
function xaBeA64LhPosMap(cands: unknown, m: unknown): unknown {
  if ((cands === null)) {
    return m;
  } else {
    return xaBeA64LhPosMap(tail(cands), mapPut(m, nth(0n, head(cands)), true));
  }
}

/** Build tail instruction list `v[i..e)` for exact fallthrough liveness checks (`e - i >= 34` when not at end of function). */
export function xaBeA64LhVecTail(v: unknown, i: bigint, e: bigint, acc: unknown): unknown {
  if ((i >= e)) {
    return reverse(acc);
  } else {
    return xaBeA64LhVecTail(v, al_wrap((i + 1n)), e, cons(al_vec_ref(v, i), acc));
  }
}

/** Walk AArch64 IR vector `v`, hoisting loop-invariant `add/sub x16, base, #disp` out of call-free single-entry loops. */
// local
function xaBeA64LhWalk(v: unknown, i: bigint, n: bigint, lpos: unknown, jcnt: unknown, jsrc: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const ins = al_vec_ref(v, i);
    const op = head(ins);
    if ((al_eq(op, sym("lbl")) &&
      (i > 0n) &&
      jcnt.has(head(tail(ins))) &&
      (!(al_truthy((() => {
        switch (head(al_vec_ref(v, al_wrap((i - 1n))))) {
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
      })()))))) {
      const lbl = head(tail(ins));
      const be = xaBeA64LhLastBe(v, al_wrap((i + 1n)), n, lbl, -1n);
      const sc = (
        (be > i)
          ? xaBeA64LhScanLoop(v, i, i, be, n, lpos, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, 0n, 0n, 0n, new Map(), null, null)
          : null
      );
      if ((sc === null)) {
        return xaBeA64LhWalk(v, al_wrap((i + 1n)), n, lpos, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, cons(ins, acc), chg);
      } else {
        const defM = nth(0n, sc);
        const tchM = nth(1n, sc);
        const exM = nth(2n, sc);
        const cands = nth(3n, sc);
        const hLin = xaBeA64LhLiveAt(lbl, lblM, linM);
        const busyM = (hLin | (tchM | exM));
        const ftP = al_bool((!(al_eq(head(al_vec_ref(v, be)), sym("b")))));
        const tail_2 = (
          (al_truthy(ftP) && (al_wrap((be + 1n)) < n))
            ? xaBeA64LhVecTail(v, al_wrap((be + 1n)), ((al_wrap((be + 36n)) < n) ? al_wrap((be + 36n)) : n), null)
            : null
        );
        const as = xaBeA64LhAssign(reverse(cands), defM, hLin, busyM, tail_2, lblM, linM, callUseM, singleRetP, rawMvP, 0n, 4n, new Map(), null);
        const km = head(as);
        const pins = tail(as);
        if ((pins === null)) {
          return xaBeA64LhWalk(v, al_wrap((i + 1n)), n, lpos, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, cons(ins, acc), chg);
        } else {
          const acc1 = xaRevPrepend(pins, acc);
          const acc2 = xaBeA64LhRwSlice(v, i, be, km, xaBeA64LhPosMap(cands, new Map()), acc1);
          return xaBeA64LhWalk(v, al_wrap((be + 1n)), n, lpos, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, acc2, true);
        }
      }
    } else {
      return xaBeA64LhWalk(v, al_wrap((i + 1n)), n, lpos, jcnt, jsrc, lblM, linM, callUseM, singleRetP, rawMvP, cons(ins, acc), chg);
    }
  }
}

/** Hoist loop-invariant `(add-i/sub-i 16 base disp)` out of call-free single-entry AArch64 loops into dead caller-saved GPRs. */
export function xaBeA64PpHoistBaseOff(ir: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  const v = xaAirListToVec(ir);
  const n = al_len(v);
  if ((n < 6n)) {
    return ir;
  } else {
    const ix = xaBeA64LhIndex(v, 0n, n, new Map(), new Map());
    const jsrc = xaBeA64CdJsrc(v, 0n, n, new Map());
    const rw = xaBeA64LhWalk(v, 0n, n, head(ix), tail(ix), jsrc, lblM, linM, callUseM, singleRetP, rawMvP, null, null);
    if ((rw === null)) {
      return ir;
    } else {
      return rw;
    }
  }
}

/** True when `tgt` is a fatal non-returning exit trap (never returns or triggers GC recovery in caller). */
export function xaBeA64AbTrapP(tgt: unknown): unknown {
  return (
    stringp(tgt) &&
    (
      al_equal(tgt, "rt_prim_oob") ||
      (
        al_equal(tgt, "rt_prim_oob_val") ||
        (
          al_equal(tgt, "rt_div_zero") ||
          (
            al_equal(tgt, "rt_fx_ovf") ||
            (
              al_equal(tgt, "rt_err_i64raw_ovf") ||
              (
                al_equal(tgt, "rt_err_type") ||
                (
                  al_equal(tgt, "rt_err_pair") ||
                  (
                    al_equal(tgt, "rt_err_not_num") ||
                    (
                      al_equal(tgt, "rt_err_i64_val") ||
                      (
                        al_equal(tgt, "rt_err_arity") ||
                        (
                          al_equal(tgt, "rt_sb_stack_err") ||
                          (
                            al_equal(tgt, "rt_sb_cap_err") ||
                            (al_equal(tgt, "rt_sandbox_fuel_err") || al_equal(tgt, "rt_gc_oom"))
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
 * Scan call-free function `v[0..n)` for `(add-i/sub-i 16 base disp); (ldr/str-r* ... 16 ...)` on incoming arg `base < 8`.
 * Returns `(list tch-m first-def-m last-use-m cnt-m pos-m cands)` or nil if any non-trap call/indirect-branch exists.
 */
// local
function xaBeA64AbScan(v: unknown, i: bigint, n: bigint, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown, tchM: bigint, fdef: unknown, luse: unknown, cntM: unknown, posM: unknown, cands: unknown): unknown {
  if ((i >= n)) {
    if (pairp(cands)) {
      return [tchM, fdef, luse, cntM, posM, cands];
    } else {
      return null;
    }
  } else {
    const ins = al_vec_ref(v, i);
    const op = head(ins);
    if ((al_eq(op, sym("blr")) ||
      al_eq(op, sym("svc")) ||
      al_eq(op, sym("br")) ||
      (al_eq(op, sym("bl")) && (!al_truthy(xaBeA64AbTrapP(head(tail(ins)))))))) {
      return null;
    } else {
      const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
      const u = (ud & 536870911n);
      const d0 = (ud >> 29n);
      const d = (
        (al_eq(op, sym("movk")) && (nth(1n, ins) < 29n))
          ? (d0 | al_wrap((1n << (nth(1n, ins) & 63n))))
          : d0
      );
      if ((ud === 536870911n)) {
        return null;
      } else {
        const tm1 = (tchM | (u | d));
        const fd1 = xaBeA64AbRecFdef(0n, d, i, fdef);
        const hit = (
          (al_eq(op, sym("add-i")) || al_eq(op, sym("sub-i")))
            ? (
              al_equal(nth(1n, ins), 16n)
                ? (
                  (nth(2n, ins) >= 0n)
                    ? (
                      (nth(2n, ins) < 8n)
                        ? (
                          (al_wrap((i + 1n)) < n)
                            ? (
                              al_truthy((() => {
                                const nx = al_vec_ref(v, al_wrap((i + 1n)));
                                return (
                                  al_truthy(xaBeA64LhRegoffOpP(head(nx)))
                                    ? (
                                      al_equal(nth(2n, nx), 16n) &&
                                      (
                                        al_bool((!(al_equal(nth(3n, nx), 16n)))) &&
                                        (
                                          al_bool((!al_truthy(xaBeA64LhRegoffStP(head(nx))))) ||
                                          al_bool((!(al_equal(nth(1n, nx), 16n))))
                                        )
                                      )
                                    )
                                    : null
                                );
                              })())
                                ? (() => {
                                  const p2 = al_wrap((i + 2n));
                                  const e2 = ((al_wrap((p2 + 130n)) < n) ? al_wrap((p2 + 130n)) : n);
                                  const t16 = xaBeA64LhVecTail(v, p2, e2, null);
                                  return xaBeA64PpDeadAfterP(16n, t16, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 128n);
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
        const k = (
          al_truthy(hit)
            ? ((al_eq(op, sym("add-i")) ? "+" : "-") + (al_str(nth(2n, ins)) + (":" + al_str(nth(3n, ins)))))
            : null
        );
        const lu1 = (al_truthy(hit) ? mapPut(luse, nth(2n, ins), i) : luse);
        const cm1 = (
          al_truthy(hit)
            ? mapPut(cntM, k, al_wrap(((cntM.has(k) ? (cntM.get(k) ?? null) : 0n) + 1n)))
            : cntM
        );
        const pm1 = (al_truthy(hit) ? mapPut(posM, i, k) : posM);
        const c1 = (
          (al_truthy(hit) && ((cm1.get(k) ?? null) === 2n))
            ? cons([k, op, nth(2n, ins), nth(3n, ins)], cands)
            : cands
        );
        return xaBeA64AbScan(v, al_wrap((i + 1n)), n, lblM, linM, callUseM, singleRetP, rawMvP, tm1, fd1, lu1, cm1, pm1, c1);
      }
    }
  }
}

/** Record first write index `i` for every arg register `0..7` present in def-mask `d`. */
// local
function xaBeA64AbRecFdef(r: bigint, d: bigint, i: bigint, fdef: unknown): unknown {
  if ((r >= 8n)) {
    return fdef;
  } else if (((!((d & al_wrap((1n << (r & 63n)))) === 0n)) && (!fdef.has(r)))) {
    return xaBeA64AbRecFdef(al_wrap((r + 1n)), d, i, mapPut(fdef, r, i));
  } else {
    return xaBeA64AbRecFdef(al_wrap((r + 1n)), d, i, fdef);
  }
}

/** True when no branch at index `>= cut` in `v[cut..n)` targets any label at index `< cut`. */
// local
function xaBeA64AbNoBackedgeP(v: unknown, i: bigint, n: bigint, cut: bigint, lpos: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const tgt = xaBeA64LhJmpTgt(al_vec_ref(v, i));
    if (((!(tgt === null)) && lpos.has(tgt) && ((lpos.get(tgt) ?? null) < cut))) {
      return null;
    } else {
      return xaBeA64AbNoBackedgeP(v, al_wrap((i + 1n)), n, cut, lpos);
    }
  }
}

/** Insertion index right after entry label (and optional 3-insn stack-check prologue), only for frameless entries. */
// local
function xaBeA64AbInsPos(v: unknown, n: bigint): unknown {
  const p = (((n >= 5n) &&
    al_eq(head(al_vec_ref(v, 0n)), sym("lbl")) &&
    al_eq(head(al_vec_ref(v, 1n)), sym("ldr-x")) &&
    al_equal(nth(1n, al_vec_ref(v, 1n)), 16n) &&
    al_equal(nth(2n, al_vec_ref(v, 1n)), 28n) &&
    al_eq(head(al_vec_ref(v, 2n)), sym("cmp-sp")) &&
    al_eq(head(al_vec_ref(v, 3n)), sym("bcond"))) ? 4n : (((n >= 2n) && al_eq(head(al_vec_ref(v, 0n)), sym("lbl"))) ? 1n : -1n));
  if (((p >= 0n) &&
    (!(al_eq(head(al_vec_ref(v, p)), sym("stp-pre")))) &&
    (!(al_eq(head(al_vec_ref(v, p)), sym("sub-i")))))) {
    return p;
  } else {
    return -1n;
  }
}

/** Assign free AAPCS64 temporary GPRs `x9..x15` to repeated unmodified arg-base pairs `(op base disp)`. */
// local
function xaBeA64AbAssign(cands: unknown, tchM: bigint, fdef: unknown, luse: unknown, v: unknown, n: bigint, lpos: unknown, r: bigint, km: unknown, pins: unknown): unknown {
  if (((cands === null) || (r >= 16n))) {
    return cons(km, reverse(pins));
  } else if ((!((tchM & al_wrap((1n << (r & 63n)))) === 0n))) {
    return xaBeA64AbAssign(cands, tchM, fdef, luse, v, n, lpos, al_wrap((r + 1n)), km, pins);
  } else {
    const c = head(cands);
    const k = nth(0n, c);
    const op = nth(1n, c);
    const base = nth(2n, c);
    const disp = nth(3n, c);
    const fd = (fdef.has(base) ? (fdef.get(base) ?? null) : n);
    const lu = (luse.has(base) ? (luse.get(base) ?? null) : -1n);
    const ok = ((fd > lu) ? ((fd >= n) ? true : xaBeA64AbNoBackedgeP(v, fd, n, fd, lpos)) : null);
    if ((!al_truthy(ok))) {
      return xaBeA64AbAssign(tail(cands), tchM, fdef, luse, v, n, lpos, r, km, pins);
    } else {
      return xaBeA64AbAssign(tail(cands), (tchM | al_wrap((1n << (r & 63n)))), fdef, luse, v, n, lpos, al_wrap((r + 1n)), mapPut(km, k, r), cons([op, r, base, disp], pins));
    }
  }
}

/** Emit rewritten call-free function `v[0..n)` inserting hoisted `pins` at `ins-pos` and replacing `pos-m` uses. */
// local
function xaBeA64AbEmit(v: unknown, i: bigint, n: bigint, insPos: bigint, pins: unknown, km: unknown, posM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const a0 = ((i === insPos) ? xaRevPrepend(pins, acc) : acc);
    if ((posM.has(i) && km.has((posM.get(i) ?? null)) && (al_wrap((i + 1n)) < n))) {
      const nx = al_vec_ref(v, al_wrap((i + 1n)));
      const rt = (km.get((posM.get(i) ?? null)) ?? null);
      return xaBeA64AbEmit(v, al_wrap((i + 2n)), n, insPos, pins, km, posM, cons([head(nx), nth(1n, nx), rt, nth(3n, nx), nth(4n, nx)], a0));
    } else {
      return xaBeA64AbEmit(v, al_wrap((i + 1n)), n, insPos, pins, km, posM, cons(al_vec_ref(v, i), a0));
    }
  }
}

/** Hoist repeated `add/sub x16, arg, #disp` in frameless call-free functions into unused caller-saved `x9..x15` (100% veneer-safe). */
export function xaBeA64PpHoistArgBase(ir: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  const v = xaAirListToVec(ir);
  const n = al_len(v);
  const ipos = xaBeA64AbInsPos(v, n);
  if (((n < 8n) || (ipos < 0n))) {
    return ir;
  } else {
    const sc = xaBeA64AbScan(v, 0n, n, lblM, linM, callUseM, singleRetP, rawMvP, 0n, new Map(), new Map(), new Map(), new Map(), null);
    if ((sc === null)) {
      return ir;
    } else {
      const ix = xaBeA64LhIndex(v, 0n, n, new Map(), new Map());
      const as = xaBeA64AbAssign(reverse(nth(5n, sc)), nth(0n, sc), nth(1n, sc), nth(2n, sc), v, n, head(ix), 9n, new Map(), null);
      const km = head(as);
      const pins = tail(as);
      if ((pins === null)) {
        return ir;
      } else {
        return xaBeA64AbEmit(v, 0n, n, ipos, pins, km, nth(4n, sc), null);
      }
    }
  }
}

/**
 * Unit selftest covering positive and hostile-negative IR cases for gap-1 pairing, CFG avail-CSE, FP reload forwarding,
 * the cset-gap fold (never drops a `cset` a `csel` still reads), `br` liveness (unknown jump-table successors), and
 * loop base hoisting (never across a cold call path that re-enters the loop through an unconditional `b`).
 */
export function xaBeA64OptTrackbSelftest(): unknown {
  const g1Ok = xaBeA64PairGap1Store([
    [sym("stur-x"), 16n, 0n, 8n],
    [sym("movz"), 16n, 9n, 0n],
    [sym("stur-x"), 16n, 0n, 16n],
    [sym("ret")]
  ], true);
  const g1Live16 = xaBeA64PairGap1Store([
    [sym("stur-x"), 16n, 0n, 8n],
    [sym("movz"), 16n, 9n, 0n],
    [sym("stur-x"), 16n, 0n, 16n],
    [sym("add-r"), 0n, 0n, 16n],
    [sym("ret")]
  ], true);
  const g1Live17 = xaBeA64PairGap1Store([
    [sym("stur-x"), 16n, 0n, 8n],
    [sym("movz"), 16n, 9n, 0n],
    [sym("stur-x"), 16n, 0n, 16n],
    [sym("add-r"), 0n, 0n, 17n],
    [sym("ret")]
  ], null);
  const g1Tls = xaBeA64PairGap1Store([
    [sym("str-x"), 16n, 28n, 216n],
    [sym("ldr-x"), 16n, 29n, 0n],
    [sym("str-x"), 16n, 28n, 224n],
    [sym("ret")]
  ], true);
  const g1Ldp = xaBeA64PairGap1Store([
    [sym("stur-x"), 24n, 29n, -72n],
    [sym("ldp-off"), 24n, 25n, 29n, -14n],
    [sym("stur-x"), 23n, 29n, -80n],
    [sym("ret")]
  ], true);
  const g1LdpHaz = xaBeA64PairGap1Store([
    [sym("stur-x"), 24n, 29n, -72n],
    [sym("ldp-off"), 23n, 25n, 29n, -14n],
    [sym("stur-x"), 23n, 29n, -80n],
    [sym("ret")]
  ], true);
  const cseDiam = xaBeA64PpValCse([
    [sym("lbl"), "f"],
    [sym("add-i"), 8n, 0n, 11n],
    [sym("ldrsw-rx"), 3n, 8n, 1n, 1n],
    [sym("cmp-r"), 2n, 4n],
    [sym("bcond"), "hs", ".Lc"],
    [sym("lbl"), ".Lj"],
    [sym("add-i"), 8n, 0n, 11n],
    [sym("ldrsw-rx"), 5n, 8n, 2n, 1n],
    [sym("mov-rr"), 0n, 5n],
    [sym("ret")],
    [sym("lbl"), ".Lc"],
    [sym("add-r"), 2n, 2n, 4n],
    [sym("cmp-r"), 2n, 4n],
    [sym("bcond"), "lo", ".Lj"],
    [sym("brk"), 0n]
  ]);
  const cseX16Lbl = xaBeA64PpValCse([
    [sym("lbl"), "f"],
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldrsw-rx"), 3n, 16n, 1n, 1n],
    [sym("cmp-r"), 2n, 4n],
    [sym("bcond"), "hs", ".Lc"],
    [sym("lbl"), ".Lj"],
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldrsw-rx"), 5n, 16n, 2n, 1n],
    [sym("mov-rr"), 0n, 5n],
    [sym("ret")],
    [sym("lbl"), ".Lc"],
    [sym("add-r"), 2n, 2n, 4n],
    [sym("cmp-r"), 2n, 4n],
    [sym("bcond"), "lo", ".Lj"],
    [sym("brk"), 0n]
  ]);
  const cseLoop = xaBeA64PpValCse([
    [sym("lbl"), "f"],
    [sym("sbfm"), 4n, 3n, 0n, 31n],
    [sym("cmn-i"), 4n, 1n],
    [sym("bcond"), "ne", ".Le"],
    [sym("lbl"), ".Lh"],
    [sym("sbfm"), 4n, 3n, 0n, 31n],
    [sym("cmn-i"), 4n, 1n],
    [sym("bcond"), "ne", ".Le"],
    [sym("ldur-x"), 3n, 0n, 3n],
    [sym("b"), ".Lh"],
    [sym("lbl"), ".Le"],
    [sym("mov-rr"), 0n, 4n],
    [sym("ret")]
  ]);
  const cseBm = xaBeA64PpValCse([
    [sym("lbl"), "f"],
    [sym("orr-bm"), 4n, 31n, 61n, 31n],
    [sym("and-r"), 5n, 2n, 4n],
    [sym("and-r"), 6n, 3n, 4n],
    [sym("add-r"), 0n, 5n, 6n],
    [sym("ret")]
  ]);
  const cseBr = xaBeA64PpValCse([
    [sym("lbl"), "f"],
    [sym("add-i"), 16n, 0n, 11n],
    [sym("br"), 1n],
    [sym("lbl"), ".Lj"],
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ret")]
  ]);
  const cseAdr = xaBeA64PpValCse([
    [sym("lbl"), "f"],
    [sym("adr-lbl"), 16n, 10n],
    [sym("movz"), 19n, 42n, 0n],
    [sym("bl"), "rt_b_error"],
    [sym("movz"), 19n, 7n, 0n],
    [sym("b"), 10n],
    [sym("lbl"), 10n],
    [sym("movz"), 19n, 7n, 0n],
    [sym("mov-rr"), 0n, 19n],
    [sym("ret")]
  ]);
  const fpOk = xaBeA64PpFwdFpReloads([
    [sym("lbl"), "f"],
    [sym("stur-x"), 1n, 29n, -24n],
    [sym("cmp-i"), 2n, 0n],
    [sym("bcond"), "eq", ".Le"],
    [sym("ldur-x"), 1n, 29n, -24n],
    [sym("lbl"), ".Le"],
    [sym("ret")]
  ], -64n);
  const fpAlloca = xaBeA64PpFwdFpReloads([
    [sym("lbl"), "f"],
    [sym("stur-x"), 1n, 29n, -80n],
    [sym("str-x"), 2n, 0n, 0n],
    [sym("ldur-x"), 1n, 29n, -80n],
    [sym("ret")]
  ], -64n);
  const fpCall = xaBeA64PpFwdFpReloads([
    [sym("lbl"), "f"],
    [sym("stur-x"), 1n, 29n, -24n],
    [sym("bl"), "rt_gc_run"],
    [sym("ldur-x"), 1n, 29n, -24n],
    [sym("ret")]
  ], -64n);
  const fpMovk = xaBeA64PpFwdFpReloads([
    [sym("lbl"), "f"],
    [sym("stur-x"), 1n, 29n, -24n],
    [sym("movk"), 1n, 4660n, 16n],
    [sym("ldur-x"), 1n, 29n, -24n],
    [sym("ret")]
  ], -64n);
  const fpStrrx = xaBeA64PpFwdFpReloads([
    [sym("lbl"), "f"],
    [sym("stur-x"), 1n, 29n, -24n],
    [sym("str-rx"), 2n, 29n, 3n, 0n],
    [sym("ldur-x"), 1n, 29n, -24n],
    [sym("ret")]
  ], -64n);
  const cseUnk = xaBeA64PpValCse([
    [sym("lbl"), "f"],
    [sym("movz"), 4n, 7n, 0n],
    [sym("unknown-a64-op"), 4n, 5n],
    [sym("movz"), 4n, 7n, 0n],
    [sym("ret")]
  ]);
  const cgOk = xaBeA64PpTryCsetGap([sym("cset"), 2n, "lt"], [[sym("movz"), 3n, 5n, 0n], [sym("cmp-i"), 2n, 0n], [sym("csel"), 0n, 4n, 3n, "ne"], [sym("ret")]], new Map(), new Map(), new Map(), null, true, null);
  const cgReadsR = xaBeA64PpTryCsetGap([sym("cset"), 2n, "lt"], [[sym("movz"), 3n, 5n, 0n], [sym("cmp-i"), 2n, 0n], [sym("csel"), 0n, 2n, 3n, "ne"], [sym("ret")]], new Map(), new Map(), new Map(), null, true, null);
  const deadBr = xaBeA64PpDeadAfterP(
    3n,
    [[sym("br"), 16n], [sym("lbl"), 1n], [sym("movz"), 3n, 0n, 0n], [sym("ret")]],
    new Map(),
    new Map(),
    null,
    true,
    true,
    null,
    16n
  );
  const hbReent = xaBeA64LhSelftestRun([
    [sym("lbl"), "f"],
    [sym("ldur-x"), 5n, 0n, 3n],
    [sym("cmp-r"), 1n, 2n],
    [sym("bcond"), "ge", 92n],
    [sym("lbl"), 91n],
    [sym("cmp-r"), 1n, 5n],
    [sym("bcond"), "cs", 96n],
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldr-rx"), 6n, 16n, 1n, 0n],
    [sym("tst-bm"), 6n, 0n, 2n],
    [sym("bcond"), "ne", 96n],
    [sym("lbl"), 97n],
    [sym("add-r"), 3n, 3n, 6n],
    [sym("add-i"), 1n, 1n, 8n],
    [sym("cmp-r"), 1n, 2n],
    [sym("bcond"), "lt", 91n],
    [sym("b"), 92n],
    [sym("lbl"), 92n],
    [sym("mov-rr"), 0n, 3n],
    [sym("ret")],
    [sym("lbl"), 96n],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("bl"), "rt_b_at"],
    [sym("mov-rr"), 6n, 0n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("b"), 97n]
  ]);
  const hbMovk = xaBeA64LhSelftestRun([
    [sym("lbl"), "f"],
    [sym("cmp-r"), 2n, 3n],
    [sym("bcond"), "ge", 92n],
    [sym("lbl"), 91n],
    [sym("add-i"), 16n, 1n, 11n],
    [sym("ldr-rx"), 6n, 16n, 2n, 0n],
    [sym("add-r"), 4n, 4n, 6n],
    [sym("movk"), 1n, 4660n, 16n],
    [sym("add-i"), 2n, 2n, 8n],
    [sym("cmp-r"), 2n, 3n],
    [sym("bcond"), "lt", 91n],
    [sym("b"), 92n],
    [sym("lbl"), 92n],
    [sym("mov-rr"), 0n, 4n],
    [sym("ret")]
  ]);
  const hbTrap = xaBeA64LhSelftestRun([
    [sym("lbl"), "f"],
    [sym("ldur-x"), 5n, 0n, 3n],
    [sym("cmp-r"), 1n, 2n],
    [sym("bcond"), "ge", 92n],
    [sym("lbl"), 91n],
    [sym("cmp-r"), 1n, 5n],
    [sym("bcond"), "cs", 96n],
    [sym("add-i"), 16n, 0n, 11n],
    [sym("ldr-rx"), 6n, 16n, 1n, 0n],
    [sym("add-r"), 3n, 3n, 6n],
    [sym("add-i"), 1n, 1n, 8n],
    [sym("cmp-r"), 1n, 2n],
    [sym("bcond"), "lt", 91n],
    [sym("b"), 92n],
    [sym("lbl"), 92n],
    [sym("mov-rr"), 0n, 3n],
    [sym("ret")],
    [sym("lbl"), 96n],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("bl"), "rt_prim_oob"],
    [sym("brk"), 0n]
  ]);
  return (
    al_equal(tail(g1Ok), [[sym("movz"), 17n, 9n, 0n], [sym("stp-off"), 16n, 17n, 0n, 1n]])
      ? (
        (g1Live16 === null)
          ? (
            (g1Live17 === null)
              ? (
                (g1Tls === null)
                  ? (
                    al_equal(tail(g1Ldp), [[sym("stp-off"), 23n, 24n, 29n, -10n], [sym("ldp-off"), 24n, 25n, 29n, -14n]])
                      ? (
                        (g1LdpHaz === null)
                          ? (
                            (xaListLen(cseDiam) === 14n)
                              ? (
                                (xaListLen(cseX16Lbl) === 15n)
                                  ? (
                                    (xaListLen(cseLoop) === 13n)
                                      ? (
                                        al_equal(cseBm, [
                                          [sym("lbl"), "f"],
                                          [sym("orr-bm"), 4n, 31n, 61n, 31n],
                                          [sym("and-bm"), 5n, 2n, 61n, 31n],
                                          [sym("and-bm"), 6n, 3n, 61n, 31n],
                                          [sym("add-r"), 0n, 5n, 6n],
                                          [sym("ret")]
                                        ])
                                          ? (
                                            (xaListLen(cseBr) === 6n)
                                              ? (
                                                (xaListLen(cseAdr) === 10n)
                                                  ? (
                                                    al_equal(fpOk, [
                                                      [sym("lbl"), "f"],
                                                      [sym("stur-x"), 1n, 29n, -24n],
                                                      [sym("cmp-i"), 2n, 0n],
                                                      [sym("bcond"), "eq", ".Le"],
                                                      [sym("lbl"), ".Le"],
                                                      [sym("ret")]
                                                    ])
                                                      ? (
                                                        (xaListLen(fpAlloca) === 5n)
                                                          ? (
                                                            (xaListLen(fpCall) === 5n)
                                                              ? (
                                                                (xaListLen(fpMovk) === 5n)
                                                                  ? (
                                                                    (xaListLen(fpStrrx) === 5n)
                                                                      ? (
                                                                        (xaListLen(cseUnk) === 5n)
                                                                          ? (
                                                                            (!(cgOk === null))
                                                                              ? (
                                                                                (cgReadsR === null)
                                                                                  ? (
                                                                                    (deadBr === null)
                                                                                      ? (
                                                                                        (hbReent === null)
                                                                                          ? ((hbMovk === null) ? ((!(hbTrap === null)) ? xaBeA64Wave2Selftest() : null) : null)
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

/** Selftest helper: run `xa-be-a64-pp-hoist-base-off` on `ir` with fresh liveness, returning the rewrite or nil if unchanged. */
// local
function xaBeA64LhSelftestRun(ir: unknown): unknown {
  const sp = xaBeA64PeepSplitBlksEx(
    ir,
    0n,
    null,
    null,
    null,
    0n,
    0n,
    477630463n,
    477626369n,
    null,
    null,
    null,
    new Map(),
    null
  );
  const lin = xaBeA64PeepLiveSolve(nth(0n, sp), nth(1n, sp), new Map(), 477626369n, null, 8n);
  const rw = xaBeA64PpHoistBaseOff(ir, nth(1n, sp), lin, null, null, null);
  if (al_eq(rw, ir)) {
    return null;
  } else {
    return rw;
  }
}

/** Fold paired `movz`/`movn` constants (`a`, `b` differing by `-a`, `~a`, or `a+1`) + `csel` into `csneg`/`csinv`/`csinc`, or nil. */
// local
function xaBeA64PeepFoldCselImmOp(ins: unknown, o0: unknown, csel: unknown): unknown {
  const op0 = head(ins);
  const op1 = head(o0);
  const a = nth(1n, ins);
  const v = nth(2n, ins);
  const sh0 = nth(3n, ins);
  const b = nth(1n, o0);
  const v2 = nth(2n, o0);
  const sh1 = nth(3n, o0);
  const dst = nth(1n, csel);
  const r1 = nth(2n, csel);
  const r2 = nth(3n, csel);
  const cc = nth(4n, csel);
  if ((!((a >= 0n) &&
    (a <= 25n) &&
    (b >= 0n) &&
    (b <= 25n) &&
    (!(a === b)) &&
    al_equal(sh0, 0n) &&
    al_equal(sh1, 0n) &&
    (xaBeA64CcCode(cc) < 14n)))) {
    return null;
  } else {
    const cop = ((al_eq(op0, sym("movz")) && al_eq(op1, sym("movn")) && (v > 0n) && (v2 === al_wrap((v - 1n)))) ? sym("csneg") : ((al_eq(op0, sym("movz")) && al_eq(op1, sym("movn")) && (v2 === v)) ? sym("csinv") : ((al_eq(op0, sym("movz")) && al_eq(op1, sym("movz")) && (v2 === al_wrap((v + 1n)))) ? sym("csinc") : ((al_eq(op0, sym("movn")) && al_eq(op1, sym("movz")) && (v2 === al_wrap((v + 1n)))) ? sym("csneg") : ((al_eq(op0, sym("movn")) && al_eq(op1, sym("movz")) && (v2 === v)) ? sym("csinv") : ((al_eq(op0, sym("movn")) && al_eq(op1, sym("movn")) && (v > 0n) && (v2 === al_wrap((v - 1n)))) ? sym("csinc") : null))))));
    if ((cop === null)) {
      return null;
    } else if ((al_equal(r1, a) && al_equal(r2, b))) {
      return [cop, dst, a, a, cc];
    } else if ((al_equal(r1, b) && al_equal(r2, a))) {
      return [cop, dst, a, a, xaBeA64InvertCc(cc)];
    } else {
      return null;
    }
  }
}

/** Fold 3/4-insn `neg-r`/`mvn-r`/`add-i 1` + pure `cmp` + `csel` and paired `movz`/`movn` + `[pure cmp]` + `csel` into `csneg`/`csinv`/`csinc`. */
export function xaBeA64PeepFoldCselFuse3(ins: unknown, out: unknown, lout: unknown): unknown {
  const op = head(ins);
  const o0 = head(out);
  const o1 = head(tail(out));
  const tailOut = tail(tail(out));
  const tailLout = tail(tail(lout));
  const laft = head(tail(lout));
  if ((al_eq(op, sym("neg-r")) || al_eq(op, sym("mvn-r")) || al_eq(op, sym("add-i")))) {
    const d = nth(1n, ins);
    if (((d >= 0n) &&
      (d <= 25n) &&
      al_truthy(xaBeA64PeepPureCmpP(head(o0))) &&
      al_eq(head(o1), sym("csel")) &&
      ((xaBeA64PeepLiveUd(o0, 0n, 0n, null) & xaBeA64PeepGbit(d)) === 0n) &&
      (al_equal(nth(1n, o1), d) || ((laft & xaBeA64PeepGbit(d)) === 0n)))) {
      const fused = xaBeA64PeepFoldCselOp(ins, o1);
      if ((fused === null)) {
        return null;
      } else {
        return [sym("cselcmp"), o0, fused, tailOut, tailLout, laft];
      }
    } else {
      return null;
    }
  } else if (((al_eq(op, sym("movz")) || al_eq(op, sym("movn"))) &&
    (al_eq(head(o0), sym("movz")) || al_eq(head(o0), sym("movn"))))) {
    const b = nth(1n, o0);
    if (((b >= 0n) &&
      (b <= 25n) &&
      al_eq(head(o1), sym("csel")) &&
      (al_equal(nth(1n, o1), b) || ((laft & xaBeA64PeepGbit(b)) === 0n)))) {
      const fused = xaBeA64PeepFoldCselImmOp(ins, o0, o1);
      if ((fused === null)) {
        return null;
      } else {
        return [sym("cselimm"), ins, fused, tailOut, tailLout, laft];
      }
    } else if (((b >= 0n) &&
      (b <= 25n) &&
      al_truthy(xaBeA64PeepPureCmpP(head(o1))) &&
      pairp(tailOut) &&
      al_eq(head(head(tailOut)), sym("csel")) &&
      ((xaBeA64PeepLiveUd(o1, 0n, 0n, null) & xaBeA64PeepGbit(b)) === 0n) &&
      al_truthy((() => {
        const o2 = head(tailOut);
        const lAft2 = head(tailLout);
        return (al_equal(nth(1n, o2), b) || al_bool(((lAft2 & xaBeA64PeepGbit(b)) === 0n)));
      })()))) {
      const o2 = head(tailOut);
      const fused = xaBeA64PeepFoldCselImmOp(ins, o0, o2);
      if ((fused === null)) {
        return null;
      } else {
        const lAft2 = head(tailLout);
        const ud2 = xaBeA64PeepLiveUd(fused, 0n, 0n, null);
        const lBef2 = ((lAft2 & (536870911n ^ (ud2 >> 29n))) | (ud2 & 536870911n));
        return [sym("cselimm4"), ins, o1, cons(fused, tail(tailOut)), tailLout, lBef2];
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

