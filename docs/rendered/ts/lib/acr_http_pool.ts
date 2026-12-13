// [Alien pure view (ts) | 112 fns, 17 structs | 70 effectful]
// effects: spawn=4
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

import * as res from "./result";

import * as net from "./acr_net";

import * as tls from "./acr_tls";

import * as asn1 from "./acr_tls_asn1";

import * as psk from "./acr_tls_psk";

import * as hp from "./acr_http_parse";

import * as hc from "./acr_http_client";

import * as h2 from "./acr_h2";

import * as gt from "./acr_grpc_tls";

export namespace acr_http_pool {
  // export: httppoolopts, make-httppoolopts, httppoolopts-max-conns-per-origin, httppoolopts-max-idle-ms, httppoolopts-request-timeout-ms, httppoolopts-max-concurrent-streams, httppoolopts-tls-opts, httppoolresp, make-httppoolresp, httppoolresp-status, httppoolresp-headers, httppoolresp-body, httppoolresp-reused, httppoolresp-resumed, httppoolresp-protocol, httppoolstats, make-httppoolstats, httppoolstats-requests, httppoolstats-connects, httppoolstats-reuses, httppoolstats-stale-retries, httppoolstats-idle-evictions, httppoolstats-psk-resumptions, httppoolstats-psk-tickets-cached, httppoolstats-h2-conns-opened, httppoolstats-h2-streams-muxed, httppoolstats-idle-conns, httppoolstats-active-conns, httppool, httppooldial, make-httppooldial, httppooldial-dial-ip, httppooldial-authority, httppooldial-partition-key, httppooldial-tls-opts, httppooldial-max-response-bytes, http-pool-default-opts, http-pool-new, http-pool-request, http-pool-request-opts, http-pool-dial, http-pool-dial-error, http-pool-request-pinned, http-pool-stats, http-pool-close, httppoolreqopts, make-httppoolreqopts, httppoolreqopts-p, httppoolreqopts-deadline-ns, httppoolreqopts-max-header-bytes, httppoolreqopts-max-response-bytes, httppoolreqopts-no-reuse, http-pool-req-opts-default, httppoolrespex, make-httppoolrespex, httppoolrespex-p, httppoolrespex-status, httppoolrespex-header-list, httppoolrespex-head-bytes, httppoolrespex-body, httppoolerr, poolerrinvalid, poolerrtrust, poolerrconnect, poolerrtlsorconnect, poolerrreset0, poolerrreset, poolerrtimeout, poolerrheadtoolarge, poolerrbodytoolarge, poolerrprotocol, poolerrbusy, poolerrclosed, http-pool-request-pinned-ex

  /** Heterogeneous response map value type returned by acr_http_client readers. */
  export type RespVal = bigint | string | ReadonlyMap<string, string>;

  /** Pool configuration bounds and default TLS client options. */
  export interface HttpPoolOpts {
    readonly maxConnsPerOrigin: bigint;
    readonly maxIdleMs: bigint;
    readonly requestTimeoutMs: bigint;
    readonly maxConcurrentStreams: bigint;
    readonly tlsOpts: ReadonlyMap<string, string>;
  }

  /** Strongly-typed pooled HTTP/HTTPS/H2 response with reuse, PSK resumption, and protocol telemetry. */
  export interface HttpPoolResp {
    readonly status: bigint;
    readonly headers: ReadonlyMap<string, string>;
    readonly body: string;
    readonly reused: boolean;
    readonly resumed: boolean;
    readonly protocol: string;
  }

  /**
   * Opt-in pinned dial target: dial-ip (IPv4 literal) is dialed verbatim, authority ("host[:port]") is sent as
   * Host / :authority with its host as TLS SNI, partition-key isolates per top-level site, tls-opts overlays the
   * pool TLS options, and max-response-bytes > 0 caps the returned body (0 keeps the 16 MiB reader bound).
   */
  export interface HttpPoolDial {
    readonly dialIp: string;
    readonly authority: string;
    readonly partitionKey: string;
    readonly tlsOpts: ReadonlyMap<string, string>;
    readonly maxResponseBytes: bigint;
  }

  /** Aggregate runtime statistics snapshot returned by http-pool-stats. */
  export interface HttpPoolStats {
    readonly requests: bigint;
    readonly connects: bigint;
    readonly reuses: bigint;
    readonly staleRetries: bigint;
    readonly idleEvictions: bigint;
    readonly pskResumptions: bigint;
    readonly pskTicketsCached: bigint;
    readonly h2ConnsOpened: bigint;
    readonly h2StreamsMuxed: bigint;
    readonly idleConns: bigint;
    readonly activeConns: bigint;
  }

  /** Monotonic checkout token allocator messages. */
  export type TokReply = { tag: "TokVal"; tok: bigint };
  export function TokVal(tok: bigint): TokReply { return { tag: "TokVal", tok }; }

  export type TokCmd = { tag: "TokNext"; replyTo: Pid<TokReply> } | { tag: "TokStop" };
  export function TokNext(replyTo: Pid<TokReply>): TokCmd { return { tag: "TokNext", replyTo }; }
  export function TokStop(): TokCmd { return { tag: "TokStop" }; }

  /** Opaque handle to an actor-supervised connection pool. */
  export interface HttpPool {
    readonly coord: Pid<PoolCmd>;
    readonly tokGen: Pid<TokCmd>;
    readonly opts: HttpPoolOpts;
  }

  /** Default pool configuration: 8 conns/origin, 30 s idle TTL, 10 s request timeout, 100 H2 streams/conn. */
  export function httpPoolDefaultOpts(): HttpPoolOpts {
    return makeHttppoolopts(8n, 30000n, 10000n, 100n, new Map());
  }

  /** Clamp positive option value into [lo, hi], substituting dflt when non-positive. */
  // local
  function clampPos(v: bigint, dflt: bigint, lo: bigint, hi: bigint): bigint {
    const x = ((v > 0n) ? v : dflt);
    if ((x < lo)) {
      return lo;
    } else if ((x > hi)) {
      return hi;
    } else {
      return x;
    }
  }

  /** Normalize user pool options into safe operational bounds. */
  // local
  function normOpts(o: HttpPoolOpts): HttpPoolOpts {
    return makeHttppoolopts(
      clampPos(httppooloptsMaxConnsPerOrigin(o), 8n, 1n, 256n),
      clampPos(httppooloptsMaxIdleMs(o), 30000n, 10n, 86400000n),
      clampPos(httppooloptsRequestTimeoutMs(o), 10000n, 50n, 86400000n),
      clampPos(httppooloptsMaxConcurrentStreams(o), 100n, 1n, 1024n),
      httppooloptsTlsOpts(o)
    );
  }

  /** Actor loop handing out strictly monotonic 64-bit sequence tokens; exits when coord stops or TokStop arrives. */
  // local
  /** @caps !actors */
  function tokGenLoop(seq: bigint, coord: Pid<PoolCmd>): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "TokNext")) {
      const replyTo = __xar_msg.replyTo;
      send(replyTo, TokVal(seq));
      return tokGenLoop(al_wrap((seq + 1n)), coord);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "TokStop")) {
      return sym("stopped");
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      if (al_equal(p, coord)) {
        return sym("stopped");
      }
    }
    return null;
  }

  /** Allocate the next globally unique monotonic token for pool, or -1 if the pool is already stopped. */
  // local
  /** @caps !actors */
  function nextTok(pool: HttpPool): bigint {
    const me: Pid<TokReply> = self();
    send(httppoolTokGen(pool), TokNext(me));
    const __xar_msg = recvTimeout(2000n); // recv-match
    if (__xar_msg === null) {
      return -1n;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "TokVal")) {
        const t0 = __xar_m.tok;
        return t0;
      }
      return null;
    }
  }

  /**
   * Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to the runtime's registration-free liveness probe
   * (no monitor): whether a local pid names a live actor.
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

  /** Compare two ASCII/UTF-8 strings lexicographically by byte value. */
  // local
  function strLtLoop(a: string, b: string, i: bigint, na: bigint, nb: bigint): boolean {
    if (((i >= na) && (i >= nb))) {
      return null;
    } else if ((i >= na)) {
      return true;
    } else if ((i >= nb)) {
      return null;
    } else if ((al_at(a, i) < al_at(b, i))) {
      return true;
    } else if ((al_at(a, i) > al_at(b, i))) {
      return null;
    } else {
      return strLtLoop(a, b, al_wrap((i + 1n)), na, nb);
    }
  }

  /** Reverse-prepend a prefix of (key-str . sym) pairs onto tail in O(1) stack. */
  // local
  function revSymOnto(pre: readonly [string, string][], tail_2: readonly [string, string][]): readonly [string, string][] {
    if ((pre === null)) {
      return tail_2;
    } else {
      return revSymOnto(tail(pre), cons(head(pre), tail_2));
    }
  }

  /** Tail-recursive insertion of (cons key-str sym) into a sorted list ascending by key-str (O(1) stack). */
  // local
  function insertSymKeyLoop(item: [string, string], xs: readonly [string, string][], pre: readonly [string, string][]): readonly [string, string][] {
    if ((xs === null)) {
      return revSymOnto(pre, [item]);
    } else if (al_truthy(strLtLoop(item[0], head(xs)[0], 0n, al_len(item[0]), al_len(head(xs)[0])))) {
      return revSymOnto(pre, cons(item, xs));
    } else {
      return insertSymKeyLoop(item, tail(xs), cons(head(xs), pre));
    }
  }

  /** Insert (cons key-str sym) into a sorted list ascending by key-str. */
  // local
  function insertSymKey(item: [string, string], xs: readonly [string, string][]): readonly [string, string][] {
    return insertSymKeyLoop(item, xs, null);
  }

  /** Sort symbol keys deterministically by their string names. */
  // local
  function sortSymKeys(ks: readonly string[], acc: readonly [string, string][]): readonly [string, string][] {
    if ((ks === null)) {
      return acc;
    } else {
      const k = head(ks);
      return sortSymKeys(tail(ks), insertSymKey(cons(al_str(k), k), acc));
    }
  }

  /** Hash every sorted TLS security option key/value pair into acc. */
  // local
  function hashTlsOptsLoop(m: ReadonlyMap<string, string>, ks: readonly [string, string][], acc: readonly string[]): readonly string[] {
    if ((ks === null)) {
      return reverse(acc);
    } else {
      const k = head(ks)[1];
      const ks0 = head(ks)[0];
      const v = (m.get(k) ?? null);
      return hashTlsOptsLoop(m, tail(ks), cons((sha256(ks0) + sha256(v)), acc));
    }
  }

  /**
   * Compute a canonical 32-byte SHA-256 digest binding scheme, host, port, SNI, ALPN, and ALL TLS security
   * options (excluding transient 'session-ticket and 'timeout-ms) so distinct trust scopes never share conns.
   */
  // local
  function tlsScopeDigest(scheme: string, host: string, port: bigint, topts: ReadonlyMap<string, string>, alpn: string): string {
    const sni = al_map_get_or(topts, sym("sni"), host);
    const insec = (
      al_equal(al_map_get_or(topts, sym("insecure-skip-verify"), "false"), "true")
        ? "true"
        : "false"
    );
    const m0 = mapDel(mapDel(topts, sym("session-ticket")), sym("timeout-ms"));
    const m1 = mapPut(mapPut(mapPut(m0, sym("sni"), sni), sym("alpn"), alpn), sym("insecure-skip-verify"), insec);
    const sorted = sortSymKeys(mapKeys(m1), null);
    const hdr = ("alien-http-pool-tls-scope-v1" + sha256(scheme) + sha256(host) + sha256(al_str(port)));
    const parts = hashTlsOptsLoop(m1, sorted, [hdr]);
    return sha256(bytesConcat(parts));
  }

  /** Canonical origin + security scope key; TLS schemes ("https", "h2") include full TLS scope digest. */
  // local
  function originKeyFor(scheme: string, host: string, port: bigint, topts: ReadonlyMap<string, string>): string {
    if (al_equal(scheme, "https")) {
      return ("https://" + host + ":" + al_str(port) + "#" + tlsScopeDigest("https", host, port, topts, "http/1.1"));
    } else if (al_equal(scheme, "h2")) {
      return ("h2://" + host + ":" + al_str(port) + "#" + tlsScopeDigest("h2", host, port, topts, "h2"));
    } else {
      return (scheme + "://" + host + ":" + al_str(port));
    }
  }

  /** True when s[i, n) holds no control byte, space or DEL (partition keys are opaque visible strings). */
  // local
  function visibleP(s: string, i: bigint, n: bigint): boolean {
    if ((i >= n)) {
      return true;
    } else if (((al_at(s, i) <= 32n) || (al_at(s, i) === 127n))) {
      return null;
    } else {
      return visibleP(s, al_wrap((i + 1n)), n);
    }
  }

  /** Drop every caller header whose OWS-trimmed name is "host" (any case) so only the pinned authority is sent. */
  // local
  function stripHostHeaders(hdrs: ReadonlyMap<string, string>, ks: readonly string[], acc: ReadonlyMap<string, string>): ReadonlyMap<string, string> {
    if ((ks === null)) {
      return acc;
    } else {
      const k = head(ks);
      return stripHostHeaders(hdrs, tail(ks), (
        al_equal(hp.httpAsciiLower(hp.httpTrimOws(k)), "host")
          ? acc
          : mapPut(acc, k, (hdrs.get(k) ?? null))
      ));
    }
  }

  /**
   * Reject caller-controlled HTTP/1.1 framing and connection headers (case-insensitive, OWS-trimmed) so a
   * caller cannot smuggle pipelined requests or desynchronize keep-alive state on a pooled connection.
   */
  // local
  function poolH1HeadersSafeP(headers: ReadonlyMap<string, string>, keys: readonly string[]): boolean {
    if ((keys === null)) {
      return true;
    } else {
      const name = hp.httpAsciiLower(hp.httpTrimOws(head(keys)));
      return (
        (!(al_equal(name, "transfer-encoding") ||
          al_equal(name, "content-length") ||
          al_equal(name, "connection")))
          ? poolH1HeadersSafeP(headers, tail(keys))
          : null
      );
    }
  }

  /**
   * Pool key binding partition-key, scheme, dial-ip, port, authority, body cap (an H2 connection's max-body) and,
   * for TLS, the full TLS scope digest; the "dial:" prefix keeps it disjoint from every legacy origin key.
   */
  // local
  function dialOriginKey(scheme: string, ip: string, port: bigint, auth: string, part: string, topts: ReadonlyMap<string, string>, cap: bigint): string {
    const tlsD = (al_equal(scheme, "https") ? tlsScopeDigest("https", ip, port, topts, "http/1.1") : (al_equal(scheme, "h2") ? tlsScopeDigest("h2", ip, port, topts, "h2") : ""));
    return ("dial:" + scheme + "://" + ip + ":" + al_str(port) + "#" + sha256(
      bytesConcat(
        [
          "alien-http-pool-dial-v1",
          sha256(scheme),
          sha256(ip),
          sha256(al_str(port)),
          sha256(auth),
          sha256(part),
          sha256(tlsD),
          sha256(al_str(cap))
        ]
      )
    ));
  }

  /** One idle HTTP/1.1 or HTTPS connection awaiting reuse before its expiry deadline. */
  export type IdleConn = { tag: "IdleTcp"; fd: bigint; expiresNs: bigint } | { tag: "IdleTls"; conn: tls.Tlsconnection; expiresNs: bigint };
  export function IdleTcp(fd: bigint, expiresNs: bigint): IdleConn { return { tag: "IdleTcp", fd, expiresNs }; }
  export function IdleTls(conn: tls.Tlsconnection, expiresNs: bigint): IdleConn { return { tag: "IdleTls", conn, expiresNs }; }

  /** One active multiplexed HTTP/2 client connection for an h2c/h2 origin (draining stops new checkouts). */
  export interface H2Slot {
    readonly id: bigint;
    readonly client: h2.H2client;
    readonly inFlight: bigint;
    readonly lastUsedNs: bigint;
    readonly draining: boolean;
  }

  /** A lease retains the generation-checked TCP handle, even as the borrower spends TLS epochs. */
  export type PoolLease = { tag: "LeaseH1"; origin: string; handle: bigint | null } | { tag: "LeaseH2Conn"; origin: string } | { tag: "LeaseH2Stream"; origin: string; slotId: bigint };
  export function LeaseH1(origin: string, handle: bigint | null): PoolLease { return { tag: "LeaseH1", origin, handle }; }
  export function LeaseH2Conn(origin: string): PoolLease { return { tag: "LeaseH2Conn", origin }; }
  export function LeaseH2Stream(origin: string, slotId: bigint): PoolLease { return { tag: "LeaseH2Stream", origin, slotId }; }

  /** Replies sent from the pool coordinator to caller actors. */
  export type PoolReply = { tag: "CheckoutTcp"; tok: bigint; fd: bigint } | { tag: "CheckoutTls"; tok: bigint; conn: tls.Tlsconnection; ticket: string } | { tag: "CheckoutFresh"; tok: bigint; ticket: string } | { tag: "H1Opened"; tok: bigint; conn: hp.Dlsrc | null } | { tag: "CheckoutH2Use"; tok: bigint; slotId: bigint; client: h2.H2client; reused: boolean } | { tag: "CheckoutH2Connect"; tok: bigint; ticket: string } | { tag: "CheckoutDenied"; tok: bigint; reason: string } | { tag: "PoolCancelAck"; tok: bigint } | { tag: "PoolStatsRes"; tok: bigint; stats: HttpPoolStats } | { tag: "PoolAck"; tok: bigint; ok: boolean };
  export function CheckoutTcp(tok: bigint, fd: bigint): PoolReply { return { tag: "CheckoutTcp", tok, fd }; }
  export function CheckoutTls(tok: bigint, conn: tls.Tlsconnection, ticket: string): PoolReply { return { tag: "CheckoutTls", tok, conn, ticket }; }
  export function CheckoutFresh(tok: bigint, ticket: string): PoolReply { return { tag: "CheckoutFresh", tok, ticket }; }
  export function H1Opened(tok: bigint, conn: hp.Dlsrc | null): PoolReply { return { tag: "H1Opened", tok, conn }; }
  export function CheckoutH2Use(tok: bigint, slotId: bigint, client: h2.H2client, reused: boolean): PoolReply { return { tag: "CheckoutH2Use", tok, slotId, client, reused }; }
  export function CheckoutH2Connect(tok: bigint, ticket: string): PoolReply { return { tag: "CheckoutH2Connect", tok, ticket }; }
  export function CheckoutDenied(tok: bigint, reason: string): PoolReply { return { tag: "CheckoutDenied", tok, reason }; }
  export function PoolCancelAck(tok: bigint): PoolReply { return { tag: "PoolCancelAck", tok }; }
  export function PoolStatsRes(tok: bigint, stats: HttpPoolStats): PoolReply { return { tag: "PoolStatsRes", tok, stats }; }
  export function PoolAck(tok: bigint, ok: boolean): PoolReply { return { tag: "PoolAck", tok, ok }; }

  /** Commands accepted by the pool coordinator actor. */
  export type PoolCmd = { tag: "PoolCheckout"; origin: string; h2P: boolean; replyTo: Pid<PoolReply>; tok: bigint } | { tag: "PoolWaitCancel"; origin: string; h2P: boolean; replyTo: Pid<PoolReply>; tok: bigint } | { tag: "PoolH1Opened"; holder: Pid<PoolReply>; tok: bigint; conn: hp.Dlsrc | null } | { tag: "PoolReleaseH1"; origin: string; conn: IdleConn | null; connected: boolean; resumed: boolean; staleRetry: boolean; ticket: string; holder: Pid<PoolReply>; tok: bigint } | { tag: "PoolH2Register"; origin: string; client: h2.H2client | null; resumed: boolean; ticket: string; replyTo: Pid<PoolReply>; connTok: bigint; regTok: bigint } | { tag: "PoolH2Done"; origin: string; slotId: bigint; health: string; staleRetry: boolean; holder: Pid<PoolReply>; tok: bigint } | { tag: "PoolStatsReq"; replyTo: Pid<PoolReply>; tok: bigint } | { tag: "PoolClose"; replyTo: Pid<PoolReply>; tok: bigint };
  export function PoolCheckout(origin: string, h2P: boolean, replyTo: Pid<PoolReply>, tok: bigint): PoolCmd { return { tag: "PoolCheckout", origin, h2P, replyTo, tok }; }
  export function PoolWaitCancel(origin: string, h2P: boolean, replyTo: Pid<PoolReply>, tok: bigint): PoolCmd { return { tag: "PoolWaitCancel", origin, h2P, replyTo, tok }; }
  export function PoolH1Opened(holder: Pid<PoolReply>, tok: bigint, conn: hp.Dlsrc | null): PoolCmd { return { tag: "PoolH1Opened", holder, tok, conn }; }
  export function PoolReleaseH1(origin: string, conn: IdleConn | null, connected: boolean, resumed: boolean, staleRetry: boolean, ticket: string, holder: Pid<PoolReply>, tok: bigint): PoolCmd { return { tag: "PoolReleaseH1", origin, conn, connected, resumed, staleRetry, ticket, holder, tok }; }
  export function PoolH2Register(origin: string, client: h2.H2client | null, resumed: boolean, ticket: string, replyTo: Pid<PoolReply>, connTok: bigint, regTok: bigint): PoolCmd { return { tag: "PoolH2Register", origin, client, resumed, ticket, replyTo, connTok, regTok }; }
  export function PoolH2Done(origin: string, slotId: bigint, health: string, staleRetry: boolean, holder: Pid<PoolReply>, tok: bigint): PoolCmd { return { tag: "PoolH2Done", origin, slotId, health, staleRetry, holder, tok }; }
  export function PoolStatsReq(replyTo: Pid<PoolReply>, tok: bigint): PoolCmd { return { tag: "PoolStatsReq", replyTo, tok }; }
  export function PoolClose(replyTo: Pid<PoolReply>, tok: bigint): PoolCmd { return { tag: "PoolClose", replyTo, tok }; }

  /** Per-origin state: HTTP/1.1+HTTPS idle queue, active count, H2 slots, PSK ticket, and waiters. */
  export interface OriginSt {
    readonly idle: readonly IdleConn[];
    readonly active: bigint;
    readonly waiters: readonly [Pid<PoolReply>, bigint][];
    readonly h2Slots: readonly H2Slot[];
    readonly h2Connecting: bigint;
    readonly h2Waiters: readonly [Pid<PoolReply>, bigint][];
    readonly ticket: string;
  }

  /** Complete pool coordinator state including active holder leases, monitored PIDs, and graceful-close drain state. */
  export interface PoolSt {
    readonly opts: HttpPoolOpts;
    readonly origins: ReadonlyMap<string, OriginSt>;
    readonly leases: ReadonlyMap<Pid<PoolReply>, ReadonlyMap<bigint, PoolLease>>;
    readonly monitored: ReadonlyMap<Pid<PoolReply>, boolean>;
    readonly closing: boolean;
    readonly closeWaiters: readonly [Pid<PoolReply>, bigint][];
    readonly nextH2Id: bigint;
    readonly requests: bigint;
    readonly connects: bigint;
    readonly reuses: bigint;
    readonly staleRetries: bigint;
    readonly idleEvictions: bigint;
    readonly pskResumptions: bigint;
    readonly h2ConnsOpened: bigint;
    readonly h2StreamsMuxed: bigint;
  }

  /** Empty per-origin state record. */
  // local
  function emptyOrigin(): OriginSt {
    return makeOriginst(null, 0n, null, null, 0n, null, "");
  }

  /** True when method is safe for one transparent retry after a 0-byte stale keep-alive EOF/reset. */
  // local
  function idempotentMethodP(method: string): boolean {
    return (
      al_equal(method, "GET") ||
      (al_equal(method, "HEAD") || (al_equal(method, "PUT") || al_equal(method, "DELETE")))
    );
  }

  /** Remaining milliseconds until deadline-ns (0 when expired). */
  // local
  /** @caps !io */
  function msLeft(deadlineNs: bigint): bigint {
    const rem = al_wrap((deadlineNs - net.acrMonotonicNs()));
    if ((rem <= 0n)) {
      return 0n;
    } else {
      return al_wrap(al_div(al_wrap((rem + 999999n)), 1000000n));
    }
  }

  /** Safe send ignoring full/dead mailboxes on cleanup or cancel paths. */
  // local
  /** @caps (!actors !try) */
  function safeSend<M>(to_2: Pid<M>, msg: M): boolean {
    const r = xaTry(
      ((): boolean => {
        send(to_2, msg);
        return true;
      })
    );
    return (vecp(r) && al_eq(al_at(r, 0n), sym("ok")));
  }

  /** Close one IdleConn (plain TCP fd or TLSConnection) cleanly. */
  // local
  /** @caps (!io !try) */
  function closeIdleConn(c: IdleConn): boolean {
    const __xar_m = c;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "IdleTcp")) {
      const fd = __xar_m.fd;
      return net.acrTcpClose(fd);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "IdleTls")) {
      const conn = __xar_m.conn;
      const _ = xaTry(
        ((): boolean => {
          return tls.acrTlsClose(conn);
        })
      );
      return true;
    }
    return null;
  }

  /** Close one H2Client asynchronously so the coordinator never blocks on transport teardown. */
  // local
  /** @caps (!io !actors !try) */
  function closeH2Async(cli: h2.H2client): boolean {
    spawn(
      (() => {
        xaTry(
          ((): boolean => {
            return h2.acrH2Close(cli);
          })
        );
        return sym("closed");
      }),
      null
    );
    return true;
  }

  /** Extract the stable transport handle without relying on an old TLS epoch to close it. */
  // local
  function srcHandle(s: hp.Dlsrc): bigint {
    const __xar_m = s;
    if (false) {
      return fd;
    }
    if (false) {
      const __xar_m_2 = tc;
      if (false) {
        return fd;
      }
      return null;
    }
    return null;
  }

  /** The handle remains safe to close after another path closes the same generation. */
  // local
  function idleHandle(c: IdleConn): bigint {
    const __xar_m = c;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "IdleTcp")) {
      const fd = __xar_m.fd;
      return fd;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "IdleTls")) {
      const tc = __xar_m.conn;
      return srcHandle(hp.dltls(tc));
    }
    return null;
  }

  /** Expiry timestamp in ns of an IdleConn. */
  // local
  function idleExpires(c: IdleConn): bigint {
    const __xar_m = c;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "IdleTcp")) {
      const exp = __xar_m.expiresNs;
      return exp;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "IdleTls")) {
      const exp = __xar_m.expiresNs;
      return exp;
    }
    return null;
  }

  /** Close every IdleConn in xs and return the count closed. */
  // local
  /** @caps (!io !try) */
  function closeIdleList(xs: readonly IdleConn[], acc: bigint): bigint {
    if ((xs === null)) {
      return acc;
    } else {
      closeIdleConn(head(xs));
      return closeIdleList(tail(xs), al_wrap((acc + 1n)));
    }
  }

  /** Partition idle entries into unexpired (kept in order) and expired (closed immediately). */
  // local
  /** @caps (!io !try) */
  function pruneIdleList(xs: readonly IdleConn[], now: bigint, keep: readonly IdleConn[], evicted: bigint): [readonly IdleConn[], bigint] {
    if ((xs === null)) {
      return cons(reverse(keep), evicted);
    } else {
      const c = head(xs);
      if ((idleExpires(c) <= now)) {
        closeIdleConn(c);
        return pruneIdleList(tail(xs), now, keep, al_wrap((evicted + 1n)));
      } else {
        return pruneIdleList(tail(xs), now, cons(c, keep), evicted);
      }
    }
  }

  /** Evict idle H2 slots (in-flight == 0) that are past idle-ns or draining; returns (cons kept evicted). */
  // local
  /** @caps (!io !actors !try) */
  function pruneH2Slots(slots: readonly H2Slot[], now: bigint, idleNs: bigint, keep: readonly H2Slot[], evicted: bigint): [readonly H2Slot[], bigint] {
    if ((slots === null)) {
      return cons(reverse(keep), evicted);
    } else {
      const s = head(slots);
      if (((h2slotInFlight(s) === 0n) &&
        (al_truthy(h2slotDraining(s)) || (al_wrap((h2slotLastUsedNs(s) + idleNs)) <= now)))) {
        closeH2Async(h2slotClient(s));
        return pruneH2Slots(tail(slots), now, idleNs, keep, al_wrap((evicted + 1n)));
      } else {
        return pruneH2Slots(tail(slots), now, idleNs, cons(s, keep), evicted);
      }
    }
  }

  /** No outstanding work can depend on an origin once its leases and waiters are gone. */
  // local
  function originQuiescentP(o: OriginSt): boolean {
    return (
      (originstActive(o) === 0n)
        ? (
          (originstH2Connecting(o) === 0n)
            ? (
              (originstWaiters(o) === null)
                ? ((originstH2Waiters(o) === null) ? h2SlotsIdleP(originstH2Slots(o)) : null)
                : null
            )
            : null
        )
        : null
    );
  }

  /** Do not evict an H2 origin while any multiplexed stream still uses it. */
  // local
  function h2SlotsIdleP(xs: readonly H2Slot[]): boolean {
    return ((xs === null) ? true : ((h2slotInFlight(head(xs)) === 0n) ? h2SlotsIdleP(tail(xs)) : null));
  }

  /** Evict expired connections and tickets, then drop origins with no remaining state. */
  // local
  /** @caps (!io !actors !try) */
  function pruneAllOrigins(st: PoolSt, ks: readonly string[], now: bigint): PoolSt {
    if ((ks === null)) {
      return st;
    } else {
      const k = head(ks);
      const o = (poolstOrigins(st).get(k) ?? null);
      const idleNs = al_wrap((httppooloptsMaxIdleMs(poolstOpts(st)) * 1000000n));
      const pr1 = pruneIdleList(originstIdle(o), now, null, 0n);
      const pr2 = pruneH2Slots(originstH2Slots(o), now, idleNs, null, 0n);
      const ticket = freshTicketOrEmpty(originstTicket(o));
      const o1 = originstWithTicket(originstWithH2Slots(originstWithIdle(o, pr1[0]), pr2[0]), ticket);
      const ev = al_wrap((pr1[1] + pr2[1]));
      const empty = (
        (pr1[0] === null)
          ? ((pr2[0] === null) ? (al_equal(ticket, "") ? originQuiescentP(o1) : null) : null)
          : null
      );
      const origins = poolstOrigins(st);
      const st1 = poolstWithIdleEvictions(
        poolstWithOrigins(st, (al_truthy(empty) ? mapDel(origins, k) : mapPut(origins, k, o1))),
        al_wrap((poolstIdleEvictions(st) + ev))
      );
      return pruneAllOrigins(st1, tail(ks), now);
    }
  }

  /** Bound retained origin keys, including those holding only idle sockets or TLS tickets. */
  // local
  function maxOrigins(): bigint {
    return 256n;
  }

  /** Evict one quiescent origin under table pressure, even if it still has idle sockets or a fresh ticket. */
  // local
  /** @caps (!io !actors !try) */
  function evictOrigin(st: PoolSt, ks: readonly string[]): PoolSt {
    if ((ks === null)) {
      return st;
    } else {
      const os = poolstOrigins(st);
      const k = head(ks);
      const o = (os.get(k) ?? null);
      if ((!al_truthy(originQuiescentP(o)))) {
        return evictOrigin(st, tail(ks));
      } else {
        const h1 = closeIdleList(originstIdle(o), 0n);
        const h2_2 = originstH2Slots(o);
        drainH2SlotsOnClose(h2_2, null);
        return poolstWithIdleEvictions(
          poolstWithOrigins(st, mapDel(os, k)),
          al_wrap((poolstIdleEvictions(st) + al_wrap((h1 + al_len(h2_2)))))
        );
      }
    }
  }

  /** Earliest idle expiry timestamp across a single H1 idle list. */
  // local
  function minIdleExp(xs: readonly IdleConn[], best: bigint): bigint {
    if ((xs === null)) {
      return best;
    } else {
      const e = idleExpires(head(xs));
      return minIdleExp(tail(xs), (((best === 0n) || (e < best)) ? e : best));
    }
  }

  /** Earliest idle expiry timestamp across idle (in-flight == 0) H2 slots. */
  // local
  function minH2Exp(slots: readonly H2Slot[], idleNs: bigint, best: bigint): bigint {
    if ((slots === null)) {
      return best;
    } else {
      const s = head(slots);
      if ((h2slotInFlight(s) === 0n)) {
        const e = al_wrap((h2slotLastUsedNs(s) + idleNs));
        return minH2Exp(tail(slots), idleNs, (((best === 0n) || (e < best)) ? e : best));
      } else {
        return minH2Exp(tail(slots), idleNs, best);
      }
    }
  }

  /** Earliest idle expiry timestamp across all origins (0 when no idle connections exist). */
  // local
  function nextEvictNs(origins: ReadonlyMap<string, OriginSt>, ks: readonly string[], idleNs: bigint, best: bigint): bigint {
    if ((ks === null)) {
      return best;
    } else {
      const o = (origins.get(head(ks)) ?? null);
      const b1 = minIdleExp(originstIdle(o), best);
      const b2 = minH2Exp(originstH2Slots(o), idleNs, b1);
      return nextEvictNs(origins, tail(ks), idleNs, b2);
    }
  }

  /** Remove a waiter matching both reply-to pid and tok from a waiter queue. */
  // local
  function dropWaiter(ws: readonly [Pid<PoolReply>, bigint][], who: Pid<PoolReply>, tok: bigint, acc: readonly [Pid<PoolReply>, bigint][]): readonly [Pid<PoolReply>, bigint][] {
    if ((ws === null)) {
      return reverse(acc);
    } else if ((al_equal(head(ws)[0], who) && (head(ws)[1] === tok))) {
      return dropWaiter(tail(ws), who, tok, acc);
    } else {
      return dropWaiter(tail(ws), who, tok, cons(head(ws), acc));
    }
  }

  /** Remove every waiter belonging to exited actor who from a waiter queue. */
  // local
  function dropWaitersOf(ws: readonly [Pid<PoolReply>, bigint][], who: Pid<PoolReply>, acc: readonly [Pid<PoolReply>, bigint][]): readonly [Pid<PoolReply>, bigint][] {
    if ((ws === null)) {
      return reverse(acc);
    } else if (al_equal(head(ws)[0], who)) {
      return dropWaitersOf(tail(ws), who, acc);
    } else {
      return dropWaitersOf(tail(ws), who, cons(head(ws), acc));
    }
  }

  /** Reply CheckoutDenied to every waiting actor in ws. */
  // local
  /** @caps (!actors !try) */
  function failWaiters(ws: readonly [Pid<PoolReply>, bigint][], reason: string): boolean {
    if ((ws === null)) {
      return true;
    } else {
      safeSend(head(ws)[0], CheckoutDenied(head(ws)[1], reason));
      return failWaiters(tail(ws), reason);
    }
  }

  /** Reply PoolAck to every pending PoolClose caller. */
  // local
  /** @caps (!actors !try) */
  function ackCloseWaiters(ws: readonly [Pid<PoolReply>, bigint][], ok: boolean): boolean {
    if ((ws === null)) {
      return true;
    } else {
      safeSend(head(ws)[0], PoolAck(head(ws)[1], ok));
      return ackCloseWaiters(tail(ws), ok);
    }
  }

  /** Close idle H2 slots immediately and mark busy H2 slots as draining during PoolClose. */
  // local
  /** @caps (!io !actors !try) */
  function drainH2SlotsOnClose(slots: readonly H2Slot[], keep: readonly H2Slot[]): readonly H2Slot[] {
    if ((slots === null)) {
      return reverse(keep);
    } else {
      const s = head(slots);
      if ((h2slotInFlight(s) === 0n)) {
        closeH2Async(h2slotClient(s));
        return drainH2SlotsOnClose(tail(slots), keep);
      } else {
        return drainH2SlotsOnClose(tail(slots), cons(h2slotWithDraining(s, true), keep));
      }
    }
  }

  /** Begin graceful close across all origins: close idle conns/H2 slots, mark busy H2 draining, fail waiters. */
  // local
  /** @caps (!io !actors !try) */
  function beginCloseOrigins(origins: ReadonlyMap<string, OriginSt>, ks: readonly string[]): ReadonlyMap<string, OriginSt> {
    if ((ks === null)) {
      return origins;
    } else {
      const k = head(ks);
      const o = (origins.get(k) ?? null);
      closeIdleList(originstIdle(o), 0n);
      failWaiters(originstWaiters(o), "pool closed");
      failWaiters(originstH2Waiters(o), "pool closed");
      const remH2 = drainH2SlotsOnClose(originstH2Slots(o), null);
      const o1 = originstWithH2Waiters(
        originstWithH2Slots(originstWithWaiters(originstWithIdle(o, null), null), remH2),
        null
      );
      return beginCloseOrigins(mapPut(origins, k, o1), tail(ks));
    }
  }

  /** True when zero in-flight H1 requests, zero H2 connects, and zero busy H2 slots remain across all origins. */
  // local
  function originsDrainedP(origins: ReadonlyMap<string, OriginSt>, ks: readonly string[]): boolean {
    if ((ks === null)) {
      return true;
    } else {
      const o = (origins.get(head(ks)) ?? null);
      if (((originstActive(o) > 0n) || (originstH2Connecting(o) > 0n) || (!(originstH2Slots(o) === null)))) {
        return null;
      } else {
        return originsDrainedP(origins, tail(ks));
      }
    }
  }

  /** Record a holder's active lease, monitoring each caller PID at most once until its 'down arrives. */
  // local
  /** @caps !actors */
  function trackLease(st: PoolSt, holder: Pid<PoolReply>, tok: bigint, lease: PoolLease): PoolSt {
    const ls = poolstLeases(st);
    const hm = al_map_get_or(ls, holder, null);
    const mon = poolstMonitored(st);
    const st0 = (
      mon.has(holder)
        ? st
        : (() => {
          monitor(holder);
          return poolstWithMonitored(st, mapPut(mon, holder, true));
        })()
    );
    return poolstWithLeases(st0, mapPut(ls, holder, mapPut(((hm === null) ? new Map() : hm), tok, lease)));
  }

  /** Look up the lease before accepting a socket from a fresh connector or releasing a handle. */
  // local
  function holderLease(st: PoolSt, holder: Pid<PoolReply>, tok: bigint): PoolLease | null {
    const hm = al_map_get_or(poolstLeases(st), holder, null);
    if ((hm === null)) {
      return null;
    } else {
      return al_map_get_or(hm, tok, null);
    }
  }

  /** Remove a holder's lease for tok; returns (cons updated-st found-bool). */
  // local
  function untrackLease(st: PoolSt, holder: Pid<PoolReply>, tok: bigint): [PoolSt, boolean] {
    const ls = poolstLeases(st);
    const hm = al_map_get_or(ls, holder, null);
    if (((hm === null) || (!hm.has(tok)))) {
      return cons(st, null);
    } else {
      const hm1 = mapDel(hm, tok);
      const ls1 = ((al_len(hm1) === 0n) ? mapDel(ls, holder) : mapPut(ls, holder, hm1));
      return cons(poolstWithLeases(st, ls1), true);
    }
  }

  /** Aggregate idle/active/ticket counts across origins for http-pool-stats. */
  // local
  function sumOriginCounts(origins: ReadonlyMap<string, OriginSt>, ks: readonly string[], idleC: bigint, actC: bigint, tktC: bigint): [bigint, bigint, bigint] {
    if ((ks === null)) {
      return [idleC, actC, tktC];
    } else {
      const o = (origins.get(head(ks)) ?? null);
      const ic = al_wrap((idleC + al_len(originstIdle(o))));
      const ac = al_wrap((actC + al_wrap((originstActive(o) + al_len(originstH2Slots(o))))));
      const tc = ((al_len(originstTicket(o)) > 0n) ? al_wrap((tktC + 1n)) : tktC);
      return sumOriginCounts(origins, tail(ks), ic, ac, tc);
    }
  }

  /** Build an HttpPoolStats snapshot from current coordinator state. */
  // local
  function buildStats(st: PoolSt): HttpPoolStats {
    const c = sumOriginCounts(poolstOrigins(st), mapKeys(poolstOrigins(st)), 0n, 0n, 0n);
    return makeHttppoolstats(
      poolstRequests(st),
      poolstConnects(st),
      poolstReuses(st),
      poolstStaleRetries(st),
      poolstIdleEvictions(st),
      poolstPskResumptions(st),
      al_at(c, 2n),
      poolstH2ConnsOpened(st),
      poolstH2StreamsMuxed(st),
      al_at(c, 0n),
      al_at(c, 1n)
    );
  }

  /** Count non-draining H2 slots for an origin. */
  // local
  function h2LiveSlotCount(slots: readonly H2Slot[], acc: bigint): bigint {
    if ((slots === null)) {
      return acc;
    } else {
      return h2LiveSlotCount(tail(slots), (al_truthy(h2slotDraining(head(slots))) ? acc : al_wrap((acc + 1n))));
    }
  }

  /** Find the first non-draining H2Slot with in-flight < max-streams, returning (cons matched updated-slots). */
  // local
  function h2AcquireSlot(slots: readonly H2Slot[], maxS: bigint, now: bigint, acc: readonly H2Slot[]): [H2Slot | null, readonly H2Slot[]] {
    if ((slots === null)) {
      return cons(null, reverse(acc));
    } else {
      const s = head(slots);
      if (((!al_truthy(h2slotDraining(s))) && (h2slotInFlight(s) < maxS))) {
        const s1 = h2slotWithLastUsedNs(h2slotWithInFlight(s, al_wrap((h2slotInFlight(s) + 1n))), now);
        return cons(s1, append(reverse(acc), cons(s1, tail(slots))));
      } else {
        return h2AcquireSlot(tail(slots), maxS, now, cons(s, acc));
      }
    }
  }

  /** Transfer a checked-out connection without dropping the coordinator's closeable reference. */
  // local
  /** @caps (!actors !try) */
  function grantH1(st: PoolSt, origin: string, holder: Pid<PoolReply>, tok: bigint, c: IdleConn | null, ticket: string): [PoolSt, boolean] {
    const next = trackLease(st, holder, tok, LeaseH1(origin, ((c === null) ? null : idleHandle(c))));
    const ok = (
      al_truthy(__acr_rt_pid_alive(holder))
        ? (() => {
          const __xar_m = c;
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "IdleTcp")) {
            const fd = __xar_m.fd;
            return safeSend(holder, CheckoutTcp(tok, fd));
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "IdleTls")) {
            const tc = __xar_m.conn;
            return safeSend(holder, CheckoutTls(tok, tc, ticket));
          }
          return safeSend(holder, CheckoutFresh(tok, ticket));
        })()
        : null
    );
    return cons(next, ok);
  }

  /** Abandon an undelivered grant; close the handle before freeing the slot. */
  // local
  /** @caps (!io !actors !try) */
  function abandonH1(st: PoolSt, origin: string, holder: Pid<PoolReply>, tok: bigint, handle: bigint | null): PoolSt {
    if ((handle === null)) {
      null;
    } else {
      net.acrTcpClose(handle);
    }
    return releaseH1Core(head(untrackLease(st, holder, tok)), origin, null);
  }

  /** Handle an HTTP/1.1 or HTTPS checkout request for origin. */
  // local
  /** @caps (!io !actors !try) */
  function coordCheckoutH1(st: PoolSt, origin: string, replyTo: Pid<PoolReply>, tok: bigint, now: bigint): PoolSt {
    if (al_truthy(poolstClosing(st))) {
      safeSend(replyTo, CheckoutDenied(tok, "pool closed"));
      return st;
    } else {
      const o0 = al_map_get_or(poolstOrigins(st), origin, emptyOrigin());
      const pr = pruneIdleList(originstIdle(o0), now, null, 0n);
      const o = originstWithIdle(o0, pr[0]);
      const st0 = poolstWithIdleEvictions(
        poolstWithRequests(st, al_wrap((poolstRequests(st) + 1n))),
        al_wrap((poolstIdleEvictions(st) + pr[1]))
      );
      const idle = originstIdle(o);
      const maxC = httppooloptsMaxConnsPerOrigin(poolstOpts(st0));
      if ((!(idle === null))) {
        const c = head(idle);
        const o1 = originstWithActive(originstWithIdle(o, tail(idle)), al_wrap((originstActive(o) + 1n)));
        const st1 = poolstWithReuses(
          poolstWithOrigins(st0, mapPut(poolstOrigins(st0), origin, o1)),
          al_wrap((poolstReuses(st0) + 1n))
        );
        const g = grantH1(st1, origin, replyTo, tok, c, originstTicket(o));
        if (al_truthy(g[1])) {
          return g[0];
        } else {
          return abandonH1(g[0], origin, replyTo, tok, idleHandle(c));
        }
      } else if ((originstActive(o) < maxC)) {
        const o1 = originstWithActive(o, al_wrap((originstActive(o) + 1n)));
        const st1 = poolstWithOrigins(st0, mapPut(poolstOrigins(st0), origin, o1));
        const g = grantH1(st1, origin, replyTo, tok, null, originstTicket(o));
        if (al_truthy(g[1])) {
          return g[0];
        } else {
          return abandonH1(g[0], origin, replyTo, tok, null);
        }
      } else if (al_truthy(__acr_rt_pid_alive(replyTo))) {
        const o1 = originstWithWaiters(o, append(originstWaiters(o), [cons(replyTo, tok)]));
        return poolstWithOrigins(st0, mapPut(poolstOrigins(st0), origin, o1));
      } else {
        return st0;
      }
    }
  }

  /** Handle an H2 (h2c or h2 over TLS) checkout request for origin, sharing non-draining slots up to max-streams. */
  // local
  /** @caps (!actors !try) */
  function coordCheckoutH2(st: PoolSt, origin: string, replyTo: Pid<PoolReply>, tok: bigint, now: bigint): PoolSt {
    if (al_truthy(poolstClosing(st))) {
      safeSend(replyTo, CheckoutDenied(tok, "pool closed"));
      return st;
    } else {
      const o = al_map_get_or(poolstOrigins(st), origin, emptyOrigin());
      const st0 = poolstWithRequests(st, al_wrap((poolstRequests(st) + 1n)));
      const maxC = httppooloptsMaxConnsPerOrigin(poolstOpts(st0));
      const maxS = httppooloptsMaxConcurrentStreams(poolstOpts(st0));
      const liveCnt = h2LiveSlotCount(originstH2Slots(o), 0n);
      const acq = h2AcquireSlot(originstH2Slots(o), maxS, now, null);
      const slot = acq[0];
      if ((!al_truthy(__acr_rt_pid_alive(replyTo)))) {
        return st0;
      } else if ((!(slot === null))) {
        if (al_truthy(safeSend(replyTo, CheckoutH2Use(tok, h2slotId(slot), h2slotClient(slot), true)))) {
          return trackLease(poolstWithH2StreamsMuxed(
            poolstWithReuses(
              poolstWithOrigins(st0, mapPut(poolstOrigins(st0), origin, originstWithH2Slots(o, acq[1]))),
              al_wrap((poolstReuses(st0) + 1n))
            ),
            al_wrap((poolstH2StreamsMuxed(st0) + 1n))
          ), replyTo, tok, LeaseH2Stream(origin, h2slotId(slot)));
        } else {
          return st0;
        }
      } else if (((liveCnt === 0n) && (originstH2Connecting(o) > 0n))) {
        const o1 = originstWithH2Waiters(o, append(originstH2Waiters(o), [cons(replyTo, tok)]));
        return poolstWithOrigins(st0, mapPut(poolstOrigins(st0), origin, o1));
      } else if ((al_wrap((liveCnt + originstH2Connecting(o))) < maxC)) {
        if (al_truthy(safeSend(replyTo, CheckoutH2Connect(tok, originstTicket(o))))) {
          const o1 = originstWithH2Connecting(o, al_wrap((originstH2Connecting(o) + 1n)));
          return trackLease(poolstWithOrigins(st0, mapPut(poolstOrigins(st0), origin, o1)), replyTo, tok, LeaseH2Conn(origin));
        } else {
          return st0;
        }
      } else {
        const o1 = originstWithH2Waiters(o, append(originstH2Waiters(o), [cons(replyTo, tok)]));
        return poolstWithOrigins(st0, mapPut(poolstOrigins(st0), origin, o1));
      }
    }
  }

  /** Dispatch waiting H2 actors onto available non-draining slots or allow one to open a fresh H2 connection. */
  // local
  /** @caps (!actors !try) */
  function h2WakeWaiters(st: PoolSt, origin: string, o: OriginSt, now: bigint): PoolSt {
    const ws = originstH2Waiters(o);
    if (((ws === null) || al_truthy(poolstClosing(st)))) {
      return poolstWithOrigins(st, mapPut(poolstOrigins(st), origin, o));
    } else {
      const w = head(ws);
      const maxS = httppooloptsMaxConcurrentStreams(poolstOpts(st));
      const maxC = httppooloptsMaxConnsPerOrigin(poolstOpts(st));
      const liveCnt = h2LiveSlotCount(originstH2Slots(o), 0n);
      const acq = h2AcquireSlot(originstH2Slots(o), maxS, now, null);
      const slot = acq[0];
      if ((!al_truthy(__acr_rt_pid_alive(head(w))))) {
        return h2WakeWaiters(st, origin, originstWithH2Waiters(o, tail(ws)), now);
      } else if ((!(slot === null))) {
        if (al_truthy(safeSend(head(w), CheckoutH2Use(tail(w), h2slotId(slot), h2slotClient(slot), true)))) {
          const o1 = originstWithH2Waiters(originstWithH2Slots(o, acq[1]), tail(ws));
          const st1 = trackLease(poolstWithH2StreamsMuxed(
            poolstWithReuses(st, al_wrap((poolstReuses(st) + 1n))),
            al_wrap((poolstH2StreamsMuxed(st) + 1n))
          ), head(w), tail(w), LeaseH2Stream(origin, h2slotId(slot)));
          return h2WakeWaiters(st1, origin, o1, now);
        } else {
          return h2WakeWaiters(st, origin, originstWithH2Waiters(o, tail(ws)), now);
        }
      } else if (((originstH2Connecting(o) === 0n) && (liveCnt < maxC))) {
        if (al_truthy(safeSend(head(w), CheckoutH2Connect(tail(w), originstTicket(o))))) {
          const o1 = originstWithH2Connecting(originstWithH2Waiters(o, tail(ws)), 1n);
          return trackLease(poolstWithOrigins(st, mapPut(poolstOrigins(st), origin, o1)), head(w), tail(w), LeaseH2Conn(origin));
        } else {
          return h2WakeWaiters(st, origin, originstWithH2Waiters(o, tail(ws)), now);
        }
      } else {
        return poolstWithOrigins(st, mapPut(poolstOrigins(st), origin, o));
      }
    }
  }

  /** Release one H1 slot on origin (handing conn directly to next waiter, pooling, or closing if pool closing). */
  // local
  /** @caps (!io !actors !try) */
  function releaseH1Core(st: PoolSt, origin: string, conn: IdleConn | null): PoolSt {
    const o1 = al_map_get_or(poolstOrigins(st), origin, emptyOrigin());
    const ws = originstWaiters(o1);
    if (al_truthy(poolstClosing(st))) {
      if ((!(conn === null))) {
        closeIdleConn(conn);
      }
      const act = ((originstActive(o1) > 0n) ? al_wrap((originstActive(o1) - 1n)) : 0n);
      const o2 = originstWithActive(o1, act);
      return poolstWithOrigins(st, mapPut(poolstOrigins(st), origin, o2));
    } else if ((!(ws === null))) {
      const w = head(ws);
      const o2 = originstWithWaiters(o1, tail(ws));
      const st1 = poolstWithOrigins(st, mapPut(poolstOrigins(st), origin, o2));
      const st2 = ((conn === null) ? st1 : poolstWithReuses(st1, al_wrap((poolstReuses(st1) + 1n))));
      const g = grantH1(st2, origin, head(w), tail(w), conn, originstTicket(o2));
      if (al_truthy(g[1])) {
        return g[0];
      } else {
        if ((conn === null)) {
          null;
        } else {
          net.acrTcpClose(idleHandle(conn));
        }
        return releaseH1Core(head(untrackLease(g[0], head(w), tail(w))), origin, null);
      }
    } else {
      const act = ((originstActive(o1) > 0n) ? al_wrap((originstActive(o1) - 1n)) : 0n);
      const idle1 = ((conn === null) ? originstIdle(o1) : cons(conn, originstIdle(o1)));
      const o2 = originstWithActive(originstWithIdle(o1, idle1), act);
      return poolstWithOrigins(st, mapPut(poolstOrigins(st), origin, o2));
    }
  }

  /** Handle PoolReleaseH1: untrack holder lease, update stats/ticket, and return/close conn. */
  // local
  /** @caps (!io !actors !try) */
  function coordReleaseH1(st: PoolSt, origin: string, conn: IdleConn | null, connected: boolean, resumed: boolean, staleRetry: boolean, ticket: string, holder: Pid<PoolReply>, tok: bigint): PoolSt {
    const lease = holderLease(st, holder, tok);
    const st0 = head(untrackLease(st, holder, tok));
    if ((lease === null)) {
      if ((!(conn === null))) {
        closeIdleConn(conn);
      }
      return st0;
    } else {
      const o0 = al_map_get_or(poolstOrigins(st0), origin, emptyOrigin());
      const o1 = ((al_len(ticket) > 0n) ? originstWithTicket(o0, ticket) : o0);
      const st1 = poolstWithPskResumptions(
        poolstWithStaleRetries(
          poolstWithConnects(
            poolstWithOrigins(st0, mapPut(poolstOrigins(st0), origin, o1)),
            (al_truthy(connected) ? al_wrap((poolstConnects(st0) + 1n)) : poolstConnects(st0))
          ),
          (al_truthy(staleRetry) ? al_wrap((poolstStaleRetries(st0) + 1n)) : poolstStaleRetries(st0))
        ),
        (al_truthy(resumed) ? al_wrap((poolstPskResumptions(st0) + 1n)) : poolstPskResumptions(st0))
      );
      {
        const __xar_m = lease;
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "LeaseH1")) {
          const fd = __xar_m.handle;
          if (((conn === null) && (!(fd === null)))) {
            net.acrTcpClose(fd);
          }
        } else {
          null;
        }
      }
      return releaseH1Core(st1, origin, conn);
    }
  }

  /** Accept a worker's fresh socket only while the borrower still holds its slot. Register before replying. */
  // local
  /** @caps (!io !actors !try) */
  function coordH1Opened(st: PoolSt, holder: Pid<PoolReply>, tok: bigint, src: hp.Dlsrc | null): PoolSt {
    const fd = ((src === null) ? null : srcHandle(src));
    const __xar_m = holderLease(st, holder, tok);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "LeaseH1")) {
      const origin = __xar_m.origin;
      const prev = __xar_m.handle;
      if ((prev === null)) {
        null;
      } else {
        net.acrTcpClose(prev);
      }
      const next = trackLease(st, holder, tok, LeaseH1(origin, fd));
      if ((al_truthy(__acr_rt_pid_alive(holder)) && al_truthy(safeSend(holder, H1Opened(tok, src))))) {
        return next;
      } else {
        return abandonH1(next, origin, holder, tok, fd);
      }
    }
    if ((fd === null)) {
      null;
    } else {
      net.acrTcpClose(fd);
    }
    return st;
  }

  /** Register a newly connected H2Client (or nil on failure) and wake queued H2 waiters. */
  // local
  /** @caps (!io !actors !try) */
  function coordH2Register(st: PoolSt, origin: string, client: h2.H2client | null, resumed: boolean, ticket: string, replyTo: Pid<PoolReply>, connTok: bigint, regTok: bigint, now: bigint): PoolSt {
    const ur = untrackLease(st, replyTo, connTok);
    const st0 = ur[0];
    const hadLease = ur[1];
    if (((!al_truthy(hadLease)) || al_truthy(poolstClosing(st0)))) {
      const o0 = al_map_get_or(poolstOrigins(st0), origin, emptyOrigin());
      const o1 = (
        al_truthy(hadLease)
          ? originstWithH2Connecting(
            o0,
            ((originstH2Connecting(o0) > 0n) ? al_wrap((originstH2Connecting(o0) - 1n)) : 0n)
          )
          : o0
      );
      if ((!(client === null))) {
        closeH2Async(client);
      }
      safeSend(replyTo, CheckoutDenied(regTok, "pool closed"));
      if (al_truthy(hadLease)) {
        return poolstWithOrigins(st0, mapPut(poolstOrigins(st0), origin, o1));
      } else {
        return st0;
      }
    } else {
      const o0 = al_map_get_or(poolstOrigins(st0), origin, emptyOrigin());
      const o1 = originstWithH2Connecting(
        ((al_len(ticket) > 0n) ? originstWithTicket(o0, ticket) : o0),
        ((originstH2Connecting(o0) > 0n) ? al_wrap((originstH2Connecting(o0) - 1n)) : 0n)
      );
      if ((client === null)) {
        safeSend(replyTo, CheckoutDenied(regTok, "h2 connect failed"));
        return h2WakeWaiters(st0, origin, o1, now);
      } else {
        const sid = poolstNextH2Id(st0);
        const delivered = (
          al_truthy(__acr_rt_pid_alive(replyTo))
            ? safeSend(replyTo, CheckoutH2Use(regTok, sid, client, null))
            : null
        );
        const slot = makeH2slot(sid, client, (al_truthy(delivered) ? 1n : 0n), now, null);
        const o2 = originstWithH2Slots(o1, cons(slot, originstH2Slots(o1)));
        const stBase = poolstWithH2ConnsOpened(
          poolstWithPskResumptions(
            poolstWithConnects(
              poolstWithNextH2Id(st0, al_wrap((sid + 1n))),
              al_wrap((poolstConnects(st0) + 1n))
            ),
            (al_truthy(resumed) ? al_wrap((poolstPskResumptions(st0) + 1n)) : poolstPskResumptions(st0))
          ),
          al_wrap((poolstH2ConnsOpened(st0) + 1n))
        );
        const st1 = (
          al_truthy(delivered)
            ? trackLease(poolstWithH2StreamsMuxed(stBase, al_wrap((poolstH2StreamsMuxed(stBase) + 1n))), replyTo, regTok, LeaseH2Stream(origin, sid))
            : stBase
        );
        return h2WakeWaiters(st1, origin, o2, now);
      }
    }
  }

  /**
   * Update, drain, or evict an H2Slot when one multiplexed stream finishes.
   * health is 'ok (healthy), 'drain (GOAWAY: no new checkouts, close once in-flight == 0), or 'dead (close now).
   */
  // local
  function h2ReleaseSlot(slots: readonly H2Slot[], slotId: bigint, health: string, closing: boolean, now: bigint, acc: readonly H2Slot[]): [h2.H2client | null, readonly H2Slot[]] {
    if ((slots === null)) {
      return cons(null, reverse(acc));
    } else {
      const s = head(slots);
      if ((!(h2slotId(s) === slotId))) {
        return h2ReleaseSlot(tail(slots), slotId, health, closing, now, cons(s, acc));
      } else if (al_eq(health, sym("dead"))) {
        return cons(h2slotClient(s), append(reverse(acc), tail(slots)));
      } else {
        const inf = ((h2slotInFlight(s) > 0n) ? al_wrap((h2slotInFlight(s) - 1n)) : 0n);
        const dr = (al_truthy(closing) ? closing : (al_eq(health, sym("drain")) ? true : h2slotDraining(s)));
        if ((al_truthy(dr) && (inf === 0n))) {
          return cons(h2slotClient(s), append(reverse(acc), tail(slots)));
        } else {
          const s1 = h2slotWithDraining(h2slotWithLastUsedNs(h2slotWithInFlight(s, inf), now), dr);
          return cons(null, append(reverse(acc), cons(s1, tail(slots))));
        }
      }
    }
  }

  /** Release one H2 slot stream lease without untrack (shared by PoolH2Done and holder crash reclamation). */
  // local
  /** @caps (!io !actors !try) */
  function releaseH2Core(st: PoolSt, origin: string, slotId: bigint, health: string, now: bigint): PoolSt {
    const o = al_map_get_or(poolstOrigins(st), origin, emptyOrigin());
    const res_2 = h2ReleaseSlot(originstH2Slots(o), slotId, health, poolstClosing(st), now, null);
    const deadCli = res_2[0];
    const o1 = originstWithH2Slots(o, res_2[1]);
    if ((!(deadCli === null))) {
      closeH2Async(deadCli);
    }
    return h2WakeWaiters(st, origin, o1, now);
  }

  /** Handle completion of one H2 multiplexed stream, supporting graceful GOAWAY drain and fatal eviction. */
  // local
  /** @caps (!io !actors !try) */
  function coordH2Done(st: PoolSt, origin: string, slotId: bigint, health: string, staleRetry: boolean, holder: Pid<PoolReply>, tok: bigint, now: bigint): PoolSt {
    const ur = untrackLease(st, holder, tok);
    const st0 = ur[0];
    if ((!al_truthy(ur[1]))) {
      return st0;
    } else {
      const st1 = (
        al_truthy(staleRetry)
          ? poolstWithStaleRetries(st0, al_wrap((poolstStaleRetries(st0) + 1n)))
          : st0
      );
      return releaseH2Core(st1, origin, slotId, health, now);
    }
  }

  /** Cancel a timed-out checkout waiter from origin's queue and send PoolCancelAck so the caller can drain races. */
  // local
  /** @caps (!actors !try) */
  function coordCancelWait(st: PoolSt, origin: string, h2P: boolean, who: Pid<PoolReply>, tok: bigint): PoolSt {
    const st1 = (
      (!poolstOrigins(st).has(origin))
        ? st
        : (() => {
          const o = (poolstOrigins(st).get(origin) ?? null);
          const o1 = (
            al_truthy(h2P)
              ? originstWithH2Waiters(o, dropWaiter(originstH2Waiters(o), who, tok, null))
              : originstWithWaiters(o, dropWaiter(originstWaiters(o), who, tok, null))
          );
          return poolstWithOrigins(st, mapPut(poolstOrigins(st), origin, o1));
        })()
    );
    safeSend(who, PoolCancelAck(tok));
    return st1;
  }

  /** Remove exited actor who from all origin waiter queues. */
  // local
  function purgeWaitersAll(origins: ReadonlyMap<string, OriginSt>, ks: readonly string[], who: Pid<PoolReply>): ReadonlyMap<string, OriginSt> {
    if ((ks === null)) {
      return origins;
    } else {
      const k = head(ks);
      const o = (origins.get(k) ?? null);
      const o1 = originstWithH2Waiters(
        originstWithWaiters(o, dropWaitersOf(originstWaiters(o), who, null)),
        dropWaitersOf(originstH2Waiters(o), who, null)
      );
      return purgeWaitersAll(mapPut(origins, k, o1), tail(ks), who);
    }
  }

  /** Reclaim every active lease held by a crashed/killed caller actor. */
  // local
  /** @caps (!io !actors !try) */
  function reclaimLeasesLoop(st: PoolSt, hm: ReadonlyMap<bigint, PoolLease>, ks: readonly bigint[], now: bigint): PoolSt {
    if ((ks === null)) {
      return st;
    } else {
      const st1 = (() => {
        const __xar_m = (hm.get(head(ks)) ?? null);
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "LeaseH1")) {
          const origin = __xar_m.origin;
          const fd = __xar_m.handle;
          if ((fd === null)) {
            null;
          } else {
            net.acrTcpClose(fd);
          }
          return releaseH1Core(st, origin, null);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "LeaseH2Conn")) {
          const origin = __xar_m.origin;
          const o0 = al_map_get_or(poolstOrigins(st), origin, emptyOrigin());
          const o1 = originstWithH2Connecting(
            o0,
            ((originstH2Connecting(o0) > 0n) ? al_wrap((originstH2Connecting(o0) - 1n)) : 0n)
          );
          return h2WakeWaiters(st, origin, o1, now);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "LeaseH2Stream")) {
          const origin = __xar_m.origin;
          const sid = __xar_m.slotId;
          return releaseH2Core(st, origin, sid, sym("ok"), now);
        }
        return null;
      })();
      return reclaimLeasesLoop(st1, hm, tail(ks), now);
    }
  }

  /** Handle 'down for a monitored checkout holder, clearing its monitor entry, reclaiming slots, and purging waiters. */
  // local
  /** @caps (!io !actors !try) */
  function coordHolderDown(st: PoolSt, who: Pid<PoolReply>, now: bigint): PoolSt {
    const ls = poolstLeases(st);
    const hm = al_map_get_or(ls, who, null);
    const mon = poolstMonitored(st);
    const mon1 = (mon.has(who) ? mapDel(mon, who) : mon);
    const origins1 = purgeWaitersAll(poolstOrigins(st), mapKeys(poolstOrigins(st)), who);
    const st0 = poolstWithMonitored(
      poolstWithOrigins(poolstWithLeases(st, ((hm === null) ? ls : mapDel(ls, who))), origins1),
      mon1
    );
    if ((hm === null)) {
      return st0;
    } else {
      return reclaimLeasesLoop(st0, hm, mapKeys(hm), now);
    }
  }

  /** Handle PoolClose: close idle connections immediately, drain in-flight requests, and record close waiter. */
  // local
  /** @caps (!io !actors !try) */
  function coordBeginClose(st: PoolSt, replyTo: Pid<PoolReply>, tok: bigint): PoolSt {
    const origins1 = beginCloseOrigins(poolstOrigins(st), mapKeys(poolstOrigins(st)));
    const st1 = poolstWithCloseWaiters(
      poolstWithClosing(poolstWithOrigins(st, origins1), true),
      cons(cons(replyTo, tok), poolstCloseWaiters(st))
    );
    return st1;
  }

  /** Admit existing keys, or make room for a new key within the global cap without disturbing in-flight work. */
  // local
  /** @caps (!io !actors !try) */
  function coordCheckout(st: PoolSt, origin: string, h2P: boolean, holder: Pid<PoolReply>, tok: bigint): PoolSt {
    const os = poolstOrigins(st);
    const full = (al_bool((!os.has(origin))) && al_bool((al_len(os) >= maxOrigins())));
    const s = ((al_truthy(full) && (!al_truthy(poolstClosing(st)))) ? evictOrigin(st, mapKeys(os)) : st);
    if (al_truthy(poolstClosing(s))) {
      safeSend(holder, CheckoutDenied(tok, "pool closed"));
      return s;
    } else if ((al_truthy(full) && (al_len(poolstOrigins(s)) >= maxOrigins()))) {
      safeSend(holder, CheckoutDenied(tok, "origin capacity"));
      return s;
    } else if (al_truthy(h2P)) {
      return coordCheckoutH2(s, origin, holder, tok, net.acrMonotonicNs());
    } else {
      return coordCheckoutH1(s, origin, holder, tok, net.acrMonotonicNs());
    }
  }

  /** Pool coordinator actor loop with automatic idle TTL eviction, holder crash reclamation, and drain-on-close. */
  // local
  /** @caps (!io !actors !try) */
  function poolCoordLoop(st: PoolSt): string {
    if ((al_truthy(poolstClosing(st)) &&
      al_truthy(originsDrainedP(poolstOrigins(st), mapKeys(poolstOrigins(st)))))) {
      ackCloseWaiters(poolstCloseWaiters(st), true);
      return sym("closed");
    } else {
      const now = net.acrMonotonicNs();
      const idleNs = al_wrap((httppooloptsMaxIdleMs(poolstOpts(st)) * 1000000n));
      const st0 = (al_truthy(poolstClosing(st)) ? st : pruneAllOrigins(st, mapKeys(poolstOrigins(st)), now));
      const nxt = (
        al_truthy(poolstClosing(st0))
          ? 0n
          : nextEvictNs(poolstOrigins(st0), mapKeys(poolstOrigins(st0)), idleNs, 0n)
      );
      const waitMs = (
        (nxt === 0n)
          ? 60000n
          : (() => {
            const diff = al_wrap((nxt - now));
            return clampPos(al_wrap((al_wrap(al_div(diff, 1000000n)) + 1n)), 1n, 1n, 60000n);
          })()
      );
      const __xar_msg = recvTimeout(waitMs); // recv-match
      if (__xar_msg === null) {
        return poolCoordLoop(st0);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolCheckout")) {
          const origin = __xar_m.origin;
          const h2P = __xar_m.h2P;
          const replyTo = __xar_m.replyTo;
          const tok = __xar_m.tok;
          return poolCoordLoop(coordCheckout(st0, origin, h2P, replyTo, tok));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolH1Opened")) {
          const holder = __xar_m.holder;
          const tok = __xar_m.tok;
          const src = __xar_m.conn;
          return poolCoordLoop(coordH1Opened(st0, holder, tok, src));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolWaitCancel")) {
          const origin = __xar_m.origin;
          const h2P = __xar_m.h2P;
          const who = __xar_m.replyTo;
          const tok = __xar_m.tok;
          return poolCoordLoop(coordCancelWait(st0, origin, h2P, who, tok));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolReleaseH1")) {
          const origin = __xar_m.origin;
          const conn = __xar_m.conn;
          const connected = __xar_m.connected;
          const resumed = __xar_m.resumed;
          const staleRetry = __xar_m.staleRetry;
          const ticket = __xar_m.ticket;
          const holder = __xar_m.holder;
          const tok = __xar_m.tok;
          return poolCoordLoop(coordReleaseH1(st0, origin, conn, connected, resumed, staleRetry, ticket, holder, tok));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolH2Register")) {
          const origin = __xar_m.origin;
          const client = __xar_m.client;
          const resumed = __xar_m.resumed;
          const ticket = __xar_m.ticket;
          const replyTo = __xar_m.replyTo;
          const connTok = __xar_m.connTok;
          const regTok = __xar_m.regTok;
          return poolCoordLoop(coordH2Register(st0, origin, client, resumed, ticket, replyTo, connTok, regTok, net.acrMonotonicNs()));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolH2Done")) {
          const origin = __xar_m.origin;
          const slotId = __xar_m.slotId;
          const health = __xar_m.health;
          const staleRetry = __xar_m.staleRetry;
          const holder = __xar_m.holder;
          const tok = __xar_m.tok;
          return poolCoordLoop(coordH2Done(st0, origin, slotId, health, staleRetry, holder, tok, net.acrMonotonicNs()));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolStatsReq")) {
          const replyTo = __xar_m.replyTo;
          const tok = __xar_m.tok;
          const st1 = (
            al_truthy(poolstClosing(st0))
              ? st0
              : pruneAllOrigins(st0, mapKeys(poolstOrigins(st0)), net.acrMonotonicNs())
          );
          safeSend(replyTo, PoolStatsRes(tok, buildStats(st1)));
          return poolCoordLoop(st1);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolClose")) {
          const replyTo = __xar_m.replyTo;
          const tok = __xar_m.tok;
          return poolCoordLoop(coordBeginClose(st0, replyTo, tok));
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          return poolCoordLoop(coordHolderDown(st0, p, net.acrMonotonicNs()));
        }
        return null;
      }
    }
  }

  /** Fold raw (name . value) response headers into a lowercase map, joining duplicates with ", ". */
  // local
  function exHeadersToMap(hl: readonly [string, string][], acc: ReadonlyMap<string, string>): ReadonlyMap<string, string> {
    if ((hl === null)) {
      return acc;
    } else {
      const k = hp.httpAsciiLower(head(hl)[0]);
      const v = head(hl)[1];
      return exHeadersToMap(tail(hl), mapPut(acc, k, (acc.has(k) ? ((acc.get(k) ?? null) + ", " + v) : v)));
    }
  }

  /** Extract strongly-typed HttpPoolResp fields from a deadline-bounded HttpRespEx record. */
  // local
  function respExToStruct(rp: hc.Httprespex, reused: boolean, resumed: boolean): HttpPoolResp {
    return makeHttppoolresp(
      hc.httprespexStatus(rp),
      exHeadersToMap(hc.httprespexHeaderList(rp), new Map()),
      hc.httprespexBody(rp),
      reused,
      resumed,
      "http/1.1"
    );
  }

  /** Return ticket when it holds a valid unexpired ACT1 client ticket (after its 32-byte scope prefix), else "". */
  // local
  /** @caps !io */
  function freshTicketOrEmpty(ticket: string): string {
    if ((al_len(ticket) <= 36n)) {
      return "";
    } else {
      const now0 = asn1.x509NowSeconds();
      const body = al_sub(ticket, 32n, al_len(ticket));
      const d0 = ((now0 < 0n) ? null : psk.tlsPskDecodeClientTicket(body, now0));
      const d1 = (
        ((d0 === null) && (now0 >= 0n))
          ? psk.tlsPskDecodeClientTicket(body, al_wrap((now0 + 1n)))
          : d0
      );
      if (((!(d1 === null)) &&
        al_truthy(psk.tlsPskClientFreshP(d1, ((d0 === null) ? al_wrap((now0 + 1n)) : now0))))) {
        return ticket;
      } else {
        return "";
      }
    }
  }

  /** Overlay keys from src onto dst. */
  // local
  function mergeSymMap(dst: ReadonlyMap<string, string>, src: ReadonlyMap<string, string>, ks: readonly string[]): ReadonlyMap<string, string> {
    if ((ks === null)) {
      return dst;
    } else {
      return mergeSymMap(mapPut(dst, head(ks), (src.get(head(ks)) ?? null)), src, tail(ks));
    }
  }

  /**
   * Merge caller TLS options with optional validated PSK ticket and ALPN override.
   * Single-use 'ephemeral-seed is stripped so pooled connections and retries always use fresh OS CSPRNG entropy.
   */
  // local
  /** @caps !io */
  function buildTlsOpts(base: ReadonlyMap<string, string>, override: ReadonlyMap<string, string> | null, ticket: string, alpn: string): ReadonlyMap<string, string> {
    const m0 = mapDel(((override === null) ? base : mergeSymMap(base, override, mapKeys(override))), sym("ephemeral-seed"));
    const m1 = ((al_len(alpn) > 0n) ? mapPut(m0, sym("alpn"), alpn) : m0);
    const tkt = freshTicketOrEmpty(ticket);
    if ((al_len(tkt) > 0n)) {
      return mapPut(m1, sym("session-ticket"), tkt);
    } else {
      return m1;
    }
  }

  /** Release an H1 connection back to coord, closing it locally if coord is unreachable. */
  // local
  /** @caps (!io !actors !try) */
  function sendReleaseH1(coord: Pid<PoolCmd>, origin: string, conn: IdleConn | null, connected: boolean, resumed: boolean, staleRetry: boolean, ticket: string, me: Pid<PoolReply>, tok: bigint): boolean {
    if (al_truthy(safeSend(coord, PoolReleaseH1(origin, conn, connected, resumed, staleRetry, ticket, me, tok)))) {
      return true;
    } else {
      if ((!(conn === null))) {
        closeIdleConn(conn);
      }
      return null;
    }
  }

  /**
   * Connect in an independent worker so borrower exit during a dial or TLS handshake cannot orphan the socket.
   * Delivery to the coordinator transfers ownership, not to the borrower until its lease has the handle.
   */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function openH1Worker(coord: Pid<PoolCmd>, holder: Pid<PoolReply>, tok: bigint, host: string, port: bigint, topts: ReadonlyMap<string, string> | null, dl: bigint): boolean {
    const ms = msLeft(dl);
    const src: hp.Dlsrc | null = ((ms <= 0n) ? null : ((topts === null) ? (() => {
      const fd = net.acrTcpConnectOpt(host, port, ms);
      if ((fd === null)) {
        return null;
      } else {
        return hp.dlfd(fd);
      }
    })() : (() => {
      const c = hc.tlsConnectSafe(
        host,
        port,
        al_map_get_or(topts, sym("sni"), host),
        mapPut(topts, sym("timeout-ms"), al_str(ms))
      );
      if ((c === null)) {
        return null;
      } else {
        return hp.dltls(c);
      }
    })()));
    if ((al_truthy(safeSend(coord, PoolH1Opened(holder, tok, src))) &&
      al_truthy(__acr_rt_pid_alive(coord)))) {
      return true;
    } else if ((src === null)) {
      return null;
    } else {
      return net.acrTcpClose(srcHandle(src));
    }
  }

  /** Fence a raced fresh grant after giving up its lease, so its reply cannot accumulate in the mailbox. */
  // local
  /** @caps !actors */
  function drainH1Open(tok: bigint): boolean {
    const __xar_msg = recvTimeout(2000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H1Opened")) {
        const t0 = __xar_m.tok;
        if ((t0 === tok)) {
          return drainH1Open(tok);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolCancelAck")) {
        const t0 = __xar_m.tok;
        if ((t0 === tok)) {
          return true;
        }
      }
      return null;
    }
  }

  /** Wait for a registered fresh connection within the exchange deadline. */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function openH1(coord: Pid<PoolCmd>, origin: string, holder: Pid<PoolReply>, tok: bigint, host: string, port: bigint, topts: ReadonlyMap<string, string> | null, dl: bigint): hp.Dlsrc | null {
    if ((msLeft(dl) <= 0n)) {
      return null;
    } else {
      spawn(openH1Worker, [coord, holder, tok, host, port, topts, dl]);
      const left = msLeft(dl);
      const __xar_msg = recvTimeout(left); // recv-match
      if (__xar_msg === null) {
        sendReleaseH1(coord, origin, null, null, null, null, "", holder, tok);
        if ((al_truthy(safeSend(coord, PoolWaitCancel(origin, null, holder, tok))) &&
          al_truthy(__acr_rt_pid_alive(coord)))) {
          drainH1Open(tok);
        }
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H1Opened")) {
          const t0 = __xar_m.tok;
          const src = __xar_m.conn;
          if ((t0 === tok)) {
            return src;
          }
        }
        return null;
      }
    }
  }

  /**
   * Execute one HTTP/1.1 exchange under deadline-ns; returns #(resp keep-alive stale-0byte-eof).
   * Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
   */
  // local
  /** @caps !io */
  function exchangeHttp(fd: bigint, host: string, port: bigint, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, deadlineNs: bigint, cap: bigint, reused: boolean): [HttpPoolResp | null, boolean, boolean] {
    if ((msLeft(deadlineNs) <= 0n)) {
      return [null, null, null];
    } else {
      const wire = hc.formatHttpRequestWire(host, port, method, path, headers, body, true);
      const r = exchangeEx(hp.dlfd(fd), wire, method, deadlineNs, 65536n, cap);
      const rp = hc.httpreadexResp(r);
      const tg = hc.httpreadexTag(r);
      if ((!(rp === null))) {
        return [respExToStruct(rp, reused, null), hc.httprespexKeepAlive(rp), null];
      } else {
        return [
          null,
          null,
          (
            al_truthy(reused)
              ? (al_eq(tg, sym("closed")) || (al_eq(tg, sym("reset0")) && al_bool((msLeft(deadlineNs) > 5n))))
              : null
          )
        ];
      }
    }
  }

  /**
   * Execute one HTTPS exchange under deadline-ns; returns #(resp keep-alive next-conn ticket stale-0byte-eof).
   * Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
   */
  // local
  /** @caps !io */
  function exchangeHttps(conn: tls.Tlsconnection, host: string, port: bigint, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, deadlineNs: bigint, cap: bigint, reused: boolean, resumed: boolean): [HttpPoolResp | null, boolean, tls.Tlsconnection, string, boolean] {
    if ((msLeft(deadlineNs) <= 0n)) {
      return [null, null, conn, "", null];
    } else {
      const wire = hc.formatHttpRequestWire(host, port, method, path, headers, body, true);
      const r = exchangeEx(hp.dltls(conn), wire, method, deadlineNs, 65536n, cap);
      const rp = hc.httpreadexResp(r);
      const tg = hc.httpreadexTag(r);
      const c3 = (() => {
        const __xar_m = hc.httpreadexSrc(r);
        if (false) {
          return c;
        }
        return conn;
      })();
      const tkt = tls.acrTlsTakeTicket(c3);
      if ((!(rp === null))) {
        return [respExToStruct(rp, reused, resumed), hc.httprespexKeepAlive(rp), c3, tkt, null];
      } else {
        return [
          null,
          null,
          c3,
          tkt,
          (
            al_truthy(reused)
              ? (al_eq(tg, sym("closed")) || (al_eq(tg, sym("reset0")) && al_bool((msLeft(deadlineNs) > 5n))))
              : null
          )
        ];
      }
    }
  }

  /** Perform one fresh HTTP/1.1 connect + exchange under deadline-ns and release back to pool. */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function runFreshHttp(coord: Pid<PoolCmd>, origin: string, host: string, port: bigint, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, deadlineNs: bigint, cap: bigint, idleNs: bigint, staleRetry: boolean, me: Pid<PoolReply>, tok: bigint): HttpPoolResp | null {
    const __xar_m = openH1(coord, origin, me, tok, host, port, null, deadlineNs);
    if (false) {
      const ex = exchangeHttp(fd, host, port, method, path, headers, body, deadlineNs, cap, null);
      const resp = al_at(ex, 0n);
      const ka = al_at(ex, 1n);
      const ret = (
        ((!(resp === null)) && al_truthy(ka))
          ? IdleTcp(fd, al_wrap((net.acrMonotonicNs() + idleNs)))
          : null
      );
      if ((ret === null)) {
        net.acrTcpClose(fd);
      }
      sendReleaseH1(coord, origin, ret, true, null, staleRetry, "", me, tok);
      return resp;
    }
    sendReleaseH1(coord, origin, null, null, null, staleRetry, "", me, tok);
    return null;
  }

  /** Perform one fresh HTTPS (TLS 1.3 + optional PSK ticket) connect + exchange under deadline-ns and release. */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function runFreshHttps(coord: Pid<PoolCmd>, origin: string, host: string, port: bigint, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, deadlineNs: bigint, cap: bigint, idleNs: bigint, topts: ReadonlyMap<string, string>, ticket: string, staleRetry: boolean, me: Pid<PoolReply>, tok: bigint): HttpPoolResp | null {
    const __xar_m = openH1(coord, origin, me, tok, host, port, buildTlsOpts(topts, null, ticket, "http/1.1"), deadlineNs);
    if (false) {
      const resumed = tls.acrTlsResumed(conn);
      const ex = exchangeHttps(conn, host, port, method, path, headers, body, deadlineNs, cap, null, resumed);
      const resp = al_at(ex, 0n);
      const ka = al_at(ex, 1n);
      const c3 = al_at(ex, 2n);
      const tkt = al_at(ex, 3n);
      const ret = (
        ((!(resp === null)) && al_truthy(ka))
          ? IdleTls(c3, al_wrap((net.acrMonotonicNs() + idleNs)))
          : null
      );
      if ((ret === null)) {
        xaTry(
          ((): boolean => {
            return tls.acrTlsClose(c3);
          })
        );
      }
      sendReleaseH1(coord, origin, ret, true, resumed, staleRetry, tkt, me, tok);
      return resp;
    }
    sendReleaseH1(coord, origin, null, null, null, staleRetry, "", me, tok);
    return null;
  }

  /** Drain any racing H1 checkout reply delivered before PoolCancelAck, returning resources cleanly. */
  // local
  /** @caps (!io !actors !try) */
  function drainCancelH1(coord: Pid<PoolCmd>, origin: string, idleNs: bigint, me: Pid<PoolReply>, tok: bigint): boolean {
    const __xar_msg = recvTimeout(2000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolCancelAck")) {
        const t0 = __xar_m.tok;
        if ((t0 === tok)) {
          return true;
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutTcp")) {
        const t0 = __xar_m.tok;
        const fd = __xar_m.fd;
        if ((t0 === tok)) {
          sendReleaseH1(coord, origin, IdleTcp(fd, al_wrap((net.acrMonotonicNs() + idleNs))), null, null, null, "", me, tok);
          return drainCancelH1(coord, origin, idleNs, me, tok);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutTls")) {
        const t0 = __xar_m.tok;
        const c = __xar_m.conn;
        const tkt = __xar_m.ticket;
        if ((t0 === tok)) {
          sendReleaseH1(coord, origin, IdleTls(c, al_wrap((net.acrMonotonicNs() + idleNs))), null, null, null, tkt, me, tok);
          return drainCancelH1(coord, origin, idleNs, me, tok);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutFresh")) {
        const t0 = __xar_m.tok;
        if ((t0 === tok)) {
          sendReleaseH1(coord, origin, null, null, null, null, "", me, tok);
          return drainCancelH1(coord, origin, idleNs, me, tok);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutDenied")) {
        const t0 = __xar_m.tok;
        if ((t0 === tok)) {
          return drainCancelH1(coord, origin, idleNs, me, tok);
        }
      }
      return null;
    }
  }

  /** Execute an HTTP/1.1 or HTTPS request under deadline-ns, retrying strictly on 0-byte stale keep-alive EOF/reset. */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function execH1(pool: HttpPool, origin: string, httpsP: boolean, host: string, port: bigint, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, deadlineNs: bigint, cap: bigint, topts: ReadonlyMap<string, string>): HttpPoolResp | null {
    const coord = httppoolCoord(pool);
    const idleNs = al_wrap((httppooloptsMaxIdleMs(httppoolOpts(pool)) * 1000000n));
    const tok = nextTok(pool);
    const wMs = msLeft(deadlineNs);
    const me: Pid<PoolReply> = self();
    if (((tok < 0n) ||
      (wMs <= 0n) ||
      (!(al_truthy(safeSend(coord, PoolCheckout(origin, null, me, tok))))))) {
      return null;
    } else {
      const co = (() => {
        const __xar_msg = recvTimeout(wMs); // recv-match
        if (__xar_msg === null) {
          safeSend(coord, PoolWaitCancel(origin, null, me, tok));
          drainCancelH1(coord, origin, idleNs, me, tok);
          return CheckoutDenied(tok, "checkout timeout");
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutTcp")) {
            const t0 = __xar_m.tok;
            const fd = __xar_m.fd;
            if ((t0 === tok)) {
              return CheckoutTcp(t0, fd);
            }
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutTls")) {
            const t0 = __xar_m.tok;
            const c = __xar_m.conn;
            const tkt = __xar_m.ticket;
            if ((t0 === tok)) {
              return CheckoutTls(t0, c, tkt);
            }
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutFresh")) {
            const t0 = __xar_m.tok;
            const tkt = __xar_m.ticket;
            if ((t0 === tok)) {
              return CheckoutFresh(t0, tkt);
            }
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutDenied")) {
            const t0 = __xar_m.tok;
            const r = __xar_m.reason;
            if ((t0 === tok)) {
              return CheckoutDenied(t0, r);
            }
          }
          return null;
        }
      })();
      const __xar_m = co;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutFresh")) {
        const tkt = __xar_m.ticket;
        if (al_truthy(httpsP)) {
          return runFreshHttps(coord, origin, host, port, method, path, headers, body, deadlineNs, cap, idleNs, topts, tkt, null, me, tok);
        } else {
          return runFreshHttp(coord, origin, host, port, method, path, headers, body, deadlineNs, cap, idleNs, null, me, tok);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutTcp")) {
        const fd = __xar_m.fd;
        const ex = exchangeHttp(fd, host, port, method, path, headers, body, deadlineNs, cap, true);
        const resp = al_at(ex, 0n);
        const ka = al_at(ex, 1n);
        const stale = al_at(ex, 2n);
        if ((!(resp === null))) {
          const ret = (al_truthy(ka) ? IdleTcp(fd, al_wrap((net.acrMonotonicNs() + idleNs))) : null);
          if ((ret === null)) {
            net.acrTcpClose(fd);
          }
          sendReleaseH1(coord, origin, ret, null, null, null, "", me, tok);
          return resp;
        } else if ((al_truthy(stale) && al_truthy(idempotentMethodP(method)) && (msLeft(deadlineNs) > 0n))) {
          net.acrTcpClose(fd);
          return runFreshHttp(coord, origin, host, port, method, path, headers, body, deadlineNs, cap, idleNs, true, me, tok);
        } else {
          net.acrTcpClose(fd);
          sendReleaseH1(coord, origin, null, null, null, null, "", me, tok);
          return null;
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutTls")) {
        const conn = __xar_m.conn;
        const cachedTkt = __xar_m.ticket;
        const ex = exchangeHttps(conn, host, port, method, path, headers, body, deadlineNs, cap, true, null);
        const resp = al_at(ex, 0n);
        const ka = al_at(ex, 1n);
        const c3 = al_at(ex, 2n);
        const tkt = al_at(ex, 3n);
        const stale = al_at(ex, 4n);
        const bestTkt = ((al_len(tkt) > 0n) ? tkt : cachedTkt);
        if ((!(resp === null))) {
          const ret = (al_truthy(ka) ? IdleTls(c3, al_wrap((net.acrMonotonicNs() + idleNs))) : null);
          if ((ret === null)) {
            xaTry(
              ((): boolean => {
                return tls.acrTlsClose(c3);
              })
            );
          }
          sendReleaseH1(coord, origin, ret, null, null, null, bestTkt, me, tok);
          return resp;
        } else if ((al_truthy(stale) && al_truthy(idempotentMethodP(method)) && (msLeft(deadlineNs) > 0n))) {
          xaTry(
            ((): boolean => {
              return tls.acrTlsClose(c3);
            })
          );
          return runFreshHttps(coord, origin, host, port, method, path, headers, body, deadlineNs, cap, idleNs, topts, bestTkt, true, me, tok);
        } else {
          xaTry(
            ((): boolean => {
              return tls.acrTlsClose(c3);
            })
          );
          sendReleaseH1(coord, origin, null, null, null, null, bestTkt, me, tok);
          return null;
        }
      }
      return null;
    }
  }

  /**
   * Open one fresh HTTP/2 client connection (h2c or TLS 1.3 ALPN h2) under deadline-ns; a non-empty auth is the
   * RFC 9113 :authority (else host:port for h2c, sni:port for h2).
   */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function connectH2One(tlsP: boolean, host: string, auth: string, port: bigint, topts: ReadonlyMap<string, string>, ticket: string, deadlineNs: bigint, cap: bigint): [h2.H2client | null, boolean, string] {
    const cMs = msLeft(deadlineNs);
    if ((cMs <= 0n)) {
      return [null, null, ""];
    } else if ((!al_truthy(tlsP))) {
      const fd = net.acrTcpConnectOpt(host, port, cMs);
      if ((fd === null)) {
        return [null, null, ""];
      } else {
        return [
          h2.acrH2ConnectTransportOpts(
            h2.acrH2TcpTransport(fd),
            ((al_len(auth) > 0n) ? auth : (host + ":" + al_str(port))),
            "http",
            cap
          ),
          null,
          ""
        ];
      }
    } else {
      const sni = al_map_get_or(topts, sym("sni"), host);
      const copts0 = buildTlsOpts(topts, null, ticket, "h2");
      const copts = mapPut(copts0, sym("timeout-ms"), al_str(cMs));
      const conn = hc.tlsConnectSafe(host, port, sni, copts);
      if ((conn === null)) {
        return [null, null, ""];
      } else if ((!(al_equal(tls.acrTlsAlpn(conn), "h2")))) {
        xaTry(
          ((): boolean => {
            return tls.acrTlsClose(conn);
          })
        );
        return [null, null, ""];
      } else {
        const resumed = tls.acrTlsResumed(conn);
        const tkt = tls.acrTlsTakeTicket(conn);
        const sp = gt.tlsSplit(conn);
        if ((sp === null)) {
          xaTry(
            ((): boolean => {
              return tls.acrTlsClose(conn);
            })
          );
          return [null, resumed, tkt];
        } else {
          const a1 = ((al_len(auth) > 0n) ? auth : (((al_len(sni) > 0n) ? sni : host) + ":" + al_str(port)));
          const cli = h2.acrH2ConnectTransportOpts(head(sp), a1, "https", cap);
          return [cli, resumed, tkt];
        }
      }
    }
  }

  /** Drain any racing H2 checkout reply delivered before PoolCancelAck, returning slots cleanly. */
  // local
  /** @caps (!io !actors !try) */
  function drainCancelH2(coord: Pid<PoolCmd>, origin: string, me: Pid<PoolReply>, tok: bigint): boolean {
    const __xar_msg = recvTimeout(2000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolCancelAck")) {
        const t0 = __xar_m.tok;
        if ((t0 === tok)) {
          return true;
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutH2Use")) {
        const t0 = __xar_m.tok;
        const sid = __xar_m.slotId;
        if ((t0 === tok)) {
          safeSend(coord, PoolH2Done(origin, sid, sym("ok"), null, me, tok));
          return drainCancelH2(coord, origin, me, tok);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutH2Connect")) {
        const t0 = __xar_m.tok;
        if ((t0 === tok)) {
          safeSend(coord, PoolH2Register(origin, null, null, "", me, tok, tok));
          return drainCancelH2(coord, origin, me, tok);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutDenied")) {
        const t0 = __xar_m.tok;
        if ((t0 === tok)) {
          return drainCancelH2(coord, origin, me, tok);
        }
      }
      return null;
    }
  }

  /** Execute an HTTP/2 request under one overall deadline-ns, with stream-isolated timeouts and GOAWAY drain. */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function execH2(pool: HttpPool, origin: string, tlsP: boolean, host: string, auth: string, port: bigint, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, deadlineNs: bigint, cap: bigint, topts: ReadonlyMap<string, string>, canRetry: boolean): HttpPoolResp | null {
    const coord = httppoolCoord(pool);
    const tok = nextTok(pool);
    const wMs = msLeft(deadlineNs);
    const me: Pid<PoolReply> = self();
    if (((tok < 0n) ||
      (wMs <= 0n) ||
      (!(al_truthy(safeSend(coord, PoolCheckout(origin, true, me, tok))))))) {
      return null;
    } else {
      const co = (() => {
        const __xar_msg = recvTimeout(wMs); // recv-match
        if (__xar_msg === null) {
          safeSend(coord, PoolWaitCancel(origin, true, me, tok));
          drainCancelH2(coord, origin, me, tok);
          return CheckoutDenied(tok, "checkout timeout");
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutH2Use")) {
            const t0 = __xar_m.tok;
            const sid = __xar_m.slotId;
            const cli = __xar_m.client;
            const reused = __xar_m.reused;
            if ((t0 === tok)) {
              return CheckoutH2Use(t0, sid, cli, reused);
            }
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutH2Connect")) {
            const t0 = __xar_m.tok;
            const tkt = __xar_m.ticket;
            if ((t0 === tok)) {
              return CheckoutH2Connect(t0, tkt);
            }
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutDenied")) {
            const t0 = __xar_m.tok;
            const r = __xar_m.reason;
            if ((t0 === tok)) {
              return CheckoutDenied(t0, r);
            }
          }
          return null;
        }
      })();
      const __xar_m = co;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutH2Connect")) {
        const tkt = __xar_m.ticket;
        const cr = connectH2One(tlsP, host, auth, port, topts, tkt, deadlineNs, cap);
        const cli = al_at(cr, 0n);
        const resumed = al_at(cr, 1n);
        const tkt1 = al_at(cr, 2n);
        const tok2 = nextTok(pool);
        const rMs = msLeft(deadlineNs);
        if ((tok2 < 0n)) {
          if ((!(cli === null))) {
            closeH2Async(cli);
          }
          safeSend(coord, PoolH2Register(origin, null, null, "", me, tok, 0n));
          return null;
        } else if ((!(al_truthy(safeSend(coord, PoolH2Register(origin, cli, resumed, tkt1, me, tok, tok2)))))) {
          if ((!(cli === null))) {
            closeH2Async(cli);
          }
          return null;
        } else {
          const reg = (() => {
            const __xar_msg = recvTimeout(((rMs > 0n) ? rMs : 500n)); // recv-match
            if (__xar_msg === null) {
              safeSend(coord, PoolWaitCancel(origin, true, me, tok2));
              drainCancelH2(coord, origin, me, tok2);
              return CheckoutDenied(tok2, "register timeout");
            } else {
              const __xar_m_2 = __xar_msg[1];
              if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "CheckoutH2Use")) {
                const t0 = __xar_m_2.tok;
                const sid = __xar_m_2.slotId;
                const c0 = __xar_m_2.client;
                const reused = __xar_m_2.reused;
                if ((t0 === tok2)) {
                  return CheckoutH2Use(t0, sid, c0, reused);
                }
              }
              if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "CheckoutDenied")) {
                const t0 = __xar_m_2.tok;
                const r = __xar_m_2.reason;
                if ((t0 === tok2)) {
                  return CheckoutDenied(t0, r);
                }
              }
              return null;
            }
          })();
          const __xar_m_2 = reg;
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "CheckoutH2Use")) {
            const sid = __xar_m_2.slotId;
            const c0 = __xar_m_2.client;
            const reused = __xar_m_2.reused;
            return runH2OnSlot(pool, origin, tlsP, host, auth, port, method, path, headers, body, deadlineNs, cap, topts, sid, c0, reused, resumed, canRetry, me, tok2);
          }
          return null;
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutH2Use")) {
        const sid = __xar_m.slotId;
        const cli = __xar_m.client;
        const reused = __xar_m.reused;
        return runH2OnSlot(pool, origin, tlsP, host, auth, port, method, path, headers, body, deadlineNs, cap, topts, sid, cli, reused, null, canRetry, me, tok);
      }
      return null;
    }
  }

  /** Run one H2 request strictly within deadline-ns, cancelling the stream via RST_STREAM on timeout. */
  // local
  /** @caps (!io !actors) */
  function h2RequestUntil(cli: h2.H2client, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, deadlineNs: bigint): h2.H2result {
    const aMs = msLeft(deadlineNs);
    if ((aMs <= 0n)) {
      return h2.h2err("request timeout");
    } else {
      const h = h2.acrH2RequestAsyncWithin(cli, method, path, headers, body, aMs);
      const sid = h2.h2streamhandleStreamId(h);
      if ((sid < 0n)) {
        return h2.h2err("stream failed to start");
      } else {
        const rMs = msLeft(deadlineNs);
        const r = ((rMs <= 0n) ? h2.h2err("request timeout") : h2.acrH2Await(h, rMs));
        const __xar_m = r;
        if (false) {
          if (al_equal(d, "request timeout")) {
            h2.acrH2CancelStream(cli, sid);
          }
          return r;
        }
        return r;
      }
    }
  }

  /**
   * Execute one HTTP/2 stream on a checked-out H2Slot:
   *   - per-stream timeout / RST_STREAM keeps the shared H2 connection healthy ('ok), never killing siblings
   *   - GOAWAY marks the slot draining ('drain) so sibling streams <= last-stream-id finish cleanly
   *   - fatal transport/protocol errors evict & close immediately ('dead)
   */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function runH2OnSlot(pool: HttpPool, origin: string, tlsP: boolean, host: string, auth: string, port: bigint, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, deadlineNs: bigint, cap: bigint, topts: ReadonlyMap<string, string>, slotId: bigint, cli: h2.H2client, reused: boolean, resumed: boolean, canRetry: boolean, me: Pid<PoolReply>, tok: bigint): HttpPoolResp | null {
    const coord = httppoolCoord(pool);
    const res_2 = h2RequestUntil(cli, method, path, headers, body, deadlineNs);
    const __xar_m = res_2;
    if (false) {
      safeSend(coord, PoolH2Done(origin, slotId, sym("ok"), null, me, tok));
      return makeHttppoolresp(status, hdrs, rbody, reused, resumed, "h2");
    }
    if (false) {
      safeSend(coord, PoolH2Done(origin, slotId, sym("ok"), null, me, tok));
      return null;
    }
    if (false) {
      const retry = (
        al_truthy(canRetry)
          ? (
            al_truthy(reused)
              ? (al_truthy(idempotentMethodP(method)) ? al_bool((msLeft(deadlineNs) > 0n)) : null)
              : null
          )
          : null
      );
      safeSend(coord, PoolH2Done(origin, slotId, sym("drain"), retry, me, tok));
      if (al_truthy(retry)) {
        return execH2(pool, origin, tlsP, host, auth, port, method, path, headers, body, deadlineNs, cap, topts, null);
      } else {
        return null;
      }
    }
    if (false) {
      if ((al_equal(detail, "request timeout") || al_equal(detail, "response body exceeds max-body"))) {
        safeSend(coord, PoolH2Done(origin, slotId, sym("ok"), null, me, tok));
        return null;
      } else if (al_equal(detail, "stream failed to start")) {
        const retry = (al_truthy(canRetry) ? al_bool((msLeft(deadlineNs) > 0n)) : null);
        safeSend(coord, PoolH2Done(origin, slotId, sym("drain"), retry, me, tok));
        if (al_truthy(retry)) {
          return execH2(pool, origin, tlsP, host, auth, port, method, path, headers, body, deadlineNs, cap, topts, null);
        } else {
          return null;
        }
      } else {
        const retry = (
          al_truthy(canRetry)
            ? (
              al_truthy(reused)
                ? (al_truthy(idempotentMethodP(method)) ? al_bool((msLeft(deadlineNs) > 0n)) : null)
                : null
            )
            : null
        );
        safeSend(coord, PoolH2Done(origin, slotId, sym("dead"), retry, me, tok));
        if (al_truthy(retry)) {
          return execH2(pool, origin, tlsP, host, auth, port, method, path, headers, body, deadlineNs, cap, topts, null);
        } else {
          return null;
        }
      }
    }
    return null;
  }

  /** Create a new actor-supervised persistent HTTP/1.1 + HTTPS/TLS-PSK + HTTP/2 connection pool. */
  /** @caps (!io !actors !try) */
  export function httpPoolNew(opts: HttpPoolOpts): HttpPool {
    const o = normOpts(opts);
    const st = makePoolst(o, new Map(), new Map(), new Map(), null, null, 1n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n);
    const coord = spawn(poolCoordLoop, [st]);
    const tgen = spawn(
      (() => {
        monitor(coord);
        return tokGenLoop(1n, coord);
      }),
      null
    );
    return makeHttppool(coord, tgen, o);
  }

  /**
   * Validate the request line target and route one pooled request to the HTTP/1.1, HTTPS, h2c or h2 executor;
   * host is the socket dial target, a non-empty auth overrides the HTTP/2 :authority, and cap bounds the body read.
   */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function poolDispatch(pool: HttpPool, scheme: string, origin: string, host: string, auth: string, port: bigint, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, timeoutMs: bigint, topts: ReadonlyMap<string, string>, cap: bigint): HttpPoolResp | null {
    const reqPath = ((al_len(path) > 0n) ? path : "/");
    const tmo = clampPos(timeoutMs, httppooloptsRequestTimeoutMs(httppoolOpts(pool)), 1n, 86400000n);
    const deadlineNs = al_wrap((net.acrMonotonicNs() + al_wrap((tmo * 1000000n))));
    if ((!(al_truthy(hp.httpTokenRangeP(method, 0n, al_len(method))) &&
      al_truthy(hp.wireAtomP(reqPath)) &&
      al_truthy(hp.wireAtomP(host)) &&
      (port > 0n)))) {
      return null;
    } else if (al_equal(scheme, "http")) {
      if (al_truthy(poolH1HeadersSafeP(headers, mapKeys(headers)))) {
        return execH1(pool, origin, null, host, port, method, reqPath, headers, body, deadlineNs, cap, topts);
      } else {
        return null;
      }
    } else if (al_equal(scheme, "https")) {
      if (al_truthy(poolH1HeadersSafeP(headers, mapKeys(headers)))) {
        return execH1(pool, origin, true, host, port, method, reqPath, headers, body, deadlineNs, cap, topts);
      } else {
        return null;
      }
    } else if (al_equal(scheme, "h2c")) {
      return execH2(pool, origin, null, host, auth, port, method, reqPath, headers, body, deadlineNs, cap, topts, true);
    } else if (al_equal(scheme, "h2")) {
      return execH2(pool, origin, true, host, auth, port, method, reqPath, headers, body, deadlineNs, cap, topts, true);
    } else {
      return null;
    }
  }

  /**
   * Perform a pooled HTTP/HTTPS/H2 request with explicit timeout-ms (<= 0 uses pool default) and optional TLS overrides.
   * Supported schemes: "http" (HTTP/1.1), "https" (TLS 1.3 + PSK), "h2c" (cleartext HTTP/2), "h2" (TLS 1.3 ALPN h2).
   */
  /** @caps (!io !fs-ro !actors !try) */
  export function httpPoolRequestOpts(pool: HttpPool, scheme: string, host: string, port: bigint, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, timeoutMs: bigint, tlsOverride: ReadonlyMap<string, string> | null): HttpPoolResp | null {
    const base = httppooloptsTlsOpts(httppoolOpts(pool));
    const hasSeed = (
      al_bool(base.has(sym("ephemeral-seed"))) ||
      (al_bool((!(tlsOverride === null))) && al_bool(tlsOverride.has(sym("ephemeral-seed"))))
    );
    if ((al_truthy(hasSeed) && (al_equal(scheme, "https") || al_equal(scheme, "h2")))) {
      return null;
    } else {
      const topts = buildTlsOpts(base, tlsOverride, "", "");
      return poolDispatch(pool, scheme, originKeyFor(scheme, host, port, topts), host, "", port, method, path, headers, body, timeoutMs, topts, 16777216n);
    }
  }

  /** Build a pinned dial target with no extra response cap (see HttpPoolDial for field semantics). */
  export function httpPoolDial(dialIp: string, authority: string, partitionKey: string, tlsOpts: ReadonlyMap<string, string>): HttpPoolDial {
    return makeHttppooldial(dialIp, authority, partitionKey, tlsOpts, 0n);
  }

  /**
   * Fail-closed check of a pinned request: "" when valid, else the first defect as a stable ERR_POOL_* code. An
   * authority port must equal port. TLS schemes need a DNS-name or IPv4 authority (no bracketed IPv6 SNI), a 32-byte
   * 'pin or a 'ca-pem after merging pool defaults (CA contents are verified at connect), never
   * 'insecure-skip-verify, and any explicit 'sni must equal the authority host.
   */
  /** @caps !io */
  export function httpPoolDialError(pool: HttpPool, scheme: string, d: HttpPoolDial, port: bigint): string {
    const ip = httppooldialDialIp(d);
    const asp = hc.httpAuthoritySplit(httppooldialAuthority(d));
    const ah = head(asp);
    const pk = httppooldialPartitionKey(d);
    const to_2 = buildTlsOpts(httppooloptsTlsOpts(httppoolOpts(pool)), httppooldialTlsOpts(d), "", "");
    const pin = al_map_get_or(to_2, sym("pin"), "");
    if ((!(al_equal(scheme, "http") ||
      al_equal(scheme, "https") ||
      al_equal(scheme, "h2c") ||
      al_equal(scheme, "h2")))) {
      return "ERR_POOL_SCHEME";
    } else if ((!((port > 0n) && (port <= 65535n)))) {
      return "ERR_POOL_PORT";
    } else if ((!al_truthy(hc.httpIpv4LiteralP(ip)))) {
      return "ERR_POOL_DIAL_IP";
    } else if ((al_equal(ah, "") || (!((tail(asp) === 0n) || (tail(asp) === port))))) {
      return "ERR_POOL_AUTHORITY";
    } else if ((!((al_len(pk) <= 2048n) && al_truthy(visibleP(pk, 0n, al_len(pk)))))) {
      return "ERR_POOL_PARTITION";
    } else if ((httppooldialMaxResponseBytes(d) < 0n)) {
      return "ERR_POOL_LIMIT";
    } else if ((al_equal(scheme, "http") || al_equal(scheme, "h2c"))) {
      return "";
    } else if ((httppooloptsTlsOpts(httppoolOpts(pool)).has(sym("ephemeral-seed")) ||
      httppooldialTlsOpts(d).has(sym("ephemeral-seed")))) {
      return "ERR_POOL_TLS_SEED";
    } else if (((al_at(httppooldialAuthority(d), 0n) === 91n) ||
      (!(al_equal(al_map_get_or(to_2, sym("sni"), ah), ah))))) {
      return "ERR_POOL_SNI";
    } else if ((!(al_equal(al_map_get_or(to_2, sym("insecure-skip-verify"), "false"), "false")))) {
      return "ERR_POOL_TLS_INSECURE";
    } else if ((!((al_len(pin) === 32n) ||
      (al_equal(pin, "") && (al_len(al_map_get_or(to_2, sym("ca-pem"), "")) > 0n))))) {
      return "ERR_POOL_TLS_TRUST";
    } else {
      return "";
    }
  }

  /**
   * DNS-rebind-safe pooled request: dials the validated dial-ip verbatim while sending the authority as the only
   * HTTP/1.1 Host (caller host headers are dropped) or as HTTP/2 :authority, and its host as TLS SNI. Connections,
   * H2 streams and PSK tickets are keyed by (partition-key, scheme, dial-ip, port, authority, cap, TLS scope), so
   * distinct sites, vhosts or pins never share one (a caller or pool-default 'session-ticket is dropped). Returns nil
   * on invalid input (before any I/O), on an unloadable 'ca-pem or client identity, on failure, or once a body exceeds
   * max-response-bytes (the read stops there and that HTTP/1.1 connection is not pooled).
   */
  /** @caps (!io !fs-ro !actors !try) */
  export function httpPoolRequestPinned(pool: HttpPool, scheme: string, d: HttpPoolDial, port: bigint, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, timeoutMs: bigint): HttpPoolResp | null {
    if ((!(al_equal(httpPoolDialError(pool, scheme, d, port), "")))) {
      return null;
    } else {
      const auth = httppooldialAuthority(d);
      const ip = httppooldialDialIp(d);
      const to_2 = mapDel(buildTlsOpts(httppooloptsTlsOpts(httppoolOpts(pool)), httppooldialTlsOpts(d), "", ""), sym("session-ticket"));
      const topts = mapPut(to_2, sym("sni"), head(hc.httpAuthoritySplit(auth)));
      const h1P = (al_equal(scheme, "http") || al_equal(scheme, "https"));
      const hdrs0 = stripHostHeaders(headers, mapKeys(headers), new Map());
      const cap0 = httppooldialMaxResponseBytes(d);
      const cap = (((cap0 > 0n) && (cap0 < 16777216n)) ? cap0 : 16777216n);
      const origin = dialOriginKey(scheme, ip, port, auth, httppooldialPartitionKey(d), topts, cap);
      return poolDispatch(pool, scheme, origin, ip, (al_truthy(h1P) ? "" : auth), port, method, path, (al_truthy(h1P) ? mapPut(hdrs0, "Host", auth) : hdrs0), body, timeoutMs, topts, cap);
    }
  }

  /** Perform a pooled HTTP/HTTPS/H2 request using the pool's default timeout and TLS options. */
  /** @caps (!io !fs-ro !actors !try) */
  export function httpPoolRequest(pool: HttpPool, scheme: string, host: string, port: bigint, method: string, path: string, headers: ReadonlyMap<string, string>, body: string): HttpPoolResp | null {
    return httpPoolRequestOpts(pool, scheme, host, port, method, path, headers, body, 0n, null);
  }

  /** Return a point-in-time HttpPoolStats snapshot (evicting expired idle sockets first). */
  /** @caps (!io !actors) */
  export function httpPoolStats(pool: HttpPool): HttpPoolStats {
    const coord = httppoolCoord(pool);
    const tok = nextTok(pool);
    const me: Pid<PoolReply> = self();
    if ((tok < 0n)) {
      return makeHttppoolstats(0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n);
    } else {
      send(coord, PoolStatsReq(me, tok));
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        return makeHttppoolstats(0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolStatsRes")) {
          const t0 = __xar_m.tok;
          const st = __xar_m.stats;
          if ((t0 === tok)) {
            return st;
          }
        }
        return null;
      }
    }
  }

  /**
   * Gracefully close all idle HTTP/1.1, HTTPS, and H2 connections, drain in-flight requests without leaking fds,
   * and stop the pool coordinator.
   */
  /** @caps (!io !actors) */
  export function httpPoolClose(pool: HttpPool): boolean {
    const coord = httppoolCoord(pool);
    const tok = nextTok(pool);
    const me: Pid<PoolReply> = self();
    monitor(coord);
    if ((tok < 0n)) {
      return true;
    } else {
      send(coord, PoolClose(me, tok));
      const ok = (() => {
        const __xar_msg = recvTimeout(10000n); // recv-match
        if (__xar_msg === null) {
          return null;
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PoolAck")) {
            const t0 = __xar_m.tok;
            const ok0 = __xar_m.ok;
            if ((t0 === tok)) {
              {
                const __xar_msg_2 = recvTimeout(5000n); // recv-match
                if (__xar_msg_2 === null) {
                  null;
                } else {
                  const __xar_m_2 = __xar_msg_2[1];
                  if (((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null)))) &&
                    ((p) => al_equal(p, coord))(head(tail(__xar_m_2))))) {
                    const p = head(tail(__xar_m_2));
                    true;
                  }
                }
              }
              return ok0;
            }
          }
          if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
            const p = head(tail(__xar_m));
            if (al_equal(p, coord)) {
              return true;
            }
          }
          return null;
        }
      })();
      send(httppoolTokGen(pool), TokStop());
      return ok;
    }
  }

  /**
   * Options of http-pool-request-pinned-ex: absolute monotonic deadline (net/acr-monotonic-ns), wire head cap
   * (1..1 MiB, cumulative over interim heads), body cap (0 keeps 16 MiB) and no-reuse (fresh, closed after use).
   */
  export interface HttpPoolReqOpts {
    readonly deadlineNs: bigint;
    readonly maxHeaderBytes: bigint;
    readonly maxResponseBytes: bigint;
    readonly noReuse: boolean;
  }

  /** Typed pinned response: status, raw header lines in wire order, the final head's raw byte count and the body. */
  export interface HttpPoolRespEx {
    readonly status: bigint;
    readonly headerList: readonly [string, string][];
    readonly headBytes: bigint;
    readonly body: string;
  }

  /**
   * Typed pinned failure. PoolErrTrust is a pre-I/O TLS policy refusal; PoolErrTlsOrConnect is every nil of the
   * TLS connector (never retried); only plaintext dials report PoolErrConnect. PoolErrReset0 means no response byte
   * arrived, unlike PoolErrReset. PoolErrBusy means all retained origin slots are in use.
   */
  export type HttpPoolErr = { tag: "PoolErrInvalid"; why: string } | { tag: "PoolErrTrust" } | { tag: "PoolErrConnect" } | { tag: "PoolErrTlsOrConnect" } | { tag: "PoolErrReset0" } | { tag: "PoolErrReset" } | { tag: "PoolErrTimeout" } | { tag: "PoolErrHeadTooLarge" } | { tag: "PoolErrBodyTooLarge" } | { tag: "PoolErrProtocol"; why: string } | { tag: "PoolErrBusy" } | { tag: "PoolErrClosed" };
  export function PoolErrInvalid(why: string): HttpPoolErr { return { tag: "PoolErrInvalid", why }; }
  export function PoolErrTrust(): HttpPoolErr { return { tag: "PoolErrTrust" }; }
  export function PoolErrConnect(): HttpPoolErr { return { tag: "PoolErrConnect" }; }
  export function PoolErrTlsOrConnect(): HttpPoolErr { return { tag: "PoolErrTlsOrConnect" }; }
  export function PoolErrReset0(): HttpPoolErr { return { tag: "PoolErrReset0" }; }
  export function PoolErrReset(): HttpPoolErr { return { tag: "PoolErrReset" }; }
  export function PoolErrTimeout(): HttpPoolErr { return { tag: "PoolErrTimeout" }; }
  export function PoolErrHeadTooLarge(): HttpPoolErr { return { tag: "PoolErrHeadTooLarge" }; }
  export function PoolErrBodyTooLarge(): HttpPoolErr { return { tag: "PoolErrBodyTooLarge" }; }
  export function PoolErrProtocol(why: string): HttpPoolErr { return { tag: "PoolErrProtocol", why }; }
  export function PoolErrBusy(): HttpPoolErr { return { tag: "PoolErrBusy" }; }
  export function PoolErrClosed(): HttpPoolErr { return { tag: "PoolErrClosed" }; }

  /**
   * Default pinned-ex options: deadline timeout-ms from now (clamped to 1..86400000 ms), 64 KiB head cap,
   * 16 MiB body cap, reuse allowed.
   */
  /** @caps !io */
  export function httpPoolReqOptsDefault(timeoutMs: bigint): HttpPoolReqOpts {
    return makeHttppoolreqopts(
      al_wrap((net.acrMonotonicNs() + al_wrap((clampPos(timeoutMs, 10000n, 1n, 86400000n) * 1000000n)))),
      65536n,
      16777216n,
      null
    );
  }

  /** HttpPoolErr of a failed -ex read outcome. */
  // local
  function readErr(r: hc.Httpreadex): HttpPoolErr {
    const tg = hc.httpreadexTag(r);
    if (al_eq(tg, sym("timeout"))) {
      return PoolErrTimeout();
    } else if (al_eq(tg, sym("head-too-large"))) {
      return PoolErrHeadTooLarge();
    } else if (al_eq(tg, sym("body-too-large"))) {
      return PoolErrBodyTooLarge();
    } else if (al_eq(tg, sym("closed"))) {
      return PoolErrClosed();
    } else if (al_eq(tg, sym("reset0"))) {
      return PoolErrReset0();
    } else if (al_eq(tg, sym("reset"))) {
      return PoolErrReset();
    } else {
      return PoolErrProtocol(hc.httpreadexWhy(r));
    }
  }

  /** Write wire[i..] to fd in slices of at most 16 KiB, the deadline checked before each slice: t iff all were sent. */
  // local
  /** @caps !io */
  function writeSlicesDl(fd: bigint, wire: string, i: bigint, dl: bigint): boolean {
    if ((i >= al_len(wire))) {
      return true;
    } else {
      const left = msLeft(dl);
      const j = ((al_wrap((i + 16384n)) < al_len(wire)) ? al_wrap((i + 16384n)) : al_len(wire));
      const nw = ((left <= 0n) ? null : net.acrTcpWriteOpt(fd, al_sub(wire, i, j), left));
      if (((!(nw === null)) && (nw === al_wrap((j - i))))) {
        return writeSlicesDl(fd, wire, j, dl);
      } else {
        return null;
      }
    }
  }

  /** Outcome of a failed request write on src: 'reset0 (no response byte arrived) or 'timeout. */
  // local
  /** @caps !io */
  function writeFail(src: hp.Dlsrc, dl: bigint): hc.Httpreadex {
    return hc.makeHttpreadex(
      ((msLeft(dl) <= 0n) ? sym("timeout") : sym("reset0")),
      "write failed",
      null,
      "",
      src
    );
  }

  /** One request and response on src before dl. */
  // local
  /** @caps !io */
  function exchangeEx(src: hp.Dlsrc, wire: string, method: string, dl: bigint, mh: bigint, mb: bigint): hc.Httpreadex {
    const __xar_m = src;
    if (false) {
      if (al_truthy(writeSlicesDl(fd, wire, 0n, dl))) {
        return hc.readHttpResponseEx(src, "", method, dl, mh, mb);
      } else {
        return writeFail(src, dl);
      }
    }
    if (false) {
      const c2 = tls.acrTlsWriteDeadline(c, wire, dl);
      if ((c2 === null)) {
        return writeFail(src, dl);
      } else {
        return hc.tlsReadHttpResponseEx(c2, "", method, dl, mh, mb);
      }
    }
    return null;
  }

  /** Close the connection of src (TLS close_notify best effort). */
  // local
  /** @caps (!io !try) */
  function closeSrc(src: hp.Dlsrc): boolean {
    const __xar_m = src;
    if (false) {
      return net.acrTcpClose(fd);
    }
    if (false) {
      const _ = xaTry(
        ((): boolean => {
          return tls.acrTlsClose(c);
        })
      );
      return true;
    }
    return null;
  }

  /** Return src to the idle set when keep, else close it, then release the checkout slot (with any TLS ticket). */
  // local
  /** @caps (!io !actors !try) */
  function releaseEx(coord: Pid<PoolCmd>, origin: string, src: hp.Dlsrc, keep: boolean, connected: boolean, resumed: boolean, tkt: string, idleNs: bigint, me: Pid<PoolReply>, tok: bigint): boolean {
    const exp = al_wrap((net.acrMonotonicNs() + idleNs));
    const ic: IdleConn | null = (
      al_truthy(keep)
        ? (() => {
          const __xar_m = src;
          if (false) {
            return IdleTcp(fd, exp);
          }
          if (false) {
            return IdleTls(c, exp);
          }
          return null;
        })()
        : null
    );
    if ((ic === null)) {
      closeSrc(src);
    }
    return sendReleaseH1(coord, origin, ic, connected, resumed, null, tkt, me, tok);
  }

  /**
   * Typed result of a finished exchange, releasing its connection (pooled only when ok, keep-alive and reusable); a
   * no-reuse exchange stores no TLS session ticket, so no-reuse callers never share resumption state.
   */
  // local
  /** @caps (!io !actors !try) */
  function finishEx(coord: Pid<PoolCmd>, origin: string, r: hc.Httpreadex, reuse: boolean, connected: boolean, resumed: boolean, tkt0: string, idleNs: bigint, me: Pid<PoolReply>, tok: bigint): res.Result<HttpPoolRespEx, HttpPoolErr> {
    const src = hc.httpreadexSrc(r);
    const rp = hc.httpreadexResp(r);
    const tkt = (
      (!al_truthy(reuse))
        ? ""
        : (() => {
          const __xar_m = src;
          if (false) {
            const t1 = tls.acrTlsTakeTicket(c);
            if ((al_len(t1) > 0n)) {
              return t1;
            } else {
              return tkt0;
            }
          }
          return tkt0;
        })()
    );
    releaseEx(coord, origin, src, (al_truthy(reuse) ? ((!(rp === null)) ? hc.httprespexKeepAlive(rp) : null) : null), connected, resumed, tkt, idleNs, me, tok);
    if ((rp === null)) {
      return res.err(readErr(r));
    } else {
      return res.ok(
        makeHttppoolrespex(
          hc.httprespexStatus(rp),
          hc.httprespexHeaderList(rp),
          hc.httprespexHeadBytes(rp),
          hc.httprespexBody(rp)
        )
      );
    }
  }

  /**
   * Fresh connection and exchange: http dials under the deadline (nil is PoolErrConnect); https gives the TLS
   * connector min(remaining, 15 s) as 'timeout-ms, and every nil it returns is PoolErrTlsOrConnect. A no-reuse
   * request never offers a cached PSK ticket.
   */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function freshEx(coord: Pid<PoolCmd>, origin: string, httpsP: boolean, ip: string, port: bigint, topts: ReadonlyMap<string, string>, tkt: string, wire: string, method: string, o: HttpPoolReqOpts, mb: bigint, idleNs: bigint, me: Pid<PoolReply>, tok: bigint): res.Result<HttpPoolRespEx, HttpPoolErr> {
    const dl = httppoolreqoptsDeadlineNs(o);
    const expired = al_bool((msLeft(dl) <= 0n));
    const mh = httppoolreqoptsMaxHeaderBytes(o);
    const top = (
      al_truthy(httpsP)
        ? buildTlsOpts(topts, null, (al_truthy(httppoolreqoptsNoReuse(o)) ? "" : tkt), "http/1.1")
        : null
    );
    const tlsDl = al_wrap((net.acrMonotonicNs() + 15000000000n));
    const dialDl = ((al_truthy(httpsP) && (tlsDl < dl)) ? tlsDl : dl);
    const src = openH1(coord, origin, me, tok, ip, port, top, dialDl);
    if ((src === null)) {
      sendReleaseH1(coord, origin, null, null, null, null, "", me, tok);
      return res.err((al_truthy(expired) ? PoolErrTimeout() : (al_truthy(httpsP) ? PoolErrTlsOrConnect() : ((msLeft(dl) <= 0n) ? PoolErrTimeout() : PoolErrConnect()))));
    } else {
      return finishEx(coord, origin, exchangeEx(src, wire, method, dl, mh, mb), al_bool((!al_truthy(httppoolreqoptsNoReuse(o)))), true, (() => {
        const __xar_m = src;
        if (false) {
          return tls.acrTlsResumed(c);
        }
        return null;
      })(), "", idleNs, me, tok);
    }
  }

  /**
   * Exchange on a pooled connection; a 0-byte stale keep-alive EOF or reset of an idempotent request is retried once
   * on a fresh connection under the same deadline and checkout slot.
   */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function reusedEx(coord: Pid<PoolCmd>, origin: string, httpsP: boolean, ip: string, port: bigint, topts: ReadonlyMap<string, string>, tkt: string, src: hp.Dlsrc, wire: string, method: string, o: HttpPoolReqOpts, mb: bigint, idleNs: bigint, me: Pid<PoolReply>, tok: bigint): res.Result<HttpPoolRespEx, HttpPoolErr> {
    const dl = httppoolreqoptsDeadlineNs(o);
    const r = exchangeEx(src, wire, method, dl, httppoolreqoptsMaxHeaderBytes(o), mb);
    const tg = hc.httpreadexTag(r);
    if (((al_eq(tg, sym("closed")) || al_eq(tg, sym("reset0"))) &&
      al_truthy(idempotentMethodP(method)) &&
      (msLeft(dl) > 0n))) {
      closeSrc(hc.httpreadexSrc(r));
      return freshEx(coord, origin, httpsP, ip, port, topts, tkt, wire, method, o, mb, idleNs, me, tok);
    } else {
      return finishEx(coord, origin, r, true, null, null, tkt, idleNs, me, tok);
    }
  }

  /**
   * Checkout under the absolute deadline (a timed-out wait is withdrawn by token and a late grant fenced) and dispatch.
   * A closed pool (token allocator or coordinator gone) answers PoolErrClosed at once, before the deadline check.
   */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function pinnedExRun(pool: HttpPool, origin: string, httpsP: boolean, ip: string, port: bigint, topts: ReadonlyMap<string, string>, wire: string, method: string, o: HttpPoolReqOpts, mb: bigint): res.Result<HttpPoolRespEx, HttpPoolErr> {
    const coord = httppoolCoord(pool);
    const idleNs = al_wrap((httppooloptsMaxIdleMs(httppoolOpts(pool)) * 1000000n));
    const live = (al_truthy(__acr_rt_pid_alive(httppoolTokGen(pool))) ? __acr_rt_pid_alive(coord) : null);
    const tok = (al_truthy(live) ? nextTok(pool) : -1n);
    const wMs = msLeft(httppoolreqoptsDeadlineNs(o));
    const me: Pid<PoolReply> = self();
    if (((tok < 0n) ||
      (wMs <= 0n) ||
      (!(al_truthy(safeSend(coord, PoolCheckout(origin, null, me, tok))))))) {
      return res.err((((tok < 0n) || (wMs > 0n)) ? PoolErrClosed() : PoolErrTimeout()));
    } else {
      const __xar_m = (() => {
    const __xar_msg = recvTimeout(wMs); // recv-match
    if (__xar_msg === null) {
      safeSend(coord, PoolWaitCancel(origin, null, me, tok));
      drainCancelH1(coord, origin, idleNs, me, tok);
      return CheckoutDenied(tok, "checkout timeout");
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutTcp")) {
        const t0 = __xar_m.tok;
        const fd = __xar_m.fd;
        if ((t0 === tok)) {
          return CheckoutTcp(t0, fd);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutTls")) {
        const t0 = __xar_m.tok;
        const c = __xar_m.conn;
        const tkt = __xar_m.ticket;
        if ((t0 === tok)) {
          return CheckoutTls(t0, c, tkt);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutFresh")) {
        const t0 = __xar_m.tok;
        const tkt = __xar_m.ticket;
        if ((t0 === tok)) {
          return CheckoutFresh(t0, tkt);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutDenied")) {
        const t0 = __xar_m.tok;
        const r = __xar_m.reason;
        if ((t0 === tok)) {
          return CheckoutDenied(t0, r);
        }
      }
      return null;
    }
  })();
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutFresh")) {
        const tkt = __xar_m.ticket;
        return freshEx(coord, origin, httpsP, ip, port, topts, tkt, wire, method, o, mb, idleNs, me, tok);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutTcp")) {
        const fd = __xar_m.fd;
        return reusedEx(coord, origin, httpsP, ip, port, topts, "", hp.dlfd(fd), wire, method, o, mb, idleNs, me, tok);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutTls")) {
        const c = __xar_m.conn;
        const tkt = __xar_m.ticket;
        return reusedEx(coord, origin, httpsP, ip, port, topts, tkt, hp.dltls(c), wire, method, o, mb, idleNs, me, tok);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CheckoutDenied")) {
        const r = __xar_m.reason;
        return res.err((al_equal(r, "checkout timeout") ? PoolErrTimeout() : (al_equal(r, "origin capacity") ? PoolErrBusy() : PoolErrClosed())));
      }
      return res.err(PoolErrClosed());
    }
  }

  /**
   * http-pool-request-pinned with one absolute deadline, a wire head cap and typed errors (HTTP/1.1 schemes "http" and
   * "https"): every dial, checkout, read, plaintext write slice and TLS write batch stops at o's deadline-ns (only the
   * TLS handshake connector is bounded by min(remaining, 15 s)), 101 is refused, and the raw header list is returned.
   * With no-reuse the connection is fresh and closed after the response. Validation happens before any I/O.
   */
  /** @caps (!io !fs-ro !actors !try) */
  export function httpPoolRequestPinnedEx(pool: HttpPool, scheme: string, d: HttpPoolDial, port: bigint, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, o: HttpPoolReqOpts): res.Result<HttpPoolRespEx, HttpPoolErr> {
    const code = httpPoolDialError(pool, scheme, d, port);
    const reqPath = ((al_len(path) > 0n) ? path : "/");
    const mh = httppoolreqoptsMaxHeaderBytes(o);
    const mb0 = httppoolreqoptsMaxResponseBytes(o);
    const cap0 = httppooldialMaxResponseBytes(d);
    const mb = (() => {
      const a = ((mb0 > 0n) ? mb0 : 16777216n);
      if (((cap0 > 0n) && (cap0 < a))) {
        return cap0;
      } else {
        return a;
      }
    })();
    if ((al_equal(code, "ERR_POOL_SNI") ||
      al_equal(code, "ERR_POOL_TLS_INSECURE") ||
      al_equal(code, "ERR_POOL_TLS_TRUST"))) {
      return res.err(PoolErrTrust());
    } else if ((!(al_equal(code, "")))) {
      return res.err(PoolErrInvalid(code));
    } else if ((!(al_equal(scheme, "http") || al_equal(scheme, "https")))) {
      return res.err(PoolErrInvalid("ERR_POOL_SCHEME"));
    } else if ((!(al_truthy(hp.httpTokenRangeP(method, 0n, al_len(method))) &&
      (!(al_equal(method, "CONNECT"))) &&
      al_truthy(hp.wireAtomP(reqPath)) &&
      al_truthy(poolH1HeadersSafeP(headers, mapKeys(headers)))))) {
      return res.err(PoolErrInvalid("ERR_POOL_REQUEST"));
    } else if (((mh < 64n) || (mh > 1048576n) || (mb0 < 0n) || (mb0 > 1073741824n) || (mb > 1073741824n))) {
      return res.err(PoolErrInvalid("ERR_POOL_LIMIT"));
    } else if ((msLeft(httppoolreqoptsDeadlineNs(o)) <= 0n)) {
      return res.err(PoolErrTimeout());
    } else {
      const auth = httppooldialAuthority(d);
      const ip = httppooldialDialIp(d);
      const to_2 = mapDel(buildTlsOpts(httppooloptsTlsOpts(httppoolOpts(pool)), httppooldialTlsOpts(d), "", ""), sym("session-ticket"));
      const topts = mapPut(to_2, sym("sni"), head(hc.httpAuthoritySplit(auth)));
      const nr = httppoolreqoptsNoReuse(o);
      const origin = (dialOriginKey(scheme, ip, port, auth, httppooldialPartitionKey(d), topts, mb) + (al_truthy(nr) ? "#no-reuse" : "#ex"));
      const wire = hc.formatHttpRequestWire(
        ip,
        port,
        method,
        reqPath,
        mapPut(stripHostHeaders(headers, mapKeys(headers), new Map()), "Host", auth),
        body,
        al_bool((!al_truthy(nr)))
      );
      return pinnedExRun(pool, origin, al_equal(scheme, "https"), ip, port, topts, wire, method, o, mb);
    }
  }

}

