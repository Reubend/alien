// [Alien pure view (js) | 168 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function _alVecMax(v) {
  if (Array.isArray(v) || v instanceof Float64Array) return 33554432;
  if (v instanceof Float32Array || v instanceof Int32Array) return 134217724;
  if (v instanceof Uint8Array) return 268435456;
  return -1;
}
function alVecSub(v, lo, hi) {
  if (_alVecMax(v) < 0) throw new TypeError("vec-sub: expected vector");
  if (typeof lo !== "bigint" || typeof hi !== "bigint") throw new TypeError("index must be an integer");
  const i = Number(lo), j = Number(hi);
  if (i < 0 || j < i || j > v.length) throw new RangeError("Index out of bounds");
  return Array.isArray(v) ? v.slice(i, j) : new v.constructor(v.subarray(i, j));
}
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_ets_core

// export: ets-fx-max, ets-fx-min, ets-parse-fixnum, ets-counter-add, ets-i64-checked-add, splitmix61, splitmix61-seeded, fastrange60, hash-str60, hash-str60-seeded, hash-str31, ets-shard-idx-str, ets-shard-idx-str-seeded, ets-shard-idx-i64, ets-shard-idx-i64-seeded, ets-pow2-cap, i64t-new, i64t-new-seeded, i64t-cap, i64t-mask, i64t-size, i64t-has0, i64t-val0, i64t-nid0, i64t-set-nid0, i64t-ret0, i64t-seed, i64t-needs-grow-p, i64t-can-grow-p, i64t-should-shrink-p, i64t-shrink-target, i64t-find-slot, i64t-get, i64t-has, i64t-put-no-grow, i64t-put, i64t-resize-copy, i64t-grow-copy, i64t-remap-tnodes, i64t-remap-wheel, i64t-shift-wheel, i64t-shift-tnodes, i64t-del-slot, i64t-del-zero, i64t-del, i64t-keys, strt-side-thresh, strt-new-meta, strt-new-meta-seeded, strt-new-slab, strt-cap, strt-mask, strt-size, strt-used, strt-live, strt-seed, strt-init-slab, strt-big-len, strt-big-live, strt-bfree-len, strt-needs-grow-p, strt-can-grow-meta-p, strt-can-fit-slab-p, strt-can-alloc-big-p, strt-should-shrink-meta-p, strt-shrink-meta-target, strt-should-shrink-slab-p, strt-should-reset-bigs-p, strt-find-slot, strt-get, strt-has, strt-slot-val-at, strt-slot-side-vid, strt-slot-inplace-ok-p, strt-slot-entry-bytes, strt-entry-need, strt-slab-fits-p, strt-slab-should-compact-p, strt-slab-target-cap, strt-compact-slab, strt-shrink-slab, strt-compact-meta, strt-grow-slab, strt-write-slab-val-inplace, strt-write-slab-entry, strt-write-slab-side-entry, strt-meta-update-inplace, strt-meta-write-slot, strt-meta-write-side-slot, strt-meta-alloc-big, strt-meta-free-big, strt-meta-reset-bigs, strt-grow-bigs, strt-grow-bfree, strt-meta-resize-copy, strt-meta-grow-copy, strt-remap-tnodes, strt-remap-wheel, strt-shift-wheel, strt-shift-tnodes, strt-del-slot, strt-keys, strt-read-many

// import acr_ets_wheel as wh

/** Largest 61-bit signed fixnum (2^60 - 1). */
/** @returns {bigint} */
function acr_ets_core__etsFxMax() {
  return 1152921504606846975n;
}

/** Smallest 61-bit signed fixnum (-2^60). */
/** @returns {bigint} */
function acr_ets_core__etsFxMin() {
  return -1152921504606846976n;
}

/** Accumulate decimal digits with fixnum-only overflow check before each step; nil on bad input. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc @returns {(bigint | null)} */
function acr_ets_core__parseDigits(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const b = al_at(s, i);
    if (((b < 48n) || (b > 57n))) {
      return null;
    } else {
      const d = al_wrap((b - 48n));
      if ((acc > al_wrap(al_div(al_wrap((acr_ets_core__etsFxMax() - d)), 10n)))) {
        return null;
      } else {
        return acr_ets_core__parseDigits(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + d)));
      }
    }
  }
}

/** Parse an optionally negative decimal string into a 61-bit fixnum, or nil if invalid/out of range. */
/** @param {string} s @returns {(bigint | null)} */
function acr_ets_core__etsParseFixnum(s) {
  const n = al_len(s);
  const neg = (al_bool((n > 0n)) && al_bool((al_at(s, 0n) === 45n)));
  const start = (al_truthy(neg) ? 1n : 0n);
  if ((start >= n)) {
    return null;
  } else if (al_equal(s, "-1152921504606846976")) {
    return acr_ets_core__etsFxMin();
  } else {
    const mag = acr_ets_core__parseDigits(s, start, n, 0n);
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
/** @param {(string | null)} curText @param {bigint} delta @returns {(bigint | string)} */
function acr_ets_core__etsCounterAdd(curText, delta) {
  const cur = ((curText === null) ? 0n : acr_ets_core__etsParseFixnum(curText));
  if ((cur === null)) {
    return sym("badarg");
  } else if (((delta > 0n) && (cur > al_wrap((acr_ets_core__etsFxMax() - delta))))) {
    return sym("overflow");
  } else if (((delta < 0n) && (cur < al_wrap((acr_ets_core__etsFxMin() - delta))))) {
    return sym("overflow");
  } else {
    return al_wrap((cur + delta));
  }
}

/** Checked fixnum addition returning nil on 61-bit overflow instead of wrapping. */
/** @param {bigint} cur @param {bigint} delta @returns {(bigint | null)} */
function acr_ets_core__etsI64CheckedAdd(cur, delta) {
  if (((delta > 0n) && (cur > al_wrap((acr_ets_core__etsFxMax() - delta))))) {
    return null;
  } else if (((delta < 0n) && (cur < al_wrap((acr_ets_core__etsFxMin() - delta))))) {
    return null;
  } else {
    return al_wrap((cur + delta));
  }
}

/** Keyed 2-round 61-bit SplitMix permutation (XOR-keyed before both rounds to resist HashDoS). */
/** @param {bigint} x @param {bigint} seed @returns {bigint} */
function acr_ets_core__splitmix61Seeded(x, seed) {
  const m = 1152921504606846975n;
  const s = al_wrap(((x ^ seed) + 712545724962285505n));
  const a = ((s ^ (s >> 30n)) & m);
  const b = (al_wrap((a * 1105712113983612345n)) & m);
  const c = (al_wrap((((b ^ (b >> 27n)) ^ seed) * 346858237876965867n)) & m);
  return (c ^ (c >> 31n));
}

/** Unseeded 2-round 61-bit SplitMix hash in [0, 2^60 - 1] for deterministic standalone callers. */
/** @param {bigint} x @returns {bigint} */
function acr_ets_core__splitmix61(x) {
  return acr_ets_core__splitmix61Seeded(x, 0n);
}

/** Map non-negative 60-bit hash h60 uniformly into [0, n - 1] via single-multiply Lemire fastrange. */
/** @param {bigint} h60 @param {bigint} n @returns {bigint} */
function acr_ets_core__fastrange60(h60, n) {
  return fxmulhi(h60, n);
}

/** Keyed allocation-free 60-bit string hash: inline word loads for <= 8 B, seeded XXH32 for > 8 B. */
/** @param {string} s @param {bigint} seed @returns {bigint} */
function acr_ets_core__hashStr60Seeded(s, seed) {
  const n = al_len(s);
  if ((n === 0n)) {
    return acr_ets_core__splitmix61Seeded(0n, seed);
  } else if ((n <= 3n)) {
    const w = (al_at(s, 0n) | (al_wrap((al_at(s, (n >> 1n)) << 8n)) | (al_wrap((al_at(s, al_wrap((n - 1n))) << 16n)) | al_wrap((n << 24n)))));
    return acr_ets_core__splitmix61Seeded(w, seed);
  } else if ((n <= 8n)) {
    const m = 1152921504606846975n;
    const lo = (bytesU32At(s, 0n) ^ seed);
    const hi = (bytesU32At(s, al_wrap((n - 4n))) ^ (seed >> 17n));
    const a = (al_wrap((al_wrap((lo + al_wrap((n << 32n)))) * 1105712113983612345n)) & m);
    const b = (al_wrap((((a ^ (a >> 27n)) ^ hi) * 346858237876965867n)) & m);
    return (b ^ (b >> 31n));
  } else {
    const s32 = ((seed ^ 2654435761n) & 4294967295n);
    return acr_ets_core__splitmix61Seeded((bytesXxh32(s, 0n, n, s32) | al_wrap((n << 32n))), seed);
  }
}

/** Unseeded 60-bit string hash for deterministic standalone callers. */
/** @param {string} s @returns {bigint} */
function acr_ets_core__hashStr60(s) {
  return acr_ets_core__hashStr60Seeded(s, 0n);
}

/** Extract a non-zero positive 31-bit hash tag in [1, 2^31 - 1] from a 60-bit hash (0 = empty). */
/** @param {bigint} h60 @returns {bigint} */
function acr_ets_core__hashStr31(h60) {
  const h = (h60 & 2147483647n);
  if ((h === 0n)) {
    return 1n;
  } else {
    return h;
  }
}

/** Keyed shard index in [0, n-shards - 1] for a string key using top hash bits via fastrange. */
/** @param {string} key @param {bigint} nShards @param {bigint} seed @returns {bigint} */
function acr_ets_core__etsShardIdxStrSeeded(key, nShards, seed) {
  if ((nShards <= 1n)) {
    return 0n;
  } else {
    return acr_ets_core__fastrange60(acr_ets_core__hashStr60Seeded(key, seed), nShards);
  }
}

/** Unseeded shard index in [0, n-shards - 1] for a string key. */
/** @param {string} key @param {bigint} nShards @returns {bigint} */
function acr_ets_core__etsShardIdxStr(key, nShards) {
  return acr_ets_core__etsShardIdxStrSeeded(key, nShards, 0n);
}

/** Keyed shard index in [0, n-shards - 1] for an i64 key using top hash bits via fastrange. */
/** @param {bigint} key @param {bigint} nShards @param {bigint} seed @returns {bigint} */
function acr_ets_core__etsShardIdxI64Seeded(key, nShards, seed) {
  if ((nShards <= 1n)) {
    return 0n;
  } else {
    return acr_ets_core__fastrange60(acr_ets_core__splitmix61Seeded(key, seed), nShards);
  }
}

/** Unseeded shard index in [0, n-shards - 1] for an i64 key. */
/** @param {bigint} key @param {bigint} nShards @returns {bigint} */
function acr_ets_core__etsShardIdxI64(key, nShards) {
  return acr_ets_core__etsShardIdxI64Seeded(key, nShards, 0n);
}

/** Round n up to a power of two within [16, max-cap], capping at 2^59 so left-shift never wraps 61-bit fixnums. */
// local
/** @param {bigint} n @param {bigint} p @param {bigint} maxCap @returns {bigint} */
function acr_ets_core__pow2Loop(n, p, maxCap) {
  if (((p >= n) || (p >= maxCap) || (p >= 576460752303423488n))) {
    return p;
  } else {
    return acr_ets_core__pow2Loop(n, al_wrap((p << 1n)), maxCap);
  }
}

/** Compute a valid power-of-two table capacity in [16, min(max-cap, 2^59)]. */
/** @param {bigint} n @param {bigint} maxCap @returns {bigint} */
function acr_ets_core__etsPow2Cap(n, maxCap) {
  const hi = ((maxCap < 16n) ? 16n : ((maxCap > 576460752303423488n) ? 576460752303423488n : maxCap));
  return acr_ets_core__pow2Loop(((n < 16n) ? 16n : n), 16n, hi);
}

/** Round non-negative byte size n up to a 64-byte cache-line multiple. */
// local
/** @param {bigint} n @returns {bigint} */
function acr_ets_core__align64(n) {
  return al_wrap(((al_wrap((n + 63n)) >> 6n) << 6n));
}

/** True iff cyclic backward-shift must move slot cur into hole given home bucket home. */
// local
/** @param {bigint} hole @param {bigint} cur @param {bigint} home @param {bigint} mask @returns {boolean} */
function acr_ets_core__shiftNeededP(hole, cur, home, mask) {
  return al_bool(((al_wrap((hole - home)) & mask) < (al_wrap((cur - home)) & mask)));
}

/** Header offset: slot capacity (power of two). */
// local
/** @returns {bigint} */
function acr_ets_core__itOffCap() {
  return 0n;
}

/** Header offset: slot bitmask (cap - 1). */
// local
/** @returns {bigint} */
function acr_ets_core__itOffMask() {
  return 1n;
}

/** Header offset: live entry count (including key 0 when present). */
// local
/** @returns {bigint} */
function acr_ets_core__itOffCnt() {
  return 2n;
}

/** Header offset: 1 iff key 0 is stored, else 0. */
// local
/** @returns {bigint} */
function acr_ets_core__itOffHas0() {
  return 3n;
}

/** Header offset: stored value for key 0. */
// local
/** @returns {bigint} */
function acr_ets_core__itOffVal0() {
  return 4n;
}

/** Header offset: timing-wheel node id for key 0 (-1 if none). */
// local
/** @returns {bigint} */
function acr_ets_core__itOffNid0() {
  return 5n;
}

/** Header offset: scratch return slot 0. */
// local
/** @returns {bigint} */
function acr_ets_core__itOffRet0() {
  return 6n;
}

/** Header offset: per-table 60-bit HashDoS seed. */
// local
/** @returns {bigint} */
function acr_ets_core__itOffSeed() {
  return 7n;
}

/** Header offset: minimum initial capacity floor preserved across shrink. */
// local
/** @returns {bigint} */
function acr_ets_core__itOffIcap() {
  return 8n;
}

/** Arena offset: start of interleaved [key, val] slots. */
// local
/** @returns {bigint} */
function acr_ets_core__itOffSlots() {
  return 10n;
}

/** Hard maximum slot count for packed i64 tables (10 + 2*8388608 <= 33554432). */
// local
/** @returns {bigint} */
function acr_ets_core__itMaxCap() {
  return 8388608n;
}

/** Allocate a fresh keyed packed i64->i64 table with power-of-two capacity >= init-cap and HashDoS seed. */
/** @param {bigint} initCap @param {bigint} seed @unique -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tNewSeeded(initCap, seed) {
  const cap = acr_ets_core__etsPow2Cap(initCap, acr_ets_core__itMaxCap());
  const v = new Array(al_idx(al_wrap((acr_ets_core__itOffSlots() + al_wrap((cap << 1n)))))).fill(0n); // !unique
  return i64VecSet(
    i64VecSet(
      i64VecSet(
        i64VecSet(
          i64VecSet(v, acr_ets_core__itOffCap(), cap),
          acr_ets_core__itOffMask(),
          al_wrap((cap - 1n))
        ),
        acr_ets_core__itOffNid0(),
        -1n
      ),
      acr_ets_core__itOffSeed(),
      seed
    ),
    acr_ets_core__itOffIcap(),
    cap
  );
}

/** Allocate a fresh unseeded packed i64->i64 table (seed = 0) for deterministic standalone callers. */
/** @param {bigint} initCap @unique -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tNew(initCap) {
  return acr_ets_core__i64tNewSeeded(initCap, 0n);
}

/** Read table slot capacity (power of two). */
/** @param {bigint[]} tab @returns {bigint} */
function acr_ets_core__i64tCap(tab) {
  return al_vec_ref(tab, acr_ets_core__itOffCap());
}

/** Read table slot bitmask (cap - 1). */
/** @param {bigint[]} tab @returns {bigint} */
function acr_ets_core__i64tMask(tab) {
  return al_vec_ref(tab, acr_ets_core__itOffMask());
}

/** Read total live entry count (including key 0 when present). */
/** @param {bigint[]} tab @returns {bigint} */
function acr_ets_core__i64tSize(tab) {
  return al_vec_ref(tab, acr_ets_core__itOffCnt());
}

/** Return 1 if key 0 is currently stored, else 0. */
/** @param {bigint[]} tab @returns {bigint} */
function acr_ets_core__i64tHas0(tab) {
  return al_vec_ref(tab, acr_ets_core__itOffHas0());
}

/** Read stored value for key 0 (valid when i64t-has0 is 1). */
/** @param {bigint[]} tab @returns {bigint} */
function acr_ets_core__i64tVal0(tab) {
  return al_vec_ref(tab, acr_ets_core__itOffVal0());
}

/** Read timing-wheel node id for key 0 (-1 if persistent or absent). */
/** @param {bigint[]} tab @returns {bigint} */
function acr_ets_core__i64tNid0(tab) {
  return al_vec_ref(tab, acr_ets_core__itOffNid0());
}

/** Update timing-wheel node id for key 0 in place. */
/** @param {bigint[]} tab @param {bigint} nid @unique tab: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tSetNid0(tab, nid) {
  return i64VecSet(tab, acr_ets_core__itOffNid0(), nid);
}

/** Read scratch return slot 0 from the last mutation. */
/** @param {bigint[]} tab @returns {bigint} */
function acr_ets_core__i64tRet0(tab) {
  return al_vec_ref(tab, acr_ets_core__itOffRet0());
}

/** Read the 60-bit per-table HashDoS seed stored in tab. */
/** @param {bigint[]} tab @returns {bigint} */
function acr_ets_core__i64tSeed(tab) {
  return al_vec_ref(tab, acr_ets_core__itOffSeed());
}

/** True when inserting a brand-new nonzero key would reach the 75% load threshold. */
/** @param {bigint[]} tab @returns {boolean} */
function acr_ets_core__i64tNeedsGrowP(tab) {
  const nzc = al_wrap((al_vec_ref(tab, acr_ets_core__itOffCnt()) - al_vec_ref(tab, acr_ets_core__itOffHas0())));
  const cap = al_vec_ref(tab, acr_ets_core__itOffCap());
  return al_bool((al_wrap((al_wrap((nzc + 1n)) << 2n)) >= al_wrap((cap * 3n))));
}

/** True iff tab can double its slot capacity without exceeding the 8,388,608-slot cap. */
/** @param {bigint[]} tab @returns {boolean} */
function acr_ets_core__i64tCanGrowP(tab) {
  return al_bool((al_vec_ref(tab, acr_ets_core__itOffCap()) < acr_ets_core__itMaxCap()));
}

/** True when load falls to <= 12.5% (or empty) above the initial floor, warranting a hysteresis-safe shrink. */
/** @param {bigint[]} tab @returns {boolean} */
function acr_ets_core__i64tShouldShrinkP(tab) {
  const cap = al_vec_ref(tab, acr_ets_core__itOffCap());
  const icap = al_vec_ref(tab, acr_ets_core__itOffIcap());
  const nzc = al_wrap((al_vec_ref(tab, acr_ets_core__itOffCnt()) - al_vec_ref(tab, acr_ets_core__itOffHas0())));
  return (
    al_bool((cap > icap)) &&
    (al_bool((nzc === 0n)) || (al_bool((cap >= 64n)) && al_bool((al_wrap((nzc << 3n)) <= cap))))
  );
}

/** Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink). */
/** @param {bigint[]} tab @returns {bigint} */
function acr_ets_core__i64tShrinkTarget(tab) {
  const icap = al_vec_ref(tab, acr_ets_core__itOffIcap());
  const nzc = al_wrap((al_vec_ref(tab, acr_ets_core__itOffCnt()) - al_vec_ref(tab, acr_ets_core__itOffHas0())));
  const need = al_wrap((nzc << 2n));
  const p = acr_ets_core__etsPow2Cap(((need < 16n) ? 16n : need), acr_ets_core__itMaxCap());
  if ((p < icap)) {
    return icap;
  } else {
    return p;
  }
}

/** Linear probe for nonzero key: returns slot >= 0 on hit or -(empty_slot + 1) < 0 on miss. */
// local
/** @param {bigint[]} tab @param {bigint} key @param {bigint} slot @param {bigint} mask @returns {bigint} */
function acr_ets_core__i64tProbe(tab, key, slot, mask) {
  const k = al_vec_ref(tab, al_wrap((acr_ets_core__itOffSlots() + al_wrap((slot << 1n)))));
  if ((k === key)) {
    return slot;
  } else if ((k === 0n)) {
    return al_wrap((-1n - slot));
  } else {
    return acr_ets_core__i64tProbe(tab, key, (al_wrap((slot + 1n)) & mask), mask);
  }
}

/** Locate key: -2 if key == 0 and present, >= 0 for nonzero hit slot, -1 if absent. */
/** @param {bigint[]} tab @param {bigint} key @returns {bigint} */
function acr_ets_core__i64tFindSlot(tab, key) {
  if ((key === 0n)) {
    if ((al_vec_ref(tab, acr_ets_core__itOffHas0()) === 1n)) {
      return -2n;
    } else {
      return -1n;
    }
  } else {
    const mask = al_vec_ref(tab, acr_ets_core__itOffMask());
    const seed = al_vec_ref(tab, acr_ets_core__itOffSeed());
    const r = acr_ets_core__i64tProbe(tab, key, (acr_ets_core__splitmix61Seeded(key, seed) & mask), mask);
    if ((r >= 0n)) {
      return r;
    } else {
      return -1n;
    }
  }
}

/** Retrieve value for key in O(1), or nil if absent. */
/** @param {bigint[]} tab @param {bigint} key @returns {(bigint | null)} */
function acr_ets_core__i64tGet(tab, key) {
  if ((key === 0n)) {
    if ((al_vec_ref(tab, acr_ets_core__itOffHas0()) === 1n)) {
      return al_vec_ref(tab, acr_ets_core__itOffVal0());
    } else {
      return null;
    }
  } else {
    const mask = al_vec_ref(tab, acr_ets_core__itOffMask());
    const seed = al_vec_ref(tab, acr_ets_core__itOffSeed());
    const r = acr_ets_core__i64tProbe(tab, key, (acr_ets_core__splitmix61Seeded(key, seed) & mask), mask);
    if ((r >= 0n)) {
      return al_vec_ref(tab, al_wrap((al_wrap((acr_ets_core__itOffSlots() + al_wrap((r << 1n)))) + 1n)));
    } else {
      return null;
    }
  }
}

/** Return t iff key is currently stored in tab. */
/** @param {bigint[]} tab @param {bigint} key @returns {boolean} */
function acr_ets_core__i64tHas(tab, key) {
  return al_bool((!(acr_ets_core__i64tFindSlot(tab, key) === -1n)));
}

/** Insert a distinct nonzero (key, val) pair into an empty slot during table resize. */
// local
/** @param {bigint[]} dst @param {bigint} key @param {bigint} val @param {bigint} slot @param {bigint} mask @unique dst: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tRehashInsert(dst, key, val, slot, mask) {
  const off = al_wrap((acr_ets_core__itOffSlots() + al_wrap((slot << 1n))));
  if ((al_vec_ref(dst, off) === 0n)) {
    return i64VecSet(i64VecSet(dst, off, key), al_wrap((off + 1n)), val);
  } else {
    return acr_ets_core__i64tRehashInsert(dst, key, val, (al_wrap((slot + 1n)) & mask), mask);
  }
}

/** Scan old slots [i..old-cap) and rehash all nonzero entries into dst under seed. */
// local
/** @param {bigint[]} old @param {bigint[]} dst @param {bigint} i @param {bigint} oldCap @param {bigint} nmask @param {bigint} seed @unique dst: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tResizeLoop(old, dst, i, oldCap, nmask, seed) {
  if ((i >= oldCap)) {
    return dst;
  } else {
    const off = al_wrap((acr_ets_core__itOffSlots() + al_wrap((i << 1n))));
    const k = al_vec_ref(old, off);
    if ((k === 0n)) {
      return acr_ets_core__i64tResizeLoop(old, dst, al_wrap((i + 1n)), oldCap, nmask, seed);
    } else {
      const v = al_vec_ref(old, al_wrap((off + 1n)));
      return acr_ets_core__i64tResizeLoop(old, acr_ets_core__i64tRehashInsert(dst, k, v, (acr_ets_core__splitmix61Seeded(k, seed) & nmask), nmask), al_wrap((i + 1n)), oldCap, nmask, seed);
    }
  }
}

/** Allocate a table of capacity ncap and rehash all entries from old (preserving key 0, seed, init-cap). */
/** @param {bigint[]} old @param {bigint} ncap @unique -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tResizeCopy(old, ncap) {
  if ((ncap > acr_ets_core__itMaxCap())) {
    throw new Error("acr_ets_core: i64 shard capacity exceeded");
  } else {
    const ocap = al_vec_ref(old, acr_ets_core__itOffCap());
    const nmask = al_wrap((ncap - 1n));
    const seed = al_vec_ref(old, acr_ets_core__itOffSeed());
    const d0 = new Array(al_idx(al_wrap((acr_ets_core__itOffSlots() + al_wrap((ncap << 1n)))))).fill(0n); // !unique
    const d1 = i64VecSet(
      i64VecSet(i64VecSet(d0, acr_ets_core__itOffCap(), ncap), acr_ets_core__itOffMask(), nmask),
      acr_ets_core__itOffCnt(),
      al_vec_ref(old, acr_ets_core__itOffCnt())
    ); // !unique
    const d2 = i64VecSet(
      i64VecSet(
        i64VecSet(
          i64VecSet(d1, acr_ets_core__itOffHas0(), al_vec_ref(old, acr_ets_core__itOffHas0())),
          acr_ets_core__itOffVal0(),
          al_vec_ref(old, acr_ets_core__itOffVal0())
        ),
        acr_ets_core__itOffNid0(),
        al_vec_ref(old, acr_ets_core__itOffNid0())
      ),
      acr_ets_core__itOffSeed(),
      seed
    ); // !unique
    const d3 = i64VecSet(d2, acr_ets_core__itOffIcap(), al_vec_ref(old, acr_ets_core__itOffIcap())); // !unique
    return acr_ets_core__i64tResizeLoop(old, d3, 0n, ocap, nmask, seed);
  }
}

/** Allocate a 2x-capacity table and rehash all entries from borrowed old table. */
/** @param {bigint[]} old @unique -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tGrowCopy(old) {
  const ocap = al_vec_ref(old, acr_ets_core__itOffCap());
  if ((ocap >= acr_ets_core__itMaxCap())) {
    throw new Error("acr_ets_core: i64 shard capacity exceeded");
  } else {
    return acr_ets_core__i64tResizeCopy(old, al_wrap((ocap << 1n)));
  }
}

/** Remap TTL node back-index array from old table slots to resized ntab slots. */
/** @param {bigint[]} old @param {bigint[]} ntab @param {Int32Array} otn @param {Int32Array} ntn @param {bigint} i @param {bigint} ocap @unique ntn: !i32-vec, -> !i32-vec @returns {Int32Array} */
function acr_ets_core__i64tRemapTnodes(old, ntab, otn, ntn, i, ocap) {
  if ((i >= ocap)) {
    return ntn;
  } else {
    const nid = al_vec_ref(otn, i);
    if ((nid < 0n)) {
      return acr_ets_core__i64tRemapTnodes(old, ntab, otn, ntn, al_wrap((i + 1n)), ocap);
    } else {
      const k = al_vec_ref(old, al_wrap((acr_ets_core__itOffSlots() + al_wrap((i << 1n)))));
      const ns = acr_ets_core__i64tFindSlot(ntab, k);
      return acr_ets_core__i64tRemapTnodes(old, ntab, otn, ((ns >= 0n) ? i32VecSet(ntn, ns, nid) : ntn), al_wrap((i + 1n)), ocap);
    }
  }
}

/** Remap timing-wheel ht-slot back-pointers from old table slots to resized ntab slots. */
/** @param {bigint[]} old @param {bigint[]} ntab @param {Int32Array} otn @param {bigint[]} w @param {bigint} i @param {bigint} ocap @unique w: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tRemapWheel(old, ntab, otn, w, i, ocap) {
  if ((i >= ocap)) {
    return w;
  } else {
    const nid = al_vec_ref(otn, i);
    if ((nid < 0n)) {
      return acr_ets_core__i64tRemapWheel(old, ntab, otn, w, al_wrap((i + 1n)), ocap);
    } else {
      const k = al_vec_ref(old, al_wrap((acr_ets_core__itOffSlots() + al_wrap((i << 1n)))));
      const ns = acr_ets_core__i64tFindSlot(ntab, k);
      return acr_ets_core__i64tRemapWheel(old, ntab, otn, ((ns >= 0n) ? wh.wheelSetHt(w, nid, ns) : w), al_wrap((i + 1n)), ocap);
    }
  }
}

/** Insert or update (key, val) assuming capacity already suffices; sets ret0=slot (-2 for key 0). */
/** @param {bigint[]} tab @param {bigint} key @param {bigint} val @unique tab: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tPutNoGrow(tab, key, val) {
  if ((key === 0n)) {
    const was0 = al_vec_ref(tab, acr_ets_core__itOffHas0());
    const cnt = al_vec_ref(tab, acr_ets_core__itOffCnt());
    const t1 = i64VecSet(
      i64VecSet(i64VecSet(tab, acr_ets_core__itOffHas0(), 1n), acr_ets_core__itOffVal0(), val),
      acr_ets_core__itOffCnt(),
      ((was0 === 0n) ? al_wrap((cnt + 1n)) : cnt)
    ); // !unique
    return i64VecSet(t1, acr_ets_core__itOffRet0(), -2n);
  } else {
    const mask = al_vec_ref(tab, acr_ets_core__itOffMask());
    const seed = al_vec_ref(tab, acr_ets_core__itOffSeed());
    const r = acr_ets_core__i64tProbe(tab, key, (acr_ets_core__splitmix61Seeded(key, seed) & mask), mask);
    if ((r >= 0n)) {
      const off = al_wrap((acr_ets_core__itOffSlots() + al_wrap((r << 1n))));
      return i64VecSet(i64VecSet(tab, al_wrap((off + 1n)), val), acr_ets_core__itOffRet0(), r);
    } else {
      const slot = al_wrap((-1n - r));
      const off = al_wrap((acr_ets_core__itOffSlots() + al_wrap((slot << 1n))));
      const cnt = al_vec_ref(tab, acr_ets_core__itOffCnt());
      const t1 = i64VecSet(
        i64VecSet(i64VecSet(tab, off, key), al_wrap((off + 1n)), val),
        acr_ets_core__itOffCnt(),
        al_wrap((cnt + 1n))
      ); // !unique
      return i64VecSet(t1, acr_ets_core__itOffRet0(), slot);
    }
  }
}

/** Insert or update (key, val) with automatic 2x growth at 75% load (no grow on update of existing key). */
/** @param {bigint[]} tab @param {bigint} key @param {bigint} val @unique tab: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tPut(tab, key, val) {
  if (((!(key === 0n)) && al_truthy(acr_ets_core__i64tNeedsGrowP(tab)))) {
    const hit = acr_ets_core__i64tFindSlot(tab, key);
    if ((hit >= 0n)) {
      return acr_ets_core__i64tPutNoGrow(tab, key, val);
    } else {
      return acr_ets_core__i64tPutNoGrow(acr_ets_core__i64tGrowCopy(tab), key, val);
    }
  } else {
    return acr_ets_core__i64tPutNoGrow(tab, key, val);
  }
}

/** Pass 1 (TTL active): update timing-wheel ht-slot back-pointers along the backward-shift chain from hole. */
// local
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint[]} w @param {bigint} mask @param {bigint} seed @param {bigint} hole @param {bigint} cur @unique w: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tShiftWheelLoop(tab, tn, w, mask, seed, hole, cur) {
  const k = al_vec_ref(tab, al_wrap((acr_ets_core__itOffSlots() + al_wrap((cur << 1n)))));
  if ((k === 0n)) {
    return w;
  } else {
    const home = (acr_ets_core__splitmix61Seeded(k, seed) & mask);
    if (al_truthy(acr_ets_core__shiftNeededP(hole, cur, home, mask))) {
      const nid = al_vec_ref(tn, cur);
      const w1 = ((nid >= 0n) ? wh.wheelSetHt(w, nid, hole) : w); // !unique
      return acr_ets_core__i64tShiftWheelLoop(tab, tn, w1, mask, seed, cur, (al_wrap((cur + 1n)) & mask));
    } else {
      return acr_ets_core__i64tShiftWheelLoop(tab, tn, w, mask, seed, hole, (al_wrap((cur + 1n)) & mask));
    }
  }
}

/** Update timing-wheel back-pointers prior to deleting slot hole from tab. */
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint[]} w @param {bigint} hole @unique w: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tShiftWheel(tab, tn, w, hole) {
  const mask = al_vec_ref(tab, acr_ets_core__itOffMask());
  const seed = al_vec_ref(tab, acr_ets_core__itOffSeed());
  return acr_ets_core__i64tShiftWheelLoop(tab, tn, w, mask, seed, hole, (al_wrap((hole + 1n)) & mask));
}

/** Pass 2 (TTL active): shift tnodes entries along the backward-shift chain and clear vacated tail to -1. */
// local
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint} mask @param {bigint} seed @param {bigint} hole @param {bigint} cur @unique tn: !i32-vec, -> !i32-vec @returns {Int32Array} */
function acr_ets_core__i64tShiftTnLoop(tab, tn, mask, seed, hole, cur) {
  const k = al_vec_ref(tab, al_wrap((acr_ets_core__itOffSlots() + al_wrap((cur << 1n)))));
  if ((k === 0n)) {
    return i32VecSet(tn, hole, -1n);
  } else {
    const home = (acr_ets_core__splitmix61Seeded(k, seed) & mask);
    if (al_truthy(acr_ets_core__shiftNeededP(hole, cur, home, mask))) {
      const nid = al_vec_ref(tn, cur);
      return acr_ets_core__i64tShiftTnLoop(tab, i32VecSet(tn, hole, nid), mask, seed, cur, (al_wrap((cur + 1n)) & mask));
    } else {
      return acr_ets_core__i64tShiftTnLoop(tab, tn, mask, seed, hole, (al_wrap((cur + 1n)) & mask));
    }
  }
}

/** Shift TTL node index side array prior to deleting slot hole from tab. */
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint} hole @unique tn: !i32-vec, -> !i32-vec @returns {Int32Array} */
function acr_ets_core__i64tShiftTnodes(tab, tn, hole) {
  const mask = al_vec_ref(tab, acr_ets_core__itOffMask());
  const seed = al_vec_ref(tab, acr_ets_core__itOffSeed());
  return acr_ets_core__i64tShiftTnLoop(tab, tn, mask, seed, hole, (al_wrap((hole + 1n)) & mask));
}

/** Pass 3: backward-shift [key, val] slots in tab and zero the vacated tail slot (0 tombstones). */
// local
/** @param {bigint[]} tab @param {bigint} mask @param {bigint} seed @param {bigint} hole @param {bigint} cur @unique tab: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tShiftTabLoop(tab, mask, seed, hole, cur) {
  const coff = al_wrap((acr_ets_core__itOffSlots() + al_wrap((cur << 1n))));
  const k = al_vec_ref(tab, coff);
  if ((k === 0n)) {
    const hoff = al_wrap((acr_ets_core__itOffSlots() + al_wrap((hole << 1n))));
    return i64VecSet(i64VecSet(tab, hoff, 0n), al_wrap((hoff + 1n)), 0n);
  } else {
    const home = (acr_ets_core__splitmix61Seeded(k, seed) & mask);
    if (al_truthy(acr_ets_core__shiftNeededP(hole, cur, home, mask))) {
      const v = al_vec_ref(tab, al_wrap((coff + 1n)));
      const hoff = al_wrap((acr_ets_core__itOffSlots() + al_wrap((hole << 1n))));
      const t1 = i64VecSet(i64VecSet(tab, hoff, k), al_wrap((hoff + 1n)), v); // !unique
      return acr_ets_core__i64tShiftTabLoop(t1, mask, seed, cur, (al_wrap((cur + 1n)) & mask));
    } else {
      return acr_ets_core__i64tShiftTabLoop(tab, mask, seed, hole, (al_wrap((cur + 1n)) & mask));
    }
  }
}

/** Delete occupied nonzero slot hole via backward-shift deletion and decrement live count. */
/** @param {bigint[]} tab @param {bigint} hole @unique tab: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tDelSlot(tab, hole) {
  const mask = al_vec_ref(tab, acr_ets_core__itOffMask());
  const seed = al_vec_ref(tab, acr_ets_core__itOffSeed());
  const cnt = al_vec_ref(tab, acr_ets_core__itOffCnt());
  const t1 = acr_ets_core__i64tShiftTabLoop(tab, mask, seed, hole, (al_wrap((hole + 1n)) & mask)); // !unique
  return i64VecSet(
    i64VecSet(t1, acr_ets_core__itOffCnt(), ((cnt > 0n) ? al_wrap((cnt - 1n)) : 0n)),
    acr_ets_core__itOffRet0(),
    1n
  );
}

/** Delete key 0 if present, clearing has0/val0/nid0 and decrementing count; sets ret0=1 if deleted. */
/** @param {bigint[]} tab @unique tab: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tDelZero(tab) {
  if ((al_vec_ref(tab, acr_ets_core__itOffHas0()) === 0n)) {
    return i64VecSet(tab, acr_ets_core__itOffRet0(), 0n);
  } else {
    const cnt = al_vec_ref(tab, acr_ets_core__itOffCnt());
    return i64VecSet(
      i64VecSet(
        i64VecSet(
          i64VecSet(i64VecSet(tab, acr_ets_core__itOffHas0(), 0n), acr_ets_core__itOffVal0(), 0n),
          acr_ets_core__itOffNid0(),
          -1n
        ),
        acr_ets_core__itOffCnt(),
        ((cnt > 0n) ? al_wrap((cnt - 1n)) : 0n)
      ),
      acr_ets_core__itOffRet0(),
      1n
    );
  }
}

/** Delete key from tab (non-TTL fast path with automatic hysteresis shrink); sets ret0=1 if deleted. */
/** @param {bigint[]} tab @param {bigint} key @unique tab: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__i64tDel(tab, key) {
  const t1 = (
    (key === 0n)
      ? acr_ets_core__i64tDelZero(tab)
      : (() => {
        const slot = acr_ets_core__i64tFindSlot(tab, key);
        if ((slot < 0n)) {
          return i64VecSet(tab, acr_ets_core__itOffRet0(), 0n);
        } else {
          return acr_ets_core__i64tDelSlot(tab, slot);
        }
      })()
  ); // !unique
  if (((al_vec_ref(t1, acr_ets_core__itOffRet0()) === 1n) &&
    al_truthy(acr_ets_core__i64tShouldShrinkP(t1)))) {
    return i64VecSet(
      acr_ets_core__i64tResizeCopy(t1, acr_ets_core__i64tShrinkTarget(t1)),
      acr_ets_core__itOffRet0(),
      1n
    );
  } else {
    return t1;
  }
}

/** Collect all live keys in tab into a list (descending scan, O(cap) no reverse). */
// local
/** @param {bigint[]} tab @param {bigint} i @param {readonly bigint[]} acc @returns {readonly bigint[]} */
function acr_ets_core__i64tKeysLoop(tab, i, acc) {
  if ((i < 0n)) {
    if ((al_vec_ref(tab, acr_ets_core__itOffHas0()) === 1n)) {
      return cons(0n, acc);
    } else {
      return acc;
    }
  } else {
    const k = al_vec_ref(tab, al_wrap((acr_ets_core__itOffSlots() + al_wrap((i << 1n)))));
    return acr_ets_core__i64tKeysLoop(tab, al_wrap((i - 1n)), ((k === 0n) ? acc : cons(k, acc)));
  }
}

/** Return all live keys stored in tab. */
/** @param {bigint[]} tab @returns {readonly bigint[]} */
function acr_ets_core__i64tKeys(tab) {
  return acr_ets_core__i64tKeysLoop(tab, al_wrap((al_vec_ref(tab, acr_ets_core__itOffCap()) - 1n)), null);
}

/** Header offset: slot capacity (power of two). */
// local
/** @returns {bigint} */
function acr_ets_core__smOffCap() {
  return 0n;
}

/** Header offset: slot bitmask (cap - 1). */
// local
/** @returns {bigint} */
function acr_ets_core__smOffMask() {
  return 1n;
}

/** Header offset: live entry count. */
// local
/** @returns {bigint} */
function acr_ets_core__smOffCnt() {
  return 2n;
}

/** Header offset: slab bump pointer (bytes used). */
// local
/** @returns {bigint} */
function acr_ets_core__smOffUsed() {
  return 3n;
}

/** Header offset: sum of live entry byte footprints in slab. */
// local
/** @returns {bigint} */
function acr_ets_core__smOffLive() {
  return 4n;
}

/** Header offset: bump high-water mark into side bigs vector. */
// local
/** @returns {bigint} */
function acr_ets_core__smOffBlen() {
  return 5n;
}

/** Header offset: count of live entries stored in side bigs vector. */
// local
/** @returns {bigint} */
function acr_ets_core__smOffBlive() {
  return 6n;
}

/** Header offset: per-table 60-bit HashDoS seed. */
// local
/** @returns {bigint} */
function acr_ets_core__smOffSeed() {
  return 7n;
}

/** Header offset: free-index stack depth in bfree. */
// local
/** @returns {bigint} */
function acr_ets_core__smOffBfree() {
  return 8n;
}

/** Header offset: minimum initial slot capacity floor for shrink. */
// local
/** @returns {bigint} */
function acr_ets_core__smOffIcap() {
  return 9n;
}

/** Header offset: minimum initial slab byte floor for shrink. */
// local
/** @returns {bigint} */
function acr_ets_core__smOffIslab() {
  return 10n;
}

/** Header offset: scratch return slot 0. */
// local
/** @returns {bigint} */
function acr_ets_core__smOffRet0() {
  return 11n;
}

/** Arena offset: start of interleaved [tag, slab_off] slots. */
// local
/** @returns {bigint} */
function acr_ets_core__smOffSlots() {
  return 12n;
}

/** Hard maximum slot count for string meta tables (12 + 2*8388608 <= 33554432). */
// local
/** @returns {bigint} */
function acr_ets_core__smMaxCap() {
  return 8388608n;
}

/** Hard maximum byte slab size per shard (256 MiB u8-vec-make limit). */
// local
/** @returns {bigint} */
function acr_ets_core__smMaxSlab() {
  return 268435456n;
}

/** Hard maximum side-arena large-value slots per shard. */
// local
/** @returns {bigint} */
function acr_ets_core__smMaxBigs() {
  return 8388608n;
}

/** Inline vtag sentinel identifying a zero-copy side-arena value (>= 1024 B) in bigs[vid]. */
// local
/** @returns {bigint} */
function acr_ets_core__smSideVal() {
  return 16382n;
}

/** Inline length sentinel marking an 8-byte slab header for keys >= 16383 B. */
// local
/** @returns {bigint} */
function acr_ets_core__smLarge() {
  return 16383n;
}

/** Byte threshold at or above which string values are stored zero-copy in the side !vec str arena. */
/** @returns {bigint} */
function acr_ets_core__strtSideThresh() {
  return 1024n;
}

/** Allocate a zero-initialized keyed string metadata vector with capacity >= init-cap, slab floor, and seed. */
/** @param {bigint} initCap @param {bigint} initSlab @param {bigint} seed @unique -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtNewMetaSeeded(initCap, initSlab, seed) {
  const cap = acr_ets_core__etsPow2Cap(initCap, acr_ets_core__smMaxCap());
  const isl = acr_ets_core__align64(((initSlab < 256n) ? 256n : ((initSlab > 4194304n) ? 4194304n : initSlab)));
  const m = new Array(al_idx(al_wrap((acr_ets_core__smOffSlots() + al_wrap((cap << 1n)))))).fill(0n); // !unique
  return i64VecSet(
    i64VecSet(
      i64VecSet(
        i64VecSet(
          i64VecSet(m, acr_ets_core__smOffCap(), cap),
          acr_ets_core__smOffMask(),
          al_wrap((cap - 1n))
        ),
        acr_ets_core__smOffSeed(),
        seed
      ),
      acr_ets_core__smOffIcap(),
      cap
    ),
    acr_ets_core__smOffIslab(),
    isl
  );
}

/** Allocate an unseeded string metadata vector (seed = 0, slab floor 256 B) for standalone callers. */
/** @param {bigint} initCap @unique -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtNewMeta(initCap) {
  return acr_ets_core__strtNewMetaSeeded(initCap, 256n, 0n);
}

/** Allocate an initial 64-byte-aligned byte slab (minimum 256 B, capped at 256 MiB). */
/** @param {bigint} initBytes @unique -> !u8-vec @returns {Uint8Array} */
function acr_ets_core__strtNewSlab(initBytes) {
  const sz = acr_ets_core__align64((
    (initBytes < 256n)
      ? 256n
      : ((initBytes > acr_ets_core__smMaxSlab()) ? acr_ets_core__smMaxSlab() : initBytes)
  ));
  return new Uint8Array(al_idx(sz)).fill(Number(0n));
}

/** Read string table slot capacity. */
/** @param {bigint[]} meta @returns {bigint} */
function acr_ets_core__strtCap(meta) {
  return al_vec_ref(meta, acr_ets_core__smOffCap());
}

/** Read string table slot mask (cap - 1). */
/** @param {bigint[]} meta @returns {bigint} */
function acr_ets_core__strtMask(meta) {
  return al_vec_ref(meta, acr_ets_core__smOffMask());
}

/** Read string table live entry count. */
/** @param {bigint[]} meta @returns {bigint} */
function acr_ets_core__strtSize(meta) {
  return al_vec_ref(meta, acr_ets_core__smOffCnt());
}

/** Read current slab bump pointer (bytes used). */
/** @param {bigint[]} meta @returns {bigint} */
function acr_ets_core__strtUsed(meta) {
  return al_vec_ref(meta, acr_ets_core__smOffUsed());
}

/** Read current sum of live entry byte footprints in the slab. */
/** @param {bigint[]} meta @returns {bigint} */
function acr_ets_core__strtLive(meta) {
  return al_vec_ref(meta, acr_ets_core__smOffLive());
}

/** Read the 60-bit per-table HashDoS seed stored in meta. */
/** @param {bigint[]} meta @returns {bigint} */
function acr_ets_core__strtSeed(meta) {
  return al_vec_ref(meta, acr_ets_core__smOffSeed());
}

/** Read minimum initial slab byte floor stored in meta. */
/** @param {bigint[]} meta @returns {bigint} */
function acr_ets_core__strtInitSlab(meta) {
  return al_vec_ref(meta, acr_ets_core__smOffIslab());
}

/** Read bump high-water mark of the side large-value vector. */
/** @param {bigint[]} meta @returns {bigint} */
function acr_ets_core__strtBigLen(meta) {
  return al_vec_ref(meta, acr_ets_core__smOffBlen());
}

/** Read count of live values currently stored in the side large-value vector. */
/** @param {bigint[]} meta @returns {bigint} */
function acr_ets_core__strtBigLive(meta) {
  return al_vec_ref(meta, acr_ets_core__smOffBlive());
}

/** Read free-index stack depth in bfree. */
/** @param {bigint[]} meta @returns {bigint} */
function acr_ets_core__strtBfreeLen(meta) {
  return al_vec_ref(meta, acr_ets_core__smOffBfree());
}

/** True when inserting one new entry would reach the 75% load threshold. */
/** @param {bigint[]} meta @returns {boolean} */
function acr_ets_core__strtNeedsGrowP(meta) {
  return al_bool((al_wrap((al_wrap((al_vec_ref(meta, acr_ets_core__smOffCnt()) + 1n)) << 2n)) >= al_wrap((al_vec_ref(meta, acr_ets_core__smOffCap()) * 3n))));
}

/** True iff meta can double its slot capacity without exceeding the 8,388,608-slot cap. */
/** @param {bigint[]} meta @returns {boolean} */
function acr_ets_core__strtCanGrowMetaP(meta) {
  return al_bool((al_vec_ref(meta, acr_ets_core__smOffCap()) < acr_ets_core__smMaxCap()));
}

/** True iff appending need bytes will fit in slab (directly, via growth, or via compaction) within 256 MiB. */
/** @param {bigint[]} meta @param {Uint8Array} slab @param {bigint} need @returns {boolean} */
function acr_ets_core__strtCanFitSlabP(meta, slab, need) {
  return (
    al_bool((al_wrap((al_vec_ref(meta, acr_ets_core__smOffUsed()) + need)) <= al_len(slab))) ||
    (
      al_bool((al_wrap((al_vec_ref(meta, acr_ets_core__smOffUsed()) + need)) <= acr_ets_core__smMaxSlab())) ||
      al_bool((al_wrap((al_vec_ref(meta, acr_ets_core__smOffLive()) + need)) <= acr_ets_core__smMaxSlab()))
    )
  );
}

/** True iff allocating one new side large-value slot will succeed within the 8,388,608-entry cap. */
/** @param {bigint[]} meta @returns {boolean} */
function acr_ets_core__strtCanAllocBigP(meta) {
  return (
    al_bool((al_vec_ref(meta, acr_ets_core__smOffBfree()) > 0n)) ||
    al_bool((al_vec_ref(meta, acr_ets_core__smOffBlen()) < acr_ets_core__smMaxBigs()))
  );
}

/** True when slot load drops to <= 12.5% (or empty) above initial floor, triggering hysteresis-safe meta shrink. */
/** @param {bigint[]} meta @returns {boolean} */
function acr_ets_core__strtShouldShrinkMetaP(meta) {
  const cap = al_vec_ref(meta, acr_ets_core__smOffCap());
  const icap = al_vec_ref(meta, acr_ets_core__smOffIcap());
  const cnt = al_vec_ref(meta, acr_ets_core__smOffCnt());
  return (
    al_bool((cap > icap)) &&
    (al_bool((cnt === 0n)) || (al_bool((cap >= 64n)) && al_bool((al_wrap((cnt << 3n)) <= cap))))
  );
}

/** Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink). */
/** @param {bigint[]} meta @returns {bigint} */
function acr_ets_core__strtShrinkMetaTarget(meta) {
  const icap = al_vec_ref(meta, acr_ets_core__smOffIcap());
  const need = al_wrap((al_vec_ref(meta, acr_ets_core__smOffCnt()) << 2n));
  const p = acr_ets_core__etsPow2Cap(((need < 16n) ? 16n : need), acr_ets_core__smMaxCap());
  if ((p < icap)) {
    return icap;
  } else {
    return p;
  }
}

/** True when live slab bytes fall to 0 or <= 25% of slab capacity above init-slab. */
/** @param {bigint[]} meta @param {Uint8Array} slab @returns {boolean} */
function acr_ets_core__strtShouldShrinkSlabP(meta, slab) {
  const scap = al_len(slab);
  const isl = al_vec_ref(meta, acr_ets_core__smOffIslab());
  const live = al_vec_ref(meta, acr_ets_core__smOffLive());
  return (
    al_bool((scap > isl)) &&
    (
      al_bool((live === 0n)) ||
      (al_bool((scap >= 4096n)) && al_bool((al_wrap((live << 2n)) <= scap)))
    )
  );
}

/** True when all side large values have been deleted and the backing vector holds > 32 empty slots. */
/** @param {bigint[]} meta @param {readonly string[]} bigs @returns {boolean} */
function acr_ets_core__strtShouldResetBigsP(meta, bigs) {
  return (
    al_bool((al_vec_ref(meta, acr_ets_core__smOffBlive()) === 0n)) &&
    al_bool((al_len(bigs) > 32n))
  );
}

/** Pack (h31, klen, vlen) for an inline (< 1024 B) value into a positive 59-bit slot tag. */
// local
/** @param {bigint} h31 @param {bigint} klen @param {bigint} vlen @returns {bigint} */
function acr_ets_core__packInlineTag(h31, klen, vlen) {
  if ((klen < acr_ets_core__smLarge())) {
    return (al_wrap((h31 << 28n)) | (al_wrap((klen << 14n)) | vlen));
  } else {
    return (al_wrap((h31 << 28n)) | 268435455n);
  }
}

/** Pack (h31, klen) for a side-arena (>= 1024 B) value into a positive 59-bit slot tag. */
// local
/** @param {bigint} h31 @param {bigint} klen @returns {bigint} */
function acr_ets_core__packSideTag(h31, klen) {
  const kt = ((klen < acr_ets_core__smLarge()) ? klen : acr_ets_core__smLarge());
  return (al_wrap((h31 << 28n)) | (al_wrap((kt << 14n)) | acr_ets_core__smSideVal()));
}

/** True iff tag denotes a large key (>= 16383 B) with a u32 klen header in slab. */
// local
/** @param {bigint} tag @returns {boolean} */
function acr_ets_core__tagLargeKeyP(tag) {
  return al_bool((((tag >> 14n) & acr_ets_core__smLarge()) === acr_ets_core__smLarge()));
}

/** True iff tag denotes a value stored zero-copy in side bigs[vid]. */
// local
/** @param {bigint} tag @returns {boolean} */
function acr_ets_core__tagSideValP(tag) {
  return al_bool(((tag & acr_ets_core__smLarge()) === acr_ets_core__smSideVal()));
}

/** Extract 31-bit hash tag from slot tag. */
// local
/** @param {bigint} tag @returns {bigint} */
function acr_ets_core__tagH31(tag) {
  return (tag >> 28n);
}

/** Extract inline klen (valid when not tag-large-key-p). */
// local
/** @param {bigint} tag @returns {bigint} */
function acr_ets_core__tagKlen(tag) {
  return ((tag >> 14n) & acr_ets_core__smLarge());
}

/** Extract inline vlen (valid when neither tag-large-key-p nor tag-side-val-p). */
// local
/** @param {bigint} tag @returns {bigint} */
function acr_ets_core__tagVlen(tag) {
  return (tag & acr_ets_core__smLarge());
}

/** Total bytes required in slab for a (klen, vlen) entry (side values take only 4 B for u32 vid). */
/** @param {bigint} klen @param {bigint} vlen @returns {bigint} */
function acr_ets_core__strtEntryNeed(klen, vlen) {
  if ((vlen >= acr_ets_core__strtSideThresh())) {
    if ((klen < acr_ets_core__smLarge())) {
      return al_wrap((klen + 4n));
    } else {
      return al_wrap((8n + klen));
    }
  } else if ((klen < acr_ets_core__smLarge())) {
    return al_wrap((klen + vlen));
  } else {
    return al_wrap((8n + al_wrap((klen + vlen))));
  }
}

/** Total bytes currently occupied in slab by slot s. */
/** @param {bigint[]} meta @param {Uint8Array} slab @param {bigint} s @returns {bigint} */
function acr_ets_core__strtSlotEntryBytes(meta, slab, s) {
  const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((s << 1n))));
  const tag = al_vec_ref(meta, moff);
  const soff = al_vec_ref(meta, al_wrap((moff + 1n)));
  if (al_truthy(acr_ets_core__tagSideValP(tag))) {
    if (al_truthy(acr_ets_core__tagLargeKeyP(tag))) {
      return al_wrap((8n + u8VecU32At(slab, soff)));
    } else {
      return al_wrap((acr_ets_core__tagKlen(tag) + 4n));
    }
  } else if (al_truthy(acr_ets_core__tagLargeKeyP(tag))) {
    return al_wrap((8n + al_wrap((u8VecU32At(slab, soff) + u8VecU32At(slab, al_wrap((soff + 4n)))))));
  } else {
    return al_wrap((acr_ets_core__tagKlen(tag) + acr_ets_core__tagVlen(tag)));
  }
}

/** Return side-arena value index vid >= 0 for slot s, or -1 if slot s stores its value inline in slab. */
/** @param {bigint[]} meta @param {Uint8Array} slab @param {bigint} s @returns {bigint} */
function acr_ets_core__strtSlotSideVid(meta, slab, s) {
  const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((s << 1n))));
  const tag = al_vec_ref(meta, moff);
  if ((!al_truthy(acr_ets_core__tagSideValP(tag)))) {
    return -1n;
  } else {
    const soff = al_vec_ref(meta, al_wrap((moff + 1n)));
    if (al_truthy(acr_ets_core__tagLargeKeyP(tag))) {
      return u8VecU32At(slab, al_wrap((soff + 4n)));
    } else {
      return u8VecU32At(slab, al_wrap((soff + acr_ets_core__tagKlen(tag))));
    }
  }
}

/** Materialize n bytes at slab[off..off+n) into an immutable str while borrowing slab (used for <1 KiB only). */
// local
/** @param {Uint8Array} slab @param {bigint} off @param {bigint} n @returns {string} */
function acr_ets_core__slabReadStr(slab, off, n) {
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
/** @param {Uint8Array} slab @param {bigint} off @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_ets_core__slabEqLong(slab, off, s, i, n) {
  if ((al_wrap((i + 7n)) > n)) {
    const tail_2 = al_wrap((n - 7n));
    return al_bool((u8VecU56At(slab, al_wrap((off + tail_2))) === bytesU56At(s, tail_2)));
  } else if ((u8VecU56At(slab, al_wrap((off + i))) === bytesU56At(s, i))) {
    return acr_ets_core__slabEqLong(slab, off, s, al_wrap((i + 7n)), n);
  } else {
    return null;
  }
}

/** Zero-allocation inline byte comparison of slab[off..off+n) against str s of length n. */
// local
/** @param {Uint8Array} slab @param {bigint} off @param {string} s @param {bigint} n @returns {boolean} */
function acr_ets_core__slabEqStr(slab, off, s, n) {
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
    return acr_ets_core__slabEqLong(slab, off, s, 0n, n);
  }
}

/** Check whether occupied slot with (tag, soff) matches (key, klen, h31). */
// local
/** @param {Uint8Array} slab @param {bigint} tag @param {bigint} soff @param {string} key @param {bigint} klen @param {bigint} h31 @returns {boolean} */
function acr_ets_core__slotKeyMatchP(slab, tag, soff, key, klen, h31) {
  if ((!(acr_ets_core__tagH31(tag) === h31))) {
    return null;
  } else if (al_truthy(acr_ets_core__tagLargeKeyP(tag))) {
    return (
      (u8VecU32At(slab, soff) === klen)
        ? acr_ets_core__slabEqStr(slab, al_wrap((soff + 8n)), key, klen)
        : null
    );
  } else {
    return ((acr_ets_core__tagKlen(tag) === klen) ? acr_ets_core__slabEqStr(slab, soff, key, klen) : null);
  }
}

/** Linear probe for small key (klen < 16383): checks both h31 and klen in one integer compare. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {bigint} mask @param {string} key @param {bigint} klen @param {bigint} wantHk @param {bigint} h31 @param {bigint} slot @returns {bigint} */
function acr_ets_core__strtProbeSmall(meta, slab, mask, key, klen, wantHk, h31, slot) {
  const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((slot << 1n))));
  const tag = al_vec_ref(meta, moff);
  if ((tag === 0n)) {
    return al_wrap((-1n - slot));
  } else if ((((tag >> 14n) === wantHk) &&
    al_truthy(acr_ets_core__slabEqStr(slab, al_vec_ref(meta, al_wrap((moff + 1n))), key, klen)))) {
    return slot;
  } else {
    return acr_ets_core__strtProbeSmall(meta, slab, mask, key, klen, wantHk, h31, (al_wrap((slot + 1n)) & mask));
  }
}

/** Linear probe for large key (klen >= 16383). */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {bigint} mask @param {string} key @param {bigint} klen @param {bigint} h31 @param {bigint} slot @returns {bigint} */
function acr_ets_core__strtProbeLarge(meta, slab, mask, key, klen, h31, slot) {
  const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((slot << 1n))));
  const tag = al_vec_ref(meta, moff);
  if ((tag === 0n)) {
    return al_wrap((-1n - slot));
  } else if (al_truthy(acr_ets_core__slotKeyMatchP(slab, tag, al_vec_ref(meta, al_wrap((moff + 1n))), key, klen, h31))) {
    return slot;
  } else {
    return acr_ets_core__strtProbeLarge(meta, slab, mask, key, klen, h31, (al_wrap((slot + 1n)) & mask));
  }
}

/** Locate string key: returns slot >= 0 on hit, or -(empty_slot + 1) < 0 on miss. */
/** @param {bigint[]} meta @param {Uint8Array} slab @param {string} key @param {bigint} h31 @returns {bigint} */
function acr_ets_core__strtFindSlot(meta, slab, key, h31) {
  const mask = al_vec_ref(meta, acr_ets_core__smOffMask());
  const klen = al_len(key);
  if ((klen < acr_ets_core__smLarge())) {
    return acr_ets_core__strtProbeSmall(meta, slab, mask, key, klen, (al_wrap((h31 << 14n)) | klen), h31, (h31 & mask));
  } else {
    return acr_ets_core__strtProbeLarge(meta, slab, mask, key, klen, h31, (h31 & mask));
  }
}

/** Return the stored value at occupied slot s (zero-copy from bigs for >=1 KiB values). */
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {bigint} s @returns {string} */
function acr_ets_core__strtSlotValAt(meta, slab, bigs, s) {
  const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((s << 1n))));
  const tag = al_vec_ref(meta, moff);
  const soff = al_vec_ref(meta, al_wrap((moff + 1n)));
  if (al_truthy(acr_ets_core__tagSideValP(tag))) {
    const vid = (
      al_truthy(acr_ets_core__tagLargeKeyP(tag))
        ? u8VecU32At(slab, al_wrap((soff + 4n)))
        : u8VecU32At(slab, al_wrap((soff + acr_ets_core__tagKlen(tag))))
    );
    return al_vec_ref(bigs, vid);
  } else if (al_truthy(acr_ets_core__tagLargeKeyP(tag))) {
    const kl = u8VecU32At(slab, soff);
    const vl = u8VecU32At(slab, al_wrap((soff + 4n)));
    return acr_ets_core__slabReadStr(slab, al_wrap((al_wrap((soff + 8n)) + kl)), vl);
  } else {
    return acr_ets_core__slabReadStr(slab, al_wrap((soff + acr_ets_core__tagKlen(tag))), acr_ets_core__tagVlen(tag));
  }
}

/** Lookup string key in O(1), returning stored value (zero-copy for >=1 KiB) or nil if absent. */
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {string} key @param {bigint} h31 @returns {(string | null)} */
function acr_ets_core__strtGet(meta, slab, bigs, key, h31) {
  const r = acr_ets_core__strtFindSlot(meta, slab, key, h31);
  if ((r >= 0n)) {
    return acr_ets_core__strtSlotValAt(meta, slab, bigs, r);
  } else {
    return null;
  }
}

/** Return t iff string key is present. */
/** @param {bigint[]} meta @param {Uint8Array} slab @param {string} key @param {bigint} h31 @returns {boolean} */
function acr_ets_core__strtHas(meta, slab, key, h31) {
  return al_bool((acr_ets_core__strtFindSlot(meta, slab, key, h31) >= 0n));
}

/** True iff updating occupied inline slot s with a small value (<1024 B) fits in place in slab. */
/** @param {bigint[]} meta @param {bigint} s @param {bigint} newVlen @returns {boolean} */
function acr_ets_core__strtSlotInplaceOkP(meta, s, newVlen) {
  const tag = al_vec_ref(meta, al_wrap((acr_ets_core__smOffSlots() + al_wrap((s << 1n)))));
  return (
    al_bool((!al_truthy(acr_ets_core__tagLargeKeyP(tag)))) &&
    (
      al_bool((!al_truthy(acr_ets_core__tagSideValP(tag)))) &&
      (
        al_bool((newVlen < acr_ets_core__strtSideThresh())) &&
        al_bool((newVlen <= acr_ets_core__tagVlen(tag)))
      )
    )
  );
}

/** Overwrite an existing inline slot's value bytes in place in slab (0 bump advance). */
/** @param {bigint[]} meta @param {Uint8Array} slab @param {bigint} s @param {string} val @unique slab: !u8-vec, -> !u8-vec @returns {Uint8Array} */
function acr_ets_core__strtWriteSlabValInplace(meta, slab, s, val) {
  const vl = al_len(val);
  if ((vl === 0n)) {
    return slab;
  } else {
    const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((s << 1n))));
    const kl = acr_ets_core__tagKlen(al_vec_ref(meta, moff));
    const soff = al_vec_ref(meta, al_wrap((moff + 1n)));
    return u8VecCopyStr(slab, al_wrap((soff + kl)), val);
  }
}

/** Update meta tag and live byte count after an in-place inline value overwrite at slot s. */
/** @param {bigint[]} meta @param {bigint} s @param {bigint} h31 @param {bigint} newVlen @unique meta: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtMetaUpdateInplace(meta, s, h31, newVlen) {
  const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((s << 1n))));
  const tag = al_vec_ref(meta, moff);
  const kl = acr_ets_core__tagKlen(tag);
  const oldVl = acr_ets_core__tagVlen(tag);
  const live = al_vec_ref(meta, acr_ets_core__smOffLive());
  const nt = acr_ets_core__packInlineTag(h31, kl, newVlen);
  return i64VecSet(
    i64VecSet(meta, moff, nt),
    acr_ets_core__smOffLive(),
    al_wrap((live - al_wrap((oldVl - newVlen))))
  );
}

/** True iff appending need bytes fits in slab without compaction or growth. */
/** @param {bigint[]} meta @param {Uint8Array} slab @param {bigint} need @returns {boolean} */
function acr_ets_core__strtSlabFitsP(meta, slab, need) {
  return al_bool((al_wrap((al_vec_ref(meta, acr_ets_core__smOffUsed()) + need)) <= al_len(slab)));
}

/** True iff compacting dead slab bytes (dead >= live or hitting 256 MiB) should run instead of growing. */
/** @param {bigint[]} meta @param {Uint8Array} slab @param {bigint} need @returns {boolean} */
function acr_ets_core__strtSlabShouldCompactP(meta, slab, need) {
  const live = al_vec_ref(meta, acr_ets_core__smOffLive());
  const used = al_vec_ref(meta, acr_ets_core__smOffUsed());
  return (
    al_bool((al_wrap((live + need)) <= acr_ets_core__smMaxSlab())) &&
    (
      al_bool((al_wrap((used - live)) >= live)) ||
      al_bool((al_wrap((used + need)) > acr_ets_core__smMaxSlab()))
    )
  );
}

/** Compute 64-byte-aligned slab capacity >= max(256, min-bytes), capped at 256 MiB. */
/** @param {bigint} minBytes @returns {bigint} */
function acr_ets_core__strtSlabTargetCap(minBytes) {
  if ((minBytes > acr_ets_core__smMaxSlab())) {
    throw new Error("acr_ets_core: string shard slab capacity exceeded");
  } else {
    const a = acr_ets_core__align64(((minBytes < 256n) ? 256n : minBytes));
    if ((a > acr_ets_core__smMaxSlab())) {
      return acr_ets_core__smMaxSlab();
    } else {
      return a;
    }
  }
}

/** Compaction Pass 1: copy all live entries sequentially into fresh nslab while borrowing meta & old-slab. */
// local
/** @param {bigint[]} meta @param {Uint8Array} oslab @param {Uint8Array} nslab @param {bigint} s @param {bigint} cap @param {bigint} cur @unique nslab: !u8-vec, -> !u8-vec @returns {Uint8Array} */
function acr_ets_core__strtCompactSlabLoop(meta, oslab, nslab, s, cap, cur) {
  if ((s >= cap)) {
    return nslab;
  } else {
    const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((s << 1n))));
    const tag = al_vec_ref(meta, moff);
    if ((tag === 0n)) {
      return acr_ets_core__strtCompactSlabLoop(meta, oslab, nslab, al_wrap((s + 1n)), cap, cur);
    } else {
      const soff = al_vec_ref(meta, al_wrap((moff + 1n)));
      const eb = acr_ets_core__strtSlotEntryBytes(meta, oslab, s);
      const ns1 = ((eb > 0n) ? u8VecCopy(nslab, cur, oslab, soff, eb) : nslab); // !unique
      return acr_ets_core__strtCompactSlabLoop(meta, oslab, ns1, al_wrap((s + 1n)), cap, al_wrap((cur + eb)));
    }
  }
}

/** Allocate and populate a compacted slab targeting ~1.25x (live + need) bytes (tight memory footprint). */
/** @param {bigint[]} meta @param {Uint8Array} oslab @param {bigint} need @unique -> !u8-vec @returns {Uint8Array} */
function acr_ets_core__strtCompactSlab(meta, oslab, need) {
  const live = al_vec_ref(meta, acr_ets_core__smOffLive());
  const isl = al_vec_ref(meta, acr_ets_core__smOffIslab());
  const req = al_wrap((live + need));
  const pad = al_wrap((req + (req >> 2n)));
  const want = ((pad < isl) ? isl : pad);
  const tcap = acr_ets_core__strtSlabTargetCap(((want > acr_ets_core__smMaxSlab()) ? req : want));
  return acr_ets_core__strtCompactSlabLoop(meta, oslab, new Uint8Array(al_idx(tcap)).fill(Number(0n)), 0n, al_vec_ref(meta, acr_ets_core__smOffCap()), 0n);
}

/** Allocate and populate a shrunk slab targeting max(init-slab, ~1.5x live bytes) after mass deletes. */
/** @param {bigint[]} meta @param {Uint8Array} oslab @unique -> !u8-vec @returns {Uint8Array} */
function acr_ets_core__strtShrinkSlab(meta, oslab) {
  const live = al_vec_ref(meta, acr_ets_core__smOffLive());
  const isl = al_vec_ref(meta, acr_ets_core__smOffIslab());
  const want = al_wrap((live + (live >> 1n)));
  const tcap = acr_ets_core__strtSlabTargetCap(((want < isl) ? isl : want));
  return acr_ets_core__strtCompactSlabLoop(meta, oslab, new Uint8Array(al_idx(tcap)).fill(Number(0n)), 0n, al_vec_ref(meta, acr_ets_core__smOffCap()), 0n);
}

/** Compaction Pass 2: rewrite each live slot's slab_off to match compacted layout and reset used=live. */
// local
/** @param {bigint[]} meta @param {Uint8Array} oslab @param {bigint} s @param {bigint} cap @param {bigint} cur @unique meta: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtCompactMetaLoop(meta, oslab, s, cap, cur) {
  if ((s >= cap)) {
    return i64VecSet(i64VecSet(meta, acr_ets_core__smOffUsed(), cur), acr_ets_core__smOffLive(), cur);
  } else {
    const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((s << 1n))));
    const tag = al_vec_ref(meta, moff);
    if ((tag === 0n)) {
      return acr_ets_core__strtCompactMetaLoop(meta, oslab, al_wrap((s + 1n)), cap, cur);
    } else {
      const eb = acr_ets_core__strtSlotEntryBytes(meta, oslab, s);
      return acr_ets_core__strtCompactMetaLoop(i64VecSet(meta, al_wrap((moff + 1n)), cur), oslab, al_wrap((s + 1n)), cap, al_wrap((cur + eb)));
    }
  }
}

/** Rewrite slot offsets in meta after strt-compact-slab or strt-shrink-slab while old slab is borrowed. */
/** @param {bigint[]} meta @param {Uint8Array} oslab @unique meta: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtCompactMeta(meta, oslab) {
  const cap = al_vec_ref(meta, acr_ets_core__smOffCap());
  return acr_ets_core__strtCompactMetaLoop(meta, oslab, 0n, cap, 0n);
}

/** Grow slab by ~1.5x (up to 256 MiB) and bulk-copy used bytes via u8-vec-copy. */
/** @param {Uint8Array} slab @param {bigint} used @param {bigint} need @unique -> !u8-vec @returns {Uint8Array} */
function acr_ets_core__strtGrowSlab(slab, used, need) {
  const scap = al_len(slab);
  const g15 = al_wrap((scap + (scap >> 1n)));
  const req = al_wrap((used + need));
  const reqp = al_wrap((req + (req >> 3n)));
  const want = ((g15 > reqp) ? g15 : reqp);
  const ncap = acr_ets_core__strtSlabTargetCap(((want > acr_ets_core__smMaxSlab()) ? req : want));
  const ns = new Uint8Array(al_idx(ncap)).fill(Number(0n)); // !unique
  if ((used > 0n)) {
    return u8VecCopy(ns, 0n, slab, 0n, used);
  } else {
    return ns;
  }
}

/** Append inline (<1024 B val) (key, val) entry into slab at offset off. */
/** @param {Uint8Array} slab @param {bigint} off @param {string} key @param {string} val @unique slab: !u8-vec, -> !u8-vec @returns {Uint8Array} */
function acr_ets_core__strtWriteSlabEntry(slab, off, key, val) {
  const kl = al_len(key);
  const vl = al_len(val);
  if ((kl < acr_ets_core__smLarge())) {
    const s1 = ((kl > 0n) ? u8VecCopyStr(slab, off, key) : slab); // !unique
    if ((vl > 0n)) {
      return u8VecCopyStr(s1, al_wrap((off + kl)), val);
    } else {
      return s1;
    }
  } else {
    const s0 = u8VecSetU32(u8VecSetU32(slab, off, kl), al_wrap((off + 4n)), vl); // !unique
    const s1 = ((kl > 0n) ? u8VecCopyStr(s0, al_wrap((off + 8n)), key) : s0); // !unique
    if ((vl > 0n)) {
      return u8VecCopyStr(s1, al_wrap((al_wrap((off + 8n)) + kl)), val);
    } else {
      return s1;
    }
  }
}

/** Append side-arena (>=1024 B val) entry ([key][u32 vid] or [u32 klen][u32 vid][key]) into slab at off. */
/** @param {Uint8Array} slab @param {bigint} off @param {string} key @param {bigint} vid @unique slab: !u8-vec, -> !u8-vec @returns {Uint8Array} */
function acr_ets_core__strtWriteSlabSideEntry(slab, off, key, vid) {
  const kl = al_len(key);
  if ((kl < acr_ets_core__smLarge())) {
    const s1 = ((kl > 0n) ? u8VecCopyStr(slab, off, key) : slab); // !unique
    return u8VecSetU32(s1, al_wrap((off + kl)), vid);
  } else {
    const s0 = u8VecSetU32(u8VecSetU32(slab, off, kl), al_wrap((off + 4n)), vid); // !unique
    if ((kl > 0n)) {
      return u8VecCopyStr(s0, al_wrap((off + 8n)), key);
    } else {
      return s0;
    }
  }
}

/** Write inline-val slot s and update cnt/used/live (old-bytes=0 on fresh insert). */
/** @param {bigint[]} meta @param {bigint} s @param {bigint} h31 @param {bigint} klen @param {bigint} vlen @param {bigint} newOff @param {bigint} need @param {bigint} oldBytes @param {boolean} isNew @unique meta: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtMetaWriteSlot(meta, s, h31, klen, vlen, newOff, need, oldBytes, isNew) {
  const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((s << 1n))));
  const tag = acr_ets_core__packInlineTag(h31, klen, vlen);
  const cnt = al_vec_ref(meta, acr_ets_core__smOffCnt());
  const live = al_vec_ref(meta, acr_ets_core__smOffLive());
  const m1 = i64VecSet(i64VecSet(meta, moff, tag), al_wrap((moff + 1n)), newOff); // !unique
  const m2 = i64VecSet(
    i64VecSet(m1, acr_ets_core__smOffUsed(), al_wrap((newOff + need))),
    acr_ets_core__smOffLive(),
    al_wrap((al_wrap((live - oldBytes)) + need))
  ); // !unique
  if (al_truthy(isNew)) {
    return i64VecSet(m2, acr_ets_core__smOffCnt(), al_wrap((cnt + 1n)));
  } else {
    return m2;
  }
}

/** Write side-val slot s and update cnt/used/live (old-bytes=0 on fresh insert). */
/** @param {bigint[]} meta @param {bigint} s @param {bigint} h31 @param {bigint} klen @param {bigint} newOff @param {bigint} need @param {bigint} oldBytes @param {boolean} isNew @unique meta: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtMetaWriteSideSlot(meta, s, h31, klen, newOff, need, oldBytes, isNew) {
  const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((s << 1n))));
  const tag = acr_ets_core__packSideTag(h31, klen);
  const cnt = al_vec_ref(meta, acr_ets_core__smOffCnt());
  const live = al_vec_ref(meta, acr_ets_core__smOffLive());
  const m1 = i64VecSet(i64VecSet(meta, moff, tag), al_wrap((moff + 1n)), newOff); // !unique
  const m2 = i64VecSet(
    i64VecSet(m1, acr_ets_core__smOffUsed(), al_wrap((newOff + need))),
    acr_ets_core__smOffLive(),
    al_wrap((al_wrap((live - oldBytes)) + need))
  ); // !unique
  if (al_truthy(isNew)) {
    return i64VecSet(m2, acr_ets_core__smOffCnt(), al_wrap((cnt + 1n)));
  } else {
    return m2;
  }
}

/** Update meta counters when allocating one side large-value slot (from bfree if non-empty, else bump). */
/** @param {bigint[]} meta @param {boolean} fromFree @unique meta: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtMetaAllocBig(meta, fromFree) {
  const blive = al_vec_ref(meta, acr_ets_core__smOffBlive());
  if (al_truthy(fromFree)) {
    const bf = al_vec_ref(meta, acr_ets_core__smOffBfree());
    return i64VecSet(
      i64VecSet(meta, acr_ets_core__smOffBfree(), al_wrap((bf - 1n))),
      acr_ets_core__smOffBlive(),
      al_wrap((blive + 1n))
    );
  } else {
    const blen = al_vec_ref(meta, acr_ets_core__smOffBlen());
    return i64VecSet(
      i64VecSet(meta, acr_ets_core__smOffBlen(), al_wrap((blen + 1n))),
      acr_ets_core__smOffBlive(),
      al_wrap((blive + 1n))
    );
  }
}

/** Update meta counters when freeing one side large-value slot onto bfree. */
/** @param {bigint[]} meta @unique meta: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtMetaFreeBig(meta) {
  const bf = al_vec_ref(meta, acr_ets_core__smOffBfree());
  const blive = al_vec_ref(meta, acr_ets_core__smOffBlive());
  return i64VecSet(
    i64VecSet(meta, acr_ets_core__smOffBfree(), al_wrap((bf + 1n))),
    acr_ets_core__smOffBlive(),
    ((blive > 0n) ? al_wrap((blive - 1n)) : 0n)
  );
}

/** Reset side-arena bump/freelist counters after reclaiming an empty bigs vector. */
/** @param {bigint[]} meta @unique meta: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtMetaResetBigs(meta) {
  return i64VecSet(i64VecSet(meta, acr_ets_core__smOffBlen(), 0n), acr_ets_core__smOffBfree(), 0n);
}

/** Copy [i..n) entries from src string vector into fresh dst string vector. */
// local
/** @param {readonly string[]} src @param {readonly string[]} dst @param {bigint} i @param {bigint} n @unique dst: (!vec str), -> (!vec str) @returns {readonly string[]} */
function acr_ets_core__copyStrVec(src, dst, i, n) {
  if ((i >= n)) {
    return dst;
  } else {
    return acr_ets_core__copyStrVec(src, vecSet(dst, i, al_vec_ref(src, i)), al_wrap((i + 1n)), n);
  }
}

/** Grow side bigs vector by ~1.5x (min 16, max 8,388,608) while preserving indices. */
/** @param {readonly string[]} bigs @unique -> (!vec str) @returns {readonly string[]} */
function acr_ets_core__strtGrowBigs(bigs) {
  const ocap = al_len(bigs);
  const g15 = ((ocap < 16n) ? 16n : al_wrap((ocap + (ocap >> 1n))));
  const ncap = ((g15 > acr_ets_core__smMaxBigs()) ? acr_ets_core__smMaxBigs() : g15);
  return acr_ets_core__copyStrVec(bigs, new Array(al_idx(ncap)).fill(""), 0n, ocap);
}

/** Copy [i..n) entries from src i32-vec into fresh dst i32-vec. */
// local
/** @param {Int32Array} src @param {Int32Array} dst @param {bigint} i @param {bigint} n @unique dst: !i32-vec, -> !i32-vec @returns {Int32Array} */
function acr_ets_core__copyI32Vec(src, dst, i, n) {
  if ((i >= n)) {
    return dst;
  } else {
    return acr_ets_core__copyI32Vec(src, i32VecSet(dst, i, al_vec_ref(src, i)), al_wrap((i + 1n)), n);
  }
}

/** Grow bfree i32-vec to match ncap (matching bigs capacity so freeing never overflows bfree). */
/** @param {Int32Array} bfree @param {bigint} bfreeLen @param {bigint} ncap @unique -> !i32-vec @returns {Int32Array} */
function acr_ets_core__strtGrowBfree(bfree, bfreeLen, ncap) {
  return acr_ets_core__copyI32Vec(bfree, new Int32Array(al_idx(ncap)).fill(Number(0n)), 0n, bfreeLen);
}

/** Rehash one (tag, soff) slot into an empty bucket of resized meta dst. */
// local
/** @param {bigint[]} dst @param {bigint} tag @param {bigint} soff @param {bigint} slot @param {bigint} nmask @unique dst: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtRehashPut(dst, tag, soff, slot, nmask) {
  const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((slot << 1n))));
  if ((al_vec_ref(dst, moff) === 0n)) {
    return i64VecSet(i64VecSet(dst, moff, tag), al_wrap((moff + 1n)), soff);
  } else {
    return acr_ets_core__strtRehashPut(dst, tag, soff, (al_wrap((slot + 1n)) & nmask), nmask);
  }
}

/** Single-pass meta resize loop: rehashes directly from stored h31 without touching slab. */
// local
/** @param {bigint[]} old @param {bigint[]} dst @param {bigint} i @param {bigint} ocap @param {bigint} nmask @unique dst: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtMetaResizeLoop(old, dst, i, ocap, nmask) {
  if ((i >= ocap)) {
    return dst;
  } else {
    const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((i << 1n))));
    const tag = al_vec_ref(old, moff);
    if ((tag === 0n)) {
      return acr_ets_core__strtMetaResizeLoop(old, dst, al_wrap((i + 1n)), ocap, nmask);
    } else {
      const soff = al_vec_ref(old, al_wrap((moff + 1n)));
      return acr_ets_core__strtMetaResizeLoop(old, acr_ets_core__strtRehashPut(dst, tag, soff, (acr_ets_core__tagH31(tag) & nmask), nmask), al_wrap((i + 1n)), ocap, nmask);
    }
  }
}

/** Allocate a string metadata table of capacity ncap and rehash all entries in one pass (preserving headers). */
/** @param {bigint[]} old @param {bigint} ncap @unique -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtMetaResizeCopy(old, ncap) {
  if ((ncap > acr_ets_core__smMaxCap())) {
    throw new Error("acr_ets_core: string shard capacity exceeded");
  } else {
    const ocap = al_vec_ref(old, acr_ets_core__smOffCap());
    const nmask = al_wrap((ncap - 1n));
    const d0 = new Array(al_idx(al_wrap((acr_ets_core__smOffSlots() + al_wrap((ncap << 1n)))))).fill(0n); // !unique
    const d1 = i64VecSet(
      i64VecSet(i64VecSet(d0, acr_ets_core__smOffCap(), ncap), acr_ets_core__smOffMask(), nmask),
      acr_ets_core__smOffCnt(),
      al_vec_ref(old, acr_ets_core__smOffCnt())
    ); // !unique
    const d2 = i64VecSet(
      i64VecSet(
        i64VecSet(d1, acr_ets_core__smOffUsed(), al_vec_ref(old, acr_ets_core__smOffUsed())),
        acr_ets_core__smOffLive(),
        al_vec_ref(old, acr_ets_core__smOffLive())
      ),
      acr_ets_core__smOffBlen(),
      al_vec_ref(old, acr_ets_core__smOffBlen())
    ); // !unique
    const d3 = i64VecSet(
      i64VecSet(
        i64VecSet(d2, acr_ets_core__smOffBlive(), al_vec_ref(old, acr_ets_core__smOffBlive())),
        acr_ets_core__smOffSeed(),
        al_vec_ref(old, acr_ets_core__smOffSeed())
      ),
      acr_ets_core__smOffBfree(),
      al_vec_ref(old, acr_ets_core__smOffBfree())
    ); // !unique
    const d4 = i64VecSet(
      i64VecSet(d3, acr_ets_core__smOffIcap(), al_vec_ref(old, acr_ets_core__smOffIcap())),
      acr_ets_core__smOffIslab(),
      al_vec_ref(old, acr_ets_core__smOffIslab())
    ); // !unique
    return acr_ets_core__strtMetaResizeLoop(old, d4, 0n, ocap, nmask);
  }
}

/** Allocate a 2x-capacity string metadata table and rehash all entries in one pass. */
/** @param {bigint[]} old @unique -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtMetaGrowCopy(old) {
  const ocap = al_vec_ref(old, acr_ets_core__smOffCap());
  if ((ocap >= acr_ets_core__smMaxCap())) {
    throw new Error("acr_ets_core: string shard capacity exceeded");
  } else {
    return acr_ets_core__strtMetaResizeCopy(old, al_wrap((ocap << 1n)));
  }
}

/** Find the exact slot in resized nmeta carrying (tag, soff) by probing from (tag-h31 & nmask). */
// local
/** @param {bigint[]} nmeta @param {bigint} tag @param {bigint} soff @param {bigint} slot @param {bigint} nmask @returns {bigint} */
function acr_ets_core__strtFindBySoff(nmeta, tag, soff, slot, nmask) {
  const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((slot << 1n))));
  const nt = al_vec_ref(nmeta, moff);
  if ((nt === 0n)) {
    return -1n;
  } else if (((nt === tag) && (al_vec_ref(nmeta, al_wrap((moff + 1n))) === soff))) {
    return slot;
  } else {
    return acr_ets_core__strtFindBySoff(nmeta, tag, soff, (al_wrap((slot + 1n)) & nmask), nmask);
  }
}

/** Remap TTL node back-index array from old meta slots to resized nmeta slots. */
/** @param {bigint[]} old @param {bigint[]} nmeta @param {Int32Array} otn @param {Int32Array} ntn @param {bigint} i @param {bigint} ocap @unique ntn: !i32-vec, -> !i32-vec @returns {Int32Array} */
function acr_ets_core__strtRemapTnodes(old, nmeta, otn, ntn, i, ocap) {
  if ((i >= ocap)) {
    return ntn;
  } else {
    const nid = al_vec_ref(otn, i);
    if ((nid < 0n)) {
      return acr_ets_core__strtRemapTnodes(old, nmeta, otn, ntn, al_wrap((i + 1n)), ocap);
    } else {
      const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((i << 1n))));
      const tag = al_vec_ref(old, moff);
      const soff = al_vec_ref(old, al_wrap((moff + 1n)));
      const nmask = al_vec_ref(nmeta, acr_ets_core__smOffMask());
      const ns = acr_ets_core__strtFindBySoff(nmeta, tag, soff, (acr_ets_core__tagH31(tag) & nmask), nmask);
      return acr_ets_core__strtRemapTnodes(old, nmeta, otn, ((ns >= 0n) ? i32VecSet(ntn, ns, nid) : ntn), al_wrap((i + 1n)), ocap);
    }
  }
}

/** Remap timing-wheel ht-slot back-pointers from old meta slots to resized nmeta slots. */
/** @param {bigint[]} old @param {bigint[]} nmeta @param {Int32Array} otn @param {bigint[]} w @param {bigint} i @param {bigint} ocap @unique w: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtRemapWheel(old, nmeta, otn, w, i, ocap) {
  if ((i >= ocap)) {
    return w;
  } else {
    const nid = al_vec_ref(otn, i);
    if ((nid < 0n)) {
      return acr_ets_core__strtRemapWheel(old, nmeta, otn, w, al_wrap((i + 1n)), ocap);
    } else {
      const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((i << 1n))));
      const tag = al_vec_ref(old, moff);
      const soff = al_vec_ref(old, al_wrap((moff + 1n)));
      const nmask = al_vec_ref(nmeta, acr_ets_core__smOffMask());
      const ns = acr_ets_core__strtFindBySoff(nmeta, tag, soff, (acr_ets_core__tagH31(tag) & nmask), nmask);
      return acr_ets_core__strtRemapWheel(old, nmeta, otn, ((ns >= 0n) ? wh.wheelSetHt(w, nid, ns) : w), al_wrap((i + 1n)), ocap);
    }
  }
}

/** Backward-shift Pass 1 (TTL active): update wheel ht-slot back-pointers using unmodified meta. */
// local
/** @param {bigint[]} meta @param {Int32Array} tn @param {bigint[]} w @param {bigint} mask @param {bigint} hole @param {bigint} cur @unique w: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtShWhLoop(meta, tn, w, mask, hole, cur) {
  const tag = al_vec_ref(meta, al_wrap((acr_ets_core__smOffSlots() + al_wrap((cur << 1n)))));
  if ((tag === 0n)) {
    return w;
  } else if (al_truthy(acr_ets_core__shiftNeededP(hole, cur, (acr_ets_core__tagH31(tag) & mask), mask))) {
    const nid = al_vec_ref(tn, cur);
    const w1 = ((nid >= 0n) ? wh.wheelSetHt(w, nid, hole) : w); // !unique
    return acr_ets_core__strtShWhLoop(meta, tn, w1, mask, cur, (al_wrap((cur + 1n)) & mask));
  } else {
    return acr_ets_core__strtShWhLoop(meta, tn, w, mask, hole, (al_wrap((cur + 1n)) & mask));
  }
}

/** Update timing-wheel ht-slot back-pointers prior to deleting slot hole from string meta. */
/** @param {bigint[]} meta @param {Int32Array} tn @param {bigint[]} w @param {bigint} hole @unique w: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtShiftWheel(meta, tn, w, hole) {
  const mask = al_vec_ref(meta, acr_ets_core__smOffMask());
  return acr_ets_core__strtShWhLoop(meta, tn, w, mask, hole, (al_wrap((hole + 1n)) & mask));
}

/** Backward-shift Pass 2 (TTL active): shift tnodes entries and clear vacated tail to -1. */
// local
/** @param {bigint[]} meta @param {Int32Array} tn @param {bigint} mask @param {bigint} hole @param {bigint} cur @unique tn: !i32-vec, -> !i32-vec @returns {Int32Array} */
function acr_ets_core__strtShTnLoop(meta, tn, mask, hole, cur) {
  const tag = al_vec_ref(meta, al_wrap((acr_ets_core__smOffSlots() + al_wrap((cur << 1n)))));
  if ((tag === 0n)) {
    return i32VecSet(tn, hole, -1n);
  } else if (al_truthy(acr_ets_core__shiftNeededP(hole, cur, (acr_ets_core__tagH31(tag) & mask), mask))) {
    const nid = al_vec_ref(tn, cur);
    return acr_ets_core__strtShTnLoop(meta, i32VecSet(tn, hole, nid), mask, cur, (al_wrap((cur + 1n)) & mask));
  } else {
    return acr_ets_core__strtShTnLoop(meta, tn, mask, hole, (al_wrap((cur + 1n)) & mask));
  }
}

/** Shift TTL node index side array prior to deleting slot hole from string meta. */
/** @param {bigint[]} meta @param {Int32Array} tn @param {bigint} hole @unique tn: !i32-vec, -> !i32-vec @returns {Int32Array} */
function acr_ets_core__strtShiftTnodes(meta, tn, hole) {
  const mask = al_vec_ref(meta, acr_ets_core__smOffMask());
  return acr_ets_core__strtShTnLoop(meta, tn, mask, hole, (al_wrap((hole + 1n)) & mask));
}

/** Backward-shift Pass 3: shift [tag, slab_off] slots in meta and zero vacated tail (0 tombstones). */
// local
/** @param {bigint[]} meta @param {bigint} mask @param {bigint} hole @param {bigint} cur @unique meta: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtShMetaLoop(meta, mask, hole, cur) {
  const coff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((cur << 1n))));
  const tag = al_vec_ref(meta, coff);
  if ((tag === 0n)) {
    const hoff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((hole << 1n))));
    return i64VecSet(i64VecSet(meta, hoff, 0n), al_wrap((hoff + 1n)), 0n);
  } else if (al_truthy(acr_ets_core__shiftNeededP(hole, cur, (acr_ets_core__tagH31(tag) & mask), mask))) {
    const soff = al_vec_ref(meta, al_wrap((coff + 1n)));
    const hoff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((hole << 1n))));
    const m1 = i64VecSet(i64VecSet(meta, hoff, tag), al_wrap((hoff + 1n)), soff); // !unique
    return acr_ets_core__strtShMetaLoop(m1, mask, cur, (al_wrap((cur + 1n)) & mask));
  } else {
    return acr_ets_core__strtShMetaLoop(meta, mask, hole, (al_wrap((cur + 1n)) & mask));
  }
}

/** Delete occupied string slot hole via backward-shift and decrement cnt and slab-live. */
/** @param {bigint[]} meta @param {Uint8Array} slab @param {bigint} hole @unique meta: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_core__strtDelSlot(meta, slab, hole) {
  const eb = acr_ets_core__strtSlotEntryBytes(meta, slab, hole);
  const mask = al_vec_ref(meta, acr_ets_core__smOffMask());
  const cnt = al_vec_ref(meta, acr_ets_core__smOffCnt());
  const live = al_vec_ref(meta, acr_ets_core__smOffLive());
  const m1 = acr_ets_core__strtShMetaLoop(meta, mask, hole, (al_wrap((hole + 1n)) & mask)); // !unique
  return i64VecSet(
    i64VecSet(m1, acr_ets_core__smOffCnt(), ((cnt > 0n) ? al_wrap((cnt - 1n)) : 0n)),
    acr_ets_core__smOffLive(),
    ((live > eb) ? al_wrap((live - eb)) : 0n)
  );
}

/** Materialize the stored key string at occupied slot s. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {bigint} s @returns {string} */
function acr_ets_core__strtSlotKeyAt(meta, slab, s) {
  const moff = al_wrap((acr_ets_core__smOffSlots() + al_wrap((s << 1n))));
  const tag = al_vec_ref(meta, moff);
  const soff = al_vec_ref(meta, al_wrap((moff + 1n)));
  if (al_truthy(acr_ets_core__tagLargeKeyP(tag))) {
    return acr_ets_core__slabReadStr(slab, al_wrap((soff + 8n)), u8VecU32At(slab, soff));
  } else {
    return acr_ets_core__slabReadStr(slab, soff, acr_ets_core__tagKlen(tag));
  }
}

/** Collect all live string keys in descending slot order (O(cap), no sort or reverse). */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {bigint} i @param {readonly string[]} acc @returns {readonly string[]} */
function acr_ets_core__strtKeysLoop(meta, slab, i, acc) {
  if ((i < 0n)) {
    return acc;
  } else if ((al_vec_ref(meta, al_wrap((acr_ets_core__smOffSlots() + al_wrap((i << 1n))))) === 0n)) {
    return acr_ets_core__strtKeysLoop(meta, slab, al_wrap((i - 1n)), acc);
  } else {
    return acr_ets_core__strtKeysLoop(meta, slab, al_wrap((i - 1n)), cons(acr_ets_core__strtSlotKeyAt(meta, slab, i), acc));
  }
}

/** Return all live string keys currently stored in the hybrid table. */
/** @param {bigint[]} meta @param {Uint8Array} slab @returns {readonly string[]} */
function acr_ets_core__strtKeys(meta, slab) {
  return acr_ets_core__strtKeysLoop(meta, slab, al_wrap((al_vec_ref(meta, acr_ets_core__smOffCap()) - 1n)), null);
}

/** Read all present keys from a batch list into (key . val) pairs using the table's HashDoS seed. */
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {readonly string[]} keys @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function acr_ets_core__strtReadMany(meta, slab, bigs, keys, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const v = acr_ets_core__strtGet(meta, slab, bigs, k, acr_ets_core__hashStr31(acr_ets_core__hashStr60Seeded(k, acr_ets_core__strtSeed(meta))));
    return acr_ets_core__strtReadMany(meta, slab, bigs, tail(keys), ((v === null) ? acc : cons(cons(k, v), acc)));
  }
}

