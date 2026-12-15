// [Alien pure view (ts) | 108 fns, 14 structs | 50 effectful]
// effects: spawn=3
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

import * as net from "./acr_net";

import * as ref from "./acr_ref";

import * as result from "./result";

export namespace acr_redis {
  // export: resp-max-depth, resp-max-bulk-len, resp-max-elems, resp-max-line-len, resp-max-push-skip, redis-max-timeout-ms, redis-pool-checkout-ms, respval, respsimple, resperror, respint, respbulk, respnull, respbool, respdouble, respbignum, respbloberror, respverbatim, resparray, respmap, respset, resppush, redisconn, make-redisconn, redisconn-p, redisconn-actor, redisconn-timeout-ms, redisconnmsg, rconncmd, rconnpipeline, rconnclose, rconnshutdown, redisconnreply, rconnvalreply, rconnpipereply, rconnclosereply, redispool, make-redispool, redispool-p, redispool-actor, redispoolmsg, rpoolcheckout, rpoolcheckin, rpooldrop, rpoolcancel, rpoolconnected, rpoolstats, rpoolstop, redispoolreply, rpoolconnreply, rpoolcancelack, rpoolstatsreply, rpoolstopreply, redispoolstats, make-redispoolstats, redispoolstats-p, redispoolstats-idle, redispoolstats-leased, redispoolstats-open, redispoolstats-waiters, redispoolstats-pending, redispoolstats-stopping, resp-encode, resp-encode-cmd, resp-decode-at, resp-decode, redis-connect, redis-cmd, redis-get, redis-set, redis-del, redis-incr, redis-pipeline, redis-close, redis-pool-start, redis-pool-checkout, redis-pool-checkin, redis-pool-drop, redis-pool-cmd, redis-pool-cmd-opts, redis-pool-stats, redis-pool-stop

  /** Maximum aggregate nesting depth allowed during RESP3/RESP2 encoding and decoding. */
  export function respMaxDepth(): bigint {
    return 64n;
  }

  /** Maximum bulk string, blob error, or verbatim string payload length (16 MiB). */
  export function respMaxBulkLen(): bigint {
    return 16777216n;
  }

  /** Maximum element count allowed in a single RESP3 array, map, set, or push. */
  export function respMaxElems(): bigint {
    return 65536n;
  }

  /** Maximum single RESP header/simple line length before CRLF (64 KiB). */
  export function respMaxLineLen(): bigint {
    return 65536n;
  }

  /** Maximum consecutive out-of-band RESP3 Push frames skipped while awaiting one command reply. */
  export function respMaxPushSkip(): bigint {
    return 4096n;
  }

  /** Largest accepted per-request timeout-ms for Redis connections (1 hour); timeouts must be >= 1. */
  export function redisMaxTimeoutMs(): bigint {
    return 3600000n;
  }

  /** Default time redis-pool-cmd waits for a pool checkout before cancelling its queued request. */
  export function redisPoolCheckoutMs(): bigint {
    return 30000n;
  }

  /** Unified RESP3 and RESP2 value AST supporting all wire types. */
  export type RespVal = { tag: "RespSimple"; val: string } | { tag: "RespError"; val: string } | { tag: "RespInt"; val: bigint } | { tag: "RespBulk"; val: string } | { tag: "RespNull" } | { tag: "RespBool"; val: boolean } | { tag: "RespDouble"; val: number } | { tag: "RespBigNum"; val: string } | { tag: "RespBlobError"; val: string } | { tag: "RespVerbatim"; enc: string; val: string } | { tag: "RespArray"; items: readonly RespVal[] } | { tag: "RespMap"; entries: readonly [RespVal, RespVal][] } | { tag: "RespSet"; items: readonly RespVal[] } | { tag: "RespPush"; items: readonly RespVal[] };
  export function RespSimple(val: string): RespVal { return { tag: "RespSimple", val }; }
  export function RespError(val: string): RespVal { return { tag: "RespError", val }; }
  export function RespInt(val: bigint): RespVal { return { tag: "RespInt", val }; }
  export function RespBulk(val: string): RespVal { return { tag: "RespBulk", val }; }
  export function RespNull(): RespVal { return { tag: "RespNull" }; }
  export function RespBool(val: boolean): RespVal { return { tag: "RespBool", val }; }
  export function RespDouble(val: number): RespVal { return { tag: "RespDouble", val }; }
  export function RespBigNum(val: string): RespVal { return { tag: "RespBigNum", val }; }
  export function RespBlobError(val: string): RespVal { return { tag: "RespBlobError", val }; }
  export function RespVerbatim(enc: string, val: string): RespVal { return { tag: "RespVerbatim", enc, val }; }
  export function RespArray(items: readonly RespVal[]): RespVal { return { tag: "RespArray", items }; }
  export function RespMap(entries: readonly [RespVal, RespVal][]): RespVal { return { tag: "RespMap", entries }; }
  export function RespSet(items: readonly RespVal[]): RespVal { return { tag: "RespSet", items }; }
  export function RespPush(items: readonly RespVal[]): RespVal { return { tag: "RespPush", items }; }

  /** Typed request protocol sent to a Redis connection actor (RConnShutdown closes without a reply). */
  export type RedisConnMsg = { tag: "RConnCmd"; reply: Pid<RedisConnReply>; ref: bigint; args: readonly string[] } | { tag: "RConnPipeline"; reply: Pid<RedisConnReply>; ref: bigint; cmds: readonly (readonly string[])[] } | { tag: "RConnClose"; reply: Pid<RedisConnReply>; ref: bigint } | { tag: "RConnShutdown" };
  export function RConnCmd(reply: Pid<RedisConnReply>, ref: bigint, args: readonly string[]): RedisConnMsg { return { tag: "RConnCmd", reply, ref, args }; }
  export function RConnPipeline(reply: Pid<RedisConnReply>, ref: bigint, cmds: readonly (readonly string[])[]): RedisConnMsg { return { tag: "RConnPipeline", reply, ref, cmds }; }
  export function RConnClose(reply: Pid<RedisConnReply>, ref: bigint): RedisConnMsg { return { tag: "RConnClose", reply, ref }; }
  export function RConnShutdown(): RedisConnMsg { return { tag: "RConnShutdown" }; }

  /** Typed response protocol returned by a Redis connection actor. */
  export type RedisConnReply = { tag: "RConnValReply"; ref: bigint; res: Result<RespVal, string> } | { tag: "RConnPipeReply"; ref: bigint; res: Result<readonly RespVal[], string> } | { tag: "RConnCloseReply"; ref: bigint; ok: boolean };
  export function RConnValReply(ref: bigint, res: Result<RespVal, string>): RedisConnReply { return { tag: "RConnValReply", ref, res }; }
  export function RConnPipeReply(ref: bigint, res: Result<readonly RespVal[], string>): RedisConnReply { return { tag: "RConnPipeReply", ref, res }; }
  export function RConnCloseReply(ref: bigint, ok: boolean): RedisConnReply { return { tag: "RConnCloseReply", ref, ok }; }

  /** Handle wrapping a live Redis TCP connection actor and its per-request timeout. */
  export interface RedisConn {
    readonly actor: Pid<RedisConnMsg>;
    readonly timeoutMs: bigint;
  }

  /**
   * Snapshot of pool accounting: idle and leased connections, open slots (idle + leased + pending
   * connects), queued waiters, in-flight background connects, and whether the pool is stopping.
   */
  export interface RedisPoolStats {
    readonly idle: bigint;
    readonly leased: bigint;
    readonly open: bigint;
    readonly waiters: bigint;
    readonly pending: bigint;
    readonly stopping: boolean;
  }

  /**
   * Typed request protocol sent to a Redis connection pool manager actor. RPoolConnected is sent
   * only by the pool's own background connector actors.
   */
  export type RedisPoolMsg = { tag: "RPoolCheckout"; reply: Pid<RedisPoolReply>; ref: bigint } | { tag: "RPoolCheckin"; conn: RedisConn } | { tag: "RPoolDrop"; conn: RedisConn } | { tag: "RPoolCancel"; reply: Pid<RedisPoolReply>; ref: bigint } | { tag: "RPoolConnected"; res: Result<RedisConn, string> } | { tag: "RPoolStats"; reply: Pid<RedisPoolReply>; ref: bigint } | { tag: "RPoolStop"; reply: Pid<RedisPoolReply>; ref: bigint };
  export function RPoolCheckout(reply: Pid<RedisPoolReply>, ref: bigint): RedisPoolMsg { return { tag: "RPoolCheckout", reply, ref }; }
  export function RPoolCheckin(conn: RedisConn): RedisPoolMsg { return { tag: "RPoolCheckin", conn }; }
  export function RPoolDrop(conn: RedisConn): RedisPoolMsg { return { tag: "RPoolDrop", conn }; }
  export function RPoolCancel(reply: Pid<RedisPoolReply>, ref: bigint): RedisPoolMsg { return { tag: "RPoolCancel", reply, ref }; }
  export function RPoolConnected(res: Result<RedisConn, string>): RedisPoolMsg { return { tag: "RPoolConnected", res }; }
  export function RPoolStats(reply: Pid<RedisPoolReply>, ref: bigint): RedisPoolMsg { return { tag: "RPoolStats", reply, ref }; }
  export function RPoolStop(reply: Pid<RedisPoolReply>, ref: bigint): RedisPoolMsg { return { tag: "RPoolStop", reply, ref }; }

  /** Typed response protocol returned by a Redis connection pool manager actor. */
  export type RedisPoolReply = { tag: "RPoolConnReply"; ref: bigint; res: Result<RedisConn, string> } | { tag: "RPoolCancelAck"; ref: bigint } | { tag: "RPoolStatsReply"; ref: bigint; stats: RedisPoolStats } | { tag: "RPoolStopReply"; ref: bigint; ok: boolean };
  export function RPoolConnReply(ref: bigint, res: Result<RedisConn, string>): RedisPoolReply { return { tag: "RPoolConnReply", ref, res }; }
  export function RPoolCancelAck(ref: bigint): RedisPoolReply { return { tag: "RPoolCancelAck", ref }; }
  export function RPoolStatsReply(ref: bigint, stats: RedisPoolStats): RedisPoolReply { return { tag: "RPoolStatsReply", ref, stats }; }
  export function RPoolStopReply(ref: bigint, ok: boolean): RedisPoolReply { return { tag: "RPoolStopReply", ref, ok }; }

  /** Handle wrapping a running Redis connection pool manager actor. */
  export interface RedisPool {
    readonly actor: Pid<RedisPoolMsg>;
  }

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

  /** Process-wide unique correlation ref via acr-make-ref (falling back to monotonic clock on stock runtime). */
  // local
  /** @caps (!io !actors) */
  function freshRef(): bigint {
    const r = ref.acrMakeRef();
    if ((r === null)) {
      return sysTimeNs();
    } else {
      return r;
    }
  }

  /** Pre-allocated decimal strings for 0..63 to avoid per-token integer formatting allocations. */
  // local
  function smallIntTable(): readonly string[] {
    return ["0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63"];
  }

  /** Format integer n as decimal string, using the zero-alloc constant table for 0..63. */
  // local
  function intStr(n: bigint): string {
    if (((n >= 0n) && (n < 64n))) {
      return al_vec_ref(smallIntTable(), n);
    } else {
      return al_str(n);
    }
  }

  /** Return t iff s can be framed as a RESP line: no CR or LF bytes and at most RESP-MAX-LINE-LEN bytes. */
  // local
  function lineSafeP(s: string): boolean {
    return (
      al_bool((al_len(s) <= 65536n)) &&
      (al_bool((bytesFindByte(s, 0n, 13n) < 0n)) && al_bool((bytesFindByte(s, 0n, 10n) < 0n)))
    );
  }

  /** Push a length-prefixed blob (bulk string or blob error) onto reversed chunk list acc. */
  // local
  function pushBlob(prefix: string, s: string, acc: readonly string[]): Result<readonly string[], string> {
    const n = al_len(s);
    if ((n > 16777216n)) {
      return err("limit: RESP bulk payload exceeds 16 MiB");
    } else {
      return ok(cons("\r\n", cons(s, cons("\r\n", cons(intStr(n), cons(prefix, acc))))));
    }
  }

  /** Prepend reversed RespVal items tagged with depth onto worklist rest in wire order (O(1) stack). */
  // local
  function pushEncItemsRev(rxs: readonly RespVal[], depth: bigint, rest: readonly [RespVal, bigint][]): readonly [RespVal, bigint][] {
    if ((rxs === null)) {
      return rest;
    } else {
      return pushEncItemsRev(tail(rxs), depth, cons(cons(head(rxs), depth), rest));
    }
  }

  /** Prepend reversed (key . val) RespVal pairs tagged with depth onto worklist rest so keys precede values (O(1) stack). */
  // local
  function pushEncPairsRev(rxs: readonly [RespVal, RespVal][], depth: bigint, rest: readonly [RespVal, bigint][]): readonly [RespVal, bigint][] {
    if ((rxs === null)) {
      return rest;
    } else {
      const kv = head(rxs);
      return pushEncPairsRev(tail(rxs), depth, cons(cons(kv[0], depth), cons(cons(kv[1], depth), rest)));
    }
  }

  /** Strictly self-tail-recursive explicit-worklist RESP3 encoder (O(1) stack under Wasm32 --wasm-no-tail-call). */
  // local
  function encodeStackLoop(work: readonly [RespVal, bigint][], acc: readonly string[]): Result<readonly string[], string> {
    if ((work === null)) {
      return ok(acc);
    } else {
      const item = head(work);
      const v = item[0];
      const depth = item[1];
      const tail_2 = tail(work);
      if ((depth > 64n)) {
        return err("limit: RESP nesting depth exceeds 64");
      } else {
        const __xar_m = v;
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespSimple")) {
          const s = __xar_m.val;
          if (al_truthy(lineSafeP(s))) {
            return encodeStackLoop(tail_2, cons("\r\n", cons(s, cons("+", acc))));
          } else {
            return err("protocol: CR/LF in RESP simple string");
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespError")) {
          const s = __xar_m.val;
          if (al_truthy(lineSafeP(s))) {
            return encodeStackLoop(tail_2, cons("\r\n", cons(s, cons("-", acc))));
          } else {
            return err("protocol: CR/LF in RESP simple error");
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespInt")) {
          const n = __xar_m.val;
          return encodeStackLoop(tail_2, cons("\r\n", cons(intStr(n), cons(":", acc))));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespBulk")) {
          const s = __xar_m.val;
          const __xar_m_2 = pushBlob("$", s, acc);
          if (false) {
            return err(e);
          }
          if (false) {
            return encodeStackLoop(tail_2, acc1);
          }
          return null;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespNull")) {
          return encodeStackLoop(tail_2, cons("_\r\n", acc));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespBool")) {
          const b = __xar_m.val;
          return encodeStackLoop(tail_2, cons((al_truthy(b) ? "#t\r\n" : "#f\r\n"), acc));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespDouble")) {
          const d = __xar_m.val;
          const s = f64ToStr(d);
          const __xar_m_2 = parseRespDouble(s);
          if (false) {
            return err("protocol: RESP3 double has no valid wire form");
          }
          if (false) {
            return encodeStackLoop(tail_2, cons("\r\n", cons(s, cons(",", acc))));
          }
          return null;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespBigNum")) {
          const s = __xar_m.val;
          if ((al_truthy(lineSafeP(s)) && al_truthy(validBignumP(s)))) {
            return encodeStackLoop(tail_2, cons("\r\n", cons(s, cons("(", acc))));
          } else {
            return err("protocol: invalid RESP3 bignum");
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespBlobError")) {
          const s = __xar_m.val;
          const __xar_m_2 = pushBlob("!", s, acc);
          if (false) {
            return err(e);
          }
          if (false) {
            return encodeStackLoop(tail_2, acc1);
          }
          return null;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespVerbatim")) {
          const enc = __xar_m.enc;
          const s = __xar_m.val;
          if ((!(al_len(enc) === 3n))) {
            return err("protocol: RESP3 verbatim encoding must be 3 bytes");
          } else {
            const n = al_wrap((4n + al_len(s)));
            if ((n > 16777216n)) {
              return err("limit: RESP bulk payload exceeds 16 MiB");
            } else {
              return encodeStackLoop(tail_2, cons("\r\n", cons(s, cons(":", cons(enc, cons("\r\n", cons(intStr(n), cons("=", acc))))))));
            }
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespArray")) {
          const items = __xar_m.items;
          const cnt = al_len(items);
          if ((cnt > 65536n)) {
            return err("limit: RESP aggregate exceeds 65536 elements");
          } else {
            return encodeStackLoop(pushEncItemsRev(reverse(items), al_wrap((depth + 1n)), tail_2), cons("\r\n", cons(intStr(cnt), cons("*", acc))));
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespMap")) {
          const entries = __xar_m.entries;
          const cnt = al_len(entries);
          if ((cnt > 65536n)) {
            return err("limit: RESP aggregate exceeds 65536 elements");
          } else {
            return encodeStackLoop(pushEncPairsRev(reverse(entries), al_wrap((depth + 1n)), tail_2), cons("\r\n", cons(intStr(cnt), cons("%", acc))));
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespSet")) {
          const items = __xar_m.items;
          const cnt = al_len(items);
          if ((cnt > 65536n)) {
            return err("limit: RESP aggregate exceeds 65536 elements");
          } else {
            return encodeStackLoop(pushEncItemsRev(reverse(items), al_wrap((depth + 1n)), tail_2), cons("\r\n", cons(intStr(cnt), cons("~", acc))));
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespPush")) {
          const items = __xar_m.items;
          const cnt = al_len(items);
          if ((cnt > 65536n)) {
            return err("limit: RESP aggregate exceeds 65536 elements");
          } else {
            return encodeStackLoop(pushEncItemsRev(reverse(items), al_wrap((depth + 1n)), tail_2), cons("\r\n", cons(intStr(cnt), cons(">", acc))));
          }
        }
        return null;
      }
    }
  }

  /** Encode one RespVal at nesting depth onto reversed chunk list acc using O(1) call stack. */
  // local
  function encodeDepthAcc(v: RespVal, depth: bigint, acc: readonly string[]): Result<readonly string[], string> {
    return encodeStackLoop([cons(v, depth)], acc);
  }

  /** Encode any RespVal into canonical RESP3 wire bytes in a single pass, or (Err msg) on error. */
  export function respEncode(v: RespVal): Result<string, string> {
    const __xar_m = v;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespSimple")) {
      const s = __xar_m.val;
      if (al_truthy(lineSafeP(s))) {
        return ok(("+" + s + "\r\n"));
      } else {
        return err("protocol: CR/LF in RESP simple string");
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespError")) {
      const s = __xar_m.val;
      if (al_truthy(lineSafeP(s))) {
        return ok(("-" + s + "\r\n"));
      } else {
        return err("protocol: CR/LF in RESP simple error");
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespInt")) {
      const n = __xar_m.val;
      return ok((":" + intStr(n) + "\r\n"));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespBulk")) {
      const s = __xar_m.val;
      const n = al_len(s);
      if ((n > 16777216n)) {
        return err("limit: RESP bulk payload exceeds 16 MiB");
      } else {
        return ok(("$" + intStr(n) + "\r\n" + s + "\r\n"));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespNull")) {
      return ok("_\r\n");
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RespBool")) {
      const b = __xar_m.val;
      return ok((al_truthy(b) ? "#t\r\n" : "#f\r\n"));
    }
    const __xar_m_2 = encodeDepthAcc(v, 0n, null);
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
  function pushCmdArgs(args: readonly string[], acc: readonly string[]): readonly string[] {
    if ((args === null)) {
      return acc;
    } else {
      const a = head(args);
      return pushCmdArgs(tail(args), cons("\r\n", cons(a, cons("\r\n", cons(intStr(al_len(a)), cons("$", acc))))));
    }
  }

  /**
   * Encode a Redis command (list of argument strings) as a RESP array of length-prefixed bulk strings,
   * which is binary-safe and therefore immune to CRLF frame injection. Fast-paths 1..4 arg commands.
   */
  export function respEncodeCmd(args: readonly string[]): string {
    if ((args === null)) {
      return "*0\r\n";
    } else {
      const a0 = head(args);
      const r1 = tail(args);
      if ((r1 === null)) {
        return ("*1\r\n$" + intStr(al_len(a0)) + "\r\n" + a0 + "\r\n");
      } else {
        const a1 = head(r1);
        const r2 = tail(r1);
        if ((r2 === null)) {
          return ("*2\r\n$" + intStr(al_len(a0)) + "\r\n" + a0 + "\r\n$" + intStr(al_len(a1)) + "\r\n" + a1 + "\r\n");
        } else {
          const a2 = head(r2);
          const r3 = tail(r2);
          if ((r3 === null)) {
            return ("*3\r\n$" + intStr(al_len(a0)) + "\r\n" + a0 + "\r\n$" + intStr(al_len(a1)) + "\r\n" + a1 + "\r\n$" + intStr(al_len(a2)) + "\r\n" + a2 + "\r\n");
          } else {
            const a3 = head(r3);
            const r4 = tail(r3);
            if ((r4 === null)) {
              return ("*4\r\n$" + intStr(al_len(a0)) + "\r\n" + a0 + "\r\n$" + intStr(al_len(a1)) + "\r\n" + a1 + "\r\n$" + intStr(al_len(a2)) + "\r\n" + a2 + "\r\n$" + intStr(al_len(a3)) + "\r\n" + a3 + "\r\n");
            } else {
              return bytesConcat(reverse(pushCmdArgs(args, cons("\r\n", cons(intStr(al_len(args)), ["*"])))));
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
  function findCrlf(buf: string, n: bigint, pos: bigint, limit: bigint): bigint {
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
  function parseStrictIntLoop(s: string, pos: bigint, end: bigint, neg: boolean, acc: bigint): Result<bigint, string> {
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
          return parseStrictIntLoop(s, al_wrap((pos + 1n)), end, neg, al_wrap((al_wrap((acc * 10n)) - d)));
        }
      }
    }
  }

  /**
   * Strictly parse an exact signed 61-bit decimal integer from s[start..end) with zero slicing
   * (non-empty, optional leading '-' or '+').
   */
  // local
  function parseStrictIntRange(s: string, start: bigint, end: bigint): Result<bigint, string> {
    if ((start >= end)) {
      return err("protocol: empty integer in RESP frame");
    } else if ((al_at(s, start) === 45n)) {
      if ((al_wrap((start + 1n)) === end)) {
        return err("protocol: lone minus sign in RESP integer");
      } else {
        return parseStrictIntLoop(s, al_wrap((start + 1n)), end, true, 0n);
      }
    } else if ((al_at(s, start) === 43n)) {
      if ((al_wrap((start + 1n)) === end)) {
        return err("protocol: lone plus sign in RESP integer");
      } else {
        return parseStrictIntLoop(s, al_wrap((start + 1n)), end, null, 0n);
      }
    } else {
      return parseStrictIntLoop(s, start, end, null, 0n);
    }
  }

  /**
   * Parse a non-negative RESP length directly from s[start..end) with zero slicing, rejecting '+'
   * signs, '-0', and negative lengths other than literal "-1" when allow-neg1 is true.
   */
  // local
  function parseRespLenRange(s: string, start: bigint, end: bigint, allowNeg1: boolean): Result<bigint, string> {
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
      return parseStrictIntLoop(s, start, end, null, 0n);
    }
  }

  /** Verify that s is a syntactically valid decimal big number (optional '-' or '+', 1+ ASCII digits). */
  // local
  function validBignumLoop(s: string, pos: bigint, n: bigint): boolean {
    if ((pos === n)) {
      return true;
    } else {
      const c = al_at(s, pos);
      if (((c >= 48n) && (c <= 57n))) {
        return validBignumLoop(s, al_wrap((pos + 1n)), n);
      } else {
        return null;
      }
    }
  }

  /** Validate a RESP3 BigNumber payload string. */
  // local
  function validBignumP(s: string): boolean {
    const n = al_len(s);
    if ((n === 0n)) {
      return null;
    } else if (((al_at(s, 0n) === 45n) || (al_at(s, 0n) === 43n))) {
      return ((n > 1n) ? validBignumLoop(s, 1n, n) : null);
    } else {
      return validBignumLoop(s, 0n, n);
    }
  }

  /** Return the index of the first non-digit byte in s at or after pos (n when all digits). */
  // local
  function skipDigits(s: string, pos: bigint, n: bigint): bigint {
    if (((pos < n) && (al_at(s, pos) >= 48n) && (al_at(s, pos) <= 57n))) {
      return skipDigits(s, al_wrap((pos + 1n)), n);
    } else {
      return pos;
    }
  }

  /** Validate the exponent tail `[eE][+-]?digit+` (or nothing) of a RESP3 double starting at pos. */
  // local
  function validDoubleExp(s: string, pos: bigint, n: bigint): boolean {
    if ((pos === n)) {
      return true;
    } else if ((!((al_at(s, pos) === 101n) || (al_at(s, pos) === 69n)))) {
      return null;
    } else {
      const p1 = al_wrap((pos + 1n));
      const p2 = (((p1 < n) && ((al_at(s, p1) === 43n) || (al_at(s, p1) === 45n))) ? al_wrap((p1 + 1n)) : p1);
      const p3 = skipDigits(s, p2, n);
      return (al_bool((p3 > p2)) && al_bool((p3 === n)));
    }
  }

  /** Validate a finite RESP3 double `[+-]?digit+(.digit+)?([eE][+-]?digit+)?` before calling f64. */
  // local
  function validDoubleP(s: string): boolean {
    const n = al_len(s);
    const p0 = (((n > 0n) && ((al_at(s, 0n) === 45n) || (al_at(s, 0n) === 43n))) ? 1n : 0n);
    const p1 = skipDigits(s, p0, n);
    if ((p1 === p0)) {
      return null;
    } else if (((p1 < n) && (al_at(s, p1) === 46n))) {
      const p2 = skipDigits(s, al_wrap((p1 + 1n)), n);
      return ((p2 > al_wrap((p1 + 1n))) ? validDoubleExp(s, p2, n) : null);
    } else {
      return validDoubleExp(s, p1, n);
    }
  }

  /** Parse a RESP3 double payload (supporting inf, +inf, -inf, nan, and finite decimal/scientific forms). */
  // local
  function parseRespDouble(s: string): Result<number, string> {
    if ((al_equal(s, "inf") || al_equal(s, "+inf"))) {
      return ok(f64("inf"));
    } else if (al_equal(s, "-inf")) {
      return ok(f64("-inf"));
    } else if (al_equal(s, "nan")) {
      return ok(f64("nan"));
    } else if (al_truthy(validDoubleP(s))) {
      return ok(f64(s));
    } else {
      return err("protocol: invalid RESP3 double literal");
    }
  }

  /** Decode a length-prefixed bulk payload starting after the header CRLF. */
  // local
  function decodeBulkPayload(buf: string, n: bigint, bodyStart: bigint, blen: bigint): Result<[string, bigint], string> {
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
  export function letOk(bnds: unknown, ...body: readonly unknown[]): unknown {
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
  export function withCrlf(crVar: unknown, buf: unknown, n: unknown, lstart: unknown, body: unknown): unknown {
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
  export function decodeBulkSlice(buf: unknown, n: unknown, bstart: unknown, blen: unknown): unknown {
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
  export type RespDecFrame = { tag: "DecSeq"; kind: bigint; rem: bigint; items: readonly RespVal[] } | { tag: "DecMap"; rem: bigint; key: RespVal | null; entries: readonly [RespVal, RespVal][] } | { tag: "DecAttr"; remVals: bigint };
  export function DecSeq(kind: bigint, rem: bigint, items: readonly RespVal[]): RespDecFrame { return { tag: "DecSeq", kind, rem, items }; }
  export function DecMap(rem: bigint, key: RespVal | null, entries: readonly [RespVal, RespVal][]): RespDecFrame { return { tag: "DecMap", rem, key, entries }; }
  export function DecAttr(remVals: bigint): RespDecFrame { return { tag: "DecAttr", remVals }; }

  /** Wrap a completed sequence of RESP items according to DecSeq kind (0=Array, 1=Set, 2=Push). */
  // local
  function wrapSeqVal(kind: bigint, items: readonly RespVal[]): RespVal {
    if ((kind === 0n)) {
      return RespArray(items);
    } else if ((kind === 1n)) {
      return RespSet(items);
    } else {
      return RespPush(items);
    }
  }

  /** Unwind completed aggregate frames after decoding one RespVal; returns (values done? top-val frames depth). */
  // local
  function deliverRespFrames(val: RespVal, frames: readonly RespDecFrame[], depth: bigint): [boolean, RespVal, readonly RespDecFrame[], bigint] {
    if ((frames === null)) {
      return [true, val, null, depth];
    } else {
      const top = head(frames);
      const rest = tail(frames);
      const __xar_m = top;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "DecSeq")) {
        const kind = __xar_m.kind;
        const rem = __xar_m.rem;
        const items = __xar_m.items;
        const items1 = cons(val, items);
        const rem1 = al_wrap((rem - 1n));
        if ((rem1 === 0n)) {
          return deliverRespFrames(wrapSeqVal(kind, reverse(items1)), rest, al_wrap((depth - 1n)));
        } else {
          return [null, val, cons(DecSeq(kind, rem1, items1), rest), depth];
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "DecMap")) {
        const rem = __xar_m.rem;
        const key = __xar_m.key;
        const entries = __xar_m.entries;
        if ((key === null)) {
          return [null, val, cons(DecMap(rem, val, entries), rest), depth];
        } else {
          const entries1 = cons(cons(key, val), entries);
          const rem1 = al_wrap((rem - 1n));
          if ((rem1 === 0n)) {
            return deliverRespFrames(RespMap(reverse(entries1)), rest, al_wrap((depth - 1n)));
          } else {
            return [null, val, cons(DecMap(rem1, null, entries1), rest), depth];
          }
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "DecAttr")) {
        const remVals = __xar_m.remVals;
        if ((remVals === 0n)) {
          return deliverRespFrames(val, rest, al_wrap((depth - 1n)));
        } else {
          return [null, val, cons(DecAttr(al_wrap((remVals - 1n))), rest), depth];
        }
      }
      return null;
    }
  }

  /** General bulk string decoder fallback after prefix '$' when length is not 1-2 ASCII digits. */
  // local
  function decodeBulkSlow(buf: string, n: bigint, lstart: bigint): Result<[RespVal, bigint], string> {
    return withCrlf(cr, buf, n, lstart, letOk((blen(parseRespLenRange(buf, lstart, cr, true)))(), (
      (blen === -1n)
        ? ok(cons(RespNull(), al_wrap((cr + 2n))))
        : letOk((p(decodeBulkPayload(buf, n, al_wrap((cr + 2n)), blen)))(), ok(cons(RespBulk(head(p)), tail(p))))
    )));
  }

  /**
   * Fast-path bulk string decode after prefix '$': handles 1-digit and 2-digit lengths without
   * calling find-crlf or allocating intermediate Result/pair wrappers.
   */
  // local
  function decodeBulkFast(buf: string, n: bigint, lstart: bigint): Result<[RespVal, bigint], string> {
    const b0 = ((lstart < n) ? al_at(buf, lstart) : -1n);
    if (((b0 >= 48n) && (b0 <= 57n) && (al_wrap((lstart + 2n)) < n))) {
      const b1 = al_at(buf, al_wrap((lstart + 1n)));
      if (((b1 === 13n) && (al_at(buf, al_wrap((lstart + 2n))) === 10n))) {
        return decodeBulkSlice(buf, n, al_wrap((lstart + 3n)), al_wrap((b0 - 48n)));
      } else if (((b1 >= 48n) &&
        (b1 <= 57n) &&
        (al_wrap((lstart + 3n)) < n) &&
        (al_at(buf, al_wrap((lstart + 2n))) === 13n) &&
        (al_at(buf, al_wrap((lstart + 3n))) === 10n))) {
        return decodeBulkSlice(buf, n, al_wrap((lstart + 4n)), al_wrap((al_wrap((al_wrap((b0 - 48n)) * 10n)) + al_wrap((b1 - 48n)))));
      } else {
        return decodeBulkSlow(buf, n, lstart);
      }
    } else {
      return decodeBulkSlow(buf, n, lstart);
    }
  }

  /** Decode one leaf (non-aggregate) RESP3/RESP2 frame whose header line spans buf[lstart..cr). */
  // local
  function decodeLeafFrame(prefix: bigint, buf: string, n: bigint, lstart: bigint, cr: bigint, next: bigint): Result<[RespVal, bigint], string> {
    if ((prefix === 43n)) {
      return ok(cons(RespSimple(al_sub(buf, lstart, cr)), next));
    } else if ((prefix === 58n)) {
      return letOk((v(parseStrictIntRange(buf, lstart, cr)))(), ok(cons(RespInt(v), next)));
    } else if ((prefix === 45n)) {
      return ok(cons(RespError(al_sub(buf, lstart, cr)), next));
    } else if ((prefix === 95n)) {
      if ((cr === lstart)) {
        return ok(cons(RespNull(), next));
      } else {
        return err("protocol: non-empty RESP3 null frame");
      }
    } else if ((prefix === 35n)) {
      if ((al_wrap((cr - lstart)) === 1n)) {
        const bc = al_at(buf, lstart);
        if ((bc === 116n)) {
          return ok(cons(RespBool(true), next));
        } else if ((bc === 102n)) {
          return ok(cons(RespBool(null), next));
        } else {
          return err("protocol: invalid RESP3 boolean (expected t or f)");
        }
      } else {
        return err("protocol: invalid RESP3 boolean (expected t or f)");
      }
    } else if ((prefix === 44n)) {
      return letOk((d(parseRespDouble(al_sub(buf, lstart, cr))))(), ok(cons(RespDouble(d), next)));
    } else if ((prefix === 40n)) {
      const line = al_sub(buf, lstart, cr);
      if (al_truthy(validBignumP(line))) {
        return ok(cons(RespBigNum(line), next));
      } else {
        return err("protocol: invalid RESP3 bignum");
      }
    } else if ((prefix === 33n)) {
      return letOk((blen(parseRespLenRange(buf, lstart, cr, null)))(p(decodeBulkPayload(buf, n, next, blen))), ok(cons(RespBlobError(head(p)), tail(p))));
    } else if ((prefix === 61n)) {
      return letOk((blen(parseRespLenRange(buf, lstart, cr, null)))(), (
        (blen < 4n)
          ? err("protocol: RESP3 verbatim length < 4")
          : letOk((p(decodeBulkPayload(buf, n, next, blen)))(), (() => {
            const body = head(p);
            if ((!(al_at(body, 3n) === 58n))) {
              return err("protocol: RESP3 verbatim missing ':' separator");
            } else {
              return ok(cons(RespVerbatim(al_sub(body, 0n, 3n), al_sub(body, 4n, al_len(body))), tail(p)));
            }
          })())
      ));
    } else {
      return err("protocol: unknown RESP prefix byte");
    }
  }

  /** Strictly self-tail-recursive explicit-stack RESP3/RESP2 decoder (O(1) stack on Wasm32 --wasm-no-tail-call). */
  // local
  function decodeRespLoop(buf: string, n: bigint, pos: bigint, depth: bigint, frames: readonly RespDecFrame[]): Result<[RespVal, bigint], string> {
    if ((depth > 64n)) {
      return err("limit: RESP nesting depth exceeds 64");
    } else if ((pos >= n)) {
      return err("incomplete: empty buffer");
    } else {
      const prefix = al_at(buf, pos);
      const lstart = al_wrap((pos + 1n));
      if ((prefix === 36n)) {
        return letOk((p(decodeBulkFast(buf, n, lstart)))(), (() => {
          const [done, v, fs, d1]: [boolean, RespVal, readonly RespDecFrame[], bigint] = deliverRespFrames(head(p), frames, depth);
          if (al_truthy(done)) {
            return ok(cons(v, tail(p)));
          } else {
            return decodeRespLoop(buf, n, tail(p), d1, fs);
          }
        })());
      } else {
        return withCrlf(cr, buf, n, lstart, (() => {
          const next = al_wrap((cr + 2n));
          if (((prefix === 42n) || (prefix === 126n) || (prefix === 62n))) {
            return letOk((cnt(parseRespLenRange(buf, lstart, cr, al_bool((prefix === 42n)))))(), (((prefix === 42n) && (cnt === -1n)) ? (() => {
              const [done, v, fs, d1]: [boolean, RespVal, readonly RespDecFrame[], bigint] = deliverRespFrames(RespNull(), frames, depth);
              if (al_truthy(done)) {
                return ok(cons(v, next));
              } else {
                return decodeRespLoop(buf, n, next, d1, fs);
              }
            })() : (((cnt < 0n) || (cnt > 65536n)) ? err(((prefix === 42n) ? "limit: RESP array length out of bounds" : ((prefix === 126n) ? "limit: RESP3 set length out of bounds" : "limit: RESP3 push length out of bounds"))) : ((cnt === 0n) ? (() => {
              const emptyV = ((prefix === 42n) ? RespArray(null) : ((prefix === 126n) ? RespSet(null) : RespPush(null)));
              const [done, v, fs, d1]: [boolean, RespVal, readonly RespDecFrame[], bigint] = deliverRespFrames(emptyV, frames, depth);
              if (al_truthy(done)) {
                return ok(cons(v, next));
              } else {
                return decodeRespLoop(buf, n, next, d1, fs);
              }
            })() : (() => {
              const kind = ((prefix === 42n) ? 0n : ((prefix === 126n) ? 1n : 2n));
              return decodeRespLoop(buf, n, next, al_wrap((depth + 1n)), cons(DecSeq(kind, cnt, null), frames));
            })()))));
          } else if ((prefix === 37n)) {
            return letOk((cnt(parseRespLenRange(buf, lstart, cr, null)))(), (((cnt < 0n) || (cnt > 65536n)) ? err("limit: RESP3 map length out of bounds") : ((cnt === 0n) ? (() => {
              const [done, v, fs, d1]: [boolean, RespVal, readonly RespDecFrame[], bigint] = deliverRespFrames(RespMap(null), frames, depth);
              if (al_truthy(done)) {
                return ok(cons(v, next));
              } else {
                return decodeRespLoop(buf, n, next, d1, fs);
              }
            })() : decodeRespLoop(buf, n, next, al_wrap((depth + 1n)), cons(DecMap(cnt, null, null), frames)))));
          } else if ((prefix === 124n)) {
            return letOk((cnt(parseRespLenRange(buf, lstart, cr, null)))(), (
              ((cnt < 0n) || (cnt > 65536n))
                ? err("limit: RESP3 attribute length out of bounds")
                : decodeRespLoop(buf, n, next, al_wrap((depth + 1n)), cons(DecAttr(al_wrap((cnt << 1n))), frames))
            ));
          } else {
            return letOk((p(decodeLeafFrame(prefix, buf, n, lstart, cr, next)))(), (() => {
              const [done, v, fs, d1]: [boolean, RespVal, readonly RespDecFrame[], bigint] = deliverRespFrames(head(p), frames, depth);
              if (al_truthy(done)) {
                return ok(cons(v, tail(p)));
              } else {
                return decodeRespLoop(buf, n, tail(p), d1, fs);
              }
            })());
          }
        })());
      }
    }
  }

  /** Decode one RESP3/RESP2 frame at pos with explicit nesting depth guard in O(1) call stack. */
  // local
  function decodeRespDepth(buf: string, n: bigint, pos: bigint, depth: bigint): Result<[RespVal, bigint], string> {
    return decodeRespLoop(buf, n, pos, depth, null);
  }

  /** Decode one RESP3/RESP2 frame starting at pos, returning (Ok (cons RespVal next-pos)). */
  export function respDecodeAt(buf: string, pos: bigint): Result<[RespVal, bigint], string> {
    if ((pos < 0n)) {
      return err("protocol: negative decode offset");
    } else {
      return decodeRespDepth(buf, al_len(buf), pos, 0n);
    }
  }

  /** Decode a single RESP3/RESP2 frame from buf starting at offset 0. */
  export function respDecode(buf: string): Result<RespVal, string> {
    return letOk((p(respDecodeAt(buf, 0n)))(), ok(head(p)));
  }

  /** Return t iff err starts with "incomplete:" (meaning more TCP bytes are required). */
  // local
  function errIncompleteP(err: string): boolean {
    return stringEqAt(err, 0n, "incomplete:");
  }

  /** Monotonic deadline in nanoseconds timeout-ms from now. */
  // local
  /** @caps !io */
  function deadlineAfter(timeoutMs: bigint): bigint {
    return al_wrap((sysTimeNs() + al_wrap((timeoutMs * 1000000n))));
  }

  /** Milliseconds left before deadline (rounded up), or 0 once it has passed. */
  // local
  /** @caps !io */
  function remainingMs(deadline: bigint): bigint {
    const left = al_wrap((deadline - sysTimeNs()));
    if ((left <= 0n)) {
      return 0n;
    } else {
      return al_wrap((al_wrap(al_div(left, 1000000n)) + 1n));
    }
  }

  /** Write all bytes of data to fd before deadline, returning t on full write. */
  // local
  /** @caps !io */
  function tcpWriteAll(fd: bigint, data: string, deadline: bigint): boolean {
    const tmo = remainingMs(deadline);
    if ((tmo <= 0n)) {
      return null;
    } else {
      const w = net.acrTcpWriteOpt(fd, data, tmo);
      return (al_bool((!(w === null))) && al_bool((w === al_len(data))));
    }
  }

  /** Join a newest-first chunk list into one buffer with a single copy. */
  // local
  function joinChunks(chunks: readonly string[]): string {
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
  export interface RespScan {
    readonly status: bigint;
    readonly rem: bigint;
    readonly skip: bigint;
    readonly lineChunks: readonly string[];
    readonly lineLen: bigint;
    readonly prevCr: boolean;
  }

  /** Construct a terminal RespScan signaling resp-fill to join once and run resp-decode-at. */
  // local
  function respScanDone(): RespScan {
    return makeRespscan(1n, 0n, 0n, null, 0n, null);
  }

  /** Advance RespScan over one complete CRLF-terminated header line s[lo..hi). */
  // local
  function respScanLineRange(s: string, lo: bigint, hi: bigint, rem: bigint): RespScan {
    if ((lo >= hi)) {
      return respScanDone();
    } else {
      const prefix = al_at(s, lo);
      const lstart = al_wrap((lo + 1n));
      if (((prefix === 36n) || (prefix === 33n) || (prefix === 61n))) {
        const __xar_m = parseRespLenRange(s, lstart, hi, al_bool((prefix === 36n)));
        if (false) {
          return respScanDone();
        }
        if (false) {
          if (((prefix === 36n) && (blen === -1n))) {
            const rem1 = al_wrap((rem - 1n));
            if ((rem1 <= 0n)) {
              return respScanDone();
            } else {
              return makeRespscan(0n, rem1, 0n, null, 0n, null);
            }
          } else if (((blen < 0n) || (blen > 16777216n))) {
            return respScanDone();
          } else {
            return makeRespscan(0n, rem, al_wrap((blen + 2n)), null, 0n, null);
          }
        }
        return null;
      } else if (((prefix === 42n) || (prefix === 126n) || (prefix === 62n))) {
        const __xar_m = parseRespLenRange(s, lstart, hi, al_bool((prefix === 42n)));
        if (false) {
          return respScanDone();
        }
        if (false) {
          if (((prefix === 42n) && (cnt === -1n))) {
            const rem1 = al_wrap((rem - 1n));
            if ((rem1 <= 0n)) {
              return respScanDone();
            } else {
              return makeRespscan(0n, rem1, 0n, null, 0n, null);
            }
          } else if (((cnt < 0n) || (cnt > 65536n))) {
            return respScanDone();
          } else {
            const rem1 = al_wrap((al_wrap((rem - 1n)) + cnt));
            if (((rem1 <= 0n) || (rem1 > 16842768n))) {
              return respScanDone();
            } else {
              return makeRespscan(0n, rem1, 0n, null, 0n, null);
            }
          }
        }
        return null;
      } else if (((prefix === 37n) || (prefix === 124n))) {
        const __xar_m = parseRespLenRange(s, lstart, hi, null);
        if (false) {
          return respScanDone();
        }
        if (false) {
          if (((cnt < 0n) || (cnt > 65536n))) {
            return respScanDone();
          } else {
            const rem1 = al_wrap((((prefix === 37n) ? al_wrap((rem - 1n)) : rem) + al_wrap((cnt << 1n))));
            if (((rem1 <= 0n) || (rem1 > 16842768n))) {
              return respScanDone();
            } else {
              return makeRespscan(0n, rem1, 0n, null, 0n, null);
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
          return respScanDone();
        } else {
          return makeRespscan(0n, rem1, 0n, null, 0n, null);
        }
      } else {
        return respScanDone();
      }
    }
  }

  /** Incrementally scan newly arrived chunk[pos..n) in O(|chunk|), skipping bulk payloads in O(1). */
  // local
  function respScanChunk(sc: RespScan, chunk: string, pos: bigint, n: bigint): RespScan {
    if (((!(respscanStatus(sc) === 0n)) || (pos >= n))) {
      return sc;
    } else if ((respscanSkip(sc) > 0n)) {
      const avail = al_wrap((n - pos));
      const sk = respscanSkip(sc);
      if ((avail < sk)) {
        return respscanWithSkip(sc, al_wrap((sk - avail)));
      } else {
        const rem1 = al_wrap((respscanRem(sc) - 1n));
        if ((rem1 <= 0n)) {
          return respScanDone();
        } else {
          return respScanChunk(makeRespscan(0n, rem1, 0n, null, 0n, null), chunk, al_wrap((pos + sk)), n);
        }
      }
    } else if ((al_truthy(respscanPrevCr(sc)) && (al_at(chunk, pos) === 10n))) {
      const raw = joinChunks(respscanLineChunks(sc));
      const rlen = al_len(raw);
      const sc1 = respScanLineRange(raw, 0n, ((rlen > 0n) ? al_wrap((rlen - 1n)) : 0n), respscanRem(sc));
      return respScanChunk(sc1, chunk, al_wrap((pos + 1n)), n);
    } else {
      const lf = bytesFindByte(chunk, pos, 10n);
      const lcs = respscanLineChunks(sc);
      const llen = respscanLineLen(sc);
      if ((lf < 0n)) {
        const nl = al_wrap((llen + al_wrap((n - pos))));
        if ((nl > 65538n)) {
          return respScanDone();
        } else {
          const seg = ((pos === 0n) ? chunk : al_sub(chunk, pos, n));
          return makeRespscan(
            0n,
            respscanRem(sc),
            0n,
            cons(seg, lcs),
            nl,
            al_bool((al_at(chunk, al_wrap((n - 1n))) === 13n))
          );
        }
      } else if (((lf > pos) && (al_at(chunk, al_wrap((lf - 1n))) === 13n))) {
        const sc1 = (
          (lcs === null)
            ? respScanLineRange(chunk, pos, al_wrap((lf - 1n)), respscanRem(sc))
            : (() => {
              const line = joinChunks(cons(al_sub(chunk, pos, al_wrap((lf - 1n))), lcs));
              return respScanLineRange(line, 0n, al_len(line), respscanRem(sc));
            })()
        );
        return respScanChunk(sc1, chunk, al_wrap((lf + 1n)), n);
      } else {
        const nl = al_wrap((llen + al_wrap((al_wrap((lf + 1n)) - pos))));
        if ((nl > 65538n)) {
          return respScanDone();
        } else {
          return respScanChunk(makeRespscan(0n, respscanRem(sc), 0n, cons(al_sub(chunk, pos, al_wrap((lf + 1n))), lcs), nl, null), chunk, al_wrap((lf + 1n)), n);
        }
      }
    }
  }

  /** Read one socket chunk into chunks before deadline, advancing RespScan and continuing resp-fill. */
  // local
  /** @caps !io */
  function respFillRead(fd: bigint, chunks: readonly string[], total: bigint, sc: RespScan, deadline: bigint, blocking: boolean): Result<[RespVal, [string, bigint]], string> {
    const tmo = (al_truthy(blocking) ? remainingMs(deadline) : 0n);
    const remCap = al_wrap((16842768n - total));
    const sk = respscanSkip(sc);
    const remExact = (((sk > 0n) && (respscanRem(sc) === 1n)) ? sk : remCap);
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
          return respFillRead(fd, chunks, total, sc, deadline, true);
        }
      } else if ((al_len(chunk) === 0n)) {
        const joined = joinChunks(chunks);
        const __xar_m = respDecodeAt(joined, 0n);
        if (false) {
          return ok(cons(head(p), cons(joined, tail(p))));
        }
        if (false) {
          if (al_truthy(errIncompleteP(e))) {
            return err("io: unexpected EOF from Redis server");
          } else {
            return err(e);
          }
        }
        return null;
      } else {
        const cn = al_len(chunk);
        const sc1 = respScanChunk(sc, chunk, 0n, cn);
        return respFill(fd, cons(chunk, chunks), al_wrap((total + cn)), sc1, deadline, null);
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
  /** @caps !io */
  function respFill(fd: bigint, chunks: readonly string[], total: bigint, sc: RespScan, deadline: bigint, blocking: boolean): Result<[RespVal, [string, bigint]], string> {
    if (((!(respscanStatus(sc) === 0n)) || (total >= 16842768n))) {
      const joined = joinChunks(chunks);
      const __xar_m = respDecodeAt(joined, 0n);
      if (false) {
        return ok(cons(head(p), cons(joined, tail(p))));
      }
      if (false) {
        if (al_truthy(errIncompleteP(e))) {
          if ((total >= 16842768n)) {
            return err("limit: RESP frame buffer exceeded 16 MiB");
          } else {
            const sc2 = respScanChunk(makeRespscan(0n, 1n, 0n, null, 0n, null), joined, 0n, total);
            return respFillRead(fd, [joined], total, sc2, deadline, true);
          }
        } else {
          return err(e);
        }
      }
      return null;
    } else {
      return respFillRead(fd, chunks, total, sc, deadline, blocking);
    }
  }

  /**
   * Read one complete RESP frame at cursor cur (buffer . offset). Frames already buffered decode in
   * place without copying; otherwise the unread tail is compacted once and more bytes are read.
   */
  // local
  /** @caps !io */
  function readOneResp(fd: bigint, cur: [string, bigint], deadline: bigint): Result<[RespVal, [string, bigint]], string> {
    const buf = cur[0];
    const pos = cur[1];
    const __xar_m = respDecodeAt(buf, pos);
    if (false) {
      return ok(cons(head(p), cons(buf, tail(p))));
    }
    if (false) {
      if (al_truthy(errIncompleteP(e))) {
        const rest = ((pos === 0n) ? buf : al_sub(buf, pos, al_len(buf)));
        const rlen = al_len(rest);
        const sc0 = respScanChunk(makeRespscan(0n, 1n, 0n, null, 0n, null), rest, 0n, rlen);
        return respFill(fd, ((rlen === 0n) ? null : [rest]), rlen, sc0, deadline, true);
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
  /** @caps !io */
  function readReply(fd: bigint, cur: [string, bigint], deadline: bigint, skipped: bigint): Result<[RespVal, [string, bigint]], string> {
    const __xar_m = readOneResp(fd, cur, deadline);
    if (false) {
      return err(e);
    }
    if (false) {
      const __xar_m_2 = head(p);
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "RespPush")) {
        if ((skipped >= 4096n)) {
          return err("limit: too many out-of-band RESP3 push frames");
        } else {
          return readReply(fd, tail(p), deadline, al_wrap((skipped + 1n)));
        }
      }
      return ok(p);
    }
    return null;
  }

  /** Read rem consecutive command replies for a pipelined batch, returning the replies and the cursor. */
  // local
  /** @caps !io */
  function readNResps(fd: bigint, cur: [string, bigint], deadline: bigint, rem: bigint, acc: readonly RespVal[]): Result<[readonly RespVal[], [string, bigint]], string> {
    if ((rem === 0n)) {
      return ok(cons(reverse(acc), cur));
    } else {
      const __xar_m = readReply(fd, cur, deadline, 0n);
      if (false) {
        return err(e);
      }
      if (false) {
        return readNResps(fd, tail(p), deadline, al_wrap((rem - 1n)), cons(head(p), acc));
      }
      return null;
    }
  }

  /** Compact a cursor to its unread tail, copying at most once per request. */
  // local
  function curRest(cur: [string, bigint]): string {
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
  function validateCmdArgs(args: readonly string[]): string | null {
    if ((args === null)) {
      return "protocol: empty Redis command";
    } else {
      return null;
    }
  }

  /** Reject any empty command inside a pipelined batch so reply framing stays aligned with cmds. */
  // local
  function validatePipelineCmds(cmds: readonly (readonly string[])[]): string | null {
    if ((cmds === null)) {
      return null;
    } else if ((head(cmds) === null)) {
      return "protocol: empty Redis command";
    } else {
      return validatePipelineCmds(tail(cmds));
    }
  }

  /** Encode a list of Redis commands into one contiguous pipelined byte buffer in a single pass. */
  // local
  function encodePipeline(cmds: readonly (readonly string[])[], acc: readonly string[]): string {
    if ((cmds === null)) {
      return bytesConcat(reverse(acc));
    } else {
      const args = head(cmds);
      return encodePipeline(tail(cmds), pushCmdArgs(args, cons("\r\n", cons(intStr(al_len(args)), cons("*", acc)))));
    }
  }

  /**
   * Tail-recursive Wave-T9A connection actor owning the TCP socket fd and leftover read buffer.
   * Each request runs against one monotonic deadline of timeout-ms covering its write and all reads.
   */
  // local
  /** @caps (!io !actors) */
  function redisConnLoop(fd: bigint, buf: string, timeoutMs: bigint, closed: boolean): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RConnCmd")) {
      const reply = __xar_msg.reply;
      const ref_2 = __xar_msg.ref;
      const args = __xar_msg.args;
      const verr = validateCmdArgs(args);
      if (al_truthy(closed)) {
        send(reply, RConnValReply(ref_2, err("io: connection closed")));
        return redisConnLoop(fd, buf, timeoutMs, true);
      } else if ((!(verr === null))) {
        send(reply, RConnValReply(ref_2, err(verr)));
        return redisConnLoop(fd, buf, timeoutMs, null);
      } else {
        const wire = respEncodeCmd(args);
        const deadline = deadlineAfter(timeoutMs);
        if ((!(al_truthy(tcpWriteAll(fd, wire, deadline))))) {
          net.acrTcpClose(fd);
          send(reply, RConnValReply(ref_2, err("io: TCP write failed")));
          return redisConnLoop(fd, "", timeoutMs, true);
        } else {
          const __xar_m = readReply(fd, cons(buf, 0n), deadline, 0n);
          if (false) {
            send(reply, RConnValReply(ref_2, ok(head(p))));
            return redisConnLoop(fd, curRest(tail(p)), timeoutMs, null);
          }
          if (false) {
            net.acrTcpClose(fd);
            send(reply, RConnValReply(ref_2, err(e)));
            return redisConnLoop(fd, "", timeoutMs, true);
          }
          return null;
        }
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RConnPipeline")) {
      const reply = __xar_msg.reply;
      const ref_2 = __xar_msg.ref;
      const cmds = __xar_msg.cmds;
      const verr = ((cmds === null) ? null : validatePipelineCmds(cmds));
      if (al_truthy(closed)) {
        send(reply, RConnPipeReply(ref_2, err("io: connection closed")));
        return redisConnLoop(fd, buf, timeoutMs, true);
      } else if ((cmds === null)) {
        send(reply, RConnPipeReply(ref_2, ok(null)));
        return redisConnLoop(fd, buf, timeoutMs, null);
      } else if ((!(verr === null))) {
        send(reply, RConnPipeReply(ref_2, err(verr)));
        return redisConnLoop(fd, buf, timeoutMs, null);
      } else {
        const wire = encodePipeline(cmds, null);
        const deadline = deadlineAfter(timeoutMs);
        if ((!(al_truthy(tcpWriteAll(fd, wire, deadline))))) {
          net.acrTcpClose(fd);
          send(reply, RConnPipeReply(ref_2, err("io: TCP pipeline write failed")));
          return redisConnLoop(fd, "", timeoutMs, true);
        } else {
          const __xar_m = readNResps(fd, cons(buf, 0n), deadline, al_len(cmds), null);
          if (false) {
            send(reply, RConnPipeReply(ref_2, ok(head(p))));
            return redisConnLoop(fd, curRest(tail(p)), timeoutMs, null);
          }
          if (false) {
            net.acrTcpClose(fd);
            send(reply, RConnPipeReply(ref_2, err(e)));
            return redisConnLoop(fd, "", timeoutMs, true);
          }
          return null;
        }
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RConnClose")) {
      const reply = __xar_msg.reply;
      const ref_2 = __xar_msg.ref;
      if ((!al_truthy(closed))) {
        net.acrTcpClose(fd);
      }
      send(reply, RConnCloseReply(ref_2, true));
      return sym("closed");
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RConnShutdown")) {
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
  /** @caps (!io !actors) */
  export function redisConnect(host: string, port: bigint, timeoutMs: bigint): Result<RedisConn, string> {
    if (((timeoutMs < 1n) || (timeoutMs > 3600000n))) {
      return err("io: Redis timeout-ms must be in 1..3600000");
    } else {
      const fd = net.acrTcpConnectOpt(host, port, timeoutMs);
      if ((fd === null)) {
        return err("io: failed to connect to Redis server");
      } else {
        const actor = spawn(
          (() => {
            return redisConnLoop(fd, "", timeoutMs, null);
          }),
          null
        );
        return ok(makeRedisconn(actor, timeoutMs));
      }
    }
  }

  /** Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack. */
  // local
  function replyWaitMs(conn: RedisConn): bigint {
    return al_wrap((al_wrap((2n * redisconnTimeoutMs(conn))) + 1000n));
  }

  /** Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller. */
  // local
  /** @caps !actors */
  function drainConnReplies(): boolean {
    const got = (() => {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RConnValReply")) {
          return true;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RConnPipeReply")) {
          return true;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RConnCloseReply")) {
          return true;
        }
        return null;
      }
    })();
    if (al_truthy(got)) {
      return drainConnReplies();
    } else {
      return true;
    }
  }

  /** Await RConnValReply matching ref from actor up to rem ms, probing actor liveness on exponential slices. */
  // local
  /** @caps !actors */
  function awaitRconnVal(actor: Pid<RedisConnMsg>, ref: bigint, slice: bigint, rem: bigint, deadVal: Result<RespVal, string>, timeoutVal: Result<RespVal, string>): Result<RespVal, string> {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return cons(null, timeoutVal);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RConnValReply")) {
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
    } else if (al_truthy(__acr_rt_pid_alive(actor))) {
      return awaitRconnVal(actor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)), deadVal, timeoutVal);
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return deadVal;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RConnValReply")) {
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
  /** @caps !actors */
  function awaitRconnPipe(actor: Pid<RedisConnMsg>, ref: bigint, slice: bigint, rem: bigint, deadVal: Result<readonly RespVal[], string>, timeoutVal: Result<readonly RespVal[], string>): Result<readonly RespVal[], string> {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return cons(null, timeoutVal);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RConnPipeReply")) {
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
    } else if (al_truthy(__acr_rt_pid_alive(actor))) {
      return awaitRconnPipe(actor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)), deadVal, timeoutVal);
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return deadVal;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RConnPipeReply")) {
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
  export function connRpc(conn: unknown, reqCtor: unknown, reqArgs: unknown, awaitFn: unknown, deadVal: unknown, timeoutVal: unknown): unknown {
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
  export function redisCmdMatch(conn: unknown, cmdExpr: unknown, cmdName: unknown, ...clauses: readonly unknown[]): unknown {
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
  /** @caps (!io !actors) */
  export function redisCmd(conn: RedisConn, args: readonly string[]): Result<RespVal, string> {
    return connRpc(conn, rconncmd, args(), awaitRconnVal, err("io: connection closed"), err("io: redis-cmd actor reply timeout"));
  }

  /** Execute GET key, returning (Ok nil) on RESP null, (Ok val) on string, or (Err msg). */
  /** @caps (!io !actors) */
  export function redisGet(conn: RedisConn, key: string): Result<string | null, string> {
    return redisCmdMatch(conn, ["GET", key], "GET", RespNull()(ok(null)), RespBulk(s)(ok(s)), RespSimple(s)(ok(s)));
  }

  /** Execute SET key val, returning (Ok t) on success or (Err msg) on error. */
  /** @caps (!io !actors) */
  export function redisSet(conn: RedisConn, key: string, val: string): Result<boolean, string> {
    return redisCmdMatch(conn, ["SET", key, val], "SET", RespSimple(s)((al_equal(s, "OK") ? ok(true) : err(s))), RespBulk(s)((al_equal(s, "OK") ? ok(true) : err(s))));
  }

  /** Execute DEL key, returning the integer count of removed keys. */
  /** @caps (!io !actors) */
  export function redisDel(conn: RedisConn, key: string): Result<bigint, string> {
    return redisCmdMatch(conn, ["DEL", key], "DEL", RespInt(n)(ok(n)));
  }

  /** Execute INCR key, returning the incremented integer value. */
  /** @caps (!io !actors) */
  export function redisIncr(conn: RedisConn, key: string): Result<bigint, string> {
    return redisCmdMatch(conn, ["INCR", key], "INCR", RespInt(n)(ok(n)));
  }

  /** Send a batch of Redis commands in a single TCP write and return all RespVal replies in order. */
  /** @caps (!io !actors) */
  export function redisPipeline(conn: RedisConn, cmds: readonly (readonly string[])[]): Result<readonly RespVal[], string> {
    return connRpc(conn, rconnpipeline, cmds(), awaitRconnPipe, err("io: connection closed"), err("io: redis-pipeline actor reply timeout"));
  }

  /**
   * Close the underlying Redis TCP connection, stop its connection actor, and consume its DOWN so
   * subsequent operations observe the closed actor immediately with zero stale mail.
   */
  /** @caps (!io !actors) */
  export function redisClose(conn: RedisConn): boolean {
    const actor = redisconnActor(conn);
    if ((!al_truthy(__acr_rt_pid_alive(actor)))) {
      return null;
    } else {
      drainConnReplies();
      const ref_2 = freshRef();
      const wait = replyWaitMs(conn);
      monitor(actor);
      send(actor, RConnClose(self(), ref_2));
      const __xar_msg = recvTimeout(wait); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RConnCloseReply")) {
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
  export interface PoolCfg {
    readonly host: string;
    readonly port: bigint;
    readonly timeoutMs: bigint;
    readonly size: bigint;
  }

  /** Queued pool checkout request: the caller pid and its per-request correlation ref. */
  export interface PoolWaiter {
    readonly reply: Pid<RedisPoolReply>;
    readonly ref: bigint;
  }

  /** Active lease: the monitored caller holding conn under checkout ref. */
  export interface PoolLease {
    readonly holder: Pid<RedisPoolReply>;
    readonly ref: bigint;
    readonly conn: RedisConn;
  }

  /**
   * Pool manager state. open counts idle + leased + pending connects and never exceeds the pool size;
   * waiters are newest-first; mons lists callers already monitored for crash cleanup.
   */
  export interface PoolSt {
    readonly idle: readonly RedisConn[];
    readonly waiters: readonly PoolWaiter[];
    readonly leases: readonly PoolLease[];
    readonly open: bigint;
    readonly pending: bigint;
    readonly mons: readonly Pid<RedisPoolReply>[];
    readonly stopping: boolean;
  }

  /** Ask a connection actor to close its socket and exit without waiting (never blocks the pool loop). */
  // local
  /** @caps !actors */
  function shutdownConn(c: RedisConn): boolean {
    send(redisconnActor(c), RConnShutdown());
    return true;
  }

  /** Shut down every RedisConn in a list without waiting. */
  // local
  /** @caps !actors */
  function shutdownConnList(xs: readonly RedisConn[]): boolean {
    if ((xs === null)) {
      return true;
    } else {
      shutdownConn(head(xs));
      return shutdownConnList(tail(xs));
    }
  }

  /** Open count Redis connections upfront for a pool, shutting down partial connections on failure. */
  // local
  /** @caps (!io !actors) */
  function openPoolConns(host: string, port: bigint, timeoutMs: bigint, rem: bigint, acc: readonly RedisConn[]): Result<readonly RedisConn[], string> {
    if ((rem <= 0n)) {
      return ok(reverse(acc));
    } else {
      const __xar_m = redisConnect(host, port, timeoutMs);
      if (false) {
        return openPoolConns(host, port, timeoutMs, al_wrap((rem - 1n)), cons(c, acc));
      }
      if (false) {
        shutdownConnList(acc);
        return err(e);
      }
      return null;
    }
  }

  /** Return t iff connections a and b share the same connection actor. */
  // local
  function sameConnP(a: RedisConn, b: RedisConn): boolean {
    return al_equal(redisconnActor(a), redisconnActor(b));
  }

  /** Return t iff pid p appears in xs. */
  // local
  function pidMemberP(xs: readonly Pid<RedisPoolReply>[], p: Pid<RedisPoolReply>): boolean {
    if ((xs === null)) {
      return null;
    } else if (al_equal(head(xs), p)) {
      return true;
    } else {
      return pidMemberP(tail(xs), p);
    }
  }

  /** Remove every occurrence of pid p from xs. */
  // local
  function pidRemove(xs: readonly Pid<RedisPoolReply>[], p: Pid<RedisPoolReply>, acc: readonly Pid<RedisPoolReply>[]): readonly Pid<RedisPoolReply>[] {
    if ((xs === null)) {
      return reverse(acc);
    } else if (al_equal(head(xs), p)) {
      return pidRemove(tail(xs), p, acc);
    } else {
      return pidRemove(tail(xs), p, cons(head(xs), acc));
    }
  }

  /** Find the lease holding conn, or nil when conn is not currently leased (stale or duplicate return). */
  // local
  function findLeaseConn(ls: readonly PoolLease[], conn: RedisConn): PoolLease | null {
    if ((ls === null)) {
      return null;
    } else if (al_truthy(sameConnP(poolleaseConn(head(ls)), conn))) {
      return head(ls);
    } else {
      return findLeaseConn(tail(ls), conn);
    }
  }

  /** Remove the lease holding conn. */
  // local
  function removeLeaseConn(ls: readonly PoolLease[], conn: RedisConn, acc: readonly PoolLease[]): readonly PoolLease[] {
    if ((ls === null)) {
      return reverse(acc);
    } else if (al_truthy(sameConnP(poolleaseConn(head(ls)), conn))) {
      return removeLeaseConn(tail(ls), conn, acc);
    } else {
      return removeLeaseConn(tail(ls), conn, cons(head(ls), acc));
    }
  }

  /** Find the lease granted to holder under checkout ref, or nil. */
  // local
  function findLeaseRef(ls: readonly PoolLease[], holder: Pid<RedisPoolReply>, ref: bigint): PoolLease | null {
    if ((ls === null)) {
      return null;
    } else if (((poolleaseRef(head(ls)) === ref) && al_equal(poolleaseHolder(head(ls)), holder))) {
      return head(ls);
    } else {
      return findLeaseRef(tail(ls), holder, ref);
    }
  }

  /** Return t iff a waiter (reply, ref) is queued. */
  // local
  function waiterMemberP(ws: readonly PoolWaiter[], reply: Pid<RedisPoolReply>, ref: bigint): boolean {
    if ((ws === null)) {
      return null;
    } else if (((poolwaiterRef(head(ws)) === ref) && al_equal(poolwaiterReply(head(ws)), reply))) {
      return true;
    } else {
      return waiterMemberP(tail(ws), reply, ref);
    }
  }

  /** Remove the queued waiter (reply, ref), preserving queue order. */
  // local
  function waiterRemove(ws: readonly PoolWaiter[], reply: Pid<RedisPoolReply>, ref: bigint, acc: readonly PoolWaiter[]): readonly PoolWaiter[] {
    if ((ws === null)) {
      return reverse(acc);
    } else if (((poolwaiterRef(head(ws)) === ref) && al_equal(poolwaiterReply(head(ws)), reply))) {
      return waiterRemove(tail(ws), reply, ref, acc);
    } else {
      return waiterRemove(tail(ws), reply, ref, cons(head(ws), acc));
    }
  }

  /** Remove every queued waiter belonging to caller p (used when p exits). */
  // local
  function waitersWithout(ws: readonly PoolWaiter[], p: Pid<RedisPoolReply>, acc: readonly PoolWaiter[]): readonly PoolWaiter[] {
    if ((ws === null)) {
      return reverse(acc);
    } else if (al_equal(poolwaiterReply(head(ws)), p)) {
      return waitersWithout(tail(ws), p, acc);
    } else {
      return waitersWithout(tail(ws), p, cons(head(ws), acc));
    }
  }

  /** Split leases into those held by p (shut down, returning the count) and the rest. */
  // local
  /** @caps !actors */
  function reapHolder(ls: readonly PoolLease[], p: Pid<RedisPoolReply>, keep: readonly PoolLease[], n: bigint): [readonly PoolLease[], bigint] {
    if ((ls === null)) {
      return cons(reverse(keep), n);
    } else if (al_equal(poolleaseHolder(head(ls)), p)) {
      shutdownConn(poolleaseConn(head(ls)));
      return reapHolder(tail(ls), p, keep, al_wrap((n + 1n)));
    } else {
      return reapHolder(tail(ls), p, cons(head(ls), keep), n);
    }
  }

  /** Notify all queued checkout waiters (oldest first) of failure why. */
  // local
  /** @caps !actors */
  function failWaiters(ws: readonly PoolWaiter[], why: string): boolean {
    if ((ws === null)) {
      return true;
    } else {
      const w = head(ws);
      send(poolwaiterReply(w), RPoolConnReply(poolwaiterRef(w), err(why)));
      return failWaiters(tail(ws), why);
    }
  }

  /** Lease conn to waiter w and record the lease. */
  // local
  /** @caps !actors */
  function poolGrant(st: PoolSt, w: PoolWaiter, conn: RedisConn): PoolSt {
    send(poolwaiterReply(w), RPoolConnReply(poolwaiterRef(w), ok(conn)));
    return poolstWithLeases(
      st,
      cons(makePoollease(poolwaiterReply(w), poolwaiterRef(w), conn), poolstLeases(st))
    );
  }

  /**
   * Return a healthy unleased conn to service: shut it down while stopping, hand it to the oldest
   * waiter, or park it idle.
   */
  // local
  /** @caps !actors */
  function poolRelease(st: PoolSt, conn: RedisConn): PoolSt {
    if (al_truthy(poolstStopping(st))) {
      shutdownConn(conn);
      return poolstWithOpen(st, al_wrap((poolstOpen(st) - 1n)));
    } else if ((!(poolstWaiters(st) === null))) {
      const rev = reverse(poolstWaiters(st));
      return poolGrant(poolstWithWaiters(st, reverse(tail(rev))), head(rev), conn);
    } else {
      return poolstWithIdle(st, cons(conn, poolstIdle(st)));
    }
  }

  /**
   * Start background connects (off the pool loop) while waiters outnumber in-flight connects and
   * open capacity remains, so a transient failure never permanently shrinks the pool.
   */
  // local
  /** @caps (!io !actors) */
  function poolEnsureConnects(cfg: PoolCfg, st: PoolSt, pself: Pid<RedisPoolMsg>): PoolSt {
    if (((!al_truthy(poolstStopping(st))) &&
      (poolstPending(st) < al_len(poolstWaiters(st))) &&
      (poolstOpen(st) < poolcfgSize(cfg)))) {
      const host = poolcfgHost(cfg);
      const port = poolcfgPort(cfg);
      const tmo = poolcfgTimeoutMs(cfg);
      spawn(
        (() => {
          return send(pself, RPoolConnected(redisConnect(host, port, tmo)));
        }),
        null
      );
      return poolEnsureConnects(cfg, poolstWithOpen(
        poolstWithPending(st, al_wrap((poolstPending(st) + 1n))),
        al_wrap((poolstOpen(st) + 1n))
      ), pself);
    } else {
      return st;
    }
  }

  /** Monitor caller p once so its leases and queued waiters are reclaimed if it exits. */
  // local
  /** @caps !actors */
  function poolMonitor(st: PoolSt, p: Pid<RedisPoolReply>): PoolSt {
    if (al_truthy(pidMemberP(poolstMons(st), p))) {
      return st;
    } else {
      monitor(p);
      return poolstWithMons(st, cons(p, poolstMons(st)));
    }
  }

  /** Snapshot pool accounting for redis-pool-stats. */
  // local
  function poolStatsOf(st: PoolSt): RedisPoolStats {
    return makeRedispoolstats(
      al_len(poolstIdle(st)),
      al_len(poolstLeases(st)),
      poolstOpen(st),
      al_len(poolstWaiters(st)),
      poolstPending(st),
      poolstStopping(st)
    );
  }

  /** Handle a checkout: refuse while stopping, lease an idle conn, or queue and connect lazily. */
  // local
  /** @caps (!io !actors) */
  function poolOnCheckout(cfg: PoolCfg, st: PoolSt, pself: Pid<RedisPoolMsg>, reply: Pid<RedisPoolReply>, ref: bigint): PoolSt {
    if (al_truthy(poolstStopping(st))) {
      send(reply, RPoolConnReply(ref, err("pool: stopped")));
      return st;
    } else {
      const st1 = poolMonitor(st, reply);
      const w = makePoolwaiter(reply, ref);
      if ((!(poolstIdle(st1) === null))) {
        return poolGrant(poolstWithIdle(st1, tail(poolstIdle(st1))), w, head(poolstIdle(st1)));
      } else {
        return poolEnsureConnects(cfg, poolstWithWaiters(st1, cons(w, poolstWaiters(st1))), pself);
      }
    }
  }

  /** Handle a background connect result; on failure with nothing left to serve waiters, fail them. */
  // local
  /** @caps (!io !actors) */
  function poolOnConnected(cfg: PoolCfg, st: PoolSt, pself: Pid<RedisPoolMsg>, res: Result<RedisConn, string>): PoolSt {
    const st1 = poolstWithPending(st, al_wrap((poolstPending(st) - 1n)));
    const __xar_m = res;
    if (false) {
      return poolEnsureConnects(cfg, poolRelease(st1, c), pself);
    }
    if (false) {
      const st2 = poolstWithOpen(st1, al_wrap((poolstOpen(st1) - 1n)));
      if (((poolstLeases(st2) === null) && (poolstPending(st2) === 0n))) {
        failWaiters(reverse(poolstWaiters(st2)), ("pool: reconnect failed: " + e));
        return poolstWithWaiters(st2, null);
      } else {
        return st2;
      }
    }
    return null;
  }

  /** Handle a caller exit notice: drop its waiters, shut down its leased conns, and refill capacity. */
  // local
  /** @caps (!io !actors) */
  function poolOnDown(cfg: PoolCfg, st: PoolSt, pself: Pid<RedisPoolMsg>, p: Pid<RedisPoolReply>): PoolSt {
    const reaped = reapHolder(poolstLeases(st), p, null, 0n);
    const st1 = makePoolst(
      poolstIdle(st),
      waitersWithout(poolstWaiters(st), p, null),
      reaped[0],
      al_wrap((poolstOpen(st) - reaped[1])),
      poolstPending(st),
      pidRemove(poolstMons(st), p, null),
      poolstStopping(st)
    );
    return poolEnsureConnects(cfg, st1, pself);
  }

  /** Handle a checkout cancel: dequeue the waiter, or reclaim a lease granted just before the cancel. */
  // local
  /** @caps !actors */
  function poolOnCancel(st: PoolSt, reply: Pid<RedisPoolReply>, ref: bigint): PoolSt {
    const st1 = (
      al_truthy(waiterMemberP(poolstWaiters(st), reply, ref))
        ? poolstWithWaiters(st, waiterRemove(poolstWaiters(st), reply, ref, null))
        : (() => {
          const l = findLeaseRef(poolstLeases(st), reply, ref);
          if ((l === null)) {
            return st;
          } else {
            return poolRelease(poolstWithLeases(st, removeLeaseConn(poolstLeases(st), poolleaseConn(l), null)), poolleaseConn(l));
          }
        })()
    );
    send(reply, RPoolCancelAck(ref));
    return st1;
  }

  /** Dispatch one pool manager message and return the next state. */
  // local
  /** @caps (!io !actors) */
  function poolStep(cfg: PoolCfg, st: PoolSt, pself: Pid<RedisPoolMsg>): PoolSt {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RPoolCheckout")) {
      const reply = __xar_msg.reply;
      const ref_2 = __xar_msg.ref;
      return poolOnCheckout(cfg, st, pself, reply, ref_2);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RPoolCheckin")) {
      const conn = __xar_msg.conn;
      if ((findLeaseConn(poolstLeases(st), conn) === null)) {
        return st;
      } else {
        return poolRelease(poolstWithLeases(st, removeLeaseConn(poolstLeases(st), conn, null)), conn);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RPoolDrop")) {
      const conn = __xar_msg.conn;
      if ((findLeaseConn(poolstLeases(st), conn) === null)) {
        return st;
      } else {
        shutdownConn(conn);
        return poolEnsureConnects(cfg, poolstWithOpen(
          poolstWithLeases(st, removeLeaseConn(poolstLeases(st), conn, null)),
          al_wrap((poolstOpen(st) - 1n))
        ), pself);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RPoolCancel")) {
      const reply = __xar_msg.reply;
      const ref_2 = __xar_msg.ref;
      return poolOnCancel(st, reply, ref_2);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RPoolConnected")) {
      const res = __xar_msg.res;
      return poolOnConnected(cfg, st, pself, res);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RPoolStats")) {
      const reply = __xar_msg.reply;
      const ref_2 = __xar_msg.ref;
      send(reply, RPoolStatsReply(ref_2, poolStatsOf(st)));
      return st;
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RPoolStop")) {
      const reply = __xar_msg.reply;
      const ref_2 = __xar_msg.ref;
      shutdownConnList(poolstIdle(st));
      failWaiters(reverse(poolstWaiters(st)), "pool: stopped");
      send(reply, RPoolStopReply(ref_2, true));
      return makePoolst(
        null,
        null,
        poolstLeases(st),
        al_wrap((poolstOpen(st) - al_len(poolstIdle(st)))),
        poolstPending(st),
        poolstMons(st),
        true
      );
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      return poolOnDown(cfg, st, pself, p);
    }
    return st;
  }

  /**
   * Tail-recursive Wave-T9A pool manager actor. It never blocks on network I/O: connects run in
   * background actors and closes are fire-and-forget. After RPoolStop it keeps running until every
   * leased conn is returned (and shut down) or its holder exits, then stops.
   */
  // local
  /** @caps (!io !actors) */
  function redisPoolLoop(cfg: PoolCfg, st: PoolSt): string {
    const st2 = poolStep(cfg, st, self());
    if ((al_truthy(poolstStopping(st2)) && (poolstOpen(st2) <= 0n))) {
      return sym("stopped");
    } else {
      return redisPoolLoop(cfg, st2);
    }
  }

  /** Start an ACR Redis connection pool with pool-size pre-connected sockets. */
  /** @caps (!io !actors) */
  export function redisPoolStart(host: string, port: bigint, poolSize: bigint, timeoutMs: bigint): Result<RedisPool, string> {
    if (((poolSize < 1n) || (poolSize > 256n))) {
      return err("pool: pool-size must be in 1..256");
    } else {
      const __xar_m = openPoolConns(host, port, timeoutMs, poolSize, null);
      if (false) {
        return err(e);
      }
      if (false) {
        const cfg = makePoolcfg(host, port, timeoutMs, poolSize);
        const st = makePoolst(conns, null, null, poolSize, 0n, null, null);
        const actor = spawn(
          (() => {
            return redisPoolLoop(cfg, st);
          }),
          null
        );
        return ok(makeRedispool(actor));
      }
      return null;
    }
  }

  /**
   * Discard stale pool replies left by this caller's earlier timed-out requests. Any stale lease was
   * already reclaimed by the pool when it processed the matching RPoolCancel.
   */
  // local
  /** @caps !actors */
  function drainPoolReplies(): boolean {
    const got = (() => {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RPoolConnReply")) {
          return true;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RPoolCancelAck")) {
          return true;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RPoolStatsReply")) {
          return true;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RPoolStopReply")) {
          return true;
        }
        return null;
      }
    })();
    if (al_truthy(got)) {
      return drainPoolReplies();
    } else {
      return true;
    }
  }

  /** Await RPoolConnReply matching ref from pactor up to rem ms, returning nil on timeout or dead pool. */
  // local
  /** @caps !actors @ensures al_truthy(result(redisconn, str)) */
  function awaitRpoolConn(pactor: Pid<RedisPoolMsg>, ref: bigint, slice: bigint, rem: bigint): P {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RPoolConnReply")) {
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
    } else if (al_truthy(__acr_rt_pid_alive(pactor))) {
      return awaitRpoolConn(pactor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RPoolConnReply")) {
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
  /** @caps !actors */
  function awaitRpoolCancel(pactor: Pid<RedisPoolMsg>, ref: bigint, slice: bigint, rem: bigint): boolean {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RPoolCancelAck")) {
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
    } else if (al_truthy(__acr_rt_pid_alive(pactor))) {
      return awaitRpoolCancel(pactor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RPoolCancelAck")) {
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
  /** @caps (!io !actors) */
  export function redisPoolCheckout(pool: RedisPool, timeoutMs: bigint): Result<RedisConn, string> {
    const pactor = redispoolActor(pool);
    if ((timeoutMs < 0n)) {
      return err("pool: checkout timeout-ms must be >= 0");
    } else if ((!al_truthy(__acr_rt_pid_alive(pactor)))) {
      return err("pool: stopped");
    } else {
      drainPoolReplies();
      const ref_2 = freshRef();
      const me = self();
      send(pactor, RPoolCheckout(me, ref_2));
      const __xar_t18_tmp475 = awaitRpoolConn(pactor, ref_2, 25n, timeoutMs);
      if ((__xar_t18_tmp475 === null)) {
        if (al_truthy(__acr_rt_pid_alive(pactor))) {
          send(pactor, RPoolCancel(me, ref_2));
          awaitRpoolCancel(pactor, ref_2, 25n, 5000n);
        }
        drainPoolReplies();
        if (al_truthy(__acr_rt_pid_alive(pactor))) {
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
  /** @caps !actors */
  export function redisPoolCheckin(pool: RedisPool, conn: RedisConn): boolean {
    send(redispoolActor(pool), RPoolCheckin(conn));
    return true;
  }

  /** Return a broken checked-out connection; the pool shuts it down and reconnects lazily on demand. */
  /** @caps !actors */
  export function redisPoolDrop(pool: RedisPool, conn: RedisConn): boolean {
    send(redispoolActor(pool), RPoolDrop(conn));
    return true;
  }

  /**
   * Execute a Redis command on a connection checked out within checkout-ms, returning it to the pool
   * (or dropping it on an I/O or protocol error).
   */
  /** @caps (!io !actors) */
  export function redisPoolCmdOpts(pool: RedisPool, args: readonly string[], checkoutMs: bigint): Result<RespVal, string> {
    const __xar_m = redisPoolCheckout(pool, checkoutMs);
    if (false) {
      return err(e);
    }
    if (false) {
      const res = redisCmd(conn, args);
      const __xar_m_2 = res;
      if (false) {
        redisPoolCheckin(pool, conn);
        return ok(v);
      }
      if (false) {
        redisPoolDrop(pool, conn);
        return err(e);
      }
      return null;
    }
    return null;
  }

  /** Execute a Redis command on a pooled connection with the default REDIS-POOL-CHECKOUT-MS checkout wait. */
  /** @caps (!io !actors) */
  export function redisPoolCmd(pool: RedisPool, args: readonly string[]): Result<RespVal, string> {
    return redisPoolCmdOpts(pool, args, 30000n);
  }

  /** Await RPoolStatsReply matching ref from pactor up to rem ms, fast-failing if pactor exits. */
  // local
  /** @caps !actors */
  function awaitRpoolStats(pactor: Pid<RedisPoolMsg>, ref: bigint, slice: bigint, rem: bigint): RedisPoolStats | null {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RPoolStatsReply")) {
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
    } else if (al_truthy(__acr_rt_pid_alive(pactor))) {
      return awaitRpoolStats(pactor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RPoolStatsReply")) {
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
  /** @caps !actors */
  function awaitRpoolStop(pactor: Pid<RedisPoolMsg>, ref: bigint, slice: bigint, rem: bigint): boolean {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return cons(null, null);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RPoolStopReply")) {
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
    } else if (al_truthy(__acr_rt_pid_alive(pactor))) {
      return awaitRpoolStop(pactor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RPoolStopReply")) {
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
  export function poolRpc(pool: unknown, reqCtor: unknown, awaitFn: unknown, timeoutMs: unknown): unknown {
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
  /** @caps (!io !actors) */
  export function redisPoolStats(pool: RedisPool): RedisPoolStats | null {
    return poolRpc(pool, rpoolstats, awaitRpoolStats, 5000n);
  }

  /**
   * Stop a Redis connection pool: reject new checkouts, fail queued waiters, shut down idle conns now,
   * and shut down leased conns as they are returned or their holders exit.
   */
  /** @caps (!io !actors) */
  export function redisPoolStop(pool: RedisPool): boolean {
    return poolRpc(pool, rpoolstop, awaitRpoolStop, 10000n);
  }

}

