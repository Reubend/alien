// [Alien pure view (ts) | 247 fns, 0 structs | 0 effectful]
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
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Verifies a signed 32-bit relocation fits in `i32`, formatting the label name only on overflow to keep the hot path allocation-free. */
// local
function xaChkI32Lbl(n: bigint, lbl: unknown): unknown {
  if (((n >= -2147483648n) && (n <= 2147483647n))) {
    return n;
  } else {
    throw new Error(("32-bit immediate/disp/rel out of range: " + xaGasLbl(lbl)));
  }
}

/** Compute the encoded byte length of ModR/M + optional SIB (rsp/r12) + disp0/8/32 tail. */
export function xaMemTailLen(base: bigint, disp: bigint): bigint {
  const bl = (base & 7n);
  const sib = ((bl === 4n) ? 1n : 0n);
  if (((disp === 0n) && (!(bl === 5n)))) {
    return al_wrap((1n + sib));
  } else if (((disp >= -128n) && (disp <= 127n))) {
    return al_wrap((2n + sib));
  } else {
    return al_wrap((5n + sib));
  }
}

/** Extract the optional 5th-element displacement from an indexed SIB IR instruction (default 0). */
export function xaIdxDisp(ins: readonly unknown[]): bigint {
  const t4 = tail(tail(tail(tail(ins))));
  if (pairp(t4)) {
    return head(t4);
  } else {
    return 0n;
  }
}

/** Compute ModR/M + SIB + disp0/8/32 tail length for indexed SIB instructions (handling rbp/r13 disp0). */
export function xaIdxDispTailLen(base: bigint, disp: bigint): bigint {
  const bl = (base & 7n);
  if (((disp === 0n) && (!(bl === 5n)))) {
    return 2n;
  } else if (((disp >= -128n) && (disp <= 127n))) {
    return 3n;
  } else {
    return 6n;
  }
}

/** Compute bytes (0..7) needed to align an offset or vaddr up to an 8-byte boundary. */
export function xaAlign8Pad(n: bigint): bigint {
  return (al_wrap((0n - n)) & 7n);
}

/** Compute bytes (0..15) needed to align an offset or vaddr up to a 16-byte boundary. */
export function xaAlign16Pad(n: bigint): bigint {
  return (al_wrap((0n - n)) & 15n);
}

/** Compute bytes (0..31) needed to align an offset up to a 32-byte boundary. */
export function xaAlign32Pad(n: bigint): bigint {
  return (al_wrap((0n - n)) & 31n);
}

/** Compute bytes (0..63) needed to align an offset up to a 64-byte L1I/op-cache line boundary. */
export function xaAlign64Pad(n: bigint): bigint {
  return (al_wrap((0n - n)) & 63n);
}

/** Padding of an `align32` (191) or `align64` (267): explicit byte count `(op n)` from a relaxer, else pad of pos. */
export function xaAlignOpPad(ins: unknown, pos: bigint, mask: bigint): bigint {
  if (pairp(tail(ins))) {
    return nth(1n, ins);
  } else {
    return (al_wrap((0n - pos)) & mask);
  }
}

/** Return exact encoded x86-64 machine-code byte length of any IR instruction (must match xa-enc-inst-raw). */
export function xaInstSize(ins: unknown, pos: unknown): unknown {
  switch (head(ins)) {
    case 0n:
    {
      return 0n;
    }
    case 2n:
    case 14n:
    case 261n:
    {
      return al_wrap((2n + xaMemTailLen(nth(2n, ins), nth(3n, ins))));
    }
    case 3n:
    case 39n:
    {
      return al_wrap((2n + xaMemTailLen(nth(1n, ins), nth(2n, ins))));
    }
    case 135n:
    {
      return al_wrap(((((nth(1n, ins) >= 8n) || (nth(2n, ins) >= 8n)) ? 2n : 1n) + xaMemTailLen(nth(2n, ins), nth(3n, ins))));
    }
    case 136n:
    {
      return al_wrap(((((nth(3n, ins) >= 8n) || (nth(1n, ins) >= 8n)) ? 2n : 1n) + xaMemTailLen(nth(1n, ins), nth(2n, ins))));
    }
    case 137n:
    {
      if ((nth(1n, ins) >= 8n)) {
        return 4n;
      } else {
        return 3n;
      }
    }
    case 183n:
    case 263n:
    {
      return 4n;
    }
    case 138n:
    {
      if ((nth(1n, ins) >= 8n)) {
        return 3n;
      } else {
        return 2n;
      }
    }
    case 207n:
    {
      return 3n;
    }
    case 4n:
    {
      return xaMovriSize(nth(1n, ins), nth(2n, ins));
    }
    case 5n:
    {
      return 6n;
    }
    case 6n:
    case 8n:
    case 52n:
    case 53n:
    case 54n:
    case 68n:
    case 75n:
    case 228n:
    case 231n:
    case 233n:
    case 234n:
    case 243n:
    {
      return 2n;
    }
    case 7n:
    case 9n:
    case 69n:
    case 79n:
    case 80n:
    case 92n:
    case 93n:
    {
      return 5n;
    }
    case 10n:
    case 11n:
    case 12n:
    case 31n:
    case 32n:
    case 33n:
    {
      return xaAluriSize(nth(1n, ins), nth(2n, ins));
    }
    case 266n:
    {
      return xaAdd32riSize(nth(1n, ins), nth(2n, ins));
    }
    case 13n:
    {
      return xaTestriSize(nth(1n, ins), nth(2n, ins));
    }
    case 15n:
    case 16n:
    case 17n:
    {
      return 7n;
    }
    case 18n:
    case 19n:
    {
      return al_wrap((1n + xaRegHi(nth(1n, ins))));
    }
    case 20n:
    {
      return xaPushiSize(nth(1n, ins));
    }
    case 21n:
    case 227n:
    case 229n:
    case 230n:
    case 232n:
    case 237n:
    {
      return 1n;
    }
    case 34n:
    case 35n:
    case 36n:
    {
      return xaShiftriSize(nth(2n, ins));
    }
    case 37n:
    case 76n:
    case 78n:
    case 139n:
    case 235n:
    case 236n:
    {
      return 4n;
    }
    case 189n:
    {
      return 5n;
    }
    case 38n:
    case 143n:
    case 245n:
    {
      return al_wrap((3n + xaMemTailLen(nth(2n, ins), nth(3n, ins))));
    }
    case 40n:
    case 246n:
    {
      return al_wrap((3n + xaIdxDispTailLen(nth(2n, ins), xaIdxDisp(ins))));
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 248n:
    {
      return al_wrap((2n + xaIdxDispTailLen(nth(1n, ins), xaIdxDisp(ins))));
    }
    case 42n:
    case 44n:
    case 187n:
    case 247n:
    {
      return al_wrap((2n + xaIdxDispTailLen(nth(2n, ins), xaIdxDisp(ins))));
    }
    case 196n:
    case 197n:
    case 210n:
    case 211n:
    {
      return xaXidxSize(ins);
    }
    case 215n:
    case 216n:
    case 225n:
    {
      return 5n;
    }
    case 226n:
    {
      return 6n;
    }
    case 217n:
    case 218n:
    case 219n:
    case 222n:
    case 224n:
    case 221n:
    case 223n:
    {
      if (((nth(1n, ins) >= 8n) || (nth(2n, ins) >= 8n))) {
        return 5n;
      } else {
        return 4n;
      }
    }
    case 220n:
    {
      if ((nth(1n, ins) >= 8n)) {
        return 6n;
      } else {
        return 5n;
      }
    }
    case 46n:
    case 47n:
    {
      return 8n;
    }
    case 48n:
    {
      return al_len(nth(1n, ins));
    }
    case 49n:
    {
      return nth(1n, ins);
    }
    case 50n:
    {
      return xaAlign8Pad(pos);
    }
    case 51n:
    {
      return xaAlign16Pad(pos);
    }
    case 191n:
    {
      return xaAlignOpPad(ins, pos, 31n);
    }
    case 267n:
    {
      return xaAlignOpPad(ins, pos, 63n);
    }
    case 59n:
    case 60n:
    {
      return al_wrap((2n + xaRegHi(nth(1n, ins))));
    }
    case 70n:
    case 71n:
    {
      return 9n;
    }
    case 72n:
    case 74n:
    {
      return al_wrap((4n + xaMemTailLen(nth(1n, ins), nth(2n, ins))));
    }
    case 73n:
    {
      return al_wrap((3n + xaMemTailLen(nth(1n, ins), nth(2n, ins))));
    }
    case 77n:
    {
      return xaImm8Or32Size(nth(3n, ins));
    }
    case 82n:
    case 83n:
    case 84n:
    case 85n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 91n:
    case 94n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    case 116n:
    case 117n:
    case 118n:
    case 119n:
    case 168n:
    {
      if (((nth(1n, ins) >= 8n) || (nth(2n, ins) >= 8n))) {
        return 5n;
      } else {
        return 4n;
      }
    }
    case 81n:
    case 95n:
    case 97n:
    case 114n:
    {
      const tl = xaMemTailLen(nth(2n, ins), nth(3n, ins));
      if (((nth(1n, ins) >= 8n) || (nth(2n, ins) >= 8n))) {
        return al_wrap((4n + tl));
      } else {
        return al_wrap((3n + tl));
      }
    }
    case 96n:
    case 98n:
    case 115n:
    case 151n:
    {
      const tl = xaMemTailLen(nth(1n, ins), nth(2n, ins));
      if (((nth(1n, ins) >= 8n) || (nth(3n, ins) >= 8n))) {
        return al_wrap((4n + tl));
      } else {
        return al_wrap((3n + tl));
      }
    }
    case 103n:
    {
      return 2n;
    }
    case 104n:
    case 105n:
    case 186n:
    {
      return 3n;
    }
    case 106n:
    case 111n:
    case 121n:
    case 126n:
    case 127n:
    case 134n:
    {
      return al_wrap((4n + xaMemTailLen(nth(2n, ins), nth(3n, ins))));
    }
    case 107n:
    case 122n:
    case 128n:
    {
      return al_wrap((4n + xaMemTailLen(nth(1n, ins), nth(2n, ins))));
    }
    case 108n:
    case 109n:
    case 110n:
    case 113n:
    case 123n:
    case 124n:
    case 125n:
    case 129n:
    case 130n:
    case 131n:
    case 132n:
    case 133n:
    case 161n:
    case 162n:
    {
      return 5n;
    }
    case 112n:
    case 253n:
    case 254n:
    case 255n:
    case 257n:
    case 258n:
    case 264n:
    case 270n:
    {
      return 6n;
    }
    case 265n:
    {
      return 7n;
    }
    case 120n:
    {
      return al_wrap((2n + xaIdxDispTailLen(nth(2n, ins), xaIdxDisp(ins))));
    }
    case 140n:
    {
      if ((nth(2n, ins) >= 4n)) {
        return 4n;
      } else {
        return 3n;
      }
    }
    case 141n:
    {
      if ((nth(1n, ins) >= 4n)) {
        return 4n;
      } else {
        return 3n;
      }
    }
    case 142n:
    {
      return al_wrap((6n + xaMemTailLen(nth(1n, ins), nth(2n, ins))));
    }
    case 144n:
    {
      return al_wrap(((((nth(1n, ins) >= 8n) || (nth(3n, ins) >= 8n)) ? 3n : 2n) + xaMemTailLen(nth(1n, ins), nth(2n, ins))));
    }
    case 145n:
    {
      if ((nth(1n, ins) === 32n)) {
        return 3n;
      } else {
        return 4n;
      }
    }
    case 148n:
    {
      return al_wrap((2n + xaIdxDispTailLen(nth(2n, ins), nth(5n, ins))));
    }
    case 150n:
    {
      return 13n;
    }
    case 152n:
    case 153n:
    case 154n:
    case 158n:
    case 159n:
    case 160n:
    case 179n:
    case 181n:
    case 184n:
    case 185n:
    case 192n:
    case 193n:
    case 194n:
    case 195n:
    case 199n:
    case 201n:
    case 203n:
    case 204n:
    case 205n:
    case 206n:
    case 208n:
    case 209n:
    case 240n:
    case 241n:
    case 242n:
    {
      if (((nth(1n, ins) >= 8n) || (nth(2n, ins) >= 8n))) {
        return 5n;
      } else {
        return 4n;
      }
    }
    case 180n:
    {
      if ((nth(1n, ins) >= 8n)) {
        return 9n;
      } else {
        return 8n;
      }
    }
    case 164n:
    case 165n:
    case 166n:
    case 167n:
    case 172n:
    case 173n:
    case 174n:
    case 175n:
    case 176n:
    case 177n:
    case 178n:
    case 212n:
    case 213n:
    case 214n:
    case 249n:
    case 250n:
    case 251n:
    case 252n:
    case 256n:
    case 259n:
    case 260n:
    case 268n:
    case 269n:
    case 271n:
    case 272n:
    {
      return 5n;
    }
    case 169n:
    case 170n:
    case 198n:
    case 200n:
    case 202n:
    {
      if (((nth(1n, ins) >= 8n) || (nth(2n, ins) >= 8n))) {
        return 4n;
      } else {
        return 3n;
      }
    }
    case 171n:
    {
      return al_wrap((4n + xaMemTailLen(nth(2n, ins), nth(3n, ins))));
    }
    case 155n:
    case 156n:
    case 239n:
    {
      if (((nth(1n, ins) >= 8n) || (nth(2n, ins) >= 8n))) {
        return 6n;
      } else {
        return 5n;
      }
    }
    case 157n:
    case 262n:
    {
      if (((nth(1n, ins) >= 8n) || (nth(2n, ins) >= 8n))) {
        return 7n;
      } else {
        return 6n;
      }
    }
    case 163n:
    {
      if (((nth(1n, ins) >= 8n) || (nth(2n, ins) >= 8n))) {
        return 3n;
      } else {
        return 2n;
      }
    }
    case 238n:
    {
      if ((nth(1n, ins) >= 8n)) {
        return 3n;
      } else {
        return 2n;
      }
    }
    case 1n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 29n:
    case 30n:
    case 55n:
    case 56n:
    case 57n:
    case 58n:
    case 61n:
    case 62n:
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 67n:
    case 182n:
    case 244n:
    {
      return 3n;
    }
    default:
    {
      return xaX64MirUnknownErr(head(ins));
    }
  }
}

/** Return encoded byte size of push imm (2 bytes for i8, 5 bytes for i32). */
export function xaPushiSize(imm: unknown): unknown {
  if (al_truthy(xaI8Fits(imm))) {
    return 2n;
  } else {
    return 5n;
  }
}

/** Return exact byte size of mov-ri: 5/6 (u32 zero-ext), 7 (sign-ext i32), or 10 (full movabs i64). */
export function xaMovriSize(dst: unknown, imm: unknown): unknown {
  if (al_truthy(xaU32Fits(imm))) {
    return al_wrap((5n + xaRegHi(dst)));
  } else if (al_truthy(xaI32Fits(imm))) {
    return 7n;
  } else {
    return 10n;
  }
}

/** Return exact byte size of test-ri: compact 8-bit test for 0..127, else 7-byte REX.W test imm32. */
export function xaTestriSize(dst: unknown, imm: unknown): unknown {
  if (((imm >= 0n) && (imm <= 127n))) {
    return xaTestri8Size(dst);
  } else {
    return 7n;
  }
}

/** Return exact byte size of compact 8-bit test r8, imm8 (2 for al, 3 for cl/dl/bl, 4 with REX). */
export function xaTestri8Size(dst: unknown): unknown {
  if ((dst === 0n)) {
    return 2n;
  } else if ((dst <= 3n)) {
    return 3n;
  } else {
    return 4n;
  }
}

/** Size immediate encodings with ModR/M and either a sign-extended byte or a full imm32. */
export function xaImm8Or32Size(imm: unknown): unknown {
  if (al_truthy(xaI8Fits(imm))) {
    return 4n;
  } else {
    return 7n;
  }
}

/** Wide immediates targeting RAX can use the accumulator opcode without a ModR/M byte. */
export function xaAluriSize(dst: unknown, imm: unknown): unknown {
  if (al_truthy(xaI8Fits(imm))) {
    return 4n;
  } else if ((dst === 0n)) {
    return 6n;
  } else {
    return 7n;
  }
}

/** x86 has an implicit-one immediate shift encoding that omits the count byte. */
export function xaShiftriSize(cnt: unknown): unknown {
  if ((cnt === 1n)) {
    return 3n;
  } else {
    return 4n;
  }
}

/** Map register-register ALU/compare/test IR opcodes to their primary x86-64 opcode byte. */
export function xaAluRrOpcode(op: unknown): unknown {
  switch (op) {
    case 23n:
    {
      return 1n;
    }
    case 25n:
    {
      return 9n;
    }
    case 29n:
    {
      return 17n;
    }
    case 30n:
    {
      return 25n;
    }
    case 26n:
    {
      return 33n;
    }
    case 24n:
    {
      return 41n;
    }
    case 27n:
    {
      return 49n;
    }
    case 22n:
    {
      return 57n;
    }
    case 28n:
    {
      return 133n;
    }
    default:
    {
      return 137n;
    }
  }
}

/** Map register-immediate ALU IR opcodes to their ModR/M /reg opcode extension (0..7). */
export function xaAluRiExt(op: unknown): unknown {
  switch (op) {
    case 11n:
    {
      return 0n;
    }
    case 32n:
    {
      return 1n;
    }
    case 31n:
    {
      return 4n;
    }
    case 12n:
    {
      return 5n;
    }
    case 33n:
    {
      return 6n;
    }
    default:
    {
      return 7n;
    }
  }
}

/** Map unary/wide-mul/div IR opcodes (61..66) to their 0xF7 ModR/M /reg extension (2..7). */
export function xaUnaryExt(op: unknown): unknown {
  switch (op) {
    case 62n:
    {
      return 2n;
    }
    case 61n:
    {
      return 3n;
    }
    case 63n:
    {
      return 4n;
    }
    case 64n:
    {
      return 5n;
    }
    case 65n:
    {
      return 6n;
    }
    default:
    {
      return 7n;
    }
  }
}

/** Map shift IR opcodes (shl/shr/sar) to their 0xC1/0xD3 ModR/M /reg extension (4/5/7). */
export function xaShiftExt(op: unknown): unknown {
  switch (op) {
    case 34n:
    {
      return 4n;
    }
    case 35n:
    {
      return 5n;
    }
    default:
    {
      return 7n;
    }
  }
}

/** Linearly looks up a key in a small `(key . val)` alist (returning `nil` if absent) so small functions avoid hash-map allocation. */
export function xaAlistGetVal(k: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const e = head(xs);
    if (al_equal(head(e), k)) {
      return tail(e);
    } else {
      return xaAlistGetVal(k, tail(xs));
    }
  }
}

/** Looks up a label in a polymorphic table (`nil`, small alist, or hash map), returning its bound value or `nil`. */
export function xaLblGetVal(lbl: unknown, tbl: unknown): unknown {
  if ((tbl === null)) {
    return null;
  } else if (pairp(tbl)) {
    return xaAlistGetVal(lbl, tbl);
  } else {
    return (tbl.get(lbl) ?? null);
  }
}

/** Resolve a label's virtual address from the symbol table or abort on an undefined label. */
export function xaLookupLabel(lbl: unknown, tbl: unknown): unknown {
  const dst = xaLblGetVal(lbl, tbl);
  if ((dst === null)) {
    throw new Error(("Unknown x86 label: " + xaGasLbl(lbl)));
  } else {
    return dst;
  }
}

/** Represent cnt zero-padding bytes compactly as a negative integer run-length chunk. */
export function xaPushZerosRaw(cnt: unknown, acc: unknown): unknown {
  if ((cnt <= 0n)) {
    return acc;
  } else {
    return cons(al_wrap((0n - cnt)), acc);
  }
}

/** Push a non-empty raw byte string directly onto the packed machine-code chunk list. */
export function xaPushAsciiRaw(s: unknown, acc: unknown): unknown {
  if ((al_len(s) === 0n)) {
    return acc;
  } else {
    return cons(s, acc);
  }
}

/** Pack a REX.W register-register encoding directly, without dispatching each REX and ModR/M field separately. */
export function xaEncRrWord(opc: bigint, dst: bigint, src: bigint): bigint {
  return (216172782126366792n | (((src >= 8n) ? 4n : 0n) | (((dst >= 8n) ? 1n : 0n) | (al_wrap((opc << 8n)) | (al_wrap(((src & 7n) << 19n)) | al_wrap(((dst & 7n) << 16n)))))));
}

/** Encode 64-bit register-to-register mov (REX.W 0x89 ModRM) into a packed 3-byte chunk. */
export function xaEncMovrrRaw(dst: unknown, src: unknown, acc: unknown): unknown {
  return cons(xaEncRrWord(137n, dst, src), acc);
}

/** Encodes low opcodes (moves, branches, ALU and indexed memory ops) into packed byte chunks. */
// local
function xaEncInstRawLow(ins: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 0n:
    {
      return acc;
    }
    case 1n:
    {
      return xaEncMovrrRaw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 2n:
    {
      return xaEncMemopRaw(1n, 139n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 3n:
    {
      return xaEncMemopRaw(1n, 137n, nth(3n, ins), nth(1n, ins), nth(2n, ins), acc);
    }
    case 4n:
    {
      return xaEncMovriRaw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 5n:
    {
      return xaEncJccRaw(nth(1n, ins), nth(2n, ins), vaddr, lbls, acc);
    }
    case 6n:
    {
      return xaEncJccsRaw(nth(1n, ins), nth(2n, ins), vaddr, lbls, acc);
    }
    case 7n:
    {
      return xaEncRel5Raw(233n, nth(1n, ins), vaddr, lbls, acc);
    }
    case 8n:
    {
      return xaEncJmpsRawTo(nth(1n, ins), vaddr, lbls, acc);
    }
    case 9n:
    {
      return xaEncRel5Raw(232n, nth(1n, ins), vaddr, lbls, acc);
    }
    case 10n:
    case 11n:
    case 12n:
    case 31n:
    case 32n:
    case 33n:
    {
      return xaEncAluriRaw(op, nth(1n, ins), nth(2n, ins), acc);
    }
    case 13n:
    {
      return xaEncTestriRaw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 14n:
    {
      return xaEncMemopRaw(1n, 141n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 15n:
    {
      return xaEncRipopRaw(141n, nth(1n, ins), nth(2n, ins), vaddr, lbls, acc);
    }
    case 16n:
    {
      return xaEncRipopRaw(139n, nth(1n, ins), nth(2n, ins), vaddr, lbls, acc);
    }
    case 17n:
    {
      return xaEncRipopRaw(137n, nth(2n, ins), nth(1n, ins), vaddr, lbls, acc);
    }
    case 18n:
    {
      return xaEncPushpopRaw(80n, nth(1n, ins), acc);
    }
    case 19n:
    {
      return xaEncPushpopRaw(88n, nth(1n, ins), acc);
    }
    case 20n:
    {
      return xaEncPushiRaw(nth(1n, ins), acc);
    }
    case 21n:
    {
      return cons(xaPk1(195n), acc);
    }
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 29n:
    case 30n:
    {
      return xaEncAlurrRaw(ins, op, acc);
    }
    case 34n:
    case 35n:
    case 36n:
    {
      return xaEncShiftrRaw(op, nth(1n, ins), nth(2n, ins), acc);
    }
    case 37n:
    {
      return xaEncImulrrRaw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 38n:
    {
      return xaEncMovxRmRaw(182n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 39n:
    {
      return xaEncMemopRaw(0n, 136n, nth(3n, ins), nth(1n, ins), nth(2n, ins), acc);
    }
    case 40n:
    {
      return xaEncMovzxIdxDispRaw(182n, nth(1n, ins), nth(2n, ins), nth(3n, ins), xaIdxDisp(ins), acc);
    }
    case 41n:
    {
      return xaEncIdxopDispRaw(0n, 136n, nth(3n, ins), nth(1n, ins), nth(2n, ins), 0n, xaIdxDisp(ins), acc);
    }
    case 42n:
    {
      return xaEncIdxopDispRaw(0n, 139n, nth(1n, ins), nth(2n, ins), nth(3n, ins), 2n, xaIdxDisp(ins), acc);
    }
    case 43n:
    {
      return xaEncIdxopDispRaw(0n, 137n, nth(3n, ins), nth(1n, ins), nth(2n, ins), 2n, xaIdxDisp(ins), acc);
    }
    case 44n:
    {
      return xaEncIdxopDispRaw(1n, 139n, nth(1n, ins), nth(2n, ins), nth(3n, ins), 3n, xaIdxDisp(ins), acc);
    }
    case 45n:
    {
      return xaEncIdxopDispRaw(1n, 137n, nth(3n, ins), nth(1n, ins), nth(2n, ins), 3n, xaIdxDisp(ins), acc);
    }
    case 46n:
    {
      return xaPushU64Raw(nth(1n, ins), acc);
    }
    case 47n:
    {
      return xaPushU64Raw(xaLookupLabel(nth(1n, ins), lbls), acc);
    }
    case 48n:
    {
      return xaPushAsciiRaw(nth(1n, ins), acc);
    }
    case 49n:
    {
      return xaPushZerosRaw(nth(1n, ins), acc);
    }
    case 50n:
    {
      return xaPushZerosRaw(xaAlign8Pad(vaddr), acc);
    }
    case 51n:
    {
      return xaPushNopsRaw(xaAlign16Pad(vaddr), acc);
    }
    case 52n:
    {
      return cons(xaPk2(72n, 153n), acc);
    }
    case 53n:
    {
      return cons(xaPk2(15n, 5n), acc);
    }
    case 54n:
    {
      return cons(xaPk2(243n, 164n), acc);
    }
    case 55n:
    {
      return cons(xaPk3(243n, 72n, 165n), acc);
    }
    case 56n:
    {
      return xaEncMovrr32Raw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 57n:
    {
      return xaEncShiftclRaw(4n, nth(1n, ins), acc);
    }
    case 58n:
    {
      return xaEncShiftclRaw(5n, nth(1n, ins), acc);
    }
    case 59n:
    {
      return xaEncRegffRaw(2n, nth(1n, ins), acc);
    }
    case 60n:
    {
      return xaEncRegffRaw(4n, nth(1n, ins), acc);
    }
    case 67n:
    {
      return xaEncShiftclRaw(7n, nth(1n, ins), acc);
    }
    case 68n:
    {
      return cons(xaPk2(15n, 49n), acc);
    }
    case 69n:
    {
      return xaEncPopcntRaw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 70n:
    {
      return xaEncGsopRaw(139n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 71n:
    {
      return xaEncGsopRaw(137n, nth(2n, ins), nth(1n, ins), acc);
    }
    case 72n:
    {
      return xaEncLock0fRaw(193n, nth(3n, ins), nth(1n, ins), nth(2n, ins), acc);
    }
    case 73n:
    {
      return xaEncLockxchgRaw(nth(3n, ins), nth(1n, ins), nth(2n, ins), acc);
    }
    case 74n:
    {
      return xaEncLock0fRaw(177n, nth(3n, ins), nth(1n, ins), nth(2n, ins), acc);
    }
    case 75n:
    {
      return cons(xaPk2(243n, 144n), acc);
    }
    case 76n:
    {
      return xaEncCmovccRaw(nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 77n:
    {
      return xaEncImulrriRaw(nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 78n:
    {
      return xaEncBsfRaw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 79n:
    {
      return xaEncPfxRexwXrRaw(102n, 110n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 61n:
    case 62n:
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    {
      return xaEncUnaryRaw(op, nth(1n, ins), acc);
    }
    default:
    {
      return xaX64MirUnknownErr(op);
    }
  }
}

/** Encodes mid opcodes (GS, locks, SSE2 scalar, VEX and indexed ops) into packed byte chunks. */
// local
function xaEncInstRawMid(ins: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 80n:
    {
      return xaEncPfxRexwXrRaw(102n, 126n, nth(2n, ins), nth(1n, ins), acc);
    }
    case 81n:
    {
      return xaEncMovdquxmRaw(nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 82n:
    case 83n:
    case 85n:
    case 91n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    {
      return xaEncXxRaw(102n, (() => {
        switch (op) {
          case 82n:
          {
            return 116n;
          }
          case 83n:
          {
            return 235n;
          }
          case 85n:
          {
            return 108n;
          }
          case 91n:
          {
            return 46n;
          }
          case 99n:
          {
            return 88n;
          }
          case 100n:
          {
            return 89n;
          }
          case 101n:
          {
            return 20n;
          }
          default:
          {
            return 21n;
          }
        }
      })(), nth(1n, ins), nth(2n, ins), acc);
    }
    case 84n:
    {
      return xaEncPmovmskbRaw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 94n:
    case 117n:
    {
      return xaEncXxRaw(242n, (() => {
        switch (op) {
          case 86n:
          {
            return 88n;
          }
          case 87n:
          {
            return 92n;
          }
          case 88n:
          {
            return 89n;
          }
          case 89n:
          {
            return 94n;
          }
          case 90n:
          {
            return 81n;
          }
          case 94n:
          {
            return 16n;
          }
          default:
          {
            return 90n;
          }
        }
      })(), nth(1n, ins), nth(2n, ins), acc);
    }
    case 92n:
    {
      return xaEncPfxRexwXrRaw(242n, 42n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 93n:
    {
      return xaEncCvttsd2siRaw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 95n:
    case 97n:
    case 114n:
    {
      return xaEncPfxXmemRaw((() => {
        switch (op) {
          case 95n:
          {
            return 242n;
          }
          case 97n:
          {
            return 102n;
          }
          default:
          {
            return 243n;
          }
        }
      })(), 16n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 96n:
    case 98n:
    case 115n:
    {
      return xaEncPfxXmemRaw((() => {
        switch (op) {
          case 96n:
          {
            return 242n;
          }
          case 98n:
          {
            return 102n;
          }
          default:
          {
            return 243n;
          }
        }
      })(), 17n, nth(3n, ins), nth(1n, ins), nth(2n, ins), acc);
    }
    case 103n:
    {
      return cons(xaPk2(15n, 162n), acc);
    }
    case 104n:
    {
      return cons(xaPk3(15n, 1n, 208n), acc);
    }
    case 105n:
    {
      return cons(xaPk3(197n, 248n, 119n), acc);
    }
    case 106n:
    {
      return xaEncVexYmemRaw(1n, 16n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 107n:
    {
      return xaEncVexYmemRaw(1n, 17n, nth(3n, ins), nth(1n, ins), nth(2n, ins), acc);
    }
    case 108n:
    case 109n:
    case 113n:
    {
      return xaEncVexYyyRaw(1n, 0n, (() => {
        switch (op) {
          case 108n:
          {
            return 88n;
          }
          case 109n:
          {
            return 89n;
          }
          default:
          {
            return 239n;
          }
        }
      })(), nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 110n:
    {
      return xaEncVexRrrPpRaw(2n, 1n, 1n, (al_equal(nth(4n, ins), 0n) ? 0n : 1n), 184n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 111n:
    {
      return xaEncVexYmemRaw(2n, 25n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 112n:
    {
      return xaEncVextractf128Raw(nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 116n:
    case 118n:
    case 119n:
    {
      return xaEncXxRaw(243n, (() => {
        switch (op) {
          case 116n:
          {
            return 90n;
          }
          case 118n:
          {
            return 88n;
          }
          default:
          {
            return 89n;
          }
        }
      })(), nth(1n, ins), nth(2n, ins), acc);
    }
    case 120n:
    {
      return xaEncIdxopDispRaw(1n, 99n, nth(1n, ins), nth(2n, ins), nth(3n, ins), 2n, xaIdxDisp(ins), acc);
    }
    case 121n:
    {
      return xaEncVexYmemPpRaw(1n, 0n, 16n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 122n:
    {
      return xaEncVexYmemPpRaw(1n, 0n, 17n, nth(3n, ins), nth(1n, ins), nth(2n, ins), acc);
    }
    case 123n:
    {
      return xaEncVexYyyPpRaw(1n, 0n, 0n, 88n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 124n:
    {
      return xaEncVexYyyPpRaw(1n, 0n, 0n, 89n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 125n:
    {
      return xaEncVexRrrPpRaw(2n, 1n, 0n, (al_equal(nth(4n, ins), 0n) ? 0n : 1n), 184n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 126n:
    {
      return xaEncVexYmemPpRaw(2n, 1n, 24n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 127n:
    {
      return xaEncVexYmemPpRaw(1n, 2n, 111n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 128n:
    {
      return xaEncVexYmemPpRaw(1n, 2n, 127n, nth(3n, ins), nth(1n, ins), nth(2n, ins), acc);
    }
    case 129n:
    {
      return xaEncVexYyyPpRaw(1n, 1n, 0n, 254n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    default:
    {
      return xaX64MirUnknownErr(op);
    }
  }
}

/** Encodes high opcodes (32-bit, AVX, SHA-NI and GS-base ops) into packed byte chunks. */
// local
function xaEncInstRawHigh(ins: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 135n:
    {
      return xaEncMemop32Raw(139n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 261n:
    {
      return xaEncMemopRaw(1n, 99n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 263n:
    {
      const b = nth(1n, ins);
      const k = nth(2n, ins);
      return cons(
        xaPk4(xaRex(1n, xaRegHi(k), 0n, xaRegHi(b)), 15n, 163n, xaModrm(3n, xaRegLo(k), xaRegLo(b))),
        acc
      );
    }
    case 266n:
    {
      return xaEncAdd32riRaw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 136n:
    {
      return xaEncMemop32Raw(137n, nth(3n, ins), nth(1n, ins), nth(2n, ins), acc);
    }
    case 137n:
    {
      return xaEncRor32Raw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 183n:
    {
      return xaEncRor64Raw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 182n:
    {
      throw new Error("xa-enc-inst-raw: op 182 is the Win64 page-probe pseudo-op, valid only in a Win64 object");
    }
    case 138n:
    {
      return xaEncBswap32Raw(nth(1n, ins), acc);
    }
    case 207n:
    {
      return xaEncBswap64Raw(nth(1n, ins), acc);
    }
    case 139n:
    {
      return xaEncBsrRaw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 134n:
    {
      return xaEncVexYmemPpRaw(1n, 0n, 90n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 130n:
    {
      return xaEncVexYyyPpRaw(2n, 1n, 0n, 64n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 131n:
    {
      return xaEncVexYyyPpRaw(1n, 1n, 0n, 116n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 132n:
    {
      return xaEncVexYyPpRaw(1n, 1n, 215n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 133n:
    {
      return xaEncVexYyPpRaw(2n, 1n, 120n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 140n:
    {
      return xaEncSetccRaw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 141n:
    {
      return xaEncMovzxRbRaw(nth(1n, ins), acc);
    }
    case 142n:
    {
      return xaEncMovMi64Raw(nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 143n:
    {
      return xaEncMovxRmRaw(191n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 144n:
    {
      return xaEncMovMr16Raw(nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 145n:
    {
      return xaEncMovsxRrRaw(nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 148n:
    {
      return xaEncIdxopDispRaw(1n, 141n, nth(1n, ins), nth(2n, ins), nth(3n, ins), nth(4n, ins), nth(5n, ins), acc);
    }
    case 150n:
    {
      return xaEncMovGsi64Raw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 151n:
    {
      return xaEncPfxXmemRaw(243n, 127n, nth(3n, ins), nth(1n, ins), nth(2n, ins), acc);
    }
    case 152n:
    case 153n:
    case 154n:
    case 168n:
    case 179n:
    case 181n:
    case 192n:
    case 193n:
    case 194n:
    case 195n:
    case 199n:
    case 201n:
    case 203n:
    case 204n:
    case 205n:
    case 206n:
    case 208n:
    case 209n:
    {
      return xaEncXxRaw(102n, (() => {
        switch (op) {
          case 152n:
          {
            return 111n;
          }
          case 153n:
          {
            return 109n;
          }
          case 154n:
          {
            return 254n;
          }
          case 168n:
          {
            return 239n;
          }
          case 179n:
          {
            return 252n;
          }
          case 181n:
          {
            return 100n;
          }
          case 192n:
          {
            return 212n;
          }
          case 193n:
          {
            return 251n;
          }
          case 194n:
          {
            return 92n;
          }
          case 195n:
          {
            return 219n;
          }
          case 199n:
          {
            return 250n;
          }
          case 201n:
          {
            return 93n;
          }
          case 203n:
          {
            return 95n;
          }
          case 204n:
          {
            return 102n;
          }
          case 205n:
          {
            return 244n;
          }
          case 206n:
          {
            return 98n;
          }
          case 208n:
          {
            return 94n;
          }
          default:
          {
            return 81n;
          }
        }
      })(), nth(1n, ins), nth(2n, ins), acc);
    }
    case 169n:
    case 170n:
    case 198n:
    case 200n:
    case 202n:
    {
      return xaEnc0fXxRaw((() => {
        switch (op) {
          case 169n:
          {
            return 88n;
          }
          case 170n:
          {
            return 89n;
          }
          case 198n:
          {
            return 92n;
          }
          case 200n:
          {
            return 93n;
          }
          default:
          {
            return 95n;
          }
        }
      })(), nth(1n, ins), nth(2n, ins), acc);
    }
    case 158n:
    case 159n:
    case 160n:
    case 240n:
    case 241n:
    case 242n:
    {
      return xaEnc0f38XxRaw((() => {
        switch (op) {
          case 158n:
          {
            return 203n;
          }
          case 159n:
          {
            return 204n;
          }
          case 160n:
          {
            return 205n;
          }
          case 240n:
          {
            return 200n;
          }
          case 241n:
          {
            return 201n;
          }
          default:
          {
            return 202n;
          }
        }
      })(), nth(1n, ins), nth(2n, ins), acc);
    }
    case 155n:
    {
      return xaEncXxiRaw(102n, 112n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 156n:
    {
      return xaEncPfx0f38XxRaw(102n, 0n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 157n:
    {
      return xaEncPfx0f3aXxiRaw(102n, 15n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 262n:
    {
      return xaEncPfx0f3aXxiRaw(102n, 11n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 239n:
    {
      return xaEnc0f3aXxiRaw(204n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 243n:
    {
      return cons(xaPk2(243n, 170n), acc);
    }
    case 244n:
    {
      return cons(xaPk3(243n, 72n, 171n), acc);
    }
    case 245n:
    {
      return xaEncMovxRmRaw(183n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 246n:
    {
      return xaEncMovzxIdxDispRaw(183n, nth(1n, ins), nth(2n, ins), nth(3n, ins), xaIdxDisp(ins), acc);
    }
    case 247n:
    {
      return xaEncIdxopDispRaw(0n, 139n, nth(1n, ins), nth(2n, ins), nth(3n, ins), 0n, xaIdxDisp(ins), acc);
    }
    case 248n:
    {
      return xaEncIdxopDispRaw(0n, 137n, nth(3n, ins), nth(1n, ins), nth(2n, ins), 0n, xaIdxDisp(ins), acc);
    }
    case 161n:
    {
      return xaEncVexRrrPpRaw(2n, 1n, 1n, 0n, 185n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 162n:
    {
      return xaEncVexRrrPpRaw(2n, 1n, 0n, 0n, 185n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 163n:
    {
      return xaEncXorrr32Raw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 164n:
    {
      return xaEncVexYyPpRaw(1n, 1n, 40n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 165n:
    {
      return xaEncVexYyPpRaw(2n, 1n, 25n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 166n:
    {
      return xaEncVexYyPpRaw(2n, 1n, 24n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 167n:
    {
      return xaEncVexYyPpRaw(1n, 0n, 90n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 171n:
    {
      return xaEncVexYmemPpRaw(2n, 1n, 37n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 172n:
    {
      return xaEncVexYyyPpRaw(1n, 1n, 0n, 212n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 173n:
    {
      return xaEncVexYyPpRaw(2n, 1n, 37n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 174n:
    {
      return xaEncVexYyyPpRaw(1n, 1n, 0n, 235n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 175n:
    {
      return xaEncVexYyyRaw(2n, 1n, 168n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 176n:
    {
      return xaEncVexYyyPpRaw(2n, 1n, 0n, 168n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 177n:
    {
      return xaEncGsbaseRaw(1n, nth(1n, ins), acc);
    }
    case 178n:
    {
      return xaEncGsbaseRaw(3n, nth(1n, ins), acc);
    }
    case 180n:
    {
      return xaEncMovdquXripRaw(nth(1n, ins), nth(2n, ins), vaddr, lbls, acc);
    }
    case 184n:
    {
      return xaEncXxRaw(242n, 93n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 185n:
    {
      return xaEncXxRaw(242n, 95n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 212n:
    {
      return xaEncVexYyyRaw(1n, 0n, 92n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 213n:
    {
      return xaEncVexYyyRaw(1n, 0n, 94n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 214n:
    {
      return xaEncVexYyPpRaw(1n, 1n, 81n, nth(1n, ins), nth(2n, ins), acc);
    }
    case 186n:
    {
      return xaEncFenceRaw(nth(1n, ins), acc);
    }
    case 187n:
    {
      return xaEncIdxopDispRaw(1n, 139n, nth(1n, ins), nth(2n, ins), nth(3n, ins), 0n, xaIdxDisp(ins), acc);
    }
    case 188n:
    {
      return xaEncIdxopDispRaw(1n, 137n, nth(3n, ins), nth(1n, ins), nth(2n, ins), 0n, xaIdxDisp(ins), acc);
    }
    case 196n:
    {
      return xaEncPfxXidxRaw(242n, 16n, nth(1n, ins), nth(2n, ins), nth(3n, ins), nth(5n, ins), nth(4n, ins), acc);
    }
    case 197n:
    {
      return xaEncPfxXidxRaw(243n, 16n, nth(1n, ins), nth(2n, ins), nth(3n, ins), nth(5n, ins), nth(4n, ins), acc);
    }
    case 210n:
    case 211n:
    {
      return xaEncVsibRaw(ins, acc);
    }
    case 215n:
    case 216n:
    case 217n:
    case 218n:
    case 219n:
    case 220n:
    case 221n:
    case 222n:
    case 223n:
    case 224n:
    case 225n:
    case 226n:
    {
      return xaEncFpxRaw(op, ins, acc);
    }
    case 227n:
    case 229n:
    case 230n:
    case 232n:
    case 237n:
    {
      return cons(
        xaPk1(
          (() => {
            switch (op) {
              case 227n:
              {
                return 236n;
              }
              case 229n:
              {
                return 237n;
              }
              case 230n:
              {
                return 238n;
              }
              case 232n:
              {
                return 239n;
              }
              default:
              {
                return 244n;
              }
            }
          })()
        ),
        acc
      );
    }
    case 228n:
    case 231n:
    case 233n:
    case 234n:
    {
      return cons(
        (() => {
          switch (op) {
            case 228n:
            {
              return xaPk2(102n, 237n);
            }
            case 231n:
            {
              return xaPk2(102n, 239n);
            }
            case 233n:
            {
              return xaPk2(15n, 50n);
            }
            default:
            {
              return xaPk2(15n, 48n);
            }
          }
        })(),
        acc
      );
    }
    case 235n:
    {
      const r = xaChkReg16(nth(1n, ins), "rdrand");
      return cons(xaPk4((72n | xaRegHi(r)), 15n, 199n, (240n | (r & 7n))), acc);
    }
    case 236n:
    {
      const r = xaChkReg16(nth(1n, ins), "rdseed");
      return cons(xaPk4((72n | xaRegHi(r)), 15n, 199n, (248n | (r & 7n))), acc);
    }
    case 238n:
    {
      return xaEncDiv32Raw(nth(1n, ins), acc);
    }
    case 189n:
    {
      return xaEncTzcntRaw(nth(1n, ins), nth(2n, ins), acc);
    }
    case 191n:
    {
      return xaPushNopsRaw(xaAlignOpPad(ins, vaddr, 31n), acc);
    }
    case 267n:
    {
      return xaPushNopsRaw(xaAlignOpPad(ins, vaddr, 63n), acc);
    }
    case 190n:
    {
      return xaEncIdxopDispRaw(1n, xaAluRrOpcode(nth(5n, ins)), nth(3n, ins), nth(1n, ins), nth(2n, ins), 0n, nth(4n, ins), acc);
    }
    default:
    {
      return xaX64MirUnknownErr(op);
    }
  }
}

/**
 * Encode x86-64 hardware fence opcode 186: 0=lfence (0F AE E8), 1=sfence (0F AE F8), 2=mfence (0F AE F0).
 * Note: x86-64 sfence orders stores only (not a full release fence on loads); mfence is the full fence.
 */
export function xaEncFenceRaw(k: unknown, acc: unknown): unknown {
  if ((k === 0n)) {
    return cons(xaPk3(15n, 174n, 232n), acc);
  } else if ((k === 1n)) {
    return cons(xaPk3(15n, 174n, 248n), acc);
  } else if ((k === 2n)) {
    return cons(xaPk3(15n, 174n, 240n), acc);
  } else {
    throw new Error(("xa-enc-fence-raw: invalid fence kind (expected 0=lfence, 1=sfence, 2=mfence): " + al_str(k)));
  }
}

/** Direct x86-64/SSE/AVX2/SHA-NI binary encoder emitting packed byte chunks. */
export function xaEncInstRaw(ins: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  const op = head(ins);
  if ((op < 80n)) {
    return xaEncInstRawLow(ins, vaddr, lbls, acc);
  } else if ((op < 130n)) {
    return xaEncInstRawMid(ins, vaddr, lbls, acc);
  } else if ((((op >= 249n) && (op <= 260n)) ||
    (op === 264n) ||
    (op === 265n) ||
    ((op >= 268n) && (op <= 272n)))) {
    return xaEncAvx2IntRaw(op, ins, acc);
  } else {
    return xaEncInstRawHigh(ins, vaddr, lbls, acc);
  }
}

/** Validate a 1-bit AVX2 128-bit lane selector immediate (0 or 1). */
// local
function xaChkU1(n: unknown, what: unknown): unknown {
  if ((numberp(n) && (!f64p(n)) && ((n === 0n) || (n === 1n)))) {
    return n;
  } else {
    throw new Error(("Invalid 0..1 lane immediate in " + what + ": " + al_str(n)));
  }
}

/** Encode first-class 256-bit AVX/AVX2/AVX-512VL+DQ & VEX.128 vmovq opcodes 249..260, 264..265, 268..272. */
export function xaEncAvx2IntRaw(op: unknown, ins: unknown, acc: unknown): unknown {
  const d = xaChkReg16(nth(1n, ins), "avx2-int");
  const s = xaChkReg16(nth(2n, ins), "avx2-int");
  switch (op) {
    case 249n:
    case 250n:
    case 251n:
    case 252n:
    case 268n:
    case 269n:
    {
      return xaEncVexYyyPpRaw(1n, 1n, 0n, (() => {
        switch (op) {
          case 249n:
          {
            return 251n;
          }
          case 250n:
          {
            return 219n;
          }
          case 251n:
          {
            return 244n;
          }
          case 268n:
          {
            return 100n;
          }
          case 269n:
          {
            return 102n;
          }
          default:
          {
            return 108n;
          }
        }
      })(), d, s, xaChkReg16(nth(3n, ins), "avx2-int"), acc);
    }
    case 253n:
    case 254n:
    {
      const b1 = xaVexB1(0n, xaRegHi(s), 1n);
      const b2 = xaVexB2Pp(0n, d, 1n, 1n);
      const mrm = xaModrm(3n, ((op === 253n) ? 2n : 6n), xaRegLo(s));
      const ib = xaChkU8(nth(3n, ins), "vpsrlq/vpsllq");
      return cons(xaPk6(196n, b1, b2, 115n, mrm, ib), acc);
    }
    case 255n:
    {
      const b1 = xaVexB1(xaRegHi(d), xaRegHi(s), 1n);
      const b2 = xaVexB2Pp(0n, 0n, 1n, 1n);
      const mrm = xaModrm(3n, xaRegLo(d), xaRegLo(s));
      const ib = xaChkU8(nth(3n, ins), "vpshufd");
      return cons(xaPk6(196n, b1, b2, 112n, mrm, ib), acc);
    }
    case 256n:
    {
      return xaEncVexYyPpRaw(2n, 1n, 89n, d, s, acc);
    }
    case 257n:
    {
      const s2 = xaChkReg16(nth(3n, ins), "vinserti128");
      const ib = xaChkU1(nth(4n, ins), "vinserti128");
      const b1 = xaVexB1(xaRegHi(d), xaRegHi(s2), 3n);
      const b2 = xaVexB2Pp(0n, s, 1n, 1n);
      const mrm = xaModrm(3n, xaRegLo(d), xaRegLo(s2));
      return cons(xaPk6(196n, b1, b2, 56n, mrm, ib), acc);
    }
    case 258n:
    {
      const ib = xaChkU1(nth(3n, ins), "vextracti128");
      const b1 = xaVexB1(xaRegHi(s), xaRegHi(d), 3n);
      const b2 = xaVexB2Pp(0n, 0n, 1n, 1n);
      const mrm = xaModrm(3n, xaRegLo(s), xaRegLo(d));
      return cons(xaPk6(196n, b1, b2, 57n, mrm, ib), acc);
    }
    case 259n:
    {
      return xaEncVexRrrPpRaw(1n, 1n, 1n, 0n, 110n, d, 0n, s, acc);
    }
    case 260n:
    {
      return xaEncVexRrrPpRaw(1n, 1n, 1n, 0n, 126n, s, 0n, d, acc);
    }
    case 264n:
    {
      const s2 = xaChkReg16(nth(3n, ins), "vpmullq");
      const b1 = (82n | (al_wrap((al_wrap((1n - xaRegHi(d))) << 7n)) | al_wrap((al_wrap((1n - xaRegHi(s2))) << 5n))));
      return cons(
        xaPk6(
          98n,
          b1,
          (133n | al_wrap((al_wrap((15n - s)) << 3n))),
          40n,
          64n,
          xaModrm(3n, xaRegLo(d), xaRegLo(s2))
        ),
        acc
      );
    }
    case 265n:
    {
      const ib = xaChkU8(nth(3n, ins), "vprolq");
      const b1 = (209n | al_wrap((al_wrap((1n - xaRegHi(s))) << 5n)));
      return cons(
        xaPk1(ib),
        cons(
          xaPk6(98n, b1, (133n | al_wrap((al_wrap((15n - d)) << 3n))), 40n, 114n, xaModrm(3n, 1n, xaRegLo(s))),
          acc
        )
      );
    }
    case 270n:
    {
      const s2 = xaChkReg16(nth(3n, ins), "vcmppd");
      const ib = nth(4n, ins);
      if ((numberp(ib) && (!f64p(ib)) && (ib >= 0n) && (ib <= 31n))) {
        return cons(
          xaPk6(
            196n,
            xaVexB1(xaRegHi(d), xaRegHi(s2), 1n),
            xaVexB2Pp(0n, s, 1n, 1n),
            194n,
            xaModrm(3n, xaRegLo(d), xaRegLo(s2)),
            ib
          ),
          acc
        );
      } else {
        throw new Error(("vcmppd: predicate imm8 out of range 0..31: " + al_str(ib)));
      }
    }
    case 271n:
    case 272n:
    {
      return xaEncVexYyPpRaw(1n, ((op === 271n) ? 0n : 1n), 80n, d, s, acc);
    }
    default:
    {
      return xaX64MirUnknownErr(op);
    }
  }
}

/** Render first-class 256-bit AVX/AVX2/AVX-512VL+DQ & VEX.128 vmovq opcodes 249..260, 264..265, 268..272 in Intel-syntax GAS. */
export function xaGasAvx2Int(op: unknown, ins: unknown): unknown {
  const d = xaChkReg16(nth(1n, ins), "avx2-int");
  const s = xaChkReg16(nth(2n, ins), "avx2-int");
  switch (op) {
    case 249n:
    case 250n:
    case 251n:
    case 252n:
    case 264n:
    case 268n:
    case 269n:
    {
      return xaGasYyy(
        (() => {
          switch (op) {
            case 249n:
            {
              return "  vpsubq ";
            }
            case 250n:
            {
              return "  vpand ";
            }
            case 251n:
            {
              return "  vpmuludq ";
            }
            case 264n:
            {
              return "  vpmullq ";
            }
            case 268n:
            {
              return "  vpcmpgtb ";
            }
            case 269n:
            {
              return "  vpcmpgtd ";
            }
            default:
            {
              return "  vpunpcklqdq ";
            }
          }
        })(),
        d,
        s,
        xaChkReg16(nth(3n, ins), "avx2-int")
      );
    }
    case 253n:
    case 254n:
    case 255n:
    case 265n:
    {
      return xaCat5(
        (() => {
          switch (op) {
            case 253n:
            {
              return "  vpsrlq ";
            }
            case 254n:
            {
              return "  vpsllq ";
            }
            case 265n:
            {
              return "  vprolq ";
            }
            default:
            {
              return "  vpshufd ";
            }
          }
        })(),
        xaYmmName(d),
        ", ",
        xaYmmName(s),
        xaCat3(", ", al_str(xaChkU8(nth(3n, ins), "avx2-int")), "\n")
      );
    }
    case 256n:
    {
      return xaCat5("  vpbroadcastq ", xaYmmName(d), ", ", xaXmmName(s), "\n");
    }
    case 257n:
    {
      return xaCat5(
        "  vinserti128 ",
        xaYmmName(d),
        ", ",
        xaYmmName(s),
        xaCat5(
          ", ",
          xaXmmName(xaChkReg16(nth(3n, ins), "vinserti128")),
          ", ",
          al_str(xaChkU1(nth(4n, ins), "vinserti128")),
          "\n"
        )
      );
    }
    case 258n:
    {
      return xaCat5(
        "  vextracti128 ",
        xaXmmName(d),
        ", ",
        xaYmmName(s),
        xaCat3(", ", al_str(xaChkU1(nth(3n, ins), "vextracti128")), "\n")
      );
    }
    case 259n:
    {
      return xaCat5("  vmovq ", xaXmmName(d), ", ", xaRegName(s), "\n");
    }
    case 260n:
    {
      return xaCat5("  vmovq ", xaRegName(d), ", ", xaXmmName(s), "\n");
    }
    case 270n:
    {
      const ib = nth(4n, ins);
      if ((numberp(ib) && (!f64p(ib)) && (ib >= 0n) && (ib <= 31n))) {
        return xaCat5(
          "  vcmppd ",
          xaYmmName(d),
          ", ",
          xaYmmName(s),
          xaCat5(", ", xaYmmName(xaChkReg16(nth(3n, ins), "vcmppd")), ", ", al_str(ib), "\n")
        );
      } else {
        throw new Error(("vcmppd: predicate imm8 out of range 0..31: " + al_str(ib)));
      }
    }
    case 271n:
    case 272n:
    {
      return xaCat5(((op === 271n) ? "  vmovmskps " : "  vmovmskpd "), xaReg32Name(d), ", ", xaYmmName(s), "\n");
    }
    default:
    {
      return xaX64MirUnknownErr(op);
    }
  }
}

/** Encode rdgsbase (ext=1: F3 REX.W 0F AE /1) or wrgsbase (ext=3: F3 REX.W 0F AE /3) for 64-bit GPR r. */
export function xaEncGsbaseRaw(ext: unknown, r: unknown, acc: unknown): unknown {
  return cons(xaPk5(243n, xaRexB(xaRegHi(r)), 15n, 174n, xaModrm(3n, ext, xaRegLo(r))), acc);
}

/** Encode a 2-byte short unconditional jump (0xEB rel8), failing closed if target exceeds i8. */
export function xaEncJmpsRawTo(lbl: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  const dst = xaLookupLabel(lbl, lbls);
  const nxt = al_wrap((vaddr + 2n));
  const rel = al_wrap((dst - nxt));
  if ((xaI8Fits(rel) === null)) {
    throw new Error(("Short jmp out of range: " + xaGasLbl(lbl)));
  } else {
    return cons(xaPk2(235n, rel), acc);
  }
}

/** Encode a 2-byte short conditional jump (0x70+cc rel8), failing closed if target exceeds i8. */
export function xaEncJccsRaw(cc: unknown, lbl: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  const ccnum = xaCcCode(cc);
  const dst = xaLookupLabel(lbl, lbls);
  const nxt = al_wrap((vaddr + 2n));
  const rel = al_wrap((dst - nxt));
  if ((xaI8Fits(rel) === null)) {
    throw new Error(("Short jcc out of range: " + xaGasLbl(lbl)));
  } else {
    const opc = al_wrap((112n + ccnum));
    return cons(xaPk2(opc, rel), acc);
  }
}

/** Encodes a 5-byte PC-relative `jmp`/`call` (`opc` + checked `rel32` from `vaddr+5`) using a pre-resolved target address. */
export function xaEncRel5Dst(opc: unknown, lbl: unknown, dst: unknown, vaddr: unknown, acc: unknown): unknown {
  const nxt = al_wrap((vaddr + 5n));
  const rel = xaChkI32Lbl(al_wrap((dst - nxt)), lbl);
  return cons((360287970189639680n | (opc | al_wrap(((rel & 4294967295n) << 8n)))), acc);
}

/** Encode a 5-byte rel32 direct jmp (0xE9) or call (0xE8) relative to the next instruction vaddr. */
export function xaEncRel5Raw(opc: unknown, lbl: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  return xaEncRel5Dst(opc, lbl, xaLookupLabel(lbl, lbls), vaddr, acc);
}

/** Encodes a 6-byte near `jcc` (`0F 80+cc` + checked `rel32` from `vaddr+6`) using a pre-resolved target address. */
export function xaEncJccDst(cc: unknown, lbl: unknown, dst: unknown, vaddr: unknown, acc: unknown): unknown {
  const ccnum = xaCcCode(cc);
  const nxt = al_wrap((vaddr + 6n));
  const rel = xaChkI32Lbl(al_wrap((dst - nxt)), lbl);
  return cons(
    (432345564227567631n | (al_wrap((al_wrap((128n + ccnum)) << 8n)) | al_wrap(((rel & 4294967295n) << 16n)))),
    acc
  );
}

/** Encode a 6-byte near conditional jump (0x0F 0x80+cc rel32) relative to the next instruction vaddr. */
export function xaEncJccRaw(cc: unknown, lbl: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  return xaEncJccDst(cc, lbl, xaLookupLabel(lbl, lbls), vaddr, acc);
}

/** Encode a 32-bit zero-extending mov r32, r32 (REX 0x89 ModRM). */
export function xaEncMovrr32Raw(dst: unknown, src: unknown, acc: unknown): unknown {
  const rex = xaRex(0n, xaRegHi(src), 0n, xaRegHi(dst));
  const mrm = xaModrm(3n, xaRegLo(src), xaRegLo(dst));
  return cons(xaPk3(rex, 137n, mrm), acc);
}

/** Emit a 32-bit XOR with only the REX bits needed to address extended registers. */
export function xaEncXorrr32Raw(dst: unknown, src: unknown, acc: unknown): unknown {
  const r = xaRegHi(src);
  const b = xaRegHi(dst);
  const mrm = xaModrm(3n, xaRegLo(src), xaRegLo(dst));
  if (((r | b) === 0n)) {
    return cons(xaPk2(49n, mrm), acc);
  } else {
    return cons(xaPk3(xaRex(0n, r, 0n, b), 49n, mrm), acc);
  }
}

/** Assert that a register number lies in 0..15 (exact integer, never f64) before emitting REX/ModRM bits. */
export function xaChkReg16(r: unknown, what: unknown): unknown {
  if ((numberp(r) && (!f64p(r)) && (r >= 0n) && (r <= 15n))) {
    return r;
  } else {
    throw new Error((what + ": register out of range 0..15: " + al_str(r)));
  }
}

/**
 * 32-bit forms: the REX prefix (0x40|R<<2|B) is emitted only when an extension bit is needed
 * Encode 32-bit immediate rotate-right (optional REX.B 0xC1 /1 imm8) with range checks.
 */
export function xaEncRor32Raw(dst: unknown, cnt: unknown, acc: unknown): unknown {
  const d = xaChkReg16(dst, "ror-ri32");
  const mrm = xaModrm(3n, 1n, xaRegLo(d));
  const c = xaChkShift(cnt);
  if ((xaRegHi(d) === 1n)) {
    return cons(xaPk4(65n, 193n, mrm, c), acc);
  } else {
    return cons(xaPk3(193n, mrm, c), acc);
  }
}

/** Encode the 64-bit rotate `ror r64, imm8` (REX.W 0xC1 /1 ib, always 4 bytes) emitted for the AIR-L rotate idiom. */
export function xaEncRor64Raw(dst: unknown, cnt: unknown, acc: unknown): unknown {
  const d = xaChkReg16(dst, "ror-ri64");
  const mrm = xaModrm(3n, 1n, xaRegLo(d));
  if (((cnt >= 0n) && (cnt <= 63n))) {
    return cons(xaPk4(xaRex(1n, 0n, 0n, xaRegHi(d)), 193n, mrm, cnt), acc);
  } else {
    throw new Error(("ror-ri64: rotate count out of range 0..63: " + al_str(cnt)));
  }
}

/** Encode 32-bit byte-swap (optional REX.B 0x0F 0xC8+rd) for big-endian/hash conversions. */
export function xaEncBswap32Raw(dst: unknown, acc: unknown): unknown {
  const d = xaChkReg16(dst, "bswap32");
  if ((xaRegHi(d) === 1n)) {
    return cons(xaPk3(65n, 15n, al_wrap((200n + xaRegLo(d)))), acc);
  } else {
    return cons(xaPk2(15n, al_wrap((200n + xaRegLo(d)))), acc);
  }
}

/** Encode 64-bit byte-swap (REX.W [+ REX.B] 0x0F 0xC8+rd) for big-endian/hash conversions. */
export function xaEncBswap64Raw(dst: unknown, acc: unknown): unknown {
  const d = xaChkReg16(dst, "bswap64");
  return cons(xaPk3(al_wrap((72n + xaRegHi(d))), 15n, al_wrap((200n + xaRegLo(d)))), acc);
}

/** mov r32,[m] (opc 139) / mov [m],r32 (opc 137): REX only for r8-r15 */
export function xaEncMemop32Raw(opc: unknown, r: unknown, base: unknown, disp: unknown, acc: unknown): unknown {
  const rr = xaChkReg16(r, "mov r32,[m]");
  const bb = xaChkReg16(base, "mov r32,[m]");
  if (((xaRegHi(rr) === 0n) && (xaRegHi(bb) === 0n))) {
    return xaEncMemop32Nr(opc, rr, bb, disp, acc);
  } else {
    return xaEncMemopRaw(0n, opc, rr, bb, disp, acc);
  }
}

/** Encode 32-bit memory load/store without a REX prefix when both registers are in rax..rdi. */
export function xaEncMemop32Nr(opc: unknown, r: unknown, base: unknown, disp: unknown, acc: unknown): unknown {
  const rl = xaRegLo(r);
  const bl = xaRegLo(base);
  const hassib = al_equal(bl, 4n);
  if ((al_equal(disp, 0n) && (!(al_equal(bl, 5n))))) {
    if (al_truthy(hassib)) {
      return cons(xaPk3(opc, xaModrm(0n, rl, bl), 36n), acc);
    } else {
      return cons(xaPk2(opc, xaModrm(0n, rl, bl)), acc);
    }
  } else if (al_truthy(xaI8Fits(disp))) {
    if (al_truthy(hassib)) {
      return cons(xaPk4(opc, xaModrm(1n, rl, bl), 36n, disp), acc);
    } else {
      return cons(xaPk3(opc, xaModrm(1n, rl, bl), disp), acc);
    }
  } else {
    const d32 = xaChkI32(disp, "mem32");
    if (al_truthy(hassib)) {
      return cons(xaPk1U32(36n, d32), cons(xaPk2(opc, xaModrm(2n, rl, bl)), acc));
    } else {
      return cons(xaPk2U32(opc, xaModrm(2n, rl, bl), d32), acc);
    }
  }
}

/** Validate that a 32-bit rotate immediate lies in 0..31 before encoding. */
export function xaChkShift(n: unknown): unknown {
  if (((n >= 0n) && (n <= 31n))) {
    return n;
  } else {
    throw new Error(("ror-ri32: rotate count out of range 0..31: " + al_str(n)));
  }
}

/** Encode 64-bit variable shift by cl (REX.W 0xD3 /ext). */
export function xaEncShiftclRaw(ext: unknown, dst: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, 0n, 0n, xaRegHi(dst));
  const mrm = xaModrm(3n, ext, xaRegLo(dst));
  return cons(xaPk3(rex, 211n, mrm), acc);
}

/** Encode 64-bit push (0x50+rd) or pop (0x58+rd), prepending REX.B (0x41) for r8..r15. */
export function xaEncPushpopRaw(baseop: unknown, r: unknown, acc: unknown): unknown {
  const opb = al_wrap((baseop + xaRegLo(r)));
  if ((xaRegHi(r) === 1n)) {
    return cons(xaPk2(65n, opb), acc);
  } else {
    return cons(xaPk1(opb), acc);
  }
}

/** Encode push immediate using 2-byte sign-extended 0x6A for i8 or 5-byte 0x68 for i32. */
export function xaEncPushiRaw(imm: unknown, acc: unknown): unknown {
  if (al_truthy(xaI8Fits(imm))) {
    return cons(xaPk2(106n, imm), acc);
  } else {
    return cons(xaPk1U32(104n, xaChkI32(imm, "push-i")), acc);
  }
}

/** Encode indirect register call (0xFF /2) or jmp (0xFF /4) with optional REX.B for r8..r15. */
export function xaEncRegffRaw(ext: unknown, r: unknown, acc: unknown): unknown {
  const mrm = xaModrm(3n, ext, xaRegLo(r));
  if ((xaRegHi(r) === 1n)) {
    return cons(xaPk3(65n, 255n, mrm), acc);
  } else {
    return cons(xaPk2(255n, mrm), acc);
  }
}

/** Encode 64-bit conditional move (REX.W 0x0F 0x40+cc ModRM). */
export function xaEncCmovccRaw(cc: unknown, dst: unknown, src: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(dst), 0n, xaRegHi(src));
  const opc2 = (64n + xaCcCode(cc));
  const mrm = xaModrm(3n, xaRegLo(dst), xaRegLo(src));
  return cons(xaPk4(rex, 15n, opc2, mrm), acc);
}

/** Encode 3-operand 64-bit imul r64, r64, imm using 0x6B (i8) or 0x69 (i32). */
export function xaEncImulrriRaw(dst: unknown, src: unknown, imm: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(dst), 0n, xaRegHi(src));
  const mrm = xaModrm(3n, xaRegLo(dst), xaRegLo(src));
  if (al_truthy(xaI8Fits(imm))) {
    return cons(xaPk4(rex, 107n, mrm, imm), acc);
  } else {
    return cons(xaPk3U32(rex, 105n, mrm, xaChkI32(imm, "imul-rri")), acc);
  }
}

/** Encode 64-bit bit-scan-forward (REX.W 0x0F 0xBC ModRM) for trailing-zero counts. */
export function xaEncBsfRaw(dst: unknown, src: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(dst), 0n, xaRegHi(src));
  const mrm = xaModrm(3n, xaRegLo(dst), xaRegLo(src));
  return cons(xaPk4(rex, 15n, 188n, mrm), acc);
}

/**
 * Encode 64-bit tzcnt (F3 REX.W 0x0F 0xBC ModRM). Pre-BMI1 CPUs run it as bsf, which agrees for a nonzero source,
 * so the backend only selects it for an `l.ctz` operand proven nonzero.
 */
export function xaEncTzcntRaw(dst: unknown, src: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(dst), 0n, xaRegHi(src));
  const mrm = xaModrm(3n, xaRegLo(dst), xaRegLo(src));
  return cons(xaPk5(243n, rex, 15n, 188n, mrm), acc);
}

/** Encode 64-bit bit-scan-reverse (REX.W 0x0F 0xBD ModRM) for highest-set-bit/CLZ. */
export function xaEncBsrRaw(dst: unknown, src: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(dst), 0n, xaRegHi(src));
  const mrm = xaModrm(3n, xaRegLo(dst), xaRegLo(src));
  return cons(xaPk4(rex, 15n, 189n, mrm), acc);
}

/** Encode prefixed REX.W 0x0F XMM/GPR transfer or conversion ops (movq, cvtsi2sd). */
export function xaEncPfxRexwXrRaw(pfx: unknown, opc2: unknown, xmm: unknown, gpr: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(xmm), 0n, xaRegHi(gpr));
  const mrm = xaModrm(3n, xaRegLo(xmm), xaRegLo(gpr));
  return cons(xaPk5(pfx, rex, 15n, opc2, mrm), acc);
}

/** Encode prefixed 0x0F XMM memory load/store (movsd/movss/movupd/movdqu) with optional REX. */
export function xaEncPfxXmemRaw(pfx: unknown, opc2: unknown, xmm: unknown, base: unknown, disp: unknown, acc: unknown): unknown {
  const x = xaChkReg16(xmm, "pfx-xmem");
  const b = xaChkReg16(base, "pfx-xmem");
  const xhi = xaRegHi(x);
  const bhi = xaRegHi(b);
  const xlo = xaRegLo(x);
  const blo = xaRegLo(b);
  const a1 = (
    ((xhi === 1n) || (bhi === 1n))
      ? cons(xaPk4(pfx, xaRex(0n, xhi, 0n, bhi), 15n, opc2), acc)
      : cons(xaPk3(pfx, 15n, opc2), acc)
  );
  return xaEncMemTailRaw(xlo, blo, disp, a1);
}

/** Encode unaligned 128-bit XMM load (0xF3 [REX] 0x0F 0x6F [base+disp]). */
export function xaEncMovdquxmRaw(xmm: unknown, base: unknown, disp: unknown, acc: unknown): unknown {
  return xaEncPfxXmemRaw(243n, 111n, xmm, base, disp, acc);
}

/** Encode prefixed 0x0F XMM-to-XMM SSE2 ops (arithmetic, compare, unpack, move) with optional REX. */
export function xaEncXxRaw(pfx: unknown, opc2: unknown, xdst: unknown, xsrc: unknown, acc: unknown): unknown {
  const d = xaChkReg16(xdst, "xx");
  const s = xaChkReg16(xsrc, "xx");
  const dhi = xaRegHi(d);
  const shi = xaRegHi(s);
  const mrm = xaModrm(3n, xaRegLo(d), xaRegLo(s));
  if (((dhi === 1n) || (shi === 1n))) {
    return cons(xaPk5(pfx, xaRex(0n, dhi, 0n, shi), 15n, opc2, mrm), acc);
  } else {
    return cons(xaPk4(pfx, 15n, opc2, mrm), acc);
  }
}

/** Validate an unsigned 8-bit immediate (0..255) for SSE/SSSE3 immediate instructions. */
export function xaChkU8(n: unknown, what: unknown): unknown {
  if ((numberp(n) && (!f64p(n)) && (n >= 0n) && (n <= 255n))) {
    return n;
  } else {
    throw new Error(("Invalid u8 immediate in " + what + ": " + al_str(n)));
  }
}

/** Encode prefixed 0x0F XMM-to-XMM immediate ops (e.g. pshufd: 0x66 [REX] 0x0F opc2 ModRM imm8). */
export function xaEncXxiRaw(pfx: unknown, opc2: unknown, xdst: unknown, xsrc: unknown, imm8: unknown, acc: unknown): unknown {
  const d = xaChkReg16(xdst, "xxi");
  const s = xaChkReg16(xsrc, "xxi");
  const ib = xaChkU8(imm8, "xxi");
  const dhi = xaRegHi(d);
  const shi = xaRegHi(s);
  const mrm = xaModrm(3n, xaRegLo(d), xaRegLo(s));
  if (((dhi === 1n) || (shi === 1n))) {
    return cons(xaPk6(pfx, xaRex(0n, dhi, 0n, shi), 15n, opc2, mrm, ib), acc);
  } else {
    return cons(xaPk5(pfx, 15n, opc2, mrm, ib), acc);
  }
}

/** Encode prefixed 3-byte 0x0F 0x38 XMM-to-XMM ops (e.g. pshufb: 0x66 [REX] 0x0F 0x38 opc3 ModRM). */
export function xaEncPfx0f38XxRaw(pfx: unknown, opc3: unknown, xdst: unknown, xsrc: unknown, acc: unknown): unknown {
  const d = xaChkReg16(xdst, "pfx-0f38");
  const s = xaChkReg16(xsrc, "pfx-0f38");
  const dhi = xaRegHi(d);
  const shi = xaRegHi(s);
  const mrm = xaModrm(3n, xaRegLo(d), xaRegLo(s));
  if (((dhi === 1n) || (shi === 1n))) {
    return cons(xaPk6(pfx, xaRex(0n, dhi, 0n, shi), 15n, 56n, opc3, mrm), acc);
  } else {
    return cons(xaPk5(pfx, 15n, 56n, opc3, mrm), acc);
  }
}

/** Encode prefixed 3-byte 0x0F 0x3A XMM-to-XMM immediate ops (e.g. palignr: 0x66 [REX] 0x0F 0x3A opc3 ModRM imm8). */
export function xaEncPfx0f3aXxiRaw(pfx: unknown, opc3: unknown, xdst: unknown, xsrc: unknown, imm8: unknown, acc: unknown): unknown {
  const d = xaChkReg16(xdst, "pfx-0f3a");
  const s = xaChkReg16(xsrc, "pfx-0f3a");
  const ib = xaChkU8(imm8, "pfx-0f3a");
  const dhi = xaRegHi(d);
  const shi = xaRegHi(s);
  const mrm = xaModrm(3n, xaRegLo(d), xaRegLo(s));
  if (((dhi === 1n) || (shi === 1n))) {
    return cons(xaPk1(ib), cons(xaPk6(pfx, xaRex(0n, dhi, 0n, shi), 15n, 58n, opc3, mrm), acc));
  } else {
    return cons(xaPk6(pfx, 15n, 58n, opc3, mrm, ib), acc);
  }
}

/** Encode unprefixed 3-byte 0x0F 0x38 XMM-to-XMM SHA-NI ops ([REX] 0x0F 0x38 opc3 ModRM: sha1nexte/msg1/msg2, sha256rnds2/msg1/msg2). */
export function xaEnc0f38XxRaw(opc3: unknown, xdst: unknown, xsrc: unknown, acc: unknown): unknown {
  const d = xaChkReg16(xdst, "0f38-xx");
  const s = xaChkReg16(xsrc, "0f38-xx");
  const dhi = xaRegHi(d);
  const shi = xaRegHi(s);
  const mrm = xaModrm(3n, xaRegLo(d), xaRegLo(s));
  if (((dhi === 1n) || (shi === 1n))) {
    return cons(xaPk5(xaRex(0n, dhi, 0n, shi), 15n, 56n, opc3, mrm), acc);
  } else {
    return cons(xaPk4(15n, 56n, opc3, mrm), acc);
  }
}

/** Encode unprefixed 3-byte 0x0F 0x3A XMM-to-XMM immediate SHA-NI ops ([REX] 0x0F 0x3A opc3 ModRM imm8: sha1rnds4). */
export function xaEnc0f3aXxiRaw(opc3: unknown, xdst: unknown, xsrc: unknown, imm8: unknown, acc: unknown): unknown {
  const d = xaChkReg16(xdst, "0f3a-xxi");
  const s = xaChkReg16(xsrc, "0f3a-xxi");
  const ib = xaChkU8(imm8, "0f3a-xxi");
  const dhi = xaRegHi(d);
  const shi = xaRegHi(s);
  const mrm = xaModrm(3n, xaRegLo(d), xaRegLo(s));
  if (((dhi === 1n) || (shi === 1n))) {
    return cons(xaPk6(xaRex(0n, dhi, 0n, shi), 15n, 58n, opc3, mrm, ib), acc);
  } else {
    return cons(xaPk5(15n, 58n, opc3, mrm, ib), acc);
  }
}

/** Encode unprefixed 2-byte 0x0F XMM-to-XMM packed-single SSE ops ([REX] 0x0F opc2 ModRM: addps/mulps). */
export function xaEnc0fXxRaw(opc2: unknown, xdst: unknown, xsrc: unknown, acc: unknown): unknown {
  const d = xaChkReg16(xdst, "0f-xx");
  const s = xaChkReg16(xsrc, "0f-xx");
  const dhi = xaRegHi(d);
  const shi = xaRegHi(s);
  const mrm = xaModrm(3n, xaRegLo(d), xaRegLo(s));
  if (((dhi === 1n) || (shi === 1n))) {
    return cons(xaPk4(xaRex(0n, dhi, 0n, shi), 15n, opc2, mrm), acc);
  } else {
    return cons(xaPk3(15n, opc2, mrm), acc);
  }
}

/** Encode SSE2 pmovmskb r32, xmm (0x66 [REX] 0x0F 0xD7) extracting 16 byte sign bits. */
export function xaEncPmovmskbRaw(gpr: unknown, xsrc: unknown, acc: unknown): unknown {
  const ghi = xaRegHi(gpr);
  const xhi = xaRegHi(xsrc);
  const mrm = xaModrm(3n, xaRegLo(gpr), xaRegLo(xsrc));
  if (((ghi === 1n) || (xhi === 1n))) {
    return cons(xaPk5(102n, xaRex(0n, ghi, 0n, xhi), 15n, 215n, mrm), acc);
  } else {
    return cons(xaPk4(102n, 15n, 215n, mrm), acc);
  }
}

/** Encode truncating f64-to-i64 conversion (0xF2 REX.W 0x0F 0x2C ModRM). */
export function xaEncCvttsd2siRaw(gpr: unknown, xmm: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(gpr), 0n, xaRegHi(xmm));
  const mrm = xaModrm(3n, xaRegLo(gpr), xaRegLo(xmm));
  return cons(xaPk5(242n, rex, 15n, 44n, mrm), acc);
}

/** Compose 3-byte VEX byte 1 (~R<<7 | ~X=1<<6 | ~B<<5 | mmmmm) with no SIB index extension. */
export function xaVexB1(r: unknown, b: unknown, m5: unknown): unknown {
  return ((al_wrap((al_wrap((1n - r)) << 7n)) | 64n) | (al_wrap((al_wrap((1n - b)) << 5n)) | m5));
}

/** Compose 3-byte VEX byte 2 (W<<7 | ~vvvv<<3 | L<<2 | pp) for AVX/AVX2/FMA. */
export function xaVexB2Pp(w: unknown, vreg: unknown, l: unknown, pp: unknown): unknown {
  return (al_wrap((w << 7n)) | (al_wrap((al_wrap((15n - (vreg & 15n))) << 3n)) | (al_wrap((l << 2n)) | pp)));
}

/** Compose 3-byte VEX byte 2 with fixed pp=0x66 (1) for double-precision AVX/FMA ops. */
export function xaVexB2(w: unknown, vreg: unknown): unknown {
  return xaVexB2Pp(w, vreg, 1n, 1n);
}

/** Encode a 3-operand VEX register instruction with the selected vector length. */
export function xaEncVexRrrPpRaw(m5: unknown, pp: unknown, w: unknown, l: unknown, opc: unknown, dst: unknown, src1: unknown, src2: unknown, acc: unknown): unknown {
  const b1 = xaVexB1(xaRegHi(dst), xaRegHi(src2), m5);
  const b2 = xaVexB2Pp(w, src1, l, pp);
  const mrm = xaModrm(3n, xaRegLo(dst), xaRegLo(src2));
  return cons(xaPk5(196n, b1, b2, opc, mrm), acc);
}

/** Encode a 3-operand 256-bit VEX register-register instruction (0xC4 b1 b2 opc ModRM). */
export function xaEncVexYyyPpRaw(m5: unknown, pp: unknown, w: unknown, opc: unknown, ydst: unknown, ysrc1: unknown, ysrc2: unknown, acc: unknown): unknown {
  return xaEncVexRrrPpRaw(m5, pp, w, 1n, opc, ydst, ysrc1, ysrc2, acc);
}

/** Encode a 3-operand 256-bit VEX instruction with mandatory 0x66 prefix (pp=1). */
export function xaEncVexYyyRaw(m5: unknown, w: unknown, opc: unknown, ydst: unknown, ysrc1: unknown, ysrc2: unknown, acc: unknown): unknown {
  return xaEncVexYyyPpRaw(m5, 1n, w, opc, ydst, ysrc1, ysrc2, acc);
}

/** Encode a 256-bit VEX YMM memory load/store/broadcast with base+disp tail. */
export function xaEncVexYmemPpRaw(m5: unknown, pp: unknown, opc: unknown, yreg: unknown, base: unknown, disp: unknown, acc: unknown): unknown {
  const b1 = xaVexB1(xaRegHi(yreg), xaRegHi(base), m5);
  const b2 = xaVexB2Pp(0n, 0n, 1n, pp);
  const a1 = cons(xaPk4(196n, b1, b2, opc), acc);
  return xaEncMemTailRaw(xaRegLo(yreg), xaRegLo(base), disp, a1);
}

/** Encode a 256-bit VEX YMM memory op with mandatory 0x66 prefix (pp=1). */
export function xaEncVexYmemRaw(m5: unknown, opc: unknown, yreg: unknown, base: unknown, disp: unknown, acc: unknown): unknown {
  return xaEncVexYmemPpRaw(m5, 1n, opc, yreg, base, disp, acc);
}

/** Encode a 2-operand 256-bit VEX register-register op (vpmovmskb, vpbroadcastb) with vvvv=0. */
export function xaEncVexYyPpRaw(m5: unknown, pp: unknown, opc: unknown, dst: unknown, src: unknown, acc: unknown): unknown {
  const b1 = xaVexB1(xaRegHi(dst), xaRegHi(src), m5);
  const b2 = xaVexB2Pp(0n, 0n, 1n, pp);
  const mrm = xaModrm(3n, xaRegLo(dst), xaRegLo(src));
  return cons(xaPk5(196n, b1, b2, opc, mrm), acc);
}

/** Encode the W13-D SSE2 dot/mask and VEX scalar FMA / F16C forms, with no implicit operands. */
export function xaEncFpxRaw(op: unknown, ins: unknown, acc: unknown): unknown {
  const d = xaChkReg16(nth(1n, ins), "fpx");
  const s = nth(2n, ins);
  const u = nth(3n, ins);
  switch (op) {
    case 215n:
    case 216n:
    {
      return xaEncVexRrrPpRaw(2n, 1n, ((op === 215n) ? 1n : 0n), 0n, 189n, d, xaChkReg16(s, "vfnmadd231"), xaChkReg16(u, "vfnmadd231"), acc);
    }
    case 217n:
    case 218n:
    case 219n:
    case 222n:
    case 224n:
    {
      return xaEncXxRaw(102n, (() => {
        switch (op) {
          case 217n:
          {
            return 245n;
          }
          case 218n:
          {
            return 96n;
          }
          case 219n:
          {
            return 104n;
          }
          case 222n:
          {
            return 107n;
          }
          default:
          {
            return 223n;
          }
        }
      })(), d, s, acc);
    }
    case 220n:
    {
      const imm = xaChkU8(s, "psraw");
      const m = xaModrm(3n, 4n, xaRegLo(d));
      if ((d >= 8n)) {
        return cons(xaPk6(102n, 65n, 15n, 113n, m, imm), acc);
      } else {
        return cons(xaPk5(102n, 15n, 113n, m, imm), acc);
      }
    }
    case 221n:
    case 223n:
    {
      const r = xaChkReg16(s, "shufps/cmpps");
      const imm = xaChkU8(u, "shufps/cmpps");
      const opc = ((op === 221n) ? 198n : 194n);
      const m = xaModrm(3n, xaRegLo(d), xaRegLo(r));
      if (((d >= 8n) || (r >= 8n))) {
        return cons(xaPk5(xaRex(0n, xaRegHi(d), 0n, xaRegHi(r)), 15n, opc, m, imm), acc);
      } else {
        return cons(xaPk4(15n, opc, m, imm), acc);
      }
    }
    case 225n:
    {
      return xaEncVexRrrPpRaw(2n, 1n, 0n, 0n, 19n, d, 0n, xaChkReg16(s, "vcvtph2ps"), acc);
    }
    default:
    {
      const r = xaChkReg16(s, "vcvtps2ph");
      const b1 = xaVexB1(xaRegHi(r), xaRegHi(d), 3n);
      const m = xaModrm(3n, xaRegLo(r), xaRegLo(d));
      if (al_equal(u, 0n)) {
        return cons(xaPk6(196n, b1, 121n, 29n, m, 0n), acc);
      } else {
        throw new Error("vcvtps2ph requires the RNE immediate 0");
      }
    }
  }
}

/** Encode AVX vextractf128 xmm, ymm, imm8 (3-byte VEX map 0F3A, opcode 0x19). */
export function xaEncVextractf128Raw(xdst: unknown, ysrc: unknown, imm8: unknown, acc: unknown): unknown {
  const b1 = xaVexB1(xaRegHi(ysrc), xaRegHi(xdst), 3n);
  const b2 = xaVexB2(0n, 0n);
  const mrm = xaModrm(3n, xaRegLo(ysrc), xaRegLo(xdst));
  return cons(xaPk6(196n, b1, b2, 25n, mrm, (imm8 & 255n)), acc);
}

/** Encode a register-register ALU/compare/test operation using its opcode and the shared REX.W register fields. */
export function xaEncAlurrRaw(ins: unknown, op: unknown, acc: unknown): unknown {
  const operands = tail(ins);
  return cons(xaEncRrWord(xaAluRrOpcode(op), head(operands), head(tail(operands))), acc);
}

/** Encodes a 7-byte REX.W RIP-relative instruction (`lea`/`mov` from `vaddr+7`) using a pre-resolved target address. */
export function xaEncRipopDst(opc: unknown, r: unknown, lbl: unknown, dst: unknown, vaddr: unknown, acc: unknown): unknown {
  const rex = xaRexW1(xaRegHi(r), 0n);
  const mrm = xaModrm(0n, xaRegLo(r), 5n);
  const nxt = al_wrap((vaddr + 7n));
  const rel = xaChkI32Lbl(al_wrap((dst - nxt)), lbl);
  return cons(
    (504403158265495552n | (rex | (al_wrap((opc << 8n)) | (al_wrap((mrm << 16n)) | al_wrap(((rel & 4294967295n) << 24n)))))),
    acc
  );
}

/** Encode a 7-byte RIP-relative 64-bit lea/load/store (REX.W opc ModRM(0,r,5) rel32). */
export function xaEncRipopRaw(opc: unknown, r: unknown, lbl: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  return xaEncRipopDst(opc, r, lbl, xaLookupLabel(lbl, lbls), vaddr, acc);
}

/** Encodes an 8/9-byte RIP-relative 128-bit XMM load (`F3 [44] 0F 6F ModRM(0,xmm&7,5) rel32`) using a resolved target. */
export function xaEncMovdquXripDst(xmm: unknown, lbl: unknown, dst: unknown, vaddr: unknown, acc: unknown): unknown {
  const x = xaChkReg16(xmm, "movdqu-xrip");
  const hi = xaRegHi(x);
  const mrm = xaModrm(0n, xaRegLo(x), 5n);
  const sz = ((hi === 1n) ? 9n : 8n);
  const rel = xaChkI32Lbl(al_wrap((dst - al_wrap((vaddr + sz)))), lbl);
  const pfx = ((hi === 1n) ? xaPk5(243n, 68n, 15n, 111n, mrm) : xaPk4(243n, 15n, 111n, mrm));
  return cons(xaPkU32(rel), cons(pfx, acc));
}

/** Encode an 8/9-byte RIP-relative 128-bit XMM load (`movdqu xmm, [rip + lbl]`). */
export function xaEncMovdquXripRaw(xmm: unknown, lbl: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  return xaEncMovdquXripDst(xmm, lbl, xaLookupLabel(lbl, lbls), vaddr, acc);
}

/** Encode a placeholder 8/9-byte RIP-relative `movdqu` (`rel32` zeroed at `+4` for xmm0..7, `+5` for xmm8..15). */
export function xaEncMovdquXripExt(xmm: unknown, acc: unknown): unknown {
  const x = xaChkReg16(xmm, "movdqu-xrip");
  const hi = xaRegHi(x);
  const mrm = xaModrm(0n, xaRegLo(x), 5n);
  const pfx = ((hi === 1n) ? xaPk5(243n, 68n, 15n, 111n, mrm) : xaPk4(243n, 15n, 111n, mrm));
  return cons(xaPkU32(0n), cons(pfx, acc));
}

/** Encode 64-bit immediate load using shortest form: 32-bit zero-ext, sign-ext i32, or 10-byte movabs. */
export function xaEncMovriRaw(dst: unknown, imm: unknown, acc: unknown): unknown {
  const hi = xaRegHi(dst);
  const dlo = xaRegLo(dst);
  if (al_truthy(xaU32Fits(imm))) {
    return xaEncMovriU32(hi, dlo, imm, acc);
  } else {
    const rex = xaRex(1n, 0n, 0n, hi);
    if (al_truthy(xaI32Fits(imm))) {
      return cons(xaPk3U32(rex, 199n, xaModrm(3n, 0n, dlo), imm), acc);
    } else {
      const opb = (184n + dlo);
      const a1 = cons(xaPk2(rex, opb), acc);
      return xaPushU64Raw(imm, a1);
    }
  }
}

/** Encode 5/6-byte mov r32, imm32 which implicitly zero-extends to the full 64-bit GPR. */
export function xaEncMovriU32(hi: unknown, dlo: unknown, imm: unknown, acc: unknown): unknown {
  const opb = (184n + dlo);
  if (al_equal(hi, 1n)) {
    return cons(xaPk2U32(65n, opb, imm), acc);
  } else {
    return cons(xaPk1U32(opb, imm), acc);
  }
}

/** Encode base+disp memory load/store/lea with REX and automatic rsp/r12 SIB and rbp/r13 disp8 handling. */
export function xaEncMemopRaw(w: unknown, opc: unknown, r: unknown, base: unknown, disp: unknown, acc: unknown): unknown {
  const rex = xaRex(w, xaRegHi(r), 0n, xaRegHi(base));
  const rl = xaRegLo(r);
  const bl = xaRegLo(base);
  const hassib = al_equal(bl, 4n);
  if ((al_equal(disp, 0n) && (!(al_equal(bl, 5n))))) {
    return xaEncMem0Raw(rex, opc, xaModrm(0n, rl, bl), hassib, acc);
  } else if (al_truthy(xaI8Fits(disp))) {
    return xaEncMem8Raw(rex, opc, xaModrm(1n, rl, bl), hassib, disp, acc);
  } else {
    return xaEncMem32Raw(rex, opc, xaModrm(2n, rl, bl), hassib, disp, acc);
  }
}

/** Emit mod=00 memory encoding bytes with optional 0x24 SIB byte when base is rsp/r12. */
export function xaEncMem0Raw(rex: unknown, opc: unknown, mrm: unknown, hassib: unknown, acc: unknown): unknown {
  if (al_truthy(hassib)) {
    return cons(xaPk4(rex, opc, mrm, 36n), acc);
  } else {
    return cons(xaPk3(rex, opc, mrm), acc);
  }
}

/** Emit mod=01 disp8 memory encoding bytes with optional 0x24 SIB byte. */
export function xaEncMem8Raw(rex: unknown, opc: unknown, mrm: unknown, hassib: unknown, disp: unknown, acc: unknown): unknown {
  if (al_truthy(hassib)) {
    return cons(xaPk5(rex, opc, mrm, 36n, disp), acc);
  } else {
    return cons(xaPk4(rex, opc, mrm, disp), acc);
  }
}

/** Emit mod=10 disp32 memory encoding bytes with optional 0x24 SIB byte. */
export function xaEncMem32Raw(rex: unknown, opc: unknown, mrm: unknown, hassib: unknown, disp: unknown, acc: unknown): unknown {
  const d32 = xaChkI32(disp, "mem32");
  if (al_truthy(hassib)) {
    return cons(xaPk1U32(36n, d32), cons(xaPk3(rex, opc, mrm), acc));
  } else {
    return cons(xaPk3U32(rex, opc, mrm, d32), acc);
  }
}

/** Encode 64-bit population count (0xF3 REX.W 0x0F 0xB8 ModRM). */
export function xaEncPopcntRaw(dst: unknown, src: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(dst), 0n, xaRegHi(src));
  const mrm = xaModrm(3n, xaRegLo(dst), xaRegLo(src));
  return cons(xaPk5(243n, rex, 15n, 184n, mrm), acc);
}

/** Encode 9-byte GS-segment TLS load/store (0x65 REX.W opc ModRM(0,r,4) SIB(0x25) disp32). */
export function xaEncGsopRaw(opc: unknown, r: unknown, off: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(r), 0n, 0n);
  const mrm = xaModrm(0n, xaRegLo(r), 4n);
  const a1 = cons(xaPk5(101n, rex, opc, mrm, 37n), acc);
  return cons(xaPkU32(xaChkI32(off, "gs-offset")), a1);
}

/** Emit mod=00 ModRM(+SIB) tail bytes after a multi-byte prefix/opcode. */
export function xaEncMemTail0Raw(rl: unknown, bl: unknown, hassib: unknown, acc: unknown): unknown {
  const mrm = xaModrm(0n, rl, bl);
  if (al_truthy(hassib)) {
    return cons(xaPk2(mrm, 36n), acc);
  } else {
    return cons(xaPk1(mrm), acc);
  }
}

/** Emit mod=01 ModRM(+SIB)+disp8 tail bytes after a multi-byte prefix/opcode. */
export function xaEncMemTail8Raw(rl: unknown, bl: unknown, hassib: unknown, disp: unknown, acc: unknown): unknown {
  const mrm = xaModrm(1n, rl, bl);
  if (al_truthy(hassib)) {
    return cons(xaPk3(mrm, 36n, disp), acc);
  } else {
    return cons(xaPk2(mrm, disp), acc);
  }
}

/** Emit mod=10 ModRM(+SIB)+disp32 tail bytes after a multi-byte prefix/opcode. */
export function xaEncMemTail32Raw(rl: unknown, bl: unknown, hassib: unknown, disp: unknown, acc: unknown): unknown {
  const d32 = xaChkI32(disp, "mem-tail32");
  const mrm = xaModrm(2n, rl, bl);
  if (al_truthy(hassib)) {
    return cons(xaPk2U32(mrm, 36n, d32), acc);
  } else {
    return cons(xaPk1U32(mrm, d32), acc);
  }
}

/** Emit ModRM + optional rsp/r12 SIB + disp0/8/32 tail for SSE, VEX, LOCK, and 16-bit memory ops. */
export function xaEncMemTailRaw(rl: unknown, bl: unknown, disp: unknown, acc: unknown): unknown {
  const hassib = al_equal(bl, 4n);
  if ((al_equal(disp, 0n) && (!(al_equal(bl, 5n))))) {
    return xaEncMemTail0Raw(rl, bl, hassib, acc);
  } else if (al_truthy(xaI8Fits(disp))) {
    return xaEncMemTail8Raw(rl, bl, hassib, disp, acc);
  } else {
    return xaEncMemTail32Raw(rl, bl, hassib, disp, acc);
  }
}

/** Encode 64-bit LOCK 0x0F atomic memory ops (lock xadd 0xC1, lock cmpxchg 0xB1). */
export function xaEncLock0fRaw(opc2: unknown, r: unknown, base: unknown, disp: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(r), 0n, xaRegHi(base));
  const rl = xaRegLo(r);
  const bl = xaRegLo(base);
  const a1 = cons(xaPk4(240n, rex, 15n, opc2), acc);
  return xaEncMemTailRaw(rl, bl, disp, a1);
}

/** Encode 64-bit LOCK XCHG [base+disp], r64 (0xF0 REX.W 0x87 + memory tail). */
export function xaEncLockxchgRaw(r: unknown, base: unknown, disp: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(r), 0n, xaRegHi(base));
  const rl = xaRegLo(r);
  const bl = xaRegLo(base);
  const a1 = cons(xaPk3(240n, rex, 135n), acc);
  return xaEncMemTailRaw(rl, bl, disp, a1);
}

/** Encode 64-bit extending memory load (REX.W 0x0F opc2 [base+disp]): 0xB6 movzbq, 0xB7 movzwq, 0xBF movswq. */
export function xaEncMovxRmRaw(opc2: unknown, rd: unknown, base: unknown, disp: unknown, acc: unknown): unknown {
  const r = xaChkReg16(rd, "movx-rm");
  const b = xaChkReg16(base, "movx-rm");
  const rex = xaRex(1n, xaRegHi(r), 0n, xaRegHi(b));
  const a1 = cons(xaPk3(rex, 15n, opc2), acc);
  return xaEncMemTailRaw(xaRegLo(r), xaRegLo(b), disp, a1);
}

/** Encode indexed zero-extending load movzx r64, byte/word ptr [base + idx + disp] (opc2 0xB6/0xB7), rejecting rsp index. */
export function xaEncMovzxIdxDispRaw(opc2: unknown, r: unknown, base: unknown, idx: unknown, disp: unknown, acc: unknown): unknown {
  if (al_equal(idx, 4n)) {
    throw new Error("x86-64 SIB index cannot be rsp (reg 4)");
  } else {
    const rex = xaRex(1n, xaRegHi(r), xaRegHi(idx), xaRegHi(base));
    const rl = xaRegLo(r);
    const bl = xaRegLo(base);
    const il = xaRegLo(idx);
    const sib = ((il * 8n) + bl);
    if ((al_equal(disp, 0n) && (!(al_equal(bl, 5n))))) {
      return cons(xaPk5(rex, 15n, opc2, xaModrm(0n, rl, 4n), sib), acc);
    } else if (al_truthy(xaI8Fits(disp))) {
      return cons(xaPk3(xaModrm(1n, rl, 4n), sib, disp), cons(xaPk3(rex, 15n, opc2), acc));
    } else {
      const d32 = xaChkI32(disp, "mz-idx32");
      return cons(xaPkU32(d32), cons(xaPk5(rex, 15n, opc2, xaModrm(2n, rl, 4n), sib), acc));
    }
  }
}

/** Encode scaled SIB indexed load/store/lea [base + idx*(1<<sc) + disp], validating index != rsp and scale 0..3. */
export function xaEncIdxopDispRaw(w: unknown, opc: unknown, r: unknown, base: unknown, idx: unknown, sc: unknown, disp: unknown, acc: unknown): unknown {
  if (al_equal(idx, 4n)) {
    throw new Error("x86-64 SIB index cannot be rsp (reg 4)");
  } else {
    const _sc = (
      ((sc >= 0n) && (sc <= 3n))
        ? sc
        : (() => { throw new Error(("Invalid SIB scale log2: " + al_str(sc))); })()
    );
    const rex = xaRex(w, xaRegHi(r), xaRegHi(idx), xaRegHi(base));
    const rl = xaRegLo(r);
    const bl = xaRegLo(base);
    const il = xaRegLo(idx);
    const sib = (((_sc * 64n) + (il * 8n)) + bl);
    if ((al_equal(disp, 0n) && (!(al_equal(bl, 5n))))) {
      return cons(xaPk4(rex, opc, xaModrm(0n, rl, 4n), sib), acc);
    } else if (al_truthy(xaI8Fits(disp))) {
      return cons(xaPk5(rex, opc, xaModrm(1n, rl, 4n), sib, disp), acc);
    } else {
      const d32 = xaChkI32(disp, "idxop-disp32");
      return cons(xaPkU32(d32), cons(xaPk4(rex, opc, xaModrm(2n, rl, 4n), sib), acc));
    }
  }
}

/**
 * Exact byte length of an XMM SIB memory op, the movsd / movss loads (196 / 197) and the vector moves (210 load, 211
 * store): `pfx [REX] 0F opc` (REX only for an extended XMM, base or index register) or, for kinds 2 / 3 of 210 / 211,
 * a 3-byte VEX + opc, then ModR/M, SIB and disp0/8/32.
 */
export function xaXidxSize(ins: unknown): unknown {
  return al_wrap(((
    (((head(ins) >= 210n) && (nth(6n, ins) >= 2n)) ||
      (nth(1n, ins) >= 8n) ||
      (nth(2n, ins) >= 8n) ||
      (nth(3n, ins) >= 8n))
      ? 4n
      : 3n
  ) + xaIdxDispTailLen(((head(ins) === 211n) ? nth(1n, ins) : nth(2n, ins)), nth(4n, ins))));
}

/**
 * Encode an XMM SIB memory op `pfx [REX] 0F opc2 /r` of xmm and [base + idx*2^sc + disp] (movsd / movss loads 196 /
 * 197, the movupd / movdqu kinds of 210 / 211): rbp/r13 bases keep a disp8 0, rsp/r12 bases need no extra SIB, an
 * rsp index is rejected and r12 is a legal index.
 */
export function xaEncPfxXidxRaw(pfx: unknown, opc2: unknown, xmm: unknown, base: unknown, idx: unknown, sc: unknown, disp: unknown, acc: unknown): unknown {
  const x = xaChkReg16(xmm, "pfx-xidx");
  const b = xaChkReg16(base, "pfx-xidx");
  const i = xaChkSibIdx(idx, sc);
  const rex = xaRex(0n, xaRegHi(x), xaRegHi(i), xaRegHi(b));
  return xaEncSibTailRaw(xaRegLo(x), b, i, sc, disp, ((rex === 64n) ? cons(xaPk3(pfx, 15n, opc2), acc) : cons(xaPk4(pfx, rex, 15n, opc2), acc)));
}

/** Validate a SIB index register (reg 4 is the no-index encoding, so rsp is never an index) and scale log2 0..3. */
export function xaChkSibIdx(idx: unknown, sc: unknown): unknown {
  const i = xaChkReg16(idx, "sib-index");
  if ((i === 4n)) {
    throw new Error("x86-64 SIB index cannot be rsp (reg 4)");
  } else if (((sc >= 0n) && (sc <= 3n))) {
    return i;
  } else {
    throw new Error(("Invalid SIB scale log2: " + al_str(sc)));
  }
}

/**
 * Emit the ModR/M (rm = 100) + SIB + disp0/8/32 tail of [base + idx*2^sc + disp] with `rl` in ModR/M.reg; an
 * rbp/r13 base has no disp0 form, so it keeps a disp8 of 0.
 */
export function xaEncSibTailRaw(rl: unknown, b: unknown, i: unknown, sc: unknown, disp: unknown, acc: unknown): unknown {
  const bl = xaRegLo(b);
  const sib = al_wrap((al_wrap((al_wrap((sc * 64n)) + al_wrap((xaRegLo(i) * 8n)))) + xaRegLo(b)));
  if (((disp === 0n) && (!(bl === 5n)))) {
    return cons(xaPk2(xaModrm(0n, rl, 4n), sib), acc);
  } else if (al_truthy(xaI8Fits(disp))) {
    return cons(xaPk3(xaModrm(1n, rl, 4n), sib, disp), acc);
  } else {
    return cons(xaPkU32(xaChkI32(disp, "sib-disp32")), cons(xaPk2(xaModrm(2n, rl, 4n), sib), acc));
  }
}

/**
 * Encode a SIB vector move, load `(210 x base idx disp sc kind)` or store `(211 base idx x disp sc kind)`: kind 0
 * movupd (66 0F 10/11), 1 movdqu (F3 0F 6F/7F), 2 vmovupd ymm and 3 vmovdqu ymm (3-byte VEX.256 66/F3 0F carrying
 * ~R, ~X and ~B; vvvv unused).
 */
export function xaEncVsibRaw(ins: unknown, acc: unknown): unknown {
  const stP = al_bool((head(ins) === 211n));
  const x = (al_truthy(stP) ? nth(3n, ins) : nth(1n, ins));
  const b = (al_truthy(stP) ? nth(1n, ins) : nth(2n, ins));
  const i = (al_truthy(stP) ? nth(2n, ins) : nth(3n, ins));
  const k = nth(6n, ins);
  const opc = (((k & 1n) === 0n) ? (al_truthy(stP) ? 17n : 16n) : (al_truthy(stP) ? 127n : 111n));
  if ((!((k >= 0n) && (k <= 3n)))) {
    throw new Error(("Invalid SIB vector move kind (0..3): " + al_str(k)));
  } else if ((k < 2n)) {
    return xaEncPfxXidxRaw(((k === 0n) ? 102n : 243n), opc, x, b, i, nth(5n, ins), nth(4n, ins), acc);
  } else {
    const xc = xaChkReg16(x, "vsib");
    const bc = xaChkReg16(b, "vsib");
    const ic = xaChkSibIdx(i, nth(5n, ins));
    return xaEncSibTailRaw(xaRegLo(xc), bc, ic, nth(5n, ins), nth(4n, ins), cons(
      xaPk4(
        196n,
        (xaVexB1(xaRegHi(xc), xaRegHi(bc), 1n) ^ al_wrap((xaRegHi(ic) << 6n))),
        xaVexB2Pp(0n, 0n, 1n, al_wrap((k - 1n))),
        opc
      ),
      acc
    ));
  }
}

/** Encode byte conditional set (0x0F 0x90+cc r8), inserting REX=0x40 for spl/bpl/sil/dil and 0x41 for r8b..r15b. */
export function xaEncSetccRaw(cc: unknown, dst: unknown, acc: unknown): unknown {
  const d = xaChkReg16(dst, "setcc");
  const opc2 = al_wrap((144n + xaCcCode(cc)));
  const mrm = xaModrm(3n, 0n, xaRegLo(d));
  if ((d <= 3n)) {
    return cons(xaPk3(15n, opc2, mrm), acc);
  } else if ((d <= 7n)) {
    return cons(xaPk4(64n, 15n, opc2, mrm), acc);
  } else {
    return cons(xaPk4(65n, 15n, opc2, mrm), acc);
  }
}

/** Encode in-place byte-to-64-bit zero-extension movzx r32, r8 with proper REX for regs 4..15. */
export function xaEncMovzxRbRaw(dst: unknown, acc: unknown): unknown {
  const d = xaChkReg16(dst, "movzx-rb");
  const dl = xaRegLo(d);
  const mrm = xaModrm(3n, dl, dl);
  if ((d <= 3n)) {
    return cons(xaPk3(15n, 182n, mrm), acc);
  } else if ((d <= 7n)) {
    return cons(xaPk4(64n, 15n, 182n, mrm), acc);
  } else {
    return cons(xaPk4(69n, 15n, 182n, mrm), acc);
  }
}

/** Encode sign-extended 32-bit immediate store to 64-bit memory (REX.W 0xC7 /0 [base+disp], imm32). */
export function xaEncMovMi64Raw(base: unknown, disp: unknown, imm: unknown, acc: unknown): unknown {
  const b = xaChkReg16(base, "mov-mi64");
  const i32 = xaChkI32(imm, "mov-mi64");
  const rex = xaRex(1n, 0n, 0n, xaRegHi(b));
  const __th_1 = acc;
  const __th_2 = cons(xaPk2(rex, 199n), __th_1);
  const __th_3 = xaEncMemTailRaw(0n, xaRegLo(b), disp, __th_2);
  return cons(xaPkU32(i32), __th_3);
}

/** Encode 16-bit register store to memory (0x66 [REX] 0x89 [base+disp], r16). */
export function xaEncMovMr16Raw(base: unknown, disp: unknown, rs: unknown, acc: unknown): unknown {
  const b = xaChkReg16(base, "mov-mr16");
  const r = xaChkReg16(rs, "mov-mr16");
  const rhi = xaRegHi(r);
  const bhi = xaRegHi(b);
  const a1 = (
    ((rhi === 1n) || (bhi === 1n))
      ? cons(xaPk3(102n, xaRex(0n, rhi, 0n, bhi), 137n), acc)
      : cons(xaPk2(102n, 137n), acc)
  );
  return xaEncMemTailRaw(xaRegLo(r), xaRegLo(b), disp, a1);
}

/** Encode 8/16/32-to-64-bit sign-extending register move (0x0F 0xBE / 0x0F 0xBF / 0x63). */
export function xaEncMovsxRrRaw(wty: unknown, rd: unknown, rs: unknown, acc: unknown): unknown {
  const r = xaChkReg16(rd, "movsx-rr");
  const s = xaChkReg16(rs, "movsx-rr");
  const rex = xaRex(1n, xaRegHi(r), 0n, xaRegHi(s));
  const mrm = xaModrm(3n, xaRegLo(r), xaRegLo(s));
  switch (wty) {
    case 32n:
    {
      return cons(xaPk3(rex, 99n, mrm), acc);
    }
    case 16n:
    {
      return cons(xaPk4(rex, 15n, 191n, mrm), acc);
    }
    case 8n:
    {
      return cons(xaPk4(rex, 15n, 190n, mrm), acc);
    }
    default:
    {
      throw new Error(("movsx-rr: invalid width: " + al_str(wty)));
    }
  }
}

/** Encode 13-byte GS-segment 64-bit immediate store (0x65 0x48 0xC7 0x04 0x25 off32 imm32). */
export function xaEncMovGsi64Raw(off: unknown, imm: unknown, acc: unknown): unknown {
  const o32 = xaChkI32(off, "mov-gsi64-off");
  const i32 = xaChkI32(imm, "mov-gsi64-imm");
  const __th_1 = acc;
  const __th_2 = cons(xaPk5(101n, 72n, 199n, 4n, 37n), __th_1);
  const __th_3 = cons(xaPkU32(o32), __th_2);
  return cons(xaPkU32(i32), __th_3);
}

/** Encode 2-operand 64-bit signed multiply (REX.W 0x0F 0xAF ModRM). */
export function xaEncImulrrRaw(dst: unknown, src: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(dst), 0n, xaRegHi(src));
  const mrm = xaModrm(3n, xaRegLo(dst), xaRegLo(src));
  return cons(xaPk4(rex, 15n, 175n, mrm), acc);
}

/** Encode 64-bit immediate shift, using 0xD1 with an implicit count of one. */
export function xaEncShiftrRaw(op: unknown, dst: unknown, cnt: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, 0n, 0n, xaRegHi(dst));
  const mrm = xaModrm(3n, xaShiftExt(op), xaRegLo(dst));
  if ((cnt === 1n)) {
    return cons(xaPk3(rex, 209n, mrm), acc);
  } else {
    return cons(xaPk4(rex, 193n, mrm, cnt), acc);
  }
}

/** Encode 64-bit 0xF7 unary/wide-mul/div ops (not, neg, mul, imul, div, idiv). */
export function xaEncUnaryRaw(op: unknown, dst: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, 0n, 0n, xaRegHi(dst));
  const mrm = xaModrm(3n, xaUnaryExt(op), xaRegLo(dst));
  return cons(xaPk3(rex, 247n, mrm), acc);
}

/** Encode 32-bit unsigned `div r32` ([REX.B] 0xF7 /6), zero-extending quotient EAX -> RAX. */
export function xaEncDiv32Raw(dst: unknown, acc: unknown): unknown {
  const mrm = xaModrm(3n, 6n, xaRegLo(dst));
  if ((dst >= 8n)) {
    return cons(xaPk3(65n, 247n, mrm), acc);
  } else {
    return cons(xaPk2(247n, mrm), acc);
  }
}

/** Encode test r64, imm using compact 8-bit test for 0..127 or REX.W 0xF7 /0 imm32 otherwise. */
export function xaEncTestriRaw(dst: unknown, imm: unknown, acc: unknown): unknown {
  if (((imm >= 0n) && (imm <= 127n))) {
    return xaEncTestri8Raw(dst, imm, acc);
  } else {
    const rex = xaRex(1n, 0n, 0n, xaRegHi(dst));
    const mrm = xaModrm(3n, 0n, xaRegLo(dst));
    return cons(xaPk3U32(rex, 247n, mrm, xaChkI32(imm, "test-ri")), acc);
  }
}

/** Encode compact 8-bit test r8, imm8 (0xA8 for al, 0xF6 /0 with REX for spl..r15b). */
export function xaEncTestri8Raw(dst: unknown, imm: unknown, acc: unknown): unknown {
  if ((dst === 0n)) {
    return cons(xaPk2(168n, imm), acc);
  } else if ((dst <= 3n)) {
    return cons(xaPk3(246n, xaModrm(3n, 0n, dst), imm), acc);
  } else if ((dst <= 7n)) {
    return cons(xaPk4(64n, 246n, xaModrm(3n, 0n, dst), imm), acc);
  } else {
    return cons(xaPk4(65n, 246n, xaModrm(3n, 0n, xaRegLo(dst)), imm), acc);
  }
}

/** Prefer the sign-extended imm8 form, then the shorter accumulator imm32 form when available. */
export function xaEncAluriRaw(op: unknown, dst: unknown, imm: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, 0n, 0n, xaRegHi(dst));
  const ext = xaAluRiExt(op);
  const mrm = xaModrm(3n, ext, xaRegLo(dst));
  if (al_truthy(xaI8Fits(imm))) {
    return cons(xaPk4(rex, 131n, mrm, imm), acc);
  } else if ((dst === 0n)) {
    return cons(xaPk2U32(rex, al_wrap((5n + al_wrap((ext << 3n)))), xaChkI32(imm, "alu-ri")), acc);
  } else {
    return cons(xaPk3U32(rex, 129n, mrm, xaChkI32(imm, "alu-ri")), acc);
  }
}

/**
 * Assembler pass 1: walk numeric IR computing exact section size and recording label addresses.
 * Return nil on a symbolic opcode so callers with mixed input can normalize and retry.
 */
export function xaPass1Loop(insts: unknown, pos: unknown, vbase: unknown, tbl: unknown): unknown {
  if ((insts === null)) {
    return cons(pos, tbl);
  } else {
    const ins = head(insts);
    const rest = tail(insts);
    const op = head(ins);
    switch (op) {
      case 0n:
      {
        return xaPass1Loop(rest, pos, vbase, xaLblPut(head(tail(ins)), al_wrap((vbase + pos)), tbl));
      }
      case 46n:
      case 47n:
      {
        return xaPass1Loop(rest, al_wrap((pos + 8n)), vbase, tbl);
      }
      case 48n:
      {
        return xaPass1Loop(rest, al_wrap((pos + al_len(head(tail(ins))))), vbase, tbl);
      }
      case 49n:
      {
        return xaPass1Loop(rest, al_wrap((pos + head(tail(ins)))), vbase, tbl);
      }
      case 50n:
      {
        return xaPass1Loop(rest, al_wrap((pos + xaAlign8Pad(pos))), vbase, tbl);
      }
      default:
      {
        if (numberp(op)) {
          return xaPass1Loop(rest, al_wrap((pos + xaInstSize(ins, pos))), vbase, tbl);
        } else {
          return null;
        }
      }
    }
  }
}

/**
 * Fuse the all-numeric check into sizing when emitting data. A mixed stream retries from the original
 * position and label table, returning `(numeric-insts size . labels)` for pass 2. Public: src/xa_comp_mod_mir.aln
 * sizes its data the same way, so a per-module XAO build must link it.
 */
export function xaPass1Data(insts: unknown, pos: unknown, vbase: unknown, tbl: unknown): unknown {
  const p1 = xaPass1Loop(insts, pos, vbase, tbl);
  if ((p1 === null)) {
    const norm = xaNormInstsLoop(insts, null);
    return cons(norm, xaPass1Loop(norm, pos, vbase, tbl));
  } else {
    return cons(insts, p1);
  }
}

/** Use one chunk for common data words. The generic encoder handles arbitrary-precision integers. */
export function xaPushDataU64Raw(n: unknown, acc: unknown): unknown {
  if (al_eq(n, 0n)) {
    return cons(-8n, acc);
  } else if (((n >= -1152921504606846976n) && (n <= 1152921504606846975n))) {
    return cons(bytesU64(n), acc);
  } else {
    return xaPushU64Raw(n, acc);
  }
}

/** Assembler pass 2: encode IR at its resolved vaddr, using one byte chunk per data word. */
export function xaPass2RawLoop(insts: unknown, pos: unknown, vbase: unknown, lbls: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    const rest = tail(insts);
    const op = head(ins);
    switch (op) {
      case 0n:
      {
        return xaPass2RawLoop(rest, pos, vbase, lbls, acc);
      }
      case 46n:
      {
        return xaPass2RawLoop(rest, al_wrap((pos + 8n)), vbase, lbls, xaPushDataU64Raw(head(tail(ins)), acc));
      }
      case 47n:
      {
        return xaPass2RawLoop(rest, al_wrap((pos + 8n)), vbase, lbls, xaPushDataU64Raw(xaLookupLabel(head(tail(ins)), lbls), acc));
      }
      case 48n:
      {
        const s = head(tail(ins));
        const n = al_len(s);
        return xaPass2RawLoop(rest, al_wrap((pos + n)), vbase, lbls, ((n === 0n) ? acc : cons(s, acc)));
      }
      case 49n:
      {
        const n = head(tail(ins));
        return xaPass2RawLoop(rest, al_wrap((pos + n)), vbase, lbls, xaPushZerosRaw(n, acc));
      }
      case 50n:
      {
        const pad = xaAlign8Pad(pos);
        return xaPass2RawLoop(rest, al_wrap((pos + pad)), vbase, lbls, xaPushZerosRaw(xaAlign8Pad(al_wrap((vbase + pos))), acc));
      }
      default:
      {
        const sz = xaInstSize(ins, pos);
        const va = al_wrap((vbase + pos));
        const nacc = xaEncInstRaw(ins, va, lbls, acc);
        return xaPass2RawLoop(rest, al_wrap((pos + sz)), vbase, lbls, nacc);
      }
    }
  }
}

/** Round a byte offset up to the next 4096-byte Linux ELF page boundary. */
export function xaPageAlign(n: unknown): unknown {
  const rem = al_mod(n, 4096n);
  if (al_equal(rem, 0n)) {
    return n;
  } else {
    const diff = (4096n - rem);
    return (n + diff);
  }
}

/** Emit the 64-byte static Linux x86-64 ELF64 executable header (ET_EXEC, EM_X86_64) declaring `phnum` PHDRs at offset 64. */
export function xaPushElfEhdrPhnumRaw(entry: unknown, phnum: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons(xaPk4(127n, 69n, 76n, 70n), __th_1);
  const __th_3 = cons(xaPk4(2n, 1n, 1n, 0n), __th_2);
  const __th_4 = cons(-8n, __th_3);
  const __th_5 = cons(xaPk4(2n, 0n, 62n, 0n), __th_4);
  const __th_6 = cons(xaPk4(1n, 0n, 0n, 0n), __th_5);
  const __th_7 = xaPushU64Raw(entry, __th_6);
  const __th_8 = xaPushU64Raw(64n, __th_7);
  const __th_9 = cons(-12n, __th_8);
  const __th_10 = cons(xaPk4(64n, 0n, 56n, 0n), __th_9);
  const __th_11 = cons(xaPkU32(phnum), __th_10);
  return cons(-4n, __th_11);
}

/** Emit the 64-byte static Linux x86-64 ELF64 executable header (ET_EXEC, EM_X86_64, 2 PHDRs). */
export function xaPushElfEhdrRaw(entry: unknown, acc: unknown): unknown {
  return xaPushElfEhdrPhnumRaw(entry, 2n, acc);
}

/** First code byte offset of a standard 2-PHDR ELF64 image: 64B header + 2x56B PHDRs (176B) padded to 32B (192B = 0xc0). */
export function xaElfCodeOff(): unknown {
  return 192n;
}

/**
 * First code byte offset of a 3-PHDR AIR ELF image: 64-byte header + 3 x 56-byte PHDRs + 40-byte JIT note (272B)
 * padded to a 32-byte boundary (288B = 0x120).
 */
export function xaElfAirJitCodeOff(): unknown {
  return 288n;
}

/** Validate that `code-off` is 32-byte aligned and >= `hdr-bytes`, returning the zero-pad byte count. */
export function xaElfHdrPad(codeOff: unknown, hdrBytes: unknown): unknown {
  const pad = (codeOff - hdrBytes);
  if (((!((codeOff & 31n) === 0n)) || (pad < 0n))) {
    throw new Error(("ELF code-off not 32-byte aligned or < headers: " + al_str(codeOff)));
  } else {
    return pad;
  }
}

/**
 * Emit the PT_NOTE PHDR (file offset 232, inside the first PT_LOAD) followed by the 40-byte `ALIEN_AIR_1` note
 * (type 0x41495201) whose NUL-terminated 15-char `desc` (`M4B_X64_JIT_V01`, `A64_AIR_JIT_V01`) tags JIT-capable
 * AIR compiler binaries; it must be the last PHDR so the note bytes land at 232..272.
 */
export function xaPushAirJitNoteRaw(vbase: unknown, desc: unknown, acc: unknown): unknown {
  if ((!(stringp(desc) && (al_len(desc) === 15n)))) {
    throw new Error("AIR JIT ELF note descriptor must be a 15-byte string");
  } else {
    const nva = (vbase + 232n);
    const __th_1 = acc;
    const __th_2 = cons(xaPkU32(4n), __th_1);
    const __th_3 = cons(xaPkU32(4n), __th_2);
    const __th_4 = xaPushU64Raw(232n, __th_3);
    const __th_5 = xaPushU64Raw(nva, __th_4);
    const __th_6 = xaPushU64Raw(nva, __th_5);
    const __th_7 = xaPushU64Raw(40n, __th_6);
    const __th_8 = xaPushU64Raw(40n, __th_7);
    const __th_9 = xaPushU64Raw(4n, __th_8);
    const __th_10 = cons(xaPkU32(12n), __th_9);
    const __th_11 = cons(xaPkU32(16n), __th_10);
    const __th_12 = cons(xaPkU32(1095324161n), __th_11);
    const __th_13 = cons(("ALIEN_" + "AIR_1"), __th_12);
    const __th_14 = cons(-1n, __th_13);
    const __th_15 = cons(desc, __th_14);
    return cons(-1n, __th_15);
  }
}

/** Emit one 56-byte PT_LOAD ELF64 program header with 4096-byte page alignment. */
export function xaPushElfPhdrRaw(flags: unknown, off: unknown, vaddr: unknown, filesz: unknown, memsz: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons(xaPkU32(1n), __th_1);
  const __th_3 = cons(xaPkU32(flags), __th_2);
  const __th_4 = xaPushU64Raw(off, __th_3);
  const __th_5 = xaPushU64Raw(vaddr, __th_4);
  const __th_6 = xaPushU64Raw(vaddr, __th_5);
  const __th_7 = xaPushU64Raw(filesz, __th_6);
  const __th_8 = xaPushU64Raw(memsz, __th_7);
  return xaPushU64Raw(4096n, __th_8);
}

/** Return the non-negative magnitude of an integer for branch-relaxation distance bounds. */
export function xaAbsVal(n: unknown): unknown {
  if ((n < 0n)) {
    return (0n - n);
  } else {
    return n;
  }
}

/** Pre-relaxation pass recording each label's initial vaddr and cumulative alignment-directive count. */
export function xaPass1AlignLoop(insts: unknown, pos: unknown, vbase: unknown, acnt: unknown, tbl: unknown): unknown {
  if ((insts === null)) {
    return cons(pos, tbl);
  } else {
    const ins = head(insts);
    const op = head(ins);
    if ((op === 0n)) {
      return xaPass1AlignLoop(tail(insts), pos, vbase, acnt, xaLblPut(nth(1n, ins), cons(al_wrap((vbase + pos)), acnt), tbl));
    } else {
      const sz = xaInstSize(ins, pos);
      if (((op === 51n) || (op === 50n))) {
        return xaPass1AlignLoop(tail(insts), al_wrap((pos + sz)), vbase, al_wrap((acnt + 1n)), tbl);
      } else if ((((op === 191n) || (op === 267n)) && (tail(ins) === null))) {
        return xaPass1AlignLoop(tail(insts), al_wrap((pos + sz)), vbase, al_wrap((acnt + ((op === 267n) ? 5n : 3n))), tbl);
      } else {
        return xaPass1AlignLoop(tail(insts), al_wrap((pos + sz)), vbase, acnt, tbl);
      }
    }
  }
}

/**
 * Bound rel8 using the full signed range, accounting for the branch's own shrink on forward edges.
 * Intervening instructions never grow; each alignment directive adds <= 15B (align32 counts as 3, align64 as 5).
 */
// local
function xaRel8SpanP(dst: unknown, pos: unknown, aligns: unknown, nearSize: unknown): unknown {
  const gap = al_wrap((dst - pos));
  const pad = al_wrap((xaAbsVal(aligns) * 15n));
  if ((gap > 0n)) {
    return al_bool((al_wrap((al_wrap((gap - nearSize)) + pad)) <= 127n));
  } else {
    return al_bool((al_wrap((al_wrap((2n - gap)) + pad)) <= 128n));
  }
}

/** Test a branch's short displacement against the pre-relaxation label table. */
export function xaCanShortBrP(lbl: unknown, va: unknown, acnt: unknown, tbl: unknown, nearSize: unknown): unknown {
  const info = xaSbGetVal(lbl, tbl);
  return (
    (!(info === null))
      ? xaRel8SpanP(head(info), va, al_wrap((tail(info) - acnt)), nearSize)
      : null
  );
}

/** Single-pass branch relaxation: shrink qualifying jmp/jcc to 2-byte short forms while recording final label vaddrs. */
export function xaRelaxPass1Loop(insts: unknown, oldp: unknown, newp: unknown, vbase: unknown, acnt: unknown, tbla: unknown, tbl1: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return [newp, tbl1, reverse(acc)];
  } else {
    const ins = head(insts);
    const op = head(ins);
    if ((op === 0n)) {
      return xaRelaxPass1Loop(tail(insts), oldp, newp, vbase, acnt, tbla, xaLblPut(nth(1n, ins), al_wrap((vbase + newp)), tbl1), cons(ins, acc));
    } else if ((op === 51n)) {
      return xaRelaxP1Align16(ins, tail(insts), oldp, newp, vbase, acnt, tbla, tbl1, acc);
    } else if ((op === 50n)) {
      return xaRelaxP1Align8(ins, tail(insts), oldp, newp, vbase, acnt, tbla, tbl1, acc);
    } else if ((((op === 191n) || (op === 267n)) && (tail(ins) === null))) {
      const m = ((op === 267n) ? 63n : 31n);
      const osz = (al_wrap((0n - oldp)) & m);
      const nsz = (al_wrap((0n - newp)) & m);
      return xaRelaxPass1Loop(tail(insts), al_wrap((oldp + osz)), al_wrap((newp + nsz)), vbase, al_wrap((acnt + ((op === 267n) ? 5n : 3n))), tbla, tbl1, cons([op, nsz], acc));
    } else {
      const va = al_wrap((vbase + oldp));
      if (((op === 5n) && al_truthy(xaCanShortBrP(nth(2n, ins), va, acnt, tbla, 6n)))) {
        return xaRelaxPass1Loop(tail(insts), al_wrap((oldp + 6n)), al_wrap((newp + 2n)), vbase, acnt, tbla, tbl1, cons([6n, nth(1n, ins), nth(2n, ins)], acc));
      } else if (((op === 7n) && al_truthy(xaCanShortBrP(nth(1n, ins), va, acnt, tbla, 5n)))) {
        return xaRelaxPass1Loop(tail(insts), al_wrap((oldp + 5n)), al_wrap((newp + 2n)), vbase, acnt, tbla, tbl1, cons([8n, nth(1n, ins)], acc));
      } else {
        const sz = xaInstSize(ins, oldp);
        return xaRelaxPass1Loop(tail(insts), al_wrap((oldp + sz)), al_wrap((newp + sz)), vbase, acnt, tbla, tbl1, cons(ins, acc));
      }
    }
  }
}

/** Track old vs relaxed 16-byte alignment padding deltas during branch relaxation. */
export function xaRelaxP1Align16(ins: unknown, rem: unknown, oldp: unknown, newp: unknown, vbase: unknown, acnt: unknown, tbla: unknown, tbl1: unknown, acc: unknown): unknown {
  const osz = xaAlign16Pad(oldp);
  const nsz = xaAlign16Pad(newp);
  return xaRelaxPass1Loop(rem, al_wrap((oldp + osz)), al_wrap((newp + nsz)), vbase, al_wrap((acnt + 1n)), tbla, tbl1, cons(ins, acc));
}

/** Track old vs relaxed 8-byte alignment padding deltas during branch relaxation. */
export function xaRelaxP1Align8(ins: unknown, rem: unknown, oldp: unknown, newp: unknown, vbase: unknown, acnt: unknown, tbla: unknown, tbl1: unknown, acc: unknown): unknown {
  const osz = xaAlign8Pad(oldp);
  const nsz = xaAlign8Pad(newp);
  return xaRelaxPass1Loop(rem, al_wrap((oldp + osz)), al_wrap((newp + nsz)), vbase, al_wrap((acnt + 1n)), tbla, tbl1, cons(ins, acc));
}

/**
 * A straight-line immediate load or self-XOR already supplies the exact qword for a TC store.
 * Never look past a label (alternate entry), nor change an out-of-range immediate diagnostic.
 */
// local
function xaX64TcStoreSrc(prev: unknown, ins: unknown): unknown {
  const imm = nth(2n, ins);
  const op = head(prev);
  if ((al_eq(op, 4n) && al_equal(nth(2n, prev), imm) && al_truthy(xaI32Fits(imm)))) {
    return head(tail(prev));
  } else if (((al_eq(op, 27n) || al_eq(op, 163n)) &&
    al_eq(imm, 0n) &&
    al_eq(head(tail(prev)), nth(2n, prev)))) {
    return head(tail(prev));
  } else {
    return null;
  }
}

/** Copy just the prefix leading up to a rewrite. The unchanged tail can be shared with the original IR. */
export function xaX64CompactTcPrefix(xs: unknown, end: unknown, acc: unknown): unknown {
  if (al_eq(xs, end)) {
    return acc;
  } else {
    return xaX64CompactTcPrefix(tail(xs), end, cons(head(xs), acc));
  }
}

/** Replace immediate TC stores after existing producers, saving four bytes without new instructions or clobbers. */
// local
function xaX64CompactTcLoop(xs: unknown, prev: unknown, start: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaRevPrepend(acc, start);
  } else if (al_eq(caar(xs), 150n)) {
    const reg = xaX64TcStoreSrc(prev, head(xs));
    if ((reg === null)) {
      return xaX64CompactTcLoop(tail(xs), head(xs), start, acc);
    } else {
      return xaX64CompactTcLoop(tail(xs), head(xs), tail(xs), cons([71n, head(tail(head(xs))), reg], xaX64CompactTcPrefix(start, xs, acc)));
    }
  } else {
    return xaX64CompactTcLoop(tail(xs), head(xs), start, acc);
  }
}

/** Compact numeric x86 code after the IR optimizers and ABI checks, before sizing and relocations. */
export function xaX64CompactTcStores(insts: unknown): unknown {
  return xaX64CompactTcLoop(insts, null, insts, null);
}

/** Normalize, pre-measure, and relax a code IR chunk into final size, label table, and shrunk IR. */
export function xaRelaxCodeChunk(insts: unknown, startpos: unknown, vbase: unknown, seedtbl: unknown): unknown {
  const ninsts = xaX64CompactTcStores(xaNormInsts(insts));
  const p1a = xaPass1AlignLoop(ninsts, startpos, vbase, 0n, null);
  return xaRelaxPass1Loop(ninsts, startpos, startpos, vbase, 0n, tail(p1a), seedtbl, null);
}

/** Assemble code/data/bss into a 2-segment (RX text + RW data/bss) static ELF64 image at vbase 0x400000. */
export function xaEmitElfCore(codeinsts: unknown, datainsts: unknown, bsssize: unknown): unknown {
  const vbase = 4194304n;
  const codeoff = xaElfCodeOff();
  const rel = xaRelaxCodeChunk(codeinsts, codeoff, vbase, null);
  const codeend = head(rel);
  const tbl1 = nth(1n, rel);
  const rcode = nth(2n, rel);
  const dnorm = xaNormInsts(datainsts);
  const dataoff = xaPageAlign(codeend);
  const datavaddr = (vbase + dataoff);
  const p1d = xaPass1Loop(dnorm, 0n, datavaddr, tbl1);
  const datasz = head(p1d);
  const tbl2 = tail(p1d);
  const bsspad = xaAlign8Pad(datasz);
  const bssvaddr = ((datavaddr + datasz) + bsspad);
  const tbl3 = xaLblPut("xa_bss_base", bssvaddr, tbl2);
  const entry = xaLookupLabel("_start", tbl3);
  const dmemsz = ((datasz + bsspad) + bsssize);
  const r0 = xaPushElfEhdrRaw(entry, null);
  const r1 = xaPushElfPhdrRaw(5n, 0n, vbase, codeend, codeend, r0);
  const r2 = xaPushElfPhdrRaw(6n, dataoff, datavaddr, datasz, dmemsz, r1);
  const r2p = xaPushZerosRaw(xaElfHdrPad(codeoff, 176n), r2);
  const r3 = xaPass2RawLoop(rcode, codeoff, vbase, tbl3, r2p);
  const padlen = (dataoff - codeend);
  const r4 = xaPushZerosRaw(padlen, r3);
  const r5 = xaPass2RawLoop(dnorm, 0n, datavaddr, tbl3, r4);
  const chunks = reverse(r5);
  const totbytes = (dataoff + datasz);
  const codesz = (codeend - codeoff);
  return [chunks, totbytes, codesz, datasz, tbl3];
}

/** Assemble code/data/bss into (totbytes . packed-chunks) ready for direct binary ELF output. */
export function xaEmitElfPacked(codeinsts: unknown, datainsts: unknown, bsssize: unknown): unknown {
  const core = xaEmitElfCore(codeinsts, datainsts, bsssize);
  return cons(nth(1n, core), head(core));
}

/** Initialize a streaming incremental assembler state (current-pos global-label-map reverse-chunk-acc). */
export function xaStreamNew(startpos: unknown, seedtbl: unknown): unknown {
  return [startpos, seedtbl, null];
}

/** Emit a rel32 jmp/call opcode byte plus an unresolved (label . next-vaddr) patch placeholder. */
export function xaStreamPushRel5(opc: unknown, lbl: unknown, vaddr: unknown, acc: unknown): unknown {
  const pfx = xaPk1(opc);
  const a1 = cons(pfx, acc);
  const nxt = al_wrap((vaddr + 5n));
  const ref = cons(lbl, nxt);
  return cons(ref, a1);
}

/** Emit a resolved rel32 jmp/call immediately if target is known, else emit a streaming patch ref. */
export function xaStreamEncRel5(opc: unknown, lbl: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  const dst = xaLblGetVal(lbl, lbls);
  if ((dst === null)) {
    return xaStreamPushRel5(opc, lbl, vaddr, acc);
  } else {
    return xaEncRel5Dst(opc, lbl, dst, vaddr, acc);
  }
}

/** Emit a near jcc 2-byte opcode plus an unresolved (label . next-vaddr) patch placeholder. */
export function xaStreamPushJcc(cc: unknown, lbl: unknown, vaddr: unknown, acc: unknown): unknown {
  const ccnum = xaCcCode(cc);
  const opc2 = al_wrap((128n + ccnum));
  const pfx = xaPk2(15n, opc2);
  const a1 = cons(pfx, acc);
  const nxt = al_wrap((vaddr + 6n));
  const ref = cons(lbl, nxt);
  return cons(ref, a1);
}

/** Emit a resolved near jcc immediately if target is known, else emit a streaming patch ref. */
export function xaStreamEncJcc(cc: unknown, lbl: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  const dst = xaLblGetVal(lbl, lbls);
  if ((dst === null)) {
    return xaStreamPushJcc(cc, lbl, vaddr, acc);
  } else {
    return xaEncJccDst(cc, lbl, dst, vaddr, acc);
  }
}

/** Emit a RIP-relative op's REX+opcode+ModRM prefix plus an unresolved (label . next-vaddr) placeholder. */
export function xaStreamPushRipop(opc: unknown, r: unknown, lbl: unknown, vaddr: unknown, acc: unknown): unknown {
  const rex = xaRexW1(xaRegHi(r), 0n);
  const mrm = xaModrm(0n, xaRegLo(r), 5n);
  const pfx = (216172782113783808n | (rex | (al_wrap((opc << 8n)) | al_wrap((mrm << 16n)))));
  const a1 = cons(pfx, acc);
  const nxt = al_wrap((vaddr + 7n));
  const ref = cons(lbl, nxt);
  return cons(ref, a1);
}

/** Emit a resolved RIP-relative op immediately if target is known, else emit a streaming patch ref. */
export function xaStreamEncRipop(opc: unknown, r: unknown, lbl: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  const dst = xaLblGetVal(lbl, lbls);
  if ((dst === null)) {
    return xaStreamPushRipop(opc, r, lbl, vaddr, acc);
  } else {
    return xaEncRipopDst(opc, r, lbl, dst, vaddr, acc);
  }
}

/** Emit a resolved RIP-relative movdqu load if target is known, else emit prefix + streaming rel32 patch ref. */
export function xaStreamEncMovdquXrip(xmm: unknown, lbl: unknown, vaddr: unknown, lbls: unknown, acc: unknown): unknown {
  const dst = xaLblGetVal(lbl, lbls);
  if ((dst === null)) {
    const x = xaChkReg16(xmm, "movdqu-xrip");
    const hi = xaRegHi(x);
    const mrm = xaModrm(0n, xaRegLo(x), 5n);
    const sz = ((hi === 1n) ? 9n : 8n);
    const pfx = ((hi === 1n) ? xaPk5(243n, 68n, 15n, 111n, mrm) : xaPk4(243n, 15n, 111n, mrm));
    return cons(cons(lbl, al_wrap((vaddr + sz))), cons(pfx, acc));
  } else {
    return xaEncMovdquXripDst(xmm, lbl, dst, vaddr, acc);
  }
}

/**
 * Packs a pass-1 byte offset and alignment count into one fixnum `(pos << 20) | acnt` (falling back to a
 * cons pair) for allocation-free short-branch checks.
 */
export function xaPackPosAcnt(pos: unknown, acnt: unknown): unknown {
  if (((pos >= 0n) && (pos < 1099511627776n) && (acnt >= 0n) && (acnt < 1048576n))) {
    return (al_wrap((pos << 20n)) | acnt);
  } else {
    return cons(pos, acnt);
  }
}

/** Apply the same rel8 bound to the compact streaming label table. */
export function xaCanShortBrPosP(lbl: unknown, pos: unknown, acnt: unknown, tbl: unknown, nearSize: unknown): unknown {
  const info = xaLblGetVal(lbl, tbl);
  if ((info === null)) {
    return null;
  } else {
    const dstp = (pairp(info) ? head(info) : (info >> 20n));
    const dstac = (pairp(info) ? tail(info) : (info & 1048575n));
    return xaRel8SpanP(dstp, pos, al_wrap((dstac - acnt)), nearSize);
  }
}

/**
 * Fused pass-1 scan over one function's numeric IR. The public cursor is a byte run since the last event;
 * the inner loop keeps the run's origin fixed and only computes its length when it records an event.
 */
export function xaStreamPass1AlignFn(insts: unknown, pos: unknown, run: unknown, evts: unknown, meta: unknown): unknown {
  return xaStreamPass1AlignCursor(insts, pos, al_wrap((pos - run)), evts, meta);
}

/**
 * Sizes instructions and records compact label, branch and alignment events. `meta` packs
 * hasbr|acnt<<1|nlbls<<21. Returns nil if symbolic opcodes require normalization.
 */
// local
function xaStreamPass1AlignCursor(insts: unknown, pos: unknown, origin: unknown, evts: unknown, meta: unknown): unknown {
  if ((insts === null)) {
    return [pos, al_wrap((pos - origin)), evts, (meta >> 21n), al_bool((!((meta & 1n) === 0n)))];
  } else {
    const ins = head(insts);
    const rest = tail(insts);
    const op = head(ins);
    switch (op) {
      case 0n:
      {
        const lbl = head(tail(ins));
        const pa = xaPackPosAcnt(pos, ((meta >> 1n) & 1048575n));
        return xaStreamPass1AlignCursor(rest, pos, pos, cons(cons(al_wrap((al_wrap((pos - origin)) << 6n)), cons(pa, lbl)), evts), al_wrap((meta + 2097152n)));
      }
      case 1n:
      case 22n:
      case 23n:
      case 24n:
      case 25n:
      case 26n:
      case 27n:
      case 28n:
      case 29n:
      case 30n:
      {
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + 3n)), origin, evts, meta);
      }
      case 2n:
      case 14n:
      {
        const t1 = tail(ins);
        const t2 = tail(t1);
        const bl = (head(t2) & 7n);
        const disp = head(tail(t2));
        const sib = ((bl === 4n) ? 1n : 0n);
        const sz = (((disp === 0n) && (!(bl === 5n))) ? al_wrap((3n + sib)) : (((disp >= -128n) && (disp <= 127n)) ? al_wrap((4n + sib)) : al_wrap((7n + sib))));
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + sz)), origin, evts, meta);
      }
      case 3n:
      case 39n:
      {
        const t1 = tail(ins);
        const bl = (head(t1) & 7n);
        const disp = head(tail(t1));
        const sib = ((bl === 4n) ? 1n : 0n);
        const sz = (((disp === 0n) && (!(bl === 5n))) ? al_wrap((3n + sib)) : (((disp >= -128n) && (disp <= 127n)) ? al_wrap((4n + sib)) : al_wrap((7n + sib))));
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + sz)), origin, evts, meta);
      }
      case 4n:
      {
        const t1 = tail(ins);
        const sz = xaMovriSize(head(t1), head(tail(t1)));
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + sz)), origin, evts, meta);
      }
      case 5n:
      {
        const lbl = head(tail(tail(ins)));
        const pa = xaPackPosAcnt(pos, ((meta >> 1n) & 1048575n));
        const next = al_wrap((pos + 6n));
        return xaStreamPass1AlignCursor(rest, next, next, cons(cons((al_wrap((al_wrap((pos - origin)) << 6n)) | 5n), cons(pa, lbl)), evts), (meta | 1n));
      }
      case 6n:
      case 8n:
      {
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + 2n)), origin, evts, meta);
      }
      case 7n:
      {
        const lbl = head(tail(ins));
        const pa = xaPackPosAcnt(pos, ((meta >> 1n) & 1048575n));
        const next = al_wrap((pos + 5n));
        return xaStreamPass1AlignCursor(rest, next, next, cons(cons((al_wrap((al_wrap((pos - origin)) << 6n)) | 7n), cons(pa, lbl)), evts), (meta | 1n));
      }
      case 9n:
      {
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + 5n)), origin, evts, meta);
      }
      case 10n:
      case 11n:
      case 12n:
      case 31n:
      case 32n:
      case 33n:
      case 266n:
      {
        const args = tail(ins);
        const sz = (
          (op === 266n)
            ? xaAdd32riSize(head(args), head(tail(args)))
            : xaAluriSize(head(args), head(tail(args)))
        );
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + sz)), origin, evts, meta);
      }
      case 13n:
      {
        const t1 = tail(ins);
        const sz = xaTestriSize(head(t1), head(tail(t1)));
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + sz)), origin, evts, meta);
      }
      case 15n:
      case 16n:
      case 17n:
      {
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + 7n)), origin, evts, meta);
      }
      case 18n:
      case 19n:
      {
        const sz = ((head(tail(ins)) >= 8n) ? 2n : 1n);
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + sz)), origin, evts, meta);
      }
      case 21n:
      {
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + 1n)), origin, evts, meta);
      }
      case 34n:
      case 35n:
      case 36n:
      {
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + xaShiftriSize(nth(2n, ins)))), origin, evts, meta);
      }
      case 37n:
      {
        return xaStreamPass1AlignCursor(rest, al_wrap((pos + 4n)), origin, evts, meta);
      }
      case 50n:
      case 51n:
      {
        const next = al_wrap((pos + ((op === 51n) ? xaAlign16Pad(pos) : xaAlign8Pad(pos))));
        return xaStreamPass1AlignCursor(rest, next, next, cons((al_wrap((al_wrap((pos - origin)) << 6n)) | op), evts), al_wrap((meta + 2n)));
      }
      default:
      {
        if ((((op === 191n) || (op === 267n)) && (tail(ins) === null))) {
          const m = ((op === 267n) ? 63n : 31n);
          const next = al_wrap((pos + (al_wrap((0n - pos)) & m)));
          return xaStreamPass1AlignCursor(rest, next, next, cons((al_wrap((al_wrap((pos - origin)) << 6n)) | m), evts), al_wrap((meta + ((op === 267n) ? 10n : 6n))));
        } else if (numberp(op)) {
          return xaStreamPass1AlignCursor(rest, al_wrap((pos + xaInstSize(ins, pos))), origin, evts, meta);
        } else {
          return null;
        }
      }
    }
  }
}

/** Populates a hash map of label -> packed `(pos, acnt)` from compact pass-1 events for branch-relaxation lookup (>8 labels). */
export function xaBuildTblaMap(fevts: unknown, tbl: unknown): unknown {
  if ((fevts === null)) {
    return tbl;
  } else {
    const ev = head(fevts);
    if ((pairp(ev) && ((head(ev) & 63n) === 0n))) {
      const pl = tail(ev);
      return xaBuildTblaMap(tail(fevts), mapPut(tbl, tail(pl), head(pl)));
    } else {
      return xaBuildTblaMap(tail(fevts), tbl);
    }
  }
}

/** Builds an alist of `(lbl . packed (pos, acnt))` from compact pass-1 events for branch relaxation (<=8 labels). */
export function xaBuildTblaAlist(fevts: unknown, tbl: unknown): unknown {
  if ((fevts === null)) {
    return tbl;
  } else {
    const ev = head(fevts);
    if ((pairp(ev) && ((head(ev) & 63n) === 0n))) {
      const pl = tail(ev);
      return xaBuildTblaAlist(tail(fevts), cons(cons(tail(pl), head(pl)), tbl));
    } else {
      return xaBuildTblaAlist(tail(fevts), tbl);
    }
  }
}

/** Commits final global and local label virtual addresses directly from compact pass-1 events when a function has no relaxable branches. */
export function xaApplyEvtsNobr(fevts: unknown, vbase: unknown, usemap: unknown, gtbl: unknown, ltbl: unknown): unknown {
  if ((fevts === null)) {
    return cons(gtbl, ltbl);
  } else {
    const ev = head(fevts);
    if ((pairp(ev) && ((head(ev) & 63n) === 0n))) {
      const pl = tail(ev);
      const pa = head(pl);
      const lbl = tail(pl);
      const pos = (pairp(pa) ? head(pa) : (pa >> 20n));
      const addr = al_wrap((vbase + pos));
      if (numberp(lbl)) {
        return xaApplyEvtsNobr(tail(fevts), vbase, usemap, gtbl, (al_truthy(usemap) ? mapPut(ltbl, lbl, addr) : cons(cons(lbl, addr), ltbl)));
      } else {
        return xaApplyEvtsNobr(tail(fevts), vbase, usemap, mapPut(((gtbl === null) ? new Map() : gtbl), lbl, addr), ltbl);
      }
    } else {
      return xaApplyEvtsNobr(tail(fevts), vbase, usemap, gtbl, ltbl);
    }
  }
}

/** Relax and stream-encode a top-level IR chunk, updating position, global labels, and chunk accumulator. */
export function xaStreamAddIr(insts: unknown, vbase: unknown, sst: unknown): unknown {
  return xaStreamAddFnIr(insts, vbase, sst);
}

/**
 * Walks compact pass-1 events in one pass to relax eligible `jcc`/`jmp` branches to 2-byte `rel8` form, recompute
 * align padding and label addresses, and record per-branch short flags.
 */
export function xaRelaxFnEvents(evts: unknown, newp: unknown, vbase: unknown, tbla: unknown, usemap: unknown, gtbl: unknown, ltbl: unknown, brflags: unknown): unknown {
  if ((evts === null)) {
    return [newp, gtbl, ltbl, reverse(brflags)];
  } else {
    const ev = head(evts);
    const rest = tail(evts);
    if (pairp(ev)) {
      const hdr = head(ev);
      const op = (hdr & 63n);
      const p0 = al_wrap((newp + (hdr >> 6n)));
      const pl = tail(ev);
      const pa = head(pl);
      const lbl = tail(pl);
      switch (op) {
        case 0n:
        {
          const addr = al_wrap((vbase + p0));
          if (numberp(lbl)) {
            return xaRelaxFnEvents(rest, p0, vbase, tbla, usemap, gtbl, (al_truthy(usemap) ? mapPut(ltbl, lbl, addr) : cons(cons(lbl, addr), ltbl)), brflags);
          } else {
            return xaRelaxFnEvents(rest, p0, vbase, tbla, usemap, mapPut(((gtbl === null) ? new Map() : gtbl), lbl, addr), ltbl, brflags);
          }
        }
        case 5n:
        {
          const oldp = (pairp(pa) ? head(pa) : (pa >> 20n));
          const acnt = (pairp(pa) ? tail(pa) : (pa & 1048575n));
          if (al_truthy(xaCanShortBrPosP(lbl, oldp, acnt, tbla, 6n))) {
            return xaRelaxFnEvents(rest, al_wrap((p0 + 2n)), vbase, tbla, usemap, gtbl, ltbl, cons(true, brflags));
          } else {
            return xaRelaxFnEvents(rest, al_wrap((p0 + 6n)), vbase, tbla, usemap, gtbl, ltbl, cons(null, brflags));
          }
        }
        default:
        {
          const oldp = (pairp(pa) ? head(pa) : (pa >> 20n));
          const acnt = (pairp(pa) ? tail(pa) : (pa & 1048575n));
          if (al_truthy(xaCanShortBrPosP(lbl, oldp, acnt, tbla, 5n))) {
            return xaRelaxFnEvents(rest, al_wrap((p0 + 2n)), vbase, tbla, usemap, gtbl, ltbl, cons(true, brflags));
          } else {
            return xaRelaxFnEvents(rest, al_wrap((p0 + 5n)), vbase, tbla, usemap, gtbl, ltbl, cons(null, brflags));
          }
        }
      }
    } else {
      const op = (ev & 63n);
      const p0 = al_wrap((newp + (ev >> 6n)));
      if ((op === 51n)) {
        return xaRelaxFnEvents(rest, al_wrap((p0 + xaAlign16Pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags);
      } else if ((op === 31n)) {
        return xaRelaxFnEvents(rest, al_wrap((p0 + xaAlign32Pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags);
      } else if ((op === 63n)) {
        return xaRelaxFnEvents(rest, al_wrap((p0 + xaAlign64Pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags);
      } else {
        return xaRelaxFnEvents(rest, al_wrap((p0 + xaAlign8Pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags);
      }
    }
  }
}

/** Per-function streaming encoder routing numeric local labels to ltbl and named labels to gtbl. */
export function xaStreamFnEncInst(ins: unknown, vaddr: unknown, gtbl: unknown, ltbl: unknown, acc: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 7n:
    {
      const lbl = nth(1n, ins);
      return xaStreamEncRel5(233n, lbl, vaddr, (numberp(lbl) ? ltbl : gtbl), acc);
    }
    case 9n:
    {
      const lbl = nth(1n, ins);
      return xaStreamEncRel5(232n, lbl, vaddr, (numberp(lbl) ? ltbl : gtbl), acc);
    }
    case 5n:
    {
      const lbl = nth(2n, ins);
      return xaStreamEncJcc(nth(1n, ins), lbl, vaddr, (numberp(lbl) ? ltbl : gtbl), acc);
    }
    case 15n:
    {
      const lbl = nth(2n, ins);
      return xaStreamEncRipop(141n, nth(1n, ins), lbl, vaddr, (numberp(lbl) ? ltbl : gtbl), acc);
    }
    case 16n:
    {
      const lbl = nth(2n, ins);
      return xaStreamEncRipop(139n, nth(1n, ins), lbl, vaddr, (numberp(lbl) ? ltbl : gtbl), acc);
    }
    case 17n:
    {
      const lbl = nth(1n, ins);
      return xaStreamEncRipop(137n, nth(2n, ins), lbl, vaddr, (numberp(lbl) ? ltbl : gtbl), acc);
    }
    case 180n:
    {
      const lbl = nth(2n, ins);
      return xaStreamEncMovdquXrip(nth(1n, ins), lbl, vaddr, (numberp(lbl) ? ltbl : gtbl), acc);
    }
    case 6n:
    {
      const lbl = nth(2n, ins);
      return xaEncJccsRaw(nth(1n, ins), lbl, vaddr, (numberp(lbl) ? ltbl : gtbl), acc);
    }
    case 8n:
    {
      const lbl = nth(1n, ins);
      return xaEncJmpsRawTo(lbl, vaddr, (numberp(lbl) ? ltbl : gtbl), acc);
    }
    case 47n:
    {
      const lbl = nth(1n, ins);
      return xaEncInstRaw(ins, vaddr, (numberp(lbl) ? ltbl : gtbl), acc);
    }
    default:
    {
      return xaEncInstRaw(ins, vaddr, gtbl, acc);
    }
  }
}

/**
 * 6-register direct self-TCO pass-2 encoder for one function's relaxed IR (valid whenever `vbase` is 16-byte aligned).
 * Inlines the hot `memop`/`movri`/`aluri`/`testri` encoders to eliminate mutual tail-call frame churn.
 */
export function xaStreamFnPass2Loop(insts: unknown, va: unknown, gtbl: unknown, ltbl: unknown, brflags: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    const rest = tail(insts);
    const op = head(ins);
    switch (op) {
      case 0n:
      {
        return xaStreamFnPass2Loop(rest, va, gtbl, ltbl, brflags, acc);
      }
      case 1n:
      {
        const fields = tail(ins);
        return xaStreamFnPass2Loop(rest, al_wrap((va + 3n)), gtbl, ltbl, brflags, cons(xaEncRrWord(137n, head(fields), head(tail(fields))), acc));
      }
      case 2n:
      case 14n:
      {
        const t1 = tail(ins);
        const t2 = tail(t1);
        const r = head(t1);
        const base = head(t2);
        const disp = head(tail(t2));
        const opc8 = ((op === 2n) ? 35584n : 36096n);
        const bl = (base & 7n);
        const hassib = al_bool((bl === 4n));
        const rex = (((r >= 8n) ? 76n : 72n) | ((base >= 8n) ? 1n : 0n));
        const hdr = ((rex | opc8) | al_wrap(((al_wrap(((r & 7n) << 3n)) | bl) << 16n)));
        if (((disp === 0n) && (!(bl === 5n)))) {
          if (al_truthy(hassib)) {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 4n)), gtbl, ltbl, brflags, cons((288230376755691520n | hdr), acc));
          } else {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 3n)), gtbl, ltbl, brflags, cons((216172782113783808n | hdr), acc));
          }
        } else if (((disp >= -128n) && (disp <= 127n))) {
          const h3 = (hdr | 4194304n);
          if (al_truthy(hassib)) {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 5n)), gtbl, ltbl, brflags, cons((360287970793619456n | (h3 | al_wrap(((disp & 255n) << 32n)))), acc));
          } else {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 4n)), gtbl, ltbl, brflags, cons((288230376151711744n | (h3 | al_wrap(((disp & 255n) << 24n)))), acc));
          }
        } else {
          const d32 = (xaChkI32(disp, "mem32") & 4294967295n);
          const h3 = (hdr | 8388608n);
          if (al_truthy(hassib)) {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 8n)), gtbl, ltbl, brflags, cons((360287970189639716n | al_wrap((d32 << 8n))), cons((216172782113783808n | h3), acc)));
          } else {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 7n)), gtbl, ltbl, brflags, cons((504403158265495552n | (h3 | al_wrap((d32 << 24n)))), acc));
          }
        }
      }
      case 3n:
      case 39n:
      {
        const t1 = tail(ins);
        const t2 = tail(t1);
        const base = head(t1);
        const disp = head(t2);
        const r = head(tail(t2));
        const is3 = al_bool((op === 3n));
        const opc8 = (al_truthy(is3) ? 35072n : 34816n);
        const bl = (base & 7n);
        const hassib = al_bool((bl === 4n));
        const rex = ((al_truthy(is3) ? 72n : 64n) | (((r >= 8n) ? 4n : 0n) | ((base >= 8n) ? 1n : 0n)));
        const hdr = ((rex | opc8) | al_wrap(((al_wrap(((r & 7n) << 3n)) | bl) << 16n)));
        if (((disp === 0n) && (!(bl === 5n)))) {
          if (al_truthy(hassib)) {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 4n)), gtbl, ltbl, brflags, cons((288230376755691520n | hdr), acc));
          } else {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 3n)), gtbl, ltbl, brflags, cons((216172782113783808n | hdr), acc));
          }
        } else if (((disp >= -128n) && (disp <= 127n))) {
          const h3 = (hdr | 4194304n);
          if (al_truthy(hassib)) {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 5n)), gtbl, ltbl, brflags, cons((360287970793619456n | (h3 | al_wrap(((disp & 255n) << 32n)))), acc));
          } else {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 4n)), gtbl, ltbl, brflags, cons((288230376151711744n | (h3 | al_wrap(((disp & 255n) << 24n)))), acc));
          }
        } else {
          const d32 = (xaChkI32(disp, "mem32") & 4294967295n);
          const h3 = (hdr | 8388608n);
          if (al_truthy(hassib)) {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 8n)), gtbl, ltbl, brflags, cons((360287970189639716n | al_wrap((d32 << 8n))), cons((216172782113783808n | h3), acc)));
          } else {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 7n)), gtbl, ltbl, brflags, cons((504403158265495552n | (h3 | al_wrap((d32 << 24n)))), acc));
          }
        }
      }
      case 4n:
      {
        const t1 = tail(ins);
        const dst = head(t1);
        const imm = head(tail(t1));
        const hi = xaRegHi(dst);
        const dlo = xaRegLo(dst);
        if (al_truthy(xaU32Fits(imm))) {
          const opb = al_wrap((184n + dlo));
          if ((hi === 1n)) {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 6n)), gtbl, ltbl, brflags, cons((432345564227567681n | (al_wrap((opb << 8n)) | al_wrap((imm << 16n)))), acc));
          } else {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 5n)), gtbl, ltbl, brflags, cons((360287970189639680n | (opb | al_wrap((imm << 8n)))), acc));
          }
        } else {
          const rex = xaRexB(hi);
          if (al_truthy(xaI32Fits(imm))) {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 7n)), gtbl, ltbl, brflags, cons(
              (504403158265546496n | (rex | (al_wrap((xaModrm(3n, 0n, dlo) << 16n)) | al_wrap(((imm & 4294967295n) << 24n))))),
              acc
            ));
          } else {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 10n)), gtbl, ltbl, brflags, xaPushU64Raw(imm, cons(xaPk2(rex, al_wrap((184n + dlo))), acc)));
          }
        }
      }
      case 5n:
      {
        const t1 = tail(ins);
        const cc = head(t1);
        const lbl = head(tail(t1));
        const issh = (pairp(brflags) ? head(brflags) : null);
        const nbr = (pairp(brflags) ? tail(brflags) : null);
        if (al_truthy(issh)) {
          return xaStreamFnPass2Loop(rest, al_wrap((va + 2n)), gtbl, ltbl, nbr, xaEncJccsRaw(cc, lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
        } else {
          return xaStreamFnPass2Loop(rest, al_wrap((va + 6n)), gtbl, ltbl, nbr, xaStreamEncJcc(cc, lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
        }
      }
      case 6n:
      {
        const t1 = tail(ins);
        const cc = head(t1);
        const lbl = head(tail(t1));
        return xaStreamFnPass2Loop(rest, al_wrap((va + 2n)), gtbl, ltbl, brflags, xaEncJccsRaw(cc, lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
      }
      case 7n:
      {
        const lbl = head(tail(ins));
        const issh = (pairp(brflags) ? head(brflags) : null);
        const nbr = (pairp(brflags) ? tail(brflags) : null);
        if (al_truthy(issh)) {
          return xaStreamFnPass2Loop(rest, al_wrap((va + 2n)), gtbl, ltbl, nbr, xaEncJmpsRawTo(lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
        } else {
          return xaStreamFnPass2Loop(rest, al_wrap((va + 5n)), gtbl, ltbl, nbr, xaStreamEncRel5(233n, lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
        }
      }
      case 8n:
      {
        const lbl = head(tail(ins));
        return xaStreamFnPass2Loop(rest, al_wrap((va + 2n)), gtbl, ltbl, brflags, xaEncJmpsRawTo(lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
      }
      case 9n:
      {
        const lbl = head(tail(ins));
        return xaStreamFnPass2Loop(rest, al_wrap((va + 5n)), gtbl, ltbl, brflags, xaStreamEncRel5(232n, lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
      }
      case 10n:
      case 11n:
      case 12n:
      case 31n:
      case 32n:
      case 33n:
      case 266n:
      {
        const args = tail(ins);
        const dst = head(args);
        const imm = head(tail(args));
        return xaStreamFnPass2Loop(rest, al_wrap((va + ((op === 266n) ? xaAdd32riSize(dst, imm) : xaAluriSize(dst, imm)))), gtbl, ltbl, brflags, ((op === 266n) ? xaEncAdd32riRaw(dst, imm, acc) : xaEncAluriRaw(op, dst, imm, acc)));
      }
      case 13n:
      {
        const t1 = tail(ins);
        const dst = head(t1);
        const imm = head(tail(t1));
        if (((imm >= 0n) && (imm <= 127n))) {
          if ((dst === 0n)) {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 2n)), gtbl, ltbl, brflags, cons(xaPk2(168n, imm), acc));
          } else if ((dst <= 3n)) {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 3n)), gtbl, ltbl, brflags, cons((216172782113784054n | (al_wrap((xaModrm(3n, 0n, dst) << 8n)) | al_wrap((imm << 16n)))), acc));
          } else if ((dst <= 7n)) {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 4n)), gtbl, ltbl, brflags, cons((288230376151774784n | (al_wrap((xaModrm(3n, 0n, dst) << 16n)) | al_wrap((imm << 24n)))), acc));
          } else {
            return xaStreamFnPass2Loop(rest, al_wrap((va + 4n)), gtbl, ltbl, brflags, cons(
              (288230376151774785n | (al_wrap((xaModrm(3n, 0n, xaRegLo(dst)) << 16n)) | al_wrap((imm << 24n)))),
              acc
            ));
          }
        } else {
          const rex = xaRexB(xaRegHi(dst));
          const mrm = xaModrm(3n, 0n, xaRegLo(dst));
          return xaStreamFnPass2Loop(rest, al_wrap((va + 7n)), gtbl, ltbl, brflags, cons(
            (504403158265558784n | (rex | (al_wrap((mrm << 16n)) | al_wrap(((xaChkI32(imm, "test-ri") & 4294967295n) << 24n))))),
            acc
          ));
        }
      }
      case 15n:
      {
        const t1 = tail(ins);
        const r = head(t1);
        const lbl = head(tail(t1));
        return xaStreamFnPass2Loop(rest, al_wrap((va + 7n)), gtbl, ltbl, brflags, xaStreamEncRipop(141n, r, lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
      }
      case 16n:
      {
        const t1 = tail(ins);
        const r = head(t1);
        const lbl = head(tail(t1));
        return xaStreamFnPass2Loop(rest, al_wrap((va + 7n)), gtbl, ltbl, brflags, xaStreamEncRipop(139n, r, lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
      }
      case 17n:
      {
        const t1 = tail(ins);
        const lbl = head(t1);
        const r = head(tail(t1));
        return xaStreamFnPass2Loop(rest, al_wrap((va + 7n)), gtbl, ltbl, brflags, xaStreamEncRipop(137n, r, lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
      }
      case 18n:
      {
        const r = head(tail(ins));
        const hi = xaRegHi(r);
        const opb = al_wrap((80n + xaRegLo(r)));
        if ((hi === 1n)) {
          return xaStreamFnPass2Loop(rest, al_wrap((va + 2n)), gtbl, ltbl, brflags, cons((144115188075855937n | al_wrap((opb << 8n))), acc));
        } else {
          return xaStreamFnPass2Loop(rest, al_wrap((va + 1n)), gtbl, ltbl, brflags, cons((72057594037927936n | opb), acc));
        }
      }
      case 19n:
      {
        const r = head(tail(ins));
        const hi = xaRegHi(r);
        const opb = al_wrap((88n + xaRegLo(r)));
        if ((hi === 1n)) {
          return xaStreamFnPass2Loop(rest, al_wrap((va + 2n)), gtbl, ltbl, brflags, cons((144115188075855937n | al_wrap((opb << 8n))), acc));
        } else {
          return xaStreamFnPass2Loop(rest, al_wrap((va + 1n)), gtbl, ltbl, brflags, cons((72057594037927936n | opb), acc));
        }
      }
      case 21n:
      {
        return xaStreamFnPass2Loop(rest, al_wrap((va + 1n)), gtbl, ltbl, brflags, cons(72057594037928131n, acc));
      }
      case 22n:
      case 23n:
      case 24n:
      case 25n:
      case 26n:
      case 27n:
      case 28n:
      case 29n:
      case 30n:
      {
        const fields = tail(ins);
        return xaStreamFnPass2Loop(rest, al_wrap((va + 3n)), gtbl, ltbl, brflags, cons(xaEncRrWord(xaAluRrOpcode(op), head(fields), head(tail(fields))), acc));
      }
      case 34n:
      case 35n:
      case 36n:
      {
        const args = tail(ins);
        const dst = head(args);
        const cnt = head(tail(args));
        return xaStreamFnPass2Loop(rest, al_wrap((va + xaShiftriSize(cnt))), gtbl, ltbl, brflags, xaEncShiftrRaw(op, dst, cnt, acc));
      }
      case 37n:
      {
        const t1 = tail(ins);
        return xaStreamFnPass2Loop(rest, al_wrap((va + 4n)), gtbl, ltbl, brflags, xaEncImulrrRaw(head(t1), head(tail(t1)), acc));
      }
      default:
      {
        const sz = xaInstSize(ins, va);
        const nacc = xaStreamFnEncInst(ins, va, gtbl, ltbl, acc);
        return xaStreamFnPass2Loop(rest, al_wrap((va + sz)), gtbl, ltbl, brflags, nacc);
      }
    }
  }
}

/** Fallback pass-2 loop for rare unaligned `vbase` values where `align8`/`align16` padding depends on `pos` rather than `vbase + pos`. */
export function xaStreamFnPass2Unaligned(insts: unknown, pos: unknown, vbase: unknown, gtbl: unknown, ltbl: unknown, brflags: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    const rest = tail(insts);
    const op = head(ins);
    const va = al_wrap((vbase + pos));
    switch (op) {
      case 50n:
      {
        const pad = xaAlign8Pad(pos);
        return xaStreamFnPass2Unaligned(rest, al_wrap((pos + pad)), vbase, gtbl, ltbl, brflags, xaPushZerosRaw(pad, acc));
      }
      case 51n:
      case 191n:
      case 267n:
      {
        const pad = ((op === 51n) ? xaAlign16Pad(pos) : xaAlignOpPad(ins, pos, ((op === 267n) ? 63n : 31n)));
        return xaStreamFnPass2Unaligned(rest, al_wrap((pos + pad)), vbase, gtbl, ltbl, brflags, xaPushNopsRaw(pad, acc));
      }
      case 5n:
      {
        const t1 = tail(ins);
        const cc = head(t1);
        const lbl = head(tail(t1));
        const issh = (pairp(brflags) ? head(brflags) : null);
        const nbr = (pairp(brflags) ? tail(brflags) : null);
        if (al_truthy(issh)) {
          return xaStreamFnPass2Unaligned(rest, al_wrap((pos + 2n)), vbase, gtbl, ltbl, nbr, xaEncJccsRaw(cc, lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
        } else {
          return xaStreamFnPass2Unaligned(rest, al_wrap((pos + 6n)), vbase, gtbl, ltbl, nbr, xaStreamEncJcc(cc, lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
        }
      }
      case 7n:
      {
        const lbl = head(tail(ins));
        const issh = (pairp(brflags) ? head(brflags) : null);
        const nbr = (pairp(brflags) ? tail(brflags) : null);
        if (al_truthy(issh)) {
          return xaStreamFnPass2Unaligned(rest, al_wrap((pos + 2n)), vbase, gtbl, ltbl, nbr, xaEncJmpsRawTo(lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
        } else {
          return xaStreamFnPass2Unaligned(rest, al_wrap((pos + 5n)), vbase, gtbl, ltbl, nbr, xaStreamEncRel5(233n, lbl, va, (numberp(lbl) ? ltbl : gtbl), acc));
        }
      }
      default:
      {
        const sz = xaInstSize(ins, pos);
        const nacc = xaStreamFnEncInst(ins, va, gtbl, ltbl, acc);
        return xaStreamFnPass2Unaligned(rest, al_wrap((pos + sz)), vbase, gtbl, ltbl, brflags, nacc);
      }
    }
  }
}

/** Return the required base-alignment mask (`15`, `31`, or `63`) for `insts` to use the vaddr-aligned pass-2 fast path. */
export function xaAlignReqMask(insts: unknown, m: bigint): bigint {
  if ((insts === null)) {
    return m;
  } else {
    const op = head(head(insts));
    if ((op === 267n)) {
      return 63n;
    } else if ((op === 191n)) {
      return xaAlignReqMask(tail(insts), 31n);
    } else {
      return xaAlignReqMask(tail(insts), m);
    }
  }
}

/** Dispatch pass-2 encoding to the aligned fast path (when `vbase` satisfies `xa-align-req-mask`) or unaligned fallback. */
export function xaStreamFnPass2(insts: unknown, pos: unknown, vbase: unknown, gtbl: unknown, ltbl: unknown, brflags: unknown, acc: unknown): unknown {
  if ((((vbase & 63n) === 0n) || ((vbase & xaAlignReqMask(insts, 15n)) === 0n))) {
    return xaStreamFnPass2Loop(insts, al_wrap((vbase + pos)), gtbl, ltbl, brflags, acc);
  } else {
    return xaStreamFnPass2Unaligned(insts, pos, vbase, gtbl, ltbl, brflags, acc);
  }
}

/**
 * Per-function streaming assembler: runs pass-1 sizing (normalizing symbolic IR on demand), applies fast-path
 * or relaxed label layout, and encodes pass-2 bytes.
 */
export function xaStreamAddFnIrNorm(ninsts: unknown, pos: unknown, vbase: unknown, gtbl: unknown, acc: unknown): unknown {
  const p1 = xaStreamPass1AlignFn(ninsts, pos, 0n, null, 0n);
  if ((p1 === null)) {
    return xaStreamAddFnIrNorm(xaNormInstsLoop(ninsts, null), pos, vbase, gtbl, acc);
  } else {
    const endpos = nth(0n, p1);
    const tailrun = nth(1n, p1);
    const evts = nth(2n, p1);
    const nlbls = nth(3n, p1);
    const hasbr = nth(4n, p1);
    if ((nlbls === 0n)) {
      return [endpos, gtbl, xaStreamFnPass2(ninsts, pos, vbase, gtbl, null, null, acc)];
    } else if ((hasbr === null)) {
      const fevts = reverse(evts);
      const usemap = al_bool((nlbls > 8n));
      const tp = xaApplyEvtsNobr(fevts, vbase, usemap, gtbl, (al_truthy(usemap) ? new Map() : null));
      const gtbl1 = head(tp);
      const ltbl1 = tail(tp);
      const nacc = xaStreamFnPass2(ninsts, pos, vbase, gtbl1, ltbl1, null, acc);
      return [endpos, gtbl1, nacc];
    } else {
      const fevts = reverse(evts);
      const usemap = al_bool((nlbls > 8n));
      const tbla = (al_truthy(usemap) ? xaBuildTblaMap(fevts, new Map()) : xaBuildTblaAlist(fevts, null));
      const rel = xaRelaxFnEvents(fevts, pos, vbase, tbla, usemap, gtbl, (al_truthy(usemap) ? new Map() : null), null);
      const newpos = al_wrap((head(rel) + tailrun));
      const gtbl1 = nth(1n, rel);
      const ltbl1 = nth(2n, rel);
      const brflags = nth(3n, rel);
      const nacc = xaStreamFnPass2(ninsts, pos, vbase, gtbl1, ltbl1, brflags, acc);
      return [newpos, gtbl1, nacc];
    }
  }
}

/** Relax and stream-encode one function's IR without polluting the global label table with numeric local labels. */
export function xaStreamAddFnIr(insts: unknown, vbase: unknown, sst: unknown): unknown {
  return xaStreamAddFnIrNorm(xaX64CompactTcStores(xaNormInsts(insts)), head(sst), vbase, nth(1n, sst), nth(2n, sst));
}

/**
 * Resolves reversed XAO chunk relocations against the final label table into an `i64-vec` of
 * `(fwd-idx, packed-rel32)` patches, failing on unknown labels or `i32` overflow.
 */
export function xaStreamResolveRelsRev(rrels: unknown, last: unknown, cvbase: unknown, tbl: unknown, acc: unknown): unknown {
  if ((rrels === null)) {
    return [...acc];
  } else {
    const rent = head(rrels);
    const fwdIdx = al_wrap((last - head(rent)));
    const el = tail(rent);
    const lbl = head(el);
    const dst = (tbl.get(lbl) ?? null);
    if ((dst === null)) {
      throw new Error(("Unknown x86 label: " + xaGasLbl(lbl)));
    } else {
      const nxt = al_wrap((cvbase + tail(el)));
      const rel = al_wrap((dst - nxt));
      if (((rel >= -2147483648n) && (rel <= 2147483647n))) {
        const pk = (288230376151711744n | (rel & 4294967295n));
        return xaStreamResolveRelsRev(tail(rrels), last, cvbase, tbl, cons(fwdIdx, cons(pk, acc)));
      } else {
        throw new Error(("32-bit immediate/disp/rel out of range: " + xaGasLbl(lbl)));
      }
    }
  }
}

/** Resolve deferred relocations for a pre-assembled XAO cache chunk into an i64-vec of (idx, packed-rel32) patches. */
export function xaStreamResolveRels(rels: unknown, last: unknown, cvbase: unknown, tbl: unknown, acc: unknown): unknown {
  if ((rels === null)) {
    return [...null];
  } else if ((tbl === null)) {
    throw new Error(("Unknown x86 label: " + xaGasLbl(head(tail(head(rels))))));
  } else {
    return xaStreamResolveRelsRev(reverse(rels), last, cvbase, tbl, null);
  }
}

/** Produce a patched (pvec rvec) pair for an XAO cached code chunk against the final global label map. */
export function xaStreamResolveChunk(el: unknown, tbl: unknown): unknown {
  const pvec = al_at(el, 0n);
  const plen = al_at(el, 1n);
  const rels = al_at(el, 2n);
  const cvbase = al_at(el, 3n);
  const rvec = xaStreamResolveRels(rels, al_wrap((plen - 1n)), cvbase, tbl, null);
  return [pvec, rvec];
}

/** Resolve one deferred streaming (label . next-vaddr) pair into a packed 4-byte rel32 chunk. */
export function xaStreamResolveRef(el: unknown, rem: unknown, tbl: unknown, out: unknown): unknown {
  const lbl = head(el);
  const dst = xaLookupLabel(lbl, tbl);
  const nxt = tail(el);
  const rel = xaChkI32Lbl(al_wrap((dst - nxt)), lbl);
  const pk = xaPkU32(rel);
  return xaStreamResolveLoop(rem, tbl, cons(pk, out));
}

/**
 * Worker resolving one `(el . tbl)` chunk-relocation task in parallel. It returns only the patch `i64-vec`: the code
 * `pvec` stays in the parent heap (the parent pairs them), so the worker result transfer never copies chunk code.
 */
export function xaStreamResolveChunkTask(task: unknown): unknown {
  const el = head(task);
  return xaStreamResolveRels(al_at(el, 2n), al_wrap((al_at(el, 1n) - 1n)), al_at(el, 3n), tail(task), null);
}

/** Collect all deferred XAO/parallel chunk vectors from `revacc` into a reverse task list for parallel resolution. */
export function xaStreamCollectVecTasks(revacc: unknown, tbl: unknown, cnt: unknown, acc: unknown): unknown {
  if ((revacc === null)) {
    return cons(cnt, acc);
  } else {
    const el = head(revacc);
    if (vecp(el)) {
      return xaStreamCollectVecTasks(tail(revacc), tbl, al_wrap((cnt + 1n)), cons(cons(el, tbl), acc));
    } else {
      return xaStreamCollectVecTasks(tail(revacc), tbl, cnt, acc);
    }
  }
}

/** Convert a list of tasks into a vector for `pmap-vec`. */
export function xaStreamTasksToVec(xs: unknown): unknown {
  if ((xs === null)) {
    return [];
  } else {
    return vec(...xs);
  }
}

/**
 * Reverse the streaming chunk accumulator while pairing each chunk's code with its pre-resolved patch vector and
 * patching scalar rel32 refs.
 */
export function xaStreamResolveParLoop(revacc: unknown, tbl: unknown, resVec: unknown, vidx: unknown, out: unknown): unknown {
  if ((revacc === null)) {
    return out;
  } else {
    const el = head(revacc);
    if (pairp(el)) {
      const lbl = head(el);
      const dst = xaLookupLabel(lbl, tbl);
      const nxt = tail(el);
      const rel = xaChkI32Lbl(al_wrap((dst - nxt)), lbl);
      const pk = xaPkU32(rel);
      return xaStreamResolveParLoop(tail(revacc), tbl, resVec, vidx, cons(pk, out));
    } else if (vecp(el)) {
      return xaStreamResolveParLoop(tail(revacc), tbl, resVec, al_wrap((vidx + 1n)), cons([al_at(el, 0n), al_at(resVec, vidx)], out));
    } else {
      return xaStreamResolveParLoop(tail(revacc), tbl, resVec, vidx, cons(el, out));
    }
  }
}

/** Resolve code chunks into the existing forward data tail, parallelizing when at least four vectors exist. */
export function xaStreamResolveAll(revacc: unknown, tbl: unknown, out: unknown): unknown {
  const vc = xaStreamCollectVecTasks(revacc, tbl, 0n, null);
  const cnt = head(vc);
  if ((cnt >= 4n)) {
    const tasks = xaStreamTasksToVec(reverse(tail(vc)));
    const resVec = pmapVec(xaStreamResolveChunkTask, tasks);
    return xaStreamResolveParLoop(revacc, tbl, resVec, 0n, out);
  } else {
    return xaStreamResolveLoop(revacc, tbl, out);
  }
}

/** Reverse the streaming chunk accumulator while patching every deferred relocation and XAO chunk vector. */
export function xaStreamResolveLoop(revacc: unknown, tbl: unknown, out: unknown): unknown {
  if ((revacc === null)) {
    return out;
  } else {
    const el = head(revacc);
    if (pairp(el)) {
      return xaStreamResolveRef(el, tail(revacc), tbl, out);
    } else if (vecp(el)) {
      return xaStreamResolveLoop(tail(revacc), tbl, cons(xaStreamResolveChunk(el, tbl), out));
    } else {
      return xaStreamResolveLoop(tail(revacc), tbl, cons(el, out));
    }
  }
}

/**
 * Only standalone runtime buffers may move. Other zero runs can be string padding, parts of
 * initialized records, or members of a range traversed through start/end labels.
 */
export function xaRtBssBufferP(lbl: unknown): unknown {
  return (
    al_equal(lbl, "rt_actor_buckets") ||
    (
      al_equal(lbl, "rt_pool_l0_inline_job") ||
      (
        al_equal(lbl, "rt_pool_l1_inline_job") ||
        (
          al_equal(lbl, "rt_peer_buckets") ||
          (
            al_equal(lbl, "rt_conn_pend") ||
            (
              al_equal(lbl, "rt_hs_slots") ||
              (
                al_equal(lbl, "rt_unix_fd_tab") ||
                (
                  al_equal(lbl, "rt_shm_tab") ||
                  (
                    al_equal(lbl, "rt_proc_tab") ||
                    (
                      al_equal(lbl, "rt_mmap_tab") ||
                      (
                        al_equal(lbl, "rt_uring_tab") ||
                        (
                          al_equal(lbl, "rt_pal_futex_table") ||
                          (
                            al_equal(lbl, "rt_lib_init_errbuf") ||
                            (
                              al_equal(lbl, "rt_lib_pool_thr") ||
                              (al_equal(lbl, "rt_slab_pool") || al_equal(lbl, "xa_qs_cells"))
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

/** Recognize an optional alignment before the next object in either target's data IR. */
// local
function xaRtBssNextLabelP(forms: unknown, labelOp: unknown): unknown {
  const op = caar(forms);
  return (
    al_bool((forms === null)) ||
    (
      al_eq(op, labelOp) ||
      (
        (al_eq(op, 50n) || (al_eq(op, 51n) || (al_eq(op, sym("align8")) || al_eq(op, sym("align16"))))) &&
        al_eq(head(head(tail(forms))), labelOp)
      )
    )
  );
}

/**
 * Collect NOBITS offsets without encoding zero bytes. Only remove whole aligned-size runs,
 * so every remaining directive sees the same offset modulo the strongest data alignment (16).
 */
// local
function xaRtBssSplitLoop(forms: unknown, labelOp: unknown, zeroOp: unknown, acc: unknown, size: unknown, labels: unknown): unknown {
  if ((forms === null)) {
    return cons(reverse(acc), cons(size, reverse(labels)));
  } else {
    const f = head(forms);
    const rem = tail(forms);
    const z = head(rem);
    const n = ((al_eq(head(f), labelOp) && al_eq(head(z), zeroOp)) ? nth(1n, z) : 0n);
    if (((n > 0n) &&
      ((n & 15n) === 0n) &&
      al_truthy(xaRtBssBufferP(nth(1n, f))) &&
      (!(al_eq(caar(acc), labelOp))) &&
      al_truthy(xaRtBssNextLabelP(tail(rem), labelOp)))) {
      return xaRtBssSplitLoop(tail(rem), labelOp, zeroOp, acc, al_wrap((size + n)), cons(cons(nth(1n, f), size), labels));
    } else {
      return xaRtBssSplitLoop(rem, labelOp, zeroOp, cons(f, acc), size, labels);
    }
  }
}

/** Partition the runtime data IR before layout, returning (file-forms bss-size . bss-label-offsets). */
export function xaRtBssSplit(forms: unknown, labelOp: unknown, zeroOp: unknown): unknown {
  return xaRtBssSplitLoop(forms, labelOp, zeroOp, null, 0n, null);
}

/** Bind the relocated zero-buffer labels in a static address table or an object offset map. */
export function xaRtBssBindLabels(labels: unknown, base: unknown, tbl: unknown): unknown {
  if ((labels === null)) {
    return tbl;
  } else {
    const lblOff = head(labels);
    return xaRtBssBindLabels(tail(labels), base, xaLblPut(head(lblOff), al_wrap((base + tail(lblOff))), tbl));
  }
}

/**
 * Finalize a streaming assembler session with .data/.bss layout, ELF64 headers, and relocation patching; a non-nil
 * `note-desc` adds the AIR JIT capability PT_NOTE (the stream must then start at `xa-elf-air-jit-code-off`).
 */
export function xaStreamFinishElfOpts(sst: unknown, rtdata: unknown, udata: unknown, bsssize: unknown, noteDesc: unknown): unknown {
  return al_at(xaStreamFinishElfParts(sst, rtdata, udata, bsssize, noteDesc), 0n);
}

/**
 * `xa-stream-finish-elf-opts` that also returns the final layout, `#(elf labels code-end data-off data-size
 * data-memsize note-p)`: elf is the packed image and labels the final label -> address table, from which a `-g`
 * build (src/xa_dwarf.aln) describes the unchanged image.
 */
export function xaStreamFinishElfParts(sst: unknown, rtdata: unknown, udata: unknown, bsssize: unknown, noteDesc: unknown): unknown {
  const vbase = 4194304n;
  const codeend = head(sst);
  const tbl1 = nth(1n, sst);
  const codeacc = nth(2n, sst);
  const dataoff = xaPageAlign(codeend);
  const datavaddr = (vbase + dataoff);
  const rtSplit = xaRtBssSplit(rtdata, 0n, 49n);
  const uSplit = xaRtBssSplit(udata, 0n, 49n);
  const prd = xaPass1Data(head(rtSplit), 0n, datavaddr, tbl1);
  const rtnorm = head(prd);
  const rtdsz = head(tail(prd));
  const pud = xaPass1Data(head(uSplit), rtdsz, datavaddr, tail(tail(prd)));
  const unorm = head(pud);
  const datasz = head(tail(pud));
  const tbl2 = tail(tail(pud));
  const bssbase = al_wrap((datasz + xaAlign8Pad(datasz)));
  const bssend = al_wrap((bssbase + bsssize));
  const rtBssSize = head(tail(rtSplit));
  const rtBssBase = ((rtBssSize === 0n) ? bssend : al_wrap((bssend + xaAlign16Pad(bssend))));
  const uBssSize = head(tail(uSplit));
  const uBssBase = (() => {
    const e = al_wrap((rtBssBase + rtBssSize));
    if ((uBssSize === 0n)) {
      return e;
    } else {
      return al_wrap((e + xaAlign16Pad(e)));
    }
  })();
  const tbl3a = xaRtBssBindLabels(tail(tail(rtSplit)), al_wrap((datavaddr + rtBssBase)), xaLblPut("xa_bss_base", al_wrap((datavaddr + bssbase)), tbl2));
  const tbl3 = xaRtBssBindLabels(tail(tail(uSplit)), al_wrap((datavaddr + uBssBase)), tbl3a);
  const entry = xaLookupLabel("_start", tbl3);
  const dmemsz = al_wrap((uBssBase + uBssSize));
  const padlen = (dataoff - codeend);
  const r5a = xaPass2RawLoop(rtnorm, 0n, datavaddr, tbl3, null);
  const r5 = xaPass2RawLoop(unorm, rtdsz, datavaddr, tbl3, r5a);
  const datachunks = reverse(r5);
  const bodychunks = xaStreamResolveAll(codeacc, tbl3, xaPushZerosRaw(padlen, datachunks));
  const noteP = al_bool((!(noteDesc === null)));
  const h0 = xaPushElfEhdrPhnumRaw(entry, (al_truthy(noteP) ? 3n : 2n), null);
  const h1 = xaPushElfPhdrRaw(5n, 0n, vbase, codeend, codeend, h0);
  const h2 = xaPushElfPhdrRaw(6n, dataoff, datavaddr, datasz, dmemsz, h1);
  const h3 = xaPushZerosRaw(xaElfHdrPad((al_truthy(noteP) ? xaElfAirJitCodeOff() : xaElfCodeOff()), (al_truthy(noteP) ? 272n : 176n)), (al_truthy(noteP) ? xaPushAirJitNoteRaw(vbase, noteDesc, h2) : h2));
  const chunks = xaRevPrepend(h3, bodychunks);
  const totbytes = (dataoff + datasz);
  return [cons(totbytes, chunks), tbl3, codeend, dataoff, datasz, dmemsz, noteP];
}

/** Finalize a streaming W^X JIT session with page-aligned user data, relocation patching, and export addresses. */
export function xaStreamFinishJit(sst: unknown, udata: unknown, jitvbase: unknown): unknown {
  const codeend = head(sst);
  const tbl1 = nth(1n, sst);
  const codeacc = nth(2n, sst);
  const dnorm = xaNormInsts(udata);
  const dataoff = xaPageAlign(codeend);
  const datavaddr = (jitvbase + dataoff);
  const p1d = xaPass1Loop(dnorm, 0n, datavaddr, tbl1);
  const datasz = head(p1d);
  const tbl2 = tail(p1d);
  const initaddr = xaLookupLabel("xa_init_program", tbl2);
  const expaddr = xaLookupLabel("xa_exports_table", tbl2);
  const gsaddr = xaLookupLabel("xa_user_globals_start", tbl2);
  const geaddr = xaLookupLabel("xa_user_globals_end", tbl2);
  const padlen = (dataoff - codeend);
  const r2 = xaPushZerosRaw(padlen, codeacc);
  const r3 = xaPass2RawLoop(dnorm, 0n, datavaddr, tbl2, r2);
  const chunks = xaStreamResolveLoop(r3, tbl2, null);
  const totbytes = (dataoff + datasz);
  return [totbytes, dataoff, initaddr, expaddr, gsaddr, geaddr, chunks];
}

/** Decode cnt packed little-endian bytes from a fixnum chunk into lowercase hex text. */
export function xaPkHexLoop(val: bigint, cnt: bigint, acc: XaIrStrList): string {
  if ((cnt <= 0n)) {
    return xaJoinRev(acc);
  } else {
    const b = (val & 255n);
    const nxt = (val >> 8n);
    return xaPkHexLoop(nxt, al_wrap((cnt - 1n)), cons(xaHexByte(b), acc));
  }
}

/** Hex-render an XAO i64-vec chunk while splicing patched relocation words from rvec in index order. */
export function xaPvecChunkHexLoop(pvec: bigint[], plen: bigint, rvec: bigint[], rlen: bigint, pi: bigint, ri: bigint, acc: XaIrStrList): string {
  if ((pi >= plen)) {
    return xaJoinRev(acc);
  } else {
    const hasRel = (al_bool((ri < rlen)) && al_bool((pi === al_vec_ref(rvec, ri))));
    const v = (al_truthy(hasRel) ? al_vec_ref(rvec, al_wrap((ri + 1n))) : al_vec_ref(pvec, pi));
    const nri = (al_truthy(hasRel) ? al_wrap((ri + 2n)) : ri);
    const h = ((v < 0n) ? xaHexZerosLoop((0n - v), null) : xaPkHexLoop(v, (v >> 56n), null));
    return xaPvecChunkHexLoop(pvec, plen, rvec, rlen, al_wrap((pi + 1n)), nri, cons(h, acc));
  }
}

/** Convert any emitted chunk form (string, XAO patch vector, negative zero-run, or packed fixnum) to hex. */
export function xaChunkToHex(ch: unknown): string {
  if (stringp(ch)) {
    return xaHexAscii(ch);
  } else if (vecp(ch)) {
    const pvec = al_at(ch, 0n);
    const rvec = al_at(ch, 1n);
    return xaPvecChunkHexLoop(pvec, al_len(pvec), rvec, al_len(rvec), 0n, 0n, null);
  } else if ((ch < 0n)) {
    return xaHexZerosLoop((0n - ch), null);
  } else {
    const cnt = (ch >> 56n);
    return xaPkHexLoop(ch, cnt, null);
  }
}

/** Tail-recursively convert an entire packed ELF chunk list into one hex string. */
export function xaChunksToHexLoop(xs: readonly unknown[], acc: XaIrStrList): string {
  if ((xs === null)) {
    return xaJoinRev(acc);
  } else {
    return xaChunksToHexLoop(tail(xs), cons(xaChunkToHex(head(xs)), acc));
  }
}

/**
 * Tail-recursively convert packed ELF chunks into hex strings, joining into one string when total hex length fits
 * within the 64 MiB string limit, else returning the forward list of hex chunk strings for streaming `--out-elf-hex`.
 */
export function xaChunksToHexSafeLoop(xs: readonly unknown[], tot: bigint, acc: XaIrStrList): unknown {
  if ((xs === null)) {
    if ((tot <= 67108864n)) {
      return xaJoinRev(acc);
    } else {
      return reverse(acc);
    }
  } else {
    const h = xaChunkToHex(head(xs));
    return xaChunksToHexSafeLoop(tail(xs), (tot + al_len(h)), cons(h, acc));
  }
}

/** Convert packed ELF chunks to one hex string (<= 32 MiB ELF) or a list of hex chunk strings (> 32 MiB ELF). */
export function xaChunksToHexSafe(xs: readonly unknown[]): unknown {
  return xaChunksToHexSafeLoop(xs, 0n, null);
}

/** Unpack cnt little-endian bytes from a packed fixnum chunk onto reversed byte list acc. */
export function xaObjUnpackPk(val: unknown, cnt: unknown, acc: unknown): unknown {
  if ((cnt <= 0n)) {
    return acc;
  } else {
    return xaObjUnpackPk((val >> 8n), al_wrap((cnt - 1n)), cons((val & 255n), acc));
  }
}

/** Push raw bytes of string s[i..lim) onto reversed byte list acc. */
export function xaObjUnpackStr(s: unknown, i: unknown, lim: unknown, acc: unknown): unknown {
  if ((i >= lim)) {
    return acc;
  } else {
    return xaObjUnpackStr(s, al_wrap((i + 1n)), lim, cons(al_at(s, i), acc));
  }
}

/** Convert a forward-ordered list of packed IR byte chunks into a forward byte list (0..255). */
export function xaObjUnpackChunksLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ch = head(xs);
    return xaObjUnpackChunksLoop(tail(xs), (stringp(ch) ? xaObjUnpackStr(ch, 0n, al_len(ch), acc) : ((ch < 0n) ? xaGcdZeros((0n - ch), acc) : xaObjUnpackPk(ch, (ch >> 56n), acc))));
  }
}

/** Grow zero padding geometrically so a large .zero form never allocates one cell per byte. */
// local
function xaObjZeroStrLoop(n: unknown, zeros: unknown): unknown {
  const sz = al_len(zeros);
  const left = al_wrap((n - sz));
  if ((left === 0n)) {
    return zeros;
  } else if ((left < 0n)) {
    return al_sub(zeros, 0n, n);
  } else if ((left < sz)) {
    return (zeros + al_sub(zeros, 0n, left));
  } else {
    return xaObjZeroStrLoop(n, (zeros + zeros));
  }
}

/** Decode one raw-encoder chunk without exploding its packed bytes into individual cells. */
// local
function xaObjChunkStr(ch: unknown): unknown {
  if (stringp(ch)) {
    return ch;
  } else if ((ch < 0n)) {
    return xaObjZeroStrLoop(al_wrap((0n - ch)), bytesU64(0n));
  } else {
    const n = (ch >> 56n);
    switch (n) {
      case 1n:
      {
        return bytesByte((ch & 255n));
      }
      case 4n:
      {
        return bytesU32((ch & 4294967295n));
      }
      default:
      {
        return al_sub(bytesU64(ch), 0n, n);
      }
    }
  }
}

/** Read newest chunks first: prepending reverses each block and orders the finished blocks without another list copy. */
// local
function xaObjChunksStrLoop(xs: unknown, blk: unknown, nblk: unknown, done: unknown): unknown {
  if ((xs === null)) {
    return bytesConcat(((blk === null) ? done : cons(bytesConcat(blk), done)));
  } else if ((nblk >= 1024n)) {
    return xaObjChunksStrLoop(xs, null, 0n, cons(bytesConcat(blk), done));
  } else {
    return xaObjChunksStrLoop(tail(xs), cons(xaObjChunkStr(head(xs)), blk), al_wrap((nblk + 1n)), done);
  }
}

/** Make a flat binary section from the encoders' reversed packed chunks using Stage-0 byte primitives. */
export function xaObjChunksStr(xs: unknown): unknown {
  return xaObjChunksStrLoop(xs, null, 0n, null);
}

/** Return true when label string starts with '.' (compiler-internal basic-block label). */
export function xaObjDotLblP(s: unknown): unknown {
  return (
    stringp(s)
      ? (
        (al_len(s) > 0n)
          ? ((al_at(s, 0n) === 46n) ? true : ((al_len(s) >= 5n) ? stringEqAt(s, 0n, "xdbg_") : null))
          : null
      )
      : null
  );
}

/**
 * Pass 1 for relocatable .text/.data: compute section size, label map (name -> off), and ordered (name . off) list;
 * a label defined twice is a hard error (it would silently alias two symbols, e.g. an export and a trampoline).
 */
export function xaObjX64Pass1(insts: unknown, pos: unknown, lmap: unknown, revOrd: unknown): unknown {
  if ((insts === null)) {
    return [pos, lmap, reverse(revOrd)];
  } else {
    const ins = head(insts);
    const op = head(ins);
    if ((op === 0n)) {
      const lbl = nth(1n, ins);
      if (lmap.has(lbl)) {
        throw new Error(("xa-emit-x64-obj-bundle: duplicate label definition: " + al_str(lbl)));
      } else {
        return xaObjX64Pass1(tail(insts), pos, mapPut(lmap, lbl, pos), cons(cons(lbl, pos), revOrd));
      }
    } else {
      return xaObjX64Pass1(tail(insts), al_wrap((pos + xaInstSize(ins, pos))), lmap, revOrd);
    }
  }
}

/** Find the next non-dot label offset in ordered (name . off) pairs, or sec-end if none. */
export function xaObjX64NextNondotOff(ord: unknown, secEnd: unknown): unknown {
  if ((ord === null)) {
    return secEnd;
  } else if (((!stringp(head(head(ord)))) || al_truthy(xaObjDotLblP(head(head(ord)))))) {
    return xaObjX64NextNondotOff(tail(ord), secEnd);
  } else {
    return tail(head(ord));
  }
}

/** Convert ordered (name . off) pairs into local symbol definitions with accurate function/object st_size. */
export function xaObjX64MkSecSyms(ord: unknown, sec: unknown, secEnd: unknown, kind: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return reverse(acc);
  } else {
    const cur = head(ord);
    const nm = head(cur);
    const off = tail(cur);
    if ((!stringp(nm))) {
      return xaObjX64MkSecSyms(tail(ord), sec, secEnd, kind, acc);
    } else {
      const sz = (al_truthy(xaObjDotLblP(nm)) ? 0n : (al_eq(kind, sym("func")) ? al_wrap((xaObjX64NextNondotOff(tail(ord), secEnd) - off)) : (pairp(tail(ord)) ? al_wrap((tail(head(tail(ord))) - off)) : al_wrap((secEnd - off)))));
      return xaObjX64MkSecSyms(tail(ord), sec, secEnd, kind, cons([nm, sec, off, ((sz < 0n) ? 0n : sz), kind], acc));
    }
  }
}

/** Look up which section symbol (text, data, bss, or ext) owns lbl, failing closed if undefined. */
export function xaObjX64ClassifyLbl(lbl: unknown, textM: unknown, dataM: unknown, bssM: unknown, extM: unknown): unknown {
  if (textM.has(lbl)) {
    return sym("text");
  } else if (dataM.has(lbl)) {
    return sym("data");
  } else if (bssM.has(lbl)) {
    return sym("bss");
  } else if (extM.has(lbl)) {
    return sym("ext");
  } else {
    throw new Error(("xa-emit-x64-obj-bundle: undefined symbol reference: " + lbl));
  }
}

/** Encode a relocatable `movdqu-xrip` (op 180) and its PC32 relocation, returning `(bytes-acc . rels-acc)`. */
// local
function xaObjX64EncMovdquXrip(ins: unknown, pos: unknown, sz: unknown, textM: unknown, dataM: unknown, bssM: unknown, extM: unknown, bytesAcc: unknown, relsAcc: unknown): unknown {
  const x = xaChkReg16(nth(1n, ins), "movdqu-xrip");
  const lbl = nth(2n, ins);
  const hi = xaRegHi(x);
  const mrm = xaModrm(0n, xaRegLo(x), 5n);
  const skind = xaObjX64ClassifyLbl(lbl, textM, dataM, bssM, extM);
  const localP = (al_eq(skind, sym("text")) && al_bool((!stringp(lbl))));
  const disp = (al_truthy(localP) ? al_wrap(((textM.get(lbl) ?? null) - al_wrap((pos + sz)))) : 0n);
  const pfx = ((hi === 1n) ? xaPk5(243n, 68n, 15n, 111n, mrm) : xaPk4(243n, 15n, 111n, mrm));
  const nb = cons(xaPkU32(disp), cons(pfx, bytesAcc));
  const nr = (
    al_truthy(localP)
      ? relsAcc
      : cons(
        [al_wrap((pos + ((hi === 1n) ? 5n : 4n))), sym("x64-pc32"), skind, lbl, 0n, al_wrap((pos + sz))],
        relsAcc
      )
  );
  return cons(nb, nr);
}

/**
 * Pass 2 for relocatable .text: resolve intra-.text branches and RIP refs to gensym labels directly, record cross-section
 * RIP and external PLT32 relocs.
 */
export function xaObjX64Pass2Code(insts: unknown, pos: unknown, textM: unknown, dataM: unknown, bssM: unknown, extM: unknown, bytesAcc: unknown, relsAcc: unknown): unknown {
  if ((insts === null)) {
    return cons(bytesAcc, reverse(relsAcc));
  } else {
    const ins = head(insts);
    const op = head(ins);
    const sz = xaInstSize(ins, pos);
    switch (op) {
      case 0n:
      {
        return xaObjX64Pass2Code(tail(insts), pos, textM, dataM, bssM, extM, bytesAcc, relsAcc);
      }
      case 7n:
      case 9n:
      {
        const lbl = nth(1n, ins);
        if (textM.has(lbl)) {
          return xaObjX64Pass2Code(tail(insts), al_wrap((pos + sz)), textM, dataM, bssM, extM, xaEncRel5Dst(((op === 9n) ? 232n : 233n), lbl, (textM.get(lbl) ?? null), pos, bytesAcc), relsAcc);
        } else if (extM.has(lbl)) {
          return xaObjX64Pass2Code(tail(insts), al_wrap((pos + sz)), textM, dataM, bssM, extM, cons(xaPk1U32(((op === 9n) ? 232n : 233n), 0n), bytesAcc), cons([al_wrap((pos + 1n)), sym("x64-plt32"), sym("ext"), lbl, 0n, al_wrap((pos + 5n))], relsAcc));
        } else {
          throw new Error(("xa-emit-x64-obj-bundle: undefined call/jmp target: " + lbl));
        }
      }
      case 5n:
      case 6n:
      case 8n:
      {
        const lbl = ((op === 8n) ? nth(1n, ins) : nth(2n, ins));
        const dst = (textM.get(lbl) ?? null);
        if ((dst === null)) {
          throw new Error(("xa-emit-x64-obj-bundle: undefined intra-text branch target: " + lbl));
        } else {
          const nb = (() => {
            switch (op) {
              case 5n:
              {
                return xaEncJccDst(nth(1n, ins), lbl, dst, pos, bytesAcc);
              }
              case 6n:
              {
                return xaEncJccsRaw(nth(1n, ins), lbl, pos, textM, bytesAcc);
              }
              default:
              {
                return xaEncJmpsRawTo(lbl, pos, textM, bytesAcc);
              }
            }
          })();
          return xaObjX64Pass2Code(tail(insts), al_wrap((pos + sz)), textM, dataM, bssM, extM, nb, relsAcc);
        }
      }
      case 15n:
      case 16n:
      case 17n:
      {
        const lbl = ((op === 17n) ? nth(1n, ins) : nth(2n, ins));
        const r = ((op === 17n) ? nth(2n, ins) : nth(1n, ins));
        const opc = (() => {
          switch (op) {
            case 15n:
            {
              return 141n;
            }
            case 16n:
            {
              return 139n;
            }
            default:
            {
              return 137n;
            }
          }
        })();
        const skind = xaObjX64ClassifyLbl(lbl, textM, dataM, bssM, extM);
        const localP = (al_eq(skind, sym("text")) && al_bool((!stringp(lbl))));
        const disp = (al_truthy(localP) ? al_wrap(((textM.get(lbl) ?? null) - al_wrap((pos + 7n)))) : 0n);
        const nb = cons(xaPk3U32(xaRexW1(xaRegHi(r), 0n), opc, xaModrm(0n, xaRegLo(r), 5n), disp), bytesAcc);
        const nr = (
          al_truthy(localP)
            ? relsAcc
            : cons([al_wrap((pos + 3n)), sym("x64-pc32"), skind, lbl, 0n, al_wrap((pos + 7n))], relsAcc)
        );
        return xaObjX64Pass2Code(tail(insts), al_wrap((pos + sz)), textM, dataM, bssM, extM, nb, nr);
      }
      case 180n:
      {
        const res = xaObjX64EncMovdquXrip(ins, pos, sz, textM, dataM, bssM, extM, bytesAcc, relsAcc);
        return xaObjX64Pass2Code(tail(insts), al_wrap((pos + sz)), textM, dataM, bssM, extM, head(res), tail(res));
      }
      case 47n:
      {
        throw new Error(("xa-emit-x64-obj-bundle: quad-label (op 47) is not permitted in .text: " + al_str(nth(1n, ins))));
      }
      default:
      {
        return xaObjX64Pass2Code(tail(insts), al_wrap((pos + sz)), textM, dataM, bssM, extM, xaEncInstRaw(ins, pos, textM, bytesAcc), relsAcc);
      }
    }
  }
}

/** Pass 2 for relocatable .data: emit raw data bytes and record 64-bit relocations for quad-label entries. */
export function xaObjX64Pass2Data(insts: unknown, pos: unknown, textM: unknown, dataM: unknown, bssM: unknown, extM: unknown, bytesAcc: unknown, relsAcc: unknown): unknown {
  if ((insts === null)) {
    return cons(bytesAcc, reverse(relsAcc));
  } else {
    const ins = head(insts);
    const op = head(ins);
    const sz = xaInstSize(ins, pos);
    switch (op) {
      case 0n:
      {
        return xaObjX64Pass2Data(tail(insts), pos, textM, dataM, bssM, extM, bytesAcc, relsAcc);
      }
      case 46n:
      {
        return xaObjX64Pass2Data(tail(insts), al_wrap((pos + 8n)), textM, dataM, bssM, extM, xaPushDataU64Raw(nth(1n, ins), bytesAcc), relsAcc);
      }
      case 47n:
      {
        const lbl = nth(1n, ins);
        const skind = xaObjX64ClassifyLbl(lbl, textM, dataM, bssM, extM);
        return xaObjX64Pass2Data(tail(insts), al_wrap((pos + 8n)), textM, dataM, bssM, extM, xaPushZerosRaw(8n, bytesAcc), cons([pos, skind, lbl, 0n], relsAcc));
      }
      case 48n:
      {
        const s = nth(1n, ins);
        return xaObjX64Pass2Data(tail(insts), al_wrap((pos + al_len(s))), textM, dataM, bssM, extM, xaPushAsciiRaw(s, bytesAcc), relsAcc);
      }
      case 49n:
      {
        const n = nth(1n, ins);
        return xaObjX64Pass2Data(tail(insts), al_wrap((pos + n)), textM, dataM, bssM, extM, xaPushZerosRaw(n, bytesAcc), relsAcc);
      }
      case 50n:
      {
        const pad = xaAlign8Pad(pos);
        return xaObjX64Pass2Data(tail(insts), al_wrap((pos + pad)), textM, dataM, bssM, extM, xaPushZerosRaw(pad, bytesAcc), relsAcc);
      }
      case 51n:
      {
        const pad = xaAlign16Pad(pos);
        return xaObjX64Pass2Data(tail(insts), al_wrap((pos + pad)), textM, dataM, bssM, extM, xaPushZerosRaw(pad, bytesAcc), relsAcc);
      }
      default:
      {
        throw new Error(("xa-emit-x64-obj-bundle: unsupported .data opcode: " + al_str(op)));
      }
    }
  }
}

/** Build a lookup map from a list of string keys to t. */
export function xaObjX64StrSet(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    return xaObjX64StrSet(tail(xs), mapPut(m, head(xs), true));
  }
}

/** Build a lookup map from an alist of (name . off) pairs and produce corresponding .bss local symbol records. */
export function xaObjX64IndexBss(pairs: unknown, m: unknown, syms: unknown): unknown {
  if ((pairs === null)) {
    return cons(m, reverse(syms));
  } else {
    const p = head(pairs);
    const nm = head(p);
    const off = tail(p);
    return xaObjX64IndexBss(tail(pairs), mapPut(m, nm, off), cons([nm, sym("bss"), off, 0n, sym("obj")], syms));
  }
}

/** Build a name -> sym-record lookup map from local symbol definitions. */
export function xaObjX64SymMap(syms: unknown, m: unknown): unknown {
  if ((syms === null)) {
    return m;
  } else {
    return xaObjX64SymMap(tail(syms), mapPut(m, nth(0n, head(syms)), head(syms)));
  }
}

/** Resolve global-defs entries (either symbol name strings or prebuilt 5-tuple records) against local-defs. */
export function xaObjX64ResolveGlobals(gdefs: unknown, symM: unknown, acc: unknown): unknown {
  if ((gdefs === null)) {
    return reverse(acc);
  } else {
    const g = head(gdefs);
    if (pairp(g)) {
      return xaObjX64ResolveGlobals(tail(gdefs), symM, cons(g, acc));
    } else {
      const hit = (symM.get(g) ?? null);
      if ((hit === null)) {
        throw new Error(("xa-emit-x64-obj-bundle: exported global symbol not defined: " + al_str(g)));
      } else {
        return xaObjX64ResolveGlobals(tail(gdefs), symM, cons(hit, acc));
      }
    }
  }
}

/** Look up an optional key in opts alist, returning default when absent. */
export function xaObjX64OptGet(opts: unknown, key: unknown, defval: unknown): unknown {
  if ((opts === null)) {
    return defval;
  } else if ((pairp(head(opts)) && al_equal(head(head(opts)), key))) {
    return tail(head(opts));
  } else {
    return xaObjX64OptGet(tail(opts), key, defval);
  }
}

/** Attach optional human-readable display names (6th tuple element) to local symbol definitions for .symtab profiling. */
export function xaObjX64ApplySymNames(syms: unknown, nameM: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return reverse(acc);
  } else {
    const s = head(syms);
    const hit = ((nameM === null) ? null : (nameM.get(nth(0n, s)) ?? null));
    return xaObjX64ApplySymNames(tail(syms), nameM, cons((stringp(hit) ? [nth(0n, s), nth(1n, s), nth(2n, s), nth(3n, s), nth(4n, s), hit] : s), acc));
  }
}

/** Keep raw list output for direct assembler callers without a target request; the CLI uses flat payloads. */
// local
function xaObjX64SectionPayload(chunks: unknown, flatP: unknown): unknown {
  if (al_truthy(flatP)) {
    return xaObjChunksStr(chunks);
  } else {
    return xaObjUnpackChunksLoop(reverse(chunks), null);
  }
}

/**
 * Fails closed unless pass 2 emitted exactly the `sz` bytes pass 1 sized for a section (`what`): every label,
 * relocation and symbol size was placed from the pass-1 sizes, so an opcode the two passes read differently (the
 * old Win64 probe pseudo-op 180 sized as a 9-byte movdqu-xrip) would otherwise shift them silently.
 */
// local
function xaObjX64ChkSecSize(bytes: unknown, sz: unknown, what: unknown): unknown {
  if ((al_len(bytes) === sz)) {
    return bytes;
  } else {
    throw new Error(("xa-emit-x64-obj-bundle: pass 2 emitted " + (al_str(al_len(bytes)) + (" " + (what + (" bytes but pass 1 sized " + al_str(sz)))))));
  }
}

/** Assemble x86-64 code/data IR, selecting the payload representation after encoding the packed chunks. */
// local
function xaEmitX64ObjBundleFormat(codeInsts: unknown, dataInsts: unknown, bssSize: unknown, globalDefs: unknown, extSyms: unknown, opts: unknown, flatP: unknown): unknown {
  const ncode0 = xaNormInsts(codeInsts);
  const ncode = (al_truthy(flatP) ? nth(2n, xaRelaxCodeChunk(ncode0, 0n, 0n, null)) : ncode0);
  const ndata = xaNormInsts(dataInsts);
  const cp1 = xaObjX64Pass1(ncode, 0n, new Map(), null);
  const textSz = nth(0n, cp1);
  const textM = nth(1n, cp1);
  const textOrd = nth(2n, cp1);
  const dp1 = xaObjX64Pass1(ndata, 0n, new Map(), null);
  const dataSz = nth(0n, dp1);
  const dataM = nth(1n, dp1);
  const dataOrd = nth(2n, dp1);
  const bssPairs0 = xaObjX64OptGet(opts, sym("bss-labels"), null);
  const bssPairs = (
    (assoc("xa_bss_base", bssPairs0) === null)
      ? cons(cons("xa_bss_base", 0n), bssPairs0)
      : bssPairs0
  );
  const bssR = xaObjX64IndexBss(bssPairs, new Map(), null);
  const rtBssLabels = xaObjX64OptGet(opts, sym("rt-bss-labels"), null);
  const bssM = xaRtBssBindLabels(rtBssLabels, 0n, head(bssR));
  const bssSyms = xaAppendFast(tail(bssR), xaObjX64MkSecSyms(rtBssLabels, sym("bss"), bssSize, sym("obj"), null));
  const extM = xaObjX64StrSet(extSyms, new Map());
  const symNames = xaObjX64OptGet(opts, sym("sym-names"), null);
  const textSyms0 = xaObjX64MkSecSyms(textOrd, sym("text"), textSz, sym("func"), null);
  const textSyms = ((symNames === null) ? textSyms0 : xaObjX64ApplySymNames(textSyms0, symNames, null));
  const dataSyms = xaObjX64MkSecSyms(dataOrd, sym("data"), dataSz, sym("obj"), null);
  const localDefs = append(textSyms, append(dataSyms, bssSyms));
  const symM = xaObjX64SymMap(localDefs, new Map());
  const gdefsResolved = xaObjX64ResolveGlobals(globalDefs, symM, null);
  const cp2 = xaObjX64Pass2Code(ncode, 0n, textM, dataM, bssM, extM, null, null);
  const textBytes = xaObjX64ChkSecSize(xaObjX64SectionPayload(head(cp2), flatP), textSz, ".text");
  const dp2 = xaObjX64Pass2Data(ndata, 0n, textM, dataM, bssM, extM, null, null);
  const dataBytes = xaObjX64ChkSecSize(xaObjX64SectionPayload(head(dp2), flatP), dataSz, ".data");
  const tmap = xaObjMapNumTrelocs(tail(cp2), textM, dataM, new Map(), null, null);
  const dmap = xaObjMapNumDrelocs(tail(dp2), textM, dataM, nth(2n, tmap), nth(1n, tmap), null);
  const trelocs = nth(0n, tmap);
  const drelocs = nth(0n, dmap);
  const localDefsAll = xaAppendFast(localDefs, reverse(nth(1n, dmap)));
  const libP = xaObjX64OptGet(opts, sym("lib-p"), null);
  const libPfx = xaObjX64OptGet(opts, sym("lib-pfx"), "");
  return [
    "x86-64",
    "linux",
    "elf64",
    libP,
    libPfx,
    0n,
    0n,
    textBytes,
    dataBytes,
    bssSize,
    trelocs,
    drelocs,
    localDefsAll,
    gdefsResolved,
    extSyms
  ];
}

/** Preserve the byte-list bundle interface for direct, unoptioned assembler callers. */
export function xaEmitX64ObjBundle(codeInsts: unknown, dataInsts: unknown, bssSize: unknown, globalDefs: unknown, extSyms: unknown, opts: unknown): unknown {
  return xaEmitX64ObjBundleFormat(codeInsts, dataInsts, bssSize, globalDefs, extSyms, opts, null);
}

/** Encode 7-byte r15-pinned TC load/store (REX.W|B opc ModRM(10,r,7) disp32). */
export function xaEncR15opRaw(opc: unknown, r: unknown, off: unknown, acc: unknown): unknown {
  const rex = xaRex(1n, xaRegHi(r), 0n, 1n);
  const mrm = xaModrm(2n, xaRegLo(r), 7n);
  const d32 = xaChkI32(off, "tc-r15-offset");
  return cons(xaPk3U32(rex, opc, mrm, d32), acc);
}

/** Encode 11-byte r15-pinned TC 64-bit immediate store (0x49 0xC7 0x87 off32 imm32). */
export function xaEncMovR15i64Raw(off: unknown, imm: unknown, acc: unknown): unknown {
  const o32 = xaChkI32(off, "tc-r15-imm-off");
  const i32 = xaChkI32(imm, "tc-r15-imm-val");
  const __th_1 = acc;
  const __th_2 = cons(xaPk3U32(73n, 199n, 135n, o32), __th_1);
  return cons(xaPkU32(i32), __th_2);
}

/**
 * Return exact encoded byte length of an IR instruction, honoring tc-r15 sizing for ops 70/71/150; the Win64 probe
 * pseudo-op 182 is always the 8-byte `test [rsp-disp32], rsp`, so pass 1 matches pass 2 whatever the tc-r15 setting.
 */
export function xaInstSizeOpts(ins: unknown, pos: unknown, tcR15P: unknown): unknown {
  const op = head(ins);
  if ((op === 182n)) {
    return 8n;
  } else if ((al_truthy(tcR15P) && ((op === 70n) || (op === 71n)))) {
    return 7n;
  } else if ((al_truthy(tcR15P) && (op === 150n))) {
    return 11n;
  } else {
    return xaInstSize(ins, pos);
  }
}

/** Encode one x86-64 IR instruction honoring tc-r15 TC lowering and fail-closed target checks. */
export function xaEncInstRawOpts(ins: unknown, vaddr: unknown, lbls: unknown, acc: unknown, tcR15P: unknown, win64P: unknown): unknown {
  const op = head(ins);
  if ((al_truthy(win64P) && (op === 53n))) {
    throw new Error("xa-enc-inst-raw-opts: raw syscall instruction (op 53) is forbidden on Windows x64");
  } else if ((al_truthy(tcR15P) && ((op === 177n) || (op === 178n)))) {
    throw new Error("xa-enc-inst-raw-opts: rdgsbase/wrgsbase (ops 177/178) are forbidden in tc-r15 mode");
  } else if ((al_truthy(tcR15P) && (op === 70n))) {
    return xaEncR15opRaw(139n, nth(1n, ins), nth(2n, ins), acc);
  } else if ((al_truthy(tcR15P) && (op === 71n))) {
    return xaEncR15opRaw(137n, nth(2n, ins), nth(1n, ins), acc);
  } else if ((al_truthy(tcR15P) && (op === 150n))) {
    return xaEncMovR15i64Raw(nth(1n, ins), nth(2n, ins), acc);
  } else if ((al_truthy(win64P) && (op === 182n))) {
    return cons(xaPkU32(xaChkI32(nth(1n, ins), "win64-probe")), cons(xaPk4(72n, 133n, 164n, 36n), acc));
  } else {
    return xaEncInstRaw(ins, vaddr, lbls, acc);
  }
}

/** Pass 1 for relocatable .text/.data with optional tc-r15 instruction sizing (duplicate labels are a hard error). */
export function xaObjX64Pass1Opts(insts: unknown, pos: unknown, lmap: unknown, revOrd: unknown, tcR15P: unknown): unknown {
  if ((insts === null)) {
    return [pos, lmap, reverse(revOrd)];
  } else {
    const ins = head(insts);
    const op = head(ins);
    if ((op === 0n)) {
      const lbl = nth(1n, ins);
      if (lmap.has(lbl)) {
        throw new Error(("xa-emit-x64-obj-bundle-opts: duplicate label definition: " + al_str(lbl)));
      } else {
        return xaObjX64Pass1Opts(tail(insts), pos, mapPut(lmap, lbl, pos), cons(cons(lbl, pos), revOrd), tcR15P);
      }
    } else {
      return xaObjX64Pass1Opts(tail(insts), al_wrap((pos + xaInstSizeOpts(ins, pos, tcR15P))), lmap, revOrd, tcR15P);
    }
  }
}

/**
 * Pass 2 for relocatable .text honoring tc-r15 encoding, Win64 page probes and fail-closed checks (RIP refs to gensym labels
 * are resolved in place).
 */
export function xaObjX64Pass2CodeOpts(insts: unknown, pos: unknown, textM: unknown, dataM: unknown, bssM: unknown, extM: unknown, bytesAcc: unknown, relsAcc: unknown, tcR15P: unknown, win64P: unknown): unknown {
  if ((insts === null)) {
    return cons(bytesAcc, reverse(relsAcc));
  } else {
    const ins = head(insts);
    const op = head(ins);
    const sz = xaInstSizeOpts(ins, pos, tcR15P);
    switch (op) {
      case 0n:
      {
        return xaObjX64Pass2CodeOpts(tail(insts), pos, textM, dataM, bssM, extM, bytesAcc, relsAcc, tcR15P, win64P);
      }
      case 7n:
      case 9n:
      {
        const lbl = nth(1n, ins);
        if (textM.has(lbl)) {
          return xaObjX64Pass2CodeOpts(tail(insts), al_wrap((pos + sz)), textM, dataM, bssM, extM, xaEncRel5Dst(((op === 9n) ? 232n : 233n), lbl, (textM.get(lbl) ?? null), pos, bytesAcc), relsAcc, tcR15P, win64P);
        } else if (extM.has(lbl)) {
          return xaObjX64Pass2CodeOpts(tail(insts), al_wrap((pos + sz)), textM, dataM, bssM, extM, cons(xaPk1U32(((op === 9n) ? 232n : 233n), 0n), bytesAcc), cons([al_wrap((pos + 1n)), sym("x64-plt32"), sym("ext"), lbl, 0n, al_wrap((pos + 5n))], relsAcc), tcR15P, win64P);
        } else {
          throw new Error(("xa-emit-x64-obj-bundle-opts: undefined call/jmp target: " + lbl));
        }
      }
      case 5n:
      case 6n:
      case 8n:
      {
        const lbl = ((op === 8n) ? nth(1n, ins) : nth(2n, ins));
        const dst = (textM.get(lbl) ?? null);
        if ((dst === null)) {
          throw new Error(("xa-emit-x64-obj-bundle-opts: undefined intra-text branch target: " + lbl));
        } else {
          const nb = (() => {
            switch (op) {
              case 5n:
              {
                return xaEncJccDst(nth(1n, ins), lbl, dst, pos, bytesAcc);
              }
              case 6n:
              {
                return xaEncJccsRaw(nth(1n, ins), lbl, pos, textM, bytesAcc);
              }
              default:
              {
                return xaEncJmpsRawTo(lbl, pos, textM, bytesAcc);
              }
            }
          })();
          return xaObjX64Pass2CodeOpts(tail(insts), al_wrap((pos + sz)), textM, dataM, bssM, extM, nb, relsAcc, tcR15P, win64P);
        }
      }
      case 15n:
      case 16n:
      case 17n:
      {
        const lbl = ((op === 17n) ? nth(1n, ins) : nth(2n, ins));
        const r = ((op === 17n) ? nth(2n, ins) : nth(1n, ins));
        const opc = (() => {
          switch (op) {
            case 15n:
            {
              return 141n;
            }
            case 16n:
            {
              return 139n;
            }
            default:
            {
              return 137n;
            }
          }
        })();
        const skind = xaObjX64ClassifyLbl(lbl, textM, dataM, bssM, extM);
        const localP = (al_eq(skind, sym("text")) && al_bool((!stringp(lbl))));
        const disp = (al_truthy(localP) ? al_wrap(((textM.get(lbl) ?? null) - al_wrap((pos + 7n)))) : 0n);
        const nb = cons(xaPk3U32(xaRexW1(xaRegHi(r), 0n), opc, xaModrm(0n, xaRegLo(r), 5n), disp), bytesAcc);
        const nr = (
          al_truthy(localP)
            ? relsAcc
            : cons([al_wrap((pos + 3n)), sym("x64-pc32"), skind, lbl, 0n, al_wrap((pos + 7n))], relsAcc)
        );
        return xaObjX64Pass2CodeOpts(tail(insts), al_wrap((pos + sz)), textM, dataM, bssM, extM, nb, nr, tcR15P, win64P);
      }
      case 180n:
      {
        const res = xaObjX64EncMovdquXrip(ins, pos, sz, textM, dataM, bssM, extM, bytesAcc, relsAcc);
        return xaObjX64Pass2CodeOpts(tail(insts), al_wrap((pos + sz)), textM, dataM, bssM, extM, head(res), tail(res), tcR15P, win64P);
      }
      case 47n:
      {
        throw new Error(("xa-emit-x64-obj-bundle-opts: quad-label (op 47) is not permitted in .text: " + al_str(nth(1n, ins))));
      }
      default:
      {
        return xaObjX64Pass2CodeOpts(tail(insts), al_wrap((pos + sz)), textM, dataM, bssM, extM, xaEncInstRawOpts(ins, pos, textM, bytesAcc, tcR15P, win64P), relsAcc, tcR15P, win64P);
      }
    }
  }
}

/** Return true when x86-64 GPR number r is nonvolatile under the Windows x64 ABI (rbx,rbp,rsi,rdi,r12..r15). */
export function xaObjX64Win64NonvolP(r: unknown): unknown {
  return (
    al_bool((r === 3n)) ||
    (
      al_bool((r === 5n)) ||
      (
        al_bool((r === 6n)) ||
        (
          al_bool((r === 7n)) ||
          (
            al_bool((r === 12n)) ||
            (al_bool((r === 13n)) || (al_bool((r === 14n)) || al_bool((r === 15n))))
          )
        )
      )
    )
  );
}

/**
 * Return true when an IR instruction outside a frame (before the prologue) leaves rsp and rbp untouched: GPR-destination
 * ops must not target rsp/rbp, pop is rejected; stores, compares, branches, calls and SSE ops never write them.
 */
export function xaObjX64UnwPreOkP(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 19n:
    {
      return null;
    }
    case 1n:
    case 2n:
    case 4n:
    case 11n:
    case 12n:
    case 14n:
    case 15n:
    case 16n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 29n:
    case 30n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 38n:
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 245n:
    case 246n:
    case 247n:
    case 52n:
    case 56n:
    case 57n:
    case 58n:
    case 61n:
    case 62n:
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 238n:
    case 67n:
    case 69n:
    case 70n:
    case 77n:
    case 78n:
    case 189n:
    case 80n:
    case 84n:
    case 93n:
    case 120n:
    case 132n:
    case 135n:
    case 137n:
    case 138n:
    case 207n:
    case 139n:
    case 141n:
    case 143n:
    case 145n:
    case 148n:
    case 163n:
    case 183n:
    case 260n:
    case 261n:
    case 266n:
    case 271n:
    case 272n:
    {
      const d = nth(1n, ins);
      return al_bool((!(al_equal(d, 4n) || al_equal(d, 5n))));
    }
    case 76n:
    {
      const d = nth(2n, ins);
      return al_bool((!(al_equal(d, 4n) || al_equal(d, 5n))));
    }
    default:
    {
      return true;
    }
  }
}

/**
 * Close a push-rbp / mov-rbp-rsp prologue followed by nk pushes: pad with a virtual 8-byte alloc when nk is odd so
 * rbp == described rsp + 16*F, then append SET_FPREG(rbp, F) so later rsp moves in the body never affect unwinding.
 * With more than 30 pushes F would overflow the 4-bit FrameOffset (240 bytes), so SET_FPREG(rbp, 15) goes right after
 * the 30th push and the later pushes (8-byte allocations such as counted-frame nil slots) are left undescribed: the
 * unwinder resets rsp from rbp before undoing the first 30, and the prolog then ends at that SET_FPREG. Returns the
 * reversed op list; a nonvolatile register pushed past the 30th push cannot be described and fails compilation.
 */
export function xaObjX64UnwFpClose(fn: unknown, ops: unknown, pro: unknown, nk: unknown): unknown {
  if ((nk <= 30n)) {
    const pad = (((nk & 1n) === 1n) ? 8n : 0n);
    const f = (al_wrap((al_wrap((nk * 8n)) + pad)) >> 4n);
    const ops1 = ((pad === 8n) ? cons([sym("alloc"), pro, 8n], ops) : ops);
    return cons([sym("set-fpreg"), pro, 5n, f], ops1);
  } else {
    const kept = xaObjX64UnwDropAllocs(fn, ops, al_wrap((nk - 30n)));
    return cons([sym("set-fpreg"), nth(1n, head(kept)), 5n, 15n], kept);
  }
}

/**
 * Drop the k newest ops of a reversed rbp-frame push list for xa-obj-x64-unw-fp-close; each must be an 8-byte alloc
 * (an immediate or volatile register push), since a nonvolatile push there would never be restored by the unwinder.
 */
export function xaObjX64UnwDropAllocs(fn: unknown, ops: unknown, k: unknown): unknown {
  if ((k <= 0n)) {
    return ops;
  } else if (al_eq(head(head(ops)), sym("alloc"))) {
    return xaObjX64UnwDropAllocs(fn, tail(ops), al_wrap((k - 1n)));
  } else {
    throw new Error(("xa-emit-x64-obj-bundle-opts: Win64 unwind: nonvolatile push past the 30-push SET_FPREG window in " + al_str(fn)));
  }
}

/**
 * Fail closed when the 255-byte PrologSize limit cuts a prologue short: in an rbp frame the remaining run of pushes is
 * left to the frame register like the pushes past the 30th, so it must hold no nonvolatile register; in an rsp-only
 * prologue a push, stack allocation, xmm save or frame-register set past the limit could never be described.
 */
export function xaObjX64UnwChkCutoff(fn: unknown, mode: unknown, insts: unknown): unknown {
  if (al_eq(mode, sym("fppush"))) {
    return xaObjX64UnwChkTailPushes(fn, insts);
  } else if ((al_eq(mode, sym("nofp")) && pairp(insts) && al_truthy(xaObjX64UnwPrologOpP(head(insts))))) {
    throw new Error(("xa-emit-x64-obj-bundle-opts: Win64 unwind: prologue longer than 255 bytes in " + al_str(fn)));
  } else {
    return true;
  }
}

/** Walk the run of pushes (op 18 register, op 20 immediate) at the head of insts, rejecting any nonvolatile register. */
export function xaObjX64UnwChkTailPushes(fn: unknown, insts: unknown): unknown {
  if ((insts === null)) {
    return true;
  } else if ((head(head(insts)) === 20n)) {
    return xaObjX64UnwChkTailPushes(fn, tail(insts));
  } else if (((head(head(insts)) === 18n) && (!(al_truthy(xaObjX64Win64NonvolP(nth(1n, head(insts)))))))) {
    return xaObjX64UnwChkTailPushes(fn, tail(insts));
  } else if ((head(head(insts)) === 18n)) {
    throw new Error(("xa-emit-x64-obj-bundle-opts: Win64 unwind: nonvolatile push past the 30-push SET_FPREG window in " + al_str(fn)));
  } else {
    return true;
  }
}

/** True for a nofp prologue insn or Win64 stack probe before sub rsp (push, probe 182, sub rsp 8k, mov/lea rbp, xmm save). */
export function xaObjX64UnwPrologOpP(ins: unknown): unknown {
  const op = head(ins);
  return (
    al_bool((op === 18n)) ||
    (
      al_bool((op === 20n)) ||
      (
        al_bool((op === 182n)) ||
        (
          (al_bool((op === 1n)) && (al_bool((nth(1n, ins) === 5n)) && al_bool((nth(2n, ins) === 4n)))) ||
          (
            (
              al_bool((op === 12n)) &&
              (
                al_bool((nth(1n, ins) === 4n)) &&
                (al_bool((nth(2n, ins) > 0n)) && al_bool(((nth(2n, ins) & 7n) === 0n)))
              )
            ) ||
            (
              (al_bool((op === 14n)) && (al_bool((nth(1n, ins) === 5n)) && al_bool((nth(2n, ins) === 4n)))) ||
              (
                (al_bool((op === 151n)) || al_bool((op === 98n))) &&
                (al_bool((nth(1n, ins) === 4n)) && al_bool((nth(3n, ins) >= 6n)))
              )
            )
          )
        )
      )
    )
  );
}

/** Finish the reversed op list of the current collection mode (only an open rbp frame needs closing). */
export function xaObjX64UnwFinal(fn: unknown, mode: unknown, ops: unknown, pro: unknown, nk: unknown): unknown {
  if (al_eq(mode, sym("fppush"))) {
    return xaObjX64UnwFpClose(fn, ops, pro, nk);
  } else {
    return ops;
  }
}

/** Append a finished unwind entry (fn-name start end prolog-size ops-asc) if non-empty; prolog ends at newest op (or SET_FPREG cap). */
export function xaObjX64UnwEmit(fn: unknown, start: unknown, pos: unknown, pro: unknown, ops: unknown, acc: unknown): unknown {
  if (((!(fn === null)) && pairp(ops))) {
    return cons([fn, start, pos, ((nth(1n, head(ops)) < pro) ? nth(1n, head(ops)) : pro), reverse(ops)], acc);
  } else {
    return acc;
  }
}

/** Rewrite a reversed op list so every op applies at offset 0 (continuation label reusing preceding frame, e.g. rt_try_catch). */
export function xaObjX64UnwZeroOffs(ops: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const o = head(ops);
    return xaObjX64UnwZeroOffs(tail(ops), cons(cons(head(o), cons(0n, tail(tail(o)))), acc));
  }
}

/** Return the unwind op for a push of GPR r (PUSH_NONVOL for Win64 nonvolatile registers, else an 8-byte alloc). */
export function xaObjX64UnwPushOp(r: unknown, rel: unknown): unknown {
  if (al_truthy(xaObjX64Win64NonvolP(r))) {
    return [sym("push-nonvol"), rel, r];
  } else {
    return [sym("alloc"), rel, 8n];
  }
}

/**
 * Collect per-function Win64 SEH unwind records from normalized .text IR (design 5.3).
 * Modes: pre (stack check / tests before the frame), fpwait (after push rbp), fppush (rbp frame established; pushes
 * follow), nofp (rsp-only prologue: pushes, sub rsp, xmm saves, optional SET_FPREG last), done.
 * rbp frames are described with SET_FPREG so body pushes and call.ext areas stay unwindable; the continuation labels
 * rt_tail_guard_ret and rt_try_catch run inside an already established rbp frame and get offset-0 records.
 * Each record is (fn-name start-off end-off prolog-size ops-asc) in ascending function order.
 */
export function xaObjX64CollectUnwind(insts: unknown, pos: unknown, tcR15P: unknown, fn: unknown, start: unknown, mode: unknown, pro: unknown, ops: unknown, nk: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return reverse(xaObjX64UnwEmit(fn, start, pos, pro, xaObjX64UnwFinal(fn, mode, ops, pro, nk), acc));
  } else {
    const ins = head(insts);
    const op = head(ins);
    if ((op === 0n)) {
      const lbl = nth(1n, ins);
      if (al_equal(lbl, "rt_tail_guard_ret")) {
        return xaObjX64CollectUnwind(tail(insts), pos, tcR15P, lbl, pos, sym("done"), 0n, [[sym("set-fpreg"), 0n, 5n, 1n], [sym("alloc"), 0n, 16n], [sym("push-nonvol"), 0n, 5n]], 0n, xaObjX64UnwEmit(fn, start, pos, pro, xaObjX64UnwFinal(fn, mode, ops, pro, nk), acc));
      } else if (al_equal(lbl, "rt_try_catch")) {
        return xaObjX64CollectUnwind(tail(insts), pos, tcR15P, lbl, pos, sym("done"), 0n, xaObjX64UnwZeroOffs(xaObjX64UnwFinal(fn, mode, ops, pro, nk), null), 0n, xaObjX64UnwEmit(fn, start, pos, pro, xaObjX64UnwFinal(fn, mode, ops, pro, nk), acc));
      } else if ((stringp(lbl) && (!al_truthy(xaObjDotLblP(lbl))))) {
        return xaObjX64CollectUnwind(tail(insts), pos, tcR15P, lbl, pos, sym("pre"), 0n, null, 0n, xaObjX64UnwEmit(fn, start, pos, pro, xaObjX64UnwFinal(fn, mode, ops, pro, nk), acc));
      } else if (al_eq(mode, sym("pre"))) {
        return xaObjX64CollectUnwind(tail(insts), pos, tcR15P, fn, start, mode, pro, ops, nk, acc);
      } else {
        return xaObjX64CollectUnwind(tail(insts), pos, tcR15P, fn, start, sym("done"), pro, xaObjX64UnwFinal(fn, mode, ops, pro, nk), 0n, acc);
      }
    } else {
      const npos = al_wrap((pos + xaInstSizeOpts(ins, pos, tcR15P)));
      const rel = al_wrap((npos - start));
      if ((al_eq(mode, sym("done")) || ((!(al_eq(mode, sym("pre")))) && (rel > 255n)))) {
        const _cut = xaObjX64UnwChkCutoff(fn, mode, insts);
        return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("done"), pro, xaObjX64UnwFinal(fn, mode, ops, pro, nk), 0n, acc);
      } else if (al_eq(mode, sym("pre"))) {
        if (((op === 18n) && (nth(1n, ins) === 5n))) {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, pos, sym("fpwait"), al_wrap((npos - pos)), [[sym("push-nonvol"), al_wrap((npos - pos)), 5n]], 0n, acc);
        } else if (((op === 18n) || (op === 20n) || ((op === 12n) && (nth(1n, ins) === 4n)))) {
          return xaObjX64CollectUnwind(insts, pos, tcR15P, fn, pos, sym("nofp"), 0n, ops, nk, acc);
        } else if (al_truthy(xaObjX64UnwPreOkP(ins))) {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("pre"), pro, ops, nk, acc);
        } else {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("done"), pro, ops, 0n, acc);
        }
      } else if (al_eq(mode, sym("fpwait"))) {
        if (((op === 1n) && (nth(1n, ins) === 5n) && (nth(2n, ins) === 4n))) {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("fppush"), rel, ops, 0n, acc);
        } else {
          return xaObjX64CollectUnwind(insts, pos, tcR15P, fn, start, sym("nofp"), pro, ops, nk, acc);
        }
      } else if (al_eq(mode, sym("fppush"))) {
        if ((op === 18n)) {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("fppush"), rel, cons(xaObjX64UnwPushOp(nth(1n, ins), rel), ops), al_wrap((nk + 1n)), acc);
        } else if ((op === 20n)) {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("fppush"), rel, cons([sym("alloc"), rel, 8n], ops), al_wrap((nk + 1n)), acc);
        } else {
          const lc = xaObjX64LeafUnwClose(fn, ins, ops, pro, rel, nk);
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("done"), head(lc), tail(lc), 0n, acc);
        }
      } else {
        if ((op === 18n)) {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("nofp"), rel, cons(xaObjX64UnwPushOp(nth(1n, ins), rel), ops), nk, acc);
        } else if ((op === 20n)) {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("nofp"), rel, cons([sym("alloc"), rel, 8n], ops), nk, acc);
        } else if ((op === 182n)) {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("nofp"), pro, ops, nk, acc);
        } else if (((op === 1n) && (nth(1n, ins) === 5n) && (nth(2n, ins) === 4n))) {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("done"), rel, cons([sym("set-fpreg"), rel, 5n, 0n], ops), 0n, acc);
        } else if (((op === 12n) && (nth(1n, ins) === 4n) && (nth(2n, ins) > 0n) && ((nth(2n, ins) & 7n) === 0n))) {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("nofp"), rel, cons([sym("alloc"), rel, nth(2n, ins)], ops), nk, acc);
        } else if (((op === 14n) &&
          (nth(1n, ins) === 5n) &&
          (nth(2n, ins) === 4n) &&
          (nth(3n, ins) >= 0n) &&
          (nth(3n, ins) <= 240n) &&
          ((nth(3n, ins) & 15n) === 0n))) {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("done"), rel, cons([sym("set-fpreg"), rel, 5n, (nth(3n, ins) >> 4n)], ops), 0n, acc);
        } else if ((((op === 151n) || (op === 98n)) &&
          (nth(1n, ins) === 4n) &&
          (nth(3n, ins) >= 6n) &&
          (nth(2n, ins) >= 0n) &&
          ((nth(2n, ins) & 15n) === 0n))) {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("nofp"), rel, cons([sym("save-xmm128"), rel, nth(3n, ins), nth(2n, ins)], ops), nk, acc);
        } else {
          return xaObjX64CollectUnwind(tail(insts), npos, tcR15P, fn, start, sym("done"), pro, ops, 0n, acc);
        }
      }
    }
  }
}

/** Emit Win64 page probes (op 182 = test [rsp+d], rsp) for every 4 KiB page from rsp-4096 down to rsp-n. */
export function xaObjX64Win64Probes(k: unknown, n: unknown, acc: unknown): unknown {
  if ((k > n)) {
    if (((n & 4095n) === 0n)) {
      return acc;
    } else {
      return cons([182n, al_wrap((0n - n))], acc);
    }
  } else {
    return xaObjX64Win64Probes(al_wrap((k + 4096n)), n, cons([182n, al_wrap((0n - k))], acc));
  }
}

/**
 * Precede each Win64 `sub rsp, N` with N >= 4096 by page probes (the __chkstk rule) so a large frame can never
 * skip the thread's guard page on a partially committed stack.
 */
export function xaObjX64Win64ProbeExpand(insts: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return reverse(acc);
  } else {
    const ins = head(insts);
    if (((head(ins) === 12n) && (nth(1n, ins) === 4n) && (nth(2n, ins) >= 4096n))) {
      return xaObjX64Win64ProbeExpand(tail(insts), cons(ins, xaObjX64Win64Probes(4096n, nth(2n, ins), acc)));
    } else {
      return xaObjX64Win64ProbeExpand(tail(insts), cons(ins, acc));
    }
  }
}

/** Assemble x86-64 code/data IR honoring tc-r15 and Win64 unwind options; target-aware callers get flat sections. */
export function xaEmitX64ObjBundleOpts(codeInsts: unknown, dataInsts: unknown, bssSize: unknown, globalDefs: unknown, extSyms: unknown, opts: unknown): unknown {
  const tcR15P = al_bool((!(xaObjX64OptGet(opts, sym("tc-r15"), null) === null)));
  const win64P = al_bool((!(xaObjX64OptGet(opts, sym("win64"), null) === null)));
  const flatP = al_bool((!(assoc(sym("target"), opts) === null)));
  if (((!al_truthy(tcR15P)) && (!al_truthy(win64P)))) {
    return xaEmitX64ObjBundleFormat(codeInsts, dataInsts, bssSize, globalDefs, extSyms, opts, flatP);
  } else {
    const ncode0 = xaNormInsts(codeInsts);
    const ncode = (al_truthy(win64P) ? xaObjX64Win64ProbeExpand(ncode0, null) : ncode0);
    const ndata = xaNormInsts(dataInsts);
    const cp1 = xaObjX64Pass1Opts(ncode, 0n, new Map(), null, tcR15P);
    const textSz = nth(0n, cp1);
    const textM = nth(1n, cp1);
    const textOrd = nth(2n, cp1);
    const dp1 = xaObjX64Pass1Opts(ndata, 0n, new Map(), null, null);
    const dataSz = nth(0n, dp1);
    const dataM = nth(1n, dp1);
    const dataOrd = nth(2n, dp1);
    const bssPairs0 = xaObjX64OptGet(opts, sym("bss-labels"), null);
    const bssPairs = (
      (assoc("xa_bss_base", bssPairs0) === null)
        ? cons(cons("xa_bss_base", 0n), bssPairs0)
        : bssPairs0
    );
    const bssR = xaObjX64IndexBss(bssPairs, new Map(), null);
    const rtBssLabels = xaObjX64OptGet(opts, sym("rt-bss-labels"), null);
    const bssM = xaRtBssBindLabels(rtBssLabels, 0n, head(bssR));
    const bssSyms = xaAppendFast(tail(bssR), xaObjX64MkSecSyms(rtBssLabels, sym("bss"), bssSize, sym("obj"), null));
    const extM = xaObjX64StrSet(extSyms, new Map());
    const textSyms = xaObjX64MkSecSyms(textOrd, sym("text"), textSz, sym("func"), null);
    const dataSyms = xaObjX64MkSecSyms(dataOrd, sym("data"), dataSz, sym("obj"), null);
    const localDefs = append(textSyms, append(dataSyms, bssSyms));
    const symM = xaObjX64SymMap(localDefs, new Map());
    const gdefsResolved = xaObjX64ResolveGlobals(globalDefs, symM, null);
    const cp2 = xaObjX64Pass2CodeOpts(ncode, 0n, textM, dataM, bssM, extM, null, null, tcR15P, win64P);
    const textBytes = xaObjX64ChkSecSize(xaObjX64SectionPayload(head(cp2), flatP), textSz, ".text");
    const trelocs = tail(cp2);
    const dp2 = xaObjX64Pass2Data(ndata, 0n, textM, dataM, bssM, extM, null, null);
    const dataBytes = xaObjX64ChkSecSize(xaObjX64SectionPayload(head(dp2), flatP), dataSz, ".data");
    const drelocs = tail(dp2);
    const libP = xaObjX64OptGet(opts, sym("lib-p"), null);
    const libPfx = xaObjX64OptGet(opts, sym("lib-pfx"), "");
    const td = xaObjX64OptGet(opts, sym("target"), null);
    const osName = (al_truthy(win64P) ? "windows" : (pairp(td) ? nth(2n, td) : "android"));
    const objFmt = (al_truthy(win64P) ? "coff64" : "elf64");
    if (al_truthy(win64P)) {
      const unw = xaObjX64CollectUnwind(ncode, 0n, tcR15P, null, 0n, sym("pre"), 0n, null, 0n, null);
      return [
        "x86-64",
        osName,
        objFmt,
        libP,
        libPfx,
        0n,
        0n,
        textBytes,
        dataBytes,
        bssSize,
        trelocs,
        drelocs,
        localDefs,
        gdefsResolved,
        extSyms,
        unw
      ];
    } else {
      return [
        "x86-64",
        osName,
        objFmt,
        libP,
        libPfx,
        0n,
        0n,
        textBytes,
        dataBytes,
        bssSize,
        trelocs,
        drelocs,
        localDefs,
        gdefsResolved,
        extSyms
      ];
    }
  }
}

