// [Alien pure view (ts) | 342 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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

// local
function xaSimdBytesLoop(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaSimdBytesLoop(tail(bs), cons(bytesByte(head(bs)), acc));
  }
}

// local
function xaSimdEmit(acc: unknown, bs: unknown): unknown {
  return xaAsm(acc, ascii(xaSimdBytesLoop(bs, null)));
}

// local
function xaSimdLeLoop(v: unknown, n: unknown, acc: unknown): unknown {
  if ((n === 0n)) {
    return reverse(acc);
  } else {
    return xaSimdLeLoop((v >> 8n), (n - 1n), cons((v & 255n), acc));
  }
}

// local
function xaSimdLe(v: unknown, n: unknown): unknown {
  return xaSimdLeLoop(v, n, null);
}

// local
function xaSimdModrm(reg: unknown, rm: unknown): unknown {
  return (192n + (al_mod(reg, 8n) * 8n) + al_mod(rm, 8n));
}

// local
function xaSimdMemopn(reg: unknown, base: unknown, disp: unknown, sc: unknown): unknown {
  const r = al_mod(reg, 8n);
  const b = al_mod(base, 8n);
  const sib = ((b === 4n) ? [36n] : null);
  const sd = al_div(disp, sc);
  if (((disp === 0n) && (!(b === 5n)))) {
    return cons(((r * 8n) + b), sib);
  } else if ((((sd * sc) === disp) && (sd >= -128n) && (sd <= 127n))) {
    return cons((64n + (r * 8n) + b), append(sib, [(sd & 255n)]));
  } else {
    return cons((128n + (r * 8n) + b), append(sib, xaSimdLe(disp, 4n)));
  }
}

// local
function xaSimdMemop(reg: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdMemopn(reg, base, disp, 1n);
}

// local
function xaSimdRex(reg: unknown, rm: unknown): unknown {
  return (64n + ((reg >= 8n) ? 4n : 0n) + ((rm >= 8n) ? 1n : 0n));
}

// local
function xaSimdGm(acc: unknown, opcs: unknown, reg: unknown, base: unknown, disp: unknown, tail_2: unknown): unknown {
  const rx = (72n + ((reg >= 8n) ? 4n : 0n) + ((base >= 8n) ? 1n : 0n));
  return xaSimdEmit(acc, cons(rx, append(opcs, append(xaSimdMemop(reg, base, disp), tail_2))));
}

// local
function xaSimdLdq(acc: unknown, r: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdGm(acc, [139n], r, base, disp, null);
}

// local
function xaSimdStq(acc: unknown, base: unknown, disp: unknown, r: unknown): unknown {
  return xaSimdGm(acc, [137n], r, base, disp, null);
}

// local
function xaSimdAddqM(acc: unknown, r: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdGm(acc, [3n], r, base, disp, null);
}

// local
function xaSimdAdcqM(acc: unknown, r: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdGm(acc, [19n], r, base, disp, null);
}

// local
function xaSimdXorqM(acc: unknown, r: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdGm(acc, [51n], r, base, disp, null);
}

// local
function xaSimdImulqM(acc: unknown, r: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdGm(acc, [15n, 175n], r, base, disp, null);
}

// local
function xaSimdAdcRi8(acc: unknown, r: unknown, imm: unknown): unknown {
  return xaSimdEmit(acc, [(72n + ((r >= 8n) ? 1n : 0n)), 131n, (208n + al_mod(r, 8n)), (imm & 255n)]);
}

// local
function xaSimdStoreU32s(acc: unknown, tmp: unknown, off: unknown, ws: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    return xaSimdStoreU32s(xaAsm(acc, movRi(tmp, head(ws)), movMr32(4n, off, tmp)), tmp, (off + 4n), tail(ws));
  }
}

/** EVEX prefix bytes (62 P0 P1 P2, unmasked, no broadcast) for vector length `ll` (0 xmm, 1 ymm, 2 zmm). */
// local
function xaSimdEvp(ll: unknown, pp: unknown, mm: unknown, w: unknown, v: unknown, reg: unknown, rm: unknown, mem: unknown): unknown {
  return [
    98n,
    ((((reg & 8n) === 0n) ? 128n : 0n) + ((al_truthy(mem) || (rm < 16n)) ? 64n : 0n) + (((rm & 8n) === 0n) ? 32n : 0n) + ((reg < 16n) ? 16n : 0n) + mm),
    ((w * 128n) + ((15n - (v & 15n)) * 8n) + 4n + pp),
    ((ll * 32n) + ((v < 16n) ? 8n : 0n))
  ];
}

// local
function xaSimdEv(acc: unknown, ll: unknown, pp: unknown, mm: unknown, w: unknown, v: unknown, opc: unknown, reg: unknown, rm: unknown, imm: unknown): unknown {
  return xaSimdEmit(acc, append(
    xaSimdEvp(ll, pp, mm, w, v, reg, rm, null),
    cons(opc, cons(xaSimdModrm(reg, rm), ((imm < 0n) ? null : [imm])))
  ));
}

// local
function xaSimdEvm(acc: unknown, ll: unknown, pp: unknown, mm: unknown, w: unknown, v: unknown, opc: unknown, reg: unknown, base: unknown, disp: unknown, n: unknown, imm: unknown): unknown {
  return xaSimdEmit(acc, append(
    xaSimdEvp(ll, pp, mm, w, v, reg, base, true),
    cons(opc, append(xaSimdMemopn(reg, base, disp, n), ((imm < 0n) ? null : [imm])))
  ));
}

/** ZMM (512-bit) EVEX helpers. */
// local
function xaSimdZ3(acc: unknown, mm: unknown, w: unknown, opc: unknown, dst: unknown, a: unknown, b: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, 2n, 1n, mm, w, a, opc, dst, b, imm);
}

// local
function xaSimdZld(acc: unknown, z: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 2n, 2n, 1n, 1n, 0n, 111n, z, base, disp, 64n, -1n);
}

// local
function xaSimdZst(acc: unknown, base: unknown, disp: unknown, z: unknown): unknown {
  return xaSimdEvm(acc, 2n, 2n, 1n, 1n, 0n, 127n, z, base, disp, 64n, -1n);
}

// local
function xaSimdZxor(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdZ3(acc, 1n, 0n, 239n, dst, a, b, -1n);
}

// local
function xaSimdZxorm(acc: unknown, dst: unknown, a: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 2n, 1n, 1n, 0n, a, 239n, dst, base, disp, 64n, -1n);
}

// local
function xaSimdZaddd(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdZ3(acc, 1n, 0n, 254n, dst, a, b, -1n);
}

// local
function xaSimdZadddm(acc: unknown, dst: unknown, a: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 2n, 1n, 1n, 0n, a, 254n, dst, base, disp, 64n, -1n);
}

// local
function xaSimdZprold(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, 2n, 1n, 1n, 0n, dst, 114n, 1n, src, imm);
}

// local
function xaSimdZpshufd(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, 2n, 1n, 1n, 0n, 0n, 112n, dst, src, imm);
}

// local
function xaSimdZshuf64(acc: unknown, dst: unknown, a: unknown, b: unknown, imm: unknown): unknown {
  return xaSimdZ3(acc, 3n, 1n, 67n, dst, a, b, imm);
}

// local
function xaSimdZpunpckldq(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdZ3(acc, 1n, 0n, 98n, dst, a, b, -1n);
}

// local
function xaSimdZpunpckhdq(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdZ3(acc, 1n, 0n, 106n, dst, a, b, -1n);
}

// local
function xaSimdZbcast(acc: unknown, z: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 2n, 1n, 2n, 0n, 0n, 90n, z, base, disp, 16n, -1n);
}

// local
function xaSimdZbcastd(acc: unknown, z: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 2n, 1n, 2n, 0n, 0n, 88n, z, base, disp, 4n, -1n);
}

// local
function xaSimdZbcastq(acc: unknown, z: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 2n, 1n, 2n, 1n, 0n, 89n, z, base, disp, 8n, -1n);
}

// local
function xaSimdZbcastqr(acc: unknown, z: unknown, x: unknown): unknown {
  return xaSimdEv(acc, 2n, 1n, 2n, 1n, 0n, 89n, z, x, -1n);
}

// local
function xaSimdVmovqRx(acc: unknown, gpr: unknown, x: unknown): unknown {
  return xaSimdEv(acc, 0n, 1n, 1n, 1n, 0n, 126n, x, gpr, -1n);
}

// local
function xaSimdVmovqXr(acc: unknown, x: unknown, gpr: unknown): unknown {
  return xaSimdEv(acc, 0n, 1n, 1n, 1n, 0n, 110n, x, gpr, -1n);
}

// local
function xaSimdVmovq64(acc: unknown, ll: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 1n, 1n, 0n, 111n, dst, src, -1n);
}

// local
function xaSimdVpxorq(acc: unknown, ll: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 1n, 1n, a, 239n, dst, b, -1n);
}

// local
function xaSimdPmadd52l(acc: unknown, ll: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 2n, 1n, a, 180n, dst, b, -1n);
}

// local
function xaSimdPmadd52h(acc: unknown, ll: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 2n, 1n, a, 181n, dst, b, -1n);
}

// local
function xaSimdZpmadd52lm(acc: unknown, dst: unknown, a: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 2n, 1n, 2n, 1n, a, 180n, dst, base, disp, 64n, -1n);
}

// local
function xaSimdZpmadd52hm(acc: unknown, dst: unknown, a: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 2n, 1n, 2n, 1n, a, 181n, dst, base, disp, 64n, -1n);
}

// local
function xaSimdZclmul(acc: unknown, dst: unknown, a: unknown, b: unknown, imm: unknown): unknown {
  return xaSimdZ3(acc, 3n, 0n, 68n, dst, a, b, imm);
}

// local
function xaSimdZtern(acc: unknown, dst: unknown, a: unknown, b: unknown, imm: unknown): unknown {
  return xaSimdZ3(acc, 3n, 1n, 37n, dst, a, b, imm);
}

// local
function xaSimdZslldq(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, 2n, 1n, 1n, 0n, dst, 115n, 7n, src, imm);
}

// local
function xaSimdZsrldq(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, 2n, 1n, 1n, 0n, dst, 115n, 3n, src, imm);
}

// local
function xaSimdXxor(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, 0n, 1n, 1n, 0n, a, 239n, dst, b, -1n);
}

// local
function xaSimdZaesenc(acc: unknown, dst: unknown, a: unknown, b: unknown, last: unknown): unknown {
  return xaSimdZ3(acc, 2n, 0n, (al_truthy(last) ? 221n : 220n), dst, a, b, -1n);
}

// local
function xaSimdP5Unpckl(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, 2n, 1n, 1n, 1n, a, 108n, dst, b, -1n);
}

// local
function xaSimdP5Unpckh(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, 2n, 1n, 1n, 1n, a, 109n, dst, b, -1n);
}

// local
function xaSimdP5Mulq(acc: unknown, ll: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 1n, 1n, a, 244n, dst, b, -1n);
}

// local
function xaSimdP5Addq(acc: unknown, ll: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 1n, 1n, a, 212n, dst, b, -1n);
}

// local
function xaSimdP5Andq(acc: unknown, ll: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 1n, 1n, a, 219n, dst, b, -1n);
}

// local
function xaSimdP5Orq(acc: unknown, ll: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 1n, 1n, a, 235n, dst, b, -1n);
}

// local
function xaSimdP5Srlq(acc: unknown, ll: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 1n, 1n, dst, 115n, 2n, src, imm);
}

// local
function xaSimdP5Sllq(acc: unknown, ll: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 1n, 1n, dst, 115n, 6n, src, imm);
}

// local
function xaSimdXld64(acc: unknown, x: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 0n, 2n, 1n, 1n, 0n, 111n, x, base, disp, 16n, -1n);
}

// local
function xaSimdXst64(acc: unknown, base: unknown, disp: unknown, x: unknown): unknown {
  return xaSimdEvm(acc, 0n, 2n, 1n, 1n, 0n, 127n, x, base, disp, 16n, -1n);
}

/** YMM/XMM EVEX helpers (for 4-word AVX-512VL SHA-512 and 25-lane AVX-512VL Keccak-f[1600]). */
// local
function xaSimdXldq(acc: unknown, x: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 0n, 2n, 1n, 1n, 0n, 126n, x, base, disp, 8n, -1n);
}

// local
function xaSimdXstq(acc: unknown, base: unknown, disp: unknown, x: unknown): unknown {
  return xaSimdEvm(acc, 0n, 1n, 1n, 1n, 0n, 214n, x, base, disp, 8n, -1n);
}

// local
function xaSimdXmov64(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdEv(acc, 0n, 1n, 1n, 1n, 0n, 111n, dst, src, -1n);
}

// local
function xaSimdXxorq(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, 0n, 1n, 1n, 1n, a, 239n, dst, b, -1n);
}

// local
function xaSimdXprolq(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, 0n, 1n, 1n, 1n, dst, 114n, 1n, src, imm);
}

// local
function xaSimdYld64(acc: unknown, y: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 1n, 2n, 1n, 1n, 0n, 111n, y, base, disp, 32n, -1n);
}

// local
function xaSimdYst64(acc: unknown, base: unknown, disp: unknown, y: unknown): unknown {
  return xaSimdEvm(acc, 1n, 2n, 1n, 1n, 0n, 127n, y, base, disp, 32n, -1n);
}

// local
function xaSimdYpshufb(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, 1n, 1n, 2n, 0n, a, 0n, dst, b, -1n);
}

// local
function xaSimdYpaddq(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, 1n, 1n, 1n, 1n, a, 212n, dst, b, -1n);
}

// local
function xaSimdYpaddqm(acc: unknown, dst: unknown, a: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 1n, 1n, 1n, 1n, a, 212n, dst, base, disp, 32n, -1n);
}

// local
function xaSimdXpaddq(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEv(acc, 0n, 1n, 1n, 1n, a, 212n, dst, b, -1n);
}

// local
function xaSimdYprorq(acc: unknown, ll: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 1n, 1n, dst, 114n, 0n, src, imm);
}

// local
function xaSimdYsrlq(acc: unknown, ll: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 1n, 1n, dst, 115n, 2n, src, imm);
}

// local
function xaSimdYtern(acc: unknown, ll: unknown, dst: unknown, a: unknown, b: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, ll, 1n, 3n, 1n, a, 37n, dst, b, imm);
}

// local
function xaSimdYalignq(acc: unknown, dst: unknown, a: unknown, b: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, 1n, 1n, 3n, 1n, a, 3n, dst, b, imm);
}

// local
function xaSimdYext128(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, 1n, 1n, 3n, 1n, 0n, 57n, src, dst, imm);
}

// local
function xaSimdYext32x4(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, 1n, 1n, 3n, 0n, 0n, 57n, src, dst, imm);
}

// local
function xaSimdYins128(acc: unknown, dst: unknown, a: unknown, b: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, 1n, 1n, 3n, 1n, a, 56n, dst, b, imm);
}

/** Legacy SSE AES-NI / PCLMULQDQ / BMI1 / BMI2 helpers. */
// local
function xaSimdSse2(acc: unknown, opc2: unknown, dst: unknown, src: unknown): unknown {
  const rx = xaSimdRex(dst, src);
  return xaSimdEmit(acc, append(((rx === 64n) ? [102n, 15n] : [102n, rx, 15n]), [opc2, xaSimdModrm(dst, src)]));
}

// local
function xaSimdSse38(acc: unknown, opc3: unknown, dst: unknown, src: unknown): unknown {
  const rx = xaSimdRex(dst, src);
  return xaSimdEmit(acc, append(((rx === 64n) ? [102n, 15n, 56n] : [102n, rx, 15n, 56n]), [opc3, xaSimdModrm(dst, src)]));
}

// local
function xaSimdSse3a(acc: unknown, opc3: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  const rx = xaSimdRex(dst, src);
  return xaSimdEmit(acc, append(((rx === 64n) ? [102n, 15n, 58n] : [102n, rx, 15n, 58n]), [opc3, xaSimdModrm(dst, src), imm]));
}

// local
function xaSimdAesenc(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdSse38(acc, 220n, dst, src);
}

// local
function xaSimdAesenclast(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdSse38(acc, 221n, dst, src);
}

// local
function xaSimdAesimc(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdSse38(acc, 219n, dst, src);
}

// local
function xaSimdAesdec(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdSse38(acc, 222n, dst, src);
}

// local
function xaSimdAesdeclast(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdSse38(acc, 223n, dst, src);
}

// local
function xaSimdAeskeygen(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdSse3a(acc, 223n, dst, src, imm);
}

// local
function xaSimdPclmul(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdSse3a(acc, 68n, dst, src, imm);
}

// local
function xaSimdPslldq(acc: unknown, dst: unknown, imm: unknown): unknown {
  const rx = xaSimdRex(0n, dst);
  return xaSimdEmit(acc, append(((rx === 64n) ? [102n, 15n] : [102n, rx, 15n]), [115n, xaSimdModrm(7n, dst), imm]));
}

// local
function xaSimdPand(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdSse2(acc, 219n, dst, src);
}

// local
function xaSimdPor(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdSse2(acc, 235n, dst, src);
}

// local
function xaSimdPunpcklqdq(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdSse2(acc, 108n, dst, src);
}

// local
function xaSimdPaddd(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdSse2(acc, 254n, dst, src);
}

// local
function xaSimdRorx(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEmit(acc, [
    196n,
    (((dst >= 8n) ? 0n : 128n) + 64n + ((src >= 8n) ? 0n : 32n) + 3n),
    251n,
    240n,
    xaSimdModrm(dst, src),
    imm
  ]);
}

// local
function xaSimdAndn(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdEmit(acc, [
    196n,
    (((dst >= 8n) ? 0n : 128n) + 64n + ((b >= 8n) ? 0n : 32n) + 2n),
    (128n + ((15n - a) * 8n)),
    242n,
    xaSimdModrm(dst, b)
  ]);
}

// local
function xaSimdMulx(acc: unknown, hi: unknown, lo: unknown, src: unknown): unknown {
  return xaSimdEmit(acc, [
    196n,
    (((hi >= 8n) ? 0n : 128n) + 64n + ((src >= 8n) ? 0n : 32n) + 2n),
    (128n + ((15n - lo) * 8n) + 3n),
    246n,
    xaSimdModrm(hi, src)
  ]);
}

// local
function xaSimdMulxM(acc: unknown, hi: unknown, lo: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEmit(acc, cons(
    196n,
    cons(
      (((hi >= 8n) ? 0n : 128n) + 64n + ((base >= 8n) ? 0n : 32n) + 2n),
      cons((128n + ((15n - lo) * 8n) + 3n), cons(246n, xaSimdMemop(hi, base, disp)))
    )
  ));
}

// local
function xaSimdVzeroall(acc: unknown): unknown {
  return xaSimdEmit(acc, [197n, 252n, 119n]);
}

// local
function xaSimdVzeroupper(acc: unknown): unknown {
  return xaSimdEmit(acc, [197n, 248n, 119n]);
}

// local
function xaSimdZeroHiZmms(acc: unknown, i: unknown, end: unknown): unknown {
  if ((i > end)) {
    return acc;
  } else {
    return xaSimdZeroHiZmms(xaSimdZxor(acc, i, i, i), (i + 1n), end);
  }
}

// local
function xaSimdWipe64(acc: unknown, off: unknown, n: unknown): unknown {
  if ((n === 0n)) {
    return acc;
  } else {
    return xaSimdWipe64(xaSimdZst(acc, 4n, off, 0n), (off + 64n), (n - 1n));
  }
}

// local
function xaSimdWipe16(acc: unknown, off: unknown, n: unknown): unknown {
  if ((n === 0n)) {
    return acc;
  } else {
    return xaSimdWipe16(xaAsm(acc, movdquMx(4n, off, 1n)), (off + 16n), (n - 1n));
  }
}

// local
function xaSimdZeroXmms(acc: unknown, i: unknown): unknown {
  if ((i > 15n)) {
    return acc;
  } else {
    return xaSimdZeroXmms(xaAsm(acc, pxorXx(i, i)), (i + 1n));
  }
}

/** Accumulate 5-term Poly1305 dot product into `dst` (clobbers 29). */
// local
function xaSimdP5Dot(acc: unknown, ll: unknown, dst: unknown, b0: unknown, b1: unknown, b2: unknown, b3: unknown, b4: unknown): unknown {
  const a0 = xaSimdP5Mulq(acc, ll, dst, 0n, b0);
  const a1 = xaSimdP5Addq(xaSimdP5Mulq(a0, ll, 29n, 1n, b1), ll, dst, dst, 29n);
  const a2 = xaSimdP5Addq(xaSimdP5Mulq(a1, ll, 29n, 2n, b2), ll, dst, dst, 29n);
  const a3 = xaSimdP5Addq(xaSimdP5Mulq(a2, ll, 29n, 3n, b3), ll, dst, dst, 29n);
  return xaSimdP5Addq(xaSimdP5Mulq(a3, ll, 29n, 4n, b4), ll, dst, dst, 29n);
}

/**
 * Multiply 5-limb radix-2^26 H (regs 0..4) by R (regs 5..9) and S=5*R[1..4] (regs 10..13), mask 0x3FFFFFF in 14.
 * Works identically at ll=0 (scalar XMM r^k setup) and ll=2 (8-way ZMM bulk). Clobbers 24..29.
 */
// local
function xaSimdP5Mul(acc: unknown, ll: unknown): unknown {
  const a0 = xaSimdP5Dot(acc, ll, 24n, 5n, 13n, 12n, 11n, 10n);
  const a1 = xaSimdP5Dot(a0, ll, 25n, 6n, 5n, 13n, 12n, 11n);
  const a2 = xaSimdP5Dot(a1, ll, 26n, 7n, 6n, 5n, 13n, 12n);
  const a3 = xaSimdP5Dot(a2, ll, 27n, 8n, 7n, 6n, 5n, 13n);
  const a4 = xaSimdP5Dot(a3, ll, 28n, 9n, 8n, 7n, 6n, 5n);
  const a5 = xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a4, ll, 29n, 24n, 26n), ll, 0n, 24n, 14n), ll, 25n, 25n, 29n);
  const a6 = xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a5, ll, 29n, 25n, 26n), ll, 1n, 25n, 14n), ll, 26n, 26n, 29n);
  const a7 = xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a6, ll, 29n, 26n, 26n), ll, 2n, 26n, 14n), ll, 27n, 27n, 29n);
  const a8 = xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a7, ll, 29n, 27n, 26n), ll, 3n, 27n, 14n), ll, 28n, 28n, 29n);
  const a9 = xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a8, ll, 29n, 28n, 26n), ll, 4n, 28n, 14n), ll, 0n, 0n, 29n);
  const a10 = xaSimdP5Addq(xaSimdP5Sllq(a9, ll, 29n, 29n, 2n), ll, 0n, 0n, 29n);
  return xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a10, ll, 29n, 0n, 26n), ll, 0n, 0n, 14n), ll, 1n, 1n, 29n);
}

/**
 * Unpack 8 x 16-byte ciphertext blocks at [rcx + 0..127] (advancing rcx += 128) in lane order (0,4,1,5,2,6,3,7)
 * and add them (+2^128 pad bit in zmm15) into ZMM limbs 0..4 (clobbers 24, 25, 29, 30).
 */
// local
function xaSimdP5Addchunk(acc: unknown): unknown {
  const a0 = xaSimdP5Unpckh(xaSimdP5Unpckl(xaSimdZld(xaSimdZld(acc, 24n, 1n, 0n), 25n, 1n, 64n), 29n, 24n, 25n), 30n, 24n, 25n);
  const a1 = xaSimdP5Addq(xaSimdP5Andq(a0, 2n, 24n, 29n, 14n), 2n, 0n, 0n, 24n);
  const a2 = xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a1, 2n, 24n, 29n, 26n), 2n, 24n, 24n, 14n), 2n, 1n, 1n, 24n);
  const a3 = xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Orq(xaSimdP5Sllq(xaSimdP5Srlq(a2, 2n, 24n, 29n, 52n), 2n, 25n, 30n, 12n), 2n, 24n, 24n, 25n), 2n, 24n, 24n, 14n), 2n, 2n, 2n, 24n);
  const a4 = xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a3, 2n, 24n, 30n, 14n), 2n, 24n, 24n, 14n), 2n, 3n, 3n, 24n);
  const a5 = xaSimdP5Addq(xaSimdP5Orq(xaSimdP5Srlq(a4, 2n, 24n, 30n, 40n), 2n, 24n, 24n, 15n), 2n, 4n, 4n, 24n);
  return xaAsm(a5, addRi(1n, 128n));
}

/** Store low 64 bits of xmm(li) (li=0..4) into lane `ln` of R_comb ([rsp+1536+64*li+8*ln]) and 5x into S_comb (li>=1). */
// local
function xaSimdP5Stlane(acc: unknown, li: unknown, ln: unknown): unknown {
  if ((li > 4n)) {
    return acc;
  } else {
    const a0 = xaAsm(
      xaSimdXst64(acc, 4n, 2720n, li),
      movRm(0n, 4n, 2720n),
      movMr(4n, (1536n + (64n * li) + (8n * ln)), 0n)
    );
    const a1 = (
      (li > 0n)
        ? xaAsm(
          a0,
          movRr(8n, 0n),
          shlRi(8n, 2n),
          addRr(8n, 0n),
          movMr(4n, (1856n + (64n * (li - 1n)) + (8n * ln)), 8n)
        )
        : a0
    );
    return xaSimdP5Stlane(a1, (li + 1n), ln);
  }
}

/** Precompute r^1..r^8 into R_comb/S_comb (lanes 7,5,3,1,6,4,2,0 for k=1..8) and broadcast r^8 into R8/S8. */
// local
function xaSimdP5Pows(acc: unknown, lanes: unknown): unknown {
  const ln = head(lanes);
  const a0 = xaSimdP5Stlane(acc, 0n, ln);
  if ((tail(lanes) === null)) {
    const b0 = xaSimdP5BcastR8(a0, 0n);
    const b1 = xaSimdP5BcastS8(b0, 1n);
    return b1;
  } else {
    return xaSimdP5Pows(xaSimdP5Mul(a0, 0n), tail(lanes));
  }
}

// local
function xaSimdP5BcastR8(acc: unknown, li: unknown): unknown {
  if ((li > 4n)) {
    return acc;
  } else {
    const a0 = xaAsm(xaSimdXst64(acc, 4n, 2720n, li), movRm(0n, 4n, 2720n), movMr(4n, 2728n, 0n));
    const a1 = xaSimdZst(xaSimdZbcast(a0, 24n, 4n, 2720n), 4n, (2112n + (64n * li)), 24n);
    return xaSimdP5BcastR8(a1, (li + 1n));
  }
}

// local
function xaSimdP5BcastS8(acc: unknown, li: unknown): unknown {
  if ((li > 4n)) {
    return acc;
  } else {
    const a0 = xaAsm(
      xaSimdXst64(acc, 4n, 2720n, li),
      movRm(0n, 4n, 2720n),
      movRr(8n, 0n),
      shlRi(8n, 2n),
      addRr(8n, 0n),
      movMr(4n, 2720n, 8n),
      movMr(4n, 2728n, 8n)
    );
    const a1 = xaSimdZst(xaSimdZbcast(a0, 24n, 4n, 2720n), 4n, (2432n + (64n * (li - 1n))), 24n);
    return xaSimdP5BcastS8(a1, (li + 1n));
  }
}

/** Initialize 8-way Poly1305 tables (R_comb, S_comb, R8, S8) + constants M26/PAD24, unpack scalar h_aad into H lane 0. */
// local
function xaSimdP5Init(acc: unknown): unknown {
  const a0 = xaSimdXld64(xaAsm(
    acc,
    movRi(10n, 67108863n),
    movRr(0n, 11n),
    andRr(0n, 10n),
    movMr(4n, 1168n, 0n),
    movRr(0n, 11n),
    shrRi(0n, 26n),
    andRr(0n, 10n),
    movMr(4n, 1176n, 0n),
    movRm(8n, 4n, 1064n),
    movRr(0n, 11n),
    shrRi(0n, 52n),
    movRr(9n, 8n),
    shlRi(9n, 12n),
    orRr(0n, 9n),
    andRr(0n, 10n),
    movMr(4n, 1184n, 0n),
    movRr(0n, 8n),
    shrRi(0n, 14n),
    andRr(0n, 10n),
    movMr(4n, 1192n, 0n),
    movRr(0n, 8n),
    shrRi(0n, 40n),
    movMr(4n, 1200n, 0n),
    movMr(4n, 2688n, 10n),
    movMr(4n, 2696n, 10n),
    movRi(0n, 16777216n),
    movMr(4n, 2704n, 0n),
    movMr(4n, 2712n, 0n)
  ), 14n, 4n, 2688n);
  const a1 = xaSimdP5LdR1(a0, 0n);
  const a2 = xaSimdP5Pows(a1, [7n, 5n, 3n, 1n, 6n, 4n, 2n, 0n]);
  const a3 = xaSimdWipe64(xaSimdZxor(a2, 0n, 0n, 0n), 1216n, 5n);
  const a4 = xaAsm(
    a3,
    movRi(10n, 67108863n),
    movRr(0n, 14n),
    andRr(0n, 10n),
    movMr(4n, 1216n, 0n),
    movRr(0n, 14n),
    shrRi(0n, 26n),
    andRr(0n, 10n),
    movMr(4n, 1280n, 0n),
    movRr(0n, 14n),
    shrRi(0n, 52n),
    movRr(9n, 3n),
    shlRi(9n, 12n),
    orRr(0n, 9n),
    andRr(0n, 10n),
    movMr(4n, 1344n, 0n),
    movRr(0n, 3n),
    shrRi(0n, 14n),
    andRr(0n, 10n),
    movMr(4n, 1408n, 0n),
    movRr(0n, 3n),
    shrRi(0n, 40n),
    movRr(9n, 5n),
    shlRi(9n, 24n),
    orRr(0n, 9n),
    movMr(4n, 1472n, 0n)
  );
  return a4;
}

// local
function xaSimdP5LdR1(acc: unknown, li: unknown): unknown {
  if ((li > 4n)) {
    return acc;
  } else {
    const a0 = xaSimdXld64(xaSimdXld64(xaAsm(
      acc,
      movRm(0n, 4n, (1168n + (8n * li))),
      movMr(4n, 2720n, 0n),
      xorRr(8n, 8n),
      movMr(4n, 2728n, 8n)
    ), li, 4n, 2720n), (li + 5n), 4n, 2720n);
    const a1 = (
      (li > 0n)
        ? xaSimdP5Addq(xaSimdP5Sllq(a0, 0n, (li + 9n), li, 2n), 0n, (li + 9n), (li + 9n), li)
        : a0
    );
    return xaSimdP5LdR1(a1, (li + 1n));
  }
}

/** Load ZMM Poly1305 state (H in 0..4, R in 5..9, S in 10..13, M26 in 14, PAD24 in 15) from stack offsets `roff`/`soff`. */
// local
function xaSimdP5LoadState(acc: unknown, roff: unknown, soff: unknown): unknown {
  const a0 = xaSimdZld(xaSimdZld(xaSimdZld(xaSimdZld(xaSimdZld(acc, 0n, 4n, 1216n), 1n, 4n, 1280n), 2n, 4n, 1344n), 3n, 4n, 1408n), 4n, 4n, 1472n);
  const a1 = xaSimdZld(xaSimdZld(xaSimdZld(xaSimdZld(xaSimdZld(a0, 5n, 4n, roff), 6n, 4n, (roff + 64n)), 7n, 4n, (roff + 128n)), 8n, 4n, (roff + 192n)), 9n, 4n, (roff + 256n));
  const a2 = xaSimdZld(xaSimdZld(xaSimdZld(xaSimdZld(a1, 10n, 4n, soff), 11n, 4n, (soff + 64n)), 12n, 4n, (soff + 128n)), 13n, 4n, (soff + 192n));
  return xaSimdZbcast(xaSimdZbcast(a2, 14n, 4n, 2688n), 15n, 4n, 2704n);
}

// local
function xaSimdP5StoreH(acc: unknown): unknown {
  return xaSimdZst(xaSimdZst(xaSimdZst(xaSimdZst(xaSimdZst(acc, 4n, 1216n, 0n), 4n, 1280n, 1n), 4n, 1344n, 2n), 4n, 1408n, 3n), 4n, 1472n, 4n);
}

/** Run `cnt` iterations of `H = mul5(H, R8) + chunk` (each chunk = 128 B). */
// local
function xaSimdP5Steps(acc: unknown, cnt: unknown): unknown {
  if ((cnt === 0n)) {
    return acc;
  } else {
    return xaSimdP5Steps(xaSimdP5Addchunk(xaSimdP5Mul(acc, 2n)), (cnt - 1n));
  }
}

/** Horizontally sum all 8 qwords of zmm(li) (li=0..4) and store low 64 bits to [rsp + 1168 + 8*li] (uses 24). */
// local
function xaSimdP5Hsum(acc: unknown, li: unknown): unknown {
  if ((li > 4n)) {
    return acc;
  } else {
    const a0 = xaSimdP5Addq(xaSimdZshuf64(acc, 24n, li, li, 238n), 2n, li, li, 24n);
    const a1 = xaSimdP5Addq(xaSimdZshuf64(a0, 24n, li, li, 85n), 2n, li, li, 24n);
    const a2 = xaSimdP5Addq(xaSimdZpshufd(a1, 24n, li, 78n), 2n, li, li, 24n);
    const a3 = xaAsm(xaSimdXst64(a2, 4n, 2720n, li), movRm(0n, 4n, 2720n), movMr(4n, (1168n + (8n * li)), 0n));
    return xaSimdP5Hsum(a3, (li + 1n));
  }
}

/** Finalize 8-way ZMM Poly1305: multiply H by R_comb, horizontal sum, carry-propagate 5 limbs -> scalar (r14, rbx=3, rbp=5). */
// local
function xaSimdP5Finish(acc: unknown): unknown {
  const a0 = xaSimdP5Hsum(xaSimdP5Mul(xaSimdP5LoadState(acc, 1536n, 1856n), 2n), 0n);
  return xaAsm(
    a0,
    movRm(8n, 4n, 1168n),
    movRm(9n, 4n, 1176n),
    movRm(10n, 4n, 1184n),
    movRm(2n, 4n, 1192n),
    movRm(0n, 4n, 1200n),
    movRi(14n, 67108863n),
    movRr(3n, 8n),
    shrRi(3n, 26n),
    andRr(8n, 14n),
    addRr(9n, 3n),
    movRr(3n, 9n),
    shrRi(3n, 26n),
    andRr(9n, 14n),
    addRr(10n, 3n),
    movRr(3n, 10n),
    shrRi(3n, 26n),
    andRr(10n, 14n),
    addRr(2n, 3n),
    movRr(3n, 2n),
    shrRi(3n, 26n),
    andRr(2n, 14n),
    addRr(0n, 3n),
    movRr(3n, 0n),
    shrRi(3n, 26n),
    andRr(0n, 14n),
    addRr(8n, 3n),
    shlRi(3n, 2n),
    addRr(8n, 3n),
    movRr(3n, 8n),
    shrRi(3n, 26n),
    andRr(8n, 14n),
    addRr(9n, 3n),
    movRr(3n, 9n),
    shrRi(3n, 26n),
    andRr(9n, 14n),
    addRr(10n, 3n),
    movRr(3n, 10n),
    shrRi(3n, 26n),
    andRr(10n, 14n),
    addRr(2n, 3n),
    movRr(3n, 2n),
    shrRi(3n, 26n),
    andRr(2n, 14n),
    addRr(0n, 3n),
    movRr(14n, 9n),
    shlRi(14n, 26n),
    orRr(14n, 8n),
    movRr(3n, 10n),
    shlRi(3n, 52n),
    orRr(14n, 3n),
    movRr(3n, 10n),
    shrRi(3n, 12n),
    shlRi(2n, 14n),
    orRr(3n, 2n),
    movRr(5n, 0n),
    shlRi(5n, 40n),
    orRr(3n, 5n),
    movRr(5n, 0n),
    shrRi(5n, 24n)
  );
}

// local
function xaSimdPolyBlk(acc: unknown, base: unknown, disp: unknown): unknown {
  const a0 = xaSimdAdcRi8(xaSimdAdcqM(xaSimdAddqM(acc, 14n, base, disp), 3n, base, (disp + 8n)), 5n, 1n);
  const a1 = xaSimdMulxM(xaSimdMulx(xaAsm(a0, movRr(2n, 14n)), 8n, 14n, 11n), 10n, 9n, 4n, 1064n);
  const a2 = xaSimdMulxM(xaAsm(a1, movRr(2n, 3n)), 3n, 0n, 4n, 1072n);
  const a3 = xaAsm(
    xaSimdMulx(xaAsm(a2, addRr(14n, 0n), adcRr(8n, 3n)), 3n, 0n, 11n),
    addRr(9n, 0n),
    adcRr(10n, 3n)
  );
  const a4 = xaSimdAdcRi8(xaAsm(xaSimdImulqM(xaAsm(a3, movRr(3n, 5n)), 3n, 4n, 1072n), addRr(9n, 3n), movRr(3n, 8n)), 10n, 0n);
  return xaSimdAdcRi8(xaSimdAdcRi8(xaAsm(
    a4,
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

// local
function xaSimdPolyBuf(acc: unknown, p: unknown): unknown {
  const a0 = xaAsm(acc, label((p + "_16")), cmpRi(6n, 16n), jcc("b", (p + "_rem")));
  const a1 = xaAsm(
    xaSimdPolyBlk(a0, 1n, 0n),
    addRi(1n, 16n),
    subRi(6n, 16n),
    jmp((p + "_16")),
    label((p + "_rem")),
    cmpRi(6n, 0n),
    jcc("e", (p + "_done")),
    xorRr(0n, 0n)
  );
  const a2 = xaAsm(
    xaSimdStq(xaSimdStq(a1, 4n, 1024n, 0n), 4n, 1032n, 0n),
    xorRr(7n, 7n),
    label((p + "_cp")),
    movzxRm8(0n, 1n, 0n),
    movRr(8n, 4n),
    addRi(8n, 1024n),
    addRr(8n, 7n),
    movMr8(8n, 0n, 0n),
    addRi(1n, 1n),
    addRi(7n, 1n),
    cmpRr(7n, 6n),
    jcc("b", (p + "_cp"))
  );
  return xaAsm(xaSimdPolyBlk(a2, 4n, 1024n), label((p + "_done")));
}

// local
function xaSimdCc16Ad(acc: unknown, rot: unknown): unknown {
  const a0 = xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(acc, 0n, 0n, 1n), 4n, 4n, 5n), 8n, 8n, 9n), 12n, 12n, 13n);
  const a1 = xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(a0, 3n, 3n, 0n), 7n, 7n, 4n), 11n, 11n, 8n), 15n, 15n, 12n);
  return xaSimdZprold(xaSimdZprold(xaSimdZprold(xaSimdZprold(a1, 3n, 3n, rot), 7n, 7n, rot), 11n, 11n, rot), 15n, 15n, rot);
}

// local
function xaSimdCc16Cb(acc: unknown, rot: unknown): unknown {
  const a0 = xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(acc, 2n, 2n, 3n), 6n, 6n, 7n), 10n, 10n, 11n), 14n, 14n, 15n);
  const a1 = xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(a0, 1n, 1n, 2n), 5n, 5n, 6n), 9n, 9n, 10n), 13n, 13n, 14n);
  return xaSimdZprold(xaSimdZprold(xaSimdZprold(xaSimdZprold(a1, 1n, 1n, rot), 5n, 5n, rot), 9n, 9n, rot), 13n, 13n, rot);
}

// local
function xaSimdCc16Shuf(acc: unknown, ib: unknown, ic: unknown, id: unknown): unknown {
  const a0 = xaSimdZpshufd(xaSimdZpshufd(xaSimdZpshufd(xaSimdZpshufd(acc, 1n, 1n, ib), 5n, 5n, ib), 9n, 9n, ib), 13n, 13n, ib);
  const a1 = xaSimdZpshufd(xaSimdZpshufd(xaSimdZpshufd(xaSimdZpshufd(a0, 2n, 2n, ic), 6n, 6n, ic), 10n, 10n, ic), 14n, 14n, ic);
  return xaSimdZpshufd(xaSimdZpshufd(xaSimdZpshufd(xaSimdZpshufd(a1, 3n, 3n, id), 7n, 7n, id), 11n, 11n, id), 15n, 15n, id);
}

/** Pure 16-block ZMM ChaCha20 double round (full 4-IPC vector speed, zero scalar stalls). */
// local
function xaSimdCc16Dround(acc: unknown): unknown {
  const a0 = xaSimdCc16Cb(xaSimdCc16Ad(acc, 16n), 12n);
  const a1 = xaSimdCc16Cb(xaSimdCc16Ad(a0, 8n), 7n);
  const a2 = xaSimdCc16Cb(xaSimdCc16Ad(xaSimdCc16Shuf(a1, 57n, 78n, 147n), 16n), 12n);
  const a3 = xaSimdCc16Cb(xaSimdCc16Ad(a2, 8n), 7n);
  return xaSimdCc16Shuf(a3, 147n, 78n, 57n);
}

/** Feed-forward + 4x4 128-bit transpose of group `g` (4 blocks = 256 B) using zmm24..27; XOR into [rdi] or store tail. */
// local
function xaSimdCc16Out(acc: unknown, g: unknown, ks: unknown): unknown {
  const a = (4n * g);
  const b = (a + 1n);
  const c = (a + 2n);
  const d = (a + 3n);
  const off = (256n * g);
  const a0 = xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(acc, a, a, 16n), b, b, 17n), c, c, 18n), d, d, (19n + g));
  const a1 = xaSimdZshuf64(xaSimdZshuf64(xaSimdZshuf64(xaSimdZshuf64(a0, 24n, a, b, 68n), 25n, a, b, 238n), 26n, c, d, 68n), 27n, c, d, 238n);
  const a2 = xaSimdZshuf64(xaSimdZshuf64(xaSimdZshuf64(xaSimdZshuf64(a1, a, 24n, 26n, 136n), b, 24n, 26n, 221n), c, 25n, 27n, 136n), d, 25n, 27n, 221n);
  if (al_truthy(ks)) {
    return xaSimdZst(xaSimdZst(xaSimdZst(xaSimdZst(a2, 4n, off, a), 4n, (off + 64n), b), 4n, (off + 128n), c), 4n, (off + 192n), d);
  } else {
    const x0 = xaSimdZst(xaSimdZxorm(a2, a, a, 6n, off), 7n, off, a);
    const x1 = xaSimdZst(xaSimdZxorm(x0, b, b, 6n, (off + 64n)), 7n, (off + 64n), b);
    const x2 = xaSimdZst(xaSimdZxorm(x1, c, c, 6n, (off + 128n)), 7n, (off + 128n), c);
    return xaSimdZst(xaSimdZxorm(x2, d, d, 6n, (off + 192n)), 7n, (off + 192n), d);
  }
}

/** Load 16 blocks from zmm16..22, run 10 double rounds, output, step zmm19..22 += zmm23. */
// local
function xaSimdCc16Batch(acc: unknown, p: unknown, ks: unknown): unknown {
  const a4 = xaSimdCc16Dround(xaAsm(xaSimdStq(xaAsm(xaSimdCc16Ld(acc), movRi(0n, 10n)), 4n, 1088n, 0n), label((p + "_r"))));
  const a5 = xaSimdStq(xaAsm(xaSimdLdq(a4, 0n, 4n, 1088n), subRi(0n, 1n)), 4n, 1088n, 0n);
  return xaSimdCc16Fin(xaAsm(a5, jcc("ne", (p + "_r"))), ks);
}

/** Load the 16 horizontal blocks zmm0..15 from rows zmm16..22 (zmm27 = 0). */
// local
function xaSimdCc16Ld(acc: unknown): unknown {
  const a0 = xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(acc, 27n, 27n, 27n), 0n, 16n, 27n), 1n, 17n, 27n), 2n, 18n, 27n), 3n, 19n, 27n);
  const a1 = xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(a0, 4n, 16n, 27n), 5n, 17n, 27n), 6n, 18n, 27n), 7n, 20n, 27n);
  const a2 = xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(a1, 8n, 16n, 27n), 9n, 17n, 27n), 10n, 18n, 27n), 11n, 21n, 27n);
  return xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(a2, 12n, 16n, 27n), 13n, 17n, 27n), 14n, 18n, 27n), 15n, 22n, 27n);
}

/** Output the 16 blocks (per `ks`) and step the row-3 counters zmm19..22 by 16. */
// local
function xaSimdCc16Fin(acc: unknown, ks: unknown): unknown {
  const a8 = xaSimdCc16Out(xaSimdCc16Out(xaSimdCc16Out(xaSimdCc16Out(acc, 0n, ks), 1n, ks), 2n, ks), 3n, ks);
  return xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(a8, 19n, 19n, 23n), 20n, 20n, 23n), 21n, 21n, 23n), 22n, 22n, 23n);
}

/**
 * Horizontal 16-block batch (label prefix `p`) stitched 1:1 with the GPR block-0 double rounds (block 0 at
 * [rsp + 1104..1135]), then the output per `ks` (XOR [rsi] -> [rdi] from the reloaded ctx pointers when nil).
 */
// local
function xaSimdCc16BatchG1(acc: unknown, p: unknown, ks: unknown): unknown {
  const a0 = xaAsm(xaSimdG1Init(xaSimdCc16Ld(acc), 1056n, 1104n), label((p + "_r")));
  const a1 = xaSimdMerge2(a0, reverse(xaSimdG1Dround(null, 1104n)), reverse(xaSimdCc16Dround(null)));
  const a2 = xaSimdG1Fin(xaAsm(xaSimdGm(a1, [131n], 5n, 4n, 1152n, [1n]), jcc("ne", (p + "_r"))), 1056n, 1104n);
  return xaSimdCc16Fin((al_truthy(ks) ? a2 : xaAsm(a2, movRm(6n, 7n, 32n), movRm(7n, 7n, 48n))), ks);
}

/**
 * Poly1305 key from block 0 at [rsp + 1104], then the AAD pass (label prefix `p`) with rsi/rdi saved around it and
 * rcx back at the ciphertext base (H_aad left in r14/rbx/rbp).
 */
// local
function xaSimdCc16OtkAad(acc: unknown, p: unknown): unknown {
  const a1 = xaAsm(
    xaSimdStq(xaSimdStq(xaSimdCc16Otk(acc, 4n, 1104n), 4n, 1104n, 6n), 4n, 1112n, 7n),
    movRm(0n, 4n, 1056n),
    movRm(1n, 0n, 16n),
    movRm(6n, 0n, 24n)
  );
  return xaAsm(xaSimdPolyBuf(a1, p), movRm(6n, 4n, 1104n), movRm(7n, 4n, 1112n), movRm(1n, 4n, 1096n));
}

/**
 * One ChaCha20 step `x += y; z ^= x; z <<<= n` for each quarter round (a b c d GPRs) in `qs`, with x, y, z the words at
 * positions i, j, k (64-bit add/xor; the 32-bit rotate zero-extends, so only the low 32 bits of a word matter).
 */
// local
function xaSimdG1Step(acc: unknown, qs: unknown, i: unknown, j: unknown, k: unknown, n: unknown): unknown {
  if ((qs === null)) {
    return acc;
  } else {
    const x = nth(i, head(qs));
    const y = nth(j, head(qs));
    const z = nth(k, head(qs));
    return xaSimdG1Step(xaAsm(acc, addRr(x, y), xorRr(z, x), rorRi32(z, (32n - n))), tail(qs), i, j, k, n);
  }
}

/** The 4 steps of the quarter rounds `qs`, interleaved step by step. */
// local
function xaSimdG1Qr(acc: unknown, qs: unknown): unknown {
  return xaSimdG1Step(xaSimdG1Step(xaSimdG1Step(xaSimdG1Step(acc, qs, 0n, 1n, 3n, 16n), qs, 2n, 3n, 1n, 12n), qs, 0n, 1n, 3n, 8n), qs, 2n, 3n, 1n, 7n);
}

/**
 * GPR ChaCha20 block 0 of (key = [[ctx]] 32 B, nonce = [[ctx + 8]] 12 B), ctx at [rsp + cslot]: x0..x9 and x12..x15
 * are pinned to the 14 GPRs below and x10/x11 share r11, swapping through [rsp + off + 32/40], so 4 independent
 * quarter-round chains run with 1-cycle rotates (a 1-block SIMD layout is latency-bound behind its row shuffles).
 * Prologue: saves r12, r13, r15 at [rsp + off + 56..79], round counter 10 at [rsp + off + 48], loads the state.
 */
// local
function xaSimdG1Init(acc: unknown, cslot: unknown, off: unknown): unknown {
  return xaAsm(
    acc,
    movMr(4n, (off + 56n), 12n),
    movMr(4n, (off + 64n), 13n),
    movMr(4n, (off + 72n), 15n),
    movRi(0n, 10n),
    movMr(4n, (off + 48n), 0n),
    movRm(12n, 4n, cslot),
    movRm(13n, 12n, 8n),
    movRm(12n, 12n, 0n),
    movRm32(5n, 12n, 0n),
    movRm32(6n, 12n, 4n),
    movRm32(7n, 12n, 8n),
    movRm32(8n, 12n, 12n),
    movRm32(9n, 12n, 16n),
    movRm32(10n, 12n, 20n),
    movRm32(11n, 12n, 24n),
    movRm32(0n, 12n, 28n),
    movMr(4n, (off + 40n), 0n),
    movRm32(15n, 13n, 8n),
    movRm32(14n, 13n, 4n),
    movRm32(13n, 13n, 0n),
    xorRr32(12n, 12n),
    movRi(0n, 1634760805n),
    movRi(1n, 857760878n),
    movRi(2n, 2036477234n),
    movRi(3n, 1797285236n)
  );
}

/** One GPR double round (column quarter rounds, x10 -> x11 swap, diagonal quarter rounds, x11 -> x10 swap). */
// local
function xaSimdG1Dround(acc: unknown, off: unknown): unknown {
  const a1 = xaAsm(
    xaSimdG1Qr(acc, [[0n, 5n, 9n, 12n], [1n, 6n, 10n, 13n], [2n, 7n, 11n, 14n]]),
    movMr(4n, (off + 32n), 11n),
    movRm(11n, 4n, (off + 40n))
  );
  const a2 = xaSimdG1Qr(xaSimdG1Qr(a1, [[3n, 8n, 11n, 15n]]), [[1n, 7n, 11n, 12n], [2n, 8n, 9n, 13n], [3n, 5n, 10n, 14n]]);
  return xaSimdG1Qr(xaAsm(a2, movMr(4n, (off + 40n), 11n), movRm(11n, 4n, (off + 32n))), [[0n, 6n, 11n, 15n]]);
}

/**
 * Epilogue: feed-forward words 0..7 and store them (the Poly1305 one-time key r || s) at [rsp + off .. off + 31],
 * scrub the other GPRs, restore r12, r13, r15 and reload rdi = ctx.
 */
// local
function xaSimdG1Fin(acc: unknown, cslot: unknown, off: unknown): unknown {
  return xaAsm(
    acc,
    addRi(0n, 1634760805n),
    addRi(1n, 857760878n),
    addRi(2n, 2036477234n),
    addRi(3n, 1797285236n),
    movRm(9n, 4n, cslot),
    movRm(9n, 9n, 0n),
    movRm32(10n, 9n, 0n),
    addRr(5n, 10n),
    movRm32(10n, 9n, 4n),
    addRr(6n, 10n),
    movRm32(10n, 9n, 8n),
    addRr(7n, 10n),
    movRm32(10n, 9n, 12n),
    addRr(8n, 10n),
    movMr32(4n, off, 0n),
    movMr32(4n, (off + 4n), 1n),
    movMr32(4n, (off + 8n), 2n),
    movMr32(4n, (off + 12n), 3n),
    movMr32(4n, (off + 16n), 5n),
    movMr32(4n, (off + 20n), 6n),
    movMr32(4n, (off + 24n), 7n),
    movMr32(4n, (off + 28n), 8n),
    xorRr(0n, 0n),
    xorRr(1n, 1n),
    xorRr(2n, 2n),
    xorRr(3n, 3n),
    xorRr(5n, 5n),
    xorRr(6n, 6n),
    xorRr(8n, 8n),
    xorRr(9n, 9n),
    xorRr(10n, 10n),
    xorRr(11n, 11n),
    xorRr(14n, 14n),
    movRm(12n, 4n, (off + 56n)),
    movRm(13n, 4n, (off + 64n)),
    movRm(15n, 4n, (off + 72n)),
    movRm(7n, 4n, cslot)
  );
}

/** Alternate the instruction lists `r` and `v` one by one onto `acc` (stitching independent GPR and ZMM chains). */
// local
function xaSimdMerge2(acc: unknown, r: unknown, v: unknown): unknown {
  if (((r === null) && (v === null))) {
    return acc;
  } else if ((r === null)) {
    return xaSimdMerge2(cons(head(v), acc), r, tail(v));
  } else if ((v === null)) {
    return xaSimdMerge2(cons(head(r), acc), tail(r), v);
  } else {
    return xaSimdMerge2(cons(head(v), cons(head(r), acc)), tail(r), tail(v));
  }
}

/**
 * AVX2 leaf, 449..511 bytes or any open above 448 bytes (.Lcc_mb): the keystream batch (blocks 1..8 at
 * [rsp + 384..895]) stitched with the GPR block 0, whose key is taken before the keystream store overwrites
 * [rsp + 384], then the AAD and the payload (.Lcc_tgo).
 */
// local
function xaSimdCc8Mid(acc: unknown): unknown {
  const a0 = xaAsm(xaSimdG1Init(xaAeadCc8Ld(xaAsm(acc, label(".Lcc_mb"))), 912n, 384n), label(".Lcc_mb_r"));
  const a1 = xaSimdMerge2(a0, reverse(xaSimdG1Dround(null, 384n)), reverse(xaAeadCc8Dround(null, null, null)));
  const a2 = xaSimdG1Fin(xaAsm(xaSimdGm(a1, [131n], 5n, 4n, 432n, [1n]), jcc("ne", ".Lcc_mb_r")), 912n, 384n);
  return xaAsm(xaAeadCc8Aad(xaAeadCc8Fin(xaAeadCc8PolyKey(a2, 384n), true), ".Lcc_maad"), jmp(".Lcc_tgo"));
}

/** XOR 16 x 32 bytes at [rsi] with the keystream at [rsp + 384..895] into [rdi] through ymm0 (in == out safe). */
// local
function xaSimdKsYxor(acc: unknown, i: unknown): unknown {
  if ((i > 15n)) {
    return acc;
  } else {
    const o = (32n * i);
    return xaSimdKsYxor(xaAeadYst(xaAeadYpxorM(xaAeadYld(acc, 0n, 6n, o), 0n, 0n, 4n, (384n + o)), 7n, o, 0n), (i + 1n));
  }
}

/** VEX ymm ops for the 4-way Poly1305 below (VEX only: the AVX2 leaf also runs on hosts without AVX-512). */
// local
function xaSimdVyMulqm(acc: unknown, dst: unknown, a: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdVxm(acc, 1n, 1n, 1n, 0n, a, 244n, dst, base, disp, -1n);
}

// local
function xaSimdVyAnd(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdVx(acc, 1n, 1n, 1n, 0n, a, 219n, dst, b, -1n);
}

// local
function xaSimdVyOr(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdVx(acc, 1n, 1n, 1n, 0n, a, 235n, dst, b, -1n);
}

// local
function xaSimdVyOrm(acc: unknown, dst: unknown, a: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdVxm(acc, 1n, 1n, 1n, 0n, a, 235n, dst, base, disp, -1n);
}

// local
function xaSimdVySllq(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdVx(acc, 1n, 1n, 1n, 0n, dst, 115n, 6n, src, imm);
}

// local
function xaSimdVyUnpck(acc: unknown, dst: unknown, a: unknown, b: unknown, hi: unknown): unknown {
  return xaSimdVx(acc, 1n, 1n, 1n, 0n, a, (al_truthy(hi) ? 109n : 108n), dst, b, -1n);
}

// local
function xaSimdVyBlendm(acc: unknown, dst: unknown, a: unknown, base: unknown, disp: unknown, imm: unknown): unknown {
  return xaSimdVxm(acc, 1n, 1n, 3n, 0n, a, 2n, dst, base, disp, imm);
}

// local
function xaSimdVyBcastq(acc: unknown, y: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdVxm(acc, 1n, 1n, 2n, 0n, 0n, 89n, y, base, disp, -1n);
}

// local
function xaSimdVxAddq(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdVx(acc, 0n, 1n, 1n, 0n, a, 212n, dst, b, -1n);
}

// local
function xaSimdVxMovqXr(acc: unknown, x: unknown, gpr: unknown): unknown {
  return xaSimdVx(acc, 0n, 1n, 1n, 1n, 0n, 110n, x, gpr, -1n);
}

// local
function xaSimdVxMovqRx(acc: unknown, gpr: unknown, x: unknown): unknown {
  return xaSimdVx(acc, 0n, 1n, 1n, 1n, 0n, 126n, x, gpr, -1n);
}

/** d[k] = sum over i of H[i] * (R[k - i] or 5 R[k - i + 5]) from [rsp + roff] / [rsp + soff]. */
// local
function xaSimdP4Dot(acc: unknown, k: unknown, roff: unknown, soff: unknown, i: unknown): unknown {
  if ((i > 4n)) {
    return acc;
  } else {
    const j = (k - i);
    const m = ((j < 0n) ? (soff + (32n * (j + 4n))) : (roff + (32n * j)));
    return xaSimdP4Dot((
      (i === 0n)
        ? xaSimdVyMulqm(acc, (5n + k), 0n, 4n, m)
        : xaSimdVyAddq(xaSimdVyMulqm(acc, 10n, i, 4n, m), (5n + k), (5n + k), 10n)
    ), k, roff, soff, (i + 1n));
  }
}

/**
 * Two independent carries: limb[o1] = d[s1] & mask, d[n1] += d[s1] >> 26, and the same for (s2, o2, n2); one when
 * s1 = s2.
 */
// local
function xaSimdP4Carry2(acc: unknown, s1: unknown, o1: unknown, n1: unknown, s2: unknown, o2: unknown, n2: unknown): unknown {
  if ((s1 === s2)) {
    return xaSimdVyAddq(xaSimdVyAnd(xaSimdVySrlq(acc, 10n, s1, 26n), o1, s1, 15n), n1, n1, 10n);
  } else {
    const a0 = xaSimdVyAnd(xaSimdVyAnd(xaSimdVySrlq(xaSimdVySrlq(acc, 10n, s1, 26n), 11n, s2, 26n), o1, s1, 15n), o2, s2, 15n);
    return xaSimdVyAddq(xaSimdVyAddq(a0, n1, n1, 10n), n2, n2, 11n);
  }
}

/**
 * H = H * (R at [rsp + roff], 5 R[1..4] at [rsp + soff]) mod 2^130 - 5, lazily carried into 26-bit limbs through two
 * interleaved chains (d0 -> d1 -> d2 -> h3 and d3 -> d4 -> 5 h0 -> h1), then h3 -> h4.
 */
// local
function xaSimdP4Mul(acc: unknown, roff: unknown, soff: unknown): unknown {
  const a0 = xaSimdP4Dot(xaSimdP4Dot(xaSimdP4Dot(xaSimdP4Dot(xaSimdP4Dot(acc, 0n, roff, soff, 0n), 1n, roff, soff, 0n), 2n, roff, soff, 0n), 3n, roff, soff, 0n), 4n, roff, soff, 0n);
  const a1 = xaSimdP4Carry2(a0, 5n, 0n, 6n, 8n, 3n, 9n);
  const a2 = xaSimdVyAnd(xaSimdVyAnd(xaSimdVySrlq(xaSimdVySrlq(a1, 10n, 6n, 26n), 11n, 9n, 26n), 1n, 6n, 15n), 4n, 9n, 15n);
  const a3 = xaSimdVyAddq(xaSimdVyAddq(xaSimdVySllq(xaSimdVyAddq(a2, 7n, 7n, 10n), 12n, 11n, 2n), 0n, 0n, 11n), 0n, 0n, 12n);
  return xaSimdP4Carry2(xaSimdP4Carry2(a3, 7n, 2n, 3n, 0n, 0n, 1n), 3n, 3n, 4n, 3n, 3n, 4n);
}

/** H += the 4 blocks at [rcx] (each with its 2^128 pad bit), rcx += 64. */
// local
function xaSimdP4Add(acc: unknown): unknown {
  const a0 = xaSimdVyUnpck(xaSimdVyLd(xaSimdVyLd(acc, 10n, 1n, 0n), 11n, 1n, 32n), 12n, 10n, 11n, null);
  const a1 = xaSimdVyAddq(xaSimdVyAnd(xaSimdVyUnpck(a0, 13n, 10n, 11n, true), 10n, 12n, 15n), 0n, 0n, 10n);
  const a2 = xaSimdVyAddq(xaSimdVyAnd(xaSimdVySrlq(a1, 10n, 12n, 26n), 10n, 10n, 15n), 1n, 1n, 10n);
  const a3 = xaSimdVyOr(xaSimdVySllq(xaSimdVySrlq(a2, 10n, 12n, 52n), 11n, 13n, 12n), 10n, 10n, 11n);
  const a4 = xaSimdVySrlq(xaSimdVyAddq(xaSimdVyAnd(a3, 10n, 10n, 15n), 2n, 2n, 10n), 10n, 13n, 14n);
  const a5 = xaSimdVySrlq(xaSimdVyAddq(xaSimdVyAnd(a4, 10n, 10n, 15n), 3n, 3n, 10n), 10n, 13n, 40n);
  return xaAsm(xaSimdVyAddq(xaSimdVyOrm(a5, 10n, 10n, 4n, 1600n), 4n, 4n, 10n), addRi(1n, 64n));
}

/** Store ymm0..4 to [rsp + roff] and, when `s`, 5 * ymm1..4 to [rsp + soff]. */
// local
function xaSimdP4St(acc: unknown, roff: unknown, soff: unknown, s: unknown, i: unknown): unknown {
  if ((i > 4n)) {
    return acc;
  } else {
    const a0 = xaSimdVySt(acc, 4n, (roff + (32n * i)), i);
    return xaSimdP4St((
      ((i === 0n) || (!al_truthy(s)))
        ? a0
        : xaSimdVySt(xaSimdVyAddq(xaSimdVySllq(a0, 10n, i, 2n), 10n, 10n, i), 4n, (soff + (32n * i) + -32n), 10n)
    ), roff, soff, s, (i + 1n));
  }
}

/** Split the 130-bit value r14 (low), rbx (mid), rbp (top) into 26-bit limbs rax, r8, r9, r10, rdx (clobbers rbp). */
// local
function xaSimdP4Split(acc: unknown): unknown {
  return xaAsm(
    acc,
    movRi(2n, 67108863n),
    movRr(0n, 14n),
    andRr(0n, 2n),
    movRr(8n, 14n),
    shrRi(8n, 26n),
    andRr(8n, 2n),
    movRr(9n, 14n),
    shrRi(9n, 52n),
    movRr(10n, 3n),
    shlRi(10n, 12n),
    orRr(9n, 10n),
    andRr(9n, 2n),
    movRr(10n, 3n),
    shrRi(10n, 14n),
    andRr(10n, 2n),
    movRr(2n, 3n),
    shrRi(2n, 40n),
    shlRi(5n, 24n),
    orRr(2n, 5n)
  );
}

/** Horizontal sum of the 4 lanes of ymm i into GPR g (vextracti128, vpaddq, vpshufd, vpaddq, vmovq through xmm10). */
// local
function xaSimdP4Hsum(acc: unknown, i: unknown, g: unknown): unknown {
  const a0 = xaSimdVx(xaSimdVxAddq(xaSimdVx(acc, 1n, 1n, 3n, 0n, 0n, 57n, i, 10n, 1n), i, i, 10n), 0n, 1n, 1n, 0n, 0n, 112n, 10n, i, 78n);
  return xaSimdVxMovqRx(xaSimdVxAddq(a0, i, i, 10n), g, i);
}

/** RC limb i: r^4 (in ymm i) with lanes 1, 2, 3 blended from r^2, r^3 and r. */
// local
function xaSimdP4Rc(acc: unknown, i: unknown): unknown {
  if ((i > 4n)) {
    return acc;
  } else {
    const o = (32n * i);
    const a0 = xaSimdVyBlendm(xaSimdVyBlendm(acc, i, i, 4n, (1920n + o), 12n), i, i, 4n, (2080n + o), 48n);
    return xaSimdP4Rc(xaSimdVyBlendm(a0, i, i, 4n, (1632n + o), 192n), (i + 1n));
  }
}

/** Carry the summed limbs r8, r9, r10, rax (limb 3), rdx (limb 4) and pack them into r14 (low), rbx (mid), rbp (top). */
// local
function xaSimdP4Pack(acc: unknown): unknown {
  return xaAsm(
    acc,
    movRr(3n, 2n),
    movRr(2n, 0n),
    movRr(0n, 3n),
    movRi(14n, 67108863n),
    movRr(3n, 8n),
    shrRi(3n, 26n),
    andRr(8n, 14n),
    addRr(9n, 3n),
    movRr(3n, 9n),
    shrRi(3n, 26n),
    andRr(9n, 14n),
    addRr(10n, 3n),
    movRr(3n, 10n),
    shrRi(3n, 26n),
    andRr(10n, 14n),
    addRr(2n, 3n),
    movRr(3n, 2n),
    shrRi(3n, 26n),
    andRr(2n, 14n),
    addRr(0n, 3n),
    movRr(3n, 0n),
    shrRi(3n, 26n),
    andRr(0n, 14n),
    addRr(8n, 3n),
    shlRi(3n, 2n),
    addRr(8n, 3n),
    movRr(3n, 8n),
    shrRi(3n, 26n),
    andRr(8n, 14n),
    addRr(9n, 3n),
    movRr(3n, 9n),
    shrRi(3n, 26n),
    andRr(9n, 14n),
    addRr(10n, 3n),
    movRr(3n, 10n),
    shrRi(3n, 26n),
    andRr(10n, 14n),
    addRr(2n, 3n),
    movRr(3n, 2n),
    shrRi(3n, 26n),
    andRr(2n, 14n),
    addRr(0n, 3n),
    movRr(14n, 9n),
    shlRi(14n, 26n),
    orRr(14n, 8n),
    movRr(3n, 10n),
    shlRi(3n, 52n),
    orRr(14n, 3n),
    movRr(3n, 10n),
    shrRi(3n, 12n),
    shlRi(2n, 14n),
    orRr(3n, 2n),
    movRr(5n, 0n),
    shlRi(5n, 40n),
    orRr(3n, 5n),
    movRr(5n, 0n),
    shrRi(5n, 24n)
  );
}

/**
 * Open hash pass of the AVX2 leaf for in_len >= 1024 (.Lcc_vp; shorter inputs go straight to .Lcc_hrest): H_aad from
 * r14/rbx/rbp enters lane 0, every whole 64-byte chunk at rcx goes through the 4 lanes (H = H * r^4 + chunk), RC folds
 * the lanes, the sum is packed back into r14/rbx/rbp, the tables are wiped, and .Lcc_hrest hashes the tail.
 */
// local
function xaSimdCc8Vpoly(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label(".Lcc_vp"),
    movRm(0n, 4n, 952n),
    cmpRi(0n, 1024n),
    jcc("b", ".Lcc_hrest"),
    movRi(0n, 67108863n),
    movMr(4n, 1568n, 0n),
    movRi(0n, 16777216n),
    movMr(4n, 1600n, 0n),
    movMr(4n, 2240n, 14n),
    movMr(4n, 2248n, 3n),
    movMr(4n, 2256n, 5n),
    movRr(14n, 11n),
    movRm(3n, 4n, 920n),
    xorRr(5n, 5n)
  );
  const a1 = xaSimdVyBcastq(xaSimdVyBcastq(xaSimdP4Split(a0), 15n, 4n, 1568n), 14n, 4n, 1600n);
  const a2 = xaAsm(
    xaSimdVySt(xaSimdVySt(a1, 4n, 1568n, 15n), 4n, 1600n, 14n),
    movMr(4n, 1632n, 0n),
    movMr(4n, 1664n, 8n),
    movMr(4n, 1696n, 9n),
    movMr(4n, 1728n, 10n),
    movMr(4n, 1760n, 2n)
  );
  const a3 = xaSimdVyBcastq(xaSimdVyBcastq(xaSimdVyBcastq(xaSimdVyBcastq(xaSimdVyBcastq(a2, 0n, 4n, 1632n), 1n, 4n, 1664n), 2n, 4n, 1696n), 3n, 4n, 1728n), 4n, 4n, 1760n);
  const a4 = xaSimdP4Mul(xaSimdP4St(a3, 1632n, 1792n, true, 0n), 1632n, 1792n);
  const a5 = xaSimdP4Mul(xaSimdP4St(a4, 1920n, 0n, null, 0n), 1632n, 1792n);
  const a6 = xaSimdP4Mul(xaSimdP4St(a5, 2080n, 0n, null, 0n), 1632n, 1792n);
  const a9 = xaAsm(
    xaSimdP4St(xaSimdP4Rc(xaSimdP4St(a6, 992n, 1152n, true, 0n), 0n), 1280n, 1440n, true, 0n),
    movRm(14n, 4n, 2240n),
    movRm(3n, 4n, 2248n),
    movRm(5n, 4n, 2256n)
  );
  const a10 = xaSimdVxMovqXr(xaSimdVxMovqXr(xaSimdVxMovqXr(xaSimdVxMovqXr(xaSimdVxMovqXr(xaSimdP4Split(a9), 0n, 0n), 1n, 8n), 2n, 9n), 3n, 10n), 4n, 2n);
  const a11 = xaAsm(xaSimdP4Add(a10), jmp(".Lcc_vpc"), label(".Lcc_vpl"));
  const a12 = xaAsm(
    xaSimdAddqM(xaAsm(
      xaSimdP4Add(xaSimdP4Mul(a11, 992n, 1152n)),
      label(".Lcc_vpc"),
      movRm(0n, 4n, 952n),
      andRi(0n, -64n)
    ), 0n, 4n, 968n),
    cmpRr(1n, 0n),
    jcc("b", ".Lcc_vpl")
  );
  const a13 = xaSimdP4Hsum(xaSimdP4Hsum(xaSimdP4Hsum(xaSimdP4Mul(a12, 1280n, 1440n), 0n, 8n), 1n, 9n), 2n, 10n);
  const a14 = xaSimdP4Pack(xaSimdP4Hsum(xaSimdP4Hsum(a13, 3n, 0n), 4n, 2n));
  return xaAsm(xaSimdVyWipe(xaSimdVyXor(a14, 0n, 0n, 0n), 992n, 40n), jmp(".Lcc_hrest"));
}

/**
 * AVX2 payload after the key and AAD (.Lcc_tgo): seal XORs the keystream at [rsp + 384] (.Lcc_txor); open only
 * hashes the input ciphertext (.Lcc_vp, then .Lcc_hrest) and, after its tag verified (.Lcc_dec), XORs the first 512
 * bytes (or a whole input below 512 bytes) with that kept keystream and the rest with batches from counter 9. Returns
 * 1 through .Lcc_exit.
 */
// local
function xaSimdCc8Dec(acc: unknown): unknown {
  const a0 = xaAsm(
    xaSimdCc8Vpoly(xaAsm(
      acc,
      label(".Lcc_tgo"),
      movRm(0n, 4n, 912n),
      movRm(0n, 0n, 64n),
      testRr(0n, 0n),
      jcc("ne", ".Lcc_vp"),
      jmp(".Lcc_txor")
    )),
    label(".Lcc_dec")
  );
  const a1 = xaAsm(xaAeadLdq(xaAeadCc8Io(a0), 0n, 4n, 952n), cmpRi(0n, 512n), jcc("b", ".Lcc_dt"));
  const a2 = xaAsm(
    xaAeadLdq(xaAsm(xaAeadCc8Advance(xaSimdKsYxor(a1, 0n)), label(".Lcc_dl")), 0n, 4n, 952n),
    cmpRi(0n, 512n),
    jcc("b", ".Lcc_dlt")
  );
  const a3 = xaAsm(
    xaAeadCc8Advance(xaAeadCc8Batch(a2, ".Lcc_db", null, null, null)),
    jmp(".Lcc_dl"),
    label(".Lcc_dlt"),
    cmpRi(0n, 0n),
    jcc("e", ".Lcc_dok")
  );
  return xaAsm(
    xaSimdKsTail(xaAeadCc8Batch(a3, ".Lcc_dk", null, true, null), ".Lcc_dt", 952n, 384n, ".Lcc_dok"),
    movRi(8n, 1n),
    jmp(".Lcc_exit")
  );
}

/**
 * AVX2 leaf, seal of in_len >= 512 (an open goes to .Lcc_mb): batch 0 (8 blocks) stitched 1:1 with the GPR block-0
 * double rounds, XOR and advance, then the Poly1305 key from [rsp + 384], the AAD (rsi/rdi saved at [rsp + 384/392]),
 * and the hashing batch loop.
 */
// local
function xaSimdCc8Vg(acc: unknown): unknown {
  const a0 = xaAsm(
    xaSimdG1Init(xaAeadCc8Ld(xaAeadCc8Io(xaAsm(acc, label(".Lcc_vg"), movRm(0n, 7n, 64n), testRr(0n, 0n), jcc("ne", ".Lcc_mb")))), 912n, 384n),
    label(".Lcc_vg_r")
  );
  const a1 = xaSimdMerge2(a0, reverse(xaSimdG1Dround(null, 384n)), reverse(xaAeadCc8Dround(null, null, null)));
  const a2 = xaSimdG1Fin(xaAsm(xaSimdGm(a1, [131n], 5n, 4n, 432n, [1n]), jcc("ne", ".Lcc_vg_r")), 912n, 384n);
  const a3 = xaAeadCc8Advance(xaAeadCc8Fin(xaAsm(a2, movRm(6n, 7n, 32n), movRm(7n, 7n, 48n)), null));
  const a4 = xaAsm(
    xaAeadStq(xaAeadStq(xaAeadCc8PolyKey(a3, 384n), 4n, 384n, 6n), 4n, 392n, 7n),
    movRm(0n, 4n, 912n),
    movRm(1n, 0n, 16n),
    movRm(6n, 0n, 24n)
  );
  return xaAsm(
    xaAeadPolyBuf(a4, ".Lcc_vaad"),
    movRm(6n, 4n, 384n),
    movRm(7n, 4n, 392n),
    movRm(1n, 4n, 968n),
    movRm(0n, 4n, 912n),
    movRm(0n, 0n, 80n),
    testRi(0n, 16n),
    jcc("e", ".Lcc_loop"),
    jmp(".Lcz_loop")
  );
}

/** Carry-reduce radix-2^44 6-reg accumulator (19..24) into canonical (16..18) using 25..26 and M44=27, M42=28. */
// local
function xaSimdIfmaCarry(acc: unknown, ll: unknown): unknown {
  const a0 = xaSimdP5Andq(xaSimdP5Sllq(xaSimdP5Srlq(acc, ll, 25n, 19n, 44n), ll, 20n, 20n, 8n), ll, 16n, 19n, 27n);
  const a1 = xaSimdP5Addq(xaSimdP5Addq(a0, ll, 21n, 21n, 25n), ll, 21n, 21n, 20n);
  const a2 = xaSimdP5Andq(xaSimdP5Sllq(xaSimdP5Srlq(a1, ll, 25n, 21n, 44n), ll, 22n, 22n, 8n), ll, 17n, 21n, 27n);
  const a3 = xaSimdP5Addq(xaSimdP5Addq(a2, ll, 23n, 23n, 25n), ll, 23n, 23n, 22n);
  const a4 = xaSimdP5Andq(xaSimdP5Sllq(xaSimdP5Srlq(a3, ll, 25n, 23n, 42n), ll, 24n, 24n, 10n), ll, 18n, 23n, 28n);
  const a5 = xaSimdP5Sllq(xaSimdP5Addq(a4, ll, 25n, 25n, 24n), ll, 26n, 25n, 2n);
  const a6 = xaSimdP5Addq(xaSimdP5Addq(a5, ll, 16n, 16n, 25n), ll, 16n, 16n, 26n);
  return xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a6, ll, 25n, 16n, 44n), ll, 16n, 16n, 27n), ll, 17n, 17n, 25n);
}

/** Multiply scalar XMM radix-2^44 H (xmm16..18) by P (xmm3..5) and 20*P[1..2] (xmm6..7) into xmm16..18. */
// local
function xaSimdIfmaXmul(acc: unknown): unknown {
  const a0 = xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(acc, 0n, 19n, 19n, 19n), 0n, 20n, 20n, 20n), 0n, 21n, 21n, 21n), 0n, 22n, 22n, 22n), 0n, 23n, 23n, 23n), 0n, 24n, 24n, 24n);
  const a1 = xaSimdPmadd52h(xaSimdPmadd52l(xaSimdPmadd52h(xaSimdPmadd52l(xaSimdPmadd52h(xaSimdPmadd52l(a0, 0n, 19n, 16n, 3n), 0n, 20n, 16n, 3n), 0n, 21n, 16n, 4n), 0n, 22n, 16n, 4n), 0n, 23n, 16n, 5n), 0n, 24n, 16n, 5n);
  const a2 = xaSimdPmadd52h(xaSimdPmadd52l(xaSimdPmadd52h(xaSimdPmadd52l(xaSimdPmadd52h(xaSimdPmadd52l(a1, 0n, 19n, 17n, 7n), 0n, 20n, 17n, 7n), 0n, 21n, 17n, 3n), 0n, 22n, 17n, 3n), 0n, 23n, 17n, 4n), 0n, 24n, 17n, 4n);
  const a3 = xaSimdPmadd52h(xaSimdPmadd52l(xaSimdPmadd52h(xaSimdPmadd52l(xaSimdPmadd52h(xaSimdPmadd52l(a2, 0n, 19n, 18n, 6n), 0n, 20n, 18n, 6n), 0n, 21n, 18n, 7n), 0n, 22n, 18n, 7n), 0n, 23n, 18n, 3n), 0n, 24n, 18n, 3n);
  return xaSimdIfmaCarry(a3, 0n);
}

/**
 * Accumulate 8-way ZMM H (zmm16..18) * [rsp + roff + {0,64,128,192,256}] into d0..d2 lo/hi (zmm19..24).
 * Preloads p0 (used 6x) into zmm25 and s2 (used 4x) into zmm26, keeping zmm30/31 free for counter/step16.
 */
// local
function xaSimdIfmaMacc(acc: unknown, roff: unknown): unknown {
  const a0 = xaSimdZld(xaSimdZld(acc, 25n, 4n, roff), 26n, 4n, (roff + 256n));
  const a1 = xaSimdZpmadd52hm(xaSimdZpmadd52lm(xaSimdZpmadd52hm(xaSimdZpmadd52lm(xaSimdPmadd52h(xaSimdPmadd52l(a0, 2n, 19n, 16n, 25n), 2n, 20n, 16n, 25n), 21n, 16n, 4n, (roff + 64n)), 22n, 16n, 4n, (roff + 64n)), 23n, 16n, 4n, (roff + 128n)), 24n, 16n, 4n, (roff + 128n));
  const a2 = xaSimdZpmadd52hm(xaSimdZpmadd52lm(xaSimdPmadd52h(xaSimdPmadd52l(xaSimdPmadd52h(xaSimdPmadd52l(a1, 2n, 19n, 17n, 26n), 2n, 20n, 17n, 26n), 2n, 21n, 17n, 25n), 2n, 22n, 17n, 25n), 23n, 17n, 4n, (roff + 64n)), 24n, 17n, 4n, (roff + 64n));
  return xaSimdPmadd52h(xaSimdPmadd52l(xaSimdPmadd52h(xaSimdPmadd52l(xaSimdZpmadd52hm(xaSimdZpmadd52lm(a2, 19n, 18n, 4n, (roff + 192n)), 20n, 18n, 4n, (roff + 192n)), 2n, 21n, 18n, 26n), 2n, 22n, 18n, 26n), 2n, 23n, 18n, 25n), 2n, 24n, 18n, 25n);
}

/** Unpack 8 x 16-byte ciphertext blocks at [rcx + off] into radix-2^44 (o0, o1, o2) with +2^128 pad bit. */
// local
function xaSimdIfmaUnpack(acc: unknown, o0: unknown, o1: unknown, o2: unknown, off: unknown): unknown {
  const a0 = xaSimdP5Unpckh(xaSimdP5Unpckl(xaSimdZld(xaSimdZld(acc, 25n, 1n, off), 26n, 1n, (off + 64n)), o0, 25n, 26n), o2, 25n, 26n);
  const a1 = xaSimdZtern(xaSimdP5Sllq(xaSimdP5Srlq(a0, 2n, o1, o0, 44n), 2n, 25n, o2, 20n), o1, 25n, 27n, 168n);
  const a2 = xaSimdP5Andq(a1, 2n, o0, o0, 27n);
  return xaSimdP5Orq(xaSimdP5Srlq(a2, 2n, o2, o2, 24n), 2n, o2, o2, 29n);
}

/** Compute XMM `dst = 20 * src` via `((src << 2) + src) << 2` using xmm25 as scratch. */
// local
function xaSimdIfmaMul20(acc: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdP5Sllq(xaSimdP5Addq(xaSimdP5Sllq(acc, 0n, 25n, src, 2n), 0n, 25n, 25n, src), 0n, dst, 25n, 2n);
}

/** Store xmm(16+li) lane 0 into R_comb lane `ln` and 20x into S_comb (li=1,2) via register vmovq (zero STLF). */
// local
function xaSimdIfmaStlane(acc: unknown, li: unknown, ln: unknown): unknown {
  if ((li > 2n)) {
    return acc;
  } else {
    const a0 = xaAsm(xaSimdVmovqRx(acc, 0n, (16n + li)), movMr(4n, (2176n + (64n * li) + (8n * ln)), 0n));
    const a1 = (
      (li > 0n)
        ? xaAsm(
          a0,
          movRr(8n, 0n),
          shlRi(8n, 2n),
          addRr(8n, 0n),
          shlRi(8n, 2n),
          movMr(4n, (2368n + (64n * (li - 1n)) + (8n * ln)), 8n)
        )
        : a0
    );
    return xaSimdIfmaStlane(a1, (li + 1n), ln);
  }
}

/** Broadcast xmm16..18 into [rsp + base + {0,64,128}] and 20*xmm17..18 into [rsp + base + {192,256}]. */
// local
function xaSimdIfmaBcastPow(acc: unknown, base: unknown): unknown {
  return xaSimdIfmaBcastLp(acc, base, 0n);
}

/** Recursive limb helper for `xa-simd-ifma-bcast-pow` (reg-to-reg vpbroadcastq, zero STLF). */
// local
function xaSimdIfmaBcastLp(acc: unknown, base: unknown, li: unknown): unknown {
  if ((li > 2n)) {
    return acc;
  } else {
    const a0 = xaSimdZst(xaSimdZbcastqr(acc, 25n, (16n + li)), 4n, (base + (64n * li)), 25n);
    const a1 = (
      (li > 0n)
        ? xaSimdZst(xaSimdZbcastqr(xaSimdIfmaMul20(a0, 26n, (16n + li)), 25n, 26n), 4n, (base + 192n + (64n * (li - 1n))), 25n)
        : a0
    );
    return xaSimdIfmaBcastLp(a1, base, (li + 1n));
  }
}

/** Populate R_comb/S_comb with r^1..r^8 in lane order (7,5,3,1,6,4,2,0), leaving r^8 in xmm16..18. */
// local
function xaSimdIfmaPows(acc: unknown, lanes: unknown): unknown {
  const a0 = xaSimdIfmaStlane(acc, 0n, head(lanes));
  if ((tail(lanes) === null)) {
    return a0;
  } else {
    return xaSimdIfmaPows(xaSimdIfmaXmul(a0), tail(lanes));
  }
}

/** Copy xmm16..18 into multiplier xmm3..5 and set xmm6..7 = 20 * xmm4..5. */
// local
function xaSimdIfmaSetMul(acc: unknown): unknown {
  return xaSimdIfmaMul20(xaSimdIfmaMul20(xaSimdVmovq64(xaSimdVmovq64(xaSimdVmovq64(acc, 0n, 3n, 16n), 0n, 4n, 17n), 0n, 5n, 18n), 6n, 4n), 7n, 5n);
}

/** Initialize IFMA constants (zmm27..29), R_comb/S_comb, R8/S8, R16/S16, R24/S24, R32/S32, and zero H (zmm16..18). */
// local
function xaSimdIfmaPolyInit(acc: unknown): unknown {
  const a0 = xaAsm(acc, movRi(10n, 17592186044415n), movRi(8n, 4398046511103n), movRi(9n, 1099511627776n));
  const a1 = xaSimdZbcastqr(xaSimdZbcastqr(xaSimdZbcastqr(xaSimdVmovqXr(xaSimdVmovqXr(xaSimdVmovqXr(a0, 27n, 10n), 28n, 8n), 29n, 9n), 27n, 27n), 28n, 28n), 29n, 29n);
  const a2 = xaSimdVmovqXr(xaAsm(a1, movRr(0n, 11n), andRr(0n, 10n)), 16n, 0n);
  const a3 = xaSimdVmovqXr(xaAsm(
    a2,
    movRm(8n, 4n, 1064n),
    movRr(0n, 11n),
    shrRi(0n, 44n),
    movRr(9n, 8n),
    shlRi(9n, 20n),
    orRr(0n, 9n),
    andRr(0n, 10n)
  ), 17n, 0n);
  const a4 = xaSimdVmovqXr(xaAsm(a3, movRr(0n, 8n), shrRi(0n, 24n)), 18n, 0n);
  const a5 = xaSimdIfmaSetMul(xaSimdIfmaBcastPow(xaSimdIfmaPows(xaSimdIfmaSetMul(a4), [7n, 5n, 3n, 1n, 6n, 4n, 2n, 0n]), 2496n));
  const a6 = xaSimdIfmaBcastPow(xaSimdIfmaXmul(a5), 2816n);
  const a7 = xaSimdIfmaBcastPow(xaSimdIfmaXmul(a6), 3136n);
  const a8 = xaSimdIfmaBcastPow(xaSimdIfmaXmul(a7), 3456n);
  return xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(a8, 2n, 16n, 16n, 16n), 2n, 17n, 17n, 17n), 2n, 18n, 18n, 18n);
}

/** Broadcast `n` sequential dwords from `[base + srcoff]` into `[rsp + dstoff + 64*i]` using zmm0. */
// local
function xaSimdVccBcastDws(acc: unknown, base: unknown, srcoff: unknown, dstoff: unknown, n: unknown): unknown {
  if ((n === 0n)) {
    return acc;
  } else {
    return xaSimdVccBcastDws(xaSimdZst(xaSimdZbcastd(acc, 0n, base, srcoff), 4n, dstoff, 0n), base, (srcoff + 4n), (dstoff + 64n), (n - 1n));
  }
}

/** Initialize vertical ChaCha20 S_INIT[0..11, 13..15] at [rsp+1216..2175], counter zmm30, and step-16 zmm31. */
// local
function xaSimdVccInit(acc: unknown): unknown {
  const a0 = xaSimdVccBcastDws(xaSimdStoreU32s(acc, 0n, 3800n, [1634760805n, 857760878n, 2036477234n, 1797285236n]), 4n, 3800n, 1216n, 4n);
  const a1 = xaSimdVccBcastDws(xaSimdLdq(xaSimdLdq(a0, 9n, 4n, 1056n), 0n, 9n, 0n), 0n, 0n, 1472n, 8n);
  const a2 = xaSimdVccBcastDws(xaSimdLdq(a1, 0n, 9n, 8n), 0n, 0n, 1984n, 3n);
  const a3 = xaSimdZld(xaSimdStoreU32s(a2, 0n, 3840n, [1n, 5n, 9n, 13n, 2n, 6n, 10n, 14n, 3n, 7n, 11n, 15n, 4n, 8n, 12n, 16n]), 30n, 4n, 3840n);
  return xaSimdZbcastd(xaSimdStoreU32s(a3, 0n, 3800n, [16n]), 31n, 4n, 3800n);
}

/** Emit 2-lane staggered quarter-round half: x += y, z ^= x, z = rol(z, rot) with optional Poly ops after ALU. */
// local
function xaSimdVccQr2(acc: unknown, x0: unknown, x1: unknown, y0: unknown, y1: unknown, z0: unknown, z1: unknown, rot: unknown): unknown {
  return xaSimdZprold(xaSimdZprold(xaSimdZxor(xaSimdZxor(xaSimdZaddd(xaSimdZaddd(acc, x0, x0, y0), x1, x1, y1), z0, z0, x0), z1, z1, x1), z0, z0, rot), z1, z1, rot);
}

// local
function xaSimdVccQr2St(acc: unknown, x0: unknown, x1: unknown, y0: unknown, y1: unknown, z0: unknown, z1: unknown, rot: unknown, pv: unknown): unknown {
  const p1 = xaSimdPushN(xaSimdZaddd(xaSimdZaddd(acc, x0, x0, y0), x1, x1, y1), pv, 1n);
  const p2 = xaSimdPushN(xaSimdZxor(xaSimdZxor(head(p1), z0, z0, x0), z1, z1, x1), tail(p1), 1n);
  return cons(xaSimdZprold(xaSimdZprold(head(p2), z0, z0, rot), z1, z1, rot), tail(p2));
}

/** Emit one full staggered 16-block vertical ChaCha20 double round (96 ZMM ops, hides vprold latency). */
// local
function xaSimdVccDround(acc: unknown): unknown {
  const a0 = xaSimdVccQr2(xaSimdVccQr2(acc, 0n, 1n, 4n, 5n, 12n, 13n, 16n), 8n, 9n, 12n, 13n, 4n, 5n, 12n);
  const a1 = xaSimdVccQr2(xaSimdVccQr2(a0, 2n, 3n, 6n, 7n, 14n, 15n, 16n), 0n, 1n, 4n, 5n, 12n, 13n, 8n);
  const a2 = xaSimdVccQr2(xaSimdVccQr2(a1, 10n, 11n, 14n, 15n, 6n, 7n, 12n), 8n, 9n, 12n, 13n, 4n, 5n, 7n);
  const a3 = xaSimdVccQr2(xaSimdVccQr2(a2, 2n, 3n, 6n, 7n, 14n, 15n, 8n), 10n, 11n, 14n, 15n, 6n, 7n, 7n);
  const a4 = xaSimdVccQr2(xaSimdVccQr2(a3, 0n, 1n, 5n, 6n, 15n, 12n, 16n), 10n, 11n, 15n, 12n, 5n, 6n, 12n);
  const a5 = xaSimdVccQr2(xaSimdVccQr2(a4, 2n, 3n, 7n, 4n, 13n, 14n, 16n), 0n, 1n, 5n, 6n, 15n, 12n, 8n);
  const a6 = xaSimdVccQr2(xaSimdVccQr2(a5, 8n, 9n, 13n, 14n, 7n, 4n, 12n), 10n, 11n, 15n, 12n, 5n, 6n, 7n);
  return xaSimdVccQr2(xaSimdVccQr2(a6, 2n, 3n, 7n, 4n, 13n, 14n, 8n), 8n, 9n, 13n, 14n, 7n, 4n, 7n);
}

/** Emit one staggered vertical ChaCha20 double round smart-stitched with Poly1305 list `pv`. */
// local
function xaSimdVccDroundSt(acc: unknown, pv: unknown): unknown {
  const p0 = xaSimdVccQr2St(acc, 0n, 1n, 4n, 5n, 12n, 13n, 16n, pv);
  const p1 = xaSimdVccQr2St(head(p0), 8n, 9n, 12n, 13n, 4n, 5n, 12n, tail(p0));
  const p2 = xaSimdVccQr2St(head(p1), 2n, 3n, 6n, 7n, 14n, 15n, 16n, tail(p1));
  const p3 = xaSimdVccQr2St(head(p2), 0n, 1n, 4n, 5n, 12n, 13n, 8n, tail(p2));
  const p4 = xaSimdVccQr2St(head(p3), 10n, 11n, 14n, 15n, 6n, 7n, 12n, tail(p3));
  const p5 = xaSimdVccQr2St(head(p4), 8n, 9n, 12n, 13n, 4n, 5n, 7n, tail(p4));
  const p6 = xaSimdVccQr2St(head(p5), 2n, 3n, 6n, 7n, 14n, 15n, 8n, tail(p5));
  const p7 = xaSimdVccQr2St(head(p6), 10n, 11n, 14n, 15n, 6n, 7n, 7n, tail(p6));
  const p8 = xaSimdVccQr2St(head(p7), 0n, 1n, 5n, 6n, 15n, 12n, 16n, tail(p7));
  const p9 = xaSimdVccQr2St(head(p8), 10n, 11n, 15n, 12n, 5n, 6n, 12n, tail(p8));
  const p10 = xaSimdVccQr2St(head(p9), 2n, 3n, 7n, 4n, 13n, 14n, 16n, tail(p9));
  const p11 = xaSimdVccQr2St(head(p10), 0n, 1n, 5n, 6n, 15n, 12n, 8n, tail(p10));
  const p12 = xaSimdVccQr2St(head(p11), 8n, 9n, 13n, 14n, 7n, 4n, 12n, tail(p11));
  const p13 = xaSimdVccQr2St(head(p12), 10n, 11n, 15n, 12n, 5n, 6n, 7n, tail(p12));
  const p14 = xaSimdVccQr2St(head(p13), 2n, 3n, 7n, 4n, 13n, 14n, 8n, tail(p13));
  const p15 = xaSimdVccQr2St(head(p14), 8n, 9n, 13n, 14n, 7n, 4n, 7n, tail(p14));
  return head(xaSimdPushN(head(p15), tail(p15), 64n));
}

/** Load initial vertical ChaCha20 state zmm0..15 from S_INIT + counter zmm30. */
// local
function xaSimdVccLoadLp(acc: unknown, w: unknown): unknown {
  if ((w > 15n)) {
    return acc;
  } else if ((w === 12n)) {
    return xaSimdVccLoadLp(xaSimdVmovq64(acc, 2n, 12n, 30n), 13n);
  } else {
    return xaSimdVccLoadLp(xaSimdZld(acc, w, 4n, (1216n + (64n * ((w > 12n) ? (w - 1n) : w)))), (w + 1n));
  }
}

/** Feed-forward zmm0..15 += S_INIT + zmm30 and advance zmm30 += zmm31. */
// local
function xaSimdVccFfLp(acc: unknown, w: unknown): unknown {
  if ((w > 15n)) {
    return xaSimdZaddd(acc, 30n, 30n, 31n);
  } else if ((w === 12n)) {
    return xaSimdVccFfLp(xaSimdZaddd(acc, 12n, 12n, 30n), 13n);
  } else {
    return xaSimdVccFfLp(xaSimdZadddm(acc, w, w, 4n, (1216n + (64n * ((w > 12n) ? (w - 1n) : w)))), (w + 1n));
  }
}

/** Stage 1+2 of 16x16 vertical ChaCha20 dword transpose for word group g=0..3 (uses zmm19..22). */
// local
function xaSimdVccTr12(acc: unknown, g: unknown): unknown {
  if ((g > 3n)) {
    return acc;
  } else {
    const a = (4n * g);
    const b = (a + 1n);
    const c = (a + 2n);
    const d = (a + 3n);
    const a0 = xaSimdZpunpckhdq(xaSimdZpunpckldq(xaSimdZpunpckhdq(xaSimdZpunpckldq(acc, 19n, a, b), 20n, a, b), 21n, c, d), 22n, c, d);
    const a1 = xaSimdP5Unpckh(xaSimdP5Unpckl(xaSimdP5Unpckh(xaSimdP5Unpckl(a0, a, 19n, 21n), b, 19n, 21n), c, 20n, 22n), d, 20n, 22n);
    return xaSimdVccTr12(a1, (g + 1n));
  }
}

/** Stage 3+4 of 16x16 transpose + XOR/store for residue r=0..3 (uses zmm19..22). */
// local
function xaSimdVccTr34(acc: unknown, r: unknown, ks: unknown): unknown {
  if ((r > 3n)) {
    return acc;
  } else {
    const a = r;
    const b = (r + 4n);
    const c = (r + 8n);
    const d = (r + 12n);
    const off = (256n * r);
    const a0 = xaSimdZshuf64(xaSimdZshuf64(xaSimdZshuf64(xaSimdZshuf64(acc, 19n, a, b, 68n), 20n, a, b, 238n), 21n, c, d, 68n), 22n, c, d, 238n);
    const a1 = xaSimdZshuf64(xaSimdZshuf64(xaSimdZshuf64(xaSimdZshuf64(a0, a, 19n, 21n, 136n), b, 19n, 21n, 221n), c, 20n, 22n, 136n), d, 20n, 22n, 221n);
    const a2 = (
      al_truthy(ks)
        ? xaSimdZst(xaSimdZst(xaSimdZst(xaSimdZst(a1, 4n, off, a), 4n, (off + 64n), b), 4n, (off + 128n), c), 4n, (off + 192n), d)
        : (() => {
          const x0 = xaSimdZst(xaSimdZxorm(a1, a, a, 6n, off), 7n, off, a);
          const x1 = xaSimdZst(xaSimdZxorm(x0, b, b, 6n, (off + 64n)), 7n, (off + 64n), b);
          const x2 = xaSimdZst(xaSimdZxorm(x1, c, c, 6n, (off + 128n)), 7n, (off + 128n), c);
          return xaSimdZst(xaSimdZxorm(x2, d, d, 6n, (off + 192n)), 7n, (off + 192n), d);
        })()
    );
    return xaSimdVccTr34(a2, (r + 1n), ks);
  }
}

/** Feed-forward, transpose 16 blocks, and XOR to [rdi] (or store keystream to [rsp+0..1023] when ks=t). */
// local
function xaSimdVccOut(acc: unknown, ks: unknown): unknown {
  return xaSimdVccTr34(xaSimdVccTr12(xaSimdVccFfLp(acc, 0n), 0n), 0n, ks);
}

/** Unstitched 16-block vertical ChaCha20 batch using r8 as the 10-round counter. */
// local
function xaSimdVccBatch(acc: unknown, p: unknown, ks: unknown): unknown {
  const a0 = xaAsm(xaSimdVccLoadLp(acc, 0n), movRi(8n, 10n), label((p + "_r")));
  const a1 = xaAsm(xaSimdVccDround(a0), subRi(8n, 1n), jcc("ne", (p + "_r")));
  return xaSimdVccOut(a1, ks);
}

/** Emit IFMA Poly1305 slice `s` (0..9) of one 1,024 B (2 x 512 B) 4-chunk delayed-carry step. */
// local
function xaSimdIfmaSlice(acc: unknown, s: unknown): unknown {
  const k = al_mod(s, 5n);
  if ((k === 0n)) {
    return xaSimdIfmaMacc(xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(xaSimdIfmaUnpack(acc, 19n, 21n, 23n, 384n), 2n, 20n, 20n, 20n), 2n, 22n, 22n, 22n), 2n, 24n, 24n, 24n), 3456n);
  } else if ((k === 1n)) {
    return xaSimdIfmaMacc(xaSimdIfmaUnpack(acc, 16n, 17n, 18n, 0n), 3136n);
  } else if ((k === 2n)) {
    return xaSimdIfmaMacc(xaSimdIfmaUnpack(acc, 16n, 17n, 18n, 128n), 2816n);
  } else if ((k === 3n)) {
    return xaSimdIfmaMacc(xaSimdIfmaUnpack(acc, 16n, 17n, 18n, 256n), 2496n);
  } else {
    return xaAsm(xaSimdIfmaCarry(acc, 2n), addRi(1n, 512n));
  }
}

/** Emit 10 vertical ChaCha20 double rounds smart-stitched with the 10 slices of 1,024 B IFMA Poly1305. */
// local
function xaSimdIfmaStitchedRnds(acc: unknown, r: unknown): unknown {
  if ((r === 10n)) {
    return acc;
  } else {
    return xaSimdIfmaStitchedRnds(xaSimdVccDroundSt(acc, reverse(xaSimdIfmaSlice(null, r))), (r + 1n));
  }
}

/** Emit unstitched 1,024 B IFMA Poly1305 (slices 0..9, used for the final pending SEAL batch). */
// local
function xaSimdIfmaPoly1024Lp(acc: unknown, s: unknown): unknown {
  if ((s === 10n)) {
    return acc;
  } else {
    return xaSimdIfmaPoly1024Lp(xaSimdIfmaSlice(acc, s), (s + 1n));
  }
}

/** Horizontally sum all 8 qwords of zmm(16+li) (li=0..2) into [rsp + 1168 + 8*li] via vmovq (zero STLF). */
// local
function xaSimdIfmaHsum(acc: unknown, li: unknown): unknown {
  if ((li > 2n)) {
    return acc;
  } else {
    const z = (16n + li);
    const a0 = xaSimdP5Addq(xaSimdZshuf64(acc, 25n, z, z, 238n), 2n, z, z, 25n);
    const a1 = xaSimdP5Addq(xaSimdZshuf64(a0, 25n, z, z, 85n), 2n, z, z, 25n);
    const a2 = xaSimdP5Addq(xaSimdZpshufd(a1, 25n, z, 78n), 2n, z, z, 25n);
    const a3 = xaAsm(xaSimdVmovqRx(a2, 0n, z), movMr(4n, (1168n + (8n * li)), 0n));
    return xaSimdIfmaHsum(a3, (li + 1n));
  }
}

/**
 * Scale scalar H_aad (r14, rbx=3, rbp=5) by (r^64)^M (M = [ctx+40]>>10, public) and add into [rsp+1168..1184].
 * Uses xmm0..2 to save/restore acc_aad across base squarings (zero stack spills, zero STLF).
 */
// local
function xaSimdIfmaFoldAad(acc: unknown): unknown {
  const a0 = xaAsm(acc, movRm(0n, 4n, 1056n), movRm(8n, 0n, 24n), cmpRi(8n, 0n), jcc("e", ".Lifma_fin_pack"));
  const a1 = xaSimdIfmaSetMul(xaSimdIfmaXmul(xaSimdXld64(xaSimdXld64(xaSimdXld64(xaSimdXld64(xaSimdXld64(xaSimdXld64(xaSimdXld64(xaSimdXld64(a0, 16n, 4n, 3456n), 17n, 4n, 3520n), 18n, 4n, 3584n), 3n, 4n, 3456n), 4n, 4n, 3520n), 5n, 4n, 3584n), 6n, 4n, 3648n), 7n, 4n, 3712n)));
  const a2 = xaSimdVmovqXr(xaAsm(a1, movRi(10n, 17592186044415n), movRr(0n, 14n), andRr(0n, 10n)), 16n, 0n);
  const a3 = xaSimdVmovqXr(xaAsm(
    a2,
    movRr(0n, 14n),
    shrRi(0n, 44n),
    movRr(9n, 3n),
    shlRi(9n, 20n),
    orRr(0n, 9n),
    andRr(0n, 10n)
  ), 17n, 0n);
  const a4 = xaSimdVmovqXr(xaAsm(a3, movRr(0n, 3n), shrRi(0n, 24n), movRr(9n, 5n), shlRi(9n, 40n), orRr(0n, 9n)), 18n, 0n);
  const a5 = xaAsm(
    a4,
    xorRr(0n, 0n),
    movRm(8n, 4n, 1056n),
    movRm(9n, 8n, 40n),
    shrRi(9n, 10n),
    label(".Lifma_aad_lp"),
    testRi(9n, 1n),
    jcc("e", ".Lifma_aad_sq")
  );
  const a6 = xaAsm(
    xaSimdIfmaXmul(a5),
    label(".Lifma_aad_sq"),
    xorRr(0n, 0n),
    shrRi(9n, 1n),
    jcc("e", ".Lifma_aad_dn")
  );
  const a7 = xaSimdIfmaSetMul(xaSimdIfmaXmul(xaSimdVmovq64(xaSimdVmovq64(xaSimdVmovq64(xaSimdVmovq64(xaSimdVmovq64(xaSimdVmovq64(a6, 0n, 0n, 16n), 0n, 1n, 17n), 0n, 2n, 18n), 0n, 16n, 3n), 0n, 17n, 4n), 0n, 18n, 5n)));
  const a8 = xaAsm(
    xaSimdVmovq64(xaSimdVmovq64(xaSimdVmovq64(a7, 0n, 16n, 0n), 0n, 17n, 1n), 0n, 18n, 2n),
    jmp(".Lifma_aad_lp"),
    label(".Lifma_aad_dn")
  );
  const a9 = xaAsm(xaSimdVmovqRx(a8, 0n, 16n), movRm(8n, 4n, 1168n), addRr(8n, 0n), movMr(4n, 1168n, 8n));
  const a10 = xaAsm(xaSimdVmovqRx(a9, 0n, 17n), movRm(8n, 4n, 1176n), addRr(8n, 0n), movMr(4n, 1176n, 8n));
  return xaAsm(xaSimdVmovqRx(a10, 0n, 18n), movRm(8n, 4n, 1184n), addRr(8n, 0n), movMr(4n, 1184n, 8n));
}

/** Finalize 8-way ZMM IFMA Poly1305: multiply by R_comb, hsum, fold H_aad, carry-propagate -> scalar (r14, rbx=3, rbp=5). */
// local
function xaSimdIfmaFinish(acc: unknown): unknown {
  const a0 = xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(acc, 2n, 19n, 19n, 19n), 2n, 20n, 20n, 20n), 2n, 21n, 21n, 21n), 2n, 22n, 22n, 22n), 2n, 23n, 23n, 23n), 2n, 24n, 24n, 24n);
  const a1 = xaSimdIfmaFoldAad(xaSimdIfmaHsum(xaSimdIfmaCarry(xaSimdIfmaMacc(a0, 2176n), 2n), 0n));
  return xaAsm(
    a1,
    label(".Lifma_fin_pack"),
    movRm(8n, 4n, 1168n),
    movRm(9n, 4n, 1176n),
    movRm(10n, 4n, 1184n),
    movRi(2n, 17592186044415n),
    movRi(0n, 4398046511103n),
    movRr(3n, 8n),
    shrRi(3n, 44n),
    andRr(8n, 2n),
    addRr(9n, 3n),
    movRr(3n, 9n),
    shrRi(3n, 44n),
    andRr(9n, 2n),
    addRr(10n, 3n),
    movRr(3n, 10n),
    shrRi(3n, 42n),
    andRr(10n, 0n),
    addRr(8n, 3n),
    shlRi(3n, 2n),
    addRr(8n, 3n),
    movRr(3n, 8n),
    shrRi(3n, 44n),
    andRr(8n, 2n),
    addRr(9n, 3n),
    movRr(3n, 9n),
    shrRi(3n, 44n),
    andRr(9n, 2n),
    addRr(10n, 3n),
    movRr(14n, 9n),
    shlRi(14n, 44n),
    orRr(14n, 8n),
    movRr(3n, 9n),
    shrRi(3n, 20n),
    movRr(5n, 10n),
    shlRi(5n, 24n),
    orRr(3n, 5n),
    movRr(5n, 10n),
    shrRi(5n, 40n)
  );
}

/** Initialize horizontal 16-block ChaCha20 ZMM state (zmm16..23, zmm27=0) for the non-IFMA path (preserves r1,r6,r7,r11). */
// local
function xaSimdCc16Hsetup(acc: unknown): unknown {
  const a0 = xaSimdLdq(acc, 9n, 4n, 1056n);
  const a1 = xaSimdZbcast(xaSimdStoreU32s(a0, 0n, 1104n, [1634760805n, 857760878n, 2036477234n, 1797285236n]), 16n, 4n, 1104n);
  const a2 = xaSimdZbcast(xaSimdZbcast(xaSimdLdq(a1, 0n, 9n, 0n), 17n, 0n, 0n), 18n, 0n, 16n);
  const a3 = xaAsm(
    xaSimdLdq(a2, 8n, 9n, 8n),
    movRi(0n, 1n),
    movMr32(4n, 1024n, 0n),
    movRm32(0n, 8n, 0n),
    movMr32(4n, 1028n, 0n),
    movRm32(0n, 8n, 4n),
    movMr32(4n, 1032n, 0n),
    movRm32(0n, 8n, 8n),
    movMr32(4n, 1036n, 0n)
  );
  const a4 = xaSimdZld(xaSimdStoreU32s(xaSimdZbcast(a3, 19n, 4n, 1024n), 0n, 1104n, [0n, 0n, 0n, 0n, 1n, 0n, 0n, 0n, 2n, 0n, 0n, 0n, 3n, 0n, 0n, 0n]), 24n, 4n, 1104n);
  const a5 = xaSimdZbcast(xaSimdStoreU32s(xaSimdZaddd(a4, 19n, 19n, 24n), 0n, 1104n, [4n, 0n, 0n, 0n]), 24n, 4n, 1104n);
  const a6 = xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(a5, 20n, 19n, 24n), 21n, 20n, 24n), 22n, 21n, 24n);
  return xaSimdZxor(xaSimdZbcast(xaSimdStoreU32s(a6, 0n, 1104n, [16n, 0n, 0n, 0n]), 23n, 4n, 1104n), 27n, 27n, 27n);
}

/** Prologue + in-leaf block-0 Poly1305 OTK for rt_aead_chacha20_avx512 (3904 B = 61 x 64 B frame, preserves r7 = ctx). */
// local
function xaSimdCc16Setup(acc: unknown): unknown {
  const a0 = xaSimdStq(xaAsm(acc, label("rt_aead_chacha20_avx512"), push(3n), push(5n), push(14n), subRi(4n, 3904n)), 4n, 1056n, 7n);
  return xaSimdCc16Mid(xaAsm(
    xaSimdLdq(a0, 8n, 7n, 40n),
    cmpRi(8n, 960n),
    jcc("be", ".Lcz16_small"),
    movRm(2n, 7n, 64n),
    testRr(2n, 2n),
    jcc("e", ".Lcz16_se"),
    cmpRi(8n, 1024n),
    jcc("ae", ".Lcz16_open"),
    label(".Lcz16_se"),
    movRm(2n, 7n, 80n),
    testRi(2n, 128n),
    jcc("e", ".Lcz16_g1"),
    cmpRi(8n, 1024n),
    jcc("ae", ".Lifma_go"),
    label(".Lcz16_g1"),
    cmpRi(8n, 1024n),
    jcc("ae", ".Lcz16_vg")
  ));
}

/**
 * 961..1023 bytes: the keystream batch (blocks 1..16 at [rsp + 0..1023]) stitched with the GPR block 0, the key and AAD,
 * then the shared tail.
 */
// local
function xaSimdCc16Mid(acc: unknown): unknown {
  const a0 = xaSimdCc16Otk(xaSimdCc16BatchG1(xaSimdCc16Hsetup(acc), ".Lcz16_mb", true), 4n, 1104n);
  return xaAsm(xaSimdCc16Aadio(a0, ".Lcz16_maad"), jmp(".Lcz16_t8_go"));
}

/**
 * Load the Poly1305 one-time key r || s from [base + disp]: clamped r0 in r11, r1 and s1 at [rsp + 1064/1072], pad s
 * at [rsp + 1040..1055], and h = 0.
 */
// local
function xaSimdCc16Otk(acc: unknown, base: unknown, disp: unknown): unknown {
  const a1 = xaSimdLdq(acc, 11n, base, disp);
  const a2 = xaSimdLdq(xaAsm(a1, movRi(8n, 1152921487695413247n), andRr(11n, 8n)), 9n, base, (disp + 8n));
  const a3 = xaSimdStq(xaAsm(a2, movRi(8n, 1152921487695413244n), andRr(9n, 8n)), 4n, 1064n, 9n);
  const a4 = xaSimdStq(xaAsm(a3, movRr(10n, 9n), shrRi(10n, 2n), addRr(10n, 9n)), 4n, 1072n, 10n);
  const a5 = xaSimdStq(xaSimdLdq(xaSimdStq(xaSimdLdq(a4, 8n, base, (disp + 16n)), 4n, 1040n, 8n), 8n, base, (disp + 24n)), 4n, 1048n, 8n);
  return xaAsm(a5, xorRr(14n, 14n), xorRr(3n, 3n), xorRr(5n, 5n));
}

/**
 * AAD pass (label prefix `p`) and payload state: rsi = in, rdi = out, rcx = ciphertext base (in for open, out for
 * seal), remaining length at [rsp + 1080], ciphertext base at [rsp + 1096]; leaves rax = ctx.
 */
// local
function xaSimdCc16Aadio(acc: unknown, p: unknown): unknown {
  return xaSimdCc16Io(xaSimdPolyBuf(xaSimdLdq(xaSimdLdq(xaSimdLdq(acc, 0n, 4n, 1056n), 1n, 0n, 16n), 6n, 0n, 24n), p));
}

/** Payload state only (rsi, rdi, rcx, [rsp + 1080], [rsp + 1096] as above); leaves rax = ctx. */
// local
function xaSimdCc16Io(acc: unknown): unknown {
  const a2 = xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(acc, 0n, 4n, 1056n), 6n, 0n, 32n), 7n, 0n, 48n), 8n, 0n, 40n);
  return xaSimdStq(xaAsm(
    xaSimdLdq(xaAsm(xaSimdStq(a2, 4n, 1080n, 8n), movRr(1n, 7n)), 8n, 0n, 64n),
    testRr(8n, 8n),
    cmovcc("ne", 1n, 6n)
  ), 4n, 1096n, 1n);
}

/**
 * in_len <= 960: one keystream batch with lane 15 counter 16 -> 0, so blocks 1..15 land at [rsp + 0..959] and
 * block 0 (the OTK) at [rsp + 960..1023]; then the AAD pass and the shared tail (zero scalar block-0 call).
 */
// local
function xaSimdCc16Small(acc: unknown): unknown {
  const a0 = xaSimdZst(xaSimdCc16Hsetup(xaAsm(acc, label(".Lcz16_small"))), 4n, 1104n, 27n);
  const a1 = xaSimdZxor(xaSimdZld(xaAsm(a0, movRi(0n, 16n), movMr32(4n, 1152n, 0n)), 24n, 4n, 1104n), 22n, 22n, 24n);
  const a2 = xaSimdCc16Aadio(xaSimdCc16Otk(xaSimdCc16Batch(a1, ".Lcz16_bs", true), 4n, 960n), ".Lcz16_saad");
  return xaAsm(xaSimdLdq(a2, 0n, 4n, 1080n), cmpRi(0n, 0n), jcc("e", ".Lcz16_hr"), jmp(".Lcz16_t8_go"));
}

// local
function xaSimdCc16Adv(acc: unknown): unknown {
  return xaSimdStq(xaAsm(xaSimdLdq(xaAsm(acc, addRi(6n, 1024n), addRi(7n, 1024n)), 0n, 4n, 1080n), subRi(0n, 1024n)), 4n, 1080n, 0n);
}

/** Stitched IFMA bulk seal path (invoked when flags&128 and in_len >= 1024; the open hashing loop is shared). */
// local
function xaSimdCc16IfmaPath(acc: unknown): unknown {
  const a0 = xaSimdCc16IfmaB0(xaSimdVccInit(xaSimdCc16Io(xaAsm(acc, label(".Lifma_go")))), ".Lifma_k", null);
  const a2 = xaSimdIfmaPolyInit(xaSimdCc16OtkAad(a0, ".Lifma_aad"));
  const a3 = xaAsm(
    xaSimdLdq(xaAsm(xaSimdZaddd(xaSimdZld(a2, 30n, 4n, 3840n), 30n, 30n, 31n), label(".Lifma_lp")), 0n, 4n, 1080n),
    cmpRi(0n, 1024n),
    jcc("b", ".Lifma_lpend")
  );
  const a4 = xaAsm(
    xaSimdCc16Adv(xaSimdVccOut(xaSimdIfmaStitchedRnds(xaSimdVccLoadLp(a3, 0n), 0n), null)),
    jmp(".Lifma_lp"),
    label(".Lifma_lpend")
  );
  const a5 = xaSimdIfmaPoly1024Lp(xaAsm(a4, label(".Lifma_ohash")), 0n);
  const a6 = xaSimdIfmaFinish(xaSimdCc16More(a5, ".Lifma_ohash"));
  const a7 = xaAsm(xaSimdLdq(a6, 0n, 4n, 1080n), cmpRi(0n, 0n), jcc("e", ".Lcz16_hr"));
  return xaAsm(xaSimdVccBatch(a7, ".Lifma_bt", true), jmp(".Lcz16_t8_go"));
}

/**
 * IFMA batch 0 (in_len >= 1024, label prefix `p`): vertical 16-block ChaCha20 rounds stitched 1:1 with the GPR block-0
 * double rounds (independent integer and vector pipes), so the Poly1305 key costs no extra latency. Seal (`ks` nil)
 * XORs [rsi] -> [rdi] and advances (its ciphertext hashing lags one batch); open (`ks` t) keeps the keystream at
 * [rsp + 0..1023]. Block 0 lands at [rsp + 1104..1135].
 */
// local
function xaSimdCc16IfmaB0(acc: unknown, p: unknown, ks: unknown): unknown {
  const a0 = xaAsm(xaSimdG1Init(xaSimdVccLoadLp(acc, 0n), 1056n, 1104n), label((p + "_r")));
  const a1 = xaSimdMerge2(a0, reverse(xaSimdG1Dround(null, 1104n)), reverse(xaSimdVccDround(null)));
  const a2 = xaSimdG1Fin(xaAsm(xaSimdGm(a1, [131n], 5n, 4n, 1152n, [1n]), jcc("ne", (p + "_r"))), 1056n, 1104n);
  if (al_truthy(ks)) {
    return xaSimdVccOut(a2, true);
  } else {
    return xaSimdCc16Adv(xaSimdVccOut(xaAsm(a2, movRm(6n, 7n, 32n), movRm(7n, 7n, 48n)), null));
  }
}

/** rsi = in, rdi = out (rax = ctx). */
// local
function xaSimdCc16Inout(acc: unknown): unknown {
  return xaSimdLdq(xaSimdLdq(xaSimdLdq(acc, 0n, 4n, 1056n), 6n, 0n, 32n), 7n, 0n, 48n);
}

/** Jump to `lbl` while rcx is below the ciphertext base + (in_len & -1024), the end of the whole 1024-byte batches. */
// local
function xaSimdCc16More(acc: unknown, lbl: unknown): unknown {
  return xaAsm(
    xaSimdAddqM(xaAsm(xaSimdLdq(xaSimdLdq(acc, 0n, 4n, 1056n), 0n, 0n, 40n), andRi(0n, -1024n)), 0n, 4n, 1096n),
    cmpRr(1n, 0n),
    jcc("b", lbl)
  );
}

/**
 * Open, in_len >= 1024: block 0 stitched into a keystream batch kept at [rsp + 0..1023] (blocks 1..16), the key and the
 * AAD, then every whole ciphertext batch is hashed from the input (IFMA at .Lifma_ohash, else 8-way vpmuludq) and the
 * tail at .Lcz16_hr. [rsp + 1080] = 0 routes both finishes to .Lcz16_hr; nothing is written before .Lcz16_dec (rsi and
 * rdi are still reloaded with in and out, so even the statically reachable seal-tail XOR only names the output).
 */
// local
function xaSimdCc16Open(acc: unknown): unknown {
  const a0 = xaAsm(
    xaSimdCc16Io(xaAsm(acc, label(".Lcz16_open"))),
    movRm(2n, 0n, 80n),
    testRi(2n, 128n),
    jcc("e", ".Lcz16_ovp")
  );
  const a1 = xaSimdCc16OtkAad(xaSimdCc16IfmaB0(xaSimdVccInit(a0), ".Lifma_ok", true), ".Lifma_oaad");
  const a2 = xaAsm(
    xaSimdStq(xaAsm(xaSimdCc16Inout(xaSimdIfmaPolyInit(a1)), xorRr(0n, 0n)), 4n, 1080n, 0n),
    jmp(".Lifma_ohash"),
    label(".Lcz16_ovp")
  );
  const a3 = xaSimdCc16OtkAad(xaSimdCc16BatchG1(xaSimdCc16Hsetup(a2), ".Lcz16_og", true), ".Lcz16_oaad");
  const a4 = xaSimdP5Steps(xaSimdP5Addchunk(xaSimdP5LoadState(xaSimdP5Init(xaSimdCc16Inout(a3)), 2112n, 2432n)), 7n);
  const a5 = xaAsm(
    xaSimdStq(xaAsm(xaSimdP5StoreH(a4), xorRr(0n, 0n)), 4n, 1080n, 0n),
    jmp(".Lcz16_ohc"),
    label(".Lcz16_ohb")
  );
  const a6 = xaAsm(xaSimdP5StoreH(xaSimdP5Steps(xaSimdP5LoadState(a5, 2112n, 2432n), 8n)), label(".Lcz16_ohc"));
  return xaAsm(xaSimdCc16More(a6, ".Lcz16_ohb"), jmp(".Lcz16_pfin"));
}

/**
 * XOR n x 64 bytes at [rsi] with the keystream at [rsp + 0..] into [rdi] through zmm24 (each load precedes its store,
 * so in == out is safe).
 */
// local
function xaSimdKsXor(acc: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const o = (64n * i);
    return xaSimdKsXor(xaSimdZst(xaSimdZxorm(xaSimdZld(acc, 24n, 6n, o), 24n, 24n, 4n, o), 7n, o, 24n), (i + 1n), n);
  }
}

/**
 * Entry label `p`: XOR the [rsp + rem] remaining bytes at [rsi] with the keystream at [rsp + ks] into [rdi], 8 then 1
 * bytes at a time, then fall through to label `done` (clobbers rax, rdx, r9, r10; in == out safe).
 */
// local
function xaSimdKsTail(acc: unknown, p: unknown, rem: unknown, ks: unknown, done: unknown): unknown {
  const a0 = xaAsm(
    xaSimdLdq(xaAsm(acc, label(p)), 0n, 4n, rem),
    movRr(9n, 4n),
    addRi(9n, ks),
    label((p + "8")),
    cmpRi(0n, 8n),
    jcc("b", (p + "1")),
    movRm(10n, 6n, 0n)
  );
  return xaAsm(
    xaSimdXorqM(a0, 10n, 9n, 0n),
    movMr(7n, 0n, 10n),
    addRi(6n, 8n),
    addRi(7n, 8n),
    addRi(9n, 8n),
    subRi(0n, 8n),
    jmp((p + "8")),
    label((p + "1")),
    cmpRi(0n, 0n),
    jcc("e", done),
    label((p + "1l")),
    movzxRm8(10n, 6n, 0n),
    movzxRm8(2n, 9n, 0n),
    xorRr(10n, 2n),
    movMr8(7n, 0n, 10n),
    addRi(6n, 1n),
    addRi(7n, 1n),
    addRi(9n, 1n),
    subRi(0n, 1n),
    jcc("ne", (p + "1l")),
    label(done)
  );
}

/**
 * Open after its tag verified: XOR the input into the output. The first 1024 bytes (or a whole input below 1024 bytes)
 * use the keystream kept at [rsp + 0..1023]; later batches continue at counter 17 (vertical when IFMA set up the open,
 * else horizontal) and the tail goes through [rsp + 0..1023] again. Returns 1 through .Lcz16_ex.
 */
// local
function xaSimdCc16Dec(acc: unknown): unknown {
  const a0 = xaAsm(
    xaSimdLdq(xaSimdCc16Io(xaAsm(acc, label(".Lcz16_dec"))), 8n, 4n, 1080n),
    cmpRi(8n, 1024n),
    jcc("b", ".Lcz16_dt")
  );
  const a1 = xaAsm(
    xaSimdCc16Adv(xaSimdKsXor(a0, 0n, 16n)),
    movRm(0n, 4n, 1056n),
    movRm(0n, 0n, 80n),
    testRi(0n, 128n),
    jcc("ne", ".Lcz16_dv")
  );
  const a2 = xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(xaSimdCc16Hsetup(a1), 19n, 19n, 23n), 20n, 20n, 23n), 21n, 21n, 23n), 22n, 22n, 23n);
  const a3 = xaAsm(
    xaSimdLdq(xaAsm(a2, label(".Lcz16_dhl")), 0n, 4n, 1080n),
    cmpRi(0n, 1024n),
    jcc("b", ".Lcz16_dht")
  );
  const a4 = xaAsm(
    xaSimdCc16Adv(xaSimdCc16Batch(a3, ".Lcz16_dhb", null)),
    jmp(".Lcz16_dhl"),
    label(".Lcz16_dht"),
    cmpRi(0n, 0n),
    jcc("e", ".Lcz16_dok")
  );
  const a5 = xaAsm(xaSimdCc16Batch(a4, ".Lcz16_dhk", true), jmp(".Lcz16_dt"), label(".Lcz16_dv"));
  const a6 = xaSimdZaddd(xaSimdZld(xaSimdZbcastd(xaSimdStoreU32s(a5, 0n, 3800n, [16n]), 31n, 4n, 3800n), 30n, 4n, 3840n), 30n, 30n, 31n);
  const a7 = xaAsm(
    xaSimdLdq(xaAsm(a6, label(".Lcz16_dvl")), 0n, 4n, 1080n),
    cmpRi(0n, 1024n),
    jcc("b", ".Lcz16_dvt")
  );
  const a8 = xaAsm(
    xaSimdCc16Adv(xaSimdVccBatch(a7, ".Lcz16_dvb", null)),
    jmp(".Lcz16_dvl"),
    label(".Lcz16_dvt"),
    cmpRi(0n, 0n),
    jcc("e", ".Lcz16_dok")
  );
  const a9 = xaSimdKsTail(xaSimdVccBatch(a8, ".Lcz16_dvk", true), ".Lcz16_dt", 1080n, 0n, ".Lcz16_dok");
  return xaAsm(a9, movRi(8n, 1n), jmp(".Lcz16_ex"));
}

// local
function xaSimdCc16Body(acc: unknown): unknown {
  const a4 = xaAsm(acc, label(".Lcz16_vg"));
  const a5 = xaSimdP5StoreH(xaSimdP5Steps(xaSimdP5Addchunk(xaSimdP5LoadState(xaSimdP5Init(xaSimdCc16OtkAad(xaSimdCc16Adv(xaSimdCc16BatchG1(xaSimdCc16Hsetup(xaSimdCc16Io(a4)), ".Lcz16_g1b", null)), ".Lcz16_vaad")), 2112n, 2432n)), 7n));
  const a6 = xaAsm(
    xaSimdLdq(xaAsm(a5, label(".Lcz16_lp")), 0n, 4n, 1080n),
    cmpRi(0n, 1024n),
    jcc("b", ".Lcz16_pfin")
  );
  const a7 = xaAsm(
    xaSimdP5StoreH(xaSimdP5Steps(xaSimdP5LoadState(xaSimdCc16Adv(xaSimdCc16Batch(a6, ".Lcz16_b1", null)), 2112n, 2432n), 8n)),
    jmp(".Lcz16_lp")
  );
  const a7b = xaAsm(xaSimdP5Finish(xaAsm(a7, label(".Lcz16_pfin"))), jmp(".Lcz16_tail"));
  const a7c = xaSimdCc16Small(xaSimdCc16IfmaPath(a7b));
  const a8 = xaAsm(
    xaSimdLdq(xaAsm(xaSimdCc16Open(a7c), label(".Lcz16_tail")), 0n, 4n, 1080n),
    cmpRi(0n, 0n),
    jcc("e", ".Lcz16_hr")
  );
  const a8b = xaAsm(
    xaSimdCc16Batch(a8, ".Lcz16_bt", true),
    label(".Lcz16_t8_go"),
    movRm(0n, 4n, 1056n),
    movRm(8n, 0n, 64n),
    testRr(8n, 8n),
    jcc("ne", ".Lcz16_hr")
  );
  const a10 = xaSimdKsTail(a8b, ".Lcz16_txor", 1080n, 0n, ".Lcz16_hr");
  const a11 = xaSimdLdq(xaSimdAddqM(xaSimdLdq(xaSimdLdq(a10, 0n, 4n, 1056n), 6n, 0n, 40n), 6n, 4n, 1096n), 0n, 4n, 1056n);
  const a12 = xaSimdPolyBuf(xaAsm(a11, subRr(6n, 1n)), ".Lcz16_ct");
  const a13 = xaSimdLdq(xaSimdStq(xaSimdLdq(xaSimdLdq(a12, 0n, 4n, 1056n), 8n, 0n, 24n), 4n, 1024n, 8n), 8n, 0n, 40n);
  return xaSimdPolyBlk(xaSimdStq(a13, 4n, 1032n, 8n), 4n, 1024n);
}

// local
function xaRtAeadChacha20Avx512Onto(acc: unknown): unknown {
  const a0 = xaSimdCc16Body(xaSimdCc16Setup(acc));
  const a1 = xaSimdAdcRi8(xaAsm(a0, movRr(8n, 14n), addRi(8n, 5n), movRr(9n, 3n)), 9n, 0n);
  const a2 = xaAsm(xaSimdAdcRi8(a1, 5n, 0n), shrRi(5n, 2n), cmovcc("ne", 14n, 8n), cmovcc("ne", 3n, 9n));
  const a3 = xaSimdAdcqM(xaSimdAddqM(a2, 14n, 4n, 1040n), 3n, 4n, 1048n);
  const a4 = xaSimdLdq(xaSimdLdq(xaSimdLdq(a3, 0n, 4n, 1056n), 2n, 0n, 56n), 8n, 0n, 64n);
  const a5 = xaAsm(
    xaSimdStq(xaSimdStq(xaAsm(a4, testRr(8n, 8n), jcc("ne", ".Lcz16_chk")), 2n, 0n, 14n), 2n, 8n, 3n),
    movRi(8n, 1n),
    jmp(".Lcz16_ex"),
    label(".Lcz16_chk")
  );
  const a6 = xaAsm(
    xaSimdXorqM(xaSimdXorqM(a5, 14n, 2n, 0n), 3n, 2n, 8n),
    xorRr(8n, 8n),
    orRr(14n, 3n),
    jcc("e", ".Lcz16_dec")
  );
  const a8 = xaSimdWipe64(xaSimdZxor(xaAsm(a6, label(".Lcz16_ex")), 0n, 0n, 0n), 0n, 61n);
  const a9 = xaSimdZeroHiZmms(xaSimdVzeroall(a8), 16n, 31n);
  return xaSimdCc16Dec(xaAsm(
    a9,
    movRr(0n, 8n),
    xorRr(11n, 11n),
    xorRr(10n, 10n),
    xorRr(9n, 9n),
    xorRr(8n, 8n),
    xorRr(2n, 2n),
    xorRr(1n, 1n),
    xorRr(6n, 6n),
    xorRr(7n, 7n),
    addRi(4n, 3904n),
    pop(14n),
    pop(5n),
    pop(3n),
    ret()
  ));
}

/** Load and bswap 4x4 message qwords from [r14] into ymm0..3 and store W[0..15]+K[0..15] to [rsp+0..127]. */
// local
function xaSimdSha512Load(acc: unknown, i: unknown): unknown {
  if ((i > 3n)) {
    return acc;
  } else {
    const off = (32n * i);
    const a0 = xaSimdYpshufb(xaSimdYld64(acc, i, 14n, off), i, i, 15n);
    const a1 = xaSimdYst64(xaSimdYpaddqm(a0, 4n, i, 15n, off), 4n, off, 4n);
    return xaSimdSha512Load(a1, (i + 1n));
  }
}

/** Compute 4-word schedule step `s` (0..3) into ring ymm(s) and W+K into ymm4 (caller stores ymm4 after round 4s+3). */
// local
function xaSimdSha512Sched4(acc: unknown, s: unknown): unknown {
  const y0 = al_mod(s, 4n);
  const y1 = al_mod((s + 1n), 4n);
  const y2 = al_mod((s + 2n), 4n);
  const y3 = al_mod((s + 3n), 4n);
  const off = (32n * s);
  const a0 = xaSimdYalignq(xaSimdYalignq(acc, 4n, y1, y0, 1n), 5n, y3, y2, 1n);
  const a1 = xaSimdYtern(xaSimdYsrlq(xaSimdYprorq(xaSimdYprorq(a0, 1n, 6n, 4n, 1n), 1n, 7n, 4n, 8n), 1n, 8n, 4n, 7n), 1n, 6n, 7n, 8n, 150n);
  const a2 = xaSimdYpaddq(xaSimdYpaddq(a1, y0, y0, 5n), y0, y0, 6n);
  const a3 = xaSimdYext128(a2, 4n, y3, 1n);
  const a4 = xaSimdXpaddq(xaSimdYtern(xaSimdYsrlq(xaSimdYprorq(xaSimdYprorq(a3, 0n, 6n, 4n, 19n), 0n, 7n, 4n, 61n), 0n, 8n, 4n, 6n), 0n, 6n, 7n, 8n, 150n), 6n, 6n, y0);
  const a5 = xaSimdYext128(xaSimdYtern(xaSimdYsrlq(xaSimdYprorq(xaSimdYprorq(a4, 0n, 7n, 6n, 19n), 0n, 8n, 6n, 61n), 0n, 9n, 6n, 6n), 0n, 7n, 8n, 9n, 150n), 5n, y0, 1n);
  const a6 = xaSimdYins128(xaSimdXpaddq(a5, 7n, 7n, 5n), y0, 6n, 7n, 1n);
  return xaSimdYpaddqm(a6, 4n, y0, 15n, off);
}

/**
 * 22-ALU zero-interference SHA-512 round: Ch(e,f,g) in r12, Sigma1(e) in r10, Sigma0(a) in r13, and carried
 * Maj(a,b,c) = ((a^b)&(b^c))^b in (ab, bc) run in parallel with zero register reuse between the e and a paths.
 */
// local
function xaSimdSha512Rnd(acc: unknown, t: unknown, sv: unknown, bc: unknown, ab: unknown): unknown {
  const a = nth(0n, sv);
  const b = nth(1n, sv);
  const c = nth(2n, sv);
  const d = nth(3n, sv);
  const e = nth(4n, sv);
  const f = nth(5n, sv);
  const g = nth(6n, sv);
  const h = nth(7n, sv);
  const a0 = xaAsm(xaSimdAddqM(acc, h, 4n, (8n * t)), movRr(12n, f), xorRr(12n, g));
  const a1 = xaSimdRorx(xaSimdRorx(a0, 10n, e, 14n), 11n, e, 18n);
  const a2 = xaAsm(a1, andRr(12n, e), xorRr(10n, 11n));
  const a3 = xaAsm(
    xaSimdRorx(a2, 11n, e, 41n),
    xorRr(12n, g),
    xorRr(10n, 11n),
    addRr(h, 12n),
    addRr(h, 10n),
    addRr(d, h)
  );
  const a4 = xaSimdRorx(xaSimdRorx(a3, 13n, a, 28n), 11n, a, 34n);
  const a5 = xaAsm(a4, movRr(ab, a), xorRr(ab, b), xorRr(13n, 11n));
  const a6 = xaAsm(
    xaSimdRorx(a5, 11n, a, 39n),
    andRr(bc, ab),
    xorRr(13n, 11n),
    xorRr(bc, b),
    addRr(13n, bc),
    addRr(h, 13n)
  );
  return a6;
}

// local
function xaSimdSha512Rot(sv: unknown): unknown {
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

// local
function xaSimdPushN(acc: unknown, xs: unknown, n: unknown): unknown {
  if (((n === 0n) || (xs === null))) {
    return cons(acc, xs);
  } else {
    return xaSimdPushN(cons(head(xs), acc), tail(xs), (n - 1n));
  }
}

// local
function xaSimdInterleave(acc: unknown, r: unknown, v: unknown): unknown {
  if (((r === null) && (v === null))) {
    return acc;
  } else {
    const pr = xaSimdPushN(acc, r, 4n);
    const pv = xaSimdPushN(head(pr), v, 1n);
    return xaSimdInterleave(head(pv), tail(pr), tail(pv));
  }
}

/** Emit 16 SHA-512 rounds (4 groups of 4); when `sched` is true, interleave `sched4(s)` and store W+K to [rsp+32s]. */
// local
function xaSimdSha51216(acc: unknown, s: unknown, sv: unknown, bc: unknown, ab: unknown, sched: unknown): unknown {
  if ((s > 3n)) {
    return acc;
  } else {
    const t0 = (4n * s);
    const sv1 = xaSimdSha512Rot(sv);
    const sv2 = xaSimdSha512Rot(sv1);
    const sv3 = xaSimdSha512Rot(sv2);
    const sv4 = xaSimdSha512Rot(sv3);
    const r = reverse(xaSimdSha512Rnd(xaSimdSha512Rnd(xaSimdSha512Rnd(xaSimdSha512Rnd(null, t0, sv, bc, ab), (t0 + 1n), sv1, ab, bc), (t0 + 2n), sv2, bc, ab), (t0 + 3n), sv3, ab, bc));
    const v = (al_truthy(sched) ? reverse(xaSimdSha512Sched4(null, s)) : null);
    const a1 = xaSimdInterleave(acc, r, v);
    const a2 = (al_truthy(sched) ? xaSimdYst64(a1, 4n, (32n * s), 4n) : a1);
    return xaSimdSha51216(a2, (s + 1n), sv4, bc, ab, sched);
  }
}

// local
function xaSimdSha512Loadst(acc: unknown, regs: unknown, i: unknown): unknown {
  if ((regs === null)) {
    return acc;
  } else {
    return xaSimdSha512Loadst(xaSimdLdq(acc, head(regs), 14n, (8n * i)), tail(regs), (i + 1n));
  }
}

/** Davies-Meyer feed-forward keeping updated H[0..7] live in sv registers (zero reload / store-forwarding stall). */
// local
function xaSimdSha512Addkeep(acc: unknown, regs: unknown, i: unknown): unknown {
  if ((regs === null)) {
    return acc;
  } else {
    const r = head(regs);
    const off = (8n * i);
    return xaSimdSha512Addkeep(xaSimdStq(xaSimdAddqM(acc, r, 14n, off), 14n, off, r), tail(regs), (i + 1n));
  }
}

// local
function xaSimdWipe32(acc: unknown, off: unknown, n: unknown): unknown {
  if ((n === 0n)) {
    return acc;
  } else {
    return xaSimdWipe32(xaSimdYst64(acc, 4n, off, 0n), (off + 32n), (n - 1n));
  }
}

/** Emit `rt_sha512_blocks_avx512(rdi = st, rsi = blk, rdx = nblocks, rcx = kp) -> rax = 1`. */
// local
function xaRtSha512Avx512Onto(acc: unknown): unknown {
  const sv = [0n, 3n, 1n, 2n, 6n, 7n, 8n, 9n];
  const a0 = xaAsm(
    acc,
    label("rt_sha512_blocks_avx512"),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 232n),
    movRr(15n, 1n)
  );
  const a1 = xaAsm(
    xaSimdStq(xaSimdStq(xaSimdStq(a0, 4n, 160n, 7n), 4n, 168n, 6n), 4n, 176n, 2n),
    movRr(10n, 15n),
    addRi(10n, 640n),
    movMr(4n, 184n, 10n)
  );
  const a2 = xaSimdYld64(xaSimdStoreU32s(a1, 0n, 128n, [67438087n, 66051n, 202182159n, 134810123n, 67438087n, 66051n, 202182159n, 134810123n]), 15n, 4n, 128n);
  const a3 = xaSimdSha512Loadst(xaAsm(a2, movRm(14n, 4n, 160n)), sv, 0n);
  const a4 = xaAsm(a3, label(".Lsha512z_blk"), movRm(14n, 4n, 168n));
  const a5 = xaAsm(
    xaSimdSha512Load(a4, 0n),
    addRi(14n, 128n),
    movMr(4n, 168n, 14n),
    movRr(5n, 3n),
    xorRr(5n, 1n),
    addRi(15n, 128n),
    label(".Lsha512z_r16")
  );
  const a6 = xaAsm(
    xaSimdSha51216(a5, 0n, sv, 5n, 14n, true),
    addRi(15n, 128n),
    movRm(10n, 4n, 184n),
    cmpRr(15n, 10n),
    jcc("b", ".Lsha512z_r16")
  );
  const a7 = xaSimdSha512Addkeep(xaAsm(xaSimdSha51216(a6, 0n, sv, 5n, 14n, null), subRi(15n, 640n), movRm(14n, 4n, 160n)), sv, 0n);
  const a8 = xaAsm(
    a7,
    movRm(10n, 4n, 176n),
    subRi(10n, 1n),
    movMr(4n, 176n, 10n),
    jcc("ne", ".Lsha512z_blk"),
    vpxorYyy(0n, 0n, 0n)
  );
  return xaAsm(
    xaSimdVzeroall(xaSimdWipe32(a8, 0n, 7n)),
    xorRr(10n, 10n),
    xorRr(11n, 11n),
    xorRr(9n, 9n),
    xorRr(8n, 8n),
    xorRr(7n, 7n),
    xorRr(6n, 6n),
    xorRr(2n, 2n),
    xorRr(1n, 1n),
    movRi(0n, 1n),
    addRi(4n, 232n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(5n),
    pop(3n),
    ret()
  );
}

// local
function xaSimdRkStep(acc: unknown, dst: unknown, src: unknown, rcon: unknown, shuf: unknown, off: unknown): unknown {
  const a1 = xaSimdAeskeygen(acc, 1n, src, rcon);
  const a2 = xaAsm(a1, pshufdXxi(1n, 1n, shuf), movdqaXx(2n, dst));
  const a3 = xaAsm(xaSimdPslldq(a2, 2n, 4n), pxorXx(dst, 2n));
  const a4 = xaAsm(xaSimdPslldq(a3, 2n, 4n), pxorXx(dst, 2n));
  return xaAsm(xaSimdPslldq(a4, 2n, 4n), pxorXx(dst, 2n), pxorXx(dst, 1n), movdquMx(4n, off, dst));
}

// local
function xaSimdAes256ExpLp(acc: unknown, rcons: unknown, off: unknown): unknown {
  const a1 = xaSimdRkStep(acc, 0n, 3n, head(rcons), 255n, off);
  if ((tail(rcons) === null)) {
    return a1;
  } else {
    return xaSimdAes256ExpLp(xaSimdRkStep(a1, 3n, 0n, 0n, 170n, (off + 16n)), tail(rcons), (off + 32n));
  }
}

/** Expand AES-256 key at `[base + disp]` into `[rsp + 0..239]`. */
// local
function xaSimdAes256Expand(acc: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdAes256ExpLp(xaAsm(
    acc,
    movdquXm(0n, base, disp),
    movdquXm(3n, base, (disp + 16n)),
    movdquMx(4n, 0n, 0n),
    movdquMx(4n, 16n, 3n)
  ), [1n, 2n, 4n, 8n, 16n, 32n, 64n], 32n);
}

// local
function xaSimdEnc1Lp(acc: unknown, blk: unknown, off: unknown): unknown {
  if ((off === 224n)) {
    return xaSimdAesenclast(xaAsm(acc, movdquXm(15n, 4n, 224n)), blk, 15n);
  } else {
    return xaSimdEnc1Lp(xaSimdAesenc(xaAsm(acc, movdquXm(15n, 4n, off)), blk, 15n), blk, (off + 16n));
  }
}

// local
function xaSimdEnc1(acc: unknown, blk: unknown): unknown {
  return xaSimdEnc1Lp(xaAsm(acc, movdquXm(15n, 4n, 0n), pxorXx(blk, 15n)), blk, 16n);
}

// local
function xaSimdEnc4Lp(acc: unknown, off: unknown): unknown {
  if ((off === 224n)) {
    const a0 = xaAsm(acc, movdquXm(15n, 4n, 224n));
    const a1 = xaSimdAesenclast(xaSimdAesenclast(a0, 0n, 15n), 1n, 15n);
    return xaSimdAesenclast(xaSimdAesenclast(a1, 2n, 15n), 3n, 15n);
  } else {
    const a0 = xaAsm(acc, movdquXm(15n, 4n, off));
    const a1 = xaSimdAesenc(xaSimdAesenc(a0, 0n, 15n), 1n, 15n);
    return xaSimdEnc4Lp(xaSimdAesenc(xaSimdAesenc(a1, 2n, 15n), 3n, 15n), (off + 16n));
  }
}

// local
function xaSimdEnc4(acc: unknown): unknown {
  return xaSimdEnc4Lp(xaAsm(
    acc,
    movdquXm(15n, 4n, 0n),
    pxorXx(0n, 15n),
    pxorXx(1n, 15n),
    pxorXx(2n, 15n),
    pxorXx(3n, 15n)
  ), 16n);
}

/**
 * Two-step Montgomery POLYVAL reduction: dst = mont_red(lo, hi) with POLY at xmm7 (`low64 = 0xC200000000000000`).
 * Clobbers lo, hi, t.
 */
// local
function xaSimdPvRed(acc: unknown, dst: unknown, lo: unknown, hi: unknown, t: unknown): unknown {
  const a0 = xaSimdPclmul(xaAsm(acc, movdqaXx(t, lo)), t, 7n, 0n);
  const a1 = xaAsm(a0, pshufdXxi(lo, lo, 78n), pxorXx(lo, t));
  const a2 = xaSimdPclmul(xaAsm(a1, movdqaXx(t, lo)), t, 7n, 0n);
  return xaAsm(a2, pshufdXxi(lo, lo, 78n), pxorXx(hi, lo), pxorXx(hi, t), movdqaXx(dst, hi));
}

/** Single-block POLYVAL multiply: dst = polyval_mul(a, b) (xmm7 = POLY, clobbers xmm0..xmm4). */
// local
function xaSimdPvMul(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  const a0 = xaSimdPclmul(xaAsm(acc, movdqaXx(0n, a)), 0n, b, 0n);
  const a1 = xaSimdPclmul(xaAsm(a0, movdqaXx(1n, a)), 1n, b, 17n);
  const a2 = xaSimdPclmul(xaAsm(a1, pshufdXxi(2n, a, 78n), pxorXx(2n, a), pshufdXxi(3n, b, 78n), pxorXx(3n, b)), 2n, 3n, 0n);
  const a3 = xaAsm(a2, pxorXx(2n, 0n), pxorXx(2n, 1n), movdqaXx(3n, 2n));
  const a4 = xaAsm(xaSimdPslldq(a3, 3n, 8n), pxorXx(0n, 3n));
  const a5 = xaAsm(xaSimdEmit(a4, [102n, 15n, 115n, 218n, 8n]), pxorXx(1n, 2n));
  return xaSimdPvRed(a5, dst, 0n, 1n, 4n);
}

/** Accumulate one Karatsuba term `(blk * [rsp+hoff])` into lo=xmm12, hi=xmm13, mid=xmm14 (`first` initializes). */
// local
function xaSimdPvAcc(acc: unknown, blk: unknown, hoff: unknown, moff: unknown, first: unknown): unknown {
  const a0 = xaSimdPclmul(xaAsm(acc, movdquXm(4n, 4n, hoff), movdqaXx(5n, blk)), 5n, 4n, 0n);
  const a1 = xaSimdPclmul(xaAsm(a0, movdqaXx(6n, blk)), 6n, 4n, 17n);
  const a2 = xaSimdPclmul(xaAsm(a1, movdquXm(4n, 4n, moff), pshufdXxi(15n, blk, 78n), pxorXx(15n, blk)), 15n, 4n, 0n);
  if (al_truthy(first)) {
    return xaAsm(a2, movdqaXx(12n, 5n), movdqaXx(13n, 6n), movdqaXx(14n, 15n));
  } else {
    return xaAsm(a2, pxorXx(12n, 5n), pxorXx(13n, 6n), pxorXx(14n, 15n));
  }
}

/** Finish Karatsuba fold of xmm12/13/14 and 2-step Montgomery reduction into xmm10. */
// local
function xaSimdPvFold4(acc: unknown): unknown {
  const a0 = xaAsm(acc, pxorXx(14n, 12n), pxorXx(14n, 13n), movdqaXx(4n, 14n));
  const a1 = xaAsm(xaSimdPslldq(a0, 4n, 8n), pxorXx(12n, 4n));
  const a2 = xaAsm(xaSimdEmit(a1, [102n, 65n, 15n, 115n, 222n, 8n]), pxorXx(13n, 14n));
  return xaSimdPvRed(a2, 10n, 12n, 13n, 4n);
}

/** 4-lane ZMM POLYVAL multiply-accumulate of `src` by H-quad `qreg` into lo=zmm8, hi=zmm9, mid=zmm14 (`first` initializes). */
// local
function xaSimdZpvAcc(acc: unknown, src: unknown, qreg: unknown, first: unknown): unknown {
  if (al_truthy(first)) {
    const a0 = xaSimdZclmul(xaSimdZclmul(acc, 8n, src, qreg, 0n), 9n, src, qreg, 17n);
    const a1 = xaSimdZclmul(xaSimdZclmul(a0, 14n, src, qreg, 1n), 12n, src, qreg, 16n);
    return xaSimdZxor(a1, 14n, 14n, 12n);
  } else {
    const a0 = xaSimdZclmul(xaSimdZclmul(acc, 11n, src, qreg, 0n), 12n, src, qreg, 17n);
    const a1 = xaSimdZxor(xaSimdZxor(a0, 8n, 8n, 11n), 9n, 9n, 12n);
    const a2 = xaSimdZclmul(xaSimdZclmul(a1, 11n, src, qreg, 1n), 12n, src, qreg, 16n);
    return xaSimdZtern(a2, 14n, 11n, 12n, 150n);
  }
}

/** Fold zmm14 into zmm8/zmm9, 2-step ZMM Montgomery reduce by zmm26 (POLY), horizontal XOR 4 lanes into xmm10. */
// local
function xaSimdZpvFold(acc: unknown): unknown {
  const a0 = xaSimdZsrldq(xaSimdZslldq(acc, 12n, 14n, 8n), 14n, 14n, 8n);
  const a1 = xaSimdZxor(xaSimdZxor(a0, 8n, 8n, 12n), 9n, 9n, 14n);
  const a2 = xaSimdZxor(xaSimdZpshufd(xaSimdZclmul(a1, 12n, 8n, 26n, 0n), 8n, 8n, 78n), 8n, 8n, 12n);
  const a3 = xaSimdZtern(xaSimdZpshufd(xaSimdZclmul(a2, 12n, 8n, 26n, 0n), 8n, 8n, 78n), 9n, 8n, 12n, 150n);
  const a4 = xaSimdZxor(xaSimdZshuf64(a3, 12n, 9n, 9n, 238n), 9n, 9n, 12n);
  const a5 = xaSimdZxor(xaSimdZshuf64(a4, 12n, 9n, 9n, 85n), 9n, 9n, 12n);
  const a6 = xaSimdZxor(a5, 14n, 14n, 14n);
  return xaSimdXxor(a6, 10n, 9n, 14n);
}

/** ZMM lane-wise `dst = a * h` (dst != a, h; h in all lanes, POLY in zmm26; clobbers zmm11, zmm12, zmm14). */
// local
function xaSimdZpvMul(acc: unknown, dst: unknown, a: unknown, h: unknown): unknown {
  const a0 = xaSimdZclmul(xaSimdZclmul(acc, 11n, a, h, 0n), dst, a, h, 17n);
  const a1 = xaSimdZxor(xaSimdZclmul(xaSimdZclmul(a0, 14n, a, h, 1n), 12n, a, h, 16n), 14n, 14n, 12n);
  const a2 = xaSimdZxor(xaSimdZxor(xaSimdZsrldq(xaSimdZslldq(a1, 12n, 14n, 8n), 14n, 14n, 8n), 11n, 11n, 12n), dst, dst, 14n);
  const a3 = xaSimdZxor(xaSimdZpshufd(xaSimdZclmul(a2, 12n, 11n, 26n, 0n), 11n, 11n, 78n), 11n, 11n, 12n);
  return xaSimdZtern(xaSimdZpshufd(xaSimdZclmul(a3, 12n, 11n, 26n, 0n), 11n, 11n, 78n), dst, 11n, 12n, 150n);
}

/**
 * Emit POLYVAL pass over `rcx` bytes at `rsi` into `xmm10`: 16-block ZMM VPCLMULQDQ when flags&64 and len>=256,
 * then 4-block XMM PCLMULQDQ, 1-block XMM, and 1..15 zero-padded tail.
 */
// local
function xaSimdPvBuf(acc: unknown, p: unknown): unknown {
  const z0 = xaAsm(
    xaSimdLdq(xaSimdLdq(acc, 0n, 4n, 464n), 0n, 0n, 72n),
    testRi(0n, 64n),
    jcc("e", (p + "_64")),
    cmpRi(1n, 256n),
    jcc("b", (p + "_64")),
    movdquXm(0n, 4n, 368n),
    movdquMx(4n, 736n, 0n),
    movdquXm(0n, 4n, 352n),
    movdquMx(4n, 752n, 0n),
    movdquXm(0n, 4n, 336n),
    movdquMx(4n, 768n, 0n),
    movdquXm(0n, 4n, 320n),
    movdquMx(4n, 784n, 0n)
  );
  const z1 = xaSimdZld(xaSimdZbcast(xaSimdZbcast(z0, 26n, 4n, 304n), 25n, 4n, 368n), 30n, 4n, 736n);
  const z2 = xaSimdZpvMul(xaSimdZpvMul(xaSimdZpvMul(z1, 29n, 30n, 25n), 28n, 29n, 25n), 27n, 28n, 25n);
  const z3 = xaSimdXxor(xaSimdZxor(z2, 14n, 14n, 14n), 10n, 10n, 14n);
  const z4 = xaAsm(z3, label((p + "_z256")), cmpRi(1n, 256n), jcc("b", (p + "_zdn")));
  const z5 = xaSimdZld(xaSimdZld(xaSimdZld(xaSimdZxor(xaSimdZld(z4, 0n, 6n, 0n), 0n, 0n, 10n), 1n, 6n, 64n), 2n, 6n, 128n), 3n, 6n, 192n);
  const z6 = xaSimdZpvFold(xaSimdZpvAcc(xaSimdZpvAcc(xaSimdZpvAcc(xaSimdZpvAcc(z5, 0n, 27n, true), 1n, 28n, null), 2n, 29n, null), 3n, 30n, null));
  const z7 = xaAsm(
    xaSimdVzeroupper(xaSimdZeroHiZmms(xaAsm(z6, addRi(6n, 256n), subRi(1n, 256n), jmp((p + "_z256")), label((p + "_zdn"))), 25n, 30n)),
    movdquXm(7n, 4n, 304n),
    movdquXm(8n, 4n, 240n)
  );
  const a0 = xaAsm(
    z7,
    label((p + "_64")),
    cmpRi(1n, 64n),
    jcc("b", (p + "_16")),
    movdquXm(0n, 6n, 0n),
    pxorXx(0n, 10n),
    movdquXm(1n, 6n, 16n),
    movdquXm(2n, 6n, 32n),
    movdquXm(3n, 6n, 48n)
  );
  const a1 = xaSimdPvAcc(xaSimdPvAcc(xaSimdPvAcc(xaSimdPvAcc(a0, 0n, 368n, 432n, true), 1n, 352n, 416n, null), 2n, 336n, 400n, null), 3n, 320n, 384n, null);
  const a2 = xaAsm(
    xaSimdPvFold4(a1),
    addRi(6n, 64n),
    subRi(1n, 64n),
    jmp((p + "_64")),
    label((p + "_16")),
    cmpRi(1n, 16n),
    jcc("b", (p + "_rem")),
    movdquXm(0n, 6n, 0n),
    pxorXx(10n, 0n)
  );
  const a3 = xaAsm(
    xaSimdPvMul(a2, 10n, 10n, 8n),
    addRi(6n, 16n),
    subRi(1n, 16n),
    jmp((p + "_16")),
    label((p + "_rem")),
    cmpRi(1n, 0n),
    jcc("e", (p + "_done")),
    xorRr(0n, 0n)
  );
  const a4 = xaAsm(
    xaSimdStq(xaSimdStq(a3, 4n, 288n, 0n), 4n, 296n, 0n),
    xorRr(9n, 9n),
    label((p + "_cp")),
    movzxRm8(0n, 6n, 0n),
    movRr(10n, 4n),
    addRi(10n, 288n),
    addRr(10n, 9n),
    movMr8(10n, 0n, 0n),
    addRi(6n, 1n),
    addRi(9n, 1n),
    cmpRr(9n, 1n),
    jcc("b", (p + "_cp")),
    movdquXm(0n, 4n, 288n),
    pxorXx(10n, 0n)
  );
  return xaAsm(xaSimdPvMul(a4, 10n, 10n, 8n), label((p + "_done")));
}

/** Broadcast AES-256 round keys [rsp + 0..239] into zmm16..zmm30 (15 round keys). */
// local
function xaSimdZLoadRks(acc: unknown, r: unknown): unknown {
  if ((r > 14n)) {
    return acc;
  } else {
    return xaSimdZLoadRks(xaSimdZbcast(acc, (16n + r), 4n, (16n * r)), (r + 1n));
  }
}

/** Emit 14 AES-256 rounds on zmm0..zmm3 using zmm16..zmm30. */
// local
function xaSimdZEnc16Lp(acc: unknown, r: unknown): unknown {
  if ((r === 14n)) {
    return xaSimdZaesenc(xaSimdZaesenc(xaSimdZaesenc(xaSimdZaesenc(acc, 0n, 0n, 30n, true), 1n, 1n, 30n, true), 2n, 2n, 30n, true), 3n, 3n, 30n, true);
  } else {
    return xaSimdZEnc16Lp(xaSimdZaesenc(xaSimdZaesenc(xaSimdZaesenc(xaSimdZaesenc(acc, 0n, 0n, (16n + r), null), 1n, 1n, (16n + r), null), 2n, 2n, (16n + r), null), 3n, 3n, (16n + r), null), (r + 1n));
  }
}

// local
function xaSimdZEnc16(acc: unknown): unknown {
  return xaSimdZEnc16Lp(xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(acc, 0n, 0n, 16n), 1n, 1n, 16n), 2n, 2n, 16n), 3n, 3n, 16n), 1n);
}

/** Emit CTR-LE pass over `rcx` bytes from `rsi` -> `rdi` using counter in `xmm11` (ZMM 16-block when flags&64, else 4-block AES-NI). */
// local
function xaSimdSivCtr(acc: unknown, p: unknown): unknown {
  const a0 = xaAsm(
    xaSimdLdq(xaSimdLdq(acc, 0n, 4n, 464n), 0n, 0n, 72n),
    testRi(0n, 64n),
    jcc("e", (p + "_a4")),
    cmpRi(1n, 256n),
    jcc("b", (p + "_a4")),
    movdquMx(4n, 288n, 11n)
  );
  const a1 = xaSimdZLoadRks(a0, 0n);
  const a2 = xaSimdZld(xaSimdStoreU32s(xaSimdZbcast(a1, 13n, 4n, 288n), 0n, 480n, [0n, 0n, 0n, 0n, 1n, 0n, 0n, 0n, 2n, 0n, 0n, 0n, 3n, 0n, 0n, 0n]), 14n, 4n, 480n);
  const a3 = xaSimdZbcast(xaSimdStoreU32s(xaSimdZaddd(a2, 13n, 13n, 14n), 0n, 480n, [4n, 0n, 0n, 0n]), 15n, 4n, 480n);
  const a4 = xaAsm(a3, label((p + "_z16")), cmpRi(1n, 256n), jcc("b", (p + "_zdn")));
  const a5 = xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(xaSimdZxor(xaSimdZxor(a4, 14n, 14n, 14n), 0n, 13n, 14n), 1n, 0n, 15n), 2n, 1n, 15n), 3n, 2n, 15n), 13n, 3n, 15n);
  const a6 = xaSimdZEnc16(a5);
  const a7 = xaSimdZst(xaSimdZxorm(xaSimdZst(xaSimdZxorm(xaSimdZst(xaSimdZxorm(xaSimdZst(xaSimdZxorm(a6, 0n, 0n, 6n, 0n), 7n, 0n, 0n), 1n, 1n, 6n, 64n), 7n, 64n, 1n), 2n, 2n, 6n, 128n), 7n, 128n, 2n), 3n, 3n, 6n, 192n), 7n, 192n, 3n);
  const a8 = xaAsm(
    xaSimdVzeroupper(xaSimdZeroHiZmms(xaAsm(a7, addRi(6n, 256n), addRi(7n, 256n), subRi(1n, 256n), jmp((p + "_z16")), label((p + "_zdn"))), 16n, 30n)),
    movdqaXx(11n, 13n)
  );
  const a9 = xaAsm(
    a8,
    label((p + "_a4")),
    movdquXm(5n, 4n, 448n),
    label((p + "_64")),
    cmpRi(1n, 64n),
    jcc("b", (p + "_16")),
    movdqaXx(0n, 11n)
  );
  const a10 = xaSimdPaddd(xaAsm(
    xaSimdPaddd(xaAsm(xaSimdPaddd(xaAsm(xaSimdPaddd(a9, 11n, 5n), movdqaXx(1n, 11n)), 11n, 5n), movdqaXx(2n, 11n)), 11n, 5n),
    movdqaXx(3n, 11n)
  ), 11n, 5n);
  const a11 = xaAsm(
    xaSimdEnc4(a10),
    movdquXm(4n, 6n, 0n),
    pxorXx(0n, 4n),
    movdquMx(7n, 0n, 0n),
    movdquXm(4n, 6n, 16n),
    pxorXx(1n, 4n),
    movdquMx(7n, 16n, 1n),
    movdquXm(4n, 6n, 32n),
    pxorXx(2n, 4n),
    movdquMx(7n, 32n, 2n),
    movdquXm(4n, 6n, 48n),
    pxorXx(3n, 4n),
    movdquMx(7n, 48n, 3n),
    addRi(6n, 64n),
    addRi(7n, 64n),
    subRi(1n, 64n),
    jmp((p + "_64")),
    label((p + "_16")),
    cmpRi(1n, 16n),
    jcc("b", (p + "_rem")),
    movdqaXx(0n, 11n)
  );
  const a12 = xaAsm(
    xaSimdEnc1(xaSimdPaddd(a11, 11n, 5n), 0n),
    movdquXm(4n, 6n, 0n),
    pxorXx(0n, 4n),
    movdquMx(7n, 0n, 0n),
    addRi(6n, 16n),
    addRi(7n, 16n),
    subRi(1n, 16n),
    jmp((p + "_16")),
    label((p + "_rem")),
    cmpRi(1n, 0n),
    jcc("e", (p + "_done")),
    movdqaXx(0n, 11n)
  );
  const a13 = xaAsm(
    xaSimdEnc1(a12, 0n),
    movdquMx(4n, 288n, 0n),
    xorRr(9n, 9n),
    label((p + "_cp")),
    movzxRm8(0n, 6n, 0n),
    movRr(10n, 4n),
    addRi(10n, 288n),
    addRr(10n, 9n),
    movzxRm8(2n, 10n, 0n),
    xorRr(0n, 2n),
    movMr8(7n, 0n, 0n),
    addRi(6n, 1n),
    addRi(7n, 1n),
    addRi(9n, 1n),
    cmpRr(9n, 1n),
    jcc("b", (p + "_cp")),
    label((p + "_done"))
  );
  return a13;
}

/** Derive auth_key ([rsp+240], xmm8) and enc_key ([rsp+256..287]) from key_gen_key + nonce, then expand enc_key and H^1..H^4. */
// local
function xaSimdSivSetup(acc: unknown): unknown {
  const a0 = xaSimdStq(xaAsm(acc, label("rt_aead_aes256_gcm_siv_hw"), push(3n), push(5n), push(14n), subRi(4n, 1120n)), 4n, 464n, 7n);
  const a1 = xaSimdAes256Expand(xaSimdLdq(a0, 7n, 7n, 0n), 7n, 0n);
  const a2 = xaAsm(
    xaSimdLdq(xaSimdLdq(a1, 0n, 4n, 464n), 6n, 0n, 8n),
    xorRr(0n, 0n),
    movMr32(4n, 288n, 0n),
    movRm32(0n, 6n, 0n),
    movMr32(4n, 292n, 0n),
    movRm32(0n, 6n, 4n),
    movMr32(4n, 296n, 0n),
    movRm32(0n, 6n, 8n),
    movMr32(4n, 300n, 0n)
  );
  const a3 = xaAsm(
    xaSimdStoreU32s(a2, 0n, 448n, [1n, 0n, 0n, 0n]),
    movdquXm(5n, 4n, 448n),
    movdquXm(0n, 4n, 288n),
    movdqaXx(1n, 0n)
  );
  const a4 = xaSimdPaddd(xaAsm(xaSimdPaddd(xaAsm(xaSimdPaddd(a3, 1n, 5n), movdqaXx(2n, 1n)), 2n, 5n), movdqaXx(3n, 2n)), 3n, 5n);
  const a5 = xaSimdPaddd(xaAsm(xaSimdPaddd(xaAsm(a4, movdqaXx(8n, 3n)), 8n, 5n), movdqaXx(9n, 8n)), 9n, 5n);
  const a6 = xaSimdEnc1(xaSimdEnc1(xaSimdEnc4(a5), 8n), 9n);
  const a7 = xaAsm(
    xaSimdPunpcklqdq(xaSimdPunpcklqdq(xaSimdPunpcklqdq(a6, 0n, 1n), 2n, 3n), 8n, 9n),
    movdquMx(4n, 240n, 0n),
    movdquMx(4n, 256n, 2n),
    movdquMx(4n, 272n, 8n)
  );
  const a8 = xaSimdAes256Expand(a7, 4n, 256n);
  const a9 = xaAsm(
    xaSimdStoreU32s(a8, 0n, 304n, [0n, -1040187392n, 0n, 0n]),
    movdquXm(7n, 4n, 304n),
    movdquXm(8n, 4n, 240n),
    movdquMx(4n, 320n, 8n),
    pshufdXxi(0n, 8n, 78n),
    pxorXx(0n, 8n),
    movdquMx(4n, 384n, 0n)
  );
  const a10 = xaAsm(
    xaSimdPvMul(a9, 9n, 8n, 8n),
    movdquMx(4n, 336n, 9n),
    pshufdXxi(0n, 9n, 78n),
    pxorXx(0n, 9n),
    movdquMx(4n, 400n, 0n)
  );
  const a11 = xaAsm(
    xaSimdPvMul(a10, 9n, 9n, 8n),
    movdquMx(4n, 352n, 9n),
    pshufdXxi(0n, 9n, 78n),
    pxorXx(0n, 9n),
    movdquMx(4n, 416n, 0n)
  );
  const a12 = xaAsm(
    xaSimdPvMul(a11, 9n, 9n, 8n),
    movdquMx(4n, 368n, 9n),
    pshufdXxi(0n, 9n, 78n),
    pxorXx(0n, 9n),
    movdquMx(4n, 432n, 0n)
  );
  return xaAsm(a12, pxorXx(10n, 10n));
}

/** Finalize POLYVAL length block, XOR nonce, mask bit 127, and encrypt under rk_enc into xmm10. */
// local
function xaSimdSivTag(acc: unknown): unknown {
  const a0 = xaSimdLdq(xaSimdLdq(xaSimdLdq(acc, 0n, 4n, 464n), 8n, 0n, 24n), 9n, 0n, 40n);
  const a1 = xaAsm(a0, shlRi(8n, 3n), shlRi(9n, 3n));
  const a2 = xaAsm(xaSimdStq(xaSimdStq(a1, 4n, 288n, 8n), 4n, 296n, 9n), movdquXm(0n, 4n, 288n), pxorXx(10n, 0n));
  const a3 = xaSimdPvMul(a2, 10n, 10n, 8n);
  const a4 = xaAsm(
    xaSimdLdq(xaSimdLdq(a3, 0n, 4n, 464n), 6n, 0n, 8n),
    movRm(8n, 6n, 0n),
    movMr(4n, 288n, 8n),
    movRm32(8n, 6n, 8n),
    movMr(4n, 296n, 8n),
    movdquXm(0n, 4n, 288n),
    pxorXx(10n, 0n)
  );
  const a5 = xaSimdPand(xaAsm(xaSimdStoreU32s(a4, 0n, 288n, [-1n, -1n, -1n, 2147483647n]), movdquXm(0n, 4n, 288n)), 10n, 0n);
  return xaSimdEnc1(a5, 10n);
}

/** Emit `rt_aead_aes256_gcm_siv_hw(rdi = ctx) -> rax = 1 ok / 0 tag mismatch`. */
// local
function xaRtAeadSivOnto(acc: unknown): unknown {
  const a0 = xaSimdSivSetup(acc);
  const a1 = xaAsm(xaSimdLdq(xaSimdLdq(a0, 0n, 4n, 464n), 8n, 0n, 64n), testRr(8n, 8n), jcc("ne", ".Lsiv_open"));
  const a2 = xaSimdPvBuf(xaSimdLdq(xaSimdLdq(xaSimdLdq(a1, 0n, 4n, 464n), 6n, 0n, 16n), 1n, 0n, 24n), ".Lsiv_sa");
  const a3 = xaSimdPvBuf(xaSimdLdq(xaSimdLdq(xaSimdLdq(a2, 0n, 4n, 464n), 6n, 0n, 32n), 1n, 0n, 40n), ".Lsiv_sp");
  const a4 = xaAsm(xaSimdSivTag(a3), movRm(0n, 4n, 464n), movRm(2n, 0n, 56n), movdquMx(2n, 0n, 10n));
  const a5 = xaSimdPor(xaAsm(
    xaSimdStoreU32s(a4, 0n, 288n, [0n, 0n, 0n, -2147483648n]),
    movdqaXx(11n, 10n),
    movdquXm(0n, 4n, 288n)
  ), 11n, 0n);
  const a6 = xaSimdSivCtr(xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(a5, 0n, 4n, 464n), 6n, 0n, 32n), 1n, 0n, 40n), 7n, 0n, 48n), ".Lsiv_sc");
  const a7 = xaAsm(a6, movRi(8n, 1n), jmp(".Lsiv_exit"));
  const a8 = xaAsm(
    xaSimdLdq(xaSimdLdq(xaAsm(a7, label(".Lsiv_open")), 0n, 4n, 464n), 2n, 0n, 56n),
    movdquXm(11n, 2n, 0n)
  );
  const a9 = xaSimdPor(xaAsm(xaSimdStoreU32s(a8, 0n, 288n, [0n, 0n, 0n, -2147483648n]), movdquXm(0n, 4n, 288n)), 11n, 0n);
  const a10 = xaSimdSivCtr(xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(a9, 0n, 4n, 464n), 6n, 0n, 32n), 1n, 0n, 40n), 7n, 0n, 48n), ".Lsiv_oc");
  const a11 = xaSimdPvBuf(xaAsm(
    xaSimdLdq(xaSimdLdq(xaSimdLdq(a10, 0n, 4n, 464n), 6n, 0n, 16n), 1n, 0n, 24n),
    pxorXx(10n, 10n)
  ), ".Lsiv_oa");
  const a12 = xaSimdPvBuf(xaSimdLdq(xaSimdLdq(xaSimdLdq(a11, 0n, 4n, 464n), 6n, 0n, 48n), 1n, 0n, 40n), ".Lsiv_op");
  const a13 = xaAsm(
    xaSimdSivTag(a12),
    movdquMx(4n, 288n, 10n),
    movRm(0n, 4n, 464n),
    movRm(2n, 0n, 56n),
    movRm(14n, 4n, 288n),
    movRm(3n, 4n, 296n)
  );
  const a14 = xaAsm(
    xaSimdXorqM(xaSimdXorqM(a13, 14n, 2n, 0n), 3n, 2n, 8n),
    movRi(8n, 1n),
    orRr(14n, 3n),
    jcc("e", ".Lsiv_exit")
  );
  const a15 = xaAsm(xaSimdLdq(xaSimdLdq(a14, 1n, 0n, 40n), 7n, 0n, 48n), xorRr(0n, 0n));
  const a16 = xaAsm(xaSimdEmit(a15, [243n, 170n]), xorRr(8n, 8n), label(".Lsiv_exit"));
  const a17 = xaSimdZeroXmms(xaSimdWipe16(xaAsm(a16, pxorXx(1n, 1n)), 0n, 70n), 0n);
  return xaAsm(
    a17,
    movRr(0n, 8n),
    xorRr(11n, 11n),
    xorRr(10n, 10n),
    xorRr(9n, 9n),
    xorRr(8n, 8n),
    xorRr(2n, 2n),
    xorRr(1n, 1n),
    xorRr(6n, 6n),
    xorRr(7n, 7n),
    addRi(4n, 1120n),
    pop(14n),
    pop(5n),
    pop(3n),
    ret()
  );
}

/** Copy `n` 16-byte blocks from `[src-base + src-off]` to `[dst-base + dst-off]` via xmm15 (legacy SSE only). */
export function xaAeadGcmCopy16(acc: unknown, dstBase: unknown, dstOff: unknown, srcBase: unknown, srcOff: unknown, n: unknown): unknown {
  if ((n === 0n)) {
    return acc;
  } else {
    return xaAeadGcmCopy16(xaAsm(acc, movdquXm(15n, srcBase, srcOff), movdquMx(dstBase, dstOff, 15n)), dstBase, (dstOff + 16n), srcBase, (srcOff + 16n), (n - 1n));
  }
}

/** Emit `vpclmulqdq zmm_dst, zmm_a, [base + disp], imm8` (512-bit EVEX, disp8*64 compressed). */
// local
function xaSimdZclmulM(acc: unknown, dst: unknown, a: unknown, base: unknown, disp: unknown, imm: unknown): unknown {
  return xaSimdEvm(acc, 2n, 1n, 3n, 0n, a, 68n, dst, base, disp, 64n, imm);
}

/** Emit `vinserti32x4 zmm_dst, zmm_src, [rsp + off], imm8`. */
// local
function xaSimdZinsM(acc: unknown, dst: unknown, src: unknown, off: unknown, imm: unknown): unknown {
  return xaSimdEvm(acc, 2n, 1n, 3n, 0n, src, 56n, dst, 4n, off, 16n, imm);
}

/**
 * Store Q quad `reg` to `[base + qoff]` and its Karatsuba middle `vpshufd(reg, 0x4E) ^ reg` to `[base + qkoff]`
 * (temporary zmm12).
 */
// local
function xaSimdZstQQk(acc: unknown, base: unknown, qoff: unknown, qkoff: unknown, reg: unknown): unknown {
  return xaSimdZst(xaSimdZxor(xaSimdZpshufd(xaSimdZst(acc, base, qoff, reg), 12n, reg, 78n), 12n, 12n, reg), base, qkoff, 12n);
}

/** Reduce `[lo, hi, mid]` lane-wise with the reduction constant at `[rsp + 1472]` into `hi` (temporary `t`). */
// local
function xaSimdGcmZreduce(acc: unknown, lo: unknown, hi: unknown, mid: unknown, t: unknown): unknown {
  const a0 = xaSimdZsrldq(xaSimdZslldq(acc, t, mid, 8n), mid, mid, 8n);
  const a1 = xaSimdZclmulM(xaSimdZxor(xaSimdZxor(a0, lo, lo, t), hi, hi, mid), t, lo, 4n, 1472n, 0n);
  const a2 = xaSimdZclmulM(xaSimdZxor(xaSimdZpshufd(a1, lo, lo, 78n), lo, lo, t), t, lo, 4n, 1472n, 0n);
  return xaSimdZtern(xaSimdZpshufd(a2, lo, lo, 78n), hi, lo, t, 150n);
}

/** Lane-wise GF(2^128) product `dst = a * h` reduced mod GCM polynomial at `[rsp + 1472]` (`a`, `h` preserved). */
// local
function xaSimdGcmZmulr(acc: unknown, dst: unknown, a: unknown, h: unknown, lo: unknown, mid: unknown, t: unknown): unknown {
  const a0 = xaSimdZclmul(xaSimdZclmul(xaSimdZclmul(xaSimdZclmul(acc, lo, a, h, 0n), dst, a, h, 17n), mid, a, h, 1n), t, a, h, 16n);
  return xaSimdGcmZreduce(xaSimdZxor(a0, mid, mid, t), lo, dst, mid, t);
}

/**
 * Compute H power quads Q0..Q7 (H^16'..H^1', H^32'..H^17') and their Karatsuba middles Qk0..Qk7 into `[base + 448..1471]`,
 * reading H^1'..H^4' from `[rsp + 320..383]` and the broadcast reduction poly from `[rsp + 1472]`. Leaves Q0..Q3 in
 * zmm8, zmm4, zmm2, zmm0.
 */
export function xaAeadGcmZhpowTo(acc: unknown, base: unknown): unknown {
  const a0 = xaSimdZinsM(xaSimdZinsM(xaSimdZinsM(xaSimdZbcast(acc, 0n, 4n, 368n), 0n, 0n, 352n, 1n), 0n, 0n, 336n, 2n), 0n, 0n, 320n, 3n);
  const a1 = xaSimdGcmZmulr(xaSimdZbcast(a0, 1n, 4n, 368n), 2n, 0n, 1n, 3n, 5n, 6n);
  const a2 = xaSimdGcmZmulr(xaSimdGcmZmulr(xaSimdZshuf64(a1, 3n, 2n, 2n, 0n), 4n, 0n, 3n, 5n, 6n, 7n), 8n, 2n, 3n, 9n, 12n, 14n);
  const a3 = xaSimdGcmZmulr(xaSimdGcmZmulr(xaSimdZshuf64(a2, 15n, 8n, 8n, 0n), 1n, 8n, 15n, 3n, 5n, 6n), 7n, 4n, 15n, 9n, 12n, 14n);
  const a4 = xaSimdGcmZmulr(xaSimdGcmZmulr(a3, 3n, 2n, 15n, 5n, 6n, 9n), 5n, 0n, 15n, 6n, 12n, 14n);
  const a5 = xaSimdZstQQk(xaSimdZstQQk(xaSimdZstQQk(xaSimdZstQQk(a4, base, 960n, 448n, 8n), base, 1024n, 512n, 4n), base, 1088n, 576n, 2n), base, 1152n, 640n, 0n);
  return xaSimdZstQQk(xaSimdZstQQk(xaSimdZstQQk(xaSimdZstQQk(a5, base, 1216n, 704n, 1n), base, 1280n, 768n, 7n), base, 1344n, 832n, 3n), base, 1408n, 896n, 5n);
}

/** Emit `vpclmulqdq zmm_dst, zmm_src, h, imm` where `h` is either a zmm register (`reg >= 0`) or `[r10 + off]` (`reg < 0`). */
// local
function xaSimdZclmulQ(acc: unknown, dst: unknown, src: unknown, hreg: unknown, qoff: unknown, imm: unknown): unknown {
  if ((hreg >= 0n)) {
    return xaSimdZclmul(acc, dst, src, hreg, imm);
  } else {
    return xaSimdZclmulM(acc, dst, src, 10n, qoff, imm);
  }
}

/**
 * Paired 2-quad 3-vpclmulqdq Karatsuba ZMM GHASH accumulator for quads `(j, j + 1)`: folds both products into
 * lo zmm8, hi zmm9, and Karatsuba middle zmm14 using 3-input `vpternlogq` (0x96) and direct memory operands for
 * Q / Qk (AES-128 Q0..Q3 stay in zmm27..zmm30; `first` initializes zmm8/zmm9/zmm14; `cA`/`cB` consumed).
 */
export function xaAeadGcmZghashKPair(acc: unknown, j: unknown, first: unknown, nr: unknown, q: unknown, qk: unknown, xin: unknown): unknown {
  const ca = (4n + j);
  const cb = (5n + j);
  const regP = (al_bool((nr === 10n)) && al_bool((q === 960n)));
  const ha = (al_truthy(regP) ? (27n + j) : -1n);
  const hb = (al_truthy(regP) ? (28n + j) : -1n);
  const qa = (q + (64n * j));
  const qb = (qa + 64n);
  const qka = (qk + (64n * j));
  const qkb = (qka + 64n);
  const a0 = xaSimdZ3(xaSimdZ3(acc, 2n, 0n, 0n, ca, ca, 31n, -1n), 2n, 0n, 0n, cb, cb, 31n, -1n);
  const a1 = ((al_truthy(xin) && (j === 0n)) ? xaSimdZxor(a0, ca, ca, 10n) : a0);
  const a2 = (
    al_truthy(first)
      ? xaSimdZxor(xaSimdZclmulQ(xaSimdZclmulQ(a1, 8n, ca, ha, qa, 0n), 12n, cb, hb, qb, 0n), 8n, 8n, 12n)
      : xaSimdZtern(xaSimdZclmulQ(xaSimdZclmulQ(a1, 11n, ca, ha, qa, 0n), 12n, cb, hb, qb, 0n), 8n, 11n, 12n, 150n)
  );
  const a3 = (
    al_truthy(first)
      ? xaSimdZxor(xaSimdZclmulQ(xaSimdZclmulQ(a2, 9n, ca, ha, qa, 17n), 12n, cb, hb, qb, 17n), 9n, 9n, 12n)
      : xaSimdZtern(xaSimdZclmulQ(xaSimdZclmulQ(a2, 11n, ca, ha, qa, 17n), 12n, cb, hb, qb, 17n), 9n, 11n, 12n, 150n)
  );
  const a4 = xaSimdZxor(xaSimdZxor(xaSimdZpshufd(xaSimdZpshufd(a3, 11n, ca, 78n), 12n, cb, 78n), ca, ca, 11n), cb, cb, 12n);
  if (al_truthy(first)) {
    return xaSimdZxor(xaSimdZclmulM(xaSimdZclmulM(a4, 14n, ca, 10n, qka, 0n), 12n, cb, 10n, qkb, 0n), 14n, 14n, 12n);
  } else {
    return xaSimdZtern(xaSimdZclmulM(xaSimdZclmulM(a4, 11n, ca, 10n, qka, 0n), 12n, cb, 10n, qkb, 0n), 14n, 11n, 12n, 150n);
  }
}

/** Emit AES rounds `r..nr` in parallel across `n` quads (`zmm0 .. zmm(n-1)`) using `zmm(16 + r)`. */
// local
function xaSimdZrndN(acc: unknown, n: unknown, r: unknown, nr: unknown): unknown {
  const k = (16n + r);
  const m = ((r === 0n) ? 1n : 2n);
  const o = ((r === 0n) ? 239n : ((r === nr) ? 221n : 220n));
  const a0 = xaSimdZ3(acc, m, 0n, o, 0n, 0n, k, -1n);
  const a1 = ((n >= 2n) ? xaSimdZ3(a0, m, 0n, o, 1n, 1n, k, -1n) : a0);
  const a2 = ((n >= 3n) ? xaSimdZ3(a1, m, 0n, o, 2n, 2n, k, -1n) : a1);
  if ((r === nr)) {
    return a2;
  } else {
    return xaSimdZrndN(a2, n, (r + 1n), nr);
  }
}

/**
 * Single-quad 3-vpclmulqdq Karatsuba ZMM GHASH accumulator for `reg` against Q(qidx) (qidx=1..3 -> Q1..Q3);
 * `xin`: 0=none, 1=fold xmm10 into lane 0, 2=fold xmm10 into lane 1. `first`: init or XOR-add into zmm8/9/14.
 */
// local
function xaSimdZghashQ(acc: unknown, reg: unknown, qidx: unknown, first: unknown, nr: unknown, xin: unknown): unknown {
  const h = ((nr === 10n) ? (27n + qidx) : -1n);
  const qo = (960n + (64n * qidx));
  const qko = (448n + (64n * qidx));
  const a0 = xaSimdZ3(acc, 2n, 0n, 0n, reg, reg, 31n, -1n);
  const a1 = ((xin === 1n) ? xaSimdZxor(a0, reg, reg, 10n) : ((xin === 2n) ? xaSimdZxor(xaSimdEv(xaSimdZxor(a0, 11n, 11n, 11n), 2n, 1n, 3n, 0n, 11n, 56n, 11n, 10n, 1n), reg, reg, 11n) : a0));
  const a2 = (
    al_truthy(first)
      ? xaSimdZclmulQ(a1, 8n, reg, h, qo, 0n)
      : xaSimdZxor(xaSimdZclmulQ(a1, 11n, reg, h, qo, 0n), 8n, 8n, 11n)
  );
  const a3 = (
    al_truthy(first)
      ? xaSimdZclmulQ(a2, 9n, reg, h, qo, 17n)
      : xaSimdZxor(xaSimdZclmulQ(a2, 11n, reg, h, qo, 17n), 9n, 9n, 11n)
  );
  const a4 = xaSimdZxor(xaSimdZpshufd(a3, 11n, reg, 78n), reg, reg, 11n);
  if (al_truthy(first)) {
    return xaSimdZclmulM(a4, 14n, reg, 10n, qko, 0n);
  } else {
    return xaSimdZxor(xaSimdZclmulM(a4, 11n, reg, 10n, qko, 0n), 14n, 14n, 11n);
  }
}

/** Finish Karatsuba `zmm14 ^= zmm8 ^ zmm9`, reduce 4 lanes with `[rsp + 1472]`, and fold into xmm10 (zeroing upper 384 bits). */
// local
function xaSimdZghashFin(acc: unknown): unknown {
  const a0 = xaSimdZtern(acc, 14n, 8n, 9n, 150n);
  const a1 = xaSimdZxor(xaSimdZxor(xaSimdZsrldq(xaSimdZslldq(a0, 12n, 14n, 8n), 14n, 14n, 8n), 8n, 8n, 12n), 9n, 9n, 14n);
  const a2 = xaSimdZxor(xaSimdZpshufd(xaSimdEvm(a1, 2n, 1n, 3n, 0n, 8n, 68n, 12n, 4n, 1472n, 64n, 0n), 8n, 8n, 78n), 8n, 8n, 12n);
  const a3 = xaSimdZtern(xaSimdZpshufd(xaSimdEvm(a2, 2n, 1n, 3n, 0n, 8n, 68n, 12n, 4n, 1472n, 64n, 0n), 8n, 8n, 78n), 9n, 8n, 12n, 150n);
  const a4 = xaSimdVpxorq(xaSimdEv(a3, 2n, 1n, 3n, 1n, 0n, 59n, 9n, 12n, 1n), 1n, 9n, 9n, 12n);
  return xaSimdVpxorq(xaSimdYext32x4(a4, 12n, 9n, 1n), 0n, 10n, 9n, 12n);
}

/** Emit AES rounds `r..nr` on `zmm0..zmm2` stitched with forward GHASH instruction list `g` (`k` insns/round). */
// local
function xaSimdZrnd3Stitch(acc: unknown, r: unknown, nr: unknown, g: unknown, k: unknown): unknown {
  const m = ((r === 0n) ? 1n : 2n);
  const o = ((r === 0n) ? 239n : ((r === nr) ? 221n : 220n));
  const rk = (16n + r);
  const a0 = xaSimdZ3(xaSimdZ3(xaSimdZ3(acc, m, 0n, o, 0n, 0n, rk, -1n), m, 0n, o, 1n, 1n, rk, -1n), m, 0n, o, 2n, 2n, rk, -1n);
  const pr = xaSimdPushN(a0, g, k);
  if ((r === nr)) {
    return head(xaSimdPushN(head(pr), tail(pr), 1000000n));
  } else {
    return xaSimdZrnd3Stitch(head(pr), (r + 1n), nr, tail(pr), k);
  }
}

/**
 * Drain 176 B (11 blocks = 48+64+64 B, e.g. 1,200 B QUIC/TLS MTU) in one 3-quad VAES pass + single GHASH reduction.
 * When `pre-g` is non-nil (stitched from `_zf2` seal flush), overlaps `pre-g` with the 3-quad VAES rounds!
 */
// local
function xaSimdZtail11Core(acc: unknown, nr: unknown, lp: unknown, jp: unknown, preG: unknown): unknown {
  const a1 = xaSimdZ3(acc, 2n, 0n, 0n, 0n, 13n, 31n, -1n);
  const a2 = xaSimdZaddd(xaSimdZbcast(xaSimdStoreU32s(a1, 0n, 256n, [3n, 0n, 0n, 0n]), 11n, 4n, 256n), 13n, 13n, 11n);
  const a3 = xaSimdZaddd(xaSimdZ3(xaSimdZaddd(xaSimdZ3(a2, 2n, 0n, 0n, 1n, 13n, 31n, -1n), 13n, 13n, 15n), 2n, 0n, 0n, 2n, 13n, 31n, -1n), 13n, 13n, 15n);
  const a4 = (
    (preG === null)
      ? xaSimdZrndN(a3, 3n, 0n, nr)
      : (() => {
        const gl = reverse(preG);
        return xaSimdZrnd3Stitch(a3, 0n, nr, gl, al_div((al_len(gl) + nr), (nr + 1n)));
      })()
  );
  const a5 = xaSimdYst64(xaSimdVpxorq(xaSimdYld64(a4, 4n, 6n, 0n), 1n, 12n, 0n, 4n), 2n, 0n, 12n);
  const a6 = xaSimdXst64(xaSimdVpxorq(xaSimdXld64(xaSimdEv(a5, 2n, 1n, 3n, 0n, 0n, 57n, 0n, 11n, 2n), 5n, 6n, 32n), 0n, 14n, 11n, 5n), 2n, 32n, 14n);
  const a7 = xaSimdZst(xaSimdZxor(xaSimdZld(a6, 6n, 6n, 48n), 1n, 1n, 6n), 2n, 48n, 1n);
  const a8 = xaAsm(
    xaSimdZst(xaSimdZxor(xaSimdZld(a7, 7n, 6n, 112n), 2n, 2n, 7n), 2n, 112n, 2n),
    cmpRi(9n, 0n),
    jcc("ne", (lp + "_zt11h"))
  );
  const a9 = xaAsm(
    xaSimdVmovq64(xaSimdVmovq64(xaSimdVmovq64(xaSimdVmovq64(a8, 1n, 4n, 12n), 0n, 5n, 14n), 2n, 6n, 1n), 2n, 7n, 2n),
    label((lp + "_zt11h"))
  );
  const a10 = xaSimdEv(xaSimdEv(xaSimdYext32x4(xaSimdEv(xaSimdZxor(a9, 12n, 12n, 12n), 2n, 1n, 3n, 0n, 12n, 56n, 12n, 4n, 1n), 11n, 4n, 1n), 2n, 1n, 3n, 0n, 12n, 56n, 12n, 11n, 2n), 2n, 1n, 3n, 0n, 12n, 56n, 5n, 5n, 3n);
  const a11 = xaSimdZghashFin(xaSimdZghashQ(xaSimdZghashQ(xaSimdZghashQ(a10, 5n, 1n, true, nr, 2n), 6n, 2n, null, nr, 0n), 7n, 3n, null, nr, 0n));
  return xaAsm(a11, addRi(6n, 176n), addRi(2n, 176n), subRi(1n, 176n), jmp((jp + "_zt4")));
}

/** Exported stitched 11-block tail for `_zf2` seal flush (overlaps pending Q0..Q3 GHASH with the 176 B VAES rounds). */
export function xaAeadGcmZtail11Stitched(acc: unknown, nr: unknown, p: unknown, preG: unknown): unknown {
  return xaSimdZtail11Core(acc, nr, (p + "_sf"), p, preG);
}

/** Drain 176 B (11 blocks) when `rcx >= 176`, else branch to `_zt8`. */
// local
function xaSimdZtail11(acc: unknown, nr: unknown, p: unknown): unknown {
  return xaSimdZtail11Core(xaAsm(acc, cmpRi(1n, 176n), jcc("b", (p + "_zt8"))), nr, p, p, null);
}

/** Drain 64..255 B remainders inside AVX-512 GCM (`176 B` 11-block, `128 B` 8-block, `64 B` 4-block) before `zexit`. */
export function xaAeadGcmZtail(acc: unknown, nr: unknown, p: unknown): unknown {
  const a0 = xaAsm(xaSimdZtail11(acc, nr, p), label((p + "_zt8")), cmpRi(1n, 128n), jcc("b", (p + "_zt4")));
  const a1 = xaSimdZaddd(xaSimdZ3(xaSimdZaddd(xaSimdZ3(a0, 2n, 0n, 0n, 0n, 13n, 31n, -1n), 13n, 13n, 15n), 2n, 0n, 0n, 1n, 13n, 31n, -1n), 13n, 13n, 15n);
  const a2 = xaSimdZrndN(a1, 2n, 0n, nr);
  const a3 = xaSimdZst(xaSimdZxor(xaSimdZld(a2, 6n, 6n, 0n), 0n, 0n, 6n), 2n, 0n, 0n);
  const a4 = xaAsm(
    xaSimdZst(xaSimdZxor(xaSimdZld(a3, 7n, 6n, 64n), 1n, 1n, 7n), 2n, 64n, 1n),
    cmpRi(9n, 0n),
    jcc("ne", (p + "_zt8h"))
  );
  const a5 = xaAsm(xaSimdVmovq64(xaSimdVmovq64(a4, 2n, 6n, 0n), 2n, 7n, 1n), label((p + "_zt8h")));
  const a6 = xaAsm(
    xaSimdZghashFin(xaSimdZghashQ(xaSimdZghashQ(a5, 6n, 2n, true, nr, 1n), 7n, 3n, null, nr, 0n)),
    addRi(6n, 128n),
    addRi(2n, 128n),
    subRi(1n, 128n),
    label((p + "_zt4")),
    cmpRi(1n, 64n),
    jcc("b", (p + "_zt_done"))
  );
  const a7 = xaSimdZrndN(xaSimdZaddd(xaSimdZ3(a6, 2n, 0n, 0n, 0n, 13n, 31n, -1n), 13n, 13n, 15n), 1n, 0n, nr);
  const a8 = xaAsm(
    xaSimdZst(xaSimdZxor(xaSimdZld(a7, 4n, 6n, 0n), 0n, 0n, 4n), 2n, 0n, 0n),
    cmpRi(9n, 0n),
    jcc("ne", (p + "_zt4h"))
  );
  const a9 = xaAsm(xaSimdVmovq64(a8, 2n, 4n, 0n), label((p + "_zt4h")));
  return xaAsm(
    xaSimdZghashFin(xaSimdZghashQ(a9, 4n, 3n, true, nr, 1n)),
    addRi(6n, 64n),
    addRi(2n, 64n),
    subRi(1n, 64n),
    label((p + "_zt_done"))
  );
}

/** Keccak rho rotation count of lane i = x + 5y. */
// local
function xaSimdKkRho(i: unknown): unknown {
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

/** Load lanes i..24 into xmm(i..24) from [base + 8*i] via EVEX vmovq. */
// local
function xaSimdKkLoad(acc: unknown, base: unknown, i: unknown): unknown {
  if ((i > 24n)) {
    return acc;
  } else {
    return xaSimdKkLoad(xaSimdXldq(acc, i, base, (8n * i)), base, (i + 1n));
  }
}

/** Store lanes i..24 from xmm(i..24) to [base + 8*i] via EVEX vmovq. */
// local
function xaSimdKkStore(acc: unknown, base: unknown, i: unknown): unknown {
  if ((i > 24n)) {
    return acc;
  } else {
    return xaSimdKkStore(xaSimdXstq(acc, base, (8n * i), i), base, (i + 1n));
  }
}

/** Zero xmm(i..31) via 128-bit EVEX vpxorq (zeroes full 512-bit zmm registers without 512-bit transitions). */
// local
function xaSimdKkWipe(acc: unknown, i: unknown): unknown {
  if ((i > 31n)) {
    return acc;
  } else {
    return xaSimdKkWipe(xaSimdXxorq(acc, i, i, i), (i + 1n));
  }
}

/** Theta step 1: compute column parities C[x] in xmm(25+x) via 0-cycle vmovdqa64 + two vpternlogq(0x96). */
// local
function xaSimdKkThetaC(acc: unknown, x: unknown): unknown {
  if ((x > 4n)) {
    return acc;
  } else {
    const c = (25n + x);
    const a0 = xaSimdXmov64(acc, c, x);
    const a1 = xaSimdYtern(a0, 0n, c, (x + 5n), (x + 10n), 150n);
    const a2 = xaSimdYtern(a1, 0n, c, (x + 15n), (x + 20n), 150n);
    return xaSimdKkThetaC(a2, (x + 1n));
  }
}

/**
 * Theta step 2: compute D[0..4] in place into xmm29(D0), xmm25(D1), xmm26(D2), xmm27(D3), xmm28(D4) from C[0..4]
 * in xmm25..xmm29 using xmm30/xmm31 (5 independent vprolq+vpxorq pairs, 1 0c move).
 */
// local
function xaSimdKkThetaD(acc: unknown): unknown {
  const a0 = xaSimdXxorq(xaSimdXprolq(acc, 30n, 26n, 1n), 30n, 30n, 29n);
  const a1 = xaSimdXxorq(xaSimdXprolq(a0, 31n, 28n, 1n), 26n, 26n, 31n);
  const a2 = xaSimdXxorq(xaSimdXprolq(a1, 31n, 25n, 1n), 28n, 28n, 31n);
  const a3 = xaSimdXxorq(xaSimdXprolq(a2, 31n, 27n, 1n), 25n, 25n, 31n);
  const a4 = xaSimdXxorq(xaSimdXprolq(a3, 31n, 29n, 1n), 27n, 27n, 31n);
  return xaSimdXmov64(a4, 29n, 30n);
}

/** Register holding D[col] after xa-simd-kk-theta-d: D[0]=29, D[1]=25, D[2]=26, D[3]=27, D[4]=28. */
// local
function xaSimdKkDreg(lane: unknown): unknown {
  return nth(al_mod(lane, 5n), [29n, 25n, 26n, 27n, 28n]);
}

/** Fused Theta-XOR + Rho + Pi: walk the 24-cycle in reverse, interleaving vpxorq(FP0/3) and vprolq(FP1/2). */
// local
function xaSimdKkRhopiLp(acc: unknown, cyc: unknown): unknown {
  if ((tail(cyc) === null)) {
    return xaSimdXprolq(acc, head(cyc), 30n, 1n);
  } else {
    const dst = head(cyc);
    const src = head(tail(cyc));
    const a0 = xaSimdXxorq(acc, 31n, src, xaSimdKkDreg(src));
    return xaSimdKkRhopiLp(xaSimdXprolq(a0, dst, 31n, xaSimdKkRho(src)), tail(cyc));
  }
}

/** Apply D[0] to lane 0, save A[1]^D[1] in xmm30, then run fused Theta-XOR + Rho + Pi across lanes 1..24. */
// local
function xaSimdKkRhopi(acc: unknown): unknown {
  return xaSimdKkRhopiLp(xaSimdXxorq(xaSimdXxorq(acc, 0n, 0n, 29n), 30n, 1n, 25n), [
    1n,
    6n,
    9n,
    22n,
    14n,
    20n,
    2n,
    12n,
    13n,
    19n,
    23n,
    15n,
    4n,
    24n,
    21n,
    8n,
    16n,
    5n,
    3n,
    18n,
    17n,
    11n,
    7n,
    10n
  ]);
}

/**
 * Chi across rows y..4 using xmm30/31 scratch while overlapping next-round Theta C[0..4] (xmm25..29) on the fly:
 * row 0 + Iota seeds C[0..4], row 2 folds rows 1+2 via vpternlogq(0x96), row 4 folds rows 3+4.
 */
// local
function xaSimdKkChiFold(acc: unknown, x: unknown, r1: unknown, r2: unknown): unknown {
  if ((x > 4n)) {
    return acc;
  } else {
    return xaSimdKkChiFold(xaSimdYtern(acc, 0n, (25n + x), (r1 + x), (r2 + x), 150n), (x + 1n), r1, r2);
  }
}

// local
function xaSimdKkChiSeed(acc: unknown, x: unknown): unknown {
  if ((x > 4n)) {
    return acc;
  } else {
    return xaSimdKkChiSeed(xaSimdXmov64(acc, (25n + x), x), (x + 1n));
  }
}

// local
function xaSimdKkChi(acc: unknown, y: unknown, rcReg: unknown): unknown {
  if ((y > 4n)) {
    return acc;
  } else {
    const r0 = (5n * y);
    const r1 = (r0 + 1n);
    const r2 = (r0 + 2n);
    const r3 = (r0 + 3n);
    const r4 = (r0 + 4n);
    const a0 = xaSimdXmov64(xaSimdXmov64(acc, 30n, r0), 31n, r1);
    const a1 = xaSimdYtern(xaSimdYtern(xaSimdYtern(a0, 0n, r0, r1, r2, 210n), 0n, r1, r2, r3, 210n), 0n, r2, r3, r4, 210n);
    const a2 = xaSimdYtern(xaSimdYtern(a1, 0n, r3, r4, 30n, 210n), 0n, r4, 30n, 31n, 210n);
    const a3 = ((y === 0n) ? xaSimdKkChiSeed(xaAsm(xaSimdXxorq(xaSimdXldq(a2, 30n, rcReg, 0n), 0n, 0n, 30n), addRi(rcReg, 8n)), 0n) : ((y === 2n) ? xaSimdKkChiFold(a2, 0n, 5n, 10n) : ((y === 4n) ? xaSimdKkChiFold(a2, 0n, 15n, 20n) : a2)));
    return xaSimdKkChi(a3, (y + 1n), rcReg);
  }
}

/** Emit one AVX-512VL Keccak-f[1600] round assuming C[0..4] are already in xmm25..29; leaves next C[0..4] in xmm25..29. */
// local
function xaSimdKkRound(acc: unknown, rcReg: unknown): unknown {
  return xaSimdKkChi(xaSimdKkRhopi(xaSimdKkThetaD(acc)), 0n, rcReg);
}

/** Emit `rt_keccak1x_avx512(rdi = stp, rsi = rcp) -> rax = 1`: 24-round in-register AVX-512VL Keccak-f[1600]. */
// local
function xaRtKeccak1xAvx512Onto(acc: unknown): unknown {
  const a0 = xaAsm(
    xaSimdKkThetaC(xaSimdKkLoad(xaAsm(acc, label("rt_keccak1x_avx512")), 7n, 0n), 0n),
    movRi(1n, 24n),
    label(".Lkk1z_rnd")
  );
  const a1 = xaAsm(xaSimdKkRound(a0, 6n), subRi(1n, 1n), jcc("ne", ".Lkk1z_rnd"));
  const a2 = xaSimdKkWipe(xaSimdKkStore(a1, 7n, 0n), 0n);
  return xaAsm(a2, movRi(0n, 1n), ret());
}

/** XOR message lanes hi down to lo from [rsi + 8*k] into xmm(k) using scratch xmm30/xmm31 (strictly 8-byte loads). */
// local
function xaSimdKkXorLanes(acc: unknown, hi: unknown, lo: unknown): unknown {
  if ((hi < lo)) {
    return acc;
  } else {
    const tmp = (((hi & 1n) === 0n) ? 30n : 31n);
    return xaSimdKkXorLanes(xaSimdXxorq(xaSimdXldq(acc, tmp, 6n, (8n * hi)), hi, hi, tmp), (hi - 1n), lo);
  }
}

/**
 * Emit `rt_keccak1x_absorb_avx512(rdi = stp, rsi = mp, rdx = nblocks, rcx = rate, r8 = rcp) -> rax = 1/0`:
 * absorbs all nblocks full blocks of rate bytes (72/104/136/144/168) keeping xmm0..xmm24 live across blocks.
 */
// local
function xaRtKeccak1xAbsorbAvx512Onto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_keccak1x_absorb_avx512"),
    cmpRi(2n, 0n),
    jcc("e", ".Lkkab_z"),
    cmpRi(1n, 136n),
    jcc("e", ".Lkkab_ok"),
    cmpRi(1n, 168n),
    jcc("e", ".Lkkab_ok"),
    cmpRi(1n, 144n),
    jcc("e", ".Lkkab_ok"),
    cmpRi(1n, 104n),
    jcc("e", ".Lkkab_ok"),
    cmpRi(1n, 72n),
    jcc("e", ".Lkkab_ok"),
    xorRr(0n, 0n),
    ret(),
    label(".Lkkab_ok")
  );
  const a1 = xaAsm(
    xaSimdKkLoad(a0, 7n, 0n),
    label(".Lkkab_blk"),
    cmpRi(1n, 136n),
    jcc("e", ".Lkkab_x17"),
    cmpRi(1n, 168n),
    jcc("e", ".Lkkab_x21"),
    cmpRi(1n, 144n),
    jcc("e", ".Lkkab_x18"),
    cmpRi(1n, 104n),
    jcc("e", ".Lkkab_x13"),
    jmp(".Lkkab_x9"),
    label(".Lkkab_x21")
  );
  const a2 = xaAsm(xaSimdKkXorLanes(a1, 20n, 18n), label(".Lkkab_x18"));
  const a3 = xaAsm(xaSimdKkXorLanes(a2, 17n, 17n), label(".Lkkab_x17"));
  const a4 = xaAsm(xaSimdKkXorLanes(a3, 16n, 13n), label(".Lkkab_x13"));
  const a5 = xaAsm(xaSimdKkXorLanes(a4, 12n, 9n), label(".Lkkab_x9"));
  const a6 = xaAsm(
    xaSimdKkThetaC(xaSimdKkXorLanes(a5, 8n, 0n), 0n),
    addRr(6n, 1n),
    movRr(9n, 8n),
    movRi(10n, 12n),
    label(".Lkkab_rnd")
  );
  const a7 = xaAsm(
    xaSimdKkRound(xaSimdKkRound(a6, 9n), 9n),
    subRi(10n, 1n),
    jcc("ne", ".Lkkab_rnd"),
    subRi(2n, 1n),
    jcc("ne", ".Lkkab_blk")
  );
  const a8 = xaSimdKkWipe(xaSimdKkStore(a7, 7n, 0n), 0n);
  return xaAsm(a8, xorRr(9n, 9n), xorRr(10n, 10n), label(".Lkkab_z"), movRi(0n, 1n), ret());
}

/** EVEX.512 `vpermq zmm_dst, zmm_src, imm8` (per-256-bit-lane u64 permutation) and memory-folded `vpxorq`. */
// local
function xaSimdZpermq(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdEv(acc, 2n, 1n, 3n, 1n, 0n, 0n, dst, src, imm);
}

// local
function xaSimdZxormq(acc: unknown, dst: unknown, a: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdEvm(acc, 2n, 1n, 1n, 1n, a, 239n, dst, base, disp, 64n, -1n);
}

/** Half-step of interleaved 2-pair ZMM Argon2 GB: a += b + 2*lo32(a)*lo32(b); d = rotr(d ^ a, rot). */
// local
function xaSimdA2zHalf(acc: unknown, a0: unknown, b0: unknown, d0: unknown, a1: unknown, b1: unknown, d1: unknown, rot: unknown): unknown {
  const a = xaSimdP5Mulq(xaSimdP5Mulq(acc, 2n, 16n, a0, b0), 2n, 17n, a1, b1);
  const a_2 = xaSimdP5Addq(xaSimdP5Addq(a, 2n, a0, a0, b0), 2n, a1, a1, b1);
  const a_3 = xaSimdP5Addq(xaSimdP5Addq(a_2, 2n, 16n, 16n, 16n), 2n, 17n, 17n, 17n);
  const a_4 = xaSimdP5Addq(xaSimdP5Addq(a_3, 2n, a0, a0, 16n), 2n, a1, a1, 17n);
  const a_5 = xaSimdVpxorq(xaSimdVpxorq(a_4, 2n, d0, d0, a0), 2n, d1, d1, a1);
  return xaSimdYprorq(xaSimdYprorq(a_5, 2n, d0, d0, rot), 2n, d1, d1, rot);
}

/** One full interleaved 4-way ZMM GB over two 2-row/2-col pairs (a0..d0) and (a1..d1). */
// local
function xaSimdA2zGb2(acc: unknown, a0: unknown, b0: unknown, c0: unknown, d0: unknown, a1: unknown, b1: unknown, c1: unknown, d1: unknown): unknown {
  const a = xaSimdA2zHalf(acc, a0, b0, d0, a1, b1, d1, 32n);
  const a_2 = xaSimdA2zHalf(a, c0, d0, b0, c1, d1, b1, 24n);
  const a_3 = xaSimdA2zHalf(a_2, a0, b0, d0, a1, b1, d1, 16n);
  return xaSimdA2zHalf(a_3, c0, d0, b0, c1, d1, b1, 63n);
}

/** One full interleaved RFC 9106 P permutation over two 2-row/2-col ZMM quads (4 full rows or 4 full columns). */
// local
function xaSimdA2zP2(acc: unknown, a0: unknown, b0: unknown, c0: unknown, d0: unknown, a1: unknown, b1: unknown, c1: unknown, d1: unknown): unknown {
  const a = xaSimdA2zGb2(acc, a0, b0, c0, d0, a1, b1, c1, d1);
  const a_2 = xaSimdZpermq(xaSimdZpermq(a, b0, b0, 57n), b1, b1, 57n);
  const a_3 = xaSimdZpermq(xaSimdZpermq(a_2, c0, c0, 78n), c1, c1, 78n);
  const a_4 = xaSimdZpermq(xaSimdZpermq(a_3, d0, d0, 147n), d1, d1, 147n);
  const a_5 = xaSimdA2zGb2(a_4, a0, b0, c0, d0, a1, b1, c1, d1);
  const a_6 = xaSimdZpermq(xaSimdZpermq(a_5, b0, b0, 147n), b1, b1, 147n);
  const a_7 = xaSimdZpermq(xaSimdZpermq(a_6, c0, c0, 78n), c1, c1, 78n);
  return xaSimdZpermq(xaSimdZpermq(a_7, d0, d0, 57n), d1, d1, 57n);
}

/** Load R = prev ^ ref for row-pairs k..3 into [rsp + 256k] and pack into zmm(4k..4k+3). */
// local
function xaSimdA2zLoad(acc: unknown, k: unknown): unknown {
  if ((k === 4n)) {
    return acc;
  } else {
    const off = (k * 256n);
    const z = (k * 4n);
    const a = xaSimdZst(xaSimdZxormq(xaSimdZld(acc, 16n, 6n, off), 16n, 16n, 2n, off), 4n, off, 16n);
    const a_2 = xaSimdZst(xaSimdZxormq(xaSimdZld(a, 17n, 6n, (off + 64n)), 17n, 17n, 2n, (off + 64n)), 4n, (off + 64n), 17n);
    const a_3 = xaSimdZst(xaSimdZxormq(xaSimdZld(a_2, 18n, 6n, (off + 128n)), 18n, 18n, 2n, (off + 128n)), 4n, (off + 128n), 18n);
    const a_4 = xaSimdZst(xaSimdZxormq(xaSimdZld(a_3, 19n, 6n, (off + 192n)), 19n, 19n, 2n, (off + 192n)), 4n, (off + 192n), 19n);
    const a_5 = xaSimdZshuf64(xaSimdZshuf64(a_4, z, 16n, 18n, 68n), (z + 1n), 16n, 18n, 238n);
    const a_6 = xaSimdZshuf64(xaSimdZshuf64(a_5, (z + 2n), 17n, 19n, 68n), (z + 3n), 17n, 19n, 238n);
    return xaSimdA2zLoad(a_6, (k + 1n));
  }
}

/** In-register 128-bit lane transpose (0xD8 = 216, self-inverse) over zmm(i..15). */
// local
function xaSimdA2zXpose(acc: unknown, i: unknown): unknown {
  if ((i === 16n)) {
    return acc;
  } else {
    return xaSimdA2zXpose(xaSimdZshuf64(acc, i, i, i, 216n), (i + 1n));
  }
}

/** Unpack zmm(4k..4k+3), XOR with saved R in [rsp + 256k] (and [rdi + 256k] when xorp), and store to [rdi + 256k]. */
// local
function xaSimdA2zStore(acc: unknown, k: unknown, xorp: unknown): unknown {
  if ((k === 4n)) {
    return acc;
  } else {
    const off = (k * 256n);
    const z = (k * 4n);
    const a = xaSimdZxormq(xaSimdZshuf64(acc, 16n, z, (z + 1n), 68n), 16n, 16n, 4n, off);
    const a_2 = xaSimdZxormq(xaSimdZshuf64(a, 17n, (z + 2n), (z + 3n), 68n), 17n, 17n, 4n, (off + 64n));
    const a_3 = xaSimdZxormq(xaSimdZshuf64(a_2, 18n, z, (z + 1n), 238n), 18n, 18n, 4n, (off + 128n));
    const a_4 = xaSimdZxormq(xaSimdZshuf64(a_3, 19n, (z + 2n), (z + 3n), 238n), 19n, 19n, 4n, (off + 192n));
    const a_5 = (
      al_truthy(xorp)
        ? xaSimdZxormq(xaSimdZxormq(xaSimdZxormq(xaSimdZxormq(a_4, 16n, 16n, 7n, off), 17n, 17n, 7n, (off + 64n)), 18n, 18n, 7n, (off + 128n)), 19n, 19n, 7n, (off + 192n))
        : a_4
    );
    const a_6 = xaSimdZst(xaSimdZst(xaSimdZst(xaSimdZst(a_5, 7n, off, 16n), 7n, (off + 64n), 17n), 7n, (off + 128n), 18n), 7n, (off + 192n), 19n);
    return xaSimdA2zStore(a_6, (k + 1n), xorp);
  }
}

/**
 * Emit `rt_argon2_fill_block_avx512(rdi = dstp, rsi = prevp, rdx = refp, rcx = xorp) -> rax = 1/0`.
 * Keeps the entire 1024-byte Argon2 state resident in zmm0..zmm15 across both passes with zero stack spills.
 */
// local
function xaRtArgon2Avx512Onto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_argon2_fill_block_avx512"),
    cmpRi(6n, 0n),
    jcc("e", ".La2z_zero"),
    cmpRi(2n, 0n),
    jcc("e", ".La2z_zero"),
    subRi(4n, 1032n)
  );
  const a1 = xaSimdA2zLoad(a0, 0n);
  const a2 = xaSimdA2zP2(xaSimdA2zP2(a1, 0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n), 8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n);
  const a3 = xaSimdA2zXpose(a2, 0n);
  const a4 = xaSimdA2zP2(xaSimdA2zP2(a3, 0n, 4n, 8n, 12n, 1n, 5n, 9n, 13n), 2n, 6n, 10n, 14n, 3n, 7n, 11n, 15n);
  const a5 = xaAsm(xaSimdA2zXpose(a4, 0n), cmpRi(1n, 0n), jcc("ne", ".La2z_xor"));
  const a6 = xaAsm(xaSimdA2zStore(a5, 0n, null), jmp(".La2z_wipe"), label(".La2z_xor"));
  const a7 = xaAsm(xaSimdA2zStore(a6, 0n, true), label(".La2z_wipe"));
  const a8 = xaSimdZeroHiZmms(xaSimdVzeroall(xaSimdWipe64(xaSimdXxorq(a7, 0n, 0n, 0n), 0n, 16n)), 16n, 19n);
  return xaAsm(a8, addRi(4n, 1032n), movRi(0n, 1n), ret(), label(".La2z_zero"), xorRr(0n, 0n), ret());
}

/** Compact 3-byte VEX.128/256 helpers for the non-AVX-512 AVX2 Argon2 fallback leaf (zero EVEX bytes). */
// local
function xaSimdVxp(l: unknown, pp: unknown, mm: unknown, w: unknown, v: unknown, reg: unknown, rm: unknown): unknown {
  return [
    196n,
    (((reg < 8n) ? 128n : 0n) + 64n + ((rm < 8n) ? 32n : 0n) + mm),
    ((w * 128n) + ((15n - v) * 8n) + (l * 4n) + pp)
  ];
}

// local
function xaSimdVx(acc: unknown, l: unknown, pp: unknown, mm: unknown, w: unknown, v: unknown, opc: unknown, reg: unknown, rm: unknown, imm: unknown): unknown {
  return xaSimdEmit(acc, append(
    xaSimdVxp(l, pp, mm, w, v, reg, rm),
    cons(opc, cons(xaSimdModrm(reg, rm), ((imm < 0n) ? null : [imm])))
  ));
}

// local
function xaSimdVxm(acc: unknown, l: unknown, pp: unknown, mm: unknown, w: unknown, v: unknown, opc: unknown, reg: unknown, base: unknown, disp: unknown, imm: unknown): unknown {
  return xaSimdEmit(acc, append(
    xaSimdVxp(l, pp, mm, w, v, reg, base),
    cons(opc, append(xaSimdMemop(reg, base, disp), ((imm < 0n) ? null : [imm])))
  ));
}

// local
function xaSimdVyLd(acc: unknown, y: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdVxm(acc, 1n, 2n, 1n, 0n, 0n, 111n, y, base, disp, -1n);
}

// local
function xaSimdVySt(acc: unknown, base: unknown, disp: unknown, y: unknown): unknown {
  return xaSimdVxm(acc, 1n, 2n, 1n, 0n, 0n, 127n, y, base, disp, -1n);
}

// local
function xaSimdVyXor(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdVx(acc, 1n, 1n, 1n, 0n, a, 239n, dst, b, -1n);
}

// local
function xaSimdVyXorm(acc: unknown, dst: unknown, a: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdVxm(acc, 1n, 1n, 1n, 0n, a, 239n, dst, base, disp, -1n);
}

// local
function xaSimdVyMulq(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdVx(acc, 1n, 1n, 1n, 0n, a, 244n, dst, b, -1n);
}

// local
function xaSimdVyAddq(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdVx(acc, 1n, 1n, 1n, 0n, a, 212n, dst, b, -1n);
}

// local
function xaSimdVyShufd(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdVx(acc, 1n, 1n, 1n, 0n, 0n, 112n, dst, src, imm);
}

// local
function xaSimdVyShufb(acc: unknown, dst: unknown, a: unknown, b: unknown): unknown {
  return xaSimdVx(acc, 1n, 1n, 2n, 0n, a, 0n, dst, b, -1n);
}

// local
function xaSimdVySrlq(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdVx(acc, 1n, 1n, 1n, 0n, dst, 115n, 2n, src, imm);
}

// local
function xaSimdVyPermq(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  return xaSimdVx(acc, 1n, 1n, 3n, 1n, 0n, 0n, dst, src, imm);
}

// local
function xaSimdVyXld(acc: unknown, x: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdVxm(acc, 0n, 2n, 1n, 0n, 0n, 111n, x, base, disp, -1n);
}

// local
function xaSimdVyXst(acc: unknown, base: unknown, disp: unknown, x: unknown): unknown {
  return xaSimdVxm(acc, 0n, 2n, 1n, 0n, 0n, 127n, x, base, disp, -1n);
}

// local
function xaSimdVyIns128m(acc: unknown, dst: unknown, a: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdVxm(acc, 1n, 1n, 3n, 0n, a, 56n, dst, base, disp, 1n);
}

// local
function xaSimdVyExt128m(acc: unknown, base: unknown, disp: unknown, src: unknown): unknown {
  return xaSimdVxm(acc, 1n, 1n, 3n, 0n, 0n, 57n, src, base, disp, 1n);
}

/** Interleaved 2-row/2-col AVX2 GB over (a0..d0) and (a1..d1), temps ymm8/ymm9, masks ymm14 (ROR24) & ymm15 (ROR16). */
// local
function xaSimdA2yAdd2(acc: unknown, a0: unknown, b0: unknown, a1: unknown, b1: unknown): unknown {
  const a = xaSimdVyMulq(xaSimdVyMulq(acc, 8n, a0, b0), 9n, a1, b1);
  const a_2 = xaSimdVyAddq(xaSimdVyAddq(a, a0, a0, b0), a1, a1, b1);
  const a_3 = xaSimdVyAddq(xaSimdVyAddq(a_2, 8n, 8n, 8n), 9n, 9n, 9n);
  return xaSimdVyAddq(xaSimdVyAddq(a_3, a0, a0, 8n), a1, a1, 9n);
}

// local
function xaSimdA2yGb2(acc: unknown, a0: unknown, b0: unknown, c0: unknown, d0: unknown, a1: unknown, b1: unknown, c1: unknown, d1: unknown): unknown {
  const a = xaSimdVyXor(xaSimdVyXor(xaSimdA2yAdd2(acc, a0, b0, a1, b1), d0, d0, a0), d1, d1, a1);
  const a_2 = xaSimdVyShufd(xaSimdVyShufd(a, d0, d0, 177n), d1, d1, 177n);
  const a_3 = xaSimdVyXor(xaSimdVyXor(xaSimdA2yAdd2(a_2, c0, d0, c1, d1), b0, b0, c0), b1, b1, c1);
  const a_4 = xaSimdVyShufb(xaSimdVyShufb(a_3, b0, b0, 14n), b1, b1, 14n);
  const a_5 = xaSimdVyXor(xaSimdVyXor(xaSimdA2yAdd2(a_4, a0, b0, a1, b1), d0, d0, a0), d1, d1, a1);
  const a_6 = xaSimdVyShufb(xaSimdVyShufb(a_5, d0, d0, 15n), d1, d1, 15n);
  const a_7 = xaSimdVyXor(xaSimdVyXor(xaSimdA2yAdd2(a_6, c0, d0, c1, d1), b0, b0, c0), b1, b1, c1);
  const a_8 = xaSimdVySrlq(xaSimdVySrlq(a_7, 8n, b0, 63n), 9n, b1, 63n);
  const a_9 = xaSimdVyAddq(xaSimdVyAddq(a_8, b0, b0, b0), b1, b1, b1);
  return xaSimdVyXor(xaSimdVyXor(a_9, b0, b0, 8n), b1, b1, 9n);
}

// local
function xaSimdA2yP2(acc: unknown): unknown {
  const a = xaSimdA2yGb2(acc, 0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n);
  const a_2 = xaSimdVyPermq(xaSimdVyPermq(a, 1n, 1n, 57n), 5n, 5n, 57n);
  const a_3 = xaSimdVyPermq(xaSimdVyPermq(a_2, 2n, 2n, 78n), 6n, 6n, 78n);
  const a_4 = xaSimdVyPermq(xaSimdVyPermq(a_3, 3n, 3n, 147n), 7n, 7n, 147n);
  const a_5 = xaSimdA2yGb2(a_4, 0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n);
  const a_6 = xaSimdVyPermq(xaSimdVyPermq(a_5, 1n, 1n, 147n), 5n, 5n, 147n);
  const a_7 = xaSimdVyPermq(xaSimdVyPermq(a_6, 2n, 2n, 78n), 6n, 6n, 78n);
  return xaSimdVyPermq(xaSimdVyPermq(a_7, 3n, 3n, 57n), 7n, 7n, 57n);
}

/** Constant-rsp unrolled helpers for rt_argon2_fill_block_avx2 (statically verified by alien-ir-verify --ct-leaf). */
// local
function xaSimdA2yLoadLp(acc: unknown, k: unknown): unknown {
  if ((k === 8n)) {
    return acc;
  } else {
    const off = (k * 128n);
    const a = xaSimdVyXorm(xaSimdVyLd(acc, 0n, 6n, off), 0n, 0n, 2n, off);
    const a_2 = xaSimdVyXorm(xaSimdVyLd(a, 1n, 6n, (off + 32n)), 1n, 1n, 2n, (off + 32n));
    const a_3 = xaSimdVyXorm(xaSimdVyLd(a_2, 2n, 6n, (off + 64n)), 2n, 2n, 2n, (off + 64n));
    const a_4 = xaSimdVyXorm(xaSimdVyLd(a_3, 3n, 6n, (off + 96n)), 3n, 3n, 2n, (off + 96n));
    const a_5 = xaSimdVySt(xaSimdVySt(xaSimdVySt(xaSimdVySt(a_4, 4n, off, 0n), 4n, (off + 32n), 1n), 4n, (off + 64n), 2n), 4n, (off + 96n), 3n);
    const a_6 = xaSimdVySt(xaSimdVySt(xaSimdVySt(xaSimdVySt(a_5, 4n, (off + 1024n), 0n), 4n, (off + 1056n), 1n), 4n, (off + 1088n), 2n), 4n, (off + 1120n), 3n);
    return xaSimdA2yLoadLp(a_6, (k + 1n));
  }
}

// local
function xaSimdA2yRowsLp(acc: unknown, k: unknown): unknown {
  if ((k === 4n)) {
    return acc;
  } else {
    const b = (1024n + (k * 256n));
    const a = xaSimdA2yP2(xaSimdVyLd(xaSimdVyLd(xaSimdVyLd(xaSimdVyLd(xaSimdVyLd(xaSimdVyLd(xaSimdVyLd(xaSimdVyLd(acc, 0n, 4n, b), 1n, 4n, (b + 32n)), 2n, 4n, (b + 64n)), 3n, 4n, (b + 96n)), 4n, 4n, (b + 128n)), 5n, 4n, (b + 160n)), 6n, 4n, (b + 192n)), 7n, 4n, (b + 224n)));
    const a_2 = xaSimdVySt(xaSimdVySt(xaSimdVySt(xaSimdVySt(xaSimdVySt(xaSimdVySt(xaSimdVySt(xaSimdVySt(a, 4n, b, 0n), 4n, (b + 32n), 1n), 4n, (b + 64n), 2n), 4n, (b + 96n), 3n), 4n, (b + 128n), 4n), 4n, (b + 160n), 5n), 4n, (b + 192n), 6n), 4n, (b + 224n), 7n);
    return xaSimdA2yRowsLp(a_2, (k + 1n));
  }
}

// local
function xaSimdA2yColsLp(acc: unknown, k: unknown): unknown {
  if ((k === 4n)) {
    return acc;
  } else {
    const b = (1024n + (k * 32n));
    const a = xaSimdA2yP2(xaSimdVyIns128m(xaSimdVyXld(xaSimdVyIns128m(xaSimdVyXld(xaSimdVyIns128m(xaSimdVyXld(xaSimdVyIns128m(xaSimdVyXld(xaSimdVyIns128m(xaSimdVyXld(xaSimdVyIns128m(xaSimdVyXld(xaSimdVyIns128m(xaSimdVyXld(xaSimdVyIns128m(xaSimdVyXld(acc, 0n, 4n, b), 0n, 0n, 4n, (b + 128n)), 1n, 4n, (b + 256n)), 1n, 1n, 4n, (b + 384n)), 2n, 4n, (b + 512n)), 2n, 2n, 4n, (b + 640n)), 3n, 4n, (b + 768n)), 3n, 3n, 4n, (b + 896n)), 4n, 4n, (b + 16n)), 4n, 4n, 4n, (b + 144n)), 5n, 4n, (b + 272n)), 5n, 5n, 4n, (b + 400n)), 6n, 4n, (b + 528n)), 6n, 6n, 4n, (b + 656n)), 7n, 4n, (b + 784n)), 7n, 7n, 4n, (b + 912n)));
    const a_2 = xaSimdVyExt128m(xaSimdVyXst(xaSimdVyExt128m(xaSimdVyXst(xaSimdVyExt128m(xaSimdVyXst(xaSimdVyExt128m(xaSimdVyXst(xaSimdVyExt128m(xaSimdVyXst(xaSimdVyExt128m(xaSimdVyXst(xaSimdVyExt128m(xaSimdVyXst(xaSimdVyExt128m(xaSimdVyXst(a, 4n, b, 0n), 4n, (b + 128n), 0n), 4n, (b + 256n), 1n), 4n, (b + 384n), 1n), 4n, (b + 512n), 2n), 4n, (b + 640n), 2n), 4n, (b + 768n), 3n), 4n, (b + 896n), 3n), 4n, (b + 16n), 4n), 4n, (b + 144n), 4n), 4n, (b + 272n), 5n), 4n, (b + 400n), 5n), 4n, (b + 528n), 6n), 4n, (b + 656n), 6n), 4n, (b + 784n), 7n), 4n, (b + 912n), 7n);
    return xaSimdA2yColsLp(a_2, (k + 1n));
  }
}

// local
function xaSimdA2yStoreLp(acc: unknown, k: unknown, xorp: unknown): unknown {
  if ((k === 8n)) {
    return acc;
  } else {
    const off = (k * 128n);
    const a = xaSimdVyXorm(xaSimdVyLd(acc, 0n, 4n, off), 0n, 0n, 4n, (off + 1024n));
    const a_2 = xaSimdVyXorm(xaSimdVyLd(a, 1n, 4n, (off + 32n)), 1n, 1n, 4n, (off + 1056n));
    const a_3 = xaSimdVyXorm(xaSimdVyLd(a_2, 2n, 4n, (off + 64n)), 2n, 2n, 4n, (off + 1088n));
    const a_4 = xaSimdVyXorm(xaSimdVyLd(a_3, 3n, 4n, (off + 96n)), 3n, 3n, 4n, (off + 1120n));
    const a_5 = (
      al_truthy(xorp)
        ? xaSimdVyXorm(xaSimdVyXorm(xaSimdVyXorm(xaSimdVyXorm(a_4, 0n, 0n, 7n, off), 1n, 1n, 7n, (off + 32n)), 2n, 2n, 7n, (off + 64n)), 3n, 3n, 7n, (off + 96n))
        : a_4
    );
    const a_6 = xaSimdVySt(xaSimdVySt(xaSimdVySt(xaSimdVySt(a_5, 7n, off, 0n), 7n, (off + 32n), 1n), 7n, (off + 64n), 2n), 7n, (off + 96n), 3n);
    return xaSimdA2yStoreLp(a_6, (k + 1n), xorp);
  }
}

// local
function xaSimdVyWipe(acc: unknown, off: unknown, n: unknown): unknown {
  if ((n === 0n)) {
    return acc;
  } else {
    return xaSimdVyWipe(xaSimdVySt(acc, 4n, off, 0n), (off + 32n), (n - 1n));
  }
}

/**
 * Emit `rt_argon2_fill_block_avx2(rdi = dstp, rsi = prevp, rdx = refp, rcx = xorp) -> rax = 1/0`.
 * Frame 2120 B: [0..1023] R, [1024..2047] Z, [2048..2079] ROR24 mask, [2080..2111] ROR16 mask (wiped on exit).
 */
// local
function xaRtArgon2Avx2Onto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_argon2_fill_block_avx2"),
    cmpRi(6n, 0n),
    jcc("e", ".La2y_zero"),
    cmpRi(2n, 0n),
    jcc("e", ".La2y_zero"),
    subRi(4n, 2120n)
  );
  const a1 = xaSimdVyLd(xaSimdVyLd(xaSimdStoreU32s(xaSimdStoreU32s(a0, 0n, 2048n, [100992003n, 33619975n, 235736075n, 168364047n, 100992003n, 33619975n, 235736075n, 168364047n]), 0n, 2080n, [84148994n, 16779014n, 218893066n, 151523086n, 84148994n, 16779014n, 218893066n, 151523086n]), 14n, 4n, 2048n), 15n, 4n, 2080n);
  const a2 = xaSimdA2yColsLp(xaSimdA2yRowsLp(xaSimdA2yLoadLp(a1, 0n), 0n), 0n);
  const a3 = xaAsm(a2, cmpRi(1n, 0n), jcc("ne", ".La2y_stx"));
  const a4 = xaAsm(xaSimdA2yStoreLp(a3, 0n, null), jmp(".La2y_wipe"), label(".La2y_stx"));
  const a5 = xaAsm(xaSimdA2yStoreLp(a4, 0n, true), label(".La2y_wipe"), vpxorYyy(0n, 0n, 0n));
  return xaAsm(
    xaSimdVzeroall(xaSimdVyWipe(a5, 0n, 66n)),
    addRi(4n, 2120n),
    movRi(0n, 1n),
    ret(),
    label(".La2y_zero"),
    xorRr(0n, 0n),
    ret()
  );
}

/** Emit one two-slot entry's compare, masked loads and optional merge into the accumulators. */
// local
function xaEccLkpE2(acc: unknown, idx: unknown, m: unknown, tmp: unknown, a0: unknown, a1: unknown, off: unknown, init: unknown): unknown {
  const l0 = xaAeadVxm(
    xaAeadVx(acc, 1n, 1n, 1n, idx, 118n, m, 7n, -1n),
    1n,
    1n,
    1n,
    m,
    219n,
    (al_truthy(init) ? a0 : tmp),
    6n,
    off,
    -1n
  );
  const l1 = xaAeadVxm(
    (al_truthy(init) ? l0 : xaAeadVpor(l0, a0, a0, tmp)),
    1n,
    1n,
    1n,
    m,
    219n,
    (al_truthy(init) ? a1 : tmp),
    6n,
    (off + 32n),
    -1n
  );
  if (al_truthy(init)) {
    return l1;
  } else {
    return xaAeadVpor(l1, a1, a1, tmp);
  }
}

/** Unroll the full eight-entry scan with independent even and odd accumulators, then merge and store. */
// local
function xaEccLkpC2e8(acc: unknown, j: unknown): unknown {
  if ((j === 4n)) {
    return xaAeadYst(xaAeadYst(xaAeadVpor(xaAeadVpor(acc, 0n, 0n, 10n), 1n, 1n, 11n), 7n, 0n, 0n), 7n, 32n, 1n);
  } else {
    const a0 = (
      (j === 0n)
        ? acc
        : xaAeadVx(xaAeadVx(acc, 1n, 1n, 1n, 8n, 254n, 8n, 6n, -1n), 1n, 1n, 1n, 9n, 254n, 9n, 6n, -1n)
    );
    return xaEccLkpC2e8(xaEccLkpE2(xaEccLkpE2(a0, 8n, 3n, 5n, 0n, 1n, (j * 128n), al_bool((j === 0n))), 9n, 4n, 2n, 10n, 11n, ((j * 128n) + 64n), al_bool((j === 0n))), (j + 1n));
  }
}

/** Expand AES-128 round keys 1..10 from xmm0 into `[rsp + 16..175]`. */
// local
function xaSimdAes128ExpLp(acc: unknown, rcons: unknown, off: unknown): unknown {
  if ((rcons === null)) {
    return acc;
  } else {
    return xaSimdAes128ExpLp(xaSimdRkStep(acc, 0n, 0n, head(rcons), 255n, off), tail(rcons), (off + 16n));
  }
}

/** Expand 16-byte AES-128 key at `[base + disp]` into `[rsp + 0..175]`. */
// local
function xaSimdAes128Expand(acc: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdAes128ExpLp(xaAsm(acc, movdquXm(0n, base, disp), movdquMx(4n, 0n, 0n)), [1n, 2n, 4n, 8n, 16n, 32n, 64n, 128n, 27n, 54n], 16n);
}

/** Apply `nr` AES encryption rounds to `blk` with round keys at `[rsp + 0..16*nr]`. */
// local
function xaSimdEnc1NrLp(acc: unknown, blk: unknown, off: unknown, last: unknown): unknown {
  if ((off === last)) {
    return xaSimdAesenclast(xaAsm(acc, movdquXm(15n, 4n, last)), blk, 15n);
  } else {
    return xaSimdEnc1NrLp(xaSimdAesenc(xaAsm(acc, movdquXm(15n, 4n, off)), blk, 15n), blk, (off + 16n), last);
  }
}

/** Encrypt 1 block in `blk` with `nr` rounds (10 or 14) using round keys at `[rsp + 0..]`. */
// local
function xaSimdEnc1Nr(acc: unknown, blk: unknown, nr: unknown): unknown {
  return xaSimdEnc1NrLp(xaAsm(acc, movdquXm(15n, 4n, 0n), pxorXx(blk, 15n)), blk, 16n, (nr * 16n));
}

/** Apply `nr` AES decryption rounds to `blk` using forward round keys at `[rsp + 0..16*nr]` via on-the-fly `aesimc`. */
// local
function xaSimdDec1NrLp(acc: unknown, blk: unknown, off: unknown): unknown {
  if ((off === 0n)) {
    return xaSimdAesdeclast(xaAsm(acc, movdquXm(15n, 4n, 0n)), blk, 15n);
  } else {
    return xaSimdDec1NrLp(xaSimdAesdec(xaSimdAesimc(xaAsm(acc, movdquXm(15n, 4n, off)), 15n, 15n), blk, 15n), blk, (off - 16n));
  }
}

/** Decrypt 1 block in `blk` with `nr` rounds (10 or 14) using forward round keys at `[rsp + 0..]`. */
// local
function xaSimdDec1Nr(acc: unknown, blk: unknown, nr: unknown): unknown {
  const top = (nr * 16n);
  return xaSimdDec1NrLp(xaAsm(acc, movdquXm(15n, 4n, top), pxorXx(blk, 15n)), blk, (top - 16n));
}

/** Apply `nr` AES encryption rounds to 4 blocks in `xmm0..xmm3` with round keys at `[rsp + 0..16*nr]`. */
// local
function xaSimdEnc4NrLp(acc: unknown, off: unknown, last: unknown): unknown {
  if ((off === last)) {
    const a0 = xaAsm(acc, movdquXm(15n, 4n, last));
    const a1 = xaSimdAesenclast(xaSimdAesenclast(a0, 0n, 15n), 1n, 15n);
    return xaSimdAesenclast(xaSimdAesenclast(a1, 2n, 15n), 3n, 15n);
  } else {
    const a0 = xaAsm(acc, movdquXm(15n, 4n, off));
    const a1 = xaSimdAesenc(xaSimdAesenc(a0, 0n, 15n), 1n, 15n);
    return xaSimdEnc4NrLp(xaSimdAesenc(xaSimdAesenc(a1, 2n, 15n), 3n, 15n), (off + 16n), last);
  }
}

/** Encrypt 4 blocks in `xmm0..xmm3` with `nr` rounds using round keys at `[rsp + 0..]`. */
// local
function xaSimdEnc4Nr(acc: unknown, nr: unknown): unknown {
  return xaSimdEnc4NrLp(xaAsm(
    acc,
    movdquXm(15n, 4n, 0n),
    pxorXx(0n, 15n),
    pxorXx(1n, 15n),
    pxorXx(2n, 15n),
    pxorXx(3n, 15n)
  ), 16n, (nr * 16n));
}

/** Emit `rt_aead_aes_ecb_hw(rdi = ctx {key, in, out, nr, is_dec}) -> 0` (AES-128/256 ECB enc/dec, full wipe). */
// local
function xaRtAeadAesEcbOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_aead_aes_ecb_hw"),
    subRi(4n, 248n),
    movRr(8n, 7n),
    movRm(6n, 8n, 0n),
    movRm(0n, 8n, 24n),
    movRm(1n, 8n, 32n),
    cmpRi(0n, 14n),
    jcc("e", ".Laecb_256")
  );
  const a1 = xaAsm(
    xaSimdAes128Expand(a0, 6n, 0n),
    movRm(2n, 8n, 8n),
    movdquXm(3n, 2n, 0n),
    cmpRi(1n, 0n),
    jcc("ne", ".Laecb_128d")
  );
  const a2 = xaAsm(xaSimdEnc1Nr(a1, 3n, 10n), jmp(".Laecb_st"), label(".Laecb_128d"));
  const a3 = xaAsm(xaSimdDec1Nr(a2, 3n, 10n), jmp(".Laecb_st"), label(".Laecb_256"));
  const a4 = xaAsm(
    xaSimdAes256Expand(a3, 6n, 0n),
    movRm(2n, 8n, 8n),
    movdquXm(3n, 2n, 0n),
    cmpRi(1n, 0n),
    jcc("ne", ".Laecb_256d")
  );
  const a5 = xaAsm(xaSimdEnc1Nr(a4, 3n, 14n), jmp(".Laecb_st"), label(".Laecb_256d"));
  const a6 = xaAsm(
    xaSimdDec1Nr(a5, 3n, 14n),
    label(".Laecb_st"),
    movRm(2n, 8n, 16n),
    movdquMx(2n, 0n, 3n),
    pxorXx(1n, 1n)
  );
  return xaAsm(xaSimdZeroXmms(xaSimdWipe16(a6, 0n, 15n), 0n), addRi(4n, 248n), xorRr(0n, 0n), ret());
}

/** Emit `rt_aead_aes128_cbcmac_hw(rdi = ctx {key, iv, in, nblocks, out}) -> 0` (1 key expansion, full wipe). */
// local
function xaRtAeadAes128CbcmacOnto(acc: unknown): unknown {
  const a0 = xaAsm(acc, label("rt_aead_aes128_cbcmac_hw"), subRi(4n, 184n), movRr(8n, 7n), movRm(6n, 8n, 0n));
  const a1 = xaAsm(
    xaSimdAes128Expand(a0, 6n, 0n),
    movRm(2n, 8n, 8n),
    movdquXm(3n, 2n, 0n),
    movRm(6n, 8n, 16n),
    movRm(1n, 8n, 24n),
    label(".Lacm_lp"),
    cmpRi(1n, 0n),
    jcc("e", ".Lacm_dn"),
    movdquXm(4n, 6n, 0n),
    pxorXx(3n, 4n)
  );
  const a2 = xaAsm(
    xaSimdEnc1Nr(a1, 3n, 10n),
    addRi(6n, 16n),
    subRi(1n, 1n),
    jmp(".Lacm_lp"),
    label(".Lacm_dn"),
    movRm(2n, 8n, 32n),
    movdquMx(2n, 0n, 3n),
    pxorXx(1n, 1n)
  );
  return xaAsm(xaSimdZeroXmms(xaSimdWipe16(a2, 0n, 11n), 0n), addRi(4n, 184n), xorRr(0n, 0n), ret());
}

/** Emit `rt_aead_aes128_ctr_hw(rdi = ctx {key, iv, in, in_len, out}) -> 0` (4-block pipelined CTR32BE, full wipe). */
// local
function xaRtAeadAes128CtrOnto(acc: unknown): unknown {
  const a0 = xaAsm(acc, label("rt_aead_aes128_ctr_hw"), subRi(4n, 248n), movRr(8n, 7n), movRm(6n, 8n, 0n));
  const a1 = xaSimdStoreU32s(xaSimdStoreU32s(xaSimdAes128Expand(a0, 6n, 0n), 0n, 192n, [202182159n, 134810123n, 67438087n, 66051n]), 0n, 208n, [1n, 0n, 0n, 0n]);
  const a2 = xaAsm(
    a1,
    movdquXm(6n, 4n, 192n),
    movdquXm(7n, 4n, 208n),
    movRm(2n, 8n, 8n),
    movdquXm(11n, 2n, 0n),
    pshufbXx(11n, 6n),
    movRm(6n, 8n, 16n),
    movRm(1n, 8n, 24n),
    movRm(2n, 8n, 32n),
    label(".Lactr_b4"),
    cmpRi(1n, 64n),
    jcc("b", ".Lactr_b1"),
    movdqaXx(0n, 11n),
    movdqaXx(1n, 11n)
  );
  const a3 = xaSimdPaddd(a2, 1n, 7n);
  const a4 = xaSimdPaddd(xaAsm(a3, movdqaXx(2n, 1n)), 2n, 7n);
  const a5 = xaSimdPaddd(xaAsm(a4, movdqaXx(3n, 2n)), 3n, 7n);
  const a6 = xaSimdPaddd(xaAsm(a5, movdqaXx(11n, 3n)), 11n, 7n);
  const a7 = xaAsm(
    xaSimdEnc4Nr(xaAsm(a6, pshufbXx(0n, 6n), pshufbXx(1n, 6n), pshufbXx(2n, 6n), pshufbXx(3n, 6n)), 10n),
    movdquXm(4n, 6n, 0n),
    movdquXm(5n, 6n, 16n),
    movdquXm(12n, 6n, 32n),
    movdquXm(13n, 6n, 48n),
    pxorXx(0n, 4n),
    pxorXx(1n, 5n),
    pxorXx(2n, 12n),
    pxorXx(3n, 13n),
    movdquMx(2n, 0n, 0n),
    movdquMx(2n, 16n, 1n),
    movdquMx(2n, 32n, 2n),
    movdquMx(2n, 48n, 3n),
    addRi(6n, 64n),
    addRi(2n, 64n),
    subRi(1n, 64n),
    jmp(".Lactr_b4"),
    label(".Lactr_b1"),
    cmpRi(1n, 16n),
    jcc("b", ".Lactr_rem"),
    movdqaXx(0n, 11n)
  );
  const a8 = xaAsm(
    xaSimdEnc1Nr(xaAsm(xaSimdPaddd(a7, 11n, 7n), pshufbXx(0n, 6n)), 0n, 10n),
    movdquXm(4n, 6n, 0n),
    pxorXx(0n, 4n),
    movdquMx(2n, 0n, 0n),
    addRi(6n, 16n),
    addRi(2n, 16n),
    subRi(1n, 16n),
    jmp(".Lactr_b1"),
    label(".Lactr_rem"),
    cmpRi(1n, 0n),
    jcc("e", ".Lactr_dn"),
    movdqaXx(0n, 11n),
    pshufbXx(0n, 6n)
  );
  const a9 = xaAsm(
    xaSimdEnc1Nr(a8, 0n, 10n),
    movdquMx(4n, 176n, 0n),
    xorRr(10n, 10n),
    label(".Lactr_rlp"),
    movzxRm8(0n, 6n, 0n),
    movRr(11n, 4n),
    addRi(11n, 176n),
    addRr(11n, 10n),
    movzxRm8(9n, 11n, 0n),
    xorRr(9n, 0n),
    movMr8(2n, 0n, 9n),
    addRi(6n, 1n),
    addRi(2n, 1n),
    addRi(10n, 1n),
    cmpRr(10n, 1n),
    jcc("b", ".Lactr_rlp"),
    label(".Lactr_dn"),
    xorRr(9n, 9n),
    pxorXx(1n, 1n)
  );
  return xaAsm(xaSimdZeroXmms(xaSimdWipe16(a9, 0n, 15n), 0n), addRi(4n, 248n), xorRr(0n, 0n), ret());
}

/** True when any AES block-mode builtin in `xa_air_rt_w1_data_sha1.aln` is present in `rt-names`. */
export function xaRtAeadSimdNeededP(rtNames: unknown): unknown {
  return (
    al_bool((!(xaSbHasP("rt_b_bytes_aes256_ecb_block", rtNames) === null))) ||
    (
      al_bool((!(xaSbHasP("rt_b_bytes_aes128_ecb_decrypt_block", rtNames) === null))) ||
      (
        al_bool((!(xaSbHasP("rt_b_bytes_aes256_ecb_decrypt_block", rtNames) === null))) ||
        (
          al_bool((!(xaSbHasP("rt_b_bytes_aes128_cbc_mac", rtNames) === null))) ||
          al_bool((!(xaSbHasP("rt_b_bytes_aes128_ctr32be", rtNames) === null)))
        )
      )
    )
  );
}

/** Collect the SIMD entrypoints so the linker can retain each leaf only when reachable. */
export function xaRtAeadSimdX64Ir(): unknown {
  return reverse(
    (() => {
      const __th_1 = null;
      const __th_2 = xaRtAeadChacha20Avx512Onto(__th_1);
      const __th_3 = xaRtSha512Avx512Onto(__th_2);
      const __th_4 = xaRtAeadSivOnto(__th_3);
      const __th_5 = xaRtKeccak1xAvx512Onto(__th_4);
      const __th_6 = xaRtKeccak1xAbsorbAvx512Onto(__th_5);
      const __th_7 = xaRtArgon2Avx512Onto(__th_6);
      const __th_8 = xaRtArgon2Avx2Onto(__th_7);
      const __th_9 = xaRtAeadAesEcbOnto(__th_8);
      const __th_10 = xaRtAeadAes128CbcmacOnto(__th_9);
      return xaRtAeadAes128CtrOnto(__th_10);
    })()
  );
}

/** Emit `adcx` (`pfx` = 102) or `adox` (`pfx` = 243) `r64 dst, r64 src`. */
// local
function xaP384Adx(acc: unknown, pfx: unknown, dst: unknown, src: unknown): unknown {
  return xaSimdEmit(acc, [
    pfx,
    (72n + ((dst >= 8n) ? 4n : 0n) + ((src >= 8n) ? 1n : 0n)),
    15n,
    56n,
    246n,
    xaSimdModrm(dst, src)
  ]);
}

/** Emit REX.W group-1 `op r64, imm8` (`ext`: 0 add, 2 adc, 3 sbb, 5 sub; sign-extended imm8). */
// local
function xaP384Grp1I8(acc: unknown, ext: unknown, r: unknown, imm: unknown): unknown {
  return xaSimdEmit(acc, [(72n + ((r >= 8n) ? 1n : 0n)), 131n, (192n + (ext * 8n) + al_mod(r, 8n)), (imm & 255n)]);
}

/** Emit BMI2 `mulx hi, lo, src` (`hi:lo = rdx * src`, flags untouched). */
// local
function xaP384Mulx(acc: unknown, hi: unknown, lo: unknown, src: unknown): unknown {
  return xaSimdVx(acc, 0n, 3n, 2n, 1n, lo, 246n, hi, src, -1n);
}

/** Emit BMI2 `mulx hi, lo, [base + disp]` (`hi:lo = rdx * m64`, flags untouched). */
// local
function xaP384MulxM(acc: unknown, hi: unknown, lo: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdVxm(acc, 0n, 3n, 2n, 1n, lo, 246n, hi, base, disp, -1n);
}

/** Emit `sub r64, [base + disp]` or `sbb r64, [base + disp]`. */
// local
function xaP384SubqM(acc: unknown, r: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdGm(acc, [43n], r, base, disp, null);
}

// local
function xaP384SbbqM(acc: unknown, r: unknown, base: unknown, disp: unknown): unknown {
  return xaSimdGm(acc, [27n], r, base, disp, null);
}

/** Store six 64-bit registers `r0..r5` into `[base + 0..40]`. */
// local
function xaP384Store6(acc: unknown, base: unknown, r0: unknown, r1: unknown, r2: unknown, r3: unknown, r4: unknown, r5: unknown): unknown {
  return xaSimdStq(xaSimdStq(xaSimdStq(xaSimdStq(xaSimdStq(xaSimdStq(acc, base, 0n, r0), base, 8n, r1), base, 16n, r2), base, 24n, r3), base, 32n, r4), base, 40n, r5);
}

/** Zero all caller-saved GPRs and flags, restore `r15..r12, rbp, rbx`, and return `rax = 1`. */
// local
function xaP384LeafExit(acc: unknown): unknown {
  return xaAsm(
    acc,
    xorRr(1n, 1n),
    xorRr(2n, 2n),
    xorRr(6n, 6n),
    xorRr(7n, 7n),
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

/**
 * Emit one multiply-free sparse P-384 Montgomery reduction step on `(t7:t6:t5:t4:t3:t2:t1:t0)`.
 * Eliminates `t0` using `-p384^-1 = 2^32 + 1 mod 2^64` and `p384 = 2^384 - 2^128 - 2^96 + 2^32 - 1`.
 * When `next-off >= 0`, folds `[rsp + next-off]` into `t7` with carry into freshly zeroed `t0`.
 */
// local
function xaP384RedStep(acc: unknown, t0: unknown, t1: unknown, t2: unknown, t3: unknown, t4: unknown, t5: unknown, t6: unknown, t7: unknown, nextOff: unknown): unknown {
  const a0 = xaAsm(acc, movRr(0n, t0), shlRi(0n, 32n), movRr(3n, t0), xorRr(5n, 5n), addRr(3n, 0n));
  const a1 = xaAsm(xaP384Grp1I8(a0, 2n, 5n, 0n), movRr(1n, 3n), shrRi(1n, 32n), addRr(5n, 1n), addRr(t1, 5n));
  const a2 = xaP384Grp1I8(xaP384Grp1I8(xaP384Grp1I8(xaP384Grp1I8(a1, 2n, t2, 0n), 2n, t3, 0n), 2n, t4, 0n), 2n, t5, 0n);
  const a3 = xaAsm(xaP384Grp1I8(xaAsm(a2, adcRr(t6, 3n)), 2n, t7, 0n), xorRr(5n, 5n), addRr(1n, 3n));
  const a4 = xaAsm(xaP384Grp1I8(a3, 2n, 5n, 0n), subRr(t1, 0n), sbbRr(t2, 1n), sbbRr(t3, 5n));
  const a5 = xaP384Grp1I8(xaP384Grp1I8(xaP384Grp1I8(xaP384Grp1I8(a4, 3n, t4, 0n), 3n, t5, 0n), 3n, t6, 0n), 3n, t7, 0n);
  if ((nextOff < 0n)) {
    return a5;
  } else {
    return xaP384Grp1I8(xaSimdAddqM(xaAsm(a5, xorRr(t0, t0)), t7, 4n, nextOff), 2n, t0, 0n);
  }
}

/**
 * Branch-free canonical conditional subtraction of `P384` from `(rtop : r5 : r4 : r3 : r2 : r1 : r0) < 2*P384`.
 * Clobbers `rax, rcx, rdx, rbx, rbp, rsi` and `rtop`; preserves `rdi` and `rsp`.
 */
// local
function xaP384Csub(acc: unknown, r0: unknown, r1: unknown, r2: unknown, r3: unknown, r4: unknown, r5: unknown, rtop: unknown): unknown {
  const a0 = xaAsm(
    acc,
    movRi(0n, 4294967295n),
    movRi(1n, -4294967296n),
    movRr(3n, r0),
    subRr(3n, 0n),
    movRr(5n, r1),
    sbbRr(5n, 1n),
    movRr(2n, r2)
  );
  const a1 = xaP384Grp1I8(xaAsm(xaP384Grp1I8(a0, 3n, 2n, -2n), movRr(6n, r3)), 3n, 6n, -1n);
  const a2 = xaP384Grp1I8(xaAsm(a1, movRr(0n, r4)), 3n, 0n, -1n);
  const a3 = xaP384Grp1I8(xaAsm(a2, movRr(1n, r5)), 3n, 1n, -1n);
  const a4 = xaP384Grp1I8(a3, 3n, rtop, 0n);
  return xaAsm(
    a4,
    cmovcc("ae", r0, 3n),
    cmovcc("ae", r1, 5n),
    cmovcc("ae", r2, 2n),
    cmovcc("ae", r3, 6n),
    cmovcc("ae", r4, 0n),
    cmovcc("ae", r5, 1n)
  );
}

/** Emit one CIOS multiply-accumulate row `t0..t7 += [rsi+0..40] * [[rsp+0]+off]` (`t7` zeroed on entry). */
// local
function xaP384MulRow(acc: unknown, off: unknown, t0: unknown, t1: unknown, t2: unknown, t3: unknown, t4: unknown, t5: unknown, t6: unknown, t7: unknown): unknown {
  const a0 = xaAsm(xaSimdLdq(xaSimdLdq(acc, 2n, 4n, 0n), 2n, 2n, off), xorRr(t7, t7));
  const a1 = xaP384Adx(xaP384Adx(xaP384MulxM(a0, 1n, 0n, 6n, 0n), 102n, t0, 0n), 243n, t1, 1n);
  const a2 = xaP384Adx(xaP384Adx(xaP384MulxM(a1, 1n, 0n, 6n, 8n), 102n, t1, 0n), 243n, t2, 1n);
  const a3 = xaP384Adx(xaP384Adx(xaP384MulxM(a2, 1n, 0n, 6n, 16n), 102n, t2, 0n), 243n, t3, 1n);
  const a4 = xaP384Adx(xaP384Adx(xaP384MulxM(a3, 1n, 0n, 6n, 24n), 102n, t3, 0n), 243n, t4, 1n);
  const a5 = xaP384Adx(xaP384Adx(xaP384MulxM(a4, 1n, 0n, 6n, 32n), 102n, t4, 0n), 243n, t5, 1n);
  const a6 = xaAsm(
    xaP384Adx(xaP384Adx(xaP384MulxM(a5, 1n, 0n, 6n, 40n), 102n, t5, 0n), 243n, t6, 1n),
    movRi(0n, 0n)
  );
  return xaP384Adx(xaP384Adx(xaP384Adx(a6, 102n, t6, 0n), 243n, t7, 0n), 102n, t7, 0n);
}

/**
 * Emit `rt_p384_mont_mul_hw(rdi = d, rsi = a, rdx = b) -> 1`: register-only CIOS 6x64 P-384 Montgomery product.
 * Zero stack secrets (only public pointers `d` and `b` are saved); full caller-saved GPR and flag scrub on exit.
 */
// local
function xaRtP384MulOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_p384_mont_mul_hw"),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    push(7n),
    push(2n)
  );
  const a1 = xaP384MulxM(xaSimdLdq(a0, 2n, 2n, 0n), 9n, 8n, 6n, 0n);
  const a2 = xaAsm(xaP384MulxM(a1, 10n, 0n, 6n, 8n), addRr(9n, 0n));
  const a3 = xaAsm(xaP384MulxM(a2, 11n, 0n, 6n, 16n), adcRr(10n, 0n));
  const a4 = xaAsm(xaP384MulxM(a3, 12n, 0n, 6n, 24n), adcRr(11n, 0n));
  const a5 = xaAsm(xaP384MulxM(a4, 13n, 0n, 6n, 32n), adcRr(12n, 0n));
  const a6 = xaAsm(
    xaP384Grp1I8(xaAsm(xaP384MulxM(a5, 14n, 0n, 6n, 40n), adcRr(13n, 0n)), 2n, 14n, 0n),
    xorRr(15n, 15n)
  );
  const a7 = xaP384RedStep(xaP384MulRow(xaP384RedStep(a6, 8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n, -1n), 8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n, 8n), 9n, 10n, 11n, 12n, 13n, 14n, 15n, 8n, -1n);
  const a8 = xaP384RedStep(xaP384MulRow(a7, 16n, 10n, 11n, 12n, 13n, 14n, 15n, 8n, 9n), 10n, 11n, 12n, 13n, 14n, 15n, 8n, 9n, -1n);
  const a9 = xaP384RedStep(xaP384MulRow(a8, 24n, 11n, 12n, 13n, 14n, 15n, 8n, 9n, 10n), 11n, 12n, 13n, 14n, 15n, 8n, 9n, 10n, -1n);
  const a10 = xaP384RedStep(xaP384MulRow(a9, 32n, 12n, 13n, 14n, 15n, 8n, 9n, 10n, 11n), 12n, 13n, 14n, 15n, 8n, 9n, 10n, 11n, -1n);
  const a11 = xaP384RedStep(xaP384MulRow(a10, 40n, 13n, 14n, 15n, 8n, 9n, 10n, 11n, 12n), 13n, 14n, 15n, 8n, 9n, 10n, 11n, 12n, -1n);
  const a12 = xaAsm(xaP384Csub(a11, 14n, 15n, 8n, 9n, 10n, 11n, 12n), pop(2n), pop(7n));
  return xaP384LeafExit(xaP384Store6(a12, 7n, 14n, 15n, 8n, 9n, 10n, 11n));
}

/** Emit the 15 triangular cross products of `[rsi]^2` into `[rsp+8..80]` (words `t[1..10]`). */
// local
function xaP384SqCross(acc: unknown): unknown {
  const a0 = xaSimdStq(xaP384MulxM(xaSimdLdq(acc, 2n, 6n, 0n), 9n, 8n, 6n, 8n), 4n, 8n, 8n);
  const a1 = xaAsm(xaP384MulxM(a0, 10n, 0n, 6n, 16n), addRr(9n, 0n));
  const a2 = xaAsm(xaP384MulxM(a1, 11n, 0n, 6n, 24n), adcRr(10n, 0n));
  const a3 = xaAsm(xaP384MulxM(a2, 12n, 0n, 6n, 32n), adcRr(11n, 0n));
  const a4 = xaP384Grp1I8(xaAsm(xaP384MulxM(a3, 13n, 0n, 6n, 40n), adcRr(12n, 0n)), 2n, 13n, 0n);
  const a5 = xaAsm(xaSimdLdq(a4, 2n, 6n, 8n), xorRr(14n, 14n));
  const a6 = xaP384Adx(xaP384Adx(xaP384MulxM(a5, 1n, 0n, 6n, 16n), 102n, 10n, 0n), 243n, 11n, 1n);
  const a7 = xaP384Adx(xaP384Adx(xaP384MulxM(a6, 1n, 0n, 6n, 24n), 102n, 11n, 0n), 243n, 12n, 1n);
  const a8 = xaP384Adx(xaP384Adx(xaP384MulxM(a7, 1n, 0n, 6n, 32n), 102n, 12n, 0n), 243n, 13n, 1n);
  const a9 = xaP384Adx(xaAsm(
    xaP384Adx(xaP384Adx(xaP384MulxM(a8, 1n, 0n, 6n, 40n), 102n, 13n, 0n), 243n, 14n, 1n),
    movRi(0n, 0n)
  ), 102n, 14n, 0n);
  const a10 = xaAsm(xaSimdLdq(xaSimdStq(xaSimdStq(a9, 4n, 16n, 9n), 4n, 24n, 10n), 2n, 6n, 16n), xorRr(15n, 15n));
  const a11 = xaP384Adx(xaP384Adx(xaP384MulxM(a10, 1n, 0n, 6n, 24n), 102n, 12n, 0n), 243n, 13n, 1n);
  const a12 = xaP384Adx(xaP384Adx(xaP384MulxM(a11, 1n, 0n, 6n, 32n), 102n, 13n, 0n), 243n, 14n, 1n);
  const a13 = xaP384Adx(xaAsm(
    xaP384Adx(xaP384Adx(xaP384MulxM(a12, 1n, 0n, 6n, 40n), 102n, 14n, 0n), 243n, 15n, 1n),
    movRi(0n, 0n)
  ), 102n, 15n, 0n);
  const a14 = xaAsm(xaSimdLdq(xaSimdStq(xaSimdStq(a13, 4n, 32n, 11n), 4n, 40n, 12n), 2n, 6n, 24n), xorRr(8n, 8n));
  const a15 = xaP384Adx(xaP384Adx(xaP384MulxM(a14, 1n, 0n, 6n, 32n), 102n, 14n, 0n), 243n, 15n, 1n);
  const a16 = xaP384Adx(xaAsm(
    xaP384Adx(xaP384Adx(xaP384MulxM(a15, 1n, 0n, 6n, 40n), 102n, 15n, 0n), 243n, 8n, 1n),
    movRi(0n, 0n)
  ), 102n, 8n, 0n);
  const a17 = xaP384Grp1I8(xaAsm(xaP384MulxM(xaSimdLdq(a16, 2n, 6n, 32n), 9n, 0n, 6n, 40n), addRr(8n, 0n)), 2n, 9n, 0n);
  return xaSimdStq(xaSimdStq(xaSimdStq(xaSimdStq(xaSimdStq(a17, 4n, 48n, 13n), 4n, 56n, 14n), 4n, 64n, 15n), 4n, 72n, 8n), 4n, 80n, 9n);
}

/** Double the 10 cross-product words `[rsp+8..80]` and add the 6 diagonal squares `a[0..5]^2` into `[rsp+0..88]`. */
// local
function xaP384SqDiag(acc: unknown): unknown {
  const a0 = xaAsm(
    xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(acc, 9n, 4n, 8n), 10n, 4n, 16n), 11n, 4n, 24n), 12n, 4n, 32n), 13n, 4n, 40n),
    xorRr(5n, 5n)
  );
  const a1 = xaP384Adx(xaP384Adx(xaP384Mulx(xaSimdLdq(a0, 2n, 6n, 0n), 1n, 8n, 2n), 102n, 9n, 9n), 243n, 9n, 1n);
  const a2 = xaP384Adx(xaP384Adx(xaP384Adx(xaP384Adx(xaP384Mulx(xaSimdLdq(a1, 2n, 6n, 8n), 1n, 0n, 2n), 102n, 10n, 10n), 243n, 10n, 0n), 102n, 11n, 11n), 243n, 11n, 1n);
  const a3 = xaP384Adx(xaP384Adx(xaP384Adx(xaP384Adx(xaP384Mulx(xaSimdLdq(a2, 2n, 6n, 16n), 1n, 0n, 2n), 102n, 12n, 12n), 243n, 12n, 0n), 102n, 13n, 13n), 243n, 13n, 1n);
  const a4 = xaP384Adx(xaP384Adx(xaAsm(a3, movRi(3n, 0n)), 102n, 3n, 3n), 243n, 5n, 5n);
  const a5 = xaP384Store6(a4, 4n, 8n, 9n, 10n, 11n, 12n, 13n);
  const a6 = xaAsm(
    xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(a5, 8n, 4n, 48n), 9n, 4n, 56n), 10n, 4n, 64n), 11n, 4n, 72n), 12n, 4n, 80n),
    xorRr(13n, 13n)
  );
  const a7 = xaAsm(
    xaP384Mulx(xaSimdLdq(a6, 2n, 6n, 24n), 1n, 0n, 2n),
    addRr(8n, 8n),
    adcRr(9n, 9n),
    adcRr(10n, 10n),
    adcRr(11n, 11n),
    adcRr(12n, 12n)
  );
  const a8 = xaAsm(xaP384Grp1I8(a7, 2n, 13n, 0n), orRr(8n, 3n));
  const a9 = xaAsm(xaP384Grp1I8(a8, 0n, 5n, -1n), adcRr(8n, 0n), adcRr(9n, 1n));
  const a10 = xaAsm(xaP384Mulx(xaSimdLdq(a9, 2n, 6n, 32n), 1n, 0n, 2n), adcRr(10n, 0n), adcRr(11n, 1n));
  const a11 = xaAsm(xaP384Mulx(xaSimdLdq(a10, 2n, 6n, 40n), 1n, 0n, 2n), adcRr(12n, 0n), adcRr(13n, 1n));
  return xaSimdStq(xaSimdStq(xaSimdStq(xaSimdStq(xaSimdStq(xaSimdStq(a11, 4n, 48n, 8n), 4n, 56n, 9n), 4n, 64n, 10n), 4n, 72n, 11n), 4n, 80n, 12n), 4n, 88n, 13n);
}

/**
 * Emit `rt_p384_mont_sq_hw(rdi = d, rsi = a, rdx = n) -> 1`: `n >= 1` chained 21-mulx P-384 Montgomery squarings.
 * Wipes all 128 stack bytes via SSE2 `movdqu`, scrubs all caller-saved GPRs and flags, and returns `rax = 1`.
 */
// local
function xaRtP384SqOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("rt_p384_mont_sq_hw"),
    push(3n),
    push(5n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 128n),
    movMr(4n, 96n, 7n),
    movMr(4n, 104n, 2n),
    label(".Lp384sq_lp")
  );
  const a1 = xaP384SqDiag(xaP384SqCross(a0));
  const a2 = xaAsm(
    xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(a1, 8n, 4n, 0n), 9n, 4n, 8n), 10n, 4n, 16n), 11n, 4n, 24n), 12n, 4n, 32n), 13n, 4n, 40n), 14n, 4n, 48n),
    xorRr(15n, 15n)
  );
  const a3 = xaP384RedStep(xaP384RedStep(xaP384RedStep(xaP384RedStep(xaP384RedStep(xaP384RedStep(a2, 8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n, 56n), 9n, 10n, 11n, 12n, 13n, 14n, 15n, 8n, 64n), 10n, 11n, 12n, 13n, 14n, 15n, 8n, 9n, 72n), 11n, 12n, 13n, 14n, 15n, 8n, 9n, 10n, 80n), 12n, 13n, 14n, 15n, 8n, 9n, 10n, 11n, 88n), 13n, 14n, 15n, 8n, 9n, 10n, 11n, 12n, -1n);
  const a4 = xaAsm(xaP384Csub(a3, 14n, 15n, 8n, 9n, 10n, 11n, 12n), movRm(7n, 4n, 96n));
  const a5 = xaAsm(
    xaP384Store6(a4, 7n, 14n, 15n, 8n, 9n, 10n, 11n),
    movRr(6n, 7n),
    movRm(0n, 4n, 104n),
    subRi(0n, 1n),
    movMr(4n, 104n, 0n),
    jcc("ne", ".Lp384sq_lp"),
    pxorXx(1n, 1n),
    movdquMx(4n, 0n, 1n),
    movdquMx(4n, 16n, 1n),
    movdquMx(4n, 32n, 1n),
    movdquMx(4n, 48n, 1n),
    movdquMx(4n, 64n, 1n),
    movdquMx(4n, 80n, 1n),
    movdquMx(4n, 96n, 1n),
    movdquMx(4n, 112n, 1n),
    addRi(4n, 128n)
  );
  return xaP384LeafExit(a5);
}

/** Emit `rt_p384_add_hw(rdi = d, rsi = a, rdx = b) -> 1`: canonical 6x64 P-384 modular addition. */
// local
function xaRtP384AddOnto(acc: unknown): unknown {
  const a0 = xaAsm(acc, label("rt_p384_add_hw"), push(3n), push(5n), push(12n), push(13n), push(14n), push(15n));
  const a1 = xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(a0, 8n, 6n, 0n), 9n, 6n, 8n), 10n, 6n, 16n), 11n, 6n, 24n), 12n, 6n, 32n), 13n, 6n, 40n);
  const a2 = xaP384Grp1I8(xaSimdAdcqM(xaSimdAdcqM(xaSimdAdcqM(xaSimdAdcqM(xaSimdAdcqM(xaSimdAddqM(xaAsm(a1, xorRr(14n, 14n)), 8n, 2n, 0n), 9n, 2n, 8n), 10n, 2n, 16n), 11n, 2n, 24n), 12n, 2n, 32n), 13n, 2n, 40n), 2n, 14n, 0n);
  const a3 = xaP384Csub(a2, 8n, 9n, 10n, 11n, 12n, 13n, 14n);
  return xaP384LeafExit(xaP384Store6(a3, 7n, 8n, 9n, 10n, 11n, 12n, 13n));
}

/** Emit `rt_p384_sub_hw(rdi = d, rsi = a, rdx = b) -> 1`: canonical 6x64 P-384 modular subtraction. */
// local
function xaRtP384SubOnto(acc: unknown): unknown {
  const a0 = xaAsm(acc, label("rt_p384_sub_hw"), push(3n), push(5n), push(12n), push(13n), push(14n), push(15n));
  const a1 = xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(a0, 8n, 6n, 0n), 9n, 6n, 8n), 10n, 6n, 16n), 11n, 6n, 24n), 12n, 6n, 32n), 13n, 6n, 40n);
  const a2 = xaAsm(
    xaP384SbbqM(xaP384SbbqM(xaP384SbbqM(xaP384SbbqM(xaP384SbbqM(xaP384SubqM(a1, 8n, 2n, 0n), 9n, 2n, 8n), 10n, 2n, 16n), 11n, 2n, 24n), 12n, 2n, 32n), 13n, 2n, 40n),
    sbbRr(0n, 0n),
    movRi(3n, 4294967295n),
    andRr(3n, 0n),
    movRi(5n, -4294967296n),
    andRr(5n, 0n),
    movRi(1n, -2n),
    andRr(1n, 0n),
    addRr(8n, 3n),
    adcRr(9n, 5n),
    adcRr(10n, 1n),
    adcRr(11n, 0n),
    adcRr(12n, 0n),
    adcRr(13n, 0n)
  );
  return xaP384LeafExit(xaP384Store6(a2, 7n, 8n, 9n, 10n, 11n, 12n, 13n));
}

/**
 * Emit `rt_p384_lookup_hw(rdi = dp, rsi = tp, rdx = k, rcx = e) -> 1`: constant-time AVX2 masked table scan
 * selecting a 144-byte Jacobian P-384 point (`k` secret, `-1` selects all zeros); caller-saved regs only.
 */
// local
function xaRtP384LookupOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    xaSimdVzeroall(xaAsm(acc, label("rt_p384_lookup_hw"))),
    xorRr(9n, 9n),
    cmpRi(1n, 0n),
    jcc("e", ".Lp384lkp_st"),
    label(".Lp384lkp_lp"),
    movRr(10n, 9n),
    xorRr(10n, 2n),
    movRr(11n, 10n),
    negR(11n),
    orRr(10n, 11n),
    sarRi(10n, 63n),
    notR(10n)
  );
  const a1 = xaSimdVx(xaSimdVx(a0, 0n, 1n, 1n, 1n, 0n, 110n, 5n, 10n, -1n), 1n, 1n, 2n, 0n, 0n, 89n, 5n, 5n, -1n);
  const a2 = xaSimdVx(xaSimdVxm(a1, 1n, 1n, 1n, 0n, 5n, 219n, 6n, 6n, 0n, -1n), 1n, 1n, 1n, 0n, 0n, 235n, 0n, 6n, -1n);
  const a3 = xaSimdVx(xaSimdVxm(a2, 1n, 1n, 1n, 0n, 5n, 219n, 6n, 6n, 32n, -1n), 1n, 1n, 1n, 0n, 1n, 235n, 1n, 6n, -1n);
  const a4 = xaSimdVx(xaSimdVxm(a3, 1n, 1n, 1n, 0n, 5n, 219n, 6n, 6n, 64n, -1n), 1n, 1n, 1n, 0n, 2n, 235n, 2n, 6n, -1n);
  const a5 = xaSimdVx(xaSimdVxm(a4, 1n, 1n, 1n, 0n, 5n, 219n, 6n, 6n, 96n, -1n), 1n, 1n, 1n, 0n, 3n, 235n, 3n, 6n, -1n);
  const a6 = xaAsm(
    xaSimdVx(xaSimdVxm(a5, 0n, 1n, 1n, 0n, 5n, 219n, 6n, 6n, 128n, -1n), 0n, 1n, 1n, 0n, 4n, 235n, 4n, 6n, -1n),
    addRi(6n, 144n),
    addRi(9n, 1n),
    cmpRr(9n, 1n),
    jcc("b", ".Lp384lkp_lp"),
    label(".Lp384lkp_st")
  );
  const a7 = xaSimdVxm(xaSimdVySt(xaSimdVySt(xaSimdVySt(xaSimdVySt(a6, 7n, 0n, 0n), 7n, 32n, 1n), 7n, 64n, 2n), 7n, 96n, 3n), 0n, 2n, 1n, 0n, 0n, 127n, 4n, 7n, 128n, -1n);
  return xaAsm(
    xaSimdVzeroall(a7),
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

/** Emit the five P-384 BMI2+ADX+AVX2 leaves appended to `xa-rt-ecc-x64-ir`. */
export function xaRtP384X64Ir(): unknown {
  return reverse(xaRtP384LookupOnto(xaRtP384SubOnto(xaRtP384AddOnto(xaRtP384SqOnto(xaRtP384MulOnto(null))))));
}

