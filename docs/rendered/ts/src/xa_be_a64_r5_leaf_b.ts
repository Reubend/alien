// [Alien pure view (ts) | 19 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}

/**
 * Shared NEON BT.601 RGB->YCbCr 4-pixel helper (R=v3, G=v4, B=v5 8h -> Y=v28, Cb=v29, Cr=v30 8h).
 * Hoisted constants: v20=19595, v21=38470, v22=7471, v23=-27439, v24=32768, v25=8421375, v26=-11059, v27=-21709, v31=-5329.
 */
// local
function xaR5aYcc4Half(isHi: unknown, a: unknown): unknown {
  const uop = (al_truthy(isHi) ? 1863361536n : 789619712n);
  const nop = (al_truthy(isHi) ? 1314998272n : 241256448n);
  const __th_1 = a;
  const __th_2 = cons(xaR4aR2(uop, 16n, 3n), __th_1);
  const __th_3 = cons(xaR4aR2(uop, 17n, 4n), __th_2);
  const __th_4 = cons(xaR4aR2(uop, 18n, 5n), __th_3);
  const __th_5 = cons([sym("v-mov"), 19n, 24n], __th_4);
  const __th_6 = cons(xaR4aR3(1319146496n, 19n, 16n, 20n), __th_5);
  const __th_7 = cons(xaR4aR3(1319146496n, 19n, 17n, 21n), __th_6);
  const __th_8 = cons(xaR4aR3(1319146496n, 19n, 18n, 22n), __th_7);
  const __th_9 = cons(xaR4aR2(1328546816n, 19n, 19n), __th_8);
  const __th_10 = cons(xaR4aR2(nop, 28n, 19n), __th_9);
  const __th_11 = cons([sym("v-mov"), 19n, 25n], __th_10);
  const __th_12 = cons(xaR4aR3(1319146496n, 19n, 16n, 26n), __th_11);
  const __th_13 = cons(xaR4aR3(1319146496n, 19n, 17n, 27n), __th_12);
  const __th_14 = cons(xaR4aR3(1319146496n, 19n, 18n, 24n), __th_13);
  const __th_15 = cons(xaR4aR2(1328546816n, 19n, 19n), __th_14);
  const __th_16 = cons(xaR4aR2(nop, 29n, 19n), __th_15);
  const __th_17 = cons([sym("v-mov"), 19n, 25n], __th_16);
  const __th_18 = cons(xaR4aR3(1319146496n, 19n, 16n, 24n), __th_17);
  const __th_19 = cons(xaR4aR3(1319146496n, 19n, 17n, 23n), __th_18);
  const __th_20 = cons(xaR4aR3(1319146496n, 19n, 18n, 31n), __th_19);
  const __th_21 = cons(xaR4aR2(1328546816n, 19n, 19n), __th_20);
  return cons(xaR4aR2(nop, 30n, 19n), __th_21);
}

/** Shared NEON RGB->YCbCr 8-pixel half-step from (v0=R, v1=G, v2=B 16b) -> v6=Y(16b), v7=Cb(16b), [sp+cr-off]=Cr(8b). */
// local
function xaR5aYccRow8(isHi: unknown, crOff: unknown, a: unknown): unknown {
  const uop = (al_truthy(isHi) ? 1862837248n : 789095424n);
  const qop = (al_truthy(isHi) ? 1847666688n : 773924864n);
  const __th_1 = xaR5aYcc4Half(true, xaR5aYcc4Half(null, (() => {
    const __th_1 = a;
    const __th_2 = cons(xaR4aR2(uop, 3n, 0n), __th_1);
    const __th_3 = cons(xaR4aR2(uop, 4n, 1n), __th_2);
    return cons(xaR4aR2(uop, 5n, 2n), __th_3);
  })()));
  const __th_2 = cons(xaR4aR2(qop, 6n, 28n), __th_1);
  const __th_3 = cons(xaR4aR2(qop, 7n, 29n), __th_2);
  const __th_4 = cons(xaR4aR2(773924864n, 3n, 30n), __th_3);
  return cons([sym("str-d"), 3n, 31n, (al_truthy(isHi) ? (crOff + 8n) : crOff)], __th_4);
}

/** Hoist BT.601 RGB->YCbCr constants into v20..v27, v31. */
// local
function xaR5aHoistRgbYcc(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaR5aDupS4Full(20n, 19595n, __th_1);
  const __th_3 = xaR5aDupS4Full(21n, 38470n, __th_2);
  const __th_4 = xaR5aDupS4Full(22n, 7471n, __th_3);
  const __th_5 = xaR5aDupS4Full(23n, -27439n, __th_4);
  const __th_6 = xaR5aDupS4Full(24n, 32768n, __th_5);
  const __th_7 = xaR5aDupS4Full(25n, 8421375n, __th_6);
  const __th_8 = xaR5aDupS4Full(26n, -11059n, __th_7);
  const __th_9 = xaR5aDupS4Full(27n, -21709n, __th_8);
  return xaR5aDupS4Full(31n, -5329n, __th_9);
}

/**
 * Emit AArch64 NEON single-row color kernels: flt 9 bpp=3/4 (1:1 YCbCr->RGB24/RGBA32),
 * flt 10 bpp=3/4 (4:2:0 fancy row YCbCr->RGB24/RGBA32), and flt 11 bpp=11 (RGB24->4:2:0 strip pair).
 * Entry: x0=flt, x1=dp, x2=rp, x3=pp, x4=rb, x5=bpp, x15=fbm>>12. Uses only x0..x17, v0..v7, v16..v31!
 */
// local
function xaR5aColorRowOnto(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("cmp-i"), 0n, 9n], __th_1);
  const __th_3 = cons([sym("bcond"), "eq", ".Lr5a_c9"], __th_2);
  const __th_4 = cons([sym("cmp-i"), 0n, 11n], __th_3);
  const __th_5 = cons([sym("bcond"), "eq", ".Lr5a_c11"], __th_4);
  const __th_6 = cons([sym("cmp-i"), 5n, 3n], __th_5);
  const __th_7 = cons([sym("bcond"), "eq", ".Lr5a_c10r"], __th_6);
  const __th_8 = cons([sym("cmp-i"), 5n, 4n], __th_7);
  const __th_9 = cons([sym("bcond"), "ne", ".Lr5a_color"], __th_8);
  const __th_10 = cons([sym("lbl"), ".Lr5a_c10r"], __th_9);
  const __th_11 = cons([sym("add-i"), 8n, 4n, 1n], __th_10);
  const __th_12 = cons([sym("ubfm"), 8n, 8n, 1n, 63n], __th_11);
  const __th_13 = cons([sym("cmp-i"), 8n, 10n], __th_12);
  const __th_14 = cons([sym("bcond"), "lo", ".Lr5a_col_z"], __th_13);
  const __th_15 = cons([sym("cmp-i"), 4n, 20n], __th_14);
  const __th_16 = cons([sym("bcond"), "lo", ".Lr5a_col_z"], __th_15);
  const __th_17 = cons([sym("sub-i"), 6n, 8n, 2n], __th_16);
  const __th_18 = cons([sym("ubfm"), 6n, 6n, 3n, 63n], __th_17);
  const __th_19 = cons([sym("ubfm"), 6n, 6n, 60n, 59n], __th_18);
  const __th_20 = cons([sym("sub-i"), 7n, 4n, 4n], __th_19);
  const __th_21 = cons([sym("ubfm"), 7n, 7n, 4n, 63n], __th_20);
  const __th_22 = cons([sym("ubfm"), 7n, 7n, 60n, 59n], __th_21);
  const __th_23 = cons([sym("cmp-r"), 7n, 6n], __th_22);
  const __th_24 = cons([sym("bcond"), "hs", ".Lr5a_c10m"], __th_23);
  const __th_25 = cons([sym("mov-rr"), 6n, 7n], __th_24);
  const __th_26 = cons([sym("lbl"), ".Lr5a_c10m"], __th_25);
  const __th_27 = cons([sym("cbz"), 6n, ".Lr5a_col_z"], __th_26);
  const __th_28 = cons([sym("add-r"), 9n, 3n, 8n], __th_27);
  const __th_29 = cons([sym("add-r"), 10n, 9n, 8n], __th_28);
  const __th_30 = cons([sym("add-r"), 11n, 10n, 8n], __th_29);
  const __th_31 = cons([sym("add-i"), 2n, 2n, 2n], __th_30);
  const __th_32 = cons([sym("mov-rr"), 12n, 6n], __th_31);
  const __th_33 = cons([sym("cmp-i"), 5n, 3n], __th_32);
  const __th_34 = cons([sym("bcond"), "eq", ".Lr5a_c10a3"], __th_33);
  const __th_35 = cons([sym("add-i"), 1n, 1n, 8n], __th_34);
  const __th_36 = cons([sym("b"), ".Lr5a_c10h"], __th_35);
  const __th_37 = cons([sym("lbl"), ".Lr5a_c10a3"], __th_36);
  const __th_38 = cons([sym("add-i"), 1n, 1n, 6n], __th_37);
  const __th_39 = cons([sym("lbl"), ".Lr5a_c10h"], __th_38);
  const __th_40 = xaR5aDupS4Full(20n, 91881n, __th_39);
  const __th_41 = xaR5aDupS4Full(21n, -22554n, __th_40);
  const __th_42 = xaR5aDupS4Full(22n, -46802n, __th_41);
  const __th_43 = xaR5aDupS4Full(23n, 116130n, __th_42);
  const __th_44 = xaR5aDupS4Full(24n, 32768n, __th_43);
  const __th_45 = cons([sym("movz"), 14n, 128n, 0n], __th_44);
  const __th_46 = cons(xaR4aR2(1308756992n, 26n, 14n), __th_45);
  const __th_47 = cons([sym("movz"), 14n, 8n, 0n], __th_46);
  const __th_48 = cons(xaR4aR2(1308756992n, 27n, 14n), __th_47);
  const __th_49 = cons([sym("movn"), 13n, 0n, 0n], __th_48);
  const __th_50 = cons([sym("movz"), 14n, 255n, 0n], __th_49);
  const __th_51 = cons(xaR4aR2(1308691456n, 19n, 14n), __th_50);
  const __th_52 = cons([sym("lbl"), ".Lr5a_c10lp"], __th_51);
  const __th_53 = xaR5aFancyCh(3n, 9n, 4n, 5n, true, __th_52);
  const __th_54 = xaR5aFancyCh(10n, 11n, 6n, 7n, true, __th_53);
  const __th_55 = cons(xaR4aR2(1019282432n, 0n, 2n), __th_54);
  const __th_56 = cons(xaR4aR2(1862837248n, 1n, 0n), __th_55);
  const __th_57 = cons(xaR4aR2(789095424n, 0n, 0n), __th_56);
  const __th_58 = xaR5aJpegYcc8(0n, 4n, 6n, __th_57);
  const __th_59 = cons(xaR4aR2(773924864n, 16n, 28n), __th_58);
  const __th_60 = cons(xaR4aR2(773924864n, 17n, 29n), __th_59);
  const __th_61 = cons(xaR4aR2(773924864n, 18n, 30n), __th_60);
  const __th_62 = xaR5aJpegYcc8(1n, 5n, 7n, __th_61);
  const __th_63 = cons(xaR4aR2(1847666688n, 16n, 28n), __th_62);
  const __th_64 = cons(xaR4aR2(1847666688n, 17n, 29n), __th_63);
  const __th_65 = cons(xaR4aR2(1847666688n, 18n, 30n), __th_64);
  const __th_66 = cons([sym("cmp-i"), 5n, 4n], __th_65);
  const __th_67 = cons([sym("bcond"), "eq", ".Lr5a_c10s4"], __th_66);
  const __th_68 = cons([sym("raw-u32"), 1285505072n], __th_67);
  const __th_69 = cons([sym("b"), ".Lr5a_c10nx"], __th_68);
  const __th_70 = cons([sym("lbl"), ".Lr5a_c10s4"], __th_69);
  const __th_71 = cons([sym("raw-u32"), 1285488688n], __th_70);
  const __th_72 = cons([sym("lbl"), ".Lr5a_c10nx"], __th_71);
  const __th_73 = cons([sym("add-i"), 3n, 3n, 8n], __th_72);
  const __th_74 = cons([sym("add-i"), 9n, 9n, 8n], __th_73);
  const __th_75 = cons([sym("add-i"), 10n, 10n, 8n], __th_74);
  const __th_76 = cons([sym("add-i"), 11n, 11n, 8n], __th_75);
  const __th_77 = cons([sym("sub-i"), 12n, 12n, 16n], __th_76);
  const __th_78 = cons([sym("cbnz"), 12n, ".Lr5a_c10lp"], __th_77);
  const __th_79 = cons([sym("mov-rr"), 0n, 6n], __th_78);
  const __th_80 = cons([sym("b"), ".Lr5a_col_r"], __th_79);
  const __th_81 = cons([sym("lbl"), ".Lr5a_c9"], __th_80);
  const __th_82 = cons([sym("cmp-i"), 5n, 3n], __th_81);
  const __th_83 = cons([sym("bcond"), "eq", ".Lr5a_c9ok"], __th_82);
  const __th_84 = cons([sym("cmp-i"), 5n, 4n], __th_83);
  const __th_85 = cons([sym("bcond"), "ne", ".Lr5a_col_z"], __th_84);
  const __th_86 = cons([sym("lbl"), ".Lr5a_c9ok"], __th_85);
  const __th_87 = cons([sym("ubfm"), 6n, 4n, 4n, 63n], __th_86);
  const __th_88 = cons([sym("ubfm"), 6n, 6n, 60n, 59n], __th_87);
  const __th_89 = cons([sym("cbz"), 6n, ".Lr5a_col_z"], __th_88);
  const __th_90 = cons([sym("add-r"), 9n, 3n, 4n], __th_89);
  const __th_91 = cons([sym("mov-rr"), 12n, 6n], __th_90);
  const __th_92 = xaR5aDupS4Full(20n, 91881n, __th_91);
  const __th_93 = xaR5aDupS4Full(21n, -22554n, __th_92);
  const __th_94 = xaR5aDupS4Full(22n, -46802n, __th_93);
  const __th_95 = xaR5aDupS4Full(23n, 116130n, __th_94);
  const __th_96 = xaR5aDupS4Full(24n, 32768n, __th_95);
  const __th_97 = cons([sym("movz"), 14n, 128n, 0n], __th_96);
  const __th_98 = cons(xaR4aR2(1308756992n, 26n, 14n), __th_97);
  const __th_99 = cons([sym("movz"), 14n, 255n, 0n], __th_98);
  const __th_100 = cons(xaR4aR2(1308691456n, 19n, 14n), __th_99);
  const __th_101 = cons([sym("lbl"), ".Lr5a_c9lp"], __th_100);
  const __th_102 = cons(xaR4aR2(1019282432n, 0n, 2n), __th_101);
  const __th_103 = cons(xaR4aR2(1862837248n, 1n, 0n), __th_102);
  const __th_104 = cons(xaR4aR2(789095424n, 0n, 0n), __th_103);
  const __th_105 = cons(xaR4aR2(1019282432n, 4n, 3n), __th_104);
  const __th_106 = cons(xaR4aR2(1862837248n, 5n, 4n), __th_105);
  const __th_107 = cons(xaR4aR2(789095424n, 4n, 4n), __th_106);
  const __th_108 = cons([sym("v-sub"), sym("h8"), 4n, 4n, 26n], __th_107);
  const __th_109 = cons([sym("v-sub"), sym("h8"), 5n, 5n, 26n], __th_108);
  const __th_110 = cons(xaR4aR2(1019282432n, 6n, 9n), __th_109);
  const __th_111 = cons(xaR4aR2(1862837248n, 7n, 6n), __th_110);
  const __th_112 = cons(xaR4aR2(789095424n, 6n, 6n), __th_111);
  const __th_113 = cons([sym("v-sub"), sym("h8"), 6n, 6n, 26n], __th_112);
  const __th_114 = cons([sym("v-sub"), sym("h8"), 7n, 7n, 26n], __th_113);
  const __th_115 = xaR5aJpegYcc8(0n, 4n, 6n, __th_114);
  const __th_116 = cons(xaR4aR2(773924864n, 16n, 28n), __th_115);
  const __th_117 = cons(xaR4aR2(773924864n, 17n, 29n), __th_116);
  const __th_118 = cons(xaR4aR2(773924864n, 18n, 30n), __th_117);
  const __th_119 = xaR5aJpegYcc8(1n, 5n, 7n, __th_118);
  const __th_120 = cons(xaR4aR2(1847666688n, 16n, 28n), __th_119);
  const __th_121 = cons(xaR4aR2(1847666688n, 17n, 29n), __th_120);
  const __th_122 = cons(xaR4aR2(1847666688n, 18n, 30n), __th_121);
  const __th_123 = cons([sym("cmp-i"), 5n, 4n], __th_122);
  const __th_124 = cons([sym("bcond"), "eq", ".Lr5a_c9s4"], __th_123);
  const __th_125 = cons([sym("raw-u32"), 1285505072n], __th_124);
  const __th_126 = cons([sym("b"), ".Lr5a_c9nx"], __th_125);
  const __th_127 = cons([sym("lbl"), ".Lr5a_c9s4"], __th_126);
  const __th_128 = cons([sym("raw-u32"), 1285488688n], __th_127);
  const __th_129 = cons([sym("lbl"), ".Lr5a_c9nx"], __th_128);
  const __th_130 = cons([sym("sub-i"), 12n, 12n, 16n], __th_129);
  const __th_131 = cons([sym("cbnz"), 12n, ".Lr5a_c9lp"], __th_130);
  const __th_132 = cons([sym("mov-rr"), 0n, 6n], __th_131);
  return cons([sym("b"), ".Lr5a_col_r"], __th_132);
}

/**
 * Emit AArch64 NEON `flt 11 bpp=11` RGB24 -> 4:2:0 YCbCr strip pair (16px/iter, exact +1/+2 chroma bias).
 * Entry: x1=y0p, x2=s0p, x3=s1p, x4=rb, x5=bpp, x15=fbm>>12 (bits 0..3=cr, bits 4..27=pw_s).
 */
// local
function xaR5aColorRgb420Onto(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_c11"], __th_1);
  const __th_3 = cons([sym("cmp-i"), 5n, 11n], __th_2);
  const __th_4 = cons([sym("bcond"), "ne", ".Lr5a_col_z"], __th_3);
  const __th_5 = cons([sym("ubfm"), 17n, 4n, 4n, 63n], __th_4);
  const __th_6 = cons([sym("ubfm"), 17n, 17n, 60n, 59n], __th_5);
  const __th_7 = cons([sym("cbz"), 17n, ".Lr5a_col_z"], __th_6);
  const __th_8 = cons([sym("sub-i"), 31n, 31n, 64n], __th_7);
  const __th_9 = cons([sym("ubfm"), 7n, 15n, 0n, 3n], __th_8);
  const __th_10 = cons([sym("ubfm"), 8n, 15n, 4n, 27n], __th_9);
  const __th_11 = cons([sym("add-r"), 9n, 1n, 8n], __th_10);
  const __th_12 = cons([sym("mul"), 10n, 7n, 8n], __th_11);
  const __th_13 = cons([sym("sub-r"), 10n, 1n, 10n], __th_12);
  const __th_14 = cons([sym("mul"), 11n, 7n, 8n], __th_13);
  const __th_15 = cons([sym("sub-r"), 10n, 10n, 11n], __th_14);
  const __th_16 = cons([sym("add-r-lsl"), 10n, 10n, 8n, 4n], __th_15);
  const __th_17 = cons([sym("ubfm"), 11n, 8n, 1n, 63n], __th_16);
  const __th_18 = cons([sym("mul"), 11n, 7n, 11n], __th_17);
  const __th_19 = cons([sym("add-r"), 10n, 10n, 11n], __th_18);
  const __th_20 = cons([sym("add-r-lsl"), 11n, 10n, 8n, 2n], __th_19);
  const __th_21 = xaR5aHoistRgbYcc(__th_20);
  const __th_22 = cons([sym("mov-rr"), 12n, 17n], __th_21);
  const __th_23 = cons([sym("lbl"), ".Lr5a_c11lp"], __th_22);
  const __th_24 = cons([sym("mov-rr"), 6n, 2n], __th_23);
  const __th_25 = cons([sym("raw-u32"), 1279279296n], __th_24);
  const __th_26 = xaR5aYccRow8(null, 16n, __th_25);
  const __th_27 = xaR5aYccRow8(true, 16n, __th_26);
  const __th_28 = cons([sym("str-q"), 6n, 1n, 0n], __th_27);
  const __th_29 = cons([sym("str-q"), 7n, 31n, 0n], __th_28);
  const __th_30 = cons([sym("mov-rr"), 6n, 3n], __th_29);
  const __th_31 = cons([sym("raw-u32"), 1279279296n], __th_30);
  const __th_32 = xaR5aYccRow8(null, 48n, __th_31);
  const __th_33 = xaR5aYccRow8(true, 48n, __th_32);
  const __th_34 = cons([sym("str-q"), 6n, 9n, 0n], __th_33);
  const __th_35 = cons([sym("str-q"), 7n, 31n, 32n], __th_34);
  const __th_36 = cons([sym("movz"), 13n, 0n, 0n], __th_35);
  const __th_37 = cons([sym("lbl"), ".Lr5a_c11c"], __th_36);
  const __th_38 = cons([sym("add-i"), 14n, 31n, 0n], __th_37);
  const __th_39 = cons([sym("add-r-lsl"), 14n, 14n, 13n, 1n], __th_38);
  const __th_40 = cons([sym("ldr-b"), 0n, 14n, 0n], __th_39);
  const __th_41 = cons([sym("ldr-b"), 15n, 14n, 1n], __th_40);
  const __th_42 = cons([sym("add-r"), 0n, 0n, 15n], __th_41);
  const __th_43 = cons([sym("ldr-b"), 15n, 14n, 32n], __th_42);
  const __th_44 = cons([sym("add-r"), 0n, 0n, 15n], __th_43);
  const __th_45 = cons([sym("ldr-b"), 15n, 14n, 33n], __th_44);
  const __th_46 = cons([sym("add-r"), 0n, 0n, 15n], __th_45);
  const __th_47 = cons([sym("ubfm"), 15n, 13n, 0n, 0n], __th_46);
  const __th_48 = cons([sym("add-i"), 15n, 15n, 1n], __th_47);
  const __th_49 = cons([sym("add-r"), 0n, 0n, 15n], __th_48);
  const __th_50 = cons([sym("ubfm"), 0n, 0n, 2n, 63n], __th_49);
  const __th_51 = cons([sym("str-rb"), 0n, 10n, 13n, 0n], __th_50);
  const __th_52 = cons([sym("ldr-b"), 0n, 14n, 16n], __th_51);
  const __th_53 = cons([sym("ldr-b"), 15n, 14n, 17n], __th_52);
  const __th_54 = cons([sym("add-r"), 0n, 0n, 15n], __th_53);
  const __th_55 = cons([sym("ldr-b"), 15n, 14n, 48n], __th_54);
  const __th_56 = cons([sym("add-r"), 0n, 0n, 15n], __th_55);
  const __th_57 = cons([sym("ldr-b"), 15n, 14n, 49n], __th_56);
  const __th_58 = cons([sym("add-r"), 0n, 0n, 15n], __th_57);
  const __th_59 = cons([sym("ubfm"), 15n, 13n, 0n, 0n], __th_58);
  const __th_60 = cons([sym("add-i"), 15n, 15n, 1n], __th_59);
  const __th_61 = cons([sym("add-r"), 0n, 0n, 15n], __th_60);
  const __th_62 = cons([sym("ubfm"), 0n, 0n, 2n, 63n], __th_61);
  const __th_63 = cons([sym("str-rb"), 0n, 11n, 13n, 0n], __th_62);
  const __th_64 = cons([sym("add-i"), 13n, 13n, 1n], __th_63);
  const __th_65 = cons([sym("cmp-i"), 13n, 8n], __th_64);
  const __th_66 = cons([sym("bcond"), "lo", ".Lr5a_c11c"], __th_65);
  const __th_67 = cons([sym("add-i"), 1n, 1n, 16n], __th_66);
  const __th_68 = cons([sym("add-i"), 9n, 9n, 16n], __th_67);
  const __th_69 = cons([sym("add-i"), 2n, 2n, 48n], __th_68);
  const __th_70 = cons([sym("add-i"), 3n, 3n, 48n], __th_69);
  const __th_71 = cons([sym("add-i"), 10n, 10n, 8n], __th_70);
  const __th_72 = cons([sym("add-i"), 11n, 11n, 8n], __th_71);
  const __th_73 = cons([sym("sub-i"), 12n, 12n, 16n], __th_72);
  const __th_74 = cons([sym("cbnz"), 12n, ".Lr5a_c11lp"], __th_73);
  const __th_75 = cons([sym("add-i"), 31n, 31n, 64n], __th_74);
  const __th_76 = cons([sym("mov-rr"), 0n, 17n], __th_75);
  return cons([sym("b"), ".Lr5a_col_r"], __th_76);
}

/** Helper: emit AArch64 block address & table setup for flt=16 modes 0..3 (4:2:0 1/1..1/8), 4 (4:4:4), 5 (4:2:2), 6 (Gray). */
// local
function xaR5aJdecBlkAddr(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_jdb_lp"], __th_1);
  const __th_3 = cons([sym("ldr-x"), 1n, 31n, 512n], __th_2);
  const __th_4 = cons([sym("ldr-x"), 7n, 31n, 616n], __th_3);
  const __th_5 = cons([sym("ldr-x"), 9n, 31n, 744n], __th_4);
  const __th_6 = cons([sym("cmp-i"), 9n, 4n], __th_5);
  const __th_7 = cons([sym("bcond"), "hs", ".Lr5a_jdb_ext"], __th_6);
  const __th_8 = cons([sym("cmp-i"), 7n, 4n], __th_7);
  const __th_9 = cons([sym("bcond"), "hs", ".Lr5a_jdb_c"], __th_8);
  const __th_10 = cons([sym("movz"), 10n, 4n, 0n], __th_9);
  const __th_11 = cons([sym("sub-r"), 10n, 10n, 9n], __th_10);
  const __th_12 = cons([sym("lslv"), 0n, 26n, 10n], __th_11);
  const __th_13 = cons([sym("add-r"), 6n, 19n, 0n], __th_12);
  const __th_14 = cons([sym("sub-i"), 10n, 10n, 1n], __th_13);
  const __th_15 = cons([sym("movz"), 2n, 1n, 0n], __th_14);
  const __th_16 = cons([sym("lslv"), 2n, 2n, 10n], __th_15);
  const __th_17 = cons([sym("str-x"), 2n, 31n, 752n], __th_16);
  const __th_18 = cons([sym("ubfm"), 2n, 7n, 0n, 0n], __th_17);
  const __th_19 = cons([sym("lslv"), 2n, 2n, 10n], __th_18);
  const __th_20 = cons([sym("add-r"), 6n, 6n, 2n], __th_19);
  const __th_21 = cons([sym("cmp-i"), 7n, 2n], __th_20);
  const __th_22 = cons([sym("bcond"), "lo", ".Lr5a_jdb_y0"], __th_21);
  const __th_23 = cons([sym("lslv"), 2n, 1n, 10n], __th_22);
  const __th_24 = cons([sym("add-r"), 6n, 6n, 2n], __th_23);
  const __th_25 = cons([sym("lbl"), ".Lr5a_jdb_y0"], __th_24);
  const __th_26 = cons([sym("str-x"), 6n, 31n, 632n], __th_25);
  const __th_27 = cons([sym("str-x"), 1n, 31n, 640n], __th_26);
  const __th_28 = cons([sym("movz"), 2n, 0n, 0n], __th_27);
  const __th_29 = cons([sym("str-x"), 2n, 31n, 624n], __th_28);
  const __th_30 = cons([sym("add-i12"), 2n, 21n, 4n], __th_29);
  const __th_31 = cons([sym("str-x"), 2n, 31n, 648n], __th_30);
  const __th_32 = cons([sym("str-x"), 21n, 31n, 656n], __th_31);
  const __th_33 = cons([sym("add-i12"), 2n, 21n, 4n], __th_32);
  const __th_34 = cons([sym("add-i"), 2n, 2n, 512n], __th_33);
  const __th_35 = cons([sym("str-x"), 2n, 31n, 664n], __th_34);
  const __th_36 = cons([sym("b"), ".Lr5a_jdb_go"], __th_35);
  const __th_37 = cons([sym("lbl"), ".Lr5a_jdb_ext"], __th_36);
  const __th_38 = cons([sym("movz"), 2n, 8n, 0n], __th_37);
  const __th_39 = cons([sym("str-x"), 2n, 31n, 752n], __th_38);
  const __th_40 = cons([sym("cmp-i"), 9n, 5n], __th_39);
  const __th_41 = cons([sym("bcond"), "eq", ".Lr5a_jdb_m5"], __th_40);
  const __th_42 = cons([sym("add-r-lsl"), 6n, 19n, 26n, 3n], __th_41);
  const __th_43 = cons([sym("cbz"), 7n, ".Lr5a_jdb_y0"], __th_42);
  const __th_44 = cons([sym("add-r-lsl"), 6n, 6n, 1n, 3n], __th_43);
  const __th_45 = cons([sym("cmp-i"), 7n, 1n], __th_44);
  const __th_46 = cons([sym("bcond"), "eq", ".Lr5a_jdb_m41"], __th_45);
  const __th_47 = cons([sym("add-r"), 6n, 6n, 1n], __th_46);
  const __th_48 = cons([sym("lbl"), ".Lr5a_jdb_m41"], __th_47);
  const __th_49 = cons([sym("add-r"), 1n, 1n, 1n], __th_48);
  const __th_50 = cons([sym("add-i"), 7n, 7n, 3n], __th_49);
  const __th_51 = cons([sym("b"), ".Lr5a_jdb_c2"], __th_50);
  const __th_52 = cons([sym("lbl"), ".Lr5a_jdb_m5"], __th_51);
  const __th_53 = cons([sym("cmp-i"), 7n, 2n], __th_52);
  const __th_54 = cons([sym("bcond"), "hs", ".Lr5a_jdb_m5c"], __th_53);
  const __th_55 = cons([sym("add-r-lsl"), 6n, 19n, 26n, 4n], __th_54);
  const __th_56 = cons([sym("add-r-lsl"), 6n, 6n, 7n, 3n], __th_55);
  const __th_57 = cons([sym("b"), ".Lr5a_jdb_y0"], __th_56);
  const __th_58 = cons([sym("lbl"), ".Lr5a_jdb_m5c"], __th_57);
  const __th_59 = cons([sym("add-r-lsl"), 6n, 19n, 26n, 3n], __th_58);
  const __th_60 = cons([sym("add-r-lsl"), 6n, 6n, 1n, 3n], __th_59);
  const __th_61 = cons([sym("cmp-i"), 7n, 2n], __th_60);
  const __th_62 = cons([sym("bcond"), "eq", ".Lr5a_jdb_m51"], __th_61);
  const __th_63 = cons([sym("add-r-lsl"), 6n, 6n, 1n, 2n], __th_62);
  const __th_64 = cons([sym("lbl"), ".Lr5a_jdb_m51"], __th_63);
  const __th_65 = cons([sym("ubfm"), 1n, 1n, 1n, 63n], __th_64);
  const __th_66 = cons([sym("add-i"), 7n, 7n, 2n], __th_65);
  const __th_67 = cons([sym("b"), ".Lr5a_jdb_c2"], __th_66);
  const __th_68 = cons([sym("lbl"), ".Lr5a_jdb_c"], __th_67);
  const __th_69 = cons([sym("cbnz"), 9n, ".Lr5a_jdb_cs"], __th_68);
  const __th_70 = cons([sym("add-r-lsl"), 6n, 19n, 26n, 3n], __th_69);
  const __th_71 = cons([sym("add-r-lsl"), 6n, 6n, 1n, 4n], __th_70);
  const __th_72 = cons([sym("cmp-i"), 7n, 4n], __th_71);
  const __th_73 = cons([sym("bcond"), "eq", ".Lr5a_jdb_cb"], __th_72);
  const __th_74 = cons([sym("add-r-lsl"), 6n, 6n, 1n, 2n], __th_73);
  const __th_75 = cons([sym("lbl"), ".Lr5a_jdb_cb"], __th_74);
  const __th_76 = cons([sym("ubfm"), 1n, 1n, 1n, 63n], __th_75);
  const __th_77 = cons([sym("movz"), 2n, 8n, 0n], __th_76);
  const __th_78 = cons([sym("str-x"), 2n, 31n, 752n], __th_77);
  const __th_79 = cons([sym("b"), ".Lr5a_jdb_c2"], __th_78);
  const __th_80 = cons([sym("lbl"), ".Lr5a_jdb_cs"], __th_79);
  const __th_81 = cons([sym("movz"), 10n, 4n, 0n], __th_80);
  const __th_82 = cons([sym("sub-r"), 10n, 10n, 9n], __th_81);
  const __th_83 = cons([sym("lslv"), 0n, 26n, 10n], __th_82);
  const __th_84 = cons([sym("add-r"), 6n, 19n, 0n], __th_83);
  const __th_85 = cons([sym("lslv"), 2n, 1n, 10n], __th_84);
  const __th_86 = cons([sym("add-r"), 6n, 6n, 2n], __th_85);
  const __th_87 = cons([sym("cmp-i"), 7n, 4n], __th_86);
  const __th_88 = cons([sym("bcond"), "eq", ".Lr5a_jdb_cs1"], __th_87);
  const __th_89 = cons([sym("add-r"), 6n, 6n, 1n], __th_88);
  const __th_90 = cons([sym("lbl"), ".Lr5a_jdb_cs1"], __th_89);
  const __th_91 = cons([sym("movz"), 2n, 1n, 0n], __th_90);
  const __th_92 = cons([sym("lslv"), 2n, 2n, 10n], __th_91);
  const __th_93 = cons([sym("str-x"), 2n, 31n, 752n], __th_92);
  const __th_94 = cons([sym("add-r"), 1n, 1n, 1n], __th_93);
  const __th_95 = cons([sym("lbl"), ".Lr5a_jdb_c2"], __th_94);
  const __th_96 = cons([sym("str-x"), 6n, 31n, 632n], __th_95);
  const __th_97 = cons([sym("str-x"), 1n, 31n, 640n], __th_96);
  const __th_98 = cons([sym("sub-i"), 7n, 7n, 3n], __th_97);
  const __th_99 = cons([sym("str-x"), 7n, 31n, 624n], __th_98);
  const __th_100 = cons([sym("add-i12"), 2n, 21n, 4n], __th_99);
  const __th_101 = cons([sym("add-i"), 2n, 2n, 256n], __th_100);
  const __th_102 = cons([sym("str-x"), 2n, 31n, 648n], __th_101);
  const __th_103 = cons([sym("add-i12"), 2n, 21n, 2n], __th_102);
  const __th_104 = cons([sym("str-x"), 2n, 31n, 656n], __th_103);
  const __th_105 = cons([sym("add-i12"), 2n, 21n, 4n], __th_104);
  const __th_106 = cons([sym("add-i"), 2n, 2n, 1536n], __th_105);
  const __th_107 = cons([sym("str-x"), 2n, 31n, 664n], __th_106);
  return cons([sym("lbl"), ".Lr5a_jdb_go"], __th_107);
}

/** In-register 4x4 s32 NEON transpose: (va,vb,vc,vd) -> transposed in place using scratch (t0,t1,t2,t3). */
// local
function xaR5aTrn4x4(acc: unknown, a: unknown, b: unknown, c: unknown, d: unknown, t0: unknown, t1: unknown, t2: unknown, t3: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons(xaR4aR3(1317021696n, t0, a, b), __th_1);
  const __th_3 = cons(xaR4aR3(1317038080n, t1, a, b), __th_2);
  const __th_4 = cons(xaR4aR3(1317021696n, t2, c, d), __th_3);
  const __th_5 = cons(xaR4aR3(1317038080n, t3, c, d), __th_4);
  const __th_6 = cons(xaR4aR3(1321216000n, a, t0, t2), __th_5);
  const __th_7 = cons(xaR4aR3(1321216000n, b, t1, t3), __th_6);
  const __th_8 = cons(xaR4aR3(1321232384n, c, t0, t2), __th_7);
  return cons(xaR4aR3(1321232384n, d, t1, t3), __th_8);
}

/** Load 4x4 s32 quadrant from [sp+src+0,32,64,96], transpose via NEON trn1/trn2, store to [sp+dst+0,32,64,96]. */
// local
function xaR5aTrnQuad(acc: unknown, src: unknown, dst: unknown): unknown {
  const __th_1 = xaR5aTrn4x4((() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("ldr-q"), 0n, 31n, src], __th_1);
    const __th_3 = cons([sym("ldr-q"), 1n, 31n, (src + 32n)], __th_2);
    const __th_4 = cons([sym("ldr-q"), 2n, 31n, (src + 64n)], __th_3);
    return cons([sym("ldr-q"), 3n, 31n, (src + 96n)], __th_4);
  })(), 0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n);
  const __th_2 = cons([sym("str-q"), 0n, 31n, dst], __th_1);
  const __th_3 = cons([sym("str-q"), 1n, 31n, (dst + 32n)], __th_2);
  const __th_4 = cons([sym("str-q"), 2n, 31n, (dst + 64n)], __th_3);
  return cons([sym("str-q"), 3n, 31n, (dst + 96n)], __th_4);
}

/** Emit NEON 4-row clamp-and-store for 8x8 IDCT (rows from [sp+off] cols 0..3 & [sp+off+128] cols 4..7 -> [x0], stride x1). */
// local
function xaR5aIdctSt8Half(acc: unknown, off: unknown): unknown {
  const a0 = xaR5aTrn4x4((() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("ldr-q"), 0n, 31n, off], __th_1);
    const __th_3 = cons([sym("ldr-q"), 1n, 31n, (off + 32n)], __th_2);
    const __th_4 = cons([sym("ldr-q"), 2n, 31n, (off + 64n)], __th_3);
    return cons([sym("ldr-q"), 3n, 31n, (off + 96n)], __th_4);
  })(), 0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n);
  const a1 = xaR5aTrn4x4((() => {
    const __th_1 = a0;
    const __th_2 = cons([sym("ldr-q"), 16n, 31n, (off + 128n)], __th_1);
    const __th_3 = cons([sym("ldr-q"), 17n, 31n, (off + 160n)], __th_2);
    const __th_4 = cons([sym("ldr-q"), 18n, 31n, (off + 192n)], __th_3);
    return cons([sym("ldr-q"), 19n, 31n, (off + 224n)], __th_4);
  })(), 16n, 17n, 18n, 19n, 4n, 5n, 6n, 7n);
  const row = ((a, lo, hi) => {
    const __th_1 = a;
    const __th_2 = cons([sym("v-add"), sym("s4"), lo, lo, 27n], __th_1);
    const __th_3 = cons([sym("v-add"), sym("s4"), hi, hi, 27n], __th_2);
    const __th_4 = cons(xaR4aR2(241256448n, 20n, lo), __th_3);
    const __th_5 = cons(xaR4aR2(1314998272n, 20n, hi), __th_4);
    const __th_6 = cons(xaR4aR2(773924864n, 20n, 20n), __th_5);
    const __th_7 = cons([sym("str-d"), 20n, 0n, 0n], __th_6);
    return cons([sym("add-r"), 0n, 0n, 1n], __th_7);
  });
  return row(row(row(row(a1, 0n, 16n), 1n, 17n), 2n, 18n), 3n, 19n);
}

/** Emit NEON 4x4 IDCT clamp-and-store ([sp+0,32,64,96] -> [x0], stride x1, 4x str-s). */
// local
function xaR5aIdctSt4(acc: unknown): unknown {
  const b0 = xaR5aTrn4x4((() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("ldr-q"), 0n, 31n, 0n], __th_1);
    const __th_3 = cons([sym("ldr-q"), 1n, 31n, 32n], __th_2);
    const __th_4 = cons([sym("ldr-q"), 2n, 31n, 64n], __th_3);
    return cons([sym("ldr-q"), 3n, 31n, 96n], __th_4);
  })(), 0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n);
  const r4 = ((a, vr) => {
    const __th_1 = a;
    const __th_2 = cons([sym("v-add"), sym("s4"), vr, vr, 27n], __th_1);
    const __th_3 = cons(xaR4aR2(241256448n, 20n, vr), __th_2);
    const __th_4 = cons(xaR4aR2(773924864n, 20n, 20n), __th_3);
    const __th_5 = cons([sym("raw-u32"), 3170893844n], __th_4);
    return cons([sym("add-r"), 0n, 0n, 1n], __th_5);
  });
  return r4(r4(r4(r4(b0, 0n), 1n), 2n), 3n);
}

/** Emit NEON 8x8 u8 block load - 128 + transpose into [sp+256..511] (replaces 64-iter scalar load loop in flt 15!). */
// local
function xaR5aJencLd8x8Neon(acc: unknown): unknown {
  const half = ((a, dst0, dst4) => {
    const a0 = (() => {
      const __th_1 = a;
      const __th_2 = cons([sym("ldr-d"), 0n, 6n, 0n], __th_1);
      const __th_3 = cons([sym("add-r"), 6n, 6n, 8n], __th_2);
      const __th_4 = cons([sym("ldr-d"), 1n, 6n, 0n], __th_3);
      const __th_5 = cons([sym("add-r"), 6n, 6n, 8n], __th_4);
      const __th_6 = cons([sym("ldr-d"), 2n, 6n, 0n], __th_5);
      const __th_7 = cons([sym("add-r"), 6n, 6n, 8n], __th_6);
      const __th_8 = cons([sym("ldr-d"), 3n, 6n, 0n], __th_7);
      const __th_9 = cons([sym("add-r"), 6n, 6n, 8n], __th_8);
      const __th_10 = cons(xaR4aR2(789095424n, 0n, 0n), __th_9);
      const __th_11 = cons(xaR4aR2(789095424n, 1n, 1n), __th_10);
      const __th_12 = cons(xaR4aR2(789095424n, 2n, 2n), __th_11);
      const __th_13 = cons(xaR4aR2(789095424n, 3n, 3n), __th_12);
      const __th_14 = cons([sym("v-sub"), sym("h8"), 0n, 0n, 26n], __th_13);
      const __th_15 = cons([sym("v-sub"), sym("h8"), 1n, 1n, 26n], __th_14);
      const __th_16 = cons([sym("v-sub"), sym("h8"), 2n, 2n, 26n], __th_15);
      const __th_17 = cons([sym("v-sub"), sym("h8"), 3n, 3n, 26n], __th_16);
      const __th_18 = cons(xaR4aR2(1326490624n, 16n, 0n), __th_17);
      const __th_19 = cons(xaR4aR2(1326490624n, 17n, 1n), __th_18);
      const __th_20 = cons(xaR4aR2(1326490624n, 18n, 2n), __th_19);
      const __th_21 = cons(xaR4aR2(1326490624n, 19n, 3n), __th_20);
      const __th_22 = cons(xaR4aR2(252748800n, 0n, 0n), __th_21);
      const __th_23 = cons(xaR4aR2(252748800n, 1n, 1n), __th_22);
      const __th_24 = cons(xaR4aR2(252748800n, 2n, 2n), __th_23);
      return cons(xaR4aR2(252748800n, 3n, 3n), __th_24);
    })();
    const a1 = xaR5aTrn4x4(a0, 0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n);
    const a2 = xaR5aTrn4x4(a1, 16n, 17n, 18n, 19n, 4n, 5n, 6n, 7n);
    const __th_1 = a2;
    const __th_2 = cons([sym("str-q"), 0n, 31n, dst0], __th_1);
    const __th_3 = cons([sym("str-q"), 1n, 31n, (dst0 + 32n)], __th_2);
    const __th_4 = cons([sym("str-q"), 2n, 31n, (dst0 + 64n)], __th_3);
    const __th_5 = cons([sym("str-q"), 3n, 31n, (dst0 + 96n)], __th_4);
    const __th_6 = cons([sym("str-q"), 16n, 31n, dst4], __th_5);
    const __th_7 = cons([sym("str-q"), 17n, 31n, (dst4 + 32n)], __th_6);
    const __th_8 = cons([sym("str-q"), 18n, 31n, (dst4 + 64n)], __th_7);
    return cons([sym("str-q"), 19n, 31n, (dst4 + 96n)], __th_8);
  });
  return half(half((() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("movz"), 10n, 128n, 0n], __th_1);
    return cons(xaR4aR2(1308756992n, 26n, 10n), __th_2);
  })(), 256n, 384n), 272n, 400n);
}

/** Emit AArch64 NEON `flt 16` Baseline JPEG MCU-row decoder (modes 0..3=4:2:0 1/1..1/8, 4=4:4:4, 5=4:2:2, 6=Gray). */
// local
function xaR5aJdecRowOnto(acc: unknown): unknown {
  const a0 = xaR5aJdecBlkAddr((() => {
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
    const __th_15 = cons([sym("ubfm"), 0n, 15n, 0n, 3n], __th_14);
    const __th_16 = cons([sym("str-x"), 0n, 31n, 744n], __th_15);
    const __th_17 = cons([sym("ubfm"), 0n, 15n, 4n, 27n], __th_16);
    const __th_18 = cons([sym("str-x"), 0n, 31n, 512n], __th_17);
    const __th_19 = cons([sym("ubfm"), 0n, 15n, 28n, 51n], __th_18);
    const __th_20 = cons([sym("str-x"), 0n, 31n, 520n], __th_19);
    const __th_21 = cons([sym("add-r"), 8n, 19n, 4n], __th_20);
    const __th_22 = cons([sym("str-x"), 8n, 31n, 528n], __th_21);
    const __th_23 = cons([sym("ldr-x"), 22n, 8n, 0n], __th_22);
    const __th_24 = cons([sym("add-r"), 22n, 20n, 22n], __th_23);
    const __th_25 = cons([sym("ldr-x"), 24n, 8n, 8n], __th_24);
    const __th_26 = cons([sym("ldr-x"), 25n, 8n, 16n], __th_25);
    const __th_27 = cons([sym("cbnz"), 25n, ".Lr5a_jdi_sh"], __th_26);
    const __th_28 = cons([sym("movz"), 24n, 0n, 0n], __th_27);
    const __th_29 = cons([sym("b"), ".Lr5a_jdi_dn"], __th_28);
    const __th_30 = cons([sym("lbl"), ".Lr5a_jdi_sh"], __th_29);
    const __th_31 = cons([sym("movz"), 1n, 64n, 0n], __th_30);
    const __th_32 = cons([sym("sub-r"), 1n, 1n, 25n], __th_31);
    const __th_33 = cons([sym("lslv"), 24n, 24n, 1n], __th_32);
    const __th_34 = cons([sym("lbl"), ".Lr5a_jdi_dn"], __th_33);
    const __th_35 = cons([sym("ldr-x"), 0n, 8n, 24n], __th_34);
    const __th_36 = cons([sym("str-x"), 0n, 31n, 592n], __th_35);
    const __th_37 = cons([sym("ldr-x"), 0n, 8n, 32n], __th_36);
    const __th_38 = cons([sym("str-x"), 0n, 31n, 600n], __th_37);
    const __th_39 = cons([sym("ldr-x"), 0n, 8n, 40n], __th_38);
    const __th_40 = cons([sym("str-x"), 0n, 31n, 608n], __th_39);
    const __th_41 = cons([sym("ldr-x"), 0n, 8n, 56n], __th_40);
    const __th_42 = cons([sym("add-r"), 0n, 20n, 0n], __th_41);
    const __th_43 = cons([sym("str-x"), 0n, 31n, 536n], __th_42);
    const __th_44 = cons([sym("sub-i"), 23n, 0n, 4n], __th_43);
    const __th_45 = cons([sym("movz"), 26n, 0n, 0n], __th_44);
    const __th_46 = cons([sym("lbl"), ".Lr5a_jdm_lp"], __th_45);
    const __th_47 = cons([sym("ldr-x"), 1n, 31n, 520n], __th_46);
    const __th_48 = cons([sym("cmp-r"), 26n, 1n], __th_47);
    const __th_49 = cons([sym("bcond"), "hs", ".Lr5a_jd_ok"], __th_48);
    const __th_50 = cons([sym("str-x"), 22n, 31n, 544n], __th_49);
    const __th_51 = cons([sym("str-x"), 24n, 31n, 552n], __th_50);
    const __th_52 = cons([sym("str-x"), 25n, 31n, 560n], __th_51);
    const __th_53 = cons([sym("ldr-x"), 0n, 31n, 592n], __th_52);
    const __th_54 = cons([sym("str-x"), 0n, 31n, 568n], __th_53);
    const __th_55 = cons([sym("ldr-x"), 0n, 31n, 600n], __th_54);
    const __th_56 = cons([sym("str-x"), 0n, 31n, 576n], __th_55);
    const __th_57 = cons([sym("ldr-x"), 0n, 31n, 608n], __th_56);
    const __th_58 = cons([sym("str-x"), 0n, 31n, 584n], __th_57);
    const __th_59 = cons([sym("movz"), 0n, 0n, 0n], __th_58);
    return cons([sym("str-x"), 0n, 31n, 616n], __th_59);
  })());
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
    const __th_15 = cons(xaR4aR2(1308691456n, 0n, 0n), __th_14);
    const __th_16 = cons([sym("ldr-x"), 6n, 31n, 632n], __th_15);
    const __th_17 = cons([sym("ldr-x"), 1n, 31n, 640n], __th_16);
    const __th_18 = cons([sym("ldr-x"), 7n, 31n, 752n], __th_17);
    const __th_19 = cons([sym("cmp-i"), 7n, 1n], __th_18);
    const __th_20 = cons([sym("bcond"), "ne", ".Lr5a_jdc_s2"], __th_19);
    const __th_21 = cons([sym("str-b"), 0n, 6n, 0n], __th_20);
    const __th_22 = cons([sym("b"), ".Lr5a_jdb_nx"], __th_21);
    const __th_23 = cons([sym("lbl"), ".Lr5a_jdc_s2"], __th_22);
    const __th_24 = cons([sym("cmp-i"), 7n, 8n], __th_23);
    const __th_25 = cons([sym("bcond"), "eq", ".Lr5a_jdc_st"], __th_24);
    const __th_26 = cons([sym("orr-r-lsl"), 0n, 0n, 0n, 8n], __th_25);
    const __th_27 = cons([sym("cmp-i"), 7n, 2n], __th_26);
    const __th_28 = cons([sym("bcond"), "ne", ".Lr5a_jdc_s4"], __th_27);
    const __th_29 = cons([sym("str-h"), 0n, 6n, 0n], __th_28);
    const __th_30 = cons([sym("add-r"), 6n, 6n, 1n], __th_29);
    const __th_31 = cons([sym("str-h"), 0n, 6n, 0n], __th_30);
    const __th_32 = cons([sym("b"), ".Lr5a_jdb_nx"], __th_31);
    const __th_33 = cons([sym("lbl"), ".Lr5a_jdc_s4"], __th_32);
    const __th_34 = cons([sym("orr-r-lsl"), 0n, 0n, 0n, 16n], __th_33);
    const __th_35 = cons([sym("str-w"), 0n, 6n, 0n], __th_34);
    const __th_36 = cons([sym("add-r"), 6n, 6n, 1n], __th_35);
    const __th_37 = cons([sym("str-w"), 0n, 6n, 0n], __th_36);
    const __th_38 = cons([sym("add-r"), 6n, 6n, 1n], __th_37);
    const __th_39 = cons([sym("str-w"), 0n, 6n, 0n], __th_38);
    const __th_40 = cons([sym("add-r"), 6n, 6n, 1n], __th_39);
    const __th_41 = cons([sym("str-w"), 0n, 6n, 0n], __th_40);
    const __th_42 = cons([sym("b"), ".Lr5a_jdb_nx"], __th_41);
    const __th_43 = cons([sym("lbl"), ".Lr5a_jdc_st"], __th_42);
    const __th_44 = cons([sym("str-d"), 0n, 6n, 0n], __th_43);
    const __th_45 = cons([sym("add-r"), 6n, 6n, 1n], __th_44);
    const __th_46 = cons([sym("sub-i"), 7n, 7n, 1n], __th_45);
    const __th_47 = cons([sym("cbnz"), 7n, ".Lr5a_jdc_st"], __th_46);
    const __th_48 = cons([sym("b"), ".Lr5a_jdb_nx"], __th_47);
    const __th_49 = cons([sym("lbl"), ".Lr5a_jdi_fl"], __th_48);
    const __th_50 = cons([sym("ldr-x"), 0n, 31n, 672n], __th_49);
    const __th_51 = cons([sym("add-i"), 11n, 0n, 1024n], __th_50);
    const __th_52 = cons([sym("cmp-i"), 11n, 2047n], __th_51);
    const __th_53 = cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_52);
    const __th_54 = cons([sym("ldr-x"), 7n, 31n, 752n], __th_53);
    const __th_55 = cons([sym("cmp-i"), 7n, 4n], __th_54);
    const __th_56 = cons([sym("bcond"), "eq", ".Lr5a_jdi_4"], __th_55);
    const __th_57 = cons([sym("cmp-i"), 7n, 2n], __th_56);
    return cons([sym("bcond"), "eq", ".Lr5a_jdi_2"], __th_57);
  })();
  const a3 = xaR5aIdct2PassOnto(
    (() => {
      const __th_1 = xaR5aIdct4PassOnto(
        (() => {
          const __th_1 = xaR5aIdctPassOnto(a2, ".Lr5a_jip1", 256n, 0n, 1024n, 11n);
          const __th_2 = cons([sym("b"), ".Lr5a_jitr0"], __th_1);
          return cons([sym("lbl"), ".Lr5a_jdi_4"], __th_2);
        })(),
        ".Lr5a_j4p1",
        32n,
        2048n,
        12n
      );
      const __th_2 = cons([sym("b"), ".Lr5a_jitr0"], __th_1);
      return cons([sym("lbl"), ".Lr5a_jdi_2"], __th_2);
    })(),
    ".Lr5a_j2p1",
    32n,
    4096n,
    13n
  );
  const a4 = xaR5aTrnQuad(xaR5aTrnQuad((() => {
    const __th_1 = xaR5aTrnQuad(xaR5aTrnQuad((() => {
      const __th_1 = a3;
      const __th_2 = cons([sym("lbl"), ".Lr5a_jitr0"], __th_1);
      return cons([sym("ldr-x"), 14n, 31n, 752n], __th_2);
    })(), 0n, 256n), 16n, 384n);
    const __th_2 = cons([sym("cmp-i"), 14n, 4n], __th_1);
    const __th_3 = cons([sym("bcond"), "eq", ".Lr5a_jdi_4b"], __th_2);
    const __th_4 = cons([sym("cmp-i"), 14n, 2n], __th_3);
    return cons([sym("bcond"), "eq", ".Lr5a_jdi_2b"], __th_4);
  })(), 128n, 272n), 144n, 400n);
  const a5 = xaR5aIdct2PassOnto(
    (() => {
      const __th_1 = xaR5aIdct4PassOnto(
        (() => {
          const __th_1 = xaR5aIdctPassOnto(a4, ".Lr5a_jip2", 256n, 0n, 131072n, 18n);
          const __th_2 = cons([sym("b"), ".Lr5a_jist0"], __th_1);
          return cons([sym("lbl"), ".Lr5a_jdi_4b"], __th_2);
        })(),
        ".Lr5a_j4p2",
        16n,
        262144n,
        19n
      );
      const __th_2 = cons([sym("b"), ".Lr5a_jist0"], __th_1);
      return cons([sym("lbl"), ".Lr5a_jdi_2b"], __th_2);
    })(),
    ".Lr5a_j2p2",
    16n,
    524288n,
    20n
  );
  const __th_1 = (() => {
    const __th_1 = xaR5aIdctSt8Half(xaR5aIdctSt8Half((() => {
      const __th_1 = a5;
      const __th_2 = cons([sym("lbl"), ".Lr5a_jist0"], __th_1);
      const __th_3 = xaR5aDupS4(27n, 128n, __th_2);
      const __th_4 = cons([sym("ldr-x"), 0n, 31n, 632n], __th_3);
      const __th_5 = cons([sym("ldr-x"), 1n, 31n, 640n], __th_4);
      const __th_6 = cons([sym("ldr-x"), 14n, 31n, 752n], __th_5);
      const __th_7 = cons([sym("cmp-i"), 14n, 4n], __th_6);
      const __th_8 = cons([sym("bcond"), "eq", ".Lr5a_jist4"], __th_7);
      const __th_9 = cons([sym("cmp-i"), 14n, 2n], __th_8);
      return cons([sym("bcond"), "eq", ".Lr5a_jist2"], __th_9);
    })(), 0n), 16n);
    const __th_2 = cons([sym("b"), ".Lr5a_jdb_nx"], __th_1);
    return cons([sym("lbl"), ".Lr5a_jist4"], __th_2);
  })();
  const __th_2 = xaR5aIdctSt4(__th_1);
  const __th_3 = cons([sym("b"), ".Lr5a_jdb_nx"], __th_2);
  const __th_4 = cons([sym("lbl"), ".Lr5a_jist2"], __th_3);
  const __th_5 = cons([sym("ldr-q"), 0n, 31n, 0n], __th_4);
  const __th_6 = cons([sym("ldr-q"), 1n, 31n, 32n], __th_5);
  const __th_7 = cons(xaR4aR3(1317021696n, 2n, 0n, 1n), __th_6);
  const __th_8 = cons(xaR4aR3(1317038080n, 3n, 0n, 1n), __th_7);
  const __th_9 = cons([sym("v-add"), sym("s4"), 2n, 2n, 27n], __th_8);
  const __th_10 = cons([sym("v-add"), sym("s4"), 3n, 3n, 27n], __th_9);
  const __th_11 = cons(xaR4aR2(241256448n, 20n, 2n), __th_10);
  const __th_12 = cons(xaR4aR2(1314998272n, 20n, 3n), __th_11);
  const __th_13 = cons(xaR4aR2(773924864n, 20n, 20n), __th_12);
  const __th_14 = cons([sym("str-d"), 20n, 31n, 0n], __th_13);
  const __th_15 = cons([sym("ldr-h"), 10n, 31n, 0n], __th_14);
  const __th_16 = cons([sym("str-h"), 10n, 0n, 0n], __th_15);
  const __th_17 = cons([sym("add-r"), 0n, 0n, 1n], __th_16);
  const __th_18 = cons([sym("ldr-h"), 10n, 31n, 4n], __th_17);
  const __th_19 = cons([sym("str-h"), 10n, 0n, 0n], __th_18);
  const __th_20 = cons([sym("lbl"), ".Lr5a_jdb_nx"], __th_19);
  const __th_21 = cons([sym("ldr-x"), 9n, 31n, 744n], __th_20);
  const __th_22 = cons([sym("movz"), 0n, 6n, 0n], __th_21);
  const __th_23 = cons([sym("cmp-i"), 9n, 4n], __th_22);
  const __th_24 = cons([sym("bcond"), "lo", ".Lr5a_jdb_n2"], __th_23);
  const __th_25 = cons([sym("movz"), 0n, 3n, 0n], __th_24);
  const __th_26 = cons([sym("cmp-i"), 9n, 5n], __th_25);
  const __th_27 = cons([sym("bcond"), "ne", ".Lr5a_jdb_n1"], __th_26);
  const __th_28 = cons([sym("movz"), 0n, 4n, 0n], __th_27);
  const __th_29 = cons([sym("b"), ".Lr5a_jdb_n2"], __th_28);
  const __th_30 = cons([sym("lbl"), ".Lr5a_jdb_n1"], __th_29);
  const __th_31 = cons([sym("cmp-i"), 9n, 6n], __th_30);
  const __th_32 = cons([sym("bcond"), "ne", ".Lr5a_jdb_n2"], __th_31);
  const __th_33 = cons([sym("movz"), 0n, 1n, 0n], __th_32);
  const __th_34 = cons([sym("lbl"), ".Lr5a_jdb_n2"], __th_33);
  const __th_35 = cons([sym("ldr-x"), 7n, 31n, 616n], __th_34);
  const __th_36 = cons([sym("add-i"), 7n, 7n, 1n], __th_35);
  const __th_37 = cons([sym("str-x"), 7n, 31n, 616n], __th_36);
  const __th_38 = cons([sym("cmp-r"), 7n, 0n], __th_37);
  const __th_39 = cons([sym("bcond"), "lo", ".Lr5a_jdb_lp"], __th_38);
  const __th_40 = cons([sym("add-i"), 26n, 26n, 1n], __th_39);
  const __th_41 = cons([sym("b"), ".Lr5a_jdm_lp"], __th_40);
  const __th_42 = cons([sym("lbl"), ".Lr5a_jd_rb"], __th_41);
  const __th_43 = cons([sym("ldr-x"), 22n, 31n, 544n], __th_42);
  const __th_44 = cons([sym("ldr-x"), 24n, 31n, 552n], __th_43);
  const __th_45 = cons([sym("ldr-x"), 25n, 31n, 560n], __th_44);
  const __th_46 = cons([sym("ldr-x"), 0n, 31n, 568n], __th_45);
  const __th_47 = cons([sym("str-x"), 0n, 31n, 592n], __th_46);
  const __th_48 = cons([sym("ldr-x"), 0n, 31n, 576n], __th_47);
  const __th_49 = cons([sym("str-x"), 0n, 31n, 600n], __th_48);
  const __th_50 = cons([sym("ldr-x"), 0n, 31n, 584n], __th_49);
  const __th_51 = cons([sym("str-x"), 0n, 31n, 608n], __th_50);
  const __th_52 = cons([sym("movz"), 7n, 1n, 0n], __th_51);
  const __th_53 = cons([sym("b"), ".Lr5a_jd_fn"], __th_52);
  const __th_54 = cons([sym("lbl"), ".Lr5a_jd_ok"], __th_53);
  const __th_55 = cons([sym("movz"), 7n, 0n, 0n], __th_54);
  const __th_56 = cons([sym("lbl"), ".Lr5a_jd_fn"], __th_55);
  const __th_57 = cons([sym("cbnz"), 25n, ".Lr5a_jdo_sh"], __th_56);
  const __th_58 = cons([sym("movz"), 24n, 0n, 0n], __th_57);
  const __th_59 = cons([sym("b"), ".Lr5a_jdo_dn"], __th_58);
  const __th_60 = cons([sym("lbl"), ".Lr5a_jdo_sh"], __th_59);
  const __th_61 = cons([sym("movz"), 1n, 64n, 0n], __th_60);
  const __th_62 = cons([sym("sub-r"), 1n, 1n, 25n], __th_61);
  const __th_63 = cons([sym("lsrv"), 24n, 24n, 1n], __th_62);
  const __th_64 = cons([sym("lbl"), ".Lr5a_jdo_dn"], __th_63);
  const __th_65 = cons([sym("ldr-x"), 8n, 31n, 528n], __th_64);
  const __th_66 = cons([sym("sub-r"), 22n, 22n, 20n], __th_65);
  const __th_67 = cons([sym("str-x"), 22n, 8n, 0n], __th_66);
  const __th_68 = cons([sym("str-x"), 24n, 8n, 8n], __th_67);
  const __th_69 = cons([sym("str-x"), 25n, 8n, 16n], __th_68);
  const __th_70 = cons([sym("ldr-x"), 0n, 31n, 592n], __th_69);
  const __th_71 = cons([sym("str-x"), 0n, 8n, 24n], __th_70);
  const __th_72 = cons([sym("ldr-x"), 0n, 31n, 600n], __th_71);
  const __th_73 = cons([sym("str-x"), 0n, 8n, 32n], __th_72);
  const __th_74 = cons([sym("ldr-x"), 0n, 31n, 608n], __th_73);
  const __th_75 = cons([sym("str-x"), 0n, 8n, 40n], __th_74);
  const __th_76 = cons([sym("str-x"), 26n, 8n, 48n], __th_75);
  const __th_77 = cons([sym("str-x"), 7n, 8n, 56n], __th_76);
  const __th_78 = cons([sym("ldr-x"), 19n, 31n, 680n], __th_77);
  const __th_79 = cons([sym("ldr-x"), 20n, 31n, 688n], __th_78);
  const __th_80 = cons([sym("ldr-x"), 21n, 31n, 696n], __th_79);
  const __th_81 = cons([sym("ldr-x"), 22n, 31n, 704n], __th_80);
  const __th_82 = cons([sym("ldr-x"), 23n, 31n, 712n], __th_81);
  const __th_83 = cons([sym("ldr-x"), 24n, 31n, 720n], __th_82);
  const __th_84 = cons([sym("ldr-x"), 25n, 31n, 728n], __th_83);
  const __th_85 = cons([sym("ldr-x"), 26n, 31n, 736n], __th_84);
  const __th_86 = cons([sym("add-i"), 31n, 31n, 768n], __th_85);
  const __th_87 = cons([sym("movz"), 0n, 1n, 0n], __th_86);
  return cons([sym("b"), ".Lr5a_jd_r"], __th_87);
}

/** Emit inline NEON 16x16 RGB24 -> 384B L1 stack [sp+640..1023] (Y[256]|Cb[64]|Cr[64]) for flt 15 mode=11. */
// local
function xaR5aJencRgb16(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaR5aHoistRgbYcc(__th_1);
  const __th_3 = cons([sym("add-r-lsl"), 6n, 26n, 26n, 1n], __th_2);
  const __th_4 = cons([sym("add-r-lsl"), 6n, 20n, 6n, 4n], __th_3);
  const __th_5 = cons([sym("ldr-x"), 8n, 31n, 1032n], __th_4);
  const __th_6 = cons([sym("add-i"), 9n, 31n, 640n], __th_5);
  const __th_7 = cons([sym("add-i"), 10n, 31n, 896n], __th_6);
  const __th_8 = cons([sym("add-i"), 11n, 31n, 960n], __th_7);
  const __th_9 = cons([sym("movz"), 12n, 8n, 0n], __th_8);
  const __th_10 = cons([sym("lbl"), ".Lr5a_r16lp"], __th_9);
  const __th_11 = cons([sym("raw-u32"), 1279279296n], __th_10);
  const __th_12 = xaR5aYccRow8(null, 16n, __th_11);
  const __th_13 = xaR5aYccRow8(true, 16n, __th_12);
  const __th_14 = cons([sym("str-q"), 6n, 9n, 0n], __th_13);
  const __th_15 = cons([sym("str-q"), 7n, 31n, 0n], __th_14);
  const __th_16 = cons([sym("add-r"), 6n, 6n, 8n], __th_15);
  const __th_17 = cons([sym("raw-u32"), 1279279296n], __th_16);
  const __th_18 = xaR5aYccRow8(null, 48n, __th_17);
  const __th_19 = xaR5aYccRow8(true, 48n, __th_18);
  const __th_20 = cons([sym("str-q"), 6n, 9n, 16n], __th_19);
  const __th_21 = cons([sym("str-q"), 7n, 31n, 32n], __th_20);
  const __th_22 = cons([sym("add-r"), 6n, 6n, 8n], __th_21);
  const __th_23 = cons([sym("add-i"), 9n, 9n, 32n], __th_22);
  const __th_24 = cons([sym("movz"), 13n, 0n, 0n], __th_23);
  const __th_25 = cons([sym("lbl"), ".Lr5a_r16c"], __th_24);
  const __th_26 = cons([sym("add-i"), 14n, 31n, 0n], __th_25);
  const __th_27 = cons([sym("add-r-lsl"), 14n, 14n, 13n, 1n], __th_26);
  const __th_28 = cons([sym("ldr-b"), 0n, 14n, 0n], __th_27);
  const __th_29 = cons([sym("ldr-b"), 1n, 14n, 1n], __th_28);
  const __th_30 = cons([sym("add-r"), 0n, 0n, 1n], __th_29);
  const __th_31 = cons([sym("ldr-b"), 1n, 14n, 32n], __th_30);
  const __th_32 = cons([sym("add-r"), 0n, 0n, 1n], __th_31);
  const __th_33 = cons([sym("ldr-b"), 1n, 14n, 33n], __th_32);
  const __th_34 = cons([sym("add-r"), 0n, 0n, 1n], __th_33);
  const __th_35 = cons([sym("ubfm"), 1n, 13n, 0n, 0n], __th_34);
  const __th_36 = cons([sym("add-i"), 1n, 1n, 1n], __th_35);
  const __th_37 = cons([sym("add-r"), 0n, 0n, 1n], __th_36);
  const __th_38 = cons([sym("ubfm"), 0n, 0n, 2n, 63n], __th_37);
  const __th_39 = cons([sym("str-rb"), 0n, 10n, 13n, 0n], __th_38);
  const __th_40 = cons([sym("ldr-b"), 0n, 14n, 16n], __th_39);
  const __th_41 = cons([sym("ldr-b"), 1n, 14n, 17n], __th_40);
  const __th_42 = cons([sym("add-r"), 0n, 0n, 1n], __th_41);
  const __th_43 = cons([sym("ldr-b"), 1n, 14n, 48n], __th_42);
  const __th_44 = cons([sym("add-r"), 0n, 0n, 1n], __th_43);
  const __th_45 = cons([sym("ldr-b"), 1n, 14n, 49n], __th_44);
  const __th_46 = cons([sym("add-r"), 0n, 0n, 1n], __th_45);
  const __th_47 = cons([sym("ubfm"), 1n, 13n, 0n, 0n], __th_46);
  const __th_48 = cons([sym("add-i"), 1n, 1n, 1n], __th_47);
  const __th_49 = cons([sym("add-r"), 0n, 0n, 1n], __th_48);
  const __th_50 = cons([sym("ubfm"), 0n, 0n, 2n, 63n], __th_49);
  const __th_51 = cons([sym("str-rb"), 0n, 11n, 13n, 0n], __th_50);
  const __th_52 = cons([sym("add-i"), 13n, 13n, 1n], __th_51);
  const __th_53 = cons([sym("cmp-i"), 13n, 8n], __th_52);
  const __th_54 = cons([sym("bcond"), "lo", ".Lr5a_r16c"], __th_53);
  const __th_55 = cons([sym("add-i"), 10n, 10n, 8n], __th_54);
  const __th_56 = cons([sym("add-i"), 11n, 11n, 8n], __th_55);
  const __th_57 = cons([sym("sub-i"), 12n, 12n, 1n], __th_56);
  const __th_58 = cons([sym("cbnz"), 12n, ".Lr5a_r16lp"], __th_57);
  return cons([sym("b"), ".Lr5a_je_nrgb"], __th_58);
}

/** Emit inline NEON 8x8 RGB24 -> 192B L1 stack [sp+640..831] (Y[64]|Cb[64]|Cr[64]) for flt 15 mode=13 (exact 24B/row ld3!). */
// local
function xaR5aJencRgb8(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".Lr5a_je_rgb8"], __th_1);
  const __th_3 = xaR5aHoistRgbYcc(__th_2);
  const __th_4 = cons([sym("add-r-lsl"), 6n, 26n, 26n, 1n], __th_3);
  const __th_5 = cons([sym("add-r-lsl"), 6n, 20n, 6n, 3n], __th_4);
  const __th_6 = cons([sym("ldr-x"), 8n, 31n, 1032n], __th_5);
  const __th_7 = cons([sym("add-i"), 9n, 31n, 640n], __th_6);
  const __th_8 = cons([sym("add-i"), 10n, 31n, 704n], __th_7);
  const __th_9 = cons([sym("add-i"), 11n, 31n, 768n], __th_8);
  const __th_10 = cons([sym("movz"), 12n, 8n, 0n], __th_9);
  const __th_11 = cons([sym("lbl"), ".Lr5a_r8lp"], __th_10);
  const __th_12 = cons([sym("raw-u32"), 205537472n], __th_11);
  const __th_13 = cons(xaR4aR2(789095424n, 3n, 0n), __th_12);
  const __th_14 = cons(xaR4aR2(789095424n, 4n, 1n), __th_13);
  const __th_15 = cons(xaR4aR2(789095424n, 5n, 2n), __th_14);
  const __th_16 = xaR5aYcc4Half(null, __th_15);
  const __th_17 = xaR5aYcc4Half(true, __th_16);
  const __th_18 = cons(xaR4aR2(773924864n, 6n, 28n), __th_17);
  const __th_19 = cons([sym("str-d"), 6n, 9n, 0n], __th_18);
  const __th_20 = cons(xaR4aR2(773924864n, 7n, 29n), __th_19);
  const __th_21 = cons([sym("str-d"), 7n, 10n, 0n], __th_20);
  const __th_22 = cons(xaR4aR2(773924864n, 3n, 30n), __th_21);
  const __th_23 = cons([sym("str-d"), 3n, 11n, 0n], __th_22);
  const __th_24 = cons([sym("add-r"), 6n, 6n, 8n], __th_23);
  const __th_25 = cons([sym("add-i"), 9n, 9n, 8n], __th_24);
  const __th_26 = cons([sym("add-i"), 10n, 10n, 8n], __th_25);
  const __th_27 = cons([sym("add-i"), 11n, 11n, 8n], __th_26);
  const __th_28 = cons([sym("sub-i"), 12n, 12n, 1n], __th_27);
  const __th_29 = cons([sym("cbnz"), 12n, ".Lr5a_r8lp"], __th_28);
  return cons([sym("b"), ".Lr5a_je_nrgb"], __th_29);
}

/** Emit AArch64 NEON `flt 15 mode=0/1/11/12/13` fused JPEG fast encoder (Gray8, Y420, RGB24->Y420, Y444, RGB24->Y444). */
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
    const __th_44 = cons([sym("cmp-i"), 0n, 13n], __th_43);
    const __th_45 = cons([sym("bcond"), "eq", ".Lr5a_je_rgb8"], __th_44);
    const __th_46 = cons([sym("cmp-i"), 0n, 11n], __th_45);
    return cons([sym("bcond"), "ne", ".Lr5a_je_nrgb"], __th_46);
  })();
  const a1 = (() => {
    const __th_1 = xaR5aJencRgb8(xaR5aJencRgb16(a0));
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
    const __th_15 = cons([sym("cmp-i"), 5n, 12n], __th_14);
    const __th_16 = cons([sym("bcond"), "eq", ".Lr5a_jeb_s2"], __th_15);
    const __th_17 = cons([sym("cmp-i"), 5n, 13n], __th_16);
    const __th_18 = cons([sym("bcond"), "eq", ".Lr5a_jeb_r8"], __th_17);
    const __th_19 = cons([sym("cmp-i"), 5n, 11n], __th_18);
    const __th_20 = cons([sym("bcond"), "eq", ".Lr5a_jeb_r16"], __th_19);
    const __th_21 = cons([sym("ldr-x"), 8n, 31n, 1032n], __th_20);
    const __th_22 = cons([sym("cmp-i"), 7n, 4n], __th_21);
    const __th_23 = cons([sym("bcond"), "hs", ".Lr5a_jeb_s1c"], __th_22);
    const __th_24 = cons([sym("add-r-lsl"), 6n, 20n, 26n, 4n], __th_23);
    const __th_25 = cons([sym("ubfm"), 0n, 7n, 0n, 0n], __th_24);
    const __th_26 = cons([sym("add-r-lsl"), 6n, 6n, 0n, 3n], __th_25);
    const __th_27 = cons([sym("cmp-i"), 7n, 2n], __th_26);
    const __th_28 = cons([sym("bcond"), "lo", ".Lr5a_jeb_s1y"], __th_27);
    const __th_29 = cons([sym("add-r-lsl"), 6n, 6n, 8n, 3n], __th_28);
    const __th_30 = cons([sym("lbl"), ".Lr5a_jeb_s1y"], __th_29);
    const __th_31 = cons([sym("movz"), 0n, 0n, 0n], __th_30);
    const __th_32 = cons([sym("str-x"), 0n, 31n, 1064n], __th_31);
    const __th_33 = cons([sym("b"), ".Lr5a_jeb_ld"], __th_32);
    const __th_34 = cons([sym("lbl"), ".Lr5a_jeb_s1c"], __th_33);
    const __th_35 = cons([sym("add-r-lsl"), 6n, 20n, 26n, 3n], __th_34);
    const __th_36 = cons([sym("add-r-lsl"), 6n, 6n, 8n, 4n], __th_35);
    const __th_37 = cons([sym("cmp-i"), 7n, 4n], __th_36);
    const __th_38 = cons([sym("bcond"), "eq", ".Lr5a_jeb_s1cb"], __th_37);
    const __th_39 = cons([sym("add-r-lsl"), 6n, 6n, 8n, 2n], __th_38);
    const __th_40 = cons([sym("lbl"), ".Lr5a_jeb_s1cb"], __th_39);
    const __th_41 = cons([sym("ubfm"), 8n, 8n, 1n, 63n], __th_40);
    const __th_42 = cons([sym("sub-i"), 0n, 7n, 3n], __th_41);
    const __th_43 = cons([sym("str-x"), 0n, 31n, 1064n], __th_42);
    const __th_44 = cons([sym("b"), ".Lr5a_jeb_ld"], __th_43);
    const __th_45 = cons([sym("lbl"), ".Lr5a_jeb_s2"], __th_44);
    const __th_46 = cons([sym("ldr-x"), 8n, 31n, 1032n], __th_45);
    const __th_47 = cons([sym("add-r-lsl"), 6n, 20n, 26n, 3n], __th_46);
    const __th_48 = cons([sym("cbz"), 7n, ".Lr5a_jeb_s2g"], __th_47);
    const __th_49 = cons([sym("add-r-lsl"), 6n, 6n, 8n, 3n], __th_48);
    const __th_50 = cons([sym("cmp-i"), 7n, 1n], __th_49);
    const __th_51 = cons([sym("bcond"), "eq", ".Lr5a_jeb_s2g"], __th_50);
    const __th_52 = cons([sym("add-r-lsl"), 6n, 6n, 8n, 3n], __th_51);
    const __th_53 = cons([sym("lbl"), ".Lr5a_jeb_s2g"], __th_52);
    const __th_54 = cons([sym("str-x"), 7n, 31n, 1064n], __th_53);
    const __th_55 = cons([sym("b"), ".Lr5a_jeb_ld"], __th_54);
    const __th_56 = cons([sym("lbl"), ".Lr5a_jeb_r8"], __th_55);
    const __th_57 = cons([sym("add-i"), 6n, 31n, 640n], __th_56);
    const __th_58 = cons([sym("add-r-lsl"), 6n, 6n, 7n, 6n], __th_57);
    const __th_59 = cons([sym("movz"), 8n, 8n, 0n], __th_58);
    const __th_60 = cons([sym("str-x"), 7n, 31n, 1064n], __th_59);
    const __th_61 = cons([sym("b"), ".Lr5a_jeb_ld"], __th_60);
    const __th_62 = cons([sym("lbl"), ".Lr5a_jeb_r16"], __th_61);
    const __th_63 = cons([sym("cmp-i"), 7n, 4n], __th_62);
    const __th_64 = cons([sym("bcond"), "hs", ".Lr5a_jeb_r16c"], __th_63);
    const __th_65 = cons([sym("add-i"), 6n, 31n, 640n], __th_64);
    const __th_66 = cons([sym("ubfm"), 0n, 7n, 0n, 0n], __th_65);
    const __th_67 = cons([sym("add-r-lsl"), 6n, 6n, 0n, 3n], __th_66);
    const __th_68 = cons([sym("cmp-i"), 7n, 2n], __th_67);
    const __th_69 = cons([sym("bcond"), "lo", ".Lr5a_jeb_r16y"], __th_68);
    const __th_70 = cons([sym("add-i"), 6n, 6n, 128n], __th_69);
    const __th_71 = cons([sym("lbl"), ".Lr5a_jeb_r16y"], __th_70);
    const __th_72 = cons([sym("movz"), 8n, 16n, 0n], __th_71);
    const __th_73 = cons([sym("movz"), 0n, 0n, 0n], __th_72);
    const __th_74 = cons([sym("str-x"), 0n, 31n, 1064n], __th_73);
    const __th_75 = cons([sym("b"), ".Lr5a_jeb_ld"], __th_74);
    const __th_76 = cons([sym("lbl"), ".Lr5a_jeb_r16c"], __th_75);
    const __th_77 = cons([sym("add-i"), 6n, 31n, 896n], __th_76);
    const __th_78 = cons([sym("cmp-i"), 7n, 4n], __th_77);
    const __th_79 = cons([sym("bcond"), "eq", ".Lr5a_jeb_r16cb"], __th_78);
    const __th_80 = cons([sym("add-i"), 6n, 6n, 64n], __th_79);
    const __th_81 = cons([sym("lbl"), ".Lr5a_jeb_r16cb"], __th_80);
    const __th_82 = cons([sym("movz"), 8n, 8n, 0n], __th_81);
    const __th_83 = cons([sym("sub-i"), 0n, 7n, 3n], __th_82);
    const __th_84 = cons([sym("str-x"), 0n, 31n, 1064n], __th_83);
    const __th_85 = cons([sym("lbl"), ".Lr5a_jeb_ld"], __th_84);
    return xaR5aJencLd8x8Neon(__th_85);
  })();
  const a2 = xaR5aFdctPassOnto(a1, ".Lr5a_jfp1", 256n, 0n, null);
  const a3 = xaR5aTrnQuad(xaR5aTrnQuad(xaR5aTrnQuad(xaR5aTrnQuad(a2, 0n, 256n), 16n, 384n), 128n, 272n), 144n, 400n);
  const a4 = xaR5aFdctPassOnto(a3, ".Lr5a_jfp2", 256n, 0n, true);
  const __th_1 = (() => {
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
  const __th_2 = xaR5aJencHuff(__th_1);
  return xaR5aJencRowEpilogue(__th_2);
}

/** Top-level AArch64 NEON color leaf (`rt_r5_color_hw`: flt 9/10/11 row & strip color kernels). */
// local
function xaR5aColorIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("ubfm"), 15n, 0n, 12n, 63n], __th_1);
      const __th_3 = cons([sym("ubfm"), 5n, 0n, 4n, 7n], __th_2);
      const __th_4 = cons([sym("ubfm"), 0n, 0n, 0n, 3n], __th_3);
      const __th_5 = xaR5aColorRowOnto(__th_4);
      const __th_6 = xaR5aColorRgb420Onto(__th_5);
      const __th_7 = xaR5aColorOnto(__th_6);
      const __th_8 = cons([sym("lbl"), ".Lr5a_col_z"], __th_7);
      const __th_9 = cons([sym("movz"), 0n, 0n, 0n], __th_8);
      const __th_10 = cons([sym("lbl"), ".Lr5a_col_r"], __th_9);
      const __th_11 = cons([sym("str-x"), 31n, 28n, 224n], __th_10);
      return cons([sym("ret")], __th_11);
    })()
  );
}

/** Top-level AArch64 NEON baseline/scaled JPEG decoder leaf (`rt_r5_jdec_hw`: flt 16 modes 0..6). */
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

/** Top-level AArch64 NEON fused JPEG encoder leaf (`rt_r5_jenc_hw`: flt 15 modes 0/1/11/12/13). */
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
      const __th_9 = cons([sym("cmp-i"), 5n, 12n], __th_8);
      const __th_10 = cons([sym("bcond"), "eq", ".Lr5a_jenc_row"], __th_9);
      const __th_11 = cons([sym("cmp-i"), 5n, 13n], __th_10);
      const __th_12 = cons([sym("bcond"), "eq", ".Lr5a_jenc_row"], __th_11);
      const __th_13 = cons([sym("cmp-i"), 5n, 11n], __th_12);
      const __th_14 = cons([sym("bcond"), "ne", ".Lr5a_je_z"], __th_13);
      const __th_15 = xaR5aJencRowOnto(__th_14);
      const __th_16 = cons([sym("lbl"), ".Lr5a_je_z"], __th_15);
      const __th_17 = cons([sym("movz"), 0n, 0n, 0n], __th_16);
      const __th_18 = cons([sym("lbl"), ".Lr5a_je_r"], __th_17);
      const __th_19 = cons([sym("str-x"), 31n, 28n, 224n], __th_18);
      return cons([sym("ret")], __th_19);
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

