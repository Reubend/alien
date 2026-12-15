// [Alien pure view (ts) | 111 fns, 7 structs | 90 effectful]
// effects: spawn=6
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
type AlRecord<T> = ReadonlyMap<symbol, T[keyof T]>;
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

import * as sup from "./acr_supervisor";

import * as tls from "./acr_tls";

import * as acr_http_parse from "./acr_http_parse";

import * as hc from "./acr_http_client";

export namespace acr_http {
  // export: httpreq, httpsendfilereq, httpresp, httpstreamhandle, httpstreamdone, httphandlerout, httpserverhandle, httpstartopts, httpclientresp, tlsgatecmd, acr-http-start, acr-http-listen, acr-http-serve, acr-http-serve-multi, acr-http-stop, acr-http-port, acr-http-response, acr-http-json, acr-http-text, acr-http-stream-start, acr-http-stream-chunk, acr-http-stream-end, acr-http-send-file, acr-http-router, acr-http-router-typed, acr-http-route, acr-http-route-prefix, route, acr-http-request, acr-http-get, acr-http-post, acr-http-pool-start, acr-http-pool-request, acr-http-pool-stats, acr-http-pool-stop, httppoolcmd, httpssession, acr-https-serve, acr-https-serve-opts, acr-https-serve-routes, acr-https-serve-routes-opts, acr-https-fetch-pinned, acr-https-connect-pinned, acr-https-session-request, acr-https-session-close

  /**
   * Commands to a connection's TLS stream gate, the only encrypter of streamed HTTPS records: Claim hands over the
   * request's TLSConnection and head for one epoch, Write sends a chunk (or the terminator) of stream sid, Close
   * ends the epoch. Claim and Close come only from the connection actor; each command gets one keyed reply.
   */
  export type TlsGateCmd = { tag: "TlsGateClaim"; replyTo: Pid<TlsGateAns>; epoch: bigint; nonce: bigint; conn: tls.Tlsconnection; wire: string; ka: boolean } | { tag: "TlsGateWrite"; replyTo: Pid<TlsGateAns>; sid: bigint; nonce: bigint; wire: string; finish: boolean } | { tag: "TlsGateClose"; replyTo: Pid<TlsGateAns>; epoch: bigint; nonce: bigint };
  export function TlsGateClaim(replyTo: Pid<TlsGateAns>, epoch: bigint, nonce: bigint, conn: tls.Tlsconnection, wire: string, ka: boolean): TlsGateCmd { return { tag: "TlsGateClaim", replyTo, epoch, nonce, conn, wire, ka }; }
  export function TlsGateWrite(replyTo: Pid<TlsGateAns>, sid: bigint, nonce: bigint, wire: string, finish: boolean): TlsGateCmd { return { tag: "TlsGateWrite", replyTo, sid, nonce, wire, finish }; }
  export function TlsGateClose(replyTo: Pid<TlsGateAns>, epoch: bigint, nonce: bigint): TlsGateCmd { return { tag: "TlsGateClose", replyTo, epoch, nonce }; }

  /**
   * Gate replies: 'ok or 'fail for Claim and Write; for Close 'free (no stream, the connection's own state is
   * current), 'done (finished: continue with conn) or 'abort (close without another record).
   */
  export type TlsGateAns = { tag: "TlsGateReply"; from: Pid<TlsGateCmd>; key: bigint; nonce: bigint; outcome: string; conn: tls.Tlsconnection | null; ka: boolean };
  export function TlsGateReply(from: Pid<TlsGateCmd>, key: bigint, nonce: bigint, outcome: string, conn: tls.Tlsconnection | null, ka: boolean): TlsGateAns { return { tag: "TlsGateReply", from, key, nonce, outcome, conn, ka }; }

  /** A waited gate reply #(outcome conn ka); outcome is also 'gone (the gate is dead) or 'timeout. */
  export type GateRes = [string, tls.Tlsconnection | null, boolean];

  /**
   * Mailbox protocol of a per-connection HTTP/HTTPS actor as the reaper sees it: the reaper only monitors and
   * kills it, so it never sends a module message through this handle. The marker names that empty protocol and
   * closes the reaper alias chain; no value of it is built or sent.
   */
  export type HttpConnMsg = { tag: "HttpConnUnmodelled" };
  export function HttpConnUnmodelled(): HttpConnMsg { return { tag: "HttpConnUnmodelled" }; }

  /**
   * Messages accepted by the HTTPS reaper: (list 'accept-fd client-fd), (list 'closed conn-pid), (list 'drained
   * acceptor), (list 'drain n reply-to) and (list 'stop reply-to). The accept loop hands over a raw accepted
   * socket; its TLS handshake runs inside the per-connection actor the reaper spawns.
   */
  export type HttpsReaperMsg = readonly (string | bigint | Pid<HttpConnMsg> | Pid<sup.Supnotice> | sup.Suppid)[];

  /**
   * Messages accepted by the plain-HTTP connection reaper: a bare accepted client fd, or one of the
   * list commands (list 'accept fd), (list 'closed conn-pid), (list 'drained acceptor), (list 'drain n reply-to)
   * and (list 'stop reply-to). Typed senders build those commands with cons so the wire list keeps one
   * closed-union element type.
   */
  export type HttpReaperMsg = bigint | readonly (string | bigint | Pid<HttpConnMsg> | Pid<sup.Supnotice> | sup.Suppid)[];

  /** The manager transfers idle sockets; callers perform all connect/write/read operations. */
  export type HttpPoolCmd = { tag: "HttpPoolCheckout"; replyTo: Pid<HttpPoolReply>; nonce: bigint; key: string; deadline: bigint } | { tag: "HttpPoolClaim"; replyTo: Pid<HttpPoolReply>; claimNonce: bigint } | { tag: "HttpPoolRelease"; replyTo: Pid<HttpPoolReply>; claimNonce: bigint } | { tag: "HttpPoolCheckin"; replyTo: Pid<HttpPoolReply>; nonce: bigint; key: string; fd: bigint | null; hit: boolean; miss: boolean } | { tag: "HttpPoolStats"; replyTo: Pid<HttpPoolReply>; nonce: bigint } | { tag: "HttpPoolStop"; replyTo: Pid<HttpPoolReply>; nonce: bigint };
  export function HttpPoolCheckout(replyTo: Pid<HttpPoolReply>, nonce: bigint, key: string, deadline: bigint): HttpPoolCmd { return { tag: "HttpPoolCheckout", replyTo, nonce, key, deadline }; }
  export function HttpPoolClaim(replyTo: Pid<HttpPoolReply>, claimNonce: bigint): HttpPoolCmd { return { tag: "HttpPoolClaim", replyTo, claimNonce }; }
  export function HttpPoolRelease(replyTo: Pid<HttpPoolReply>, claimNonce: bigint): HttpPoolCmd { return { tag: "HttpPoolRelease", replyTo, claimNonce }; }
  export function HttpPoolCheckin(replyTo: Pid<HttpPoolReply>, nonce: bigint, key: string, fd: bigint | null, hit: boolean, miss: boolean): HttpPoolCmd { return { tag: "HttpPoolCheckin", replyTo, nonce, key, fd, hit, miss }; }
  export function HttpPoolStats(replyTo: Pid<HttpPoolReply>, nonce: bigint): HttpPoolCmd { return { tag: "HttpPoolStats", replyTo, nonce }; }
  export function HttpPoolStop(replyTo: Pid<HttpPoolReply>, nonce: bigint): HttpPoolCmd { return { tag: "HttpPoolStop", replyTo, nonce }; }

  /** Re-export parsed client response record from acr_http_client. */
  export type HttpClientResp = hc.Httpclientresp;

  /** HTTP/1.1 request record passed to server handlers (HTTPS adds optional :tls-conn and gate bindings). */
  export type HttpReq = AlRecord<{ ":body": string; ":fd": bigint; ":headers": Httpheaders; ":keep-alive": boolean; ":method": string; ":path": string; ":query": string; ":tls-conn"?: tls.Tlsconnection | null; ":tls-epoch"?: bigint | null; ":tls-gate"?: Pid<TlsGateCmd> | null; ":tls-owner"?: Pid<TlsGateAns> | null; ":version": string; ":write-timeout-ms": bigint }>;

  /** Minimal request record accepted by acr-http-stream-start (satisfied by HttpReq, extended maps, and bare map). */
  export type HttpStreamReq = ReadonlyMap<unknown, unknown>;

  /** Minimal request record accepted by acr-http-send-file (satisfied by HttpReq and lightweight test maps). */
  export type HttpSendFileReq = ReadonlyMap<unknown, unknown>;

  /** Buffered HTTP/1.1 response record built by acr-http-response / acr-http-json / acr-http-text. */
  export type HttpResp = AlRecord<{ ":body": string; ":headers": Httprespheaders; ":status": bigint }>;

  /** Active chunked/SSE stream handle returned by acr-http-stream-start. */
  export type HttpStreamHandle = AlRecord<{ ":fd": bigint; ":keep-alive": boolean; ":no-body": boolean; ":ok": boolean; ":raw": boolean; ":timeout-ms": bigint; ":tls-fd"?: bigint | null; ":tls-gate"?: Pid<TlsGateCmd> | null; ":tls-sid"?: bigint | null; ":tls-starter"?: Pid<TlsGateAns> | null }>;

  /** Stream completion marker returned by acr-http-stream-end and zero-copy acr-http-send-file. */
  export type HttpStreamDone = AlRecord<{ ":keep-alive": boolean; ":ok": boolean; ":streamed": boolean }>;

  /** Handler return union: either a buffered HttpResp or an HttpStreamDone completion marker. */
  export type HttpHandlerOut = HttpResp | HttpStreamDone;

  /** Running HTTP/HTTPS server handle returned by acr-http-start and acr-https-serve*. */
  export type HttpServerHandle = AlRecord<{ ":acceptors"?: bigint | null; ":lfd": bigint; ":listeners"?: readonly bigint[] | null; ":port": bigint; ":reaper": Pid<HttpReaperMsg> | Pid<HttpsReaperMsg>; ":sup": Pid<sup.Supctl> }>;

  /** Optional server startup configuration record accepted by acr-http-start and acr-https-serve-opts. */
  export type HttpStartOpts = ReadonlyMap<unknown, unknown>;

  /** Replies are correlated with the pool PID so independent pools can share a caller mailbox. */
  export type HttpPoolReply = { tag: "HttpPoolSocket"; from: Pid<HttpPoolCmd>; nonce: bigint; claimNonce: bigint; fd: bigint | null } | { tag: "HttpPoolReturned"; from: Pid<HttpPoolCmd>; nonce: bigint } | { tag: "HttpPoolCounts"; from: Pid<HttpPoolCmd>; nonce: bigint; counts: ReadonlyMap<string, bigint> } | { tag: "HttpPoolStopped"; from: Pid<HttpPoolCmd>; nonce: bigint };
  export function HttpPoolSocket(from: Pid<HttpPoolCmd>, nonce: bigint, claimNonce: bigint, fd: bigint | null): HttpPoolReply { return { tag: "HttpPoolSocket", from, nonce, claimNonce, fd }; }
  export function HttpPoolReturned(from: Pid<HttpPoolCmd>, nonce: bigint): HttpPoolReply { return { tag: "HttpPoolReturned", from, nonce }; }
  export function HttpPoolCounts(from: Pid<HttpPoolCmd>, nonce: bigint, counts: ReadonlyMap<string, bigint>): HttpPoolReply { return { tag: "HttpPoolCounts", from, nonce, counts }; }
  export function HttpPoolStopped(from: Pid<HttpPoolCmd>, nonce: bigint): HttpPoolReply { return { tag: "HttpPoolStopped", from, nonce }; }

  /** Persistent keep-alive pinned HTTPS client session (thread latest returned value per request). */
  export interface HttpsSession {
    readonly conn: tls.Tlsconnection;
    readonly host: string;
    readonly port: bigint;
    readonly buf: string;
  }

  /**
   * Extract the underlying raw TCP file descriptor from an opaque TLSConnection without touching acr_tls.
   * The pattern lists every TLSConnection field (fd first, then keys, sequences, traffic secrets, KeyUpdate flag).
   */
  // local
  function tlsConnFd(conn: tls.Tlsconnection): bigint {
    const __xar_m = conn;
    if (false) {
      return fd;
    }
    return null;
  }

  /** Builds an HTTP response record with :status, :headers, and :body fields. */
  export function acrHttpResponse(status: bigint, headers: Httprespheaders | null, body: string): HttpResp {
    return new Map<any, any>([
      [sym(":status"), status],
      [sym(":headers"), ((headers === null) ? new Map() : headers)],
      [sym(":body"), (stringp(body) ? body : "")]
    ]);
  }

  /** Builds a JSON HTTP response with Content-Type: application/json; charset=utf-8. */
  export function acrHttpJson(status: bigint, body: string): HttpResp {
    return acrHttpResponse(status, new Map<any, any>([["content-type", "application/json; charset=utf-8"]]), body);
  }

  /** Builds a plain-text HTTP response with Content-Type: text/plain; charset=utf-8. */
  export function acrHttpText(status: bigint, body: string): HttpResp {
    return acrHttpResponse(status, new Map<any, any>([["content-type", "text/plain; charset=utf-8"]]), body);
  }

  /** Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_read) fd max-bytes timeout-ms). */
  // local
  /** @caps !io */
  function __acr_rt_tcp_read(fd: bigint, maxBytes: bigint, timeoutMs: bigint): string | null {
    const _t = sysTimeNs();
    if (((_t === 0n) || (fd < 0n) || (maxBytes < 0n) || (timeoutMs < -1n))) {
      return null;
    } else {
      return "";
    }
  }

  /** Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_write) fd data timeout-ms). */
  // local
  /** @caps !io */
  function __acr_rt_tcp_write(fd: bigint, data: string, timeoutMs: bigint): bigint | null {
    const _t = sysTimeNs();
    if (((_t === 0n) || (fd < 0n) || (!stringp(data)) || (timeoutMs < -1n))) {
      return null;
    } else {
      return 0n;
    }
  }

  /** Writes an already framed response, checking that no partial write is reported as success. */
  // local
  /** @caps !io */
  function writeHttpWire(fd: bigint, wire: string, timeoutMs: bigint): boolean {
    const __xar_t18_tmp697 = __acr_rt_tcp_write(fd, wire, timeoutMs);
    if ((__xar_t18_tmp697 === null)) {
      return null;
    } else {
      const nw = __xar_t18_tmp697;
      return al_bool((nw === al_len(wire)));
    }
  }

  /** Serializes and writes a complete non-chunked HTTP/1.1 response from pre-extracted fields. */
  // local
  /** @caps !io */
  function writeHttpResponseParts(fd: bigint, status: bigint, hdrs: Httprespheaders, body: string, keepAlive: boolean, timeoutMs: bigint, headP: boolean): boolean {
    return writeHttpWire(fd, formatHttpResponseParts(status, hdrs, body, keepAlive, headP), timeoutMs);
  }

  /** Serializes and writes a complete non-chunked HTTP/1.1 response to fd in a single write. */
  // local
  /** @caps !io */
  function writeHttpResponse(fd: bigint, resp: HttpResp, keepAlive: boolean, timeoutMs: bigint, headP: boolean): boolean {
    const __xar_t18_tmp697 = resp;
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":status")) ?? null) : null);
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":status")) : true)
        : null
    );
    const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
    const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":headers")) ?? null) : null);
    const __xar_t18_tmp703 = (
      al_truthy(__xar_t18_tmp701)
        ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":headers")) : true)
        : null
    );
    const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
    const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":body")) ?? null) : null);
    const __xar_t18_tmp706 = (
      al_truthy(__xar_t18_tmp704)
        ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":body")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp704) && al_truthy(__xar_t18_tmp706))) {
      const status = __xar_t18_tmp699;
      const hdrs = __xar_t18_tmp702;
      const body = __xar_t18_tmp705;
      return writeHttpResponseParts(fd, status, hdrs, body, keepAlive, timeoutMs, headP);
    } else {
      throw new Error("Match failure");
    }
  }

  /** Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3 from pre-extracted fields. */
  // local
  /** @caps !io */
  function tlsWriteHttpResponseParts(conn: tls.Tlsconnection, status: bigint, hdrs: Httprespheaders, body: string, keepAlive: boolean, headP: boolean): tls.Tlsconnection | null {
    const wire = formatHttpResponseParts(status, hdrs, body, keepAlive, headP);
    return tls.acrTlsWrite(conn, wire);
  }

  /** Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3, returning updated TLSConnection or nil. */
  // local
  /** @caps !io */
  function tlsWriteHttpResponse(conn: tls.Tlsconnection, resp: HttpResp, keepAlive: boolean, headP: boolean): tls.Tlsconnection | null {
    const __xar_t18_tmp697 = resp;
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":status")) ?? null) : null);
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":status")) : true)
        : null
    );
    const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
    const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":headers")) ?? null) : null);
    const __xar_t18_tmp703 = (
      al_truthy(__xar_t18_tmp701)
        ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":headers")) : true)
        : null
    );
    const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
    const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":body")) ?? null) : null);
    const __xar_t18_tmp706 = (
      al_truthy(__xar_t18_tmp704)
        ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":body")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp704) && al_truthy(__xar_t18_tmp706))) {
      const status = __xar_t18_tmp699;
      const hdrs = __xar_t18_tmp702;
      const body = __xar_t18_tmp705;
      return tlsWriteHttpResponseParts(conn, status, hdrs, body, keepAlive, headP);
    } else {
      throw new Error("Match failure");
    }
  }

  /**
   * Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p): whether a
   * local pid names a live actor, with no monitor, spawn or allocation. Calls (self) so stock -O2 leaf inlining
   * never eliminates the direct call site.
   */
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

  /**
   * Connection-scoped TLS stream gate. Holding the stream's TLSConnection here, not as a marker in the handler's
   * mailbox, means no drain (recv, recv-timeout, wildcard recv-match) or ALIEN_ACR_MAX_MBOX can hide a hand-off:
   * one Claim per epoch, and Close tells the connection actor whether its own state is still current.
   * st: 'idle, 'open (streaming), 'done (conn kept for Close) or 'dead; used: some stream was ever granted.
   */
  // local
  /** @caps (!io !actors) */
  function tlsGateLoop(owner: Pid<TlsGateAns>, epoch: bigint, st: string, conn: tls.Tlsconnection | null, ka: boolean, used: boolean): string {
    const me: Pid<TlsGateCmd> = self();
    if ((!al_truthy(__acr_rt_pid_alive(owner)))) {
      return tlsGateOwnerDown(me, used);
    } else {
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "TlsGateClaim")) {
        const r = __xar_msg.replyTo;
        const e = __xar_msg.epoch;
        const n = __xar_msg.nonce;
        const c = __xar_msg.conn;
        const wire = __xar_msg.wire;
        const k = __xar_msg.ka;
        if ((al_eq(st, sym("idle")) && (e === epoch) && al_equal(r, owner))) {
          const c2 = tls.acrTlsWrite(c, wire);
          send(r, TlsGateReply(me, e, n, ((c2 === null) ? sym("fail") : sym("ok")), null, null));
          return tlsGateLoop(owner, epoch, ((c2 === null) ? sym("dead") : sym("open")), c2, k, true);
        } else {
          send(r, TlsGateReply(me, e, n, sym("fail"), null, null));
          return tlsGateLoop(owner, epoch, st, conn, ka, used);
        }
      }
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "TlsGateWrite")) {
        const r = __xar_msg.replyTo;
        const sid = __xar_msg.sid;
        const n = __xar_msg.nonce;
        const wire = __xar_msg.wire;
        const fin = __xar_msg.finish;
        if ((al_eq(st, sym("open")) && (sid === epoch) && (!(conn === null)))) {
          const c2 = ((al_len(wire) === 0n) ? conn : tls.acrTlsWrite(conn, wire));
          send(r, TlsGateReply(me, sid, n, ((c2 === null) ? sym("fail") : sym("ok")), null, null));
          return tlsGateLoop(owner, epoch, ((c2 === null) ? sym("dead") : (al_truthy(fin) ? sym("done") : sym("open"))), c2, ka, used);
        } else {
          send(r, TlsGateReply(me, sid, n, sym("fail"), null, null));
          return tlsGateLoop(owner, epoch, st, conn, ka, used);
        }
      }
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "TlsGateClose")) {
        const r = __xar_msg.replyTo;
        const e = __xar_msg.epoch;
        const n = __xar_msg.nonce;
        if ((!(al_equal(r, owner) && (e === epoch)))) {
          send(r, TlsGateReply(me, e, n, sym("abort"), null, null));
          return tlsGateLoop(owner, epoch, st, conn, ka, used);
        } else if (al_eq(st, sym("idle"))) {
          send(r, TlsGateReply(me, e, n, sym("free"), null, null));
          return tlsGateLoop(owner, al_wrap((epoch + 1n)), sym("idle"), null, null, used);
        } else if (al_eq(st, sym("done"))) {
          send(r, TlsGateReply(me, e, n, sym("done"), conn, ka));
          return tlsGateLoop(owner, al_wrap((epoch + 1n)), sym("idle"), null, null, used);
        } else {
          send(r, TlsGateReply(me, e, n, sym("abort"), null, null));
          return tlsGateLoop(owner, epoch, sym("dead"), null, null, used);
        }
      }
      if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
        const p = head(tail(__xar_msg));
        if (al_equal(p, owner)) {
          return tlsGateOwnerDown(me, used);
        }
      }
      return tlsGateLoop(owner, epoch, st, conn, ka, used);
    }
  }

  /**
   * The gate's connection actor exited: a gate that never streamed exits at once (no producer can hold one of
   * its handles); one that streamed lingers 500 ms first.
   */
  // local
  /** @caps (!io !actors) */
  function tlsGateOwnerDown(me: Pid<TlsGateCmd>, used: boolean): string {
    if (al_truthy(used)) {
      return tlsGateLinger(me, al_wrap((sysTimeNs() + 500000000n)));
    } else {
      return sym("owner-down");
    }
  }

  /**
   * Linger until deadline-ns, failing every command (queued ones first) so a late producer returns at once; the
   * deadline is checked before each receive, so continuous producer traffic cannot extend it. Later callers find
   * the gate dead through the runtime's liveness check.
   */
  // local
  /** @caps (!io !actors) */
  function tlsGateLinger(me: Pid<TlsGateCmd>, deadlineNs: bigint): string {
    const leftMs = al_wrap(al_div(al_wrap((deadlineNs - sysTimeNs())), 1000000n));
    if ((leftMs <= 0n)) {
      return sym("owner-down");
    } else {
      const __xar_msg = recvTimeout(leftMs); // recv-match
      if (__xar_msg === null) {
        return sym("owner-down");
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "TlsGateWrite")) {
          const r = __xar_m.replyTo;
          const sid = __xar_m.sid;
          const n = __xar_m.nonce;
          const _w = __xar_m.wire;
          const _f = __xar_m.finish;
          send(r, TlsGateReply(me, sid, n, sym("fail"), null, null));
          return tlsGateLinger(me, deadlineNs);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "TlsGateClaim")) {
          const r = __xar_m.replyTo;
          const e = __xar_m.epoch;
          const n = __xar_m.nonce;
          const _c = __xar_m.conn;
          const _w = __xar_m.wire;
          const _k = __xar_m.ka;
          send(r, TlsGateReply(me, e, n, sym("fail"), null, null));
          return tlsGateLinger(me, deadlineNs);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "TlsGateClose")) {
          const r = __xar_m.replyTo;
          const e = __xar_m.epoch;
          const n = __xar_m.nonce;
          send(r, TlsGateReply(me, e, n, sym("abort"), null, null));
          return tlsGateLinger(me, deadlineNs);
        }
        return tlsGateLinger(me, deadlineNs);
      }
    }
  }

  /** Spawn the gate for connection actor owner; it exits with owner (after the grace period if it streamed). */
  // local
  /** @caps (!io !actors) */
  function tlsGateSpawn(owner: Pid<TlsGateAns>): Pid<TlsGateCmd> {
    return spawn(
      (() => {
        monitor(owner);
        return tlsGateLoop(owner, 1n, sym("idle"), null, null, null);
      }),
      null
    );
  }

  /** Build a GateRes; the typed signature carries the tuple type out of recv-match clauses. */
  // local
  function gateRes(outcome: string, conn: tls.Tlsconnection | null, ka: boolean): GateRes {
    return [outcome, conn, ka];
  }

  /**
   * Wait for the gate's reply to (key, nonce) without monitoring it: after each silent slice (doubling to 1 s) ask
   * the runtime whether the gate still lives. Returns the reply, 'gone (gate dead) or 'timeout at deadline-ns.
   */
  // local
  /** @caps (!io !actors) */
  function tlsGateAwait(gate: Pid<TlsGateCmd>, key: bigint, nonce: bigint, sliceMs: bigint, deadlineNs: bigint): GateRes {
    const leftMs = al_wrap(al_div(al_wrap((deadlineNs - sysTimeNs())), 1000000n));
    const last = al_bool((leftMs <= sliceMs));
    const waitMs = ((!al_truthy(last)) ? sliceMs : ((leftMs > 0n) ? leftMs : 0n));
    const res: GateRes = (() => {
      const __xar_msg = recvTimeout(waitMs); // recv-match
      if (__xar_msg === null) {
        return gateRes((al_truthy(last) ? sym("timeout") : sym("slow")), null, null);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "TlsGateReply")) {
          const from = __xar_m.from;
          const k = __xar_m.key;
          const n = __xar_m.nonce;
          const outcome = __xar_m.outcome;
          const conn = __xar_m.conn;
          const ka = __xar_m.ka;
          if ((al_equal(from, gate) && (k === key) && (n === nonce))) {
            return gateRes(outcome, conn, ka);
          }
        }
        return null;
      }
    })();
    if ((!(al_eq(al_at(res, 0n), sym("slow"))))) {
      return res;
    } else if (al_truthy(__acr_rt_pid_alive(gate))) {
      return tlsGateAwait(gate, key, nonce, ((sliceMs < 500n) ? al_wrap((sliceMs * 2n)) : 1000n), deadlineNs);
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return gateRes(sym("gone"), null, null);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "TlsGateReply")) {
          const from = __xar_m.from;
          const k = __xar_m.key;
          const n = __xar_m.nonce;
          const outcome = __xar_m.outcome;
          const conn = __xar_m.conn;
          const ka = __xar_m.ka;
          if ((al_equal(from, gate) && (k === key) && (n === nonce))) {
            return gateRes(outcome, conn, ka);
          }
        }
        return null;
      }
    }
  }

  /**
   * Send cmd, keyed by key and nonce, to gate and wait up to wait-ms (1 ms to one day) for its reply; a gate that
   * already exited answers 'gone at once. A timeout aborts the connection by closing raw-fd, which fails any
   * blocked gate write at once, then collects that late reply.
   */
  // local
  /** @caps (!io !actors) */
  function tlsGateRequest(gate: Pid<TlsGateCmd>, cmd: TlsGateCmd, key: bigint, nonce: bigint, waitMs: bigint, rawFd: bigint): GateRes {
    if ((!al_truthy(__acr_rt_pid_alive(gate)))) {
      return gateRes(sym("gone"), null, null);
    } else {
      const ms = ((waitMs > 86400000n) ? 86400000n : ((waitMs < 1n) ? 1n : waitMs));
      const _s = send(gate, cmd);
      const res = tlsGateAwait(gate, key, nonce, 1n, al_wrap((sysTimeNs() + al_wrap((ms * 1000000n)))));
      if (al_eq(al_at(res, 0n), sym("timeout"))) {
        net.acrTcpClose(rawFd);
        tlsGateAwait(gate, key, nonce, 1n, al_wrap((sysTimeNs() + 1000000000n)));
        return res;
      } else {
        return res;
      }
    }
  }

  /**
   * Write one chunk (finish nil) or the terminator (finish t) of HTTPS stream st through its gate, from the
   * connection actor or any other actor, returning whether the gate encrypted and sent it.
   */
  // local
  /** @caps (!io !actors) */
  function tlsGateCall(st: HttpStreamHandle, wire: string, finish: boolean): boolean {
    const __xar_t18_tmp697 = st;
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":tls-gate")) ?? null) : null);
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":tls-gate")) : true)
        : null
    );
    const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
    const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":tls-sid")) ?? null) : null);
    const __xar_t18_tmp703 = (
      al_truthy(__xar_t18_tmp701)
        ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":tls-sid")) : true)
        : null
    );
    const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
    const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":tls-fd")) ?? null) : null);
    const __xar_t18_tmp706 = (
      al_truthy(__xar_t18_tmp704)
        ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":tls-fd")) : true)
        : null
    );
    const __xar_t18_tmp707 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp706 : null);
    const __xar_t18_tmp708 = (al_truthy(__xar_t18_tmp707) ? ((__xar_t18_tmp697).get(sym(":timeout-ms")) ?? null) : null);
    const __xar_t18_tmp709 = (
      al_truthy(__xar_t18_tmp707)
        ? ((__xar_t18_tmp708 === null) ? (__xar_t18_tmp697).has(sym(":timeout-ms")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp707) && al_truthy(__xar_t18_tmp709))) {
      const gate = __xar_t18_tmp699;
      const sid = __xar_t18_tmp702;
      const rawFd = __xar_t18_tmp705;
      const tmo = __xar_t18_tmp708;
      const me: Pid<TlsGateAns> = self();
      const nonce = sysTimeNs();
      const res = tlsGateRequest(gate, TlsGateWrite(me, sid, nonce, wire, finish), sid, nonce, ((tmo > 0n) ? tmo : 15000n), rawFd);
      return al_eq(al_at(res, 0n), sym("ok"));
    } else {
      return null;
    }
  }

  /**
   * Start a chunked/SSE response, or a header-only response when the method or status forbids a body.
   * Handler framing fields are replaced; an informational status never keeps the connection alive. Over HTTPS
   * only the connection actor may start, with the unmodified current request record (anything else is refused
   * without writing); its TLS gate grants one stream per request, whose handle any actor may write and end.
   * RFC 9112 Section 6.1: an HTTP/1.0 request never gets Transfer-Encoding, so its body streams raw and the
   * connection closes to delimit it (:raw), while HTTP/1.1 keeps chunked framing.
   */
  /** @caps (!io !actors) */
  export function acrHttpStreamStart<K, U>(rq: HttpStreamReq, status0: bigint, headers: ReadonlyMap<K, U> | null): HttpStreamHandle {
    const __xar_t18_tmp697 = rq;
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":fd")) ?? null) : null);
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":fd")) : true)
        : null
    );
    const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
    const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":method")) ?? null) : null);
    const __xar_t18_tmp703 = (
      al_truthy(__xar_t18_tmp701)
        ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":method")) : true)
        : null
    );
    const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
    const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":version")) ?? null) : null);
    const __xar_t18_tmp706 = (
      al_truthy(__xar_t18_tmp704)
        ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":version")) : true)
        : null
    );
    const __xar_t18_tmp707 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp706 : null);
    const __xar_t18_tmp708 = (al_truthy(__xar_t18_tmp707) ? ((__xar_t18_tmp697).get(sym(":keep-alive")) ?? null) : null);
    const __xar_t18_tmp709 = (
      al_truthy(__xar_t18_tmp707)
        ? ((__xar_t18_tmp708 === null) ? (__xar_t18_tmp697).has(sym(":keep-alive")) : true)
        : null
    );
    const __xar_t18_tmp710 = (al_truthy(__xar_t18_tmp707) ? __xar_t18_tmp709 : null);
    const __xar_t18_tmp711 = (
      al_truthy(__xar_t18_tmp710)
        ? ((__xar_t18_tmp697).get(sym(":write-timeout-ms")) ?? null)
        : null
    );
    const __xar_t18_tmp712 = (
      al_truthy(__xar_t18_tmp710)
        ? ((__xar_t18_tmp711 === null) ? (__xar_t18_tmp697).has(sym(":write-timeout-ms")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp710) && al_truthy(__xar_t18_tmp712))) {
      const fd = __xar_t18_tmp699;
      const method = __xar_t18_tmp702;
      const version = __xar_t18_tmp705;
      const reqKa = __xar_t18_tmp708;
      const tmo = __xar_t18_tmp711;
      const status = validHttpStatus(status0);
      const noBody = al_or(statusNoBodyP(status), () => al_equal(method, "HEAD"));
      const raw = (al_bool((!al_truthy(noBody))) && al_equal(version, "HTTP/1.0"));
      const ka = (al_truthy(statusInterimP(status)) ? null : reqKa);
      const hdrs = ((headers === null) ? new Map() : headers);
      const kaEff = (
        al_truthy(ka)
          ? (al_bool((!al_truthy(raw))) && al_bool((!al_truthy(headersClosesConnP(hdrs)))))
          : null
      );
      const wire = streamHeadWire(status, hdrs, noBody, raw, kaEff);
      const __xar_t18_tmp697_2 = rq;
      const __xar_t18_tmp698_2 = (__xar_t18_tmp697_2 instanceof Map);
      const __xar_t18_tmp699_2 = (al_truthy(__xar_t18_tmp698_2) ? ((__xar_t18_tmp697_2).get(sym(":tls-conn")) ?? null) : null);
      const __xar_t18_tmp700_2 = (
        al_truthy(__xar_t18_tmp698_2)
          ? ((__xar_t18_tmp699_2 === null) ? (__xar_t18_tmp697_2).has(sym(":tls-conn")) : true)
          : null
      );
      const __xar_t18_tmp701_2 = (al_truthy(__xar_t18_tmp698_2) ? __xar_t18_tmp700_2 : null);
      const __xar_t18_tmp702_2 = (al_truthy(__xar_t18_tmp701_2) ? ((__xar_t18_tmp697_2).get(sym(":tls-owner")) ?? null) : null);
      const __xar_t18_tmp703_2 = (
        al_truthy(__xar_t18_tmp701_2)
          ? ((__xar_t18_tmp702_2 === null) ? (__xar_t18_tmp697_2).has(sym(":tls-owner")) : true)
          : null
      );
      const __xar_t18_tmp704_2 = (al_truthy(__xar_t18_tmp701_2) ? __xar_t18_tmp703_2 : null);
      const __xar_t18_tmp705_2 = (al_truthy(__xar_t18_tmp704_2) ? ((__xar_t18_tmp697_2).get(sym(":tls-gate")) ?? null) : null);
      const __xar_t18_tmp706_2 = (
        al_truthy(__xar_t18_tmp704_2)
          ? ((__xar_t18_tmp705_2 === null) ? (__xar_t18_tmp697_2).has(sym(":tls-gate")) : true)
          : null
      );
      const __xar_t18_tmp707_2 = (al_truthy(__xar_t18_tmp704_2) ? __xar_t18_tmp706_2 : null);
      const __xar_t18_tmp708_2 = (al_truthy(__xar_t18_tmp707_2) ? ((__xar_t18_tmp697_2).get(sym(":tls-epoch")) ?? null) : null);
      const __xar_t18_tmp709_2 = (
        al_truthy(__xar_t18_tmp707_2)
          ? ((__xar_t18_tmp708_2 === null) ? (__xar_t18_tmp697_2).has(sym(":tls-epoch")) : true)
          : null
      );
      if ((al_truthy(__xar_t18_tmp707_2) && al_truthy(__xar_t18_tmp709_2))) {
        const tlsConn = __xar_t18_tmp699_2;
        const owner = __xar_t18_tmp702_2;
        const gate = __xar_t18_tmp705_2;
        const epoch = __xar_t18_tmp708_2;
        const me: Pid<TlsGateAns> = self();
        if (al_equal(me, owner)) {
          const rawFd = tlsConnFd(tlsConn);
          const nonce = sysTimeNs();
          const res = tlsGateRequest(gate, TlsGateClaim(me, epoch, nonce, tlsConn, wire, kaEff), epoch, nonce, ((tmo > 0n) ? tmo : 15000n), rawFd);
          return new Map<any, any>([
            [sym(":fd"), fd],
            [sym(":keep-alive"), kaEff],
            [sym(":timeout-ms"), tmo],
            [sym(":ok"), al_eq(al_at(res, 0n), sym("ok"))],
            [sym(":no-body"), noBody],
            [sym(":raw"), raw],
            [sym(":tls-gate"), gate],
            [sym(":tls-sid"), epoch],
            [sym(":tls-fd"), rawFd],
            [sym(":tls-starter"), me]
          ]);
        } else {
          return new Map<any, any>([
            [sym(":fd"), fd],
            [sym(":keep-alive"), null],
            [sym(":timeout-ms"), tmo],
            [sym(":ok"), null],
            [sym(":no-body"), noBody],
            [sym(":raw"), null]
          ]);
        }
      } else {
        const __xar_t18_tmp698_3 = (__xar_t18_tmp697_2 instanceof Map);
        const __xar_t18_tmp699_3 = (al_truthy(__xar_t18_tmp698_3) ? ((__xar_t18_tmp697_2).get(sym(":tls-conn")) ?? null) : null);
        const __xar_t18_tmp700_3 = (
          al_truthy(__xar_t18_tmp698_3)
            ? ((__xar_t18_tmp699_3 === null) ? (__xar_t18_tmp697_2).has(sym(":tls-conn")) : true)
            : null
        );
        if ((al_truthy(__xar_t18_tmp698_3) && al_truthy(__xar_t18_tmp700_3))) {
          return new Map<any, any>([
            [sym(":fd"), fd],
            [sym(":keep-alive"), null],
            [sym(":timeout-ms"), tmo],
            [sym(":ok"), null],
            [sym(":no-body"), noBody],
            [sym(":raw"), null]
          ]);
        } else {
          const ok = (() => {
            const __xar_t18_tmp697_3 = net.acrTcpWriteOpt(fd, wire, tmo);
            if ((__xar_t18_tmp697_3 === null)) {
              return null;
            } else {
              const nw = __xar_t18_tmp697_3;
              return al_bool((nw === al_len(wire)));
            }
          })();
          return new Map<any, any>([
            [sym(":fd"), fd],
            [sym(":keep-alive"), kaEff],
            [sym(":timeout-ms"), tmo],
            [sym(":ok"), ok],
            [sym(":no-body"), noBody],
            [sym(":raw"), raw]
          ]);
        }
      }
    } else {
      throw new Error("Match failure");
    }
  }

  /**
   * Writes one HTTP/1.1 chunked transfer-encoding frame (raw bytes for an HTTP/1.0 :raw stream) to stream
   * handle st (HTTP or HTTPS), returning t on success.
   */
  /** @caps (!io !actors) */
  export function acrHttpStreamChunk(st: HttpStreamHandle, data: string): boolean {
    const __xar_t18_tmp697 = st;
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":ok")) ?? null) : null);
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":ok")) : true)
        : null
    );
    const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
    const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":no-body")) ?? null) : null);
    const __xar_t18_tmp703 = (
      al_truthy(__xar_t18_tmp701)
        ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":no-body")) : true)
        : null
    );
    const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
    const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":fd")) ?? null) : null);
    const __xar_t18_tmp706 = (
      al_truthy(__xar_t18_tmp704)
        ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":fd")) : true)
        : null
    );
    const __xar_t18_tmp707 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp706 : null);
    const __xar_t18_tmp708 = (al_truthy(__xar_t18_tmp707) ? ((__xar_t18_tmp697).get(sym(":timeout-ms")) ?? null) : null);
    const __xar_t18_tmp709 = (
      al_truthy(__xar_t18_tmp707)
        ? ((__xar_t18_tmp708 === null) ? (__xar_t18_tmp697).has(sym(":timeout-ms")) : true)
        : null
    );
    const __xar_t18_tmp710 = (al_truthy(__xar_t18_tmp707) ? __xar_t18_tmp709 : null);
    const __xar_t18_tmp711 = (al_truthy(__xar_t18_tmp710) ? ((__xar_t18_tmp697).get(sym(":raw")) ?? null) : null);
    const __xar_t18_tmp712 = (
      al_truthy(__xar_t18_tmp710)
        ? ((__xar_t18_tmp711 === null) ? (__xar_t18_tmp697).has(sym(":raw")) : true)
        : null
    );
    const __xar_t18_tmp713 = (al_truthy(__xar_t18_tmp710) ? __xar_t18_tmp712 : null);
    const __xar_t18_tmp714 = (al_truthy(__xar_t18_tmp713) ? ((__xar_t18_tmp697).get(sym(":tls-gate")) ?? null) : null);
    const __xar_t18_tmp715 = (
      al_truthy(__xar_t18_tmp713)
        ? ((__xar_t18_tmp714 === null) ? (__xar_t18_tmp697).has(sym(":tls-gate")) : true)
        : null
    );
    if (al_truthy(__xar_t18_tmp713)) {
      const ok = __xar_t18_tmp699;
      const noBody = __xar_t18_tmp702;
      const fd = __xar_t18_tmp705;
      const tmo = __xar_t18_tmp708;
      const raw = __xar_t18_tmp711;
      const gate = __xar_t18_tmp714;
      if ((!al_truthy(ok))) {
        return null;
      } else if ((al_truthy(noBody) || (al_len(data) === 0n))) {
        return true;
      } else {
        const frame = (al_truthy(raw) ? data : (intToHex(al_len(data)) + "\r\n" + data + "\r\n"));
        const __xar_t18_tmp697_2 = gate;
        if ((__xar_t18_tmp697_2 === null)) {
          const __xar_t18_tmp697_3 = net.acrTcpWriteOpt(fd, frame, tmo);
          if ((__xar_t18_tmp697_3 === null)) {
            return null;
          } else {
            const nw = __xar_t18_tmp697_3;
            return al_bool((nw === al_len(frame)));
          }
        } else {
          return tlsGateCall(st, frame, null);
        }
      }
    } else {
      throw new Error("Match failure");
    }
  }

  /**
   * Finish a chunked stream (no terminator on header-only or HTTP/1.0 :raw responses, whose close ends the body),
   * returning a streamed completion marker record handlers can return directly; HTTPS final state stays at the gate.
   */
  /** @caps (!io !actors) */
  export function acrHttpStreamEnd(st: HttpStreamHandle): HttpStreamDone {
    const __xar_t18_tmp697 = st;
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":ok")) ?? null) : null);
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":ok")) : true)
        : null
    );
    const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
    const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":keep-alive")) ?? null) : null);
    const __xar_t18_tmp703 = (
      al_truthy(__xar_t18_tmp701)
        ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":keep-alive")) : true)
        : null
    );
    const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
    const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":no-body")) ?? null) : null);
    const __xar_t18_tmp706 = (
      al_truthy(__xar_t18_tmp704)
        ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":no-body")) : true)
        : null
    );
    const __xar_t18_tmp707 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp706 : null);
    const __xar_t18_tmp708 = (al_truthy(__xar_t18_tmp707) ? ((__xar_t18_tmp697).get(sym(":raw")) ?? null) : null);
    const __xar_t18_tmp709 = (
      al_truthy(__xar_t18_tmp707)
        ? ((__xar_t18_tmp708 === null) ? (__xar_t18_tmp697).has(sym(":raw")) : true)
        : null
    );
    const __xar_t18_tmp710 = (al_truthy(__xar_t18_tmp707) ? __xar_t18_tmp709 : null);
    const __xar_t18_tmp711 = (al_truthy(__xar_t18_tmp710) ? ((__xar_t18_tmp697).get(sym(":fd")) ?? null) : null);
    const __xar_t18_tmp712 = (
      al_truthy(__xar_t18_tmp710)
        ? ((__xar_t18_tmp711 === null) ? (__xar_t18_tmp697).has(sym(":fd")) : true)
        : null
    );
    const __xar_t18_tmp713 = (al_truthy(__xar_t18_tmp710) ? __xar_t18_tmp712 : null);
    const __xar_t18_tmp714 = (al_truthy(__xar_t18_tmp713) ? ((__xar_t18_tmp697).get(sym(":timeout-ms")) ?? null) : null);
    const __xar_t18_tmp715 = (
      al_truthy(__xar_t18_tmp713)
        ? ((__xar_t18_tmp714 === null) ? (__xar_t18_tmp697).has(sym(":timeout-ms")) : true)
        : null
    );
    const __xar_t18_tmp716 = (al_truthy(__xar_t18_tmp713) ? __xar_t18_tmp715 : null);
    const __xar_t18_tmp717 = (al_truthy(__xar_t18_tmp716) ? ((__xar_t18_tmp697).get(sym(":tls-gate")) ?? null) : null);
    const __xar_t18_tmp718 = (
      al_truthy(__xar_t18_tmp716)
        ? ((__xar_t18_tmp717 === null) ? (__xar_t18_tmp697).has(sym(":tls-gate")) : true)
        : null
    );
    if (al_truthy(__xar_t18_tmp716)) {
      const ok = __xar_t18_tmp699;
      const ka = __xar_t18_tmp702;
      const noBody = __xar_t18_tmp705;
      const raw = __xar_t18_tmp708;
      const fd = __xar_t18_tmp711;
      const tmo = __xar_t18_tmp714;
      const gate = __xar_t18_tmp717;
      if ((!al_truthy(ok))) {
        return new Map<any, any>([[sym(":streamed"), true], [sym(":keep-alive"), null], [sym(":ok"), null]]);
      } else if ((!(gate === null))) {
        const wroteOk = tlsGateCall(st, ((al_truthy(noBody) || al_truthy(raw)) ? "" : "0\r\n\r\n"), true);
        return new Map<any, any>([
          [sym(":streamed"), true],
          [sym(":keep-alive"), (al_truthy(wroteOk) ? ka : null)],
          [sym(":ok"), wroteOk]
        ]);
      } else if ((al_truthy(noBody) || al_truthy(raw))) {
        return new Map<any, any>([[sym(":streamed"), true], [sym(":keep-alive"), ka], [sym(":ok"), true]]);
      } else {
        const wroteOk = (() => {
          const __xar_t18_tmp697_2 = net.acrTcpWriteOpt(fd, "0\r\n\r\n", tmo);
          if ((__xar_t18_tmp697_2 === null)) {
            return null;
          } else {
            const nw = __xar_t18_tmp697_2;
            return al_bool((nw === 5n));
          }
        })();
        return new Map<any, any>([
          [sym(":streamed"), true],
          [sym(":keep-alive"), (al_truthy(wroteOk) ? ka : null)],
          [sym(":ok"), wroteOk]
        ]);
      }
    } else {
      throw new Error("Match failure");
    }
  }

  /** Read path into a buffered HTTP response for HTTPS or fd-less requests, turning any read failure into 404. */
  // local
  /** @caps (!fs-ro !try) */
  function sendFileReadFallback<K, U>(status: bigint, hdrs: ReadonlyMap<K, U>, closes: boolean, path: string): HttpHandlerOut {
    const rd = xaTry(
      ((): string => {
        return readFile(path);
      })
    );
    const hdrsTls = copyStrHeaders(
      hdrs,
      mapKeys(hdrs),
      (al_truthy(closes) ? new Map<any, any>([["connection", "close"]]) : new Map())
    );
    if ((vecp(rd) && al_eq(al_at(rd, 0n), sym("ok")) && stringp(al_at(rd, 1n)))) {
      return acrHttpResponse(status, hdrsTls, al_at(rd, 1n));
    } else {
      return acrHttpText(404n, "Not Found");
    }
  }

  /** Zero-copy send-file path for plain TCP: writes headers and file bytes directly to fd. */
  // local
  /** @caps (!io !fs-ro !actors) */
  function sendFileZeroCopy<K, U>(fd: bigint, method: string, reqKa: boolean, tmo: bigint, status: bigint, hdrs: ReadonlyMap<K, U>, closes: boolean, path: string, size: bigint): HttpHandlerOut {
    const bodyless = al_or(statusNoBodyP(status), () => al_equal(method, "HEAD"));
    const ka = (al_truthy(statusInterimP(status)) ? null : reqKa);
    const kaEff = (al_truthy(ka) ? al_bool((!al_truthy(closes))) : null);
    const ft = formatHeadersTracked(
      hdrs,
      mapKeys(hdrs),
      [formatStatusLine(status)],
      null,
      null,
      null,
      null,
      true,
      true
    );
    const h1 = al_at(ft, 0n);
    const h2 = (al_truthy(statusNoBodyP(status)) ? h1 : cons(("content-length: " + al_str(size) + "\r\n"), h1));
    const h3 = cons((al_truthy(kaEff) ? "connection: keep-alive\r\n" : "connection: close\r\n"), h2);
    const wire = bytesConcat(reverse(cons("\r\n", h3)));
    const bodyCnt = (al_truthy(bodyless) ? 0n : size);
    if (((bodyCnt + al_len(wire)) > 1152921504606846975n)) {
      return acrHttpText(500n, "Internal Server Error");
    } else {
      const __xar_t18_tmp697 = net.acrNetSendfileStatus(fd, wire, path, 0n, bodyCnt, tmo);
      if ((__xar_t18_tmp697 === null)) {
        return new Map<any, any>([[sym(":streamed"), true], [sym(":keep-alive"), null], [sym(":ok"), null]]);
      } else {
        const nw = __xar_t18_tmp697;
        if ((nw < 0n)) {
          return acrHttpText(404n, "Not Found");
        } else {
          const ok = al_bool((nw === al_wrap((al_len(wire) + bodyCnt))));
          return new Map<any, any>([
            [sym(":streamed"), true],
            [sym(":keep-alive"), (al_truthy(ok) ? kaEff : null)],
            [sym(":ok"), ok]
          ]);
        }
      }
    }
  }

  /**
   * Serves regular file path as a complete response from inside a handler. Handler Content-Length,
   * Transfer-Encoding and Connection entries are normalized (one canonical Connection: close is emitted
   * if closing), on both transports. Over plain TCP (including HEAD/304) the runtime reopens path
   * non-blocking and validates regular-file mode & size before writing headers + zero-copy body; over
   * HTTPS the fallback catches open/read failures cleanly as 404. A missing, unreadable, or non-regular
   * path (directory, FIFO, socket, device) yields a 404 response; a size beyond the fixnum range yields 500.
   */
  /** @caps (!io !actors !fs-ro !try) */
  export function acrHttpSendFile<K, U>(rq: HttpSendFileReq, status0: bigint, headers: ReadonlyMap<K, U> | null, path: string): HttpHandlerOut {
    const status = validHttpStatus(status0);
    const st = sysStat(path);
    const hdrs0 = ((headers === null) ? new Map() : headers);
    const closes = headersClosesConnP(hdrs0);
    const hdrs = stripFramingLoop(hdrs0, mapKeys(hdrs0));
    if (((st === null) || (!((nth(2n, st) & 61440n) === 32768n)))) {
      return acrHttpText(404n, "Not Found");
    } else if ((head(st) > 1152921504606846975n)) {
      return acrHttpText(500n, "Internal Server Error");
    } else {
      const __xar_t18_tmp697 = rq;
      const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
      const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":tls-conn")) ?? null) : null);
      const __xar_t18_tmp700 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":tls-conn")) : true)
          : null
      );
      if ((al_truthy(__xar_t18_tmp698) && al_truthy(__xar_t18_tmp700))) {
        return sendFileReadFallback(status, hdrs, closes, path);
      } else {
        const __xar_t18_tmp698_2 = (__xar_t18_tmp697 instanceof Map);
        const __xar_t18_tmp699_2 = (al_truthy(__xar_t18_tmp698_2) ? ((__xar_t18_tmp697).get(sym(":fd")) ?? null) : null);
        const __xar_t18_tmp700_2 = (
          al_truthy(__xar_t18_tmp698_2)
            ? ((__xar_t18_tmp699_2 === null) ? (__xar_t18_tmp697).has(sym(":fd")) : true)
            : null
        );
        const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698_2) ? __xar_t18_tmp700_2 : null);
        const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":method")) ?? null) : null);
        const __xar_t18_tmp703 = (
          al_truthy(__xar_t18_tmp701)
            ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":method")) : true)
            : null
        );
        const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
        const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":keep-alive")) ?? null) : null);
        const __xar_t18_tmp706 = (
          al_truthy(__xar_t18_tmp704)
            ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":keep-alive")) : true)
            : null
        );
        const __xar_t18_tmp707 = (
          al_truthy(__xar_t18_tmp704)
            ? ((__xar_t18_tmp697).get(sym(":write-timeout-ms")) ?? null)
            : null
        );
        const __xar_t18_tmp708 = (
          al_truthy(__xar_t18_tmp704)
            ? ((__xar_t18_tmp707 === null) ? (__xar_t18_tmp697).has(sym(":write-timeout-ms")) : true)
            : null
        );
        if (al_truthy(__xar_t18_tmp704)) {
          const __xar_t18_tmp709 = (al_truthy(__xar_t18_tmp706) ? __xar_t18_tmp705 : null);
          const __xar_t18_tmp710 = (al_truthy(__xar_t18_tmp708) ? __xar_t18_tmp707 : 15000n);
          const fd = __xar_t18_tmp699_2;
          const method = __xar_t18_tmp702;
          const reqKa = __xar_t18_tmp709;
          const tmo = __xar_t18_tmp710;
          return sendFileZeroCopy(fd, method, reqKa, tmo, status, hdrs, closes, path, head(st));
        } else {
          return sendFileReadFallback(status, hdrs, closes, path);
        }
      }
    }
  }

  /** Checks whether route method matches request method ("*" matches any method). */
  // local
  function routeMethodOkP(routeMethod: string, reqMethod: string): boolean {
    return (al_equal(routeMethod, "*") || al_equal(routeMethod, reqMethod));
  }

  /**
   * One dispatch entry: its method ("*" matches any), match path, prefix flag and request handler.
   * The !e parameter publishes the handler's capabilities, so dispatch needs no dynamic call.
   */
  export interface Route {
    readonly method: string;
    readonly path: string;
    readonly prefix: boolean;
    readonly handler: ((a0: HttpReq) => HttpHandlerOut);
  }

  /** Builds an exact-path route for acr-http-router-typed ("*" as the method matches every method). */
  /** @caps !e */
  export function acrHttpRoute(method: string, path: string, handler: ((a0: HttpReq) => HttpHandlerOut)): Route {
    return makeRoute(method, path, null, handler);
  }

  /** Builds a prefix route matching every request path that starts with path. */
  /** @caps !e */
  export function acrHttpRoutePrefix(method: string, path: string, handler: ((a0: HttpReq) => HttpHandlerOut)): Route {
    return makeRoute(method, path, true, handler);
  }

  /** The rank lets earlier prefix and wildcard routes retain precedence over an exact hit. */
  export type ExactRoutes = ReadonlyMap<string, ReadonlyMap<string, bigint>>;

  /**
   * Index exact routes once, retaining the first declaration for each method/path pair.
   * Two map levels avoid allocating a composite string at dispatch or conflating keys with spaces.
   */
  // local
  /** @caps !e */
  function indexRoutes(routes: readonly Route[], rank: bigint, exact: ExactRoutes, dynamic: readonly bigint[]): [ExactRoutes, readonly bigint[]] {
    if ((routes === null)) {
      return cons(exact, reverse(dynamic));
    } else {
      const r = head(routes);
      const method = routeMethod(r);
      const path = routePath(r);
      if ((al_truthy(routePrefix(r)) || al_equal(method, "*"))) {
        return indexRoutes(tail(routes), al_wrap((rank + 1n)), exact, cons(rank, dynamic));
      } else {
        const paths = (() => {
          const __xar_t18_tmp697 = (exact.get(method) ?? null);
          if ((__xar_t18_tmp697 === null)) {
            return new Map();
          } else {
            const old = __xar_t18_tmp697;
            return old;
          }
        })();
        return indexRoutes(tail(routes), al_wrap((rank + 1n)), (paths.has(path) ? exact : mapPut(exact, method, mapPut(paths, path, rank))), dynamic);
      }
    }
  }

  /**
   * The request fields a router reads. A router checks only these: the route handler it calls checks the request
   * as its own declaration demands, so a request is not checked twice on every call.
   */
  export type RouteReq = ReadonlyMap<unknown, unknown>;

  /**
   * Only prefix or wildcard routes declared before an exact match can override it. The dead-branch union hands the
   * request to the handler unchecked here (see RouteReq).
   */
  // local
  /** @caps (!io !actors !e) */
  function routeDispatchLoop(routes: readonly Route[], dynamic: readonly bigint[], req: RouteReq, method: string, path: string, exact: bigint | null): HttpHandlerOut {
    if (((dynamic === null) || ((!(exact === null)) && (head(dynamic) >= exact)))) {
      if ((exact === null)) {
        return acrHttpText(404n, "Not Found");
      } else {
        return (routeHandler(al_at(routes, exact)))(((0n === 1n) ? sym("req") : req));
      }
    } else {
      const r = al_at(routes, head(dynamic));
      if ((al_truthy(routeMethodOkP(routeMethod(r), method)) &&
        al_truthy((al_truthy(routePrefix(r)) ? startsWithP(path, routePath(r)) : al_equal(path, routePath(r)))))) {
        return routeHandler(r)(((0n === 1n) ? sym("req") : req));
      } else {
        return routeDispatchLoop(routes, tail(dynamic), req, method, path, exact);
      }
    }
  }

  /**
   * Builds a typed handler with constant-time exact lookup and declaration-order fallback. The closures declare no
   * result type: each branch returns a route handler's HttpHandlerOut or a 404 HttpResp, so the result needs no
   * second runtime check on every request, and they check only the RouteReq fields of the request.
   */
  /** @caps (!io !actors !e) */
  export function acrHttpRouterTyped(routes: readonly Route[]): ((a0: HttpReq) => HttpHandlerOut) {
    if (((!(routes === null)) && (tail(routes) === null) && (!al_truthy(routePrefix(head(routes)))))) {
      const r = head(routes);
      const method = httpInternMethod(routeMethod(r));
      const path = routePath(r);
      const action = routeHandler(r);
      const anyMethod = al_equal(method, "*");
      return ((req: RouteReq) => {
        const m = alRec945096e7GetMethod(req);
        const p = alRec758acbc5GetPath(req);
        if (((al_truthy(anyMethod) || al_eq(method, m) || al_equal(method, m)) &&
          (al_eq(path, p) || al_equal(path, p)))) {
          return action(((0n === 1n) ? sym("req") : req));
        } else {
          return acrHttpText(404n, "Not Found");
        }
      });
    } else {
      const table = indexRoutes(routes, 0n, new Map(), null);
      const exact = table[0];
      const dynamic = table[1];
      const entries: readonly Route[] = vec(...routes);
      return ((req: RouteReq) => {
        const __xar_t18_tmp697 = req;
        const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
        const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":method")) ?? null) : null);
        const __xar_t18_tmp700 = (
          al_truthy(__xar_t18_tmp698)
            ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":method")) : true)
            : null
        );
        const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
        const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":path")) ?? null) : null);
        const __xar_t18_tmp703 = (
          al_truthy(__xar_t18_tmp701)
            ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":path")) : true)
            : null
        );
        if ((al_truthy(__xar_t18_tmp701) && al_truthy(__xar_t18_tmp703))) {
          const method = __xar_t18_tmp699;
          const path = __xar_t18_tmp702;
          const hit = (() => {
            const __xar_t18_tmp697_2 = (exact.get(method) ?? null);
            if ((__xar_t18_tmp697_2 === null)) {
              return null;
            } else {
              const byPath = __xar_t18_tmp697_2;
              return (byPath.get(path) ?? null);
            }
          })();
          return routeDispatchLoop(entries, dynamic, req, method, path, hit);
        } else {
          throw new Error("Match failure");
        }
      });
    }
  }

  /**
   * Route table built from a legacy untyped route list: its handlers publish no effects, so the
   * table is instantiated at !dyn and only the legacy adapter below pays for dynamic dispatch.
   */
  export type LegacyRoute = Route;

  /** Keeps a legacy route's method/path typed: a non-string field can never match a request. */
  // local
  function routeFieldStr<A>(field: A): string {
    if (stringp(field)) {
      return al_str(field);
    } else {
      return "";
    }
  }

  /** Coerce a runtime-checked map into HttpRespHeaders at the shallow container guard boundary. */
  // local
  function coerceRespHdrs(h: Httprespheaders): Httprespheaders {
    return h;
  }

  /**
   * Normalize any map returned by an untyped/legacy handler into HttpHandlerOut (defaulting missing
   * :headers to an empty map, dropping unknown extra keys, and ignoring a falsy :streamed nil).
   */
  // local
  function normalizeHandlerMap<V>(res: ReadonlyMap<string, V>): HttpHandlerOut {
    if ((res.has(sym(":streamed")) && (!((res.get(sym(":streamed")) ?? null) === null)))) {
      return new Map<any, any>([
        [sym(":streamed"), true],
        [sym(":keep-alive"), (
          al_bool(res.has(sym(":keep-alive"))) &&
          al_bool((!((res.get(sym(":keep-alive")) ?? null) === null)))
        )],
        [sym(":ok"), (res.has(sym(":ok")) ? al_bool((!((res.get(sym(":ok")) ?? null) === null))) : true)]
      ]);
    } else {
      const s0 = (res.has(sym(":status")) ? (res.get(sym(":status")) ?? null) : 200n);
      const status = ((al_truthy(fixnump(s0)) && (s0 >= 100n) && (s0 <= 999n)) ? s0 : 200n);
      const h0 = (res.has(sym(":headers")) ? (res.get(sym(":headers")) ?? null) : null);
      const hdrs = (mapp(h0) ? coerceRespHdrs(h0) : new Map());
      const b0 = (res.has(sym(":body")) ? (res.get(sym(":body")) ?? null) : "");
      const body = (stringp(b0) ? b0 : "");
      return new Map<any, any>([[sym(":status"), status], [sym(":headers"), hdrs], [sym(":body"), body]]);
    }
  }

  /**
   * True when a legacy handler's map already is a normalized buffered response: exactly the three fields
   * :status (a valid 3-digit fixnum), :headers (a map) and :body (a string), which normalize-handler-map copies unchanged.
   */
  // local
  function normalizedRespP<V>(res: ReadonlyMap<string, V>): boolean {
    const st = (res.get(sym(":status")) ?? null);
    return (
      (al_len(res) === 3n)
        ? (
          al_truthy(fixnump(st))
            ? (
              al_bool((st >= 100n)) &&
              (
                al_bool((st <= 999n)) &&
                (mapp((res.get(sym(":headers")) ?? null)) && stringp((res.get(sym(":body")) ?? null)))
              )
            )
            : null
        )
        : null
    );
  }

  /** Views a response map that normalized-resp-p accepted as an HttpResp; the parameter check proves the record. */
  // local
  function asHttpResp(r: HttpResp): HttpResp {
    return r;
  }

  /** Wrap an untyped legacy route handler in a closure whose return value is normalized to HttpHandlerOut. */
  // local
  /** @caps !dyn */
  function wrapLegacyHandler<H>(handler: H): ((a0: HttpReq) => HttpHandlerOut) {
    return ((req) => {
      const out = ((0n === 1n) ? sym("fn") : handler)(((0n === 1n) ? sym("req") : req));
      const res = ((0n === 1n) ? sym("res") : out);
      if ((!mapp(res))) {
        return acrHttpText(500n, "Invalid Handler Response");
      } else if (al_truthy(normalizedRespP(res))) {
        return out;
      } else {
        return normalizeHandlerMap(res);
      }
    });
  }

  /**
   * Converts one legacy (method path handler) or ('prefix method path handler) list into a Route,
   * normalizing a trailing-star pattern to a prefix match; nil for a malformed entry.
   */
  // local
  /** @caps !dyn */
  function legacyRoute<R>(route0: R): LegacyRoute | null {
    const route = ((0n === 1n) ? sym("route") : route0);
    if ((!pairp(route))) {
      return null;
    } else if (al_eq(head(route), sym("prefix"))) {
      return makeRoute(
        routeFieldStr(nth(1n, route)),
        routeFieldStr(nth(2n, route)),
        true,
        wrapLegacyHandler(nth(3n, route))
      );
    } else {
      const pattern = routeFieldStr(nth(1n, route));
      const n = al_len(pattern);
      if (((n > 0n) && (al_at(pattern, al_wrap((n - 1n))) === 42n))) {
        return makeRoute(
          routeFieldStr(nth(0n, route)),
          al_sub(pattern, 0n, al_wrap((n - 1n))),
          true,
          wrapLegacyHandler(nth(2n, route))
        );
      } else {
        return makeRoute(routeFieldStr(nth(0n, route)), pattern, null, wrapLegacyHandler(nth(2n, route)));
      }
    }
  }

  /** Builds the typed route table of a legacy route list, preserving declaration order and skipping malformed entries. */
  // local
  /** @caps !dyn */
  function legacyRoutes<R>(routes: readonly R[], acc: readonly LegacyRoute[]): readonly LegacyRoute[] {
    if ((routes === null)) {
      return reverse(acc);
    } else {
      const rt = legacyRoute(head(routes));
      return legacyRoutes(tail(routes), ((rt === null) ? acc : cons(rt, acc)));
    }
  }

  /** Dispatches a single exact 4..8B legacy route with direct closure call and zero-tag-check 32-bit path compares. */
  // local
  /** @caps !dyn */
  function legacySingleExact48<H>(method: string, plen: bigint, w0: bigint, off1: bigint, w1: bigint, handler: H): ((a0: HttpReq) => HttpHandlerOut) {
    return ((req) => {
      if ((!mapp(req))) {
        return acrHttpText(404n, "Not Found");
      } else {
        const m = (req.get(sym(":method")) ?? null);
        const p = (req.get(sym(":path")) ?? null);
        if (((al_eq(method, m) || al_equal(method, m)) &&
          stringp(p) &&
          al_eq(al_len(p), plen) &&
          al_eq(bytesU32At(p, 0n), w0) &&
          al_eq(bytesU32At(p, off1), w1))) {
          const out = ((0n === 1n) ? sym("fn") : handler)(((0n === 1n) ? sym("req") : req));
          const res = ((0n === 1n) ? sym("res") : out);
          if ((!mapp(res))) {
            return acrHttpText(500n, "Invalid Handler Response");
          } else if ((al_eq(al_len(res), 3n) &&
            al_truthy((() => {
              const st = (res.get(sym(":status")) ?? null);
              return (al_truthy(fixnump(st)) ? (al_bool((st >= 100n)) && al_bool((st <= 999n))) : null);
            })()) &&
            mapp((res.get(sym(":headers")) ?? null)) &&
            stringp((res.get(sym(":body")) ?? null)))) {
            return out;
          } else {
            return normalizeHandlerMap(res);
          }
        } else {
          return acrHttpText(404n, "Not Found");
        }
      }
    });
  }

  /**
   * Dispatches a single exact legacy route in one fused closure: specializes exact-method 4..8B paths into a
   * typed-capture direct-call closure and keeps a compact fused closure for wildcard or non-4..8B paths.
   */
  // local
  /** @caps !dyn */
  function legacySingleExactRouter<H>(method0: string, path: string, handler: H): ((a0: HttpReq) => HttpHandlerOut) {
    const method = httpInternMethod(method0);
    const anyMethod = al_equal(method, "*");
    const plen = al_len(path);
    if (((!al_truthy(anyMethod)) && (plen >= 4n) && (plen <= 8n))) {
      return legacySingleExact48(method, plen, bytesU32At(path, 0n), al_wrap((plen - 4n)), bytesU32At(path, al_wrap((plen - 4n))), handler);
    } else {
      return ((req) => {
        if ((!mapp(req))) {
          return acrHttpText(404n, "Not Found");
        } else {
          const m = (req.get(sym(":method")) ?? null);
          const p = (req.get(sym(":path")) ?? null);
          if (((al_truthy(anyMethod) || al_eq(method, m) || al_equal(method, m)) &&
            stringp(p) &&
            (al_eq(path, p) || al_equal(path, p)))) {
            const out = ((0n === 1n) ? sym("fn") : handler)(((0n === 1n) ? sym("req") : req));
            const res = ((0n === 1n) ? sym("res") : out);
            if ((!mapp(res))) {
              return acrHttpText(500n, "Invalid Handler Response");
            } else if (al_truthy(normalizedRespP(res))) {
              return out;
            } else {
              return normalizeHandlerMap(res);
            }
          } else {
            return acrHttpText(404n, "Not Found");
          }
        }
      });
    }
  }

  /**
   * Builds an HTTP request handler closure dispatching exact and prefix routes with 404 fallback.
   * Legacy route lists carry untyped handlers, so their effects stay dynamic; acr-http-router-typed takes static tables.
   */
  /** @caps (!io !actors !dyn) */
  export function acrHttpRouter<R>(routes: readonly R[]): ((a0: HttpReq) => HttpHandlerOut) {
    if (((!(routes === null)) && (tail(routes) === null))) {
      const r0 = ((0n === 1n) ? sym("route") : head(routes));
      if ((pairp(r0) && (!(al_eq(head(r0), sym("prefix")))))) {
        const pat = routeFieldStr(nth(1n, r0));
        const n = al_len(pat);
        if (((n > 0n) && (al_at(pat, al_wrap((n - 1n))) === 42n))) {
          return acrHttpRouterTyped(legacyRoutes(routes, null));
        } else {
          return legacySingleExactRouter(routeFieldStr(nth(0n, r0)), pat, nth(2n, r0));
        }
      } else {
        return acrHttpRouterTyped(legacyRoutes(routes, null));
      }
    } else {
      return acrHttpRouterTyped(legacyRoutes(routes, null));
    }
  }

  /**
   * Invokes the handler on every request, including cache hits, and reports whether to read again. The request
   * type q is the handler's own parameter type, so a request the parser just built reaches the handler without a
   * second record check here; the handler checks it as its own declaration demands.
   */
  // local
  /** @caps (!io !actors !e) */
  function serveTcpRequest<V, Q>(fd: bigint, handler: ((a0: Q) => ReadonlyMap<string, V>), req: Q, ka: boolean, headP: boolean, wrTmo: bigint): boolean {
    return serveResponse(fd, handler(req), ka, headP, wrTmo);
  }

  /**
   * Writes one handler response and reports whether to read again.
   * An informational response ends the connection: it cannot be followed by another final response.
   */
  // local
  /** @caps !io */
  function serveResponse<V>(fd: bigint, resp: ReadonlyMap<string, V>, ka: boolean, headP: boolean, wrTmo: bigint): boolean {
    if ((!mapp(resp))) {
      writeHttpResponse(fd, acrHttpText(500n, "Invalid Handler Response"), null, wrTmo, null);
      return null;
    } else if ((resp.has(sym(":streamed")) && (!((resp.get(sym(":streamed")) ?? null) === null)))) {
      return (
        al_truthy(ka)
          ? (
            al_bool(resp.has(sym(":keep-alive"))) &&
            al_bool((!((resp.get(sym(":keep-alive")) ?? null) === null)))
          )
          : null
      );
    } else {
      const s0 = (resp.has(sym(":status")) ? (resp.get(sym(":status")) ?? null) : 200n);
      const status = ((al_truthy(fixnump(s0)) && (s0 >= 100n) && (s0 <= 999n)) ? s0 : 200n);
      const line = ((status === 200n) ? "HTTP/1.1 200 OK\r\n" : ((status === 404n) ? "HTTP/1.1 404 Not Found\r\n" : null));
      const h0 = (resp.has(sym(":headers")) ? (resp.get(sym(":headers")) ?? null) : null);
      const hdrs = (mapp(h0) ? coerceRespHdrs(h0) : new Map());
      const typeLine = (
        ((!(line === null)) && (al_len(hdrs) === 1n))
          ? canonicalContentTypeLine((hdrs.get("content-type") ?? null))
          : null
      );
      const b0 = (resp.has(sym(":body")) ? (resp.get(sym(":body")) ?? null) : "");
      const body = (stringp(b0) ? b0 : "");
      if (((!(typeLine === null)) && (!(line === null)))) {
        const conn = (al_truthy(ka) ? "connection: keep-alive\r\n\r\n" : "connection: close\r\n\r\n");
        const wire = formatSimpleResponse(line, typeLine, conn, (al_truthy(headP) ? "" : body), al_len(body), null);
        return (al_truthy(writeHttpWire(fd, wire, wrTmo)) ? ka : null);
      } else {
        const keep = (
          al_truthy(ka)
            ? (al_bool((!al_truthy(statusInterimP(status)))) && al_bool((!al_truthy(hdrsClosesConnP(hdrs)))))
            : null
        );
        return (al_truthy(writeHttpResponseParts(fd, status, hdrs, body, keep, wrTmo, headP)) ? keep : null);
      }
    }
  }

  /**
   * Last canonical keep-alive response on this connection: #(status body content-type wire wire-len head-p headers
   * resp). Kept as a tuple so per-request slot-7 identity reads avoid a struct-accessor HttpResp record check.
   */
  export type WireCache = [bigint, string, string | null, string, bigint, boolean, Httprespheaders | null, HttpResp | null];

  /** Start each connection with no response to reuse. */
  // local
  function emptyWireCache(): WireCache {
    return [0n, "", null, "", 0n, null, null, null];
  }

  /** Inspect a fresh response header map only when it is not the cached single-entry map. */
  // local
  function repeatContentType<H>(headers0: H, cache: WireCache): string | null {
    const headers = ((0n === 1n) ? sym("headers") : headers0);
    const ch = al_at(cache, 6n);
    if (((!(ch === null)) && al_eq(headers, ch))) {
      return al_at(cache, 2n);
    } else if ((mapp(headers) && (al_len(headers) === 1n))) {
      const ct = (headers.get("content-type") ?? null);
      if (stringp(ct)) {
        return ct;
      } else {
        return null;
      }
    } else {
      return null;
    }
  }

  /** Handle a response that missed the cached-response pointer hit in serve-keep-alive, conn-serve-exact, or conn-serve-memo. */
  // local
  /** @caps !io */
  function serveKeepAliveMiss<V>(fd: bigint, resp: ReadonlyMap<string, V>, headP: boolean, wrTmo: bigint, cache: WireCache): WireCache | null {
    if (((!mapp(resp)) || (!((resp.get(sym(":streamed")) ?? null) === null)))) {
      if (al_truthy(serveResponse(fd, resp, true, headP, wrTmo))) {
        return cache;
      } else {
        return null;
      }
    } else {
      return serveFreshKeepAlive(fd, resp, headP, wrTmo, cache);
    }
  }

  /**
   * Always run the handler. Reuse response framing when the handler returns the cached response object itself, or
   * when status, body and content-type objects match, and both requests agree on HEAD. Returns the next cache, or
   * nil to stop. Generic in the request type q for the reason given at serve-tcp-request; a missing field reads as
   * nil, so each is looked up once.
   */
  // local
  /** @caps (!io !actors !e) */
  function serveKeepAlive<V, Q>(fd: bigint, handler: ((a0: Q) => ReadonlyMap<string, V>), req: Q, headP: boolean, wrTmo: bigint, cache: WireCache): WireCache | null {
    const resp = handler(req);
    if ((al_eq(resp, al_at(cache, 7n)) && (!(resp === null)) && al_eq(headP, al_at(cache, 5n)))) {
      const __xar_t18_tmp697 = __acr_rt_tcp_write(fd, al_at(cache, 3n), wrTmo);
      if ((__xar_t18_tmp697 === null)) {
        return null;
      } else {
        const nw = __xar_t18_tmp697;
        if ((nw === al_at(cache, 4n))) {
          return cache;
        } else {
          return null;
        }
      }
    } else {
      return serveKeepAliveMiss(fd, resp, headP, wrTmo, cache);
    }
  }

  /** serve-keep-alive for a buffered response map that is not the cached response object. */
  // local
  /** @caps !io */
  function serveFreshKeepAlive<V>(fd: bigint, resp: ReadonlyMap<string, V>, headP: boolean, wrTmo: bigint, cache: WireCache): WireCache | null {
    const s0 = (resp.get(sym(":status")) ?? null);
    const status = ((al_truthy(fixnump(s0)) && (s0 >= 100n) && (s0 <= 999n)) ? s0 : 200n);
    const hdrs0 = (resp.get(sym(":headers")) ?? null);
    const b0 = (resp.get(sym(":body")) ?? null);
    const body0 = (stringp(b0) ? b0 : "");
    const ct = repeatContentType(hdrs0, cache);
    if (((!(ct === null)) &&
      (status === al_at(cache, 0n)) &&
      al_eq(body0, al_at(cache, 1n)) &&
      al_eq(ct, al_at(cache, 2n)) &&
      al_eq(headP, al_at(cache, 5n)))) {
      const __xar_t18_tmp697 = __acr_rt_tcp_write(fd, al_at(cache, 3n), wrTmo);
      if ((__xar_t18_tmp697 === null)) {
        return null;
      } else {
        const nw = __xar_t18_tmp697;
        if ((nw === al_at(cache, 4n))) {
          return cache;
        } else {
          return null;
        }
      }
    } else {
      const line = ((status === 200n) ? "HTTP/1.1 200 OK\r\n" : ((status === 404n) ? "HTTP/1.1 404 Not Found\r\n" : null));
      const typeLine = (((!(line === null)) && (!(ct === null))) ? canonicalContentTypeLine(ct) : null);
      if (((!(line === null)) && (!(typeLine === null)) && stringp(ct))) {
        const wire = formatSimpleResponse(
          line,
          typeLine,
          "connection: keep-alive\r\n\r\n",
          (al_truthy(headP) ? "" : body0),
          al_len(body0),
          null
        );
        if (al_truthy(writeHttpWire(fd, wire, wrTmo))) {
          return [
            ((status === 200n) ? 200n : 404n),
            body0,
            ct,
            wire,
            al_len(wire),
            headP,
            (mapp(hdrs0) ? coerceRespHdrs(hdrs0) : null),
            (al_truthy(normalizedRespP(resp)) ? asHttpResp(((0n === 1n) ? sym("resp") : resp)) : null)
          ];
        } else {
          return null;
        }
      } else if (al_truthy(serveResponse(fd, resp, true, headP, wrTmo))) {
        return cache;
      } else {
        return null;
      }
    }
  }

  /** Inline 7-byte SWAR visible non-space ASCII test [33..126]: proves both RFC 9112 non-CTL and zero OWS in one check. */
  // local
  function visNospWord7P(w: bigint): boolean {
    const high = 36170086419038336n;
    return (
      al_bool(((w & high) === 0n)) &&
      (
        al_bool(((al_wrap(((w | high) - 9325100404908321n)) & high) === high)) &&
        al_bool(((al_wrap((w + 282578800148737n)) & high) === 0n))
      )
    );
  }

  /** Inline 7-byte SWAR visible ASCII test [32..126] (private to acr_http for closed-world inlining in memo-extract-slow). */
  // local
  function visWord7P(w: bigint): boolean {
    const high = 36170086419038336n;
    return (
      al_bool(((w & high) === 0n)) &&
      (
        al_bool(((al_wrap(((w | high) - 9042521604759584n)) & high) === high)) &&
        al_bool(((al_wrap((w + 282578800148737n)) & high) === 0n))
      )
    );
  }

  /** Serve the first single-header-delta request after try-delta-step succeeds, then enter the unpacked memo loop. */
  // local
  /** @caps (!io !actors !e) */
  function connServeDeltaEnter<V, U, R>(fd: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), cfg: Httpcfg, remReqs: bigint, nwire: string, nreq: ReadonlyMap<string, U>, nhdrs: Httpheaders, memo: Deltamemo, headP: boolean, want: bigint, rdTmo: bigint, wrTmo: bigint, cache: WireCache, cwire: string, cwlen: bigint, cresp: R): string {
    const resp = handler(((0n === 1n) ? sym("req") : nreq));
    const wlen = al_len(nwire);
    const suflen = al_at(memo, 3n);
    const wel = al_wrap((wlen - suflen));
    const wtail7 = ((wel >= 7n) ? bytesU56At(nwire, al_wrap((wel - 7n))) : -1n);
    if (((!(cresp === null)) && al_eq(resp, cresp))) {
      const __xar_t18_tmp697 = __acr_rt_tcp_write(fd, cwire, wrTmo);
      if ((__xar_t18_tmp697 === null)) {
        return sym("done");
      } else {
        const nw = __xar_t18_tmp697;
        if ((nw === cwlen)) {
          return connServeMemo(fd, handler, cfg, al_wrap((remReqs - 1n)), nwire, wlen, wtail7, nreq, nhdrs, al_at(memo, 0n), al_at(memo, 1n), al_at(memo, 2n), suflen, al_at(memo, 4n), headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
        } else {
          return sym("done");
        }
      }
    } else {
      const __xar_t18_tmp697 = serveKeepAliveMiss(fd, resp, headP, wrTmo, cache);
      if ((__xar_t18_tmp697 === null)) {
        return sym("done");
      } else {
        const nc = __xar_t18_tmp697;
        return connServeMemo(fd, handler, cfg, al_wrap((remReqs - 1n)), nwire, wlen, wtail7, nreq, nhdrs, al_at(memo, 0n), al_at(memo, 1n), al_at(memo, 2n), suflen, al_at(memo, 4n), headP, want, rdTmo, wrTmo, nc, al_at(nc, 3n), al_at(nc, 4n), (al_eq(headP, al_at(nc, 5n)) ? al_at(nc, 7n) : null));
      }
    }
  }

  /** Cold fallback for conn-serve-memo when the inline 7-byte SWAR fast path sees OWS, obs-text, long values or CTLs. */
  // local
  function memoExtractSlow(chunk: string, vlo0: bigint, nel: bigint): string | null {
    const vl = al_wrap((nel - vlo0));
    if ((!(al_truthy(((vl <= 0n) ? true : (((vl >= 8n) && (vl <= 14n)) ? (
      (al_truthy(visWord7P(bytesU56At(chunk, vlo0))) &&
        al_truthy(visWord7P(bytesU56At(chunk, al_wrap((nel - 7n))))))
        ? true
        : httpNoCtlP(chunk, vlo0, nel)
    ) : (((vl <= 7n) && (nel >= 7n) && al_truthy(visWord7P(bytesU56At(chunk, al_wrap((nel - 7n)))))) ? true : httpNoCtlP(chunk, vlo0, nel)))))))) {
      return null;
    } else {
      const v1 = al_wrap((vlo0 + 1n));
      const vlo = (
        ((vlo0 < nel) && (al_at(chunk, vlo0) <= 32n))
          ? (
            ((al_at(chunk, vlo0) === 32n) && (v1 < nel) && (al_at(chunk, v1) > 32n))
              ? v1
              : httpTrimLeft(chunk, vlo0, nel)
          )
          : vlo0
      );
      const vhi = (
        ((nel > vlo) && (al_at(chunk, al_wrap((nel - 1n))) <= 32n))
          ? httpTrimRight(chunk, vlo, nel)
          : nel
      );
      if ((vlo < vhi)) {
        return al_sub(chunk, vlo, vhi);
      } else {
        return "";
      }
    }
  }

  /**
   * Unpacked direct keep-alive loop for single-header-delta GET/HEAD requests; runs handlers outside any arena so
   * large FBIP vectors keep in-place updates and fresh dynamic responses never trigger old-gen arena evacuation.
   */
  // local
  /** @caps (!io !actors !e) */
  function connServeMemo<V, U, R>(fd: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), cfg: Httpcfg, remReqs: bigint, wire: string, wlen: bigint, wtail7: bigint, req: ReadonlyMap<string, U>, hdrs: Httpheaders, pre: string, suf: string, vlo0: bigint, suflen: bigint, key: string, headP: boolean, want: bigint, rdTmo: bigint, wrTmo: bigint, cache: WireCache, cwire: string, cwlen: bigint, cresp: R): string {
    const chunk = __acr_rt_tcp_read(fd, want, rdTmo);
    if ((!stringp(chunk))) {
      return sym("timeout");
    } else {
      const cn = al_len(chunk);
      const nel = al_wrap((cn - suflen));
      if ((cn === 0n)) {
        return sym("eof");
      } else if ((remReqs <= 1n)) {
        return connServeLoop(fd, chunk, 0n, handler, cfg, remReqs, cache, makePrevReq(((0n === 1n) ? sym("req") : req), wire));
      } else if (((cn > 256n) ||
        (nel < vlo0) ||
        (!(al_truthy(stringEqAt(chunk, nel, suf)))) ||
        (!(al_truthy(stringEqAt(chunk, 0n, pre)))))) {
        const [st, nreq, nhdrs, nmemo]: [bigint, ReadonlyMap<string, U>, Httpheaders, Deltamemo | null] = tryDeltaStep(chunk, wire, req, hdrs, key);
        if (((st === 2n) && (!(nmemo === null)))) {
          return connServeDeltaEnter(fd, handler, cfg, remReqs, chunk, nreq, nhdrs, nmemo, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
        } else {
          return connServeLoop(fd, chunk, 0n, handler, cfg, remReqs, cache, makePrevReq(((0n === 1n) ? sym("req") : req), wire));
        }
      } else {
        const hasT7 = al_bool((nel >= 7n));
        const tail7 = (al_truthy(hasT7) ? bytesU56At(chunk, al_wrap((nel - 7n))) : -1n);
        const sameVal = (
          (cn === wlen)
            ? (
              (vlo0 === nel)
                ? true
                : (
                  al_truthy((
                    (al_truthy(hasT7) && (wtail7 >= 0n))
                      ? al_bool((tail7 === wtail7))
                      : al_bool((al_at(chunk, al_wrap((nel - 1n))) === al_at(wire, al_wrap((nel - 1n)))))
                  ))
                    ? al_bool((httpCommonPrefixLen(chunk, wire, vlo0, nel) === nel))
                    : null
                )
            )
            : null
        );
        if (al_truthy(sameVal)) {
          const resp = handler(((0n === 1n) ? sym("req") : req));
          if (((!(cresp === null)) && al_eq(resp, cresp))) {
            const __xar_t18_tmp697 = __acr_rt_tcp_write(fd, cwire, wrTmo);
            if ((__xar_t18_tmp697 === null)) {
              return sym("done");
            } else {
              const nw = __xar_t18_tmp697;
              if ((nw === cwlen)) {
                return connServeMemo(fd, handler, cfg, al_wrap((remReqs - 1n)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
              } else {
                return sym("done");
              }
            }
          } else {
            const __xar_t18_tmp697 = serveKeepAliveMiss(fd, resp, headP, wrTmo, cache);
            if ((__xar_t18_tmp697 === null)) {
              return sym("done");
            } else {
              const nc = __xar_t18_tmp697;
              return connServeMemo(fd, handler, cfg, al_wrap((remReqs - 1n)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, headP, want, rdTmo, wrTmo, nc, al_at(nc, 3n), al_at(nc, 4n), (al_eq(headP, al_at(nc, 5n)) ? al_at(nc, 7n) : null));
            }
          }
        } else {
          const vl = al_wrap((nel - vlo0));
          const val = (((vl >= 8n) &&
            (vl <= 14n) &&
            al_truthy(hasT7) &&
            al_truthy(visNospWord7P(bytesU56At(chunk, vlo0))) &&
            al_truthy(visNospWord7P(tail7))) ? al_sub(chunk, vlo0, nel) : (((vl > 0n) && (vl <= 7n) && al_truthy(hasT7) && al_truthy(visNospWord7P(tail7))) ? al_sub(chunk, vlo0, nel) : memoExtractSlow(chunk, vlo0, nel)));
          if ((val === null)) {
            const [st, nreq, nhdrs, nmemo]: [bigint, ReadonlyMap<string, U>, Httpheaders, Deltamemo | null] = tryDeltaStep(chunk, wire, req, hdrs, key);
            if (((st === 2n) && (!(nmemo === null)))) {
              return connServeDeltaEnter(fd, handler, cfg, remReqs, chunk, nreq, nhdrs, nmemo, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
            } else {
              return connServeLoop(fd, chunk, 0n, handler, cfg, remReqs, cache, makePrevReq(((0n === 1n) ? sym("req") : req), wire));
            }
          } else {
            const nhdrs = mapPut(hdrs, key, val);
            const nreq = mapPut(req, sym(":headers"), ((0n === 1n) ? (req.get(sym(":headers")) ?? null) : nhdrs));
            const resp = handler(((0n === 1n) ? sym("req") : nreq));
            if (((!(cresp === null)) && al_eq(resp, cresp))) {
              const __xar_t18_tmp697 = __acr_rt_tcp_write(fd, cwire, wrTmo);
              if ((__xar_t18_tmp697 === null)) {
                return sym("done");
              } else {
                const nw = __xar_t18_tmp697;
                if ((nw === cwlen)) {
                  return connServeMemo(fd, handler, cfg, al_wrap((remReqs - 1n)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
                } else {
                  return sym("done");
                }
              }
            } else {
              const __xar_t18_tmp697 = serveKeepAliveMiss(fd, resp, headP, wrTmo, cache);
              if ((__xar_t18_tmp697 === null)) {
                return sym("done");
              } else {
                const nc = __xar_t18_tmp697;
                return connServeMemo(fd, handler, cfg, al_wrap((remReqs - 1n)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, headP, want, rdTmo, wrTmo, nc, al_at(nc, 3n), al_at(nc, 4n), (al_eq(headP, al_at(nc, 5n)) ? al_at(nc, 7n) : null));
              }
            }
          }
        }
      }
    }
  }

  /**
   * Direct keep-alive loop for byte-identical GET/HEAD requests; promotes to conn-serve-memo on a single non-framing
   * header delta, or falls back to conn-serve-loop on any other frame without opening an arena around user handlers.
   */
  // local
  /** @caps (!io !actors !e) */
  function connServeExact<V, U, R>(fd: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), cfg: Httpcfg, remReqs: bigint, wire: string, wlen: bigint, req: ReadonlyMap<string, U>, hdrs: Httpheaders, headP: boolean, want: bigint, rdTmo: bigint, wrTmo: bigint, cache: WireCache, cwire: string, cwlen: bigint, cresp: R): string {
    const chunk = __acr_rt_tcp_read(fd, want, rdTmo);
    if ((!stringp(chunk))) {
      return sym("timeout");
    } else {
      const cn = al_len(chunk);
      if ((cn === 0n)) {
        return sym("eof");
      } else if ((remReqs <= 1n)) {
        return connServeLoop(fd, chunk, 0n, handler, cfg, remReqs, cache, makePrevReq(((0n === 1n) ? sym("req") : req), wire));
      } else if (((!(cn === wlen)) || (!(al_truthy(stringEqAt(chunk, 0n, wire)))))) {
        const [st, nreq, nhdrs, nmemo]: [bigint, ReadonlyMap<string, U>, Httpheaders, Deltamemo | null] = tryDeltaStep(chunk, wire, req, hdrs, "");
        if (((st === 2n) && (!(nmemo === null)))) {
          return connServeDeltaEnter(fd, handler, cfg, remReqs, chunk, nreq, nhdrs, nmemo, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
        } else {
          return connServeLoop(fd, chunk, 0n, handler, cfg, remReqs, cache, makePrevReq(((0n === 1n) ? sym("req") : req), wire));
        }
      } else {
        const resp = handler(((0n === 1n) ? sym("req") : req));
        if (((!(cresp === null)) && al_eq(resp, cresp))) {
          const __xar_t18_tmp697 = __acr_rt_tcp_write(fd, cwire, wrTmo);
          if ((__xar_t18_tmp697 === null)) {
            return sym("done");
          } else {
            const nw = __xar_t18_tmp697;
            if ((nw === cwlen)) {
              return connServeExact(fd, handler, cfg, al_wrap((remReqs - 1n)), wire, wlen, req, hdrs, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
            } else {
              return sym("done");
            }
          }
        } else {
          const __xar_t18_tmp697 = serveKeepAliveMiss(fd, resp, headP, wrTmo, cache);
          if ((__xar_t18_tmp697 === null)) {
            return sym("done");
          } else {
            const nc = __xar_t18_tmp697;
            return connServeExact(fd, handler, cfg, al_wrap((remReqs - 1n)), wire, wlen, req, hdrs, headP, want, rdTmo, wrTmo, nc, al_at(nc, 3n), al_at(nc, 4n), (al_eq(headP, al_at(nc, 5n)) ? al_at(nc, 7n) : null));
          }
        }
      }
    }
  }

  /**
   * Serves sequential requests, retaining an unread pipeline suffix via its cursor. prev is the previous parse
   * on the connection, the template of the next request record (no-prev-req before the first).
   */
  // local
  /** @caps (!io !actors !e) */
  function connServeLoop<V>(fd: bigint, buf: string, start: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), cfg: Httpcfg, remReqs: bigint, cache: WireCache, prev: Tcpreq): string {
    if ((remReqs <= 0n)) {
      return sym("max-requests");
    } else {
      const __xar_t18_tmp697 = cfg;
      const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
      const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":read-timeout-ms")) ?? null) : null);
      const __xar_t18_tmp700 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":read-timeout-ms")) : true)
          : null
      );
      const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
      const __xar_t18_tmp702 = (
        al_truthy(__xar_t18_tmp701)
          ? ((__xar_t18_tmp697).get(sym(":write-timeout-ms")) ?? null)
          : null
      );
      const __xar_t18_tmp703 = (
        al_truthy(__xar_t18_tmp701)
          ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":write-timeout-ms")) : true)
          : null
      );
      const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
      const __xar_t18_tmp705 = (
        al_truthy(__xar_t18_tmp704)
          ? ((__xar_t18_tmp697).get(sym(":max-header-bytes")) ?? null)
          : null
      );
      const __xar_t18_tmp706 = (
        al_truthy(__xar_t18_tmp704)
          ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":max-header-bytes")) : true)
          : null
      );
      const __xar_t18_tmp707 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp706 : null);
      const __xar_t18_tmp708 = (al_truthy(__xar_t18_tmp707) ? ((__xar_t18_tmp697).get(sym(":max-body-bytes")) ?? null) : null);
      const __xar_t18_tmp709 = (
        al_truthy(__xar_t18_tmp707)
          ? ((__xar_t18_tmp708 === null) ? (__xar_t18_tmp697).has(sym(":max-body-bytes")) : true)
          : null
      );
      if ((al_truthy(__xar_t18_tmp707) && al_truthy(__xar_t18_tmp709))) {
        const rdTmo = __xar_t18_tmp699;
        const wrTmo = __xar_t18_tmp702;
        const maxHdr = __xar_t18_tmp705;
        const maxBody = __xar_t18_tmp708;
        const rr = readHttpRequestFrom(fd, buf, start, rdTmo, maxHdr, maxBody, wrTmo, prev);
        const req0 = al_at(rr, 2n);
        if (((!(al_eq(al_at(rr, 0n), sym("ok")))) || (req0 === null))) {
          const tag = al_at(rr, 0n);
          if (al_eq(tag, sym("too-large"))) {
            writeHttpResponse(fd, acrHttpText(431n, "Request Header Fields Too Large"), null, wrTmo, null);
          } else if (al_eq(tag, sym("body-too-large"))) {
            writeHttpResponse(fd, acrHttpText(413n, "Content Too Large"), null, wrTmo, null);
          } else if (al_eq(tag, sym("bad-request"))) {
            writeHttpResponse(fd, acrHttpText(400n, "Bad Request"), null, wrTmo, null);
          } else {
            null;
          }
          return tag;
        } else {
          const __xar_t18_tmp697_2 = req0;
          const __xar_t18_tmp698_2 = (__xar_t18_tmp697_2 instanceof Map);
          const __xar_t18_tmp699_2 = (al_truthy(__xar_t18_tmp698_2) ? ((__xar_t18_tmp697_2).get(sym(":keep-alive")) ?? null) : null);
          const __xar_t18_tmp700_2 = (
            al_truthy(__xar_t18_tmp698_2)
              ? ((__xar_t18_tmp699_2 === null) ? (__xar_t18_tmp697_2).has(sym(":keep-alive")) : true)
              : null
          );
          const __xar_t18_tmp701_2 = (al_truthy(__xar_t18_tmp698_2) ? __xar_t18_tmp700_2 : null);
          const __xar_t18_tmp702_2 = (al_truthy(__xar_t18_tmp701_2) ? ((__xar_t18_tmp697_2).get(sym(":method")) ?? null) : null);
          const __xar_t18_tmp703_2 = (
            al_truthy(__xar_t18_tmp701_2)
              ? ((__xar_t18_tmp702_2 === null) ? (__xar_t18_tmp697_2).has(sym(":method")) : true)
              : null
          );
          const __xar_t18_tmp704_2 = (al_truthy(__xar_t18_tmp701_2) ? __xar_t18_tmp703_2 : null);
          const __xar_t18_tmp705_2 = (al_truthy(__xar_t18_tmp704_2) ? ((__xar_t18_tmp697_2).get(sym(":headers")) ?? null) : null);
          const __xar_t18_tmp706_2 = (
            al_truthy(__xar_t18_tmp704_2)
              ? ((__xar_t18_tmp705_2 === null) ? (__xar_t18_tmp697_2).has(sym(":headers")) : true)
              : null
          );
          if ((al_truthy(__xar_t18_tmp704_2) && al_truthy(__xar_t18_tmp706_2))) {
            const reqKa = __xar_t18_tmp699_2;
            const method = __xar_t18_tmp702_2;
            const hdrs = __xar_t18_tmp705_2;
            const nextBuf = al_at(rr, 3n);
            const nextStart = al_at(rr, 4n);
            const ka = (al_truthy(reqKa) ? al_bool((remReqs > 1n)) : null);
            const req = (al_eq(reqKa, ka) ? req0 : mapPut(req0, sym(":keep-alive"), ka));
            const headP = al_equal(method, "HEAD");
            if ((!al_truthy(ka))) {
              serveTcpRequest(fd, handler, req, null, headP, wrTmo);
              return sym("done");
            } else {
              const __xar_t18_tmp697_3 = serveKeepAlive(fd, handler, req, headP, wrTmo, cache);
              if ((__xar_t18_tmp697_3 === null)) {
                return sym("done");
              } else {
                const next = __xar_t18_tmp697_3;
                if (al_truthy(al_at(rr, 5n))) {
                  const lim = al_wrap((maxHdr + 4n));
                  return connServeExact(fd, handler, cfg, al_wrap((remReqs - 1n)), nextBuf, al_len(nextBuf), req, hdrs, headP, ((lim < 4096n) ? lim : 4096n), rdTmo, wrTmo, next, al_at(next, 3n), al_at(next, 4n), (al_eq(headP, al_at(next, 5n)) ? al_at(next, 7n) : null));
                } else {
                  return connServeLoop(fd, nextBuf, nextStart, handler, cfg, al_wrap((remReqs - 1n)), next, rr);
                }
              }
            }
          } else {
            throw new Error("Match failure");
          }
        }
      } else {
        throw new Error("Match failure");
      }
    }
  }

  /**
   * RFC 9112 9.6: closing a socket that still holds unread input makes the kernel reset the connection, which drops
   * response bytes still queued for the client. Wait up to first-ms for input (0 only takes what is pending); once
   * some arrives, discard input until the client closes or goes quiet for 100 ms (1 s at most) so the caller's close
   * is graceful. Returns nil only when that budget ran out.
   */
  // local
  /** @caps !io */
  function lingerDrain(fd: bigint, firstMs: bigint): boolean {
    const first = net.acrTcpReadOpt(fd, 65536n, firstMs);
    if (((first === null) || (al_len(first) === 0n))) {
      return true;
    } else {
      return lingerDrainLoop(fd, al_wrap((sysTimeNs() + 1000000000n)));
    }
  }

  /** Discard input in 64 KiB reads until EOF, an error, a 100 ms lull or deadline-ns. */
  // local
  /** @caps !io */
  function lingerDrainLoop(fd: bigint, deadlineNs: bigint): boolean {
    const leftMs = al_wrap(al_div(al_wrap((deadlineNs - sysTimeNs())), 1000000n));
    if ((leftMs <= 0n)) {
      return null;
    } else {
      const chunk = net.acrTcpReadOpt(fd, 65536n, ((leftMs < 100n) ? leftMs : 100n));
      if (((chunk === null) || (al_len(chunk) === 0n))) {
        return true;
      } else {
        return lingerDrainLoop(fd, deadlineNs);
      }
    }
  }

  /**
   * Per-connection green actor: serves requests, closes fd cleanly (lingering briefly on early error rejections
   * per RFC 9112 9.6 so in-flight client writes do not provoke a TCP RST that drops the 400/413/431 response),
   * and notifies reaper before exiting.
   */
  // local
  /** @caps (!io !actors !e) */
  function connActor<V>(fd: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), cfg: Httpcfg, reaper: Pid<HttpReaperMsg>): string {
    {
      const tag = connServeLoop(fd, "", 0n, handler, cfg, (cfg.get(sym(":max-keep-alive-requests")) ?? null), emptyWireCache(), noPrevReq());
      if ((al_eq(tag, sym("eof")) || al_eq(tag, sym("eof-partial")))) {
        null;
      } else if ((al_eq(tag, sym("too-large")) ||
        al_eq(tag, sym("body-too-large")) ||
        al_eq(tag, sym("bad-request")))) {
        lingerDrain(fd, 20n);
      } else {
        lingerDrain(fd, 0n);
      }
    }
    net.acrTcpClose(fd);
    send(reaper, cons(sym("closed"), cons(self(), null)));
    return sym("ok");
  }

  /** Close every active connection socket (when fd >= 0) and forcefully kill its actor during server shutdown. */
  // local
  /** @caps (!io !actors) */
  function reaperKillAll<M>(active: ReadonlyMap<Pid<M>, bigint>, pids: readonly Pid<M>[]): boolean {
    if ((pids === null)) {
      return true;
    } else {
      const cpid = head(pids);
      const cfd = (active.get(cpid) ?? null);
      if ((cfd >= 0n)) {
        net.acrTcpClose(cfd);
      }
      sup.exitActor(cpid, sym("kill"));
      return reaperKillAll(active, tail(pids));
    }
  }

  /** Wait for 'down from every killed plain-HTTP connection actor (or deadline), closing any late accepted sockets. */
  // local
  /** @caps (!io !actors) */
  function reaperAwaitDowns(active: ReadonlyMap<Pid<HttpConnMsg>, bigint>, deadlineNs: bigint): boolean {
    if ((al_len(active) === 0n)) {
      return true;
    } else {
      const remMs = al_div((deadlineNs - sysTimeNs()), 1000000n);
      if ((remMs <= 0n)) {
        return null;
      } else {
        const __xar_t18_tmp697 = recvTimeout(remMs);
        if ((__xar_t18_tmp697 === null)) {
          return null;
        } else {
          const got = __xar_t18_tmp697;
          const msg = tail(got);
          if ((pairp(msg) && al_eq(head(msg), sym("down")))) {
            const cpid = nth(1n, msg);
            return reaperAwaitDowns(((al_truthy(pidp(cpid)) && active.has(cpid)) ? mapDel(active, cpid) : active), deadlineNs);
          } else if ((numberp(msg) && (!f64p(msg)))) {
            net.acrTcpClose(msg);
            return reaperAwaitDowns(active, deadlineNs);
          } else if ((pairp(msg) && al_eq(head(msg), sym("accept")))) {
            net.acrTcpClose(nth(1n, msg));
            return reaperAwaitDowns(active, deadlineNs);
          } else {
            return reaperAwaitDowns(active, deadlineNs);
          }
        }
      }
    }
  }

  /**
   * Ends a reaper drain: in their original order, every request set aside while draining is re-queued, except
   * that a concurrent stop's own drain request is answered at once (this drain has just covered it).
   */
  // local
  /** @caps !actors */
  function reaperDrainFinish<H>(held: readonly H[]): boolean {
    if ((held === null)) {
      return true;
    } else {
      const msg = ((0n === 1n) ? sym("held") : head(held));
      if ((pairp(msg) && al_eq(head(msg), sym("drain")))) {
        send(nth(2n, msg), [sym("reaper-drained"), self()]);
      } else {
        send(self(), msg);
      }
      return reaperDrainFinish(tail(held));
    }
  }

  /**
   * Stop-time drain of a plain or HTTPS reaper (acr-http-stop): until pending distinct acceptors have reported
   * 'drained (each after handing over its last accepted fd; acked lists them, so a repeated report never counts
   * twice) or deadline-ns passes, every accepted socket still arriving is closed instead of served, and connection
   * exits are tracked as usual. Other requests are set aside for reaper-drain-finish.
   * Returns the updated active map.
   */
  // local
  /** @caps (!io !actors) */
  function reaperDrain<M, A, H>(active: ReadonlyMap<Pid<M>, bigint>, pending: bigint, acked: readonly A[], deadlineNs: bigint, held: readonly H[]): ReadonlyMap<Pid<M>, bigint> {
    const remMs = al_div((deadlineNs - sysTimeNs()), 1000000n);
    if (((pending <= 0n) || (remMs <= 0n))) {
      reaperDrainFinish(reverse(held));
      return active;
    } else {
      const got = recvTimeout(remMs);
      if ((got === null)) {
        reaperDrainFinish(reverse(held));
        return active;
      } else {
        const msg = tail(got);
        if ((numberp(msg) && (!f64p(msg)))) {
          net.acrTcpClose(msg);
          return reaperDrain(active, pending, acked, deadlineNs, held);
        } else if ((pairp(msg) && (al_eq(head(msg), sym("accept")) || al_eq(head(msg), sym("accept-fd"))))) {
          net.acrTcpClose(nth(1n, msg));
          return reaperDrain(active, pending, acked, deadlineNs, held);
        } else if ((pairp(msg) && al_eq(head(msg), sym("drained")))) {
          const from = nth(1n, msg);
          if (al_truthy(member(from, acked))) {
            return reaperDrain(active, pending, acked, deadlineNs, held);
          } else {
            return reaperDrain(active, al_wrap((pending - 1n)), cons(from, acked), deadlineNs, held);
          }
        } else if ((pairp(msg) && al_eq(head(msg), sym("closed")))) {
          const cpid = nth(1n, msg);
          return reaperDrain((active.has(cpid) ? mapDel(active, cpid) : active), pending, acked, deadlineNs, held);
        } else if ((pairp(msg) && al_eq(head(msg), sym("down")))) {
          const cpid = nth(1n, msg);
          if (active.has(cpid)) {
            const cfd = (active.get(cpid) ?? null);
            if (((!(al_eq(nth(2n, msg), sym("normal")))) && (cfd >= 0n))) {
              net.acrTcpClose(cfd);
            }
            return reaperDrain(mapDel(active, cpid), pending, acked, deadlineNs, held);
          } else {
            return reaperDrain(active, pending, acked, deadlineNs, held);
          }
        } else {
          return reaperDrain(active, pending, acked, deadlineNs, cons(msg, held));
        }
      }
    }
  }

  /** Waits for the acceptor drain only once per reaper. */
  // local
  /** @caps (!io !actors) */
  function reaperStartDrain(active: ReadonlyMap<Pid<HttpConnMsg>, bigint>, n: bigint, drained: boolean): ReadonlyMap<Pid<HttpConnMsg>, bigint> {
    if (al_truthy(drained)) {
      return active;
    } else {
      return reaperDrain(active, n, null, (sysTimeNs() + 3000000000n), null);
    }
  }

  /** Spawns connection actors and closes their sockets if they crash. */
  // local
  /** @caps (!io !actors !e) */
  function connReaperLoop<V>(handler: ((a0: HttpReq) => ReadonlyMap<string, V>), cfg: Httpcfg, reaperSelf: Pid<HttpReaperMsg>, active: ReadonlyMap<Pid<HttpConnMsg>, bigint>, drained: boolean): string {
    const msg = recv();
    if (((numberp(msg) && (!f64p(msg))) || (pairp(msg) && al_eq(head(msg), sym("accept"))))) {
      const cfd = (pairp(msg) ? nth(1n, msg) : msg);
      if (al_truthy(drained)) {
        net.acrTcpClose(cfd);
        return connReaperLoop(handler, cfg, reaperSelf, active, true);
      } else {
        const cpid = spawn(
          (() => {
            return connActor(cfd, handler, cfg, reaperSelf);
          }),
          null
        );
        monitor(cpid);
        return connReaperLoop(handler, cfg, reaperSelf, mapPut(active, cpid, cfd), null);
      }
    } else if ((pairp(msg) && al_eq(head(msg), sym("closed")))) {
      const cpid = nth(1n, msg);
      const nextActive = (active.has(cpid) ? mapDel(active, cpid) : active);
      return connReaperLoop(handler, cfg, reaperSelf, nextActive, drained);
    } else if ((pairp(msg) && al_eq(head(msg), sym("down")))) {
      const cpid = nth(1n, msg);
      const reason = nth(2n, msg);
      if (active.has(cpid)) {
        if ((!(al_eq(reason, sym("normal"))))) {
          net.acrTcpClose((active.get(cpid) ?? null));
        }
        return connReaperLoop(handler, cfg, reaperSelf, mapDel(active, cpid), drained);
      } else {
        return connReaperLoop(handler, cfg, reaperSelf, active, drained);
      }
    } else if ((pairp(msg) && al_eq(head(msg), sym("drain")))) {
      const next = reaperStartDrain(active, nth(1n, msg), drained);
      send(nth(2n, msg), [sym("reaper-drained"), reaperSelf]);
      return connReaperLoop(handler, cfg, reaperSelf, next, true);
    } else if ((pairp(msg) && al_eq(head(msg), sym("stop")))) {
      reaperKillAll(active, mapKeys(active));
      reaperAwaitDowns(active, (sysTimeNs() + 2000000000n));
      send(nth(1n, msg), [sym("reaper-stopped"), reaperSelf]);
      return sym("stopped");
    } else {
      return connReaperLoop(handler, cfg, reaperSelf, active, drained);
    }
  }

  /**
   * True once listener handle lfd has been closed (acr-http-stop closes every listener before its acceptors drain).
   * A zero-byte read only borrows the handle, never touching the socket: "" while it is open, nil once closed.
   */
  // local
  /** @caps !io */
  function listenerClosedP(lfd: bigint): boolean {
    return al_bool((net.acrTcpReadOpt(lfd, 0n, 0n) === null));
  }

  /** A drained acceptor holds no socket and only waits for the supervisor to terminate it. */
  // local
  /** @caps !actors */
  function acceptorPark(): string {
    const _m = recv();
    return acceptorPark();
  }

  /**
   * Supervised TCP accept loop forwarding each accepted client fd to the connection reaper. It drains on its own
   * once its listener is closed: every fd it accepted has then been handed over, so it reports (drained self) to
   * the reaper behind its last fd and parks, and the supervisor's stop never kills it while it holds a socket.
   */
  // local
  /** @caps (!io !actors) */
  function acceptLoopActor(lfd: bigint, reaper: Pid<HttpReaperMsg>, pollMs: bigint): string {
    const __xar_t18_tmp697 = net.acrTcpAcceptOpt(lfd, pollMs);
    if ((__xar_t18_tmp697 === null)) {
      if (al_truthy(listenerClosedP(lfd))) {
        send(reaper, cons(sym("drained"), cons(self(), null)));
        return acceptorPark();
      } else {
        return acceptLoopActor(lfd, reaper, pollMs);
      }
    } else {
      const cfd = __xar_t18_tmp697;
      send(reaper, cfd);
      return acceptLoopActor(lfd, reaper, pollMs);
    }
  }

  /** Closes every listener acquired by this server, including partial groups on bind failure. */
  // local
  /** @caps !io */
  function closeHttpListeners(listeners: readonly bigint[]): boolean {
    if ((listeners === null)) {
      return true;
    } else {
      net.acrTcpClose(head(listeners));
      return closeHttpListeners(tail(listeners));
    }
  }

  /** Binds the rest of a reuseport group to the first socket's address and actual port. */
  // local
  /** @caps !io */
  function bindHttpListeners(port: bigint, remaining: bigint, listeners: readonly bigint[]): readonly bigint[] {
    if ((remaining <= 0n)) {
      return reverse(listeners);
    } else {
      const __xar_t18_tmp697 = net.acrTcpListenReuseportOpt(port);
      if ((__xar_t18_tmp697 === null)) {
        closeHttpListeners(listeners);
        return null;
      } else {
        const lp = __xar_t18_tmp697;
        return bindHttpListeners(port, al_wrap((remaining - 1n)), cons(head(lp), listeners));
      }
    }
  }

  /** Repeats a shared listener for concurrent accept actors without binding the port again. */
  // local
  function httpSharedListeners(fd: bigint, n: bigint): readonly bigint[] {
    if ((n <= 0n)) {
      return null;
    } else {
      return cons(fd, httpSharedListeners(fd, al_wrap((n - 1n))));
    }
  }

  /**
   * Builds supervisor specs for all listeners so shutdown covers the entire group; each listener child gets a
   * distinct id (http-listener-<i>) because the supervisor rejects duplicate child ids.
   * Each spec carries the listener's accept-actor thunk, so the supervisor starts it statically.
   */
  // local
  /** @caps (!io !actors !e) @ensures al_truthy(sup.childspec(sym, sym, Bange)) */
  function httpListenerSpecs(listeners: readonly bigint[], reaper: Pid<HttpReaperMsg>, pollMs: bigint, idx: bigint): readonly unknown[] {
    if ((listeners === null)) {
      return null;
    } else {
      return cons(
        sup.acrChildSpec(
          stringToSymbol(("http-listener-" + al_str(idx))),
          (() => {
            return acceptLoopActor(head(listeners), reaper, pollMs);
          })
        ),
        httpListenerSpecs(tail(listeners), reaper, pollMs, al_wrap((idx + 1n)))
      );
    }
  }

  /** Build an HttpCfg record from optional startup options. */
  // local
  function buildHttpCfg(opts: HttpStartOpts | null): Httpcfg {
    const __xar_t18_tmp697 = opts;
    if ((__xar_t18_tmp697 === null)) {
      return new Map<any, any>([
        [sym(":read-timeout-ms"), 15000n],
        [sym(":write-timeout-ms"), 15000n],
        [sym(":max-header-bytes"), 65536n],
        [sym(":max-body-bytes"), 16777216n],
        [sym(":max-keep-alive-requests"), 1000n]
      ]);
    } else {
      const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
      const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":read-timeout-ms")) ?? null) : null);
      const __xar_t18_tmp700 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":read-timeout-ms")) : true)
          : null
      );
      const __xar_t18_tmp701 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp697).get(sym(":write-timeout-ms")) ?? null)
          : null
      );
      const __xar_t18_tmp702 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp701 === null) ? (__xar_t18_tmp697).has(sym(":write-timeout-ms")) : true)
          : null
      );
      const __xar_t18_tmp703 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp697).get(sym(":max-header-bytes")) ?? null)
          : null
      );
      const __xar_t18_tmp704 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp703 === null) ? (__xar_t18_tmp697).has(sym(":max-header-bytes")) : true)
          : null
      );
      const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":max-body-bytes")) ?? null) : null);
      const __xar_t18_tmp706 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":max-body-bytes")) : true)
          : null
      );
      const __xar_t18_tmp707 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp697).get(sym(":max-keep-alive-requests")) ?? null)
          : null
      );
      const __xar_t18_tmp708 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp707 === null) ? (__xar_t18_tmp697).has(sym(":max-keep-alive-requests")) : true)
          : null
      );
      if (al_truthy(__xar_t18_tmp698)) {
        const __xar_t18_tmp709 = (al_truthy(__xar_t18_tmp700) ? __xar_t18_tmp699 : 15000n);
        const __xar_t18_tmp710 = (al_truthy(__xar_t18_tmp702) ? __xar_t18_tmp701 : 15000n);
        const __xar_t18_tmp711 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp703 : 65536n);
        const __xar_t18_tmp712 = (al_truthy(__xar_t18_tmp706) ? __xar_t18_tmp705 : 16777216n);
        const __xar_t18_tmp713 = (al_truthy(__xar_t18_tmp708) ? __xar_t18_tmp707 : 1000n);
        const rd = __xar_t18_tmp709;
        const wr = __xar_t18_tmp710;
        const mh = __xar_t18_tmp711;
        const mb = __xar_t18_tmp712;
        const mk = __xar_t18_tmp713;
        return new Map<any, any>([
          [sym(":read-timeout-ms"), rd],
          [sym(":write-timeout-ms"), wr],
          [sym(":max-header-bytes"), mh],
          [sym(":max-body-bytes"), mb],
          [sym(":max-keep-alive-requests"), mk]
        ]);
      } else {
        throw new Error("Match failure");
      }
    }
  }

  /** Acquires all listeners before starting actors, returning nil if any bind fails. */
  // local
  /** @caps (!io !actors !e) */
  function httpStartImpl<V>(port: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), opts: HttpStartOpts | null, n: bigint, reuseport: boolean): HttpServerHandle | null {
    const __xar_t18_tmp697 = (al_truthy(reuseport) ? net.acrTcpListenReuseportOpt(port) : net.acrTcpListenOpt(port));
    if ((__xar_t18_tmp697 === null)) {
      return null;
    } else {
      const lp = __xar_t18_tmp697;
      const lfd = head(lp);
      const boundPort = tail(lp);
      const listeners = (
        al_truthy(reuseport)
          ? bindHttpListeners(((port < 0n) ? al_wrap((0n - boundPort)) : boundPort), al_wrap((n - 1n)), [lfd])
          : [lfd]
      );
      const acceptListeners = (al_truthy(reuseport) ? listeners : httpSharedListeners(lfd, n));
      if ((listeners === null)) {
        return null;
      } else {
        const cfg = buildHttpCfg(opts);
        const pollMs = (() => {
          const __xar_t18_tmp697_2 = opts;
          const __xar_t18_tmp698 = (__xar_t18_tmp697_2 instanceof Map);
          const __xar_t18_tmp699 = (
            al_truthy(__xar_t18_tmp698)
              ? ((__xar_t18_tmp697_2).get(sym(":accept-poll-ms")) ?? null)
              : null
          );
          const __xar_t18_tmp700 = (
            al_truthy(__xar_t18_tmp698)
              ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697_2).has(sym(":accept-poll-ms")) : true)
              : null
          );
          if (al_truthy(__xar_t18_tmp698)) {
            const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp700) ? __xar_t18_tmp699 : 200n);
            const p = __xar_t18_tmp701;
            return p;
          } else {
            return 200n;
          }
        })();
        const reaper: Pid<HttpReaperMsg> = spawn(
          (() => {
            return connReaperLoop(handler, cfg, self(), new Map(), null);
          }),
          null
        );
        const specs = httpListenerSpecs(acceptListeners, reaper, pollMs, 0n);
        const supPid = sup.startSupervisorTypedOpts(sym("one-for-one"), specs, 100n, 60n);
        const handle = new Map<any, any>([
          [sym(":lfd"), lfd],
          [sym(":listeners"), listeners],
          [sym(":port"), boundPort],
          [sym(":sup"), supPid],
          [sym(":reaper"), reaper],
          [sym(":acceptors"), al_len(acceptListeners)]
        ]);
        const __xar_msg = recvTimeout(5000n); // recv-match
        if (__xar_msg === null) {
          acrHttpStop(handle);
          return null;
        } else {
          const __xar_m = __xar_msg[1];
          if ((isPair(__xar_m) && (head(__xar_m) === sym("sup-ready")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
            const p = head(tail(__xar_m));
            if (al_equal(p, supPid)) {
              return handle;
            }
          }
          return null;
        }
      }
    }
  }

  /**
   * Starts an exclusive HTTP server with concurrent acceptors sharing one listener by default.
   * :reuseport t explicitly permits kernel port sharing; :acceptors sets the count (1..16).
   */
  /** @caps (!io !actors !e) */
  export function acrHttpStart<V>(port: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), opts: HttpStartOpts | null): HttpServerHandle | null {
    const defN = ((port < 0n) ? 1n : 4n);
    const __xar_t18_tmp697 = opts;
    if ((__xar_t18_tmp697 === null)) {
      return httpStartImpl(port, handler, opts, defN, null);
    } else {
      const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
      const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":acceptors")) ?? null) : null);
      const __xar_t18_tmp700 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":acceptors")) : true)
          : null
      );
      const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":reuseport")) ?? null) : null);
      const __xar_t18_tmp702 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp701 === null) ? (__xar_t18_tmp697).has(sym(":reuseport")) : true)
          : null
      );
      if (al_truthy(__xar_t18_tmp698)) {
        const __xar_t18_tmp703 = (al_truthy(__xar_t18_tmp700) ? __xar_t18_tmp699 : defN);
        const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp702) ? __xar_t18_tmp701 : null);
        const n = __xar_t18_tmp703;
        const reuseport = __xar_t18_tmp704;
        return httpStartImpl(port, handler, opts, ((n < 1n) ? 1n : ((n > 16n) ? 16n : n)), reuseport);
      } else {
        throw new Error("Match failure");
      }
    }
  }

  /** Starts a green-actor HTTP/1.1 server on port with default options, returning a server handle record. */
  /** @caps (!io !actors !e) */
  export function acrHttpListen<V>(port: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>)): HttpServerHandle | null {
    return acrHttpStart(port, handler, new Map());
  }

  /** Alias for acr-http-listen starting a green-actor HTTP/1.1 server on port with default options. */
  /** @caps (!io !actors !e) */
  export function acrHttpServe<V>(port: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>)): HttpServerHandle | null {
    return acrHttpStart(port, handler, new Map());
  }

  /** Returns the bound TCP port number of a running HTTP server handle. */
  export function acrHttpPort(handle: HttpServerHandle | null): bigint {
    const __xar_t18_tmp697 = handle;
    if ((__xar_t18_tmp697 === null)) {
      throw new Error("acr-http-port: nil server handle");
    } else {
      const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
      const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":port")) ?? null) : null);
      const __xar_t18_tmp700 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":port")) : true)
          : null
      );
      if ((al_truthy(__xar_t18_tmp698) && al_truthy(__xar_t18_tmp700))) {
        const port = __xar_t18_tmp699;
        return port;
      } else {
        throw new Error("Match failure");
      }
    }
  }

  /** Consumes one queued (tag from) acknowledgement if present so stop leaves no stale replies in the caller mailbox. */
  // local
  /** @caps !actors */
  function stopDrainReply<P>(tag: string, from: P): boolean {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && true && (isPair(tail(__xar_m)) && true && (tail(tail(__xar_m)) === null)))) {
        const k = head(__xar_m);
        const pid = head(tail(__xar_m));
        if ((al_eq(k, tag) && al_equal(pid, from))) {
          return true;
        }
      }
      return null;
    }
  }

  /** Awaits the monitored child rather than its optional protocol acknowledgement. */
  // local
  /** @caps !actors */
  function stopAwaitDown<P>(child: P): boolean {
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const pid = head(tail(__xar_m));
        if (al_equal(pid, child)) {
          return true;
        }
      }
      return null;
    }
  }

  /** Drain accepts before shutdown, then monitor both children so concurrent or repeated stops do not wait on timeouts. */
  /** @caps (!io !actors) */
  export function acrHttpStop(handle: HttpServerHandle | null): boolean {
    const __xar_t18_tmp697 = handle;
    if ((__xar_t18_tmp697 === null)) {
      return null;
    } else {
      const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
      const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":sup")) ?? null) : null);
      const __xar_t18_tmp700 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":sup")) : true)
          : null
      );
      const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
      const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":lfd")) ?? null) : null);
      const __xar_t18_tmp703 = (
        al_truthy(__xar_t18_tmp701)
          ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":lfd")) : true)
          : null
      );
      const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
      const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":reaper")) ?? null) : null);
      const __xar_t18_tmp706 = (
        al_truthy(__xar_t18_tmp704)
          ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":reaper")) : true)
          : null
      );
      const __xar_t18_tmp707 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp706 : null);
      const __xar_t18_tmp708 = (al_truthy(__xar_t18_tmp707) ? ((__xar_t18_tmp697).get(sym(":acceptors")) ?? null) : null);
      const __xar_t18_tmp709 = (
        al_truthy(__xar_t18_tmp707)
          ? ((__xar_t18_tmp708 === null) ? (__xar_t18_tmp697).has(sym(":acceptors")) : true)
          : null
      );
      if (al_truthy(__xar_t18_tmp707)) {
        const __xar_t18_tmp710 = (al_truthy(__xar_t18_tmp709) ? __xar_t18_tmp708 : 1n);
        const supPid = __xar_t18_tmp699;
        const lfd = __xar_t18_tmp702;
        const reaper = __xar_t18_tmp705;
        const acceptors = __xar_t18_tmp710;
        const me: Pid<sup.Supnotice> = self();
        monitor(reaper);
        send(reaper, cons(sym("drain"), cons(acceptors, cons(me, null))));
        {
          const __xar_t18_tmp697_2 = handle;
          const __xar_t18_tmp698_2 = (__xar_t18_tmp697_2 instanceof Map);
          const __xar_t18_tmp699_2 = (al_truthy(__xar_t18_tmp698_2) ? ((__xar_t18_tmp697_2).get(sym(":listeners")) ?? null) : null);
          const __xar_t18_tmp700_2 = (
            al_truthy(__xar_t18_tmp698_2)
              ? ((__xar_t18_tmp699_2 === null) ? (__xar_t18_tmp697_2).has(sym(":listeners")) : true)
              : null
          );
          if ((al_truthy(__xar_t18_tmp698_2) && al_truthy(__xar_t18_tmp700_2))) {
            const ls = __xar_t18_tmp699_2;
            closeHttpListeners(ls);
          } else {
            net.acrTcpClose(lfd);
          }
        }
        const reaperDead = (() => {
          const __xar_msg = recvTimeout(5000n); // recv-match
          if (__xar_msg === null) {
            return null;
          } else {
            const __xar_m = __xar_msg[1];
            if ((isPair(__xar_m) && (head(__xar_m) === sym("reaper-drained")) && (isPair(tail(__xar_m)) && true && (tail(tail(__xar_m)) === null)))) {
              const p = head(tail(__xar_m));
              if (al_equal(p, reaper)) {
                return null;
              }
            }
            if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
              const p = head(tail(__xar_m));
              if (al_equal(p, reaper)) {
                return true;
              }
            }
            return null;
          }
        })();
        monitor(supPid);
        send(supPid, cons(sym("stop"), cons(me, null)));
        stopAwaitDown(supPid);
        stopDrainReply(sym("sup-stopped"), supPid);
        if (al_truthy(reaperDead)) {
          null;
        } else {
          send(reaper, cons(sym("stop"), cons(me, null)));
          stopAwaitDown(reaper);
          stopDrainReply(sym("reaper-stopped"), reaper);
        }
        stopDrainReply(sym("reaper-drained"), reaper);
        return true;
      } else {
        throw new Error("Match failure");
      }
    }
  }

  /** Upgrade a parsed HTTPS request into HttpReq with its effective keep-alive flag and TLS gate binding. */
  // local
  function httpsBindReq(req: HttpReq, ka: boolean, owner: Pid<TlsGateAns>, gate: Pid<TlsGateCmd>, epoch: bigint): HttpReq {
    const r1 = (al_eq(alRec2eda1620GetKeepAlive(req), ka) ? req : mapPut(req, sym(":keep-alive"), ka));
    return mapPut(mapPut(mapPut(r1, sym(":tls-owner"), owner), sym(":tls-gate"), gate), sym(":tls-epoch"), epoch);
  }

  /**
   * Serves sequential keep-alive requests over one TLS 1.3 connection, closing each request's epoch at the
   * connection's TLS gate (spawned with the first request) before writing: its own state only on 'free, the
   * gate's final state on 'done, nothing otherwise. Returns the TLSConnection for close_notify, or nil.
   */
  // local
  /** @caps (!io !actors !e) */
  function httpsConnServeLoop<V>(conn: tls.Tlsconnection, buf: string, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), cfg: Httpcfg, remReqs: bigint, gate0: Pid<TlsGateCmd> | null, epoch: bigint): tls.Tlsconnection | null {
    if ((remReqs <= 0n)) {
      return conn;
    } else {
      const rr = tlsReadHttpRequest(conn, buf, cfg);
      const req0 = al_at(rr, 2n);
      const c1 = al_at(rr, 4n);
      if (((!(al_eq(al_at(rr, 0n), sym("ok")))) || (req0 === null))) {
        const tag = al_at(rr, 0n);
        if (al_eq(tag, sym("too-large"))) {
          return tlsWriteHttpResponse(c1, acrHttpText(431n, "Request Header Fields Too Large"), null, null);
        } else if (al_eq(tag, sym("body-too-large"))) {
          return tlsWriteHttpResponse(c1, acrHttpText(413n, "Content Too Large"), null, null);
        } else if (al_eq(tag, sym("bad-request"))) {
          return tlsWriteHttpResponse(c1, acrHttpText(400n, "Bad Request"), null, null);
        } else {
          return c1;
        }
      } else {
        const __xar_t18_tmp697 = req0;
        const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
        const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":keep-alive")) ?? null) : null);
        const __xar_t18_tmp700 = (
          al_truthy(__xar_t18_tmp698)
            ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":keep-alive")) : true)
            : null
        );
        const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
        const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":method")) ?? null) : null);
        const __xar_t18_tmp703 = (
          al_truthy(__xar_t18_tmp701)
            ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":method")) : true)
            : null
        );
        if ((al_truthy(__xar_t18_tmp701) && al_truthy(__xar_t18_tmp703))) {
          const reqKa = __xar_t18_tmp699;
          const method = __xar_t18_tmp702;
          const me: Pid<TlsGateAns> = self();
          const gate = (() => {
            const __xar_t18_tmp697_2 = gate0;
            if ((__xar_t18_tmp697_2 === null)) {
              return tlsGateSpawn(me);
            } else {
              const g = __xar_t18_tmp697_2;
              return g;
            }
          })();
          const nextBuf = al_at(rr, 3n);
          const ka = (al_truthy(reqKa) ? al_bool((remReqs > 1n)) : null);
          const req = httpsBindReq(req0, ka, me, gate, epoch);
          const headP = al_equal(method, "HEAD");
          const resp = handler(req);
          const tmo = (cfg.get(sym(":write-timeout-ms")) ?? null);
          const nonce = sysTimeNs();
          const closed = tlsGateRequest(gate, TlsGateClose(me, epoch, nonce), epoch, nonce, ((tmo > 0n) ? tmo : 15000n), tlsConnFd(c1));
          const outcome = al_at(closed, 0n);
          if (al_eq(outcome, sym("done"))) {
            const __xar_t18_tmp697_2 = al_at(closed, 1n);
            if ((__xar_t18_tmp697_2 === null)) {
              return null;
            } else {
              const cf = __xar_t18_tmp697_2;
              if ((al_truthy(ka) &&
                al_truthy(al_at(closed, 2n)) &&
                mapp(resp) &&
                resp.has(sym(":streamed")) &&
                (!((resp.get(sym(":streamed")) ?? null) === null)) &&
                resp.has(sym(":keep-alive")) &&
                (!((resp.get(sym(":keep-alive")) ?? null) === null)))) {
                return httpsConnServeLoop(cf, nextBuf, handler, cfg, al_wrap((remReqs - 1n)), gate, al_wrap((epoch + 1n)));
              } else {
                return cf;
              }
            }
          } else if ((!(al_eq(outcome, sym("free"))))) {
            return null;
          } else if ((!mapp(resp))) {
            return tlsWriteHttpResponse(c1, acrHttpText(500n, "Invalid Handler Response"), null, null);
          } else if ((resp.has(sym(":streamed")) && (!((resp.get(sym(":streamed")) ?? null) === null)))) {
            return null;
          } else {
            const s0 = (resp.has(sym(":status")) ? (resp.get(sym(":status")) ?? null) : 200n);
            const status = ((al_truthy(fixnump(s0)) && (s0 >= 100n) && (s0 <= 999n)) ? s0 : 200n);
            const h0 = (resp.has(sym(":headers")) ? (resp.get(sym(":headers")) ?? null) : null);
            const hdrs = (mapp(h0) ? coerceRespHdrs(h0) : new Map());
            const b0 = (resp.has(sym(":body")) ? (resp.get(sym(":body")) ?? null) : "");
            const body = (stringp(b0) ? b0 : "");
            const ka2 = (
              al_truthy(ka)
                ? (al_bool((!al_truthy(statusInterimP(status)))) && al_bool((!al_truthy(hdrsClosesConnP(hdrs)))))
                : null
            );
            const __xar_t18_tmp697_2 = tlsWriteHttpResponseParts(c1, status, hdrs, body, ka2, headP);
            if ((__xar_t18_tmp697_2 === null)) {
              return null;
            } else {
              const c2 = __xar_t18_tmp697_2;
              if (al_truthy(ka2)) {
                return httpsConnServeLoop(c2, nextBuf, handler, cfg, al_wrap((remReqs - 1n)), gate, al_wrap((epoch + 1n)));
              } else {
                return c2;
              }
            }
          }
        } else {
          throw new Error("Match failure");
        }
      }
    }
  }

  /**
   * Per-connection green actor for HTTPS: runs the TLS 1.3 handshake on the raw socket the reaper
   * already tracks (so one slow or idle client blocks only itself, never the accept loop), then serves
   * keep-alive requests, sends close_notify, lingers over unanswered input, closes, and notifies the reaper.
   */
  // local
  /** @caps (!io !fs-ro !actors !e) */
  function httpsConnActor<V>(cfd: bigint, tcfg: tls.Tlsservercfg | null, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), cfg: Httpcfg, hsTmo: bigint, reaper: Pid<HttpsReaperMsg>): string {
    const __xar_t18_tmp697 = (() => {
      const __xar_t18_tmp697 = tcfg;
      if ((__xar_t18_tmp697 === null)) {
        return null;
      } else {
        const tc = __xar_t18_tmp697;
        return tls.acrTlsAcceptFdOpts(cfd, tc, hsTmo);
      }
    })();
    if ((__xar_t18_tmp697 === null)) {
      net.acrTcpClose(cfd);
      send(reaper, cons(sym("closed"), cons(self(), null)));
      return sym("bad-handshake");
    } else {
      const conn = __xar_t18_tmp697;
      {
        const __xar_t18_tmp697_2 = httpsConnServeLoop(conn, "", handler, cfg, (cfg.get(sym(":max-keep-alive-requests")) ?? null), null, 1n);
        if ((__xar_t18_tmp697_2 === null)) {
          null;
        } else {
          const finalConn = __xar_t18_tmp697_2;
          tls.acrTlsCloseNotify(finalConn);
          lingerDrain(cfd, 20n);
        }
      }
      net.acrTcpClose(cfd);
      send(reaper, cons(sym("closed"), cons(self(), null)));
      return sym("ok");
    }
  }

  /** Wait for 'down from every killed HTTPS connection actor (or deadline), closing any late accepted sockets. */
  // local
  /** @caps (!io !actors) */
  function httpsReaperAwaitDowns(active: ReadonlyMap<Pid<HttpConnMsg>, bigint>, deadlineNs: bigint): boolean {
    if ((al_len(active) === 0n)) {
      return true;
    } else {
      const remMs = al_div((deadlineNs - sysTimeNs()), 1000000n);
      if ((remMs <= 0n)) {
        return null;
      } else {
        const __xar_t18_tmp697 = recvTimeout(remMs);
        if ((__xar_t18_tmp697 === null)) {
          return null;
        } else {
          const got = __xar_t18_tmp697;
          const msg = tail(got);
          if ((pairp(msg) && al_eq(head(msg), sym("down")))) {
            const cpid = nth(1n, msg);
            return httpsReaperAwaitDowns(((al_truthy(pidp(cpid)) && active.has(cpid)) ? mapDel(active, cpid) : active), deadlineNs);
          } else if ((pairp(msg) && al_eq(head(msg), sym("accept-fd")))) {
            net.acrTcpClose(nth(1n, msg));
            return httpsReaperAwaitDowns(active, deadlineNs);
          } else {
            return httpsReaperAwaitDowns(active, deadlineNs);
          }
        }
      }
    }
  }

  /**
   * Connection spawner & crash-cleanup reaper for HTTPS connections. Tracks only raw TCP fds (never TLS seq state),
   * so cleanup cannot reuse an AEAD nonce; each TLS gate monitors its connection actor and ends with it.
   */
  // local
  /** @caps (!io !fs-ro !actors !e) */
  function httpsReaperLoop<V>(tcfg: tls.Tlsservercfg | null, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), cfg: Httpcfg, hsTmo: bigint, reaperSelf: Pid<HttpsReaperMsg>, active: ReadonlyMap<Pid<HttpConnMsg>, bigint>, drained: boolean): string {
    const msg = recv();
    if ((pairp(msg) && al_eq(head(msg), sym("accept-fd")))) {
      const cfd = nth(1n, msg);
      if (al_truthy(drained)) {
        net.acrTcpClose(cfd);
        return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, active, drained);
      } else {
        const cpid = spawn(
          (() => {
            return httpsConnActor(cfd, tcfg, handler, cfg, hsTmo, reaperSelf);
          }),
          null
        );
        monitor(cpid);
        return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, mapPut(active, cpid, cfd), drained);
      }
    } else if ((pairp(msg) && al_eq(head(msg), sym("closed")))) {
      const cpid = nth(1n, msg);
      const nextActive = (active.has(cpid) ? mapDel(active, cpid) : active);
      return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, nextActive, drained);
    } else if ((pairp(msg) && al_eq(head(msg), sym("down")))) {
      const cpid = nth(1n, msg);
      const reason = nth(2n, msg);
      if (active.has(cpid)) {
        if ((!(al_eq(reason, sym("normal"))))) {
          net.acrTcpClose((active.get(cpid) ?? null));
        }
        return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, mapDel(active, cpid), drained);
      } else {
        return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, active, drained);
      }
    } else if ((pairp(msg) && al_eq(head(msg), sym("drain")))) {
      const next = reaperStartDrain(active, nth(1n, msg), drained);
      send(nth(2n, msg), [sym("reaper-drained"), reaperSelf]);
      return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, next, true);
    } else if ((pairp(msg) && al_eq(head(msg), sym("stop")))) {
      reaperKillAll(active, mapKeys(active));
      httpsReaperAwaitDowns(active, (sysTimeNs() + 2000000000n));
      send(nth(1n, msg), [sym("reaper-stopped"), reaperSelf]);
      return sym("stopped");
    } else {
      return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, active, drained);
    }
  }

  /**
   * Supervised TCP accept loop handing each accepted socket to the HTTPS reaper. Only the raw accept
   * happens here: the TLS handshake runs in the per-connection actor, so an idle or stalled client
   * cannot hold up every other connection for the handshake timeout. Drains like accept-loop-actor.
   */
  // local
  /** @caps (!io !actors) */
  function httpsAcceptLoopActor(lfd: bigint, reaper: Pid<HttpsReaperMsg>, pollMs: bigint): string {
    const __xar_t18_tmp697 = net.acrTcpAcceptOpt(lfd, pollMs);
    if ((__xar_t18_tmp697 === null)) {
      if (al_truthy(listenerClosedP(lfd))) {
        send(reaper, cons(sym("drained"), cons(self(), null)));
        return acceptorPark();
      } else {
        return httpsAcceptLoopActor(lfd, reaper, pollMs);
      }
    } else {
      const cfd = __xar_t18_tmp697;
      send(reaper, cons(sym("accept-fd"), cons(cfd, null)));
      return httpsAcceptLoopActor(lfd, reaper, pollMs);
    }
  }

  /** Bind and supervise HTTPS once the shared TLS configuration has been validated. */
  // local
  /** @caps (!io !fs-ro !actors !e) */
  function httpsStartImpl<V>(port: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), tcfg: tls.Tlsservercfg, opts: HttpStartOpts | null): HttpServerHandle | null {
    const __xar_t18_tmp697 = net.acrTcpListenOpt(port);
    if ((__xar_t18_tmp697 === null)) {
      return null;
    } else {
      const lp = __xar_t18_tmp697;
      const lfd = head(lp);
      const boundPort = tail(lp);
      const cfg = buildHttpCfg(opts);
      const rdTmo = (cfg.get(sym(":read-timeout-ms")) ?? null);
      const hsTmo = (() => {
        const __xar_t18_tmp697_2 = opts;
        const __xar_t18_tmp698 = (__xar_t18_tmp697_2 instanceof Map);
        const __xar_t18_tmp699 = (
          al_truthy(__xar_t18_tmp698)
            ? ((__xar_t18_tmp697_2).get(sym(":handshake-timeout-ms")) ?? null)
            : null
        );
        const __xar_t18_tmp700 = (
          al_truthy(__xar_t18_tmp698)
            ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697_2).has(sym(":handshake-timeout-ms")) : true)
            : null
        );
        if (al_truthy(__xar_t18_tmp698)) {
          const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp700) ? __xar_t18_tmp699 : rdTmo);
          const h = __xar_t18_tmp701;
          return h;
        } else {
          return rdTmo;
        }
      })();
      const pollMs = (() => {
        const __xar_t18_tmp697_2 = opts;
        const __xar_t18_tmp698 = (__xar_t18_tmp697_2 instanceof Map);
        const __xar_t18_tmp699 = (
          al_truthy(__xar_t18_tmp698)
            ? ((__xar_t18_tmp697_2).get(sym(":accept-poll-ms")) ?? null)
            : null
        );
        const __xar_t18_tmp700 = (
          al_truthy(__xar_t18_tmp698)
            ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697_2).has(sym(":accept-poll-ms")) : true)
            : null
        );
        if (al_truthy(__xar_t18_tmp698)) {
          const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp700) ? __xar_t18_tmp699 : 200n);
          const p = __xar_t18_tmp701;
          return p;
        } else {
          return 200n;
        }
      })();
      const reaper: Pid<HttpsReaperMsg> = spawn(
        (() => {
          return httpsReaperLoop(tcfg, handler, cfg, hsTmo, self(), new Map(), null);
        }),
        null
      );
      const specs = [
        sup.acrChildSpec(
          sym("https-listener"),
          (() => {
            return httpsAcceptLoopActor(lfd, reaper, pollMs);
          })
        )
      ];
      const supPid = sup.startSupervisorTypedOpts(sym("one-for-one"), specs, 100n, 60n);
      const _ready = (() => {
        const __xar_msg = recvTimeout(5000n); // recv-match
        if (__xar_msg === null) {
          return sym("timeout");
        } else {
          const __xar_m = __xar_msg[1];
          if ((isPair(__xar_m) && (head(__xar_m) === sym("sup-ready")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
            const p = head(tail(__xar_m));
            if (al_equal(p, supPid)) {
              return sym("ok");
            }
          }
          return null;
        }
      })();
      return new Map<any, any>([
        [sym(":lfd"), lfd],
        [sym(":port"), boundPort],
        [sym(":sup"), supPid],
        [sym(":reaper"), reaper],
        [sym(":acceptors"), 1n]
      ]);
    }
  }

  /**
   * Starts a supervised green-actor HTTPS (TLS 1.3) server on port with handler, Ed25519 cert/seed, and opts.
   * Returned server handle works with acr-http-port and acr-http-stop.
   */
  /** @caps (!io !fs-ro !actors !e) */
  export function acrHttpsServeOpts<V>(port: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), certDer: string, privSeed: string, opts: HttpStartOpts | null): HttpServerHandle | null {
    const tickets = (() => {
      const __xar_t18_tmp697 = opts;
      const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
      const __xar_t18_tmp699 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp697).get(sym(":tls-session-tickets")) ?? null)
          : null
      );
      const __xar_t18_tmp700 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":tls-session-tickets")) : true)
          : null
      );
      if (al_truthy(__xar_t18_tmp698)) {
        const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp700) ? __xar_t18_tmp699 : null);
        const enabled = __xar_t18_tmp701;
        return enabled;
      } else {
        return null;
      }
    })();
    const topts = (al_truthy(tickets) ? new Map<any, any>([[sym("session-tickets"), "true"]]) : new Map());
    const __xar_t18_tmp697 = tls.acrTlsServerCfgOpts(certDer, privSeed, topts);
    if ((__xar_t18_tmp697 === null)) {
      return null;
    } else {
      const tcfg = __xar_t18_tmp697;
      return httpsStartImpl(port, handler, tcfg, opts);
    }
  }

  /** Starts a supervised green-actor HTTPS (TLS 1.3) server on port with default options. */
  /** @caps (!io !fs-ro !actors !e) */
  export function acrHttpsServe<V>(port: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), certDer: string, privSeed: string): HttpServerHandle | null {
    return acrHttpsServeOpts(port, handler, certDer, privSeed, new Map());
  }

  /** Starts a supervised HTTPS server dispatching routes via acr-http-router with custom options. */
  /** @caps (!io !fs-ro !actors !dyn) */
  export function acrHttpsServeRoutesOpts<E>(port: bigint, routes: readonly E[], certDer: string, privSeed: string, opts: HttpStartOpts | null): HttpServerHandle | null {
    return acrHttpsServeOpts(port, acrHttpRouter(routes), certDer, privSeed, opts);
  }

  /** Starts a supervised HTTPS server dispatching routes via acr-http-router with default options. */
  /** @caps (!io !fs-ro !actors !dyn) */
  export function acrHttpsServeRoutes<E>(port: bigint, routes: readonly E[], certDer: string, privSeed: string): HttpServerHandle | null {
    return acrHttpsServeOpts(port, acrHttpRouter(routes), certDer, privSeed, new Map());
  }

  /**
   * Performs an HTTP/1.1 request to host:port with method, path, headers map, body, and timeout-ms.
   * Supports Content-Length and Transfer-Encoding: chunked responses; returns HttpClientResp or nil.
   * Returns nil without connecting when method is not a token or path/host hold SP, CTL, or DEL bytes,
   * so caller-supplied strings can never inject extra header lines or a second pipelined request.
   */
  /** @caps !io */
  export function acrHttpRequest<K, U>(host: string, port: bigint, method: string, path: string, headers: ReadonlyMap<K, U> | null, body: string, timeoutMs: bigint): HttpClientResp | null {
    return hc.httpRequestImpl(host, port, method, path, headers, body, timeoutMs);
  }

  /** Convenience HTTP/1.1 GET client returning response record or nil on error. */
  /** @caps !io */
  export function acrHttpGet(host: string, port: bigint, path: string): HttpClientResp | null {
    return acrHttpRequest(host, port, "GET", path, new Map(), "", 10000n);
  }

  /** Convenience HTTP/1.1 POST client returning response record or nil on error. */
  /** @caps !io */
  export function acrHttpPost<K, U>(host: string, port: bigint, path: string, headers: ReadonlyMap<K, U> | null, body: string): HttpClientResp | null {
    return acrHttpRequest(host, port, "POST", path, headers, body, 10000n);
  }

  /**
   * Performs a one-shot pinned HTTPS/1.1 request returning the full HttpClientResp or nil.
   * Pins server identity to the 32-byte Ed25519 public key expected-pub and validates request inputs.
   */
  /** @caps (!io !fs-ro) */
  export function acrHttpsFetchPinned<K, U>(host: string, port: bigint, method: string, path: string, headers: ReadonlyMap<K, U> | null, body: string, expectedPub: string, timeoutMs: bigint): HttpClientResp | null {
    return hc.httpsFetchPinnedImpl(host, port, method, path, headers, body, expectedPub, timeoutMs);
  }

  /** Opens a persistent pinned TLS 1.3 HTTPS keep-alive session to host:port. */
  /** @caps (!io !fs-ro) */
  export function acrHttpsConnectPinned(host: string, port: bigint, expectedPub: string, timeoutMs: bigint): HttpsSession | null {
    if ((!(al_truthy(wireAtomP(host)) && (al_len(expectedPub) === 32n)))) {
      return null;
    } else {
      const __xar_t18_tmp697 = tls.acrTlsConnectPinned(host, port, expectedPub, timeoutMs);
      if ((__xar_t18_tmp697 === null)) {
        return null;
      } else {
        const conn = __xar_t18_tmp697;
        return makeHttpssession(conn, host, port, "");
      }
    }
  }

  /**
   * Internal implementation of acr-https-session-request returning (? (pair HttpsSession HttpClientResp)).
   * Always closes the session TLS connection on invalid inputs or framing/read error before returning nil.
   */
  // local
  /** @caps !io */
  function httpsSessionRequestImpl<K, U>(sess: HttpsSession, method: string, path: string, headers: ReadonlyMap<K, U> | null, body: string, timeoutMs: bigint): [HttpsSession, HttpClientResp] | null {
    const reqPath = ((stringp(path) && (al_len(path) > 0n)) ? path : "/");
    if ((!(stringp(method) &&
      al_truthy(httpTokenRangeP(method, 0n, al_len(method))) &&
      al_truthy(wireAtomP(reqPath))))) {
      tls.acrTlsClose(httpssessionConn(sess));
      return null;
    } else {
      const conn = httpssessionConn(sess);
      const host = httpssessionHost(sess);
      const port = httpssessionPort(sess);
      const buf = httpssessionBuf(sess);
      const wire = hc.formatHttpRequestWire(host, port, method, reqPath, headers, body, true);
      const __xar_t18_tmp697 = tls.acrTlsWrite(conn, wire);
      if ((__xar_t18_tmp697 === null)) {
        return null;
      } else {
        const c2 = __xar_t18_tmp697;
        const rr = hc.tlsReadHttpResponseLoop(c2, buf, method, timeoutMs, 16n);
        const resp = al_at(rr, 1n);
        if ((al_eq(al_at(rr, 0n), sym("ok")) && (!(resp === null)))) {
          return cons(makeHttpssession(al_at(rr, 3n), host, port, al_at(rr, 2n)), resp);
        } else {
          tls.acrTlsClose(al_at(rr, 3n));
          return null;
        }
      }
    }
  }

  /**
   * Sends one HTTP/1.1 keep-alive request on an open pinned HttpsSession.
   * Returns (cons updated-session response-record) on success, or nil on error (closing the session socket).
   */
  /** @caps !io */
  export function acrHttpsSessionRequest<K, U>(sess: HttpsSession, method: string, path: string, headers: ReadonlyMap<K, U> | null, body: string, timeoutMs: bigint): [HttpsSession, HttpClientResp] | null {
    return httpsSessionRequestImpl(sess, method, path, headers, body, timeoutMs);
  }

  /** Cleanly closes a persistent pinned HttpsSession with authenticated TLS 1.3 close_notify. */
  /** @caps !io */
  export function acrHttpsSessionClose(sess: HttpsSession): boolean {
    return tls.acrTlsClose(httpssessionConn(sess));
  }

  /** Starts a supervised HTTP/1.1 server with 1..16 listeners on the same bind address. */
  /** @caps (!io !actors !e) */
  export function acrHttpServeMulti<V>(port: bigint, handler: ((a0: HttpReq) => ReadonlyMap<string, V>), nAcceptors: bigint, opts: HttpStartOpts | null): HttpServerHandle | null {
    return httpStartImpl(port, handler, opts, ((nAcceptors < 1n) ? 1n : ((nAcceptors > 16n) ? 16n : nAcceptors)), true);
  }

  /**
   * Unclaimed checkouts are retained until reconciliation, release, or sweep expiry.
   * Each pending entry stores #(fd deadline claim-nonce) keyed by caller PID.
   */
  export type HttpPoolPending = ReadonlyMap<Pid<HttpPoolReply>, [bigint, bigint, bigint]>;

  /**
   * Sweeps unclaimed checkouts 30 s after their deadline so queued claims have time to land.
   * Checkout reconciliation, explicit release and graceful stop still close immediately.
   */
  // local
  /** @caps !io */
  function poolExpirePending(pending: HttpPoolPending, keys: readonly Pid<HttpPoolReply>[], now: bigint, stop: boolean): HttpPoolPending {
    if ((keys === null)) {
      return pending;
    } else {
      const entry = (pending.get(head(keys)) ?? null);
      if ((al_truthy(stop) || (al_wrap((al_at(entry, 1n) + 30000000000n)) <= now))) {
        net.acrTcpClose(al_at(entry, 0n));
        return poolExpirePending(mapDel(pending, head(keys)), tail(keys), now, stop);
      } else {
        return poolExpirePending(pending, tail(keys), now, stop);
      }
    }
  }

  /**
   * Only manages idle ownership and statistics; no connect/read/write can stall other callers.
   * Full map sweeps run on idle timeout, every 64 messages, or on stats/stop; checkout and
   * full-origin checkin still enforce exact per-entry expiry and pending reconciliation immediately.
   */
  // local
  /** @caps (!io !actors) */
  function poolActorLoop(limit: bigint, idleNs: bigint, oldIdle: hc.Httppoolidle, oldPending: HttpPoolPending, hits: bigint, misses: bigint, sweepCnt: bigint, seq: bigint): string {
    const got = recvTimeout(1000n);
    const now = net.acrMonotonicNs();
    const sweepDue = (al_bool((got === null)) || al_bool((sweepCnt >= 63n)));
    const nextSweep = (al_truthy(sweepDue) ? 0n : al_wrap((sweepCnt + 1n)));
    const idle = (
      (al_truthy(sweepDue) && (al_len(oldIdle) > 0n))
        ? hc.poolExpireIdle(oldIdle, mapKeys(oldIdle), now, null)
        : oldIdle
    );
    const pending = (
      (al_truthy(sweepDue) && (al_len(oldPending) > 0n))
        ? poolExpirePending(oldPending, mapKeys(oldPending), now, null)
        : oldPending
    );
    const __xar_m = ((got === null) ? null : tail(got));
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolCheckout")) {
      const replyTo = __xar_m.replyTo;
      const nonce = __xar_m.nonce;
      const key = __xar_m.key;
      const deadline = __xar_m.deadline;
      const entries = al_map_get_or(idle, key, null);
      const popped = (((entries === null) || (now >= deadline)) ? cons(null, entries) : hc.poolPopLive(entries, now));
      const cached = head(popped);
      const remEntries = tail(popped);
      const rest = ((entries === null) ? idle : ((remEntries === null) ? mapDel(idle, key) : (((cached === null) && (now >= deadline)) ? idle : mapPut(idle, key, remEntries))));
      const prevPend = al_map_get_or(pending, replyTo, null);
      const pending1 = (
        (prevPend === null)
          ? pending
          : (() => {
            net.acrTcpClose(al_at(prevPend, 0n));
            return mapDel(pending, replyTo);
          })()
      );
      const nextSeq = ((cached === null) ? seq : al_wrap((seq + 1n)));
      const nextPending = ((cached === null) ? pending1 : mapPut(pending1, replyTo, [cached, deadline, nextSeq]));
      send(replyTo, HttpPoolSocket(self(), nonce, ((cached === null) ? 0n : nextSeq), cached));
      return poolActorLoop(limit, idleNs, rest, nextPending, hits, misses, nextSweep, nextSeq);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolClaim")) {
      const replyTo = __xar_m.replyTo;
      const claimNonce = __xar_m.claimNonce;
      const cur = al_map_get_or(pending, replyTo, null);
      return poolActorLoop(limit, idleNs, idle, (((!(cur === null)) && (al_at(cur, 2n) === claimNonce)) ? mapDel(pending, replyTo) : pending), hits, misses, nextSweep, seq);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolRelease")) {
      const replyTo = __xar_m.replyTo;
      const claimNonce = __xar_m.claimNonce;
      const cur = al_map_get_or(pending, replyTo, null);
      if (((!(cur === null)) && (al_at(cur, 2n) === claimNonce))) {
        net.acrTcpClose(al_at(cur, 0n));
        return poolActorLoop(limit, idleNs, idle, mapDel(pending, replyTo), hits, misses, nextSweep, seq);
      } else {
        return poolActorLoop(limit, idleNs, idle, pending, hits, misses, nextSweep, seq);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolCheckin")) {
      const replyTo = __xar_m.replyTo;
      const nonce = __xar_m.nonce;
      const key = __xar_m.key;
      const fd = __xar_m.fd;
      const hit = __xar_m.hit;
      const miss = __xar_m.miss;
      const entries = al_map_get_or(idle, key, null);
      const live = (
        ((!(fd === null)) && (idleNs > 0n) && (al_len(entries) >= limit))
          ? hc.poolExpireEntries(entries, now, null)
          : entries
      );
      const retain = (al_bool((!(fd === null))) && (al_bool((idleNs > 0n)) && al_bool((al_len(live) < limit))));
      const nextIdle = (al_truthy(retain) ? ((fd === null) ? idle : mapPut(idle, key, cons(cons(fd, al_wrap((now + idleNs))), live))) : (((!(entries === null)) && (live === null)) ? mapDel(idle, key) : (((!(entries === null)) && (al_len(live) < al_len(entries))) ? mapPut(idle, key, live) : idle)));
      if (((!(fd === null)) && (!al_truthy(retain)))) {
        net.acrTcpClose(fd);
      }
      send(replyTo, HttpPoolReturned(self(), nonce));
      return poolActorLoop(limit, idleNs, nextIdle, pending, (al_truthy(hit) ? al_wrap((hits + 1n)) : hits), (al_truthy(miss) ? al_wrap((misses + 1n)) : misses), nextSweep, seq);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolStats")) {
      const replyTo = __xar_m.replyTo;
      const nonce = __xar_m.nonce;
      const sIdle = (
        ((!al_truthy(sweepDue)) && (al_len(idle) > 0n))
          ? hc.poolExpireIdle(idle, mapKeys(idle), now, null)
          : idle
      );
      const sPending = (
        ((!al_truthy(sweepDue)) && (al_len(pending) > 0n))
          ? poolExpirePending(pending, mapKeys(pending), now, null)
          : pending
      );
      send(
        replyTo,
        HttpPoolCounts(
          self(),
          nonce,
          new Map<any, any>([
            [sym("hits"), hits],
            [sym("misses"), misses],
            [sym("idle"), hc.poolIdleCount(sIdle, mapKeys(sIdle))]
          ])
        )
      );
      return poolActorLoop(limit, idleNs, sIdle, sPending, hits, misses, 0n, seq);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolStop")) {
      const replyTo = __xar_m.replyTo;
      const nonce = __xar_m.nonce;
      hc.poolExpireIdle(idle, mapKeys(idle), now, true);
      poolExpirePending(pending, mapKeys(pending), now, true);
      send(replyTo, HttpPoolStopped(self(), nonce));
      return sym("stopped");
    }
    return poolActorLoop(limit, idleNs, idle, pending, hits, misses, nextSweep, seq);
  }

  /** Wait up to rem-ms for a matching HttpPoolReply from pool, fast-failing if pool dies mid-RPC (zero leaked monitors). */
  // local
  /** @caps !actors */
  function poolAwaitReply(pool: Pid<HttpPoolCmd>, nonce: bigint, slice: bigint, rem: bigint): HttpPoolReply | null {
    const w = ((rem < slice) ? rem : slice);
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolSocket")) {
          const from = __xar_m.from;
          const tag = __xar_m.nonce;
          const cn = __xar_m.claimNonce;
          const fd = __xar_m.fd;
          if ((al_equal(from, pool) && (tag === nonce))) {
            return HttpPoolSocket(from, tag, cn, fd);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolReturned")) {
          const from = __xar_m.from;
          const tag = __xar_m.nonce;
          if ((al_equal(from, pool) && (tag === nonce))) {
            return HttpPoolReturned(from, tag);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolCounts")) {
          const from = __xar_m.from;
          const tag = __xar_m.nonce;
          const c = __xar_m.counts;
          if ((al_equal(from, pool) && (tag === nonce))) {
            return HttpPoolCounts(from, tag, c);
          }
        }
        return null;
      }
    })();
    if ((!(got === null))) {
      return got;
    } else if ((al_wrap((rem - w)) <= 0n)) {
      return null;
    } else if (al_truthy(__acr_rt_pid_alive(pool))) {
      return poolAwaitReply(pool, nonce, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolSocket")) {
          const from = __xar_m.from;
          const tag = __xar_m.nonce;
          const cn = __xar_m.claimNonce;
          const fd = __xar_m.fd;
          if ((al_equal(from, pool) && (tag === nonce))) {
            return HttpPoolSocket(from, tag, cn, fd);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolReturned")) {
          const from = __xar_m.from;
          const tag = __xar_m.nonce;
          if ((al_equal(from, pool) && (tag === nonce))) {
            return HttpPoolReturned(from, tag);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolCounts")) {
          const from = __xar_m.from;
          const tag = __xar_m.nonce;
          const c = __xar_m.counts;
          if ((al_equal(from, pool) && (tag === nonce))) {
            return HttpPoolCounts(from, tag, c);
          }
        }
        return null;
      }
    }
  }

  /** Runs caller-owned I/O and retries a failed cached exchange once, only for GET/HEAD/OPTIONS. */
  // local
  /** @caps (!io !actors) */
  function poolCallerExchange(pool: Pid<HttpPoolCmd>, key: string, cached: bigint | null, host: string, port: bigint, method: string, wire: string, timeoutMs: bigint): HttpClientResp | null {
    const clean = (al_bool((!(cached === null))) && al_bool((net.acrTcpReadOpt(cached, 1n, 0n) === null)));
    const fd = (
      al_truthy(clean)
        ? cached
        : (() => {
          if ((!(cached === null))) {
            net.acrTcpClose(cached);
          }
          return net.acrTcpConnectOpt(host, port, timeoutMs);
        })()
    );
    const first = ((fd === null) ? [null, null, null] : hc.poolExchange(fd, wire, method, timeoutMs));
    const retry = (
      al_truthy(clean)
        ? (
          (al_bool((!(al_truthy(al_at(first, 2n))))) || al_bool((al_at(first, 0n) === null))) &&
          (al_equal(method, "GET") || (al_equal(method, "HEAD") || al_equal(method, "OPTIONS")))
        )
        : null
    );
    const fresh = (
      al_truthy(retry)
        ? (() => {
          if ((!(fd === null))) {
            net.acrTcpClose(fd);
          }
          return net.acrTcpConnectOpt(host, port, timeoutMs);
        })()
        : fd
    );
    const result = (
      al_truthy(retry)
        ? ((fresh === null) ? [null, null, null] : hc.poolExchange(fresh, wire, method, timeoutMs))
        : first
    );
    const retain = ((!(fresh === null)) ? al_at(result, 1n) : null);
    const hit = (
      al_truthy(clean)
        ? (al_truthy(al_at(first, 2n)) ? al_bool((!(al_at(first, 0n) === null))) : null)
        : null
    );
    if (((!(fresh === null)) && (!al_truthy(retain)))) {
      net.acrTcpClose(fresh);
    }
    if ((!al_truthy(__acr_rt_pid_alive(pool)))) {
      if ((al_truthy(retain) && (!(fresh === null)))) {
        net.acrTcpClose(fresh);
      }
    } else {
      const nonce = net.acrMonotonicNs();
      send(
        pool,
        HttpPoolCheckin(
          self(),
          nonce,
          key,
          (al_truthy(retain) ? fresh : null),
          hit,
          ((!al_truthy(clean)) ? true : retry)
        )
      );
      if (((poolAwaitReply(pool, nonce, 25n, 2000n) === null) && al_truthy(retain) && (!(fresh === null)))) {
        net.acrTcpClose(fresh);
      }
    }
    return al_at(result, 0n);
  }

  /** Starts a bounded per-origin idle pool; caller actors perform exchanges concurrently. */
  /** @caps (!io !actors) */
  export function acrHttpPoolStart(maxIdlePerHost: bigint, idleTimeoutMs: bigint): Pid<HttpPoolCmd> {
    const idleMs = (((maxIdlePerHost <= 0n) || (idleTimeoutMs < 0n)) ? 0n : ((idleTimeoutMs > 86400000n) ? 86400000n : idleTimeoutMs));
    return spawn(
      (() => {
        return poolActorLoop(maxIdlePerHost, al_wrap((idleMs * 1000000n)), new Map(), new Map(), 0n, 0n, 0n, 0n);
      }),
      null
    );
  }

  /** Validates framing, checks out an idle socket, then performs TCP I/O in the caller. */
  // local
  /** @caps (!io !actors) */
  function poolRequestImpl<K, U>(pool: Pid<HttpPoolCmd>, host: string, port: bigint, method: string, path: string, headers: ReadonlyMap<K, U> | null, body: string, timeoutMs: bigint): HttpClientResp | null {
    const reqPath = ((al_len(path) > 0n) ? path : "/");
    if (((!al_truthy(__acr_rt_pid_alive(pool))) ||
      (!(al_truthy(httpTokenRangeP(method, 0n, al_len(method))) &&
        al_truthy(wireAtomP(reqPath)) &&
        al_truthy(wireAtomP(host)) &&
        ((headers === null) || al_truthy(hc.poolHeadersSafeP(headers, mapKeys(headers)))))))) {
      return null;
    } else {
      const wire = hc.formatHttpRequestWire(host, port, method, reqPath, headers, body, true);
      const nonce = net.acrMonotonicNs();
      const key = (host + ":" + al_str(port));
      const ioMs = ((timeoutMs < 0n) ? 15000n : ((timeoutMs > 86400000n) ? 86400000n : timeoutMs));
      const deadline = al_wrap((nonce + 2000000000n));
      send(pool, HttpPoolCheckout(self(), nonce, key, deadline));
      const rep = poolAwaitReply(pool, nonce, 25n, 2000n);
      if ((rep === null)) {
        return null;
      } else {
        const __xar_m = rep;
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolSocket")) {
          const claimNonce = __xar_m.claimNonce;
          const fd = __xar_m.fd;
          if ((net.acrMonotonicNs() >= al_wrap((deadline - 50000000n)))) {
            if ((!(fd === null))) {
              send(pool, HttpPoolRelease(self(), claimNonce));
            }
            return null;
          } else {
            if ((!(fd === null))) {
              send(pool, HttpPoolClaim(self(), claimNonce));
            }
            return poolCallerExchange(pool, key, fd, host, port, method, wire, ioMs);
          }
        }
        return null;
      }
    }
  }

  /** Returns the response or nil; rejects caller Transfer-Encoding, Content-Length and Connection headers. */
  /** @caps (!io !actors) */
  export function acrHttpPoolRequest<K, U>(pool: Pid<HttpPoolCmd>, host: string, port: bigint, method: string, path: string, headers: ReadonlyMap<K, U> | null, body: string, timeoutMs: bigint): HttpClientResp | null {
    return poolRequestImpl(pool, host, port, method, path, headers, body, timeoutMs);
  }

  /** Returns counts of reused, newly opened, and currently cached sockets (zero map if pool is stopped). */
  /** @caps (!io !actors) */
  export function acrHttpPoolStats(pool: Pid<HttpPoolCmd>): ReadonlyMap<string, bigint> {
    if ((!al_truthy(__acr_rt_pid_alive(pool)))) {
      return new Map<any, any>([[sym("hits"), 0n], [sym("misses"), 0n], [sym("idle"), 0n]]);
    } else {
      const nonce = sysTimeNs();
      send(pool, HttpPoolStats(self(), nonce));
      const rep = poolAwaitReply(pool, nonce, 25n, 2000n);
      if ((rep === null)) {
        return new Map<any, any>([[sym("hits"), 0n], [sym("misses"), 0n], [sym("idle"), 0n]]);
      } else {
        const __xar_m = rep;
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolCounts")) {
          const counts = __xar_m.counts;
          return counts;
        }
        return new Map<any, any>([[sym("hits"), 0n], [sym("misses"), 0n], [sym("idle"), 0n]]);
      }
    }
  }

  /** Stops the pool, releasing idle sockets and consuming its DOWN notice before returning (zero stale mail). */
  /** @caps (!io !actors) */
  export function acrHttpPoolStop(pool: Pid<HttpPoolCmd>): boolean {
    if ((!al_truthy(__acr_rt_pid_alive(pool)))) {
      return null;
    } else {
      const nonce = sysTimeNs();
      monitor(pool);
      send(pool, HttpPoolStop(self(), nonce));
      const __xar_msg = recvTimeout(2000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HttpPoolStopped")) {
          const from = __xar_m.from;
          const tag = __xar_m.nonce;
          if ((al_equal(from, pool) && (tag === nonce))) {
            {
              const __xar_msg_2 = recvTimeout(2000n); // recv-match
              if (__xar_msg_2 === null) {
                null;
              } else {
                const __xar_m_2 = __xar_msg_2[1];
                if (((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null)))) &&
                  ((p) => al_equal(p, pool))(head(tail(__xar_m_2))))) {
                  const p = head(tail(__xar_m_2));
                  true;
                }
              }
            }
            return true;
          }
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, pool)) {
            return null;
          }
        }
        return null;
      }
    }
  }

}

function alRec945096e7GetMethod(r: ReadonlyMap<unknown, unknown>): string {
  return r.get(sym(":method")) as string;
}

function alRec758acbc5GetPath(r: ReadonlyMap<unknown, unknown>): string {
  return r.get(sym(":path")) as string;
}

function alRec2eda1620GetKeepAlive(r: AlRecord<{ ":body": string; ":fd": bigint; ":headers": Httpheaders; ":keep-alive": boolean; ":method": string; ":path": string; ":query": string; ":tls-conn"?: tls.Tlsconnection | null; ":tls-epoch"?: bigint | null; ":tls-gate"?: Pid<TlsGateCmd> | null; ":tls-owner"?: Pid<TlsGateAns> | null; ":version": string; ":write-timeout-ms": bigint }>): boolean {
  return r.get(sym(":keep-alive")) as boolean;
}

