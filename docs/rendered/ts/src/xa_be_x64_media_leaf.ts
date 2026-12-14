// [Alien pure view (ts) | 90 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}

/** Pack a list of byte integers into a raw byte string. */
// local
function xaR4xBytes(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaR4xBytes(tail(bs), cons(bytesByte(head(bs)), acc));
  }
}

/** Emit raw x86-64 machine-code bytes onto an `xa-asm` accumulator. */
// local
function xaR4xRaw(acc: unknown, bs: unknown): unknown {
  return xaAsm(acc, ascii(xaR4xBytes(bs, null)));
}

/** Store a list of 32-bit words to `[rsp + off]` using scratch GPR `tmp`. */
// local
function xaR4xSt32s(acc: unknown, tmp: unknown, off: unknown, ws: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    return xaR4xSt32s(xaAsm(acc, movRi(tmp, head(ws)), movMr32(4n, off, tmp)), tmp, (off + 4n), tail(ws));
  }
}

/** Materialize a 128-bit constant on `[rsp + off]` and load into `xmm` (legacy SSE movdqu). */
// local
function xaR4xLd128(acc: unknown, xmm: unknown, tmp: unknown, off: unknown, ws: unknown): unknown {
  return xaAsm(xaR4xSt32s(acc, tmp, off, ws), movdquXm(xmm, 4n, off));
}

/** Compute optional REX prefix (0 if unneeded) for (reg, rm). */
// local
function xaR4xRex(reg: unknown, rm: unknown): unknown {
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
function xaR4xMrm(reg: unknown, rm: unknown): unknown {
  return (192n + (al_mod(reg, 8n) * 8n) + al_mod(rm, 8n));
}

/** Emit legacy `66 [REX] 0F opc dst, src`. */
// local
function xaR4xSse2(acc: unknown, opc: unknown, dst: unknown, src: unknown): unknown {
  const rex = xaR4xRex(dst, src);
  const m = xaR4xMrm(dst, src);
  return xaR4xRaw(acc, ((rex === 0n) ? [102n, 15n, opc, m] : [102n, rex, 15n, opc, m]));
}

/** Emit legacy `66 [REX] 0F 38 opc dst, src` (e.g. pshufb = 0). */
// local
function xaR4xSse38(acc: unknown, opc: unknown, dst: unknown, src: unknown): unknown {
  const rex = xaR4xRex(dst, src);
  const m = xaR4xMrm(dst, src);
  return xaR4xRaw(acc, ((rex === 0n) ? [102n, 15n, 56n, opc, m] : [102n, rex, 15n, 56n, opc, m]));
}

/** Emit legacy `66 [REX.B] 0F opc /ext dst, imm8`. */
// local
function xaR4xSseImm(acc: unknown, opc: unknown, ext: unknown, dst: unknown, imm: unknown): unknown {
  const rex = xaR4xRex(0n, dst);
  const m = xaR4xMrm(ext, dst);
  return xaR4xRaw(acc, ((rex === 0n) ? [102n, 15n, opc, m, imm] : [102n, rex, 15n, opc, m, imm]));
}

/** Emit 3-byte VEX reg-reg instruction (`pp=66` by default; `imm < 0` omits imm8). */
// local
function xaR4xVex(acc: unknown, mmmmm: unknown, w: unknown, l: unknown, vvvv: unknown, opc: unknown, reg: unknown, rm: unknown, imm: unknown): unknown {
  const rInv = ((reg >= 8n) ? 0n : 128n);
  const bInv = ((rm >= 8n) ? 0n : 32n);
  const b1 = (rInv + 64n + bInv + mmmmm);
  const b2 = ((w * 128n) + ((15n - vvvv) * 8n) + (l * 4n) + 1n);
  const m = xaR4xMrm(reg, rm);
  return xaR4xRaw(acc, ((imm < 0n) ? [196n, b1, b2, opc, m] : [196n, b1, b2, opc, m, imm]));
}

/** Emit 3-byte VEX `vmovdqu` load/store for XMM (`L=0, pp=F3(2)`) at `[base + disp8]` (base != rsp/r12). */
// local
function xaR4xVxmmMem(acc: unknown, storeP: unknown, xmm: unknown, base: unknown, disp: unknown): unknown {
  const rInv = ((xmm >= 8n) ? 0n : 128n);
  const bInv = ((base >= 8n) ? 0n : 32n);
  const b1 = (rInv + 64n + bInv + 1n);
  const b2 = (120n + 2n);
  const opc = (al_truthy(storeP) ? 127n : 111n);
  const d = al_mod((disp + 256n), 256n);
  if ((al_mod(base, 8n) === 4n)) {
    return xaR4xRaw(acc, [196n, b1, b2, opc, (64n + (al_mod(xmm, 8n) * 8n) + 4n), 36n, d]);
  } else {
    return xaR4xRaw(acc, [196n, b1, b2, opc, (64n + (al_mod(xmm, 8n) * 8n) + al_mod(base, 8n)), d]);
  }
}

/** Emit VEX `vmovd xmm, [base]` (0F 6E, pp=66, L=0, W=0, base != rsp/rbp/r12/r13). */
// local
function xaR4xVmovdXm(acc: unknown, xmm: unknown, base: unknown): unknown {
  const rInv = ((xmm >= 8n) ? 0n : 128n);
  const bInv = ((base >= 8n) ? 0n : 32n);
  const b1 = (rInv + 64n + bInv + 1n);
  return xaR4xRaw(acc, [196n, b1, 121n, 110n, ((al_mod(xmm, 8n) * 8n) + al_mod(base, 8n))]);
}

/** Emit VEX `vmovq xmm, [base]` (F3 0F 7E, L=0, W=0, base != rsp/rbp/r12/r13). */
// local
function xaR4xVmovqXm(acc: unknown, xmm: unknown, base: unknown): unknown {
  const rInv = ((xmm >= 8n) ? 0n : 128n);
  const bInv = ((base >= 8n) ? 0n : 32n);
  const b1 = (rInv + 64n + bInv + 1n);
  return xaR4xRaw(acc, [196n, b1, 122n, 126n, ((al_mod(xmm, 8n) * 8n) + al_mod(base, 8n))]);
}

/** Emit VEX `vmovq xmm, r64` (`66 W=1 0F 6E`). */
// local
function xaR4xVmovqXr(acc: unknown, xmm: unknown, r64: unknown): unknown {
  return xaR4xVex(acc, 1n, 1n, 0n, 0n, 110n, xmm, r64, -1n);
}

/** Emit VEX `vmovq [base], xmm` (`66 0F D6`, L=0, base != rsp/rbp/r12/r13). */
// local
function xaR4xVmovqMx(acc: unknown, base: unknown, xmm: unknown): unknown {
  const rInv = ((xmm >= 8n) ? 0n : 128n);
  const bInv = ((base >= 8n) ? 0n : 32n);
  const b1 = (rInv + 64n + bInv + 1n);
  return xaR4xRaw(acc, [196n, b1, 121n, 214n, ((al_mod(xmm, 8n) * 8n) + al_mod(base, 8n))]);
}

/** Emit legacy `movq xmm, [base]` (`F3 [REX] 0F 7E`, base != rsp/rbp/r12/r13). */
// local
function xaR4xMovqXm(acc: unknown, xmm: unknown, base: unknown): unknown {
  const rex = xaR4xRex(xmm, base);
  const m = ((al_mod(xmm, 8n) * 8n) + al_mod(base, 8n));
  return xaR4xRaw(acc, ((rex === 0n) ? [243n, 15n, 126n, m] : [243n, rex, 15n, 126n, m]));
}

/** Emit legacy `movq [base], xmm` (`66 [REX] 0F D6`, base != rsp/rbp/r12/r13). */
// local
function xaR4xMovqMx(acc: unknown, base: unknown, xmm: unknown): unknown {
  const rex = xaR4xRex(xmm, base);
  const m = ((al_mod(xmm, 8n) * 8n) + al_mod(base, 8n));
  return xaR4xRaw(acc, ((rex === 0n) ? [102n, 15n, 214n, m] : [102n, rex, 15n, 214n, m]));
}

/** Emit one AVX2 byte-op loop (32B/iter) for `op` at label `lbl`: r6=dst, r2=a, r1=b, r8=cnt32 > 0. */
// local
function xaR4xByteOpAvxArm(acc: unknown, lbl: unknown, op: unknown): unknown {
  const a0 = xaAsm(acc, label(lbl), vmovdquYm(0n, 2n, 0n), vmovdquYm(1n, 1n, 0n));
  const a1 = ((op === 0n) ? xaR4xVex(a0, 1n, 0n, 1n, 0n, 252n, 0n, 1n, -1n) : ((op === 1n) ? xaR4xVex(a0, 1n, 0n, 1n, 0n, 248n, 0n, 1n, -1n) : ((op === 2n) ? (() => {
    const b0 = xaR4xVex(a0, 1n, 0n, 1n, 0n, 224n, 2n, 1n, -1n);
    const b1 = xaR4xVex(b0, 1n, 0n, 1n, 0n, 239n, 0n, 1n, -1n);
    const b2 = xaR4xVex(b1, 1n, 0n, 1n, 0n, 219n, 0n, 3n, -1n);
    return xaR4xVex(b2, 1n, 0n, 1n, 2n, 248n, 0n, 0n, -1n);
  })() : ((op === 3n) ? (() => {
    const b0 = xaR4xVex(a0, 1n, 0n, 1n, 0n, 216n, 2n, 1n, -1n);
    const b1 = xaR4xVex(b0, 1n, 0n, 1n, 1n, 216n, 1n, 0n, -1n);
    return xaR4xVex(b1, 1n, 0n, 1n, 2n, 235n, 0n, 1n, -1n);
  })() : ((op === 4n) ? xaR4xVex(a0, 1n, 0n, 1n, 0n, 218n, 0n, 1n, -1n) : xaR4xVex(a0, 1n, 0n, 1n, 0n, 222n, 0n, 1n, -1n))))));
  return xaAsm(
    a1,
    vmovdquMy(6n, 0n, 0n),
    addRi(6n, 32n),
    addRi(2n, 32n),
    addRi(1n, 32n),
    subRi(8n, 32n),
    jcc("ne", lbl),
    vzeroupper(),
    jmp(29n)
  );
}

/** Emit one SSE2 byte-op loop (16B/iter) for `op` at label `lbl`: r6=dst, r2=a, r1=b, r8=cnt16 > 0. */
// local
function xaR4xByteOpSseArm(acc: unknown, lbl: unknown, op: unknown): unknown {
  const a0 = xaAsm(acc, label(lbl), movdquXm(0n, 2n, 0n), movdquXm(1n, 1n, 0n));
  const a1 = ((op === 0n) ? xaR4xSse2(a0, 252n, 0n, 1n) : ((op === 1n) ? xaR4xSse2(a0, 248n, 0n, 1n) : ((op === 2n) ? (() => {
    const b0 = xaAsm(a0, movdqaXx(2n, 0n));
    const b1 = xaR4xSse2(b0, 224n, 2n, 1n);
    const b2 = xaR4xSse2(xaR4xSse2(b1, 239n, 0n, 1n), 219n, 0n, 3n);
    return xaAsm(xaR4xSse2(b2, 248n, 2n, 0n), movdqaXx(0n, 2n));
  })() : ((op === 3n) ? (() => {
    const b0 = xaAsm(a0, movdqaXx(2n, 0n));
    const b1 = xaR4xSse2(b0, 216n, 2n, 1n);
    const b2 = xaR4xSse2(b1, 216n, 1n, 0n);
    return xaAsm(xaR4xSse2(b2, 235n, 2n, 1n), movdqaXx(0n, 2n));
  })() : ((op === 4n) ? xaR4xSse2(a0, 218n, 0n, 1n) : xaR4xSse2(a0, 222n, 0n, 1n))))));
  return xaAsm(
    a1,
    movdquMx(6n, 0n, 0n),
    addRi(6n, 16n),
    addRi(2n, 16n),
    addRi(1n, 16n),
    subRi(8n, 16n),
    jcc("ne", lbl),
    jmp(29n)
  );
}

/** Emit `rt_r4_byte_op_hw(rdi=op, rsi=dst, rdx=a, rcx=b, r8=cnt, r9=mode) -> rax=0`. */
// local
function xaR4xByteOpIr(): unknown {
  const a0 = xaAsm(
    null,
    label("rt_r4_byte_op_hw"),
    subRi(4n, 24n),
    cmpRi(9n, 2n),
    jcc("ne", 10n),
    movRi(0n, 16843009n)
  );
  const a1 = xaR4xVex(xaR4xVmovqXr(a0, 3n, 0n), 2n, 0n, 1n, 0n, 88n, 3n, 3n, -1n);
  const a2 = xaAsm(
    a1,
    cmpRi(7n, 0n),
    jcc("e", 1n),
    cmpRi(7n, 1n),
    jcc("e", 2n),
    cmpRi(7n, 2n),
    jcc("e", 3n),
    cmpRi(7n, 3n),
    jcc("e", 4n),
    cmpRi(7n, 4n),
    jcc("e", 5n),
    jmp(6n)
  );
  const a3 = xaR4xByteOpAvxArm(xaR4xByteOpAvxArm(xaR4xByteOpAvxArm(xaR4xByteOpAvxArm(xaR4xByteOpAvxArm(xaR4xByteOpAvxArm(a2, 1n, 0n), 2n, 1n), 3n, 2n), 4n, 3n), 5n, 4n), 6n, 5n);
  const a4 = xaR4xLd128(xaAsm(a3, label(10n)), 3n, 0n, 0n, [16843009n, 16843009n, 16843009n, 16843009n]);
  const a5 = xaAsm(
    a4,
    cmpRi(7n, 0n),
    jcc("e", 11n),
    cmpRi(7n, 1n),
    jcc("e", 12n),
    cmpRi(7n, 2n),
    jcc("e", 13n),
    cmpRi(7n, 3n),
    jcc("e", 14n),
    cmpRi(7n, 4n),
    jcc("e", 15n),
    jmp(16n)
  );
  const a6 = xaR4xByteOpSseArm(xaR4xByteOpSseArm(xaR4xByteOpSseArm(xaR4xByteOpSseArm(xaR4xByteOpSseArm(xaR4xByteOpSseArm(a5, 11n, 0n), 12n, 1n), 13n, 2n), 14n, 3n), 15n, 4n), 16n, 5n);
  return reverse(xaAsm(a6, label(29n), xorRr(0n, 0n), addRi(4n, 24n), ret()));
}

/**
 * Emit `rt_r4_swizzle4_hw(rdi=dst, rsi=src, rdx=perm, rcx=cnt_px, r8=mode) -> rax=0`.
 * Builds 16B shuffle + OR-0xff masks on `[rsp..rsp+31]`, then runs AVX2 8px/iter or SSSE3 4px/iter.
 */
// local
function xaR4xSwizzle4Ir(): unknown {
  const a0 = xaAsm(
    null,
    label("rt_r4_swizzle4_hw"),
    subRi(4n, 56n),
    xorRr(9n, 9n),
    label(1n),
    movRr(10n, 9n),
    andRi(10n, 3n),
    movRr(11n, 10n),
    addRr(11n, 11n),
    addRr(11n, 10n),
    movRr(0n, 2n),
    movRr(1n, 1n),
    movMr(4n, 32n, 1n),
    movRr(1n, 11n),
    shrRcl(0n),
    andRi(0n, 7n),
    movRm(1n, 4n, 32n),
    movRr(10n, 9n),
    andRi(10n, -4n),
    cmpRi(0n, 4n),
    jcc("ge", 2n),
    addRr(0n, 10n),
    movMr8(4n, 0n, 0n),
    xorRr(0n, 0n),
    movMr8(4n, 16n, 0n),
    jmp(3n),
    label(2n),
    movRi(10n, 128n),
    movMr8(4n, 0n, 10n),
    cmpRi(0n, 5n),
    movRi(10n, 0n),
    movRi(11n, 255n),
    cmovcc("e", 10n, 11n),
    movMr8(4n, 16n, 10n),
    label(3n),
    addRi(4n, 1n),
    addRi(9n, 1n),
    cmpRi(9n, 16n),
    jcc("b", 1n),
    subRi(4n, 16n),
    cmpRi(8n, 2n),
    jcc("ne", 5n)
  );
  const a1 = xaR4xVxmmMem(xaR4xVxmmMem(a0, null, 1n, 4n, 0n), null, 2n, 4n, 16n);
  const a2 = xaR4xVex(xaR4xVex(a1, 3n, 0n, 1n, 1n, 56n, 1n, 1n, 1n), 3n, 0n, 1n, 2n, 56n, 2n, 2n, 1n);
  const a3 = xaAsm(a2, label(4n), vmovdquYm(0n, 6n, 0n));
  const a4 = xaR4xVex(xaR4xVex(a3, 2n, 0n, 1n, 0n, 0n, 0n, 1n, -1n), 1n, 0n, 1n, 0n, 235n, 0n, 2n, -1n);
  const a5 = xaAsm(
    a4,
    vmovdquMy(7n, 0n, 0n),
    addRi(7n, 32n),
    addRi(6n, 32n),
    subRi(1n, 8n),
    jcc("ne", 4n),
    vzeroupper(),
    jmp(9n),
    label(5n),
    movdquXm(1n, 4n, 0n),
    movdquXm(2n, 4n, 16n),
    label(6n),
    movdquXm(0n, 6n, 0n)
  );
  const a6 = xaR4xSse2(xaR4xSse38(a5, 0n, 0n, 1n), 235n, 0n, 2n);
  return reverse(
    xaAsm(
      a6,
      movdquMx(7n, 0n, 0n),
      addRi(7n, 16n),
      addRi(6n, 16n),
      subRi(1n, 4n),
      jcc("ne", 6n),
      label(9n),
      xorRr(0n, 0n),
      addRi(4n, 56n),
      ret()
    )
  );
}

/**
 * Emit `rt_r4_deinterleave_hw(rdi=dst, rsi=dstr, rdx=src, rcx=ch, r8=cnt16, r9=mode) -> rax=0`.
 * SSSE3 16 pixels/iter for ch in {2, 3, 4} (dst planes at rdi + c*rsi).
 */
// local
function xaR4xDeinterleaveIr(): unknown {
  const a0 = xaAsm(
    null,
    label("rt_r4_deinterleave_hw"),
    subRi(4n, 104n),
    movRr(10n, 7n),
    addRr(10n, 6n),
    movRr(11n, 10n),
    addRr(11n, 6n),
    movRr(9n, 11n),
    addRr(9n, 6n),
    cmpRi(1n, 2n),
    jcc("e", 1n),
    cmpRi(1n, 4n),
    jcc("e", 4n),
    jmp(7n)
  );
  const a1 = xaR4xLd128(xaAsm(a0, label(1n)), 5n, 0n, 0n, [100925952n, 235670024n, 117768961n, 252513033n]);
  const a2 = xaAsm(a1, label(2n), movdquXm(0n, 2n, 0n), movdquXm(1n, 2n, 16n));
  const a3 = xaR4xSse38(xaR4xSse38(a2, 0n, 0n, 5n), 0n, 1n, 5n);
  const a4 = xaR4xSse2(xaR4xSse2(xaAsm(a3, movdqaXx(2n, 0n)), 108n, 0n, 1n), 109n, 2n, 1n);
  const a5 = xaAsm(
    a4,
    movdquMx(7n, 0n, 0n),
    movdquMx(10n, 0n, 2n),
    addRi(7n, 16n),
    addRi(10n, 16n),
    addRi(2n, 32n),
    subRi(8n, 16n),
    jcc("ne", 2n),
    jmp(9n)
  );
  const a6 = xaR4xLd128(xaAsm(a5, label(4n)), 5n, 0n, 0n, [201851904n, 218694913n, 235537922n, 252380931n]);
  const a7 = xaAsm(
    a6,
    label(5n),
    movdquXm(0n, 2n, 0n),
    movdquXm(1n, 2n, 16n),
    movdquXm(2n, 2n, 32n),
    movdquXm(3n, 2n, 48n)
  );
  const a8 = xaR4xSse38(xaR4xSse38(xaR4xSse38(xaR4xSse38(a7, 0n, 0n, 5n), 0n, 1n, 5n), 0n, 2n, 5n), 0n, 3n, 5n);
  const a9 = xaR4xSse2(xaR4xSse2(xaAsm(a8, movdqaXx(4n, 0n), movdqaXx(6n, 2n)), 98n, 0n, 1n), 106n, 4n, 1n);
  const aa = xaR4xSse2(xaR4xSse2(a9, 98n, 2n, 3n), 106n, 6n, 3n);
  const ab = xaR4xSse2(xaR4xSse2(xaAsm(aa, movdqaXx(1n, 0n), movdqaXx(3n, 4n)), 108n, 0n, 2n), 109n, 1n, 2n);
  const ac = xaR4xSse2(xaR4xSse2(ab, 108n, 4n, 6n), 109n, 3n, 6n);
  const ad = xaAsm(
    ac,
    movdquMx(7n, 0n, 0n),
    movdquMx(10n, 0n, 1n),
    movdquMx(11n, 0n, 4n),
    movdquMx(9n, 0n, 3n),
    addRi(7n, 16n),
    addRi(10n, 16n),
    addRi(11n, 16n),
    addRi(9n, 16n),
    addRi(2n, 64n),
    subRi(8n, 16n),
    jcc("ne", 5n),
    jmp(9n)
  );
  const am = xaAsm(
    ad,
    label(7n),
    label(8n),
    xorRr(0n, 0n),
    label(6n),
    movzxRm8(1n, 2n, 0n),
    movMr8(7n, 0n, 1n),
    movzxRm8(1n, 2n, 1n),
    movMr8(10n, 0n, 1n),
    movzxRm8(1n, 2n, 2n),
    movMr8(11n, 0n, 1n),
    addRi(2n, 3n),
    addRi(7n, 1n),
    addRi(10n, 1n),
    addRi(11n, 1n),
    addRi(0n, 1n),
    cmpRi(0n, 16n),
    jcc("b", 6n),
    subRi(8n, 16n),
    jcc("ne", 8n)
  );
  return reverse(xaAsm(am, label(9n), xorRr(0n, 0n), addRi(4n, 104n), ret()));
}

/**
 * Emit `rt_r4_interleave_hw(rdi=dst, rsi=src, rdx=sstr, rcx=ch, r8=cnt16, r9=mode) -> rax=0`.
 * SSSE3 16 pixels/iter for ch in {2, 3, 4} (src planes at rsi + c*rdx).
 */
// local
function xaR4xInterleaveIr(): unknown {
  const a0 = xaAsm(
    null,
    label("rt_r4_interleave_hw"),
    movRr(10n, 6n),
    addRr(10n, 2n),
    movRr(11n, 10n),
    addRr(11n, 2n),
    movRr(9n, 11n),
    addRr(9n, 2n),
    cmpRi(1n, 2n),
    jcc("e", 1n),
    cmpRi(1n, 4n),
    jcc("e", 4n),
    jmp(7n)
  );
  const a1 = xaAsm(a0, label(1n), movdquXm(0n, 6n, 0n), movdquXm(1n, 10n, 0n), movdqaXx(2n, 0n));
  const a2 = xaR4xSse2(xaR4xSse2(a1, 96n, 0n, 1n), 104n, 2n, 1n);
  const a3 = xaAsm(
    a2,
    movdquMx(7n, 0n, 0n),
    movdquMx(7n, 16n, 2n),
    addRi(7n, 32n),
    addRi(6n, 16n),
    addRi(10n, 16n),
    subRi(8n, 16n),
    jcc("ne", 1n),
    jmp(9n)
  );
  const a4 = xaAsm(
    a3,
    label(4n),
    movdquXm(0n, 6n, 0n),
    movdquXm(1n, 10n, 0n),
    movdquXm(2n, 11n, 0n),
    movdquXm(3n, 9n, 0n),
    movdqaXx(4n, 0n),
    movdqaXx(5n, 2n)
  );
  const a5 = xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(a4, 96n, 0n, 1n), 104n, 4n, 1n), 96n, 2n, 3n), 104n, 5n, 3n);
  const a6 = xaR4xSse2(xaR4xSse2(xaAsm(a5, movdqaXx(1n, 0n), movdqaXx(3n, 4n)), 97n, 0n, 2n), 105n, 1n, 2n);
  const a7 = xaR4xSse2(xaR4xSse2(a6, 97n, 4n, 5n), 105n, 3n, 5n);
  const a8 = xaAsm(
    a7,
    movdquMx(7n, 0n, 0n),
    movdquMx(7n, 16n, 1n),
    movdquMx(7n, 32n, 4n),
    movdquMx(7n, 48n, 3n),
    addRi(7n, 64n),
    addRi(6n, 16n),
    addRi(10n, 16n),
    addRi(11n, 16n),
    addRi(9n, 16n),
    subRi(8n, 16n),
    jcc("ne", 4n),
    jmp(9n)
  );
  const a9 = xaAsm(
    a8,
    label(7n),
    xorRr(0n, 0n),
    label(6n),
    movzxRm8(1n, 6n, 0n),
    movMr8(7n, 0n, 1n),
    movzxRm8(1n, 10n, 0n),
    movMr8(7n, 1n, 1n),
    movzxRm8(1n, 11n, 0n),
    movMr8(7n, 2n, 1n),
    addRi(7n, 3n),
    addRi(6n, 1n),
    addRi(10n, 1n),
    addRi(11n, 1n),
    addRi(0n, 1n),
    cmpRi(0n, 16n),
    jcc("b", 6n),
    subRi(8n, 16n),
    jcc("ne", 7n)
  );
  return reverse(xaAsm(a9, label(9n), xorRr(0n, 0n), ret()));
}

/**
 * Emit VEX lane-loader for `rt_r4_macc_u8_hw` AVX2 path: loads 16 u8s from `[r11]` with stride `r10` into `xmm2`,
 * using masks in `xmm6` (even), `xmm7` (dup-even), `xmm8` (stride-4) and clobbering `rax, xmm3, xmm4, xmm5`.
 */
// local
function xaR4xMaccLoadAvx(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    cmpRi(10n, 1n),
    jcc("e", 11n),
    cmpRi(10n, -4n),
    jcc("e", 12n),
    cmpRi(10n, -2n),
    jcc("e", 13n),
    cmpRi(10n, 0n),
    jcc("e", 14n),
    cmpRi(10n, 2n),
    jcc("e", 15n),
    cmpRi(10n, 4n),
    jcc("e", 16n),
    jmp(17n)
  );
  const a1 = xaAsm(xaR4xVxmmMem(xaAsm(a0, label(11n)), null, 2n, 11n, 0n), addRi(11n, 16n), jmp(18n));
  const a2 = xaAsm(
    xaR4xVex(xaR4xVxmmMem(xaAsm(a1, label(12n)), null, 2n, 11n, 0n), 2n, 0n, 0n, 2n, 0n, 2n, 7n, -1n),
    addRi(11n, 16n),
    jmp(18n)
  );
  const a3 = xaAsm(
    xaR4xVex(xaR4xVmovqXm(xaAsm(a2, label(13n)), 2n, 11n), 1n, 0n, 0n, 2n, 96n, 2n, 2n, -1n),
    addRi(11n, 8n),
    jmp(18n)
  );
  const a4 = xaAsm(
    xaR4xVex(xaR4xVmovqXr(xaAsm(a3, label(14n), movzxRm8(0n, 11n, 0n)), 2n, 0n), 2n, 0n, 0n, 0n, 120n, 2n, 2n, -1n),
    jmp(18n)
  );
  const a5 = xaR4xVex(xaR4xVex(xaR4xVxmmMem(xaR4xVxmmMem(xaAsm(a4, label(15n)), null, 2n, 11n, 0n), null, 3n, 11n, 16n), 2n, 0n, 0n, 2n, 0n, 2n, 6n, -1n), 2n, 0n, 0n, 3n, 0n, 3n, 6n, -1n);
  const a6 = xaAsm(xaR4xVex(a5, 1n, 0n, 0n, 2n, 108n, 2n, 3n, -1n), addRi(11n, 32n), jmp(18n));
  const a7 = xaR4xVxmmMem(xaR4xVxmmMem(xaR4xVxmmMem(xaR4xVxmmMem(xaAsm(a6, label(16n)), null, 2n, 11n, 0n), null, 3n, 11n, 16n), null, 4n, 11n, 32n), null, 5n, 11n, 48n);
  const a8 = xaR4xVex(xaR4xVex(xaR4xVex(xaR4xVex(a7, 2n, 0n, 0n, 2n, 0n, 2n, 8n, -1n), 2n, 0n, 0n, 3n, 0n, 3n, 8n, -1n), 2n, 0n, 0n, 4n, 0n, 4n, 8n, -1n), 2n, 0n, 0n, 5n, 0n, 5n, 8n, -1n);
  const a9 = xaAsm(
    xaR4xVex(xaR4xVex(xaR4xVex(a8, 1n, 0n, 0n, 2n, 98n, 2n, 3n, -1n), 1n, 0n, 0n, 4n, 98n, 4n, 5n, -1n), 1n, 0n, 0n, 2n, 108n, 2n, 4n, -1n),
    addRi(11n, 64n),
    jmp(18n)
  );
  const aa = xaAsm(
    a9,
    label(17n),
    xorRr(0n, 0n),
    label(19n),
    movzxRm8(3n, 11n, 0n),
    movMr8(4n, 64n, 3n),
    addRi(4n, 1n),
    addRi(11n, 3n),
    addRi(0n, 1n),
    cmpRi(0n, 16n),
    jcc("b", 19n),
    subRi(4n, 16n)
  );
  return xaAsm(xaR4xVxmmMem(aa, null, 2n, 4n, 64n), label(18n));
}

/** Emit one contiguous stride-1 lane accumulation for `rt_r4_macc_u8_hw` AVX2 fast path (16 u8s from [preg] * cymm). */
// local
function xaR4xMaccSt1Lane(acc: unknown, preg: unknown, cymm: unknown): unknown {
  const a0 = xaAsm(xaR4xVxmmMem(acc, null, 2n, preg, 0n), addRi(preg, 16n));
  const a1 = xaR4xVex(xaR4xVex(xaR4xVex(a0, 2n, 0n, 1n, 0n, 49n, 3n, 2n, -1n), 2n, 0n, 1n, 3n, 64n, 3n, cymm, -1n), 1n, 0n, 1n, 0n, 254n, 0n, 3n, -1n);
  return xaR4xVex(xaR4xVex(xaR4xVex(xaR4xVex(a1, 1n, 0n, 0n, 4n, 115n, 3n, 2n, 8n), 2n, 0n, 1n, 0n, 49n, 4n, 4n, -1n), 2n, 0n, 1n, 4n, 64n, 4n, cymm, -1n), 1n, 0n, 1n, 1n, 254n, 1n, 4n, -1n);
}

/**
 * Emit register-resident all-stride-1 AVX2 fast path for `rt_r4_macc_u8_hw` (nl in 2..4, zero stack/branch loop).
 * Guards ptrs[2..3]/spec[32..40] loads behind nl>=3 and nl==4 so callers need only provide active lane slots.
 */
// local
function xaR4xMaccAvxSt1(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    movRm(3n, 2n, 0n),
    cmpRi(3n, 2n),
    jcc("b", 34n),
    cmpRi(3n, 4n),
    jcc("a", 34n),
    movRm(0n, 2n, 48n),
    cmpRi(0n, 1n),
    jcc("ne", 34n),
    movRm(0n, 2n, 56n),
    cmpRi(0n, 1n),
    jcc("ne", 34n),
    cmpRi(3n, 3n),
    jcc("b", 35n),
    movRm(0n, 2n, 64n),
    cmpRi(0n, 1n),
    jcc("ne", 34n),
    cmpRi(3n, 4n),
    jcc("b", 35n),
    movRm(0n, 2n, 72n),
    cmpRi(0n, 1n),
    jcc("ne", 34n),
    label(35n),
    movRm(8n, 6n, 0n),
    movRm(9n, 6n, 8n)
  );
  const a1 = xaR4xVex(xaR4xVmovqXr(xaAsm(a0, movRm(0n, 2n, 16n)), 11n, 0n), 2n, 0n, 1n, 0n, 88n, 11n, 11n, -1n);
  const a2 = xaR4xVex(xaR4xVmovqXr(xaAsm(a1, movRm(0n, 2n, 24n)), 12n, 0n), 2n, 0n, 1n, 0n, 88n, 12n, 12n, -1n);
  const a3 = xaR4xVex(xaR4xVmovqXr(xaAsm(a2, cmpRi(3n, 3n), jcc("b", 31n), movRm(10n, 6n, 16n), movRm(0n, 2n, 32n)), 13n, 0n), 2n, 0n, 1n, 0n, 88n, 13n, 13n, -1n);
  const a4 = xaR4xVex(xaR4xVmovqXr(xaAsm(a3, cmpRi(3n, 4n), jcc("b", 31n), movRm(11n, 6n, 24n), movRm(0n, 2n, 40n)), 14n, 0n), 2n, 0n, 1n, 0n, 88n, 14n, 14n, -1n);
  const a5 = xaR4xVex(xaR4xVex(xaAsm(a4, label(31n)), 1n, 0n, 1n, 0n, 111n, 0n, 9n, -1n), 1n, 0n, 1n, 0n, 111n, 1n, 9n, -1n);
  const a6 = xaR4xMaccSt1Lane(xaR4xMaccSt1Lane(a5, 8n, 11n), 9n, 12n);
  const a7 = xaR4xMaccSt1Lane(xaAsm(a6, cmpRi(3n, 2n), jcc("e", 33n)), 10n, 13n);
  const a8 = xaR4xMaccSt1Lane(xaAsm(a7, cmpRi(3n, 3n), jcc("e", 33n)), 11n, 14n);
  const a9 = xaR4xVex(xaR4xVex(xaR4xVex(xaR4xVex(xaR4xVex(xaR4xVex(xaAsm(a8, label(33n)), 1n, 0n, 1n, 0n, 226n, 0n, 10n, -1n), 1n, 0n, 1n, 1n, 226n, 1n, 10n, -1n), 1n, 0n, 1n, 0n, 107n, 0n, 1n, -1n), 3n, 1n, 1n, 0n, 0n, 0n, 0n, 216n), 1n, 0n, 1n, 0n, 103n, 0n, 0n, -1n), 3n, 1n, 1n, 0n, 0n, 0n, 0n, 216n);
  return xaAsm(
    xaR4xVxmmMem(a9, true, 0n, 7n, 0n),
    addRi(7n, 16n),
    subRi(1n, 16n),
    jcc("ne", 31n),
    vzeroupper(),
    jmp(29n),
    label(34n)
  );
}

/**
 * Emit `rt_r4_macc_u8_hw(rdi=dst, rsi=ptrs, rdx=spec, rcx=cnt16, r8=mode) -> rax=0`.
 * AVX2 (mode==2): unified 32-bit `vpmulld` handling all |c_k| <= 65535 at 16 B/iter (plus stride-1 fast path).
 * SSSE3 (mode==1): narrow |c_k| <= 32767 via 16-bit `pmaddwd` at 8 B/iter (looped 2x = 16 B/iter).
 */
// local
function xaR4xMaccAvxBody(acc: unknown): unknown {
  const a3 = xaR4xVmovqXr(xaAsm(
    xaR4xVex(xaR4xVmovqXr(xaAsm(acc, movRm(0n, 2n, 80n)), 9n, 0n), 2n, 0n, 1n, 0n, 88n, 9n, 9n, -1n),
    movRm(0n, 2n, 88n)
  ), 10n, 0n);
  const as = xaR4xMaccAvxSt1(a3);
  const a0 = xaR4xSt32s(xaR4xSt32s(xaR4xSt32s(as, 0n, 0n, [100925952n, 235670024n, -2139062144n, -2139062144n]), 0n, 16n, [33685504n, 101057540n, 168429576n, 235801612n]), 0n, 32n, [201851904n, -2139062144n, -2139062144n, -2139062144n]);
  const a1 = xaR4xVxmmMem(xaR4xVxmmMem(xaR4xVxmmMem(a0, null, 6n, 4n, 0n), null, 7n, 4n, 16n), null, 8n, 4n, 32n);
  const a4 = xaAsm(
    xaR4xVex(xaR4xVex(xaAsm(
      a1,
      movRm(0n, 6n, 0n),
      movMr(4n, 80n, 0n),
      movRm(0n, 6n, 8n),
      movMr(4n, 88n, 0n),
      movRm(0n, 6n, 16n),
      movMr(4n, 96n, 0n),
      movRm(0n, 6n, 24n),
      movMr(4n, 104n, 0n),
      label(1n)
    ), 1n, 0n, 1n, 0n, 111n, 0n, 9n, -1n), 1n, 0n, 1n, 0n, 111n, 1n, 9n, -1n),
    xorRr(9n, 9n),
    label(2n),
    movRr(0n, 9n),
    shlRi(0n, 3n),
    addRr(0n, 4n),
    movRm(11n, 0n, 80n),
    movRr(0n, 9n),
    shlRi(0n, 3n),
    addRr(0n, 2n),
    movRm(10n, 0n, 48n)
  );
  const a5 = xaR4xMaccLoadAvx(a4);
  const a6 = xaAsm(
    a5,
    movRr(0n, 9n),
    shlRi(0n, 3n),
    addRr(0n, 4n),
    movMr(0n, 80n, 11n),
    movRr(0n, 9n),
    shlRi(0n, 3n),
    addRr(0n, 2n),
    movRm(0n, 0n, 16n)
  );
  const a7 = xaR4xVex(xaR4xVmovqXr(a6, 5n, 0n), 2n, 0n, 1n, 0n, 88n, 5n, 5n, -1n);
  const a8 = xaR4xVex(xaR4xVex(xaR4xVex(a7, 2n, 0n, 1n, 0n, 49n, 3n, 2n, -1n), 2n, 0n, 1n, 3n, 64n, 3n, 5n, -1n), 1n, 0n, 1n, 0n, 254n, 0n, 3n, -1n);
  const a9 = xaR4xVex(xaR4xVex(xaR4xVex(xaR4xVex(a8, 1n, 0n, 0n, 4n, 115n, 3n, 2n, 8n), 2n, 0n, 1n, 0n, 49n, 4n, 4n, -1n), 2n, 0n, 1n, 4n, 64n, 4n, 5n, -1n), 1n, 0n, 1n, 1n, 254n, 1n, 4n, -1n);
  const aa = xaAsm(a9, addRi(9n, 1n), movRm(0n, 2n, 0n), cmpRr(9n, 0n), jcc("b", 2n));
  const ab = xaR4xVex(xaR4xVex(xaR4xVex(xaR4xVex(xaR4xVex(xaR4xVex(aa, 1n, 0n, 1n, 0n, 226n, 0n, 10n, -1n), 1n, 0n, 1n, 1n, 226n, 1n, 10n, -1n), 1n, 0n, 1n, 0n, 107n, 0n, 1n, -1n), 3n, 1n, 1n, 0n, 0n, 0n, 0n, 216n), 1n, 0n, 1n, 0n, 103n, 0n, 0n, -1n), 3n, 1n, 1n, 0n, 0n, 0n, 0n, 216n);
  return xaAsm(
    xaR4xVxmmMem(ab, true, 0n, 7n, 0n),
    addRi(7n, 16n),
    subRi(1n, 16n),
    jcc("ne", 1n),
    vzeroupper(),
    jmp(29n)
  );
}

/** Emit SSSE3 narrow-coeff body for `rt_r4_macc_u8_hw` (mode==1, |c_k| <= 32767, 16 B/iter via 2x8B pmaddwd). */
// local
function xaR4xMaccSseBody(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label(20n),
    movRm(0n, 6n, 0n),
    movMr(4n, 80n, 0n),
    movRm(0n, 6n, 8n),
    movMr(4n, 88n, 0n),
    movRm(0n, 6n, 16n),
    movMr(4n, 96n, 0n),
    movRm(0n, 6n, 24n),
    movMr(4n, 104n, 0n),
    movRm(0n, 2n, 80n),
    movqXr(9n, 0n),
    pshufdXxi(9n, 9n, 0n),
    movRm(0n, 2n, 88n),
    movqXr(10n, 0n),
    pxorXx(11n, 11n),
    label(21n),
    movdqaXx(0n, 9n),
    movdqaXx(1n, 9n),
    xorRr(9n, 9n),
    label(22n),
    movRr(0n, 9n),
    shlRi(0n, 3n),
    addRr(0n, 4n),
    movRm(11n, 0n, 80n),
    movRr(0n, 9n),
    shlRi(0n, 3n),
    addRr(0n, 2n),
    movRm(10n, 0n, 48n),
    xorRr(0n, 0n),
    label(23n),
    cmpRi(10n, 0n),
    jcc("e", 24n),
    cmpRi(10n, 0n),
    jcc("g", 25n),
    movRr(3n, 0n),
    shrRi(3n, 1n),
    cmpRi(10n, -4n),
    jcc("ne", 26n),
    addRr(3n, 3n),
    jmp(26n),
    label(24n),
    xorRr(3n, 3n),
    jmp(26n),
    label(25n),
    movRr(3n, 0n),
    imulRr(3n, 10n),
    label(26n),
    addRr(3n, 11n),
    movzxRm8(3n, 3n, 0n),
    movMr8(4n, 64n, 3n),
    addRi(4n, 1n),
    addRi(0n, 1n),
    cmpRi(0n, 8n),
    jcc("b", 23n),
    subRi(4n, 8n),
    cmpRi(10n, 0n),
    jcc("e", 27n),
    cmpRi(10n, 0n),
    jcc("g", 28n),
    movRi(3n, 4n),
    cmpRi(10n, -4n),
    jcc("ne", 30n),
    movRi(3n, 8n),
    label(30n),
    addRr(11n, 3n),
    jmp(27n),
    label(28n),
    movRr(3n, 10n),
    shlRi(3n, 3n),
    addRr(11n, 3n),
    label(27n),
    movRr(0n, 9n),
    shlRi(0n, 3n),
    addRr(0n, 4n),
    movMr(0n, 80n, 11n),
    movRr(0n, 9n),
    shlRi(0n, 3n),
    addRr(0n, 2n),
    movRm(0n, 0n, 16n),
    andRi(0n, 65535n),
    movqXr(5n, 0n),
    pshufdXxi(5n, 5n, 0n)
  );
  const a2 = xaR4xSse2(xaAsm(a0, movdquXm(2n, 4n, 64n)), 96n, 2n, 11n);
  const a3 = xaR4xSse2(xaR4xSse2(xaR4xSse2(xaAsm(a2, movdqaXx(3n, 2n)), 97n, 3n, 11n), 245n, 3n, 5n), 254n, 0n, 3n);
  const a4 = xaR4xSse2(xaR4xSse2(xaR4xSse2(a3, 105n, 2n, 11n), 245n, 2n, 5n), 254n, 1n, 2n);
  const a5 = xaAsm(a4, addRi(9n, 1n), movRm(0n, 2n, 0n), cmpRr(9n, 0n), jcc("b", 22n));
  const a6 = xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(a5, 226n, 0n, 10n), 226n, 1n, 10n), 107n, 0n, 1n), 103n, 0n, 0n);
  return xaAsm(xaR4xMovqMx(a6, 7n, 0n), addRi(7n, 8n), subRi(1n, 8n), jcc("ne", 21n));
}

/** Emit `rt_r4_macc_u8_hw(rdi=dst, rsi=ptrs, rdx=spec, rcx=cnt16, r8=mode) -> rax=0`. */
// local
function xaR4xMaccU8Ir(): unknown {
  const a0 = xaAsm(null, label("rt_r4_macc_u8_hw"), push(3n), subRi(4n, 120n), cmpRi(8n, 2n), jcc("ne", 20n));
  const a1 = xaR4xMaccSseBody(xaR4xMaccAvxBody(a0));
  return reverse(xaAsm(a1, label(29n), xorRr(0n, 0n), addRi(4n, 120n), pop(3n), ret()));
}

/**
 * Emit `rt_r4_resample_h_hw(rdi=dst16, rsi=src, rdx=tidx, rcx=tw, r8=toff, r9=params) -> rax=0`.
 * AVX2 ch==4 horizontal resampler with exact 64-bit `vpmuldq`/`vpaddq` accumulators + deterministic clamp_i32.
 */
// local
function xaR4xResampleHIr(): unknown {
  const a0 = xaAsm(
    null,
    label("rt_r4_resample_h_hw"),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 40n),
    movRr(12n, 7n),
    movRr(13n, 6n),
    movRr(14n, 2n),
    movRr(15n, 1n),
    movRr(3n, 9n),
    xorRr(10n, 10n),
    label(1n),
    movRm(0n, 3n, 0n),
    cmpRr(10n, 0n),
    jcc("ae", 9n),
    movRr(0n, 10n),
    shlRi(0n, 3n),
    addRr(0n, 8n),
    movRm(11n, 0n, 0n),
    movRm(9n, 0n, 8n)
  );
  const a1 = xaAsm(
    xaR4xVex(a0, 1n, 0n, 1n, 0n, 239n, 0n, 0n, -1n),
    label(2n),
    cmpRr(11n, 9n),
    jcc("ae", 3n),
    movRr(0n, 11n),
    shlRi(0n, 3n),
    addRr(0n, 14n),
    movRm(0n, 0n, 0n),
    shlRi(0n, 2n),
    addRr(0n, 13n)
  );
  const a2 = xaR4xVex(xaR4xVex(xaR4xVmovdXm(a1, 1n, 0n), 2n, 0n, 0n, 0n, 49n, 1n, 1n, -1n), 2n, 0n, 1n, 0n, 37n, 1n, 1n, -1n);
  const a3 = xaAsm(a2, movRr(0n, 11n), shlRi(0n, 3n), addRr(0n, 15n), movRm(0n, 0n, 0n));
  const a4 = xaR4xVex(xaR4xVex(xaR4xVex(xaR4xVmovqXr(a3, 2n, 0n), 2n, 0n, 1n, 0n, 89n, 2n, 2n, -1n), 2n, 0n, 1n, 1n, 40n, 1n, 2n, -1n), 1n, 0n, 1n, 0n, 212n, 0n, 1n, -1n);
  const a5 = xaAsm(
    a4,
    addRi(11n, 1n),
    jmp(2n),
    label(3n),
    vmovdquMy(4n, 0n, 0n),
    xorRr(11n, 11n),
    label(4n),
    movRr(0n, 11n),
    shlRi(0n, 3n),
    addRr(0n, 4n),
    movRm(0n, 0n, 0n),
    movRm(1n, 3n, 16n),
    cmpRi(1n, 0n),
    jcc("ne", 5n),
    movRm(1n, 3n, 24n),
    addRr(0n, 1n),
    movRm(1n, 3n, 32n),
    sarRcl(0n),
    jmp(6n),
    label(5n),
    shlRi(0n, 8n),
    movRm(1n, 3n, 24n),
    addRr(0n, 1n),
    xorRr(2n, 2n),
    movRm(1n, 3n, 32n),
    divR(1n),
    label(6n),
    movRi(1n, -2147483648n),
    cmpRr(0n, 1n),
    cmovcc("l", 0n, 1n),
    movRi(1n, 2147483647n),
    cmpRr(0n, 1n),
    cmovcc("g", 0n, 1n),
    movRr(1n, 10n),
    shlRi(1n, 2n),
    addRr(1n, 11n),
    shlRi(1n, 2n),
    addRr(1n, 12n),
    movMr32(1n, 0n, 0n),
    addRi(11n, 1n),
    cmpRi(11n, 4n),
    jcc("b", 4n),
    addRi(10n, 1n),
    jmp(1n)
  );
  return reverse(
    xaAsm(
      a5,
      label(9n),
      vzeroupper(),
      xorRr(0n, 0n),
      addRi(4n, 40n),
      pop(15n),
      pop(14n),
      pop(13n),
      pop(12n),
      pop(3n),
      ret()
    )
  );
}

/**
 * Emit `rt_r4_resample_v16_hw(rdi=dst, rsi=hbuf, rdx=hstr, rcx=tidx, r8=tw, r9=desc) -> rax=0`.
 * AVX2 vertical resampler with exact 64-bit `vpmovsxdq`+`vpmuldq`+`vpaddq` accumulators for all i32 hbuf values.
 */
// local
function xaR4xResampleV16Ir(): unknown {
  const a0 = xaAsm(
    null,
    label("rt_r4_resample_v16_hw"),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 40n),
    movRr(12n, 7n),
    movRr(13n, 6n),
    movRr(14n, 1n),
    movRr(15n, 8n),
    movRr(3n, 9n),
    movMr(4n, 32n, 2n),
    xorRr(10n, 10n),
    label(1n),
    movRm(0n, 3n, 8n),
    cmpRr(10n, 0n),
    jcc("ae", 9n),
    movRm(11n, 3n, 16n),
    movRm(9n, 3n, 24n)
  );
  const a1 = xaAsm(
    xaR4xVex(a0, 1n, 0n, 1n, 0n, 239n, 0n, 0n, -1n),
    label(2n),
    cmpRr(11n, 9n),
    jcc("ae", 3n),
    movRr(0n, 11n),
    shlRi(0n, 3n),
    addRr(0n, 14n),
    movRm(0n, 0n, 0n),
    movRm(1n, 3n, 32n),
    subRr(0n, 1n),
    movRm(1n, 4n, 32n),
    imulRr(0n, 1n),
    addRr(0n, 10n),
    shlRi(0n, 2n),
    addRr(0n, 13n)
  );
  const a2 = xaR4xVex(xaR4xVxmmMem(a1, null, 1n, 0n, 0n), 2n, 0n, 1n, 0n, 37n, 1n, 1n, -1n);
  const a3 = xaAsm(a2, movRr(0n, 11n), shlRi(0n, 3n), addRr(0n, 15n), movRm(0n, 0n, 0n));
  const a4 = xaR4xVex(xaR4xVex(xaR4xVex(xaR4xVmovqXr(a3, 2n, 0n), 2n, 0n, 1n, 0n, 89n, 2n, 2n, -1n), 2n, 0n, 1n, 1n, 40n, 1n, 2n, -1n), 1n, 0n, 1n, 0n, 212n, 0n, 1n, -1n);
  const a5 = xaAsm(
    a4,
    addRi(11n, 1n),
    jmp(2n),
    label(3n),
    vmovdquMy(4n, 0n, 0n),
    xorRr(11n, 11n),
    label(4n),
    movRr(0n, 11n),
    shlRi(0n, 3n),
    addRr(0n, 4n),
    movRm(0n, 0n, 0n),
    movRm(1n, 3n, 48n),
    addRr(0n, 1n),
    movRm(1n, 3n, 40n),
    cmpRi(1n, 0n),
    jcc("ne", 5n),
    movRm(1n, 3n, 56n),
    sarRcl(0n),
    jmp(7n),
    label(5n),
    cmpRi(0n, 0n),
    jcc("g", 6n),
    xorRr(0n, 0n),
    jmp(7n),
    label(6n),
    xorRr(2n, 2n),
    movRm(1n, 3n, 56n),
    divR(1n),
    label(7n),
    xorRr(1n, 1n),
    cmpRi(0n, 0n),
    cmovcc("l", 0n, 1n),
    movRi(1n, 255n),
    cmpRi(0n, 255n),
    cmovcc("g", 0n, 1n),
    movRr(1n, 10n),
    addRr(1n, 11n),
    addRr(1n, 12n),
    movMr8(1n, 0n, 0n),
    addRi(11n, 1n),
    cmpRi(11n, 4n),
    jcc("b", 4n),
    addRi(10n, 4n),
    jmp(1n)
  );
  return reverse(
    xaAsm(
      a5,
      label(9n),
      vzeroupper(),
      xorRr(0n, 0n),
      addRi(4n, 40n),
      pop(15n),
      pop(14n),
      pop(13n),
      pop(12n),
      pop(3n),
      ret()
    )
  );
}

/** Dispatch R4 hand-assembled x86-64 SysV `x64-hw-leaf` routines by name (returns nil if not an R4 leaf). */
export function xaX64R4MediaLeafIr(fname: unknown): unknown {
  if (al_equal(fname, "rt_r4_byte_op_hw")) {
    return xaR4xByteOpIr();
  } else if (al_equal(fname, "rt_r4_swizzle4_hw")) {
    return xaR4xSwizzle4Ir();
  } else if (al_equal(fname, "rt_r4_deinterleave_hw")) {
    return xaR4xDeinterleaveIr();
  } else if (al_equal(fname, "rt_r4_interleave_hw")) {
    return xaR4xInterleaveIr();
  } else if (al_equal(fname, "rt_r4_macc_u8_hw")) {
    return xaR4xMaccU8Ir();
  } else if (al_equal(fname, "rt_r4_resample_h_hw")) {
    return xaR4xResampleHIr();
  } else if (al_equal(fname, "rt_r4_resample_v16_hw")) {
    return xaR4xResampleV16Ir();
  } else if (al_equal(fname, "rt_w1x_eq_bytes_avx_val")) {
    return xaR4xEqBytesAvxValIr();
  } else {
    return xaX64R5MediaLeafIr(fname);
  }
}

/** Emit legacy `pclmulqdq dst, src, imm8` (`66 [REX] 0F 3A 44 ModRM imm8`). */
// local
function xaCrcxPclmul(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  const rex = xaR4xRex(dst, src);
  const m = xaR4xMrm(dst, src);
  return xaR4xRaw(acc, ((rex === 0n) ? [102n, 15n, 58n, 68n, m, imm] : [102n, rex, 15n, 58n, 68n, m, imm]));
}

/** Emit 3-byte VEX `vpclmulqdq dst, src1, src2, imm8` (`l = 0` for XMM, `l = 1` for YMM). */
// local
function xaCrcxVpclmul(acc: unknown, l: unknown, dst: unknown, src1: unknown, src2: unknown, imm: unknown): unknown {
  return xaR4xVex(acc, 3n, 0n, l, src1, 68n, dst, src2, imm);
}

/** Emit 3-byte VEX `vpxor ymm_dst, ymm_src, [base + disp]` (`base` != rsp/rbp/r12/r13, `-128 <= disp <= 127`). */
// local
function xaCrcxVpxorYm(acc: unknown, dst: unknown, src: unknown, base: unknown, disp: unknown): unknown {
  const rInv = ((dst >= 8n) ? 0n : 128n);
  const bInv = ((base >= 8n) ? 0n : 32n);
  const b1 = (rInv + 64n + bInv + 1n);
  const b2 = (((15n - src) * 8n) + 5n);
  if ((disp === 0n)) {
    return xaR4xRaw(acc, [196n, b1, b2, 239n, ((al_mod(dst, 8n) * 8n) + al_mod(base, 8n))]);
  } else {
    return xaR4xRaw(acc, [196n, b1, b2, 239n, (64n + (al_mod(dst, 8n) * 8n) + al_mod(base, 8n)), al_mod((disp + 256n), 256n)]);
  }
}

/** Emit 3-byte VEX `vptest ymm_a, ymm_b` (`ZF=1` iff `(ymm_a & ymm_b) == 0`; `mmmmm=0F38(2), W=0, L=1, pp=66(1)`). */
// local
function xaR4xVptestYy(acc: unknown, a: unknown, b: unknown): unknown {
  return xaR4xVex(acc, 2n, 0n, 1n, 0n, 23n, a, b, -1n);
}

/**
 * Emit `rt_w1x_eq_bytes_avx_val(rdi=a, rsi=b, rdx=n >= 64) -> rax=rt_val_t/7` (SysV x86-64 `x64-hw-leaf`).
 * Zero-peel fast entry when `a` is 32B-aligned and `n >= 256` with exact-multiple early exit; otherwise checks head 32B,
 * aligns `a` to 32B, streams 256B/iter memory-fused 8x `vpxor` + `vptest`, then straight-line 128B/64B/32B + final 32B tail.
 */
// local
function xaR4xEqBytesAvxValIr(): unknown {
  const a0 = xaAsm(
    null,
    align16(),
    label("rt_w1x_eq_bytes_avx_val"),
    testRi(7n, 31n),
    jcc("ne", 9n),
    cmpRi(2n, 256n),
    jcc("b", 9n),
    addRi(7n, 128n),
    addRi(6n, 128n)
  );
  const a1 = xaAsm(cons([191n], a0), label(1n), vmovdquYm(1n, 7n, -128n));
  const a2 = xaAsm(xaCrcxVpxorYm(a1, 1n, 1n, 6n, -128n), vmovdquYm(2n, 7n, -96n));
  const a3 = xaAsm(xaCrcxVpxorYm(a2, 2n, 2n, 6n, -96n), vporYyy(1n, 1n, 2n), vmovdquYm(2n, 7n, -64n));
  const a4 = xaAsm(xaCrcxVpxorYm(a3, 2n, 2n, 6n, -64n), vmovdquYm(3n, 7n, -32n));
  const a5 = xaAsm(
    xaCrcxVpxorYm(a4, 3n, 3n, 6n, -32n),
    vporYyy(2n, 2n, 3n),
    vporYyy(1n, 1n, 2n),
    vmovdquYm(2n, 7n, 0n)
  );
  const a6 = xaAsm(xaCrcxVpxorYm(a5, 2n, 2n, 6n, 0n), vmovdquYm(3n, 7n, 32n));
  const a7 = xaAsm(xaCrcxVpxorYm(a6, 3n, 3n, 6n, 32n), vporYyy(2n, 2n, 3n), vmovdquYm(3n, 7n, 64n));
  const a8 = xaAsm(xaCrcxVpxorYm(a7, 3n, 3n, 6n, 64n), vmovdquYm(4n, 7n, 96n));
  const a9a = xaAsm(
    xaR4xVptestYy(xaAsm(
      xaCrcxVpxorYm(a8, 4n, 4n, 6n, 96n),
      vporYyy(3n, 3n, 4n),
      vporYyy(2n, 2n, 3n),
      vporYyy(1n, 1n, 2n)
    ), 1n, 1n),
    jcc("ne", 5n),
    addRi(7n, 256n),
    addRi(6n, 256n),
    subRi(2n, 256n),
    cmpRi(2n, 256n),
    jcc("ae", 1n),
    testRr(2n, 2n),
    jcc("e", 6n),
    subRi(7n, 128n),
    subRi(6n, 128n),
    jmp(3n),
    label(9n),
    vmovdquYm(1n, 7n, 0n)
  );
  const a9 = xaAsm(
    xaR4xVptestYy(xaCrcxVpxorYm(a9a, 1n, 1n, 6n, 0n), 1n, 1n),
    jcc("ne", 5n),
    movRr(1n, 7n),
    andRi(1n, 31n),
    movRi(10n, 32n),
    subRr(10n, 1n),
    addRr(7n, 10n),
    addRr(6n, 10n),
    subRr(2n, 10n),
    cmpRi(2n, 256n),
    jcc("b", 3n),
    addRi(7n, 128n),
    addRi(6n, 128n),
    jmp(1n),
    label(3n),
    movRr(8n, 7n),
    addRr(8n, 2n),
    subRi(8n, 32n),
    movRr(9n, 6n),
    addRr(9n, 2n),
    subRi(9n, 32n),
    cmpRi(2n, 128n),
    jcc("b", 7n),
    vmovdquYm(1n, 7n, 0n)
  );
  const a10 = xaAsm(xaCrcxVpxorYm(a9, 1n, 1n, 6n, 0n), vmovdquYm(2n, 7n, 32n));
  const a11 = xaAsm(xaCrcxVpxorYm(a10, 2n, 2n, 6n, 32n), vporYyy(1n, 1n, 2n), vmovdquYm(2n, 7n, 64n));
  const a12 = xaAsm(xaCrcxVpxorYm(a11, 2n, 2n, 6n, 64n), vmovdquYm(3n, 7n, 96n));
  const a13 = xaAsm(
    xaR4xVptestYy(xaAsm(xaCrcxVpxorYm(a12, 3n, 3n, 6n, 96n), vporYyy(2n, 2n, 3n), vporYyy(1n, 1n, 2n)), 1n, 1n),
    jcc("ne", 5n),
    addRi(7n, 128n),
    addRi(6n, 128n),
    subRi(2n, 128n),
    label(7n),
    cmpRi(2n, 64n),
    jcc("b", 8n),
    vmovdquYm(1n, 7n, 0n)
  );
  const a14 = xaAsm(xaCrcxVpxorYm(a13, 1n, 1n, 6n, 0n), vmovdquYm(2n, 7n, 32n));
  const a15 = xaAsm(
    xaR4xVptestYy(xaAsm(xaCrcxVpxorYm(a14, 2n, 2n, 6n, 32n), vporYyy(1n, 1n, 2n)), 1n, 1n),
    jcc("ne", 5n),
    addRi(7n, 64n),
    addRi(6n, 64n),
    subRi(2n, 64n),
    label(8n),
    cmpRi(2n, 32n),
    jcc("b", 4n),
    vmovdquYm(1n, 7n, 0n)
  );
  const aa = xaAsm(
    xaR4xVptestYy(xaCrcxVpxorYm(a15, 1n, 1n, 6n, 0n), 1n, 1n),
    jcc("ne", 5n),
    subRi(2n, 32n),
    label(4n),
    testRr(2n, 2n),
    jcc("e", 6n),
    vmovdquYm(1n, 8n, 0n)
  );
  const ab = xaAsm(
    xaR4xVptestYy(xaCrcxVpxorYm(aa, 1n, 1n, 9n, 0n), 1n, 1n),
    jcc("ne", 5n),
    label(6n),
    vzeroupper(),
    movRrip(0n, "rt_val_t"),
    movGsi64(224n, 0n),
    ret(),
    label(5n),
    vzeroupper(),
    movRi(0n, 7n),
    movGsi64(224n, 0n),
    ret()
  );
  return reverse(ab);
}

/** Load 128-bit `{lo64, hi64}` into legacy `xmm` via pure GPR moves + `punpcklqdq` (zero STLF; clobbers r9, tmp). */
// local
function xaCrcxLoadXmmQ(acc: unknown, xmm: unknown, tmp: unknown, lo64: unknown, hi64: unknown): unknown {
  return xaAsm(
    acc,
    movRi(9n, lo64),
    movqXr(xmm, 9n),
    movRi(9n, hi64),
    movqXr(tmp, 9n),
    punpcklqdqXx(xmm, tmp)
  );
}

/** Broadcast 128-bit `{lo64, hi64}` into both lanes of `ymm` via VEX `vmovq` + `vpunpcklqdq` + `vinserti128` (clobbers r9, tmp). */
// local
function xaCrcxLoadYmmBcast(acc: unknown, ymm: unknown, tmp: unknown, lo64: unknown, hi64: unknown): unknown {
  const a0 = xaR4xVmovqXr(xaAsm(acc, movRi(9n, lo64)), ymm, 9n);
  const a1 = xaR4xVmovqXr(xaAsm(a0, movRi(9n, hi64)), tmp, 9n);
  const a2 = xaR4xVex(a1, 1n, 0n, 0n, ymm, 108n, ymm, tmp, -1n);
  return xaR4xVex(a2, 3n, 0n, 1n, ymm, 56n, ymm, ymm, 1n);
}

/** Fold legacy XMM `reg` by `key` (`[k_lo, k_hi]`) and XOR with `[rsi + off]` (clobbers xmm4, xmm7). */
// local
function xaCrcxSseFoldMem(acc: unknown, reg: unknown, key: unknown, off: unknown): unknown {
  const a0 = xaAsm(acc, movdqaXx(4n, reg));
  const a1 = xaCrcxPclmul(xaCrcxPclmul(a0, reg, key, 0n), 4n, key, 17n);
  return xaAsm(a1, movdquXm(7n, 6n, off), pxorXx(reg, 4n), pxorXx(reg, 7n));
}

/** Fold two independent 256-bit YMM accumulators (`r0`, `r1`) by `key` (`ymm5`) and XOR with `[rsi + o0/o1]`. */
// local
function xaCrcxVfold2Mem(acc: unknown, r0: unknown, r1: unknown, o0: unknown, o1: unknown): unknown {
  const a0 = xaCrcxVpclmul(xaCrcxVpclmul(acc, 1n, 4n, r0, 5n, 0n), 1n, r0, r0, 5n, 17n);
  const a1 = xaCrcxVpclmul(xaCrcxVpclmul(a0, 1n, 6n, r1, 5n, 0n), 1n, r1, r1, 5n, 17n);
  const a2 = xaAsm(a1, vpxorYyy(r0, r0, 4n), vpxorYyy(r1, r1, 6n));
  return xaCrcxVpxorYm(xaCrcxVpxorYm(a2, r0, r0, 6n, o0), r1, r1, 6n, o1);
}

/**
 * Emit the 256-bit AVX2 + VPCLMULQDQ path (`label 1` entry when `len >= 128`, gated on bit 4 of `rcx`).
 * Runs 128 B/iter 4-YMM fold, 64B->32B->16B tree-fold, 32 B/iter tail, `vzeroupper`, then jumps to `label 3`.
 */
// local
function xaCrcxVpclmulOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label(1n),
    testRi(1n, 16n),
    jcc("e", 6n),
    vmovdquYm(0n, 6n, 0n),
    vmovdquYm(1n, 6n, 32n),
    vmovdquYm(2n, 6n, 64n),
    vmovdquYm(3n, 6n, 96n)
  );
  const a1 = xaAsm(
    xaR4xVmovqXr(a0, 4n, 0n),
    vpxorYyy(0n, 0n, 4n),
    addRi(6n, 128n),
    subRi(2n, 128n),
    cmpRi(2n, 128n),
    jcc("b", 2n)
  );
  const a2 = xaAsm(xaCrcxLoadYmmBcast(a1, 5n, 6n, 8196649842n, 5544863872n), label(11n));
  const a3 = xaAsm(
    xaCrcxVfold2Mem(xaCrcxVfold2Mem(a2, 0n, 1n, 0n, 32n), 2n, 3n, 64n, 96n),
    addRi(6n, 128n),
    subRi(2n, 128n),
    cmpRi(2n, 128n),
    jcc("ae", 11n),
    label(2n)
  );
  const a4 = xaCrcxLoadYmmBcast(a3, 5n, 6n, 5708721108n, 7631803798n);
  const a5 = xaCrcxVpclmul(xaCrcxVpclmul(xaCrcxVpclmul(xaCrcxVpclmul(a4, 1n, 4n, 0n, 5n, 0n), 1n, 0n, 0n, 5n, 17n), 1n, 6n, 1n, 5n, 0n), 1n, 1n, 1n, 5n, 17n);
  const a6 = xaAsm(a5, vpxorYyy(2n, 2n, 4n), vpxorYyy(2n, 2n, 0n), vpxorYyy(3n, 3n, 6n), vpxorYyy(3n, 3n, 1n));
  const a7 = xaCrcxLoadYmmBcast(a6, 5n, 6n, 4057597354n, 5810447206n);
  const a8 = xaAsm(
    xaCrcxVpclmul(xaCrcxVpclmul(a7, 1n, 4n, 2n, 5n, 0n), 1n, 2n, 2n, 5n, 17n),
    vpxorYyy(3n, 3n, 4n),
    vpxorYyy(3n, 3n, 2n),
    label(12n),
    cmpRi(2n, 32n),
    jcc("b", 13n)
  );
  const a9 = xaAsm(
    xaCrcxVpxorYm(xaAsm(
      xaCrcxVpclmul(xaCrcxVpclmul(a8, 1n, 4n, 3n, 5n, 0n), 1n, 3n, 3n, 5n, 17n),
      vpxorYyy(3n, 3n, 4n)
    ), 3n, 3n, 6n, 0n),
    addRi(6n, 32n),
    subRi(2n, 32n),
    jmp(12n),
    label(13n)
  );
  const a10 = xaR4xVex(a9, 3n, 0n, 1n, 0n, 57n, 3n, 0n, 1n);
  const a11 = xaR4xVex(xaR4xVmovqXr(xaAsm(xaR4xVmovqXr(xaAsm(a10, movRi(9n, 6259578832n)), 6n, 9n), movRi(9n, 3433693342n)), 7n, 9n), 1n, 0n, 0n, 6n, 108n, 6n, 7n, -1n);
  const a12 = xaCrcxVpclmul(xaCrcxVpclmul(a11, 0n, 4n, 3n, 6n, 0n), 0n, 3n, 3n, 6n, 17n);
  return xaAsm(
    xaR4xVex(xaR4xVex(a12, 1n, 0n, 0n, 3n, 239n, 3n, 4n, -1n), 1n, 0n, 0n, 3n, 239n, 3n, 0n, -1n),
    vzeroupper(),
    jmp(3n)
  );
}

/**
 * Emit the 4-way 64B SSE PCLMULQDQ path (`label 6` entry for 64..127 B or non-VPCLMULQDQ CPUs >= 128 B).
 * Uses a 2-step parallel tree-fold (xmm0->xmm2, xmm1->xmm3 by k256; xmm2->xmm3 by k128), then jumps to `label 3`.
 */
// local
function xaCrcxSse64Onto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label(6n),
    movdquXm(0n, 6n, 0n),
    movdquXm(1n, 6n, 16n),
    movdquXm(2n, 6n, 32n),
    movdquXm(3n, 6n, 48n),
    movqXr(4n, 0n),
    pxorXx(0n, 4n),
    addRi(6n, 64n),
    subRi(2n, 64n),
    cmpRi(2n, 64n),
    jcc("b", 8n)
  );
  const a1 = xaAsm(xaCrcxLoadXmmQ(a0, 5n, 6n, 5708721108n, 7631803798n), label(7n));
  const a2 = xaCrcxSseFoldMem(xaCrcxSseFoldMem(xaCrcxSseFoldMem(xaCrcxSseFoldMem(a1, 0n, 5n, 0n), 1n, 5n, 16n), 2n, 5n, 32n), 3n, 5n, 48n);
  const a3 = xaCrcxLoadXmmQ(xaAsm(a2, addRi(6n, 64n), subRi(2n, 64n), cmpRi(2n, 64n), jcc("ae", 7n), label(8n)), 5n, 7n, 4057597354n, 5810447206n);
  const a4 = xaCrcxPclmul(xaCrcxPclmul(xaAsm(a3, movdqaXx(4n, 0n)), 0n, 5n, 0n), 4n, 5n, 17n);
  const a5 = xaCrcxPclmul(xaCrcxPclmul(xaAsm(a4, movdqaXx(7n, 1n)), 1n, 5n, 0n), 7n, 5n, 17n);
  const a6 = xaCrcxLoadXmmQ(xaAsm(a5, pxorXx(2n, 0n), pxorXx(2n, 4n), pxorXx(3n, 1n), pxorXx(3n, 7n)), 6n, 7n, 6259578832n, 3433693342n);
  const a7 = xaCrcxPclmul(xaCrcxPclmul(xaAsm(a6, movdqaXx(4n, 2n)), 2n, 6n, 0n), 4n, 6n, 17n);
  return xaAsm(a7, pxorXx(3n, 2n), pxorXx(3n, 4n), jmp(3n));
}

/**
 * Emit shared 16B fold loop (`label 3`), zero-memory overlapping pshufb tail (`label 4`), and Barrett (`label 5`).
 * Expects `xmm3` = 128-bit folded state, `xmm6` = k128, `rsi` = remaining ptr, `rdx` = remaining len (`0..63`).
 */
// local
function xaCrcxTailBarrettOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    xaCrcxSseFoldMem(xaAsm(acc, label(3n), cmpRi(2n, 16n), jcc("b", 4n)), 3n, 6n, 0n),
    addRi(6n, 16n),
    subRi(2n, 16n),
    jmp(3n),
    label(4n),
    cmpRi(2n, 0n),
    jcc("e", 5n),
    movRr(9n, 6n),
    addRr(9n, 2n),
    subRi(9n, 16n),
    movdquXm(7n, 9n, 0n)
  );
  const a1 = xaCrcxLoadXmmQ(a0, 5n, 4n, 506097522914230528n, 1084818905618843912n);
  const a2 = xaAsm(
    a1,
    movRr(9n, 2n),
    addRi(9n, 112n),
    movqXr(4n, 9n),
    pxorXx(0n, 0n),
    pshufbXx(4n, 0n),
    paddbXx(5n, 4n),
    movRi(9n, 2155905152n),
    movqXr(1n, 9n),
    pshufdXxi(1n, 1n, 0n),
    pxorXx(1n, 5n),
    movdqaXx(2n, 3n),
    pshufbXx(2n, 1n),
    pshufbXx(3n, 5n),
    pcmpgtbXx(0n, 1n),
    pandnXx(0n, 7n),
    pxorXx(3n, 0n),
    movdqaXx(4n, 2n)
  );
  const a3 = xaAsm(
    xaCrcxPclmul(xaCrcxPclmul(a2, 2n, 6n, 0n), 4n, 6n, 17n),
    pxorXx(3n, 2n),
    pxorXx(3n, 4n),
    label(5n),
    movdqaXx(4n, 3n)
  );
  const a4 = xaAsm(
    xaCrcxPclmul(xaR4xSseImm(a3, 115n, 3n, 4n, 8n), 3n, 6n, 16n),
    pxorXx(3n, 4n),
    movqXr(7n, 8n),
    movRi(9n, 5969371428n),
    movqXr(5n, 9n),
    movdqaXx(4n, 3n)
  );
  const a5 = xaAsm(
    xaCrcxPclmul(xaR4xSse2(xaR4xSseImm(a4, 115n, 3n, 4n, 4n), 219n, 3n, 7n), 3n, 5n, 0n),
    pxorXx(3n, 4n)
  );
  const a6 = xaCrcxLoadXmmQ(a5, 5n, 4n, 8439010881n, 7976584769n);
  const a7 = xaCrcxPclmul(xaR4xSse2(xaCrcxPclmul(xaR4xSse2(xaAsm(a6, movdqaXx(4n, 3n)), 219n, 3n, 7n), 3n, 5n, 0n), 219n, 3n, 7n), 3n, 5n, 16n);
  return xaAsm(a7, pxorXx(3n, 4n), movqRx(0n, 3n), shrRi(0n, 32n), xorRr(0n, 8n), ret());
}

/**
 * Emit the parallel 48..63 B 2-way SSE PCLMULQDQ path (`label 9`): folds block0 by k256 and block1 by k128
 * into block2 in one latency step, then jumps straight to `label 4` (`0 <= rem <= 15`).
 */
// local
function xaCrcxSse48Onto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label(9n),
    movdquXm(0n, 6n, 0n),
    movdquXm(1n, 6n, 16n),
    movdquXm(3n, 6n, 32n),
    movqXr(4n, 0n),
    pxorXx(0n, 4n),
    addRi(6n, 48n),
    subRi(2n, 48n)
  );
  const a1 = xaCrcxLoadXmmQ(a0, 5n, 7n, 4057597354n, 5810447206n);
  const a2 = xaCrcxLoadXmmQ(a1, 6n, 7n, 6259578832n, 3433693342n);
  const a3 = xaCrcxPclmul(xaCrcxPclmul(xaAsm(a2, movdqaXx(4n, 0n)), 0n, 5n, 0n), 4n, 5n, 17n);
  const a4 = xaCrcxPclmul(xaCrcxPclmul(xaAsm(a3, movdqaXx(7n, 1n)), 1n, 6n, 0n), 7n, 6n, 17n);
  return xaAsm(a4, pxorXx(3n, 0n), pxorXx(3n, 4n), pxorXx(3n, 1n), pxorXx(3n, 7n), jmp(4n));
}

/**
 * Emit 256-bit AVX2+VPCLMULQDQ (`len >= 128`, gated on bit 2 of `rt_has_sse42`) and 128-bit SSE4.2+PCLMULQDQ
 * (`len >= 64`, gated on bit 1 of `rt_has_sse42`) Castagnoli CRC32C folding paths for `rt_crc32c_hw`.
 * Expects `rax` = zero-extended `~seed`, `rsi` = ptr, `rdx` = len, `r10` = `rt_has_sse42`; folds into `xmm3` and
 * reduces those 16 bytes via two `crc32q` instructions before falling into `.Lrt_crc32c_hw_1w`.
 */
export function xaRtCrc32cFastOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    cmpRi(2n, 64n),
    jcc("b", ".Lrt_crc32c_hw_1w"),
    movRrip(10n, "rt_has_sse42"),
    cmpRi(2n, 128n),
    jcc("b", ".Lrt_crc32c_hw_chk_sse"),
    testRi(10n, 4n),
    jcc("e", ".Lrt_crc32c_hw_chk_sse"),
    vmovdquYm(0n, 6n, 0n),
    vmovdquYm(1n, 6n, 32n),
    vmovdquYm(2n, 6n, 64n),
    vmovdquYm(3n, 6n, 96n)
  );
  const a1 = xaAsm(
    xaR4xVmovqXr(a0, 4n, 0n),
    vpxorYyy(0n, 0n, 4n),
    addRi(6n, 128n),
    subRi(2n, 128n),
    cmpRi(2n, 128n),
    jcc("b", ".Lrt_crc32c_vp_f64")
  );
  const a2 = xaAsm(xaCrcxLoadYmmBcast(a1, 5n, 6n, 1771228834n, 221995154n), label(".Lrt_crc32c_vp_lp"));
  const a3 = xaAsm(
    xaCrcxVfold2Mem(xaCrcxVfold2Mem(a2, 0n, 1n, 0n, 32n), 2n, 3n, 64n, 96n),
    addRi(6n, 128n),
    subRi(2n, 128n),
    cmpRi(2n, 128n),
    jcc("ae", ".Lrt_crc32c_vp_lp"),
    label(".Lrt_crc32c_vp_f64")
  );
  const a4 = xaCrcxLoadYmmBcast(a3, 5n, 6n, 1947135746n, 2655706616n);
  const a5 = xaCrcxVpclmul(xaCrcxVpclmul(xaCrcxVpclmul(xaCrcxVpclmul(a4, 1n, 4n, 0n, 5n, 0n), 1n, 0n, 0n, 5n, 17n), 1n, 6n, 1n, 5n, 0n), 1n, 1n, 1n, 5n, 17n);
  const a6 = xaAsm(a5, vpxorYyy(2n, 2n, 4n), vpxorYyy(2n, 2n, 0n), vpxorYyy(3n, 3n, 6n), vpxorYyy(3n, 3n, 1n));
  const a7 = xaCrcxLoadYmmBcast(a6, 5n, 6n, 5239383610n, 3125789326n);
  const a8 = xaAsm(
    xaCrcxVpclmul(xaCrcxVpclmul(a7, 1n, 4n, 2n, 5n, 0n), 1n, 2n, 2n, 5n, 17n),
    vpxorYyy(3n, 3n, 4n),
    vpxorYyy(3n, 3n, 2n),
    label(".Lrt_crc32c_vp_32"),
    cmpRi(2n, 32n),
    jcc("b", ".Lrt_crc32c_vp_16")
  );
  const a9 = xaAsm(
    xaCrcxVpxorYm(xaAsm(
      xaCrcxVpclmul(xaCrcxVpclmul(a8, 1n, 4n, 3n, 5n, 0n), 1n, 3n, 3n, 5n, 17n),
      vpxorYyy(3n, 3n, 4n)
    ), 3n, 3n, 6n, 0n),
    addRi(6n, 32n),
    subRi(2n, 32n),
    jmp(".Lrt_crc32c_vp_32"),
    label(".Lrt_crc32c_vp_16")
  );
  const a10 = xaR4xVex(a9, 3n, 0n, 1n, 0n, 57n, 3n, 0n, 1n);
  const a11 = xaR4xVex(xaR4xVmovqXr(xaAsm(xaR4xVmovqXr(xaAsm(a10, movRi(9n, 4060876286n)), 6n, 9n), movRi(9n, 5583670230n)), 7n, 9n), 1n, 0n, 0n, 6n, 108n, 6n, 7n, -1n);
  const a12 = xaCrcxVpclmul(xaCrcxVpclmul(a11, 0n, 4n, 3n, 6n, 0n), 0n, 3n, 3n, 6n, 17n);
  const a13 = xaAsm(
    xaR4xVex(xaR4xVex(a12, 1n, 0n, 0n, 3n, 239n, 3n, 4n, -1n), 1n, 0n, 0n, 3n, 239n, 3n, 0n, -1n),
    vzeroupper(),
    jmp(".Lrt_crc32c_hw_fin16"),
    label(".Lrt_crc32c_hw_chk_sse"),
    testRi(10n, 2n),
    jcc("e", ".Lrt_crc32c_hw_1w"),
    movdquXm(0n, 6n, 0n),
    movdquXm(1n, 6n, 16n),
    movdquXm(2n, 6n, 32n),
    movdquXm(3n, 6n, 48n),
    movqXr(4n, 0n),
    pxorXx(0n, 4n),
    addRi(6n, 64n),
    subRi(2n, 64n),
    cmpRi(2n, 64n),
    jcc("b", ".Lrt_crc32c_sse_f32")
  );
  const a14 = xaAsm(xaCrcxLoadXmmQ(a13, 5n, 6n, 1947135746n, 2655706616n), label(".Lrt_crc32c_sse_lp"));
  const a15 = xaCrcxSseFoldMem(xaCrcxSseFoldMem(xaCrcxSseFoldMem(xaCrcxSseFoldMem(a14, 0n, 5n, 0n), 1n, 5n, 16n), 2n, 5n, 32n), 3n, 5n, 48n);
  const a16 = xaCrcxLoadXmmQ(xaAsm(
    a15,
    addRi(6n, 64n),
    subRi(2n, 64n),
    cmpRi(2n, 64n),
    jcc("ae", ".Lrt_crc32c_sse_lp"),
    label(".Lrt_crc32c_sse_f32")
  ), 5n, 7n, 5239383610n, 3125789326n);
  const a17 = xaCrcxPclmul(xaCrcxPclmul(xaAsm(a16, movdqaXx(4n, 0n)), 0n, 5n, 0n), 4n, 5n, 17n);
  const a18 = xaCrcxPclmul(xaCrcxPclmul(xaAsm(a17, movdqaXx(7n, 1n)), 1n, 5n, 0n), 7n, 5n, 17n);
  const a19 = xaCrcxLoadXmmQ(xaAsm(a18, pxorXx(2n, 0n), pxorXx(2n, 4n), pxorXx(3n, 1n), pxorXx(3n, 7n)), 6n, 7n, 4060876286n, 5583670230n);
  const a20 = xaCrcxPclmul(xaCrcxPclmul(xaAsm(a19, movdqaXx(4n, 2n)), 2n, 6n, 0n), 4n, 6n, 17n);
  const a21 = xaAsm(a20, pxorXx(3n, 2n), pxorXx(3n, 4n), label(".Lrt_crc32c_hw_fin16"), movqRx(10n, 3n));
  const a22 = xaAsm(xaR4xSseImm(a21, 115n, 3n, 3n, 8n), movqRx(11n, 3n), xorRr(0n, 0n));
  return xaR4xRaw(a22, [242n, 73n, 15n, 56n, 241n, 194n, 242n, 73n, 15n, 56n, 241n, 195n]);
}

/**
 * Emit frameless `rt_crc32_ieee_hw(rdi=seed_u32, rsi=ptr, rdx=len, rcx=flags) -> rax=crc_u32` (`len >= 16`).
 * 16..47 B uses 16B PCLMULQDQ + pshufb tail; 48..63 B uses parallel 2-way fold; >= 64 B uses 4-way SSE64;
 * >= 128 B uses 256-bit AVX2 VPCLMULQDQ (128 B/iter + tree-fold + vzeroupper) when bit 4 of `flags` is set.
 */
export function xaX64Crc32IeeeIr(): unknown {
  const a0 = xaAsm(
    null,
    label("rt_crc32_ieee_hw"),
    movRr32(0n, 7n),
    movRi(8n, 4294967295n),
    xorRr(0n, 8n),
    cmpRi(2n, 128n),
    jcc("ae", 1n),
    cmpRi(2n, 64n),
    jcc("ae", 6n),
    cmpRi(2n, 48n),
    jcc("ae", 9n),
    movdquXm(3n, 6n, 0n),
    movqXr(4n, 0n),
    pxorXx(3n, 4n),
    addRi(6n, 16n),
    subRi(2n, 16n)
  );
  const __th_1 = xaCrcxLoadXmmQ(a0, 6n, 7n, 6259578832n, 3433693342n);
  const __th_2 = xaCrcxTailBarrettOnto(__th_1);
  const __th_3 = xaCrcxSse48Onto(__th_2);
  const __th_4 = xaCrcxSse64Onto(__th_3);
  const __th_5 = xaCrcxVpclmulOnto(__th_4);
  return reverse(__th_5);
}

/**
 * Inline VP8L color-cache insert for pixel in rdi(7): if cc_size([rsp+56]) != 0, cc[hash(v, cb)] = v.
 * Clobbers rax(0), rcx(1), r11(11). `imul eax, edi, 0x1e35a7bd` = `(105 199 189 167 53 30)`.
 */
// local
function xaR5wCcUpd(acc: unknown, lblSkip: unknown): unknown {
  return xaAsm(
    xaR4xRaw(xaAsm(acc, movRm(0n, 4n, 56n), cmpRi(0n, 0n), jcc("e", lblSkip)), [105n, 199n, 189n, 167n, 53n, 30n]),
    movRm(1n, 4n, 48n),
    shrRcl(0n),
    shlRi(0n, 2n),
    movRm(11n, 4n, 40n),
    addRr(11n, 0n),
    movMr32(11n, 0n, 7n),
    label(lblSkip)
  );
}

/** Inline loop header: exit to Lr5w_next_tile if r14 >= tile_end; refill r12/r13 to 56..63b if r13 < 49. */
// local
function xaR5wLpHdr(acc: unknown, lblLp: unknown, lblGo: unknown): unknown {
  return xaAsm(
    acc,
    label(lblLp),
    movRm(0n, 4n, 24n),
    cmpRr(14n, 0n),
    jcc("ae", "Lr5w_next_tile"),
    cmpRi(13n, 49n),
    jcc("ae", lblGo),
    movRm(0n, 4n, 16n),
    cmpRr(3n, 0n),
    jcc("a", "Lr5w_plain"),
    movRm(6n, 3n, 0n),
    movRr(1n, 13n),
    shlRcl(6n),
    orRr(12n, 6n),
    movRi(1n, 63n),
    subRr(1n, 13n),
    shrRi(1n, 3n),
    addRr(3n, 1n),
    orRi(13n, 56n),
    label(lblGo)
  );
}

/**
 * Inline secondary lookup when primary entry in `reg` has len==15 (`is-b=t` for B/BA with len in bits 8..11).
 * Reads bit-word from `wreg`, resolves `reg = sec_pool[idx + ((wreg >> 10) & ((1<<sb)-1))]`, or jumps to Lr5w_sec if OOB/0.
 * Clobbers rax(0), rcx(1), r11(11).
 */
// local
function xaR5wSecResolve(acc: unknown, reg: unknown, wreg: unknown, isB: unknown, lblOk: unknown): unknown {
  if (al_truthy(isB)) {
    return xaAsm(
      acc,
      movRr(1n, reg),
      shrRi(1n, 8n),
      andRi(1n, 15n),
      cmpRi(1n, 15n),
      jcc("ne", lblOk),
      movRr(1n, reg),
      andRi(1n, 7n),
      cmpRi(1n, 1n),
      jcc("b", "Lr5w_sec"),
      cmpRi(1n, 5n),
      jcc("a", "Lr5w_sec"),
      movRi(11n, 1n),
      shlRcl(11n),
      subRi(11n, 1n),
      movRr(0n, wreg),
      shrRi(0n, 10n),
      andRr(0n, 11n),
      shrRi(reg, 12n),
      andRi(reg, 65535n),
      addRr(reg, 0n),
      movRm(11n, 4n, 168n),
      cmpRr(reg, 11n),
      jcc("ae", "Lr5w_sec"),
      shlRi(reg, 2n),
      movRm(11n, 4n, 160n),
      addRr(reg, 11n),
      movRm32(reg, reg, 0n),
      cmpRi(reg, 0n),
      jcc("e", "Lr5w_sec"),
      label(lblOk)
    );
  } else {
    return xaAsm(
      acc,
      movRr(1n, reg),
      andRi(1n, 15n),
      cmpRi(1n, 15n),
      jcc("ne", lblOk),
      movRr(1n, reg),
      shrRi(1n, 4n),
      andRi(1n, 7n),
      cmpRi(1n, 1n),
      jcc("b", "Lr5w_sec"),
      cmpRi(1n, 5n),
      jcc("a", "Lr5w_sec"),
      movRi(11n, 1n),
      shlRcl(11n),
      subRi(11n, 1n),
      movRr(0n, wreg),
      shrRi(0n, 10n),
      andRr(0n, 11n),
      shrRi(reg, 8n),
      andRi(reg, 65535n),
      addRr(reg, 0n),
      movRm(11n, 4n, 168n),
      cmpRr(reg, 11n),
      jcc("ae", "Lr5w_sec"),
      shlRi(reg, 2n),
      movRm(11n, 4n, 160n),
      addRr(reg, 11n),
      movRm32(reg, reg, 0n),
      cmpRi(reg, 0n),
      jcc("e", "Lr5w_sec"),
      label(lblOk)
    );
  }
}

/** Emit specialized mode 0 (grb), mode 1 (g-only), and mode 2 (rgba) tight tile loops with inline 2-level secondary. */
// local
function xaR5wModesOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    xaR4xRaw(xaAsm(xaR5wLpHdr(acc, "Lr5w_m0", "Lr5w_m0_g"), movRr(0n, 12n), andRi(0n, 1023n)), [73n, 99n, 20n, 135n]),
    cmpRi(2n, 16777216n),
    jcc("l", "Lr5w_m0_sl"),
    movRr(8n, 12n),
    movRr(10n, 13n),
    movRr(1n, 2n),
    andRi(1n, 15n),
    shrRcl(8n),
    subRr(10n, 1n),
    movRr(0n, 8n),
    andRi(0n, 1023n),
    shlRi(0n, 2n),
    addRr(0n, 15n),
    movRm32(7n, 0n, 8192n),
    cmpRi(7n, 0n),
    jcc("e", "Lr5w_sec")
  );
  const a0b = xaAsm(
    xaR5wSecResolve(a0, 7n, 8n, true, "Lr5w_m0_b0"),
    movRr(1n, 7n),
    shrRi(1n, 8n),
    andRi(1n, 15n),
    shrRcl(8n),
    subRr(10n, 1n),
    jcc("l", "Lr5w_sec"),
    movRr(12n, 8n),
    movRr(13n, 10n),
    andRi(7n, -16776961n),
    andRi(2n, 16776960n),
    orRr(7n, 2n),
    movMr32(14n, 0n, 7n),
    addRi(14n, 4n)
  );
  const a1 = xaAsm(
    xaR5wCcUpd(a0b, "Lr5w_m0_c0"),
    jmp("Lr5w_m0"),
    label("Lr5w_m0_sl"),
    cmpRi(2n, 0n),
    jcc("e", "Lr5w_sec"),
    cmpRi(2n, 0n),
    jcc("l", "Lr5w_m0_neg")
  );
  const a1b = xaAsm(
    xaR5wSecResolve(a1, 2n, 12n, null, "Lr5w_m0_g1"),
    movsxRr(32n, 2n, 2n),
    cmpRi(2n, 0n),
    jcc("l", "Lr5w_m0_neg"),
    movRr(8n, 12n),
    movRr(10n, 13n),
    movRr(1n, 2n),
    andRi(1n, 15n),
    shrRcl(8n),
    subRr(10n, 1n),
    movRr(0n, 8n),
    andRi(0n, 1023n),
    shlRi(0n, 2n),
    addRr(0n, 15n),
    movRm32(6n, 0n, 4096n),
    cmpRi(6n, 0n),
    jcc("le", "Lr5w_sec")
  );
  const a1c = xaAsm(
    xaR5wSecResolve(a1b, 6n, 8n, null, "Lr5w_m0_r1"),
    movRr(1n, 6n),
    andRi(1n, 15n),
    shrRcl(8n),
    subRr(10n, 1n),
    movRr(0n, 8n),
    andRi(0n, 1023n),
    shlRi(0n, 2n),
    addRr(0n, 15n),
    movRm32(7n, 0n, 8192n),
    cmpRi(7n, 0n),
    jcc("e", "Lr5w_sec")
  );
  const a1d = xaAsm(
    xaR5wSecResolve(a1c, 7n, 8n, true, "Lr5w_m0_b1"),
    movRr(1n, 7n),
    shrRi(1n, 8n),
    andRi(1n, 15n),
    shrRcl(8n),
    subRr(10n, 1n),
    jcc("l", "Lr5w_sec"),
    movRr(12n, 8n),
    movRr(13n, 10n),
    andRi(7n, -16776961n),
    andRi(6n, 16711680n),
    andRi(2n, 65280n),
    orRr(7n, 6n),
    orRr(7n, 2n),
    movMr32(14n, 0n, 7n),
    addRi(14n, 4n)
  );
  const a2 = xaAsm(
    xaR5wCcUpd(a1d, "Lr5w_m0_c1"),
    jmp("Lr5w_m0"),
    label("Lr5w_m0_neg"),
    movRr(1n, 2n),
    andRi(1n, 15n),
    movRr(0n, 2n),
    shrRi(0n, 4n),
    andRi(0n, 4095n),
    cmpRi(0n, 280n),
    jcc("b", "Lr5w_match"),
    jmp("Lr5w_cchit")
  );
  const a2a = xaAsm(
    xaR5wLpHdr(a2, "Lr5w_m1", "Lr5w_m1_g"),
    movRr(0n, 12n),
    andRi(0n, 1023n),
    shlRi(0n, 2n),
    addRr(0n, 15n),
    movRm32(2n, 0n, 0n),
    cmpRi(2n, 0n),
    jcc("e", "Lr5w_sec")
  );
  const a2b = xaAsm(
    xaR5wSecResolve(a2a, 2n, 12n, null, "Lr5w_m1_g1"),
    movRr(1n, 2n),
    andRi(1n, 15n),
    movRr(0n, 2n),
    shrRi(0n, 4n),
    andRi(0n, 4095n),
    cmpRi(0n, 256n),
    jcc("ae", "Lr5w_g_hi"),
    cmpRr(1n, 13n),
    jcc("a", "Lr5w_sec"),
    shrRcl(12n),
    subRr(13n, 1n),
    movRm(7n, 4n, 72n),
    shlRi(0n, 8n),
    orRr(7n, 0n),
    movMr32(14n, 0n, 7n),
    addRi(14n, 4n)
  );
  const a3 = xaAsm(
    xaR5wCcUpd(a2b, "Lr5w_m1_c0"),
    jmp("Lr5w_m1"),
    label("Lr5w_g_hi"),
    cmpRi(0n, 280n),
    jcc("b", "Lr5w_match"),
    jmp("Lr5w_cchit")
  );
  const a3a = xaAsm(
    xaR5wLpHdr(a3, "Lr5w_m2", "Lr5w_m2_g"),
    movRr(0n, 12n),
    andRi(0n, 1023n),
    shlRi(0n, 2n),
    addRr(0n, 15n),
    movRm32(2n, 0n, 0n),
    cmpRi(2n, 0n),
    jcc("e", "Lr5w_sec")
  );
  const a3b = xaAsm(
    xaR5wSecResolve(a3a, 2n, 12n, null, "Lr5w_m2_g1"),
    movRr(1n, 2n),
    andRi(1n, 15n),
    movRr(0n, 2n),
    shrRi(0n, 4n),
    andRi(0n, 4095n),
    cmpRi(0n, 256n),
    jcc("ae", "Lr5w_g_hi"),
    movRr(8n, 12n),
    movRr(10n, 13n),
    shrRcl(8n),
    subRr(10n, 1n),
    shlRi(0n, 8n),
    movRr(7n, 0n),
    movRr(0n, 8n),
    andRi(0n, 1023n),
    shlRi(0n, 2n),
    addRr(0n, 15n),
    movRm32(6n, 0n, 4096n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5w_sec")
  );
  const a3c = xaAsm(
    xaR5wSecResolve(a3b, 6n, 8n, null, "Lr5w_m2_r1"),
    movRr(1n, 6n),
    andRi(1n, 15n),
    shrRcl(8n),
    subRr(10n, 1n),
    andRi(6n, 16711680n),
    orRr(7n, 6n),
    movRr(0n, 8n),
    andRi(0n, 1023n),
    shlRi(0n, 2n),
    addRr(0n, 15n),
    movRm32(6n, 0n, 8192n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5w_sec")
  );
  const a3d = xaAsm(
    xaR5wSecResolve(a3c, 6n, 8n, true, "Lr5w_m2_b1"),
    movRr(1n, 6n),
    shrRi(1n, 8n),
    andRi(1n, 15n),
    shrRcl(8n),
    subRr(10n, 1n),
    andRi(6n, 255n),
    orRr(7n, 6n),
    movRr(0n, 8n),
    andRi(0n, 1023n),
    shlRi(0n, 2n),
    addRr(0n, 15n),
    movRm32(6n, 0n, 12288n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5w_sec")
  );
  const a3e = xaAsm(
    xaR5wSecResolve(a3d, 6n, 8n, null, "Lr5w_m2_a1"),
    movRr(1n, 6n),
    andRi(1n, 15n),
    shrRcl(8n),
    subRr(10n, 1n),
    jcc("l", "Lr5w_sec"),
    andRi(6n, -16777216n),
    orRr(7n, 6n),
    movRr(12n, 8n),
    movRr(13n, 10n),
    movMr32(14n, 0n, 7n),
    addRi(14n, 4n)
  );
  const a4 = xaAsm(
    xaR5wCcUpd(a3e, "Lr5w_m2_c0"),
    jmp("Lr5w_m2"),
    label("Lr5w_cchit"),
    subRi(0n, 280n),
    movRm(6n, 4n, 56n),
    cmpRr(0n, 6n),
    jcc("ae", "Lr5w_sec"),
    cmpRr(1n, 13n),
    jcc("a", "Lr5w_sec"),
    shrRcl(12n),
    subRr(13n, 1n),
    shlRi(0n, 2n),
    movRm(6n, 4n, 40n),
    addRr(6n, 0n),
    movRm32(7n, 6n, 0n),
    movMr32(14n, 0n, 7n),
    addRi(14n, 4n)
  );
  const a5 = xaAsm(xaR5wCcUpd(a4, "Lr5w_cc_c0"), jmp("Lr5w_reenter"));
  return a5;
}

/** Emit VP8L inline LZ77 match decode (length prefix + 10-bit D at +16384 with inline secondary + 2D dmap) and SIMD/RLE copy. */
// local
function xaR5wMatchOnto(acc: unknown): unknown {
  const a0a = xaAsm(
    acc,
    label("Lr5w_match"),
    movRr(8n, 12n),
    movRr(10n, 13n),
    shrRcl(8n),
    subRr(10n, 1n),
    jcc("l", "Lr5w_sec"),
    subRi(0n, 256n),
    cmpRi(0n, 4n),
    jcc("ae", "Lr5w_ml_ex"),
    addRi(0n, 1n),
    movRr(9n, 0n),
    jmp("Lr5w_ml_dn"),
    label("Lr5w_ml_ex"),
    movRr(1n, 0n),
    subRi(1n, 2n),
    shrRi(1n, 1n),
    movRr(9n, 0n),
    andRi(9n, 1n),
    addRi(9n, 2n),
    shlRcl(9n),
    movRi(6n, 1n),
    shlRcl(6n),
    subRi(6n, 1n),
    andRr(6n, 8n),
    addRr(9n, 6n),
    addRi(9n, 1n),
    shrRcl(8n),
    subRr(10n, 1n),
    jcc("l", "Lr5w_sec"),
    label("Lr5w_ml_dn"),
    cmpRi(10n, 33n),
    jcc("l", "Lr5w_sec"),
    movRr(0n, 8n),
    andRi(0n, 1023n),
    shlRi(0n, 2n),
    addRr(0n, 15n),
    movRm32(2n, 0n, 16384n),
    cmpRi(2n, 0n),
    jcc("e", "Lr5w_sec")
  );
  const a0 = xaAsm(
    xaR5wSecResolve(a0a, 2n, 8n, null, "Lr5w_md_s1"),
    movRr(1n, 2n),
    andRi(1n, 15n),
    movRr(0n, 2n),
    shrRi(0n, 4n),
    andRi(0n, 63n),
    cmpRi(0n, 40n),
    jcc("ae", "Lr5w_sec"),
    shrRcl(8n),
    subRr(10n, 1n),
    jcc("l", "Lr5w_sec"),
    cmpRi(0n, 4n),
    jcc("ae", "Lr5w_md_ex"),
    addRi(0n, 1n),
    movRr(2n, 0n),
    jmp("Lr5w_md_dn"),
    label("Lr5w_md_ex"),
    movRr(1n, 0n),
    subRi(1n, 2n),
    shrRi(1n, 1n),
    movRr(2n, 0n),
    andRi(2n, 1n),
    addRi(2n, 2n),
    shlRcl(2n),
    movRi(6n, 1n),
    shlRcl(6n),
    subRi(6n, 1n),
    andRr(6n, 8n),
    addRr(2n, 6n),
    addRi(2n, 1n),
    shrRcl(8n),
    subRr(10n, 1n),
    jcc("l", "Lr5w_sec"),
    label("Lr5w_md_dn"),
    cmpRi(2n, 120n),
    jcc("a", "Lr5w_md_lin"),
    subRi(2n, 1n),
    movRm(11n, 4n, 88n),
    addRr(2n, 11n),
    movzxRm8(6n, 2n, 0n),
    movRr(0n, 6n),
    shrRi(0n, 4n),
    movRm(11n, 4n, 64n),
    imulRr(0n, 11n),
    movRi(2n, 8n),
    andRi(6n, 15n),
    subRr(2n, 6n),
    addRr(2n, 0n),
    cmpRi(2n, 1n),
    jcc("ge", "Lr5w_md_chk"),
    movRi(2n, 1n),
    jmp("Lr5w_md_chk"),
    label("Lr5w_md_lin"),
    subRi(2n, 120n),
    label("Lr5w_md_chk"),
    movRr(6n, 2n),
    shlRi(6n, 2n),
    movRr(0n, 14n),
    subRr(0n, 5n),
    cmpRr(6n, 0n),
    jcc("a", "Lr5w_badref"),
    movRr(11n, 9n),
    shlRi(11n, 2n),
    movRm(0n, 4n, 32n),
    subRr(0n, 14n),
    cmpRr(11n, 0n),
    jcc("a", "Lr5w_badref"),
    movRr(12n, 8n),
    movRr(13n, 10n),
    movRr(8n, 14n),
    subRr(8n, 6n),
    cmpRi(2n, 1n),
    jcc("ne", "Lr5w_mc_gen"),
    movRm32(7n, 8n, 0n),
    movRr(0n, 7n),
    shlRi(0n, 32n),
    orRr(0n, 7n),
    movqXr(0n, 0n)
  );
  const a0b = xaAsm(
    xaR4xRaw(a0, [102n, 15n, 108n, 192n]),
    label("Lr5w_mrle4"),
    cmpRi(9n, 4n),
    jcc("b", "Lr5w_mrle1"),
    movdquMx(14n, 0n, 0n),
    addRi(14n, 16n),
    subRi(9n, 4n),
    jmp("Lr5w_mrle4"),
    label("Lr5w_mrle1"),
    cmpRi(9n, 0n),
    jcc("e", "Lr5w_mrle_cc"),
    movMr32(14n, 0n, 7n),
    addRi(14n, 4n),
    subRi(9n, 1n),
    jmp("Lr5w_mrle1"),
    label("Lr5w_mrle_cc")
  );
  const a1 = xaAsm(
    xaR5wCcUpd(a0b, "Lr5w_mrle_dn"),
    jmp("Lr5w_reenter"),
    label("Lr5w_mc_gen"),
    movRm(0n, 4n, 56n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5w_mc_cc"),
    cmpRi(2n, 4n),
    jcc("b", "Lr5w_mc_nc1"),
    label("Lr5w_mc_nc4"),
    cmpRi(9n, 4n),
    jcc("b", "Lr5w_mc_nc1"),
    movdquXm(0n, 8n, 0n),
    movdquMx(14n, 0n, 0n),
    addRi(8n, 16n),
    addRi(14n, 16n),
    subRi(9n, 4n),
    jmp("Lr5w_mc_nc4"),
    label("Lr5w_mc_nc1"),
    cmpRi(9n, 0n),
    jcc("e", "Lr5w_reenter"),
    movRm32(7n, 8n, 0n),
    movMr32(14n, 0n, 7n),
    addRi(8n, 4n),
    addRi(14n, 4n),
    subRi(9n, 1n),
    jmp("Lr5w_mc_nc1"),
    label("Lr5w_mc_cc"),
    cmpRi(9n, 0n),
    jcc("e", "Lr5w_reenter"),
    movRm32(7n, 8n, 0n),
    movMr32(14n, 0n, 7n),
    addRi(8n, 4n),
    addRi(14n, 4n),
    subRi(9n, 1n)
  );
  const a2 = xaAsm(
    xaR4xRaw(a1, [105n, 199n, 189n, 167n, 53n, 30n]),
    movRm(1n, 4n, 48n),
    shrRcl(0n),
    shlRi(0n, 2n),
    movRm(11n, 4n, 40n),
    addRr(11n, 0n),
    movMr32(11n, 0n, 7n),
    jmp("Lr5w_mc_cc")
  );
  return a2;
}

/**
 * Emit `Lr5w_vp8l_dec` whole-image outer tile driver (flt=15, bpp=3; r11 = send).
 * Frame (192B): [rsp+160]=sec_ptr, [rsp+168]=sec_len (u32 slots), vtabs stride = 20480B (5*4096).
 */
export function xaR5xVp8lDecOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5w_vp8l_dec"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 192n),
    movRr(5n, 6n),
    movMr(4n, 88n, 1n),
    movMr(4n, 8n, 2n),
    movRr(0n, 11n),
    addRr(0n, 2n),
    subRi(0n, 16n),
    movMr(4n, 16n, 0n),
    addRr(8n, 5n),
    movMr(4n, 0n, 8n),
    movRm32(0n, 1n, 120n),
    movMr(4n, 128n, 0n),
    movRm32(6n, 1n, 124n),
    addRr(6n, 1n),
    movMr(4n, 104n, 6n),
    movRm(7n, 8n, 72n),
    movRr(6n, 7n),
    shlRi(6n, 32n),
    shrRi(6n, 32n),
    addRr(6n, 1n),
    movMr(4n, 96n, 6n),
    shrRi(7n, 32n),
    movMr(4n, 168n, 7n),
    movRr(7n, 0n),
    shlRi(7n, 2n),
    addRr(7n, 0n),
    shlRi(7n, 12n),
    addRr(7n, 6n),
    movMr(4n, 160n, 7n),
    movRm(10n, 8n, 0n),
    movRm(14n, 8n, 8n),
    shlRi(14n, 2n),
    addRr(14n, 5n),
    movRm(0n, 8n, 16n),
    movMr(4n, 136n, 0n),
    movRm(0n, 8n, 24n),
    movMr(4n, 144n, 0n),
    movRm(0n, 8n, 32n),
    shlRi(0n, 2n),
    addRr(0n, 5n),
    movMr(4n, 32n, 0n),
    movMr(4n, 40n, 0n),
    movRm(1n, 8n, 40n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5w_nocc"),
    movRi(0n, 32n),
    subRr(0n, 1n),
    movMr(4n, 48n, 0n),
    movRi(0n, 1n),
    shlRcl(0n),
    movMr(4n, 56n, 0n),
    jmp("Lr5w_ccok"),
    label("Lr5w_nocc"),
    xorRr(0n, 0n),
    movMr(4n, 48n, 0n),
    movMr(4n, 56n, 0n),
    label("Lr5w_ccok"),
    movRm(0n, 8n, 48n),
    movMr(4n, 64n, 0n),
    movRm(0n, 8n, 56n),
    movMr(4n, 112n, 0n),
    movRm(0n, 8n, 64n),
    movMr(4n, 120n, 0n),
    movRr(3n, 10n),
    shrRi(3n, 3n),
    addRr(3n, 2n),
    xorRr(12n, 12n),
    xorRr(13n, 13n),
    movRr(1n, 10n),
    andRi(1n, 7n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5w_tile_sel"),
    movzxRm8(12n, 3n, 0n),
    shrRcl(12n),
    movRi(13n, 8n),
    subRr(13n, 1n),
    addRi(3n, 1n),
    jmp("Lr5w_tile_sel"),
    label("Lr5w_next_tile"),
    movRm(0n, 4n, 32n),
    cmpRr(14n, 0n),
    jcc("ae", "Lr5w_plain"),
    movRr(0n, 14n),
    movRm(6n, 4n, 152n),
    subRr(0n, 6n),
    shrRi(0n, 2n),
    movRm(6n, 4n, 136n),
    addRr(0n, 6n),
    movRm(7n, 4n, 64n),
    cmpRr(0n, 7n),
    jcc("b", "Lr5w_xy_s"),
    xorRr(2n, 2n),
    divR(7n),
    movRm(6n, 4n, 144n),
    addRr(6n, 0n),
    movMr(4n, 144n, 6n),
    movMr(4n, 136n, 2n),
    jmp("Lr5w_tile_sel"),
    label("Lr5w_xy_s"),
    movMr(4n, 136n, 0n),
    label("Lr5w_tile_sel"),
    movRm(0n, 4n, 32n),
    cmpRr(14n, 0n),
    jcc("ae", "Lr5w_plain"),
    movMr(4n, 152n, 14n),
    movRm(1n, 4n, 112n),
    cmpRi(1n, 0n),
    jcc("ne", "Lr5w_ts_meta"),
    movMr(4n, 24n, 0n),
    xorRr(0n, 0n),
    jmp("Lr5w_ts_gid"),
    label("Lr5w_ts_meta"),
    movRm(6n, 4n, 144n),
    shrRcl(6n),
    movRm(7n, 4n, 120n),
    imulRr(6n, 7n),
    movRm(7n, 4n, 136n),
    shrRcl(7n),
    movRr(8n, 6n),
    addRr(8n, 7n),
    shlRi(8n, 2n),
    movRm(9n, 4n, 104n),
    addRr(8n, 9n),
    movRm32(0n, 8n, 0n),
    movRm(10n, 4n, 64n),
    movRr(11n, 7n),
    addRi(11n, 1n),
    label("Lr5w_ts_coal"),
    movRr(2n, 11n),
    shlRcl(2n),
    cmpRr(2n, 10n),
    jcc("ae", "Lr5w_ts_cap"),
    addRi(8n, 4n),
    movRm32(6n, 8n, 0n),
    cmpRr(6n, 0n),
    jcc("ne", "Lr5w_ts_end"),
    addRi(11n, 1n),
    jmp("Lr5w_ts_coal"),
    label("Lr5w_ts_cap"),
    movRr(2n, 10n),
    label("Lr5w_ts_end"),
    movRm(6n, 4n, 136n),
    subRr(2n, 6n),
    shlRi(2n, 2n),
    addRr(2n, 14n),
    movRm(6n, 4n, 32n),
    cmpRr(2n, 6n),
    jcc("be", "Lr5w_ts_te"),
    movRr(2n, 6n),
    label("Lr5w_ts_te"),
    movMr(4n, 24n, 2n),
    label("Lr5w_ts_gid"),
    movRm(6n, 4n, 128n),
    cmpRr(0n, 6n),
    jcc("ae", "Lr5w_sec"),
    movRr(15n, 0n),
    shlRi(15n, 2n),
    addRr(15n, 0n),
    shlRi(15n, 12n),
    movRm(6n, 4n, 96n),
    addRr(15n, 6n),
    shlRi(0n, 3n),
    movRm(6n, 4n, 88n),
    addRr(0n, 6n),
    movRm32(6n, 0n, 128n),
    movMr(4n, 80n, 6n),
    movRm32(7n, 0n, 132n),
    movMr(4n, 72n, 7n),
    label("Lr5w_reenter"),
    movRm(0n, 4n, 80n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5w_m0"),
    cmpRi(0n, 1n),
    jcc("e", "Lr5w_m1"),
    jmp("Lr5w_m2")
  );
  const a1 = xaR5wMatchOnto(xaR5wModesOnto(a0));
  const a2 = xaAsm(
    a1,
    label("Lr5w_plain"),
    movRi(7n, 1n),
    jmp("Lr5w_fin"),
    label("Lr5w_sec"),
    movRi(7n, 2n),
    jmp("Lr5w_fin"),
    label("Lr5w_badref"),
    movRi(7n, -10n),
    label("Lr5w_fin"),
    movRr(0n, 14n),
    movRm(6n, 4n, 152n),
    subRr(0n, 6n),
    shrRi(0n, 2n),
    movRm(6n, 4n, 136n),
    addRr(0n, 6n),
    movRm(11n, 4n, 64n),
    cmpRr(0n, 11n),
    jcc("b", "Lr5w_fxy"),
    xorRr(2n, 2n),
    divR(11n),
    movRm(6n, 4n, 144n),
    addRr(6n, 0n),
    movMr(4n, 144n, 6n),
    movRr(0n, 2n),
    label("Lr5w_fxy"),
    movMr(4n, 136n, 0n),
    movRm(8n, 4n, 0n),
    movRm(2n, 4n, 8n),
    subRr(3n, 2n),
    shlRi(3n, 3n),
    subRr(3n, 13n),
    movMr(8n, 0n, 3n),
    subRr(14n, 5n),
    shrRi(14n, 2n),
    movMr(8n, 8n, 14n),
    movRm(0n, 4n, 136n),
    movMr(8n, 16n, 0n),
    movRm(0n, 4n, 144n),
    movMr(8n, 24n, 0n),
    movMr(8n, 72n, 7n),
    addRi(4n, 192n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    jmp(29n)
  );
  return a2;
}

/** Inline 32-bit SWAR big-endian refill for progressive AC scans (r12=bb, r13=bc, rbx=src, rbp=src_safe_end). */
// local
function xaR5pAcRefill(acc: unknown, lblOk: unknown, lblSl: unknown, lblLp: unknown, lblFf: unknown, lblDn: unknown): unknown {
  return xaAsm(
    acc,
    cmpRi(13n, 31n),
    jcc("ae", lblOk),
    cmpRr(3n, 5n),
    jcc("a", lblSl),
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
    jcc("ne", lblSl),
    shlRi(12n, 32n),
    orRr(12n, 0n),
    addRi(13n, 32n),
    addRi(3n, 4n),
    jmp(lblOk),
    label(lblSl),
    movRm(2n, 4n, 40n),
    label(lblLp),
    cmpRi(13n, 56n),
    jcc("a", lblDn),
    cmpRr(3n, 2n),
    jcc("ae", lblDn),
    movzxRm8(0n, 3n, 0n),
    addRi(3n, 1n),
    cmpRi(0n, 255n),
    jcc("ne", lblFf),
    cmpRr(3n, 2n),
    jcc("ae", (lblDn + "_b")),
    movzxRm8(6n, 3n, 0n),
    cmpRi(6n, 0n),
    jcc("ne", (lblDn + "_b")),
    addRi(3n, 1n),
    label(lblFf),
    shlRi(12n, 8n),
    orRr(12n, 0n),
    addRi(13n, 8n),
    jmp(lblLp),
    label((lblDn + "_b")),
    subRi(3n, 1n),
    label(lblDn),
    label(lblOk)
  );
}

/**
 * Inline 10-bit fast + 1..16-bit canonical slow AC Huffman decode from r15 ([0..4095]=10b fast, [4096..]=slow).
 * Returns sym (0..255) in rax(0), consumes bits from (r12, r13); jumps to Lr5jp_rb on error/EOF.
 */
// local
function xaR5pAcHuff(acc: unknown, pfx: unknown): unknown {
  const a0 = xaR5pAcRefill(acc, (pfx + "_ok"), (pfx + "_sl"), (pfx + "_lp"), (pfx + "_ff"), (pfx + "_dn"));
  const a1 = xaAsm(
    a0,
    cmpRi(13n, 10n),
    jcc("b", (pfx + "_sw")),
    movRr(1n, 13n),
    subRi(1n, 10n),
    movRr(0n, 12n),
    shrRcl(0n),
    andRi(0n, 1023n),
    shlRi(0n, 2n),
    addRr(0n, 15n),
    movRm32(0n, 0n, 0n),
    cmpRi(0n, 0n),
    jcc("e", (pfx + "_sw")),
    movRr(1n, 0n),
    andRi(1n, 31n),
    cmpRr(1n, 13n),
    jcc("a", "Lr5jp_rb"),
    subRr(13n, 1n),
    shrRi(0n, 6n),
    jmp((pfx + "_gt")),
    label((pfx + "_sw")),
    movRi(6n, 1n),
    label((pfx + "_sp")),
    cmpRi(6n, 16n),
    jcc("a", "Lr5jp_rb"),
    cmpRr(6n, 13n),
    jcc("a", "Lr5jp_rb"),
    movRr(1n, 13n),
    subRr(1n, 6n),
    movRr(0n, 12n),
    shrRcl(0n),
    movRr(1n, 6n),
    movRi(2n, 1n),
    shlRcl(2n),
    subRi(2n, 1n),
    andRr(0n, 2n),
    movRr(2n, 6n),
    subRi(2n, 1n),
    shlRi(2n, 2n),
    addRr(2n, 15n),
    movRm32(11n, 2n, 4096n),
    movsxRr(32n, 11n, 11n),
    cmpRr(0n, 11n),
    jcc("ge", (pfx + "_sn")),
    subRr(13n, 6n),
    movRm32(11n, 2n, 4160n),
    movsxRr(32n, 11n, 11n),
    addRr(0n, 11n),
    cmpRi(0n, 0n),
    jcc("l", "Lr5jp_rb"),
    cmpRi(0n, 255n),
    jcc("a", "Lr5jp_rb"),
    addRr(0n, 15n),
    movzxRm8(0n, 0n, 4224n),
    jmp((pfx + "_gt")),
    label((pfx + "_sn")),
    addRi(6n, 1n),
    jmp((pfx + "_sp")),
    label((pfx + "_gt"))
  );
  return a1;
}

/** Emit Progressive AC First (ah==0) block body: r7(rdi)=bptr, r14=eb, [rsp+48]=ss, [rsp+56]=se, [rsp+64]=al. */
// local
function xaR5pAcFirstOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5jp_f0"),
    cmpRi(14n, 0n),
    jcc("le", "Lr5jp_f0_go"),
    subRi(14n, 1n),
    jmp("Lr5jp_next"),
    label("Lr5jp_f0_go"),
    movRm(8n, 4n, 48n),
    label("Lr5jp_f0_lp"),
    movRm(0n, 4n, 56n),
    cmpRr(8n, 0n),
    jcc("g", "Lr5jp_next")
  );
  const a1 = xaR5pAcHuff(a0, "Lr5jpf");
  const a2 = xaAsm(
    a1,
    movRr(9n, 0n),
    andRi(9n, 15n),
    shrRi(0n, 4n),
    cmpRi(9n, 0n),
    jcc("ne", "Lr5jp_f0_nz"),
    cmpRi(0n, 15n),
    jcc("ne", "Lr5jp_f0_eb"),
    addRi(8n, 16n),
    movRm(6n, 4n, 56n),
    cmpRr(8n, 6n),
    jcc("g", "Lr5jp_rb"),
    jmp("Lr5jp_f0_lp"),
    label("Lr5jp_f0_eb"),
    cmpRi(0n, 0n),
    jcc("e", "Lr5jp_next"),
    cmpRr(0n, 13n),
    jcc("a", "Lr5jp_rb"),
    subRr(13n, 0n),
    movRr(1n, 13n),
    movRr(6n, 12n),
    shrRcl(6n),
    movRr(1n, 0n),
    movRi(11n, 1n),
    shlRcl(11n),
    movRr(14n, 11n),
    subRi(11n, 1n),
    andRr(6n, 11n),
    addRr(14n, 6n),
    subRi(14n, 1n),
    jmp("Lr5jp_next"),
    label("Lr5jp_f0_nz"),
    cmpRi(9n, 10n),
    jcc("a", "Lr5jp_rb"),
    addRr(8n, 0n),
    movRm(6n, 4n, 56n),
    cmpRr(8n, 6n),
    jcc("g", "Lr5jp_rb"),
    cmpRr(9n, 13n),
    jcc("a", "Lr5jp_rb"),
    subRr(13n, 9n),
    movRr(1n, 13n),
    movRr(0n, 12n),
    shrRcl(0n),
    movRr(1n, 9n),
    movRi(11n, 1n),
    shlRcl(11n),
    subRi(11n, 1n),
    andRr(0n, 11n),
    movRr(1n, 9n),
    subRi(1n, 1n),
    movRi(6n, 1n),
    shlRcl(6n),
    movRr(2n, 0n),
    subRr(2n, 11n),
    cmpRr(0n, 6n),
    cmovcc("b", 0n, 2n),
    movRm(1n, 4n, 64n),
    shlRcl(0n),
    movRr(11n, 8n),
    shlRi(11n, 1n),
    addRr(11n, 7n),
    movMr16(11n, 0n, 0n),
    addRi(8n, 1n),
    jmp("Lr5jp_f0_lp")
  );
  return a2;
}

/** Fast 1-bit refill for AC Refine loops: skips refill completely whenever r13 >= 1 (97% of all refine bits!). */
// local
function xaR5pAcRefill1(acc: unknown, lblOk: unknown, lblSl: unknown, lblLp: unknown, lblFf: unknown, lblDn: unknown): unknown {
  return xaAsm(
    acc,
    cmpRi(13n, 1n),
    jcc("ae", lblOk),
    cmpRr(3n, 5n),
    jcc("a", lblSl),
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
    jcc("ne", lblSl),
    shlRi(12n, 32n),
    orRr(12n, 0n),
    addRi(13n, 32n),
    addRi(3n, 4n),
    jmp(lblOk),
    label(lblSl),
    movRm(2n, 4n, 40n),
    label(lblLp),
    cmpRi(13n, 56n),
    jcc("a", lblDn),
    cmpRr(3n, 2n),
    jcc("ae", lblDn),
    movzxRm8(0n, 3n, 0n),
    addRi(3n, 1n),
    cmpRi(0n, 255n),
    jcc("ne", lblFf),
    cmpRr(3n, 2n),
    jcc("ae", (lblDn + "_b")),
    movzxRm8(6n, 3n, 0n),
    cmpRi(6n, 0n),
    jcc("ne", (lblDn + "_b")),
    addRi(3n, 1n),
    label(lblFf),
    shlRi(12n, 8n),
    orRr(12n, 0n),
    addRi(13n, 8n),
    jmp(lblLp),
    label((lblDn + "_b")),
    subRi(3n, 1n),
    label(lblDn),
    label(lblOk)
  );
}

/**
 * Emit Progressive AC Refine (ah>0) block body: r7(rdi)=bptr, r14=eb, [rsp+48]=ss, [rsp+56]=se, [rsp+72]=p1v, [rsp+80]=m1v.
 * Preserves snapshot of block coeffs in [rsp+192..319] lazily (skipped on all-zero EOBRUN blocks for +15ms win!).
 */
// local
function xaR5pAcRefOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5jp_r0"),
    movRm(8n, 4n, 48n),
    cmpRi(14n, 0n),
    jcc("g", "Lr5jp_r_tail_nosnap"),
    movdquXm(0n, 7n, 0n),
    movdquXm(1n, 7n, 16n),
    movdquXm(2n, 7n, 32n),
    movdquXm(3n, 7n, 48n),
    movdquMx(4n, 192n, 0n),
    movdquMx(4n, 208n, 1n),
    movdquMx(4n, 224n, 2n),
    movdquMx(4n, 240n, 3n),
    movdquXm(0n, 7n, 64n),
    movdquXm(1n, 7n, 80n),
    movdquXm(2n, 7n, 96n),
    movdquXm(3n, 7n, 112n),
    movdquMx(4n, 256n, 0n),
    movdquMx(4n, 272n, 1n),
    movdquMx(4n, 288n, 2n),
    movdquMx(4n, 304n, 3n),
    label("Lr5jp_r_lp"),
    movRm(0n, 4n, 56n),
    cmpRr(8n, 0n),
    jcc("g", "Lr5jp_next")
  );
  const a1 = xaR5pAcHuff(a0, "Lr5jpr");
  const a2 = xaAsm(
    a1,
    movRr(9n, 0n),
    andRi(9n, 15n),
    shrRi(0n, 4n),
    cmpRi(9n, 1n),
    jcc("a", "Lr5jp_rb_r"),
    cmpRi(9n, 0n),
    jcc("e", "Lr5jp_r_sz0"),
    cmpRi(13n, 1n),
    jcc("b", "Lr5jp_rb_r"),
    subRi(13n, 1n),
    movRr(1n, 13n),
    movRr(6n, 12n),
    shrRcl(6n),
    andRi(6n, 1n),
    movRm(11n, 4n, 72n),
    movRm(2n, 4n, 80n),
    cmpRi(6n, 0n),
    cmovcc("e", 11n, 2n),
    movMr(4n, 88n, 11n),
    movRr(9n, 0n),
    movRi(10n, 1n),
    jmp("Lr5jp_r_sc"),
    label("Lr5jp_r_sz0"),
    cmpRi(0n, 15n),
    jcc("ne", "Lr5jp_r_eb"),
    movRi(9n, 15n),
    xorRr(10n, 10n),
    jmp("Lr5jp_r_sc"),
    label("Lr5jp_r_eb"),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5jp_r_ebr"),
    movRi(14n, 1n),
    jmp("Lr5jp_r_tail"),
    label("Lr5jp_r_ebr"),
    cmpRr(0n, 13n),
    jcc("a", "Lr5jp_rb_r"),
    subRr(13n, 0n),
    movRr(1n, 13n),
    movRr(6n, 12n),
    shrRcl(6n),
    movRr(1n, 0n),
    movRi(11n, 1n),
    shlRcl(11n),
    movRr(14n, 11n),
    subRi(11n, 1n),
    andRr(6n, 11n),
    addRr(14n, 6n),
    jmp("Lr5jp_r_tail"),
    label("Lr5jp_r_sc"),
    movRm(0n, 4n, 56n),
    cmpRr(8n, 0n),
    jcc("g", "Lr5jp_rb_r"),
    movRr(11n, 8n),
    shlRi(11n, 1n),
    addRr(11n, 7n)
  );
  const a3 = xaAsm(xaR4xRaw(a2, [73n, 15n, 191n, 3n]), cmpRi(0n, 0n), jcc("e", "Lr5jp_r_z"));
  const a4 = xaR5pAcRefill1(a3, "Lr5jrs_ok", "Lr5jrs_sl", "Lr5jrs_lp", "Lr5jrs_ff", "Lr5jrs_dn");
  const a5 = xaAsm(
    a4,
    cmpRi(13n, 1n),
    jcc("b", "Lr5jp_rb_r"),
    subRi(13n, 1n),
    movRr(1n, 13n),
    movRr(6n, 12n),
    shrRcl(6n),
    andRi(6n, 1n),
    movRr(11n, 8n),
    shlRi(11n, 1n),
    addRr(11n, 7n)
  );
  const a6 = xaAsm(
    xaR4xRaw(a5, [73n, 15n, 191n, 3n]),
    movRm(2n, 4n, 72n),
    movRm(1n, 4n, 80n),
    cmpRi(0n, 0n),
    cmovcc("l", 2n, 1n),
    xorRr(1n, 1n),
    cmpRi(6n, 0n),
    cmovcc("e", 2n, 1n),
    addRr(0n, 2n),
    movMr16(11n, 0n, 0n),
    addRi(8n, 1n),
    jmp("Lr5jp_r_sc"),
    label("Lr5jp_r_z"),
    cmpRi(9n, 0n),
    jcc("e", "Lr5jp_r_zd"),
    subRi(9n, 1n),
    addRi(8n, 1n),
    jmp("Lr5jp_r_sc"),
    label("Lr5jp_r_zd"),
    cmpRi(10n, 0n),
    jcc("e", "Lr5jp_r_zrl"),
    movRm(0n, 4n, 88n),
    movMr16(11n, 0n, 0n),
    label("Lr5jp_r_zrl"),
    addRi(8n, 1n),
    jmp("Lr5jp_r_lp"),
    label("Lr5jp_r_tail_nosnap"),
    movRi(10n, 1n),
    jmp("Lr5jp_r_tgo"),
    label("Lr5jp_r_tail"),
    xorRr(10n, 10n),
    label("Lr5jp_r_tgo"),
    movRm(6n, 4n, 56n),
    cmpRr(8n, 6n),
    jcc("g", "Lr5jp_r_tdn"),
    pxorXx(7n, 7n),
    movdquXm(0n, 7n, 0n),
    movdquXm(1n, 7n, 16n),
    movdquXm(2n, 7n, 32n),
    movdquXm(3n, 7n, 48n)
  );
  const a6b = xaAsm(
    xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(a6, 117n, 0n, 7n), 117n, 1n, 7n), 117n, 2n, 7n), 117n, 3n, 7n), 99n, 0n, 1n), 99n, 2n, 3n), 215n, 0n, 0n),
    xorRi(0n, 65535n),
    andRi(0n, 65535n),
    movRr(9n, 0n)
  );
  const a6c = xaAsm(
    xaR4xSse2(a6b, 215n, 2n, 2n),
    xorRi(2n, 65535n),
    andRi(2n, 65535n),
    shlRi(2n, 16n),
    orRr(9n, 2n),
    movdquXm(0n, 7n, 64n),
    movdquXm(1n, 7n, 80n),
    movdquXm(2n, 7n, 96n),
    movdquXm(3n, 7n, 112n)
  );
  const a6d = xaAsm(
    xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(a6c, 117n, 0n, 7n), 117n, 1n, 7n), 117n, 2n, 7n), 117n, 3n, 7n), 99n, 0n, 1n), 99n, 2n, 3n), 215n, 0n, 0n),
    xorRi(0n, 65535n),
    andRi(0n, 65535n),
    shlRi(0n, 32n),
    orRr(9n, 0n)
  );
  const a7 = xaAsm(
    xaR4xSse2(a6d, 215n, 2n, 2n),
    xorRi(2n, 65535n),
    andRi(2n, 65535n),
    shlRi(2n, 48n),
    orRr(9n, 2n),
    movRi(1n, 63n),
    subRr(1n, 6n),
    shlRcl(9n),
    shrRcl(9n),
    movRr(1n, 8n),
    shrRcl(9n),
    shlRcl(9n),
    cmpRi(9n, 0n),
    jcc("e", "Lr5jp_r_tdn"),
    cmpRi(10n, 0n),
    jcc("e", "Lr5jp_rt_lp"),
    movdquXm(0n, 7n, 0n),
    movdquXm(1n, 7n, 16n),
    movdquXm(2n, 7n, 32n),
    movdquXm(3n, 7n, 48n),
    movdquMx(4n, 192n, 0n),
    movdquMx(4n, 208n, 1n),
    movdquMx(4n, 224n, 2n),
    movdquMx(4n, 240n, 3n),
    movdquXm(0n, 7n, 64n),
    movdquXm(1n, 7n, 80n),
    movdquXm(2n, 7n, 96n),
    movdquXm(3n, 7n, 112n),
    movdquMx(4n, 256n, 0n),
    movdquMx(4n, 272n, 1n),
    movdquMx(4n, 288n, 2n),
    movdquMx(4n, 304n, 3n),
    label("Lr5jp_rt_lp"),
    cmpRi(9n, 0n),
    jcc("e", "Lr5jp_r_tdn")
  );
  const a7b = xaAsm(xaR4xRaw(a7, [77n, 15n, 188n, 193n]), movRr(11n, 9n), subRi(11n, 1n), andRr(9n, 11n));
  const a8 = xaR5pAcRefill1(a7b, "Lr5jrt_ok", "Lr5jrt_sl", "Lr5jrt_lp", "Lr5jrt_ff", "Lr5jrt_dn");
  const a9 = xaAsm(
    a8,
    cmpRi(13n, 1n),
    jcc("b", "Lr5jp_rb_r"),
    subRi(13n, 1n),
    movRr(1n, 13n),
    movRr(6n, 12n),
    shrRcl(6n),
    andRi(6n, 1n),
    movRr(11n, 8n),
    shlRi(11n, 1n),
    addRr(11n, 7n)
  );
  const a10 = xaAsm(
    xaR4xRaw(a9, [73n, 15n, 191n, 3n]),
    movRm(2n, 4n, 72n),
    movRm(1n, 4n, 80n),
    cmpRi(0n, 0n),
    cmovcc("l", 2n, 1n),
    xorRr(1n, 1n),
    cmpRi(6n, 0n),
    cmovcc("e", 2n, 1n),
    addRr(0n, 2n),
    movMr16(11n, 0n, 0n),
    jmp("Lr5jp_rt_lp"),
    label("Lr5jp_r_tdn"),
    subRi(14n, 1n),
    jmp("Lr5jp_next"),
    label("Lr5jp_rb_r"),
    movdquXm(0n, 4n, 192n),
    movdquXm(1n, 4n, 208n),
    movdquXm(2n, 4n, 224n),
    movdquXm(3n, 4n, 240n),
    movdquMx(7n, 0n, 0n),
    movdquMx(7n, 16n, 1n),
    movdquMx(7n, 32n, 2n),
    movdquMx(7n, 48n, 3n),
    movdquXm(0n, 4n, 256n),
    movdquXm(1n, 4n, 272n),
    movdquXm(2n, 4n, 288n),
    movdquXm(3n, 4n, 304n),
    movdquMx(7n, 64n, 0n),
    movdquMx(7n, 80n, 1n),
    movdquMx(7n, 96n, 2n),
    movdquMx(7n, 112n, 3n),
    jmp("Lr5jp_rb")
  );
  return a10;
}

/**
 * Emit `Lr5j_prog_ac` (dispatched via flt=15, bpp=6 mode0=AC-first / bpp=7 mode1=AC-refine; r11 = send).
 * Frame (336B): [0]=dp, [8]=s_base, [16]=st_ptr, [24]=mode, [32]=nblks, [40]=s_end, [48]=ss, [56]=se, [64]=al,
 * [72]=p1v, [80]=m1v, [88]=nv, [96]=bw, [104]=cbw, [112]=blk, [120]=bx, [128]=by, [136..167]=snap(src,bb,bc,eb).
 */
export function xaR5xJpegProgAcOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5j_prog_ac"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 336n),
    movMr(4n, 0n, 6n),
    movMr(4n, 8n, 2n),
    movRr(15n, 1n),
    subRi(9n, 6n),
    movMr(4n, 24n, 9n),
    movRr(0n, 11n),
    addRr(0n, 2n),
    movMr(4n, 40n, 0n),
    movRr(5n, 0n),
    subRi(5n, 4n),
    addRr(8n, 6n),
    movMr(4n, 16n, 8n),
    movRm(3n, 8n, 0n),
    addRr(3n, 2n),
    movRm(12n, 8n, 8n),
    movRm(13n, 8n, 16n),
    movRm(0n, 8n, 24n),
    movMr(4n, 112n, 0n),
    movRm(1n, 8n, 32n),
    movMr(4n, 32n, 1n),
    movRm(14n, 8n, 40n),
    movRm(6n, 8n, 48n),
    movRr(7n, 6n),
    andRi(7n, 63n),
    movMr(4n, 48n, 7n),
    movRr(7n, 6n),
    shrRi(7n, 8n),
    andRi(7n, 63n),
    movMr(4n, 56n, 7n),
    movRr(1n, 6n),
    shrRi(1n, 16n),
    andRi(1n, 15n),
    movMr(4n, 64n, 1n),
    movRi(7n, 1n),
    shlRcl(7n),
    movMr(4n, 72n, 7n),
    negR(7n),
    movMr(4n, 80n, 7n),
    movRr(7n, 6n),
    shrRi(7n, 24n),
    andRi(7n, 65535n),
    movMr(4n, 96n, 7n),
    movRr(7n, 6n),
    shrRi(7n, 40n),
    andRi(7n, 65535n),
    movMr(4n, 104n, 7n),
    xorRr(2n, 2n),
    divR(7n),
    movMr(4n, 128n, 0n),
    movMr(4n, 120n, 2n),
    label("Lr5jp_blp"),
    movRm(0n, 4n, 112n),
    movRm(1n, 4n, 32n),
    cmpRr(0n, 1n),
    jcc("ae", "Lr5jp_ok"),
    movMr(4n, 136n, 3n),
    movMr(4n, 144n, 12n),
    movMr(4n, 152n, 13n),
    movMr(4n, 160n, 14n),
    movRm(7n, 4n, 128n),
    movRm(6n, 4n, 96n),
    imulRr(7n, 6n),
    movRm(6n, 4n, 120n),
    addRr(7n, 6n),
    shlRi(7n, 7n),
    movRm(6n, 4n, 0n),
    addRr(7n, 6n),
    movRm(0n, 4n, 24n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5jp_f0"),
    jmp("Lr5jp_r0")
  );
  const a1 = xaR5pAcRefOnto(xaR5pAcFirstOnto(a0));
  const a2 = xaAsm(
    a1,
    label("Lr5jp_next"),
    movRm(0n, 4n, 112n),
    addRi(0n, 1n),
    movMr(4n, 112n, 0n),
    movRm(0n, 4n, 120n),
    addRi(0n, 1n),
    movRm(1n, 4n, 104n),
    cmpRr(0n, 1n),
    jcc("b", "Lr5jp_bxok"),
    xorRr(0n, 0n),
    movRm(1n, 4n, 128n),
    addRi(1n, 1n),
    movMr(4n, 128n, 1n),
    label("Lr5jp_bxok"),
    movMr(4n, 120n, 0n),
    jmp("Lr5jp_blp"),
    label("Lr5jp_rb"),
    movRm(3n, 4n, 136n),
    movRm(12n, 4n, 144n),
    movRm(13n, 4n, 152n),
    movRm(14n, 4n, 160n),
    movRi(7n, 2n),
    jmp("Lr5jp_fin"),
    label("Lr5jp_ok"),
    movRi(7n, 1n),
    label("Lr5jp_fin"),
    movRm(8n, 4n, 16n),
    movRm(2n, 4n, 8n),
    subRr(3n, 2n),
    movMr(8n, 0n, 3n),
    movMr(8n, 8n, 12n),
    movMr(8n, 16n, 13n),
    movRm(0n, 4n, 112n),
    movMr(8n, 24n, 0n),
    movMr(8n, 40n, 14n),
    movMr(8n, 56n, 7n),
    addRi(4n, 336n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    jmp(29n)
  );
  return a2;
}

/** Zero-loop, zero-branch, zero-scratch exact 32-bit SSE2 WHT4x4 on [rsp+128..159] (s16[16]) for Lr5v_vp8_res. */
// local
function xaR5fWhtOnto(acc: unknown): unknown {
  const bf = ((a) => {
    return xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(xaAsm(
      xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(xaAsm(a, movdqaXx(4n, 0n), movdqaXx(5n, 1n)), 254n, 4n, 3n), 250n, 0n, 3n), 254n, 5n, 2n), 250n, 1n, 2n),
      movdqaXx(2n, 4n),
      movdqaXx(3n, 0n)
    ), 250n, 2n, 5n), 254n, 4n, 5n), 250n, 3n, 1n), 254n, 0n, 1n);
  });
  const tr4d = ((a) => {
    return xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(xaAsm(
      xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(xaAsm(a, movdqaXx(5n, 4n), movdqaXx(6n, 2n), movdqaXx(7n, 2n)), 98n, 5n, 0n), 106n, 4n, 0n), 98n, 6n, 3n), 106n, 7n, 3n),
      movdqaXx(0n, 5n),
      movdqaXx(1n, 5n),
      movdqaXx(2n, 4n),
      movdqaXx(3n, 4n)
    ), 108n, 0n, 6n), 109n, 1n, 6n), 108n, 2n, 7n), 109n, 3n, 7n);
  });
  const a0 = xaR4xRaw(xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse2(xaAsm(acc, movdquXm(0n, 4n, 128n), movdquXm(2n, 4n, 144n), movdqaXx(1n, 0n), movdqaXx(3n, 2n)), 97n, 0n, 0n), 105n, 1n, 1n), 97n, 2n, 2n), 105n, 3n, 3n), [
    102n,
    15n,
    114n,
    224n,
    16n,
    102n,
    15n,
    114n,
    225n,
    16n,
    102n,
    15n,
    114n,
    226n,
    16n,
    102n,
    15n,
    114n,
    227n,
    16n
  ]);
  const a1 = tr4d(bf(a0));
  const a2 = xaR4xRaw(bf(xaR4xSse2(xaAsm(a1, movRi(0n, 3n), movqXr(5n, 0n), pshufdXxi(5n, 5n, 0n)), 254n, 0n, 5n)), [
    102n,
    15n,
    114n,
    228n,
    3n,
    102n,
    15n,
    114n,
    224n,
    3n,
    102n,
    15n,
    114n,
    226n,
    3n,
    102n,
    15n,
    114n,
    227n,
    3n
  ]);
  const a3 = xaR4xSse2(xaR4xSse2(xaR4xRaw(tr4d(a2), [
    102n,
    15n,
    114n,
    240n,
    16n,
    102n,
    15n,
    114n,
    241n,
    16n,
    102n,
    15n,
    114n,
    242n,
    16n,
    102n,
    15n,
    114n,
    243n,
    16n,
    102n,
    15n,
    114n,
    224n,
    16n,
    102n,
    15n,
    114n,
    225n,
    16n,
    102n,
    15n,
    114n,
    226n,
    16n,
    102n,
    15n,
    114n,
    227n,
    16n
  ]), 107n, 0n, 1n), 107n, 2n, 3n);
  const a4 = xaR4xSse2(xaR4xSse2(xaR4xSse2(xaAsm(a3, movdquMx(4n, 128n, 0n), movdquMx(4n, 144n, 2n)), 235n, 0n, 2n), 116n, 0n, 11n), 215n, 0n, 0n);
  return xaAsm(
    a4,
    movRm(2n, 4n, 312n),
    movRr(6n, 2n),
    orRi(6n, 2n),
    cmpRi(0n, 65535n),
    cmovcc("ne", 2n, 6n),
    movMr(4n, 312n, 2n),
    jmp("Lr5vf_ystart")
  );
}

/**
 * Emit Y/U/V per-MB fused recon+token-decode loop body for Lr5v_vp8_res (32B L1D-hot coeffs at [rsp+928..1695]).
 * r6 packs (bidx | (nzb << 8) | (first_k << 16)) & r5 advances +32/block (0 [rsp+56]/[rsp+72]/[rsp+288] traffic!).
 */
// local
function xaR5fMbBodyOnto(acc: unknown): unknown {
  return xaAsm(
    xaR4xRaw(xaAsm(
      xaR4xRaw(xaAsm(
        xaR5vNormB0(xaAsm(
          xaR4xRaw(xaAsm(
            acc,
            label("Lr5vf_ystart"),
            movRm(7n, 4n, 280n),
            movRm(0n, 4n, 304n),
            movRi(6n, 65536n),
            movRr(10n, 15n),
            cmpRi(0n, 0n),
            jcc("e", "Lr5vf_ysa"),
            xorRr(6n, 6n),
            addRi(10n, 792n),
            label("Lr5vf_ysa"),
            movzxRm16(1n, 7n, 0n),
            movMr(4n, 88n, 1n),
            movzxRm16(1n, 7n, 2n),
            movMr(4n, 96n, 1n),
            movRr(5n, 4n),
            addRi(5n, 928n),
            label("Lr5vf_blp"),
            movRr(0n, 6n),
            andRi(0n, 31n),
            cmpRi(0n, 24n),
            jcc("ae", "Lr5vf_recon"),
            cmpRi(0n, 16n),
            jcc("ne", "Lr5vf_bctx"),
            movRm(7n, 4n, 280n),
            movRi(6n, 16n),
            movRr(10n, 15n),
            addRi(10n, 528n),
            movzxRm16(1n, 7n, 8n),
            movMr(4n, 88n, 1n),
            movzxRm16(1n, 7n, 10n),
            movMr(4n, 96n, 1n),
            label("Lr5vf_bctx"),
            movRr(2n, 0n),
            addRr(2n, 15n),
            movzxRm8(2n, 2n, 1344n),
            andRi(6n, 65567n),
            movRr(7n, 2n),
            shlRi(7n, 8n),
            orRr(6n, 7n),
            movRr(1n, 2n),
            andRi(1n, 15n),
            shrRi(2n, 4n)
          ), [68n, 15n, 182n, 140n, 12n, 192n, 6n, 0n, 0n, 15n, 182n, 188n, 20n, 208n, 6n, 0n, 0n]),
          addRr(9n, 7n),
          movRr(8n, 6n),
          shrRi(8n, 16n),
          jmp("Lr5vf_dec_blk"),
          label("Lr5vf_blk_emp_n")
        ), 6n),
        label("Lr5vf_blk_emp"),
        movRr(0n, 6n),
        andRi(0n, 31n),
        cmpRi(0n, 24n),
        jcc("e", "Lr5vf_y2_emp"),
        xorRr(11n, 11n),
        movRr(2n, 6n),
        shrRi(2n, 8n),
        movRr(1n, 2n),
        andRi(1n, 15n),
        shrRi(2n, 4n),
        andRi(2n, 15n)
      ), [
        68n,
        136n,
        132n,
        4n,
        160n,
        0n,
        0n,
        0n,
        68n,
        136n,
        156n,
        12n,
        192n,
        6n,
        0n,
        0n,
        68n,
        136n,
        156n,
        20n,
        208n,
        6n,
        0n,
        0n
      ]),
      addRi(6n, 1n),
      addRi(5n, 32n),
      jmp("Lr5vf_blp"),
      label("Lr5vf_y2_emp"),
      xorRr(2n, 2n),
      movMr8(4n, 1736n, 2n),
      movMr8(4n, 1752n, 2n),
      jmp("Lr5vf_ystart"),
      label("Lr5vf_fin_yuv"),
      movRr(7n, 6n),
      shrRi(7n, 16n),
      xorRr(11n, 11n),
      movRi(1n, 11n),
      cmpRr(8n, 7n),
      cmovcc("g", 11n, 1n),
      movRr(2n, 6n),
      shrRi(2n, 8n),
      movRr(1n, 2n),
      andRi(1n, 15n),
      shrRi(2n, 4n),
      andRi(2n, 15n)
    ), [
      68n,
      136n,
      132n,
      4n,
      160n,
      0n,
      0n,
      0n,
      68n,
      136n,
      156n,
      12n,
      192n,
      6n,
      0n,
      0n,
      68n,
      136n,
      156n,
      20n,
      208n,
      6n,
      0n,
      0n
    ]),
    movzxRm16(7n, 5n, 0n),
    movRr(2n, 8n),
    subRi(2n, 1n),
    cmpRi(8n, 1n),
    cmovcc("e", 2n, 7n),
    cmpRi(11n, 0n),
    cmovcc("e", 2n, 11n),
    movRm(7n, 4n, 312n),
    movRr(1n, 7n),
    orRi(1n, 2n),
    cmpRi(2n, 0n),
    cmovcc("ne", 7n, 1n),
    movMr(4n, 312n, 7n),
    addRi(6n, 1n),
    addRi(5n, 32n),
    jmp("Lr5vf_blp")
  );
}

/** Phase B of Lr5v_vp8_res: register-promoted (r5=cur_meta, r12=cptr, r13=dst, r14=bidx) Y/U/V pred + IDCT on 768B L1D-hot coeffs! */
// local
function xaR5fMbReconOnto(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("Lr5vf_recon"),
    movRm(5n, 4n, 80n),
    movMr(4n, 192n, 3n),
    movMr(4n, 1696n, 12n),
    movMr(4n, 1704n, 13n),
    movMr(4n, 1712n, 14n),
    movRm(15n, 4n, 216n),
    movRm(13n, 4n, 64n),
    movRm(0n, 4n, 304n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5vf_rif"),
    movRr(7n, 13n),
    movzxRm8(0n, 5n, 4n),
    movRm(8n, 4n, 40n),
    xorRr(10n, 10n),
    movRm(1n, 4n, 256n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5vf_ryh"),
    movRi(10n, 1n),
    label("Lr5vf_ryh"),
    movRi(9n, 16n),
    call("Lr5v_pred_sq"),
    movRm(0n, 4n, 312n),
    andRi(0n, 2n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vf_ruv"),
    xorRr(14n, 14n),
    movRr(12n, 4n),
    addRi(12n, 928n),
    label("Lr5vf_rysl"),
    movRr(6n, 14n),
    addRr(6n, 4n),
    movzxRm8(8n, 6n, 160n),
    movRm(2n, 4n, 312n),
    andRi(2n, 1n),
    cmpRi(2n, 0n),
    jcc("e", "Lr5vf_rys_ny"),
    movRr(6n, 14n),
    shlRi(6n, 1n),
    addRr(6n, 4n),
    movzxRm16(2n, 6n, 128n),
    movMr16(12n, 0n, 2n),
    cmpRi(8n, 1n),
    jcc("g", "Lr5vf_rys_go"),
    cmpRi(2n, 0n),
    jcc("e", "Lr5vf_rysn"),
    jmp("Lr5vf_rys_go"),
    label("Lr5vf_rys_ny"),
    cmpRi(8n, 1n),
    jcc("le", "Lr5vf_rysn"),
    xorRr(2n, 2n),
    movMr16(12n, 0n, 2n),
    label("Lr5vf_rys_go"),
    movRr(10n, 12n),
    movRr(7n, 13n),
    call("Lr5vi_sub"),
    label("Lr5vf_rysn"),
    addRi(14n, 1n),
    addRi(12n, 32n),
    addRi(13n, 4n),
    movRr(1n, 14n),
    andRi(1n, 3n),
    cmpRi(1n, 0n),
    jcc("ne", "Lr5vf_rysl"),
    movRr(1n, 15n),
    shlRi(1n, 2n),
    subRi(1n, 16n),
    addRr(13n, 1n),
    cmpRi(14n, 16n),
    jcc("b", "Lr5vf_rysl"),
    jmp("Lr5vf_ruv"),
    label("Lr5vf_rif"),
    xorRr(1n, 1n),
    movRm(2n, 4n, 40n),
    cmpRi(2n, 0n),
    jcc("e", "Lr5vf_ria"),
    orRi(1n, 9n),
    label("Lr5vf_ria"),
    movRm(2n, 4n, 256n),
    cmpRi(2n, 0n),
    jcc("e", "Lr5vf_rib"),
    orRi(1n, 2n),
    label("Lr5vf_rib"),
    addRi(2n, 1n),
    movRm(6n, 4n, 248n),
    cmpRr(2n, 6n),
    jcc("ae", "Lr5vf_ric"),
    orRi(1n, 16n),
    label("Lr5vf_ric"),
    movMr(4n, 208n, 1n),
    xorRr(14n, 14n),
    movRr(12n, 4n),
    addRi(12n, 928n),
    label("Lr5vf_rifl"),
    movRr(7n, 13n),
    leaRip(6n, "Lr5vf_fl16"),
    addRr(6n, 14n),
    movzxRm8(8n, 6n, 0n),
    movRm(1n, 4n, 208n),
    orRr(8n, 1n),
    movRr(6n, 5n),
    addRr(6n, 14n),
    movzxRm8(0n, 6n, 4n),
    call("Lr5v_pred_four"),
    movRr(6n, 14n),
    addRr(6n, 4n),
    movzxRm8(8n, 6n, 160n),
    cmpRi(8n, 0n),
    jcc("e", "Lr5vf_rifn"),
    movRr(10n, 12n),
    movRr(7n, 13n),
    call("Lr5vi_sub"),
    label("Lr5vf_rifn"),
    addRi(14n, 1n),
    addRi(12n, 32n),
    addRi(13n, 4n),
    movRr(1n, 14n),
    andRi(1n, 3n),
    cmpRi(1n, 0n),
    jcc("ne", "Lr5vf_rifl"),
    movRr(1n, 15n),
    shlRi(1n, 2n),
    subRi(1n, 16n),
    addRr(13n, 1n),
    cmpRi(14n, 16n),
    jcc("b", "Lr5vf_rifl"),
    label("Lr5vf_ruv"),
    shrRi(15n, 1n),
    movRm(13n, 4n, 272n),
    movRr(7n, 13n),
    movzxRm8(0n, 5n, 3n),
    movRm(8n, 4n, 40n),
    xorRr(10n, 10n),
    movRm(1n, 4n, 256n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5vf_ruh"),
    movRi(10n, 1n),
    label("Lr5vf_ruh"),
    movRi(9n, 8n),
    call("Lr5v_pred_sq"),
    movRm(0n, 4n, 312n),
    andRi(0n, 2n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vf_rvp"),
    movRi(14n, 16n),
    movRr(12n, 4n),
    addRi(12n, 1440n),
    label("Lr5vf_rul"),
    movRr(6n, 14n),
    addRr(6n, 4n),
    movzxRm8(8n, 6n, 160n),
    cmpRi(8n, 0n),
    jcc("e", "Lr5vf_run"),
    movRr(10n, 12n),
    movRr(7n, 13n),
    call("Lr5vi_sub"),
    label("Lr5vf_run"),
    addRi(14n, 1n),
    addRi(12n, 32n),
    addRi(13n, 4n),
    movRr(1n, 14n),
    andRi(1n, 1n),
    cmpRi(1n, 0n),
    jcc("ne", "Lr5vf_rul"),
    movRr(1n, 15n),
    shlRi(1n, 2n),
    subRi(1n, 8n),
    addRr(13n, 1n),
    cmpRi(14n, 20n),
    jcc("b", "Lr5vf_rul"),
    label("Lr5vf_rvp"),
    movRm(13n, 4n, 216n),
    movRr(1n, 13n),
    shlRi(13n, 3n),
    shlRi(1n, 2n),
    addRr(13n, 1n),
    movRm(1n, 4n, 272n),
    addRr(13n, 1n),
    movRr(7n, 13n),
    movzxRm8(0n, 5n, 3n),
    movRm(8n, 4n, 40n),
    xorRr(10n, 10n),
    movRm(1n, 4n, 256n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5vf_rvh"),
    movRi(10n, 1n),
    label("Lr5vf_rvh"),
    movRi(9n, 8n),
    call("Lr5v_pred_sq"),
    movRm(0n, 4n, 312n),
    andRi(0n, 2n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vf_rdn"),
    movRi(14n, 20n),
    movRr(12n, 4n),
    addRi(12n, 1568n),
    label("Lr5vf_rvl"),
    movRr(6n, 14n),
    addRr(6n, 4n),
    movzxRm8(8n, 6n, 160n),
    cmpRi(8n, 0n),
    jcc("e", "Lr5vf_rvn"),
    movRr(10n, 12n),
    movRr(7n, 13n),
    call("Lr5vi_sub"),
    label("Lr5vf_rvn"),
    addRi(14n, 1n),
    addRi(12n, 32n),
    addRi(13n, 4n),
    movRr(1n, 14n),
    andRi(1n, 1n),
    cmpRi(1n, 0n),
    jcc("ne", "Lr5vf_rvl"),
    movRr(1n, 15n),
    shlRi(1n, 2n),
    subRi(1n, 8n),
    addRr(13n, 1n),
    cmpRi(14n, 24n),
    jcc("b", "Lr5vf_rvl"),
    label("Lr5vf_rdn"),
    movRm(3n, 4n, 192n),
    movRm(15n, 4n, 200n),
    movRm(12n, 4n, 1696n),
    movRm(13n, 4n, 1704n),
    movRm(14n, 4n, 1712n),
    jmp("Lr5vf_mbdone")
  );
}

/**
 * Emit `Lr5v_vp8_res` (flt=20 mode=0 -> rt_r5_vp8_lpf_hw bit16=1, bit17=0, bit18=0, bit19=0):
 * Fused whole-row VP8 per-MB 768B L1D-hot decode-then-recon + LF-meta (0 STLF stalls, 0 107 KiB row_res, 0 per-blk swaps!).
 * Entry: r11=has_top|(mb_w<<1)|(send<<12), rsi=yuv_b, rdx=s_base, rcx=v8tab.
 */
export function xaR5xVp8ResOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5v_vp8_res"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 1760n),
    movMr(4n, 240n, 6n),
    movMr(4n, 0n, 2n),
    movMr(4n, 200n, 1n),
    movRr(15n, 1n),
    pxorXx(11n, 11n),
    movRi(0n, 134154239n),
    movqXr(12n, 0n),
    pshufdXxi(12n, 12n, 0n),
    movRi(0n, -134088703n),
    movqXr(13n, 0n),
    pshufdXxi(13n, 13n, 0n),
    movRi(0n, 1316703867n),
    movqXr(14n, 0n),
    pshufdXxi(14n, 14n, 0n),
    movRi(0n, -1970500980n),
    movqXr(15n, 0n),
    pshufdXxi(15n, 15n, 0n),
    movRr(0n, 11n),
    andRi(0n, 1n),
    movMr(4n, 40n, 0n),
    movRr(1n, 11n),
    shrRi(1n, 1n),
    andRi(1n, 2047n),
    movMr(4n, 248n, 1n),
    shrRi(11n, 12n),
    addRr(11n, 2n),
    subRi(11n, 4n),
    movMr(4n, 48n, 11n),
    movRr(7n, 1n),
    shlRi(7n, 4n),
    movMr(4n, 216n, 7n),
    movRr(8n, 7n),
    shlRi(8n, 6n),
    movRr(9n, 7n),
    shlRi(9n, 3n),
    addRr(8n, 9n),
    addRr(8n, 6n),
    movMr(4n, 264n, 8n),
    movRr(9n, 1n),
    shlRi(9n, 1n),
    addRi(9n, 103n),
    andRi(9n, -8n),
    addRr(9n, 8n),
    movMr(4n, 904n, 9n),
    movRm(3n, 8n, 0n),
    addRr(3n, 2n),
    movRm(12n, 8n, 8n),
    movRm(13n, 8n, 16n),
    subRi(13n, 1n),
    movRm(14n, 8n, 24n),
    cmpRi(14n, -7n),
    jcc("ge", "Lr5vf_shi"),
    xorRr(12n, 12n),
    jmp("Lr5vf_shd"),
    label("Lr5vf_shi"),
    movRi(1n, 56n),
    subRr(1n, 14n),
    shlRcl(12n),
    label("Lr5vf_shd"),
    xorRr(0n, 0n),
    movMr(4n, 256n, 0n),
    movMr(4n, 1744n, 0n),
    movMr8(4n, 1752n, 0n),
    label("Lr5vf_mloop"),
    movRm(0n, 4n, 256n),
    movRm(1n, 4n, 248n),
    cmpRr(0n, 1n),
    jcc("ae", "Lr5vf_allok"),
    movMr(4n, 8n, 3n),
    movMr(4n, 16n, 12n),
    movMr(4n, 24n, 13n),
    movMr(4n, 32n, 14n),
    movRm(6n, 4n, 1744n),
    movMr(4n, 232n, 6n),
    movzxRm8(6n, 4n, 1752n),
    movMr(4n, 224n, 6n),
    movRr(5n, 0n),
    shlRi(5n, 2n),
    addRr(5n, 0n),
    shlRi(5n, 2n),
    addRr(5n, 15n),
    addRi(5n, 1456n),
    movMr(4n, 80n, 5n),
    movRm(7n, 4n, 216n),
    movRr(8n, 7n),
    shlRi(8n, 5n),
    movRr(9n, 0n),
    shlRi(9n, 4n),
    addRr(8n, 9n),
    movRm(6n, 4n, 240n),
    addRr(8n, 6n),
    movMr(4n, 64n, 8n),
    movRr(8n, 7n),
    shlRi(8n, 6n),
    movRr(9n, 7n),
    shlRi(9n, 3n),
    subRr(8n, 9n),
    movRr(9n, 0n),
    shlRi(9n, 3n),
    addRr(8n, 9n),
    addRr(8n, 6n),
    movMr(4n, 272n, 8n),
    movRr(7n, 0n),
    shlRi(7n, 1n),
    movRm(11n, 4n, 264n),
    addRr(7n, 11n),
    movzxRm16(7n, 7n, 96n),
    movqXr(0n, 7n),
    leaRip(1n, "Lr5v_ntu_tab"),
    movdquXm(1n, 1n, 0n),
    movdquXm(2n, 1n, 16n),
    movdquXm(3n, 1n, 32n)
  );
  const a0n = xaAsm(
    xaR4xSse2(xaR4xSse2(xaR4xSse2(xaR4xSse38(a0, 0n, 0n, 1n), 219n, 0n, 2n), 116n, 0n, 11n), 223n, 0n, 3n),
    movdquMx(4n, 1728n, 0n),
    movzxRm8(0n, 5n, 2n),
    movMr(4n, 304n, 0n),
    xorRr(2n, 2n),
    movMr(4n, 312n, 2n),
    movdquMx(4n, 160n, 11n),
    movdquMx(4n, 176n, 11n),
    movzxRm8(1n, 5n, 1n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5vf_noskip"),
    movMr(4n, 1728n, 2n),
    movMr(4n, 1744n, 2n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5vf_recon"),
    movMr8(4n, 1736n, 2n),
    movMr8(4n, 1752n, 2n),
    jmp("Lr5vf_recon"),
    label("Lr5vf_noskip"),
    movzxRm8(0n, 5n, 0n),
    andRi(0n, 3n),
    movRr(1n, 0n),
    shlRi(1n, 1n),
    addRr(1n, 0n),
    shlRi(1n, 2n),
    addRr(1n, 15n),
    addRi(1n, 1408n),
    movMr(4n, 280n, 1n),
    movRm(0n, 4n, 304n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5vf_ystart"),
    movRi(6n, 24n),
    xorRr(8n, 8n),
    movRr(10n, 15n),
    addRi(10n, 264n),
    movRr(5n, 4n),
    addRi(5n, 128n),
    movRm(7n, 4n, 280n),
    movzxRm16(0n, 7n, 4n),
    movMr(4n, 88n, 0n),
    movzxRm16(0n, 7n, 6n),
    movMr(4n, 96n, 0n),
    movzxRm8(9n, 4n, 1736n),
    movzxRm8(1n, 4n, 1752n),
    addRr(9n, 1n),
    jmp("Lr5vf_dec_blk"),
    label("Lr5vf_blk_ret_n")
  );
  const a0b = xaAsm(
    xaR5vNormB0(a0n, 6n),
    label("Lr5vf_blk_ret"),
    movRr(0n, 6n),
    andRi(0n, 31n),
    cmpRi(0n, 24n),
    jcc("ne", "Lr5vf_fin_yuv"),
    xorRr(2n, 2n),
    movRi(1n, 11n),
    cmpRi(8n, 0n),
    cmovcc("ne", 2n, 1n),
    movMr8(4n, 1736n, 2n),
    movMr8(4n, 1752n, 2n),
    cmpRi(8n, 0n),
    jcc("e", "Lr5vf_ystart"),
    movRi(0n, 1n),
    movMr(4n, 312n, 0n)
  );
  const a1 = xaAsm(
    xaR5vDecBlkParam(xaR5fMbReconOnto(xaR5fMbBodyOnto(xaR5fWhtOnto(a0b))), "Lr5vf_", true),
    label("Lr5vf_mbdone"),
    pxorXx(11n, 11n),
    movdquXm(1n, 4n, 1728n)
  );
  const a2 = xaAsm(
    xaR5xSse2(xaR5xSse2(a1, 116n, 1n, 11n), 215n, 7n, 1n),
    xorRi(7n, 511n),
    andRi(7n, 511n),
    movRm(0n, 4n, 256n),
    movRr(1n, 0n),
    shlRi(1n, 1n),
    movRm(11n, 4n, 264n),
    addRr(1n, 11n),
    movMr16(1n, 96n, 7n),
    movzxRm8(2n, 5n, 0n),
    andRi(2n, 3n),
    shlRi(2n, 1n),
    movRm(6n, 4n, 304n),
    orRr(2n, 6n),
    shlRi(2n, 2n),
    addRr(2n, 11n),
    movRm32(2n, 2n, 64n),
    cmpRi(6n, 0n),
    jcc("ne", "Lr5vf_lfst"),
    movzxRm8(7n, 5n, 1n),
    cmpRi(7n, 0n),
    jcc("ne", "Lr5vf_lfsk"),
    movRm(7n, 4n, 312n),
    andRi(7n, 2n),
    cmpRi(7n, 0n),
    jcc("ne", "Lr5vf_lfst"),
    label("Lr5vf_lfsk"),
    orRi(2n, 16777216n),
    label("Lr5vf_lfst"),
    movRr(1n, 0n),
    shlRi(1n, 2n),
    movRm(11n, 4n, 904n),
    addRr(1n, 11n),
    movMr32(1n, 0n, 2n),
    addRi(0n, 1n),
    movMr(4n, 256n, 0n),
    jmp("Lr5vf_mloop"),
    label("Lr5vf_eof"),
    movRm(3n, 4n, 8n),
    movRm(12n, 4n, 16n),
    movRm(13n, 4n, 24n),
    movRm(14n, 4n, 32n),
    movRm(0n, 4n, 232n),
    movMr(4n, 1744n, 0n),
    movRm(0n, 4n, 224n),
    movMr8(4n, 1752n, 0n),
    movRi(7n, 2n),
    jmp("Lr5vf_fin"),
    label("Lr5vf_allok"),
    movRi(7n, 1n),
    label("Lr5vf_fin"),
    cmpRi(14n, 52n),
    jcc("le", "Lr5vf_fok"),
    movRm(2n, 4n, 0n),
    cmpRr(3n, 2n),
    jcc("be", "Lr5vf_fok"),
    subRi(14n, 8n),
    subRi(3n, 1n),
    label("Lr5vf_fok"),
    cmpRi(14n, -7n),
    jcc("ge", "Lr5vf_sho"),
    xorRr(12n, 12n),
    jmp("Lr5vf_shod"),
    label("Lr5vf_sho"),
    movRi(1n, 56n),
    subRr(1n, 14n),
    shrRcl(12n),
    label("Lr5vf_shod"),
    pxorXx(0n, 0n),
    movdquXm(1n, 4n, 1744n)
  );
  const a3 = xaAsm(
    xaR5xSse2(xaR5xSse2(a2, 116n, 1n, 0n), 215n, 6n, 1n),
    xorRi(6n, 511n),
    andRi(6n, 511n),
    movRm(5n, 4n, 264n),
    movRm(2n, 4n, 0n),
    subRr(3n, 2n),
    addRi(13n, 1n),
    movMr(5n, 0n, 3n),
    movMr(5n, 8n, 12n),
    movMr(5n, 16n, 13n),
    movMr(5n, 24n, 14n),
    movRm(0n, 4n, 256n),
    movMr(5n, 40n, 0n),
    movMr(5n, 48n, 6n),
    movMr(5n, 56n, 7n),
    addRi(4n, 1760n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    ret()
  );
  return a3;
}

/**
 * Emit exact RFC 6386 VP8 4x4 IDCT add for one block at r10=cptr (s16[16]), r7=dst_ptr, r15=stride, r8=eob.
 * Clobbers rax,rbx,rcx,rdx,rsi,r9,r11,xmm0..11 (preserves r12..r14 & xmm12..15 on all paths incl. Lr5vi_fulla).
 */
// local
function xaR5vIdctOneOnto(acc: unknown): unknown {
  const a0 = xaAsm(acc, label("Lr5vi_sub"), movRr(11n, 10n));
  const a1 = xaR4xSse2(xaR4xRaw(xaAsm(
    xaR4xRaw(xaAsm(
      xaR4xSse2(xaR4xRaw(xaAsm(
        xaR4xRaw(xaAsm(
          xaR4xRaw(a0, [73n, 15n, 191n, 3n]),
          cmpRi(8n, 1n),
          jcc("g", "Lr5vi_full"),
          addRi(0n, 4n),
          sarRi(0n, 3n),
          movqXr(1n, 0n),
          pxorXx(2n, 2n),
          movRr(6n, 7n)
        ), [102n, 15n, 110n, 6n]),
        addRr(6n, 15n)
      ), [102n, 15n, 110n, 30n]), 98n, 0n, 3n),
      addRr(6n, 15n)
    ), [102n, 15n, 110n, 38n]),
    addRr(6n, 15n)
  ), [102n, 15n, 110n, 30n]), 98n, 4n, 3n);
  const a2s = xaAsm(
    xaR4xRaw(a1, [
      242n,
      15n,
      112n,
      201n,
      0n,
      102n,
      15n,
      108n,
      201n,
      102n,
      15n,
      96n,
      194n,
      102n,
      15n,
      96n,
      226n,
      102n,
      15n,
      237n,
      193n,
      102n,
      15n,
      237n,
      225n,
      102n,
      15n,
      103n,
      196n
    ]),
    movqRx(0n, 0n),
    pshufdXxi(0n, 0n, 78n),
    movqRx(2n, 0n),
    movRr(6n, 7n),
    movMr32(6n, 0n, 0n),
    shrRi(0n, 32n),
    addRr(6n, 15n),
    movMr32(6n, 0n, 0n),
    addRr(6n, 15n),
    movMr32(6n, 0n, 2n),
    shrRi(2n, 32n),
    addRr(6n, 15n),
    movMr32(6n, 0n, 2n),
    ret(),
    label("Lr5vi_full"),
    movdquXm(0n, 10n, 0n),
    movdquXm(2n, 10n, 16n),
    movdqaXx(4n, 0n),
    movdqaXx(5n, 0n),
    movdqaXx(6n, 13n)
  );
  const a2t = xaAsm(
    xaR4xRaw(a2s, [
      102n,
      15n,
      238n,
      226n,
      102n,
      15n,
      234n,
      234n,
      102n,
      65n,
      15n,
      101n,
      228n,
      102n,
      15n,
      101n,
      245n,
      102n,
      15n,
      235n,
      230n,
      102n,
      15n,
      215n,
      196n
    ]),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5vi_fulla"),
    pshufdXxi(1n, 0n, 78n),
    pshufdXxi(3n, 2n, 78n),
    movdqaXx(6n, 14n),
    movdqaXx(7n, 15n),
    movdqaXx(4n, 0n),
    movdqaXx(5n, 0n),
    movdqaXx(8n, 1n),
    movdqaXx(9n, 1n),
    movdqaXx(10n, 3n),
    movdqaXx(11n, 3n)
  );
  const a2u = xaAsm(
    xaR4xRaw(a2t, [
      102n,
      15n,
      253n,
      226n,
      102n,
      15n,
      249n,
      234n,
      102n,
      68n,
      15n,
      229n,
      199n,
      102n,
      68n,
      15n,
      253n,
      193n,
      102n,
      68n,
      15n,
      229n,
      214n,
      102n,
      68n,
      15n,
      253n,
      211n,
      102n,
      69n,
      15n,
      249n,
      194n,
      102n,
      68n,
      15n,
      229n,
      206n,
      102n,
      68n,
      15n,
      253n,
      201n,
      102n,
      68n,
      15n,
      229n,
      223n,
      102n,
      68n,
      15n,
      253n,
      219n,
      102n,
      69n,
      15n,
      253n,
      203n
    ]),
    movdqaXx(0n, 4n),
    movdqaXx(3n, 4n),
    movdqaXx(1n, 5n),
    movdqaXx(2n, 5n)
  );
  const a2v = xaAsm(
    xaR4xRaw(a2u, [
      102n,
      65n,
      15n,
      253n,
      193n,
      102n,
      65n,
      15n,
      249n,
      217n,
      102n,
      65n,
      15n,
      253n,
      200n,
      102n,
      65n,
      15n,
      249n,
      208n,
      102n,
      15n,
      97n,
      193n,
      102n,
      15n,
      97n,
      211n
    ]),
    movdqaXx(4n, 0n)
  );
  const a2w = xaAsm(
    xaR4xRaw(a2v, [102n, 15n, 98n, 194n, 102n, 15n, 106n, 226n]),
    pshufdXxi(1n, 0n, 78n),
    movdqaXx(2n, 4n),
    pshufdXxi(3n, 4n, 78n),
    leaRip(0n, "Lr5v_ntu_tab"),
    movdquXm(5n, 0n, 48n)
  );
  const a2x = xaAsm(
    xaR4xRaw(a2w, [102n, 15n, 253n, 197n]),
    movdqaXx(4n, 0n),
    movdqaXx(5n, 0n),
    movdqaXx(8n, 1n),
    movdqaXx(9n, 1n),
    movdqaXx(10n, 3n),
    movdqaXx(11n, 3n)
  );
  const a2y = xaAsm(
    xaR4xRaw(a2x, [
      102n,
      15n,
      253n,
      226n,
      102n,
      15n,
      249n,
      234n,
      102n,
      68n,
      15n,
      229n,
      199n,
      102n,
      68n,
      15n,
      253n,
      193n,
      102n,
      68n,
      15n,
      229n,
      214n,
      102n,
      68n,
      15n,
      253n,
      211n,
      102n,
      69n,
      15n,
      249n,
      194n,
      102n,
      68n,
      15n,
      229n,
      206n,
      102n,
      68n,
      15n,
      253n,
      201n,
      102n,
      68n,
      15n,
      229n,
      223n,
      102n,
      68n,
      15n,
      253n,
      219n,
      102n,
      69n,
      15n,
      253n,
      203n
    ]),
    movdqaXx(0n, 4n),
    movdqaXx(3n, 4n),
    movdqaXx(1n, 5n),
    movdqaXx(2n, 5n)
  );
  const a2z = xaAsm(
    xaR4xRaw(a2y, [
      102n,
      65n,
      15n,
      253n,
      193n,
      102n,
      65n,
      15n,
      249n,
      217n,
      102n,
      65n,
      15n,
      253n,
      200n,
      102n,
      65n,
      15n,
      249n,
      208n,
      102n,
      15n,
      113n,
      224n,
      3n,
      102n,
      15n,
      113n,
      225n,
      3n,
      102n,
      15n,
      113n,
      226n,
      3n,
      102n,
      15n,
      113n,
      227n,
      3n,
      102n,
      15n,
      97n,
      193n,
      102n,
      15n,
      97n,
      211n
    ]),
    movdqaXx(4n, 0n)
  );
  const a2z1 = xaR4xSse2(xaR4xRaw(xaAsm(
    xaR4xRaw(xaAsm(
      xaR4xSse2(xaR4xRaw(xaAsm(
        xaR4xRaw(xaAsm(
          xaR4xRaw(a2z, [102n, 15n, 98n, 194n, 102n, 15n, 106n, 226n]),
          label("Lr5vi_add16"),
          pxorXx(2n, 2n),
          movRr(3n, 7n)
        ), [102n, 15n, 110n, 51n]),
        addRr(3n, 15n)
      ), [102n, 15n, 110n, 43n]), 98n, 6n, 5n),
      addRr(3n, 15n)
    ), [102n, 15n, 110n, 59n]),
    addRr(3n, 15n)
  ), [102n, 15n, 110n, 43n]), 98n, 7n, 5n);
  const a2 = xaAsm(
    xaR4xRaw(a2z1, [
      102n,
      15n,
      96n,
      242n,
      102n,
      15n,
      96n,
      250n,
      102n,
      15n,
      237n,
      240n,
      102n,
      15n,
      237n,
      252n,
      102n,
      15n,
      103n,
      247n
    ]),
    movqRx(0n, 6n),
    pshufdXxi(6n, 6n, 78n),
    movqRx(2n, 6n),
    movRr(3n, 7n),
    movMr32(3n, 0n, 0n),
    shrRi(0n, 32n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 2n),
    shrRi(2n, 32n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 2n),
    ret(),
    label("Lr5vi_fulla"),
    push(12n),
    push(13n),
    push(14n),
    subRi(4n, 64n),
    xorRr(9n, 9n),
    label("Lr5vi_v"),
    cmpRi(9n, 4n),
    jcc("ae", "Lr5vi_h_init"),
    movRr(11n, 9n),
    shlRi(11n, 1n),
    addRr(11n, 10n)
  );
  const a3 = xaAsm(xaR4xRaw(a2, [73n, 15n, 191n, 3n]), addRi(11n, 8n));
  const a4 = xaAsm(xaR4xRaw(a3, [73n, 15n, 191n, 11n]), addRi(11n, 8n));
  const a5 = xaAsm(xaR4xRaw(a4, [73n, 15n, 191n, 19n]), addRi(11n, 8n));
  const a6 = xaAsm(
    xaR4xRaw(a5, [73n, 15n, 191n, 51n]),
    movRr(12n, 0n),
    addRr(12n, 2n),
    movRr(13n, 0n),
    subRr(13n, 2n),
    movRr(14n, 1n),
    movRi(11n, 35468n),
    imulRr(14n, 11n),
    sarRi(14n, 16n),
    movRr(2n, 6n),
    movRi(11n, 20091n),
    imulRr(2n, 11n),
    sarRi(2n, 16n),
    addRr(2n, 6n),
    subRr(14n, 2n),
    movRr(0n, 1n),
    imulRr(0n, 11n),
    sarRi(0n, 16n),
    addRr(0n, 1n),
    movRr(2n, 6n),
    movRi(11n, 35468n),
    imulRr(2n, 11n),
    sarRi(2n, 16n),
    addRr(0n, 2n),
    movRr(11n, 9n),
    shlRi(11n, 2n),
    addRr(11n, 4n),
    movRr(1n, 12n),
    addRr(1n, 0n),
    movMr32(11n, 0n, 1n),
    movRr(1n, 13n),
    addRr(1n, 14n),
    movMr32(11n, 16n, 1n),
    movRr(1n, 13n),
    subRr(1n, 14n),
    movMr32(11n, 32n, 1n),
    movRr(1n, 12n),
    subRr(1n, 0n),
    movMr32(11n, 48n, 1n),
    addRi(9n, 1n),
    jmp("Lr5vi_v"),
    label("Lr5vi_h_init"),
    xorRr(9n, 9n),
    movRr(3n, 7n),
    pxorXx(2n, 2n),
    label("Lr5vi_h"),
    cmpRi(9n, 4n),
    jcc("ae", "Lr5vi_sret"),
    movRr(11n, 9n),
    shlRi(11n, 4n),
    addRr(11n, 4n),
    movRm32(0n, 11n, 0n),
    movsxRr(32n, 0n, 0n),
    addRi(0n, 4n),
    movRm32(1n, 11n, 4n),
    movsxRr(32n, 1n, 1n),
    movRm32(2n, 11n, 8n),
    movsxRr(32n, 2n, 2n),
    movRm32(6n, 11n, 12n),
    movsxRr(32n, 6n, 6n),
    movRr(12n, 0n),
    addRr(12n, 2n),
    movRr(13n, 0n),
    subRr(13n, 2n),
    movRr(14n, 1n),
    movRi(11n, 35468n),
    imulRr(14n, 11n),
    sarRi(14n, 16n),
    movRr(2n, 6n),
    movRi(11n, 20091n),
    imulRr(2n, 11n),
    sarRi(2n, 16n),
    addRr(2n, 6n),
    subRr(14n, 2n),
    movRr(0n, 1n),
    imulRr(0n, 11n),
    sarRi(0n, 16n),
    addRr(0n, 1n),
    movRr(2n, 6n),
    movRi(11n, 35468n),
    imulRr(2n, 11n),
    sarRi(2n, 16n),
    addRr(0n, 2n),
    movRr(1n, 12n),
    addRr(1n, 0n),
    sarRi(1n, 3n),
    movMr32(4n, 0n, 1n),
    movRr(1n, 13n),
    addRr(1n, 14n),
    sarRi(1n, 3n),
    movMr32(4n, 4n, 1n),
    movRr(1n, 13n),
    subRr(1n, 14n),
    sarRi(1n, 3n),
    movMr32(4n, 8n, 1n),
    movRr(1n, 12n),
    subRr(1n, 0n),
    sarRi(1n, 3n),
    movMr32(4n, 12n, 1n),
    movdquXm(1n, 4n, 0n),
    movRm32(0n, 3n, 0n),
    movqXr(0n, 0n)
  );
  const a7 = xaAsm(
    xaR4xRaw(a6, [102n, 15n, 107n, 201n, 102n, 15n, 96n, 194n, 102n, 15n, 237n, 193n, 102n, 15n, 103n, 192n]),
    movqRx(0n, 0n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    addRi(9n, 1n),
    jmp("Lr5vi_h"),
    label("Lr5vi_sret"),
    addRi(4n, 64n),
    pop(14n),
    pop(13n),
    pop(12n),
    ret()
  );
  return a7;
}

/**
 * Emit `Lr5v_vp8_idct` (dispatched via rt_r5_vp8_lpf_hw bit16=1,bit17=1): batched 4x4 IDCT add.
 * Entry: r11 = mode(1..3) | (blk_arg << 3), rsi=dp(pl + pl_off), rdx=rp(mb_u8), rcx=stride.
 */
export function xaR5xVp8IdctOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5v_vp8_idct"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 128n),
    movMr(4n, 64n, 6n),
    movMr(4n, 72n, 2n),
    movRr(15n, 1n),
    movRi(0n, 134154239n),
    movqXr(12n, 0n),
    pshufdXxi(12n, 12n, 0n),
    movRi(0n, -134088703n),
    movqXr(13n, 0n),
    pshufdXxi(13n, 13n, 0n),
    movRi(0n, 1316703867n),
    movqXr(14n, 0n),
    pshufdXxi(14n, 14n, 0n),
    movRi(0n, -1970500980n),
    movqXr(15n, 0n),
    pshufdXxi(15n, 15n, 0n),
    movRr(0n, 11n),
    andRi(0n, 7n),
    movMr(4n, 80n, 0n),
    movRr(1n, 11n),
    shrRi(1n, 3n),
    movMr(4n, 88n, 1n),
    cmpRi(0n, 1n),
    jcc("ne", "Lr5vi_mbc"),
    xorRr(1n, 1n),
    movRi(2n, 16n),
    jmp("Lr5vi_go"),
    label("Lr5vi_mbc"),
    movRr(2n, 1n),
    addRi(2n, 4n),
    cmpRi(0n, 2n),
    jcc("e", "Lr5vi_go"),
    subRi(2n, 3n),
    label("Lr5vi_go"),
    movMr(4n, 96n, 1n),
    movMr(4n, 104n, 2n),
    label("Lr5vi_lp"),
    movRm(0n, 4n, 96n),
    movRm(1n, 4n, 104n),
    cmpRr(0n, 1n),
    jcc("ae", "Lr5vi_done"),
    movRm(2n, 4n, 72n),
    movRr(8n, 0n),
    addRr(8n, 2n),
    movzxRm8(8n, 8n, 80n),
    movRr(10n, 0n),
    shlRi(10n, 5n),
    addRr(10n, 2n),
    addRi(10n, 128n),
    cmpRi(8n, 0n),
    jcc("ne", "Lr5vi_run"),
    movzxRm16(6n, 10n, 0n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5vi_next"),
    label("Lr5vi_run"),
    movRm(7n, 4n, 64n),
    movRm(6n, 4n, 80n),
    cmpRi(6n, 3n),
    jcc("e", "Lr5vi_one"),
    cmpRi(6n, 2n),
    jcc("e", "Lr5vi_uv_off"),
    movRr(1n, 0n),
    shrRi(1n, 2n),
    shlRi(1n, 2n),
    imulRr(1n, 15n),
    addRr(7n, 1n),
    movRr(1n, 0n),
    andRi(1n, 3n),
    shlRi(1n, 2n),
    addRr(7n, 1n),
    jmp("Lr5vi_one"),
    label("Lr5vi_uv_off"),
    movRm(1n, 4n, 88n),
    subRr(0n, 1n),
    movRr(1n, 0n),
    shrRi(1n, 1n),
    shlRi(1n, 2n),
    imulRr(1n, 15n),
    addRr(7n, 1n),
    movRr(1n, 0n),
    andRi(1n, 1n),
    shlRi(1n, 2n),
    addRr(7n, 1n),
    label("Lr5vi_one"),
    call("Lr5vi_sub"),
    label("Lr5vi_next"),
    movRm(0n, 4n, 96n),
    addRi(0n, 1n),
    movMr(4n, 96n, 0n),
    jmp("Lr5vi_lp"),
    label("Lr5vi_done"),
    addRi(4n, 128n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    ret()
  );
  const a1 = xaR5vIdctOneOnto(a0);
  return a1;
}

/** Restore zero-load 3-cycle bsr normalization (faster than 5c indexed SIB load on Zen 4!). */
// local
function xaR5vNormB0(acc: unknown, _baseR: unknown): unknown {
  return xaAsm(
    xaR4xRaw(acc, [76n, 141n, 104n, 1n]),
    bsrRr(1n, 13n),
    xorRi(1n, 7n),
    shlRcl(13n),
    subRi(13n, 1n),
    shlRcl(12n),
    subRr(14n, 1n)
  );
}

// local
function xaR5vNormB1(acc: unknown, _baseR: unknown): unknown {
  return xaAsm(acc, bsrRr(1n, 13n), xorRi(1n, 7n), shlRcl(13n), subRi(13n, 1n), shlRcl(12n), subRr(14n, 1n));
}

/** Single-branch VP8 bit decode (bsr path for cold GE2/row-res): jumps to lbl-zero on bit=0, falls through on bit=1. */
// local
function xaR5vBitRm1J0(acc: unknown, lblZero: unknown, lblOne: unknown): unknown {
  return xaAsm(
    xaR4xRaw(xaAsm(
      acc,
      imulRr(0n, 13n),
      shrRi(0n, 8n),
      movRr(2n, 12n),
      shrRi(2n, 56n),
      cmpRr(2n, 0n),
      jcc("a", lblOne)
    ), [76n, 141n, 104n, 1n]),
    bsrRr(1n, 13n),
    xorRi(1n, 7n),
    shlRcl(13n),
    subRi(13n, 1n),
    shlRcl(12n),
    subRr(14n, 1n),
    jmp(lblZero),
    label(lblOne),
    subRr(13n, 0n),
    addRi(0n, 1n),
    shlRi(0n, 56n),
    subRr(12n, 0n),
    bsrRr(1n, 13n),
    xorRi(1n, 7n),
    shlRcl(13n),
    subRi(13n, 1n),
    shlRcl(12n),
    subRr(14n, 1n)
  );
}

/** Out-of-line bit=0 norm variant (SIB LUT base-r): jbe -> lbl-z, falls through on bit=1 with ZERO jmp! */
// local
function xaR5vBitJbe(acc: unknown, lblZ: unknown, baseR: unknown): unknown {
  return xaR5vNormB1(xaAsm(
    acc,
    imulRr(0n, 13n),
    shrRi(0n, 8n),
    movRr(2n, 12n),
    shrRi(2n, 56n),
    cmpRr(2n, 0n),
    jcc("be", lblZ),
    subRr(13n, 0n),
    addRi(0n, 1n),
    shlRi(0n, 56n),
    subRr(12n, 0n)
  ), baseR);
}

/** Out-of-line bit=1 norm variant (SIB LUT base-r): ja -> lbl-o, falls through on bit=0 with ZERO jmp! */
// local
function xaR5vBitJa(acc: unknown, lblO: unknown, baseR: unknown): unknown {
  return xaR5vNormB0(xaAsm(
    acc,
    imulRr(0n, 13n),
    shrRi(0n, 8n),
    movRr(2n, 12n),
    shrRi(2n, 56n),
    cmpRr(2n, 0n),
    jcc("a", lblO)
  ), baseR);
}

/** Branchless range-m1 VP8 bit decode returning bit (0/1) in rdx(2); sub sets CF directly (mov preserves CF!). */
// local
function xaR5vBoolValRm1(acc: unknown, _baseR: unknown): unknown {
  return xaAsm(
    xaR4xRaw(xaAsm(acc, imulRr(0n, 13n), shrRi(0n, 8n), movRr(6n, 13n), subRr(6n, 0n)), [76n, 141n, 104n, 1n]),
    movRr(0n, 13n),
    shlRi(0n, 56n),
    xorRr(2n, 2n),
    movRr(1n, 12n),
    subRr(1n, 0n),
    movRi(0n, 1n),
    cmovcc("ae", 13n, 6n),
    cmovcc("ae", 12n, 1n),
    cmovcc("ae", 2n, 0n),
    bsrRr(1n, 13n),
    xorRi(1n, 7n),
    shlRcl(13n),
    subRi(13n, 1n),
    shlRcl(12n),
    subRr(14n, 1n)
  );
}

/** Emit inline WHT4x4 from [rsp+128..159] -> [r5 + 128 + k*32] (16 Y DCs) for Lr5v_vp8_row_res. */
// local
function xaR5vRowWhtOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    xorRr(9n, 9n),
    label("Lr5vr_wv"),
    cmpRi(9n, 4n),
    jcc("ae", "Lr5vr_whi"),
    movRr(11n, 9n),
    shlRi(11n, 1n),
    addRr(11n, 4n),
    addRi(11n, 128n)
  );
  const a1 = xaAsm(xaR4xRaw(a0, [73n, 15n, 191n, 3n]), addRi(11n, 8n));
  const a2 = xaAsm(xaR4xRaw(a1, [73n, 15n, 191n, 11n]), addRi(11n, 8n));
  const a3 = xaAsm(xaR4xRaw(a2, [73n, 15n, 191n, 19n]), addRi(11n, 8n));
  return xaAsm(
    xaR4xRaw(a3, [73n, 15n, 191n, 51n]),
    movRr(7n, 0n),
    addRr(7n, 6n),
    subRr(0n, 6n),
    movRr(8n, 1n),
    addRr(8n, 2n),
    movRr(10n, 1n),
    subRr(10n, 2n),
    movRr(11n, 9n),
    shlRi(11n, 2n),
    addRr(11n, 4n),
    addRi(11n, 160n),
    movRr(1n, 7n),
    addRr(1n, 8n),
    movMr32(11n, 0n, 1n),
    movRr(1n, 0n),
    addRr(1n, 10n),
    movMr32(11n, 16n, 1n),
    movRr(1n, 7n),
    subRr(1n, 8n),
    movMr32(11n, 32n, 1n),
    movRr(1n, 0n),
    subRr(1n, 10n),
    movMr32(11n, 48n, 1n),
    addRi(9n, 1n),
    jmp("Lr5vr_wv"),
    label("Lr5vr_whi"),
    xorRr(9n, 9n),
    label("Lr5vr_wh"),
    cmpRi(9n, 4n),
    jcc("ae", "Lr5vr_ystart"),
    movRr(11n, 9n),
    shlRi(11n, 4n),
    addRr(11n, 4n),
    addRi(11n, 160n),
    movRm32(0n, 11n, 0n),
    movsxRr(32n, 0n, 0n),
    addRi(0n, 3n),
    movRm32(1n, 11n, 4n),
    movsxRr(32n, 1n, 1n),
    movRm32(2n, 11n, 8n),
    movsxRr(32n, 2n, 2n),
    movRm32(6n, 11n, 12n),
    movsxRr(32n, 6n, 6n),
    movRr(7n, 0n),
    addRr(7n, 6n),
    subRr(0n, 6n),
    movRr(8n, 1n),
    addRr(8n, 2n),
    movRr(10n, 1n),
    subRr(10n, 2n),
    movRr(11n, 9n),
    shlRi(11n, 7n),
    addRr(11n, 5n),
    addRi(11n, 128n),
    movRr(1n, 7n),
    addRr(1n, 8n),
    sarRi(1n, 3n),
    movMr16(11n, 0n, 1n),
    movRr(1n, 0n),
    addRr(1n, 10n),
    sarRi(1n, 3n),
    movMr16(11n, 32n, 1n),
    movRr(1n, 7n),
    subRr(1n, 8n),
    sarRi(1n, 3n),
    movMr16(11n, 64n, 1n),
    movRr(1n, 0n),
    subRr(1n, 10n),
    sarRi(1n, 3n),
    movMr16(11n, 96n, 1n),
    addRi(9n, 1n),
    jmp("Lr5vr_wh")
  );
}

export function xaR5xVp8RowResOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5v_vp8_row_res"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 832n),
    movMr(4n, 240n, 6n),
    movMr(4n, 0n, 2n),
    movRr(15n, 1n),
    movRr(0n, 11n),
    addRr(0n, 2n),
    subRi(0n, 4n),
    movMr(4n, 48n, 0n),
    movRm(3n, 6n, 0n),
    addRr(3n, 2n),
    movRm(12n, 6n, 8n),
    movRm(13n, 6n, 16n),
    subRi(13n, 1n),
    movRm(14n, 6n, 24n),
    cmpRi(14n, -7n),
    jcc("ge", "Lr5vr_shi"),
    xorRr(12n, 12n),
    jmp("Lr5vr_shd"),
    label("Lr5vr_shi"),
    movRi(1n, 56n),
    subRr(1n, 14n),
    shlRcl(12n),
    label("Lr5vr_shd"),
    movRm(0n, 6n, 32n),
    movMr(4n, 248n, 0n),
    shlRi(0n, 1n),
    addRi(0n, 71n),
    andRi(0n, -8n),
    addRr(0n, 6n),
    movMr(4n, 264n, 0n),
    xorRr(0n, 0n),
    movMr(4n, 256n, 0n),
    movMr(4n, 296n, 0n),
    label("Lr5vr_mloop"),
    movRm(0n, 4n, 256n),
    movRm(1n, 4n, 248n),
    cmpRr(0n, 1n),
    jcc("ae", "Lr5vr_allok"),
    movMr(4n, 8n, 3n),
    movMr(4n, 16n, 12n),
    movMr(4n, 24n, 13n),
    movMr(4n, 32n, 14n),
    movRm(6n, 4n, 296n),
    movMr(4n, 232n, 6n),
    movRr(6n, 0n),
    shlRi(6n, 2n),
    addRr(6n, 0n),
    shlRi(6n, 2n),
    addRr(6n, 15n),
    addRi(6n, 1456n),
    movMr(4n, 272n, 6n),
    movRr(5n, 0n),
    shlRi(5n, 3n),
    subRr(5n, 0n),
    shlRi(5n, 7n),
    movRm(7n, 4n, 264n),
    addRr(5n, 7n),
    movRr(7n, 0n),
    shlRi(7n, 1n),
    movRm(11n, 4n, 240n),
    addRr(7n, 11n),
    movzxRm16(7n, 7n, 64n),
    movMr(4n, 288n, 7n),
    movMr(4n, 224n, 7n),
    movzxRm8(0n, 6n, 2n),
    movMr(4n, 304n, 0n),
    movzxRm8(1n, 6n, 1n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5vr_noskip"),
    xorRr(2n, 2n),
    movMr8(5n, 0n, 2n),
    xorRr(2n, 2n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vr_skk"),
    movRi(2n, 256n),
    label("Lr5vr_skk"),
    andRr(7n, 2n),
    movRm(11n, 4n, 296n),
    andRr(11n, 2n),
    movMr(4n, 296n, 11n),
    movRm(0n, 4n, 256n),
    shlRi(0n, 1n),
    movRm(11n, 4n, 240n),
    addRr(0n, 11n),
    movMr16(0n, 64n, 7n),
    jmp("Lr5vr_mnext"),
    label("Lr5vr_noskip"),
    movzxRm8(0n, 6n, 0n),
    andRi(0n, 3n),
    movRr(1n, 0n),
    shlRi(1n, 1n),
    addRr(1n, 0n),
    shlRi(1n, 2n),
    addRr(1n, 15n),
    addRi(1n, 1408n),
    movMr(4n, 280n, 1n),
    pxorXx(0n, 0n),
    movdquMx(4n, 128n, 0n),
    movdquMx(4n, 144n, 0n),
    movdquMx(5n, 0n, 0n),
    movdquMx(5n, 80n, 0n),
    movdquMx(5n, 96n, 0n),
    xorRr(0n, 0n),
    movMr(4n, 312n, 0n),
    movRm(0n, 4n, 304n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5vr_ystart"),
    movRi(0n, 24n),
    movMr(4n, 56n, 0n),
    xorRr(8n, 8n),
    movMr(4n, 72n, 8n),
    movRr(10n, 15n),
    addRi(10n, 264n),
    movRr(0n, 4n),
    addRi(0n, 128n),
    movMr(4n, 80n, 0n),
    movRm(6n, 4n, 280n),
    movzxRm16(0n, 6n, 4n),
    movMr(4n, 88n, 0n),
    movzxRm16(0n, 6n, 6n),
    movMr(4n, 96n, 0n),
    movRm(9n, 4n, 288n),
    shrRi(9n, 8n),
    andRi(9n, 1n),
    movRm(1n, 4n, 296n),
    shrRi(1n, 8n),
    andRi(1n, 1n),
    addRr(9n, 1n),
    movRr(0n, 9n),
    shlRi(0n, 3n),
    addRr(0n, 9n),
    addRr(0n, 9n),
    addRr(9n, 0n),
    jmp("Lr5vr_dec_blk"),
    label("Lr5vr_blk_ret"),
    movRm(0n, 4n, 56n),
    cmpRi(0n, 24n),
    jcc("ne", "Lr5vr_fin_yuv"),
    xorRr(6n, 6n),
    cmpRi(8n, 0n),
    jcc("e", "Lr5vr_yza"),
    movRi(6n, 256n),
    label("Lr5vr_yza"),
    movRm(0n, 4n, 288n),
    andRi(0n, -257n),
    orRr(0n, 6n),
    movMr(4n, 288n, 0n),
    movRm(0n, 4n, 296n),
    andRi(0n, -257n),
    orRr(0n, 6n),
    movMr(4n, 296n, 0n),
    cmpRi(8n, 0n),
    jcc("e", "Lr5vr_ystart"),
    movRi(0n, 1n),
    movMr(4n, 312n, 0n)
  );
  const a4 = xaAsm(
    xaR5vRowWhtOnto(a0),
    label("Lr5vr_ystart"),
    movRm(6n, 4n, 280n),
    movRm(7n, 4n, 304n),
    movRi(1n, 1n),
    movRr(10n, 15n),
    cmpRi(7n, 0n),
    jcc("e", "Lr5vr_ysa"),
    xorRr(1n, 1n),
    addRi(10n, 792n),
    label("Lr5vr_ysa"),
    movMr(4n, 72n, 1n),
    movzxRm16(1n, 6n, 0n),
    movMr(4n, 88n, 1n),
    movzxRm16(1n, 6n, 2n),
    movMr(4n, 96n, 1n),
    xorRr(0n, 0n),
    movMr(4n, 56n, 0n),
    label("Lr5vr_blp"),
    movRm(0n, 4n, 56n),
    cmpRi(0n, 24n),
    jcc("ae", "Lr5vr_mbdone"),
    cmpRi(0n, 16n),
    jcc("ne", "Lr5vr_bctx"),
    movRm(6n, 4n, 280n),
    xorRr(1n, 1n),
    movMr(4n, 72n, 1n),
    movRr(10n, 15n),
    addRi(10n, 528n),
    movzxRm16(1n, 6n, 8n),
    movMr(4n, 88n, 1n),
    movzxRm16(1n, 6n, 10n),
    movMr(4n, 96n, 1n),
    label("Lr5vr_bctx"),
    movRr(6n, 0n),
    shlRi(6n, 5n),
    addRr(6n, 5n),
    addRi(6n, 128n),
    movMr(4n, 80n, 6n),
    movRr(6n, 0n),
    addRr(6n, 15n),
    movzxRm8(6n, 6n, 1344n),
    movRr(1n, 6n),
    andRi(1n, 15n),
    movRm(9n, 4n, 288n),
    shrRcl(9n),
    andRi(9n, 1n),
    movRr(1n, 6n),
    shrRi(1n, 4n),
    movRm(7n, 4n, 296n),
    shrRcl(7n),
    andRi(7n, 1n),
    addRr(9n, 7n),
    movRr(1n, 9n),
    shlRi(1n, 3n),
    addRr(1n, 9n),
    addRr(1n, 9n),
    addRr(9n, 1n),
    movRm(8n, 4n, 72n),
    jmp("Lr5vr_dec_blk"),
    label("Lr5vr_fin_yuv"),
    cmpRi(8n, 0n),
    jcc("ne", "Lr5vr_fynz"),
    cmpRi(9n, 0n),
    jcc("e", "Lr5vr_bnx"),
    label("Lr5vr_fynz"),
    movRr(6n, 0n),
    addRr(6n, 5n),
    movMr8(6n, 80n, 8n),
    movRm(7n, 4n, 72n),
    xorRr(11n, 11n),
    cmpRr(8n, 7n),
    jcc("le", "Lr5vr_fnz"),
    movRi(11n, 1n),
    label("Lr5vr_fnz"),
    cmpRi(11n, 0n),
    jcc("ne", "Lr5vr_updnt"),
    cmpRi(9n, 0n),
    jcc("e", "Lr5vr_chdc_chk"),
    label("Lr5vr_updnt"),
    movRr(6n, 0n),
    addRr(6n, 15n),
    movzxRm8(6n, 6n, 1344n),
    movRr(1n, 6n),
    andRi(1n, 15n),
    movRi(2n, 1n),
    shlRcl(2n),
    movRr(9n, 2n),
    xorRi(9n, -1n),
    movRm(1n, 4n, 288n),
    andRr(1n, 9n),
    cmpRi(11n, 0n),
    jcc("e", "Lr5vr_nta"),
    orRr(1n, 2n),
    label("Lr5vr_nta"),
    movMr(4n, 288n, 1n),
    movRr(1n, 6n),
    shrRi(1n, 4n),
    movRi(2n, 1n),
    shlRcl(2n),
    movRr(9n, 2n),
    xorRi(9n, -1n),
    movRm(1n, 4n, 296n),
    andRr(1n, 9n),
    cmpRi(11n, 0n),
    jcc("e", "Lr5vr_nla"),
    orRr(1n, 2n),
    label("Lr5vr_nla"),
    movMr(4n, 296n, 1n),
    label("Lr5vr_chdc_chk"),
    cmpRi(8n, 1n),
    jcc("g", "Lr5vr_shz"),
    cmpRi(7n, 1n),
    jcc("e", "Lr5vr_chdc"),
    cmpRi(8n, 1n),
    jcc("ne", "Lr5vr_bnx"),
    label("Lr5vr_chdc"),
    movRm(11n, 4n, 80n),
    cmpRi(7n, 1n),
    jcc("ne", "Lr5vr_chdcr"),
    movRm(2n, 4n, 312n),
    cmpRi(2n, 0n),
    jcc("ne", "Lr5vr_chdcr"),
    xorRr(2n, 2n),
    movMr16(11n, 0n, 2n),
    jmp("Lr5vr_bnx"),
    label("Lr5vr_chdcr")
  );
  const a5 = xaAsm(
    xaR4xRaw(a4, [73n, 15n, 191n, 19n]),
    cmpRi(2n, 0n),
    jcc("e", "Lr5vr_bnx"),
    label("Lr5vr_shz"),
    movRi(2n, 1n),
    movMr8(5n, 0n, 2n),
    label("Lr5vr_bnx"),
    addRi(0n, 1n),
    movMr(4n, 56n, 0n),
    jmp("Lr5vr_blp"),
    label("Lr5vr_mbdone"),
    movRm(0n, 4n, 256n),
    shlRi(0n, 1n),
    movRm(11n, 4n, 240n),
    addRr(0n, 11n),
    movRm(7n, 4n, 288n),
    movMr16(0n, 64n, 7n),
    label("Lr5vr_mnext"),
    movRm(0n, 4n, 256n),
    addRi(0n, 1n),
    movMr(4n, 256n, 0n),
    jmp("Lr5vr_mloop")
  );
  const a6 = xaR5vDecBlkParam(a5, "Lr5vr_", null);
  const a7 = xaAsm(
    a6,
    label("Lr5vr_eof"),
    movRm(3n, 4n, 8n),
    movRm(12n, 4n, 16n),
    movRm(13n, 4n, 24n),
    movRm(14n, 4n, 32n),
    movRm(0n, 4n, 232n),
    movMr(4n, 296n, 0n),
    movRi(7n, 2n),
    jmp("Lr5vr_fin"),
    label("Lr5vr_allok"),
    movRi(7n, 1n),
    label("Lr5vr_fin"),
    cmpRi(14n, 52n),
    jcc("le", "Lr5vr_fok"),
    movRm(2n, 4n, 0n),
    cmpRr(3n, 2n),
    jcc("be", "Lr5vr_fok"),
    subRi(14n, 8n),
    subRi(3n, 1n),
    label("Lr5vr_fok"),
    cmpRi(14n, -7n),
    jcc("ge", "Lr5vr_sho"),
    xorRr(12n, 12n),
    jmp("Lr5vr_shod"),
    label("Lr5vr_sho"),
    movRi(1n, 56n),
    subRr(1n, 14n),
    shrRcl(12n),
    label("Lr5vr_shod"),
    movRm(5n, 4n, 240n),
    movRm(2n, 4n, 0n),
    subRr(3n, 2n),
    addRi(13n, 1n),
    movMr(5n, 0n, 3n),
    movMr(5n, 8n, 12n),
    movMr(5n, 16n, 13n),
    movMr(5n, 24n, 14n),
    movRm(0n, 4n, 256n),
    movMr(5n, 40n, 0n),
    movRm(0n, 4n, 296n),
    movMr(5n, 48n, 0n),
    movMr(5n, 56n, 7n),
    addRi(4n, 832n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    ret()
  );
  return a7;
}

/**
 * Emit `Lr5j_prog_dc` (flt 15 bpp=9, invoked via flt 19 mode 3):
 * Progressive 4:2:0 interleaved DC First (Ah==0) and DC Refine (Ah>0) across all mrows*mc MCUs in ONE call!
 * Entry: r11=0, rsi=dp(dc_buf), rdx=rp(data), rcx=pp(dc_htab: [t0_f(4096)|t1_f(4096)|t0_s(512)|t1_s(512)]), r8=st_off.
 * State at [dp+st_off]: +0=pos, +8=ah, +16=al, +24=mc|(mrows<<16)|(bw0<<32)|(bw1<<48), +32=off1, +40=off2, +48=tds, +56=send/status.
 */
export function xaR5xJpegProgDcOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5j_prog_dc"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 160n),
    movMr(4n, 0n, 6n),
    movMr(4n, 8n, 2n),
    movRr(15n, 1n),
    addRr(8n, 6n),
    movMr(4n, 16n, 8n),
    movRm(3n, 8n, 0n),
    addRr(3n, 2n),
    movRm(0n, 8n, 8n),
    movMr(4n, 32n, 0n),
    movRm(0n, 8n, 16n),
    movMr(4n, 24n, 0n),
    movRm(0n, 8n, 24n),
    movRr(1n, 0n),
    andRi(1n, 65535n),
    movMr(4n, 48n, 1n),
    movRr(1n, 0n),
    shrRi(1n, 16n),
    andRi(1n, 65535n),
    movMr(4n, 56n, 1n),
    movRr(1n, 0n),
    shrRi(1n, 32n),
    andRi(1n, 65535n),
    movMr(4n, 64n, 1n),
    shrRi(0n, 48n),
    andRi(0n, 65535n),
    movMr(4n, 72n, 0n),
    movRm(0n, 8n, 32n),
    movMr(4n, 80n, 0n),
    movRm(0n, 8n, 40n),
    movMr(4n, 88n, 0n),
    movRm(0n, 8n, 48n),
    movRr(1n, 0n),
    andRi(1n, 1n),
    movMr(4n, 96n, 1n),
    movRr(1n, 0n),
    shrRi(1n, 8n),
    andRi(1n, 1n),
    movMr(4n, 104n, 1n),
    shrRi(0n, 16n),
    andRi(0n, 1n),
    movMr(4n, 112n, 0n),
    movRm(0n, 8n, 56n),
    addRr(0n, 2n),
    movMr(4n, 40n, 0n),
    movRr(5n, 0n),
    subRi(5n, 4n),
    xorRr(12n, 12n),
    xorRr(13n, 13n),
    movMr(4n, 120n, 12n),
    movMr(4n, 136n, 12n),
    movMr(4n, 144n, 12n),
    movMr(4n, 152n, 12n),
    label("Lr5jpd_mylp"),
    movRm(0n, 4n, 120n),
    movRm(1n, 4n, 56n),
    cmpRr(0n, 1n),
    jcc("ae", "Lr5jpd_ok"),
    xorRr(0n, 0n),
    movMr(4n, 128n, 0n),
    label("Lr5jpd_mxlp"),
    movRm(0n, 4n, 128n),
    movRm(1n, 4n, 48n),
    cmpRr(0n, 1n),
    jcc("ae", "Lr5jpd_mynx"),
    movRm(0n, 4n, 32n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5jpd_ref"),
    xorRr(14n, 14n),
    label("Lr5jpd_blp"),
    cmpRi(14n, 6n),
    jcc("ae", "Lr5jpd_mxnx")
  );
  const a1 = xaR5pAcRefill(a0, "Lr5jpd_rok", "Lr5jpd_rsl", "Lr5jpd_rlp", "Lr5jpd_rff", "Lr5jpd_rdn");
  const a2 = xaAsm(
    a1,
    xorRr(7n, 7n),
    cmpRi(14n, 4n),
    jcc("b", "Lr5jpd_c0"),
    movRr(7n, 14n),
    subRi(7n, 3n),
    label("Lr5jpd_c0"),
    movRr(11n, 7n),
    shlRi(11n, 3n),
    addRr(11n, 4n),
    movRm(6n, 11n, 96n),
    movRr(10n, 6n),
    shlRi(10n, 12n),
    addRr(10n, 15n),
    movRr(9n, 6n),
    shlRi(9n, 9n),
    addRi(9n, 8192n),
    cmpRi(13n, 10n),
    jcc("b", "Lr5jpd_sl"),
    movRr(1n, 13n),
    subRi(1n, 10n),
    movRr(0n, 12n),
    shrRcl(0n),
    andRi(0n, 1023n),
    shlRi(0n, 2n),
    addRr(0n, 10n),
    movRm32(0n, 0n, 0n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5jpd_sl"),
    movRr(1n, 0n),
    andRi(1n, 31n),
    cmpRr(1n, 13n),
    jcc("a", "Lr5jpd_rb"),
    movRr(6n, 0n),
    andRi(6n, 32n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5jpd_unf"),
    subRr(13n, 1n),
    shrRi(0n, 10n),
    subRi(0n, 2048n),
    jmp("Lr5jpd_have"),
    label("Lr5jpd_sl"),
    movRi(8n, 1n),
    label("Lr5jpd_sllp"),
    cmpRi(8n, 16n),
    jcc("a", "Lr5jpd_rb"),
    cmpRr(8n, 13n),
    jcc("a", "Lr5jpd_rb"),
    movRr(1n, 13n),
    subRr(1n, 8n),
    movRr(0n, 12n),
    shrRcl(0n),
    movRr(1n, 8n),
    movRi(11n, 1n),
    shlRcl(11n),
    subRi(11n, 1n),
    andRr(0n, 11n),
    movRr(11n, 8n),
    subRi(11n, 1n),
    shlRi(11n, 2n),
    addRr(11n, 9n),
    addRr(11n, 15n),
    movRm32(6n, 11n, 0n),
    movsxRr(32n, 6n, 6n),
    cmpRr(0n, 6n),
    jcc("ge", "Lr5jpd_slnx"),
    movRm32(2n, 11n, 64n),
    movsxRr(32n, 2n, 2n),
    addRr(0n, 2n),
    cmpRi(0n, 0n),
    jcc("l", "Lr5jpd_rb"),
    cmpRi(0n, 255n),
    jcc("a", "Lr5jpd_rb"),
    subRr(13n, 8n),
    addRr(0n, 15n),
    addRr(0n, 9n),
    movzxRm8(0n, 0n, 128n),
    jmp("Lr5jpd_sym"),
    label("Lr5jpd_slnx"),
    addRi(8n, 1n),
    jmp("Lr5jpd_sllp"),
    label("Lr5jpd_unf"),
    subRr(13n, 1n),
    shrRi(0n, 6n),
    label("Lr5jpd_sym"),
    cmpRi(0n, 11n),
    jcc("a", "Lr5jpd_rb"),
    cmpRi(0n, 0n),
    jcc("e", "Lr5jpd_have"),
    movRr(9n, 0n)
  );
  const a3 = xaR5pAcRefill(a2, "Lr5jpd_raok", "Lr5jpd_rasl", "Lr5jpd_ralp", "Lr5jpd_raff", "Lr5jpd_radn");
  const a4 = xaAsm(
    a3,
    cmpRr(9n, 13n),
    jcc("a", "Lr5jpd_rb"),
    subRr(13n, 9n),
    movRr(1n, 13n),
    movRr(0n, 12n),
    shrRcl(0n),
    movRr(1n, 9n),
    movRi(11n, 1n),
    shlRcl(11n),
    subRi(11n, 1n),
    andRr(0n, 11n),
    movRr(1n, 9n),
    subRi(1n, 1n),
    movRi(6n, 1n),
    shlRcl(6n),
    movRr(2n, 0n),
    subRr(2n, 11n),
    cmpRr(0n, 6n),
    cmovcc("b", 0n, 2n),
    label("Lr5jpd_have"),
    movRr(11n, 7n),
    shlRi(11n, 3n),
    addRr(11n, 4n),
    movRm(2n, 11n, 136n),
    addRr(0n, 2n),
    movMr(11n, 136n, 0n),
    movRm(1n, 4n, 24n),
    shlRcl(0n),
    movRm(6n, 4n, 120n),
    movRm(2n, 4n, 128n),
    cmpRi(14n, 4n),
    jcc("ae", "Lr5jpd_stuv"),
    shlRi(6n, 1n),
    cmpRi(14n, 2n),
    jcc("b", "Lr5jpd_sty0"),
    addRi(6n, 1n),
    label("Lr5jpd_sty0"),
    shlRi(2n, 1n),
    movRr(1n, 14n),
    andRi(1n, 1n),
    addRr(2n, 1n),
    movRm(11n, 4n, 64n),
    imulRr(6n, 11n),
    addRr(6n, 2n),
    shlRi(6n, 1n),
    movRm(11n, 4n, 0n),
    addRr(6n, 11n),
    movMr16(6n, 0n, 0n),
    jmp("Lr5jpd_bnx"),
    label("Lr5jpd_stuv"),
    movRm(11n, 4n, 72n),
    imulRr(6n, 11n),
    addRr(6n, 2n),
    shlRi(6n, 1n),
    movRm(11n, 4n, 80n),
    cmpRi(14n, 4n),
    jcc("e", "Lr5jpd_stcb"),
    movRm(11n, 4n, 88n),
    label("Lr5jpd_stcb"),
    addRr(6n, 11n),
    movRm(11n, 4n, 0n),
    addRr(6n, 11n),
    movMr16(6n, 0n, 0n),
    label("Lr5jpd_bnx"),
    addRi(14n, 1n),
    jmp("Lr5jpd_blp"),
    label("Lr5jpd_ref")
  );
  const a5 = xaR5pAcRefill(a4, "Lr5jpd_rfok", "Lr5jpd_rfsl", "Lr5jpd_rflp", "Lr5jpd_rfff", "Lr5jpd_rfdn");
  const a6 = xaAsm(
    a5,
    cmpRi(13n, 6n),
    jcc("b", "Lr5jpd_rb"),
    subRi(13n, 6n),
    movRr(1n, 13n),
    movRr(8n, 12n),
    shrRcl(8n),
    movRm(1n, 4n, 24n),
    movRi(9n, 1n),
    shlRcl(9n),
    movRm(6n, 4n, 120n),
    shlRi(6n, 1n),
    movRm(11n, 4n, 64n),
    imulRr(6n, 11n),
    movRm(2n, 4n, 128n),
    shlRi(2n, 1n),
    addRr(6n, 2n),
    shlRi(6n, 1n),
    movRm(10n, 4n, 0n),
    addRr(6n, 10n),
    shlRi(11n, 1n),
    xorRr(0n, 0n),
    movRr(2n, 8n),
    andRi(2n, 32n),
    cmpRi(2n, 0n),
    cmovcc("ne", 0n, 9n),
    movMr16(6n, 0n, 0n),
    xorRr(0n, 0n),
    movRr(2n, 8n),
    andRi(2n, 16n),
    cmpRi(2n, 0n),
    cmovcc("ne", 0n, 9n),
    movMr16(6n, 2n, 0n),
    addRr(6n, 11n),
    xorRr(0n, 0n),
    movRr(2n, 8n),
    andRi(2n, 8n),
    cmpRi(2n, 0n),
    cmovcc("ne", 0n, 9n),
    movMr16(6n, 0n, 0n),
    xorRr(0n, 0n),
    movRr(2n, 8n),
    andRi(2n, 4n),
    cmpRi(2n, 0n),
    cmovcc("ne", 0n, 9n),
    movMr16(6n, 2n, 0n),
    movRm(6n, 4n, 120n),
    movRm(11n, 4n, 72n),
    imulRr(6n, 11n),
    movRm(2n, 4n, 128n),
    addRr(6n, 2n),
    shlRi(6n, 1n),
    movRm(7n, 4n, 80n),
    addRr(7n, 6n),
    addRr(7n, 10n),
    xorRr(0n, 0n),
    movRr(2n, 8n),
    andRi(2n, 2n),
    cmpRi(2n, 0n),
    cmovcc("ne", 0n, 9n),
    movMr16(7n, 0n, 0n),
    movRm(7n, 4n, 88n),
    addRr(7n, 6n),
    addRr(7n, 10n),
    xorRr(0n, 0n),
    movRr(2n, 8n),
    andRi(2n, 1n),
    cmpRi(2n, 0n),
    cmovcc("ne", 0n, 9n),
    movMr16(7n, 0n, 0n),
    label("Lr5jpd_mxnx"),
    movRm(0n, 4n, 128n),
    addRi(0n, 1n),
    movMr(4n, 128n, 0n),
    jmp("Lr5jpd_mxlp"),
    label("Lr5jpd_mynx"),
    movRm(0n, 4n, 120n),
    addRi(0n, 1n),
    movMr(4n, 120n, 0n),
    jmp("Lr5jpd_mylp"),
    label("Lr5jpd_rb"),
    movRi(7n, 2n),
    jmp("Lr5jpd_fin"),
    label("Lr5jpd_ok"),
    movRi(7n, 1n),
    label("Lr5jpd_fin"),
    movRm(8n, 4n, 16n),
    movRm(2n, 4n, 8n),
    subRr(3n, 2n),
    movRr(0n, 13n),
    shrRi(0n, 3n),
    subRr(3n, 0n),
    movMr(8n, 0n, 3n),
    movMr(8n, 56n, 7n),
    addRi(4n, 160n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    jmp(29n)
  );
  return a6;
}

/** Callable SSE2 sz x sz (16x16 or 8x8) VP8 intra predictor `Lr5v_pred_sq` (0=DC, 1=TM, 2=V, 3=H, exact RFC 6386!). */
// local
function xaR5vPredSqOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5v_pred_sq"),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5ps_nv"),
    movRr(1n, 8n),
    orRr(1n, 10n),
    cmpRi(1n, 0n),
    jcc("ne", "Lr5ps_dcs"),
    movRi(0n, 128n),
    jmp("Lr5ps_fill"),
    label("Lr5ps_dcs"),
    xorRr(0n, 0n),
    cmpRi(8n, 0n),
    jcc("e", "Lr5ps_dcl"),
    movRr(2n, 7n),
    subRr(2n, 15n),
    pxorXx(0n, 0n),
    cmpRi(9n, 16n),
    jcc("ne", "Lr5ps_dct8"),
    movdquXm(1n, 2n, 0n)
  );
  const a0s = xaAsm(xaR4xRaw(a0, [102n, 15n, 246n, 200n]), pshufdXxi(2n, 1n, 78n));
  const a0s2 = xaAsm(
    xaR4xRaw(a0s, [102n, 15n, 212n, 202n]),
    movqRx(0n, 1n),
    jmp("Lr5ps_dcl"),
    label("Lr5ps_dct8"),
    movRm(6n, 2n, 0n),
    movqXr(1n, 6n)
  );
  const a0s3 = xaAsm(
    xaR4xRaw(a0s2, [102n, 15n, 246n, 200n]),
    movqRx(0n, 1n),
    label("Lr5ps_dcl"),
    cmpRi(10n, 0n),
    jcc("e", "Lr5ps_dcd"),
    movRr(2n, 7n),
    subRi(2n, 1n),
    xorRr(1n, 1n),
    label("Lr5ps_dclp"),
    cmpRr(1n, 9n),
    jcc("ae", "Lr5ps_dcd"),
    movzxRm8(6n, 2n, 0n),
    addRr(0n, 6n),
    addRr(2n, 15n),
    addRi(1n, 1n),
    jmp("Lr5ps_dclp"),
    label("Lr5ps_dcd"),
    movRr(1n, 8n),
    andRr(1n, 10n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5ps_dco"),
    addRr(0n, 9n),
    movRi(1n, 4n),
    cmpRi(9n, 16n),
    jcc("ne", "Lr5ps_dcsh"),
    movRi(1n, 5n),
    jmp("Lr5ps_dcsh"),
    label("Lr5ps_dco"),
    movRr(6n, 9n),
    shrRi(6n, 1n),
    addRr(0n, 6n),
    movRi(1n, 3n),
    cmpRi(9n, 16n),
    jcc("ne", "Lr5ps_dcsh"),
    movRi(1n, 4n),
    label("Lr5ps_dcsh"),
    shrRcl(0n),
    label("Lr5ps_fill"),
    andRi(0n, 255n),
    movRi(1n, 72340172838076673n),
    imulRr(0n, 1n),
    movqXr(0n, 0n),
    pshufdXxi(0n, 0n, 68n),
    movRr(2n, 7n),
    movRr(1n, 9n),
    cmpRi(9n, 16n),
    jcc("ne", "Lr5ps_fe"),
    label("Lr5ps_fs"),
    movdquMx(2n, 0n, 0n),
    addRr(2n, 15n),
    subRi(1n, 1n),
    jcc("ne", "Lr5ps_fs"),
    ret(),
    label("Lr5ps_fe"),
    movMr(2n, 0n, 0n),
    addRr(2n, 15n),
    subRi(1n, 1n),
    jcc("ne", "Lr5ps_fe"),
    ret(),
    label("Lr5ps_nv"),
    cmpRi(0n, 2n),
    jcc("ne", "Lr5ps_nh"),
    cmpRi(8n, 0n),
    jcc("ne", "Lr5ps_vt"),
    movRi(0n, 127n),
    jmp("Lr5ps_fill"),
    label("Lr5ps_vt"),
    movRr(2n, 7n),
    subRr(2n, 15n),
    movRr(3n, 7n),
    movRr(1n, 9n),
    cmpRi(9n, 16n),
    jcc("ne", "Lr5ps_ve"),
    movdquXm(0n, 2n, 0n),
    label("Lr5ps_vs"),
    movdquMx(3n, 0n, 0n),
    addRr(3n, 15n),
    subRi(1n, 1n),
    jcc("ne", "Lr5ps_vs"),
    ret(),
    label("Lr5ps_ve"),
    movRm(0n, 2n, 0n),
    label("Lr5ps_vel"),
    movMr(3n, 0n, 0n),
    addRr(3n, 15n),
    subRi(1n, 1n),
    jcc("ne", "Lr5ps_vel"),
    ret(),
    label("Lr5ps_nh"),
    cmpRi(0n, 3n),
    jcc("ne", "Lr5ps_tm"),
    cmpRi(10n, 0n),
    jcc("ne", "Lr5ps_hl"),
    movRi(0n, 129n),
    jmp("Lr5ps_fill"),
    label("Lr5ps_hl"),
    movRr(3n, 7n),
    movRr(1n, 9n),
    movRi(6n, 72340172838076673n),
    label("Lr5ps_hlp"),
    movzxRm8(0n, 3n, -1n),
    imulRr(0n, 6n),
    movMr(3n, 0n, 0n),
    cmpRi(9n, 16n),
    jcc("ne", "Lr5ps_hen"),
    movMr(3n, 8n, 0n),
    label("Lr5ps_hen"),
    addRr(3n, 15n),
    subRi(1n, 1n),
    jcc("ne", "Lr5ps_hlp"),
    ret(),
    label("Lr5ps_tm"),
    movRi(11n, 127n),
    cmpRi(8n, 0n),
    jcc("e", "Lr5ps_tlt"),
    movRi(11n, 129n),
    cmpRi(10n, 0n),
    jcc("e", "Lr5ps_tlt"),
    movRr(2n, 7n),
    subRr(2n, 15n),
    movzxRm8(11n, 2n, -1n),
    label("Lr5ps_tlt"),
    pxorXx(4n, 4n),
    cmpRi(8n, 0n),
    jcc("ne", "Lr5ps_tmt"),
    movRi(0n, 8323199n),
    movqXr(1n, 0n),
    pshufdXxi(1n, 1n, 0n),
    movdqaXx(2n, 1n),
    jmp("Lr5ps_tml"),
    label("Lr5ps_tmt"),
    movRr(2n, 7n),
    subRr(2n, 15n),
    movdquXm(1n, 2n, 0n),
    movdqaXx(2n, 1n)
  );
  const a1 = xaAsm(
    xaR4xRaw(a0s3, [102n, 15n, 96n, 204n, 102n, 15n, 104n, 212n]),
    label("Lr5ps_tml"),
    movRr(3n, 7n),
    movRr(1n, 9n),
    label("Lr5ps_tmlp"),
    movRi(0n, 129n),
    cmpRi(10n, 0n),
    jcc("e", "Lr5ps_tmlv"),
    movzxRm8(0n, 3n, -1n),
    label("Lr5ps_tmlv"),
    subRr(0n, 11n),
    movqXr(3n, 0n)
  );
  const a2 = xaAsm(
    xaR4xRaw(xaAsm(xaR4xRaw(a1, [242n, 15n, 112n, 219n, 0n, 102n, 15n, 108n, 219n]), movdqaXx(0n, 1n)), [102n, 15n, 237n, 195n]),
    cmpRi(9n, 16n),
    jcc("e", "Lr5ps_tms")
  );
  const a3 = xaAsm(
    xaR4xRaw(a2, [102n, 15n, 103n, 192n]),
    movqRx(0n, 0n),
    movMr(3n, 0n, 0n),
    jmp("Lr5ps_tmnx"),
    label("Lr5ps_tms"),
    movdqaXx(4n, 2n)
  );
  const a4 = xaAsm(
    xaR4xRaw(a3, [102n, 15n, 237n, 227n, 102n, 15n, 103n, 196n]),
    movdquMx(3n, 0n, 0n),
    label("Lr5ps_tmnx"),
    addRr(3n, 15n),
    subRi(1n, 1n),
    jcc("ne", "Lr5ps_tmlp"),
    ret()
  );
  return a4;
}

/** Frameless direct-branch fast paths for 4x4 modes 0 (DC), 1 (TM), 2 (VE), and 3..9 (0-branch pshufb). */
// local
function xaR5vPred4x4Fast(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5v_pred_four"),
    movRr(2n, 7n),
    subRr(2n, 15n),
    cmpRi(0n, 2n),
    jcc("ae", "Lr5pf_ge2"),
    movRr(6n, 8n),
    andRi(6n, 3n),
    cmpRi(6n, 3n),
    jcc("ne", "Lr5pf_gslow"),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5pf_ftm"),
    movzxRm8(0n, 2n, 0n),
    movzxRm8(1n, 2n, 1n),
    addRr(0n, 1n),
    movzxRm8(1n, 2n, 2n),
    addRr(0n, 1n),
    movzxRm8(1n, 2n, 3n),
    addRr(0n, 1n),
    movRr(3n, 7n),
    movzxRm8(1n, 3n, -1n),
    addRr(0n, 1n),
    addRr(3n, 15n),
    movzxRm8(1n, 3n, -1n),
    addRr(0n, 1n),
    addRr(3n, 15n),
    movzxRm8(1n, 3n, -1n),
    addRr(0n, 1n),
    addRr(3n, 15n),
    movzxRm8(1n, 3n, -1n),
    addRr(0n, 1n),
    addRi(0n, 4n),
    shrRi(0n, 3n),
    movRi(1n, 16843009n),
    imulRr(0n, 1n),
    movRr(3n, 7n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 0n),
    ret(),
    label("Lr5pf_ftm"),
    pxorXx(4n, 4n),
    movRm32(0n, 2n, 0n),
    movqXr(1n, 0n)
  );
  const a0t = xaAsm(
    xaR4xRaw(a0, [102n, 15n, 96n, 204n]),
    movzxRm8(0n, 2n, -1n),
    movqXr(2n, 0n),
    movRr(3n, 7n),
    movzxRm8(0n, 3n, -1n),
    addRr(3n, 15n),
    movzxRm8(1n, 3n, -1n),
    shlRi(1n, 16n),
    orRr(0n, 1n),
    movqXr(0n, 0n),
    addRr(3n, 15n),
    movzxRm8(6n, 3n, -1n),
    addRr(3n, 15n),
    movzxRm8(1n, 3n, -1n),
    shlRi(1n, 16n),
    orRr(6n, 1n),
    movqXr(3n, 6n)
  );
  return xaAsm(
    xaR4xRaw(a0t, [
      242n,
      15n,
      112n,
      210n,
      0n,
      102n,
      15n,
      108n,
      210n,
      102n,
      15n,
      108n,
      201n,
      102n,
      15n,
      249n,
      202n,
      102n,
      15n,
      97n,
      192n,
      102n,
      15n,
      98n,
      192n,
      102n,
      15n,
      97n,
      219n,
      102n,
      15n,
      98n,
      219n,
      102n,
      15n,
      237n,
      193n,
      102n,
      15n,
      237n,
      217n,
      102n,
      15n,
      103n,
      195n
    ]),
    movqRx(0n, 0n),
    pshufdXxi(0n, 0n, 78n),
    movqRx(2n, 0n),
    movRr(3n, 7n),
    movMr32(3n, 0n, 0n),
    shrRi(0n, 32n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 2n),
    shrRi(2n, 32n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 2n),
    ret()
  );
}

/**
 * Callable exact RFC 6386 4x4 VP8 intra predictor `Lr5v_pred_four` (ALL 10 modes 0..9!).
 * Zero-STLF register border build (r10=lo8 [L3,L3,L2,L1,L0,A,T0,T1], r11=hi8 [T2,T3,R0..R3,R3,0]) -> direct movq+punpcklqdq!
 */
// local
function xaR5vPred4x4Onto(acc: unknown): unknown {
  const a0v = xaAsm(
    xaR5vPred4x4Fast(acc),
    label("Lr5pf_ge2"),
    movRr(6n, 8n),
    andRi(6n, 7n),
    cmpRi(6n, 7n),
    jcc("ne", "Lr5pf_gslow"),
    cmpRi(0n, 2n),
    jcc("ne", "Lr5pf_g39"),
    leaRip(1n, "Lr5v_lpf_consts")
  );
  const a0ve = xaAsm(
    xaR4xRaw(xaAsm(
      xaR4xRaw(xaAsm(
        xaR4xRaw(a0v, [243n, 15n, 126n, 66n, 255n]),
        movdqaXx(1n, 0n),
        movdqaXx(2n, 0n),
        movdquXm(4n, 1n, 96n)
      ), [102n, 15n, 115n, 217n, 1n, 102n, 15n, 115n, 218n, 2n]),
      movdqaXx(5n, 0n)
    ), [
      102n,
      15n,
      239n,
      234n,
      102n,
      15n,
      219n,
      236n,
      102n,
      15n,
      224n,
      194n,
      102n,
      15n,
      248n,
      197n,
      102n,
      15n,
      224n,
      193n,
      102n,
      15n,
      126n,
      192n
    ]),
    movRr(3n, 7n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 0n),
    ret(),
    label("Lr5pf_g39"),
    movRr(3n, 7n),
    movzxRm8(10n, 3n, -1n),
    shlRi(10n, 8n),
    addRr(3n, 15n),
    movzxRm8(1n, 3n, -1n),
    orRr(10n, 1n),
    shlRi(10n, 8n),
    addRr(3n, 15n),
    movzxRm8(1n, 3n, -1n),
    orRr(10n, 1n),
    shlRi(10n, 8n),
    addRr(3n, 15n),
    movzxRm8(1n, 3n, -1n),
    orRr(10n, 1n),
    shlRi(10n, 8n),
    orRr(10n, 1n),
    movRm(1n, 2n, -1n),
    movRr(6n, 1n),
    shlRi(6n, 40n),
    orRr(10n, 6n),
    movRr(11n, 1n),
    shrRi(11n, 24n),
    movzxRm8(1n, 2n, 7n),
    movRr(6n, 1n),
    shlRi(6n, 40n),
    orRr(11n, 6n),
    shlRi(1n, 48n),
    orRr(11n, 1n),
    jmp("Lr5pf_avgs"),
    label("Lr5pf_gslow"),
    movRi(10n, 129n),
    movRr(1n, 10n),
    shlRi(1n, 8n),
    orRr(10n, 1n),
    movRr(1n, 10n),
    shlRi(1n, 16n),
    orRr(10n, 1n),
    shlRi(10n, 8n),
    orRi(10n, 129n),
    movRr(6n, 8n),
    andRi(6n, 2n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5pf_la"),
    movRr(3n, 7n),
    movzxRm8(10n, 3n, -1n),
    shlRi(10n, 8n),
    addRr(3n, 15n),
    movzxRm8(1n, 3n, -1n),
    orRr(10n, 1n),
    shlRi(10n, 8n),
    addRr(3n, 15n),
    movzxRm8(1n, 3n, -1n),
    orRr(10n, 1n),
    shlRi(10n, 8n),
    addRr(3n, 15n),
    movzxRm8(1n, 3n, -1n),
    orRr(10n, 1n),
    shlRi(10n, 8n),
    orRr(10n, 1n),
    label("Lr5pf_la"),
    movRi(1n, 127n),
    movRr(6n, 8n),
    andRi(6n, 3n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5pf_xa"),
    cmpRi(6n, 2n),
    jcc("e", "Lr5pf_xa"),
    movRi(1n, 129n),
    cmpRi(6n, 3n),
    jcc("ne", "Lr5pf_xa"),
    movzxRm8(1n, 2n, -1n),
    label("Lr5pf_xa"),
    shlRi(1n, 40n),
    orRr(10n, 1n),
    movRi(1n, 2139062143n),
    movRr(6n, 8n),
    andRi(6n, 1n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5pf_ta"),
    movRm32(1n, 2n, 0n),
    label("Lr5pf_ta"),
    movRr(11n, 1n),
    shrRi(11n, 16n),
    shlRi(1n, 48n),
    orRr(10n, 1n),
    movRi(1n, 2139062143n),
    movRr(6n, 8n),
    andRi(6n, 4n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5pf_arb"),
    movRr(6n, 8n),
    andRi(6n, 1n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5pf_ard"),
    movRm32(1n, 2n, 4n),
    jmp("Lr5pf_ard"),
    label("Lr5pf_arb"),
    movRr(6n, 8n),
    andRi(6n, 8n),
    cmpRi(6n, 0n),
    jcc("e", "Lr5pf_ard"),
    movRr(3n, 8n),
    shrRi(3n, 5n),
    shlRi(3n, 2n),
    imulRr(3n, 15n),
    movRr(6n, 2n),
    subRr(6n, 3n),
    movRr(3n, 8n),
    andRi(3n, 16n),
    cmpRi(3n, 0n),
    jcc("e", "Lr5pf_arc"),
    movRm32(1n, 6n, 4n),
    jmp("Lr5pf_ard"),
    label("Lr5pf_arc"),
    movzxRm8(1n, 6n, 3n),
    movRr(3n, 1n),
    shlRi(3n, 8n),
    orRr(1n, 3n),
    movRr(3n, 1n),
    shlRi(3n, 16n),
    orRr(1n, 3n),
    label("Lr5pf_ard"),
    movRr(6n, 1n),
    shlRi(6n, 16n),
    orRr(11n, 6n),
    shrRi(1n, 24n),
    shlRi(1n, 48n),
    orRr(11n, 1n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5pf_ma"),
    subRi(4n, 16n),
    movMr(4n, 0n, 10n),
    movMr(4n, 8n, 11n),
    movzxRm8(0n, 4n, 1n),
    movzxRm8(1n, 4n, 2n),
    addRr(0n, 1n),
    movzxRm8(1n, 4n, 3n),
    addRr(0n, 1n),
    movzxRm8(1n, 4n, 4n),
    addRr(0n, 1n),
    movzxRm8(1n, 4n, 6n),
    addRr(0n, 1n),
    movzxRm8(1n, 4n, 7n),
    addRr(0n, 1n),
    movzxRm8(1n, 4n, 8n),
    addRr(0n, 1n),
    movzxRm8(1n, 4n, 9n),
    addRr(0n, 1n),
    addRi(0n, 4n),
    shrRi(0n, 3n),
    movRi(1n, 16843009n),
    imulRr(0n, 1n),
    movRr(3n, 7n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 0n),
    addRi(4n, 16n),
    ret(),
    label("Lr5pf_ma"),
    cmpRi(0n, 1n),
    jcc("ne", "Lr5pf_avgs"),
    subRi(4n, 16n),
    movMr(4n, 0n, 10n),
    movMr(4n, 8n, 11n),
    pxorXx(4n, 4n),
    movRm32(0n, 4n, 6n),
    movqXr(1n, 0n)
  );
  const a1 = xaAsm(
    xaR4xRaw(a0ve, [102n, 15n, 96n, 204n]),
    movzxRm8(0n, 4n, 5n),
    movRr(1n, 0n),
    shlRi(1n, 16n),
    orRr(0n, 1n),
    movqXr(2n, 0n),
    pshufdXxi(2n, 2n, 0n)
  );
  const a2 = xaAsm(
    xaR4xRaw(a1, [102n, 15n, 249n, 202n]),
    movRr(3n, 7n),
    movRi(6n, 4n),
    label("Lr5pf_tml"),
    movRr(11n, 4n),
    addRr(11n, 6n),
    movzxRm8(0n, 11n, 0n),
    movRr(1n, 0n),
    shlRi(1n, 16n),
    orRr(0n, 1n),
    movqXr(0n, 0n),
    pshufdXxi(0n, 0n, 0n)
  );
  const a3 = xaAsm(
    xaR4xRaw(a2, [102n, 15n, 237n, 193n, 102n, 15n, 103n, 192n]),
    movqRx(0n, 0n),
    movMr32(3n, 0n, 0n),
    addRr(3n, 15n),
    subRi(6n, 1n),
    jcc("ne", "Lr5pf_tml"),
    addRi(4n, 16n),
    ret(),
    label("Lr5pf_avgs"),
    movqXr(0n, 10n),
    movqXr(1n, 11n)
  );
  const a4 = xaAsm(xaR4xRaw(a3, [102n, 15n, 108n, 193n]), movdqaXx(1n, 0n), movdqaXx(2n, 0n), movdqaXx(3n, 0n));
  const a4b = xaAsm(
    xaR4xRaw(a4, [102n, 15n, 115n, 217n, 1n, 102n, 15n, 115n, 218n, 2n, 102n, 15n, 224n, 217n]),
    leaRip(1n, "Lr5v_lpf_consts"),
    movdquXm(4n, 1n, 96n),
    movdqaXx(5n, 0n)
  );
  const a5 = xaAsm(
    xaR4xRaw(a4b, [
      102n,
      15n,
      239n,
      234n,
      102n,
      15n,
      219n,
      236n,
      102n,
      15n,
      224n,
      194n,
      102n,
      15n,
      248n,
      197n,
      102n,
      15n,
      224n,
      193n
    ]),
    movRi(1n, 9n),
    cmpRi(0n, 9n),
    cmovcc("a", 0n, 1n),
    subRi(0n, 2n),
    shlRi(0n, 5n),
    leaRip(1n, "Lr5pf_shuf"),
    addRr(1n, 0n),
    movdquXm(4n, 1n, 0n),
    movdquXm(5n, 1n, 16n)
  );
  return xaAsm(
    xaR4xRaw(a5, [102n, 15n, 56n, 0n, 196n, 102n, 15n, 56n, 0n, 221n, 102n, 15n, 235n, 195n]),
    movqRx(1n, 0n),
    pshufdXxi(0n, 0n, 78n),
    movqRx(2n, 0n),
    movRr(3n, 7n),
    movMr32(3n, 0n, 1n),
    shrRi(1n, 32n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 1n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 2n),
    shrRi(2n, 32n),
    addRr(3n, 15n),
    movMr32(3n, 0n, 2n),
    ret()
  );
}

/**
 * Emit `Lr5v_vp8_row_recon` (bit16=1,bit17=1,bit18=1 in rt_r5_vp8_lpf_hw):
 * Reconstructs an ENTIRE macroblock row (mb_x = 0..r5_done-1) of Y (kind=0), U (kind=1), or V (kind=2) in ONE call!
 */
export function xaR5xVp8RowReconOnto(acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    label("Lr5v_vp8_row_recon"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 128n),
    movMr(4n, 0n, 6n),
    movRi(0n, 134154239n),
    movqXr(12n, 0n),
    pshufdXxi(12n, 12n, 0n),
    movRi(0n, -134088703n),
    movqXr(13n, 0n),
    pshufdXxi(13n, 13n, 0n),
    movRi(0n, 1316703867n),
    movqXr(14n, 0n),
    pshufdXxi(14n, 14n, 0n),
    movRi(0n, -1970500980n),
    movqXr(15n, 0n),
    pshufdXxi(15n, 15n, 0n),
    movRr(0n, 11n),
    andRi(0n, 3n),
    movMr(4n, 24n, 0n),
    movRr(0n, 11n),
    shrRi(0n, 2n),
    andRi(0n, 1n),
    movMr(4n, 32n, 0n),
    movRr(0n, 11n),
    shrRi(0n, 4n),
    andRi(0n, 4095n),
    movMr(4n, 40n, 0n),
    shlRi(0n, 1n),
    addRi(0n, 71n),
    andRi(0n, -8n),
    addRr(0n, 2n),
    movMr(4n, 8n, 0n),
    movRr(0n, 11n),
    shrRi(0n, 16n),
    andRi(0n, 4095n),
    movMr(4n, 48n, 0n),
    movRr(15n, 11n),
    shrRi(15n, 28n),
    andRi(15n, 32767n),
    addRi(1n, 1456n),
    movMr(4n, 16n, 1n),
    xorRr(0n, 0n),
    movMr(4n, 56n, 0n),
    label("Lr5vrr_mlp"),
    movRm(0n, 4n, 56n),
    movRm(1n, 4n, 48n),
    cmpRr(0n, 1n),
    jcc("ae", "Lr5vrr_done"),
    movRr(12n, 0n),
    shlRi(12n, 3n),
    subRr(12n, 0n),
    shlRi(12n, 7n),
    movRm(6n, 4n, 8n),
    addRr(12n, 6n),
    movRr(5n, 0n),
    shlRi(5n, 2n),
    addRr(5n, 0n),
    shlRi(5n, 2n),
    movRm(2n, 4n, 16n),
    addRr(5n, 2n),
    movzxRm8(1n, 5n, 1n),
    movMr(4n, 88n, 1n),
    movRm(2n, 4n, 24n),
    cmpRi(2n, 0n),
    jcc("ne", "Lr5vrr_uv"),
    movRr(13n, 0n),
    shlRi(13n, 4n),
    movRm(2n, 4n, 0n),
    addRr(13n, 2n),
    movzxRm8(1n, 5n, 2n),
    cmpRi(1n, 0n),
    jcc("ne", "Lr5vrr_if"),
    movRr(7n, 13n),
    movzxRm8(0n, 5n, 4n),
    movRm(8n, 4n, 32n),
    xorRr(10n, 10n),
    movRm(1n, 4n, 56n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5vrr_hla"),
    movRi(10n, 1n),
    label("Lr5vrr_hla"),
    movRi(9n, 16n),
    call("Lr5v_pred_sq"),
    movRm(0n, 4n, 88n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5vrr_mnx"),
    movzxRm8(0n, 12n, 0n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vrr_mnx"),
    xorRr(14n, 14n),
    label("Lr5vrr_ysl"),
    movRr(8n, 14n),
    addRr(8n, 12n),
    movzxRm8(8n, 8n, 80n),
    movRr(10n, 14n),
    shlRi(10n, 5n),
    addRr(10n, 12n),
    addRi(10n, 128n),
    cmpRi(8n, 0n),
    jcc("ne", "Lr5vrr_ysg"),
    movzxRm16(1n, 10n, 0n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5vrr_ysn"),
    label("Lr5vrr_ysg"),
    movRr(7n, 13n),
    call("Lr5vi_sub"),
    label("Lr5vrr_ysn"),
    addRi(14n, 1n),
    addRi(13n, 4n),
    movRr(1n, 14n),
    andRi(1n, 3n),
    cmpRi(1n, 0n),
    jcc("ne", "Lr5vrr_ysl"),
    movRr(1n, 15n),
    shlRi(1n, 2n),
    subRi(1n, 16n),
    addRr(13n, 1n),
    cmpRi(14n, 16n),
    jcc("b", "Lr5vrr_ysl"),
    jmp("Lr5vrr_mnx"),
    label("Lr5vrr_if"),
    xorRr(1n, 1n),
    movRm(2n, 4n, 32n),
    cmpRi(2n, 0n),
    jcc("e", "Lr5vrr_fht"),
    orRi(1n, 9n),
    label("Lr5vrr_fht"),
    movRm(2n, 4n, 56n),
    cmpRi(2n, 0n),
    jcc("e", "Lr5vrr_fhl"),
    orRi(1n, 2n),
    label("Lr5vrr_fhl"),
    addRi(2n, 1n),
    movRm(6n, 4n, 40n),
    cmpRr(2n, 6n),
    jcc("ae", "Lr5vrr_far"),
    orRi(1n, 16n),
    label("Lr5vrr_far"),
    movMr(4n, 96n, 1n),
    xorRr(14n, 14n),
    label("Lr5vrr_ifl"),
    movRr(1n, 14n),
    shrRi(1n, 2n),
    movRr(2n, 14n),
    andRi(2n, 3n),
    movRr(7n, 13n),
    movRm(8n, 4n, 96n),
    movRr(6n, 1n),
    shlRi(6n, 5n),
    orRr(8n, 6n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5vrr_sya"),
    orRi(8n, 1n),
    label("Lr5vrr_sya"),
    cmpRi(2n, 0n),
    jcc("e", "Lr5vrr_sxa"),
    orRi(8n, 2n),
    label("Lr5vrr_sxa"),
    cmpRi(2n, 3n),
    jcc("ae", "Lr5vrr_sxc"),
    orRi(8n, 4n),
    label("Lr5vrr_sxc"),
    movRr(6n, 5n),
    addRr(6n, 14n),
    movzxRm8(0n, 6n, 4n),
    call("Lr5v_pred_four"),
    movRm(1n, 4n, 88n),
    cmpRi(1n, 0n),
    jcc("ne", "Lr5vrr_ifn"),
    movRr(8n, 14n),
    addRr(8n, 12n),
    movzxRm8(8n, 8n, 80n),
    cmpRi(8n, 0n),
    jcc("e", "Lr5vrr_ifn"),
    movRr(10n, 14n),
    shlRi(10n, 5n),
    addRr(10n, 12n),
    addRi(10n, 128n),
    movRr(7n, 13n),
    call("Lr5vi_sub"),
    label("Lr5vrr_ifn"),
    addRi(14n, 1n),
    addRi(13n, 4n),
    movRr(1n, 14n),
    andRi(1n, 3n),
    cmpRi(1n, 0n),
    jcc("ne", "Lr5vrr_ifl"),
    movRr(1n, 15n),
    shlRi(1n, 2n),
    subRi(1n, 16n),
    addRr(13n, 1n),
    cmpRi(14n, 16n),
    jcc("b", "Lr5vrr_ifl"),
    jmp("Lr5vrr_mnx"),
    label("Lr5vrr_uv"),
    movRr(13n, 0n),
    shlRi(13n, 3n),
    movRm(1n, 4n, 0n),
    addRr(13n, 1n),
    movRr(7n, 13n),
    movzxRm8(0n, 5n, 3n),
    movRm(8n, 4n, 32n),
    xorRr(10n, 10n),
    movRm(1n, 4n, 56n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5vrr_uhl"),
    movRi(10n, 1n),
    label("Lr5vrr_uhl"),
    movRi(9n, 8n),
    call("Lr5v_pred_sq"),
    movRm(0n, 4n, 88n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5vrr_mnx"),
    movzxRm8(0n, 12n, 0n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vrr_mnx"),
    movRi(14n, 16n),
    movRm(1n, 4n, 24n),
    cmpRi(1n, 1n),
    jcc("e", "Lr5vrr_uvb"),
    movRi(14n, 20n),
    label("Lr5vrr_uvb"),
    movRr(0n, 14n),
    addRi(0n, 4n),
    movMr(4n, 96n, 0n),
    label("Lr5vrr_uvl"),
    movRr(8n, 14n),
    addRr(8n, 12n),
    movzxRm8(8n, 8n, 80n),
    cmpRi(8n, 0n),
    jcc("e", "Lr5vrr_uvn"),
    movRr(10n, 14n),
    shlRi(10n, 5n),
    addRr(10n, 12n),
    addRi(10n, 128n),
    movRr(7n, 13n),
    call("Lr5vi_sub"),
    label("Lr5vrr_uvn"),
    addRi(14n, 1n),
    addRi(13n, 4n),
    movRr(1n, 14n),
    andRi(1n, 1n),
    cmpRi(1n, 0n),
    jcc("ne", "Lr5vrr_uvl"),
    movRr(1n, 15n),
    shlRi(1n, 2n),
    subRi(1n, 8n),
    addRr(13n, 1n),
    movRm(0n, 4n, 96n),
    cmpRr(14n, 0n),
    jcc("b", "Lr5vrr_uvl"),
    label("Lr5vrr_mnx"),
    movRm(0n, 4n, 56n),
    addRi(0n, 1n),
    movMr(4n, 56n, 0n),
    jmp("Lr5vrr_mlp"),
    label("Lr5vrr_done"),
    addRi(4n, 128n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    ret()
  );
  return xaR5vPred4x4Onto(xaR5vPredSqOnto(a0));
}

/** Emit `Lr5j_prog_safe` (flt 15 bpp=10, invoked via flt 19 mode 5): exact wrap-free AVX2 prog-plane-safe? check. */
export function xaR5xJpegProgSafeOnto(acc: unknown): unknown {
  const chk16Clean = ((a, rc, rq) => {
    return xaR5xVex(
      xaR5xVex(
        xaR5xVex(
          xaR5xVex(
            xaR5xVex(
              xaR5xVex(
                xaR5xVex(xaR5xVex(a, 1n, 0n, 1n, rc, 229n, 8n, rq, -1n), 1n, 0n, 1n, rc, 213n, 9n, rq, -1n),
                1n,
                0n,
                1n,
                10n,
                113n,
                4n,
                9n,
                15n
              ),
              1n,
              0n,
              1n,
              8n,
              239n,
              8n,
              10n,
              -1n
            ),
            1n,
            0n,
            1n,
            9n,
            253n,
            9n,
            13n,
            -1n
          ),
          1n,
          0n,
          1n,
          9n,
          219n,
          9n,
          14n,
          -1n
        ),
        1n,
        0n,
        1n,
        12n,
        235n,
        12n,
        8n,
        -1n
      ),
      1n,
      0n,
      1n,
      12n,
      235n,
      12n,
      9n,
      -1n
    );
  });
  const a0 = xaR5xVex(
    xaR5xVex(
      xaAsm(
        acc,
        label("Lr5j_prog_safe"),
        vmovdquYm(4n, 1n, 0n),
        vmovdquYm(5n, 1n, 32n),
        vmovdquYm(6n, 1n, 64n),
        vmovdquYm(7n, 1n, 96n),
        vpxorYyy(15n, 15n, 15n),
        vpxorYyy(12n, 12n, 12n),
        movRi(0n, 67109888n)
      ),
      1n,
      0n,
      0n,
      0n,
      110n,
      13n,
      0n,
      -1n
    ),
    2n,
    0n,
    1n,
    0n,
    88n,
    13n,
    13n,
    -1n
  );
  const a1 = xaAsm(
    xaR5xVex(
      xaR5xVex(xaAsm(a0, movRi(0n, -134154240n)), 1n, 0n, 0n, 0n, 110n, 14n, 0n, -1n),
      2n,
      0n,
      1n,
      0n,
      88n,
      14n,
      14n,
      -1n
    ),
    label("Lr5jps_lp"),
    cmpRi(8n, 0n),
    jcc("e", "Lr5jps_end"),
    vmovdquYm(0n, 2n, 0n),
    vmovdquYm(1n, 2n, 32n),
    vmovdquYm(2n, 2n, 64n),
    vmovdquYm(3n, 2n, 96n)
  );
  const a2 = xaAsm(
    xaR5xVex(
      xaR5xVex(
        xaR5xVex(
          xaR5xVex(xaR5xVex(a1, 1n, 0n, 1n, 1n, 235n, 8n, 2n, -1n), 1n, 0n, 1n, 8n, 235n, 8n, 3n, -1n),
          1n,
          0n,
          1n,
          8n,
          117n,
          8n,
          15n,
          -1n
        ),
        1n,
        0n,
        1n,
        0n,
        215n,
        0n,
        8n,
        -1n
      ),
      1n,
      0n,
      1n,
      0n,
      117n,
      9n,
      15n,
      -1n
    ),
    movsxRr(32n, 0n, 0n),
    cmpRi(0n, -1n),
    jcc("ne", "Lr5jps_chk")
  );
  const a3 = xaAsm(
    xaR5xVex(a2, 1n, 0n, 1n, 0n, 215n, 0n, 9n, -1n),
    orRi(0n, 3n),
    movsxRr(32n, 0n, 0n),
    cmpRi(0n, -1n),
    jcc("e", "Lr5jps_nx"),
    label("Lr5jps_chk")
  );
  const a4 = chk16Clean(chk16Clean(chk16Clean(chk16Clean(a3, 0n, 4n), 1n, 5n), 2n, 6n), 3n, 7n);
  return xaAsm(
    xaR5xVex(
      xaR5xVex(
        xaAsm(a4, label("Lr5jps_nx"), addRi(2n, 128n), subRi(8n, 1n), jmp("Lr5jps_lp"), label("Lr5jps_end")),
        1n,
        0n,
        1n,
        12n,
        117n,
        12n,
        15n,
        -1n
      ),
      1n,
      0n,
      1n,
      0n,
      215n,
      0n,
      12n,
      -1n
    ),
    movsxRr(32n, 0n, 0n),
    movRi(1n, 1n),
    cmpRi(0n, -1n),
    jcc("e", "Lr5jps_ok"),
    movRi(1n, 2n),
    label("Lr5jps_ok"),
    movMr8(6n, 0n, 1n),
    vzeroupper(),
    movRi(0n, 1n),
    jmp(29n)
  );
}

/**
 * Shared parameterized single-block VP8 token decoder for both Lr5v_vp8_row_res ("Lr5vr_") and fused Lr5v_vp8_res ("Lr5vf_").
 * Straight-line fallthrough pipeline: cblp -> EOB=1 -> cbpa -> ZERO=1 -> ONE=0 -> cbone -> rfo -> cblp (zero redundant jmps!).
 */
// local
function xaR5vDecBlkParam(acc: unknown, pfx: unknown, fusedP: unknown): unknown {
  const l = ((nm) => {
    return (pfx + nm);
  });
  const refill = ((a, lbl, minb) => {
    return xaAsm(
      a,
      cmpRi(14n, minb),
      jcc("ge", lbl),
      movRm(0n, 4n, 48n),
      cmpRr(3n, 0n),
      jcc("a", l("eof")),
      movRm32(0n, 3n, 0n),
      bswap32(0n),
      movRi(1n, 24n),
      subRr(1n, 14n),
      shlRcl(0n),
      orRr(12n, 0n),
      addRi(14n, 32n),
      addRi(3n, 4n),
      label(lbl)
    );
  });
  const a0 = xaAsm(acc, label(l("dec_blk")));
  const a0r = refill(a0, l("rff"), 22n);
  const a0p = xaAsm(
    xaR4xRaw(a0r, [67n, 15n, 182n, 188n, 7n, 48n, 5n, 0n, 0n]),
    addRr(7n, 9n),
    addRr(7n, 10n),
    movzxRm8(0n, 7n, 0n)
  );
  const a0z = (
    al_truthy(fusedP)
      ? xaAsm(xaR5vBitJbe(a0p, "Lr5vf_blk_emp_n", 6n), movdquMx(5n, 0n, 11n), movdquMx(5n, 16n, 11n))
      : xaAsm(
        xaR5vBitRm1J0(a0p, l("blk_ret"), l("pzf")),
        movRm(1n, 4n, 80n),
        pxorXx(0n, 0n),
        cmpRi(8n, 0n),
        jcc("e", l("lza")),
        movRm(2n, 4n, 312n),
        cmpRi(2n, 0n),
        jcc("e", l("lza")),
        movzxRm16(0n, 1n, 0n),
        movdquMx(1n, 0n, 0n),
        movdquMx(1n, 16n, 0n),
        movMr16(1n, 0n, 0n),
        jmp(l("cbpa")),
        label(l("lza")),
        movdquMx(1n, 0n, 0n),
        movdquMx(1n, 16n, 0n)
      )
  );
  const a4 = xaAsm(
    xaR5vBitJbe(xaAsm(a0z, label(l("cbpa")), movzxRm8(0n, 7n, 1n)), l("cbz_n"), 6n),
    movzxRm8(0n, 7n, 2n)
  );
  const a5 = xaAsm(
    xaR4xRaw(xaAsm(
      xaR5vBitJa(a4, l("cbgea_n"), 6n),
      movRi(9n, 11n),
      movRm(11n, 4n, 96n),
      movRm(0n, 4n, 88n),
      cmpRi(8n, 0n),
      cmovcc("e", 11n, 0n),
      label(l("rfo"))
    ), [73n, 141n, 85n, 2n]),
    shrRi(2n, 1n),
    shlRi(2n, 56n),
    leaRm(0n, 13n, -1n),
    movRr(7n, 11n),
    negR(7n),
    movRr(1n, 12n),
    subRr(1n, 2n),
    cmovcc("ae", 13n, 0n),
    cmovcc("ae", 12n, 1n),
    cmovcc("ae", 11n, 7n),
    orRi(13n, 1n),
    addRr(12n, 12n),
    subRi(14n, 1n)
  );
  const a5a = xaAsm(
    xaR4xRaw((al_truthy(fusedP) ? a5 : xaAsm(a5, movRm(2n, 4n, 80n))), (
      al_truthy(fusedP)
        ? [67n, 15n, 182n, 148n, 7n, 32n, 5n, 0n, 0n, 102n, 68n, 137n, 92n, 85n, 0n]
        : [67n, 15n, 182n, 132n, 7n, 32n, 5n, 0n, 0n, 102n, 68n, 137n, 28n, 66n]
    )),
    addRi(8n, 1n),
    label(l("cblp")),
    cmpRi(8n, 16n),
    jcc("ae", l("blk_ret"))
  );
  const a1 = refill(a5a, l("rfa"), 22n);
  const a2 = xaAsm(
    xaR4xRaw(a1, [67n, 15n, 182n, 188n, 7n, 48n, 5n, 0n, 0n]),
    addRr(7n, 9n),
    addRr(7n, 10n),
    movzxRm8(0n, 7n, 0n)
  );
  const a5b = xaAsm(
    xaR5vNormB0(xaAsm(
      (
        al_truthy(fusedP)
          ? xaR5vBitJbe(a2, "Lr5vf_blk_ret_n", 6n)
          : xaR5vBitRm1J0(a2, l("blk_ret"), l("pza"))
      ),
      jmp(l("cbpa")),
      label(l("cbz_n"))
    ), 6n),
    label(l("cbz")),
    addRi(8n, 1n),
    cmpRi(8n, 16n),
    jcc("ae", l("blk_ret"))
  );
  const a5d = xaAsm(
    xaR5vNormB1(xaAsm(
      xaR4xRaw(refill(a5b, l("rfe"), 15n), [67n, 15n, 182n, 188n, 7n, 48n, 5n, 0n, 0n]),
      addRr(7n, 10n),
      jmp(l("cbpa")),
      label(l("cbgea_n")),
      subRr(13n, 0n),
      addRi(0n, 1n),
      shlRi(0n, 56n),
      subRr(12n, 0n)
    ), 6n),
    label(l("cbgea")),
    movRi(9n, 22n)
  );
  const a5s = (al_truthy(fusedP) ? xaAsm(a5d, movMr(4n, 288n, 6n)) : a5d);
  const a5r = xaAsm(refill(a5s, l("rfg"), 22n), movzxRm8(0n, 7n, 3n));
  const a6 = xaAsm(
    xaR5vBitRm1J0(a5r, l("cbtfa"), l("pda")),
    jmp(l("cbgeb")),
    label(l("cbtfa")),
    movzxRm8(0n, 7n, 4n)
  );
  const a7 = xaAsm(
    xaR5vBitRm1J0(a6, l("cbtw"), l("pdb")),
    movzxRm8(0n, 7n, 5n),
    jmp(l("cbtf")),
    label(l("cbtw")),
    movRi(11n, 2n),
    jmp(l("cbsign")),
    label(l("cbtf"))
  );
  const a8 = xaAsm(xaR5vBoolValRm1(a7, 0n), movRr(11n, 2n), addRi(11n, 3n), jmp(l("cbsign")), label(l("cbgeb")));
  const a9 = refill(a8, l("rfb"), 22n);
  const a10 = xaAsm(
    xaR5vBitRm1J0(xaAsm(a9, movzxRm8(0n, 7n, 6n)), l("cbfx"), l("pdd")),
    jmp(l("cbcat")),
    label(l("cbfx")),
    movzxRm8(0n, 7n, 7n)
  );
  const a11 = xaAsm(xaR5vBitRm1J0(a10, l("cbfs"), l("pde")), jmp(l("cbst")), label(l("cbfs")), movRi(0n, 159n));
  const a12 = xaAsm(xaR5vBoolValRm1(a11, 0n), movRr(11n, 2n), addRi(11n, 5n), jmp(l("cbsign")), label(l("cbst")));
  const a12r = xaAsm(refill(a12, l("rfh"), 22n), movRi(0n, 165n));
  const a13 = xaAsm(xaR5vBoolValRm1(a12r, 0n), movRr(11n, 2n), shlRi(11n, 1n), addRi(11n, 7n), movRi(0n, 145n));
  const a14 = xaAsm(
    xaR5vBoolValRm1(a13, 0n),
    addRr(11n, 2n),
    jmp(l("cbsign")),
    label(l("cbcat")),
    movzxRm8(0n, 7n, 8n)
  );
  const a15 = xaAsm(xaR5vBoolValRm1(a14, 0n), movMr(4n, 112n, 2n), addRr(7n, 2n), movzxRm8(0n, 7n, 9n));
  const a16 = xaAsm(
    xaR5vBoolValRm1(a15, 0n),
    movRm(11n, 4n, 112n),
    shlRi(11n, 1n),
    addRr(11n, 2n),
    cmpRi(11n, 0n),
    jcc("ne", l("ctb")),
    movRi(7n, 1376n),
    movRi(0n, 3n),
    movRi(6n, 11n),
    jmp(l("ctgo")),
    label(l("ctb")),
    cmpRi(11n, 1n),
    jcc("ne", l("ctc")),
    movRi(7n, 1380n),
    movRi(0n, 4n),
    movRi(6n, 19n),
    jmp(l("ctgo")),
    label(l("ctc")),
    cmpRi(11n, 2n),
    jcc("ne", l("ctd")),
    movRi(7n, 1384n),
    movRi(0n, 5n),
    movRi(6n, 35n),
    jmp(l("ctgo")),
    label(l("ctd")),
    movRi(7n, 1392n),
    movRi(0n, 11n),
    movRi(6n, 67n),
    label(l("ctgo")),
    addRr(7n, 15n),
    movMr(4n, 112n, 0n),
    movMr(4n, 120n, 6n),
    xorRr(11n, 11n),
    label(l("ctlp")),
    movRm(0n, 4n, 112n),
    cmpRi(0n, 0n),
    jcc("e", l("ctdn")),
    subRi(0n, 1n),
    movMr(4n, 112n, 0n)
  );
  const a17 = refill(a16, l("rfc"), 22n);
  const a18 = xaAsm(
    xaR5vBoolValRm1(xaAsm(a17, movzxRm8(0n, 7n, 0n), addRi(7n, 1n)), 0n),
    shlRi(11n, 1n),
    orRr(11n, 2n),
    jmp(l("ctlp")),
    label(l("ctdn")),
    movRm(6n, 4n, 120n),
    addRr(11n, 6n),
    label(l("cbsign"))
  );
  const a19 = refill(a18, l("rfd"), 22n);
  return xaAsm(
    (al_truthy(fusedP) ? xaAsm(a19, movRm(6n, 4n, 288n)) : a19),
    movRm(0n, 4n, 96n),
    movRm(2n, 4n, 88n),
    cmpRi(8n, 0n),
    cmovcc("e", 0n, 2n),
    imulRr(11n, 0n),
    jmp(l("rfo"))
  );
}

/**
 * Emit `Lr5v_vp8_p0_row` (bit16=1, bit17=0, bit18=0, bit19=1 in rt_r5_vp8_lpf_hw):
 * Whole-row Partition 0 intra-mode bool-decoder writing [seg,skip,is_i4,uv_m,ym/bmode[0..15]] DIRECTLY into v8tab[1456..]!
 * Eliminates vp8-parse-intra-row-step! AND pack-v8-row-meta! (-3.0 ms!). All labels end in [a-z]!
 * Entry: r11=send, rsi=dp(v8tab), rdx=rp(s base), rcx=p0_off (inside v8tab: [0..63]=state, [64..963]=bm_probs(900), [964..981]=bm_tree(18 s8), [984..]=top_bmode[mb_w*4]).
 * State at [v8tab+p0_off]: +0=pos, +8=val, +16=rng, +24=bits, +32=flags(b0=seg_upd,b1=skip_on,b8..15=skip_p,b16..23=sp0,b24..31=sp1,b32..39=sp2), +40=mb_w, +48=b_left(4B), +56=status.
 */
export function xaR5xVp8P0RowOnto(acc: unknown): unknown {
  const refill = ((a, lbl) => {
    return xaAsm(
      a,
      cmpRi(14n, 21n),
      jcc("ge", lbl),
      movRm(0n, 4n, 48n),
      cmpRr(3n, 0n),
      jcc("a", "Lr5vp_eof"),
      movRm32(0n, 3n, 0n),
      bswap32(0n),
      movRi(1n, 24n),
      subRr(1n, 14n),
      shlRcl(0n),
      orRr(12n, 0n),
      addRi(14n, 32n),
      addRi(3n, 4n),
      label(lbl)
    );
  });
  const refill1 = ((a, lbl) => {
    return xaAsm(
      a,
      cmpRi(14n, 8n),
      jcc("ge", lbl),
      movRm(0n, 4n, 48n),
      cmpRr(3n, 0n),
      jcc("a", "Lr5vp_eof"),
      movRm32(0n, 3n, 0n),
      bswap32(0n),
      movRi(1n, 24n),
      subRr(1n, 14n),
      shlRcl(0n),
      orRr(12n, 0n),
      addRi(14n, 32n),
      addRi(3n, 4n),
      label(lbl)
    );
  });
  const a0 = xaAsm(
    acc,
    label("Lr5v_vp8_p0_row"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 128n),
    movMr(4n, 0n, 2n),
    movMr(4n, 8n, 6n),
    addRr(1n, 6n),
    movMr(4n, 16n, 1n),
    movRr(15n, 1n),
    movRr(0n, 11n),
    addRr(0n, 2n),
    subRi(0n, 4n),
    movMr(4n, 48n, 0n),
    movRm(3n, 15n, 0n),
    addRr(3n, 2n),
    movRm(12n, 15n, 8n),
    movRm(13n, 15n, 16n),
    subRi(13n, 1n),
    movRm(14n, 15n, 24n),
    cmpRi(14n, -7n),
    jcc("ge", "Lr5vp_shi"),
    xorRr(12n, 12n),
    jmp("Lr5vp_shd"),
    label("Lr5vp_shi"),
    movRi(1n, 56n),
    subRr(1n, 14n),
    shlRcl(12n),
    label("Lr5vp_shd"),
    movMr(4n, 56n, 3n),
    movMr(4n, 64n, 12n),
    movMr(4n, 72n, 13n),
    movMr(4n, 80n, 14n),
    movRm(0n, 15n, 32n),
    movMr(4n, 24n, 0n),
    movRm(0n, 15n, 40n),
    movMr(4n, 32n, 0n),
    xorRr(0n, 0n),
    movMr(4n, 104n, 0n),
    movMr(4n, 40n, 0n),
    label("Lr5vp_mlp"),
    movRm(0n, 4n, 40n),
    movRm(1n, 4n, 32n),
    cmpRr(0n, 1n),
    jcc("ae", "Lr5vp_ok"),
    movRr(5n, 0n),
    shlRi(5n, 2n),
    addRr(5n, 0n),
    shlRi(5n, 2n),
    movRm(6n, 4n, 8n),
    addRr(5n, 6n),
    addRi(5n, 1456n),
    movMr(4n, 88n, 5n),
    movRr(6n, 0n),
    shlRi(6n, 2n),
    addRr(6n, 15n),
    movRm32(6n, 6n, 984n),
    movMr32(4n, 96n, 6n)
  );
  const a1 = refill(a0, "Lr5vp_rfa");
  const a2 = xaAsm(
    a1,
    xorRr(2n, 2n),
    movRm(7n, 4n, 24n),
    movRr(0n, 7n),
    andRi(0n, 1n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vp_segd"),
    movRr(0n, 7n),
    shrRi(0n, 16n),
    andRi(0n, 255n)
  );
  const a3 = xaAsm(
    xaR5vBoolValRm1(a2, 10n),
    movRr(9n, 2n),
    shlRi(9n, 1n),
    movRm(7n, 4n, 24n),
    movRr(0n, 7n),
    shrRi(0n, 24n),
    andRi(0n, 255n),
    movRr(6n, 7n),
    shrRi(6n, 32n),
    andRi(6n, 255n),
    cmpRi(2n, 0n),
    cmovcc("ne", 0n, 6n)
  );
  const a5 = xaAsm(
    xaR5vBoolValRm1(a3, 10n),
    orRr(2n, 9n),
    label("Lr5vp_segd"),
    movMr8(5n, 0n, 2n),
    xorRr(2n, 2n),
    movRm(7n, 4n, 24n),
    movRr(0n, 7n),
    andRi(0n, 2n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vp_skd"),
    movRr(0n, 7n),
    shrRi(0n, 8n),
    andRi(0n, 255n)
  );
  const a6 = xaAsm(xaR5vBoolValRm1(a5, 10n), label("Lr5vp_skd"), movMr8(5n, 1n, 2n));
  const a6r = xaAsm(refill(a6, "Lr5vp_rfy"), movRi(0n, 145n));
  const a7 = xaAsm(
    xaR5vBitRm1J0(a6r, "Lr5vp_i4", "Lr5vp_pym"),
    xorRr(0n, 0n),
    movMr8(5n, 2n, 0n),
    movRi(0n, 156n)
  );
  const a8 = xaAsm(
    xaR5vBoolValRm1(a7, 10n),
    movRr(9n, 2n),
    movRi(0n, 163n),
    movRi(6n, 128n),
    cmpRi(2n, 0n),
    cmovcc("ne", 0n, 6n)
  );
  const a9b = xaAsm(
    xaR5vBoolValRm1(a8, 10n),
    shlRi(9n, 1n),
    orRr(9n, 2n),
    movRr(1n, 9n),
    shlRi(1n, 2n),
    movRi(2n, 4896n),
    shrRcl(2n),
    andRi(2n, 3n),
    movMr8(5n, 4n, 2n),
    movRr(0n, 2n),
    shlRi(0n, 8n),
    orRr(2n, 0n),
    movRr(0n, 2n),
    shlRi(0n, 16n),
    orRr(2n, 0n),
    movMr32(4n, 104n, 2n),
    jmp("Lr5vp_uv"),
    label("Lr5vp_i4"),
    movRi(0n, 1n),
    movMr8(5n, 2n, 0n),
    xorRr(8n, 8n),
    label("Lr5vp_blp"),
    cmpRi(8n, 16n),
    jcc("ae", "Lr5vp_uv"),
    movRr(0n, 8n),
    andRi(0n, 3n),
    movRr(6n, 4n),
    addRr(6n, 0n),
    movzxRm8(7n, 6n, 96n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5vp_lmok"),
    movRr(1n, 8n),
    shrRi(1n, 2n),
    addRr(1n, 4n),
    movzxRm8(9n, 1n, 104n),
    label("Lr5vp_lmok"),
    imulRri(7n, 7n, 90n),
    imulRri(0n, 9n, 9n),
    addRr(7n, 0n),
    addRr(7n, 15n),
    addRi(7n, 64n)
  );
  const a10a = refill(a9b, "Lr5vp_rfb");
  const a10b = xaAsm(xaR5vBitJbe(xaAsm(a10a, movzxRm8(0n, 7n, 0n)), "Lr5vp_mdc", 10n), movzxRm8(0n, 7n, 1n));
  const a10c = xaAsm(xaR5vBitJbe(a10b, "Lr5vp_mtm", 10n), movzxRm8(0n, 7n, 2n));
  const a10d = refill(xaR5vBitJbe(a10c, "Lr5vp_mve", 10n), "Lr5vp_rfd");
  const a11a = xaAsm(xaR5vBitJbe(xaAsm(a10d, movzxRm8(0n, 7n, 3n)), "Lr5vp_bml", 10n), movzxRm8(0n, 7n, 6n));
  const a11b = xaAsm(xaR5vBitJbe(a11a, "Lr5vp_mld", 10n), movzxRm8(0n, 7n, 7n));
  const a11c = xaAsm(refill1(xaR5vBitJbe(a11b, "Lr5vp_mvl", 10n), "Lr5vp_rfh"), movzxRm8(0n, 7n, 8n));
  const a11d = xaAsm(
    xaR5vNormB0(xaAsm(
      xaR5vBoolValRm1(a11c, 10n),
      movRr(9n, 2n),
      addRi(9n, 8n),
      jmp("Lr5vp_bmst"),
      label("Lr5vp_bml")
    ), 10n),
    movzxRm8(0n, 7n, 4n)
  );
  const a11e = xaAsm(xaR5vBitJbe(a11d, "Lr5vp_mhe", 10n), movzxRm8(0n, 7n, 5n));
  const a12 = xaAsm(
    xaR5vNormB0(xaAsm(
      xaR5vBoolValRm1(a11e, 10n),
      movRr(9n, 2n),
      addRi(9n, 4n),
      jmp("Lr5vp_bmst"),
      label("Lr5vp_mdc"),
      xorRr(9n, 9n),
      jmp("Lr5vp_bmzn"),
      label("Lr5vp_mtm"),
      movRi(9n, 1n),
      jmp("Lr5vp_bmzn"),
      label("Lr5vp_mve"),
      movRi(9n, 2n),
      jmp("Lr5vp_bmzn"),
      label("Lr5vp_mhe"),
      movRi(9n, 3n),
      jmp("Lr5vp_bmzn"),
      label("Lr5vp_mld"),
      movRi(9n, 6n),
      jmp("Lr5vp_bmzn"),
      label("Lr5vp_mvl"),
      movRi(9n, 7n),
      label("Lr5vp_bmzn")
    ), 10n),
    label("Lr5vp_bmst"),
    movRr(6n, 5n),
    addRr(6n, 8n),
    movMr8(6n, 4n, 9n),
    movRr(0n, 8n),
    andRi(0n, 3n),
    movRr(6n, 4n),
    addRr(6n, 0n),
    movMr8(6n, 96n, 9n),
    cmpRi(0n, 3n),
    jcc("ne", "Lr5vp_bnx"),
    movRr(1n, 8n),
    shrRi(1n, 2n),
    addRr(1n, 4n),
    movMr8(1n, 104n, 9n),
    label("Lr5vp_bnx"),
    addRi(8n, 1n),
    jmp("Lr5vp_blp"),
    label("Lr5vp_uv")
  );
  const a13 = refill(a12, "Lr5vp_rfc");
  const a14 = xaAsm(xaR5vBitRm1J0(xaAsm(a13, movRi(0n, 142n)), "Lr5vp_uvz", "Lr5vp_pua"), movRi(0n, 114n));
  const a15 = xaAsm(xaR5vBitRm1J0(a14, "Lr5vp_uvv", "Lr5vp_pub"), movRi(0n, 183n));
  const a16 = xaAsm(
    xaR5vBoolValRm1(a15, 10n),
    shlRi(2n, 1n),
    movRi(0n, 3n),
    subRr(0n, 2n),
    movRr(2n, 0n),
    jmp("Lr5vp_uvst"),
    label("Lr5vp_uvz"),
    xorRr(2n, 2n),
    jmp("Lr5vp_uvst"),
    label("Lr5vp_uvv"),
    movRi(2n, 2n),
    label("Lr5vp_uvst"),
    movMr8(5n, 3n, 2n),
    movRm(0n, 4n, 40n),
    addRi(0n, 1n),
    movMr(4n, 40n, 0n),
    jmp("Lr5vp_mlp"),
    label("Lr5vp_eof"),
    movRm(3n, 4n, 56n),
    movRm(12n, 4n, 64n),
    movRm(13n, 4n, 72n),
    movRm(14n, 4n, 80n),
    movRi(7n, 2n),
    jmp("Lr5vp_fin"),
    label("Lr5vp_ok"),
    xorRr(0n, 0n),
    movRm(1n, 4n, 32n),
    movRm(5n, 4n, 8n),
    addRi(5n, 1456n),
    movRr(6n, 15n),
    addRi(6n, 984n),
    label("Lr5vp_cmtlp"),
    cmpRr(0n, 1n),
    jcc("ae", "Lr5vp_cmtdn"),
    movzxRm8(2n, 5n, 2n),
    cmpRi(2n, 0n),
    jcc("ne", "Lr5vp_cmti"),
    movzxRm8(2n, 5n, 4n),
    movRr(7n, 2n),
    shlRi(7n, 8n),
    orRr(2n, 7n),
    movRr(7n, 2n),
    shlRi(7n, 16n),
    orRr(2n, 7n),
    jmp("Lr5vp_cmtst"),
    label("Lr5vp_cmti"),
    movRm32(2n, 5n, 16n),
    label("Lr5vp_cmtst"),
    movMr32(6n, 0n, 2n),
    addRi(5n, 20n),
    addRi(6n, 4n),
    addRi(0n, 1n),
    jmp("Lr5vp_cmtlp"),
    label("Lr5vp_cmtdn"),
    movRi(7n, 1n),
    label("Lr5vp_fin"),
    cmpRi(14n, -7n),
    jcc("ge", "Lr5vp_sho"),
    xorRr(12n, 12n),
    jmp("Lr5vp_shod"),
    label("Lr5vp_sho"),
    movRi(1n, 56n),
    subRr(1n, 14n),
    shrRcl(12n),
    label("Lr5vp_shod"),
    movRm(15n, 4n, 16n),
    movRm(2n, 4n, 0n),
    subRr(3n, 2n),
    addRi(13n, 1n),
    movMr(15n, 0n, 3n),
    movMr(15n, 8n, 12n),
    movMr(15n, 16n, 13n),
    movMr(15n, 24n, 14n),
    movMr(15n, 56n, 7n),
    addRi(4n, 128n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    ret()
  );
  return a16;
}

/** Pair lo64 (xmm0..7 = cols 0..7) with hi64 ([rcx + r*8] = cols 8..15) and store 8x 16-byte aligned rows to [rdi]! */
// local
function xaR5vPairSt16(acc: unknown, r: unknown): unknown {
  if ((r >= 8n)) {
    return acc;
  } else {
    return xaR5vPairSt16(xaAsm(
      xaR5xSse2(
        xaR5xRaw(acc, ((r === 0n) ? [243n, 68n, 15n, 126n, 1n] : [243n, 68n, 15n, 126n, 65n, (r * 8n)])),
        108n,
        r,
        8n
      ),
      movdquMx(7n, 0n, r),
      addRr(7n, 2n)
    ), (r + 1n));
  }
}

/** Store 4 rows (4B each) packed in 16B `xmm xr` to [rcx] advancing rcx += 4*rdx (preserves xmm4..7). */
// local
function xaR5vSt4r(acc: unknown, xr: unknown): unknown {
  return xaAsm(
    acc,
    movqRx(0n, xr),
    movMr32(1n, 0n, 0n),
    addRr(1n, 2n),
    shrRi(0n, 32n),
    movMr32(1n, 0n, 0n),
    addRr(1n, 2n),
    pshufdXxi(8n, xr, 78n),
    movqRx(0n, 8n),
    movMr32(1n, 0n, 0n),
    addRr(1n, 2n),
    shrRi(0n, 32n),
    movMr32(1n, 0n, 0n),
    addRr(1n, 2n)
  );
}

/** Load 4 rows x 4 bytes from [rcx] (advancing rcx += 4*rdx) and pack into rA=[c0|c1|c2|c3] (4x i32; clobbers rB..rD). */
// local
function xaR5vLd4r(acc: unknown, ra: unknown, rb: unknown, rc: unknown, rd: unknown): unknown {
  const ld1 = ((a, r) => {
    return xaAsm(
      xaR4xRaw(a, ((r < 8n) ? [102n, 15n, 110n, ((r * 8n) + 1n)] : [102n, 68n, 15n, 110n, (((r - 8n) * 8n) + 1n)])),
      addRr(1n, 2n)
    );
  });
  const a0 = ld1(ld1(ld1(ld1(acc, ra), rb), rc), rd);
  return xaR5xSse2(xaR5xSse2(xaR5xSse2(a0, 96n, ra, rb), 96n, rc, rd), 97n, ra, rc);
}

/** Load 16 rows x 4 bytes from [rcx] (stride rdx) -> xmm4..7 = cols 0..3 (16B each, 0 stack spills!). */
// local
function xaR5vLd4c16(acc: unknown): unknown {
  const a0 = xaR5vLd4r(xaR5vLd4r(xaR5vLd4r(xaR5vLd4r(acc, 4n, 5n, 6n, 7n), 5n, 6n, 7n, 8n), 6n, 7n, 8n, 9n), 7n, 8n, 9n, 10n);
  const a1 = xaR5xSse2(
    xaR5xSse2(
      xaR5xSse2(
        xaR5xSse2(
          xaAsm(a0, movdqaXx(0n, 4n), movdqaXx(1n, 4n), movdqaXx(2n, 6n), movdqaXx(3n, 6n)),
          98n,
          0n,
          5n
        ),
        106n,
        1n,
        5n
      ),
      98n,
      2n,
      7n
    ),
    106n,
    3n,
    7n
  );
  return xaR5xSse2(
    xaR5xSse2(
      xaR5xSse2(
        xaR5xSse2(
          xaAsm(a1, movdqaXx(4n, 0n), movdqaXx(5n, 0n), movdqaXx(6n, 1n), movdqaXx(7n, 1n)),
          108n,
          4n,
          2n
        ),
        109n,
        5n,
        2n
      ),
      108n,
      6n,
      3n
    ),
    109n,
    7n,
    3n
  );
}

/**
 * Emit fused ZERO-STLF 4-edge Vertical Y LPF `Lr5v_lpf_v16i` (optional V-MB when r7=mb_blh!=0 + +4/+8/+12 -> 16B movdqu writeback!).
 * Eliminates 100% of V-MB -> V-inner STLF stalls (cols 0..3 stay in regs, cols -4..-1 written as disjoint 4B stores!).
 */
// local
function xaR5vLpf16iOnto(acc: unknown): unknown {
  const v0 = xaAsm(
    acc,
    label("Lr5v_lpf_v16i"),
    subRi(4n, 376n),
    movRi(0n, 16n),
    movMr(4n, 64n, 0n),
    movMr(4n, 96n, 1n),
    xorRr(10n, 10n),
    movMr(4n, 88n, 10n),
    cmpRi(7n, 0n),
    jcc("e", 860n),
    movRi(10n, 1n),
    movRr(8n, 7n),
    shrRi(8n, 16n),
    andRi(8n, 255n),
    shlRi(8n, 1n),
    addRi(8n, 1n),
    movRr(9n, 7n),
    shrRi(9n, 8n),
    andRi(9n, 255n),
    movRr(11n, 7n),
    andRi(11n, 255n),
    movRr(1n, 6n),
    subRi(1n, 4n)
  );
  const vm1 = xaR5xLpfQ8(
    xaAsm(
      xaR5xTr8x8U8(
        xaR5xLpfLd8(
          xaAsm(
            xaR5xLpfQ8(xaAsm(xaR5xTr8x8U8(xaR5xLpfLd8(v0, 0n, null)), movRr(1n, 4n), addRi(1n, 104n)), 0n, 0n),
            movRr(1n, 2n),
            shlRi(1n, 3n),
            addRr(1n, 6n),
            subRi(1n, 4n)
          ),
          0n,
          null
        )
      ),
      movRr(1n, 4n),
      addRi(1n, 104n)
    ),
    1n,
    0n
  );
  const vm2 = xaR5vSt4r(xaR5vSt4r(xaR5vSt4r(xaR5vSt4r(xaAsm(
    xaR5xSse2(
      xaR5xSse2(
        xaR5xSse2(
          xaR5xSse2(
            xaAsm(
              xaR5xSse2(
                xaR5xSse2(
                  xaR5xSse2(
                    xaR5xSse2(
                      xaAsm(
                        xaR5xLpfCore(vm1, 850n, 800n, null),
                        movRi(0n, 1n),
                        movMr(4n, 88n, 0n),
                        movdqaXx(8n, 0n),
                        movdqaXx(9n, 0n),
                        movdqaXx(10n, 2n),
                        movdqaXx(11n, 2n)
                      ),
                      96n,
                      8n,
                      1n
                    ),
                    104n,
                    9n,
                    1n
                  ),
                  96n,
                  10n,
                  3n
                ),
                104n,
                11n,
                3n
              ),
              movdqaXx(0n, 8n),
              movdqaXx(1n, 8n),
              movdqaXx(2n, 9n),
              movdqaXx(3n, 9n)
            ),
            97n,
            0n,
            10n
          ),
          105n,
          1n,
          10n
        ),
        97n,
        2n,
        11n
      ),
      105n,
      3n,
      11n
    ),
    movRr(1n, 6n),
    subRi(1n, 4n)
  ), 0n), 1n), 2n), 3n);
  const vm3 = xaAsm(
    vm2,
    label(850n),
    movdquMx(4n, 168n, 4n),
    movdquMx(4n, 184n, 5n),
    movdquMx(4n, 200n, 6n),
    movdquMx(4n, 216n, 7n),
    movRr(1n, 6n),
    addRi(1n, 4n)
  );
  const vm4 = xaAsm(
    xaR5xLpfQ8(
      xaAsm(
        xaR5xTr8x8U8(
          xaR5xLpfLd8(
            xaAsm(
              xaR5xLpfQ8(xaAsm(xaR5xTr8x8U8(xaR5xLpfLd8(vm3, 0n, null)), movRr(1n, 4n), addRi(1n, 104n)), 0n, 0n),
              movRr(1n, 2n),
              shlRi(1n, 3n),
              addRr(1n, 6n),
              addRi(1n, 4n)
            ),
            0n,
            null
          )
        ),
        movRr(1n, 4n),
        addRi(1n, 104n)
      ),
      1n,
      0n
    ),
    movdquMx(4n, 296n, 4n),
    movdquMx(4n, 312n, 5n),
    movdquMx(4n, 328n, 6n),
    movdquMx(4n, 344n, 7n),
    movdqaXx(4n, 0n),
    movdqaXx(5n, 1n),
    movdqaXx(6n, 2n),
    movdqaXx(7n, 3n),
    movdquXm(0n, 4n, 168n),
    movdquXm(1n, 4n, 184n),
    movdquXm(2n, 4n, 200n),
    movdquXm(3n, 4n, 216n),
    movRm(7n, 4n, 96n),
    xorRr(10n, 10n),
    movRr(8n, 7n),
    shrRi(8n, 16n),
    andRi(8n, 255n),
    shlRi(8n, 1n),
    addRi(8n, 1n),
    movRr(9n, 7n),
    shrRi(9n, 8n),
    andRi(9n, 255n),
    movRr(11n, 7n),
    andRi(11n, 255n),
    jmp(861n),
    label(860n),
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
    movRr(1n, 6n)
  );
  const v1 = xaAsm(
    xaR5xLpfQ8(
      xaAsm(
        xaR5xTr8x8U8(
          xaR5xLpfLd8(
            xaAsm(
              xaR5xLpfQ8(xaAsm(xaR5xTr8x8U8(xaR5xLpfLd8(vm4, 0n, null)), movRr(1n, 4n), addRi(1n, 104n)), 0n, 0n),
              movRr(1n, 2n),
              shlRi(1n, 3n),
              addRr(1n, 6n)
            ),
            0n,
            null
          )
        ),
        movRr(1n, 4n),
        addRi(1n, 104n)
      ),
      1n,
      0n
    ),
    movRr(1n, 6n),
    addRi(1n, 8n)
  );
  const v1b = xaAsm(
    xaR5vLd4c16(xaAsm(
      v1,
      movdquMx(4n, 168n, 0n),
      movdquMx(4n, 184n, 1n),
      movdquMx(4n, 200n, 2n),
      movdquMx(4n, 216n, 3n),
      movdquMx(4n, 232n, 4n),
      movdquMx(4n, 248n, 5n),
      movdquMx(4n, 264n, 6n),
      movdquMx(4n, 280n, 7n)
    )),
    movdquMx(4n, 296n, 4n),
    movdquMx(4n, 312n, 5n),
    movdquMx(4n, 328n, 6n),
    movdquMx(4n, 344n, 7n),
    movdquXm(0n, 4n, 168n),
    movdquXm(1n, 4n, 184n),
    movdquXm(2n, 4n, 200n),
    movdquXm(3n, 4n, 216n),
    movdquXm(4n, 4n, 232n),
    movdquXm(5n, 4n, 248n),
    movdquXm(6n, 4n, 264n),
    movdquXm(7n, 4n, 280n),
    label(861n)
  );
  const v2 = xaAsm(
    xaR5xLpfCore(v1b, 150n, 100n, null),
    movRi(0n, 1n),
    movMr(4n, 88n, 0n),
    label(150n),
    movdquMx(4n, 168n, 0n),
    movdquMx(4n, 184n, 1n),
    movdquMx(4n, 200n, 2n),
    movdquMx(4n, 216n, 3n),
    movdqaXx(0n, 4n),
    movdqaXx(1n, 5n),
    movdqaXx(2n, 6n),
    movdqaXx(3n, 7n),
    movdquXm(4n, 4n, 296n),
    movdquXm(5n, 4n, 312n),
    movdquXm(6n, 4n, 328n),
    movdquXm(7n, 4n, 344n)
  );
  const v4 = xaAsm(
    xaR5vLd4c16(xaAsm(
      xaR5xLpfCore(v2, 250n, 200n, null),
      movRi(0n, 1n),
      movMr(4n, 88n, 0n),
      label(250n),
      movdquMx(4n, 232n, 0n),
      movdquMx(4n, 248n, 1n),
      movdquMx(4n, 264n, 2n),
      movdquMx(4n, 280n, 3n),
      movdquMx(4n, 296n, 4n),
      movdquMx(4n, 312n, 5n),
      movdquMx(4n, 328n, 6n),
      movdquMx(4n, 344n, 7n),
      movRr(1n, 6n),
      addRi(1n, 12n)
    )),
    movdquXm(0n, 4n, 296n),
    movdquXm(1n, 4n, 312n),
    movdquXm(2n, 4n, 328n),
    movdquXm(3n, 4n, 344n)
  );
  const v4b = xaAsm(
    xaR5xLpfCore(v4, 350n, 300n, null),
    movRi(0n, 1n),
    movMr(4n, 88n, 0n),
    label(350n),
    movRm(0n, 4n, 88n),
    cmpRi(0n, 0n),
    jcc("e", 359n),
    movRr(1n, 4n),
    addRi(1n, 296n)
  );
  const v4c = xaR5xLpfQ8(
    xaAsm(
      xaR5xTr8x8U8(
        xaR5xLpfQ8(
          xaAsm(
            xaR5xLpfQ8(xaAsm(xaR5xTr8x8U8(xaR5xLpfQ8(v4b, 2n, 0n)), movRr(1n, 4n), addRi(1n, 104n)), 0n, 0n),
            movRr(1n, 4n),
            addRi(1n, 296n)
          ),
          3n,
          0n
        )
      ),
      movRr(1n, 4n),
      addRi(1n, 296n)
    ),
    0n,
    0n
  );
  const v4d = xaAsm(
    v4c,
    movdquXm(0n, 4n, 168n),
    movdquXm(1n, 4n, 184n),
    movdquXm(2n, 4n, 200n),
    movdquXm(3n, 4n, 216n),
    movdquXm(4n, 4n, 232n),
    movdquXm(5n, 4n, 248n),
    movdquXm(6n, 4n, 264n),
    movdquXm(7n, 4n, 280n),
    movRr(1n, 4n),
    addRi(1n, 168n)
  );
  const v4e = xaR5vPairSt16(xaAsm(xaR5xTr8x8U8(xaR5xLpfQ8(v4d, 2n, 0n)), movRr(1n, 4n), addRi(1n, 104n), movRr(7n, 6n)), 0n);
  const v5 = xaAsm(
    xaR5vPairSt16(xaAsm(
      xaR5xTr8x8U8(xaR5xLpfQ8(xaAsm(v4e, movRr(1n, 4n), addRi(1n, 168n)), 3n, 0n)),
      movRr(1n, 4n),
      addRi(1n, 296n)
    ), 0n),
    label(359n),
    addRi(4n, 376n),
    ret()
  );
  return v5;
}

/** Emit fused 4-edge Horizontal Y LPF `Lr5v_lpf_h16i` (optional H-MB when r7=mb_blh!=0 + +4/+8/+12 inner; 0 row0..3 reload!). */
// local
function xaR5vLpfH16Onto(acc: unknown): unknown {
  const hstore = ((a, lskip, lhev) => {
    return xaAsm(
      a,
      movRm(0n, 4n, 80n),
      cmpRi(0n, 0n),
      jcc("e", lhev),
      movdquMx(7n, 0n, 2n),
      addRr(7n, 2n),
      movdquMx(7n, 0n, 3n),
      addRr(7n, 2n),
      movdquMx(7n, 0n, 4n),
      addRr(7n, 2n),
      movdquMx(7n, 0n, 5n),
      jmp(lskip),
      label(lhev),
      addRr(7n, 2n),
      movdquMx(7n, 0n, 3n),
      addRr(7n, 2n),
      movdquMx(7n, 0n, 4n),
      label(lskip)
    );
  });
  const h00 = xaAsm(
    acc,
    label("Lr5v_lpf_h16i"),
    subRi(4n, 104n),
    movRi(0n, 16n),
    movMr(4n, 64n, 0n),
    movMr(4n, 88n, 1n),
    xorRr(0n, 0n),
    movMr(4n, 96n, 0n),
    cmpRi(7n, 0n),
    jcc("e", 760n),
    movRi(10n, 1n),
    movRr(8n, 7n),
    shrRi(8n, 16n),
    andRi(8n, 255n),
    shlRi(8n, 1n),
    addRi(8n, 1n),
    movRr(9n, 7n),
    shrRi(9n, 8n),
    andRi(9n, 255n),
    movRr(11n, 7n),
    andRi(11n, 255n),
    movRr(1n, 6n),
    subRr(1n, 2n),
    subRr(1n, 2n),
    subRr(1n, 2n),
    subRr(1n, 2n),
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
    addRr(1n, 2n)
  );
  const h01 = xaAsm(
    xaR5xLpfCore(h00, 750n, 700n, null),
    movRi(0n, 1n),
    movMr(4n, 96n, 0n),
    movRr(7n, 6n),
    subRr(7n, 2n),
    subRr(7n, 2n),
    subRr(7n, 2n),
    movRm(0n, 4n, 80n),
    cmpRi(0n, 0n),
    jcc("e", 749n),
    movdquMx(7n, 0n, 1n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 2n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 3n),
    jmp(750n),
    label(749n),
    addRr(7n, 2n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 3n),
    label(750n),
    movdqaXx(0n, 4n),
    movdqaXx(1n, 5n),
    movdqaXx(2n, 6n),
    movdqaXx(3n, 7n),
    movRm(7n, 4n, 88n),
    xorRr(10n, 10n),
    movRr(8n, 7n),
    shrRi(8n, 16n),
    andRi(8n, 255n),
    shlRi(8n, 1n),
    addRi(8n, 1n),
    movRr(9n, 7n),
    shrRi(9n, 8n),
    andRi(9n, 255n),
    movRr(11n, 7n),
    andRi(11n, 255n),
    movdquXm(4n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(5n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(6n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(7n, 1n, 0n),
    addRr(1n, 2n),
    jmp(761n),
    label(760n),
    xorRr(10n, 10n),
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
    movRr(1n, 6n),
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
    addRr(1n, 2n),
    label(761n)
  );
  const h1 = xaAsm(
    xaR5xLpfCore(h01, 452n, 400n, null),
    movRr(7n, 6n),
    movRm(0n, 4n, 96n),
    cmpRi(0n, 0n),
    jcc("e", 453n),
    movdquMx(7n, 0n, 0n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 1n),
    addRr(7n, 2n),
    movRm(0n, 4n, 80n),
    cmpRi(0n, 0n),
    jcc("e", 454n),
    movdquMx(7n, 0n, 2n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 3n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 4n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 5n),
    jmp(450n),
    label(454n),
    movdquMx(7n, 0n, 2n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 3n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 4n),
    jmp(450n),
    label(453n),
    addRr(7n, 2n),
    addRr(7n, 2n),
    movRm(0n, 4n, 80n),
    cmpRi(0n, 0n),
    jcc("e", 451n),
    movdquMx(7n, 0n, 2n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 3n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 4n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 5n),
    jmp(450n),
    label(451n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 3n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 4n),
    jmp(450n),
    label(452n),
    movRm(0n, 4n, 96n),
    cmpRi(0n, 0n),
    jcc("e", 450n),
    movRr(7n, 6n),
    movdquMx(7n, 0n, 0n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 1n),
    addRr(7n, 2n),
    movdquMx(7n, 0n, 2n),
    label(450n)
  );
  const h2 = xaAsm(
    h1,
    movdqaXx(0n, 4n),
    movdqaXx(1n, 5n),
    movdqaXx(2n, 6n),
    movdqaXx(3n, 7n),
    movdquXm(4n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(5n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(6n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(7n, 1n, 0n),
    addRr(1n, 2n)
  );
  const h3 = hstore(xaAsm(
    xaR5xLpfCore(h2, 550n, 500n, null),
    movRr(7n, 2n),
    shlRi(7n, 2n),
    addRr(7n, 2n),
    addRr(7n, 2n),
    addRr(7n, 6n)
  ), 550n, 551n);
  const h4 = xaAsm(
    h3,
    movdqaXx(0n, 4n),
    movdqaXx(1n, 5n),
    movdqaXx(2n, 6n),
    movdqaXx(3n, 7n),
    movdquXm(4n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(5n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(6n, 1n, 0n),
    addRr(1n, 2n),
    movdquXm(7n, 1n, 0n)
  );
  const h5 = hstore(xaAsm(
    xaR5xLpfCore(h4, 650n, 600n, null),
    movRr(7n, 2n),
    shlRi(7n, 3n),
    addRr(7n, 2n),
    addRr(7n, 2n),
    addRr(7n, 6n)
  ), 650n, 651n);
  return xaAsm(h5, addRi(4n, 104n), ret());
}

/** Store list of xmm row regs `rs` via movq (`hi-p=nil`, U) or movhpd (`hi-p=t`, V) to [rcx], advancing rcx += rdx. */
// local
function xaR5vUvSt(acc: unknown, hiP: unknown, rs: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    return xaR5vUvSt(xaAsm(
      (al_truthy(hiP) ? xaR5xMovhpdMx(acc, head(rs)) : xaR5xMovqMx(acc, 1n, 0n, head(rs))),
      addRr(1n, 2n)
    ), hiP, tail(rs));
  }
}

/** Emit fused ZERO-STLF paired U+V Chroma LPF: `Lr5v_lpf_v8uv` (V-MB + V+4) and `Lr5v_lpf_h8uv` (H-MB + H+4). */
// local
function xaR5vLpfUv8Onto(acc: unknown): unknown {
  const stH4 = ((a, hiP, ldn, lnm, lnh, lnh2) => {
    return xaAsm(
      xaR5vUvSt(xaAsm(
        xaR5vUvSt(xaAsm(
          xaR5vUvSt(xaAsm(
            xaR5vUvSt(xaAsm(
              xaR5vUvSt(xaAsm(a, movRm(0n, 4n, 96n), cmpRi(0n, 0n), jcc("e", lnm)), hiP, [0n, 1n, 2n, 3n]),
              movRm(0n, 4n, 80n),
              cmpRi(0n, 0n),
              jcc("e", lnh)
            ), hiP, [4n, 5n]),
            jmp(ldn),
            label(lnh)
          ), hiP, [4n]),
          jmp(ldn),
          label(lnm),
          addRr(1n, 2n),
          addRr(1n, 2n),
          movRm(0n, 4n, 80n),
          cmpRi(0n, 0n),
          jcc("e", lnh2)
        ), hiP, [2n, 3n, 4n, 5n]),
        jmp(ldn),
        label(lnh2),
        addRr(1n, 2n)
      ), hiP, [3n, 4n]),
      label(ldn)
    );
  });
  const v0 = xaAsm(
    acc,
    label("Lr5v_lpf_v8uv"),
    subRi(4n, 248n),
    movRi(0n, 17n),
    movMr(4n, 64n, 0n),
    movMr(4n, 96n, 1n),
    xorRr(10n, 10n),
    movMr(4n, 88n, 10n),
    cmpRi(7n, 0n),
    jcc("e", 960n),
    movRi(10n, 1n),
    movRr(8n, 7n),
    shrRi(8n, 16n),
    andRi(8n, 255n),
    shlRi(8n, 1n),
    addRi(8n, 1n),
    movRr(9n, 7n),
    shrRi(9n, 8n),
    andRi(9n, 255n),
    movRr(11n, 7n),
    andRi(11n, 255n),
    movRr(1n, 6n),
    subRi(1n, 4n)
  );
  const v1 = xaR5xLpfQ8(
    xaAsm(
      xaR5xTr8x8U8(
        xaR5xLpfLd8(
          xaAsm(
            xaR5xLpfQ8(xaAsm(xaR5xTr8x8U8(xaR5xLpfLd8(v0, 0n, null)), movRr(1n, 4n), addRi(1n, 104n)), 0n, 0n),
            movRr(1n, 2n),
            shlRi(1n, 4n),
            movRr(0n, 2n),
            shlRi(0n, 3n),
            addRr(1n, 0n),
            addRr(1n, 6n),
            subRi(1n, 4n)
          ),
          0n,
          null
        )
      ),
      movRr(1n, 4n),
      addRi(1n, 104n)
    ),
    1n,
    0n
  );
  const v2 = xaR5vSt4r(xaR5vSt4r(xaAsm(
    xaR5vSt4r(xaR5vSt4r(xaAsm(
      xaR5xSse2(
        xaR5xSse2(
          xaR5xSse2(
            xaR5xSse2(
              xaAsm(
                xaR5xSse2(
                  xaR5xSse2(
                    xaR5xSse2(
                      xaR5xSse2(
                        xaAsm(
                          xaR5xLpfCore(v1, 950n, 900n, null),
                          movRi(0n, 1n),
                          movMr(4n, 88n, 0n),
                          movdqaXx(8n, 0n),
                          movdqaXx(9n, 0n),
                          movdqaXx(10n, 2n),
                          movdqaXx(11n, 2n)
                        ),
                        96n,
                        8n,
                        1n
                      ),
                      104n,
                      9n,
                      1n
                    ),
                    96n,
                    10n,
                    3n
                  ),
                  104n,
                  11n,
                  3n
                ),
                movdqaXx(0n, 8n),
                movdqaXx(1n, 8n),
                movdqaXx(2n, 9n),
                movdqaXx(3n, 9n)
              ),
              97n,
              0n,
              10n
            ),
            105n,
            1n,
            10n
          ),
          97n,
          2n,
          11n
        ),
        105n,
        3n,
        11n
      ),
      movRr(1n, 6n),
      subRi(1n, 4n)
    ), 0n), 1n),
    movRr(0n, 2n),
    shlRi(0n, 4n),
    addRr(1n, 0n)
  ), 2n), 3n);
  const v3 = xaAsm(
    xaR5xSse2(
      xaR5xSse2(
        xaR5xSse2(
          xaR5xSse2(
            xaAsm(
              xaR5xSse2(
                xaR5xSse2(
                  xaR5xSse2(
                    xaR5xSse2(
                      xaAsm(
                        xaR5vLd4r(xaR5vLd4r(xaAsm(
                          xaR5vLd4r(xaR5vLd4r(xaAsm(
                            v2,
                            label(950n),
                            movdquMx(4n, 168n, 4n),
                            movdquMx(4n, 184n, 5n),
                            movdquMx(4n, 200n, 6n),
                            movdquMx(4n, 216n, 7n),
                            movRr(1n, 6n),
                            addRi(1n, 4n)
                          ), 4n, 5n, 6n, 7n), 5n, 6n, 7n, 8n),
                          movRr(0n, 2n),
                          shlRi(0n, 4n),
                          addRr(1n, 0n)
                        ), 6n, 7n, 8n, 9n), 7n, 8n, 9n, 10n),
                        movdqaXx(0n, 4n),
                        movdqaXx(1n, 4n),
                        movdqaXx(2n, 6n),
                        movdqaXx(3n, 6n)
                      ),
                      98n,
                      0n,
                      5n
                    ),
                    106n,
                    1n,
                    5n
                  ),
                  98n,
                  2n,
                  7n
                ),
                106n,
                3n,
                7n
              ),
              movdqaXx(4n, 0n),
              movdqaXx(5n, 0n),
              movdqaXx(6n, 1n),
              movdqaXx(7n, 1n)
            ),
            108n,
            4n,
            2n
          ),
          109n,
          5n,
          2n
        ),
        108n,
        6n,
        3n
      ),
      109n,
      7n,
      3n
    ),
    movdquXm(0n, 4n, 168n),
    movdquXm(1n, 4n, 184n),
    movdquXm(2n, 4n, 200n),
    movdquXm(3n, 4n, 216n),
    movRm(7n, 4n, 96n),
    xorRr(10n, 10n),
    movRr(8n, 7n),
    shrRi(8n, 16n),
    andRi(8n, 255n),
    shlRi(8n, 1n),
    addRi(8n, 1n),
    movRr(9n, 7n),
    shrRi(9n, 8n),
    andRi(9n, 255n),
    movRr(11n, 7n),
    andRi(11n, 255n),
    jmp(961n),
    label(960n),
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
    movRr(1n, 6n)
  );
  const v4 = xaAsm(
    xaR5xLpfQ8(
      xaAsm(
        xaR5xTr8x8U8(
          xaR5xLpfLd8(
            xaAsm(
              xaR5xLpfQ8(xaAsm(xaR5xTr8x8U8(xaR5xLpfLd8(v3, 0n, null)), movRr(1n, 4n), addRi(1n, 104n)), 0n, 0n),
              movRr(1n, 2n),
              shlRi(1n, 4n),
              movRr(0n, 2n),
              shlRi(0n, 3n),
              addRr(1n, 0n),
              addRr(1n, 6n)
            ),
            0n,
            null
          )
        ),
        movRr(1n, 4n),
        addRi(1n, 104n)
      ),
      1n,
      0n
    ),
    label(961n)
  );
  const v5 = xaAsm(
    xaR5xLpfVstoreMb(
      xaAsm(
        xaR5xTr8x8U8(
          xaR5xLpfQ8(
            xaAsm(
              xaR5xLpfVstoreMb(
                xaAsm(
                  xaR5xTr8x8U8(
                    xaR5xLpfQ8(
                      xaAsm(
                        xaR5xLpfCore(v4, 1050n, 1000n, null),
                        movRi(0n, 1n),
                        movMr(4n, 88n, 0n),
                        label(1050n),
                        movRm(0n, 4n, 88n),
                        cmpRi(0n, 0n),
                        jcc("e", 1059n),
                        movRr(1n, 4n),
                        addRi(1n, 104n)
                      ),
                      2n,
                      0n
                    )
                  ),
                  movRr(1n, 6n)
                ),
                0n
              ),
              movRr(1n, 4n),
              addRi(1n, 104n)
            ),
            3n,
            0n
          )
        ),
        movRr(1n, 2n),
        shlRi(1n, 4n),
        movRr(0n, 2n),
        shlRi(0n, 3n),
        addRr(1n, 0n),
        addRr(1n, 6n)
      ),
      0n
    ),
    label(1059n),
    addRi(4n, 248n),
    ret()
  );
  const h0 = xaAsm(
    v5,
    label("Lr5v_lpf_h8uv"),
    subRi(4n, 104n),
    movRi(0n, 17n),
    movMr(4n, 64n, 0n),
    movMr(4n, 88n, 1n),
    xorRr(0n, 0n),
    movMr(4n, 96n, 0n),
    cmpRi(7n, 0n),
    jcc("e", 1160n),
    movRi(10n, 1n),
    movRr(8n, 7n),
    shrRi(8n, 16n),
    andRi(8n, 255n),
    shlRi(8n, 1n),
    addRi(8n, 1n),
    movRr(9n, 7n),
    shrRi(9n, 8n),
    andRi(9n, 255n),
    movRr(11n, 7n),
    andRi(11n, 255n),
    movRr(1n, 6n),
    subRr(1n, 2n),
    subRr(1n, 2n),
    subRr(1n, 2n),
    subRr(1n, 2n)
  );
  const h1 = xaR5xLpfLd8(
    xaAsm(
      xaR5xLpfLd8(h0, 0n, null),
      movRr(1n, 2n),
      shlRi(1n, 4n),
      movRr(0n, 2n),
      shlRi(0n, 2n),
      addRr(1n, 0n),
      addRr(1n, 6n)
    ),
    0n,
    true
  );
  const h2 = xaAsm(
    xaR5vUvSt(xaAsm(
      xaR5vUvSt(xaAsm(
        xaR5vUvSt(xaAsm(
          xaR5vUvSt(xaAsm(
            xaR5xLpfCore(h1, 1150n, 1100n, null),
            movRi(0n, 1n),
            movMr(4n, 96n, 0n),
            movRr(1n, 6n),
            subRr(1n, 2n),
            subRr(1n, 2n),
            subRr(1n, 2n),
            movRm(0n, 4n, 80n),
            cmpRi(0n, 0n),
            jcc("e", 1148n)
          ), null, [1n, 2n, 3n]),
          jmp(1149n),
          label(1148n),
          addRr(1n, 2n),
          addRr(1n, 2n)
        ), null, [3n]),
        label(1149n),
        movRr(1n, 2n),
        shlRi(1n, 4n),
        movRr(0n, 2n),
        shlRi(0n, 2n),
        addRr(1n, 0n),
        addRr(1n, 2n),
        addRr(1n, 6n),
        movRm(0n, 4n, 80n),
        cmpRi(0n, 0n),
        jcc("e", 1147n)
      ), true, [1n, 2n, 3n]),
      jmp(1150n),
      label(1147n),
      addRr(1n, 2n),
      addRr(1n, 2n)
    ), true, [3n]),
    label(1150n),
    movdqaXx(0n, 4n),
    movdqaXx(1n, 5n),
    movdqaXx(2n, 6n),
    movdqaXx(3n, 7n),
    movRm(7n, 4n, 88n),
    xorRr(10n, 10n),
    movRr(8n, 7n),
    shrRi(8n, 16n),
    andRi(8n, 255n),
    shlRi(8n, 1n),
    addRi(8n, 1n),
    movRr(9n, 7n),
    shrRi(9n, 8n),
    andRi(9n, 255n),
    movRr(11n, 7n),
    andRi(11n, 255n),
    movRr(1n, 2n),
    shlRi(1n, 2n),
    addRr(1n, 6n)
  );
  const h3 = xaAsm(
    xaR5xLpfLd8(
      xaAsm(
        xaR5xLpfLd8(
          xaAsm(
            xaR5xLpfLd8(
              xaAsm(
                xaR5xLpfLd8(h2, 4n, null),
                movRr(1n, 2n),
                shlRi(1n, 4n),
                movRr(0n, 2n),
                shlRi(0n, 3n),
                addRr(1n, 0n),
                movRr(0n, 2n),
                shlRi(0n, 2n),
                addRr(1n, 0n),
                addRr(1n, 6n)
              ),
              4n,
              true
            ),
            jmp(1161n),
            label(1160n),
            xorRr(10n, 10n),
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
            movRr(1n, 6n)
          ),
          0n,
          null
        ),
        movRr(1n, 2n),
        shlRi(1n, 4n),
        movRr(0n, 2n),
        shlRi(0n, 3n),
        addRr(1n, 0n),
        addRr(1n, 6n)
      ),
      0n,
      true
    ),
    label(1161n)
  );
  const h4a = stH4(xaAsm(xaR5xLpfCore(h3, 1252n, 1200n, null), movRr(1n, 6n)), null, 1255n, 1253n, 1254n, 1251n);
  const h4b = stH4(xaAsm(h4a, movRr(1n, 2n), shlRi(1n, 4n), movRr(0n, 2n), shlRi(0n, 3n), addRr(1n, 0n), addRr(1n, 6n)), true, 1259n, 1256n, 1257n, 1258n);
  const h4 = xaAsm(
    xaR5vUvSt(xaAsm(
      xaR5vUvSt(xaAsm(
        h4b,
        jmp(1250n),
        label(1252n),
        movRm(0n, 4n, 96n),
        cmpRi(0n, 0n),
        jcc("e", 1250n),
        movRr(1n, 6n)
      ), null, [0n, 1n, 2n]),
      movRr(1n, 2n),
      shlRi(1n, 4n),
      movRr(0n, 2n),
      shlRi(0n, 3n),
      addRr(1n, 0n),
      addRr(1n, 6n)
    ), true, [0n, 1n, 2n]),
    label(1250n),
    addRi(4n, 104n),
    ret()
  );
  return h4;
}

/**
 * Emit `Lr5v_lpf_plane` (bit16=1, bit17=1, bit18=0, bit19=1 in rt_r5_vp8_lpf_hw):
 * Whole-plane normal VP8 loop filter in ONE x86-64 leaf call (3 calls vs 130,560 AIR calls/frame!).
 */
export function xaR5xVp8LpfPlaneOnto(acc: unknown): unknown {
  return xaAsm(
    xaR5vLpfUv8Onto(xaR5vLpfH16Onto(xaR5vLpf16iOnto(acc))),
    label("Lr5v_lpf_plane"),
    push(5n),
    push(3n),
    push(12n),
    push(13n),
    push(14n),
    push(15n),
    subRi(4n, 40n),
    movRr(12n, 6n),
    movRr(13n, 2n),
    movRr(14n, 1n),
    movRi(15n, 8n),
    movRr(0n, 11n),
    andRi(0n, 1n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vlp_sz"),
    movRi(15n, 16n),
    label("Lr5vlp_sz"),
    movRr(0n, 11n),
    shrRi(0n, 1n),
    andRi(0n, 2047n),
    movMr(4n, 0n, 0n),
    movRr(0n, 11n),
    shrRi(0n, 12n),
    andRi(0n, 2047n),
    movMr(4n, 8n, 0n),
    movRr(1n, 11n),
    shrRi(1n, 24n),
    andRi(1n, 1n),
    shrRi(11n, 23n),
    andRi(11n, 1n),
    movRr(0n, 15n),
    cmpRi(1n, 0n),
    jcc("e", "Lr5vlp_cn"),
    movRi(0n, 17n),
    label("Lr5vlp_cn"),
    shlRi(0n, 12n),
    shlRi(11n, 24n),
    orRr(0n, 11n),
    movMr(4n, 32n, 0n),
    xorRr(3n, 3n),
    label("Lr5vlp_ylp"),
    movRm(0n, 4n, 8n),
    cmpRr(3n, 0n),
    jcc("ae", "Lr5vlp_done"),
    xorRr(5n, 5n),
    label("Lr5vlp_xlp"),
    movRm(0n, 4n, 0n),
    cmpRr(5n, 0n),
    jcc("ae", "Lr5vlp_ynx"),
    movzxRm8(0n, 14n, 0n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vlp_xnx"),
    movzxRm8(1n, 14n, 1n),
    movzxRm8(2n, 14n, 2n),
    movzxRm8(6n, 14n, 3n),
    shlRi(0n, 1n),
    addRr(0n, 1n),
    movRr(7n, 1n),
    shlRi(7n, 8n),
    orRr(7n, 2n),
    movRr(8n, 0n),
    shlRi(8n, 16n),
    orRr(8n, 7n),
    movMr(4n, 24n, 8n),
    addRi(0n, 4n),
    shlRi(0n, 16n),
    orRr(0n, 7n),
    movMr(4n, 16n, 0n),
    movRm(0n, 4n, 32n),
    andRi(0n, -256n),
    orRr(0n, 6n),
    movMr(4n, 32n, 0n),
    movRm(0n, 4n, 32n),
    andRi(0n, 255n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5vlp_vc"),
    cmpRi(15n, 16n),
    jcc("e", "Lr5vlp_vy"),
    movRm(0n, 4n, 32n),
    shrRi(0n, 12n),
    andRi(0n, 255n),
    cmpRi(0n, 17n),
    jcc("ne", "Lr5vlp_vc"),
    xorRr(7n, 7n),
    cmpRi(5n, 0n),
    jcc("e", "Lr5vlp_vug"),
    movRm(7n, 4n, 16n),
    label("Lr5vlp_vug"),
    movRr(6n, 12n),
    movRr(2n, 13n),
    movRm(1n, 4n, 24n),
    call("Lr5v_lpf_v8uv"),
    jmp("Lr5vlp_hm"),
    label("Lr5vlp_vy"),
    xorRr(7n, 7n),
    cmpRi(5n, 0n),
    jcc("e", "Lr5vlp_vfg"),
    movRm(7n, 4n, 16n),
    label("Lr5vlp_vfg"),
    movRr(6n, 12n),
    movRr(2n, 13n),
    movRm(1n, 4n, 24n),
    call("Lr5v_lpf_v16i"),
    jmp("Lr5vlp_hm"),
    label("Lr5vlp_vc"),
    cmpRi(5n, 0n),
    jcc("e", "Lr5vlp_vi"),
    movRm(7n, 4n, 32n),
    shrRi(7n, 8n),
    andRi(7n, 65535n),
    orRi(7n, 1n),
    movRr(6n, 12n),
    movRr(2n, 13n),
    movRm(1n, 4n, 16n),
    call("Lr5v_lpf_go"),
    label("Lr5vlp_vi"),
    movRm(0n, 4n, 32n),
    andRi(0n, 255n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5vlp_hm"),
    movRm(7n, 4n, 32n),
    shrRi(7n, 8n),
    andRi(7n, 65535n),
    orRi(7n, 3n),
    movRr(6n, 12n),
    addRi(6n, 4n),
    movRr(2n, 13n),
    movRm(1n, 4n, 24n),
    call("Lr5v_lpf_go"),
    label("Lr5vlp_hm"),
    movRm(0n, 4n, 32n),
    andRi(0n, 255n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5vlp_hmc"),
    cmpRi(15n, 16n),
    jcc("e", "Lr5vlp_hy"),
    movRm(0n, 4n, 32n),
    shrRi(0n, 12n),
    andRi(0n, 255n),
    cmpRi(0n, 17n),
    jcc("ne", "Lr5vlp_hmc"),
    xorRr(7n, 7n),
    cmpRi(3n, 0n),
    jcc("ne", "Lr5vlp_huf"),
    movRm(0n, 4n, 32n),
    shrRi(0n, 24n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vlp_hug"),
    label("Lr5vlp_huf"),
    movRm(7n, 4n, 16n),
    label("Lr5vlp_hug"),
    movRr(6n, 12n),
    movRr(2n, 13n),
    movRm(1n, 4n, 24n),
    call("Lr5v_lpf_h8uv"),
    jmp("Lr5vlp_xnx"),
    label("Lr5vlp_hy"),
    xorRr(7n, 7n),
    cmpRi(3n, 0n),
    jcc("ne", "Lr5vlp_hmf"),
    movRm(0n, 4n, 32n),
    shrRi(0n, 24n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vlp_hmfg"),
    label("Lr5vlp_hmf"),
    movRm(7n, 4n, 16n),
    label("Lr5vlp_hmfg"),
    movRr(6n, 12n),
    movRr(2n, 13n),
    movRm(1n, 4n, 24n),
    call("Lr5v_lpf_h16i"),
    jmp("Lr5vlp_xnx"),
    label("Lr5vlp_hmc"),
    cmpRi(3n, 0n),
    jcc("ne", "Lr5vlp_hmg"),
    movRm(0n, 4n, 32n),
    shrRi(0n, 24n),
    cmpRi(0n, 0n),
    jcc("e", "Lr5vlp_hi"),
    label("Lr5vlp_hmg"),
    movRm(7n, 4n, 32n),
    shrRi(7n, 8n),
    andRi(7n, 65535n),
    movRr(6n, 12n),
    movRr(2n, 13n),
    movRm(1n, 4n, 16n),
    call("Lr5v_lpf_go"),
    label("Lr5vlp_hi"),
    movRm(0n, 4n, 32n),
    andRi(0n, 255n),
    cmpRi(0n, 0n),
    jcc("ne", "Lr5vlp_xnx"),
    movRm(7n, 4n, 32n),
    shrRi(7n, 8n),
    andRi(7n, 65535n),
    orRi(7n, 2n),
    movRr(6n, 13n),
    shlRi(6n, 2n),
    addRr(6n, 12n),
    movRr(2n, 13n),
    movRm(1n, 4n, 24n),
    call("Lr5v_lpf_go"),
    label("Lr5vlp_xnx"),
    addRr(12n, 15n),
    addRi(14n, 4n),
    addRi(5n, 1n),
    jmp("Lr5vlp_xlp"),
    label("Lr5vlp_ynx"),
    movRr(0n, 15n),
    subRi(0n, 1n),
    imulRr(0n, 13n),
    addRr(12n, 0n),
    addRi(3n, 1n),
    jmp("Lr5vlp_ylp"),
    label("Lr5vlp_done"),
    addRi(4n, 40n),
    pop(15n),
    pop(14n),
    pop(13n),
    pop(12n),
    pop(3n),
    pop(5n),
    movRi(0n, 1n),
    ret()
  );
}

