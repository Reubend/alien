// [Alien pure view (ts) | 65 fns, 3 structs | 47 effectful]
// effects: spawn=2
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

export namespace acr_ets_i64 {
  // export: etsi64table, etsi64cmd, etsi64reply, ets-i64-new, ets-i64-new-cap, ets-i64-put, ets-i64-put-ttl, ets-i64-get, ets-i64-has, ets-i64-del, ets-i64-ttl, ets-i64-incr, ets-i64-put-many, ets-i64-get-many, ets-i64-size, ets-i64-expire-now, ets-i64-delete-table, i64-self-check-stale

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
  function i64FreshRef(): bigint {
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
  function i64SeedMap(i: bigint, m: ReadonlyMap<bigint, bigint>): ReadonlyMap<bigint, bigint> {
    if ((i >= 32n)) {
      return m;
    } else {
      return i64SeedMap(al_wrap((i + 1n)), mapPut(m, i, i));
    }
  }

  /** Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors. */
  // local
  /** @caps (!io !actors) */
  function i64FreshSeed(): bigint {
    const perm = al_map_fold(((acc: bigint, k: bigint, _v: bigint): bigint => {
      return (al_wrap((al_wrap((acc * 1105712113983612345n)) + al_wrap((k + 31n)))) & 1152921504606846975n);
    }), 17n, i64SeedMap(0n, new Map()));
    const d = sha256((bytesU64(perm) + bytesU64(sysTimeNs()) + bytesU64(i64FreshRef())));
    const s = ((bytesU56At(d, 0n) | al_wrap(((al_at(d, 7n) & 15n) << 56n))) & 1152921504606846975n);
    if ((s === 0n)) {
      return 712545724962285505n;
    } else {
      return s;
    }
  }

  /** Reply messages sent from a packed i64 ETS shard actor back to the calling actor. */
  export type EtsI64Reply = { tag: "EtsI64ReplyOk"; ref: bigint } | { tag: "EtsI64ReplyVal"; ref: bigint; val: bigint | null } | { tag: "EtsI64ReplyBool"; ref: bigint; flag: boolean } | { tag: "EtsI64ReplyInt"; ref: bigint; num: bigint } | { tag: "EtsI64ReplyMany"; ref: bigint; ks: bigint[]; vs: bigint[] } | { tag: "EtsI64ReplyErr"; ref: bigint; reason: string };
  export function EtsI64ReplyOk(ref: bigint): EtsI64Reply { return { tag: "EtsI64ReplyOk", ref }; }
  export function EtsI64ReplyVal(ref: bigint, val: bigint | null): EtsI64Reply { return { tag: "EtsI64ReplyVal", ref, val }; }
  export function EtsI64ReplyBool(ref: bigint, flag: boolean): EtsI64Reply { return { tag: "EtsI64ReplyBool", ref, flag }; }
  export function EtsI64ReplyInt(ref: bigint, num: bigint): EtsI64Reply { return { tag: "EtsI64ReplyInt", ref, num }; }
  export function EtsI64ReplyMany(ref: bigint, ks: bigint[], vs: bigint[]): EtsI64Reply { return { tag: "EtsI64ReplyMany", ref, ks, vs }; }
  export function EtsI64ReplyErr(ref: bigint, reason: string): EtsI64Reply { return { tag: "EtsI64ReplyErr", ref, reason }; }

  /** Command messages accepted by each packed i64 ETS shard actor. */
  export type EtsI64Cmd = { tag: "EtsI64CmdPut"; key: bigint; val: bigint; replyTo: Pid<EtsI64Reply>; ref: bigint; deadline: bigint } | { tag: "EtsI64CmdPutTtl"; key: bigint; val: bigint; ttlMs: bigint; replyTo: Pid<EtsI64Reply>; ref: bigint; deadline: bigint } | { tag: "EtsI64CmdGet"; key: bigint; replyTo: Pid<EtsI64Reply>; ref: bigint; deadline: bigint } | { tag: "EtsI64CmdHas"; key: bigint; replyTo: Pid<EtsI64Reply>; ref: bigint; deadline: bigint } | { tag: "EtsI64CmdDel"; key: bigint; replyTo: Pid<EtsI64Reply>; ref: bigint; deadline: bigint } | { tag: "EtsI64CmdTtl"; key: bigint; replyTo: Pid<EtsI64Reply>; ref: bigint; deadline: bigint } | { tag: "EtsI64CmdIncr"; key: bigint; delta: bigint; replyTo: Pid<EtsI64Reply>; ref: bigint; deadline: bigint } | { tag: "EtsI64CmdSize"; replyTo: Pid<EtsI64Reply>; ref: bigint; deadline: bigint } | { tag: "EtsI64CmdExpireNow"; replyTo: Pid<EtsI64Reply>; ref: bigint; deadline: bigint } | { tag: "EtsI64CmdPutMany"; ks: bigint[]; vs: bigint[]; replyTo: Pid<EtsI64Reply>; ref: bigint; deadline: bigint } | { tag: "EtsI64CmdGetMany"; ks: bigint[]; replyTo: Pid<EtsI64Reply>; ref: bigint; deadline: bigint } | { tag: "EtsI64CmdStop" };
  export function EtsI64CmdPut(key: bigint, val: bigint, replyTo: Pid<EtsI64Reply>, ref: bigint, deadline: bigint): EtsI64Cmd { return { tag: "EtsI64CmdPut", key, val, replyTo, ref, deadline }; }
  export function EtsI64CmdPutTtl(key: bigint, val: bigint, ttlMs: bigint, replyTo: Pid<EtsI64Reply>, ref: bigint, deadline: bigint): EtsI64Cmd { return { tag: "EtsI64CmdPutTtl", key, val, ttlMs, replyTo, ref, deadline }; }
  export function EtsI64CmdGet(key: bigint, replyTo: Pid<EtsI64Reply>, ref: bigint, deadline: bigint): EtsI64Cmd { return { tag: "EtsI64CmdGet", key, replyTo, ref, deadline }; }
  export function EtsI64CmdHas(key: bigint, replyTo: Pid<EtsI64Reply>, ref: bigint, deadline: bigint): EtsI64Cmd { return { tag: "EtsI64CmdHas", key, replyTo, ref, deadline }; }
  export function EtsI64CmdDel(key: bigint, replyTo: Pid<EtsI64Reply>, ref: bigint, deadline: bigint): EtsI64Cmd { return { tag: "EtsI64CmdDel", key, replyTo, ref, deadline }; }
  export function EtsI64CmdTtl(key: bigint, replyTo: Pid<EtsI64Reply>, ref: bigint, deadline: bigint): EtsI64Cmd { return { tag: "EtsI64CmdTtl", key, replyTo, ref, deadline }; }
  export function EtsI64CmdIncr(key: bigint, delta: bigint, replyTo: Pid<EtsI64Reply>, ref: bigint, deadline: bigint): EtsI64Cmd { return { tag: "EtsI64CmdIncr", key, delta, replyTo, ref, deadline }; }
  export function EtsI64CmdSize(replyTo: Pid<EtsI64Reply>, ref: bigint, deadline: bigint): EtsI64Cmd { return { tag: "EtsI64CmdSize", replyTo, ref, deadline }; }
  export function EtsI64CmdExpireNow(replyTo: Pid<EtsI64Reply>, ref: bigint, deadline: bigint): EtsI64Cmd { return { tag: "EtsI64CmdExpireNow", replyTo, ref, deadline }; }
  export function EtsI64CmdPutMany(ks: bigint[], vs: bigint[], replyTo: Pid<EtsI64Reply>, ref: bigint, deadline: bigint): EtsI64Cmd { return { tag: "EtsI64CmdPutMany", ks, vs, replyTo, ref, deadline }; }
  export function EtsI64CmdGetMany(ks: bigint[], replyTo: Pid<EtsI64Reply>, ref: bigint, deadline: bigint): EtsI64Cmd { return { tag: "EtsI64CmdGetMany", ks, replyTo, ref, deadline }; }
  export function EtsI64CmdStop(): EtsI64Cmd { return { tag: "EtsI64CmdStop" }; }

  /** Sharded packed i64->i64 ETS table handle with O(1) flat shard vector and per-table HashDoS seed. */
  export interface EtsI64Table {
    readonly shards: readonly Pid<EtsI64Cmd>[];
    readonly nShards: bigint;
    readonly seed: bigint;
  }

  /** Milliseconds a request may wait in a shard queue before it is dropped unapplied. */
  // local
  function i64TimeoutMs(): bigint {
    return 10000n;
  }

  /** Absolute deadline for a new request in nanoseconds. */
  // local
  /** @caps !io */
  function i64Deadline(): bigint {
    return al_wrap((sysTimeNs() + al_wrap((i64TimeoutMs() * 1000000n))));
  }

  /** Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry. */
  // local
  function i64WaitMs(): bigint {
    return al_wrap((i64TimeoutMs() + 2000n));
  }

  /** Remaining wait in milliseconds against deadline plus the 2 s reply grace period. */
  // local
  /** @caps !io */
  function i64BatchWait(deadline: bigint): bigint {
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
  function i64ExpiredP(deadline: bigint): boolean {
    return (al_bool((deadline > 0n)) && al_bool((sysTimeNs() > deadline)));
  }

  /** Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement. */
  // local
  /** @caps !io */
  function i64ExpiredWithP(deadline: bigint, nowNs: bigint): boolean {
    if ((deadline <= 0n)) {
      return null;
    } else {
      const tNs = ((nowNs > 0n) ? nowNs : sysTimeNs());
      return al_bool((tNs > deadline));
    }
  }

  /** Overflow-safe absolute expiration tick (now-ms + ttl-ms, clamped to ets-fx-max). */
  // local
  function i64CalcExp(nowMs: bigint, ttlMs: bigint): bigint {
    const mx = core.etsFxMax();
    if ((ttlMs > al_wrap((mx - nowMs)))) {
      return mx;
    } else {
      return al_wrap((nowMs + ttlMs));
    }
  }

  /** Count how many keys in ks are currently present in tab. */
  // local
  function i64CountHits(tab: readonly bigint[], ks: bigint[], i: bigint, n: bigint, acc: bigint): bigint {
    if ((i >= n)) {
      return acc;
    } else {
      return i64CountHits(tab, ks, al_wrap((i + 1n)), n, (al_truthy(core.i64tHas(tab, al_vec_ref(ks, i))) ? al_wrap((acc + 1n)) : acc));
    }
  }

  /** Fill found-keys vector from present keys in ks. */
  // local
  /** @unique dst: !i64-vec */
  function i64FillFkeys(tab: readonly bigint[], ks: bigint[], i: bigint, n: bigint, dst: bigint[], j: bigint): bigint[] {
    if ((i >= n)) {
      return dst;
    } else {
      const k = al_vec_ref(ks, i);
      if (al_truthy(core.i64tHas(tab, k))) {
        return i64FillFkeys(tab, ks, al_wrap((i + 1n)), n, i64VecSet(dst, j, k), al_wrap((j + 1n)));
      } else {
        return i64FillFkeys(tab, ks, al_wrap((i + 1n)), n, dst, j);
      }
    }
  }

  /** Fill found-vals vector matching found-keys. */
  // local
  /** @unique dst: !i64-vec */
  function i64FillFvals(tab: readonly bigint[], fks: bigint[], i: bigint, n: bigint, dst: bigint[]): bigint[] {
    if ((i >= n)) {
      return dst;
    } else {
      const v = core.i64tGet(tab, al_vec_ref(fks, i));
      return i64FillFvals(tab, fks, al_wrap((i + 1n)), n, i64VecSet(dst, i, ((v === null) ? 0n : v)));
    }
  }

  /** True iff inserting key into tab can succeed without exceeding the 8,388,608-slot shard cap. */
  // local
  function i64CanInsertP(tab: readonly bigint[], key: bigint): boolean {
    return (
      (key === 0n)
        ? true
        : (
          (!al_truthy(core.i64tNeedsGrowP(tab)))
            ? true
            : ((core.i64tFindSlot(tab, key) >= 0n) ? true : core.i64tCanGrowP(tab))
        )
    );
  }

  /** Apply packed i64-vec batch in fast non-TTL mode with capacity check per entry. */
  // local
  /** @caps (!io !actors) @unique tab: !i64-vec */
  function i64FastPutMany(tab: bigint[], ks: bigint[], vs: bigint[], i: bigint, n: bigint, from: Pid<EtsI64Reply>, ref: bigint): string {
    if ((i >= n)) {
      send(from, EtsI64ReplyOk(ref));
      return i64ShardLoopFast(tab);
    } else {
      const k = al_vec_ref(ks, i);
      if ((!(al_truthy(i64CanInsertP(tab, k))))) {
        send(from, EtsI64ReplyErr(ref, sym("capacity")));
        return i64ShardLoopFast(tab);
      } else {
        return i64FastPutMany(core.i64tPut(tab, k, al_vec_ref(vs, i)), ks, vs, al_wrap((i + 1n)), n, from, ref);
      }
    }
  }

  /** Zero-TTL-overhead packed i64 shard TCO loop (1 register); promotes on first EtsI64CmdPutTtl. */
  // local
  /** @caps (!io !actors) @unique tab: !i64-vec */
  function i64ShardLoopFast(tab: bigint[]): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdGet")) {
      const key = __xar_msg.key;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(i64ExpiredP(dl))) {
        null;
      } else {
        send(from, EtsI64ReplyVal(ref_2, core.i64tGet(tab, key)));
      }
      return i64ShardLoopFast(tab);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdPut")) {
      const key = __xar_msg.key;
      const val = __xar_msg.val;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(i64ExpiredP(dl))) {
        return i64ShardLoopFast(tab);
      } else if ((!(al_truthy(i64CanInsertP(tab, key))))) {
        send(from, EtsI64ReplyErr(ref_2, sym("capacity")));
        return i64ShardLoopFast(tab);
      } else {
        send(from, EtsI64ReplyOk(ref_2));
        return i64ShardLoopFast(core.i64tPut(tab, key, val));
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdHas")) {
      const key = __xar_msg.key;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(i64ExpiredP(dl))) {
        null;
      } else {
        send(from, EtsI64ReplyBool(ref_2, core.i64tHas(tab, key)));
      }
      return i64ShardLoopFast(tab);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdDel")) {
      const key = __xar_msg.key;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(i64ExpiredP(dl))) {
        return i64ShardLoopFast(tab);
      } else {
        send(from, EtsI64ReplyOk(ref_2));
        return i64ShardLoopFast(core.i64tDel(tab, key));
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdIncr")) {
      const key = __xar_msg.key;
      const delta = __xar_msg.delta;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(i64ExpiredP(dl))) {
        return i64ShardLoopFast(tab);
      } else {
        const curOpt = core.i64tGet(tab, key);
        const nxt = core.etsI64CheckedAdd(((curOpt === null) ? 0n : curOpt), delta);
        if ((nxt === null)) {
          send(from, EtsI64ReplyErr(ref_2, sym("overflow")));
          return i64ShardLoopFast(tab);
        } else if (((curOpt === null) && (!(al_truthy(i64CanInsertP(tab, key)))))) {
          send(from, EtsI64ReplyErr(ref_2, sym("capacity")));
          return i64ShardLoopFast(tab);
        } else {
          send(from, EtsI64ReplyInt(ref_2, nxt));
          return i64ShardLoopFast(core.i64tPut(tab, key, nxt));
        }
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdPutMany")) {
      const ks = __xar_msg.ks;
      const vs = __xar_msg.vs;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(i64ExpiredP(dl))) {
        return i64ShardLoopFast(tab);
      } else {
        return i64FastPutMany(tab, ks, vs, 0n, al_len(ks), from, ref_2);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdGetMany")) {
      const ks = __xar_msg.ks;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(i64ExpiredP(dl))) {
        null;
      } else {
        const kn = al_len(ks);
        const hits = i64CountHits(tab, ks, 0n, kn, 0n);
        const fks = i64FillFkeys(tab, ks, 0n, kn, new Array(al_idx(hits)).fill(0n), 0n);
        const fvs = i64FillFvals(tab, fks, 0n, hits, new Array(al_idx(hits)).fill(0n));
        send(from, EtsI64ReplyMany(ref_2, fks, fvs));
      }
      return i64ShardLoopFast(tab);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdSize")) {
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(i64ExpiredP(dl))) {
        null;
      } else {
        send(from, EtsI64ReplyInt(ref_2, core.i64tSize(tab)));
      }
      return i64ShardLoopFast(tab);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdTtl")) {
      const key = __xar_msg.key;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(i64ExpiredP(dl))) {
        null;
      } else {
        send(from, EtsI64ReplyInt(ref_2, (al_truthy(core.i64tHas(tab, key)) ? -1n : -2n)));
      }
      return i64ShardLoopFast(tab);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdExpireNow")) {
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(i64ExpiredP(dl))) {
        null;
      } else {
        send(from, EtsI64ReplyInt(ref_2, 0n));
      }
      return i64ShardLoopFast(tab);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdPutTtl")) {
      const key = __xar_msg.key;
      const val = __xar_msg.val;
      const ttlMs = __xar_msg.ttlMs;
      const from = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dl = __xar_msg.deadline;
      if (al_truthy(i64ExpiredP(dl))) {
        return i64ShardLoopFast(tab);
      } else if ((ttlMs <= 0n)) {
        send(from, EtsI64ReplyOk(ref_2));
        return i64ShardLoopFast(core.i64tDel(tab, key));
      } else {
        const nms = al_wrap(al_div(sysTimeNs(), 1000000n));
        const tcap = core.i64tCap(tab);
        return i64TtlPut(tab, new Int32Array(al_idx(tcap)).fill(Number(-1n)), wh.wheelNew(nms, 16n), key, val, true, i64CalcExp(nms, ttlMs), from, ref_2);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdStop")) {
      return sym("stopped");
    }
    return i64ShardLoopFast(tab);
  }

  /** Shrink i64 TTL-mode shard if load fell to <= 12.5%, remapping tnodes and wheel back-pointers. */
  // local
  /** @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec */
  function i64TtlMaybeShrink(tab: bigint[], tn: Int32Array, w: bigint[]): string {
    if (al_truthy(core.i64tShouldShrinkP(tab))) {
      const ocap = core.i64tCap(tab);
      const ncap = core.i64tShrinkTarget(tab);
      const ntab: bigint[] = core.i64tResizeCopy(tab, ncap); // !unique
      const ntn: Int32Array = core.i64tRemapTnodes(tab, ntab, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
      const nw: bigint[] = core.i64tRemapWheel(tab, ntab, tn, w, 0n, ocap); // !unique
      return i64ShardLoopTtl(ntab, ntn, nw);
    } else {
      return i64ShardLoopTtl(tab, tn, w);
    }
  }

  /** Drain all due entries from wheel W-EXP-HEAD in an i64 TTL shard, shrink if needed, then dispatch cmd. */
  // local
  /** @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec */
  function i64TtlDrain(tab: bigint[], tn: Int32Array, w: bigint[], cmd: EtsI64Cmd, nowNs: bigint, nowMs: bigint, evicted: bigint): string {
    if ((wh.wheelExpHead(w) < 0n)) {
      if (al_truthy(core.i64tShouldShrinkP(tab))) {
        const ocap = core.i64tCap(tab);
        const ncap = core.i64tShrinkTarget(tab);
        const ntab: bigint[] = core.i64tResizeCopy(tab, ncap); // !unique
        const ntn: Int32Array = core.i64tRemapTnodes(tab, ntab, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
        const nw: bigint[] = core.i64tRemapWheel(tab, ntab, tn, w, 0n, ocap); // !unique
        return i64TtlDispatch(ntab, ntn, nw, cmd, nowNs, nowMs, evicted);
      } else {
        return i64TtlDispatch(tab, tn, w, cmd, nowNs, nowMs, evicted);
      }
    } else {
      const w1: bigint[] = wh.wheelPopExpired(w); // !unique
      const hole = wh.wheelRet0(w1);
      if ((hole === -2n)) {
        return i64TtlDrain(core.i64tDelZero(tab), tn, w1, cmd, nowNs, nowMs, al_wrap((evicted + 1n)));
      } else if (((hole < 0n) || (hole >= core.i64tCap(tab)))) {
        return i64TtlDrain(tab, tn, w1, cmd, nowNs, nowMs, evicted);
      } else {
        const tn0: Int32Array = i32VecSet(tn, hole, -1n); // !unique
        const w2: bigint[] = core.i64tShiftWheel(tab, tn0, w1, hole); // !unique
        const tn1: Int32Array = core.i64tShiftTnodes(tab, tn0, hole); // !unique
        const tab1: bigint[] = core.i64tDelSlot(tab, hole); // !unique
        return i64TtlDrain(tab1, tn1, w2, cmd, nowNs, nowMs, al_wrap((evicted + 1n)));
      }
    }
  }

  /** Complete an i64 TTL-mode put after any needed growth, reply Ok, and loop. */
  // local
  /** @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec */
  function i64TtlPutFinish(tab: bigint[], tn: Int32Array, w: bigint[], key: bigint, val: bigint, withTtl: boolean, expMs: bigint, from: Pid<EtsI64Reply>, ref: bigint): string {
    const tab1: bigint[] = core.i64tPutNoGrow(tab, key, val); // !unique
    const slot = core.i64tRet0(tab1);
    send(from, EtsI64ReplyOk(ref));
    if ((slot === -2n)) {
      const oldNid = core.i64tNid0(tab1);
      if (al_truthy(withTtl)) {
        const w1: bigint[] = wh.wheelSchedule(w, oldNid, -2n, expMs); // !unique
        const tab2: bigint[] = core.i64tSetNid0(tab1, wh.wheelRet0(w1)); // !unique
        return i64ShardLoopTtl(tab2, tn, w1);
      } else if ((oldNid >= 0n)) {
        const w1: bigint[] = wh.wheelCancel(w, oldNid); // !unique
        const tab2: bigint[] = core.i64tSetNid0(tab1, -1n); // !unique
        return i64ShardLoopTtl(tab2, tn, w1);
      } else {
        return i64ShardLoopTtl(tab1, tn, w);
      }
    } else if (al_truthy(withTtl)) {
      const oldNid = al_vec_ref(tn, slot);
      const w1: bigint[] = wh.wheelSchedule(w, oldNid, slot, expMs); // !unique
      const tn1: Int32Array = i32VecSet(tn, slot, wh.wheelRet0(w1)); // !unique
      return i64ShardLoopTtl(tab1, tn1, w1);
    } else if ((al_vec_ref(tn, slot) >= 0n)) {
      const oldNid = al_vec_ref(tn, slot);
      const w1: bigint[] = wh.wheelCancel(w, oldNid); // !unique
      const tn1: Int32Array = i32VecSet(tn, slot, -1n); // !unique
      return i64ShardLoopTtl(tab1, tn1, w1);
    } else {
      return i64ShardLoopTtl(tab1, tn, w);
    }
  }

  /** Put or put-ttl in i64 TTL mode with atomic capacity pre-check, 2x growth, and wheel/tnodes remap. */
  // local
  /** @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec */
  function i64TtlPut(tab: bigint[], tn: Int32Array, w: bigint[], key: bigint, val: bigint, withTtl: boolean, expMs: bigint, from: Pid<EtsI64Reply>, ref: bigint): string {
    const hit = core.i64tFindSlot(tab, key);
    const hasNid = ((hit === -2n) ? al_bool((core.i64tNid0(tab) >= 0n)) : ((hit >= 0n) ? al_bool((al_vec_ref(tn, hit) >= 0n)) : null));
    const needsGrow = ((!(key === 0n)) ? (al_truthy(core.i64tNeedsGrowP(tab)) ? al_bool((hit === -1n)) : null) : null);
    if (((al_truthy(withTtl) && (!al_truthy(hasNid)) && (!al_truthy(wh.wheelCanAllocP(w)))) ||
      (al_truthy(needsGrow) && (!al_truthy(core.i64tCanGrowP(tab)))))) {
      send(from, EtsI64ReplyErr(ref, sym("capacity")));
      return i64ShardLoopTtl(tab, tn, w);
    } else if (al_truthy(needsGrow)) {
      const ocap = core.i64tCap(tab);
      const ntab: bigint[] = core.i64tGrowCopy(tab); // !unique
      const ncap = core.i64tCap(ntab);
      const ntn: Int32Array = core.i64tRemapTnodes(tab, ntab, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
      const nw: bigint[] = core.i64tRemapWheel(tab, ntab, tn, w, 0n, ocap); // !unique
      return i64TtlPutFinish(ntab, ntn, nw, key, val, withTtl, expMs, from, ref);
    } else {
      return i64TtlPutFinish(tab, tn, w, key, val, withTtl, expMs, from, ref);
    }
  }

  /** Delete i64 key in TTL mode via backward-shift, cancelling any active TTL and shrinking if sparse. */
  // local
  /** @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec */
  function i64TtlDel(tab: bigint[], tn: Int32Array, w: bigint[], key: bigint, from: Pid<EtsI64Reply>, ref: bigint): string {
    const slot = core.i64tFindSlot(tab, key);
    send(from, EtsI64ReplyOk(ref));
    if ((slot === -1n)) {
      return i64ShardLoopTtl(tab, tn, w);
    } else if ((slot === -2n)) {
      const oldNid = core.i64tNid0(tab);
      if ((oldNid >= 0n)) {
        return i64TtlMaybeShrink(core.i64tDelZero(tab), tn, wh.wheelCancel(w, oldNid));
      } else {
        return i64TtlMaybeShrink(core.i64tDelZero(tab), tn, w);
      }
    } else {
      const oldNid = al_vec_ref(tn, slot);
      const w1: bigint[] = ((oldNid >= 0n) ? wh.wheelCancel(w, oldNid) : w); // !unique
      const tn0: Int32Array = i32VecSet(tn, slot, -1n); // !unique
      const w2: bigint[] = core.i64tShiftWheel(tab, tn0, w1, slot); // !unique
      const tn1: Int32Array = core.i64tShiftTnodes(tab, tn0, slot); // !unique
      const tab1: bigint[] = core.i64tDelSlot(tab, slot); // !unique
      return i64TtlMaybeShrink(tab1, tn1, w2);
    }
  }

  /** Atomically increment i64 counter in TTL mode with capacity pre-check, preserving any existing TTL. */
  // local
  /** @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec */
  function i64TtlIncr(tab: bigint[], tn: Int32Array, w: bigint[], key: bigint, delta: bigint, from: Pid<EtsI64Reply>, ref: bigint): string {
    const curOpt = core.i64tGet(tab, key);
    const nxt = core.etsI64CheckedAdd(((curOpt === null) ? 0n : curOpt), delta);
    const needsGrow = ((curOpt === null) ? ((!(key === 0n)) ? core.i64tNeedsGrowP(tab) : null) : null);
    if ((nxt === null)) {
      send(from, EtsI64ReplyErr(ref, sym("overflow")));
      return i64ShardLoopTtl(tab, tn, w);
    } else if ((al_truthy(needsGrow) && (!al_truthy(core.i64tCanGrowP(tab))))) {
      send(from, EtsI64ReplyErr(ref, sym("capacity")));
      return i64ShardLoopTtl(tab, tn, w);
    } else if (al_truthy(needsGrow)) {
      send(from, EtsI64ReplyInt(ref, nxt));
      const ocap = core.i64tCap(tab);
      const ntab: bigint[] = core.i64tGrowCopy(tab); // !unique
      const ncap = core.i64tCap(ntab);
      const ntn: Int32Array = core.i64tRemapTnodes(tab, ntab, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
      const nw: bigint[] = core.i64tRemapWheel(tab, ntab, tn, w, 0n, ocap); // !unique
      return i64ShardLoopTtl(core.i64tPutNoGrow(ntab, key, nxt), ntn, nw);
    } else {
      send(from, EtsI64ReplyInt(ref, nxt));
      return i64ShardLoopTtl(core.i64tPutNoGrow(tab, key, nxt), tn, w);
    }
  }

  /** Apply packed i64-vec batch in TTL mode (cancelling overwritten TTLs), then reply Ok. */
  // local
  /** @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec */
  function i64TtlPutMany(tab: bigint[], tn: Int32Array, w: bigint[], ks: bigint[], vs: bigint[], i: bigint, n: bigint, from: Pid<EtsI64Reply>, ref: bigint): string {
    if ((i >= n)) {
      send(from, EtsI64ReplyOk(ref));
      return i64ShardLoopTtl(tab, tn, w);
    } else {
      const k = al_vec_ref(ks, i);
      const v = al_vec_ref(vs, i);
      if (((!(k === 0n)) && al_truthy(core.i64tNeedsGrowP(tab)) && (core.i64tFindSlot(tab, k) < 0n))) {
        if ((!al_truthy(core.i64tCanGrowP(tab)))) {
          send(from, EtsI64ReplyErr(ref, sym("capacity")));
          return i64ShardLoopTtl(tab, tn, w);
        } else {
          const ocap = core.i64tCap(tab);
          const ntab: bigint[] = core.i64tGrowCopy(tab); // !unique
          const ncap = core.i64tCap(ntab);
          const ntn: Int32Array = core.i64tRemapTnodes(tab, ntab, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
          const nw: bigint[] = core.i64tRemapWheel(tab, ntab, tn, w, 0n, ocap); // !unique
          return i64TtlPutMany(ntab, ntn, nw, ks, vs, i, n, from, ref);
        }
      } else {
        const tab1: bigint[] = core.i64tPutNoGrow(tab, k, v); // !unique
        const slot = core.i64tRet0(tab1);
        if (((slot === -2n) && (core.i64tNid0(tab1) >= 0n))) {
          const nid = core.i64tNid0(tab1);
          const w1: bigint[] = wh.wheelCancel(w, nid); // !unique
          const tab2: bigint[] = core.i64tSetNid0(tab1, -1n); // !unique
          return i64TtlPutMany(tab2, tn, w1, ks, vs, al_wrap((i + 1n)), n, from, ref);
        } else if (((slot >= 0n) && (al_vec_ref(tn, slot) >= 0n))) {
          const nid = al_vec_ref(tn, slot);
          const w1: bigint[] = wh.wheelCancel(w, nid); // !unique
          const tn1: Int32Array = i32VecSet(tn, slot, -1n); // !unique
          return i64TtlPutMany(tab1, tn1, w1, ks, vs, al_wrap((i + 1n)), n, from, ref);
        } else {
          return i64TtlPutMany(tab1, tn, w, ks, vs, al_wrap((i + 1n)), n, from, ref);
        }
      }
    }
  }

  /** Compute remaining TTL in ms for an i64 key in TTL mode (>0 expiring, -1 persistent, -2 absent). */
  // local
  function i64TtlOf(tab: readonly bigint[], tn: Readonly<Int32Array>, w: readonly bigint[], key: bigint, nowMs: bigint): bigint {
    const slot = core.i64tFindSlot(tab, key);
    if ((slot === -1n)) {
      return -2n;
    } else {
      const nid = ((slot === -2n) ? core.i64tNid0(tab) : al_vec_ref(tn, slot));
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

  /** Dispatch one validated packed i64 shard command in TTL mode after due expirations have drained. */
  // local
  /** @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec */
  function i64TtlDispatch(tab: bigint[], tn: Int32Array, w: bigint[], cmd: EtsI64Cmd, nowNs: bigint, nowMs: bigint, evicted: bigint): string {
    const __xar_m = cmd;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64CmdPut")) {
      const key = __xar_m.key;
      const val = __xar_m.val;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(i64ExpiredWithP(dl, nowNs))) {
        return i64ShardLoopTtl(tab, tn, w);
      } else {
        return i64TtlPut(tab, tn, w, key, val, null, 0n, from, ref_2);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64CmdPutTtl")) {
      const key = __xar_m.key;
      const val = __xar_m.val;
      const ttlMs = __xar_m.ttlMs;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(i64ExpiredWithP(dl, nowNs))) {
        return i64ShardLoopTtl(tab, tn, w);
      } else if ((ttlMs <= 0n)) {
        return i64TtlDel(tab, tn, w, key, from, ref_2);
      } else {
        const nms = ((nowNs > 0n) ? nowMs : al_wrap(al_div(sysTimeNs(), 1000000n)));
        const w1: bigint[] = wh.wheelAdvance(w, nms); // !unique
        const wcur = wh.wheelCur(w1);
        const effMs = ((nms < wcur) ? wcur : nms);
        return i64TtlPut(tab, tn, w1, key, val, true, i64CalcExp(effMs, ttlMs), from, ref_2);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64CmdGet")) {
      const key = __xar_m.key;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(i64ExpiredWithP(dl, nowNs))) {
        null;
      } else {
        send(from, EtsI64ReplyVal(ref_2, core.i64tGet(tab, key)));
      }
      return i64ShardLoopTtl(tab, tn, w);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64CmdHas")) {
      const key = __xar_m.key;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(i64ExpiredWithP(dl, nowNs))) {
        null;
      } else {
        send(from, EtsI64ReplyBool(ref_2, core.i64tHas(tab, key)));
      }
      return i64ShardLoopTtl(tab, tn, w);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64CmdDel")) {
      const key = __xar_m.key;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(i64ExpiredWithP(dl, nowNs))) {
        return i64ShardLoopTtl(tab, tn, w);
      } else {
        return i64TtlDel(tab, tn, w, key, from, ref_2);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64CmdTtl")) {
      const key = __xar_m.key;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(i64ExpiredWithP(dl, nowNs))) {
        null;
      } else {
        const nms = ((nowNs > 0n) ? nowMs : al_wrap(al_div(sysTimeNs(), 1000000n)));
        send(from, EtsI64ReplyInt(ref_2, i64TtlOf(tab, tn, w, key, nms)));
      }
      return i64ShardLoopTtl(tab, tn, w);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64CmdIncr")) {
      const key = __xar_m.key;
      const delta = __xar_m.delta;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(i64ExpiredWithP(dl, nowNs))) {
        return i64ShardLoopTtl(tab, tn, w);
      } else {
        return i64TtlIncr(tab, tn, w, key, delta, from, ref_2);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64CmdSize")) {
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(i64ExpiredWithP(dl, nowNs))) {
        null;
      } else {
        send(from, EtsI64ReplyInt(ref_2, core.i64tSize(tab)));
      }
      return i64ShardLoopTtl(tab, tn, w);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64CmdExpireNow")) {
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(i64ExpiredWithP(dl, nowNs))) {
        null;
      } else {
        send(from, EtsI64ReplyInt(ref_2, evicted));
      }
      return i64ShardLoopTtl(tab, tn, w);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64CmdPutMany")) {
      const ks = __xar_m.ks;
      const vs = __xar_m.vs;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(i64ExpiredWithP(dl, nowNs))) {
        return i64ShardLoopTtl(tab, tn, w);
      } else {
        return i64TtlPutMany(tab, tn, w, ks, vs, 0n, al_len(ks), from, ref_2);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64CmdGetMany")) {
      const ks = __xar_m.ks;
      const from = __xar_m.replyTo;
      const ref_2 = __xar_m.ref;
      const dl = __xar_m.deadline;
      if (al_truthy(i64ExpiredWithP(dl, nowNs))) {
        null;
      } else {
        const kn = al_len(ks);
        const hits = i64CountHits(tab, ks, 0n, kn, 0n);
        const fks = i64FillFkeys(tab, ks, 0n, kn, new Array(al_idx(hits)).fill(0n), 0n);
        const fvs = i64FillFvals(tab, fks, 0n, hits, new Array(al_idx(hits)).fill(0n));
        send(from, EtsI64ReplyMany(ref_2, fks, fvs));
      }
      return i64ShardLoopTtl(tab, tn, w);
    }
    return i64ShardLoopTtl(tab, tn, w);
  }

  /** TTL-mode packed i64 shard TCO loop; advances the O(1) wheel whenever live TTLs exist. */
  // local
  /** @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec */
  function i64ShardLoopTtl(tab: bigint[], tn: Int32Array, w: bigint[]): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "EtsI64CmdStop")) {
      return sym("stopped");
    }
    const cmd = __xar_msg;
    if ((wh.wheelLive(w) > 0n)) {
      const nowNs = sysTimeNs();
      const nowMs = al_wrap(al_div(nowNs, 1000000n));
      const w1: bigint[] = wh.wheelAdvance(w, nowMs); // !unique
      if ((wh.wheelExpCnt(w1) > 0n)) {
        return i64TtlDrain(tab, tn, w1, cmd, nowNs, nowMs, 0n);
      } else {
        return i64TtlDispatch(tab, tn, w1, cmd, nowNs, nowMs, 0n);
      }
    } else {
      return i64TtlDispatch(tab, tn, w, cmd, 0n, 0n, 0n);
    }
  }

  /** Spawn keyed packed i64 shard actors into a flat vector. */
  // local
  /** @caps (!io !actors) @unique sv: (!vec (pid etsi64cmd)) */
  function i64SpawnShards(i: bigint, n: bigint, cap: bigint, sseed: bigint, sv: readonly Pid<EtsI64Cmd>[]): readonly Pid<EtsI64Cmd>[] {
    if ((i >= n)) {
      return sv;
    } else {
      const p: Pid<EtsI64Cmd> = spawn(
        (() => {
          return i64ShardLoopFast(core.i64tNewSeeded(cap, sseed));
        }),
        null
      );
      return i64SpawnShards(al_wrap((i + 1n)), n, cap, sseed, vecSet(sv, i, p));
    }
  }

  /** Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity. */
  /** @caps (!io !actors) */
  export function etsI64NewCap(nShards: bigint, initShardCap: bigint): EtsI64Table {
    const n = ((nShards < 1n) ? 1n : nShards);
    const cap = core.etsPow2Cap(initShardCap, 8388608n);
    const seed = i64FreshSeed();
    const sseed = core.splitmix61Seeded(seed, 712545724962285505n);
    const p0: Pid<EtsI64Cmd> = spawn(
      (() => {
        return i64ShardLoopFast(core.i64tNewSeeded(cap, sseed));
      }),
      null
    );
    const sv = i64SpawnShards(1n, n, cap, sseed, new Array(al_idx(n)).fill(p0));
    return makeEtsi64table(sv, n, seed);
  }

  /** Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard. */
  /** @caps (!io !actors) */
  export function etsI64New(nShards: bigint): EtsI64Table {
    return etsI64NewCap(nShards, 16n);
  }

  /** Route an i64 key to its shard actor pid in O(1) via keyed SplitMix61 + Lemire fastrange. */
  // local
  function i64ShardFor(tbl: EtsI64Table, key: bigint): Pid<EtsI64Cmd> {
    return al_vec_ref(etsi64tableShards(tbl), core.etsShardIdxI64Seeded(key, etsi64tableNShards(tbl), etsi64tableSeed(tbl)));
  }

  /** Clamp one liveness-probe receive slice against remaining deadline ms. */
  // local
  function i64SliceMs(rem: bigint, slice: bigint): bigint {
    if ((rem <= 0n)) {
      return 0n;
    } else if ((rem < slice)) {
      return rem;
    } else {
      return slice;
    }
  }

  /** Await EtsI64ReplyOk matching ref from sh, discarding stale replies and fast-failing if sh exits. */
  // local
  /** @caps (!io !actors) */
  function i64AwaitOk(sh: Pid<EtsI64Cmd>, ref: bigint, dl: bigint, slice: bigint, waitMs: bigint): boolean {
    const __xar_msg = recvTimeout(waitMs); // recv-match
    if (__xar_msg === null) {
      if ((slice <= 0n)) {
        return null;
      } else {
        const rem = i64BatchWait(dl);
        if ((rem <= 0n)) {
          return null;
        } else if (al_truthy(__acr_rt_pid_alive(sh))) {
          const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
          return i64AwaitOk(sh, ref, dl, ns, i64SliceMs(rem, ns));
        } else {
          return i64AwaitOk(sh, ref, dl, 0n, 0n);
        }
      }
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return true;
        } else {
          return i64AwaitOk(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitOk(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitOk(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyInt")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitOk(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitOk(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitOk(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      return null;
    }
  }

  /** Await EtsI64ReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits. */
  // local
  /** @caps (!io !actors) */
  function i64AwaitVal(sh: Pid<EtsI64Cmd>, ref: bigint, dl: bigint, slice: bigint, waitMs: bigint): bigint | null {
    const __xar_msg = recvTimeout(waitMs); // recv-match
    if (__xar_msg === null) {
      if ((slice <= 0n)) {
        return null;
      } else {
        const rem = i64BatchWait(dl);
        if ((rem <= 0n)) {
          return null;
        } else if (al_truthy(__acr_rt_pid_alive(sh))) {
          const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
          return i64AwaitVal(sh, ref, dl, ns, i64SliceMs(rem, ns));
        } else {
          return i64AwaitVal(sh, ref, dl, 0n, 0n);
        }
      }
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyVal")) {
        const r2 = __xar_m.ref;
        const val = __xar_m.val;
        if ((r2 === ref)) {
          return val;
        } else {
          return i64AwaitVal(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitVal(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitVal(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyInt")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitVal(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitVal(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitVal(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      return null;
    }
  }

  /** Await EtsI64ReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits. */
  // local
  /** @caps (!io !actors) */
  function i64AwaitBool(sh: Pid<EtsI64Cmd>, ref: bigint, dl: bigint, slice: bigint, waitMs: bigint): boolean {
    const __xar_msg = recvTimeout(waitMs); // recv-match
    if (__xar_msg === null) {
      if ((slice <= 0n)) {
        return null;
      } else {
        const rem = i64BatchWait(dl);
        if ((rem <= 0n)) {
          return null;
        } else if (al_truthy(__acr_rt_pid_alive(sh))) {
          const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
          return i64AwaitBool(sh, ref, dl, ns, i64SliceMs(rem, ns));
        } else {
          return i64AwaitBool(sh, ref, dl, 0n, 0n);
        }
      }
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyBool")) {
        const r2 = __xar_m.ref;
        const flag = __xar_m.flag;
        if ((r2 === ref)) {
          return flag;
        } else {
          return i64AwaitBool(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitBool(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitBool(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyInt")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitBool(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitBool(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitBool(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      return null;
    }
  }

  /** Await EtsI64ReplyInt (or EtsI64ReplyErr -> nil) matching ref from sh, fast-failing if sh exits. */
  // local
  /** @caps (!io !actors) */
  function i64AwaitInt(sh: Pid<EtsI64Cmd>, ref: bigint, dl: bigint, slice: bigint, waitMs: bigint): bigint | null {
    const __xar_msg = recvTimeout(waitMs); // recv-match
    if (__xar_msg === null) {
      if ((slice <= 0n)) {
        return null;
      } else {
        const rem = i64BatchWait(dl);
        if ((rem <= 0n)) {
          return null;
        } else if (al_truthy(__acr_rt_pid_alive(sh))) {
          const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
          return i64AwaitInt(sh, ref, dl, ns, i64SliceMs(rem, ns));
        } else {
          return i64AwaitInt(sh, ref, dl, 0n, 0n);
        }
      }
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyInt")) {
        const r2 = __xar_m.ref;
        const num = __xar_m.num;
        if ((r2 === ref)) {
          return num;
        } else {
          return i64AwaitInt(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitInt(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitInt(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitInt(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitInt(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return i64AwaitInt(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice));
        }
      }
      return null;
    }
  }

  /** Insert or update a persistent i64 key-value pair (cancels any prior TTL). */
  /** @caps (!io !actors) */
  export function etsI64Put(tbl: EtsI64Table, key: bigint, val: bigint): boolean {
    const sh = i64ShardFor(tbl, key);
    if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
      return null;
    } else {
      const me: Pid<EtsI64Reply> = self();
      const ref_2 = i64FreshRef();
      const dl = i64Deadline();
      send(sh, EtsI64CmdPut(key, val, me, ref_2, dl));
      return i64AwaitOk(sh, ref_2, dl, 25n, 25n);
    }
  }

  /** Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes). */
  /** @caps (!io !actors) */
  export function etsI64PutTtl(tbl: EtsI64Table, key: bigint, val: bigint, ttlMs: bigint): boolean {
    const sh = i64ShardFor(tbl, key);
    if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
      return null;
    } else {
      const me: Pid<EtsI64Reply> = self();
      const ref_2 = i64FreshRef();
      const dl = i64Deadline();
      send(sh, EtsI64CmdPutTtl(key, val, ttlMs, me, ref_2, dl));
      return i64AwaitOk(sh, ref_2, dl, 25n, 25n);
    }
  }

  /** Retrieve the i64 value for key, or nil if absent, expired, or dead shard. */
  /** @caps (!io !actors) */
  export function etsI64Get(tbl: EtsI64Table, key: bigint): bigint | null {
    const sh = i64ShardFor(tbl, key);
    if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
      return null;
    } else {
      const me: Pid<EtsI64Reply> = self();
      const ref_2 = i64FreshRef();
      const dl = i64Deadline();
      send(sh, EtsI64CmdGet(key, me, ref_2, dl));
      return i64AwaitVal(sh, ref_2, dl, 25n, 25n);
    }
  }

  /** Check whether a live i64 key exists in the packed table. */
  /** @caps (!io !actors) */
  export function etsI64Has(tbl: EtsI64Table, key: bigint): boolean {
    const sh = i64ShardFor(tbl, key);
    if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
      return null;
    } else {
      const me: Pid<EtsI64Reply> = self();
      const ref_2 = i64FreshRef();
      const dl = i64Deadline();
      send(sh, EtsI64CmdHas(key, me, ref_2, dl));
      return i64AwaitBool(sh, ref_2, dl, 25n, 25n);
    }
  }

  /** Delete an i64 key via backward-shift deletion. */
  /** @caps (!io !actors) */
  export function etsI64Del(tbl: EtsI64Table, key: bigint): boolean {
    const sh = i64ShardFor(tbl, key);
    if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
      return null;
    } else {
      const me: Pid<EtsI64Reply> = self();
      const ref_2 = i64FreshRef();
      const dl = i64Deadline();
      send(sh, EtsI64CmdDel(key, me, ref_2, dl));
      return i64AwaitOk(sh, ref_2, dl, 25n, 25n);
    }
  }

  /** Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead). */
  /** @caps (!io !actors) */
  export function etsI64Ttl(tbl: EtsI64Table, key: bigint): bigint {
    const sh = i64ShardFor(tbl, key);
    if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
      return -2n;
    } else {
      const me: Pid<EtsI64Reply> = self();
      const ref_2 = i64FreshRef();
      const dl = i64Deadline();
      const _s = send(sh, EtsI64CmdTtl(key, me, ref_2, dl));
      const res = i64AwaitInt(sh, ref_2, dl, 25n, 25n);
      if ((res === null)) {
        return -2n;
      } else {
        return res;
      }
    }
  }

  /** Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout. */
  /** @caps (!io !actors) */
  export function etsI64Incr(tbl: EtsI64Table, key: bigint, delta: bigint): bigint | null {
    const sh = i64ShardFor(tbl, key);
    if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
      return null;
    } else {
      const me: Pid<EtsI64Reply> = self();
      const ref_2 = i64FreshRef();
      const dl = i64Deadline();
      send(sh, EtsI64CmdIncr(key, delta, me, ref_2, dl));
      return i64AwaitInt(sh, ref_2, dl, 25n, 25n);
    }
  }

  /** Compute keyed shard index for each key in O(N) into sids[i]. */
  // local
  /** @unique sids: !i32-vec */
  function i64AssignSids(ks: bigint[], i: bigint, n: bigint, ns: bigint, seed: bigint, sids: Int32Array): Int32Array {
    if ((i >= n)) {
      return sids;
    } else {
      return i64AssignSids(ks, al_wrap((i + 1n)), n, ns, seed, i32VecSet(sids, i, core.etsShardIdxI64Seeded(al_vec_ref(ks, i), ns, seed)));
    }
  }

  /** Tally per-shard counts from precomputed sids in O(N). */
  // local
  /** @unique cnts: !i32-vec */
  function i64TallySids(sids: Int32Array, i: bigint, n: bigint, cnts: Int32Array): Int32Array {
    if ((i >= n)) {
      return cnts;
    } else {
      const s = al_vec_ref(sids, i);
      const c = al_vec_ref(cnts, s);
      return i64TallySids(sids, al_wrap((i + 1n)), n, i32VecSet(cnts, s, al_wrap((c + 1n))));
    }
  }

  /** Compute exclusive prefix sums of cnts[0..ns) into offs[0..ns] in O(ns). */
  // local
  /** @unique offs: !i32-vec */
  function i64PrefixSums(cnts: Int32Array, i: bigint, ns: bigint, acc: bigint, offs: Int32Array): Int32Array {
    if ((i >= ns)) {
      return i32VecSet(offs, ns, acc);
    } else {
      return i64PrefixSums(cnts, al_wrap((i + 1n)), ns, al_wrap((acc + al_vec_ref(cnts, i))), i32VecSet(offs, i, acc));
    }
  }

  /** Compute write destination index for each input slot in O(N) into pos[0..n) preserving input order. */
  // local
  /** @unique cur: !i32-vec, pos: !i32-vec */
  function i64PlanPos(sids: Int32Array, i: bigint, n: bigint, cur: Int32Array, pos: Int32Array): Int32Array {
    if ((i >= n)) {
      return pos;
    } else {
      const s = al_vec_ref(sids, i);
      const p = al_vec_ref(cur, s);
      return i64PlanPos(sids, al_wrap((i + 1n)), n, i32VecSet(cur, s, al_wrap((p + 1n))), i32VecSet(pos, i, p));
    }
  }

  /** Scatter src i64-vec into dst according to precomputed destination positions pos in O(N). */
  // local
  /** @unique dst: !i64-vec */
  function i64ScatterVec(src: bigint[], pos: Int32Array, i: bigint, n: bigint, dst: bigint[]): bigint[] {
    if ((i >= n)) {
      return dst;
    } else {
      return i64ScatterVec(src, pos, al_wrap((i + 1n)), n, i64VecSet(dst, al_vec_ref(pos, i), al_vec_ref(src, i)));
    }
  }

  /** Send one shard's [lo..hi) range as <= 65536-lane put-many chunks to stay under ACR message caps. */
  // local
  /** @caps !actors */
  function i64SendPutRange(sh: Pid<EtsI64Cmd>, pks: bigint[], pvs: bigint[], lo: bigint, hi: bigint, me: Pid<EtsI64Reply>, ref: bigint, dl: bigint, sent: bigint): bigint {
    if ((lo >= hi)) {
      return sent;
    } else {
      const end = ((al_wrap((hi - lo)) > 65536n) ? al_wrap((lo + 65536n)) : hi);
      send(sh, EtsI64CmdPutMany(alVecSub(pks, lo, end), alVecSub(pvs, lo, end), me, ref, dl));
      return i64SendPutRange(sh, pks, pvs, end, hi, me, ref, dl, al_wrap((sent + 1n)));
    }
  }

  /** Send packed put-many slices from pre-partitioned flat buffers; returns sent count or -1 if dead. */
  // local
  /** @caps !actors */
  function i64SendPutSlices(svec: readonly Pid<EtsI64Cmd>[], pks: bigint[], pvs: bigint[], offs: Int32Array, sid: bigint, ns: bigint, me: Pid<EtsI64Reply>, ref: bigint, dl: bigint, sent: bigint): bigint {
    if ((sid >= ns)) {
      return sent;
    } else {
      const lo = al_vec_ref(offs, sid);
      const hi = al_vec_ref(offs, al_wrap((sid + 1n)));
      if ((lo >= hi)) {
        return i64SendPutSlices(svec, pks, pvs, offs, al_wrap((sid + 1n)), ns, me, ref, dl, sent);
      } else {
        const sh = al_vec_ref(svec, sid);
        if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
          return -1n;
        } else {
          const s1 = i64SendPutRange(sh, pks, pvs, lo, hi, me, ref, dl, sent);
          return i64SendPutSlices(svec, pks, pvs, offs, al_wrap((sid + 1n)), ns, me, ref, dl, s1);
        }
      }
    }
  }

  /** Await n EtsI64ReplyOk acknowledgements from a batch put. */
  // local
  /** @caps (!io !actors) */
  function i64AwaitWrites(n: bigint, ref: bigint, dl: bigint): boolean {
    if ((n <= 0n)) {
      return true;
    } else {
      const __xar_msg = recvTimeout(i64BatchWait(dl)); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyOk")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return i64AwaitWrites(al_wrap((n - 1n)), ref, dl);
          } else {
            return i64AwaitWrites(n, ref, dl);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyVal")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return i64AwaitWrites(n, ref, dl);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyBool")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return i64AwaitWrites(n, ref, dl);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyInt")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return i64AwaitWrites(n, ref, dl);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyMany")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return i64AwaitWrites(n, ref, dl);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyErr")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return i64AwaitWrites(n, ref, dl);
          }
        }
        return null;
      }
    }
  }

  /** Write packed i64-vec (keys, vals) across shards in parallel via O(N) scatter; failure may leave partial writes. */
  /** @caps (!io !actors) */
  export function etsI64PutMany(tbl: EtsI64Table, keys: bigint[], vals: bigint[]): boolean {
    const n = al_len(keys);
    if ((!(n === al_len(vals)))) {
      return null;
    } else if ((n === 0n)) {
      return true;
    } else {
      const ns = etsi64tableNShards(tbl);
      const svec = etsi64tableShards(tbl);
      const me: Pid<EtsI64Reply> = self();
      const ref_2 = i64FreshRef();
      const dl = i64Deadline();
      if ((ns === 1n)) {
        const sh = al_vec_ref(svec, 0n);
        if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
          return null;
        } else {
          const sent = (
            (n <= 65536n)
              ? (() => {
                send(sh, EtsI64CmdPutMany(keys, vals, me, ref_2, dl));
                return 1n;
              })()
              : i64SendPutRange(sh, keys, vals, 0n, n, me, ref_2, dl, 0n)
          );
          return i64AwaitWrites(sent, ref_2, dl);
        }
      } else {
        const sids = i64AssignSids(keys, 0n, n, ns, etsi64tableSeed(tbl), new Int32Array(al_idx(n)).fill(Number(0n)));
        const cnts = i64TallySids(sids, 0n, n, new Int32Array(al_idx(ns)).fill(Number(0n)));
        const offs = i64PrefixSums(cnts, 0n, ns, 0n, new Int32Array(al_idx(al_wrap((ns + 1n)))).fill(Number(0n)));
        const pos = i64PlanPos(sids, 0n, n, alVecSub(offs, 0n, ns), new Int32Array(al_idx(n)).fill(Number(0n)));
        const pks = i64ScatterVec(keys, pos, 0n, n, new Array(al_idx(n)).fill(0n));
        const pvs = i64ScatterVec(vals, pos, 0n, n, new Array(al_idx(n)).fill(0n));
        const sent = i64SendPutSlices(svec, pks, pvs, offs, 0n, ns, me, ref_2, dl, 0n);
        if ((sent < 0n)) {
          return null;
        } else {
          return i64AwaitWrites(sent, ref_2, dl);
        }
      }
    }
  }

  /** Send one shard's [lo..hi) range as <= 65536-lane get-many chunks to stay under ACR message caps. */
  // local
  /** @caps !actors */
  function i64SendGetRange(sh: Pid<EtsI64Cmd>, pks: bigint[], lo: bigint, hi: bigint, me: Pid<EtsI64Reply>, ref: bigint, dl: bigint, sent: bigint): bigint {
    if ((lo >= hi)) {
      return sent;
    } else {
      const end = ((al_wrap((hi - lo)) > 65536n) ? al_wrap((lo + 65536n)) : hi);
      send(sh, EtsI64CmdGetMany(alVecSub(pks, lo, end), me, ref, dl));
      return i64SendGetRange(sh, pks, end, hi, me, ref, dl, al_wrap((sent + 1n)));
    }
  }

  /** Send packed get-many slices from pre-partitioned flat buffer; returns sent count or -1 if dead. */
  // local
  /** @caps !actors */
  function i64SendGetSlices(svec: readonly Pid<EtsI64Cmd>[], pks: bigint[], offs: Int32Array, sid: bigint, ns: bigint, me: Pid<EtsI64Reply>, ref: bigint, dl: bigint, sent: bigint): bigint {
    if ((sid >= ns)) {
      return sent;
    } else {
      const lo = al_vec_ref(offs, sid);
      const hi = al_vec_ref(offs, al_wrap((sid + 1n)));
      if ((lo >= hi)) {
        return i64SendGetSlices(svec, pks, offs, al_wrap((sid + 1n)), ns, me, ref, dl, sent);
      } else {
        const sh = al_vec_ref(svec, sid);
        if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
          return -1n;
        } else {
          const s1 = i64SendGetRange(sh, pks, lo, hi, me, ref, dl, sent);
          return i64SendGetSlices(svec, pks, offs, al_wrap((sid + 1n)), ns, me, ref, dl, s1);
        }
      }
    }
  }

  /** Copy all lanes of src into dst starting at off. */
  // local
  /** @unique dst: !i64-vec, -> !i64-vec */
  function i64Blit(src: bigint[], i: bigint, n: bigint, dst: bigint[], off: bigint): bigint[] {
    if ((i >= n)) {
      return dst;
    } else {
      return i64Blit(src, al_wrap((i + 1n)), n, i64VecSet(dst, al_wrap((off + i)), al_vec_ref(src, i)), off);
    }
  }

  /** Concatenate a list of packed i64-vec chunks into one flat i64-vec. */
  // local
  /** @unique dst: !i64-vec */
  function i64ConcatChunks(chunks: readonly bigint[][], dst: bigint[], off: bigint): bigint[] {
    if ((chunks === null)) {
      return dst;
    } else {
      const c = head(chunks);
      const cn = al_len(c);
      return i64ConcatChunks(tail(chunks), i64Blit(c, 0n, cn, dst, off), al_wrap((off + cn)));
    }
  }

  /** Await n EtsI64ReplyMany chunks and merge into (found-keys . found-vals). */
  // local
  /** @caps (!io !actors) */
  function i64AwaitReads(n: bigint, ref: bigint, dl: bigint, kcs: readonly bigint[][], vcs: readonly bigint[][], tot: bigint): [bigint[], bigint[]] | null {
    if ((n <= 0n)) {
      return cons(
        i64ConcatChunks(kcs, new Array(al_idx(tot)).fill(0n), 0n),
        i64ConcatChunks(vcs, new Array(al_idx(tot)).fill(0n), 0n)
      );
    } else {
      const __xar_msg = recvTimeout(i64BatchWait(dl)); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyMany")) {
          const r2 = __xar_m.ref;
          const fks = __xar_m.ks;
          const fvs = __xar_m.vs;
          if ((r2 === ref)) {
            return i64AwaitReads(al_wrap((n - 1n)), ref, dl, cons(fks, kcs), cons(fvs, vcs), al_wrap((tot + al_len(fks))));
          } else {
            return i64AwaitReads(n, ref, dl, kcs, vcs, tot);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyOk")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return i64AwaitReads(n, ref, dl, kcs, vcs, tot);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyVal")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return i64AwaitReads(n, ref, dl, kcs, vcs, tot);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyBool")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return i64AwaitReads(n, ref, dl, kcs, vcs, tot);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyInt")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return i64AwaitReads(n, ref, dl, kcs, vcs, tot);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyErr")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return null;
          } else {
            return i64AwaitReads(n, ref, dl, kcs, vcs, tot);
          }
        }
        return null;
      }
    }
  }

  /** Read packed i64-vec keys across shards in parallel via O(N) scatter, returning (found-keys . found-vals). */
  /** @caps (!io !actors) */
  export function etsI64GetMany(tbl: EtsI64Table, keys: bigint[]): [bigint[], bigint[]] | null {
    const n = al_len(keys);
    if ((n === 0n)) {
      return cons(new Array(al_idx(0n)).fill(0n), new Array(al_idx(0n)).fill(0n));
    } else {
      const ns = etsi64tableNShards(tbl);
      const svec = etsi64tableShards(tbl);
      const me: Pid<EtsI64Reply> = self();
      const ref_2 = i64FreshRef();
      const dl = i64Deadline();
      if ((ns === 1n)) {
        const sh = al_vec_ref(svec, 0n);
        if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
          return null;
        } else {
          const sent = (
            (n <= 65536n)
              ? (() => {
                send(sh, EtsI64CmdGetMany(keys, me, ref_2, dl));
                return 1n;
              })()
              : i64SendGetRange(sh, keys, 0n, n, me, ref_2, dl, 0n)
          );
          return i64AwaitReads(sent, ref_2, dl, null, null, 0n);
        }
      } else {
        const sids = i64AssignSids(keys, 0n, n, ns, etsi64tableSeed(tbl), new Int32Array(al_idx(n)).fill(Number(0n)));
        const cnts = i64TallySids(sids, 0n, n, new Int32Array(al_idx(ns)).fill(Number(0n)));
        const offs = i64PrefixSums(cnts, 0n, ns, 0n, new Int32Array(al_idx(al_wrap((ns + 1n)))).fill(Number(0n)));
        const pos = i64PlanPos(sids, 0n, n, alVecSub(offs, 0n, ns), new Int32Array(al_idx(n)).fill(Number(0n)));
        const pks = i64ScatterVec(keys, pos, 0n, n, new Array(al_idx(n)).fill(0n));
        const sent = i64SendGetSlices(svec, pks, offs, 0n, ns, me, ref_2, dl, 0n);
        if ((sent < 0n)) {
          return null;
        } else {
          return i64AwaitReads(sent, ref_2, dl, null, null, 0n);
        }
      }
    }
  }

  /** Fan out an integer query (kind 0 = size, 1 = expire-now) across all live i64 shards. */
  // local
  /** @caps !actors */
  function i64FanoutInt(svec: readonly Pid<EtsI64Cmd>[], i: bigint, n: bigint, kind: bigint, me: Pid<EtsI64Reply>, ref: bigint, dl: bigint, sent: bigint): bigint {
    if ((i >= n)) {
      return sent;
    } else {
      const sh = al_vec_ref(svec, i);
      if ((!al_truthy(__acr_rt_pid_alive(sh)))) {
        return i64FanoutInt(svec, al_wrap((i + 1n)), n, kind, me, ref, dl, sent);
      } else {
        send(sh, ((kind === 0n) ? EtsI64CmdSize(me, ref, dl) : EtsI64CmdExpireNow(me, ref, dl)));
        return i64FanoutInt(svec, al_wrap((i + 1n)), n, kind, me, ref, dl, al_wrap((sent + 1n)));
      }
    }
  }

  /** Collect and sum n EtsI64ReplyInt responses. */
  // local
  /** @caps (!io !actors) */
  function i64AwaitSum(n: bigint, ref: bigint, dl: bigint, acc: bigint): bigint {
    if ((n <= 0n)) {
      return acc;
    } else {
      const __xar_msg = recvTimeout(i64BatchWait(dl)); // recv-match
      if (__xar_msg === null) {
        return acc;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyInt")) {
          const r2 = __xar_m.ref;
          const val = __xar_m.num;
          if ((r2 === ref)) {
            return i64AwaitSum(al_wrap((n - 1n)), ref, dl, al_wrap((acc + val)));
          } else {
            return i64AwaitSum(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyOk")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return i64AwaitSum(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyVal")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return i64AwaitSum(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyBool")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return i64AwaitSum(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyMany")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return i64AwaitSum(n, ref, dl, acc);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "EtsI64ReplyErr")) {
          const r2 = __xar_m.ref;
          if ((r2 === ref)) {
            return acc;
          } else {
            return i64AwaitSum(n, ref, dl, acc);
          }
        }
        return null;
      }
    }
  }

  /** Return the total number of live entries across all packed i64 shards via 1-RTT parallel fan-out. */
  /** @caps (!io !actors) */
  export function etsI64Size(tbl: EtsI64Table): bigint {
    const me: Pid<EtsI64Reply> = self();
    const ref_2 = i64FreshRef();
    const dl = i64Deadline();
    const sent = i64FanoutInt(etsi64tableShards(tbl), 0n, etsi64tableNShards(tbl), 0n, me, ref_2, dl, 0n);
    if ((sent <= 0n)) {
      return 0n;
    } else {
      return i64AwaitSum(sent, ref_2, dl, 0n);
    }
  }

  /** Advance every live i64 shard's timing wheel to now and return total expired entries evicted. */
  /** @caps (!io !actors) */
  export function etsI64ExpireNow(tbl: EtsI64Table): bigint {
    const me: Pid<EtsI64Reply> = self();
    const ref_2 = i64FreshRef();
    const dl = i64Deadline();
    const sent = i64FanoutInt(etsi64tableShards(tbl), 0n, etsi64tableNShards(tbl), 1n, me, ref_2, dl, 0n);
    if ((sent <= 0n)) {
      return 0n;
    } else {
      return i64AwaitSum(sent, ref_2, dl, 0n);
    }
  }

  /** Send stop signal to each packed i64 shard actor. */
  // local
  /** @caps !actors */
  function i64StopVec(svec: readonly Pid<EtsI64Cmd>[], i: bigint, n: bigint): boolean {
    if ((i >= n)) {
      return true;
    } else {
      send(al_vec_ref(svec, i), EtsI64CmdStop());
      return i64StopVec(svec, al_wrap((i + 1n)), n);
    }
  }

  /** Delete the entire packed i64 ETS table by stopping every shard actor asynchronously. */
  /** @caps !actors */
  export function etsI64DeleteTable(tbl: EtsI64Table): boolean {
    return i64StopVec(etsi64tableShards(tbl), 0n, etsi64tableNShards(tbl));
  }

  /** Self-check: stale EtsI64Reply* messages are discarded inline while unrelated messages stay queued. */
  /** @caps (!io !actors) */
  export function i64SelfCheckStale(): boolean {
    const meI: Pid<EtsI64Reply> = self();
    const meT: Pid<string> = self();
    const it = etsI64New(2n);
    etsI64Put(it, 7n, 777n);
    send(meT, sym("keep-i64"));
    send(meI, EtsI64ReplyVal(3n, 999n));
    const g = al_equal(etsI64Get(it, 7n), 777n);
    const kept = (() => {
      const __xar_msg = recvTimeout(500n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m === sym("keep-i64"))) {
          return true;
        }
        return null;
      }
    })();
    etsI64DeleteTable(it);
    return (al_truthy(g) ? kept : null);
  }

}

