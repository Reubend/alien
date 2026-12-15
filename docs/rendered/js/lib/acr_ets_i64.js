// [Alien pure view (js) | 65 fns, 3 structs | 47 effectful]
// effects: spawn=2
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

// module acr_ets_i64

// export: etsi64table, etsi64cmd, etsi64reply, ets-i64-new, ets-i64-new-cap, ets-i64-put, ets-i64-put-ttl, ets-i64-get, ets-i64-has, ets-i64-del, ets-i64-ttl, ets-i64-incr, ets-i64-put-many, ets-i64-get-many, ets-i64-size, ets-i64-expire-now, ets-i64-delete-table, i64-self-check-stale

// import acr_ref as ref

// import acr_ets_core as core

// import acr_ets_wheel as wh

/** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_ets_i64____acr_rt_pid_alive(p) {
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
function acr_ets_i64__i64FreshRef() {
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
function acr_ets_i64__i64SeedMap(i, m) {
  if ((i >= 32n)) {
    return m;
  } else {
    return acr_ets_i64__i64SeedMap(al_wrap((i + 1n)), mapPut(m, i, i));
  }
}

/** Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors. */
// local
/** @caps (!io !actors) @returns {bigint} */
function acr_ets_i64__i64FreshSeed() {
  const perm = al_map_fold(((acc, k, _v) => {
    return (al_wrap((al_wrap((acc * 1105712113983612345n)) + al_wrap((k + 31n)))) & 1152921504606846975n);
  }), 17n, acr_ets_i64__i64SeedMap(0n, new Map()));
  const d = sha256((bytesU64(perm) + bytesU64(sysTimeNs()) + bytesU64(acr_ets_i64__i64FreshRef())));
  const s = ((bytesU56At(d, 0n) | al_wrap(((al_at(d, 7n) & 15n) << 56n))) & 1152921504606846975n);
  if ((s === 0n)) {
    return 712545724962285505n;
  } else {
    return s;
  }
}

/** Reply messages sent from a packed i64 ETS shard actor back to the calling actor. */
/** @typedef {{ tag: "AcrEtsI64__EtsI64ReplyOk", ref: bigint } | { tag: "AcrEtsI64__EtsI64ReplyVal", ref: bigint, val: (bigint | null) } | { tag: "AcrEtsI64__EtsI64ReplyBool", ref: bigint, flag: boolean } | { tag: "AcrEtsI64__EtsI64ReplyInt", ref: bigint, num: bigint } | { tag: "AcrEtsI64__EtsI64ReplyMany", ref: bigint, ks: bigint[], vs: bigint[] } | { tag: "AcrEtsI64__EtsI64ReplyErr", ref: bigint, reason: string }} AcrEtsI64__EtsI64Reply */
/** @param {bigint} ref @returns {AcrEtsI64__EtsI64Reply} */
function AcrEtsI64__EtsI64ReplyOk(ref) { return { tag: "AcrEtsI64__EtsI64ReplyOk", ref }; }
/** @param {bigint} ref @param {(bigint | null)} val @returns {AcrEtsI64__EtsI64Reply} */
function AcrEtsI64__EtsI64ReplyVal(ref, val) { return { tag: "AcrEtsI64__EtsI64ReplyVal", ref, val }; }
/** @param {bigint} ref @param {boolean} flag @returns {AcrEtsI64__EtsI64Reply} */
function AcrEtsI64__EtsI64ReplyBool(ref, flag) { return { tag: "AcrEtsI64__EtsI64ReplyBool", ref, flag }; }
/** @param {bigint} ref @param {bigint} num @returns {AcrEtsI64__EtsI64Reply} */
function AcrEtsI64__EtsI64ReplyInt(ref, num) { return { tag: "AcrEtsI64__EtsI64ReplyInt", ref, num }; }
/** @param {bigint} ref @param {bigint[]} ks @param {bigint[]} vs @returns {AcrEtsI64__EtsI64Reply} */
function AcrEtsI64__EtsI64ReplyMany(ref, ks, vs) { return { tag: "AcrEtsI64__EtsI64ReplyMany", ref, ks, vs }; }
/** @param {bigint} ref @param {string} reason @returns {AcrEtsI64__EtsI64Reply} */
function AcrEtsI64__EtsI64ReplyErr(ref, reason) { return { tag: "AcrEtsI64__EtsI64ReplyErr", ref, reason }; }

/** Command messages accepted by each packed i64 ETS shard actor. */
/** @typedef {{ tag: "AcrEtsI64__EtsI64CmdPut", key: bigint, val: bigint, replyTo: Pid<AcrEtsI64__EtsI64Reply>, ref: bigint, deadline: bigint } | { tag: "AcrEtsI64__EtsI64CmdPutTtl", key: bigint, val: bigint, ttlMs: bigint, replyTo: Pid<AcrEtsI64__EtsI64Reply>, ref: bigint, deadline: bigint } | { tag: "AcrEtsI64__EtsI64CmdGet", key: bigint, replyTo: Pid<AcrEtsI64__EtsI64Reply>, ref: bigint, deadline: bigint } | { tag: "AcrEtsI64__EtsI64CmdHas", key: bigint, replyTo: Pid<AcrEtsI64__EtsI64Reply>, ref: bigint, deadline: bigint } | { tag: "AcrEtsI64__EtsI64CmdDel", key: bigint, replyTo: Pid<AcrEtsI64__EtsI64Reply>, ref: bigint, deadline: bigint } | { tag: "AcrEtsI64__EtsI64CmdTtl", key: bigint, replyTo: Pid<AcrEtsI64__EtsI64Reply>, ref: bigint, deadline: bigint } | { tag: "AcrEtsI64__EtsI64CmdIncr", key: bigint, delta: bigint, replyTo: Pid<AcrEtsI64__EtsI64Reply>, ref: bigint, deadline: bigint } | { tag: "AcrEtsI64__EtsI64CmdSize", replyTo: Pid<AcrEtsI64__EtsI64Reply>, ref: bigint, deadline: bigint } | { tag: "AcrEtsI64__EtsI64CmdExpireNow", replyTo: Pid<AcrEtsI64__EtsI64Reply>, ref: bigint, deadline: bigint } | { tag: "AcrEtsI64__EtsI64CmdPutMany", ks: bigint[], vs: bigint[], replyTo: Pid<AcrEtsI64__EtsI64Reply>, ref: bigint, deadline: bigint } | { tag: "AcrEtsI64__EtsI64CmdGetMany", ks: bigint[], replyTo: Pid<AcrEtsI64__EtsI64Reply>, ref: bigint, deadline: bigint } | { tag: "AcrEtsI64__EtsI64CmdStop" }} AcrEtsI64__EtsI64Cmd */
/** @param {bigint} key @param {bigint} val @param {Pid<AcrEtsI64__EtsI64Reply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEtsI64__EtsI64Cmd} */
function AcrEtsI64__EtsI64CmdPut(key, val, replyTo, ref, deadline) { return { tag: "AcrEtsI64__EtsI64CmdPut", key, val, replyTo, ref, deadline }; }
/** @param {bigint} key @param {bigint} val @param {bigint} ttlMs @param {Pid<AcrEtsI64__EtsI64Reply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEtsI64__EtsI64Cmd} */
function AcrEtsI64__EtsI64CmdPutTtl(key, val, ttlMs, replyTo, ref, deadline) { return { tag: "AcrEtsI64__EtsI64CmdPutTtl", key, val, ttlMs, replyTo, ref, deadline }; }
/** @param {bigint} key @param {Pid<AcrEtsI64__EtsI64Reply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEtsI64__EtsI64Cmd} */
function AcrEtsI64__EtsI64CmdGet(key, replyTo, ref, deadline) { return { tag: "AcrEtsI64__EtsI64CmdGet", key, replyTo, ref, deadline }; }
/** @param {bigint} key @param {Pid<AcrEtsI64__EtsI64Reply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEtsI64__EtsI64Cmd} */
function AcrEtsI64__EtsI64CmdHas(key, replyTo, ref, deadline) { return { tag: "AcrEtsI64__EtsI64CmdHas", key, replyTo, ref, deadline }; }
/** @param {bigint} key @param {Pid<AcrEtsI64__EtsI64Reply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEtsI64__EtsI64Cmd} */
function AcrEtsI64__EtsI64CmdDel(key, replyTo, ref, deadline) { return { tag: "AcrEtsI64__EtsI64CmdDel", key, replyTo, ref, deadline }; }
/** @param {bigint} key @param {Pid<AcrEtsI64__EtsI64Reply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEtsI64__EtsI64Cmd} */
function AcrEtsI64__EtsI64CmdTtl(key, replyTo, ref, deadline) { return { tag: "AcrEtsI64__EtsI64CmdTtl", key, replyTo, ref, deadline }; }
/** @param {bigint} key @param {bigint} delta @param {Pid<AcrEtsI64__EtsI64Reply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEtsI64__EtsI64Cmd} */
function AcrEtsI64__EtsI64CmdIncr(key, delta, replyTo, ref, deadline) { return { tag: "AcrEtsI64__EtsI64CmdIncr", key, delta, replyTo, ref, deadline }; }
/** @param {Pid<AcrEtsI64__EtsI64Reply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEtsI64__EtsI64Cmd} */
function AcrEtsI64__EtsI64CmdSize(replyTo, ref, deadline) { return { tag: "AcrEtsI64__EtsI64CmdSize", replyTo, ref, deadline }; }
/** @param {Pid<AcrEtsI64__EtsI64Reply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEtsI64__EtsI64Cmd} */
function AcrEtsI64__EtsI64CmdExpireNow(replyTo, ref, deadline) { return { tag: "AcrEtsI64__EtsI64CmdExpireNow", replyTo, ref, deadline }; }
/** @param {bigint[]} ks @param {bigint[]} vs @param {Pid<AcrEtsI64__EtsI64Reply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEtsI64__EtsI64Cmd} */
function AcrEtsI64__EtsI64CmdPutMany(ks, vs, replyTo, ref, deadline) { return { tag: "AcrEtsI64__EtsI64CmdPutMany", ks, vs, replyTo, ref, deadline }; }
/** @param {bigint[]} ks @param {Pid<AcrEtsI64__EtsI64Reply>} replyTo @param {bigint} ref @param {bigint} deadline @returns {AcrEtsI64__EtsI64Cmd} */
function AcrEtsI64__EtsI64CmdGetMany(ks, replyTo, ref, deadline) { return { tag: "AcrEtsI64__EtsI64CmdGetMany", ks, replyTo, ref, deadline }; }
/** @returns {AcrEtsI64__EtsI64Cmd} */
function AcrEtsI64__EtsI64CmdStop() { return { tag: "AcrEtsI64__EtsI64CmdStop" }; }

/** Sharded packed i64->i64 ETS table handle with O(1) flat shard vector and per-table HashDoS seed. */
class AcrEtsI64__EtsI64Table {
  constructor(shards, nShards, seed) {
    this.shards = shards;
    this.nShards = nShards;
    this.seed = seed;
    Object.freeze(this);
  }
}

/** Milliseconds a request may wait in a shard queue before it is dropped unapplied. */
// local
/** @returns {bigint} */
function acr_ets_i64__i64TimeoutMs() {
  return 10000n;
}

/** Absolute deadline for a new request in nanoseconds. */
// local
/** @caps !io @returns {bigint} */
function acr_ets_i64__i64Deadline() {
  return al_wrap((sysTimeNs() + al_wrap((acr_ets_i64__i64TimeoutMs() * 1000000n))));
}

/** Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry. */
// local
/** @returns {bigint} */
function acr_ets_i64__i64WaitMs() {
  return al_wrap((acr_ets_i64__i64TimeoutMs() + 2000n));
}

/** Remaining wait in milliseconds against deadline plus the 2 s reply grace period. */
// local
/** @param {bigint} deadline @caps !io @returns {bigint} */
function acr_ets_i64__i64BatchWait(deadline) {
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
function acr_ets_i64__i64ExpiredP(deadline) {
  return (al_bool((deadline > 0n)) && al_bool((sysTimeNs() > deadline)));
}

/** Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement. */
// local
/** @param {bigint} deadline @param {bigint} nowNs @caps !io @returns {boolean} */
function acr_ets_i64__i64ExpiredWithP(deadline, nowNs) {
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
function acr_ets_i64__i64CalcExp(nowMs, ttlMs) {
  const mx = core.etsFxMax();
  if ((ttlMs > al_wrap((mx - nowMs)))) {
    return mx;
  } else {
    return al_wrap((nowMs + ttlMs));
  }
}

/** Count how many keys in ks are currently present in tab. */
// local
/** @param {bigint[]} tab @param {bigint[]} ks @param {bigint} i @param {bigint} n @param {bigint} acc @returns {bigint} */
function acr_ets_i64__i64CountHits(tab, ks, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    return acr_ets_i64__i64CountHits(tab, ks, al_wrap((i + 1n)), n, (al_truthy(core.i64tHas(tab, al_vec_ref(ks, i))) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Fill found-keys vector from present keys in ks. */
// local
/** @param {bigint[]} tab @param {bigint[]} ks @param {bigint} i @param {bigint} n @param {bigint[]} dst @param {bigint} j @unique dst: !i64-vec @returns {bigint[]} */
function acr_ets_i64__i64FillFkeys(tab, ks, i, n, dst, j) {
  if ((i >= n)) {
    return dst;
  } else {
    const k = al_vec_ref(ks, i);
    if (al_truthy(core.i64tHas(tab, k))) {
      return acr_ets_i64__i64FillFkeys(tab, ks, al_wrap((i + 1n)), n, i64VecSet(dst, j, k), al_wrap((j + 1n)));
    } else {
      return acr_ets_i64__i64FillFkeys(tab, ks, al_wrap((i + 1n)), n, dst, j);
    }
  }
}

/** Fill found-vals vector matching found-keys. */
// local
/** @param {bigint[]} tab @param {bigint[]} fks @param {bigint} i @param {bigint} n @param {bigint[]} dst @unique dst: !i64-vec @returns {bigint[]} */
function acr_ets_i64__i64FillFvals(tab, fks, i, n, dst) {
  if ((i >= n)) {
    return dst;
  } else {
    const v = core.i64tGet(tab, al_vec_ref(fks, i));
    return acr_ets_i64__i64FillFvals(tab, fks, al_wrap((i + 1n)), n, i64VecSet(dst, i, ((v === null) ? 0n : v)));
  }
}

/** True iff inserting key into tab can succeed without exceeding the 8,388,608-slot shard cap. */
// local
/** @param {bigint[]} tab @param {bigint} key @returns {boolean} */
function acr_ets_i64__i64CanInsertP(tab, key) {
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
/** @param {bigint[]} tab @param {bigint[]} ks @param {bigint[]} vs @param {bigint} i @param {bigint} n @param {Pid<AcrEtsI64__EtsI64Reply>} from @param {bigint} ref @caps (!io !actors) @unique tab: !i64-vec @returns {string} */
function acr_ets_i64__i64FastPutMany(tab, ks, vs, i, n, from, ref) {
  if ((i >= n)) {
    send(from, AcrEtsI64__EtsI64ReplyOk(ref));
    return acr_ets_i64__i64ShardLoopFast(tab);
  } else {
    const k = al_vec_ref(ks, i);
    if ((!(al_truthy(acr_ets_i64__i64CanInsertP(tab, k))))) {
      send(from, AcrEtsI64__EtsI64ReplyErr(ref, sym("capacity")));
      return acr_ets_i64__i64ShardLoopFast(tab);
    } else {
      return acr_ets_i64__i64FastPutMany(core.i64tPut(tab, k, al_vec_ref(vs, i)), ks, vs, al_wrap((i + 1n)), n, from, ref);
    }
  }
}

/** Zero-TTL-overhead packed i64 shard TCO loop (1 register); promotes on first EtsI64CmdPutTtl. */
// local
/** @param {bigint[]} tab @caps (!io !actors) @unique tab: !i64-vec @returns {string} */
function acr_ets_i64__i64ShardLoopFast(tab) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdGet")) {
    const key = __xar_msg.key;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredP(dl))) {
      null;
    } else {
      send(from, AcrEtsI64__EtsI64ReplyVal(ref_2, core.i64tGet(tab, key)));
    }
    return acr_ets_i64__i64ShardLoopFast(tab);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdPut")) {
    const key = __xar_msg.key;
    const val = __xar_msg.val;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredP(dl))) {
      return acr_ets_i64__i64ShardLoopFast(tab);
    } else if ((!(al_truthy(acr_ets_i64__i64CanInsertP(tab, key))))) {
      send(from, AcrEtsI64__EtsI64ReplyErr(ref_2, sym("capacity")));
      return acr_ets_i64__i64ShardLoopFast(tab);
    } else {
      send(from, AcrEtsI64__EtsI64ReplyOk(ref_2));
      return acr_ets_i64__i64ShardLoopFast(core.i64tPut(tab, key, val));
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdHas")) {
    const key = __xar_msg.key;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredP(dl))) {
      null;
    } else {
      send(from, AcrEtsI64__EtsI64ReplyBool(ref_2, core.i64tHas(tab, key)));
    }
    return acr_ets_i64__i64ShardLoopFast(tab);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdDel")) {
    const key = __xar_msg.key;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredP(dl))) {
      return acr_ets_i64__i64ShardLoopFast(tab);
    } else {
      send(from, AcrEtsI64__EtsI64ReplyOk(ref_2));
      return acr_ets_i64__i64ShardLoopFast(core.i64tDel(tab, key));
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdIncr")) {
    const key = __xar_msg.key;
    const delta = __xar_msg.delta;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredP(dl))) {
      return acr_ets_i64__i64ShardLoopFast(tab);
    } else {
      const curOpt = core.i64tGet(tab, key);
      const nxt = core.etsI64CheckedAdd(((curOpt === null) ? 0n : curOpt), delta);
      if ((nxt === null)) {
        send(from, AcrEtsI64__EtsI64ReplyErr(ref_2, sym("overflow")));
        return acr_ets_i64__i64ShardLoopFast(tab);
      } else if (((curOpt === null) && (!(al_truthy(acr_ets_i64__i64CanInsertP(tab, key)))))) {
        send(from, AcrEtsI64__EtsI64ReplyErr(ref_2, sym("capacity")));
        return acr_ets_i64__i64ShardLoopFast(tab);
      } else {
        send(from, AcrEtsI64__EtsI64ReplyInt(ref_2, nxt));
        return acr_ets_i64__i64ShardLoopFast(core.i64tPut(tab, key, nxt));
      }
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdPutMany")) {
    const ks = __xar_msg.ks;
    const vs = __xar_msg.vs;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredP(dl))) {
      return acr_ets_i64__i64ShardLoopFast(tab);
    } else {
      return acr_ets_i64__i64FastPutMany(tab, ks, vs, 0n, al_len(ks), from, ref_2);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdGetMany")) {
    const ks = __xar_msg.ks;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredP(dl))) {
      null;
    } else {
      const kn = al_len(ks);
      const hits = acr_ets_i64__i64CountHits(tab, ks, 0n, kn, 0n);
      const fks = acr_ets_i64__i64FillFkeys(tab, ks, 0n, kn, new Array(al_idx(hits)).fill(0n), 0n);
      const fvs = acr_ets_i64__i64FillFvals(tab, fks, 0n, hits, new Array(al_idx(hits)).fill(0n));
      send(from, AcrEtsI64__EtsI64ReplyMany(ref_2, fks, fvs));
    }
    return acr_ets_i64__i64ShardLoopFast(tab);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdSize")) {
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredP(dl))) {
      null;
    } else {
      send(from, AcrEtsI64__EtsI64ReplyInt(ref_2, core.i64tSize(tab)));
    }
    return acr_ets_i64__i64ShardLoopFast(tab);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdTtl")) {
    const key = __xar_msg.key;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredP(dl))) {
      null;
    } else {
      send(from, AcrEtsI64__EtsI64ReplyInt(ref_2, (al_truthy(core.i64tHas(tab, key)) ? -1n : -2n)));
    }
    return acr_ets_i64__i64ShardLoopFast(tab);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdExpireNow")) {
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredP(dl))) {
      null;
    } else {
      send(from, AcrEtsI64__EtsI64ReplyInt(ref_2, 0n));
    }
    return acr_ets_i64__i64ShardLoopFast(tab);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdPutTtl")) {
    const key = __xar_msg.key;
    const val = __xar_msg.val;
    const ttlMs = __xar_msg.ttlMs;
    const from = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dl = __xar_msg.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredP(dl))) {
      return acr_ets_i64__i64ShardLoopFast(tab);
    } else if ((ttlMs <= 0n)) {
      send(from, AcrEtsI64__EtsI64ReplyOk(ref_2));
      return acr_ets_i64__i64ShardLoopFast(core.i64tDel(tab, key));
    } else {
      const nms = al_wrap(al_div(sysTimeNs(), 1000000n));
      const tcap = core.i64tCap(tab);
      return acr_ets_i64__i64TtlPut(tab, new Int32Array(al_idx(tcap)).fill(Number(-1n)), wh.wheelNew(nms, 16n), key, val, true, acr_ets_i64__i64CalcExp(nms, ttlMs), from, ref_2);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdStop")) {
    return sym("stopped");
  }
  return acr_ets_i64__i64ShardLoopFast(tab);
}

/** Shrink i64 TTL-mode shard if load fell to <= 12.5%, remapping tnodes and wheel back-pointers. */
// local
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint[]} w @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets_i64__i64TtlMaybeShrink(tab, tn, w) {
  if (al_truthy(core.i64tShouldShrinkP(tab))) {
    const ocap = core.i64tCap(tab);
    const ncap = core.i64tShrinkTarget(tab);
    const ntab = core.i64tResizeCopy(tab, ncap); // !unique
    const ntn = core.i64tRemapTnodes(tab, ntab, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
    const nw = core.i64tRemapWheel(tab, ntab, tn, w, 0n, ocap); // !unique
    return acr_ets_i64__i64ShardLoopTtl(ntab, ntn, nw);
  } else {
    return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
  }
}

/** Drain all due entries from wheel W-EXP-HEAD in an i64 TTL shard, shrink if needed, then dispatch cmd. */
// local
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint[]} w @param {AcrEtsI64__EtsI64Cmd} cmd @param {bigint} nowNs @param {bigint} nowMs @param {bigint} evicted @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets_i64__i64TtlDrain(tab, tn, w, cmd, nowNs, nowMs, evicted) {
  if ((wh.wheelExpHead(w) < 0n)) {
    if (al_truthy(core.i64tShouldShrinkP(tab))) {
      const ocap = core.i64tCap(tab);
      const ncap = core.i64tShrinkTarget(tab);
      const ntab = core.i64tResizeCopy(tab, ncap); // !unique
      const ntn = core.i64tRemapTnodes(tab, ntab, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
      const nw = core.i64tRemapWheel(tab, ntab, tn, w, 0n, ocap); // !unique
      return acr_ets_i64__i64TtlDispatch(ntab, ntn, nw, cmd, nowNs, nowMs, evicted);
    } else {
      return acr_ets_i64__i64TtlDispatch(tab, tn, w, cmd, nowNs, nowMs, evicted);
    }
  } else {
    const w1 = wh.wheelPopExpired(w); // !unique
    const hole = wh.wheelRet0(w1);
    if ((hole === -2n)) {
      return acr_ets_i64__i64TtlDrain(core.i64tDelZero(tab), tn, w1, cmd, nowNs, nowMs, al_wrap((evicted + 1n)));
    } else if (((hole < 0n) || (hole >= core.i64tCap(tab)))) {
      return acr_ets_i64__i64TtlDrain(tab, tn, w1, cmd, nowNs, nowMs, evicted);
    } else {
      const tn0 = i32VecSet(tn, hole, -1n); // !unique
      const w2 = core.i64tShiftWheel(tab, tn0, w1, hole); // !unique
      const tn1 = core.i64tShiftTnodes(tab, tn0, hole); // !unique
      const tab1 = core.i64tDelSlot(tab, hole); // !unique
      return acr_ets_i64__i64TtlDrain(tab1, tn1, w2, cmd, nowNs, nowMs, al_wrap((evicted + 1n)));
    }
  }
}

/** Complete an i64 TTL-mode put after any needed growth, reply Ok, and loop. */
// local
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint[]} w @param {bigint} key @param {bigint} val @param {boolean} withTtl @param {bigint} expMs @param {Pid<AcrEtsI64__EtsI64Reply>} from @param {bigint} ref @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets_i64__i64TtlPutFinish(tab, tn, w, key, val, withTtl, expMs, from, ref) {
  const tab1 = core.i64tPutNoGrow(tab, key, val); // !unique
  const slot = core.i64tRet0(tab1);
  send(from, AcrEtsI64__EtsI64ReplyOk(ref));
  if ((slot === -2n)) {
    const oldNid = core.i64tNid0(tab1);
    if (al_truthy(withTtl)) {
      const w1 = wh.wheelSchedule(w, oldNid, -2n, expMs); // !unique
      const tab2 = core.i64tSetNid0(tab1, wh.wheelRet0(w1)); // !unique
      return acr_ets_i64__i64ShardLoopTtl(tab2, tn, w1);
    } else if ((oldNid >= 0n)) {
      const w1 = wh.wheelCancel(w, oldNid); // !unique
      const tab2 = core.i64tSetNid0(tab1, -1n); // !unique
      return acr_ets_i64__i64ShardLoopTtl(tab2, tn, w1);
    } else {
      return acr_ets_i64__i64ShardLoopTtl(tab1, tn, w);
    }
  } else if (al_truthy(withTtl)) {
    const oldNid = al_vec_ref(tn, slot);
    const w1 = wh.wheelSchedule(w, oldNid, slot, expMs); // !unique
    const tn1 = i32VecSet(tn, slot, wh.wheelRet0(w1)); // !unique
    return acr_ets_i64__i64ShardLoopTtl(tab1, tn1, w1);
  } else if ((al_vec_ref(tn, slot) >= 0n)) {
    const oldNid = al_vec_ref(tn, slot);
    const w1 = wh.wheelCancel(w, oldNid); // !unique
    const tn1 = i32VecSet(tn, slot, -1n); // !unique
    return acr_ets_i64__i64ShardLoopTtl(tab1, tn1, w1);
  } else {
    return acr_ets_i64__i64ShardLoopTtl(tab1, tn, w);
  }
}

/** Put or put-ttl in i64 TTL mode with atomic capacity pre-check, 2x growth, and wheel/tnodes remap. */
// local
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint[]} w @param {bigint} key @param {bigint} val @param {boolean} withTtl @param {bigint} expMs @param {Pid<AcrEtsI64__EtsI64Reply>} from @param {bigint} ref @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets_i64__i64TtlPut(tab, tn, w, key, val, withTtl, expMs, from, ref) {
  const hit = core.i64tFindSlot(tab, key);
  const hasNid = ((hit === -2n) ? al_bool((core.i64tNid0(tab) >= 0n)) : ((hit >= 0n) ? al_bool((al_vec_ref(tn, hit) >= 0n)) : null));
  const needsGrow = ((!(key === 0n)) ? (al_truthy(core.i64tNeedsGrowP(tab)) ? al_bool((hit === -1n)) : null) : null);
  if (((al_truthy(withTtl) && (!al_truthy(hasNid)) && (!al_truthy(wh.wheelCanAllocP(w)))) ||
    (al_truthy(needsGrow) && (!al_truthy(core.i64tCanGrowP(tab)))))) {
    send(from, AcrEtsI64__EtsI64ReplyErr(ref, sym("capacity")));
    return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
  } else if (al_truthy(needsGrow)) {
    const ocap = core.i64tCap(tab);
    const ntab = core.i64tGrowCopy(tab); // !unique
    const ncap = core.i64tCap(ntab);
    const ntn = core.i64tRemapTnodes(tab, ntab, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
    const nw = core.i64tRemapWheel(tab, ntab, tn, w, 0n, ocap); // !unique
    return acr_ets_i64__i64TtlPutFinish(ntab, ntn, nw, key, val, withTtl, expMs, from, ref);
  } else {
    return acr_ets_i64__i64TtlPutFinish(tab, tn, w, key, val, withTtl, expMs, from, ref);
  }
}

/** Delete i64 key in TTL mode via backward-shift, cancelling any active TTL and shrinking if sparse. */
// local
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint[]} w @param {bigint} key @param {Pid<AcrEtsI64__EtsI64Reply>} from @param {bigint} ref @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets_i64__i64TtlDel(tab, tn, w, key, from, ref) {
  const slot = core.i64tFindSlot(tab, key);
  send(from, AcrEtsI64__EtsI64ReplyOk(ref));
  if ((slot === -1n)) {
    return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
  } else if ((slot === -2n)) {
    const oldNid = core.i64tNid0(tab);
    if ((oldNid >= 0n)) {
      return acr_ets_i64__i64TtlMaybeShrink(core.i64tDelZero(tab), tn, wh.wheelCancel(w, oldNid));
    } else {
      return acr_ets_i64__i64TtlMaybeShrink(core.i64tDelZero(tab), tn, w);
    }
  } else {
    const oldNid = al_vec_ref(tn, slot);
    const w1 = ((oldNid >= 0n) ? wh.wheelCancel(w, oldNid) : w); // !unique
    const tn0 = i32VecSet(tn, slot, -1n); // !unique
    const w2 = core.i64tShiftWheel(tab, tn0, w1, slot); // !unique
    const tn1 = core.i64tShiftTnodes(tab, tn0, slot); // !unique
    const tab1 = core.i64tDelSlot(tab, slot); // !unique
    return acr_ets_i64__i64TtlMaybeShrink(tab1, tn1, w2);
  }
}

/** Atomically increment i64 counter in TTL mode with capacity pre-check, preserving any existing TTL. */
// local
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint[]} w @param {bigint} key @param {bigint} delta @param {Pid<AcrEtsI64__EtsI64Reply>} from @param {bigint} ref @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets_i64__i64TtlIncr(tab, tn, w, key, delta, from, ref) {
  const curOpt = core.i64tGet(tab, key);
  const nxt = core.etsI64CheckedAdd(((curOpt === null) ? 0n : curOpt), delta);
  const needsGrow = ((curOpt === null) ? ((!(key === 0n)) ? core.i64tNeedsGrowP(tab) : null) : null);
  if ((nxt === null)) {
    send(from, AcrEtsI64__EtsI64ReplyErr(ref, sym("overflow")));
    return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
  } else if ((al_truthy(needsGrow) && (!al_truthy(core.i64tCanGrowP(tab))))) {
    send(from, AcrEtsI64__EtsI64ReplyErr(ref, sym("capacity")));
    return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
  } else if (al_truthy(needsGrow)) {
    send(from, AcrEtsI64__EtsI64ReplyInt(ref, nxt));
    const ocap = core.i64tCap(tab);
    const ntab = core.i64tGrowCopy(tab); // !unique
    const ncap = core.i64tCap(ntab);
    const ntn = core.i64tRemapTnodes(tab, ntab, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
    const nw = core.i64tRemapWheel(tab, ntab, tn, w, 0n, ocap); // !unique
    return acr_ets_i64__i64ShardLoopTtl(core.i64tPutNoGrow(ntab, key, nxt), ntn, nw);
  } else {
    send(from, AcrEtsI64__EtsI64ReplyInt(ref, nxt));
    return acr_ets_i64__i64ShardLoopTtl(core.i64tPutNoGrow(tab, key, nxt), tn, w);
  }
}

/** Apply packed i64-vec batch in TTL mode (cancelling overwritten TTLs), then reply Ok. */
// local
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint[]} w @param {bigint[]} ks @param {bigint[]} vs @param {bigint} i @param {bigint} n @param {Pid<AcrEtsI64__EtsI64Reply>} from @param {bigint} ref @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets_i64__i64TtlPutMany(tab, tn, w, ks, vs, i, n, from, ref) {
  if ((i >= n)) {
    send(from, AcrEtsI64__EtsI64ReplyOk(ref));
    return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
  } else {
    const k = al_vec_ref(ks, i);
    const v = al_vec_ref(vs, i);
    if (((!(k === 0n)) && al_truthy(core.i64tNeedsGrowP(tab)) && (core.i64tFindSlot(tab, k) < 0n))) {
      if ((!al_truthy(core.i64tCanGrowP(tab)))) {
        send(from, AcrEtsI64__EtsI64ReplyErr(ref, sym("capacity")));
        return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
      } else {
        const ocap = core.i64tCap(tab);
        const ntab = core.i64tGrowCopy(tab); // !unique
        const ncap = core.i64tCap(ntab);
        const ntn = core.i64tRemapTnodes(tab, ntab, tn, new Int32Array(al_idx(ncap)).fill(Number(-1n)), 0n, ocap); // !unique
        const nw = core.i64tRemapWheel(tab, ntab, tn, w, 0n, ocap); // !unique
        return acr_ets_i64__i64TtlPutMany(ntab, ntn, nw, ks, vs, i, n, from, ref);
      }
    } else {
      const tab1 = core.i64tPutNoGrow(tab, k, v); // !unique
      const slot = core.i64tRet0(tab1);
      if (((slot === -2n) && (core.i64tNid0(tab1) >= 0n))) {
        const nid = core.i64tNid0(tab1);
        const w1 = wh.wheelCancel(w, nid); // !unique
        const tab2 = core.i64tSetNid0(tab1, -1n); // !unique
        return acr_ets_i64__i64TtlPutMany(tab2, tn, w1, ks, vs, al_wrap((i + 1n)), n, from, ref);
      } else if (((slot >= 0n) && (al_vec_ref(tn, slot) >= 0n))) {
        const nid = al_vec_ref(tn, slot);
        const w1 = wh.wheelCancel(w, nid); // !unique
        const tn1 = i32VecSet(tn, slot, -1n); // !unique
        return acr_ets_i64__i64TtlPutMany(tab1, tn1, w1, ks, vs, al_wrap((i + 1n)), n, from, ref);
      } else {
        return acr_ets_i64__i64TtlPutMany(tab1, tn, w, ks, vs, al_wrap((i + 1n)), n, from, ref);
      }
    }
  }
}

/** Compute remaining TTL in ms for an i64 key in TTL mode (>0 expiring, -1 persistent, -2 absent). */
// local
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint[]} w @param {bigint} key @param {bigint} nowMs @returns {bigint} */
function acr_ets_i64__i64TtlOf(tab, tn, w, key, nowMs) {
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
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint[]} w @param {AcrEtsI64__EtsI64Cmd} cmd @param {bigint} nowNs @param {bigint} nowMs @param {bigint} evicted @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets_i64__i64TtlDispatch(tab, tn, w, cmd, nowNs, nowMs, evicted) {
  const __xar_m = cmd;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64CmdPut")) {
    const key = __xar_m.key;
    const val = __xar_m.val;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredWithP(dl, nowNs))) {
      return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
    } else {
      return acr_ets_i64__i64TtlPut(tab, tn, w, key, val, null, 0n, from, ref_2);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64CmdPutTtl")) {
    const key = __xar_m.key;
    const val = __xar_m.val;
    const ttlMs = __xar_m.ttlMs;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredWithP(dl, nowNs))) {
      return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
    } else if ((ttlMs <= 0n)) {
      return acr_ets_i64__i64TtlDel(tab, tn, w, key, from, ref_2);
    } else {
      const nms = ((nowNs > 0n) ? nowMs : al_wrap(al_div(sysTimeNs(), 1000000n)));
      const w1 = wh.wheelAdvance(w, nms); // !unique
      const wcur = wh.wheelCur(w1);
      const effMs = ((nms < wcur) ? wcur : nms);
      return acr_ets_i64__i64TtlPut(tab, tn, w1, key, val, true, acr_ets_i64__i64CalcExp(effMs, ttlMs), from, ref_2);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64CmdGet")) {
    const key = __xar_m.key;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredWithP(dl, nowNs))) {
      null;
    } else {
      send(from, AcrEtsI64__EtsI64ReplyVal(ref_2, core.i64tGet(tab, key)));
    }
    return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64CmdHas")) {
    const key = __xar_m.key;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredWithP(dl, nowNs))) {
      null;
    } else {
      send(from, AcrEtsI64__EtsI64ReplyBool(ref_2, core.i64tHas(tab, key)));
    }
    return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64CmdDel")) {
    const key = __xar_m.key;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredWithP(dl, nowNs))) {
      return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
    } else {
      return acr_ets_i64__i64TtlDel(tab, tn, w, key, from, ref_2);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64CmdTtl")) {
    const key = __xar_m.key;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredWithP(dl, nowNs))) {
      null;
    } else {
      const nms = ((nowNs > 0n) ? nowMs : al_wrap(al_div(sysTimeNs(), 1000000n)));
      send(from, AcrEtsI64__EtsI64ReplyInt(ref_2, acr_ets_i64__i64TtlOf(tab, tn, w, key, nms)));
    }
    return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64CmdIncr")) {
    const key = __xar_m.key;
    const delta = __xar_m.delta;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredWithP(dl, nowNs))) {
      return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
    } else {
      return acr_ets_i64__i64TtlIncr(tab, tn, w, key, delta, from, ref_2);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64CmdSize")) {
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredWithP(dl, nowNs))) {
      null;
    } else {
      send(from, AcrEtsI64__EtsI64ReplyInt(ref_2, core.i64tSize(tab)));
    }
    return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64CmdExpireNow")) {
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredWithP(dl, nowNs))) {
      null;
    } else {
      send(from, AcrEtsI64__EtsI64ReplyInt(ref_2, evicted));
    }
    return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64CmdPutMany")) {
    const ks = __xar_m.ks;
    const vs = __xar_m.vs;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredWithP(dl, nowNs))) {
      return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
    } else {
      return acr_ets_i64__i64TtlPutMany(tab, tn, w, ks, vs, 0n, al_len(ks), from, ref_2);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64CmdGetMany")) {
    const ks = __xar_m.ks;
    const from = __xar_m.replyTo;
    const ref_2 = __xar_m.ref;
    const dl = __xar_m.deadline;
    if (al_truthy(acr_ets_i64__i64ExpiredWithP(dl, nowNs))) {
      null;
    } else {
      const kn = al_len(ks);
      const hits = acr_ets_i64__i64CountHits(tab, ks, 0n, kn, 0n);
      const fks = acr_ets_i64__i64FillFkeys(tab, ks, 0n, kn, new Array(al_idx(hits)).fill(0n), 0n);
      const fvs = acr_ets_i64__i64FillFvals(tab, fks, 0n, hits, new Array(al_idx(hits)).fill(0n));
      send(from, AcrEtsI64__EtsI64ReplyMany(ref_2, fks, fvs));
    }
    return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
  }
  return acr_ets_i64__i64ShardLoopTtl(tab, tn, w);
}

/** TTL-mode packed i64 shard TCO loop; advances the O(1) wheel whenever live TTLs exist. */
// local
/** @param {bigint[]} tab @param {Int32Array} tn @param {bigint[]} w @caps (!io !actors) @unique tab: !i64-vec, tn: !i32-vec, w: !i64-vec @returns {string} */
function acr_ets_i64__i64ShardLoopTtl(tab, tn, w) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrEtsI64__EtsI64CmdStop")) {
    return sym("stopped");
  }
  const cmd = __xar_msg;
  if ((wh.wheelLive(w) > 0n)) {
    const nowNs = sysTimeNs();
    const nowMs = al_wrap(al_div(nowNs, 1000000n));
    const w1 = wh.wheelAdvance(w, nowMs); // !unique
    if ((wh.wheelExpCnt(w1) > 0n)) {
      return acr_ets_i64__i64TtlDrain(tab, tn, w1, cmd, nowNs, nowMs, 0n);
    } else {
      return acr_ets_i64__i64TtlDispatch(tab, tn, w1, cmd, nowNs, nowMs, 0n);
    }
  } else {
    return acr_ets_i64__i64TtlDispatch(tab, tn, w, cmd, 0n, 0n, 0n);
  }
}

/** Spawn keyed packed i64 shard actors into a flat vector. */
// local
/** @param {bigint} i @param {bigint} n @param {bigint} cap @param {bigint} sseed @param {readonly Pid<AcrEtsI64__EtsI64Cmd>[]} sv @caps (!io !actors) @unique sv: (!vec (pid etsi64cmd)) @returns {readonly Pid<AcrEtsI64__EtsI64Cmd>[]} */
function acr_ets_i64__i64SpawnShards(i, n, cap, sseed, sv) {
  if ((i >= n)) {
    return sv;
  } else {
    const p = spawn(
      (() => {
        return acr_ets_i64__i64ShardLoopFast(core.i64tNewSeeded(cap, sseed));
      }),
      null
    );
    return acr_ets_i64__i64SpawnShards(al_wrap((i + 1n)), n, cap, sseed, vecSet(sv, i, p));
  }
}

/** Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity. */
/** @param {bigint} nShards @param {bigint} initShardCap @caps (!io !actors) @returns {AcrEtsI64__EtsI64Table} */
function acr_ets_i64__etsI64NewCap(nShards, initShardCap) {
  const n = ((nShards < 1n) ? 1n : nShards);
  const cap = core.etsPow2Cap(initShardCap, 8388608n);
  const seed = acr_ets_i64__i64FreshSeed();
  const sseed = core.splitmix61Seeded(seed, 712545724962285505n);
  const p0 = spawn(
    (() => {
      return acr_ets_i64__i64ShardLoopFast(core.i64tNewSeeded(cap, sseed));
    }),
    null
  );
  const sv = acr_ets_i64__i64SpawnShards(1n, n, cap, sseed, new Array(al_idx(n)).fill(p0));
  return acr_ets_i64__makeEtsi64table(sv, n, seed);
}

/** Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard. */
/** @param {bigint} nShards @caps (!io !actors) @returns {AcrEtsI64__EtsI64Table} */
function acr_ets_i64__etsI64New(nShards) {
  return acr_ets_i64__etsI64NewCap(nShards, 16n);
}

/** Route an i64 key to its shard actor pid in O(1) via keyed SplitMix61 + Lemire fastrange. */
// local
/** @param {AcrEtsI64__EtsI64Table} tbl @param {bigint} key @returns {Pid<AcrEtsI64__EtsI64Cmd>} */
function acr_ets_i64__i64ShardFor(tbl, key) {
  return al_vec_ref(acr_ets_i64__etsi64tableShards(tbl), core.etsShardIdxI64Seeded(
    key,
    acr_ets_i64__etsi64tableNShards(tbl),
    acr_ets_i64__etsi64tableSeed(tbl)
  ));
}

/** Clamp one liveness-probe receive slice against remaining deadline ms. */
// local
/** @param {bigint} rem @param {bigint} slice @returns {bigint} */
function acr_ets_i64__i64SliceMs(rem, slice) {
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
/** @param {Pid<AcrEtsI64__EtsI64Cmd>} sh @param {bigint} ref @param {bigint} dl @param {bigint} slice @param {bigint} waitMs @caps (!io !actors) @returns {boolean} */
function acr_ets_i64__i64AwaitOk(sh, ref, dl, slice, waitMs) {
  const __xar_msg = recvTimeout(waitMs); // recv-match
  if (__xar_msg === null) {
    if ((slice <= 0n)) {
      return null;
    } else {
      const rem = acr_ets_i64__i64BatchWait(dl);
      if ((rem <= 0n)) {
        return null;
      } else if (al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))) {
        const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
        return acr_ets_i64__i64AwaitOk(sh, ref, dl, ns, acr_ets_i64__i64SliceMs(rem, ns));
      } else {
        return acr_ets_i64__i64AwaitOk(sh, ref, dl, 0n, 0n);
      }
    }
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyOk")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return true;
      } else {
        return acr_ets_i64__i64AwaitOk(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyVal")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitOk(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyBool")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitOk(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyInt")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitOk(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyMany")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitOk(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyErr")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitOk(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    return null;
  }
}

/** Await EtsI64ReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits. */
// local
/** @param {Pid<AcrEtsI64__EtsI64Cmd>} sh @param {bigint} ref @param {bigint} dl @param {bigint} slice @param {bigint} waitMs @caps (!io !actors) @returns {(bigint | null)} */
function acr_ets_i64__i64AwaitVal(sh, ref, dl, slice, waitMs) {
  const __xar_msg = recvTimeout(waitMs); // recv-match
  if (__xar_msg === null) {
    if ((slice <= 0n)) {
      return null;
    } else {
      const rem = acr_ets_i64__i64BatchWait(dl);
      if ((rem <= 0n)) {
        return null;
      } else if (al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))) {
        const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
        return acr_ets_i64__i64AwaitVal(sh, ref, dl, ns, acr_ets_i64__i64SliceMs(rem, ns));
      } else {
        return acr_ets_i64__i64AwaitVal(sh, ref, dl, 0n, 0n);
      }
    }
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyVal")) {
      const r2 = __xar_m.ref;
      const val = __xar_m.val;
      if ((r2 === ref)) {
        return val;
      } else {
        return acr_ets_i64__i64AwaitVal(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyOk")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitVal(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyBool")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitVal(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyInt")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitVal(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyMany")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitVal(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyErr")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitVal(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    return null;
  }
}

/** Await EtsI64ReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits. */
// local
/** @param {Pid<AcrEtsI64__EtsI64Cmd>} sh @param {bigint} ref @param {bigint} dl @param {bigint} slice @param {bigint} waitMs @caps (!io !actors) @returns {boolean} */
function acr_ets_i64__i64AwaitBool(sh, ref, dl, slice, waitMs) {
  const __xar_msg = recvTimeout(waitMs); // recv-match
  if (__xar_msg === null) {
    if ((slice <= 0n)) {
      return null;
    } else {
      const rem = acr_ets_i64__i64BatchWait(dl);
      if ((rem <= 0n)) {
        return null;
      } else if (al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))) {
        const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
        return acr_ets_i64__i64AwaitBool(sh, ref, dl, ns, acr_ets_i64__i64SliceMs(rem, ns));
      } else {
        return acr_ets_i64__i64AwaitBool(sh, ref, dl, 0n, 0n);
      }
    }
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyBool")) {
      const r2 = __xar_m.ref;
      const flag = __xar_m.flag;
      if ((r2 === ref)) {
        return flag;
      } else {
        return acr_ets_i64__i64AwaitBool(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyOk")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitBool(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyVal")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitBool(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyInt")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitBool(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyMany")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitBool(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyErr")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitBool(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    return null;
  }
}

/** Await EtsI64ReplyInt (or EtsI64ReplyErr -> nil) matching ref from sh, fast-failing if sh exits. */
// local
/** @param {Pid<AcrEtsI64__EtsI64Cmd>} sh @param {bigint} ref @param {bigint} dl @param {bigint} slice @param {bigint} waitMs @caps (!io !actors) @returns {(bigint | null)} */
function acr_ets_i64__i64AwaitInt(sh, ref, dl, slice, waitMs) {
  const __xar_msg = recvTimeout(waitMs); // recv-match
  if (__xar_msg === null) {
    if ((slice <= 0n)) {
      return null;
    } else {
      const rem = acr_ets_i64__i64BatchWait(dl);
      if ((rem <= 0n)) {
        return null;
      } else if (al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))) {
        const ns = ((slice < 250n) ? al_wrap((slice * 2n)) : 250n);
        return acr_ets_i64__i64AwaitInt(sh, ref, dl, ns, acr_ets_i64__i64SliceMs(rem, ns));
      } else {
        return acr_ets_i64__i64AwaitInt(sh, ref, dl, 0n, 0n);
      }
    }
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyInt")) {
      const r2 = __xar_m.ref;
      const num = __xar_m.num;
      if ((r2 === ref)) {
        return num;
      } else {
        return acr_ets_i64__i64AwaitInt(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyErr")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitInt(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyOk")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitInt(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyVal")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitInt(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyBool")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitInt(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyMany")) {
      const r2 = __xar_m.ref;
      if ((r2 === ref)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitInt(sh, ref, dl, slice, acr_ets_i64__i64SliceMs(acr_ets_i64__i64BatchWait(dl), slice));
      }
    }
    return null;
  }
}

/** Insert or update a persistent i64 key-value pair (cancels any prior TTL). */
/** @param {AcrEtsI64__EtsI64Table} tbl @param {bigint} key @param {bigint} val @caps (!io !actors) @returns {boolean} */
function acr_ets_i64__etsI64Put(tbl, key, val) {
  const sh = acr_ets_i64__i64ShardFor(tbl, key);
  if ((!al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)))) {
    return null;
  } else {
    const me = self();
    const ref_2 = acr_ets_i64__i64FreshRef();
    const dl = acr_ets_i64__i64Deadline();
    send(sh, AcrEtsI64__EtsI64CmdPut(key, val, me, ref_2, dl));
    return acr_ets_i64__i64AwaitOk(sh, ref_2, dl, 25n, 25n);
  }
}

/** Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes). */
/** @param {AcrEtsI64__EtsI64Table} tbl @param {bigint} key @param {bigint} val @param {bigint} ttlMs @caps (!io !actors) @returns {boolean} */
function acr_ets_i64__etsI64PutTtl(tbl, key, val, ttlMs) {
  const sh = acr_ets_i64__i64ShardFor(tbl, key);
  if ((!al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)))) {
    return null;
  } else {
    const me = self();
    const ref_2 = acr_ets_i64__i64FreshRef();
    const dl = acr_ets_i64__i64Deadline();
    send(sh, AcrEtsI64__EtsI64CmdPutTtl(key, val, ttlMs, me, ref_2, dl));
    return acr_ets_i64__i64AwaitOk(sh, ref_2, dl, 25n, 25n);
  }
}

/** Retrieve the i64 value for key, or nil if absent, expired, or dead shard. */
/** @param {AcrEtsI64__EtsI64Table} tbl @param {bigint} key @caps (!io !actors) @returns {(bigint | null)} */
function acr_ets_i64__etsI64Get(tbl, key) {
  const sh = acr_ets_i64__i64ShardFor(tbl, key);
  if ((!al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)))) {
    return null;
  } else {
    const me = self();
    const ref_2 = acr_ets_i64__i64FreshRef();
    const dl = acr_ets_i64__i64Deadline();
    send(sh, AcrEtsI64__EtsI64CmdGet(key, me, ref_2, dl));
    return acr_ets_i64__i64AwaitVal(sh, ref_2, dl, 25n, 25n);
  }
}

/** Check whether a live i64 key exists in the packed table. */
/** @param {AcrEtsI64__EtsI64Table} tbl @param {bigint} key @caps (!io !actors) @returns {boolean} */
function acr_ets_i64__etsI64Has(tbl, key) {
  const sh = acr_ets_i64__i64ShardFor(tbl, key);
  if ((!al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)))) {
    return null;
  } else {
    const me = self();
    const ref_2 = acr_ets_i64__i64FreshRef();
    const dl = acr_ets_i64__i64Deadline();
    send(sh, AcrEtsI64__EtsI64CmdHas(key, me, ref_2, dl));
    return acr_ets_i64__i64AwaitBool(sh, ref_2, dl, 25n, 25n);
  }
}

/** Delete an i64 key via backward-shift deletion. */
/** @param {AcrEtsI64__EtsI64Table} tbl @param {bigint} key @caps (!io !actors) @returns {boolean} */
function acr_ets_i64__etsI64Del(tbl, key) {
  const sh = acr_ets_i64__i64ShardFor(tbl, key);
  if ((!al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)))) {
    return null;
  } else {
    const me = self();
    const ref_2 = acr_ets_i64__i64FreshRef();
    const dl = acr_ets_i64__i64Deadline();
    send(sh, AcrEtsI64__EtsI64CmdDel(key, me, ref_2, dl));
    return acr_ets_i64__i64AwaitOk(sh, ref_2, dl, 25n, 25n);
  }
}

/** Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead). */
/** @param {AcrEtsI64__EtsI64Table} tbl @param {bigint} key @caps (!io !actors) @returns {bigint} */
function acr_ets_i64__etsI64Ttl(tbl, key) {
  const sh = acr_ets_i64__i64ShardFor(tbl, key);
  if ((!al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)))) {
    return -2n;
  } else {
    const me = self();
    const ref_2 = acr_ets_i64__i64FreshRef();
    const dl = acr_ets_i64__i64Deadline();
    const _s = send(sh, AcrEtsI64__EtsI64CmdTtl(key, me, ref_2, dl));
    const res = acr_ets_i64__i64AwaitInt(sh, ref_2, dl, 25n, 25n);
    if ((res === null)) {
      return -2n;
    } else {
      return res;
    }
  }
}

/** Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout. */
/** @param {AcrEtsI64__EtsI64Table} tbl @param {bigint} key @param {bigint} delta @caps (!io !actors) @returns {(bigint | null)} */
function acr_ets_i64__etsI64Incr(tbl, key, delta) {
  const sh = acr_ets_i64__i64ShardFor(tbl, key);
  if ((!al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)))) {
    return null;
  } else {
    const me = self();
    const ref_2 = acr_ets_i64__i64FreshRef();
    const dl = acr_ets_i64__i64Deadline();
    send(sh, AcrEtsI64__EtsI64CmdIncr(key, delta, me, ref_2, dl));
    return acr_ets_i64__i64AwaitInt(sh, ref_2, dl, 25n, 25n);
  }
}

/** Compute keyed shard index for each key in O(N) into sids[i]. */
// local
/** @param {bigint[]} ks @param {bigint} i @param {bigint} n @param {bigint} ns @param {bigint} seed @param {Int32Array} sids @unique sids: !i32-vec @returns {Int32Array} */
function acr_ets_i64__i64AssignSids(ks, i, n, ns, seed, sids) {
  if ((i >= n)) {
    return sids;
  } else {
    return acr_ets_i64__i64AssignSids(ks, al_wrap((i + 1n)), n, ns, seed, i32VecSet(sids, i, core.etsShardIdxI64Seeded(al_vec_ref(ks, i), ns, seed)));
  }
}

/** Tally per-shard counts from precomputed sids in O(N). */
// local
/** @param {Int32Array} sids @param {bigint} i @param {bigint} n @param {Int32Array} cnts @unique cnts: !i32-vec @returns {Int32Array} */
function acr_ets_i64__i64TallySids(sids, i, n, cnts) {
  if ((i >= n)) {
    return cnts;
  } else {
    const s = al_vec_ref(sids, i);
    const c = al_vec_ref(cnts, s);
    return acr_ets_i64__i64TallySids(sids, al_wrap((i + 1n)), n, i32VecSet(cnts, s, al_wrap((c + 1n))));
  }
}

/** Compute exclusive prefix sums of cnts[0..ns) into offs[0..ns] in O(ns). */
// local
/** @param {Int32Array} cnts @param {bigint} i @param {bigint} ns @param {bigint} acc @param {Int32Array} offs @unique offs: !i32-vec @returns {Int32Array} */
function acr_ets_i64__i64PrefixSums(cnts, i, ns, acc, offs) {
  if ((i >= ns)) {
    return i32VecSet(offs, ns, acc);
  } else {
    return acr_ets_i64__i64PrefixSums(cnts, al_wrap((i + 1n)), ns, al_wrap((acc + al_vec_ref(cnts, i))), i32VecSet(offs, i, acc));
  }
}

/** Compute write destination index for each input slot in O(N) into pos[0..n) preserving input order. */
// local
/** @param {Int32Array} sids @param {bigint} i @param {bigint} n @param {Int32Array} cur @param {Int32Array} pos @unique cur: !i32-vec, pos: !i32-vec @returns {Int32Array} */
function acr_ets_i64__i64PlanPos(sids, i, n, cur, pos) {
  if ((i >= n)) {
    return pos;
  } else {
    const s = al_vec_ref(sids, i);
    const p = al_vec_ref(cur, s);
    return acr_ets_i64__i64PlanPos(sids, al_wrap((i + 1n)), n, i32VecSet(cur, s, al_wrap((p + 1n))), i32VecSet(pos, i, p));
  }
}

/** Scatter src i64-vec into dst according to precomputed destination positions pos in O(N). */
// local
/** @param {bigint[]} src @param {Int32Array} pos @param {bigint} i @param {bigint} n @param {bigint[]} dst @unique dst: !i64-vec @returns {bigint[]} */
function acr_ets_i64__i64ScatterVec(src, pos, i, n, dst) {
  if ((i >= n)) {
    return dst;
  } else {
    return acr_ets_i64__i64ScatterVec(src, pos, al_wrap((i + 1n)), n, i64VecSet(dst, al_vec_ref(pos, i), al_vec_ref(src, i)));
  }
}

/** Send one shard's [lo..hi) range as <= 65536-lane put-many chunks to stay under ACR message caps. */
// local
/** @param {Pid<AcrEtsI64__EtsI64Cmd>} sh @param {bigint[]} pks @param {bigint[]} pvs @param {bigint} lo @param {bigint} hi @param {Pid<AcrEtsI64__EtsI64Reply>} me @param {bigint} ref @param {bigint} dl @param {bigint} sent @caps !actors @returns {bigint} */
function acr_ets_i64__i64SendPutRange(sh, pks, pvs, lo, hi, me, ref, dl, sent) {
  if ((lo >= hi)) {
    return sent;
  } else {
    const end = ((al_wrap((hi - lo)) > 65536n) ? al_wrap((lo + 65536n)) : hi);
    send(sh, AcrEtsI64__EtsI64CmdPutMany(alVecSub(pks, lo, end), alVecSub(pvs, lo, end), me, ref, dl));
    return acr_ets_i64__i64SendPutRange(sh, pks, pvs, end, hi, me, ref, dl, al_wrap((sent + 1n)));
  }
}

/** Send packed put-many slices from pre-partitioned flat buffers; returns sent count or -1 if dead. */
// local
/** @param {readonly Pid<AcrEtsI64__EtsI64Cmd>[]} svec @param {bigint[]} pks @param {bigint[]} pvs @param {Int32Array} offs @param {bigint} sid @param {bigint} ns @param {Pid<AcrEtsI64__EtsI64Reply>} me @param {bigint} ref @param {bigint} dl @param {bigint} sent @caps !actors @returns {bigint} */
function acr_ets_i64__i64SendPutSlices(svec, pks, pvs, offs, sid, ns, me, ref, dl, sent) {
  if ((sid >= ns)) {
    return sent;
  } else {
    const lo = al_vec_ref(offs, sid);
    const hi = al_vec_ref(offs, al_wrap((sid + 1n)));
    if ((lo >= hi)) {
      return acr_ets_i64__i64SendPutSlices(svec, pks, pvs, offs, al_wrap((sid + 1n)), ns, me, ref, dl, sent);
    } else {
      const sh = al_vec_ref(svec, sid);
      if ((!al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)))) {
        return -1n;
      } else {
        const s1 = acr_ets_i64__i64SendPutRange(sh, pks, pvs, lo, hi, me, ref, dl, sent);
        return acr_ets_i64__i64SendPutSlices(svec, pks, pvs, offs, al_wrap((sid + 1n)), ns, me, ref, dl, s1);
      }
    }
  }
}

/** Await n EtsI64ReplyOk acknowledgements from a batch put. */
// local
/** @param {bigint} n @param {bigint} ref @param {bigint} dl @caps (!io !actors) @returns {boolean} */
function acr_ets_i64__i64AwaitWrites(n, ref, dl) {
  if ((n <= 0n)) {
    return true;
  } else {
    const __xar_msg = recvTimeout(acr_ets_i64__i64BatchWait(dl)); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acr_ets_i64__i64AwaitWrites(al_wrap((n - 1n)), ref, dl);
        } else {
          return acr_ets_i64__i64AwaitWrites(n, ref, dl);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets_i64__i64AwaitWrites(n, ref, dl);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets_i64__i64AwaitWrites(n, ref, dl);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyInt")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets_i64__i64AwaitWrites(n, ref, dl);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets_i64__i64AwaitWrites(n, ref, dl);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets_i64__i64AwaitWrites(n, ref, dl);
        }
      }
      return null;
    }
  }
}

/** Write packed i64-vec (keys, vals) across shards in parallel via O(N) scatter; failure may leave partial writes. */
/** @param {AcrEtsI64__EtsI64Table} tbl @param {bigint[]} keys @param {bigint[]} vals @caps (!io !actors) @returns {boolean} */
function acr_ets_i64__etsI64PutMany(tbl, keys, vals) {
  const n = al_len(keys);
  if ((!(n === al_len(vals)))) {
    return null;
  } else if ((n === 0n)) {
    return true;
  } else {
    const ns = acr_ets_i64__etsi64tableNShards(tbl);
    const svec = acr_ets_i64__etsi64tableShards(tbl);
    const me = self();
    const ref_2 = acr_ets_i64__i64FreshRef();
    const dl = acr_ets_i64__i64Deadline();
    if ((ns === 1n)) {
      const sh = al_vec_ref(svec, 0n);
      if ((!al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)))) {
        return null;
      } else {
        const sent = (
          (n <= 65536n)
            ? (() => {
              send(sh, AcrEtsI64__EtsI64CmdPutMany(keys, vals, me, ref_2, dl));
              return 1n;
            })()
            : acr_ets_i64__i64SendPutRange(sh, keys, vals, 0n, n, me, ref_2, dl, 0n)
        );
        return acr_ets_i64__i64AwaitWrites(sent, ref_2, dl);
      }
    } else {
      const sids = acr_ets_i64__i64AssignSids(keys, 0n, n, ns, acr_ets_i64__etsi64tableSeed(tbl), new Int32Array(al_idx(n)).fill(Number(0n)));
      const cnts = acr_ets_i64__i64TallySids(sids, 0n, n, new Int32Array(al_idx(ns)).fill(Number(0n)));
      const offs = acr_ets_i64__i64PrefixSums(cnts, 0n, ns, 0n, new Int32Array(al_idx(al_wrap((ns + 1n)))).fill(Number(0n)));
      const pos = acr_ets_i64__i64PlanPos(sids, 0n, n, alVecSub(offs, 0n, ns), new Int32Array(al_idx(n)).fill(Number(0n)));
      const pks = acr_ets_i64__i64ScatterVec(keys, pos, 0n, n, new Array(al_idx(n)).fill(0n));
      const pvs = acr_ets_i64__i64ScatterVec(vals, pos, 0n, n, new Array(al_idx(n)).fill(0n));
      const sent = acr_ets_i64__i64SendPutSlices(svec, pks, pvs, offs, 0n, ns, me, ref_2, dl, 0n);
      if ((sent < 0n)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitWrites(sent, ref_2, dl);
      }
    }
  }
}

/** Send one shard's [lo..hi) range as <= 65536-lane get-many chunks to stay under ACR message caps. */
// local
/** @param {Pid<AcrEtsI64__EtsI64Cmd>} sh @param {bigint[]} pks @param {bigint} lo @param {bigint} hi @param {Pid<AcrEtsI64__EtsI64Reply>} me @param {bigint} ref @param {bigint} dl @param {bigint} sent @caps !actors @returns {bigint} */
function acr_ets_i64__i64SendGetRange(sh, pks, lo, hi, me, ref, dl, sent) {
  if ((lo >= hi)) {
    return sent;
  } else {
    const end = ((al_wrap((hi - lo)) > 65536n) ? al_wrap((lo + 65536n)) : hi);
    send(sh, AcrEtsI64__EtsI64CmdGetMany(alVecSub(pks, lo, end), me, ref, dl));
    return acr_ets_i64__i64SendGetRange(sh, pks, end, hi, me, ref, dl, al_wrap((sent + 1n)));
  }
}

/** Send packed get-many slices from pre-partitioned flat buffer; returns sent count or -1 if dead. */
// local
/** @param {readonly Pid<AcrEtsI64__EtsI64Cmd>[]} svec @param {bigint[]} pks @param {Int32Array} offs @param {bigint} sid @param {bigint} ns @param {Pid<AcrEtsI64__EtsI64Reply>} me @param {bigint} ref @param {bigint} dl @param {bigint} sent @caps !actors @returns {bigint} */
function acr_ets_i64__i64SendGetSlices(svec, pks, offs, sid, ns, me, ref, dl, sent) {
  if ((sid >= ns)) {
    return sent;
  } else {
    const lo = al_vec_ref(offs, sid);
    const hi = al_vec_ref(offs, al_wrap((sid + 1n)));
    if ((lo >= hi)) {
      return acr_ets_i64__i64SendGetSlices(svec, pks, offs, al_wrap((sid + 1n)), ns, me, ref, dl, sent);
    } else {
      const sh = al_vec_ref(svec, sid);
      if ((!al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)))) {
        return -1n;
      } else {
        const s1 = acr_ets_i64__i64SendGetRange(sh, pks, lo, hi, me, ref, dl, sent);
        return acr_ets_i64__i64SendGetSlices(svec, pks, offs, al_wrap((sid + 1n)), ns, me, ref, dl, s1);
      }
    }
  }
}

/** Copy all lanes of src into dst starting at off. */
// local
/** @param {bigint[]} src @param {bigint} i @param {bigint} n @param {bigint[]} dst @param {bigint} off @unique dst: !i64-vec, -> !i64-vec @returns {bigint[]} */
function acr_ets_i64__i64Blit(src, i, n, dst, off) {
  if ((i >= n)) {
    return dst;
  } else {
    return acr_ets_i64__i64Blit(src, al_wrap((i + 1n)), n, i64VecSet(dst, al_wrap((off + i)), al_vec_ref(src, i)), off);
  }
}

/** Concatenate a list of packed i64-vec chunks into one flat i64-vec. */
// local
/** @param {readonly bigint[][]} chunks @param {bigint[]} dst @param {bigint} off @unique dst: !i64-vec @returns {bigint[]} */
function acr_ets_i64__i64ConcatChunks(chunks, dst, off) {
  if ((chunks === null)) {
    return dst;
  } else {
    const c = head(chunks);
    const cn = al_len(c);
    return acr_ets_i64__i64ConcatChunks(tail(chunks), acr_ets_i64__i64Blit(c, 0n, cn, dst, off), al_wrap((off + cn)));
  }
}

/** Await n EtsI64ReplyMany chunks and merge into (found-keys . found-vals). */
// local
/** @param {bigint} n @param {bigint} ref @param {bigint} dl @param {readonly bigint[][]} kcs @param {readonly bigint[][]} vcs @param {bigint} tot @caps (!io !actors) @returns {([bigint[], bigint[]] | null)} */
function acr_ets_i64__i64AwaitReads(n, ref, dl, kcs, vcs, tot) {
  if ((n <= 0n)) {
    return cons(
      acr_ets_i64__i64ConcatChunks(kcs, new Array(al_idx(tot)).fill(0n), 0n),
      acr_ets_i64__i64ConcatChunks(vcs, new Array(al_idx(tot)).fill(0n), 0n)
    );
  } else {
    const __xar_msg = recvTimeout(acr_ets_i64__i64BatchWait(dl)); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyMany")) {
        const r2 = __xar_m.ref;
        const fks = __xar_m.ks;
        const fvs = __xar_m.vs;
        if ((r2 === ref)) {
          return acr_ets_i64__i64AwaitReads(al_wrap((n - 1n)), ref, dl, cons(fks, kcs), cons(fvs, vcs), al_wrap((tot + al_len(fks))));
        } else {
          return acr_ets_i64__i64AwaitReads(n, ref, dl, kcs, vcs, tot);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets_i64__i64AwaitReads(n, ref, dl, kcs, vcs, tot);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets_i64__i64AwaitReads(n, ref, dl, kcs, vcs, tot);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets_i64__i64AwaitReads(n, ref, dl, kcs, vcs, tot);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyInt")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets_i64__i64AwaitReads(n, ref, dl, kcs, vcs, tot);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return null;
        } else {
          return acr_ets_i64__i64AwaitReads(n, ref, dl, kcs, vcs, tot);
        }
      }
      return null;
    }
  }
}

/** Read packed i64-vec keys across shards in parallel via O(N) scatter, returning (found-keys . found-vals). */
/** @param {AcrEtsI64__EtsI64Table} tbl @param {bigint[]} keys @caps (!io !actors) @returns {([bigint[], bigint[]] | null)} */
function acr_ets_i64__etsI64GetMany(tbl, keys) {
  const n = al_len(keys);
  if ((n === 0n)) {
    return cons(new Array(al_idx(0n)).fill(0n), new Array(al_idx(0n)).fill(0n));
  } else {
    const ns = acr_ets_i64__etsi64tableNShards(tbl);
    const svec = acr_ets_i64__etsi64tableShards(tbl);
    const me = self();
    const ref_2 = acr_ets_i64__i64FreshRef();
    const dl = acr_ets_i64__i64Deadline();
    if ((ns === 1n)) {
      const sh = al_vec_ref(svec, 0n);
      if ((!al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)))) {
        return null;
      } else {
        const sent = (
          (n <= 65536n)
            ? (() => {
              send(sh, AcrEtsI64__EtsI64CmdGetMany(keys, me, ref_2, dl));
              return 1n;
            })()
            : acr_ets_i64__i64SendGetRange(sh, keys, 0n, n, me, ref_2, dl, 0n)
        );
        return acr_ets_i64__i64AwaitReads(sent, ref_2, dl, null, null, 0n);
      }
    } else {
      const sids = acr_ets_i64__i64AssignSids(keys, 0n, n, ns, acr_ets_i64__etsi64tableSeed(tbl), new Int32Array(al_idx(n)).fill(Number(0n)));
      const cnts = acr_ets_i64__i64TallySids(sids, 0n, n, new Int32Array(al_idx(ns)).fill(Number(0n)));
      const offs = acr_ets_i64__i64PrefixSums(cnts, 0n, ns, 0n, new Int32Array(al_idx(al_wrap((ns + 1n)))).fill(Number(0n)));
      const pos = acr_ets_i64__i64PlanPos(sids, 0n, n, alVecSub(offs, 0n, ns), new Int32Array(al_idx(n)).fill(Number(0n)));
      const pks = acr_ets_i64__i64ScatterVec(keys, pos, 0n, n, new Array(al_idx(n)).fill(0n));
      const sent = acr_ets_i64__i64SendGetSlices(svec, pks, offs, 0n, ns, me, ref_2, dl, 0n);
      if ((sent < 0n)) {
        return null;
      } else {
        return acr_ets_i64__i64AwaitReads(sent, ref_2, dl, null, null, 0n);
      }
    }
  }
}

/** Fan out an integer query (kind 0 = size, 1 = expire-now) across all live i64 shards. */
// local
/** @param {readonly Pid<AcrEtsI64__EtsI64Cmd>[]} svec @param {bigint} i @param {bigint} n @param {bigint} kind @param {Pid<AcrEtsI64__EtsI64Reply>} me @param {bigint} ref @param {bigint} dl @param {bigint} sent @caps !actors @returns {bigint} */
function acr_ets_i64__i64FanoutInt(svec, i, n, kind, me, ref, dl, sent) {
  if ((i >= n)) {
    return sent;
  } else {
    const sh = al_vec_ref(svec, i);
    if ((!al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)))) {
      return acr_ets_i64__i64FanoutInt(svec, al_wrap((i + 1n)), n, kind, me, ref, dl, sent);
    } else {
      send(
        sh,
        (
          (kind === 0n)
            ? AcrEtsI64__EtsI64CmdSize(me, ref, dl)
            : AcrEtsI64__EtsI64CmdExpireNow(me, ref, dl)
        )
      );
      return acr_ets_i64__i64FanoutInt(svec, al_wrap((i + 1n)), n, kind, me, ref, dl, al_wrap((sent + 1n)));
    }
  }
}

/** Collect and sum n EtsI64ReplyInt responses. */
// local
/** @param {bigint} n @param {bigint} ref @param {bigint} dl @param {bigint} acc @caps (!io !actors) @returns {bigint} */
function acr_ets_i64__i64AwaitSum(n, ref, dl, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    const __xar_msg = recvTimeout(acr_ets_i64__i64BatchWait(dl)); // recv-match
    if (__xar_msg === null) {
      return acc;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyInt")) {
        const r2 = __xar_m.ref;
        const val = __xar_m.num;
        if ((r2 === ref)) {
          return acr_ets_i64__i64AwaitSum(al_wrap((n - 1n)), ref, dl, al_wrap((acc + val)));
        } else {
          return acr_ets_i64__i64AwaitSum(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyOk")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets_i64__i64AwaitSum(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyVal")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets_i64__i64AwaitSum(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyBool")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets_i64__i64AwaitSum(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyMany")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets_i64__i64AwaitSum(n, ref, dl, acc);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrEtsI64__EtsI64ReplyErr")) {
        const r2 = __xar_m.ref;
        if ((r2 === ref)) {
          return acc;
        } else {
          return acr_ets_i64__i64AwaitSum(n, ref, dl, acc);
        }
      }
      return null;
    }
  }
}

/** Return the total number of live entries across all packed i64 shards via 1-RTT parallel fan-out. */
/** @param {AcrEtsI64__EtsI64Table} tbl @caps (!io !actors) @returns {bigint} */
function acr_ets_i64__etsI64Size(tbl) {
  const me = self();
  const ref_2 = acr_ets_i64__i64FreshRef();
  const dl = acr_ets_i64__i64Deadline();
  const sent = acr_ets_i64__i64FanoutInt(acr_ets_i64__etsi64tableShards(tbl), 0n, acr_ets_i64__etsi64tableNShards(tbl), 0n, me, ref_2, dl, 0n);
  if ((sent <= 0n)) {
    return 0n;
  } else {
    return acr_ets_i64__i64AwaitSum(sent, ref_2, dl, 0n);
  }
}

/** Advance every live i64 shard's timing wheel to now and return total expired entries evicted. */
/** @param {AcrEtsI64__EtsI64Table} tbl @caps (!io !actors) @returns {bigint} */
function acr_ets_i64__etsI64ExpireNow(tbl) {
  const me = self();
  const ref_2 = acr_ets_i64__i64FreshRef();
  const dl = acr_ets_i64__i64Deadline();
  const sent = acr_ets_i64__i64FanoutInt(acr_ets_i64__etsi64tableShards(tbl), 0n, acr_ets_i64__etsi64tableNShards(tbl), 1n, me, ref_2, dl, 0n);
  if ((sent <= 0n)) {
    return 0n;
  } else {
    return acr_ets_i64__i64AwaitSum(sent, ref_2, dl, 0n);
  }
}

/** Send stop signal to each packed i64 shard actor. */
// local
/** @param {readonly Pid<AcrEtsI64__EtsI64Cmd>[]} svec @param {bigint} i @param {bigint} n @caps !actors @returns {boolean} */
function acr_ets_i64__i64StopVec(svec, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    send(al_vec_ref(svec, i), AcrEtsI64__EtsI64CmdStop());
    return acr_ets_i64__i64StopVec(svec, al_wrap((i + 1n)), n);
  }
}

/** Delete the entire packed i64 ETS table by stopping every shard actor asynchronously. */
/** @param {AcrEtsI64__EtsI64Table} tbl @caps !actors @returns {boolean} */
function acr_ets_i64__etsI64DeleteTable(tbl) {
  return acr_ets_i64__i64StopVec(acr_ets_i64__etsi64tableShards(tbl), 0n, acr_ets_i64__etsi64tableNShards(tbl));
}

/** Self-check: stale EtsI64Reply* messages are discarded inline while unrelated messages stay queued. */
/** @caps (!io !actors) @returns {boolean} */
function acr_ets_i64__i64SelfCheckStale() {
  const meI = self();
  const meT = self();
  const it = acr_ets_i64__etsI64New(2n);
  acr_ets_i64__etsI64Put(it, 7n, 777n);
  send(meT, sym("keep-i64"));
  send(meI, AcrEtsI64__EtsI64ReplyVal(3n, 999n));
  const g = al_equal(acr_ets_i64__etsI64Get(it, 7n), 777n);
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
  acr_ets_i64__etsI64DeleteTable(it);
  return (al_truthy(g) ? kept : null);
}

