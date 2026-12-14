// [Alien pure view (ts) | 133 fns, 0 structs | 4 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Read unsigned byte at offset `p` in `s`. */
// local
function xavFpU8(s: string, p: bigint): bigint {
  return al_at(s, p);
}

/** Read signed 8-bit integer at offset `p` in `s`. */
// local
function xavFpI8(s: string, p: bigint): bigint {
  const b = al_at(s, p);
  if ((b >= 128n)) {
    return al_wrap((b - 256n));
  } else {
    return b;
  }
}

/** Read unsigned 32-bit little-endian integer at offset `p` in `s`. */
// local
function xavFpU32(s: string, p: bigint): bigint {
  return (al_at(s, p) | (al_wrap((al_at(s, al_wrap((p + 1n))) << 8n)) | (al_wrap((al_at(s, al_wrap((p + 2n))) << 16n)) | al_wrap((al_at(s, al_wrap((p + 3n))) << 24n)))));
}

/** Read signed 32-bit little-endian integer at offset `p` in `s`. */
// local
function xavFpI32(s: string, p: bigint): bigint {
  const u = xavFpU32(s, p);
  if ((u >= 2147483648n)) {
    return al_wrap((u - 4294967296n));
  } else {
    return u;
  }
}

/** Read unsigned 64-bit little-endian word at offset `p` in `s` (returns big int if >= 2^61). */
// local
function xavFpU64(s: string, p: bigint): unknown {
  return (xavFpU32(s, p) + (xavFpU32(s, al_wrap((p + 4n))) * 4294967296n));
}

/** Convert a raw byte string to lowercase hexadecimal. */
// local
function xavFpHexLoop(s: string, i: bigint, n: bigint, acc: readonly unknown[]): string {
  if ((i >= n)) {
    return stringJoin(reverse(acc), "");
  } else {
    const b = al_at(s, i);
    const dig = "0123456789abcdef";
    const hi = al_sub(dig, (b >> 4n), al_wrap(((b >> 4n) + 1n)));
    const lo = al_sub(dig, (b & 15n), al_wrap(((b & 15n) + 1n)));
    return xavFpHexLoop(s, al_wrap((i + 1n)), n, cons((hi + lo), acc));
  }
}

/** Genuine SHA-256 lowercase 64-char hex digest of raw bytes `s` for item MACH-SHA binding. */
// local
function xavFpSha256Hex(s: string): string {
  return xavFpHexLoop(sha256(s), 0n, 32n, null);
}

/** Decode one hex nibble character to 0..15. */
// local
function xavFpHexNib(c: bigint): bigint {
  if (((c >= 48n) && (c <= 57n))) {
    return al_wrap((c - 48n));
  } else if (((c >= 97n) && (c <= 102n))) {
    return al_wrap((c - 87n));
  } else {
    return al_wrap((c - 55n));
  }
}

/** Binary search sorted item vector `#(name kind start end extra sha edges)` for `va` in `[start, end)`. */
// local
function xavFpFindItem(iv: readonly unknown[], lo: bigint, hi: bigint, va: bigint): unknown {
  if ((lo >= hi)) {
    return null;
  } else {
    const mid = (al_wrap((lo + hi)) >> 1n);
    const it = al_at(iv, mid);
    const st = al_at(it, 2n);
    const en = al_at(it, 3n);
    if ((va < st)) {
      return xavFpFindItem(iv, lo, mid, va);
    } else if ((va >= en)) {
      return xavFpFindItem(iv, al_wrap((mid + 1n)), hi, va);
    } else {
      return it;
    }
  }
}

/** True when `va` lies inside the 8-byte flag word `[g, g + 8)`. */
// local
function xavFpInFlagP(va: unknown, g: bigint): boolean {
  return (al_bool((va >= g)) && al_bool((va < (g + 8n))));
}

/** True when `[va, va + w)` overlaps `[g, g + 8)`. */
// local
function xavFpOverlapFlagP(va: unknown, w: bigint, g: bigint): boolean {
  return (al_bool((va < (g + 8n))) && al_bool(((va + w) > g)));
}

/** True when bytes `[p, end)` of `s` are decoded x86-64 alignment padding (nop, 66 90, 0f 1f ..., int3). */
// local
function xavFpPadBytesP(s: string, p: bigint, end: bigint): boolean {
  if ((p >= end)) {
    return true;
  } else {
    const b0 = al_at(s, p);
    if (((b0 === 144n) || (b0 === 204n))) {
      return xavFpPadBytesP(s, al_wrap((p + 1n)), end);
    } else if (((b0 === 102n) && (al_wrap((p + 1n)) < end) && (al_at(s, al_wrap((p + 1n))) === 144n))) {
      return xavFpPadBytesP(s, al_wrap((p + 2n)), end);
    } else if (((b0 === 15n) && (al_wrap((p + 2n)) < end) && (al_at(s, al_wrap((p + 1n))) === 31n))) {
      const mrm = al_at(s, al_wrap((p + 2n)));
      const mod = (mrm >> 6n);
      const rm = (mrm & 7n);
      const sib = (((mod < 3n) && (rm === 4n)) ? 1n : 0n);
      const disp = ((mod === 1n) ? 1n : (((mod === 2n) || ((mod === 0n) && (rm === 5n))) ? 4n : 0n));
      const nxt = al_wrap((p + al_wrap((3n + al_wrap((sib + disp))))));
      if ((nxt <= end)) {
        return xavFpPadBytesP(s, nxt, end);
      } else {
        return null;
      }
    } else if (((b0 === 102n) &&
      (al_wrap((p + 2n)) < end) &&
      (al_at(s, al_wrap((p + 1n))) === 15n) &&
      (al_at(s, al_wrap((p + 2n))) === 31n))) {
      return xavFpPadBytesP(s, al_wrap((p + 1n)), end);
    } else if (((b0 === 102n) &&
      (al_wrap((p + 3n)) < end) &&
      (al_at(s, al_wrap((p + 1n))) === 46n) &&
      (al_at(s, al_wrap((p + 2n))) === 15n) &&
      (al_at(s, al_wrap((p + 3n))) === 31n))) {
      return xavFpPadBytesP(s, al_wrap((p + 2n)), end);
    } else {
      return null;
    }
  }
}

/** True when padding bytes `[p, end)` can fall through (no `int3` byte 0xCC in the padding span). */
// local
function xavFpPadFallsThroughP(s: string, p: bigint, end: bigint): boolean {
  if ((p >= end)) {
    return true;
  } else if ((al_at(s, p) === 204n)) {
    return null;
  } else {
    return xavFpPadFallsThroughP(s, al_wrap((p + 1n)), end);
  }
}

/** Canonical 527-byte hex skeleton of `m4b_detect_cpu_features` with zeroed 4-byte open relocation fields. */
// local
function xavFpDetCanonHex(): string {
  return ("e80000000053b8000000004889050000000048890500000000488905000000000fa24989c04983f8010f82de010000b8010000000fa24989c94d89ca" + "4981e2000000384981fa00000038755a4831c90f01d04883e0064883f806754a4c8b1d000000004983fb007431498b0b4983c3084883f90074244c8d" + "1500000000480fb601490fb6124839d075df4883f80074164883c1014983c201ebe3b801000000488905000000004983f8070f825d0100004d89ca49" + "81e2001000184981fa001000180f85af0000004831c90f01d04883e0064883f8060f859b000000b8070000004831c90fa2f6c3200f84880000004c8b" + "1d000000004983fb007431498b0b4983c3084883f90074244c8d1500000000480fb601490fb6124839d075df4883f80074544883c1014983c201ebe3" + "4c8b1d000000004983fb007431498b0b4983c3084883f90074244c8d1500000000480fb601490fb6124839d075df4883f80074164883c1014983c201" + "ebe3b801000000488905000000004d89ca4981e2000208004981fa000208000f8580000000b8070000004831c90fa248f7c3000000200f8469000000" + "4c8b05000000004983f80074504d8b084983f90074474983c0084c8d150000000041bb100000004983fb00741b490fb601490fb6124839d075d34983" + "c1014983c2014983eb01ebdf490fb6014883f831750b490fb641014883f800740cb801000000488905000000005bc3");
}

/** Open 4-byte relocation field offsets within the 527-byte `m4b_detect_cpu_features` body. */
// local
function xavFpDetOpenOffs(): readonly unknown[] {
  return [1n, 14n, 21n, 28n, 95n, 121n, 162n, 241n, 267n, 303n, 329n, 370n, 423n, 449n, 521n];
}

/** Canonical 408-byte hex skeleton of `m4b_detect_sse42` with zeroed 4-byte open fields at offsets 33, 180, 197, 374. */
// local
function xavFpSse42CanonHex(): string {
  return ("53b8010000004831c90fa25bb80200000048f7c1000010000f84550100004c8b05000000004983f800745c4d8b084983f90074534983c0084c8d153c" + "01000041bb0f0000004983fb00741b490fb601490fb6124839d075d34983c1014983c2014983eb01ebdf490fb6014883f83175bb490fb641014883f8" + "007402ebaeb802000000e9ec000000b801000000f6c1020f84de000000b8030000004989ca4981e2000000184981fa000000180f85c20000004c8b05" + "0000000041f6c0080f85ac0000004c8b05000000004983f80074594d8b084983f90074504983c0084c8d15a700000041bb0e0000004983fb00741b49" + "0fb601490fb6124839d075d34983c1014983c2014983eb01ebdf490fb6014883f83175bb490fb641014883f8007402ebaeb803000000eb4b53b80000" + "00000fa24883f80772304831c90f01d04883e0064883f8067520b8070000004831c90fa2f6c320741148f7c10004000074085bb807000000eb0d5bb8" + "03000000eb05b80b00000048890500000000c3414c49454e5f4e4f5f53534534323d414c49454e5f4e4f5f415658323d");
}

/** True when offset `i` lies inside one of the 4-byte open relocation fields `opens`. */
// local
function xavFpInOpenP(i: bigint, opens: readonly unknown[]): boolean {
  if ((opens === null)) {
    return null;
  } else if (((i >= head(opens)) && (i < al_wrap((head(opens) + 4n))))) {
    return true;
  } else {
    return xavFpInOpenP(i, tail(opens));
  }
}

/** Compare every pinned byte of a skeleton of length `n` against hex string `hex`, skipping `opens`. */
// local
function xavFpMatchSkel(elf: string, foff: bigint, hex: string, opens: readonly unknown[], i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xavFpInOpenP(i, opens))) {
    return xavFpMatchSkel(elf, foff, hex, opens, al_wrap((i + 1n)), n);
  } else {
    const want = (al_wrap((xavFpHexNib(al_at(hex, al_wrap((2n * i)))) << 4n)) | xavFpHexNib(al_at(hex, al_wrap((al_wrap((2n * i)) + 1n)))));
    if ((al_at(elf, al_wrap((foff + i))) === want)) {
      return xavFpMatchSkel(elf, foff, hex, opens, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Resolve a 4-byte RIP-relative displacement at offset `off` inside an item starting at `va`/`foff`. */
// local
function xavFpDetRip(elf: string, va: bigint, foff: bigint, off: bigint): bigint {
  return al_wrap((al_wrap((va + al_wrap((off + 4n)))) + xavFpI32(elf, al_wrap((foff + off)))));
}

/** Verify pinned 408-byte `m4b_detect_sse42` body and its four open fields (`rt_cli_envp` x2, `rt_has_sse42` x2). */
// local
function xavFpCheckSse42(elf: string, vbase: bigint, dv: bigint, fbEnd: bigint, sseIt: unknown, envpVa: bigint, gFma: bigint, gF16: bigint, gSha: bigint): string {
  if (((sseIt === null) || (!(al_eq(al_at(sseIt, 1n), sym("stub")))))) {
    return "missing canonical m4b_detect_sse42 stub";
  } else {
    const va = al_at(sseIt, 2n);
    const en = al_at(sseIt, 3n);
    const foff = al_wrap((va - vbase));
    if ((!(al_wrap((en - va)) === 408n))) {
      return "m4b_detect_sse42 length differs from canonical 408 bytes";
    } else if ((!(al_truthy(xavFpMatchSkel(elf, foff, xavFpSse42CanonHex(), [33n, 180n, 197n, 374n], 0n, 408n))))) {
      return "m4b_detect_sse42 bytes or internal CFG differ from canonical";
    } else {
      const e1Va = xavFpDetRip(elf, va, foff, 33n);
      const gSseR = xavFpDetRip(elf, va, foff, 180n);
      const e2Va = xavFpDetRip(elf, va, foff, 197n);
      const gSse = xavFpDetRip(elf, va, foff, 374n);
      if (((!(e1Va === envpVa)) || (!(e2Va === envpVa)))) {
        return "m4b_detect_sse42 rt_cli_envp target disagrees with detector";
      } else if ((!(gSseR === gSse))) {
        return "m4b_detect_sse42 rt_has_sse42 load and store targets disagree";
      } else if ((!((gSse & 7n) === 0n))) {
        return "m4b_detect_sse42 flag word is not 8-byte aligned";
      } else if (((gSse < dv) || (al_wrap((gSse + 8n)) > fbEnd))) {
        return "m4b_detect_sse42 flag word is not file-backed in RW data";
      } else if (((gSse === gFma) || (gSse === gF16) || (gSse === gSha))) {
        return "m4b_detect_sse42 flag word overlaps FMA/F16C/SHA-NI guard flags";
      } else {
        return "";
      }
    }
  }
}

/** Verify canonical `m4b_detect_cpu_features` + its sole callee `m4b_detect_sse42`; return `#(err g-fma g-f16 g-sha sse-st)`. */
// local
function xavFpCheckDetector(elf: string, vbase: bigint, dataOff: bigint, dv: bigint, dataFilesz: bigint, dataMemsz: bigint, iv: readonly unknown[], niv: bigint, detIt: readonly unknown[]): readonly unknown[] {
  const va = al_at(detIt, 2n);
  const en = al_at(detIt, 3n);
  const foff = al_wrap((va - vbase));
  const rwEnd = al_wrap((dv + dataMemsz));
  const fbEnd = al_wrap((dv + dataFilesz));
  if ((!(al_wrap((en - va)) === 527n))) {
    return ["m4b_detect_cpu_features length differs from canonical 527 bytes", 0n, 0n, 0n, 0n];
  } else if ((!(al_truthy(xavFpMatchSkel(elf, foff, xavFpDetCanonHex(), xavFpDetOpenOffs(), 0n, 527n))))) {
    return [
      "m4b_detect_cpu_features bytes or internal CFG displacements differ from canonical",
      0n,
      0n,
      0n,
      0n
    ];
  } else {
    const sseVa = xavFpDetRip(elf, va, foff, 1n);
    const sseIt = xavFpFindItem(iv, 0n, niv, sseVa);
    const zFma = xavFpDetRip(elf, va, foff, 14n);
    const zF16 = xavFpDetRip(elf, va, foff, 21n);
    const zSha = xavFpDetRip(elf, va, foff, 28n);
    const gF16 = xavFpDetRip(elf, va, foff, 162n);
    const gFma = xavFpDetRip(elf, va, foff, 370n);
    const gSha = xavFpDetRip(elf, va, foff, 521n);
    const e1 = xavFpDetRip(elf, va, foff, 95n);
    const e2 = xavFpDetRip(elf, va, foff, 241n);
    const e3 = xavFpDetRip(elf, va, foff, 303n);
    const e4 = xavFpDetRip(elf, va, foff, 423n);
    const s1 = xavFpDetRip(elf, va, foff, 121n);
    const s2 = xavFpDetRip(elf, va, foff, 267n);
    const s3 = xavFpDetRip(elf, va, foff, 329n);
    const s4 = xavFpDetRip(elf, va, foff, 449n);
    if (((sseIt === null) || (!(sseVa === al_at(sseIt, 2n))))) {
      return ["m4b_detect_cpu_features leading call does not target a stub start", 0n, 0n, 0n, 0n];
    } else if ((!((zFma === gFma) && (zF16 === gF16) && (zSha === gSha)))) {
      return ["m4b_detect_cpu_features zero-store and set-to-1 store targets disagree", 0n, 0n, 0n, 0n];
    } else if ((!((e1 === e2) && (e2 === e3) && (e3 === e4)))) {
      return ["m4b_detect_cpu_features rt_cli_envp loads disagree", 0n, 0n, 0n, 0n];
    } else if ((!(((gFma & 7n) === 0n) && ((gF16 & 7n) === 0n) && ((gSha & 7n) === 0n)))) {
      return ["detector flag word is not 8-byte aligned", 0n, 0n, 0n, 0n];
    } else if ((!((gFma >= dv) &&
      (al_wrap((gFma + 8n)) <= fbEnd) &&
      (gF16 >= dv) &&
      (al_wrap((gF16 + 8n)) <= fbEnd) &&
      (gSha >= dv) &&
      (al_wrap((gSha + 8n)) <= fbEnd)))) {
      return ["detector flag word is not file-backed in RW data", 0n, 0n, 0n, 0n];
    } else if (((gFma === gF16) || (gFma === gSha) || (gF16 === gSha))) {
      return ["detector flag words overlap each other", 0n, 0n, 0n, 0n];
    } else if ((al_truthy(xavFpInFlagP(e1, gFma)) ||
      al_truthy(xavFpInFlagP(e1, gF16)) ||
      al_truthy(xavFpInFlagP(s1, gFma)) ||
      al_truthy(xavFpInFlagP(s1, gF16)) ||
      al_truthy(xavFpInFlagP(s2, gFma)) ||
      al_truthy(xavFpInFlagP(s2, gF16)) ||
      al_truthy(xavFpInFlagP(s3, gFma)) ||
      al_truthy(xavFpInFlagP(s3, gF16)) ||
      al_truthy(xavFpInFlagP(s4, gFma)) ||
      al_truthy(xavFpInFlagP(s4, gF16)) ||
      (e1 < dv) ||
      (e1 >= rwEnd) ||
      (s1 < dv) ||
      (s1 >= rwEnd) ||
      (s2 < dv) ||
      (s2 >= rwEnd) ||
      (s3 < dv) ||
      (s3 >= rwEnd) ||
      (s4 < dv) ||
      (s4 >= rwEnd))) {
      return ["detector envp or override string reference overlaps a flag or leaves RW data", 0n, 0n, 0n, 0n];
    } else if ((!(al_equal(xavFpU64(elf, al_wrap((dataOff + al_wrap((gFma - dv))))), 0n) &&
      al_equal(xavFpU64(elf, al_wrap((dataOff + al_wrap((gF16 - dv))))), 0n)))) {
      return ["detector flag word is nonzero in initial ELF image bytes", 0n, 0n, 0n, 0n];
    } else {
      const se = xavFpCheckSse42(elf, vbase, dv, fbEnd, sseIt, e1, gFma, gF16, gSha);
      if (al_equal(se, "")) {
        return ["", gFma, gF16, gSha, sseVa];
      } else {
        return [se, 0n, 0n, 0n, 0n];
      }
    }
  }
}

/** Locate the single canonical detector item reached by a direct `call` from `_start` (never by name string). */
// local
function xavFpFindDetFromStart(insts: readonly unknown[], i: bigint, n: bigint, iv: readonly unknown[], niv: bigint, elf: string, vbase: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_at(insts, i);
    const kd = al_at(ins, 2n);
    const tgt = al_at(ins, 3n);
    if (al_eq(kd, sym("call"))) {
      const tit = xavFpFindItem(iv, 0n, niv, tgt);
      if (((!(tit === null)) &&
        al_eq(al_at(tit, 1n), sym("stub")) &&
        (tgt === al_at(tit, 2n)) &&
        (al_wrap((al_at(tit, 3n) - al_at(tit, 2n))) === 527n) &&
        al_truthy(xavFpMatchSkel(elf, al_wrap((al_at(tit, 2n) - vbase)), xavFpDetCanonHex(), xavFpDetOpenOffs(), 0n, 527n)))) {
        return tit;
      } else {
        return xavFpFindDetFromStart(insts, al_wrap((i + 1n)), n, iv, niv, elf, vbase);
      }
    } else {
      return xavFpFindDetFromStart(insts, al_wrap((i + 1n)), n, iv, niv, elf, vbase);
    }
  }
}

/** Validate `(data-objs ...)` bounds, disjointness, unique names (disjoint from `iset`), and map `sym -> (base . size)`. */
// local
function xavFpParseDataObjs(objs: readonly unknown[], dv: bigint, rwEnd: bigint, prevEnd: bigint, iset: ReadonlyMap<unknown, unknown>, m: ReadonlyMap<unknown, unknown>, ranges: readonly unknown[]): readonly unknown[] {
  if ((objs === null)) {
    return ["", m, reverse(ranges)];
  } else {
    const o = head(objs);
    if ((!(pairp(o) &&
      (xavListLen(o) === 3n) &&
      stringp(nth(0n, o)) &&
      al_truthy(fixnump(nth(1n, o))) &&
      al_truthy(fixnump(nth(2n, o)))))) {
      return ["malformed data-objs entry", m, null];
    } else {
      const nm = nth(0n, o);
      const base = nth(1n, o);
      const sz = nth(2n, o);
      const en = al_wrap((base + sz));
      if (m.has(nm)) {
        return [("duplicate data-objs entry name: " + nm), m, null];
      } else if (iset.has(nm)) {
        return [("data-objs entry name collides with code item: " + nm), m, null];
      } else if (((sz < 0n) || (base < dv) || (en > rwEnd))) {
        return [("data-objs entry out of RW segment bounds: " + nm), m, null];
      } else if (((sz > 0n) && (base < prevEnd))) {
        return [("data-objs entry overlaps a preceding object: " + nm), m, null];
      } else {
        return xavFpParseDataObjs(tail(objs), dv, rwEnd, ((sz > 0n) ? en : prevEnd), iset, mapPut(m, nm, cons(base, sz)), ((sz > 0n) ? cons(cons(base, en), ranges) : ranges));
      }
    }
  }
}

/** Rebuild relocated runtime BSS `(sym base size)` entries from `rt-bss-lbls` (`((sym off) ...)`) and `rt-bss-base`. */
// local
function xavFpBuildRtBssObjs(lbls: readonly unknown[], rtBssBase: bigint, rtBssSize: bigint, acc: readonly unknown[]): readonly unknown[] {
  if ((lbls === null)) {
    return reverse(acc);
  } else {
    const e = head(lbls);
    const nxt = tail(lbls);
    const off = nth(1n, e);
    const end = ((nxt === null) ? rtBssSize : nth(1n, head(nxt)));
    return xavFpBuildRtBssObjs(nxt, rtBssBase, rtBssSize, cons([nth(0n, e), al_wrap((rtBssBase + off)), al_wrap((end - off))], acc));
  }
}

/** Check that list `xs` starts with exact prefix `pfx`, returning `(ok . remainder)`. */
// local
function xavFpMatchPrefix(xs: readonly unknown[], pfx: readonly unknown[]): [boolean, readonly unknown[]] {
  if ((pfx === null)) {
    return cons(true, xs);
  } else if ((xs === null)) {
    return cons(null, null);
  } else if (al_equal(head(xs), head(pfx))) {
    return xavFpMatchPrefix(tail(xs), tail(pfx));
  } else {
    return cons(null, null);
  }
}

/** Check that middle user data-objs lie strictly in `[min-va, max-va]` and end with exact `suffix`. */
// local
function xavFpCheckMidAndSuffix(xs: readonly unknown[], nrem: bigint, nsuf: bigint, minVa: bigint, maxVa: bigint, suf: readonly unknown[]): string {
  if ((nrem < nsuf)) {
    return "data-objs missing relocated runtime BSS suffix";
  } else if ((nrem === nsuf)) {
    if (al_equal(xs, suf)) {
      return "";
    } else {
      return "data-objs relocated runtime BSS entries do not match rebuilt layout";
    }
  } else {
    const o = head(xs);
    const base = nth(1n, o);
    const sz = nth(2n, o);
    if (((base < minVa) || (al_wrap((base + sz)) > maxVa))) {
      return ("data-objs user entry overlaps runtime region: " + nth(0n, o));
    } else {
      return xavFpCheckMidAndSuffix(tail(xs), al_wrap((nrem - 1n)), nsuf, minVa, maxVa, suf);
    }
  }
}

/** Verify `data-objs` against independently rebuilt runtime file-backed + relocated BSS objects and detector flags. */
// local
function xavFpCheckGroundedDobjs(dobjs: readonly unknown[], m: ReadonlyMap<unknown, unknown>, dv: bigint, fbEnd: bigint, rwEnd: bigint, rtFb: readonly unknown[], rtdsz: bigint, rtBssSz: bigint, rtBssLbls: readonly unknown[], gFma: bigint, gF16: bigint, gSha: bigint): string {
  const pr = xavFpMatchPrefix(dobjs, rtFb);
  const rtBssBase = al_wrap((rwEnd - rtBssSz));
  const wantSuf = xavFpBuildRtBssObjs(rtBssLbls, rtBssBase, rtBssSz, null);
  const fma = (m.get("rt_has_avx2_fma") ?? null);
  const f16 = (m.get("rt_has_f16c") ?? null);
  const sha = (m.get("rt_has_sha_ni") ?? null);
  const s41 = (m.get("rt_has_sse41") ?? null);
  const a512 = (m.get("rt_has_avx512vl_dq") ?? null);
  const rs = (m.get("rt_static_roots_start") ?? null);
  const re = (m.get("rt_static_roots_end") ?? null);
  if ((!al_truthy(pr[0]))) {
    return "data-objs runtime file-backed prefix does not match rebuilt runtime data layout";
  } else if ((rtBssBase < fbEnd)) {
    return "data-objs relocated runtime BSS extends into file-backed data";
  } else if (((fma === null) || (!(head(fma) === gFma)) || (!(tail(fma) === 8n)))) {
    return "data-objs missing dedicated 8-byte rt_has_avx2_fma at detector address";
  } else if (((f16 === null) || (!(head(f16) === gF16)) || (!(tail(f16) === 8n)))) {
    return "data-objs missing dedicated 8-byte rt_has_f16c at detector address";
  } else if (((sha === null) || (!(head(sha) === gSha)) || (!(tail(sha) === 8n)))) {
    return "data-objs missing dedicated 8-byte rt_has_sha_ni at detector address";
  } else if (((!(s41 === null)) &&
    ((!(tail(s41) === 8n)) ||
      (!((head(s41) & 7n) === 0n)) ||
      (head(s41) < dv) ||
      (al_wrap((head(s41) + 8n)) > fbEnd) ||
      (head(s41) === gFma) ||
      (head(s41) === gF16) ||
      (head(s41) === gSha)))) {
    return "data-objs invalid rt_has_sse41 guard flag entry";
  } else if (((!(a512 === null)) &&
    ((!(tail(a512) === 8n)) ||
      (!((head(a512) & 7n) === 0n)) ||
      (head(a512) < dv) ||
      (al_wrap((head(a512) + 8n)) > fbEnd) ||
      (head(a512) === gFma) ||
      (head(a512) === gF16) ||
      (head(a512) === gSha) ||
      ((!(s41 === null)) && (head(a512) === head(s41)))))) {
    return "data-objs invalid rt_has_avx512vl_dq guard flag entry";
  } else if ((pairp(rs) &&
    pairp(re) &&
    (((gFma >= head(rs)) && (gFma < head(re))) ||
      ((gF16 >= head(rs)) && (gF16 < head(re))) ||
      ((!(s41 === null)) && (head(s41) >= head(rs)) && (head(s41) < head(re))) ||
      ((!(a512 === null)) && (head(a512) >= head(rs)) && (head(a512) < head(re)))))) {
    return "guard flag lies inside GC static root range";
  } else {
    return xavFpCheckMidAndSuffix(pr[1], xavListLen(pr[1]), xavListLen(wantSuf), al_wrap((dv + rtdsz)), rtBssBase, wantSuf);
  }
}

/** True when `va` lies inside `[base, end]` of some nonempty object in `ranges` (one-past-end permitted). */
// local
function xavFpInDataObjsP(ranges: readonly unknown[], va: bigint): boolean {
  if ((ranges === null)) {
    return null;
  } else if (((va >= head(head(ranges))) && (va <= tail(head(ranges))))) {
    return true;
  } else {
    return xavFpInDataObjsP(tail(ranges), va);
  }
}

/** Scan every 8-aligned word of `[data-off, data-off + (data-filesz & ~7))`, returning `#(err scan-list)`. */
// local
function xavFpScanSLoop(elf: string, doff: bigint, dv: bigint, j: bigint, end: bigint, iv: readonly unknown[], niv: bigint, vbase: bigint, textEnd: bigint, gFma: bigint, gF16: bigint, gS41: bigint, g512: bigint, acc: readonly unknown[]): readonly unknown[] {
  if ((j >= end)) {
    return ["", reverse(acc)];
  } else {
    const w = xavFpU64(elf, al_wrap((doff + j)));
    if ((al_truthy(xavFpInFlagP(w, gFma)) ||
      al_truthy(xavFpInFlagP(w, gF16)) ||
      ((gS41 > 0n) && al_truthy(xavFpInFlagP(w, gS41))) ||
      ((g512 > 0n) && al_truthy(xavFpInFlagP(w, g512))))) {
      return [("data word at " + al_str(al_wrap((dv + j))) + " names a guard flag address"), null];
    } else if (((w >= vbase) && (w < al_wrap((vbase + 192n))))) {
      return [("data word at " + al_str(al_wrap((dv + j))) + " points into ELF header prefix"), null];
    } else if (((w >= al_wrap((vbase + 192n))) && (w < al_wrap((vbase + textEnd))))) {
      const it = xavFpFindItem(iv, 0n, niv, w);
      if ((it === null)) {
        return [("data word at " + al_str(al_wrap((dv + j))) + " points into an alignment gap"), null];
      } else {
        return xavFpScanSLoop(elf, doff, dv, al_wrap((j + 8n)), end, iv, niv, vbase, textEnd, gFma, gF16, gS41, g512, cons([al_wrap((dv + j)), al_at(it, 0n), w], acc));
      }
    } else {
      return xavFpScanSLoop(elf, doff, dv, al_wrap((j + 8n)), end, iv, niv, vbase, textEnd, gFma, gF16, gS41, g512, acc);
    }
  }
}

/** Build `(name va)` label pairs from all items in `iv` and all `(sym base size)` entries in `dobjs`. */
// local
function xavFpCollectLblPairs(iv: readonly unknown[], i: bigint, n: bigint, dobjs: readonly unknown[], acc: readonly unknown[]): readonly unknown[] {
  if ((i < n)) {
    const it = al_at(iv, i);
    return xavFpCollectLblPairs(iv, al_wrap((i + 1n)), n, dobjs, cons([al_at(it, 0n), al_at(it, 2n)], acc));
  } else if (pairp(dobjs)) {
    const o = head(dobjs);
    return xavFpCollectLblPairs(iv, i, n, tail(dobjs), cons([nth(0n, o), nth(1n, o)], acc));
  } else {
    return reverse(acc);
  }
}

/**
 * Reject raw-byte/data emission ops (`46..50`) or malformed alignment/instruction forms in USER-MIR.
 * Allows pure canonical NOP alignment ops `51` (`(51)`) and `191` (`(191)` or `(191 n)` with `0 <= n <= 31`).
 */
// local
function xavFpUserInstsSafeP(insts: readonly unknown[]): boolean {
  if ((insts === null)) {
    return true;
  } else if ((!pairp(insts))) {
    return null;
  } else {
    const ins = head(insts);
    if ((!(pairp(ins) && al_truthy(fixnump(head(ins)))))) {
      return null;
    } else {
      const op = head(ins);
      if (((op >= 46n) && (op <= 50n))) {
        return null;
      } else if ((op === 51n)) {
        if ((tail(ins) === null)) {
          return xavFpUserInstsSafeP(tail(insts));
        } else {
          return null;
        }
      } else if ((op === 191n)) {
        if (((tail(ins) === null) ||
          (pairp(tail(ins)) &&
            (tail(tail(ins)) === null) &&
            al_truthy(fixnump(nth(1n, ins))) &&
            (nth(1n, ins) >= 0n) &&
            (nth(1n, ins) <= 31n)))) {
          return xavFpUserInstsSafeP(tail(insts));
        } else {
          return null;
        }
      } else {
        return xavFpUserInstsSafeP(tail(insts));
      }
    }
  }
}

/** Extract `(flbl insts)` pairs from `USER-MIR`, validating list shape and rejecting raw-byte/malformed alignment ops. */
// local
function xavFpExtractUfns(umir: unknown, acc: readonly unknown[]): [boolean, readonly unknown[]] {
  if ((umir === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(umir))) {
    return cons(null, null);
  } else {
    const fe = head(umir);
    if ((!(pairp(fe) &&
      (xavListLen(fe) >= 5n) &&
      stringp(nth(0n, fe)) &&
      pairp(nth(4n, fe)) &&
      al_truthy(xavFpUserInstsSafeP(nth(4n, fe)))))) {
      return cons(null, null);
    } else {
      return xavFpExtractUfns(tail(umir), cons([nth(0n, fe), nth(4n, fe)], acc));
    }
  }
}

/** Collect `(rt-name start-va)` pairs for all `rt` items in `iv`. */
// local
function xavFpCollectRtItems(iv: readonly unknown[], i: bigint, n: bigint, acc: readonly unknown[]): readonly unknown[] {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const it = al_at(iv, i);
    return xavFpCollectRtItems(iv, al_wrap((i + 1n)), n, (al_eq(al_at(it, 1n), sym("rt")) ? cons([al_at(it, 0n), al_at(it, 2n)], acc) : acc));
  }
}

/** True when `iv` contains a `'stub` item named `nm`. */
// local
function xavFpHasStubP(iv: readonly unknown[], i: bigint, n: bigint, nm: string): boolean {
  if ((i >= n)) {
    return null;
  } else if ((al_eq(al_at(al_at(iv, i), 1n), sym("stub")) && al_equal(al_at(al_at(iv, i), 0n), nm))) {
    return true;
  } else {
    return xavFpHasStubP(iv, al_wrap((i + 1n)), n, nm);
  }
}

/** Invoke trusted `xa-m4b-verify-grounding` via `comp` and return `(ok . result-or-err)`. */
// local
/** @caps (!fs !exec) */
function xavFpRunGrounding(comp: string, td: string, bclo: unknown, jsyms: unknown, dv: bigint, vbase: bigint, lbls: readonly unknown[], ufns: readonly unknown[], rtItems: readonly unknown[], o2P: boolean, cliMainP: boolean, initArgs: readonly unknown[]): [boolean, unknown] {
  const reqP = xavPathJoin(td, "fpre-ground-req.aln");
  const outP = xavPathJoin(td, "fpre-ground-out.sexp");
  const body = (formatSexp(bclo) + "\n" + formatSexp(jsyms) + "\n" + al_str(dv) + "\n" + al_str(vbase) + "\n" + formatSexp(lbls) + "\n" + formatSexp(ufns) + "\n" + formatSexp(rtItems) + "\n" + formatSexp([o2P, cliMainP]) + "\n" + formatSexp(initArgs) + "\n");
  writeFile(reqP, body);
  const [ok, why] = xavRunCmd(
  [comp, "--call", "xa-m4b-verify-grounding", "--aln-file-arg", reqP, "--out", outP],
  "verify grounding"
);
  if ((!al_truthy(ok))) {
    return cons(null, ("trusted grounding failed: " + why));
  } else {
    const forms = parseLisp(readFile(outP));
    if ((pairp(forms) &&
      (tail(forms) === null) &&
      pairp(head(forms)) &&
      (xavListLen(head(forms)) === 12n))) {
      return cons(true, head(forms));
    } else {
      return cons(null, "malformed grounding response from compiler");
    }
  }
}

/** Build `flbl -> (reenc-st reenc-len reenc-sha256)` map from grounding `reenc` list. */
// local
function xavFpReencMap(xs: readonly unknown[], m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((xs === null)) {
    return m;
  } else {
    const e = head(xs);
    return xavFpReencMap(tail(xs), mapPut(m, nth(0n, e), tail(e)));
  }
}

/** Build `rt-name -> (tmpl-len tmpl-sha open-offs)` map from grounding `rt-reenc` list. */
// local
function xavFpRtReencMap(xs: readonly unknown[], m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((xs === null)) {
    return m;
  } else {
    const e = head(xs);
    return xavFpRtReencMap(tail(xs), mapPut(m, nth(0n, e), tail(e)));
  }
}

/** Build `stub-name -> stub-va` map from grounding `stub-vas` list. */
// local
function xavFpStubVaMap(xs: readonly unknown[], m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((xs === null)) {
    return m;
  } else {
    const e = head(xs);
    return xavFpStubVaMap(tail(xs), mapPut(m, nth(0n, e), nth(1n, e)));
  }
}

/** Verify rebuilt runtime file-backed data bytes match the ELF RW data prefix byte-for-byte. */
// local
function xavFpCheckRtFbBytes(elf: string, dataOff: bigint, dataFilesz: bigint, rtdsz: bigint, wantSha: string): string {
  if (((rtdsz < 0n) || (rtdsz > dataFilesz))) {
    return "rebuilt runtime file-backed data size exceeds ELF data filesz";
  } else if ((!(al_equal(xavFpSha256Hex(al_sub(elf, dataOff, al_wrap((dataOff + rtdsz)))), wantSha)))) {
    return "ELF runtime file-backed data bytes differ from rebuilt runtime data";
  } else {
    return "";
  }
}

/** Verify every stub item (including `xa_init_program`) matches trusted regenerated bytes byte-for-byte. */
// local
function xavFpCheckStubItems(iv: readonly unknown[], i: bigint, n: bigint, elf: string, vbase: bigint, trampEndVa: bigint, svM: ReadonlyMap<unknown, unknown>, initVa: bigint, initLen: bigint, initSha: string, seenInit: boolean): string {
  if ((i >= n)) {
    if (al_truthy(seenInit)) {
      return "";
    } else {
      return "missing xa_init_program stub";
    }
  } else {
    const it = al_at(iv, i);
    if ((!(al_eq(al_at(it, 1n), sym("stub"))))) {
      return xavFpCheckStubItems(iv, al_wrap((i + 1n)), n, elf, vbase, trampEndVa, svM, initVa, initLen, initSha, seenInit);
    } else {
      const nm = al_at(it, 0n);
      const st = al_at(it, 2n);
      const en = al_at(it, 3n);
      if (al_equal(nm, "xa_init_program")) {
        const rEnd = al_wrap((st + initLen));
        if (al_truthy(seenInit)) {
          return "duplicate xa_init_program stub";
        } else if ((!(initVa === st))) {
          return "regenerated xa_init_program start VA disagrees with item start";
        } else if (((initLen <= 0n) || (rEnd > en))) {
          return "regenerated xa_init_program exceeds item bounds";
        } else if ((!(al_truthy(xavFpPadBytesP(elf, al_wrap((rEnd - vbase)), al_wrap((en - vbase))))))) {
          return "non-padding trailing bytes after regenerated xa_init_program";
        } else if ((!(al_equal(xavFpSha256Hex(al_sub(elf, al_wrap((st - vbase)), al_wrap((rEnd - vbase)))), initSha)))) {
          return "ELF xa_init_program bytes differ from trusted init generator";
        } else {
          return xavFpCheckStubItems(iv, al_wrap((i + 1n)), n, elf, vbase, trampEndVa, svM, initVa, initLen, initSha, true);
        }
      } else if ((!svM.has(nm))) {
        return ("stub not emitted by trusted trampoline generator: " + nm);
      } else if ((!(st === (svM.get(nm) ?? null)))) {
        return ("stub VA disagrees with trusted trampoline generator: " + nm);
      } else if ((st >= trampEndVa)) {
        return ("stub starts past regenerated trampoline prefix: " + nm);
      } else if (((en > trampEndVa) &&
        (!(al_truthy(xavFpPadBytesP(elf, al_wrap((trampEndVa - vbase)), al_wrap((en - vbase)))))))) {
        return ("non-padding bytes after regenerated trampoline prefix in " + nm);
      } else {
        return xavFpCheckStubItems(iv, al_wrap((i + 1n)), n, elf, vbase, trampEndVa, svM, initVa, initLen, initSha, seenInit);
      }
    }
  }
}

/** Verify the contiguous trampoline/stub prefix bytes, `xa_init_program`, and every stub item record. */
// local
function xavFpCheckStubPin(iv: readonly unknown[], niv: bigint, elf: string, vbase: bigint, textEnd: bigint, stubPin: readonly unknown[], initPin: readonly unknown[]): string {
  const tlen = nth(0n, stubPin);
  const tsha = nth(1n, stubPin);
  const svM = xavFpStubVaMap(nth(2n, stubPin), new Map());
  const tendOff = al_wrap((192n + tlen));
  const iva = nth(0n, initPin);
  const ilen = nth(1n, initPin);
  const isha = nth(2n, initPin);
  if (((tlen <= 0n) || (tendOff > textEnd))) {
    return "regenerated trampoline prefix exceeds text segment";
  } else if ((!(al_equal(xavFpSha256Hex(al_sub(elf, 192n, tendOff)), tsha)))) {
    return "ELF trampoline/stub bytes differ from trusted trampoline generator";
  } else {
    return xavFpCheckStubItems(iv, 0n, niv, elf, vbase, al_wrap((vbase + tendOff)), svM, iva, ilen, isha, null);
  }
}

/** Verify that every open event-data rel32 in an `rt` template targets user data `[udata-lo, udata-hi)` in `dranges`. */
// local
function xavFpCheckRtOpens(raw: string, st: bigint, opens: readonly unknown[], udataLo: bigint, udataHi: bigint, dranges: readonly unknown[], nm: string): string {
  if ((opens === null)) {
    return "";
  } else {
    const off = head(opens);
    const tva = al_wrap((al_wrap((st + al_wrap((off + 4n)))) + xavFpI32(raw, off)));
    if (((tva >= udataLo) && (tva < udataHi) && al_truthy(xavFpInDataObjsP(dranges, tva)))) {
      return xavFpCheckRtOpens(raw, st, tail(opens), udataLo, udataHi, dranges, nm);
    } else {
      return ("rt template open data relocation targets outside user data in " + nm + " at +" + al_str(off));
    }
  }
}

/** Mask out 4-byte open event-data rel32 offsets in `raw` with zero bytes for SHA-256 comparison against template. */
// local
function xavFpMaskRtOpens(raw: string, opens: readonly unknown[], pos: bigint, n: bigint, acc: readonly unknown[]): string {
  if ((opens === null)) {
    return bytesConcat(reverse(((pos < n) ? cons(al_sub(raw, pos, n), acc) : acc)));
  } else {
    const off = head(opens);
    const acc1 = ((off > pos) ? cons(al_sub(raw, pos, off), acc) : acc);
    return xavFpMaskRtOpens(raw, tail(opens), al_wrap((off + 4n)), n, cons(bytesU32(0n), acc1));
  }
}

/** Verify every `rt` item's ELF bytes match its trusted x86-64 template shard regeneration (plus optional padding). */
// local
function xavFpCheckRtReenc(iv: readonly unknown[], i: bigint, n: bigint, elf: string, vbase: bigint, rtM: ReadonlyMap<unknown, unknown>, udataLo: bigint, udataHi: bigint, dranges: readonly unknown[]): string {
  if ((i >= n)) {
    return "";
  } else {
    const it = al_at(iv, i);
    if ((!(al_eq(al_at(it, 1n), sym("rt"))))) {
      return xavFpCheckRtReenc(iv, al_wrap((i + 1n)), n, elf, vbase, rtM, udataLo, udataHi, dranges);
    } else {
      const nm = al_at(it, 0n);
      const st = al_at(it, 2n);
      const en = al_at(it, 3n);
      const re = (rtM.get(nm) ?? null);
      if ((re === null)) {
        return ("rt item missing from template regeneration: " + nm);
      } else {
        const tlen = nth(0n, re);
        const tsha = nth(1n, re);
        const opens = nth(2n, re);
        const rEnd = al_wrap((st + tlen));
        if ((rEnd > en)) {
          return ("regenerated rt template exceeds item bounds for " + nm);
        } else if ((!(al_truthy(xavFpPadBytesP(elf, al_wrap((rEnd - vbase)), al_wrap((en - vbase))))))) {
          return ("non-padding trailing bytes after regenerated rt template in " + nm);
        } else {
          const raw = al_sub(elf, al_wrap((st - vbase)), al_wrap((rEnd - vbase)));
          const oerr = xavFpCheckRtOpens(raw, st, opens, udataLo, udataHi, dranges, nm);
          const chkS = ((opens === null) ? raw : xavFpMaskRtOpens(raw, opens, 0n, tlen, null));
          if ((!(al_equal(oerr, "")))) {
            return oerr;
          } else if ((!(al_equal(xavFpSha256Hex(chkS), tsha)))) {
            return ("ELF bytes differ from trusted x86-64 template shard for " + nm);
          } else {
            return xavFpCheckRtReenc(iv, al_wrap((i + 1n)), n, elf, vbase, rtM, udataLo, udataHi, dranges);
          }
        }
      }
    }
  }
}

/** Verify every `user` item's ELF bytes match trusted re-encoded `MACH-INSTS` (plus optional trailing alignment padding). */
// local
function xavFpCheckUserReenc(iv: readonly unknown[], i: bigint, n: bigint, elf: string, vbase: bigint, reencM: ReadonlyMap<unknown, unknown>): string {
  if ((i >= n)) {
    return "";
  } else {
    const it = al_at(iv, i);
    if ((!(al_eq(al_at(it, 1n), sym("user"))))) {
      return xavFpCheckUserReenc(iv, al_wrap((i + 1n)), n, elf, vbase, reencM);
    } else {
      const nm = al_at(it, 0n);
      const st = al_at(it, 2n);
      const en = al_at(it, 3n);
      const re = (reencM.get(nm) ?? null);
      if ((re === null)) {
        return ("user item missing from USER-MIR re-encoding: " + nm);
      } else {
        const rst = nth(0n, re);
        const rlen = nth(1n, re);
        const rsha = nth(2n, re);
        if ((!(rst === st))) {
          return ("re-encoded USER-MIR start VA disagrees with item start for " + nm);
        } else if ((al_wrap((st + rlen)) > en)) {
          return ("re-encoded USER-MIR exceeds item bounds for " + nm);
        } else if ((!(al_truthy(xavFpPadBytesP(elf, al_wrap((al_wrap((st + rlen)) - vbase)), al_wrap((en - vbase))))))) {
          return ("non-padding trailing bytes after re-encoded USER-MIR in " + nm);
        } else if ((!(al_equal(xavFpSha256Hex(al_sub(elf, al_wrap((st - vbase)), al_wrap((al_wrap((st + rlen)) - vbase)))), rsha)))) {
          return ("ELF bytes differ from trusted re-encoding of USER-MIR for " + nm);
        } else {
          return xavFpCheckUserReenc(iv, al_wrap((i + 1n)), n, elf, vbase, reencM);
        }
      }
    }
  }
}

/**
 * Decode ModRM + optional SIB + displacement starting at `p` (after opcode byte).
 * Returns `#(next-p mod reg rm rip-p rip-disp rbp-p rbp-disp)`.
 */
// local
function xavFpDecModrm(s: string, p: bigint, end: bigint, rexR: bigint, rexB: bigint): readonly unknown[] {
  if ((p >= end)) {
    return [-1n, 0n, 0n, 0n, null, 0n, null, 0n];
  } else {
    const mrm = al_at(s, p);
    const mod = (mrm >> 6n);
    const reg = (((mrm >> 3n) & 7n) | al_wrap((rexR << 3n)));
    const rmLo = (mrm & 7n);
    const rm = (rmLo | al_wrap((rexB << 3n)));
    const p1 = al_wrap((p + 1n));
    if ((mod === 3n)) {
      return [p1, 3n, reg, rm, null, 0n, null, 0n];
    } else if (((mod === 0n) && (rmLo === 5n))) {
      if ((al_wrap((p1 + 4n)) > end)) {
        return [-1n, 0n, 0n, 0n, null, 0n, null, 0n];
      } else {
        return [al_wrap((p1 + 4n)), 0n, reg, rm, true, xavFpI32(s, p1), null, 0n];
      }
    } else {
      const hasSib = al_bool((rmLo === 4n));
      const sib = ((al_truthy(hasSib) && (p1 < end)) ? al_at(s, p1) : 0n);
      const p2 = (al_truthy(hasSib) ? al_wrap((p1 + 1n)) : p1);
      const baseLo = (al_truthy(hasSib) ? (sib & 7n) : rmLo);
      const dispLen = ((mod === 1n) ? 1n : ((mod === 2n) ? 4n : (((mod === 0n) && al_truthy(hasSib) && (baseLo === 5n)) ? 4n : 0n)));
      const p3 = al_wrap((p2 + dispLen));
      const rbpP = (
        al_bool((!al_truthy(hasSib))) &&
        (al_bool((rm === 5n)) && (al_bool((mod === 1n)) || al_bool((mod === 2n))))
      );
      const rbpD = ((al_truthy(rbpP) && (p3 <= end)) ? ((mod === 1n) ? xavFpI8(s, p2) : xavFpI32(s, p2)) : 0n);
      if (((al_truthy(hasSib) && (p1 >= end)) || (p3 > end))) {
        return [-1n, 0n, 0n, 0n, null, 0n, null, 0n];
      } else {
        return [p3, mod, reg, rm, null, 0n, rbpP, rbpD];
      }
    }
  }
}

/** True when VEX/EVEX map-2 opcode `op` is any FMA3 instruction (`96..9F`, `A6..AF`, `B6..BF`). */
// local
function xavFpFma3OpP(op: bigint): boolean {
  return (
    (al_bool((op >= 150n)) && al_bool((op <= 159n))) ||
    (
      (al_bool((op >= 166n)) && al_bool((op <= 175n))) ||
      (al_bool((op >= 182n)) && al_bool((op <= 191n)))
    )
  );
}

/** True when VEX/EVEX map-1 opcode `op` takes an imm8 byte. */
// local
function xavFpVexM1Imm8P(op: bigint): boolean {
  return (
    (al_bool((op >= 112n)) && al_bool((op <= 115n))) ||
    (
      al_bool((op === 194n)) ||
      (al_bool((op === 196n)) || (al_bool((op === 197n)) || al_bool((op === 198n))))
    )
  );
}

/**
 * True when VEX.256 (`L=1`) map/opcode is a 256-bit AVX/AVX2 integer instruction the x86-64 backend emits only behind
 * `rt_has_avx2_fma` (vpsubq/vpand/vpmuludq/vpunpcklqdq/shifts/vpshufd/vpbroadcastq/vinserti128/vextracti128 plus
 * vpaddq/vpxor/vpor/vpcmpeqb and vmovdqu loads/stores).
 */
// local
function xavFpAvx2IntOpP(mapSel: bigint, op: bigint): boolean {
  return (
    (al_bool((mapSel === 2n)) && al_bool((op === 89n))) ||
    (
      (al_bool((mapSel === 3n)) && (al_bool((op === 56n)) || al_bool((op === 57n)))) ||
      (
        al_bool((mapSel === 1n)) &&
        (
          al_bool((op === 251n)) ||
          (
            al_bool((op === 219n)) ||
            (
              al_bool((op === 244n)) ||
              (
                al_bool((op === 108n)) ||
                (
                  al_bool((op === 115n)) ||
                  (
                    al_bool((op === 112n)) ||
                    (
                      al_bool((op === 212n)) ||
                      (
                        al_bool((op === 239n)) ||
                        (
                          al_bool((op === 235n)) ||
                          (al_bool((op === 116n)) || (al_bool((op === 111n)) || al_bool((op === 127n))))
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

/** Decode a 2-byte (`C5`) or 3-byte (`C4`) VEX instruction starting at `p`. */
// local
function xavFpDecVex(s: string, p0: bigint, p: bigint, end: bigint, pc: bigint): readonly unknown[] {
  const v0 = al_at(s, p);
  const vex3 = al_bool((v0 === 196n));
  const hdr = (al_truthy(vex3) ? 3n : 2n);
  if ((al_wrap((p + al_wrap((hdr + 1n)))) > end)) {
    return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
  } else {
    const b1 = al_at(s, al_wrap((p + 1n)));
    const mapSel = (al_truthy(vex3) ? (b1 & 31n) : 1n);
    const rexR = (((b1 & 128n) === 0n) ? 1n : 0n);
    const rexB = ((al_truthy(vex3) && ((b1 & 32n) === 0n)) ? 1n : 0n);
    const vexL = al_bool((!((al_at(s, al_wrap((p + (al_truthy(vex3) ? 2n : 1n)))) & 4n) === 0n)));
    const op = al_at(s, al_wrap((p + hdr)));
    const pMrm = al_wrap((p + al_wrap((hdr + 1n))));
    if (((mapSel < 1n) || (mapSel > 3n))) {
      return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
    } else if (((mapSel === 1n) && (op === 119n))) {
      return [al_wrap((pMrm - p0)), sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
    } else {
      const mr = xavFpDecModrm(s, pMrm, end, rexR, rexB);
      const pImm = al_at(mr, 0n);
      const hasImm = ((mapSel === 3n) ? true : ((mapSel === 1n) ? xavFpVexM1Imm8P(op) : null));
      const pEnd = (((pImm >= 0n) && al_truthy(hasImm)) ? al_wrap((pImm + 1n)) : pImm);
      const fpx = (((mapSel === 2n) && al_truthy(xavFpFma3OpP(op))) ? sym("fma") : ((al_truthy(vexL) && al_truthy(xavFpAvx2IntOpP(mapSel, op))) ? sym("avx2") : ((al_truthy(vex3) && (mapSel === 1n) && ((op === 110n) || (op === 126n))) ? sym("avx2") : ((((mapSel === 2n) && (op === 19n)) || ((mapSel === 3n) && (op === 29n))) ? sym("f16c") : null))));
      const wrP = (
        al_bool((mapSel === 1n)) &&
        (
          al_bool((op === 17n)) ||
          (al_bool((op === 127n)) || (al_bool((op === 41n)) || al_bool((op === 214n))))
        )
      );
      const ripP = al_at(mr, 4n);
      const ripA = (al_truthy(ripP) ? al_wrap((al_wrap((pc + al_wrap((pEnd - p0)))) + al_at(mr, 5n))) : 0n);
      const rk = (al_truthy(ripP) ? (al_truthy(wrP) ? sym("write") : sym("read")) : null);
      if (((pImm < 0n) || (pEnd > end))) {
        return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
      } else {
        return [al_wrap((pEnd - p0)), sym("other"), 0n, 0n, rk, ripA, null, fpx, [sym("kill-all")]];
      }
    }
  }
}

/** Decode a 4-byte EVEX (`62 P0 P1 P2`) instruction starting at `p`. */
// local
function xavFpDecEvex(s: string, p0: bigint, p: bigint, end: bigint, pc: bigint): readonly unknown[] {
  if ((al_wrap((p + 5n)) > end)) {
    return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
  } else {
    const e0 = al_at(s, al_wrap((p + 1n)));
    const e1 = al_at(s, al_wrap((p + 2n)));
    const mapSel = (e0 & 7n);
    const rexR = (((e0 & 128n) === 0n) ? 1n : 0n);
    const rexB = (((e0 & 32n) === 0n) ? 1n : 0n);
    const op = al_at(s, al_wrap((p + 4n)));
    const pMrm = al_wrap((p + 5n));
    if (((!((e0 & 8n) === 0n)) || (!((e1 & 4n) === 4n)) || (mapSel < 1n) || (mapSel > 3n))) {
      return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
    } else {
      const mr = xavFpDecModrm(s, pMrm, end, rexR, rexB);
      const pImm = al_at(mr, 0n);
      const hasImm = ((mapSel === 3n) ? true : ((mapSel === 1n) ? xavFpVexM1Imm8P(op) : null));
      const pEnd = (((pImm >= 0n) && al_truthy(hasImm)) ? al_wrap((pImm + 1n)) : pImm);
      const fpx = sym("avx512");
      const wrP = (
        al_bool((mapSel === 1n)) &&
        (
          al_bool((op === 17n)) ||
          (al_bool((op === 127n)) || (al_bool((op === 41n)) || al_bool((op === 214n))))
        )
      );
      const ripP = al_at(mr, 4n);
      const ripA = (al_truthy(ripP) ? al_wrap((al_wrap((pc + al_wrap((pEnd - p0)))) + al_at(mr, 5n))) : 0n);
      const rk = (al_truthy(ripP) ? (al_truthy(wrP) ? sym("write") : sym("read")) : null);
      if (((pImm < 0n) || (pEnd > end))) {
        return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
      } else {
        return [al_wrap((pEnd - p0)), sym("other"), 0n, 0n, rk, ripA, null, fpx, [sym("kill-all")]];
      }
    }
  }
}

/** True when `0F <op>` is an allowed ModRM instruction in our fail-closed x86-64 decoder. */
// local
function xavFp0fModrmOkP(op: bigint): boolean {
  return (
    (al_bool((op >= 16n)) && al_bool((op <= 23n))) ||
    (
      al_bool((op === 31n)) ||
      (
        (al_bool((op >= 40n)) && al_bool((op <= 47n))) ||
        (
          (al_bool((op >= 64n)) && al_bool((op <= 118n))) ||
          (
            al_bool((op === 126n)) ||
            (
              al_bool((op === 127n)) ||
              (
                (al_bool((op >= 144n)) && al_bool((op <= 159n))) ||
                (
                  al_bool((op === 163n)) ||
                  (
                    al_bool((op === 164n)) ||
                    (
                      al_bool((op === 165n)) ||
                      (
                        al_bool((op === 171n)) ||
                        (
                          al_bool((op === 172n)) ||
                          (
                            al_bool((op === 173n)) ||
                            (
                              al_bool((op === 174n)) ||
                              (
                                al_bool((op === 175n)) ||
                                (
                                  al_bool((op === 176n)) ||
                                  (
                                    al_bool((op === 177n)) ||
                                    (
                                      al_bool((op === 179n)) ||
                                      (
                                        al_bool((op === 182n)) ||
                                        (
                                          al_bool((op === 183n)) ||
                                          (
                                            al_bool((op === 184n)) ||
                                            (
                                              al_bool((op === 186n)) ||
                                              (
                                                al_bool((op === 187n)) ||
                                                (
                                                  al_bool((op === 188n)) ||
                                                  (
                                                    al_bool((op === 189n)) ||
                                                    (
                                                      al_bool((op === 190n)) ||
                                                      (
                                                        al_bool((op === 191n)) ||
                                                        (
                                                          al_bool((op === 192n)) ||
                                                          (
                                                            al_bool((op === 193n)) ||
                                                            (
                                                              al_bool((op === 194n)) ||
                                                              (
                                                                al_bool((op === 196n)) ||
                                                                (
                                                                  al_bool((op === 197n)) ||
                                                                  (al_bool((op === 198n)) || (al_bool((op >= 208n)) && al_bool((op <= 255n))))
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

/** Decode a 2-byte `0F <op2>` instruction starting at `p2` (byte after `0F`), fail-closed on unknown opcodes. */
// local
function xavFpDec0f(s: string, p0: bigint, p2: bigint, end: bigint, pc: bigint, rexR: bigint, rexB: bigint): readonly unknown[] {
  if ((p2 >= end)) {
    return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
  } else {
    const op = al_at(s, p2);
    const p3 = al_wrap((p2 + 1n));
    if (((op >= 128n) && (op <= 143n))) {
      if ((al_wrap((p3 + 4n)) > end)) {
        return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
      } else {
        const ln = al_wrap((al_wrap((p3 + 4n)) - p0));
        return [
          ln,
          sym("jcc"),
          al_wrap((al_wrap((pc + ln)) + xavFpI32(s, p3))),
          (op & 15n),
          null,
          0n,
          null,
          null,
          [sym("nop")]
        ];
      }
    } else if (((op === 11n) || (op === 5n) || (op === 162n) || (op === 49n))) {
      return [
        al_wrap((p3 - p0)),
        ((op === 11n) ? sym("trap") : sym("other")),
        0n,
        0n,
        null,
        0n,
        null,
        null,
        ((op === 11n) ? [sym("nop")] : [sym("kill-all")])
      ];
    } else if (((op === 1n) && (p3 < end) && (al_at(s, p3) === 208n))) {
      return [al_wrap((al_wrap((p3 + 1n)) - p0)), sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
    } else if (((op >= 200n) && (op <= 207n))) {
      return [
        al_wrap((p3 - p0)),
        sym("other"),
        0n,
        0n,
        null,
        0n,
        null,
        null,
        [sym("kill-r"), (al_wrap((op - 200n)) | al_wrap((rexB << 3n))), true]
      ];
    } else if (((op === 56n) || (op === 58n))) {
      if ((p3 >= end)) {
        return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
      } else {
        const op3 = al_at(s, p3);
        const mr = xavFpDecModrm(s, al_wrap((p3 + 1n)), end, rexR, rexB);
        const pe = ((op === 58n) ? al_wrap((al_at(mr, 0n) + 1n)) : al_at(mr, 0n));
        const fpx = (((op === 58n) && (op3 === 11n)) ? sym("sse41") : null);
        if (((al_at(mr, 0n) < 0n) || (pe > end))) {
          return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
        } else {
          return [
            al_wrap((pe - p0)),
            sym("other"),
            0n,
            0n,
            (al_truthy(al_at(mr, 4n)) ? sym("read") : null),
            (al_truthy(al_at(mr, 4n)) ? al_wrap((al_wrap((pc + al_wrap((pe - p0)))) + al_at(mr, 5n))) : 0n),
            null,
            fpx,
            [sym("kill-all")]
          ];
        }
      }
    } else if ((!al_truthy(xavFp0fModrmOkP(op)))) {
      return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
    } else {
      const mr = xavFpDecModrm(s, p3, end, rexR, rexB);
      const pImm = al_at(mr, 0n);
      const hasI8 = (
        al_bool((op === 112n)) ||
        (
          al_bool((op === 113n)) ||
          (
            al_bool((op === 114n)) ||
            (
              al_bool((op === 115n)) ||
              (
                al_bool((op === 164n)) ||
                (
                  al_bool((op === 172n)) ||
                  (
                    al_bool((op === 186n)) ||
                    (
                      al_bool((op === 194n)) ||
                      (al_bool((op === 196n)) || (al_bool((op === 197n)) || al_bool((op === 198n))))
                    )
                  )
                )
              )
            )
          )
        )
      );
      const pe = (((pImm >= 0n) && al_truthy(hasI8)) ? al_wrap((pImm + 1n)) : pImm);
      const wrP = (
        al_bool((op === 17n)) ||
        (
          al_bool((op === 41n)) ||
          (
            al_bool((op === 127n)) ||
            (
              al_bool((op === 176n)) ||
              (
                al_bool((op === 177n)) ||
                (
                  al_bool((op === 192n)) ||
                  (
                    al_bool((op === 193n)) ||
                    (al_bool((op === 214n)) || (al_bool((op >= 144n)) && al_bool((op <= 159n))))
                  )
                )
              )
            )
          )
        )
      );
      const ripP = al_at(mr, 4n);
      const ripA = (al_truthy(ripP) ? al_wrap((al_wrap((pc + al_wrap((pe - p0)))) + al_at(mr, 5n))) : 0n);
      const rop = (((op === 31n) ||
        (op === 16n) ||
        (op === 40n) ||
        ((op >= 81n) && (op <= 95n)) ||
        (op === 110n) ||
        (op === 111n)) ? [sym("nop")] : (((op === 182n) ||
        (op === 183n) ||
        (op === 190n) ||
        (op === 191n) ||
        ((op >= 64n) && (op <= 79n))) ? [sym("kill-r"), al_at(mr, 2n), true] : (((op === 175n) || (op === 184n) || (op === 188n) || (op === 189n)) ? [sym("kill-r"), al_at(mr, 2n), null] : (((op === 46n) || (op === 47n)) ? [sym("kill-flags")] : [sym("kill-all")]))));
      if (((pImm < 0n) || (pe > end))) {
        return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
      } else {
        return [
          al_wrap((pe - p0)),
          ((op === 31n) ? sym("nop") : sym("other")),
          0n,
          0n,
          (al_truthy(ripP) ? (al_truthy(wrP) ? sym("write") : sym("read")) : null),
          ripA,
          null,
          null,
          rop
        ];
      }
    }
  }
}

/** True when 1-byte `op` is an ALU `r/m, r` opcode (`00,01,08,09,10,11,18,19,20,21,28,29,30,31,38,39`). */
// local
function xavFpAluMrP(op: bigint): boolean {
  return (al_bool((op <= 57n)) && al_bool(((op & 7n) <= 1n)));
}

/** True when 1-byte `op` is an ALU `r, r/m` opcode (`02,03,0A,0B,12,13,1A,1B,22,23,2A,2B,32,33,3A,3B`). */
// local
function xavFpAluRmP(op: bigint): boolean {
  return (
    (op <= 59n)
      ? (() => {
        const lo = (op & 7n);
        return (al_bool((lo === 2n)) || al_bool((lo === 3n)));
      })()
      : null
  );
}

/** True when 1-byte `op` (with ModRM `reg-lo`) is an allowed 1-byte ModRM opcode in our fail-closed decoder. */
// local
function xavFp1bModrmOkP(op: bigint, regLo: bigint): boolean {
  return al_or(
    xavFpAluMrP(op),
    () => al_or(
      xavFpAluRmP(op),
      () => (
        al_bool((op === 99n)) ||
        (
          al_bool((op === 105n)) ||
          (
            al_bool((op === 107n)) ||
            (
              al_bool((op === 128n)) ||
              (
                al_bool((op === 129n)) ||
                (
                  al_bool((op === 131n)) ||
                  (
                    al_bool((op === 132n)) ||
                    (
                      al_bool((op === 133n)) ||
                      (
                        al_bool((op === 134n)) ||
                        (
                          al_bool((op === 135n)) ||
                          (
                            al_bool((op === 136n)) ||
                            (
                              al_bool((op === 137n)) ||
                              (
                                al_bool((op === 138n)) ||
                                (
                                  al_bool((op === 139n)) ||
                                  (
                                    al_bool((op === 141n)) ||
                                    (
                                      (al_bool((op === 143n)) && al_bool((regLo === 0n))) ||
                                      (
                                        al_bool((op === 192n)) ||
                                        (
                                          al_bool((op === 193n)) ||
                                          (
                                            ((al_bool((op === 198n)) || al_bool((op === 199n))) && al_bool((regLo === 0n))) ||
                                            (
                                              al_bool((op === 208n)) ||
                                              (
                                                al_bool((op === 209n)) ||
                                                (
                                                  al_bool((op === 210n)) ||
                                                  (
                                                    al_bool((op === 211n)) ||
                                                    (
                                                      al_bool((op === 246n)) ||
                                                      (
                                                        al_bool((op === 247n)) ||
                                                        (
                                                          (al_bool((op === 254n)) && al_bool((regLo <= 1n))) ||
                                                          (
                                                            al_bool((op === 255n)) &&
                                                            (al_bool((regLo <= 2n)) || (al_bool((regLo === 4n)) || al_bool((regLo === 6n))))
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

/** True when 1-byte `op` operates on 8-bit register/memory operands (legacy high-byte AH/CH/DH/BH risk). */
// local
function xavFp8bitOpP(op: bigint): boolean {
  return (
    (op === 128n)
      ? true
      : (
        (op === 134n)
          ? true
          : (
            (op === 136n)
              ? true
              : (
                (op === 138n)
                  ? true
                  : (
                    (op === 192n)
                      ? true
                      : (
                        (op === 198n)
                          ? true
                          : (
                            (op === 208n)
                              ? true
                              : (
                                (op === 210n)
                                  ? true
                                  : (
                                    (op === 246n)
                                      ? true
                                      : (
                                        (op === 254n)
                                          ? true
                                          : (al_truthy(al_or(xavFpAluMrP(op), () => xavFpAluRmP(op))) ? al_bool(((op & 1n) === 0n)) : null)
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

/** Compute strict-allowlist `reg-op` for a validated 1-byte ModRM instruction (conservative on 8-bit reg writes & FS/GS). */
// local
function xavFp1bRop(op: bigint, mod: bigint, reg: bigint, rm: bigint, regLo: bigint, rexW: bigint, p66: boolean, pseg: boolean, ripP: boolean, rk: unknown, ripA: bigint, rbpP: boolean, rbpD: bigint, wrP: boolean, iv: bigint): readonly unknown[] {
  const is8 = xavFp8bitOpP(op);
  const wSz = (al_truthy(is8) ? 1n : ((rexW === 1n) ? 8n : (al_truthy(p66) ? 2n : 4n)));
  const cmpP = (
    al_bool((op === 56n)) ||
    (
      al_bool((op === 57n)) ||
      (
        al_bool((op === 58n)) ||
        (
          al_bool((op === 59n)) ||
          (
            al_bool((op === 132n)) ||
            (
              al_bool((op === 133n)) ||
              (
                (
                  (al_bool((op === 128n)) || (al_bool((op === 129n)) || al_bool((op === 131n)))) &&
                  al_bool((regLo === 7n))
                ) ||
                ((al_bool((op === 246n)) || al_bool((op === 247n))) && al_bool((regLo <= 1n)))
              )
            )
          )
        )
      )
    )
  );
  if (((op === 255n) && (regLo === 2n))) {
    return [sym("kill-all")];
  } else if (((op === 255n) && (regLo === 4n))) {
    return [sym("nop")];
  } else if (((op === 134n) || (op === 135n))) {
    return [sym("xchg")];
  } else if ((((op === 246n) || (op === 247n)) && (regLo >= 4n))) {
    return [sym("kill-all")];
  } else if (al_truthy(pseg)) {
    if (al_truthy(ripP)) {
      return [sym("kill-all")];
    } else if (al_truthy(wrP)) {
      return [sym("kill-all")];
    } else if (((!al_truthy(is8)) && ((op === 139n) || (op === 141n) || (op === 99n)))) {
      return [sym("kill-r"), reg, true];
    } else {
      return [sym("kill-all")];
    }
  } else if ((al_truthy(ripP) && al_eq(rk, sym("load")))) {
    return [sym("load-flag"), reg, ripA];
  } else if ((al_truthy(ripP) && al_eq(rk, sym("cmp0")))) {
    return [sym("cmp-m0"), ripA];
  } else if ((al_truthy(ripP) && (op === 141n))) {
    return [sym("lea-rip"), reg];
  } else if (((op === 141n) && (!(mod === 3n)))) {
    return [sym("lea-reg"), reg, rm];
  } else if (((op === 137n) && (rexW === 1n) && (mod === 3n))) {
    return [sym("mov-rr"), rm, reg];
  } else if (((op === 139n) && (rexW === 1n) && (mod === 3n))) {
    return [sym("mov-rr"), reg, rm];
  } else if (((op === 137n) && (rexW === 1n) && al_truthy(rbpP))) {
    return [sym("spill"), rbpD, reg];
  } else if (((op === 139n) && (rexW === 1n) && al_truthy(rbpP))) {
    return [sym("reload"), reg, rbpD];
  } else if (((op === 137n) && (!(mod === 3n)) && (rm === 4n))) {
    return [sym("stk-store"), reg];
  } else if (((op === 133n) && (rexW === 1n) && (mod === 3n) && (reg === rm))) {
    return [sym("test-r"), reg];
  } else if ((((op === 131n) || (op === 129n)) &&
    (rexW === 1n) &&
    (mod === 3n) &&
    (regLo === 7n) &&
    (iv === 0n))) {
    return [sym("cmp-r0"), rm];
  } else if (al_truthy(cmpP)) {
    return [sym("kill-flags")];
  } else if ((al_truthy(is8) && ((mod === 3n) || al_truthy(xavFpAluRmP(op)) || (op === 138n)))) {
    return [sym("kill-all")];
  } else if (((op === 139n) || (op === 141n) || (op === 99n))) {
    return [sym("kill-r"), reg, true];
  } else if ((al_truthy(xavFpAluRmP(op)) || (op === 105n) || (op === 107n))) {
    return [sym("kill-r"), reg, null];
  } else if (((mod === 3n) && ((op === 137n) || (op === 199n) || (op === 143n)))) {
    return [sym("kill-r"), rm, true];
  } else if (((mod === 3n) && (!(op === 255n)))) {
    return [sym("kill-r"), rm, null];
  } else if (((mod === 3n) && (op === 255n) && (regLo <= 1n))) {
    return [sym("kill-r"), rm, null];
  } else if (((op === 255n) && (regLo === 6n))) {
    return [sym("kill-mem"), true];
  } else if ((al_truthy(wrP) && al_truthy(rbpP))) {
    return [
      sym("kill-slot"),
      rbpD,
      wSz,
      (
        al_bool((op === 136n)) ||
        (al_bool((op === 137n)) || (al_bool((op === 198n)) || al_bool((op === 199n))))
      )
    ];
  } else if (al_truthy(wrP)) {
    return [
      sym("kill-mem"),
      (
        al_bool((op === 136n)) ||
        (al_bool((op === 137n)) || (al_bool((op === 198n)) || al_bool((op === 199n))))
      )
    ];
  } else {
    return [sym("kill-all")];
  }
}

/** Decode a 1-byte x86-64 opcode with ModRM (strict allowlist; fails closed on unknown opcodes). */
// local
function xavFpDec1bModrm(s: string, p0: bigint, op: bigint, p: bigint, end: bigint, pc: bigint, rexW: bigint, rexR: bigint, rexB: bigint, p66: boolean, plock: boolean, pseg: boolean): readonly unknown[] {
  const mr = xavFpDecModrm(s, p, end, rexR, rexB);
  const pImm = al_at(mr, 0n);
  const mod = al_at(mr, 1n);
  const reg = al_at(mr, 2n);
  const rm = al_at(mr, 3n);
  const ripP = al_at(mr, 4n);
  const rbpP = al_at(mr, 6n);
  const rbpD = al_at(mr, 7n);
  const regLo = (reg & 7n);
  if (((pImm < 0n) || (!(al_truthy(xavFp1bModrmOkP(op, regLo)))))) {
    return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
  } else {
    const immSz = (((op === 128n) ||
      (op === 131n) ||
      (op === 192n) ||
      (op === 193n) ||
      (op === 198n) ||
      (op === 107n)) ? 1n : (((op === 246n) && (regLo <= 1n)) ? 1n : (((op === 129n) || (op === 199n) || (op === 105n) || ((op === 247n) && (regLo <= 1n))) ? ((al_truthy(p66) && (rexW === 0n)) ? 2n : 4n) : 0n)));
    const pe = al_wrap((pImm + immSz));
    if ((pe > end)) {
      return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
    } else {
      const ln = al_wrap((pe - p0));
      const iv = ((immSz === 0n) ? 0n : ((immSz === 1n) ? (((op === 192n) || (op === 193n) || (op === 246n)) ? al_at(s, pImm) : xavFpI8(s, pImm)) : ((immSz === 2n) ? (al_at(s, pImm) | al_wrap((al_at(s, al_wrap((pImm + 1n))) << 8n))) : xavFpI32(s, pImm))));
      const imms = ((immSz > 0n) ? [iv] : null);
      const ripA = (al_truthy(ripP) ? al_wrap((al_wrap((pc + ln)) + al_at(mr, 5n))) : 0n);
      const wrP = (
        al_truthy(plock)
          ? plock
          : (
            (op === 136n)
              ? true
              : (
                (op === 137n)
                  ? true
                  : (
                    (op === 198n)
                      ? true
                      : (
                        (op === 199n)
                          ? true
                          : (
                            (op === 134n)
                              ? true
                              : (
                                (op === 135n)
                                  ? true
                                  : al_or(
                                    (al_truthy(xavFpAluMrP(op)) ? (al_bool((!(op === 56n))) && al_bool((!(op === 57n)))) : null),
                                    () => (
                                      al_bool((op === 192n)) ||
                                      (
                                        al_bool((op === 193n)) ||
                                        (
                                          al_bool((op === 208n)) ||
                                          (
                                            al_bool((op === 209n)) ||
                                            (
                                              al_bool((op === 210n)) ||
                                              (
                                                al_bool((op === 211n)) ||
                                                (
                                                  (
                                                    (al_bool((op === 128n)) || (al_bool((op === 129n)) || al_bool((op === 131n)))) &&
                                                    al_bool((!(regLo === 7n)))
                                                  ) ||
                                                  (
                                                    (
                                                      (al_bool((op === 246n)) || al_bool((op === 247n))) &&
                                                      (al_bool((regLo >= 2n)) && al_bool((regLo <= 3n)))
                                                    ) ||
                                                    (al_bool((op === 254n)) || (al_bool((op === 255n)) && al_bool((regLo <= 1n))))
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
      const rk = ((!al_truthy(ripP)) ? null : (al_truthy(pseg) ? (al_truthy(wrP) ? sym("write") : sym("read")) : ((op === 141n) ? sym("lea") : (al_truthy(wrP) ? sym("write") : (((op === 139n) && (rexW === 1n)) ? sym("load") : ((((op === 131n) || (op === 129n)) && (rexW === 1n) && (regLo === 7n) && (iv === 0n)) ? sym("cmp0") : (((op === 133n) || ((op === 247n) && (regLo <= 1n))) ? sym("test") : sym("read"))))))));
      const kind = (((op === 255n) && (regLo === 2n)) ? sym("icall") : (((op === 255n) && (regLo === 4n)) ? sym("ijmp") : sym("other")));
      const rop = xavFp1bRop(op, mod, reg, rm, regLo, rexW, p66, pseg, ripP, rk, ripA, rbpP, rbpD, wrP, iv);
      return [ln, kind, 0n, 0n, rk, ripA, imms, null, rop];
    }
  }
}

/** Consume legacy prefixes and optional REX byte, then dispatch to VEX / EVEX / 0F / 1-byte decoder (fail-closed). */
// local
function xavFpDecPfx(s: string, p0: bigint, p: bigint, end: bigint, pc: bigint, p66: boolean, pf2: boolean, pf3: boolean, plock: boolean, pseg: boolean): readonly unknown[] {
  if (((p >= end) || (al_wrap((p - p0)) > 4n))) {
    return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
  } else {
    const b = al_at(s, p);
    if ((b === 102n)) {
      return xavFpDecPfx(s, p0, al_wrap((p + 1n)), end, pc, true, pf2, pf3, plock, pseg);
    } else if ((b === 242n)) {
      return xavFpDecPfx(s, p0, al_wrap((p + 1n)), end, pc, p66, true, pf3, plock, pseg);
    } else if ((b === 243n)) {
      return xavFpDecPfx(s, p0, al_wrap((p + 1n)), end, pc, p66, pf2, true, plock, pseg);
    } else if ((b === 240n)) {
      return xavFpDecPfx(s, p0, al_wrap((p + 1n)), end, pc, p66, pf2, pf3, true, pseg);
    } else if (((b === 101n) || (b === 100n) || (b === 46n) || (b === 38n) || (b === 54n) || (b === 62n))) {
      return xavFpDecPfx(s, p0, al_wrap((p + 1n)), end, pc, p66, pf2, pf3, plock, true);
    } else if (((b === 196n) || (b === 197n))) {
      return xavFpDecVex(s, p0, p, end, pc);
    } else if ((b === 98n)) {
      return xavFpDecEvex(s, p0, p, end, pc);
    } else {
      const hasRex = (al_bool((b >= 64n)) && al_bool((b <= 79n)));
      const rexW = (al_truthy(hasRex) ? ((b >> 3n) & 1n) : 0n);
      const rexR = (al_truthy(hasRex) ? ((b >> 2n) & 1n) : 0n);
      const rexB = (al_truthy(hasRex) ? (b & 1n) : 0n);
      const p1 = (al_truthy(hasRex) ? al_wrap((p + 1n)) : p);
      if ((p1 >= end)) {
        return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
      } else {
        const op = al_at(s, p1);
        const p2 = al_wrap((p1 + 1n));
        if ((op === 15n)) {
          return xavFpDec0f(s, p0, p2, end, pc, rexR, rexB);
        } else if ((op === 232n)) {
          if ((al_wrap((p2 + 4n)) > end)) {
            return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
          } else {
            const ln = al_wrap((al_wrap((p2 + 4n)) - p0));
            const tgt = al_wrap((al_wrap((pc + ln)) + xavFpI32(s, p2)));
            return [ln, sym("call"), tgt, 0n, null, 0n, null, null, [sym("direct-call"), tgt]];
          }
        } else if ((op === 233n)) {
          if ((al_wrap((p2 + 4n)) > end)) {
            return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
          } else {
            const ln = al_wrap((al_wrap((p2 + 4n)) - p0));
            return [
              ln,
              sym("jmp"),
              al_wrap((al_wrap((pc + ln)) + xavFpI32(s, p2))),
              0n,
              null,
              0n,
              null,
              null,
              [sym("nop")]
            ];
          }
        } else if ((op === 235n)) {
          if ((p2 >= end)) {
            return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
          } else {
            const ln = al_wrap((al_wrap((p2 + 1n)) - p0));
            return [
              ln,
              sym("jmp"),
              al_wrap((al_wrap((pc + ln)) + xavFpI8(s, p2))),
              0n,
              null,
              0n,
              null,
              null,
              [sym("nop")]
            ];
          }
        } else if (((op >= 112n) && (op <= 127n))) {
          if ((p2 >= end)) {
            return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
          } else {
            const ln = al_wrap((al_wrap((p2 + 1n)) - p0));
            return [
              ln,
              sym("jcc"),
              al_wrap((al_wrap((pc + ln)) + xavFpI8(s, p2))),
              (op & 15n),
              null,
              0n,
              null,
              null,
              [sym("nop")]
            ];
          }
        } else if ((op === 195n)) {
          return [al_wrap((p2 - p0)), sym("ret"), 0n, 0n, null, 0n, null, null, [sym("nop")]];
        } else if ((op === 204n)) {
          return [al_wrap((p2 - p0)), sym("trap"), 0n, 0n, null, 0n, null, null, [sym("nop")]];
        } else if ((op === 144n)) {
          return [al_wrap((p2 - p0)), sym("nop"), 0n, 0n, null, 0n, null, null, [sym("nop")]];
        } else if (((op === 153n) ||
          (op === 152n) ||
          (op === 156n) ||
          (op === 157n) ||
          (op === 201n) ||
          (op === 248n) ||
          (op === 249n) ||
          (op === 252n) ||
          (op === 253n) ||
          ((op >= 164n) && (op <= 167n)) ||
          ((op >= 170n) && (op <= 175n)))) {
          return [al_wrap((p2 - p0)), sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
        } else if (((op >= 80n) && (op <= 95n))) {
          return [
            al_wrap((p2 - p0)),
            sym("other"),
            0n,
            0n,
            null,
            0n,
            null,
            null,
            (
              (op >= 88n)
                ? [sym("pop-r"), (al_wrap((op - 88n)) | al_wrap((rexB << 3n)))]
                : [sym("push-r"), (al_wrap((op - 80n)) | al_wrap((rexB << 3n)))]
            )
          ];
        } else if ((op === 106n)) {
          if ((p2 >= end)) {
            return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
          } else {
            return [
              al_wrap((al_wrap((p2 + 1n)) - p0)),
              sym("other"),
              0n,
              0n,
              null,
              0n,
              [xavFpI8(s, p2)],
              null,
              [sym("push-imm")]
            ];
          }
        } else if ((op === 104n)) {
          if ((al_wrap((p2 + 4n)) > end)) {
            return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
          } else {
            return [
              al_wrap((al_wrap((p2 + 4n)) - p0)),
              sym("other"),
              0n,
              0n,
              null,
              0n,
              [xavFpI32(s, p2)],
              null,
              [sym("push-imm")]
            ];
          }
        } else if (((op >= 184n) && (op <= 191n))) {
          const isz = ((rexW === 1n) ? 8n : 4n);
          const r = (al_wrap((op - 184n)) | al_wrap((rexB << 3n)));
          if ((al_wrap((p2 + isz)) > end)) {
            return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
          } else {
            const iv = ((isz === 8n) ? xavFpU64(s, p2) : xavFpU32(s, p2));
            return [
              al_wrap((al_wrap((p2 + isz)) - p0)),
              sym("other"),
              0n,
              0n,
              null,
              0n,
              [iv],
              null,
              [sym("kill-r"), r, true]
            ];
          }
        } else if (((op >= 176n) && (op <= 183n))) {
          if ((p2 >= end)) {
            return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
          } else {
            return [
              al_wrap((al_wrap((p2 + 1n)) - p0)),
              sym("other"),
              0n,
              0n,
              null,
              0n,
              [al_at(s, p2)],
              null,
              [sym("kill-all")]
            ];
          }
        } else if (((op === 5n) ||
          (op === 13n) ||
          (op === 21n) ||
          (op === 29n) ||
          (op === 37n) ||
          (op === 45n) ||
          (op === 53n) ||
          (op === 61n) ||
          (op === 169n))) {
          if ((al_wrap((p2 + 4n)) > end)) {
            return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
          } else {
            return [
              al_wrap((al_wrap((p2 + 4n)) - p0)),
              sym("other"),
              0n,
              0n,
              null,
              0n,
              [xavFpI32(s, p2)],
              null,
              (((op === 61n) || (op === 169n)) ? [sym("kill-flags")] : [sym("kill-r"), 0n, null])
            ];
          }
        } else if (((op === 4n) ||
          (op === 12n) ||
          (op === 20n) ||
          (op === 28n) ||
          (op === 36n) ||
          (op === 44n) ||
          (op === 52n) ||
          (op === 60n) ||
          (op === 168n))) {
          if ((p2 >= end)) {
            return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
          } else {
            return [
              al_wrap((al_wrap((p2 + 1n)) - p0)),
              sym("other"),
              0n,
              0n,
              null,
              0n,
              [al_at(s, p2)],
              null,
              (((op === 60n) || (op === 168n)) ? [sym("kill-flags")] : [sym("kill-all")])
            ];
          }
        } else if ((op === 194n)) {
          if ((al_wrap((p2 + 2n)) > end)) {
            return [-1n, sym("other"), 0n, 0n, null, 0n, null, null, [sym("kill-all")]];
          } else {
            return [al_wrap((al_wrap((p2 + 2n)) - p0)), sym("ret"), 0n, 0n, null, 0n, null, null, [sym("nop")]];
          }
        } else {
          return xavFpDec1bModrm(s, p0, op, p2, end, pc, rexW, rexR, rexB, p66, plock, pseg);
        }
      }
    }
  }
}

/** Decode one x86-64 instruction at file offset `p` (virtual address `pc`), returning the 9-element tuple. */
export function xavFpDecodeOne(s: string, p: bigint, end: bigint, pc: bigint): readonly unknown[] {
  return xavFpDecPfx(s, p, p, end, pc, null, null, null, null, null);
}

/** Convert a list to a vector in O(N) via in-place `!vec` updates. */
// local
/** @unique v: (!vec any) */
function xavFpL2vLoop(xs: readonly unknown[], v: readonly unknown[], i: bigint): readonly unknown[] {
  if ((xs === null)) {
    return v;
  } else {
    return xavFpL2vLoop(tail(xs), mapPut(v, i, head(xs)), al_wrap((i + 1n)));
  }
}

/** Allocate and fill a vector from list `xs` in O(N). */
// local
function xavFpListToVec(xs: readonly unknown[]): readonly unknown[] {
  return xavFpL2vLoop(xs, new Array(al_idx(xavListLen(xs))).fill(null), 0n);
}

/** Decode all instructions of item `[start-va, end-va)` from `elf`, returning `#(err insts-vec off-to-idx)`. */
// local
function xavFpDecodeItemLoop(elf: string, p: bigint, end: bigint, vbase: bigint, idx: bigint, o2i: ReadonlyMap<unknown, unknown>, acc: readonly unknown[]): readonly unknown[] {
  if ((p >= end)) {
    return ["", xavFpListToVec(reverse(acc)), o2i];
  } else {
    const pc = al_wrap((vbase + p));
    const d = xavFpDecodeOne(elf, p, end, pc);
    const ln = al_at(d, 0n);
    if (((ln <= 0n) || (al_wrap((p + ln)) > end))) {
      return [("failed to decode x86-64 instruction at VA " + al_str(pc)), [], o2i];
    } else {
      return xavFpDecodeItemLoop(elf, al_wrap((p + ln)), end, vbase, al_wrap((idx + 1n)), mapPut(o2i, pc, idx), cons(
        [
          pc,
          ln,
          al_at(d, 1n),
          al_at(d, 2n),
          al_at(d, 3n),
          al_at(d, 4n),
          al_at(d, 5n),
          al_at(d, 6n),
          al_at(d, 7n),
          al_at(d, 8n)
        ],
        acc
      ));
    }
  }
}

/** Trusted stub names allowed in `(stub NAME tramp ...)` records (all compiler trampolines + HW crypto/PQC/ECC/FFI leaves). */
// local
function xavFpKnownStubP(nm: string): boolean {
  return (
    al_equal(nm, "_start") ||
    (
      al_equal(nm, "m4b_detect_cpu_features") ||
      (
        al_equal(nm, "m4b_detect_sse42") ||
        (
          al_equal(nm, "m4b_detect_sse41") ||
          (
            al_equal(nm, "m4b_detect_avx512vl_dq") ||
            (
              al_equal(nm, "m4b_cstr_eq") ||
              (
                al_equal(nm, "m4b_cstr_len") ||
                (
                  al_equal(nm, "m4b_write_u64") ||
                  (
                    al_equal(nm, "m4b_print_gc_stats") ||
                    (
                      al_equal(nm, "m4b_parse_cli_dashdash") ||
                      (
                        al_equal(nm, "m4b_run_cli_call") ||
                        (
                          al_equal(nm, "rt_gc_entry") ||
                          (
                            al_equal(nm, "rt_call_clo") ||
                            (
                              al_equal(nm, "rt_tail_guard") ||
                              (
                                al_equal(nm, "rt_tail_guard_ret") ||
                                (
                                  al_equal(nm, "rt_tail_guard_chk") ||
                                  (
                                    al_equal(nm, "rt_x64_wr_slow") ||
                                    (
                                      al_equal(nm, "rt_call_clo_vec") ||
                                      (
                                        al_equal(nm, "rt_catch_barrier") ||
                                        (
                                          al_equal(nm, "rt_bad_ret") ||
                                          (
                                            al_equal(nm, "rt_unwind_return") ||
                                            (
                                              al_equal(nm, "rt_b_xa_try") ||
                                              (
                                                al_equal(nm, "rt_try_catch") ||
                                                (
                                                  al_equal(nm, "rt_m4b_ur_arena_r15") ||
                                                  (
                                                    al_equal(nm, "rt_clone_thread") ||
                                                    (
                                                      al_equal(nm, "rt_sb_longjmp") ||
                                                      (
                                                        al_equal(nm, "rt_jit_invoke_tramp") ||
                                                        (
                                                          al_equal(nm, "rt_sb_catch") ||
                                                          (
                                                            al_equal(nm, "rt_crc32c_hw") ||
                                                            (
                                                              al_equal(nm, "rt_sandbox_worker_main") ||
                                                              (
                                                                al_equal(nm, "rt_w2s_jit_cli_exec") ||
                                                                (
                                                                  al_equal(nm, "rt_w2s_jit_cli_cleanup") ||
                                                                  (
                                                                    al_equal(nm, "rt_b_xa_jit_call") ||
                                                                    (
                                                                      al_equal(nm, "xa_init_program") ||
                                                                      (
                                                                        al_equal(nm, "rt_w2s_unwind_try_jit") ||
                                                                        (
                                                                          al_equal(nm, "rt_thr_pthread_start") ||
                                                                          (
                                                                            al_equal(nm, "rt_sha256_blocks_shani") ||
                                                                            (
                                                                              al_equal(nm, "rt_sha1_blocks_shani") ||
                                                                              (
                                                                                al_equal(nm, "rt_aead_hw_probe") ||
                                                                                (
                                                                                  al_equal(nm, "rt_aead_aes128_ecb_hw") ||
                                                                                  (
                                                                                    al_equal(nm, "rt_aead_aes_ecb_hw") ||
                                                                                    (
                                                                                      al_equal(nm, "rt_aead_aes128_cbcmac_hw") ||
                                                                                      (
                                                                                        al_equal(nm, "rt_aead_aes128_ctr_hw") ||
                                                                                        (
                                                                                          al_equal(nm, "rt_aead_aes128_gcm_hw") ||
                                                                                          (
                                                                                            al_equal(nm, "rt_aead_aes256_gcm_hw") ||
                                                                                            (
                                                                                              al_equal(nm, "rt_adler32_hw") ||
                                                                                              (
                                                                                                al_equal(nm, "rt_aead_aes256_gcm_siv_hw") ||
                                                                                                (
                                                                                                  al_equal(nm, "rt_argon2_fill_block_avx512") ||
                                                                                                  (
                                                                                                    al_equal(nm, "rt_argon2_fill_block_avx2") ||
                                                                                                    (
                                                                                                      al_equal(nm, "rt_cg3_probe") ||
                                                                                                      (
                                                                                                        al_equal(nm, "rt_crc32_ieee_hw") ||
                                                                                                        (
                                                                                                          al_equal(nm, "rt_media_hw_probe") ||
                                                                                                          (
                                                                                                            al_equal(nm, "rt_aead_chacha20_avx2") ||
                                                                                                            (
                                                                                                              al_equal(nm, "rt_aead_chacha20_avx512") ||
                                                                                                              (
                                                                                                                al_equal(nm, "rt_aead_poly1305_x64") ||
                                                                                                                (
                                                                                                                  al_equal(nm, "rt_sha512_hw_probe") ||
                                                                                                                  (
                                                                                                                    al_equal(nm, "rt_sha512_blocks_hw") ||
                                                                                                                    (
                                                                                                                      al_equal(nm, "rt_sha512_blocks_avx512") ||
                                                                                                                      (
                                                                                                                        al_equal(nm, "rt_pqc_hw_probe") ||
                                                                                                                        (
                                                                                                                          al_equal(nm, "rt_keccak1x_hw") ||
                                                                                                                          (
                                                                                                                            al_equal(nm, "rt_keccak1x_avx512") ||
                                                                                                                            (
                                                                                                                              al_equal(nm, "rt_keccak1x_absorb_avx512") ||
                                                                                                                              (
                                                                                                                                al_equal(nm, "rt_keccak4x_hw") ||
                                                                                                                                (
                                                                                                                                  al_equal(nm, "rt_ntt_avx2") ||
                                                                                                                                  (
                                                                                                                                    al_equal(nm, "rt_pqmul_avx2") ||
                                                                                                                                    (
                                                                                                                                      al_equal(nm, "rt_ecc_hw_probe") ||
                                                                                                                                      (
                                                                                                                                        al_equal(nm, "rt_fe25519_mul_hw") ||
                                                                                                                                        (
                                                                                                                                          al_equal(nm, "rt_fe25519_sq_hw") ||
                                                                                                                                          (
                                                                                                                                            al_equal(nm, "rt_p256_mont_mul_hw") ||
                                                                                                                                            (
                                                                                                                                              al_equal(nm, "rt_p256_mont_sq_hw") ||
                                                                                                                                              (
                                                                                                                                                al_equal(nm, "rt_fe25519_add_hw") ||
                                                                                                                                                (
                                                                                                                                                  al_equal(nm, "rt_fe25519_sub_hw") ||
                                                                                                                                                  (
                                                                                                                                                    al_equal(nm, "rt_p256_add_hw") ||
                                                                                                                                                    (
                                                                                                                                                      al_equal(nm, "rt_p256_sub_hw") ||
                                                                                                                                                      (
                                                                                                                                                        al_equal(nm, "rt_p256_dbl_hw") ||
                                                                                                                                                        (
                                                                                                                                                          al_equal(nm, "rt_p256_madd_hw") ||
                                                                                                                                                          (
                                                                                                                                                            al_equal(nm, "rt_fe25519_ed_dbl_hw") ||
                                                                                                                                                            (
                                                                                                                                                              al_equal(nm, "rt_fe25519_ed_add_hw") ||
                                                                                                                                                              (
                                                                                                                                                                al_equal(nm, "rt_ecc_lookup_hw") ||
                                                                                                                                                                (
                                                                                                                                                                  al_equal(nm, "rt_p384_mont_mul_hw") ||
                                                                                                                                                                  (
                                                                                                                                                                    al_equal(nm, "rt_p384_mont_sq_hw") ||
                                                                                                                                                                    (
                                                                                                                                                                      al_equal(nm, "rt_p384_add_hw") ||
                                                                                                                                                                      (
                                                                                                                                                                        al_equal(nm, "rt_p384_sub_hw") ||
                                                                                                                                                                        (
                                                                                                                                                                          al_equal(nm, "rt_p384_lookup_hw") ||
                                                                                                                                                                          (
                                                                                                                                                                            al_equal(nm, "rt_modexp_hw_probe") ||
                                                                                                                                                                            (
                                                                                                                                                                              al_equal(nm, "rt_mont_mul_hw") ||
                                                                                                                                                                              (
                                                                                                                                                                                al_equal(nm, "rt_mont_sqr_hw") ||
                                                                                                                                                                                (
                                                                                                                                                                                  al_equal(nm, "rt_mont_gather_hw") ||
                                                                                                                                                                                  (
                                                                                                                                                                                    al_equal(nm, "rt_mont_rmodn_hw") ||
                                                                                                                                                                                    (
                                                                                                                                                                                      al_equal(nm, "rt_ffi_bmi2_probe") ||
                                                                                                                                                                                      (
                                                                                                                                                                                        al_equal(nm, "rt_ffi_leb128_dec_bmi2") ||
                                                                                                                                                                                        (
                                                                                                                                                                                          al_equal(nm, "rt_ffi_leb128_enc_bmi2") ||
                                                                                                                                                                                          (
                                                                                                                                                                                            al_equal(nm, "rt_bytes_notstr") ||
                                                                                                                                                                                            (
                                                                                                                                                                                              al_equal(nm, "rt_f64_xmm0_to_int") ||
                                                                                                                                                                                              (al_bool((al_len(nm) >= 12n)) && al_equal(al_sub(nm, 0n, 12n), "rt_err_i64_r"))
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

/**
 * Known trusted HW stubs gated by their own CPUID/XGETBV probe (AES-NI/VAES/VPCLMULQDQ/AVX2/AVX-512),
 * allowed to execute non-FMA3/non-F16C AVX2 integer instructions (`'avx2`), never `'fma` or `'f16c`.
 */
// local
function xavFpHwAvx2StubP(nm: string): boolean {
  return (
    al_equal(nm, "rt_aead_aes128_gcm_hw") ||
    (
      al_equal(nm, "rt_aead_aes256_gcm_hw") ||
      (
        al_equal(nm, "rt_aead_aes256_gcm_siv_hw") ||
        (
          al_equal(nm, "rt_aead_chacha20_avx2") ||
          (
            al_equal(nm, "rt_aead_chacha20_avx512") ||
            (
              al_equal(nm, "rt_argon2_fill_block_avx2") ||
              (
                al_equal(nm, "rt_argon2_fill_block_avx512") ||
                (
                  al_equal(nm, "rt_sha512_blocks_avx512") ||
                  (
                    al_equal(nm, "rt_keccak1x_avx512") ||
                    (
                      al_equal(nm, "rt_keccak1x_absorb_avx512") ||
                      (
                        al_equal(nm, "rt_keccak4x_hw") ||
                        (
                          al_equal(nm, "rt_ntt_avx2") ||
                          (
                            al_equal(nm, "rt_pqmul_avx2") ||
                            (al_equal(nm, "rt_adler32_hw") || al_equal(nm, "rt_crc32_ieee_hw"))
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

/** Verifier's copy of `xa-be-x64-peep-rt-sv-p` (`RtSv`): rule (d) requires `P'` to be disjoint from `RtSv`. */
// local
function xavFpRtsvP(nm: string): boolean {
  return (
    al_equal(nm, "rt_str_range_to_sym") ||
    (
      al_equal(nm, "rt_b_string_append") ||
      (
        al_equal(nm, "rt_b_string_length") ||
        (
          al_equal(nm, "rt_b_cons") ||
          (al_equal(nm, "rt_b_vec") || al_equal(nm, "rt_b_number_to_string"))
        )
      )
    )
  );
}

/** Parse `(items ...)` into a sorted vector `#(name kind start end extra sha edges)`, enforcing unique names, tiling, and SHA-256. */
// local
function xavFpParseItems(xs: readonly unknown[], elf: string, vbase: bigint, textEnd: bigint, prevEnd: bigint, seen: ReadonlyMap<unknown, unknown>, acc: readonly unknown[]): readonly unknown[] {
  if ((xs === null)) {
    const codeEndVa = al_wrap((vbase + textEnd));
    if ((acc === null)) {
      return ["rt-air-v1 items list is empty", []];
    } else if ((al_wrap((codeEndVa - prevEnd)) > 15n)) {
      return ["uncovered trailing executable bytes past last item", []];
    } else if ((!(al_truthy(xavFpPadBytesP(elf, al_wrap((prevEnd - vbase)), textEnd))))) {
      return ["non-padding executable bytes after last tiled item", []];
    } else {
      return ["", xavFpListToVec(reverse(acc))];
    }
  } else {
    const it = head(xs);
    const kd = (pairp(it) ? head(it) : null);
    if ((!(pairp(it) && (al_eq(kd, sym("stub")) || al_eq(kd, sym("rt")) || al_eq(kd, sym("user")))))) {
      return ["malformed rt-air-v1 item record", []];
    } else {
      const nm = nth(1n, it);
      const st = nth(3n, it);
      const en = nth(4n, it);
      const ex = (al_eq(kd, sym("stub")) ? nth(2n, it) : (al_eq(kd, sym("rt")) ? nth(5n, it) : nth(2n, it)));
      const sh = (al_eq(kd, sym("stub")) ? nth(5n, it) : (al_eq(kd, sym("rt")) ? nth(6n, it) : nth(5n, it)));
      const ed = ((al_eq(kd, sym("rt")) && (xavListLen(it) >= 8n)) ? nth(7n, it) : ((al_eq(kd, sym("user")) && (xavListLen(it) >= 7n)) ? nth(6n, it) : null));
      if ((!(stringp(nm) && al_truthy(fixnump(st)) && al_truthy(fixnump(en)) && stringp(sh) && (st < en)))) {
        return [("invalid item bounds or hash for " + al_str(nm)), []];
      } else if (seen.has(nm)) {
        return [("duplicate rt-air-v1 item name: " + nm), []];
      } else if (((st < al_wrap((vbase + 192n))) || (en > al_wrap((vbase + textEnd))))) {
        return [("item outside executable code interval [192, text_end): " + nm), []];
      } else if ((st < prevEnd)) {
        return [("overlapping tiled items at " + nm), []];
      } else if ((al_wrap((st - prevEnd)) > 15n)) {
        return [("gap > 15 bytes before tiled item " + nm), []];
      } else if ((!(al_truthy(xavFpPadBytesP(elf, al_wrap((prevEnd - vbase)), al_wrap((st - vbase))))))) {
        return [("non-padding executable bytes in gap before " + nm), []];
      } else if ((al_eq(kd, sym("stub")) && ((!(al_eq(ex, sym("tramp")))) || (!al_truthy(xavFpKnownStubP(nm)))))) {
        return [("unknown or unsupported stub: " + nm), []];
      } else if ((!(al_equal(xavFpSha256Hex(al_sub(elf, al_wrap((st - vbase)), al_wrap((en - vbase)))), sh)))) {
        return [("image bytes do not match recorded MACH-SHA for " + nm), []];
      } else {
        return xavFpParseItems(tail(xs), elf, vbase, textEnd, en, mapPut(seen, nm, true), cons([nm, kd, st, en, ex, sh, ed], acc));
      }
    }
  }
}

/**
 * Inspect immediate operands of one instruction: reject flag-word/detector-interior/gap immediates,
 * and emit `(imm-addr callee pc)` into `cedges` for any immediate falling in `[vbase+192, vbase+text_end)`.
 */
// local
function xavFpCheckImms(imms: readonly unknown[], nm: string, pc: bigint, iv: readonly unknown[], niv: bigint, detSt: bigint, detEn: bigint, vbase: bigint, textEnd: bigint, gFma: bigint, gF16: bigint, gS41: bigint, g512: bigint, cedges: readonly unknown[]): [string, readonly unknown[]] {
  if ((imms === null)) {
    return cons("", cedges);
  } else {
    const v = head(imms);
    if ((al_truthy(xavFpInFlagP(v, gFma)) ||
      al_truthy(xavFpInFlagP(v, gF16)) ||
      ((gS41 > 0n) && al_truthy(xavFpInFlagP(v, gS41))) ||
      ((g512 > 0n) && al_truthy(xavFpInFlagP(v, g512))))) {
      return cons((nm + "@" + al_str(pc) + ": immediate operand lies in guard flag word [G, G+8)"), null);
    } else if (((v >= al_wrap((vbase + 192n))) && (v < al_wrap((vbase + textEnd))))) {
      const tit = xavFpFindItem(iv, 0n, niv, v);
      if ((tit === null)) {
        return cons((nm + "@" + al_str(pc) + ": immediate code address points into alignment gap"), null);
      } else if (((v > detSt) && (v < detEn))) {
        return cons((nm + "@" + al_str(pc) + ": immediate code address targets interior of detector"), null);
      } else {
        return xavFpCheckImms(tail(imms), nm, pc, iv, niv, detSt, detEn, vbase, textEnd, gFma, gF16, gS41, g512, cons([sym("imm-addr"), al_at(tit, 0n), pc], cedges));
      }
    } else {
      return xavFpCheckImms(tail(imms), nm, pc, iv, niv, detSt, detEn, vbase, textEnd, gFma, gF16, gS41, g512, cedges);
    }
  }
}

/**
 * Inspect all decoded instructions of one item: check immediates, exclusive flag writes/lea, RW data-objs,
 * detector offset-0 rule (by canonical address `det-st`), mid-instruction targets, `M(f)` edges, and closure edges.
 * Returns `#(err m-edges closure-edges interior-entries)`.
 */
// local
function xavFpCheckItemInsts(insts: readonly unknown[], o2i: ReadonlyMap<unknown, unknown>, i: bigint, n: bigint, it: readonly unknown[], iv: readonly unknown[], niv: bigint, detSt: bigint, detEn: bigint, sseSt: bigint, vbase: bigint, textEnd: bigint, dv: bigint, rwEnd: bigint, gFma: bigint, gF16: bigint, gS41: bigint, g512: bigint, dranges: readonly unknown[], edges: readonly unknown[], cedges: readonly unknown[], entries: readonly unknown[]): readonly unknown[] {
  if ((i >= n)) {
    return ["", reverse(edges), reverse(cedges), entries];
  } else {
    const ins = al_at(insts, i);
    const pc = al_at(ins, 0n);
    const kd = al_at(ins, 2n);
    const tgt = al_at(ins, 3n);
    const rk = al_at(ins, 5n);
    const ra = al_at(ins, 6n);
    const imms = al_at(ins, 7n);
    const fpx = al_at(ins, 8n);
    const nm = al_at(it, 0n);
    const ist = al_at(it, 2n);
    const ien = al_at(it, 3n);
    const detP = al_bool((ist === detSt));
    const s41DetP = (al_eq(al_at(it, 1n), sym("stub")) && al_equal(nm, "m4b_detect_sse41"));
    const a512DetP = (al_eq(al_at(it, 1n), sym("stub")) && al_equal(nm, "m4b_detect_avx512vl_dq"));
    const ir = xavFpCheckImms(imms, nm, pc, iv, niv, detSt, detEn, vbase, textEnd, gFma, gF16, gS41, g512, cedges);
    if ((!(al_equal(ir[0], "")))) {
      return [ir[0], null, null, null];
    } else if ((al_eq(al_at(it, 1n), sym("stub")) &&
      (!(fpx === null)) &&
      (!((al_eq(fpx, sym("avx2")) || al_eq(fpx, sym("avx512"))) && al_truthy(xavFpHwAvx2StubP(nm)))))) {
      return [("stub " + nm + " contains forbidden FMA/F16C instruction"), null, null, null];
    } else if (((!(rk === null)) &&
      (al_truthy(xavFpOverlapFlagP(ra, 8n, gFma)) || al_truthy(xavFpOverlapFlagP(ra, 8n, gF16))) &&
      (al_eq(rk, sym("lea")) ||
        ((!al_truthy(detP)) && al_eq(rk, sym("write"))) ||
        ((!al_truthy(detP)) &&
          (!(al_eq(rk, sym("load")) || al_eq(rk, sym("cmp0")) || al_eq(rk, sym("test")))))))) {
      return [
        (nm + "@" + al_str(pc) + ": forbidden RIP-relative access to guard flag (" + al_str(rk) + ")"),
        null,
        null,
        null
      ];
    } else if (((!(rk === null)) &&
      (gS41 > 0n) &&
      al_truthy(xavFpOverlapFlagP(ra, 8n, gS41)) &&
      (al_eq(rk, sym("lea")) ||
        ((!al_truthy(s41DetP)) && al_eq(rk, sym("write"))) ||
        ((!al_truthy(s41DetP)) &&
          (!(al_eq(rk, sym("load")) || al_eq(rk, sym("cmp0")) || al_eq(rk, sym("test")))))))) {
      return [
        (nm + "@" + al_str(pc) + ": forbidden RIP-relative access to guard flag (" + al_str(rk) + ")"),
        null,
        null,
        null
      ];
    } else if (((!(rk === null)) &&
      (g512 > 0n) &&
      al_truthy(xavFpOverlapFlagP(ra, 8n, g512)) &&
      (al_eq(rk, sym("lea")) ||
        ((!al_truthy(a512DetP)) && al_eq(rk, sym("write"))) ||
        ((!al_truthy(a512DetP)) &&
          (!(al_eq(rk, sym("load")) || al_eq(rk, sym("cmp0")) || al_eq(rk, sym("test")))))))) {
      return [
        (nm + "@" + al_str(pc) + ": forbidden RIP-relative access to guard flag (" + al_str(rk) + ")"),
        null,
        null,
        null
      ];
    } else if (((!(rk === null)) &&
      (ra >= dv) &&
      (ra < rwEnd) &&
      (!(al_truthy(xavFpInDataObjsP(dranges, ra)))))) {
      return [
        (nm + "@" + al_str(pc) + ": RIP-relative RW reference outside data-objs: " + al_str(ra)),
        null,
        null,
        null
      ];
    } else if (((!(rk === null)) && (ra >= vbase) && (ra < al_wrap((vbase + 192n))))) {
      return [(nm + "@" + al_str(pc) + ": RIP-relative reference into ELF header prefix"), null, null, null];
    } else if (((!(rk === null)) && (ra > detSt) && (ra < detEn))) {
      return [
        (nm + "@" + al_str(pc) + ": RIP-relative reference targets interior of detector"),
        null,
        null,
        null
      ];
    } else if ((al_eq(kd, sym("call")) || al_eq(kd, sym("jmp")) || al_eq(kd, sym("jcc")))) {
      if (((tgt >= vbase) && (tgt < al_wrap((vbase + 192n))))) {
        return [(nm + "@" + al_str(pc) + ": branch/call targets ELF header prefix"), null, null, null];
      } else if (((tgt >= ist) && (tgt < ien))) {
        if ((!o2i.has(tgt))) {
          return [
            (nm + "@" + al_str(pc) + ": intra-item branch/call targets mid-instruction offset " + al_str(tgt)),
            null,
            null,
            null
          ];
        } else if ((al_eq(kd, sym("call")) && (!(tgt === ist)) && (!(al_eq(al_at(it, 1n), sym("stub")))))) {
          return [(nm + "@" + al_str(pc) + ": call targets nonzero interior offset of self"), null, null, null];
        } else if (al_eq(kd, sym("call"))) {
          return xavFpCheckItemInsts(insts, o2i, al_wrap((i + 1n)), n, it, iv, niv, detSt, detEn, sseSt, vbase, textEnd, dv, rwEnd, gFma, gF16, gS41, g512, dranges, cons([sym("call"), nm, pc], edges), ir[1], entries);
        } else {
          return xavFpCheckItemInsts(insts, o2i, al_wrap((i + 1n)), n, it, iv, niv, detSt, detEn, sseSt, vbase, textEnd, dv, rwEnd, gFma, gF16, gS41, g512, dranges, edges, ir[1], entries);
        }
      } else {
        const tit = xavFpFindItem(iv, 0n, niv, tgt);
        if ((tit === null)) {
          return [(nm + "@" + al_str(pc) + ": inter-item branch/call targets gap or outside text"), null, null, null];
        } else if (((!(tgt === al_at(tit, 2n))) &&
          ((al_at(tit, 2n) === detSt) ||
            (!(al_eq(al_at(it, 1n), sym("stub")) && al_eq(al_at(tit, 1n), sym("stub"))))))) {
          return [
            (nm + "@" + al_str(pc) + ": inter-item transfer targets interior offset of " + al_at(tit, 0n)),
            null,
            null,
            null
          ];
        } else {
          const ek = (al_eq(kd, sym("call")) ? sym("call") : (al_eq(kd, sym("jmp")) ? sym("tail") : sym("cjmp")));
          const en1 = ((tgt === al_at(tit, 2n)) ? entries : cons(cons(al_at(tit, 0n), tgt), entries));
          return xavFpCheckItemInsts(insts, o2i, al_wrap((i + 1n)), n, it, iv, niv, detSt, detEn, sseSt, vbase, textEnd, dv, rwEnd, gFma, gF16, gS41, g512, dranges, cons([ek, al_at(tit, 0n), pc], edges), ir[1], en1);
        }
      }
    } else if (((!(rk === null)) && (ra >= al_wrap((vbase + 192n))) && (ra < al_wrap((vbase + textEnd))))) {
      const tit = xavFpFindItem(iv, 0n, niv, ra);
      if ((tit === null)) {
        return [(nm + "@" + al_str(pc) + ": RIP-relative code address targets alignment gap"), null, null, null];
      } else {
        const e1 = cons([sym("addr"), al_at(tit, 0n), pc], edges);
        const en1 = (
          ((ra === al_at(tit, 2n)) ||
            ((ist === sseSt) && ((ra === al_wrap((sseSt + 379n))) || (ra === al_wrap((sseSt + 394n))))))
            ? entries
            : cons(cons(al_at(tit, 0n), ra), entries)
        );
        return xavFpCheckItemInsts(insts, o2i, al_wrap((i + 1n)), n, it, iv, niv, detSt, detEn, sseSt, vbase, textEnd, dv, rwEnd, gFma, gF16, gS41, g512, dranges, e1, ir[1], en1);
      }
    } else {
      return xavFpCheckItemInsts(insts, o2i, al_wrap((i + 1n)), n, it, iv, niv, detSt, detEn, sseSt, vbase, textEnd, dv, rwEnd, gFma, gF16, gS41, g512, dranges, edges, ir[1], entries);
    }
  }
}

/** Intersect two register/slot flag-holding maps (a key stays only if both maps bind it to the same flag id). */
// local
function xavFpMeetMap(a: ReadonlyMap<unknown, unknown>, b: ReadonlyMap<unknown, unknown>, ks: readonly unknown[], acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const va = (a.get(k) ?? null);
    const vb = (b.get(k) ?? null);
    return xavFpMeetMap(a, b, tail(ks), (((!(va === null)) && al_equal(va, vb)) ? mapPut(acc, k, va) : acc));
  }
}

/** Meet two abstract states `#(gmask regs slots cc-flag)` at a CFG merge point. */
// local
function xavFpMeetState(a: readonly unknown[], b: readonly unknown[]): readonly unknown[] {
  const gm = (al_at(a, 0n) & al_at(b, 0n));
  const rm = xavFpMeetMap(al_at(a, 1n), al_at(b, 1n), mapKeys(al_at(a, 1n)), new Map());
  const sm = xavFpMeetMap(al_at(a, 2n), al_at(b, 2n), mapKeys(al_at(a, 2n)), new Map());
  const cc = (al_equal(al_at(a, 3n), al_at(b, 3n)) ? al_at(a, 3n) : 0n);
  return [gm, rm, sm, cc];
}

/** Remove every 8-byte spill slot `[d, d+8)` in `sm` that overlaps byte range `[wdisp, wdisp + wsz)`. */
// local
function xavFpKillOverlapSlots(sm: ReadonlyMap<unknown, unknown>, ks: readonly unknown[], wdisp: bigint, wsz: bigint, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ks === null)) {
    return acc;
  } else {
    const d = head(ks);
    return xavFpKillOverlapSlots(sm, tail(ks), wdisp, wsz, (
      ((d < al_wrap((wdisp + wsz))) && (al_wrap((d + 8n)) > wdisp))
        ? acc
        : mapPut(acc, d, (sm.get(d) ?? null))
    ));
  }
}

/** Retain only strictly caller-frame 8-byte `rbp`-negative spill slots (`disp <= -8`) from `sm`. */
// local
function xavFpKeepNegSlots(sm: ReadonlyMap<unknown, unknown>, ks: readonly unknown[], acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ks === null)) {
    return acc;
  } else {
    const d = head(ks);
    return xavFpKeepNegSlots(sm, tail(ks), ((d <= -8n) ? mapPut(acc, d, (sm.get(d) ?? null)) : acc));
  }
}

/** Build `start-va -> t` map for every verified/pinned/re-encoded item in `iv`. */
// local
function xavFpCallOkMap(iv: readonly unknown[], i: bigint, n: bigint, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    return m;
  } else {
    return xavFpCallOkMap(iv, al_wrap((i + 1n)), n, mapPut(m, al_at(al_at(iv, i), 2n), true));
  }
}

/**
 * Strict allowlist step of abstract state `st = #(gmask regs slots cc-flag)` across one decoded instruction `ins`.
 * Any unrecognized/untracked instruction, `rbp`/`rsp` write, `pop`, `push`, or indirect/unknown call kills ALL spill slots;
 * direct `call rel32` to a verified item in `call-ok-m` wipes registers/`cc` while preserving `rbp`-negative spill slots.
 */
// local
function xavFpStepState(st: readonly unknown[], ins: readonly unknown[], gFma: bigint, gF16: bigint, gS41: bigint, g512: bigint, callOkM: ReadonlyMap<unknown, unknown>): readonly unknown[] {
  const gm = al_at(st, 0n);
  const rm = al_at(st, 1n);
  const sm = al_at(st, 2n);
  const cc = al_at(st, 3n);
  const rop = al_at(ins, 9n);
  if ((!pairp(rop))) {
    return [gm, new Map(), new Map(), 0n];
  } else {
    const tag = head(rop);
    if (al_eq(tag, sym("nop"))) {
      return st;
    } else if (al_eq(tag, sym("load-flag"))) {
      const r = nth(1n, rop);
      const addr = nth(2n, rop);
      const fid = ((addr === gFma) ? 1n : ((addr === gF16) ? 2n : (((gS41 > 0n) && (addr === gS41)) ? 3n : (((g512 > 0n) && (addr === g512)) ? 4n : 0n))));
      const sm1 = (((r === 5n) || (r === 4n)) ? new Map() : sm);
      return [gm, ((fid > 0n) ? mapPut(rm, r, fid) : mapDel(rm, r)), sm1, cc];
    } else if (al_eq(tag, sym("mov-rr"))) {
      const dst = nth(1n, rop);
      const src = nth(2n, rop);
      const v = (rm.get(src) ?? null);
      const sm1 = (((dst === 5n) || (dst === 4n)) ? new Map() : sm);
      return [gm, ((v === null) ? mapDel(rm, dst) : mapPut(rm, dst, v)), sm1, cc];
    } else if (al_eq(tag, sym("spill"))) {
      const disp = nth(1n, rop);
      const src = nth(2n, rop);
      const v = (rm.get(src) ?? null);
      const sm1 = xavFpKillOverlapSlots(sm, mapKeys(sm), disp, 8n, new Map());
      return [gm, rm, ((v === null) ? sm1 : mapPut(sm1, disp, v)), cc];
    } else if (al_eq(tag, sym("reload"))) {
      const dst = nth(1n, rop);
      const disp = nth(2n, rop);
      const v = (sm.get(disp) ?? null);
      const sm1 = (((dst === 5n) || (dst === 4n)) ? new Map() : sm);
      return [gm, ((v === null) ? mapDel(rm, dst) : mapPut(rm, dst, v)), sm1, cc];
    } else if ((al_eq(tag, sym("test-r")) || al_eq(tag, sym("cmp-r0")))) {
      return [gm, rm, sm, al_map_get_or(rm, nth(1n, rop), 0n)];
    } else if (al_eq(tag, sym("cmp-m0"))) {
      return [
        gm,
        rm,
        sm,
        ((nth(1n, rop) === gFma) ? 1n : ((nth(1n, rop) === gF16) ? 2n : (((gS41 > 0n) && (nth(1n, rop) === gS41)) ? 3n : (((g512 > 0n) && (nth(1n, rop) === g512)) ? 4n : 0n))))
      ];
    } else if (al_eq(tag, sym("kill-r"))) {
      const r = nth(1n, rop);
      const keepF = nth(2n, rop);
      const sm1 = (((r === 5n) || (r === 4n)) ? new Map() : sm);
      return [gm, mapDel(rm, r), sm1, (al_truthy(keepF) ? cc : 0n)];
    } else if ((al_eq(tag, sym("lea-rip")) || al_eq(tag, sym("lea-reg")))) {
      const r = nth(1n, rop);
      const sm1 = (((r === 5n) || (r === 4n)) ? new Map() : sm);
      return [gm, mapDel(rm, r), sm1, cc];
    } else if (al_eq(tag, sym("kill-slot"))) {
      const sm1 = xavFpKillOverlapSlots(sm, mapKeys(sm), nth(1n, rop), nth(2n, rop), new Map());
      return [gm, rm, sm1, (al_truthy(nth(3n, rop)) ? cc : 0n)];
    } else if (al_eq(tag, sym("pop-r"))) {
      return [gm, mapDel(rm, nth(1n, rop)), new Map(), cc];
    } else if ((al_eq(tag, sym("push-r")) || al_eq(tag, sym("push-imm")) || al_eq(tag, sym("stk-store")))) {
      return [gm, rm, new Map(), cc];
    } else if (al_eq(tag, sym("kill-mem"))) {
      return [gm, rm, new Map(), (al_truthy(nth(1n, rop)) ? cc : 0n)];
    } else if (al_eq(tag, sym("kill-flags"))) {
      return [gm, rm, sm, 0n];
    } else if (al_eq(tag, sym("direct-call"))) {
      if (callOkM.has(nth(1n, rop))) {
        return [gm, new Map(), xavFpKeepNegSlots(sm, mapKeys(sm), new Map()), 0n];
      } else {
        return [gm, new Map(), new Map(), 0n];
      }
    } else {
      return [gm, new Map(), new Map(), 0n];
    }
  }
}

/** Propagate state `st` to successor instruction index `dst` in `states`; return `(states1 . wl1)`. */
// local
function xavFpPropEdge(dst: bigint, st: readonly unknown[], states: readonly unknown[], wl: readonly unknown[]): [readonly unknown[], readonly unknown[]] {
  if (((dst < 0n) || (dst >= al_len(states)))) {
    return cons(states, wl);
  } else {
    const cur = al_at(states, dst);
    if ((cur === null)) {
      return cons(vecSet(states, dst, st), cons(dst, wl));
    } else {
      const joined = xavFpMeetState(cur, st);
      if (al_equal(joined, cur)) {
        return cons(states, wl);
      } else {
        return cons(vecSet(states, dst, joined), cons(dst, wl));
      }
    }
  }
}

/** Fixed-point forward must-analysis over one item's decoded instructions, computing guarded flag masks per PC. */
// local
function xavFpGuardWl(wl: readonly unknown[], insts: readonly unknown[], n: bigint, o2i: ReadonlyMap<unknown, unknown>, states: readonly unknown[], gFma: bigint, gF16: bigint, gS41: bigint, g512: bigint, callOkM: ReadonlyMap<unknown, unknown>): readonly unknown[] {
  if ((wl === null)) {
    return states;
  } else {
    const i = head(wl);
    const rem = tail(wl);
    const st = al_at(states, i);
    const ins = al_at(insts, i);
    const kd = al_at(ins, 2n);
    const tgt = al_at(ins, 3n);
    const cc = al_at(ins, 4n);
    const st1 = xavFpStepState(st, ins, gFma, gF16, gS41, g512, callOkM);
    const fall = (
      (al_eq(kd, sym("jmp")) ||
        al_eq(kd, sym("ret")) ||
        al_eq(kd, sym("trap")) ||
        al_eq(kd, sym("ijmp")))
        ? -1n
        : al_wrap((i + 1n))
    );
    const ti = ((al_eq(kd, sym("jmp")) || al_eq(kd, sym("jcc"))) ? al_map_get_or(o2i, tgt, -1n) : -1n);
    const ccF = al_at(st, 3n);
    const gbit = ((ccF === 4n) ? 9n : ((ccF > 0n) ? al_wrap((1n << (al_wrap((ccF - 1n)) & 63n))) : 0n));
    const stT = (
      (al_eq(kd, sym("jcc")) && (cc === 5n) && (gbit > 0n))
        ? [(al_at(st1, 0n) | gbit), al_at(st1, 1n), al_at(st1, 2n), 0n]
        : st1
    );
    const stF = (
      (al_eq(kd, sym("jcc")) && (cc === 4n) && (gbit > 0n))
        ? [(al_at(st1, 0n) | gbit), al_at(st1, 1n), al_at(st1, 2n), 0n]
        : st1
    );
    const r1 = ((fall >= 0n) ? xavFpPropEdge(fall, stF, states, rem) : cons(states, rem));
    const r2 = ((ti >= 0n) ? xavFpPropEdge(ti, stT, r1[0], r1[1]) : r1);
    return xavFpGuardWl(r2[1], insts, n, o2i, r2[0], gFma, gF16, gS41, g512, callOkM);
  }
}

/** Seed guard dataflow from every interior entry PC of this item, rejecting any mid-instruction entry PC. */
// local
function xavFpSeedEntries(nm: string, pcs: readonly unknown[], o2i: ReadonlyMap<unknown, unknown>, states: readonly unknown[], wl: readonly unknown[]): readonly unknown[] {
  if ((pcs === null)) {
    return ["", states, wl];
  } else {
    const idx = al_map_get_or(o2i, head(pcs), -1n);
    if ((idx < 0n)) {
      return [
        (nm + ": entry/reference PC " + al_str(head(pcs)) + " is not a decoded instruction boundary"),
        states,
        wl
      ];
    } else {
      const r = xavFpPropEdge(idx, [0n, new Map(), new Map(), 0n], states, wl);
      return xavFpSeedEntries(nm, tail(pcs), o2i, r[0], r[1]);
    }
  }
}

/** Scan one item's decoded instructions with computed guard states: unreachable code is UNGUARDED (`gm = 0`). */
// local
function xavFpCheckItemFpx(insts: readonly unknown[], states: readonly unknown[], i: bigint, n: bigint, nm: string, uFma: boolean, hwStub: boolean): readonly unknown[] {
  if ((i >= n)) {
    return ["", uFma];
  } else {
    const ins = al_at(insts, i);
    const fpx = al_at(ins, 8n);
    const st = al_at(states, i);
    const gm = ((st === null) ? 0n : al_at(st, 0n));
    if ((al_eq(fpx, sym("f16c")) && ((gm & 2n) === 0n))) {
      return [(nm + "@" + al_str(al_at(ins, 0n)) + ": unguarded F16C instruction (never excused by fpre)"), null];
    } else if ((al_eq(fpx, sym("sse41")) && ((gm & 4n) === 0n))) {
      return [
        (nm + "@" + al_str(al_at(ins, 0n)) + ": unguarded SSE4.1 roundsd instruction (never excused by fpre)"),
        null
      ];
    } else if ((al_eq(fpx, sym("avx512")) && (!al_truthy(hwStub)) && ((gm & 8n) === 0n))) {
      return [
        (nm + "@" + al_str(al_at(ins, 0n)) + ": unguarded AVX-512 EVEX instruction (never excused by fpre)"),
        null
      ];
    } else if (((al_eq(fpx, sym("fma")) || al_eq(fpx, sym("avx2"))) && ((gm & 1n) === 0n))) {
      return xavFpCheckItemFpx(insts, states, al_wrap((i + 1n)), n, nm, true, hwStub);
    } else {
      return xavFpCheckItemFpx(insts, states, al_wrap((i + 1n)), n, nm, uFma, hwStub);
    }
  }
}

/** Check whether an item has any unguarded edge into `pprime` (unreachable PCs are treated as UNGUARDED `gm = 0`). */
// local
function xavFpHasUnguardedToPp(edges: readonly unknown[], o2i: ReadonlyMap<unknown, unknown>, states: readonly unknown[], pp: ReadonlyMap<unknown, unknown>): boolean {
  if ((edges === null)) {
    return null;
  } else {
    const e = head(edges);
    const callee = nth(1n, e);
    const pc = nth(2n, e);
    const idx = al_map_get_or(o2i, pc, -1n);
    const st = ((idx >= 0n) ? al_at(states, idx) : null);
    const gm = ((st === null) ? 0n : al_at(st, 0n));
    if ((pp.has(callee) && ((gm & 1n) === 0n))) {
      return true;
    } else {
      return xavFpHasUnguardedToPp(tail(edges), o2i, states, pp);
    }
  }
}

/** True when item `i` has a reachable non-terminator last instruction and a fall-through gap into `P'` member `i + 1` with `gm & 1 == 0`. */
// local
function xavFpUnguardedFallToPp(i: bigint, n: bigint, iv: readonly unknown[], instsV: readonly unknown[], statesV: readonly unknown[], elf: string, vbase: bigint, pp: ReadonlyMap<unknown, unknown>): boolean {
  if ((al_wrap((i + 1n)) >= n)) {
    return null;
  } else {
    const it = al_at(iv, i);
    const nxt = al_at(iv, al_wrap((i + 1n)));
    if (((!(pp.has(al_at(nxt, 0n)))) ||
      (!(al_truthy(xavFpPadFallsThroughP(elf, al_wrap((al_at(it, 3n) - vbase)), al_wrap((al_at(nxt, 2n) - vbase)))))))) {
      return null;
    } else {
      const insV = al_at(instsV, i);
      const ni = al_len(insV);
      if ((ni === 0n)) {
        return true;
      } else {
        const lastI = al_wrap((ni - 1n));
        const lkd = al_at(al_at(insV, lastI), 2n);
        const lst = al_at(al_at(statesV, i), lastI);
        return (
          al_bool((!(lst === null))) &&
          (
            al_bool((!(al_eq(lkd, sym("jmp")) ||
              al_eq(lkd, sym("ret")) ||
              al_eq(lkd, sym("trap")) ||
              al_eq(lkd, sym("ijmp"))))) &&
            al_bool(((al_at(lst, 0n) & 1n) === 0n))
          )
        );
      }
    }
  }
}

/** Iterate `P'` least fixpoint over all items (including `M(f)`, `imm-addr`, and reachable fall-through edges). */
// local
function xavFpClosePprime(iv: readonly unknown[], instsV: readonly unknown[], edgesV: readonly unknown[], cedgesV: readonly unknown[], o2iV: readonly unknown[], statesV: readonly unknown[], elf: string, vbase: bigint, pp: ReadonlyMap<unknown, unknown>, i: bigint, n: bigint, changed: boolean): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    if (al_truthy(changed)) {
      return xavFpClosePprime(iv, instsV, edgesV, cedgesV, o2iV, statesV, elf, vbase, pp, 0n, n, null);
    } else {
      return pp;
    }
  } else {
    const nm = al_at(al_at(iv, i), 0n);
    if (((!pp.has(nm)) &&
      (al_truthy(xavFpHasUnguardedToPp(al_at(edgesV, i), al_at(o2iV, i), al_at(statesV, i), pp)) ||
        al_truthy(xavFpHasUnguardedToPp(al_at(cedgesV, i), al_at(o2iV, i), al_at(statesV, i), pp)) ||
        al_truthy(xavFpUnguardedFallToPp(i, n, iv, instsV, statesV, elf, vbase, pp))))) {
      return xavFpClosePprime(iv, instsV, edgesV, cedgesV, o2iV, statesV, elf, vbase, mapPut(pp, nm, true), al_wrap((i + 1n)), n, true);
    } else {
      return xavFpClosePprime(iv, instsV, edgesV, cedgesV, o2iV, statesV, elf, vbase, pp, al_wrap((i + 1n)), n, changed);
    }
  }
}

/** Build set map `"kind:callee" -> t` from recorded `(kind callee)` edge list. */
// local
function xavFpEdgeSetFromRec(xs: readonly unknown[], m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((xs === null)) {
    return m;
  } else {
    const e = head(xs);
    return xavFpEdgeSetFromRec(tail(xs), (
      (pairp(e) && (xavListLen(e) >= 2n))
        ? mapPut(m, (al_str(nth(0n, e)) + ":" + al_str(nth(1n, e))), true)
        : m
    ));
  }
}

/** Build set map `"kind:callee" -> t` from decoded `(kind callee pc)` edge list. */
// local
function xavFpEdgeSetFromM(xs: readonly unknown[], m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((xs === null)) {
    return m;
  } else {
    const e = head(xs);
    return xavFpEdgeSetFromM(tail(xs), mapPut(m, (al_str(nth(0n, e)) + ":" + al_str(nth(1n, e))), true));
  }
}

/** Check T3 (`recorded edges == M(f)` verbatim): REQUIRED on every `rt` and `user` item (never skipped). */
// local
function xavFpCheckT3(nm: string, kd: unknown, recEdges: unknown, mEdges: readonly unknown[]): string {
  if (al_eq(kd, sym("stub"))) {
    return "";
  } else if ((!(pairp(recEdges) && al_eq(head(recEdges), sym("edges"))))) {
    return (nm + ": T3 failure: missing required (edges ...) clause");
  } else {
    const recM = xavFpEdgeSetFromRec(tail(recEdges), new Map());
    const mM = xavFpEdgeSetFromM(mEdges, new Map());
    if (al_equal(recM, mM)) {
      return "";
    } else {
      return (nm + ": T3 failure: recorded edges differ from decoded machine edges M(f)");
    }
  }
}

/** Insert all string keys in `xs` into `m`. */
// local
function xavFpPutList(xs: readonly unknown[], m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((xs === null)) {
    return m;
  } else {
    return xavFpPutList(tail(xs), mapPut(m, head(xs), true));
  }
}

/** Add backend-synthesized callees for a specific AIR-L opcode symbol `op` into `m`. */
// local
function xavFpOpSynTargets(op: string, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((al_equal(op, "l.sdiv") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.urem"))) {
    return mapPut(m, "rt_div_zero", true);
  } else if ((al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill"))) {
    return mapPut(m, "rt_alloc", true);
  } else if (al_equal(op, "h.clo.new")) {
    return mapPut(m, "rt_alloc_clo", true);
  } else if ((al_equal(op, "call.clo") || al_equal(op, "tailcall.clo") || al_equal(op, "h.mv.call"))) {
    return mapPut(m, "rt_call_clo", true);
  } else if (al_equal(op, "h.arena.enter")) {
    return mapPut(m, "rt_arena_enter", true);
  } else if (al_equal(op, "h.arena.exit")) {
    return mapPut(mapPut(m, "rt_arena_exit", true), "rt_arena_exit_mv", true);
  } else if (al_equal(op, "h.catch.enter")) {
    return mapPut(m, "rt_err_catch_depth", true);
  } else if (al_equal(op, "h.catch-ret")) {
    return mapPut(mapPut(m, "rt_unwind_return", true), "rt_arena_unwind_to", true);
  } else if (al_equal(op, "l.fma")) {
    return mapPut(mapPut(m, "rt_fma_soft_f64", true), "rt_fma_soft_f32", true);
  } else if (al_equal(op, "l.fmsub")) {
    return mapPut(mapPut(m, "rt_fmsub_soft_f64", true), "rt_fmsub_soft_f32", true);
  } else if (al_equal(op, "v.fma")) {
    return mapPut(mapPut(mapPut(mapPut(m, "rt_fma_soft_v2f64", true), "rt_fma_soft_v4f32", true), "rt_fma_soft_f64", true), "rt_fma_soft_f32", true);
  } else if (al_equal(op, "l.f16.widen")) {
    return mapPut(m, "rt_f16_to_f32", true);
  } else if (al_equal(op, "l.f16.narrow")) {
    return mapPut(m, "rt_f32_to_f16", true);
  } else if (al_equal(op, "v.f16.widen")) {
    return mapPut(m, "rt_f16_widen_v", true);
  } else if (al_equal(op, "v.f16.narrow")) {
    return mapPut(m, "rt_f16_narrow_v", true);
  } else if (al_equal(op, "l.ffloor")) {
    return mapPut(m, "rt_soft_f64_floor", true);
  } else if (al_equal(op, "l.fceil")) {
    return mapPut(m, "rt_soft_f64_ceil", true);
  } else if (al_equal(op, "l.ftrunc")) {
    return mapPut(m, "rt_soft_f64_trunc", true);
  } else {
    return m;
  }
}

/** Walk an AIR-L S-expression collecting referenced runtime/user callee symbols and op-synthesized callees into `m`. */
// local
function xavFpScanSexpSyms(x: unknown, ulbl: ReadonlyMap<unknown, unknown>, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if (pairp(x)) {
    const hd = head(x);
    if (((al_eq(hd, sym("sym")) || al_eq(hd, sym("fn")) || al_eq(hd, sym("label"))) && pairp(tail(x)))) {
      const s = al_str(head(tail(x)));
      const ul = (ulbl.get(s) ?? null);
      const m1 = mapPut((stringp(ul) ? mapPut(m, ul, true) : m), s, true);
      if (al_equal(s, "rt_w1d_vec_writable")) {
        return mapPut(m1, "rt_x64_wr_slow", true);
      } else {
        return m1;
      }
    } else if (symbolp(hd)) {
      return xavFpScanSexpSyms(tail(x), ulbl, xavFpOpSynTargets(al_str(hd), m));
    } else {
      return xavFpScanSexpSyms(tail(x), ulbl, xavFpScanSexpSyms(hd, ulbl, m));
    }
  } else if (symbolp(x)) {
    const s = al_str(x);
    const ul = (ulbl.get(s) ?? null);
    if (stringp(ul)) {
      return mapPut(m, ul, true);
    } else {
      return m;
    }
  } else {
    return m;
  }
}

/** Collect exact allowed machine callees `Targets(A(f))` for a user AIR-L function. */
// local
function xavFpAirFnTargets(airFn: unknown, userLblM: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  const base = [
    "rt_sb_stack_err",
    "rt_sandbox_fuel_err",
    "rt_err_type",
    "rt_err_pair",
    "rt_err_not_num",
    "rt_err_not_f64",
    "rt_err_arity",
    "rt_err_i64raw_ovf",
    "rt_gc_oom",
    "rt_err_i64_val",
    "rt_b_error",
    "rt_prim_oob",
    "rt_prim_oob_val",
    "rt_err_user",
    "rt_sb_cap_err",
    "rt_err_expects",
    "rt_tail_guard",
    "rt_tail_guard_chk",
    "rt_rem_slot"
  ];
  const m0 = xavFpPutList(base, new Map());
  return xavFpScanSexpSyms(airFn, userLblM, m0);
}

/** Collect explicit non-inlined AIR-L direct call targets of `air-fn` (excluding self-tail and inlined predicates) for T2. */
// local
function xavFpAirExplicitTargets(x: unknown, selfLbl: string, ulbl: ReadonlyMap<unknown, unknown>, iset: ReadonlyMap<unknown, unknown>, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((!pairp(x))) {
    return m;
  } else {
    const hd = head(x);
    if (((al_eq(hd, sym("call")) ||
        al_eq(hd, sym("call.u")) ||
        al_eq(hd, sym("call.rt")) ||
        al_eq(hd, sym("tailcall")) ||
        al_eq(hd, sym("tailcall.rt"))) &&
      pairp(tail(x)) &&
      pairp(head(tail(x))))) {
      const ref = head(tail(x));
      const raw = ((pairp(ref) && pairp(tail(ref))) ? al_str(head(tail(ref))) : "");
      const lbl = al_map_get_or(ulbl, raw, raw);
      const inlP = (
        al_equal(lbl, "rt_w1d_in_nursery") ||
        (al_equal(lbl, "rt_w1d_vec_writable") || al_equal(lbl, "rt_w1d_hash_seed"))
      );
      const selfTailP = ((al_eq(hd, sym("tailcall")) || al_eq(hd, sym("tailcall.rt"))) && al_equal(lbl, selfLbl));
      return xavFpAirExplicitTargets(tail(x), selfLbl, ulbl, iset, (((!al_truthy(inlP)) && (!al_truthy(selfTailP)) && iset.has(lbl)) ? mapPut(m, lbl, true) : m));
    } else {
      return xavFpAirExplicitTargets(tail(x), selfLbl, ulbl, iset, xavFpAirExplicitTargets(hd, selfLbl, ulbl, iset, m));
    }
  }
}

/** Build set map `callee -> t` from decoded `(kind callee pc)` edge list. */
// local
function xavFpCalleeSet(edges: readonly unknown[], m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((edges === null)) {
    return m;
  } else {
    return xavFpCalleeSet(tail(edges), mapPut(m, nth(1n, head(edges)), true));
  }
}

/** Check T1 (`Targets(M(f)) subset of Targets(A(f))`) for one user item. */
// local
function xavFpCheckT1Edges(nm: string, edges: readonly unknown[], allowed: ReadonlyMap<unknown, unknown>): string {
  if ((edges === null)) {
    return "";
  } else {
    const callee = nth(1n, head(edges));
    if (allowed.has(callee)) {
      return xavFpCheckT1Edges(nm, tail(edges), allowed);
    } else {
      return (nm + ": T1 failure: undocumented machine callee " + callee + " not in Targets(A(f))");
    }
  }
}

/** Check T2 (`ExplicitTargets(A(f)) subset of Targets(M(f))`) for one user item. */
// local
function xavFpCheckT2Targets(nm: string, ks: readonly unknown[], mSet: ReadonlyMap<unknown, unknown>): string {
  if ((ks === null)) {
    return "";
  } else if (mSet.has(head(ks))) {
    return xavFpCheckT2Targets(nm, tail(ks), mSet);
  } else {
    return (nm + ": T2 failure: AIR-L callee " + head(ks) + " vanished from machine edges M(f)");
  }
}

/** True when any `(addr ...)` or `(imm-addr ...)` edge in `edges` targets a member of `P'`. */
// local
function xavFpHasAddrToPp(edges: readonly unknown[], pp: ReadonlyMap<unknown, unknown>): boolean {
  if ((edges === null)) {
    return null;
  } else if (((al_eq(nth(0n, head(edges)), sym("addr")) || al_eq(nth(0n, head(edges)), sym("imm-addr"))) &&
    pp.has(nth(1n, head(edges))))) {
    return true;
  } else {
    return xavFpHasAddrToPp(tail(edges), pp);
  }
}

/** Rule (b): reject any data word in `S` whose target item lies in `P'`. */
// local
function xavFpCheckSNotPp(scanS: readonly unknown[], pp: ReadonlyMap<unknown, unknown>): string {
  if ((scanS === null)) {
    return "";
  } else {
    const tgt = nth(1n, head(scanS));
    if (pp.has(tgt)) {
      return ("rule (b) violation: data word targets item in P': " + tgt);
    } else {
      return xavFpCheckSNotPp(tail(scanS), pp);
    }
  }
}

/** Check rules (a), (b), (c), (d) over `P'` using authoritative `fpre-m` (never dump's `ex` boolean). */
// local
function xavFpCheckRules(iv: readonly unknown[], edgesV: readonly unknown[], cedgesV: readonly unknown[], pp: ReadonlyMap<unknown, unknown>, scanS: readonly unknown[], rootsM: ReadonlyMap<unknown, unknown>, fpreM: ReadonlyMap<unknown, unknown>, i: bigint, n: bigint): string {
  if ((i >= n)) {
    return xavFpCheckSNotPp(scanS, pp);
  } else {
    const it = al_at(iv, i);
    const nm = al_at(it, 0n);
    const kd = al_at(it, 1n);
    const inPp = al_bool(pp.has(nm));
    if ((al_truthy(inPp) && (al_eq(kd, sym("stub")) || al_eq(kd, sym("user")) || rootsM.has(nm)))) {
      return ("rule (a) violation: root/user/stub item in P': " + nm);
    } else if ((al_truthy(inPp) && (!(al_eq(kd, sym("rt")) && fpreM.has(nm))))) {
      return ("rule (c) violation: item in P' lacks authoritative (fpre avx2-fma): " + nm);
    } else if ((al_truthy(inPp) && al_truthy(xavFpRtsvP(nm)))) {
      return ("rule (d) violation: P' contains RtSv helper: " + nm);
    } else if ((al_truthy(xavFpHasAddrToPp(al_at(edgesV, i), pp)) ||
      al_truthy(xavFpHasAddrToPp(al_at(cedgesV, i), pp)))) {
      return ("rule (b) violation: addr/imm-addr edge from " + nm + " targets item in P'");
    } else {
      return xavFpCheckRules(iv, edgesV, cedgesV, pp, scanS, rootsM, fpreM, al_wrap((i + 1n)), n);
    }
  }
}

/** Find a named clause `(key ...)` inside an `(rt-air-v1 ...)` body, or nil. */
// local
function xavFpClause(xs: readonly unknown[], key: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((pairp(head(xs)) && al_eq(head(head(xs)), key))) {
    return tail(head(xs));
  } else {
    return xavFpClause(tail(xs), key);
  }
}

/** Build `air-fn-name -> air-fn-sexp` map. */
// local
function xavFpIndexAirFns(forms: readonly unknown[], m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((forms === null)) {
    return m;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("func")) && pairp(tail(f)))) {
      return xavFpIndexAirFns(tail(forms), mapPut(m, al_str(head(tail(f))), f));
    } else {
      return xavFpIndexAirFns(tail(forms), m);
    }
  }
}

/** Build `air-name -> label` map from all `user` items in `iv`. */
// local
function xavFpUserLblMap(iv: readonly unknown[], i: bigint, n: bigint, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    return m;
  } else {
    const it = al_at(iv, i);
    return xavFpUserLblMap(iv, al_wrap((i + 1n)), n, (al_eq(al_at(it, 1n), sym("user")) ? mapPut(m, al_at(it, 4n), al_at(it, 0n)) : m));
  }
}

/** Build item name set map from `iv`. */
// local
function xavFpItemNameSet(iv: readonly unknown[], i: bigint, n: bigint, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    return m;
  } else {
    return xavFpItemNameSet(iv, al_wrap((i + 1n)), n, mapPut(m, al_at(al_at(iv, i), 0n), true));
  }
}

/** Record interior entry PCs `(item-name . pc)` into `ent-m`. */
// local
function xavFpAddEntries(xs: readonly unknown[], m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((xs === null)) {
    return m;
  } else {
    const e = head(xs);
    const nm = head(e);
    const pc = tail(e);
    return xavFpAddEntries(tail(xs), mapPut(m, nm, cons(pc, al_map_get_or(m, nm, null))));
  }
}

/** True when any immediate in `imms` lies in executable code `[vbase + 192, vbase + text-end)`. */
// local
function xavFpImmsHaveCodeP(imms: readonly unknown[], vbase: bigint, textEnd: bigint): boolean {
  if ((imms === null)) {
    return null;
  } else if (((head(imms) >= al_wrap((vbase + 192n))) && (head(imms) < al_wrap((vbase + textEnd))))) {
    return true;
  } else {
    return xavFpImmsHaveCodeP(tail(imms), vbase, textEnd);
  }
}

/** Merge (union) code-pointer register set `m1` into `m0`, returning `(changed . union-map)`. */
// local
function xavFpCptrUnion(ks: readonly unknown[], m0: ReadonlyMap<unknown, unknown>, changed: boolean): [boolean, ReadonlyMap<unknown, unknown>] {
  if ((ks === null)) {
    return cons(changed, m0);
  } else {
    const k = head(ks);
    if (m0.has(k)) {
      return xavFpCptrUnion(tail(ks), m0, changed);
    } else {
      return xavFpCptrUnion(tail(ks), mapPut(m0, k, true), true);
    }
  }
}

/** Propagate code-pointer register set `cm` to successor instruction index `dst`. */
// local
function xavFpCptrProp(dst: bigint, cm: ReadonlyMap<unknown, unknown>, csts: readonly unknown[], wl: readonly unknown[]): [readonly unknown[], readonly unknown[]] {
  if (((dst < 0n) || (dst >= al_len(csts)))) {
    return cons(csts, wl);
  } else {
    const cur = al_at(csts, dst);
    if ((cur === null)) {
      return cons(vecSet(csts, dst, cm), cons(dst, wl));
    } else {
      const u = xavFpCptrUnion(mapKeys(cm), cur, null);
      if (al_truthy(u[0])) {
        return cons(vecSet(csts, dst, u[1]), cons(dst, wl));
      } else {
        return cons(csts, wl);
      }
    }
  }
}

/** Trusted template-pinned `rt` items that legitimately invoke a vDSO or closure/worker function pointer via `call r/m`. */
// local
function xavFpRtIcallOkP(nm: string): boolean {
  return (
    al_equal(nm, "rt_b_sys_time_ns") ||
    (
      al_equal(nm, "rt_b_sys_wall_seconds") ||
      (
        al_equal(nm, "rt_pal_vdso_gettime_raw") ||
        (
          al_equal(nm, "rt_w2p_pmap_chunk_entry") ||
          (
            al_equal(nm, "rt_w2p_apply1_entry") ||
            (
              al_equal(nm, "rt_w2p_pfold_chunk_entry") ||
              (
                al_equal(nm, "rt_w2p_par_let_entry") ||
                (
                  al_equal(nm, "rt_w2p_actor_entry") ||
                  (
                    al_equal(nm, "rt_w2p_spawn_entry") ||
                    (
                      al_equal(nm, "rt_w2p_task_entry") ||
                      (al_equal(nm, "rt_b_funcall") || al_equal(nm, "rt_b_apply"))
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

/** Keep only negative memory/stack-slot taint keys (`< 0`) from `cm` across `kill-all`. */
// local
function xavFpCptrKeepMem(ks: readonly unknown[], cm: ReadonlyMap<unknown, unknown>, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xavFpCptrKeepMem(tail(ks), cm, ((k < 0n) ? mapPut(acc, k, true) : acc));
  }
}

/**
 * Step code-pointer register map `cm` across instruction `ins`, returning `(err . next-cm)`.
 * Rejects indirect calls (`ff /2`), forbidden indirect jumps (`ff /4`), stack-laundered code pointers, and arithmetic on any code-pointer register.
 */
// local
function xavFpCptrStep(nm: string, kdItem: unknown, ins: readonly unknown[], cm: ReadonlyMap<unknown, unknown>, vbase: bigint, textEnd: bigint): [string, ReadonlyMap<unknown, unknown>] {
  const pc = al_at(ins, 0n);
  const kd = al_at(ins, 2n);
  const rk = al_at(ins, 5n);
  const ra = al_at(ins, 6n);
  const imms = al_at(ins, 7n);
  const rop = al_at(ins, 9n);
  const tag = (pairp(rop) ? head(rop) : null);
  const codeLo = al_wrap((vbase + 192n));
  const codeHi = al_wrap((vbase + textEnd));
  if ((al_eq(kd, sym("icall")) &&
    (!(al_eq(kdItem, sym("user")))) &&
    (!(al_eq(kdItem, sym("rt")) && al_truthy(xavFpRtIcallOkP(nm)))))) {
    return cons((nm + "@" + al_str(pc) + ": forbidden indirect call (ff /2) in non-trampoline item"), cm);
  } else if ((al_eq(kd, sym("ijmp")) && (!(al_eq(kdItem, sym("user")))))) {
    return cons((nm + "@" + al_str(pc) + ": forbidden indirect jump (ff /4) in non-user item"), cm);
  } else if ((al_eq(kd, sym("ret")) && cm.has(-2n))) {
    return cons((nm + "@" + al_str(pc) + ": code-pointer stack store before ret"), cm);
  } else if ((al_eq(tag, sym("push-r")) && cm.has(nth(1n, rop)))) {
    return cons((nm + "@" + al_str(pc) + ": code-pointer pushed to stack from r" + al_str(nth(1n, rop))), cm);
  } else if ((al_eq(tag, sym("push-imm")) && al_truthy(xavFpImmsHaveCodeP(imms, vbase, textEnd)))) {
    return cons((nm + "@" + al_str(pc) + ": code-pointer immediate pushed to stack"), cm);
  } else if ((al_eq(tag, sym("lea-rip")) && al_eq(rk, sym("lea")) && (ra >= codeLo) && (ra < codeHi))) {
    return cons("", mapPut(cm, nth(1n, rop), true));
  } else if (al_eq(tag, sym("lea-rip"))) {
    return cons("", mapDel(cm, nth(1n, rop)));
  } else if (al_eq(tag, sym("lea-reg"))) {
    if (cm.has(nth(2n, rop))) {
      return cons((nm + "@" + al_str(pc) + ": code-pointer arithmetic via lea on r" + al_str(nth(2n, rop))), cm);
    } else {
      return cons("", mapDel(cm, nth(1n, rop)));
    }
  } else if (al_eq(tag, sym("mov-rr"))) {
    const dst = nth(1n, rop);
    const src = nth(2n, rop);
    return cons("", (cm.has(src) ? mapPut(cm, dst, true) : mapDel(cm, dst)));
  } else if (al_eq(tag, sym("spill"))) {
    const d = nth(1n, rop);
    const s = nth(2n, rop);
    if ((d >= 0n)) {
      return cons("", (cm.has(s) ? mapPut(cm, -2n, true) : cm));
    } else {
      const k = al_wrap((-1000n - d));
      return cons("", (cm.has(s) ? mapPut(cm, k, true) : mapDel(cm, k)));
    }
  } else if (al_eq(tag, sym("stk-store"))) {
    return cons("", (cm.has(nth(1n, rop)) ? mapPut(cm, -2n, true) : cm));
  } else if (al_eq(tag, sym("reload"))) {
    const r = nth(1n, rop);
    const k = al_wrap((-1000n - nth(2n, rop)));
    return cons("", ((cm.has(k) || cm.has(-2n)) ? mapPut(cm, r, true) : mapDel(cm, r)));
  } else if (al_eq(tag, sym("pop-r"))) {
    const r = nth(1n, rop);
    return cons("", (cm.has(-2n) ? mapPut(cm, r, true) : mapDel(cm, r)));
  } else if (al_eq(tag, sym("kill-r"))) {
    const r = nth(1n, rop);
    const keepF = nth(2n, rop);
    if (((!al_truthy(keepF)) && cm.has(r))) {
      return cons((nm + "@" + al_str(pc) + ": code-pointer arithmetic on r" + al_str(r)), cm);
    } else if ((al_truthy(keepF) && (cm.has(-2n) || al_truthy(xavFpImmsHaveCodeP(imms, vbase, textEnd))))) {
      return cons("", mapPut(cm, r, true));
    } else {
      return cons("", mapDel(cm, r));
    }
  } else if ((al_eq(tag, sym("xchg")) && (al_len(cm) > 0n))) {
    return cons((nm + "@" + al_str(pc) + ": code-pointer laundered via xchg"), cm);
  } else if ((al_eq(tag, sym("kill-all")) || al_eq(tag, sym("direct-call")))) {
    return cons("", xavFpCptrKeepMem(mapKeys(cm), cm, new Map()));
  } else {
    return cons("", cm);
  }
}

/** Worklist checking code-pointer arithmetic and indirect transfers over all decoded instructions of one item. */
// local
function xavFpCptrWl(wl: readonly unknown[], insts: readonly unknown[], o2i: ReadonlyMap<unknown, unknown>, csts: readonly unknown[], nm: string, kdItem: unknown, vbase: bigint, textEnd: bigint): string {
  if ((wl === null)) {
    return "";
  } else {
    const i = head(wl);
    const rem = tail(wl);
    const cm = al_at(csts, i);
    const ins = al_at(insts, i);
    const sr = xavFpCptrStep(nm, kdItem, ins, cm, vbase, textEnd);
    if ((!(al_equal(sr[0], "")))) {
      return sr[0];
    } else {
      const kd = al_at(ins, 2n);
      const tgt = al_at(ins, 3n);
      const cm1 = sr[1];
      const fall = (
        (al_eq(kd, sym("jmp")) ||
          al_eq(kd, sym("ret")) ||
          al_eq(kd, sym("trap")) ||
          al_eq(kd, sym("ijmp")))
          ? -1n
          : al_wrap((i + 1n))
      );
      const ti = ((al_eq(kd, sym("jmp")) || al_eq(kd, sym("jcc"))) ? al_map_get_or(o2i, tgt, -1n) : -1n);
      const r1 = ((fall >= 0n) ? xavFpCptrProp(fall, cm1, csts, rem) : cons(csts, rem));
      const r2 = ((ti >= 0n) ? xavFpCptrProp(ti, cm1, r1[0], r1[1]) : r1);
      return xavFpCptrWl(r2[1], insts, o2i, r2[0], nm, kdItem, vbase, textEnd);
    }
  }
}

/** Verify no code-pointer arithmetic or forbidden indirect transfers occur in non-trampoline item `nm`. */
// local
function xavFpCheckCodePtrArith(nm: string, kdItem: unknown, insts: readonly unknown[], o2i: ReadonlyMap<unknown, unknown>, vbase: bigint, textEnd: bigint): string {
  const n = al_len(insts);
  if (((n === 0n) || (al_eq(kdItem, sym("stub")) && (!(al_equal(nm, "xa_init_program")))))) {
    return "";
  } else {
    const csts = new Array(al_idx(n)).fill(null);
    const r0 = xavFpCptrProp(0n, new Map(), csts, null);
    return xavFpCptrWl(r0[1], insts, o2i, r0[0], nm, kdItem, vbase, textEnd);
  }
}

/** Decode every tiled item, enforce exclusive writes/immediates/edges/code-ptr-arith/T1/T2/T3, and collect per-item decode tables. */
// local
function xavFpDecodeAll(iv: readonly unknown[], i: bigint, n: bigint, elf: string, vbase: bigint, textEnd: bigint, dv: bigint, rwEnd: bigint, detSt: bigint, detEn: bigint, sseSt: bigint, gFma: bigint, gF16: bigint, gS41: bigint, g512: bigint, dranges: readonly unknown[], airM: ReadonlyMap<unknown, unknown>, ulbl: ReadonlyMap<unknown, unknown>, iset: ReadonlyMap<unknown, unknown>, instsV: readonly unknown[], o2iV: readonly unknown[], edgesV: readonly unknown[], cedgesV: readonly unknown[], entM: ReadonlyMap<unknown, unknown>): readonly unknown[] {
  if ((i >= n)) {
    return ["", instsV, o2iV, edgesV, cedgesV, entM];
  } else {
    const it = al_at(iv, i);
    const nm = al_at(it, 0n);
    const kd = al_at(it, 1n);
    const st = al_at(it, 2n);
    const en = al_at(it, 3n);
    const decEn = ((st === sseSt) ? al_wrap((st + 379n)) : en);
    const dr = xavFpDecodeItemLoop(elf, al_wrap((st - vbase)), al_wrap((decEn - vbase)), vbase, 0n, new Map(), null);
    if ((!(al_equal(al_at(dr, 0n), "")))) {
      return [al_at(dr, 0n), instsV, o2iV, edgesV, cedgesV, entM];
    } else {
      const insV = al_at(dr, 1n);
      const o2i = al_at(dr, 2n);
      const cr = xavFpCheckItemInsts(insV, o2i, 0n, al_len(insV), it, iv, n, detSt, detEn, sseSt, vbase, textEnd, dv, rwEnd, gFma, gF16, gS41, g512, dranges, null, null, null);
      if ((!(al_equal(al_at(cr, 0n), "")))) {
        return [al_at(cr, 0n), instsV, o2iV, edgesV, cedgesV, entM];
      } else {
        const edges = al_at(cr, 1n);
        const cedges = al_at(cr, 2n);
        const cpe = xavFpCheckCodePtrArith(nm, kd, insV, o2i, vbase, textEnd);
        const t3e = (al_equal(cpe, "") ? xavFpCheckT3(nm, kd, al_at(it, 6n), edges) : cpe);
        const missAir = (al_eq(kd, sym("user")) && al_bool((!(airM.has(al_at(it, 4n))))));
        const t1e = ((!(al_equal(t3e, ""))) ? t3e : (al_truthy(missAir) ? (nm + ": user item missing verified AIR-L body: " + al_str(al_at(it, 4n))) : (al_eq(kd, sym("user")) ? xavFpCheckT1Edges(nm, edges, xavFpAirFnTargets((airM.get(al_at(it, 4n)) ?? null), ulbl)) : "")));
        const t2e = (
          (al_equal(t1e, "") && al_eq(kd, sym("user")))
            ? xavFpCheckT2Targets(nm, mapKeys(xavFpAirExplicitTargets((airM.get(al_at(it, 4n)) ?? null), nm, ulbl, iset, new Map())), xavFpCalleeSet(edges, new Map()))
            : ""
        );
        if ((!(al_equal(t1e, "")))) {
          return [t1e, instsV, o2iV, edgesV, cedgesV, entM];
        } else if ((!(al_equal(t2e, "")))) {
          return [t2e, instsV, o2iV, edgesV, cedgesV, entM];
        } else {
          return xavFpDecodeAll(iv, al_wrap((i + 1n)), n, elf, vbase, textEnd, dv, rwEnd, detSt, detEn, sseSt, gFma, gF16, gS41, g512, dranges, airM, ulbl, iset, vecSet(instsV, i, insV), vecSet(o2iV, i, o2i), vecSet(edgesV, i, edges), vecSet(cedgesV, i, cedges), xavFpAddEntries(al_at(cr, 3n), entM));
        }
      }
    }
  }
}

/** Add interior data-word targets from `S` as entry nodes (rejecting any interior target in the detector). */
// local
function xavFpSEntries(scanS: readonly unknown[], iv: readonly unknown[], niv: bigint, detSt: bigint, detEn: bigint, m: ReadonlyMap<unknown, unknown>): readonly unknown[] {
  if ((scanS === null)) {
    return ["", m];
  } else {
    const d = head(scanS);
    const nm = nth(1n, d);
    const va = nth(2n, d);
    const it = xavFpFindItem(iv, 0n, niv, va);
    if (((va > detSt) && (va < detEn))) {
      return ["data word targets interior offset of detector", m];
    } else if (((!(it === null)) && (!(va === al_at(it, 2n))))) {
      return xavFpSEntries(tail(scanS), iv, niv, detSt, detEn, mapPut(m, nm, cons(va, al_map_get_or(m, nm, null))));
    } else {
      return xavFpSEntries(tail(scanS), iv, niv, detSt, detEn, m);
    }
  }
}

/** Run per-item guard dataflow and seed `P0` with items holding unguarded FMA (failing immediately on unguarded F16C/SSE4.1 or mid-inst entry). */
// local
function xavFpRunGuards(iv: readonly unknown[], i: bigint, n: bigint, instsV: readonly unknown[], o2iV: readonly unknown[], entM: ReadonlyMap<unknown, unknown>, gFma: bigint, gF16: bigint, gS41: bigint, g512: bigint, callOkM: ReadonlyMap<unknown, unknown>, statesV: readonly unknown[], p0: ReadonlyMap<unknown, unknown>): readonly unknown[] {
  if ((i >= n)) {
    return ["", statesV, p0];
  } else {
    const it = al_at(iv, i);
    const nm = al_at(it, 0n);
    const insV = al_at(instsV, i);
    const o2i = al_at(o2iV, i);
    const ni = al_len(insV);
    const sts = new Array(al_idx(ni)).fill(null);
    const r0 = ((ni > 0n) ? xavFpPropEdge(0n, [0n, new Map(), new Map(), 0n], sts, null) : cons(sts, null));
    const r1 = xavFpSeedEntries(nm, al_map_get_or(entM, nm, null), o2i, r0[0], r0[1]);
    if ((!(al_equal(al_at(r1, 0n), "")))) {
      return [al_at(r1, 0n), statesV, p0];
    } else {
      const sts1 = xavFpGuardWl(al_at(r1, 2n), insV, ni, o2i, al_at(r1, 1n), gFma, gF16, gS41, g512, callOkM);
      const hwAvx2 = (al_eq(al_at(it, 1n), sym("stub")) ? xavFpHwAvx2StubP(nm) : null);
      const fr = xavFpCheckItemFpx(insV, sts1, 0n, ni, nm, null, hwAvx2);
      if ((!(al_equal(al_at(fr, 0n), "")))) {
        return [al_at(fr, 0n), statesV, p0];
      } else {
        return xavFpRunGuards(iv, al_wrap((i + 1n)), n, instsV, o2iV, entM, gFma, gF16, gS41, g512, callOkM, vecSet(statesV, i, sts1), ((al_truthy(al_at(fr, 1n)) && (!al_truthy(hwAvx2))) ? mapPut(p0, nm, true) : p0));
      }
    }
  }
}

/** Collect all root names from `(roots (core ...) (err ...) (static ...))` into a map. */
// local
function xavFpRootsMap(rcl: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((!pairp(rcl))) {
    return m;
  } else {
    const g = head(rcl);
    return xavFpRootsMap(tail(rcl), (pairp(g) ? xavFpPutList(tail(g), m) : m));
  }
}

/** Check that every authoritative root in `xs` is present in `roots-m` and in `iset`. */
// local
function xavFpCheckAuthRoots(xs: readonly unknown[], rootsM: ReadonlyMap<unknown, unknown>, iset: ReadonlyMap<unknown, unknown>, kind: string): string {
  if ((xs === null)) {
    return "";
  } else if ((!rootsM.has(head(xs)))) {
    return ("rt-air-v1 missing authoritative " + kind + " root: " + head(xs));
  } else if ((!iset.has(head(xs)))) {
    return ("closure mismatch: authoritative " + kind + " root missing from items: " + head(xs));
  } else {
    return xavFpCheckAuthRoots(tail(xs), rootsM, iset, kind);
  }
}

/** Verify all listed roots exist in `iset` and cover authoritative `core-roots` and `err-roots`. */
// local
function xavFpCheckRootsAll(rootsM: ReadonlyMap<unknown, unknown>, coreR: readonly unknown[], errR: readonly unknown[], iset: ReadonlyMap<unknown, unknown>): string {
  const e1 = xavFpCheckAuthRoots(coreR, rootsM, iset, "core");
  if ((!(al_equal(e1, "")))) {
    return e1;
  } else {
    const e2 = xavFpCheckAuthRoots(errR, rootsM, iset, "err");
    if ((!(al_equal(e2, "")))) {
      return e2;
    } else {
      return xavFpCheckRootsLoop(mapKeys(rootsM), iset);
    }
  }
}

/** Verify every listed root exists in the tiled image. */
// local
function xavFpCheckRootsLoop(ks: readonly unknown[], iset: ReadonlyMap<unknown, unknown>): string {
  if ((ks === null)) {
    return "";
  } else if (iset.has(head(ks))) {
    return xavFpCheckRootsLoop(tail(ks), iset);
  } else {
    return ("closure mismatch: root missing from rt-air-v1 items: " + head(ks));
  }
}

/** Verify a parsed `(xa-air-mir-dump ... (rt-air-v1 ...))` form against linked `elf` bytes using trusted grounding. */
/** @caps (!fs !exec) */
export function xavFpreVerifyImageForm(elf: string, form0: unknown, comp: string, td: string): string {
  const lay = xavElfImageLayout(elf);
  const textEnd = al_at(lay, 0n);
  const dataOff = al_at(lay, 1n);
  const dataFilesz = al_at(lay, 2n);
  const dataMemsz = al_at(lay, 3n);
  const entry = al_at(lay, 4n);
  const vbase = 4194304n;
  const dv = al_wrap((vbase + dataOff));
  const rwEnd = al_wrap((dv + dataMemsz));
  if ((textEnd === 0n)) {
    return "unsupported linked image layout";
  } else if ((!(pairp(form0) &&
    (xavListLen(form0) === 6n) &&
    pairp(nth(5n, form0)) &&
    al_eq(head(nth(5n, form0)), sym("rt-air-v1"))))) {
    return "linked-image verification requires an x86-64 MIR dump with (rt-air-v1 ...)";
  } else {
    const rtv = tail(nth(5n, form0));
    const itemsCl = xavFpClause(rtv, sym("items"));
    const dargsCl = xavFpClause(rtv, sym("data-args"));
    const iargsCl = xavFpClause(rtv, sym("init-args"));
    const dobjsCl = xavFpClause(rtv, sym("data-objs"));
    const drefsCl = xavFpClause(rtv, sym("drefs"));
    const rootsCl = xavFpClause(rtv, sym("roots"));
    const pi = xavFpParseItems(itemsCl, elf, vbase, textEnd, al_wrap((vbase + 192n)), new Map(), null);
    if ((!(al_equal(al_at(pi, 0n), "")))) {
      return al_at(pi, 0n);
    } else {
      const iv = al_at(pi, 1n);
      const niv = al_len(iv);
      const startIt = xavFpFindItem(iv, 0n, niv, entry);
      if (((startIt === null) ||
        (!(al_eq(al_at(startIt, 1n), sym("stub")))) ||
        (!(al_at(startIt, 2n) === entry)))) {
        return "ELF e_entry does not match _start stub start";
      } else {
        const sdr = xavFpDecodeItemLoop(elf, al_wrap((al_at(startIt, 2n) - vbase)), al_wrap((al_at(startIt, 3n) - vbase)), vbase, 0n, new Map(), null);
        if ((!(al_equal(al_at(sdr, 0n), "")))) {
          return ("_start decode failed: " + al_at(sdr, 0n));
        } else {
          const detIt = xavFpFindDetFromStart(al_at(sdr, 1n), 0n, al_len(al_at(sdr, 1n)), iv, niv, elf, vbase);
          if ((detIt === null)) {
            return "missing canonical m4b_detect_cpu_features stub reached from _start";
          } else {
            const dr = xavFpCheckDetector(elf, vbase, dataOff, dv, dataFilesz, dataMemsz, iv, niv, detIt);
            if ((!(al_equal(al_at(dr, 0n), "")))) {
              return al_at(dr, 0n);
            } else {
              return xavFpreVerifyImageBody(elf, form0, comp, td, iv, niv, vbase, textEnd, dataOff, dv, dataFilesz, dataMemsz, rwEnd, detIt, al_at(dr, 1n), al_at(dr, 2n), al_at(dr, 3n), al_at(dr, 4n), dargsCl, iargsCl, dobjsCl, drefsCl, rootsCl);
            }
          }
        }
      }
    }
  }
}

/** Compute max GC slot count from `(142 5 -8 c)` running-count stores in `insts` (0 if none). */
// local
function xavFpMirMaxNgc(insts: readonly unknown[], mx: bigint): bigint {
  if ((insts === null)) {
    return mx;
  } else {
    const ins = head(insts);
    if ((pairp(ins) &&
      (head(ins) === 142n) &&
      (nth(1n, ins) === 5n) &&
      (nth(2n, ins) === -8n) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      return xavFpMirMaxNgc(tail(insts), ((nth(3n, ins) > mx) ? nth(3n, ins) : mx));
    } else {
      return xavFpMirMaxNgc(tail(insts), mx);
    }
  }
}

/** Normalize `-O2` `meta-ngc` on USER-MIR entries when omitted (`0`) in older dumps, preserving optional `(ev 1 ...)` evidence. */
// local
function xavFpNormMirFns(fns: readonly unknown[], o2P: boolean, acc: readonly unknown[]): readonly unknown[] {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fe = head(fns);
    const flen = xavListLen(fe);
    const ngc0 = nth(1n, fe);
    const ngc = (
      (al_truthy(o2P) && al_truthy(fixnump(ngc0)) && (ngc0 === 0n))
        ? xavFpMirMaxNgc(nth(4n, fe), 0n)
        : ngc0
    );
    const jts = ((flen >= 6n) ? nth(5n, fe) : null);
    const nfe = (
      (flen >= 7n)
        ? [nth(0n, fe), ngc, nth(2n, fe), nth(3n, fe), nth(4n, fe), jts, nth(6n, fe)]
        : [nth(0n, fe), ngc, nth(2n, fe), nth(3n, fe), nth(4n, fe), jts]
    );
    return xavFpNormMirFns(tail(fns), o2P, cons(nfe, acc));
  }
}

/** Verify AIR-H, AIR-L (unprivileged), and post-RA USER-MIR before byte binding. */
// local
function xavFpVerifyUserIr(form0: unknown): string {
  const o2P = al_equal(nth(1n, form0), "air-m4b-o2");
  const mirFns = xavFpNormMirFns(nth(4n, form0), o2P, null);
  const form5 = [head(form0), nth(1n, form0), nth(2n, form0), nth(3n, form0), mirFns];
  const [ok, msg, _af, _mf, _mi] = xavVerifyAirFormRt(form5, xavMakeRtTablesImage());
  if (al_truthy(ok)) {
    return "";
  } else {
    return ("USER AIR/MIR verification failed: " + msg);
  }
}

/**
 * Check all trusted grounding invariants: data-objs, runtime file-backed data bytes, stub prefix pin,
 * template-backed `rt` item bytes, and re-encoded `user` item bytes.
 */
// local
function xavFpCheckGroundingAll(elf: string, iv: readonly unknown[], niv: bigint, vbase: bigint, textEnd: bigint, dataOff: bigint, dv: bigint, dataFilesz: bigint, rwEnd: bigint, gFma: bigint, gF16: bigint, gSha: bigint, dobjsCl: unknown, dm: ReadonlyMap<unknown, unknown>, dranges: readonly unknown[], g: readonly unknown[]): string {
  const fbEnd = al_wrap((dv + dataFilesz));
  const rtdsz = nth(1n, g);
  const rtBssSz = nth(2n, g);
  const e1 = xavFpCheckGroundedDobjs(dobjsCl, dm, dv, fbEnd, rwEnd, nth(0n, g), rtdsz, rtBssSz, nth(3n, g), gFma, gF16, gSha);
  const e2 = (al_equal(e1, "") ? xavFpCheckRtFbBytes(elf, dataOff, dataFilesz, rtdsz, nth(8n, g)) : e1);
  const e3 = (
    al_equal(e2, "")
      ? xavFpCheckStubPin(iv, niv, elf, vbase, textEnd, nth(9n, g), nth(11n, g))
      : e2
  );
  const e4 = (
    al_equal(e3, "")
      ? xavFpCheckRtReenc(iv, 0n, niv, elf, vbase, xavFpRtReencMap(nth(10n, g), new Map()), al_wrap((dv + rtdsz)), al_wrap((rwEnd - rtBssSz)), dranges)
      : e3
  );
  if (al_equal(e4, "")) {
    return xavFpCheckUserReenc(iv, 0n, niv, elf, vbase, xavFpReencMap(nth(7n, g), new Map()));
  } else {
    return e4;
  }
}

/** Second half of `xav-fpre-verify-image-form`: full AIR/MIR verify, trusted grounding, data-objs, rt/stub/user byte pins. */
// local
/** @caps (!fs !exec) */
function xavFpreVerifyImageBody(elf: string, form0: unknown, comp: string, td: string, iv: readonly unknown[], niv: bigint, vbase: bigint, textEnd: bigint, dataOff: bigint, dv: bigint, dataFilesz: bigint, dataMemsz: bigint, rwEnd: bigint, detIt: readonly unknown[], gFma: bigint, gF16: bigint, gSha: bigint, sseSt: bigint, dargsCl: unknown, iargsCl: unknown, dobjsCl: unknown, drefsCl: unknown, rootsCl: unknown): string {
  const iset = xavFpItemNameSet(iv, 0n, niv, new Map());
  const do_ = xavFpParseDataObjs(dobjsCl, dv, rwEnd, dv, iset, new Map(), null);
  const uf = xavFpExtractUfns(nth(4n, form0), null);
  const irErr = ((al_equal(al_at(do_, 0n), "") && al_truthy(uf[0])) ? xavFpVerifyUserIr(form0) : "");
  if ((!(al_equal(al_at(do_, 0n), "")))) {
    return al_at(do_, 0n);
  } else if ((!(pairp(dargsCl) && (xavListLen(dargsCl) === 2n)))) {
    return "missing or malformed data-args clause";
  } else if ((!(pairp(iargsCl) && (xavListLen(iargsCl) === 7n)))) {
    return "missing or malformed init-args clause";
  } else if ((!al_truthy(uf[0]))) {
    return "malformed or raw-byte USER-MIR function entry";
  } else if ((!(al_equal(irErr, "")))) {
    return irErr;
  } else {
    const o2P = al_equal(nth(1n, form0), "air-m4b-o2");
    const cliMainP = al_bool((!(al_truthy(xavFpHasStubP(iv, 0n, niv, "m4b_run_cli_call")))));
    const rtItems = xavFpCollectRtItems(iv, 0n, niv, null);
    const gr = xavFpRunGrounding(comp, td, nth(0n, dargsCl), nth(1n, dargsCl), dv, vbase, xavFpCollectLblPairs(iv, 0n, niv, dobjsCl, null), uf[1], rtItems, o2P, cliMainP, iargsCl);
    if ((!al_truthy(gr[0]))) {
      return gr[1];
    } else {
      const g = gr[1];
      const gerr = xavFpCheckGroundingAll(elf, iv, niv, vbase, textEnd, dataOff, dv, dataFilesz, rwEnd, gFma, gF16, gSha, dobjsCl, al_at(do_, 1n), al_at(do_, 2n), g);
      if ((!(al_equal(gerr, "")))) {
        return gerr;
      } else {
        const s41O = ((al_at(do_, 1n)).get("rt_has_sse41") ?? null);
        const a512O = ((al_at(do_, 1n)).get("rt_has_avx512vl_dq") ?? null);
        return xavFpreVerifyImageTail(elf, form0, iv, niv, vbase, textEnd, dataOff, dv, dataFilesz, rwEnd, detIt, gFma, gF16, (pairp(s41O) ? head(s41O) : 0n), (pairp(a512O) ? head(a512O) : 0n), sseSt, al_at(do_, 2n), drefsCl, rootsCl, nth(4n, g), nth(5n, g), xavFpPutList(nth(6n, g), new Map()));
      }
    }
  }
}

/** Final stage of linked-image verification: `drefs = S`, full item decode/T1-T3, roots, guard dataflow, and rules (a)-(d). */
// local
function xavFpreVerifyImageTail(elf: string, form0: unknown, iv: readonly unknown[], niv: bigint, vbase: bigint, textEnd: bigint, dataOff: bigint, dv: bigint, dataFilesz: bigint, rwEnd: bigint, detIt: readonly unknown[], gFma: bigint, gF16: bigint, gS41: bigint, g512: bigint, sseSt: bigint, dranges: readonly unknown[], drefsCl: unknown, rootsCl: unknown, coreR: readonly unknown[], errR: readonly unknown[], fpreM: ReadonlyMap<unknown, unknown>): string {
  const sr = xavFpScanSLoop(elf, dataOff, dv, 0n, (dataFilesz & -8n), iv, niv, vbase, textEnd, gFma, gF16, gS41, g512, null);
  if ((!(al_equal(al_at(sr, 0n), "")))) {
    return al_at(sr, 0n);
  } else {
    const scanS = al_at(sr, 1n);
    if ((!(al_equal(drefsCl, scanS)))) {
      return "recorded drefs differ from authoritative image data-word scan S";
    } else {
      const detSt = al_at(detIt, 2n);
      const detEn = al_at(detIt, 3n);
      const se = xavFpSEntries(scanS, iv, niv, detSt, detEn, new Map());
      if ((!(al_equal(al_at(se, 0n), "")))) {
        return al_at(se, 0n);
      } else {
        const airL = nth(3n, form0);
        const airM = ((pairp(airL) && pairp(tail(airL))) ? xavFpIndexAirFns(tail(tail(airL)), new Map()) : new Map());
        const ulbl = xavFpUserLblMap(iv, 0n, niv, new Map());
        const iset = xavFpItemNameSet(iv, 0n, niv, new Map());
        const da = xavFpDecodeAll(iv, 0n, niv, elf, vbase, textEnd, dv, rwEnd, detSt, detEn, sseSt, gFma, gF16, gS41, g512, dranges, airM, ulbl, iset, new Array(al_idx(niv)).fill([]), new Array(al_idx(niv)).fill(new Map()), new Array(al_idx(niv)).fill(null), new Array(al_idx(niv)).fill(null), al_at(se, 1n));
        if ((!(al_equal(al_at(da, 0n), "")))) {
          return al_at(da, 0n);
        } else {
          const rootsM = xavFpRootsMap(rootsCl, new Map());
          const re = (
            (al_len(rootsM) === 0n)
              ? "rt-air-v1 roots list is empty"
              : xavFpCheckRootsAll(rootsM, coreR, errR, iset)
          );
          if ((!(al_equal(re, "")))) {
            return re;
          } else {
            const callOkM = xavFpCallOkMap(iv, 0n, niv, new Map());
            const gr = xavFpRunGuards(iv, 0n, niv, al_at(da, 1n), al_at(da, 2n), al_at(da, 5n), gFma, gF16, gS41, g512, callOkM, new Array(al_idx(niv)).fill([]), new Map());
            if ((!(al_equal(al_at(gr, 0n), "")))) {
              return al_at(gr, 0n);
            } else {
              const pp = xavFpClosePprime(iv, al_at(da, 1n), al_at(da, 3n), al_at(da, 4n), al_at(da, 2n), al_at(gr, 1n), elf, vbase, al_at(gr, 2n), 0n, niv, null);
              return xavFpCheckRules(iv, al_at(da, 3n), al_at(da, 4n), pp, scanS, rootsM, fpreM, 0n, niv);
            }
          }
        }
      }
    }
  }
}

/** Verify a linked x86-64 ELF at `elf-path` against its `(rt-air-v1 ...)` dump at `mir-path`; return "" on PASS. */
/** @caps (!fs !exec !try) */
export function xavFpreVerifyImageFiles(elfPath: string, mirPath: string, comp: string, td: string): string {
  const r = xaTry(
    (() => {
      const forms = parseLisp(readFile(mirPath));
      if ((pairp(forms) && (tail(forms) === null))) {
        return xavFpreVerifyImageForm(readFile(elfPath), head(forms), comp, td);
      } else {
        return "expected exactly one MIR dump form";
      }
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return al_at(r, 1n);
  } else {
    return ("linked-image verification error: " + al_str(al_at(r, 1n)));
  }
}

/** Encode a list of byte integers into a raw byte string for synthetic decoder unit tests. */
// local
function xavFpUBytes(bs: readonly unknown[], acc: readonly unknown[]): string {
  if ((bs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xavFpUBytes(tail(bs), cons(bytesByte(head(bs)), acc));
  }
}

/** Encode 32-bit little-endian relative displacement `tgt - frm-next`. */
// local
function xavFpURel32(frmNext: bigint, tgt: bigint): string {
  return bytesU32((al_wrap((tgt - frmNext)) & 4294967295n));
}

/** Repeat byte `b` `n` times (used to build a synthetic 1024-byte ELF prefix). */
// local
function xavFpURep(b: bigint, n: bigint, acc: readonly unknown[]): string {
  if ((n <= 0n)) {
    return bytesConcat(acc);
  } else {
    return xavFpURep(b, al_wrap((n - 1n)), cons(bytesByte(b), acc));
  }
}

/**
 * Run decoder, item-instruction check, code-pointer check, and guard dataflow directly on raw bytes `raw`
 * (unmasked by rt-template or stub byte pins). Returns `(err . unguarded-fma-p)`.
 */
// local
function xavFpUEval(nm: string, kd: unknown, raw: string): [string, boolean] {
  const vbase = 4194304n;
  const textEnd = 4096n;
  const dv = 4198400n;
  const rwEnd = 4202496n;
  const gFma = 4198464n;
  const gF16 = 4198472n;
  const gS41 = 4198480n;
  const g512 = 4198488n;
  const detSt = 4194560n;
  const detEn = 4195087n;
  const sseSt = 4195100n;
  const st = 4195328n;
  const en = al_wrap((st + al_len(raw)));
  const elf = (xavFpURep(0n, 1024n, null) + raw);
  const it = [nm, kd, st, en, null, "", null];
  const iv = [
    ["m4b_detect_cpu_features", sym("stub"), detSt, detEn, null, "", null],
    it,
    ["xfn_target", sym("user"), 4196352n, 4196416n, "target", "", null]
  ];
  const dranges = [
    cons(gFma, al_wrap((gFma + 8n))),
    cons(gF16, al_wrap((gF16 + 8n))),
    cons(gS41, al_wrap((gS41 + 8n))),
    cons(g512, al_wrap((g512 + 8n)))
  ];
  const dr = xavFpDecodeItemLoop(elf, 1024n, al_wrap((1024n + al_len(raw))), vbase, 0n, new Map(), null);
  if ((!(al_equal(al_at(dr, 0n), "")))) {
    return cons(al_at(dr, 0n), null);
  } else {
    const insV = al_at(dr, 1n);
    const o2i = al_at(dr, 2n);
    const cr = xavFpCheckItemInsts(insV, o2i, 0n, al_len(insV), it, iv, 3n, detSt, detEn, sseSt, vbase, textEnd, dv, rwEnd, gFma, gF16, gS41, g512, dranges, null, null, null);
    if ((!(al_equal(al_at(cr, 0n), "")))) {
      return cons(al_at(cr, 0n), null);
    } else {
      const cpe = xavFpCheckCodePtrArith(nm, kd, insV, o2i, vbase, textEnd);
      if ((!(al_equal(cpe, "")))) {
        return cons(cpe, null);
      } else {
        const callOkM = xavFpCallOkMap(iv, 0n, 3n, new Map());
        const gr = xavFpRunGuards([it], 0n, 1n, [insV], [o2i], new Map(), gFma, gF16, gS41, g512, callOkM, [[]], new Map());
        if ((!(al_equal(al_at(gr, 0n), "")))) {
          return cons(al_at(gr, 0n), null);
        } else {
          return cons("", al_bool((al_at(gr, 2n)).has(nm)));
        }
      }
    }
  }
}

/** Assert a direct decoder unit case produces an error containing `want` (or `"GUARDED"`/`"UNGUARDED"` FMA status). */
// local
function xavFpUExpect(tag: string, nm: string, kd: unknown, raw: string, want: string): string {
  const r = xavFpUEval(nm, kd, raw);
  if (al_equal(want, "GUARDED")) {
    if ((al_equal(r[0], "") && (!al_truthy(r[1])))) {
      return "";
    } else {
      return ("fpre unit " + tag + ": expected guarded FMA, got " + al_str(r));
    }
  } else if (al_equal(want, "UNGUARDED")) {
    if ((al_equal(r[0], "") && al_truthy(r[1]))) {
      return "";
    } else {
      return ("fpre unit " + tag + ": expected unguarded FMA, got " + r[0]);
    }
  } else if (((!(al_equal(r[0], ""))) && (stringFind(r[0], want, 0n) >= 0n))) {
    return "";
  } else {
    return ("fpre unit " + tag + ": expected '" + want + "', got '" + r[0] + "'");
  }
}

/** Build direct-call spill-slot preservation and kill unit cases (unmasked by byte pins). */
// local
function xavFpUCallCases(st: bigint, gFma: bigint, tgt: bigint, fmaRet: string): readonly unknown[] {
  const ldR11 = (xavFpUBytes([76n, 139n, 29n], null) + xavFpURel32(al_wrap((st + 7n)), gFma));
  const spNeg = xavFpUBytes([76n, 137n, 93n, 240n], null);
  const rlNeg = xavFpUBytes([76n, 139n, 93n, 240n, 77n, 133n, 219n, 117n, 1n, 195n], null);
  const spPos = xavFpUBytes([76n, 137n, 93n, 16n], null);
  const rlPos = xavFpUBytes([76n, 139n, 93n, 16n, 77n, 133n, 219n, 117n, 1n, 195n], null);
  const cDcall = (ldR11 + spNeg + bytesByte(232n) + xavFpURel32(al_wrap((st + 16n)), tgt) + rlNeg + fmaRet);
  const cIcall = (ldR11 + spNeg + xavFpUBytes([255n, 208n], null) + rlNeg + fmaRet);
  const cRspw = (ldR11 + spNeg + xavFpUBytes([72n, 131n, 196n, 16n, 232n], null) + xavFpURel32(al_wrap((st + 20n)), tgt) + rlNeg + fmaRet);
  const cPop = (ldR11 + spNeg + xavFpUBytes([91n, 232n], null) + xavFpURel32(al_wrap((st + 17n)), tgt) + rlNeg + fmaRet);
  const cPos = (ldR11 + spPos + bytesByte(232n) + xavFpURel32(al_wrap((st + 16n)), tgt) + rlPos + fmaRet);
  return [
    ["dcall-spill-ok", "xfn_u", sym("user"), cDcall, "GUARDED"],
    ["icall-kills-spill", "xfn_u", sym("user"), cIcall, "UNGUARDED"],
    ["rspw-kills-spill", "xfn_u", sym("user"), cRspw, "UNGUARDED"],
    ["pop-kills-spill", "xfn_u", sym("user"), cPop, "UNGUARDED"],
    ["pos-slot-kills-spill", "xfn_u", sym("user"), cPos, "UNGUARDED"]
  ];
}

/** Run all direct decoder, code-pointer, and guard-dataflow unit tests; return "" on PASS. */
export function xavFpreDecoderUnitTests(): string {
  const st = 4195328n;
  const gFma = 4198464n;
  const gF16 = 4198472n;
  const gS41 = 4198480n;
  const g512 = 4198488n;
  const detSt = 4194560n;
  const tgt = 4196352n;
  const fmaRet = xavFpUBytes([196n, 226n, 241n, 184n, 194n, 195n], null);
  const s41Ret = xavFpUBytes([102n, 15n, 58n, 11n, 192n, 9n, 195n], null);
  const vpmullqRet = xavFpUBytes([98n, 242n, 245n, 40n, 64n, 194n, 195n], null);
  const vprolqRet = xavFpUBytes([98n, 241n, 253n, 40n, 114n, 201n, 7n, 195n], null);
  const tailR11 = (xavFpUBytes([77n, 133n, 219n, 117n, 1n, 195n], null) + fmaRet);
  const tailRbx = (xavFpUBytes([72n, 133n, 219n, 117n, 1n, 195n], null) + fmaRet);
  const cPtra = (xavFpUBytes([72n, 141n, 5n], null) + xavFpURel32(al_wrap((st + 7n)), tgt) + xavFpUBytes([72n, 131n, 192n, 40n, 255n, 224n], null));
  const cDeta = (xavFpUBytes([72n, 141n, 5n], null) + xavFpURel32(al_wrap((st + 7n)), detSt) + xavFpUBytes([72n, 131n, 192n, 64n, 255n, 208n, 195n], null));
  const cStk = (xavFpUBytes([72n, 141n, 5n], null) + xavFpURel32(al_wrap((st + 7n)), tgt) + xavFpUBytes([72n, 137n, 68n, 36n, 248n, 72n, 139n, 76n, 36n, 248n, 72n, 131n, 193n, 40n, 81n, 195n], null));
  const cPret = (xavFpUBytes([72n, 141n, 5n], null) + xavFpURel32(al_wrap((st + 7n)), tgt) + xavFpUBytes([80n, 89n, 72n, 131n, 193n, 40n, 81n, 195n], null));
  const cDret = (xavFpUBytes([72n, 141n, 5n], null) + xavFpURel32(al_wrap((st + 7n)), detSt) + xavFpUBytes([80n, 89n, 72n, 131n, 193n, 64n, 81n, 195n], null));
  const cIret = (bytesByte(104n) + bytesU32(tgt) + bytesByte(195n));
  const cFsl = (xavFpUBytes([100n, 76n, 139n, 29n], null) + xavFpURel32(al_wrap((st + 8n)), gFma) + tailR11);
  const cGsl = (xavFpUBytes([101n, 76n, 139n, 29n], null) + xavFpURel32(al_wrap((st + 8n)), gFma) + tailR11);
  const cFsc = (xavFpUBytes([100n, 72n, 131n, 61n], null) + xavFpURel32(al_wrap((st + 9n)), gFma) + xavFpUBytes([0n, 117n, 1n, 195n], null) + fmaRet);
  const cHb1 = (xavFpUBytes([72n, 139n, 29n], null) + xavFpURel32(al_wrap((st + 7n)), gFma) + xavFpUBytes([183n, 1n], null) + tailRbx);
  const cHb2 = (xavFpUBytes([72n, 139n, 29n], null) + xavFpURel32(al_wrap((st + 7n)), gFma) + xavFpUBytes([128n, 199n, 1n], null) + tailRbx);
  const cS41Ok = (xavFpUBytes([76n, 139n, 29n], null) + xavFpURel32(al_wrap((st + 7n)), gS41) + xavFpUBytes([77n, 133n, 219n, 117n, 1n, 195n], null) + s41Ret);
  const cS41Bad = (xavFpUBytes([76n, 139n, 29n], null) + xavFpURel32(al_wrap((st + 7n)), gF16) + xavFpUBytes([77n, 133n, 219n, 117n, 1n, 195n], null) + s41Ret);
  const c512Ok = (xavFpUBytes([76n, 139n, 29n], null) + xavFpURel32(al_wrap((st + 7n)), g512) + xavFpUBytes([77n, 133n, 219n, 117n, 1n, 195n, 98n, 242n, 245n, 40n, 64n, 194n], null) + vprolqRet);
  const c512Bad = (xavFpUBytes([76n, 139n, 29n], null) + xavFpURel32(al_wrap((st + 7n)), gFma) + xavFpUBytes([77n, 133n, 219n, 117n, 1n, 195n], null) + vpmullqRet);
  const cases = [
    ["ptrarith", "xa_init_program", sym("stub"), cPtra, "code-pointer arithmetic"],
    ["detarith", "xa_init_program", sym("stub"), cDeta, "code-pointer arithmetic"],
    ["stk", "xa_init_program", sym("stub"), cStk, "code-pointer"],
    ["pushret", "xa_init_program", sym("stub"), cPret, "code-pointer pushed to stack"],
    ["detret", "xa_init_program", sym("stub"), cDret, "code-pointer pushed to stack"],
    ["immret", "xa_init_program", sym("stub"), cIret, "code-pointer immediate pushed to stack"],
    ["fsload", "xa_init_program", sym("stub"), cFsl, "forbidden RIP-relative access to guard flag"],
    ["gsload", "xa_init_program", sym("stub"), cGsl, "forbidden RIP-relative access to guard flag"],
    ["fscmp", "xa_init_program", sym("stub"), cFsc, "forbidden RIP-relative access to guard flag"],
    ["fma-stub", "xa_init_program", sym("stub"), fmaRet, "contains forbidden FMA/F16C instruction"],
    ["sse41-stub", "xa_init_program", sym("stub"), s41Ret, "contains forbidden FMA/F16C instruction"],
    ["sse41-roundsd-unguarded", "xfn_u", sym("user"), s41Ret, "unguarded SSE4.1 roundsd instruction"],
    ["sse41-roundsd-wrong-flag", "xfn_u", sym("user"), cS41Bad, "unguarded SSE4.1 roundsd instruction"],
    ["sse41-roundsd-guarded", "xfn_u", sym("user"), cS41Ok, "GUARDED"],
    [
      "avx512-stub",
      "xa_init_program",
      sym("stub"),
      vpmullqRet,
      "contains forbidden FMA/F16C instruction"
    ],
    ["avx512-vpmullq-unguarded", "xfn_u", sym("user"), vpmullqRet, "unguarded AVX-512 EVEX instruction"],
    ["avx512-vprolq-unguarded", "xfn_u", sym("user"), vprolqRet, "unguarded AVX-512 EVEX instruction"],
    ["avx512-vpmullq-wrong-flag", "xfn_u", sym("user"), c512Bad, "unguarded AVX-512 EVEX instruction"],
    ["avx512-vpmullq-vprolq-guarded", "xfn_u", sym("user"), c512Ok, "GUARDED"],
    [
      "avx2-vpaddq-unguarded",
      "xfn_u",
      sym("user"),
      xavFpUBytes([197n, 245n, 212n, 194n, 195n], null),
      "UNGUARDED"
    ],
    [
      "avx2-vpxor-unguarded",
      "xfn_u",
      sym("user"),
      xavFpUBytes([196n, 225n, 117n, 239n, 194n, 195n], null),
      "UNGUARDED"
    ],
    [
      "avx2-vmovdqu-unguarded",
      "xfn_u",
      sym("user"),
      xavFpUBytes([196n, 225n, 126n, 111n, 193n, 195n], null),
      "UNGUARDED"
    ],
    [
      "avx2-vpsubq-unguarded",
      "xfn_u",
      sym("user"),
      xavFpUBytes([196n, 225n, 117n, 251n, 194n, 195n], null),
      "UNGUARDED"
    ],
    [
      "avx-vmovq-unguarded",
      "xfn_u",
      sym("user"),
      xavFpUBytes([196n, 225n, 249n, 110n, 192n, 195n], null),
      "UNGUARDED"
    ],
    [
      "avx2-vpaddq-guarded",
      "xfn_u",
      sym("user"),
      (xavFpUBytes([76n, 139n, 29n], null) + xavFpURel32(al_wrap((st + 7n)), gFma) + xavFpUBytes([77n, 133n, 219n, 117n, 1n, 195n, 197n, 245n, 212n, 194n, 195n], null)),
      "GUARDED"
    ],
    ["highbyte", "rt_unit", sym("rt"), cHb1, "UNGUARDED"],
    ["highbyte2", "rt_unit", sym("rt"), cHb2, "UNGUARDED"]
  ];
  const e1 = xavFpURunCases(cases);
  if (al_equal(e1, "")) {
    return xavFpURunCases(xavFpUCallCases(st, gFma, tgt, fmaRet));
  } else {
    return e1;
  }
}

/** Run a list of `(tag nm kd raw want)` direct decoder unit cases; return "" on all-pass or first failure message. */
// local
function xavFpURunCases(cs: readonly unknown[]): string {
  if ((cs === null)) {
    return "";
  } else {
    const c = head(cs);
    const e = xavFpUExpect(nth(0n, c), nth(1n, c), nth(2n, c), nth(3n, c), nth(4n, c));
    if (al_equal(e, "")) {
      return xavFpURunCases(tail(cs));
    } else {
      return e;
    }
  }
}

