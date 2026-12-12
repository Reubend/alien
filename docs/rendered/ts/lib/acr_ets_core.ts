// [Alien pure view (ts) | 168 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function _alVecMax(v: any): number {
  if (Array.isArray(v) || v instanceof Float64Array) return 33554432;
  if (v instanceof Float32Array || v instanceof Int32Array) return 134217724;
  if (v instanceof Uint8Array) return 268435456;
  return -1;
}
function alVecSub(v: Readonly<Float64Array>, lo: bigint, hi: bigint): Float64Array;
function alVecSub(v: Readonly<Float32Array>, lo: bigint, hi: bigint): Float32Array;
function alVecSub(v: Readonly<Int32Array>, lo: bigint, hi: bigint): Int32Array;
function alVecSub(v: Readonly<Uint8Array>, lo: bigint, hi: bigint): Uint8Array;
function alVecSub<T>(v: readonly T[], lo: bigint, hi: bigint): T[];
function alVecSub(v: any, lo: any, hi: any): any {
  if (_alVecMax(v) < 0) throw new TypeError("vec-sub: expected vector");
  if (typeof lo !== "bigint" || typeof hi !== "bigint") throw new TypeError("index must be an integer");
  const i = Number(lo), j = Number(hi);
  if (i < 0 || j < i || j > v.length) throw new RangeError("Index out of bounds");
  return Array.isArray(v) ? v.slice(i, j) : new v.constructor(v.subarray(i, j));
}
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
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

import * as wh from "./acr_ets_wheel";

export namespace acr_ets_core {
  // export: ets-fx-max, ets-fx-min, ets-parse-fixnum, ets-counter-add, ets-i64-checked-add, splitmix61, splitmix61-seeded, fastrange60, hash-str60, hash-str60-seeded, hash-str31, ets-shard-idx-str, ets-shard-idx-str-seeded, ets-shard-idx-i64, ets-shard-idx-i64-seeded, ets-pow2-cap, i64t-new, i64t-new-seeded, i64t-cap, i64t-mask, i64t-size, i64t-has0, i64t-val0, i64t-nid0, i64t-set-nid0, i64t-ret0, i64t-seed, i64t-needs-grow-p, i64t-can-grow-p, i64t-should-shrink-p, i64t-shrink-target, i64t-find-slot, i64t-get, i64t-has, i64t-put-no-grow, i64t-put, i64t-resize-copy, i64t-grow-copy, i64t-remap-tnodes, i64t-remap-wheel, i64t-shift-wheel, i64t-shift-tnodes, i64t-del-slot, i64t-del-zero, i64t-del, i64t-keys, strt-side-thresh, strt-new-meta, strt-new-meta-seeded, strt-new-slab, strt-cap, strt-mask, strt-size, strt-used, strt-live, strt-seed, strt-init-slab, strt-big-len, strt-big-live, strt-bfree-len, strt-needs-grow-p, strt-can-grow-meta-p, strt-can-fit-slab-p, strt-can-alloc-big-p, strt-should-shrink-meta-p, strt-shrink-meta-target, strt-should-shrink-slab-p, strt-should-reset-bigs-p, strt-find-slot, strt-get, strt-has, strt-slot-val-at, strt-slot-side-vid, strt-slot-inplace-ok-p, strt-slot-entry-bytes, strt-entry-need, strt-slab-fits-p, strt-slab-should-compact-p, strt-slab-target-cap, strt-compact-slab, strt-shrink-slab, strt-compact-meta, strt-grow-slab, strt-write-slab-val-inplace, strt-write-slab-entry, strt-write-slab-side-entry, strt-meta-update-inplace, strt-meta-write-slot, strt-meta-write-side-slot, strt-meta-alloc-big, strt-meta-free-big, strt-meta-reset-bigs, strt-grow-bigs, strt-grow-bfree, strt-meta-resize-copy, strt-meta-grow-copy, strt-remap-tnodes, strt-remap-wheel, strt-shift-wheel, strt-shift-tnodes, strt-del-slot, strt-keys, strt-read-many

  /** Largest 61-bit signed fixnum (2^60 - 1). */
  export function etsFxMax(): bigint {
    return 1152921504606846975n;
  }

  /** Smallest 61-bit signed fixnum (-2^60). */
  export function etsFxMin(): bigint {
    return -1152921504606846976n;
  }

  /** Accumulate decimal digits with fixnum-only overflow check before each step; nil on bad input. */
  // local
  function parseDigits(s: string, i: bigint, n: bigint, acc: bigint): bigint | null {
    if ((i >= n)) {
      return acc;
    } else {
      const b = al_at(s, i);
      if (((b < 48n) || (b > 57n))) {
        return null;
      } else {
        const d = al_wrap((b - 48n));
        if ((acc > al_wrap(al_div(al_wrap((etsFxMax() - d)), 10n)))) {
          return null;
        } else {
          return parseDigits(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + d)));
        }
      }
    }
  }

  /** Parse an optionally negative decimal string into a 61-bit fixnum, or nil if invalid/out of range. */
  export function etsParseFixnum(s: string): bigint | null {
    const n = al_len(s);
    const neg = (al_bool((n > 0n)) && al_bool((al_at(s, 0n) === 45n)));
    const start = (al_truthy(neg) ? 1n : 0n);
    if ((start >= n)) {
      return null;
    } else if (al_equal(s, "-1152921504606846976")) {
      return etsFxMin();
    } else {
      const mag = parseDigits(s, start, n, 0n);
      if ((mag === null)) {
        return null;
      } else if (al_truthy(neg)) {
        return al_wrap((0n - mag));
      } else {
        return mag;
      }
    }
  }

  /** Add delta to optional decimal counter text without wrap; returns new i64 or 'badarg/'overflow. */
  export function etsCounterAdd(curText: string | null, delta: bigint): bigint | string {
    const cur = ((curText === null) ? 0n : etsParseFixnum(curText));
    if ((cur === null)) {
      return sym("badarg");
    } else if (((delta > 0n) && (cur > al_wrap((etsFxMax() - delta))))) {
      return sym("overflow");
    } else if (((delta < 0n) && (cur < al_wrap((etsFxMin() - delta))))) {
      return sym("overflow");
    } else {
      return al_wrap((cur + delta));
    }
  }

  /** Checked fixnum addition returning nil on 61-bit overflow instead of wrapping. */
  export function etsI64CheckedAdd(cur: bigint, delta: bigint): bigint | null {
    if (((delta > 0n) && (cur > al_wrap((etsFxMax() - delta))))) {
      return null;
    } else if (((delta < 0n) && (cur < al_wrap((etsFxMin() - delta))))) {
      return null;
    } else {
      return al_wrap((cur + delta));
    }
  }

  /** Keyed 2-round 61-bit SplitMix permutation (XOR-keyed before both rounds to resist HashDoS). */
  export function splitmix61Seeded(x: bigint, seed: bigint): bigint {
    const m = 1152921504606846975n;
    const s = al_wrap(((x ^ seed) + 712545724962285505n));
    const a = ((s ^ (s >> 30n)) & m);
    const b = (al_wrap((a * 1105712113983612345n)) & m);
    const c = (al_wrap((((b ^ (b >> 27n)) ^ seed) * 346858237876965867n)) & m);
    return (c ^ (c >> 31n));
  }

  /** Unseeded 2-round 61-bit SplitMix hash in [0, 2^60 - 1] for deterministic standalone callers. */
  export function splitmix61(x: bigint): bigint {
    return splitmix61Seeded(x, 0n);
  }

  /** Map non-negative 60-bit hash h60 uniformly into [0, n - 1] via single-multiply Lemire fastrange. */
  export function fastrange60(h60: bigint, n: bigint): bigint {
    return fxmulhi(h60, n);
  }

  /** Keyed allocation-free 60-bit string hash: inline word loads for <= 8 B, seeded XXH32 for > 8 B. */
  export function hashStr60Seeded(s: string, seed: bigint): bigint {
    const n = al_len(s);
    if ((n === 0n)) {
      return splitmix61Seeded(0n, seed);
    } else if ((n <= 3n)) {
      const w = (al_at(s, 0n) | (al_wrap((al_at(s, (n >> 1n)) << 8n)) | (al_wrap((al_at(s, al_wrap((n - 1n))) << 16n)) | al_wrap((n << 24n)))));
      return splitmix61Seeded(w, seed);
    } else if ((n <= 8n)) {
      const m = 1152921504606846975n;
      const lo = (bytesU32At(s, 0n) ^ seed);
      const hi = (bytesU32At(s, al_wrap((n - 4n))) ^ (seed >> 17n));
      const a = (al_wrap((al_wrap((lo + al_wrap((n << 32n)))) * 1105712113983612345n)) & m);
      const b = (al_wrap((((a ^ (a >> 27n)) ^ hi) * 346858237876965867n)) & m);
      return (b ^ (b >> 31n));
    } else {
      const s32 = ((seed ^ 2654435761n) & 4294967295n);
      return splitmix61Seeded((bytesXxh32(s, 0n, n, s32) | al_wrap((n << 32n))), seed);
    }
  }

  /** Unseeded 60-bit string hash for deterministic standalone callers. */
  export function hashStr60(s: string): bigint {
    return hashStr60Seeded(s, 0n);
  }

  /** Extract a non-zero positive 31-bit hash tag in [1, 2^31 - 1] from a 60-bit hash (0 = empty). */
  export function hashStr31(h60: bigint): bigint {
    const h = (h60 & 2147483647n);
    if ((h === 0n)) {
      return 1n;
    } else {
      return h;
    }
  }

  /** Keyed shard index in [0, n-shards - 1] for a string key using top hash bits via fastrange. */
  export function etsShardIdxStrSeeded(key: string, nShards: bigint, seed: bigint): bigint {
    if ((nShards <= 1n)) {
      return 0n;
    } else {
      return fastrange60(hashStr60Seeded(key, seed), nShards);
    }
  }

  /** Unseeded shard index in [0, n-shards - 1] for a string key. */
  export function etsShardIdxStr(key: string, nShards: bigint): bigint {
    return etsShardIdxStrSeeded(key, nShards, 0n);
  }

  /** Keyed shard index in [0, n-shards - 1] for an i64 key using top hash bits via fastrange. */
  export function etsShardIdxI64Seeded(key: bigint, nShards: bigint, seed: bigint): bigint {
    if ((nShards <= 1n)) {
      return 0n;
    } else {
      return fastrange60(splitmix61Seeded(key, seed), nShards);
    }
  }

  /** Unseeded shard index in [0, n-shards - 1] for an i64 key. */
  export function etsShardIdxI64(key: bigint, nShards: bigint): bigint {
    return etsShardIdxI64Seeded(key, nShards, 0n);
  }

  /** Round n up to a power of two within [16, max-cap], capping at 2^59 so left-shift never wraps 61-bit fixnums. */
  // local
  function pow2Loop(n: bigint, p: bigint, maxCap: bigint): bigint {
    if (((p >= n) || (p >= maxCap) || (p >= 576460752303423488n))) {
      return p;
    } else {
      return pow2Loop(n, al_wrap((p << 1n)), maxCap);
    }
  }

  /** Compute a valid power-of-two table capacity in [16, min(max-cap, 2^59)]. */
  export function etsPow2Cap(n: bigint, maxCap: bigint): bigint {
    const hi = ((maxCap < 16n) ? 16n : ((maxCap > 576460752303423488n) ? 576460752303423488n : maxCap));
    return pow2Loop(((n < 16n) ? 16n : n), 16n, hi);
  }

  /** Round non-negative byte size n up to a 64-byte cache-line multiple. */
  // local
  function align64(n: bigint): bigint {
    return al_wrap(((al_wrap((n + 63n)) >> 6n) << 6n));
  }

  /** True iff cyclic backward-shift must move slot cur into hole given home bucket home. */
  // local
  function shiftNeededP(hole: bigint, cur: bigint, home: bigint, mask: bigint): boolean {
    return al_bool(((al_wrap((hole - home)) & mask) < (al_wrap((cur - home)) & mask)));
  }

  /** Header offset: slot capacity (power of two). */
  // local
  function itOffCap(): bigint {
    return 0n;
  }

  /** Header offset: slot bitmask (cap - 1). */
  // local
  function itOffMask(): bigint {
    return 1n;
  }

  /** Header offset: live entry count (including key 0 when present). */
  // local
  function itOffCnt(): bigint {
    return 2n;
  }

  /** Header offset: 1 iff key 0 is stored, else 0. */
  // local
  function itOffHas0(): bigint {
    return 3n;
  }

  /** Header offset: stored value for key 0. */
  // local
  function itOffVal0(): bigint {
    return 4n;
  }

  /** Header offset: timing-wheel node id for key 0 (-1 if none). */
  // local
  function itOffNid0(): bigint {
    return 5n;
  }

  /** Header offset: scratch return slot 0. */
  // local
  function itOffRet0(): bigint {
    return 6n;
  }

  /** Header offset: per-table 60-bit HashDoS seed. */
  // local
  function itOffSeed(): bigint {
    return 7n;
  }

  /** Header offset: minimum initial capacity floor preserved across shrink. */
  // local
  function itOffIcap(): bigint {
    return 8n;
  }

  /** Arena offset: start of interleaved [key, val] slots. */
  // local
  function itOffSlots(): bigint {
    return 10n;
  }

  /** Hard maximum slot count for packed i64 tables (10 + 2*8388608 <= 33554432). */
  // local
  function itMaxCap(): bigint {
    return 8388608n;
  }

  /** Allocate a fresh keyed packed i64->i64 table with power-of-two capacity >= init-cap and HashDoS seed. */
  /** @unique -> !i64-vec */
  export function i64tNewSeeded(initCap: bigint, seed: bigint): bigint[] {
    const cap = etsPow2Cap(initCap, itMaxCap());
    const v: bigint[] = new Array(al_idx(al_wrap((itOffSlots() + al_wrap((cap << 1n)))))).fill(0n); // !unique
    return i64VecSet(
      i64VecSet(
        i64VecSet(
          i64VecSet(i64VecSet(v, itOffCap(), cap), itOffMask(), al_wrap((cap - 1n))),
          itOffNid0(),
          -1n
        ),
        itOffSeed(),
        seed
      ),
      itOffIcap(),
      cap
    );
  }

  /** Allocate a fresh unseeded packed i64->i64 table (seed = 0) for deterministic standalone callers. */
  /** @unique -> !i64-vec */
  export function i64tNew(initCap: bigint): bigint[] {
    return i64tNewSeeded(initCap, 0n);
  }

  /** Read table slot capacity (power of two). */
  export function i64tCap(tab: readonly bigint[]): bigint {
    return al_vec_ref(tab, itOffCap());
  }

  /** Read table slot bitmask (cap - 1). */
  export function i64tMask(tab: readonly bigint[]): bigint {
    return al_vec_ref(tab, itOffMask());
  }

  /** Read total live entry count (including key 0 when present). */
  export function i64tSize(tab: readonly bigint[]): bigint {
    return al_vec_ref(tab, itOffCnt());
  }

  /** Return 1 if key 0 is currently stored, else 0. */
  export function i64tHas0(tab: readonly bigint[]): bigint {
    return al_vec_ref(tab, itOffHas0());
  }

  /** Read stored value for key 0 (valid when i64t-has0 is 1). */
  export function i64tVal0(tab: readonly bigint[]): bigint {
    return al_vec_ref(tab, itOffVal0());
  }

  /** Read timing-wheel node id for key 0 (-1 if persistent or absent). */
  export function i64tNid0(tab: readonly bigint[]): bigint {
    return al_vec_ref(tab, itOffNid0());
  }

  /** Update timing-wheel node id for key 0 in place. */
  /** @unique tab: !i64-vec, -> !i64-vec */
  export function i64tSetNid0(tab: bigint[], nid: bigint): bigint[] {
    return i64VecSet(tab, itOffNid0(), nid);
  }

  /** Read scratch return slot 0 from the last mutation. */
  export function i64tRet0(tab: readonly bigint[]): bigint {
    return al_vec_ref(tab, itOffRet0());
  }

  /** Read the 60-bit per-table HashDoS seed stored in tab. */
  export function i64tSeed(tab: readonly bigint[]): bigint {
    return al_vec_ref(tab, itOffSeed());
  }

  /** True when inserting a brand-new nonzero key would reach the 75% load threshold. */
  export function i64tNeedsGrowP(tab: readonly bigint[]): boolean {
    const nzc = al_wrap((al_vec_ref(tab, itOffCnt()) - al_vec_ref(tab, itOffHas0())));
    const cap = al_vec_ref(tab, itOffCap());
    return al_bool((al_wrap((al_wrap((nzc + 1n)) << 2n)) >= al_wrap((cap * 3n))));
  }

  /** True iff tab can double its slot capacity without exceeding the 8,388,608-slot cap. */
  export function i64tCanGrowP(tab: readonly bigint[]): boolean {
    return al_bool((al_vec_ref(tab, itOffCap()) < itMaxCap()));
  }

  /** True when load falls to <= 12.5% (or empty) above the initial floor, warranting a hysteresis-safe shrink. */
  export function i64tShouldShrinkP(tab: readonly bigint[]): boolean {
    const cap = al_vec_ref(tab, itOffCap());
    const icap = al_vec_ref(tab, itOffIcap());
    const nzc = al_wrap((al_vec_ref(tab, itOffCnt()) - al_vec_ref(tab, itOffHas0())));
    return (
      al_bool((cap > icap)) &&
      (al_bool((nzc === 0n)) || (al_bool((cap >= 64n)) && al_bool((al_wrap((nzc << 3n)) <= cap))))
    );
  }

  /** Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink). */
  export function i64tShrinkTarget(tab: readonly bigint[]): bigint {
    const icap = al_vec_ref(tab, itOffIcap());
    const nzc = al_wrap((al_vec_ref(tab, itOffCnt()) - al_vec_ref(tab, itOffHas0())));
    const need = al_wrap((nzc << 2n));
    const p = etsPow2Cap(((need < 16n) ? 16n : need), itMaxCap());
    if ((p < icap)) {
      return icap;
    } else {
      return p;
    }
  }

  /** Linear probe for nonzero key: returns slot >= 0 on hit or -(empty_slot + 1) < 0 on miss. */
  // local
  function i64tProbe(tab: readonly bigint[], key: bigint, slot: bigint, mask: bigint): bigint {
    const k = al_vec_ref(tab, al_wrap((itOffSlots() + al_wrap((slot << 1n)))));
    if ((k === key)) {
      return slot;
    } else if ((k === 0n)) {
      return al_wrap((-1n - slot));
    } else {
      return i64tProbe(tab, key, (al_wrap((slot + 1n)) & mask), mask);
    }
  }

  /** Locate key: -2 if key == 0 and present, >= 0 for nonzero hit slot, -1 if absent. */
  export function i64tFindSlot(tab: readonly bigint[], key: bigint): bigint {
    if ((key === 0n)) {
      if ((al_vec_ref(tab, itOffHas0()) === 1n)) {
        return -2n;
      } else {
        return -1n;
      }
    } else {
      const mask = al_vec_ref(tab, itOffMask());
      const seed = al_vec_ref(tab, itOffSeed());
      const r = i64tProbe(tab, key, (splitmix61Seeded(key, seed) & mask), mask);
      if ((r >= 0n)) {
        return r;
      } else {
        return -1n;
      }
    }
  }

  /** Retrieve value for key in O(1), or nil if absent. */
  export function i64tGet(tab: readonly bigint[], key: bigint): bigint | null {
    if ((key === 0n)) {
      if ((al_vec_ref(tab, itOffHas0()) === 1n)) {
        return al_vec_ref(tab, itOffVal0());
      } else {
        return null;
      }
    } else {
      const mask = al_vec_ref(tab, itOffMask());
      const seed = al_vec_ref(tab, itOffSeed());
      const r = i64tProbe(tab, key, (splitmix61Seeded(key, seed) & mask), mask);
      if ((r >= 0n)) {
        return al_vec_ref(tab, al_wrap((al_wrap((itOffSlots() + al_wrap((r << 1n)))) + 1n)));
      } else {
        return null;
      }
    }
  }

  /** Return t iff key is currently stored in tab. */
  export function i64tHas(tab: readonly bigint[], key: bigint): boolean {
    return al_bool((!(i64tFindSlot(tab, key) === -1n)));
  }

  /** Insert a distinct nonzero (key, val) pair into an empty slot during table resize. */
  // local
  /** @unique dst: !i64-vec, -> !i64-vec */
  function i64tRehashInsert(dst: bigint[], key: bigint, val: bigint, slot: bigint, mask: bigint): bigint[] {
    const off = al_wrap((itOffSlots() + al_wrap((slot << 1n))));
    if ((al_vec_ref(dst, off) === 0n)) {
      return i64VecSet(i64VecSet(dst, off, key), al_wrap((off + 1n)), val);
    } else {
      return i64tRehashInsert(dst, key, val, (al_wrap((slot + 1n)) & mask), mask);
    }
  }

  /** Scan old slots [i..old-cap) and rehash all nonzero entries into dst under seed. */
  // local
  /** @unique dst: !i64-vec, -> !i64-vec */
  function i64tResizeLoop(old: readonly bigint[], dst: bigint[], i: bigint, oldCap: bigint, nmask: bigint, seed: bigint): bigint[] {
    if ((i >= oldCap)) {
      return dst;
    } else {
      const off = al_wrap((itOffSlots() + al_wrap((i << 1n))));
      const k = al_vec_ref(old, off);
      if ((k === 0n)) {
        return i64tResizeLoop(old, dst, al_wrap((i + 1n)), oldCap, nmask, seed);
      } else {
        const v = al_vec_ref(old, al_wrap((off + 1n)));
        return i64tResizeLoop(old, i64tRehashInsert(dst, k, v, (splitmix61Seeded(k, seed) & nmask), nmask), al_wrap((i + 1n)), oldCap, nmask, seed);
      }
    }
  }

  /** Allocate a table of capacity ncap and rehash all entries from old (preserving key 0, seed, init-cap). */
  /** @unique -> !i64-vec */
  export function i64tResizeCopy(old: readonly bigint[], ncap: bigint): bigint[] {
    if ((ncap > itMaxCap())) {
      throw new Error("acr_ets_core: i64 shard capacity exceeded");
    } else {
      const ocap = al_vec_ref(old, itOffCap());
      const nmask = al_wrap((ncap - 1n));
      const seed = al_vec_ref(old, itOffSeed());
      const d0: bigint[] = new Array(al_idx(al_wrap((itOffSlots() + al_wrap((ncap << 1n)))))).fill(0n); // !unique
      const d1: bigint[] = i64VecSet(
        i64VecSet(i64VecSet(d0, itOffCap(), ncap), itOffMask(), nmask),
        itOffCnt(),
        al_vec_ref(old, itOffCnt())
      ); // !unique
      const d2: bigint[] = i64VecSet(
        i64VecSet(
          i64VecSet(
            i64VecSet(d1, itOffHas0(), al_vec_ref(old, itOffHas0())),
            itOffVal0(),
            al_vec_ref(old, itOffVal0())
          ),
          itOffNid0(),
          al_vec_ref(old, itOffNid0())
        ),
        itOffSeed(),
        seed
      ); // !unique
      const d3: bigint[] = i64VecSet(d2, itOffIcap(), al_vec_ref(old, itOffIcap())); // !unique
      return i64tResizeLoop(old, d3, 0n, ocap, nmask, seed);
    }
  }

  /** Allocate a 2x-capacity table and rehash all entries from borrowed old table. */
  /** @unique -> !i64-vec */
  export function i64tGrowCopy(old: readonly bigint[]): bigint[] {
    const ocap = al_vec_ref(old, itOffCap());
    if ((ocap >= itMaxCap())) {
      throw new Error("acr_ets_core: i64 shard capacity exceeded");
    } else {
      return i64tResizeCopy(old, al_wrap((ocap << 1n)));
    }
  }

  /** Remap TTL node back-index array from old table slots to resized ntab slots. */
  /** @unique ntn: !i32-vec, -> !i32-vec */
  export function i64tRemapTnodes(old: readonly bigint[], ntab: readonly bigint[], otn: Readonly<Int32Array>, ntn: Int32Array, i: bigint, ocap: bigint): Int32Array {
    if ((i >= ocap)) {
      return ntn;
    } else {
      const nid = al_vec_ref(otn, i);
      if ((nid < 0n)) {
        return i64tRemapTnodes(old, ntab, otn, ntn, al_wrap((i + 1n)), ocap);
      } else {
        const k = al_vec_ref(old, al_wrap((itOffSlots() + al_wrap((i << 1n)))));
        const ns = i64tFindSlot(ntab, k);
        return i64tRemapTnodes(old, ntab, otn, ((ns >= 0n) ? i32VecSet(ntn, ns, nid) : ntn), al_wrap((i + 1n)), ocap);
      }
    }
  }

  /** Remap timing-wheel ht-slot back-pointers from old table slots to resized ntab slots. */
  /** @unique w: !i64-vec, -> !i64-vec */
  export function i64tRemapWheel(old: readonly bigint[], ntab: readonly bigint[], otn: Readonly<Int32Array>, w: bigint[], i: bigint, ocap: bigint): bigint[] {
    if ((i >= ocap)) {
      return w;
    } else {
      const nid = al_vec_ref(otn, i);
      if ((nid < 0n)) {
        return i64tRemapWheel(old, ntab, otn, w, al_wrap((i + 1n)), ocap);
      } else {
        const k = al_vec_ref(old, al_wrap((itOffSlots() + al_wrap((i << 1n)))));
        const ns = i64tFindSlot(ntab, k);
        return i64tRemapWheel(old, ntab, otn, ((ns >= 0n) ? wh.wheelSetHt(w, nid, ns) : w), al_wrap((i + 1n)), ocap);
      }
    }
  }

  /** Insert or update (key, val) assuming capacity already suffices; sets ret0=slot (-2 for key 0). */
  /** @unique tab: !i64-vec, -> !i64-vec */
  export function i64tPutNoGrow(tab: bigint[], key: bigint, val: bigint): bigint[] {
    if ((key === 0n)) {
      const was0 = al_vec_ref(tab, itOffHas0());
      const cnt = al_vec_ref(tab, itOffCnt());
      const t1: bigint[] = i64VecSet(
        i64VecSet(i64VecSet(tab, itOffHas0(), 1n), itOffVal0(), val),
        itOffCnt(),
        ((was0 === 0n) ? al_wrap((cnt + 1n)) : cnt)
      ); // !unique
      return i64VecSet(t1, itOffRet0(), -2n);
    } else {
      const mask = al_vec_ref(tab, itOffMask());
      const seed = al_vec_ref(tab, itOffSeed());
      const r = i64tProbe(tab, key, (splitmix61Seeded(key, seed) & mask), mask);
      if ((r >= 0n)) {
        const off = al_wrap((itOffSlots() + al_wrap((r << 1n))));
        return i64VecSet(i64VecSet(tab, al_wrap((off + 1n)), val), itOffRet0(), r);
      } else {
        const slot = al_wrap((-1n - r));
        const off = al_wrap((itOffSlots() + al_wrap((slot << 1n))));
        const cnt = al_vec_ref(tab, itOffCnt());
        const t1: bigint[] = i64VecSet(
          i64VecSet(i64VecSet(tab, off, key), al_wrap((off + 1n)), val),
          itOffCnt(),
          al_wrap((cnt + 1n))
        ); // !unique
        return i64VecSet(t1, itOffRet0(), slot);
      }
    }
  }

  /** Insert or update (key, val) with automatic 2x growth at 75% load (no grow on update of existing key). */
  /** @unique tab: !i64-vec, -> !i64-vec */
  export function i64tPut(tab: bigint[], key: bigint, val: bigint): bigint[] {
    if (((!(key === 0n)) && al_truthy(i64tNeedsGrowP(tab)))) {
      const hit = i64tFindSlot(tab, key);
      if ((hit >= 0n)) {
        return i64tPutNoGrow(tab, key, val);
      } else {
        return i64tPutNoGrow(i64tGrowCopy(tab), key, val);
      }
    } else {
      return i64tPutNoGrow(tab, key, val);
    }
  }

  /** Pass 1 (TTL active): update timing-wheel ht-slot back-pointers along the backward-shift chain from hole. */
  // local
  /** @unique w: !i64-vec, -> !i64-vec */
  function i64tShiftWheelLoop(tab: readonly bigint[], tn: Readonly<Int32Array>, w: bigint[], mask: bigint, seed: bigint, hole: bigint, cur: bigint): bigint[] {
    const k = al_vec_ref(tab, al_wrap((itOffSlots() + al_wrap((cur << 1n)))));
    if ((k === 0n)) {
      return w;
    } else {
      const home = (splitmix61Seeded(k, seed) & mask);
      if (al_truthy(shiftNeededP(hole, cur, home, mask))) {
        const nid = al_vec_ref(tn, cur);
        const w1: bigint[] = ((nid >= 0n) ? wh.wheelSetHt(w, nid, hole) : w); // !unique
        return i64tShiftWheelLoop(tab, tn, w1, mask, seed, cur, (al_wrap((cur + 1n)) & mask));
      } else {
        return i64tShiftWheelLoop(tab, tn, w, mask, seed, hole, (al_wrap((cur + 1n)) & mask));
      }
    }
  }

  /** Update timing-wheel back-pointers prior to deleting slot hole from tab. */
  /** @unique w: !i64-vec, -> !i64-vec */
  export function i64tShiftWheel(tab: readonly bigint[], tn: Readonly<Int32Array>, w: bigint[], hole: bigint): bigint[] {
    const mask = al_vec_ref(tab, itOffMask());
    const seed = al_vec_ref(tab, itOffSeed());
    return i64tShiftWheelLoop(tab, tn, w, mask, seed, hole, (al_wrap((hole + 1n)) & mask));
  }

  /** Pass 2 (TTL active): shift tnodes entries along the backward-shift chain and clear vacated tail to -1. */
  // local
  /** @unique tn: !i32-vec, -> !i32-vec */
  function i64tShiftTnLoop(tab: readonly bigint[], tn: Int32Array, mask: bigint, seed: bigint, hole: bigint, cur: bigint): Int32Array {
    const k = al_vec_ref(tab, al_wrap((itOffSlots() + al_wrap((cur << 1n)))));
    if ((k === 0n)) {
      return i32VecSet(tn, hole, -1n);
    } else {
      const home = (splitmix61Seeded(k, seed) & mask);
      if (al_truthy(shiftNeededP(hole, cur, home, mask))) {
        const nid = al_vec_ref(tn, cur);
        return i64tShiftTnLoop(tab, i32VecSet(tn, hole, nid), mask, seed, cur, (al_wrap((cur + 1n)) & mask));
      } else {
        return i64tShiftTnLoop(tab, tn, mask, seed, hole, (al_wrap((cur + 1n)) & mask));
      }
    }
  }

  /** Shift TTL node index side array prior to deleting slot hole from tab. */
  /** @unique tn: !i32-vec, -> !i32-vec */
  export function i64tShiftTnodes(tab: readonly bigint[], tn: Int32Array, hole: bigint): Int32Array {
    const mask = al_vec_ref(tab, itOffMask());
    const seed = al_vec_ref(tab, itOffSeed());
    return i64tShiftTnLoop(tab, tn, mask, seed, hole, (al_wrap((hole + 1n)) & mask));
  }

  /** Pass 3: backward-shift [key, val] slots in tab and zero the vacated tail slot (0 tombstones). */
  // local
  /** @unique tab: !i64-vec, -> !i64-vec */
  function i64tShiftTabLoop(tab: bigint[], mask: bigint, seed: bigint, hole: bigint, cur: bigint): bigint[] {
    const coff = al_wrap((itOffSlots() + al_wrap((cur << 1n))));
    const k = al_vec_ref(tab, coff);
    if ((k === 0n)) {
      const hoff = al_wrap((itOffSlots() + al_wrap((hole << 1n))));
      return i64VecSet(i64VecSet(tab, hoff, 0n), al_wrap((hoff + 1n)), 0n);
    } else {
      const home = (splitmix61Seeded(k, seed) & mask);
      if (al_truthy(shiftNeededP(hole, cur, home, mask))) {
        const v = al_vec_ref(tab, al_wrap((coff + 1n)));
        const hoff = al_wrap((itOffSlots() + al_wrap((hole << 1n))));
        const t1: bigint[] = i64VecSet(i64VecSet(tab, hoff, k), al_wrap((hoff + 1n)), v); // !unique
        return i64tShiftTabLoop(t1, mask, seed, cur, (al_wrap((cur + 1n)) & mask));
      } else {
        return i64tShiftTabLoop(tab, mask, seed, hole, (al_wrap((cur + 1n)) & mask));
      }
    }
  }

  /** Delete occupied nonzero slot hole via backward-shift deletion and decrement live count. */
  /** @unique tab: !i64-vec, -> !i64-vec */
  export function i64tDelSlot(tab: bigint[], hole: bigint): bigint[] {
    const mask = al_vec_ref(tab, itOffMask());
    const seed = al_vec_ref(tab, itOffSeed());
    const cnt = al_vec_ref(tab, itOffCnt());
    const t1: bigint[] = i64tShiftTabLoop(tab, mask, seed, hole, (al_wrap((hole + 1n)) & mask)); // !unique
    return i64VecSet(i64VecSet(t1, itOffCnt(), ((cnt > 0n) ? al_wrap((cnt - 1n)) : 0n)), itOffRet0(), 1n);
  }

  /** Delete key 0 if present, clearing has0/val0/nid0 and decrementing count; sets ret0=1 if deleted. */
  /** @unique tab: !i64-vec, -> !i64-vec */
  export function i64tDelZero(tab: bigint[]): bigint[] {
    if ((al_vec_ref(tab, itOffHas0()) === 0n)) {
      return i64VecSet(tab, itOffRet0(), 0n);
    } else {
      const cnt = al_vec_ref(tab, itOffCnt());
      return i64VecSet(
        i64VecSet(
          i64VecSet(i64VecSet(i64VecSet(tab, itOffHas0(), 0n), itOffVal0(), 0n), itOffNid0(), -1n),
          itOffCnt(),
          ((cnt > 0n) ? al_wrap((cnt - 1n)) : 0n)
        ),
        itOffRet0(),
        1n
      );
    }
  }

  /** Delete key from tab (non-TTL fast path with automatic hysteresis shrink); sets ret0=1 if deleted. */
  /** @unique tab: !i64-vec, -> !i64-vec */
  export function i64tDel(tab: bigint[], key: bigint): bigint[] {
    const t1: bigint[] = (
      (key === 0n)
        ? i64tDelZero(tab)
        : (() => {
          const slot = i64tFindSlot(tab, key);
          if ((slot < 0n)) {
            return i64VecSet(tab, itOffRet0(), 0n);
          } else {
            return i64tDelSlot(tab, slot);
          }
        })()
    ); // !unique
    if (((al_vec_ref(t1, itOffRet0()) === 1n) && al_truthy(i64tShouldShrinkP(t1)))) {
      return i64VecSet(i64tResizeCopy(t1, i64tShrinkTarget(t1)), itOffRet0(), 1n);
    } else {
      return t1;
    }
  }

  /** Collect all live keys in tab into a list (descending scan, O(cap) no reverse). */
  // local
  function i64tKeysLoop(tab: readonly bigint[], i: bigint, acc: readonly bigint[]): readonly bigint[] {
    if ((i < 0n)) {
      if ((al_vec_ref(tab, itOffHas0()) === 1n)) {
        return cons(0n, acc);
      } else {
        return acc;
      }
    } else {
      const k = al_vec_ref(tab, al_wrap((itOffSlots() + al_wrap((i << 1n)))));
      return i64tKeysLoop(tab, al_wrap((i - 1n)), ((k === 0n) ? acc : cons(k, acc)));
    }
  }

  /** Return all live keys stored in tab. */
  export function i64tKeys(tab: readonly bigint[]): readonly bigint[] {
    return i64tKeysLoop(tab, al_wrap((al_vec_ref(tab, itOffCap()) - 1n)), null);
  }

  /** Header offset: slot capacity (power of two). */
  // local
  function smOffCap(): bigint {
    return 0n;
  }

  /** Header offset: slot bitmask (cap - 1). */
  // local
  function smOffMask(): bigint {
    return 1n;
  }

  /** Header offset: live entry count. */
  // local
  function smOffCnt(): bigint {
    return 2n;
  }

  /** Header offset: slab bump pointer (bytes used). */
  // local
  function smOffUsed(): bigint {
    return 3n;
  }

  /** Header offset: sum of live entry byte footprints in slab. */
  // local
  function smOffLive(): bigint {
    return 4n;
  }

  /** Header offset: bump high-water mark into side bigs vector. */
  // local
  function smOffBlen(): bigint {
    return 5n;
  }

  /** Header offset: count of live entries stored in side bigs vector. */
  // local
  function smOffBlive(): bigint {
    return 6n;
  }

  /** Header offset: per-table 60-bit HashDoS seed. */
  // local
  function smOffSeed(): bigint {
    return 7n;
  }

  /** Header offset: free-index stack depth in bfree. */
  // local
  function smOffBfree(): bigint {
    return 8n;
  }

  /** Header offset: minimum initial slot capacity floor for shrink. */
  // local
  function smOffIcap(): bigint {
    return 9n;
  }

  /** Header offset: minimum initial slab byte floor for shrink. */
  // local
  function smOffIslab(): bigint {
    return 10n;
  }

  /** Header offset: scratch return slot 0. */
  // local
  function smOffRet0(): bigint {
    return 11n;
  }

  /** Arena offset: start of interleaved [tag, slab_off] slots. */
  // local
  function smOffSlots(): bigint {
    return 12n;
  }

  /** Hard maximum slot count for string meta tables (12 + 2*8388608 <= 33554432). */
  // local
  function smMaxCap(): bigint {
    return 8388608n;
  }

  /** Hard maximum byte slab size per shard (256 MiB u8-vec-make limit). */
  // local
  function smMaxSlab(): bigint {
    return 268435456n;
  }

  /** Hard maximum side-arena large-value slots per shard. */
  // local
  function smMaxBigs(): bigint {
    return 8388608n;
  }

  /** Inline vtag sentinel identifying a zero-copy side-arena value (>= 1024 B) in bigs[vid]. */
  // local
  function smSideVal(): bigint {
    return 16382n;
  }

  /** Inline length sentinel marking an 8-byte slab header for keys >= 16383 B. */
  // local
  function smLarge(): bigint {
    return 16383n;
  }

  /** Byte threshold at or above which string values are stored zero-copy in the side !vec str arena. */
  export function strtSideThresh(): bigint {
    return 1024n;
  }

  /** Allocate a zero-initialized keyed string metadata vector with capacity >= init-cap, slab floor, and seed. */
  /** @unique -> !i64-vec */
  export function strtNewMetaSeeded(initCap: bigint, initSlab: bigint, seed: bigint): bigint[] {
    const cap = etsPow2Cap(initCap, smMaxCap());
    const isl = align64(((initSlab < 256n) ? 256n : ((initSlab > 4194304n) ? 4194304n : initSlab)));
    const m: bigint[] = new Array(al_idx(al_wrap((smOffSlots() + al_wrap((cap << 1n)))))).fill(0n); // !unique
    return i64VecSet(
      i64VecSet(
        i64VecSet(
          i64VecSet(i64VecSet(m, smOffCap(), cap), smOffMask(), al_wrap((cap - 1n))),
          smOffSeed(),
          seed
        ),
        smOffIcap(),
        cap
      ),
      smOffIslab(),
      isl
    );
  }

  /** Allocate an unseeded string metadata vector (seed = 0, slab floor 256 B) for standalone callers. */
  /** @unique -> !i64-vec */
  export function strtNewMeta(initCap: bigint): bigint[] {
    return strtNewMetaSeeded(initCap, 256n, 0n);
  }

  /** Allocate an initial 64-byte-aligned byte slab (minimum 256 B, capped at 256 MiB). */
  /** @unique -> !u8-vec */
  export function strtNewSlab(initBytes: bigint): Uint8Array {
    const sz = align64(((initBytes < 256n) ? 256n : ((initBytes > smMaxSlab()) ? smMaxSlab() : initBytes)));
    return new Uint8Array(al_idx(sz)).fill(Number(0n));
  }

  /** Read string table slot capacity. */
  export function strtCap(meta: readonly bigint[]): bigint {
    return al_vec_ref(meta, smOffCap());
  }

  /** Read string table slot mask (cap - 1). */
  export function strtMask(meta: readonly bigint[]): bigint {
    return al_vec_ref(meta, smOffMask());
  }

  /** Read string table live entry count. */
  export function strtSize(meta: readonly bigint[]): bigint {
    return al_vec_ref(meta, smOffCnt());
  }

  /** Read current slab bump pointer (bytes used). */
  export function strtUsed(meta: readonly bigint[]): bigint {
    return al_vec_ref(meta, smOffUsed());
  }

  /** Read current sum of live entry byte footprints in the slab. */
  export function strtLive(meta: readonly bigint[]): bigint {
    return al_vec_ref(meta, smOffLive());
  }

  /** Read the 60-bit per-table HashDoS seed stored in meta. */
  export function strtSeed(meta: readonly bigint[]): bigint {
    return al_vec_ref(meta, smOffSeed());
  }

  /** Read minimum initial slab byte floor stored in meta. */
  export function strtInitSlab(meta: readonly bigint[]): bigint {
    return al_vec_ref(meta, smOffIslab());
  }

  /** Read bump high-water mark of the side large-value vector. */
  export function strtBigLen(meta: readonly bigint[]): bigint {
    return al_vec_ref(meta, smOffBlen());
  }

  /** Read count of live values currently stored in the side large-value vector. */
  export function strtBigLive(meta: readonly bigint[]): bigint {
    return al_vec_ref(meta, smOffBlive());
  }

  /** Read free-index stack depth in bfree. */
  export function strtBfreeLen(meta: readonly bigint[]): bigint {
    return al_vec_ref(meta, smOffBfree());
  }

  /** True when inserting one new entry would reach the 75% load threshold. */
  export function strtNeedsGrowP(meta: readonly bigint[]): boolean {
    return al_bool((al_wrap((al_wrap((al_vec_ref(meta, smOffCnt()) + 1n)) << 2n)) >= al_wrap((al_vec_ref(meta, smOffCap()) * 3n))));
  }

  /** True iff meta can double its slot capacity without exceeding the 8,388,608-slot cap. */
  export function strtCanGrowMetaP(meta: readonly bigint[]): boolean {
    return al_bool((al_vec_ref(meta, smOffCap()) < smMaxCap()));
  }

  /** True iff appending need bytes will fit in slab (directly, via growth, or via compaction) within 256 MiB. */
  export function strtCanFitSlabP(meta: readonly bigint[], slab: Readonly<Uint8Array>, need: bigint): boolean {
    return (
      al_bool((al_wrap((al_vec_ref(meta, smOffUsed()) + need)) <= al_len(slab))) ||
      (
        al_bool((al_wrap((al_vec_ref(meta, smOffUsed()) + need)) <= smMaxSlab())) ||
        al_bool((al_wrap((al_vec_ref(meta, smOffLive()) + need)) <= smMaxSlab()))
      )
    );
  }

  /** True iff allocating one new side large-value slot will succeed within the 8,388,608-entry cap. */
  export function strtCanAllocBigP(meta: readonly bigint[]): boolean {
    return (
      al_bool((al_vec_ref(meta, smOffBfree()) > 0n)) ||
      al_bool((al_vec_ref(meta, smOffBlen()) < smMaxBigs()))
    );
  }

  /** True when slot load drops to <= 12.5% (or empty) above initial floor, triggering hysteresis-safe meta shrink. */
  export function strtShouldShrinkMetaP(meta: readonly bigint[]): boolean {
    const cap = al_vec_ref(meta, smOffCap());
    const icap = al_vec_ref(meta, smOffIcap());
    const cnt = al_vec_ref(meta, smOffCnt());
    return (
      al_bool((cap > icap)) &&
      (al_bool((cnt === 0n)) || (al_bool((cap >= 64n)) && al_bool((al_wrap((cnt << 3n)) <= cap))))
    );
  }

  /** Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink). */
  export function strtShrinkMetaTarget(meta: readonly bigint[]): bigint {
    const icap = al_vec_ref(meta, smOffIcap());
    const need = al_wrap((al_vec_ref(meta, smOffCnt()) << 2n));
    const p = etsPow2Cap(((need < 16n) ? 16n : need), smMaxCap());
    if ((p < icap)) {
      return icap;
    } else {
      return p;
    }
  }

  /** True when live slab bytes fall to 0 or <= 25% of slab capacity above init-slab. */
  export function strtShouldShrinkSlabP(meta: readonly bigint[], slab: Readonly<Uint8Array>): boolean {
    const scap = al_len(slab);
    const isl = al_vec_ref(meta, smOffIslab());
    const live = al_vec_ref(meta, smOffLive());
    return (
      al_bool((scap > isl)) &&
      (
        al_bool((live === 0n)) ||
        (al_bool((scap >= 4096n)) && al_bool((al_wrap((live << 2n)) <= scap)))
      )
    );
  }

  /** True when all side large values have been deleted and the backing vector holds > 32 empty slots. */
  export function strtShouldResetBigsP(meta: readonly bigint[], bigs: readonly string[]): boolean {
    return (al_bool((al_vec_ref(meta, smOffBlive()) === 0n)) && al_bool((al_len(bigs) > 32n)));
  }

  /** Pack (h31, klen, vlen) for an inline (< 1024 B) value into a positive 59-bit slot tag. */
  // local
  function packInlineTag(h31: bigint, klen: bigint, vlen: bigint): bigint {
    if ((klen < smLarge())) {
      return (al_wrap((h31 << 28n)) | (al_wrap((klen << 14n)) | vlen));
    } else {
      return (al_wrap((h31 << 28n)) | 268435455n);
    }
  }

  /** Pack (h31, klen) for a side-arena (>= 1024 B) value into a positive 59-bit slot tag. */
  // local
  function packSideTag(h31: bigint, klen: bigint): bigint {
    const kt = ((klen < smLarge()) ? klen : smLarge());
    return (al_wrap((h31 << 28n)) | (al_wrap((kt << 14n)) | smSideVal()));
  }

  /** True iff tag denotes a large key (>= 16383 B) with a u32 klen header in slab. */
  // local
  function tagLargeKeyP(tag: bigint): boolean {
    return al_bool((((tag >> 14n) & smLarge()) === smLarge()));
  }

  /** True iff tag denotes a value stored zero-copy in side bigs[vid]. */
  // local
  function tagSideValP(tag: bigint): boolean {
    return al_bool(((tag & smLarge()) === smSideVal()));
  }

  /** Extract 31-bit hash tag from slot tag. */
  // local
  function tagH31(tag: bigint): bigint {
    return (tag >> 28n);
  }

  /** Extract inline klen (valid when not tag-large-key-p). */
  // local
  function tagKlen(tag: bigint): bigint {
    return ((tag >> 14n) & smLarge());
  }

  /** Extract inline vlen (valid when neither tag-large-key-p nor tag-side-val-p). */
  // local
  function tagVlen(tag: bigint): bigint {
    return (tag & smLarge());
  }

  /** Total bytes required in slab for a (klen, vlen) entry (side values take only 4 B for u32 vid). */
  export function strtEntryNeed(klen: bigint, vlen: bigint): bigint {
    if ((vlen >= strtSideThresh())) {
      if ((klen < smLarge())) {
        return al_wrap((klen + 4n));
      } else {
        return al_wrap((8n + klen));
      }
    } else if ((klen < smLarge())) {
      return al_wrap((klen + vlen));
    } else {
      return al_wrap((8n + al_wrap((klen + vlen))));
    }
  }

  /** Total bytes currently occupied in slab by slot s. */
  export function strtSlotEntryBytes(meta: readonly bigint[], slab: Readonly<Uint8Array>, s: bigint): bigint {
    const moff = al_wrap((smOffSlots() + al_wrap((s << 1n))));
    const tag = al_vec_ref(meta, moff);
    const soff = al_vec_ref(meta, al_wrap((moff + 1n)));
    if (al_truthy(tagSideValP(tag))) {
      if (al_truthy(tagLargeKeyP(tag))) {
        return al_wrap((8n + u8VecU32At(slab, soff)));
      } else {
        return al_wrap((tagKlen(tag) + 4n));
      }
    } else if (al_truthy(tagLargeKeyP(tag))) {
      return al_wrap((8n + al_wrap((u8VecU32At(slab, soff) + u8VecU32At(slab, al_wrap((soff + 4n)))))));
    } else {
      return al_wrap((tagKlen(tag) + tagVlen(tag)));
    }
  }

  /** Return side-arena value index vid >= 0 for slot s, or -1 if slot s stores its value inline in slab. */
  export function strtSlotSideVid(meta: readonly bigint[], slab: Readonly<Uint8Array>, s: bigint): bigint {
    const moff = al_wrap((smOffSlots() + al_wrap((s << 1n))));
    const tag = al_vec_ref(meta, moff);
    if ((!al_truthy(tagSideValP(tag)))) {
      return -1n;
    } else {
      const soff = al_vec_ref(meta, al_wrap((moff + 1n)));
      if (al_truthy(tagLargeKeyP(tag))) {
        return u8VecU32At(slab, al_wrap((soff + 4n)));
      } else {
        return u8VecU32At(slab, al_wrap((soff + tagKlen(tag))));
      }
    }
  }

  /** Materialize n bytes at slab[off..off+n) into an immutable str while borrowing slab (used for <1 KiB only). */
  // local
  function slabReadStr(slab: Readonly<Uint8Array>, off: bigint, n: bigint): string {
    if ((n === 0n)) {
      return "";
    } else if ((n === 1n)) {
      return bytesByte(al_vec_ref(slab, off));
    } else if ((n === 4n)) {
      return bytesU32(u8VecU32At(slab, off));
    } else {
      return bytesFromTvec(alVecSub(slab, off, al_wrap((off + n))), 0n, n);
    }
  }

  /** Tail-recursive 7-byte u56 chunk comparison for strings longer than 14 bytes. */
  // local
  function slabEqLong(slab: Readonly<Uint8Array>, off: bigint, s: string, i: bigint, n: bigint): boolean {
    if ((al_wrap((i + 7n)) > n)) {
      const tail_2 = al_wrap((n - 7n));
      return al_bool((u8VecU56At(slab, al_wrap((off + tail_2))) === bytesU56At(s, tail_2)));
    } else if ((u8VecU56At(slab, al_wrap((off + i))) === bytesU56At(s, i))) {
      return slabEqLong(slab, off, s, al_wrap((i + 7n)), n);
    } else {
      return null;
    }
  }

  /** Zero-allocation inline byte comparison of slab[off..off+n) against str s of length n. */
  // local
  function slabEqStr(slab: Readonly<Uint8Array>, off: bigint, s: string, n: bigint): boolean {
    if ((n === 0n)) {
      return true;
    } else if ((n === 1n)) {
      return al_bool((al_vec_ref(slab, off) === al_at(s, 0n)));
    } else if ((n === 2n)) {
      return al_bool((u8VecU16At(slab, off) === bytesU16At(s, 0n)));
    } else if ((n === 3n)) {
      return (
        al_bool((u8VecU16At(slab, off) === bytesU16At(s, 0n))) &&
        al_bool((al_vec_ref(slab, al_wrap((off + 2n))) === al_at(s, 2n)))
      );
    } else if ((n <= 6n)) {
      const d = al_wrap((n - 4n));
      return (
        al_bool((u8VecU32At(slab, off) === bytesU32At(s, 0n))) &&
        al_bool((u8VecU32At(slab, al_wrap((off + d))) === bytesU32At(s, d)))
      );
    } else if ((n === 7n)) {
      return al_bool((u8VecU56At(slab, off) === bytesU56At(s, 0n)));
    } else if ((n <= 14n)) {
      const d = al_wrap((n - 7n));
      return (
        al_bool((u8VecU56At(slab, off) === bytesU56At(s, 0n))) &&
        al_bool((u8VecU56At(slab, al_wrap((off + d))) === bytesU56At(s, d)))
      );
    } else {
      return slabEqLong(slab, off, s, 0n, n);
    }
  }

  /** Check whether occupied slot with (tag, soff) matches (key, klen, h31). */
  // local
  function slotKeyMatchP(slab: Readonly<Uint8Array>, tag: bigint, soff: bigint, key: string, klen: bigint, h31: bigint): boolean {
    if ((!(tagH31(tag) === h31))) {
      return null;
    } else if (al_truthy(tagLargeKeyP(tag))) {
      return ((u8VecU32At(slab, soff) === klen) ? slabEqStr(slab, al_wrap((soff + 8n)), key, klen) : null);
    } else {
      return ((tagKlen(tag) === klen) ? slabEqStr(slab, soff, key, klen) : null);
    }
  }

  /** Linear probe for small key (klen < 16383): checks both h31 and klen in one integer compare. */
  // local
  function strtProbeSmall(meta: readonly bigint[], slab: Readonly<Uint8Array>, mask: bigint, key: string, klen: bigint, wantHk: bigint, h31: bigint, slot: bigint): bigint {
    const moff = al_wrap((smOffSlots() + al_wrap((slot << 1n))));
    const tag = al_vec_ref(meta, moff);
    if ((tag === 0n)) {
      return al_wrap((-1n - slot));
    } else if ((((tag >> 14n) === wantHk) &&
      al_truthy(slabEqStr(slab, al_vec_ref(meta, al_wrap((moff + 1n))), key, klen)))) {
      return slot;
    } else {
      return strtProbeSmall(meta, slab, mask, key, klen, wantHk, h31, (al_wrap((slot + 1n)) & mask));
    }
  }

  /** Linear probe for large key (klen >= 16383). */
  // local
  function strtProbeLarge(meta: readonly bigint[], slab: Readonly<Uint8Array>, mask: bigint, key: string, klen: bigint, h31: bigint, slot: bigint): bigint {
    const moff = al_wrap((smOffSlots() + al_wrap((slot << 1n))));
    const tag = al_vec_ref(meta, moff);
    if ((tag === 0n)) {
      return al_wrap((-1n - slot));
    } else if (al_truthy(slotKeyMatchP(slab, tag, al_vec_ref(meta, al_wrap((moff + 1n))), key, klen, h31))) {
      return slot;
    } else {
      return strtProbeLarge(meta, slab, mask, key, klen, h31, (al_wrap((slot + 1n)) & mask));
    }
  }

  /** Locate string key: returns slot >= 0 on hit, or -(empty_slot + 1) < 0 on miss. */
  export function strtFindSlot(meta: readonly bigint[], slab: Readonly<Uint8Array>, key: string, h31: bigint): bigint {
    const mask = al_vec_ref(meta, smOffMask());
    const klen = al_len(key);
    if ((klen < smLarge())) {
      return strtProbeSmall(meta, slab, mask, key, klen, (al_wrap((h31 << 14n)) | klen), h31, (h31 & mask));
    } else {
      return strtProbeLarge(meta, slab, mask, key, klen, h31, (h31 & mask));
    }
  }

  /** Return the stored value at occupied slot s (zero-copy from bigs for >=1 KiB values). */
  export function strtSlotValAt(meta: readonly bigint[], slab: Readonly<Uint8Array>, bigs: readonly string[], s: bigint): string {
    const moff = al_wrap((smOffSlots() + al_wrap((s << 1n))));
    const tag = al_vec_ref(meta, moff);
    const soff = al_vec_ref(meta, al_wrap((moff + 1n)));
    if (al_truthy(tagSideValP(tag))) {
      const vid = (
        al_truthy(tagLargeKeyP(tag))
          ? u8VecU32At(slab, al_wrap((soff + 4n)))
          : u8VecU32At(slab, al_wrap((soff + tagKlen(tag))))
      );
      return al_vec_ref(bigs, vid);
    } else if (al_truthy(tagLargeKeyP(tag))) {
      const kl = u8VecU32At(slab, soff);
      const vl = u8VecU32At(slab, al_wrap((soff + 4n)));
      return slabReadStr(slab, al_wrap((al_wrap((soff + 8n)) + kl)), vl);
    } else {
      return slabReadStr(slab, al_wrap((soff + tagKlen(tag))), tagVlen(tag));
    }
  }

  /** Lookup string key in O(1), returning stored value (zero-copy for >=1 KiB) or nil if absent. */
  export function strtGet(meta: readonly bigint[], slab: Readonly<Uint8Array>, bigs: readonly string[], key: string, h31: bigint): string | null {
    const r = strtFindSlot(meta, slab, key, h31);
    if ((r >= 0n)) {
      return strtSlotValAt(meta, slab, bigs, r);
    } else {
      return null;
    }
  }

  /** Return t iff string key is present. */
  export function strtHas(meta: readonly bigint[], slab: Readonly<Uint8Array>, key: string, h31: bigint): boolean {
    return al_bool((strtFindSlot(meta, slab, key, h31) >= 0n));
  }

  /** True iff updating occupied inline slot s with a small value (<1024 B) fits in place in slab. */
  export function strtSlotInplaceOkP(meta: readonly bigint[], s: bigint, newVlen: bigint): boolean {
    const tag = al_vec_ref(meta, al_wrap((smOffSlots() + al_wrap((s << 1n)))));
    return (
      al_bool((!al_truthy(tagLargeKeyP(tag)))) &&
      (
        al_bool((!al_truthy(tagSideValP(tag)))) &&
        (al_bool((newVlen < strtSideThresh())) && al_bool((newVlen <= tagVlen(tag))))
      )
    );
  }

  /** Overwrite an existing inline slot's value bytes in place in slab (0 bump advance). */
  /** @unique slab: !u8-vec, -> !u8-vec */
  export function strtWriteSlabValInplace(meta: readonly bigint[], slab: Uint8Array, s: bigint, val: string): Uint8Array {
    const vl = al_len(val);
    if ((vl === 0n)) {
      return slab;
    } else {
      const moff = al_wrap((smOffSlots() + al_wrap((s << 1n))));
      const kl = tagKlen(al_vec_ref(meta, moff));
      const soff = al_vec_ref(meta, al_wrap((moff + 1n)));
      return u8VecCopyStr(slab, al_wrap((soff + kl)), val);
    }
  }

  /** Update meta tag and live byte count after an in-place inline value overwrite at slot s. */
  /** @unique meta: !i64-vec, -> !i64-vec */
  export function strtMetaUpdateInplace(meta: bigint[], s: bigint, h31: bigint, newVlen: bigint): bigint[] {
    const moff = al_wrap((smOffSlots() + al_wrap((s << 1n))));
    const tag = al_vec_ref(meta, moff);
    const kl = tagKlen(tag);
    const oldVl = tagVlen(tag);
    const live = al_vec_ref(meta, smOffLive());
    const nt = packInlineTag(h31, kl, newVlen);
    return i64VecSet(i64VecSet(meta, moff, nt), smOffLive(), al_wrap((live - al_wrap((oldVl - newVlen)))));
  }

  /** True iff appending need bytes fits in slab without compaction or growth. */
  export function strtSlabFitsP(meta: readonly bigint[], slab: Readonly<Uint8Array>, need: bigint): boolean {
    return al_bool((al_wrap((al_vec_ref(meta, smOffUsed()) + need)) <= al_len(slab)));
  }

  /** True iff compacting dead slab bytes (dead >= live or hitting 256 MiB) should run instead of growing. */
  export function strtSlabShouldCompactP(meta: readonly bigint[], slab: Readonly<Uint8Array>, need: bigint): boolean {
    const live = al_vec_ref(meta, smOffLive());
    const used = al_vec_ref(meta, smOffUsed());
    return (
      al_bool((al_wrap((live + need)) <= smMaxSlab())) &&
      (al_bool((al_wrap((used - live)) >= live)) || al_bool((al_wrap((used + need)) > smMaxSlab())))
    );
  }

  /** Compute 64-byte-aligned slab capacity >= max(256, min-bytes), capped at 256 MiB. */
  export function strtSlabTargetCap(minBytes: bigint): bigint {
    if ((minBytes > smMaxSlab())) {
      throw new Error("acr_ets_core: string shard slab capacity exceeded");
    } else {
      const a = align64(((minBytes < 256n) ? 256n : minBytes));
      if ((a > smMaxSlab())) {
        return smMaxSlab();
      } else {
        return a;
      }
    }
  }

  /** Compaction Pass 1: copy all live entries sequentially into fresh nslab while borrowing meta & old-slab. */
  // local
  /** @unique nslab: !u8-vec, -> !u8-vec */
  function strtCompactSlabLoop(meta: readonly bigint[], oslab: Readonly<Uint8Array>, nslab: Uint8Array, s: bigint, cap: bigint, cur: bigint): Uint8Array {
    if ((s >= cap)) {
      return nslab;
    } else {
      const moff = al_wrap((smOffSlots() + al_wrap((s << 1n))));
      const tag = al_vec_ref(meta, moff);
      if ((tag === 0n)) {
        return strtCompactSlabLoop(meta, oslab, nslab, al_wrap((s + 1n)), cap, cur);
      } else {
        const soff = al_vec_ref(meta, al_wrap((moff + 1n)));
        const eb = strtSlotEntryBytes(meta, oslab, s);
        const ns1: Uint8Array = ((eb > 0n) ? u8VecCopy(nslab, cur, oslab, soff, eb) : nslab); // !unique
        return strtCompactSlabLoop(meta, oslab, ns1, al_wrap((s + 1n)), cap, al_wrap((cur + eb)));
      }
    }
  }

  /** Allocate and populate a compacted slab targeting ~1.25x (live + need) bytes (tight memory footprint). */
  /** @unique -> !u8-vec */
  export function strtCompactSlab(meta: readonly bigint[], oslab: Readonly<Uint8Array>, need: bigint): Uint8Array {
    const live = al_vec_ref(meta, smOffLive());
    const isl = al_vec_ref(meta, smOffIslab());
    const req = al_wrap((live + need));
    const pad = al_wrap((req + (req >> 2n)));
    const want = ((pad < isl) ? isl : pad);
    const tcap = strtSlabTargetCap(((want > smMaxSlab()) ? req : want));
    return strtCompactSlabLoop(meta, oslab, new Uint8Array(al_idx(tcap)).fill(Number(0n)), 0n, al_vec_ref(meta, smOffCap()), 0n);
  }

  /** Allocate and populate a shrunk slab targeting max(init-slab, ~1.5x live bytes) after mass deletes. */
  /** @unique -> !u8-vec */
  export function strtShrinkSlab(meta: readonly bigint[], oslab: Readonly<Uint8Array>): Uint8Array {
    const live = al_vec_ref(meta, smOffLive());
    const isl = al_vec_ref(meta, smOffIslab());
    const want = al_wrap((live + (live >> 1n)));
    const tcap = strtSlabTargetCap(((want < isl) ? isl : want));
    return strtCompactSlabLoop(meta, oslab, new Uint8Array(al_idx(tcap)).fill(Number(0n)), 0n, al_vec_ref(meta, smOffCap()), 0n);
  }

  /** Compaction Pass 2: rewrite each live slot's slab_off to match compacted layout and reset used=live. */
  // local
  /** @unique meta: !i64-vec, -> !i64-vec */
  function strtCompactMetaLoop(meta: bigint[], oslab: Readonly<Uint8Array>, s: bigint, cap: bigint, cur: bigint): bigint[] {
    if ((s >= cap)) {
      return i64VecSet(i64VecSet(meta, smOffUsed(), cur), smOffLive(), cur);
    } else {
      const moff = al_wrap((smOffSlots() + al_wrap((s << 1n))));
      const tag = al_vec_ref(meta, moff);
      if ((tag === 0n)) {
        return strtCompactMetaLoop(meta, oslab, al_wrap((s + 1n)), cap, cur);
      } else {
        const eb = strtSlotEntryBytes(meta, oslab, s);
        return strtCompactMetaLoop(i64VecSet(meta, al_wrap((moff + 1n)), cur), oslab, al_wrap((s + 1n)), cap, al_wrap((cur + eb)));
      }
    }
  }

  /** Rewrite slot offsets in meta after strt-compact-slab or strt-shrink-slab while old slab is borrowed. */
  /** @unique meta: !i64-vec, -> !i64-vec */
  export function strtCompactMeta(meta: bigint[], oslab: Readonly<Uint8Array>): bigint[] {
    const cap = al_vec_ref(meta, smOffCap());
    return strtCompactMetaLoop(meta, oslab, 0n, cap, 0n);
  }

  /** Grow slab by ~1.5x (up to 256 MiB) and bulk-copy used bytes via u8-vec-copy. */
  /** @unique -> !u8-vec */
  export function strtGrowSlab(slab: Readonly<Uint8Array>, used: bigint, need: bigint): Uint8Array {
    const scap = al_len(slab);
    const g15 = al_wrap((scap + (scap >> 1n)));
    const req = al_wrap((used + need));
    const reqp = al_wrap((req + (req >> 3n)));
    const want = ((g15 > reqp) ? g15 : reqp);
    const ncap = strtSlabTargetCap(((want > smMaxSlab()) ? req : want));
    const ns: Uint8Array = new Uint8Array(al_idx(ncap)).fill(Number(0n)); // !unique
    if ((used > 0n)) {
      return u8VecCopy(ns, 0n, slab, 0n, used);
    } else {
      return ns;
    }
  }

  /** Append inline (<1024 B val) (key, val) entry into slab at offset off. */
  /** @unique slab: !u8-vec, -> !u8-vec */
  export function strtWriteSlabEntry(slab: Uint8Array, off: bigint, key: string, val: string): Uint8Array {
    const kl = al_len(key);
    const vl = al_len(val);
    if ((kl < smLarge())) {
      const s1: Uint8Array = ((kl > 0n) ? u8VecCopyStr(slab, off, key) : slab); // !unique
      if ((vl > 0n)) {
        return u8VecCopyStr(s1, al_wrap((off + kl)), val);
      } else {
        return s1;
      }
    } else {
      const s0: Uint8Array = u8VecSetU32(u8VecSetU32(slab, off, kl), al_wrap((off + 4n)), vl); // !unique
      const s1: Uint8Array = ((kl > 0n) ? u8VecCopyStr(s0, al_wrap((off + 8n)), key) : s0); // !unique
      if ((vl > 0n)) {
        return u8VecCopyStr(s1, al_wrap((al_wrap((off + 8n)) + kl)), val);
      } else {
        return s1;
      }
    }
  }

  /** Append side-arena (>=1024 B val) entry ([key][u32 vid] or [u32 klen][u32 vid][key]) into slab at off. */
  /** @unique slab: !u8-vec, -> !u8-vec */
  export function strtWriteSlabSideEntry(slab: Uint8Array, off: bigint, key: string, vid: bigint): Uint8Array {
    const kl = al_len(key);
    if ((kl < smLarge())) {
      const s1: Uint8Array = ((kl > 0n) ? u8VecCopyStr(slab, off, key) : slab); // !unique
      return u8VecSetU32(s1, al_wrap((off + kl)), vid);
    } else {
      const s0: Uint8Array = u8VecSetU32(u8VecSetU32(slab, off, kl), al_wrap((off + 4n)), vid); // !unique
      if ((kl > 0n)) {
        return u8VecCopyStr(s0, al_wrap((off + 8n)), key);
      } else {
        return s0;
      }
    }
  }

  /** Write inline-val slot s and update cnt/used/live (old-bytes=0 on fresh insert). */
  /** @unique meta: !i64-vec, -> !i64-vec */
  export function strtMetaWriteSlot(meta: bigint[], s: bigint, h31: bigint, klen: bigint, vlen: bigint, newOff: bigint, need: bigint, oldBytes: bigint, isNew: boolean): bigint[] {
    const moff = al_wrap((smOffSlots() + al_wrap((s << 1n))));
    const tag = packInlineTag(h31, klen, vlen);
    const cnt = al_vec_ref(meta, smOffCnt());
    const live = al_vec_ref(meta, smOffLive());
    const m1: bigint[] = i64VecSet(i64VecSet(meta, moff, tag), al_wrap((moff + 1n)), newOff); // !unique
    const m2: bigint[] = i64VecSet(
      i64VecSet(m1, smOffUsed(), al_wrap((newOff + need))),
      smOffLive(),
      al_wrap((al_wrap((live - oldBytes)) + need))
    ); // !unique
    if (al_truthy(isNew)) {
      return i64VecSet(m2, smOffCnt(), al_wrap((cnt + 1n)));
    } else {
      return m2;
    }
  }

  /** Write side-val slot s and update cnt/used/live (old-bytes=0 on fresh insert). */
  /** @unique meta: !i64-vec, -> !i64-vec */
  export function strtMetaWriteSideSlot(meta: bigint[], s: bigint, h31: bigint, klen: bigint, newOff: bigint, need: bigint, oldBytes: bigint, isNew: boolean): bigint[] {
    const moff = al_wrap((smOffSlots() + al_wrap((s << 1n))));
    const tag = packSideTag(h31, klen);
    const cnt = al_vec_ref(meta, smOffCnt());
    const live = al_vec_ref(meta, smOffLive());
    const m1: bigint[] = i64VecSet(i64VecSet(meta, moff, tag), al_wrap((moff + 1n)), newOff); // !unique
    const m2: bigint[] = i64VecSet(
      i64VecSet(m1, smOffUsed(), al_wrap((newOff + need))),
      smOffLive(),
      al_wrap((al_wrap((live - oldBytes)) + need))
    ); // !unique
    if (al_truthy(isNew)) {
      return i64VecSet(m2, smOffCnt(), al_wrap((cnt + 1n)));
    } else {
      return m2;
    }
  }

  /** Update meta counters when allocating one side large-value slot (from bfree if non-empty, else bump). */
  /** @unique meta: !i64-vec, -> !i64-vec */
  export function strtMetaAllocBig(meta: bigint[], fromFree: boolean): bigint[] {
    const blive = al_vec_ref(meta, smOffBlive());
    if (al_truthy(fromFree)) {
      const bf = al_vec_ref(meta, smOffBfree());
      return i64VecSet(i64VecSet(meta, smOffBfree(), al_wrap((bf - 1n))), smOffBlive(), al_wrap((blive + 1n)));
    } else {
      const blen = al_vec_ref(meta, smOffBlen());
      return i64VecSet(i64VecSet(meta, smOffBlen(), al_wrap((blen + 1n))), smOffBlive(), al_wrap((blive + 1n)));
    }
  }

  /** Update meta counters when freeing one side large-value slot onto bfree. */
  /** @unique meta: !i64-vec, -> !i64-vec */
  export function strtMetaFreeBig(meta: bigint[]): bigint[] {
    const bf = al_vec_ref(meta, smOffBfree());
    const blive = al_vec_ref(meta, smOffBlive());
    return i64VecSet(
      i64VecSet(meta, smOffBfree(), al_wrap((bf + 1n))),
      smOffBlive(),
      ((blive > 0n) ? al_wrap((blive - 1n)) : 0n)
    );
  }

  /** Reset side-arena bump/freelist counters after reclaiming an empty bigs vector. */
  /** @unique meta: !i64-vec, -> !i64-vec */
  export function strtMetaResetBigs(meta: bigint[]): bigint[] {
    return i64VecSet(i64VecSet(meta, smOffBlen(), 0n), smOffBfree(), 0n);
  }

  /** Copy [i..n) entries from src string vector into fresh dst string vector. */
  // local
  /** @unique dst: (!vec str), -> (!vec str) */
  function copyStrVec(src: readonly string[], dst: readonly string[], i: bigint, n: bigint): readonly string[] {
    if ((i >= n)) {
      return dst;
    } else {
      return copyStrVec(src, vecSet(dst, i, al_vec_ref(src, i)), al_wrap((i + 1n)), n);
    }
  }

  /** Grow side bigs vector by ~1.5x (min 16, max 8,388,608) while preserving indices. */
  /** @unique -> (!vec str) */
  export function strtGrowBigs(bigs: readonly string[]): readonly string[] {
    const ocap = al_len(bigs);
    const g15 = ((ocap < 16n) ? 16n : al_wrap((ocap + (ocap >> 1n))));
    const ncap = ((g15 > smMaxBigs()) ? smMaxBigs() : g15);
    return copyStrVec(bigs, new Array(al_idx(ncap)).fill(""), 0n, ocap);
  }

  /** Copy [i..n) entries from src i32-vec into fresh dst i32-vec. */
  // local
  /** @unique dst: !i32-vec, -> !i32-vec */
  function copyI32Vec(src: Readonly<Int32Array>, dst: Int32Array, i: bigint, n: bigint): Int32Array {
    if ((i >= n)) {
      return dst;
    } else {
      return copyI32Vec(src, i32VecSet(dst, i, al_vec_ref(src, i)), al_wrap((i + 1n)), n);
    }
  }

  /** Grow bfree i32-vec to match ncap (matching bigs capacity so freeing never overflows bfree). */
  /** @unique -> !i32-vec */
  export function strtGrowBfree(bfree: Readonly<Int32Array>, bfreeLen: bigint, ncap: bigint): Int32Array {
    return copyI32Vec(bfree, new Int32Array(al_idx(ncap)).fill(Number(0n)), 0n, bfreeLen);
  }

  /** Rehash one (tag, soff) slot into an empty bucket of resized meta dst. */
  // local
  /** @unique dst: !i64-vec, -> !i64-vec */
  function strtRehashPut(dst: bigint[], tag: bigint, soff: bigint, slot: bigint, nmask: bigint): bigint[] {
    const moff = al_wrap((smOffSlots() + al_wrap((slot << 1n))));
    if ((al_vec_ref(dst, moff) === 0n)) {
      return i64VecSet(i64VecSet(dst, moff, tag), al_wrap((moff + 1n)), soff);
    } else {
      return strtRehashPut(dst, tag, soff, (al_wrap((slot + 1n)) & nmask), nmask);
    }
  }

  /** Single-pass meta resize loop: rehashes directly from stored h31 without touching slab. */
  // local
  /** @unique dst: !i64-vec, -> !i64-vec */
  function strtMetaResizeLoop(old: readonly bigint[], dst: bigint[], i: bigint, ocap: bigint, nmask: bigint): bigint[] {
    if ((i >= ocap)) {
      return dst;
    } else {
      const moff = al_wrap((smOffSlots() + al_wrap((i << 1n))));
      const tag = al_vec_ref(old, moff);
      if ((tag === 0n)) {
        return strtMetaResizeLoop(old, dst, al_wrap((i + 1n)), ocap, nmask);
      } else {
        const soff = al_vec_ref(old, al_wrap((moff + 1n)));
        return strtMetaResizeLoop(old, strtRehashPut(dst, tag, soff, (tagH31(tag) & nmask), nmask), al_wrap((i + 1n)), ocap, nmask);
      }
    }
  }

  /** Allocate a string metadata table of capacity ncap and rehash all entries in one pass (preserving headers). */
  /** @unique -> !i64-vec */
  export function strtMetaResizeCopy(old: readonly bigint[], ncap: bigint): bigint[] {
    if ((ncap > smMaxCap())) {
      throw new Error("acr_ets_core: string shard capacity exceeded");
    } else {
      const ocap = al_vec_ref(old, smOffCap());
      const nmask = al_wrap((ncap - 1n));
      const d0: bigint[] = new Array(al_idx(al_wrap((smOffSlots() + al_wrap((ncap << 1n)))))).fill(0n); // !unique
      const d1: bigint[] = i64VecSet(
        i64VecSet(i64VecSet(d0, smOffCap(), ncap), smOffMask(), nmask),
        smOffCnt(),
        al_vec_ref(old, smOffCnt())
      ); // !unique
      const d2: bigint[] = i64VecSet(
        i64VecSet(
          i64VecSet(d1, smOffUsed(), al_vec_ref(old, smOffUsed())),
          smOffLive(),
          al_vec_ref(old, smOffLive())
        ),
        smOffBlen(),
        al_vec_ref(old, smOffBlen())
      ); // !unique
      const d3: bigint[] = i64VecSet(
        i64VecSet(
          i64VecSet(d2, smOffBlive(), al_vec_ref(old, smOffBlive())),
          smOffSeed(),
          al_vec_ref(old, smOffSeed())
        ),
        smOffBfree(),
        al_vec_ref(old, smOffBfree())
      ); // !unique
      const d4: bigint[] = i64VecSet(
        i64VecSet(d3, smOffIcap(), al_vec_ref(old, smOffIcap())),
        smOffIslab(),
        al_vec_ref(old, smOffIslab())
      ); // !unique
      return strtMetaResizeLoop(old, d4, 0n, ocap, nmask);
    }
  }

  /** Allocate a 2x-capacity string metadata table and rehash all entries in one pass. */
  /** @unique -> !i64-vec */
  export function strtMetaGrowCopy(old: readonly bigint[]): bigint[] {
    const ocap = al_vec_ref(old, smOffCap());
    if ((ocap >= smMaxCap())) {
      throw new Error("acr_ets_core: string shard capacity exceeded");
    } else {
      return strtMetaResizeCopy(old, al_wrap((ocap << 1n)));
    }
  }

  /** Find the exact slot in resized nmeta carrying (tag, soff) by probing from (tag-h31 & nmask). */
  // local
  function strtFindBySoff(nmeta: readonly bigint[], tag: bigint, soff: bigint, slot: bigint, nmask: bigint): bigint {
    const moff = al_wrap((smOffSlots() + al_wrap((slot << 1n))));
    const nt = al_vec_ref(nmeta, moff);
    if ((nt === 0n)) {
      return -1n;
    } else if (((nt === tag) && (al_vec_ref(nmeta, al_wrap((moff + 1n))) === soff))) {
      return slot;
    } else {
      return strtFindBySoff(nmeta, tag, soff, (al_wrap((slot + 1n)) & nmask), nmask);
    }
  }

  /** Remap TTL node back-index array from old meta slots to resized nmeta slots. */
  /** @unique ntn: !i32-vec, -> !i32-vec */
  export function strtRemapTnodes(old: readonly bigint[], nmeta: readonly bigint[], otn: Readonly<Int32Array>, ntn: Int32Array, i: bigint, ocap: bigint): Int32Array {
    if ((i >= ocap)) {
      return ntn;
    } else {
      const nid = al_vec_ref(otn, i);
      if ((nid < 0n)) {
        return strtRemapTnodes(old, nmeta, otn, ntn, al_wrap((i + 1n)), ocap);
      } else {
        const moff = al_wrap((smOffSlots() + al_wrap((i << 1n))));
        const tag = al_vec_ref(old, moff);
        const soff = al_vec_ref(old, al_wrap((moff + 1n)));
        const nmask = al_vec_ref(nmeta, smOffMask());
        const ns = strtFindBySoff(nmeta, tag, soff, (tagH31(tag) & nmask), nmask);
        return strtRemapTnodes(old, nmeta, otn, ((ns >= 0n) ? i32VecSet(ntn, ns, nid) : ntn), al_wrap((i + 1n)), ocap);
      }
    }
  }

  /** Remap timing-wheel ht-slot back-pointers from old meta slots to resized nmeta slots. */
  /** @unique w: !i64-vec, -> !i64-vec */
  export function strtRemapWheel(old: readonly bigint[], nmeta: readonly bigint[], otn: Readonly<Int32Array>, w: bigint[], i: bigint, ocap: bigint): bigint[] {
    if ((i >= ocap)) {
      return w;
    } else {
      const nid = al_vec_ref(otn, i);
      if ((nid < 0n)) {
        return strtRemapWheel(old, nmeta, otn, w, al_wrap((i + 1n)), ocap);
      } else {
        const moff = al_wrap((smOffSlots() + al_wrap((i << 1n))));
        const tag = al_vec_ref(old, moff);
        const soff = al_vec_ref(old, al_wrap((moff + 1n)));
        const nmask = al_vec_ref(nmeta, smOffMask());
        const ns = strtFindBySoff(nmeta, tag, soff, (tagH31(tag) & nmask), nmask);
        return strtRemapWheel(old, nmeta, otn, ((ns >= 0n) ? wh.wheelSetHt(w, nid, ns) : w), al_wrap((i + 1n)), ocap);
      }
    }
  }

  /** Backward-shift Pass 1 (TTL active): update wheel ht-slot back-pointers using unmodified meta. */
  // local
  /** @unique w: !i64-vec, -> !i64-vec */
  function strtShWhLoop(meta: readonly bigint[], tn: Readonly<Int32Array>, w: bigint[], mask: bigint, hole: bigint, cur: bigint): bigint[] {
    const tag = al_vec_ref(meta, al_wrap((smOffSlots() + al_wrap((cur << 1n)))));
    if ((tag === 0n)) {
      return w;
    } else if (al_truthy(shiftNeededP(hole, cur, (tagH31(tag) & mask), mask))) {
      const nid = al_vec_ref(tn, cur);
      const w1: bigint[] = ((nid >= 0n) ? wh.wheelSetHt(w, nid, hole) : w); // !unique
      return strtShWhLoop(meta, tn, w1, mask, cur, (al_wrap((cur + 1n)) & mask));
    } else {
      return strtShWhLoop(meta, tn, w, mask, hole, (al_wrap((cur + 1n)) & mask));
    }
  }

  /** Update timing-wheel ht-slot back-pointers prior to deleting slot hole from string meta. */
  /** @unique w: !i64-vec, -> !i64-vec */
  export function strtShiftWheel(meta: readonly bigint[], tn: Readonly<Int32Array>, w: bigint[], hole: bigint): bigint[] {
    const mask = al_vec_ref(meta, smOffMask());
    return strtShWhLoop(meta, tn, w, mask, hole, (al_wrap((hole + 1n)) & mask));
  }

  /** Backward-shift Pass 2 (TTL active): shift tnodes entries and clear vacated tail to -1. */
  // local
  /** @unique tn: !i32-vec, -> !i32-vec */
  function strtShTnLoop(meta: readonly bigint[], tn: Int32Array, mask: bigint, hole: bigint, cur: bigint): Int32Array {
    const tag = al_vec_ref(meta, al_wrap((smOffSlots() + al_wrap((cur << 1n)))));
    if ((tag === 0n)) {
      return i32VecSet(tn, hole, -1n);
    } else if (al_truthy(shiftNeededP(hole, cur, (tagH31(tag) & mask), mask))) {
      const nid = al_vec_ref(tn, cur);
      return strtShTnLoop(meta, i32VecSet(tn, hole, nid), mask, cur, (al_wrap((cur + 1n)) & mask));
    } else {
      return strtShTnLoop(meta, tn, mask, hole, (al_wrap((cur + 1n)) & mask));
    }
  }

  /** Shift TTL node index side array prior to deleting slot hole from string meta. */
  /** @unique tn: !i32-vec, -> !i32-vec */
  export function strtShiftTnodes(meta: readonly bigint[], tn: Int32Array, hole: bigint): Int32Array {
    const mask = al_vec_ref(meta, smOffMask());
    return strtShTnLoop(meta, tn, mask, hole, (al_wrap((hole + 1n)) & mask));
  }

  /** Backward-shift Pass 3: shift [tag, slab_off] slots in meta and zero vacated tail (0 tombstones). */
  // local
  /** @unique meta: !i64-vec, -> !i64-vec */
  function strtShMetaLoop(meta: bigint[], mask: bigint, hole: bigint, cur: bigint): bigint[] {
    const coff = al_wrap((smOffSlots() + al_wrap((cur << 1n))));
    const tag = al_vec_ref(meta, coff);
    if ((tag === 0n)) {
      const hoff = al_wrap((smOffSlots() + al_wrap((hole << 1n))));
      return i64VecSet(i64VecSet(meta, hoff, 0n), al_wrap((hoff + 1n)), 0n);
    } else if (al_truthy(shiftNeededP(hole, cur, (tagH31(tag) & mask), mask))) {
      const soff = al_vec_ref(meta, al_wrap((coff + 1n)));
      const hoff = al_wrap((smOffSlots() + al_wrap((hole << 1n))));
      const m1: bigint[] = i64VecSet(i64VecSet(meta, hoff, tag), al_wrap((hoff + 1n)), soff); // !unique
      return strtShMetaLoop(m1, mask, cur, (al_wrap((cur + 1n)) & mask));
    } else {
      return strtShMetaLoop(meta, mask, hole, (al_wrap((cur + 1n)) & mask));
    }
  }

  /** Delete occupied string slot hole via backward-shift and decrement cnt and slab-live. */
  /** @unique meta: !i64-vec, -> !i64-vec */
  export function strtDelSlot(meta: bigint[], slab: Readonly<Uint8Array>, hole: bigint): bigint[] {
    const eb = strtSlotEntryBytes(meta, slab, hole);
    const mask = al_vec_ref(meta, smOffMask());
    const cnt = al_vec_ref(meta, smOffCnt());
    const live = al_vec_ref(meta, smOffLive());
    const m1: bigint[] = strtShMetaLoop(meta, mask, hole, (al_wrap((hole + 1n)) & mask)); // !unique
    return i64VecSet(
      i64VecSet(m1, smOffCnt(), ((cnt > 0n) ? al_wrap((cnt - 1n)) : 0n)),
      smOffLive(),
      ((live > eb) ? al_wrap((live - eb)) : 0n)
    );
  }

  /** Materialize the stored key string at occupied slot s. */
  // local
  function strtSlotKeyAt(meta: readonly bigint[], slab: Readonly<Uint8Array>, s: bigint): string {
    const moff = al_wrap((smOffSlots() + al_wrap((s << 1n))));
    const tag = al_vec_ref(meta, moff);
    const soff = al_vec_ref(meta, al_wrap((moff + 1n)));
    if (al_truthy(tagLargeKeyP(tag))) {
      return slabReadStr(slab, al_wrap((soff + 8n)), u8VecU32At(slab, soff));
    } else {
      return slabReadStr(slab, soff, tagKlen(tag));
    }
  }

  /** Collect all live string keys in descending slot order (O(cap), no sort or reverse). */
  // local
  function strtKeysLoop(meta: readonly bigint[], slab: Readonly<Uint8Array>, i: bigint, acc: readonly string[]): readonly string[] {
    if ((i < 0n)) {
      return acc;
    } else if ((al_vec_ref(meta, al_wrap((smOffSlots() + al_wrap((i << 1n))))) === 0n)) {
      return strtKeysLoop(meta, slab, al_wrap((i - 1n)), acc);
    } else {
      return strtKeysLoop(meta, slab, al_wrap((i - 1n)), cons(strtSlotKeyAt(meta, slab, i), acc));
    }
  }

  /** Return all live string keys currently stored in the hybrid table. */
  export function strtKeys(meta: readonly bigint[], slab: Readonly<Uint8Array>): readonly string[] {
    return strtKeysLoop(meta, slab, al_wrap((al_vec_ref(meta, smOffCap()) - 1n)), null);
  }

  /** Read all present keys from a batch list into (key . val) pairs using the table's HashDoS seed. */
  export function strtReadMany(meta: readonly bigint[], slab: Readonly<Uint8Array>, bigs: readonly string[], keys: readonly string[], acc: readonly [string, string][]): readonly [string, string][] {
    if ((keys === null)) {
      return acc;
    } else {
      const k = head(keys);
      const v = strtGet(meta, slab, bigs, k, hashStr31(hashStr60Seeded(k, strtSeed(meta))));
      return strtReadMany(meta, slab, bigs, tail(keys), ((v === null) ? acc : cons(cons(k, v), acc)));
    }
  }

}

