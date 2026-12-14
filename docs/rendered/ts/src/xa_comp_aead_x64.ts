// [Alien pure view (ts) | 276 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_bytes(s: any): any { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out: number[] = [];
  for (const ch of s) {
    const c = ch.codePointAt(0)!;
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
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

/** Emit raw x86-64 instruction bytes onto an xa-asm accumulator. */
// local
function xaAeadEmitBytes(acc: unknown, bs: unknown): unknown {
  return xaAsm(acc, ascii(xaMdBytesLoop(bs, null)));
}

/** Store a list of 32-bit little-endian words to `[rsp + off]` using scratch GPR `tmp`. */
// local
function xaAeadStoreU32s(acc: unknown, tmp: unknown, off: unknown, ws: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    return xaAeadStoreU32s(xaAsm(acc, movRi(tmp, head(ws)), movMr32(4n, off, tmp)), tmp, (off + 4n), tail(ws));
  }
}

/** Materialize a 128-bit constant via instructions into `[rsp + off]` and load into `xmm` (clobbers `tmp`). */
// local
function xaAeadLoadXmm128(acc: unknown, xmm: unknown, tmp: unknown, off: unknown, ws: unknown): unknown {
  return xaAsm(xaAeadStoreU32s(acc, tmp, off, ws), movdquXm(xmm, 4n, off));
}

/** Emit `66 [REX] 0F opc2 ModRM` (e.g., pand=0xDB, por=0xEB). */
// local
function xaAeadSse2(acc: unknown, opc2: unknown, dst: unknown, src: unknown): unknown {
  const rex = xaMdRex(dst, src);
  const m = xaMdModrm(dst, src);
  return xaAeadEmitBytes(acc, ((rex === 0n) ? [102n, 15n, opc2, m] : [102n, rex, 15n, opc2, m]));
}

/** Emit `66 [REX] 0F 38 opc3 ModRM` (aesenc=0xDC, aesenclast=0xDD). */
// local
function xaAeadSse38(acc: unknown, opc3: unknown, dst: unknown, src: unknown): unknown {
  const rex = xaMdRex(dst, src);
  const m = xaMdModrm(dst, src);
  return xaAeadEmitBytes(acc, ((rex === 0n) ? [102n, 15n, 56n, opc3, m] : [102n, rex, 15n, 56n, opc3, m]));
}

/** Emit `66 [REX] 0F 3A opc3 ModRM imm8` (aeskeygenassist=0xDF, pclmulqdq=0x44). */
// local
function xaAeadSse3aImm(acc: unknown, opc3: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  const rex = xaMdRex(dst, src);
  const m = xaMdModrm(dst, src);
  return xaAeadEmitBytes(acc, ((rex === 0n) ? [102n, 15n, 58n, opc3, m, imm] : [102n, rex, 15n, 58n, opc3, m, imm]));
}

/** Emit `66 [REX.B] 0F opc /ext dst, imm8` (pslldq/psrldq/psllq/psrlq/psrad). */
// local
function xaAeadSseShift(acc: unknown, opc: unknown, ext: unknown, dst: unknown, imm: unknown): unknown {
  const rex = xaMdRex(0n, dst);
  const m = xaMdModrm(ext, dst);
  return xaAeadEmitBytes(acc, ((rex === 0n) ? [102n, 15n, opc, m, imm] : [102n, rex, 15n, opc, m, imm]));
}

/** Emit 3-byte VEX (L=1, pp=66, W=0) instruction with optional trailing imm8 (imm < 0 omits imm8). */
// local
function xaAeadVex256(acc: unknown, mmmmm: unknown, vvvv: unknown, opc: unknown, reg: unknown, rm: unknown, imm: unknown): unknown {
  const rInv = ((reg >= 8n) ? 0n : 128n);
  const bInv = ((rm >= 8n) ? 0n : 32n);
  const b1 = (rInv + 64n + bInv + mmmmm);
  const b2 = (((15n - vvvv) * 8n) + 5n);
  const m = xaMdModrm(reg, rm);
  return xaAeadEmitBytes(acc, ((imm < 0n) ? [196n, b1, b2, opc, m] : [196n, b1, b2, opc, m, imm]));
}

/** Emit `aesenc dst, src`. */
// local
function xaAeadAesenc(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaAeadSse38(acc, 220n, dst, src);
}

/** Emit `aesenclast dst, src`. */
// local
function xaAeadAesenclast(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaAeadSse38(acc, 221n, dst, src);
}

/** Emit `aeskeygenassist dst, src, imm8`. */
// local
function xaAeadAeskeygen(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaAeadSse3aImm(acc, 223n, dst, src, imm);
}

/** Emit `pclmulqdq dst, src, imm8`. */
// local
function xaAeadPclmul(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaAeadSse3aImm(acc, 68n, dst, src, imm);
}

/** Emit `pslldq dst, imm8` (byte shift left). */
// local
function xaAeadPslldq(acc: unknown, dst: unknown, imm: unknown): unknown {
  return xaAeadSseShift(acc, 115n, 7n, dst, imm);
}

/** Emit `psrldq dst, imm8` (byte shift right). */
// local
function xaAeadPsrldq(acc: unknown, dst: unknown, imm: unknown): unknown {
  return xaAeadSseShift(acc, 115n, 3n, dst, imm);
}

/** Emit `psllq dst, imm8` (64-bit lane shift left). */
// local
function xaAeadPsllq(acc: unknown, dst: unknown, imm: unknown): unknown {
  return xaAeadSseShift(acc, 115n, 6n, dst, imm);
}

/** Emit `psrlq dst, imm8` (64-bit lane shift right). */
// local
function xaAeadPsrlq(acc: unknown, dst: unknown, imm: unknown): unknown {
  return xaAeadSseShift(acc, 115n, 2n, dst, imm);
}

/** Emit `psrad dst, imm8` (32-bit lane arithmetic shift right). */
// local
function xaAeadPsrad(acc: unknown, dst: unknown, imm: unknown): unknown {
  return xaAeadSseShift(acc, 114n, 4n, dst, imm);
}

/** Emit `pand dst, src`. */
// local
function xaAeadPand(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaAeadSse2(acc, 219n, dst, src);
}

/** Emit `por dst, src`. */
// local
function xaAeadPor(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaAeadSse2(acc, 235n, dst, src);
}

/** Emit `vpshufd dst, src, imm8` (256-bit AVX2). */
// local
function xaAeadVpshufd(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaAeadVex256(acc, 1n, 0n, 112n, dst, src, imm);
}

/** Emit `vpslld dst, src, imm8` (256-bit AVX2). */
// local
function xaAeadVpslld(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaAeadVex256(acc, 1n, dst, 114n, 6n, src, imm);
}

/** Emit `vpsrld dst, src, imm8` (256-bit AVX2). */
// local
function xaAeadVpsrld(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaAeadVex256(acc, 1n, dst, 114n, 2n, src, imm);
}

/** Emit `vpor dst, src1, src2` (256-bit AVX2). */
// local
function xaAeadVpor(acc: unknown, dst: unknown, src1: unknown, src2: unknown): unknown {
  return xaAeadVex256(acc, 1n, src1, 235n, dst, src2, -1n);
}

/** Emit `vinserti128 dst, src1, xmm_src2, imm8`. */
// local
function xaAeadVinserti128(acc: unknown, dst: unknown, src1: unknown, src2: unknown, imm: unknown): unknown {
  return xaAeadVex256(acc, 3n, src1, 56n, dst, src2, imm);
}

/** Emit `vextracti128 xmm_dst, ymm_src, imm8`. */
// local
function xaAeadVextracti128(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaAeadVex256(acc, 3n, 0n, 57n, src, dst, imm);
}

/** Little-endian bytes of the displacement `v` as disp8 (`n` = 1) or disp32 (`n` = 4). */
// local
function xaAeadLe(v: unknown, n: unknown): unknown {
  if ((n === 1n)) {
    return [(v & 255n)];
  } else {
    return [(v & 255n), ((v >> 8n) & 255n), ((v >> 16n) & 255n), ((v >> 24n) & 255n)];
  }
}

/**
 * ModRM [+ SIB] + displacement bytes for `[base + disp]` with ModRM.reg = `reg` (disp8 = disp / `sc` when that is
 * exact and fits, else disp32; `sc` is the EVEX disp8*N scale, 1 otherwise; an rsp/r12 base takes the SIB byte 0x24,
 * and rbp/r13 never use the displacement-free mod 00 form).
 */
// local
function xaAeadMemopn(reg: unknown, base: unknown, disp: unknown, sc: unknown): unknown {
  const rm = al_mod(base, 8n);
  const q = al_div(disp, sc);
  const n = ((((q * sc) === disp) && (q >= -128n) && (q <= 127n)) ? 1n : 4n);
  const m = (((n === 1n) ? 64n : 128n) + (al_mod(reg, 8n) * 8n) + rm);
  const d = ((n === 1n) ? xaAeadLe(q, 1n) : xaAeadLe(disp, 4n));
  return cons(m, ((rm === 4n) ? cons(36n, d) : d));
}

/** ModRM [+ SIB] + displacement bytes for `[base + disp]` (legacy, VEX and GPR forms: unscaled disp8). */
// local
function xaAeadMemop(reg: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadMemopn(reg, base, disp, 1n);
}

/**
 * Emit a REX.W general-purpose instruction with opcode bytes `opcs`, ModRM.reg `reg`, a `[base + disp]` operand
 * and trailing bytes `tail` (an imm8 or nil).
 */
// local
function xaAeadGm(acc: unknown, opcs: unknown, reg: unknown, base: unknown, disp: unknown, tail_2: unknown): unknown {
  return xaAeadEmitBytes(acc, cons(
    (72n + ((reg >= 8n) ? 4n : 0n) + ((base >= 8n) ? 1n : 0n)),
    append(opcs, append(xaAeadMemop(reg, base, disp), tail_2))
  ));
}

/** Emit `mov r64, [base + disp]`. */
// local
function xaAeadLdq(acc: unknown, r: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadGm(acc, [139n], r, base, disp, null);
}

/** Emit `mov [base + disp], r64`. */
// local
function xaAeadStq(acc: unknown, base: unknown, disp: unknown, r: unknown): unknown {
  return xaAeadGm(acc, [137n], r, base, disp, null);
}

/** Emit `add r64, [base + disp]`. */
// local
function xaAeadAddqM(acc: unknown, r: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadGm(acc, [3n], r, base, disp, null);
}

/** Emit `adc r64, [base + disp]`. */
// local
function xaAeadAdcqM(acc: unknown, r: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadGm(acc, [19n], r, base, disp, null);
}

/** Emit `xor r64, [base + disp]`. */
// local
function xaAeadXorqM(acc: unknown, r: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadGm(acc, [51n], r, base, disp, null);
}

/** Emit `imul r64, [base + disp]` (low 64 bits of the product). */
// local
function xaAeadImulqM(acc: unknown, r: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadGm(acc, [15n, 175n], r, base, disp, null);
}

/** Emit `adc r64, imm8` (sign-extended imm8). */
// local
function xaAeadAdcRi8(acc: unknown, r: unknown, imm: unknown): unknown {
  return xaAeadEmitBytes(acc, [(72n + ((r >= 8n) ? 1n : 0n)), 131n, (208n + al_mod(r, 8n)), (imm & 255n)]);
}

/**
 * Emit a 3-byte VEX instruction: `l` = 0 (xmm) or 1 (ymm), `pp` (1 = 66, 2 = F3), map `mm` (1 = 0F, 2 = 0F38,
 * 3 = 0F3A), second source `v` (register 0 when unused), ModRM.reg `reg` and register `rm`; `imm` < 0 omits imm8.
 */
// local
function xaAeadVx(acc: unknown, l: unknown, pp: unknown, mm: unknown, v: unknown, opc: unknown, reg: unknown, rm: unknown, imm: unknown): unknown {
  const b1 = (((reg >= 8n) ? 0n : 128n) + 64n + ((rm >= 8n) ? 0n : 32n) + mm);
  const b2 = (((15n - v) * 8n) + (l * 4n) + pp);
  const m = xaMdModrm(reg, rm);
  return xaAeadEmitBytes(acc, ((imm < 0n) ? [196n, b1, b2, opc, m] : [196n, b1, b2, opc, m, imm]));
}

/** As `xa-aead-vx` with a `[base + disp]` memory operand in place of the register `rm`. */
// local
function xaAeadVxm(acc: unknown, l: unknown, pp: unknown, mm: unknown, v: unknown, opc: unknown, reg: unknown, base: unknown, disp: unknown, imm: unknown): unknown {
  const b1 = (((reg >= 8n) ? 0n : 128n) + 64n + ((base >= 8n) ? 0n : 32n) + mm);
  const b2 = (((15n - v) * 8n) + (l * 4n) + pp);
  return xaAeadEmitBytes(acc, cons(
    196n,
    cons(b1, cons(b2, cons(opc, append(xaAeadMemop(reg, base, disp), ((imm < 0n) ? null : [imm])))))
  ));
}

/** Emit `vmovdqu ymm, [base + disp]`. */
// local
function xaAeadYld(acc: unknown, y: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadVxm(acc, 1n, 2n, 1n, 0n, 111n, y, base, disp, -1n);
}

/** Emit `vmovdqu [base + disp], ymm`. */
// local
function xaAeadYst(acc: unknown, base: unknown, disp: unknown, y: unknown): unknown {
  return xaAeadVxm(acc, 1n, 2n, 1n, 0n, 127n, y, base, disp, -1n);
}

/** Emit `vpaddd ymm_dst, ymm_src, [base + disp]`. */
// local
function xaAeadYpadddM(acc: unknown, dst: unknown, src: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadVxm(acc, 1n, 1n, 1n, src, 254n, dst, base, disp, -1n);
}

/** Emit `vpxor ymm_dst, ymm_src, [base + disp]`. */
// local
function xaAeadYpxorM(acc: unknown, dst: unknown, src: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadVxm(acc, 1n, 1n, 1n, src, 239n, dst, base, disp, -1n);
}

/** Emit `vpshufb ymm_dst, ymm_src, [base + disp]`. */
// local
function xaAeadYpshufbM(acc: unknown, dst: unknown, src: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadVxm(acc, 1n, 1n, 2n, src, 0n, dst, base, disp, -1n);
}

/** Emit `vbroadcasti128 ymm, [base + disp]`. */
// local
function xaAeadYbcastM(acc: unknown, y: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadVxm(acc, 1n, 1n, 2n, 0n, 90n, y, base, disp, -1n);
}

/** Emit `vperm2i128 ymm_dst, ymm_src1, ymm_src2, imm8`. */
// local
function xaAeadVperm2i128(acc: unknown, dst: unknown, src1: unknown, src2: unknown, imm: unknown): unknown {
  return xaAeadVx(acc, 1n, 1n, 3n, src1, 70n, dst, src2, imm);
}

/** Emit EVEX `vprold ymm_dst, ymm_src, imm8` (AVX-512VL rotate left within 32-bit lanes; registers 0..15). */
// local
function xaAeadVprold(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaAeadEmitBytes(acc, [
    98n,
    (209n + ((src >= 8n) ? 0n : 32n)),
    (((15n - dst) * 8n) + 5n),
    40n,
    114n,
    (200n + al_mod(src, 8n)),
    imm
  ]);
}

/**
 * EVEX prefix bytes (62 P0 P1 P2, unmasked, no broadcast) for vector length `ll` (0 xmm, 1 ymm, 2 zmm), `pp`, map
 * `mm`, W bit `w`, second source `v` and ModRM.reg `reg` (registers 0..31); `rm` is a register, or a base GPR when
 * `mem` (EVEX.X stays set).
 */
export function xaAeadEvp(ll: unknown, pp: unknown, mm: unknown, w: unknown, v: unknown, reg: unknown, rm: unknown, mem: unknown): unknown {
  return [
    98n,
    ((((reg & 8n) === 0n) ? 128n : 0n) + ((al_truthy(mem) || (rm < 16n)) ? 64n : 0n) + (((rm & 8n) === 0n) ? 32n : 0n) + ((reg < 16n) ? 16n : 0n) + mm),
    ((w * 128n) + ((15n - (v & 15n)) * 8n) + 4n + pp),
    ((ll * 32n) + ((v < 16n) ? 8n : 0n))
  ];
}

/** Emit an EVEX register-form instruction (fields as in `xa-aead-evp`); `imm` < 0 omits imm8. */
// local
function xaAeadEv(acc: unknown, ll: unknown, pp: unknown, mm: unknown, w: unknown, v: unknown, opc: unknown, reg: unknown, rm: unknown, imm: unknown): unknown {
  return xaAeadEmitBytes(acc, append(
    xaAeadEvp(ll, pp, mm, w, v, reg, rm, null),
    cons(opc, cons(xaMdModrm(reg, rm), ((imm < 0n) ? null : [imm])))
  ));
}

/** As `xa-aead-ev` with a `[base + disp]` operand whose disp8 is compressed by the memory operand size `n`. */
// local
function xaAeadEvm(acc: unknown, ll: unknown, pp: unknown, mm: unknown, w: unknown, v: unknown, opc: unknown, reg: unknown, base: unknown, disp: unknown, n: unknown, imm: unknown): unknown {
  return xaAeadEmitBytes(acc, append(
    xaAeadEvp(ll, pp, mm, w, v, reg, base, true),
    cons(opc, append(xaAeadMemopn(reg, base, disp, n), ((imm < 0n) ? null : [imm])))
  ));
}

/**
 * Emit a 512-bit EVEX.66 register-form `dst <- a op b` in map `mm` with W bit `w` (vpxord, vpaddd, vpshufb, vaesenc,
 * vpclmulqdq, vpternlogq, vshufi64x2).
 */
// local
function xaAeadZ3(acc: unknown, mm: unknown, w: unknown, opc: unknown, dst: unknown, a: unknown, b: unknown, imm: unknown): unknown {
  return xaAeadEv(acc, 2n, 1n, mm, w, a, opc, dst, b, imm);
}

/** Emit `vmovdqu64 zmm, [base + disp]`. */
// local
function xaAeadZld(acc: unknown, z: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadEvm(acc, 2n, 2n, 1n, 1n, 0n, 111n, z, base, disp, 64n, -1n);
}

/** Emit `vmovdqu64 [base + disp], zmm`. */
// local
function xaAeadZst(acc: unknown, base: unknown, disp: unknown, z: unknown): unknown {
  return xaAeadEvm(acc, 2n, 2n, 1n, 1n, 0n, 127n, z, base, disp, 64n, -1n);
}

/** Emit `vpxord zmm_dst, zmm_a, zmm_b`. */
// local
function xaAeadZxor(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaAeadZ3(acc, 1n, 0n, 239n, dst, a, b, -1n);
}

/** Emit `vbroadcasti32x4 zmm, [rsp + off]` (the 16 bytes into all 4 lanes). */
// local
function xaAeadZbcast(acc: unknown, z: unknown, off: unknown): unknown {
  return xaAeadEvm(acc, 2n, 1n, 2n, 0n, 0n, 90n, z, 4n, off, 16n, -1n);
}

/** Emit BMI2 `mulx hi, lo, src` (hi:lo = rdx * src, flags untouched). */
// local
function xaAeadMulx(acc: unknown, hi: unknown, lo: unknown, src: unknown): unknown {
  return xaAeadEmitBytes(acc, [
    196n,
    (((hi >= 8n) ? 0n : 128n) + 64n + ((src >= 8n) ? 0n : 32n) + 2n),
    (128n + ((15n - lo) * 8n) + 3n),
    246n,
    xaMdModrm(hi, src)
  ]);
}

/** Emit BMI2 `mulx hi, lo, [base + disp]`. */
// local
function xaAeadMulxM(acc: unknown, hi: unknown, lo: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadEmitBytes(acc, cons(
    196n,
    cons(
      (((hi >= 8n) ? 0n : 128n) + 64n + ((base >= 8n) ? 0n : 32n) + 2n),
      cons((128n + ((15n - lo) * 8n) + 3n), cons(246n, xaAeadMemop(hi, base, disp)))
    )
  ));
}

/** Emit `vzeroall` (clears every ymm register, including key and keystream material). */
// local
function xaAeadVzeroall(acc: unknown): unknown {
  return xaAeadEmitBytes(acc, [197n, 252n, 119n]);
}

/** Store `n` zero 16-byte words (xmm1 must be zero) from `[rsp + off]` with legacy SSE stores. */
// local
function xaAeadWipe16(acc: unknown, off: unknown, n: unknown): unknown {
  if ((n === 0n)) {
    return acc;
  } else {
    return xaAeadWipe16(xaAsm(acc, movdquMx(4n, off, 1n)), (off + 16n), (n - 1n));
  }
}

/** Zero xmm`i`..xmm15 with legacy `pxor` (no AVX requirement). */
// local
function xaAeadZeroXmms(acc: unknown, i: unknown): unknown {
  if ((i > 15n)) {
    return acc;
  } else {
    return xaAeadZeroXmms(xaAsm(acc, pxorXx(i, i)), (i + 1n));
  }
}

/** Store `n` zero ymm words (ymm0 must be zero) from `[rsp + off]`, wiping a stack frame region. */
// local
function xaAeadWipeFrame(acc: unknown, off: unknown, n: unknown): unknown {
  if ((n === 0n)) {
    return acc;
  } else {
    return xaAeadWipeFrame(xaAeadYst(acc, 4n, off, 0n), (off + 32n), (n - 1n));
  }
}

/**
 * Emit `rt_aead_hw_probe(rdi=dummy) -> rax=flags` (bit layout above; 1 = portable only).
 * `ALIEN_NO_HW_AEAD=1` forces 1, `=2` clears bits 3, 4, 6 and 7 (4-block AES-NI / AVX2 leaves), `=3` clears bits
 * 6 and 7 (no 512-bit VAES/IFMA loops), and `=4` clears only bit 7 (AVX-512 vpmuludq instead of IFMA).
 */
// local
function xaRtAeadProbeOnto(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_aead_hw_probe"),
    movRi(7n, -1n),
    movRrip(8n, "rt_cli_envp"),
    cmpRi(8n, 0n),
    jcc("e", ".Laead_probe_cpuid"),
    subRi(4n, 24n),
    movRi(0n, 1162431553n),
    movMr32(4n, 0n, 0n),
    movRi(0n, 1330536270n),
    movMr32(4n, 4n, 0n),
    movRi(0n, 1599555679n),
    movMr32(4n, 8n, 0n),
    movRi(0n, 1145128257n),
    movMr32(4n, 12n, 0n),
    movRi(0n, 61n),
    movMr8(4n, 16n, 0n),
    label(".Laead_env_lp"),
    movRm(9n, 8n, 0n),
    cmpRi(9n, 0n),
    jcc("e", ".Laead_env_none"),
    addRi(8n, 8n),
    movRr(10n, 4n),
    movRi(11n, 17n),
    label(".Laead_env_cmp"),
    cmpRi(11n, 0n),
    jcc("e", ".Laead_env_hit"),
    movzxRm8(0n, 9n, 0n),
    movzxRm8(2n, 10n, 0n),
    cmpRr(0n, 2n),
    jcc("ne", ".Laead_env_lp"),
    addRi(9n, 1n),
    addRi(10n, 1n),
    subRi(11n, 1n),
    jmp(".Laead_env_cmp"),
    label(".Laead_env_hit"),
    movzxRm8(0n, 9n, 0n),
    cmpRi(0n, 0n),
    jcc("e", ".Laead_env_lp"),
    movzxRm8(10n, 9n, 1n),
    cmpRi(10n, 0n),
    jcc("ne", ".Laead_env_lp"),
    cmpRi(0n, 49n),
    jcc("e", ".Laead_env_sw"),
    movRi(7n, -193n),
    cmpRi(0n, 51n),
    jcc("e", ".Laead_env_none"),
    movRi(7n, -129n),
    cmpRi(0n, 52n),
    jcc("e", ".Laead_env_none"),
    movRi(7n, -1n),
    cmpRi(0n, 50n),
    jcc("ne", ".Laead_env_lp"),
    movRi(7n, -217n),
    jmp(".Laead_env_none"),
    label(".Laead_env_sw"),
    addRi(4n, 24n),
    movRi(0n, 1n),
    ret(),
    label(".Laead_env_none"),
    addRi(4n, 24n),
    label(".Laead_probe_cpuid"),
    push(3n),
    movRi(8n, 1n),
    movRi(0n, 1n),
    xorRr(1n, 1n),
    cpuid(),
    movRr(9n, 1n),
    movRr(10n, 9n),
    andRi(10n, 33554946n),
    cmpRi(10n, 33554946n),
    jcc("ne", ".Laead_probe_chk_avx2"),
    orRi(8n, 2n),
    label(".Laead_probe_chk_avx2"),
    movRr(10n, 9n),
    andRi(10n, 402653184n),
    cmpRi(10n, 402653184n),
    jcc("ne", ".Laead_probe_done"),
    xorRr(1n, 1n),
    xgetbv(),
    movRr(11n, 0n),
    andRi(0n, 6n),
    cmpRi(0n, 6n),
    jcc("ne", ".Laead_probe_done"),
    xorRr(0n, 0n),
    cpuid(),
    cmpRi(0n, 7n),
    jcc("b", ".Laead_probe_done"),
    movRi(0n, 7n),
    xorRr(1n, 1n),
    cpuid(),
    testRi(3n, 32n),
    jcc("e", ".Laead_probe_done"),
    orRi(8n, 4n),
    movRr(10n, 1n),
    andRi(10n, 1536n),
    cmpRi(10n, 1536n),
    jcc("ne", ".Laead_probe_avx512"),
    testRi(8n, 2n),
    jcc("e", ".Laead_probe_avx512"),
    orRi(8n, 8n),
    label(".Laead_probe_avx512"),
    movRi(9n, 2147549440n),
    movRr(10n, 3n),
    andRr(10n, 9n),
    cmpRr(10n, 9n),
    jcc("ne", ".Laead_probe_done"),
    andRi(11n, 230n),
    cmpRi(11n, 230n),
    jcc("ne", ".Laead_probe_done"),
    orRi(8n, 16n),
    testRi(3n, 2097152n),
    jcc("e", ".Laead_probe_bw"),
    orRi(8n, 128n),
    label(".Laead_probe_bw"),
    testRi(3n, 1073741824n),
    jcc("e", ".Laead_probe_done"),
    testRi(8n, 8n),
    jcc("e", ".Laead_probe_done"),
    orRi(8n, 64n),
    label(".Laead_probe_done"),
    andRr(8n, 7n),
    xorRr(11n, 11n),
    pop(3n),
    movRr(0n, 8n),
    ret()
  );
}

/**
 * Expand one AES round key into xmm `dst` from lane `shuf` of aeskeygenassist(`src`, rcon) and store it to
 * `[rsp + off]` (clobbers xmm1, xmm2). AES-128 uses dst = src = xmm0 with lane 0xFF.
 */
// local
function xaAeadRkStep(acc: unknown, dst: unknown, src: unknown, rcon: unknown, shuf: unknown, off: unknown): unknown {
  const a1 = xaAeadAeskeygen(acc, 1n, src, rcon);
  const a2 = xaAsm(a1, pshufdXxi(1n, 1n, shuf), movdqaXx(2n, dst));
  const a3 = xaAeadPslldq(a2, 2n, 4n);
  const a4 = xaAsm(a3, pxorXx(dst, 2n));
  const a5 = xaAeadPslldq(a4, 2n, 4n);
  const a6 = xaAsm(a5, pxorXx(dst, 2n));
  const a7 = xaAeadPslldq(a6, 2n, 4n);
  return xaAsm(a7, pxorXx(dst, 2n), pxorXx(dst, 1n), movdquMx(4n, off, dst));
}

/** Expand AES-128 round keys 1..10 from `xmm0` (key) into `[rsp + 16..175]`. */
// local
function xaAeadAes128ExpandLoop(acc: unknown, rcons: unknown, off: unknown): unknown {
  if ((rcons === null)) {
    return acc;
  } else {
    return xaAeadAes128ExpandLoop(xaAeadRkStep(acc, 0n, 0n, head(rcons), 255n, off), tail(rcons), (off + 16n));
  }
}

/** Emit AES-128 key expansion from `[rdi]` (key_ptr) into `[rsp + 0..175]`. */
// local
function xaAeadAes128ExpandOnto(acc: unknown): unknown {
  return xaAeadAes128ExpandLoop(xaAsm(acc, movdquXm(0n, 7n, 0n), movdquMx(4n, 0n, 0n)), [1n, 2n, 4n, 8n, 16n, 32n, 64n, 128n, 27n, 54n], 16n);
}

/**
 * Expand AES-256 round-key pairs into `[rsp + off]`: even keys take SubWord(RotWord) + rcon of xmm3's last word,
 * odd keys take SubWord of xmm0's last word (FIPS 197 section 5.2, Nk = 8).
 */
// local
function xaAeadAes256ExpandLoop(acc: unknown, rcons: unknown, off: unknown): unknown {
  const a1 = xaAeadRkStep(acc, 0n, 3n, head(rcons), 255n, off);
  if ((tail(rcons) === null)) {
    return a1;
  } else {
    return xaAeadAes256ExpandLoop(xaAeadRkStep(a1, 3n, 0n, 0n, 170n, (off + 16n)), tail(rcons), (off + 32n));
  }
}

/** Emit AES-256 key expansion from `[rdi]` (32-byte key_ptr) into `[rsp + 0..239]`. */
// local
function xaAeadAes256ExpandOnto(acc: unknown): unknown {
  return xaAeadAes256ExpandLoop(xaAsm(acc, movdquXm(0n, 7n, 0n), movdquXm(3n, 7n, 16n), movdquMx(4n, 0n, 0n), movdquMx(4n, 16n, 3n)), [1n, 2n, 4n, 8n, 16n, 32n, 64n], 32n);
}

/** Emit the AES-128 (`nr` = 10) or AES-256 (`nr` = 14) key schedule from `[rdi]` into `[rsp + 0 .. 16 * nr + 15]`. */
// local
function xaAeadExpandOnto(acc: unknown, nr: unknown): unknown {
  if ((nr === 14n)) {
    return xaAeadAes256ExpandOnto(acc);
  } else {
    return xaAeadAes128ExpandOnto(acc);
  }
}

/** Apply the remaining AES rounds to `xmm_blk` using round keys at `[rsp + rk-off .. last]` (clobbers xmm15). */
// local
function xaAeadEnc1Loop(acc: unknown, blk: unknown, rkOff: unknown, last: unknown): unknown {
  if ((rkOff === last)) {
    return xaAeadAesenclast(xaAsm(acc, movdquXm(15n, 4n, last)), blk, 15n);
  } else {
    return xaAeadEnc1Loop(xaAeadAesenc(xaAsm(acc, movdquXm(15n, 4n, rkOff)), blk, 15n), blk, (rkOff + 16n), last);
  }
}

/** Encrypt 1 block in `xmm_blk` with `nr` rounds using round keys at `[rsp + 0..]`. */
// local
function xaAeadEnc1(acc: unknown, blk: unknown, nr: unknown): unknown {
  return xaAeadEnc1Loop(xaAsm(acc, movdquXm(15n, 4n, 0n), pxorXx(blk, 15n)), blk, 16n, (nr * 16n));
}

/** Apply the remaining AES rounds to 4 independent blocks in `xmm0..xmm3` (4 aesenc chains in flight, clobbers xmm15). */
// local
function xaAeadEnc4Loop(acc: unknown, rkOff: unknown, last: unknown): unknown {
  if ((rkOff === last)) {
    const a0 = xaAsm(acc, movdquXm(15n, 4n, last));
    const a1 = xaAeadAesenclast(a0, 0n, 15n);
    const a2 = xaAeadAesenclast(a1, 1n, 15n);
    const a3 = xaAeadAesenclast(a2, 2n, 15n);
    return xaAeadAesenclast(a3, 3n, 15n);
  } else {
    const a0 = xaAsm(acc, movdquXm(15n, 4n, rkOff));
    const a1 = xaAeadAesenc(a0, 0n, 15n);
    const a2 = xaAeadAesenc(a1, 1n, 15n);
    const a3 = xaAeadAesenc(a2, 2n, 15n);
    const a4 = xaAeadAesenc(a3, 3n, 15n);
    return xaAeadEnc4Loop(a4, (rkOff + 16n), last);
  }
}

/** Encrypt 4 blocks in `xmm0..xmm3` with `nr` rounds using round keys at `[rsp + 0..]`. */
// local
function xaAeadEnc4(acc: unknown, nr: unknown): unknown {
  return xaAeadEnc4Loop(xaAsm(
    acc,
    movdquXm(15n, 4n, 0n),
    pxorXx(0n, 15n),
    pxorXx(1n, 15n),
    pxorXx(2n, 15n),
    pxorXx(3n, 15n)
  ), 16n, (nr * 16n));
}

/** Encrypt 1 block in `xmm_blk` with AES-128 round keys at `[base + off..last]` (clobbers xmm15). */
// local
function xaAeadEnc1BaseLoop(acc: unknown, base: unknown, blk: unknown, off: unknown, last: unknown): unknown {
  const a0 = xaAsm(acc, movdquXm(15n, base, off));
  const a1 = ((off === last) ? xaAeadAesenclast(a0, blk, 15n) : xaAeadAesenc(a0, blk, 15n));
  if ((off === last)) {
    return a1;
  } else {
    return xaAeadEnc1BaseLoop(a1, base, blk, (off + 16n), last);
  }
}

/**
 * Emit `rt_aead_aes128_ecb_hw(rdi=ctx) -> 0`: ctx = {key_ptr, in_ptr, out_ptr, cache_ptr, cache_mode}.
 * On cache HIT (cache_mode == 2), encrypts directly from `[cache_ptr + 64..224]` with zero stack frame or key expansion.
 */
// local
function xaRtAeadEcbOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_aead_aes128_ecb_hw"),
    movRr(8n, 7n),
    movRm(0n, 8n, 32n),
    cmpRi(0n, 2n),
    jcc("ne", ".Lecb_slow"),
    movRm(10n, 8n, 24n),
    movRm(6n, 8n, 8n),
    movRm(2n, 8n, 16n),
    movdquXm(3n, 6n, 0n),
    movdquXm(15n, 10n, 64n),
    pxorXx(3n, 15n)
  );
  const a1 = xaAsm(
    xaAeadEnc1BaseLoop(a0, 10n, 3n, 80n, 224n),
    movdquMx(2n, 0n, 3n),
    pxorXx(3n, 3n),
    pxorXx(15n, 15n),
    xorRr(0n, 0n),
    ret(),
    label(".Lecb_slow"),
    subRi(4n, 184n),
    movRm(7n, 8n, 0n)
  );
  const a2 = xaAsm(
    xaAeadAes128ExpandOnto(a1),
    movRm(0n, 8n, 32n),
    cmpRi(0n, 1n),
    jcc("ne", ".Lecb_enc"),
    movRm(10n, 8n, 24n)
  );
  const a3 = xaAsm(
    xaAeadGcmCopy16(a2, 10n, 64n, 4n, 0n, 11n),
    label(".Lecb_enc"),
    movRm(6n, 8n, 8n),
    movdquXm(3n, 6n, 0n)
  );
  const a4 = xaAeadEnc1(a3, 3n, 10n);
  return xaAsm(
    xaAeadZeroXmms(xaAeadWipe16(xaAsm(a4, movRm(2n, 8n, 16n), movdquMx(2n, 0n, 3n), pxorXx(1n, 1n)), 0n, 11n), 0n),
    addRi(4n, 184n),
    xorRr(0n, 0n),
    ret()
  );
}

/**
 * Reduce the 256-bit product [xmm13 : xmm12] modulo the reflected GCM polynomial (xmm7) into xmm10
 * with two PCLMULQDQ folds (clobbers xmm12, xmm14).
 */
// local
function xaAeadGhashReduce(acc: unknown): unknown {
  const a8 = xaAsm(acc, movdqaXx(14n, 12n));
  const a9 = xaAeadPclmul(a8, 14n, 7n, 0n);
  const a10 = xaAsm(a9, pshufdXxi(12n, 12n, 78n), pxorXx(12n, 14n), movdqaXx(14n, 12n));
  const a11 = xaAeadPclmul(a10, 14n, 7n, 0n);
  return xaAsm(a11, pshufdXxi(12n, 12n, 78n), pxorXx(12n, 14n), movdqaXx(10n, 13n), pxorXx(10n, 12n));
}

/**
 * Fold the accumulated Karatsuba middle (xmm14, before the lo/hi correction) into [xmm13 : xmm12], then reduce
 * into xmm10 (clobbers xmm12..xmm15). Reduction is linear, so 4 accumulated products need only one fold.
 */
// local
function xaAeadGhashFold(acc: unknown): unknown {
  const a4 = xaAsm(acc, pxorXx(14n, 12n), pxorXx(14n, 13n), movdqaXx(15n, 14n));
  const a5 = xaAeadPslldq(a4, 15n, 8n);
  const a6 = xaAeadPsrldq(a5, 14n, 8n);
  return xaAeadGhashReduce(xaAsm(a6, pxorXx(12n, 15n), pxorXx(13n, 14n)));
}

/**
 * Emit reflected GF(2^128) multiply-reduce: xmm10 = GHASH_mul(xmm10, xmm8=H1, xmm9=H_mid, xmm7=poly).
 * Clobbers xmm12, xmm13, xmm14, xmm15.
 */
// local
function xaAeadGhashMul(acc: unknown): unknown {
  const a0 = xaAsm(acc, movdqaXx(12n, 10n), movdqaXx(13n, 10n), pshufdXxi(14n, 10n, 78n), pxorXx(14n, 10n));
  const a1 = xaAeadPclmul(a0, 12n, 8n, 0n);
  const a2 = xaAeadPclmul(a1, 13n, 8n, 17n);
  const a3 = xaAeadPclmul(a2, 14n, 9n, 0n);
  return xaAeadGhashFold(a3);
}

/**
 * Emit `H1 = (H_ref << 1) mod P_r` from `xmm8 = H_ref`, and `xmm9 = pshufd(H1, 0x4E) ^ H1`.
 * Clobbers xmm12, xmm13, xmm14 and the `[rsp + 256]` scratch.
 */
// local
function xaAeadGhashInitH(acc: unknown): unknown {
  const a0 = xaAsm(acc, pshufdXxi(12n, 8n, 255n));
  const a1 = xaAeadPsrad(a0, 12n, 31n);
  const a2 = xaAsm(a1, movdqaXx(13n, 8n), movdqaXx(14n, 8n));
  const a3 = xaAeadPsllq(a2, 13n, 1n);
  const a4 = xaAeadPsrlq(a3, 14n, 63n);
  const a5 = xaAeadPslldq(a4, 14n, 8n);
  const a6 = xaAeadPor(a5, 13n, 14n);
  const a7 = xaAeadLoadXmm128(a6, 14n, 0n, 256n, [1n, 0n, 0n, 3254779904n]);
  const a8 = xaAeadPand(a7, 12n, 14n);
  return xaAsm(a8, movdqaXx(8n, 13n), pxorXx(8n, 12n), pshufdXxi(9n, 8n, 78n), pxorXx(9n, 8n));
}

/** Store xmm10 as H^k' at `[rsp + hoff]` and its Karatsuba middle at `[rsp + hoff + 64]` (clobbers xmm12). */
// local
function xaAeadStoreHpow(acc: unknown, hoff: unknown): unknown {
  return xaAsm(
    acc,
    movdquMx(4n, hoff, 10n),
    pshufdXxi(12n, 10n, 78n),
    pxorXx(12n, 10n),
    movdquMx(4n, (hoff + 64n), 12n)
  );
}

/** Precompute H^1'..H^4' (H^(k+1)' = GHASH_mul(H^k', H)) and their Karatsuba middles into `[rsp + 320..447]`. */
// local
function xaAeadGcmHpowersOnto(acc: unknown): unknown {
  const a0 = xaAsm(acc, movdquMx(4n, 320n, 8n), movdquMx(4n, 384n, 9n), movdqaXx(10n, 8n));
  const a1 = xaAeadStoreHpow(xaAeadGhashMul(a0), 336n);
  const a2 = xaAeadStoreHpow(xaAeadGhashMul(a1), 352n);
  return xaAeadStoreHpow(xaAeadGhashMul(a2), 368n);
}

/** Emit GHASH feed of a single 16-byte big-endian block in `xmm_blk` into `xmm10` (clobbers xmm_blk, xmm12..15). */
// local
function xaAeadGhashBlock(acc: unknown, blk: unknown): unknown {
  return xaAeadGhashMul(xaAsm(acc, pshufbXx(blk, 6n), pxorXx(10n, blk)));
}

/**
 * Accumulate the Karatsuba partial products of byte-swapped `xmm_blk` times H^k' (`[rsp + hoff]`, middle at
 * `[rsp + moff]`) into lo/hi/mid xmm12/xmm13/xmm14; `first` initializes them (clobbers xmm_blk, xmm4, xmm5, xmm15).
 */
// local
function xaAeadGhashAcc(acc: unknown, blk: unknown, hoff: unknown, moff: unknown, first: unknown): unknown {
  const a0 = xaAsm(acc, movdquXm(15n, 4n, hoff), movdqaXx(4n, blk), movdqaXx(5n, blk));
  const a1 = xaAeadPclmul(xaAeadPclmul(a0, 4n, 15n, 0n), 5n, 15n, 17n);
  const a2 = xaAsm(a1, pshufdXxi(15n, blk, 78n), pxorXx(15n, blk), movdquXm(blk, 4n, moff));
  const a3 = xaAeadPclmul(a2, 15n, blk, 0n);
  if (al_truthy(first)) {
    return xaAsm(a3, movdqaXx(12n, 4n), movdqaXx(13n, 5n), movdqaXx(14n, 15n));
  } else {
    return xaAsm(a3, pxorXx(12n, 4n), pxorXx(13n, 5n), pxorXx(14n, 15n));
  }
}

/**
 * Emit aggregated 4-block GHASH of big-endian blocks in `xmm0..xmm3`:
 * X = (X ^ C0) * H^4 ^ C1 * H^3 ^ C2 * H^2 ^ C3 * H with a single reduction (clobbers xmm0..xmm5, xmm12..xmm15).
 */
// local
function xaAeadGhash4(acc: unknown): unknown {
  const a0 = xaAsm(acc, pshufbXx(0n, 6n), pshufbXx(1n, 6n), pshufbXx(2n, 6n), pshufbXx(3n, 6n), pxorXx(0n, 10n));
  const a1 = xaAeadGhashAcc(a0, 0n, 368n, 432n, true);
  const a2 = xaAeadGhashAcc(a1, 1n, 352n, 416n, null);
  const a3 = xaAeadGhashAcc(a2, 2n, 336n, 400n, null);
  const a4 = xaAeadGhashAcc(a3, 3n, 320n, 384n, null);
  return xaAeadGhashFold(a4);
}

/**
 * GHASH a zero-padded remainder (rsi=src, rcx=1..15). Exact 5/12-byte AAD loads pack in registers and may clobber xmm1.
 * The generic path uses `[rsp+256..271]`. Callers must not rely on the input cursor advancing.
 */
// local
function xaAeadGhashPartial(acc: unknown, lblPfx: unknown, fastAadP: unknown): unknown {
  const a0 = (
    al_truthy(fastAadP)
      ? xaAsm(
        acc,
        cmpRi(1n, 12n),
        jcc("e", (lblPfx + "_12")),
        cmpRi(1n, 5n),
        jcc("ne", (lblPfx + "_cp")),
        movRm32(0n, 6n, 0n),
        movzxRm8(2n, 6n, 4n),
        shlRi(2n, 32n),
        orRr(0n, 2n),
        movqXr(0n, 0n),
        jmp((lblPfx + "_gh")),
        label((lblPfx + "_cp"))
      )
      : acc
  );
  const a1 = xaAsm(
    a0,
    pxorXx(0n, 0n),
    movdquMx(4n, 256n, 0n),
    xorRr(2n, 2n),
    label((lblPfx + "_cpl")),
    movzxRm8(0n, 6n, 0n),
    movRr(10n, 4n),
    addRi(10n, 256n),
    addRr(10n, 2n),
    movMr8(10n, 0n, 0n),
    addRi(6n, 1n),
    addRi(2n, 1n),
    cmpRr(2n, 1n),
    jcc("b", (lblPfx + "_cpl")),
    movdquXm(0n, 4n, 256n)
  );
  const a2 = (
    al_truthy(fastAadP)
      ? xaAsm(
        xaAeadSse2(xaAeadEmitBytes(xaAsm(a1, jmp((lblPfx + "_gh")), label((lblPfx + "_12"))), [243n, 15n, 126n, 6n, 102n, 15n, 110n, 78n, 8n]), 108n, 0n, 1n),
        label((lblPfx + "_gh"))
      )
      : a1
  );
  return xaAeadGhashBlock(a2, 0n);
}

/** Emit `vaesenc ymm, ymm, [rsp + off]` (`last` selects vaesenclast). */
// local
function xaAeadYaesM(acc: unknown, y: unknown, off: unknown, last: unknown): unknown {
  return xaAeadVxm(acc, 1n, 1n, 2n, y, (al_truthy(last) ? 221n : 220n), y, 4n, off, -1n);
}

/** Emit `vpclmulqdq ymm_dst, ymm_src, [rsp + off], imm8`. */
// local
function xaAeadYclmulM(acc: unknown, dst: unknown, src: unknown, off: unknown, imm: unknown): unknown {
  return xaAeadVxm(acc, 1n, 1n, 3n, src, 68n, dst, 4n, off, imm);
}

/** Emit a VEX.128 `vpxor xmm_dst, xmm_a, xmm_b` (zeroes the upper lane of the destination). */
// local
function xaAeadXvpxor(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaAeadVx(acc, 0n, 1n, 1n, a, 239n, dst, b, -1n);
}

/** Apply AES rounds r..nr to ymm0..ymm3 with the broadcast round keys at `[rsp + 448 + 32 r]`. */
// local
function xaAeadYenc4Loop(acc: unknown, r: unknown, nr: unknown): unknown {
  const off = (448n + (32n * r));
  const lst = al_bool((r === nr));
  const a0 = xaAeadYaesM(xaAeadYaesM(xaAeadYaesM(xaAeadYaesM(acc, 0n, off, lst), 1n, off, lst), 2n, off, lst), 3n, off, lst);
  if (al_truthy(lst)) {
    return a0;
  } else {
    return xaAeadYenc4Loop(a0, (r + 1n), nr);
  }
}

/** Encrypt the 8 counter blocks in ymm0..ymm3 with `nr` rounds (round 0 is the key whitening XOR). */
// local
function xaAeadYenc4(acc: unknown, nr: unknown): unknown {
  return xaAeadYenc4Loop(xaAeadYpxorM(xaAeadYpxorM(xaAeadYpxorM(xaAeadYpxorM(acc, 0n, 0n, 4n, 448n), 1n, 1n, 4n, 448n), 2n, 2n, 4n, 448n), 3n, 3n, 4n, 448n), 1n, nr);
}

/**
 * Accumulate the 4 carry-less products of block pair ymm `c` by H pair slot `j` into lo ymm12, hi ymm13 and middle
 * ymm14 (`first` initializes them; temporary ymm15, and `c` is consumed).
 */
// local
function xaAeadYghashAcc(acc: unknown, c: unknown, j: unknown, first: unknown): unknown {
  const off = (928n + (32n * j));
  if (al_truthy(first)) {
    return xaAsm(
      xaAeadYclmulM(xaAeadYclmulM(xaAeadYclmulM(xaAeadYclmulM(acc, 12n, c, off, 0n), 13n, c, off, 17n), 14n, c, off, 1n), 15n, c, off, 16n),
      vpxorYyy(14n, 14n, 15n)
    );
  } else {
    const a0 = xaAsm(xaAeadYclmulM(acc, 15n, c, off, 0n), vpxorYyy(12n, 12n, 15n));
    const a1 = xaAsm(xaAeadYclmulM(a0, 15n, c, off, 17n), vpxorYyy(13n, 13n, 15n));
    const a2 = xaAsm(xaAeadYclmulM(a1, 15n, c, off, 1n), vpxorYyy(14n, 14n, 15n));
    return xaAsm(xaAeadYclmulM(a2, c, c, off, 16n), vpxorYyy(14n, 14n, c));
  }
}

/** Fold the two 128-bit lanes of ymm `r` into xmm `r` (VEX.128, temporary xmm15). */
// local
function xaAeadYfoldLanes(acc: unknown, r: unknown): unknown {
  return xaAeadXvpxor(xaAeadVextracti128(acc, 15n, r, 1n), r, r, 15n);
}

/**
 * Emit the aggregated 8-block GHASH of the big-endian block pairs in ymm `c0`..`c3` (memory order) into xmm10:
 * X = (X ^ C0) * H^8 ^ C1 * H^7 ^ ... ^ C7 * H. The block products do not depend on X; X * H^8 is added after the
 * lane fold, so the loop-carried chain is one 128-bit multiply plus the reduction. VEX-encoded throughout.
 */
// local
function xaAeadYghash8(acc: unknown, c0: unknown, c1: unknown, c2: unknown, c3: unknown): unknown {
  const a0 = xaAeadYpshufbM(xaAeadYpshufbM(xaAeadYpshufbM(xaAeadYpshufbM(acc, c0, c0, 4n, 1216n), c1, c1, 4n, 1216n), c2, c2, 4n, 1216n), c3, c3, 4n, 1216n);
  const a1 = xaAeadYghashAcc(xaAeadYghashAcc(a0, c0, 0n, true), c1, 1n, null);
  const a2 = xaAeadYghashAcc(xaAeadYghashAcc(a1, c2, 2n, null), c3, 3n, null);
  const a3 = xaAeadYfoldLanes(xaAeadYfoldLanes(xaAeadYfoldLanes(a2, 12n), 13n), 14n);
  const a4 = xaAeadXvpxor(xaAeadVxm(a3, 0n, 1n, 3n, 10n, 68n, 15n, 4n, 928n, 0n), 12n, 12n, 15n);
  const a5 = xaAeadXvpxor(xaAeadVxm(a4, 0n, 1n, 3n, 10n, 68n, 15n, 4n, 928n, 17n), 13n, 13n, 15n);
  const a6 = xaAeadXvpxor(xaAeadVxm(a5, 0n, 1n, 3n, 10n, 68n, 15n, 4n, 928n, 1n), 14n, 14n, 15n);
  const a7 = xaAeadXvpxor(xaAeadVxm(a6, 0n, 1n, 3n, 10n, 68n, 15n, 4n, 928n, 16n), 14n, 14n, 15n);
  const a8 = xaAeadXvpxor(xaAeadXvpxor(xaAeadVx(xaAeadVx(a7, 0n, 1n, 1n, 15n, 115n, 7n, 14n, 8n), 0n, 1n, 1n, 14n, 115n, 3n, 14n, 8n), 12n, 12n, 15n), 13n, 13n, 14n);
  const a9 = xaAeadXvpxor(xaAeadVx(xaAeadVx(a8, 0n, 1n, 3n, 12n, 68n, 14n, 7n, 0n), 0n, 1n, 1n, 0n, 112n, 12n, 12n, 78n), 12n, 12n, 14n);
  const a10 = xaAeadXvpxor(xaAeadVx(xaAeadVx(a9, 0n, 1n, 3n, 12n, 68n, 14n, 7n, 0n), 0n, 1n, 1n, 0n, 112n, 12n, 12n, 78n), 12n, 12n, 14n);
  return xaAeadXvpxor(a10, 10n, 13n, 12n);
}

/** Move up to `k` instructions from the forward list `xs` onto the reverse accumulator `acc`; returns (acc . rest). */
export function xaAeadPushN(acc: unknown, xs: unknown, k: unknown): unknown {
  if (((k === 0n) || (xs === null))) {
    return cons(acc, xs);
  } else {
    return xaAeadPushN(cons(head(xs), acc), tail(xs), (k - 1n));
  }
}

/** Emit AES round group `r` (0 = whitening XOR, `nr` = vaesenclast) on ymm0..ymm3. */
// local
function xaAeadYround(acc: unknown, r: unknown, nr: unknown): unknown {
  if ((r === 0n)) {
    return xaAeadYpxorM(xaAeadYpxorM(xaAeadYpxorM(xaAeadYpxorM(acc, 0n, 0n, 4n, 448n), 1n, 1n, 4n, 448n), 2n, 2n, 4n, 448n), 3n, 3n, 4n, 448n);
  } else {
    const off = (448n + (32n * r));
    const lst = al_bool((r === nr));
    return xaAeadYaesM(xaAeadYaesM(xaAeadYaesM(xaAeadYaesM(acc, 0n, off, lst), 1n, off, lst), 2n, off, lst), 3n, off, lst);
  }
}

/**
 * Emit AES rounds r..nr on ymm0..ymm3 (zmm0..zmm3 when `z`), each followed by the next `k` instructions of the
 * forward list `g` (the stitched GHASH), so the AES and carry-less multiply pipes overlap; any leftover instructions
 * follow the last round.
 */
// local
function xaAeadYstitch(acc: unknown, r: unknown, nr: unknown, g: unknown, k: unknown, z: unknown): unknown {
  const pr = xaAeadPushN((al_truthy(z) ? xaAeadZround(acc, r, nr) : xaAeadYround(acc, r, nr)), g, k);
  if ((r === nr)) {
    return head(xaAeadPushN(head(pr), tail(pr), 1000000n));
  } else {
    return xaAeadYstitch(head(pr), (r + 1n), nr, tail(pr), k, z);
  }
}

/** Emit 8 AES-CTR blocks with `nr` rounds stitched with the 8-block GHASH of ymm4, ymm5, ymm8, ymm9. */
// local
function xaAeadYencGhash(acc: unknown, nr: unknown): unknown {
  const g = reverse(xaAeadYghash8(null, 4n, 5n, 8n, 9n));
  const k = al_div((al_len(g) + nr), (nr + 1n));
  return xaAeadYstitch(acc, 0n, nr, g, k, null);
}

/** Emit the 4 next counter-block pairs into ymm0..ymm3 (byte-swapped to big-endian) and advance ymm11 by 8. */
// local
function xaAeadYctr(acc: unknown): unknown {
  const a0 = xaAeadYpadddM(xaAeadYpadddM(xaAeadYpadddM(xaAeadYpadddM(acc, 0n, 11n, 4n, 1056n), 1n, 11n, 4n, 1088n), 2n, 11n, 4n, 1120n), 3n, 11n, 4n, 1152n);
  return xaAeadYpshufbM(xaAeadYpshufbM(xaAeadYpshufbM(xaAeadYpshufbM(xaAeadYpadddM(a0, 11n, 11n, 4n, 1184n), 0n, 0n, 4n, 1216n), 1n, 1n, 4n, 1216n), 2n, 2n, 4n, 1216n), 3n, 3n, 4n, 1216n);
}

/** Emit `ymm(d_i) = ymm_i ^ [rsi + 32 i]; [rdx + 32 i] = ymm(d_i)` for the 4 keystream pairs into registers `ds`. */
// local
function xaAeadYxorOut(acc: unknown, ds: unknown, i: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else {
    return xaAeadYxorOut(xaAeadYst(xaAeadVxm(acc, 1n, 1n, 1n, i, 239n, head(ds), 6n, (32n * i), -1n), 2n, (32n * i), head(ds)), tail(ds), (i + 1n));
  }
}

/** Emit `rsi += 128; rdx += 128; rcx -= 128`. */
// local
function xaAeadYadvance(acc: unknown): unknown {
  return xaAsm(acc, addRi(6n, 128n), addRi(2n, 128n), subRi(1n, 128n));
}

/** Duplicate the 128-bit value at `[rsp + src]` into both lanes of the 32-byte slot at `[rsp + dst]` (clobbers xmm15). */
// local
function xaAeadDupSlot(acc: unknown, src: unknown, dst: unknown): unknown {
  return xaAsm(acc, movdquXm(15n, 4n, src), movdquMx(4n, dst, 15n), movdquMx(4n, (dst + 16n), 15n));
}

/** Copy round keys rk[r..nr] into their broadcast slots. */
// local
function xaAeadYrkLoop(acc: unknown, r: unknown, nr: unknown): unknown {
  if ((r > nr)) {
    return acc;
  } else {
    return xaAeadYrkLoop(xaAeadDupSlot(acc, (16n * r), (448n + (32n * r))), (r + 1n), nr);
  }
}

/** Store the H^k' values at `[rsp + lo-src]` and `[rsp + hi-src]` as one 32-byte pair slot at `[rsp + dst]`. */
// local
function xaAeadHpair(acc: unknown, loSrc: unknown, hiSrc: unknown, dst: unknown): unknown {
  return xaAsm(
    acc,
    movdquXm(15n, 4n, loSrc),
    movdquMx(4n, dst, 15n),
    movdquXm(15n, 4n, hiSrc),
    movdquMx(4n, (dst + 16n), 15n)
  );
}

/** Fill the VAES broadcast round keys, counter steps, and byte-swap mask in `[rsp + 448..1247]`. */
// local
function xaAeadVaesFrameTail(acc: unknown, nr: unknown): unknown {
  const a6 = xaAeadStoreU32s(xaAeadStoreU32s(xaAeadYrkLoop(acc, 0n, nr), 0n, 1056n, [1n, 0n, 0n, 0n, 2n, 0n, 0n, 0n, 3n, 0n, 0n, 0n, 4n, 0n, 0n, 0n]), 0n, 1120n, [5n, 0n, 0n, 0n, 6n, 0n, 0n, 0n, 7n, 0n, 0n, 0n, 8n, 0n, 0n, 0n]);
  const a7 = xaAeadStoreU32s(a6, 0n, 1184n, [8n, 0n, 0n, 0n, 8n, 0n, 0n, 0n]);
  return xaAeadStoreU32s(a7, 0n, 1216n, [202182159n, 134810123n, 67438087n, 66051n, 202182159n, 134810123n, 67438087n, 66051n]);
}

/**
 * With flags bit 3 (r8 = ctx, xmm10 = H^4'), compute H^5'..H^8' and fill the VAES frame: broadcast round keys,
 * H pairs, counter steps and the ymm byte-swap mask (label prefix `p`).
 */
// local
function xaAeadVaesSetup(acc: unknown, nr: unknown, p: unknown): unknown {
  const a0 = xaAsm(acc, movRm(0n, 8n, 72n), andRi(0n, 72n), cmpRi(0n, 8n), jcc("ne", (p + "_novaes")));
  const a1 = xaAsm(xaAeadGhashMul(a0), movdquMx(4n, 1248n, 10n));
  const a2 = xaAsm(xaAeadGhashMul(a1), movdquMx(4n, 1264n, 10n));
  const a3 = xaAsm(xaAeadGhashMul(a2), movdquMx(4n, 1280n, 10n));
  const a4 = xaAsm(xaAeadGhashMul(a3), movdquMx(4n, 1296n, 10n));
  const a5 = xaAeadHpair(xaAeadHpair(xaAeadHpair(xaAeadHpair(a4, 1296n, 1280n, 928n), 1264n, 1248n, 960n), 368n, 352n, 992n), 336n, 320n, 1024n);
  return xaAsm(xaAeadVaesFrameTail(a5, nr), label((p + "_novaes")));
}

/**
 * Emit the VAES CTR loops (128 bytes per iteration), entered with rsi = in, rdx = out, rcx = remaining,
 * r9 = is_decrypt, r8 = ctx; both fall through to the 4-block loop with fewer than 128 bytes left. Seal hashes the
 * previous iteration's ciphertext (kept in ymm4, ymm5, ymm8, ymm9) while encrypting the next 8 blocks; open hashes the
 * 8 ciphertext blocks it is decrypting.
 */
// local
function xaAeadVaesCtr(acc: unknown, nr: unknown, p: unknown): unknown {
  const a0 = xaAsm(
    xaAeadVinserti128(xaAsm(
      acc,
      movRm(0n, 8n, 72n),
      andRi(0n, 72n),
      cmpRi(0n, 8n),
      jcc("ne", (p + "_bulk4")),
      cmpRi(1n, 128n),
      jcc("b", (p + "_bulk4")),
      vzeroupper()
    ), 11n, 11n, 11n, 1n),
    cmpRi(9n, 0n),
    jcc("ne", (p + "_v8o"))
  );
  const a1 = xaAeadYadvance(xaAeadYxorOut(xaAeadYenc4(xaAeadYctr(a0), nr), [4n, 5n, 8n, 9n], 0n));
  const a2 = xaAsm(a1, label((p + "_v8s")), cmpRi(1n, 128n), jcc("b", (p + "_v8s_end")));
  const a3 = xaAeadYadvance(xaAeadYxorOut(xaAeadYencGhash(xaAeadYctr(a2), nr), [4n, 5n, 8n, 9n], 0n));
  const a4 = xaAeadYghash8(xaAsm(a3, jmp((p + "_v8s")), label((p + "_v8s_end"))), 4n, 5n, 8n, 9n);
  const a5 = xaAsm(a4, jmp((p + "_v8_end")), label((p + "_v8o")), cmpRi(1n, 128n), jcc("b", (p + "_v8_end")));
  const a6 = xaAeadYctr(xaAeadYld(xaAeadYld(xaAeadYld(xaAeadYld(a5, 4n, 6n, 0n), 5n, 6n, 32n), 8n, 6n, 64n), 9n, 6n, 96n));
  const a7 = xaAeadYadvance(xaAeadYxorOut(xaAeadYencGhash(a6, nr), [0n, 1n, 2n, 3n], 0n));
  return xaAsm(
    a7,
    jmp((p + "_v8o")),
    label((p + "_v8_end")),
    vzeroupper(),
    movdquXm(8n, 4n, 320n),
    movdquXm(9n, 4n, 384n)
  );
}

/**
 * Fold the middle zmm `mid` into zmm `lo` / `hi` and reduce every 128-bit lane into `hi` with the constant at
 * `[rsp + 1472]` (two folds, as in `xa-aead-ghash-reduce`; temporary `t`).
 */
// local
function xaAeadZreduce(acc: unknown, lo: unknown, hi: unknown, mid: unknown, t: unknown): unknown {
  const a0 = xaAeadEv(xaAeadEv(acc, 2n, 1n, 1n, 0n, t, 115n, 7n, mid, 8n), 2n, 1n, 1n, 0n, mid, 115n, 3n, mid, 8n);
  const a1 = xaAeadEvm(xaAeadZxor(xaAeadZxor(a0, lo, lo, t), hi, hi, mid), 2n, 1n, 3n, 0n, lo, 68n, t, 4n, 1472n, 64n, 0n);
  const a2 = xaAeadEvm(xaAeadZxor(xaAeadEv(a1, 2n, 1n, 1n, 0n, 0n, 112n, lo, lo, 78n), lo, lo, t), 2n, 1n, 3n, 0n, lo, 68n, t, 4n, 1472n, 64n, 0n);
  return xaAeadZ3(xaAeadEv(a2, 2n, 1n, 1n, 0n, 0n, 112n, lo, lo, 78n), 3n, 1n, 37n, hi, lo, t, 150n);
}

/**
 * Emit one 16-block paired Karatsuba GHASH part over big-endian block quads zmm4..zmm7 with H quads at `[r10 + q]`
 * and Karatsuba middles at `[r10 + qk]`: `init` starts new lo / hi / mid_k sums, `xin` folds X into the first block,
 * and `red` finishes `mid = mid_k ^ lo ^ hi`, reduces, and folds the 4 lanes into xmm10 (X).
 */
// local
function xaAeadZghashPart(acc: unknown, nr: unknown, q: unknown, qk: unknown, xin: unknown, init: unknown, red: unknown): unknown {
  const a0 = xaAeadGcmZghashKPair(xaAeadGcmZghashKPair(acc, 0n, init, nr, q, qk, xin), 2n, null, nr, q, qk, xin);
  if (al_truthy(red)) {
    return xaAeadXvpxor(xaAeadVextracti128(xaAeadVx(xaAeadEv(xaAeadZreduce(xaAeadZ3(a0, 3n, 1n, 37n, 14n, 8n, 9n, 150n), 8n, 9n, 14n, 12n), 2n, 1n, 3n, 1n, 0n, 59n, 9n, 12n, 1n), 1n, 1n, 1n, 9n, 239n, 9n, 12n, -1n), 12n, 9n, 1n), 10n, 9n, 12n);
  } else {
    return a0;
  }
}

/** Emit AES round group `r` (0 = whitening XOR, `nr` = vaesenclast) on zmm0..zmm3 with round key zmm(16 + r). */
// local
function xaAeadZround(acc: unknown, r: unknown, nr: unknown): unknown {
  const k = (16n + r);
  const o = ((r === 0n) ? 239n : ((r === nr) ? 221n : 220n));
  const m = ((r === 0n) ? 1n : 2n);
  return xaAeadZ3(xaAeadZ3(xaAeadZ3(xaAeadZ3(acc, m, 0n, o, 0n, 0n, k, -1n), m, 0n, o, 1n, 1n, k, -1n), m, 0n, o, 2n, 2n, k, -1n), m, 0n, o, 3n, 3n, k, -1n);
}

/** Emit the next 16 byte-swapped counter blocks into zmm0..zmm3 and advance zmm13 by 16. */
// local
function xaAeadZctr(acc: unknown): unknown {
  const a0 = xaAeadZ3(xaAeadZ3(acc, 1n, 0n, 254n, 1n, 13n, 15n, -1n), 2n, 0n, 0n, 0n, 13n, 31n, -1n);
  const a1 = xaAeadZ3(xaAeadZ3(a0, 1n, 0n, 254n, 2n, 1n, 15n, -1n), 2n, 0n, 0n, 1n, 1n, 31n, -1n);
  const a2 = xaAeadZ3(xaAeadZ3(a1, 1n, 0n, 254n, 3n, 2n, 15n, -1n), 2n, 0n, 0n, 2n, 2n, 31n, -1n);
  return xaAeadZ3(xaAeadZ3(a2, 1n, 0n, 254n, 13n, 3n, 15n, -1n), 2n, 0n, 0n, 3n, 3n, 31n, -1n);
}

/**
 * Emit `zmm(d_i) = zmm_i ^ [rsi + 64 i]; [rdx + 64 i] = zmm(d_i)` for the 4 keystream quads into registers `ds`,
 * then `rsi += 256; rdx += 256; rcx -= 256` once `ds` is exhausted.
 */
// local
function xaAeadZxorOut(acc: unknown, ds: unknown, i: unknown): unknown {
  if ((ds === null)) {
    return xaAsm(acc, addRi(6n, 256n), addRi(2n, 256n), subRi(1n, 256n));
  } else {
    return xaAeadZxorOut(xaAeadZst(xaAeadEvm(acc, 2n, 1n, 1n, 0n, i, 239n, head(ds), 6n, (64n * i), 64n, -1n), 2n, (64n * i), head(ds)), tail(ds), (i + 1n));
  }
}

/**
 * Emit one 256-byte iteration: the next 16 counter blocks, `nr` AES rounds stitched with the reverse instruction
 * list `g` (a GHASH part, or nil), and the output XOR into registers `ds`.
 */
// local
function xaAeadZstep(acc: unknown, nr: unknown, g: unknown, ds: unknown): unknown {
  const gl = reverse(g);
  return xaAeadZxorOut(xaAeadYstitch(xaAeadZctr(acc), 0n, nr, gl, al_div((al_len(gl) + nr), (nr + 1n)), true), ds, 0n);
}

/** Load the 4 ciphertext quads at `[rsi]` into zmm4..zmm7. */
// local
function xaAeadZld4(acc: unknown): unknown {
  return xaAeadZld(xaAeadZld(xaAeadZld(xaAeadZld(acc, 4n, 6n, 0n), 5n, 6n, 64n), 6n, 6n, 128n), 7n, 6n, 192n);
}

/** Broadcast round keys rk[r..nr] from `[base + off0 + 16*r]` into zmm(16 + r). */
// local
function xaAeadZrkLoop(acc: unknown, base: unknown, off0: unknown, r: unknown, nr: unknown): unknown {
  if ((r > nr)) {
    return acc;
  } else {
    return xaAeadZrkLoop(xaAeadEvm(acc, 2n, 1n, 2n, 0n, 0n, 90n, (16n + r), base, (off0 + (16n * r)), 16n, -1n), base, off0, (r + 1n), nr);
  }
}

/**
 * Fill the zmm state: counters xmm11 + 1..4 in zmm13, byte-swap mask, reduction constant, counter step (zmm15),
 * round keys (directly from cache on cached calls to avoid store-to-load stalls), and base pointer r10.
 */
// local
function xaAeadZsetup(acc: unknown, nr: unknown, p: unknown): unknown {
  const a0 = xaAeadVxm(xaAeadVxm(xaAeadVxm(xaAeadVxm(acc, 0n, 1n, 1n, 11n, 254n, 0n, 4n, 304n, -1n), 0n, 1n, 1n, 0n, 254n, 1n, 4n, 304n, -1n), 0n, 1n, 1n, 1n, 254n, 2n, 4n, 304n, -1n), 0n, 1n, 1n, 2n, 254n, 3n, 4n, 304n, -1n);
  const a1 = xaAeadEv(xaAeadEv(xaAeadEv(a0, 2n, 1n, 3n, 0n, 0n, 56n, 13n, 1n, 1n), 2n, 1n, 3n, 0n, 13n, 56n, 13n, 2n, 2n), 2n, 1n, 3n, 0n, 13n, 56n, 13n, 3n, 3n);
  const a2 = xaAeadZbcast(xaAsm(a1, movdquMx(4n, 1536n, 6n)), 31n, 1536n);
  const a3 = xaAeadZst(xaAeadZbcast(xaAsm(a2, movdquMx(4n, 256n, 7n)), 12n, 256n), 4n, 1472n, 12n);
  const a4 = xaAsm(a3, movRm(0n, 8n, 96n), cmpRi(0n, 0n), jcc("ne", (p + "_z_ch")));
  const a5 = xaAeadGcmZhpowTo(xaAeadZrkLoop(a4, 4n, 0n, 0n, nr), 4n);
  const a6 = (
    (nr === 10n)
      ? xaAeadEv(xaAeadEv(xaAeadEv(xaAeadEv(a5, 2n, 1n, 1n, 1n, 0n, 111n, 27n, 8n, -1n), 2n, 1n, 1n, 1n, 0n, 111n, 28n, 4n, -1n), 2n, 1n, 1n, 1n, 0n, 111n, 29n, 2n, -1n), 2n, 1n, 1n, 1n, 0n, 111n, 30n, 0n, -1n)
      : a5
  );
  const a7 = xaAeadZrkLoop(xaAsm(a6, movRr(10n, 4n), jmp((p + "_z_hd")), label((p + "_z_ch")), movRm(10n, 8n, 88n)), 10n, 64n, 0n, nr);
  const a8 = (
    (nr === 10n)
      ? xaAeadZld(xaAeadZld(xaAeadZld(xaAeadZld(a7, 27n, 10n, 960n), 28n, 10n, 1024n), 29n, 10n, 1088n), 30n, 10n, 1152n)
      : a7
  );
  return xaAeadZbcast(xaAeadStoreU32s(xaAsm(a8, label((p + "_z_hd"))), 0n, 256n, [4n, 0n, 0n, 0n]), 15n, 256n);
}

/** Zero zmm`i`..zmm31 (vzeroupper does not reach them). */
// local
function xaAeadZwipeRegs(acc: unknown, i: unknown): unknown {
  if ((i > 31n)) {
    return acc;
  } else {
    return xaAeadZwipeRegs(xaAeadZxor(acc, i, i, i), (i + 1n));
  }
}

/**
 * Leave the zmm path: last used counter into xmm11, clear the upper register state, reload the xmm constants
 * (mask, reduction constant, H^1' and its middle) and wipe zmm16..zmm31 (frame slots are wiped in xa-aead-gcm-wipe-any).
 */
// local
function xaAeadZexit(acc: unknown): unknown {
  const a0 = xaAeadVxm(xaAeadEv(acc, 2n, 1n, 3n, 0n, 0n, 57n, 13n, 11n, 0n), 0n, 1n, 1n, 11n, 250n, 11n, 4n, 304n, -1n);
  const a1 = xaAsm(
    a0,
    vzeroupper(),
    movdquXm(6n, 4n, 1536n),
    movdquXm(7n, 4n, 1472n),
    movdquXm(8n, 4n, 320n),
    movdquXm(9n, 4n, 384n)
  );
  return xaAeadZwipeRegs(xaAeadZxor(a1, 16n, 16n, 16n), 17n);
}

/**
 * Emit the 16-block CTR loops for flags bit 6 with at least 256 bytes, entered like `xa-aead-vaes-ctr` and leaving
 * fewer than 64 bytes (draining 64..255 B remainders via `xa-aead-gcm-ztail`). Seal hashes each iteration's ciphertext
 * (zmm4..zmm7) during the next one: the first 16 blocks of each 32-block group by Q4..Q7, the second by Q0..Q3 with
 * the reduction; a pending group half is flushed after the loop. Open hashes 32 blocks per two iterations, last 16 by Q0..Q3.
 */
// local
function xaAeadZaesCtr(acc: unknown, nr: unknown, p: unknown): unknown {
  const a0 = xaAsm(
    acc,
    movRm(0n, 8n, 72n),
    testRi(0n, 64n),
    jcc("e", (p + "_z_skip")),
    cmpRi(1n, 256n),
    jcc("b", (p + "_z_skip")),
    vzeroupper()
  );
  const a1 = xaAsm(
    xaAeadZstep(xaAsm(xaAeadZsetup(a0, nr, p), cmpRi(9n, 0n), jcc("ne", (p + "_zo"))), nr, null, [4n, 5n, 6n, 7n]),
    label((p + "_zs1")),
    cmpRi(1n, 256n),
    jcc("b", (p + "_zf1"))
  );
  const a2 = xaAsm(
    xaAeadZstep(a1, nr, xaAeadZghashPart(null, nr, 1216n, 704n, true, true, null), [4n, 5n, 6n, 7n]),
    cmpRi(1n, 256n),
    jcc("b", (p + "_zf2"))
  );
  const a3 = xaAsm(
    xaAeadZstep(a2, nr, xaAeadZghashPart(null, nr, 960n, 448n, null, null, true), [4n, 5n, 6n, 7n]),
    jmp((p + "_zs1")),
    label((p + "_zf1"))
  );
  const a4 = xaAsm(
    xaAeadZghashPart(a3, nr, 960n, 448n, true, true, true),
    jmp((p + "_zx")),
    label((p + "_zf2")),
    cmpRi(1n, 176n),
    jcc("b", (p + "_zf2p"))
  );
  const a4b = xaAsm(
    xaAeadGcmZtail11Stitched(a4, nr, p, xaAeadZghashPart(null, nr, 960n, 448n, null, null, true)),
    label((p + "_zf2p"))
  );
  const a5 = xaAsm(
    xaAeadZghashPart(a4b, nr, 960n, 448n, null, null, true),
    jmp((p + "_zx")),
    label((p + "_zo")),
    cmpRi(1n, 512n),
    jcc("b", (p + "_zo1"))
  );
  const a6 = xaAeadZstep(xaAeadZld4(a5), nr, xaAeadZghashPart(null, nr, 1216n, 704n, true, true, null), [0n, 1n, 2n, 3n]);
  const a7 = xaAsm(
    xaAeadZstep(xaAeadZld4(a6), nr, xaAeadZghashPart(null, nr, 960n, 448n, null, null, true), [0n, 1n, 2n, 3n]),
    jmp((p + "_zo")),
    label((p + "_zo1")),
    cmpRi(1n, 256n),
    jcc("b", (p + "_zx"))
  );
  const a8 = xaAeadZstep(xaAeadZld4(a7), nr, xaAeadZghashPart(null, nr, 960n, 448n, true, true, true), [0n, 1n, 2n, 3n]);
  return xaAsm(xaAeadZexit(xaAeadGcmZtail(xaAsm(a8, label((p + "_zx"))), nr, p)), label((p + "_z_skip")));
}

/**
 * Emit the 4-block (64 B per iteration) AES-CTR + aggregated GHASH bulk loop with `nr` rounds and label prefix `p`.
 * On entry: rsi=in_ptr, rdx=out_ptr, rcx=rem_len, r9=is_decrypt.
 */
// local
function xaAeadGcmBulk4Onto(acc: unknown, nr: unknown, p: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label((p + "_bulk4")),
    cmpRi(1n, 64n),
    jcc("b", (p + "_bulk1")),
    movdquXm(12n, 4n, 304n),
    padddXx(11n, 12n),
    movdqaXx(0n, 11n),
    pshufbXx(0n, 6n),
    padddXx(11n, 12n),
    movdqaXx(1n, 11n),
    pshufbXx(1n, 6n),
    padddXx(11n, 12n),
    movdqaXx(2n, 11n),
    pshufbXx(2n, 6n),
    padddXx(11n, 12n),
    movdqaXx(3n, 11n),
    pshufbXx(3n, 6n)
  );
  const a1 = xaAeadEnc4(a0, nr);
  const a2 = xaAsm(
    a1,
    movdquXm(4n, 6n, 0n),
    movdquXm(5n, 6n, 16n),
    pxorXx(0n, 4n),
    pxorXx(1n, 5n),
    movdquMx(2n, 0n, 0n),
    movdquMx(2n, 16n, 1n),
    movdquXm(12n, 6n, 32n),
    movdquXm(13n, 6n, 48n),
    pxorXx(2n, 12n),
    pxorXx(3n, 13n),
    movdquMx(2n, 32n, 2n),
    movdquMx(2n, 48n, 3n),
    cmpRi(9n, 0n),
    jcc("e", (p + "_bulk4_h")),
    movdqaXx(0n, 4n),
    movdqaXx(1n, 5n),
    movdqaXx(2n, 12n),
    movdqaXx(3n, 13n),
    label((p + "_bulk4_h"))
  );
  const a3 = xaAeadGhash4(a2);
  return xaAsm(a3, addRi(6n, 64n), addRi(2n, 64n), subRi(1n, 64n), jmp((p + "_bulk4")));
}

/**
 * Emit the 1-block + partial-tail AES-CTR + GHASH epilogue with `nr` rounds and label prefix `p` (seal hashes the
 * ciphertext it writes, open the ciphertext it reads).
 */
// local
function xaAeadGcmTailOnto(acc: unknown, nr: unknown, p: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label((p + "_bulk1")),
    cmpRi(1n, 16n),
    jcc("b", (p + "_rem")),
    movdquXm(12n, 4n, 304n),
    padddXx(11n, 12n),
    movdqaXx(0n, 11n),
    pshufbXx(0n, 6n)
  );
  const a1 = xaAeadEnc1(a0, 0n, nr);
  const a2 = xaAsm(
    a1,
    movdquXm(4n, 6n, 0n),
    pxorXx(0n, 4n),
    movdquMx(2n, 0n, 0n),
    cmpRi(9n, 0n),
    jcc("e", (p + "_bulk1_h")),
    movdqaXx(0n, 4n),
    label((p + "_bulk1_h"))
  );
  const a3 = xaAeadGhashBlock(a2, 0n);
  const a4 = xaAsm(
    a3,
    addRi(6n, 16n),
    addRi(2n, 16n),
    subRi(1n, 16n),
    jmp((p + "_bulk1")),
    label((p + "_rem")),
    movRm(8n, 4n, 272n),
    movRm(0n, 8n, 104n),
    cmpRi(1n, 0n),
    jcc("ne", (p + "_rem_go")),
    cmpRi(9n, 0n),
    jcc("ne", (p + "_payload_done")),
    cmpRi(0n, 0n),
    jcc("e", (p + "_payload_done")),
    label((p + "_rem_go")),
    movdquXm(12n, 4n, 304n),
    padddXx(11n, 12n),
    movdqaXx(0n, 11n),
    pshufbXx(0n, 6n)
  );
  const a5 = xaAeadEnc1(a4, 0n, nr);
  const a6 = xaAsm(
    a5,
    movdquMx(4n, 256n, 0n),
    pxorXx(1n, 1n),
    movdquMx(4n, 288n, 1n),
    xorRr(10n, 10n),
    cmpRi(1n, 0n),
    jcc("e", (p + "_rem_tail")),
    label((p + "_rem_lp")),
    movzxRm8(0n, 6n, 0n),
    movRr(11n, 4n),
    addRi(11n, 256n),
    addRr(11n, 10n),
    movzxRm8(8n, 11n, 0n),
    xorRr(8n, 0n),
    movMr8(2n, 0n, 8n),
    cmpRi(9n, 0n),
    cmovcc("ne", 8n, 0n),
    movRr(11n, 4n),
    addRi(11n, 288n),
    addRr(11n, 10n),
    movMr8(11n, 0n, 8n),
    addRi(6n, 1n),
    addRi(2n, 1n),
    addRi(10n, 1n),
    cmpRr(10n, 1n),
    jcc("b", (p + "_rem_lp")),
    label((p + "_rem_tail")),
    cmpRi(9n, 0n),
    jcc("ne", (p + "_rem_gh")),
    movRm(8n, 4n, 272n),
    movRm(0n, 8n, 104n),
    cmpRi(0n, 0n),
    jcc("e", (p + "_rem_gh")),
    andRi(0n, 255n),
    movRr(11n, 4n),
    addRi(11n, 256n),
    addRr(11n, 10n),
    movzxRm8(8n, 11n, 0n),
    xorRr(8n, 0n),
    movMr8(2n, 0n, 8n),
    movRr(11n, 4n),
    addRi(11n, 288n),
    addRr(11n, 10n),
    movMr8(11n, 0n, 8n),
    label((p + "_rem_gh")),
    movdquXm(0n, 4n, 288n)
  );
  return xaAeadGhashBlock(a6, 0n);
}

/**
 * Build J0 in big-endian byte order into xmm11 (clobbers rax, rcx, rdx, rsi, r10, xmm0, xmm10, xmm12..15; keeps r8 = ctx).
 * Fast path when ctx[80] == 12: J0 = nonce(12) || 0x00000001; else NIST SP 800-38D §7.1 GHASH(H, iv || pad || len).
 */
// local
function xaAeadGcmJ0Onto(acc: unknown, p: unknown): unknown {
  const a0 = xaAsm(
    acc,
    movRm(6n, 8n, 8n),
    movRm(1n, 8n, 80n),
    cmpRi(1n, 12n),
    jcc("ne", (p + "_j0_iv")),
    movRm(0n, 6n, 0n),
    movMr(4n, 256n, 0n),
    movRm32(0n, 6n, 8n),
    movMr32(4n, 264n, 0n),
    movRi(0n, 16777216n),
    movMr32(4n, 268n, 0n),
    movdquXm(11n, 4n, 256n),
    jmp((p + "_j0_done")),
    label((p + "_j0_iv")),
    pxorXx(10n, 10n),
    label((p + "_iv_lp")),
    cmpRi(1n, 16n),
    jcc("b", (p + "_iv_rem")),
    movdquXm(0n, 6n, 0n)
  );
  const a1 = xaAeadGhashBlock(a0, 0n);
  const a2 = xaAsm(
    a1,
    addRi(6n, 16n),
    subRi(1n, 16n),
    jmp((p + "_iv_lp")),
    label((p + "_iv_rem")),
    cmpRi(1n, 0n),
    jcc("e", (p + "_iv_len"))
  );
  const a3 = xaAsm(
    xaAeadGhashPartial(a2, (p + "_iv"), null),
    label((p + "_iv_len")),
    movRm(0n, 8n, 80n),
    shlRi(0n, 3n),
    movMr(4n, 256n, 0n),
    xorRr(0n, 0n),
    movMr(4n, 264n, 0n),
    movdquXm(0n, 4n, 256n),
    pxorXx(10n, 0n)
  );
  const a4 = xaAeadGhashMul(a3);
  return xaAsm(a4, movdqaXx(11n, 10n), pshufbXx(11n, 6n), label((p + "_j0_done")));
}

/**
 * Emit GCM key-schedule + H-power setup with optional pre-expanded cache (ctx[88]=cache_ptr, ctx[96]=0 uncached /
 * 1 MISS populate / 2 HIT reuse). Leaves r8 = ctx, xmm6 = bswap, xmm7 = poly, xmm8 = H^1', xmm9 = H^1'_k.
 */
// local
function xaAeadGcmKeySetup(acc: unknown, nr: unknown, p: unknown): unknown {
  const a0 = xaAeadLoadXmm128(xaAeadLoadXmm128(xaAeadStoreU32s(acc, 0n, 304n, [1n, 0n, 0n, 0n]), 6n, 0n, 256n, [202182159n, 134810123n, 67438087n, 66051n]), 7n, 0n, 256n, [0n, 3254779904n, 0n, 0n]);
  const a1 = xaAsm(
    a0,
    movRm(8n, 4n, 272n),
    movRm(0n, 8n, 96n),
    cmpRi(0n, 2n),
    jcc("e", (p + "_chit")),
    movRm(7n, 8n, 0n)
  );
  const a2 = xaAeadEnc1(xaAsm(xaAeadExpandOnto(a1, nr), pxorXx(8n, 8n)), 8n, nr);
  const a3 = xaAeadVaesSetup(xaAsm(xaAeadGcmHpowersOnto(xaAeadGhashInitH(xaAsm(a2, pshufbXx(8n, 6n)))), movRm(8n, 4n, 272n)), nr, p);
  const a4 = xaAsm(a3, movRm(0n, 8n, 96n), cmpRi(0n, 1n), jcc("ne", (p + "_sj0")), movRm(10n, 8n, 88n));
  const a5 = xaAeadGcmCopy16(xaAeadGcmCopy16(a4, 10n, 64n, 4n, 0n, (nr + 1n)), 10n, 320n, 4n, 320n, 8n);
  const a6 = xaAsm(
    a5,
    movRm(0n, 8n, 72n),
    testRi(0n, 64n),
    jcc("ne", (p + "_cmz")),
    andRi(0n, 72n),
    cmpRi(0n, 8n),
    jcc("ne", (p + "_sj0"))
  );
  const a7 = xaAsm(
    xaAeadGcmCopy16(a6, 10n, 1472n, 4n, 928n, 8n),
    jmp((p + "_sj0")),
    label((p + "_cmz")),
    vzeroupper(),
    movdquMx(4n, 1536n, 6n),
    movdquMx(4n, 256n, 7n)
  );
  const a8 = xaAeadGcmZhpowTo(xaAeadZst(xaAeadZbcast(a7, 12n, 256n), 4n, 1472n, 12n), 10n);
  const a9 = xaAsm(
    a8,
    vzeroupper(),
    movdquXm(6n, 4n, 1536n),
    movdquXm(7n, 4n, 1472n),
    movdquXm(8n, 4n, 320n),
    movdquXm(9n, 4n, 384n),
    jmp((p + "_sj0")),
    label((p + "_chit")),
    movRm(10n, 8n, 88n)
  );
  const a10 = xaAsm(
    xaAeadGcmCopy16(a9, 4n, 0n, 10n, 64n, (nr + 1n)),
    movdquXm(8n, 10n, 320n),
    movdquXm(9n, 10n, 384n),
    movRm(0n, 8n, 72n),
    testRi(0n, 64n),
    jcc("e", (p + "_ch4")),
    movRm(0n, 8n, 40n),
    cmpRi(0n, 256n),
    jcc("b", (p + "_ch4")),
    movdquMx(4n, 320n, 8n),
    movdquMx(4n, 384n, 9n),
    jmp((p + "_sj0")),
    label((p + "_ch4"))
  );
  const a11 = xaAsm(
    xaAeadGcmCopy16(a10, 4n, 320n, 10n, 320n, 8n),
    movRm(0n, 8n, 72n),
    andRi(0n, 72n),
    cmpRi(0n, 8n),
    jcc("ne", (p + "_sj0"))
  );
  return xaAsm(xaAeadVaesFrameTail(xaAeadGcmCopy16(a11, 4n, 928n, 10n, 1472n, 8n), nr), label((p + "_sj0")));
}

/**
 * Emit GCM setup for `nr` rounds: key schedule / cache load, constants, H^1..H^4, VAES setup, J0 and E(K, J0), zero X,
 * then GHASH AAD. Leaves r8 = ctx.
 */
// local
function xaAeadGcmSetupOnto(acc: unknown, nr: unknown, p: unknown): unknown {
  const a5 = xaAsm(xaAeadGcmJ0Onto(xaAeadGcmKeySetup(acc, nr, p), p), movdqaXx(0n, 11n));
  const a6 = xaAeadEnc1(a5, 0n, nr);
  const a7 = xaAsm(
    a6,
    movdquMx(4n, 240n, 0n),
    pshufbXx(11n, 6n),
    pxorXx(10n, 10n),
    movRm(6n, 8n, 16n),
    movRm(1n, 8n, 24n),
    label((p + "_aad_lp")),
    cmpRi(1n, 16n),
    jcc("b", (p + "_aad_rem")),
    movdquXm(0n, 6n, 0n)
  );
  const a8 = xaAeadGhashBlock(a7, 0n);
  const a9 = xaAsm(
    a8,
    addRi(6n, 16n),
    subRi(1n, 16n),
    jmp((p + "_aad_lp")),
    label((p + "_aad_rem")),
    cmpRi(1n, 0n),
    jcc("e", (p + "_aad_done"))
  );
  return xaAsm(xaAeadGhashPartial(a9, (p + "_aad"), true), label((p + "_aad_done")), movRm(8n, 4n, 272n));
}

/**
 * Zero the first 1472 bytes of the GCM frame (round keys, H powers, Q/Qk, keystream and tag scratch) and xmm0..xmm15
 * before return (legacy SSE only, so the AES-NI path never needs AVX; the VAES loops already ran vzeroupper and the
 * zmm loop wiped zmm16..zmm31).
 */
// local
function xaAeadGcmWipe(acc: unknown): unknown {
  return xaAeadZeroXmms(xaAeadWipe16(xaAsm(acc, pxorXx(1n, 1n)), 0n, 92n), 0n);
}

/**
 * Zero the first 1472 frame bytes with 23 512-bit stores, then every zmm0..zmm15 (`vzeroall`), when flags bit 6 is set
 * (r8 = ctx), else run `xa-aead-gcm-wipe`; label prefix `p`.
 */
// local
function xaAeadGcmWipeAny(acc: unknown, p: unknown): unknown {
  const a0 = xaAsm(acc, movRm(9n, 8n, 72n), testRi(9n, 64n), jcc("e", (p + "_wsse")));
  return xaAsm(
    xaAeadGcmWipe(xaAsm(
      xaAeadVzeroall(xaAeadZwipeFrame(xaAeadZxor(a0, 0n, 0n, 0n), 0n, 23n)),
      jmp((p + "_wdone")),
      label((p + "_wsse"))
    )),
    label((p + "_wdone"))
  );
}

/** Store `n` zero zmm words (zmm0 must be zero) from `[rsp + off]`. */
// local
function xaAeadZwipeFrame(acc: unknown, off: unknown, n: unknown): unknown {
  if ((n === 0n)) {
    return acc;
  } else {
    return xaAeadZwipeFrame(xaAeadZst(acc, 4n, off, 0n), (off + 64n), (n - 1n));
  }
}

/**
 * Emit AES-NI/PCLMULQDQ GCM `name` with `nr` rounds and local label prefix `p`, one pass over the payload. Seal
 * writes the tag; open hashes the ciphertext while decrypting, compares the tag in constant time and wipes the output
 * on mismatch. Return 1 on success, 0 on tag mismatch.
 */
// local
function xaRtAeadGcmOnto(acc: unknown, nr: unknown, name: unknown, p: unknown): unknown {
  const a0 = xaAsm(acc, label(name), subRi(4n, 1600n), movMr(4n, 272n, 7n));
  const a11 = xaAsm(
    xaAeadGcmSetupOnto(a0, nr, p),
    movRm(8n, 4n, 272n),
    movRm(6n, 8n, 32n),
    movRm(1n, 8n, 40n),
    movRm(2n, 8n, 48n),
    movRm(9n, 8n, 64n)
  );
  const a13 = xaAeadGcmTailOnto(xaAeadGcmBulk4Onto(xaAeadVaesCtr(xaAeadZaesCtr(a11, nr, p), nr, p), nr, p), nr, p);
  const a14 = xaAsm(
    a13,
    label((p + "_payload_done")),
    movRm(8n, 4n, 272n),
    movRm(0n, 8n, 40n),
    cmpRi(9n, 0n),
    jcc("ne", (p + "_len_nt")),
    movRm(10n, 8n, 104n),
    cmpRi(10n, 0n),
    jcc("e", (p + "_len_nt")),
    addRi(0n, 1n),
    label((p + "_len_nt")),
    shlRi(0n, 3n),
    movMr(4n, 256n, 0n),
    movRm(0n, 8n, 24n),
    shlRi(0n, 3n),
    movMr(4n, 264n, 0n),
    movdquXm(0n, 4n, 256n),
    pxorXx(10n, 0n)
  );
  const a15 = xaAeadGhashMul(a14);
  const a16 = xaAsm(
    a15,
    pshufbXx(10n, 6n),
    movdquXm(0n, 4n, 240n),
    pxorXx(10n, 0n),
    movRm(2n, 8n, 56n),
    cmpRi(9n, 0n),
    jcc("e", (p + "_store_tag")),
    movdquXm(0n, 2n, 0n),
    pxorXx(10n, 0n),
    movdquMx(4n, 256n, 10n),
    movRm(0n, 4n, 256n),
    movRm(2n, 4n, 264n),
    orRr(0n, 2n),
    jcc("e", (p + "_success")),
    movRm(1n, 8n, 40n),
    movRm(7n, 8n, 48n),
    xorRr(0n, 0n),
    ascii(xaMdBytesLoop([243n, 170n], null)),
    xorRr(0n, 0n),
    jmp((p + "_exit")),
    label((p + "_store_tag")),
    movdquMx(2n, 0n, 10n),
    label((p + "_success")),
    movRi(0n, 1n),
    label((p + "_exit")),
    movRm(8n, 4n, 272n)
  );
  return xaAsm(xaAeadGcmWipeAny(a16, p), addRi(4n, 1600n), ret());
}

/** Emit the AES-128-GCM leaf `rt_aead_aes128_gcm_hw` (10 rounds). */
// local
function xaRtAeadGcm128Onto(acc: unknown): unknown {
  return xaRtAeadGcmOnto(acc, 10n, "rt_aead_aes128_gcm_hw", ".Lgcm");
}

/** Emit the AES-256-GCM leaf `rt_aead_aes256_gcm_hw` (14 rounds). */
// local
function xaRtAeadGcm256Onto(acc: unknown): unknown {
  return xaRtAeadGcmOnto(acc, 14n, "rt_aead_aes256_gcm_hw", ".Lg256");
}

/**
 * Emit the Poly1305 multiply head for `h + m + 2^128` (m = 16 bytes at `[base + disp]`): with `bmi2` via mulx,
 * else via mul. Leaves d0 = r8:r14 = h0*r0 + h1*s1 and r10:r9 = h0*r1 + h1*r0 (clobbers rax, rdx).
 */
// local
function xaAeadPolyHead(acc: unknown, base: unknown, disp: unknown, bmi2: unknown): unknown {
  const a0 = xaAeadAdcRi8(xaAeadAdcqM(xaAeadAddqM(acc, 14n, base, disp), 3n, base, (disp + 8n)), 5n, 1n);
  if (al_truthy(bmi2)) {
    const a1 = xaAeadMulxM(xaAeadMulx(xaAsm(a0, movRr(2n, 14n)), 8n, 14n, 11n), 10n, 9n, 4n, 920n);
    const a2 = xaAeadMulxM(xaAsm(a1, movRr(2n, 3n)), 3n, 0n, 4n, 928n);
    return xaAsm(
      xaAeadMulx(xaAsm(a2, addRr(14n, 0n), adcRr(8n, 3n)), 3n, 0n, 11n),
      addRr(9n, 0n),
      adcRr(10n, 3n)
    );
  } else {
    const a1 = xaAsm(
      xaAeadLdq(a0, 0n, 4n, 920n),
      mulR(14n),
      movRr(9n, 0n),
      movRr(10n, 2n),
      movRr(0n, 11n),
      mulR(14n),
      movRr(14n, 0n),
      movRr(8n, 2n),
      movRr(0n, 11n),
      mulR(3n),
      addRr(9n, 0n),
      adcRr(10n, 2n)
    );
    return xaAsm(xaAeadLdq(a1, 0n, 4n, 928n), mulR(3n), addRr(14n, 0n), adcRr(8n, 2n));
  }
}

/**
 * Emit one Poly1305 block `h = (h + m + 2^128) * r mod 2^130 - 5` (partially reduced, h2 <= 4) for the 16 bytes at
 * `[base + disp]` (clobbers rax, rdx, r8..r10).
 */
// local
function xaAeadPolyBlk(acc: unknown, base: unknown, disp: unknown, bmi2: unknown): unknown {
  const a0 = xaAeadAdcRi8(xaAsm(
    xaAeadImulqM(xaAsm(xaAeadPolyHead(acc, base, disp, bmi2), movRr(3n, 5n)), 3n, 4n, 928n),
    addRr(9n, 3n),
    movRr(3n, 8n)
  ), 10n, 0n);
  return xaAeadAdcRi8(xaAeadAdcRi8(xaAsm(
    a0,
    imulRr(5n, 11n),
    addRr(3n, 9n),
    movRi(0n, -4n),
    adcRr(10n, 5n),
    andRr(0n, 10n),
    movRr(5n, 10n),
    shrRi(10n, 2n),
    andRi(5n, 3n),
    addRr(0n, 10n),
    addRr(14n, 0n)
  ), 3n, 0n), 5n, 0n);
}

/**
 * Emit a padded Poly1305 pass over `rsi` bytes at `rcx` (16-byte blocks, then a zero-padded final block built at
 * `[rsp + 896]` through the up-counting index rdi < rsi, so every stack store has a provable 16-byte bound);
 * label prefix `p` (advances rcx, clobbers rsi, rdi, rax, rdx, r8..r10).
 */
// local
function xaAeadPolyBuf(acc: unknown, p: unknown): unknown {
  const a0 = xaAsm(acc, label((p + "_16")), cmpRi(6n, 16n), jcc("b", (p + "_rem")));
  const a1 = xaAsm(
    xaAeadPolyBlk(a0, 1n, 0n, null),
    addRi(1n, 16n),
    subRi(6n, 16n),
    jmp((p + "_16")),
    label((p + "_rem")),
    cmpRi(6n, 0n),
    jcc("e", (p + "_done")),
    xorRr(0n, 0n)
  );
  const a2 = xaAsm(
    xaAeadStq(xaAeadStq(a1, 4n, 896n, 0n), 4n, 904n, 0n),
    xorRr(7n, 7n),
    label((p + "_cp")),
    movzxRm8(0n, 1n, 0n),
    movRr(8n, 4n),
    addRi(8n, 896n),
    addRr(8n, 7n),
    movMr8(8n, 0n, 0n),
    addRi(1n, 1n),
    addRi(7n, 1n),
    cmpRr(7n, 6n),
    jcc("b", (p + "_cp"))
  );
  return xaAsm(xaAeadPolyBlk(a2, 4n, 896n, null), label((p + "_done")));
}

/** Emit `ymm_b <<<= n` within 32-bit lanes: one AVX-512VL vprold when `v512`, else shifts through `tmp`. */
// local
function xaAeadYrot(acc: unknown, b: unknown, tmp: unknown, n: unknown, v512: unknown): unknown {
  if (al_truthy(v512)) {
    return xaAeadVprold(acc, b, b, n);
  } else {
    return xaAeadVpor(xaAeadVpslld(xaAeadVpsrld(acc, tmp, b, (32n - n)), b, b, n), b, b, tmp);
  }
}

/**
 * Emit `a += b; d ^= a; d <<<= (16 or 8)` for all 4 groups: vprold when `v512`, else the vpshufb byte-rotate mask
 * at `[rsp + moff]` (224 for 16, 256 for 8).
 */
// local
function xaAeadCc8Ad(acc: unknown, moff: unknown, v512: unknown): unknown {
  const a0 = xaAsm(
    acc,
    vpadddYyy(0n, 0n, 1n),
    vpadddYyy(4n, 4n, 5n),
    vpadddYyy(8n, 8n, 9n),
    vpadddYyy(12n, 12n, 13n),
    vpxorYyy(3n, 3n, 0n),
    vpxorYyy(7n, 7n, 4n),
    vpxorYyy(11n, 11n, 8n),
    vpxorYyy(15n, 15n, 12n)
  );
  const n = ((moff === 224n) ? 16n : 8n);
  if (al_truthy(v512)) {
    return xaAeadVprold(xaAeadVprold(xaAeadVprold(xaAeadVprold(a0, 3n, 3n, n), 7n, 7n, n), 11n, 11n, n), 15n, 15n, n);
  } else {
    return xaAeadYpshufbM(xaAeadYpshufbM(xaAeadYpshufbM(xaAeadYpshufbM(a0, 3n, 3n, 4n, moff), 7n, 7n, 4n, moff), 11n, 11n, 4n, moff), 15n, 15n, 4n, moff);
  }
}

/**
 * Emit `c += d; b ^= c; b <<<= n` for all 4 groups; without `v512`, ymm11/ymm15 are spilled and borrowed as
 * rotate temporaries.
 */
// local
function xaAeadCc8Cb(acc: unknown, n: unknown, v512: unknown): unknown {
  const a0 = xaAsm(
    acc,
    vpadddYyy(2n, 2n, 3n),
    vpadddYyy(6n, 6n, 7n),
    vpadddYyy(10n, 10n, 11n),
    vpadddYyy(14n, 14n, 15n),
    vpxorYyy(1n, 1n, 2n),
    vpxorYyy(5n, 5n, 6n),
    vpxorYyy(9n, 9n, 10n),
    vpxorYyy(13n, 13n, 14n)
  );
  if (al_truthy(v512)) {
    return xaAeadYrot(xaAeadYrot(xaAeadYrot(xaAeadYrot(a0, 1n, 0n, n, true), 5n, 0n, n, true), 9n, 0n, n, true), 13n, 0n, n, true);
  } else {
    const a1 = xaAeadYst(xaAeadYst(a0, 4n, 320n, 11n), 4n, 352n, 15n);
    const a2 = xaAeadYrot(xaAeadYrot(xaAeadYrot(xaAeadYrot(a1, 1n, 11n, n, null), 5n, 15n, n, null), 9n, 11n, n, null), 13n, 15n, n, null);
    return xaAeadYld(xaAeadYld(a2, 11n, 4n, 320n), 15n, 4n, 352n);
  }
}

/** Emit `vpshufd` lane rotations `ib`, `ic`, `id` of rows b, c, d in all 4 groups (diagonalize / undiagonalize). */
// local
function xaAeadCc8Shuf(acc: unknown, ib: unknown, ic: unknown, id: unknown): unknown {
  const a0 = xaAeadVpshufd(xaAeadVpshufd(xaAeadVpshufd(xaAeadVpshufd(acc, 1n, 1n, ib), 5n, 5n, ib), 9n, 9n, ib), 13n, 13n, ib);
  const a1 = xaAeadVpshufd(xaAeadVpshufd(xaAeadVpshufd(xaAeadVpshufd(a0, 2n, 2n, ic), 6n, 6n, ic), 10n, 10n, ic), 14n, 14n, ic);
  return xaAeadVpshufd(xaAeadVpshufd(xaAeadVpshufd(xaAeadVpshufd(a1, 3n, 3n, id), 7n, 7n, id), 11n, 11n, id), 15n, 15n, id);
}

/**
 * Emit one Poly1305 block at `[rcx + disp]` when `poly` is true (interleaved with the vector rounds; mulx with
 * `fast`).
 */
// local
function xaAeadCc8MaybePoly(acc: unknown, poly: unknown, disp: unknown, fast: unknown): unknown {
  if (al_truthy(poly)) {
    return xaAeadPolyBlk(acc, 1n, disp, fast);
  } else {
    return acc;
  }
}

/**
 * Emit one ChaCha20 double round on all 8 blocks; with `poly`, also hash 3 ciphertext blocks at `[rcx + 0..47]`.
 * `fast` selects the AVX-512VL rotates and the BMI2 multiplies.
 */
// local
function xaAeadCc8Dround(acc: unknown, poly: unknown, fast: unknown): unknown {
  const a0 = xaAeadCc8MaybePoly(xaAeadCc8Cb(xaAeadCc8Ad(acc, 224n, fast), 12n, fast), poly, 0n, fast);
  const a1 = xaAeadCc8MaybePoly(xaAeadCc8Cb(xaAeadCc8Ad(a0, 256n, fast), 7n, fast), poly, 16n, fast);
  const a2 = xaAeadCc8Cb(xaAeadCc8Ad(xaAeadCc8Shuf(a1, 57n, 78n, 147n), 224n, fast), 12n, fast);
  const a3 = xaAeadCc8Cb(xaAeadCc8Ad(xaAeadCc8MaybePoly(a2, poly, 32n, fast), 256n, fast), 7n, fast);
  return xaAeadCc8Shuf(a3, 147n, 78n, 57n);
}

/**
 * Emit the feed-forward and output of group `g` using the temporary `t`: XOR with `[rsi]` into `[rdi]` (`ks` nil)
 * or store the raw keystream to `[rsp + 384]` (`ks` true). Block 2g lands at offset 128g, block 2g + 1 at 128g + 64.
 */
// local
function xaAeadCc8Out(acc: unknown, g: unknown, t: unknown, ks: unknown): unknown {
  const a = (4n * g);
  const b = (a + 1n);
  const c = (a + 2n);
  const d = (a + 3n);
  const off = (128n * g);
  const a0 = xaAeadYpadddM(xaAeadYpadddM(xaAeadYpadddM(xaAeadYpadddM(acc, a, a, 4n, 0n), b, b, 4n, 32n), c, c, 4n, 64n), d, d, 4n, (96n + (32n * g)));
  const a1 = xaAeadVperm2i128(xaAeadVperm2i128(xaAeadVperm2i128(xaAeadVperm2i128(a0, t, a, b, 32n), a, a, b, 49n), b, c, d, 32n), c, c, d, 49n);
  if (al_truthy(ks)) {
    return xaAeadYst(xaAeadYst(xaAeadYst(xaAeadYst(a1, 4n, (384n + off), t), 4n, (416n + off), b), 4n, (448n + off), a), 4n, (480n + off), c);
  } else {
    const x0 = xaAeadYst(xaAeadYpxorM(a1, t, t, 6n, off), 7n, off, t);
    const x1 = xaAeadYst(xaAeadYpxorM(x0, b, b, 6n, (off + 32n)), 7n, (off + 32n), b);
    const x2 = xaAeadYst(xaAeadYpxorM(x1, a, a, 6n, (off + 64n)), 7n, (off + 64n), a);
    return xaAeadYst(xaAeadYpxorM(x2, c, c, 6n, (off + 96n)), 7n, (off + 96n), c);
  }
}

/** Emit `[rsp + off] += 8 blocks` for the 4 row-3 counter words at `[rsp + 96..223]` (clobbers ymm0). */
// local
function xaAeadCc8StepCtrs(acc: unknown, off: unknown): unknown {
  if ((off > 192n)) {
    return acc;
  } else {
    return xaAeadCc8StepCtrs(xaAeadYst(xaAeadYpadddM(xaAeadYld(acc, 0n, 4n, off), 0n, 0n, 4n, 288n), 4n, off, 0n), (off + 32n));
  }
}

/**
 * Emit one 512-byte ChaCha20 batch with label prefix `p`: 10 double rounds (hashing the 32 ciphertext blocks at
 * `[rcx]` when `poly`, advancing rcx by 512), output per `ks`, and the 4 row-3 counters advanced by 8 blocks.
 */
// local
function xaAeadCc8Batch(acc: unknown, p: unknown, poly: unknown, ks: unknown, fast: unknown): unknown {
  const a4 = xaAeadCc8Dround(xaAsm(xaAeadStq(xaAsm(xaAeadCc8Ld(acc), movRi(0n, 10n)), 4n, 960n, 0n), label((p + "_rnd"))), poly, fast);
  const a5 = xaAeadStq(xaAsm(xaAeadLdq((al_truthy(poly) ? xaAsm(a4, addRi(1n, 48n)) : a4), 0n, 4n, 960n), subRi(0n, 1n)), 4n, 960n, 0n);
  const a6 = xaAsm(a5, jcc("ne", (p + "_rnd")));
  return xaAeadCc8Fin((
    al_truthy(poly)
      ? xaAsm(xaAeadPolyBlk(xaAeadPolyBlk(a6, 1n, 0n, fast), 1n, 16n, fast), addRi(1n, 32n))
      : a6
  ), ks);
}

/** Emit the batch state load (rows 0..2 shared, row 3 per group) into ymm0..15. */
// local
function xaAeadCc8Ld(acc: unknown): unknown {
  const a0 = xaAeadYld(xaAeadYld(xaAeadYld(xaAeadYld(acc, 0n, 4n, 0n), 1n, 4n, 32n), 2n, 4n, 64n), 3n, 4n, 96n);
  const a1 = xaAeadYld(xaAeadYld(xaAeadYld(xaAeadYld(a0, 4n, 4n, 0n), 5n, 4n, 32n), 6n, 4n, 64n), 7n, 4n, 128n);
  const a2 = xaAeadYld(xaAeadYld(xaAeadYld(xaAeadYld(a1, 8n, 4n, 0n), 9n, 4n, 32n), 10n, 4n, 64n), 11n, 4n, 160n);
  return xaAeadYld(xaAeadYld(xaAeadYld(xaAeadYld(a2, 12n, 4n, 0n), 13n, 4n, 32n), 14n, 4n, 64n), 15n, 4n, 192n);
}

/** Emit the feed-forward and output of all 4 groups (per `ks`) and step the counters by 8 blocks. */
// local
function xaAeadCc8Fin(acc: unknown, ks: unknown): unknown {
  const a8 = xaAeadCc8Out(xaAeadCc8Out(xaAeadCc8Out(xaAeadYst(acc, 4n, 320n, 15n), 0n, 15n, ks), 1n, 15n, ks), 2n, 15n, ks);
  return xaAeadCc8StepCtrs(xaAeadCc8Out(xaAeadYld(a8, 15n, 4n, 320n), 3n, 0n, ks), 96n);
}

/**
 * Emit the Poly1305 key setup from the OTK r || s at `[rsp + off]`: clamped r0 in r11, r1 and s1 at `[rsp + 920/928]`,
 * pad s at `[rsp + 936..951]`, and h = 0.
 */
// local
function xaAeadCc8PolyKey(acc: unknown, off: unknown): unknown {
  const a0 = xaAeadLdq(acc, 11n, 4n, off);
  const a1 = xaAeadLdq(xaAsm(a0, movRi(8n, 1152921487695413247n), andRr(11n, 8n)), 9n, 4n, (off + 8n));
  const a2 = xaAeadStq(xaAsm(a1, movRi(8n, 1152921487695413244n), andRr(9n, 8n)), 4n, 920n, 9n);
  const a3 = xaAeadStq(xaAsm(a2, movRr(10n, 9n), shrRi(10n, 2n), addRr(10n, 9n)), 4n, 928n, 10n);
  const a4 = xaAeadStq(xaAeadLdq(xaAeadStq(xaAeadLdq(a3, 8n, 4n, (off + 16n)), 4n, 936n, 8n), 8n, 4n, (off + 24n)), 4n, 944n, 8n);
  return xaAsm(a4, xorRr(14n, 14n), xorRr(3n, 3n), xorRr(5n, 5n));
}

/**
 * Emit the leaf prologue: callee-saved pushes, frame, ChaCha20 rows, counters and masks; then in_len <= 448 branches to
 * `.Lcc_small`, in_len >= 512 to `.Lcc_vg` (block 0 stitched into batch 0; an open goes on to `.Lcc_mb`), and 449..511
 * falls through (`.Lcc_mb`).
 */
// local
function xaAeadCc8Setup(acc: unknown): unknown {
  const a0 = xaAeadStq(xaAsm(acc, label("rt_aead_chacha20_avx2"), push(3n), push(5n), push(14n), subRi(4n, 2272n)), 4n, 912n, 7n);
  const a1 = xaAeadStoreU32s(a0, 0n, 0n, [
    1634760805n,
    857760878n,
    2036477234n,
    1797285236n,
    1634760805n,
    857760878n,
    2036477234n,
    1797285236n
  ]);
  const a2 = xaAeadYbcastM(xaAeadLdq(a1, 0n, 7n, 0n), 0n, 0n, 0n);
  const a3 = xaAeadYst(xaAeadYbcastM(xaAeadYst(a2, 4n, 32n, 0n), 0n, 0n, 16n), 4n, 64n, 0n);
  const a4 = xaAsm(
    xaAeadLdq(a3, 6n, 7n, 8n),
    movRi(0n, 1n),
    movMr32(4n, 896n, 0n),
    movRm32(0n, 6n, 0n),
    movMr32(4n, 900n, 0n),
    movRm32(0n, 6n, 4n),
    movMr32(4n, 904n, 0n),
    movRm32(0n, 6n, 8n),
    movMr32(4n, 908n, 0n)
  );
  const a5 = xaAeadYpadddM(xaAeadStoreU32s(xaAeadYbcastM(a4, 0n, 4n, 896n), 0n, 320n, [0n, 0n, 0n, 0n, 1n, 0n, 0n, 0n]), 0n, 0n, 4n, 320n);
  const a6 = xaAeadStoreU32s(xaAeadYst(a5, 4n, 96n, 0n), 0n, 320n, [2n, 0n, 0n, 0n, 2n, 0n, 0n, 0n]);
  const a7 = xaAeadYst(xaAeadYpadddM(xaAeadYst(xaAeadYpadddM(a6, 0n, 0n, 4n, 320n), 4n, 128n, 0n), 0n, 0n, 4n, 320n), 4n, 160n, 0n);
  const a8 = xaAeadYst(xaAeadYpadddM(a7, 0n, 0n, 4n, 320n), 4n, 192n, 0n);
  const a9 = xaAeadStoreU32s(a8, 0n, 224n, [16777986n, 84150022n, 151522058n, 218894094n, 16777986n, 84150022n, 151522058n, 218894094n]);
  const a10 = xaAeadStoreU32s(a9, 0n, 256n, [33619971n, 100992007n, 168364043n, 235736079n, 33619971n, 100992007n, 168364043n, 235736079n]);
  return xaAsm(
    xaAeadLdq(xaAeadStoreU32s(a10, 0n, 288n, [8n, 0n, 0n, 0n, 8n, 0n, 0n, 0n]), 8n, 7n, 40n),
    cmpRi(8n, 448n),
    jcc("be", ".Lcc_small"),
    cmpRi(8n, 512n),
    jcc("ae", ".Lcc_vg")
  );
}

/**
 * in_len <= 448: block 7's counter 8 -> 0, so one keystream batch gives blocks 1..7 at `[rsp + 384..831]` and block 0
 * (the OTK) at `[rsp + 832]`; then the AAD pass and the shared tail XOR (zero scalar block-0 call).
 */
// local
function xaAeadCc8Small(acc: unknown): unknown {
  const a0 = xaAeadCc8Batch(xaAsm(acc, label(".Lcc_small"), movRi(0n, 0n), movMr32(4n, 208n, 0n)), ".Lcc_bs", null, true, null);
  return xaAsm(
    xaAeadLdq(xaAeadCc8Aad(xaAeadCc8PolyKey(a0, 832n), ".Lcc_saad"), 0n, 4n, 952n),
    cmpRi(0n, 0n),
    jcc("e", ".Lcc_hrest"),
    jmp(".Lcc_tgo")
  );
}

/**
 * Emit the AAD pass (label prefix `p`) and the CTR state: rsi = in, rdi = out, rcx = ciphertext base (in for open,
 * out for seal), remaining length at `[rsp + 952]`, ciphertext base at `[rsp + 968]`.
 */
// local
function xaAeadCc8Aad(acc: unknown, p: unknown): unknown {
  return xaAeadCc8Io(xaAeadPolyBuf(xaAeadLdq(xaAeadLdq(xaAeadLdq(acc, 7n, 4n, 912n), 1n, 7n, 16n), 6n, 7n, 24n), p));
}

/** Emit the CTR state only (rsi, rdi, rcx, `[rsp + 952]`, `[rsp + 968]` as above). */
// local
function xaAeadCc8Io(acc: unknown): unknown {
  const a2 = xaAeadLdq(xaAeadLdq(xaAeadLdq(xaAeadLdq(acc, 0n, 4n, 912n), 6n, 0n, 32n), 7n, 0n, 48n), 8n, 0n, 40n);
  const a3 = xaAeadLdq(xaAsm(xaAeadStq(a2, 4n, 952n, 8n), movRr(1n, 7n)), 8n, 0n, 64n);
  return xaAeadStq(xaAsm(a3, testRr(8n, 8n), cmovcc("ne", 1n, 6n)), 4n, 968n, 1n);
}

/** Emit `rsi += 512; rdi += 512; [rsp + 952] -= 512`. */
// local
function xaAeadCc8Advance(acc: unknown): unknown {
  return xaAeadStq(xaAsm(xaAeadLdq(xaAsm(acc, addRi(6n, 512n), addRi(7n, 512n)), 0n, 4n, 952n), subRi(0n, 512n)), 4n, 952n, 0n);
}

/**
 * Emit a batch loop with label prefix `p` (`fast` = AVX-512VL + BMI2), entered after the stitched first batch
 * (`.Lcc_vg`): each batch hashes the previous batch's ciphertext; exits to `.Lcc_tail` with fewer than 512 bytes left.
 */
// local
function xaAeadCc8Bulk(acc: unknown, p: unknown, fast: unknown): unknown {
  const a2 = xaAsm(
    xaAeadLdq(xaAsm(acc, label((p + "_loop"))), 0n, 4n, 952n),
    cmpRi(0n, 512n),
    jcc("b", ".Lcc_tail")
  );
  return xaAsm(xaAeadCc8Advance(xaAeadCc8Batch(a2, (p + "_b1"), true, null, fast)), jmp((p + "_loop")));
}

/**
 * Emit the 1..511-byte tail (one keystream batch into `[rsp + 384]`, XOR 8 then 1 bytes at a time), the remaining
 * ciphertext hash from rcx to the end, and the length block.
 */
// local
function xaAeadCc8Tail(acc: unknown): unknown {
  const a0 = xaAsm(
    xaAeadLdq(xaAsm(acc, label(".Lcc_tail")), 0n, 4n, 952n),
    cmpRi(0n, 0n),
    jcc("e", ".Lcc_hrest")
  );
  const a2 = xaSimdKsTail(xaAeadCc8Batch(a0, ".Lcc_bt", null, true, null), ".Lcc_txor", 952n, 384n, ".Lcc_hrest");
  const a3 = xaAeadLdq(xaAeadAddqM(xaAeadLdq(xaAeadLdq(a2, 0n, 4n, 912n), 6n, 0n, 40n), 6n, 4n, 968n), 0n, 4n, 912n);
  const a4 = xaAeadPolyBuf(xaAsm(a3, subRr(6n, 1n)), ".Lcc_ct");
  const a5 = xaAeadLdq(xaAeadStq(xaAeadLdq(xaAeadLdq(a4, 0n, 4n, 912n), 8n, 0n, 24n), 4n, 896n, 8n), 8n, 0n, 40n);
  return xaAeadPolyBlk(xaAeadStq(a5, 4n, 904n, 8n), 4n, 896n, null);
}

/**
 * Emit the final reduction, tag store (seal) or constant-time compare (open: a match decrypts at `.Lcc_dec` and comes
 * back with r8 = 1, a mismatch returns 0 with the output untouched), frame wipe, `vzeroall`, GPR clears, epilogue.
 */
// local
function xaAeadCc8Final(acc: unknown): unknown {
  const a0 = xaAeadAdcRi8(xaAsm(acc, movRr(8n, 14n), addRi(8n, 5n), movRr(9n, 3n)), 9n, 0n);
  const a1 = xaAsm(xaAeadAdcRi8(a0, 5n, 0n), shrRi(5n, 2n), cmovcc("ne", 14n, 8n), cmovcc("ne", 3n, 9n));
  const a2 = xaAeadAdcqM(xaAeadAddqM(a1, 14n, 4n, 936n), 3n, 4n, 944n);
  const a3 = xaAeadLdq(xaAeadLdq(xaAeadLdq(a2, 0n, 4n, 912n), 2n, 0n, 56n), 8n, 0n, 64n);
  const a4 = xaAsm(
    xaAeadStq(xaAeadStq(xaAsm(a3, testRr(8n, 8n), jcc("ne", ".Lcc_chk")), 2n, 0n, 14n), 2n, 8n, 3n),
    movRi(8n, 1n),
    jmp(".Lcc_exit"),
    label(".Lcc_chk")
  );
  const a5 = xaAsm(
    xaAeadXorqM(xaAeadXorqM(a4, 14n, 2n, 0n), 3n, 2n, 8n),
    xorRr(8n, 8n),
    orRr(14n, 3n),
    jcc("e", ".Lcc_dec")
  );
  const a7 = xaAeadWipeFrame(xaAsm(a5, label(".Lcc_exit"), vpxorYyy(0n, 0n, 0n)), 0n, 31n);
  return xaAsm(
    xaAeadVzeroall(a7),
    movRr(0n, 8n),
    xorRr(11n, 11n),
    xorRr(10n, 10n),
    xorRr(9n, 9n),
    xorRr(8n, 8n),
    xorRr(2n, 2n),
    xorRr(1n, 1n),
    xorRr(6n, 6n),
    xorRr(7n, 7n),
    addRi(4n, 2272n),
    pop(14n),
    pop(5n),
    pop(3n),
    ret()
  );
}

/** Emit the fused ChaCha20-Poly1305 leaf `rt_aead_chacha20_avx2(rdi = ctx) -> rax = 1 ok / 0 tag mismatch`. */
// local
function xaRtAeadChacha20Onto(acc: unknown): unknown {
  const a0 = xaSimdCc8Mid(xaAeadCc8Setup(acc));
  return xaSimdCc8Dec(xaSimdCc8Vg(xaAeadCc8Small(xaAeadCc8Final(xaAeadCc8Tail(xaAeadCc8Bulk(xaAeadCc8Bulk(a0, ".Lcz", true), ".Lcc", null))))));
}

/** Emit BMI2 `rorx dst, src, imm8` (64-bit rotate right without flags). */
// local
function xaAeadRorx(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaAeadEmitBytes(acc, [
    196n,
    (((dst >= 8n) ? 0n : 128n) + 64n + ((src >= 8n) ? 0n : 32n) + 3n),
    251n,
    240n,
    xaMdModrm(dst, src),
    imm
  ]);
}

/** Emit BMI1 `andn dst, a, b` (dst = ~a & b). */
// local
function xaAeadAndn(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaAeadEmitBytes(acc, [
    196n,
    (((dst >= 8n) ? 0n : 128n) + 64n + ((b >= 8n) ? 0n : 32n) + 2n),
    (128n + ((15n - a) * 8n)),
    242n,
    xaMdModrm(dst, b)
  ]);
}

/** Emit VEX.128 `vpsrlq` (`ext` 2) or `vpsllq` (`ext` 6) `xmm_dst, xmm_src, imm8`. */
// local
function xaAeadXshq(acc: unknown, ext: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaAeadVx(acc, 0n, 1n, 1n, dst, 115n, ext, src, imm);
}

/** Emit VEX.128 `vpaddq xmm_dst, xmm_a, xmm_b`. */
// local
function xaAeadXpaddq(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaAeadVx(acc, 0n, 1n, 1n, a, 212n, dst, b, -1n);
}

/** Emit `t ^= rotr(x, r)` on both 64-bit lanes of xmm `x` (temporary `u`). */
// local
function xaAeadXrotrAcc(acc: unknown, t: unknown, u: unknown, x: unknown, r: unknown): unknown {
  return xaAeadXvpxor(xaAeadXvpxor(xaAeadXshq(xaAeadXshq(acc, 2n, u, x, r), 6n, 12n, x, (64n - r)), t, t, u), t, t, 12n);
}

/** Emit `t = rotr(x, r1) ^ rotr(x, r2) ^ (x >> s)` on both lanes of xmm `x` (temporaries `u`, xmm12): s0 or s1. */
// local
function xaAeadXsigma(acc: unknown, t: unknown, u: unknown, x: unknown, r1: unknown, r2: unknown, s: unknown): unknown {
  return xaAeadXrotrAcc(xaAeadXrotrAcc(xaAeadXshq(acc, 2n, t, x, s), t, u, x, r1), t, u, x, r2);
}

/**
 * Emit schedule step `s` (0..31) for words 2s + 16 and 2s + 17 into the ring register xmm(s mod 8), then store
 * W + K for them at [rsp + 128 + 16 s] (K from its frame copy at [rsp + 704]).
 */
// local
function xaAeadSha512Xsched(acc: unknown, s: unknown): unknown {
  const j = al_mod(s, 8n);
  const x0 = j;
  const x1 = al_mod((j + 1n), 8n);
  const x4 = al_mod((j + 4n), 8n);
  const x5 = al_mod((j + 5n), 8n);
  const x7 = al_mod((j + 7n), 8n);
  const a0 = xaAeadVx(xaAeadVx(acc, 0n, 1n, 3n, x1, 15n, 8n, x0, 8n), 0n, 1n, 3n, x5, 15n, 9n, x4, 8n);
  const a1 = xaAeadXsigma(xaAeadXsigma(a0, 10n, 11n, 8n, 1n, 8n, 7n), 8n, 11n, x7, 19n, 61n, 6n);
  const a2 = xaAeadXpaddq(xaAeadXpaddq(xaAeadXpaddq(a1, x0, x0, 10n), x0, x0, 9n), x0, x0, 8n);
  return xaAeadVxm(xaAeadVxm(a2, 0n, 1n, 1n, x0, 212n, 9n, 4n, (832n + (16n * s)), -1n), 0n, 2n, 1n, 0n, 127n, 9n, 4n, (128n + (16n * s)), -1n);
}

/** Emit the 16 big-endian message words of the block at rsi into xmm0..xmm7 and W + K into [rsp + 0..127]. */
// local
function xaAeadSha512Xload(acc: unknown, i: unknown): unknown {
  if ((i > 7n)) {
    return acc;
  } else {
    const a0 = xaAeadVxm(xaAeadVxm(acc, 0n, 2n, 1n, 0n, 111n, i, 6n, (16n * i), -1n), 0n, 1n, 2n, i, 0n, i, 4n, 640n, -1n);
    const a1 = xaAeadVxm(xaAeadVxm(a0, 0n, 1n, 1n, i, 212n, 9n, 4n, (704n + (16n * i)), -1n), 0n, 2n, 1n, 0n, 127n, 9n, 4n, (16n * i), -1n);
    return xaAeadSha512Xload(a1, (i + 1n));
  }
}

/**
 * Emit round `t` on state registers `sv` = (a b c d e f g h); `bc` holds b ^ c and receives a ^ b for the next round
 * in `ab` (the two alternate), temporaries r10, r11.
 */
// local
function xaAeadSha512Round(acc: unknown, t: unknown, sv: unknown, bc: unknown, ab: unknown): unknown {
  const a = nth(0n, sv);
  const b = nth(1n, sv);
  const c = nth(2n, sv);
  const d = nth(3n, sv);
  const e = nth(4n, sv);
  const f = nth(5n, sv);
  const g = nth(6n, sv);
  const h = nth(7n, sv);
  const a0 = xaAeadAddqM(xaAeadRorx(xaAeadRorx(acc, 10n, e, 14n), 11n, e, 18n), h, 4n, (8n * t));
  const a1 = xaAeadAndn(xaAsm(xaAeadRorx(xaAsm(a0, xorRr(10n, 11n)), 11n, e, 41n), xorRr(10n, 11n)), 11n, e, g);
  const a2 = xaAsm(
    a1,
    addRr(10n, 11n),
    movRr(11n, e),
    andRr(11n, f),
    addRr(10n, 11n),
    addRr(h, 10n),
    addRr(d, h)
  );
  const a3 = xaAsm(
    xaAeadRorx(xaAsm(xaAeadRorx(xaAeadRorx(a2, 10n, a, 28n), 11n, a, 34n), xorRr(10n, 11n)), 11n, a, 39n),
    xorRr(10n, 11n)
  );
  return xaAsm(a3, addRr(h, 10n), movRr(ab, a), xorRr(ab, b), andRr(bc, ab), xorRr(bc, b), addRr(h, bc));
}

/**
 * Move items alternately from the forward lists `r` (2 at a time) and `v` (1 at a time) onto the reverse
 * accumulator until both are empty.
 */
// local
function xaAeadInterleave(acc: unknown, r: unknown, v: unknown): unknown {
  if (((r === null) && (v === null))) {
    return acc;
  } else {
    const pr = xaAeadPushN(acc, r, 2n);
    const pv = xaAeadPushN(head(pr), v, 1n);
    return xaAeadInterleave(head(pv), tail(pr), tail(pv));
  }
}

/** State register names after one round: (h a b c d e f g). */
export function xaAeadSha512Rot(sv: unknown): unknown {
  return [
    nth(7n, sv),
    nth(0n, sv),
    nth(1n, sv),
    nth(2n, sv),
    nth(3n, sv),
    nth(4n, sv),
    nth(5n, sv),
    nth(6n, sv)
  ];
}

/** Emit rounds t..79 two at a time; while t < 64 each pair is interleaved with schedule step t / 2. */
// local
function xaAeadSha512Rounds(acc: unknown, t: unknown, sv: unknown, bc: unknown, ab: unknown): unknown {
  if ((t > 79n)) {
    return acc;
  } else {
    const r = reverse(xaAeadSha512Round(xaAeadSha512Round(null, t, sv, bc, ab), (t + 1n), xaAeadSha512Rot(sv), ab, bc));
    const v = ((t < 64n) ? reverse(xaAeadSha512Xsched(null, al_div(t, 2n))) : null);
    return xaAeadSha512Rounds(xaAeadInterleave(acc, r, v), (t + 2n), xaAeadSha512Rot(xaAeadSha512Rot(sv)), bc, ab);
  }
}

/** Emit `[r14 + 8 i] += reg` for the state registers `regs` from word i (r14 = st). */
// local
function xaAeadSha512Addback(acc: unknown, regs: unknown, i: unknown): unknown {
  if ((regs === null)) {
    return acc;
  } else {
    return xaAeadSha512Addback(xaAeadGm(acc, [1n], head(regs), 14n, (8n * i), null), tail(regs), (i + 1n));
  }
}

/** Emit `reg = [r14 + 8 i]` for the state registers `regs` from word i. */
// local
function xaAeadSha512Loadst(acc: unknown, regs: unknown, i: unknown): unknown {
  if ((regs === null)) {
    return acc;
  } else {
    return xaAeadSha512Loadst(xaAeadLdq(acc, head(regs), 14n, (8n * i)), tail(regs), (i + 1n));
  }
}

/**
 * Copy the 640-byte K table at rcx into [rsp + 704..1343] (16 bytes at a time through xmm8), so the interleaved
 * schedule addresses it from rsp while every other GPR holds round state.
 */
// local
function xaAeadSha512Kcopy(acc: unknown, i: unknown): unknown {
  if ((i > 39n)) {
    return acc;
  } else {
    return xaAeadSha512Kcopy(xaAsm(acc, movdquXm(8n, 1n, (16n * i)), movdquMx(4n, (704n + (16n * i)), 8n)), (i + 1n));
  }
}

/** Zero the 1344-byte SHA-512 frame (W + K, mask, saved pointers and K copy; xmm1 = 0) and then xmm0..xmm15. */
// local
function xaAeadSha512Wipe(acc: unknown): unknown {
  return xaAeadZeroXmms(xaAeadWipe16(acc, 0n, 84n), 0n);
}

/**
 * Emit `rt_sha512_blocks_hw` (state a..h in rax, rbx, rcx, rdx, rsi, rdi, r8, r9; after 80 rounds the names have
 * rotated back to the start, since 80 is a multiple of 8). The frame and every xmm register are zeroed before return.
 */
// local
function xaRtSha512BlocksOnto(acc: unknown): unknown {
  const sv = [0n, 3n, 1n, 2n, 6n, 7n, 8n, 9n];
  const a0 = xaAeadSha512Kcopy(xaAsm(acc, label("rt_sha512_blocks_hw"), push(3n), push(5n), push(14n), subRi(4n, 1344n)), 0n);
  const a1 = xaAeadStq(xaAeadStq(xaAeadStq(xaAeadStq(a0, 4n, 656n, 7n), 4n, 664n, 6n), 4n, 672n, 2n), 4n, 680n, 1n);
  const a2 = xaAeadStoreU32s(a1, 0n, 640n, [67438087n, 66051n, 202182159n, 134810123n]);
  const a3 = xaAsm(a2, label(".Lsha512_blk"), movRm(6n, 4n, 664n));
  const a4 = xaAeadSha512Loadst(xaAsm(xaAeadSha512Xload(a3, 0n), movRm(14n, 4n, 656n)), sv, 0n);
  const a5 = xaAeadSha512Rounds(xaAsm(a4, movRr(5n, 3n), xorRr(5n, 1n)), 0n, sv, 5n, 14n);
  const a6 = xaAeadSha512Addback(xaAsm(a5, movRm(14n, 4n, 656n)), sv, 0n);
  return xaAsm(
    a6,
    movRm(0n, 4n, 664n),
    addRi(0n, 128n),
    movMr(4n, 664n, 0n),
    movRm(0n, 4n, 672n),
    subRi(0n, 1n),
    movMr(4n, 672n, 0n),
    jcc("ne", ".Lsha512_blk"),
    pxorXx(1n, 1n),
    xaAeadSha512Wipe,
    xorRr(10n, 10n),
    xorRr(11n, 11n),
    xorRr(9n, 9n),
    xorRr(8n, 8n),
    xorRr(7n, 7n),
    xorRr(6n, 6n),
    xorRr(2n, 2n),
    xorRr(1n, 1n),
    movRi(0n, 1n),
    addRi(4n, 1344n),
    pop(14n),
    pop(5n),
    pop(3n),
    ret()
  );
}

/**
 * Emit `rt_sha512_hw_probe(rdi) -> rax`: 3 when AVX is usable, CPUID.7.0:EBX has BMI1 (bit 3) and BMI2 (bit 8) and
 * the environment has no `ALIEN_NO_HW_SHA=1`, else 1 (portable).
 */
// local
function xaRtSha512ProbeOnto(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_sha512_hw_probe"),
    xorRr(11n, 11n),
    movRrip(8n, "rt_cli_envp"),
    cmpRi(8n, 0n),
    jcc("e", ".Lshap_cpuid"),
    subRi(4n, 24n),
    movRi(0n, 1162431553n),
    movMr32(4n, 0n, 0n),
    movRi(0n, 1330536270n),
    movMr32(4n, 4n, 0n),
    movRi(0n, 1599555679n),
    movMr32(4n, 8n, 0n),
    movRi(0n, 1027688531n),
    movMr32(4n, 12n, 0n),
    label(".Lshap_env_lp"),
    movRm(9n, 8n, 0n),
    cmpRi(9n, 0n),
    jcc("e", ".Lshap_env_none"),
    addRi(8n, 8n),
    movRr(10n, 4n),
    movRi(11n, 16n),
    label(".Lshap_env_cmp"),
    cmpRi(11n, 0n),
    jcc("e", ".Lshap_env_hit"),
    movzxRm8(0n, 9n, 0n),
    movzxRm8(2n, 10n, 0n),
    cmpRr(0n, 2n),
    jcc("ne", ".Lshap_env_lp"),
    addRi(9n, 1n),
    addRi(10n, 1n),
    subRi(11n, 1n),
    jmp(".Lshap_env_cmp"),
    label(".Lshap_env_hit"),
    movzxRm8(0n, 9n, 0n),
    cmpRi(0n, 49n),
    jcc("ne", ".Lshap_env_chk2"),
    movzxRm8(0n, 9n, 1n),
    cmpRi(0n, 0n),
    jcc("ne", ".Lshap_env_lp"),
    addRi(4n, 24n),
    movRi(0n, 1n),
    ret(),
    label(".Lshap_env_chk2"),
    cmpRi(0n, 50n),
    jcc("ne", ".Lshap_env_lp"),
    movzxRm8(0n, 9n, 1n),
    cmpRi(0n, 0n),
    jcc("ne", ".Lshap_env_lp"),
    movRi(11n, 1n),
    jmp(".Lshap_env_done"),
    label(".Lshap_env_none"),
    xorRr(11n, 11n),
    label(".Lshap_env_done"),
    addRi(4n, 24n),
    label(".Lshap_cpuid"),
    push(3n),
    movRi(8n, 1n),
    movRi(0n, 1n),
    xorRr(1n, 1n),
    cpuid(),
    andRi(1n, 402653184n),
    cmpRi(1n, 402653184n),
    jcc("ne", ".Lshap_done"),
    xorRr(1n, 1n),
    xgetbv(),
    movRr(10n, 0n),
    andRi(0n, 6n),
    cmpRi(0n, 6n),
    jcc("ne", ".Lshap_done"),
    xorRr(0n, 0n),
    xorRr(1n, 1n),
    cpuid(),
    cmpRi(0n, 7n),
    jcc("b", ".Lshap_done"),
    movRi(0n, 7n),
    xorRr(1n, 1n),
    cpuid(),
    movRr(9n, 3n),
    andRi(3n, 264n),
    cmpRi(3n, 264n),
    jcc("ne", ".Lshap_done"),
    movRi(8n, 3n),
    testRr(11n, 11n),
    jcc("ne", ".Lshap_done"),
    andRi(10n, 230n),
    cmpRi(10n, 230n),
    jcc("ne", ".Lshap_done"),
    movRi(0n, 3221291040n),
    andRr(9n, 0n),
    cmpRr(9n, 0n),
    jcc("ne", ".Lshap_done"),
    movRi(8n, 7n),
    label(".Lshap_done"),
    pop(3n),
    movRr(0n, 8n),
    ret()
  );
}

/** Emit a VEX.256.66 register-form instruction `opc` in map mm (1 = 0F, 2 = 0F38, 3 = 0F3A): dst <- src1 op src2. */
// local
function xaPqV3(acc: unknown, mm: unknown, opc: unknown, dst: unknown, src1: unknown, src2: unknown, imm: unknown): unknown {
  return xaAeadVx(acc, 1n, 1n, mm, src1, opc, dst, src2, imm);
}

/** Emit a VEX.256.66.0F shift-by-immediate (opc 0x72 dword / 0x73 qword, ModRM.reg = ext) of src into dst. */
// local
function xaPqVsh(acc: unknown, opc: unknown, ext: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaAeadVx(acc, 1n, 1n, 1n, dst, opc, ext, src, imm);
}

/** Broadcast the 32-bit constant k into every dword of ymm y through eax (`vmovd` + `vpbroadcastd`). */
// local
function xaPqBcast(acc: unknown, y: unknown, k: unknown): unknown {
  return xaAeadVx(xaAeadVx(xaAsm(acc, movRi(0n, k)), 0n, 1n, 1n, 0n, 110n, y, 0n, -1n), 1n, 1n, 2n, 0n, 88n, y, y, -1n);
}

/** Keccak rho rotation offset of lane i = x + 5y. */
export function xaPqKkRho(i: unknown): unknown {
  return nth(
    i,
    [
      0n,
      1n,
      62n,
      28n,
      27n,
      36n,
      44n,
      6n,
      55n,
      20n,
      3n,
      10n,
      43n,
      25n,
      39n,
      41n,
      45n,
      15n,
      21n,
      8n,
      18n,
      2n,
      61n,
      56n,
      14n
    ]
  );
}

/** Theta column parities C[x] into ymm x (x..4) from the state at base register s. */
// local
function xaPqKkCols(acc: unknown, s: unknown, x: unknown): unknown {
  if ((x > 4n)) {
    return acc;
  } else {
    return xaPqKkCols(xaAeadYpxorM(xaAeadYpxorM(xaAeadYpxorM(xaAeadYpxorM(xaAeadYld(acc, x, s, (32n * x)), x, x, s, (32n * (x + 5n))), x, x, s, (32n * (x + 10n))), x, x, s, (32n * (x + 15n))), x, x, s, (32n * (x + 20n))), s, (x + 1n));
  }
}

/** Theta D[x] = C[x - 1] ^ rotl(C[x + 1], 1) into ymm(5 + x) for x..4 (ymm10, ymm11 scratch). */
// local
function xaPqKkDs(acc: unknown, x: unknown): unknown {
  if ((x > 4n)) {
    return acc;
  } else {
    const c1 = al_mod((x + 1n), 5n);
    const c4 = al_mod((x + 4n), 5n);
    return xaPqKkDs(xaPqV3(xaPqV3(xaPqV3(xaPqVsh(acc, 115n, 2n, 10n, c1, 63n), 1n, 212n, 11n, c1, c1, -1n), 1n, 235n, 10n, 10n, 11n, -1n), 1n, 239n, (5n + x), 10n, c4, -1n), (x + 1n));
  }
}

/**
 * B[xo] into ymm xo for output row yo: source lane i = x + 5 xo with x = (3 yo + xo) mod 5 (the pi inverse),
 * theta-applied from memory and rotated by rho[i] (ymm10 scratch).
 */
// local
function xaPqKkBload(acc: unknown, s: unknown, yo: unknown, xo: unknown): unknown {
  const xs = al_mod(((3n * yo) + xo), 5n);
  const i = (xs + (5n * xo));
  const r = xaPqKkRho(i);
  const a1 = xaAeadYpxorM(acc, xo, (5n + xs), s, (32n * i));
  if ((r === 0n)) {
    return a1;
  } else {
    return xaPqV3(xaPqVsh(xaPqVsh(a1, 115n, 6n, 10n, xo, r), 115n, 2n, xo, xo, (64n - r)), 1n, 235n, xo, xo, 10n, -1n);
  }
}

/** Load B[xo..4] of output row yo. */
// local
function xaPqKkBloads(acc: unknown, s: unknown, yo: unknown, xo: unknown): unknown {
  if ((xo > 4n)) {
    return acc;
  } else {
    return xaPqKkBloads(xaPqKkBload(acc, s, yo, xo), s, yo, (xo + 1n));
  }
}

/** Chi outputs B[x] ^ (~B[x + 1] & B[x + 2]) of row yo for x = xo..4 to base register d, iota (ymm12) on lane 0. */
// local
function xaPqKkChi(acc: unknown, d: unknown, yo: unknown, xo: unknown): unknown {
  if ((xo > 4n)) {
    return acc;
  } else {
    const a1 = xaPqV3(xaPqV3(acc, 1n, 223n, 10n, al_mod((xo + 1n), 5n), al_mod((xo + 2n), 5n), -1n), 1n, 239n, 10n, 10n, xo, -1n);
    const a2 = (((yo === 0n) && (xo === 0n)) ? xaPqV3(a1, 1n, 239n, 10n, 10n, 12n, -1n) : a1);
    return xaPqKkChi(xaAeadYst(a2, d, (32n * (xo + (5n * yo))), 10n), d, yo, (xo + 1n));
  }
}

/** Rho, pi, chi and iota for output rows yo..4. */
// local
function xaPqKkRows(acc: unknown, s: unknown, d: unknown, yo: unknown): unknown {
  if ((yo > 4n)) {
    return acc;
  } else {
    return xaPqKkRows(xaPqKkChi(xaPqKkBloads(acc, s, yo, 0n), d, yo, 0n), s, d, (yo + 1n));
  }
}

/** One Keccak-f[1600] round on all four states, from base register s to base register d; rsi advances one constant. */
// local
function xaPqKkRound(acc: unknown, s: unknown, d: unknown): unknown {
  const a1 = xaPqKkDs(xaPqKkCols(acc, s, 0n), 0n);
  return xaPqKkRows(xaAsm(xaAeadVxm(a1, 1n, 1n, 2n, 0n, 89n, 12n, 6n, 0n, -1n), addRi(6n, 8n)), s, d, 0n);
}

/** Emit `rt_keccak4x_hw`: 12 iterations of two rounds (rdi -> frame -> rdi), then wipe the frame and every ymm. */
// local
function xaRtKeccak4xOnto(acc: unknown): unknown {
  const a0 = xaAsm(acc, label("rt_keccak4x_hw"), subRi(4n, 800n), movRi(1n, 12n), label(".Lk4_loop"));
  const a1 = xaPqKkRound(xaPqKkRound(a0, 7n, 4n), 4n, 7n);
  const a2 = xaAsm(a1, subRi(1n, 1n), jcc("ne", ".Lk4_loop"));
  const a3 = xaAeadWipeFrame(xaPqV3(a2, 1n, 239n, 0n, 0n, 0n, -1n), 0n, 25n);
  return xaAsm(xaAeadVzeroall(a3), addRi(4n, 800n), movRi(0n, 1n), ret());
}

/** Scalar Keccak register of lane column x: B / C lanes in rax, rbx, rcx, rdx, rbp; D lanes in r8..r12. */
// local
function xaPqSkB(x: unknown): unknown {
  return nth(x, [0n, 3n, 1n, 2n, 5n]);
}

/** Theta column parities C[x..4] into the B registers from the state at base register s. */
// local
function xaPqSkCols(acc: unknown, s: unknown, x: unknown): unknown {
  if ((x > 4n)) {
    return acc;
  } else {
    const c = xaPqSkB(x);
    return xaPqSkCols(xaAeadXorqM(xaAeadXorqM(xaAeadXorqM(xaAeadXorqM(xaAeadLdq(acc, c, s, (8n * x)), c, s, (8n * (x + 5n))), c, s, (8n * (x + 10n))), c, s, (8n * (x + 15n))), c, s, (8n * (x + 20n))), s, (x + 1n));
  }
}

/** Theta D[x] = C[x - 1] ^ rotl(C[x + 1], 1) into r(8 + x) for x..4. */
// local
function xaPqSkDs(acc: unknown, x: unknown): unknown {
  if ((x > 4n)) {
    return acc;
  } else {
    const d = (8n + x);
    return xaPqSkDs(xaAsm(
      acc,
      movRr(d, xaPqSkB(al_mod((x + 1n), 5n))),
      rorRi64(d, 63n),
      xorRr(d, xaPqSkB(al_mod((x + 4n), 5n)))
    ), (x + 1n));
  }
}

/** B[xo..4] of output row yo into the B registers: the pi-inverse source lane, theta-applied and rho-rotated. */
// local
function xaPqSkBloads(acc: unknown, s: unknown, yo: unknown, xo: unknown): unknown {
  if ((xo > 4n)) {
    return acc;
  } else {
    const xs = al_mod(((3n * yo) + xo), 5n);
    const i = (xs + (5n * xo));
    const r = xaPqKkRho(i);
    const b = xaPqSkB(xo);
    const a1 = xaAsm(xaAeadLdq(acc, b, s, (8n * i)), xorRr(b, (8n + xs)));
    return xaPqSkBloads(((r === 0n) ? a1 : xaAsm(a1, rorRi64(b, (64n - r)))), s, yo, (xo + 1n));
  }
}

/** Chi outputs of row yo for x = xo..4 to base register d through r13, iota from [rsi] on lane 0. */
// local
function xaPqSkChi(acc: unknown, d: unknown, yo: unknown, xo: unknown): unknown {
  if ((xo > 4n)) {
    return acc;
  } else {
    const a1 = xaAsm(
      acc,
      movRr(13n, xaPqSkB(al_mod((xo + 1n), 5n))),
      notR(13n),
      andRr(13n, xaPqSkB(al_mod((xo + 2n), 5n))),
      xorRr(13n, xaPqSkB(xo))
    );
    const a2 = (((yo === 0n) && (xo === 0n)) ? xaAeadXorqM(a1, 13n, 6n, 0n) : a1);
    return xaPqSkChi(xaAeadStq(a2, d, (8n * (xo + (5n * yo))), 13n), d, yo, (xo + 1n));
  }
}

/** Rho, pi, chi and iota for output rows yo..4. */
// local
function xaPqSkRows(acc: unknown, s: unknown, d: unknown, yo: unknown): unknown {
  if ((yo > 4n)) {
    return acc;
  } else {
    return xaPqSkRows(xaPqSkChi(xaPqSkBloads(acc, s, yo, 0n), d, yo, 0n), s, d, (yo + 1n));
  }
}

/** One scalar Keccak-f[1600] round from base register s to base register d; rsi advances one constant. */
// local
function xaPqSkRound(acc: unknown, s: unknown, d: unknown): unknown {
  return xaAsm(xaPqSkRows(xaPqSkDs(xaPqSkCols(acc, s, 0n), 0n), s, d, 0n), addRi(6n, 8n));
}

/** Store rax (zero) over the 25 frame lanes i..24. */
// local
function xaPqSkWipe(acc: unknown, i: unknown): unknown {
  if ((i > 24n)) {
    return acc;
  } else {
    return xaPqSkWipe(xaAeadStq(acc, 4n, (8n * i), 0n), (i + 1n));
  }
}

/**
 * Emit `rt_keccak1x_hw(rdi = 25-lane state, rsi = iota table) -> rax = 1`: scalar Keccak-f[1600] in 12 iterations of
 * two rounds (rdi -> 200-byte frame -> rdi); the frame and every scratch register are cleared before return.
 */
// local
function xaRtKeccak1xOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_keccak1x_hw"),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 200n),
    movRi(15n, 12n),
    label(".Lk1_loop")
  );
  const a1 = xaPqSkRound(xaPqSkRound(a0, 7n, 4n), 4n, 7n);
  const a2 = xaPqSkWipe(xaAsm(a1, subRi(15n, 1n), jcc("ne", ".Lk1_loop"), xorRr(0n, 0n)), 0n);
  return xaAsm(
    a2,
    xorRr(1n, 1n),
    xorRr(2n, 2n),
    xorRr(8n, 8n),
    xorRr(9n, 9n),
    xorRr(10n, 10n),
    xorRr(11n, 11n),
    addRi(4n, 200n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(5n),
    pop(3n),
    movRi(0n, 1n),
    ret()
  );
}

/** ML-DSA Montgomery reduction of the 64-bit products in ymm r: low dword of r = (x - t q) >> 32 (scratch t). */
// local
function xaPqDmont(acc: unknown, r: unknown, t: unknown): unknown {
  return xaPqVsh(xaPqV3(xaPqV3(xaPqV3(acc, 2n, 40n, t, r, 14n, -1n), 2n, 40n, t, t, 15n, -1n), 1n, 251n, r, r, t, -1n), 115n, 2n, r, r, 32n);
}

/** ML-DSA reduce32 of the dwords of ymm r: r - ((r + 2^22) >> 23) q (scratch t). */
// local
function xaPqDred(acc: unknown, r: unknown, t: unknown): unknown {
  return xaPqV3(xaPqV3(xaPqVsh(xaPqV3(acc, 1n, 254n, t, r, 13n, -1n), 114n, 4n, t, t, 23n), 2n, 64n, t, t, 15n, -1n), 1n, 250n, r, r, t, -1n);
}

/** ML-KEM Montgomery reduction of the dword products in ymm r: (x - sext16(x q^-1) q) >> 16 (scratch t). */
// local
function xaPqKmont(acc: unknown, r: unknown, t: unknown): unknown {
  return xaPqVsh(xaPqV3(xaPqV3(xaPqVsh(xaPqVsh(xaPqV3(acc, 2n, 64n, t, r, 14n, -1n), 114n, 6n, t, t, 16n), 114n, 4n, t, t, 16n), 2n, 64n, t, t, 15n, -1n), 1n, 250n, r, r, t, -1n), 114n, 4n, r, r, 16n);
}

/** ML-KEM Barrett reduction of the dwords of ymm r: r - ((20159 r + 2^25) >> 26) q (scratch t). */
// local
function xaPqKbarrett(acc: unknown, r: unknown, t: unknown): unknown {
  return xaPqV3(xaPqV3(xaPqVsh(xaPqV3(xaPqV3(acc, 2n, 64n, t, r, 12n, -1n), 1n, 254n, t, t, 13n, -1n), 114n, 4n, t, t, 26n), 2n, 64n, t, t, 15n, -1n), 1n, 250n, r, r, t, -1n);
}

/** Sign-extend the low dword of every qword of ymm r (scratch t). */
// local
function xaPqFix(acc: unknown, r: unknown, t: unknown): unknown {
  return xaPqV3(xaAeadVx(xaPqVsh(acc, 114n, 4n, t, r, 31n), 1n, 1n, 1n, 0n, 112n, t, t, 160n), 3n, 2n, r, r, t, 170n);
}

/**
 * One vector butterfly on A = ymm0, B = ymm1 into top ymm3 and bottom ymm4 (ymm2, ymm5 scratch, twiddles ymm11):
 * bf 0 = ML-DSA forward, 1 = ML-DSA inverse, 2 = ML-KEM forward, 3 = ML-KEM inverse, 4 = ML-KEM inverse with
 * Barrett on the sum.
 */
// local
function xaPqBf(acc: unknown, bf: unknown): unknown {
  if ((bf === 0n)) {
    return xaPqDred(xaPqDred(xaPqV3(xaPqV3(xaPqDmont(xaPqV3(acc, 2n, 40n, 1n, 11n, 1n, -1n), 1n, 2n), 1n, 254n, 3n, 0n, 1n, -1n), 1n, 250n, 4n, 0n, 1n, -1n), 3n, 2n), 4n, 5n);
  } else if ((bf === 1n)) {
    return xaPqDmont(xaPqV3(xaPqV3(xaPqDred(xaPqV3(acc, 1n, 254n, 3n, 0n, 1n, -1n), 3n, 2n), 1n, 250n, 4n, 0n, 1n, -1n), 2n, 40n, 4n, 11n, 4n, -1n), 4n, 5n);
  } else if ((bf === 2n)) {
    return xaPqV3(xaPqV3(xaPqKmont(xaPqV3(acc, 2n, 64n, 1n, 11n, 1n, -1n), 1n, 2n), 1n, 254n, 3n, 0n, 1n, -1n), 1n, 250n, 4n, 0n, 1n, -1n);
  } else {
    const a1 = xaPqV3(acc, 1n, 254n, 3n, 0n, 1n, -1n);
    return xaPqKmont(xaPqV3(xaPqV3(((bf === 4n) ? xaPqKbarrett(a1, 3n, 2n) : a1), 1n, 250n, 4n, 1n, 0n, -1n), 2n, 64n, 4n, 11n, 4n, -1n), 4n, 5n);
  }
}

/** Advance the twiddle pointer r9 by dz bytes (+4 forward, -4 inverse). */
// local
function xaPqZstep(acc: unknown, dz: unknown): unknown {
  if ((dz < 0n)) {
    return xaAsm(acc, subRi(9n, (0n - dz)));
  } else {
    return xaAsm(acc, addRi(9n, dz));
  }
}

/**
 * One layer with step s >= 4 coefficients: 128 / s blocks, each broadcasting its twiddle from [r9] (negated from
 * ymm10 = 0 when neg) and running s / 4 memory butterflies bf at distance 8 s bytes.
 */
// local
function xaPqNttLayer(acc: unknown, lbl: unknown, s: unknown, dz: unknown, neg: unknown, bf: unknown): unknown {
  const a0 = xaAsm(acc, movRr(8n, 7n), movRi(10n, al_div(128n, s)), label((lbl + "b")));
  const a1 = xaAeadVxm(a0, 1n, 1n, 2n, 0n, 88n, 11n, 9n, 0n, -1n);
  const a2 = xaPqZstep((al_truthy(neg) ? xaPqV3(a1, 1n, 250n, 11n, 10n, 11n, -1n) : a1), dz);
  const a3 = xaAsm(a2, movRr(0n, 8n), movRi(11n, al_div(s, 4n)), label((lbl + "i")));
  const a4 = xaPqBf(xaAeadYld(xaAeadYld(a3, 0n, 0n, 0n), 1n, 0n, (8n * s)), bf);
  const a5 = xaAeadYst(xaAeadYst(a4, 0n, 0n, 3n), 0n, (8n * s), 4n);
  return xaAsm(
    a5,
    addRi(0n, 32n),
    subRi(11n, 1n),
    jcc("ne", (lbl + "i")),
    addRi(8n, (16n * s)),
    subRi(10n, 1n),
    jcc("ne", (lbl + "b"))
  );
}

/** Regroup X = ymm5, Y = ymm6 into butterfly inputs ymm0 / ymm1 (kind 2: step 2 halves, kind 1: step 1 qwords). */
// local
function xaPqSplit(acc: unknown, kind: unknown): unknown {
  if ((kind === 2n)) {
    return xaAeadVperm2i128(xaAeadVperm2i128(acc, 0n, 5n, 6n, 32n), 1n, 5n, 6n, 49n);
  } else {
    return xaPqV3(xaPqV3(acc, 1n, 108n, 0n, 5n, 6n, -1n), 1n, 109n, 1n, 5n, 6n, -1n);
  }
}

/** Inverse of xa-pq-split from the butterfly outputs ymm3 / ymm4 back into X = ymm5, Y = ymm6. */
// local
function xaPqJoin(acc: unknown, kind: unknown): unknown {
  if ((kind === 2n)) {
    return xaAeadVperm2i128(xaAeadVperm2i128(acc, 5n, 3n, 4n, 32n), 6n, 3n, 4n, 49n);
  } else {
    return xaPqV3(xaPqV3(acc, 1n, 108n, 5n, 3n, 4n, -1n), 1n, 109n, 6n, 3n, 4n, -1n);
  }
}

/**
 * One small-step layer (kind 2 = step 2, kind 1 = step 1) over 32 vector pairs with per-lane twiddles read
 * (vpmovsxdq) from the small-step table at rcx + aoff.
 */
// local
function xaPqNttSmall(acc: unknown, lbl: unknown, kind: unknown, aoff: unknown, bf: unknown): unknown {
  const a0 = xaAsm(acc, movRr(0n, 7n), movRr(8n, 1n), addRi(8n, aoff), movRi(10n, 32n), label(lbl));
  const a1 = xaPqSplit(xaAeadYld(xaAeadYld(a0, 5n, 0n, 0n), 6n, 0n, 32n), kind);
  const a2 = xaPqJoin(xaPqBf(xaAeadVxm(a1, 1n, 1n, 2n, 0n, 37n, 11n, 8n, 0n, -1n), bf), kind);
  const a3 = xaAeadYst(xaAeadYst(a2, 0n, 0n, 5n), 0n, 32n, 6n);
  return xaAsm(a3, addRi(0n, 64n), addRi(8n, 16n), subRi(10n, 1n), jcc("ne", lbl));
}

/**
 * Final pass over all 64 vectors: fin 0 = sign-extend only (ML-DSA forward), 1 = Montgomery scale by ymm11 (ML-DSA
 * inverse), 2 = Barrett (ML-KEM forward), each followed by the sign extension.
 */
// local
function xaPqNttFinal(acc: unknown, lbl: unknown, fin: unknown): unknown {
  const a0 = xaAeadYld(xaAsm(acc, movRr(0n, 7n), movRi(10n, 64n), label(lbl)), 0n, 0n, 0n);
  const a1 = ((fin === 0n) ? a0 : ((fin === 2n) ? xaPqKbarrett(a0, 0n, 2n) : xaPqDmont(xaPqV3(a0, 2n, 40n, 0n, 0n, 11n, -1n), 0n, 2n)));
  const a2 = xaAeadYst(xaPqFix(a1, 0n, 2n), 0n, 0n, 0n);
  return xaAsm(a2, addRi(0n, 32n), subRi(10n, 1n), jcc("ne", lbl));
}

/** ML-KEM inverse layer 128 fused with the scale: a' = mont(1441 (a + b)), b' = mont(1397 (b - a)), sign-extended. */
// local
function xaPqNttKemLast(acc: unknown, lbl: unknown): unknown {
  const a0 = xaAsm(xaPqBcast(xaPqBcast(acc, 11n, 1441n), 10n, 1397n), movRr(0n, 7n), movRi(10n, 32n), label(lbl));
  const a1 = xaPqV3(xaPqV3(xaAeadYld(xaAeadYld(a0, 0n, 0n, 0n), 1n, 0n, 1024n), 1n, 254n, 3n, 0n, 1n, -1n), 2n, 64n, 3n, 3n, 11n, -1n);
  const a2 = xaPqV3(xaPqV3(xaPqKmont(a1, 3n, 2n), 1n, 250n, 4n, 1n, 0n, -1n), 2n, 64n, 4n, 4n, 10n, -1n);
  const a3 = xaPqFix(xaPqFix(xaPqKmont(a2, 4n, 5n), 3n, 2n), 4n, 5n);
  const a4 = xaAeadYst(xaAeadYst(a3, 0n, 0n, 3n), 0n, 1024n, 4n);
  return xaAsm(a4, addRi(0n, 32n), subRi(10n, 1n), jcc("ne", lbl));
}

/** Load the ML-DSA (dsa) or ML-KEM modulus constants into ymm12..15. */
// local
function xaPqNttConsts(acc: unknown, dsa: unknown): unknown {
  if (al_truthy(dsa)) {
    return xaPqBcast(xaPqBcast(xaPqBcast(acc, 15n, 8380417n), 14n, 58728449n), 13n, 4194304n);
  } else {
    return xaPqBcast(xaPqBcast(xaPqBcast(xaPqBcast(acc, 15n, 3329n), 14n, 62209n), 13n, 33554432n), 12n, 20159n);
  }
}

/** Forward large-step layers s..4 (steps halving), twiddles from r9 = rdx + 4 onwards. */
// local
function xaPqNttFwdLayers(acc: unknown, pfx: unknown, s: unknown, bf: unknown): unknown {
  if ((s < 4n)) {
    return acc;
  } else {
    return xaPqNttFwdLayers(xaPqNttLayer(acc, (pfx + al_str(s)), s, 4n, null, bf), pfx, al_div(s, 2n), bf);
  }
}

/**
 * Inverse large-step layers s..top (steps doubling), each starting at twiddle 256 / s - 1 and walking down; bf 3
 * layers of step 8 and 32 add the Barrett reduction (bf 4).
 */
// local
function xaPqNttInvLayers(acc: unknown, pfx: unknown, s: unknown, top: unknown, neg: unknown, bf: unknown): unknown {
  if ((s > top)) {
    return acc;
  } else {
    return xaPqNttInvLayers(xaPqNttLayer(xaAsm(acc, movRr(9n, 2n), addRi(9n, (4n * (al_div(256n, s) - 1n)))), (pfx + al_str(s)), s, -4n, neg, (((bf === 3n) && ((s === 8n) || (s === 32n))) ? 4n : bf)), pfx, (s * 2n), top, neg, bf);
  }
}

/** The four transform programs of `rt_ntt_avx2` (labels .Lntt_m0 .. .Lntt_m3), each ending with a jump to the exit. */
// local
function xaPqNttModes(acc: unknown): unknown {
  const m0 = xaPqNttFinal(xaPqNttSmall(xaPqNttSmall(xaPqNttFwdLayers(xaAsm(xaPqNttConsts(xaAsm(acc, label(".Lntt_m0")), true), movRr(9n, 2n), addRi(9n, 4n)), ".Lntt0_", 128n, 0n), ".Lntt0_s2", 2n, 0n, 0n), ".Lntt0_s1", 1n, 512n, 0n), ".Lntt0_f", 0n);
  const m1a = xaPqNttSmall(xaPqNttSmall(xaPqV3(xaPqNttConsts(xaAsm(m0, jmp(".Lntt_done"), label(".Lntt_m1")), true), 1n, 239n, 10n, 10n, 10n, -1n), ".Lntt1_s1", 1n, 1024n, 1n), ".Lntt1_s2", 2n, 1536n, 1n);
  const m1 = xaPqNttFinal(xaPqBcast(xaPqNttInvLayers(m1a, ".Lntt1_", 4n, 128n, true, 1n), 11n, 41978n), ".Lntt1_f", 1n);
  const m2 = xaPqNttFinal(xaPqNttSmall(xaPqNttFwdLayers(xaAsm(
    xaPqNttConsts(xaAsm(m1, jmp(".Lntt_done"), label(".Lntt_m2")), null),
    movRr(9n, 2n),
    addRi(9n, 4n)
  ), ".Lntt2_", 128n, 2n), ".Lntt2_s2", 2n, 2048n, 2n), ".Lntt2_f", 2n);
  const m3 = xaPqNttInvLayers(xaPqNttSmall(xaPqNttConsts(xaAsm(m2, jmp(".Lntt_done"), label(".Lntt_m3")), null), ".Lntt3_s2", 2n, 2560n, 3n), ".Lntt3_", 4n, 64n, null, 3n);
  return xaPqNttKemLast(m3, ".Lntt3_last");
}

/** Emit `vmovq xmm x, rax` (VEX.128.66.0F.W1 6E; x in 0..7). */
// local
function xaPqVmovqRax(acc: unknown, x: unknown): unknown {
  return xaAeadEmitBytes(acc, [196n, 225n, 249n, 110n, (192n + (8n * x))]);
}

/**
 * Range gate for mode label pfx: unless every lane x of the polynomial at rdi has -2^b <= x < 2^b, i.e. the logical
 * (x + 2^b) >> (b + 1) is zero (OR-accumulated in ymm8, one branch on the aggregate), jump to .Lntt_skip.
 */
// local
function xaPqNttGate(acc: unknown, pfx: unknown, b: unknown): unknown {
  const a0 = xaAeadVx(xaPqVmovqRax(xaAsm(acc, movRi(0n, 1n), shlRi(0n, b)), 1n), 1n, 1n, 2n, 0n, 89n, 9n, 1n, -1n);
  const a1 = xaAsm(xaPqV3(a0, 1n, 239n, 8n, 8n, 8n, -1n), movRr(0n, 7n), movRi(10n, 64n), label((pfx + "g")));
  const a2 = xaPqV3(xaPqVsh(xaPqV3(xaAeadYld(a1, 0n, 0n, 0n), 1n, 212n, 0n, 0n, 9n, -1n), 115n, 2n, 0n, 0n, (b + 1n)), 1n, 235n, 8n, 8n, 0n, -1n);
  return xaAsm(
    xaAeadVx(xaAsm(a2, addRi(0n, 32n), subRi(10n, 1n), jcc("ne", (pfx + "g"))), 1n, 1n, 2n, 0n, 23n, 8n, 8n, -1n),
    jcc("ne", ".Lntt_skip")
  );
}

/**
 * Emit `rt_ntt_avx2`: dispatch on the mode in rsi, gate the input range, run the program, clear every ymm and
 * return 1; an unknown mode or an out-of-range lane returns 0 with the polynomial untouched.
 */
// local
function xaRtNttAvx2Onto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_ntt_avx2"),
    cmpRi(6n, 0n),
    jcc("e", ".Lntt_g0"),
    cmpRi(6n, 1n),
    jcc("e", ".Lntt_g1"),
    cmpRi(6n, 2n),
    jcc("e", ".Lntt_g2"),
    cmpRi(6n, 3n),
    jcc("e", ".Lntt_g3"),
    xorRr(0n, 0n),
    ret()
  );
  const g0 = xaAsm(xaPqNttGate(xaAsm(a0, label(".Lntt_g0")), ".Lntt_g0", 30n), jmp(".Lntt_m0"));
  const g1 = xaAsm(xaPqNttGate(xaAsm(g0, label(".Lntt_g1")), ".Lntt_g1", 29n), jmp(".Lntt_m1"));
  const g2 = xaAsm(xaPqNttGate(xaAsm(g1, label(".Lntt_g2")), ".Lntt_g2", 15n), jmp(".Lntt_m2"));
  const g3 = xaAsm(xaPqNttGate(xaAsm(g2, label(".Lntt_g3")), ".Lntt_g3", 13n), jmp(".Lntt_m3"));
  const sk = xaAsm(xaAeadVzeroall(xaAsm(g3, label(".Lntt_skip"))), xorRr(0n, 0n), ret());
  return xaAsm(xaAeadVzeroall(xaAsm(xaPqNttModes(sk), label(".Lntt_done"))), movRi(0n, 1n), ret());
}

/**
 * Range gate over the n vectors at base register base (rax and r10 scratch): OR-accumulate (x + 2^b) >> (b + 1)
 * per qword into ymm8 (ymm9 = 2^b broadcast); the caller tests ymm8 once after every gated operand.
 */
// local
function xaPqGateLoop(acc: unknown, pfx: unknown, base: unknown, n: unknown, b: unknown): unknown {
  const a1 = xaAsm(acc, movRr(0n, base), movRi(10n, n), label(pfx));
  return xaAsm(
    xaPqV3(xaPqVsh(xaPqV3(xaAeadYld(a1, 0n, 0n, 0n), 1n, 212n, 0n, 0n, 9n, -1n), 115n, 2n, 0n, 0n, (b + 1n)), 1n, 235n, 8n, 8n, 0n, -1n),
    addRi(0n, 32n),
    subRi(10n, 1n),
    jcc("ne", pfx)
  );
}

/** Set ymm9 = 2^b in every qword and clear the ymm8 accumulator. */
// local
function xaPqGateInit(acc: unknown, b: unknown): unknown {
  return xaPqV3(xaAeadVx(xaPqVmovqRax(xaAsm(acc, movRi(0n, 1n), shlRi(0n, b)), 1n), 1n, 1n, 2n, 0n, 89n, 9n, 1n, -1n), 1n, 239n, 8n, 8n, 8n, -1n);
}

/**
 * ML-DSA pointwise products over 64 vectors: d = mont(a b), or reduce32(mont(a b) + d) when acc (ymm13..15 hold
 * 2^22, q^-1 and q), each sign-extended into its qword.
 */
// local
function xaPqMulDsa(acc: unknown, lbl: unknown, accp: unknown): unknown {
  const a0 = xaAsm(acc, movRi(10n, 64n), label(lbl));
  const a1 = xaPqDmont(xaPqV3(xaAeadYld(xaAeadYld(a0, 0n, 6n, 0n), 1n, 2n, 0n), 2n, 40n, 0n, 0n, 1n, -1n), 0n, 2n);
  const a2 = (
    al_truthy(accp)
      ? xaPqDred(xaPqV3(xaAeadYld(a1, 1n, 7n, 0n), 1n, 254n, 0n, 0n, 1n, -1n), 0n, 2n)
      : a1
  );
  const a3 = xaAeadYst(xaPqFix(a2, 0n, 2n), 7n, 0n, 0n);
  return xaAsm(a3, addRi(6n, 32n), addRi(2n, 32n), addRi(7n, 32n), subRi(10n, 1n), jcc("ne", lbl));
}

/**
 * One ML-KEM BaseCaseMultiply term for the vector at rsi + r11 and rdx + r11 (two coefficient pairs): ymm3 += a b
 * (diagonal products) and ymm4 += a swap(b) (cross products), 64-bit lanes.
 */
// local
function xaPqKemTerm(acc: unknown): unknown {
  const a0 = xaAeadYld(xaAeadYld(acc, 0n, 0n, 0n), 1n, 10n, 0n);
  const a1 = xaPqV3(xaPqV3(a0, 2n, 40n, 2n, 0n, 1n, -1n), 1n, 212n, 3n, 3n, 2n, -1n);
  return xaPqV3(xaPqV3(xaAeadVx(a1, 1n, 1n, 1n, 0n, 112n, 1n, 1n, 78n), 2n, 40n, 2n, 0n, 1n, -1n), 1n, 212n, 4n, 4n, 2n, -1n);
}

/**
 * ML-KEM Montgomery reduction of the 64-bit sums in ymm r: low dword of r = (x - sext16(x q^-1) q) >> 16 (scratch t);
 * the 16 low bits of the difference are zero, so a logical qword shift keeps the exact low dword.
 */
// local
function xaPqKmont64(acc: unknown, r: unknown, t: unknown): unknown {
  return xaPqVsh(xaPqV3(xaPqV3(xaPqVsh(xaPqVsh(xaPqV3(acc, 2n, 64n, t, r, 14n, -1n), 114n, 6n, t, t, 16n), 114n, 4n, t, t, 16n), 2n, 40n, t, t, 15n, -1n), 1n, 251n, r, r, t, -1n), 115n, 2n, r, r, 16n);
}

/**
 * ML-KEM BaseCaseMultiply over 64 vectors with k terms (rbx), a term stride r8 bytes, b term stride 2048 bytes and
 * per-vector twiddles [z 0 -z 0] read (vpmovsxdq) from the table at r9: r0 = mont(S00 + mont(S11) z) in the even lanes
 * and r1 = mont(S01) in the odd lanes.
 */
// local
function xaPqMulKem(acc: unknown, lbl: unknown): unknown {
  const a0 = xaAsm(acc, movRi(11n, 64n), label(lbl), movRr(0n, 6n), movRr(10n, 2n), movRr(1n, 3n));
  const a1 = xaPqV3(xaPqV3(a0, 1n, 239n, 3n, 3n, 3n, -1n), 1n, 239n, 4n, 4n, 4n, -1n);
  const a2 = xaAsm(
    xaPqKemTerm(xaAsm(a1, label((lbl + "t")))),
    addRr(0n, 8n),
    addRi(10n, 2048n),
    subRi(1n, 1n),
    jcc("ne", (lbl + "t"))
  );
  const a3 = xaPqV3(xaAeadVx(a2, 1n, 1n, 1n, 0n, 112n, 5n, 4n, 78n), 1n, 212n, 4n, 4n, 5n, -1n);
  const a4 = xaAeadVx(xaPqKmont64(xaPqV3(a3, 1n, 235n, 5n, 3n, 3n, -1n), 5n, 2n), 1n, 1n, 1n, 0n, 112n, 5n, 5n, 78n);
  const a5 = xaPqV3(xaPqV3(xaAeadVxm(a4, 1n, 1n, 2n, 0n, 37n, 6n, 9n, 0n, -1n), 2n, 40n, 5n, 5n, 6n, -1n), 1n, 212n, 5n, 5n, 3n, -1n);
  const a6 = xaPqKmont64(xaPqKmont64(a5, 5n, 2n), 4n, 2n);
  const a7 = xaAeadYst(xaPqFix(xaPqV3(a6, 3n, 2n, 5n, 5n, 4n, 204n), 5n, 2n), 7n, 0n, 5n);
  return xaAsm(
    a7,
    addRi(6n, 32n),
    addRi(2n, 32n),
    addRi(7n, 32n),
    addRi(9n, 16n),
    subRi(11n, 1n),
    jcc("ne", lbl)
  );
}

/**
 * ML-KEM range gate over the k a terms (stride r8 from rsi) and the k b terms (2048-byte stride from rdx), k in rbx;
 * rax, rcx, r10 and r11 are scratch.
 */
// local
function xaPqKemGate(acc: unknown): unknown {
  const a1 = xaAsm(acc, movRr(1n, 6n), movRr(11n, 3n), label(".Lpm_kga2"));
  const a2 = xaAsm(
    xaPqGateLoop(a1, ".Lpm_kga", 1n, 64n, 15n),
    addRr(1n, 8n),
    subRi(11n, 1n),
    jcc("ne", ".Lpm_kga2"),
    movRr(1n, 2n),
    movRr(11n, 3n),
    label(".Lpm_kgb2")
  );
  return xaAsm(
    xaPqGateLoop(a2, ".Lpm_kgb", 1n, 64n, 15n),
    addRi(1n, 2048n),
    subRi(11n, 1n),
    jcc("ne", ".Lpm_kgb2")
  );
}

/**
 * Emit `rt_pqmul_avx2(rdi = d lanes, rsi = a lanes, rdx = b lanes, rcx = mode | k << 2, r8 = a term stride in bytes,
 * r9 = ML-KEM pair twiddle table) -> rax`: 1 after the product (the `i64-vec-pqmul` modes 0..2), or 0 with d untouched
 * when an operand lane is outside the exact range (|x| < 2^29 for ML-DSA a, b and, when accumulating, d; |x| < 2^15 for
 * every ML-KEM term); every ymm is cleared and rbx restored before return.
 */
// local
function xaRtPqmulAvx2Onto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_pqmul_avx2"),
    push(3n),
    movRr(3n, 1n),
    shrRi(3n, 2n),
    cmpRi(1n, 2n),
    jcc("ae", ".Lpm_kem")
  );
  const g0 = xaPqGateLoop(xaPqGateLoop(xaPqGateInit(a0, 29n), ".Lpm_ga", 6n, 64n, 29n), ".Lpm_gb", 2n, 64n, 29n);
  const g1 = xaAsm(g0, cmpRi(1n, 0n), jcc("e", ".Lpm_gd"));
  const g2 = xaAsm(xaPqGateLoop(g1, ".Lpm_gc", 7n, 64n, 29n), label(".Lpm_gd"));
  const g3 = xaAsm(xaAeadVx(g2, 1n, 1n, 2n, 0n, 23n, 8n, 8n, -1n), jcc("ne", ".Lpm_skip"));
  const d0 = xaPqBcast(xaPqBcast(xaPqBcast(g3, 15n, 8380417n), 14n, 58728449n), 13n, 4194304n);
  const d1 = xaAsm(d0, cmpRi(1n, 0n), jcc("ne", ".Lpm_dacc"));
  const d2 = xaAsm(xaPqMulDsa(d1, ".Lpm_d0", null), jmp(".Lpm_done"), label(".Lpm_dacc"));
  const d3 = xaAsm(xaPqMulDsa(d2, ".Lpm_d1", true), jmp(".Lpm_done"), label(".Lpm_kem"));
  const k1 = xaPqKemGate(xaPqGateInit(d3, 15n));
  const k2 = xaAsm(xaAeadVx(k1, 1n, 1n, 2n, 0n, 23n, 8n, 8n, -1n), jcc("ne", ".Lpm_skip"));
  const k3 = xaPqMulKem(xaPqBcast(xaPqBcast(k2, 15n, 3329n), 14n, 62209n), ".Lpm_k");
  const sk = xaAsm(
    xaAeadVzeroall(xaAsm(k3, jmp(".Lpm_done"), label(".Lpm_skip"))),
    pop(3n),
    xorRr(0n, 0n),
    ret()
  );
  return xaAsm(xaAeadVzeroall(xaAsm(sk, label(".Lpm_done"))), pop(3n), movRi(0n, 1n), ret());
}

/**
 * Emit an environment + CPUID capability probe at label lbl (local labels prefixed pfx): returns 1 (portable) when
 * the 16-byte variable name with the four little-endian words envw is set to "1", fail-val when AVX state
 * (CPUID.1:ECX OSXSAVE + AVX, XCR0 bits 1-2) or any CPUID.7.0:EBX bit of ebx-mask is missing, ok-val otherwise,
 * and upgrades to zval when zmask > 0, the env var is not "2", XCR0 has bits 1,2,5,6,7 (0xE6) and EBX has zmask.
 */
// local
function xaRtEnvCpuidProbeOnto(acc: unknown, lbl: unknown, pfx: unknown, envw: unknown, ebxMask: unknown, failVal: unknown, okVal: unknown, zmask: unknown, zval: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label(lbl),
    xorRr(11n, 11n),
    movRrip(8n, "rt_cli_envp"),
    cmpRi(8n, 0n),
    jcc("e", (pfx + "cpuid")),
    subRi(4n, 24n),
    movRi(0n, nth(0n, envw)),
    movMr32(4n, 0n, 0n),
    movRi(0n, nth(1n, envw)),
    movMr32(4n, 4n, 0n),
    movRi(0n, nth(2n, envw)),
    movMr32(4n, 8n, 0n),
    movRi(0n, nth(3n, envw)),
    movMr32(4n, 12n, 0n),
    label((pfx + "env_lp")),
    movRm(9n, 8n, 0n),
    cmpRi(9n, 0n),
    jcc("e", (pfx + "env_none")),
    addRi(8n, 8n),
    movRr(10n, 4n),
    movRi(11n, 16n),
    label((pfx + "env_cmp")),
    cmpRi(11n, 0n),
    jcc("e", (pfx + "env_hit")),
    movzxRm8(0n, 9n, 0n),
    movzxRm8(2n, 10n, 0n),
    cmpRr(0n, 2n),
    jcc("ne", (pfx + "env_lp")),
    addRi(9n, 1n),
    addRi(10n, 1n),
    subRi(11n, 1n),
    jmp((pfx + "env_cmp")),
    label((pfx + "env_hit")),
    movzxRm8(0n, 9n, 0n),
    cmpRi(0n, 49n),
    jcc("ne", ((zmask > 0n) ? (pfx + "env_c2") : (pfx + "env_lp"))),
    movzxRm8(0n, 9n, 1n),
    cmpRi(0n, 0n),
    jcc("ne", (pfx + "env_lp")),
    addRi(4n, 24n),
    movRi(0n, 1n),
    ret()
  );
  const a1 = (
    (zmask > 0n)
      ? xaAsm(
        a0,
        label((pfx + "env_c2")),
        cmpRi(0n, 50n),
        jcc("ne", (pfx + "env_lp")),
        movzxRm8(0n, 9n, 1n),
        cmpRi(0n, 0n),
        jcc("ne", (pfx + "env_lp")),
        movRi(11n, 1n),
        jmp((pfx + "env_done")),
        label((pfx + "env_none")),
        xorRr(11n, 11n),
        label((pfx + "env_done")),
        addRi(4n, 24n)
      )
      : xaAsm(a0, label((pfx + "env_none")), addRi(4n, 24n))
  );
  const a2 = xaAsm(
    a1,
    label((pfx + "cpuid")),
    push(3n),
    movRi(8n, failVal),
    movRi(0n, 1n),
    xorRr(1n, 1n),
    cpuid(),
    andRi(1n, 402653184n),
    cmpRi(1n, 402653184n),
    jcc("ne", (pfx + "done")),
    xorRr(1n, 1n),
    xgetbv(),
    movRr(10n, 0n),
    andRi(0n, 6n),
    cmpRi(0n, 6n),
    jcc("ne", (pfx + "done")),
    xorRr(0n, 0n),
    xorRr(1n, 1n),
    cpuid(),
    cmpRi(0n, 7n),
    jcc("b", (pfx + "done")),
    movRi(0n, 7n),
    xorRr(1n, 1n),
    cpuid(),
    movRr(9n, 3n),
    andRi(3n, ebxMask),
    cmpRi(3n, ebxMask),
    jcc("ne", (pfx + "done")),
    movRi(8n, okVal)
  );
  const a3 = (
    (zmask > 0n)
      ? xaAsm(
        a2,
        testRr(11n, 11n),
        jcc("ne", (pfx + "done")),
        andRi(10n, 230n),
        cmpRi(10n, 230n),
        jcc("ne", (pfx + "done")),
        movRi(0n, zmask),
        andRr(9n, 0n),
        cmpRr(9n, 0n),
        jcc("ne", (pfx + "done")),
        movRi(8n, zval)
      )
      : a2
  );
  return xaAsm(a3, label((pfx + "done")), pop(3n), movRr(0n, 8n), ret());
}

/**
 * Emit `rt_pqc_hw_probe(rdi) -> rax`: 1 (portable Keccak and NTT) when `ALIEN_NO_HW_PQC=1`, else bit 2 (scalar
 * Keccak leaf) plus bit 1 when AVX2 (EBX bit 5) is usable, plus bit 3 (AVX-512VL Keccak) when AVX512F+AVX512VL
 * (EBX bits 16,31) and XCR0 0xE6 are usable and `ALIEN_NO_HW_PQC` is not "2": 15, 7 or 5.
 */
// local
function xaRtPqcProbeOnto(acc: unknown): unknown {
  return xaRtEnvCpuidProbeOnto(acc, "rt_pqc_hw_probe", ".Lpqp_", [1162431553n, 1330536270n, 1599555679n, 1027821904n], 32n, 5n, 7n, 2147549184n, 15n);
}

/** True when any AEAD runtime entry is present in the shaken runtime routine set `rt-names`. */
export function xaRtAeadNeededP(rtNames: unknown): unknown {
  return (
    (!(xaSbHasP("rt_b_bytes_aes128_ecb_block", rtNames) === null))
      ? true
      : (
        (!(xaSbHasP("rt_b_bytes_aes128_gcm_seal", rtNames) === null))
          ? true
          : (
            (!(xaSbHasP("rt_b_bytes_aes128_gcm_open", rtNames) === null))
              ? true
              : (
                (!(xaSbHasP("rt_b_bytes_aes256_gcm_seal", rtNames) === null))
                  ? true
                  : (
                    (!(xaSbHasP("rt_b_bytes_aes256_gcm_open", rtNames) === null))
                      ? true
                      : (
                        (!(xaSbHasP("rt_b_bytes_aes128_gcm_seal_iv", rtNames) === null))
                          ? true
                          : (
                            (!(xaSbHasP("rt_b_bytes_aes128_gcm_open_iv", rtNames) === null))
                              ? true
                              : (
                                (!(xaSbHasP("rt_b_bytes_aes256_gcm_seal_iv", rtNames) === null))
                                  ? true
                                  : (
                                    (!(xaSbHasP("rt_b_bytes_aes256_gcm_open_iv", rtNames) === null))
                                      ? true
                                      : (
                                        (!(xaSbHasP("rt_b_bytes_chacha20_poly1305_seal", rtNames) === null))
                                          ? true
                                          : (
                                            (!(xaSbHasP("rt_b_bytes_chacha20_poly1305_open", rtNames) === null))
                                              ? true
                                              : (
                                                (!(xaSbHasP("rt_b_bytes_aes256_gcm_siv_seal", rtNames) === null))
                                                  ? true
                                                  : (
                                                    (!(xaSbHasP("rt_b_bytes_aes256_gcm_siv_open", rtNames) === null))
                                                      ? true
                                                      : (
                                                        (!(xaSbHasP("rt_b_secret_slot_aead_seal", rtNames) === null))
                                                          ? true
                                                          : (
                                                            (!(xaSbHasP("rt_b_secret_slot_aead_open", rtNames) === null))
                                                              ? true
                                                              : (
                                                                (!(xaSbHasP("rt_b_secret_slot_aead_seal_into", rtNames) === null))
                                                                  ? true
                                                                  : (
                                                                    (!(xaSbHasP("rt_fbip_secret_slot_aead_seal_into", rtNames) === null))
                                                                      ? true
                                                                      : (
                                                                        (!(xaSbHasP("rt_b_secret_slot_aead_open_into", rtNames) === null))
                                                                          ? true
                                                                          : (
                                                                            (!(xaSbHasP("rt_fbip_secret_slot_aead_open_into", rtNames) === null))
                                                                              ? true
                                                                              : (
                                                                                (!(xaSbHasP("rt_b_secret_slot_tls13_seal", rtNames) === null))
                                                                                  ? true
                                                                                  : (
                                                                                    (!(xaSbHasP("rt_b_secret_slot_tls13_open", rtNames) === null))
                                                                                      ? true
                                                                                      : (
                                                                                        (!(xaSbHasP("rt_b_secret_slot_quic_1rtt_seal_into", rtNames) === null))
                                                                                          ? true
                                                                                          : (
                                                                                            (!(xaSbHasP("rt_fbip_secret_slot_quic_1rtt_seal_into", rtNames) === null))
                                                                                              ? true
                                                                                              : (
                                                                                                (!(xaSbHasP("rt_b_secret_slot_quic_1rtt_open_into", rtNames) === null))
                                                                                                  ? true
                                                                                                  : (
                                                                                                    (!(xaSbHasP("rt_fbip_secret_slot_quic_1rtt_open_into", rtNames) === null))
                                                                                                      ? true
                                                                                                      : (
                                                                                                        (!(xaSbHasP("rt_b_secret_slot_aes128_ecb", rtNames) === null))
                                                                                                          ? true
                                                                                                          : (
                                                                                                            (!(xaSbHasP("rt_b_secret_slot_hmac_into", rtNames) === null))
                                                                                                              ? true
                                                                                                              : (
                                                                                                                (!(xaSbHasP("rt_b_secret_slot_hkdf_expand", rtNames) === null))
                                                                                                                  ? true
                                                                                                                  : (
                                                                                                                    (!(xaSbHasP("rt_b_bytes_sha512", rtNames) === null))
                                                                                                                      ? true
                                                                                                                      : (
                                                                                                                        (!(xaSbHasP("rt_b_bytes_sha384", rtNames) === null))
                                                                                                                          ? true
                                                                                                                          : (
                                                                                                                            (!(xaSbHasP("rt_b_i32_vec_argon2_fill_block", rtNames) === null))
                                                                                                                              ? true
                                                                                                                              : (
                                                                                                                                (!(xaSbHasP("rt_fbip_i32_vec_argon2_fill_block", rtNames) === null))
                                                                                                                                  ? true
                                                                                                                                  : (
                                                                                                                                    (!(xaSbHasP("rt_w1d_aead_hw_flags", rtNames) === null))
                                                                                                                                      ? true
                                                                                                                                      : ((!(xaSbHasP("rt_w1d_pqc_hw_flags", rtNames) === null)) ? true : xaRtAeadSimdNeededP(rtNames))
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

/** Emit all x86-64 hardware AEAD leaves as an xa-asm IR list (constants materialized via instructions). */
export function xaRtAeadX64Ir(): unknown {
  return xaAppendFast(
    reverse(
      (() => {
        const __th_1 = null;
        const __th_2 = xaRtAeadProbeOnto(__th_1);
        const __th_3 = xaRtAeadEcbOnto(__th_2);
        const __th_4 = xaRtAeadGcm128Onto(__th_3);
        const __th_5 = xaRtAeadGcm256Onto(__th_4);
        const __th_6 = xaRtAeadChacha20Onto(__th_5);
        const __th_7 = xaRtSha512ProbeOnto(__th_6);
        const __th_8 = xaRtSha512BlocksOnto(__th_7);
        const __th_9 = xaRtPqcProbeOnto(__th_8);
        const __th_10 = xaRtKeccak1xOnto(__th_9);
        const __th_11 = xaRtKeccak4xOnto(__th_10);
        const __th_12 = xaRtNttAvx2Onto(__th_11);
        return xaRtPqmulAvx2Onto(__th_12);
      })()
    ),
    xaRtAeadSimdX64Ir()
  );
}

/** Emit `adcx` (pfx 102) or `adox` (pfx 243) `r64 dst, r64 src`. */
// local
function xaEccAdx(acc: unknown, pfx: unknown, dst: unknown, src: unknown): unknown {
  return xaAeadEmitBytes(acc, [
    pfx,
    (72n + ((dst >= 8n) ? 4n : 0n) + ((src >= 8n) ? 1n : 0n)),
    15n,
    56n,
    246n,
    xaMdModrm(dst, src)
  ]);
}

/** Emit a REX.W group-1 `op r64, imm8` (ext 5 = sub, 3 = sbb; imm sign-extended). */
// local
function xaEccGrp1I8(acc: unknown, ext: unknown, r: unknown, imm: unknown): unknown {
  return xaAeadEmitBytes(acc, [(72n + ((r >= 8n) ? 1n : 0n)), 131n, (192n + (ext * 8n) + al_mod(r, 8n)), (imm & 255n)]);
}

/** Emit `cmovc r64 dst, r64 src`. */
// local
function xaEccCmovc(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaAeadEmitBytes(acc, [(72n + ((dst >= 8n) ? 4n : 0n) + ((src >= 8n) ? 1n : 0n)), 15n, 66n, xaMdModrm(dst, src)]);
}

/** One product row i >= 1: t[i..i+4) += a * b_i with t[i+4] fresh (rcx, rbp scratch, rax zeroed with the flags). */
// local
function xaEccRow(acc: unknown, i: unknown, bb: unknown): unknown {
  const t = (8n + i);
  const a0 = xaAsm(xaAeadLdq(acc, 2n, bb, (8n * i)), xorRr(0n, 0n));
  const a1 = xaEccAdx(xaEccAdx(xaAeadMulxM(a0, 5n, 1n, 6n, 0n), 102n, t, 1n), 243n, (t + 1n), 5n);
  const a2 = xaEccAdx(xaEccAdx(xaAeadMulxM(a1, 5n, 1n, 6n, 8n), 102n, (t + 1n), 1n), 243n, (t + 2n), 5n);
  const a3 = xaEccAdx(xaEccAdx(xaAeadMulxM(a2, 5n, 1n, 6n, 16n), 102n, (t + 2n), 1n), 243n, (t + 3n), 5n);
  return xaEccAdx(xaEccAdx(xaEccAdx(xaAeadMulxM(a3, (t + 4n), 1n, 6n, 24n), 102n, (t + 3n), 1n), 243n, (t + 4n), 0n), 102n, (t + 4n), 0n);
}

/** t[0..8) in r8..r15 = [rsi] * [bb] (bb = rbx for a product, rsi for a square). */
// local
function xaEccProd(acc: unknown, bb: unknown): unknown {
  const a0 = xaAeadMulxM(xaAeadLdq(acc, 2n, bb, 0n), 9n, 8n, 6n, 0n);
  const a1 = xaAsm(xaAeadMulxM(a0, 10n, 1n, 6n, 8n), addRr(9n, 1n));
  const a2 = xaAsm(xaAeadMulxM(a1, 11n, 1n, 6n, 16n), adcRr(10n, 1n));
  const a3 = xaAeadAdcRi8(xaAsm(xaAeadMulxM(a2, 12n, 1n, 6n, 24n), adcRr(11n, 1n)), 12n, 0n);
  return xaEccRow(xaEccRow(xaEccRow(a3, 1n, bb), 2n, bb), 3n, bb);
}

/**
 * t[0..8) in r8..r15 = [rsi]^2: the six cross products on the adcx / adox chains, doubled, plus the four squares
 * (rcx, rbp, rbx scratch).
 */
// local
function xaEccSqr(acc: unknown): unknown {
  const a0 = xaAeadMulxM(xaAeadMulxM(xaAeadLdq(acc, 2n, 6n, 0n), 10n, 9n, 6n, 8n), 11n, 1n, 6n, 16n);
  const a1 = xaAsm(
    xaAeadMulxM(xaAsm(a0, xorRr(0n, 0n), adcRr(10n, 1n)), 12n, 5n, 6n, 24n),
    movRm(2n, 6n, 8n),
    adcRr(11n, 5n)
  );
  const a2 = xaEccAdx(xaEccAdx(xaAeadMulxM(xaAsm(xaAeadAdcRi8(a1, 12n, 0n), xorRr(13n, 13n)), 5n, 1n, 6n, 16n), 102n, 11n, 1n), 243n, 12n, 5n);
  const a3 = xaEccAdx(xaEccAdx(xaAsm(xaAeadMulxM(a2, 5n, 1n, 6n, 24n), movRm(2n, 6n, 16n)), 102n, 12n, 1n), 243n, 13n, 5n);
  const a4 = xaAsm(xaAeadMulxM(xaAeadAdcRi8(a3, 13n, 0n), 14n, 1n, 6n, 24n), movRm(2n, 6n, 0n), xorRr(15n, 15n));
  const a5 = xaEccAdx(xaEccAdx(xaEccAdx(xaEccAdx(a4, 102n, 9n, 9n), 243n, 13n, 1n), 102n, 10n, 10n), 243n, 14n, 15n);
  const a6 = xaEccAdx(xaEccAdx(xaEccAdx(xaAsm(xaAeadMulx(a5, 5n, 8n, 2n), movRm(2n, 6n, 8n)), 102n, 11n, 11n), 243n, 9n, 5n), 102n, 12n, 12n);
  const a7 = xaEccAdx(xaEccAdx(xaEccAdx(xaAsm(xaAeadMulx(a6, 3n, 1n, 2n), movRm(2n, 6n, 16n)), 102n, 13n, 13n), 243n, 10n, 1n), 102n, 14n, 14n);
  const a8 = xaEccAdx(xaEccAdx(xaEccAdx(xaEccAdx(xaAsm(xaAeadMulx(a7, 5n, 1n, 2n), movRm(2n, 6n, 24n)), 243n, 11n, 3n), 102n, 15n, 15n), 243n, 12n, 1n), 243n, 13n, 5n);
  return xaEccAdx(xaEccAdx(xaAeadMulx(a8, 3n, 1n, 2n), 243n, 14n, 1n), 243n, 15n, 3n);
}

/** Store r(base)..r(base + 3) to [rdi]. */
// local
function xaEccStore4(acc: unknown, base: unknown): unknown {
  return xaAeadStq(xaAeadStq(xaAeadStq(xaAeadStq(acc, 7n, 0n, base), 7n, 8n, (base + 1n)), 7n, 16n, (base + 2n)), 7n, 24n, (base + 3n));
}

/** [rdi] = r8..r11 + 38 r12..r15, folded below 2^256. */
// local
function xaEccRed25519(acc: unknown): unknown {
  const a0 = xaAsm(acc, movRi(2n, 38n), xorRr(0n, 0n));
  const a1 = xaEccAdx(xaEccAdx(xaAeadMulx(a0, 5n, 1n, 12n), 102n, 8n, 1n), 243n, 9n, 5n);
  const a2 = xaEccAdx(xaEccAdx(xaAeadMulx(a1, 5n, 1n, 13n), 102n, 9n, 1n), 243n, 10n, 5n);
  const a3 = xaEccAdx(xaEccAdx(xaAeadMulx(a2, 5n, 1n, 14n), 102n, 10n, 1n), 243n, 11n, 5n);
  const a4 = xaEccAdx(xaEccAdx(xaEccAdx(xaAeadMulx(a3, 12n, 1n, 15n), 102n, 11n, 1n), 243n, 12n, 0n), 102n, 12n, 0n);
  const a5 = xaAsm(
    xaAeadMulx(a4, 5n, 1n, 12n),
    addRr(8n, 1n),
    adcRr(9n, 0n),
    adcRr(10n, 0n),
    adcRr(11n, 0n),
    sbbRr(1n, 1n),
    andRi(1n, 38n),
    addRr(8n, 1n)
  );
  return xaEccStore4(a5, 8n);
}

/**
 * One Montgomery step on t[i] = m: t += m p 2^(64 i) (p = 2^256 - 2^224 + 2^192 + 2^96 - 1, rsi = p[3]),
 * deferring the carry out of t[i+4] into dead register r(8+i) (for i < 3) or rbx (i = 3) — zero adc0 tail.
 */
// local
function xaEccPstep(acc: unknown, i: unknown): unknown {
  const t = (8n + i);
  const c = ((i === 3n) ? 3n : t);
  const a0 = xaAsm(
    xaAeadMulx(xaAsm(acc, movRr(2n, t)), 5n, 1n, 6n),
    movRr(0n, t),
    shlRi(0n, 32n),
    shrRi(2n, 32n)
  );
  const a1 = ((i === 3n) ? a0 : xaAsm(a0, xorRr(t, t)));
  return xaAeadAdcRi8(xaAsm(a1, addRr((t + 1n), 0n), adcRr((t + 2n), 2n), adcRr((t + 3n), 1n), adcRr((t + 4n), 5n)), c, 0n);
}

/** Reduce `r8..r15 * 2^-256 mod p` into canonical `r12..r15` (four deferred-carry steps, 4-op fold, cmovc sub p). */
// local
function xaEccRedp256Reg(acc: unknown): unknown {
  const a0 = xaAsm(acc, movRi(6n, -4294967295n), xorRr(3n, 3n));
  const a1 = xaEccPstep(xaEccPstep(xaEccPstep(xaEccPstep(a0, 0n), 1n), 2n), 3n);
  const a2 = xaAsm(
    xaAeadAdcRi8(xaAsm(a1, addRr(13n, 8n), adcRr(14n, 9n), adcRr(15n, 10n)), 3n, 0n),
    movRr(8n, 12n),
    movRr(9n, 13n),
    movRr(10n, 14n),
    movRr(11n, 15n),
    movRi(0n, 4294967295n)
  );
  const a3 = xaEccGrp1I8(xaAsm(xaEccGrp1I8(a2, 5n, 12n, -1n), sbbRr(13n, 0n)), 3n, 14n, 0n);
  const a4 = xaEccGrp1I8(xaAsm(a3, sbbRr(15n, 6n)), 3n, 3n, 0n);
  return xaEccCmovc(xaEccCmovc(xaEccCmovc(xaEccCmovc(a4, 12n, 8n), 13n, 9n), 14n, 10n), 15n, 11n);
}

/** [rdi] = r8..r15 * 2^-256 mod p, canonical. */
// local
function xaEccRedp256(acc: unknown): unknown {
  return xaEccStore4(xaEccRedp256Reg(acc), 12n);
}

/** Reduction for field f (0 = 2^255 - 19, 1 = P-256). */
// local
function xaEccRed(acc: unknown, f: unknown): unknown {
  if ((f === 0n)) {
    return xaEccRed25519(acc);
  } else {
    return xaEccRedp256(acc);
  }
}

/** Zero the scratch GPRs, restore rbx, rbp, r12..r15 and return 1. */
// local
function xaEccExit(acc: unknown): unknown {
  return xaAsm(
    acc,
    xorRr(1n, 1n),
    xorRr(2n, 2n),
    xorRr(6n, 6n),
    xorRr(8n, 8n),
    xorRr(9n, 9n),
    xorRr(10n, 10n),
    xorRr(11n, 11n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(5n),
    pop(3n),
    movRi(0n, 1n),
    ret()
  );
}

/** Emit `lbl(rdi = d, rsi = a, rdx = b)`: d = a * b in field f. */
// local
function xaRtEccMulOnto(acc: unknown, lbl: unknown, f: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label(lbl),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    movRr(3n, 2n)
  );
  return xaEccExit(xaEccRed(xaEccProd(a0, 3n), f));
}

/** Emit `lbl(rdi = d, rsi = a, rdx = n)`: d = a^(2^n) in field f (n >= 1 squarings; the public count lives at [rsp]). */
// local
function xaRtEccSqOnto(acc: unknown, lbl: unknown, f: unknown): unknown {
  const lp = (".L" + lbl + "_lp");
  const a0 = xaAsm(
    acc,
    label(lbl),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    push(2n),
    label(lp)
  );
  const a1 = xaEccRed(xaEccSqr(a0), f);
  return xaEccExit(xaAsm(
    a1,
    movRr(6n, 7n),
    movRm(0n, 4n, 0n),
    subRi(0n, 1n),
    movMr(4n, 0n, 0n),
    jcc("ne", lp),
    pop(0n),
    xorRr(0n, 0n)
  ));
}

/** Load [rsi] into r8..r11 and add (sub-p nil) or subtract [rdx] with the carry chain. */
// local
function xaEccLoadOp(acc: unknown, subP: unknown): unknown {
  const a0 = xaAeadLdq(xaAeadLdq(xaAeadLdq(xaAeadLdq(acc, 8n, 6n, 0n), 9n, 6n, 8n), 10n, 6n, 16n), 11n, 6n, 24n);
  return xaAeadGm(xaAeadGm(xaAeadGm(xaAeadGm(a0, (al_truthy(subP) ? [43n] : [3n]), 8n, 2n, 0n, null), (al_truthy(subP) ? [27n] : [19n]), 9n, 2n, 8n, null), (al_truthy(subP) ? [27n] : [19n]), 10n, 2n, 16n, null), (al_truthy(subP) ? [27n] : [19n]), 11n, 2n, 24n, null);
}

/** Fold the carry (add) or borrow (sub) of r8..r11 twice as +-38 (GF(2^255 - 19), result below 2^256). */
// local
function xaEccFold38(acc: unknown, subP: unknown): unknown {
  const e = (al_truthy(subP) ? 3n : 2n);
  const a0 = xaAsm(acc, sbbRr(0n, 0n), andRi(0n, 38n));
  const a1 = (al_truthy(subP) ? xaAsm(a0, subRr(8n, 0n)) : xaAsm(a0, addRr(8n, 0n)));
  const a2 = xaEccGrp1I8(xaEccGrp1I8(xaEccGrp1I8(a1, e, 9n, 0n), e, 10n, 0n), e, 11n, 0n);
  const a3 = xaAsm(a2, sbbRr(0n, 0n), andRi(0n, 38n));
  if (al_truthy(subP)) {
    return xaAsm(a3, subRr(8n, 0n));
  } else {
    return xaAsm(a3, addRr(8n, 0n));
  }
}

/** With rax = 0 (keep) or -1 (add p): r8..r11 += p & rax (rcx, rdx clobbered). */
// local
function xaEccAddpMask(acc: unknown): unknown {
  return xaAsm(
    acc,
    movRi(1n, 4294967295n),
    movRi(2n, -4294967295n),
    andRr(1n, 0n),
    andRr(2n, 0n),
    addRr(8n, 0n),
    adcRr(9n, 1n),
    adcRr(10n, 6n),
    adcRr(11n, 2n)
  );
}

/** Core add / sub body on `[rsi]` and `[rdx]` into `[rdi]` in field f (clobbers rax, rcx, rdx, rsi, r8..r11). */
// local
function xaEccAddsubBody(acc: unknown, f: unknown, subP: unknown): unknown {
  const a0 = xaAsm(acc, xorRr(0n, 0n));
  const a1 = xaEccLoadOp(a0, subP);
  const a2 = ((f === 0n) ? xaEccFold38(a1, subP) : (al_truthy(subP) ? xaEccAddpMask(xaAsm(a1, sbbRr(0n, 0n), xorRr(6n, 6n))) : xaEccAddpMask(xaEccGrp1I8(xaAsm(
    xaEccGrp1I8(xaAsm(a1, adcRr(0n, 0n), movRi(1n, 4294967295n), movRi(2n, -4294967295n), xorRr(6n, 6n)), 5n, 8n, -1n),
    sbbRr(9n, 1n),
    sbbRr(10n, 6n),
    sbbRr(11n, 2n)
  ), 3n, 0n, 0n))));
  return xaEccStore4(a2, 8n);
}

/** Emit `lbl(rdi = d, rsi = a, rdx = b)`: d = a + b (sub-p nil) or a - b in field f; caller-saved registers only. */
// local
function xaRtEccAddsubOnto(acc: unknown, lbl: unknown, f: unknown, subP: unknown): unknown {
  return xaAsm(
    xaEccAddsubBody(xaAsm(acc, label(lbl)), f, subP),
    xorRr(1n, 1n),
    xorRr(2n, 2n),
    xorRr(6n, 6n),
    xorRr(8n, 8n),
    xorRr(9n, 9n),
    xorRr(10n, 10n),
    xorRr(11n, 11n),
    movRi(0n, 1n),
    ret()
  );
}

/** Emit `vmovq xmm_dst, r64_src` (VEX.66.0F.W1 6E /r). */
// local
function xaEccVmovq(acc: unknown, xmm: unknown, gpr: unknown): unknown {
  return xaAeadEmitBytes(acc, [
    196n,
    (((xmm >= 8n) ? 0n : 128n) + 64n + ((gpr >= 8n) ? 0n : 32n) + 1n),
    249n,
    110n,
    xaMdModrm(xmm, gpr)
  ]);
}

/** Load the address of operand `op` (int = rsp+op, (p . off) = [rsp+po]+off, (q . off) = [rsp+qo]+off) into `reg`. */
// local
function xaEccAddr(acc: unknown, reg: unknown, op: unknown, po: unknown, qo: unknown): unknown {
  if ((!pairp(op))) {
    return xaAsm(acc, leaRm(reg, 4n, op));
  } else {
    const so = (al_eq(head(op), sym("p")) ? po : qo);
    const d = tail(op);
    const a0 = xaAsm(acc, movRm(reg, 4n, so));
    if ((d === 0n)) {
      return a0;
    } else {
      return xaAsm(a0, addRi(reg, d));
    }
  }
}

/** Conditional subtract P-256 from `(rax : r8..r11)` after an addition (clobbers rax, rcx, rdx, rsi). */
// local
function xaEccP256Csub(acc: unknown): unknown {
  return xaEccAddpMask(xaEccGrp1I8(xaAsm(
    xaEccGrp1I8(xaAsm(acc, adcRr(0n, 0n), movRi(1n, 4294967295n), movRi(2n, -4294967295n), xorRr(6n, 6n)), 5n, 8n, -1n),
    sbbRr(9n, 1n),
    sbbRr(10n, 6n),
    sbbRr(11n, 2n)
  ), 3n, 0n, 0n));
}

/** Double `r8..r11` modulo P-256 in registers (zero memory traffic; preserves r12..r15). */
// local
function xaEccP256DblReg(acc: unknown): unknown {
  return xaEccP256Csub(xaAsm(acc, xorRr(0n, 0n), addRr(8n, 8n), adcRr(9n, 9n), adcRr(10n, 10n), adcRr(11n, 11n)));
}

/** Copy `r12..r15` into `r8..r11` (zero-latency mov-elimination on Zen 4). */
// local
function xaEccMv128(acc: unknown): unknown {
  return xaAsm(acc, movRr(8n, 12n), movRr(9n, 13n), movRr(10n, 14n), movRr(11n, 15n));
}

/** Emit one fused field operation (mul / sqr / add / sub / copy / dbl / mul-dbl / sqr-dbl3 / mul-dbl48 / mul-mul3). */
// local
function xaEccEmitOp(acc: unknown, f: unknown, po: unknown, qo: unknown, ins: unknown): unknown {
  const k = head(ins);
  const d = nth(1n, ins);
  const a = nth(2n, ins);
  if (al_eq(k, sym("mul"))) {
    const a0 = xaEccAddr(xaEccAddr(xaEccAddr(acc, 7n, d, po, qo), 6n, a, po, qo), 3n, nth(3n, ins), po, qo);
    return xaEccRed(xaEccProd(a0, 3n), f);
  } else if (al_eq(k, sym("sqr"))) {
    const a0 = xaEccAddr(xaEccAddr(acc, 7n, d, po, qo), 6n, a, po, qo);
    return xaEccRed(xaEccSqr(a0), f);
  } else if (al_eq(k, sym("copy"))) {
    const a0 = xaEccAddr(xaEccAddr(acc, 7n, d, po, qo), 6n, a, po, qo);
    return xaEccStore4(xaAeadLdq(xaAeadLdq(xaAeadLdq(xaAeadLdq(a0, 8n, 6n, 0n), 9n, 6n, 8n), 10n, 6n, 16n), 11n, 6n, 24n), 8n);
  } else if (al_eq(k, sym("dbl"))) {
    const a0 = xaEccAddr(xaEccAddr(acc, 7n, d, po, qo), 6n, a, po, qo);
    const a1 = xaAeadLdq(xaAeadLdq(xaAeadLdq(xaAeadLdq(a0, 8n, 6n, 0n), 9n, 6n, 8n), 10n, 6n, 16n), 11n, 6n, 24n);
    return xaEccStore4(xaEccP256DblReg(a1), 8n);
  } else if (al_eq(k, sym("mul-dbl"))) {
    const a0 = xaEccAddr(xaEccAddr(xaEccAddr(acc, 7n, d, po, qo), 6n, a, po, qo), 3n, nth(3n, ins), po, qo);
    const a1 = xaEccMv128(xaEccRedp256Reg(xaEccProd(a0, 3n)));
    return xaEccStore4(xaEccP256DblReg(a1), 8n);
  } else if (al_eq(k, sym("sqr-dbl3"))) {
    const a0 = xaEccAddr(xaEccAddr(acc, 7n, d, po, qo), 6n, a, po, qo);
    const a1 = xaEccMv128(xaEccRedp256Reg(xaEccSqr(a0)));
    return xaEccStore4(xaEccP256DblReg(xaEccP256DblReg(xaEccP256DblReg(a1))), 8n);
  } else if (al_eq(k, sym("mul-dbl48"))) {
    const a0 = xaEccAddr(xaEccAddr(xaEccAddr(acc, 7n, d, po, qo), 6n, a, po, qo), 3n, nth(3n, ins), po, qo);
    const a1 = xaEccMv128(xaEccRedp256Reg(xaEccProd(a0, 3n)));
    const a2 = xaEccStore4(xaEccP256DblReg(xaEccP256DblReg(a1)), 8n);
    return xaEccStore4(xaEccAddr(xaEccP256DblReg(a2), 7n, nth(4n, ins), po, qo), 8n);
  } else if (al_eq(k, sym("mul-mul3"))) {
    const a0 = xaEccAddr(xaEccAddr(xaEccAddr(acc, 7n, d, po, qo), 6n, a, po, qo), 3n, nth(3n, ins), po, qo);
    const a1 = xaEccP256DblReg(xaEccMv128(xaEccRedp256Reg(xaEccProd(a0, 3n))));
    const a2 = xaEccP256Csub(xaAsm(a1, xorRr(0n, 0n), addRr(8n, 12n), adcRr(9n, 13n), adcRr(10n, 14n), adcRr(11n, 15n)));
    return xaEccStore4(a2, 8n);
  } else {
    const a0 = xaEccAddr(xaEccAddr(xaEccAddr(acc, 7n, d, po, qo), 6n, a, po, qo), 2n, nth(3n, ins), po, qo);
    return xaEccAddsubBody(a0, f, al_eq(k, sym("sub")));
  }
}

/** Emit a sequence of fused field operations in field `f`. */
// local
function xaEccRunSeq(acc: unknown, f: unknown, po: unknown, qo: unknown, ops: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    return xaEccRunSeq(xaEccEmitOp(acc, f, po, qo, head(ops)), f, po, qo, tail(ops));
  }
}

/** Constant-time scalar swap of four 64-bit lanes between `[rsp + oa]` and `[rsp + ob]` masked by `rax`. */
// local
function xaEccCswap4(acc: unknown, oa: unknown, ob: unknown, k: unknown): unknown {
  if ((k === 32n)) {
    return acc;
  } else {
    return xaEccCswap4(xaAeadStq(xaAeadStq(xaAsm(
      xaAeadLdq(xaAeadLdq(acc, 8n, 4n, (oa + k)), 9n, 4n, (ob + k)),
      movRr(10n, 8n),
      xorRr(10n, 9n),
      andRr(10n, 0n),
      xorRr(8n, 10n),
      xorRr(9n, 10n)
    ), 4n, (oa + k), 8n), 4n, (ob + k), 9n), oa, ob, (k + 8n));
  }
}

/** Constant-time scalar swap of 32-byte stack slots `[rsp + oa]` and `[rsp + ob]` when `bit-off` low bit is 1. */
// local
function xaEccCswapStk(acc: unknown, oa: unknown, ob: unknown, bitOff: unknown): unknown {
  return xaEccCswap4(xaAsm(acc, movRm(0n, 4n, bitOff), andRi(0n, 1n), negR(0n)), oa, ob, 0n);
}

/**
 * Fused leaf epilogue: wipe `ny` 32-byte stack slots via legacy SSE2 (zero AVX transition penalty), release `fsz`
 * bytes, zero scratch GPRs and return 1.
 */
// local
function xaEccFusedExit(acc: unknown, fsz: unknown, ny: unknown): unknown {
  return xaEccExit(xaAsm(xaAeadWipe16(xaAsm(acc, pxorXx(1n, 1n)), 0n, (ny * 2n)), addRi(4n, fsz)));
}

/** Emit `rt_p256_dbl_hw(rdi = P, rsi = count)`: `count >= 1` Jacobian a = -3 doublings of P = (x, y, z). */
// local
function xaRtP256DblOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_p256_dbl_hw"),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 256n),
    movMr(4n, 224n, 7n),
    movMr(4n, 232n, 6n),
    label(".Lpdbl_lp")
  );
  const ops = [
    [sym("sqr"), 0n, cons(sym("p"), 64n)],
    [sym("sqr"), 32n, cons(sym("p"), 32n)],
    [sym("mul-dbl48"), 128n, cons(sym("p"), 0n), 32n, 160n],
    [sym("sub"), 96n, cons(sym("p"), 0n), 0n],
    [sym("add"), 64n, cons(sym("p"), 0n), 0n],
    [sym("mul-mul3"), 96n, 96n, 64n],
    [sym("sqr"), 192n, 96n],
    [sym("sub"), cons(sym("p"), 0n), 192n, 160n],
    [sym("mul-dbl"), cons(sym("p"), 64n), cons(sym("p"), 32n), cons(sym("p"), 64n)],
    [sym("sub"), 160n, 128n, cons(sym("p"), 0n)],
    [sym("mul"), 160n, 96n, 160n],
    [sym("sqr-dbl3"), 192n, 32n],
    [sym("sub"), cons(sym("p"), 32n), 160n, 192n]
  ];
  const a1 = xaEccRunSeq(a0, 1n, 224n, 224n, ops);
  return xaEccFusedExit(xaAsm(a1, movRm(0n, 4n, 232n), subRi(0n, 1n), movMr(4n, 232n, 0n), jcc("ne", ".Lpdbl_lp")), 256n, 8n);
}

/**
 * Emit `rt_p256_madd_hw(rdi = P, rsi = Q, rdx = neg, rcx = out_st)`: incomplete Jacobian mixed add P += +-Q,
 * storing fixnum status `(z==0) | ((R==0) << 1)` at `[out_st]` (constant-time conditional negate, zero secret branches).
 */
// local
function xaRtP256MaddOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_p256_madd_hw"),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 320n),
    movMr(4n, 256n, 7n),
    movMr(4n, 264n, 6n),
    movMr(4n, 272n, 1n),
    movRr(5n, 2n)
  );
  const a1 = xaEccAddpMask(xaAsm(
    xaAeadLdq(xaAeadLdq(xaAeadLdq(xaAeadLdq(a0, 12n, 6n, 32n), 13n, 6n, 40n), 14n, 6n, 48n), 15n, 6n, 56n),
    xorRr(8n, 8n),
    xorRr(9n, 9n),
    xorRr(10n, 10n),
    xorRr(11n, 11n),
    subRr(8n, 12n),
    sbbRr(9n, 13n),
    sbbRr(10n, 14n),
    sbbRr(11n, 15n),
    sbbRr(0n, 0n),
    xorRr(6n, 6n)
  ));
  const a2 = xaEccStore4(xaAsm(
    xaEccCmovc(xaEccCmovc(xaEccCmovc(xaEccCmovc(xaAsm(a1, shrRi(5n, 1n)), 12n, 8n), 13n, 9n), 14n, 10n), 15n, 11n),
    leaRm(7n, 4n, 224n)
  ), 12n);
  const a3 = xaAsm(
    xaEccRunSeq(a2, 1n, 256n, 264n, [
      [sym("sqr"), 0n, cons(sym("p"), 64n)],
      [sym("mul"), 32n, cons(sym("q"), 0n), 0n],
      [sym("mul"), 64n, cons(sym("p"), 64n), 0n],
      [sym("sub"), 0n, 32n, cons(sym("p"), 0n)],
      [sym("mul"), 64n, 224n, 64n],
      [sym("sqr"), 128n, 0n],
      [sym("sub"), 32n, 64n, cons(sym("p"), 32n)]
    ]),
    orRr(8n, 9n),
    orRr(10n, 11n),
    orRr(8n, 10n),
    movMr(4n, 288n, 8n)
  );
  const a4 = xaAsm(
    xaEccRunSeq(a3, 1n, 256n, 264n, [
      [sym("mul"), 96n, 0n, 128n],
      [sym("sqr"), 160n, 32n],
      [sym("mul"), 64n, cons(sym("p"), 0n), 128n],
      [sym("sub"), 160n, 160n, 96n],
      [sym("dbl"), 192n, 64n],
      [sym("mul"), 128n, cons(sym("p"), 32n), 96n],
      [sym("sub"), cons(sym("p"), 0n), 160n, 192n],
      [sym("sub"), 160n, 64n, cons(sym("p"), 0n)],
      [sym("mul"), cons(sym("p"), 64n), cons(sym("p"), 64n), 0n]
    ]),
    orRr(12n, 13n),
    orRr(14n, 15n),
    orRr(12n, 14n),
    movMr(4n, 280n, 12n)
  );
  const a5 = xaAsm(
    xaEccRunSeq(a4, 1n, 256n, 264n, [[sym("mul"), 160n, 32n, 160n], [sym("sub"), cons(sym("p"), 32n), 160n, 128n]]),
    movRm(8n, 4n, 280n),
    movRr(9n, 8n),
    negR(9n),
    orRr(8n, 9n),
    shrRi(8n, 63n),
    xorRi(8n, 1n),
    movRm(10n, 4n, 288n),
    movRr(11n, 10n),
    negR(11n),
    orRr(10n, 11n),
    shrRi(10n, 63n),
    xorRi(10n, 1n),
    shlRi(10n, 1n),
    orRr(8n, 10n),
    movRm(7n, 4n, 272n),
    movMr(7n, 0n, 8n)
  );
  return xaEccFusedExit(a5, 320n, 10n);
}

/**
 * Emit `rt_fe25519_ed_dbl_hw(rdi = P, rsi = count, rdx = want_t)`: `count >= 1` extended Edwards doublings of P,
 * computing T = E * H after the final iteration when public `want_t != 0`.
 */
// local
function xaRtEdDblOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_fe25519_ed_dbl_hw"),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 256n),
    movMr(4n, 224n, 7n),
    movMr(4n, 232n, 6n),
    movMr(4n, 240n, 2n),
    label(".Ledbl_lp")
  );
  const ops = [
    [sym("sqr"), 0n, cons(sym("p"), 0n)],
    [sym("sqr"), 32n, cons(sym("p"), 32n)],
    [sym("sqr"), 64n, cons(sym("p"), 64n)],
    [sym("add"), 64n, 64n, 64n],
    [sym("add"), 192n, 0n, 32n],
    [sym("add"), 96n, cons(sym("p"), 0n), cons(sym("p"), 32n)],
    [sym("sqr"), 96n, 96n],
    [sym("sub"), 96n, 192n, 96n],
    [sym("sub"), 160n, 0n, 32n],
    [sym("add"), 128n, 64n, 160n],
    [sym("mul"), cons(sym("p"), 0n), 96n, 128n],
    [sym("mul"), cons(sym("p"), 32n), 160n, 192n],
    [sym("mul"), cons(sym("p"), 64n), 128n, 160n]
  ];
  const a1 = xaAsm(
    xaEccRunSeq(a0, 0n, 224n, 224n, ops),
    movRm(0n, 4n, 232n),
    subRi(0n, 1n),
    movMr(4n, 232n, 0n),
    jcc("ne", ".Ledbl_lp"),
    movRm(0n, 4n, 240n),
    cmpRi(0n, 0n),
    jcc("e", ".Ledbl_dn")
  );
  const a2 = xaEccRunSeq(a1, 0n, 224n, 224n, [[sym("mul"), cons(sym("p"), 96n), 96n, 192n]]);
  return xaEccFusedExit(xaAsm(a2, label(".Ledbl_dn")), 256n, 8n);
}

/**
 * Emit `rt_fe25519_ed_add_hw(rdi = P, rsi = Q, rdx = neg, rcx = flags)`: extended Edwards addition P += +-Q
 * (`flags` bit 0 = want_t, bit 1 = cached 4-slot Q vs Niels 3-slot Q; constant-time masked swap for `neg`).
 */
// local
function xaRtEdAddOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_fe25519_ed_add_hw"),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 352n),
    movMr(4n, 320n, 7n),
    movMr(4n, 328n, 6n),
    movMr(4n, 336n, 2n),
    movMr(4n, 344n, 1n)
  );
  const a1 = xaEccCswapStk(xaEccRunSeq(a0, 0n, 320n, 328n, [[sym("copy"), 256n, cons(sym("q"), 0n)], [sym("copy"), 288n, cons(sym("q"), 32n)]]), 256n, 288n, 336n);
  const a2 = xaAsm(
    xaEccRunSeq(a1, 0n, 320n, 328n, [
      [sym("sub"), 0n, cons(sym("p"), 32n), cons(sym("p"), 0n)],
      [sym("add"), 32n, cons(sym("p"), 32n), cons(sym("p"), 0n)],
      [sym("mul"), 0n, 0n, 288n],
      [sym("mul"), 32n, 32n, 256n]
    ]),
    movRm(0n, 4n, 344n),
    andRi(0n, 2n),
    cmpRi(0n, 0n),
    jcc("ne", ".Leda_c")
  );
  const a3 = xaAsm(
    xaEccRunSeq(a2, 0n, 320n, 328n, [
      [sym("mul"), 64n, cons(sym("p"), 96n), cons(sym("q"), 64n)],
      [sym("add"), 96n, cons(sym("p"), 64n), cons(sym("p"), 64n)]
    ]),
    jmp(".Leda_t"),
    label(".Leda_c")
  );
  const a4 = xaEccRunSeq(a3, 0n, 320n, 328n, [
    [sym("mul"), 64n, cons(sym("p"), 96n), cons(sym("q"), 96n)],
    [sym("mul"), 96n, cons(sym("p"), 64n), cons(sym("q"), 64n)]
  ]);
  const a5 = xaEccCswapStk(xaEccRunSeq(xaAsm(a4, label(".Leda_t")), 0n, 320n, 328n, [
    [sym("sub"), 128n, 32n, 0n],
    [sym("add"), 224n, 32n, 0n],
    [sym("sub"), 160n, 96n, 64n],
    [sym("add"), 192n, 96n, 64n]
  ]), 160n, 192n, 336n);
  const a6 = xaAsm(
    xaEccRunSeq(a5, 0n, 320n, 328n, [
      [sym("mul"), cons(sym("p"), 0n), 128n, 160n],
      [sym("mul"), cons(sym("p"), 32n), 192n, 224n],
      [sym("mul"), cons(sym("p"), 64n), 160n, 192n]
    ]),
    movRm(0n, 4n, 344n),
    andRi(0n, 1n),
    cmpRi(0n, 0n),
    jcc("e", ".Leda_d")
  );
  const a7 = xaEccRunSeq(a6, 0n, 320n, 328n, [[sym("mul"), cons(sym("p"), 96n), 128n, 224n]]);
  return xaEccFusedExit(xaAsm(a7, label(".Leda_d")), 352n, 11n);
}

/** One AVX2 masked-scan loop body for `c` 32-byte slots (2 or 3): masks `[rsi + 32*s]` by `ymm3` into `ymm(s)`. */
// local
function xaEccLkpBody(acc: unknown, c: unknown, lp: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label(lp),
    movRr(10n, 9n),
    xorRr(10n, 8n),
    movRr(11n, 10n),
    negR(11n),
    orRr(10n, 11n),
    sarRi(10n, 63n),
    notR(10n)
  );
  const a1 = xaAeadVx(xaEccVmovq(a0, 3n, 10n), 1n, 1n, 2n, 0n, 89n, 3n, 3n, -1n);
  const a2 = xaAeadVpor(xaAeadVxm(a1, 1n, 1n, 1n, 3n, 219n, 4n, 6n, 0n, -1n), 0n, 0n, 4n);
  const a3 = xaAeadVpor(xaAeadVxm(a2, 1n, 1n, 1n, 3n, 219n, 4n, 6n, 32n, -1n), 1n, 1n, 4n);
  const a4 = (
    (c === 3n)
      ? xaAeadVpor(xaAeadVxm(a3, 1n, 1n, 1n, 3n, 219n, 4n, 6n, 64n, -1n), 2n, 2n, 4n)
      : a3
  );
  return xaAsm(a4, addRi(6n, (c * 32n)), addRi(9n, 1n), cmpRr(9n, 1n), jcc("b", lp));
}

/** Shared secret-wiping epilogue for `rt_ecc_lookup_hw`: clears all YMMs and scratch GPRs/flags and returns 1. */
// local
function xaEccLkpExit(acc: unknown): unknown {
  return xaAsm(
    xaAeadVzeroall(acc),
    xorRr(1n, 1n),
    xorRr(2n, 2n),
    xorRr(6n, 6n),
    xorRr(8n, 8n),
    xorRr(9n, 9n),
    xorRr(10n, 10n),
    xorRr(11n, 11n),
    movRi(0n, 1n),
    ret()
  );
}

/**
 * Emit `rt_ecc_lookup_hw(rdi = dp, rsi = tp, rdx = c, rcx = e, r8 = k)`: constant-time AVX2 masked table lookup
 * for `c = 2` (P-256) or `c = 3` (Ed25519) 32-byte slots across `e` entries; caller-saved registers only.
 */
// local
function xaRtEccLookupOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_ecc_lookup_hw"),
    cmpRi(2n, 3n),
    jcc("e", ".Llkp_c3"),
    cmpRi(1n, 8n),
    jcc("ne", ".Llkp_c2"),
    movRi(10n, 8n),
    cmpRi(8n, 8n),
    cmovcc("b", 10n, 8n)
  );
  const a1 = xaAeadVx(xaAeadVpsrld(xaAeadVx(xaAeadVx(xaAeadVx(xaEccVmovq(a0, 7n, 10n), 1n, 1n, 2n, 0n, 88n, 7n, 7n, -1n), 1n, 1n, 1n, 8n, 239n, 8n, 8n, -1n), 1n, 1n, 1n, 8n, 118n, 9n, 8n, -1n), 9n, 9n, 31n), 1n, 1n, 1n, 9n, 254n, 6n, 9n, -1n);
  const a2 = xaAsm(
    xaAeadVzeroall(xaAsm(xaEccLkpExit(xaEccLkpC2e8(a1, 0n)), label(".Llkp_c2"))),
    xorRr(9n, 9n),
    cmpRi(1n, 0n),
    jcc("e", ".Llkp_st")
  );
  const a3 = xaAsm(
    xaAeadVzeroall(xaAsm(xaEccLkpBody(a2, 2n, ".Llkp_2"), jmp(".Llkp_st"), label(".Llkp_c3"))),
    xorRr(9n, 9n),
    cmpRi(1n, 0n),
    jcc("e", ".Llkp_st")
  );
  const a4 = xaAsm(xaEccLkpBody(a3, 3n, ".Llkp_3"), label(".Llkp_st"));
  const a5 = xaAsm(xaAeadYst(xaAeadYst(a4, 7n, 0n, 0n), 7n, 32n, 1n), cmpRi(2n, 3n), jcc("ne", ".Llkp_dn"));
  return xaEccLkpExit(xaAsm(xaAeadYst(a5, 7n, 64n, 2n), label(".Llkp_dn")));
}

/**
 * Emit `rt_ecc_hw_probe(rdi) -> rax`: 1 (portable) when `ALIEN_NO_HW_ECC=1`, else 3 when AVX2 (bit 5), BMI2 (bit 8)
 * and ADX (bit 19) of CPUID.7.0:EBX are present (with OSXSAVE + AVX state), else 1.
 */
// local
function xaRtEccProbeOnto(acc: unknown): unknown {
  return xaRtEnvCpuidProbeOnto(acc, "rt_ecc_hw_probe", ".Lecp_", [1162431553n, 1330536270n, 1599555679n, 1027818309n], 524576n, 1n, 3n, 0n, 0n);
}

/** True when the field VM is present in the shaken runtime routine set `rt-names`. */
export function xaRtEccNeededP(rtNames: unknown): unknown {
  return al_bool((!(xaSbHasP("rt_w1d_ecc_hw_flags", rtNames) === null)));
}

/** Emit the ECC probe, eight field arithmetic leaves, four fused point-op leaves, the AVX2 lookup leaf, and the P-384 leaves. */
export function xaRtEccX64Ir(): unknown {
  return xaAppendFast(
    reverse(xaRtEccLookupOnto(xaRtEdAddOnto(xaRtEdDblOnto(xaRtP256MaddOnto(xaRtP256DblOnto(xaRtEccAddsubOnto(xaRtEccAddsubOnto(xaRtEccAddsubOnto(xaRtEccAddsubOnto(xaRtEccSqOnto(xaRtEccMulOnto(xaRtEccSqOnto(xaRtEccMulOnto(xaRtEccProbeOnto(null), "rt_fe25519_mul_hw", 0n), "rt_fe25519_sq_hw", 0n), "rt_p256_mont_mul_hw", 1n), "rt_p256_mont_sq_hw", 1n), "rt_fe25519_add_hw", 0n, null), "rt_fe25519_sub_hw", 0n, true), "rt_p256_add_hw", 1n, null), "rt_p256_sub_hw", 1n, true))))))),
    xaRtP384X64Ir()
  );
}

/** Emit `adcx` (pfx 102) or `adox` (pfx 243) `r64 dst, [base + disp]`. */
// local
function xaModexpAdxM(acc: unknown, pfx: unknown, dst: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadEmitBytes(acc, cons(
    pfx,
    cons(
      (72n + ((dst >= 8n) ? 4n : 0n) + ((base >= 8n) ? 1n : 0n)),
      cons(15n, cons(56n, cons(246n, xaAeadMemop(dst, base, disp))))
    )
  ));
}

/** Emit `sbb r64, [base + disp]`. */
// local
function xaModexpSbbqM(acc: unknown, dst: unknown, base: unknown, disp: unknown): unknown {
  return xaAeadGm(acc, [27n], dst, base, disp, null);
}

/** Emit one limb of a 4x-unrolled multiply-add loop (`[rdi + o] += [rsi + o] * rdx`) using `lo` and alternating `hi`. */
// local
function xaModexpLimb(acc: unknown, k: unknown, lo: unknown, hiDst: unknown, hiPrev: unknown): unknown {
  const o = (k * 8n);
  const a0 = xaAeadMulxM(acc, hiDst, lo, 6n, o);
  const a1 = xaModexpAdxM(a0, 102n, lo, 7n, o);
  const a2 = xaEccAdx(a1, 243n, lo, hiPrev);
  return xaAeadStq(a2, 7n, o, lo);
}

/** Emit 4 limbs `k0..k0+3` of a multiply-add loop (`[rdi + o] += [rsi + o] * rdx`). */
// local
function xaModexpLimb4(acc: unknown, k0: unknown): unknown {
  return xaModexpLimb(xaModexpLimb(xaModexpLimb(xaModexpLimb(acc, k0, 0n, 11n, 10n), (k0 + 1n), 9n, 10n, 11n), (k0 + 2n), 0n, 11n, 10n), (k0 + 3n), 9n, 10n, 11n);
}

/** Emit a 16x+8x+4x-unrolled multiply-add loop (`[rdi] += [rsi] * rdx`) over `rcx` limbs (`r8 == 0`, carry in `r10`). */
// local
function xaModexpMaddLoop(acc: unknown, lp8: unknown, lp4: unknown, lp1c: unknown, lp1: unknown, lpd: unknown): unknown {
  const lp16 = (lp8 + "x");
  const a0 = xaAsm(acc, cmpRi(1n, 16n), jcc("b", (lp8 + "c")), label(lp16), xorRr(0n, 0n));
  const a1 = xaModexpLimb4(xaModexpLimb4(xaModexpLimb4(xaModexpLimb4(a0, 0n), 4n), 8n), 12n);
  const a2 = xaAsm(
    xaEccAdx(xaEccAdx(a1, 102n, 10n, 8n), 243n, 10n, 8n),
    addRi(6n, 128n),
    addRi(7n, 128n),
    subRi(1n, 16n),
    cmpRi(1n, 16n),
    jcc("ae", lp16),
    label((lp8 + "c")),
    cmpRi(1n, 8n),
    jcc("b", (lp4 + "c")),
    label(lp8),
    xorRr(0n, 0n)
  );
  const a3 = xaModexpLimb4(xaModexpLimb4(a2, 0n), 4n);
  const a4 = xaAsm(
    xaEccAdx(xaEccAdx(a3, 102n, 10n, 8n), 243n, 10n, 8n),
    addRi(6n, 64n),
    addRi(7n, 64n),
    subRi(1n, 8n),
    label((lp4 + "c")),
    cmpRi(1n, 4n),
    jcc("b", lp1c),
    label(lp4),
    xorRr(0n, 0n)
  );
  const a5 = xaModexpLimb4(a4, 0n);
  const a6 = xaAsm(
    xaEccAdx(xaEccAdx(a5, 102n, 10n, 8n), 243n, 10n, 8n),
    addRi(6n, 32n),
    addRi(7n, 32n),
    subRi(1n, 4n),
    label(lp1c),
    cmpRi(1n, 0n),
    jcc("e", lpd),
    label(lp1),
    xorRr(0n, 0n)
  );
  const a7 = xaModexpLimb(a6, 0n, 0n, 11n, 10n);
  return xaAsm(
    xaEccAdx(xaEccAdx(xaAsm(a7, movRr(10n, 11n)), 102n, 10n, 8n), 243n, 10n, 8n),
    addRi(6n, 8n),
    addRi(7n, 8n),
    subRi(1n, 1n),
    jcc("ne", lp1),
    label(lpd)
  );
}

/**
 * Emit SOS Montgomery reduction (`t[0..2n-1]` -> canonical `dst[0..n-1]`) with `n0_inv` at `[r14 + 1040]`,
 * `[rsp+0] = dst`, `r13 = mod`, `r14 = tbuf`, `r15 = nlimbs`, `rbx = 8 * nlimbs`, local labels prefixed `pfx`.
 */
// local
function xaModexpSosReduce(acc: unknown, pfx: unknown): unknown {
  const a0 = xaAsm(
    acc,
    xorRr(8n, 8n),
    xorRr(12n, 12n),
    movRr(5n, 15n),
    movMr(4n, 8n, 14n),
    label((pfx + "ro")),
    movRm(7n, 4n, 8n)
  );
  const a1 = xaAeadImulqM(xaAeadLdq(a0, 2n, 7n, 0n), 2n, 14n, 1040n);
  const a2 = xaAsm(a1, movRr(6n, 13n), movRr(1n, 15n), xorRr(10n, 10n));
  const a3 = xaModexpMaddLoop(a2, (pfx + "r8"), (pfx + "r4"), (pfx + "r1c"), (pfx + "r1"), (pfx + "rd"));
  const a4 = xaAeadStq(xaAsm(
    xaAeadLdq(a3, 0n, 7n, 0n),
    addRr(0n, 10n),
    movRr(9n, 8n),
    adcRr(9n, 8n),
    addRr(0n, 12n),
    adcRr(9n, 8n)
  ), 7n, 0n, 0n);
  const a5 = xaAsm(
    a4,
    movRr(12n, 9n),
    movRm(0n, 4n, 8n),
    addRi(0n, 8n),
    movMr(4n, 8n, 0n),
    subRi(5n, 1n),
    jcc("ne", (pfx + "ro")),
    movRm(7n, 4n, 0n),
    movRr(6n, 14n),
    addRr(6n, 3n),
    movRr(8n, 13n),
    movRr(1n, 15n),
    xorRr(9n, 9n),
    label((pfx + "sb"))
  );
  const a6 = xaAeadStq(xaAsm(xaModexpSbbqM(xaAsm(xaAeadLdq(a5, 0n, 6n, 0n), addRr(9n, 9n)), 0n, 8n, 0n), sbbRr(9n, 9n)), 7n, 0n, 0n);
  const a7 = xaAsm(
    a6,
    addRi(6n, 8n),
    addRi(8n, 8n),
    addRi(7n, 8n),
    subRi(1n, 1n),
    jcc("ne", (pfx + "sb")),
    movRr(0n, 12n),
    addRr(9n, 9n)
  );
  const a8 = xaAsm(
    xaEccGrp1I8(a7, 3n, 0n, 0n),
    sbbRr(9n, 9n),
    movRm(7n, 4n, 0n),
    movRr(6n, 14n),
    addRr(6n, 3n),
    movRr(1n, 15n),
    label((pfx + "sl"))
  );
  const a9 = xaAsm(xaAeadLdq(xaAeadLdq(a8, 0n, 7n, 0n), 2n, 6n, 0n), xorRr(2n, 0n), andRr(2n, 9n), xorRr(0n, 2n));
  return xaAsm(
    xaAeadStq(a9, 7n, 0n, 0n),
    addRi(7n, 8n),
    addRi(6n, 8n),
    subRi(1n, 1n),
    jcc("ne", (pfx + "sl"))
  );
}

/** Shared epilogue for `rt_mont_mul_hw` and `rt_mont_sqr_hw`: free `fsz` public stack bytes, restore callee-saved, scrub. */
// local
function xaModexpLeafExit(acc: unknown, fsz: unknown): unknown {
  return xaAsm(
    acc,
    addRi(4n, fsz),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(5n),
    pop(3n),
    xorRr(1n, 1n),
    xorRr(2n, 2n),
    xorRr(6n, 6n),
    xorRr(7n, 7n),
    xorRr(8n, 8n),
    xorRr(9n, 9n),
    xorRr(10n, 10n),
    xorRr(11n, 11n),
    movRi(0n, 1n),
    ret()
  );
}

/**
 * Emit `rt_mont_mul_hw(rdi = dst, rsi = a, rdx = b, rcx = mod, r8 = tbuf, r9 = nlimbs) -> 1`:
 * 4x-unrolled BMI2+ADX SOS Montgomery multiply; reads `n0_inv` at `[tbuf+1040]`, zero stack secrets, full GPR scrub.
 */
// local
function xaRtMontMulHwOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_mont_mul_hw"),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 24n),
    movMr(4n, 0n, 7n),
    movMr(4n, 8n, 2n),
    movRr(12n, 6n),
    movRr(13n, 1n),
    movRr(14n, 8n),
    movRr(15n, 9n),
    movRr(3n, 9n),
    shlRi(3n, 3n),
    xorRr(0n, 0n),
    movRr(7n, 14n),
    movRr(1n, 15n),
    shlRi(1n, 1n),
    label(".Lmm_z")
  );
  const a1 = xaAsm(
    xaAeadStq(a0, 7n, 0n, 0n),
    addRi(7n, 8n),
    subRi(1n, 1n),
    jcc("ne", ".Lmm_z"),
    movRr(5n, 15n),
    xorRr(8n, 8n),
    movMr(4n, 16n, 14n),
    label(".Lmm_out"),
    movRm(0n, 4n, 8n)
  );
  const a2 = xaAsm(
    xaAeadLdq(a1, 2n, 0n, 0n),
    addRi(0n, 8n),
    movMr(4n, 8n, 0n),
    movRr(6n, 12n),
    movRm(7n, 4n, 16n),
    movRr(1n, 15n),
    xorRr(10n, 10n)
  );
  const a3 = xaModexpMaddLoop(a2, ".Lmm_m8", ".Lmm_m4", ".Lmm_m1c", ".Lmm_m1", ".Lmm_md");
  const a4 = xaAsm(
    xaAeadStq(a3, 7n, 0n, 10n),
    movRm(0n, 4n, 16n),
    addRi(0n, 8n),
    movMr(4n, 16n, 0n),
    subRi(5n, 1n),
    jcc("ne", ".Lmm_out")
  );
  return xaModexpLeafExit(xaModexpSosReduce(a4, ".Lmm_"), 24n);
}

/**
 * Emit `rt_mont_sqr_hw(rdi = dst, rsi = a, rdx = mod, rcx = tbuf, r8 = nlimbs, r9 = count) -> 1`:
 * Runs `count >= 1` consecutive BMI2+ADX SOS Montgomery squarings (triangular product + fused double/diag + SOS reduce).
 */
// local
function xaRtMontSqrHwOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_mont_sqr_hw"),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 40n),
    movMr(4n, 0n, 7n),
    movMr(4n, 16n, 9n),
    movRr(12n, 6n),
    movRr(13n, 2n),
    movRr(14n, 1n),
    movRr(15n, 8n),
    movRr(3n, 8n),
    shlRi(3n, 3n),
    label(".Lms_cnt"),
    xorRr(0n, 0n),
    movRr(7n, 14n),
    movRr(1n, 15n),
    shlRi(1n, 1n),
    label(".Lms_z")
  );
  const a1 = xaAsm(
    xaAeadStq(a0, 7n, 0n, 0n),
    addRi(7n, 8n),
    subRi(1n, 1n),
    jcc("ne", ".Lms_z"),
    cmpRi(15n, 1n),
    jcc("be", ".Lms_dg0"),
    xorRr(8n, 8n),
    movRr(5n, 15n),
    subRi(5n, 1n),
    movMr(4n, 24n, 12n),
    movRr(0n, 14n),
    addRi(0n, 8n),
    movMr(4n, 32n, 0n),
    label(".Lms_tri"),
    movRm(6n, 4n, 24n)
  );
  const a2 = xaAsm(
    xaAeadLdq(a1, 2n, 6n, 0n),
    addRi(6n, 8n),
    movMr(4n, 24n, 6n),
    movRm(7n, 4n, 32n),
    movRr(1n, 5n),
    xorRr(10n, 10n)
  );
  const a3 = xaModexpMaddLoop(a2, ".Lms_t8", ".Lms_t4", ".Lms_t1c", ".Lms_t1", ".Lms_td");
  const a4 = xaAsm(
    xaAeadStq(a3, 7n, 0n, 10n),
    movRm(0n, 4n, 32n),
    addRi(0n, 16n),
    movMr(4n, 32n, 0n),
    subRi(5n, 1n),
    jcc("ne", ".Lms_tri"),
    label(".Lms_dg0"),
    movRr(6n, 12n),
    movRr(7n, 14n),
    movRr(1n, 15n),
    xorRr(10n, 10n),
    xorRr(11n, 11n),
    label(".Lms_dg")
  );
  const a5 = xaAeadLdq(xaAeadLdq(xaAeadMulx(xaAeadLdq(a4, 2n, 6n, 0n), 9n, 0n, 2n), 8n, 7n, 0n), 5n, 7n, 8n);
  const a6 = xaAsm(
    a5,
    addRr(8n, 8n),
    adcRr(5n, 5n),
    sbbRr(2n, 2n),
    negR(2n),
    orRr(8n, 10n),
    movRr(10n, 2n),
    addRr(11n, 11n),
    adcRr(8n, 0n),
    adcRr(5n, 9n),
    sbbRr(11n, 11n)
  );
  const a7 = xaAsm(
    xaAeadStq(xaAeadStq(a6, 7n, 0n, 8n), 7n, 8n, 5n),
    addRi(6n, 8n),
    addRi(7n, 16n),
    subRi(1n, 1n),
    jcc("ne", ".Lms_dg")
  );
  const a8 = xaAsm(
    xaModexpSosReduce(a7, ".Lms_"),
    movRm(12n, 4n, 0n),
    movRm(0n, 4n, 16n),
    subRi(0n, 1n),
    movMr(4n, 16n, 0n),
    jcc("ne", ".Lms_cnt")
  );
  return xaModexpLeafExit(a8, 40n);
}

/**
 * Emit `rt_mont_gather_hw(rdi = dst, rsi = tbl, rdx = idx, rcx = nlimbs) -> 1`:
 * Constant-time AVX2 linear masked gather over all 16 table entries (`idx` secret, `vzeroall` + GPR scrub).
 */
// local
function xaRtMontGatherHwOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    xaAeadVzeroall(xaAsm(acc, label("rt_mont_gather_hw"), push(3n))),
    shlRi(1n, 3n),
    movRr(8n, 7n),
    movRr(9n, 1n),
    xorRr(0n, 0n),
    label(".Lmg_z")
  );
  const a1 = xaAsm(
    xaAeadStq(a0, 8n, 0n, 0n),
    addRi(8n, 8n),
    subRi(9n, 8n),
    jcc("ne", ".Lmg_z"),
    xorRr(8n, 8n),
    label(".Lmg_out"),
    movRr(10n, 8n),
    xorRr(10n, 2n),
    movRr(11n, 10n),
    negR(11n),
    orRr(10n, 11n),
    sarRi(10n, 63n),
    notR(10n)
  );
  const a2 = xaAsm(
    xaAeadVx(xaEccVmovq(a1, 3n, 10n), 1n, 1n, 2n, 0n, 89n, 3n, 3n, -1n),
    movRr(0n, 7n),
    movRr(9n, 1n),
    cmpRi(9n, 32n),
    jcc("b", ".Lmg_1c"),
    label(".Lmg_4")
  );
  const a3 = xaAeadYst(xaAeadVpor(xaAeadVxm(xaAeadYld(a2, 0n, 0n, 0n), 1n, 1n, 1n, 3n, 219n, 1n, 6n, 0n, -1n), 0n, 0n, 1n), 0n, 0n, 0n);
  const a4 = xaAsm(
    a3,
    addRi(0n, 32n),
    addRi(6n, 32n),
    subRi(9n, 32n),
    cmpRi(9n, 32n),
    jcc("ae", ".Lmg_4"),
    label(".Lmg_1c"),
    cmpRi(9n, 0n),
    jcc("e", ".Lmg_nx"),
    label(".Lmg_1")
  );
  const a5 = xaAeadStq(xaAsm(xaAeadLdq(xaAeadLdq(a4, 11n, 6n, 0n), 3n, 0n, 0n), andRr(11n, 10n), orRr(3n, 11n)), 0n, 0n, 3n);
  const a6 = xaAsm(
    a5,
    addRi(0n, 8n),
    addRi(6n, 8n),
    subRi(9n, 8n),
    jcc("ne", ".Lmg_1"),
    label(".Lmg_nx"),
    addRi(8n, 1n),
    cmpRi(8n, 16n),
    jcc("b", ".Lmg_out")
  );
  return xaAsm(
    xaAeadVzeroall(a6),
    pop(3n),
    xorRr(1n, 1n),
    xorRr(2n, 2n),
    xorRr(6n, 6n),
    xorRr(7n, 7n),
    xorRr(8n, 8n),
    xorRr(9n, 9n),
    xorRr(10n, 10n),
    xorRr(11n, 11n),
    movRi(0n, 1n),
    ret()
  );
}

/**
 * Emit `rt_mont_rmodn_hw(rdi = dst, rsi = mod, rdx = tmp, rcx = nlimbs) -> 1`:
 * Constant-time computation of `R mod N = 2^(64*nlimbs) mod N` via `64*nlimbs` fused x86-64 modular doublings.
 */
// local
function xaRtMontRmodnHwOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_mont_rmodn_hw"),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    movRr(12n, 7n),
    movRr(13n, 6n),
    movRr(14n, 2n),
    movRr(15n, 1n),
    xorRr(0n, 0n),
    movRr(7n, 12n),
    movRr(1n, 15n),
    label(".Lmr_z")
  );
  const a1 = xaAsm(xaAeadStq(a0, 7n, 0n, 0n), addRi(7n, 8n), subRi(1n, 1n), jcc("ne", ".Lmr_z"), movRi(0n, 1n));
  const a2 = xaAsm(
    xaAeadStq(a1, 12n, 0n, 0n),
    movRr(5n, 15n),
    shlRi(5n, 6n),
    label(".Lmr_bit"),
    movRr(7n, 12n),
    movRr(6n, 13n),
    movRr(3n, 14n),
    movRr(1n, 15n),
    xorRr(8n, 8n),
    xorRr(9n, 9n),
    label(".Lmr_p1")
  );
  const a3 = xaAsm(
    xaAeadLdq(a2, 0n, 7n, 0n),
    movRr(10n, 0n),
    shlRi(10n, 1n),
    orRr(10n, 8n),
    shrRi(0n, 63n),
    movRr(8n, 0n)
  );
  const a4 = xaAeadStq(xaAsm(xaModexpSbbqM(xaAsm(xaAeadStq(a3, 7n, 0n, 10n), addRr(9n, 9n)), 10n, 6n, 0n), sbbRr(9n, 9n)), 3n, 0n, 10n);
  const a5 = xaAsm(
    a4,
    addRi(7n, 8n),
    addRi(6n, 8n),
    addRi(3n, 8n),
    subRi(1n, 1n),
    jcc("ne", ".Lmr_p1"),
    movRr(0n, 8n),
    addRr(9n, 9n)
  );
  const a6 = xaAsm(
    xaEccGrp1I8(a5, 3n, 0n, 0n),
    sbbRr(9n, 9n),
    movRr(7n, 12n),
    movRr(3n, 14n),
    movRr(1n, 15n),
    label(".Lmr_p2")
  );
  const a7 = xaAsm(xaAeadLdq(xaAeadLdq(a6, 0n, 3n, 0n), 2n, 7n, 0n), xorRr(2n, 0n), andRr(2n, 9n), xorRr(0n, 2n));
  const a8 = xaAsm(
    xaAeadStq(a7, 7n, 0n, 0n),
    addRi(7n, 8n),
    addRi(3n, 8n),
    subRi(1n, 1n),
    jcc("ne", ".Lmr_p2"),
    subRi(5n, 1n),
    jcc("ne", ".Lmr_bit")
  );
  return xaAsm(
    a8,
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(5n),
    pop(3n),
    xorRr(1n, 1n),
    xorRr(2n, 2n),
    xorRr(6n, 6n),
    xorRr(7n, 7n),
    xorRr(8n, 8n),
    xorRr(9n, 9n),
    xorRr(10n, 10n),
    xorRr(11n, 11n),
    movRi(0n, 1n),
    ret()
  );
}

/**
 * Emit `rt_modexp_hw_probe(rdi) -> rax`: 1 (portable) when `ALIEN_NO_HW_MOD=1`, else 3 when AVX2 (bit 5), BMI2 (bit 8)
 * and ADX (bit 19) of CPUID.7.0:EBX are present (with OSXSAVE + AVX state), else 1.
 */
// local
function xaRtModexpProbeOnto(acc: unknown): unknown {
  return xaRtEnvCpuidProbeOnto(acc, "rt_modexp_hw_probe", ".Lmep_", [1162431553n, 1330536270n, 1599555679n, 1027886925n], 524576n, 1n, 3n, 0n, 0n);
}

/** True when `bytes-modexp-ct` is present in the shaken runtime routine set `rt-names`. */
export function xaRtModexpNeededP(rtNames: unknown): unknown {
  return al_bool((!(xaSbHasP("rt_w1d_modexp_hw_flags", rtNames) === null)));
}

/** Emit the modexp CPUID probe, BMI2+ADX SOS multiply/squaring leaves, R mod N leaf, and AVX2 constant-time gather leaf. */
export function xaRtModexpX64Ir(): unknown {
  return reverse(xaRtMontRmodnHwOnto(xaRtMontGatherHwOnto(xaRtMontSqrHwOnto(xaRtMontMulHwOnto(xaRtModexpProbeOnto(null))))));
}

