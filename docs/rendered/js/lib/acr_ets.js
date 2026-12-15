// [Alien pure view (js) | 93 fns, 3 structs | 79 effectful]
// effects: spawn=2
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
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
function al_map_fold(fn, init, m) { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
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

// module acr_ets

// export: etstable, etsshardcmd, etsshardreply, ets-new, ets-new-cap, ets-put, ets-put-ttl, ets-get, ets-has, ets-del, ets-ttl, ets-expire-now, ets-update-counter, ets-get-many, ets-put-many, ets-size, ets-keys, ets-delete-table, etsi64table, etsi64cmd, etsi64reply, ets-i64-new, ets-i64-new-cap, ets-i64-put, ets-i64-put-ttl, ets-i64-get, ets-i64-has, ets-i64-del, ets-i64-ttl, ets-i64-incr, ets-i64-put-many, ets-i64-get-many, ets-i64-size, ets-i64-expire-now, ets-i64-delete-table, ets-self-check-stale

// import acr_ref as ref

// import acr_ets_core as core

// import acr_ets_wheel as wh

// import acr_ets_i64 as i64m

/** Re-exported packed i64->i64 ETS table types. */
/** @typedef {i64m.Etsi64table} AcrEts__EtsI64Table */

/** @typedef {i64m.Etsi64cmd} AcrEts__EtsI64Cmd */

/** @typedef {i64m.Etsi64reply} AcrEts__EtsI64Reply */

/** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_ets____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/** Allocate a process-wide unique correlation reference (falling back to clock only on stock runtime). */
// local
/** @caps (!io !actors) @returns {bigint} */
function acr_ets__etsFreshRef() {
  const r = ref.acrMakeRef();
  if ((r === null)) {
    return sysTimeNs();
  } else {
    return r;
  }
}

/** Build a 32-key HAMT map whose traversal order exposes the runtime's getrandom HashDoS seed. */
// local
/** @param {bigint} i @param {ReadonlyMap<bigint, bigint>} m @unique m: (!map i64 i64) @returns {ReadonlyMap<bigint, bigint>} */
function acr_ets__etsSeedMap(i, m) {
  if ((i >= 32n)) {
    return m;
  } else {
    return acr_ets__etsSeedMap(al_wrap((i + 1n)), mapPut(m, i, i));
  }
}

/** Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors. */
// local
/** @caps (!io !actors) @returns {bigint} */
function acr_ets__etsFreshSeed() {
  const perm = al_map_fold(((acc, k, _v) => {
    return (al_wrap((al_wrap((acc * 1105712113983612345n)) + al_wrap((k + 31n)))) & 1152921504606846975n);
  }), 17n, acr_ets__etsSeedMap(0n, new Map()));
  const d = sha256((bytesU64(perm) + bytesU64(sysTimeNs()) + bytesU64(acr_ets__etsFreshRef())));
  const s = ((bytesU56At(d, 0n) | al_wrap(((al_at(d, 7n) & 15n) << 56n))) & 1152921504606846975n);
  if ((s === 0n)) {
    return 712545724962285505n;
  } else {
    return s;
  }
}

/** Reply messages sent from a string ETS shard actor back to the calling actor. */
/** @typedef {{ tag: "AcrEts__EtsReplyOk", ref: bigint } | { tag: "AcrEts__EtsReplyVal", ref: bigint, val: (string | null) } | { tag: "AcrEts__EtsReplyBool", ref: bigint, flag: boolean } | { tag: "AcrEts__EtsReplyInt", ref: bigint, num: bigint } | { tag: "AcrEts__EtsReplyKeys", ref: bigint, ks: readonly string[] } | { tag: "AcrEts__EtsReplyMany", ref: bigint, entries: readonly [string, string][] } | { tag: "AcrEts__EtsReplyErr", ref: bigint, reason: string }} AcrEts__EtsShardReply */
/** @param {bigint} ref @returns {AcrEts__EtsShardReply} */
function AcrEts__EtsReplyOk(ref) { return { tag: "AcrEts__EtsReplyOk", ref }; }
/** @param {bigint} ref @param {(string | null)} val @returns {AcrEts__EtsShardReply} */
function AcrEts__EtsReplyVal(ref, val) { return { tag: "AcrEts__EtsReplyVal", ref, val }; }
/** @param {bigint} ref @param {boolean} flag @returns {AcrEts__EtsShardReply} */
function AcrEts__EtsReplyBool(ref, flag) { return { tag: "AcrEts__EtsReplyBool", ref, flag }; }
/** @param {bigint} ref @param {bigint} num @returns {AcrEts__EtsShardReply} */
function AcrEts__EtsReplyInt(ref, num) { return { tag: "AcrEts__EtsReplyInt", ref, num }; }
/** @param {bigint} ref @param {readonly string[]} ks @returns {AcrEts__EtsShardReply} */
function AcrEts__EtsReplyKeys(ref, ks) { return { tag: "AcrEts__EtsReplyKeys", ref, ks }; }
/** @param {bigint} ref @param {readonly [string, string][]} entries @returns {AcrEts__EtsShardReply} */
function AcrEts__EtsReplyMany(ref, entries) { return { tag: "AcrEts__EtsReplyMany", ref, entries }; }
/** @param {bigint} ref @param {string} reason @returns {AcrEts__EtsShardReply} */
function AcrEts__EtsReplyErr(ref, reason) { return { tag: "AcrEts__EtsReplyErr", ref, reason }; }

/** Command messages accepted by each string ETS shard actor. */
/** @typedef {{ tag: "AcrEts__EtsCmdPut", key: string, val: string, replyTo: Pid<AcrEts__EtsShardReply>, ref: bigint, deadline: bigint } | { tag: "AcrEts__EtsCmdPutTtl", key: string, val: string, ttlMs: bigint, replyTo: Pid<AcrEts__EtsShardReply>, ref: bigint, deadline: bigint } | { tag: "AcrEts__EtsCmdGet", key: string, replyTo: Pid<AcrEts__EtsShardReply>, ref: bigint, deadline: bigint } | { tag: "AcrEts__EtsCmdHas", key: string, replyTo: Pid<AcrEts__EtsShardReply>, ref: bigint, deadline: bigint } | { tag: "AcrEts__EtsCmdDel", key: string, replyTo: Pid<AcrEts__EtsShardReply>, ref: bigint, deadline: bigint } | { tag: "AcrEts__EtsCmdTtl", key: string, replyTo: Pid<AcrEts__EtsShardReply>, ref: bigint, deadline: bigint } | { tag: "AcrEts__EtsCmdExpireNow", replyTo: Pid<AcrEts__EtsShardReply>, ref: bigint, deadline: bigint } | { tag: "AcrEts__EtsCmdUpdateCounter", key: string, delta: bigint, replyTo: Pid<AcrEts__EtsShardReply>, ref: bigint, deadline: bigint } | { tag: "AcrEts__EtsCmdGetMany", keys: readonly string[], replyTo: Pid<AcrEts__EtsShardReply>, ref: bigint, deadline: bigint } | { tag: "AcrEts__EtsCmdPutMany", entries: readonly [string, string][], replyTo: Pid<AcrEts__EtsShardReply>, ref: bigint, deadline: bigint } | { tag: "AcrEts__EtsCmdSize", replyTo: Pid<AcrEts__EtsShardReply>, ref: bigint, deadline: bigint } | { tag: "AcrEts__EtsCmdKeys", replyTo: Pid<AcrEts__EtsShardReply>, ref: bigint, deadline: bigint } | { tag: "AcrEts__EtsCmdStop" }} AcrEts__EtsShardCmd */
/** @param {string} key @param {string} val @param {Pid<AcrEts__EtsShardReply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdPut(key, val, replyTo, ref, deadline) { return { tag: "AcrEts__EtsCmdPut", key, val, replyTo, ref, deadline }; }
/** @param {string} key @param {string} val @param {bigint} ttlMs @param {Pid<AcrEts__EtsShardReply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdPutTtl(key, val, ttlMs, replyTo, ref, deadline) { return { tag: "AcrEts__EtsCmdPutTtl", key, val, ttlMs, replyTo, ref, deadline }; }
/** @param {string} key @param {Pid<AcrEts__EtsShardReply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdGet(key, replyTo, ref, deadline) { return { tag: "AcrEts__EtsCmdGet", key, replyTo, ref, deadline }; }
/** @param {string} key @param {Pid<AcrEts__EtsShardReply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdHas(key, replyTo, ref, deadline) { return { tag: "AcrEts__EtsCmdHas", key, replyTo, ref, deadline }; }
/** @param {string} key @param {Pid<AcrEts__EtsShardReply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdDel(key, replyTo, ref, deadline) { return { tag: "AcrEts__EtsCmdDel", key, replyTo, ref, deadline }; }
/** @param {string} key @param {Pid<AcrEts__EtsShardReply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdTtl(key, replyTo, ref, deadline) { return { tag: "AcrEts__EtsCmdTtl", key, replyTo, ref, deadline }; }
/** @param {Pid<AcrEts__EtsShardReply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdExpireNow(replyTo, ref, deadline) { return { tag: "AcrEts__EtsCmdExpireNow", replyTo, ref, deadline }; }
/** @param {string} key @param {bigint} delta @param {Pid<AcrEts__EtsShardReply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdUpdateCounter(key, delta, replyTo, ref, deadline) { return { tag: "AcrEts__EtsCmdUpdateCounter", key, delta, replyTo, ref, deadline }; }
/** @param {readonly string[]} keys @param {Pid<AcrEts__EtsShardReply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdGetMany(keys, replyTo, ref, deadline) { return { tag: "AcrEts__EtsCmdGetMany", keys, replyTo, ref, deadline }; }
/** @param {readonly [string, string][]} entries @param {Pid<AcrEts__EtsShardReply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdPutMany(entries, replyTo, ref, deadline) { return { tag: "AcrEts__EtsCmdPutMany", entries, replyTo, ref, deadline }; }
/** @param {Pid<AcrEts__EtsShardReply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdSize(replyTo, ref, deadline) { return { tag: "AcrEts__EtsCmdSize", replyTo, ref, deadline }; }
/** @param {Pid<AcrEts__EtsShardReply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdKeys(replyTo, ref, deadline) { return { tag: "AcrEts__EtsCmdKeys", replyTo, ref, deadline }; }
/** @returns {AcrEts__EtsShardCmd} */
function AcrEts__EtsCmdStop() { return { tag: "AcrEts__EtsCmdStop" }; }

/** Sharded string ETS table handle keeping shards/n-shards compatible while adding O(1) vec + HashDoS seed. */
class AcrEts__EtsTable {
  constructor(shards, nShards, shardVec, seed) {
    this.shards = shards;
    this.nShards = nShards;
    this.shardVec = shardVec;
    this.seed = seed;
    Object.freeze(this);
  }
}

/** Milliseconds a request may wait in a shard queue before it is dropped unapplied. */
// local
/** @returns {bigint} */
function acr_ets__etsTimeoutMs() {
  return 10000n;
}

/** Absolute deadline for a new request in nanoseconds. */
// local
/** @caps !io @returns {bigint} */
function acr_ets__etsDeadline() {
  return al_wrap((sysTimeNs() + al_wrap((acr_ets__etsTimeoutMs() * 1000000n))));
}

/** Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry. */
// local
/** @returns {bigint} */
function acr_ets__etsWaitMs() {
  return al_wrap((acr_ets__etsTimeoutMs() + 2000n));
}

/** Remaining wait in milliseconds against deadline plus the 2 s reply grace period. */
// local
/** @param {bigint} deadline @caps !io @returns {bigint} */
function acr_ets__etsBatchWait(deadline) {
  const left = al_wrap((al_wrap((deadline + 2000000000n)) - sysTimeNs()));
  if ((left <= 0n)) {
    return 0n;
  } else {
    return al_wrap((al_wrap(al_div(left, 1000000n)) + 1n));
  }
}

/** True when a request deadline has passed (no cached clock). */
// local
/** @param {bigint} deadline @caps !io @returns {boolean} */
function acr_ets__etsExpiredP(deadline) {
  return (al_bool((deadline > 0n)) && al_bool((sysTimeNs() > deadline)));
}

/** Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement. */
// local
/** @param {bigint} deadline @param {bigint} nowNs @caps !io @returns {boolean} */
function acr_ets__etsExpiredWithP(deadline, nowNs) {
  if ((deadline <= 0n)) {
    return null;
  } else {
    const tNs = ((nowNs > 0n) ? nowNs : sysTimeNs());
    return al_bool((tNs > deadline));
  }
}

/** Overflow-safe absolute expiration tick (now-ms + ttl-ms, clamped to ets-fx-max). */
// local
/** @param {bigint} nowMs @param {bigint} ttlMs @returns {bigint} */
function acr_ets__etsCalcExp(nowMs, ttlMs) {
  const mx = core.etsFxMax();
  if ((ttlMs > al_wrap((mx - nowMs)))) {
    return mx;
  } else {
    return al_wrap((nowMs + ttlMs));
  }
}

/** Compute the shard-seeded 31-bit non-zero hash tag for key. */
// local
/** @param {bigint[]} meta @param {string} key @returns {bigint} */
function acr_ets__strHash(meta, key) {
  return core.hashStr31(core.hashStr60Seeded(key, core.strtSeed(meta)));
}

/** Validate at runtime that xs is a proper list of strings (guards decoded parse-lisp input). */
// local
/** @param {readonly string[]} xs @returns {boolean} */
function acr_ets__etsValidKeysP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((!stringp(head(xs)))) {
    return null;
  } else {
    const tl = tail(xs);
    if ((tl === null)) {
      return true;
    } else if (pairp(tl)) {
      return acr_ets__etsValidKeysP(tl);
    } else {
      return null;
    }
  }
}

/** Validate at runtime that xs is a proper list of (str . str) pairs (guards decoded parse-lisp input). */
// local
/** @param {readonly [string, string][]} xs @returns {boolean} */
function acr_ets__etsValidEntriesP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else {
    const e = head(xs);
    if ((!(pairp(e) && stringp(head(e)) && stringp(tail(e))))) {
      return null;
    } else {
      const tl = tail(xs);
      if ((tl === null)) {
        return true;
      } else if (pairp(tl)) {
        return acr_ets__etsValidEntriesP(tl);
      } else {
        return null;
      }
    }
  }
}

/** Shrink meta and/or slab in fast mode after deletion if occupancy fell below hysteresis thresholds. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec @returns {string} */
function acr_ets__strFastShrinkCore(meta, slab, bigs, bfree) {
  const m1 = (
    al_truthy(core.strtShouldShrinkMetaP(meta))
      ? core.strtMetaResizeCopy(meta, core.strtShrinkMetaTarget(meta))
      : meta
  ); // !unique
  if (al_truthy(core.strtShouldShrinkSlabP(m1, slab))) {
    const ns = core.strtShrinkSlab(m1, slab); // !unique
    const m2 = core.strtCompactMeta(m1, slab); // !unique
    return acr_ets__etsShardLoopFast(m2, ns, bigs, bfree);
  } else {
    return acr_ets__etsShardLoopFast(m1, slab, bigs, bfree);
  }
}

/** Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in fast mode. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec @returns {string} */
function acr_ets__strFastMaybeShrink(meta, slab, bigs, bfree) {
  if (al_truthy(core.strtShouldResetBigsP(meta, bigs))) {
    return acr_ets__strFastShrinkCore(core.strtMetaResetBigs(meta), slab, new Array(al_idx(0n)).fill(""), new Int32Array(al_idx(0n)).fill(Number(0n)));
  } else {
    return acr_ets__strFastShrinkCore(meta, slab, bigs, bfree);
  }
}

/** Append inline (<1 KiB) string entry into slab (compact at 1.25x or grow at 1.5x if full), then loop. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {bigint} s @param {string} key @param {string} val @param {bigint} h31 @param {bigint} oldBytes @param {boolean} isNew @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec @returns {string} */
function acr_ets__strFastWriteInline(meta, slab, bigs, bfree, s, key, val, h31, oldBytes, isNew) {
  const kl = al_len(key);
  const vl = al_len(val);
  const need = core.strtEntryNeed(kl, vl);
  if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
    const u = core.strtUsed(meta);
    const s1 = core.strtWriteSlabEntry(slab, u, key, val); // !unique
    const m1 = core.strtMetaWriteSlot(meta, s, h31, kl, vl, u, need, oldBytes, isNew); // !unique
    return acr_ets__strFastMaybeShrink(m1, s1, bigs, bfree);
  } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
    const ns0 = core.strtCompactSlab(meta, slab, need); // !unique
    const m0 = core.strtCompactMeta(meta, slab); // !unique
    const u = core.strtUsed(m0);
    const s1 = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
    const m1 = core.strtMetaWriteSlot(m0, s, h31, kl, vl, u, need, oldBytes, isNew); // !unique
    return acr_ets__strFastMaybeShrink(m1, s1, bigs, bfree);
  } else {
    const u = core.strtUsed(meta);
    const ns0 = core.strtGrowSlab(slab, u, need); // !unique
    const s1 = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
    const m1 = core.strtMetaWriteSlot(meta, s, h31, kl, vl, u, need, oldBytes, isNew); // !unique
    return acr_ets__strFastMaybeShrink(m1, s1, bigs, bfree);
  }
}

/** Append side-arena (>=1 KiB) entry [key][u32 vid] into slab after vid was placed in bigs, then loop. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {bigint} s @param {string} key @param {bigint} vid @param {bigint} h31 @param {bigint} oldBytes @param {boolean} isNew @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec @returns {string} */
function acr_ets__strFastWriteSideSlab(meta, slab, bigs, bfree, s, key, vid, h31, oldBytes, isNew) {
  const kl = al_len(key);
  const need = core.strtEntryNeed(kl, core.strtSideThresh());
  if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
    const u = core.strtUsed(meta);
    const s1 = core.strtWriteSlabSideEntry(slab, u, key, vid); // !unique
    const m1 = core.strtMetaWriteSideSlot(meta, s, h31, kl, u, need, oldBytes, isNew); // !unique
    return acr_ets__etsShardLoopFast(m1, s1, bigs, bfree);
  } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
    const ns0 = core.strtCompactSlab(meta, slab, need); // !unique
    const m0 = core.strtCompactMeta(meta, slab); // !unique
    const u = core.strtUsed(m0);
    const s1 = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
    const m1 = core.strtMetaWriteSideSlot(m0, s, h31, kl, u, need, oldBytes, isNew); // !unique
    return acr_ets__etsShardLoopFast(m1, s1, bigs, bfree);
  } else {
    const u = core.strtUsed(meta);
    const ns0 = core.strtGrowSlab(slab, u, need); // !unique
    const s1 = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
    const m1 = core.strtMetaWriteSideSlot(meta, s, h31, kl, u, need, oldBytes, isNew); // !unique
    return acr_ets__etsShardLoopFast(m1, s1, bigs, bfree);
  }
}

/** Allocate a side-arena slot in bigs (reusing bfree or growing 1.5x) and write [key][u32 vid] in slab. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {bigint} s @param {string} key @param {string} val @param {bigint} h31 @param {bigint} oldBytes @param {boolean} isNew @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec @returns {string} */
function acr_ets__strFastWriteSide(meta, slab, bigs, bfree, s, key, val, h31, oldBytes, isNew) {
  const bfl = core.strtBfreeLen(meta);
  if ((bfl > 0n)) {
    const vid = al_vec_ref(bfree, al_wrap((bfl - 1n)));
    const b1 = vecSet(bigs, vid, val); // !unique
    const m0 = core.strtMetaAllocBig(meta, true); // !unique
    return acr_ets__strFastWriteSideSlab(m0, slab, b1, bfree, s, key, vid, h31, oldBytes, isNew);
  } else {
    const vid = core.strtBigLen(meta);
    const bcap = al_len(bigs);
    if ((vid < bcap)) {
      const b1 = vecSet(bigs, vid, val); // !unique
      const m0 = core.strtMetaAllocBig(meta, null); // !unique
      return acr_ets__strFastWriteSideSlab(m0, slab, b1, bfree, s, key, vid, h31, oldBytes, isNew);
    } else {
      const nb = core.strtGrowBigs(bigs); // !unique
      const ncap = al_len(nb);
      const nbf = core.strtGrowBfree(bfree, 0n, ncap); // !unique
      const b1 = vecSet(nb, vid, val); // !unique
      const m0 = core.strtMetaAllocBig(meta, null); // !unique
      return acr_ets__strFastWriteSideSlab(m0, slab, b1, nbf, s, key, vid, h31, oldBytes, isNew);
    }
  }
}

/** Execute non-TTL string put: zero-copy side arena for >=1 KiB, compact slab for <1 KiB, atomic cap check. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {string} key @param {string} val @param {Pid<AcrEts__EtsShardReply>} from @param {bigint} ref @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec @returns {string} */
function acr_ets__strFastPut(meta, slab, bigs, bfree, key, val, from, ref) {
  const h31 = acr_ets__strHash(meta, key);
  const r = core.strtFindSlot(meta, slab, key, h31);
  const kl = al_len(key);
  const vl = al_len(val);
  const isBig = al_bool((vl >= core.strtSideThresh()));
  const oldVid = ((r >= 0n) ? core.strtSlotSideVid(meta, slab, r) : -1n);
  if (((oldVid >= 0n) && al_truthy(isBig))) {
    send(from, AcrEts__EtsReplyOk(ref));
    return acr_ets__etsShardLoopFast(meta, slab, vecSet(bigs, oldVid, val), bfree);
  } else if (((r >= 0n) && al_truthy(core.strtSlotInplaceOkP(meta, r, vl)))) {
    send(from, AcrEts__EtsReplyOk(ref));
    const s1 = core.strtWriteSlabValInplace(meta, slab, r, val); // !unique
    const m1 = core.strtMetaUpdateInplace(meta, r, h31, vl); // !unique
    return acr_ets__etsShardLoopFast(m1, s1, bigs, bfree);
  } else if ((((r < 0n) && al_truthy(core.strtNeedsGrowP(meta)) && (!al_truthy(core.strtCanGrowMetaP(meta)))) ||
    (al_truthy(isBig) && (!al_truthy(core.strtCanAllocBigP(meta)))) ||
    (!(al_truthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl))))))) {
    send(from, AcrEts__EtsReplyErr(ref, sym("capacity")));
    return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
  } else if ((oldVid >= 0n)) {
    send(from, AcrEts__EtsReplyOk(ref));
    const ob = core.strtSlotEntryBytes(meta, slab, r);
    const bfl = core.strtBfreeLen(meta);
    const b1 = vecSet(bigs, oldVid, ""); // !unique
    const bf1 = i32VecSet(bfree, bfl, oldVid); // !unique
    const m0 = core.strtMetaFreeBig(meta); // !unique
    return acr_ets__strFastWriteInline(m0, slab, b1, bf1, r, key, val, h31, ob, null);
  } else if ((r >= 0n)) {
    send(from, AcrEts__EtsReplyOk(ref));
    const ob = core.strtSlotEntryBytes(meta, slab, r);
    if (al_truthy(isBig)) {
      return acr_ets__strFastWriteSide(meta, slab, bigs, bfree, r, key, val, h31, ob, null);
    } else {
      return acr_ets__strFastWriteInline(meta, slab, bigs, bfree, r, key, val, h31, ob, null);
    }
  } else if (al_truthy(core.strtNeedsGrowP(meta))) {
    send(from, AcrEts__EtsReplyOk(ref));
    const m1 = core.strtMetaGrowCopy(meta); // !unique
    const s2 = al_wrap((-1n - core.strtFindSlot(m1, slab, key, h31)));
    if (al_truthy(isBig)) {
      return acr_ets__strFastWriteSide(m1, slab, bigs, bfree, s2, key, val, h31, 0n, true);
    } else {
      return acr_ets__strFastWriteInline(m1, slab, bigs, bfree, s2, key, val, h31, 0n, true);
    }
  } else {
    send(from, AcrEts__EtsReplyOk(ref));
    const s2 = al_wrap((-1n - r));
    if (al_truthy(isBig)) {
      return acr_ets__strFastWriteSide(meta, slab, bigs, bfree, s2, key, val, h31, 0n, true);
    } else {
      return acr_ets__strFastWriteInline(meta, slab, bigs, bfree, s2, key, val, h31, 0n, true);
    }
  }
}

/** Execute non-TTL string counter update atomically with capacity pre-check and loop. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {string} key @param {bigint} delta @param {Pid<AcrEts__EtsShardReply>} from @param {bigint} ref @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec @returns {string} */
function acr_ets__strFastCounter(meta, slab, bigs, bfree, key, delta, from, ref) {
  const h31 = acr_ets__strHash(meta, key);
  const r = core.strtFindSlot(meta, slab, key, h31);
  const curText = ((r >= 0n) ? core.strtSlotValAt(meta, slab, bigs, r) : null);
  const res = core.etsCounterAdd(curText, delta);
  if (symbolp(res)) {
    send(from, AcrEts__EtsReplyErr(ref, res));
    return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
  } else {
    const nv = res;
    const ns = al_str(nv);
    const kl = al_len(key);
    const vl = al_len(ns);
    const oldVid = ((r >= 0n) ? core.strtSlotSideVid(meta, slab, r) : -1n);
    if (((r >= 0n) && al_truthy(core.strtSlotInplaceOkP(meta, r, vl)))) {
      send(from, AcrEts__EtsReplyInt(ref, nv));
      const s1 = core.strtWriteSlabValInplace(meta, slab, r, ns); // !unique
      const m1 = core.strtMetaUpdateInplace(meta, r, h31, vl); // !unique
      return acr_ets__etsShardLoopFast(m1, s1, bigs, bfree);
    } else if ((((r < 0n) && al_truthy(core.strtNeedsGrowP(meta)) && (!al_truthy(core.strtCanGrowMetaP(meta)))) ||
      (!(al_truthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl))))))) {
      send(from, AcrEts__EtsReplyErr(ref, sym("capacity")));
      return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
    } else if ((oldVid >= 0n)) {
      send(from, AcrEts__EtsReplyInt(ref, nv));
      const ob = core.strtSlotEntryBytes(meta, slab, r);
      const bfl = core.strtBfreeLen(meta);
      const b1 = vecSet(bigs, oldVid, ""); // !unique
      const bf1 = i32VecSet(bfree, bfl, oldVid); // !unique
      const m0 = core.strtMetaFreeBig(meta); // !unique
      return acr_ets__strFastWriteInline(m0, slab, b1, bf1, r, key, ns, h31, ob, null);
    } else if ((r >= 0n)) {
      send(from, AcrEts__EtsReplyInt(ref, nv));
      const ob = core.strtSlotEntryBytes(meta, slab, r);
      return acr_ets__strFastWriteInline(meta, slab, bigs, bfree, r, key, ns, h31, ob, null);
    } else if (al_truthy(core.strtNeedsGrowP(meta))) {
      send(from, AcrEts__EtsReplyInt(ref, nv));
      const m1 = core.strtMetaGrowCopy(meta); // !unique
      const s2 = al_wrap((-1n - core.strtFindSlot(m1, slab, key, h31)));
      return acr_ets__strFastWriteInline(m1, slab, bigs, bfree, s2, key, ns, h31, 0n, true);
    } else {
      send(from, AcrEts__EtsReplyInt(ref, nv));
      return acr_ets__strFastWriteInline(meta, slab, bigs, bfree, al_wrap((-1n - r)), key, ns, h31, 0n, true);
    }
  }
}

/** Delete string key in fast mode, releasing any side large value and auto-shrinking sparse arenas. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {string} key @param {Pid<AcrEts__EtsShardReply>} from @param {bigint} ref @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec @returns {string} */
function acr_ets__strFastDel(meta, slab, bigs, bfree, key, from, ref) {
  const hole = core.strtFindSlot(meta, slab, key, acr_ets__strHash(meta, key));
  send(from, AcrEts__EtsReplyOk(ref));
  if ((hole < 0n)) {
    return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
  } else {
    const vid = core.strtSlotSideVid(meta, slab, hole);
    if ((vid >= 0n)) {
      const bfl = core.strtBfreeLen(meta);
      const b1 = vecSet(bigs, vid, ""); // !unique
      const bf1 = i32VecSet(bfree, bfl, vid); // !unique
      const m0 = core.strtMetaFreeBig(meta); // !unique
      const m1 = core.strtDelSlot(m0, slab, hole); // !unique
      return acr_ets__strFastMaybeShrink(m1, slab, b1, bf1);
    } else {
      return acr_ets__strFastMaybeShrink(core.strtDelSlot(meta, slab, hole), slab, bigs, bfree);
    }
  }
}

/** Write one side-val batch item in fast mode into slab and continue batch. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {bigint} slot @param {string} key @param {bigint} vid @param {bigint} h31 @param {bigint} ob @param {boolean} isNew @param {readonly [string, string][]} rest @param {Pid<AcrEts__EtsShardReply>} from @param {bigint} ref @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec @returns {string} */
function acr_ets__strFastPmSideSlab(meta, slab, bigs, bfree, slot, key, vid, h31, ob, isNew, rest, from, ref) {
  const kl = al_len(key);
  const need = core.strtEntryNeed(kl, core.strtSideThresh());
  if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
    const u = core.strtUsed(meta);
    const s1 = core.strtWriteSlabSideEntry(slab, u, key, vid); // !unique
    const m1 = core.strtMetaWriteSideSlot(meta, slot, h31, kl, u, need, ob, isNew); // !unique
    return acr_ets__strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
  } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
    const ns0 = core.strtCompactSlab(meta, slab, need); // !unique
    const m0 = core.strtCompactMeta(meta, slab); // !unique
    const u = core.strtUsed(m0);
    const s1 = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
    const m1 = core.strtMetaWriteSideSlot(m0, slot, h31, kl, u, need, ob, isNew); // !unique
    return acr_ets__strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
  } else {
    const u = core.strtUsed(meta);
    const ns0 = core.strtGrowSlab(slab, u, need); // !unique
    const s1 = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
    const m1 = core.strtMetaWriteSideSlot(meta, slot, h31, kl, u, need, ob, isNew); // !unique
    return acr_ets__strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
  }
}

/** Write one inline batch item in fast mode into slab and continue batch. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {bigint} slot @param {string} key @param {string} val @param {bigint} h31 @param {bigint} ob @param {boolean} isNew @param {readonly [string, string][]} rest @param {Pid<AcrEts__EtsShardReply>} from @param {bigint} ref @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec @returns {string} */
function acr_ets__strFastPmInline(meta, slab, bigs, bfree, slot, key, val, h31, ob, isNew, rest, from, ref) {
  const kl = al_len(key);
  const vl = al_len(val);
  const need = core.strtEntryNeed(kl, vl);
  if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
    const u = core.strtUsed(meta);
    const s1 = core.strtWriteSlabEntry(slab, u, key, val); // !unique
    const m1 = core.strtMetaWriteSlot(meta, slot, h31, kl, vl, u, need, ob, isNew); // !unique
    return acr_ets__strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
  } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
    const ns0 = core.strtCompactSlab(meta, slab, need); // !unique
    const m0 = core.strtCompactMeta(meta, slab); // !unique
    const u = core.strtUsed(m0);
    const s1 = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
    const m1 = core.strtMetaWriteSlot(m0, slot, h31, kl, vl, u, need, ob, isNew); // !unique
    return acr_ets__strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
  } else {
    const u = core.strtUsed(meta);
    const ns0 = core.strtGrowSlab(slab, u, need); // !unique
    const s1 = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
    const m1 = core.strtMetaWriteSlot(meta, slot, h31, kl, vl, u, need, ob, isNew); // !unique
    return acr_ets__strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
  }
}

/** Apply one validated ordered batch of string writes in non-TTL fast mode, then reply Ok. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {readonly [string, string][]} entries @param {Pid<AcrEts__EtsShardReply>} from @param {bigint} ref @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec @returns {string} */
function acr_ets__strFastPutMany(meta, slab, bigs, bfree, entries, from, ref) {
  if ((entries === null)) {
    send(from, AcrEts__EtsReplyOk(ref));
    return acr_ets__strFastMaybeShrink(meta, slab, bigs, bfree);
  } else {
    const entry = head(entries);
    const rest = tail(entries);
    const key = head(entry);
    const val = tail(entry);
    const kl = al_len(key);
    const vl = al_len(val);
    const isBig = al_bool((vl >= core.strtSideThresh()));
    const h31 = acr_ets__strHash(meta, key);
    const r = core.strtFindSlot(meta, slab, key, h31);
    const oldVid = ((r >= 0n) ? core.strtSlotSideVid(meta, slab, r) : -1n);
    if (((oldVid >= 0n) && al_truthy(isBig))) {
      return acr_ets__strFastPutMany(meta, slab, vecSet(bigs, oldVid, val), bfree, rest, from, ref);
    } else if (((r >= 0n) && al_truthy(core.strtSlotInplaceOkP(meta, r, vl)))) {
      const s1 = core.strtWriteSlabValInplace(meta, slab, r, val); // !unique
      const m1 = core.strtMetaUpdateInplace(meta, r, h31, vl); // !unique
      return acr_ets__strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
    } else if (((r < 0n) && al_truthy(core.strtNeedsGrowP(meta)))) {
      if ((!al_truthy(core.strtCanGrowMetaP(meta)))) {
        send(from, AcrEts__EtsReplyErr(ref, sym("capacity")));
        return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
      } else {
        return acr_ets__strFastPutMany(core.strtMetaGrowCopy(meta), slab, bigs, bfree, entries, from, ref);
      }
    } else if (((al_truthy(isBig) && (!al_truthy(core.strtCanAllocBigP(meta)))) ||
      (!(al_truthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl))))))) {
      send(from, AcrEts__EtsReplyErr(ref, sym("capacity")));
      return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
    } else if ((oldVid >= 0n)) {
      const ob = core.strtSlotEntryBytes(meta, slab, r);
      const bfl = core.strtBfreeLen(meta);
      const b1 = vecSet(bigs, oldVid, ""); // !unique
      const bf1 = i32VecSet(bfree, bfl, oldVid); // !unique
      const m0 = core.strtMetaFreeBig(meta); // !unique
      return acr_ets__strFastPmInline(m0, slab, b1, bf1, r, key, val, h31, ob, null, rest, from, ref);
    } else if (al_truthy(isBig)) {
      const isNew = al_bool((r < 0n));
      const slot = (al_truthy(isNew) ? al_wrap((-1n - r)) : r);
      const ob = (al_truthy(isNew) ? 0n : core.strtSlotEntryBytes(meta, slab, slot));
      const bfl = core.strtBfreeLen(meta);
      if ((bfl > 0n)) {
        const vid = al_vec_ref(bfree, al_wrap((bfl - 1n)));
        const b1 = vecSet(bigs, vid, val); // !unique
        const m0 = core.strtMetaAllocBig(meta, true); // !unique
        return acr_ets__strFastPmSideSlab(m0, slab, b1, bfree, slot, key, vid, h31, ob, isNew, rest, from, ref);
      } else {
        const vid = core.strtBigLen(meta);
        const bcap = al_len(bigs);
        if ((vid < bcap)) {
          const b1 = vecSet(bigs, vid, val); // !unique
          const m0 = core.strtMetaAllocBig(meta, null); // !unique
          return acr_ets__strFastPmSideSlab(m0, slab, b1, bfree, slot, key, vid, h31, ob, isNew, rest, from, ref);
        } else {
          const nb = core.strtGrowBigs(bigs); // !unique
          const ncap = al_len(nb);
          const nbf = core.strtGrowBfree(bfree, 0n, ncap); // !unique
          const b1 = vecSet(nb, vid, val); // !unique
          const m0 = core.strtMetaAllocBig(meta, null); // !unique
          return acr_ets__strFastPmSideSlab(m0, slab, b1, nbf, slot, key, vid, h31, ob, isNew, rest, from, ref);
        }
      }
    } else {
      const isNew = al_bool((r < 0n));
      const slot = (al_truthy(isNew) ? al_wrap((-1n - r)) : r);
      const ob = (al_truthy(isNew) ? 0n : core.strtSlotEntryBytes(meta, slab, slot));
      return acr_ets__strFastPmInline(meta, slab, bigs, bfree, slot, key, val, h31, ob, isNew, rest, from, ref);
    }
  }
}

/** Zero-TTL-overhead string shard TCO loop; promotes seamlessly to TTL mode on first EtsCmdPutTtl. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec @returns {string} */
function acr_ets__etsShardLoopFast(meta, slab, bigs, bfree) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdGet")) {
    const key = __xar_msg.key;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets__etsExpiredP(dl))) {
      null;
    } else if ((!stringp(key))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
    } else {
      send(
        from,
        AcrEts__EtsReplyVal(ref_2, core.strtGet(meta, slab, bigs, key, acr_ets__strHash(meta, key)))
      );
    }
    return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdPut")) {
    const key = __xar_msg.key;
    const val = __xar_msg.val;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets__etsExpiredP(dl))) {
      return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
    } else if ((!(stringp(key) && stringp(val)))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
      return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
    } else {
      return acr_ets__strFastPut(meta, slab, bigs, bfree, key, val, from, ref_2);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdHas")) {
    const key = __xar_msg.key;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets__etsExpiredP(dl))) {
      null;
    } else if ((!stringp(key))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
    } else {
      send(from, AcrEts__EtsReplyBool(ref_2, core.strtHas(meta, slab, key, acr_ets__strHash(meta, key))));
    }
    return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdDel")) {
    const key = __xar_msg.key;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets__etsExpiredP(dl))) {
      return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
    } else if ((!stringp(key))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
      return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
    } else {
      return acr_ets__strFastDel(meta, slab, bigs, bfree, key, from, ref_2);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdPutMany")) {
    const entries = __xar_msg.entries;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets__etsExpiredP(dl))) {
      return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
    } else if ((!al_truthy(acr_ets__etsValidEntriesP(entries)))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
      return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
    } else {
      return acr_ets__strFastPutMany(meta, slab, bigs, bfree, entries, from, ref_2);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdGetMany")) {
    const keys = __xar_msg.keys;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets__etsExpiredP(dl))) {
      null;
    } else if ((!al_truthy(acr_ets__etsValidKeysP(keys)))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
    } else {
      send(from, AcrEts__EtsReplyMany(ref_2, core.strtReadMany(meta, slab, bigs, keys, null)));
    }
    return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdUpdateCounter")) {
    const key = __xar_msg.key;
    const delta = __xar_msg.delta;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets__etsExpiredP(dl))) {
      return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
    } else if ((!stringp(key))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
      return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
    } else {
      return acr_ets__strFastCounter(meta, slab, bigs, bfree, key, delta, from, ref_2);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdSize")) {
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets__etsExpiredP(dl))) {
      null;
    } else {
      send(from, AcrEts__EtsReplyInt(ref_2, core.strtSize(meta)));
    }
    return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdKeys")) {
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets__etsExpiredP(dl))) {
      null;
    } else {
      send(from, AcrEts__EtsReplyKeys(ref_2, core.strtKeys(meta, slab)));
    }
    return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdTtl")) {
    const key = __xar_msg.key;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets__etsExpiredP(dl))) {
      null;
    } else if ((!stringp(key))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
    } else {
      const hit = core.strtHas(meta, slab, key, acr_ets__strHash(meta, key));
      send(from, AcrEts__EtsReplyInt(ref_2, (al_truthy(hit) ? -1n : -2n)));
    }
    return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdExpireNow")) {
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets__etsExpiredP(dl))) {
      null;
    } else {
      send(from, AcrEts__EtsReplyInt(ref_2, 0n));
    }
    return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdPutTtl")) {
    const key = __xar_msg.key;
    const val = __xar_msg.val;
    const ttlMs = __xar_msg.ttlMs;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets__etsExpiredP(dl))) {
      return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
    } else if ((!(stringp(key) && stringp(val)))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
      return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
    } else if ((ttlMs <= 0n)) {
      return acr_ets__strFastDel(meta, slab, bigs, bfree, key, from, ref_2);
    } else {
      const nms = al_wrap(al_div(sysTimeNs(), 1000000n));
      const cap = core.strtCap(meta);
      return acr_ets__strTtlPut(meta, slab, bigs, bfree, new Int32Array(al_idx(cap)).fill(Number(-1n)), wh.wheelNew(nms, 16n), key, val, true, acr_ets__etsCalcExp(nms, ttlMs), from, ref_2);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdStop")) {
    return sym("stopped");
  }
  return acr_ets__etsShardLoopFast(meta, slab, bigs, bfree);
}

/** Shrink meta (remapping tn/w) and/or slab in TTL mode if occupancy fell below hysteresis thresholds. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlShrinkCore(meta, slab, bigs, bfree, tn, w) {
  if (al_truthy(core.strtShouldShrinkMetaP(meta))) {
    const ocap = core.strtCap(meta);
    const ncap = core.strtShrinkMetaTarget(meta);
    const nm = core.strtMetaResizeCopy(meta, ncap); // !unique
    const ntn = core.strtRemapTnodes(meta, nm, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
    const nw = core.strtRemapWheel(meta, nm, tn, w, 0n, ocap); // !unique
    if (al_truthy(core.strtShouldShrinkSlabP(nm, slab))) {
      const ns = core.strtShrinkSlab(nm, slab); // !unique
      const nm2 = core.strtCompactMeta(nm, slab); // !unique
      return acr_ets__etsShardLoopTtl(nm2, ns, bigs, bfree, ntn, nw);
    } else {
      return acr_ets__etsShardLoopTtl(nm, slab, bigs, bfree, ntn, nw);
    }
  } else if (al_truthy(core.strtShouldShrinkSlabP(meta, slab))) {
    const ns = core.strtShrinkSlab(meta, slab); // !unique
    const m2 = core.strtCompactMeta(meta, slab); // !unique
    return acr_ets__etsShardLoopTtl(m2, ns, bigs, bfree, tn, w);
  } else {
    return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  }
}

/** Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in TTL mode. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlMaybeShrink(meta, slab, bigs, bfree, tn, w) {
  if (al_truthy(core.strtShouldResetBigsP(meta, bigs))) {
    return acr_ets__strTtlShrinkCore(core.strtMetaResetBigs(meta), slab, new Array(al_idx(0n)).fill(""), new Int32Array(al_idx(0n)).fill(Number(0n)), tn, w);
  } else {
    return acr_ets__strTtlShrinkCore(meta, slab, bigs, bfree, tn, w);
  }
}

/** After draining expired TTL entries, shrink sparse arenas before dispatching cmd. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {AcrEts__EtsShardCmd} cmd @param {bigint} nowNs @param {bigint} nowMs @param {bigint} evicted @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlDrainDone(meta, slab, bigs, bfree, tn, w, cmd, nowNs, nowMs, evicted) {
  const rst = core.strtShouldResetBigsP(meta, bigs);
  const m0 = (al_truthy(rst) ? core.strtMetaResetBigs(meta) : meta); // !unique
  const b0 = (al_truthy(rst) ? new Array(al_idx(0n)).fill("") : bigs); // !unique
  const bf0 = (al_truthy(rst) ? new Int32Array(al_idx(0n)).fill(Number(0n)) : bfree); // !unique
  if (al_truthy(core.strtShouldShrinkMetaP(m0))) {
    const ocap = core.strtCap(m0);
    const ncap = core.strtShrinkMetaTarget(m0);
    const nm = core.strtMetaResizeCopy(m0, ncap); // !unique
    const ntn = core.strtRemapTnodes(m0, nm, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
    const nw = core.strtRemapWheel(m0, nm, tn, w, 0n, ocap); // !unique
    if (al_truthy(core.strtShouldShrinkSlabP(nm, slab))) {
      const ns = core.strtShrinkSlab(nm, slab); // !unique
      const nm2 = core.strtCompactMeta(nm, slab); // !unique
      return acr_ets__strTtlDispatch(nm2, ns, b0, bf0, ntn, nw, cmd, nowNs, nowMs, evicted);
    } else {
      return acr_ets__strTtlDispatch(nm, slab, b0, bf0, ntn, nw, cmd, nowNs, nowMs, evicted);
    }
  } else if (al_truthy(core.strtShouldShrinkSlabP(m0, slab))) {
    const ns = core.strtShrinkSlab(m0, slab); // !unique
    const m2 = core.strtCompactMeta(m0, slab); // !unique
    return acr_ets__strTtlDispatch(m2, ns, b0, bf0, tn, w, cmd, nowNs, nowMs, evicted);
  } else {
    return acr_ets__strTtlDispatch(m0, slab, b0, bf0, tn, w, cmd, nowNs, nowMs, evicted);
  }
}

/** Drain all due entries from wheel W-EXP-HEAD via 3-pass backward-shift (freeing side bigs), then dispatch. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {AcrEts__EtsShardCmd} cmd @param {bigint} nowNs @param {bigint} nowMs @param {bigint} evicted @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlDrain(meta, slab, bigs, bfree, tn, w, cmd, nowNs, nowMs, evicted) {
  if ((wh.wheelExpHead(w) < 0n)) {
    return acr_ets__strTtlDrainDone(meta, slab, bigs, bfree, tn, w, cmd, nowNs, nowMs, evicted);
  } else {
    const w1 = wh.wheelPopExpired(w); // !unique
    const hole = wh.wheelRet0(w1);
    if (((hole < 0n) || (hole >= core.strtCap(meta)))) {
      return acr_ets__strTtlDrain(meta, slab, bigs, bfree, tn, w1, cmd, nowNs, nowMs, evicted);
    } else {
      const vid = core.strtSlotSideVid(meta, slab, hole);
      const tn0 = i32VecSet(tn, hole, -1n); // !unique
      const w2 = core.strtShiftWheel(meta, tn0, w1, hole); // !unique
      const tn1 = core.strtShiftTnodes(meta, tn0, hole); // !unique
      if ((vid >= 0n)) {
        const bfl = core.strtBfreeLen(meta);
        const b1 = vecSet(bigs, vid, ""); // !unique
        const bf1 = i32VecSet(bfree, bfl, vid); // !unique
        const m0 = core.strtMetaFreeBig(meta); // !unique
        const m1 = core.strtDelSlot(m0, slab, hole); // !unique
        return acr_ets__strTtlDrain(m1, slab, b1, bf1, tn1, w2, cmd, nowNs, nowMs, al_wrap((evicted + 1n)));
      } else {
        return acr_ets__strTtlDrain(core.strtDelSlot(meta, slab, hole), slab, bigs, bfree, tn1, w2, cmd, nowNs, nowMs, al_wrap((evicted + 1n)));
      }
    }
  }
}

/** Schedule or cancel wheel node for slot s after a TTL-mode string write, then loop. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {bigint} s @param {boolean} withTtl @param {bigint} expMs @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlFinishLink(meta, slab, bigs, bfree, tn, w, s, withTtl, expMs) {
  const oldNid = al_vec_ref(tn, s);
  if (al_truthy(withTtl)) {
    const w1 = wh.wheelSchedule(w, oldNid, s, expMs); // !unique
    const tn1 = i32VecSet(tn, s, wh.wheelRet0(w1)); // !unique
    return acr_ets__strTtlMaybeShrink(meta, slab, bigs, bfree, tn1, w1);
  } else if ((oldNid >= 0n)) {
    const w1 = wh.wheelCancel(w, oldNid); // !unique
    const tn1 = i32VecSet(tn, s, -1n); // !unique
    return acr_ets__strTtlMaybeShrink(meta, slab, bigs, bfree, tn1, w1);
  } else {
    return acr_ets__strTtlMaybeShrink(meta, slab, bigs, bfree, tn, w);
  }
}

/** Append inline string entry in TTL mode and finish wheel scheduling (or preserve TTL for counters). */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {bigint} s @param {string} key @param {string} val @param {bigint} h31 @param {bigint} oldBytes @param {boolean} isNew @param {boolean} withTtl @param {bigint} expMs @param {boolean} preserveTtl @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlWriteInline(meta, slab, bigs, bfree, tn, w, s, key, val, h31, oldBytes, isNew, withTtl, expMs, preserveTtl) {
  const kl = al_len(key);
  const vl = al_len(val);
  const need = core.strtEntryNeed(kl, vl);
  if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
    const u = core.strtUsed(meta);
    const s1 = core.strtWriteSlabEntry(slab, u, key, val); // !unique
    const m1 = core.strtMetaWriteSlot(meta, s, h31, kl, vl, u, need, oldBytes, isNew); // !unique
    if (al_truthy(preserveTtl)) {
      return acr_ets__strTtlMaybeShrink(m1, s1, bigs, bfree, tn, w);
    } else {
      return acr_ets__strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs);
    }
  } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
    const ns0 = core.strtCompactSlab(meta, slab, need); // !unique
    const m0 = core.strtCompactMeta(meta, slab); // !unique
    const u = core.strtUsed(m0);
    const s1 = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
    const m1 = core.strtMetaWriteSlot(m0, s, h31, kl, vl, u, need, oldBytes, isNew); // !unique
    if (al_truthy(preserveTtl)) {
      return acr_ets__strTtlMaybeShrink(m1, s1, bigs, bfree, tn, w);
    } else {
      return acr_ets__strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs);
    }
  } else {
    const u = core.strtUsed(meta);
    const ns0 = core.strtGrowSlab(slab, u, need); // !unique
    const s1 = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
    const m1 = core.strtMetaWriteSlot(meta, s, h31, kl, vl, u, need, oldBytes, isNew); // !unique
    if (al_truthy(preserveTtl)) {
      return acr_ets__strTtlMaybeShrink(m1, s1, bigs, bfree, tn, w);
    } else {
      return acr_ets__strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs);
    }
  }
}

/** Append side-arena (>=1 KiB) entry [key][u32 vid] into slab in TTL mode, then finish wheel link. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {bigint} s @param {string} key @param {bigint} vid @param {bigint} h31 @param {bigint} oldBytes @param {boolean} isNew @param {boolean} withTtl @param {bigint} expMs @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlWriteSideSlab(meta, slab, bigs, bfree, tn, w, s, key, vid, h31, oldBytes, isNew, withTtl, expMs) {
  const kl = al_len(key);
  const need = core.strtEntryNeed(kl, core.strtSideThresh());
  if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
    const u = core.strtUsed(meta);
    const s1 = core.strtWriteSlabSideEntry(slab, u, key, vid); // !unique
    const m1 = core.strtMetaWriteSideSlot(meta, s, h31, kl, u, need, oldBytes, isNew); // !unique
    return acr_ets__strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs);
  } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
    const ns0 = core.strtCompactSlab(meta, slab, need); // !unique
    const m0 = core.strtCompactMeta(meta, slab); // !unique
    const u = core.strtUsed(m0);
    const s1 = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
    const m1 = core.strtMetaWriteSideSlot(m0, s, h31, kl, u, need, oldBytes, isNew); // !unique
    return acr_ets__strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs);
  } else {
    const u = core.strtUsed(meta);
    const ns0 = core.strtGrowSlab(slab, u, need); // !unique
    const s1 = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
    const m1 = core.strtMetaWriteSideSlot(meta, s, h31, kl, u, need, oldBytes, isNew); // !unique
    return acr_ets__strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs);
  }
}

/** Allocate a side-arena slot in TTL mode and write [key][u32 vid] into slab. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {bigint} s @param {string} key @param {string} val @param {bigint} h31 @param {bigint} oldBytes @param {boolean} isNew @param {boolean} withTtl @param {bigint} expMs @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlWriteSide(meta, slab, bigs, bfree, tn, w, s, key, val, h31, oldBytes, isNew, withTtl, expMs) {
  const bfl = core.strtBfreeLen(meta);
  if ((bfl > 0n)) {
    const vid = al_vec_ref(bfree, al_wrap((bfl - 1n)));
    const b1 = vecSet(bigs, vid, val); // !unique
    const m0 = core.strtMetaAllocBig(meta, true); // !unique
    return acr_ets__strTtlWriteSideSlab(m0, slab, b1, bfree, tn, w, s, key, vid, h31, oldBytes, isNew, withTtl, expMs);
  } else {
    const vid = core.strtBigLen(meta);
    const bcap = al_len(bigs);
    if ((vid < bcap)) {
      const b1 = vecSet(bigs, vid, val); // !unique
      const m0 = core.strtMetaAllocBig(meta, null); // !unique
      return acr_ets__strTtlWriteSideSlab(m0, slab, b1, bfree, tn, w, s, key, vid, h31, oldBytes, isNew, withTtl, expMs);
    } else {
      const nb = core.strtGrowBigs(bigs); // !unique
      const ncap = al_len(nb);
      const nbf = core.strtGrowBfree(bfree, 0n, ncap); // !unique
      const b1 = vecSet(nb, vid, val); // !unique
      const m0 = core.strtMetaAllocBig(meta, null); // !unique
      return acr_ets__strTtlWriteSideSlab(m0, slab, b1, nbf, tn, w, s, key, vid, h31, oldBytes, isNew, withTtl, expMs);
    }
  }
}

/** Put or put-ttl in TTL mode with atomic capacity pre-check, zero-copy side arena, and 2x growth/remap. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {string} key @param {string} val @param {boolean} withTtl @param {bigint} expMs @param {Pid<AcrEts__EtsShardReply>} from @param {bigint} ref @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlPut(meta, slab, bigs, bfree, tn, w, key, val, withTtl, expMs, from, ref) {
  const h31 = acr_ets__strHash(meta, key);
  const r = core.strtFindSlot(meta, slab, key, h31);
  const kl = al_len(key);
  const vl = al_len(val);
  const isBig = al_bool((vl >= core.strtSideThresh()));
  const oldVid = ((r >= 0n) ? core.strtSlotSideVid(meta, slab, r) : -1n);
  const needsWn = (al_truthy(withTtl) ? (al_bool((r < 0n)) || al_bool((al_vec_ref(tn, r) < 0n))) : null);
  const inpl = ((r >= 0n) ? core.strtSlotInplaceOkP(meta, r, vl) : null);
  if ((al_truthy(needsWn) && (!al_truthy(wh.wheelCanAllocP(w))))) {
    send(from, AcrEts__EtsReplyErr(ref, sym("capacity")));
    return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  } else if (((oldVid >= 0n) && al_truthy(isBig))) {
    send(from, AcrEts__EtsReplyOk(ref));
    return acr_ets__strTtlFinishLink(meta, slab, vecSet(bigs, oldVid, val), bfree, tn, w, r, withTtl, expMs);
  } else if (al_truthy(inpl)) {
    send(from, AcrEts__EtsReplyOk(ref));
    const s1 = core.strtWriteSlabValInplace(meta, slab, r, val); // !unique
    const m1 = core.strtMetaUpdateInplace(meta, r, h31, vl); // !unique
    return acr_ets__strTtlFinishLink(m1, s1, bigs, bfree, tn, w, r, withTtl, expMs);
  } else if ((((r < 0n) && al_truthy(core.strtNeedsGrowP(meta)) && (!al_truthy(core.strtCanGrowMetaP(meta)))) ||
    (al_truthy(isBig) && (!al_truthy(core.strtCanAllocBigP(meta)))) ||
    (!(al_truthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl))))))) {
    send(from, AcrEts__EtsReplyErr(ref, sym("capacity")));
    return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  } else if ((oldVid >= 0n)) {
    send(from, AcrEts__EtsReplyOk(ref));
    const ob = core.strtSlotEntryBytes(meta, slab, r);
    const bfl = core.strtBfreeLen(meta);
    const b1 = vecSet(bigs, oldVid, ""); // !unique
    const bf1 = i32VecSet(bfree, bfl, oldVid); // !unique
    const m0 = core.strtMetaFreeBig(meta); // !unique
    return acr_ets__strTtlWriteInline(m0, slab, b1, bf1, tn, w, r, key, val, h31, ob, null, withTtl, expMs, null);
  } else if ((r >= 0n)) {
    send(from, AcrEts__EtsReplyOk(ref));
    const ob = core.strtSlotEntryBytes(meta, slab, r);
    if (al_truthy(isBig)) {
      return acr_ets__strTtlWriteSide(meta, slab, bigs, bfree, tn, w, r, key, val, h31, ob, null, withTtl, expMs);
    } else {
      return acr_ets__strTtlWriteInline(meta, slab, bigs, bfree, tn, w, r, key, val, h31, ob, null, withTtl, expMs, null);
    }
  } else if (al_truthy(core.strtNeedsGrowP(meta))) {
    send(from, AcrEts__EtsReplyOk(ref));
    const ocap = core.strtCap(meta);
    const nm = core.strtMetaGrowCopy(meta); // !unique
    const ncap = core.strtCap(nm);
    const ntn = core.strtRemapTnodes(meta, nm, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
    const nw = core.strtRemapWheel(meta, nm, tn, w, 0n, ocap); // !unique
    const s2 = al_wrap((-1n - core.strtFindSlot(nm, slab, key, h31)));
    if (al_truthy(isBig)) {
      return acr_ets__strTtlWriteSide(nm, slab, bigs, bfree, ntn, nw, s2, key, val, h31, 0n, true, withTtl, expMs);
    } else {
      return acr_ets__strTtlWriteInline(nm, slab, bigs, bfree, ntn, nw, s2, key, val, h31, 0n, true, withTtl, expMs, null);
    }
  } else {
    send(from, AcrEts__EtsReplyOk(ref));
    const s2 = al_wrap((-1n - r));
    if (al_truthy(isBig)) {
      return acr_ets__strTtlWriteSide(meta, slab, bigs, bfree, tn, w, s2, key, val, h31, 0n, true, withTtl, expMs);
    } else {
      return acr_ets__strTtlWriteInline(meta, slab, bigs, bfree, tn, w, s2, key, val, h31, 0n, true, withTtl, expMs, null);
    }
  }
}

/** Delete string key in TTL mode via 3-pass backward-shift, freeing any side value and shrinking if sparse. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {string} key @param {Pid<AcrEts__EtsShardReply>} from @param {bigint} ref @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlDel(meta, slab, bigs, bfree, tn, w, key, from, ref) {
  const hole = core.strtFindSlot(meta, slab, key, acr_ets__strHash(meta, key));
  send(from, AcrEts__EtsReplyOk(ref));
  if ((hole < 0n)) {
    return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  } else {
    const oldNid = al_vec_ref(tn, hole);
    const vid = core.strtSlotSideVid(meta, slab, hole);
    const w1 = ((oldNid >= 0n) ? wh.wheelCancel(w, oldNid) : w); // !unique
    const tn0 = i32VecSet(tn, hole, -1n); // !unique
    const w2 = core.strtShiftWheel(meta, tn0, w1, hole); // !unique
    const tn1 = core.strtShiftTnodes(meta, tn0, hole); // !unique
    if ((vid >= 0n)) {
      const bfl = core.strtBfreeLen(meta);
      const b1 = vecSet(bigs, vid, ""); // !unique
      const bf1 = i32VecSet(bfree, bfl, vid); // !unique
      const m0 = core.strtMetaFreeBig(meta); // !unique
      const m1 = core.strtDelSlot(m0, slab, hole); // !unique
      return acr_ets__strTtlMaybeShrink(m1, slab, b1, bf1, tn1, w2);
    } else {
      return acr_ets__strTtlMaybeShrink(core.strtDelSlot(meta, slab, hole), slab, bigs, bfree, tn1, w2);
    }
  }
}

/** Update counter in TTL mode with capacity pre-check, preserving any existing TTL on live keys. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {string} key @param {bigint} delta @param {Pid<AcrEts__EtsShardReply>} from @param {bigint} ref @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlCounter(meta, slab, bigs, bfree, tn, w, key, delta, from, ref) {
  const h31 = acr_ets__strHash(meta, key);
  const r = core.strtFindSlot(meta, slab, key, h31);
  const curText = ((r >= 0n) ? core.strtSlotValAt(meta, slab, bigs, r) : null);
  const res = core.etsCounterAdd(curText, delta);
  if (symbolp(res)) {
    send(from, AcrEts__EtsReplyErr(ref, res));
    return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  } else {
    const nv = res;
    const ns = al_str(nv);
    const kl = al_len(key);
    const vl = al_len(ns);
    const oldVid = ((r >= 0n) ? core.strtSlotSideVid(meta, slab, r) : -1n);
    if (((r >= 0n) && al_truthy(core.strtSlotInplaceOkP(meta, r, vl)))) {
      send(from, AcrEts__EtsReplyInt(ref, nv));
      const s1 = core.strtWriteSlabValInplace(meta, slab, r, ns); // !unique
      const m1 = core.strtMetaUpdateInplace(meta, r, h31, vl); // !unique
      return acr_ets__etsShardLoopTtl(m1, s1, bigs, bfree, tn, w);
    } else if ((((r < 0n) && al_truthy(core.strtNeedsGrowP(meta)) && (!al_truthy(core.strtCanGrowMetaP(meta)))) ||
      (!(al_truthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl))))))) {
      send(from, AcrEts__EtsReplyErr(ref, sym("capacity")));
      return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else if ((oldVid >= 0n)) {
      send(from, AcrEts__EtsReplyInt(ref, nv));
      const ob = core.strtSlotEntryBytes(meta, slab, r);
      const bfl = core.strtBfreeLen(meta);
      const b1 = vecSet(bigs, oldVid, ""); // !unique
      const bf1 = i32VecSet(bfree, bfl, oldVid); // !unique
      const m0 = core.strtMetaFreeBig(meta); // !unique
      return acr_ets__strTtlWriteInline(m0, slab, b1, bf1, tn, w, r, key, ns, h31, ob, null, null, 0n, true);
    } else if ((r >= 0n)) {
      send(from, AcrEts__EtsReplyInt(ref, nv));
      const ob = core.strtSlotEntryBytes(meta, slab, r);
      return acr_ets__strTtlWriteInline(meta, slab, bigs, bfree, tn, w, r, key, ns, h31, ob, null, null, 0n, true);
    } else if (al_truthy(core.strtNeedsGrowP(meta))) {
      send(from, AcrEts__EtsReplyInt(ref, nv));
      const ocap = core.strtCap(meta);
      const nm = core.strtMetaGrowCopy(meta); // !unique
      const ncap = core.strtCap(nm);
      const ntn = core.strtRemapTnodes(meta, nm, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
      const nw = core.strtRemapWheel(meta, nm, tn, w, 0n, ocap); // !unique
      const s2 = al_wrap((-1n - core.strtFindSlot(nm, slab, key, h31)));
      return acr_ets__strTtlWriteInline(nm, slab, bigs, bfree, ntn, nw, s2, key, ns, h31, 0n, true, null, 0n, true);
    } else {
      send(from, AcrEts__EtsReplyInt(ref, nv));
      return acr_ets__strTtlWriteInline(meta, slab, bigs, bfree, tn, w, al_wrap((-1n - r)), key, ns, h31, 0n, true, null, 0n, true);
    }
  }
}

/** Write one side-val batch item in TTL mode into slab (TTL already cancelled) and continue batch. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {bigint} slot @param {string} key @param {bigint} vid @param {bigint} h31 @param {bigint} ob @param {boolean} isNew @param {readonly [string, string][]} rest @param {Pid<AcrEts__EtsShardReply>} from @param {bigint} ref @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlPmSideSlab(meta, slab, bigs, bfree, tn, w, slot, key, vid, h31, ob, isNew, rest, from, ref) {
  const kl = al_len(key);
  const need = core.strtEntryNeed(kl, core.strtSideThresh());
  if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
    const u = core.strtUsed(meta);
    const s1 = core.strtWriteSlabSideEntry(slab, u, key, vid); // !unique
    const m1 = core.strtMetaWriteSideSlot(meta, slot, h31, kl, u, need, ob, isNew); // !unique
    return acr_ets__strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
  } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
    const ns0 = core.strtCompactSlab(meta, slab, need); // !unique
    const m0 = core.strtCompactMeta(meta, slab); // !unique
    const u = core.strtUsed(m0);
    const s1 = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
    const m1 = core.strtMetaWriteSideSlot(m0, slot, h31, kl, u, need, ob, isNew); // !unique
    return acr_ets__strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
  } else {
    const u = core.strtUsed(meta);
    const ns0 = core.strtGrowSlab(slab, u, need); // !unique
    const s1 = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
    const m1 = core.strtMetaWriteSideSlot(meta, slot, h31, kl, u, need, ob, isNew); // !unique
    return acr_ets__strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
  }
}

/** Write one inline batch item in TTL mode into slab (TTL already cancelled) and continue batch. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {bigint} slot @param {string} key @param {string} val @param {bigint} h31 @param {bigint} ob @param {boolean} isNew @param {readonly [string, string][]} rest @param {Pid<AcrEts__EtsShardReply>} from @param {bigint} ref @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlPmInline(meta, slab, bigs, bfree, tn, w, slot, key, val, h31, ob, isNew, rest, from, ref) {
  const kl = al_len(key);
  const vl = al_len(val);
  const need = core.strtEntryNeed(kl, vl);
  if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
    const u = core.strtUsed(meta);
    const s1 = core.strtWriteSlabEntry(slab, u, key, val); // !unique
    const m1 = core.strtMetaWriteSlot(meta, slot, h31, kl, vl, u, need, ob, isNew); // !unique
    return acr_ets__strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
  } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
    const ns0 = core.strtCompactSlab(meta, slab, need); // !unique
    const m0 = core.strtCompactMeta(meta, slab); // !unique
    const u = core.strtUsed(m0);
    const s1 = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
    const m1 = core.strtMetaWriteSlot(m0, slot, h31, kl, vl, u, need, ob, isNew); // !unique
    return acr_ets__strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
  } else {
    const u = core.strtUsed(meta);
    const ns0 = core.strtGrowSlab(slab, u, need); // !unique
    const s1 = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
    const m1 = core.strtMetaWriteSlot(meta, slot, h31, kl, vl, u, need, ob, isNew); // !unique
    return acr_ets__strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
  }
}

/** Apply one validated ordered write batch in TTL mode (cancelling overwritten TTLs), then reply Ok. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {readonly [string, string][]} entries @param {Pid<AcrEts__EtsShardReply>} from @param {bigint} ref @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlPutMany(meta, slab, bigs, bfree, tn, w, entries, from, ref) {
  if ((entries === null)) {
    send(from, AcrEts__EtsReplyOk(ref));
    return acr_ets__strTtlMaybeShrink(meta, slab, bigs, bfree, tn, w);
  } else {
    const entry = head(entries);
    const rest = tail(entries);
    const key = head(entry);
    const val = tail(entry);
    const kl = al_len(key);
    const vl = al_len(val);
    const isBig = al_bool((vl >= core.strtSideThresh()));
    const h31 = acr_ets__strHash(meta, key);
    const r = core.strtFindSlot(meta, slab, key, h31);
    const oldVid = ((r >= 0n) ? core.strtSlotSideVid(meta, slab, r) : -1n);
    if (((r < 0n) && al_truthy(core.strtNeedsGrowP(meta)))) {
      if ((!al_truthy(core.strtCanGrowMetaP(meta)))) {
        send(from, AcrEts__EtsReplyErr(ref, sym("capacity")));
        return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else {
        const ocap = core.strtCap(meta);
        const nm = core.strtMetaGrowCopy(meta); // !unique
        const ncap = core.strtCap(nm);
        const ntn = core.strtRemapTnodes(meta, nm, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
        const nw = core.strtRemapWheel(meta, nm, tn, w, 0n, ocap); // !unique
        return acr_ets__strTtlPutMany(nm, slab, bigs, bfree, ntn, nw, entries, from, ref);
      }
    } else if (((oldVid >= 0n) && al_truthy(isBig))) {
      const b1 = vecSet(bigs, oldVid, val); // !unique
      const oldNid = al_vec_ref(tn, r);
      if ((oldNid >= 0n)) {
        return acr_ets__strTtlPutMany(meta, slab, b1, bfree, i32VecSet(tn, r, -1n), wh.wheelCancel(w, oldNid), rest, from, ref);
      } else {
        return acr_ets__strTtlPutMany(meta, slab, b1, bfree, tn, w, rest, from, ref);
      }
    } else if (((r >= 0n) && al_truthy(core.strtSlotInplaceOkP(meta, r, vl)))) {
      const s1 = core.strtWriteSlabValInplace(meta, slab, r, val); // !unique
      const m1 = core.strtMetaUpdateInplace(meta, r, h31, vl); // !unique
      const oldNid = al_vec_ref(tn, r);
      if ((oldNid >= 0n)) {
        return acr_ets__strTtlPutMany(m1, s1, bigs, bfree, i32VecSet(tn, r, -1n), wh.wheelCancel(w, oldNid), rest, from, ref);
      } else {
        return acr_ets__strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
      }
    } else if (((al_truthy(isBig) && (!al_truthy(core.strtCanAllocBigP(meta)))) ||
      (!(al_truthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl))))))) {
      send(from, AcrEts__EtsReplyErr(ref, sym("capacity")));
      return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else {
      const isNew = al_bool((r < 0n));
      const slot = (al_truthy(isNew) ? al_wrap((-1n - r)) : r);
      const ob = (al_truthy(isNew) ? 0n : core.strtSlotEntryBytes(meta, slab, slot));
      const oldNid = (al_truthy(isNew) ? -1n : al_vec_ref(tn, slot));
      const w1 = ((oldNid >= 0n) ? wh.wheelCancel(w, oldNid) : w); // !unique
      const tn1 = ((oldNid >= 0n) ? i32VecSet(tn, slot, -1n) : tn); // !unique
      if ((oldVid >= 0n)) {
        const bfl = core.strtBfreeLen(meta);
        const b1 = vecSet(bigs, oldVid, ""); // !unique
        const bf1 = i32VecSet(bfree, bfl, oldVid); // !unique
        const m0 = core.strtMetaFreeBig(meta); // !unique
        return acr_ets__strTtlPmInline(m0, slab, b1, bf1, tn1, w1, slot, key, val, h31, ob, null, rest, from, ref);
      } else if (al_truthy(isBig)) {
        const bfl = core.strtBfreeLen(meta);
        if ((bfl > 0n)) {
          const vid = al_vec_ref(bfree, al_wrap((bfl - 1n)));
          const b1 = vecSet(bigs, vid, val); // !unique
          const m0 = core.strtMetaAllocBig(meta, true); // !unique
          return acr_ets__strTtlPmSideSlab(m0, slab, b1, bfree, tn1, w1, slot, key, vid, h31, ob, isNew, rest, from, ref);
        } else {
          const vid = core.strtBigLen(meta);
          const bcap = al_len(bigs);
          if ((vid < bcap)) {
            const b1 = vecSet(bigs, vid, val); // !unique
            const m0 = core.strtMetaAllocBig(meta, null); // !unique
            return acr_ets__strTtlPmSideSlab(m0, slab, b1, bfree, tn1, w1, slot, key, vid, h31, ob, isNew, rest, from, ref);
          } else {
            const nb = core.strtGrowBigs(bigs); // !unique
            const ncap = al_len(nb);
            const nbf = core.strtGrowBfree(bfree, 0n, ncap); // !unique
            const b1 = vecSet(nb, vid, val); // !unique
            const m0 = core.strtMetaAllocBig(meta, null); // !unique
            return acr_ets__strTtlPmSideSlab(m0, slab, b1, nbf, tn1, w1, slot, key, vid, h31, ob, isNew, rest, from, ref);
          }
        }
      } else {
        return acr_ets__strTtlPmInline(meta, slab, bigs, bfree, tn1, w1, slot, key, val, h31, ob, isNew, rest, from, ref);
      }
    }
  }
}

/** Compute remaining TTL in ms for a string key in TTL mode (>0 expiring, -1 persistent, -2 absent). */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {Int32Array} tn @param {bigint[]} w @param {string} key @param {bigint} nowMs @returns {bigint} */
function acr_ets__strTtlOf(meta, slab, tn, w, key, nowMs) {
  const r = core.strtFindSlot(meta, slab, key, acr_ets__strHash(meta, key));
  if ((r < 0n)) {
    return -2n;
  } else {
    const nid = al_vec_ref(tn, r);
    if ((nid < 0n)) {
      return -1n;
    } else {
      const rem = al_wrap((wh.wheelNodeExp(w, nid) - nowMs));
      if ((rem > 0n)) {
        return rem;
      } else {
        return 1n;
      }
    }
  }
}

/** Dispatch one string shard command in TTL mode after due expirations have been drained. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @param {AcrEts__EtsShardCmd} cmd @param {bigint} nowNs @param {bigint} nowMs @param {bigint} evicted @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__strTtlDispatch(meta, slab, bigs, bfree, tn, w, cmd, nowNs, nowMs, evicted) {
  const __xar_m = cmd;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsCmdPut")) {
    const key = __xar_m.key;
    const val = __xar_m.val;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets__etsExpiredWithP(dl, nowNs))) {
      return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else if ((!(stringp(key) && stringp(val)))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
      return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else {
      return acr_ets__strTtlPut(meta, slab, bigs, bfree, tn, w, key, val, null, 0n, from, ref_2);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsCmdPutTtl")) {
    const key = __xar_m.key;
    const val = __xar_m.val;
    const ttlMs = __xar_m.ttlMs;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets__etsExpiredWithP(dl, nowNs))) {
      return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else if ((!(stringp(key) && stringp(val)))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
      return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else if ((ttlMs <= 0n)) {
      return acr_ets__strTtlDel(meta, slab, bigs, bfree, tn, w, key, from, ref_2);
    } else {
      const nms = ((nowNs > 0n) ? nowMs : al_wrap(al_div(sysTimeNs(), 1000000n)));
      const w1 = wh.wheelAdvance(w, nms); // !unique
      const wcur = wh.wheelCur(w1);
      const effMs = ((nms < wcur) ? wcur : nms);
      return acr_ets__strTtlPut(meta, slab, bigs, bfree, tn, w1, key, val, true, acr_ets__etsCalcExp(effMs, ttlMs), from, ref_2);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsCmdGet")) {
    const key = __xar_m.key;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets__etsExpiredWithP(dl, nowNs))) {
      null;
    } else if ((!stringp(key))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
    } else {
      send(
        from,
        AcrEts__EtsReplyVal(ref_2, core.strtGet(meta, slab, bigs, key, acr_ets__strHash(meta, key)))
      );
    }
    return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsCmdHas")) {
    const key = __xar_m.key;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets__etsExpiredWithP(dl, nowNs))) {
      null;
    } else if ((!stringp(key))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
    } else {
      send(from, AcrEts__EtsReplyBool(ref_2, core.strtHas(meta, slab, key, acr_ets__strHash(meta, key))));
    }
    return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsCmdDel")) {
    const key = __xar_m.key;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets__etsExpiredWithP(dl, nowNs))) {
      return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else if ((!stringp(key))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
      return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else {
      return acr_ets__strTtlDel(meta, slab, bigs, bfree, tn, w, key, from, ref_2);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsCmdUpdateCounter")) {
    const key = __xar_m.key;
    const delta = __xar_m.delta;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets__etsExpiredWithP(dl, nowNs))) {
      return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else if ((!stringp(key))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
      return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else {
      return acr_ets__strTtlCounter(meta, slab, bigs, bfree, tn, w, key, delta, from, ref_2);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsCmdSize")) {
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets__etsExpiredWithP(dl, nowNs))) {
      null;
    } else {
      send(from, AcrEts__EtsReplyInt(ref_2, core.strtSize(meta)));
    }
    return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsCmdKeys")) {
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets__etsExpiredWithP(dl, nowNs))) {
      null;
    } else {
      send(from, AcrEts__EtsReplyKeys(ref_2, core.strtKeys(meta, slab)));
    }
    return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsCmdGetMany")) {
    const keys = __xar_m.keys;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets__etsExpiredWithP(dl, nowNs))) {
      null;
    } else if ((!al_truthy(acr_ets__etsValidKeysP(keys)))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
    } else {
      send(from, AcrEts__EtsReplyMany(ref_2, core.strtReadMany(meta, slab, bigs, keys, null)));
    }
    return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsCmdPutMany")) {
    const entries = __xar_m.entries;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets__etsExpiredWithP(dl, nowNs))) {
      return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else if ((!al_truthy(acr_ets__etsValidEntriesP(entries)))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
      return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else {
      return acr_ets__strTtlPutMany(meta, slab, bigs, bfree, tn, w, entries, from, ref_2);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsCmdTtl")) {
    const key = __xar_m.key;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets__etsExpiredWithP(dl, nowNs))) {
      null;
    } else if ((!stringp(key))) {
      send(from, AcrEts__EtsReplyErr(ref_2, sym("badarg")));
    } else {
      const nms = ((nowNs > 0n) ? nowMs : al_wrap(al_div(sysTimeNs(), 1000000n)));
      send(from, AcrEts__EtsReplyInt(ref_2, acr_ets__strTtlOf(meta, slab, tn, w, key, nms)));
    }
    return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsCmdExpireNow")) {
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets__etsExpiredWithP(dl, nowNs))) {
      null;
    } else {
      send(from, AcrEts__EtsReplyInt(ref_2, evicted));
    }
    return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  }
  return acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
}

/** TTL-mode string shard TCO loop; advances the O(1) wheel whenever live TTLs exist. */
// local
/** @param {bigint[]} meta @param {Uint8Array} slab @param {readonly string[]} bigs @param {Int32Array} bfree @param {Int32Array} tn @param {bigint[]} w @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets__etsShardLoopTtl(meta, slab, bigs, bfree, tn, w) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEts__EtsCmdStop")) {
    return sym("stopped");
  }
  const cmd = __xar_msg;
  if ((wh.wheelLive(w) > 0n)) {
    const nowNs = sysTimeNs();
    const nowMs = al_wrap(al_div(nowNs, 1000000n));
    const w1 = wh.wheelAdvance(w, nowMs); // !unique
    if ((wh.wheelExpCnt(w1) > 0n)) {
      return acr_ets__strTtlDrain(meta, slab, bigs, bfree, tn, w1, cmd, nowNs, nowMs, 0n);
    } else {
      return acr_ets__strTtlDispatch(meta, slab, bigs, bfree, tn, w1, cmd, nowNs, nowMs, 0n);
    }
  } else {
    return acr_ets__strTtlDispatch(meta, slab, bigs, bfree, tn, w, cmd, 0n, 0n, 0n);
  }
}

/** Spawn n string shard actors with initial capacity init-cap, capped initial slab, and HashDoS seed. */
// local
/** @param {bigint} n @param {bigint} i @param {bigint} initCap @param {bigint} initSlab @param {bigint} seed @param {bigint} sseed @param {readonly Pid<AcrEts__EtsShardCmd>[]} sv @param {readonly Pid<AcrEts__EtsShardCmd>[]} acc @caps (!io !actors) @unique sv: (!vec (pid etsshardcmd)) @returns {AcrEts__EtsTable} */
function acr_ets__etsSpawnShards(n, i, initCap, initSlab, seed, sseed, sv, acc) {
  if ((i < 0n)) {
    return acr_ets__makeEtstable(acc, n, sv, seed);
  } else {
    const p = spawn(
      (() => {
        return acr_ets__etsShardLoopFast(core.strtNewMetaSeeded(initCap, initSlab, sseed), core.strtNewSlab(initSlab), new Array(al_idx(0n)).fill(""), new Int32Array(al_idx(0n)).fill(Number(0n)));
      }),
      null
    );
    const sv1 = vecSet(sv, i, p); // !unique
    return acr_ets__etsSpawnShards(n, al_wrap((i - 1n)), initCap, initSlab, seed, sseed, sv1, cons(p, acc));
  }
}

/** Create a new sharded string ETS table with explicit initial per-shard slot capacity (slab capped <= 4 MiB). */
/** @param {bigint} nShards @param {bigint} initShardCap @caps (!io !actors) @returns {AcrEts__EtsTable} */
function acr_ets__etsNewCap(nShards, initShardCap) {
  const n = ((nShards < 1n) ? 1n : nShards);
  const cap = core.etsPow2Cap(initShardCap, 8388608n);
  const rawSlab = al_wrap((cap << 4n));
  const initSlab = ((rawSlab > 4194304n) ? 4194304n : rawSlab);
  const seed = acr_ets__etsFreshSeed();
  const sseed = core.splitmix61Seeded(seed, 712545724962285505n);
  const p0 = spawn(
    (() => {
      return acr_ets__etsShardLoopFast(core.strtNewMetaSeeded(cap, initSlab, sseed), core.strtNewSlab(initSlab), new Array(al_idx(0n)).fill(""), new Int32Array(al_idx(0n)).fill(Number(0n)));
    }),
    null
  );
  const sv0 = new Array(al_idx(n)).fill(p0); // !unique
  return acr_ets__etsSpawnShards(n, al_wrap((n - 2n)), cap, initSlab, seed, sseed, sv0, [p0]);
}

/** Create a new sharded string ETS table with at least 1 actor shard (16 initial slots/shard). */
/** @param {bigint} nShards @caps (!io !actors) @returns {AcrEts__EtsTable} */
function acr_ets__etsNew(nShards) {
  return acr_ets__etsNewCap(nShards, 16n);
}

/** Route a string key to its shard actor pid in O(1) via keyed Lemire fastrange + flat vector lookup. */
// local
/** @param {AcrEts__EtsTable} tbl @param {string} key @returns {Pid<AcrEts__EtsShardCmd>} */
function acr_ets__etsShardFor(tbl, key) {
  return al_vec_ref(acr_ets__etstableShardVec(tbl), core.etsShardIdxStrSeeded(key, acr_ets__etstableNShards(tbl), acr_ets__etstableSeed(tbl)));
}

/** Clamp one liveness-probe receive slice against remaining deadline ms. */
// local
/** @param {bigint} rem @param {bigint} slice @returns {bigint} */
function acr_ets__etsSliceMs(rem, slice) {
  if ((rem <= 0n)) {
    return 0n;
  } else if ((rem < slice)) {
    return rem;
  } else {
    return slice;
  }
}

/** Await EtsReplyOk matching ref from sh, discarding stale replies and fast-failing if sh exits. */
// local
/** @param {Pid<AcrEts__EtsShardCmd>} sh @param {bigint} ref @param {bigint} dl @param {bigint} slice @param {bigint} waitMs @caps (!io !actors) @returns {boolean} */
function acr_ets__etsAwaitOk(sh, ref, dl, slice, waitMs) {
  const __xar_msg = recvTimeout(waitMs); // recv-match
  if (__xar_msg === null) {
    if ((slice <= 0n)) {
      return null;
    } else {
      const rem = acr_ets__etsBatchWait(dl);
      if ((rem <= 0n)) {
        return null;
      } else if (al_truthy(acr_ets____acr_rt_pid_alive(sh))) {
        const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
        return acr_ets__etsAwaitOk(sh, ref, dl, ns, acr_ets__etsSliceMs(rem, ns));
      } else {
        return acr_ets__etsAwaitOk(sh, ref, dl, 0n, 0n);
      }
    }
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyOk")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return true;
      } else {
        return acr_ets__etsAwaitOk(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyVal")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitOk(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyBool")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitOk(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyInt")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitOk(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyKeys")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitOk(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyMany")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitOk(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyErr")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitOk(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    return null;
  }
}

/** Await EtsReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits. */
// local
/** @param {Pid<AcrEts__EtsShardCmd>} sh @param {bigint} ref @param {bigint} dl @param {bigint} slice @param {bigint} waitMs @caps (!io !actors) @returns {(string | null)} */
function acr_ets__etsAwaitVal(sh, ref, dl, slice, waitMs) {
  const __xar_msg = recvTimeout(waitMs); // recv-match
  if (__xar_msg === null) {
    if ((slice <= 0n)) {
      return null;
    } else {
      const rem = acr_ets__etsBatchWait(dl);
      if ((rem <= 0n)) {
        return null;
      } else if (al_truthy(acr_ets____acr_rt_pid_alive(sh))) {
        const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
        return acr_ets__etsAwaitVal(sh, ref, dl, ns, acr_ets__etsSliceMs(rem, ns));
      } else {
        return acr_ets__etsAwaitVal(sh, ref, dl, 0n, 0n);
      }
    }
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyVal")) {
      const r2 = __xar_m.ref;
      const val = __xar_m.val;
      if ((r2 === ref)) {
        return val;
      } else {
        return acr_ets__etsAwaitVal(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyOk")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitVal(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyBool")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitVal(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyInt")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitVal(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyKeys")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitVal(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyMany")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitVal(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyErr")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitVal(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    return null;
  }
}

/** Await EtsReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits. */
// local
/** @param {Pid<AcrEts__EtsShardCmd>} sh @param {bigint} ref @param {bigint} dl @param {bigint} slice @param {bigint} waitMs @caps (!io !actors) @returns {boolean} */
function acr_ets__etsAwaitBool(sh, ref, dl, slice, waitMs) {
  const __xar_msg = recvTimeout(waitMs); // recv-match
  if (__xar_msg === null) {
    if ((slice <= 0n)) {
      return null;
    } else {
      const rem = acr_ets__etsBatchWait(dl);
      if ((rem <= 0n)) {
        return null;
      } else if (al_truthy(acr_ets____acr_rt_pid_alive(sh))) {
        const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
        return acr_ets__etsAwaitBool(sh, ref, dl, ns, acr_ets__etsSliceMs(rem, ns));
      } else {
        return acr_ets__etsAwaitBool(sh, ref, dl, 0n, 0n);
      }
    }
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyBool")) {
      const r2 = __xar_m.ref;
      const flag = __xar_m.flag;
      if ((r2 === ref)) {
        return flag;
      } else {
        return acr_ets__etsAwaitBool(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyOk")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitBool(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyVal")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitBool(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyInt")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitBool(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyKeys")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitBool(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyMany")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitBool(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyErr")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitBool(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    return null;
  }
}

/** Await EtsReplyInt (or EtsReplyErr -> nil) matching ref from sh, fast-failing if sh exits. */
// local
/** @param {Pid<AcrEts__EtsShardCmd>} sh @param {bigint} ref @param {bigint} dl @param {bigint} slice @param {bigint} waitMs @caps (!io !actors) @returns {(bigint | null)} */
function acr_ets__etsAwaitInt(sh, ref, dl, slice, waitMs) {
  const __xar_msg = recvTimeout(waitMs); // recv-match
  if (__xar_msg === null) {
    if ((slice <= 0n)) {
      return null;
    } else {
      const rem = acr_ets__etsBatchWait(dl);
      if ((rem <= 0n)) {
        return null;
      } else if (al_truthy(acr_ets____acr_rt_pid_alive(sh))) {
        const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
        return acr_ets__etsAwaitInt(sh, ref, dl, ns, acr_ets__etsSliceMs(rem, ns));
      } else {
        return acr_ets__etsAwaitInt(sh, ref, dl, 0n, 0n);
      }
    }
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyInt")) {
      const r2 = __xar_m.ref;
      const num = __xar_m.num;
      if ((r2 === ref)) {
        return num;
      } else {
        return acr_ets__etsAwaitInt(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyErr")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitInt(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyOk")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitInt(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyVal")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitInt(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyBool")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitInt(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyKeys")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitInt(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyMany")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets__etsAwaitInt(sh, ref, dl, slice, acr_ets__etsSliceMs(acr_ets__etsBatchWait(dl), slice));
      }
    }
    return null;
  }
}

/** Insert or update a persistent string key-value pair (cancels any prior TTL); returns nil on dead/badarg. */
/** @param {AcrEts__EtsTable} tbl @param {string} key @param {string} val @caps (!io !actors) @returns {boolean} */
function acr_ets__etsPut(tbl, key, val) {
  if ((!(stringp(key) && stringp(val)))) {
    return null;
  } else {
    const sh = acr_ets__etsShardFor(tbl, key);
    if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
      return null;
    } else {
      const me = self();
      const ref_2 = acr_ets__etsFreshRef();
      const dl = acr_ets__etsDeadline();
      send(sh, AcrEts__EtsCmdPut(key, val, me, ref_2, dl));
      return acr_ets__etsAwaitOk(sh, ref_2, dl, 25n, 25n);
    }
  }
}

/** Insert or update a string key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes). */
/** @param {AcrEts__EtsTable} tbl @param {string} key @param {string} val @param {bigint} ttlMs @caps (!io !actors) @returns {boolean} */
function acr_ets__etsPutTtl(tbl, key, val, ttlMs) {
  if ((!(stringp(key) && stringp(val)))) {
    return null;
  } else {
    const sh = acr_ets__etsShardFor(tbl, key);
    if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
      return null;
    } else {
      const me = self();
      const ref_2 = acr_ets__etsFreshRef();
      const dl = acr_ets__etsDeadline();
      send(sh, AcrEts__EtsCmdPutTtl(key, val, ttlMs, me, ref_2, dl));
      return acr_ets__etsAwaitOk(sh, ref_2, dl, 25n, 25n);
    }
  }
}

/** Retrieve the value for key, or nil if absent, expired, malformed, or dead shard (zero-copy for >=1 KiB). */
/** @param {AcrEts__EtsTable} tbl @param {string} key @caps (!io !actors) @returns {(string | null)} */
function acr_ets__etsGet(tbl, key) {
  if ((!stringp(key))) {
    return null;
  } else {
    const sh = acr_ets__etsShardFor(tbl, key);
    if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
      return null;
    } else {
      const me = self();
      const ref_2 = acr_ets__etsFreshRef();
      const dl = acr_ets__etsDeadline();
      send(sh, AcrEts__EtsCmdGet(key, me, ref_2, dl));
      return acr_ets__etsAwaitVal(sh, ref_2, dl, 25n, 25n);
    }
  }
}

/** Check whether a live string key exists in the table. */
/** @param {AcrEts__EtsTable} tbl @param {string} key @caps (!io !actors) @returns {boolean} */
function acr_ets__etsHas(tbl, key) {
  if ((!stringp(key))) {
    return null;
  } else {
    const sh = acr_ets__etsShardFor(tbl, key);
    if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
      return null;
    } else {
      const me = self();
      const ref_2 = acr_ets__etsFreshRef();
      const dl = acr_ets__etsDeadline();
      send(sh, AcrEts__EtsCmdHas(key, me, ref_2, dl));
      return acr_ets__etsAwaitBool(sh, ref_2, dl, 25n, 25n);
    }
  }
}

/** Delete a string key from the table via backward-shift deletion. */
/** @param {AcrEts__EtsTable} tbl @param {string} key @caps (!io !actors) @returns {boolean} */
function acr_ets__etsDel(tbl, key) {
  if ((!stringp(key))) {
    return null;
  } else {
    const sh = acr_ets__etsShardFor(tbl, key);
    if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
      return null;
    } else {
      const me = self();
      const ref_2 = acr_ets__etsFreshRef();
      const dl = acr_ets__etsDeadline();
      send(sh, AcrEts__EtsCmdDel(key, me, ref_2, dl));
      return acr_ets__etsAwaitOk(sh, ref_2, dl, 25n, 25n);
    }
  }
}

/** Query remaining TTL in ms for a string key (>0 expiring, -1 persistent, -2 absent/dead/badarg). */
/** @param {AcrEts__EtsTable} tbl @param {string} key @caps (!io !actors) @returns {bigint} */
function acr_ets__etsTtl(tbl, key) {
  if ((!stringp(key))) {
    return -2n;
  } else {
    const sh = acr_ets__etsShardFor(tbl, key);
    if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
      return -2n;
    } else {
      const me = self();
      const ref_2 = acr_ets__etsFreshRef();
      const dl = acr_ets__etsDeadline();
      const _s = send(sh, AcrEts__EtsCmdTtl(key, me, ref_2, dl));
      const res = acr_ets__etsAwaitInt(sh, ref_2, dl, 25n, 25n);
      if ((res === null)) {
        return -2n;
      } else {
        return res;
      }
    }
  }
}

/** Atomically add delta to a decimal counter key, returning nil on invalid input, overflow or timeout. */
/** @param {AcrEts__EtsTable} tbl @param {string} key @param {bigint} delta @caps (!io !actors) @returns {(bigint | null)} */
function acr_ets__etsUpdateCounter(tbl, key, delta) {
  if ((!stringp(key))) {
    return null;
  } else {
    const sh = acr_ets__etsShardFor(tbl, key);
    if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
      return null;
    } else {
      const me = self();
      const ref_2 = acr_ets__etsFreshRef();
      const dl = acr_ets__etsDeadline();
      send(sh, AcrEts__EtsCmdUpdateCounter(key, delta, me, ref_2, dl));
      return acr_ets__etsAwaitInt(sh, ref_2, dl, 25n, 25n);
    }
  }
}

/** Group validated read keys into a flat affine vector of per-shard lists using the table's HashDoS seed. */
// local
/** @param {readonly string[]} keys @param {bigint} n @param {bigint} seed @param {readonly (readonly string[])[]} groups @unique groups: (!vec (list str)) @returns {readonly (readonly string[])[]} */
function acr_ets__etsGroupKeys(keys, n, seed, groups) {
  if ((keys === null)) {
    return groups;
  } else {
    const key = head(keys);
    const idx = core.etsShardIdxStrSeeded(key, n, seed);
    const cur = al_vec_ref(groups, idx);
    return acr_ets__etsGroupKeys(tail(keys), n, seed, vecSet(groups, idx, cons(key, cur)));
  }
}

/** Group validated write entries into a flat affine vector of per-shard reversed lists. */
// local
/** @param {readonly [string, string][]} entries @param {bigint} n @param {bigint} seed @param {readonly (readonly [string, string][])[]} groups @unique groups: (!vec (list (pair str str))) @returns {readonly (readonly [string, string][])[]} */
function acr_ets__etsGroupEntries(entries, n, seed, groups) {
  if ((entries === null)) {
    return groups;
  } else {
    const entry = head(entries);
    const idx = core.etsShardIdxStrSeeded(head(entry), n, seed);
    const cur = al_vec_ref(groups, idx);
    return acr_ets__etsGroupEntries(tail(entries), n, seed, vecSet(groups, idx, cons(entry, cur)));
  }
}

/** Send one read batch per occupied shard; returns sent count or -1 if any target shard is dead. */
// local
/** @param {readonly Pid<AcrEts__EtsShardCmd>[]} svec @param {readonly (readonly string[])[]} groups @param {bigint} i @param {bigint} n @param {Pid<AcrEts__EtsShardReply>} me @param {bigint} ref @param {bigint} dl @param {bigint} sent @caps !actors @returns {bigint} */
function acr_ets__etsSendReads(svec, groups, i, n, me, ref, dl, sent) {
  if ((i >= n)) {
    return sent;
  } else {
    const ks = al_vec_ref(groups, i);
    if ((ks === null)) {
      return acr_ets__etsSendReads(svec, groups, al_wrap((i + 1n)), n, me, ref, dl, sent);
    } else {
      const sh = al_vec_ref(svec, i);
      if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
        return -1n;
      } else {
        send(sh, AcrEts__EtsCmdGetMany(ks, me, ref, dl));
        return acr_ets__etsSendReads(svec, groups, al_wrap((i + 1n)), n, me, ref, dl, al_wrap((sent + 1n)));
      }
    }
  }
}

/** Send one ordered write batch per occupied shard; returns sent count or -1 if any target shard is dead. */
// local
/** @param {readonly Pid<AcrEts__EtsShardCmd>[]} svec @param {readonly (readonly [string, string][])[]} groups @param {bigint} i @param {bigint} n @param {Pid<AcrEts__EtsShardReply>} me @param {bigint} ref @param {bigint} dl @param {bigint} sent @caps !actors @returns {bigint} */
function acr_ets__etsSendWrites(svec, groups, i, n, me, ref, dl, sent) {
  if ((i >= n)) {
    return sent;
  } else {
    const es = al_vec_ref(groups, i);
    if ((es === null)) {
      return acr_ets__etsSendWrites(svec, groups, al_wrap((i + 1n)), n, me, ref, dl, sent);
    } else {
      const sh = al_vec_ref(svec, i);
      if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
        return -1n;
      } else {
        send(sh, AcrEts__EtsCmdPutMany(reverse(es), me, ref, dl));
        return acr_ets__etsSendWrites(svec, groups, al_wrap((i + 1n)), n, me, ref, dl, al_wrap((sent + 1n)));
      }
    }
  }
}

/** Merge (key . val) pairs into an affine !map in place via FBIP. */
// local
/** @param {ReadonlyMap<string, string>} acc @param {readonly [string, string][]} entries @unique acc: (!map str str), -> (!map str str) @returns {ReadonlyMap<string, string>} */
function acr_ets__etsMergePairs(acc, entries) {
  if ((entries === null)) {
    return acc;
  } else {
    const e = head(entries);
    return acr_ets__etsMergePairs(mapPut(acc, head(e), tail(e)), tail(entries));
  }
}

/** Await n EtsReplyMany batch responses, discarding stale EtsReply* messages inline. */
// local
/** @param {bigint} n @param {bigint} ref @param {bigint} dl @param {ReadonlyMap<string, string>} acc @caps (!io !actors) @unique acc: (!map str str) @returns {(ReadonlyMap<string, string> | null)} */
function acr_ets__etsAwaitReads(n, ref, dl, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    const __xar_msg = recvTimeout(acr_ets__etsBatchWait(dl)); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyMany")) {
        const r2 = __xar_m.ref;
        const entries = __xar_m.entries;
        if ((r2 === ref)) {
          return acr_ets__etsAwaitReads(al_wrap((n - 1n)), ref, dl, acr_ets__etsMergePairs(acc, entries));
        } else {
          return acr_ets__etsAwaitReads(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets__etsAwaitReads(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets__etsAwaitReads(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets__etsAwaitReads(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyInt")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets__etsAwaitReads(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyKeys")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets__etsAwaitReads(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets__etsAwaitReads(n, ref, dl, acc);
        }
      }
      return null;
    }
  }
}

/** Await n EtsReplyOk batch acknowledgements, discarding stale EtsReply* messages inline. */
// local
/** @param {bigint} n @param {bigint} ref @param {bigint} dl @caps (!io !actors) @returns {boolean} */
function acr_ets__etsAwaitWrites(n, ref, dl) {
  if ((n <= 0n)) {
    return true;
  } else {
    const __xar_msg = recvTimeout(acr_ets__etsBatchWait(dl)); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acr_ets__etsAwaitWrites(al_wrap((n - 1n)), ref, dl);
        } else {
          return acr_ets__etsAwaitWrites(n, ref, dl);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets__etsAwaitWrites(n, ref, dl);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets__etsAwaitWrites(n, ref, dl);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyInt")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets__etsAwaitWrites(n, ref, dl);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyKeys")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets__etsAwaitWrites(n, ref, dl);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets__etsAwaitWrites(n, ref, dl);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets__etsAwaitWrites(n, ref, dl);
        }
      }
      return null;
    }
  }
}

/** Read one snapshot per occupied shard in parallel, omitting missing keys; nil on malformed/dead/timeout. */
/** @param {AcrEts__EtsTable} tbl @param {readonly string[]} keys @caps (!io !actors) @returns {(ReadonlyMap<string, string> | null)} */
function acr_ets__etsGetMany(tbl, keys) {
  if ((keys === null)) {
    return new Map();
  } else if ((!al_truthy(acr_ets__etsValidKeysP(keys)))) {
    return null;
  } else {
    const n = acr_ets__etstableNShards(tbl);
    const svec = acr_ets__etstableShardVec(tbl);
    const me = self();
    const ref_2 = acr_ets__etsFreshRef();
    const dl = acr_ets__etsDeadline();
    if ((n === 1n)) {
      const sh = al_vec_ref(svec, 0n);
      if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
        return null;
      } else {
        send(sh, AcrEts__EtsCmdGetMany(keys, me, ref_2, dl));
        return acr_ets__etsAwaitReads(1n, ref_2, dl, new Map());
      }
    } else {
      const groups = acr_ets__etsGroupKeys(keys, n, acr_ets__etstableSeed(tbl), new Array(al_idx(n)).fill(null));
      const sent = acr_ets__etsSendReads(svec, groups, 0n, n, me, ref_2, dl, 0n);
      if ((sent < 0n)) {
        return null;
      } else {
        return acr_ets__etsAwaitReads(sent, ref_2, dl, new Map());
      }
    }
  }
}

/** Write independently across shards in parallel; last duplicate wins. Failure may leave partial writes. */
/** @param {AcrEts__EtsTable} tbl @param {readonly [string, string][]} entries @caps (!io !actors) @returns {boolean} */
function acr_ets__etsPutMany(tbl, entries) {
  if ((entries === null)) {
    return true;
  } else if ((!al_truthy(acr_ets__etsValidEntriesP(entries)))) {
    return null;
  } else {
    const n = acr_ets__etstableNShards(tbl);
    const svec = acr_ets__etstableShardVec(tbl);
    const me = self();
    const ref_2 = acr_ets__etsFreshRef();
    const dl = acr_ets__etsDeadline();
    if ((n === 1n)) {
      const sh = al_vec_ref(svec, 0n);
      if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
        return null;
      } else {
        send(sh, AcrEts__EtsCmdPutMany(entries, me, ref_2, dl));
        return acr_ets__etsAwaitWrites(1n, ref_2, dl);
      }
    } else {
      const groups = acr_ets__etsGroupEntries(entries, n, acr_ets__etstableSeed(tbl), new Array(al_idx(n)).fill(null));
      const sent = acr_ets__etsSendWrites(svec, groups, 0n, n, me, ref_2, dl, 0n);
      if ((sent < 0n)) {
        return null;
      } else {
        return acr_ets__etsAwaitWrites(sent, ref_2, dl);
      }
    }
  }
}

/** Fan out an integer query (kind 0 = size, 1 = expire-now) across all live string shards in parallel. */
// local
/** @param {readonly Pid<AcrEts__EtsShardCmd>[]} svec @param {bigint} i @param {bigint} n @param {bigint} kind @param {Pid<AcrEts__EtsShardReply>} me @param {bigint} ref @param {bigint} dl @param {bigint} sent @caps !actors @returns {bigint} */
function acr_ets__etsFanoutInt(svec, i, n, kind, me, ref, dl, sent) {
  if ((i >= n)) {
    return sent;
  } else {
    const sh = al_vec_ref(svec, i);
    if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
      return acr_ets__etsFanoutInt(svec, al_wrap((i + 1n)), n, kind, me, ref, dl, sent);
    } else {
      send(sh, ((kind === 0n) ? AcrEts__EtsCmdSize(me, ref, dl) : AcrEts__EtsCmdExpireNow(me, ref, dl)));
      return acr_ets__etsFanoutInt(svec, al_wrap((i + 1n)), n, kind, me, ref, dl, al_wrap((sent + 1n)));
    }
  }
}

/** Collect and sum n EtsReplyInt responses, discarding stale EtsReply* messages inline. */
// local
/** @param {bigint} n @param {bigint} ref @param {bigint} dl @param {bigint} acc @caps (!io !actors) @returns {bigint} */
function acr_ets__etsAwaitSum(n, ref, dl, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    const __xar_msg = recvTimeout(acr_ets__etsBatchWait(dl)); // recv-match
    if (__xar_msg === null) {
      return acc;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyInt")) {
        const r2 = __xar_m.ref;
        const val = __xar_m.num;
        if ((r2 === ref)) {
          return acr_ets__etsAwaitSum(al_wrap((n - 1n)), ref, dl, al_wrap((acc + val)));
        } else {
          return acr_ets__etsAwaitSum(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets__etsAwaitSum(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets__etsAwaitSum(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets__etsAwaitSum(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyKeys")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets__etsAwaitSum(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets__etsAwaitSum(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets__etsAwaitSum(n, ref, dl, acc);
        }
      }
      return null;
    }
  }
}

/** Return the total number of live entries across all string shards via 1-RTT parallel fan-out. */
/** @param {AcrEts__EtsTable} tbl @caps (!io !actors) @returns {bigint} */
function acr_ets__etsSize(tbl) {
  const me = self();
  const ref_2 = acr_ets__etsFreshRef();
  const dl = acr_ets__etsDeadline();
  const sent = acr_ets__etsFanoutInt(acr_ets__etstableShardVec(tbl), 0n, acr_ets__etstableNShards(tbl), 0n, me, ref_2, dl, 0n);
  if ((sent <= 0n)) {
    return 0n;
  } else {
    return acr_ets__etsAwaitSum(sent, ref_2, dl, 0n);
  }
}

/** Advance every live string shard's timing wheel to now and return total expired entries evicted. */
/** @param {AcrEts__EtsTable} tbl @caps (!io !actors) @returns {bigint} */
function acr_ets__etsExpireNow(tbl) {
  const me = self();
  const ref_2 = acr_ets__etsFreshRef();
  const dl = acr_ets__etsDeadline();
  const sent = acr_ets__etsFanoutInt(acr_ets__etstableShardVec(tbl), 0n, acr_ets__etstableNShards(tbl), 1n, me, ref_2, dl, 0n);
  if ((sent <= 0n)) {
    return 0n;
  } else {
    return acr_ets__etsAwaitSum(sent, ref_2, dl, 0n);
  }
}

/** Fan out EtsCmdKeys across all live string shards in parallel. */
// local
/** @param {readonly Pid<AcrEts__EtsShardCmd>[]} svec @param {bigint} i @param {bigint} n @param {Pid<AcrEts__EtsShardReply>} me @param {bigint} ref @param {bigint} dl @param {bigint} sent @caps !actors @returns {bigint} */
function acr_ets__etsFanoutKeys(svec, i, n, me, ref, dl, sent) {
  if ((i >= n)) {
    return sent;
  } else {
    const sh = al_vec_ref(svec, i);
    if ((!al_truthy(acr_ets____acr_rt_pid_alive(sh)))) {
      return acr_ets__etsFanoutKeys(svec, al_wrap((i + 1n)), n, me, ref, dl, sent);
    } else {
      send(sh, AcrEts__EtsCmdKeys(me, ref, dl));
      return acr_ets__etsFanoutKeys(svec, al_wrap((i + 1n)), n, me, ref, dl, al_wrap((sent + 1n)));
    }
  }
}

/** Prepend every element of ks onto acc in O(len ks) without intermediate list copies. */
// local
/** @param {readonly string[]} ks @param {readonly string[]} acc @returns {readonly string[]} */
function acr_ets__etsPrependKeys(ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return acr_ets__etsPrependKeys(tail(ks), cons(head(ks), acc));
  }
}

/** Collect n EtsReplyKeys responses in parallel, discarding stale EtsReply* messages inline. */
// local
/** @param {bigint} n @param {bigint} ref @param {bigint} dl @param {readonly string[]} acc @caps (!io !actors) @returns {readonly string[]} */
function acr_ets__etsAwaitKeys(n, ref, dl, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    const __xar_msg = recvTimeout(acr_ets__etsBatchWait(dl)); // recv-match
    if (__xar_msg === null) {
      return acc;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyKeys")) {
        const r2 = __xar_m.ref;
        const ks = __xar_m.ks;
        if ((r2 === ref)) {
          return acr_ets__etsAwaitKeys(al_wrap((n - 1n)), ref, dl, acr_ets__etsPrependKeys(ks, acc));
        } else {
          return acr_ets__etsAwaitKeys(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets__etsAwaitKeys(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets__etsAwaitKeys(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets__etsAwaitKeys(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyInt")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets__etsAwaitKeys(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets__etsAwaitKeys(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEts__EtsReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets__etsAwaitKeys(n, ref, dl, acc);
        }
      }
      return null;
    }
  }
}

/** Collect all live string keys across all shards via 1-RTT parallel fan-out. */
/** @param {AcrEts__EtsTable} tbl @caps (!io !actors) @returns {readonly string[]} */
function acr_ets__etsKeys(tbl) {
  const me = self();
  const ref_2 = acr_ets__etsFreshRef();
  const dl = acr_ets__etsDeadline();
  const sent = acr_ets__etsFanoutKeys(acr_ets__etstableShardVec(tbl), 0n, acr_ets__etstableNShards(tbl), me, ref_2, dl, 0n);
  if ((sent <= 0n)) {
    return null;
  } else {
    return acr_ets__etsAwaitKeys(sent, ref_2, dl, null);
  }
}

/** Send stop signal to each string shard actor. */
// local
/** @param {readonly Pid<AcrEts__EtsShardCmd>[]} svec @param {bigint} i @param {bigint} n @caps !actors @returns {boolean} */
function acr_ets__etsStopVec(svec, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    send(al_vec_ref(svec, i), AcrEts__EtsCmdStop());
    return acr_ets__etsStopVec(svec, al_wrap((i + 1n)), n);
  }
}

/** Delete the entire string ETS table by stopping every shard actor asynchronously. */
/** @param {AcrEts__EtsTable} tbl @caps !actors @returns {boolean} */
function acr_ets__etsDeleteTable(tbl) {
  return acr_ets__etsStopVec(acr_ets__etstableShardVec(tbl), 0n, acr_ets__etstableNShards(tbl));
}

/** Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity. */
/** @param {bigint} nShards @param {bigint} initShardCap @caps (!io !actors) @returns {AcrEts__EtsI64Table} */
function acr_ets__etsI64NewCap(nShards, initShardCap) {
  return i64m.etsI64NewCap(nShards, initShardCap);
}

/** Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard. */
/** @param {bigint} nShards @caps (!io !actors) @returns {AcrEts__EtsI64Table} */
function acr_ets__etsI64New(nShards) {
  return i64m.etsI64New(nShards);
}

/** Insert or update a persistent i64 key-value pair (cancels any prior TTL). */
/** @param {AcrEts__EtsI64Table} tbl @param {bigint} key @param {bigint} val @caps (!io !actors) @returns {boolean} */
function acr_ets__etsI64Put(tbl, key, val) {
  return i64m.etsI64Put(tbl, key, val);
}

/** Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes). */
/** @param {AcrEts__EtsI64Table} tbl @param {bigint} key @param {bigint} val @param {bigint} ttlMs @caps (!io !actors) @returns {boolean} */
function acr_ets__etsI64PutTtl(tbl, key, val, ttlMs) {
  return i64m.etsI64PutTtl(tbl, key, val, ttlMs);
}

/** Retrieve the i64 value for key, or nil if absent, expired, or dead shard. */
/** @param {AcrEts__EtsI64Table} tbl @param {bigint} key @caps (!io !actors) @returns {(bigint | null)} */
function acr_ets__etsI64Get(tbl, key) {
  return i64m.etsI64Get(tbl, key);
}

/** Check whether a live i64 key exists in the packed table. */
/** @param {AcrEts__EtsI64Table} tbl @param {bigint} key @caps (!io !actors) @returns {boolean} */
function acr_ets__etsI64Has(tbl, key) {
  return i64m.etsI64Has(tbl, key);
}

/** Delete an i64 key via backward-shift deletion with hysteresis auto-shrink. */
/** @param {AcrEts__EtsI64Table} tbl @param {bigint} key @caps (!io !actors) @returns {boolean} */
function acr_ets__etsI64Del(tbl, key) {
  return i64m.etsI64Del(tbl, key);
}

/** Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead). */
/** @param {AcrEts__EtsI64Table} tbl @param {bigint} key @caps (!io !actors) @returns {bigint} */
function acr_ets__etsI64Ttl(tbl, key) {
  return i64m.etsI64Ttl(tbl, key);
}

/** Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout. */
/** @param {AcrEts__EtsI64Table} tbl @param {bigint} key @param {bigint} delta @caps (!io !actors) @returns {(bigint | null)} */
function acr_ets__etsI64Incr(tbl, key, delta) {
  return i64m.etsI64Incr(tbl, key, delta);
}

/** Write packed i64-vec (keys, vals) across shards in parallel via O(N) chunked scatter. */
/** @param {AcrEts__EtsI64Table} tbl @param {bigint[]} keys @param {bigint[]} vals @caps (!io !actors) @returns {boolean} */
function acr_ets__etsI64PutMany(tbl, keys, vals) {
  return i64m.etsI64PutMany(tbl, keys, vals);
}

/** Read packed i64-vec keys across shards in parallel via O(N) chunked scatter. */
/** @param {AcrEts__EtsI64Table} tbl @param {bigint[]} keys @caps (!io !actors) @returns {([bigint[], bigint[]] | null)} */
function acr_ets__etsI64GetMany(tbl, keys) {
  return i64m.etsI64GetMany(tbl, keys);
}

/** Return the total number of live entries across all packed i64 shards via 1-RTT fan-out. */
/** @param {AcrEts__EtsI64Table} tbl @caps (!io !actors) @returns {bigint} */
function acr_ets__etsI64Size(tbl) {
  return i64m.etsI64Size(tbl);
}

/** Advance every live i64 shard's timing wheel to now and return total expired entries evicted. */
/** @param {AcrEts__EtsI64Table} tbl @caps (!io !actors) @returns {bigint} */
function acr_ets__etsI64ExpireNow(tbl) {
  return i64m.etsI64ExpireNow(tbl);
}

/** Delete the entire packed i64 ETS table by stopping every shard actor asynchronously. */
/** @param {AcrEts__EtsI64Table} tbl @caps !actors @returns {boolean} */
function acr_ets__etsI64DeleteTable(tbl) {
  return i64m.etsI64DeleteTable(tbl);
}

/** Self-check: stale EtsReply* / EtsI64Reply* messages are discarded inline while unrelated messages stay queued. */
/** @caps (!io !actors) @returns {boolean} */
function acr_ets__etsSelfCheckStale() {
  const meS = self();
  const meT = self();
  const st = acr_ets__etsNew(2n);
  acr_ets__etsPut(st, "k", "real");
  send(meT, sym("keep-str"));
  send(meS, AcrEts__EtsReplyVal(1n, "stale-1"));
  send(meS, AcrEts__EtsReplyOk(2n));
  const g1 = al_equal(acr_ets__etsGet(st, "k"), "real");
  const kept = (() => {
    const __xar_msg = recvTimeout(500n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m === sym("keep-str"))) {
        return true;
      }
      return null;
    }
  })();
  acr_ets__etsDeleteTable(st);
  return (al_truthy(g1) ? (al_truthy(kept) ? i64m.i64SelfCheckStale() : null) : null);
}

