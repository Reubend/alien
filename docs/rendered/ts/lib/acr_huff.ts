// [Alien pure view (ts) | 16 fns, 2 structs | 0 effectful]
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

import * as res from "./result";

export namespace acr_huff {
  // export: hufftable, make-hufftable, hufftable-codes, hufftable-lens, hufftable-left, hufftable-right, hufftable-syms, acr-huff-build-table, acr-huff-encode-with, acr-huff-encode, acr-huff-decode-range-with, acr-huff-decode-limit, acr-huff-decode

  /** Precomputed canonical RFC 7541 Appendix B encode codewords and binary decode trie. */
  export interface HuffTable {
    readonly codes: bigint[];
    readonly lens: readonly bigint[];
    readonly left: bigint[];
    readonly right: bigint[];
    readonly syms: bigint[];
  }

  /** Mutable-style accumulator record passed while building the 520-node Huffman decode trie. */
  export interface HuffTrieAcc {
    readonly left: bigint[];
    readonly right: bigint[];
    readonly syms: bigint[];
    readonly alloc: bigint;
  }

  /** Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256). */
  // local
  function huffBitlensVec(): readonly bigint[] {
    return [
      13n,
      23n,
      28n,
      28n,
      28n,
      28n,
      28n,
      28n,
      28n,
      24n,
      30n,
      28n,
      28n,
      30n,
      28n,
      28n,
      28n,
      28n,
      28n,
      28n,
      28n,
      28n,
      30n,
      28n,
      28n,
      28n,
      28n,
      28n,
      28n,
      28n,
      28n,
      28n,
      6n,
      10n,
      10n,
      12n,
      13n,
      6n,
      8n,
      11n,
      10n,
      10n,
      8n,
      11n,
      8n,
      6n,
      6n,
      6n,
      5n,
      5n,
      5n,
      6n,
      6n,
      6n,
      6n,
      6n,
      6n,
      6n,
      7n,
      8n,
      15n,
      6n,
      12n,
      10n,
      13n,
      6n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      7n,
      8n,
      7n,
      8n,
      13n,
      19n,
      13n,
      14n,
      6n,
      15n,
      5n,
      6n,
      5n,
      6n,
      5n,
      6n,
      6n,
      6n,
      5n,
      7n,
      7n,
      6n,
      6n,
      6n,
      5n,
      6n,
      7n,
      6n,
      5n,
      5n,
      6n,
      7n,
      7n,
      7n,
      7n,
      7n,
      15n,
      11n,
      14n,
      13n,
      28n,
      20n,
      22n,
      20n,
      20n,
      22n,
      22n,
      22n,
      23n,
      22n,
      23n,
      23n,
      23n,
      23n,
      23n,
      24n,
      23n,
      24n,
      24n,
      22n,
      23n,
      24n,
      23n,
      23n,
      23n,
      23n,
      21n,
      22n,
      23n,
      22n,
      23n,
      23n,
      24n,
      22n,
      21n,
      20n,
      22n,
      22n,
      23n,
      23n,
      21n,
      23n,
      22n,
      22n,
      24n,
      21n,
      22n,
      23n,
      23n,
      21n,
      21n,
      22n,
      21n,
      23n,
      22n,
      23n,
      23n,
      20n,
      22n,
      22n,
      22n,
      23n,
      22n,
      22n,
      23n,
      26n,
      26n,
      20n,
      19n,
      22n,
      23n,
      22n,
      25n,
      26n,
      26n,
      26n,
      27n,
      27n,
      26n,
      24n,
      25n,
      19n,
      21n,
      26n,
      27n,
      27n,
      26n,
      27n,
      24n,
      21n,
      21n,
      26n,
      26n,
      28n,
      27n,
      27n,
      27n,
      20n,
      24n,
      20n,
      21n,
      22n,
      21n,
      21n,
      23n,
      22n,
      22n,
      25n,
      25n,
      24n,
      24n,
      26n,
      23n,
      26n,
      27n,
      26n,
      26n,
      27n,
      27n,
      27n,
      27n,
      27n,
      28n,
      27n,
      27n,
      27n,
      27n,
      27n,
      26n,
      30n
    ];
  }

  /** Swap the 4 bytes of an unsigned 32-bit word between big-endian and little-endian order. */
  // local
  function swapU32(w: bigint): bigint {
    return ((al_wrap(((w & 255n) << 24n)) | al_wrap((((w >> 8n) & 255n) << 16n))) | (al_wrap((((w >> 16n) & 255n) << 8n)) | ((w >> 24n) & 255n)));
  }

  /** Encode an unsigned 32-bit word as 4 big-endian bytes. */
  // local
  function u32Be(w: bigint): string {
    return bytesU32(swapU32(w));
  }

  /** Count how many Huffman symbols occupy each bit length 1..30. */
  // local
  function huffCountLens(lens: readonly bigint[], i: bigint, counts: bigint[]): bigint[] {
    if ((i >= 257n)) {
      return counts;
    } else {
      const bl = al_at(lens, i);
      const c1 = i64VecSet(counts, bl, al_wrap((al_vec_ref(counts, bl) + 1n)));
      return huffCountLens(lens, al_wrap((i + 1n)), c1);
    }
  }

  /** Compute the starting canonical Huffman codeword for each bit length 1..30. */
  // local
  function huffNextCodes(counts: bigint[], bl: bigint, code: bigint, nextC: bigint[]): bigint[] {
    if ((bl > 30n)) {
      return nextC;
    } else {
      const nc = al_wrap((al_wrap((code + al_vec_ref(counts, al_wrap((bl - 1n))))) << 1n));
      const nextC1 = i64VecSet(nextC, bl, nc);
      return huffNextCodes(counts, al_wrap((bl + 1n)), nc, nextC1);
    }
  }

  /** Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order. */
  // local
  function huffAssignCodes(lens: readonly bigint[], nextC: bigint[], i: bigint, codes: bigint[]): bigint[] {
    if ((i >= 257n)) {
      return codes;
    } else {
      const bl = al_at(lens, i);
      const c = al_vec_ref(nextC, bl);
      const codes1 = i64VecSet(codes, i, c);
      const nextC1 = i64VecSet(nextC, bl, al_wrap((c + 1n)));
      return huffAssignCodes(lens, nextC1, al_wrap((i + 1n)), codes1);
    }
  }

  /** Insert one symbol codeword into the binary Huffman decode trie. */
  // local
  function huffTrieInsertBits(left: bigint[], right: bigint[], syms: bigint[], node: bigint, code: bigint, bitIdx: bigint, sym_2: bigint, alloc: bigint): HuffTrieAcc {
    if ((bitIdx < 0n)) {
      return makeHufftrieacc(left, right, i64VecSet(syms, node, sym_2), alloc);
    } else {
      const b = ((code >> (bitIdx & 63n)) & 1n);
      const child = ((b === 0n) ? al_vec_ref(left, node) : al_vec_ref(right, node));
      if ((child >= 0n)) {
        return huffTrieInsertBits(left, right, syms, child, code, al_wrap((bitIdx - 1n)), sym_2, alloc);
      } else {
        const nn = alloc;
        if ((b === 0n)) {
          return huffTrieInsertBits(i64VecSet(left, node, nn), right, syms, nn, code, al_wrap((bitIdx - 1n)), sym_2, al_wrap((alloc + 1n)));
        } else {
          return huffTrieInsertBits(left, i64VecSet(right, node, nn), syms, nn, code, al_wrap((bitIdx - 1n)), sym_2, al_wrap((alloc + 1n)));
        }
      }
    }
  }

  /** Populate the binary decode trie for all 257 RFC 7541 Appendix B symbols. */
  // local
  function huffTrieBuild(codes: bigint[], lens: readonly bigint[], left: bigint[], right: bigint[], syms: bigint[], i: bigint, alloc: bigint): HuffTrieAcc {
    if ((i >= 257n)) {
      return makeHufftrieacc(left, right, syms, alloc);
    } else {
      const acc1 = huffTrieInsertBits(left, right, syms, 0n, al_vec_ref(codes, i), al_wrap((al_at(lens, i) - 1n)), i, alloc);
      return huffTrieBuild(codes, lens, hufftrieaccLeft(acc1), hufftrieaccRight(acc1), hufftrieaccSyms(acc1), al_wrap((i + 1n)), hufftrieaccAlloc(acc1));
    }
  }

  /** Build the complete RFC 7541 Appendix B Huffman encode/decode table. */
  export function acrHuffBuildTable(): HuffTable {
    const lens = huffBitlensVec();
    const counts = huffCountLens(lens, 0n, new Array(al_idx(32n)).fill(0n));
    const nextC = huffNextCodes(counts, 1n, 0n, new Array(al_idx(32n)).fill(0n));
    const codes = huffAssignCodes(lens, nextC, 0n, new Array(al_idx(257n)).fill(0n));
    const tacc = huffTrieBuild(codes, lens, new Array(al_idx(520n)).fill(-1n), new Array(al_idx(520n)).fill(-1n), new Array(al_idx(520n)).fill(-1n), 0n, 1n);
    return makeHufftable(codes, lens, hufftrieaccLeft(tacc), hufftrieaccRight(tacc), hufftrieaccSyms(tacc));
  }

  /**
   * Encode raw bytes into RFC 7541 Appendix B Huffman bits using a single !strbuf (self-tail-recursive for O(1)
   * Wasm32 stack; drains bytes before each codeword so nbits stays strictly in 0..7 and nb1 <= 37 << 60).
   */
  // local
  /** @unique sb: !strbuf */
  function huffEncodeLoop(s: string, i: bigint, n: bigint, codes: bigint[], lens: readonly bigint[], acc: bigint, nbits: bigint, sb: Strbuf): string {
    if ((nbits >= 8n)) {
      const rem = al_wrap((nbits - 8n));
      const oct = ((acc >> (rem & 63n)) & 255n);
      const acc1 = ((rem === 0n) ? 0n : (acc & al_wrap((al_wrap((1n << (rem & 63n))) - 1n))));
      return huffEncodeLoop(s, i, n, codes, lens, acc1, rem, strbufPushByteBang(sb, oct));
    } else if ((i >= n)) {
      if ((nbits === 0n)) {
        return strbufToStr(sb);
      } else {
        const pad = al_wrap((8n - nbits));
        const oct = (al_wrap((acc << (pad & 63n))) | al_wrap((al_wrap((1n << (pad & 63n))) - 1n)));
        return strbufToStr(strbufPushByteBang(sb, (oct & 255n)));
      }
    } else {
      const b = al_at(s, i);
      const bl = al_at(lens, b);
      if (((bl < 1n) || (bl > 30n))) {
        return "";
      } else {
        const acc1 = (al_wrap((acc << (bl & 63n))) | al_vec_ref(codes, b));
        const nb1 = al_wrap((nbits + bl));
        return huffEncodeLoop(s, al_wrap((i + 1n)), n, codes, lens, acc1, nb1, sb);
      }
    }
  }

  /** Encode s using a caller-supplied prebuilt Huffman table (fails closed to "" on malformed table). */
  export function acrHuffEncodeWith(ht: HuffTable, s: string): string {
    const codes = hufftableCodes(ht);
    const lens = hufftableLens(ht);
    if (((al_len(codes) < 256n) || (al_len(lens) < 256n))) {
      return "";
    } else {
      return huffEncodeLoop(s, 0n, al_len(s), codes, lens, 0n, 0n, strbufNew(al_len(s)));
    }
  }

  /** Encode s using RFC 7541 Appendix B Huffman coding. */
  export function acrHuffEncode(s: string): string {
    return acrHuffEncodeWith(acrHuffBuildTable(), s);
  }

  /** Decode bits from s[start..end) into a single !strbuf while enforcing limit before each byte. */
  // local
  /** @unique sb: !strbuf */
  function huffDecodeLoop(s: string, i: bigint, end: bigint, oct: bigint, bitIdx: bigint, node: bigint, bitsInSym: bigint, allOnes: boolean, left: bigint[], right: bigint[], syms: bigint[], tlen: bigint, sb: Strbuf, count: bigint, limit: bigint): res.Result<string, string> {
    if ((bitIdx < 0n)) {
      if ((i >= end)) {
        if (((bitsInSym <= 7n) && ((bitsInSym === 0n) || al_truthy(allOnes)))) {
          return res.ok(strbufToStr(sb));
        } else {
          return res.err("huff: invalid RFC 7541 padding");
        }
      } else {
        return huffDecodeLoop(s, al_wrap((i + 1n)), end, al_at(s, i), 7n, node, bitsInSym, allOnes, left, right, syms, tlen, sb, count, limit);
      }
    } else {
      const b = ((oct >> (bitIdx & 63n)) & 1n);
      const next = ((b === 0n) ? al_vec_ref(left, node) : al_vec_ref(right, node));
      const bit1 = al_wrap((bitIdx - 1n));
      if (((next < 0n) || (next >= tlen))) {
        return res.err("huff: invalid codeword");
      } else {
        const symbol = al_vec_ref(syms, next);
        if ((symbol === 256n)) {
          return res.err("huff: unexpected EOS symbol");
        } else if ((symbol < 0n)) {
          return huffDecodeLoop(s, i, end, oct, bit1, next, al_wrap((bitsInSym + 1n)), (al_truthy(allOnes) ? al_bool((b === 1n)) : null), left, right, syms, tlen, sb, count, limit);
        } else if ((symbol > 255n)) {
          return res.err("huff: invalid Huffman table");
        } else if ((count >= limit)) {
          return res.err("huff: decoded length exceeds budget");
        } else {
          return huffDecodeLoop(s, i, end, oct, bit1, 0n, 0n, true, left, right, syms, tlen, strbufPushByteBang(sb, symbol), al_wrap((count + 1n)), limit);
        }
      }
    }
  }

  /** Decode a slice s[start..end) using a prebuilt table, rejecting invalid slices, tables, padding, or output > limit. */
  export function acrHuffDecodeRangeWith(ht: HuffTable, s: string, start: bigint, end: bigint, limit: bigint): res.Result<string, string> {
    const left = hufftableLeft(ht);
    const right = hufftableRight(ht);
    const syms = hufftableSyms(ht);
    const tlen = al_len(left);
    if (((start < 0n) || (end < start) || (end > al_len(s)))) {
      return res.err("huff: invalid slice bounds");
    } else if ((limit < 0n)) {
      return res.err("huff: negative limit");
    } else if (((tlen <= 0n) || (!(al_len(right) === tlen)) || (!(al_len(syms) === tlen)))) {
      return res.err("huff: invalid Huffman table");
    } else {
      const effLim = ((limit > 67108864n) ? 67108864n : limit);
      const rawLen = al_wrap((end - start));
      const initCap = ((rawLen < effLim) ? rawLen : effLim);
      return huffDecodeLoop(s, start, end, 0n, -1n, 0n, 0n, true, left, right, syms, tlen, strbufNew(initCap), 0n, effLim);
    }
  }

  /** Decode a Huffman-encoded string with an explicit decoded-byte budget limit. */
  export function acrHuffDecodeLimit(s: string, limit: bigint): res.Result<string, string> {
    return acrHuffDecodeRangeWith(acrHuffBuildTable(), s, 0n, al_len(s), limit);
  }

  /** Decode a Huffman-encoded string with the RFC 7541 worst-case 8/5x ceiling (<= 64 MiB). */
  export function acrHuffDecode(s: string): string | null {
    const n = al_len(s);
    const maxOut = al_wrap(al_div(al_wrap((al_wrap((n * 8n)) + 4n)), 5n));
    const cap = ((maxOut > 67108864n) ? 67108864n : maxOut);
    const __xar_m = acrHuffDecodeLimit(s, cap);
    if (false) {
      return v;
    }
    if (false) {
      return null;
    }
    return null;
  }

}

