// [Alien pure view (js) | 108 fns, 14 structs | 50 effectful]
// effects: spawn=3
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
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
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

// module acr_redis

// export: resp-max-depth, resp-max-bulk-len, resp-max-elems, resp-max-line-len, resp-max-push-skip, redis-max-timeout-ms, redis-pool-checkout-ms, respval, respsimple, resperror, respint, respbulk, respnull, respbool, respdouble, respbignum, respbloberror, respverbatim, resparray, respmap, respset, resppush, redisconn, make-redisconn, redisconn-p, redisconn-actor, redisconn-timeout-ms, redisconnmsg, rconncmd, rconnpipeline, rconnclose, rconnshutdown, redisconnreply, rconnvalreply, rconnpipereply, rconnclosereply, redispool, make-redispool, redispool-p, redispool-actor, redispoolmsg, rpoolcheckout, rpoolcheckin, rpooldrop, rpoolcancel, rpoolconnected, rpoolstats, rpoolstop, redispoolreply, rpoolconnreply, rpoolcancelack, rpoolstatsreply, rpoolstopreply, redispoolstats, make-redispoolstats, redispoolstats-p, redispoolstats-idle, redispoolstats-leased, redispoolstats-open, redispoolstats-waiters, redispoolstats-pending, redispoolstats-stopping, resp-encode, resp-encode-cmd, resp-decode-at, resp-decode, redis-connect, redis-cmd, redis-get, redis-set, redis-del, redis-incr, redis-pipeline, redis-close, redis-pool-start, redis-pool-checkout, redis-pool-checkin, redis-pool-drop, redis-pool-cmd, redis-pool-cmd-opts, redis-pool-stats, redis-pool-stop

// import acr_net as net

// import acr_ref as ref

// import result

/** Maximum aggregate nesting depth allowed during RESP3/RESP2 encoding and decoding. */
/** @returns {bigint} */
function acr_redis__respMaxDepth() {
  return 64n;
}

/** Maximum bulk string, blob error, or verbatim string payload length (16 MiB). */
/** @returns {bigint} */
function acr_redis__respMaxBulkLen() {
  return 16777216n;
}

/** Maximum element count allowed in a single RESP3 array, map, set, or push. */
/** @returns {bigint} */
function acr_redis__respMaxElems() {
  return 65536n;
}

/** Maximum single RESP header/simple line length before CRLF (64 KiB). */
/** @returns {bigint} */
function acr_redis__respMaxLineLen() {
  return 65536n;
}

/** Maximum consecutive out-of-band RESP3 Push frames skipped while awaiting one command reply. */
/** @returns {bigint} */
function acr_redis__respMaxPushSkip() {
  return 4096n;
}

/** Largest accepted per-request timeout-ms for Redis connections (1 hour); timeouts must be >= 1. */
/** @returns {bigint} */
function acr_redis__redisMaxTimeoutMs() {
  return 3600000n;
}

/** Default time redis-pool-cmd waits for a pool checkout before cancelling its queued request. */
/** @returns {bigint} */
function acr_redis__redisPoolCheckoutMs() {
  return 30000n;
}

/** Unified RESP3 and RESP2 value AST supporting all wire types. */
/** @typedef {{ tag: "AcrRedis__RespSimple", val: string } | { tag: "AcrRedis__RespError", val: string } | { tag: "AcrRedis__RespInt", val: bigint } | { tag: "AcrRedis__RespBulk", val: string } | { tag: "AcrRedis__RespNull" } | { tag: "AcrRedis__RespBool", val: boolean } | { tag: "AcrRedis__RespDouble", val: number } | { tag: "AcrRedis__RespBigNum", val: string } | { tag: "AcrRedis__RespBlobError", val: string } | { tag: "AcrRedis__RespVerbatim", enc: string, val: string } | { tag: "AcrRedis__RespArray", items: readonly AcrRedis__RespVal[] } | { tag: "AcrRedis__RespMap", entries: readonly [AcrRedis__RespVal, AcrRedis__RespVal][] } | { tag: "AcrRedis__RespSet", items: readonly AcrRedis__RespVal[] } | { tag: "AcrRedis__RespPush", items: readonly AcrRedis__RespVal[] }} AcrRedis__RespVal */
/** @param {string} val @returns {AcrRedis__RespVal} */
function AcrRedis__RespSimple(val) { return { tag: "AcrRedis__RespSimple", val }; }
/** @param {string} val @returns {AcrRedis__RespVal} */
function AcrRedis__RespError(val) { return { tag: "AcrRedis__RespError", val }; }
/** @param {bigint} val @returns {AcrRedis__RespVal} */
function AcrRedis__RespInt(val) { return { tag: "AcrRedis__RespInt", val }; }
/** @param {string} val @returns {AcrRedis__RespVal} */
function AcrRedis__RespBulk(val) { return { tag: "AcrRedis__RespBulk", val }; }
/** @returns {AcrRedis__RespVal} */
function AcrRedis__RespNull() { return { tag: "AcrRedis__RespNull" }; }
/** @param {boolean} val @returns {AcrRedis__RespVal} */
function AcrRedis__RespBool(val) { return { tag: "AcrRedis__RespBool", val }; }
/** @param {number} val @returns {AcrRedis__RespVal} */
function AcrRedis__RespDouble(val) { return { tag: "AcrRedis__RespDouble", val }; }
/** @param {string} val @returns {AcrRedis__RespVal} */
function AcrRedis__RespBigNum(val) { return { tag: "AcrRedis__RespBigNum", val }; }
/** @param {string} val @returns {AcrRedis__RespVal} */
function AcrRedis__RespBlobError(val) { return { tag: "AcrRedis__RespBlobError", val }; }
/** @param {string} enc @param {string} val @returns {AcrRedis__RespVal} */
function AcrRedis__RespVerbatim(enc, val) { return { tag: "AcrRedis__RespVerbatim", enc, val }; }
/** @param {readonly AcrRedis__RespVal[]} items @returns {AcrRedis__RespVal} */
function AcrRedis__RespArray(items) { return { tag: "AcrRedis__RespArray", items }; }
/** @param {readonly [AcrRedis__RespVal, AcrRedis__RespVal][]} entries @returns {AcrRedis__RespVal} */
function AcrRedis__RespMap(entries) { return { tag: "AcrRedis__RespMap", entries }; }
/** @param {readonly AcrRedis__RespVal[]} items @returns {AcrRedis__RespVal} */
function AcrRedis__RespSet(items) { return { tag: "AcrRedis__RespSet", items }; }
/** @param {readonly AcrRedis__RespVal[]} items @returns {AcrRedis__RespVal} */
function AcrRedis__RespPush(items) { return { tag: "AcrRedis__RespPush", items }; }

/** Typed request protocol sent to a Redis connection actor (RConnShutdown closes without a reply). */
/** @typedef {{ tag: "AcrRedis__RConnCmd", reply: Pid<AcrRedis__RedisConnReply>, ref: bigint, args: readonly string[] } | { tag: "AcrRedis__RConnPipeline", reply: Pid<AcrRedis__RedisConnReply>, ref: bigint, cmds: readonly (readonly string[])[] } | { tag: "AcrRedis__RConnClose", reply: Pid<AcrRedis__RedisConnReply>, ref: bigint } | { tag: "AcrRedis__RConnShutdown" }} AcrRedis__RedisConnMsg */
/** @param {Pid<AcrRedis__RedisConnReply>} reply @param {bigint} ref @param {readonly string[]} args @returns {AcrRedis__RedisConnMsg} */
function AcrRedis__RConnCmd(reply, ref, args) { return { tag: "AcrRedis__RConnCmd", reply, ref, args }; }
/** @param {Pid<AcrRedis__RedisConnReply>} reply @param {bigint} ref @param {readonly (readonly string[])[]} cmds @returns {AcrRedis__RedisConnMsg} */
function AcrRedis__RConnPipeline(reply, ref, cmds) { return { tag: "AcrRedis__RConnPipeline", reply, ref, cmds }; }
/** @param {Pid<AcrRedis__RedisConnReply>} reply @param {bigint} ref @returns {AcrRedis__RedisConnMsg} */
function AcrRedis__RConnClose(reply, ref) { return { tag: "AcrRedis__RConnClose", reply, ref }; }
/** @returns {AcrRedis__RedisConnMsg} */
function AcrRedis__RConnShutdown() { return { tag: "AcrRedis__RConnShutdown" }; }

/** Typed response protocol returned by a Redis connection actor. */
/** @typedef {{ tag: "AcrRedis__RConnValReply", ref: bigint, res: Result<AcrRedis__RespVal, string> } | { tag: "AcrRedis__RConnPipeReply", ref: bigint, res: Result<readonly AcrRedis__RespVal[], string> } | { tag: "AcrRedis__RConnCloseReply", ref: bigint, ok: boolean }} AcrRedis__RedisConnReply */
/** @param {bigint} ref @param {Result<AcrRedis__RespVal, string>} res @returns {AcrRedis__RedisConnReply} */
function AcrRedis__RConnValReply(ref, res) { return { tag: "AcrRedis__RConnValReply", ref, res }; }
/** @param {bigint} ref @param {Result<readonly AcrRedis__RespVal[], string>} res @returns {AcrRedis__RedisConnReply} */
function AcrRedis__RConnPipeReply(ref, res) { return { tag: "AcrRedis__RConnPipeReply", ref, res }; }
/** @param {bigint} ref @param {boolean} ok @returns {AcrRedis__RedisConnReply} */
function AcrRedis__RConnCloseReply(ref, ok) { return { tag: "AcrRedis__RConnCloseReply", ref, ok }; }

/** Handle wrapping a live Redis TCP connection actor and its per-request timeout. */
class AcrRedis__RedisConn {
  constructor(actor, timeoutMs) {
    this.actor = actor;
    this.timeoutMs = timeoutMs;
    Object.freeze(this);
  }
}

/**
 * Snapshot of pool accounting: idle and leased connections, open slots (idle + leased + pending
 * connects), queued waiters, in-flight background connects, and whether the pool is stopping.
 */
class AcrRedis__RedisPoolStats {
  constructor(idle, leased, open, waiters, pending, stopping) {
    this.idle = idle;
    this.leased = leased;
    this.open = open;
    this.waiters = waiters;
    this.pending = pending;
    this.stopping = stopping;
    Object.freeze(this);
  }
}

/**
 * Typed request protocol sent to a Redis connection pool manager actor. RPoolConnected is sent
 * only by the pool's own background connector actors.
 */
/** @typedef {{ tag: "AcrRedis__RPoolCheckout", reply: Pid<AcrRedis__RedisPoolReply>, ref: bigint } | { tag: "AcrRedis__RPoolCheckin", conn: AcrRedis__RedisConn } | { tag: "AcrRedis__RPoolDrop", conn: AcrRedis__RedisConn } | { tag: "AcrRedis__RPoolCancel", reply: Pid<AcrRedis__RedisPoolReply>, ref: bigint } | { tag: "AcrRedis__RPoolConnected", res: Result<AcrRedis__RedisConn, string> } | { tag: "AcrRedis__RPoolStats", reply: Pid<AcrRedis__RedisPoolReply>, ref: bigint } | { tag: "AcrRedis__RPoolStop", reply: Pid<AcrRedis__RedisPoolReply>, ref: bigint }} AcrRedis__RedisPoolMsg */
/** @param {Pid<AcrRedis__RedisPoolReply>} reply @param {bigint} ref @returns {AcrRedis__RedisPoolMsg} */
function AcrRedis__RPoolCheckout(reply, ref) { return { tag: "AcrRedis__RPoolCheckout", reply, ref }; }
/** @param {AcrRedis__RedisConn} conn @returns {AcrRedis__RedisPoolMsg} */
function AcrRedis__RPoolCheckin(conn) { return { tag: "AcrRedis__RPoolCheckin", conn }; }
/** @param {AcrRedis__RedisConn} conn @returns {AcrRedis__RedisPoolMsg} */
function AcrRedis__RPoolDrop(conn) { return { tag: "AcrRedis__RPoolDrop", conn }; }
/** @param {Pid<AcrRedis__RedisPoolReply>} reply @param {bigint} ref @returns {AcrRedis__RedisPoolMsg} */
function AcrRedis__RPoolCancel(reply, ref) { return { tag: "AcrRedis__RPoolCancel", reply, ref }; }
/** @param {Result<AcrRedis__RedisConn, string>} res @returns {AcrRedis__RedisPoolMsg} */
function AcrRedis__RPoolConnected(res) { return { tag: "AcrRedis__RPoolConnected", res }; }
/** @param {Pid<AcrRedis__RedisPoolReply>} reply @param {bigint} ref @returns {AcrRedis__RedisPoolMsg} */
function AcrRedis__RPoolStats(reply, ref) { return { tag: "AcrRedis__RPoolStats", reply, ref }; }
/** @param {Pid<AcrRedis__RedisPoolReply>} reply @param {bigint} ref @returns {AcrRedis__RedisPoolMsg} */
function AcrRedis__RPoolStop(reply, ref) { return { tag: "AcrRedis__RPoolStop", reply, ref }; }

/** Typed response protocol returned by a Redis connection pool manager actor. */
/** @typedef {{ tag: "AcrRedis__RPoolConnReply", ref: bigint, res: Result<AcrRedis__RedisConn, string> } | { tag: "AcrRedis__RPoolCancelAck", ref: bigint } | { tag: "AcrRedis__RPoolStatsReply", ref: bigint, stats: AcrRedis__RedisPoolStats } | { tag: "AcrRedis__RPoolStopReply", ref: bigint, ok: boolean }} AcrRedis__RedisPoolReply */
/** @param {bigint} ref @param {Result<AcrRedis__RedisConn, string>} res @returns {AcrRedis__RedisPoolReply} */
function AcrRedis__RPoolConnReply(ref, res) { return { tag: "AcrRedis__RPoolConnReply", ref, res }; }
/** @param {bigint} ref @returns {AcrRedis__RedisPoolReply} */
function AcrRedis__RPoolCancelAck(ref) { return { tag: "AcrRedis__RPoolCancelAck", ref }; }
/** @param {bigint} ref @param {AcrRedis__RedisPoolStats} stats @returns {AcrRedis__RedisPoolReply} */
function AcrRedis__RPoolStatsReply(ref, stats) { return { tag: "AcrRedis__RPoolStatsReply", ref, stats }; }
/** @param {bigint} ref @param {boolean} ok @returns {AcrRedis__RedisPoolReply} */
function AcrRedis__RPoolStopReply(ref, ok) { return { tag: "AcrRedis__RPoolStopReply", ref, ok }; }

/** Handle wrapping a running Redis connection pool manager actor. */
class AcrRedis__RedisPool {
  constructor(actor) {
    this.actor = actor;
    Object.freeze(this);
  }
}

/** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_redis____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/** Process-wide unique correlation ref via acr-make-ref (falling back to monotonic clock on stock runtime). */
// local
/** @caps (!io !actors) @returns {bigint} */
function acr_redis__freshRef() {
  const r = ref.acrMakeRef();
  if ((r === null)) {
    return sysTimeNs();
  } else {
    return r;
  }
}

/** Pre-allocated decimal strings for 0..63 to avoid per-token integer formatting allocations. */
// local
/** @returns {readonly string[]} */
function acr_redis__smallIntTable() {
  return ["0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63"];
}

/** Format integer n as decimal string, using the zero-alloc constant table for 0..63. */
// local
/** @param {bigint} n @returns {string} */
function acr_redis__intStr(n) {
  if (((n >= 0n) && (n < 64n))) {
    return al_vec_ref(acr_redis__smallIntTable(), n);
  } else {
    return al_str(n);
  }
}

/** Return t iff s can be framed as a RESP line: no CR or LF bytes and at most RESP-MAX-LINE-LEN bytes. */
// local
/** @param {string} s @returns {boolean} */
function acr_redis__lineSafeP(s) {
  return (
    al_bool((al_len(s) <= 65536n)) &&
    (al_bool((bytesFindByte(s, 0n, 13n) < 0n)) && al_bool((bytesFindByte(s, 0n, 10n) < 0n)))
  );
}

/** Push a length-prefixed blob (bulk string or blob error) onto reversed chunk list acc. */
// local
/** @param {string} prefix @param {string} s @param {readonly string[]} acc @returns {Result<readonly string[], string>} */
function acr_redis__pushBlob(prefix, s, acc) {
  const n = al_len(s);
  if ((n > 16777216n)) {
    return err("limit: RESP bulk payload exceeds 16 MiB");
  } else {
    return ok(cons("\r\n", cons(s, cons("\r\n", cons(acr_redis__intStr(n), cons(prefix, acc))))));
  }
}

/** Prepend reversed RespVal items tagged with depth onto worklist rest in wire order (O(1) stack). */
// local
/** @param {readonly AcrRedis__RespVal[]} rxs @param {bigint} depth @param {readonly [AcrRedis__RespVal, bigint][]} rest @returns {readonly [AcrRedis__RespVal, bigint][]} */
function acr_redis__pushEncItemsRev(rxs, depth, rest) {
  if ((rxs === null)) {
    return rest;
  } else {
    return acr_redis__pushEncItemsRev(tail(rxs), depth, cons(cons(head(rxs), depth), rest));
  }
}

/** Prepend reversed (key . val) RespVal pairs tagged with depth onto worklist rest so keys precede values (O(1) stack). */
// local
/** @param {readonly [AcrRedis__RespVal, AcrRedis__RespVal][]} rxs @param {bigint} depth @param {readonly [AcrRedis__RespVal, bigint][]} rest @returns {readonly [AcrRedis__RespVal, bigint][]} */
function acr_redis__pushEncPairsRev(rxs, depth, rest) {
  if ((rxs === null)) {
    return rest;
  } else {
    const kv = head(rxs);
    return acr_redis__pushEncPairsRev(tail(rxs), depth, cons(cons(head(kv), depth), cons(cons(tail(kv), depth), rest)));
  }
}

/** Strictly self-tail-recursive explicit-worklist RESP3 encoder (O(1) stack under Wasm32 --wasm-no-tail-call). */
// local
/** @param {readonly [AcrRedis__RespVal, bigint][]} work @param {readonly string[]} acc @returns {Result<readonly string[], string>} */
function acr_redis__encodeStackLoop(work, acc) {
  if ((work === null)) {
    return ok(acc);
  } else {
    const item = head(work);
    const v = head(item);
    const depth = tail(item);
    const tail_2 = tail(work);
    if ((depth > 64n)) {
      return err("limit: RESP nesting depth exceeds 64");
    } else {
      const __xar_m = v;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespSimple")) {
        const s = __xar_m.val;
        if (al_truthy(acr_redis__lineSafeP(s))) {
          return acr_redis__encodeStackLoop(tail_2, cons("\r\n", cons(s, cons("+", acc))));
        } else {
          return err("protocol: CR/LF in RESP simple string");
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespError")) {
        const s = __xar_m.val;
        if (al_truthy(acr_redis__lineSafeP(s))) {
          return acr_redis__encodeStackLoop(tail_2, cons("\r\n", cons(s, cons("-", acc))));
        } else {
          return err("protocol: CR/LF in RESP simple error");
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespInt")) {
        const n = __xar_m.val;
        return acr_redis__encodeStackLoop(tail_2, cons("\r\n", cons(acr_redis__intStr(n), cons(":", acc))));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespBulk")) {
        const s = __xar_m.val;
        const __xar_m_2 = acr_redis__pushBlob("$", s, acc);
        if (false) {
          return err(e);
        }
        if (false) {
          return acr_redis__encodeStackLoop(tail_2, acc1);
        }
        return null;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespNull")) {
        return acr_redis__encodeStackLoop(tail_2, cons("_\r\n", acc));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespBool")) {
        const b = __xar_m.val;
        return acr_redis__encodeStackLoop(tail_2, cons((al_truthy(b) ? "#t\r\n" : "#f\r\n"), acc));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespDouble")) {
        const d = __xar_m.val;
        const s = f64ToStr(d);
        const __xar_m_2 = acr_redis__parseRespDouble(s);
        if (false) {
          return err("protocol: RESP3 double has no valid wire form");
        }
        if (false) {
          return acr_redis__encodeStackLoop(tail_2, cons("\r\n", cons(s, cons(",", acc))));
        }
        return null;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespBigNum")) {
        const s = __xar_m.val;
        if ((al_truthy(acr_redis__lineSafeP(s)) && al_truthy(acr_redis__validBignumP(s)))) {
          return acr_redis__encodeStackLoop(tail_2, cons("\r\n", cons(s, cons("(", acc))));
        } else {
          return err("protocol: invalid RESP3 bignum");
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespBlobError")) {
        const s = __xar_m.val;
        const __xar_m_2 = acr_redis__pushBlob("!", s, acc);
        if (false) {
          return err(e);
        }
        if (false) {
          return acr_redis__encodeStackLoop(tail_2, acc1);
        }
        return null;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespVerbatim")) {
        const enc = __xar_m.enc;
        const s = __xar_m.val;
        if ((!(al_len(enc) === 3n))) {
          return err("protocol: RESP3 verbatim encoding must be 3 bytes");
        } else {
          const n = al_wrap((4n + al_len(s)));
          if ((n > 16777216n)) {
            return err("limit: RESP bulk payload exceeds 16 MiB");
          } else {
            return acr_redis__encodeStackLoop(tail_2, cons(
              "\r\n",
              cons(s, cons(":", cons(enc, cons("\r\n", cons(acr_redis__intStr(n), cons("=", acc))))))
            ));
          }
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespArray")) {
        const items = __xar_m.items;
        const cnt = al_len(items);
        if ((cnt > 65536n)) {
          return err("limit: RESP aggregate exceeds 65536 elements");
        } else {
          return acr_redis__encodeStackLoop(acr_redis__pushEncItemsRev(reverse(items), al_wrap((depth + 1n)), tail_2), cons("\r\n", cons(acr_redis__intStr(cnt), cons("*", acc))));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespMap")) {
        const entries = __xar_m.entries;
        const cnt = al_len(entries);
        if ((cnt > 65536n)) {
          return err("limit: RESP aggregate exceeds 65536 elements");
        } else {
          return acr_redis__encodeStackLoop(acr_redis__pushEncPairsRev(reverse(entries), al_wrap((depth + 1n)), tail_2), cons("\r\n", cons(acr_redis__intStr(cnt), cons("%", acc))));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespSet")) {
        const items = __xar_m.items;
        const cnt = al_len(items);
        if ((cnt > 65536n)) {
          return err("limit: RESP aggregate exceeds 65536 elements");
        } else {
          return acr_redis__encodeStackLoop(acr_redis__pushEncItemsRev(reverse(items), al_wrap((depth + 1n)), tail_2), cons("\r\n", cons(acr_redis__intStr(cnt), cons("~", acc))));
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespPush")) {
        const items = __xar_m.items;
        const cnt = al_len(items);
        if ((cnt > 65536n)) {
          return err("limit: RESP aggregate exceeds 65536 elements");
        } else {
          return acr_redis__encodeStackLoop(acr_redis__pushEncItemsRev(reverse(items), al_wrap((depth + 1n)), tail_2), cons("\r\n", cons(acr_redis__intStr(cnt), cons(">", acc))));
        }
      }
      return null;
    }
  }
}

/** Encode one RespVal at nesting depth onto reversed chunk list acc using O(1) call stack. */
// local
/** @param {AcrRedis__RespVal} v @param {bigint} depth @param {readonly string[]} acc @returns {Result<readonly string[], string>} */
function acr_redis__encodeDepthAcc(v, depth, acc) {
  return acr_redis__encodeStackLoop([cons(v, depth)], acc);
}

/** Encode any RespVal into canonical RESP3 wire bytes in a single pass, or (Err msg) on error. */
/** @param {AcrRedis__RespVal} v @returns {Result<string, string>} */
function acr_redis__respEncode(v) {
  const __xar_m = v;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespSimple")) {
    const s = __xar_m.val;
    if (al_truthy(acr_redis__lineSafeP(s))) {
      return ok(("+" + s + "\r\n"));
    } else {
      return err("protocol: CR/LF in RESP simple string");
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespError")) {
    const s = __xar_m.val;
    if (al_truthy(acr_redis__lineSafeP(s))) {
      return ok(("-" + s + "\r\n"));
    } else {
      return err("protocol: CR/LF in RESP simple error");
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespInt")) {
    const n = __xar_m.val;
    return ok((":" + acr_redis__intStr(n) + "\r\n"));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespBulk")) {
    const s = __xar_m.val;
    const n = al_len(s);
    if ((n > 16777216n)) {
      return err("limit: RESP bulk payload exceeds 16 MiB");
    } else {
      return ok(("$" + acr_redis__intStr(n) + "\r\n" + s + "\r\n"));
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespNull")) {
    return ok("_\r\n");
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RespBool")) {
    const b = __xar_m.val;
    return ok((al_truthy(b) ? "#t\r\n" : "#f\r\n"));
  }
  const __xar_m_2 = acr_redis__encodeDepthAcc(v, 0n, null);
  if (false) {
    return err(e);
  }
  if (false) {
    return ok(bytesConcat(reverse(chunks)));
  }
  return null;
}

/** Push bulk string argument tokens onto reversed chunk list acc. */
// local
/** @param {readonly string[]} args @param {readonly string[]} acc @returns {readonly string[]} */
function acr_redis__pushCmdArgs(args, acc) {
  if ((args === null)) {
    return acc;
  } else {
    const a = head(args);
    return acr_redis__pushCmdArgs(tail(args), cons("\r\n", cons(a, cons("\r\n", cons(acr_redis__intStr(al_len(a)), cons("$", acc))))));
  }
}

/**
 * Encode a Redis command (list of argument strings) as a RESP array of length-prefixed bulk strings,
 * which is binary-safe and therefore immune to CRLF frame injection. Fast-paths 1..4 arg commands.
 */
/** @param {readonly string[]} args @returns {string} */
function acr_redis__respEncodeCmd(args) {
  if ((args === null)) {
    return "*0\r\n";
  } else {
    const a0 = head(args);
    const r1 = tail(args);
    if ((r1 === null)) {
      return ("*1\r\n$" + acr_redis__intStr(al_len(a0)) + "\r\n" + a0 + "\r\n");
    } else {
      const a1 = head(r1);
      const r2 = tail(r1);
      if ((r2 === null)) {
        return ("*2\r\n$" + acr_redis__intStr(al_len(a0)) + "\r\n" + a0 + "\r\n$" + acr_redis__intStr(al_len(a1)) + "\r\n" + a1 + "\r\n");
      } else {
        const a2 = head(r2);
        const r3 = tail(r2);
        if ((r3 === null)) {
          return ("*3\r\n$" + acr_redis__intStr(al_len(a0)) + "\r\n" + a0 + "\r\n$" + acr_redis__intStr(al_len(a1)) + "\r\n" + a1 + "\r\n$" + acr_redis__intStr(al_len(a2)) + "\r\n" + a2 + "\r\n");
        } else {
          const a3 = head(r3);
          const r4 = tail(r3);
          if ((r4 === null)) {
            return ("*4\r\n$" + acr_redis__intStr(al_len(a0)) + "\r\n" + a0 + "\r\n$" + acr_redis__intStr(al_len(a1)) + "\r\n" + a1 + "\r\n$" + acr_redis__intStr(al_len(a2)) + "\r\n" + a2 + "\r\n$" + acr_redis__intStr(al_len(a3)) + "\r\n" + a3 + "\r\n");
          } else {
            return bytesConcat(reverse(acr_redis__pushCmdArgs(args, cons("\r\n", cons(acr_redis__intStr(al_len(args)), ["*"])))));
          }
        }
      }
    }
  }
}

/**
 * Find the next CRLF starting at pos within limit bytes, rejecting bare CR or LF inside the line.
 * Returns >= 0 on found, -1 if incomplete, -2 if line exceeds limit, -3 on bare CR or LF.
 */
// local
/** @param {string} buf @param {bigint} n @param {bigint} pos @param {bigint} limit @returns {bigint} */
function acr_redis__findCrlf(buf, n, pos, limit) {
  const cr = bytesFindByte(buf, pos, 13n);
  const lf = bytesFindByte(buf, pos, 10n);
  if (((lf >= 0n) && ((cr < 0n) || (lf < cr)))) {
    if ((al_wrap((lf - pos)) > limit)) {
      return -2n;
    } else {
      return -3n;
    }
  } else if ((cr < 0n)) {
    if ((al_wrap((n - pos)) > limit)) {
      return -2n;
    } else {
      return -1n;
    }
  } else if ((al_wrap((cr - pos)) > limit)) {
    return -2n;
  } else if ((al_wrap((cr + 1n)) >= n)) {
    return -1n;
  } else if ((al_at(buf, al_wrap((cr + 1n))) === 10n)) {
    return cr;
  } else {
    return -3n;
  }
}

/** Strictly parse decimal digits in s[pos..end) by accumulating negative values so -2^60 fits exactly. */
// local
/** @param {string} s @param {bigint} pos @param {bigint} end @param {boolean} neg @param {bigint} acc @returns {Result<bigint, string>} */
function acr_redis__parseStrictIntLoop(s, pos, end, neg, acc) {
  if ((pos === end)) {
    return ok((al_truthy(neg) ? acc : al_wrap((0n - acc))));
  } else {
    const c = al_at(s, pos);
    if (((c < 48n) || (c > 57n))) {
      return err("protocol: invalid integer digit in RESP frame");
    } else {
      const d = al_wrap((c - 48n));
      const maxLast = (al_truthy(neg) ? 6n : 5n);
      if (((acc < -115292150460684697n) || ((acc === -115292150460684697n) && (d > maxLast)))) {
        return err("limit: RESP integer overflows 61-bit i64");
      } else {
        return acr_redis__parseStrictIntLoop(s, al_wrap((pos + 1n)), end, neg, al_wrap((al_wrap((acc * 10n)) - d)));
      }
    }
  }
}

/**
 * Strictly parse an exact signed 61-bit decimal integer from s[start..end) with zero slicing
 * (non-empty, optional leading '-' or '+').
 */
// local
/** @param {string} s @param {bigint} start @param {bigint} end @returns {Result<bigint, string>} */
function acr_redis__parseStrictIntRange(s, start, end) {
  if ((start >= end)) {
    return err("protocol: empty integer in RESP frame");
  } else if ((al_at(s, start) === 45n)) {
    if ((al_wrap((start + 1n)) === end)) {
      return err("protocol: lone minus sign in RESP integer");
    } else {
      return acr_redis__parseStrictIntLoop(s, al_wrap((start + 1n)), end, true, 0n);
    }
  } else if ((al_at(s, start) === 43n)) {
    if ((al_wrap((start + 1n)) === end)) {
      return err("protocol: lone plus sign in RESP integer");
    } else {
      return acr_redis__parseStrictIntLoop(s, al_wrap((start + 1n)), end, null, 0n);
    }
  } else {
    return acr_redis__parseStrictIntLoop(s, start, end, null, 0n);
  }
}

/**
 * Parse a non-negative RESP length directly from s[start..end) with zero slicing, rejecting '+'
 * signs, '-0', and negative lengths other than literal "-1" when allow-neg1 is true.
 */
// local
/** @param {string} s @param {bigint} start @param {bigint} end @param {boolean} allowNeg1 @returns {Result<bigint, string>} */
function acr_redis__parseRespLenRange(s, start, end, allowNeg1) {
  if ((start >= end)) {
    return err("protocol: empty length in RESP frame");
  } else if ((al_truthy(allowNeg1) &&
    (al_wrap((end - start)) === 2n) &&
    (al_at(s, start) === 45n) &&
    (al_at(s, al_wrap((start + 1n))) === 49n))) {
    return ok(-1n);
  } else if ((al_at(s, start) === 45n)) {
    return err("protocol: invalid negative RESP length");
  } else if ((al_at(s, start) === 43n)) {
    return err("protocol: invalid signed RESP length");
  } else {
    return acr_redis__parseStrictIntLoop(s, start, end, null, 0n);
  }
}

/** Verify that s is a syntactically valid decimal big number (optional '-' or '+', 1+ ASCII digits). */
// local
/** @param {string} s @param {bigint} pos @param {bigint} n @returns {boolean} */
function acr_redis__validBignumLoop(s, pos, n) {
  if ((pos === n)) {
    return true;
  } else {
    const c = al_at(s, pos);
    if (((c >= 48n) && (c <= 57n))) {
      return acr_redis__validBignumLoop(s, al_wrap((pos + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Validate a RESP3 BigNumber payload string. */
// local
/** @param {string} s @returns {boolean} */
function acr_redis__validBignumP(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else if (((al_at(s, 0n) === 45n) || (al_at(s, 0n) === 43n))) {
    return ((n > 1n) ? acr_redis__validBignumLoop(s, 1n, n) : null);
  } else {
    return acr_redis__validBignumLoop(s, 0n, n);
  }
}

/** Return the index of the first non-digit byte in s at or after pos (n when all digits). */
// local
/** @param {string} s @param {bigint} pos @param {bigint} n @returns {bigint} */
function acr_redis__skipDigits(s, pos, n) {
  if (((pos < n) && (al_at(s, pos) >= 48n) && (al_at(s, pos) <= 57n))) {
    return acr_redis__skipDigits(s, al_wrap((pos + 1n)), n);
  } else {
    return pos;
  }
}

/** Validate the exponent tail `[eE][+-]?digit+` (or nothing) of a RESP3 double starting at pos. */
// local
/** @param {string} s @param {bigint} pos @param {bigint} n @returns {boolean} */
function acr_redis__validDoubleExp(s, pos, n) {
  if ((pos === n)) {
    return true;
  } else if ((!((al_at(s, pos) === 101n) || (al_at(s, pos) === 69n)))) {
    return null;
  } else {
    const p1 = al_wrap((pos + 1n));
    const p2 = (((p1 < n) && ((al_at(s, p1) === 43n) || (al_at(s, p1) === 45n))) ? al_wrap((p1 + 1n)) : p1);
    const p3 = acr_redis__skipDigits(s, p2, n);
    return (al_bool((p3 > p2)) && al_bool((p3 === n)));
  }
}

/** Validate a finite RESP3 double `[+-]?digit+(.digit+)?([eE][+-]?digit+)?` before calling f64. */
// local
/** @param {string} s @returns {boolean} */
function acr_redis__validDoubleP(s) {
  const n = al_len(s);
  const p0 = (((n > 0n) && ((al_at(s, 0n) === 45n) || (al_at(s, 0n) === 43n))) ? 1n : 0n);
  const p1 = acr_redis__skipDigits(s, p0, n);
  if ((p1 === p0)) {
    return null;
  } else if (((p1 < n) && (al_at(s, p1) === 46n))) {
    const p2 = acr_redis__skipDigits(s, al_wrap((p1 + 1n)), n);
    return ((p2 > al_wrap((p1 + 1n))) ? acr_redis__validDoubleExp(s, p2, n) : null);
  } else {
    return acr_redis__validDoubleExp(s, p1, n);
  }
}

/** Parse a RESP3 double payload (supporting inf, +inf, -inf, nan, and finite decimal/scientific forms). */
// local
/** @param {string} s @returns {Result<number, string>} */
function acr_redis__parseRespDouble(s) {
  if ((al_equal(s, "inf") || al_equal(s, "+inf"))) {
    return ok(f64("inf"));
  } else if (al_equal(s, "-inf")) {
    return ok(f64("-inf"));
  } else if (al_equal(s, "nan")) {
    return ok(f64("nan"));
  } else if (al_truthy(acr_redis__validDoubleP(s))) {
    return ok(f64(s));
  } else {
    return err("protocol: invalid RESP3 double literal");
  }
}

/** Decode a length-prefixed bulk payload starting after the header CRLF. */
// local
/** @param {string} buf @param {bigint} n @param {bigint} bodyStart @param {bigint} blen @returns {Result<[string, bigint], string>} */
function acr_redis__decodeBulkPayload(buf, n, bodyStart, blen) {
  if ((blen > 16777216n)) {
    return err("limit: RESP bulk length exceeds 16 MiB");
  } else if ((blen < 0n)) {
    return err("protocol: invalid negative RESP bulk length");
  } else if ((al_wrap((al_wrap((bodyStart + blen)) + 2n)) > n)) {
    return err("incomplete: bulk payload truncated");
  } else {
    const end = al_wrap((bodyStart + blen));
    if (((al_at(buf, end) === 13n) && (al_at(buf, al_wrap((end + 1n))) === 10n))) {
      return ok(cons(al_sub(buf, bodyStart, end), al_wrap((end + 2n))));
    } else {
      return err("protocol: missing CRLF after RESP bulk payload");
    }
  }
}

/** Unwrap Result bindings sequentially, short-circuiting immediately on Err. */
// macro
function acr_redis__letOk(bnds, ...body) {
  const go = ((self, bs) => {
    if ((bs === null)) {
      if ((tail(body) === null)) {
        return head(body);
      } else {
        return cons(sym("progn"), body);
      }
    } else {
      const v = head(head(bs));
      const expr = head(tail(head(bs)));
      return [
        sym("match"),
        expr,
        [[sym("err"), sym("__e")], [sym("err"), sym("__e")]],
        [[sym("ok"), v], self(self, tail(bs))]
      ];
    }
  });
  return go(go, bnds);
}

/** Find the header CRLF at lstart, binding cr-var on success or returning the standard RESP header Err. */
// macro
function acr_redis__withCrlf(crVar, buf, n, lstart, body) {
  return [
    sym("let"),
    [[crVar, [sym("find-crlf"), buf, n, lstart, 65536n]]],
    [
      sym("cond"),
      [[sym("fx="), crVar, -1n], [sym("err"), "incomplete: header line awaiting CRLF"]],
      [[sym("fx="), crVar, -2n], [sym("err"), "limit: RESP header line exceeds 64 KiB"]],
      [[sym("fx="), crVar, -3n], [sym("err"), "protocol: bare CR or LF in RESP header line"]],
      [true, body]
    ]
  ];
}

/** Emit an inline bounds + CRLF check for a fast-path RESP bulk string slice. */
// macro
function acr_redis__decodeBulkSlice(buf, n, bstart, blen) {
  return [
    sym("let*"),
    [[sym("__bl"), blen], [sym("__bs"), bstart], [sym("__end"), [sym("fx+"), sym("__bs"), sym("__bl")]]],
    [
      sym("cond"),
      [
        [sym("fx>"), [sym("fx+"), sym("__end"), 2n], n],
        [sym("err"), "incomplete: bulk payload truncated"]
      ],
      [
        [
          sym("and"),
          [sym("fx="), [sym("byte"), buf, sym("__end")], 13n],
          [sym("fx="), [sym("byte"), buf, [sym("fx+"), sym("__end"), 1n]], 10n]
        ],
        [
          sym("ok"),
          [
            sym("cons"),
            [sym("respbulk"), [sym("sub"), buf, sym("__bs"), sym("__end")]],
            [sym("fx+"), sym("__end"), 2n]
          ]
        ]
      ],
      [true, [sym("err"), "protocol: missing CRLF after RESP bulk payload"]]
    ]
  ];
}

/**
 * Explicit continuation frame for O(1)-stack RESP3 aggregate decoding under Wasm32 --wasm-no-tail-call.
 * DecSeq kind: 0 = RespArray, 1 = RespSet, 2 = RespPush.
 */
/** @typedef {{ tag: "AcrRedis__DecSeq", kind: bigint, rem: bigint, items: readonly AcrRedis__RespVal[] } | { tag: "AcrRedis__DecMap", rem: bigint, key: (AcrRedis__RespVal | null), entries: readonly [AcrRedis__RespVal, AcrRedis__RespVal][] } | { tag: "AcrRedis__DecAttr", remVals: bigint }} AcrRedis__RespDecFrame */
/** @param {bigint} kind @param {bigint} rem @param {readonly AcrRedis__RespVal[]} items @returns {AcrRedis__RespDecFrame} */
function AcrRedis__DecSeq(kind, rem, items) { return { tag: "AcrRedis__DecSeq", kind, rem, items }; }
/** @param {bigint} rem @param {(AcrRedis__RespVal | null)} key @param {readonly [AcrRedis__RespVal, AcrRedis__RespVal][]} entries @returns {AcrRedis__RespDecFrame} */
function AcrRedis__DecMap(rem, key, entries) { return { tag: "AcrRedis__DecMap", rem, key, entries }; }
/** @param {bigint} remVals @returns {AcrRedis__RespDecFrame} */
function AcrRedis__DecAttr(remVals) { return { tag: "AcrRedis__DecAttr", remVals }; }

/** Wrap a completed sequence of RESP items according to DecSeq kind (0=Array, 1=Set, 2=Push). */
// local
/** @param {bigint} kind @param {readonly AcrRedis__RespVal[]} items @returns {AcrRedis__RespVal} */
function acr_redis__wrapSeqVal(kind, items) {
  if ((kind === 0n)) {
    return AcrRedis__RespArray(items);
  } else if ((kind === 1n)) {
    return AcrRedis__RespSet(items);
  } else {
    return AcrRedis__RespPush(items);
  }
}

/** Unwind completed aggregate frames after decoding one RespVal; returns (values done? top-val frames depth). */
// local
/** @param {AcrRedis__RespVal} val @param {readonly AcrRedis__RespDecFrame[]} frames @param {bigint} depth @returns {[boolean, AcrRedis__RespVal, readonly AcrRedis__RespDecFrame[], bigint]} */
function acr_redis__deliverRespFrames(val, frames, depth) {
  if ((frames === null)) {
    return [true, val, null, depth];
  } else {
    const top = head(frames);
    const rest = tail(frames);
    const __xar_m = top;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__DecSeq")) {
      const kind = __xar_m.kind;
      const rem = __xar_m.rem;
      const items = __xar_m.items;
      const items1 = cons(val, items);
      const rem1 = al_wrap((rem - 1n));
      if ((rem1 === 0n)) {
        return acr_redis__deliverRespFrames(acr_redis__wrapSeqVal(kind, reverse(items1)), rest, al_wrap((depth - 1n)));
      } else {
        return [null, val, cons(AcrRedis__DecSeq(kind, rem1, items1), rest), depth];
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__DecMap")) {
      const rem = __xar_m.rem;
      const key = __xar_m.key;
      const entries = __xar_m.entries;
      if ((key === null)) {
        return [null, val, cons(AcrRedis__DecMap(rem, val, entries), rest), depth];
      } else {
        const entries1 = cons(cons(key, val), entries);
        const rem1 = al_wrap((rem - 1n));
        if ((rem1 === 0n)) {
          return acr_redis__deliverRespFrames(AcrRedis__RespMap(reverse(entries1)), rest, al_wrap((depth - 1n)));
        } else {
          return [null, val, cons(AcrRedis__DecMap(rem1, null, entries1), rest), depth];
        }
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__DecAttr")) {
      const remVals = __xar_m.remVals;
      if ((remVals === 0n)) {
        return acr_redis__deliverRespFrames(val, rest, al_wrap((depth - 1n)));
      } else {
        return [null, val, cons(AcrRedis__DecAttr(al_wrap((remVals - 1n))), rest), depth];
      }
    }
    return null;
  }
}

/** General bulk string decoder fallback after prefix '$' when length is not 1-2 ASCII digits. */
// local
/** @param {string} buf @param {bigint} n @param {bigint} lstart @returns {Result<[AcrRedis__RespVal, bigint], string>} */
function acr_redis__decodeBulkSlow(buf, n, lstart) {
  return acr_redis__withCrlf(cr, buf, n, lstart, acr_redis__letOk((blen(acr_redis__parseRespLenRange(buf, lstart, cr, true)))(), (
    (blen === -1n)
      ? ok(cons(AcrRedis__RespNull(), al_wrap((cr + 2n))))
      : acr_redis__letOk((p(acr_redis__decodeBulkPayload(buf, n, al_wrap((cr + 2n)), blen)))(), ok(cons(AcrRedis__RespBulk(head(p)), tail(p))))
  )));
}

/**
 * Fast-path bulk string decode after prefix '$': handles 1-digit and 2-digit lengths without
 * calling find-crlf or allocating intermediate Result/pair wrappers.
 */
// local
/** @param {string} buf @param {bigint} n @param {bigint} lstart @returns {Result<[AcrRedis__RespVal, bigint], string>} */
function acr_redis__decodeBulkFast(buf, n, lstart) {
  const b0 = ((lstart < n) ? al_at(buf, lstart) : -1n);
  if (((b0 >= 48n) && (b0 <= 57n) && (al_wrap((lstart + 2n)) < n))) {
    const b1 = al_at(buf, al_wrap((lstart + 1n)));
    if (((b1 === 13n) && (al_at(buf, al_wrap((lstart + 2n))) === 10n))) {
      return acr_redis__decodeBulkSlice(buf, n, al_wrap((lstart + 3n)), al_wrap((b0 - 48n)));
    } else if (((b1 >= 48n) &&
      (b1 <= 57n) &&
      (al_wrap((lstart + 3n)) < n) &&
      (al_at(buf, al_wrap((lstart + 2n))) === 13n) &&
      (al_at(buf, al_wrap((lstart + 3n))) === 10n))) {
      return acr_redis__decodeBulkSlice(buf, n, al_wrap((lstart + 4n)), al_wrap((al_wrap((al_wrap((b0 - 48n)) * 10n)) + al_wrap((b1 - 48n)))));
    } else {
      return acr_redis__decodeBulkSlow(buf, n, lstart);
    }
  } else {
    return acr_redis__decodeBulkSlow(buf, n, lstart);
  }
}

/** Decode one leaf (non-aggregate) RESP3/RESP2 frame whose header line spans buf[lstart..cr). */
// local
/** @param {bigint} prefix @param {string} buf @param {bigint} n @param {bigint} lstart @param {bigint} cr @param {bigint} next @returns {Result<[AcrRedis__RespVal, bigint], string>} */
function acr_redis__decodeLeafFrame(prefix, buf, n, lstart, cr, next) {
  if ((prefix === 43n)) {
    return ok(cons(AcrRedis__RespSimple(al_sub(buf, lstart, cr)), next));
  } else if ((prefix === 58n)) {
    return acr_redis__letOk((v(acr_redis__parseStrictIntRange(buf, lstart, cr)))(), ok(cons(AcrRedis__RespInt(v), next)));
  } else if ((prefix === 45n)) {
    return ok(cons(AcrRedis__RespError(al_sub(buf, lstart, cr)), next));
  } else if ((prefix === 95n)) {
    if ((cr === lstart)) {
      return ok(cons(AcrRedis__RespNull(), next));
    } else {
      return err("protocol: non-empty RESP3 null frame");
    }
  } else if ((prefix === 35n)) {
    if ((al_wrap((cr - lstart)) === 1n)) {
      const bc = al_at(buf, lstart);
      if ((bc === 116n)) {
        return ok(cons(AcrRedis__RespBool(true), next));
      } else if ((bc === 102n)) {
        return ok(cons(AcrRedis__RespBool(null), next));
      } else {
        return err("protocol: invalid RESP3 boolean (expected t or f)");
      }
    } else {
      return err("protocol: invalid RESP3 boolean (expected t or f)");
    }
  } else if ((prefix === 44n)) {
    return acr_redis__letOk((d(acr_redis__parseRespDouble(al_sub(buf, lstart, cr))))(), ok(cons(AcrRedis__RespDouble(d), next)));
  } else if ((prefix === 40n)) {
    const line = al_sub(buf, lstart, cr);
    if (al_truthy(acr_redis__validBignumP(line))) {
      return ok(cons(AcrRedis__RespBigNum(line), next));
    } else {
      return err("protocol: invalid RESP3 bignum");
    }
  } else if ((prefix === 33n)) {
    return acr_redis__letOk((blen(acr_redis__parseRespLenRange(buf, lstart, cr, null)))(p(acr_redis__decodeBulkPayload(buf, n, next, blen))), ok(cons(AcrRedis__RespBlobError(head(p)), tail(p))));
  } else if ((prefix === 61n)) {
    return acr_redis__letOk((blen(acr_redis__parseRespLenRange(buf, lstart, cr, null)))(), (
      (blen < 4n)
        ? err("protocol: RESP3 verbatim length < 4")
        : acr_redis__letOk((p(acr_redis__decodeBulkPayload(buf, n, next, blen)))(), (() => {
          const body = head(p);
          if ((!(al_at(body, 3n) === 58n))) {
            return err("protocol: RESP3 verbatim missing ':' separator");
          } else {
            return ok(cons(AcrRedis__RespVerbatim(al_sub(body, 0n, 3n), al_sub(body, 4n, al_len(body))), tail(p)));
          }
        })())
    ));
  } else {
    return err("protocol: unknown RESP prefix byte");
  }
}

/** Strictly self-tail-recursive explicit-stack RESP3/RESP2 decoder (O(1) stack on Wasm32 --wasm-no-tail-call). */
// local
/** @param {string} buf @param {bigint} n @param {bigint} pos @param {bigint} depth @param {readonly AcrRedis__RespDecFrame[]} frames @returns {Result<[AcrRedis__RespVal, bigint], string>} */
function acr_redis__decodeRespLoop(buf, n, pos, depth, frames) {
  if ((depth > 64n)) {
    return err("limit: RESP nesting depth exceeds 64");
  } else if ((pos >= n)) {
    return err("incomplete: empty buffer");
  } else {
    const prefix = al_at(buf, pos);
    const lstart = al_wrap((pos + 1n));
    if ((prefix === 36n)) {
      return acr_redis__letOk((p(acr_redis__decodeBulkFast(buf, n, lstart)))(), (() => {
        const [done, v, fs, d1] = acr_redis__deliverRespFrames(head(p), frames, depth);
        if (al_truthy(done)) {
          return ok(cons(v, tail(p)));
        } else {
          return acr_redis__decodeRespLoop(buf, n, tail(p), d1, fs);
        }
      })());
    } else {
      return acr_redis__withCrlf(cr, buf, n, lstart, (() => {
        const next = al_wrap((cr + 2n));
        if (((prefix === 42n) || (prefix === 126n) || (prefix === 62n))) {
          return acr_redis__letOk((cnt(acr_redis__parseRespLenRange(buf, lstart, cr, al_bool((prefix === 42n)))))(), (((prefix === 42n) && (cnt === -1n)) ? (() => {
            const [done, v, fs, d1] = acr_redis__deliverRespFrames(AcrRedis__RespNull(), frames, depth);
            if (al_truthy(done)) {
              return ok(cons(v, next));
            } else {
              return acr_redis__decodeRespLoop(buf, n, next, d1, fs);
            }
          })() : (((cnt < 0n) || (cnt > 65536n)) ? err(((prefix === 42n) ? "limit: RESP array length out of bounds" : ((prefix === 126n) ? "limit: RESP3 set length out of bounds" : "limit: RESP3 push length out of bounds"))) : ((cnt === 0n) ? (() => {
            const emptyV = ((prefix === 42n) ? AcrRedis__RespArray(null) : ((prefix === 126n) ? AcrRedis__RespSet(null) : AcrRedis__RespPush(null)));
            const [done, v, fs, d1] = acr_redis__deliverRespFrames(emptyV, frames, depth);
            if (al_truthy(done)) {
              return ok(cons(v, next));
            } else {
              return acr_redis__decodeRespLoop(buf, n, next, d1, fs);
            }
          })() : (() => {
            const kind = ((prefix === 42n) ? 0n : ((prefix === 126n) ? 1n : 2n));
            return acr_redis__decodeRespLoop(buf, n, next, al_wrap((depth + 1n)), cons(AcrRedis__DecSeq(kind, cnt, null), frames));
          })()))));
        } else if ((prefix === 37n)) {
          return acr_redis__letOk((cnt(acr_redis__parseRespLenRange(buf, lstart, cr, null)))(), (((cnt < 0n) || (cnt > 65536n)) ? err("limit: RESP3 map length out of bounds") : ((cnt === 0n) ? (() => {
            const [done, v, fs, d1] = acr_redis__deliverRespFrames(AcrRedis__RespMap(null), frames, depth);
            if (al_truthy(done)) {
              return ok(cons(v, next));
            } else {
              return acr_redis__decodeRespLoop(buf, n, next, d1, fs);
            }
          })() : acr_redis__decodeRespLoop(buf, n, next, al_wrap((depth + 1n)), cons(AcrRedis__DecMap(cnt, null, null), frames)))));
        } else if ((prefix === 124n)) {
          return acr_redis__letOk((cnt(acr_redis__parseRespLenRange(buf, lstart, cr, null)))(), (
            ((cnt < 0n) || (cnt > 65536n))
              ? err("limit: RESP3 attribute length out of bounds")
              : acr_redis__decodeRespLoop(buf, n, next, al_wrap((depth + 1n)), cons(AcrRedis__DecAttr(al_wrap((cnt << 1n))), frames))
          ));
        } else {
          return acr_redis__letOk((p(acr_redis__decodeLeafFrame(prefix, buf, n, lstart, cr, next)))(), (() => {
            const [done, v, fs, d1] = acr_redis__deliverRespFrames(head(p), frames, depth);
            if (al_truthy(done)) {
              return ok(cons(v, tail(p)));
            } else {
              return acr_redis__decodeRespLoop(buf, n, tail(p), d1, fs);
            }
          })());
        }
      })());
    }
  }
}

/** Decode one RESP3/RESP2 frame at pos with explicit nesting depth guard in O(1) call stack. */
// local
/** @param {string} buf @param {bigint} n @param {bigint} pos @param {bigint} depth @returns {Result<[AcrRedis__RespVal, bigint], string>} */
function acr_redis__decodeRespDepth(buf, n, pos, depth) {
  return acr_redis__decodeRespLoop(buf, n, pos, depth, null);
}

/** Decode one RESP3/RESP2 frame starting at pos, returning (Ok (cons RespVal next-pos)). */
/** @param {string} buf @param {bigint} pos @returns {Result<[AcrRedis__RespVal, bigint], string>} */
function acr_redis__respDecodeAt(buf, pos) {
  if ((pos < 0n)) {
    return err("protocol: negative decode offset");
  } else {
    return acr_redis__decodeRespDepth(buf, al_len(buf), pos, 0n);
  }
}

/** Decode a single RESP3/RESP2 frame from buf starting at offset 0. */
/** @param {string} buf @returns {Result<AcrRedis__RespVal, string>} */
function acr_redis__respDecode(buf) {
  return acr_redis__letOk((p(acr_redis__respDecodeAt(buf, 0n)))(), ok(head(p)));
}

/** Return t iff err starts with "incomplete:" (meaning more TCP bytes are required). */
// local
/** @param {string} err @returns {boolean} */
function acr_redis__errIncompleteP(err) {
  return stringEqAt(err, 0n, "incomplete:");
}

/** Monotonic deadline in nanoseconds timeout-ms from now. */
// local
/** @param {bigint} timeoutMs @caps !io @returns {bigint} */
function acr_redis__deadlineAfter(timeoutMs) {
  return al_wrap((sysTimeNs() + al_wrap((timeoutMs * 1000000n))));
}

/** Milliseconds left before deadline (rounded up), or 0 once it has passed. */
// local
/** @param {bigint} deadline @caps !io @returns {bigint} */
function acr_redis__remainingMs(deadline) {
  const left = al_wrap((deadline - sysTimeNs()));
  if ((left <= 0n)) {
    return 0n;
  } else {
    return al_wrap((al_wrap(al_div(left, 1000000n)) + 1n));
  }
}

/** Write all bytes of data to fd before deadline, returning t on full write. */
// local
/** @param {bigint} fd @param {string} data @param {bigint} deadline @caps !io @returns {boolean} */
function acr_redis__tcpWriteAll(fd, data, deadline) {
  const tmo = acr_redis__remainingMs(deadline);
  if ((tmo <= 0n)) {
    return null;
  } else {
    const w = net.acrTcpWriteOpt(fd, data, tmo);
    return (al_bool((!(w === null))) && al_bool((w === al_len(data))));
  }
}

/** Join a newest-first chunk list into one buffer with a single copy. */
// local
/** @param {readonly string[]} chunks @returns {string} */
function acr_redis__joinChunks(chunks) {
  if ((tail(chunks) === null)) {
    return head(chunks);
  } else {
    return bytesConcat(reverse(chunks));
  }
}

/**
 * Incremental O(N) RESP2/RESP3 frame-completion scanner for trickled reads (avoids O(N^2) buffer copy & re-parse).
 * status: 0 = need more bytes, 1 = frame complete or malformed (join chunks once and run resp-decode-at).
 */
class AcrRedis__RespScan {
  constructor(status, rem, skip, lineChunks, lineLen, prevCr) {
    this.status = status;
    this.rem = rem;
    this.skip = skip;
    this.lineChunks = lineChunks;
    this.lineLen = lineLen;
    this.prevCr = prevCr;
    Object.freeze(this);
  }
}

/** Construct a terminal RespScan signaling resp-fill to join once and run resp-decode-at. */
// local
/** @returns {AcrRedis__RespScan} */
function acr_redis__respScanDone() {
  return acr_redis__makeRespscan(1n, 0n, 0n, null, 0n, null);
}

/** Advance RespScan over one complete CRLF-terminated header line s[lo..hi). */
// local
/** @param {string} s @param {bigint} lo @param {bigint} hi @param {bigint} rem @returns {AcrRedis__RespScan} */
function acr_redis__respScanLineRange(s, lo, hi, rem) {
  if ((lo >= hi)) {
    return acr_redis__respScanDone();
  } else {
    const prefix = al_at(s, lo);
    const lstart = al_wrap((lo + 1n));
    if (((prefix === 36n) || (prefix === 33n) || (prefix === 61n))) {
      const __xar_m = acr_redis__parseRespLenRange(s, lstart, hi, al_bool((prefix === 36n)));
      if (false) {
        return acr_redis__respScanDone();
      }
      if (false) {
        if (((prefix === 36n) && (blen === -1n))) {
          const rem1 = al_wrap((rem - 1n));
          if ((rem1 <= 0n)) {
            return acr_redis__respScanDone();
          } else {
            return acr_redis__makeRespscan(0n, rem1, 0n, null, 0n, null);
          }
        } else if (((blen < 0n) || (blen > 16777216n))) {
          return acr_redis__respScanDone();
        } else {
          return acr_redis__makeRespscan(0n, rem, al_wrap((blen + 2n)), null, 0n, null);
        }
      }
      return null;
    } else if (((prefix === 42n) || (prefix === 126n) || (prefix === 62n))) {
      const __xar_m = acr_redis__parseRespLenRange(s, lstart, hi, al_bool((prefix === 42n)));
      if (false) {
        return acr_redis__respScanDone();
      }
      if (false) {
        if (((prefix === 42n) && (cnt === -1n))) {
          const rem1 = al_wrap((rem - 1n));
          if ((rem1 <= 0n)) {
            return acr_redis__respScanDone();
          } else {
            return acr_redis__makeRespscan(0n, rem1, 0n, null, 0n, null);
          }
        } else if (((cnt < 0n) || (cnt > 65536n))) {
          return acr_redis__respScanDone();
        } else {
          const rem1 = al_wrap((al_wrap((rem - 1n)) + cnt));
          if (((rem1 <= 0n) || (rem1 > 16842768n))) {
            return acr_redis__respScanDone();
          } else {
            return acr_redis__makeRespscan(0n, rem1, 0n, null, 0n, null);
          }
        }
      }
      return null;
    } else if (((prefix === 37n) || (prefix === 124n))) {
      const __xar_m = acr_redis__parseRespLenRange(s, lstart, hi, null);
      if (false) {
        return acr_redis__respScanDone();
      }
      if (false) {
        if (((cnt < 0n) || (cnt > 65536n))) {
          return acr_redis__respScanDone();
        } else {
          const rem1 = al_wrap((((prefix === 37n) ? al_wrap((rem - 1n)) : rem) + al_wrap((cnt << 1n))));
          if (((rem1 <= 0n) || (rem1 > 16842768n))) {
            return acr_redis__respScanDone();
          } else {
            return acr_redis__makeRespscan(0n, rem1, 0n, null, 0n, null);
          }
        }
      }
      return null;
    } else if (((prefix === 43n) ||
      (prefix === 45n) ||
      (prefix === 58n) ||
      (prefix === 95n) ||
      (prefix === 35n) ||
      (prefix === 44n) ||
      (prefix === 40n))) {
      const rem1 = al_wrap((rem - 1n));
      if ((rem1 <= 0n)) {
        return acr_redis__respScanDone();
      } else {
        return acr_redis__makeRespscan(0n, rem1, 0n, null, 0n, null);
      }
    } else {
      return acr_redis__respScanDone();
    }
  }
}

/** Incrementally scan newly arrived chunk[pos..n) in O(|chunk|), skipping bulk payloads in O(1). */
// local
/** @param {AcrRedis__RespScan} sc @param {string} chunk @param {bigint} pos @param {bigint} n @returns {AcrRedis__RespScan} */
function acr_redis__respScanChunk(sc, chunk, pos, n) {
  if (((!(acr_redis__respscanStatus(sc) === 0n)) || (pos >= n))) {
    return sc;
  } else if ((acr_redis__respscanSkip(sc) > 0n)) {
    const avail = al_wrap((n - pos));
    const sk = acr_redis__respscanSkip(sc);
    if ((avail < sk)) {
      return acr_redis__respscanWithSkip(sc, al_wrap((sk - avail)));
    } else {
      const rem1 = al_wrap((acr_redis__respscanRem(sc) - 1n));
      if ((rem1 <= 0n)) {
        return acr_redis__respScanDone();
      } else {
        return acr_redis__respScanChunk(acr_redis__makeRespscan(0n, rem1, 0n, null, 0n, null), chunk, al_wrap((pos + sk)), n);
      }
    }
  } else if ((al_truthy(acr_redis__respscanPrevCr(sc)) && (al_at(chunk, pos) === 10n))) {
    const raw = acr_redis__joinChunks(acr_redis__respscanLineChunks(sc));
    const rlen = al_len(raw);
    const sc1 = acr_redis__respScanLineRange(raw, 0n, ((rlen > 0n) ? al_wrap((rlen - 1n)) : 0n), acr_redis__respscanRem(sc));
    return acr_redis__respScanChunk(sc1, chunk, al_wrap((pos + 1n)), n);
  } else {
    const lf = bytesFindByte(chunk, pos, 10n);
    const lcs = acr_redis__respscanLineChunks(sc);
    const llen = acr_redis__respscanLineLen(sc);
    if ((lf < 0n)) {
      const nl = al_wrap((llen + al_wrap((n - pos))));
      if ((nl > 65538n)) {
        return acr_redis__respScanDone();
      } else {
        const seg = ((pos === 0n) ? chunk : al_sub(chunk, pos, n));
        return acr_redis__makeRespscan(
          0n,
          acr_redis__respscanRem(sc),
          0n,
          cons(seg, lcs),
          nl,
          al_bool((al_at(chunk, al_wrap((n - 1n))) === 13n))
        );
      }
    } else if (((lf > pos) && (al_at(chunk, al_wrap((lf - 1n))) === 13n))) {
      const sc1 = (
        (lcs === null)
          ? acr_redis__respScanLineRange(chunk, pos, al_wrap((lf - 1n)), acr_redis__respscanRem(sc))
          : (() => {
            const line = acr_redis__joinChunks(cons(al_sub(chunk, pos, al_wrap((lf - 1n))), lcs));
            return acr_redis__respScanLineRange(line, 0n, al_len(line), acr_redis__respscanRem(sc));
          })()
      );
      return acr_redis__respScanChunk(sc1, chunk, al_wrap((lf + 1n)), n);
    } else {
      const nl = al_wrap((llen + al_wrap((al_wrap((lf + 1n)) - pos))));
      if ((nl > 65538n)) {
        return acr_redis__respScanDone();
      } else {
        return acr_redis__respScanChunk(acr_redis__makeRespscan(
          0n,
          acr_redis__respscanRem(sc),
          0n,
          cons(al_sub(chunk, pos, al_wrap((lf + 1n))), lcs),
          nl,
          null
        ), chunk, al_wrap((lf + 1n)), n);
      }
    }
  }
}

/** Read one socket chunk into chunks before deadline, advancing RespScan and continuing resp-fill. */
// local
/** @param {bigint} fd @param {readonly string[]} chunks @param {bigint} total @param {AcrRedis__RespScan} sc @param {bigint} deadline @param {boolean} blocking @caps !io @returns {Result<[AcrRedis__RespVal, [string, bigint]], string>} */
function acr_redis__respFillRead(fd, chunks, total, sc, deadline, blocking) {
  const tmo = (al_truthy(blocking) ? acr_redis__remainingMs(deadline) : 0n);
  const remCap = al_wrap((16842768n - total));
  const sk = acr_redis__respscanSkip(sc);
  const remExact = (((sk > 0n) && (acr_redis__respscanRem(sc) === 1n)) ? sk : remCap);
  const want0 = ((remExact < remCap) ? remExact : remCap);
  const want = ((want0 > 65536n) ? 65536n : ((want0 < 1n) ? 1n : want0));
  if ((al_truthy(blocking) && (tmo <= 0n))) {
    return err("io: Redis request deadline exceeded");
  } else {
    const chunk = net.acrTcpReadOpt(fd, want, tmo);
    if ((chunk === null)) {
      if (al_truthy(blocking)) {
        return err("io: TCP read timeout or error");
      } else {
        return acr_redis__respFillRead(fd, chunks, total, sc, deadline, true);
      }
    } else if ((al_len(chunk) === 0n)) {
      const joined = acr_redis__joinChunks(chunks);
      const __xar_m = acr_redis__respDecodeAt(joined, 0n);
      if (false) {
        return ok(cons(head(p), cons(joined, tail(p))));
      }
      if (false) {
        if (al_truthy(acr_redis__errIncompleteP(e))) {
          return err("io: unexpected EOF from Redis server");
        } else {
          return err(e);
        }
      }
      return null;
    } else {
      const cn = al_len(chunk);
      const sc1 = acr_redis__respScanChunk(sc, chunk, 0n, cn);
      return acr_redis__respFill(fd, cons(chunk, chunks), al_wrap((total + cn)), sc1, deadline, null);
    }
  }
}

/**
 * Self-tail-recursive RESP read/decode loop: accumulates trickled chunks without intermediate copies
 * or re-parses, joining and invoking resp-decode-at once when RespScan marks the frame complete (O(N)).
 * On an incomplete decode after a scanner stop, forces a blocking socket read via resp-fill-read so
 * the loop can never spin without I/O progress or bypass deadline.
 */
// local
/** @param {bigint} fd @param {readonly string[]} chunks @param {bigint} total @param {AcrRedis__RespScan} sc @param {bigint} deadline @param {boolean} blocking @caps !io @returns {Result<[AcrRedis__RespVal, [string, bigint]], string>} */
function acr_redis__respFill(fd, chunks, total, sc, deadline, blocking) {
  if (((!(acr_redis__respscanStatus(sc) === 0n)) || (total >= 16842768n))) {
    const joined = acr_redis__joinChunks(chunks);
    const __xar_m = acr_redis__respDecodeAt(joined, 0n);
    if (false) {
      return ok(cons(head(p), cons(joined, tail(p))));
    }
    if (false) {
      if (al_truthy(acr_redis__errIncompleteP(e))) {
        if ((total >= 16842768n)) {
          return err("limit: RESP frame buffer exceeded 16 MiB");
        } else {
          const sc2 = acr_redis__respScanChunk(acr_redis__makeRespscan(0n, 1n, 0n, null, 0n, null), joined, 0n, total);
          return acr_redis__respFillRead(fd, [joined], total, sc2, deadline, true);
        }
      } else {
        return err(e);
      }
    }
    return null;
  } else {
    return acr_redis__respFillRead(fd, chunks, total, sc, deadline, blocking);
  }
}

/**
 * Read one complete RESP frame at cursor cur (buffer . offset). Frames already buffered decode in
 * place without copying; otherwise the unread tail is compacted once and more bytes are read.
 */
// local
/** @param {bigint} fd @param {[string, bigint]} cur @param {bigint} deadline @caps !io @returns {Result<[AcrRedis__RespVal, [string, bigint]], string>} */
function acr_redis__readOneResp(fd, cur, deadline) {
  const buf = cur[0];
  const pos = cur[1];
  const __xar_m = acr_redis__respDecodeAt(buf, pos);
  if (false) {
    return ok(cons(head(p), cons(buf, tail(p))));
  }
  if (false) {
    if (al_truthy(acr_redis__errIncompleteP(e))) {
      const rest = ((pos === 0n) ? buf : al_sub(buf, pos, al_len(buf)));
      const rlen = al_len(rest);
      const sc0 = acr_redis__respScanChunk(acr_redis__makeRespscan(0n, 1n, 0n, null, 0n, null), rest, 0n, rlen);
      return acr_redis__respFill(fd, ((rlen === 0n) ? null : [rest]), rlen, sc0, deadline, true);
    } else {
      return err(e);
    }
  }
  return null;
}

/**
 * Read the reply to one command, skipping (at most RESP-MAX-PUSH-SKIP) out-of-band RESP3 Push frames
 * so unsolicited pushes never shift command/reply correlation.
 */
// local
/** @param {bigint} fd @param {[string, bigint]} cur @param {bigint} deadline @param {bigint} skipped @caps !io @returns {Result<[AcrRedis__RespVal, [string, bigint]], string>} */
function acr_redis__readReply(fd, cur, deadline, skipped) {
  const __xar_m = acr_redis__readOneResp(fd, cur, deadline);
  if (false) {
    return err(e);
  }
  if (false) {
    const __xar_m_2 = head(p);
    if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrRedis__RespPush")) {
      if ((skipped >= 4096n)) {
        return err("limit: too many out-of-band RESP3 push frames");
      } else {
        return acr_redis__readReply(fd, tail(p), deadline, al_wrap((skipped + 1n)));
      }
    }
    return ok(p);
  }
  return null;
}

/** Read rem consecutive command replies for a pipelined batch, returning the replies and the cursor. */
// local
/** @param {bigint} fd @param {[string, bigint]} cur @param {bigint} deadline @param {bigint} rem @param {readonly AcrRedis__RespVal[]} acc @caps !io @returns {Result<[readonly AcrRedis__RespVal[], [string, bigint]], string>} */
function acr_redis__readNResps(fd, cur, deadline, rem, acc) {
  if ((rem === 0n)) {
    return ok(cons(reverse(acc), cur));
  } else {
    const __xar_m = acr_redis__readReply(fd, cur, deadline, 0n);
    if (false) {
      return err(e);
    }
    if (false) {
      return acr_redis__readNResps(fd, tail(p), deadline, al_wrap((rem - 1n)), cons(head(p), acc));
    }
    return null;
  }
}

/** Compact a cursor to its unread tail, copying at most once per request. */
// local
/** @param {[string, bigint]} cur @returns {string} */
function acr_redis__curRest(cur) {
  const buf = cur[0];
  const pos = cur[1];
  if ((pos === 0n)) {
    return buf;
  } else if ((pos >= al_len(buf))) {
    return "";
  } else {
    return al_sub(buf, pos, al_len(buf));
  }
}

/**
 * Reject an empty Redis command locally (Redis does not reply to *0, which would otherwise stall
 * until timeout), without capping argument count or argument size below what Redis accepts.
 */
// local
/** @param {readonly string[]} args @returns {(string | null)} */
function acr_redis__validateCmdArgs(args) {
  if ((args === null)) {
    return "protocol: empty Redis command";
  } else {
    return null;
  }
}

/** Reject any empty command inside a pipelined batch so reply framing stays aligned with cmds. */
// local
/** @param {readonly (readonly string[])[]} cmds @returns {(string | null)} */
function acr_redis__validatePipelineCmds(cmds) {
  if ((cmds === null)) {
    return null;
  } else if ((head(cmds) === null)) {
    return "protocol: empty Redis command";
  } else {
    return acr_redis__validatePipelineCmds(tail(cmds));
  }
}

/** Encode a list of Redis commands into one contiguous pipelined byte buffer in a single pass. */
// local
/** @param {readonly (readonly string[])[]} cmds @param {readonly string[]} acc @returns {string} */
function acr_redis__encodePipeline(cmds, acc) {
  if ((cmds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const args = head(cmds);
    return acr_redis__encodePipeline(tail(cmds), acr_redis__pushCmdArgs(args, cons("\r\n", cons(acr_redis__intStr(al_len(args)), cons("*", acc)))));
  }
}

/**
 * Tail-recursive Wave-T9A connection actor owning the TCP socket fd and leftover read buffer.
 * Each request runs against one monotonic deadline of timeout-ms covering its write and all reads.
 */
// local
/** @param {bigint} fd @param {string} buf @param {bigint} timeoutMs @param {boolean} closed @caps (!io !actors) @returns {string} */
function acr_redis__redisConnLoop(fd, buf, timeoutMs, closed) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRedis__RConnCmd")) {
    const reply = __xar_msg.reply;
    const ref_2 = __xar_msg.ref;
    const args = __xar_msg.args;
    const verr = acr_redis__validateCmdArgs(args);
    if (al_truthy(closed)) {
      send(reply, AcrRedis__RConnValReply(ref_2, err("io: connection closed")));
      return acr_redis__redisConnLoop(fd, buf, timeoutMs, true);
    } else if ((!(verr === null))) {
      send(reply, AcrRedis__RConnValReply(ref_2, err(verr)));
      return acr_redis__redisConnLoop(fd, buf, timeoutMs, null);
    } else {
      const wire = acr_redis__respEncodeCmd(args);
      const deadline = acr_redis__deadlineAfter(timeoutMs);
      if ((!(al_truthy(acr_redis__tcpWriteAll(fd, wire, deadline))))) {
        net.acrTcpClose(fd);
        send(reply, AcrRedis__RConnValReply(ref_2, err("io: TCP write failed")));
        return acr_redis__redisConnLoop(fd, "", timeoutMs, true);
      } else {
        const __xar_m = acr_redis__readReply(fd, cons(buf, 0n), deadline, 0n);
        if (false) {
          send(reply, AcrRedis__RConnValReply(ref_2, ok(head(p))));
          return acr_redis__redisConnLoop(fd, acr_redis__curRest(tail(p)), timeoutMs, null);
        }
        if (false) {
          net.acrTcpClose(fd);
          send(reply, AcrRedis__RConnValReply(ref_2, err(e)));
          return acr_redis__redisConnLoop(fd, "", timeoutMs, true);
        }
        return null;
      }
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRedis__RConnPipeline")) {
    const reply = __xar_msg.reply;
    const ref_2 = __xar_msg.ref;
    const cmds = __xar_msg.cmds;
    const verr = ((cmds === null) ? null : acr_redis__validatePipelineCmds(cmds));
    if (al_truthy(closed)) {
      send(reply, AcrRedis__RConnPipeReply(ref_2, err("io: connection closed")));
      return acr_redis__redisConnLoop(fd, buf, timeoutMs, true);
    } else if ((cmds === null)) {
      send(reply, AcrRedis__RConnPipeReply(ref_2, ok(null)));
      return acr_redis__redisConnLoop(fd, buf, timeoutMs, null);
    } else if ((!(verr === null))) {
      send(reply, AcrRedis__RConnPipeReply(ref_2, err(verr)));
      return acr_redis__redisConnLoop(fd, buf, timeoutMs, null);
    } else {
      const wire = acr_redis__encodePipeline(cmds, null);
      const deadline = acr_redis__deadlineAfter(timeoutMs);
      if ((!(al_truthy(acr_redis__tcpWriteAll(fd, wire, deadline))))) {
        net.acrTcpClose(fd);
        send(reply, AcrRedis__RConnPipeReply(ref_2, err("io: TCP pipeline write failed")));
        return acr_redis__redisConnLoop(fd, "", timeoutMs, true);
      } else {
        const __xar_m = acr_redis__readNResps(fd, cons(buf, 0n), deadline, al_len(cmds), null);
        if (false) {
          send(reply, AcrRedis__RConnPipeReply(ref_2, ok(head(p))));
          return acr_redis__redisConnLoop(fd, acr_redis__curRest(tail(p)), timeoutMs, null);
        }
        if (false) {
          net.acrTcpClose(fd);
          send(reply, AcrRedis__RConnPipeReply(ref_2, err(e)));
          return acr_redis__redisConnLoop(fd, "", timeoutMs, true);
        }
        return null;
      }
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRedis__RConnClose")) {
    const reply = __xar_msg.reply;
    const ref_2 = __xar_msg.ref;
    if ((!al_truthy(closed))) {
      net.acrTcpClose(fd);
    }
    send(reply, AcrRedis__RConnCloseReply(ref_2, true));
    return sym("closed");
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRedis__RConnShutdown")) {
    if ((!al_truthy(closed))) {
      net.acrTcpClose(fd);
    }
    return sym("closed");
  }
  return null;
}

/**
 * Open a non-blocking ACR TCP connection to a Redis server at host:port and spawn its actor.
 * timeout-ms (1..REDIS-MAX-TIMEOUT-MS) bounds the connect and every later request end to end.
 */
/** @param {string} host @param {bigint} port @param {bigint} timeoutMs @caps (!io !actors) @returns {Result<AcrRedis__RedisConn, string>} */
function acr_redis__redisConnect(host, port, timeoutMs) {
  if (((timeoutMs < 1n) || (timeoutMs > 3600000n))) {
    return err("io: Redis timeout-ms must be in 1..3600000");
  } else {
    const fd = net.acrTcpConnectOpt(host, port, timeoutMs);
    if ((fd === null)) {
      return err("io: failed to connect to Redis server");
    } else {
      const actor = spawn(
        (() => {
          return acr_redis__redisConnLoop(fd, "", timeoutMs, null);
        }),
        null
      );
      return ok(acr_redis__makeRedisconn(actor, timeoutMs));
    }
  }
}

/** Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack. */
// local
/** @param {AcrRedis__RedisConn} conn @returns {bigint} */
function acr_redis__replyWaitMs(conn) {
  return al_wrap((al_wrap((2n * acr_redis__redisconnTimeoutMs(conn))) + 1000n));
}

/** Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller. */
// local
/** @caps !actors @returns {boolean} */
function acr_redis__drainConnReplies() {
  const got = (() => {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RConnValReply")) {
        return true;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RConnPipeReply")) {
        return true;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RConnCloseReply")) {
        return true;
      }
      return null;
    }
  })();
  if (al_truthy(got)) {
    return acr_redis__drainConnReplies();
  } else {
    return true;
  }
}

/** Await RConnValReply matching ref from actor up to rem ms, probing actor liveness on exponential slices. */
// local
/** @param {Pid<AcrRedis__RedisConnMsg>} actor @param {bigint} ref @param {bigint} slice @param {bigint} rem @param {Result<AcrRedis__RespVal, string>} deadVal @param {Result<AcrRedis__RespVal, string>} timeoutVal @caps !actors @returns {Result<AcrRedis__RespVal, string>} */
function acr_redis__awaitRconnVal(actor, ref, slice, rem, deadVal, timeoutVal) {
  const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return cons(null, timeoutVal);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RConnValReply")) {
        const r = __xar_m.ref;
        const val = __xar_m.res;
        if ((r === ref)) {
          return cons(true, val);
        }
      }
      return null;
    }
  })();
  if (al_truthy(head(got))) {
    return tail(got);
  } else if ((al_wrap((rem - w)) <= 0n)) {
    return timeoutVal;
  } else if (al_truthy(acr_redis____acr_rt_pid_alive(actor))) {
    return acr_redis__awaitRconnVal(actor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)), deadVal, timeoutVal);
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return deadVal;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RConnValReply")) {
        const r = __xar_m.ref;
        const val = __xar_m.res;
        if ((r === ref)) {
          return val;
        }
      }
      return null;
    }
  }
}

/** Await RConnPipeReply matching ref from actor up to rem ms, probing actor liveness on exponential slices. */
// local
/** @param {Pid<AcrRedis__RedisConnMsg>} actor @param {bigint} ref @param {bigint} slice @param {bigint} rem @param {Result<readonly AcrRedis__RespVal[], string>} deadVal @param {Result<readonly AcrRedis__RespVal[], string>} timeoutVal @caps !actors @returns {Result<readonly AcrRedis__RespVal[], string>} */
function acr_redis__awaitRconnPipe(actor, ref, slice, rem, deadVal, timeoutVal) {
  const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return cons(null, timeoutVal);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RConnPipeReply")) {
        const r = __xar_m.ref;
        const val = __xar_m.res;
        if ((r === ref)) {
          return cons(true, val);
        }
      }
      return null;
    }
  })();
  if (al_truthy(head(got))) {
    return tail(got);
  } else if ((al_wrap((rem - w)) <= 0n)) {
    return timeoutVal;
  } else if (al_truthy(acr_redis____acr_rt_pid_alive(actor))) {
    return acr_redis__awaitRconnPipe(actor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)), deadVal, timeoutVal);
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return deadVal;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RConnPipeReply")) {
        const r = __xar_m.ref;
        const val = __xar_m.res;
        if ((r === ref)) {
          return val;
        }
      }
      return null;
    }
  }
}

/**
 * Emit a synchronous Redis connection-actor RPC: fast-fail if dead, drain stale replies, send req,
 * and await matching ref via sliced liveness probing (zero leaked monitors).
 */
// macro
function acr_redis__connRpc(conn, reqCtor, reqArgs, awaitFn, deadVal, timeoutVal) {
  return [
    sym("let"),
    [[sym("actor"), [sym("redisconn-actor"), conn]]],
    [
      sym("if"),
      [sym("not"), [sym("__acr_rt_pid_alive"), sym("actor")]],
      deadVal,
      [
        sym("progn"),
        [sym("drain-conn-replies")],
        [
          sym("let"),
          [[sym("ref"), [sym("fresh-ref")]], [sym("wait"), [sym("reply-wait-ms"), conn]]],
          [sym("send"), sym("actor"), cons(reqCtor, cons([sym("self")], cons(sym("ref"), reqArgs)))],
          [awaitFn, sym("actor"), sym("ref"), 25n, sym("wait"), deadVal, timeoutVal]
        ]
      ]
    ]
  ];
}

/** Run a Redis command and match its RespVal against clauses, mapping RespError/RespBlobError/unexpected to Err. */
// macro
function acr_redis__redisCmdMatch(conn, cmdExpr, cmdName, ...clauses) {
  return [
    sym("let-ok"),
    [[sym("__v"), [sym("redis-cmd"), conn, cmdExpr]]],
    cons(
      sym("match"),
      cons(
        sym("__v"),
        append(
          clauses,
          [
            [[sym("resperror"), sym("__msg")], [sym("err"), sym("__msg")]],
            [[sym("respbloberror"), sym("__msg")], [sym("err"), sym("__msg")]],
            [sym("_"), [sym("err"), ("protocol: unexpected RESP type for " + cmdName)]]
          ]
        )
      )
    )
  ];
}

/** Execute a raw Redis command (list of argument strings) and return the decoded RespVal. */
/** @param {AcrRedis__RedisConn} conn @param {readonly string[]} args @caps (!io !actors) @returns {Result<AcrRedis__RespVal, string>} */
function acr_redis__redisCmd(conn, args) {
  return acr_redis__connRpc(conn, acr_redis__rconncmd, args(), acr_redis__awaitRconnVal, err("io: connection closed"), err("io: redis-cmd actor reply timeout"));
}

/** Execute GET key, returning (Ok nil) on RESP null, (Ok val) on string, or (Err msg). */
/** @param {AcrRedis__RedisConn} conn @param {string} key @caps (!io !actors) @returns {Result<(string | null), string>} */
function acr_redis__redisGet(conn, key) {
  return acr_redis__redisCmdMatch(conn, ["GET", key], "GET", AcrRedis__RespNull()(ok(null)), AcrRedis__RespBulk(s)(ok(s)), AcrRedis__RespSimple(s)(ok(s)));
}

/** Execute SET key val, returning (Ok t) on success or (Err msg) on error. */
/** @param {AcrRedis__RedisConn} conn @param {string} key @param {string} val @caps (!io !actors) @returns {Result<boolean, string>} */
function acr_redis__redisSet(conn, key, val) {
  return acr_redis__redisCmdMatch(conn, ["SET", key, val], "SET", AcrRedis__RespSimple(s)((al_equal(s, "OK") ? ok(true) : err(s))), AcrRedis__RespBulk(s)((al_equal(s, "OK") ? ok(true) : err(s))));
}

/** Execute DEL key, returning the integer count of removed keys. */
/** @param {AcrRedis__RedisConn} conn @param {string} key @caps (!io !actors) @returns {Result<bigint, string>} */
function acr_redis__redisDel(conn, key) {
  return acr_redis__redisCmdMatch(conn, ["DEL", key], "DEL", AcrRedis__RespInt(n)(ok(n)));
}

/** Execute INCR key, returning the incremented integer value. */
/** @param {AcrRedis__RedisConn} conn @param {string} key @caps (!io !actors) @returns {Result<bigint, string>} */
function acr_redis__redisIncr(conn, key) {
  return acr_redis__redisCmdMatch(conn, ["INCR", key], "INCR", AcrRedis__RespInt(n)(ok(n)));
}

/** Send a batch of Redis commands in a single TCP write and return all RespVal replies in order. */
/** @param {AcrRedis__RedisConn} conn @param {readonly (readonly string[])[]} cmds @caps (!io !actors) @returns {Result<readonly AcrRedis__RespVal[], string>} */
function acr_redis__redisPipeline(conn, cmds) {
  return acr_redis__connRpc(conn, acr_redis__rconnpipeline, cmds(), acr_redis__awaitRconnPipe, err("io: connection closed"), err("io: redis-pipeline actor reply timeout"));
}

/**
 * Close the underlying Redis TCP connection, stop its connection actor, and consume its DOWN so
 * subsequent operations observe the closed actor immediately with zero stale mail.
 */
/** @param {AcrRedis__RedisConn} conn @caps (!io !actors) @returns {boolean} */
function acr_redis__redisClose(conn) {
  const actor = acr_redis__redisconnActor(conn);
  if ((!al_truthy(acr_redis____acr_rt_pid_alive(actor)))) {
    return null;
  } else {
    acr_redis__drainConnReplies();
    const ref_2 = acr_redis__freshRef();
    const wait = acr_redis__replyWaitMs(conn);
    monitor(actor);
    send(actor, AcrRedis__RConnClose(self(), ref_2));
    const __xar_msg = recvTimeout(wait); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RConnCloseReply")) {
        const r = __xar_m.ref;
        const ok = __xar_m.ok;
        if ((r === ref_2)) {
          {
            const __xar_msg_2 = recvTimeout(2000n); // recv-match
            if (__xar_msg_2 === null) {
              null;
            } else {
              const __xar_m_2 = __xar_msg_2[1];
              if (((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null)))) &&
                ((p) => al_equal(p, actor))(head(tail(__xar_m_2))))) {
                const p = head(tail(__xar_m_2));
                true;
              }
            }
          }
          return ok;
        }
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, actor)) {
          return null;
        }
      }
      return null;
    }
  }
}

/** Static pool configuration used by background connector actors. */
class AcrRedis__PoolCfg {
  constructor(host, port, timeoutMs, size) {
    this.host = host;
    this.port = port;
    this.timeoutMs = timeoutMs;
    this.size = size;
    Object.freeze(this);
  }
}

/** Queued pool checkout request: the caller pid and its per-request correlation ref. */
class AcrRedis__PoolWaiter {
  constructor(reply, ref) {
    this.reply = reply;
    this.ref = ref;
    Object.freeze(this);
  }
}

/** Active lease: the monitored caller holding conn under checkout ref. */
class AcrRedis__PoolLease {
  constructor(holder, ref, conn) {
    this.holder = holder;
    this.ref = ref;
    this.conn = conn;
    Object.freeze(this);
  }
}

/**
 * Pool manager state. open counts idle + leased + pending connects and never exceeds the pool size;
 * waiters are newest-first; mons lists callers already monitored for crash cleanup.
 */
class AcrRedis__PoolSt {
  constructor(idle, waiters, leases, open, pending, mons, stopping) {
    this.idle = idle;
    this.waiters = waiters;
    this.leases = leases;
    this.open = open;
    this.pending = pending;
    this.mons = mons;
    this.stopping = stopping;
    Object.freeze(this);
  }
}

/** Ask a connection actor to close its socket and exit without waiting (never blocks the pool loop). */
// local
/** @param {AcrRedis__RedisConn} c @caps !actors @returns {boolean} */
function acr_redis__shutdownConn(c) {
  send(acr_redis__redisconnActor(c), AcrRedis__RConnShutdown());
  return true;
}

/** Shut down every RedisConn in a list without waiting. */
// local
/** @param {readonly AcrRedis__RedisConn[]} xs @caps !actors @returns {boolean} */
function acr_redis__shutdownConnList(xs) {
  if ((xs === null)) {
    return true;
  } else {
    acr_redis__shutdownConn(head(xs));
    return acr_redis__shutdownConnList(tail(xs));
  }
}

/** Open count Redis connections upfront for a pool, shutting down partial connections on failure. */
// local
/** @param {string} host @param {bigint} port @param {bigint} timeoutMs @param {bigint} rem @param {readonly AcrRedis__RedisConn[]} acc @caps (!io !actors) @returns {Result<readonly AcrRedis__RedisConn[], string>} */
function acr_redis__openPoolConns(host, port, timeoutMs, rem, acc) {
  if ((rem <= 0n)) {
    return ok(reverse(acc));
  } else {
    const __xar_m = acr_redis__redisConnect(host, port, timeoutMs);
    if (false) {
      return acr_redis__openPoolConns(host, port, timeoutMs, al_wrap((rem - 1n)), cons(c, acc));
    }
    if (false) {
      acr_redis__shutdownConnList(acc);
      return err(e);
    }
    return null;
  }
}

/** Return t iff connections a and b share the same connection actor. */
// local
/** @param {AcrRedis__RedisConn} a @param {AcrRedis__RedisConn} b @returns {boolean} */
function acr_redis__sameConnP(a, b) {
  return al_equal(acr_redis__redisconnActor(a), acr_redis__redisconnActor(b));
}

/** Return t iff pid p appears in xs. */
// local
/** @param {readonly Pid<AcrRedis__RedisPoolReply>[]} xs @param {Pid<AcrRedis__RedisPoolReply>} p @returns {boolean} */
function acr_redis__pidMemberP(xs, p) {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), p)) {
    return true;
  } else {
    return acr_redis__pidMemberP(tail(xs), p);
  }
}

/** Remove every occurrence of pid p from xs. */
// local
/** @param {readonly Pid<AcrRedis__RedisPoolReply>[]} xs @param {Pid<AcrRedis__RedisPoolReply>} p @param {readonly Pid<AcrRedis__RedisPoolReply>[]} acc @returns {readonly Pid<AcrRedis__RedisPoolReply>[]} */
function acr_redis__pidRemove(xs, p, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(head(xs), p)) {
    return acr_redis__pidRemove(tail(xs), p, acc);
  } else {
    return acr_redis__pidRemove(tail(xs), p, cons(head(xs), acc));
  }
}

/** Find the lease holding conn, or nil when conn is not currently leased (stale or duplicate return). */
// local
/** @param {readonly AcrRedis__PoolLease[]} ls @param {AcrRedis__RedisConn} conn @returns {(AcrRedis__PoolLease | null)} */
function acr_redis__findLeaseConn(ls, conn) {
  if ((ls === null)) {
    return null;
  } else if (al_truthy(acr_redis__sameConnP(acr_redis__poolleaseConn(head(ls)), conn))) {
    return head(ls);
  } else {
    return acr_redis__findLeaseConn(tail(ls), conn);
  }
}

/** Remove the lease holding conn. */
// local
/** @param {readonly AcrRedis__PoolLease[]} ls @param {AcrRedis__RedisConn} conn @param {readonly AcrRedis__PoolLease[]} acc @returns {readonly AcrRedis__PoolLease[]} */
function acr_redis__removeLeaseConn(ls, conn, acc) {
  if ((ls === null)) {
    return reverse(acc);
  } else if (al_truthy(acr_redis__sameConnP(acr_redis__poolleaseConn(head(ls)), conn))) {
    return acr_redis__removeLeaseConn(tail(ls), conn, acc);
  } else {
    return acr_redis__removeLeaseConn(tail(ls), conn, cons(head(ls), acc));
  }
}

/** Find the lease granted to holder under checkout ref, or nil. */
// local
/** @param {readonly AcrRedis__PoolLease[]} ls @param {Pid<AcrRedis__RedisPoolReply>} holder @param {bigint} ref @returns {(AcrRedis__PoolLease | null)} */
function acr_redis__findLeaseRef(ls, holder, ref) {
  if ((ls === null)) {
    return null;
  } else if (((acr_redis__poolleaseRef(head(ls)) === ref) &&
    al_equal(acr_redis__poolleaseHolder(head(ls)), holder))) {
    return head(ls);
  } else {
    return acr_redis__findLeaseRef(tail(ls), holder, ref);
  }
}

/** Return t iff a waiter (reply, ref) is queued. */
// local
/** @param {readonly AcrRedis__PoolWaiter[]} ws @param {Pid<AcrRedis__RedisPoolReply>} reply @param {bigint} ref @returns {boolean} */
function acr_redis__waiterMemberP(ws, reply, ref) {
  if ((ws === null)) {
    return null;
  } else if (((acr_redis__poolwaiterRef(head(ws)) === ref) &&
    al_equal(acr_redis__poolwaiterReply(head(ws)), reply))) {
    return true;
  } else {
    return acr_redis__waiterMemberP(tail(ws), reply, ref);
  }
}

/** Remove the queued waiter (reply, ref), preserving queue order. */
// local
/** @param {readonly AcrRedis__PoolWaiter[]} ws @param {Pid<AcrRedis__RedisPoolReply>} reply @param {bigint} ref @param {readonly AcrRedis__PoolWaiter[]} acc @returns {readonly AcrRedis__PoolWaiter[]} */
function acr_redis__waiterRemove(ws, reply, ref, acc) {
  if ((ws === null)) {
    return reverse(acc);
  } else if (((acr_redis__poolwaiterRef(head(ws)) === ref) &&
    al_equal(acr_redis__poolwaiterReply(head(ws)), reply))) {
    return acr_redis__waiterRemove(tail(ws), reply, ref, acc);
  } else {
    return acr_redis__waiterRemove(tail(ws), reply, ref, cons(head(ws), acc));
  }
}

/** Remove every queued waiter belonging to caller p (used when p exits). */
// local
/** @param {readonly AcrRedis__PoolWaiter[]} ws @param {Pid<AcrRedis__RedisPoolReply>} p @param {readonly AcrRedis__PoolWaiter[]} acc @returns {readonly AcrRedis__PoolWaiter[]} */
function acr_redis__waitersWithout(ws, p, acc) {
  if ((ws === null)) {
    return reverse(acc);
  } else if (al_equal(acr_redis__poolwaiterReply(head(ws)), p)) {
    return acr_redis__waitersWithout(tail(ws), p, acc);
  } else {
    return acr_redis__waitersWithout(tail(ws), p, cons(head(ws), acc));
  }
}

/** Split leases into those held by p (shut down, returning the count) and the rest. */
// local
/** @param {readonly AcrRedis__PoolLease[]} ls @param {Pid<AcrRedis__RedisPoolReply>} p @param {readonly AcrRedis__PoolLease[]} keep @param {bigint} n @caps !actors @returns {[readonly AcrRedis__PoolLease[], bigint]} */
function acr_redis__reapHolder(ls, p, keep, n) {
  if ((ls === null)) {
    return cons(reverse(keep), n);
  } else if (al_equal(acr_redis__poolleaseHolder(head(ls)), p)) {
    acr_redis__shutdownConn(acr_redis__poolleaseConn(head(ls)));
    return acr_redis__reapHolder(tail(ls), p, keep, al_wrap((n + 1n)));
  } else {
    return acr_redis__reapHolder(tail(ls), p, cons(head(ls), keep), n);
  }
}

/** Notify all queued checkout waiters (oldest first) of failure why. */
// local
/** @param {readonly AcrRedis__PoolWaiter[]} ws @param {string} why @caps !actors @returns {boolean} */
function acr_redis__failWaiters(ws, why) {
  if ((ws === null)) {
    return true;
  } else {
    const w = head(ws);
    send(acr_redis__poolwaiterReply(w), AcrRedis__RPoolConnReply(acr_redis__poolwaiterRef(w), err(why)));
    return acr_redis__failWaiters(tail(ws), why);
  }
}

/** Lease conn to waiter w and record the lease. */
// local
/** @param {AcrRedis__PoolSt} st @param {AcrRedis__PoolWaiter} w @param {AcrRedis__RedisConn} conn @caps !actors @returns {AcrRedis__PoolSt} */
function acr_redis__poolGrant(st, w, conn) {
  send(acr_redis__poolwaiterReply(w), AcrRedis__RPoolConnReply(acr_redis__poolwaiterRef(w), ok(conn)));
  return acr_redis__poolstWithLeases(
    st,
    cons(
      acr_redis__makePoollease(acr_redis__poolwaiterReply(w), acr_redis__poolwaiterRef(w), conn),
      acr_redis__poolstLeases(st)
    )
  );
}

/**
 * Return a healthy unleased conn to service: shut it down while stopping, hand it to the oldest
 * waiter, or park it idle.
 */
// local
/** @param {AcrRedis__PoolSt} st @param {AcrRedis__RedisConn} conn @caps !actors @returns {AcrRedis__PoolSt} */
function acr_redis__poolRelease(st, conn) {
  if (al_truthy(acr_redis__poolstStopping(st))) {
    acr_redis__shutdownConn(conn);
    return acr_redis__poolstWithOpen(st, al_wrap((acr_redis__poolstOpen(st) - 1n)));
  } else if ((!(acr_redis__poolstWaiters(st) === null))) {
    const rev = reverse(acr_redis__poolstWaiters(st));
    return acr_redis__poolGrant(acr_redis__poolstWithWaiters(st, reverse(tail(rev))), head(rev), conn);
  } else {
    return acr_redis__poolstWithIdle(st, cons(conn, acr_redis__poolstIdle(st)));
  }
}

/**
 * Start background connects (off the pool loop) while waiters outnumber in-flight connects and
 * open capacity remains, so a transient failure never permanently shrinks the pool.
 */
// local
/** @param {AcrRedis__PoolCfg} cfg @param {AcrRedis__PoolSt} st @param {Pid<AcrRedis__RedisPoolMsg>} pself @caps (!io !actors) @returns {AcrRedis__PoolSt} */
function acr_redis__poolEnsureConnects(cfg, st, pself) {
  if (((!al_truthy(acr_redis__poolstStopping(st))) &&
    (acr_redis__poolstPending(st) < al_len(acr_redis__poolstWaiters(st))) &&
    (acr_redis__poolstOpen(st) < acr_redis__poolcfgSize(cfg)))) {
    const host = acr_redis__poolcfgHost(cfg);
    const port = acr_redis__poolcfgPort(cfg);
    const tmo = acr_redis__poolcfgTimeoutMs(cfg);
    spawn(
      (() => {
        return send(pself, AcrRedis__RPoolConnected(acr_redis__redisConnect(host, port, tmo)));
      }),
      null
    );
    return acr_redis__poolEnsureConnects(cfg, acr_redis__poolstWithOpen(
      acr_redis__poolstWithPending(st, al_wrap((acr_redis__poolstPending(st) + 1n))),
      al_wrap((acr_redis__poolstOpen(st) + 1n))
    ), pself);
  } else {
    return st;
  }
}

/** Monitor caller p once so its leases and queued waiters are reclaimed if it exits. */
// local
/** @param {AcrRedis__PoolSt} st @param {Pid<AcrRedis__RedisPoolReply>} p @caps !actors @returns {AcrRedis__PoolSt} */
function acr_redis__poolMonitor(st, p) {
  if (al_truthy(acr_redis__pidMemberP(acr_redis__poolstMons(st), p))) {
    return st;
  } else {
    monitor(p);
    return acr_redis__poolstWithMons(st, cons(p, acr_redis__poolstMons(st)));
  }
}

/** Snapshot pool accounting for redis-pool-stats. */
// local
/** @param {AcrRedis__PoolSt} st @returns {AcrRedis__RedisPoolStats} */
function acr_redis__poolStatsOf(st) {
  return acr_redis__makeRedispoolstats(
    al_len(acr_redis__poolstIdle(st)),
    al_len(acr_redis__poolstLeases(st)),
    acr_redis__poolstOpen(st),
    al_len(acr_redis__poolstWaiters(st)),
    acr_redis__poolstPending(st),
    acr_redis__poolstStopping(st)
  );
}

/** Handle a checkout: refuse while stopping, lease an idle conn, or queue and connect lazily. */
// local
/** @param {AcrRedis__PoolCfg} cfg @param {AcrRedis__PoolSt} st @param {Pid<AcrRedis__RedisPoolMsg>} pself @param {Pid<AcrRedis__RedisPoolReply>} reply @param {bigint} ref @caps (!io !actors) @returns {AcrRedis__PoolSt} */
function acr_redis__poolOnCheckout(cfg, st, pself, reply, ref) {
  if (al_truthy(acr_redis__poolstStopping(st))) {
    send(reply, AcrRedis__RPoolConnReply(ref, err("pool: stopped")));
    return st;
  } else {
    const st1 = acr_redis__poolMonitor(st, reply);
    const w = acr_redis__makePoolwaiter(reply, ref);
    if ((!(acr_redis__poolstIdle(st1) === null))) {
      return acr_redis__poolGrant(acr_redis__poolstWithIdle(st1, tail(acr_redis__poolstIdle(st1))), w, head(acr_redis__poolstIdle(st1)));
    } else {
      return acr_redis__poolEnsureConnects(cfg, acr_redis__poolstWithWaiters(st1, cons(w, acr_redis__poolstWaiters(st1))), pself);
    }
  }
}

/** Handle a background connect result; on failure with nothing left to serve waiters, fail them. */
// local
/** @param {AcrRedis__PoolCfg} cfg @param {AcrRedis__PoolSt} st @param {Pid<AcrRedis__RedisPoolMsg>} pself @param {Result<AcrRedis__RedisConn, string>} res @caps (!io !actors) @returns {AcrRedis__PoolSt} */
function acr_redis__poolOnConnected(cfg, st, pself, res) {
  const st1 = acr_redis__poolstWithPending(st, al_wrap((acr_redis__poolstPending(st) - 1n)));
  const __xar_m = res;
  if (false) {
    return acr_redis__poolEnsureConnects(cfg, acr_redis__poolRelease(st1, c), pself);
  }
  if (false) {
    const st2 = acr_redis__poolstWithOpen(st1, al_wrap((acr_redis__poolstOpen(st1) - 1n)));
    if (((acr_redis__poolstLeases(st2) === null) && (acr_redis__poolstPending(st2) === 0n))) {
      acr_redis__failWaiters(reverse(acr_redis__poolstWaiters(st2)), ("pool: reconnect failed: " + e));
      return acr_redis__poolstWithWaiters(st2, null);
    } else {
      return st2;
    }
  }
  return null;
}

/** Handle a caller exit notice: drop its waiters, shut down its leased conns, and refill capacity. */
// local
/** @param {AcrRedis__PoolCfg} cfg @param {AcrRedis__PoolSt} st @param {Pid<AcrRedis__RedisPoolMsg>} pself @param {Pid<AcrRedis__RedisPoolReply>} p @caps (!io !actors) @returns {AcrRedis__PoolSt} */
function acr_redis__poolOnDown(cfg, st, pself, p) {
  const reaped = acr_redis__reapHolder(acr_redis__poolstLeases(st), p, null, 0n);
  const st1 = acr_redis__makePoolst(
    acr_redis__poolstIdle(st),
    acr_redis__waitersWithout(acr_redis__poolstWaiters(st), p, null),
    head(reaped),
    al_wrap((acr_redis__poolstOpen(st) - tail(reaped))),
    acr_redis__poolstPending(st),
    acr_redis__pidRemove(acr_redis__poolstMons(st), p, null),
    acr_redis__poolstStopping(st)
  );
  return acr_redis__poolEnsureConnects(cfg, st1, pself);
}

/** Handle a checkout cancel: dequeue the waiter, or reclaim a lease granted just before the cancel. */
// local
/** @param {AcrRedis__PoolSt} st @param {Pid<AcrRedis__RedisPoolReply>} reply @param {bigint} ref @caps !actors @returns {AcrRedis__PoolSt} */
function acr_redis__poolOnCancel(st, reply, ref) {
  const st1 = (
    al_truthy(acr_redis__waiterMemberP(acr_redis__poolstWaiters(st), reply, ref))
      ? acr_redis__poolstWithWaiters(
        st,
        acr_redis__waiterRemove(acr_redis__poolstWaiters(st), reply, ref, null)
      )
      : (() => {
        const l = acr_redis__findLeaseRef(acr_redis__poolstLeases(st), reply, ref);
        if ((l === null)) {
          return st;
        } else {
          return acr_redis__poolRelease(acr_redis__poolstWithLeases(
            st,
            acr_redis__removeLeaseConn(acr_redis__poolstLeases(st), acr_redis__poolleaseConn(l), null)
          ), acr_redis__poolleaseConn(l));
        }
      })()
  );
  send(reply, AcrRedis__RPoolCancelAck(ref));
  return st1;
}

/** Dispatch one pool manager message and return the next state. */
// local
/** @param {AcrRedis__PoolCfg} cfg @param {AcrRedis__PoolSt} st @param {Pid<AcrRedis__RedisPoolMsg>} pself @caps (!io !actors) @returns {AcrRedis__PoolSt} */
function acr_redis__poolStep(cfg, st, pself) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRedis__RPoolCheckout")) {
    const reply = __xar_msg.reply;
    const ref_2 = __xar_msg.ref;
    return acr_redis__poolOnCheckout(cfg, st, pself, reply, ref_2);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRedis__RPoolCheckin")) {
    const conn = __xar_msg.conn;
    if ((acr_redis__findLeaseConn(acr_redis__poolstLeases(st), conn) === null)) {
      return st;
    } else {
      return acr_redis__poolRelease(acr_redis__poolstWithLeases(st, acr_redis__removeLeaseConn(acr_redis__poolstLeases(st), conn, null)), conn);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRedis__RPoolDrop")) {
    const conn = __xar_msg.conn;
    if ((acr_redis__findLeaseConn(acr_redis__poolstLeases(st), conn) === null)) {
      return st;
    } else {
      acr_redis__shutdownConn(conn);
      return acr_redis__poolEnsureConnects(cfg, acr_redis__poolstWithOpen(
        acr_redis__poolstWithLeases(st, acr_redis__removeLeaseConn(acr_redis__poolstLeases(st), conn, null)),
        al_wrap((acr_redis__poolstOpen(st) - 1n))
      ), pself);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRedis__RPoolCancel")) {
    const reply = __xar_msg.reply;
    const ref_2 = __xar_msg.ref;
    return acr_redis__poolOnCancel(st, reply, ref_2);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRedis__RPoolConnected")) {
    const res = __xar_msg.res;
    return acr_redis__poolOnConnected(cfg, st, pself, res);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRedis__RPoolStats")) {
    const reply = __xar_msg.reply;
    const ref_2 = __xar_msg.ref;
    send(reply, AcrRedis__RPoolStatsReply(ref_2, acr_redis__poolStatsOf(st)));
    return st;
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRedis__RPoolStop")) {
    const reply = __xar_msg.reply;
    const ref_2 = __xar_msg.ref;
    acr_redis__shutdownConnList(acr_redis__poolstIdle(st));
    acr_redis__failWaiters(reverse(acr_redis__poolstWaiters(st)), "pool: stopped");
    send(reply, AcrRedis__RPoolStopReply(ref_2, true));
    return acr_redis__makePoolst(
      null,
      null,
      acr_redis__poolstLeases(st),
      al_wrap((acr_redis__poolstOpen(st) - al_len(acr_redis__poolstIdle(st)))),
      acr_redis__poolstPending(st),
      acr_redis__poolstMons(st),
      true
    );
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    return acr_redis__poolOnDown(cfg, st, pself, p);
  }
  return st;
}

/**
 * Tail-recursive Wave-T9A pool manager actor. It never blocks on network I/O: connects run in
 * background actors and closes are fire-and-forget. After RPoolStop it keeps running until every
 * leased conn is returned (and shut down) or its holder exits, then stops.
 */
// local
/** @param {AcrRedis__PoolCfg} cfg @param {AcrRedis__PoolSt} st @caps (!io !actors) @returns {string} */
function acr_redis__redisPoolLoop(cfg, st) {
  const st2 = acr_redis__poolStep(cfg, st, self());
  if ((al_truthy(acr_redis__poolstStopping(st2)) && (acr_redis__poolstOpen(st2) <= 0n))) {
    return sym("stopped");
  } else {
    return acr_redis__redisPoolLoop(cfg, st2);
  }
}

/** Start an ACR Redis connection pool with pool-size pre-connected sockets. */
/** @param {string} host @param {bigint} port @param {bigint} poolSize @param {bigint} timeoutMs @caps (!io !actors) @returns {Result<AcrRedis__RedisPool, string>} */
function acr_redis__redisPoolStart(host, port, poolSize, timeoutMs) {
  if (((poolSize < 1n) || (poolSize > 256n))) {
    return err("pool: pool-size must be in 1..256");
  } else {
    const __xar_m = acr_redis__openPoolConns(host, port, timeoutMs, poolSize, null);
    if (false) {
      return err(e);
    }
    if (false) {
      const cfg = acr_redis__makePoolcfg(host, port, timeoutMs, poolSize);
      const st = acr_redis__makePoolst(conns, null, null, poolSize, 0n, null, null);
      const actor = spawn(
        (() => {
          return acr_redis__redisPoolLoop(cfg, st);
        }),
        null
      );
      return ok(acr_redis__makeRedispool(actor));
    }
    return null;
  }
}

/**
 * Discard stale pool replies left by this caller's earlier timed-out requests. Any stale lease was
 * already reclaimed by the pool when it processed the matching RPoolCancel.
 */
// local
/** @caps !actors @returns {boolean} */
function acr_redis__drainPoolReplies() {
  const got = (() => {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RPoolConnReply")) {
        return true;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RPoolCancelAck")) {
        return true;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RPoolStatsReply")) {
        return true;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RPoolStopReply")) {
        return true;
      }
      return null;
    }
  })();
  if (al_truthy(got)) {
    return acr_redis__drainPoolReplies();
  } else {
    return true;
  }
}

/** Await RPoolConnReply matching ref from pactor up to rem ms, returning nil on timeout or dead pool. */
// local
/** @param {Pid<AcrRedis__RedisPoolMsg>} pactor @param {bigint} ref @param {bigint} slice @param {bigint} rem @caps !actors @ensures al_truthy(result(acr_redis__redisconn, str)) @returns {P} */
function acr_redis__awaitRpoolConn(pactor, ref, slice, rem) {
  const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RPoolConnReply")) {
        const r = __xar_m.ref;
        const res = __xar_m.res;
        if ((r === ref)) {
          return res;
        }
      }
      return null;
    }
  })();
  if ((!(got === null))) {
    return got;
  } else if ((al_wrap((rem - w)) <= 0n)) {
    return null;
  } else if (al_truthy(acr_redis____acr_rt_pid_alive(pactor))) {
    return acr_redis__awaitRpoolConn(pactor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RPoolConnReply")) {
        const r = __xar_m.ref;
        const res = __xar_m.res;
        if ((r === ref)) {
          return res;
        }
      }
      return null;
    }
  }
}

/** Await RPoolCancelAck matching ref from pactor up to rem ms, fast-failing if pactor exits. */
// local
/** @param {Pid<AcrRedis__RedisPoolMsg>} pactor @param {bigint} ref @param {bigint} slice @param {bigint} rem @caps !actors @returns {boolean} */
function acr_redis__awaitRpoolCancel(pactor, ref, slice, rem) {
  const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RPoolCancelAck")) {
        const r = __xar_m.ref;
        if ((r === ref)) {
          return true;
        }
      }
      return null;
    }
  })();
  if (al_truthy(got)) {
    return true;
  } else if ((al_wrap((rem - w)) <= 0n)) {
    return null;
  } else if (al_truthy(acr_redis____acr_rt_pid_alive(pactor))) {
    return acr_redis__awaitRpoolCancel(pactor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RPoolCancelAck")) {
        const r = __xar_m.ref;
        if ((r === ref)) {
          return true;
        }
      }
      return null;
    }
  }
}

/**
 * Check out a pooled connection within timeout-ms. Fails immediately if the pool has exited; on
 * timeout the request is cancelled with the pool (which dequeues it or reclaims a just-granted lease).
 */
/** @param {AcrRedis__RedisPool} pool @param {bigint} timeoutMs @caps (!io !actors) @returns {Result<AcrRedis__RedisConn, string>} */
function acr_redis__redisPoolCheckout(pool, timeoutMs) {
  const pactor = acr_redis__redispoolActor(pool);
  if ((timeoutMs < 0n)) {
    return err("pool: checkout timeout-ms must be >= 0");
  } else if ((!al_truthy(acr_redis____acr_rt_pid_alive(pactor)))) {
    return err("pool: stopped");
  } else {
    acr_redis__drainPoolReplies();
    const ref_2 = acr_redis__freshRef();
    const me = self();
    send(pactor, AcrRedis__RPoolCheckout(me, ref_2));
    const __xar_t18_tmp475 = acr_redis__awaitRpoolConn(pactor, ref_2, 25n, timeoutMs);
    if ((__xar_t18_tmp475 === null)) {
      if (al_truthy(acr_redis____acr_rt_pid_alive(pactor))) {
        send(pactor, AcrRedis__RPoolCancel(me, ref_2));
        acr_redis__awaitRpoolCancel(pactor, ref_2, 25n, 5000n);
      }
      acr_redis__drainPoolReplies();
      if (al_truthy(acr_redis____acr_rt_pid_alive(pactor))) {
        return err("pool: checkout timeout");
      } else {
        return err("pool: stopped");
      }
    } else {
      const res = __xar_t18_tmp475;
      return res;
    }
  }
}

/** Return a healthy checked-out connection to the pool. */
/** @param {AcrRedis__RedisPool} pool @param {AcrRedis__RedisConn} conn @caps !actors @returns {boolean} */
function acr_redis__redisPoolCheckin(pool, conn) {
  send(acr_redis__redispoolActor(pool), AcrRedis__RPoolCheckin(conn));
  return true;
}

/** Return a broken checked-out connection; the pool shuts it down and reconnects lazily on demand. */
/** @param {AcrRedis__RedisPool} pool @param {AcrRedis__RedisConn} conn @caps !actors @returns {boolean} */
function acr_redis__redisPoolDrop(pool, conn) {
  send(acr_redis__redispoolActor(pool), AcrRedis__RPoolDrop(conn));
  return true;
}

/**
 * Execute a Redis command on a connection checked out within checkout-ms, returning it to the pool
 * (or dropping it on an I/O or protocol error).
 */
/** @param {AcrRedis__RedisPool} pool @param {readonly string[]} args @param {bigint} checkoutMs @caps (!io !actors) @returns {Result<AcrRedis__RespVal, string>} */
function acr_redis__redisPoolCmdOpts(pool, args, checkoutMs) {
  const __xar_m = acr_redis__redisPoolCheckout(pool, checkoutMs);
  if (false) {
    return err(e);
  }
  if (false) {
    const res = acr_redis__redisCmd(conn, args);
    const __xar_m_2 = res;
    if (false) {
      acr_redis__redisPoolCheckin(pool, conn);
      return ok(v);
    }
    if (false) {
      acr_redis__redisPoolDrop(pool, conn);
      return err(e);
    }
    return null;
  }
  return null;
}

/** Execute a Redis command on a pooled connection with the default REDIS-POOL-CHECKOUT-MS checkout wait. */
/** @param {AcrRedis__RedisPool} pool @param {readonly string[]} args @caps (!io !actors) @returns {Result<AcrRedis__RespVal, string>} */
function acr_redis__redisPoolCmd(pool, args) {
  return acr_redis__redisPoolCmdOpts(pool, args, 30000n);
}

/** Await RPoolStatsReply matching ref from pactor up to rem ms, fast-failing if pactor exits. */
// local
/** @param {Pid<AcrRedis__RedisPoolMsg>} pactor @param {bigint} ref @param {bigint} slice @param {bigint} rem @caps !actors @returns {(AcrRedis__RedisPoolStats | null)} */
function acr_redis__awaitRpoolStats(pactor, ref, slice, rem) {
  const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RPoolStatsReply")) {
        const r = __xar_m.ref;
        const val = __xar_m.stats;
        if ((r === ref)) {
          return val;
        }
      }
      return null;
    }
  })();
  if ((!(got === null))) {
    return got;
  } else if ((al_wrap((rem - w)) <= 0n)) {
    return null;
  } else if (al_truthy(acr_redis____acr_rt_pid_alive(pactor))) {
    return acr_redis__awaitRpoolStats(pactor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RPoolStatsReply")) {
        const r = __xar_m.ref;
        const val = __xar_m.stats;
        if ((r === ref)) {
          return val;
        }
      }
      return null;
    }
  }
}

/** Await RPoolStopReply matching ref from pactor up to rem ms, fast-failing if pactor exits. */
// local
/** @param {Pid<AcrRedis__RedisPoolMsg>} pactor @param {bigint} ref @param {bigint} slice @param {bigint} rem @caps !actors @returns {boolean} */
function acr_redis__awaitRpoolStop(pactor, ref, slice, rem) {
  const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return cons(null, null);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RPoolStopReply")) {
        const r = __xar_m.ref;
        const val = __xar_m.ok;
        if ((r === ref)) {
          return cons(true, val);
        }
      }
      return null;
    }
  })();
  if (al_truthy(head(got))) {
    return tail(got);
  } else if ((al_wrap((rem - w)) <= 0n)) {
    return null;
  } else if (al_truthy(acr_redis____acr_rt_pid_alive(pactor))) {
    return acr_redis__awaitRpoolStop(pactor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRedis__RPoolStopReply")) {
        const r = __xar_m.ref;
        const val = __xar_m.ok;
        if ((r === ref)) {
          return val;
        }
      }
      return null;
    }
  }
}

/**
 * Emit a synchronous Redis pool-actor RPC: fast-fail if dead, drain stale replies, send req,
 * and await matching ref via sliced liveness probing (zero leaked monitors).
 */
// macro
function acr_redis__poolRpc(pool, reqCtor, awaitFn, timeoutMs) {
  return [
    sym("let"),
    [[sym("pactor"), [sym("redispool-actor"), pool]]],
    [
      sym("if"),
      [sym("not"), [sym("__acr_rt_pid_alive"), sym("pactor")]],
      null,
      [
        sym("progn"),
        [sym("drain-pool-replies")],
        [
          sym("let"),
          [[sym("ref"), [sym("fresh-ref")]]],
          [sym("send"), sym("pactor"), [reqCtor, [sym("self")], sym("ref")]],
          [awaitFn, sym("pactor"), sym("ref"), 25n, timeoutMs]
        ]
      ]
    ]
  ];
}

/** Query pool accounting, returning nil if the pool does not answer within 5 seconds. */
/** @param {AcrRedis__RedisPool} pool @caps (!io !actors) @returns {(AcrRedis__RedisPoolStats | null)} */
function acr_redis__redisPoolStats(pool) {
  return acr_redis__poolRpc(pool, acr_redis__rpoolstats, acr_redis__awaitRpoolStats, 5000n);
}

/**
 * Stop a Redis connection pool: reject new checkouts, fail queued waiters, shut down idle conns now,
 * and shut down leased conns as they are returned or their holders exit.
 */
/** @param {AcrRedis__RedisPool} pool @caps (!io !actors) @returns {boolean} */
function acr_redis__redisPoolStop(pool) {
  return acr_redis__poolRpc(pool, acr_redis__rpoolstop, acr_redis__awaitRpoolStop, 10000n);
}

