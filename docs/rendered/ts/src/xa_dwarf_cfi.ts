// [Alien pure view (ts) | 143 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * One-byte opcode map. Immediate kinds: 0 none, 1 imm8, 2 imm16/32 (`66` selects 16), 3 imm16, 4 imm16/32/64
 * (`B8`-`BF`), 5 moffs (8 bytes, 4 with `67`), 6 imm16+imm8 (`enter`), 7 group (`F6`/`F7` /0 and /1 only).
 */
export function xaDwcOp1Tbl(): unknown {
  return "1111240011112400111124001111240011112400111124001111240011112400000000000000000000000000000000000001000045230000222222222222222235331111111111110000000000000000::::000024000000222222228888888833600035<060020011112200111111112222222244020000000000??00000011";
}

/** Two-byte (`0F xx`) opcode map with the same encoding; `0F 38` and `0F 3A` are escapes handled by the decoder. */
export function xaDwcOp2Tbl(): unknown {
  return "1111100000101103111111111111111111111111111111110000000011111111111111111111111111111111111111111111111111111111333311101111111144444444444444441111111111111111000131110001311111111111113111111131333100000000111111111111111111111111111111111111111111111111";
}

/** Pack a decoded instruction; 0 is reserved for an undecodable byte sequence. */
export function xaDwcPk(len_2: unknown, kind: unknown, arg: unknown): unknown {
  return al_wrap((al_wrap((len_2 + al_wrap((kind << 5n)))) + al_wrap((al_wrap((arg + 1099511627776n)) << 10n))));
}

/** Byte length of a packed instruction record. */
export function xaDwcPkLen(pk: unknown): unknown {
  return (pk & 31n);
}

/** Kind code of a packed instruction record. */
export function xaDwcPkKind(pk: unknown): unknown {
  return ((pk >> 5n) & 31n);
}

/** Signed argument of a packed instruction record. */
export function xaDwcPkArg(pk: unknown): unknown {
  return al_wrap(((pk >> 10n) - 1099511627776n));
}

/** Call argument of an indirect call: a displacement no function can have, so it never names an internal target. */
export function xaDwcNoTarget(): unknown {
  return 549755813888n;
}

/** Read the little-endian signed immediate of `n` bytes (1, 2 or 4) at `i`. */
export function xaDwcSimm(s: unknown, i: unknown, n: unknown): unknown {
  if ((n === 1n)) {
    const b = al_at(s, i);
    if ((b >= 128n)) {
      return al_wrap((b - 256n));
    } else {
      return b;
    }
  } else if ((n === 2n)) {
    const v = (al_at(s, i) | al_wrap((al_at(s, al_wrap((i + 1n))) << 8n)));
    if ((v >= 32768n)) {
      return al_wrap((v - 65536n));
    } else {
      return v;
    }
  } else if ((n === 4n)) {
    const v = ((al_at(s, i) | al_wrap((al_at(s, al_wrap((i + 1n))) << 8n))) | (al_wrap((al_at(s, al_wrap((i + 2n))) << 16n)) | al_wrap((al_at(s, al_wrap((i + 3n))) << 24n))));
    if ((v >= 2147483648n)) {
      return al_wrap((v - 4294967296n));
    } else {
      return v;
    }
  } else {
    return 0n;
  }
}

/** Byte count of a ModRM byte at `j` plus its SIB byte and displacement, or -1 when they run past `end`. */
export function xaDwcModrmSize(s: unknown, j: unknown, end: unknown): unknown {
  if ((j >= end)) {
    return -1n;
  } else {
    const m = al_at(s, j);
    const md = (m >> 6n);
    const rm = (m & 7n);
    if ((md === 3n)) {
      return 1n;
    } else {
      const sibP = al_bool((rm === 4n));
      const base = ((al_truthy(sibP) && (al_wrap((j + 1n)) < end)) ? (al_at(s, al_wrap((j + 1n))) & 7n) : -1n);
      const disp = ((md === 1n) ? 1n : ((md === 2n) ? 4n : ((rm === 5n) ? 4n : ((al_truthy(sibP) && (base === 5n)) ? 4n : 0n))));
      const n = al_wrap((1n + al_wrap(((al_truthy(sibP) ? 1n : 0n) + disp))));
      if ((al_wrap((j + n)) > end)) {
        return -1n;
      } else {
        return n;
      }
    }
  }
}

/**
 * Immediate byte count for immediate kind `ik` under prefix flags `fl` (1 = `66`, 2 = `67`), REX byte `rex` and
 * ModRM reg field `reg` (only the `F6`/`F7` group depends on it).
 */
export function xaDwcImmSize(ik: unknown, op: unknown, fl: unknown, rex: unknown, reg: unknown): unknown {
  if ((ik === 0n)) {
    return 0n;
  } else if ((ik === 1n)) {
    return 1n;
  } else if ((ik === 2n)) {
    if (((fl & 1n) === 0n)) {
      return 4n;
    } else {
      return 2n;
    }
  } else if ((ik === 3n)) {
    return 2n;
  } else if ((ik === 4n)) {
    if ((!((rex & 8n) === 0n))) {
      return 8n;
    } else if ((!((fl & 1n) === 0n))) {
      return 2n;
    } else {
      return 4n;
    }
  } else if ((ik === 5n)) {
    if (((fl & 2n) === 0n)) {
      return 8n;
    } else {
      return 4n;
    }
  } else if ((ik === 6n)) {
    return 3n;
  } else if ((reg >= 2n)) {
    return 0n;
  } else if ((op === 246n)) {
    return 1n;
  } else if (((fl & 1n) === 0n)) {
    return 4n;
  } else {
    return 2n;
  }
}

/** ModRM reg field extended by REX.R. */
export function xaDwcMreg(m: unknown, rex: unknown): unknown {
  return (((m >> 3n) & 7n) | (((rex & 4n) === 0n) ? 0n : 8n));
}

/** ModRM rm field extended by REX.B. */
export function xaDwcMrm(m: unknown, rex: unknown): unknown {
  return ((m & 7n) | (((rex & 1n) === 0n) ? 0n : 8n));
}

/**
 * Clobber mask (1 = rsp, 2 = rbp) of a write to register `r`; an 8-bit write without any REX prefix names
 * AH/CH rather than SPL/BPL and clobbers neither.
 */
export function xaDwcDestMask(r: unknown, is8: unknown, rex: unknown): unknown {
  if ((al_truthy(is8) && (rex === 0n))) {
    return 0n;
  } else if ((r === 4n)) {
    return 1n;
  } else if ((r === 5n)) {
    return 2n;
  } else {
    return 0n;
  }
}

/** Clobber mask of a write to the ModRM rm operand: only a register operand (mod 3) is a register write. */
export function xaDwcRmDestMask(m: unknown, rex: unknown, is8: unknown): unknown {
  if (((m >> 6n) === 3n)) {
    return xaDwcDestMask(xaDwcMrm(m, rex), is8, rex);
  } else {
    return 0n;
  }
}

/** Packed record for an instruction whose only frame effect is the clobber `mask`. */
export function xaDwcClobber(len_2: unknown, mask: unknown): unknown {
  if ((mask === 0n)) {
    return xaDwcPk(len_2, 0n, 0n);
  } else {
    return xaDwcPk(len_2, al_wrap((12n + mask)), 0n);
  }
}

/**
 * Classify the `81`/`83` group (and `80`/`82` on byte registers): 64-bit `sub`/`add rsp, imm` are tracked (the
 * immediate at `k` has `isz` bytes), a compare writes nothing and every other register write to rsp or rbp is a
 * clobber.
 */
export function xaDwcClsGrp1(s: unknown, k: unknown, isz: unknown, len_2: unknown, op: unknown, m: unknown, rex: unknown): unknown {
  const reg = ((m >> 3n) & 7n);
  const is8 = (al_bool((op === 128n)) || al_bool((op === 130n)));
  const rsp64 = (
    al_bool(((m >> 6n) === 3n)) &&
    (al_bool((xaDwcMrm(m, rex) === 4n)) && al_bool((!((rex & 8n) === 0n))))
  );
  if ((reg === 7n)) {
    return xaDwcPk(len_2, 0n, 0n);
  } else if ((al_truthy(rsp64) && (!al_truthy(is8)) && (reg === 5n))) {
    return xaDwcPk(len_2, 3n, xaDwcSimm(s, k, isz));
  } else if ((al_truthy(rsp64) && (!al_truthy(is8)) && (reg === 0n))) {
    return xaDwcPk(len_2, 4n, xaDwcSimm(s, k, isz));
  } else {
    return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, is8));
  }
}

/**
 * Classify `89`/`8B` register moves: `mov rbp, rsp` and `mov rsp, rbp` (64-bit) are tracked; any other write to
 * rsp or rbp is a clobber. `dst` and `src` are the REX-extended destination and source registers.
 */
export function xaDwcClsMov(len_2: unknown, m: unknown, rex: unknown, dst: unknown, src: unknown): unknown {
  if ((((m >> 6n) === 3n) && (!((rex & 8n) === 0n)) && (dst === 5n) && (src === 4n))) {
    return xaDwcPk(len_2, 5n, 0n);
  } else if ((((m >> 6n) === 3n) && (!((rex & 8n) === 0n)) && (dst === 4n) && (src === 5n))) {
    return xaDwcPk(len_2, 6n, 0n);
  } else {
    return xaDwcClobber(len_2, xaDwcDestMask(dst, null, rex));
  }
}

/**
 * Classify an `89` store to memory: a 64-bit `mov [rbp-d], reg` of a callee-saved register to an 8-byte slot (a raw
 * frame's save, kind 23 with arg `reg + 32 * d`) is tracked; any other store writes no register.
 */
export function xaDwcClsStore(s: unknown, j: unknown, len_2: unknown, m: unknown, rex: unknown): unknown {
  const src = xaDwcMreg(m, rex);
  const d = al_wrap((0n - xaDwcMemDisp(s, j)));
  if (((!((rex & 8n) === 0n)) &&
    al_truthy(xaDwcMemRbpP(s, j, rex)) &&
    al_truthy(xaDwcCsRegP(src)) &&
    (d > 0n) &&
    ((d & 7n) === 0n))) {
    return xaDwcPk(len_2, 23n, al_wrap((src + al_wrap((32n * d)))));
  } else {
    return xaDwcPk(len_2, 0n, 0n);
  }
}

/** Displacement of the memory operand whose ModRM byte is at `j` (0 when it has none). */
export function xaDwcMemDisp(s: unknown, j: unknown): unknown {
  const m = al_at(s, j);
  const md = (m >> 6n);
  const at = (((m & 7n) === 4n) ? al_wrap((j + 2n)) : al_wrap((j + 1n)));
  if ((md === 1n)) {
    return xaDwcSimm(s, at, 1n);
  } else if ((md === 2n)) {
    return xaDwcSimm(s, at, 4n);
  } else {
    return 0n;
  }
}

/** True when the ModRM memory operand at `j` is exactly `[rsp + disp]` (SIB base rsp, no index, no REX.B/X). */
export function xaDwcMemRspP(s: unknown, j: unknown, rex: unknown): unknown {
  const m = al_at(s, j);
  return (
    (!((m >> 6n) === 3n))
      ? (
        ((m & 7n) === 4n)
          ? (
            ((rex & 3n) === 0n)
              ? (() => {
                const sib = al_at(s, al_wrap((j + 1n)));
                return (al_bool(((sib & 7n) === 4n)) && al_bool((((sib >> 3n) & 7n) === 4n)));
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** True when the ModRM memory operand at `j` is exactly `[rbp + disp8/32]` (no SIB, no REX.B). */
export function xaDwcMemRbpP(s: unknown, j: unknown, rex: unknown): unknown {
  const m = al_at(s, j);
  const md = (m >> 6n);
  return (
    (al_bool((md === 1n)) || al_bool((md === 2n))) &&
    (al_bool(((m & 7n) === 5n)) && al_bool(((rex & 1n) === 0n)))
  );
}

/**
 * Classify `lea`: `lea rsp, [rbp+d]`, `lea rsp, [rsp+d]` and `lea rbp, [rsp+d]` (64-bit) are tracked; any other
 * `lea` into rsp or rbp is a clobber.
 */
export function xaDwcClsLea(s: unknown, j: unknown, len_2: unknown, m: unknown, rex: unknown): unknown {
  const dst = xaDwcMreg(m, rex);
  const w = al_bool((!((rex & 8n) === 0n)));
  if ((al_truthy(w) && (dst === 4n) && al_truthy(xaDwcMemRbpP(s, j, rex)))) {
    return xaDwcPk(len_2, 16n, xaDwcMemDisp(s, j));
  } else if ((al_truthy(w) && (dst === 4n) && al_truthy(xaDwcMemRspP(s, j, rex)))) {
    const d = xaDwcMemDisp(s, j);
    if ((d < 0n)) {
      return xaDwcPk(len_2, 3n, al_wrap((0n - d)));
    } else {
      return xaDwcPk(len_2, 4n, d);
    }
  } else if ((al_truthy(w) && (dst === 5n) && al_truthy(xaDwcMemRspP(s, j, rex)))) {
    return xaDwcPk(len_2, 17n, xaDwcMemDisp(s, j));
  } else {
    return xaDwcClobber(len_2, xaDwcDestMask(dst, null, rex));
  }
}

/**
 * Classify the one-byte ALU block `00`-`3F` (low three bits: 0/1 store to r/m, 2/3 load into reg, 4/5 AL/eAX
 * immediate); `cmp` (row 7) writes nothing.
 */
export function xaDwcClsAlu(len_2: unknown, op: unknown, m: unknown, rex: unknown): unknown {
  const lo = (op & 7n);
  if (((op >> 3n) === 7n)) {
    return xaDwcPk(len_2, 0n, 0n);
  } else if ((lo === 0n)) {
    return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, true));
  } else if ((lo === 1n)) {
    return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, null));
  } else if ((lo === 2n)) {
    return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), true, rex));
  } else if ((lo === 3n)) {
    return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), null, rex));
  } else {
    return xaDwcPk(len_2, 0n, 0n);
  }
}

/** Classify the `FF` group: inc/dec, near/far call, near/far indirect jump and push. */
export function xaDwcClsFf(len_2: unknown, m: unknown, rex: unknown): unknown {
  const reg = ((m >> 3n) & 7n);
  if ((reg <= 1n)) {
    return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, null));
  } else if ((reg <= 3n)) {
    return xaDwcPk(len_2, 18n, xaDwcNoTarget());
  } else if ((reg <= 5n)) {
    return xaDwcPk(len_2, 11n, 0n);
  } else if ((reg === 6n)) {
    return xaDwcPk(len_2, 1n, 16n);
  } else {
    return xaDwcPk(len_2, 0n, 0n);
  }
}

/** Classify one-byte opcodes `40`-`9F` that need special handling (push/pop, jcc, group 1, moves, lea, xchg). */
export function xaDwcCls1bMid(s: unknown, j: unknown, k: unknown, isz: unknown, len_2: unknown, op: unknown, m: unknown, rex: unknown): unknown {
  if (((op >= 80n) && (op <= 87n))) {
    return xaDwcPk(len_2, 1n, ((op & 7n) | (((rex & 1n) === 0n) ? 0n : 8n)));
  } else if (((op >= 88n) && (op <= 95n))) {
    return xaDwcPk(len_2, 2n, ((op & 7n) | (((rex & 1n) === 0n) ? 0n : 8n)));
  } else if (((op === 99n) || (op === 105n) || (op === 107n))) {
    return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), null, rex));
  } else if (((op === 104n) || (op === 106n))) {
    return xaDwcPk(len_2, 1n, 16n);
  } else if (((op >= 112n) && (op <= 127n))) {
    return xaDwcPk(len_2, 10n, xaDwcSimm(s, k, isz));
  } else if (((op >= 128n) && (op <= 131n))) {
    return xaDwcClsGrp1(s, k, isz, len_2, op, m, rex);
  } else if (((op === 134n) || (op === 135n))) {
    return xaDwcClobber(len_2, (xaDwcDestMask(xaDwcMreg(m, rex), al_bool((op === 134n)), rex) | xaDwcRmDestMask(m, rex, al_bool((op === 134n)))));
  } else if ((op === 136n)) {
    return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, true));
  } else if ((op === 137n)) {
    if (((m >> 6n) === 3n)) {
      return xaDwcClsMov(len_2, m, rex, xaDwcMrm(m, rex), xaDwcMreg(m, rex));
    } else {
      return xaDwcClsStore(s, j, len_2, m, rex);
    }
  } else if ((op === 138n)) {
    return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), true, rex));
  } else if ((op === 139n)) {
    return xaDwcClsMov(len_2, m, rex, xaDwcMreg(m, rex), (((m >> 6n) === 3n) ? xaDwcMrm(m, rex) : -1n));
  } else if ((op === 140n)) {
    return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, null));
  } else if ((op === 141n)) {
    return xaDwcClsLea(s, j, len_2, m, rex);
  } else if ((op === 143n)) {
    if (((m >> 6n) === 3n)) {
      return xaDwcPk(len_2, 2n, xaDwcMrm(m, rex));
    } else {
      return xaDwcPk(len_2, 2n, 16n);
    }
  } else if (((op >= 145n) && (op <= 151n))) {
    return xaDwcClobber(len_2, xaDwcDestMask(((op & 7n) | (((rex & 1n) === 0n) ? 0n : 8n)), null, rex));
  } else if ((op === 144n)) {
    return xaDwcClobber(len_2, (((rex & 1n) === 0n) ? 0n : xaDwcDestMask(8n, null, rex)));
  } else if ((op === 156n)) {
    return xaDwcPk(len_2, 1n, 16n);
  } else if ((op === 157n)) {
    return xaDwcPk(len_2, 2n, 16n);
  } else {
    return xaDwcPk(len_2, 0n, 0n);
  }
}

/**
 * Classify one-byte opcodes `A0`-`FF`: moves of immediates, shifts, returns, `leave`, traps, relative
 * calls/jumps and the `F6`/`F7`/`FE`/`FF` groups.
 */
export function xaDwcCls1bHi(s: unknown, k: unknown, isz: unknown, len_2: unknown, op: unknown, m: unknown, rex: unknown): unknown {
  if (((op >= 176n) && (op <= 183n))) {
    return xaDwcClobber(len_2, xaDwcDestMask(((op & 7n) | (((rex & 1n) === 0n) ? 0n : 8n)), true, rex));
  } else if (((op >= 184n) && (op <= 191n))) {
    return xaDwcClobber(len_2, xaDwcDestMask(((op & 7n) | (((rex & 1n) === 0n) ? 0n : 8n)), null, rex));
  } else if (((op === 192n) || (op === 208n) || (op === 210n) || (op === 198n))) {
    return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, true));
  } else if (((op === 193n) || (op === 209n) || (op === 211n) || (op === 199n))) {
    return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, null));
  } else if (((op === 194n) || (op === 195n) || (op === 202n) || (op === 203n))) {
    return xaDwcPk(len_2, 8n, 0n);
  } else if ((op === 200n)) {
    return xaDwcPk(len_2, 15n, 0n);
  } else if ((op === 201n)) {
    return xaDwcPk(len_2, 7n, 0n);
  } else if (((op === 204n) || (op === 244n))) {
    return xaDwcPk(len_2, 12n, 0n);
  } else if (((op >= 224n) && (op <= 227n))) {
    return xaDwcPk(len_2, 10n, xaDwcSimm(s, k, isz));
  } else if ((op === 232n)) {
    return xaDwcPk(len_2, 18n, xaDwcSimm(s, k, isz));
  } else if (((op === 233n) || (op === 235n))) {
    return xaDwcPk(len_2, 9n, xaDwcSimm(s, k, isz));
  } else if (((op === 246n) || (op === 247n))) {
    const reg = ((m >> 3n) & 7n);
    if (((reg === 2n) || (reg === 3n))) {
      return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, al_bool((op === 246n))));
    } else {
      return xaDwcPk(len_2, 0n, 0n);
    }
  } else if ((op === 254n)) {
    if ((((m >> 3n) & 7n) <= 1n)) {
      return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, true));
    } else {
      return xaDwcPk(len_2, 0n, 0n);
    }
  } else if ((op === 255n)) {
    return xaDwcClsFf(len_2, m, rex);
  } else {
    return xaDwcPk(len_2, 0n, 0n);
  }
}

/**
 * Classify a decoded one-byte-map instruction: `j` is the ModRM offset (or -1), `k` the offset of its `isz`-byte
 * immediate.
 */
export function xaDwcCls1b(s: unknown, j: unknown, k: unknown, isz: unknown, len_2: unknown, op: unknown, rex: unknown): unknown {
  const m = ((j < 0n) ? 0n : al_at(s, j));
  if ((op < 64n)) {
    if ((j < 0n)) {
      return xaDwcPk(len_2, 0n, 0n);
    } else {
      return xaDwcClsAlu(len_2, op, m, rex);
    }
  } else if ((op < 160n)) {
    return xaDwcCls1bMid(s, j, k, isz, len_2, op, m, rex);
  } else {
    return xaDwcCls1bHi(s, k, isz, len_2, op, m, rex);
  }
}

/**
 * Classify a two-byte (`0F xx`) instruction whose immediate (if any) has `isz` bytes at `k`; vector operations never
 * write a general-purpose register except the listed move-mask, extract and convert-to-integer forms.
 */
export function xaDwcCls0f(s: unknown, k: unknown, isz: unknown, len_2: unknown, op: unknown, m: unknown, rex: unknown, fl: unknown): unknown {
  if ((op === 11n)) {
    return xaDwcPk(len_2, 12n, 0n);
  } else if (((op >= 128n) && (op <= 143n))) {
    return xaDwcPk(len_2, 10n, xaDwcSimm(s, k, isz));
  } else if (((op === 160n) || (op === 168n))) {
    return xaDwcPk(len_2, 1n, 16n);
  } else if (((op === 161n) || (op === 169n))) {
    return xaDwcPk(len_2, 2n, 16n);
  } else if (((op >= 200n) && (op <= 207n))) {
    return xaDwcClobber(len_2, xaDwcDestMask(((op & 7n) | (((rex & 1n) === 0n) ? 0n : 8n)), null, rex));
  } else if (((op >= 144n) && (op <= 159n))) {
    return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, true));
  } else if ((((op >= 64n) && (op <= 79n)) ||
    (op === 175n) ||
    (op === 182n) ||
    (op === 183n) ||
    (op === 190n) ||
    (op === 191n) ||
    (op === 184n) ||
    (op === 188n) ||
    (op === 189n) ||
    (op === 80n) ||
    (op === 197n) ||
    (op === 215n) ||
    (op === 44n) ||
    (op === 45n))) {
    return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), null, rex));
  } else if (((op === 171n) ||
    (op === 179n) ||
    (op === 187n) ||
    (op === 164n) ||
    (op === 165n) ||
    (op === 172n) ||
    (op === 173n) ||
    (op === 176n) ||
    (op === 177n))) {
    return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, al_bool((op === 176n))));
  } else if ((op === 186n)) {
    if ((((m >> 3n) & 7n) >= 5n)) {
      return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, null));
    } else {
      return xaDwcPk(len_2, 0n, 0n);
    }
  } else if (((op === 192n) || (op === 193n))) {
    return xaDwcClobber(len_2, (xaDwcDestMask(xaDwcMreg(m, rex), al_bool((op === 192n)), rex) | xaDwcRmDestMask(m, rex, al_bool((op === 192n)))));
  } else if ((op === 126n)) {
    if (((fl & 4n) === 0n)) {
      return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, null));
    } else {
      return xaDwcPk(len_2, 0n, 0n);
    }
  } else {
    return xaDwcPk(len_2, 0n, 0n);
  }
}

/**
 * Classify a VEX/EVEX-encoded instruction of opcode map `mp` (1 = 0F, 2 = 0F38, 3 = 0F3A): the move-mask,
 * extract and BMI forms write general-purpose registers (`vv` is the decoded VEX.vvvv register).
 */
export function xaDwcClsVex(len_2: unknown, mp: unknown, op: unknown, m: unknown, rex: unknown, pp: unknown, vv: unknown): unknown {
  if (((mp === 1n) && (op === 126n) && (!(pp === 2n)))) {
    return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, null));
  } else if (((mp === 1n) && ((op === 80n) || (op === 197n) || (op === 215n) || (op === 147n)))) {
    return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), null, rex));
  } else if (((mp === 2n) && (op === 243n))) {
    return xaDwcClobber(len_2, xaDwcDestMask(vv, null, rex));
  } else if (((mp === 2n) && (op === 246n))) {
    return xaDwcClobber(len_2, (xaDwcDestMask(xaDwcMreg(m, rex), null, rex) | xaDwcDestMask(vv, null, rex)));
  } else if (((mp === 2n) && ((op === 242n) || (op === 245n) || (op === 247n)))) {
    return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), null, rex));
  } else if (((mp === 3n) && (op >= 20n) && (op <= 23n))) {
    return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, null));
  } else if (((mp === 3n) && (op === 240n))) {
    return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), null, rex));
  } else {
    return xaDwcPk(len_2, 0n, 0n);
  }
}

/** Decode a one-byte-map instruction whose opcode is at `i` (instruction start `st`). */
export function xaDwcDec1b(s: unknown, st: unknown, i: unknown, end: unknown, fl: unknown, rex: unknown): unknown {
  const op = al_at(s, i);
  const code = al_wrap((al_at(xaDwcOp1Tbl(), op) - 48n));
  const j = al_wrap((i + 1n));
  if (((code & 1n) === 0n)) {
    const isz = xaDwcImmSize((code >> 1n), op, fl, rex, 0n);
    const e = al_wrap((j + isz));
    if ((e > end)) {
      return 0n;
    } else {
      return xaDwcCls1b(s, -1n, j, isz, al_wrap((e - st)), op, rex);
    }
  } else {
    const msz = xaDwcModrmSize(s, j, end);
    if ((msz < 0n)) {
      return 0n;
    } else {
      const k = al_wrap((j + msz));
      const isz = xaDwcImmSize((code >> 1n), op, fl, rex, ((al_at(s, j) >> 3n) & 7n));
      const e = al_wrap((k + isz));
      if ((e > end)) {
        return 0n;
      } else {
        return xaDwcCls1b(s, j, k, isz, al_wrap((e - st)), op, rex);
      }
    }
  }
}

/** Decode a `0F 38` (no immediate) or `0F 3A` (imm8) instruction whose third opcode byte is at `i`. */
export function xaDwcDec0f3(s: unknown, st: unknown, i: unknown, end: unknown, rex: unknown, imm: unknown): unknown {
  const msz = xaDwcModrmSize(s, al_wrap((i + 1n)), end);
  if (((i >= end) || (msz < 0n))) {
    return 0n;
  } else {
    const op = al_at(s, i);
    const j = al_wrap((i + 1n));
    const m = al_at(s, j);
    const e = al_wrap((al_wrap((j + msz)) + imm));
    if ((e > end)) {
      return 0n;
    } else if (((imm === 0n) && ((op === 240n) || (op === 241n)))) {
      return xaDwcClobber(al_wrap((e - st)), xaDwcDestMask(xaDwcMreg(m, rex), null, rex));
    } else if (((imm === 1n) && (op >= 20n) && (op <= 23n))) {
      return xaDwcClobber(al_wrap((e - st)), xaDwcRmDestMask(m, rex, null));
    } else {
      return xaDwcPk(al_wrap((e - st)), 0n, 0n);
    }
  }
}

/** Decode a two-byte (`0F xx`) instruction whose second opcode byte is at `i`. */
export function xaDwcDec0f(s: unknown, st: unknown, i: unknown, end: unknown, fl: unknown, rex: unknown): unknown {
  if ((i >= end)) {
    return 0n;
  } else {
    const op = al_at(s, i);
    if ((op === 56n)) {
      return xaDwcDec0f3(s, st, al_wrap((i + 1n)), end, rex, 0n);
    } else if ((op === 58n)) {
      return xaDwcDec0f3(s, st, al_wrap((i + 1n)), end, rex, 1n);
    } else {
      const code = al_wrap((al_at(xaDwcOp2Tbl(), op) - 48n));
      const j = al_wrap((i + 1n));
      if (((code & 1n) === 0n)) {
        const isz = xaDwcImmSize((code >> 1n), op, fl, rex, 0n);
        const e = al_wrap((j + isz));
        if ((e > end)) {
          return 0n;
        } else {
          return xaDwcCls0f(s, j, isz, al_wrap((e - st)), op, 0n, rex, fl);
        }
      } else {
        const msz = xaDwcModrmSize(s, j, end);
        if ((msz < 0n)) {
          return 0n;
        } else {
          const k = al_wrap((j + msz));
          const isz = (((code >> 1n) === 1n) ? 1n : 0n);
          const e = al_wrap((k + isz));
          if ((e > end)) {
            return 0n;
          } else {
            return xaDwcCls0f(s, k, isz, al_wrap((e - st)), op, al_at(s, j), rex, fl);
          }
        }
      }
    }
  }
}

/**
 * True for a VEX/EVEX map-1 opcode that carries an imm8 (`pshuf*`/shift groups, `cmpps`, `pinsrw`, `pextrw`,
 * `shufps`).
 */
export function xaDwcVexImmP(mp: unknown, op: unknown): unknown {
  return (
    al_bool((mp === 3n)) ||
    (
      al_bool((mp === 1n)) &&
      (
        (al_bool((op >= 112n)) && al_bool((op <= 115n))) ||
        (
          al_bool((op === 194n)) ||
          (al_bool((op === 196n)) || (al_bool((op === 197n)) || al_bool((op === 198n))))
        )
      )
    )
  );
}

/** Decode the opcode, ModRM and immediate of a VEX/EVEX instruction once its prefix bytes end at `i`. */
export function xaDwcDecVexBody(s: unknown, st: unknown, i: unknown, end: unknown, rex: unknown, mp: unknown, pp: unknown, vv: unknown): unknown {
  if ((i >= end)) {
    return 0n;
  } else {
    const op = al_at(s, i);
    const j = al_wrap((i + 1n));
    if (((mp === 1n) && (op === 119n))) {
      return xaDwcPk(al_wrap((j - st)), 0n, 0n);
    } else {
      const msz = xaDwcModrmSize(s, j, end);
      if ((msz < 0n)) {
        return 0n;
      } else {
        const e = al_wrap((al_wrap((j + msz)) + (al_truthy(xaDwcVexImmP(mp, op)) ? 1n : 0n)));
        if ((e > end)) {
          return 0n;
        } else {
          return xaDwcClsVex(al_wrap((e - st)), mp, op, al_at(s, j), rex, pp, vv);
        }
      }
    }
  }
}

/** Decode a `C5` (2-byte VEX), `C4` (3-byte VEX) or `62` (EVEX) prefixed instruction whose escape byte is at `i`. */
export function xaDwcDecVex(s: unknown, st: unknown, i: unknown, end: unknown, b: unknown): unknown {
  if (((b === 197n) && (al_wrap((i + 1n)) < end))) {
    const p = al_at(s, al_wrap((i + 1n)));
    return xaDwcDecVexBody(s, st, al_wrap((i + 2n)), end, ((p >= 128n) ? 64n : 68n), 1n, (p & 3n), (((p >> 3n) & 15n) ^ 15n));
  } else if (((b === 196n) && (al_wrap((i + 2n)) < end))) {
    const p0 = al_at(s, al_wrap((i + 1n)));
    const p1 = al_at(s, al_wrap((i + 2n)));
    const rex = (64n | ((((p0 >> 5n) & 7n) ^ 7n) | ((p1 >= 128n) ? 8n : 0n)));
    return xaDwcDecVexBody(s, st, al_wrap((i + 3n)), end, rex, (p0 & 31n), (p1 & 3n), (((p1 >> 3n) & 15n) ^ 15n));
  } else if (((b === 98n) && (al_wrap((i + 3n)) < end))) {
    const p0 = al_at(s, al_wrap((i + 1n)));
    const p1 = al_at(s, al_wrap((i + 2n)));
    const rex = (64n | ((((p0 >> 5n) & 7n) ^ 7n) | ((p1 >= 128n) ? 8n : 0n)));
    return xaDwcDecVexBody(s, st, al_wrap((i + 4n)), end, rex, (p0 & 7n), (p1 & 3n), (((p1 >> 3n) & 15n) ^ 15n));
  } else {
    return 0n;
  }
}

/** True for a legacy prefix byte (lock, rep/repne, segment overrides, operand/address size). */
export function xaDwcLegacyPfxP(b: unknown): unknown {
  return (
    al_bool((b === 102n)) ||
    (
      al_bool((b === 103n)) ||
      (
        al_bool((b === 240n)) ||
        (
          al_bool((b === 242n)) ||
          (
            al_bool((b === 243n)) ||
            (
              al_bool((b === 38n)) ||
              (
                al_bool((b === 46n)) ||
                (
                  al_bool((b === 54n)) ||
                  (al_bool((b === 62n)) || (al_bool((b === 100n)) || al_bool((b === 101n))))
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
 * Consume legacy prefixes and an optional REX byte at `i`, then dispatch on the opcode map. Prefix flags `fl`:
 * 1 = `66`, 2 = `67`, 4 = `F3`, 8 = `F2`; a legacy prefix after REX voids the REX, as the processor does.
 */
export function xaDwcDecPfx(s: unknown, st: unknown, i: unknown, end: unknown, fl: unknown, rex: unknown): unknown {
  if (((i >= end) || (al_wrap((i - st)) > 14n))) {
    return 0n;
  } else {
    const b = al_at(s, i);
    if (al_truthy(xaDwcLegacyPfxP(b))) {
      return xaDwcDecPfx(s, st, al_wrap((i + 1n)), end, (fl | ((b === 102n) ? 1n : ((b === 103n) ? 2n : ((b === 243n) ? 4n : ((b === 242n) ? 8n : 0n))))), 0n);
    } else if (((b >= 64n) && (b <= 79n))) {
      return xaDwcDecPfx(s, st, al_wrap((i + 1n)), end, fl, b);
    } else if ((b === 15n)) {
      return xaDwcDec0f(s, st, al_wrap((i + 1n)), end, fl, rex);
    } else if (((b === 196n) || (b === 197n) || (b === 98n))) {
      if ((rex === 0n)) {
        return xaDwcDecVex(s, st, i, end, b);
      } else {
        return 0n;
      }
    } else {
      return xaDwcDec1b(s, st, i, end, fl, rex);
    }
  }
}

/**
 * Decode the instruction at offset `i` of `s` (never reading at or past `end`) into a packed record, or 0 when the
 * bytes are not a complete instruction.
 */
export function xaDwcDecode(s: unknown, i: unknown, end: unknown): unknown {
  return xaDwcDecPfx(s, i, i, end, 0n, 0n);
}

/** Clamp a stack/frame offset field to its 18-bit range (up to 256 KiB), mapping out-of-range to -1 (unknown). */
export function xaDwcStFld(x: unknown): unknown {
  if (((x < -1n) || (x > 262142n))) {
    return -1n;
  } else {
    return x;
  }
}

/** Clamp a caller-rbp save-slot field to its 16-bit range (up to 64 KiB), mapping out-of-range to -1 (unknown). */
export function xaDwcStSvFld(x: unknown): unknown {
  if (((x < -1n) || (x > 65534n))) {
    return -1n;
  } else {
    return x;
  }
}

/** Pack a strong frame state (`sp`: bits 0..17, `fp`: 18..35, `sv`: 36..51, `csm`: 52..57, `weak`: 58). */
export function xaDwcSt(sp: unknown, fp: unknown, sv: unknown): unknown {
  return al_wrap((al_wrap((al_wrap((xaDwcStFld(sp) + 1n)) + al_wrap((al_wrap((xaDwcStFld(fp) + 1n)) << 18n)))) + al_wrap((al_wrap((xaDwcStSvFld(sv) + 1n)) << 36n))));
}

/** CFA - rsp of a state, or -1. */
export function xaDwcStSp(st: unknown): unknown {
  return al_wrap(((st & 262143n) - 1n));
}

/** CFA - rbp of a state, or -1 when rbp is not the frame pointer. */
export function xaDwcStFp(st: unknown): unknown {
  return al_wrap((((st >> 18n) & 262143n) - 1n));
}

/** Caller-rbp save slot of a state (0 = in rbp, -1 = lost). */
export function xaDwcStSv(st: unknown): unknown {
  return al_wrap((((st >> 36n) & 65535n) - 1n));
}

/** True when a state reached its block only through a call's fall-through. */
export function xaDwcStWeakP(st: unknown): unknown {
  return al_bool((!((st & 288230376151711744n) === 0n)));
}

/** State without its weak bit (the saved callee-saved bitmask stays). */
export function xaDwcStStrip(st: unknown): unknown {
  return (st & 288230376151711743n);
}

/** 6-bit saved callee-saved register bitmask of state `st` (bits 0..4: rbx, r12..r15; bit 5: aggregate/AArch64). */
export function xaDwcStCsm(st: unknown): unknown {
  return ((st >> 52n) & 63n);
}

/** True when any callee-saved register of the function is in its save slot. */
export function xaDwcStCsP(st: unknown): unknown {
  return al_bool((!(xaDwcStCsm(st) === 0n)));
}

/** State `st` with callee-saved bitmask `m` (0..63). */
export function xaDwcStWithCsm(st: unknown, m: unknown): unknown {
  return ((st & 292733975779082239n) | al_wrap(((m & 63n) << 52n)));
}

/** State `st` with all callee-saved registers marked saved (`on`) or cleared. */
export function xaDwcStWithCs(st: unknown, on: unknown): unknown {
  return xaDwcStWithCsm(st, (al_truthy(on) ? 63n : 0n));
}

/** Weak copy of a state. */
export function xaDwcStWeak(st: unknown): unknown {
  return (st | 288230376151711744n);
}

/** Bit (1, 2, 4, 8, 16) for x86-64 callee-saved register `r` (rbx=3, r12..r15), or 0. */
export function xaDwcCsBit(r: unknown): unknown {
  if ((r === 3n)) {
    return 1n;
  } else if (((r >= 12n) && (r <= 15n))) {
    return al_wrap((1n << (al_wrap((r - 11n)) & 63n)));
  } else {
    return 0n;
  }
}

/** Function-entry state: CFA = rsp + 8 (return address on top), caller's rbp still in rbp. */
export function xaDwcStEntry(): unknown {
  return xaDwcSt(8n, -1n, 0n);
}

/** State inside an established `push rbp; mov rbp, rsp` frame (continuation labels entered with that frame live). */
export function xaDwcStFrame(): unknown {
  return xaDwcSt(-1n, 16n, 16n);
}

/**
 * State after a push: the return address moves 8 bytes further from rsp; a push of rbp while it still holds the
 * caller's value saves it in the new slot.
 */
export function xaDwcStPush(sp: unknown, fp: unknown, sv: unknown, r: unknown): unknown {
  const sp2 = ((sp < 0n) ? -1n : al_wrap((sp + 8n)));
  return xaDwcSt(sp2, fp, (((r === 5n) && (sv === 0n) && (sp2 > 0n)) ? sp2 : sv));
}

/**
 * State after a pop into register `r` (16 = memory/flags): popping the caller-rbp slot into rbp restores it;
 * any other pop into rbp ends the frame pointer, and a pop into rsp loses rsp.
 */
export function xaDwcStPop(sp: unknown, fp: unknown, sv: unknown, r: unknown): unknown {
  const sp2 = (((sp < 8n) || (r === 4n)) ? -1n : al_wrap((sp - 8n)));
  if ((!(r === 5n))) {
    return xaDwcSt(sp2, fp, sv);
  } else if (((sp >= 8n) && (sv === sp))) {
    return xaDwcSt(sp2, -1n, 0n);
  } else {
    return xaDwcSt(sp2, -1n, ((sv === 0n) ? -1n : sv));
  }
}

/**
 * Transfer one decoded instruction `pk` over a state; a weak state stays weak, so a path that only exists if a call
 * returns (such as the jump after a call to an error trap) never overrides a real edge. `a64` selects AArch64.
 */
export function xaDwcStep(st0: unknown, pk: unknown, a64: unknown): unknown {
  const r = xaDwcStepStrong(xaDwcStStrip(st0), pk, a64);
  if (al_truthy(xaDwcStWeakP(st0))) {
    return xaDwcStWeak(r);
  } else {
    return r;
  }
}

/**
 * AArch64 frame-record push `stp x29, x30, [sp, #-n]!`: sp moves `n` bytes further from the CFA and, while x29 still
 * holds the caller's value, the pair is saved at the new top (x29 there, x30 above it).
 */
export function xaDwcStPairPush(sp: unknown, fp: unknown, sv: unknown, n: unknown): unknown {
  const sp2 = ((sp < 0n) ? -1n : al_wrap((sp + n)));
  return xaDwcSt(sp2, fp, (((sv === 0n) && (sp2 > 0n)) ? sp2 : sv));
}

/**
 * AArch64 frame-record pop `ldp x29, x30, [sp], #n`: reloading the pair from its save slot restores it; any other
 * reload of x29 ends the frame pointer.
 */
export function xaDwcStPairPop(sp: unknown, fp: unknown, sv: unknown, n: unknown): unknown {
  const sp2 = ((sp < n) ? -1n : al_wrap((sp - n)));
  if (((sp >= n) && (sv === sp))) {
    return xaDwcSt(sp2, -1n, 0n);
  } else {
    return xaDwcSt(sp2, -1n, ((sv === 0n) ? -1n : sv));
  }
}

/**
 * AArch64 nested call-bracket pop `ldp x29, x30, [sp], #n` closing a verified `stp x29, x30, [sp, #-n]!; bl; ldp`:
 * when it closes the outermost frame push (`sv == sp`), restore as a normal epilogue pop; inside an existing frame
 * (`sv != sp`), pop `sp` back by `n` while preserving `fp` and `sv` (the pushed `x29` was restored unchanged).
 */
export function xaDwcStPairPopNested(sp: unknown, fp: unknown, sv: unknown, n: unknown): unknown {
  const sp2 = ((sp < n) ? -1n : al_wrap((sp - n)));
  if (((sp >= n) && (sv === sp))) {
    return xaDwcSt(sp2, -1n, 0n);
  } else {
    return xaDwcSt(sp2, fp, sv);
  }
}

/**
 * Transfer one decoded instruction `pk` over a strong state: the frame fields, then the saved callee-saved bitmask
 * (`k=21/25` sets all, `k=26` sets the pushed register's bit, rsp-frame `pop cs-reg` clears only that register's bit,
 * and frame teardowns clear all).
 */
export function xaDwcStepStrong(st: unknown, pk: unknown, a64: unknown): unknown {
  const k = xaDwcPkKind(pk);
  const a = xaDwcPkArg(pk);
  const r = xaDwcStepFrame(st, pk, a64);
  const cm = xaDwcStCsm(st);
  if ((k === 26n)) {
    return xaDwcStWithCsm(r, (cm | xaDwcCsBit(a)));
  } else if (((k === 21n) || (k === 25n))) {
    return xaDwcStWithCsm(r, 63n);
  } else if (((k === 6n) ||
    (k === 7n) ||
    (k === 14n) ||
    (k === 15n) ||
    (k === 20n) ||
    ((k === 22n) && (xaDwcStSv(r) === 0n)) ||
    ((k === 2n) && (a === 5n)))) {
    return xaDwcStWithCsm(r, 0n);
  } else if (((!al_truthy(a64)) && (xaDwcStFp(st) < 0n) && (k === 2n) && (!(xaDwcCsBit(a) === 0n)))) {
    return xaDwcStWithCsm(r, (cm & al_wrap((63n - xaDwcCsBit(a)))));
  } else {
    return xaDwcStWithCsm(r, cm);
  }
}

/**
 * Frame fields after one decoded instruction `pk`. On AArch64 a call while x30 still holds the return address
 * overwrites it, so the pair's rule is lost; kind 21 on AArch64 is a frame-slot store (sp unchanged).
 */
export function xaDwcStepFrame(st: unknown, pk: unknown, a64: unknown): unknown {
  const a = xaDwcPkArg(pk);
  const sp = xaDwcStSp(st);
  const fp = xaDwcStFp(st);
  const sv = xaDwcStSv(st);
  const lost = ((sv === 0n) ? -1n : sv);
  switch (xaDwcPkKind(pk)) {
    case 1n:
    {
      return xaDwcStPush(sp, fp, sv, a);
    }
    case 21n:
    {
      if (al_truthy(a64)) {
        return st;
      } else {
        return xaDwcStPush(sp, fp, sv, a);
      }
    }
    case 26n:
    {
      return xaDwcStPush(sp, fp, sv, a);
    }
    case 2n:
    {
      return xaDwcStPop(sp, fp, sv, a);
    }
    case 3n:
    {
      return xaDwcSt(((sp < 0n) ? -1n : al_wrap((sp + a))), fp, sv);
    }
    case 4n:
    {
      return xaDwcSt((((sp < 0n) || (sp < a)) ? -1n : al_wrap((sp - a))), fp, sv);
    }
    case 5n:
    {
      return xaDwcSt(sp, sp, lost);
    }
    case 6n:
    {
      return xaDwcSt(fp, fp, sv);
    }
    case 7n:
    {
      return xaDwcStPop(fp, fp, sv, 5n);
    }
    case 13n:
    {
      return xaDwcSt(-1n, fp, sv);
    }
    case 14n:
    {
      return xaDwcSt(sp, -1n, lost);
    }
    case 15n:
    {
      return xaDwcSt(-1n, -1n, lost);
    }
    case 16n:
    {
      return xaDwcSt(((fp < 0n) ? -1n : al_wrap((fp - a))), fp, sv);
    }
    case 17n:
    {
      return xaDwcSt(sp, ((sp < 0n) ? -1n : al_wrap((sp - a))), lost);
    }
    case 18n:
    {
      if ((al_truthy(a64) && (sv === 0n))) {
        return xaDwcSt(sp, fp, -1n);
      } else {
        return st;
      }
    }
    case 19n:
    {
      return xaDwcStPairPush(sp, fp, sv, a);
    }
    case 20n:
    {
      return xaDwcStPairPop(sp, fp, sv, a);
    }
    case 22n:
    {
      return xaDwcStPairPopNested(sp, fp, sv, a);
    }
    default:
    {
      return st;
    }
  }
}

/** True for an instruction kind after which execution never falls through (return, jump, trap). */
export function xaDwcPathEndP(kind: unknown): unknown {
  return (
    al_bool((kind === 8n)) ||
    (al_bool((kind === 9n)) || (al_bool((kind === 11n)) || al_bool((kind === 12n))))
  );
}

/**
 * Field-wise meet of two strong states: each of sp, fp and the rbp save slot survives only where both agree, so
 * two paths that differ only in a hidden rsp offset still share an rbp-based CFA.
 */
export function xaDwcMeet(a: unknown, b: unknown): unknown {
  const sp = xaDwcStSp(a);
  const fp = xaDwcStFp(a);
  const sv = xaDwcStSv(a);
  return xaDwcStWithCsm(xaDwcSt(((sp === xaDwcStSp(b)) ? sp : -1n), ((fp === xaDwcStFp(b)) ? fp : -1n), ((sv === xaDwcStSv(b)) ? sv : -1n)), (xaDwcStCsm(a) & xaDwcStCsm(b)));
}

/**
 * Join an incoming state into a block's state (-1 = none yet): a weak state never overrides a strong one, a strong
 * one replaces a weak one, and two states of equal strength meet field-wise.
 */
export function xaDwcMerge(old: unknown, new_: unknown): unknown {
  const ow = xaDwcStWeakP(old);
  const nw = xaDwcStWeakP(new_);
  if ((old < 0n)) {
    return new_;
  } else if ((al_truthy(nw) && (!al_truthy(ow)))) {
    return old;
  } else if ((al_truthy(ow) && (!al_truthy(nw)))) {
    return new_;
  } else if (al_truthy(ow)) {
    return xaDwcStWeak(xaDwcMeet(xaDwcStStrip(old), xaDwcStStrip(new_)));
  } else {
    return xaDwcMeet(old, new_);
  }
}

/**
 * Decode `[i, end)` of `s`, collecting the non-plain instructions as reversed `(rel . pk)` events (offsets
 * relative to `base`). Returns `(ok . events)`: ok is false when a byte sequence does not decode or the last
 * instruction overruns `end`.
 */
export function xaDwcFnDecode(s: unknown, i: unknown, end: unknown, base: unknown, evs: unknown, a64: unknown): unknown {
  if ((i >= end)) {
    return cons(al_bool((i === end)), evs);
  } else {
    const pk = (al_truthy(a64) ? xaDwaDecode(s, i, end) : xaDwcDecode(s, i, end));
    if ((pk === 0n)) {
      return cons(null, evs);
    } else {
      return xaDwcFnDecode(s, al_wrap((i + xaDwcPkLen(pk))), end, base, ((xaDwcPkKind(pk) === 0n) ? evs : cons(cons(al_wrap((i - base)), pk), evs)), a64);
    }
  }
}

/**
 * True when every offset of the ascending list `tgts` (relative to `base`) is the start of an instruction of
 * `[i, end)`: re-decodes the function, so a branch into the middle of an instruction (a desynchronised decode)
 * is caught.
 */
export function xaDwcFnCheckTargets(s: unknown, i: unknown, end: unknown, base: unknown, tgts: unknown, a64: unknown): unknown {
  if ((tgts === null)) {
    return true;
  } else if ((head(tgts) < al_wrap((i - base)))) {
    return null;
  } else if ((head(tgts) === al_wrap((i - base)))) {
    return xaDwcFnCheckTargets(s, i, end, base, tail(tgts), a64);
  } else if ((i >= end)) {
    return null;
  } else {
    const pk = (al_truthy(a64) ? xaDwaDecode(s, i, end) : xaDwcDecode(s, i, end));
    if ((pk === 0n)) {
      return null;
    } else {
      return xaDwcFnCheckTargets(s, al_wrap((i + xaDwcPkLen(pk))), end, base, tgts, a64);
    }
  }
}

/**
 * Internal target of a jump, conditional jump or direct call event, or -1 for any other event or a target outside
 * `[0, fnlen)`. A call with displacement 0 (or -4 on AArch64, where unrelocated `bl`/`b` has imm26 = 0) is an
 * unrelocated reference to another section or symbol in an object file, never a local subroutine.
 */
export function xaDwcEvTarget(ev: unknown, fnlen: unknown, a64: unknown): unknown {
  const k = xaDwcPkKind(tail(ev));
  const a = xaDwcPkArg(tail(ev));
  if ((((k === 9n) && (!(al_truthy(a64) && (a === -4n)))) ||
    (k === 10n) ||
    ((k === 18n) && (!(a === 0n)) && (!(al_truthy(a64) && (a === -4n)))))) {
    const t2 = al_wrap((al_wrap((head(ev) + xaDwcPkLen(tail(ev)))) + a));
    if (((t2 >= 0n) && (t2 < fnlen))) {
      return t2;
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

/** Internal targets of the (forward) events, unsorted. */
export function xaDwcFnTargets(evs: unknown, fnlen: unknown, acc: unknown, a64: unknown): unknown {
  if ((evs === null)) {
    return acc;
  } else {
    const tg = xaDwcEvTarget(head(evs), fnlen, a64);
    return xaDwcFnTargets(tail(evs), fnlen, ((tg < 0n) ? acc : cons(tg, acc)), a64);
  }
}

/** Ascending block-start offsets contributed by the (forward) events: each event and the instruction after it. */
export function xaDwcEvPoints(evs: unknown, fnlen: unknown, acc: unknown): unknown {
  if ((evs === null)) {
    return reverse(acc);
  } else {
    const ev = head(evs);
    const nxt = al_wrap((head(ev) + xaDwcPkLen(tail(ev))));
    return xaDwcEvPoints(tail(evs), fnlen, ((nxt < fnlen) ? cons(nxt, cons(head(ev), acc)) : cons(head(ev), acc)));
  }
}

/** Merge two ascending integer lists onto a reversed accumulator, returning the merged ascending list. */
export function xaDwcMergeAsc(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaDwcRevOnto(acc, b);
  } else if ((b === null)) {
    return xaDwcRevOnto(acc, a);
  } else if ((head(b) < head(a))) {
    return xaDwcMergeAsc(a, tail(b), cons(head(b), acc));
  } else {
    return xaDwcMergeAsc(tail(a), b, cons(head(a), acc));
  }
}

/** Prepend the reverse of `rev` onto `tail`. */
export function xaDwcRevOnto(rev: unknown, tail_2: unknown): unknown {
  if ((rev === null)) {
    return tail_2;
  } else {
    return xaDwcRevOnto(tail(rev), cons(head(rev), tail_2));
  }
}

/** One pairwise merge pass over a list of ascending runs. */
export function xaDwcMergePass(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaDwcMergePass(tail(tail(runs)), cons(xaDwcMergeAsc(head(runs), head(tail(runs)), null), acc));
  }
}

/** Merge passes until one run remains. */
export function xaDwcMergeRuns(runs: unknown): unknown {
  if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaDwcMergeRuns(xaDwcMergePass(runs, null));
  }
}

/** Split an integer list into ascending runs (one element each when out of order), in order. */
export function xaDwcRuns(xs: unknown, cur: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(((cur === null) ? acc : cons(reverse(cur), acc)));
  } else if (((cur === null) || (head(xs) >= head(cur)))) {
    return xaDwcRuns(tail(xs), cons(head(xs), cur), acc);
  } else {
    return xaDwcRuns(tail(xs), [head(xs)], cons(reverse(cur), acc));
  }
}

/** Ascending merge sort of an integer list (bottom-up over natural runs, tail-recursive throughout). */
export function xaDwcIsort(xs: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    return xaDwcMergeRuns(xaDwcRuns(xs, null, null));
  }
}

/** Drop adjacent duplicates of an ascending integer list. */
export function xaDwcDedup(xs: unknown, prev: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((head(xs) === prev)) {
    return xaDwcDedup(tail(xs), prev, acc);
  } else {
    return xaDwcDedup(tail(xs), head(xs), cons(head(xs), acc));
  }
}

/**
 * Join a block's fall-through state `cur` (-1 after a path end) with the state branches recorded for it (`pd`,
 * or nil); -1 when neither exists.
 */
export function xaDwcJoinIn(cur: unknown, pd: unknown): unknown {
  if (((cur < 0n) && (pd === null))) {
    return -1n;
  } else if ((cur < 0n)) {
    return pd;
  } else if ((pd === null)) {
    return cur;
  } else {
    return xaDwcMerge(cur, pd);
  }
}

/**
 * Record the state flowing along an event's internal edge into `pending` (target -> joined state); returns
 * `(pending . changed-behind)`, where changed-behind is true when a target at or before `p` (already visited in
 * this sweep) received new information. An internal call's edge carries the callee's entry state, x86-64's
 * (return address pushed) or AArch64's (`a64`: return address in x30, nothing pushed).
 */
export function xaDwcRecordEdge(pending: unknown, ev: unknown, fnlen: unknown, p: unknown, out: unknown, a64: unknown): unknown {
  const tg = xaDwcEvTarget(ev, fnlen, a64);
  if ((tg < 0n)) {
    return cons(pending, null);
  } else {
    const st = ((xaDwcPkKind(tail(ev)) === 18n) ? (al_truthy(a64) ? xaDwcStEntryA64() : xaDwcStEntry()) : out);
    const old = (pending.get(tg) ?? null);
    const nw = ((old === null) ? st : xaDwcMerge(old, st));
    if (((!(old === null)) && (old === nw))) {
      return cons(pending, null);
    } else {
      return cons(mapPut(pending, tg, nw), al_bool((tg <= p)));
    }
  }
}

/**
 * Stack depth (bytes below the CFA) right after an instruction that overwrites rsp from another register (such as
 * `mov %r10,%rsp` restoring a saved stack pointer), recovered from the stack arithmetic that follows on the way to
 * a return or an external tail jump, where the depth must be 8. `evs` are the events after the overwrite, `all`
 * every event of the function, `d` the depth change so far and `fuel` an event budget shared by all paths. Internal
 * jumps are followed, both arms of a conditional jump are explored (any path that reaches a return fixes the depth
 * at the shared start; paths that disagree give -1), and calls keep the depth. -1 when nothing decides it.
 */
export function xaDwcSpLookahead(evs: unknown, all: unknown, fnlen: unknown, d: unknown, fuel: unknown): unknown {
  return xaDwcSpWalk([cons(evs, d)], all, fnlen, fuel, -1n);
}

/**
 * Worklist walk of `xa-dwc-sp-lookahead`: `work` holds `(events . depth-change)` paths, `res` the depth found so far
 * (-1 none yet, -2 two paths disagree).
 */
export function xaDwcSpWalk(work: unknown, all: unknown, fnlen: unknown, fuel: unknown, res: unknown): unknown {
  if ((res === -2n)) {
    return -1n;
  } else if (((work === null) || (fuel <= 0n))) {
    if ((res < 0n)) {
      return -1n;
    } else {
      return res;
    }
  } else if ((head(head(work)) === null)) {
    return xaDwcSpWalk(tail(work), all, fnlen, al_wrap((fuel - 1n)), res);
  } else {
    const es = head(head(work));
    const d = tail(head(work));
    const rest = tail(work);
    const pk = tail(head(es));
    const k = xaDwcPkKind(pk);
    const a = xaDwcPkArg(pk);
    const tg = xaDwcEvTarget(head(es), fnlen, null);
    const f = al_wrap((fuel - 1n));
    if (((k === 1n) || (k === 21n) || (k === 26n))) {
      return xaDwcSpWalk(cons(cons(tail(es), al_wrap((d + 8n))), rest), all, fnlen, f, res);
    } else if ((k === 2n)) {
      return xaDwcSpWalk(cons(cons(tail(es), al_wrap((d - 8n))), rest), all, fnlen, f, res);
    } else if ((k === 3n)) {
      return xaDwcSpWalk(cons(cons(tail(es), al_wrap((d + a))), rest), all, fnlen, f, res);
    } else if ((k === 4n)) {
      return xaDwcSpWalk(cons(cons(tail(es), al_wrap((d - a))), rest), all, fnlen, f, res);
    } else if (((k === 18n) || (k === 23n) || (k === 25n))) {
      return xaDwcSpWalk(cons(cons(tail(es), d), rest), all, fnlen, f, res);
    } else if (((k === 8n) || ((k === 9n) && (tg < 0n)))) {
      return xaDwcSpWalk(rest, all, fnlen, f, xaDwcSpMerge(res, ((al_wrap((8n - d)) >= 8n) ? al_wrap((8n - d)) : -1n)));
    } else if ((k === 9n)) {
      return xaDwcSpWalk(cons(cons(xaDwcEvsFrom(all, tg), d), rest), all, fnlen, f, res);
    } else if ((k === 10n)) {
      return xaDwcSpWalk(cons(cons(tail(es), d), ((tg < 0n) ? rest : cons(cons(xaDwcEvsFrom(all, tg), d), rest))), all, fnlen, f, res);
    } else {
      return xaDwcSpWalk(rest, all, fnlen, f, res);
    }
  }
}

/** Fold one path's depth `v` (-1 when the path decided nothing) into the walk result `res`. */
export function xaDwcSpMerge(res: unknown, v: unknown): unknown {
  if ((v < 0n)) {
    return res;
  } else if ((res === -1n)) {
    return v;
  } else if ((res === v)) {
    return res;
  } else {
    return -2n;
  }
}

/** The events of `all` from code offset `t2` on (the first event at or after it, and the rest). */
export function xaDwcEvsFrom(all: unknown, t2: unknown): unknown {
  if ((all === null)) {
    return null;
  } else if ((head(head(all)) >= t2)) {
    return all;
  } else {
    return xaDwcEvsFrom(tail(all), t2);
  }
}

/**
 * State after event `pk` of kind `kind` from state `in`: `xa-dwc-step`, except that an x86-64 rsp overwrite whose
 * depth `xa-dwc-sp-lookahead` recovers from the following events `rest` (of the function's events `all`) keeps a
 * known stack depth (weakness preserved).
 */
export function xaDwcStepEv(in_: unknown, pk: unknown, kind: unknown, rest: unknown, all: unknown, fnlen: unknown, a64: unknown): unknown {
  const out = xaDwcStep(in_, pk, a64);
  if ((al_truthy(a64) || (!(kind === 13n)))) {
    return out;
  } else {
    const v = xaDwcSpLookahead(rest, all, fnlen, 0n, 64n);
    if ((v < 0n)) {
      return out;
    } else if (al_truthy(xaDwcStWeakP(out))) {
      return xaDwcStWeak(xaDwcSt(v, xaDwcStFp(out), xaDwcStSv(out)));
    } else {
      return xaDwcSt(v, xaDwcStFp(out), xaDwcStSv(out));
    }
  }
}

/**
 * The fallback state for blocks no edge reaches, updated from the state `in` entering a block: the latest strong
 * frame-pointer state, or the first weak one while no frame-pointer state is known (code after a call that runs
 * before the frame is built, such as `rt_lib_enter` in the `export-c` wrappers, is all weak). A state whose
 * callee-saved registers are back in place (an epilogue between `mov %rbp,%rsp` and `pop %rbp`) never replaces one
 * that has them saved: blocks entered only by an indirect jump (`case` jump-table arms) run inside the frame body.
 */
export function xaDwcBodyNext(in_: unknown, body: unknown): unknown {
  if ((xaDwcStFp(in_) < 0n)) {
    return body;
  } else if ((al_truthy(xaDwcStCsP(body)) && (!al_truthy(xaDwcStCsP(in_))))) {
    return body;
  } else if ((!al_truthy(xaDwcStWeakP(in_)))) {
    return xaDwcStStrip(in_);
  } else if ((xaDwcStFp(body) < 0n)) {
    return xaDwcStStrip(in_);
  } else {
    return body;
  }
}

/** Prune any x86-64 rsp-frame callee-saved bit whose save slot lies below the current stack pointer (`slot > sp`). */
export function xaDwcPruneCsmLoop(cs: unknown, sp: unknown, cm: unknown): unknown {
  if (((cs === null) || (cm === 0n))) {
    return cm;
  } else {
    const e = head(cs);
    const b = xaDwcCsBit(head(e));
    return xaDwcPruneCsmLoop(tail(cs), sp, (((!(b === 0n)) && (tail(e) > sp)) ? (cm & al_wrap((63n - b))) : cm));
  }
}

export function xaDwcPruneCsm(st: unknown, cs: unknown): unknown {
  const cm = xaDwcStCsm(st);
  if (((cm === 0n) || (cs === null))) {
    return st;
  } else {
    return xaDwcStWithCsm(st, xaDwcPruneCsmLoop(cs, xaDwcStSp(st), cm));
  }
}

/**
 * One forward sweep over the ascending block starts `pts`, consuming the (forward) events in step. Each block's
 * state joins its fall-through and the edges recorded so far; a block with neither (entered only through an
 * indirect jump, such as a catch handler, or dead) gets the fallback frame-pointer state of `xa-dwc-body-next`,
 * weakly. Rows for every change of the visible rule are pushed onto `ops`. Returns `#(ops pending changed)`;
 * changed means a backward edge brought new information.
 */
export function xaDwcSweep(pts: unknown, evs: unknown, all: unknown, pending: unknown, fnlen: unknown, cur: unknown, prev: unknown, loc: unknown, body: unknown, changed: unknown, ops: unknown, a64: unknown, cs: unknown): unknown {
  if ((pts === null)) {
    return [ops, pending, changed];
  } else {
    const p = head(pts);
    const in0 = xaDwcJoinIn(cur, (pending.get(p) ?? null));
    const in_ = ((in0 < 0n) ? xaDwcStWeak(body) : in0);
    const rule = xaDwcRule(in_);
    const moved = al_bool((!(rule === prev)));
    const ops2 = (
      al_truthy(moved)
        ? xaDwcEmitRule(prev, rule, xaDwcEmitAdvance((al_truthy(a64) ? (al_wrap((p - loc)) >> 2n) : al_wrap((p - loc))), ops), a64, cs)
        : ops
    );
    const body2 = xaDwcBodyNext(in_, body);
    if ((!(pairp(evs) && (head(head(evs)) === p)))) {
      return xaDwcSweep(tail(pts), evs, all, pending, fnlen, in_, rule, (al_truthy(moved) ? p : loc), body2, changed, ops2, a64, cs);
    } else {
      const pk = tail(head(evs));
      const kind = xaDwcPkKind(pk);
      const out0 = xaDwcStepEv(in_, pk, kind, tail(evs), all, fnlen, a64);
      const out = (((!al_truthy(a64)) && (xaDwcStFp(out0) < 0n)) ? xaDwcPruneCsm(out0, cs) : out0);
      const rec = xaDwcRecordEdge(pending, head(evs), fnlen, p, out, a64);
      const cur2 = (al_truthy(xaDwcPathEndP(kind)) ? -1n : ((kind === 18n) ? xaDwcStWeak(out) : out));
      return xaDwcSweep(tail(pts), tail(evs), all, head(rec), fnlen, cur2, rule, (al_truthy(moved) ? p : loc), body2, (al_truthy(changed) ? changed : tail(rec)), ops2, a64, cs);
    }
  }
}

/**
 * Sweep until no backward edge changes a state (at most `left` more times); returns the reversed call-frame
 * instructions (a single nop when the rule never changes), or nil when the states do not settle.
 */
export function xaDwcSweepFix(pts: unknown, evs: unknown, pending: unknown, fnlen: unknown, seed: unknown, left: unknown, a64: unknown, cs: unknown): unknown {
  const r = xaDwcSweep(pts, evs, evs, pending, fnlen, seed, xaDwcRuleEntry(a64), 0n, xaDwcStStrip(seed), null, null, a64, cs);
  if ((!(al_truthy(al_at(r, 2n))))) {
    if ((al_at(r, 0n) === null)) {
      return [0n];
    } else {
      return al_at(r, 0n);
    }
  } else if ((left <= 0n)) {
    return null;
  } else {
    return xaDwcSweepFix(pts, evs, al_at(r, 1n), fnlen, seed, al_wrap((left - 1n)), a64, cs);
  }
}

/**
 * Reversed call-frame instructions of the function `[off, off+fnlen)` of `s` from entry state `seed`, or nil when
 * its decode is not trustworthy (undecodable bytes, an overrun of its end, or a branch into an instruction).
 */
export function xaDwcFnRows(s: unknown, off: unknown, fnlen: unknown, seed: unknown, a64: unknown): unknown {
  const dec = xaDwcFnDecode(s, off, al_wrap((off + fnlen)), off, null, a64);
  const evs0 = reverse(tail(dec));
  const tgts = (
    al_truthy(head(dec))
      ? xaDwcDedup(xaDwcIsort(xaDwcFnTargets(evs0, fnlen, null, a64)), -1n, null)
      : null
  );
  const evs1 = (
    (al_truthy(a64) && al_truthy(head(dec)))
      ? xaDwaMarkCallBrackets(evs0, fnlen, tgts, null)
      : evs0
  );
  const csr = ((!al_truthy(head(dec))) ? null : (al_truthy(a64) ? ((seed === xaDwcStEntryA64()) ? xaDwaCsScan(s, off, fnlen, evs1, tgts) : null) : ((seed === xaDwcStEntry()) ? xaDwcCsScanChecked(s, off, fnlen, evs1, tgts) : null)));
  const evs = ((csr === null) ? evs1 : (al_truthy(a64) ? xaDwaCsMark(evs1, tail(csr), null) : xaDwcCsMark(evs1, tail(csr), null)));
  if (((!al_truthy(head(dec))) ||
    (!(al_truthy(xaDwcFnCheckTargets(s, off, al_wrap((off + fnlen)), off, tgts, a64)))))) {
    return null;
  } else {
    const pts = xaDwcDedup(xaDwcMergeAsc(cons(0n, xaDwcEvPoints(evs, fnlen, null)), tgts, null), -1n, null);
    return xaDwcSweepFix(pts, evs, new Map(), fnlen, seed, 8n, a64, ((csr === null) ? null : head(csr)));
  }
}

/** True for a register a prologue push may save: rbx (3) or r12-r15. */
export function xaDwcCsRegP(r: unknown): unknown {
  return (al_bool((r === 3n)) || (al_bool((r >= 12n)) && al_bool((r <= 15n))));
}

/** True when `evs` contains any rbp-frame instruction (`push rbp`, `mov rbp, rsp`, `lea rbp, [rsp+d]`). */
export function xaDwcEvsHasRbpP(evs: unknown): unknown {
  if ((evs === null)) {
    return null;
  } else {
    const pk = tail(head(evs));
    const k = xaDwcPkKind(pk);
    if ((((k === 1n) && (xaDwcPkArg(pk) === 5n)) || (k === 5n) || (k === 17n))) {
      return true;
    } else {
      return xaDwcEvsHasRbpP(tail(evs));
    }
  }
}

/**
 * Tag returned by `xa-dwc-cs-scan-acc` for completed `phase`: `'rsp` for frameless rsp push/pop (`phase == 6`),
 * `t` for raw-frame `mov [rbp-d], reg` saves (`phase` 4..5), `nil` for rbp push saves (`phase` 3).
 */
export function xaDwcCsPhaseTag(phase: unknown): unknown {
  if ((phase === 6n)) {
    return sym("rsp");
  } else if ((phase >= 4n)) {
    return true;
  } else {
    return null;
  }
}

/**
 * Scan the leading events of a function for the frame prologue: `phase` 0 before `push rbp`, 1 after it, 2 after
 * `mov rbp, rsp` (no header push yet), 3 after the optional slot-count/header push or among register pushes, 4 among
 * raw-frame `mov [rbp-d], reg` saves without a header push (`slot >= 24`), 5 after a header push (`slot >= 32`,
 * never `[rbp-8]`), 6 among a frameless rsp-based compacted prologue's distinct `push cs-reg` saves; `sp` = CFA - rsp
 * after the previous event, `end` = offset just past it (-1 before the prologue), `acc` the reversed
 * `#(dwarf-reg slot offset)` saves, `tgts` the internal branch targets. Returns `(tag . acc)` or nil.
 */
export function xaDwcCsScanAcc(evs: unknown, phase: unknown, sp: unknown, end: unknown, acc: unknown, tgts: unknown): unknown {
  if ((evs === null)) {
    if ((acc === null)) {
      return null;
    } else {
      return cons(xaDwcCsPhaseTag(phase), acc);
    }
  } else {
    const ev = head(evs);
    const k = xaDwcPkKind(tail(ev));
    const a = xaDwcPkArg(tail(ev));
    const adj = al_bool((head(ev) === end));
    const nend = al_wrap((head(ev) + xaDwcPkLen(tail(ev))));
    if (((phase === 0n) && ((k === 10n) || (k === 23n)))) {
      return xaDwcCsScanAcc(tail(evs), 0n, 8n, -1n, null, tgts);
    } else if (((phase === 0n) && (k === 1n) && (a === 5n))) {
      return xaDwcCsScanAcc(tail(evs), 1n, 16n, nend, null, tgts);
    } else if (((phase === 0n) &&
      (k === 1n) &&
      al_truthy(xaDwcCsRegP(a)) &&
      ((head(ev) === 0n) || (!(al_truthy(xaDwcCsTargetInP(tgts, head(ev)))))) &&
      (!al_truthy(xaDwcEvsHasRbpP(tail(evs)))))) {
      return xaDwcCsScanAcc(tail(evs), 6n, 16n, nend, [[a, 16n, head(ev)]], tgts);
    } else if ((phase === 0n)) {
      return null;
    } else if ((!al_truthy(adj))) {
      if ((acc === null)) {
        return null;
      } else {
        return cons(xaDwcCsPhaseTag(phase), acc);
      }
    } else if (al_truthy(xaDwcCsTargetInP(tgts, head(ev)))) {
      if (((phase >= 4n) && (phase <= 5n))) {
        if ((acc === null)) {
          return null;
        } else {
          return cons(true, acc);
        }
      } else if (al_truthy(xaDwcCsConsumesP(phase, k, a, sp, acc))) {
        return null;
      } else {
        if ((acc === null)) {
          return null;
        } else {
          return cons(xaDwcCsPhaseTag(phase), acc);
        }
      }
    } else if (((phase === 1n) && (k === 5n))) {
      return xaDwcCsScanAcc(tail(evs), 2n, sp, nend, null, tgts);
    } else if (((phase === 2n) && (k === 1n) && (a === 16n))) {
      return xaDwcCsScanAcc(tail(evs), 3n, al_wrap((sp + 8n)), nend, null, tgts);
    } else if (((phase >= 2n) && (phase <= 3n) && (k === 1n) && al_truthy(xaDwcCsRegP(a)))) {
      return xaDwcCsScanAcc(tail(evs), 3n, al_wrap((sp + 8n)), nend, cons([a, al_wrap((sp + 8n)), head(ev)], acc), tgts);
    } else if (((phase >= 2n) && (phase <= 3n) && (k === 3n) && (acc === null))) {
      return xaDwcCsScanAcc(tail(evs), ((phase === 3n) ? 5n : 4n), al_wrap((sp + a)), nend, null, tgts);
    } else if (((phase >= 4n) &&
      (phase <= 5n) &&
      (k === 23n) &&
      al_truthy((() => {
        const slot = al_wrap((16n + (a >> 5n)));
        const r = (a & 31n);
        return (
          al_bool((slot >= ((phase === 5n) ? 32n : 24n))) &&
          (
            al_bool((slot <= sp)) &&
            (
              al_bool((!(al_truthy(xaDwcCsHasRegP(acc, r))))) &&
              al_bool((!(al_truthy(xaDwcCsHasSlotP(acc, slot)))))
            )
          )
        );
      })()))) {
      return xaDwcCsScanAcc(tail(evs), phase, sp, nend, cons([(a & 31n), al_wrap((16n + (a >> 5n))), head(ev)], acc), tgts);
    } else if (((phase === 6n) &&
      (k === 1n) &&
      al_truthy(xaDwcCsRegP(a)) &&
      (!(al_truthy(xaDwcCsHasRegP(acc, a)))))) {
      return xaDwcCsScanAcc(tail(evs), 6n, al_wrap((sp + 8n)), nend, cons([a, al_wrap((sp + 8n)), head(ev)], acc), tgts);
    } else {
      if ((acc === null)) {
        return null;
      } else {
        return cons(xaDwcCsPhaseTag(phase), acc);
      }
    }
  }
}

/** Scan the leading events of a function for its callee-saved prologue; returns `(saves . mark-spec)` or nil. */
export function xaDwcCsScan(evs: unknown, phase: unknown, sp: unknown, end: unknown, acc: unknown, tgts: unknown): unknown {
  const r = xaDwcCsScanAcc(evs, phase, sp, end, acc, tgts);
  if ((r === null)) {
    return null;
  } else if (al_eq(head(r), sym("rsp"))) {
    return xaDwcCsResultRsp(tail(r));
  } else {
    return xaDwcCsResult(tail(r));
  }
}

/**
 * Scan the prologue of `[off, off+fnlen)` and, for raw-frame `mov [rbp-d], reg` saves, drop any trailing candidate
 * whose `[rbp-d]` slot is written or address-taken later in the body (such as `l.cpu.has`'s `tmp0` scratch save).
 */
export function xaDwcCsScanChecked(s: unknown, off: unknown, fnlen: unknown, evs: unknown, tgts: unknown): unknown {
  const r = xaDwcCsScanAcc(evs, 0n, 0n, -1n, null, tgts);
  if ((r === null)) {
    return null;
  } else if (al_eq(head(r), sym("rsp"))) {
    return xaDwcCsResultRsp(tail(r));
  } else if ((!al_truthy(head(r)))) {
    return xaDwcCsResult(tail(r));
  } else {
    const acc = tail(r);
    const lastOff = al_at(head(acc), 2n);
    const pk = xaDwcDecode(s, al_wrap((off + lastOff)), al_wrap((off + fnlen)));
    const start = al_wrap((al_wrap((off + lastOff)) + xaDwcPkLen(pk)));
    const saves = xaDwcCsSaves(acc, null);
    const bad = xaDwcCsRawClobbers(s, start, al_wrap((off + fnlen)), saves, 0n, null);
    if (al_eq(bad, sym("all"))) {
      return null;
    } else {
      return xaDwcCsResult(xaDwcCsKeepClean(reverse(acc), bad, null));
    }
  }
}

/** True when `saves` (`(reg . slot)` list) contains the exact `(r . slot)` pair. */
export function xaDwcCsMatchSaveP(saves: unknown, r: unknown, slot: unknown): unknown {
  if ((saves === null)) {
    return null;
  } else if (((head(head(saves)) === r) && (tail(head(saves)) === slot))) {
    return true;
  } else {
    return xaDwcCsMatchSaveP(tail(saves), r, slot);
  }
}

/** True when a write/lea covering `[disp, disp+w)` relative to `rbp` overlaps CFA slot `slot` (`[rbp-(slot-16), +8)`). */
export function xaDwcCsSlotHitP(slot: unknown, disp: unknown, w: unknown): unknown {
  const lo = al_wrap((16n - slot));
  return (al_bool((disp < al_wrap((lo + 8n)))) && al_bool((al_wrap((disp + w)) > lo)));
}

/** True when any `(disp . w)` entry in `bad` overlaps CFA slot `slot`. */
export function xaDwcCsSlotClobP(slot: unknown, bad: unknown): unknown {
  if ((bad === null)) {
    return null;
  } else if (al_truthy(xaDwcCsSlotHitP(slot, head(head(bad)), tail(head(bad))))) {
    return true;
  } else {
    return xaDwcCsSlotClobP(slot, tail(bad));
  }
}

/**
 * Keep the longest forward prefix of raw-frame save records `fwd` whose slots are never clobbered in `bad`, returned
 * reversed (matching `xa-dwc-cs-result`).
 */
export function xaDwcCsKeepClean(fwd: unknown, bad: unknown, acc: unknown): unknown {
  if ((fwd === null)) {
    return acc;
  } else if (al_truthy(xaDwcCsSlotClobP(al_at(head(fwd), 1n), bad))) {
    return acc;
  } else {
    return xaDwcCsKeepClean(tail(fwd), bad, cons(head(fwd), acc));
  }
}

/** True when the ModRM memory operand at `j` is SIB-indexed with base `rbp` (`mod` 1 or 2, `rm=4`, `base=5`, no REX.B). */
export function xaDwcMemRbpSibP(s: unknown, j: unknown, rex: unknown, end: unknown): unknown {
  const m = al_at(s, j);
  const md = (m >> 6n);
  return (
    (al_bool((md === 1n)) || al_bool((md === 2n))) &&
    (
      al_bool(((m & 7n) === 4n)) &&
      (
        al_bool(((rex & 1n) === 0n)) &&
        (al_bool((al_wrap((j + 1n)) < end)) && al_bool(((al_at(s, al_wrap((j + 1n))) & 7n) === 5n)))
      )
    )
  );
}

/**
 * Classify the `[rbp + disp]` write/lea range of a memory ModRM at `j` of width `w`: `(disp . w)`, `'all` for an
 * indexed `rbp` SIB write, or nil when the operand does not address `rbp`.
 */
export function xaDwcRbpWrModrm(s: unknown, j: unknown, rex: unknown, end: unknown, w: unknown): unknown {
  if (((w <= 0n) || (j >= end) || ((al_at(s, j) >> 6n) === 3n))) {
    return null;
  } else if (al_truthy(xaDwcMemRbpP(s, j, rex))) {
    return cons(xaDwcMemDisp(s, j), w);
  } else if (al_truthy(xaDwcMemRbpSibP(s, j, rex, end))) {
    return sym("all");
  } else {
    return null;
  }
}

/** Write width (bytes) of a 1-byte opcode `op` whose ModRM reg field is `reg` when writing to memory (or `lea`), else 0. */
export function xaDwcWrW1b(op: unknown, reg: unknown): unknown {
  if (((op < 56n) && ((op & 7n) <= 1n))) {
    return 8n;
  } else if (((op >= 128n) && (op <= 131n) && (!(reg === 7n)))) {
    return 8n;
  } else if (((op === 134n) ||
    (op === 135n) ||
    (op === 136n) ||
    (op === 137n) ||
    (op === 140n) ||
    (op === 141n) ||
    (op === 143n) ||
    (op === 192n) ||
    (op === 193n) ||
    (op === 198n) ||
    (op === 199n) ||
    ((op >= 208n) && (op <= 211n)))) {
    return 8n;
  } else if ((((op === 246n) || (op === 247n)) && ((reg === 2n) || (reg === 3n)))) {
    return 8n;
  } else if ((((op === 254n) || (op === 255n)) && (reg <= 1n))) {
    return 8n;
  } else {
    return 0n;
  }
}

/** Write width (bytes) of a `0F xx` opcode `op` with prefix flags `fl` and ModRM reg field `reg`, else 0. */
export function xaDwcWrW0f(op: unknown, reg: unknown, fl: unknown): unknown {
  if (((op === 17n) ||
    (op === 19n) ||
    (op === 23n) ||
    (op === 41n) ||
    (op === 43n) ||
    (op === 127n) ||
    (op === 214n) ||
    (op === 231n) ||
    ((op === 126n) && ((fl & 4n) === 0n)))) {
    return 16n;
  } else if ((((op >= 144n) && (op <= 159n)) ||
    (op === 164n) ||
    (op === 165n) ||
    (op === 171n) ||
    (op === 172n) ||
    (op === 173n) ||
    (op === 176n) ||
    (op === 177n) ||
    (op === 179n) ||
    (op === 187n) ||
    (op === 192n) ||
    (op === 193n) ||
    ((op === 186n) && (reg >= 5n)))) {
    return 8n;
  } else {
    return 0n;
  }
}

/** Write width (bytes) of a VEX/EVEX opcode `op` in map `mp` with pp field `pp`, else 0. */
export function xaDwcWrWVex(mp: unknown, op: unknown, pp: unknown): unknown {
  if (((mp === 1n) &&
    ((op === 17n) ||
      (op === 19n) ||
      (op === 23n) ||
      (op === 41n) ||
      (op === 43n) ||
      (op === 127n) ||
      (op === 214n) ||
      (op === 231n) ||
      ((op === 126n) && (!(pp === 2n)))))) {
    return 32n;
  } else if (((mp === 3n) && (((op >= 20n) && (op <= 23n)) || (op === 25n) || (op === 29n) || (op === 57n)))) {
    return 16n;
  } else {
    return 0n;
  }
}

/**
 * `[rbp + disp]` write/lea range `(disp . w)` or `'all` of the instruction starting at `i` (after prefixes `fl`/`rex`),
 * or nil when it does not write or take the address of an `rbp`-relative stack slot.
 */
export function xaDwcRbpWrPfx(s: unknown, st: unknown, i: unknown, end: unknown, fl: unknown, rex: unknown): unknown {
  if (((i >= end) || (al_wrap((i - st)) > 14n))) {
    return null;
  } else {
    const b = al_at(s, i);
    if (al_truthy(xaDwcLegacyPfxP(b))) {
      return xaDwcRbpWrPfx(s, st, al_wrap((i + 1n)), end, (fl | ((b === 102n) ? 1n : ((b === 103n) ? 2n : ((b === 243n) ? 4n : ((b === 242n) ? 8n : 0n))))), 0n);
    } else if (((b >= 64n) && (b <= 79n))) {
      return xaDwcRbpWrPfx(s, st, al_wrap((i + 1n)), end, fl, b);
    } else if ((b === 15n)) {
      return xaDwcRbpWr0f(s, al_wrap((i + 1n)), end, fl, rex);
    } else if (((rex === 0n) && ((b === 196n) || (b === 197n) || (b === 98n)))) {
      return xaDwcRbpWrVex(s, i, end, b);
    } else {
      const code = al_wrap((al_at(xaDwcOp1Tbl(), b) - 48n));
      const j = al_wrap((i + 1n));
      if ((((code & 1n) === 0n) || (j >= end))) {
        return null;
      } else {
        return xaDwcRbpWrModrm(s, j, rex, end, xaDwcWrW1b(b, ((al_at(s, j) >> 3n) & 7n)));
      }
    }
  }
}

/** `[rbp + disp]` write/lea range of a `0F` instruction whose second opcode byte is at `i`. */
export function xaDwcRbpWr0f(s: unknown, i: unknown, end: unknown, fl: unknown, rex: unknown): unknown {
  if ((i >= end)) {
    return null;
  } else {
    const op = al_at(s, i);
    if (((op === 56n) || (op === 58n))) {
      if ((al_wrap((i + 2n)) >= end)) {
        return null;
      } else {
        const op3 = al_at(s, al_wrap((i + 1n)));
        const j = al_wrap((i + 2n));
        return xaDwcRbpWrModrm(s, j, rex, end, ((((op === 56n) && (op3 === 241n)) || ((op === 58n) && (op3 >= 20n) && (op3 <= 23n))) ? 8n : 0n));
      }
    } else {
      const code = al_wrap((al_at(xaDwcOp2Tbl(), op) - 48n));
      const j = al_wrap((i + 1n));
      if ((((code & 1n) === 0n) || (j >= end))) {
        return null;
      } else {
        return xaDwcRbpWrModrm(s, j, rex, end, xaDwcWrW0f(op, ((al_at(s, j) >> 3n) & 7n), fl));
      }
    }
  }
}

/** `[rbp + disp]` write/lea range of a VEX/EVEX instruction whose escape byte `b` is at `i`. */
export function xaDwcRbpWrVex(s: unknown, i: unknown, end: unknown, b: unknown): unknown {
  if (((b === 197n) && (al_wrap((i + 3n)) < end))) {
    const p = al_at(s, al_wrap((i + 1n)));
    return xaDwcRbpWrModrm(s, al_wrap((i + 3n)), ((p >= 128n) ? 64n : 68n), end, xaDwcWrWVex(1n, al_at(s, al_wrap((i + 2n))), (p & 3n)));
  } else if (((b === 196n) && (al_wrap((i + 4n)) < end))) {
    const p0 = al_at(s, al_wrap((i + 1n)));
    const p1 = al_at(s, al_wrap((i + 2n)));
    const rex = (64n | ((((p0 >> 5n) & 7n) ^ 7n) | ((p1 >= 128n) ? 8n : 0n)));
    return xaDwcRbpWrModrm(s, al_wrap((i + 4n)), rex, end, xaDwcWrWVex((p0 & 31n), al_at(s, al_wrap((i + 3n))), (p1 & 3n)));
  } else if (((b === 98n) && (al_wrap((i + 5n)) < end))) {
    const p0 = al_at(s, al_wrap((i + 1n)));
    const p1 = al_at(s, al_wrap((i + 2n)));
    const rex = (64n | ((((p0 >> 5n) & 7n) ^ 7n) | ((p1 >= 128n) ? 8n : 0n)));
    return xaDwcRbpWrModrm(s, al_wrap((i + 5n)), rex, end, xaDwcWrWVex((p0 & 7n), al_at(s, al_wrap((i + 4n))), (p1 & 3n)));
  } else {
    return null;
  }
}

/**
 * Scan `[i, end)` after the candidate raw-frame prologue saves and collect every `[rbp + disp]` write/lea `(disp . w)`
 * (or `'all` on an indexed `rbp` write), exempting identical saves inside a shrink-wrapped duplicate prologue (`dup`).
 */
export function xaDwcCsRawClobbers(s: unknown, i: unknown, end: unknown, saves: unknown, dup: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return acc;
  } else {
    const pk = xaDwcDecode(s, i, end);
    if ((pk === 0n)) {
      return sym("all");
    } else {
      const len_2 = xaDwcPkLen(pk);
      const k = xaDwcPkKind(pk);
      const a = xaDwcPkArg(pk);
      const ni = al_wrap((i + len_2));
      const dupSave = (
        (dup === 4n)
          ? ((k === 23n) ? xaDwcCsMatchSaveP(saves, (a & 31n), al_wrap((16n + (a >> 5n)))) : null)
          : null
      );
      const ndup = (al_truthy(dupSave) ? 4n : (((k === 1n) && (a === 5n)) ? 1n : (((dup === 1n) && (k === 5n)) ? 2n : (((dup === 2n) && (k === 1n) && (a === 16n)) ? 3n : ((((dup === 2n) || (dup === 3n)) && (k === 3n)) ? 4n : 0n)))));
      if (al_truthy(dupSave)) {
        return xaDwcCsRawClobbers(s, ni, end, saves, 4n, acc);
      } else {
        const wr = xaDwcRbpWrPfx(s, i, i, end, 0n, 0n);
        if (al_eq(wr, sym("all"))) {
          return sym("all");
        } else if ((wr === null)) {
          return xaDwcCsRawClobbers(s, ni, end, saves, ndup, acc);
        } else {
          return xaDwcCsRawClobbers(s, ni, end, saves, ndup, cons(wr, acc));
        }
      }
    }
  }
}

/**
 * True when xa-dwc-cs-scan-acc would take event kind `k` (arg `a`) into the frame setup at `phase` (1..3): a branch
 * target there enters the prologue midway (no rules), while one on the first body instruction keeps completed saves.
 */
export function xaDwcCsConsumesP(phase: unknown, k: unknown, a: unknown, sp: unknown, acc: unknown): unknown {
  return (
    ((phase === 1n) && (k === 5n))
      ? true
      : (
        ((phase === 2n) && (k === 1n) && (a === 16n))
          ? true
          : al_or(
            (
              (phase >= 2n)
                ? (
                  (phase <= 3n)
                    ? al_or(
                      ((k === 1n) ? xaDwcCsRegP(a) : null),
                      () => (al_bool((k === 3n)) && al_bool((acc === null)))
                    )
                    : null
                )
                : null
            ),
            () => (
              (phase === 6n)
                ? (
                  (k === 1n)
                    ? (al_truthy(xaDwcCsRegP(a)) ? al_bool((!(al_truthy(xaDwcCsHasRegP(acc, a))))) : null)
                    : null
                )
                : null
            )
          )
      )
  );
}

/** True when the reversed save records `acc` already hold register `r` (a second store is not a prologue save). */
export function xaDwcCsHasRegP(acc: unknown, r: unknown): unknown {
  if ((acc === null)) {
    return null;
  } else if ((al_at(head(acc), 0n) === r)) {
    return true;
  } else {
    return xaDwcCsHasRegP(tail(acc), r);
  }
}

/** True when the reversed save records `acc` already use CFA slot `slot` (overlapping saves are not a prologue). */
export function xaDwcCsHasSlotP(acc: unknown, slot: unknown): unknown {
  if ((acc === null)) {
    return null;
  } else if ((al_at(head(acc), 1n) === slot)) {
    return true;
  } else {
    return xaDwcCsHasSlotP(tail(acc), slot);
  }
}

/** True when an internal branch target equals offset `p`. */
export function xaDwcCsTargetInP(tgts: unknown, p: unknown): unknown {
  if ((tgts === null)) {
    return null;
  } else if ((head(tgts) === p)) {
    return true;
  } else {
    return xaDwcCsTargetInP(tail(tgts), p);
  }
}

/** `(saves . completing-offset)` from the reversed `#(reg slot offset)` pushes, or nil when there are none. */
export function xaDwcCsResult(acc: unknown): unknown {
  if ((acc === null)) {
    return null;
  } else {
    return cons(xaDwcCsSaves(acc, null), al_at(head(acc), 2n));
  }
}

/** `(saves . push-offsets)` for frameless rsp-based push/pop frames (each push marked kind 26 for per-register rules). */
export function xaDwcCsResultRsp(acc: unknown): unknown {
  if ((acc === null)) {
    return null;
  } else {
    return cons(xaDwcCsSaves(acc, null), xaDwcCsOffs(acc, null));
  }
}

/** Ascending offset list of the reversed `#(reg slot offset)` pushes. */
export function xaDwcCsOffs(acc: unknown, out: unknown): unknown {
  if ((acc === null)) {
    return out;
  } else {
    return xaDwcCsOffs(tail(acc), cons(al_at(head(acc), 2n), out));
  }
}

/** `(dwarf-reg . slot)` of the pushes (DWARF numbers equal hardware numbers for rbx and r12-r15). */
export function xaDwcCsSaves(acc: unknown, out: unknown): unknown {
  if ((acc === null)) {
    return out;
  } else {
    return xaDwcCsSaves(tail(acc), cons(cons(al_at(head(acc), 0n), al_at(head(acc), 1n)), out));
  }
}

/** Re-kind every push at an offset in ascending list `ps` as kind 26 (per-register rsp-frame callee-saved push). */
export function xaDwcCsMarkRsp(evs: unknown, ps: unknown, acc: unknown): unknown {
  if (((evs === null) || (ps === null))) {
    return xaDwcRevOnto(acc, evs);
  } else if ((head(head(evs)) === head(ps))) {
    const pk = tail(head(evs));
    return xaDwcCsMarkRsp(tail(evs), tail(ps), cons(cons(head(ps), xaDwcPk(xaDwcPkLen(pk), 26n, xaDwcPkArg(pk))), acc));
  } else {
    return xaDwcCsMarkRsp(tail(evs), ps, cons(head(evs), acc));
  }
}

/** Events with the push (or raw-frame store) at offset `p` re-kinded 21 (or 25), or each offset in list `p` re-kinded 26. */
export function xaDwcCsMark(evs: unknown, p: unknown, acc: unknown): unknown {
  if (pairp(p)) {
    return xaDwcCsMarkRsp(evs, p, acc);
  } else if ((evs === null)) {
    return reverse(acc);
  } else if ((head(head(evs)) === p)) {
    const pk = tail(head(evs));
    const k2 = ((xaDwcPkKind(pk) === 23n) ? 25n : 21n);
    return xaDwcRevOnto(cons(cons(p, xaDwcPk(xaDwcPkLen(pk), k2, xaDwcPkArg(pk))), acc), tail(evs));
  } else {
    return xaDwcCsMark(tail(evs), p, cons(head(evs), acc));
  }
}

/** Push the ULEB128 encoding of a non-negative integer onto a reversed byte list. */
export function xaDwcUleb(v: unknown, acc: unknown): unknown {
  const lo = (v & 127n);
  const hi = (v >> 7n);
  if ((hi === 0n)) {
    return cons(lo, acc);
  } else {
    return xaDwcUleb(hi, cons((lo | 128n), acc));
  }
}

/** Push a little-endian unsigned integer of `n` bytes onto a reversed byte list. */
export function xaDwcUint(v: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaDwcUint((v >> 8n), al_wrap((n - 1n)), cons((v & 255n), acc));
  }
}

/**
 * Visible CFA rule of a state: 0 when the CFA is unknown, else `reg | off << 3 | (sv-rule + 1) << 24 | csm << 44`,
 * where reg is 6 (rbp) or 7 (rsp), the rbp rule is its save slot, 0 (same value) or -1 (undefined), and `csm` is
 * the 6-bit saved callee-saved register mask.
 */
export function xaDwcRule(st0: unknown): unknown {
  const st = xaDwcStStrip(st0);
  const sp = xaDwcStSp(st);
  const fp = xaDwcStFp(st);
  const sv = xaDwcStSv(st);
  const svr = (((sv > 0n) && (!((sv & 7n) === 0n))) ? -1n : sv);
  const csm = al_wrap((xaDwcStCsm(st) << 44n));
  if ((fp >= 0n)) {
    return al_wrap((al_wrap((al_wrap((6n + al_wrap((fp << 3n)))) + al_wrap((al_wrap((svr + 1n)) << 24n)))) + csm));
  } else if ((sp >= 0n)) {
    return al_wrap((al_wrap((al_wrap((7n + al_wrap((sp << 3n)))) + al_wrap((al_wrap((svr + 1n)) << 24n)))) + csm));
  } else {
    return 0n;
  }
}

/** 6-bit callee-saved register bitmask of rule `r`. */
export function xaDwcRuleCsm(r: unknown): unknown {
  return ((r >> 44n) & 63n);
}

/** True when rule `r` has any callee-saved register in its save slot. */
export function xaDwcRuleCsP(r: unknown): unknown {
  return al_bool((!(xaDwcRuleCsm(r) === 0n)));
}

/** Frame-pointer rule field of rule `r` (save slot + 1). */
export function xaDwcRuleSv(r: unknown): unknown {
  return ((r >> 24n) & 524287n);
}

/** Push the rules of the callee-saved registers `cs` (`(dwarf-reg . slot)`): in their slots, or restored. */
export function xaDwcEmitCs(cs: unknown, on: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    return xaDwcEmitCs(tail(cs), on, (
      al_truthy(on)
        ? xaDwcUleb(al_wrap(al_div(tail(head(cs)), 8n)), cons((128n | head(head(cs))), acc))
        : cons((192n | head(head(cs))), acc)
    ));
  }
}

/** Emit per-register `DW_CFA_offset` / `DW_CFA_restore` transitions between masks `pm` and `cm`. */
export function xaDwcEmitCsDiffX64(cs: unknown, pm: unknown, cm: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    const e = head(cs);
    const r = head(e);
    const b = xaDwcCsBit(r);
    const on0 = al_bool((!((pm & b) === 0n)));
    const on1 = al_bool((!((cm & b) === 0n)));
    return xaDwcEmitCsDiffX64(tail(cs), pm, cm, (al_eq(on0, on1) ? acc : (al_truthy(on1) ? xaDwcUleb(al_wrap(al_div(tail(e), 8n)), cons((128n | r), acc)) : cons((192n | r), acc))));
  }
}

export function xaDwcEmitCsDiff(cs: unknown, pm: unknown, cm: unknown, a64: unknown, acc: unknown): unknown {
  if (((cs === null) || (pm === cm))) {
    return acc;
  } else if (al_truthy(a64)) {
    const on0 = al_bool((!(pm === 0n)));
    const on1 = al_bool((!(cm === 0n)));
    if (al_eq(on0, on1)) {
      return acc;
    } else {
      return xaDwcEmitCs(cs, on1, acc);
    }
  } else {
    return xaDwcEmitCsDiffX64(cs, pm, cm, acc);
  }
}

/** Rule of the CIE's initial instructions: CFA = rsp + 8 (x86-64) or sp + 0 (AArch64), frame pointer unchanged. */
export function xaDwcRuleEntry(a64: unknown): unknown {
  return xaDwcRule((al_truthy(a64) ? xaDwcStEntryA64() : xaDwcStEntry()));
}

/** AArch64 function-entry state: CFA = sp (the return address is in x30), caller's x29 still in x29. */
export function xaDwcStEntryA64(): unknown {
  return xaDwcSt(0n, -1n, 0n);
}

/** Push the AArch64 rule of DWARF register `r` for save slot `slot` (0 = same value, -1 = undefined). */
export function xaDwcEmitA64Reg(r: unknown, slot: unknown, acc: unknown): unknown {
  if ((slot > 0n)) {
    return xaDwcUleb(al_wrap(al_div(slot, 8n)), cons((128n | r), acc));
  } else if ((slot === 0n)) {
    return cons((192n | r), acc);
  } else {
    return cons(r, cons(7n, acc));
  }
}

/** Push the AArch64 rules of the frame record for x29 save slot `svr`: x29 there and x30 eight bytes above it. */
export function xaDwcEmitA64Pair(svr: unknown, acc: unknown): unknown {
  return xaDwcEmitA64Reg(30n, ((svr > 0n) ? al_wrap((svr - 8n)) : svr), xaDwcEmitA64Reg(29n, svr, acc));
}

/** Push the rbp rule `svr` (save slot, 0 = same value, -1 = undefined). */
export function xaDwcEmitRbp(svr: unknown, acc: unknown): unknown {
  if ((svr > 0n)) {
    return xaDwcUleb(al_wrap(al_div(svr, 8n)), cons(134n, acc));
  } else if ((svr === 0n)) {
    return cons(198n, acc);
  } else {
    return cons(6n, cons(7n, acc));
  }
}

/**
 * Push the call-frame instructions that change rule `prev` into rule `cur` (AArch64 when `a64`: the CFA register is
 * x29 or sp, and the frame-record rules cover x29 and the return-address register x30), including the rules of the
 * function's callee-saved registers `cs` when their saved state changes. An unknown CFA also restores them, so a
 * `prev` of 0 always means that none are described.
 */
export function xaDwcEmitRule(prev: unknown, cur: unknown, acc: unknown, a64: unknown, cs: unknown): unknown {
  if ((cur === 0n)) {
    if ((prev === 0n)) {
      return acc;
    } else if (al_truthy(xaDwcRuleCsP(prev))) {
      return xaDwcEmitCsDiff(cs, xaDwcRuleCsm(prev), 0n, a64, cons((al_truthy(a64) ? 30n : 16n), cons(7n, acc)));
    } else {
      return cons((al_truthy(a64) ? 30n : 16n), cons(7n, acc));
    }
  } else {
    const a1 = (((prev === 0n) && (!al_truthy(a64))) ? cons(1n, cons(144n, acc)) : acc);
    const cfaSame = (al_bool((!(prev === 0n))) && al_bool(((prev & 16777215n) === (cur & 16777215n))));
    const reg = (al_truthy(a64) ? (((cur & 7n) === 6n) ? 29n : 31n) : (cur & 7n));
    const a2 = (al_truthy(cfaSame) ? a1 : xaDwcUleb(((cur >> 3n) & 2097151n), xaDwcUleb(reg, cons(12n, a1))));
    const svr = al_wrap((xaDwcRuleSv(cur) - 1n));
    const a3 = (((!(prev === 0n)) && (xaDwcRuleSv(prev) === xaDwcRuleSv(cur))) ? a2 : (al_truthy(a64) ? xaDwcEmitA64Pair(svr, a2) : xaDwcEmitRbp(svr, a2)));
    const pm = ((prev === 0n) ? 0n : xaDwcRuleCsm(prev));
    return xaDwcEmitCsDiff(cs, pm, xaDwcRuleCsm(cur), a64, a3);
  }
}

/**
 * Push a `DW_CFA_advance_loc*` moving the location forward by `d` code-alignment units (bytes on x86-64, 4-byte
 * instructions on AArch64).
 */
export function xaDwcEmitAdvance(d: unknown, acc: unknown): unknown {
  if ((d <= 0n)) {
    return acc;
  } else if ((d < 64n)) {
    return cons((64n | d), acc);
  } else if ((d < 256n)) {
    return cons(d, cons(2n, acc));
  } else if ((d < 65536n)) {
    return xaDwcUint(d, 2n, cons(3n, acc));
  } else {
    return xaDwcUint(d, 4n, cons(4n, acc));
  }
}

/**
 * Reversed call-frame instructions of one function at offset `off` of `s`, or nil when it cannot be described.
 * Seed kinds: 0 ordinary entry, 1 continuation label inside an established frame, 2 outermost (the process entry:
 * there is no return address, so unwinding stops here).
 */
export function xaDwcFnOps(s: unknown, off: unknown, fnlen: unknown, seedKind: unknown, a64: unknown): unknown {
  if ((seedKind === 2n)) {
    return [(al_truthy(a64) ? 30n : 16n), 7n];
  } else if ((seedKind === 1n)) {
    return xaDwcFnRows(s, off, fnlen, xaDwcStFrame(), a64);
  } else {
    return xaDwcFnRows(s, off, fnlen, (al_truthy(a64) ? xaDwcStEntryA64() : xaDwcStEntry()), a64);
  }
}

/** Byte string of a reversed byte list (head = last byte). */
export function xaDwcBytes(rev: unknown): unknown {
  if ((rev === null)) {
    return "";
  } else {
    return bytesConcat(xaDwcBytesLoop(rev, null));
  }
}

/** Turn a reversed list of byte values into the forward list of their one-byte strings. */
export function xaDwcBytesLoop(rev: unknown, acc: unknown): unknown {
  if ((rev === null)) {
    return acc;
  } else {
    return xaDwcBytesLoop(tail(rev), cons(bytesByte(head(rev)), acc));
  }
}

/** Push `DW_CFA_nop` padding so a record of `n` bytes grows to a multiple of 8. */
export function xaDwcPad8(n: unknown, acc: unknown): unknown {
  if (((n & 7n) === 0n)) {
    return acc;
  } else {
    return xaDwcPad8(al_wrap((n + 1n)), cons(0n, acc));
  }
}

/**
 * The CIE: version 1, empty augmentation, data alignment -8; x86-64: code alignment 1, return address column 16,
 * initial rule CFA = rsp + 8 with the return address at CFA - 8; AArch64: code alignment 4, return address column
 * 30 (x30), initial rule CFA = sp with x30 unchanged (24 bytes with the padding).
 */
export function xaDwcCie(a64: unknown): unknown {
  const body = reverse(
    (
      al_truthy(a64)
        ? [255n, 255n, 255n, 255n, 1n, 0n, 4n, 120n, 30n, 12n, 31n, 0n, 8n, 30n]
        : [255n, 255n, 255n, 255n, 1n, 0n, 1n, 120n, 16n, 12n, 7n, 8n, 144n, 1n]
    )
  );
  const n = al_wrap((4n + al_len(body)));
  const padded = xaDwcPad8(n, body);
  const total = al_wrap((n + al_wrap((al_len(padded) - al_len(body)))));
  return xaDwcBytes(append(padded, xaDwcUint(al_wrap((total - 4n)), 4n, null)));
}

/** One FDE (CIE pointer 0) covering `flen` bytes at address `addr` with reversed instructions `ops`. */
export function xaDwcFde(addr: unknown, flen: unknown, ops: unknown): unknown {
  const n = al_wrap((24n + al_len(ops)));
  const pad = (al_wrap((8n - (n & 7n))) & 7n);
  const hdr = xaDwcUint(flen, 8n, xaDwcUint(addr, 8n, xaDwcUint(0n, 4n, xaDwcUint(al_wrap((al_wrap((n + pad)) - 4n)), 4n, null))));
  return xaDwcBytes(xaDwcPad8(n, append(ops, hdr)));
}

/**
 * Build the FDEs of `funcs` (each `(off len seed-kind)`, `off` into `s`, address `base + off`); returns
 * `#(fde-bytes count failed relocs)` where relocs lists `(field-offset . code-offset)` for every initial-location
 * field, measured from the start of the FDE list (the CIE precedes it).
 */
export function xaDwcFramesLoop(s: unknown, base: unknown, funcs: unknown, pos: unknown, acc: unknown, rel: unknown, nf: unknown, nbad: unknown, a64: unknown): unknown {
  if ((funcs === null)) {
    return [((acc === null) ? "" : bytesConcat(reverse(acc))), nf, nbad, reverse(rel)];
  } else {
    const f = head(funcs);
    const off = nth(0n, f);
    const flen = nth(1n, f);
    const ops = ((flen <= 0n) ? null : xaDwcFnOps(s, off, flen, nth(2n, f), a64));
    if ((ops === null)) {
      return xaDwcFramesLoop(s, base, tail(funcs), pos, acc, rel, nf, ((flen <= 0n) ? nbad : al_wrap((nbad + 1n))), a64);
    } else {
      const fde = xaDwcFde(al_wrap((base + off)), flen, ops);
      return xaDwcFramesLoop(s, base, tail(funcs), al_wrap((pos + al_len(fde))), cons(fde, acc), cons(cons(al_wrap((pos + 8n)), off), rel), al_wrap((nf + 1n)), nbad, a64);
    }
  }
}

/**
 * Assemble `.debug_frame` for `funcs` over the code string `s` mapped at address `base` (AArch64 code when `a64`):
 * the CIE followed by one FDE per describable function. Returns `#(section fde-count failed-count loc-relocs)` with
 * relocation field offsets relative to the section start.
 */
export function xaDwcDebugFrame(s: unknown, base: unknown, funcs: unknown, a64: unknown): unknown {
  const cie = xaDwcCie(a64);
  const r = xaDwcFramesLoop(s, base, funcs, al_len(cie), null, null, 0n, 0n, a64);
  return [bytesConcat([cie, al_at(r, 0n)]), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
}

