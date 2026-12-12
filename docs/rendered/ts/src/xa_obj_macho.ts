// [Alien pure view (ts) | 82 fns, 0 structs | 0 effectful]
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

/** Pack a major.minor.patch Apple version tuple into LC_BUILD_VERSION u32 format. */
export function xaMachoPackVer(major: unknown, minor: unknown, patch: unknown): unknown {
  return (al_wrap(((major & 65535n) << 16n)) | (al_wrap(((minor & 255n) << 8n)) | (patch & 255n)));
}

/** Align a non-negative byte offset up to a power-of-two boundary. */
export function xaMachoAlignUp(n: unknown, align: unknown): unknown {
  const rem = (n & al_wrap((align - 1n)));
  if ((rem === 0n)) {
    return n;
  } else {
    return al_wrap((n + al_wrap((align - rem))));
  }
}

/** Map an Apple OS string ("darwin", "ios", "ios-sim") to its Mach-O LC_BUILD_VERSION platform id. */
export function xaMachoPlatformId(os: unknown): unknown {
  if (al_equal(os, "darwin")) {
    return 1n;
  } else if (al_equal(os, "ios")) {
    return 2n;
  } else if (al_equal(os, "ios-sim")) {
    return 7n;
  } else {
    throw new Error(("xa-obj-macho-emit: unsupported Apple OS: " + al_str(os)));
  }
}

/** Return the default LC_BUILD_VERSION minos value for an Apple OS (14.0.0 macOS, 17.0.0 iOS/iOS-sim). */
export function xaMachoDefaultMinos(os: unknown): unknown {
  if (al_equal(os, "darwin")) {
    return xaMachoPackVer(14n, 0n, 0n);
  } else {
    return xaMachoPackVer(17n, 0n, 0n);
  }
}

/** Map an ObjBundle section symbol (text, data, bss) to its 1-based Mach-O section ordinal. */
export function xaMachoSecOrd(sec: unknown): unknown {
  if (al_eq(sec, sym("text"))) {
    return 1n;
  } else if (al_eq(sec, sym("data"))) {
    return 2n;
  } else if (al_eq(sec, sym("bss"))) {
    return 3n;
  } else {
    throw new Error(("xa-obj-macho-emit: invalid section: " + al_str(sec)));
  }
}

/** Return the segment-relative virtual address base of a 1-based Mach-O section ordinal. */
export function xaMachoSecBase(ord: unknown, dataAddr: unknown, bssAddr: unknown): unknown {
  if ((ord === 1n)) {
    return 0n;
  } else if ((ord === 2n)) {
    return dataAddr;
  } else if ((ord === 3n)) {
    return bssAddr;
  } else {
    throw new Error(("xa-obj-macho-emit: invalid section ordinal: " + al_str(ord)));
  }
}

/** Push a single unsigned byte onto a reversed byte accumulator. */
export function xaMachoPushU8(v: unknown, acc: unknown): unknown {
  return cons((v & 255n), acc);
}

/** Push a 16-bit little-endian integer onto a reversed byte accumulator. */
export function xaMachoPushU16(v: unknown, acc: unknown): unknown {
  return cons(((v >> 8n) & 255n), cons((v & 255n), acc));
}

/** Push a 32-bit little-endian integer onto a reversed byte accumulator. */
export function xaMachoPushU32(v: unknown, acc: unknown): unknown {
  return cons(
    ((v >> 24n) & 255n),
    cons(((v >> 16n) & 255n), cons(((v >> 8n) & 255n), cons((v & 255n), acc)))
  );
}

/** Push a 64-bit little-endian integer onto a reversed byte accumulator (handles negative values via two's complement). */
export function xaMachoPushU64(v: unknown, acc: unknown): unknown {
  const lo = (v & 4294967295n);
  const hi = ((v >> 32n) & 4294967295n);
  return xaMachoPushU32(hi, xaMachoPushU32(lo, acc));
}

/** Push `cnt` zero bytes onto a reversed byte accumulator. */
export function xaMachoPushZeros(cnt: unknown, acc: unknown): unknown {
  if ((cnt <= 0n)) {
    return acc;
  } else {
    return xaMachoPushZeros(al_wrap((cnt - 1n)), cons(0n, acc));
  }
}

/** Push ASCII characters of string `s` onto a reversed byte accumulator starting at index `i`. */
export function xaMachoPushStrLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaMachoPushStrLoop(s, al_wrap((i + 1n)), n, cons((al_at(s, i) & 255n), acc));
  }
}

/** Push a fixed-width NUL-padded ASCII field (e.g. 16-byte segname/sectname) onto a reversed byte accumulator. */
export function xaMachoPushFixedStr(s: unknown, width: unknown, acc: unknown): unknown {
  const n = al_len(s);
  const take = ((n > width) ? width : n);
  const a1 = xaMachoPushStrLoop(s, 0n, take, acc);
  return xaMachoPushZeros(al_wrap((width - take)), a1);
}

/** Convert a vector of byte integers into a plain list of byte integers. */
export function xaMachoVecToListLoop(v: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaMachoVecToListLoop(v, al_wrap((i + 1n)), n, cons((al_vec_ref(v, i) & 255n), acc));
  }
}

/** Close a reversed block of small byte strings into one string pushed onto the reversed done list (no-op when empty). */
export function xaMachoCloseBlk(blk: unknown, done: unknown): unknown {
  if ((blk === null)) {
    return done;
  } else {
    return cons(bytesConcat(reverse(blk)), done);
  }
}

/** Join a reversed list of finished chunk strings into one flat string ("" when empty). */
export function xaMachoJoinDone(done: unknown): unknown {
  if ((done === null)) {
    return "";
  } else {
    return bytesConcat(reverse(done));
  }
}

/**
 * Convert a byte-integer list into a flat string, packing 4 bytes per chunk and closing a 4 KiB block every 1024 chunks
 * so the transient garbage stays bounded and only flat strings stay live (avoids OOM on multi-MB sections).
 */
export function xaMachoBlistStrLoop(bs: unknown, blk: unknown, nblk: unknown, done: unknown): unknown {
  if ((bs === null)) {
    return xaMachoJoinDone(xaMachoCloseBlk(blk, done));
  } else if ((nblk >= 1024n)) {
    return xaMachoBlistStrLoop(bs, null, 0n, xaMachoCloseBlk(blk, done));
  } else if (((!(tail(bs) === null)) && (!(tail(tail(bs)) === null)) && (!(tail(tail(tail(bs))) === null)))) {
    const w = ((head(bs) & 255n) | (al_wrap(((head(tail(bs)) & 255n) << 8n)) | (al_wrap(((head(tail(tail(bs))) & 255n) << 16n)) | al_wrap(((head(tail(tail(tail(bs)))) & 255n) << 24n)))));
    return xaMachoBlistStrLoop(tail(tail(tail(tail(bs)))), cons(bytesU32(w), blk), al_wrap((nblk + 1n)), done);
  } else {
    return xaMachoBlistStrLoop(tail(bs), cons(bytesByte((head(bs) & 255n)), blk), al_wrap((nblk + 1n)), done);
  }
}

/** Convert raw section bytes (list of ints, vector of ints, or string) into a flat string. */
export function xaMachoBytesStr(bs: unknown): unknown {
  if ((bs === null)) {
    return "";
  } else if (stringp(bs)) {
    return bs;
  } else if (vecp(bs)) {
    return xaMachoBlistStrLoop(xaMachoVecToListLoop(bs, 0n, al_len(bs), null), null, 0n, null);
  } else if (pairp(bs)) {
    return xaMachoBlistStrLoop(bs, null, 0n, null);
  } else {
    throw new Error("xa-obj-macho-emit: section bytes must be list, vec, or string");
  }
}

/** Return a string of n zero bytes (n is a small alignment pad). */
export function xaMachoZerosStr(n: unknown): unknown {
  return xaMachoBlistStrLoop(xaMachoPushZeros(n, null), null, 0n, null);
}

/** Return the 8-byte little-endian encoding of a 64-bit value (two's complement for negative addends). */
export function xaMachoU64Str(v: unknown): unknown {
  if (((v >= -1152921504606846976n) && (v <= 1152921504606846975n))) {
    return bytesU64(v);
  } else {
    const u = ((v < 0n) ? (v + 18446744073709551616n) : v);
    const lo = al_mod(u, 4294967296n);
    const hi = al_mod(al_div((u - lo), 4294967296n), 4294967296n);
    return bytesConcat([bytesU32(lo), bytesU32(hi)]);
  }
}

/** Apply each ascending .data relocation patch to an already flat payload, copying only the gaps and addends. */
// local
function xaMachoPatchDataStr(s: unknown, pos: unknown, pats: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    if ((acc === null)) {
      return s;
    } else {
      return bytesConcat(reverse(cons(al_sub(s, pos, al_len(s)), acc)));
    }
  } else {
    const p = head(pats);
    const off = head(p);
    if ((off < pos)) {
      throw new Error(("xa-obj-macho-emit: overlapping .data relocations at offset " + al_str(off)));
    } else {
      return xaMachoPatchDataStr(s, al_wrap((off + 8n)), tail(pats), cons(xaMachoU64Str(tail(p)), cons(al_sub(s, pos, off), acc)));
    }
  }
}

/** Deduplicate and sort a list of strings in ascending lexicographic order (insertion/merge helper). */
export function xaMachoDedupStrsLoop(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const s = head(xs);
    if (seen.has(s)) {
      return xaMachoDedupStrsLoop(tail(xs), seen, acc);
    } else {
      return xaMachoDedupStrsLoop(tail(xs), mapPut(seen, s, true), cons(s, acc));
    }
  }
}

/** Merge two sorted string lists in ascending order. */
export function xaMachoMergeStrs(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaAppendFast(reverse(acc), b);
  } else if ((b === null)) {
    return xaAppendFast(reverse(acc), a);
  } else if ((xaStrCmp(head(a), head(b)) <= 0n)) {
    return xaMachoMergeStrs(tail(a), b, cons(head(a), acc));
  } else {
    return xaMachoMergeStrs(a, tail(b), cons(head(b), acc));
  }
}

/** Pairwise bottom-up merge pass over a list of sorted string runs. */
export function xaMachoMergeStrRuns(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaMachoMergeStrRuns(tail(tail(runs)), cons(xaMachoMergeStrs(head(runs), head(tail(runs)), null), acc));
  }
}

/** Wrap each element in a singleton run for bottom-up merge sort. */
export function xaMachoWrapRuns(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaMachoWrapRuns(tail(xs), cons([head(xs)], acc));
  }
}

/** Bottom-up merge-sort driver for string runs. */
export function xaMachoSortStrRuns(runs: unknown): unknown {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaMachoSortStrRuns(xaMachoMergeStrRuns(runs, null));
  }
}

/** Sort and deduplicate a list of symbol name strings deterministically. */
export function xaMachoSortDedupStrs(xs: unknown): unknown {
  return xaMachoSortStrRuns(xaMachoWrapRuns(xaMachoDedupStrsLoop(xs, new Map(), null), null));
}

/**
 * Compare two Mach-O relocation pairs (addr . word1) for strict descending r_address order.
 * When addresses match, preserve original relative order (so ADDEND precedes PAGE21/PAGEOFF12).
 */
export function xaMachoMergeRelocs(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaAppendFast(reverse(acc), b);
  } else if ((b === null)) {
    return xaAppendFast(reverse(acc), a);
  } else if ((head(head(a)) >= head(head(b)))) {
    return xaMachoMergeRelocs(tail(a), b, cons(head(a), acc));
  } else {
    return xaMachoMergeRelocs(a, tail(b), cons(head(b), acc));
  }
}

/** Pairwise bottom-up merge pass over sorted relocation runs. */
export function xaMachoMergeRelocRuns(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaMachoMergeRelocRuns(tail(tail(runs)), cons(xaMachoMergeRelocs(head(runs), head(tail(runs)), null), acc));
  }
}

/** Bottom-up merge-sort driver for relocation runs. */
export function xaMachoSortRelocRuns(runs: unknown): unknown {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaMachoSortRelocRuns(xaMachoMergeRelocRuns(runs, null));
  }
}

/** Return true when relocation pairs (r_address . r_word1) are already in non-increasing r_address order. */
export function xaMachoRelocsDescP(xs: unknown, prevK: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((head(head(xs)) > prevK)) {
    return null;
  } else {
    return xaMachoRelocsDescP(tail(xs), head(head(xs)));
  }
}

/** Take all leading relocation entries whose r_address equals k, preserving their original relative order. */
export function xaMachoTakeEqRelocs(xs: unknown, k: unknown, acc: unknown): unknown {
  if (((!(xs === null)) && (head(head(xs)) === k))) {
    return xaMachoTakeEqRelocs(tail(xs), k, cons(head(xs), acc));
  } else {
    return cons(reverse(acc), xs);
  }
}

/** Split relocation entries into maximal stable descending runs (one linear pass on ascending compiler output). */
export function xaMachoRelocRunsLoop(xs: unknown, prevK: unknown, curRun: unknown, runs: unknown): unknown {
  if ((xs === null)) {
    return reverse(((curRun === null) ? runs : cons(curRun, runs)));
  } else {
    const k = head(head(xs));
    const gr = xaMachoTakeEqRelocs(xs, k, null);
    const grp = head(gr);
    const rest = tail(gr);
    if ((curRun === null)) {
      return xaMachoRelocRunsLoop(rest, k, grp, runs);
    } else if ((k > prevK)) {
      return xaMachoRelocRunsLoop(rest, k, xaAppendFast(grp, curRun), runs);
    } else {
      return xaMachoRelocRunsLoop(rest, k, grp, cons(curRun, runs));
    }
  }
}

/**
 * Sort relocation entries (list of (r_address . r_word1)) in descending r_address order,
 * preserving ADDEND-before-target ordering at identical r_address.
 */
export function xaMachoSortRelocsDesc(rels: unknown): unknown {
  if (((rels === null) || (tail(rels) === null))) {
    return rels;
  } else if (al_truthy(xaMachoRelocsDescP(tail(rels), head(head(rels))))) {
    return rels;
  } else {
    return xaMachoSortRelocRuns(xaMachoRelocRunsLoop(rels, 0n, null, null));
  }
}

/** Merge two ascending integer lists, dropping duplicates. */
export function xaMachoMergeIntsAsc(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaAppendFast(reverse(acc), b);
  } else if ((b === null)) {
    return xaAppendFast(reverse(acc), a);
  } else if ((head(a) < head(b))) {
    return xaMachoMergeIntsAsc(tail(a), b, cons(head(a), acc));
  } else if ((head(a) > head(b))) {
    return xaMachoMergeIntsAsc(a, tail(b), cons(head(b), acc));
  } else {
    return xaMachoMergeIntsAsc(tail(a), tail(b), cons(head(a), acc));
  }
}

/** Pairwise bottom-up merge pass over ascending integer runs. */
export function xaMachoMergeIntRuns(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaMachoMergeIntRuns(tail(tail(runs)), cons(xaMachoMergeIntsAsc(head(runs), head(tail(runs)), null), acc));
  }
}

/** Bottom-up merge-sort driver for ascending deduplicated integer lists. */
export function xaMachoSortIntRuns(runs: unknown): unknown {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaMachoSortIntRuns(xaMachoMergeIntRuns(runs, null));
  }
}

/** Sort and deduplicate a list of non-negative integers in strictly ascending order. */
export function xaMachoSortIntsAsc(xs: unknown): unknown {
  return xaMachoSortIntRuns(xaMachoWrapRuns(xs, null));
}

/** Merge two lists of (lo . hi) span pairs sorted ascending by lo. */
export function xaMachoMergeSpansAsc(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaAppendFast(reverse(acc), b);
  } else if ((b === null)) {
    return xaAppendFast(reverse(acc), a);
  } else if ((head(head(a)) <= head(head(b)))) {
    return xaMachoMergeSpansAsc(tail(a), b, cons(head(a), acc));
  } else {
    return xaMachoMergeSpansAsc(a, tail(b), cons(head(b), acc));
  }
}

/** Pairwise bottom-up merge pass over sorted span runs. */
export function xaMachoMergeSpanRuns(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaMachoMergeSpanRuns(tail(tail(runs)), cons(xaMachoMergeSpansAsc(head(runs), head(tail(runs)), null), acc));
  }
}

/** Bottom-up merge-sort driver for span runs. */
export function xaMachoSortSpanRuns(runs: unknown): unknown {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaMachoSortSpanRuns(xaMachoMergeSpanRuns(runs, null));
  }
}

/** Sort (lo . hi) span pairs in ascending order of lo. */
export function xaMachoSortSpansAsc(xs: unknown): unknown {
  return xaMachoSortSpanRuns(xaMachoWrapRuns(xs, null));
}

/** Read a little-endian unsigned 32-bit word from flat byte string s at offset off. */
export function xaMachoU32At(s: unknown, off: unknown): unknown {
  return ((al_at(s, off) & 255n) | (al_wrap(((al_at(s, al_wrap((off + 1n))) & 255n) << 8n)) | (al_wrap(((al_at(s, al_wrap((off + 2n))) & 255n) << 16n)) | al_wrap(((al_at(s, al_wrap((off + 3n))) & 255n) << 24n)))));
}

/** Sign-extend an unsigned bitfield v given sign-bit = 2^(bits-1) and mod-val = 2^bits. */
export function xaMachoSext(v: unknown, signBit: unknown, modVal: unknown): unknown {
  if ((v >= signBit)) {
    return al_wrap((v - modVal));
  } else {
    return v;
  }
}

/** Return true if AArch64 instruction word w cannot fall through (zero pad, RET, B, BR, BRK). */
export function xaMachoA64TermP(w: unknown): unknown {
  return (
    al_bool((w === 0n)) ||
    (
      al_bool(((w & 4294966303n) === 3596550144n)) ||
      (
        al_bool(((w & 4227858432n) === 335544320n)) ||
        (al_bool(((w & 4294966303n) === 3592355840n)) || al_bool(((w & 4292870175n) === 3558866944n)))
      )
    )
  );
}

/** Binary search loop for exact integer x in strictly ascending i64-vec v over inclusive [lo, hi]. */
export function xaMachoI64vHasLoop(v: unknown, x: unknown, lo: unknown, hi: unknown): unknown {
  if ((lo > hi)) {
    return null;
  } else {
    const mid = (al_wrap((lo + hi)) >> 1n);
    const mv = al_vec_ref(v, mid);
    if ((mv === x)) {
      return true;
    } else if ((mv < x)) {
      return xaMachoI64vHasLoop(v, x, al_wrap((mid + 1n)), hi);
    } else {
      return xaMachoI64vHasLoop(v, x, lo, al_wrap((mid - 1n)));
    }
  }
}

/** Return true if strictly ascending i64-vec v contains integer x. */
export function xaMachoI64vHasP(v: unknown, x: unknown): unknown {
  const n = al_len(v);
  if ((n <= 0n)) {
    return null;
  } else {
    return xaMachoI64vHasLoop(v, x, 0n, al_wrap((n - 1n)));
  }
}

/** Binary search loop for the largest element <= x in strictly ascending i64-vec v, or best if none. */
export function xaMachoI64vFloorLoop(v: unknown, x: unknown, lo: unknown, hi: unknown, best: unknown): unknown {
  if ((lo > hi)) {
    return best;
  } else {
    const mid = (al_wrap((lo + hi)) >> 1n);
    const mv = al_vec_ref(v, mid);
    if ((mv <= x)) {
      return xaMachoI64vFloorLoop(v, x, al_wrap((mid + 1n)), hi, mv);
    } else {
      return xaMachoI64vFloorLoop(v, x, lo, al_wrap((mid - 1n)), best);
    }
  }
}

/** Return the largest element <= x in strictly ascending i64-vec v, or -1 if v is empty or all elements > x. */
export function xaMachoI64vFloor(v: unknown, x: unknown): unknown {
  const n = al_len(v);
  if ((n <= 0n)) {
    return -1n;
  } else {
    return xaMachoI64vFloorLoop(v, x, 0n, al_wrap((n - 1n)), -1n);
  }
}

/** Collect all explicit .text relocation byte offsets into a list. */
export function xaMachoCollectTrelOffs(trelocs: unknown, acc: unknown): unknown {
  if ((trelocs === null)) {
    return acc;
  } else {
    return xaMachoCollectTrelOffs(tail(trelocs), cons(xaObjTrOff(head(trelocs)), acc));
  }
}

/** Advance sorted ascending integer list xs past any elements strictly less than pos. */
export function xaMachoAdvInts(xs: unknown, pos: unknown): unknown {
  if ((pairp(xs) && (head(xs) < pos))) {
    return xaMachoAdvInts(tail(xs), pos);
  } else {
    return xs;
  }
}

/** Collect offsets in [0, text-sz) for all text-section symbols in defs. */
export function xaMachoCollectTextCands(defs: unknown, textSz: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    const sec = xaObjSymSec(d);
    const off = xaObjSymOff(d);
    if ((al_eq(sec, sym("text")) && (off >= 0n) && (off < textSz))) {
      return xaMachoCollectTextCands(tail(defs), textSz, cons(off, acc));
    } else {
      return xaMachoCollectTextCands(tail(defs), textSz, acc);
    }
  }
}

/** Record a non-relocatable branch span [min(pos,tgt), max(pos,tgt)] when it crosses [cur-start, cur-next). */
export function xaMachoAddSpan(pos: unknown, tgt: unknown, curStart: unknown, curNext: unknown, spans: unknown): unknown {
  const lo = ((pos < tgt) ? pos : tgt);
  const hi = ((pos > tgt) ? pos : tgt);
  if (((lo < hi) && ((lo < curStart) || (hi >= curNext)))) {
    if ((pairp(spans) && (head(head(spans)) <= lo) && (hi <= tail(head(spans))))) {
      return spans;
    } else {
      return cons(cons(lo, hi), spans);
    }
  } else {
    return spans;
  }
}

/** Decode a non-relocated AArch64 instruction at pos without allocating and record any cross-candidate merge span. */
export function xaMachoScanWordSpan(w: unknown, pos: unknown, end: unknown, curStart: unknown, curNext: unknown, candsVec: unknown, spans: unknown): unknown {
  const op6 = (w & 4227858432n);
  if (((op6 === 335544320n) || (op6 === 2483027968n))) {
    const tgt = al_wrap((pos + al_wrap((xaMachoSext((w & 67108863n), 33554432n, 67108864n) * 4n))));
    if (((tgt >= 0n) && (tgt < end) && (!(al_truthy(xaMachoI64vHasP(candsVec, tgt)))))) {
      return xaMachoAddSpan(pos, tgt, curStart, curNext, spans);
    } else {
      return spans;
    }
  } else if ((((w & 4278190080n) === 1409286144n) ||
    ((w & 2113929216n) === 872415232n) ||
    ((w & 989855744n) === 402653184n))) {
    const tgt = al_wrap((pos + al_wrap((xaMachoSext(((w >> 5n) & 524287n), 262144n, 524288n) * 4n))));
    if (((tgt >= 0n) && (tgt < end))) {
      return xaMachoAddSpan(pos, tgt, curStart, curNext, spans);
    } else {
      return spans;
    }
  } else if (((w & 2113929216n) === 905969664n)) {
    const tgt = al_wrap((pos + al_wrap((xaMachoSext(((w >> 5n) & 16383n), 8192n, 16384n) * 4n))));
    if (((tgt >= 0n) && (tgt < end))) {
      return xaMachoAddSpan(pos, tgt, curStart, curNext, spans);
    } else {
      return spans;
    }
  } else if (((w & 2667577344n) === 268435456n)) {
    const imm21 = (al_wrap((((w >> 5n) & 524287n) << 2n)) | ((w >> 29n) & 3n));
    const tgt = al_wrap((pos + xaMachoSext(imm21, 1048576n, 2097152n)));
    if (((tgt >= 0n) && (tgt < end))) {
      return xaMachoAddSpan(pos, tgt, curStart, curNext, spans);
    } else {
      return spans;
    }
  } else {
    return spans;
  }
}

/** Scan __TEXT,__text in Pass 1 to collect fall-through and cross-candidate non-relocatable merge spans. */
export function xaMachoScanSpans(s: unknown, pos: unknown, end: unknown, remCands: unknown, curStart: unknown, curNext: unknown, remTrels: unknown, candsVec: unknown, prevW: unknown, spans: unknown): unknown {
  if ((al_wrap((pos + 4n)) > end)) {
    return spans;
  } else {
    const hitCand = (pairp(remCands) && al_bool((pos === head(remCands))));
    const spans0 = (
      (al_truthy(hitCand) && (pos > 0n) && (!al_truthy(xaMachoA64TermP(prevW))))
        ? cons(cons(al_wrap((pos - 4n)), pos), spans)
        : spans
    );
    const curStart1 = (al_truthy(hitCand) ? head(remCands) : curStart);
    const rem1 = (al_truthy(hitCand) ? tail(remCands) : remCands);
    const curNext1 = (al_truthy(hitCand) ? (pairp(rem1) ? head(rem1) : end) : curNext);
    const remTr1 = xaMachoAdvInts(remTrels, pos);
    const hasTrel = (pairp(remTr1) && al_bool((head(remTr1) === pos)));
    const remTr2 = (al_truthy(hasTrel) ? tail(remTr1) : remTr1);
    const w = xaMachoU32At(s, pos);
    const spans1 = (
      al_truthy(hasTrel)
        ? spans0
        : xaMachoScanWordSpan(w, pos, end, curStart1, curNext1, candsVec, spans0)
    );
    return xaMachoScanSpans(s, al_wrap((pos + 4n)), end, rem1, curStart1, curNext1, remTr2, candsVec, w, spans1);
  }
}

/** Advance sorted spans whose lo < c and return (remaining-spans . updated-max-hi). */
export function xaMachoAdvSpans(spans: unknown, c: unknown, maxHi: unknown): unknown {
  if ((pairp(spans) && (head(head(spans)) < c))) {
    const hi = tail(head(spans));
    return xaMachoAdvSpans(tail(spans), c, ((hi > maxHi) ? hi : maxHi));
  } else {
    return cons(spans, maxHi);
  }
}

/** Sweep sorted candidate offsets against sorted merge spans to produce ascending atom root offsets. */
export function xaMachoSweepRoots(cands: unknown, spans: unknown, maxHi: unknown, rootsAcc: unknown): unknown {
  if ((cands === null)) {
    return reverse(rootsAcc);
  } else {
    const c = head(cands);
    const adv = xaMachoAdvSpans(spans, c, maxHi);
    const sp1 = head(adv);
    const mh1 = tail(adv);
    if (((c === 0n) || (c > mh1))) {
      return xaMachoSweepRoots(tail(cands), sp1, mh1, cons(c, rootsAcc));
    } else {
      return xaMachoSweepRoots(tail(cands), sp1, mh1, rootsAcc);
    }
  }
}

/** Decrement root index idx in strictly ascending roots-vec so roots-vec[idx] is the owning root for pos. */
export function xaMachoDecRootIdx(rootsVec: unknown, idx: unknown, pos: unknown): unknown {
  if (((idx > 0n) && (al_vec_ref(rootsVec, idx) > pos))) {
    return xaMachoDecRootIdx(rootsVec, al_wrap((idx - 1n)), pos);
  } else {
    return idx;
  }
}

/** Emit all descending relocations in rem-tr with r_address >= pos into bounded 512-entry string blocks. */
export function xaMachoDrainTrelsGe(remTr: unknown, pos: unknown, hasEq: unknown, nTrel: unknown, rblk: unknown, rnblk: unknown, rdone: unknown): unknown {
  if (((remTr === null) || (head(head(remTr)) < pos))) {
    return [remTr, hasEq, nTrel, rblk, rnblk, rdone];
  } else if ((rnblk >= 512n)) {
    return xaMachoDrainTrelsGe(remTr, pos, hasEq, nTrel, null, 0n, xaMachoCloseBlk(rblk, rdone));
  } else {
    const r = head(remTr);
    const ra = head(r);
    const rblk1 = cons(bytesU32((tail(r) & 4294967295n)), cons(bytesU32((ra & 4294967295n)), rblk));
    return xaMachoDrainTrelsGe(tail(remTr), pos, (al_truthy(hasEq) ? hasEq : al_bool((ra === pos))), al_wrap((nTrel + 1n)), rblk1, al_wrap((rnblk + 1n)), rdone);
  }
}

/** Flush an ascending-order text patch block onto the ascending-order done list when non-empty. */
// local
function xaMachoCloseTblk(tblk: unknown, tdone: unknown): unknown {
  if ((tblk === null)) {
    return tdone;
  } else {
    return cons(bytesConcat(tblk), tdone);
  }
}

/**
 * Stream __TEXT,__text backwards in Pass 2 (when >1 atom root), patching cross-atom B/BL words and merging
 * BRANCH26 relocations directly with descending trel-base into flat string chunks (zero intermediate reloc/patch lists).
 */
export function xaMachoStreamB26Back(s: unknown, pos: unknown, end: unknown, remTr: unknown, rootsVec: unknown, ridx: unknown, candsVec: unknown, offSym: unknown, nextEnd: unknown, tblk: unknown, tnblk: unknown, tdone: unknown, nTrel: unknown, rblk: unknown, rnblk: unknown, rdone: unknown): unknown {
  if ((pos < 0n)) {
    const dr = xaMachoDrainTrelsGe(remTr, -1n, null, nTrel, rblk, rnblk, rdone);
    const nt1 = nth(2n, dr);
    const trelStr = xaMachoJoinDone(xaMachoCloseBlk(nth(3n, dr), nth(5n, dr)));
    const textStr2 = (
      (nextEnd === end)
        ? s
        : bytesConcat(xaMachoCloseTblk(cons(al_sub(s, 0n, nextEnd), tblk), tdone))
    );
    return [textStr2, nt1, trelStr];
  } else {
    const dr = xaMachoDrainTrelsGe(remTr, pos, null, nTrel, rblk, rnblk, rdone);
    const remTr1 = nth(0n, dr);
    const hasTrel = nth(1n, dr);
    const nt1 = nth(2n, dr);
    const rblk1 = nth(3n, dr);
    const rnblk1 = nth(4n, dr);
    const rdone1 = nth(5n, dr);
    const ridx1 = xaMachoDecRootIdx(rootsVec, ridx, pos);
    if (al_truthy(hasTrel)) {
      return xaMachoStreamB26Back(s, al_wrap((pos - 4n)), end, remTr1, rootsVec, ridx1, candsVec, offSym, nextEnd, tblk, tnblk, tdone, nt1, rblk1, rnblk1, rdone1);
    } else {
      const w = xaMachoU32At(s, pos);
      const op6 = (w & 4227858432n);
      if (((op6 === 335544320n) || (op6 === 2483027968n))) {
        const tgt = al_wrap((pos + al_wrap((xaMachoSext((w & 67108863n), 33554432n, 67108864n) * 4n))));
        if (((tgt >= 0n) && (tgt < end) && al_truthy(xaMachoI64vHasP(candsVec, tgt)))) {
          const srcRoot = al_vec_ref(rootsVec, ridx1);
          const dstRoot = xaMachoI64vFloor(rootsVec, tgt);
          if (((dstRoot < 0n) || (srcRoot === dstRoot))) {
            return xaMachoStreamB26Back(s, al_wrap((pos - 4n)), end, remTr1, rootsVec, ridx1, candsVec, offSym, nextEnd, tblk, tnblk, tdone, nt1, rblk1, rnblk1, rdone1);
          } else {
            const sidx = (offSym.get(tgt) ?? null);
            const w0 = ((op6 === 2483027968n) ? 2483027968n : 335544320n);
            const w1 = xaMachoRelocWord1(sidx, 1n, 2n, 1n, 2n);
            const tdone1 = ((tnblk >= 1024n) ? xaMachoCloseTblk(tblk, tdone) : tdone);
            const tblk0 = ((tnblk >= 1024n) ? null : tblk);
            const tnblk0 = ((tnblk >= 1024n) ? 0n : tnblk);
            const tblk1 = cons(bytesU32(w0), cons(al_sub(s, al_wrap((pos + 4n)), nextEnd), tblk0));
            const rdone2 = ((rnblk1 >= 512n) ? xaMachoCloseBlk(rblk1, rdone1) : rdone1);
            const rblk0 = ((rnblk1 >= 512n) ? null : rblk1);
            const rnblk0 = ((rnblk1 >= 512n) ? 0n : rnblk1);
            const rblk2 = cons(bytesU32((w1 & 4294967295n)), cons(bytesU32((pos & 4294967295n)), rblk0));
            return xaMachoStreamB26Back(s, al_wrap((pos - 4n)), end, remTr1, rootsVec, ridx1, candsVec, offSym, pos, tblk1, al_wrap((tnblk0 + 1n)), tdone1, al_wrap((nt1 + 1n)), rblk2, al_wrap((rnblk0 + 1n)), rdone2);
          }
        } else {
          return xaMachoStreamB26Back(s, al_wrap((pos - 4n)), end, remTr1, rootsVec, ridx1, candsVec, offSym, nextEnd, tblk, tnblk, tdone, nt1, rblk1, rnblk1, rdone1);
        }
      } else {
        return xaMachoStreamB26Back(s, al_wrap((pos - 4n)), end, remTr1, rootsVec, ridx1, candsVec, offSym, nextEnd, tblk, tnblk, tdone, nt1, rblk1, rnblk1, rdone1);
      }
    }
  }
}

/** Return true if any text-section symbol definition has a non-4-byte-aligned offset. */
export function xaMachoHasUnalignedTextP(defs: unknown): unknown {
  if ((defs === null)) {
    return null;
  } else if ((al_eq(xaObjSymSec(head(defs)), sym("text")) && (!((xaObjSymOff(head(defs)) & 3n) === 0n)))) {
    return true;
  } else {
    return xaMachoHasUnalignedTextP(tail(defs));
  }
}

/**
 * Analyze __TEXT,__text to compute safe MH_SUBSECTIONS_VIA_SYMBOLS atom roots as flat i64-vecs (zero HAMT churn).
 * Fails closed to root 0 only (with no BRANCH26 synthesis) if __text size or any text symbol is not 4-byte aligned.
 */
export function xaMachoAnalyzeText(textStr: unknown, textSz: unknown, locals: unknown, globals: unknown, trelocs: unknown): unknown {
  if ((textSz <= 0n)) {
    return cons([...null], [...null]);
  } else if (((!((textSz & 3n) === 0n)) ||
    al_truthy(xaMachoHasUnalignedTextP(locals)) ||
    al_truthy(xaMachoHasUnalignedTextP(globals)))) {
    return cons([...[0n]], [...null]);
  } else {
    const c0 = xaMachoCollectTextCands(locals, textSz, xaMachoCollectTextCands(globals, textSz, [0n]));
    const cands = xaMachoSortIntsAsc(c0);
    const candsVec = [...cands];
    const trelOffs = xaMachoSortIntsAsc(xaMachoCollectTrelOffs(trelocs, null));
    const cNext = (pairp(tail(cands)) ? head(tail(cands)) : textSz);
    const spans0 = xaMachoScanSpans(textStr, 0n, textSz, tail(cands), 0n, cNext, trelOffs, candsVec, 0n, null);
    const spans = xaMachoSortSpansAsc(spans0);
    const roots = xaMachoSweepRoots(cands, spans, -1n, null);
    return cons([...roots], candsVec);
  }
}

/** Encode a (section-ordinal, section-offset) pair into a unique non-negative integer key. */
export function xaMachoPosKey(ord: unknown, off: unknown): unknown {
  return al_wrap((al_wrap((off << 2n)) + ord));
}

/** Scan symbol definitions to record which sections have symbols, whether offset 0 is defined, and global positions. */
export function xaMachoScanSymDefs(defs: unknown, isGlob: unknown, gpos: unknown, hasSym: unknown, hasZero: unknown): unknown {
  if ((defs === null)) {
    return [gpos, hasSym, hasZero];
  } else {
    const d = head(defs);
    const ord = xaMachoSecOrd(xaObjSymSec(d));
    const off = xaObjSymOff(d);
    const gpos1 = (al_truthy(isGlob) ? mapPut(gpos, xaMachoPosKey(ord, off), true) : gpos);
    const hs1 = mapPut(hasSym, ord, true);
    const hz1 = ((off === 0n) ? mapPut(hasZero, ord, true) : hasZero);
    return xaMachoScanSymDefs(tail(defs), isGlob, gpos1, hs1, hz1);
  }
}

/** Return true if (ord, off) is an independent atom start under MH_SUBSECTIONS_VIA_SYMBOLS. */
export function xaMachoAtomRootP(ord: unknown, off: unknown, rootsVec: unknown, textSz: unknown): unknown {
  if ((ord === 1n)) {
    if ((textSz === 0n)) {
      return al_bool((off === 0n));
    } else {
      return xaMachoI64vHasP(rootsVec, off);
    }
  } else {
    return al_bool((off === 0n));
  }
}

/** Synthesize offset-0 local anchor symbols for non-empty sections that have symbols only at off > 0. */
export function xaMachoAddAnchors(ord: unknown, idx: unknown, dataAddr: unknown, bssAddr: unknown, secSzs: unknown, hasSym: unknown, hasZero: unknown, needB26: unknown, primUsed: unknown, offSym: unknown, symsAcc: unknown): unknown {
  if ((ord > 3n)) {
    return [idx, primUsed, offSym, symsAcc];
  } else {
    const sz = xaMachoSecSize(ord, secSzs);
    if (((sz > 0n) && hasSym.has(ord) && (!hasZero.has(ord)))) {
      const val = xaMachoSecBase(ord, dataAddr, bssAddr);
      const mname = ("l_xa_" + al_str(idx));
      const pk = xaMachoPosKey(ord, 0n);
      const os1 = ((al_truthy(needB26) && (ord === 1n)) ? mapPut(offSym, 0n, idx) : offSym);
      return xaMachoAddAnchors(al_wrap((ord + 1n)), al_wrap((idx + 1n)), dataAddr, bssAddr, secSzs, hasSym, hasZero, needB26, mapPut(primUsed, pk, true), os1, cons([mname, 14n, ord, 0n, val], symsAcc));
    } else {
      return xaMachoAddAnchors(al_wrap((ord + 1n)), idx, dataAddr, bssAddr, secSzs, hasSym, hasZero, needB26, primUsed, offSym, symsAcc);
    }
  }
}

/** Return the byte size of the Mach-O section identified by ordinal (1=.text, 2=.data, 3=.bss). */
export function xaMachoSecSize(ord: unknown, secSzs: unknown): unknown {
  if ((ord === 1n)) {
    return nth(0n, secSzs);
  } else if ((ord === 2n)) {
    return nth(1n, secSzs);
  } else {
    return nth(2n, secSzs);
  }
}

/**
 * Build local N_SECT symbol entries, name -> (sym-idx sec-ord off) map, and text offset -> sym-idx map,
 * marking non-root or shadowed local symbols with N_ALT_ENTRY (0x0200) for MH_SUBSECTIONS_VIA_SYMBOLS safety.
 */
export function xaMachoBuildLocals(locals: unknown, idx: unknown, dataAddr: unknown, bssAddr: unknown, secSzs: unknown, rootsVec: unknown, needB26: unknown, gpos: unknown, primUsed: unknown, offSym: unknown, locMap: unknown, symsAcc: unknown): unknown {
  if ((locals === null)) {
    return [idx, locMap, primUsed, offSym, reverse(symsAcc)];
  } else {
    const d = head(locals);
    const nm = xaObjSymName(d);
    const sec = xaObjSymSec(d);
    const off = xaObjSymOff(d);
    const ord = xaMachoSecOrd(sec);
    const secSz = xaMachoSecSize(ord, secSzs);
    const val = al_wrap((xaMachoSecBase(ord, dataAddr, bssAddr) + off));
    const mname = ("l_xa_" + al_str(idx));
    const pk = xaMachoPosKey(ord, off);
    const isPrim = (
      al_truthy(xaMachoAtomRootP(ord, off, rootsVec, nth(0n, secSzs)))
        ? (al_bool((!gpos.has(pk))) && al_bool((!primUsed.has(pk))))
        : null
    );
    const ndesc = (al_truthy(isPrim) ? 0n : 512n);
    const pu1 = (al_truthy(isPrim) ? mapPut(primUsed, pk, true) : primUsed);
    const os1 = ((al_truthy(needB26) && (ord === 1n) && (!offSym.has(off))) ? mapPut(offSym, off, idx) : offSym);
    if (((off < 0n) || (off > secSz))) {
      throw new Error(("xa-obj-macho-emit: local symbol offset out of bounds: " + al_str(nm)));
    } else if (locMap.has(nm)) {
      throw new Error(("xa-obj-macho-emit: duplicate local symbol: " + al_str(nm)));
    } else {
      return xaMachoBuildLocals(tail(locals), al_wrap((idx + 1n)), dataAddr, bssAddr, secSzs, rootsVec, needB26, gpos, pu1, os1, mapPut(locMap, nm, [idx, ord, off]), cons([mname, 14n, ord, ndesc, val], symsAcc));
    }
  }
}

/**
 * Build external defined N_SECT|N_EXT symbol entries (with leading '_') and reject duplicate global symbols,
 * marking non-root or duplicate-offset global symbols with N_ALT_ENTRY (0x0200).
 */
export function xaMachoBuildGlobals(globals: unknown, idx: unknown, dataAddr: unknown, bssAddr: unknown, secSzs: unknown, rootsVec: unknown, needB26: unknown, primUsed: unknown, offSym: unknown, globSeen: unknown, symsAcc: unknown): unknown {
  if ((globals === null)) {
    return [idx, globSeen, offSym, reverse(symsAcc)];
  } else {
    const d = head(globals);
    const nm = xaObjSymName(d);
    const sec = xaObjSymSec(d);
    const off = xaObjSymOff(d);
    const ord = xaMachoSecOrd(sec);
    const secSz = xaMachoSecSize(ord, secSzs);
    const val = al_wrap((xaMachoSecBase(ord, dataAddr, bssAddr) + off));
    const mname = ("_" + nm);
    const pk = xaMachoPosKey(ord, off);
    const isPrim = (
      al_truthy(xaMachoAtomRootP(ord, off, rootsVec, nth(0n, secSzs)))
        ? al_bool((!primUsed.has(pk)))
        : null
    );
    const ndesc = (al_truthy(isPrim) ? 0n : 512n);
    const pu1 = (al_truthy(isPrim) ? mapPut(primUsed, pk, true) : primUsed);
    const os1 = (
      (al_truthy(needB26) && (ord === 1n) && (al_truthy(isPrim) || (!offSym.has(off))))
        ? mapPut(offSym, off, idx)
        : offSym
    );
    if (((off < 0n) || (off > secSz))) {
      throw new Error(("xa-obj-macho-emit: global symbol offset out of bounds: " + al_str(nm)));
    } else if (globSeen.has(nm)) {
      throw new Error(("xa-obj-macho-emit: duplicate global symbol: " + al_str(nm)));
    } else {
      return xaMachoBuildGlobals(tail(globals), al_wrap((idx + 1n)), dataAddr, bssAddr, secSzs, rootsVec, needB26, pu1, os1, mapPut(globSeen, nm, idx), cons([mname, 15n, ord, ndesc, val], symsAcc));
    }
  }
}

/** Build undefined external N_UNDF|N_EXT symbol entries (with leading '_') and name -> sym-idx map. */
export function xaMachoBuildExts(exts: unknown, idx: unknown, globSeen: unknown, extMap: unknown, symsAcc: unknown): unknown {
  if ((exts === null)) {
    return [idx, extMap, reverse(symsAcc)];
  } else {
    const nm = head(exts);
    const mname = ("_" + nm);
    if (globSeen.has(nm)) {
      throw new Error(("xa-obj-macho-emit: external symbol collides with defined global: " + al_str(nm)));
    } else {
      return xaMachoBuildExts(tail(exts), al_wrap((idx + 1n)), globSeen, mapPut(extMap, nm, idx), cons([mname, 1n, 0n, 0n, 0n], symsAcc));
    }
  }
}

/** Pack the second 32-bit word of a Mach-O relocation_info entry, failing closed on 24-bit symbol/addend overflow. */
export function xaMachoRelocWord1(symnum: unknown, pcrel: unknown, rlen: unknown, ext: unknown, rtype: unknown): unknown {
  if (((symnum < 0n) || (symnum > 16777215n))) {
    throw new Error(("xa-obj-macho-emit: relocation symbol/addend out of 24-bit range: " + al_str(symnum)));
  } else {
    return ((symnum & 16777215n) | (al_wrap(((pcrel & 1n) << 24n)) | (al_wrap(((rlen & 3n) << 25n)) | (al_wrap(((ext & 1n) << 27n)) | al_wrap(((rtype & 15n) << 28n))))));
  }
}

/** Validate that a signed addend fits in ARM64_RELOC_ADDEND's 24-bit signed field [-8388608, 8388607]. */
export function xaMachoChkAddend24(addend: unknown, symName: unknown): unknown {
  if (((addend >= -8388608n) && (addend <= 8388607n))) {
    return (addend & 16777215n);
  } else {
    throw new Error(("xa-obj-macho-emit: ARM64_RELOC_ADDEND out of 24-bit signed range (" + al_str(addend) + ") for symbol " + al_str(symName)));
  }
}

/** Resolve a relocation target (sym-kind, sym-name) to (sym-idx . base-off), failing closed if missing. */
export function xaMachoResolveTarget(skind: unknown, sname: unknown, locMap: unknown, extMap: unknown): unknown {
  if (al_eq(skind, sym("ext"))) {
    const eidx = (extMap.get(sname) ?? null);
    if ((eidx === null)) {
      throw new Error(("xa-obj-macho-emit: missing external symbol in ext-syms: " + al_str(sname)));
    } else {
      return cons(eidx, 0n);
    }
  } else if ((al_eq(skind, sym("text")) || al_eq(skind, sym("data")) || al_eq(skind, sym("bss")))) {
    const linfo = (locMap.get(sname) ?? null);
    if ((linfo === null)) {
      throw new Error(("xa-obj-macho-emit: internal reloc target missing from local-defs: " + al_str(sname)));
    } else {
      const wantOrd = xaMachoSecOrd(skind);
      if ((!(nth(1n, linfo) === wantOrd))) {
        throw new Error(("xa-obj-macho-emit: local symbol section mismatch for " + al_str(sname)));
      } else {
        return cons(nth(0n, linfo), nth(2n, linfo));
      }
    }
  } else {
    throw new Error(("xa-obj-macho-emit: invalid relocation sym-kind: " + al_str(skind)));
  }
}

/** Encode all .text relocations into Mach-O relocation_info pairs, validating ranges and alignments. */
export function xaMachoEncodeTrelocs(trelocs: unknown, textSz: unknown, locMap: unknown, extMap: unknown, acc: unknown): unknown {
  if ((trelocs === null)) {
    return xaMachoSortRelocsDesc(reverse(acc));
  } else {
    const r = head(trelocs);
    const off = xaObjTrOff(r);
    const kind = xaObjTrKind(r);
    const skind = xaObjTrSkind(r);
    const sname = xaObjTrSname(r);
    const addend = xaObjTrAddend(r);
    if (((off < 0n) || ((off + 4n) > textSz) || (!((off & 3n) === 0n)))) {
      throw new Error(("xa-obj-macho-emit: invalid .text reloc offset " + al_str(off) + " for " + al_str(sname)));
    } else {
      const tgt = xaMachoResolveTarget(skind, sname, locMap, extMap);
      const sidx = head(tgt);
      const baseOff = tail(tgt);
      if ((al_eq(kind, sym("a64-call26")) || al_eq(kind, sym("a64-jump26")))) {
        if ((!(addend === 0n))) {
          throw new Error(("xa-obj-macho-emit: non-zero addend on branch26 for " + al_str(sname)));
        } else {
          const w1 = xaMachoRelocWord1(sidx, 1n, 2n, 1n, 2n);
          return xaMachoEncodeTrelocs(tail(trelocs), textSz, locMap, extMap, cons(cons(off, w1), acc));
        }
      } else if (al_eq(kind, sym("a64-adrp"))) {
        const wPg = xaMachoRelocWord1(sidx, 1n, 2n, 1n, 3n);
        const acc1 = (
          (addend === 0n)
            ? acc
            : (() => {
              const a24 = xaMachoChkAddend24(addend, sname);
              return cons(cons(off, xaMachoRelocWord1(a24, 0n, 2n, 0n, 10n)), acc);
            })()
        );
        return xaMachoEncodeTrelocs(tail(trelocs), textSz, locMap, extMap, cons(cons(off, wPg), acc1));
      } else if ((al_eq(kind, sym("a64-add-lo12")) ||
        al_eq(kind, sym("a64-ldst64-lo12")) ||
        al_eq(kind, sym("a64-ldst32-lo12")) ||
        al_eq(kind, sym("a64-ldst16-lo12")) ||
        al_eq(kind, sym("a64-ldst8-lo12")))) {
        const effOff = (baseOff + addend);
        const _al = (al_eq(kind, sym("a64-ldst64-lo12")) ? (
          ((effOff & 7n) === 0n)
            ? true
            : (() => { throw new Error(("xa-obj-macho-emit: unaligned ldst64-lo12 for " + al_str(sname))); })()
        ) : (al_eq(kind, sym("a64-ldst32-lo12")) ? (
          ((effOff & 3n) === 0n)
            ? true
            : (() => { throw new Error(("xa-obj-macho-emit: unaligned ldst32-lo12 for " + al_str(sname))); })()
        ) : (al_eq(kind, sym("a64-ldst16-lo12")) ? (
          ((effOff & 1n) === 0n)
            ? true
            : (() => { throw new Error(("xa-obj-macho-emit: unaligned ldst16-lo12 for " + al_str(sname))); })()
        ) : true)));
        const wLo = xaMachoRelocWord1(sidx, 0n, 2n, 1n, 4n);
        const acc1 = (
          (addend === 0n)
            ? acc
            : (() => {
              const a24 = xaMachoChkAddend24(addend, sname);
              return cons(cons(off, xaMachoRelocWord1(a24, 0n, 2n, 0n, 10n)), acc);
            })()
        );
        return xaMachoEncodeTrelocs(tail(trelocs), textSz, locMap, extMap, cons(cons(off, wLo), acc1));
      } else {
        throw new Error(("xa-obj-macho-emit: unsupported AArch64 text reloc kind: " + al_str(kind)));
      }
    }
  }
}

/**
 * Encode all .data 64-bit pointer relocations into ARM64_RELOC_UNSIGNED pairs and collect (off . addend) patches;
 * returns (ascending-patches . descending-relocs).
 */
export function xaMachoEncodeDrelocs(drelocs: unknown, dataSz: unknown, locMap: unknown, extMap: unknown, pm: unknown, acc: unknown): unknown {
  if ((drelocs === null)) {
    return cons(reverse(xaMachoSortRelocsDesc(reverse(pm))), xaMachoSortRelocsDesc(reverse(acc)));
  } else {
    const r = head(drelocs);
    const off = xaObjDrOff(r);
    const skind = xaObjDrSkind(r);
    const sname = xaObjDrSname(r);
    const addend = xaObjDrAddend(r);
    if (((off < 0n) || ((off + 8n) > dataSz))) {
      throw new Error(("xa-obj-macho-emit: invalid .data reloc offset " + al_str(off) + " for " + al_str(sname)));
    } else {
      const tgt = xaMachoResolveTarget(skind, sname, locMap, extMap);
      const sidx = head(tgt);
      const pm1 = cons(cons(off, addend), pm);
      const w1 = xaMachoRelocWord1(sidx, 0n, 3n, 1n, 0n);
      return xaMachoEncodeDrelocs(tail(drelocs), dataSz, locMap, extMap, pm1, cons(cons(off, w1), acc));
    }
  }
}

/**
 * Build the NUL-terminated string table and assign n_strx offsets to each symbol record (name n_type n_sect n_desc n_value).
 * str-acc is a reversed list of chunk strings; returns (size flat-string nlists).
 */
export function xaMachoBuildStrtab(syms: unknown, curOff: unknown, strAcc: unknown, nlistAcc: unknown): unknown {
  if ((syms === null)) {
    const pad = al_wrap((xaMachoAlignUp(curOff, 8n) - curOff));
    const strAcc2 = cons(xaMachoZerosStr(pad), strAcc);
    return [al_wrap((curOff + pad)), bytesConcat(reverse(strAcc2)), reverse(nlistAcc)];
  } else {
    const s = head(syms);
    const nm = nth(0n, s);
    const _nchk = (
      al_truthy(xaObjSymNameValidP(nm))
        ? true
        : (() => { throw new Error("xa-obj-macho-emit: symbol name must be non-empty and contain no NUL bytes"); })()
    );
    const nty = nth(1n, s);
    const nsec = nth(2n, s);
    const ndesc = nth(3n, s);
    const nval = nth(4n, s);
    const slen = al_wrap((al_len(nm) + 1n));
    const strAcc1 = cons(bytesByte(0n), cons(nm, strAcc));
    return xaMachoBuildStrtab(tail(syms), al_wrap((curOff + slen)), strAcc1, cons([curOff, nty, nsec, ndesc, nval], nlistAcc));
  }
}

/** Push an 80-byte Mach-O section_64 header onto the reversed byte accumulator. */
export function xaMachoPushSect64(sectname: unknown, segname: unknown, addr: unknown, sz: unknown, off: unknown, align: unknown, reloff: unknown, nreloc: unknown, flags: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaMachoPushFixedStr(sectname, 16n, __th_1);
  const __th_3 = xaMachoPushFixedStr(segname, 16n, __th_2);
  const __th_4 = xaMachoPushU64(addr, __th_3);
  const __th_5 = xaMachoPushU64(sz, __th_4);
  const __th_6 = xaMachoPushU32(off, __th_5);
  const __th_7 = xaMachoPushU32(align, __th_6);
  const __th_8 = xaMachoPushU32(reloff, __th_7);
  const __th_9 = xaMachoPushU32(nreloc, __th_8);
  const __th_10 = xaMachoPushU32(flags, __th_9);
  const __th_11 = xaMachoPushU32(0n, __th_10);
  const __th_12 = xaMachoPushU32(0n, __th_11);
  return xaMachoPushU32(0n, __th_12);
}

/** Encode Mach-O relocation_info (r_address . r_word1) pairs as a flat string in bounded 512-entry blocks. */
export function xaMachoRelocsStrLoop(rels: unknown, blk: unknown, nblk: unknown, done: unknown): unknown {
  if ((rels === null)) {
    return xaMachoJoinDone(xaMachoCloseBlk(blk, done));
  } else if ((nblk >= 512n)) {
    return xaMachoRelocsStrLoop(rels, null, 0n, xaMachoCloseBlk(blk, done));
  } else {
    const r = head(rels);
    return xaMachoRelocsStrLoop(tail(rels), cons(bytesU32((tail(r) & 4294967295n)), cons(bytesU32((head(r) & 4294967295n)), blk)), al_wrap((nblk + 1n)), done);
  }
}

/** Encode nlist_64 records (n_strx n_type n_sect n_desc n_value) as a flat string in bounded 512-entry blocks. */
export function xaMachoNlistsStrLoop(nlists: unknown, blk: unknown, nblk: unknown, done: unknown): unknown {
  if ((nlists === null)) {
    return xaMachoJoinDone(xaMachoCloseBlk(blk, done));
  } else if ((nblk >= 512n)) {
    return xaMachoNlistsStrLoop(nlists, null, 0n, xaMachoCloseBlk(blk, done));
  } else {
    const nl = head(nlists);
    const ndesc = nth(3n, nl);
    return xaMachoNlistsStrLoop(tail(nlists), cons(
      xaMachoU64Str(nth(4n, nl)),
      cons(
        bytesByte(((ndesc >> 8n) & 255n)),
        cons(
          bytesByte((ndesc & 255n)),
          cons(
            bytesByte((nth(2n, nl) & 255n)),
            cons(bytesByte((nth(1n, nl) & 255n)), cons(bytesU32((nth(0n, nl) & 4294967295n)), blk))
          )
        )
      )
    ), al_wrap((nblk + 1n)), done);
  }
}

/**
 * Emit the Mach-O 64-bit header, load commands (with MH_SUBSECTIONS_VIA_SYMBOLS), and 8-byte pad: 480 bytes, or 560
 * when `leaf` is `#(addr size off)` of the Wave 4A-1 `__ALIEN,__leaf` metadata section (a fourth `section_64` after
 * `__bss`, `S_REGULAR | S_ATTR_DEBUG`, alignment 2^2, no relocations; Section 6.3).
 */
export function xaMachoBuildHeader(plat: unknown, minos: unknown, sdk: unknown, textSz: unknown, dataAddr: unknown, dataSz: unknown, dataOff: unknown, bssAddr: unknown, bssSz: unknown, vmsize: unknown, filesize: unknown, trelOff: unknown, nTrel: unknown, drelOff: unknown, nDrel: unknown, symOff: unknown, nsyms: unknown, strOff: unknown, strSz: unknown, nLoc: unknown, nExtdef: unknown, afterGlob: unknown, nUndef: unknown, leaf: unknown): unknown {
  const fo = ((leaf === null) ? 480n : 560n);
  const a0 = (() => {
    const __th_1 = null;
    const __th_2 = xaMachoPushU32(4277009103n, __th_1);
    const __th_3 = xaMachoPushU32(16777228n, __th_2);
    const __th_4 = xaMachoPushU32(0n, __th_3);
    const __th_5 = xaMachoPushU32(1n, __th_4);
    const __th_6 = xaMachoPushU32(4n, __th_5);
    const __th_7 = xaMachoPushU32(al_wrap((fo - 40n)), __th_6);
    const __th_8 = xaMachoPushU32(8192n, __th_7);
    return xaMachoPushU32(0n, __th_8);
  })();
  const a1 = (() => {
    const __th_1 = a0;
    const __th_2 = xaMachoPushU32(25n, __th_1);
    const __th_3 = xaMachoPushU32(al_wrap((fo - 168n)), __th_2);
    const __th_4 = xaMachoPushFixedStr("", 16n, __th_3);
    const __th_5 = xaMachoPushU64(0n, __th_4);
    const __th_6 = xaMachoPushU64(vmsize, __th_5);
    const __th_7 = xaMachoPushU64(fo, __th_6);
    const __th_8 = xaMachoPushU64(filesize, __th_7);
    const __th_9 = xaMachoPushU32(7n, __th_8);
    const __th_10 = xaMachoPushU32(7n, __th_9);
    const __th_11 = xaMachoPushU32(((leaf === null) ? 3n : 4n), __th_10);
    return xaMachoPushU32(0n, __th_11);
  })();
  const a2b = (() => {
    const __th_1 = a1;
    const __th_2 = xaMachoPushSect64("__text", "__TEXT", 0n, textSz, fo, 4n, trelOff, nTrel, 2147484672n, __th_1);
    const __th_3 = xaMachoPushSect64("__data", "__DATA", dataAddr, dataSz, dataOff, 4n, drelOff, nDrel, 0n, __th_2);
    return xaMachoPushSect64("__bss", "__DATA", bssAddr, bssSz, 0n, 4n, 0n, 0n, 1n, __th_3);
  })();
  const a2 = (
    (leaf === null)
      ? a2b
      : xaMachoPushSect64("__leaf", "__ALIEN", al_at(leaf, 0n), al_at(leaf, 1n), al_at(leaf, 2n), 2n, 0n, 0n, 33554432n, a2b)
  );
  const a3 = (() => {
    const __th_1 = a2;
    const __th_2 = xaMachoPushU32(50n, __th_1);
    const __th_3 = xaMachoPushU32(24n, __th_2);
    const __th_4 = xaMachoPushU32(plat, __th_3);
    const __th_5 = xaMachoPushU32(minos, __th_4);
    const __th_6 = xaMachoPushU32(sdk, __th_5);
    return xaMachoPushU32(0n, __th_6);
  })();
  const a4 = (() => {
    const __th_1 = a3;
    const __th_2 = xaMachoPushU32(2n, __th_1);
    const __th_3 = xaMachoPushU32(24n, __th_2);
    const __th_4 = xaMachoPushU32(symOff, __th_3);
    const __th_5 = xaMachoPushU32(nsyms, __th_4);
    const __th_6 = xaMachoPushU32(strOff, __th_5);
    return xaMachoPushU32(strSz, __th_6);
  })();
  const a5 = (() => {
    const __th_1 = a4;
    const __th_2 = xaMachoPushU32(11n, __th_1);
    const __th_3 = xaMachoPushU32(80n, __th_2);
    const __th_4 = xaMachoPushU32(0n, __th_3);
    const __th_5 = xaMachoPushU32(nLoc, __th_4);
    const __th_6 = xaMachoPushU32(nLoc, __th_5);
    const __th_7 = xaMachoPushU32(nExtdef, __th_6);
    const __th_8 = xaMachoPushU32(afterGlob, __th_7);
    const __th_9 = xaMachoPushU32(nUndef, __th_8);
    return xaMachoPushZeros(48n, __th_9);
  })();
  return xaMachoBlistStrLoop(reverse(xaMachoPushZeros(8n, a5)), null, 0n, null);
}

/**
 * Emit a standard Mach-O 64-bit ARM64 relocatable object (MH_OBJECT) with MH_SUBSECTIONS_VIA_SYMBOLS from an ObjBundle
 * as one flat byte string (sections are packed into bounded string blocks, never one cons cell per output byte).
 */
export function xaObjMachoEmit(bundle0: unknown): unknown {
  const bundle = xaObjPruneBssBundle(bundle0);
  const arch = xaObjBArch(bundle);
  const os = xaObjBOs(bundle);
  const _chkArch = (
    al_equal(arch, "aarch64")
      ? true
      : (() => { throw new Error(("xa-obj-macho-emit: unsupported arch: " + al_str(arch))); })()
  );
  const plat = xaMachoPlatformId(os);
  const minos0 = xaObjBMinos(bundle);
  const minos = ((numberp(minos0) && (minos0 > 0n)) ? minos0 : xaMachoDefaultMinos(os));
  const sdk0 = xaObjBSdk(bundle);
  const sdk = ((numberp(sdk0) && (sdk0 > 0n)) ? sdk0 : 0n);
  const textStr = xaMachoBytesStr(xaObjBText(bundle));
  const dataStr = xaMachoBytesStr(xaObjBData(bundle));
  const textSz = al_len(textStr);
  const dataSz = al_len(dataStr);
  const bssRaw = xaObjBBss(bundle);
  const leafStr = xaObjBLeafMeta(bundle);
  const leafSz = ((leafStr === null) ? 0n : al_len(leafStr));
  const _schk = (
    ((!numberp(bssRaw)) ||
      (bssRaw < 0n) ||
      (textSz > 2147483647n) ||
      (dataSz > 2147483647n) ||
      (bssRaw > 2147483647n) ||
      (leafSz > 2147483647n))
      ? (() => { throw new Error("xa-obj-macho-emit: section size out of 32-bit Mach-O range"); })()
      : true
  );
  const bssSz = bssRaw;
  const fileoff = ((leafStr === null) ? 480n : 560n);
  const dataAddr = xaMachoAlignUp(textSz, 16n);
  const textPad = al_wrap((dataAddr - textSz));
  const dataOff = al_wrap((fileoff + dataAddr));
  const leafAddr = xaMachoAlignUp(al_wrap((dataAddr + dataSz)), 4n);
  const leafPad = ((leafStr === null) ? 0n : al_wrap((leafAddr - al_wrap((dataAddr + dataSz)))));
  const bssAddr = xaMachoAlignUp(al_wrap((((leafStr === null) ? al_wrap((dataAddr + dataSz)) : leafAddr) + leafSz)), 16n);
  const vmsize = al_wrap((bssAddr + bssSz));
  const filesize = al_wrap((al_wrap((al_wrap((dataOff + dataSz)) + al_wrap((leafPad + leafSz)))) - fileoff));
  const localsIn = xaObjBLocals(bundle);
  const globalsIn = xaObjBGlobals(bundle);
  const trelocsIn = xaObjBTrelocs(bundle);
  const secSzs = [textSz, dataSz, bssSz];
  const tAna = xaMachoAnalyzeText(textStr, textSz, localsIn, globalsIn, trelocsIn);
  const rootsVec = head(tAna);
  const candsVec = tail(tAna);
  const rlen = al_len(rootsVec);
  const needB26 = al_bool((rlen > 1n));
  const si0 = xaMachoScanSymDefs(globalsIn, true, new Map(), new Map(), new Map());
  const si1 = xaMachoScanSymDefs(localsIn, null, nth(0n, si0), nth(1n, si0), nth(2n, si0));
  const gpos = nth(0n, si1);
  const ancRes = xaMachoAddAnchors(1n, 0n, dataAddr, bssAddr, secSzs, nth(1n, si1), nth(2n, si1), needB26, new Map(), new Map(), null);
  const locRes = xaMachoBuildLocals(localsIn, nth(0n, ancRes), dataAddr, bssAddr, secSzs, rootsVec, needB26, gpos, nth(1n, ancRes), nth(2n, ancRes), new Map(), nth(3n, ancRes));
  const nLoc = nth(0n, locRes);
  const locMap = nth(1n, locRes);
  const locSyms = nth(4n, locRes);
  const globRes = xaMachoBuildGlobals(globalsIn, nLoc, dataAddr, bssAddr, secSzs, rootsVec, needB26, nth(2n, locRes), nth(3n, locRes), new Map(), null);
  const afterGlob = nth(0n, globRes);
  const globSeen = nth(1n, globRes);
  const offSym = nth(2n, globRes);
  const nExtdef = al_wrap((afterGlob - nLoc));
  const globSyms = nth(3n, globRes);
  const extsSorted = xaMachoSortDedupStrs(xaObjBExts(bundle));
  const extRes = xaMachoBuildExts(extsSorted, afterGlob, globSeen, new Map(), null);
  const nsyms = nth(0n, extRes);
  const extMap = nth(1n, extRes);
  const extSyms = nth(2n, extRes);
  const nUndef = al_wrap((nsyms - afterGlob));
  const allSyms = xaAppendFast(locSyms, xaAppendFast(globSyms, extSyms));
  const trelBase = xaMachoEncodeTrelocs(trelocsIn, textSz, locMap, extMap, null);
  const trelRes = (
    al_truthy(needB26)
      ? xaMachoStreamB26Back(textStr, al_wrap((textSz - 4n)), textSz, trelBase, rootsVec, al_wrap((rlen - 1n)), candsVec, offSym, textSz, null, 0n, null, 0n, null, 0n, null)
      : [textStr, xaListLen(trelBase), xaMachoRelocsStrLoop(trelBase, null, 0n, null)]
  );
  const textStr2 = nth(0n, trelRes);
  const nTrel = nth(1n, trelRes);
  const trelStr = nth(2n, trelRes);
  const drelRes = xaMachoEncodeDrelocs(xaObjBDrelocs(bundle), dataSz, locMap, extMap, null, null);
  const dataPats = head(drelRes);
  const drelEnc = tail(drelRes);
  const nDrel = xaListLen(drelEnc);
  const afterData = al_wrap((al_wrap((dataOff + dataSz)) + al_wrap((leafPad + leafSz))));
  const relBase = xaMachoAlignUp(afterData, 8n);
  const relPad = al_wrap((relBase - afterData));
  const trelOff = ((nTrel > 0n) ? relBase : 0n);
  const drelBase = al_wrap((relBase + al_wrap((nTrel * 8n))));
  const drelOff = ((nDrel > 0n) ? drelBase : 0n);
  const symOff = xaMachoAlignUp(al_wrap((drelBase + al_wrap((nDrel * 8n)))), 8n);
  const strOff = al_wrap((symOff + al_wrap((nsyms * 16n))));
  const stRes = xaMachoBuildStrtab(allSyms, 1n, [bytesByte(0n)], null);
  const strSz = nth(0n, stRes);
  const _ochk = (
    ((nsyms > 16777215n) ||
      (symOff > 4294967295n) ||
      (strOff > 4294967295n) ||
      (strSz > 4294967295n))
      ? (() => { throw new Error("xa-obj-macho-emit: Mach-O symbol/string table exceeds 24/32-bit limits"); })()
      : true
  );
  const strBytes = nth(1n, stRes);
  const nlists = nth(2n, stRes);
  const hdrStr = xaMachoBuildHeader(plat, minos, sdk, textSz, dataAddr, dataSz, dataOff, bssAddr, bssSz, vmsize, filesize, trelOff, nTrel, drelOff, nDrel, symOff, nsyms, strOff, strSz, nLoc, nExtdef, afterGlob, nUndef, ((leafStr === null) ? null : [leafAddr, leafSz, al_wrap((fileoff + leafAddr))]));
  return bytesConcat(
    [
      hdrStr,
      textStr2,
      xaMachoZerosStr(textPad),
      xaMachoPatchDataStr(dataStr, 0n, dataPats, null),
      xaMachoZerosStr(leafPad),
      ((leafStr === null) ? "" : leafStr),
      xaMachoZerosStr(relPad),
      trelStr,
      xaMachoRelocsStrLoop(drelEnc, null, 0n, null),
      xaMachoNlistsStrLoop(nlists, null, 0n, null),
      strBytes
    ]
  );
}

