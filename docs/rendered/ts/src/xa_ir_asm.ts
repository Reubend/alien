// [Alien pure view (ts) | 221 fns, 0 structs | 0 effectful]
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

/** List of string chunks, label names, or mnemonics used across IR and assembler passes. */
export type XaIrStrList = readonly string[];

/** List of fixnum integers used for register indices, opcodes, and packed byte chunks. */
export type XaIrIntList = readonly bigint[];

/** Pair of strings for two-part assembler and label records. */
export type XaIrStrPair = [string, string];

/** Pair of fixnum integers for offset/size and code/data records. */
export type XaIrIntPair = [bigint, bigint];

/** String-to-integer map alias for assembler label and symbol tables. */
export type XaIrIdMap = ReadonlyMap<string, bigint>;

/** String membership set alias for assembler label and routine tables. */
export type XaIrStrSet = ReadonlyMap<string, boolean>;

/** Concatenate three strings using Stage-0-safe fixed-arity cat. */
export function xaCat3(s1: string, s2: string, s3: string): string {
  return (s1 + s2 + s3);
}

/** Concatenate four strings without variadic cat overhead in Stage-0. */
export function xaCat4(s1: string, s2: string, s3: string, s4: string): string {
  return (s1 + (s2 + s3 + s4));
}

/** Concatenate five strings via nested fixed-arity cat calls for Stage-0 compatibility. */
export function xaCat5(s1: string, s2: string, s3: string, s4: string, s5: string): string {
  return (s1 + xaCat4(s2, s3, s4, s5));
}

/** Pairwise-merge adjacent strings in one O(n) pass so tree-joining avoids quadratic copying. */
export function xaJoinPass(xs: XaIrStrList, acc: XaIrStrList): XaIrStrList {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((tail(xs) === null)) {
    return reverse(cons(head(xs), acc));
  } else {
    const merged = (head(xs) + nth(1n, xs));
    return xaJoinPass(tail(tail(xs)), cons(merged, acc));
  }
}

/** Concatenate a list of string chunks in O(n log n) via repeated pairwise merges. */
export function xaJoinChunks(xs: XaIrStrList): string {
  if ((xs === null)) {
    return "";
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xaJoinChunks(xaJoinPass(xs, null));
  }
}

/** Reverse an accumulated string-chunk list and join it via balanced pairwise concatenation. */
export function xaJoinRev(revxs: XaIrStrList): string {
  return xaJoinChunks(reverse(revxs));
}

/** Prepend two cells at a time so the native compiler can combine their allocation checks. */
// local
function xaRevPrependPairs(xs: unknown, acc: unknown): unknown {
  if (pairp(xs)) {
    const rest = tail(xs);
    if (pairp(rest)) {
      return xaRevPrependPairs(tail(rest), cons(head(rest), cons(head(xs), acc)));
    } else if ((rest === null)) {
      return cons(head(xs), acc);
    } else {
      throw new Error("Expected a proper list");
    }
  } else if ((xs === null)) {
    return acc;
  } else {
    throw new Error("Expected a proper list");
  }
}

/** Reverse-prepend without copying the destination tail. An empty tail needs only the native reverse. */
export function xaRevPrepend(xs: readonly unknown[], acc: unknown): unknown {
  if ((acc === null)) {
    return reverse(xs);
  } else {
    return xaRevPrependPairs(xs, acc);
  }
}

/** Append two lists, copying only the first rather than building and then copying its reversal. */
export function xaAppendFast(xs: readonly unknown[], ys: readonly unknown[]): readonly unknown[] {
  return append(xs, ys);
}

/** Count a proper compiler list using the native unrolled list traversal. */
export function xaListLen(xs: readonly unknown[]): bigint {
  return al_len(xs);
}

/** Abort compilation with an explicit diagnostic when an unknown x86-64 IR mnemonic is encountered. */
export function xaOpIdBad(op: string): bigint {
  throw new Error(("Unknown IR opcode: " + op));
}

/**
 * Fail closed on an x86-64 MIR opcode that no sizer, encoder or GAS printer arm names (an unassigned id from 227 up, a
 * negative id): their catch-all arms used to size it as 3 bytes, encode it as the 0xF7 unary `idiv` and print `imul`.
 */
export function xaX64MirUnknownErr(op: unknown): unknown {
  throw new Error(("Unknown x86-64 MIR opcode: " + al_str(op)));
}

/** Map 'a'-prefixed x86-64 IR mnemonics (add/and/adc/ascii/align/SSE add) to dense integer opcode IDs. */
export function xaOpIdA(op: string): bigint {
  if (al_equal(op, "add-ri")) {
    return 11n;
  } else if (al_equal(op, "add32-ri")) {
    return 266n;
  } else if (al_equal(op, "add-rr")) {
    return 23n;
  } else if (al_equal(op, "and-ri")) {
    return 31n;
  } else if (al_equal(op, "and-rr")) {
    return 26n;
  } else if (al_equal(op, "adc-rr")) {
    return 29n;
  } else if (al_equal(op, "ascii")) {
    return 48n;
  } else if (al_equal(op, "align8")) {
    return 50n;
  } else if (al_equal(op, "align16")) {
    return 51n;
  } else if (al_equal(op, "align32")) {
    return 191n;
  } else if (al_equal(op, "align64")) {
    return 267n;
  } else if (al_equal(op, "addsd-xx")) {
    return 86n;
  } else if (al_equal(op, "addpd-xx")) {
    return 99n;
  } else if (al_equal(op, "addss-xx")) {
    return 118n;
  } else if (al_equal(op, "addps-xx")) {
    return 169n;
  } else {
    return xaOpIdBad(op);
  }
}

/** Map 'c'-prefixed x86-64 IR mnemonics (cmp/call/cpuid/cqo/cmovcc/FP conversions) to opcode IDs. */
export function xaOpIdC(op: string): bigint {
  if (al_equal(op, "cmp-ri")) {
    return 10n;
  } else if (al_equal(op, "cmp-rr")) {
    return 22n;
  } else if (al_equal(op, "call")) {
    return 9n;
  } else if (al_equal(op, "call-r")) {
    return 59n;
  } else if (al_equal(op, "cpuid")) {
    return 103n;
  } else if (al_equal(op, "cqo")) {
    return 52n;
  } else if (al_equal(op, "cmovcc")) {
    return 76n;
  } else if (al_equal(op, "cvtsi2sd-xr")) {
    return 92n;
  } else if (al_equal(op, "cvttsd2si-rx")) {
    return 93n;
  } else if (al_equal(op, "cvtss2sd-xx")) {
    return 116n;
  } else if (al_equal(op, "cvtsd2ss-xx")) {
    return 117n;
  } else if (al_equal(op, "cmpps-xxi")) {
    return 223n;
  } else {
    return xaOpIdBad(op);
  }
}

/** Map the primary 'm'-prefixed x86-64 IR mov/movzx mnemonics to dense integer opcode IDs. */
export function xaOpIdM(op: string): bigint {
  if (al_equal(op, "mov-rr")) {
    return 1n;
  } else if (al_equal(op, "mov-rm")) {
    return 2n;
  } else if (al_equal(op, "mov-mr")) {
    return 3n;
  } else if (al_equal(op, "mov-ri")) {
    return 4n;
  } else if (al_equal(op, "mov-rrip")) {
    return 16n;
  } else if (al_equal(op, "mov-ripr")) {
    return 17n;
  } else if (al_equal(op, "mov-mr8")) {
    return 39n;
  } else if (al_equal(op, "movzx-rm8")) {
    return 38n;
  } else if (al_equal(op, "movzx-rx8")) {
    return 40n;
  } else if (al_equal(op, "mov-xr8")) {
    return 41n;
  } else if (al_equal(op, "mov-rx32")) {
    return 42n;
  } else {
    return xaOpIdM2(op);
  }
}

/** Map extended 'm'-prefixed IR mnemonics (indexed/32-bit/16-bit/TLS/SSE/mul) to opcode IDs. */
export function xaOpIdM2(op: string): bigint {
  if (al_equal(op, "mov-xr32")) {
    return 43n;
  } else if (al_equal(op, "mov-rx64")) {
    return 44n;
  } else if (al_equal(op, "mov-xr64")) {
    return 45n;
  } else if (al_equal(op, "mov-rr32")) {
    return 56n;
  } else if (al_equal(op, "mov-rgs")) {
    return 70n;
  } else if (al_equal(op, "mov-gsr")) {
    return 71n;
  } else if (al_equal(op, "mul-r")) {
    return 63n;
  } else if (al_equal(op, "movq-xr")) {
    return 79n;
  } else if (al_equal(op, "movq-rx")) {
    return 80n;
  } else if (al_equal(op, "movdqu-xm")) {
    return 81n;
  } else if (al_equal(op, "mulsd-xx")) {
    return 88n;
  } else if (al_equal(op, "minsd-xx")) {
    return 184n;
  } else if (al_equal(op, "maxsd-xx")) {
    return 185n;
  } else if (al_equal(op, "minps-xx")) {
    return 200n;
  } else if (al_equal(op, "minpd-xx")) {
    return 201n;
  } else if (al_equal(op, "maxps-xx")) {
    return 202n;
  } else if (al_equal(op, "maxpd-xx")) {
    return 203n;
  } else if (al_equal(op, "mulpd-xx")) {
    return 100n;
  } else if (al_equal(op, "movsd-xx")) {
    return 94n;
  } else if (al_equal(op, "movsd-xm")) {
    return 95n;
  } else if (al_equal(op, "movsd-mx")) {
    return 96n;
  } else if (al_equal(op, "movupd-xm")) {
    return 97n;
  } else if (al_equal(op, "movupd-mx")) {
    return 98n;
  } else if (al_equal(op, "movss-xm")) {
    return 114n;
  } else if (al_equal(op, "movss-mx")) {
    return 115n;
  } else if (al_equal(op, "mulss-xx")) {
    return 119n;
  } else if (al_equal(op, "mulps-xx")) {
    return 170n;
  } else if (al_equal(op, "movsxd-rx32")) {
    return 120n;
  } else if (al_equal(op, "mov-rm32")) {
    return 135n;
  } else if (al_equal(op, "movsxd-rm32")) {
    return 261n;
  } else if (al_equal(op, "bt-rr")) {
    return 263n;
  } else if (al_equal(op, "mov-mr32")) {
    return 136n;
  } else if (al_equal(op, "movzx-rb")) {
    return 141n;
  } else if (al_equal(op, "mov-mi64")) {
    return 142n;
  } else if (al_equal(op, "movsx-rm16")) {
    return 143n;
  } else if (al_equal(op, "movzx-rm16")) {
    return 245n;
  } else if (al_equal(op, "movzx-rx16")) {
    return 246n;
  } else if (al_equal(op, "mov-rx32-1")) {
    return 247n;
  } else if (al_equal(op, "mov-xr32-1")) {
    return 248n;
  } else if (al_equal(op, "mov-mr16")) {
    return 144n;
  } else if (al_equal(op, "movsx-rr")) {
    return 145n;
  } else if (al_equal(op, "mov-gsi64")) {
    return 150n;
  } else if (al_equal(op, "movdqu-mx")) {
    return 151n;
  } else if (al_equal(op, "movdqa-xx")) {
    return 152n;
  } else if (al_equal(op, "movdqu-xrip")) {
    return 180n;
  } else {
    return xaOpIdBad(op);
  }
}

/** Map 'p'-prefixed IR mnemonics (push/pop/popcnt/pause/SSE/SSSE3 packed ops) to dense opcode IDs. */
export function xaOpIdP(op: string): bigint {
  if (al_equal(op, "push")) {
    return 18n;
  } else if (al_equal(op, "pop")) {
    return 19n;
  } else if (al_equal(op, "push-i")) {
    return 20n;
  } else if (al_equal(op, "popcnt-rr")) {
    return 69n;
  } else if (al_equal(op, "pause")) {
    return 75n;
  } else if (al_equal(op, "pcmpeqb-xx")) {
    return 82n;
  } else if (al_equal(op, "por-xx")) {
    return 83n;
  } else if (al_equal(op, "pmovmskb-rx")) {
    return 84n;
  } else if (al_equal(op, "punpcklqdq-xx")) {
    return 85n;
  } else if (al_equal(op, "punpckhqdq-xx")) {
    return 153n;
  } else if (al_equal(op, "paddd-xx")) {
    return 154n;
  } else if (al_equal(op, "paddb-xx")) {
    return 179n;
  } else if (al_equal(op, "pcmpgtb-xx")) {
    return 181n;
  } else if (al_equal(op, "paddq-xx")) {
    return 192n;
  } else if (al_equal(op, "psubq-xx")) {
    return 193n;
  } else if (al_equal(op, "pand-xx")) {
    return 195n;
  } else if (al_equal(op, "psubd-xx")) {
    return 199n;
  } else if (al_equal(op, "pcmpgtd-xx")) {
    return 204n;
  } else if (al_equal(op, "pmuludq-xx")) {
    return 205n;
  } else if (al_equal(op, "punpckldq-xx")) {
    return 206n;
  } else if (al_equal(op, "pshufd-xxi")) {
    return 155n;
  } else if (al_equal(op, "pshufb-xx")) {
    return 156n;
  } else if (al_equal(op, "palignr-xxi")) {
    return 157n;
  } else if (al_equal(op, "pxor-xx")) {
    return 168n;
  } else if (al_equal(op, "pmaddwd-xx")) {
    return 217n;
  } else if (al_equal(op, "punpcklbw-xx")) {
    return 218n;
  } else if (al_equal(op, "punpckhbw-xx")) {
    return 219n;
  } else if (al_equal(op, "psraw-xi")) {
    return 220n;
  } else if (al_equal(op, "packssdw-xx")) {
    return 222n;
  } else if (al_equal(op, "pandn-xx")) {
    return 224n;
  } else {
    return xaOpIdBad(op);
  }
}

/** Map 's'-prefixed IR mnemonics (sub/sbb/shifts/syscall/SSE scalar/setcc/SHA-NI) to opcode IDs. */
export function xaOpIdS(op: string): bigint {
  if (al_equal(op, "sub-ri")) {
    return 12n;
  } else if (al_equal(op, "sub-rr")) {
    return 24n;
  } else if (al_equal(op, "sbb-rr")) {
    return 30n;
  } else if (al_equal(op, "shl-ri")) {
    return 34n;
  } else if (al_equal(op, "shr-ri")) {
    return 35n;
  } else if (al_equal(op, "sar-ri")) {
    return 36n;
  } else if (al_equal(op, "syscall")) {
    return 53n;
  } else if (al_equal(op, "shl-rcl")) {
    return 57n;
  } else if (al_equal(op, "shr-rcl")) {
    return 58n;
  } else if (al_equal(op, "sar-rcl")) {
    return 67n;
  } else if (al_equal(op, "subsd-xx")) {
    return 87n;
  } else if (al_equal(op, "subpd-xx")) {
    return 194n;
  } else if (al_equal(op, "subps-xx")) {
    return 198n;
  } else if (al_equal(op, "sqrtsd-xx")) {
    return 90n;
  } else if (al_equal(op, "sqrtpd-xx")) {
    return 209n;
  } else if (al_equal(op, "setcc")) {
    return 140n;
  } else if (al_equal(op, "sha256rnds2-xx")) {
    return 158n;
  } else if (al_equal(op, "sha256msg1-xx")) {
    return 159n;
  } else if (al_equal(op, "sha256msg2-xx")) {
    return 160n;
  } else if (al_equal(op, "sha1rnds4-xxi")) {
    return 239n;
  } else if (al_equal(op, "sha1nexte-xx")) {
    return 240n;
  } else if (al_equal(op, "sha1msg1-xx")) {
    return 241n;
  } else if (al_equal(op, "sha1msg2-xx")) {
    return 242n;
  } else if (al_equal(op, "shufps-xxi")) {
    return 221n;
  } else {
    return xaOpIdBad(op);
  }
}

/** Map primary AVX/AVX2/FMA 'v'-prefixed f64 and vzeroupper IR mnemonics to opcode IDs. */
export function xaOpIdV(op: string): bigint {
  if (al_equal(op, "vzeroupper")) {
    return 105n;
  } else if (al_equal(op, "vmovupd-ym")) {
    return 106n;
  } else if (al_equal(op, "vmovupd-my")) {
    return 107n;
  } else if (al_equal(op, "vaddpd-yyy")) {
    return 108n;
  } else if (al_equal(op, "vmulpd-yyy")) {
    return 109n;
  } else if (al_equal(op, "vfmadd231pd-yyy")) {
    return 110n;
  } else if (al_equal(op, "vfmadd231sd-xxx")) {
    return 161n;
  } else if (al_equal(op, "vbroadcastsd-ym")) {
    return 111n;
  } else if (al_equal(op, "vextractf128-xyi")) {
    return 112n;
  } else if (al_equal(op, "vpxor-yyy")) {
    return 113n;
  } else if (al_equal(op, "vsubpd-yyy")) {
    return 212n;
  } else if (al_equal(op, "vdivpd-yyy")) {
    return 213n;
  } else if (al_equal(op, "vsqrtpd-yy")) {
    return 214n;
  } else if (al_equal(op, "vfnmadd231sd-xxx")) {
    return 215n;
  } else if (al_equal(op, "vfnmadd231ss-xxx")) {
    return 216n;
  } else if (al_equal(op, "vcvtph2ps-xx")) {
    return 225n;
  } else if (al_equal(op, "vcvtps2ph-xxi")) {
    return 226n;
  } else {
    return xaOpIdV2(op);
  }
}

/** Map secondary AVX/AVX2/FMA 'v'-prefixed f32 and packed-integer IR mnemonics to opcode IDs. */
export function xaOpIdV2(op: string): bigint {
  if (al_equal(op, "vmovups-ym")) {
    return 121n;
  } else if (al_equal(op, "vmovups-my")) {
    return 122n;
  } else if (al_equal(op, "vaddps-yyy")) {
    return 123n;
  } else if (al_equal(op, "vmulps-yyy")) {
    return 124n;
  } else if (al_equal(op, "vfmadd231ps-yyy")) {
    return 125n;
  } else if (al_equal(op, "vfmadd231ss-xxx")) {
    return 162n;
  } else if (al_equal(op, "vbroadcastss-ym")) {
    return 126n;
  } else if (al_equal(op, "vmovdqu-ym")) {
    return 127n;
  } else if (al_equal(op, "vmovdqu-my")) {
    return 128n;
  } else if (al_equal(op, "vpaddd-yyy")) {
    return 129n;
  } else if (al_equal(op, "vpmulld-yyy")) {
    return 130n;
  } else if (al_equal(op, "vpcmpeqb-yyy")) {
    return 131n;
  } else if (al_equal(op, "vpmovmskb-ry")) {
    return 132n;
  } else if (al_equal(op, "vpbroadcastb-yx")) {
    return 133n;
  } else if (al_equal(op, "vcvtps2pd-ym")) {
    return 134n;
  } else if (al_equal(op, "vmovapd-yy")) {
    return 164n;
  } else if (al_equal(op, "vbroadcastsd-yx")) {
    return 165n;
  } else if (al_equal(op, "vbroadcastss-yx")) {
    return 166n;
  } else if (al_equal(op, "vcvtps2pd-yx")) {
    return 167n;
  } else if (al_equal(op, "vpmovsxdq-ym")) {
    return 171n;
  } else if (al_equal(op, "vpaddq-yyy")) {
    return 172n;
  } else if (al_equal(op, "vpmovsxdq-yx")) {
    return 173n;
  } else if (al_equal(op, "vpor-yyy")) {
    return 174n;
  } else if (al_equal(op, "vfmadd213pd-yyy")) {
    return 175n;
  } else if (al_equal(op, "vfmadd213ps-yyy")) {
    return 176n;
  } else if (al_equal(op, "vpsubq-yyy")) {
    return 249n;
  } else if (al_equal(op, "vpand-yyy")) {
    return 250n;
  } else if (al_equal(op, "vpmuludq-yyy")) {
    return 251n;
  } else if (al_equal(op, "vpunpcklqdq-yyy")) {
    return 252n;
  } else if (al_equal(op, "vpsrlq-yyi")) {
    return 253n;
  } else if (al_equal(op, "vpsllq-yyi")) {
    return 254n;
  } else if (al_equal(op, "vpshufd-yyi")) {
    return 255n;
  } else if (al_equal(op, "vpbroadcastq-yx")) {
    return 256n;
  } else if (al_equal(op, "vinserti128-yyxi")) {
    return 257n;
  } else if (al_equal(op, "vextracti128-xyi")) {
    return 258n;
  } else if (al_equal(op, "vmovq-xr")) {
    return 259n;
  } else if (al_equal(op, "vmovq-rx")) {
    return 260n;
  } else if (al_equal(op, "vpmullq-yyy")) {
    return 264n;
  } else if (al_equal(op, "vprolq-yyi")) {
    return 265n;
  } else if (al_equal(op, "vpcmpgtb-yyy")) {
    return 268n;
  } else if (al_equal(op, "vpcmpgtd-yyy")) {
    return 269n;
  } else if (al_equal(op, "vcmppd-yyyi")) {
    return 270n;
  } else if (al_equal(op, "vmovmskps-ry")) {
    return 271n;
  } else if (al_equal(op, "vmovmskpd-ry")) {
    return 272n;
  } else {
    return xaOpIdBad(op);
  }
}

/** Dispatch an IR mnemonic string (or passthrough integer ID) by first byte to its numeric opcode. */
export function xaOpId(op: unknown): bigint {
  if (numberp(op)) {
    return op;
  } else if ((al_len(op) === 0n)) {
    throw new Error("Empty IR opcode");
  } else {
    switch (al_at(op, 0n)) {
      case 97n:
      {
        return xaOpIdA(op);
      }
      case 98n:
      {
        if (al_equal(op, "bsf-rr")) {
          return 78n;
        } else if (al_equal(op, "bsr-rr")) {
          return 139n;
        } else if (al_equal(op, "bswap32")) {
          return 138n;
        } else if (al_equal(op, "bswap64")) {
          return 207n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 99n:
      {
        return xaOpIdC(op);
      }
      case 100n:
      {
        if (al_equal(op, "div-r")) {
          return 65n;
        } else if (al_equal(op, "div-r32")) {
          return 238n;
        } else if (al_equal(op, "divsd-xx")) {
          return 89n;
        } else if (al_equal(op, "divpd-xx")) {
          return 208n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 102n:
      {
        if (al_equal(op, "fence")) {
          return 186n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 104n:
      {
        if (al_equal(op, "hlt")) {
          return 237n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 105n:
      {
        if (al_equal(op, "imul-rr")) {
          return 37n;
        } else if (al_equal(op, "imul-r")) {
          return 64n;
        } else if (al_equal(op, "idiv-r")) {
          return 66n;
        } else if (al_equal(op, "imul-rri")) {
          return 77n;
        } else if (al_equal(op, "in-al-dx")) {
          return 227n;
        } else if (al_equal(op, "in-ax-dx")) {
          return 228n;
        } else if (al_equal(op, "in-eax-dx")) {
          return 229n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 106n:
      {
        if (al_equal(op, "jcc")) {
          return 5n;
        } else if (al_equal(op, "jcc-s")) {
          return 6n;
        } else if (al_equal(op, "jmp")) {
          return 7n;
        } else if (al_equal(op, "jmp-s")) {
          return 8n;
        } else if (al_equal(op, "jmp-r")) {
          return 60n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 108n:
      {
        if (al_equal(op, "label")) {
          return 0n;
        } else if (al_equal(op, "lea-rm")) {
          return 14n;
        } else if (al_equal(op, "lea-rip")) {
          return 15n;
        } else if (al_equal(op, "lea-sib")) {
          return 148n;
        } else if (al_equal(op, "lock-xadd-mr")) {
          return 72n;
        } else if (al_equal(op, "lock-xchg-mr")) {
          return 73n;
        } else if (al_equal(op, "lock-cmpxchg-mr")) {
          return 74n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 109n:
      {
        return xaOpIdM(op);
      }
      case 110n:
      {
        if (al_equal(op, "neg-r")) {
          return 61n;
        } else if (al_equal(op, "not-r")) {
          return 62n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 111n:
      {
        if (al_equal(op, "or-rr")) {
          return 25n;
        } else if (al_equal(op, "or-ri")) {
          return 32n;
        } else if (al_equal(op, "out-dx-al")) {
          return 230n;
        } else if (al_equal(op, "out-dx-ax")) {
          return 231n;
        } else if (al_equal(op, "out-dx-eax")) {
          return 232n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 112n:
      {
        return xaOpIdP(op);
      }
      case 113n:
      {
        if (al_equal(op, "quad-data")) {
          return 46n;
        } else if (al_equal(op, "quad-label")) {
          return 47n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 114n:
      {
        if (al_equal(op, "ret")) {
          return 21n;
        } else if (al_equal(op, "rep-movsb")) {
          return 54n;
        } else if (al_equal(op, "rep-movsq")) {
          return 55n;
        } else if (al_equal(op, "rep-stosb")) {
          return 243n;
        } else if (al_equal(op, "rep-stosq")) {
          return 244n;
        } else if (al_equal(op, "rdtsc")) {
          return 68n;
        } else if (al_equal(op, "ror-ri32")) {
          return 137n;
        } else if (al_equal(op, "ror-ri64")) {
          return 183n;
        } else if (al_equal(op, "rdgsbase")) {
          return 177n;
        } else if (al_equal(op, "rdmsr")) {
          return 233n;
        } else if (al_equal(op, "rdrand-r")) {
          return 235n;
        } else if (al_equal(op, "rdseed-r")) {
          return 236n;
        } else if (al_equal(op, "roundsd-xxi")) {
          return 262n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 115n:
      {
        return xaOpIdS(op);
      }
      case 116n:
      {
        if (al_equal(op, "test-ri")) {
          return 13n;
        } else if (al_equal(op, "test-rr")) {
          return 28n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 117n:
      {
        if (al_equal(op, "ucomisd-xx")) {
          return 91n;
        } else if (al_equal(op, "unpcklpd-xx")) {
          return 101n;
        } else if (al_equal(op, "unpckhpd-xx")) {
          return 102n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 118n:
      {
        return xaOpIdV(op);
      }
      case 119n:
      {
        if (al_equal(op, "wrgsbase")) {
          return 178n;
        } else if (al_equal(op, "wrmsr")) {
          return 234n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 120n:
      {
        if (al_equal(op, "xor-rr")) {
          return 27n;
        } else if (al_equal(op, "xor-rr32")) {
          return 163n;
        } else if (al_equal(op, "xor-ri")) {
          return 33n;
        } else if (al_equal(op, "xgetbv")) {
          return 104n;
        } else {
          return xaOpIdBad(op);
        }
      }
      case 122n:
      {
        if (al_equal(op, "zero-bytes")) {
          return 49n;
        } else {
          return xaOpIdBad(op);
        }
      }
      default:
      {
        return xaOpIdBad(op);
      }
    }
  }
}

/** Tail-recursively convert any string-head IR instructions into dense numeric-opcode form. */
export function xaNormInstsLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (numberp(op)) {
      return xaNormInstsLoop(tail(xs), cons(ins, acc));
    } else {
      const nins = cons(xaOpId(op), tail(ins));
      return xaNormInstsLoop(tail(xs), cons(nins, acc));
    }
  }
}

/** Fast-path scan checking whether an instruction list still contains string mnemonics needing normalization. */
export function xaHasStrOpP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((numberp(head(head(xs))) === null)) {
    return true;
  } else {
    return xaHasStrOpP(tail(xs));
  }
}

/** Normalize an IR stream to numeric opcodes only if any string mnemonics are present. */
export function xaNormInsts(xs: unknown): unknown {
  if ((xaHasStrOpP(xs) === null)) {
    return xs;
  } else {
    return xaNormInstsLoop(xs, null);
  }
}

/** Prepend a zero-operand x86-64 IR instruction onto a reverse instruction accumulator. */
export function xaOp0(op: unknown, acc: unknown): unknown {
  return cons([xaOpId(op)], acc);
}

/** Prepend a one-operand x86-64 IR instruction onto a reverse instruction accumulator. */
export function xaOp1(op: unknown, x: unknown, acc: unknown): unknown {
  return cons([xaOpId(op), x], acc);
}

/** Prepend a two-operand x86-64 IR instruction onto a reverse instruction accumulator. */
export function xaOp2(op: unknown, x: unknown, y: unknown, acc: unknown): unknown {
  return cons([xaOpId(op), x, y], acc);
}

/** Prepend a three-operand x86-64 IR instruction onto a reverse instruction accumulator. */
export function xaOp3(op: unknown, x: unknown, y: unknown, z: unknown, acc: unknown): unknown {
  return cons([xaOpId(op), x, y, z], acc);
}

/** Detect symbols with the 'xa-' prefix so xa-asm/xa-emit pass helper calls through unchanged. */
export function xaAsmIsXaSymP(s: unknown): unknown {
  if ((symbolp(s) === null)) {
    return null;
  } else {
    const st = stringDowncase(al_str(s));
    return (al_bool((al_len(st) >= 3n)) && al_equal(al_sub(st, 0n, 3n), "xa-"));
  }
}

/** Reject nested xa-asm/xa-emit/xa-cmod-upd/xa-fnctx-upd macros inside instruction pipelines. */
export function xaAsmForbidNestedP(s: unknown): unknown {
  if ((symbolp(s) === null)) {
    return null;
  } else {
    const st = stringDowncase(al_str(s));
    return (
      al_equal(st, "xa-asm") ||
      (al_equal(st, "xa-emit") || (al_equal(st, "xa-cmod-upd") || al_equal(st, "xa-fnctx-upd")))
    );
  }
}

/** Verify an S-expression operand list is nil-terminated before macro-expanding IR steps. */
export function xaAsmProperListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    return xaAsmProperListP(tail(xs));
  } else {
    return null;
  }
}

/** Lower one xa-asm step into a threaded xa-op0..3 call or pass through a valid xa-* helper. */
export function xaAsmStep(op: unknown): unknown {
  if ((symbolp(op) && (!(op === null)) && (!(al_eq(op, true))))) {
    if (al_truthy(xaAsmForbidNestedP(op))) {
      throw new Error(("xa-asm: nested macro step not allowed: " + al_str(op)));
    } else {
      return op;
    }
  } else if ((pairp(op) && al_truthy(xaAsmIsXaSymP(head(op))))) {
    if (al_truthy(xaAsmForbidNestedP(head(op)))) {
      throw new Error(("xa-asm: nested macro step not allowed: " + al_str(head(op))));
    } else {
      return op;
    }
  } else if ((pairp(op) && symbolp(head(op)) && al_truthy(xaAsmProperListP(tail(op))))) {
    const mn = stringDowncase(al_str(head(op)));
    const id = xaOpId(mn);
    const args = tail(op);
    const n = xaListLen(args);
    if (al_equal(n, 0n)) {
      return [sym("xa-op0"), id];
    } else if (al_equal(n, 1n)) {
      return [sym("xa-op1"), id, nth(0n, args)];
    } else if (al_equal(n, 2n)) {
      return [sym("xa-op2"), id, nth(0n, args), nth(1n, args)];
    } else if (al_equal(n, 3n)) {
      return [sym("xa-op3"), id, nth(0n, args), nth(1n, args), nth(2n, args)];
    } else {
      throw new Error(("xa-asm: invalid operand count for " + mn));
    }
  } else {
    throw new Error("xa-asm: invalid instruction form");
  }
}

/** Tail-recursively expand every step in an xa-asm body into a list of ->> pipeline forms. */
export function xaAsmStepsLoop(ops: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaAsmStepsLoop(tail(ops), cons(xaAsmStep(head(ops)), acc));
  }
}

/** Compile-time macro threading x86-64 IR instructions onto a reverse accumulator via ->>. */
// macro
export function xaAsm(acc: unknown, ...ops: readonly unknown[]): unknown {
  return cons(sym("->>"), cons(acc, xaAsmStepsLoop(ops, null)));
}

/** Lower one xa-emit step into an xa-cmod-emit call or pass through a valid xa-* module helper. */
export function xaEmitStep(op: unknown): unknown {
  if ((symbolp(op) && (!(op === null)) && (!(al_eq(op, true))))) {
    if (al_truthy(xaAsmForbidNestedP(op))) {
      throw new Error(("xa-emit: nested macro step not allowed: " + al_str(op)));
    } else {
      return op;
    }
  } else if ((pairp(op) && al_truthy(xaAsmIsXaSymP(head(op))))) {
    if (al_truthy(xaAsmForbidNestedP(head(op)))) {
      throw new Error(("xa-emit: nested macro step not allowed: " + al_str(head(op))));
    } else {
      return op;
    }
  } else if ((pairp(op) && symbolp(head(op)) && al_truthy(xaAsmProperListP(tail(op))))) {
    const mn = stringDowncase(al_str(head(op)));
    const id = xaOpId(mn);
    const args = tail(op);
    const n = xaListLen(args);
    if ((n > 4n)) {
      throw new Error(("xa-emit: invalid operand count for " + mn));
    } else {
      return [sym("xa-cmod-emit"), cons(sym("list"), cons(id, args))];
    }
  } else {
    throw new Error("xa-emit: invalid instruction form");
  }
}

/** Tail-recursively expand every step in an xa-emit body into a list of ->> pipeline forms. */
export function xaEmitStepsLoop(ops: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaEmitStepsLoop(tail(ops), cons(xaEmitStep(head(ops)), acc));
  }
}

/** Compile-time macro threading x86-64 IR instructions directly onto a compiler module state via ->>. */
// macro
export function xaEmit(mod: unknown, ...ops: readonly unknown[]): unknown {
  return cons(sym("->>"), cons(mod, xaEmitStepsLoop(ops, null)));
}

/** Linear membership test over small keyword, register, and label lists. */
export function xaSysMemq<A>(x: A, xs: readonly A[]): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), x)) {
    return true;
  } else {
    return xaSysMemq(x, tail(xs));
  }
}

/** Emit cnt pushes of rax (= tag 7 nil) to zero-initialize large GC root frames. */
export function xaRtProLoop(cnt: unknown, acc: unknown): unknown {
  if ((cnt <= 0n)) {
    return acc;
  } else {
    const buf = xaAsm(acc, push(0n));
    return xaRtProLoop((cnt - 1n), buf);
  }
}

/** Emit cnt compact push-imm 7 instructions to initialize small GC root slots to nil. */
export function xaRtProPush7Loop(cnt: unknown, acc: unknown): unknown {
  if ((cnt <= 0n)) {
    return acc;
  } else {
    const buf = xaAsm(acc, pushI(7n));
    return xaRtProPush7Loop((cnt - 1n), buf);
  }
}

/** Initialize extra GC-traced stack frame slots with tagged nil (7) using inline pushes or rax. */
export function xaRtProSlots(extra: unknown, acc: unknown): unknown {
  if ((extra <= 0n)) {
    return acc;
  } else if ((extra <= 4n)) {
    return xaRtProPush7Loop(extra, acc);
  } else {
    const buf = xaAsm(acc, movRi(0n, 7n));
    return xaRtProLoop(extra, buf);
  }
}

/**
 * Emit the standard Alien runtime GC-scannable frame prologue: push rbp, nslots tag, rbx/r14/r15, nil slots, and raw scratch.
 * A frame needing more GC slots than the walkers scan fails the compile (`xa-frame-slots-check`).
 */
export function xaRtProWith(nslots: unknown, rawb: unknown, acc: unknown): unknown {
  const _n = xaFrameSlotsCheck(nslots);
  const buf = xaAsm(acc, push(5n));
  const buf_2 = xaAsm(buf, movRr(5n, 4n));
  const buf_3 = xaAsm(buf_2, pushI(nslots));
  const buf_4 = xaAsm(buf_3, push(3n));
  const buf_5 = xaAsm(buf_4, push(14n));
  const buf_6 = xaAsm(buf_5, push(15n));
  const extra = (nslots - 3n);
  const buf_7 = xaRtProSlots(extra, buf_6);
  if ((rawb > 0n)) {
    return xaAsm(buf_7, subRi(4n, rawb));
  } else {
    return buf_7;
  }
}

/** Emit the standard Alien runtime frame epilogue restoring r15/r14/rbx/rsp/rbp and returning. */
export function xaRtEpiOnto(acc: unknown): unknown {
  return xaAsm(acc, movRm(15n, 5n, -32n), movRm(14n, 5n, -24n), movRm(3n, 5n, -16n), movRr(4n, 5n), pop(5n), ret());
}

/**
 * Emit a NUL-terminated 8-byte-aligned C string literal into .data under label lbl (shared by the
 * portable-runtime and AIR XAO data emitters).
 */
export function xaRtDataCstr(lbl: unknown, text: unknown, acc: unknown): unknown {
  return xaAsm(acc, label(lbl), ascii(text), zeroBytes(1n), align8());
}

/** Emit a byte-addressed C string without padding; callers must align any following tagged objects. */
export function xaRtDataPackedCstr(lbl: unknown, text: unknown, acc: unknown): unknown {
  return xaAsm(acc, label(lbl), ascii(text), zeroBytes(1n));
}

/** Emit a labeled 64-bit integer scalar word into .data. */
export function xaRtDataQ(lbl: unknown, val: unknown, acc: unknown): unknown {
  const buf = xaAsm(acc, label(lbl));
  return xaAsm(buf, quadData(val));
}

/**
 * Convert a 0-based local frame slot index to its negative rbp byte offset below the saved prologue registers
 * (shared by the buffer-based init/quote emitters).
 */
export function xaSlotOff(slot: bigint): bigint {
  const s8 = (slot * 8n);
  return (-40n - s8);
}

/**
 * Largest GC slot count a counted frame may declare in its `[fp-8]` header: the runtime GC stack walkers scan a frame
 * only while that header is below 65536, so the slots of a larger frame would never be traced or updated.
 */
export function xaFrameMaxSlots(): bigint {
  return 65535n;
}

/**
 * Return `nslots` when a counted frame of that many GC slots stays within `xa-frame-max-slots`; otherwise fail the
 * compile, since the GC would silently skip the whole frame and leave its objects stale after the first collection.
 */
export function xaFrameSlotsCheck(nslots: bigint): bigint {
  if ((nslots > xaFrameMaxSlots())) {
    throw new Error(("Frame error: a counted GC frame needs " + (al_str(nslots) + " slots, above the 65535 the GC stack walkers scan (nest quoted literals less deeply or split the function)")));
  } else {
    return nslots;
  }
}

/**
 * Highest init-frame GC slot a quoted `#(...)` literal may stage its elements in for one `rt_b_vec` call (16 KiB of
 * slots, half the 4096-slot sandbox frame cap). A literal whose `n` staging slots would end past it is built in place in
 * a heap vector instead (one slot), which keeps every startup init frame small and far below `xa-frame-max-slots`
 * however wide its quoted vectors are.
 */
export function xaInitQvecSlotBudget(): bigint {
  return 2048n;
}

/**
 * True when a quoted vector literal of `n` elements whose staging slots start at init-frame slot `slot` evaluates its
 * elements into consecutive GC slots for `rt_b_vec`; nil selects the in-place build (`rt_w2p_alloc_vec_nil`, then one
 * `rt_rem_slot` barrier store per element). Every x86-64 and AArch64 quote emitter and slot counter uses this test.
 */
export function xaInitQvecStagedP(slot: bigint, n: bigint): boolean {
  return al_bool((al_wrap((slot + n)) <= xaInitQvecSlotBudget()));
}

/**
 * Emits one static 40-byte first-class builtin closure descriptor (header 10272, entry label, arity, nenv=0, self=nil),
 * self-aligned to 8 bytes: its tagged value is address + 4, so an odd start after an unaligned record reads as tag 5.
 */
export function xaRtDataBclo(clbl: unknown, flbl: unknown, arity: unknown, acc: unknown): unknown {
  return xaAsm(acc, align8(), label(clbl), quadData(10272n), quadLabel(flbl), quadData(arity), quadData(0n), quadData(7n));
}

/** Pack an even-length list of 32-bit unsigned constants into little-endian 64-bit .data quad words. */
export function xaRtActEmitU32sOnto(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const w0 = head(xs);
    const w1 = nth(1n, xs);
    const q = ((w1 * 4294967296n) + w0);
    return xaRtActEmitU32sOnto(tail(tail(xs)), xaAsm(acc, quadData(q)));
  }
}

/** Return the 64 FIPS 180-4 SHA-256 round constants K[0..63]. */
export function xaRtActShaKList(): unknown {
  return [
    1116352408n,
    1899447441n,
    3049323471n,
    3921009573n,
    961987163n,
    1508970993n,
    2453635748n,
    2870763221n,
    3624381080n,
    310598401n,
    607225278n,
    1426881987n,
    1925078388n,
    2162078206n,
    2614888103n,
    3248222580n,
    3835390401n,
    4022224774n,
    264347078n,
    604807628n,
    770255983n,
    1249150122n,
    1555081692n,
    1996064986n,
    2554220882n,
    2821834349n,
    2952996808n,
    3210313671n,
    3336571891n,
    3584528711n,
    113926993n,
    338241895n,
    666307205n,
    773529912n,
    1294757372n,
    1396182291n,
    1695183700n,
    1986661051n,
    2177026350n,
    2456956037n,
    2730485921n,
    2820302411n,
    3259730800n,
    3345764771n,
    3516065817n,
    3600352804n,
    4094571909n,
    275423344n,
    430227734n,
    506948616n,
    659060556n,
    883997877n,
    958139571n,
    1322822218n,
    1537002063n,
    1747873779n,
    1955562222n,
    2024104815n,
    2227730452n,
    2361852424n,
    2428436474n,
    2756734187n,
    3204031479n,
    3329325298n
  ];
}

/**
 * Emit one 4-round Intel SHA-NI group g (0..15) with interleaved message schedule expansion.
 * Expects rsi=block64, r8=&K32[0], xmm1=STATE0[A,B,E,F], xmm2=STATE1[C,D,G,H], xmm8=SHUF_MASK,
 * xmm3..xmm6 preloaded & byte-swapped with W[0..15], and xmm11..xmm14 preloaded with K[0..3].
 * Places `pshufd xmm0, xmm0, 14` immediately after the first `sha256rnds2` to hide its latency behind msg2.
 */
export function xaRtActEmitShaniGroupOnto(g: unknown, acc: unknown): unknown {
  const m0 = (3n + (g & 3n));
  const m1 = (3n + ((g + 1n) & 3n));
  const m3 = (3n + ((g + 3n) & 3n));
  const koff = (g * 16n);
  const a2 = (
    (g < 4n)
      ? xaAsm(acc, movdqaXx(0n, (11n + g)), padddXx(0n, m0), sha256rnds2Xx(2n, 1n), pshufdXxi(0n, 0n, 14n))
      : xaAsm(acc, movdquXm(0n, 8n, koff), padddXx(0n, m0), sha256rnds2Xx(2n, 1n), pshufdXxi(0n, 0n, 14n))
  );
  const a3 = (
    ((g >= 3n) && (g <= 14n))
      ? xaAsm(a2, movdqaXx(7n, m0), palignrXxi(7n, m3, 4n), padddXx(m1, 7n), sha256msg2Xx(m1, m0))
      : a2
  );
  const a4 = (((g >= 1n) && (g <= 12n)) ? xaAsm(a3, sha256msg1Xx(m3, m0)) : a3);
  return xaAsm(a4, sha256rnds2Xx(1n, 2n));
}

/** Tail-recursively emit all 16 4-round SHA-NI groups (rounds 0..63). */
export function xaRtActEmitShaniGroupsLoop(g: unknown, acc: unknown): unknown {
  if ((g >= 16n)) {
    return acc;
  } else {
    return xaRtActEmitShaniGroupsLoop((g + 1n), xaRtActEmitShaniGroupOnto(g, acc));
  }
}

/**
 * Emit the shared 64-round SHA-NI block compression core: preloads all 4 message words W[0..15] up front,
 * saves initial STATE0/STATE1 in xmm9/xmm10, runs 16 4-round groups using preloaded K[0..3] in xmm11..xmm14,
 * and accumulates back into xmm1/xmm2. Preserves GPRs, xmm8, and xmm11..xmm14; clobbers xmm0, xmm3..7, xmm9..10.
 */
export function xaRtActEmitShani64roundsOnto(acc: unknown): unknown {
  const __th_1 = xaAsm(acc, movdquXm(3n, 6n, 0n), movdquXm(4n, 6n, 16n), movdquXm(5n, 6n, 32n), movdquXm(6n, 6n, 48n), pshufbXx(3n, 8n), pshufbXx(4n, 8n), pshufbXx(5n, 8n), pshufbXx(6n, 8n), movdqaXx(9n, 1n), movdqaXx(10n, 2n));
  const __th_2 = xaRtActEmitShaniGroupsLoop(0n, __th_1);
  const __th_3 = xaOp2("paddd-xx", 1n, 9n, __th_2);
  return xaOp2("paddd-xx", 2n, 10n, __th_3);
}

/** Return the 6-byte encoding of SSE4.2 `crc32 rax, qword ptr [rsi]` (F2 48 0F 38 F1 06). */
export function xaRtCrc32cQBytes(): unknown {
  return bytesConcat([bytesByte(242n), bytesByte(72n), bytesByte(15n), bytesByte(56n), bytesByte(241n), bytesByte(6n)]);
}

/** Return the 5-byte encoding of SSE4.2 `crc32 eax, byte ptr [rsi]` (F2 0F 38 F0 06). */
export function xaRtCrc32cBBytes(): unknown {
  return bytesConcat([bytesByte(242n), bytesByte(15n), bytesByte(56n), bytesByte(240n), bytesByte(6n)]);
}

/**
 * Emit the x86-64 SSE4.2 (+ optional PCLMULQDQ / AVX2+VPCLMULQDQ) CRC32C leaf `rt_crc32c_hw(rdi=seed_u32, rsi=ptr, rdx=len) -> rax=crc_u32`.
 * Frameless SysV nogc leaf; callers gate on `(rt_has_sse42 & 1) != 0` (`1`=SSE4.2, `3`=SSE4.2+PCLMUL, `7`=+VPCLMUL, `2`=SW).
 * Negative len runs `m4b_detect_sse42` and returns the flag stored.
 */
export function xaRtCrc32cHwOnto(acc: unknown): unknown {
  const a0 = xaAsm(acc, label("rt_crc32c_hw"), cmpRi(2n, 0n), jcc("l", ".Lrt_crc32c_hw_probe"), movRr32(0n, 7n), notR(0n), movRr32(0n, 0n));
  const a1 = xaRtCrc32cFastOnto(a0);
  return xaAsm(a1, label(".Lrt_crc32c_hw_1w"), cmpRi(2n, 8n), jcc("b", ".Lrt_crc32c_hw_tail"), label(".Lrt_crc32c_hw_q"), ascii(xaRtCrc32cQBytes()), addRi(6n, 8n), subRi(2n, 8n), cmpRi(2n, 8n), jcc("ae", ".Lrt_crc32c_hw_q"), label(".Lrt_crc32c_hw_tail"), cmpRi(2n, 0n), jcc("e", ".Lrt_crc32c_hw_done"), label(".Lrt_crc32c_hw_b"), ascii(xaRtCrc32cBBytes()), addRi(6n, 1n), subRi(2n, 1n), jcc("ne", ".Lrt_crc32c_hw_b"), label(".Lrt_crc32c_hw_done"), notR(0n), movRr32(0n, 0n), ret(), label(".Lrt_crc32c_hw_probe"), call("m4b_detect_sse42"), movRrip(0n, "rt_has_sse42"), ret(), xaRtCrc32cDetectOnto);
}

/**
 * Emit `m4b_detect_sse42()`, called by `m4b_detect_cpu_features`: sets `rt_has_sse42` to 1 when CPUID.1:ECX bit 20
 * (SSE4.2) is set and `ALIEN_NO_SSE42=1` is absent from the environment, else to 2 (portable CRC32C loop). Keeps rbx.
 */
export function xaRtCrc32cDetectOnto(acc: unknown): unknown {
  return xaAsm(acc, label("m4b_detect_sse42"), push(3n), movRi(0n, 1n), xorRr(1n, 1n), cpuid(), pop(3n), movRi(0n, 2n), testRi(1n, 1048576n), jcc("e", ".Lrt_sse42_store"), movRrip(8n, "rt_cli_envp"), cmpRi(8n, 0n), jcc("e", ".Lrt_sse42_set"), label(".Lrt_sse42_env_lp"), movRm(9n, 8n, 0n), cmpRi(9n, 0n), jcc("e", ".Lrt_sse42_set"), addRi(8n, 8n), leaRip(10n, ".Lrt_sse42_env_key"), movRi(11n, 15n), label(".Lrt_sse42_env_cmp"), cmpRi(11n, 0n), jcc("e", ".Lrt_sse42_env_hit"), movzxRm8(0n, 9n, 0n), movzxRm8(2n, 10n, 0n), cmpRr(0n, 2n), jcc("ne", ".Lrt_sse42_env_lp"), addRi(9n, 1n), addRi(10n, 1n), subRi(11n, 1n), jmp(".Lrt_sse42_env_cmp"), label(".Lrt_sse42_env_hit"), movzxRm8(0n, 9n, 0n), cmpRi(0n, 49n), jcc("ne", ".Lrt_sse42_env_lp"), movzxRm8(0n, 9n, 1n), cmpRi(0n, 0n), jcc("e", ".Lrt_sse42_no"), jmp(".Lrt_sse42_env_lp"), label(".Lrt_sse42_no"), movRi(0n, 2n), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_set"), movRi(0n, 1n), testRi(1n, 2n), jcc("e", ".Lrt_sse42_store"), movRi(0n, 3n), movRr(10n, 1n), andRi(10n, 402653184n), cmpRi(10n, 402653184n), jcc("ne", ".Lrt_sse42_store"), movRrip(8n, "rt_has_sse42"), testRi(8n, 8n), jcc("ne", ".Lrt_sse42_cap3_sticky"), movRrip(8n, "rt_cli_envp"), cmpRi(8n, 0n), jcc("e", ".Lrt_sse42_vpchk"), label(".Lrt_sse42_noavx_lp"), movRm(9n, 8n, 0n), cmpRi(9n, 0n), jcc("e", ".Lrt_sse42_vpchk"), addRi(8n, 8n), leaRip(10n, ".Lrt_sse42_noavx_key"), movRi(11n, 14n), label(".Lrt_sse42_noavx_cmp"), cmpRi(11n, 0n), jcc("e", ".Lrt_sse42_noavx_hit"), movzxRm8(0n, 9n, 0n), movzxRm8(2n, 10n, 0n), cmpRr(0n, 2n), jcc("ne", ".Lrt_sse42_noavx_lp"), addRi(9n, 1n), addRi(10n, 1n), subRi(11n, 1n), jmp(".Lrt_sse42_noavx_cmp"), label(".Lrt_sse42_noavx_hit"), movzxRm8(0n, 9n, 0n), cmpRi(0n, 49n), jcc("ne", ".Lrt_sse42_noavx_lp"), movzxRm8(0n, 9n, 1n), cmpRi(0n, 0n), jcc("e", ".Lrt_sse42_cap3"), jmp(".Lrt_sse42_noavx_lp"), label(".Lrt_sse42_cap3"), movRi(0n, 3n), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_vpchk"), push(3n), movRi(0n, 0n), cpuid(), cmpRi(0n, 7n), jcc("b", ".Lrt_sse42_novp"), xorRr(1n, 1n), xgetbv(), andRi(0n, 6n), cmpRi(0n, 6n), jcc("ne", ".Lrt_sse42_novp"), movRi(0n, 7n), xorRr(1n, 1n), cpuid(), testRi(3n, 32n), jcc("e", ".Lrt_sse42_novp"), testRi(1n, 1024n), jcc("e", ".Lrt_sse42_novp"), pop(3n), movRi(0n, 7n), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_novp"), pop(3n), movRi(0n, 3n), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_cap3_sticky"), movRi(0n, 11n), label(".Lrt_sse42_store"), movRipr("rt_has_sse42", 0n), ret(), label(".Lrt_sse42_env_key"), ascii("ALIEN_NO_SSE42="), label(".Lrt_sse42_noavx_key"), ascii("ALIEN_NO_AVX2="));
}

/**
 * Emit `rt_x64_detect_avx2_fma()` and `rt_x64_detect_avx512vl_dq()`: probe CPUID + OSXSAVE + XGETBV(0) + F16C + AVX2
 * and AVX-512F+DQ+VL for C-hosted `--out-obj`/`--lib`/ACR/Win64 binaries. Preserves rbx, rsi, rdi (SysV & Win64 safe).
 */
export function xaRtX64DetectAvx2Onto(acc: unknown): unknown {
  return xaAsm(acc, label("rt_x64_detect_avx2_fma"), push(3n), xorRr(0n, 0n), movRipr("rt_has_avx512vl_dq", 0n), cpuid(), movRr(8n, 0n), cmpRi(8n, 1n), jcc("b", ".Lrt_det_avx2_done"), movRi(0n, 1n), cpuid(), movRr(9n, 1n), movRr(10n, 9n), andRi(10n, 939524096n), cmpRi(10n, 939524096n), jcc("ne", ".Lrt_det_chk_avx2"), xorRr(1n, 1n), xgetbv(), andRi(0n, 6n), cmpRi(0n, 6n), jcc("ne", ".Lrt_det_avx2_done"), movRi(0n, 1n), movRipr("rt_has_f16c", 0n), label(".Lrt_det_chk_avx2"), cmpRi(8n, 7n), jcc("b", ".Lrt_det_avx2_done"), movRr(10n, 9n), andRi(10n, 402657280n), cmpRi(10n, 402657280n), jcc("ne", ".Lrt_det_avx2_done"), xorRr(1n, 1n), xgetbv(), andRi(0n, 6n), cmpRi(0n, 6n), jcc("ne", ".Lrt_det_avx2_done"), movRi(0n, 7n), xorRr(1n, 1n), cpuid(), testRi(3n, 32n), jcc("e", ".Lrt_det_avx2_done"), movRi(0n, 1n), movRipr("rt_has_avx2_fma", 0n), label(".Lrt_det_avx2_done"), pop(3n), ret(), label("rt_x64_detect_avx512vl_dq"), push(3n), movRrip(0n, "rt_has_avx2_fma"), cmpRi(0n, 0n), jcc("e", ".Lrt_det_a512_done"), movRi(0n, 7n), xorRr(1n, 1n), cpuid(), shrRi(3n, 16n), andRi(3n, 32771n), cmpRi(3n, 32771n), jcc("ne", ".Lrt_det_a512_done"), xorRr(1n, 1n), xgetbv(), andRi(0n, 230n), cmpRi(0n, 230n), jcc("ne", ".Lrt_det_a512_done"), movRi(0n, 1n), movRipr("rt_has_avx512vl_dq", 0n), label(".Lrt_det_a512_done"), pop(3n), ret());
}

/** Compare two equal-length strings right-to-left so label suffixes (e.g. .L123) diverge immediately. */
export function xaStrCmpRev(s1: string, s2: string, idx: bigint): bigint {
  if ((idx < 0n)) {
    return 0n;
  } else {
    const c1 = al_at(s1, idx);
    const c2 = al_at(s2, idx);
    if ((c1 < c2)) {
      return -1n;
    } else if ((c1 > c2)) {
      return 1n;
    } else {
      return xaStrCmpRev(s1, s2, al_wrap((idx - 1n)));
    }
  }
}

/** Fast length-first, reverse-byte string comparator providing a total order for AVL symbol trees. */
export function xaStrCmp(s1: string, s2: string): bigint {
  if (al_equal(s1, s2)) {
    return 0n;
  } else {
    const l1 = al_len(s1);
    const l2 = al_len(s2);
    if ((l1 < l2)) {
      return -1n;
    } else if ((l1 > l2)) {
      return 1n;
    } else {
      return xaStrCmpRev(s1, s2, al_wrap((l1 - 1n)));
    }
  }
}

/** Return the greater of two numbers (used for AVL subtree height maintenance). */
export function xaMax2(x: unknown, y: unknown): unknown {
  if ((x > y)) {
    return x;
  } else {
    return y;
  }
}

/** Insert or update a key-value entry in an immutable Stage-0 AVL map. */
export function xaAvlPut(k: unknown, v: unknown, tr: unknown): unknown {
  return mapPut(((tr === null) ? new Map() : tr), k, v);
}

/** Look up a string key in an AVL tree, returning (t . val) if present or nil if absent. */
export function xaAvlGet(k: unknown, tr: unknown): unknown {
  if ((tr === null)) {
    return null;
  } else {
    const v = (tr.get(k) ?? null);
    if ((v === null)) {
      if (tr.has(k)) {
        return cons(true, null);
      } else {
        return null;
      }
    } else {
      return cons(true, v);
    }
  }
}

/** Look up a key in a hash-map symbol table, returning (t . val) to disambiguate stored nil from absent. */
export function xaSbGet(s: unknown, sb: unknown): unknown {
  if ((sb === null)) {
    return null;
  } else {
    const v = (sb.get(s) ?? null);
    if ((v === null)) {
      if (sb.has(s)) {
        return cons(true, null);
      } else {
        return null;
      }
    } else {
      return cons(true, v);
    }
  }
}

/** Insert or update a key in a hash-map symbol table, lazily allocating the map when nil. */
export function xaSbPut(s: unknown, v: unknown, sb: unknown): unknown {
  return mapPut(((sb === null) ? new Map() : sb), s, v);
}

/**
 * Non-consing lookup: returns the stored value directly (nil if absent).
 * ONLY use on maps whose stored values are never nil (else absent vs nil is ambiguous).
 */
export function xaSbGetVal(s: unknown, sb: unknown): unknown {
  if ((sb === null)) {
    return null;
  } else {
    return (sb.get(s) ?? null);
  }
}

/** Non-consing membership test. */
export function xaSbHasP(s: unknown, sb: unknown): unknown {
  if ((sb === null)) {
    return null;
  } else {
    return al_bool(sb.has(s));
  }
}

/** Record a label's address/entry in the assembler label map, lazily creating the map if nil. */
export function xaLblPut(lbl: unknown, v: unknown, ltbl: unknown): unknown {
  return mapPut(((ltbl === null) ? new Map() : ltbl), lbl, v);
}

/** Map x86-64 GPR number 0..15 to its 64-bit Intel/GAS register name (rax..r15). */
export function xaRegName(r: bigint): string {
  switch (r) {
    case 0n:
    {
      return "rax";
    }
    case 1n:
    {
      return "rcx";
    }
    case 2n:
    {
      return "rdx";
    }
    case 3n:
    {
      return "rbx";
    }
    case 4n:
    {
      return "rsp";
    }
    case 5n:
    {
      return "rbp";
    }
    case 6n:
    {
      return "rsi";
    }
    case 7n:
    {
      return "rdi";
    }
    case 8n:
    {
      return "r8";
    }
    case 9n:
    {
      return "r9";
    }
    case 10n:
    {
      return "r10";
    }
    case 11n:
    {
      return "r11";
    }
    case 12n:
    {
      return "r12";
    }
    case 13n:
    {
      return "r13";
    }
    case 14n:
    {
      return "r14";
    }
    default:
    {
      return "r15";
    }
  }
}

/** Map x86-64 GPR number 0..15 to its low 8-bit register name (al..r15b). */
export function xaReg8Name(r: bigint): string {
  switch (r) {
    case 0n:
    {
      return "al";
    }
    case 1n:
    {
      return "cl";
    }
    case 2n:
    {
      return "dl";
    }
    case 3n:
    {
      return "bl";
    }
    case 4n:
    {
      return "spl";
    }
    case 5n:
    {
      return "bpl";
    }
    case 6n:
    {
      return "sil";
    }
    case 7n:
    {
      return "dil";
    }
    case 8n:
    {
      return "r8b";
    }
    case 9n:
    {
      return "r9b";
    }
    case 10n:
    {
      return "r10b";
    }
    case 11n:
    {
      return "r11b";
    }
    case 12n:
    {
      return "r12b";
    }
    case 13n:
    {
      return "r13b";
    }
    case 14n:
    {
      return "r14b";
    }
    default:
    {
      return "r15b";
    }
  }
}

/** Map x86-64 GPR number 0..15 to its 32-bit register name (eax..r15d). */
export function xaReg32Name(r: bigint): string {
  switch (r) {
    case 0n:
    {
      return "eax";
    }
    case 1n:
    {
      return "ecx";
    }
    case 2n:
    {
      return "edx";
    }
    case 3n:
    {
      return "ebx";
    }
    case 4n:
    {
      return "esp";
    }
    case 5n:
    {
      return "ebp";
    }
    case 6n:
    {
      return "esi";
    }
    case 7n:
    {
      return "edi";
    }
    case 8n:
    {
      return "r8d";
    }
    case 9n:
    {
      return "r9d";
    }
    case 10n:
    {
      return "r10d";
    }
    case 11n:
    {
      return "r11d";
    }
    case 12n:
    {
      return "r12d";
    }
    case 13n:
    {
      return "r13d";
    }
    case 14n:
    {
      return "r14d";
    }
    default:
    {
      return "r15d";
    }
  }
}

/** Map x86-64 GPR number 0..15 to its 16-bit register name (ax..r15w). */
export function xaReg16Name(r: bigint): string {
  switch (r) {
    case 0n:
    {
      return "ax";
    }
    case 1n:
    {
      return "cx";
    }
    case 2n:
    {
      return "dx";
    }
    case 3n:
    {
      return "bx";
    }
    case 4n:
    {
      return "sp";
    }
    case 5n:
    {
      return "bp";
    }
    case 6n:
    {
      return "si";
    }
    case 7n:
    {
      return "di";
    }
    case 8n:
    {
      return "r8w";
    }
    case 9n:
    {
      return "r9w";
    }
    case 10n:
    {
      return "r10w";
    }
    case 11n:
    {
      return "r11w";
    }
    case 12n:
    {
      return "r12w";
    }
    case 13n:
    {
      return "r13w";
    }
    case 14n:
    {
      return "r14w";
    }
    default:
    {
      return "r15w";
    }
  }
}

/** Format an XMM vector register index as its Intel/GAS name (xmm0..xmm15). */
export function xaXmmName(r: bigint): string {
  return ("xmm" + al_str(r));
}

/** Format a YMM AVX register index as its Intel/GAS name (ymm0..ymm15). */
export function xaYmmName(r: bigint): string {
  return ("ymm" + al_str(r));
}

/** Map a canonical x86-64 condition-code mnemonic (o/no/b/ae/e/ne/be/a/s/ns/l/ge/le/g) to its 4-bit opcode nibble 0..15; fail closed on any other string. */
export function xaCcCode(cc: string): bigint {
  if ((al_len(cc) === 0n)) {
    throw new Error("xa-cc-code: empty condition code");
  } else {
    switch (al_at(cc, 0n)) {
      case 110n:
      {
        if (al_equal(cc, "ne")) {
          return 5n;
        } else if (al_equal(cc, "no")) {
          return 1n;
        } else if (al_equal(cc, "ns")) {
          return 9n;
        } else {
          throw new Error(("xa-cc-code: unknown condition code: " + cc));
        }
      }
      case 101n:
      {
        if (al_equal(cc, "e")) {
          return 4n;
        } else {
          throw new Error(("xa-cc-code: unknown condition code: " + cc));
        }
      }
      case 108n:
      {
        if (al_equal(cc, "l")) {
          return 12n;
        } else if (al_equal(cc, "le")) {
          return 14n;
        } else {
          throw new Error(("xa-cc-code: unknown condition code: " + cc));
        }
      }
      case 103n:
      {
        if (al_equal(cc, "g")) {
          return 15n;
        } else if (al_equal(cc, "ge")) {
          return 13n;
        } else {
          throw new Error(("xa-cc-code: unknown condition code: " + cc));
        }
      }
      case 97n:
      {
        if (al_equal(cc, "a")) {
          return 7n;
        } else if (al_equal(cc, "ae")) {
          return 3n;
        } else {
          throw new Error(("xa-cc-code: unknown condition code: " + cc));
        }
      }
      case 98n:
      {
        if (al_equal(cc, "b")) {
          return 2n;
        } else if (al_equal(cc, "be")) {
          return 6n;
        } else {
          throw new Error(("xa-cc-code: unknown condition code: " + cc));
        }
      }
      case 111n:
      {
        if (al_equal(cc, "o")) {
          return 0n;
        } else {
          throw new Error(("xa-cc-code: unknown condition code: " + cc));
        }
      }
      case 115n:
      {
        if (al_equal(cc, "s")) {
          return 8n;
        } else {
          throw new Error(("xa-cc-code: unknown condition code: " + cc));
        }
      }
      default:
      {
        throw new Error(("xa-cc-code: unknown condition code: " + cc));
      }
    }
  }
}

/** Format the low 8 bits of an integer as a two-character lowercase hex string via table slice. */
export function xaHexByte(b: bigint): string {
  const u = (b & 255n);
  const off = al_wrap((u << 1n));
  return al_sub("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7c8c9cacbcccdcecfd0d1d2d3d4d5d6d7d8d9dadbdcdddedfe0e1e2e3e4e5e6e7e8e9eaebecedeeeff0f1f2f3f4f5f6f7f8f9fafbfcfdfeff", off, al_wrap((off + 2n)));
}

/** Build a hex string of cnt zero bytes using 8-byte chunks for fast padding. */
export function xaHexZerosLoop(cnt: bigint, acc: XaIrStrList): string {
  if ((cnt <= 0n)) {
    return xaJoinRev(acc);
  } else if ((cnt >= 8n)) {
    return xaHexZerosLoop(al_wrap((cnt - 8n)), cons("0000000000000000", acc));
  } else {
    return xaHexZerosLoop(al_wrap((cnt - 1n)), cons("00", acc));
  }
}

/** Tail-recursively hex-encode bytes of an ASCII/raw string slice into a chunk accumulator. */
export function xaHexStrLoop(s: string, idx: bigint, lim: bigint, acc: XaIrStrList): string {
  if ((idx >= lim)) {
    return xaJoinRev(acc);
  } else {
    const cc = al_at(s, idx);
    return xaHexStrLoop(s, al_wrap((idx + 1n)), lim, cons(xaHexByte(cc), acc));
  }
}

/** Encode a raw byte string into lowercase hex for ELF hex output. */
export function xaHexAscii(s: string): string {
  return xaHexStrLoop(s, 0n, al_len(s), null);
}

/** Pack 1 machine-code byte into a tagged fixnum chunk (byte count 1 in bits 56..63). */
export function xaPk1(b0: bigint): bigint {
  return (72057594037927936n | (b0 & 255n));
}

/** Pack 2 machine-code bytes little-endian into a single fixnum chunk (length 2 in high byte). */
export function xaPk2(b0: bigint, b1: bigint): bigint {
  return (144115188075855872n | ((b0 & 255n) | al_wrap(((b1 & 255n) << 8n))));
}

/** Pack 3 machine-code bytes little-endian into a single fixnum chunk (length 3 in high byte). */
export function xaPk3(b0: bigint, b1: bigint, b2: bigint): bigint {
  return (216172782113783808n | ((b0 & 255n) | (al_wrap(((b1 & 255n) << 8n)) | al_wrap(((b2 & 255n) << 16n)))));
}

/** Pack 4 machine-code bytes little-endian into a single fixnum chunk (length 4 in high byte). */
export function xaPk4(b0: bigint, b1: bigint, b2: bigint, b3: bigint): bigint {
  return (288230376151711744n | ((b0 & 255n) | (al_wrap(((b1 & 255n) << 8n)) | (al_wrap(((b2 & 255n) << 16n)) | al_wrap(((b3 & 255n) << 24n))))));
}

/** Pack 5 machine-code bytes little-endian into a single fixnum chunk (length 5 in high byte). */
export function xaPk5(b0: bigint, b1: bigint, b2: bigint, b3: bigint, b4: bigint): bigint {
  return (360287970189639680n | ((b0 & 255n) | (al_wrap(((b1 & 255n) << 8n)) | (al_wrap(((b2 & 255n) << 16n)) | (al_wrap(((b3 & 255n) << 24n)) | al_wrap(((b4 & 255n) << 32n)))))));
}

/** Pack 6 machine-code bytes little-endian into a single fixnum chunk (length 6 in high byte). */
export function xaPk6(b0: bigint, b1: bigint, b2: bigint, b3: bigint, b4: bigint, b5: bigint): bigint {
  return (432345564227567616n | ((b0 & 255n) | (al_wrap(((b1 & 255n) << 8n)) | (al_wrap(((b2 & 255n) << 16n)) | (al_wrap(((b3 & 255n) << 24n)) | (al_wrap(((b4 & 255n) << 32n)) | al_wrap(((b5 & 255n) << 40n))))))));
}

/** Pack a little-endian 32-bit word into a 4-byte fixnum chunk (length 4 in bits 56..63). */
export function xaPkU32(n: bigint): bigint {
  return (288230376151711744n | (n & 4294967295n));
}

/** Pack 1 prefix/opcode byte followed by a little-endian 32-bit word into a 5-byte fixnum chunk. */
export function xaPk1U32(b0: bigint, n: bigint): bigint {
  return (360287970189639680n | ((b0 & 255n) | al_wrap(((n & 4294967295n) << 8n))));
}

/** Pack 2 prefix/opcode bytes followed by a little-endian 32-bit word into a 6-byte fixnum chunk. */
export function xaPk2U32(b0: bigint, b1: bigint, n: bigint): bigint {
  return (432345564227567616n | ((b0 & 255n) | (al_wrap(((b1 & 255n) << 8n)) | al_wrap(((n & 4294967295n) << 16n)))));
}

/** Pack 3 prefix/opcode/ModRM bytes followed by a little-endian 32-bit word into a 7-byte fixnum chunk. */
export function xaPk3U32(b0: bigint, b1: bigint, b2: bigint, n: bigint): bigint {
  return (504403158265495552n | ((b0 & 255n) | (al_wrap(((b1 & 255n) << 8n)) | (al_wrap(((b2 & 255n) << 16n)) | al_wrap(((n & 4294967295n) << 24n))))));
}

/** Emit a 64-bit little-endian integer as two 4-byte packed chunks onto the raw byte stream. */
export function xaPushU64Raw(n: unknown, acc: unknown): unknown {
  if (((n >= 0n) && (n <= 1152921504606846975n))) {
    const lo = (n & 4294967295n);
    const hi = (n >> 32n);
    return cons(xaPkU32(hi), cons(xaPkU32(lo), acc));
  } else {
    const lo = al_mod(n, 4294967296n);
    const diff = (n - lo);
    const q = al_div(diff, 4294967296n);
    const hi = al_mod(q, 4294967296n);
    const a1 = cons(xaPkU32(lo), acc);
    return cons(xaPkU32(hi), a1);
  }
}

/**
 * Emit cnt bytes of NOP alignment padding as few instructions using Intel/AMD/GAS canonical 1..10-byte forms
 * (66 90 for 2B, 0F 1F /0 for 3..10B) pre-packed into fixnum chunks so fall-through paths decode fast.
 */
export function xaPushNopsRaw(cnt: unknown, acc: unknown): unknown {
  if ((cnt <= 0n)) {
    return acc;
  } else if ((cnt >= 10n)) {
    return xaPushNopsRaw(al_wrap((cnt - 10n)), cons(288230376151711744n, cons(432346131684339302n, acc)));
  } else {
    switch (cnt) {
      case 9n:
      {
        return cons(288230376151711744n, cons(360287972406267750n, acc));
      }
      case 8n:
      {
        return cons(288230376151711744n, cons(288230376160370447n, acc));
      }
      case 7n:
      {
        return cons(504403158273892111n, acc);
      }
      case 6n:
      {
        return cons(432345565370453862n, acc);
      }
      case 5n:
      {
        return cons(360287970194104079n, acc);
      }
      case 4n:
      {
        return cons(288230376155913999n, acc);
      }
      case 3n:
      {
        return cons(216172782113791759n, acc);
      }
      case 2n:
      {
        return cons(144115188075892838n, acc);
      }
      default:
      {
        return cons(72057594037928080n, acc);
      }
    }
  }
}

/** Test whether an integer fits in unsigned 32-bit range [0, 2^32 - 1] (enables shorter mov r32, imm32). */
export function xaU32Fits(n: unknown): unknown {
  return (al_bool((n >= 0n)) && al_bool((n <= 4294967295n)));
}

/** Test whether an integer fits in signed 32-bit range [-2^31, 2^31 - 1]. */
export function xaI32Fits(n: unknown): unknown {
  return (al_bool((n >= -2147483648n)) && al_bool((n <= 2147483647n)));
}

/** Assert that a displacement, immediate, or branch offset fits in signed 32-bit range. */
export function xaChkI32(n: unknown, ctx: unknown): unknown {
  if (al_truthy(xaI32Fits(n))) {
    return n;
  } else {
    throw new Error(("32-bit immediate/disp/rel out of range: " + ctx));
  }
}

/** Test whether a displacement, immediate, or short-branch offset fits in signed 8-bit [-128, 127]. */
export function xaI8Fits(n: bigint): boolean {
  return (al_bool((n >= -128n)) && al_bool((n <= 127n)));
}

/** Return 1 if register index is extended (r8..r15 / xmm8..xmm15), else 0 for REX/VEX encoding. */
export function xaRegHi(r: bigint): bigint {
  if ((r >= 8n)) {
    return 1n;
  } else {
    return 0n;
  }
}

/** Extract the low 3-bit hardware register encoding field (0..7). */
export function xaRegLo(r: bigint): bigint {
  return (r & 7n);
}

/** Compose an x86-64 REX prefix byte (0x40 | W<<3 | R<<2 | X<<1 | B). */
export function xaRex(w: bigint, r: bigint, x: bigint, b: bigint): bigint {
  return (64n | (al_wrap((w << 3n)) | (al_wrap((r << 2n)) | (al_wrap((x << 1n)) | b))));
}

/** Encodes a 64-bit x86-64 REX.W (`0x48`) prefix byte with `R` and `B` high-register bits and `X=0`. */
export function xaRexW1(rhi: bigint, bhi: bigint): bigint {
  return (72n | (al_wrap((rhi << 2n)) | bhi));
}

/** Encodes a 64-bit REX.W (`0x48`) prefix byte with only the `B` register-extension bit set. */
export function xaRexB(bhi: bigint): bigint {
  return (72n | bhi);
}

/** Compose an x86-64 ModR/M byte (mod<<6 | reg<<3 | rm). */
export function xaModrm(m: bigint, reg: bigint, rm: bigint): bigint {
  return (al_wrap((m << 6n)) | (al_wrap((reg << 3n)) | rm));
}

/**
 * O1 streaming peephole emitter: folds push/pop, jmp-to-next-label, redundant movs, and dead imm loads.
 * It has no lookahead, so only flag-preserving shifts by 0 are dropped here (never `add/sub/or/xor r, 0`).
 */
export function xaPeepEmit(ins: unknown, acc: unknown): unknown {
  const op2 = head(ins);
  if ((acc === null)) {
    switch (op2) {
      case 1n:
      case 94n:
      {
        if ((head(tail(ins)) === head(tail(tail(ins))))) {
          return acc;
        } else {
          return cons(ins, acc);
        }
      }
      case 34n:
      case 35n:
      case 36n:
      {
        if (al_equal(head(tail(tail(ins))), 0n)) {
          return acc;
        } else {
          return cons(ins, acc);
        }
      }
      default:
      {
        return cons(ins, acc);
      }
    }
  } else {
    const prev = head(acc);
    const op1 = head(prev);
    switch (op2) {
      case 0n:
      {
        if ((((op1 === 7n) || (op1 === 8n)) && al_equal(head(tail(prev)), head(tail(ins))))) {
          return cons(ins, tail(acc));
        } else {
          return cons(ins, acc);
        }
      }
      case 1n:
      {
        if ((head(tail(ins)) === head(tail(tail(ins))))) {
          return acc;
        } else if ((op1 === 1n)) {
          return xaPeepFoldMovmov(prev, ins, acc);
        } else if (((op1 === 4n) && (head(tail(prev)) === head(tail(ins))))) {
          return xaPeepEmit(ins, tail(acc));
        } else {
          return cons(ins, acc);
        }
      }
      case 2n:
      {
        if (((op1 === 3n) &&
          (head(tail(prev)) === 5n) &&
          (head(tail(tail(ins))) === 5n) &&
          (head(tail(tail(prev))) === head(tail(tail(tail(ins))))))) {
          return xaPeepFoldPp(head(tail(tail(tail(prev)))), head(tail(ins)), acc);
        } else if (((op1 === 2n) &&
          (head(tail(prev)) === head(tail(ins))) &&
          (head(tail(tail(prev))) === head(tail(tail(ins)))) &&
          (head(tail(tail(tail(prev)))) === head(tail(tail(tail(ins))))) &&
          (!(head(tail(prev)) === head(tail(tail(prev))))))) {
          return acc;
        } else {
          if ((head(tail(tail(ins))) === 5n)) {
            const fw = xaPeepFwdStoreload2(ins, acc);
            if ((fw === null)) {
              return cons(ins, acc);
            } else {
              return fw;
            }
          } else {
            return cons(ins, acc);
          }
        }
      }
      case 4n:
      {
        if ((((op1 === 4n) || (op1 === 1n)) && (head(tail(prev)) === head(tail(ins))))) {
          return xaPeepEmit(ins, tail(acc));
        } else {
          return cons(ins, acc);
        }
      }
      case 34n:
      case 35n:
      case 36n:
      {
        if (al_equal(head(tail(tail(ins))), 0n)) {
          return acc;
        } else {
          return cons(ins, acc);
        }
      }
      case 19n:
      {
        if ((op1 === 18n)) {
          return xaPeepFoldPp(head(tail(prev)), head(tail(ins)), tail(acc));
        } else {
          return cons(ins, acc);
        }
      }
      case 79n:
      {
        if (((op1 === 79n) &&
          (head(tail(prev)) === head(tail(ins))) &&
          (head(tail(tail(prev))) === head(tail(tail(ins)))))) {
          return acc;
        } else {
          return cons(ins, acc);
        }
      }
      case 80n:
      {
        if ((((op1 === 79n) &&
            (head(tail(prev)) === head(tail(tail(ins)))) &&
            (head(tail(tail(prev))) === head(tail(ins)))) ||
          ((op1 === 80n) &&
            (head(tail(prev)) === head(tail(ins))) &&
            (head(tail(tail(prev))) === head(tail(tail(ins))))))) {
          return acc;
        } else {
          return cons(ins, acc);
        }
      }
      case 94n:
      {
        if ((head(tail(ins)) === head(tail(tail(ins))))) {
          return acc;
        } else if (((op1 === 94n) &&
          (((head(tail(prev)) === head(tail(tail(ins)))) && (head(tail(tail(prev))) === head(tail(ins)))) ||
            ((head(tail(prev)) === head(tail(ins))) && (head(tail(tail(prev))) === head(tail(tail(ins)))))))) {
          return acc;
        } else {
          return cons(ins, acc);
        }
      }
      default:
      {
        return cons(ins, acc);
      }
    }
  }
}

/** O1 peephole rule canceling back-to-back inverse or overwritten mov-rr pairs. */
export function xaPeepFoldMovmov(prev: unknown, ins: unknown, acc: unknown): unknown {
  const p1 = head(tail(prev));
  const p2 = head(tail(tail(prev)));
  const i1 = head(tail(ins));
  const i2 = head(tail(tail(ins)));
  if (((p1 === i2) && (p2 === i1))) {
    return acc;
  } else if ((p1 === i1)) {
    if ((p2 === i2)) {
      return acc;
    } else if ((!(i2 === i1))) {
      return xaPeepEmit(ins, tail(acc));
    } else {
      return cons(ins, acc);
    }
  } else {
    return cons(ins, acc);
  }
}

/** Fold push src; pop dst into nothing (same reg) or mov-rr dst, src during O1 peephole. */
export function xaPeepFoldPp(src: unknown, dst: unknown, acc: unknown): unknown {
  if ((src === dst)) {
    return acc;
  } else {
    return xaPeepEmit([1n, dst, src], acc);
  }
}

/**
 * Detect flag-preserving no-op IR instructions (self-moves, shifts by 0) to drop anywhere. `add/sub/or/xor r, 0`
 * are NOT listed: they rewrite ZF/SF/PF/CF/OF, so they may only be elided when the next real instruction kills EFLAGS.
 */
export function xaPeepNopP(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    case 94n:
    {
      return al_bool((nth(1n, ins) === nth(2n, ins)));
    }
    case 34n:
    case 35n:
    case 36n:
    {
      return al_equal(nth(2n, ins), 0n);
    }
    default:
    {
      return null;
    }
  }
}

/** Tail-recursively drive the O1 peephole pass over an IR stream; returns `'xa-need-norm` if symbolic opcodes appear. */
export function xaPeepLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const i1 = head(xs);
    const r1 = tail(xs);
    const op = head(i1);
    switch (op) {
      case 0n:
      case 1n:
      case 2n:
      case 4n:
      case 19n:
      case 79n:
      case 80n:
      case 94n:
      {
        return xaPeepLoop(r1, xaPeepEmit(i1, acc));
      }
      case 34n:
      case 35n:
      case 36n:
      {
        if (al_equal(nth(2n, i1), 0n)) {
          return xaPeepLoop(r1, acc);
        } else {
          return xaPeepLoop(r1, cons(i1, acc));
        }
      }
      case 11n:
      case 12n:
      case 32n:
      case 33n:
      {
        if ((al_equal(nth(2n, i1), 0n) && al_truthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(r1))))) {
          return xaPeepLoop(r1, acc);
        } else {
          return xaPeepLoop(r1, cons(i1, acc));
        }
      }
      default:
      {
        if (numberp(op)) {
          return xaPeepLoop(r1, cons(i1, acc));
        } else {
          return sym("xa-need-norm");
        }
      }
    }
  }
}

/**
 * Run the O1 peephole optimizer over an instruction list, normalizing symbolic opcodes lazily on demand (`-g`
 * statement labels are kept out of its way by `xa-dws-peep`).
 */
export function xaPeephole(insts: unknown): unknown {
  if (al_truthy(xaDwsIrMarkedP(insts))) {
    return xaDwsPeep(insts, null);
  } else {
    const res = xaPeepLoop(insts, null);
    if (al_eq(res, sym("xa-need-norm"))) {
      return xaPeepLoop(xaNormInstsLoop(insts, null), null);
    } else {
      return res;
    }
  }
}

/** Test whether an instruction is a direct jmp or jcc targeting a specific label. */
export function xaO2BranchToP(ins: unknown, lbl: unknown): unknown {
  const op = head(ins);
  if (((op === 7n) || (op === 8n))) {
    return al_equal(nth(1n, ins), lbl);
  } else if (((op === 5n) || (op === 6n))) {
    return al_equal(nth(2n, ins), lbl);
  } else {
    return null;
  }
}

/** Test whether an instruction unconditionally overwrites a register without reading it first. */
export function xaO2OverwritesRegP(ins: unknown, reg: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 4n:
    case 16n:
    {
      return al_bool((nth(1n, ins) === reg));
    }
    case 1n:
    case 2n:
    case 14n:
    {
      return (al_bool((nth(1n, ins) === reg)) && al_bool((!(nth(2n, ins) === reg))));
    }
    default:
    {
      return null;
    }
  }
}

/** Advance past consecutive numeric label definitions to inspect the first real instruction at that address. */
export function xaO2SkipLabels(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_eq(head(head(xs)), 0n)) {
    return xaO2SkipLabels(tail(xs));
  } else {
    return xs;
  }
}

/** Promote a small jump-threading alist to a hash map when more than 8 labels are recorded. */
export function xaO2FwdAlistToMap(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const e = head(xs);
    return xaO2FwdAlistToMap(tail(xs), mapPut(m, head(e), tail(e)));
  }
}

/** Insert a label -> forward-target entry into the O2 jump-threading table (alist for <=8 entries, hash map above). */
export function xaO2FwdPut(lbl: unknown, val: unknown, tbl: unknown, cnt: unknown): unknown {
  if ((cnt < 8n)) {
    return cons(cons(lbl, val), tbl);
  } else if ((cnt === 8n)) {
    return mapPut(xaO2FwdAlistToMap(reverse(tbl), new Map()), lbl, val);
  } else {
    return mapPut(tbl, lbl, val);
  }
}

/**
 * Build the O2 jump-threading table mapping labels that land directly on jmp or ret to their targets;
 * returns `'xa-need-norm` if any symbolic (non-numeric) opcode is encountered.
 */
export function xaO2BuildFwdLoop(xs: unknown, tbl: unknown, cnt: unknown): unknown {
  if ((xs === null)) {
    return tbl;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_eq(op, 0n)) {
      const nxt = xaO2SkipLabels(tail(xs));
      if ((nxt === null)) {
        return xaO2BuildFwdLoop(tail(xs), tbl, cnt);
      } else {
        const lbl = nth(1n, ins);
        const ni = head(nxt);
        const nop = head(ni);
        if ((!numberp(nop))) {
          return sym("xa-need-norm");
        } else if (((nop === 7n) || (nop === 8n))) {
          const dst = nth(1n, ni);
          if ((!(al_equal(lbl, dst)))) {
            return xaO2BuildFwdLoop(tail(xs), xaO2FwdPut(lbl, cons(1n, dst), tbl, cnt), al_wrap((cnt + 1n)));
          } else {
            return xaO2BuildFwdLoop(tail(xs), tbl, cnt);
          }
        } else if ((nop === 21n)) {
          return xaO2BuildFwdLoop(tail(xs), xaO2FwdPut(lbl, cons(2n, true), tbl, cnt), al_wrap((cnt + 1n)));
        } else {
          return xaO2BuildFwdLoop(tail(xs), tbl, cnt);
        }
      }
    } else if (numberp(op)) {
      return xaO2BuildFwdLoop(tail(xs), tbl, cnt);
    } else {
      return sym("xa-need-norm");
    }
  }
}

/** Chase up to hops entries in the O2 jump-threading table, collapsing jump chains and jmp-to-ret. */
export function xaO2ResolveLbl(lbl: unknown, ftbl: unknown, hops: unknown, isjmp: unknown): unknown {
  if ((hops <= 0n)) {
    return cons(1n, lbl);
  } else {
    const ent = xaLblGetVal(lbl, ftbl);
    if ((ent === null)) {
      return cons(1n, lbl);
    } else if ((head(ent) === 2n)) {
      if (al_truthy(isjmp)) {
        return cons(2n, true);
      } else {
        return cons(1n, lbl);
      }
    } else {
      const dst = tail(ent);
      if (al_equal(dst, lbl)) {
        return cons(1n, lbl);
      } else {
        return xaO2ResolveLbl(dst, ftbl, al_wrap((hops - 1n)), isjmp);
      }
    }
  }
}

/** Rewrite jmp/jcc targets through the O2 jump-threading table (converting jmp-to-ret into ret). */
export function xaO2ThreadInst(ins: unknown, ftbl: unknown): unknown {
  if ((ftbl === null)) {
    return ins;
  } else {
    const op = head(ins);
    if (((op === 7n) || (op === 8n))) {
      const lbl = nth(1n, ins);
      const res = xaO2ResolveLbl(lbl, ftbl, 4n, true);
      if ((head(res) === 2n)) {
        return [21n];
      } else if ((!(al_equal(tail(res), lbl)))) {
        return [7n, tail(res)];
      } else {
        return ins;
      }
    } else if (((op === 5n) || (op === 6n))) {
      const lbl = nth(2n, ins);
      const res = xaO2ResolveLbl(lbl, ftbl, 4n, null);
      if ((!(al_equal(tail(res), lbl)))) {
        return [5n, nth(1n, ins), tail(res)];
      } else {
        return ins;
      }
    } else {
      return ins;
    }
  }
}

/**
 * Register-only instruction (no store, call, branch, label or implicit register) that a stack-slot reload may be
 * forwarded across: returns its destination register, -1 if it writes only flags, or nil if it is not such an op.
 */
export function xaPeepFwdDst(x: unknown): unknown {
  switch (head(x)) {
    case 1n:
    case 2n:
    case 4n:
    case 14n:
    case 15n:
    case 16n:
    case 11n:
    case 12n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 77n:
    case 61n:
    case 62n:
    case 38n:
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 163n:
    case 245n:
    case 246n:
    case 247n:
    case 261n:
    case 266n:
    {
      return nth(1n, x);
    }
    case 10n:
    case 13n:
    case 22n:
    case 28n:
    case 263n:
    {
      return -1n;
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Walk back over at most `k` already-emitted instructions looking for a store `mov [rbp+off], S` or prior load
 * `mov R, [rbp+off]` that a reload of [rbp+off] can be forwarded from; `wmask` accumulates registers written on the
 * way. Only register-only ops, conditional branches (fall-through path), and 8-byte stores (`mov-mr`/`mov-mi64`) to
 * OTHER, non-overlapping rbp slots may intervene; anything writing rbp is a blocker. Returns source reg, or nil.
 */
export function xaPeepFwdFind(xs: unknown, off: unknown, k: unknown, wmask: unknown): unknown {
  if (((xs === null) || (k <= 0n))) {
    return null;
  } else {
    const x = head(xs);
    const op = head(x);
    if ((op === 3n)) {
      if ((!(nth(1n, x) === 5n))) {
        return null;
      } else if ((nth(2n, x) === off)) {
        const sr = nth(3n, x);
        if (((sr === 5n) || (sr === 4n) || (!((wmask & al_wrap((1n << (sr & 63n)))) === 0n)))) {
          return null;
        } else {
          return sr;
        }
      } else if (((al_wrap((nth(2n, x) - off)) >= 8n) || (al_wrap((off - nth(2n, x))) >= 8n))) {
        return xaPeepFwdFind(tail(xs), off, al_wrap((k - 1n)), wmask);
      } else {
        return null;
      }
    } else if ((op === 142n)) {
      if (((nth(1n, x) === 5n) &&
        ((al_wrap((nth(2n, x) - off)) >= 8n) || (al_wrap((off - nth(2n, x))) >= 8n)))) {
        return xaPeepFwdFind(tail(xs), off, al_wrap((k - 1n)), wmask);
      } else {
        return null;
      }
    } else if ((op === 2n)) {
      const xd = nth(1n, x);
      if ((xd === 5n)) {
        return null;
      } else if (((nth(2n, x) === 5n) &&
        (nth(3n, x) === off) &&
        (!(xd === 4n)) &&
        ((wmask & al_wrap((1n << (xd & 63n)))) === 0n))) {
        return xd;
      } else {
        return xaPeepFwdFind(tail(xs), off, al_wrap((k - 1n)), (wmask | al_wrap((1n << (xd & 63n)))));
      }
    } else if (((op === 5n) || (op === 6n))) {
      return xaPeepFwdFind(tail(xs), off, al_wrap((k - 1n)), wmask);
    } else {
      const xd = xaPeepFwdDst(x);
      if ((xd === null)) {
        return null;
      } else if ((xd === -1n)) {
        return xaPeepFwdFind(tail(xs), off, al_wrap((k - 1n)), wmask);
      } else if ((xd === 5n)) {
        return null;
      } else {
        return xaPeepFwdFind(tail(xs), off, al_wrap((k - 1n)), (wmask | al_wrap((1n << (xd & 63n)))));
      }
    }
  }
}

/**
 * Store/load-to-load forwarding: `mov [rbp+off], S` or `mov S, [rbp+off]` followed by `mov D, [rbp+off]` becomes
 * `mov D, S` (or drops the reload when D = S) when intervening instructions leave S and the slot intact (no GC).
 * Returns the new accumulator, or nil when the pattern does not apply.
 */
export function xaPeepFwdStoreload2(ins: unknown, acc: unknown): unknown {
  if (((acc === null) || (!(head(tail(tail(ins))) === 5n)))) {
    return null;
  } else {
    const sr = xaPeepFwdFind(acc, head(tail(tail(tail(ins)))), 8n, 0n);
    if ((sr === null)) {
      return null;
    } else if ((sr === head(tail(ins)))) {
      return acc;
    } else {
      return cons([1n, head(tail(ins)), sr], acc);
    }
  }
}

/** O2 peephole rule folding dead lea overwrites and combining lea + mov-rm/lea displacements within i32. */
export function xaPeepO2FoldLea(prev: unknown, ins: unknown, op2: unknown, acc: unknown, rem: unknown): unknown {
  if ((nth(1n, prev) === nth(1n, ins))) {
    if ((op2 === 4n)) {
      return xaPeepO2Emit(ins, tail(acc), rem);
    } else if (((op2 === 1n) && (!(nth(2n, ins) === nth(1n, ins))))) {
      return xaPeepO2Emit(ins, tail(acc), rem);
    } else if ((((op2 === 2n) || (op2 === 14n)) && (nth(1n, prev) === nth(2n, ins)))) {
      const sum_2 = (nth(3n, prev) + nth(3n, ins));
      if (al_truthy(xaI32Fits(sum_2))) {
        return xaPeepO2Emit([op2, nth(1n, ins), nth(2n, prev), sum_2], tail(acc), rem);
      } else {
        return cons(ins, acc);
      }
    } else {
      return cons(ins, acc);
    }
  } else {
    return cons(ins, acc);
  }
}

/** Test whether an instruction writes a register or imposes a barrier to cross-instruction peephole copy tracking. */
export function xaPeepOpModifiesRegP(ins: unknown, reg: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 3n:
    case 10n:
    case 13n:
    case 17n:
    case 22n:
    case 28n:
    case 263n:
    case 39n:
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 248n:
    case 71n:
    case 75n:
    case 136n:
    case 142n:
    case 144n:
    case 150n:
    case 79n:
    case 81n:
    case 82n:
    case 83n:
    case 85n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 91n:
    case 92n:
    case 94n:
    case 95n:
    case 96n:
    case 97n:
    case 98n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    case 105n:
    case 106n:
    case 107n:
    case 108n:
    case 109n:
    case 110n:
    case 111n:
    case 112n:
    case 113n:
    case 114n:
    case 115n:
    case 116n:
    case 117n:
    case 118n:
    case 119n:
    case 121n:
    case 122n:
    case 123n:
    case 124n:
    case 125n:
    case 126n:
    case 127n:
    case 128n:
    case 129n:
    case 130n:
    case 131n:
    case 133n:
    case 134n:
    case 161n:
    case 162n:
    case 164n:
    case 165n:
    case 166n:
    case 167n:
    case 168n:
    case 169n:
    case 170n:
    case 171n:
    case 172n:
    case 173n:
    case 174n:
    case 175n:
    case 176n:
    case 178n:
    case 179n:
    case 180n:
    case 181n:
    case 184n:
    case 185n:
    case 192n:
    case 193n:
    case 194n:
    case 195n:
    case 196n:
    case 197n:
    case 198n:
    case 199n:
    case 200n:
    case 201n:
    case 202n:
    case 203n:
    case 204n:
    case 205n:
    case 206n:
    case 208n:
    case 209n:
    case 210n:
    case 211n:
    case 212n:
    case 213n:
    case 214n:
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
    case 249n:
    case 250n:
    case 251n:
    case 252n:
    case 253n:
    case 254n:
    case 255n:
    case 256n:
    case 257n:
    case 258n:
    case 259n:
    case 262n:
    case 264n:
    case 265n:
    case 268n:
    case 269n:
    case 270n:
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
    case 56n:
    case 57n:
    case 58n:
    case 61n:
    case 62n:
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
    case 183n:
    case 138n:
    case 207n:
    case 139n:
    case 141n:
    case 143n:
    case 148n:
    case 163n:
    case 177n:
    case 260n:
    case 261n:
    case 266n:
    case 271n:
    case 272n:
    {
      return al_bool((nth(1n, ins) === reg));
    }
    case 76n:
    case 140n:
    case 145n:
    {
      return al_bool((nth(2n, ins) === reg));
    }
    default:
    {
      return true;
    }
  }
}

/** Test whether a single lookahead instruction is guaranteed to clobber EFLAGS without reading them. */
export function xaPeepEflagsSafeNextP(ins: unknown): unknown {
  if ((pairp(ins) === null)) {
    return null;
  } else {
    switch (head(ins)) {
      case 9n:
      case 10n:
      case 11n:
      case 12n:
      case 13n:
      case 21n:
      case 22n:
      case 23n:
      case 24n:
      case 25n:
      case 26n:
      case 27n:
      case 28n:
      case 31n:
      case 32n:
      case 33n:
      case 59n:
      case 163n:
      case 266n:
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  }
}

/**
 * Test whether EFLAGS is provably dead across at most `depth` straight-line non-flag-reading instructions before
 * reaching an instruction that unconditionally kills EFLAGS without reading them.
 */
export function xaPeepEflagsDeadP(xs: unknown, depth: unknown): unknown {
  if (((xs === null) || (depth <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_truthy(xaPeepNopP(ins))) {
      return xaPeepEflagsDeadP(tail(xs), depth);
    } else if (((op === 50n) || (op === 51n) || (op === 191n) || (op === 267n))) {
      return xaPeepEflagsDeadP(tail(xs), depth);
    } else if (al_truthy(xaPeepEflagsSafeNextP(ins))) {
      return true;
    } else {
      switch (op) {
        case 1n:
        case 2n:
        case 3n:
        case 4n:
        case 14n:
        case 15n:
        case 16n:
        case 17n:
        case 18n:
        case 19n:
        case 34n:
        case 35n:
        case 36n:
        case 38n:
        case 39n:
        case 40n:
        case 41n:
        case 42n:
        case 43n:
        case 44n:
        case 187n:
        case 45n:
        case 188n:
        case 196n:
        case 197n:
        case 210n:
        case 211n:
        case 245n:
        case 246n:
        case 247n:
        case 248n:
        case 56n:
        case 70n:
        case 71n:
        case 135n:
        case 136n:
        case 142n:
        case 150n:
        case 261n:
        {
          return xaPeepEflagsDeadP(tail(xs), al_wrap((depth - 1n)));
        }
        default:
        {
          return null;
        }
      }
    }
  }
}

/** Scan lookahead instruction stream skipping nops and align directives to find the next real instruction. */
export function xaPeepNextRealIns(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaPeepNopP(head(xs)))) {
    return xaPeepNextRealIns(tail(xs));
  } else if (al_truthy((() => {
    const op = head(head(xs));
    return (al_eq(op, 50n) || (al_eq(op, 51n) || (al_eq(op, 191n) || al_eq(op, 267n))));
  })())) {
    return xaPeepNextRealIns(tail(xs));
  } else {
    return head(xs);
  }
}

/**
 * Drop a dead pure register producer `prev2` sitting immediately behind a non-reading `mov-mr`/`mov-mi64` store
 * `prev` when `ins` unconditionally overwrites `prev2`'s destination register without reading it.
 */
export function xaPeepO2DeadBeforeStore(prev: unknown, ins: unknown, acc: unknown, rem: unknown): unknown {
  if ((tail(acc) === null)) {
    return null;
  } else {
    const prev2 = head(tail(acc));
    const op2a = head(prev2);
    if (((op2a === 1n) ||
      (op2a === 4n) ||
      (op2a === 14n) ||
      ((op2a === 2n) && (head(tail(tail(prev2))) === 5n)))) {
      const ra = head(tail(prev2));
      const op1 = head(prev);
      if ((al_truthy(xaO2OverwritesRegP(ins, ra)) &&
        (!(head(tail(prev)) === ra)) &&
        ((op1 === 142n) || (!(head(tail(tail(tail(prev)))) === ra))))) {
        return xaPeepO2Emit(ins, cons(prev, tail(tail(acc))), rem);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Process mov-rr against immediate previous instruction in O2 peephole pass. */
// local
function xaPeepO2EmitMov(prev: unknown, op1: unknown, ins: unknown, acc: unknown, rem: unknown): unknown {
  if ((op1 === 1n)) {
    return xaPeepO2FoldMovmov(prev, ins, acc, rem);
  } else if ((op1 === 14n)) {
    return xaPeepO2FoldLea(prev, ins, 1n, acc, rem);
  } else if (((op1 === 4n) &&
    (head(tail(prev)) === head(tail(ins))) &&
    (!(head(tail(tail(ins))) === head(tail(ins)))))) {
    return xaPeepO2Emit(ins, tail(acc), rem);
  } else if (((op1 === 2n) &&
    (head(tail(tail(prev))) === 5n) &&
    (head(tail(prev)) === head(tail(ins))) &&
    (!(head(tail(tail(ins))) === head(tail(ins)))))) {
    return xaPeepO2Emit(ins, tail(acc), rem);
  } else if (((op1 === 3n) || (op1 === 142n))) {
    const ds = xaPeepO2DeadBeforeStore(prev, ins, acc, rem);
    if ((ds === null)) {
      return cons(ins, acc);
    } else {
      return ds;
    }
  } else {
    return cons(ins, acc);
  }
}

/**
 * Fold `mov r, 0` into the shorter zero-latency `xor r64, r64` (`27`) when EFLAGS is provably dead and
 * the next instruction does not immediately overwrite or copy-fold `r`.
 */
export function xaPeepO2ZeroRi(ins: unknown, acc: unknown, rem: unknown): unknown {
  if ((al_equal(head(tail(tail(ins))), 0n) &&
    (!(pairp(rem) &&
      (al_truthy(xaO2OverwritesRegP(head(rem), head(tail(ins)))) ||
        ((head(head(rem)) === 1n) && (nth(2n, head(rem)) === head(tail(ins))))))) &&
    al_truthy(xaPeepEflagsDeadP(rem, 3n)))) {
    return cons([27n, head(tail(ins)), head(tail(ins))], acc);
  } else {
    return cons(ins, acc);
  }
}

/** Handles a mov-rr step against the previous instruction, dropping swaps and redundant moves. */
// local
function xaPeepO2EmitOp1(prev: unknown, op1: unknown, ins: unknown, acc: unknown, rem: unknown): unknown {
  if ((head(tail(ins)) === head(tail(tail(ins))))) {
    return acc;
  } else if (((!(tail(acc) === null)) && (head(head(tail(acc))) === 1n))) {
    const prev2 = head(tail(acc));
    const ra = head(tail(prev2));
    const rb = head(tail(tail(prev2)));
    const i1 = head(tail(ins));
    const i2 = head(tail(tail(ins)));
    if (((((i1 === rb) && (i2 === ra)) || ((i1 === ra) && (i2 === rb))) &&
      (xaPeepOpModifiesRegP(prev, ra) === null) &&
      (xaPeepOpModifiesRegP(prev, rb) === null))) {
      return acc;
    } else {
      return xaPeepO2EmitMov(prev, op1, ins, acc, rem);
    }
  } else {
    return xaPeepO2EmitMov(prev, op1, ins, acc, rem);
  }
}

/** Handles a mov-mi step, folding it into a preceding mov, lea, store or load when safe. */
// local
function xaPeepO2EmitOp2(prev: unknown, op1: unknown, ins: unknown, acc: unknown, rem: unknown): unknown {
  if ((op1 === 1n)) {
    if (((head(tail(prev)) === head(tail(ins))) && (head(tail(prev)) === head(tail(tail(ins)))))) {
      return xaPeepO2Emit([2n, head(tail(ins)), head(tail(tail(prev))), head(tail(tail(tail(ins))))], tail(acc), rem);
    } else {
      return xaPeepO2EmitCopy3(prev, ins, acc, rem);
    }
  } else if ((op1 === 14n)) {
    return xaPeepO2FoldLea(prev, ins, 2n, acc, rem);
  } else if (((op1 === 3n) &&
    (head(tail(prev)) === 5n) &&
    (head(tail(tail(ins))) === 5n) &&
    (head(tail(tail(prev))) === head(tail(tail(tail(ins))))))) {
    return xaPeepO2FoldPp(head(tail(tail(tail(prev)))), head(tail(ins)), acc, rem);
  } else if (((op1 === 2n) &&
    (head(tail(tail(ins))) === 5n) &&
    (head(tail(prev)) === head(tail(ins))) &&
    (head(tail(tail(prev))) === head(tail(tail(ins)))) &&
    (head(tail(tail(tail(prev)))) === head(tail(tail(tail(ins))))) &&
    (!(head(tail(prev)) === head(tail(tail(prev))))))) {
    return acc;
  } else {
    const ds = (((op1 === 3n) || (op1 === 142n)) ? xaPeepO2DeadBeforeStore(prev, ins, acc, rem) : null);
    if ((!(ds === null))) {
      return ds;
    } else if ((head(tail(tail(ins))) === 5n)) {
      const fw = xaPeepFwdStoreload2(ins, acc);
      if ((fw === null)) {
        return cons(ins, acc);
      } else {
        return fw;
      }
    } else {
      return cons(ins, acc);
    }
  }
}

/** Handles a store step, folding it against a preceding mov, load or store. */
// local
function xaPeepO2EmitOp3(prev: unknown, op1: unknown, ins: unknown, acc: unknown, rem: unknown): unknown {
  if (((op1 === 1n) &&
    (head(tail(tail(tail(ins)))) === head(tail(prev))) &&
    (!(head(tail(prev)) === head(tail(tail(prev))))))) {
    return cons([3n, head(tail(ins)), head(tail(tail(ins))), head(tail(tail(prev)))], acc);
  } else if (((op1 === 2n) &&
    (head(tail(tail(prev))) === 5n) &&
    (head(tail(ins)) === 5n) &&
    (head(tail(prev)) === head(tail(tail(tail(ins))))) &&
    (head(tail(tail(tail(prev)))) === head(tail(tail(ins)))) &&
    (!(head(tail(prev)) === 5n)))) {
    return acc;
  } else if (((op1 === 3n) &&
    (head(tail(prev)) === 5n) &&
    (head(tail(ins)) === 5n) &&
    (head(tail(tail(prev))) === head(tail(tail(ins)))))) {
    return xaPeepO2Emit(ins, tail(acc), rem);
  } else {
    return cons(ins, acc);
  }
}

/** Handles a mov-ri step, folding it into a preceding lea, mov or store when safe. */
// local
function xaPeepO2EmitOp4(prev: unknown, op1: unknown, ins: unknown, acc: unknown, rem: unknown): unknown {
  if ((op1 === 14n)) {
    return xaPeepO2FoldLea(prev, ins, 4n, acc, rem);
  } else if (((op1 === 4n) && (head(tail(prev)) === head(tail(ins))))) {
    return xaPeepO2Emit(ins, tail(acc), rem);
  } else if ((op1 === 1n)) {
    if ((head(tail(prev)) === head(tail(ins)))) {
      return xaPeepO2Emit(ins, tail(acc), rem);
    } else {
      return xaPeepO2EmitCopy3(prev, ins, acc, rem);
    }
  } else if (((op1 === 2n) && (head(tail(tail(prev))) === 5n) && (head(tail(prev)) === head(tail(ins))))) {
    return xaPeepO2Emit(ins, tail(acc), rem);
  } else if (((op1 === 3n) || (op1 === 142n))) {
    const ds = xaPeepO2DeadBeforeStore(prev, ins, acc, rem);
    if ((!(ds === null))) {
      return ds;
    } else {
      return xaPeepO2ZeroRi(ins, acc, rem);
    }
  } else {
    return xaPeepO2ZeroRi(ins, acc, rem);
  }
}

/** Folds consecutive add/sub immediate steps with a zero or fitting sum. */
// local
function xaPeepO2EmitAluRi(op2: unknown, prev: unknown, op1: unknown, ins: unknown, acc: unknown, rem: unknown): unknown {
  switch (op2) {
    case 11n:
    {
      if ((al_equal(head(tail(tail(ins))), 0n) &&
        al_truthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem))))) {
        return acc;
      } else if (((op1 === 11n) &&
        (head(tail(prev)) === head(tail(ins))) &&
        al_truthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem))))) {
        const sum_2 = (head(tail(tail(prev))) + head(tail(tail(ins))));
        if (al_equal(sum_2, 0n)) {
          return tail(acc);
        } else if (al_truthy(xaI32Fits(sum_2))) {
          return xaPeepO2Emit([11n, head(tail(ins)), sum_2], tail(acc), rem);
        } else {
          return cons(ins, acc);
        }
      } else {
        return cons(ins, acc);
      }
    }
    case 12n:
    {
      if ((al_equal(head(tail(tail(ins))), 0n) &&
        al_truthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem))))) {
        return acc;
      } else if (((op1 === 12n) &&
        (head(tail(prev)) === head(tail(ins))) &&
        al_truthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem))))) {
        const sum_2 = (head(tail(tail(prev))) + head(tail(tail(ins))));
        if (al_equal(sum_2, 0n)) {
          return tail(acc);
        } else if (al_truthy(xaI32Fits(sum_2))) {
          return xaPeepO2Emit([12n, head(tail(ins)), sum_2], tail(acc), rem);
        } else {
          return cons(ins, acc);
        }
      } else {
        return cons(ins, acc);
      }
    }
    default: {
      return null;
    }
  }
}

/** Folds consecutive shift steps whose combined count stays below 64. */
// local
function xaPeepO2EmitShift(op2: unknown, prev: unknown, op1: unknown, ins: unknown, acc: unknown, rem: unknown): unknown {
  switch (op2) {
    case 34n:
    {
      if (al_equal(head(tail(tail(ins))), 0n)) {
        return acc;
      } else if (((op1 === 34n) &&
        (head(tail(prev)) === head(tail(ins))) &&
        al_truthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem))))) {
        const k1 = head(tail(tail(prev)));
        const k2 = head(tail(tail(ins)));
        const sum_2 = (k1 + k2);
        if (((k1 > 0n) && (k1 < 64n) && (k2 > 0n) && (k2 < 64n) && (sum_2 < 64n))) {
          return xaPeepO2Emit([34n, head(tail(ins)), sum_2], tail(acc), rem);
        } else {
          return cons(ins, acc);
        }
      } else {
        return cons(ins, acc);
      }
    }
    case 36n:
    {
      if (al_equal(head(tail(tail(ins))), 0n)) {
        return acc;
      } else if (((op1 === 36n) &&
        (head(tail(prev)) === head(tail(ins))) &&
        al_truthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem))))) {
        const k1 = head(tail(tail(prev)));
        const k2 = head(tail(tail(ins)));
        const sum_2 = (k1 + k2);
        if (((k1 > 0n) && (k1 < 64n) && (k2 > 0n) && (k2 < 64n) && (sum_2 < 64n))) {
          return xaPeepO2Emit([36n, head(tail(ins)), sum_2], tail(acc), rem);
        } else {
          return cons(ins, acc);
        }
      } else {
        return cons(ins, acc);
      }
    }
    default: {
      return null;
    }
  }
}

/** Handles the remaining SIMD and exchange steps that only fold against an identical predecessor. */
// local
function xaPeepO2EmitMisc(op2: unknown, prev: unknown, op1: unknown, ins: unknown, acc: unknown, rem: unknown): unknown {
  switch (op2) {
    case 79n:
    {
      if (((op1 === 79n) &&
        (head(tail(prev)) === head(tail(ins))) &&
        (head(tail(tail(prev))) === head(tail(tail(ins)))))) {
        return acc;
      } else {
        return cons(ins, acc);
      }
    }
    case 80n:
    {
      if ((((op1 === 79n) &&
          (head(tail(prev)) === head(tail(tail(ins)))) &&
          (head(tail(tail(prev))) === head(tail(ins)))) ||
        ((op1 === 80n) &&
          (head(tail(prev)) === head(tail(ins))) &&
          (head(tail(tail(prev))) === head(tail(tail(ins))))))) {
        return acc;
      } else {
        return cons(ins, acc);
      }
    }
    case 94n:
    {
      if (((op1 === 94n) &&
        (((head(tail(prev)) === head(tail(tail(ins)))) && (head(tail(tail(prev))) === head(tail(ins)))) ||
          ((head(tail(prev)) === head(tail(ins))) && (head(tail(tail(prev))) === head(tail(tail(ins)))))))) {
        return acc;
      } else {
        return cons(ins, acc);
      }
    }
    default:
    {
      return cons(ins, acc);
    }
  }
}

/**
 * Primary O2 streaming peephole emitter adding label branch-fallthrough elimination, base forwarding, and lea folding.
 * EFLAGS-visible rewrites (zero-imm ALU elision, add/sub/shl/sar folds) lazily inspect `rem` for a flag-killing next instruction.
 */
export function xaPeepO2Emit(ins: unknown, acc: unknown, rem: unknown): unknown {
  const op2 = head(ins);
  if ((acc === null)) {
    if ((op2 === 4n)) {
      return xaPeepO2ZeroRi(ins, acc, rem);
    } else if ((((op2 === 11n) || (op2 === 12n) || (op2 === 32n) || (op2 === 33n)) &&
      al_equal(head(tail(tail(ins))), 0n) &&
      al_truthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem))))) {
      return acc;
    } else {
      return cons(ins, acc);
    }
  } else {
    const prev = head(acc);
    const op1 = head(prev);
    switch (op2) {
      case 0n:
      {
        return xaPeepO2EmitLbl(ins, acc, rem);
      }
      case 1n:
      {
        return xaPeepO2EmitOp1(prev, op1, ins, acc, rem);
      }
      case 2n:
      {
        return xaPeepO2EmitOp2(prev, op1, ins, acc, rem);
      }
      case 3n:
      {
        return xaPeepO2EmitOp3(prev, op1, ins, acc, rem);
      }
      case 4n:
      {
        return xaPeepO2EmitOp4(prev, op1, ins, acc, rem);
      }
      case 11n:
      case 12n:
      {
        return xaPeepO2EmitAluRi(op2, prev, op1, ins, acc, rem);
      }
      case 14n:
      {
        if ((op1 === 1n)) {
          if (((head(tail(prev)) === head(tail(ins))) && (head(tail(prev)) === head(tail(tail(ins)))))) {
            return xaPeepO2Emit([14n, head(tail(ins)), head(tail(tail(prev))), head(tail(tail(tail(ins))))], tail(acc), rem);
          } else {
            return xaPeepO2EmitCopy3(prev, ins, acc, rem);
          }
        } else if ((op1 === 14n)) {
          return xaPeepO2FoldLea(prev, ins, 14n, acc, rem);
        } else if (((op1 === 3n) || (op1 === 142n))) {
          const ds = xaPeepO2DeadBeforeStore(prev, ins, acc, rem);
          if ((ds === null)) {
            return cons(ins, acc);
          } else {
            return ds;
          }
        } else {
          return cons(ins, acc);
        }
      }
      case 16n:
      {
        if ((op1 === 1n)) {
          return xaPeepO2EmitCopy3(prev, ins, acc, rem);
        } else if (((op1 === 3n) || (op1 === 142n))) {
          const ds = xaPeepO2DeadBeforeStore(prev, ins, acc, rem);
          if ((ds === null)) {
            return cons(ins, acc);
          } else {
            return ds;
          }
        } else {
          return cons(ins, acc);
        }
      }
      case 19n:
      {
        if ((op1 === 18n)) {
          return xaPeepO2FoldPp(head(tail(prev)), head(tail(ins)), tail(acc), rem);
        } else {
          return cons(ins, acc);
        }
      }
      case 31n:
      {
        if (((op1 === 31n) && (head(tail(prev)) === head(tail(ins))))) {
          const k = (head(tail(tail(prev))) & head(tail(tail(ins))));
          return xaPeepO2Emit([31n, head(tail(ins)), k], tail(acc), rem);
        } else {
          return cons(ins, acc);
        }
      }
      case 34n:
      case 36n:
      {
        return xaPeepO2EmitShift(op2, prev, op1, ins, acc, rem);
      }
      case 35n:
      {
        if (al_equal(head(tail(tail(ins))), 0n)) {
          return acc;
        } else {
          return cons(ins, acc);
        }
      }
      case 32n:
      case 33n:
      {
        if ((al_equal(head(tail(tail(ins))), 0n) &&
          al_truthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem))))) {
          return acc;
        } else {
          return cons(ins, acc);
        }
      }
      default:
      {
        return xaPeepO2EmitMisc(op2, prev, op1, ins, acc, rem);
      }
    }
  }
}

/** Drop redundant jumps/conditional branches immediately preceding their target label (even across align16). */
export function xaPeepO2EmitLbl(ins: unknown, acc: unknown, rem: unknown): unknown {
  const lbl = nth(1n, ins);
  const prev = head(acc);
  if (al_truthy(xaO2BranchToP(prev, lbl))) {
    return xaPeepO2Emit(ins, tail(acc), rem);
  } else if ((((head(prev) === 51n) || (head(prev) === 191n) || (head(prev) === 267n)) &&
    (!(tail(acc) === null)) &&
    al_truthy(xaO2BranchToP(head(tail(acc)), lbl)))) {
    return xaPeepO2Emit(ins, cons(prev, tail(tail(acc))), rem);
  } else {
    return cons(ins, acc);
  }
}

/** Identify single-destination producer ops (mov/lea/mov-rrip) eligible for O2 3-instruction copy retargeting. */
export function xaPeepO2Copy3SrcP(op: unknown): unknown {
  return (
    al_bool((op === 1n)) ||
    (
      al_bool((op === 2n)) ||
      (al_bool((op === 14n)) || (al_bool((op === 4n)) || al_bool((op === 16n))))
    )
  );
}

/** Retarget a producer instruction directly to the final destination register in O2 copy3 folding. */
export function xaPeepO2Copy3Rewrite(prev2: unknown, rc: unknown): unknown {
  const op2a = head(prev2);
  if (((op2a === 2n) || (op2a === 14n))) {
    return [op2a, rc, nth(2n, prev2), nth(3n, prev2)];
  } else {
    return [op2a, rc, nth(2n, prev2)];
  }
}

/** Identify register-immediate ALU/shift opcodes eligible for O2 `mov rA,rB; op rA,imm; mov rB,rA; kill rA` folding. */
export function xaPeepO2AluRiP(op: unknown): unknown {
  return (
    al_bool((op === 11n)) ||
    (
      al_bool((op === 12n)) ||
      (
        al_bool((op === 31n)) ||
        (
          al_bool((op === 32n)) ||
          (
            al_bool((op === 33n)) ||
            (al_bool((op === 34n)) || (al_bool((op === 35n)) || al_bool((op === 36n))))
          )
        )
      )
    )
  );
}

/**
 * O2 3/4-instruction window collapsing `prod rB; mov rC, rB; kill rB` into `prod rC`, and collapsing
 * `mov rA, rB; alu-ri rA, imm; mov rB, rA; kill rA` directly into `alu-ri rB, imm` (exact same EFLAGS).
 */
export function xaPeepO2EmitCopy3(prev: unknown, ins: unknown, acc: unknown, rem: unknown): unknown {
  if (((!(tail(acc) === null)) && (head(prev) === 1n))) {
    const prev2 = head(tail(acc));
    const op2a = head(prev2);
    if ((al_truthy(xaPeepO2Copy3SrcP(op2a)) &&
      (head(tail(tail(prev))) === head(tail(prev2))) &&
      (!(head(tail(prev)) === head(tail(tail(prev))))) &&
      al_truthy(xaO2OverwritesRegP(ins, head(tail(prev2)))))) {
      const rc = head(tail(prev));
      if (((op2a === 1n) && (rc === head(tail(tail(prev2)))))) {
        return xaPeepO2Emit(ins, tail(tail(acc)), rem);
      } else {
        return xaPeepO2Emit(ins, cons(xaPeepO2Copy3Rewrite(prev2, rc), tail(tail(acc))), rem);
      }
    } else if ((al_truthy(xaPeepO2AluRiP(op2a)) &&
      (head(tail(tail(prev))) === head(tail(prev2))) &&
      (!(head(tail(prev)) === head(tail(tail(prev))))) &&
      (!(tail(tail(acc)) === null)) &&
      al_truthy(xaO2OverwritesRegP(ins, head(tail(prev2)))))) {
      const prev3 = head(tail(tail(acc)));
      if (((head(prev3) === 1n) &&
        (nth(1n, prev3) === head(tail(prev2))) &&
        (nth(2n, prev3) === head(tail(prev))))) {
        return xaPeepO2Emit(ins, cons([op2a, head(tail(prev)), head(tail(tail(prev2)))], tail(tail(tail(acc)))), rem);
      } else {
        return cons(ins, acc);
      }
    } else {
      return cons(ins, acc);
    }
  } else {
    return cons(ins, acc);
  }
}

/** O2 peephole rule canceling redundant/inverse mov-rr pairs or delegating to 3-instruction copy folding. */
export function xaPeepO2FoldMovmov(prev: unknown, ins: unknown, acc: unknown, rem: unknown): unknown {
  const p1 = head(tail(prev));
  const p2 = head(tail(tail(prev)));
  const i1 = head(tail(ins));
  const i2 = head(tail(tail(ins)));
  if (((p1 === i2) && (p2 === i1))) {
    return acc;
  } else if ((p1 === i1)) {
    if ((p2 === i2)) {
      return acc;
    } else if ((!(i2 === i1))) {
      return xaPeepO2Emit(ins, tail(acc), rem);
    } else {
      return cons(ins, acc);
    }
  } else {
    return xaPeepO2EmitCopy3(prev, ins, acc, rem);
  }
}

/** Fold push src; pop dst into nothing or mov-rr dst, src during O2 peephole. */
export function xaPeepO2FoldPp(src: unknown, dst: unknown, acc: unknown, rem: unknown): unknown {
  if ((src === dst)) {
    return acc;
  } else {
    return xaPeepO2Emit([1n, dst, src], acc, rem);
  }
}

/** Combine dead-code elimination, jump threading and folding. Return (insts . t) on change, else nil. */
// local
function xaPeepO2Loop(xs: unknown, acc: unknown, ftbl: unknown, dead: unknown, chg: unknown): unknown {
  if ((xs === null)) {
    if (al_truthy(chg)) {
      return cons(reverse(acc), true);
    } else {
      return null;
    }
  } else {
    const orig = head(xs);
    const r1 = tail(xs);
    const op0 = head(orig);
    if (al_truthy(dead)) {
      if ((op0 === 0n)) {
        const a1 = xaPeepO2Emit(orig, acc, r1);
        return xaPeepO2Loop(r1, a1, ftbl, null, (
          al_truthy(chg)
            ? chg
            : al_bool((!(pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc))))
        ));
      } else if ((((op0 >= 46n) && (op0 <= 51n)) || (op0 === 191n) || (op0 === 267n))) {
        return xaPeepO2Loop(r1, cons(orig, acc), ftbl, true, chg);
      } else {
        return xaPeepO2Loop(r1, acc, ftbl, true, true);
      }
    } else {
      switch (op0) {
        case 0n:
        case 2n:
        case 3n:
        case 4n:
        case 11n:
        case 12n:
        case 16n:
        case 19n:
        case 31n:
        case 32n:
        case 33n:
        {
          const a1 = xaPeepO2Emit(orig, acc, r1);
          return xaPeepO2Loop(r1, a1, ftbl, null, (
            al_truthy(chg)
              ? chg
              : al_bool((!(pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc))))
          ));
        }
        case 1n:
        {
          if ((head(tail(orig)) === head(tail(tail(orig))))) {
            return xaPeepO2Loop(r1, acc, ftbl, null, true);
          } else {
            const a1 = xaPeepO2Emit(orig, acc, r1);
            return xaPeepO2Loop(r1, a1, ftbl, null, (
              al_truthy(chg)
                ? chg
                : al_bool((!(pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc))))
            ));
          }
        }
        case 14n:
        {
          const i0 = ((head(tail(tail(tail(orig)))) === 0n) ? [1n, head(tail(orig)), head(tail(tail(orig)))] : orig);
          if (((head(i0) === 1n) && (head(tail(i0)) === head(tail(tail(i0)))))) {
            return xaPeepO2Loop(r1, acc, ftbl, null, true);
          } else {
            const a1 = xaPeepO2Emit(i0, acc, r1);
            return xaPeepO2Loop(r1, a1, ftbl, null, (
              al_truthy(chg)
                ? chg
                : al_bool((!(al_eq(i0, orig) && pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc))))
            ));
          }
        }
        case 34n:
        case 36n:
        {
          if (al_equal(head(tail(tail(orig))), 0n)) {
            return xaPeepO2Loop(r1, acc, ftbl, null, true);
          } else {
            const a1 = xaPeepO2Emit(orig, acc, r1);
            return xaPeepO2Loop(r1, a1, ftbl, null, (
              al_truthy(chg)
                ? chg
                : al_bool((!(pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc))))
            ));
          }
        }
        case 35n:
        {
          if (al_equal(head(tail(tail(orig))), 0n)) {
            return xaPeepO2Loop(r1, acc, ftbl, null, true);
          } else {
            return xaPeepO2Loop(r1, cons(orig, acc), ftbl, null, chg);
          }
        }
        case 7n:
        case 8n:
        {
          const ti = ((ftbl === null) ? orig : xaO2ThreadInst(orig, ftbl));
          const nchg = (al_truthy(chg) ? chg : al_bool((!(al_eq(ti, orig)))));
          return xaPeepO2Loop(r1, cons(ti, acc), ftbl, true, nchg);
        }
        case 5n:
        case 6n:
        {
          const ti = ((ftbl === null) ? orig : xaO2ThreadInst(orig, ftbl));
          const nchg = (al_truthy(chg) ? chg : al_bool((!(al_eq(ti, orig)))));
          return xaPeepO2Loop(r1, cons(ti, acc), ftbl, null, nchg);
        }
        case 21n:
        {
          return xaPeepO2Loop(r1, cons(orig, acc), ftbl, true, chg);
        }
        default:
        {
          switch (op0) {
            case 60n:
            {
              return xaPeepO2Loop(r1, cons(orig, acc), ftbl, true, chg);
            }
            case 79n:
            case 80n:
            {
              const a1 = xaPeepO2Emit(orig, acc, r1);
              return xaPeepO2Loop(r1, a1, ftbl, null, (
                al_truthy(chg)
                  ? chg
                  : al_bool((!(pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc))))
              ));
            }
            case 94n:
            {
              if ((head(tail(orig)) === head(tail(tail(orig))))) {
                return xaPeepO2Loop(r1, acc, ftbl, null, true);
              } else {
                const a1 = xaPeepO2Emit(orig, acc, r1);
                return xaPeepO2Loop(r1, a1, ftbl, null, (
                  al_truthy(chg)
                    ? chg
                    : al_bool((!(pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc))))
                ));
              }
            }
            default:
            {
              return xaPeepO2Loop(r1, cons(orig, acc), ftbl, null, chg);
            }
          }
        }
      }
    }
  }
}

/** Reuse the original forward list if no rewrite changed any instruction or its position. */
// local
function xaPeepO2Run(insts: unknown, ftbl: unknown): unknown {
  const res = xaPeepO2Loop(insts, null, ftbl, null, null);
  if ((res === null)) {
    return cons(insts, null);
  } else {
    return res;
  }
}

/** Runs one `-O2` IR peephole/jump-threading/DCE pass and returns `(insts . changed-p)` so `xa-peephole-o2` skips redundant passes. */
export function xaPeepO2PassChg(insts: unknown): unknown {
  const ftbl = xaO2BuildFwdLoop(insts, null, 0n);
  if (al_eq(ftbl, sym("xa-need-norm"))) {
    const n = xaNormInstsLoop(insts, null);
    return xaPeepO2Run(n, xaO2BuildFwdLoop(n, null, 0n));
  } else {
    return xaPeepO2Run(insts, ftbl);
  }
}

/** Build the jump-threading table and execute one full O2 optimization pass over an IR stream. */
export function xaPeepO2Pass(insts: unknown): unknown {
  return head(xaPeepO2PassChg(insts));
}

/**
 * Run two consecutive O2 peephole/threading/DCE passes so secondary simplifications converge (`-g` statement labels
 * are kept out of their way by `xa-dws-peep`).
 */
export function xaPeepholeO2(insts: unknown): unknown {
  if (al_truthy(xaDwsIrMarkedP(insts))) {
    return xaDwsPeep(insts, true);
  } else {
    const p1 = xaPeepO2PassChg(insts);
    if (al_truthy(tail(p1))) {
      return xaPeepO2Pass(head(p1));
    } else {
      return head(p1);
    }
  }
}

/** Bitmask with bits 0..k-1 set: the GC slots a running count of k scans. */
export function xaGcdLowmask(k: unknown): unknown {
  if ((k <= 0n)) {
    return 0n;
  } else {
    return al_wrap((al_wrap((1n << (k & 63n))) - 1n));
  }
}

/** Count of slots needed to cover a slot mask: one plus the index of its highest set bit (0 when empty). */
export function xaGcdHibit(m: unknown, i: unknown): unknown {
  if ((m === 0n)) {
    return i;
  } else {
    return xaGcdHibit((m >> 1n), al_wrap((i + 1n)));
  }
}

/**
 * Memory operand of an IR instruction as (base disp width kind): kind 0 load, 1 validating 8-byte store,
 * 2 other store, 3 read-modify-write, 4 lea, 5 indexed (disp/width unknown); nil when it has none.
 */
export function xaGcdMemop(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 2n:
    case 135n:
    case 143n:
    case 245n:
    case 38n:
    case 261n:
    {
      return [
        nth(2n, ins),
        nth(3n, ins),
        (() => {
          switch (op) {
            case 2n:
            {
              return 8n;
            }
            case 135n:
            case 261n:
            {
              return 4n;
            }
            case 143n:
            case 245n:
            {
              return 2n;
            }
            default:
            {
              return 1n;
            }
          }
        })(),
        0n
      ];
    }
    case 81n:
    case 95n:
    case 97n:
    case 106n:
    case 111n:
    case 114n:
    case 121n:
    case 126n:
    case 127n:
    case 134n:
    case 171n:
    {
      return [
        nth(2n, ins),
        nth(3n, ins),
        (() => {
          switch (op) {
            case 106n:
            case 121n:
            case 127n:
            {
              return 32n;
            }
            case 81n:
            case 97n:
            case 134n:
            case 171n:
            {
              return 16n;
            }
            case 114n:
            case 126n:
            {
              return 4n;
            }
            default:
            {
              return 8n;
            }
          }
        })(),
        0n
      ];
    }
    case 3n:
    {
      return [nth(1n, ins), nth(2n, ins), 8n, 1n];
    }
    case 142n:
    {
      return [
        nth(1n, ins),
        nth(2n, ins),
        8n,
        ((al_equal(nth(3n, ins), 7n) || ((nth(3n, ins) & 7n) === 0n)) ? 1n : 2n)
      ];
    }
    case 39n:
    case 136n:
    case 144n:
    case 96n:
    case 98n:
    case 107n:
    case 115n:
    case 122n:
    case 128n:
    case 151n:
    {
      return [
        nth(1n, ins),
        nth(2n, ins),
        (() => {
          switch (op) {
            case 39n:
            {
              return 1n;
            }
            case 144n:
            {
              return 2n;
            }
            case 136n:
            case 115n:
            {
              return 4n;
            }
            case 96n:
            {
              return 8n;
            }
            case 98n:
            case 151n:
            {
              return 16n;
            }
            default:
            {
              return 32n;
            }
          }
        })(),
        2n
      ];
    }
    case 72n:
    case 73n:
    case 74n:
    {
      return [nth(1n, ins), nth(2n, ins), 8n, 3n];
    }
    case 14n:
    {
      return [nth(2n, ins), nth(3n, ins), 0n, 4n];
    }
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 196n:
    case 197n:
    case 210n:
    case 120n:
    case 148n:
    case 246n:
    case 247n:
    {
      return [nth(2n, ins), null, null, 5n];
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 211n:
    case 248n:
    {
      return [nth(1n, ins), null, null, 5n];
    }
    default:
    {
      return null;
    }
  }
}

/** Register operand positions (excluding memory bases) of a known IR opcode, or 'unk for an opcode the pass does not model. */
export function xaGcdRegpos(op: unknown): unknown {
  switch (op) {
    case 0n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 9n:
    case 20n:
    case 21n:
    case 46n:
    case 47n:
    case 48n:
    case 49n:
    case 50n:
    case 51n:
    case 191n:
    case 267n:
    case 52n:
    case 53n:
    case 54n:
    case 55n:
    case 68n:
    case 75n:
    case 103n:
    case 104n:
    case 105n:
    case 142n:
    case 150n:
    case 186n:
    case 227n:
    case 228n:
    case 229n:
    case 230n:
    case 231n:
    case 232n:
    case 233n:
    case 234n:
    case 237n:
    case 243n:
    case 244n:
    {
      return null;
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
    case 37n:
    case 56n:
    case 69n:
    case 77n:
    case 78n:
    case 189n:
    case 139n:
    case 163n:
    case 263n:
    {
      return [1n, 2n];
    }
    case 4n:
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 15n:
    case 16n:
    case 18n:
    case 19n:
    case 57n:
    case 58n:
    case 59n:
    case 60n:
    case 61n:
    case 62n:
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 238n:
    case 67n:
    case 70n:
    case 80n:
    case 84n:
    case 93n:
    case 132n:
    case 137n:
    case 183n:
    case 138n:
    case 207n:
    case 141n:
    case 177n:
    case 178n:
    case 235n:
    case 236n:
    case 260n:
    case 266n:
    case 271n:
    case 272n:
    {
      return [1n];
    }
    case 2n:
    case 14n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      return [1n];
    }
    case 3n:
    case 39n:
    case 136n:
    case 144n:
    case 72n:
    case 73n:
    case 74n:
    {
      return [3n];
    }
    case 17n:
    case 71n:
    case 79n:
    case 92n:
    case 140n:
    case 259n:
    {
      return [2n];
    }
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 120n:
    case 148n:
    case 246n:
    case 247n:
    {
      return [1n, 3n];
    }
    case 196n:
    case 197n:
    case 210n:
    {
      return [3n];
    }
    case 211n:
    {
      return [2n];
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 248n:
    {
      return [2n, 3n];
    }
    case 76n:
    case 145n:
    {
      return [2n, 3n];
    }
    case 81n:
    case 82n:
    case 83n:
    case 85n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 91n:
    case 94n:
    case 95n:
    case 96n:
    case 97n:
    case 98n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    case 106n:
    case 107n:
    case 108n:
    case 109n:
    case 110n:
    case 111n:
    case 112n:
    case 113n:
    case 114n:
    case 115n:
    case 116n:
    case 117n:
    case 118n:
    case 119n:
    case 121n:
    case 122n:
    case 123n:
    case 124n:
    case 125n:
    case 126n:
    case 127n:
    case 128n:
    case 129n:
    case 130n:
    case 131n:
    case 133n:
    case 134n:
    case 151n:
    case 152n:
    case 153n:
    case 154n:
    case 155n:
    case 156n:
    case 157n:
    case 158n:
    case 159n:
    case 160n:
    case 161n:
    case 162n:
    case 164n:
    case 165n:
    case 166n:
    case 167n:
    case 168n:
    case 169n:
    case 170n:
    case 171n:
    case 172n:
    case 173n:
    case 174n:
    case 175n:
    case 176n:
    case 179n:
    case 180n:
    case 181n:
    case 184n:
    case 185n:
    case 192n:
    case 193n:
    case 194n:
    case 195n:
    case 198n:
    case 199n:
    case 200n:
    case 201n:
    case 202n:
    case 203n:
    case 204n:
    case 205n:
    case 206n:
    case 208n:
    case 209n:
    case 212n:
    case 213n:
    case 214n:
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
    case 239n:
    case 240n:
    case 241n:
    case 242n:
    case 249n:
    case 250n:
    case 251n:
    case 252n:
    case 253n:
    case 254n:
    case 255n:
    case 256n:
    case 257n:
    case 258n:
    case 262n:
    case 264n:
    case 265n:
    case 268n:
    case 269n:
    case 270n:
    {
      return null;
    }
    default:
    {
      return sym("unk");
    }
  }
}

/** True when register r occupies one of the given operand positions of ins. */
export function xaGcdRegAtP(ins: unknown, poss: unknown, r: unknown): unknown {
  if ((poss === null)) {
    return null;
  } else if (al_equal(nth(head(poss), ins), r)) {
    return true;
  } else {
    return xaGcdRegAtP(ins, tail(poss), r);
  }
}

/**
 * Slot mask of the rbp-relative byte range [lo, lo+w) inside the GC area of an n-slot frame, or -1 when the range
 * touches the count header or straddles the GC area boundary (0 when it lies wholly outside the area).
 */
export function xaGcdRangeMask(lo: unknown, w: unknown, n: unknown): unknown {
  const hi = al_wrap((lo + al_wrap((((w < 1n) ? 1n : w) - 1n))));
  const gclo = al_wrap((-8n - al_wrap((8n * n))));
  if ((lo >= 0n)) {
    return 0n;
  } else if ((hi < gclo)) {
    return 0n;
  } else if ((hi >= -8n)) {
    return -1n;
  } else if ((lo < gclo)) {
    return -1n;
  } else {
    const ihi = (al_wrap((-9n - lo)) >> 3n);
    const ilo = (al_wrap((-9n - hi)) >> 3n);
    return (xaGcdLowmask(al_wrap((ihi + 1n))) & (xaGcdLowmask(ilo) ^ -1n));
  }
}

/**
 * True when ins may sit between a slot-address lea and the call that consumes it: a simple move/lea/store that
 * neither reads nor overwrites any pending staged-pointer register.
 */
export function xaGcdWindowOkP(ins: unknown, regs: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 4n:
    case 15n:
    case 16n:
    case 70n:
    {
      return al_bool((!(al_truthy(xaSysMemq(nth(1n, ins), regs)))));
    }
    case 1n:
    {
      return (
        al_bool((!(al_truthy(xaSysMemq(nth(1n, ins), regs))))) &&
        al_bool((!(al_truthy(xaSysMemq(nth(2n, ins), regs)))))
      );
    }
    case 2n:
    case 14n:
    {
      return (
        al_bool((!(al_truthy(xaSysMemq(nth(1n, ins), regs))))) &&
        al_bool((!(al_truthy(xaSysMemq(nth(2n, ins), regs)))))
      );
    }
    case 3n:
    {
      return (
        al_bool((!(al_truthy(xaSysMemq(nth(1n, ins), regs))))) &&
        al_bool((!(al_truthy(xaSysMemq(nth(3n, ins), regs)))))
      );
    }
    case 142n:
    {
      return al_bool((!(al_truthy(xaSysMemq(nth(1n, ins), regs)))));
    }
    default:
    {
      return null;
    }
  }
}

/** Caller-saved registers that may carry a staged-argument slot pointer into the call that consumes it. */
export function xaGcdScratchRegP(r: unknown): unknown {
  return xaSysMemq(r, [0n, 1n, 2n, 6n, 7n, 8n, 9n, 10n, 11n]);
}

/** Jump tables emitted to the data section, as label -> list of target labels (data entries in forward order). */
export function xaGcdJtables(ds: unknown, cur: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else if ((head(head(ds)) === 0n)) {
    return xaGcdJtables(tail(ds), nth(1n, head(ds)), acc);
  } else if (((head(head(ds)) === 47n) && (!(cur === null)))) {
    return xaGcdJtables(tail(ds), cur, mapPut(acc, cur, cons(nth(1n, head(ds)), (acc.has(cur) ? (acc.get(cur) ?? null) : null))));
  } else {
    return xaGcdJtables(tail(ds), null, acc);
  }
}

/** Data entries a function added to the module data accumulator: the prefix of CUR before OLD, in forward order. */
export function xaGcdNewData(cur: unknown, old: unknown, acc: unknown): unknown {
  if (((cur === null) || al_eq(cur, old))) {
    return acc;
  } else {
    return xaGcdNewData(tail(cur), old, cons(head(cur), acc));
  }
}

/**
 * Label pre-pass over the instruction chunks: (ids leas jmpr-p count), IDS numbering the function's labels 0, 1,
 * ... in order (map label -> id), LEAS the labels materialized by lea-rip, JMPR-P whether it has an indirect jump,
 * COUNT the number of label definitions (more than the size of IDS only if a label is defined twice).
 */
export function xaGcdLabelIds(xs: unknown, chunks: unknown, k: unknown, ids: unknown, leas: unknown, jr: unknown): unknown {
  if ((xs === null)) {
    if ((chunks === null)) {
      return [ids, leas, jr, k];
    } else {
      return xaGcdLabelIds(head(chunks), tail(chunks), k, ids, leas, jr);
    }
  } else if (al_eq(head(head(xs)), 0n)) {
    return xaGcdLabelIds(tail(xs), chunks, al_wrap((k + 1n)), mapPut(ids, head(tail(head(xs))), k), leas, jr);
  } else if (al_eq(head(head(xs)), 15n)) {
    return xaGcdLabelIds(tail(xs), chunks, k, ids, cons(head(tail(tail(head(xs)))), leas), jr);
  } else if (al_eq(head(head(xs)), 60n)) {
    return xaGcdLabelIds(tail(xs), chunks, k, ids, leas, true);
  } else {
    return xaGcdLabelIds(tail(xs), chunks, k, ids, leas, jr);
  }
}

/** Ids of the labels of a list that the function defines (address-taken code labels = possible landing pads). */
export function xaGcdLocalIds(ls: unknown, ids: unknown, acc: unknown): unknown {
  if ((ls === null)) {
    return acc;
  } else if ((ids.has(head(ls)) && (!(al_truthy(xaSysMemq((ids.get(head(ls)) ?? null), acc)))))) {
    return xaGcdLocalIds(tail(ls), ids, cons((ids.get(head(ls)) ?? null), acc));
  } else {
    return xaGcdLocalIds(tail(ls), ids, acc);
  }
}

/**
 * True when ins may disturb a jump-table dispatch register rb between its table load and the jmp-r: control flow,
 * an opcode the pass does not model, or any use of rb as a register operand or memory base.
 */
export function xaGcdJtTouchP(ins: unknown, rb: unknown): unknown {
  const op = head(ins);
  const rp = xaGcdRegpos(op);
  const mo = xaGcdMemop(ins);
  return al_or(
    xaSysMemq(op, [0n, 5n, 6n, 7n, 8n, 9n, 21n, 46n, 47n, 48n, 49n, 59n, 60n]),
    () => (
      al_eq(rp, sym("unk"))
        ? true
        : al_or(xaGcdRegAtP(ins, rp, rb), () => (al_bool((!(mo === null))) && al_equal(head(mo), rb)))
    )
  );
}

/** True when the instructions after a table load, up to K of them, reach the jmp-r JINS itself without disturbing rb. */
export function xaGcdJtGapOkP(xs: unknown, jins: unknown, rb: unknown, k: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_eq(head(xs), jins)) {
    return true;
  } else if (((k <= 0n) || al_truthy(xaGcdJtTouchP(head(xs), rb)))) {
    return null;
  } else {
    return xaGcdJtGapOkP(tail(xs), jins, rb, al_wrap((k - 1n)));
  }
}

/**
 * True when TAIL (the instruction list from a lea-rip of a jump table) is exactly a dispatch through it ending at the
 * jmp-r JINS: lea-rip rA, table; mov rB, [rA + idx*8]; up to two instructions that leave rB alone; jmp-r rB.
 */
export function xaGcdJtMatchP(tail_2: unknown, jins: unknown): unknown {
  const lea = head(tail_2);
  const ld = (pairp(tail(tail_2)) ? head(tail(tail_2)) : null);
  return (
    pairp(ld)
      ? (
        al_eq(head(lea), 15n)
          ? (
            al_eq(head(ld), 44n)
              ? (
                al_equal(nth(2n, ld), nth(1n, lea))
                  ? (
                    al_equal(nth(1n, ld), nth(1n, jins))
                      ? xaGcdJtGapOkP(tail(tail(tail_2)), jins, nth(1n, jins), 2n)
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

/** Ids of a jump table's targets, or 'all when a target is not a label of this function. */
export function xaGcdTableIds(ls: unknown, ids: unknown, acc: unknown): unknown {
  if ((ls === null)) {
    return acc;
  } else if (ids.has(head(ls))) {
    return xaGcdTableIds(tail(ls), ids, cons((ids.get(head(ls)) ?? null), acc));
  } else {
    return sym("all");
  }
}

/** Flush the pending GC slot effects as an event. */
export function xaGcdFlush(gen: unknown, kill: unknown, evs: unknown): unknown {
  if (((gen === 0n) && (kill === 0n))) {
    return evs;
  } else {
    return cons([0n, gen, kill], evs);
  }
}

/** Effect of an rbp-based memory operand (base disp width kind) or 'bail: (gen kill st). */
export function xaGcdFwdRbp(ins: unknown, i: unknown, mo: unknown, gen: unknown, kill: unknown, st: unknown): unknown {
  const m = xaGcdRangeMask(nth(1n, mo), nth(2n, mo), al_vec_ref(st, 2n));
  const knd = nth(3n, mo);
  const pregs = al_vec_ref(st, 5n);
  if (al_truthy(al_vec_ref(st, 4n))) {
    return sym("bail");
  } else if ((knd === 5n)) {
    return sym("bail");
  } else if ((m < 0n)) {
    return sym("bail");
  } else if ((m === 0n)) {
    return [gen, kill, st];
  } else if (((!(pregs === null)) && (!(knd === 4n)))) {
    return sym("bail");
  } else if ((knd === 0n)) {
    return [(gen | (m & (kill ^ -1n))), kill, st];
  } else if (((knd === 1n) && ((nth(1n, mo) & 7n) === 0n) && (m === (m & al_wrap((0n - m)))))) {
    return [gen, (kill | m), st];
  } else if (((knd === 4n) &&
    al_truthy(xaGcdScratchRegP(nth(1n, ins))) &&
    (!(al_truthy(xaSysMemq(nth(1n, ins), pregs)))))) {
    return [
      gen,
      kill,
      mapPut(mapPut(((pregs === null) ? mapPut(st, 11n, i) : st), 5n, cons(nth(1n, ins), pregs)), 6n, (al_vec_ref(st, 6n) | xaGcdLowmask(xaGcdHibit(m, 0n))))
    ];
  } else {
    return sym("bail");
  }
}

/** Effect of any other instruction (register operands, memory operands, lea-rip) or 'bail: (gen kill st). */
export function xaGcdFwdMem(ins: unknown, i: unknown, gen: unknown, kill: unknown, st: unknown): unknown {
  const rp = xaGcdRegpos(head(ins));
  const pregs = al_vec_ref(st, 5n);
  if (al_eq(rp, sym("unk"))) {
    return sym("bail");
  } else if (al_truthy(xaGcdRegAtP(ins, rp, 5n))) {
    return sym("bail");
  } else if (((!(pregs === null)) && (!(al_truthy(xaGcdWindowOkP(ins, pregs)))))) {
    return sym("bail");
  } else if (al_eq(head(ins), 15n)) {
    return [gen, kill, mapPut(st, 7n, nth(2n, ins))];
  } else {
    const mo = xaGcdMemop(ins);
    if ((mo === null)) {
      return [gen, kill, st];
    } else if (al_eq(head(mo), 4n)) {
      if (((nth(3n, mo) === 4n) && al_truthy(al_vec_ref(st, 4n)))) {
        return [gen, kill, st];
      } else {
        return sym("bail");
      }
    } else if (al_eq(head(mo), 5n)) {
      return xaGcdFwdRbp(ins, i, mo, gen, kill, st);
    } else {
      return [gen, kill, st];
    }
  }
}

/** Generic forward step through xa-gcd-fwd-mem. */
export function xaGcdFwdGen(xs: unknown, i: unknown, gen: unknown, kill: unknown, evs: unknown, st: unknown): unknown {
  const r = xaGcdFwdMem(head(xs), i, gen, kill, st);
  if (al_eq(r, sym("bail"))) {
    return sym("bail");
  } else if (al_eq(head(head(xs)), 15n)) {
    return xaGcdFwd(tail(xs), al_wrap((i + 1n)), nth(0n, r), nth(1n, r), evs, mapPut(nth(2n, r), 8n, xs));
  } else {
    return xaGcdFwd(tail(xs), al_wrap((i + 1n)), nth(0n, r), nth(1n, r), evs, nth(2n, r));
  }
}

/** Close a block at an exit: flush, emit the exit event and leave frame-dead mode (no staged pointer may be pending). */
export function xaGcdFwdExit(xs: unknown, i: unknown, gen: unknown, kill: unknown, evs: unknown, st: unknown): unknown {
  if ((!(al_vec_ref(st, 5n) === null))) {
    return sym("bail");
  } else {
    return xaGcdFwd(tail(xs), al_wrap((i + 1n)), 0n, 0n, cons([4n], xaGcdFlush(gen, kill, evs)), (al_truthy(al_vec_ref(st, 4n)) ? mapPut(st, 4n, null) : st));
  }
}

/**
 * Forward validation pass over the instruction chunks: checks every rbp use, records GC slot effects, labels,
 * branches, calls and exits as reversed events. Returns (events . instruction-count) or 'bail. Code after the
 * epilogue's mov rsp, rbp may only pop rbp, use non-rbp operands and leave the function.
 */
export function xaGcdFwd(xs: unknown, i: unknown, gen: unknown, kill: unknown, evs: unknown, st: unknown): unknown {
  if ((xs === null)) {
    const more = al_vec_ref(st, 9n);
    if ((!(more === null))) {
      return xaGcdFwd(head(more), i, gen, kill, evs, mapPut(st, 9n, tail(more)));
    } else if (((!(al_vec_ref(st, 5n) === null)) || al_truthy(al_vec_ref(st, 4n)))) {
      return sym("bail");
    } else {
      return cons(xaGcdFlush(gen, kill, evs), i);
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case 10n:
      case 11n:
      case 12n:
      case 13n:
      case 31n:
      case 32n:
      case 33n:
      case 34n:
      case 35n:
      case 36n:
      case 4n:
      case 61n:
      case 62n:
      case 63n:
      case 64n:
      case 65n:
      case 66n:
      case 238n:
      case 57n:
      case 58n:
      case 67n:
      case 18n:
      case 20n:
      case 70n:
      case 137n:
      case 183n:
      case 138n:
      case 207n:
      case 266n:
      {
        if ((al_eq(head(tail(ins)), 5n) || (!(al_vec_ref(st, 5n) === null)))) {
          return xaGcdFwdGen(xs, i, gen, kill, evs, st);
        } else {
          return xaGcdFwd(tail(xs), al_wrap((i + 1n)), gen, kill, evs, st);
        }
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
      case 37n:
      case 56n:
      case 69n:
      case 77n:
      case 78n:
      case 189n:
      case 139n:
      case 163n:
      case 263n:
      {
        if ((al_eq(head(tail(ins)), 5n) ||
          al_eq(head(tail(tail(ins))), 5n) ||
          (!(al_vec_ref(st, 5n) === null)))) {
          return xaGcdFwdGen(xs, i, gen, kill, evs, st);
        } else {
          return xaGcdFwd(tail(xs), al_wrap((i + 1n)), gen, kill, evs, st);
        }
      }
      case 2n:
      {
        const b = head(tail(tail(ins)));
        if ((al_eq(b, 5n) &&
          (al_vec_ref(st, 5n) === null) &&
          (!(al_truthy(al_vec_ref(st, 4n)))) &&
          (!(al_eq(head(tail(ins)), 5n))))) {
          const m = xaGcdRangeMask(nth(3n, ins), 8n, al_vec_ref(st, 2n));
          if ((m === 0n)) {
            return xaGcdFwd(tail(xs), al_wrap((i + 1n)), gen, kill, evs, st);
          } else if ((m > 0n)) {
            return xaGcdFwd(tail(xs), al_wrap((i + 1n)), (gen | (m & (kill ^ -1n))), kill, evs, st);
          } else {
            return sym("bail");
          }
        } else if ((al_eq(b, 5n) || al_eq(b, 4n) || al_eq(head(tail(ins)), 5n) || (!(al_vec_ref(st, 5n) === null)))) {
          return xaGcdFwdGen(xs, i, gen, kill, evs, st);
        } else {
          return xaGcdFwd(tail(xs), al_wrap((i + 1n)), gen, kill, evs, st);
        }
      }
      case 3n:
      {
        const b = head(tail(ins));
        if ((al_eq(b, 5n) &&
          (al_vec_ref(st, 5n) === null) &&
          (!(al_truthy(al_vec_ref(st, 4n)))) &&
          (!(al_eq(nth(3n, ins), 5n))))) {
          const m = xaGcdRangeMask(nth(2n, ins), 8n, al_vec_ref(st, 2n));
          if ((m === 0n)) {
            return xaGcdFwd(tail(xs), al_wrap((i + 1n)), gen, kill, evs, st);
          } else if (((m > 0n) && ((nth(2n, ins) & 7n) === 0n))) {
            return xaGcdFwd(tail(xs), al_wrap((i + 1n)), gen, (kill | m), evs, st);
          } else {
            return sym("bail");
          }
        } else if ((al_eq(b, 5n) || al_eq(b, 4n) || al_eq(nth(3n, ins), 5n) || (!(al_vec_ref(st, 5n) === null)))) {
          return xaGcdFwdGen(xs, i, gen, kill, evs, st);
        } else {
          return xaGcdFwd(tail(xs), al_wrap((i + 1n)), gen, kill, evs, st);
        }
      }
      case 0n:
      {
        if ((al_truthy(al_vec_ref(st, 4n)) || (!(al_vec_ref(st, 5n) === null)))) {
          return sym("bail");
        } else {
          return xaGcdFwd(tail(xs), al_wrap((i + 1n)), 0n, 0n, cons([1n, ((al_vec_ref(st, 0n)).get(head(tail(ins))) ?? null), i], xaGcdFlush(gen, kill, evs)), st);
        }
      }
      case 5n:
      case 6n:
      {
        const id = ((al_vec_ref(st, 0n)).get(nth(2n, ins)) ?? null);
        if ((al_truthy(al_vec_ref(st, 4n)) || (!(al_vec_ref(st, 5n) === null)))) {
          return sym("bail");
        } else if ((!(id === null))) {
          return xaGcdFwd(tail(xs), al_wrap((i + 1n)), 0n, 0n, cons([2n, id, i], xaGcdFlush(gen, kill, evs)), st);
        } else if (al_truthy(al_vec_ref(st, 1n))) {
          return xaGcdFwd(tail(xs), al_wrap((i + 1n)), 0n, 0n, cons([7n, i, 0n], xaGcdFlush(gen, kill, evs)), st);
        } else {
          return xaGcdFwd(tail(xs), al_wrap((i + 1n)), 0n, 0n, cons([8n], xaGcdFlush(gen, kill, evs)), st);
        }
      }
      case 7n:
      case 8n:
      {
        const id = ((al_vec_ref(st, 0n)).get(head(tail(ins))) ?? null);
        if ((!(al_vec_ref(st, 5n) === null))) {
          return sym("bail");
        } else if ((!(id === null))) {
          if (al_truthy(al_vec_ref(st, 4n))) {
            return sym("bail");
          } else {
            return xaGcdFwd(tail(xs), al_wrap((i + 1n)), 0n, 0n, cons([3n, id, i], xaGcdFlush(gen, kill, evs)), st);
          }
        } else if ((al_truthy(al_vec_ref(st, 1n)) && (!(al_truthy(al_vec_ref(st, 4n)))))) {
          return xaGcdFwd(tail(xs), al_wrap((i + 1n)), 0n, 0n, cons([4n], cons([7n, i, 1n], xaGcdFlush(gen, kill, evs))), st);
        } else {
          return xaGcdFwdExit(xs, i, gen, kill, evs, st);
        }
      }
      case 60n:
      {
        if (((!(al_vec_ref(st, 5n) === null)) || al_eq(head(tail(ins)), 5n))) {
          return sym("bail");
        } else if (al_truthy(al_vec_ref(st, 4n))) {
          return xaGcdFwdExit(xs, i, gen, kill, evs, st);
        } else {
          const tl = al_vec_ref(st, 7n);
          const jt = al_vec_ref(st, 10n);
          const tids = (
            ((!(tl === null)) &&
              pairp(al_vec_ref(st, 8n)) &&
              jt.has(tl) &&
              al_truthy(xaGcdJtMatchP(al_vec_ref(st, 8n), ins)))
              ? xaGcdTableIds((jt.get(tl) ?? null), al_vec_ref(st, 0n), null)
              : sym("all")
          );
          return xaGcdFwd(tail(xs), al_wrap((i + 1n)), 0n, 0n, cons([5n, tids, i], xaGcdFlush(gen, kill, evs)), st);
        }
      }
      case 9n:
      case 59n:
      {
        if (al_truthy(al_vec_ref(st, 4n))) {
          return sym("bail");
        } else if ((al_eq(op, 59n) && al_eq(head(tail(ins)), 5n))) {
          return sym("bail");
        } else {
          const sp = ((al_eq(op, 9n) && (al_vec_ref(st, 3n)).has(head(tail(ins)))) ? 2n : 1n);
          return xaGcdFwd(tail(xs), al_wrap((i + 1n)), 0n, 0n, cons(
            [6n, i, al_vec_ref(st, 6n), sp, ((al_vec_ref(st, 5n) === null) ? i : al_vec_ref(st, 11n))],
            xaGcdFlush(gen, kill, evs)
          ), ((al_vec_ref(st, 5n) === null) ? st : mapPut(mapPut(st, 5n, null), 6n, 0n)));
        }
      }
      case 21n:
      {
        if (al_truthy(al_vec_ref(st, 4n))) {
          return xaGcdFwdExit(xs, i, gen, kill, evs, st);
        } else {
          return sym("bail");
        }
      }
      case 46n:
      case 47n:
      case 48n:
      case 49n:
      {
        if (al_truthy(al_vec_ref(st, 4n))) {
          return sym("bail");
        } else {
          return xaGcdFwdExit(xs, i, gen, kill, evs, st);
        }
      }
      case 1n:
      {
        if ((al_eq(head(tail(ins)), 4n) && al_eq(head(tail(tail(ins))), 5n))) {
          if ((al_truthy(al_vec_ref(st, 4n)) || (!(al_vec_ref(st, 5n) === null)))) {
            return sym("bail");
          } else {
            return xaGcdFwd(tail(xs), al_wrap((i + 1n)), 0n, 0n, cons([4n], xaGcdFlush(gen, kill, evs)), mapPut(st, 4n, true));
          }
        } else if ((al_eq(head(tail(ins)), 5n) ||
          al_eq(head(tail(tail(ins))), 5n) ||
          (!(al_vec_ref(st, 5n) === null)))) {
          return xaGcdFwdGen(xs, i, gen, kill, evs, st);
        } else {
          return xaGcdFwd(tail(xs), al_wrap((i + 1n)), gen, kill, evs, st);
        }
      }
      case 19n:
      {
        if (al_eq(head(tail(ins)), 5n)) {
          if (al_truthy(al_vec_ref(st, 4n))) {
            return xaGcdFwd(tail(xs), al_wrap((i + 1n)), gen, kill, evs, st);
          } else {
            return sym("bail");
          }
        } else {
          return xaGcdFwdGen(xs, i, gen, kill, evs, st);
        }
      }
      default:
      {
        return xaGcdFwdGen(xs, i, gen, kill, evs, st);
      }
    }
  }
}

/**
 * Live-in of label id t while walking backward: this pass's value when the label was already visited and is
 * near (CUR lists the visited labels k, k+1, ... in order), else -1 - (the previous pass's value), flagging staleness.
 */
export function xaGcdLv(t1: unknown, k: unknown, cur: unknown, old: unknown): unknown {
  const d = al_wrap((t1 - k));
  if (((d >= 0n) && (d < 48n))) {
    return nth(d, cur);
  } else {
    return al_wrap((-1n - al_vec_ref(old, t1)));
  }
}

/** Union of the live-ins of a list of label ids as (mask . stale-p). */
export function xaGcdLvUnion(ts: unknown, k: unknown, cur: unknown, old: unknown, acc: unknown, stale: unknown): unknown {
  if ((ts === null)) {
    return cons(acc, stale);
  } else {
    const v = xaGcdLv(head(ts), k, cur, old);
    if ((v < 0n)) {
      return xaGcdLvUnion(tail(ts), k, cur, old, (acc | al_wrap((-1n - v))), true);
    } else {
      return xaGcdLvUnion(tail(ts), k, cur, old, (acc | v), stale);
    }
  }
}

/** List of label ids 0..n-1. */
export function xaGcdIota(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaGcdIota(al_wrap((n - 1n)), cons(al_wrap((n - 1n)), acc));
  }
}

/**
 * Backward state vector: 0 old (previous pass values), 1 handler ids, 2 n labels, 3 changed-p, 4 stale-p.
 * One backward liveness pass over the reversed events. LIVE is the GC slot set live at the current point, K the id
 * of the nearest following label (its block region), CUR this pass's label values. Records every GC safepoint as
 * (vec idx live-after region ins) in program order, INS the index its count store goes before. Returns (vec cur entry-live records changed-p stale-p).
 */
export function xaGcdBwd(evs: unknown, live: unknown, k: unknown, cur: unknown, recs: unknown, bs: unknown): unknown {
  if ((evs === null)) {
    return [cur, live, recs, al_vec_ref(bs, 3n), al_vec_ref(bs, 4n)];
  } else {
    const e = head(evs);
    const tag = al_vec_ref(e, 0n);
    switch (tag) {
      case 0n:
      {
        return xaGcdBwd(tail(evs), (al_vec_ref(e, 1n) | (live & (al_vec_ref(e, 2n) ^ -1n))), k, cur, recs, bs);
      }
      case 1n:
      {
        const id = al_vec_ref(e, 1n);
        return xaGcdBwd(tail(evs), live, id, cons(live, cur), recs, (
          (al_truthy(al_vec_ref(bs, 3n)) || (live === al_vec_ref(al_vec_ref(bs, 0n), id)))
            ? bs
            : mapPut(bs, 3n, true)
        ));
      }
      case 2n:
      case 3n:
      {
        const v = xaGcdLv(al_vec_ref(e, 1n), k, cur, al_vec_ref(bs, 0n));
        return xaGcdBwd(tail(evs), (((tag === 2n) ? live : 0n) | ((v < 0n) ? al_wrap((-1n - v)) : v)), k, cur, recs, (((v < 0n) && (!(al_truthy(al_vec_ref(bs, 4n))))) ? mapPut(bs, 4n, true) : bs));
      }
      case 4n:
      {
        return xaGcdBwd(tail(evs), 0n, k, cur, recs, bs);
      }
      case 5n:
      {
        const u = xaGcdLvUnion((al_eq(al_vec_ref(e, 1n), sym("all")) ? xaGcdIota(al_vec_ref(bs, 2n), null) : al_vec_ref(e, 1n)), k, cur, al_vec_ref(bs, 0n), 0n, null);
        return xaGcdBwd(tail(evs), head(u), k, cur, recs, ((al_truthy(tail(u)) && (!(al_truthy(al_vec_ref(bs, 4n))))) ? mapPut(bs, 4n, true) : bs));
      }
      case 6n:
      {
        const hu = (
          (al_vec_ref(bs, 1n) === null)
            ? cons(0n, null)
            : xaGcdLvUnion(al_vec_ref(bs, 1n), k, cur, al_vec_ref(bs, 0n), 0n, null)
        );
        const la = ((live | al_vec_ref(e, 2n)) | head(hu));
        const bs1 = ((al_truthy(tail(hu)) && (!(al_truthy(al_vec_ref(bs, 4n))))) ? mapPut(bs, 4n, true) : bs);
        return xaGcdBwd(tail(evs), la, k, cur, (
          al_eq(al_vec_ref(e, 3n), 1n)
            ? cons([al_vec_ref(e, 1n), la, k, al_vec_ref(e, 4n)], recs)
            : recs
        ), bs1);
      }
      case 7n:
      {
        const hu = xaGcdLvUnion(al_vec_ref(bs, 1n), k, cur, al_vec_ref(bs, 0n), 0n, null);
        const la = ((al_eq(al_vec_ref(e, 2n), 0n) ? live : 0n) | head(hu));
        const bs1 = ((al_truthy(tail(hu)) && (!(al_truthy(al_vec_ref(bs, 4n))))) ? mapPut(bs, 4n, true) : bs);
        return xaGcdBwd(tail(evs), la, k, cur, cons([al_vec_ref(e, 1n), la, k, al_vec_ref(e, 1n)], recs), bs1);
      }
      default:
      {
        return xaGcdBwd(tail(evs), live, k, cur, recs, bs);
      }
    }
  }
}

/** Iterate backward passes to a fixed point; returns (entry-live . records) or nil after 40 passes. */
export function xaGcdSolve(evs: unknown, nl: unknown, hids: unknown, old: unknown, n: unknown): unknown {
  if ((n > 40n)) {
    return null;
  } else {
    const r = xaGcdBwd(evs, 0n, nl, null, null, [old, hids, nl, null, null]);
    if ((al_truthy(al_vec_ref(r, 3n)) && al_truthy(al_vec_ref(r, 4n)))) {
      return xaGcdSolve(evs, nl, hids, vec(...(al_vec_ref(r, 0n))), al_wrap((n + 1n)));
    } else {
      return cons(al_vec_ref(r, 1n), al_vec_ref(r, 2n));
    }
  }
}

/** List of k zeros. */
export function xaGcdZeros(k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaGcdZeros(al_wrap((k - 1n)), cons(0n, acc));
  }
}

/**
 * Mask of GC slots unconditionally written (and never read before written) in the entry straight-line prefix
 * before the first label, branch, exit, or safepoint. `evs` is in reverse program order, so the entry prefix
 * is the final contiguous run of tag-0 `(vec 0 gen kill)` events.
 */
export function xaGcdEntryKill(evs: unknown, gen: unknown, kill: unknown): unknown {
  if ((evs === null)) {
    return (kill & (gen ^ -1n));
  } else {
    const e = head(evs);
    if ((al_vec_ref(e, 0n) === 0n)) {
      return xaGcdEntryKill(tail(evs), (al_vec_ref(e, 1n) | (gen & (al_vec_ref(e, 2n) ^ -1n))), (kill | al_vec_ref(e, 2n)));
    } else {
      return xaGcdEntryKill(tail(evs), 0n, 0n);
    }
  }
}

/**
 * Decide the count stores over the GC safepoint records in program order. BASE here is the count floor F: the
 * count in [rbp-8] never drops below it and slots below it stay valid (filled by the prologue or entry prefix, always
 * scanned). The count known to be in [rbp-8] is F at every block region start (label) and the stored need after each
 * store; a safepoint whose live slots reach past it stores its need (F or one past its highest live slot) after
 * nil-filling every dead slot between `l1` and `nd` (slots < `l1` were already scanned at every earlier safepoint in
 * this straight-line region, while slots >= `l1` may hold stale pointers from an earlier GC and must be nil-filled).
 */
export function xaGcdDecide(recs: unknown, l: unknown, rg: unknown, base: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    const rc = head(recs);
    const l1 = (al_eq(al_vec_ref(rc, 2n), rg) ? l : base);
    const le = al_vec_ref(rc, 1n);
    const h = xaGcdHibit(le, 0n);
    const nd = ((h > base) ? h : base);
    if ((l1 >= nd)) {
      return xaGcdDecide(tail(recs), l1, al_vec_ref(rc, 2n), base, acc);
    } else {
      return xaGcdDecide(tail(recs), nd, al_vec_ref(rc, 2n), base, cons([al_vec_ref(rc, 3n), (xaGcdLowmask(nd) & ((le | xaGcdLowmask(l1)) ^ -1n)), nd], acc));
    }
  }
}

/** Prepend nil stores for every slot in mask m (slot i lives at [rbp-16-8i]) onto a reversed accumulator. */
export function xaGcdEmitFills(m: unknown, i: unknown, acc: unknown): unknown {
  if ((m === 0n)) {
    return acc;
  } else if (((m & 1n) === 1n)) {
    return xaGcdEmitFills((m >> 1n), al_wrap((i + 1n)), cons([142n, 5n, al_wrap((-16n - al_wrap((8n * i)))), 7n], acc));
  } else {
    return xaGcdEmitFills((m >> 1n), al_wrap((i + 1n)), acc);
  }
}

/** Instruction indices of the labels, in id order (label events arrive in reverse program order, highest id first). */
export function xaGcdLabelPos(evs: unknown, acc: unknown): unknown {
  if ((evs === null)) {
    return acc;
  } else if (al_eq(al_vec_ref(head(evs), 0n), 1n)) {
    return xaGcdLabelPos(tail(evs), cons(al_vec_ref(head(evs), 2n), acc));
  } else {
    return xaGcdLabelPos(tail(evs), acc);
  }
}

/** Smallest index among label ids TS whose position is at or before instruction i, or -1. */
export function xaGcdMinBack(ts: unknown, pos: unknown, i: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    const q = al_vec_ref(pos, head(ts));
    return xaGcdMinBack(tail(ts), pos, i, (((q <= i) && ((acc < 0n) || (q < acc))) ? q : acc));
  }
}

/**
 * Back-edge intervals (start . end) of the event CFG: a local jump, jump-table jump (any label for 'all) or, with
 * landing pads HIDS, a safepoint that may reach a label at or before it closes a possible cycle [start, end].
 */
export function xaGcdBackEdges(evs: unknown, pos: unknown, hids: unknown, all: unknown, acc: unknown): unknown {
  if ((evs === null)) {
    return acc;
  } else {
    const e = head(evs);
    const tag = al_vec_ref(e, 0n);
    const b = (() => {
      switch (tag) {
        case 2n:
        case 3n:
        {
          if ((al_vec_ref(pos, al_vec_ref(e, 1n)) <= al_vec_ref(e, 2n))) {
            return al_vec_ref(pos, al_vec_ref(e, 1n));
          } else {
            return -1n;
          }
        }
        case 5n:
        {
          return xaGcdMinBack((al_eq(al_vec_ref(e, 1n), sym("all")) ? all : al_vec_ref(e, 1n)), pos, al_vec_ref(e, 2n), -1n);
        }
        case 6n:
        case 7n:
        {
          if ((hids === null)) {
            return -1n;
          } else {
            return xaGcdMinBack(hids, pos, al_vec_ref(e, 1n), -1n);
          }
        }
        default:
        {
          return -1n;
        }
      }
    })();
    return xaGcdBackEdges(tail(evs), pos, hids, all, ((b < 0n) ? acc : cons(cons(b, ((tag >= 6n) ? al_vec_ref(e, 1n) : al_vec_ref(e, 2n))), acc)));
  }
}

/**
 * True when position q starts a back-edge interval closed from hot code (before COLD): a loop head label. Jumps
 * from the out-of-line slow paths back into the body are returns from rare paths, not loops.
 */
export function xaGcdLoopHeadP(q: unknown, ivs: unknown, cold: unknown): unknown {
  if ((ivs === null)) {
    return null;
  } else if (((head(head(ivs)) === q) && (tail(head(ivs)) < cold))) {
    return true;
  } else {
    return xaGcdLoopHeadP(q, tail(ivs), cold);
  }
}

/**
 * Largest count needed by a hot GC safepoint record (before instruction COLD) in a loop head's block region (the
 * label opening its region is a back-edge target, so it runs on every iteration that passes the head), at least M.
 * Those needs become the count floor set once by the prologue instead of count stores repeated per iteration;
 * safepoints elsewhere in a loop (one arm of a dispatch, slow paths) keep count stores on their own paths.
 */
export function xaGcdLoopFloor(recs: unknown, cold: unknown, ivs: unknown, pos: unknown, m: unknown): unknown {
  if ((recs === null)) {
    return m;
  } else {
    const rc = head(recs);
    const h = xaGcdHibit(al_vec_ref(rc, 1n), 0n);
    const k = al_vec_ref(rc, 2n);
    return xaGcdLoopFloor(tail(recs), cold, ivs, pos, (
      ((h > m) &&
        (al_vec_ref(rc, 0n) < cold) &&
        (k > 0n) &&
        al_truthy(xaGcdLoopHeadP(al_vec_ref(pos, al_wrap((k - 1n))), ivs, cold)))
        ? h
        : m
    ));
  }
}

/** True when some GC safepoint record needs more than M slots. */
export function xaGcdNeedsAboveP(recs: unknown, m: unknown): unknown {
  if ((recs === null)) {
    return null;
  } else if ((xaGcdHibit(al_vec_ref(head(recs), 1n), 0n) > m)) {
    return true;
  } else {
    return xaGcdNeedsAboveP(tail(recs), m);
  }
}

/**
 * Push the instruction chunks onto the reversed accumulator ACC (the caller's code buffer), each planned
 * safepoint preceded by its nil fills and its count store.
 */
export function xaGcdRewrite(xs: unknown, chunks: unknown, i: unknown, plan: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    if ((chunks === null)) {
      return acc;
    } else {
      return xaGcdRewrite(head(chunks), tail(chunks), i, plan, acc);
    }
  } else if ((plan === null)) {
    return xaGcdRewrite(null, chunks, i, plan, xaRevPrepend(xs, acc));
  } else if ((i === head(head(plan)))) {
    const p = head(plan);
    return xaGcdRewrite(tail(xs), chunks, al_wrap((i + 1n)), tail(plan), cons(head(xs), cons([142n, 5n, -8n, nth(2n, p)], xaGcdEmitFills(nth(1n, p), 0n, acc))));
  } else {
    return xaGcdRewrite(tail(xs), chunks, al_wrap((i + 1n)), plan, cons(head(xs), acc));
  }
}

/**
 * Entry point. CHUNKS: a counted function's instructions after its prologue, as a list of forward instruction lists
 * (numeric opcodes; anything else makes the pass decline); NS: its GC slot count (slot i at [rbp-16-8i]); BASE:
 * slots 0..BASE-1 the prologue always fills (saved callee roots); DNEW/DOLD: the module data accumulator after and
 * before the function was compiled (its jump tables are the data entries in between, read only when it has an
 * indirect jump); NOGC: call targets that can neither collect nor unwind (map label -> t, nil = none); COLD: index of the first
 * instruction of the out-of-line cold code (slow paths), or a huge number. Returns (initmask plan count) for
 * xa-gcd-rewrite, or nil when the pass does not apply (keep the full nil-filling prologue). COUNT, the count the
 * prologue pushes, is the floor F: the largest need of the hot-code safepoints that may repeat inside a loop (BASE
 * when none). INITMASK = every non-base slot below F plus the slots read before written; PLAN = the count stores
 * raising the count above F where needed. nil when F = NS (that is the full prologue). In a function that
 * materializes the address of one of its own labels (a catch landing pad), every call and external jump may also
 * enter every such label.
 * Extended entry point returning `(initmask plan count ekill)` or nil when the pass declines (`ekill` is the entry
 * straight-line unconditionally-written slot mask, valid only for suppressing prologue nil-fills below the floor).
 */
export function xaGcdRunEx(chunks: unknown, ns: unknown, base: unknown, dnew: unknown, dold: unknown, nogc: unknown, cold: unknown): unknown {
  if (((ns <= base) || (ns > 50n) || (chunks === null))) {
    return null;
  } else {
    const lp = xaGcdLabelIds(head(chunks), tail(chunks), 0n, new Map(), null, null);
    const ids = head(lp);
    const hids = xaGcdLocalIds(nth(1n, lp), ids, null);
    const jt = (
      al_truthy(nth(2n, lp))
        ? xaGcdJtables(xaGcdNewData(dnew, dold, null), null, new Map())
        : new Map()
    );
    const st0 = [
      ids,
      al_bool((!(hids === null))),
      ns,
      ((nogc === null) ? new Map() : nogc),
      null,
      null,
      0n,
      null,
      null,
      tail(chunks),
      jt,
      0n
    ];
    const fw = xaGcdFwd(head(chunks), 0n, 0n, 0n, null, st0);
    if ((al_eq(fw, sym("bail")) || (!(nth(3n, lp) === al_len(ids))))) {
      return null;
    } else {
      const nl = al_len(ids);
      const sol = xaGcdSolve(head(fw), nl, hids, vec(...(xaGcdZeros(nl, null))), 0n);
      if ((sol === null)) {
        return null;
      } else {
        const fl = (
          (!(al_truthy(xaGcdNeedsAboveP(tail(sol), base))))
            ? base
            : (() => {
              const pos = vec(...(xaGcdLabelPos(head(fw), null)));
              return xaGcdLoopFloor(tail(sol), cold, xaGcdBackEdges(head(fw), pos, hids, xaGcdIota(nl, null), null), pos, base);
            })()
        );
        const ekill = ((fl <= base) ? 0n : xaGcdEntryKill(head(fw), 0n, 0n));
        const initm = (((xaGcdLowmask(fl) & (ekill ^ -1n)) | head(sol)) & (xaGcdLowmask(base) ^ -1n));
        const fullm = (xaGcdLowmask(ns) & (xaGcdLowmask(base) ^ -1n));
        if (((fl >= ns) && (initm === fullm))) {
          return null;
        } else {
          return [initm, ((fl >= ns) ? null : xaGcdDecide(tail(sol), fl, -1n, fl, null)), fl, ekill];
        }
      }
    }
  }
}

/** Public 3-tuple entry point returning `(initmask plan count)` or nil (see `xa-gcd-run-ex`). */
export function xaGcdRun(chunks: unknown, ns: unknown, base: unknown, dnew: unknown, dold: unknown, nogc: unknown, cold: unknown): unknown {
  const r = xaGcdRunEx(chunks, ns, base, dnew, dold, nogc, cold);
  if ((r === null)) {
    return null;
  } else {
    return [nth(0n, r), nth(1n, r), nth(2n, r)];
  }
}

/** Format a [base +/- disp] memory operand in Intel-syntax GAS assembly. */
export function xaGasMem(base: bigint, disp: bigint): string {
  const bn = xaRegName(base);
  if (al_equal(disp, 0n)) {
    return xaCat3("[", bn, "]");
  } else if ((disp > 0n)) {
    return xaCat5("[", bn, " + ", al_str(disp), "]");
  } else {
    const negd = (0n - disp);
    return xaCat5("[", bn, " - ", al_str(negd), "]");
  }
}

/** Format a scaled SIB [base + idx*scale +/- disp] memory operand in Intel-syntax GAS assembly. */
export function xaGasIdxmemDisp(base: bigint, idx: bigint, scale: bigint, disp: bigint): string {
  const bn = xaRegName(base);
  const iname = xaRegName(idx);
  const idxpart = (al_equal(scale, 1n) ? iname : (iname + ("*" + al_str(scale))));
  const dpart = (al_equal(disp, 0n) ? "" : ((disp > 0n) ? (" + " + al_str(disp)) : (" - " + al_str((0n - disp)))));
  return ("[" + (bn + (" + " + (idxpart + (dpart + "]")))));
}

/** Format a raw string's bytes as a comma-separated decimal list for GAS .byte directives. */
export function xaGasBytesLoop(s: string, idx: bigint, lim: bigint, acc: XaIrStrList): string {
  if ((idx >= lim)) {
    return xaJoinRev(acc);
  } else {
    const cc = al_at(s, idx);
    const piece = al_str(cc);
    if ((acc === null)) {
      return xaGasBytesLoop(s, al_wrap((idx + 1n)), lim, [piece]);
    } else {
      return xaGasBytesLoop(s, al_wrap((idx + 1n)), lim, cons(piece, cons(", ", acc)));
    }
  }
}

/** Map numeric ALU/shift/compare IR opcodes to their GAS Intel mnemonic strings. */
export function xaGasAluOp(op: bigint): string {
  switch (op) {
    case 23n:
    case 11n:
    {
      return "add";
    }
    case 24n:
    case 12n:
    {
      return "sub";
    }
    case 26n:
    case 31n:
    {
      return "and";
    }
    case 25n:
    case 32n:
    {
      return "or";
    }
    case 27n:
    case 33n:
    {
      return "xor";
    }
    case 29n:
    {
      return "adc";
    }
    case 30n:
    {
      return "sbb";
    }
    case 22n:
    case 10n:
    {
      return "cmp";
    }
    case 28n:
    case 13n:
    {
      return "test";
    }
    case 34n:
    {
      return "shl";
    }
    case 35n:
    {
      return "shr";
    }
    case 36n:
    {
      return "sar";
    }
    default:
    {
      return "imul";
    }
  }
}

/** Render a raw byte string as a GAS .byte directive line (or empty string if length 0). */
export function xaGasAscii(s: string): string {
  if ((al_len(s) === 0n)) {
    return "";
  } else {
    const body = xaGasBytesLoop(s, 0n, al_len(s), null);
    return xaCat3("  .byte ", body, "\n");
  }
}

/** Format a label ID as a GAS symbol name, prefixing numeric local labels with '.L'. */
export function xaGasLbl(lbl: unknown): unknown {
  if (numberp(lbl)) {
    return (".L" + al_str(lbl));
  } else {
    return lbl;
  }
}

/** Renders GAS lines for low opcodes (labels, moves, branches and ALU immediates). */
// local
function xaGasInstLow(op: unknown, ins: unknown): unknown {
  switch (op) {
    case 0n:
    {
      return (xaGasLbl(nth(1n, ins)) + ":\n");
    }
    case 1n:
    {
      return xaCat5("  mov ", xaRegName(nth(1n, ins)), ", ", xaRegName(nth(2n, ins)), "\n");
    }
    case 2n:
    {
      return xaGasRm("  mov ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 3n:
    {
      return xaGasMr("  mov qword ptr ", nth(1n, ins), nth(2n, ins), xaRegName(nth(3n, ins)));
    }
    case 4n:
    {
      return xaCat5("  mov ", xaRegName(nth(1n, ins)), ", ", al_str(nth(2n, ins)), "\n");
    }
    case 5n:
    case 6n:
    {
      return xaCat5("  j", nth(1n, ins), " ", xaGasLbl(nth(2n, ins)), "\n");
    }
    case 7n:
    case 8n:
    {
      return xaCat3("  jmp ", xaGasLbl(nth(1n, ins)), "\n");
    }
    case 9n:
    {
      return xaCat3("  call ", xaGasLbl(nth(1n, ins)), "\n");
    }
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    {
      return xaGasAluLine(("  " + xaGasAluOp(op)), xaRegName(nth(1n, ins)), al_str(nth(2n, ins)));
    }
    case 14n:
    {
      return xaGasLearm(nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 15n:
    {
      return xaCat5("  lea ", xaRegName(nth(1n, ins)), ", [rip + ", xaGasLbl(nth(2n, ins)), "]\n");
    }
    case 16n:
    {
      return xaCat5("  mov ", xaRegName(nth(1n, ins)), ", qword ptr [rip + ", xaGasLbl(nth(2n, ins)), "]\n");
    }
    case 17n:
    {
      return xaCat5("  mov qword ptr [rip + ", xaGasLbl(nth(1n, ins)), "], ", xaRegName(nth(2n, ins)), "\n");
    }
    case 18n:
    {
      return xaCat3("  push ", xaRegName(nth(1n, ins)), "\n");
    }
    case 19n:
    {
      return xaCat3("  pop ", xaRegName(nth(1n, ins)), "\n");
    }
    case 20n:
    {
      return xaCat3("  push ", al_str(nth(1n, ins)), "\n");
    }
    case 21n:
    {
      return "  ret\n";
    }
    case 38n:
    {
      return xaGasMovzxrm(nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 39n:
    {
      return xaGasMr("  mov byte ptr ", nth(1n, ins), nth(2n, ins), xaReg8Name(nth(3n, ins)));
    }
    case 40n:
    {
      return xaGasRxDisp("  movzx ", xaRegName(nth(1n, ins)), ", byte ptr ", nth(2n, ins), nth(3n, ins), 1n, xaIdxDisp(ins));
    }
    case 41n:
    {
      return xaGasXrDisp("  mov byte ptr ", nth(1n, ins), nth(2n, ins), 1n, xaIdxDisp(ins), xaReg8Name(nth(3n, ins)));
    }
    case 42n:
    {
      return xaGasRxDisp("  mov ", xaReg32Name(nth(1n, ins)), ", dword ptr ", nth(2n, ins), nth(3n, ins), 4n, xaIdxDisp(ins));
    }
    case 43n:
    {
      return xaGasXrDisp("  mov dword ptr ", nth(1n, ins), nth(2n, ins), 4n, xaIdxDisp(ins), xaReg32Name(nth(3n, ins)));
    }
    case 44n:
    {
      return xaGasRxDisp("  mov ", xaRegName(nth(1n, ins)), ", qword ptr ", nth(2n, ins), nth(3n, ins), 8n, xaIdxDisp(ins));
    }
    case 45n:
    {
      return xaGasXrDisp("  mov qword ptr ", nth(1n, ins), nth(2n, ins), 8n, xaIdxDisp(ins), xaRegName(nth(3n, ins)));
    }
    case 46n:
    {
      return xaCat3("  .quad ", al_str(nth(1n, ins)), "\n");
    }
    case 47n:
    {
      return xaCat3("  .quad ", xaGasLbl(nth(1n, ins)), "\n");
    }
    case 48n:
    {
      return xaGasAscii(nth(1n, ins));
    }
    case 49n:
    {
      return xaCat3("  .zero ", al_str(nth(1n, ins)), "\n");
    }
    case 50n:
    {
      return "  .p2align 3\n";
    }
    case 51n:
    {
      return "  .p2align 4\n";
    }
    case 52n:
    {
      return "  cqo\n";
    }
    case 53n:
    {
      return "  syscall\n";
    }
    case 54n:
    {
      return "  rep movsb\n";
    }
    case 55n:
    {
      return "  rep movsq\n";
    }
    case 56n:
    {
      return xaCat5("  mov ", xaReg32Name(nth(1n, ins)), ", ", xaReg32Name(nth(2n, ins)), "\n");
    }
    case 57n:
    {
      return xaCat3("  shl ", xaRegName(nth(1n, ins)), ", cl\n");
    }
    case 58n:
    {
      return xaCat3("  shr ", xaRegName(nth(1n, ins)), ", cl\n");
    }
    case 59n:
    {
      return xaCat3("  call ", xaRegName(nth(1n, ins)), "\n");
    }
    case 60n:
    {
      return xaCat3("  jmp ", xaRegName(nth(1n, ins)), "\n");
    }
    case 61n:
    {
      return xaCat3("  neg ", xaRegName(nth(1n, ins)), "\n");
    }
    case 62n:
    {
      return xaCat3("  not ", xaRegName(nth(1n, ins)), "\n");
    }
    case 63n:
    {
      return xaCat3("  mul ", xaRegName(nth(1n, ins)), "\n");
    }
    case 64n:
    {
      return xaCat3("  imul ", xaRegName(nth(1n, ins)), "\n");
    }
    case 65n:
    {
      return xaCat3("  div ", xaRegName(nth(1n, ins)), "\n");
    }
    case 66n:
    {
      return xaCat3("  idiv ", xaRegName(nth(1n, ins)), "\n");
    }
    case 67n:
    {
      return xaCat3("  sar ", xaRegName(nth(1n, ins)), ", cl\n");
    }
    case 68n:
    {
      return "  rdtsc\n";
    }
    case 69n:
    {
      return xaCat5("  popcnt ", xaRegName(nth(1n, ins)), ", ", xaRegName(nth(2n, ins)), "\n");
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
    case 37n:
    {
      return xaGasAluLine(("  " + xaGasAluOp(op)), xaRegName(nth(1n, ins)), xaRegName(nth(2n, ins)));
    }
    default:
    {
      return xaX64MirUnknownErr(op);
    }
  }
}

/** Renders GAS lines for mid opcodes (shifts, calls, 32-bit ops and SSE2 scalar ops). */
// local
function xaGasInstMid(op: unknown, ins: unknown): unknown {
  switch (op) {
    case 70n:
    {
      return xaCat5("  mov ", xaRegName(nth(1n, ins)), ", qword ptr gs:[", al_str(nth(2n, ins)), "]\n");
    }
    case 71n:
    {
      return xaCat5("  mov qword ptr gs:[", al_str(nth(1n, ins)), "], ", xaRegName(nth(2n, ins)), "\n");
    }
    case 72n:
    {
      return xaGasMr("  lock xadd qword ptr ", nth(1n, ins), nth(2n, ins), xaRegName(nth(3n, ins)));
    }
    case 73n:
    {
      return xaGasMr("  lock xchg qword ptr ", nth(1n, ins), nth(2n, ins), xaRegName(nth(3n, ins)));
    }
    case 74n:
    {
      return xaGasMr("  lock cmpxchg qword ptr ", nth(1n, ins), nth(2n, ins), xaRegName(nth(3n, ins)));
    }
    case 75n:
    {
      return "  pause\n";
    }
    case 76n:
    {
      return xaCat5("  cmov", nth(1n, ins), " ", xaRegName(nth(2n, ins)), xaCat3(", ", xaRegName(nth(3n, ins)), "\n"));
    }
    case 77n:
    {
      return xaCat5("  imul ", xaRegName(nth(1n, ins)), ", ", xaRegName(nth(2n, ins)), xaCat3(", ", al_str(nth(3n, ins)), "\n"));
    }
    case 78n:
    {
      return xaCat5("  bsf ", xaRegName(nth(1n, ins)), ", ", xaRegName(nth(2n, ins)), "\n");
    }
    case 79n:
    {
      return xaCat5("  movq ", xaXmmName(nth(1n, ins)), ", ", xaRegName(nth(2n, ins)), "\n");
    }
    case 80n:
    {
      return xaCat5("  movq ", xaRegName(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), "\n");
    }
    case 81n:
    {
      return xaGasMovdquxm(nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 82n:
    {
      return xaGasXx("  pcmpeqb ", nth(1n, ins), nth(2n, ins));
    }
    case 83n:
    {
      return xaGasXx("  por ", nth(1n, ins), nth(2n, ins));
    }
    case 84n:
    {
      return xaCat5("  pmovmskb ", xaReg32Name(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), "\n");
    }
    case 85n:
    {
      return xaGasXx("  punpcklqdq ", nth(1n, ins), nth(2n, ins));
    }
    case 86n:
    {
      return xaGasXx("  addsd ", nth(1n, ins), nth(2n, ins));
    }
    case 87n:
    {
      return xaGasXx("  subsd ", nth(1n, ins), nth(2n, ins));
    }
    case 88n:
    {
      return xaGasXx("  mulsd ", nth(1n, ins), nth(2n, ins));
    }
    case 89n:
    {
      return xaGasXx("  divsd ", nth(1n, ins), nth(2n, ins));
    }
    case 90n:
    {
      return xaGasXx("  sqrtsd ", nth(1n, ins), nth(2n, ins));
    }
    case 91n:
    {
      return xaGasXx("  ucomisd ", nth(1n, ins), nth(2n, ins));
    }
    case 92n:
    {
      return xaCat5("  cvtsi2sd ", xaXmmName(nth(1n, ins)), ", ", xaRegName(nth(2n, ins)), "\n");
    }
    case 93n:
    {
      return xaCat5("  cvttsd2si ", xaRegName(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), "\n");
    }
    case 94n:
    {
      return xaGasXx("  movsd ", nth(1n, ins), nth(2n, ins));
    }
    case 95n:
    {
      return xaGasMovsdxm(nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 96n:
    {
      return xaGasMr("  movsd qword ptr ", nth(1n, ins), nth(2n, ins), xaXmmName(nth(3n, ins)));
    }
    case 97n:
    {
      return xaGasXm("  movupd ", "xmmword ptr ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 98n:
    {
      return xaGasMr("  movupd xmmword ptr ", nth(1n, ins), nth(2n, ins), xaXmmName(nth(3n, ins)));
    }
    case 99n:
    {
      return xaGasXx("  addpd ", nth(1n, ins), nth(2n, ins));
    }
    case 100n:
    {
      return xaGasXx("  mulpd ", nth(1n, ins), nth(2n, ins));
    }
    case 101n:
    {
      return xaGasXx("  unpcklpd ", nth(1n, ins), nth(2n, ins));
    }
    case 102n:
    {
      return xaGasXx("  unpckhpd ", nth(1n, ins), nth(2n, ins));
    }
    case 103n:
    {
      return "  cpuid\n";
    }
    case 104n:
    {
      return "  xgetbv\n";
    }
    case 105n:
    {
      return "  vzeroupper\n";
    }
    case 106n:
    {
      return xaGasYm("  vmovupd ", "ymmword ptr ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 107n:
    {
      return xaGasMr("  vmovupd ymmword ptr ", nth(1n, ins), nth(2n, ins), xaYmmName(nth(3n, ins)));
    }
    case 108n:
    {
      return xaGasYyy("  vaddpd ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 109n:
    {
      return xaGasYyy("  vmulpd ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 110n:
    {
      return xaGasPackedFma("  vfmadd231pd ", ins);
    }
    case 111n:
    {
      return xaGasYm("  vbroadcastsd ", "qword ptr ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 112n:
    {
      return xaCat5("  vextractf128 ", xaXmmName(nth(1n, ins)), ", ", xaYmmName(nth(2n, ins)), xaCat3(", ", al_str(nth(3n, ins)), "\n"));
    }
    case 113n:
    {
      return xaGasYyy("  vpxor ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 114n:
    {
      return xaGasXm("  movss ", "dword ptr ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 115n:
    {
      return xaGasMr("  movss dword ptr ", nth(1n, ins), nth(2n, ins), xaXmmName(nth(3n, ins)));
    }
    case 116n:
    {
      return xaGasXx("  cvtss2sd ", nth(1n, ins), nth(2n, ins));
    }
    case 117n:
    {
      return xaGasXx("  cvtsd2ss ", nth(1n, ins), nth(2n, ins));
    }
    case 118n:
    {
      return xaGasXx("  addss ", nth(1n, ins), nth(2n, ins));
    }
    case 119n:
    {
      return xaGasXx("  mulss ", nth(1n, ins), nth(2n, ins));
    }
    default:
    {
      return xaX64MirUnknownErr(op);
    }
  }
}

/** Renders GAS lines for high opcodes (AVX, packed, SHA-NI, GS-base and setcc ops). */
// local
function xaGasInstHigh(op: unknown, ins: unknown): unknown {
  switch (op) {
    case 135n:
    {
      return xaCat5("  mov ", xaReg32Name(nth(1n, ins)), ", dword ptr ", xaGasMem(nth(2n, ins), nth(3n, ins)), "\n");
    }
    case 261n:
    {
      return xaCat5("  movsxd ", xaRegName(nth(1n, ins)), ", dword ptr ", xaGasMem(nth(2n, ins), nth(3n, ins)), "\n");
    }
    case 263n:
    {
      return xaCat5("  bt ", xaRegName(nth(1n, ins)), ", ", xaRegName(nth(2n, ins)), "\n");
    }
    case 266n:
    {
      return xaCat5("  add ", xaReg32Name(nth(1n, ins)), ", ", al_str(nth(2n, ins)), "\n");
    }
    case 136n:
    {
      return xaCat5("  mov dword ptr ", xaGasMem(nth(1n, ins), nth(2n, ins)), ", ", xaReg32Name(nth(3n, ins)), "\n");
    }
    case 137n:
    {
      return xaCat5("  ror ", xaReg32Name(nth(1n, ins)), ", ", al_str(nth(2n, ins)), "\n");
    }
    case 183n:
    {
      return xaCat5("  ror ", xaRegName(nth(1n, ins)), ", ", al_str(nth(2n, ins)), "\n");
    }
    case 187n:
    {
      return xaGasRxDisp("  mov ", xaRegName(nth(1n, ins)), ", qword ptr ", nth(2n, ins), nth(3n, ins), 1n, xaIdxDisp(ins));
    }
    case 188n:
    {
      return xaGasXrDisp("  mov qword ptr ", nth(1n, ins), nth(2n, ins), 1n, xaIdxDisp(ins), xaRegName(nth(3n, ins)));
    }
    case 196n:
    {
      return xaGasXidx("  movsd ", "qword ptr ", ins);
    }
    case 197n:
    {
      return xaGasXidx("  movss ", "dword ptr ", ins);
    }
    case 210n:
    case 211n:
    {
      return xaGasVsib(ins);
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
      return xaGasFpx(op, ins);
    }
    case 227n:
    {
      return "  in al, dx\n";
    }
    case 228n:
    {
      return "  in ax, dx\n";
    }
    case 229n:
    {
      return "  in eax, dx\n";
    }
    case 230n:
    {
      return "  out dx, al\n";
    }
    case 231n:
    {
      return "  out dx, ax\n";
    }
    case 232n:
    {
      return "  out dx, eax\n";
    }
    case 233n:
    {
      return "  rdmsr\n";
    }
    case 234n:
    {
      return "  wrmsr\n";
    }
    case 235n:
    {
      return xaCat3("  rdrand ", xaRegName(nth(1n, ins)), "\n");
    }
    case 236n:
    {
      return xaCat3("  rdseed ", xaRegName(nth(1n, ins)), "\n");
    }
    case 237n:
    {
      return "  hlt\n";
    }
    case 191n:
    {
      if (pairp(tail(ins))) {
        return ("  .skip " + al_str(nth(1n, ins)) + ", 0x90\n");
      } else {
        return "  .p2align 5\n";
      }
    }
    case 267n:
    {
      if (pairp(tail(ins))) {
        return ("  .skip " + al_str(nth(1n, ins)) + ", 0x90\n");
      } else {
        return "  .p2align 6\n";
      }
    }
    case 189n:
    {
      return xaCat5("  tzcnt ", xaRegName(nth(1n, ins)), ", ", xaRegName(nth(2n, ins)), "\n");
    }
    case 190n:
    {
      return xaGasXrDisp(("  " + xaGasAluOp(nth(5n, ins)) + " qword ptr "), nth(1n, ins), nth(2n, ins), 1n, nth(4n, ins), xaRegName(nth(3n, ins)));
    }
    case 138n:
    {
      return xaCat3("  bswap ", xaReg32Name(nth(1n, ins)), "\n");
    }
    case 207n:
    {
      return xaCat3("  bswap ", xaRegName(nth(1n, ins)), "\n");
    }
    case 139n:
    {
      return xaCat5("  bsr ", xaRegName(nth(1n, ins)), ", ", xaRegName(nth(2n, ins)), "\n");
    }
    case 120n:
    {
      return xaGasRxDisp("  movsxd ", xaRegName(nth(1n, ins)), ", dword ptr ", nth(2n, ins), nth(3n, ins), 4n, xaIdxDisp(ins));
    }
    case 121n:
    {
      return xaGasYm("  vmovups ", "ymmword ptr ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 134n:
    {
      return xaGasYm("  vcvtps2pd ", "xmmword ptr ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 122n:
    {
      return xaGasMr("  vmovups ymmword ptr ", nth(1n, ins), nth(2n, ins), xaYmmName(nth(3n, ins)));
    }
    case 123n:
    {
      return xaGasYyy("  vaddps ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 124n:
    {
      return xaGasYyy("  vmulps ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 125n:
    {
      return xaGasPackedFma("  vfmadd231ps ", ins);
    }
    case 126n:
    {
      return xaGasYm("  vbroadcastss ", "dword ptr ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 127n:
    {
      return xaGasYm("  vmovdqu ", "ymmword ptr ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 128n:
    {
      return xaGasMr("  vmovdqu ymmword ptr ", nth(1n, ins), nth(2n, ins), xaYmmName(nth(3n, ins)));
    }
    case 129n:
    {
      return xaGasYyy("  vpaddd ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 130n:
    {
      return xaGasYyy("  vpmulld ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 131n:
    {
      return xaGasYyy("  vpcmpeqb ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 132n:
    {
      return xaCat5("  vpmovmskb ", xaReg32Name(nth(1n, ins)), ", ", xaYmmName(nth(2n, ins)), "\n");
    }
    case 133n:
    {
      return xaCat5("  vpbroadcastb ", xaYmmName(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), "\n");
    }
    case 140n:
    {
      return xaCat5("  set", nth(1n, ins), " ", xaReg8Name(nth(2n, ins)), "\n");
    }
    case 141n:
    {
      return xaCat5("  movzx ", xaReg32Name(nth(1n, ins)), ", ", xaReg8Name(nth(1n, ins)), "\n");
    }
    case 142n:
    {
      return xaGasMr("  mov qword ptr ", nth(1n, ins), nth(2n, ins), al_str(nth(3n, ins)));
    }
    case 143n:
    {
      return xaCat5("  movsx ", xaRegName(nth(1n, ins)), ", word ptr ", xaGasMem(nth(2n, ins), nth(3n, ins)), "\n");
    }
    case 144n:
    {
      return xaGasMr("  mov word ptr ", nth(1n, ins), nth(2n, ins), xaReg16Name(nth(3n, ins)));
    }
    case 145n:
    {
      return xaGasMovsxRr(nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 148n:
    {
      return xaCat5("  lea ", xaRegName(nth(1n, ins)), ", ", xaGasIdxmemDisp(nth(2n, ins), nth(3n, ins), al_wrap((1n << (nth(4n, ins) & 63n))), nth(5n, ins)), "\n");
    }
    case 150n:
    {
      return xaCat5("  mov qword ptr gs:[", al_str(nth(1n, ins)), "], ", al_str(nth(2n, ins)), "\n");
    }
    case 151n:
    {
      return xaGasMr("  movdqu xmmword ptr ", nth(1n, ins), nth(2n, ins), xaXmmName(nth(3n, ins)));
    }
    case 152n:
    case 153n:
    case 154n:
    case 156n:
    case 159n:
    case 160n:
    case 168n:
    case 169n:
    case 170n:
    case 179n:
    case 181n:
    case 184n:
    case 185n:
    case 192n:
    case 193n:
    case 194n:
    case 195n:
    case 198n:
    case 199n:
    case 200n:
    case 201n:
    case 202n:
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
      return xaGasXx((() => {
        switch (op) {
          case 152n:
          {
            return "  movdqa ";
          }
          case 153n:
          {
            return "  punpckhqdq ";
          }
          case 154n:
          {
            return "  paddd ";
          }
          case 156n:
          {
            return "  pshufb ";
          }
          case 159n:
          {
            return "  sha256msg1 ";
          }
          case 160n:
          {
            return "  sha256msg2 ";
          }
          case 168n:
          {
            return "  pxor ";
          }
          case 169n:
          {
            return "  addps ";
          }
          case 170n:
          {
            return "  mulps ";
          }
          case 179n:
          {
            return "  paddb ";
          }
          case 181n:
          {
            return "  pcmpgtb ";
          }
          case 184n:
          {
            return "  minsd ";
          }
          case 185n:
          {
            return "  maxsd ";
          }
          case 192n:
          {
            return "  paddq ";
          }
          case 193n:
          {
            return "  psubq ";
          }
          case 194n:
          {
            return "  subpd ";
          }
          case 195n:
          {
            return "  pand ";
          }
          case 198n:
          {
            return "  subps ";
          }
          case 199n:
          {
            return "  psubd ";
          }
          case 200n:
          {
            return "  minps ";
          }
          case 201n:
          {
            return "  minpd ";
          }
          case 202n:
          {
            return "  maxps ";
          }
          case 203n:
          {
            return "  maxpd ";
          }
          case 204n:
          {
            return "  pcmpgtd ";
          }
          case 205n:
          {
            return "  pmuludq ";
          }
          case 206n:
          {
            return "  punpckldq ";
          }
          case 208n:
          {
            return "  divpd ";
          }
          case 209n:
          {
            return "  sqrtpd ";
          }
          case 240n:
          {
            return "  sha1nexte ";
          }
          case 241n:
          {
            return "  sha1msg1 ";
          }
          default:
          {
            return "  sha1msg2 ";
          }
        }
      })(), nth(1n, ins), nth(2n, ins));
    }
    case 155n:
    {
      return xaCat5("  pshufd ", xaXmmName(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), xaCat3(", ", al_str(nth(3n, ins)), "\n"));
    }
    case 157n:
    {
      return xaCat5("  palignr ", xaXmmName(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), xaCat3(", ", al_str(nth(3n, ins)), "\n"));
    }
    case 262n:
    {
      return xaCat5("  roundsd ", xaXmmName(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), xaCat3(", ", al_str(nth(3n, ins)), "\n"));
    }
    case 158n:
    {
      return xaCat5("  sha256rnds2 ", xaXmmName(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), ", xmm0\n");
    }
    case 239n:
    {
      return xaCat5("  sha1rnds4 ", xaXmmName(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), xaCat3(", ", al_str(nth(3n, ins)), "\n"));
    }
    case 243n:
    {
      return "  rep stosb\n";
    }
    case 244n:
    {
      return "  rep stosq\n";
    }
    case 245n:
    {
      return xaCat5("  movzx ", xaRegName(nth(1n, ins)), ", word ptr ", xaGasMem(nth(2n, ins), nth(3n, ins)), "\n");
    }
    case 246n:
    {
      return xaGasRxDisp("  movzx ", xaRegName(nth(1n, ins)), ", word ptr ", nth(2n, ins), nth(3n, ins), 1n, xaIdxDisp(ins));
    }
    case 247n:
    {
      return xaGasRxDisp("  mov ", xaReg32Name(nth(1n, ins)), ", dword ptr ", nth(2n, ins), nth(3n, ins), 1n, xaIdxDisp(ins));
    }
    case 248n:
    {
      return xaGasXrDisp("  mov dword ptr ", nth(1n, ins), nth(2n, ins), 1n, xaIdxDisp(ins), xaReg32Name(nth(3n, ins)));
    }
    case 161n:
    {
      return xaGasXxx("  vfmadd231sd ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 162n:
    {
      return xaGasXxx("  vfmadd231ss ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 163n:
    {
      return xaCat5("  xor ", xaReg32Name(nth(1n, ins)), ", ", xaReg32Name(nth(2n, ins)), "\n");
    }
    case 164n:
    {
      return xaCat5("  vmovapd ", xaYmmName(nth(1n, ins)), ", ", xaYmmName(nth(2n, ins)), "\n");
    }
    case 165n:
    {
      return xaCat5("  vbroadcastsd ", xaYmmName(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), "\n");
    }
    case 166n:
    {
      return xaCat5("  vbroadcastss ", xaYmmName(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), "\n");
    }
    case 167n:
    {
      return xaCat5("  vcvtps2pd ", xaYmmName(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), "\n");
    }
    case 171n:
    {
      return xaGasYm("  vpmovsxdq ", "xmmword ptr ", nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 173n:
    {
      return xaCat5("  vpmovsxdq ", xaYmmName(nth(1n, ins)), ", ", xaXmmName(nth(2n, ins)), "\n");
    }
    case 172n:
    case 174n:
    case 175n:
    case 176n:
    case 212n:
    case 213n:
    {
      return xaGasYyy((() => {
        switch (op) {
          case 172n:
          {
            return "  vpaddq ";
          }
          case 174n:
          {
            return "  vpor ";
          }
          case 175n:
          {
            return "  vfmadd213pd ";
          }
          case 176n:
          {
            return "  vfmadd213ps ";
          }
          case 212n:
          {
            return "  vsubpd ";
          }
          default:
          {
            return "  vdivpd ";
          }
        }
      })(), nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
    case 177n:
    {
      return xaCat3("  rdgsbase ", xaRegName(nth(1n, ins)), "\n");
    }
    case 178n:
    {
      return xaCat3("  wrgsbase ", xaRegName(nth(1n, ins)), "\n");
    }
    case 180n:
    {
      return xaCat5("  movdqu ", xaXmmName(nth(1n, ins)), ", xmmword ptr [rip + ", xaGasLbl(nth(2n, ins)), "]\n");
    }
    case 214n:
    {
      return xaCat5("  vsqrtpd ", xaYmmName(nth(1n, ins)), ", ", xaYmmName(nth(2n, ins)), "\n");
    }
    case 238n:
    {
      return xaCat3("  div ", xaReg32Name(nth(1n, ins)), "\n");
    }
    case 186n:
    {
      switch (nth(1n, ins)) {
        case 0n:
        {
          return "  lfence\n";
        }
        case 1n:
        {
          return "  sfence\n";
        }
        case 2n:
        {
          return "  mfence\n";
        }
        default:
        {
          throw new Error(("xa-gas-inst: invalid fence kind: " + al_str(nth(1n, ins))));
        }
      }
    }
    case 182n:
    {
      throw new Error("xa-gas-inst: op 182 is the Win64 page-probe pseudo-op, valid only in a Win64 object");
    }
    default:
    {
      return xaX64MirUnknownErr(op);
    }
  }
}

/** Render one normalized x86-64 IR instruction as an Intel-syntax GAS assembly line. */
export function xaGasInst(ins: unknown): unknown {
  const op = head(ins);
  if ((op < 70n)) {
    return xaGasInstLow(op, ins);
  } else if ((op < 120n)) {
    return xaGasInstMid(op, ins);
  } else if ((((op >= 249n) && (op <= 260n)) ||
    (op === 264n) ||
    (op === 265n) ||
    ((op >= 268n) && (op <= 272n)))) {
    return xaGasAvx2Int(op, ins);
  } else {
    return xaGasInstHigh(op, ins);
  }
}

/** Render a register-to-register sign-extension (8/16/32 -> 64) in Intel-syntax GAS. */
export function xaGasMovsxRr(wty: unknown, rd: unknown, rs: unknown): unknown {
  const dn = xaRegName(rd);
  switch (wty) {
    case 32n:
    {
      return xaCat5("  movsxd ", dn, ", ", xaReg32Name(rs), "\n");
    }
    case 16n:
    {
      return xaCat5("  movsx ", dn, ", ", xaReg16Name(rs), "\n");
    }
    default:
    {
      return xaCat5("  movsx ", dn, ", ", xaReg8Name(rs), "\n");
    }
  }
}

/** Render a 64-bit memory-to-register load instruction line in Intel-syntax GAS. */
export function xaGasRm(pfx: unknown, dst: unknown, base: unknown, disp: unknown): unknown {
  const m = xaGasMem(base, disp);
  return xaCat5(pfx, xaRegName(dst), ", qword ptr ", m, "\n");
}

/** Render a base+disp lea instruction line in Intel-syntax GAS. */
export function xaGasLearm(dst: unknown, base: unknown, disp: unknown): unknown {
  const m = xaGasMem(base, disp);
  return xaCat5("  lea ", xaRegName(dst), ", ", m, "\n");
}

/** Render a register/immediate-to-memory store instruction line in Intel-syntax GAS. */
export function xaGasMr(pfx: unknown, base: unknown, disp: unknown, rname: unknown): unknown {
  const m = xaGasMem(base, disp);
  return xaCat5(pfx, m, ", ", rname, "\n");
}

/** Render an indexed SIB memory-to-register load with optional displacement in GAS. */
export function xaGasRxDisp(pfx: unknown, rname: unknown, mid: unknown, base: unknown, idx: unknown, sc: unknown, disp: unknown): unknown {
  const m = xaGasIdxmemDisp(base, idx, sc, disp);
  return xaCat5(pfx, rname, mid, m, "\n");
}

/** Render a scalar SSE SIB load `(196|197 xmm base idx disp sc)` as `movsd/movss xmmN, ptr [base + idx*2^sc + disp]`. */
export function xaGasXidx(pfx: unknown, ptr: unknown, ins: unknown): unknown {
  const m = xaGasIdxmemDisp(nth(2n, ins), nth(3n, ins), al_wrap((1n << (nth(5n, ins) & 63n))), nth(4n, ins));
  return xaCat5(pfx, xaXmmName(nth(1n, ins)), (", " + ptr), m, "\n");
}

/**
 * Render a SIB vector move, load `(210 x base idx disp sc kind)` or store `(211 base idx x disp sc kind)`, as
 * movupd / movdqu (xmmword, kinds 0 / 1) or vmovupd / vmovdqu (ymmword, kinds 2 / 3).
 */
export function xaGasVsib(ins: unknown): unknown {
  const stP = al_bool((head(ins) === 211n));
  const k = nth(6n, ins);
  const r = (al_truthy(stP) ? nth(3n, ins) : nth(1n, ins));
  const rn = ((k >= 2n) ? xaYmmName(r) : xaXmmName(r));
  const m = (((k >= 2n) ? "ymmword ptr " : "xmmword ptr ") + xaGasIdxmemDisp((al_truthy(stP) ? nth(1n, ins) : nth(2n, ins)), (al_truthy(stP) ? nth(2n, ins) : nth(3n, ins)), al_wrap((1n << (nth(5n, ins) & 63n))), nth(4n, ins)));
  const mn = (() => {
    switch (k) {
      case 0n:
      {
        return "  movupd ";
      }
      case 1n:
      {
        return "  movdqu ";
      }
      case 2n:
      {
        return "  vmovupd ";
      }
      default:
      {
        return "  vmovdqu ";
      }
    }
  })();
  if (al_truthy(stP)) {
    return xaCat5(mn, m, ", ", rn, "\n");
  } else {
    return xaCat5(mn, rn, ", ", m, "\n");
  }
}

/** Render an indexed SIB register-to-memory store with optional displacement in GAS. */
export function xaGasXrDisp(pfx: unknown, base: unknown, idx: unknown, sc: unknown, disp: unknown, rname: unknown): unknown {
  const m = xaGasIdxmemDisp(base, idx, sc, disp);
  return xaCat5(pfx, m, ", ", rname, "\n");
}

/** Render a zero-extending byte memory load (movzx r64, byte ptr [base+disp]) in GAS. */
export function xaGasMovzxrm(dst: unknown, base: unknown, disp: unknown): unknown {
  const m = xaGasMem(base, disp);
  return xaCat5("  movzx ", xaRegName(dst), ", byte ptr ", m, "\n");
}

/** Render an XMM memory-load instruction line with explicit pointer width in GAS. */
export function xaGasXm(pfx: unknown, ptr: unknown, xmm: unknown, base: unknown, disp: unknown): unknown {
  const m = xaGasMem(base, disp);
  return xaCat5(pfx, xaXmmName(xmm), (", " + ptr), m, "\n");
}

/** Render an unaligned 128-bit movdqu XMM load in Intel-syntax GAS. */
export function xaGasMovdquxm(xmm: unknown, base: unknown, disp: unknown): unknown {
  return xaGasXm("  movdqu ", "xmmword ptr ", xmm, base, disp);
}

/** Render a scalar 64-bit movsd XMM load in Intel-syntax GAS. */
export function xaGasMovsdxm(xmm: unknown, base: unknown, disp: unknown): unknown {
  return xaGasXm("  movsd ", "qword ptr ", xmm, base, disp);
}

/** Render a two-operand XMM-to-XMM SSE instruction line in Intel-syntax GAS. */
export function xaGasXx(pfx: unknown, xdst: unknown, xsrc: unknown): unknown {
  return xaCat5(pfx, xaXmmName(xdst), ", ", xaXmmName(xsrc), "\n");
}

/** Render a YMM memory-load/broadcast AVX instruction line in Intel-syntax GAS. */
export function xaGasYm(pfx: unknown, ptr: unknown, ymm: unknown, base: unknown, disp: unknown): unknown {
  const m = xaGasMem(base, disp);
  return xaCat5(pfx, xaYmmName(ymm), (", " + ptr), m, "\n");
}

/** Render a three-operand YMM AVX/AVX2/FMA instruction line in Intel-syntax GAS. */
export function xaGasYyy(pfx: unknown, ydst: unknown, ysrc1: unknown, ysrc2: unknown): unknown {
  return xaCat5(pfx, xaYmmName(ydst), ", ", xaYmmName(ysrc1), xaCat3(", ", xaYmmName(ysrc2), "\n"));
}

/** Render a scalar three-operand VEX instruction with XMM operands in Intel syntax. */
export function xaGasXxx(pfx: unknown, dst: unknown, src1: unknown, src2: unknown): unknown {
  return xaCat5(pfx, xaXmmName(dst), ", ", xaXmmName(src1), xaCat3(", ", xaXmmName(src2), "\n"));
}

/** Packed FMA defaults to YMM for legacy runtime kernels; an explicit zero selects XMM. */
// local
function xaGasPackedFma(pfx: unknown, ins: unknown): unknown {
  const d = nth(1n, ins);
  const a = nth(2n, ins);
  const b = nth(3n, ins);
  if (al_equal(nth(4n, ins), 0n)) {
    return xaGasXxx(pfx, d, a, b);
  } else {
    return xaGasYyy(pfx, d, a, b);
  }
}

/** Render the SIMD forms used by signed dot, scalar negated FMA and F16C conversion. */
export function xaGasFpx(op: unknown, ins: unknown): unknown {
  const d = nth(1n, ins);
  const s = nth(2n, ins);
  const u = nth(3n, ins);
  const pfx = nth(
    al_wrap((op - 215n)),
    [
      "  vfnmadd231sd ",
      "  vfnmadd231ss ",
      "  pmaddwd ",
      "  punpcklbw ",
      "  punpckhbw ",
      "  psraw ",
      "  shufps ",
      "  packssdw ",
      "  cmpps ",
      "  pandn ",
      "  vcvtph2ps ",
      "  vcvtps2ph "
    ]
  );
  switch (op) {
    case 215n:
    case 216n:
    {
      return xaGasXxx(pfx, d, s, u);
    }
    case 220n:
    {
      return xaCat5(pfx, xaXmmName(d), ", ", al_str(s), "\n");
    }
    case 221n:
    case 223n:
    case 226n:
    {
      if (((op === 226n) && (!(al_equal(u, 0n))))) {
        throw new Error("vcvtps2ph requires the RNE immediate 0");
      } else {
        return (pfx + xaXmmName(d) + ", " + xaXmmName(s) + ", " + al_str(u) + "\n");
      }
    }
    default:
    {
      return xaGasXx(pfx, d, s);
    }
  }
}

/** Format a generic two-operand Intel-syntax GAS ALU instruction line. */
export function xaGasAluLine(pfx: string, lhs: string, rhs: string): string {
  const head_2 = (pfx + " ");
  const tail_2 = (", " + rhs);
  return xaCat4(head_2, lhs, tail_2, "\n");
}

/** Tail-recursively render an entire normalized IR list into Intel-syntax GAS text. */
export function xaEmitGasLoop(insts: readonly unknown[], acc: XaIrStrList): string {
  if ((insts === null)) {
    return xaJoinRev(acc);
  } else {
    return xaEmitGasLoop(tail(insts), cons(xaGasInst(head(insts)), acc));
  }
}

/** Emit a complete Linux x86-64 .s assembly file (.text, .data, .bss) for optional GAS cross-checks. */
export function xaEmitGas(codeinsts: readonly unknown[], datainsts: readonly unknown[], bsssize: bigint): string {
  const hdr = ".intel_syntax noprefix\n.text\n.global _start\n";
  const ctxt = xaEmitGasLoop(xaX64CompactTcStores(xaNormInsts(codeinsts)), null);
  const dhdr = "\n.data\n.p2align 3\n";
  const dtxt = xaEmitGasLoop(xaNormInsts(datainsts), null);
  const btxt = xaCat3("\n.bss\n.p2align 3\nxa_bss_base:\n  .zero ", al_str(bsssize), "\n");
  return xaCat5(hdr, ctxt, dhdr, dtxt, btxt);
}

/** Size & raw byte encoding for 32-bit `add r32, imm` (`op 266`, sets 32-bit OF/ZF and zero-extends dst). */
export function xaAdd32riSize(dst: bigint, imm: bigint): bigint {
  const hi = xaRegHi(dst);
  if (al_truthy(xaI8Fits(imm))) {
    return al_wrap((3n + hi));
  } else if ((dst === 0n)) {
    return 5n;
  } else {
    return al_wrap((6n + hi));
  }
}

export function xaEncAdd32riRaw(dst: unknown, imm: unknown, acc: unknown): unknown {
  const d = (
    (numberp(dst) && (dst >= 0n) && (dst <= 15n))
      ? dst
      : (() => { throw new Error("add32-ri: reg out of range"); })()
  );
  const hi = xaRegHi(d);
  const mrm = xaModrm(3n, 0n, xaRegLo(d));
  if (al_truthy(xaI8Fits(imm))) {
    if ((hi === 0n)) {
      return cons(xaPk3(131n, mrm, imm), acc);
    } else {
      return cons(xaPk4(65n, 131n, mrm, imm), acc);
    }
  } else if ((d === 0n)) {
    return cons(xaPk1U32(5n, xaChkI32(imm, "add32-ri")), acc);
  } else if ((hi === 0n)) {
    return cons(xaPk2U32(129n, mrm, xaChkI32(imm, "add32-ri")), acc);
  } else {
    return cons(xaPk3U32(65n, 129n, mrm, xaChkI32(imm, "add32-ri")), acc);
  }
}

