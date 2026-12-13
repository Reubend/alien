// [Alien pure view (ts) | 111 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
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

/** Pack a list of byte integers into a raw byte string. */
// local
function xaR5xBytes(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaR5xBytes(tail(bs), cons(bytesByte(head(bs)), acc));
  }
}

/** Emit raw x86-64 machine-code bytes onto an xa-asm accumulator. */
// local
function xaR5xRaw(acc: unknown, bs: unknown): unknown {
  return xaAsm(acc, ascii(xaR5xBytes(bs, null)));
}

/** Compute optional REX prefix (0 if unneeded) for (reg, rm). */
// local
function xaR5xRex(reg: unknown, rm: unknown): unknown {
  const r = ((reg >= 8n) ? 4n : 0n);
  const b = ((rm >= 8n) ? 1n : 0n);
  if (((r === 0n) && (b === 0n))) {
    return 0n;
  } else {
    return (64n + r + b);
  }
}

/** Compute reg-reg ModRM byte. */
// local
function xaR5xMrm(reg: unknown, rm: unknown): unknown {
  return (192n + (al_mod(reg, 8n) * 8n) + al_mod(rm, 8n));
}

/** Emit legacy `66 [REX] 0F opc dst, src` (reg-reg). */
export function xaR5xSse2(acc: unknown, opc: unknown, dst: unknown, src: unknown): unknown {
  const rex = xaR5xRex(dst, src);
  const m = xaR5xMrm(dst, src);
  return xaR5xRaw(acc, ((rex === 0n) ? [102n, 15n, opc, m] : [102n, rex, 15n, opc, m]));
}

/** Emit legacy `66 [REX] 0F 38 opc dst, src` (SSSE3 reg-reg, e.g. pshufb=0, pabsw=29). */
// local
function xaR5xSse38(acc: unknown, opc: unknown, dst: unknown, src: unknown): unknown {
  const rex = xaR5xRex(dst, src);
  const m = xaR5xMrm(dst, src);
  return xaR5xRaw(acc, ((rex === 0n) ? [102n, 15n, 56n, opc, m] : [102n, rex, 15n, 56n, opc, m]));
}

/** Emit legacy `66 [REX.B] 0F opc /ext dst, imm8` (e.g. psrlw=113/2, psraw=113/4, psrad=114/4). */
// local
function xaR5xSseImm(acc: unknown, opc: unknown, ext: unknown, dst: unknown, imm: unknown): unknown {
  const rex = xaR5xRex(0n, dst);
  const m = xaR5xMrm(ext, dst);
  return xaR5xRaw(acc, ((rex === 0n) ? [102n, 15n, opc, m, imm] : [102n, rex, 15n, opc, m, imm]));
}

/** Emit legacy `pfx [REX] 0F opc xmm/[base + disp8]` (base != rsp/rbp/r12/r13; disp=0 uses mod=0). */
// local
function xaR5xXmmMem(acc: unknown, pfx: unknown, opc: unknown, xmm: unknown, base: unknown, disp: unknown): unknown {
  const rex = xaR5xRex(xmm, base);
  const m0 = ((al_mod(xmm, 8n) * 8n) + al_mod(base, 8n));
  const d = al_mod((disp + 256n), 256n);
  const m = ((disp === 0n) ? m0 : (64n + m0));
  const tail_2 = ((disp === 0n) ? [m] : [m, d]);
  return xaR5xRaw(acc, (
    (rex === 0n)
      ? cons(pfx, cons(15n, cons(opc, tail_2)))
      : cons(pfx, cons(rex, cons(15n, cons(opc, tail_2))))
  ));
}

/** Emit legacy `movd xmm, [base + disp8]` (base != rsp/rbp/r12/r13; disp=0 uses mod=0). */
// local
function xaR5xMovdXm(acc: unknown, xmm: unknown, base: unknown, disp: unknown): unknown {
  return xaR5xXmmMem(acc, 102n, 110n, xmm, base, disp);
}

/** Emit legacy `movd [base + disp8], xmm` (base != rsp/rbp/r12/r13). */
// local
function xaR5xMovdMx(acc: unknown, base: unknown, disp: unknown, xmm: unknown): unknown {
  return xaR5xXmmMem(acc, 102n, 126n, xmm, base, disp);
}

/** Emit legacy `movq xmm, [base + disp8]` (`F3 [REX] 0F 7E`, base != rsp/rbp/r12/r13). */
// local
function xaR5xMovqXm(acc: unknown, xmm: unknown, base: unknown, disp: unknown): unknown {
  return xaR5xXmmMem(acc, 243n, 126n, xmm, base, disp);
}

/** Emit legacy `movq [base + disp8], xmm` (`66 [REX] 0F D6`, base != rsp/rbp/r12/r13). */
export function xaR5xMovqMx(acc: unknown, base: unknown, disp: unknown, xmm: unknown): unknown {
  return xaR5xXmmMem(acc, 102n, 214n, xmm, base, disp);
}

/** Emit exact 16-bit store `mov [base + disp8], r16` (r < 8, base != rsp/rbp/r12/r13). */
// local
function xaR5xSt16(acc: unknown, base: unknown, disp: unknown, r: unknown): unknown {
  const rex = xaR5xRex(r, base);
  const m0 = ((al_mod(r, 8n) * 8n) + al_mod(base, 8n));
  const d = al_mod((disp + 256n), 256n);
  if ((disp === 0n)) {
    return xaR5xRaw(acc, ((rex === 0n) ? [102n, 137n, m0] : [102n, rex, 137n, m0]));
  } else {
    return xaR5xRaw(acc, ((rex === 0n) ? [102n, 137n, (64n + m0), d] : [102n, rex, 137n, (64n + m0), d]));
  }
}

/** Emit exact 3-byte store of low 24 bits of eax into [base + 0..2] (base != rsp/rbp/r12/r13). */
// local
function xaR5xSt3Eax(acc: unknown, base: unknown): unknown {
  return xaAsm(xaR5xSt16(acc, base, 0n, 0n), shrRi(0n, 16n), movMr8(base, 2n, 0n));
}

/** Emit 3-byte VEX memory instruction (`[base + disp]`, handles all 16 GPRs including rsp/rbp/r12/r13). */
// local
function xaR5xVmem(acc: unknown, mmmmm: unknown, l: unknown, pp: unknown, opc: unknown, reg: unknown, base: unknown, disp: unknown): unknown {
  const rInv = ((reg >= 8n) ? 0n : 128n);
  const bInv = ((base >= 8n) ? 0n : 32n);
  const b1 = (rInv + 64n + bInv + mmmmm);
  const b2 = (120n + (l * 4n) + pp);
  const b3 = al_mod(base, 8n);
  const sib = al_bool((b3 === 4n));
  const d0 = (al_bool((disp === 0n)) && al_bool((!(b3 === 5n))));
  const d8 = (al_bool((!al_truthy(d0))) && (al_bool((disp >= -128n)) && al_bool((disp <= 127n))));
  const modb = (al_truthy(d0) ? 0n : (al_truthy(d8) ? 64n : 128n));
  const mrm = (modb + (al_mod(reg, 8n) * 8n) + b3);
  const u32 = ((disp < 0n) ? (disp + 4294967296n) : disp);
  const tail_2 = (al_truthy(d0) ? null : (al_truthy(d8) ? [al_mod((disp + 256n), 256n)] : [
    al_mod(u32, 256n),
    al_mod(al_div(u32, 256n), 256n),
    al_mod(al_div(u32, 65536n), 256n),
    al_mod(al_div(u32, 16777216n), 256n)
  ]));
  const ms = (al_truthy(sib) ? cons(mrm, cons(36n, tail_2)) : cons(mrm, tail_2));
  return xaR5xRaw(acc, cons(196n, cons(b1, cons(b2, cons(opc, ms)))));
}

/** Emit 8-pixel IJG YCbCr->RGB24/RGBA32 AVX2 body (ymm0=Y, ymm1=Cb, ymm2=Cr, r9=bpp, rsi=dp; advances rsi). */
// local
function xaR5xIjgYccBody(acc: unknown, lblA: unknown, lblD: unknown): unknown {
  const a0 = xaR5xVex(xaR5xVex(acc, 1n, 0n, 1n, 1n, 250n, 1n, 8n, -1n), 1n, 0n, 1n, 2n, 250n, 2n, 8n, -1n);
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a0, 2n, 0n, 1n, 2n, 64n, 3n, 10n, -1n), 1n, 0n, 1n, 3n, 254n, 3n, 9n, -1n), 1n, 0n, 1n, 3n, 114n, 4n, 3n, 16n), 1n, 0n, 1n, 3n, 254n, 3n, 0n, -1n);
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a1, 2n, 0n, 1n, 1n, 64n, 4n, 11n, -1n), 2n, 0n, 1n, 2n, 64n, 5n, 12n, -1n), 1n, 0n, 1n, 4n, 254n, 4n, 5n, -1n), 1n, 0n, 1n, 4n, 254n, 4n, 9n, -1n), 1n, 0n, 1n, 4n, 114n, 4n, 4n, 16n), 1n, 0n, 1n, 4n, 254n, 4n, 0n, -1n);
  const a3 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a2, 2n, 0n, 1n, 1n, 64n, 5n, 13n, -1n), 1n, 0n, 1n, 5n, 254n, 5n, 9n, -1n), 1n, 0n, 1n, 5n, 114n, 4n, 5n, 16n), 1n, 0n, 1n, 5n, 254n, 5n, 0n, -1n);
  const a4 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a3, 1n, 0n, 1n, 6n, 239n, 6n, 6n, -1n), 2n, 0n, 1n, 3n, 61n, 3n, 6n, -1n), 2n, 0n, 1n, 3n, 57n, 3n, 14n, -1n), 2n, 0n, 1n, 4n, 61n, 4n, 6n, -1n), 2n, 0n, 1n, 4n, 57n, 4n, 14n, -1n), 2n, 0n, 1n, 5n, 61n, 5n, 6n, -1n), 2n, 0n, 1n, 5n, 57n, 5n, 14n, -1n);
  const a5 = xaAsm(
    xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a4, 1n, 0n, 1n, 4n, 114n, 6n, 4n, 8n), 1n, 0n, 1n, 5n, 114n, 6n, 5n, 16n), 1n, 0n, 1n, 3n, 235n, 3n, 4n, -1n), 1n, 0n, 1n, 3n, 235n, 3n, 5n, -1n),
    cmpRi(9n, 4n),
    jcc("e", lblA)
  );
  const a6 = xaR5xVmem(xaR5xVex(xaR5xVmem(xaR5xVex(a5, 2n, 0n, 1n, 3n, 0n, 3n, 15n, -1n), 1n, 0n, 2n, 127n, 3n, 6n, 0n), 3n, 0n, 1n, 0n, 57n, 3n, 4n, 1n), 1n, 0n, 2n, 127n, 4n, 6n, 12n);
  const a7 = xaAsm(a6, addRi(6n, 24n), jmp(lblD), label(lblA));
  const a8 = xaR5xVex(a7, 1n, 0n, 1n, 3n, 235n, 3n, 15n, -1n);
  return xaAsm(a8, vmovdquMy(6n, 0n, 3n), addRi(6n, 32n), label(lblD));
}

/**
 * Emit 8-pair (16-pixel) fancy h2v2 (9:3:3:1) chroma upsample from [b0-1..b0+8] & [b1-1..b1+8] into 16x i16 in `ymm dst`.
 * Uses 4 loads + vpslldq/vpalignr to derive s_cur from s_prev/s_next (0 mid loads!), only xmm3..xmm7 scratch.
 */
// local
function xaR5xUp42016(acc: unknown, dst: unknown, b0: unknown, b1: unknown): unknown {
  const a0 = xaR5xVmem(xaR5xVmem(acc, 2n, 0n, 1n, 48n, 3n, b0, -1n), 2n, 0n, 1n, 48n, 6n, b1, -1n);
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(a0, 1n, 0n, 0n, 3n, 253n, 7n, 3n, -1n), 1n, 0n, 0n, 7n, 253n, 7n, 3n, -1n), 1n, 0n, 0n, 7n, 253n, 3n, 6n, -1n);
  const a4 = xaR5xVmem(xaR5xVmem(a1, 2n, 0n, 1n, 48n, 5n, b0, 1n), 2n, 0n, 1n, 48n, 6n, b1, 1n);
  const a5 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a4, 1n, 0n, 0n, 5n, 253n, 7n, 5n, -1n), 1n, 0n, 0n, 7n, 253n, 7n, 5n, -1n), 1n, 0n, 0n, 7n, 253n, 5n, 6n, -1n), 1n, 0n, 0n, 4n, 115n, 7n, 3n, 12n), 3n, 0n, 0n, 5n, 15n, 4n, 4n, 14n);
  const a6 = xaR5xVex(xaR5xVex(a5, 1n, 0n, 0n, 4n, 253n, 6n, 4n, -1n), 1n, 0n, 0n, 6n, 253n, 6n, 4n, -1n);
  const a7 = xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xVex(a6, 1n, 0n, 0n, 6n, 253n, 7n, 3n, -1n), 1n, 0n, 2n, 111n, 4n, 4n, 0n), 1n, 0n, 0n, 7n, 253n, 7n, 4n, -1n), 1n, 0n, 0n, 7n, 113n, 2n, 7n, 4n);
  const a8 = xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xVex(a7, 1n, 0n, 0n, 6n, 253n, 6n, 5n, -1n), 1n, 0n, 2n, 111n, 4n, 4n, 16n), 1n, 0n, 0n, 6n, 253n, 6n, 4n, -1n), 1n, 0n, 0n, 6n, 113n, 2n, 6n, 4n);
  return xaR5xVex(xaR5xVex(xaR5xVex(a8, 1n, 0n, 0n, 7n, 97n, 3n, 6n, -1n), 1n, 0n, 0n, 7n, 105n, 4n, 6n, -1n), 3n, 0n, 1n, 3n, 56n, dst, 4n, 1n);
}

/**
 * Emit 16-pixel 16-bit AVX2 IJG YCbCr->RGB24 body (ymm0=Y u16[16], ymm1=Cb u16[16], ymm2=Cr u16[16], rsi=dp; advances rsi+=48).
 * Constants: ymm8=128 (i16), ymm9=16384 (i32), ymm10=13173 (i16), ymm11=25297 (i16), ymm12=(-11277,-23401) (i16 pairs),
 * ymm13=rg0, ymm14=b0, [rsp+64]=rg1(32B), [rsp+96]=b1(32B). Exact bit-for-bit IJG parity!
 */
// local
function xaR5xIjgYcc16Rgb24(acc: unknown): unknown {
  const a0 = xaR5xVex(xaR5xVex(acc, 1n, 0n, 1n, 1n, 249n, 1n, 8n, -1n), 1n, 0n, 1n, 2n, 249n, 2n, 8n, -1n);
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(a0, 2n, 0n, 1n, 2n, 11n, 3n, 10n, -1n), 1n, 0n, 1n, 3n, 253n, 3n, 2n, -1n), 1n, 0n, 1n, 3n, 253n, 3n, 0n, -1n);
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(a1, 2n, 0n, 1n, 1n, 11n, 5n, 11n, -1n), 1n, 0n, 1n, 5n, 253n, 5n, 1n, -1n), 1n, 0n, 1n, 5n, 253n, 5n, 0n, -1n);
  const a3 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a2, 1n, 0n, 1n, 1n, 97n, 6n, 2n, -1n), 1n, 0n, 1n, 1n, 105n, 7n, 2n, -1n), 1n, 0n, 1n, 6n, 245n, 6n, 12n, -1n), 1n, 0n, 1n, 7n, 245n, 7n, 12n, -1n);
  const a4 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a3, 1n, 0n, 1n, 6n, 254n, 6n, 9n, -1n), 1n, 0n, 1n, 7n, 254n, 7n, 9n, -1n), 1n, 0n, 1n, 6n, 114n, 4n, 6n, 15n), 1n, 0n, 1n, 7n, 114n, 4n, 7n, 15n), 1n, 0n, 1n, 6n, 107n, 4n, 7n, -1n), 1n, 0n, 1n, 4n, 253n, 4n, 0n, -1n);
  const a5 = xaR5xVex(xaR5xVex(a4, 1n, 0n, 1n, 3n, 103n, 3n, 4n, -1n), 1n, 0n, 1n, 5n, 103n, 5n, 5n, -1n);
  const a6 = xaR5xVex(xaR5xVex(xaR5xVex(a5, 2n, 0n, 1n, 3n, 0n, 6n, 13n, -1n), 2n, 0n, 1n, 5n, 0n, 7n, 14n, -1n), 1n, 0n, 1n, 6n, 235n, 6n, 7n, -1n);
  const a7 = xaR5xVex(xaR5xVex(xaR5xVex(xaAsm(a6, vmovdquYm(4n, 4n, 64n), vmovdquYm(7n, 4n, 96n)), 2n, 0n, 1n, 3n, 0n, 3n, 4n, -1n), 2n, 0n, 1n, 5n, 0n, 5n, 7n, -1n), 1n, 0n, 1n, 3n, 235n, 3n, 5n, -1n);
  const a8 = xaR5xVmem(xaR5xVex(xaR5xVmem(xaR5xVex(xaR5xVmem(xaR5xVmem(a7, 1n, 0n, 2n, 127n, 6n, 6n, 0n), 1n, 0n, 1n, 214n, 3n, 6n, 16n), 3n, 0n, 1n, 0n, 57n, 6n, 4n, 1n), 1n, 0n, 2n, 127n, 4n, 6n, 24n), 3n, 0n, 1n, 0n, 57n, 3n, 7n, 1n), 1n, 0n, 1n, 214n, 7n, 6n, 40n);
  return xaAsm(a8, addRi(6n, 48n));
}

/** Emit 4-pair fancy h2v2 (9:3:3:1) chroma upsample from [b0-1] and [b1-1] into 8x i32 in `ymm dst`. */
// local
function xaR5xUp4208(acc: unknown, dst: unknown, b0: unknown, b1: unknown): unknown {
  const a0 = xaR5xVmem(xaR5xVmem(acc, 2n, 0n, 1n, 48n, 3n, b0, -1n), 2n, 0n, 1n, 48n, 4n, b1, -1n);
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a0, 1n, 0n, 0n, 3n, 253n, 5n, 3n, -1n), 1n, 0n, 0n, 5n, 253n, 5n, 3n, -1n), 1n, 0n, 0n, 5n, 253n, 3n, 4n, -1n), 1n, 0n, 0n, 4n, 115n, 3n, 3n, 2n), 1n, 0n, 0n, 5n, 115n, 3n, 3n, 4n), 1n, 0n, 0n, 4n, 253n, 6n, 4n, -1n), 1n, 0n, 0n, 6n, 253n, 6n, 4n, -1n);
  const a2 = xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xVex(a1, 1n, 0n, 0n, 6n, 253n, 7n, 3n, -1n), 1n, 0n, 2n, 111n, 4n, 4n, 0n), 1n, 0n, 0n, 7n, 253n, 7n, 4n, -1n), 1n, 0n, 0n, 7n, 113n, 2n, 7n, 4n);
  const a3 = xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xVex(a2, 1n, 0n, 0n, 6n, 253n, 6n, 5n, -1n), 1n, 0n, 2n, 111n, 4n, 4n, 16n), 1n, 0n, 0n, 6n, 253n, 6n, 4n, -1n), 1n, 0n, 0n, 6n, 113n, 2n, 6n, 4n);
  return xaR5xVex(xaR5xVex(a3, 1n, 0n, 0n, 7n, 97n, 7n, 6n, -1n), 2n, 0n, 1n, 0n, 51n, dst, 7n, -1n);
}

/** Emit simultaneous 256-bit AVX2 fancy 4:2:0 upsample for BOTH U (r1,r10 -> ymm1) and V (r12,r13 -> ymm2) in 1 pass! */
// local
function xaR5xUp420Uv16(acc: unknown): unknown {
  const a0 = xaR5xVex(xaR5xVmem(xaR5xVmem(acc, 2n, 0n, 1n, 48n, 3n, 1n, -1n), 2n, 0n, 1n, 48n, 6n, 12n, -1n), 3n, 0n, 1n, 3n, 56n, 3n, 6n, 1n);
  const a1 = xaR5xVex(xaR5xVmem(xaR5xVmem(a0, 2n, 0n, 1n, 48n, 4n, 10n, -1n), 2n, 0n, 1n, 48n, 6n, 13n, -1n), 3n, 0n, 1n, 4n, 56n, 4n, 6n, 1n);
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(a1, 1n, 0n, 1n, 3n, 253n, 7n, 3n, -1n), 1n, 0n, 1n, 7n, 253n, 7n, 3n, -1n), 1n, 0n, 1n, 7n, 253n, 3n, 4n, -1n);
  const a3 = xaR5xVex(xaR5xVmem(xaR5xVmem(a2, 2n, 0n, 1n, 48n, 5n, 1n, 1n), 2n, 0n, 1n, 48n, 6n, 12n, 1n), 3n, 0n, 1n, 5n, 56n, 5n, 6n, 1n);
  const a4 = xaR5xVex(xaR5xVmem(xaR5xVmem(a3, 2n, 0n, 1n, 48n, 4n, 10n, 1n), 2n, 0n, 1n, 48n, 6n, 13n, 1n), 3n, 0n, 1n, 4n, 56n, 4n, 6n, 1n);
  const a5 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a4, 1n, 0n, 1n, 5n, 253n, 7n, 5n, -1n), 1n, 0n, 1n, 7n, 253n, 7n, 5n, -1n), 1n, 0n, 1n, 7n, 253n, 5n, 4n, -1n), 1n, 0n, 1n, 4n, 115n, 7n, 3n, 12n), 3n, 0n, 1n, 5n, 15n, 4n, 4n, 14n);
  const a6 = xaAsm(
    xaR5xVex(xaR5xVex(a5, 1n, 0n, 1n, 4n, 253n, 6n, 4n, -1n), 1n, 0n, 1n, 6n, 253n, 6n, 4n, -1n),
    vmovdquYm(4n, 4n, 0n)
  );
  const a7 = xaR5xVex(xaR5xVex(xaR5xVex(a6, 1n, 0n, 1n, 6n, 253n, 7n, 3n, -1n), 1n, 0n, 1n, 7n, 253n, 7n, 4n, -1n), 1n, 0n, 1n, 7n, 113n, 2n, 7n, 4n);
  const a8 = xaR5xVex(xaR5xVex(xaR5xVex(a7, 1n, 0n, 1n, 6n, 253n, 6n, 5n, -1n), 1n, 0n, 1n, 6n, 253n, 6n, 4n, -1n), 1n, 0n, 1n, 6n, 113n, 2n, 6n, 4n);
  return xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a8, 1n, 0n, 1n, 7n, 97n, 3n, 6n, -1n), 1n, 0n, 1n, 7n, 105n, 4n, 6n, -1n), 3n, 0n, 1n, 3n, 70n, 1n, 4n, 32n), 3n, 0n, 1n, 3n, 70n, 2n, 4n, 49n);
}

/** Emit flt 10 bpp=5 (Fused 1-pass 16-pixel 16-bit AVX2 vpmulhuw VP8 Fancy 4:2:0 Upsampling + exact libwebp VP8YuvToRgb_C -> RGBA8!). */
// local
function xaR5xVp8FancyOnto(acc: unknown): unknown {
  const vf0 = xaAsm(
    acc,
    label("Lr5c_vp8_fancy"),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    subRi(4n, 136n),
    movMr(4n, 96n, 11n),
    movRr(3n, 8n),
    addRi(3n, 1n),
    shrRi(3n, 1n),
    movRr(11n, 3n),
    subRi(11n, 2n),
    cmpRi(11n, 8n),
    jcc("l", "Lr5c_vf_z"),
    andRi(11n, -8n),
    shlRi(11n, 1n),
    movRr(0n, 8n),
    subRi(0n, 2n),
    cmpRi(0n, 16n),
    jcc("l", "Lr5c_vf_z"),
    andRi(0n, -16n),
    cmpRr(0n, 11n),
    cmovcc("l", 11n, 0n),
    movRr(14n, 11n)
  );
  const vf1 = xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaAsm(
    xaR5xVsplat32(xaR5xSt32s(xaR5xSt32s(vf0, 0n, 0n, [524296n, 524296n, 524296n, 524296n]), 0n, 16n, [524296n, 524296n, 524296n, 524296n]), 7n, 0n, xaR5xP16(17685n, 17685n)),
    vmovdquMy(4n, 64n, 7n)
  ), 8n, 0n, xaR5xP16(19077n, 19077n)), 9n, 0n, xaR5xP16(26149n, 26149n)), 10n, 0n, xaR5xP16(-14234n, -14234n)), 11n, 0n, xaR5xP16(6419n, 6419n)), 12n, 0n, xaR5xP16(13320n, 13320n)), 13n, 0n, xaR5xP16(8708n, 8708n)), 14n, 0n, xaR5xP16(255n, 255n)), 15n, 0n, xaR5xP16(33050n, 33050n));
  const vf2 = xaAsm(
    vf1,
    addRi(2n, 2n),
    addRi(6n, 8n),
    xorRr(7n, 7n),
    cmpRi(9n, 14n),
    jcc("ne", "Lr5c_vf_npl"),
    movRm(10n, 1n, 8n),
    movRm(12n, 1n, 16n),
    movRm(13n, 1n, 24n),
    movRm(1n, 1n, 0n),
    addRi(1n, 1n),
    addRi(10n, 1n),
    addRi(12n, 1n),
    addRi(13n, 1n),
    jmp("Lr5c_vf_lp"),
    label("Lr5c_vf_npl"),
    addRi(1n, 1n),
    cmpRi(9n, 15n),
    jcc("e", "Lr5c_vf_dir"),
    movRr(10n, 1n),
    addRr(10n, 3n),
    movRr(12n, 10n),
    addRr(12n, 3n),
    movRr(13n, 12n),
    addRr(13n, 3n),
    jmp("Lr5c_vf_lp"),
    label("Lr5c_vf_dir"),
    movRm(0n, 4n, 96n),
    movRr(7n, 0n),
    shrRi(7n, 4n),
    andRi(7n, 3n),
    shrRi(0n, 8n),
    movRr(10n, 1n),
    cmpRi(7n, 1n),
    jcc("ne", "Lr5c_vf_dm"),
    addRr(10n, 0n),
    jmp("Lr5c_vf_dv"),
    label("Lr5c_vf_dm"),
    cmpRi(7n, 2n),
    jcc("ne", "Lr5c_vf_dv"),
    subRr(10n, 0n),
    label("Lr5c_vf_dv"),
    movRr(3n, 0n),
    shlRi(3n, 3n),
    shlRi(0n, 1n),
    addRr(3n, 0n),
    movRr(12n, 1n),
    addRr(12n, 3n),
    movRr(13n, 10n),
    addRr(13n, 3n),
    cmpRi(7n, 3n),
    jcc("e", "Lr5c_vf_nr"),
    label("Lr5c_vf_lp")
  );
  const vf2b = xaAsm(xaR5xUp420Uv16(vf2), jmp("Lr5c_vf_cv"), label("Lr5c_vf_nr"));
  const vf2n = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(vf2b, 2n, 0n, 1n, 48n, 3n, 1n, 0n), 1n, 0n, 0n, 3n, 105n, 4n, 3n, -1n), 1n, 0n, 0n, 3n, 97n, 3n, 3n, -1n), 3n, 0n, 1n, 3n, 56n, 1n, 4n, 1n), 2n, 0n, 1n, 48n, 3n, 12n, 0n), 1n, 0n, 0n, 3n, 105n, 4n, 3n, -1n), 1n, 0n, 0n, 3n, 97n, 3n, 3n, -1n), 3n, 0n, 1n, 3n, 56n, 2n, 4n, 1n);
  const vf3 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(xaAsm(vf2n, label("Lr5c_vf_cv")), 2n, 1n, 1n, 48n, 0n, 2n, 0n), 1n, 0n, 1n, 0n, 113n, 6n, 0n, 8n), 1n, 0n, 1n, 1n, 113n, 6n, 1n, 8n), 1n, 0n, 1n, 2n, 113n, 6n, 2n, 8n);
  const vf4 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(vf3, 1n, 0n, 1n, 0n, 228n, 0n, 8n, -1n), 1n, 0n, 1n, 2n, 228n, 3n, 9n, -1n), 1n, 0n, 1n, 0n, 253n, 4n, 10n, -1n), 1n, 0n, 1n, 3n, 253n, 3n, 4n, -1n), 1n, 0n, 1n, 3n, 113n, 4n, 3n, 6n);
  const vf5 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(vf4, 1n, 0n, 1n, 1n, 228n, 4n, 11n, -1n), 1n, 0n, 1n, 2n, 228n, 5n, 12n, -1n), 1n, 0n, 1n, 0n, 253n, 6n, 13n, -1n), 1n, 0n, 1n, 6n, 249n, 6n, 4n, -1n), 1n, 0n, 1n, 6n, 249n, 4n, 5n, -1n), 1n, 0n, 1n, 4n, 113n, 4n, 4n, 6n);
  const vf6 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaAsm(vf5, vmovdquYm(7n, 4n, 64n)), 1n, 0n, 1n, 1n, 228n, 5n, 15n, -1n), 1n, 0n, 1n, 5n, 249n, 5n, 7n, -1n), 1n, 0n, 1n, 0n, 237n, 5n, 5n, -1n), 1n, 0n, 1n, 5n, 113n, 4n, 5n, 6n);
  const vf7 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(vf6, 1n, 0n, 1n, 3n, 103n, 3n, 5n, -1n), 1n, 0n, 1n, 4n, 103n, 4n, 14n, -1n), 1n, 0n, 1n, 3n, 96n, 6n, 4n, -1n), 1n, 0n, 1n, 3n, 104n, 7n, 4n, -1n), 1n, 0n, 1n, 6n, 97n, 1n, 7n, -1n), 1n, 0n, 1n, 6n, 105n, 2n, 7n, -1n), 3n, 0n, 1n, 1n, 70n, 3n, 2n, 32n), 3n, 0n, 1n, 1n, 70n, 4n, 2n, 49n);
  return xaAsm(
    vf7,
    vmovdquMy(6n, 0n, 3n),
    vmovdquMy(6n, 32n, 4n),
    addRi(2n, 16n),
    addRi(1n, 8n),
    addRi(10n, 8n),
    addRi(12n, 8n),
    addRi(13n, 8n),
    addRi(6n, 64n),
    subRi(11n, 16n),
    jcc("e", "Lr5c_vf_ok"),
    cmpRi(7n, 3n),
    jcc("ne", "Lr5c_vf_lp"),
    jmp("Lr5c_vf_nr"),
    label("Lr5c_vf_ok"),
    testRi(8n, 1n),
    jcc("ne", "Lr5c_vf_ret"),
    cmpRi(8n, 20n),
    jcc("b", "Lr5c_vf_ret"),
    movRr(0n, 8n),
    subRi(0n, 4n),
    cmpRr(14n, 0n),
    jcc("ae", "Lr5c_vf_ret"),
    movRr(3n, 14n),
    addRi(3n, 20n),
    subRr(3n, 8n),
    cmpRi(3n, 0n),
    jcc("le", "Lr5c_vf_ret"),
    subRr(2n, 3n),
    movRr(11n, 3n),
    shlRi(11n, 2n),
    subRr(6n, 11n),
    shrRi(3n, 1n),
    subRr(1n, 3n),
    subRr(10n, 3n),
    subRr(12n, 3n),
    subRr(13n, 3n),
    movRr(14n, 0n),
    movRi(11n, 16n),
    cmpRi(7n, 3n),
    jcc("ne", "Lr5c_vf_lp"),
    jmp("Lr5c_vf_nr"),
    label("Lr5c_vf_ret"),
    movRr(0n, 14n),
    jmp("Lr5c_vf_dn"),
    label("Lr5c_vf_z"),
    xorRr(0n, 0n),
    label("Lr5c_vf_dn"),
    vzeroupper(),
    addRi(4n, 136n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    jmp(29n)
  );
}

// local
function xaR5xColorYccOnto(acc: unknown): unknown {
  const v0 = xaAsm(
    acc,
    label("Lr5c_vp8_yuv"),
    cmpRi(8n, 8n),
    jcc("b", 28n),
    subRi(4n, 72n),
    movRr(11n, 8n),
    andRi(11n, -8n),
    movMr(4n, 64n, 11n),
    movRr(10n, 1n),
    addRr(10n, 8n)
  );
  const v1 = xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(v0, 8n, 0n, 19077n), 9n, 0n, 26149n), 10n, 0n, -14234n), 11n, 0n, 6419n), 12n, 0n, 13320n), 13n, 0n, 8708n), 14n, 0n, 33050n), 15n, 0n, -17685n);
  const v2 = xaAsm(
    xaR5xVsplat32(xaAsm(xaR5xVsplat32(v1, 7n, 0n, 255n), vmovdquMy(4n, 0n, 7n)), 7n, 0n, -16777216n),
    vmovdquMy(4n, 32n, 7n),
    label("Lr5c_vp8_lp")
  );
  const v3 = xaR5xVmem(xaR5xVmem(xaR5xVmem(v2, 2n, 1n, 1n, 49n, 0n, 2n, 0n), 2n, 1n, 1n, 49n, 1n, 1n, 0n), 2n, 1n, 1n, 49n, 2n, 10n, 0n);
  const v4 = xaR5xVex(xaR5xVex(v3, 2n, 0n, 1n, 0n, 64n, 0n, 8n, -1n), 1n, 0n, 1n, 0n, 114n, 2n, 0n, 8n);
  const v5 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(v4, 2n, 0n, 1n, 2n, 64n, 3n, 9n, -1n), 1n, 0n, 1n, 3n, 114n, 2n, 3n, 8n), 1n, 0n, 1n, 3n, 254n, 3n, 0n, -1n), 1n, 0n, 1n, 3n, 254n, 3n, 10n, -1n), 1n, 0n, 1n, 3n, 114n, 4n, 3n, 6n);
  const v6 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(v5, 2n, 0n, 1n, 1n, 64n, 4n, 11n, -1n), 1n, 0n, 1n, 4n, 114n, 2n, 4n, 8n), 2n, 0n, 1n, 2n, 64n, 5n, 12n, -1n), 1n, 0n, 1n, 5n, 114n, 2n, 5n, 8n), 1n, 0n, 1n, 0n, 250n, 4n, 4n, -1n), 1n, 0n, 1n, 4n, 250n, 4n, 5n, -1n), 1n, 0n, 1n, 4n, 254n, 4n, 13n, -1n), 1n, 0n, 1n, 4n, 114n, 4n, 4n, 6n);
  const v7 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(v6, 2n, 0n, 1n, 1n, 64n, 5n, 14n, -1n), 1n, 0n, 1n, 5n, 114n, 2n, 5n, 8n), 1n, 0n, 1n, 5n, 254n, 5n, 0n, -1n), 1n, 0n, 1n, 5n, 254n, 5n, 15n, -1n), 1n, 0n, 1n, 5n, 114n, 4n, 5n, 6n);
  const v8 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaAsm(xaR5xVex(v7, 1n, 0n, 1n, 6n, 239n, 6n, 6n, -1n), vmovdquYm(7n, 4n, 0n)), 2n, 0n, 1n, 3n, 61n, 3n, 6n, -1n), 2n, 0n, 1n, 3n, 57n, 3n, 7n, -1n), 2n, 0n, 1n, 4n, 61n, 4n, 6n, -1n), 2n, 0n, 1n, 4n, 57n, 4n, 7n, -1n), 2n, 0n, 1n, 5n, 61n, 5n, 6n, -1n), 2n, 0n, 1n, 5n, 57n, 5n, 7n, -1n);
  const v9 = xaR5xVex(xaAsm(
    xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(v8, 1n, 0n, 1n, 4n, 114n, 6n, 4n, 8n), 1n, 0n, 1n, 5n, 114n, 6n, 5n, 16n), 1n, 0n, 1n, 3n, 235n, 3n, 4n, -1n), 1n, 0n, 1n, 3n, 235n, 3n, 5n, -1n),
    vmovdquYm(7n, 4n, 32n)
  ), 1n, 0n, 1n, 3n, 235n, 3n, 7n, -1n);
  const v10 = xaAsm(
    v9,
    vmovdquMy(6n, 0n, 3n),
    addRi(2n, 8n),
    addRi(1n, 8n),
    addRi(10n, 8n),
    addRi(6n, 32n),
    subRi(11n, 8n),
    jcc("ne", "Lr5c_vp8_lp"),
    movRm(0n, 4n, 64n),
    addRi(4n, 72n),
    vzeroupper(),
    jmp(29n)
  );
  const vf7 = xaR5xVp8FancyOnto(v10);
  const c0 = xaAsm(
    vf7,
    label("Lr5c_ycc"),
    movRr(0n, 11n),
    andRi(0n, 15n),
    cmpRi(0n, 2n),
    jcc("ne", 28n),
    cmpRi(7n, 9n),
    jcc("ne", "Lr5c_ycc_chk"),
    cmpRi(9n, 5n),
    jcc("e", "Lr5c_vp8_yuv"),
    label("Lr5c_ycc_chk"),
    cmpRi(9n, 5n),
    jcc("e", "Lr5c_vp8_fancy"),
    cmpRi(9n, 14n),
    jcc("e", "Lr5c_vp8_fancy"),
    cmpRi(9n, 15n),
    jcc("e", "Lr5c_vp8_fancy"),
    cmpRi(9n, 3n),
    jcc("e", "Lr5c_ycc_ok"),
    cmpRi(9n, 4n),
    jcc("e", "Lr5c_ycc_ok"),
    cmpRi(9n, 11n),
    jcc("e", "Lr5c_ycc_ok"),
    cmpRi(9n, 12n),
    jcc("ne", 28n),
    label("Lr5c_ycc_ok"),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    subRi(4n, 136n),
    movRr(0n, 11n),
    shlRi(0n, 8n),
    movMr(4n, 128n, 0n)
  );
  const c0b = xaAsm(
    c0,
    cmpRi(7n, 10n),
    jcc("ne", "Lr5c_8px_init"),
    cmpRi(9n, 3n),
    jcc("e", "Lr5c_16_ok"),
    cmpRi(9n, 11n),
    jcc("e", "Lr5c_16_ok"),
    cmpRi(9n, 12n),
    jcc("ne", "Lr5c_8px_init"),
    label("Lr5c_16_ok"),
    movRr(3n, 8n),
    addRi(3n, 1n),
    shrRi(3n, 1n),
    movRr(11n, 3n),
    subRi(11n, 2n),
    cmpRi(11n, 8n),
    jcc("l", "Lr5c_8px_init"),
    andRi(11n, -8n),
    shlRi(11n, 1n),
    movRr(0n, 8n),
    subRi(0n, 4n),
    cmpRi(0n, 16n),
    jcc("l", "Lr5c_8px_init"),
    andRi(0n, -16n),
    cmpRr(0n, 11n),
    cmovcc("l", 11n, 0n),
    movRr(14n, 11n)
  );
  const c0c = xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xSt32s(xaR5xSt32s(c0b, 0n, 0n, [524296n, 524296n, 524296n, 524296n]), 0n, 16n, [458759n, 458759n, 458759n, 458759n]), 8n, 0n, xaR5xP16(128n, 128n)), 9n, 0n, 16384n), 10n, 0n, xaR5xP16(13173n, 13173n)), 11n, 0n, xaR5xP16(25297n, 25297n)), 12n, 0n, xaR5xP16(-11277n, -23401n));
  const c0d = xaR5xVex(xaR5xVmem(xaR5xSt32s(c0c, 0n, 32n, [25167872n, 167936009n, -2146761856n, 92277764n]), 1n, 0n, 2n, 111n, 13n, 4n, 32n), 3n, 0n, 1n, 13n, 56n, 13n, 13n, 1n);
  const c0e = xaR5xVex(xaR5xVmem(xaR5xSt32s(c0d, 0n, 32n, [-2147450752n, -2139094656n, 58753026n, -2147188608n]), 1n, 0n, 2n, 111n, 14n, 4n, 32n), 3n, 0n, 1n, 14n, 56n, 14n, 14n, 1n);
  const c0f = xaAsm(
    xaR5xVex(xaR5xVmem(xaR5xSt32s(c0e, 0n, 64n, [235307021n, -2146498688n, -2139062144n, -2139062144n]), 1n, 0n, 2n, 111n, 0n, 4n, 64n), 3n, 0n, 1n, 0n, 56n, 0n, 0n, 1n),
    vmovdquMy(4n, 64n, 0n)
  );
  const c0g = xaAsm(
    xaR5xVex(xaR5xVmem(xaR5xSt32s(c0f, 0n, 96n, [-2139093632n, 125861894n, -2139062144n, -2139062144n]), 1n, 0n, 2n, 111n, 0n, 4n, 96n), 3n, 0n, 1n, 0n, 56n, 0n, 0n, 1n),
    vmovdquMy(4n, 96n, 0n),
    addRi(2n, 2n),
    addRi(6n, 6n),
    cmpRi(9n, 12n),
    jcc("ne", "Lr5c_16_npl"),
    movRm(10n, 1n, 8n),
    movRm(12n, 1n, 16n),
    movRm(13n, 1n, 24n),
    movRm(1n, 1n, 0n),
    addRi(1n, 1n),
    addRi(10n, 1n),
    addRi(12n, 1n),
    addRi(13n, 1n),
    jmp("Lr5c_420_16lp"),
    label("Lr5c_16_npl"),
    addRi(1n, 1n),
    cmpRi(9n, 11n),
    jcc("e", "Lr5c_16_dir"),
    movRr(10n, 1n),
    addRr(10n, 3n),
    movRr(12n, 10n),
    addRr(12n, 3n),
    movRr(13n, 12n),
    addRr(13n, 3n),
    jmp("Lr5c_420_16lp"),
    label("Lr5c_16_dir"),
    movRm(0n, 4n, 128n),
    movRr(3n, 0n),
    shrRi(3n, 16n),
    movRr(12n, 3n),
    shlRi(12n, 3n),
    addRr(12n, 1n),
    shrRi(0n, 12n),
    andRi(0n, 3n),
    movRr(10n, 1n),
    movRr(13n, 12n),
    cmpRi(0n, 1n),
    jcc("ne", "Lr5c_16_dm2"),
    addRr(10n, 3n),
    addRr(13n, 3n),
    jmp("Lr5c_420_16lp"),
    label("Lr5c_16_dm2"),
    cmpRi(0n, 2n),
    jcc("ne", "Lr5c_420_16lp"),
    subRr(10n, 3n),
    subRr(13n, 3n),
    label("Lr5c_420_16lp")
  );
  const c0h = xaAsm(
    xaR5xIjgYcc16Rgb24(xaR5xVmem(xaR5xUp42016(xaR5xUp42016(c0g, 1n, 1n, 10n), 2n, 12n, 13n), 2n, 1n, 1n, 48n, 0n, 2n, 0n)),
    addRi(2n, 16n),
    addRi(1n, 8n),
    addRi(10n, 8n),
    addRi(12n, 8n),
    addRi(13n, 8n),
    subRi(11n, 16n),
    jcc("ne", "Lr5c_420_16lp"),
    movRr(0n, 14n),
    jmp("Lr5c_done"),
    label("Lr5c_8px_init"),
    cmpRi(9n, 11n),
    jcc("e", "Lr5c_zero"),
    cmpRi(9n, 12n),
    jcc("e", "Lr5c_zero")
  );
  const c1 = xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(c0h, 8n, 0n, 128n), 9n, 0n, 32768n), 10n, 0n, 91881n), 11n, 0n, -22554n), 12n, 0n, -46802n), 13n, 0n, 116130n), 14n, 0n, 255n);
  const c2 = xaAsm(c1, cmpRi(9n, 4n), jcc("e", "Lr5c_mka"));
  const c3 = xaAsm(
    xaR5xVex(xaR5xVmem(xaR5xSt32s(c2, 0n, 32n, [67240192n, 151520773n, 235736074n, 2155905152n]), 1n, 0n, 2n, 111n, 15n, 4n, 32n), 3n, 0n, 1n, 15n, 56n, 15n, 15n, 1n),
    jmp("Lr5c_mkd"),
    label("Lr5c_mka")
  );
  const c4 = xaAsm(
    xaR5xVsplat32(c3, 15n, 0n, -16777216n),
    label("Lr5c_mkd"),
    cmpRi(7n, 10n),
    jcc("e", "Lr5c_420_init"),
    movRr(11n, 8n),
    cmpRi(9n, 3n),
    jcc("ne", "Lr5c_444_c"),
    subRi(11n, 2n),
    label("Lr5c_444_c"),
    cmpRi(11n, 8n),
    jcc("l", "Lr5c_zero"),
    andRi(11n, -8n),
    movRr(14n, 11n),
    movRr(10n, 1n),
    addRr(10n, 8n),
    label("Lr5c_444_lp")
  );
  const c5 = xaR5xIjgYccBody(xaR5xVmem(xaR5xVmem(xaR5xVmem(c4, 2n, 1n, 1n, 49n, 0n, 2n, 0n), 2n, 1n, 1n, 49n, 1n, 1n, 0n), 2n, 1n, 1n, 49n, 2n, 10n, 0n), "Lr5c_444_a", "Lr5c_444_d");
  const c6 = xaAsm(
    c5,
    addRi(2n, 8n),
    addRi(1n, 8n),
    addRi(10n, 8n),
    subRi(11n, 8n),
    jcc("ne", "Lr5c_444_lp"),
    movRr(0n, 14n),
    jmp("Lr5c_done"),
    label("Lr5c_420_init"),
    movRr(3n, 8n),
    addRi(3n, 1n),
    shrRi(3n, 1n),
    movRr(11n, 3n),
    subRi(11n, 4n),
    cmpRi(11n, 4n),
    jcc("l", "Lr5c_zero"),
    andRi(11n, -4n),
    shlRi(11n, 1n),
    movRr(0n, 8n),
    subRi(0n, 2n),
    cmpRi(9n, 3n),
    jcc("ne", "Lr5c_420_m"),
    subRi(0n, 2n),
    label("Lr5c_420_m"),
    cmpRi(0n, 8n),
    jcc("l", "Lr5c_zero"),
    andRi(0n, -8n),
    cmpRr(0n, 11n),
    cmovcc("l", 11n, 0n),
    movRr(14n, 11n)
  );
  const c7 = xaAsm(
    xaR5xSt32s(xaR5xSt32s(c6, 0n, 0n, [524296n, 524296n, 524296n, 524296n]), 0n, 16n, [458759n, 458759n, 458759n, 458759n]),
    addRi(2n, 2n),
    addRr(6n, 9n),
    addRr(6n, 9n),
    addRi(1n, 1n),
    movRr(10n, 1n),
    addRr(10n, 3n),
    movRr(12n, 10n),
    addRr(12n, 3n),
    movRr(13n, 12n),
    addRr(13n, 3n),
    label("Lr5c_420_lp")
  );
  const c8 = xaR5xIjgYccBody(xaR5xVmem(xaR5xUp4208(xaR5xUp4208(c7, 1n, 1n, 10n), 2n, 12n, 13n), 2n, 1n, 1n, 49n, 0n, 2n, 0n), "Lr5c_420_a", "Lr5c_420_d");
  const c9 = xaAsm(
    c8,
    addRi(2n, 8n),
    addRi(1n, 4n),
    addRi(10n, 4n),
    addRi(12n, 4n),
    addRi(13n, 4n),
    subRi(11n, 8n),
    jcc("ne", "Lr5c_420_lp"),
    movRr(0n, 14n),
    jmp("Lr5c_done"),
    label("Lr5c_zero"),
    xorRr(0n, 0n),
    label("Lr5c_done"),
    vzeroupper(),
    addRi(4n, 136n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    jmp(29n)
  );
  return c9;
}

/** Emit 8-pixel RGB24 -> (Y in [ydst], Cb in ymm6, Cr in ymm7) using 4x 16-bit AVX2 vpmaddwd (masks at [rsp+mbase..mbase+95]). */
// local
function xaR5xRgb8ToYcc(acc: unknown, src: unknown, ydst: unknown, mbase: unknown): unknown {
  const a0 = xaR5xVmem(xaR5xVmem(acc, 1n, 0n, 2n, 111n, 0n, src, 0n), 1n, 0n, 2n, 126n, 1n, src, 16n);
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xVex(xaR5xVmem(a0, 1n, 0n, 2n, 111n, 2n, 4n, mbase), 2n, 0n, 0n, 0n, 0n, 3n, 2n, -1n), 1n, 0n, 2n, 111n, 2n, 4n, (mbase + 16n)), 2n, 0n, 0n, 1n, 0n, 4n, 2n, -1n), 1n, 0n, 0n, 3n, 235n, 3n, 4n, -1n), 2n, 0n, 0n, 0n, 48n, 3n, 3n, -1n);
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xVex(xaR5xVmem(a1, 1n, 0n, 2n, 111n, 2n, 4n, (mbase + 32n)), 2n, 0n, 0n, 0n, 0n, 4n, 2n, -1n), 1n, 0n, 2n, 111n, 2n, 4n, (mbase + 48n)), 2n, 0n, 0n, 1n, 0n, 5n, 2n, -1n), 1n, 0n, 0n, 4n, 235n, 4n, 5n, -1n), 2n, 0n, 0n, 0n, 48n, 4n, 4n, -1n);
  const a3 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xVex(xaR5xVmem(a2, 1n, 0n, 2n, 111n, 2n, 4n, (mbase + 64n)), 2n, 0n, 0n, 0n, 0n, 5n, 2n, -1n), 1n, 0n, 2n, 111n, 2n, 4n, (mbase + 80n)), 2n, 0n, 0n, 1n, 0n, 6n, 2n, -1n), 1n, 0n, 0n, 5n, 235n, 5n, 6n, -1n), 2n, 0n, 0n, 0n, 48n, 5n, 5n, -1n);
  const ap = xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(a3, 14n, 3n, 4n, 0n), 6n, 5n, 4n, 0n), 2n, 4n, 5n, 0n);
  const a4 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(ap, 1n, 0n, 1n, 14n, 245n, 0n, 8n, -1n), 1n, 0n, 1n, 6n, 245n, 1n, 9n, -1n), 1n, 0n, 1n, 0n, 254n, 0n, 1n, -1n), 1n, 0n, 1n, 0n, 254n, 0n, 12n, -1n), 1n, 0n, 1n, 0n, 114n, 2n, 0n, 16n);
  const a5 = xaR5xVmem(xaR5xVex(xaR5xVex(xaR5xVex(a4, 2n, 0n, 1n, 0n, 43n, 0n, 0n, -1n), 3n, 1n, 1n, 0n, 0n, 0n, 0n, 216n), 1n, 0n, 0n, 0n, 103n, 0n, 0n, -1n), 1n, 0n, 1n, 214n, 0n, ydst, 0n);
  const a6 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a5, 1n, 0n, 1n, 14n, 245n, 6n, 10n, -1n), 2n, 0n, 1n, 0n, 51n, 1n, 5n, -1n), 1n, 0n, 1n, 1n, 114n, 6n, 1n, 15n), 1n, 0n, 1n, 6n, 254n, 6n, 1n, -1n), 1n, 0n, 1n, 6n, 254n, 6n, 13n, -1n), 1n, 0n, 1n, 6n, 114n, 2n, 6n, 16n);
  const a7 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a6, 1n, 0n, 1n, 2n, 245n, 7n, 11n, -1n), 2n, 0n, 1n, 0n, 51n, 1n, 3n, -1n), 1n, 0n, 1n, 1n, 114n, 6n, 1n, 15n), 1n, 0n, 1n, 7n, 254n, 7n, 1n, -1n), 1n, 0n, 1n, 7n, 254n, 7n, 13n, -1n), 1n, 0n, 1n, 7n, 114n, 2n, 7n, 16n);
  return a7;
}

/** Emit fused AVX2 flt 11 (RGB24 pair -> Y0, Y1, h2v2 Cb, h2v2 Cr with IJG +1/+2 bias). */
// local
function xaR5xColorRgb420Onto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5c_rgb420"),
    movRr(0n, 11n),
    andRi(0n, 15n),
    cmpRi(0n, 2n),
    jcc("ne", 28n),
    cmpRi(9n, 3n),
    jcc("e", "Lr5c_rgb420_ok"),
    cmpRi(9n, 11n),
    jcc("ne", 28n),
    label("Lr5c_rgb420_ok"),
    cmpRi(8n, 8n),
    jcc("b", 28n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    subRi(4n, 216n),
    movRr(14n, 8n),
    andRi(14n, -8n),
    cmpRi(9n, 11n),
    jcc("e", "Lr5c_rgb420_dir"),
    movRr(11n, 14n),
    movRr(10n, 6n),
    addRr(10n, 8n),
    movRr(12n, 10n),
    addRr(12n, 8n),
    movRr(0n, 8n),
    shrRi(0n, 1n),
    movRr(13n, 12n),
    addRr(13n, 0n),
    jmp("Lr5c_rgb420_c"),
    label("Lr5c_rgb420_dir"),
    movRr(3n, 11n),
    shrRi(3n, 8n),
    movRr(0n, 11n),
    shrRi(0n, 4n),
    andRi(0n, 7n),
    movRr(10n, 6n),
    addRr(10n, 3n),
    movRi(12n, 16n),
    subRr(12n, 0n),
    subRr(12n, 0n),
    imulRr(12n, 3n),
    addRr(12n, 6n),
    movRr(13n, 3n),
    shrRi(13n, 1n),
    imulRr(13n, 0n),
    addRr(12n, 13n),
    movRr(13n, 3n),
    shlRi(13n, 2n),
    addRr(13n, 12n),
    movRr(11n, 14n),
    label("Lr5c_rgb420_c")
  );
  const a1 = xaR5xSt32s(xaR5xSt32s(xaR5xSt32s(xaR5xSt32s(xaR5xSt32s(xaR5xSt32s(xaR5xSt32s(a0, 0n, 0n, [151388928n, 2155876108n, 2155905152n, 2155905152n]), 0n, 16n, [2155905152n, 84050048n, 2155905152n, 2155905152n]), 0n, 32n, [168231937n, 2155905037n, 2155905152n, 2155905152n]), 0n, 48n, [2155905152n, 100860032n, 2155905152n, 2155905152n]), 0n, 64n, [185074946n, 2155905038n, 2155905152n, 2155905152n]), 0n, 80n, [2155905152n, 117703040n, 2155905152n, 2155905152n]), 0n, 96n, [1n, 2n, 1n, 2n]);
  const a2 = xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(a1, 8n, 0n, xaR5xP16(19595n, 5703n)), 9n, 0n, xaR5xP16(7471n, 32767n)), 10n, 0n, xaR5xP16(-11059n, -21709n)), 11n, 0n, xaR5xP16(-27439n, -5329n)), 12n, 0n, 32768n), 13n, 0n, 8421375n);
  const a3 = xaAsm(a2, label("Lr5c_rgb420_lp"));
  const a4 = xaAsm(xaR5xRgb8ToYcc(a3, 2n, 6n, 0n), vmovdquMy(4n, 112n, 6n), vmovdquMy(4n, 144n, 7n));
  const a5 = xaAsm(xaR5xRgb8ToYcc(a4, 1n, 10n, 0n), vmovdquYm(0n, 4n, 112n), vmovdquYm(1n, 4n, 144n));
  const a6 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a5, 1n, 0n, 1n, 0n, 254n, 0n, 6n, -1n), 1n, 0n, 1n, 1n, 254n, 1n, 7n, -1n), 2n, 0n, 1n, 0n, 2n, 0n, 0n, -1n), 2n, 0n, 1n, 1n, 2n, 1n, 1n, -1n), 3n, 1n, 1n, 0n, 0n, 0n, 0n, 216n), 3n, 1n, 1n, 0n, 0n, 1n, 1n, 216n);
  const a7 = xaR5xVmem(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(a6, 1n, 0n, 2n, 111n, 2n, 4n, 96n), 1n, 0n, 0n, 0n, 254n, 0n, 2n, -1n), 1n, 0n, 0n, 0n, 114n, 2n, 0n, 2n), 2n, 0n, 0n, 0n, 43n, 0n, 0n, -1n), 1n, 0n, 0n, 0n, 103n, 0n, 0n, -1n), 1n, 0n, 1n, 126n, 0n, 12n, 0n);
  const a8 = xaR5xVmem(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a7, 1n, 0n, 0n, 1n, 254n, 1n, 2n, -1n), 1n, 0n, 0n, 1n, 114n, 2n, 1n, 2n), 2n, 0n, 0n, 1n, 43n, 1n, 1n, -1n), 1n, 0n, 0n, 1n, 103n, 1n, 1n, -1n), 1n, 0n, 1n, 126n, 1n, 13n, 0n);
  return xaAsm(
    a8,
    addRi(2n, 24n),
    addRi(1n, 24n),
    addRi(6n, 8n),
    addRi(10n, 8n),
    addRi(12n, 4n),
    addRi(13n, 4n),
    subRi(11n, 8n),
    jcc("ne", "Lr5c_rgb420_lp"),
    movRr(0n, 14n),
    vzeroupper(),
    addRi(4n, 216n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    jmp(29n)
  );
}

/** Emit 3-byte VEX reg-reg instruction (`pp=66`, `imm < 0` omits imm8). */
// local
function xaR5xVex(acc: unknown, mmmmm: unknown, w: unknown, l: unknown, vvvv: unknown, opc: unknown, reg: unknown, rm: unknown, imm: unknown): unknown {
  const rInv = ((reg >= 8n) ? 0n : 128n);
  const bInv = ((rm >= 8n) ? 0n : 32n);
  const b1 = (rInv + 64n + bInv + mmmmm);
  const b2 = ((w * 128n) + ((15n - vvvv) * 8n) + (l * 4n) + 1n);
  const m = xaR5xMrm(reg, rm);
  return xaR5xRaw(acc, ((imm < 0n) ? [196n, b1, b2, opc, m] : [196n, b1, b2, opc, m, imm]));
}

/** Store a list of 32-bit words to [rsp + off] using scratch GPR tmp and load into xmm. */
// local
function xaR5xSt32s(acc: unknown, tmp: unknown, off: unknown, ws: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    return xaR5xSt32s(xaAsm(acc, movRi(tmp, head(ws)), movMr32(4n, off, tmp)), tmp, (off + 4n), tail(ws));
  }
}

/** Materialize a 128-bit constant on [rsp + off] and load into xmm. */
// local
function xaR5xLd128(acc: unknown, xmm: unknown, tmp: unknown, off: unknown, ws: unknown): unknown {
  return xaAsm(xaR5xSt32s(acc, tmp, off, ws), movdquXm(xmm, 4n, off));
}

/** Emit 4x i32 splat of 32-bit immediate into xmm using scratch GPR tmp and [rsp + off]. */
// local
function xaR5xSplat32(acc: unknown, xmm: unknown, tmp: unknown, imm: unknown): unknown {
  return xaAsm(xaR5xSse2(xaAsm(acc, movRi(tmp, imm)), 110n, xmm, tmp), pshufdXxi(xmm, xmm, 0n));
}

/** Emit fast 4-byte `movd [rsi], xmm` store + pointer advance by bpp (r9) when disjoint==1 or bpp==4. */
// local
function xaR5xPngStoreD4(acc: unknown, src: unknown): unknown {
  return xaAsm(
    xaR5xMovdMx(acc, 6n, 0n, src),
    addRr(6n, 9n),
    addRr(2n, 9n),
    addRr(1n, 9n),
    addRr(10n, 9n),
    movRr(11n, 10n),
    addRi(11n, 4n),
    cmpRr(11n, 8n)
  );
}

/** Emit PNG Up filter (AVX2 32B/iter or SSE2 16B/iter) at label 1. */
// local
function xaR5xPngUpOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label(1n),
    andRi(11n, 15n),
    cmpRi(11n, 2n),
    jcc("ne", 3n),
    cmpRi(8n, 32n),
    jcc("b", 3n),
    movRr(10n, 8n),
    andRi(10n, -32n),
    movRr(0n, 10n),
    label(2n),
    vmovdquYm(0n, 2n, 0n),
    vmovdquYm(1n, 1n, 0n)
  );
  const a1 = xaR5xVex(a0, 1n, 0n, 1n, 0n, 252n, 0n, 1n, -1n);
  const a2 = xaAsm(
    a1,
    vmovdquMy(6n, 0n, 0n),
    addRi(6n, 32n),
    addRi(2n, 32n),
    addRi(1n, 32n),
    subRi(10n, 32n),
    jcc("ne", 2n),
    vzeroupper(),
    jmp(29n),
    label(3n),
    cmpRi(8n, 16n),
    jcc("b", 28n),
    movRr(10n, 8n),
    andRi(10n, -16n),
    movRr(0n, 10n),
    label(4n),
    movdquXm(0n, 2n, 0n),
    movdquXm(1n, 1n, 0n)
  );
  const a3 = xaR5xSse2(a2, 252n, 0n, 1n);
  return xaAsm(
    a3,
    movdquMx(6n, 0n, 0n),
    addRi(6n, 16n),
    addRi(2n, 16n),
    addRi(1n, 16n),
    subRi(10n, 16n),
    jcc("ne", 4n),
    jmp(29n)
  );
}

/** Emit PNG Sub (bpp=3 12B Hillis-Steele, bpp=4 16B Hillis-Steele, 1px fallback) and byte-domain Avg/FirstRowAvg. */
// local
function xaR5xPngSubAvgOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    xaR5xLd128(xaAsm(acc, label(5n), cmpRi(8n, 16n), jcc("b", 11n), subRi(4n, 16n)), 3n, 11n, 0n, [151718409n, 168364810n, 185207051n, 0n]),
    addRi(4n, 16n),
    pxorXx(2n, 2n),
    xorRr(10n, 10n),
    label(6n),
    movdquXm(0n, 2n, 0n),
    movdqaXx(1n, 0n)
  );
  const a1 = xaR5xSse2(xaR5xSseImm(a0, 115n, 7n, 1n, 3n), 252n, 0n, 1n);
  const a2 = xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaAsm(a1, movdqaXx(1n, 0n)), 115n, 7n, 1n, 6n), 252n, 0n, 1n), 252n, 0n, 2n);
  const a3 = xaAsm(
    xaR5xSse38(xaAsm(a2, movdquMx(6n, 0n, 0n), movdqaXx(2n, 0n)), 0n, 2n, 3n),
    addRi(6n, 12n),
    addRi(2n, 12n),
    addRi(10n, 12n),
    movRr(11n, 10n),
    addRi(11n, 16n),
    cmpRr(11n, 8n),
    jcc("be", 6n),
    movRr(0n, 10n),
    jmp(29n)
  );
  const a4 = xaR5xSplat32(xaAsm(
    a3,
    label(7n),
    cmpRi(8n, 16n),
    jcc("b", 11n),
    movRr(10n, 8n),
    andRi(10n, -16n),
    movRr(0n, 10n),
    pxorXx(2n, 2n)
  ), 3n, 11n, 252579084n);
  const a5 = xaR5xSse2(xaR5xSseImm(xaAsm(a4, label(8n), movdquXm(0n, 2n, 0n), movdqaXx(1n, 0n)), 115n, 7n, 1n, 4n), 252n, 0n, 1n);
  const a6 = xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaAsm(a5, movdqaXx(1n, 0n)), 115n, 7n, 1n, 8n), 252n, 0n, 1n), 252n, 0n, 2n);
  const a7 = xaAsm(
    xaR5xSse38(xaAsm(a6, movdquMx(6n, 0n, 0n), movdqaXx(2n, 0n)), 0n, 2n, 3n),
    addRi(6n, 16n),
    addRi(2n, 16n),
    subRi(10n, 16n),
    jcc("ne", 8n),
    jmp(29n)
  );
  const a8 = xaR5xSse2(xaR5xMovdXm(xaAsm(a7, label(11n), pxorXx(0n, 0n), xorRr(10n, 10n), label(12n)), 1n, 2n, 0n), 252n, 0n, 1n);
  const a9 = xaAsm(xaR5xPngStoreD4(a8, 0n), jcc("be", 12n), movRr(0n, 10n), jmp(29n));
  const a10 = xaAsm(xaR5xSse2(xaAsm(a9, label(9n)), 118n, 6n, 6n), movdqaXx(0n, 6n), xorRr(10n, 10n), label(10n));
  const a11 = xaR5xSse2(xaAsm(xaR5xMovdXm(a10, 2n, 1n, 0n), pxorXx(2n, 6n)), 224n, 0n, 2n);
  const a12 = xaR5xSse2(xaAsm(xaR5xMovdXm(a11, 1n, 2n, 0n), pxorXx(0n, 6n)), 252n, 0n, 1n);
  const a13 = xaAsm(xaR5xPngStoreD4(a12, 0n), pxorXx(0n, 6n), jcc("be", 10n), movRr(0n, 10n), jmp(29n));
  const a14 = xaR5xSplat32(xaAsm(a13, label(13n), pxorXx(0n, 0n), xorRr(10n, 10n)), 6n, 0n, 2139062143n);
  const a15 = xaR5xSse2(xaR5xMovdXm(xaR5xSse2(xaR5xSseImm(xaAsm(a14, label(14n)), 113n, 2n, 0n, 1n), 219n, 0n, 6n), 1n, 2n, 0n), 252n, 0n, 1n);
  return xaAsm(xaR5xPngStoreD4(a15, 0n), jcc("be", 14n), movRr(0n, 10n), jmp(29n));
}

/** Emit PNG Paeth (flt=4): VEX AVX2 18-op vpblendvb loop (6-cycle critical path) + SSSE3 fallback at label 17. */
// local
function xaR5xPngPaethOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label(17n),
    movRr(0n, 11n),
    andRi(0n, 15n),
    cmpRi(0n, 2n),
    jcc("e", "Lr5p_paeth_avx"),
    pxorXx(0n, 0n),
    pxorXx(1n, 1n),
    pxorXx(7n, 7n),
    xorRr(10n, 10n)
  );
  const a1 = xaR5xSse2(xaR5xMovdXm(xaR5xSse2(xaR5xMovdXm(xaAsm(a0, label(18n)), 2n, 2n, 0n), 96n, 2n, 7n), 3n, 1n, 0n), 96n, 3n, 7n);
  const a2 = xaR5xSse2(xaAsm(xaR5xSse2(xaAsm(a1, movdqaXx(4n, 3n)), 249n, 4n, 1n), movdqaXx(5n, 0n)), 249n, 5n, 1n);
  const a3 = xaR5xSse38(xaR5xSse38(xaR5xSse38(xaR5xSse2(xaAsm(a2, movdqaXx(6n, 4n)), 253n, 6n, 5n), 29n, 4n, 4n), 29n, 5n, 5n), 29n, 6n, 6n);
  const a4 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a3, movdqaXx(8n, 4n)), 234n, 8n, 5n), 101n, 4n, 5n), 101n, 8n, 6n);
  const a5 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a4, movdqaXx(9n, 3n)), 219n, 9n, 4n), 223n, 4n, 0n), 235n, 9n, 4n);
  const a6 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a5, movdqaXx(6n, 1n)), 219n, 6n, 8n), 223n, 8n, 9n), 235n, 6n, 8n);
  const a7 = xaR5xSse2(xaAsm(xaR5xSse2(a6, 252n, 2n, 6n), movdqaXx(0n, 2n), movdqaXx(1n, 3n)), 103n, 2n, 2n);
  const a8 = xaAsm(xaR5xPngStoreD4(a7, 2n), jcc("be", 18n), movRr(0n, 10n), jmp(29n));
  const v0 = xaAsm(
    xaR5xVex(xaR5xVex(xaR5xVex(xaAsm(a8, label("Lr5p_paeth_avx")), 1n, 0n, 0n, 0n, 239n, 0n, 0n, -1n), 1n, 0n, 0n, 1n, 239n, 1n, 1n, -1n), 1n, 0n, 0n, 7n, 239n, 7n, 7n, -1n),
    xorRr(10n, 10n),
    label("Lr5p_paeth_avx_lp")
  );
  const v1 = xaR5xVex(xaR5xRaw(xaR5xVex(xaR5xRaw(v0, [197n, 249n, 110n, 18n]), 1n, 0n, 0n, 2n, 96n, 2n, 7n, -1n), [197n, 249n, 110n, 25n]), 1n, 0n, 0n, 3n, 96n, 3n, 7n, -1n);
  const v2 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(v1, 1n, 0n, 0n, 3n, 249n, 4n, 1n, -1n), 1n, 0n, 0n, 0n, 249n, 5n, 1n, -1n), 1n, 0n, 0n, 4n, 253n, 6n, 5n, -1n), 2n, 0n, 0n, 0n, 29n, 4n, 4n, -1n), 2n, 0n, 0n, 0n, 29n, 5n, 5n, -1n), 2n, 0n, 0n, 0n, 29n, 6n, 6n, -1n);
  const v3 = xaR5xVex(xaR5xVex(xaR5xVex(v2, 1n, 0n, 0n, 4n, 234n, 8n, 5n, -1n), 1n, 0n, 0n, 4n, 101n, 4n, 5n, -1n), 1n, 0n, 0n, 8n, 101n, 8n, 6n, -1n);
  const v4 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(v3, 3n, 0n, 0n, 0n, 76n, 9n, 3n, 64n), 3n, 0n, 0n, 9n, 76n, 6n, 1n, 128n), 1n, 0n, 0n, 2n, 252n, 0n, 6n, -1n), 1n, 0n, 0n, 0n, 111n, 1n, 3n, -1n);
  const v5 = xaR5xRaw(xaR5xVex(v4, 1n, 0n, 0n, 0n, 103n, 2n, 0n, -1n), [197n, 249n, 126n, 22n]);
  return xaAsm(
    v5,
    addRr(6n, 9n),
    addRr(2n, 9n),
    addRr(1n, 9n),
    addRr(10n, 9n),
    movRr(11n, 10n),
    addRi(11n, 4n),
    cmpRr(11n, 8n),
    jcc("be", "Lr5p_paeth_avx_lp"),
    movRr(0n, 10n),
    jmp(29n)
  );
}

/**
 * Emit extended media-pack kernels on rt_r5_png_unfilter_hw:
 *   flt 7: pal8 RGB24 expand (returns -1 if any LUT entry < 0, else rb);
 *   flt 8: pal8 RGBA32 expand (returns rb);
 *   flt 12: i32-vec -> u8-vec (bpp 0=raw copy, 1=BGRA->RGBA, 2=SubtractGreen+BGRA->RGBA; returns rb).
 * Emit 8 pal8 RGB24 pixels (24B): 7 overlapping 32b stores + 1 exact 3B store, dual r10/r0 OOB OR-chains (4-cyc latency!).
 */
// local
function xaR5xPal8Rgb8px(acc: unknown, k: unknown): unknown {
  const a0 = xaR5xRaw(xaAsm(acc, movzxRm8(11n, 2n, k)), [66n, 139n, 60n, 153n]);
  const a1 = ((k === 1n) ? xaAsm(a0, movRr(0n, 7n)) : ((al_mod(k, 2n) === 1n) ? xaAsm(a0, orRr(0n, 7n)) : xaAsm(a0, orRr(10n, 7n))));
  if ((k === 7n)) {
    return xaAsm(xaR5xSt16(a1, 6n, 21n, 7n), shrRi(7n, 16n), movMr8(6n, 23n, 7n), orRr(10n, 0n));
  } else {
    return xaR5xPal8Rgb8px(xaAsm(a1, movMr32(6n, (k * 3n), 7n)), (k + 1n));
  }
}

/** Emit flt 7/8 (1-pass pal8 RGB24/RGBA32 LUT expand) and flt 12 (i32-vec -> u8-vec copy/BGRA->RGBA/Green+BGRA->RGBA). */
// local
function xaR5xPngExtOnto(acc: unknown): unknown {
  const p00 = xaAsm(
    acc,
    label("Lr5p_pal8_rgb"),
    xorRr(10n, 10n),
    shrRi(11n, 4n),
    push(3n),
    movRr(3n, 11n),
    label("Lr5p_pal8_row"),
    cmpRi(3n, 0n),
    jcc("e", "Lr5p_pal8_go"),
    movzxRm8(0n, 2n, 0n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5p_pal8_oob"),
    addRi(2n, 1n),
    label("Lr5p_pal8_go"),
    movRr(9n, 8n),
    label("Lr5p_pal8_rgb_lp"),
    cmpRi(9n, 8n),
    jcc("b", "Lr5p_pal8_rgb_t"),
    movRm(0n, 2n, 0n),
    movRr(11n, 0n)
  );
  const p0r = xaAsm(
    xaR5xRaw(p00, [73n, 193n, 203n, 8n]),
    cmpRr(0n, 11n),
    jcc("ne", "Lr5p_pal8_mix"),
    label("Lr5p_pal8_rep_ld"),
    movRr(11n, 0n),
    andRi(11n, 255n)
  );
  const p0r2 = xaAsm(
    xaR5xRaw(p0r, [66n, 139n, 60n, 153n]),
    orRr(10n, 7n),
    andRi(7n, 16777215n),
    movRr(11n, 7n),
    shlRi(11n, 24n),
    orRr(11n, 7n),
    shlRi(7n, 48n),
    orRr(11n, 7n),
    movqXr(0n, 11n),
    movdqaXx(3n, 0n),
    movRr(7n, 11n),
    shlRi(7n, 8n),
    andRi(11n, 16777215n),
    shrRi(11n, 16n),
    orRr(7n, 11n),
    movqXr(2n, 7n),
    movqRx(11n, 0n),
    movRr(7n, 11n),
    shlRi(7n, 16n),
    andRi(11n, 16777215n),
    shrRi(11n, 8n),
    orRr(7n, 11n),
    movqXr(1n, 7n)
  );
  const p0r2b = xaR5xMovqMx(xaAsm(
    xaR5xRaw(p0r2, [102n, 15n, 108n, 194n, 102n, 15n, 108n, 209n, 102n, 15n, 108n, 203n]),
    label("Lr5p_pal8_rep"),
    cmpRi(9n, 16n),
    jcc("b", "Lr5p_pal8_rep8"),
    movRm(11n, 2n, 8n),
    cmpRr(0n, 11n),
    jcc("ne", "Lr5p_pal8_rep8"),
    label("Lr5p_pal8_rep16"),
    movdquMx(6n, 0n, 0n),
    movdquMx(6n, 16n, 1n),
    movdquMx(6n, 32n, 2n),
    addRi(2n, 16n),
    addRi(6n, 48n),
    subRi(9n, 16n),
    cmpRi(9n, 16n),
    jcc("b", "Lr5p_pal8_r8c"),
    movRm(11n, 2n, 0n),
    cmpRr(0n, 11n),
    jcc("ne", "Lr5p_pal8_rnw"),
    movRm(11n, 2n, 8n),
    cmpRr(0n, 11n),
    jcc("e", "Lr5p_pal8_rep16"),
    label("Lr5p_pal8_rep8"),
    movdquMx(6n, 0n, 0n)
  ), 6n, 16n, 1n);
  const p0r3 = xaAsm(
    xaR5xRaw(xaAsm(
      p0r2b,
      addRi(2n, 8n),
      addRi(6n, 24n),
      subRi(9n, 8n),
      label("Lr5p_pal8_r8c"),
      cmpRi(9n, 8n),
      jcc("b", "Lr5p_pal8_rgb_t"),
      movRm(11n, 2n, 0n),
      cmpRr(0n, 11n),
      jcc("e", "Lr5p_pal8_rep"),
      label("Lr5p_pal8_rnw"),
      movRr(0n, 11n),
      movRr(11n, 0n)
    ), [73n, 193n, 203n, 8n]),
    cmpRr(0n, 11n),
    jcc("e", "Lr5p_pal8_rep_ld"),
    label("Lr5p_pal8_mix")
  );
  const p02 = xaR5xPal8Rgb8px(p0r3, 0n);
  const p0 = xaAsm(
    p02,
    addRi(2n, 8n),
    addRi(6n, 24n),
    subRi(9n, 8n),
    jmp("Lr5p_pal8_rgb_lp"),
    label("Lr5p_pal8_rgb_t"),
    cmpRi(9n, 0n),
    jcc("e", "Lr5p_pal8_row_dn"),
    movzxRm8(11n, 2n, 0n),
    shlRi(11n, 2n),
    addRr(11n, 1n),
    movRm32(0n, 11n, 0n),
    orRr(10n, 0n)
  );
  const p1 = xaAsm(
    xaR5xSt3Eax(p0, 6n),
    addRi(2n, 1n),
    addRi(6n, 3n),
    subRi(9n, 1n),
    jmp("Lr5p_pal8_rgb_t"),
    label("Lr5p_pal8_row_dn"),
    cmpRi(3n, 1n),
    jcc("le", "Lr5p_pal8_rgb_end"),
    subRi(3n, 1n),
    jmp("Lr5p_pal8_row"),
    label("Lr5p_pal8_rgb_end"),
    pop(3n),
    movsxRr(32n, 10n, 10n),
    cmpRi(10n, 0n),
    jcc("l", "Lr5p_pal8_oob_p"),
    movRr(0n, 8n),
    jmp(29n),
    label("Lr5p_pal8_oob"),
    pop(3n),
    label("Lr5p_pal8_oob_p"),
    movRi(0n, -1n),
    jmp(29n),
    label("Lr5p_pal8_rgba"),
    movRr(9n, 8n),
    label("Lr5p_pal8_rgba_q"),
    cmpRi(9n, 4n),
    jcc("b", "Lr5p_pal8_rgba_t"),
    movzxRm8(11n, 2n, 0n),
    shlRi(11n, 2n),
    addRr(11n, 1n),
    movRm32(0n, 11n, 0n),
    movMr32(6n, 0n, 0n),
    movzxRm8(11n, 2n, 1n),
    shlRi(11n, 2n),
    addRr(11n, 1n),
    movRm32(0n, 11n, 0n),
    movMr32(6n, 4n, 0n),
    movzxRm8(11n, 2n, 2n),
    shlRi(11n, 2n),
    addRr(11n, 1n),
    movRm32(0n, 11n, 0n),
    movMr32(6n, 8n, 0n),
    movzxRm8(11n, 2n, 3n),
    shlRi(11n, 2n),
    addRr(11n, 1n),
    movRm32(0n, 11n, 0n),
    movMr32(6n, 12n, 0n),
    addRi(2n, 4n),
    addRi(6n, 16n),
    subRi(9n, 4n),
    jmp("Lr5p_pal8_rgba_q"),
    label("Lr5p_pal8_rgba_t"),
    cmpRi(9n, 0n),
    jcc("e", "Lr5p_pal8_rgba_end"),
    movzxRm8(11n, 2n, 0n),
    shlRi(11n, 2n),
    addRr(11n, 1n),
    movRm32(0n, 11n, 0n),
    movMr32(6n, 0n, 0n),
    addRi(2n, 1n),
    addRi(6n, 4n),
    subRi(9n, 1n),
    jmp("Lr5p_pal8_rgba_t"),
    label("Lr5p_pal8_rgba_end"),
    movRr(0n, 8n),
    jmp(29n)
  );
  const u0 = xaAsm(
    p1,
    label("Lr5p_i32u8"),
    cmpRi(9n, 0n),
    jcc("e", "Lr5p_i32c_go"),
    cmpRi(9n, 3n),
    jcc("ne", "Lr5p_i32u8_swz"),
    label("Lr5p_i32c_go"),
    movRr(7n, 6n),
    movRr(10n, 8n),
    andRi(11n, 15n),
    cmpRi(11n, 2n),
    jcc("ne", "Lr5p_i32c_sse"),
    label("Lr5p_i32c_avx"),
    cmpRi(10n, 8n),
    jcc("b", "Lr5p_i32c_avxd"),
    vmovdquYm(0n, 2n, 0n),
    vmovdquMy(6n, 0n, 0n),
    addRi(2n, 32n),
    addRi(6n, 32n),
    subRi(10n, 8n),
    jmp("Lr5p_i32c_avx"),
    label("Lr5p_i32c_avxd"),
    vzeroupper(),
    label("Lr5p_i32c_sse"),
    cmpRi(10n, 4n),
    jcc("b", "Lr5p_i32c_s"),
    movdquXm(0n, 2n, 0n),
    movdquMx(6n, 0n, 0n),
    addRi(2n, 16n),
    addRi(6n, 16n),
    subRi(10n, 4n),
    jmp("Lr5p_i32c_sse"),
    label("Lr5p_i32c_s"),
    cmpRi(10n, 0n),
    jcc("e", "Lr5p_i32c_p2"),
    movRm32(0n, 2n, 0n),
    movMr32(6n, 0n, 0n),
    addRi(2n, 4n),
    addRi(6n, 4n),
    subRi(10n, 1n),
    jmp("Lr5p_i32c_s"),
    label("Lr5p_i32c_p2"),
    cmpRi(9n, 3n),
    jcc("ne", "Lr5p_i32c_end"),
    movRi(10n, 2047n),
    label("Lr5p_p2_lp"),
    movRr(2n, 10n),
    shlRi(2n, 2n),
    addRr(2n, 7n),
    movRm32(0n, 2n, 0n),
    movRr(6n, 0n),
    subRi(6n, 16777216n),
    cmpRi(6n, 16777216n),
    jcc("ae", "Lr5p_p2_nx"),
    movRr(1n, 0n),
    andRi(1n, 15n),
    cmpRi(1n, 10n),
    jcc("a", "Lr5p_p2_nx"),
    movRr(11n, 10n),
    shrRcl(11n),
    shlRi(11n, 2n),
    addRr(11n, 7n),
    movRm32(11n, 11n, 0n),
    movRr(6n, 11n),
    subRi(6n, 16777216n),
    cmpRi(6n, 16777216n),
    jcc("ae", "Lr5p_p2_nx"),
    movRr(6n, 11n),
    andRi(6n, 15n),
    addRr(6n, 1n),
    cmpRi(6n, 11n),
    jcc("a", "Lr5p_p2_nx"),
    andRi(0n, 65280n),
    andRi(11n, 65280n),
    shlRi(11n, 8n),
    orRr(0n, 11n),
    orRr(0n, 6n),
    orRi(0n, 33554432n),
    movMr32(2n, 0n, 0n),
    label("Lr5p_p2_nx"),
    subRi(10n, 1n),
    jcc("ge", "Lr5p_p2_lp"),
    label("Lr5p_i32c_end"),
    movRr(0n, 8n),
    jmp(29n)
  );
  const u1 = xaR5xLd128(xaR5xLd128(xaAsm(u0, label("Lr5p_i32u8_swz"), subRi(4n, 32n)), 2n, 0n, 0n, [50331906n, 117703942n, 185075978n, 252448014n]), 3n, 0n, 16n, [2147581953n, 2147844101n, 2148106249n, 2148368397n]);
  const u2 = xaAsm(
    u1,
    addRi(4n, 32n),
    movRr(10n, 8n),
    andRi(11n, 15n),
    cmpRi(11n, 2n),
    jcc("ne", "Lr5p_i32s_sse")
  );
  const u3 = xaAsm(
    xaR5xVex(xaR5xVex(u2, 3n, 0n, 1n, 2n, 56n, 2n, 2n, 1n), 3n, 0n, 1n, 3n, 56n, 3n, 3n, 1n),
    cmpRi(9n, 2n),
    jcc("e", "Lr5p_i32g_avx"),
    label("Lr5p_i32s_avx"),
    cmpRi(10n, 8n),
    jcc("b", "Lr5p_i32s_avxd"),
    vmovdquYm(0n, 2n, 0n)
  );
  const u4 = xaAsm(
    xaR5xVex(u3, 2n, 0n, 1n, 0n, 0n, 0n, 2n, -1n),
    vmovdquMy(6n, 0n, 0n),
    addRi(2n, 32n),
    addRi(6n, 32n),
    subRi(10n, 8n),
    jmp("Lr5p_i32s_avx"),
    label("Lr5p_i32g_avx"),
    cmpRi(10n, 8n),
    jcc("b", "Lr5p_i32s_avxd"),
    vmovdquYm(0n, 2n, 0n)
  );
  const u5 = xaAsm(
    xaR5xVex(xaR5xVex(xaR5xVex(u4, 2n, 0n, 1n, 0n, 0n, 1n, 3n, -1n), 1n, 0n, 1n, 0n, 252n, 0n, 1n, -1n), 2n, 0n, 1n, 0n, 0n, 0n, 2n, -1n),
    vmovdquMy(6n, 0n, 0n),
    addRi(2n, 32n),
    addRi(6n, 32n),
    subRi(10n, 8n),
    jmp("Lr5p_i32g_avx"),
    label("Lr5p_i32s_avxd"),
    vzeroupper(),
    label("Lr5p_i32s_sse"),
    cmpRi(10n, 4n),
    jcc("b", "Lr5p_i32s_tail"),
    movdquXm(0n, 2n, 0n),
    cmpRi(9n, 2n),
    jcc("ne", "Lr5p_i32s_sse1"),
    movdqaXx(1n, 0n)
  );
  const u6 = xaAsm(xaR5xSse2(xaR5xSse38(u5, 0n, 1n, 3n), 252n, 0n, 1n), label("Lr5p_i32s_sse1"));
  const u7 = xaAsm(
    xaR5xSse38(u6, 0n, 0n, 2n),
    movdquMx(6n, 0n, 0n),
    addRi(2n, 16n),
    addRi(6n, 16n),
    subRi(10n, 4n),
    jmp("Lr5p_i32s_sse"),
    label("Lr5p_i32s_tail"),
    cmpRi(10n, 0n),
    jcc("e", "Lr5p_i32c_end")
  );
  const u8 = xaAsm(xaR5xMovdXm(u7, 0n, 2n, 0n), cmpRi(9n, 2n), jcc("ne", "Lr5p_i32s_t1"), movdqaXx(1n, 0n));
  const u9 = xaR5xMovdMx(xaR5xSse38(xaAsm(xaR5xSse2(xaR5xSse38(u8, 0n, 1n, 3n), 252n, 0n, 1n), label("Lr5p_i32s_t1")), 0n, 0n, 2n), 6n, 0n, 0n);
  return xaAsm(u9, addRi(2n, 4n), addRi(6n, 4n), subRi(10n, 1n), jmp("Lr5p_i32s_tail"));
}

/** Emit PNG bpp=1 (Sub 16B Hillis-Steele, Avg, FirstRowAvg, branchless Paeth) and bpp=2 Sub 16B Hillis-Steele. */
// local
function xaR5xPngBpp12Onto(acc: unknown): unknown {
  const a0 = xaR5xSplat32(xaAsm(
    acc,
    label(23n),
    cmpRi(8n, 16n),
    jcc("b", 28n),
    movRr(10n, 8n),
    andRi(10n, -16n),
    movRr(0n, 10n),
    pxorXx(2n, 2n)
  ), 3n, 11n, 252645135n);
  const a1 = xaR5xSse2(xaR5xSseImm(xaAsm(a0, label(24n), movdquXm(0n, 2n, 0n), movdqaXx(1n, 0n)), 115n, 7n, 1n, 1n), 252n, 0n, 1n);
  const a2 = xaR5xSse2(xaR5xSseImm(xaAsm(a1, movdqaXx(1n, 0n)), 115n, 7n, 1n, 2n), 252n, 0n, 1n);
  const a3 = xaR5xSse2(xaR5xSseImm(xaAsm(a2, movdqaXx(1n, 0n)), 115n, 7n, 1n, 4n), 252n, 0n, 1n);
  const a4 = xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaAsm(a3, movdqaXx(1n, 0n)), 115n, 7n, 1n, 8n), 252n, 0n, 1n), 252n, 0n, 2n);
  const a5 = xaAsm(
    xaR5xSse38(xaAsm(a4, movdquMx(6n, 0n, 0n), movdqaXx(2n, 0n)), 0n, 2n, 3n),
    addRi(6n, 16n),
    addRi(2n, 16n),
    subRi(10n, 16n),
    jcc("ne", 24n),
    jmp(29n)
  );
  const a6 = xaR5xSplat32(xaAsm(
    a5,
    label(25n),
    cmpRi(8n, 16n),
    jcc("b", 15n),
    movRr(10n, 8n),
    andRi(10n, -16n),
    movRr(0n, 10n),
    pxorXx(2n, 2n)
  ), 3n, 11n, 252579598n);
  const a7 = xaR5xSse2(xaR5xSseImm(xaAsm(a6, label(26n), movdquXm(0n, 2n, 0n), movdqaXx(1n, 0n)), 115n, 7n, 1n, 2n), 252n, 0n, 1n);
  const a8 = xaR5xSse2(xaR5xSseImm(xaAsm(a7, movdqaXx(1n, 0n)), 115n, 7n, 1n, 4n), 252n, 0n, 1n);
  const a9 = xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaAsm(a8, movdqaXx(1n, 0n)), 115n, 7n, 1n, 8n), 252n, 0n, 1n), 252n, 0n, 2n);
  const a10 = xaAsm(
    xaR5xSse38(xaAsm(a9, movdquMx(6n, 0n, 0n), movdqaXx(2n, 0n)), 0n, 2n, 3n),
    addRi(6n, 16n),
    addRi(2n, 16n),
    subRi(10n, 16n),
    jcc("ne", 26n),
    jmp(29n),
    label(15n),
    andRi(11n, 16n),
    cmpRi(11n, 0n),
    jcc("e", 28n),
    jmp(11n)
  );
  const a11 = xaAsm(
    a10,
    label(27n),
    movzxRm8(0n, 2n, 0n),
    movzxRm8(7n, 1n, 0n),
    addRr(9n, 7n),
    shrRi(9n, 1n),
    addRr(9n, 0n),
    andRi(9n, 255n),
    movMr8(6n, 0n, 9n),
    addRi(6n, 1n),
    addRi(2n, 1n),
    addRi(1n, 1n),
    subRi(10n, 1n),
    jcc("ne", 27n),
    movRr(0n, 8n),
    jmp(29n),
    label(30n),
    movzxRm8(0n, 2n, 0n),
    shrRi(9n, 1n),
    addRr(9n, 0n),
    andRi(9n, 255n),
    movMr8(6n, 0n, 9n),
    addRi(6n, 1n),
    addRi(2n, 1n),
    subRi(10n, 1n),
    jcc("ne", 30n),
    movRr(0n, 8n),
    jmp(29n),
    label(22n),
    cmpRi(8n, 0n),
    jcc("e", 28n),
    cmpRi(7n, 1n),
    jcc("e", 23n),
    cmpRi(7n, 6n),
    jcc("e", 23n),
    xorRr(9n, 9n),
    movRr(10n, 8n),
    cmpRi(7n, 3n),
    jcc("e", 27n),
    cmpRi(7n, 5n),
    jcc("e", 30n),
    cmpRi(7n, 4n),
    jcc("ne", 28n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    xorRr(9n, 9n),
    xorRr(10n, 10n),
    movRr(14n, 8n),
    label(31n),
    movzxRm8(11n, 1n, 0n),
    movRr(0n, 11n),
    subRr(0n, 10n),
    movRr(7n, 9n),
    subRr(7n, 10n),
    movRr(3n, 0n),
    addRr(3n, 7n),
    movRr(13n, 0n),
    negR(13n),
    cmovcc("g", 0n, 13n),
    movRr(13n, 7n),
    negR(13n),
    cmovcc("g", 7n, 13n),
    movRr(13n, 3n),
    negR(13n),
    cmovcc("g", 3n, 13n),
    movRr(12n, 9n),
    cmpRr(7n, 0n),
    cmovcc("l", 0n, 7n),
    cmovcc("l", 12n, 11n),
    cmpRr(3n, 0n),
    cmovcc("l", 12n, 10n),
    movzxRm8(0n, 2n, 0n),
    addRr(12n, 0n),
    andRi(12n, 255n),
    movMr8(6n, 0n, 12n),
    movRr(9n, 12n),
    movRr(10n, 11n),
    addRi(6n, 1n),
    addRi(2n, 1n),
    addRi(1n, 1n),
    subRi(14n, 1n),
    jcc("ne", 31n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    movRr(0n, 8n),
    jmp(29n)
  );
  return a11;
}

/**
 * Emit one unrolled branchless 1-lit/2-lit lookup+store step for flt 13 (single branch, zero 1-vs-2 mispredict).
 * Entry encoding (u32): [0x01000000..0x02FFFFFF] = valid 1-lit/2-lit ((cnt<<24)|(sym1<<16)|(sym0<<8)|len);
 * >= 0x04000000 = empty/EOB/match/secondary. Zero-extended 32-bit SIB load: mov edx, [r15 + rdx*4].
 */
// local
function xaR5xInflateLitStep(acc: unknown, mlbl: unknown): unknown {
  return xaAsm(
    xaR5xRaw(xaAsm(acc, movRr(2n, 0n), andRi(2n, 2047n)), [65n, 139n, 20n, 151n]),
    movRr(6n, 2n),
    subRi(6n, 16777216n),
    cmpRi(6n, 33554432n),
    jcc("ae", mlbl),
    movRr(1n, 2n),
    andRi(1n, 15n),
    shrRcl(0n),
    subRr(9n, 1n),
    shrRi(2n, 8n),
    movMr16(14n, 0n, 2n),
    shrRi(2n, 16n),
    addRr(14n, 2n)
  );
}

/**
 * Emit flt 13 (R5 DEFLATE fast inflate): branchless 64-bit refill, branchless 1/2-lit 11-bit lt, 2-level sec, 10-bit dt, dist=1/2/3/4 RLE.
 * Table layout (16384B): [0..2047]=11-bit primary lt, [2048..3071]=secondary lt, [3072..4095]=10-bit primary dt (+12288B).
 */
// local
function xaR5xInflateOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    xaR5xSt32s(xaAsm(
      acc,
      label("Lr5p_inf"),
      push(5n),
      push(3n),
      push(12n),
      push(13n),
      push(14n),
      push(15n),
      subRi(4n, 56n),
      movMr(4n, 0n, 6n),
      movRr(5n, 2n),
      movRr(15n, 1n),
      addRr(8n, 6n),
      movMr(4n, 8n, 8n)
    ), 0n, 16n, [65536n, 458755n, 2031631n, 8323135n, 33489151n, 134153215n, 536809471n, 2147450879n]),
    movRm(10n, 8n, 0n),
    movRm(14n, 8n, 8n),
    movRm(12n, 8n, 16n),
    movRm(13n, 8n, 24n),
    addRr(14n, 6n),
    addRr(13n, 6n),
    shrRi(12n, 3n),
    addRr(12n, 5n),
    movRr(3n, 10n),
    shrRi(3n, 3n),
    addRr(3n, 5n),
    xorRr(0n, 0n),
    xorRr(9n, 9n),
    movRr(1n, 10n),
    andRi(1n, 7n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5p_inf_lp"),
    movzxRm8(0n, 3n, 0n),
    shrRcl(0n),
    movRi(9n, 8n),
    subRr(9n, 1n),
    addRi(3n, 1n),
    label("Lr5p_inf_lp"),
    cmpRr(3n, 12n),
    jcc("a", "Lr5p_inf_done"),
    cmpRr(14n, 13n),
    jcc("a", "Lr5p_inf_done"),
    movRm(6n, 3n, 0n),
    movRr(1n, 9n),
    shlRcl(6n),
    orRr(0n, 6n),
    movRi(1n, 63n),
    subRr(1n, 9n),
    shrRi(1n, 3n),
    addRr(3n, 1n),
    orRi(9n, 56n)
  );
  const a1 = xaR5xInflateLitStep(xaR5xInflateLitStep(xaR5xInflateLitStep(xaR5xInflateLitStep(a0, "Lr5p_inf_m0"), "Lr5p_inf_m0"), "Lr5p_inf_m"), "Lr5p_inf_m");
  const a5a = xaAsm(
    a1,
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_m"),
    cmpRi(2n, 134217728n),
    jcc("b", "Lr5p_inf_done"),
    cmpRi(9n, 44n),
    jcc("ae", "Lr5p_inf_mr"),
    cmpRr(3n, 12n),
    jcc("a", "Lr5p_inf_done"),
    movRm(6n, 3n, 0n),
    movRr(1n, 9n),
    shlRcl(6n),
    orRr(0n, 6n),
    movRi(1n, 63n),
    subRr(1n, 9n),
    shrRi(1n, 3n),
    addRr(3n, 1n),
    orRi(9n, 56n),
    jmp("Lr5p_inf_mr"),
    label("Lr5p_inf_m0"),
    cmpRi(2n, 134217728n),
    jcc("b", "Lr5p_inf_done"),
    label("Lr5p_inf_mr"),
    cmpRi(2n, 536870912n),
    jcc("b", "Lr5p_inf_mgo"),
    movRr(1n, 2n),
    andRi(1n, 15n),
    cmpRi(1n, 1n),
    jcc("b", "Lr5p_inf_done"),
    cmpRi(1n, 4n),
    jcc("a", "Lr5p_inf_done"),
    movRr(6n, 2n),
    shrRi(6n, 4n),
    andRi(6n, 4095n),
    movRi(7n, 1n),
    shlRcl(7n),
    subRi(7n, 1n),
    movRr(11n, 0n),
    shrRi(11n, 11n),
    andRr(11n, 7n),
    addRr(6n, 11n),
    cmpRi(6n, 3072n),
    jcc("ae", "Lr5p_inf_done"),
    shlRi(6n, 2n),
    addRr(6n, 15n),
    movRm32(2n, 6n, 0n),
    cmpRi(2n, 134217728n),
    jcc("ae", "Lr5p_inf_mgo"),
    movRr(6n, 2n),
    subRi(6n, 16777216n),
    cmpRi(6n, 16777216n),
    jcc("ae", "Lr5p_inf_done"),
    movRr(1n, 2n),
    andRi(1n, 15n),
    cmpRi(1n, 12n),
    jcc("b", "Lr5p_inf_done"),
    movRr(6n, 2n),
    shrRi(6n, 8n),
    movMr8(14n, 0n, 6n),
    addRi(14n, 1n),
    shrRcl(0n),
    subRr(9n, 1n),
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_mgo"),
    cmpRi(2n, 268435456n),
    jcc("ae", "Lr5p_inf_done"),
    movRr(1n, 2n),
    andRi(1n, 15n),
    jcc("e", "Lr5p_inf_done"),
    movRr(6n, 2n),
    shrRi(6n, 22n),
    andRi(6n, 7n),
    movRr(11n, 0n),
    shrRcl(11n),
    movRr(7n, 1n),
    addRr(7n, 6n)
  );
  const a5b = xaAsm(
    xaR5xRaw(a5a, [15n, 183n, 116n, 116n, 16n]),
    andRr(11n, 6n),
    shrRi(2n, 13n),
    andRi(2n, 511n),
    addRr(2n, 11n),
    movRr(6n, 2n),
    subRi(6n, 1n),
    cmpRi(6n, 257n),
    jcc("a", "Lr5p_inf_done"),
    movRr(10n, 0n),
    movRr(1n, 7n),
    shrRcl(10n),
    movRr(6n, 10n),
    andRi(6n, 1023n)
  );
  const a5c = xaAsm(
    xaR5xRaw(a5b, [65n, 139n, 180n, 183n, 0n, 48n, 0n, 0n]),
    cmpRi(6n, 268435456n),
    jcc("ae", "Lr5p_inf_done"),
    movRr(1n, 6n),
    andRi(1n, 15n),
    jcc("e", "Lr5p_inf_done"),
    movRr(11n, 10n),
    shrRcl(11n),
    movRr(10n, 6n),
    shrRi(10n, 24n),
    andRi(10n, 15n),
    addRr(7n, 1n),
    addRr(7n, 10n),
    cmpRr(7n, 9n),
    jcc("a", "Lr5p_inf_done")
  );
  const a5d = xaAsm(
    xaR5xRaw(a5c, [70n, 15n, 183n, 84n, 84n, 16n]),
    andRr(11n, 10n),
    shrRi(6n, 9n),
    andRi(6n, 32767n),
    addRr(6n, 11n),
    movRm(10n, 4n, 0n),
    movRr(11n, 14n),
    subRr(11n, 10n),
    subRi(6n, 1n),
    cmpRr(6n, 11n),
    jcc("ae", "Lr5p_inf_done"),
    addRi(6n, 1n),
    movRr(1n, 7n),
    shrRcl(0n),
    subRr(9n, 7n),
    movRr(7n, 14n),
    addRr(14n, 2n),
    movRr(10n, 7n),
    subRr(10n, 6n),
    cmpRi(6n, 16n),
    jcc("b", "Lr5p_inf_csmall"),
    movdquXm(0n, 10n, 0n),
    movdquMx(7n, 0n, 0n),
    movdquXm(0n, 10n, 16n),
    movdquMx(7n, 16n, 0n),
    cmpRi(2n, 32n),
    jcc("le", "Lr5p_inf_lp"),
    addRi(10n, 32n),
    addRi(7n, 32n),
    subRi(2n, 32n),
    label("Lr5p_inf_csixteen"),
    movdquXm(0n, 10n, 0n),
    movdquMx(7n, 0n, 0n),
    addRi(10n, 16n),
    addRi(7n, 16n),
    subRi(2n, 16n),
    cmpRi(2n, 0n),
    jcc("g", "Lr5p_inf_csixteen"),
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_csmall"),
    cmpRi(6n, 1n),
    jcc("ne", "Lr5p_inf_cd2"),
    movzxRm8(11n, 10n, 0n),
    movRi(1n, 72340172838076673n),
    imulRr(11n, 1n),
    label("Lr5p_inf_rle"),
    movqXr(0n, 11n)
  );
  const a5e = xaAsm(
    xaR5xRaw(a5d, [102n, 15n, 108n, 192n]),
    movdquMx(7n, 0n, 0n),
    movdquMx(7n, 16n, 0n),
    cmpRi(2n, 32n),
    jcc("le", "Lr5p_inf_lp"),
    addRi(7n, 32n),
    subRi(2n, 32n),
    label("Lr5p_inf_rle16_lp"),
    movdquMx(7n, 0n, 0n),
    addRi(7n, 16n),
    subRi(2n, 16n),
    cmpRi(2n, 0n),
    jcc("g", "Lr5p_inf_rle16_lp"),
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_cd2"),
    cmpRi(6n, 2n),
    jcc("ne", "Lr5p_inf_cd34"),
    movzxRm16(11n, 10n, 0n),
    movRr(1n, 11n),
    shlRi(1n, 16n),
    orRr(11n, 1n),
    movRr(1n, 11n),
    shlRi(1n, 32n),
    orRr(11n, 1n),
    jmp("Lr5p_inf_rle"),
    label("Lr5p_inf_cd34"),
    cmpRi(6n, 4n),
    jcc("ne", "Lr5p_inf_cd3"),
    movRm32(11n, 10n, 0n),
    movRr(1n, 11n),
    shlRi(1n, 32n),
    orRr(11n, 1n),
    jmp("Lr5p_inf_rle"),
    label("Lr5p_inf_cd3"),
    cmpRi(6n, 3n),
    jcc("ne", "Lr5p_inf_ceight"),
    movRm32(11n, 10n, 0n),
    andRi(11n, 16777215n),
    movRr(1n, 11n),
    shlRi(1n, 24n),
    orRr(11n, 1n),
    label("Lr5p_inf_rle3"),
    movMr(7n, 0n, 11n),
    addRi(7n, 6n),
    subRi(2n, 6n),
    jcc("g", "Lr5p_inf_rle3"),
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_ceight"),
    cmpRi(6n, 8n),
    jcc("b", "Lr5p_inf_cone"),
    label("Lr5p_inf_ceight_lp"),
    movRm(11n, 10n, 0n),
    movMr(7n, 0n, 11n),
    addRi(10n, 8n),
    addRi(7n, 8n),
    subRi(2n, 8n),
    jcc("g", "Lr5p_inf_ceight_lp"),
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_cone"),
    movzxRm8(11n, 10n, 0n),
    movMr8(7n, 0n, 11n),
    addRi(10n, 1n),
    addRi(7n, 1n),
    subRi(2n, 1n),
    jcc("g", "Lr5p_inf_cone"),
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_done"),
    movRm(8n, 4n, 8n),
    movRm(10n, 4n, 0n),
    subRr(3n, 5n),
    shlRi(3n, 3n),
    subRr(3n, 9n),
    movMr(8n, 0n, 3n),
    subRr(14n, 10n),
    movMr(8n, 8n, 14n),
    addRi(4n, 56n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    jmp(29n)
  );
  return a5e;
}

/**
 * Emit 15-diagonal pure-VEX in-register 8x8 i16 Zigzag from xmm0..xmm7 (rows 0..7) -> [rsp+0..127]
 * AND builds the exact 64-bit zigzag nonzero bitmask directly into r5(rbp) IN REGISTERS (ZERO [rsp] readback = ZERO store-forwarding stall!).
 * Expects rev16 vpshufb mask [14,15,12,13,...,0,1] at [rsp+rev-off] (16B). Clobbers xmm0..xmm15, rax(0), rcx(1), rdx(2), r5(rbp).
 */
// local
function xaR5xZz16Store(acc: unknown, revOff: unknown): unknown {
  const a0 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(acc, 3n, 0n, 0n, 1n, 15n, 1n, 1n, 14n), 3n, 0n, 0n, 2n, 15n, 2n, 2n, 12n), 3n, 0n, 0n, 3n, 15n, 3n, 3n, 10n), 3n, 0n, 0n, 4n, 15n, 4n, 4n, 8n), 3n, 0n, 0n, 5n, 15n, 5n, 5n, 6n), 3n, 0n, 0n, 6n, 15n, 6n, 6n, 4n), 3n, 0n, 0n, 7n, 15n, 7n, 7n, 2n);
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xTr8x8Reg(a0), 1n, 0n, 2n, 111n, 15n, 4n, revOff), 2n, 0n, 0n, 0n, 0n, 0n, 15n, -1n), 2n, 0n, 0n, 4n, 0n, 4n, 15n, -1n), 2n, 0n, 0n, 8n, 0n, 8n, 15n, -1n), 2n, 0n, 0n, 10n, 0n, 10n, 15n, -1n);
  const m0 = xaAsm(
    xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a1, 1n, 0n, 0n, 15n, 239n, 15n, 15n, -1n), 1n, 0n, 0n, 0n, 117n, 12n, 15n, -1n), 1n, 0n, 0n, 2n, 117n, 13n, 15n, -1n), 1n, 0n, 0n, 12n, 99n, 12n, 13n, -1n), 1n, 0n, 0n, 0n, 215n, 0n, 12n, -1n),
    xorRi(0n, 65535n),
    movRr(5n, 0n),
    shrRi(5n, 7n),
    andRi(5n, 7n),
    movRr(2n, 0n),
    andRi(2n, 127n),
    shlRi(2n, 36n),
    orRr(5n, 2n),
    shrRi(0n, 10n),
    shlRi(0n, 43n),
    orRr(5n, 0n)
  );
  const m1 = xaAsm(
    xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(m0, 1n, 0n, 0n, 4n, 117n, 12n, 15n, -1n), 1n, 0n, 0n, 6n, 117n, 13n, 15n, -1n), 1n, 0n, 0n, 12n, 99n, 12n, 13n, -1n), 1n, 0n, 0n, 0n, 215n, 0n, 12n, -1n),
    xorRi(0n, 65535n),
    movRr(2n, 0n),
    shrRi(2n, 5n),
    andRi(2n, 127n),
    shlRi(2n, 3n),
    orRr(5n, 2n),
    movRr(2n, 0n),
    andRi(2n, 31n),
    shlRi(2n, 49n),
    orRr(5n, 2n),
    shrRi(0n, 12n),
    shlRi(0n, 54n),
    orRr(5n, 0n)
  );
  const m2 = xaAsm(
    xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(m1, 1n, 0n, 0n, 8n, 117n, 12n, 15n, -1n), 1n, 0n, 0n, 9n, 117n, 13n, 15n, -1n), 1n, 0n, 0n, 12n, 99n, 12n, 13n, -1n), 1n, 0n, 0n, 0n, 215n, 0n, 12n, -1n),
    xorRi(0n, 65535n),
    movRr(2n, 0n),
    shrRi(2n, 3n),
    andRi(2n, 2047n),
    shlRi(2n, 10n),
    orRr(5n, 2n),
    movRr(2n, 0n),
    andRi(2n, 7n),
    shlRi(2n, 58n),
    orRr(5n, 2n),
    shrRi(0n, 14n),
    shlRi(0n, 61n),
    orRr(5n, 0n)
  );
  const m3 = xaAsm(
    xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(m2, 1n, 0n, 0n, 10n, 117n, 12n, 15n, -1n), 1n, 0n, 0n, 11n, 117n, 13n, 15n, -1n), 1n, 0n, 0n, 12n, 99n, 12n, 13n, -1n), 1n, 0n, 0n, 0n, 215n, 0n, 12n, -1n),
    xorRi(0n, 65535n),
    movRr(2n, 0n),
    shrRi(2n, 1n),
    shlRi(2n, 21n),
    orRr(5n, 2n),
    andRi(0n, 1n),
    shlRi(0n, 63n),
    orRr(5n, 0n)
  );
  const a2 = xaAsm(
    xaR5xVex(xaR5xVex(m3, 1n, 0n, 0n, 12n, 115n, 3n, 0n, 14n), 1n, 0n, 0n, 0n, 126n, 12n, 0n, -1n),
    movMr16(4n, 0n, 0n)
  );
  const a3 = xaR5xVmem(xaR5xVmem(xaR5xVex(xaR5xVmem(a2, 1n, 0n, 1n, 126n, 2n, 4n, 2n), 1n, 0n, 0n, 12n, 115n, 3n, 4n, 10n), 1n, 0n, 1n, 214n, 12n, 4n, 6n), 1n, 0n, 1n, 214n, 6n, 4n, 12n);
  const a4 = xaR5xVmem(xaR5xVmem(xaR5xVex(xaR5xVmem(xaR5xVmem(xaR5xVex(a3, 1n, 0n, 0n, 12n, 115n, 3n, 8n, 6n), 1n, 0n, 2n, 127n, 12n, 4n, 20n), 1n, 0n, 2n, 127n, 9n, 4n, 30n), 1n, 0n, 0n, 12n, 115n, 3n, 10n, 2n), 1n, 0n, 2n, 127n, 12n, 4n, 42n), 1n, 0n, 2n, 127n, 11n, 4n, 56n);
  const a5 = xaR5xVmem(xaR5xVmem(xaR5xVex(xaR5xVmem(xaR5xVmem(xaR5xVex(xaR5xVmem(a4, 1n, 0n, 2n, 127n, 0n, 4n, 72n), 1n, 0n, 0n, 12n, 115n, 3n, 2n, 4n), 1n, 0n, 2n, 127n, 12n, 4n, 86n), 1n, 0n, 2n, 127n, 4n, 4n, 98n), 1n, 0n, 0n, 12n, 115n, 3n, 6n, 8n), 1n, 0n, 1n, 214n, 12n, 4n, 108n), 1n, 0n, 1n, 214n, 8n, 4n, 116n);
  return xaAsm(
    xaR5xVex(xaR5xVmem(xaR5xVex(a5, 1n, 0n, 0n, 12n, 115n, 3n, 9n, 12n), 1n, 0n, 1n, 126n, 12n, 4n, 122n), 1n, 0n, 0n, 0n, 126n, 10n, 0n, -1n),
    movMr16(4n, 126n, 0n)
  );
}

/**
 * Emit inline 64-bit bit-buffer append (`rax=bits, rcx=nb, r12=bb, r13=bc-64 in [-64..-1], r14=out`).
 * Calls Lr5j_fl64_sub when bc+nb >= 64 (r13 >= 0, SF=0). Fast path is 4 instructions (zero r11/cmp-64!).
 */
// local
function xaR5xJpegPut64(acc: unknown, lblOk: unknown, lblFl: unknown): unknown {
  return xaAsm(
    acc,
    addRr(13n, 1n),
    jcc("ns", lblFl),
    shlRcl(12n),
    orRr(12n, 0n),
    jmp(lblOk),
    label(lblFl),
    call("Lr5j_fl64_sub"),
    label(lblOk)
  );
}

/**
 * Shared callable 64-bit flush + 8-byte SWAR 0xFF check subroutine (`rax=bits, rcx=nb, r12=bb, r13=rem>=0, r14=out`).
 * On entry: r13 = old_bc + nb - 64 = rem in [0..26], so 64 - old_bc = rcx - r13! On exit: r13 = rem - 64 in [-64..-38].
 * Note: `call` pushes 8B, so caller's [rsp+624]/[rsp+632] sit at [rsp+632]/[rsp+640]!
 */
// local
function xaR5xJpegFl64SubOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5j_fl64_sub"),
    subRr(1n, 13n),
    shlRcl(12n),
    movRr(2n, 0n),
    movRr(1n, 13n),
    shrRcl(2n),
    orRr(12n, 2n),
    movRr(6n, 12n),
    xorRi(6n, -1n),
    movRm(2n, 4n, 632n),
    subRr(6n, 2n),
    andRr(6n, 12n),
    movRm(2n, 4n, 640n),
    andRr(6n, 2n),
    cmpRi(6n, 0n),
    jcc("ne", "Lr5j_fl64_ff")
  );
  const a1 = xaAsm(
    xaR5xRaw(a0, [73n, 15n, 204n]),
    movMr(14n, 0n, 12n),
    addRi(14n, 8n),
    movRr(12n, 0n),
    subRi(13n, 64n),
    ret(),
    label("Lr5j_fl64_ff"),
    movRi(1n, 56n),
    label("Lr5j_fl64_lp"),
    movRr(6n, 12n),
    shrRcl(6n),
    andRi(6n, 255n),
    movMr8(14n, 0n, 6n),
    addRi(14n, 1n),
    cmpRi(6n, 255n),
    jcc("ne", "Lr5j_fl64_nz"),
    xorRr(6n, 6n),
    movMr8(14n, 0n, 6n),
    addRi(14n, 1n),
    label("Lr5j_fl64_nz"),
    subRi(1n, 8n),
    jcc("ge", "Lr5j_fl64_lp"),
    movRr(12n, 0n),
    subRi(13n, 64n),
    ret()
  );
  return a1;
}

/**
 * Emit ONE full 16-pixel row of RGB24 -> 16B Y at [ydst] + 8 horizontal Cb pairs in `cdst` (14 or 6) + 8 Cr pairs in `rdst` (15 or 7).
 * Reuses RG_lo & RG_hi across Y and Cb (-64 VEX ops/MCU!). When add-cb!=0, accumulates Cb directly into ymm14 (freeing ymm6!).
 */
// local
function xaR5xRgb16Row(acc: unknown, src: unknown, ydst: unknown, cdst: unknown, rdst: unknown): unknown {
  const a0 = xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xVmem(xaR5xVex(xaR5xVmem(xaR5xVmem(acc, 1n, 0n, 2n, 111n, 0n, src, 0n), 1n, 0n, 2n, 111n, 2n, src, 24n), 3n, 0n, 1n, 0n, 56n, 0n, 2n, 1n), 1n, 0n, 2n, 126n, 1n, src, 16n), 1n, 0n, 2n, 126n, 2n, src, 40n), 3n, 0n, 1n, 1n, 56n, 1n, 2n, 1n), 1n, 0n, 1n, 7n, 239n, 7n, 7n, -1n);
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xVex(xaR5xVmem(a0, 2n, 1n, 1n, 90n, 2n, 4n, 1024n), 2n, 0n, 1n, 0n, 0n, 3n, 2n, -1n), 2n, 1n, 1n, 90n, 2n, 4n, 1040n), 2n, 0n, 1n, 1n, 0n, 4n, 2n, -1n), 1n, 0n, 1n, 3n, 235n, 3n, 4n, -1n), 1n, 0n, 1n, 3n, 96n, 3n, 7n, -1n);
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xVex(xaR5xVmem(a1, 2n, 1n, 1n, 90n, 2n, 4n, 1056n), 2n, 0n, 1n, 0n, 0n, 4n, 2n, -1n), 2n, 1n, 1n, 90n, 2n, 4n, 1072n), 2n, 0n, 1n, 1n, 0n, 5n, 2n, -1n), 1n, 0n, 1n, 4n, 235n, 4n, 5n, -1n), 1n, 0n, 1n, 4n, 96n, 4n, 7n, -1n);
  const a3 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(xaR5xVex(xaR5xVmem(a2, 2n, 1n, 1n, 90n, 2n, 4n, 1088n), 2n, 0n, 1n, 0n, 0n, 5n, 2n, -1n), 2n, 1n, 1n, 90n, 2n, 4n, 1104n), 2n, 0n, 1n, 1n, 0n, 6n, 2n, -1n), 1n, 0n, 1n, 5n, 235n, 5n, 6n, -1n), 1n, 0n, 1n, 5n, 96n, 5n, 7n, -1n);
  const ay0 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a3, 1n, 0n, 1n, 3n, 97n, 0n, 4n, -1n), 1n, 0n, 1n, 0n, 245n, 1n, 10n, -1n), 1n, 0n, 1n, 5n, 97n, 2n, 7n, -1n), 1n, 0n, 1n, 2n, 114n, 6n, 2n, 15n), 1n, 0n, 1n, 1n, 254n, 1n, 2n, -1n), 1n, 0n, 1n, 1n, 254n, 1n, 13n, -1n), 1n, 0n, 1n, 1n, 114n, 2n, 1n, 16n), 1n, 0n, 1n, 5n, 97n, 2n, 4n, -1n);
  const ay1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(ay0, 1n, 0n, 1n, 0n, 245n, 0n, 8n, -1n), 1n, 0n, 1n, 2n, 245n, 2n, 9n, -1n), 1n, 0n, 1n, 0n, 254n, 0n, 2n, -1n), 1n, 0n, 1n, 0n, 254n, 0n, 12n, -1n), 1n, 0n, 1n, 0n, 114n, 2n, 0n, 16n);
  const ay2 = xaR5xVmem(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(ay1, 1n, 0n, 1n, 3n, 105n, 2n, 4n, -1n), 1n, 0n, 1n, 5n, 105n, 6n, 4n, -1n), 1n, 0n, 1n, 2n, 245n, 2n, 8n, -1n), 1n, 0n, 1n, 6n, 245n, 6n, 9n, -1n), 1n, 0n, 1n, 2n, 254n, 2n, 6n, -1n), 1n, 0n, 1n, 2n, 254n, 2n, 12n, -1n), 1n, 0n, 1n, 2n, 114n, 2n, 2n, 16n), 2n, 0n, 1n, 0n, 43n, 0n, 2n, -1n), 1n, 0n, 1n, 0n, 103n, 0n, 0n, -1n), 3n, 1n, 1n, 0n, 0n, 0n, 0n, 216n), 1n, 0n, 2n, 127n, 0n, ydst, 0n);
  const ac1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(ay2, 1n, 0n, 1n, 3n, 105n, 0n, 4n, -1n), 1n, 0n, 1n, 0n, 245n, 0n, 10n, -1n), 1n, 0n, 1n, 5n, 105n, 2n, 7n, -1n), 1n, 0n, 1n, 2n, 114n, 6n, 2n, 15n), 1n, 0n, 1n, 0n, 254n, 0n, 2n, -1n), 1n, 0n, 1n, 0n, 254n, 0n, 13n, -1n), 1n, 0n, 1n, 0n, 114n, 2n, 0n, 16n), 2n, 0n, 1n, 1n, 2n, cdst, 0n, -1n);
  const ar0 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(ac1, 1n, 0n, 1n, 4n, 97n, 0n, 5n, -1n), 1n, 0n, 1n, 0n, 245n, 0n, 11n, -1n), 1n, 0n, 1n, 3n, 97n, 2n, 7n, -1n), 1n, 0n, 1n, 2n, 114n, 6n, 2n, 15n), 1n, 0n, 1n, 0n, 254n, 0n, 2n, -1n), 1n, 0n, 1n, 0n, 254n, 0n, 13n, -1n), 1n, 0n, 1n, 0n, 114n, 2n, 0n, 16n);
  return xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(ar0, 1n, 0n, 1n, 4n, 105n, 1n, 5n, -1n), 1n, 0n, 1n, 1n, 245n, 1n, 11n, -1n), 1n, 0n, 1n, 3n, 105n, 2n, 7n, -1n), 1n, 0n, 1n, 2n, 114n, 6n, 2n, 15n), 1n, 0n, 1n, 1n, 254n, 1n, 2n, -1n), 1n, 0n, 1n, 1n, 254n, 1n, 13n, -1n), 1n, 0n, 1n, 1n, 114n, 2n, 1n, 16n), 2n, 0n, 1n, 0n, 2n, rdst, 1n, -1n);
}

/**
 * Inline 16x16 RGB24 -> 384B L1-hot stack [rsp+640..1023] converter via true 16-px 256-bit AVX2!
 * 8 iterations (32 px/iter), 0 stack spills, 16B Y stores, 8B Cb/Cr stores!
 */
// local
function xaR5xRgb16L1Onto(acc: unknown): unknown {
  const a0 = xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(xaAsm(
    acc,
    label("Lr5j_rgb16_l1"),
    movRm(0n, 4n, 432n),
    movRr(2n, 0n),
    shlRi(2n, 5n),
    shlRi(0n, 4n),
    addRr(2n, 0n),
    movRm(0n, 4n, 392n),
    addRr(2n, 0n),
    movRm(11n, 4n, 400n),
    movRr(1n, 2n),
    addRr(1n, 11n),
    movRr(6n, 4n),
    addRi(6n, 640n),
    movRr(10n, 6n),
    addRi(10n, 16n),
    movRr(7n, 4n),
    addRi(7n, 896n),
    movRr(9n, 4n),
    addRi(9n, 960n),
    movRi(3n, 8n)
  ), 8n, 0n, xaR5xP16(19595n, 5703n)), 9n, 0n, xaR5xP16(7471n, 32767n)), 10n, 0n, xaR5xP16(-11059n, -21709n)), 11n, 0n, xaR5xP16(-27439n, -5329n)), 12n, 0n, 32768n), 13n, 0n, 8421375n);
  const a1 = xaR5xRgb16Row(xaR5xRgb16Row(xaAsm(a0, label("Lr5j_r16_lp")), 2n, 6n, 14n, 15n), 1n, 10n, 6n, 7n);
  const a2 = xaR5xVmem(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(a1, 2n, 1n, 1n, 90n, 2n, 4n, 1120n), 1n, 0n, 1n, 6n, 254n, 6n, 14n, -1n), 1n, 0n, 1n, 6n, 254n, 6n, 2n, -1n), 1n, 0n, 1n, 6n, 114n, 2n, 6n, 2n), 2n, 0n, 1n, 6n, 43n, 6n, 6n, -1n), 3n, 1n, 1n, 0n, 0n, 6n, 6n, 216n), 1n, 0n, 0n, 6n, 103n, 6n, 6n, -1n), 1n, 0n, 1n, 214n, 6n, 7n, 0n);
  const a3 = xaR5xVmem(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a2, 1n, 0n, 1n, 7n, 254n, 7n, 15n, -1n), 1n, 0n, 1n, 7n, 254n, 7n, 2n, -1n), 1n, 0n, 1n, 7n, 114n, 2n, 7n, 2n), 2n, 0n, 1n, 7n, 43n, 7n, 7n, -1n), 3n, 1n, 1n, 0n, 0n, 7n, 7n, 216n), 1n, 0n, 0n, 7n, 103n, 7n, 7n, -1n), 1n, 0n, 1n, 214n, 7n, 9n, 0n);
  return xaAsm(
    a3,
    movRm(11n, 4n, 400n),
    shlRi(11n, 1n),
    addRr(2n, 11n),
    addRr(1n, 11n),
    addRi(6n, 32n),
    addRi(10n, 32n),
    addRi(7n, 8n),
    addRi(9n, 8n),
    subRi(3n, 1n),
    jcc("ne", "Lr5j_r16_lp"),
    jmp("Lr5j_r16_dn")
  );
}

/**
 * Emit inline 32-bit JPEG SWAR flush (used by flt 14 Lr5j_emit).
 * Zero r12 masking needed: bits above bc in r12 are shifted past bit 31 by `shr cl` + ignored by 32-bit bswap32/mov-mr32!
 */
// local
function xaR5xJpegFlush32(acc: unknown, lblSkip: unknown, lblFf: unknown, lblFflp: unknown, lblFfnz: unknown): unknown {
  return xaAsm(
    acc,
    cmpRi(13n, 32n),
    jcc("b", lblSkip),
    subRi(13n, 32n),
    movRr(0n, 12n),
    movRr(1n, 13n),
    shrRcl(0n),
    shlRi(0n, 32n),
    shrRi(0n, 32n),
    movRr(6n, 0n),
    xorRi(6n, -1n),
    subRi(6n, 16843009n),
    andRr(6n, 0n),
    andRi(6n, -2139062144n),
    cmpRi(6n, 0n),
    jcc("ne", lblFf),
    bswap32(0n),
    movMr32(14n, 0n, 0n),
    addRi(14n, 4n),
    jmp(lblSkip),
    label(lblFf),
    movRi(1n, 24n),
    label(lblFflp),
    movRr(6n, 0n),
    shrRcl(6n),
    andRi(6n, 255n),
    movMr8(14n, 0n, 6n),
    addRi(14n, 1n),
    cmpRi(6n, 255n),
    jcc("ne", lblFfnz),
    xorRr(6n, 6n),
    movMr8(14n, 0n, 6n),
    addRi(14n, 1n),
    label(lblFfnz),
    subRi(1n, 8n),
    jcc("ge", lblFflp),
    label(lblSkip)
  );
}

/** Emit flt 14 (R5 JPEG SWAR token bitstream emitter): rdi=14, rsi=dp(out), rdx=rp(toks), rcx=pp(htab), r8=cnt. */
// local
function xaR5xJpegEmitOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5j_emit"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    movRr(5n, 6n),
    movRr(3n, 2n),
    movRr(15n, 1n),
    movRr(7n, 8n),
    movRm32(14n, 5n, 0n),
    addRr(14n, 5n),
    movRm32(8n, 5n, 4n),
    subRi(8n, 16n),
    addRr(8n, 5n),
    movRm(12n, 5n, 12n),
    movRm32(13n, 5n, 20n),
    xorRr(9n, 9n),
    label("Lr5j_emit_lp"),
    cmpRr(9n, 7n),
    jcc("ae", "Lr5j_emit_done"),
    cmpRr(14n, 8n),
    jcc("a", "Lr5j_emit_done"),
    movRr(11n, 9n),
    shlRi(11n, 2n),
    addRr(11n, 3n),
    movRm32(2n, 11n, 0n),
    movsxRr(32n, 2n, 2n),
    cmpRi(2n, 0n),
    jcc("l", "Lr5j_emit_done"),
    cmpRi(2n, 67108864n),
    jcc("ge", "Lr5j_emit_done"),
    movRr(11n, 2n),
    shrRi(11n, 16n),
    andRi(11n, 1023n),
    shlRi(11n, 2n),
    addRr(11n, 15n),
    movRm32(0n, 11n, 0n),
    movRr(6n, 0n),
    shrRi(6n, 16n),
    andRi(0n, 65535n),
    movRr(1n, 2n),
    shrRi(1n, 12n),
    andRi(1n, 15n),
    movRr(10n, 6n),
    addRr(10n, 1n),
    cmpRi(10n, 32n),
    jcc("a", "Lr5j_emit_done"),
    shlRcl(0n),
    andRi(2n, 4095n),
    orRr(0n, 2n),
    movRr(1n, 10n),
    shlRcl(12n),
    orRr(12n, 0n),
    addRr(13n, 10n)
  );
  const a1 = xaR5xJpegFlush32(a0, "Lr5j_emit_nf", "Lr5j_emit_ff", "Lr5j_emit_fl", "Lr5j_emit_fn");
  return xaAsm(
    a1,
    addRi(9n, 1n),
    jmp("Lr5j_emit_lp"),
    label("Lr5j_emit_done"),
    label("Lr5j_emit_dr"),
    cmpRi(13n, 8n),
    jcc("b", "Lr5j_emit_st"),
    subRi(13n, 8n),
    movRr(6n, 12n),
    movRr(1n, 13n),
    shrRcl(6n),
    andRi(6n, 255n),
    movMr8(14n, 0n, 6n),
    addRi(14n, 1n),
    cmpRi(6n, 255n),
    jcc("ne", "Lr5j_emit_dnz"),
    xorRr(6n, 6n),
    movMr8(14n, 0n, 6n),
    addRi(14n, 1n),
    label("Lr5j_emit_dnz"),
    movRi(11n, 1n),
    shlRcl(11n),
    subRi(11n, 1n),
    andRr(12n, 11n),
    jmp("Lr5j_emit_dr"),
    label("Lr5j_emit_st"),
    subRr(14n, 5n),
    movMr32(5n, 0n, 14n),
    movMr(5n, 12n, 12n),
    movMr32(5n, 20n, 13n),
    movMr32(5n, 56n, 9n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    jmp(29n)
  );
}

/** Pure-VEX 128-bit AVX2 8x8 i16 transpose IN REGISTERS: xmm0..7 -> transposed rows in xmm0,2,4,6,8,9,10,11 (zero stack!). */
// local
function xaR5xTr8x8Reg(acc: unknown): unknown {
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(acc, 1n, 0n, 0n, 0n, 105n, 8n, 1n, -1n), 1n, 0n, 0n, 0n, 97n, 0n, 1n, -1n), 1n, 0n, 0n, 2n, 105n, 9n, 3n, -1n), 1n, 0n, 0n, 2n, 97n, 2n, 3n, -1n), 1n, 0n, 0n, 4n, 105n, 10n, 5n, -1n), 1n, 0n, 0n, 4n, 97n, 4n, 5n, -1n), 1n, 0n, 0n, 6n, 105n, 11n, 7n, -1n), 1n, 0n, 0n, 6n, 97n, 6n, 7n, -1n);
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a1, 1n, 0n, 0n, 0n, 98n, 1n, 2n, -1n), 1n, 0n, 0n, 0n, 106n, 3n, 2n, -1n), 1n, 0n, 0n, 8n, 98n, 5n, 9n, -1n), 1n, 0n, 0n, 8n, 106n, 7n, 9n, -1n), 1n, 0n, 0n, 4n, 98n, 12n, 6n, -1n), 1n, 0n, 0n, 4n, 106n, 13n, 6n, -1n), 1n, 0n, 0n, 10n, 98n, 14n, 11n, -1n), 1n, 0n, 0n, 10n, 106n, 15n, 11n, -1n);
  return xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a2, 1n, 0n, 0n, 1n, 108n, 0n, 12n, -1n), 1n, 0n, 0n, 1n, 109n, 2n, 12n, -1n), 1n, 0n, 0n, 3n, 108n, 4n, 13n, -1n), 1n, 0n, 0n, 3n, 109n, 6n, 13n, -1n), 1n, 0n, 0n, 5n, 108n, 8n, 14n, -1n), 1n, 0n, 0n, 5n, 109n, 9n, 14n, -1n), 1n, 0n, 0n, 7n, 108n, 10n, 15n, -1n), 1n, 0n, 0n, 7n, 109n, 11n, 15n, -1n);
}

/** Pack 8x i32 in ymm `src` into 8x i16 in low 128b of ymm `dst` (`vpackssdw` + `vpermq 0xD8`, zero stack!). */
// local
function xaR5xPack1I16(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaR5xVex(xaR5xVex(acc, 1n, 0n, 1n, src, 107n, dst, src, -1n), 3n, 1n, 1n, 0n, 0n, dst, dst, 216n);
}

/** Pack 8x i32 in ymm `src` -> i16 + 128 (in xmm `c128`) -> u8 in low 64b of xmm `dst`, and store `vmovq [base + disp], dst`. */
// local
function xaR5xIdctStoreRow(acc: unknown, src: unknown, c128: unknown, base: unknown): unknown {
  return xaR5xVmem(xaR5xVex(xaR5xVex(xaR5xPack1I16(acc, src, src), 1n, 0n, 0n, src, 253n, src, c128, -1n), 1n, 0n, 0n, src, 103n, src, src, -1n), 1n, 0n, 1n, 214n, src, base, 0n);
}

/** Pure-VEX 128-bit AVX2 8x8 i16 transpose [rsp + src-off] -> [rsp + dst-off] (zero legacy SSE2 transitions). */
// local
function xaR5xTr8x8I16Vex(acc: unknown, srcOff: unknown, dstOff: unknown): unknown {
  const a0 = xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(acc, 1n, 0n, 2n, 111n, 0n, 4n, srcOff), 1n, 0n, 2n, 111n, 1n, 4n, (srcOff + 16n)), 1n, 0n, 2n, 111n, 2n, 4n, (srcOff + 32n)), 1n, 0n, 2n, 111n, 3n, 4n, (srcOff + 48n)), 1n, 0n, 2n, 111n, 4n, 4n, (srcOff + 64n)), 1n, 0n, 2n, 111n, 5n, 4n, (srcOff + 80n)), 1n, 0n, 2n, 111n, 6n, 4n, (srcOff + 96n)), 1n, 0n, 2n, 111n, 7n, 4n, (srcOff + 112n));
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a0, 1n, 0n, 0n, 0n, 105n, 8n, 1n, -1n), 1n, 0n, 0n, 0n, 97n, 0n, 1n, -1n), 1n, 0n, 0n, 2n, 105n, 9n, 3n, -1n), 1n, 0n, 0n, 2n, 97n, 2n, 3n, -1n), 1n, 0n, 0n, 4n, 105n, 10n, 5n, -1n), 1n, 0n, 0n, 4n, 97n, 4n, 5n, -1n), 1n, 0n, 0n, 6n, 105n, 11n, 7n, -1n), 1n, 0n, 0n, 6n, 97n, 6n, 7n, -1n);
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a1, 1n, 0n, 0n, 0n, 98n, 1n, 2n, -1n), 1n, 0n, 0n, 0n, 106n, 3n, 2n, -1n), 1n, 0n, 0n, 8n, 98n, 5n, 9n, -1n), 1n, 0n, 0n, 8n, 106n, 7n, 9n, -1n), 1n, 0n, 0n, 4n, 98n, 12n, 6n, -1n), 1n, 0n, 0n, 4n, 106n, 13n, 6n, -1n), 1n, 0n, 0n, 10n, 98n, 14n, 11n, -1n), 1n, 0n, 0n, 10n, 106n, 15n, 11n, -1n);
  const a3 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a2, 1n, 0n, 0n, 1n, 108n, 0n, 12n, -1n), 1n, 0n, 0n, 1n, 109n, 2n, 12n, -1n), 1n, 0n, 0n, 3n, 108n, 4n, 13n, -1n), 1n, 0n, 0n, 3n, 109n, 6n, 13n, -1n), 1n, 0n, 0n, 5n, 108n, 8n, 14n, -1n), 1n, 0n, 0n, 5n, 109n, 9n, 14n, -1n), 1n, 0n, 0n, 7n, 108n, 10n, 15n, -1n), 1n, 0n, 0n, 7n, 109n, 11n, 15n, -1n);
  return xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(a3, 1n, 0n, 2n, 127n, 0n, 4n, dstOff), 1n, 0n, 2n, 127n, 2n, 4n, (dstOff + 16n)), 1n, 0n, 2n, 127n, 4n, 4n, (dstOff + 32n)), 1n, 0n, 2n, 127n, 6n, 4n, (dstOff + 48n)), 1n, 0n, 2n, 127n, 8n, 4n, (dstOff + 64n)), 1n, 0n, 2n, 127n, 9n, 4n, (dstOff + 80n)), 1n, 0n, 2n, 127n, 10n, 4n, (dstOff + 96n)), 1n, 0n, 2n, 127n, 11n, 4n, (dstOff + 112n));
}

/** Pure-VEX 128-bit AVX2 pack of 8x8 i32 at [rsp + src-off] into 8x8 i16 at [rsp + dst-off] (zero legacy SSE2). */
// local
function xaR5xPackI32I16Vex(acc: unknown, srcOff: unknown, dstOff: unknown, r: unknown): unknown {
  if ((r >= 8n)) {
    return acc;
  } else {
    const so = (srcOff + (r * 32n));
    const do_ = (dstOff + (r * 16n));
    const a0 = xaR5xVmem(xaR5xVmem(acc, 1n, 0n, 2n, 111n, 0n, 4n, so), 1n, 0n, 2n, 111n, 1n, 4n, (so + 16n));
    const a1 = xaR5xVmem(xaR5xVex(a0, 1n, 0n, 0n, 0n, 107n, 0n, 1n, -1n), 1n, 0n, 2n, 127n, 0n, 4n, do_);
    return xaR5xPackI32I16Vex(a1, srcOff, dstOff, (r + 1n));
  }
}

/** Emit 8-column AVX2 FDCT 1D core (pure-VEX, NO vzeroupper; caller executes one vzeroupper at end of block/row). */
// local
function xaR5xFdct8colAvxNovzu(acc: unknown, inOff: unknown, outOff: unknown, p2: unknown): unknown {
  const bias = (al_truthy(p2) ? 16384n : 1024n);
  const sh = (al_truthy(p2) ? 15n : 11n);
  const a0 = xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(acc, 1n, 0n, 2n, 111n, 0n, 4n, inOff), 1n, 0n, 2n, 111n, 1n, 4n, (inOff + 16n)), 1n, 0n, 2n, 111n, 2n, 4n, (inOff + 32n)), 1n, 0n, 2n, 111n, 3n, 4n, (inOff + 48n)), 1n, 0n, 2n, 111n, 4n, 4n, (inOff + 64n)), 1n, 0n, 2n, 111n, 5n, 4n, (inOff + 80n)), 1n, 0n, 2n, 111n, 6n, 4n, (inOff + 96n)), 1n, 0n, 2n, 111n, 7n, 4n, (inOff + 112n));
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a0, 1n, 0n, 0n, 0n, 253n, 8n, 7n, -1n), 1n, 0n, 0n, 1n, 253n, 9n, 6n, -1n), 1n, 0n, 0n, 2n, 253n, 10n, 5n, -1n), 1n, 0n, 0n, 3n, 253n, 11n, 4n, -1n), 1n, 0n, 0n, 0n, 249n, 0n, 7n, -1n), 1n, 0n, 0n, 1n, 249n, 1n, 6n, -1n), 1n, 0n, 0n, 2n, 249n, 2n, 5n, -1n), 1n, 0n, 0n, 3n, 249n, 3n, 4n, -1n);
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a1, 1n, 0n, 0n, 8n, 253n, 4n, 11n, -1n), 1n, 0n, 0n, 8n, 249n, 5n, 11n, -1n), 1n, 0n, 0n, 9n, 253n, 6n, 10n, -1n), 1n, 0n, 0n, 9n, 249n, 7n, 10n, -1n);
  const a3 = xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(a2, 8n, 4n, 6n, 15n), 9n, 7n, 5n, 15n), 10n, 3n, 2n, 15n), 11n, 1n, 0n, 15n);
  const a4 = xaR5xVex(xaR5xVsplat32(a3, 0n, 0n, xaR5xP16(1n, 1n)), 1n, 0n, 1n, 8n, 245n, 0n, 0n, -1n);
  const a5 = xaR5xVex(xaR5xVsplat32(a4, 1n, 0n, xaR5xP16(1n, -1n)), 1n, 0n, 1n, 8n, 245n, 1n, 1n, -1n);
  const a6 = (
    al_truthy(p2)
      ? (() => {
        const b0 = xaR5xVsplat32(a5, 12n, 0n, 2n);
        return xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(b0, 1n, 0n, 1n, 0n, 254n, 0n, 12n, -1n), 1n, 0n, 1n, 1n, 254n, 1n, 12n, -1n), 1n, 0n, 1n, 0n, 114n, 4n, 0n, 2n), 1n, 0n, 1n, 1n, 114n, 4n, 1n, 2n);
      })()
      : xaR5xVex(xaR5xVex(a5, 1n, 0n, 1n, 0n, 114n, 6n, 0n, 2n), 1n, 0n, 1n, 1n, 114n, 6n, 1n, 2n)
  );
  const a7 = xaR5xVsplat32(xaAsm(a6, vmovdquMy(4n, outOff, 0n), vmovdquMy(4n, (outOff + 128n), 1n)), 12n, 0n, bias);
  const a8 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVsplat32(a7, 2n, 0n, xaR5xP16(4433n, 10703n)), 1n, 0n, 1n, 9n, 245n, 2n, 2n, -1n), 1n, 0n, 1n, 2n, 254n, 2n, 12n, -1n), 1n, 0n, 1n, 2n, 114n, 4n, 2n, sh);
  const a9 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVsplat32(a8, 3n, 0n, xaR5xP16(-10704n, 4433n)), 1n, 0n, 1n, 9n, 245n, 3n, 3n, -1n), 1n, 0n, 1n, 3n, 254n, 3n, 12n, -1n), 1n, 0n, 1n, 3n, 114n, 4n, 3n, sh);
  const a10 = xaAsm(a9, vmovdquMy(4n, (outOff + 64n), 2n), vmovdquMy(4n, (outOff + 192n), 3n));
  const a11 = xaR5xVex(xaR5xVex(xaR5xVdot8(a10, 4n, 10n, xaR5xP16(-11363n, 9633n), 11n, xaR5xP16(-6436n, 2260n)), 1n, 0n, 1n, 4n, 254n, 4n, 12n, -1n), 1n, 0n, 1n, 4n, 114n, 4n, 4n, sh);
  const a12 = xaR5xVex(xaR5xVex(xaR5xVdot8(a11, 5n, 10n, xaR5xP16(9633n, 2261n), 11n, xaR5xP16(-11362n, 6437n)), 1n, 0n, 1n, 5n, 254n, 5n, 12n, -1n), 1n, 0n, 1n, 5n, 114n, 4n, 5n, sh);
  const a13 = xaR5xVex(xaR5xVex(xaR5xVdot8(a12, 6n, 10n, xaR5xP16(-6436n, -11362n), 11n, xaR5xP16(-2259n, 9633n)), 1n, 0n, 1n, 6n, 254n, 6n, 12n, -1n), 1n, 0n, 1n, 6n, 114n, 4n, 6n, sh);
  const a14 = xaR5xVex(xaR5xVex(xaR5xVdot8(a13, 7n, 10n, xaR5xP16(2260n, 6437n), 11n, xaR5xP16(9633n, 11363n)), 1n, 0n, 1n, 7n, 254n, 7n, 12n, -1n), 1n, 0n, 1n, 7n, 114n, 4n, 7n, sh);
  return xaAsm(
    a14,
    vmovdquMy(4n, (outOff + 224n), 4n),
    vmovdquMy(4n, (outOff + 160n), 5n),
    vmovdquMy(4n, (outOff + 96n), 6n),
    vmovdquMy(4n, (outOff + 32n), 7n)
  );
}

/** Emit 1-instruction `vpbroadcastd disp32(%rsp), %ymmN` (zero GPR clobber, zero GPR->XMM cross-domain stall). */
// local
function xaR5xVbcastRsp(acc: unknown, ymm: unknown, disp: unknown): unknown {
  const b1 = (((ymm >= 8n) ? 0n : 128n) + 64n + 32n + 2n);
  const mrm = (128n + ((ymm & 7n) * 8n) + 4n);
  const d0 = (disp & 255n);
  const d1 = ((disp >> 8n) & 255n);
  const d2 = ((disp >> 16n) & 255n);
  const d3 = ((disp >> 24n) & 255n);
  return xaR5xRaw(acc, [196n, b1, 125n, 88n, mrm, 36n, d0, d1, d2, d3]);
}

/** Emit `vpmaddwd` 2-pair dot using pre-stored 32-bit constants at [rsp+off1] and [rsp+off2] (zero cross-domain stalls!). */
// local
function xaR5xVdot8Rsp(acc: unknown, dst: unknown, p1: unknown, off1: unknown, p2: unknown, off2: unknown): unknown {
  return xaR5xVex(xaR5xVex(xaR5xVbcastRsp(xaR5xVex(xaR5xVbcastRsp(acc, 14n, off1), 1n, 0n, 1n, p1, 245n, 14n, 14n, -1n), 15n, off2), 1n, 0n, 1n, p2, 245n, 15n, 15n, -1n), 1n, 0n, 1n, 14n, 254n, dst, 15n, -1n);
}

/**
 * Emit pure-VEX 8-column AVX2 FDCT 1D core loading constants via 1-cycle vpbroadcastd [rsp+cbase] (zero cross-domain stalls).
 * cbase holds 14x u32 constants: +0:(1,1), +4:(1,-1), +8:(4433,10703), +12:(-10704,4433), +16..44: 8 odd pairs,
 * +48: bias_p1 (2048), +52: bias_p2 (16384), +56: 2.
 */
// local
function xaR5xFdct8colAvxFast(acc: unknown, inOff: unknown, outOff: unknown, p2: unknown, cbase: unknown): unknown {
  const sh = (al_truthy(p2) ? 15n : 11n);
  const boff = (cbase + (al_truthy(p2) ? 52n : 48n));
  const a0 = xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(acc, 1n, 0n, 2n, 111n, 0n, 4n, inOff), 1n, 0n, 2n, 111n, 1n, 4n, (inOff + 16n)), 1n, 0n, 2n, 111n, 2n, 4n, (inOff + 32n)), 1n, 0n, 2n, 111n, 3n, 4n, (inOff + 48n)), 1n, 0n, 2n, 111n, 4n, 4n, (inOff + 64n)), 1n, 0n, 2n, 111n, 5n, 4n, (inOff + 80n)), 1n, 0n, 2n, 111n, 6n, 4n, (inOff + 96n)), 1n, 0n, 2n, 111n, 7n, 4n, (inOff + 112n));
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a0, 1n, 0n, 0n, 0n, 253n, 8n, 7n, -1n), 1n, 0n, 0n, 1n, 253n, 9n, 6n, -1n), 1n, 0n, 0n, 2n, 253n, 10n, 5n, -1n), 1n, 0n, 0n, 3n, 253n, 11n, 4n, -1n), 1n, 0n, 0n, 0n, 249n, 0n, 7n, -1n), 1n, 0n, 0n, 1n, 249n, 1n, 6n, -1n), 1n, 0n, 0n, 2n, 249n, 2n, 5n, -1n), 1n, 0n, 0n, 3n, 249n, 3n, 4n, -1n);
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a1, 1n, 0n, 0n, 8n, 253n, 4n, 11n, -1n), 1n, 0n, 0n, 8n, 249n, 5n, 11n, -1n), 1n, 0n, 0n, 9n, 253n, 6n, 10n, -1n), 1n, 0n, 0n, 9n, 249n, 7n, 10n, -1n);
  const a3 = xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(a2, 8n, 4n, 6n, 15n), 9n, 7n, 5n, 15n), 10n, 3n, 2n, 15n), 11n, 1n, 0n, 15n);
  const a4 = xaR5xVex(xaR5xVbcastRsp(a3, 0n, cbase), 1n, 0n, 1n, 8n, 245n, 0n, 0n, -1n);
  const a5 = xaR5xVex(xaR5xVbcastRsp(a4, 1n, (cbase + 4n)), 1n, 0n, 1n, 8n, 245n, 1n, 1n, -1n);
  const a6 = (
    al_truthy(p2)
      ? (() => {
        const b0 = xaR5xVbcastRsp(a5, 12n, (cbase + 56n));
        return xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(b0, 1n, 0n, 1n, 0n, 254n, 0n, 12n, -1n), 1n, 0n, 1n, 1n, 254n, 1n, 12n, -1n), 1n, 0n, 1n, 0n, 114n, 4n, 0n, 2n), 1n, 0n, 1n, 1n, 114n, 4n, 1n, 2n);
      })()
      : xaR5xVex(xaR5xVex(a5, 1n, 0n, 1n, 0n, 114n, 6n, 0n, 2n), 1n, 0n, 1n, 1n, 114n, 6n, 1n, 2n)
  );
  const a7 = xaR5xVbcastRsp(xaAsm(a6, vmovdquMy(4n, outOff, 0n), vmovdquMy(4n, (outOff + 128n), 1n)), 12n, boff);
  const a8 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVbcastRsp(a7, 2n, (cbase + 8n)), 1n, 0n, 1n, 9n, 245n, 2n, 2n, -1n), 1n, 0n, 1n, 2n, 254n, 2n, 12n, -1n), 1n, 0n, 1n, 2n, 114n, 4n, 2n, sh);
  const a9 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVbcastRsp(a8, 3n, (cbase + 12n)), 1n, 0n, 1n, 9n, 245n, 3n, 3n, -1n), 1n, 0n, 1n, 3n, 254n, 3n, 12n, -1n), 1n, 0n, 1n, 3n, 114n, 4n, 3n, sh);
  const a10 = xaAsm(a9, vmovdquMy(4n, (outOff + 64n), 2n), vmovdquMy(4n, (outOff + 192n), 3n));
  const a11 = xaR5xVex(xaR5xVex(xaR5xVdot8Rsp(a10, 4n, 10n, (cbase + 16n), 11n, (cbase + 20n)), 1n, 0n, 1n, 4n, 254n, 4n, 12n, -1n), 1n, 0n, 1n, 4n, 114n, 4n, 4n, sh);
  const a12 = xaR5xVex(xaR5xVex(xaR5xVdot8Rsp(a11, 5n, 10n, (cbase + 24n), 11n, (cbase + 28n)), 1n, 0n, 1n, 5n, 254n, 5n, 12n, -1n), 1n, 0n, 1n, 5n, 114n, 4n, 5n, sh);
  const a13 = xaR5xVex(xaR5xVex(xaR5xVdot8Rsp(a12, 6n, 10n, (cbase + 32n), 11n, (cbase + 36n)), 1n, 0n, 1n, 6n, 254n, 6n, 12n, -1n), 1n, 0n, 1n, 6n, 114n, 4n, 6n, sh);
  const a14 = xaR5xVex(xaR5xVex(xaR5xVdot8Rsp(a13, 7n, 10n, (cbase + 40n), 11n, (cbase + 44n)), 1n, 0n, 1n, 7n, 254n, 7n, 12n, -1n), 1n, 0n, 1n, 7n, 114n, 4n, 7n, sh);
  return xaAsm(
    a14,
    vmovdquMy(4n, (outOff + 224n), 4n),
    vmovdquMy(4n, (outOff + 160n), 5n),
    vmovdquMy(4n, (outOff + 96n), 6n),
    vmovdquMy(4n, (outOff + 32n), 7n)
  );
}

/**
 * Emit IN-REGISTER 1D AVX2 FDCT core from transposed xmm0,2,4,6,8,9,10,11 (zero stack loads/stores!).
 * Outputs 8x i32 rows in ymm0(r0), ymm7(r1), ymm2(r2), ymm6(r3), ymm1(r4), ymm5(r5), ymm3(r6), ymm4(r7).
 */
// local
function xaR5xFdct1dReg(acc: unknown, p2: unknown, cbase: unknown): unknown {
  const sh = (al_truthy(p2) ? 15n : 11n);
  const boff = (cbase + (al_truthy(p2) ? 52n : 48n));
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(acc, 1n, 0n, 0n, 0n, 253n, 12n, 11n, -1n), 1n, 0n, 0n, 2n, 253n, 13n, 10n, -1n), 1n, 0n, 0n, 4n, 253n, 14n, 9n, -1n), 1n, 0n, 0n, 6n, 253n, 15n, 8n, -1n), 1n, 0n, 0n, 0n, 249n, 0n, 11n, -1n), 1n, 0n, 0n, 2n, 249n, 2n, 10n, -1n), 1n, 0n, 0n, 4n, 249n, 4n, 9n, -1n), 1n, 0n, 0n, 6n, 249n, 6n, 8n, -1n);
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a1, 1n, 0n, 0n, 12n, 253n, 8n, 15n, -1n), 1n, 0n, 0n, 12n, 249n, 9n, 15n, -1n), 1n, 0n, 0n, 13n, 253n, 10n, 14n, -1n), 1n, 0n, 0n, 13n, 249n, 11n, 14n, -1n);
  const a2b = xaR5xVpair8(xaR5xVpair8(a2, 9n, 11n, 9n, 15n), 11n, 2n, 0n, 15n);
  const a5 = xaR5xVpair8(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a2b, 2n, 0n, 1n, 0n, 35n, 12n, 8n, -1n), 2n, 0n, 1n, 0n, 35n, 13n, 10n, -1n), 1n, 0n, 1n, 12n, 254n, 0n, 13n, -1n), 1n, 0n, 1n, 12n, 250n, 1n, 13n, -1n), 10n, 6n, 4n, 15n);
  const a6 = (
    al_truthy(p2)
      ? (() => {
        const b0 = xaR5xVbcastRsp(a5, 12n, (cbase + 56n));
        return xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(b0, 1n, 0n, 1n, 0n, 254n, 0n, 12n, -1n), 1n, 0n, 1n, 1n, 254n, 1n, 12n, -1n), 1n, 0n, 1n, 0n, 114n, 4n, 0n, 2n), 1n, 0n, 1n, 1n, 114n, 4n, 1n, 2n);
      })()
      : xaR5xVex(xaR5xVex(a5, 1n, 0n, 1n, 0n, 114n, 6n, 0n, 2n), 1n, 0n, 1n, 1n, 114n, 6n, 1n, 2n)
  );
  const a7 = xaR5xVbcastRsp(a6, 12n, boff);
  const a8 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVbcastRsp(a7, 2n, (cbase + 8n)), 1n, 0n, 1n, 9n, 245n, 2n, 2n, -1n), 1n, 0n, 1n, 2n, 254n, 2n, 12n, -1n), 1n, 0n, 1n, 2n, 114n, 4n, 2n, sh);
  const a9 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVbcastRsp(a8, 3n, (cbase + 12n)), 1n, 0n, 1n, 9n, 245n, 3n, 3n, -1n), 1n, 0n, 1n, 3n, 254n, 3n, 12n, -1n), 1n, 0n, 1n, 3n, 114n, 4n, 3n, sh);
  const a11 = xaR5xVex(xaR5xVex(xaR5xVdot8Rsp(a9, 4n, 10n, (cbase + 16n), 11n, (cbase + 20n)), 1n, 0n, 1n, 4n, 254n, 4n, 12n, -1n), 1n, 0n, 1n, 4n, 114n, 4n, 4n, sh);
  const a12 = xaR5xVex(xaR5xVex(xaR5xVdot8Rsp(a11, 5n, 10n, (cbase + 24n), 11n, (cbase + 28n)), 1n, 0n, 1n, 5n, 254n, 5n, 12n, -1n), 1n, 0n, 1n, 5n, 114n, 4n, 5n, sh);
  const a13 = xaR5xVex(xaR5xVex(xaR5xVdot8Rsp(a12, 6n, 10n, (cbase + 32n), 11n, (cbase + 36n)), 1n, 0n, 1n, 6n, 254n, 6n, 12n, -1n), 1n, 0n, 1n, 6n, 114n, 4n, 6n, sh);
  return xaR5xVex(xaR5xVex(xaR5xVdot8Rsp(a13, 7n, 10n, (cbase + 40n), 11n, (cbase + 44n)), 1n, 0n, 1n, 7n, 254n, 7n, 12n, -1n), 1n, 0n, 1n, 7n, 114n, 4n, 7n, sh);
}

/** Quantize 2 i32 rows (ra, rb) directly in registers via 2-op vpmulhuw -> packed signed i16[16] in ymm `dreg` (ZERO stack!). */
// local
function xaR5xQ16Reg(acc: unknown, ra: unknown, rb: unknown, c: unknown, dreg: unknown): unknown {
  const qo = (c * 32n);
  const a0 = xaR5xVex(xaR5xVex(xaR5xVex(acc, 1n, 0n, 1n, ra, 107n, 12n, rb, -1n), 3n, 1n, 1n, 0n, 0n, 12n, 12n, 216n), 2n, 0n, 1n, 0n, 29n, 13n, 12n, -1n);
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(xaAsm(a0, vmovdquYm(14n, 8n, qo)), 1n, 0n, 1n, 13n, 253n, 13n, 14n, -1n), 1n, 0n, 1n, 13n, 113n, 2n, 13n, 3n), 1n, 0n, 1n, 13n, 113n, 6n, 13n, 2n);
  const a2 = xaR5xVex(xaAsm(
    xaR5xVex(xaAsm(a1, vmovdquYm(14n, 8n, (qo + 128n))), 1n, 0n, 1n, 13n, 228n, 13n, 14n, -1n),
    vmovdquYm(14n, 8n, (qo + 256n))
  ), 1n, 0n, 1n, 13n, 228n, 13n, 14n, -1n);
  return xaR5xVex(a2, 2n, 0n, 1n, 13n, 9n, dreg, 12n, -1n);
}

/** Load 1 row of 8 u8 from [r2] -> i16 - 128 (in xmm14) into xmm `dst` via 1-op vpmovzxbw (`0F 38 30`), advance r2 += r1. */
// local
function xaR5xLdU8Row(acc: unknown, dst: unknown): unknown {
  return xaAsm(
    xaR5xVex(xaR5xVmem(acc, 2n, 0n, 1n, 48n, dst, 2n, 0n), 1n, 0n, 0n, dst, 249n, dst, 14n, -1n),
    addRr(2n, 1n)
  );
}

/** Emit ZERO-LOOP IN-REGISTER 8x8 load + 2D FDCT + 4x16-wide vpmulhuw quantize + 15-diag AVX2 Zigzag + 64-bit rbp mask! */
// local
function xaR5xJpegEncFdctQ(acc: unknown): unknown {
  const a0 = xaR5xVex(xaR5xVex(xaAsm(acc, movRi(0n, 8388736n)), 1n, 0n, 0n, 0n, 110n, 14n, 0n, -1n), 1n, 0n, 0n, 0n, 112n, 14n, 14n, 0n);
  const a1 = xaR5xLdU8Row(xaR5xLdU8Row(xaR5xLdU8Row(xaR5xLdU8Row(xaR5xLdU8Row(xaR5xLdU8Row(xaR5xLdU8Row(xaR5xLdU8Row(a0, 0n), 1n), 2n), 3n), 4n), 5n), 6n), 7n);
  const a2 = xaR5xFdct1dReg(xaR5xTr8x8Reg(a1), null, 512n);
  const a2p = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a2, 1n, 0n, 1n, 0n, 107n, 12n, 7n, -1n), 3n, 1n, 1n, 0n, 0n, 12n, 12n, 216n), 1n, 0n, 1n, 2n, 107n, 13n, 6n, -1n), 3n, 1n, 1n, 0n, 0n, 13n, 13n, 216n), 1n, 0n, 1n, 1n, 107n, 14n, 5n, -1n), 3n, 1n, 1n, 0n, 0n, 14n, 14n, 216n), 1n, 0n, 1n, 3n, 107n, 15n, 4n, -1n), 3n, 1n, 1n, 0n, 0n, 15n, 15n, 216n);
  const a2q = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a2p, 1n, 0n, 0n, 0n, 111n, 0n, 12n, -1n), 3n, 0n, 1n, 0n, 57n, 12n, 1n, 1n), 1n, 0n, 0n, 0n, 111n, 2n, 13n, -1n), 3n, 0n, 1n, 0n, 57n, 13n, 3n, 1n), 1n, 0n, 0n, 0n, 111n, 4n, 14n, -1n), 3n, 0n, 1n, 0n, 57n, 14n, 5n, 1n), 1n, 0n, 0n, 0n, 111n, 6n, 15n, -1n), 3n, 0n, 1n, 0n, 57n, 15n, 7n, 1n);
  const a3 = xaR5xFdct1dReg(xaR5xTr8x8Reg(a2q), true, 512n);
  const a3q = xaR5xQ16Reg(xaR5xQ16Reg(xaR5xQ16Reg(xaR5xQ16Reg(a3, 0n, 7n, 0n, 8n), 2n, 6n, 1n, 9n), 1n, 5n, 2n, 10n), 3n, 4n, 3n, 11n);
  const a3d = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a3q, 2n, 0n, 1n, 0n, 29n, 0n, 8n, -1n), 2n, 0n, 1n, 0n, 29n, 2n, 9n, -1n), 2n, 0n, 1n, 0n, 29n, 1n, 10n, -1n), 1n, 0n, 1n, 2n, 238n, 2n, 1n, -1n), 2n, 0n, 1n, 0n, 29n, 1n, 11n, -1n), 1n, 0n, 1n, 2n, 238n, 2n, 1n, -1n), 1n, 0n, 1n, 0n, 238n, 3n, 2n, -1n);
  const a4 = xaAsm(
    xaR5xVex(xaR5xVex(xaR5xVbcastRsp(a3d, 1n, 596n), 1n, 0n, 1n, 3n, 101n, 4n, 1n, -1n), 1n, 0n, 1n, 0n, 215n, 0n, 4n, -1n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5j_rng_ok")
  );
  const a4b = xaAsm(
    xaR5xVex(xaR5xVex(a4, 1n, 0n, 1n, 2n, 101n, 2n, 1n, -1n), 1n, 0n, 1n, 0n, 215n, 0n, 2n, -1n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5j_enc_err")
  );
  const a4c = xaAsm(
    xaR5xVex(xaR5xVex(a4b, 1n, 0n, 1n, 0n, 101n, 0n, 1n, -1n), 1n, 0n, 1n, 0n, 215n, 0n, 0n, -1n),
    andRi(0n, -4n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5j_enc_err")
  );
  const a4d = xaAsm(
    xaR5xVex(xaR5xVex(xaR5xVbcastRsp(a4c, 1n, 592n), 1n, 0n, 1n, 3n, 101n, 3n, 1n, -1n), 1n, 0n, 1n, 0n, 215n, 0n, 3n, -1n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5j_enc_err"),
    label("Lr5j_rng_ok")
  );
  const a5 = xaAsm(
    xaR5xZz16Store(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a4d, 1n, 0n, 0n, 0n, 111n, 0n, 8n, -1n), 3n, 0n, 1n, 0n, 57n, 8n, 1n, 1n), 1n, 0n, 0n, 0n, 111n, 2n, 9n, -1n), 3n, 0n, 1n, 0n, 57n, 9n, 3n, 1n), 1n, 0n, 0n, 0n, 111n, 4n, 10n, -1n), 3n, 0n, 1n, 0n, 57n, 10n, 5n, 1n), 1n, 0n, 0n, 0n, 111n, 6n, 11n, -1n), 3n, 0n, 1n, 0n, 57n, 11n, 7n, 1n), 576n),
    label("Lr5j_zz_dn")
  );
  return a5;
}

/** Emit Pass-1 Opt-Huffman u32 tokens + histogram increments (mode 4=Gray8, 5=Y420) with branchless sign-magnitude. */
// local
function xaR5xJpegEncTokBlk(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5j_tok_blk"),
    xorRr(0n, 0n),
    movRr(11n, 5n),
    andRi(11n, 1n),
    cmpRi(11n, 0n),
    jcc("e", "Lr5j_tdc_z"),
    movRr(11n, 4n)
  );
  const a0b = xaAsm(
    xaR5xRaw(a0, [73n, 15n, 191n, 3n]),
    label("Lr5j_tdc_z"),
    movRm(7n, 4n, 448n),
    movRr(11n, 7n),
    shlRi(11n, 3n),
    addRr(11n, 4n),
    movRm(2n, 11n, 464n),
    movMr(11n, 464n, 0n),
    subRr(0n, 2n),
    movRr(6n, 0n),
    addRi(6n, 2047n),
    cmpRi(6n, 4094n),
    jcc("a", "Lr5j_enc_err"),
    xorRr(1n, 1n),
    xorRr(2n, 2n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5j_tdc_em"),
    movRr(6n, 0n),
    sarRi(6n, 63n),
    movRr(2n, 0n),
    xorRr(2n, 6n),
    subRr(2n, 6n),
    bsrRr(1n, 2n),
    addRi(1n, 1n),
    movRr(2n, 0n),
    addRr(2n, 6n),
    movRi(11n, 1n),
    shlRcl(11n),
    subRi(11n, 1n),
    andRr(2n, 11n),
    label("Lr5j_tdc_em"),
    xorRr(11n, 11n),
    cmpRi(7n, 0n),
    jcc("e", "Lr5j_tdc_b0"),
    movRi(11n, 256n),
    label("Lr5j_tdc_b0"),
    addRr(11n, 1n),
    movRm(6n, 4n, 384n),
    movRr(0n, 11n),
    shlRi(0n, 2n),
    addRr(6n, 0n),
    movRm32(0n, 6n, 64n),
    addRi(0n, 1n),
    movMr32(6n, 64n, 0n),
    shlRi(11n, 16n),
    shlRi(1n, 12n),
    orRr(11n, 1n),
    orRr(11n, 2n),
    movMr32(14n, 0n, 11n),
    addRi(14n, 4n),
    movRi(10n, 512n),
    cmpRi(7n, 0n),
    jcc("e", "Lr5j_tac_b0"),
    movRi(10n, 768n),
    label("Lr5j_tac_b0"),
    shrRi(5n, 1n),
    movRi(3n, -1n),
    label("Lr5j_tac_lp"),
    cmpRi(5n, 0n),
    jcc("e", "Lr5j_tac_end")
  );
  const a1 = xaAsm(
    xaR5xRaw(a0b, [76n, 15n, 188n, 197n]),
    movRr(11n, 5n),
    subRi(11n, 1n),
    andRr(5n, 11n),
    movRr(9n, 8n),
    subRr(9n, 3n),
    subRi(9n, 1n),
    movRr(3n, 8n),
    movRr(11n, 8n),
    shlRi(11n, 1n),
    addRi(11n, 2n),
    addRr(11n, 4n)
  );
  const a2 = xaAsm(
    xaR5xRaw(a1, [73n, 15n, 191n, 3n]),
    movRr(6n, 0n),
    addRi(6n, 1023n),
    cmpRi(6n, 2046n),
    jcc("a", "Lr5j_enc_err"),
    label("Lr5j_tzrl_lp"),
    cmpRi(9n, 16n),
    jcc("b", "Lr5j_tac_sym"),
    subRi(9n, 16n),
    movRr(11n, 10n),
    addRi(11n, 240n),
    movRm(6n, 4n, 384n),
    movRr(2n, 11n),
    shlRi(2n, 2n),
    addRr(6n, 2n),
    movRm32(2n, 6n, 64n),
    addRi(2n, 1n),
    movMr32(6n, 64n, 2n),
    shlRi(11n, 16n),
    movMr32(14n, 0n, 11n),
    addRi(14n, 4n),
    jmp("Lr5j_tzrl_lp"),
    label("Lr5j_tac_sym"),
    movRr(6n, 0n),
    sarRi(6n, 63n),
    movRr(2n, 0n),
    xorRr(2n, 6n),
    subRr(2n, 6n),
    bsrRr(1n, 2n),
    addRi(1n, 1n),
    movRr(2n, 0n),
    addRr(2n, 6n),
    movRi(11n, 1n),
    shlRcl(11n),
    subRi(11n, 1n),
    andRr(2n, 11n),
    movRr(11n, 9n),
    shlRi(11n, 4n),
    orRr(11n, 1n),
    addRr(11n, 10n),
    movRm(6n, 4n, 384n),
    movRr(0n, 11n),
    shlRi(0n, 2n),
    addRr(6n, 0n),
    movRm32(0n, 6n, 64n),
    addRi(0n, 1n),
    movMr32(6n, 64n, 0n),
    shlRi(11n, 16n),
    shlRi(1n, 12n),
    orRr(11n, 1n),
    orRr(11n, 2n),
    movMr32(14n, 0n, 11n),
    addRi(14n, 4n),
    jmp("Lr5j_tac_lp"),
    label("Lr5j_tac_end"),
    cmpRi(3n, 62n),
    jcc("ge", "Lr5j_blk_done"),
    movRr(11n, 10n),
    movRm(6n, 4n, 384n),
    movRr(0n, 11n),
    shlRi(0n, 2n),
    addRr(6n, 0n),
    movRm32(0n, 6n, 64n),
    addRi(0n, 1n),
    movMr32(6n, 64n, 0n),
    shlRi(11n, 16n),
    movMr32(14n, 0n, 11n),
    addRi(14n, 4n),
    jmp("Lr5j_blk_done")
  );
  return a2;
}

/** Emit direct DC+AC Huffman encoding from zigzag i16[64] at [rsp+0..127] + 64-bit nz_mask in rbp(5) (zero-skip bsf!). */
// local
function xaR5xJpegEncHuffBlk(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    xorRr(0n, 0n),
    movRr(11n, 5n),
    andRi(11n, 1n),
    cmpRi(11n, 0n),
    jcc("e", "Lr5j_dc_z"),
    movRr(11n, 4n)
  );
  const a0b = xaAsm(
    xaR5xRaw(a0, [73n, 15n, 191n, 3n]),
    label("Lr5j_dc_z"),
    movRm(7n, 4n, 448n),
    movRr(11n, 7n),
    shlRi(11n, 3n),
    addRr(11n, 4n),
    movRm(2n, 11n, 464n),
    movMr(11n, 464n, 0n),
    subRr(0n, 2n),
    movRr(6n, 0n),
    addRi(6n, 1023n),
    cmpRi(6n, 2046n),
    jcc("a", "Lr5j_dc_big"),
    shlRi(6n, 2n),
    addRr(6n, 15n),
    movRm32(2n, 6n, 6148n),
    movRr(1n, 2n),
    shrRi(1n, 16n),
    andRi(2n, 65535n),
    jmp("Lr5j_dc_emit"),
    label("Lr5j_dc_big"),
    cmpRi(0n, -2047n),
    jcc("l", "Lr5j_enc_err"),
    cmpRi(0n, 2047n),
    jcc("g", "Lr5j_enc_err"),
    movRi(1n, 11n),
    movRr(6n, 0n),
    sarRi(6n, 63n),
    movRr(2n, 0n),
    addRr(2n, 6n),
    andRi(2n, 2047n),
    label("Lr5j_dc_emit"),
    xorRr(11n, 11n),
    cmpRi(7n, 0n),
    jcc("e", "Lr5j_dc_b0"),
    movRi(11n, 16n),
    label("Lr5j_dc_b0"),
    addRr(11n, 1n),
    shlRi(11n, 3n),
    addRr(11n, 15n),
    movRm32(0n, 11n, 1792n),
    movRm32(1n, 11n, 1796n),
    orRr(0n, 2n)
  );
  const a1 = xaR5xJpegPut64(a0b, "Lr5j_dc_nf", "Lr5j_dc_fl");
  const a2 = xaAsm(
    a1,
    movRr(10n, 15n),
    addRi(10n, 14336n),
    cmpRi(7n, 0n),
    jcc("e", "Lr5j_ac_b0"),
    addRi(10n, 2048n),
    label("Lr5j_ac_b0"),
    movRr(7n, 15n),
    addRi(7n, 10240n),
    shrRi(5n, 1n),
    xorRr(3n, 3n),
    cmpRi(5n, 0n),
    jcc("e", "Lr5j_ac_end"),
    label("Lr5j_ac_lp")
  );
  const a2b = xaAsm(
    xaR5xRaw(a2, [76n, 15n, 188n, 197n]),
    movRr(11n, 5n),
    subRi(11n, 1n),
    andRr(5n, 11n),
    movRr(9n, 8n),
    subRr(9n, 3n),
    movRr(3n, 8n),
    addRi(3n, 1n)
  );
  const a2c = xaAsm(
    xaR5xRaw(a2b, [74n, 15n, 191n, 68n, 68n, 2n]),
    cmpRi(9n, 16n),
    jcc("ae", "Lr5j_zrl_lp"),
    label("Lr5j_ac_sym")
  );
  const a4b = xaAsm(xaR5xRaw(a2c, [15n, 183n, 20n, 135n, 15n, 183n, 76n, 135n, 2n]), shlRi(9n, 4n), orRr(9n, 1n));
  const a5 = xaAsm(
    xaR5xRaw(a4b, [67n, 139n, 4n, 202n, 67n, 139n, 76n, 202n, 4n]),
    orRr(0n, 2n),
    addRr(13n, 1n),
    jcc("ns", "Lr5j_ac_fl"),
    shlRcl(12n),
    orRr(12n, 0n),
    label("Lr5j_ac_nf"),
    cmpRi(5n, 0n),
    jcc("ne", "Lr5j_ac_lp"),
    label("Lr5j_ac_end"),
    cmpRi(3n, 63n),
    jcc("ge", "Lr5j_blk_done"),
    movRm32(0n, 10n, 0n),
    movRm32(1n, 10n, 4n)
  );
  const a6 = xaR5xJpegPut64(a5, "Lr5j_eb_nf", "Lr5j_eb_fl");
  const a7 = xaAsm(
    xaR5xJpegPut64(xaAsm(
      a6,
      jmp("Lr5j_blk_done"),
      label("Lr5j_ac_fl"),
      call("Lr5j_fl64_sub"),
      jmp("Lr5j_ac_nf"),
      label("Lr5j_zrl_lp"),
      subRi(9n, 16n),
      movMr(4n, 504n, 0n),
      movRm32(0n, 10n, 1920n),
      movRm32(1n, 10n, 1924n)
    ), "Lr5j_zr_nf", "Lr5j_zr_fl"),
    movRm(0n, 4n, 504n),
    cmpRi(9n, 16n),
    jcc("ae", "Lr5j_zrl_lp"),
    jmp("Lr5j_ac_sym")
  );
  return a7;
}

/**
 * Emit flt 15 (fused MCU-row pure-VEX AVX2 FDCT + 16-bit vpmulhuw quant + 64-bit Huffman/Token encoder).
 * Modes: 0=Gray8 fast, 1=Y420 fast, 4=Gray8 opt, 5=Y420 opt, 11=Fused RGB24->L1-Y420 fast, 15=Fused RGB24->L1-Y420 opt!
 */
// local
function xaR5xJpegEncRowOnto(acc: unknown): unknown {
  const a0 = xaR5xSt32s(xaAsm(
    acc,
    label("Lr5j_enc_row"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 1216n),
    movMr(4n, 384n, 6n),
    movMr(4n, 392n, 2n),
    shrRi(11n, 8n),
    movMr(4n, 400n, 11n),
    movMr(4n, 408n, 8n),
    movMr(4n, 416n, 9n),
    movRr(15n, 1n)
  ), 0n, 512n, [
    xaR5xP16(1n, 1n),
    xaR5xP16(1n, -1n),
    xaR5xP16(4433n, 10703n),
    xaR5xP16(-10704n, 4433n),
    xaR5xP16(-11363n, 9633n),
    xaR5xP16(-6436n, 2260n),
    xaR5xP16(9633n, 2261n),
    xaR5xP16(-11362n, 6437n),
    xaR5xP16(-6436n, -11362n),
    xaR5xP16(-2259n, 9633n),
    xaR5xP16(2260n, 6437n),
    xaR5xP16(9633n, 11363n),
    1024n,
    16384n,
    2n,
    0n,
    218894094n,
    151522058n,
    84150022n,
    16777986n,
    134154239n,
    67044351n,
    65536n,
    458755n,
    2031631n,
    8323135n,
    33489151n,
    134153215n,
    16843009n,
    16843009n,
    -2139062144n,
    -2139062144n
  ]);
  const a0m = xaAsm(
    xaR5xSt32s(xaR5xSt32s(xaR5xSt32s(xaR5xSt32s(xaR5xSt32s(xaR5xSt32s(xaR5xSt32s(xaAsm(a0, movRr(0n, 9n), andRi(0n, 8n), cmpRi(0n, 0n), jcc("e", "Lr5j_nomsk")), 0n, 1024n, [151388928n, 2155876108n, 2155905152n, 2155905152n]), 0n, 1040n, [2155905152n, 84050048n, 2155905152n, 2155905152n]), 0n, 1056n, [168231937n, 2155905037n, 2155905152n, 2155905152n]), 0n, 1072n, [2155905152n, 100860032n, 2155905152n, 2155905152n]), 0n, 1088n, [185074946n, 2155905038n, 2155905152n, 2155905152n]), 0n, 1104n, [2155905152n, 117703040n, 2155905152n, 2155905152n]), 0n, 1120n, [1n, 2n, 1n, 2n]),
    label("Lr5j_nomsk")
  );
  const a0b = xaAsm(
    a0m,
    movRm32(14n, 6n, 0n),
    addRr(14n, 6n),
    movRm32(0n, 6n, 4n),
    subRi(0n, 3072n),
    movRr(1n, 9n),
    andRi(1n, 4n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5j_rsv"),
    addRi(0n, 1472n),
    label("Lr5j_rsv"),
    addRr(0n, 6n),
    movMr(4n, 424n, 0n),
    movRm(12n, 6n, 12n),
    movRm32(13n, 6n, 20n),
    subRi(13n, 64n),
    movRm32(0n, 6n, 28n),
    subRi(0n, 2048n),
    movMr(4n, 464n, 0n),
    movRm32(0n, 6n, 32n),
    subRi(0n, 2048n),
    movMr(4n, 472n, 0n),
    movRm32(0n, 6n, 36n),
    subRi(0n, 2048n),
    movMr(4n, 480n, 0n),
    xorRr(0n, 0n),
    movMr(4n, 432n, 0n),
    label("Lr5j_mcu_lp"),
    movRm(0n, 4n, 432n),
    movRm(1n, 4n, 408n),
    cmpRr(0n, 1n),
    jcc("ae", "Lr5j_enc_done"),
    movRm(1n, 4n, 424n),
    cmpRr(14n, 1n),
    jcc("a", "Lr5j_enc_done"),
    movRm(0n, 4n, 416n),
    andRi(0n, 8n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5j_rgb16_l1"),
    label("Lr5j_r16_dn"),
    xorRr(1n, 1n),
    movMr(4n, 440n, 1n),
    label("Lr5j_blk_lp"),
    movRm(0n, 4n, 432n),
    movRm(1n, 4n, 400n),
    movRm(2n, 4n, 392n),
    movRm(6n, 4n, 416n),
    andRi(6n, 1n),
    cmpRi(6n, 0n),
    jcc("ne", "Lr5j_y420_blk"),
    shlRi(0n, 3n),
    addRr(2n, 0n),
    xorRr(6n, 6n),
    movMr(4n, 448n, 6n),
    movRr(8n, 15n),
    jmp("Lr5j_blk_go"),
    label("Lr5j_y420_blk"),
    movRm(6n, 4n, 416n),
    andRi(6n, 8n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5j_y420_s"),
    xorRr(0n, 0n),
    movRi(1n, 16n),
    movRr(2n, 4n),
    addRi(2n, 640n),
    label("Lr5j_y420_s"),
    movRm(7n, 4n, 440n),
    cmpRi(7n, 4n),
    jcc("ae", "Lr5j_y420_c"),
    shlRi(0n, 4n),
    addRr(2n, 0n),
    movRr(6n, 7n),
    andRi(6n, 1n),
    shlRi(6n, 3n),
    addRr(2n, 6n),
    cmpRi(7n, 2n),
    jcc("b", "Lr5j_y420_y0"),
    movRr(6n, 1n),
    shlRi(6n, 3n),
    addRr(2n, 6n),
    label("Lr5j_y420_y0"),
    xorRr(6n, 6n),
    movMr(4n, 448n, 6n),
    movRr(8n, 15n),
    jmp("Lr5j_blk_go"),
    label("Lr5j_y420_c"),
    shlRi(0n, 3n),
    addRr(2n, 0n),
    movRr(6n, 1n),
    shlRi(6n, 4n),
    addRr(2n, 6n),
    cmpRi(7n, 4n),
    jcc("e", "Lr5j_y420_cb"),
    movRr(6n, 1n),
    shlRi(6n, 2n),
    addRr(2n, 6n),
    label("Lr5j_y420_cb"),
    shrRi(1n, 1n),
    subRi(7n, 3n),
    movMr(4n, 448n, 7n),
    movRr(8n, 15n),
    addRi(8n, 384n),
    label("Lr5j_blk_go")
  );
  const a0q = xaAsm(
    xaR5xJpegEncFdctQ(a0b),
    movRm(6n, 4n, 416n),
    andRi(6n, 4n),
    cmpRi(6n, 0n),
    jcc("ne", "Lr5j_tok_blk")
  );
  const a1 = xaR5xJpegEncTokBlk(xaAsm(xaR5xJpegEncHuffBlk(a0q), jmp("Lr5j_blk_done")));
  return xaR5xRgb16L1Onto(xaR5xJpegFl64SubOnto(xaAsm(
    a1,
    label("Lr5j_blk_done"),
    movRm(6n, 4n, 416n),
    andRi(6n, 1n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5j_mcu_next"),
    movRm(7n, 4n, 440n),
    addRi(7n, 1n),
    movMr(4n, 440n, 7n),
    cmpRi(7n, 6n),
    jcc("b", "Lr5j_blk_lp"),
    label("Lr5j_mcu_next"),
    movRm(0n, 4n, 432n),
    addRi(0n, 1n),
    movMr(4n, 432n, 0n),
    jmp("Lr5j_mcu_lp"),
    label("Lr5j_enc_err"),
    movRm(6n, 4n, 384n),
    movRi(0n, 2n),
    movMr32(6n, 24n, 0n),
    label("Lr5j_enc_done"),
    addRi(13n, 64n),
    movRm(6n, 4n, 416n),
    andRi(6n, 4n),
    cmpRi(6n, 0n),
    jcc("ne", "Lr5j_enc_st"),
    label("Lr5j_enc_dr"),
    cmpRi(13n, 8n),
    jcc("b", "Lr5j_enc_st"),
    subRi(13n, 8n),
    movRr(6n, 12n),
    movRr(1n, 13n),
    shrRcl(6n),
    andRi(6n, 255n),
    movMr8(14n, 0n, 6n),
    addRi(14n, 1n),
    cmpRi(6n, 255n),
    jcc("ne", "Lr5j_enc_dnz"),
    xorRr(6n, 6n),
    movMr8(14n, 0n, 6n),
    addRi(14n, 1n),
    label("Lr5j_enc_dnz"),
    movRi(11n, 1n),
    shlRcl(11n),
    subRi(11n, 1n),
    andRr(12n, 11n),
    jmp("Lr5j_enc_dr"),
    label("Lr5j_enc_st"),
    movRm(6n, 4n, 384n),
    subRr(14n, 6n),
    movMr32(6n, 0n, 14n),
    movMr(6n, 12n, 12n),
    movMr32(6n, 20n, 13n),
    movRm(0n, 4n, 464n),
    addRi(0n, 2048n),
    movMr32(6n, 28n, 0n),
    movRm(0n, 4n, 472n),
    addRi(0n, 2048n),
    movMr32(6n, 32n, 0n),
    movRm(0n, 4n, 480n),
    addRi(0n, 2048n),
    movMr32(6n, 36n, 0n),
    movRm(0n, 4n, 432n),
    movMr32(6n, 56n, 0n),
    vzeroupper(),
    addRi(4n, 1216n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    jmp(29n)
  )));
}

/**
 * Emit pure-VEX 8-column AVX2 IDCT 1D core loading constants via 1-cycle vpbroadcastd [rsp+cbase] (zero cross-domain stalls).
 * cbase holds 14x u32 constants: +0..44: 12 IDCT pairs, +48: bias_p1 (1024), +52: bias_p2 (131072).
 */
// local
function xaR5xIdct8colAvxFast(acc: unknown, inOff: unknown, outOff: unknown, p2: unknown, cbase: unknown): unknown {
  const shift = (al_truthy(p2) ? 18n : 11n);
  const boff = (cbase + (al_truthy(p2) ? 52n : 48n));
  const a0 = xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(acc, 1n, 0n, 2n, 111n, 0n, 4n, inOff), 1n, 0n, 2n, 111n, 4n, 4n, (inOff + 64n)), 1n, 0n, 2n, 111n, 1n, 4n, (inOff + 32n)), 1n, 0n, 2n, 111n, 5n, 4n, (inOff + 96n)), 1n, 0n, 2n, 111n, 2n, 4n, (inOff + 112n)), 1n, 0n, 2n, 111n, 6n, 4n, (inOff + 80n)), 1n, 0n, 2n, 111n, 3n, 4n, (inOff + 48n)), 1n, 0n, 2n, 111n, 7n, 4n, (inOff + 16n));
  const a1 = xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(a0, 0n, 0n, 4n, 15n), 1n, 1n, 5n, 15n), 2n, 2n, 6n, 15n), 3n, 3n, 7n, 15n);
  const a2 = xaR5xVex(xaR5xVbcastRsp(a1, 4n, cbase), 1n, 0n, 1n, 0n, 245n, 4n, 4n, -1n);
  const a3 = xaR5xVex(xaR5xVbcastRsp(a2, 5n, (cbase + 4n)), 1n, 0n, 1n, 0n, 245n, 5n, 5n, -1n);
  const a4 = xaR5xVex(xaR5xVbcastRsp(a3, 6n, (cbase + 8n)), 1n, 0n, 1n, 1n, 245n, 6n, 6n, -1n);
  const a5 = xaR5xVex(xaR5xVbcastRsp(a4, 7n, (cbase + 12n)), 1n, 0n, 1n, 1n, 245n, 7n, 7n, -1n);
  const a6 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a5, 1n, 0n, 1n, 4n, 254n, 8n, 7n, -1n), 1n, 0n, 1n, 4n, 250n, 9n, 7n, -1n), 1n, 0n, 1n, 5n, 254n, 10n, 6n, -1n), 1n, 0n, 1n, 5n, 250n, 11n, 6n, -1n);
  const a7 = xaR5xVdot8Rsp(a6, 4n, 2n, (cbase + 16n), 3n, (cbase + 20n));
  const a8 = xaR5xVdot8Rsp(a7, 5n, 2n, (cbase + 24n), 3n, (cbase + 28n));
  const a9 = xaR5xVdot8Rsp(a8, 6n, 2n, (cbase + 32n), 3n, (cbase + 36n));
  const a10 = xaR5xVdot8Rsp(a9, 7n, 2n, (cbase + 40n), 3n, (cbase + 44n));
  const a11 = xaR5xVbcastRsp(a10, 12n, boff);
  const a12 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a11, 1n, 0n, 1n, 8n, 254n, 8n, 12n, -1n), 1n, 0n, 1n, 9n, 254n, 9n, 12n, -1n), 1n, 0n, 1n, 10n, 254n, 10n, 12n, -1n), 1n, 0n, 1n, 11n, 254n, 11n, 12n, -1n);
  const a13 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a12, 1n, 0n, 1n, 8n, 254n, 0n, 7n, -1n), 1n, 0n, 1n, 8n, 250n, 1n, 7n, -1n), 1n, 0n, 1n, 10n, 254n, 2n, 6n, -1n), 1n, 0n, 1n, 10n, 250n, 3n, 6n, -1n), 1n, 0n, 1n, 0n, 114n, 4n, 0n, shift), 1n, 0n, 1n, 1n, 114n, 4n, 1n, shift), 1n, 0n, 1n, 2n, 114n, 4n, 2n, shift), 1n, 0n, 1n, 3n, 114n, 4n, 3n, shift);
  const a14 = xaAsm(
    a13,
    vmovdquMy(4n, outOff, 0n),
    vmovdquMy(4n, (outOff + 224n), 1n),
    vmovdquMy(4n, (outOff + 32n), 2n),
    vmovdquMy(4n, (outOff + 192n), 3n)
  );
  const a15 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a14, 1n, 0n, 1n, 11n, 254n, 0n, 5n, -1n), 1n, 0n, 1n, 11n, 250n, 1n, 5n, -1n), 1n, 0n, 1n, 9n, 254n, 2n, 4n, -1n), 1n, 0n, 1n, 9n, 250n, 3n, 4n, -1n), 1n, 0n, 1n, 0n, 114n, 4n, 0n, shift), 1n, 0n, 1n, 1n, 114n, 4n, 1n, shift), 1n, 0n, 1n, 2n, 114n, 4n, 2n, shift), 1n, 0n, 1n, 3n, 114n, 4n, 3n, shift);
  return xaAsm(
    a15,
    vmovdquMy(4n, (outOff + 64n), 0n),
    vmovdquMy(4n, (outOff + 160n), 1n),
    vmovdquMy(4n, (outOff + 96n), 2n),
    vmovdquMy(4n, (outOff + 128n), 3n)
  );
}

/** Emit IN-REGISTER 1D AVX2 IDCT core from 8 xmm inputs (i0..i7) -> packed i16 output rows in xmm0..xmm7 (zero stack!). */
// local
function xaR5xIdct1dI16(acc: unknown, p2: unknown, cbase: unknown, i0: unknown, i1: unknown, i2: unknown, i3: unknown, i4: unknown, i5: unknown, i6: unknown, i7: unknown): unknown {
  const shift = (al_truthy(p2) ? 18n : 11n);
  const boff = (cbase + (al_truthy(p2) ? 52n : 48n));
  const a1 = (
    (i1 === 1n)
      ? xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(acc, 12n, i3, i1, 15n), 13n, i7, i5, 15n), 14n, i2, i6, 15n), 0n, i0, i4, 15n), 1n, 0n, 1n, 0n, 111n, 1n, 14n, -1n), 1n, 0n, 1n, 0n, 111n, 2n, 13n, -1n), 1n, 0n, 1n, 0n, 111n, 3n, 12n, -1n)
      : xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(acc, 3n, i3, i1, 15n), 2n, i7, i5, 15n), 1n, i2, i6, 15n), 0n, i0, i4, 15n)
  );
  const a2 = xaR5xVex(xaR5xVbcastRsp(a1, 4n, cbase), 1n, 0n, 1n, 0n, 245n, 4n, 4n, -1n);
  const a3 = xaR5xVex(xaR5xVbcastRsp(a2, 5n, (cbase + 4n)), 1n, 0n, 1n, 0n, 245n, 5n, 5n, -1n);
  const a4 = xaR5xVex(xaR5xVbcastRsp(a3, 6n, (cbase + 8n)), 1n, 0n, 1n, 1n, 245n, 6n, 6n, -1n);
  const a5 = xaR5xVex(xaR5xVbcastRsp(a4, 7n, (cbase + 12n)), 1n, 0n, 1n, 1n, 245n, 7n, 7n, -1n);
  const a6 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a5, 1n, 0n, 1n, 4n, 254n, 8n, 7n, -1n), 1n, 0n, 1n, 4n, 250n, 9n, 7n, -1n), 1n, 0n, 1n, 5n, 254n, 10n, 6n, -1n), 1n, 0n, 1n, 5n, 250n, 11n, 6n, -1n);
  const a7 = xaR5xVdot8Rsp(a6, 4n, 2n, (cbase + 16n), 3n, (cbase + 20n));
  const a8 = xaR5xVdot8Rsp(a7, 5n, 2n, (cbase + 24n), 3n, (cbase + 28n));
  const a9 = xaR5xVdot8Rsp(a8, 6n, 2n, (cbase + 32n), 3n, (cbase + 36n));
  const a10 = xaR5xVdot8Rsp(a9, 7n, 2n, (cbase + 40n), 3n, (cbase + 44n));
  const a11 = xaR5xVbcastRsp(a10, 12n, boff);
  const a12 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a11, 1n, 0n, 1n, 8n, 254n, 8n, 12n, -1n), 1n, 0n, 1n, 9n, 254n, 9n, 12n, -1n), 1n, 0n, 1n, 10n, 254n, 10n, 12n, -1n), 1n, 0n, 1n, 11n, 254n, 11n, 12n, -1n);
  const a13 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a12, 1n, 0n, 1n, 8n, 254n, 0n, 7n, -1n), 1n, 0n, 1n, 8n, 250n, 1n, 7n, -1n), 1n, 0n, 1n, 10n, 254n, 2n, 6n, -1n), 1n, 0n, 1n, 10n, 250n, 3n, 6n, -1n), 1n, 0n, 1n, 0n, 114n, 4n, 0n, shift), 1n, 0n, 1n, 1n, 114n, 4n, 1n, shift), 1n, 0n, 1n, 2n, 114n, 4n, 2n, shift), 1n, 0n, 1n, 3n, 114n, 4n, 3n, shift);
  const c0 = xaR5xPack1I16(xaR5xPack1I16(xaR5xPack1I16(xaR5xPack1I16(a13, 12n, 0n), 13n, 2n), 14n, 3n), 15n, 1n);
  const c1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(c0, 1n, 0n, 1n, 11n, 254n, 0n, 5n, -1n), 1n, 0n, 1n, 11n, 250n, 1n, 5n, -1n), 1n, 0n, 1n, 9n, 254n, 2n, 4n, -1n), 1n, 0n, 1n, 9n, 250n, 3n, 4n, -1n), 1n, 0n, 1n, 0n, 114n, 4n, 0n, shift), 1n, 0n, 1n, 1n, 114n, 4n, 1n, shift), 1n, 0n, 1n, 2n, 114n, 4n, 2n, shift), 1n, 0n, 1n, 3n, 114n, 4n, 3n, shift);
  const c2 = xaR5xPack1I16(xaR5xPack1I16(xaR5xPack1I16(xaR5xPack1I16(c1, 5n, 1n), 4n, 3n), 3n, 2n), 2n, 0n);
  return xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(c2, 1n, 0n, 0n, 0n, 111n, 0n, 12n, -1n), 1n, 0n, 0n, 0n, 111n, 1n, 13n, -1n), 1n, 0n, 0n, 0n, 111n, 6n, 14n, -1n), 1n, 0n, 0n, 0n, 111n, 7n, 15n, -1n);
}

/** Emit +128, vpackuswb, vmovq [base], xmm_src and advance base += st_reg. */
// local
function xaR5xIdctStU8(acc: unknown, src: unknown, c128: unknown, base: unknown, stReg: unknown, advance: unknown): unknown {
  const a0 = xaR5xVmem(xaR5xVex(xaR5xVex(acc, 1n, 0n, 0n, src, 253n, src, c128, -1n), 1n, 0n, 0n, src, 103n, src, src, -1n), 1n, 0n, 1n, 214n, src, base, 0n);
  if (al_truthy(advance)) {
    return xaAsm(a0, addRr(base, stReg));
  } else {
    return a0;
  }
}

/** Emit complete ZERO-INTERMEDIATE-STACK BIT-EXACT IJG 2D AVX2 IDCT directly from xmm0..xmm7! */
// local
function xaR5xIdct2dInregRegs(acc: unknown, cbase: unknown, dstReg: unknown, stReg: unknown): unknown {
  const a1 = xaR5xTr8x8Reg(xaR5xIdct1dI16(xaR5xTr8x8Reg(xaR5xIdct1dI16(acc, null, cbase, 0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n)), true, cbase, 0n, 2n, 4n, 6n, 8n, 9n, 10n, 11n));
  const a2 = xaR5xVex(xaR5xVex(xaAsm(a1, movRi(0n, 8388736n)), 1n, 0n, 0n, 0n, 110n, 12n, 0n, -1n), 1n, 0n, 0n, 0n, 112n, 12n, 12n, 0n);
  return xaR5xIdctStU8(xaR5xIdctStU8(xaR5xIdctStU8(xaR5xIdctStU8(xaR5xIdctStU8(xaR5xIdctStU8(xaR5xIdctStU8(xaR5xIdctStU8(a2, 0n, 12n, dstReg, stReg, true), 2n, 12n, dstReg, stReg, true), 4n, 12n, dstReg, stReg, true), 6n, 12n, dstReg, stReg, true), 8n, 12n, dstReg, stReg, true), 9n, 12n, dstReg, stReg, true), 10n, 12n, dstReg, stReg, true), 11n, 12n, dstReg, stReg, null);
}

/** Emit complete ZERO-INTERMEDIATE-STACK BIT-EXACT IJG 2D AVX2 IDCT loading [rsp+0..127] -> xmm0..xmm7! */
// local
function xaR5xIdct2dInreg(acc: unknown, cbase: unknown, dstReg: unknown, stReg: unknown): unknown {
  const a0 = xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(acc, 1n, 0n, 2n, 111n, 0n, 4n, 0n), 1n, 0n, 2n, 111n, 1n, 4n, 16n), 1n, 0n, 2n, 111n, 2n, 4n, 32n), 1n, 0n, 2n, 111n, 3n, 4n, 48n), 1n, 0n, 2n, 111n, 4n, 4n, 64n), 1n, 0n, 2n, 111n, 5n, 4n, 80n), 1n, 0n, 2n, 111n, 6n, 4n, 96n), 1n, 0n, 2n, 111n, 7n, 4n, 112n);
  return xaR5xIdct2dInregRegs(a0, cbase, dstReg, stReg);
}

/** Emit pure-VEX 8-column AVX2 IDCT 1D core (NO vzeroupper; caller executes vzeroupper once at end of block/row). */
// local
function xaR5xIdct8colAvxNovzu(acc: unknown, inOff: unknown, outOff: unknown, bias: unknown, shift: unknown): unknown {
  const a0 = xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(xaR5xVmem(acc, 1n, 0n, 2n, 111n, 0n, 4n, inOff), 1n, 0n, 2n, 111n, 4n, 4n, (inOff + 64n)), 1n, 0n, 2n, 111n, 1n, 4n, (inOff + 32n)), 1n, 0n, 2n, 111n, 5n, 4n, (inOff + 96n)), 1n, 0n, 2n, 111n, 2n, 4n, (inOff + 112n)), 1n, 0n, 2n, 111n, 6n, 4n, (inOff + 80n)), 1n, 0n, 2n, 111n, 3n, 4n, (inOff + 48n)), 1n, 0n, 2n, 111n, 7n, 4n, (inOff + 16n));
  const a1 = xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(a0, 0n, 0n, 4n, 15n), 1n, 1n, 5n, 15n), 2n, 2n, 6n, 15n), 3n, 3n, 7n, 15n);
  const a2 = xaR5xVex(xaR5xVsplat32(a1, 4n, 0n, xaR5xP16(8192n, 8192n)), 1n, 0n, 1n, 0n, 245n, 4n, 4n, -1n);
  const a3 = xaR5xVex(xaR5xVsplat32(a2, 5n, 0n, xaR5xP16(8192n, -8192n)), 1n, 0n, 1n, 0n, 245n, 5n, 5n, -1n);
  const a4 = xaR5xVex(xaR5xVsplat32(a3, 6n, 0n, xaR5xP16(4433n, -10704n)), 1n, 0n, 1n, 1n, 245n, 6n, 6n, -1n);
  const a5 = xaR5xVex(xaR5xVsplat32(a4, 7n, 0n, xaR5xP16(10703n, 4433n)), 1n, 0n, 1n, 1n, 245n, 7n, 7n, -1n);
  const a6 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a5, 1n, 0n, 1n, 4n, 254n, 8n, 7n, -1n), 1n, 0n, 1n, 4n, 250n, 9n, 7n, -1n), 1n, 0n, 1n, 5n, 254n, 10n, 6n, -1n), 1n, 0n, 1n, 5n, 250n, 11n, 6n, -1n);
  const a7 = xaR5xVdot8(a6, 4n, 2n, xaR5xP16(-11363n, 9633n), 3n, xaR5xP16(-6436n, 2260n));
  const a8 = xaR5xVdot8(a7, 5n, 2n, xaR5xP16(9633n, 2261n), 3n, xaR5xP16(-11362n, 6437n));
  const a9 = xaR5xVdot8(a8, 6n, 2n, xaR5xP16(-6436n, -11362n), 3n, xaR5xP16(-2259n, 9633n));
  const a10 = xaR5xVdot8(a9, 7n, 2n, xaR5xP16(2260n, 6437n), 3n, xaR5xP16(9633n, 11363n));
  const a11 = xaR5xVsplat32(a10, 12n, 0n, bias);
  const a12 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a11, 1n, 0n, 1n, 8n, 254n, 8n, 12n, -1n), 1n, 0n, 1n, 9n, 254n, 9n, 12n, -1n), 1n, 0n, 1n, 10n, 254n, 10n, 12n, -1n), 1n, 0n, 1n, 11n, 254n, 11n, 12n, -1n);
  const a13 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a12, 1n, 0n, 1n, 8n, 254n, 0n, 7n, -1n), 1n, 0n, 1n, 8n, 250n, 1n, 7n, -1n), 1n, 0n, 1n, 10n, 254n, 2n, 6n, -1n), 1n, 0n, 1n, 10n, 250n, 3n, 6n, -1n), 1n, 0n, 1n, 0n, 114n, 4n, 0n, shift), 1n, 0n, 1n, 1n, 114n, 4n, 1n, shift), 1n, 0n, 1n, 2n, 114n, 4n, 2n, shift), 1n, 0n, 1n, 3n, 114n, 4n, 3n, shift);
  const a14 = xaAsm(
    a13,
    vmovdquMy(4n, outOff, 0n),
    vmovdquMy(4n, (outOff + 224n), 1n),
    vmovdquMy(4n, (outOff + 32n), 2n),
    vmovdquMy(4n, (outOff + 192n), 3n)
  );
  const a15 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a14, 1n, 0n, 1n, 11n, 254n, 0n, 5n, -1n), 1n, 0n, 1n, 11n, 250n, 1n, 5n, -1n), 1n, 0n, 1n, 9n, 254n, 2n, 4n, -1n), 1n, 0n, 1n, 9n, 250n, 3n, 4n, -1n), 1n, 0n, 1n, 0n, 114n, 4n, 0n, shift), 1n, 0n, 1n, 1n, 114n, 4n, 1n, shift), 1n, 0n, 1n, 2n, 114n, 4n, 2n, shift), 1n, 0n, 1n, 3n, 114n, 4n, 3n, shift);
  return xaAsm(
    a15,
    vmovdquMy(4n, (outOff + 64n), 0n),
    vmovdquMy(4n, (outOff + 160n), 1n),
    vmovdquMy(4n, (outOff + 96n), 2n),
    vmovdquMy(4n, (outOff + 128n), 3n)
  );
}

/**
 * Emit inline MSB-aligned SWAR big-endian 32-bit JPEG refill into (r12=bb_msb, r13=bc) from rbx=src_ptr (rbp=src_safe_end).
 * Invariant: valid r13 bits occupy bits [64-r13 .. 63] of r12; bits [0 .. 63-r13] are ALWAYS 0!
 */
// local
function xaR5xJdecRefill(acc: unknown, lblOk: unknown, lblSlow: unknown, lblSlp: unknown, lblSff: unknown, lblSdone: unknown): unknown {
  return xaAsm(
    acc,
    cmpRi(13n, 29n),
    jcc("ae", lblOk),
    cmpRr(3n, 5n),
    jcc("a", lblSlow),
    movRm32(0n, 3n, 0n),
    bswap32(0n),
    movRr(6n, 0n),
    movRi(11n, -1n),
    shlRi(11n, 32n),
    shrRi(11n, 32n),
    xorRr(6n, 11n),
    subRi(6n, 16843009n),
    andRr(6n, 0n),
    andRi(6n, -2139062144n),
    cmpRi(6n, 0n),
    jcc("ne", lblSlow),
    movRi(1n, 32n),
    subRr(1n, 13n),
    shlRcl(0n),
    orRr(12n, 0n),
    addRi(13n, 32n),
    addRi(3n, 4n),
    jmp(lblOk),
    label(lblSlow),
    movRm(2n, 4n, 424n),
    label(lblSlp),
    cmpRi(13n, 52n),
    jcc("a", lblSdone),
    cmpRr(3n, 2n),
    jcc("ae", lblSdone),
    movzxRm8(0n, 3n, 0n),
    addRi(3n, 1n),
    cmpRi(0n, 255n),
    jcc("ne", lblSff),
    cmpRr(3n, 2n),
    jcc("ae", (lblSdone + "_b")),
    movzxRm8(6n, 3n, 0n),
    cmpRi(6n, 0n),
    jcc("ne", (lblSdone + "_b")),
    addRi(3n, 1n),
    label(lblSff),
    movRi(1n, 56n),
    subRr(1n, 13n),
    shlRcl(0n),
    orRr(12n, 0n),
    addRi(13n, 8n),
    jmp(lblSlp),
    label((lblSdone + "_b")),
    subRi(3n, 1n),
    label(lblSdone),
    label(lblOk)
  );
}

/** Emit inline 1..16-bit canonical JPEG Huffman slow decode from MSB-aligned r12 (zero mask shift!). */
// local
function xaR5xJdecSlow(acc: unknown, tblOff: unknown, lblLp: unknown, lblNxt: unknown, lblGot: unknown): unknown {
  const a0 = xaR5xJdecRefill(acc, (lblLp + "_rok"), (lblLp + "_rsl"), (lblLp + "_rlp"), (lblLp + "_rff"), (lblLp + "_rdn"));
  return xaAsm(
    a0,
    movRm(11n, 4n, 560n),
    addRi(11n, tblOff),
    movRi(6n, 1n),
    label(lblLp),
    cmpRi(6n, 16n),
    jcc("a", "Lr5j_dec_rb"),
    cmpRr(6n, 13n),
    jcc("a", "Lr5j_dec_rb"),
    movRr(2n, 6n),
    subRi(2n, 1n),
    shlRi(2n, 2n),
    addRr(2n, 11n),
    movRm32(9n, 2n, 0n),
    movsxRr(32n, 9n, 9n),
    movRi(1n, 64n),
    subRr(1n, 6n),
    movRr(0n, 12n),
    shrRcl(0n),
    cmpRr(0n, 9n),
    jcc("ge", lblNxt),
    movRr(1n, 6n),
    shlRcl(12n),
    subRr(13n, 6n),
    movRm32(9n, 2n, 64n),
    movsxRr(32n, 9n, 9n),
    addRr(0n, 9n),
    cmpRi(0n, 0n),
    jcc("l", "Lr5j_dec_rb"),
    cmpRi(0n, 255n),
    jcc("a", "Lr5j_dec_rb"),
    addRr(0n, 11n),
    movzxRm8(0n, 0n, 128n),
    jmp(lblGot),
    label(lblNxt),
    addRi(6n, 1n),
    jmp(lblLp)
  );
}

/** Emit Baseline JPEG DC + AC Huffman decode from MSB-aligned r12 (2-instr shr-54 peek, ~r12 sign-extend, 1-load qzz!). */
// local
function xaR5xJdecBlkHuff(acc: unknown): unknown {
  const a0 = xaAsm(
    xaR5xVex(acc, 1n, 0n, 1n, 0n, 239n, 0n, 0n, -1n),
    vmovdquMy(4n, 0n, 0n),
    vmovdquMy(4n, 32n, 0n),
    vmovdquMy(4n, 64n, 0n),
    vmovdquMy(4n, 96n, 0n),
    xorRr(14n, 14n)
  );
  const a1 = xaR5xJdecRefill(a0, "Lr5j_dr_ok", "Lr5j_dr_sl", "Lr5j_dr_lp", "Lr5j_dr_ff", "Lr5j_dr_dn");
  const a2 = xaAsm(
    a1,
    cmpRi(13n, 10n),
    jcc("b", "Lr5j_dc_slow"),
    movRr(0n, 12n),
    shrRi(0n, 54n),
    movRm(11n, 4n, 552n),
    shlRi(0n, 2n),
    addRr(11n, 0n),
    movRm32(0n, 11n, 0n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5j_dc_slow"),
    movRr(1n, 0n),
    andRi(1n, 31n),
    cmpRr(1n, 13n),
    jcc("a", "Lr5j_dec_rb"),
    shlRcl(12n),
    subRr(13n, 1n),
    movRr(6n, 0n),
    andRi(6n, 32n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5j_dc_unf"),
    shrRi(0n, 10n),
    subRi(0n, 2048n),
    jmp("Lr5j_dc_have"),
    label("Lr5j_dc_slow")
  );
  const a2s = xaR5xJdecSlow(a2, 0n, "Lr5j_dcs_lp", "Lr5j_dcs_nx", "Lr5j_dc_sym");
  const a2u = xaAsm(
    a2s,
    label("Lr5j_dc_unf"),
    shrRi(0n, 6n),
    label("Lr5j_dc_sym"),
    cmpRi(0n, 11n),
    jcc("a", "Lr5j_dec_rb"),
    cmpRi(0n, 0n),
    jcc("e", "Lr5j_dc_have"),
    movRr(9n, 0n)
  );
  const a3 = xaR5xJdecRefill(a2u, "Lr5j_d2_ok", "Lr5j_d2_sl", "Lr5j_d2_lp", "Lr5j_d2_ff", "Lr5j_d2_dn");
  const a4 = xaAsm(
    a3,
    cmpRr(9n, 13n),
    jcc("a", "Lr5j_dec_rb"),
    movRi(1n, 64n),
    subRr(1n, 9n),
    movRr(0n, 12n),
    shrRcl(0n),
    movRr(2n, 12n),
    xorRi(2n, -1n),
    shrRcl(2n),
    negR(2n),
    cmpRi(12n, 0n),
    cmovcc("ge", 0n, 2n),
    movRr(1n, 9n),
    shlRcl(12n),
    subRr(13n, 9n),
    label("Lr5j_dc_have"),
    movRm(7n, 4n, 520n),
    movRr(11n, 7n),
    shlRi(11n, 3n),
    addRr(11n, 4n),
    movRm(2n, 11n, 496n),
    addRr(0n, 2n),
    movMr(11n, 496n, 0n),
    movRm(11n, 4n, 544n)
  );
  const a5 = xaAsm(
    xaR5xRaw(a4, [73n, 15n, 191n, 83n, 2n]),
    imulRr(0n, 2n),
    movMr(4n, 568n, 0n),
    movMr16(4n, 0n, 0n),
    movRr(7n, 11n),
    movRi(8n, 1n),
    movRm(10n, 4n, 552n),
    addRi(10n, 4096n),
    label("Lr5j_da_lp"),
    cmpRi(8n, 64n),
    jcc("ae", "Lr5j_da_end")
  );
  const a6 = xaR5xJdecRefill(a5, "Lr5j_a1_ok", "Lr5j_a1_sl", "Lr5j_a1_lp", "Lr5j_a1_ff", "Lr5j_a1_dn");
  const a7 = xaAsm(
    a6,
    cmpRi(13n, 10n),
    jcc("b", "Lr5j_da_slow"),
    movRr(0n, 12n),
    shrRi(0n, 54n),
    shlRi(0n, 2n),
    addRr(0n, 10n),
    movRm32(0n, 0n, 0n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5j_da_slow"),
    movRr(1n, 0n),
    andRi(1n, 31n),
    cmpRr(1n, 13n),
    jcc("a", "Lr5j_dec_rb"),
    shlRcl(12n),
    subRr(13n, 1n),
    movRr(6n, 0n),
    andRi(6n, 32n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5j_da_unf"),
    movRr(6n, 0n),
    shrRi(6n, 6n),
    andRi(6n, 15n),
    addRr(8n, 6n),
    cmpRi(8n, 64n),
    jcc("ae", "Lr5j_dec_rb"),
    shrRi(0n, 10n),
    subRi(0n, 2048n),
    jmp("Lr5j_da_st"),
    label("Lr5j_da_slow")
  );
  const a7s = xaR5xJdecSlow(a7, 512n, "Lr5j_acs_lp", "Lr5j_acs_nx", "Lr5j_da_sym");
  const a7u = xaAsm(
    a7s,
    label("Lr5j_da_unf"),
    shrRi(0n, 6n),
    label("Lr5j_da_sym"),
    cmpRi(0n, 0n),
    jcc("e", "Lr5j_da_end"),
    cmpRi(0n, 240n),
    jcc("ne", "Lr5j_da_rs"),
    addRi(8n, 16n),
    cmpRi(8n, 64n),
    jcc("a", "Lr5j_dec_rb"),
    jcc("e", "Lr5j_da_end"),
    jmp("Lr5j_da_lp"),
    label("Lr5j_da_rs"),
    movRr(9n, 0n),
    andRi(9n, 15n),
    cmpRi(9n, 0n),
    jcc("e", "Lr5j_dec_rb"),
    cmpRi(9n, 11n),
    jcc("a", "Lr5j_dec_rb"),
    shrRi(0n, 4n),
    addRr(8n, 0n),
    cmpRi(8n, 64n),
    jcc("ae", "Lr5j_dec_rb")
  );
  const a8 = xaR5xJdecRefill(a7u, "Lr5j_a2_ok", "Lr5j_a2_sl", "Lr5j_a2_lp", "Lr5j_a2_ff", "Lr5j_a2_dn");
  const a9 = xaAsm(
    a8,
    cmpRr(9n, 13n),
    jcc("a", "Lr5j_dec_rb"),
    movRi(1n, 64n),
    subRr(1n, 9n),
    movRr(0n, 12n),
    shrRcl(0n),
    movRr(2n, 12n),
    xorRi(2n, -1n),
    shrRcl(2n),
    negR(2n),
    cmpRi(12n, 0n),
    cmovcc("ge", 0n, 2n),
    movRr(1n, 9n),
    shlRcl(12n),
    subRr(13n, 9n),
    label("Lr5j_da_st"),
    movRr(11n, 8n),
    shlRi(11n, 2n),
    addRr(11n, 7n),
    movRm32(2n, 11n, 0n),
    movRr(6n, 2n),
    andRi(6n, 65535n),
    movsxRr(32n, 2n, 2n),
    sarRi(2n, 16n),
    imulRr(0n, 2n),
    movRr(11n, 0n),
    addRi(11n, 1024n),
    cmpRi(11n, 2047n),
    jcc("a", "Lr5j_dec_rb"),
    addRr(6n, 4n),
    movMr16(6n, 0n, 0n),
    movRi(14n, 1n),
    addRi(8n, 1n),
    jmp("Lr5j_da_lp"),
    label("Lr5j_da_end")
  );
  return a9;
}

/** Emit flt 15 mode=2 (Baseline 4:2:0 JPEG MCU-row decoder: fused Huffman + DC-only fast path + pure-VEX AVX2 IDCT). */
// local
function xaR5xJpegDecRowOnto(acc: unknown): unknown {
  const a0 = xaR5xSt32s(xaAsm(
    acc,
    label("Lr5j_dec_row"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 640n),
    movMr(4n, 384n, 6n),
    movMr(4n, 392n, 2n),
    movRr(15n, 1n)
  ), 0n, 576n, [
    xaR5xP16(8192n, 8192n),
    xaR5xP16(8192n, -8192n),
    xaR5xP16(4433n, -10704n),
    xaR5xP16(10703n, 4433n),
    xaR5xP16(-11363n, 9633n),
    xaR5xP16(-6436n, 2260n),
    xaR5xP16(9633n, 2261n),
    xaR5xP16(-11362n, 6437n),
    xaR5xP16(-6436n, -11362n),
    xaR5xP16(-2259n, 9633n),
    xaR5xP16(2260n, 6437n),
    xaR5xP16(9633n, 11363n),
    1024n,
    131072n
  ]);
  const a0b = xaAsm(
    a0,
    movRr(0n, 11n),
    shrRi(0n, 8n),
    andRi(0n, 16777215n),
    movMr(4n, 400n, 0n),
    movRr(0n, 11n),
    shrRi(0n, 32n),
    movMr(4n, 408n, 0n),
    addRr(8n, 6n),
    movMr(4n, 416n, 8n),
    movRm(3n, 8n, 0n),
    addRr(3n, 2n),
    movRm(12n, 8n, 8n),
    movRm(13n, 8n, 16n),
    cmpRi(13n, 0n),
    jcc("ne", "Lr5j_in_sh"),
    xorRr(12n, 12n),
    jmp("Lr5j_in_dn"),
    label("Lr5j_in_sh"),
    movRi(1n, 64n),
    subRr(1n, 13n),
    shlRcl(12n),
    label("Lr5j_in_dn"),
    movRm(0n, 8n, 24n),
    movMr(4n, 496n, 0n),
    movRm(0n, 8n, 32n),
    movMr(4n, 504n, 0n),
    movRm(0n, 8n, 40n),
    movMr(4n, 512n, 0n),
    movRm(0n, 8n, 56n),
    addRr(0n, 2n),
    movMr(4n, 424n, 0n),
    movRr(5n, 0n),
    subRi(5n, 4n),
    xorRr(0n, 0n),
    movMr(4n, 432n, 0n),
    label("Lr5j_dm_lp"),
    movRm(0n, 4n, 432n),
    movRm(1n, 4n, 408n),
    cmpRr(0n, 1n),
    jcc("ae", "Lr5j_dec_ok"),
    movMr(4n, 448n, 3n),
    movMr(4n, 456n, 12n),
    movMr(4n, 464n, 13n),
    movRm(0n, 4n, 496n),
    movMr(4n, 472n, 0n),
    movRm(0n, 4n, 504n),
    movMr(4n, 480n, 0n),
    movRm(0n, 4n, 512n),
    movMr(4n, 488n, 0n),
    xorRr(0n, 0n),
    movMr(4n, 440n, 0n),
    label("Lr5j_db_lp"),
    movRm(0n, 4n, 432n),
    movRm(1n, 4n, 400n),
    movRm(6n, 4n, 384n),
    movRm(7n, 4n, 440n),
    cmpRi(7n, 4n),
    jcc("ae", "Lr5j_db_c"),
    shlRi(0n, 4n),
    addRr(6n, 0n),
    movRr(2n, 7n),
    andRi(2n, 1n),
    shlRi(2n, 3n),
    addRr(6n, 2n),
    cmpRi(7n, 2n),
    jcc("b", "Lr5j_db_y0"),
    movRr(2n, 1n),
    shlRi(2n, 3n),
    addRr(6n, 2n),
    label("Lr5j_db_y0"),
    movMr(4n, 528n, 6n),
    movMr(4n, 536n, 1n),
    xorRr(2n, 2n),
    movMr(4n, 520n, 2n),
    movRr(2n, 15n),
    addRi(2n, 16384n),
    movMr(4n, 544n, 2n),
    movMr(4n, 552n, 15n),
    movRr(2n, 15n),
    addRi(2n, 16896n),
    movMr(4n, 560n, 2n),
    jmp("Lr5j_db_go"),
    label("Lr5j_db_c"),
    shlRi(0n, 3n),
    addRr(6n, 0n),
    movRr(2n, 1n),
    shlRi(2n, 4n),
    addRr(6n, 2n),
    cmpRi(7n, 4n),
    jcc("e", "Lr5j_db_cb"),
    movRr(2n, 1n),
    shlRi(2n, 2n),
    addRr(6n, 2n),
    label("Lr5j_db_cb"),
    shrRi(1n, 1n),
    movMr(4n, 528n, 6n),
    movMr(4n, 536n, 1n),
    subRi(7n, 3n),
    movMr(4n, 520n, 7n),
    movRr(2n, 15n),
    addRi(2n, 16640n),
    movMr(4n, 544n, 2n),
    movRr(2n, 15n),
    addRi(2n, 8192n),
    movMr(4n, 552n, 2n),
    movRr(2n, 15n),
    addRi(2n, 17920n),
    movMr(4n, 560n, 2n),
    label("Lr5j_db_go")
  );
  const a1 = xaR5xJdecBlkHuff(a0b);
  const a2 = xaAsm(
    a1,
    cmpRi(14n, 0n),
    jcc("ne", "Lr5j_di_full"),
    movRm(0n, 4n, 568n),
    addRi(0n, 4n),
    sarRi(0n, 3n),
    addRi(0n, 128n),
    xorRr(2n, 2n),
    cmpRi(0n, 0n),
    cmovcc("l", 0n, 2n),
    movRi(2n, 255n),
    cmpRi(0n, 255n),
    cmovcc("g", 0n, 2n),
    movRr(1n, 0n),
    shlRi(1n, 8n),
    orRr(0n, 1n),
    movRr(1n, 0n),
    shlRi(1n, 16n),
    orRr(0n, 1n),
    movRr(1n, 0n),
    shlRi(1n, 32n),
    orRr(0n, 1n),
    movRm(7n, 4n, 528n),
    movRm(6n, 4n, 536n),
    movRi(9n, 8n),
    label("Lr5j_di_dclp"),
    movMr(7n, 0n, 0n),
    addRr(7n, 6n),
    subRi(9n, 1n),
    jcc("ne", "Lr5j_di_dclp"),
    jmp("Lr5j_db_next"),
    label("Lr5j_di_full"),
    movRm(0n, 4n, 568n),
    cmpRi(0n, -1024n),
    jcc("l", "Lr5j_dec_rb"),
    cmpRi(0n, 1023n),
    jcc("g", "Lr5j_dec_rb")
  );
  const a3 = xaR5xIdct2dInreg(xaAsm(a2, movRm(7n, 4n, 528n), movRm(6n, 4n, 536n)), 576n, 7n, 6n);
  const a5 = xaAsm(
    a3,
    label("Lr5j_db_next"),
    movRm(7n, 4n, 440n),
    addRi(7n, 1n),
    movMr(4n, 440n, 7n),
    cmpRi(7n, 6n),
    jcc("b", "Lr5j_db_lp"),
    movRm(0n, 4n, 432n),
    addRi(0n, 1n),
    movMr(4n, 432n, 0n),
    jmp("Lr5j_dm_lp"),
    label("Lr5j_dec_rb"),
    movRm(3n, 4n, 448n),
    movRm(12n, 4n, 456n),
    movRm(13n, 4n, 464n),
    movRm(0n, 4n, 472n),
    movMr(4n, 496n, 0n),
    movRm(0n, 4n, 480n),
    movMr(4n, 504n, 0n),
    movRm(0n, 4n, 488n),
    movMr(4n, 512n, 0n),
    movRi(7n, 1n),
    jmp("Lr5j_dec_fin"),
    label("Lr5j_dec_ok"),
    xorRr(7n, 7n),
    label("Lr5j_dec_fin"),
    cmpRi(13n, 0n),
    jcc("ne", "Lr5j_ou_sh"),
    xorRr(12n, 12n),
    jmp("Lr5j_ou_dn"),
    label("Lr5j_ou_sh"),
    movRi(1n, 64n),
    subRr(1n, 13n),
    shrRcl(12n),
    label("Lr5j_ou_dn"),
    movRm(8n, 4n, 416n),
    movRm(2n, 4n, 392n),
    subRr(3n, 2n),
    movMr(8n, 0n, 3n),
    movMr(8n, 8n, 12n),
    movMr(8n, 16n, 13n),
    movRm(0n, 4n, 496n),
    movMr(8n, 24n, 0n),
    movRm(0n, 4n, 504n),
    movMr(8n, 32n, 0n),
    movRm(0n, 4n, 512n),
    movMr(8n, 40n, 0n),
    movRm(0n, 4n, 432n),
    movMr(8n, 48n, 0n),
    movMr(8n, 56n, 7n),
    vzeroupper(),
    addRi(4n, 640n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    jmp(29n)
  );
  return a5;
}

/**
 * Emit 15-diagonal pure-VEX in-register 8x8 i16 INVERSE Zigzag: loads dq_zz[0..63] from [rsp+base .. base+127]
 * (requires 16B readable padding before base and after base+127) -> natural 8x8 rows in xmm0..xmm7!
 * Zero scalar scatter loop, zero [rsp+0..127] writes, zero store-forwarding stall!
 */
// local
function xaR5xIzz16Load(acc: unknown, base: unknown, revOff: unknown): unknown {
  const a0 = xaR5xVex(xaR5xVmem(xaR5xVmem(acc, 1n, 0n, 2n, 111n, 0n, 4n, base), 1n, 0n, 2n, 111n, 8n, 4n, (base + 70n)), 3n, 0n, 0n, 0n, 15n, 0n, 8n, 2n);
  const a1 = xaR5xVex(xaR5xVmem(xaR5xVmem(a0, 1n, 0n, 2n, 111n, 1n, 4n, (base + 86n)), 1n, 0n, 2n, 111n, 8n, 4n, (base - 10n)), 3n, 0n, 0n, 1n, 15n, 1n, 8n, 12n);
  const a2 = xaR5xVex(xaR5xVmem(xaR5xVmem(a1, 1n, 0n, 2n, 111n, 2n, 4n, (base + 6n)), 1n, 0n, 2n, 111n, 8n, 4n, (base + 92n)), 3n, 0n, 0n, 2n, 15n, 2n, 8n, 6n);
  const a3 = xaR5xVex(xaR5xVmem(xaR5xVmem(a2, 1n, 0n, 2n, 111n, 3n, 4n, (base + 108n)), 1n, 0n, 2n, 111n, 8n, 4n, (base + 4n)), 3n, 0n, 0n, 3n, 15n, 3n, 8n, 8n);
  const a4 = xaR5xVex(xaR5xVmem(xaR5xVmem(a3, 1n, 0n, 2n, 111n, 4n, 4n, (base + 20n)), 1n, 0n, 2n, 111n, 8n, 4n, (base + 106n)), 3n, 0n, 0n, 4n, 15n, 4n, 8n, 10n);
  const a5 = xaR5xVex(xaR5xVmem(xaR5xVmem(a4, 1n, 0n, 2n, 111n, 5n, 4n, (base + 122n)), 1n, 0n, 2n, 111n, 8n, 4n, (base + 26n)), 3n, 0n, 0n, 5n, 15n, 5n, 8n, 4n);
  const a6 = xaR5xVmem(xaR5xVex(xaR5xVmem(xaR5xVmem(a5, 1n, 0n, 2n, 111n, 6n, 4n, (base + 42n)), 1n, 0n, 2n, 111n, 8n, 4n, (base + 112n)), 3n, 0n, 0n, 6n, 15n, 6n, 8n, 14n), 1n, 0n, 2n, 111n, 7n, 4n, (base + 56n));
  const a7 = xaR5xTr8x8Reg(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVmem(a6, 1n, 0n, 2n, 111n, 15n, 4n, revOff), 2n, 0n, 0n, 0n, 0n, 0n, 15n, -1n), 2n, 0n, 0n, 2n, 0n, 2n, 15n, -1n), 2n, 0n, 0n, 4n, 0n, 4n, 15n, -1n), 2n, 0n, 0n, 6n, 0n, 6n, 15n, -1n));
  return xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a7, 3n, 0n, 0n, 2n, 15n, 1n, 2n, 2n), 3n, 0n, 0n, 4n, 15n, 2n, 4n, 4n), 3n, 0n, 0n, 6n, 15n, 3n, 6n, 6n), 3n, 0n, 0n, 8n, 15n, 4n, 8n, 8n), 3n, 0n, 0n, 9n, 15n, 5n, 9n, 10n), 3n, 0n, 0n, 10n, 15n, 6n, 10n, 12n), 3n, 0n, 0n, 11n, 15n, 7n, 11n, 14n);
}

/**
 * Emit flt 15 bpp=8 (Batched Progressive Strip Dequant + 15-diag In-Reg Inverse Zigzag + Pure-VEX AVX2 IDCT).
 * Entry: r11=bw, rsi=dp(strip u8), rdx=rp(coef u8 at by0), rcx=pp(qzz: [0..127]=s16 q[64], [128..191]=u8 zz[64]), r8=nblk_rows.
 */
// local
function xaR5xJpegProgIdctOnto(acc: unknown): unknown {
  const a0 = xaR5xSt32s(xaAsm(
    acc,
    label("Lr5j_prog_idct"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 640n),
    movMr(4n, 384n, 6n),
    movMr(4n, 392n, 2n),
    movRr(15n, 1n),
    movMr(4n, 400n, 11n),
    movMr(4n, 408n, 8n),
    shlRi(11n, 3n),
    movMr(4n, 416n, 11n)
  ), 0n, 544n, [
    218894094n,
    151522058n,
    84150022n,
    16777986n,
    0n,
    0n,
    0n,
    0n,
    xaR5xP16(8192n, 8192n),
    xaR5xP16(8192n, -8192n),
    xaR5xP16(4433n, -10704n),
    xaR5xP16(10703n, 4433n),
    xaR5xP16(-11363n, 9633n),
    xaR5xP16(-6436n, 2260n),
    xaR5xP16(9633n, 2261n),
    xaR5xP16(-11362n, 6437n),
    xaR5xP16(-6436n, -11362n),
    xaR5xP16(-2259n, 9633n),
    xaR5xP16(2260n, 6437n),
    xaR5xP16(9633n, 11363n),
    1024n,
    131072n
  ]);
  const a1 = xaAsm(
    a0,
    xorRr(12n, 12n),
    label("Lr5jpi_by"),
    movRm(0n, 4n, 408n),
    cmpRr(12n, 0n),
    jcc("ae", "Lr5jpi_done"),
    xorRr(13n, 13n),
    label("Lr5jpi_bx"),
    movRm(0n, 4n, 400n),
    cmpRr(13n, 0n),
    jcc("ae", "Lr5jpi_by_nx"),
    movRr(3n, 12n),
    imulRr(3n, 0n),
    addRr(3n, 13n),
    shlRi(3n, 7n),
    movRm(6n, 4n, 392n),
    addRr(3n, 6n),
    movRr(14n, 12n),
    shlRi(14n, 3n),
    movRm(6n, 4n, 416n),
    imulRr(14n, 6n),
    movRr(6n, 13n),
    shlRi(6n, 3n),
    addRr(14n, 6n),
    movRm(6n, 4n, 384n),
    addRr(14n, 6n),
    vmovdquYm(0n, 3n, 0n),
    vmovdquYm(1n, 3n, 32n),
    vmovdquYm(2n, 3n, 64n),
    vmovdquYm(3n, 3n, 96n)
  );
  const a2 = xaAsm(
    xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a1, 1n, 0n, 1n, 1n, 235n, 4n, 2n, -1n), 1n, 0n, 1n, 4n, 235n, 4n, 3n, -1n), 1n, 0n, 1n, 5n, 239n, 5n, 5n, -1n), 1n, 0n, 1n, 4n, 117n, 4n, 5n, -1n), 1n, 0n, 1n, 0n, 215n, 0n, 4n, -1n), 1n, 0n, 1n, 0n, 117n, 6n, 5n, -1n),
    movsxRr(32n, 0n, 0n),
    cmpRi(0n, -1n),
    jcc("ne", "Lr5jpi_full")
  );
  const a3 = xaAsm(
    xaR5xVex(a2, 1n, 0n, 1n, 0n, 215n, 0n, 6n, -1n),
    orRi(0n, 3n),
    movsxRr(32n, 0n, 0n),
    cmpRi(0n, -1n),
    jcc("ne", "Lr5jpi_full"),
    movRr(11n, 3n)
  );
  const a4 = xaAsm(xaR5xRaw(a3, [73n, 15n, 191n, 3n]), movRr(11n, 15n));
  const a5 = xaAsm(
    xaR5xRaw(a4, [73n, 15n, 191n, 19n]),
    imulRr(0n, 2n),
    addRi(0n, 4n),
    sarRi(0n, 3n),
    addRi(0n, 128n),
    xorRr(2n, 2n),
    cmpRi(0n, 0n),
    cmovcc("l", 0n, 2n),
    movRi(2n, 255n),
    cmpRi(0n, 255n),
    cmovcc("g", 0n, 2n),
    movRr(1n, 0n),
    shlRi(1n, 8n),
    orRr(0n, 1n),
    movRr(1n, 0n),
    shlRi(1n, 16n),
    orRr(0n, 1n),
    movRr(1n, 0n),
    shlRi(1n, 32n),
    orRr(0n, 1n),
    movRm(6n, 4n, 416n),
    movRi(9n, 8n),
    label("Lr5jpi_dclp"),
    movMr(14n, 0n, 0n),
    addRr(14n, 6n),
    subRi(9n, 1n),
    jcc("ne", "Lr5jpi_dclp"),
    jmp("Lr5jpi_bx_nx"),
    label("Lr5jpi_full"),
    vmovdquYm(4n, 15n, 0n),
    vmovdquYm(5n, 15n, 32n),
    vmovdquYm(6n, 15n, 64n),
    vmovdquYm(7n, 15n, 96n)
  );
  const a6 = xaAsm(
    xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a5, 1n, 0n, 1n, 0n, 213n, 0n, 4n, -1n), 1n, 0n, 1n, 1n, 213n, 1n, 5n, -1n), 1n, 0n, 1n, 2n, 213n, 2n, 6n, -1n), 1n, 0n, 1n, 3n, 213n, 3n, 7n, -1n),
    vmovdquMy(4n, 128n, 0n),
    vmovdquMy(4n, 160n, 1n),
    vmovdquMy(4n, 192n, 2n),
    vmovdquMy(4n, 224n, 3n)
  );
  const a14 = xaAsm(
    xaR5xIdct2dInregRegs(xaAsm(xaR5xIzz16Load(a6, 128n, 544n), movRm(6n, 4n, 416n)), 576n, 14n, 6n),
    label("Lr5jpi_bx_nx"),
    addRi(13n, 1n),
    jmp("Lr5jpi_bx"),
    label("Lr5jpi_by_nx"),
    addRi(12n, 1n),
    jmp("Lr5jpi_by"),
    label("Lr5jpi_done"),
    vzeroupper(),
    addRi(4n, 640n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    jmp(29n)
  );
  return a14;
}

/** Emit `rt_r5_png_unfilter_hw(rdi=fbm, rsi=dp, rdx=rp, rcx=pp, r8=rb) -> rax=done`. */
// local
function xaR5xPngUnfilterIr(): unknown {
  const a0 = xaAsm(
    null,
    label("rt_r5_png_unfilter_hw"),
    movRr(11n, 7n),
    shrRi(11n, 8n),
    movRr(9n, 7n),
    shrRi(9n, 4n),
    andRi(9n, 15n),
    andRi(7n, 15n),
    cmpRi(7n, 13n),
    jcc("e", "Lr5p_inf"),
    cmpRi(7n, 14n),
    jcc("e", "Lr5j_emit"),
    cmpRi(7n, 15n),
    jcc("ne", "Lr5p_nf15"),
    cmpRi(9n, 3n),
    jcc("e", "Lr5w_vp8l_dec"),
    cmpRi(9n, 6n),
    jcc("e", "Lr5j_prog_ac"),
    cmpRi(9n, 7n),
    jcc("e", "Lr5j_prog_ac"),
    cmpRi(9n, 8n),
    jcc("e", "Lr5j_prog_idct"),
    cmpRi(9n, 9n),
    jcc("e", "Lr5j_prog_dc"),
    cmpRi(9n, 10n),
    jcc("e", "Lr5j_prog_safe"),
    cmpRi(9n, 2n),
    jcc("e", "Lr5j_dec_row"),
    jmp("Lr5j_enc_row"),
    label("Lr5p_nf15"),
    cmpRi(7n, 7n),
    jcc("e", "Lr5p_pal8_rgb"),
    cmpRi(7n, 8n),
    jcc("e", "Lr5p_pal8_rgba"),
    cmpRi(7n, 9n),
    jcc("e", "Lr5c_ycc"),
    cmpRi(7n, 10n),
    jcc("e", "Lr5c_ycc"),
    cmpRi(7n, 11n),
    jcc("e", "Lr5c_rgb420"),
    cmpRi(7n, 12n),
    jcc("e", "Lr5p_i32u8"),
    cmpRi(7n, 2n),
    jcc("e", 1n),
    cmpRi(9n, 1n),
    jcc("e", 22n),
    cmpRi(8n, 4n),
    jcc("b", 28n),
    cmpRi(9n, 2n),
    jcc("e", 21n),
    cmpRi(9n, 3n),
    jcc("e", 21n),
    cmpRi(9n, 4n),
    jcc("ne", 28n),
    label(21n),
    cmpRi(7n, 1n),
    jcc("e", 16n),
    cmpRi(7n, 6n),
    jcc("e", 16n),
    cmpRi(9n, 4n),
    jcc("e", 19n),
    movRr(0n, 11n),
    andRi(0n, 16n),
    cmpRi(0n, 0n),
    jcc("e", 28n),
    label(19n),
    cmpRi(7n, 4n),
    jcc("e", 17n),
    cmpRi(7n, 3n),
    jcc("e", 9n),
    cmpRi(7n, 5n),
    jcc("e", 13n),
    jmp(28n),
    label(16n),
    cmpRi(9n, 2n),
    jcc("e", 25n),
    cmpRi(9n, 4n),
    jcc("e", 7n),
    movRr(0n, 11n),
    andRi(0n, 16n),
    cmpRi(0n, 0n),
    jcc("e", 28n),
    jmp(5n)
  );
  const a1 = xaR5xJpegProgSafeOnto(xaR5xJpegProgIdctOnto(xaR5xJpegProgDcOnto(xaR5xJpegProgAcOnto(xaR5xVp8lDecOnto(xaR5xJpegDecRowOnto(xaR5xJpegEncRowOnto(xaR5xJpegEmitOnto(xaR5xInflateOnto(xaR5xColorRgb420Onto(xaR5xColorYccOnto(xaR5xPngExtOnto(xaR5xPngBpp12Onto(xaR5xPngPaethOnto(xaR5xPngSubAvgOnto(xaR5xPngUpOnto(a0))))))))))))))));
  return reverse(xaAsm(a1, label(28n), xorRr(0n, 0n), label(29n), ret()));
}

/** Emit VP8L op 0 (SubtractGreen): AVX2 8px/iter (label 2) or SSSE3 4px/iter (label 3). */
// local
function xaR5xVp8lGreenOnto(acc: unknown): unknown {
  const a0 = xaR5xLd128(xaAsm(acc, label(1n)), 2n, 0n, 0n, [2147581953n, 2147844101n, 2148106249n, 2148368397n]);
  const a1 = xaAsm(
    a0,
    cmpRi(8n, 2n),
    jcc("ne", 3n),
    cmpRi(1n, 8n),
    jcc("b", 3n),
    movRr(9n, 1n),
    andRi(9n, -8n),
    movRr(0n, 9n)
  );
  const a2 = xaAsm(xaR5xVex(a1, 3n, 0n, 1n, 2n, 56n, 2n, 2n, 1n), label(2n), vmovdquYm(0n, 6n, 0n));
  const a3 = xaR5xVex(xaR5xVex(a2, 2n, 0n, 1n, 0n, 0n, 1n, 2n, -1n), 1n, 0n, 1n, 0n, 252n, 0n, 1n, -1n);
  const a4 = xaAsm(
    a3,
    vmovdquMy(6n, 0n, 0n),
    addRi(6n, 32n),
    subRi(9n, 8n),
    jcc("ne", 2n),
    vzeroupper(),
    jmp(29n),
    label(3n),
    cmpRi(1n, 4n),
    jcc("b", 28n),
    movRr(9n, 1n),
    andRi(9n, -4n),
    movRr(0n, 9n),
    label(4n),
    movdquXm(0n, 6n, 0n),
    movdqaXx(1n, 0n)
  );
  const a5 = xaR5xSse2(xaR5xSse38(a4, 0n, 1n, 2n), 252n, 0n, 1n);
  return xaAsm(a5, movdquMx(6n, 0n, 0n), addRi(6n, 16n), subRi(9n, 4n), jcc("ne", 4n), jmp(29n));
}

/** Emit VP8L parallel vector ops {2, 3, 4} (direct paddb) and {8, 9} (floor avg + paddb) at 4px/iter SSE2. */
// local
function xaR5xVp8lVecOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label(5n),
    cmpRi(1n, 4n),
    jcc("b", 28n),
    movRr(9n, 1n),
    andRi(9n, -4n),
    movRr(0n, 9n),
    label(6n),
    movdquXm(0n, 6n, 0n),
    movdquXm(1n, 2n, 0n)
  );
  const a1 = xaAsm(
    xaR5xSse2(a0, 252n, 0n, 1n),
    movdquMx(6n, 0n, 0n),
    addRi(6n, 16n),
    addRi(2n, 16n),
    subRi(9n, 4n),
    jcc("ne", 6n),
    jmp(29n)
  );
  const a2 = xaR5xSplat32(xaAsm(a1, label(7n), cmpRi(1n, 4n), jcc("b", 28n), movRr(9n, 1n), andRi(9n, -4n), movRr(0n, 9n)), 3n, 10n, 16843009n);
  const a3 = xaAsm(a2, label(8n), movdquXm(0n, 2n, 0n), movdquXm(1n, 2n, 4n), movdqaXx(2n, 0n));
  const a4 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a3, 224n, 2n, 1n), 239n, 0n, 1n), 219n, 0n, 3n), 248n, 2n, 0n);
  const a5 = xaR5xSse2(xaAsm(a4, movdquXm(4n, 6n, 0n)), 252n, 4n, 2n);
  return xaAsm(
    a5,
    movdquMx(6n, 0n, 4n),
    addRi(6n, 16n),
    addRi(2n, 16n),
    subRi(9n, 4n),
    jcc("ne", 8n),
    jmp(29n)
  );
}

/** Emit VP8L serial Mode 11 (Select, psadbw + cmovge, ties -> T), Mode 1 (L), and Mode 7 (avg(L, T)). */
// local
function xaR5xVp8lSerialOnto(acc: unknown): unknown {
  const a0 = xaR5xMovdXm(xaAsm(acc, label(11n), movRr(0n, 1n)), 0n, 6n, -4n);
  const a1 = xaR5xMovdXm(xaR5xMovdXm(xaR5xMovdXm(xaAsm(a0, label(12n)), 1n, 2n, 0n), 2n, 2n, 4n), 3n, 6n, 0n);
  const a2 = xaR5xSse2(xaAsm(xaR5xSse2(xaAsm(a1, movdqaXx(4n, 2n)), 246n, 4n, 1n), movdqaXx(5n, 0n)), 246n, 5n, 1n);
  const a3 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a2, 126n, 4n, 9n), 126n, 5n, 10n), 126n, 0n, 11n), 126n, 2n, 8n);
  const a4 = xaR5xSse2(xaR5xSse2(xaAsm(a3, cmpRr(9n, 10n), cmovcc("ge", 11n, 8n)), 110n, 0n, 11n), 252n, 0n, 3n);
  const a5 = xaAsm(
    xaR5xMovdMx(a4, 6n, 0n, 0n),
    addRi(6n, 4n),
    addRi(2n, 4n),
    subRi(1n, 1n),
    jcc("ne", 12n),
    jmp(29n)
  );
  const a6 = xaR5xMovdXm(xaAsm(a5, label(13n), movRr(0n, 1n)), 0n, 6n, -4n);
  const a7 = xaR5xMovdMx(xaR5xSse2(xaR5xMovdXm(xaAsm(a6, label(14n)), 1n, 6n, 0n), 252n, 0n, 1n), 6n, 0n, 0n);
  const a8 = xaAsm(a7, addRi(6n, 4n), subRi(1n, 1n), jcc("ne", 14n), jmp(29n));
  const a9 = xaR5xMovdXm(xaR5xSplat32(xaAsm(a8, label(15n), movRr(0n, 1n)), 3n, 9n, 16843009n), 0n, 6n, -4n);
  const a10 = xaR5xMovdXm(xaR5xMovdXm(xaAsm(a9, label(16n)), 1n, 2n, 4n), 4n, 6n, 0n);
  const a11 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a10, movdqaXx(2n, 0n)), 224n, 2n, 1n), 239n, 0n, 1n), 219n, 0n, 3n), 248n, 2n, 0n);
  const a12 = xaR5xMovdMx(xaR5xSse2(xaAsm(a11, movdqaXx(0n, 2n)), 252n, 0n, 4n), 6n, 0n, 0n);
  return xaAsm(a12, addRi(6n, 4n), addRi(2n, 4n), subRi(1n, 1n), jcc("ne", 16n), jmp(29n));
}

/** Emit VP8L remaining serial modes 5, 6, 10 (exact floor ~pavgb(~a,~b)) and 12, 13 (exact ClampAddSubtract Full/Half). */
// local
function xaR5xVp8lExtOnto(acc: unknown): unknown {
  const a0 = xaR5xMovdXm(xaR5xSse2(xaAsm(acc, label(9n), movRr(0n, 1n)), 116n, 7n, 7n), 0n, 6n, -4n);
  const a1 = xaR5xMovdXm(xaR5xMovdXm(xaR5xMovdXm(xaAsm(a0, label(10n)), 1n, 2n, 8n), 2n, 2n, 4n), 3n, 6n, 0n);
  const a2 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a1, 239n, 0n, 7n), 239n, 1n, 7n), 239n, 2n, 7n), 224n, 0n, 1n), 224n, 0n, 2n), 239n, 0n, 7n), 252n, 0n, 3n);
  const a3 = xaAsm(
    xaR5xMovdMx(a2, 6n, 0n, 0n),
    addRi(6n, 4n),
    addRi(2n, 4n),
    subRi(1n, 1n),
    jcc("ne", 10n),
    jmp(29n)
  );
  const a4 = xaR5xMovdXm(xaR5xSse2(xaAsm(a3, label(17n), movRr(0n, 1n)), 116n, 7n, 7n), 0n, 6n, -4n);
  const a5 = xaR5xMovdXm(xaR5xMovdXm(xaAsm(a4, label(18n)), 1n, 2n, 0n), 3n, 6n, 0n);
  const a6 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a5, 239n, 0n, 7n), 239n, 1n, 7n), 224n, 0n, 1n), 239n, 0n, 7n), 252n, 0n, 3n);
  const a7 = xaAsm(
    xaR5xMovdMx(a6, 6n, 0n, 0n),
    addRi(6n, 4n),
    addRi(2n, 4n),
    subRi(1n, 1n),
    jcc("ne", 18n),
    jmp(29n)
  );
  const a8 = xaR5xMovdXm(xaR5xSse2(xaAsm(a7, label(19n), movRr(0n, 1n)), 116n, 7n, 7n), 0n, 6n, -4n);
  const a9 = xaR5xMovdXm(xaR5xMovdXm(xaR5xMovdXm(xaR5xMovdXm(xaAsm(a8, label(23n)), 1n, 2n, 0n), 2n, 2n, 4n), 4n, 2n, 8n), 3n, 6n, 0n);
  const a10 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a9, 239n, 0n, 7n), 239n, 1n, 7n), 239n, 2n, 7n), 239n, 4n, 7n), 224n, 0n, 1n), 224n, 2n, 4n), 224n, 0n, 2n), 239n, 0n, 7n), 252n, 0n, 3n);
  const a11 = xaAsm(
    xaR5xMovdMx(a10, 6n, 0n, 0n),
    addRi(6n, 4n),
    addRi(2n, 4n),
    subRi(1n, 1n),
    jcc("ne", 23n),
    jmp(29n)
  );
  const a12 = xaR5xMovdXm(xaAsm(a11, label(24n), movRr(0n, 1n), pxorXx(7n, 7n)), 0n, 6n, -4n);
  const a13 = xaR5xMovdXm(xaR5xMovdXm(xaR5xMovdXm(xaAsm(a12, label(25n)), 1n, 2n, 0n), 2n, 2n, 4n), 3n, 6n, 0n);
  const a14 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a13, 96n, 0n, 7n), 96n, 1n, 7n), 96n, 2n, 7n), 253n, 0n, 2n), 249n, 0n, 1n), 103n, 0n, 0n), 252n, 0n, 3n);
  const a15 = xaAsm(
    xaR5xMovdMx(a14, 6n, 0n, 0n),
    addRi(6n, 4n),
    addRi(2n, 4n),
    subRi(1n, 1n),
    jcc("ne", 25n),
    jmp(29n)
  );
  const a16 = xaR5xMovdXm(xaAsm(a15, label(26n), movRr(0n, 1n), pxorXx(7n, 7n)), 0n, 6n, -4n);
  const a17 = xaR5xMovdXm(xaR5xMovdXm(xaR5xMovdXm(xaAsm(a16, label(27n)), 1n, 2n, 0n), 2n, 2n, 4n), 3n, 6n, 0n);
  const a18 = xaR5xSseImm(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a17, 96n, 0n, 7n), 96n, 1n, 7n), 96n, 2n, 7n), 253n, 0n, 2n), 113n, 2n, 0n, 1n);
  const a19 = xaR5xSseImm(xaAsm(xaR5xSse2(xaAsm(a18, movdqaXx(4n, 0n)), 249n, 4n, 1n), movdqaXx(5n, 4n)), 113n, 2n, 5n, 15n);
  const a20 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaR5xSse2(a19, 253n, 4n, 5n), 113n, 4n, 4n, 1n), 253n, 0n, 4n), 103n, 0n, 0n), 252n, 0n, 3n);
  return xaAsm(
    xaR5xMovdMx(a20, 6n, 0n, 0n),
    addRi(6n, 4n),
    addRi(2n, 4n),
    subRi(1n, 1n),
    jcc("ne", 27n),
    jmp(29n)
  );
}

/** Splat signed byte [rdx + disp] into even 16-bit lanes of xmm (odd 16-bit lanes = 0). */
// local
function xaR5xSplatS8e(acc: unknown, xmm: unknown, disp: unknown): unknown {
  return xaAsm(
    xaR5xSse2(xaAsm(acc, movzxRm8(0n, 2n, disp), shlRi(0n, 56n), sarRi(0n, 56n), andRi(0n, 65535n)), 110n, xmm, 0n),
    pshufdXxi(xmm, xmm, 0n)
  );
}

/** Emit VP8L op 14 (Cross-Color Transform): AVX2 8px/iter or SSE2 4px/iter on LE 0xAARRGGBB i32-vec. */
// local
function xaR5xVp8lCcOnto(acc: unknown): unknown {
  const a0 = xaR5xSplat32(xaR5xSplat32(xaR5xSplatS8e(xaR5xSplatS8e(xaR5xSplatS8e(xaAsm(acc, label("Lr5v_cc"), cmpRi(1n, 4n), jcc("b", 28n)), 3n, 0n), 4n, 1n), 5n, 2n), 6n, 0n, 16711680n), 7n, 0n, 255n);
  const a1 = xaAsm(
    a0,
    cmpRi(8n, 2n),
    jcc("ne", "Lr5v_cc_sse"),
    cmpRi(1n, 8n),
    jcc("b", "Lr5v_cc_sse"),
    movRr(9n, 1n),
    andRi(9n, -8n),
    movRr(0n, 9n)
  );
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a1, 3n, 0n, 1n, 3n, 56n, 3n, 3n, 1n), 3n, 0n, 1n, 4n, 56n, 4n, 4n, 1n), 3n, 0n, 1n, 5n, 56n, 5n, 5n, 1n), 3n, 0n, 1n, 6n, 56n, 6n, 6n, 1n), 3n, 0n, 1n, 7n, 56n, 7n, 7n, 1n);
  const a3 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaAsm(a2, label("Lr5v_cc_avx"), vmovdquYm(0n, 6n, 0n)), 1n, 0n, 1n, 1n, 113n, 4n, 0n, 8n), 1n, 0n, 1n, 1n, 213n, 2n, 3n, -1n), 1n, 0n, 1n, 2n, 113n, 4n, 2n, 5n), 1n, 0n, 1n, 2n, 114n, 6n, 2n, 16n), 1n, 0n, 1n, 2n, 219n, 2n, 6n, -1n), 1n, 0n, 1n, 0n, 252n, 0n, 2n, -1n);
  const a4 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a3, 1n, 0n, 1n, 1n, 213n, 1n, 4n, -1n), 1n, 0n, 1n, 1n, 113n, 4n, 1n, 5n), 1n, 0n, 1n, 2n, 113n, 6n, 0n, 8n), 1n, 0n, 1n, 2n, 113n, 4n, 2n, 8n), 1n, 0n, 1n, 2n, 114n, 2n, 2n, 16n), 1n, 0n, 1n, 2n, 213n, 2n, 5n, -1n), 1n, 0n, 1n, 2n, 113n, 4n, 2n, 5n), 1n, 0n, 1n, 1n, 253n, 1n, 2n, -1n), 1n, 0n, 1n, 1n, 219n, 1n, 7n, -1n), 1n, 0n, 1n, 0n, 252n, 0n, 1n, -1n);
  const a5 = xaAsm(
    a4,
    vmovdquMy(6n, 0n, 0n),
    addRi(6n, 32n),
    subRi(9n, 8n),
    jcc("ne", "Lr5v_cc_avx"),
    vzeroupper(),
    jmp(29n),
    label("Lr5v_cc_sse"),
    movRr(9n, 1n),
    andRi(9n, -4n),
    movRr(0n, 9n),
    label("Lr5v_cc_slp"),
    movdquXm(0n, 6n, 0n),
    movdqaXx(1n, 0n)
  );
  const a6 = xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaR5xSseImm(xaR5xSse2(xaAsm(xaR5xSseImm(a5, 113n, 4n, 1n, 8n), movdqaXx(2n, 1n)), 213n, 2n, 3n), 113n, 4n, 2n, 5n), 114n, 6n, 2n, 16n), 219n, 2n, 6n), 252n, 0n, 2n);
  const a7 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaR5xSse2(xaR5xSseImm(xaR5xSseImm(xaR5xSseImm(xaAsm(xaR5xSseImm(xaR5xSse2(a6, 213n, 1n, 4n), 113n, 4n, 1n, 5n), movdqaXx(2n, 0n)), 113n, 6n, 2n, 8n), 113n, 4n, 2n, 8n), 114n, 2n, 2n, 16n), 213n, 2n, 5n), 113n, 4n, 2n, 5n), 253n, 1n, 2n), 219n, 1n, 7n), 252n, 0n, 1n);
  return xaAsm(a7, movdquMx(6n, 0n, 0n), addRi(6n, 16n), subRi(9n, 4n), jcc("ne", "Lr5v_cc_slp"), jmp(29n));
}

/** Emit `rt_r5_vp8l_xform_hw(rdi=opm, rsi=dp, rdx=pp, rcx=px) -> rax=done`. */
// local
function xaR5xVp8lXformIr(): unknown {
  const a0 = xaAsm(
    null,
    label("rt_r5_vp8l_xform_hw"),
    subRi(4n, 24n),
    movRr(8n, 7n),
    shrRi(8n, 8n),
    andRi(7n, 255n),
    cmpRi(7n, 0n),
    jcc("e", 1n),
    cmpRi(7n, 14n),
    jcc("e", "Lr5v_cc"),
    cmpRi(7n, 11n),
    jcc("e", 11n),
    cmpRi(7n, 1n),
    jcc("e", 13n),
    cmpRi(7n, 7n),
    jcc("e", 15n),
    cmpRi(7n, 5n),
    jcc("e", 9n),
    cmpRi(7n, 6n),
    jcc("e", 17n),
    cmpRi(7n, 10n),
    jcc("e", 19n),
    cmpRi(7n, 12n),
    jcc("e", 24n),
    cmpRi(7n, 13n),
    jcc("e", 26n),
    cmpRi(7n, 2n),
    jcc("e", 20n),
    cmpRi(7n, 3n),
    jcc("e", 21n),
    cmpRi(7n, 4n),
    jcc("e", 5n),
    cmpRi(7n, 8n),
    jcc("e", 7n),
    cmpRi(7n, 9n),
    jcc("e", 22n),
    jmp(28n),
    label(20n),
    addRi(2n, 4n),
    jmp(5n),
    label(21n),
    addRi(2n, 8n),
    jmp(5n),
    label(22n),
    addRi(2n, 4n),
    jmp(7n)
  );
  const a1 = xaR5xVp8lCcOnto(xaR5xVp8lExtOnto(xaR5xVp8lSerialOnto(xaR5xVp8lVecOnto(xaR5xVp8lGreenOnto(a0)))));
  return reverse(xaAsm(a1, label(28n), xorRr(0n, 0n), label(29n), addRi(4n, 24n), ret()));
}

/**
 * Transpose 8x8 i16 in memory [rsp + src_off .. +127] into [rsp + dst_off .. +127] (clobbers xmm0..xmm15).
 * Loads rows 0..7 -> xmm0..7, runs 3-stage punpck{l,h}{wd,dq,qdq}, stores cols 0..7.
 */
// local
function xaR5xTr8x8I16(acc: unknown, srcOff: unknown, dstOff: unknown): unknown {
  const a0 = xaAsm(
    acc,
    movdquXm(0n, 4n, srcOff),
    movdquXm(1n, 4n, (srcOff + 16n)),
    movdquXm(2n, 4n, (srcOff + 32n)),
    movdquXm(3n, 4n, (srcOff + 48n)),
    movdquXm(4n, 4n, (srcOff + 64n)),
    movdquXm(5n, 4n, (srcOff + 80n)),
    movdquXm(6n, 4n, (srcOff + 96n)),
    movdquXm(7n, 4n, (srcOff + 112n)),
    movdqaXx(8n, 0n),
    movdqaXx(9n, 2n),
    movdqaXx(10n, 4n),
    movdqaXx(11n, 6n)
  );
  const a1 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a0, 97n, 0n, 1n), 105n, 8n, 1n), 97n, 2n, 3n), 105n, 9n, 3n), 97n, 4n, 5n), 105n, 10n, 5n), 97n, 6n, 7n), 105n, 11n, 7n);
  const a2 = xaAsm(
    a1,
    movdqaXx(1n, 0n),
    movdqaXx(3n, 0n),
    movdqaXx(5n, 8n),
    movdqaXx(7n, 8n),
    movdqaXx(12n, 4n),
    movdqaXx(13n, 4n),
    movdqaXx(14n, 10n),
    movdqaXx(15n, 10n)
  );
  const a3 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a2, 98n, 1n, 2n), 106n, 3n, 2n), 98n, 5n, 9n), 106n, 7n, 9n), 98n, 12n, 6n), 106n, 13n, 6n), 98n, 14n, 11n), 106n, 15n, 11n);
  const a4 = xaAsm(
    a3,
    movdqaXx(0n, 1n),
    movdqaXx(2n, 1n),
    movdqaXx(4n, 3n),
    movdqaXx(6n, 3n),
    movdqaXx(8n, 5n),
    movdqaXx(9n, 5n),
    movdqaXx(10n, 7n),
    movdqaXx(11n, 7n)
  );
  const a5 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a4, 108n, 0n, 12n), 109n, 2n, 12n), 108n, 4n, 13n), 109n, 6n, 13n), 108n, 8n, 14n), 109n, 9n, 14n), 108n, 10n, 15n), 109n, 11n, 15n);
  return xaAsm(
    a5,
    movdquMx(4n, dstOff, 0n),
    movdquMx(4n, (dstOff + 16n), 2n),
    movdquMx(4n, (dstOff + 32n), 4n),
    movdquMx(4n, (dstOff + 48n), 6n),
    movdquMx(4n, (dstOff + 64n), 8n),
    movdquMx(4n, (dstOff + 80n), 9n),
    movdquMx(4n, (dstOff + 96n), 10n),
    movdquMx(4n, (dstOff + 112n), 11n)
  );
}

/** Pack two signed 16-bit constants (a, b) into one 32-bit word for pmaddwd splat. */
// local
function xaR5xP16(a: unknown, b: unknown): unknown {
  return (al_mod((a + 65536n), 65536n) + (al_mod((b + 65536n), 65536n) * 65536n));
}

/** Compute one 4-col pmaddwd pair: dst = pmaddwd(pA, splat(cA)) + pmaddwd(pB, splat(cB)) (uses xmm14, xmm15). */
// local
function xaR5xDot4(acc: unknown, dst: unknown, pa: unknown, ca: unknown, pb: unknown, cb: unknown): unknown {
  const a0 = xaR5xSplat32(acc, 14n, 0n, ca);
  const a1 = xaR5xSse2(a0, 245n, 14n, pa);
  const a2 = xaR5xSplat32(a1, 15n, 0n, cb);
  const a3 = xaR5xSse2(a2, 245n, 15n, pb);
  return xaR5xSse2(xaAsm(a3, movdqaXx(dst, 14n)), 254n, dst, 15n);
}

/**
 * Emit one 4-column IDCT 1D core (Pass 1 when pass2-p=nil, Pass 2 when pass2-p=t) on 4 cols (lo or hi).
 * Reads 8 rows from [rsp + in-off + r*16]; writes 8 rows of 4 i32s to [rsp + out-off + r*32 + half*16].
 * ZERO 16-bit pre-adds: every pmaddwd uses raw i16 inputs (provably overflow-free for |c|<=1024 and |w_r|<=30607).
 */
// local
function xaR5xIdct4col(acc: unknown, inOff: unknown, outOff: unknown, hiP: unknown, bias: unknown, shift: unknown): unknown {
  const upk = (al_truthy(hiP) ? 105n : 97n);
  const hoff = (al_truthy(hiP) ? 16n : 0n);
  const a0 = xaAsm(
    acc,
    movdquXm(0n, 4n, inOff),
    movdquXm(4n, 4n, (inOff + 64n)),
    movdquXm(1n, 4n, (inOff + 32n)),
    movdquXm(5n, 4n, (inOff + 96n)),
    movdquXm(2n, 4n, (inOff + 112n)),
    movdquXm(6n, 4n, (inOff + 80n)),
    movdquXm(3n, 4n, (inOff + 48n)),
    movdquXm(7n, 4n, (inOff + 16n))
  );
  const a1 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a0, upk, 0n, 4n), upk, 1n, 5n), upk, 2n, 6n), upk, 3n, 7n);
  const a2 = xaR5xSse2(xaR5xSplat32(a1, 4n, 0n, xaR5xP16(8192n, 8192n)), 245n, 4n, 0n);
  const a3 = xaR5xSse2(xaR5xSplat32(a2, 5n, 0n, xaR5xP16(8192n, -8192n)), 245n, 5n, 0n);
  const a4 = xaR5xSse2(xaR5xSplat32(a3, 6n, 0n, xaR5xP16(4433n, -10704n)), 245n, 6n, 1n);
  const a5 = xaR5xSse2(xaR5xSplat32(a4, 7n, 0n, xaR5xP16(10703n, 4433n)), 245n, 7n, 1n);
  const a6 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a5, movdqaXx(8n, 4n), movdqaXx(9n, 4n), movdqaXx(10n, 5n), movdqaXx(11n, 5n)), 254n, 8n, 7n), 250n, 9n, 7n), 254n, 10n, 6n), 250n, 11n, 6n);
  const a7 = xaR5xDot4(a6, 4n, 2n, xaR5xP16(-11363n, 9633n), 3n, xaR5xP16(-6436n, 2260n));
  const a8 = xaR5xDot4(a7, 5n, 2n, xaR5xP16(9633n, 2261n), 3n, xaR5xP16(-11362n, 6437n));
  const a9 = xaR5xDot4(a8, 6n, 2n, xaR5xP16(-6436n, -11362n), 3n, xaR5xP16(-2259n, 9633n));
  const a10 = xaR5xDot4(a9, 7n, 2n, xaR5xP16(2260n, 6437n), 3n, xaR5xP16(9633n, 11363n));
  const a11 = xaR5xSplat32(a10, 12n, 0n, bias);
  const a12 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a11, 254n, 8n, 12n), 254n, 9n, 12n), 254n, 10n, 12n), 254n, 11n, 12n);
  const a13 = xaAsm(a12, movdqaXx(0n, 8n), movdqaXx(1n, 8n), movdqaXx(2n, 10n), movdqaXx(3n, 10n));
  const a14 = xaR5xSseImm(xaR5xSseImm(xaR5xSseImm(xaR5xSseImm(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a13, 254n, 0n, 7n), 250n, 1n, 7n), 254n, 2n, 6n), 250n, 3n, 6n), 114n, 4n, 0n, shift), 114n, 4n, 1n, shift), 114n, 4n, 2n, shift), 114n, 4n, 3n, shift);
  const a15 = xaAsm(
    a14,
    movdquMx(4n, (outOff + hoff), 0n),
    movdquMx(4n, (outOff + 224n + hoff), 1n),
    movdquMx(4n, (outOff + 32n + hoff), 2n),
    movdquMx(4n, (outOff + 192n + hoff), 3n),
    movdqaXx(0n, 11n),
    movdqaXx(1n, 11n),
    movdqaXx(2n, 9n),
    movdqaXx(3n, 9n)
  );
  const a16 = xaR5xSseImm(xaR5xSseImm(xaR5xSseImm(xaR5xSseImm(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a15, 254n, 0n, 5n), 250n, 1n, 5n), 254n, 2n, 4n), 250n, 3n, 4n), 114n, 4n, 0n, shift), 114n, 4n, 1n, shift), 114n, 4n, 2n, shift), 114n, 4n, 3n, shift);
  return xaAsm(
    a16,
    movdquMx(4n, (outOff + 64n + hoff), 0n),
    movdquMx(4n, (outOff + 160n + hoff), 1n),
    movdquMx(4n, (outOff + 96n + hoff), 2n),
    movdquMx(4n, (outOff + 128n + hoff), 3n)
  );
}

/** Pack 8 rows of 8 i32s at [rsp + src-off] into 8 rows of 8 i16s at [rsp + dst-off] via packssdw. */
// local
function xaR5xPackI32I16(acc: unknown, srcOff: unknown, dstOff: unknown, r: unknown): unknown {
  if ((r >= 8n)) {
    return acc;
  } else {
    const so = (srcOff + (r * 32n));
    const do_ = (dstOff + (r * 16n));
    const a0 = xaAsm(acc, movdquXm(0n, 4n, so), movdquXm(1n, 4n, (so + 16n)));
    return xaR5xPackI32I16(xaAsm(xaR5xSse2(a0, 107n, 0n, 1n), movdquMx(4n, do_, 0n)), srcOff, dstOff, (r + 1n));
  }
}

/** Broadcast 32-bit immediate into all 8 i32 lanes of `ymm` using scratch GPR `tmp`. */
// local
function xaR5xVsplat32(acc: unknown, ymm: unknown, tmp: unknown, imm: unknown): unknown {
  const a0 = xaAsm(acc, movRi(tmp, imm));
  const a1 = xaR5xVex(a0, 1n, 0n, 0n, 0n, 110n, ymm, tmp, -1n);
  return xaR5xVex(a1, 2n, 0n, 1n, 0n, 88n, ymm, ymm, -1n);
}

/** Pack two 8x i16 rows (xmm `a`, xmm `b`) into 8 interleaved (a_k, b_k) pairs in `ymm dst` (clobbers xmm `tmp`). */
// local
function xaR5xVpair8(acc: unknown, dst: unknown, a: unknown, b: unknown, tmp: unknown): unknown {
  const a0 = xaR5xVex(acc, 1n, 0n, 0n, a, 97n, tmp, b, -1n);
  const a1 = xaR5xVex(a0, 1n, 0n, 0n, a, 105n, dst, b, -1n);
  return xaR5xVex(a1, 3n, 0n, 1n, tmp, 56n, dst, dst, 1n);
}

/** Compute 8-column AVX2 pmaddwd pair: ymm `dst` = vpmaddwd(pA, cA) + vpmaddwd(pB, cB) (clobbers ymm14, ymm15, rax). */
// local
function xaR5xVdot8(acc: unknown, dst: unknown, pa: unknown, ca: unknown, pb: unknown, cb: unknown): unknown {
  const a0 = xaR5xVex(xaR5xVsplat32(acc, 14n, 0n, ca), 1n, 0n, 1n, pa, 245n, 14n, 14n, -1n);
  const a1 = xaR5xVex(xaR5xVsplat32(a0, 15n, 0n, cb), 1n, 0n, 1n, pb, 245n, 15n, 15n, -1n);
  return xaR5xVex(a1, 1n, 0n, 1n, 14n, 254n, dst, 15n, -1n);
}

/** Emit 8-column AVX2 IDCT 1D core (all 8 columns simultaneously in ymm; executes vzeroupper before returning). */
// local
function xaR5xIdct8colAvx(acc: unknown, inOff: unknown, outOff: unknown, bias: unknown, shift: unknown): unknown {
  const a0 = xaAsm(
    acc,
    movdquXm(0n, 4n, inOff),
    movdquXm(4n, 4n, (inOff + 64n)),
    movdquXm(1n, 4n, (inOff + 32n)),
    movdquXm(5n, 4n, (inOff + 96n)),
    movdquXm(2n, 4n, (inOff + 112n)),
    movdquXm(6n, 4n, (inOff + 80n)),
    movdquXm(3n, 4n, (inOff + 48n)),
    movdquXm(7n, 4n, (inOff + 16n))
  );
  const a1 = xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(a0, 0n, 0n, 4n, 15n), 1n, 1n, 5n, 15n), 2n, 2n, 6n, 15n), 3n, 3n, 7n, 15n);
  const a2 = xaR5xVex(xaR5xVsplat32(a1, 4n, 0n, xaR5xP16(8192n, 8192n)), 1n, 0n, 1n, 0n, 245n, 4n, 4n, -1n);
  const a3 = xaR5xVex(xaR5xVsplat32(a2, 5n, 0n, xaR5xP16(8192n, -8192n)), 1n, 0n, 1n, 0n, 245n, 5n, 5n, -1n);
  const a4 = xaR5xVex(xaR5xVsplat32(a3, 6n, 0n, xaR5xP16(4433n, -10704n)), 1n, 0n, 1n, 1n, 245n, 6n, 6n, -1n);
  const a5 = xaR5xVex(xaR5xVsplat32(a4, 7n, 0n, xaR5xP16(10703n, 4433n)), 1n, 0n, 1n, 1n, 245n, 7n, 7n, -1n);
  const a6 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a5, 1n, 0n, 1n, 4n, 254n, 8n, 7n, -1n), 1n, 0n, 1n, 4n, 250n, 9n, 7n, -1n), 1n, 0n, 1n, 5n, 254n, 10n, 6n, -1n), 1n, 0n, 1n, 5n, 250n, 11n, 6n, -1n);
  const a7 = xaR5xVdot8(a6, 4n, 2n, xaR5xP16(-11363n, 9633n), 3n, xaR5xP16(-6436n, 2260n));
  const a8 = xaR5xVdot8(a7, 5n, 2n, xaR5xP16(9633n, 2261n), 3n, xaR5xP16(-11362n, 6437n));
  const a9 = xaR5xVdot8(a8, 6n, 2n, xaR5xP16(-6436n, -11362n), 3n, xaR5xP16(-2259n, 9633n));
  const a10 = xaR5xVdot8(a9, 7n, 2n, xaR5xP16(2260n, 6437n), 3n, xaR5xP16(9633n, 11363n));
  const a11 = xaR5xVsplat32(a10, 12n, 0n, bias);
  const a12 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a11, 1n, 0n, 1n, 8n, 254n, 8n, 12n, -1n), 1n, 0n, 1n, 9n, 254n, 9n, 12n, -1n), 1n, 0n, 1n, 10n, 254n, 10n, 12n, -1n), 1n, 0n, 1n, 11n, 254n, 11n, 12n, -1n);
  const a13 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a12, 1n, 0n, 1n, 8n, 254n, 0n, 7n, -1n), 1n, 0n, 1n, 8n, 250n, 1n, 7n, -1n), 1n, 0n, 1n, 10n, 254n, 2n, 6n, -1n), 1n, 0n, 1n, 10n, 250n, 3n, 6n, -1n), 1n, 0n, 1n, 0n, 114n, 4n, 0n, shift), 1n, 0n, 1n, 1n, 114n, 4n, 1n, shift), 1n, 0n, 1n, 2n, 114n, 4n, 2n, shift), 1n, 0n, 1n, 3n, 114n, 4n, 3n, shift);
  const a14 = xaAsm(
    a13,
    vmovdquMy(4n, outOff, 0n),
    vmovdquMy(4n, (outOff + 224n), 1n),
    vmovdquMy(4n, (outOff + 32n), 2n),
    vmovdquMy(4n, (outOff + 192n), 3n)
  );
  const a15 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a14, 1n, 0n, 1n, 11n, 254n, 0n, 5n, -1n), 1n, 0n, 1n, 11n, 250n, 1n, 5n, -1n), 1n, 0n, 1n, 9n, 254n, 2n, 4n, -1n), 1n, 0n, 1n, 9n, 250n, 3n, 4n, -1n), 1n, 0n, 1n, 0n, 114n, 4n, 0n, shift), 1n, 0n, 1n, 1n, 114n, 4n, 1n, shift), 1n, 0n, 1n, 2n, 114n, 4n, 2n, shift), 1n, 0n, 1n, 3n, 114n, 4n, 3n, shift);
  return xaAsm(
    a15,
    vmovdquMy(4n, (outOff + 64n), 0n),
    vmovdquMy(4n, (outOff + 160n), 1n),
    vmovdquMy(4n, (outOff + 96n), 2n),
    vmovdquMy(4n, (outOff + 128n), 3n),
    vzeroupper()
  );
}

/**
 * Emit `rt_r5_idct8x8_hw(rdi=dp, rsi=stride4, rdx=cp, rcx=mode) -> rax=1` (or `rax=0` if any |c| > 1023).
 * Stack layout (408B = 8 mod 16): [rsp+0..127]=bufA (8x8 i16), [rsp+128..383]=buf32 (8x8 i32).
 */
// local
function xaR5xIdct8x8Ir(): unknown {
  const a0 = xaR5xSse2(xaAsm(
    xaR5xSse2(xaAsm(null, label("rt_r5_idct8x8_hw"), subRi(4n, 408n), movRi(0n, 1024n), movqXr(6n, 0n)), 108n, 6n, 6n),
    movRi(0n, -2048n),
    movqXr(5n, 0n)
  ), 108n, 5n, 5n);
  const a1 = xaAsm(
    a0,
    pxorXx(7n, 7n),
    pxorXx(4n, 4n),
    xorRr(8n, 8n),
    movRr(9n, 4n),
    movRr(10n, 2n),
    label(1n),
    movdquXm(0n, 10n, 0n),
    movdquXm(1n, 10n, 16n),
    movdquXm(2n, 10n, 32n),
    movdquXm(3n, 10n, 48n),
    movdqaXx(8n, 0n),
    movdqaXx(9n, 1n),
    movdqaXx(10n, 2n),
    movdqaXx(11n, 3n)
  );
  const a2 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a1, 212n, 8n, 6n), 235n, 7n, 8n), 212n, 9n, 6n), 235n, 7n, 9n), 212n, 10n, 6n), 235n, 7n, 10n), 212n, 11n, 6n), 235n, 7n, 11n);
  const a3 = xaAsm(
    xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(
      a2,
      pshufdXxi(0n, 0n, 8n),
      pshufdXxi(1n, 1n, 8n),
      pshufdXxi(2n, 2n, 8n),
      pshufdXxi(3n, 3n, 8n)
    ), 108n, 0n, 1n), 108n, 2n, 3n), 107n, 0n, 2n),
    movdquMx(9n, 0n, 0n)
  );
  const a4 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a3, addRi(10n, 64n), addRi(9n, 16n), addRi(8n, 1n), cmpRi(8n, 8n), jcc("b", 1n)), 219n, 7n, 5n), 118n, 7n, 4n), 215n, 0n, 7n);
  const a5 = xaAsm(a4, cmpRi(0n, 65535n), jcc("ne", 3n), cmpRi(1n, 2n), jcc("e", 4n));
  const a6 = xaR5xIdct4col(xaR5xIdct4col(a5, 0n, 128n, null, 1024n, 11n), 0n, 128n, true, 1024n, 11n);
  const a7 = xaR5xTr8x8I16(xaR5xPackI32I16(a6, 128n, 0n, 0n), 0n, 0n);
  const a8 = xaAsm(
    xaR5xIdct4col(xaR5xIdct4col(a7, 0n, 128n, null, 131072n, 18n), 0n, 128n, true, 131072n, 18n),
    jmp(5n)
  );
  const av1 = xaR5xIdct8colAvxNovzu(xaAsm(a8, label(4n)), 0n, 128n, 1024n, 11n);
  const av2 = xaR5xTr8x8I16Vex(xaR5xPackI32I16Vex(av1, 128n, 0n, 0n), 0n, 0n);
  const av3 = xaR5xIdct8colAvxNovzu(av2, 0n, 128n, 131072n, 18n);
  const av4 = xaAsm(xaR5xTr8x8I16Vex(xaR5xPackI32I16Vex(av3, 128n, 0n, 0n), 0n, 0n), vzeroupper(), jmp(6n));
  const a9 = xaAsm(xaR5xTr8x8I16(xaR5xPackI32I16(xaAsm(av4, label(5n)), 128n, 0n, 0n), 0n, 0n), label(6n));
  const a10 = xaR5xSplat32(xaAsm(a9, shlRi(6n, 2n), xorRr(8n, 8n), movRr(9n, 4n)), 5n, 0n, 8388736n);
  const a11 = xaAsm(a10, label(2n), movdquXm(0n, 9n, 0n));
  const a12 = xaR5xMovqMx(xaR5xSse2(xaR5xSse2(a11, 253n, 0n, 5n), 103n, 0n, 0n), 7n, 0n, 0n);
  return reverse(
    xaAsm(
      a12,
      addRr(7n, 6n),
      addRi(9n, 16n),
      addRi(8n, 1n),
      cmpRi(8n, 8n),
      jcc("b", 2n),
      movRi(0n, 1n),
      addRi(4n, 408n),
      ret(),
      label(3n),
      xorRr(0n, 0n),
      addRi(4n, 408n),
      ret()
    )
  );
}

/**
 * Emit one 4-column FDCT 1D core (Pass 1 when p2=nil, Pass 2 when p2=t) on 4 cols (lo or hi).
 * Reads 8 rows from [rsp+in-off]; writes 8 rows of 4 i32s to [rsp+out-off+r*32+half*16].
 */
// local
function xaR5xFdct4col(acc: unknown, inOff: unknown, outOff: unknown, hiP: unknown, p2: unknown): unknown {
  const upk = (al_truthy(hiP) ? 105n : 97n);
  const hoff = (al_truthy(hiP) ? 16n : 0n);
  const bias = (al_truthy(p2) ? 16384n : 1024n);
  const sh = (al_truthy(p2) ? 15n : 11n);
  const a0 = xaAsm(
    acc,
    movdquXm(0n, 4n, inOff),
    movdquXm(1n, 4n, (inOff + 16n)),
    movdquXm(2n, 4n, (inOff + 32n)),
    movdquXm(3n, 4n, (inOff + 48n)),
    movdquXm(4n, 4n, (inOff + 64n)),
    movdquXm(5n, 4n, (inOff + 80n)),
    movdquXm(6n, 4n, (inOff + 96n)),
    movdquXm(7n, 4n, (inOff + 112n)),
    movdqaXx(8n, 0n),
    movdqaXx(9n, 1n),
    movdqaXx(10n, 2n),
    movdqaXx(11n, 3n)
  );
  const a1 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a0, 253n, 8n, 7n), 253n, 9n, 6n), 253n, 10n, 5n), 253n, 11n, 4n), 249n, 0n, 7n), 249n, 1n, 6n), 249n, 2n, 5n), 249n, 3n, 4n);
  const a2 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a1, movdqaXx(4n, 8n), movdqaXx(5n, 8n), movdqaXx(6n, 9n), movdqaXx(7n, 9n)), 253n, 4n, 11n), 249n, 5n, 11n), 253n, 6n, 10n), 249n, 7n, 10n);
  const a3 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a2, movdqaXx(8n, 4n), movdqaXx(9n, 7n), movdqaXx(10n, 3n), movdqaXx(11n, 1n)), upk, 8n, 6n), upk, 9n, 5n), upk, 10n, 2n), upk, 11n, 0n);
  const a4 = xaR5xSse2(xaR5xSplat32(a3, 0n, 0n, xaR5xP16(1n, 1n)), 245n, 0n, 8n);
  const a5 = xaR5xSse2(xaR5xSplat32(a4, 1n, 0n, xaR5xP16(1n, -1n)), 245n, 1n, 8n);
  const a6 = (
    al_truthy(p2)
      ? (() => {
        const b0 = xaR5xSplat32(a5, 12n, 0n, 2n);
        return xaR5xSseImm(xaR5xSseImm(xaR5xSse2(xaR5xSse2(b0, 254n, 0n, 12n), 254n, 1n, 12n), 114n, 4n, 0n, 2n), 114n, 4n, 1n, 2n);
      })()
      : xaR5xSseImm(xaR5xSseImm(a5, 114n, 6n, 0n, 2n), 114n, 6n, 1n, 2n)
  );
  const a7 = xaR5xSplat32(xaAsm(a6, movdquMx(4n, (outOff + hoff), 0n), movdquMx(4n, (outOff + 128n + hoff), 1n)), 12n, 0n, bias);
  const a8 = xaR5xSseImm(xaR5xSse2(xaR5xSse2(xaR5xSplat32(a7, 2n, 0n, xaR5xP16(4433n, 10703n)), 245n, 2n, 9n), 254n, 2n, 12n), 114n, 4n, 2n, sh);
  const a9 = xaR5xSseImm(xaR5xSse2(xaR5xSse2(xaR5xSplat32(a8, 3n, 0n, xaR5xP16(-10704n, 4433n)), 245n, 3n, 9n), 254n, 3n, 12n), 114n, 4n, 3n, sh);
  const a10 = xaAsm(a9, movdquMx(4n, (outOff + 64n + hoff), 2n), movdquMx(4n, (outOff + 192n + hoff), 3n));
  const a11 = xaR5xSseImm(xaR5xSse2(xaR5xDot4(a10, 4n, 10n, xaR5xP16(-11363n, 9633n), 11n, xaR5xP16(-6436n, 2260n)), 254n, 4n, 12n), 114n, 4n, 4n, sh);
  const a12 = xaR5xSseImm(xaR5xSse2(xaR5xDot4(a11, 5n, 10n, xaR5xP16(9633n, 2261n), 11n, xaR5xP16(-11362n, 6437n)), 254n, 5n, 12n), 114n, 4n, 5n, sh);
  const a13 = xaR5xSseImm(xaR5xSse2(xaR5xDot4(a12, 6n, 10n, xaR5xP16(-6436n, -11362n), 11n, xaR5xP16(-2259n, 9633n)), 254n, 6n, 12n), 114n, 4n, 6n, sh);
  const a14 = xaR5xSseImm(xaR5xSse2(xaR5xDot4(a13, 7n, 10n, xaR5xP16(2260n, 6437n), 11n, xaR5xP16(9633n, 11363n)), 254n, 7n, 12n), 114n, 4n, 7n, sh);
  return xaAsm(
    a14,
    movdquMx(4n, (outOff + 224n + hoff), 4n),
    movdquMx(4n, (outOff + 160n + hoff), 5n),
    movdquMx(4n, (outOff + 96n + hoff), 6n),
    movdquMx(4n, (outOff + 32n + hoff), 7n)
  );
}

/** Emit 8-column AVX2 FDCT 1D core (butterflies computed once across all 8 cols, executes vzeroupper before returning). */
// local
function xaR5xFdct8colAvx(acc: unknown, inOff: unknown, outOff: unknown, p2: unknown): unknown {
  const bias = (al_truthy(p2) ? 16384n : 1024n);
  const sh = (al_truthy(p2) ? 15n : 11n);
  const a0 = xaAsm(
    acc,
    movdquXm(0n, 4n, inOff),
    movdquXm(1n, 4n, (inOff + 16n)),
    movdquXm(2n, 4n, (inOff + 32n)),
    movdquXm(3n, 4n, (inOff + 48n)),
    movdquXm(4n, 4n, (inOff + 64n)),
    movdquXm(5n, 4n, (inOff + 80n)),
    movdquXm(6n, 4n, (inOff + 96n)),
    movdquXm(7n, 4n, (inOff + 112n))
  );
  const a1 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a0, 1n, 0n, 0n, 0n, 253n, 8n, 7n, -1n), 1n, 0n, 0n, 1n, 253n, 9n, 6n, -1n), 1n, 0n, 0n, 2n, 253n, 10n, 5n, -1n), 1n, 0n, 0n, 3n, 253n, 11n, 4n, -1n), 1n, 0n, 0n, 0n, 249n, 0n, 7n, -1n), 1n, 0n, 0n, 1n, 249n, 1n, 6n, -1n), 1n, 0n, 0n, 2n, 249n, 2n, 5n, -1n), 1n, 0n, 0n, 3n, 249n, 3n, 4n, -1n);
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a1, 1n, 0n, 0n, 8n, 253n, 4n, 11n, -1n), 1n, 0n, 0n, 8n, 249n, 5n, 11n, -1n), 1n, 0n, 0n, 9n, 253n, 6n, 10n, -1n), 1n, 0n, 0n, 9n, 249n, 7n, 10n, -1n);
  const a3 = xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(a2, 8n, 4n, 6n, 15n), 9n, 7n, 5n, 15n), 10n, 3n, 2n, 15n), 11n, 1n, 0n, 15n);
  const a4 = xaR5xVex(xaR5xVsplat32(a3, 0n, 0n, xaR5xP16(1n, 1n)), 1n, 0n, 1n, 8n, 245n, 0n, 0n, -1n);
  const a5 = xaR5xVex(xaR5xVsplat32(a4, 1n, 0n, xaR5xP16(1n, -1n)), 1n, 0n, 1n, 8n, 245n, 1n, 1n, -1n);
  const a6 = (
    al_truthy(p2)
      ? (() => {
        const b0 = xaR5xVsplat32(a5, 12n, 0n, 2n);
        return xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(b0, 1n, 0n, 1n, 0n, 254n, 0n, 12n, -1n), 1n, 0n, 1n, 1n, 254n, 1n, 12n, -1n), 1n, 0n, 1n, 0n, 114n, 4n, 0n, 2n), 1n, 0n, 1n, 1n, 114n, 4n, 1n, 2n);
      })()
      : xaR5xVex(xaR5xVex(a5, 1n, 0n, 1n, 0n, 114n, 6n, 0n, 2n), 1n, 0n, 1n, 1n, 114n, 6n, 1n, 2n)
  );
  const a7 = xaR5xVsplat32(xaAsm(a6, vmovdquMy(4n, outOff, 0n), vmovdquMy(4n, (outOff + 128n), 1n)), 12n, 0n, bias);
  const a8 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVsplat32(a7, 2n, 0n, xaR5xP16(4433n, 10703n)), 1n, 0n, 1n, 9n, 245n, 2n, 2n, -1n), 1n, 0n, 1n, 2n, 254n, 2n, 12n, -1n), 1n, 0n, 1n, 2n, 114n, 4n, 2n, sh);
  const a9 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVsplat32(a8, 3n, 0n, xaR5xP16(-10704n, 4433n)), 1n, 0n, 1n, 9n, 245n, 3n, 3n, -1n), 1n, 0n, 1n, 3n, 254n, 3n, 12n, -1n), 1n, 0n, 1n, 3n, 114n, 4n, 3n, sh);
  const a10 = xaAsm(a9, vmovdquMy(4n, (outOff + 64n), 2n), vmovdquMy(4n, (outOff + 192n), 3n));
  const a11 = xaR5xVex(xaR5xVex(xaR5xVdot8(a10, 4n, 10n, xaR5xP16(-11363n, 9633n), 11n, xaR5xP16(-6436n, 2260n)), 1n, 0n, 1n, 4n, 254n, 4n, 12n, -1n), 1n, 0n, 1n, 4n, 114n, 4n, 4n, sh);
  const a12 = xaR5xVex(xaR5xVex(xaR5xVdot8(a11, 5n, 10n, xaR5xP16(9633n, 2261n), 11n, xaR5xP16(-11362n, 6437n)), 1n, 0n, 1n, 5n, 254n, 5n, 12n, -1n), 1n, 0n, 1n, 5n, 114n, 4n, 5n, sh);
  const a13 = xaR5xVex(xaR5xVex(xaR5xVdot8(a12, 6n, 10n, xaR5xP16(-6436n, -11362n), 11n, xaR5xP16(-2259n, 9633n)), 1n, 0n, 1n, 6n, 254n, 6n, 12n, -1n), 1n, 0n, 1n, 6n, 114n, 4n, 6n, sh);
  const a14 = xaR5xVex(xaR5xVex(xaR5xVdot8(a13, 7n, 10n, xaR5xP16(2260n, 6437n), 11n, xaR5xP16(9633n, 11363n)), 1n, 0n, 1n, 7n, 254n, 7n, 12n, -1n), 1n, 0n, 1n, 7n, 114n, 4n, 7n, sh);
  return xaAsm(
    a14,
    vmovdquMy(4n, (outOff + 224n), 4n),
    vmovdquMy(4n, (outOff + 160n), 5n),
    vmovdquMy(4n, (outOff + 96n), 6n),
    vmovdquMy(4n, (outOff + 32n), 7n),
    vzeroupper()
  );
}

/** Emit exact 100%-branchless, divide-free quantize+zigzag loop onto acc (rbx=rtab, [rbx+1024]=n2z, r12=buf32). */
// local
function xaR5xFdctQuantExact(acc: unknown): unknown {
  return xaAsm(
    acc,
    shlRi(6n, 3n),
    addRr(6n, 7n),
    movRr(12n, 4n),
    addRi(12n, 128n),
    xorRr(9n, 9n),
    xorRr(10n, 10n),
    label(2n),
    movRm32(0n, 12n, 0n),
    movsxRr(32n, 0n, 0n),
    movRm(1n, 8n, 0n),
    movRr(2n, 0n),
    sarRi(2n, 63n),
    xorRr(0n, 2n),
    subRr(0n, 2n),
    movRr(11n, 1n),
    shlRi(11n, 2n),
    addRr(0n, 11n),
    shrRi(0n, 3n),
    addRr(11n, 3n),
    movRm32(1n, 11n, 0n),
    imulRr(0n, 1n),
    shrRi(0n, 24n),
    xorRr(0n, 2n),
    subRr(0n, 2n),
    movRr(11n, 3n),
    addRr(11n, 9n),
    movzxRm8(2n, 11n, 1024n),
    movRr(11n, 2n),
    shlRi(11n, 3n),
    addRr(11n, 6n),
    movMr(11n, 0n, 0n),
    movRr(11n, 10n),
    cmpRr(2n, 10n),
    cmovcc("g", 11n, 2n),
    cmpRi(0n, 0n),
    cmovcc("ne", 10n, 11n),
    addRi(12n, 4n),
    addRi(8n, 8n),
    addRi(9n, 1n),
    cmpRi(9n, 64n),
    jcc("b", 2n),
    movMr(7n, 0n, 10n)
  );
}

/** Emit 16-store zeroing of 64 i64s at [r6 + 0..511] using zeroed ymm0. */
// local
function xaR5xZero64qAvx(acc: unknown, k: unknown): unknown {
  if ((k >= 16n)) {
    return acc;
  } else {
    return xaR5xZero64qAvx(xaAsm(acc, vmovdquMy(6n, (k * 32n), 0n)), (k + 1n));
  }
}

/** Emit AVX2 64-entry i64 range check (1 <= qp[0..63] <= 255) before mutating wsp; jumps to label 11 on OOB. */
// local
function xaR5xFdctChkqAvx(acc: unknown): unknown {
  const a0 = xaR5xVex(xaR5xVex(xaR5xVex(xaAsm(acc, movRi(0n, 1n)), 1n, 0n, 0n, 0n, 110n, 1n, 0n, -1n), 2n, 0n, 1n, 0n, 89n, 1n, 1n, -1n), 1n, 0n, 1n, 0n, 239n, 0n, 0n, -1n);
  const a1 = xaR5xVex(xaR5xVex(xaAsm(a0, movRi(0n, 255n)), 1n, 0n, 0n, 0n, 110n, 2n, 0n, -1n), 2n, 0n, 1n, 0n, 89n, 2n, 2n, -1n);
  const a2 = xaAsm(a1, movRr(10n, 8n), movRi(9n, 16n), label("Lr5f_chkq_lp"), vmovdquYm(3n, 10n, 0n));
  const a3 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a2, 1n, 0n, 1n, 3n, 251n, 4n, 1n, -1n), 1n, 0n, 1n, 2n, 251n, 5n, 3n, -1n), 1n, 0n, 1n, 4n, 235n, 4n, 5n, -1n), 1n, 0n, 1n, 0n, 235n, 0n, 4n, -1n);
  const a4 = xaAsm(a3, addRi(10n, 32n), subRi(9n, 1n), jcc("ne", "Lr5f_chkq_lp"));
  return xaAsm(xaR5xRaw(a4, [197n, 253n, 80n, 192n]), cmpRi(0n, 0n), jcc("ne", 11n));
}

/**
 * Emit AVX2 8-wide zero-skip + vectorized vpgatherdd/vpmuludq exact quantize+zigzag.
 * Expects rdi=wsp, rsi=coff, r8=qp, rbx=rtab, [rsp+128..383]=buf32; executes vzeroupper.
 */
// local
function xaR5xFdctQuantAvx(acc: unknown): unknown {
  const a0 = xaR5xVex(xaAsm(
    acc,
    shlRi(6n, 3n),
    addRr(6n, 7n),
    movRr(12n, 4n),
    addRi(12n, 128n),
    xorRr(9n, 9n),
    xorRr(10n, 10n)
  ), 1n, 0n, 1n, 0n, 239n, 0n, 0n, -1n);
  const a1 = xaAsm(
    xaR5xZero64qAvx(a0, 0n),
    label(8n),
    vmovdquYm(1n, 12n, 0n),
    vmovdquYm(3n, 8n, 0n),
    vmovdquYm(4n, 8n, 32n)
  );
  const a2 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a1, 2n, 0n, 1n, 0n, 30n, 2n, 1n, -1n), 1n, 0n, 1n, 0n, 112n, 3n, 3n, 8n), 1n, 0n, 1n, 0n, 112n, 4n, 4n, 8n), 3n, 1n, 1n, 0n, 0n, 3n, 3n, 216n), 3n, 1n, 1n, 0n, 0n, 4n, 4n, 216n), 3n, 0n, 1n, 3n, 56n, 3n, 4n, 1n), 1n, 0n, 1n, 5n, 114n, 6n, 3n, 2n), 1n, 0n, 1n, 5n, 102n, 4n, 2n, -1n);
  const a3 = xaAsm(xaR5xRaw(a2, [197n, 252n, 80n, 196n]), xorRi(0n, 255n), cmpRi(0n, 0n), jcc("e", 10n));
  const a4 = xaR5xRaw(xaR5xVex(xaR5xVex(xaR5xVex(a3, 1n, 0n, 1n, 2n, 254n, 2n, 5n, -1n), 1n, 0n, 1n, 2n, 114n, 2n, 2n, 3n), 1n, 0n, 1n, 7n, 118n, 7n, 7n, -1n), [196n, 226n, 69n, 144n, 52n, 155n]);
  const a5 = xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(xaR5xVex(a4, 1n, 0n, 1n, 2n, 244n, 5n, 6n, -1n), 1n, 0n, 1n, 5n, 115n, 2n, 5n, 24n), 1n, 0n, 1n, 2n, 115n, 3n, 2n, 4n), 1n, 0n, 1n, 6n, 115n, 3n, 6n, 4n), 1n, 0n, 1n, 2n, 244n, 2n, 6n, -1n), 1n, 0n, 1n, 2n, 115n, 2n, 2n, 24n), 1n, 0n, 1n, 2n, 115n, 7n, 2n, 4n), 1n, 0n, 1n, 5n, 235n, 2n, 2n, -1n), 2n, 0n, 1n, 2n, 10n, 2n, 1n, -1n);
  const a6 = xaAsm(a5, vmovdquMy(4n, 16n, 2n), label(9n));
  const a7 = xaAsm(
    xaR5xRaw(a6, [72n, 15n, 188n, 208n]),
    movRr(11n, 0n),
    subRi(11n, 1n),
    andRr(0n, 11n),
    movRr(11n, 2n),
    shlRi(11n, 2n),
    addRr(11n, 4n),
    movRm32(1n, 11n, 16n),
    movsxRr(32n, 1n, 1n),
    movRr(11n, 2n),
    addRr(11n, 9n),
    addRr(11n, 3n),
    movzxRm8(2n, 11n, 1024n),
    movRr(11n, 2n),
    shlRi(11n, 3n),
    addRr(11n, 6n),
    movMr(11n, 0n, 1n),
    movRr(11n, 10n),
    cmpRr(2n, 10n),
    cmovcc("g", 11n, 2n),
    cmpRi(1n, 0n),
    cmovcc("ne", 10n, 11n),
    cmpRi(0n, 0n),
    jcc("ne", 9n),
    label(10n),
    addRi(12n, 32n),
    addRi(8n, 64n),
    addRi(9n, 8n),
    cmpRi(9n, 64n),
    jcc("b", 8n),
    movMr(7n, 0n, 10n),
    vzeroupper()
  );
  return a7;
}

/**
 * Emit `rt_r5_fdct8x8_hw(rdi=wsp, rsi=coff|(avx2<<32), rdx=sp, rcx=stride, r8=qp, r9=rtab) -> rax=1/-1`.
 * Stack layout (2 pushes + 392B = 408B = 8 mod 16): [rsp+0..127]=bufA (8x8 i16), [rsp+128..383]=buf32 (8x8 i32).
 */
// local
function xaR5xFdct8x8Ir(): unknown {
  const a00 = xaAsm(
    null,
    label("rt_r5_fdct8x8_hw"),
    push(3n),
    push(12n),
    subRi(4n, 392n),
    movRr(3n, 9n),
    movRr(12n, 6n),
    shrRi(12n, 32n),
    movRi(0n, 4294967295n),
    andRr(6n, 0n),
    cmpRi(12n, 0n),
    jcc("e", "Lr5f_load")
  );
  const a0 = xaR5xSplat32(xaAsm(
    xaR5xFdctChkqAvx(a00),
    vzeroupper(),
    label("Lr5f_load"),
    pxorXx(7n, 7n),
    xorRr(9n, 9n),
    movRr(10n, 4n)
  ), 6n, 0n, 8388736n);
  const a1 = xaR5xSse2(xaR5xSse2(xaR5xMovqXm(xaAsm(a0, label(1n)), 0n, 2n, 0n), 96n, 0n, 7n), 249n, 0n, 6n);
  const a2 = xaAsm(
    a1,
    movdquMx(10n, 0n, 0n),
    addRr(2n, 1n),
    addRi(10n, 16n),
    addRi(9n, 1n),
    cmpRi(9n, 8n),
    jcc("b", 1n)
  );
  const a3 = xaAsm(xaR5xTr8x8I16(a2, 0n, 0n), cmpRi(12n, 0n), jcc("ne", 6n));
  const a4 = xaR5xFdct4col(xaR5xFdct4col(a3, 0n, 128n, null, null), 0n, 128n, true, null);
  const a5 = xaR5xTr8x8I16(xaR5xPackI32I16(a4, 128n, 0n, 0n), 0n, 0n);
  const a6 = xaR5xFdct4col(xaR5xFdct4col(a5, 0n, 128n, null, true), 0n, 128n, true, true);
  const a7 = xaAsm(xaR5xFdctQuantExact(a6), jmp(7n));
  const av1 = xaR5xFdct8colAvx(xaAsm(a7, label(6n)), 0n, 128n, null);
  const av2 = xaR5xTr8x8I16(xaR5xPackI32I16(av1, 128n, 0n, 0n), 0n, 0n);
  const av3 = xaR5xFdct8colAvx(av2, 0n, 128n, true);
  const av4 = xaR5xFdctQuantAvx(av3);
  return reverse(
    xaAsm(
      av4,
      label(7n),
      movRi(0n, 1n),
      addRi(4n, 392n),
      pop(12n),
      pop(3n),
      ret(),
      label(11n),
      vzeroupper(),
      movRi(0n, -1n),
      addRi(4n, 392n),
      pop(12n),
      pop(3n),
      ret()
    )
  );
}

/** Compute unsigned byte |a - b| into `dst` using scratch `tmp` (clobbers dst, tmp). */
// local
function xaR5xLpfAdiff(acc: unknown, dst: unknown, a: unknown, b: unknown, tmp: unknown): unknown {
  return xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(acc, movdqaXx(dst, a), movdqaXx(tmp, b)), 216n, dst, b), 216n, tmp, a), 235n, dst, tmp);
}

/** Compute `s8_to_u8` / `u8_to_s8` XOR 0x80 on xmm `r` with `xmm15 = 0x80..80`. */
// local
function xaR5xLpfXor80(acc: unknown, r: unknown): unknown {
  return xaR5xSse2(acc, 239n, r, 15n);
}

/**
 * Emit core VP8 normal filter on 16 (or 8) parallel lanes in xmm0..xmm7 (p3,p2,p1,p0,q0,q1,q2,q3).
 * Expects r10=is_mb, r8=thresh2, r9=lim, r11=hev; writes nonhev_mask_bits to [rsp+80]; jumps to lskip if mask==0.
 * Clobbers xmm8..xmm15, rax.
 */
export function xaR5xLpfCore(acc: unknown, lskip: unknown, linner: unknown, eightOnly: unknown): unknown {
  const a0 = xaAsm(acc, pxorXx(14n, 14n), leaRip(0n, "Lr5v_lpf_consts"), movdquXm(15n, 0n, 0n));
  const a1 = xaR5xLpfAdiff(xaR5xLpfAdiff(a0, 8n, 2n, 3n, 13n), 9n, 4n, 5n, 13n);
  const a2 = xaR5xSse2(xaAsm(a1, movdqaXx(10n, 8n)), 222n, 10n, 9n);
  const a4 = xaR5xSse2(xaR5xSse2(xaR5xSse38(xaR5xSse2(xaAsm(a2, movdqaXx(11n, 10n)), 110n, 12n, 11n), 0n, 12n, 14n), 216n, 11n, 12n), 116n, 11n, 14n);
  const a5 = xaAsm(xaR5xSse2(xaR5xSse2(a4, 116n, 12n, 12n), 239n, 11n, 12n), movdquMx(4n, 0n, 11n));
  const a6 = xaR5xSse2(xaR5xLpfAdiff(a5, 8n, 1n, 2n, 13n), 222n, 10n, 8n);
  const a7 = xaR5xSse2(xaR5xLpfAdiff(a6, 8n, 5n, 6n, 13n), 222n, 10n, 8n);
  const a8 = xaR5xSse2(xaR5xLpfAdiff(a7, 8n, 0n, 1n, 13n), 222n, 10n, 8n);
  const a9 = xaR5xSse2(xaR5xLpfAdiff(a8, 8n, 6n, 7n, 13n), 222n, 10n, 8n);
  const a10 = xaR5xSse2(xaR5xSse2(xaR5xSse38(xaR5xSse2(a9, 110n, 12n, 9n), 0n, 12n, 14n), 216n, 10n, 12n), 116n, 10n, 14n);
  const a11 = xaR5xLpfAdiff(xaR5xLpfAdiff(a10, 8n, 3n, 4n, 13n), 9n, 2n, 5n, 13n);
  const a16 = (() => {
    const f0 = xaAsm(a11, cmpRi(8n, 509n), jcc("a", (linner + 10n)), movdquXm(13n, 0n, 16n));
    const f1 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSseImm(f0, 113n, 2n, 9n, 1n), 219n, 9n, 13n), 220n, 8n, 8n), 220n, 8n, 9n);
    const f2 = xaR5xSse2(xaR5xSse2(xaR5xSse38(xaR5xSse2(xaAsm(f1, movRr(0n, 8n), shrRi(0n, 1n)), 110n, 12n, 0n), 0n, 12n, 14n), 216n, 8n, 12n), 116n, 8n, 14n);
    const f3 = xaAsm(
      f2,
      movdqaXx(11n, 8n),
      jmp((linner + 11n)),
      label((linner + 10n)),
      movRr(0n, 8n),
      addRi(0n, 1n),
      imulRri(0n, 0n, 65537n)
    );
    const s1 = xaAsm(xaR5xSse2(f3, 110n, 12n, 0n), pshufdXxi(12n, 12n, 0n), movdqaXx(11n, 8n), movdqaXx(13n, 9n));
    const s2 = xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaR5xSse2(xaR5xSse2(s1, 96n, 11n, 14n), 96n, 13n, 14n), 113n, 6n, 11n, 2n), 253n, 11n, 13n), 101n, 12n, 11n);
    const s3 = xaR5xSse2(xaAsm(s2, movdqaXx(11n, 12n), movRr(0n, 8n), addRi(0n, 1n), imulRri(0n, 0n, 65537n)), 110n, 13n, 0n);
    const s4 = xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaR5xSse2(xaR5xSse2(xaAsm(s3, pshufdXxi(13n, 13n, 0n)), 104n, 8n, 14n), 104n, 9n, 14n), 113n, 6n, 8n, 2n), 253n, 8n, 9n), 101n, 13n, 8n);
    return xaAsm(xaR5xSse2(s4, 99n, 11n, 13n), label((linner + 11n)));
  })();
  const a17a = xaR5xSse2(a16, 219n, 10n, 11n);
  const a17b = (
    al_truthy(eightOnly)
      ? xaR5xRaw(a17a, [243n, 69n, 15n, 126n, 210n])
      : xaAsm(
        xaR5xRaw(xaAsm(a17a, movRm(0n, 4n, 64n), cmpRi(0n, 8n), jcc("ne", (linner + 2n))), [243n, 69n, 15n, 126n, 210n]),
        label((linner + 2n))
      )
  );
  const a17 = xaR5xSse2(xaAsm(
    xaR5xSse2(xaR5xSse2(xaAsm(a17b, movdquXm(12n, 4n, 0n)), 223n, 12n, 10n), 215n, 0n, 12n),
    movMr(4n, 80n, 0n)
  ), 215n, 0n, 10n);
  const a18 = xaAsm(a17, movdquMx(4n, 16n, 10n), cmpRi(0n, 0n), jcc("e", lskip));
  const a19a = xaR5xSse2(xaR5xLpfXor80(xaR5xLpfXor80(xaAsm(a18, movdqaXx(8n, 2n), movdqaXx(9n, 5n)), 8n), 9n), 232n, 8n, 9n);
  const a19 = xaAsm(
    xaR5xSse2(xaAsm(a19a, cmpRi(10n, 0n), jcc("ne", (linner + 20n)), movdquXm(12n, 4n, 0n)), 219n, 8n, 12n),
    label((linner + 20n))
  );
  const a21b = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xLpfXor80(xaR5xLpfXor80(xaAsm(a19, movdqaXx(11n, 4n), movdqaXx(13n, 3n)), 11n), 13n), 232n, 11n, 13n), 236n, 8n, 11n), 236n, 8n, 11n), 236n, 8n, 11n), 219n, 8n, 10n);
  const a23 = xaR5xSse2(xaR5xSse2(xaAsm(
    a21b,
    leaRip(0n, "Lr5v_lpf_consts"),
    movdquXm(12n, 0n, 32n),
    movdquXm(13n, 0n, 48n),
    movdqaXx(11n, 8n),
    movdqaXx(10n, 8n)
  ), 236n, 11n, 12n), 236n, 10n, 13n);
  const a25 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaR5xSseImm(xaR5xLpfXor80(xaR5xLpfXor80(xaAsm(a23, movdquXm(12n, 0n, 64n), movdquXm(13n, 0n, 80n)), 11n), 10n), 113n, 2n, 11n, 3n), 113n, 2n, 10n, 3n), 219n, 11n, 12n), 219n, 10n, 12n), 248n, 11n, 13n), 248n, 10n, 13n);
  const a26 = xaAsm(a25, cmpRi(10n, 0n), jcc("e", linner), movdquMx(4n, 32n, 11n), movdquMx(4n, 48n, 10n));
  const a28 = xaR5xSseImm(xaR5xSseImm(xaR5xSse2(xaR5xSse2(xaAsm(
    xaR5xSse2(xaAsm(a26, movdquXm(12n, 4n, 0n)), 223n, 12n, 8n),
    movdqaXx(10n, 12n),
    movdqaXx(11n, 12n)
  ), 96n, 10n, 10n), 104n, 11n, 11n), 113n, 4n, 10n, 8n), 113n, 4n, 11n, 8n);
  const a29 = xaR5xSplat32(xaR5xSplat32(a28, 14n, 0n, 4128831n), 13n, 0n, 1769499n);
  const a30 = xaR5xSse2(xaR5xSseImm(xaR5xSseImm(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a29, movdqaXx(8n, 10n), movdqaXx(9n, 11n)), 213n, 8n, 13n), 213n, 9n, 13n), 253n, 8n, 14n), 253n, 9n, 14n), 113n, 4n, 8n, 7n), 113n, 4n, 9n, 7n), 99n, 8n, 9n);
  const a31 = xaR5xSse2(xaR5xSse2(xaAsm(a30, movdquXm(12n, 4n, 0n), movdquXm(13n, 4n, 48n)), 219n, 13n, 12n), 235n, 13n, 8n);
  const a32 = xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(a31, 3n), 236n, 3n, 13n), 3n);
  const a33 = xaR5xSse2(xaR5xSse2(xaAsm(a32, movdquXm(13n, 4n, 32n)), 219n, 13n, 12n), 235n, 13n, 8n);
  const a34 = xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(a33, 4n), 232n, 4n, 13n), 4n);
  const a35 = xaR5xSplat32(a34, 13n, 0n, 1179666n);
  const a36 = xaR5xSse2(xaR5xSseImm(xaR5xSseImm(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a35, movdqaXx(8n, 10n), movdqaXx(9n, 11n)), 213n, 8n, 13n), 213n, 9n, 13n), 253n, 8n, 14n), 253n, 9n, 14n), 113n, 4n, 8n, 7n), 113n, 4n, 9n, 7n), 99n, 8n, 9n);
  const a37 = xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(a36, 2n), 236n, 2n, 8n), 2n), 5n), 232n, 5n, 8n), 5n);
  const a38 = xaR5xSplat32(a37, 13n, 0n, 589833n);
  const a39 = xaR5xSse2(xaR5xSseImm(xaR5xSseImm(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a38, movdqaXx(8n, 10n), movdqaXx(9n, 11n)), 213n, 8n, 13n), 213n, 9n, 13n), 253n, 8n, 14n), 253n, 9n, 14n), 113n, 4n, 8n, 7n), 113n, 4n, 9n, 7n), 99n, 8n, 9n);
  const a40 = xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(a39, 1n), 236n, 1n, 8n), 1n), 6n), 232n, 6n, 8n), 6n);
  const a41 = xaAsm(a40, jmp((linner + 1n)), label(linner));
  const a42 = xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(a41, 3n), 236n, 3n, 10n), 3n), 4n), 232n, 4n, 11n), 4n);
  const a49 = xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaR5xSse2(xaR5xLpfXor80(xaAsm(
    xaR5xSse2(xaAsm(a42, movdquXm(10n, 4n, 0n)), 223n, 10n, 11n),
    movdquXm(12n, 0n, 96n),
    movdquXm(13n, 0n, 16n),
    movdquXm(14n, 0n, 112n)
  ), 10n), 252n, 10n, 12n), 113n, 2n, 10n, 1n), 219n, 10n, 13n), 248n, 10n, 14n);
  const a54 = xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(a49, 2n), 236n, 2n, 10n), 2n), 5n), 232n, 5n, 10n), 5n);
  return xaAsm(a54, label((linner + 1n)));
}

/** Transpose 8x8 u8 in xmm0..xmm7 in-place (clobbers xmm8..xmm15). */
export function xaR5xTr8x8U8(acc: unknown): unknown {
  const a0 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(acc, 96n, 0n, 1n), 96n, 2n, 3n), 96n, 4n, 5n), 96n, 6n, 7n);
  const a1 = xaAsm(a0, movdqaXx(8n, 0n), movdqaXx(9n, 4n));
  const a2 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a1, 97n, 0n, 2n), 105n, 8n, 2n), 97n, 4n, 6n), 105n, 9n, 6n);
  const a3 = xaAsm(a2, movdqaXx(1n, 0n), movdqaXx(2n, 8n), movdqaXx(3n, 8n));
  const a4 = xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a3, 98n, 0n, 4n), 106n, 1n, 4n), 98n, 2n, 9n), 106n, 3n, 9n);
  return xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(
    a4,
    movdqaXx(4n, 2n),
    movdqaXx(6n, 3n),
    movdqaXx(2n, 1n),
    movdqaXx(1n, 0n),
    movdqaXx(3n, 2n),
    movdqaXx(5n, 4n),
    movdqaXx(7n, 6n)
  ), 109n, 1n, 0n), 109n, 3n, 2n), 109n, 5n, 4n), 109n, 7n, 6n);
}

/** Load 8 qwords from [rcx + r*rdx] into lo64 (`hi=nil`) or hi64 (`hi=t`, movhpd `66 0F 16 /r`) of xmm0..xmm7. */
export function xaR5xLpfLd8(acc: unknown, r: unknown, hi: unknown): unknown {
  if ((r >= 8n)) {
    return acc;
  } else {
    const a0 = (al_truthy(hi) ? xaR5xRaw(acc, [102n, 15n, 22n, ((r * 8n) + 1n)]) : xaR5xMovqXm(acc, r, 1n, 0n));
    return xaR5xLpfLd8(xaAsm(a0, addRr(1n, 2n)), (r + 1n), hi);
  }
}

/** Emit `movhpd [rcx], xmm_r` (`66 0F 17 /r`, stores hi64 of xmm0..7 directly to [rcx]). */
export function xaR5xMovhpdMx(acc: unknown, r: unknown): unknown {
  return xaR5xRaw(acc, [102n, 15n, 23n, ((r * 8n) + 1n)]);
}

/** Save/load/merge 8 qwords between xmm0..xmm7 and [rcx+0..56] (rcx = rsp+104, disp8 <= 56, base!=rsp!) for 1-pass V-16 LPF. */
export function xaR5xLpfQ8(acc: unknown, op: unknown, r: unknown): unknown {
  if ((r >= 8n)) {
    return acc;
  } else {
    const off = (r * 8n);
    return xaR5xLpfQ8(((op === 0n) ? xaR5xMovqMx(acc, 1n, off, r) : ((op === 1n) ? xaAsm(xaR5xSse2(xaR5xMovqXm(acc, 8n, 1n, off), 108n, 8n, r), movdqaXx(r, 8n)) : ((op === 2n) ? xaR5xMovqMx(xaAsm(acc, pshufdXxi(8n, r, 78n)), 1n, off, 8n) : xaR5xMovqXm(acc, r, 1n, off)))), op, (r + 1n));
  }
}

/**
 * Emit `rt_r5_vp8_lpf_hw(rdi=mcm, rsi=dp, rdx=stride, rcx=blh) -> rax=cnt`.
 * Unified 1-pass 16-lane SSE2 lpf-core shared by H-16, H-8, V-16 (all 16 rows in 1 core pass!), and V-8!
 * Stack (168B = 8 mod 16): [0]=hev, [16]=fmask, [32]=a1_h, [48]=a2_h, [64]=cnt, [72]=v_rem, [80]=nonhev, [104..167]=v16_q8.
 */
// local
function xaR5xVp8LpfIr(): unknown {
  const a0 = xaAsm(
    null,
    label("rt_r5_vp8_lpf_hw"),
    movRr(0n, 7n),
    andRi(0n, 65536n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5v_lpf_go"),
    movRr(0n, 7n),
    andRi(0n, 131072n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5v_dis_res"),
    movRr(0n, 7n),
    andRi(0n, 262144n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5v_dis_idct"),
    movRr(11n, 7n),
    shrRi(11n, 19n),
    jmp("Lr5v_vp8_row_recon"),
    label("Lr5v_dis_idct"),
    movRr(0n, 7n),
    andRi(0n, 524288n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5v_dis_idct_go"),
    movRr(11n, 7n),
    shrRi(11n, 20n),
    jmp("Lr5v_lpf_plane"),
    label("Lr5v_dis_idct_go"),
    movRr(11n, 7n),
    shrRi(11n, 20n),
    jmp("Lr5v_vp8_idct"),
    label("Lr5v_dis_res"),
    movRr(0n, 7n),
    andRi(0n, 262144n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5v_dis_one"),
    movRr(11n, 7n),
    shrRi(11n, 19n),
    jmp("Lr5v_vp8_row_res"),
    label("Lr5v_dis_one"),
    movRr(0n, 7n),
    andRi(0n, 524288n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5v_dis_mb"),
    movRr(11n, 7n),
    shrRi(11n, 20n),
    jmp("Lr5v_vp8_p0_row"),
    label("Lr5v_dis_mb"),
    movRr(11n, 7n),
    shrRi(11n, 20n),
    jmp("Lr5v_vp8_res"),
    label("Lr5v_lpf_go"),
    subRi(4n, 168n),
    movRr(10n, 7n),
    shrRi(10n, 4n),
    andRi(10n, 255n),
    movMr(4n, 64n, 10n),
    movRr(8n, 1n),
    shrRi(8n, 16n),
    andRi(8n, 255n),
    shlRi(8n, 1n),
    addRi(8n, 1n),
    movRr(9n, 1n),
    shrRi(9n, 8n),
    andRi(9n, 255n),
    movRr(11n, 1n),
    andRi(11n, 255n),
    andRi(7n, 15n),
    movRr(10n, 7n),
    cmpRi(10n, 2n),
    movRi(0n, 0n),
    movRi(1n, 1n),
    cmovcc("b", 0n, 1n),
    movRr(10n, 0n),
    testRi(7n, 1n),
    jcc("ne", 10n),
    movRr(1n, 6n),
    subRr(1n, 2n),
    subRr(1n, 2n),
    subRr(1n, 2n),
    subRr(1n, 2n),
    movRm(0n, 4n, 64n),
    cmpRi(0n, 16n),
    jcc("ne", 2n),
    movdquXm(0n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(1n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(2n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(3n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(4n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(5n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(6n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(7n, 1n, 0n),
    jmp(3n),
    label(2n)
  );
  const a0h = xaR5xLpfLd8(xaAsm(
    xaR5xLpfLd8(a0, 0n, null),
    movRm(0n, 4n, 64n),
    cmpRi(0n, 17n),
    jcc("ne", 3n),
    movRr(1n, 2n),
    shlRi(1n, 4n),
    movRr(0n, 2n),
    shlRi(0n, 2n),
    addRr(1n, 0n),
    addRr(1n, 6n)
  ), 0n, true);
  const a2 = xaR5xLpfCore(xaAsm(a0h, label(3n)), 29n, 4n, null);
  const a3 = xaAsm(
    a2,
    testRi(7n, 1n),
    jcc("ne", 22n),
    movRr(1n, 6n),
    subRr(1n, 2n),
    subRr(1n, 2n),
    subRr(1n, 2n),
    movRm(0n, 4n, 64n),
    cmpRi(0n, 16n),
    jcc("ne", 19n),
    movRm(0n, 4n, 80n),
    cmpRi(0n, 0n),
    jcc("e", 20n),
    cmpRi(10n, 0n),
    jcc("e", 7n),
    movdquMx(1n, 0n, 1n),
    label(7n),
    addRr(1n, 2n),
    movdquMx(1n, 0n, 2n),
    addRr(1n, 2n),
    movdquMx(1n, 0n, 3n),
    addRr(1n, 2n),
    movdquMx(1n, 0n, 4n),
    addRr(1n, 2n),
    movdquMx(1n, 0n, 5n),
    addRr(1n, 2n),
    cmpRi(10n, 0n),
    jcc("e", 29n),
    movdquMx(1n, 0n, 6n),
    jmp(29n),
    label(20n),
    addRr(1n, 2n),
    addRr(1n, 2n),
    movdquMx(1n, 0n, 3n),
    addRr(1n, 2n),
    movdquMx(1n, 0n, 4n),
    jmp(29n),
    label(19n),
    movRm(0n, 4n, 80n),
    cmpRi(0n, 0n),
    jcc("e", 21n),
    cmpRi(10n, 0n),
    jcc("e", 8n)
  );
  const a4a = xaR5xMovqMx(xaAsm(
    xaR5xMovqMx(xaAsm(
      xaR5xMovqMx(xaAsm(
        xaR5xMovqMx(xaAsm(
          xaR5xMovqMx(xaAsm(xaR5xMovqMx(a3, 1n, 0n, 1n), label(8n), addRr(1n, 2n)), 1n, 0n, 2n),
          addRr(1n, 2n)
        ), 1n, 0n, 3n),
        addRr(1n, 2n)
      ), 1n, 0n, 4n),
      addRr(1n, 2n)
    ), 1n, 0n, 5n),
    addRr(1n, 2n),
    cmpRi(10n, 0n),
    jcc("e", 11n)
  ), 1n, 0n, 6n);
  const a4b = xaR5xMovqMx(xaAsm(
    xaR5xMovqMx(xaAsm(a4a, jmp(11n), label(21n), addRr(1n, 2n), addRr(1n, 2n)), 1n, 0n, 3n),
    addRr(1n, 2n)
  ), 1n, 0n, 4n);
  const a4c = xaR5xMovhpdMx(xaAsm(
    xaR5xMovhpdMx(xaAsm(
      xaR5xMovhpdMx(xaAsm(
        xaR5xMovhpdMx(xaAsm(
          xaR5xMovhpdMx(xaAsm(
            xaR5xMovhpdMx(xaAsm(
              a4b,
              label(11n),
              movRm(0n, 4n, 64n),
              cmpRi(0n, 17n),
              jcc("ne", 29n),
              movRr(1n, 2n),
              shlRi(1n, 4n),
              movRr(0n, 2n),
              shlRi(0n, 2n),
              addRr(1n, 0n),
              addRr(1n, 2n),
              addRr(1n, 6n),
              movRm(0n, 4n, 80n),
              cmpRi(0n, 0n),
              jcc("e", 13n),
              cmpRi(10n, 0n),
              jcc("e", 12n)
            ), 1n),
            label(12n),
            addRr(1n, 2n)
          ), 2n),
          addRr(1n, 2n)
        ), 3n),
        addRr(1n, 2n)
      ), 4n),
      addRr(1n, 2n)
    ), 5n),
    addRr(1n, 2n),
    cmpRi(10n, 0n),
    jcc("e", 29n)
  ), 6n);
  const a4 = xaR5xMovhpdMx(xaAsm(
    xaR5xMovhpdMx(xaAsm(a4c, jmp(29n), label(13n), addRr(1n, 2n), addRr(1n, 2n)), 3n),
    addRr(1n, 2n)
  ), 4n);
  const a5 = xaAsm(
    xaR5xTr8x8U8(xaR5xLpfLd8(xaAsm(a4, jmp(29n), label(10n), movRr(1n, 6n), subRi(1n, 4n)), 0n, null)),
    movRm(0n, 4n, 64n),
    cmpRi(0n, 8n),
    jcc("e", 3n),
    movRr(1n, 4n),
    addRi(1n, 104n)
  );
  const a6 = xaAsm(
    xaR5xLpfQ8(xaAsm(
      xaR5xTr8x8U8(xaR5xLpfLd8(xaAsm(
        xaR5xLpfQ8(a5, 0n, 0n),
        movRr(1n, 2n),
        shlRi(1n, 3n),
        movRm(0n, 4n, 64n),
        cmpRi(0n, 17n),
        jcc("ne", 16n),
        movRr(0n, 1n),
        addRr(1n, 0n),
        addRr(1n, 0n),
        label(16n),
        addRr(1n, 6n),
        subRi(1n, 4n)
      ), 0n, null)),
      movRr(1n, 4n),
      addRi(1n, 104n)
    ), 1n, 0n),
    jmp(3n)
  );
  const a7mb = xaAsm(
    xaR5xLpfQ8(xaAsm(
      a6,
      label(22n),
      movRm(0n, 4n, 64n),
      cmpRi(0n, 8n),
      jcc("e", 23n),
      movRr(1n, 4n),
      addRi(1n, 104n)
    ), 2n, 0n),
    movRi(0n, 2n),
    movMr(4n, 72n, 0n),
    jmp(25n),
    label(23n),
    movRi(0n, 1n),
    movMr(4n, 72n, 0n),
    label(25n)
  );
  const a8 = xaR5xLpfVstoreMb(xaAsm(xaR5xTr8x8U8(a7mb), movRr(1n, 6n), subRi(1n, 4n)), 0n);
  const a9 = xaAsm(
    xaR5xLpfQ8(xaAsm(
      a8,
      movRm(0n, 4n, 72n),
      subRi(0n, 1n),
      movMr(4n, 72n, 0n),
      jcc("e", 29n),
      movRr(0n, 2n),
      shlRi(0n, 3n),
      movRm(1n, 4n, 64n),
      cmpRi(1n, 17n),
      jcc("ne", 28n),
      movRr(1n, 0n),
      addRr(0n, 1n),
      addRr(0n, 1n),
      label(28n),
      addRr(6n, 0n),
      movRr(1n, 4n),
      addRi(1n, 104n)
    ), 3n, 0n),
    jmp(25n)
  );
  return reverse(xaR5xVp8LpfPlaneOnto(xaR5xVp8P0RowOnto(xaR5xVp8RowReconOnto(xaR5xVp8RowResOnto(xaR5xVp8IdctOnto(xaR5xVp8ResOnto(xaAsm(a9, label(29n), movRm(0n, 4n, 64n), addRi(4n, 168n), ret()))))))));
}

/** Store 8 transposed V-chunk rows from xmm0..xmm7 as 8-byte movq at [rcx] (rcx = edge - 4; p3/q3 untouched -> 0 STLF!). */
export function xaR5xLpfVstoreMb(acc: unknown, r: unknown): unknown {
  if ((r >= 8n)) {
    return acc;
  } else {
    return xaR5xLpfVstoreMb(xaAsm(xaR5xMovqMx(acc, 1n, 0n, r), addRr(1n, 2n)), (r + 1n));
  }
}

/** Convert a list of byte integers (0..255) into a packed byte string for static data emission. */
// local
function xaR5xBytesStr(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaR5xBytesStr(tail(bs), cons(bytesByte(head(bs)), acc));
  }
}

/** Repeat byte `b` 16 times onto `acc` for static 128-bit SIMD constant tables. */
// local
function xaR5vRep16(b: unknown, k: unknown, acc: unknown): unknown {
  if ((k >= 16n)) {
    return acc;
  } else {
    return xaR5vRep16(b, (k + 1n), cons(b, acc));
  }
}

/** Build packed 128-bit-per-entry constant block from byte list `bs`. */
// local
function xaR5vLpfConstsStr(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return xaR5xBytesStr(reverse(acc), null);
  } else {
    return xaR5vLpfConstsStr(tail(bs), xaR5vRep16(head(bs), 0n, acc));
  }
}

/** Emit 256-byte SSSE3 `pshufb` mask table `Lr5pf_shuf`, 128-byte `Lr5v_lpf_consts`, and 16-byte `Lr5vf_fl16` into static data. */
export function xaR5xVp8P4ShufData(cmod: unknown): unknown {
  const __th_1 = cmod;
  const __th_2 = xaCmodEmitData([50n], __th_1);
  const __th_3 = xaCmodEmitData([0n, "Lr5pf_shuf"], __th_2);
  const __th_4 = xaCmodEmitData(
    [
      48n,
      xaR5xBytesStr([
        5n,
        6n,
        7n,
        8n,
        5n,
        6n,
        7n,
        8n,
        5n,
        6n,
        7n,
        8n,
        5n,
        6n,
        7n,
        8n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        3n,
        3n,
        3n,
        3n,
        2n,
        2n,
        2n,
        2n,
        1n,
        1n,
        1n,
        1n,
        0n,
        0n,
        0n,
        0n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        4n,
        5n,
        6n,
        7n,
        3n,
        4n,
        5n,
        6n,
        2n,
        3n,
        4n,
        5n,
        1n,
        2n,
        3n,
        4n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        4n,
        5n,
        6n,
        7n,
        3n,
        128n,
        128n,
        128n,
        2n,
        4n,
        5n,
        6n,
        5n,
        6n,
        7n,
        8n,
        128n,
        128n,
        128n,
        128n,
        128n,
        5n,
        6n,
        7n,
        128n,
        128n,
        128n,
        128n,
        6n,
        7n,
        8n,
        9n,
        7n,
        8n,
        9n,
        10n,
        8n,
        9n,
        10n,
        11n,
        9n,
        10n,
        11n,
        12n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        6n,
        7n,
        8n,
        9n,
        128n,
        128n,
        128n,
        10n,
        7n,
        8n,
        9n,
        11n,
        6n,
        7n,
        8n,
        9n,
        128n,
        128n,
        128n,
        128n,
        7n,
        8n,
        9n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        4n,
        5n,
        6n,
        128n,
        3n,
        128n,
        4n,
        128n,
        2n,
        128n,
        3n,
        128n,
        1n,
        128n,
        2n,
        4n,
        128n,
        128n,
        128n,
        3n,
        128n,
        4n,
        128n,
        2n,
        128n,
        3n,
        128n,
        1n,
        128n,
        2n,
        128n,
        128n,
        2n,
        128n,
        1n,
        128n,
        1n,
        128n,
        0n,
        128n,
        0n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        3n,
        128n,
        2n,
        128n,
        2n,
        128n,
        1n,
        128n,
        1n,
        128n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n
      ], null)
    ],
    __th_3
  );
  const __th_5 = xaCmodEmitData([0n, "Lr5v_lpf_consts"], __th_4);
  const __th_6 = xaCmodEmitData([48n, xaR5vLpfConstsStr([128n, 127n, 4n, 3n, 31n, 16n, 1n, 64n], null)], __th_5);
  const __th_7 = xaCmodEmitData([0n, "Lr5vf_fl16"], __th_6);
  const __th_8 = xaCmodEmitData(
    [
      48n,
      xaR5xBytesStr([4n, 6n, 6n, 2n, 37n, 39n, 39n, 35n, 69n, 71n, 71n, 67n, 101n, 103n, 103n, 99n], null)
    ],
    __th_7
  );
  const __th_9 = xaCmodEmitData([0n, "Lr5v_ntu_tab"], __th_8);
  return xaCmodEmitData(
    [
      48n,
      xaR5xBytesStr([
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        1n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        128n,
        1n,
        2n,
        4n,
        8n,
        16n,
        32n,
        64n,
        128n,
        1n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        11n,
        11n,
        11n,
        11n,
        11n,
        11n,
        11n,
        11n,
        11n,
        11n,
        11n,
        11n,
        11n,
        11n,
        11n,
        11n,
        4n,
        0n,
        4n,
        0n,
        4n,
        0n,
        4n,
        0n,
        4n,
        0n,
        4n,
        0n,
        4n,
        0n,
        4n,
        0n
      ], null)
    ],
    __th_9
  );
}

/** Dispatch R5 hand-assembled x86-64 SysV `x64-hw-leaf` routines by name (returns nil if not an R5 leaf). */
export function xaX64R5MediaLeafIr(fname: unknown): unknown {
  if (al_equal(fname, "rt_r5_png_unfilter_hw")) {
    return xaR5xPngUnfilterIr();
  } else if (al_equal(fname, "rt_r5_vp8l_xform_hw")) {
    return xaR5xVp8lXformIr();
  } else if (al_equal(fname, "rt_r5_idct8x8_hw")) {
    return xaR5xIdct8x8Ir();
  } else if (al_equal(fname, "rt_r5_fdct8x8_hw")) {
    return xaR5xFdct8x8Ir();
  } else if (al_equal(fname, "rt_r5_vp8_lpf_hw")) {
    return xaR5xVp8LpfIr();
  } else {
    return null;
  }
}

