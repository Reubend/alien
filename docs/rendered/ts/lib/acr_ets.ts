// [Alien pure view (ts) | 93 fns, 3 structs | 79 effectful]
// effects: spawn=2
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_fold(fn: any, init: any, m: any): any { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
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

import * as ref from "./acr_ref";

import * as core from "./acr_ets_core";

import * as wh from "./acr_ets_wheel";

import * as i64m from "./acr_ets_i64";

export namespace acr_ets {
  // export: etstable, etsshardcmd, etsshardreply, ets-new, ets-new-cap, ets-put, ets-put-ttl, ets-get, ets-has, ets-del, ets-ttl, ets-expire-now, ets-update-counter, ets-get-many, ets-put-many, ets-size, ets-keys, ets-delete-table, etsi64table, etsi64cmd, etsi64reply, ets-i64-new, ets-i64-new-cap, ets-i64-put, ets-i64-put-ttl, ets-i64-get, ets-i64-has, ets-i64-del, ets-i64-ttl, ets-i64-incr, ets-i64-put-many, ets-i64-get-many, ets-i64-size, ets-i64-expire-now, ets-i64-delete-table, ets-self-check-stale

  /** Re-exported packed i64->i64 ETS table types. */
  export type EtsI64Table = i64m.Etsi64table;

  export type EtsI64Cmd = i64m.Etsi64cmd;

  export type EtsI64Reply = i64m.Etsi64reply;

  /** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
  // local
  /** @caps !actors */
  function __acr_rt_pid_alive<M>(p: Pid<M>): boolean {
    const _s = self();
    if (al_eq(p, _s)) {
      return true;
    } else {
      return pidp(p);
    }
  }

  /** Allocate a process-wide unique correlation reference (falling back to clock only on stock runtime). */
  // local
  /** @caps (!io !actors) */
  function etsFreshRef(): bigint {
    const r = ref.acrMakeRef();
    if ((r === null)) {
      return sysTimeNs();
    } else {
      return r;
    }
  }

  /** Build a 32-key HAMT map whose traversal order exposes the runtime's getrandom HashDoS seed. */
  // local
  /** @unique m: (!map i64 i64) */
  function etsSeedMap(i: bigint, m: ReadonlyMap<bigint, bigint>): ReadonlyMap<bigint, bigint> {
    if ((i >= 32n)) {
      return m;
    } else {
      return etsSeedMap(al_wrap((i + 1n)), mapPut(m, i, i));
    }
  }

  /** Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors. */
  // local
  /** @caps (!io !actors) */
  function etsFreshSeed(): bigint {
    const perm = al_map_fold(((acc: bigint, k: bigint, _v: bigint): bigint => {
      return (al_wrap((al_wrap((acc * 1105712113983612345n)) + al_wrap((k + 31n)))) & 1152921504606846975n);
    }), 17n, etsSeedMap(0n, new Map()));
    const d = sha256((bytesU64(perm) + bytesU64(sysTimeNs()) + bytesU64(etsFreshRef())));
    const s = ((bytesU56At(d, 0n) | al_wrap(((al_at(d, 7n) & 15n) << 56n))) & 1152921504606846975n);
    if ((s === 0n)) {
      return 712545724962285505n;
    } else {
      return s;
    }
  }

  /** Reply messages sent from a string ETS shard actor back to the calling actor. */
  export type EtsShardReply = { tag: "EtsReplyOk"; ref: bigint } | { tag: "EtsReplyVal"; ref: bigint; val: string | null } | { tag: "EtsReplyBool"; ref: bigint; flag: boolean } | { tag: "EtsReplyInt"; ref: bigint; num: bigint } | { tag: "EtsReplyKeys"; ref: bigint; ks: readonly string[] } | { tag: "EtsReplyMany"; ref: bigint; entries: readonly [string, string][] } | { tag: "EtsReplyErr"; ref: bigint; reason: string };
  export function EtsReplyOk(ref: bigint): EtsShardReply { return { tag: "EtsReplyOk", ref }; }
  export function EtsReplyVal(ref: bigint, val: string | null): EtsShardReply { return { tag: "EtsReplyVal", ref, val }; }
  export function EtsReplyBool(ref: bigint, flag: boolean): EtsShardReply { return { tag: "EtsReplyBool", ref, flag }; }
  export function EtsReplyInt(ref: bigint, num: bigint): EtsShardReply { return { tag: "EtsReplyInt", ref, num }; }
  export function EtsReplyKeys(ref: bigint, ks: readonly string[]): EtsShardReply { return { tag: "EtsReplyKeys", ref, ks }; }
  export function EtsReplyMany(ref: bigint, entries: readonly [string, string][]): EtsShardReply { return { tag: "EtsReplyMany", ref, entries }; }
  export function EtsReplyErr(ref: bigint, reason: string): EtsShardReply { return { tag: "EtsReplyErr", ref, reason }; }

  /** Command messages accepted by each string ETS shard actor. */
  export type EtsShardCmd = { tag: "EtsCmdPut"; key: string; val: string; replyTo: Pid<EtsShardReply>; ref: bigint; deadline: bigint } | { tag: "EtsCmdPutTtl"; key: string; val: string; ttlMs: bigint; replyTo: Pid<EtsShardReply>; ref: bigint; deadline: bigint } | { tag: "EtsCmdGet"; key: string; replyTo: Pid<EtsShardReply>; ref: bigint; deadline: bigint } | { tag: "EtsCmdHas"; key: string; replyTo: Pid<EtsShardReply>; ref: bigint; deadline: bigint } | { tag: "EtsCmdDel"; key: string; replyTo: Pid<EtsShardReply>; ref: bigint; deadline: bigint } | { tag: "EtsCmdTtl"; key: string; replyTo: Pid<EtsShardReply>; ref: bigint; deadline: bigint } | { tag: "EtsCmdExpireNow"; replyTo: Pid<EtsShardReply>; ref: bigint; deadline: bigint } | { tag: "EtsCmdUpdateCounter"; key: string; delta: bigint; replyTo: Pid<EtsShardReply>; ref: bigint; deadline: bigint } | { tag: "EtsCmdGetMany"; keys: readonly string[]; replyTo: Pid<EtsShardReply>; ref: bigint; deadline: bigint } | { tag: "EtsCmdPutMany"; entries: readonly [string, string][]; replyTo: Pid<EtsShardReply>; ref: bigint; deadline: bigint } | { tag: "EtsCmdSize"; replyTo: Pid<EtsShardReply>; ref: bigint; deadline: bigint } | { tag: "EtsCmdKeys"; replyTo: Pid<EtsShardReply>; ref: bigint; deadline: bigint } | { tag: "EtsCmdStop" };
  export function EtsCmdPut(key: string, val: string, replyTo: Pid<EtsShardReply>, ref: bigint, deadline: bigint): EtsShardCmd { return { tag: "EtsCmdPut", key, val, replyTo, ref, deadline }; }
  export function EtsCmdPutTtl(key: string, val: string, ttlMs: bigint, replyTo: Pid<EtsShardReply>, ref: bigint, deadline: bigint): EtsShardCmd { return { tag: "EtsCmdPutTtl", key, val, ttlMs, replyTo, ref, deadline }; }
  export function EtsCmdGet(key: string, replyTo: Pid<EtsShardReply>, ref: bigint, deadline: bigint): EtsShardCmd { return { tag: "EtsCmdGet", key, replyTo, ref, deadline }; }
  export function EtsCmdHas(key: string, replyTo: Pid<EtsShardReply>, ref: bigint, deadline: bigint): EtsShardCmd { return { tag: "EtsCmdHas", key, replyTo, ref, deadline }; }
  export function EtsCmdDel(key: string, replyTo: Pid<EtsShardReply>, ref: bigint, deadline: bigint): EtsShardCmd { return { tag: "EtsCmdDel", key, replyTo, ref, deadline }; }
  export function EtsCmdTtl(key: string, replyTo: Pid<EtsShardReply>, ref: bigint, deadline: bigint): EtsShardCmd { return { tag: "EtsCmdTtl", key, replyTo, ref, deadline }; }
  export function EtsCmdExpireNow(replyTo: Pid<EtsShardReply>, ref: bigint, deadline: bigint): EtsShardCmd { return { tag: "EtsCmdExpireNow", replyTo, ref, deadline }; }
  export function EtsCmdUpdateCounter(key: string, delta: bigint, replyTo: Pid<EtsShardReply>, ref: bigint, deadline: bigint): EtsShardCmd { return { tag: "EtsCmdUpdateCounter", key, delta, replyTo, ref, deadline }; }
  export function EtsCmdGetMany(keys: readonly string[], replyTo: Pid<EtsShardReply>, ref: bigint, deadline: bigint): EtsShardCmd { return { tag: "EtsCmdGetMany", keys, replyTo, ref, deadline }; }
  export function EtsCmdPutMany(entries: readonly [string, string][], replyTo: Pid<EtsShardReply>, ref: bigint, deadline: bigint): EtsShardCmd { return { tag: "EtsCmdPutMany", entries, replyTo, ref, deadline }; }
  export function EtsCmdSize(replyTo: Pid<EtsShardReply>, ref: bigint, deadline: bigint): EtsShardCmd { return { tag: "EtsCmdSize", replyTo, ref, deadline }; }
  export function EtsCmdKeys(replyTo: Pid<EtsShardReply>, ref: bigint, deadline: bigint): EtsShardCmd { return { tag: "EtsCmdKeys", replyTo, ref, deadline }; }
  export function EtsCmdStop(): EtsShardCmd { return { tag: "EtsCmdStop" }; }

  /** Sharded string ETS table handle keeping shards/n-shards compatible while adding O(1) vec + HashDoS seed. */
  export interface EtsTable {
    readonly shards: readonly Pid<EtsShardCmd>[];
    readonly nShards: bigint;
    readonly shardVec: readonly Pid<EtsShardCmd>[];
    readonly seed: bigint;
  }

  /** Milliseconds a request may wait in a shard queue before it is dropped unapplied. */
  // local
  function etsTimeoutMs(): bigint {
    return 10000n;
  }

  /** Absolute deadline for a new request in nanoseconds. */
  // local
  /** @caps !io */
  function etsDeadline(): bigint {
    return al_wrap((sysTimeNs() + al_wrap((etsTimeoutMs() * 1000000n))));
  }

  /** Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry. */
  // local
  function etsWaitMs(): bigint {
    return al_wrap((etsTimeoutMs() + 2000n));
  }

  /** Remaining wait in milliseconds against deadline plus the 2 s reply grace period. */
  // local
  /** @caps !io */
  function etsBatchWait(deadline: bigint): bigint {
    const left = al_wrap((al_wrap((deadline + 2000000000n)) - sysTimeNs()));
    if ((left <= 0n)) {
      return 0n;
    } else {
      return al_wrap((al_wrap(al_div(left, 1000000n)) + 1n));
    }
  }

  /** True when a request deadline has passed (no cached clock). */
  // local
  /** @caps !io */
  function etsExpiredP(deadline: bigint): boolean {
    return (al_bool((deadline > 0n)) && al_bool((sysTimeNs() > deadline)));
  }

  /** Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement. */
  // local
  /** @caps !io */
  function etsExpiredWithP(deadline: bigint, nowNs: bigint): boolean {
    if ((deadline <= 0n)) {
      return null;
    } else {
      const tNs = ((nowNs > 0n) ? nowNs : sysTimeNs());
      return al_bool((tNs > deadline));
    }
  }

  /** Overflow-safe absolute expiration tick (now-ms + ttl-ms, clamped to ets-fx-max). */
  // local
  function etsCalcExp(nowMs: bigint, ttlMs: bigint): bigint {
    const mx = core.etsFxMax();
    if ((ttlMs > al_wrap((mx - nowMs)))) {
      return mx;
    } else {
      return al_wrap((nowMs + ttlMs));
    }
  }

  /** Compute the shard-seeded 31-bit non-zero hash tag for key. */
  // local
  function strHash(meta: readonly bigint[], key: string): bigint {
    return core.hashStr31(core.hashStr60Seeded(key, core.strtSeed(meta)));
  }

  /** Validate at runtime that xs is a proper list of strings (guards decoded parse-lisp input). */
  // local
  function etsValidKeysP(xs: readonly string[]): boolean {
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
        return etsValidKeysP(tl);
      } else {
        return null;
      }
    }
  }

  /** Validate at runtime that xs is a proper list of (str . str) pairs (guards decoded parse-lisp input). */
  // local
  function etsValidEntriesP(xs: readonly [string, string][]): boolean {
    if ((xs === null)) {
      return true;
    } else if ((!pairp(xs))) {
      return null;
    } else {
      const e = head(xs);
      if ((!(pairp(e) && stringp(e[0]) && stringp(e[1])))) {
        return null;
      } else {
        const tl = tail(xs);
        if ((tl === null)) {
          return true;
        } else if (pairp(tl)) {
          return etsValidEntriesP(tl);
        } else {
          return null;
        }
      }
    }
  }

  /** Shrink meta and/or slab in fast mode after deletion if occupancy fell below hysteresis thresholds. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec */
  function strFastShrinkCore(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array): string {
    const m1: bigint[] = (
      al_truthy(core.strtShouldShrinkMetaP(meta))
        ? core.strtMetaResizeCopy(meta, core.strtShrinkMetaTarget(meta))
        : meta
    ); // !unique
    if (al_truthy(core.strtShouldShrinkSlabP(m1, slab))) {
      const ns: Uint8Array = core.strtShrinkSlab(m1, slab); // !unique
      const m2: bigint[] = core.strtCompactMeta(m1, slab); // !unique
      return etsShardLoopFast(m2, ns, bigs, bfree);
    } else {
      return etsShardLoopFast(m1, slab, bigs, bfree);
    }
  }

  /** Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in fast mode. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec */
  function strFastMaybeShrink(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array): string {
    if (al_truthy(core.strtShouldResetBigsP(meta, bigs))) {
      return strFastShrinkCore(core.strtMetaResetBigs(meta), slab, new Array(al_idx(0n)).fill(""), new Int32Array(al_idx(0n)).fill(Number(0n)));
    } else {
      return strFastShrinkCore(meta, slab, bigs, bfree);
    }
  }

  /** Append inline (<1 KiB) string entry into slab (compact at 1.25x or grow at 1.5x if full), then loop. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec */
  function strFastWriteInline(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, s: bigint, key: string, val: string, h31: bigint, oldBytes: bigint, isNew: boolean): string {
    const kl = al_len(key);
    const vl = al_len(val);
    const need = core.strtEntryNeed(kl, vl);
    if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
      const u = core.strtUsed(meta);
      const s1: Uint8Array = core.strtWriteSlabEntry(slab, u, key, val); // !unique
      const m1: bigint[] = core.strtMetaWriteSlot(meta, s, h31, kl, vl, u, need, oldBytes, isNew); // !unique
      return strFastMaybeShrink(m1, s1, bigs, bfree);
    } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
      const ns0: Uint8Array = core.strtCompactSlab(meta, slab, need); // !unique
      const m0: bigint[] = core.strtCompactMeta(meta, slab); // !unique
      const u = core.strtUsed(m0);
      const s1: Uint8Array = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
      const m1: bigint[] = core.strtMetaWriteSlot(m0, s, h31, kl, vl, u, need, oldBytes, isNew); // !unique
      return strFastMaybeShrink(m1, s1, bigs, bfree);
    } else {
      const u = core.strtUsed(meta);
      const ns0: Uint8Array = core.strtGrowSlab(slab, u, need); // !unique
      const s1: Uint8Array = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
      const m1: bigint[] = core.strtMetaWriteSlot(meta, s, h31, kl, vl, u, need, oldBytes, isNew); // !unique
      return strFastMaybeShrink(m1, s1, bigs, bfree);
    }
  }

  /** Append side-arena (>=1 KiB) entry [key][u32 vid] into slab after vid was placed in bigs, then loop. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec */
  function strFastWriteSideSlab(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, s: bigint, key: string, vid: bigint, h31: bigint, oldBytes: bigint, isNew: boolean): string {
    const kl = al_len(key);
    const need = core.strtEntryNeed(kl, core.strtSideThresh());
    if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
      const u = core.strtUsed(meta);
      const s1: Uint8Array = core.strtWriteSlabSideEntry(slab, u, key, vid); // !unique
      const m1: bigint[] = core.strtMetaWriteSideSlot(meta, s, h31, kl, u, need, oldBytes, isNew); // !unique
      return etsShardLoopFast(m1, s1, bigs, bfree);
    } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
      const ns0: Uint8Array = core.strtCompactSlab(meta, slab, need); // !unique
      const m0: bigint[] = core.strtCompactMeta(meta, slab); // !unique
      const u = core.strtUsed(m0);
      const s1: Uint8Array = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
      const m1: bigint[] = core.strtMetaWriteSideSlot(m0, s, h31, kl, u, need, oldBytes, isNew); // !unique
      return etsShardLoopFast(m1, s1, bigs, bfree);
    } else {
      const u = core.strtUsed(meta);
      const ns0: Uint8Array = core.strtGrowSlab(slab, u, need); // !unique
      const s1: Uint8Array = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
      const m1: bigint[] = core.strtMetaWriteSideSlot(meta, s, h31, kl, u, need, oldBytes, isNew); // !unique
      return etsShardLoopFast(m1, s1, bigs, bfree);
    }
  }

  /** Allocate a side-arena slot in bigs (reusing bfree or growing 1.5x) and write [key][u32 vid] in slab. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec */
  function strFastWriteSide(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, s: bigint, key: string, val: string, h31: bigint, oldBytes: bigint, isNew: boolean): string {
    const bfl = core.strtBfreeLen(meta);
    if ((bfl > 0n)) {
      const vid = al_vec_ref(bfree, al_wrap((bfl - 1n)));
      const b1: readonly string[] = vecSet(bigs, vid, val); // !unique
      const m0: bigint[] = core.strtMetaAllocBig(meta, true); // !unique
      return strFastWriteSideSlab(m0, slab, b1, bfree, s, key, vid, h31, oldBytes, isNew);
    } else {
      const vid = core.strtBigLen(meta);
      const bcap = al_len(bigs);
      if ((vid < bcap)) {
        const b1: readonly string[] = vecSet(bigs, vid, val); // !unique
        const m0: bigint[] = core.strtMetaAllocBig(meta, null); // !unique
        return strFastWriteSideSlab(m0, slab, b1, bfree, s, key, vid, h31, oldBytes, isNew);
      } else {
        const nb: readonly string[] = core.strtGrowBigs(bigs); // !unique
        const ncap = al_len(nb);
        const nbf: Int32Array = core.strtGrowBfree(bfree, 0n, ncap); // !unique
        const b1: readonly string[] = vecSet(nb, vid, val); // !unique
        const m0: bigint[] = core.strtMetaAllocBig(meta, null); // !unique
        return strFastWriteSideSlab(m0, slab, b1, nbf, s, key, vid, h31, oldBytes, isNew);
      }
    }
  }

  /** Execute non-TTL string put: zero-copy side arena for >=1 KiB, compact slab for <1 KiB, atomic cap check. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec */
  function strFastPut(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, key: string, val: string, from: Pid<EtsShardReply>, ref: bigint): string {
    const h31 = strHash(meta, key);
    const r = core.strtFindSlot(meta, slab, key, h31);
    const kl = al_len(key);
    const vl = al_len(val);
    const isBig = al_bool((vl >= core.strtSideThresh()));
    const oldVid = ((r >= 0n) ? core.strtSlotSideVid(meta, slab, r) : -1n);
    if (((oldVid >= 0n) && al_truthy(isBig))) {
      send(from, EtsReplyOk(ref));
      return etsShardLoopFast(meta, slab, vecSet(bigs, oldVid, val), bfree);
    } else if (((r >= 0n) && al_truthy(core.strtSlotInplaceOkP(meta, r, vl)))) {
      send(from, EtsReplyOk(ref));
      const s1: Uint8Array = core.strtWriteSlabValInplace(meta, slab, r, val); // !unique
      const m1: bigint[] = core.strtMetaUpdateInplace(meta, r, h31, vl); // !unique
      return etsShardLoopFast(m1, s1, bigs, bfree);
    } else if ((((r < 0n) && al_truthy(core.strtNeedsGrowP(meta)) && (!al_truthy(core.strtCanGrowMetaP(meta)))) ||
      (al_truthy(isBig) && (!al_truthy(core.strtCanAllocBigP(meta)))) ||
      (!(al_truthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl))))))) {
      send(from, EtsReplyErr(ref, sym("capacity")));
      return etsShardLoopFast(meta, slab, bigs, bfree);
    } else if ((oldVid >= 0n)) {
      send(from, EtsReplyOk(ref));
      const ob = core.strtSlotEntryBytes(meta, slab, r);
      const bfl = core.strtBfreeLen(meta);
      const b1: readonly string[] = vecSet(bigs, oldVid, ""); // !unique
      const bf1: Int32Array = i32VecSet(bfree, bfl, oldVid); // !unique
      const m0: bigint[] = core.strtMetaFreeBig(meta); // !unique
      return strFastWriteInline(m0, slab, b1, bf1, r, key, val, h31, ob, null);
    } else if ((r >= 0n)) {
      send(from, EtsReplyOk(ref));
      const ob = core.strtSlotEntryBytes(meta, slab, r);
      if (al_truthy(isBig)) {
        return strFastWriteSide(meta, slab, bigs, bfree, r, key, val, h31, ob, null);
      } else {
        return strFastWriteInline(meta, slab, bigs, bfree, r, key, val, h31, ob, null);
      }
    } else if (al_truthy(core.strtNeedsGrowP(meta))) {
      send(from, EtsReplyOk(ref));
      const m1: bigint[] = core.strtMetaGrowCopy(meta); // !unique
      const s2 = al_wrap((-1n - core.strtFindSlot(m1, slab, key, h31)));
      if (al_truthy(isBig)) {
        return strFastWriteSide(m1, slab, bigs, bfree, s2, key, val, h31, 0n, true);
      } else {
        return strFastWriteInline(m1, slab, bigs, bfree, s2, key, val, h31, 0n, true);
      }
    } else {
      send(from, EtsReplyOk(ref));
      const s2 = al_wrap((-1n - r));
      if (al_truthy(isBig)) {
        return strFastWriteSide(meta, slab, bigs, bfree, s2, key, val, h31, 0n, true);
      } else {
        return strFastWriteInline(meta, slab, bigs, bfree, s2, key, val, h31, 0n, true);
      }
    }
  }

  /** Execute non-TTL string counter update atomically with capacity pre-check and loop. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec */
  function strFastCounter(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, key: string, delta: bigint, from: Pid<EtsShardReply>, ref: bigint): string {
    const h31 = strHash(meta, key);
    const r = core.strtFindSlot(meta, slab, key, h31);
    const curText = ((r >= 0n) ? core.strtSlotValAt(meta, slab, bigs, r) : null);
    const res = core.etsCounterAdd(curText, delta);
    if (symbolp(res)) {
      send(from, EtsReplyErr(ref, res));
      return etsShardLoopFast(meta, slab, bigs, bfree);
    } else {
      const nv: bigint = res;
      const ns = al_str(nv);
      const kl = al_len(key);
      const vl = al_len(ns);
      const oldVid = ((r >= 0n) ? core.strtSlotSideVid(meta, slab, r) : -1n);
      if (((r >= 0n) && al_truthy(core.strtSlotInplaceOkP(meta, r, vl)))) {
        send(from, EtsReplyInt(ref, nv));
        const s1: Uint8Array = core.strtWriteSlabValInplace(meta, slab, r, ns); // !unique
        const m1: bigint[] = core.strtMetaUpdateInplace(meta, r, h31, vl); // !unique
        return etsShardLoopFast(m1, s1, bigs, bfree);
      } else if ((((r < 0n) && al_truthy(core.strtNeedsGrowP(meta)) && (!al_truthy(core.strtCanGrowMetaP(meta)))) ||
        (!(al_truthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl))))))) {
        send(from, EtsReplyErr(ref, sym("capacity")));
        return etsShardLoopFast(meta, slab, bigs, bfree);
      } else if ((oldVid >= 0n)) {
        send(from, EtsReplyInt(ref, nv));
        const ob = core.strtSlotEntryBytes(meta, slab, r);
        const bfl = core.strtBfreeLen(meta);
        const b1: readonly string[] = vecSet(bigs, oldVid, ""); // !unique
        const bf1: Int32Array = i32VecSet(bfree, bfl, oldVid); // !unique
        const m0: bigint[] = core.strtMetaFreeBig(meta); // !unique
        return strFastWriteInline(m0, slab, b1, bf1, r, key, ns, h31, ob, null);
      } else if ((r >= 0n)) {
        send(from, EtsReplyInt(ref, nv));
        const ob = core.strtSlotEntryBytes(meta, slab, r);
        return strFastWriteInline(meta, slab, bigs, bfree, r, key, ns, h31, ob, null);
      } else if (al_truthy(core.strtNeedsGrowP(meta))) {
        send(from, EtsReplyInt(ref, nv));
        const m1: bigint[] = core.strtMetaGrowCopy(meta); // !unique
        const s2 = al_wrap((-1n - core.strtFindSlot(m1, slab, key, h31)));
        return strFastWriteInline(m1, slab, bigs, bfree, s2, key, ns, h31, 0n, true);
      } else {
        send(from, EtsReplyInt(ref, nv));
        return strFastWriteInline(meta, slab, bigs, bfree, al_wrap((-1n - r)), key, ns, h31, 0n, true);
      }
    }
  }

  /** Delete string key in fast mode, releasing any side large value and auto-shrinking sparse arenas. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec */
  function strFastDel(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, key: string, from: Pid<EtsShardReply>, ref: bigint): string {
    const hole = core.strtFindSlot(meta, slab, key, strHash(meta, key));
    send(from, EtsReplyOk(ref));
    if ((hole < 0n)) {
      return etsShardLoopFast(meta, slab, bigs, bfree);
    } else {
      const vid = core.strtSlotSideVid(meta, slab, hole);
      if ((vid >= 0n)) {
        const bfl = core.strtBfreeLen(meta);
        const b1: readonly string[] = vecSet(bigs, vid, ""); // !unique
        const bf1: Int32Array = i32VecSet(bfree, bfl, vid); // !unique
        const m0: bigint[] = core.strtMetaFreeBig(meta); // !unique
        const m1: bigint[] = core.strtDelSlot(m0, slab, hole); // !unique
        return strFastMaybeShrink(m1, slab, b1, bf1);
      } else {
        return strFastMaybeShrink(core.strtDelSlot(meta, slab, hole), slab, bigs, bfree);
      }
    }
  }

  /** Write one side-val batch item in fast mode into slab and continue batch. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec */
  function strFastPmSideSlab(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, slot: bigint, key: string, vid: bigint, h31: bigint, ob: bigint, isNew: boolean, rest: readonly [string, string][], from: Pid<EtsShardReply>, ref: bigint): string {
    const kl = al_len(key);
    const need = core.strtEntryNeed(kl, core.strtSideThresh());
    if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
      const u = core.strtUsed(meta);
      const s1: Uint8Array = core.strtWriteSlabSideEntry(slab, u, key, vid); // !unique
      const m1: bigint[] = core.strtMetaWriteSideSlot(meta, slot, h31, kl, u, need, ob, isNew); // !unique
      return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
    } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
      const ns0: Uint8Array = core.strtCompactSlab(meta, slab, need); // !unique
      const m0: bigint[] = core.strtCompactMeta(meta, slab); // !unique
      const u = core.strtUsed(m0);
      const s1: Uint8Array = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
      const m1: bigint[] = core.strtMetaWriteSideSlot(m0, slot, h31, kl, u, need, ob, isNew); // !unique
      return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
    } else {
      const u = core.strtUsed(meta);
      const ns0: Uint8Array = core.strtGrowSlab(slab, u, need); // !unique
      const s1: Uint8Array = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
      const m1: bigint[] = core.strtMetaWriteSideSlot(meta, slot, h31, kl, u, need, ob, isNew); // !unique
      return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
    }
  }

  /** Write one inline batch item in fast mode into slab and continue batch. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec */
  function strFastPmInline(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, slot: bigint, key: string, val: string, h31: bigint, ob: bigint, isNew: boolean, rest: readonly [string, string][], from: Pid<EtsShardReply>, ref: bigint): string {
    const kl = al_len(key);
    const vl = al_len(val);
    const need = core.strtEntryNeed(kl, vl);
    if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
      const u = core.strtUsed(meta);
      const s1: Uint8Array = core.strtWriteSlabEntry(slab, u, key, val); // !unique
      const m1: bigint[] = core.strtMetaWriteSlot(meta, slot, h31, kl, vl, u, need, ob, isNew); // !unique
      return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
    } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
      const ns0: Uint8Array = core.strtCompactSlab(meta, slab, need); // !unique
      const m0: bigint[] = core.strtCompactMeta(meta, slab); // !unique
      const u = core.strtUsed(m0);
      const s1: Uint8Array = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
      const m1: bigint[] = core.strtMetaWriteSlot(m0, slot, h31, kl, vl, u, need, ob, isNew); // !unique
      return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
    } else {
      const u = core.strtUsed(meta);
      const ns0: Uint8Array = core.strtGrowSlab(slab, u, need); // !unique
      const s1: Uint8Array = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
      const m1: bigint[] = core.strtMetaWriteSlot(meta, slot, h31, kl, vl, u, need, ob, isNew); // !unique
      return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
    }
  }

  /** Apply one validated ordered batch of string writes in non-TTL fast mode, then reply Ok. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec */
  function strFastPutMany(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, entries: readonly [string, string][], from: Pid<EtsShardReply>, ref: bigint): string {
    if ((entries === null)) {
      send(from, EtsReplyOk(ref));
      return strFastMaybeShrink(meta, slab, bigs, bfree);
    } else {
      const entry = head(entries);
      const rest = tail(entries);
      const key = entry[0];
      const val = entry[1];
      const kl = al_len(key);
      const vl = al_len(val);
      const isBig = al_bool((vl >= core.strtSideThresh()));
      const h31 = strHash(meta, key);
      const r = core.strtFindSlot(meta, slab, key, h31);
      const oldVid = ((r >= 0n) ? core.strtSlotSideVid(meta, slab, r) : -1n);
      if (((oldVid >= 0n) && al_truthy(isBig))) {
        return strFastPutMany(meta, slab, vecSet(bigs, oldVid, val), bfree, rest, from, ref);
      } else if (((r >= 0n) && al_truthy(core.strtSlotInplaceOkP(meta, r, vl)))) {
        const s1: Uint8Array = core.strtWriteSlabValInplace(meta, slab, r, val); // !unique
        const m1: bigint[] = core.strtMetaUpdateInplace(meta, r, h31, vl); // !unique
        return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref);
      } else if (((r < 0n) && al_truthy(core.strtNeedsGrowP(meta)))) {
        if ((!al_truthy(core.strtCanGrowMetaP(meta)))) {
          send(from, EtsReplyErr(ref, sym("capacity")));
          return etsShardLoopFast(meta, slab, bigs, bfree);
        } else {
          return strFastPutMany(core.strtMetaGrowCopy(meta), slab, bigs, bfree, entries, from, ref);
        }
      } else if (((al_truthy(isBig) && (!al_truthy(core.strtCanAllocBigP(meta)))) ||
        (!(al_truthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl))))))) {
        send(from, EtsReplyErr(ref, sym("capacity")));
        return etsShardLoopFast(meta, slab, bigs, bfree);
      } else if ((oldVid >= 0n)) {
        const ob = core.strtSlotEntryBytes(meta, slab, r);
        const bfl = core.strtBfreeLen(meta);
        const b1: readonly string[] = vecSet(bigs, oldVid, ""); // !unique
        const bf1: Int32Array = i32VecSet(bfree, bfl, oldVid); // !unique
        const m0: bigint[] = core.strtMetaFreeBig(meta); // !unique
        return strFastPmInline(m0, slab, b1, bf1, r, key, val, h31, ob, null, rest, from, ref);
      } else if (al_truthy(isBig)) {
        const isNew = al_bool((r < 0n));
        const slot = (al_truthy(isNew) ? al_wrap((-1n - r)) : r);
        const ob = (al_truthy(isNew) ? 0n : core.strtSlotEntryBytes(meta, slab, slot));
        const bfl = core.strtBfreeLen(meta);
        if ((bfl > 0n)) {
          const vid = al_vec_ref(bfree, al_wrap((bfl - 1n)));
          const b1: readonly string[] = vecSet(bigs, vid, val); // !unique
          const m0: bigint[] = core.strtMetaAllocBig(meta, true); // !unique
          return strFastPmSideSlab(m0, slab, b1, bfree, slot, key, vid, h31, ob, isNew, rest, from, ref);
        } else {
          const vid = core.strtBigLen(meta);
          const bcap = al_len(bigs);
          if ((vid < bcap)) {
            const b1: readonly string[] = vecSet(bigs, vid, val); // !unique
            const m0: bigint[] = core.strtMetaAllocBig(meta, null); // !unique
            return strFastPmSideSlab(m0, slab, b1, bfree, slot, key, vid, h31, ob, isNew, rest, from, ref);
          } else {
            const nb: readonly string[] = core.strtGrowBigs(bigs); // !unique
            const ncap = al_len(nb);
            const nbf: Int32Array = core.strtGrowBfree(bfree, 0n, ncap); // !unique
            const b1: readonly string[] = vecSet(nb, vid, val); // !unique
            const m0: bigint[] = core.strtMetaAllocBig(meta, null); // !unique
            return strFastPmSideSlab(m0, slab, b1, nbf, slot, key, vid, h31, ob, isNew, rest, from, ref);
          }
        }
      } else {
        const isNew = al_bool((r < 0n));
        const slot = (al_truthy(isNew) ? al_wrap((-1n - r)) : r);
        const ob = (al_truthy(isNew) ? 0n : core.strtSlotEntryBytes(meta, slab, slot));
        return strFastPmInline(meta, slab, bigs, bfree, slot, key, val, h31, ob, isNew, rest, from, ref);
      }
    }
  }

  /** Zero-TTL-overhead string shard TCO loop; promotes seamlessly to TTL mode on first EtsCmdPutTtl. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec */
  function etsShardLoopFast(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdGet")) {
      const key = __xar_msg.key;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(etsExpiredP(dl))) {
        null;
      } else if ((!stringp(key))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
      } else {
        send(from, EtsReplyVal(ref_2, core.strtGet(meta, slab, bigs, key, strHash(meta, key))));
      }
      return etsShardLoopFast(meta, slab, bigs, bfree);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdPut")) {
      const key = __xar_msg.key;
      const val = __xar_msg.val;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(etsExpiredP(dl))) {
        return etsShardLoopFast(meta, slab, bigs, bfree);
      } else if ((!(stringp(key) && stringp(val)))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
        return etsShardLoopFast(meta, slab, bigs, bfree);
      } else {
        return strFastPut(meta, slab, bigs, bfree, key, val, from, ref_2);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdHas")) {
      const key = __xar_msg.key;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(etsExpiredP(dl))) {
        null;
      } else if ((!stringp(key))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
      } else {
        send(from, EtsReplyBool(ref_2, core.strtHas(meta, slab, key, strHash(meta, key))));
      }
      return etsShardLoopFast(meta, slab, bigs, bfree);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdDel")) {
      const key = __xar_msg.key;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(etsExpiredP(dl))) {
        return etsShardLoopFast(meta, slab, bigs, bfree);
      } else if ((!stringp(key))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
        return etsShardLoopFast(meta, slab, bigs, bfree);
      } else {
        return strFastDel(meta, slab, bigs, bfree, key, from, ref_2);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdPutMany")) {
      const entries = __xar_msg.entries;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(etsExpiredP(dl))) {
        return etsShardLoopFast(meta, slab, bigs, bfree);
      } else if ((!al_truthy(etsValidEntriesP(entries)))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
        return etsShardLoopFast(meta, slab, bigs, bfree);
      } else {
        return strFastPutMany(meta, slab, bigs, bfree, entries, from, ref_2);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdGetMany")) {
      const keys = __xar_msg.keys;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(etsExpiredP(dl))) {
        null;
      } else if ((!al_truthy(etsValidKeysP(keys)))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
      } else {
        send(from, EtsReplyMany(ref_2, core.strtReadMany(meta, slab, bigs, keys, null)));
      }
      return etsShardLoopFast(meta, slab, bigs, bfree);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdUpdateCounter")) {
      const key = __xar_msg.key;
      const delta = __xar_msg.delta;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(etsExpiredP(dl))) {
        return etsShardLoopFast(meta, slab, bigs, bfree);
      } else if ((!stringp(key))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
        return etsShardLoopFast(meta, slab, bigs, bfree);
      } else {
        return strFastCounter(meta, slab, bigs, bfree, key, delta, from, ref_2);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdSize")) {
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(etsExpiredP(dl))) {
        null;
      } else {
        send(from, EtsReplyInt(ref_2, core.strtSize(meta)));
      }
      return etsShardLoopFast(meta, slab, bigs, bfree);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdKeys")) {
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(etsExpiredP(dl))) {
        null;
      } else {
        send(from, EtsReplyKeys(ref_2, core.strtKeys(meta, slab)));
      }
      return etsShardLoopFast(meta, slab, bigs, bfree);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdTtl")) {
      const key = __xar_msg.key;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(etsExpiredP(dl))) {
        null;
      } else if ((!stringp(key))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
      } else {
        const hit = core.strtHas(meta, slab, key, strHash(meta, key));
        send(from, EtsReplyInt(ref_2, (al_truthy(hit) ? -1n : -2n)));
      }
      return etsShardLoopFast(meta, slab, bigs, bfree);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdExpireNow")) {
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(etsExpiredP(dl))) {
        null;
      } else {
        send(from, EtsReplyInt(ref_2, 0n));
      }
      return etsShardLoopFast(meta, slab, bigs, bfree);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdPutTtl")) {
      const key = __xar_msg.key;
      const val = __xar_msg.val;
      const ttlMs = __xar_msg.ttlMs;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(etsExpiredP(dl))) {
        return etsShardLoopFast(meta, slab, bigs, bfree);
      } else if ((!(stringp(key) && stringp(val)))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
        return etsShardLoopFast(meta, slab, bigs, bfree);
      } else if ((ttlMs <= 0n)) {
        return strFastDel(meta, slab, bigs, bfree, key, from, ref_2);
      } else {
        const nms = al_wrap(al_div(sysTimeNs(), 1000000n));
        const cap = core.strtCap(meta);
        return strTtlPut(meta, slab, bigs, bfree, new Int32Array(al_idx(cap)).fill(Number(-1n)), wh.wheelNew(nms, 16n), key, val, true, etsCalcExp(nms, ttlMs), from, ref_2);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdStop")) {
      return sym("stopped");
    }
    return etsShardLoopFast(meta, slab, bigs, bfree);
  }

  /** Shrink meta (remapping tn/w) and/or slab in TTL mode if occupancy fell below hysteresis thresholds. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlShrinkCore(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[]): string {
    if (al_truthy(core.strtShouldShrinkMetaP(meta))) {
      const ocap = core.strtCap(meta);
      const ncap = core.strtShrinkMetaTarget(meta);
      const nm: bigint[] = core.strtMetaResizeCopy(meta, ncap); // !unique
      const ntn: Int32Array = core.strtRemapTnodes(meta, nm, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
      const nw: bigint[] = core.strtRemapWheel(meta, nm, tn, w, 0n, ocap); // !unique
      if (al_truthy(core.strtShouldShrinkSlabP(nm, slab))) {
        const ns: Uint8Array = core.strtShrinkSlab(nm, slab); // !unique
        const nm2: bigint[] = core.strtCompactMeta(nm, slab); // !unique
        return etsShardLoopTtl(nm2, ns, bigs, bfree, ntn, nw);
      } else {
        return etsShardLoopTtl(nm, slab, bigs, bfree, ntn, nw);
      }
    } else if (al_truthy(core.strtShouldShrinkSlabP(meta, slab))) {
      const ns: Uint8Array = core.strtShrinkSlab(meta, slab); // !unique
      const m2: bigint[] = core.strtCompactMeta(meta, slab); // !unique
      return etsShardLoopTtl(m2, ns, bigs, bfree, tn, w);
    } else {
      return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    }
  }

  /** Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in TTL mode. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlMaybeShrink(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[]): string {
    if (al_truthy(core.strtShouldResetBigsP(meta, bigs))) {
      return strTtlShrinkCore(core.strtMetaResetBigs(meta), slab, new Array(al_idx(0n)).fill(""), new Int32Array(al_idx(0n)).fill(Number(0n)), tn, w);
    } else {
      return strTtlShrinkCore(meta, slab, bigs, bfree, tn, w);
    }
  }

  /** After draining expired TTL entries, shrink sparse arenas before dispatching cmd. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlDrainDone(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], cmd: EtsShardCmd, nowNs: bigint, nowMs: bigint, evicted: bigint): string {
    const rst = core.strtShouldResetBigsP(meta, bigs);
    const m0: bigint[] = (al_truthy(rst) ? core.strtMetaResetBigs(meta) : meta); // !unique
    const b0: readonly string[] = (al_truthy(rst) ? new Array(al_idx(0n)).fill("") : bigs); // !unique
    const bf0: Int32Array = (al_truthy(rst) ? new Int32Array(al_idx(0n)).fill(Number(0n)) : bfree); // !unique
    if (al_truthy(core.strtShouldShrinkMetaP(m0))) {
      const ocap = core.strtCap(m0);
      const ncap = core.strtShrinkMetaTarget(m0);
      const nm: bigint[] = core.strtMetaResizeCopy(m0, ncap); // !unique
      const ntn: Int32Array = core.strtRemapTnodes(m0, nm, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
      const nw: bigint[] = core.strtRemapWheel(m0, nm, tn, w, 0n, ocap); // !unique
      if (al_truthy(core.strtShouldShrinkSlabP(nm, slab))) {
        const ns: Uint8Array = core.strtShrinkSlab(nm, slab); // !unique
        const nm2: bigint[] = core.strtCompactMeta(nm, slab); // !unique
        return strTtlDispatch(nm2, ns, b0, bf0, ntn, nw, cmd, nowNs, nowMs, evicted);
      } else {
        return strTtlDispatch(nm, slab, b0, bf0, ntn, nw, cmd, nowNs, nowMs, evicted);
      }
    } else if (al_truthy(core.strtShouldShrinkSlabP(m0, slab))) {
      const ns: Uint8Array = core.strtShrinkSlab(m0, slab); // !unique
      const m2: bigint[] = core.strtCompactMeta(m0, slab); // !unique
      return strTtlDispatch(m2, ns, b0, bf0, tn, w, cmd, nowNs, nowMs, evicted);
    } else {
      return strTtlDispatch(m0, slab, b0, bf0, tn, w, cmd, nowNs, nowMs, evicted);
    }
  }

  /** Drain all due entries from wheel W-EXP-HEAD via 3-pass backward-shift (freeing side bigs), then dispatch. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlDrain(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], cmd: EtsShardCmd, nowNs: bigint, nowMs: bigint, evicted: bigint): string {
    if ((wh.wheelExpHead(w) < 0n)) {
      return strTtlDrainDone(meta, slab, bigs, bfree, tn, w, cmd, nowNs, nowMs, evicted);
    } else {
      const w1: bigint[] = wh.wheelPopExpired(w); // !unique
      const hole = wh.wheelRet0(w1);
      if (((hole < 0n) || (hole >= core.strtCap(meta)))) {
        return strTtlDrain(meta, slab, bigs, bfree, tn, w1, cmd, nowNs, nowMs, evicted);
      } else {
        const vid = core.strtSlotSideVid(meta, slab, hole);
        const tn0: Int32Array = i32VecSet(tn, hole, -1n); // !unique
        const w2: bigint[] = core.strtShiftWheel(meta, tn0, w1, hole); // !unique
        const tn1: Int32Array = core.strtShiftTnodes(meta, tn0, hole); // !unique
        if ((vid >= 0n)) {
          const bfl = core.strtBfreeLen(meta);
          const b1: readonly string[] = vecSet(bigs, vid, ""); // !unique
          const bf1: Int32Array = i32VecSet(bfree, bfl, vid); // !unique
          const m0: bigint[] = core.strtMetaFreeBig(meta); // !unique
          const m1: bigint[] = core.strtDelSlot(m0, slab, hole); // !unique
          return strTtlDrain(m1, slab, b1, bf1, tn1, w2, cmd, nowNs, nowMs, al_wrap((evicted + 1n)));
        } else {
          return strTtlDrain(core.strtDelSlot(meta, slab, hole), slab, bigs, bfree, tn1, w2, cmd, nowNs, nowMs, al_wrap((evicted + 1n)));
        }
      }
    }
  }

  /** Schedule or cancel wheel node for slot s after a TTL-mode string write, then loop. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlFinishLink(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], s: bigint, withTtl: boolean, expMs: bigint): string {
    const oldNid = al_vec_ref(tn, s);
    if (al_truthy(withTtl)) {
      const w1: bigint[] = wh.wheelSchedule(w, oldNid, s, expMs); // !unique
      const tn1: Int32Array = i32VecSet(tn, s, wh.wheelRet0(w1)); // !unique
      return strTtlMaybeShrink(meta, slab, bigs, bfree, tn1, w1);
    } else if ((oldNid >= 0n)) {
      const w1: bigint[] = wh.wheelCancel(w, oldNid); // !unique
      const tn1: Int32Array = i32VecSet(tn, s, -1n); // !unique
      return strTtlMaybeShrink(meta, slab, bigs, bfree, tn1, w1);
    } else {
      return strTtlMaybeShrink(meta, slab, bigs, bfree, tn, w);
    }
  }

  /** Append inline string entry in TTL mode and finish wheel scheduling (or preserve TTL for counters). */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlWriteInline(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], s: bigint, key: string, val: string, h31: bigint, oldBytes: bigint, isNew: boolean, withTtl: boolean, expMs: bigint, preserveTtl: boolean): string {
    const kl = al_len(key);
    const vl = al_len(val);
    const need = core.strtEntryNeed(kl, vl);
    if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
      const u = core.strtUsed(meta);
      const s1: Uint8Array = core.strtWriteSlabEntry(slab, u, key, val); // !unique
      const m1: bigint[] = core.strtMetaWriteSlot(meta, s, h31, kl, vl, u, need, oldBytes, isNew); // !unique
      if (al_truthy(preserveTtl)) {
        return strTtlMaybeShrink(m1, s1, bigs, bfree, tn, w);
      } else {
        return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs);
      }
    } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
      const ns0: Uint8Array = core.strtCompactSlab(meta, slab, need); // !unique
      const m0: bigint[] = core.strtCompactMeta(meta, slab); // !unique
      const u = core.strtUsed(m0);
      const s1: Uint8Array = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
      const m1: bigint[] = core.strtMetaWriteSlot(m0, s, h31, kl, vl, u, need, oldBytes, isNew); // !unique
      if (al_truthy(preserveTtl)) {
        return strTtlMaybeShrink(m1, s1, bigs, bfree, tn, w);
      } else {
        return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs);
      }
    } else {
      const u = core.strtUsed(meta);
      const ns0: Uint8Array = core.strtGrowSlab(slab, u, need); // !unique
      const s1: Uint8Array = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
      const m1: bigint[] = core.strtMetaWriteSlot(meta, s, h31, kl, vl, u, need, oldBytes, isNew); // !unique
      if (al_truthy(preserveTtl)) {
        return strTtlMaybeShrink(m1, s1, bigs, bfree, tn, w);
      } else {
        return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs);
      }
    }
  }

  /** Append side-arena (>=1 KiB) entry [key][u32 vid] into slab in TTL mode, then finish wheel link. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlWriteSideSlab(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], s: bigint, key: string, vid: bigint, h31: bigint, oldBytes: bigint, isNew: boolean, withTtl: boolean, expMs: bigint): string {
    const kl = al_len(key);
    const need = core.strtEntryNeed(kl, core.strtSideThresh());
    if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
      const u = core.strtUsed(meta);
      const s1: Uint8Array = core.strtWriteSlabSideEntry(slab, u, key, vid); // !unique
      const m1: bigint[] = core.strtMetaWriteSideSlot(meta, s, h31, kl, u, need, oldBytes, isNew); // !unique
      return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs);
    } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
      const ns0: Uint8Array = core.strtCompactSlab(meta, slab, need); // !unique
      const m0: bigint[] = core.strtCompactMeta(meta, slab); // !unique
      const u = core.strtUsed(m0);
      const s1: Uint8Array = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
      const m1: bigint[] = core.strtMetaWriteSideSlot(m0, s, h31, kl, u, need, oldBytes, isNew); // !unique
      return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs);
    } else {
      const u = core.strtUsed(meta);
      const ns0: Uint8Array = core.strtGrowSlab(slab, u, need); // !unique
      const s1: Uint8Array = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
      const m1: bigint[] = core.strtMetaWriteSideSlot(meta, s, h31, kl, u, need, oldBytes, isNew); // !unique
      return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs);
    }
  }

  /** Allocate a side-arena slot in TTL mode and write [key][u32 vid] into slab. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlWriteSide(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], s: bigint, key: string, val: string, h31: bigint, oldBytes: bigint, isNew: boolean, withTtl: boolean, expMs: bigint): string {
    const bfl = core.strtBfreeLen(meta);
    if ((bfl > 0n)) {
      const vid = al_vec_ref(bfree, al_wrap((bfl - 1n)));
      const b1: readonly string[] = vecSet(bigs, vid, val); // !unique
      const m0: bigint[] = core.strtMetaAllocBig(meta, true); // !unique
      return strTtlWriteSideSlab(m0, slab, b1, bfree, tn, w, s, key, vid, h31, oldBytes, isNew, withTtl, expMs);
    } else {
      const vid = core.strtBigLen(meta);
      const bcap = al_len(bigs);
      if ((vid < bcap)) {
        const b1: readonly string[] = vecSet(bigs, vid, val); // !unique
        const m0: bigint[] = core.strtMetaAllocBig(meta, null); // !unique
        return strTtlWriteSideSlab(m0, slab, b1, bfree, tn, w, s, key, vid, h31, oldBytes, isNew, withTtl, expMs);
      } else {
        const nb: readonly string[] = core.strtGrowBigs(bigs); // !unique
        const ncap = al_len(nb);
        const nbf: Int32Array = core.strtGrowBfree(bfree, 0n, ncap); // !unique
        const b1: readonly string[] = vecSet(nb, vid, val); // !unique
        const m0: bigint[] = core.strtMetaAllocBig(meta, null); // !unique
        return strTtlWriteSideSlab(m0, slab, b1, nbf, tn, w, s, key, vid, h31, oldBytes, isNew, withTtl, expMs);
      }
    }
  }

  /** Put or put-ttl in TTL mode with atomic capacity pre-check, zero-copy side arena, and 2x growth/remap. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlPut(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], key: string, val: string, withTtl: boolean, expMs: bigint, from: Pid<EtsShardReply>, ref: bigint): string {
    const h31 = strHash(meta, key);
    const r = core.strtFindSlot(meta, slab, key, h31);
    const kl = al_len(key);
    const vl = al_len(val);
    const isBig = al_bool((vl >= core.strtSideThresh()));
    const oldVid = ((r >= 0n) ? core.strtSlotSideVid(meta, slab, r) : -1n);
    const needsWn = (al_truthy(withTtl) ? (al_bool((r < 0n)) || al_bool((al_vec_ref(tn, r) < 0n))) : null);
    const inpl = ((r >= 0n) ? core.strtSlotInplaceOkP(meta, r, vl) : null);
    if ((al_truthy(needsWn) && (!al_truthy(wh.wheelCanAllocP(w))))) {
      send(from, EtsReplyErr(ref, sym("capacity")));
      return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else if (((oldVid >= 0n) && al_truthy(isBig))) {
      send(from, EtsReplyOk(ref));
      return strTtlFinishLink(meta, slab, vecSet(bigs, oldVid, val), bfree, tn, w, r, withTtl, expMs);
    } else if (al_truthy(inpl)) {
      send(from, EtsReplyOk(ref));
      const s1: Uint8Array = core.strtWriteSlabValInplace(meta, slab, r, val); // !unique
      const m1: bigint[] = core.strtMetaUpdateInplace(meta, r, h31, vl); // !unique
      return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, r, withTtl, expMs);
    } else if ((((r < 0n) && al_truthy(core.strtNeedsGrowP(meta)) && (!al_truthy(core.strtCanGrowMetaP(meta)))) ||
      (al_truthy(isBig) && (!al_truthy(core.strtCanAllocBigP(meta)))) ||
      (!(al_truthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl))))))) {
      send(from, EtsReplyErr(ref, sym("capacity")));
      return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else if ((oldVid >= 0n)) {
      send(from, EtsReplyOk(ref));
      const ob = core.strtSlotEntryBytes(meta, slab, r);
      const bfl = core.strtBfreeLen(meta);
      const b1: readonly string[] = vecSet(bigs, oldVid, ""); // !unique
      const bf1: Int32Array = i32VecSet(bfree, bfl, oldVid); // !unique
      const m0: bigint[] = core.strtMetaFreeBig(meta); // !unique
      return strTtlWriteInline(m0, slab, b1, bf1, tn, w, r, key, val, h31, ob, null, withTtl, expMs, null);
    } else if ((r >= 0n)) {
      send(from, EtsReplyOk(ref));
      const ob = core.strtSlotEntryBytes(meta, slab, r);
      if (al_truthy(isBig)) {
        return strTtlWriteSide(meta, slab, bigs, bfree, tn, w, r, key, val, h31, ob, null, withTtl, expMs);
      } else {
        return strTtlWriteInline(meta, slab, bigs, bfree, tn, w, r, key, val, h31, ob, null, withTtl, expMs, null);
      }
    } else if (al_truthy(core.strtNeedsGrowP(meta))) {
      send(from, EtsReplyOk(ref));
      const ocap = core.strtCap(meta);
      const nm: bigint[] = core.strtMetaGrowCopy(meta); // !unique
      const ncap = core.strtCap(nm);
      const ntn: Int32Array = core.strtRemapTnodes(meta, nm, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
      const nw: bigint[] = core.strtRemapWheel(meta, nm, tn, w, 0n, ocap); // !unique
      const s2 = al_wrap((-1n - core.strtFindSlot(nm, slab, key, h31)));
      if (al_truthy(isBig)) {
        return strTtlWriteSide(nm, slab, bigs, bfree, ntn, nw, s2, key, val, h31, 0n, true, withTtl, expMs);
      } else {
        return strTtlWriteInline(nm, slab, bigs, bfree, ntn, nw, s2, key, val, h31, 0n, true, withTtl, expMs, null);
      }
    } else {
      send(from, EtsReplyOk(ref));
      const s2 = al_wrap((-1n - r));
      if (al_truthy(isBig)) {
        return strTtlWriteSide(meta, slab, bigs, bfree, tn, w, s2, key, val, h31, 0n, true, withTtl, expMs);
      } else {
        return strTtlWriteInline(meta, slab, bigs, bfree, tn, w, s2, key, val, h31, 0n, true, withTtl, expMs, null);
      }
    }
  }

  /** Delete string key in TTL mode via 3-pass backward-shift, freeing any side value and shrinking if sparse. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlDel(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], key: string, from: Pid<EtsShardReply>, ref: bigint): string {
    const hole = core.strtFindSlot(meta, slab, key, strHash(meta, key));
    send(from, EtsReplyOk(ref));
    if ((hole < 0n)) {
      return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else {
      const oldNid = al_vec_ref(tn, hole);
      const vid = core.strtSlotSideVid(meta, slab, hole);
      const w1: bigint[] = ((oldNid >= 0n) ? wh.wheelCancel(w, oldNid) : w); // !unique
      const tn0: Int32Array = i32VecSet(tn, hole, -1n); // !unique
      const w2: bigint[] = core.strtShiftWheel(meta, tn0, w1, hole); // !unique
      const tn1: Int32Array = core.strtShiftTnodes(meta, tn0, hole); // !unique
      if ((vid >= 0n)) {
        const bfl = core.strtBfreeLen(meta);
        const b1: readonly string[] = vecSet(bigs, vid, ""); // !unique
        const bf1: Int32Array = i32VecSet(bfree, bfl, vid); // !unique
        const m0: bigint[] = core.strtMetaFreeBig(meta); // !unique
        const m1: bigint[] = core.strtDelSlot(m0, slab, hole); // !unique
        return strTtlMaybeShrink(m1, slab, b1, bf1, tn1, w2);
      } else {
        return strTtlMaybeShrink(core.strtDelSlot(meta, slab, hole), slab, bigs, bfree, tn1, w2);
      }
    }
  }

  /** Update counter in TTL mode with capacity pre-check, preserving any existing TTL on live keys. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlCounter(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], key: string, delta: bigint, from: Pid<EtsShardReply>, ref: bigint): string {
    const h31 = strHash(meta, key);
    const r = core.strtFindSlot(meta, slab, key, h31);
    const curText = ((r >= 0n) ? core.strtSlotValAt(meta, slab, bigs, r) : null);
    const res = core.etsCounterAdd(curText, delta);
    if (symbolp(res)) {
      send(from, EtsReplyErr(ref, res));
      return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    } else {
      const nv: bigint = res;
      const ns = al_str(nv);
      const kl = al_len(key);
      const vl = al_len(ns);
      const oldVid = ((r >= 0n) ? core.strtSlotSideVid(meta, slab, r) : -1n);
      if (((r >= 0n) && al_truthy(core.strtSlotInplaceOkP(meta, r, vl)))) {
        send(from, EtsReplyInt(ref, nv));
        const s1: Uint8Array = core.strtWriteSlabValInplace(meta, slab, r, ns); // !unique
        const m1: bigint[] = core.strtMetaUpdateInplace(meta, r, h31, vl); // !unique
        return etsShardLoopTtl(m1, s1, bigs, bfree, tn, w);
      } else if ((((r < 0n) && al_truthy(core.strtNeedsGrowP(meta)) && (!al_truthy(core.strtCanGrowMetaP(meta)))) ||
        (!(al_truthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl))))))) {
        send(from, EtsReplyErr(ref, sym("capacity")));
        return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else if ((oldVid >= 0n)) {
        send(from, EtsReplyInt(ref, nv));
        const ob = core.strtSlotEntryBytes(meta, slab, r);
        const bfl = core.strtBfreeLen(meta);
        const b1: readonly string[] = vecSet(bigs, oldVid, ""); // !unique
        const bf1: Int32Array = i32VecSet(bfree, bfl, oldVid); // !unique
        const m0: bigint[] = core.strtMetaFreeBig(meta); // !unique
        return strTtlWriteInline(m0, slab, b1, bf1, tn, w, r, key, ns, h31, ob, null, null, 0n, true);
      } else if ((r >= 0n)) {
        send(from, EtsReplyInt(ref, nv));
        const ob = core.strtSlotEntryBytes(meta, slab, r);
        return strTtlWriteInline(meta, slab, bigs, bfree, tn, w, r, key, ns, h31, ob, null, null, 0n, true);
      } else if (al_truthy(core.strtNeedsGrowP(meta))) {
        send(from, EtsReplyInt(ref, nv));
        const ocap = core.strtCap(meta);
        const nm: bigint[] = core.strtMetaGrowCopy(meta); // !unique
        const ncap = core.strtCap(nm);
        const ntn: Int32Array = core.strtRemapTnodes(meta, nm, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
        const nw: bigint[] = core.strtRemapWheel(meta, nm, tn, w, 0n, ocap); // !unique
        const s2 = al_wrap((-1n - core.strtFindSlot(nm, slab, key, h31)));
        return strTtlWriteInline(nm, slab, bigs, bfree, ntn, nw, s2, key, ns, h31, 0n, true, null, 0n, true);
      } else {
        send(from, EtsReplyInt(ref, nv));
        return strTtlWriteInline(meta, slab, bigs, bfree, tn, w, al_wrap((-1n - r)), key, ns, h31, 0n, true, null, 0n, true);
      }
    }
  }

  /** Write one side-val batch item in TTL mode into slab (TTL already cancelled) and continue batch. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlPmSideSlab(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], slot: bigint, key: string, vid: bigint, h31: bigint, ob: bigint, isNew: boolean, rest: readonly [string, string][], from: Pid<EtsShardReply>, ref: bigint): string {
    const kl = al_len(key);
    const need = core.strtEntryNeed(kl, core.strtSideThresh());
    if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
      const u = core.strtUsed(meta);
      const s1: Uint8Array = core.strtWriteSlabSideEntry(slab, u, key, vid); // !unique
      const m1: bigint[] = core.strtMetaWriteSideSlot(meta, slot, h31, kl, u, need, ob, isNew); // !unique
      return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
    } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
      const ns0: Uint8Array = core.strtCompactSlab(meta, slab, need); // !unique
      const m0: bigint[] = core.strtCompactMeta(meta, slab); // !unique
      const u = core.strtUsed(m0);
      const s1: Uint8Array = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
      const m1: bigint[] = core.strtMetaWriteSideSlot(m0, slot, h31, kl, u, need, ob, isNew); // !unique
      return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
    } else {
      const u = core.strtUsed(meta);
      const ns0: Uint8Array = core.strtGrowSlab(slab, u, need); // !unique
      const s1: Uint8Array = core.strtWriteSlabSideEntry(ns0, u, key, vid); // !unique
      const m1: bigint[] = core.strtMetaWriteSideSlot(meta, slot, h31, kl, u, need, ob, isNew); // !unique
      return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
    }
  }

  /** Write one inline batch item in TTL mode into slab (TTL already cancelled) and continue batch. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlPmInline(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], slot: bigint, key: string, val: string, h31: bigint, ob: bigint, isNew: boolean, rest: readonly [string, string][], from: Pid<EtsShardReply>, ref: bigint): string {
    const kl = al_len(key);
    const vl = al_len(val);
    const need = core.strtEntryNeed(kl, vl);
    if (al_truthy(core.strtSlabFitsP(meta, slab, need))) {
      const u = core.strtUsed(meta);
      const s1: Uint8Array = core.strtWriteSlabEntry(slab, u, key, val); // !unique
      const m1: bigint[] = core.strtMetaWriteSlot(meta, slot, h31, kl, vl, u, need, ob, isNew); // !unique
      return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
    } else if (al_truthy(core.strtSlabShouldCompactP(meta, slab, need))) {
      const ns0: Uint8Array = core.strtCompactSlab(meta, slab, need); // !unique
      const m0: bigint[] = core.strtCompactMeta(meta, slab); // !unique
      const u = core.strtUsed(m0);
      const s1: Uint8Array = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
      const m1: bigint[] = core.strtMetaWriteSlot(m0, slot, h31, kl, vl, u, need, ob, isNew); // !unique
      return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
    } else {
      const u = core.strtUsed(meta);
      const ns0: Uint8Array = core.strtGrowSlab(slab, u, need); // !unique
      const s1: Uint8Array = core.strtWriteSlabEntry(ns0, u, key, val); // !unique
      const m1: bigint[] = core.strtMetaWriteSlot(meta, slot, h31, kl, vl, u, need, ob, isNew); // !unique
      return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
    }
  }

  /** Apply one validated ordered write batch in TTL mode (cancelling overwritten TTLs), then reply Ok. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlPutMany(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], entries: readonly [string, string][], from: Pid<EtsShardReply>, ref: bigint): string {
    if ((entries === null)) {
      send(from, EtsReplyOk(ref));
      return strTtlMaybeShrink(meta, slab, bigs, bfree, tn, w);
    } else {
      const entry = head(entries);
      const rest = tail(entries);
      const key = entry[0];
      const val = entry[1];
      const kl = al_len(key);
      const vl = al_len(val);
      const isBig = al_bool((vl >= core.strtSideThresh()));
      const h31 = strHash(meta, key);
      const r = core.strtFindSlot(meta, slab, key, h31);
      const oldVid = ((r >= 0n) ? core.strtSlotSideVid(meta, slab, r) : -1n);
      if (((r < 0n) && al_truthy(core.strtNeedsGrowP(meta)))) {
        if ((!al_truthy(core.strtCanGrowMetaP(meta)))) {
          send(from, EtsReplyErr(ref, sym("capacity")));
          return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
        } else {
          const ocap = core.strtCap(meta);
          const nm: bigint[] = core.strtMetaGrowCopy(meta); // !unique
          const ncap = core.strtCap(nm);
          const ntn: Int32Array = core.strtRemapTnodes(meta, nm, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
          const nw: bigint[] = core.strtRemapWheel(meta, nm, tn, w, 0n, ocap); // !unique
          return strTtlPutMany(nm, slab, bigs, bfree, ntn, nw, entries, from, ref);
        }
      } else if (((oldVid >= 0n) && al_truthy(isBig))) {
        const b1: readonly string[] = vecSet(bigs, oldVid, val); // !unique
        const oldNid = al_vec_ref(tn, r);
        if ((oldNid >= 0n)) {
          return strTtlPutMany(meta, slab, b1, bfree, i32VecSet(tn, r, -1n), wh.wheelCancel(w, oldNid), rest, from, ref);
        } else {
          return strTtlPutMany(meta, slab, b1, bfree, tn, w, rest, from, ref);
        }
      } else if (((r >= 0n) && al_truthy(core.strtSlotInplaceOkP(meta, r, vl)))) {
        const s1: Uint8Array = core.strtWriteSlabValInplace(meta, slab, r, val); // !unique
        const m1: bigint[] = core.strtMetaUpdateInplace(meta, r, h31, vl); // !unique
        const oldNid = al_vec_ref(tn, r);
        if ((oldNid >= 0n)) {
          return strTtlPutMany(m1, s1, bigs, bfree, i32VecSet(tn, r, -1n), wh.wheelCancel(w, oldNid), rest, from, ref);
        } else {
          return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref);
        }
      } else if (((al_truthy(isBig) && (!al_truthy(core.strtCanAllocBigP(meta)))) ||
        (!(al_truthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl))))))) {
        send(from, EtsReplyErr(ref, sym("capacity")));
        return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else {
        const isNew = al_bool((r < 0n));
        const slot = (al_truthy(isNew) ? al_wrap((-1n - r)) : r);
        const ob = (al_truthy(isNew) ? 0n : core.strtSlotEntryBytes(meta, slab, slot));
        const oldNid = (al_truthy(isNew) ? -1n : al_vec_ref(tn, slot));
        const w1: bigint[] = ((oldNid >= 0n) ? wh.wheelCancel(w, oldNid) : w); // !unique
        const tn1: Int32Array = ((oldNid >= 0n) ? i32VecSet(tn, slot, -1n) : tn); // !unique
        if ((oldVid >= 0n)) {
          const bfl = core.strtBfreeLen(meta);
          const b1: readonly string[] = vecSet(bigs, oldVid, ""); // !unique
          const bf1: Int32Array = i32VecSet(bfree, bfl, oldVid); // !unique
          const m0: bigint[] = core.strtMetaFreeBig(meta); // !unique
          return strTtlPmInline(m0, slab, b1, bf1, tn1, w1, slot, key, val, h31, ob, null, rest, from, ref);
        } else if (al_truthy(isBig)) {
          const bfl = core.strtBfreeLen(meta);
          if ((bfl > 0n)) {
            const vid = al_vec_ref(bfree, al_wrap((bfl - 1n)));
            const b1: readonly string[] = vecSet(bigs, vid, val); // !unique
            const m0: bigint[] = core.strtMetaAllocBig(meta, true); // !unique
            return strTtlPmSideSlab(m0, slab, b1, bfree, tn1, w1, slot, key, vid, h31, ob, isNew, rest, from, ref);
          } else {
            const vid = core.strtBigLen(meta);
            const bcap = al_len(bigs);
            if ((vid < bcap)) {
              const b1: readonly string[] = vecSet(bigs, vid, val); // !unique
              const m0: bigint[] = core.strtMetaAllocBig(meta, null); // !unique
              return strTtlPmSideSlab(m0, slab, b1, bfree, tn1, w1, slot, key, vid, h31, ob, isNew, rest, from, ref);
            } else {
              const nb: readonly string[] = core.strtGrowBigs(bigs); // !unique
              const ncap = al_len(nb);
              const nbf: Int32Array = core.strtGrowBfree(bfree, 0n, ncap); // !unique
              const b1: readonly string[] = vecSet(nb, vid, val); // !unique
              const m0: bigint[] = core.strtMetaAllocBig(meta, null); // !unique
              return strTtlPmSideSlab(m0, slab, b1, nbf, tn1, w1, slot, key, vid, h31, ob, isNew, rest, from, ref);
            }
          }
        } else {
          return strTtlPmInline(meta, slab, bigs, bfree, tn1, w1, slot, key, val, h31, ob, isNew, rest, from, ref);
        }
      }
    }
  }

  /** Compute remaining TTL in ms for a string key in TTL mode (>0 expiring, -1 persistent, -2 absent). */
  // local
  function strTtlOf(meta: readonly bigint[], slab: Readonly<Uint8Array>, tn: Readonly<Int32Array>, w: readonly bigint[], key: string, nowMs: bigint): bigint {
    const r = core.strtFindSlot(meta, slab, key, strHash(meta, key));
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
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function strTtlDispatch(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[], cmd: EtsShardCmd, nowNs: bigint, nowMs: bigint, evicted: bigint): string {
    const __xar_m = cmd;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsCmdPut")) {
      const key = __xar_m.key;
      const val = __xar_m.val;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(etsExpiredWithP(dl, nowNs))) {
        return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else if ((!(stringp(key) && stringp(val)))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
        return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else {
        return strTtlPut(meta, slab, bigs, bfree, tn, w, key, val, null, 0n, from, ref_2);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsCmdPutTtl")) {
      const key = __xar_m.key;
      const val = __xar_m.val;
      const ttlMs = __xar_m.ttlMs;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(etsExpiredWithP(dl, nowNs))) {
        return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else if ((!(stringp(key) && stringp(val)))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
        return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else if ((ttlMs <= 0n)) {
        return strTtlDel(meta, slab, bigs, bfree, tn, w, key, from, ref_2);
      } else {
        const nms = ((nowNs > 0n) ? nowMs : al_wrap(al_div(sysTimeNs(), 1000000n)));
        const w1: bigint[] = wh.wheelAdvance(w, nms); // !unique
        const wcur = wh.wheelCur(w1);
        const effMs = ((nms < wcur) ? wcur : nms);
        return strTtlPut(meta, slab, bigs, bfree, tn, w1, key, val, true, etsCalcExp(effMs, ttlMs), from, ref_2);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsCmdGet")) {
      const key = __xar_m.key;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(etsExpiredWithP(dl, nowNs))) {
        null;
      } else if ((!stringp(key))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
      } else {
        send(from, EtsReplyVal(ref_2, core.strtGet(meta, slab, bigs, key, strHash(meta, key))));
      }
      return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsCmdHas")) {
      const key = __xar_m.key;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(etsExpiredWithP(dl, nowNs))) {
        null;
      } else if ((!stringp(key))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
      } else {
        send(from, EtsReplyBool(ref_2, core.strtHas(meta, slab, key, strHash(meta, key))));
      }
      return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsCmdDel")) {
      const key = __xar_m.key;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(etsExpiredWithP(dl, nowNs))) {
        return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else if ((!stringp(key))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
        return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else {
        return strTtlDel(meta, slab, bigs, bfree, tn, w, key, from, ref_2);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsCmdUpdateCounter")) {
      const key = __xar_m.key;
      const delta = __xar_m.delta;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(etsExpiredWithP(dl, nowNs))) {
        return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else if ((!stringp(key))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
        return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else {
        return strTtlCounter(meta, slab, bigs, bfree, tn, w, key, delta, from, ref_2);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsCmdSize")) {
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(etsExpiredWithP(dl, nowNs))) {
        null;
      } else {
        send(from, EtsReplyInt(ref_2, core.strtSize(meta)));
      }
      return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsCmdKeys")) {
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(etsExpiredWithP(dl, nowNs))) {
        null;
      } else {
        send(from, EtsReplyKeys(ref_2, core.strtKeys(meta, slab)));
      }
      return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsCmdGetMany")) {
      const keys = __xar_m.keys;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(etsExpiredWithP(dl, nowNs))) {
        null;
      } else if ((!al_truthy(etsValidKeysP(keys)))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
      } else {
        send(from, EtsReplyMany(ref_2, core.strtReadMany(meta, slab, bigs, keys, null)));
      }
      return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsCmdPutMany")) {
      const entries = __xar_m.entries;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(etsExpiredWithP(dl, nowNs))) {
        return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else if ((!al_truthy(etsValidEntriesP(entries)))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
        return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
      } else {
        return strTtlPutMany(meta, slab, bigs, bfree, tn, w, entries, from, ref_2);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsCmdTtl")) {
      const key = __xar_m.key;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(etsExpiredWithP(dl, nowNs))) {
        null;
      } else if ((!stringp(key))) {
        send(from, EtsReplyErr(ref_2, sym("badarg")));
      } else {
        const nms = ((nowNs > 0n) ? nowMs : al_wrap(al_div(sysTimeNs(), 1000000n)));
        send(from, EtsReplyInt(ref_2, strTtlOf(meta, slab, tn, w, key, nms)));
      }
      return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsCmdExpireNow")) {
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(etsExpiredWithP(dl, nowNs))) {
        null;
      } else {
        send(from, EtsReplyInt(ref_2, evicted));
      }
      return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
    }
    return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w);
  }

  /** TTL-mode string shard TCO loop; advances the O(1) wheel whenever live TTLs exist. */
  // local
  /** @caps (!io !actors) @unique meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec */
  function etsShardLoopTtl(meta: bigint[], slab: Uint8Array, bigs: readonly string[], bfree: Int32Array, tn: Int32Array, w: bigint[]): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsCmdStop")) {
      return sym("stopped");
    }
    const cmd = __xar_msg;
    if ((wh.wheelLive(w) > 0n)) {
      const nowNs = sysTimeNs();
      const nowMs = al_wrap(al_div(nowNs, 1000000n));
      const w1: bigint[] = wh.wheelAdvance(w, nowMs); // !unique
      if ((wh.wheelExpCnt(w1) > 0n)) {
        return strTtlDrain(meta, slab, bigs, bfree, tn, w1, cmd, nowNs, nowMs, 0n);
      } else {
        return strTtlDispatch(meta, slab, bigs, bfree, tn, w1, cmd, nowNs, nowMs, 0n);
      }
    } else {
      return strTtlDispatch(meta, slab, bigs, bfree, tn, w, cmd, 0n, 0n, 0n);
    }
  }

  /** Spawn n string shard actors with initial capacity init-cap, capped initial slab, and HashDoS seed. */
  // local
  /** @caps (!io !actors) @unique sv: (!vec (pid etsshardcmd)) */
  function etsSpawnShards(n: bigint, i: bigint, initCap: bigint, initSlab: bigint, seed: bigint, sseed: bigint, sv: readonly Pid<EtsShardCmd>[], acc: readonly Pid<EtsShardCmd>[]): EtsTable {
    if ((i < 0n)) {
      return makeEtstable(acc, n, sv, seed);
    } else {
      const p: Pid<EtsShardCmd> = spawn(
        (() => {
          return etsShardLoopFast(core.strtNewMetaSeeded(initCap, initSlab, sseed), core.strtNewSlab(initSlab), new Array(al_idx(0n)).fill(""), new Int32Array(al_idx(0n)).fill(Number(0n)));
        }),
        null
      );
      const sv1: readonly Pid<EtsShardCmd>[] = vecSet(sv, i, p); // !unique
      return etsSpawnShards(n, al_wrap((i - 1n)), initCap, initSlab, seed, sseed, sv1, cons(p, acc));
    }
  }

  /** Create a new sharded string ETS table with explicit initial per-shard slot capacity (slab capped <= 4 MiB). */
  /** @caps (!io !actors) */
  export function etsNewCap(nShards: bigint, initShardCap: bigint): EtsTable {
    const n = ((nShards < 1n) ? 1n : nShards);
    const cap = core.etsPow2Cap(initShardCap, 8388608n);
    const rawSlab = al_wrap((cap << 4n));
    const initSlab = ((rawSlab > 4194304n) ? 4194304n : rawSlab);
    const seed = etsFreshSeed();
    const sseed = core.splitmix61Seeded(seed, 712545724962285505n);
    const p0: Pid<EtsShardCmd> = spawn(
      (() => {
        return etsShardLoopFast(core.strtNewMetaSeeded(cap, initSlab, sseed), core.strtNewSlab(initSlab), new Array(al_idx(0n)).fill(""), new Int32Array(al_idx(0n)).fill(Number(0n)));
      }),
      null
    );
    const sv0: readonly Pid<EtsShardCmd>[] = new Array(al_idx(n)).fill(p0); // !unique
    return etsSpawnShards(n, al_wrap((n - 2n)), cap, initSlab, seed, sseed, sv0, [p0]);
  }

  /** Create a new sharded string ETS table with at least 1 actor shard (16 initial slots/shard). */
  /** @caps (!io !actors) */
  export function etsNew(nShards: bigint): EtsTable {
    return etsNewCap(nShards, 16n);
  }

  /** Route a string key to its shard actor pid in O(1) via keyed Lemire fastrange + flat vector lookup. */
  // local
  function etsShardFor(tbl: EtsTable, key: string): Pid<EtsShardCmd> {
    return al_vec_ref(etstableShardVec(tbl), core.etsShardIdxStrSeeded(key, etstableNShards(tbl), etstableSeed(tbl)));
  }

  /** Clamp one liveness-probe receive slice against remaining deadline ms. */
  // local
  function etsSliceMs(rem: bigint, slice: bigint): bigint {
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
  /** @caps (!io !actors) */
  function etsAwaitOk(sh: Pid<EtsShardCmd>, ref: bigint, dl: bigint, slice: bigint, waitMs: bigint): boolean {
    const __xar_msg = recvTimeout(waitMs); // recv-match
    if (__xar_msg === null) {
      if ((slice <= 0n)) {
        return null;
      } else {
        const rem = etsBatchWait(dl);
        if ((rem <= 0n)) {
          return null;
        } else if (al_truthy(__acr_rt_pid_alive(sh))) {
          const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
          return etsAwaitOk(sh, ref, dl, ns, etsSliceMs(rem, ns));
        } else {
          return etsAwaitOk(sh, ref, dl, 0n, 0n);
        }
      }
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return true;
        } else {
          return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyInt")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyKeys")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      return null;
    }
  }

  /** Await EtsReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits. */
  // local
  /** @caps (!io !actors) */
  function etsAwaitVal(sh: Pid<EtsShardCmd>, ref: bigint, dl: bigint, slice: bigint, waitMs: bigint): string | null {
    const __xar_msg = recvTimeout(waitMs); // recv-match
    if (__xar_msg === null) {
      if ((slice <= 0n)) {
        return null;
      } else {
        const rem = etsBatchWait(dl);
        if ((rem <= 0n)) {
          return null;
        } else if (al_truthy(__acr_rt_pid_alive(sh))) {
          const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
          return etsAwaitVal(sh, ref, dl, ns, etsSliceMs(rem, ns));
        } else {
          return etsAwaitVal(sh, ref, dl, 0n, 0n);
        }
      }
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyVal")) {
        const r2 = __xar_m.ref;
        const val = __xar_m.val;
        if ((r2 === ref)) {
          return val;
        } else {
          return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyInt")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyKeys")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      return null;
    }
  }

  /** Await EtsReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits. */
  // local
  /** @caps (!io !actors) */
  function etsAwaitBool(sh: Pid<EtsShardCmd>, ref: bigint, dl: bigint, slice: bigint, waitMs: bigint): boolean {
    const __xar_msg = recvTimeout(waitMs); // recv-match
    if (__xar_msg === null) {
      if ((slice <= 0n)) {
        return null;
      } else {
        const rem = etsBatchWait(dl);
        if ((rem <= 0n)) {
          return null;
        } else if (al_truthy(__acr_rt_pid_alive(sh))) {
          const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
          return etsAwaitBool(sh, ref, dl, ns, etsSliceMs(rem, ns));
        } else {
          return etsAwaitBool(sh, ref, dl, 0n, 0n);
        }
      }
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyBool")) {
        const r2 = __xar_m.ref;
        const flag = __xar_m.flag;
        if ((r2 === ref)) {
          return flag;
        } else {
          return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyInt")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyKeys")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      return null;
    }
  }

  /** Await EtsReplyInt (or EtsReplyErr -> nil) matching ref from sh, fast-failing if sh exits. */
  // local
  /** @caps (!io !actors) */
  function etsAwaitInt(sh: Pid<EtsShardCmd>, ref: bigint, dl: bigint, slice: bigint, waitMs: bigint): bigint | null {
    const __xar_msg = recvTimeout(waitMs); // recv-match
    if (__xar_msg === null) {
      if ((slice <= 0n)) {
        return null;
      } else {
        const rem = etsBatchWait(dl);
        if ((rem <= 0n)) {
          return null;
        } else if (al_truthy(__acr_rt_pid_alive(sh))) {
          const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
          return etsAwaitInt(sh, ref, dl, ns, etsSliceMs(rem, ns));
        } else {
          return etsAwaitInt(sh, ref, dl, 0n, 0n);
        }
      }
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyInt")) {
        const r2 = __xar_m.ref;
        const num = __xar_m.num;
        if ((r2 === ref)) {
          return num;
        } else {
          return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyKeys")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice));
        }
      }
      return null;
    }
  }

  /** Insert or update a persistent string key-value pair (cancels any prior TTL); returns nil on dead/badarg. */
  /** @caps (!io !actors) */
  export function etsPut(tbl: EtsTable, key: string, val: string): boolean {
    if ((!(stringp(key) && stringp(val)))) {
      return null;
    } else {
      const sh = etsShardFor(tbl, key);
      if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
        return null;
      } else {
        const me: Pid<EtsShardReply> = self();
        const ref_2 = etsFreshRef();
        const dl = etsDeadline();
        send(sh, EtsCmdPut(key, val, me, ref_2, dl));
        return etsAwaitOk(sh, ref_2, dl, 25n, 25n);
      }
    }
  }

  /** Insert or update a string key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes). */
  /** @caps (!io !actors) */
  export function etsPutTtl(tbl: EtsTable, key: string, val: string, ttlMs: bigint): boolean {
    if ((!(stringp(key) && stringp(val)))) {
      return null;
    } else {
      const sh = etsShardFor(tbl, key);
      if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
        return null;
      } else {
        const me: Pid<EtsShardReply> = self();
        const ref_2 = etsFreshRef();
        const dl = etsDeadline();
        send(sh, EtsCmdPutTtl(key, val, ttlMs, me, ref_2, dl));
        return etsAwaitOk(sh, ref_2, dl, 25n, 25n);
      }
    }
  }

  /** Retrieve the value for key, or nil if absent, expired, malformed, or dead shard (zero-copy for >=1 KiB). */
  /** @caps (!io !actors) */
  export function etsGet(tbl: EtsTable, key: string): string | null {
    if ((!stringp(key))) {
      return null;
    } else {
      const sh = etsShardFor(tbl, key);
      if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
        return null;
      } else {
        const me: Pid<EtsShardReply> = self();
        const ref_2 = etsFreshRef();
        const dl = etsDeadline();
        send(sh, EtsCmdGet(key, me, ref_2, dl));
        return etsAwaitVal(sh, ref_2, dl, 25n, 25n);
      }
    }
  }

  /** Check whether a live string key exists in the table. */
  /** @caps (!io !actors) */
  export function etsHas(tbl: EtsTable, key: string): boolean {
    if ((!stringp(key))) {
      return null;
    } else {
      const sh = etsShardFor(tbl, key);
      if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
        return null;
      } else {
        const me: Pid<EtsShardReply> = self();
        const ref_2 = etsFreshRef();
        const dl = etsDeadline();
        send(sh, EtsCmdHas(key, me, ref_2, dl));
        return etsAwaitBool(sh, ref_2, dl, 25n, 25n);
      }
    }
  }

  /** Delete a string key from the table via backward-shift deletion. */
  /** @caps (!io !actors) */
  export function etsDel(tbl: EtsTable, key: string): boolean {
    if ((!stringp(key))) {
      return null;
    } else {
      const sh = etsShardFor(tbl, key);
      if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
        return null;
      } else {
        const me: Pid<EtsShardReply> = self();
        const ref_2 = etsFreshRef();
        const dl = etsDeadline();
        send(sh, EtsCmdDel(key, me, ref_2, dl));
        return etsAwaitOk(sh, ref_2, dl, 25n, 25n);
      }
    }
  }

  /** Query remaining TTL in ms for a string key (>0 expiring, -1 persistent, -2 absent/dead/badarg). */
  /** @caps (!io !actors) */
  export function etsTtl(tbl: EtsTable, key: string): bigint {
    if ((!stringp(key))) {
      return -2n;
    } else {
      const sh = etsShardFor(tbl, key);
      if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
        return -2n;
      } else {
        const me: Pid<EtsShardReply> = self();
        const ref_2 = etsFreshRef();
        const dl = etsDeadline();
        const _s = send(sh, EtsCmdTtl(key, me, ref_2, dl));
        const res = etsAwaitInt(sh, ref_2, dl, 25n, 25n);
        if ((res === null)) {
          return -2n;
        } else {
          return res;
        }
      }
    }
  }

  /** Atomically add delta to a decimal counter key, returning nil on invalid input, overflow or timeout. */
  /** @caps (!io !actors) */
  export function etsUpdateCounter(tbl: EtsTable, key: string, delta: bigint): bigint | null {
    if ((!stringp(key))) {
      return null;
    } else {
      const sh = etsShardFor(tbl, key);
      if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
        return null;
      } else {
        const me: Pid<EtsShardReply> = self();
        const ref_2 = etsFreshRef();
        const dl = etsDeadline();
        send(sh, EtsCmdUpdateCounter(key, delta, me, ref_2, dl));
        return etsAwaitInt(sh, ref_2, dl, 25n, 25n);
      }
    }
  }

  /** Group validated read keys into a flat affine vector of per-shard lists using the table's HashDoS seed. */
  // local
  /** @unique groups: (!vec (list str)) */
  function etsGroupKeys(keys: readonly string[], n: bigint, seed: bigint, groups: readonly (readonly string[])[]): readonly (readonly string[])[] {
    if ((keys === null)) {
      return groups;
    } else {
      const key = head(keys);
      const idx = core.etsShardIdxStrSeeded(key, n, seed);
      const cur = al_vec_ref(groups, idx);
      return etsGroupKeys(tail(keys), n, seed, vecSet(groups, idx, cons(key, cur)));
    }
  }

  /** Group validated write entries into a flat affine vector of per-shard reversed lists. */
  // local
  /** @unique groups: (!vec (list (pair str str))) */
  function etsGroupEntries(entries: readonly [string, string][], n: bigint, seed: bigint, groups: readonly (readonly [string, string][])[]): readonly (readonly [string, string][])[] {
    if ((entries === null)) {
      return groups;
    } else {
      const entry = head(entries);
      const idx = core.etsShardIdxStrSeeded(entry[0], n, seed);
      const cur = al_vec_ref(groups, idx);
      return etsGroupEntries(tail(entries), n, seed, vecSet(groups, idx, cons(entry, cur)));
    }
  }

  /** Send one read batch per occupied shard; returns sent count or -1 if any target shard is dead. */
  // local
  /** @caps !actors */
  function etsSendReads(svec: readonly Pid<EtsShardCmd>[], groups: readonly (readonly string[])[], i: bigint, n: bigint, me: Pid<EtsShardReply>, ref: bigint, dl: bigint, sent: bigint): bigint {
    if ((i >= n)) {
      return sent;
    } else {
      const ks = al_vec_ref(groups, i);
      if ((ks === null)) {
        return etsSendReads(svec, groups, al_wrap((i + 1n)), n, me, ref, dl, sent);
      } else {
        const sh = al_vec_ref(svec, i);
        if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
          return -1n;
        } else {
          send(sh, EtsCmdGetMany(ks, me, ref, dl));
          return etsSendReads(svec, groups, al_wrap((i + 1n)), n, me, ref, dl, al_wrap((sent + 1n)));
        }
      }
    }
  }

  /** Send one ordered write batch per occupied shard; returns sent count or -1 if any target shard is dead. */
  // local
  /** @caps !actors */
  function etsSendWrites(svec: readonly Pid<EtsShardCmd>[], groups: readonly (readonly [string, string][])[], i: bigint, n: bigint, me: Pid<EtsShardReply>, ref: bigint, dl: bigint, sent: bigint): bigint {
    if ((i >= n)) {
      return sent;
    } else {
      const es = al_vec_ref(groups, i);
      if ((es === null)) {
        return etsSendWrites(svec, groups, al_wrap((i + 1n)), n, me, ref, dl, sent);
      } else {
        const sh = al_vec_ref(svec, i);
        if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
          return -1n;
        } else {
          send(sh, EtsCmdPutMany(reverse(es), me, ref, dl));
          return etsSendWrites(svec, groups, al_wrap((i + 1n)), n, me, ref, dl, al_wrap((sent + 1n)));
        }
      }
    }
  }

  /** Merge (key . val) pairs into an affine !map in place via FBIP. */
  // local
  /** @unique acc: (!map str str), -> (!map str str) */
  function etsMergePairs(acc: ReadonlyMap<string, string>, entries: readonly [string, string][]): ReadonlyMap<string, string> {
    if ((entries === null)) {
      return acc;
    } else {
      const e = head(entries);
      return etsMergePairs(mapPut(acc, e[0], e[1]), tail(entries));
    }
  }

  /** Await n EtsReplyMany batch responses, discarding stale EtsReply* messages inline. */
  // local
  /** @caps (!io !actors) @unique acc: (!map str str) */
  function etsAwaitReads(n: bigint, ref: bigint, dl: bigint, acc: ReadonlyMap<string, string>): ReadonlyMap<string, string> | null {
    if ((n <= 0n)) {
      return acc;
    } else {
      const __xar_msg = recvTimeout(etsBatchWait(dl)); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyMany")) {
          const r2 = __xar_m.ref;
          const entries = __xar_m.entries;
          if ((r2 === ref)) {
            return etsAwaitReads(al_wrap((n - 1n)), ref, dl, etsMergePairs(acc, entries));
          } else {
            return etsAwaitReads(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyOk")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return etsAwaitReads(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyVal")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return etsAwaitReads(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyBool")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return etsAwaitReads(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyInt")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return etsAwaitReads(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyKeys")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return etsAwaitReads(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyErr")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return etsAwaitReads(n, ref, dl, acc);
          }
        }
        return null;
      }
    }
  }

  /** Await n EtsReplyOk batch acknowledgements, discarding stale EtsReply* messages inline. */
  // local
  /** @caps (!io !actors) */
  function etsAwaitWrites(n: bigint, ref: bigint, dl: bigint): boolean {
    if ((n <= 0n)) {
      return true;
    } else {
      const __xar_msg = recvTimeout(etsBatchWait(dl)); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyOk")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return etsAwaitWrites(al_wrap((n - 1n)), ref, dl);
          } else {
            return etsAwaitWrites(n, ref, dl);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyVal")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return etsAwaitWrites(n, ref, dl);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyBool")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return etsAwaitWrites(n, ref, dl);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyInt")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return etsAwaitWrites(n, ref, dl);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyKeys")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return etsAwaitWrites(n, ref, dl);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyMany")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return etsAwaitWrites(n, ref, dl);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyErr")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return etsAwaitWrites(n, ref, dl);
          }
        }
        return null;
      }
    }
  }

  /** Read one snapshot per occupied shard in parallel, omitting missing keys; nil on malformed/dead/timeout. */
  /** @caps (!io !actors) */
  export function etsGetMany(tbl: EtsTable, keys: readonly string[]): ReadonlyMap<string, string> | null {
    if ((keys === null)) {
      return new Map();
    } else if ((!al_truthy(etsValidKeysP(keys)))) {
      return null;
    } else {
      const n = etstableNShards(tbl);
      const svec = etstableShardVec(tbl);
      const me: Pid<EtsShardReply> = self();
      const ref_2 = etsFreshRef();
      const dl = etsDeadline();
      if ((n === 1n)) {
        const sh = al_vec_ref(svec, 0n);
        if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
          return null;
        } else {
          send(sh, EtsCmdGetMany(keys, me, ref_2, dl));
          return etsAwaitReads(1n, ref_2, dl, new Map());
        }
      } else {
        const groups = etsGroupKeys(keys, n, etstableSeed(tbl), new Array(al_idx(n)).fill(null));
        const sent = etsSendReads(svec, groups, 0n, n, me, ref_2, dl, 0n);
        if ((sent < 0n)) {
          return null;
        } else {
          return etsAwaitReads(sent, ref_2, dl, new Map());
        }
      }
    }
  }

  /** Write independently across shards in parallel; last duplicate wins. Failure may leave partial writes. */
  /** @caps (!io !actors) */
  export function etsPutMany(tbl: EtsTable, entries: readonly [string, string][]): boolean {
    if ((entries === null)) {
      return true;
    } else if ((!al_truthy(etsValidEntriesP(entries)))) {
      return null;
    } else {
      const n = etstableNShards(tbl);
      const svec = etstableShardVec(tbl);
      const me: Pid<EtsShardReply> = self();
      const ref_2 = etsFreshRef();
      const dl = etsDeadline();
      if ((n === 1n)) {
        const sh = al_vec_ref(svec, 0n);
        if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
          return null;
        } else {
          send(sh, EtsCmdPutMany(entries, me, ref_2, dl));
          return etsAwaitWrites(1n, ref_2, dl);
        }
      } else {
        const groups = etsGroupEntries(entries, n, etstableSeed(tbl), new Array(al_idx(n)).fill(null));
        const sent = etsSendWrites(svec, groups, 0n, n, me, ref_2, dl, 0n);
        if ((sent < 0n)) {
          return null;
        } else {
          return etsAwaitWrites(sent, ref_2, dl);
        }
      }
    }
  }

  /** Fan out an integer query (kind 0 = size, 1 = expire-now) across all live string shards in parallel. */
  // local
  /** @caps !actors */
  function etsFanoutInt(svec: readonly Pid<EtsShardCmd>[], i: bigint, n: bigint, kind: bigint, me: Pid<EtsShardReply>, ref: bigint, dl: bigint, sent: bigint): bigint {
    if ((i >= n)) {
      return sent;
    } else {
      const sh = al_vec_ref(svec, i);
      if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
        return etsFanoutInt(svec, al_wrap((i + 1n)), n, kind, me, ref, dl, sent);
      } else {
        send(sh, ((kind === 0n) ? EtsCmdSize(me, ref, dl) : EtsCmdExpireNow(me, ref, dl)));
        return etsFanoutInt(svec, al_wrap((i + 1n)), n, kind, me, ref, dl, al_wrap((sent + 1n)));
      }
    }
  }

  /** Collect and sum n EtsReplyInt responses, discarding stale EtsReply* messages inline. */
  // local
  /** @caps (!io !actors) */
  function etsAwaitSum(n: bigint, ref: bigint, dl: bigint, acc: bigint): bigint {
    if ((n <= 0n)) {
      return acc;
    } else {
      const __xar_msg = recvTimeout(etsBatchWait(dl)); // recv-match
      if (__xar_msg === null) {
        return acc;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyInt")) {
          const r2 = __xar_m.ref;
          const val = __xar_m.num;
          if ((r2 === ref)) {
            return etsAwaitSum(al_wrap((n - 1n)), ref, dl, al_wrap((acc + val)));
          } else {
            return etsAwaitSum(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyOk")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return etsAwaitSum(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyVal")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return etsAwaitSum(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyBool")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return etsAwaitSum(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyKeys")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return etsAwaitSum(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyMany")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return etsAwaitSum(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyErr")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return etsAwaitSum(n, ref, dl, acc);
          }
        }
        return null;
      }
    }
  }

  /** Return the total number of live entries across all string shards via 1-RTT parallel fan-out. */
  /** @caps (!io !actors) */
  export function etsSize(tbl: EtsTable): bigint {
    const me: Pid<EtsShardReply> = self();
    const ref_2 = etsFreshRef();
    const dl = etsDeadline();
    const sent = etsFanoutInt(etstableShardVec(tbl), 0n, etstableNShards(tbl), 0n, me, ref_2, dl, 0n);
    if ((sent <= 0n)) {
      return 0n;
    } else {
      return etsAwaitSum(sent, ref_2, dl, 0n);
    }
  }

  /** Advance every live string shard's timing wheel to now and return total expired entries evicted. */
  /** @caps (!io !actors) */
  export function etsExpireNow(tbl: EtsTable): bigint {
    const me: Pid<EtsShardReply> = self();
    const ref_2 = etsFreshRef();
    const dl = etsDeadline();
    const sent = etsFanoutInt(etstableShardVec(tbl), 0n, etstableNShards(tbl), 1n, me, ref_2, dl, 0n);
    if ((sent <= 0n)) {
      return 0n;
    } else {
      return etsAwaitSum(sent, ref_2, dl, 0n);
    }
  }

  /** Fan out EtsCmdKeys across all live string shards in parallel. */
  // local
  /** @caps !actors */
  function etsFanoutKeys(svec: readonly Pid<EtsShardCmd>[], i: bigint, n: bigint, me: Pid<EtsShardReply>, ref: bigint, dl: bigint, sent: bigint): bigint {
    if ((i >= n)) {
      return sent;
    } else {
      const sh = al_vec_ref(svec, i);
      if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
        return etsFanoutKeys(svec, al_wrap((i + 1n)), n, me, ref, dl, sent);
      } else {
        send(sh, EtsCmdKeys(me, ref, dl));
        return etsFanoutKeys(svec, al_wrap((i + 1n)), n, me, ref, dl, al_wrap((sent + 1n)));
      }
    }
  }

  /** Prepend every element of ks onto acc in O(len ks) without intermediate list copies. */
  // local
  function etsPrependKeys(ks: readonly string[], acc: readonly string[]): readonly string[] {
    if ((ks === null)) {
      return acc;
    } else {
      return etsPrependKeys(tail(ks), cons(head(ks), acc));
    }
  }

  /** Collect n EtsReplyKeys responses in parallel, discarding stale EtsReply* messages inline. */
  // local
  /** @caps (!io !actors) */
  function etsAwaitKeys(n: bigint, ref: bigint, dl: bigint, acc: readonly string[]): readonly string[] {
    if ((n <= 0n)) {
      return acc;
    } else {
      const __xar_msg = recvTimeout(etsBatchWait(dl)); // recv-match
      if (__xar_msg === null) {
        return acc;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyKeys")) {
          const r2 = __xar_m.ref;
          const ks = __xar_m.ks;
          if ((r2 === ref)) {
            return etsAwaitKeys(al_wrap((n - 1n)), ref, dl, etsPrependKeys(ks, acc));
          } else {
            return etsAwaitKeys(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyOk")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return etsAwaitKeys(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyVal")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return etsAwaitKeys(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyBool")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return etsAwaitKeys(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyInt")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return etsAwaitKeys(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyMany")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return etsAwaitKeys(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsReplyErr")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return etsAwaitKeys(n, ref, dl, acc);
          }
        }
        return null;
      }
    }
  }

  /** Collect all live string keys across all shards via 1-RTT parallel fan-out. */
  /** @caps (!io !actors) */
  export function etsKeys(tbl: EtsTable): readonly string[] {
    const me: Pid<EtsShardReply> = self();
    const ref_2 = etsFreshRef();
    const dl = etsDeadline();
    const sent = etsFanoutKeys(etstableShardVec(tbl), 0n, etstableNShards(tbl), me, ref_2, dl, 0n);
    if ((sent <= 0n)) {
      return null;
    } else {
      return etsAwaitKeys(sent, ref_2, dl, null);
    }
  }

  /** Send stop signal to each string shard actor. */
  // local
  /** @caps !actors */
  function etsStopVec(svec: readonly Pid<EtsShardCmd>[], i: bigint, n: bigint): boolean {
    if ((i >= n)) {
      return true;
    } else {
      send(al_vec_ref(svec, i), EtsCmdStop());
      return etsStopVec(svec, al_wrap((i + 1n)), n);
    }
  }

  /** Delete the entire string ETS table by stopping every shard actor asynchronously. */
  /** @caps !actors */
  export function etsDeleteTable(tbl: EtsTable): boolean {
    return etsStopVec(etstableShardVec(tbl), 0n, etstableNShards(tbl));
  }

  /** Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity. */
  /** @caps (!io !actors) */
  export function etsI64NewCap(nShards: bigint, initShardCap: bigint): EtsI64Table {
    return i64m.etsI64NewCap(nShards, initShardCap);
  }

  /** Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard. */
  /** @caps (!io !actors) */
  export function etsI64New(nShards: bigint): EtsI64Table {
    return i64m.etsI64New(nShards);
  }

  /** Insert or update a persistent i64 key-value pair (cancels any prior TTL). */
  /** @caps (!io !actors) */
  export function etsI64Put(tbl: EtsI64Table, key: bigint, val: bigint): boolean {
    return i64m.etsI64Put(tbl, key, val);
  }

  /** Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes). */
  /** @caps (!io !actors) */
  export function etsI64PutTtl(tbl: EtsI64Table, key: bigint, val: bigint, ttlMs: bigint): boolean {
    return i64m.etsI64PutTtl(tbl, key, val, ttlMs);
  }

  /** Retrieve the i64 value for key, or nil if absent, expired, or dead shard. */
  /** @caps (!io !actors) */
  export function etsI64Get(tbl: EtsI64Table, key: bigint): bigint | null {
    return i64m.etsI64Get(tbl, key);
  }

  /** Check whether a live i64 key exists in the packed table. */
  /** @caps (!io !actors) */
  export function etsI64Has(tbl: EtsI64Table, key: bigint): boolean {
    return i64m.etsI64Has(tbl, key);
  }

  /** Delete an i64 key via backward-shift deletion with hysteresis auto-shrink. */
  /** @caps (!io !actors) */
  export function etsI64Del(tbl: EtsI64Table, key: bigint): boolean {
    return i64m.etsI64Del(tbl, key);
  }

  /** Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead). */
  /** @caps (!io !actors) */
  export function etsI64Ttl(tbl: EtsI64Table, key: bigint): bigint {
    return i64m.etsI64Ttl(tbl, key);
  }

  /** Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout. */
  /** @caps (!io !actors) */
  export function etsI64Incr(tbl: EtsI64Table, key: bigint, delta: bigint): bigint | null {
    return i64m.etsI64Incr(tbl, key, delta);
  }

  /** Write packed i64-vec (keys, vals) across shards in parallel via O(N) chunked scatter. */
  /** @caps (!io !actors) */
  export function etsI64PutMany(tbl: EtsI64Table, keys: bigint[], vals: bigint[]): boolean {
    return i64m.etsI64PutMany(tbl, keys, vals);
  }

  /** Read packed i64-vec keys across shards in parallel via O(N) chunked scatter. */
  /** @caps (!io !actors) */
  export function etsI64GetMany(tbl: EtsI64Table, keys: bigint[]): [bigint[], bigint[]] | null {
    return i64m.etsI64GetMany(tbl, keys);
  }

  /** Return the total number of live entries across all packed i64 shards via 1-RTT fan-out. */
  /** @caps (!io !actors) */
  export function etsI64Size(tbl: EtsI64Table): bigint {
    return i64m.etsI64Size(tbl);
  }

  /** Advance every live i64 shard's timing wheel to now and return total expired entries evicted. */
  /** @caps (!io !actors) */
  export function etsI64ExpireNow(tbl: EtsI64Table): bigint {
    return i64m.etsI64ExpireNow(tbl);
  }

  /** Delete the entire packed i64 ETS table by stopping every shard actor asynchronously. */
  /** @caps !actors */
  export function etsI64DeleteTable(tbl: EtsI64Table): boolean {
    return i64m.etsI64DeleteTable(tbl);
  }

  /** Self-check: stale EtsReply* / EtsI64Reply* messages are discarded inline while unrelated messages stay queued. */
  /** @caps (!io !actors) */
  export function etsSelfCheckStale(): boolean {
    const meS: Pid<EtsShardReply> = self();
    const meT: Pid<string> = self();
    const st = etsNew(2n);
    etsPut(st, "k", "real");
    send(meT, sym("keep-str"));
    send(meS, EtsReplyVal(1n, "stale-1"));
    send(meS, EtsReplyOk(2n));
    const g1 = al_equal(etsGet(st, "k"), "real");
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
    etsDeleteTable(st);
    return (al_truthy(g1) ? (al_truthy(kept) ? i64m.i64SelfCheckStale() : null) : null);
  }

}

