// [Alien pure view (ts) | 109 fns, 23 structs | 81 effectful]
// effects: spawn=9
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

import * as wire from "./acr_ws_wire";

import * as h1x from "./http1_lex";

export namespace acr_ws {
  // export: wsconn, wsmessage, wsserver, wsopts, make-wsopts, wsopts-max-frame-bytes, wsopts-read-timeout-ms, wsopts-write-timeout-ms, wsopts-accept-poll-ms, wsmessage-kind, wsmessage-data, wsmessage-code, wsconn-path, wsconn-headers, wsconn-is-client, wsconn-max-frame-bytes, acr-ws-sha1, acr-ws-base64-encode, acr-ws-accept-key, acr-ws-rand-bytes, acr-ws-default-opts, acr-ws-upgrade, acr-ws-serve-opts, acr-ws-serve, acr-ws-port, acr-ws-stop, acr-ws-connect-opts, acr-ws-connect, acr-ws-send-text, acr-ws-send-binary, acr-ws-send-fragment, acr-ws-ping, acr-ws-recv, acr-ws-recv-timeout, acr-ws-close, acr-wss-serve, acr-wss-serve-opts, acr-wss-connect-pinned, acr-wss-connect-ca

  /**
   * Configuration options for WebSocket servers, upgrades, and clients.
   * max-frame-bytes caps both single frames and reassembled fragmented messages (default 4 MiB).
   */
  export interface WsOpts {
    readonly maxFrameBytes: bigint;
    readonly readTimeoutMs: bigint;
    readonly writeTimeoutMs: bigint;
    readonly acceptPollMs: bigint;
  }

  /**
   * Full-duplex-safe actor-native WebSocket connection handle.
   * Dedicated writer and reader actors serialize concurrent sends and buffered reads across green actors.
   */
  export interface WsConn {
    readonly fd: bigint;
    readonly isClient: boolean;
    readonly maxFrameBytes: bigint;
    readonly timeoutMs: bigint;
    readonly writer: Pid<WsWriterCmd>;
    readonly reader: Pid<WsReaderCmd>;
    readonly path: string;
    readonly headers: ReadonlyMap<string, string>;
  }

  /**
   * Decoded WebSocket message returned by acr-ws-recv / acr-ws-recv-timeout.
   * kind is one of 'text, 'binary, 'pong, 'close, or 'error; code is status code (0 for data/pong).
   */
  export interface WsMessage {
    readonly kind: string;
    readonly data: string;
    readonly code: bigint;
  }

  /** Running supervised WebSocket server handle. */
  export interface WsServer {
    readonly lfd: bigint;
    readonly port: bigint;
    readonly sup: Pid<sup.Supctl>;
    readonly reaper: Pid<WsReaperMsg>;
  }

  /** Replies an actor owning a WsConn receives from the connection's dedicated writer and reader actors. */
  export type WsConnReply = WsWriterReply | WsReaderReply;

  /** Messages sent to a connection's dedicated writer actor. */
  export type WsWriterCmd = { tag: "WsWriteFrame"; replyTo: Pid<WsWriterReply>; opcode: bigint; fin: boolean; payload: string } | { tag: "WsWriteClose"; replyTo: Pid<WsWriterReply>; code: bigint; reason: string; shutdownFd: boolean } | { tag: "WsWriterStop"; replyTo: Pid<WsWriterReply> } | { tag: "WsWriteKeyUpdate" };
  export function WsWriteFrame(replyTo: Pid<WsWriterReply>, opcode: bigint, fin: boolean, payload: string): WsWriterCmd { return { tag: "WsWriteFrame", replyTo, opcode, fin, payload }; }
  export function WsWriteClose(replyTo: Pid<WsWriterReply>, code: bigint, reason: string, shutdownFd: boolean): WsWriterCmd { return { tag: "WsWriteClose", replyTo, code, reason, shutdownFd }; }
  export function WsWriterStop(replyTo: Pid<WsWriterReply>): WsWriterCmd { return { tag: "WsWriterStop", replyTo }; }
  export function WsWriteKeyUpdate(): WsWriterCmd { return { tag: "WsWriteKeyUpdate" }; }

  /** Reply from writer actor confirming whether the frame/close completed, tagged with writer pid. */
  export type WsWriterReply = { tag: "WsWriteAck"; from: Pid<WsWriterCmd>; ok: boolean; alreadyClosed: boolean };
  export function WsWriteAck(from: Pid<WsWriterCmd>, ok: boolean, alreadyClosed: boolean): WsWriterReply { return { tag: "WsWriteAck", from, ok, alreadyClosed }; }

  /**
   * Messages sent to a connection's dedicated reader actor.
   * WsReaderPumpData / WsReaderPumpEof carry decrypted plaintext from a WSS connection's TLS pump.
   */
  export type WsReaderCmd = { tag: "WsReadMsg"; replyTo: Pid<WsReaderReply>; timeoutMs: bigint } | { tag: "WsReaderDrainClose"; replyTo: Pid<WsReaderReply>; timeoutMs: bigint } | { tag: "WsReaderStop"; replyTo: Pid<WsReaderReply> } | { tag: "WsReaderPumpData"; chunk: string } | { tag: "WsReaderPumpEof" };
  export function WsReadMsg(replyTo: Pid<WsReaderReply>, timeoutMs: bigint): WsReaderCmd { return { tag: "WsReadMsg", replyTo, timeoutMs }; }
  export function WsReaderDrainClose(replyTo: Pid<WsReaderReply>, timeoutMs: bigint): WsReaderCmd { return { tag: "WsReaderDrainClose", replyTo, timeoutMs }; }
  export function WsReaderStop(replyTo: Pid<WsReaderReply>): WsReaderCmd { return { tag: "WsReaderStop", replyTo }; }
  export function WsReaderPumpData(chunk: string): WsReaderCmd { return { tag: "WsReaderPumpData", chunk }; }
  export function WsReaderPumpEof(): WsReaderCmd { return { tag: "WsReaderPumpEof" }; }

  /**
   * Reply from reader actor carrying decoded message or nil on timeout/EOF, tagged with reader pid.
   * Callers drain stale answers and kill a reader that misses its deadline, so tags never go stale.
   */
  export type WsReaderReply = { tag: "WsReadAns"; from: Pid<WsReaderCmd>; msg: WsMessage | null };
  export function WsReadAns(from: Pid<WsReaderCmd>, msg: WsMessage | null): WsReaderReply { return { tag: "WsReadAns", from, msg }; }

  /** Internal messages handled by the WebSocket server connection reaper actor. */
  export type WsReaperMsg = { tag: "WsReaperAccept"; cfd: bigint } | { tag: "WsReaperTrack"; cpid: Pid<WsConnReply>; writer: Pid<WsWriterCmd>; reader: Pid<WsReaderCmd> } | { tag: "WsReaperClosed"; cpid: Pid<WsConnReply> } | { tag: "WsReaperStop"; replyTo: Pid<WsReaperReply> };
  export function WsReaperAccept(cfd: bigint): WsReaperMsg { return { tag: "WsReaperAccept", cfd }; }
  export function WsReaperTrack(cpid: Pid<WsConnReply>, writer: Pid<WsWriterCmd>, reader: Pid<WsReaderCmd>): WsReaperMsg { return { tag: "WsReaperTrack", cpid, writer, reader }; }
  export function WsReaperClosed(cpid: Pid<WsConnReply>): WsReaperMsg { return { tag: "WsReaperClosed", cpid }; }
  export function WsReaperStop(replyTo: Pid<WsReaperReply>): WsReaperMsg { return { tag: "WsReaperStop", replyTo }; }

  /** Reply from the reaper actor confirming shutdown, tagged with the reaper pid. */
  export type WsReaperReply = { tag: "WsReaperStopped"; from: Pid<WsReaperMsg> };
  export function WsReaperStopped(from: Pid<WsReaperMsg>): WsReaperReply { return { tag: "WsReaperStopped", from }; }

  /** Tracked resource record for one active server connection actor. */
  export interface WsConnTrack {
    readonly cfd: bigint;
    readonly writer: Pid<WsWriterCmd> | null;
    readonly reader: Pid<WsReaderCmd> | null;
  }

  /**
   * Actors the reaper killed and still owes a 'down notice, kept one map per protocol so every
   * tracked handle keeps its own invariant message type.
   */
  export interface WsPendingDowns {
    readonly conns: ReadonlyMap<Pid<WsConnReply>, boolean>;
    readonly writers: ReadonlyMap<Pid<WsWriterCmd>, boolean>;
    readonly readers: ReadonlyMap<Pid<WsReaderCmd>, boolean>;
  }

  /** Result of reading one raw WebSocket frame from the buffered TCP stream at cursor (next-buf, next-off). */
  export type WsFrameRes = { tag: "WsFrameOk"; fin: boolean; rsv: bigint; opcode: bigint; masked: boolean; payload: string; nextBuf: string; nextOff: bigint } | { tag: "WsFrameProtoErr"; code: bigint; detail: string; nextBuf: string; nextOff: bigint } | { tag: "WsFrameTimeout"; partialBuf: string; partialOff: bigint } | { tag: "WsFrameEof" };
  export function WsFrameOk(fin: boolean, rsv: bigint, opcode: bigint, masked: boolean, payload: string, nextBuf: string, nextOff: bigint): WsFrameRes { return { tag: "WsFrameOk", fin, rsv, opcode, masked, payload, nextBuf, nextOff }; }
  export function WsFrameProtoErr(code: bigint, detail: string, nextBuf: string, nextOff: bigint): WsFrameRes { return { tag: "WsFrameProtoErr", code, detail, nextBuf, nextOff }; }
  export function WsFrameTimeout(partialBuf: string, partialOff: bigint): WsFrameRes { return { tag: "WsFrameTimeout", partialBuf, partialOff }; }
  export function WsFrameEof(): WsFrameRes { return { tag: "WsFrameEof" }; }

  /** Result of reading an HTTP Upgrade header block from a socket. */
  export type WsHdrReadRes = { _tag: "WsHdrOk"; block: string; rest: string } | { _tag: "WsHdrErr"; tag: string; detail: string };
  export function WsHdrOk(block: string, rest: string): WsHdrReadRes { return { _tag: "WsHdrOk", block, rest }; }
  export function WsHdrErr(tag: string, detail: string): WsHdrReadRes { return { _tag: "WsHdrErr", tag, detail }; }

  /** Result of gathering at least want bytes from a buffered TCP stream, preserving partial bytes on timeout. */
  export type WsExactRes = { tag: "WsExactOk"; data: string } | { tag: "WsExactTimeout"; partialBuf: string } | { tag: "WsExactErr" };
  export function WsExactOk(data: string): WsExactRes { return { tag: "WsExactOk", data }; }
  export function WsExactTimeout(partialBuf: string): WsExactRes { return { tag: "WsExactTimeout", partialBuf }; }
  export function WsExactErr(): WsExactRes { return { tag: "WsExactErr" }; }

  /** In-progress fragmented message state preserved across ws:// receive timeouts. */
  export interface WsFragState {
    readonly op: bigint;
    readonly totalLen: bigint;
    readonly parts: readonly string[];
    readonly count: bigint;
  }

  /** One-slot auto-Pong credit window for ws:// reader (mirrors WssRd pong-out/pong-pend, RFC 6455 5.5.3). */
  export interface WsPongWin {
    readonly out: boolean;
    readonly pend: string | null;
  }

  /** Outcome of one ws-read-message-loop invocation: decoded message, leftover cursor, fragment state, pong window, and terminal flag. */
  export interface WsReadStep {
    readonly msg: WsMessage | null;
    readonly nextBuf: string;
    readonly nextOff: bigint;
    readonly frag: WsFragState;
    readonly pong: WsPongWin;
    readonly terminal: boolean;
  }

  /** Compute the raw 20-byte SHA-1 digest of msg (RFC 3174). */
  export function acrWsSha1(msg: string): string {
    return wire.acrWsSha1(msg);
  }

  /** Encode raw byte string data using standard RFC 4648 Base64 with '=' padding. */
  export function acrWsBase64Encode(data: string): string {
    return wire.acrWsBase64Encode(data);
  }

  /** Compute RFC 6455 Sec-WebSocket-Accept = Base64(SHA-1(key + GUID)). */
  export function acrWsAcceptKey(clientKey: string): string {
    return wire.acrWsAcceptKey(clientKey);
  }

  /** Generate n cryptographic random bytes from the OS CSPRNG (0 <= n <= 1048576). */
  /** @caps !fs-ro */
  export function acrWsRandBytes(n: bigint): string {
    return wire.acrWsRandBytes(n);
  }

  /** Return the last n bytes of s (or all of s when shorter) for O(N) delimiter overlap probing. */
  // local
  function wsTail(s: string, n: bigint): string {
    const m = al_len(s);
    if ((m <= n)) {
      return s;
    } else {
      return al_sub(s, al_wrap((m - n)), m);
    }
  }

  /** Timeout for the next header read: -1 (wait forever) for the infinite deadline -1, 0 once it expired. */
  // local
  /** @caps !io */
  function wsHdrMsLeft(deadlineNs: bigint): bigint {
    if ((deadlineNs < 0n)) {
      return -1n;
    } else {
      return wssMsLeft(deadlineNs);
    }
  }

  /** Split a completed HTTP Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes. */
  // local
  function wsHdrSplit(full: string, idx: bigint, maxBytes: bigint): WsHdrReadRes {
    if ((idx > maxBytes)) {
      return WsHdrErr(sym("too-large"), "header too large");
    } else {
      const after = al_wrap((idx + 4n));
      const flen = al_len(full);
      return WsHdrOk(al_sub(full, 0n, idx), ((after === flen) ? "" : al_sub(full, after, flen)));
    }
  }

  /**
   * O(N) gather loop behind read-http-hdr-block: accumulates chunks in parts and probes only (tail + chunk)
   * for "\r\n\r\n" under one monotonic deadline-ns (prevents quadratic copying on 1-byte TCP trickles).
   */
  // local
  /** @caps !io */
  function readHttpHdrGather(fd: bigint, parts: readonly string[], total: bigint, tail_2: string, maxBytes: bigint, deadlineNs: bigint): WsHdrReadRes {
    const ms = wsHdrMsLeft(deadlineNs);
    if ((total >= al_wrap((maxBytes + 4n)))) {
      return WsHdrErr(sym("too-large"), "header too large");
    } else if ((ms === 0n)) {
      return WsHdrErr(sym("timeout"), "header read timeout");
    } else {
      const rem = al_wrap((al_wrap((maxBytes + 4n)) - total));
      const want = ((rem < 4096n) ? rem : 4096n);
      const chunk = net.acrTcpReadOpt(fd, want, ms);
      if ((chunk === null)) {
        return WsHdrErr(sym("timeout"), "header read timeout");
      } else if ((al_len(chunk) === 0n)) {
        return WsHdrErr(sym("eof"), ((total === 0n) ? "unexpected eof" : "unexpected eof in headers"));
      } else {
        const probe = ((al_len(tail_2) === 0n) ? chunk : (tail_2 + chunk));
        const k = stringFind(probe, "\r\n\r\n", 0n);
        const nextParts = cons(chunk, parts);
        const nextTotal = al_wrap((total + al_len(chunk)));
        if ((k >= 0n)) {
          return wsHdrSplit(wsJoinChunks(nextParts), al_wrap((al_wrap((total - al_len(tail_2))) + k)), maxBytes);
        } else {
          return readHttpHdrGather(fd, nextParts, nextTotal, wsTail(probe, 3n), maxBytes, deadlineNs);
        }
      }
    }
  }

  /**
   * Read HTTP headers until "\r\n\r\n" (bounded by max-bytes and one deadline of timeout-ms across all reads,
   * like the WSS handshake, so a 1-byte trickle cannot hold the handshake open or cause O(N^2) copying).
   */
  // local
  /** @caps !io */
  function readHttpHdrBlock(fd: bigint, buf: string, maxBytes: bigint, timeoutMs: bigint, scanFrom: bigint): WsHdrReadRes {
    const blen = al_len(buf);
    const idx = ((blen === 0n) ? -1n : stringFind(buf, "\r\n\r\n", scanFrom));
    if ((idx >= 0n)) {
      return wsHdrSplit(buf, idx, maxBytes);
    } else if ((blen >= al_wrap((maxBytes + 4n)))) {
      return WsHdrErr(sym("too-large"), "header too large");
    } else {
      return readHttpHdrGather(fd, ((blen === 0n) ? null : [buf]), blen, wsTail(buf, 3n), maxBytes, wssDeadline(timeoutMs));
    }
  }

  /** Return an empty ws:// fragmentation state. */
  // local
  function wsEmptyFrag(): WsFragState {
    return makeWsfragstate(0n, 0n, null, 0n);
  }

  /** Return an idle ws:// auto-Pong credit window with no Pong in flight. */
  // local
  function wsEmptyPong(): WsPongWin {
    return makeWspongwin(null, null);
  }

  /** Retire one in-flight ws:// Pong on writer ack: dispatch the latest queued Ping payload if any, unless closed. */
  // local
  /** @caps !actors */
  function wsPongAcked(pw: WsPongWin, writer: Pid<WsWriterCmd>, closed: boolean): WsPongWin {
    const pending = wspongwinPend(pw);
    if (al_truthy(closed)) {
      return wsEmptyPong();
    } else if ((pending === null)) {
      return makeWspongwin(null, null);
    } else {
      wssPostFrame(writer, 10n, pending);
      return makeWspongwin(true, null);
    }
  }

  /** Non-blockingly drain ready writer acknowledgements in the ws:// reader mailbox to free Pong credit. */
  // local
  /** @caps !actors */
  function wsPongDrainAcks(pw: WsPongWin, writer: Pid<WsWriterCmd>): WsPongWin {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return pw;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsWriteAck")) {
        return wsPongDrainAcks(wsPongAcked(pw, writer, null), writer);
      }
      return null;
    }
  }

  /** Answer a ws:// Ping with at most one in-flight Pong (RFC 6455 5.5.3), never blocking on writer backpressure. */
  // local
  /** @caps !actors */
  function wsQueuePong(pw: WsPongWin, writer: Pid<WsWriterCmd>, payload: string): WsPongWin {
    const pw1 = wsPongDrainAcks(pw, writer);
    if (al_truthy(wspongwinOut(pw1))) {
      return makeWspongwin(true, payload);
    } else {
      wssPostFrame(writer, 10n, payload);
      return makeWspongwin(true, null);
    }
  }

  /** Join a reversed chunk list into one contiguous byte string. */
  // local
  function wsJoinChunks(chunks: readonly string[]): string {
    if ((chunks === null)) {
      return "";
    } else if ((tail(chunks) === null)) {
      return head(chunks);
    } else {
      return bytesConcat(reverse(chunks));
    }
  }

  /** Convert a relative ws:// read timeout-ms to a deadline token: -1 infinite, -2 non-blocking poll (0), or >= 0 ns. */
  // local
  /** @caps !io */
  function wsReadDeadline(timeoutMs: bigint): bigint {
    if ((timeoutMs < 0n)) {
      return -1n;
    } else if ((timeoutMs === 0n)) {
      return -2n;
    } else {
      return wssDeadline(timeoutMs);
    }
  }

  /** True when a non-blocking poll (-2) has completed one step or a monotonic deadline-ns has elapsed. */
  // local
  /** @caps !io */
  function wsDeadlineExpiredP(deadlineNs: bigint): boolean {
    return (
      al_bool((deadlineNs === -2n)) ||
      (al_bool((deadlineNs >= 0n)) && al_bool((wssMsLeft(deadlineNs) === 0n)))
    );
  }

  /**
   * Read from fd into reversed chunk list until at least want bytes are gathered, preserving all
   * already-read bytes on timeout. deadline-ns is -1 (infinite), -2 (non-blocking MSG_DONTWAIT), or >= 0.
   */
  // local
  /** @caps !io */
  function readAtLeastMore(fd: bigint, want: bigint, got: bigint, deadlineNs: bigint, chunks: readonly string[]): WsExactRes {
    if ((got >= want)) {
      return WsExactOk(wsJoinChunks(chunks));
    } else {
      const rem = al_wrap((want - got));
      const ask = ((rem < 4096n) ? 4096n : ((rem > 65536n) ? 65536n : rem));
      const ms = ((deadlineNs === -1n) ? -1n : ((deadlineNs === -2n) ? 0n : wssMsLeft(deadlineNs)));
      const chunk = (((deadlineNs >= 0n) && (ms === 0n)) ? null : net.acrTcpReadOpt(fd, ask, ms));
      if ((chunk === null)) {
        return WsExactTimeout(wsJoinChunks(chunks));
      } else if ((al_len(chunk) === 0n)) {
        return WsExactErr();
      } else {
        return readAtLeastMore(fd, want, al_wrap((got + al_len(chunk))), deadlineNs, cons(chunk, chunks));
      }
    }
  }

  /** Write complete string data to fd within timeout-ms, returning t iff every byte was sent. */
  // local
  /** @caps !io */
  function tcpWriteAll(fd: bigint, data: string, timeoutMs: bigint): boolean {
    const nw = net.acrTcpWriteOpt(fd, data, timeoutMs);
    return (al_bool((!(nw === null))) && al_bool((nw === al_len(data))));
  }

  /**
   * Read and validate one RFC 6455 frame from fd + buf[off..) in O(wire) time using wss-parse-frame:
   * advances off in place without copying the unread remainder, compacting only when more bytes are needed.
   */
  // local
  /** @caps !io */
  function readOneFrame(fd: bigint, buf: string, off: bigint, isClient: boolean, maxFrameBytes: bigint, deadlineNs: bigint): WsFrameRes {
    const __xar_m = wssParseFrame(buf, off, isClient, maxFrameBytes);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WssParseFrame")) {
      const fin = __xar_m.fin;
      const opcode = __xar_m.opcode;
      const payload = __xar_m.payload;
      const used = __xar_m.used;
      const off1 = al_wrap((off + used));
      const blen = al_len(buf);
      if ((off1 === blen)) {
        return WsFrameOk(fin, 0n, opcode, null, payload, "", 0n);
      } else {
        return WsFrameOk(fin, 0n, opcode, null, payload, buf, off1);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WssParseErr")) {
      const code = __xar_m.code;
      const detail = __xar_m.detail;
      return WsFrameProtoErr(code, detail, buf, off);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WssParseNeed")) {
      const need = __xar_m.need;
      const blen = al_len(buf);
      const rest = ((off === 0n) ? buf : al_sub(buf, off, blen));
      const rlen = al_len(rest);
      const __xar_m_2 = readAtLeastMore(fd, need, rlen, deadlineNs, ((rlen === 0n) ? null : [rest]));
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "WsExactOk")) {
        const buf1 = __xar_m_2.data;
        return readOneFrame(fd, buf1, 0n, isClient, maxFrameBytes, deadlineNs);
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "WsExactTimeout")) {
        const partial = __xar_m_2.partialBuf;
        return WsFrameTimeout(partial, 0n);
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "WsExactErr")) {
        return WsFrameEof();
      }
      return null;
    }
    return null;
  }

  /**
   * Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p):
   * registration-free local actor liveness check (no monitor allocation per send/recv).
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

  /** Discard writer acknowledgements left over from an earlier timed-out request (requests are synchronous). */
  // local
  /** @caps !actors */
  function wsFlushWriteAcks(): boolean {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return true;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsWriteAck")) {
        return wsFlushWriteAcks();
      }
      return null;
    }
  }

  /**
   * Wait up to rem-ms for writer's acknowledgement, checking liveness on doubling slices so a closed or
   * crashed writer returns nil promptly instead of stalling for 30 s.
   */
  // local
  /** @caps !actors */
  function wsAwaitWriteAck(writer: Pid<WsWriterCmd>, sliceMs: bigint, remMs: bigint): boolean {
    if ((remMs <= 0n)) {
      return null;
    } else {
      const w = ((remMs < sliceMs) ? remMs : sliceMs);
      const st = (() => {
        const __xar_msg = recvTimeout(w); // recv-match
        if (__xar_msg === null) {
          return sym("wait");
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsWriteAck")) {
            const from = __xar_m.from;
            const ok = __xar_m.ok;
            if (al_equal(from, writer)) {
              if (al_truthy(ok)) {
                return sym("ok");
              } else {
                return sym("fail");
              }
            }
          }
          return null;
        }
      })();
      if (al_eq(st, sym("ok"))) {
        return true;
      } else if (al_eq(st, sym("fail"))) {
        return null;
      } else if (al_truthy(__acr_rt_pid_alive(writer))) {
        return wsAwaitWriteAck(writer, ((sliceMs < 500n) ? al_wrap((sliceMs * 2n)) : 500n), al_wrap((remMs - w)));
      } else {
        const __xar_msg = recvTimeout(0n); // recv-match
        if (__xar_msg === null) {
          return null;
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsWriteAck")) {
            const from = __xar_m.from;
            const ok = __xar_m.ok;
            if (al_equal(from, writer)) {
              return ok;
            }
          }
          return null;
        }
      }
    }
  }

  /** Synchronously request writer actor to transmit one frame, returning t on success (nil immediately if dead). */
  // local
  /** @caps !actors */
  function writerSendFrame(writer: Pid<WsWriterCmd>, opcode: bigint, fin: boolean, payload: string): boolean {
    wsFlushWriteAcks();
    if ((!al_truthy(__acr_rt_pid_alive(writer)))) {
      return null;
    } else {
      const me = self();
      send(writer, WsWriteFrame(me, opcode, fin, payload));
      return wsAwaitWriteAck(writer, 50n, 30000n);
    }
  }

  /** Dedicated per-connection writer actor serializing all outgoing frames and close handshake on fd. */
  // local
  /** @caps (!io !fs-ro !actors) */
  function wsWriterLoop(fd: bigint, isClient: boolean, writeTmo: bigint, closeSent: boolean, fdClosed: boolean, owner: Pid<WsConnReply> | null): string {
    const wself = self();
    const __xar_msg = recv(); // recv-match
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (((!(owner === null)) && al_equal(p, owner))) {
        if ((al_eq(reason, sym("normal")) && (!al_truthy(fdClosed)))) {
          net.acrTcpClose(fd);
        }
        return sym("owner-down");
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsWriteFrame")) {
      const replyTo = __xar_msg.replyTo;
      const opcode = __xar_msg.opcode;
      const fin = __xar_msg.fin;
      const payload = __xar_msg.payload;
      if ((al_truthy(closeSent) || al_truthy(fdClosed))) {
        send(replyTo, WsWriteAck(wself, null, true));
        return wsWriterLoop(fd, isClient, writeTmo, closeSent, fdClosed, owner);
      } else {
        const mask4 = (al_truthy(isClient) ? acrWsRandBytes(4n) : "");
        const wire_2 = wire.encodeWsFrame(opcode, fin, isClient, mask4, payload);
        const ok = tcpWriteAll(fd, wire_2, writeTmo);
        send(replyTo, WsWriteAck(wself, ok, null));
        return wsWriterLoop(fd, isClient, writeTmo, closeSent, fdClosed, owner);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsWriteClose")) {
      const replyTo = __xar_msg.replyTo;
      const code = __xar_msg.code;
      const reason = __xar_msg.reason;
      const shutdownFd = __xar_msg.shutdownFd;
      const already = closeSent;
      const ok = (
        (al_truthy(closeSent) || al_truthy(fdClosed))
          ? true
          : (() => {
            const payload = wire.encodeClosePayload(code, reason);
            const mask4 = (al_truthy(isClient) ? acrWsRandBytes(4n) : "");
            const wire_2 = wire.encodeWsFrame(8n, true, isClient, mask4, payload);
            return tcpWriteAll(fd, wire_2, writeTmo);
          })()
      );
      const _cl = ((al_truthy(shutdownFd) && (!al_truthy(fdClosed))) ? net.acrTcpClose(fd) : null);
      const nextClosed = (al_truthy(fdClosed) ? fdClosed : shutdownFd);
      send(replyTo, WsWriteAck(wself, ok, already));
      return wsWriterLoop(fd, isClient, writeTmo, true, nextClosed, owner);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsWriterStop")) {
      const replyTo = __xar_msg.replyTo;
      if ((!al_truthy(fdClosed))) {
        net.acrTcpClose(fd);
      }
      send(replyTo, WsWriteAck(wself, true, true));
      return sym("stopped");
    }
    return wsWriterLoop(fd, isClient, writeTmo, closeSent, fdClosed, owner);
  }

  /**
   * Read one complete WebSocket message (handling fragmentation, credit-bounded auto-Pong on Ping, and
   * Close reply) under one shared monotonic deadline-ns (-1 = infinite, -2 = non-blocking poll, >= 0 = ns)
   * so Ping floods or Slowloris frames cannot stretch a receive past its timeout while preserving partial
   * cursor, fragment state, and in-flight Pong state across timeouts.
   */
  // local
  /** @caps (!io !actors) */
  function wsReadMessageLoop(fd: bigint, buf: string, off: bigint, isClient: boolean, maxFrameBytes: bigint, deadlineNs: bigint, writer: Pid<WsWriterCmd>, frag: WsFragState, pong: WsPongWin): WsReadStep {
    const fragOp = wsfragstateOp(frag);
    const fragLen = wsfragstateTotalLen(frag);
    const fragParts = wsfragstateParts(frag);
    const fragCount = wsfragstateCount(frag);
    const __xar_m = readOneFrame(fd, buf, off, isClient, maxFrameBytes, deadlineNs);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsFrameTimeout")) {
      const partialBuf = __xar_m.partialBuf;
      const partialOff = __xar_m.partialOff;
      return makeWsreadstep(null, partialBuf, partialOff, frag, pong, null);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsFrameEof")) {
      return makeWsreadstep(null, "", 0n, wsEmptyFrag(), wsEmptyPong(), true);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsFrameProtoErr")) {
      const code = __xar_m.code;
      const detail = __xar_m.detail;
      const buf1 = __xar_m.nextBuf;
      const off1 = __xar_m.nextOff;
      wssPostClose(writer, code, detail, null);
      return makeWsreadstep(
        makeWsmessage(sym("error"), detail, code),
        buf1,
        off1,
        wsEmptyFrag(),
        wsEmptyPong(),
        true
      );
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsFrameOk")) {
      const fin = __xar_m.fin;
      const _rsv = __xar_m.rsv;
      const opcode = __xar_m.opcode;
      const _masked = __xar_m.masked;
      const payload = __xar_m.payload;
      const buf1 = __xar_m.nextBuf;
      const off1 = __xar_m.nextOff;
      if ((opcode === 9n)) {
        const pong1 = wsQueuePong(pong, writer, payload);
        if (al_truthy(wsDeadlineExpiredP(deadlineNs))) {
          return makeWsreadstep(null, buf1, off1, frag, pong1, null);
        } else {
          return wsReadMessageLoop(fd, buf1, off1, isClient, maxFrameBytes, deadlineNs, writer, frag, pong1);
        }
      } else if ((opcode === 10n)) {
        if ((fragOp > 0n)) {
          if (al_truthy(wsDeadlineExpiredP(deadlineNs))) {
            return makeWsreadstep(null, buf1, off1, frag, pong, null);
          } else {
            return wsReadMessageLoop(fd, buf1, off1, isClient, maxFrameBytes, deadlineNs, writer, frag, pong);
          }
        } else {
          return makeWsreadstep(makeWsmessage(sym("pong"), payload, 0n), buf1, off1, wsEmptyFrag(), pong, null);
        }
      } else if ((opcode === 8n)) {
        const plen = al_len(payload);
        if ((plen === 0n)) {
          wssPostClose(writer, 0n, "", null);
          return makeWsreadstep(
            makeWsmessage(sym("close"), "", 1005n),
            buf1,
            off1,
            wsEmptyFrag(),
            wsEmptyPong(),
            true
          );
        } else if ((plen === 1n)) {
          wssPostClose(writer, 1002n, "invalid close payload length", null);
          return makeWsreadstep(
            makeWsmessage(sym("error"), "invalid close payload length", 1002n),
            buf1,
            off1,
            wsEmptyFrag(),
            wsEmptyPong(),
            true
          );
        } else {
          const code = wire.u16BeAt(payload, 0n);
          const reason = ((plen > 2n) ? al_sub(payload, 2n, plen) : "");
          if ((!al_truthy(wire.wsValidCloseCodeP(code)))) {
            wssPostClose(writer, 1002n, "invalid close status code", null);
            return makeWsreadstep(
              makeWsmessage(sym("error"), "invalid close status code", 1002n),
              buf1,
              off1,
              wsEmptyFrag(),
              wsEmptyPong(),
              true
            );
          } else if ((!al_truthy(wire.wsValidUtf8P(reason)))) {
            wssPostClose(writer, 1007n, "invalid UTF-8 in close reason", null);
            return makeWsreadstep(
              makeWsmessage(sym("error"), "invalid UTF-8 in close reason", 1007n),
              buf1,
              off1,
              wsEmptyFrag(),
              wsEmptyPong(),
              true
            );
          } else {
            wssPostClose(writer, code, reason, null);
            return makeWsreadstep(
              makeWsmessage(sym("close"), reason, code),
              buf1,
              off1,
              wsEmptyFrag(),
              wsEmptyPong(),
              true
            );
          }
        }
      } else if ((opcode === 0n)) {
        if ((fragOp === 0n)) {
          wssPostClose(writer, 1002n, "unexpected continuation frame", null);
          return makeWsreadstep(
            makeWsmessage(sym("error"), "unexpected continuation frame", 1002n),
            buf1,
            off1,
            wsEmptyFrag(),
            wsEmptyPong(),
            true
          );
        } else if ((al_len(payload) > al_wrap((maxFrameBytes - fragLen)))) {
          wssPostClose(writer, 1009n, "fragmented message exceeds max-frame-bytes", null);
          return makeWsreadstep(
            makeWsmessage(sym("error"), "fragmented message exceeds max-frame-bytes", 1009n),
            buf1,
            off1,
            wsEmptyFrag(),
            wsEmptyPong(),
            true
          );
        } else if ((fragCount >= wssMaxFragments())) {
          wssPostClose(writer, 1009n, "fragmented message has too many frames", null);
          return makeWsreadstep(
            makeWsmessage(sym("error"), "fragmented message has too many frames", 1009n),
            buf1,
            off1,
            wsEmptyFrag(),
            wsEmptyPong(),
            true
          );
        } else {
          const parts1 = ((al_len(payload) === 0n) ? fragParts : cons(payload, fragParts));
          const frag1 = makeWsfragstate(fragOp, al_wrap((fragLen + al_len(payload))), parts1, al_wrap((fragCount + 1n)));
          if (al_truthy(fin)) {
            const full = bytesConcat(reverse(parts1));
            if (((fragOp === 1n) && (!al_truthy(wire.wsValidUtf8P(full))))) {
              wssPostClose(writer, 1007n, "invalid UTF-8 in text message", null);
              return makeWsreadstep(
                makeWsmessage(sym("error"), "invalid UTF-8 in text message", 1007n),
                buf1,
                off1,
                wsEmptyFrag(),
                wsEmptyPong(),
                true
              );
            } else {
              const kind = ((fragOp === 1n) ? sym("text") : sym("binary"));
              return makeWsreadstep(makeWsmessage(kind, full, 0n), buf1, off1, wsEmptyFrag(), pong, null);
            }
          } else if (al_truthy(wsDeadlineExpiredP(deadlineNs))) {
            return makeWsreadstep(null, buf1, off1, frag1, pong, null);
          } else {
            return wsReadMessageLoop(fd, buf1, off1, isClient, maxFrameBytes, deadlineNs, writer, frag1, pong);
          }
        }
      } else {
        if ((fragOp > 0n)) {
          wssPostClose(writer, 1002n, "data frame interleaved in fragmented message", null);
          return makeWsreadstep(
            makeWsmessage(sym("error"), "data frame interleaved in fragmented message", 1002n),
            buf1,
            off1,
            wsEmptyFrag(),
            wsEmptyPong(),
            true
          );
        } else if (al_truthy(fin)) {
          if (((opcode === 1n) && (!al_truthy(wire.wsValidUtf8P(payload))))) {
            wssPostClose(writer, 1007n, "invalid UTF-8 in text frame", null);
            return makeWsreadstep(
              makeWsmessage(sym("error"), "invalid UTF-8 in text frame", 1007n),
              buf1,
              off1,
              wsEmptyFrag(),
              wsEmptyPong(),
              true
            );
          } else {
            const kind = ((opcode === 1n) ? sym("text") : sym("binary"));
            return makeWsreadstep(makeWsmessage(kind, payload, 0n), buf1, off1, wsEmptyFrag(), pong, null);
          }
        } else {
          const frag1 = makeWsfragstate(opcode, al_len(payload), ((al_len(payload) === 0n) ? null : [payload]), 1n);
          if (al_truthy(wsDeadlineExpiredP(deadlineNs))) {
            return makeWsreadstep(null, buf1, off1, frag1, pong, null);
          } else {
            return wsReadMessageLoop(fd, buf1, off1, isClient, maxFrameBytes, deadlineNs, writer, frag1, pong);
          }
        }
      }
    }
    return null;
  }

  /**
   * After this side sent Close, keep reading (discarding in-flight data and Pong messages) until the
   * peer's Close, a protocol error, EOF, or the shared deadline; returns the terminating message or nil.
   */
  // local
  /** @caps (!io !actors) */
  function wsDrainCloseLoop(fd: bigint, buf: string, off: bigint, isClient: boolean, maxFrameBytes: bigint, writer: Pid<WsWriterCmd>, frag: WsFragState, pong: WsPongWin, deadlineNs: bigint): WsMessage | null {
    if ((wsHdrMsLeft(deadlineNs) === 0n)) {
      return null;
    } else {
      const step = wsReadMessageLoop(fd, buf, off, isClient, maxFrameBytes, deadlineNs, writer, frag, pong);
      const msg = wsreadstepMsg(step);
      if (((msg === null) || al_truthy(wsreadstepTerminal(step)))) {
        return msg;
      } else if ((al_eq(wsmessageKind(msg), sym("close")) || al_eq(wsmessageKind(msg), sym("error")))) {
        return msg;
      } else {
        return wsDrainCloseLoop(fd, wsreadstepNextBuf(step), wsreadstepNextOff(step), isClient, maxFrameBytes, writer, wsreadstepFrag(step), wsreadstepPong(step), deadlineNs);
      }
    }
  }

  /**
   * Dedicated per-connection reader actor owning the leftover byte cursor, reassembly state, and Pong window.
   * Retires in-flight auto-Pong acknowledgements between reads so Pong bursts never backpressure the reader.
   */
  // local
  /** @caps (!io !actors) */
  function wsReaderLoop(fd: bigint, buf: string, off: bigint, isClient: boolean, maxFrameBytes: bigint, writer: Pid<WsWriterCmd>, frag: WsFragState, pong: WsPongWin, closed: boolean, owner: Pid<WsConnReply> | null): string {
    const rself = self();
    const __xar_msg = recv(); // recv-match
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      if (((!(owner === null)) && al_equal(p, owner))) {
        return sym("owner-down");
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsWriteAck")) {
      return wsReaderLoop(fd, buf, off, isClient, maxFrameBytes, writer, frag, wsPongAcked(pong, writer, closed), closed, owner);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReadMsg")) {
      const replyTo = __xar_msg.replyTo;
      const timeoutMs = __xar_msg.timeoutMs;
      if (al_truthy(closed)) {
        send(replyTo, WsReadAns(rself, null));
        return wsReaderLoop(fd, "", 0n, isClient, maxFrameBytes, writer, wsEmptyFrag(), wsEmptyPong(), true, owner);
      } else {
        const step = wsReadMessageLoop(fd, buf, off, isClient, maxFrameBytes, wsReadDeadline(timeoutMs), writer, frag, pong);
        const msg = wsreadstepMsg(step);
        const buf1 = wsreadstepNextBuf(step);
        const off1 = wsreadstepNextOff(step);
        const frag1 = wsreadstepFrag(step);
        const pong1 = wsreadstepPong(step);
        const isTerm = wsreadstepTerminal(step);
        send(replyTo, WsReadAns(rself, msg));
        return wsReaderLoop(fd, (al_truthy(isTerm) ? "" : buf1), (al_truthy(isTerm) ? 0n : off1), isClient, maxFrameBytes, writer, (al_truthy(isTerm) ? wsEmptyFrag() : frag1), (al_truthy(isTerm) ? wsEmptyPong() : pong1), isTerm, owner);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaderDrainClose")) {
      const replyTo = __xar_msg.replyTo;
      const timeoutMs = __xar_msg.timeoutMs;
      if (al_truthy(closed)) {
        send(replyTo, WsReadAns(rself, null));
        return sym("stopped");
      } else {
        const msg = wsDrainCloseLoop(fd, buf, off, isClient, maxFrameBytes, writer, frag, pong, wssDeadline(timeoutMs));
        send(replyTo, WsReadAns(rself, msg));
        return sym("stopped");
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaderStop")) {
      const replyTo = __xar_msg.replyTo;
      send(replyTo, WsReadAns(rself, null));
      return sym("stopped");
    }
    return wsReaderLoop(fd, buf, off, isClient, maxFrameBytes, writer, frag, pong, closed, owner);
  }

  /** Construct a WsConn spawning its dedicated writer and reader green actors (monitoring owner when set). */
  // local
  /** @caps (!io !fs-ro !actors) */
  function wsMakeConn(fd: bigint, isClient: boolean, opts: WsOpts, leftover: string, path: string, headers: ReadonlyMap<string, string>, owner: Pid<WsConnReply> | null): WsConn {
    const maxFb = wsoptsMaxFrameBytes(opts);
    const rdTmo = wsoptsReadTimeoutMs(opts);
    const wrTmo = wsoptsWriteTimeoutMs(opts);
    const writer = spawn(
      (() => {
        if ((!(owner === null))) {
          monitor(owner);
        }
        return wsWriterLoop(fd, isClient, wrTmo, null, null, owner);
      }),
      null
    );
    const reader = spawn(
      (() => {
        if ((!(owner === null))) {
          monitor(owner);
        }
        return wsReaderLoop(fd, leftover, 0n, isClient, maxFb, writer, wsEmptyFrag(), wsEmptyPong(), null, owner);
      }),
      null
    );
    return makeWsconn(fd, isClient, maxFb, rdTmo, writer, reader, path, headers);
  }

  /** Return default WebSocket options (4 MiB max frame/message size, 30s read, 15s write, 200ms accept poll). */
  export function acrWsDefaultOpts(): WsOpts {
    return makeWsopts(4194304n, 30000n, 15000n, 200n);
  }

  /** Send an HTTP error response on a failed WebSocket Upgrade handshake. */
  // local
  /** @caps !io */
  function sendUpgradeReject(fd: bigint, statusLine: string, body: string, tmo: bigint): boolean {
    const wire_2 = (statusLine + "Content-Type: text/plain\r\n" + "Content-Length: " + al_str(al_len(body)) + "\r\n" + "Connection: close\r\n\r\n" + body);
    return tcpWriteAll(fd, wire_2, tmo);
  }

  /** Validate an HTTP/1.1 Upgrade request line "GET <path> HTTP/1.1", returning (? path). */
  // local
  function parseWsReqLine(line: string): string | null {
    const sp1 = bytesFindByte(line, 0n, 32n);
    if ((sp1 <= 0n)) {
      return null;
    } else {
      const sp2 = bytesFindByte(line, al_wrap((sp1 + 1n)), 32n);
      if (((sp2 <= al_wrap((sp1 + 1n))) || (al_wrap((sp2 + 1n)) >= al_len(line)))) {
        return null;
      } else {
        const method = al_sub(line, 0n, sp1);
        const target = al_sub(line, al_wrap((sp1 + 1n)), sp2);
        const ver = al_sub(line, al_wrap((sp2 + 1n)), al_len(line));
        if ((al_equal(method, "GET") && al_equal(ver, "HTTP/1.1") && al_truthy(wire.wireAtomP(target)))) {
          return target;
        } else {
          return null;
        }
      }
    }
  }

  /** Return t if Host header value is a non-empty, OWS-trimmed, valid RFC 9110 host[:port]. */
  // local
  function wsValidHostP(host: string): boolean {
    const trimmed = wire.trimOws(host);
    return (
      (al_len(trimmed) > 0n)
        ? (al_equal(trimmed, host) ? h1x.validHostValueP(trimmed) : null)
        : null
    );
  }

  /**
   * Bind path and hdrs from a parsed HTTP/1.1 Upgrade request head (hdrs is nil unless the request line and
   * framing are valid), then evaluate body. Shared by the plain-TCP and TLS server upgrades.
   */
  // macro
  export function wsWithReqHead(block: unknown, path: unknown, hdrs: unknown, body: unknown): unknown {
    return [sym("let*"), [[sym("blen"), [sym("len"), block]], [sym("first-crlf"), [sym("string-find"), block, "\r\n", 0n]], [sym("rline"), [sym("if"), [sym("fx>="), sym("first-crlf"), 0n], [sym("sub"), block, 0n, sym("first-crlf")], block]], [sym("hdr-start"), [sym("if"), [sym("fx>="), sym("first-crlf"), 0n], [sym("fx+"), sym("first-crlf"), 2n], sym("blen")]], [path, [sym("if"), [sym("wire/head-framing-ok-p"), block], [sym("parse-ws-req-line"), sym("rline")], null]], [hdrs, [sym("if"), [sym("null"), path], null, [sym("wire/parse-headers-loop"), block, sym("hdr-start"), sym("blen"), [sym("map")]]]]], body];
  }

  /**
   * Bind hdrs from a parsed HTTP/1.1 101 response head (nil unless status line and framing are valid), then
   * evaluate body. Shared by the plain-TCP and TLS clients.
   */
  // macro
  export function wsWithRespHead(block: unknown, hdrs: unknown, body: unknown): unknown {
    return [sym("let*"), [[sym("blen"), [sym("len"), block]], [sym("first-crlf"), [sym("string-find"), block, "\r\n", 0n]], [sym("sline"), [sym("if"), [sym("fx>="), sym("first-crlf"), 0n], [sym("sub"), block, 0n, sym("first-crlf")], block]], [sym("hdr-start"), [sym("if"), [sym("fx>="), sym("first-crlf"), 0n], [sym("fx+"), sym("first-crlf"), 2n], sym("blen")]], [hdrs, [sym("if"), [sym("and"), [sym("wire/head-framing-ok-p"), block], [sym("ws-status-101-p"), sym("sline")]], [sym("wire/parse-headers-loop"), block, sym("hdr-start"), sym("blen"), [sym("map")]], null]]], body];
  }

  /**
   * True when an HTTP/1.1 Upgrade request carries Transfer-Encoding or a non-zero/duplicate Content-Length
   * (RFC 9112 / RFC 6455 request smuggling: body bytes would otherwise be parsed as WebSocket frames).
   */
  // local
  function wsReqBodyFramingP(hdrs: ReadonlyMap<string, string>): boolean {
    return (
      al_bool(hdrs.has("transfer-encoding")) ||
      (
        al_bool(hdrs.has("content-length")) &&
        al_bool((!(al_equal((hdrs.get("content-length") ?? null), "0"))))
      )
    );
  }

  /**
   * Validate the Upgrade request in order: request line, body framing, version, then headers.
   * Run the matching rejection and return nil, or run the success form.
   */
  // macro
  export function wsUpgradeDispatch(path: unknown, hdrs: unknown, badReq: unknown, badVer: unknown, badHdrs: unknown, ok: unknown): unknown {
    return [sym("cond"), [[sym("or"), [sym("null"), path], [sym("null"), hdrs], [sym("ws-req-body-framing-p"), hdrs]], badReq, null], [[sym("not"), [sym("equal"), [sym("get-or"), hdrs, "sec-websocket-version", ""], "13"]], badVer, null], [[sym("not"), [sym("and"), [sym("ws-valid-host-p"), [sym("get-or"), hdrs, "host", ""]], [sym("wire/header-has-token-ci"), [sym("get-or"), hdrs, "upgrade", ""], "websocket"], [sym("wire/header-has-token-ci"), [sym("get-or"), hdrs, "connection", ""], "upgrade"], [sym("wire/ws-valid-client-key-p"), [sym("get-or"), hdrs, "sec-websocket-key", ""]]]], badHdrs, null], [true, ok]];
  }

  /** The 101 Switching Protocols response wire text carrying the computed accept value. */
  // macro
  export function ws101Wire(accept: unknown): unknown {
    return [sym("cat"), "HTTP/1.1 101 Switching Protocols\r\n", "Upgrade: websocket\r\n", "Connection: Upgrade\r\n", "Sec-WebSocket-Accept: ", accept, "\r\n\r\n"];
  }

  /** The client Upgrade request for host:port at req-path with key ws-key (bracketing raw IPv6 literals). */
  // macro
  export function wsClientReqWire(reqPath: unknown, host: unknown, port: unknown, wsKey: unknown): unknown {
    return [sym("let"), [[sym("host-hdr#"), [sym("if"), [sym("and"), [sym("fx>"), [sym("len"), host], 0n], [sym("fx>="), [sym("bytes-find-byte"), host, 0n, 58n], 0n], [sym("not"), [sym("fx="), [sym("byte"), host, 0n], 91n]]], [sym("cat"), "[", host, "]"], host]]], [sym("cat"), "GET ", reqPath, " HTTP/1.1\r\n", "Host: ", sym("host-hdr#"), ":", [sym("str"), port], "\r\n", "Upgrade: websocket\r\n", "Connection: Upgrade\r\n", "Sec-WebSocket-Key: ", wsKey, "\r\n", "Sec-WebSocket-Version: 13\r\n\r\n"]];
  }

  /**
   * t when the parsed 101 response hdrs is non-nil, carries no forbidden 1xx body framing headers
   * (RFC 9112 Section 6.1/6.3), upgrades to websocket, offers neither a subprotocol nor an extension
   * (the client offered none), and carries the exact expected Sec-WebSocket-Accept.
   */
  // macro
  export function wsClientRespOkP(hdrs: unknown, expectedAccept: unknown): unknown {
    return [sym("and"), [sym("not"), [sym("null"), hdrs]], [sym("not"), [sym("has"), hdrs, "transfer-encoding"]], [sym("not"), [sym("has"), hdrs, "content-length"]], [sym("wire/header-has-token-ci"), [sym("get-or"), hdrs, "upgrade", ""], "websocket"], [sym("wire/header-has-token-ci"), [sym("get-or"), hdrs, "connection", ""], "upgrade"], [sym("not"), [sym("has"), hdrs, "sec-websocket-protocol"]], [sym("not"), [sym("has"), hdrs, "sec-websocket-extensions"]], [sym("wire/bytes-ct-eq"), [sym("get-or"), hdrs, "sec-websocket-accept", ""], expectedAccept]];
  }

  /** Internal HTTP/1.1 Upgrade handshake allowing server connections to bind reader/writer lifetime to owner. */
  // local
  /** @caps (!io !fs-ro !actors) */
  function wsUpgradeImpl(fd: bigint, opts: WsOpts, owner: Pid<WsConnReply> | null): WsConn | null {
    const rdTmo = wsoptsReadTimeoutMs(opts);
    const wrTmo = wsoptsWriteTimeoutMs(opts);
    const __xar_m = readHttpHdrBlock(fd, "", 16384n, rdTmo, 0n);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "WsHdrErr")) {
      return null;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "WsHdrOk")) {
      const block = __xar_m.block;
      const rest = __xar_m.rest;
      return wsWithReqHead(block, path, hdrs, wsUpgradeDispatch(path, hdrs, sendUpgradeReject(fd, "HTTP/1.1 400 Bad Request\r\n", "Bad WebSocket Upgrade Request", wrTmo), sendUpgradeReject(fd, "HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n", "Unsupported WebSocket Version", wrTmo), sendUpgradeReject(fd, "HTTP/1.1 400 Bad Request\r\n", "Missing or Invalid WebSocket Headers", wrTmo), (() => {
        const accept = acrWsAcceptKey((hdrs.get("sec-websocket-key") ?? null));
        const resp = ws101Wire(accept);
        if ((!(al_truthy(tcpWriteAll(fd, resp, wrTmo))))) {
          return null;
        } else {
          return wsMakeConn(fd, null, opts, rest, path, hdrs, owner);
        }
      })()));
    }
    return null;
  }

  /**
   * Upgrade an already-accepted TCP socket fd via RFC 6455 HTTP/1.1 Upgrade handshake.
   * Returns WsConn on success, or sends 400/426 and returns nil on invalid handshake.
   */
  /** @caps (!io !fs-ro !actors) */
  export function acrWsUpgrade(fd: bigint, opts: WsOpts): WsConn | null {
    return wsUpgradeImpl(fd, opts, null);
  }

  /** Validate HTTP/1.1 101 Switching Protocols response status line, rejecting CTL/DEL bytes in the reason phrase. */
  // local
  function wsStatus101P(line: string): boolean {
    const sp1 = bytesFindByte(line, 0n, 32n);
    if ((sp1 <= 0n)) {
      return null;
    } else {
      const ver = al_sub(line, 0n, sp1);
      const sp2 = bytesFindByte(line, al_wrap((sp1 + 1n)), 32n);
      const code = (
        (sp2 >= 0n)
          ? al_sub(line, al_wrap((sp1 + 1n)), sp2)
          : al_sub(line, al_wrap((sp1 + 1n)), al_len(line))
      );
      return (
        al_equal(ver, "HTTP/1.1")
          ? (
            al_equal(code, "101")
              ? ((sp2 < 0n) ? true : h1x.allFieldBytesLoop(line, al_wrap((sp2 + 1n)), al_len(line)))
              : null
          )
          : null
      );
    }
  }

  /**
   * Connect as a WebSocket client to host:port at path with custom WsOpts.
   * Generates a cryptographic 16-byte Sec-WebSocket-Key and verifies 101 + Sec-WebSocket-Accept exact match.
   */
  /** @caps (!io !fs-ro !actors) */
  export function acrWsConnectOpts(host: string, port: bigint, path: string, opts: WsOpts): WsConn | null {
    const reqPath = ((al_len(path) > 0n) ? path : "/");
    const rdTmo = wsoptsReadTimeoutMs(opts);
    const wrTmo = wsoptsWriteTimeoutMs(opts);
    if ((!(al_truthy(wire.wireAtomP(host)) && al_truthy(wire.wireAtomP(reqPath))))) {
      return null;
    } else {
      const fd = net.acrTcpConnectOpt(host, port, rdTmo);
      if ((fd === null)) {
        return null;
      } else {
        const nonce16 = acrWsRandBytes(16n);
        const wsKey = acrWsBase64Encode(nonce16);
        const expectedAccept = acrWsAcceptKey(wsKey);
        const req = wsClientReqWire(reqPath, host, port, wsKey);
        if ((!(al_truthy(tcpWriteAll(fd, req, wrTmo))))) {
          net.acrTcpClose(fd);
          return null;
        } else {
          const __xar_m = readHttpHdrBlock(fd, "", 16384n, rdTmo, 0n);
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "WsHdrErr")) {
            net.acrTcpClose(fd);
            return null;
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "WsHdrOk")) {
            const block = __xar_m.block;
            const rest = __xar_m.rest;
            return wsWithRespHead(block, hdrs, (
              al_truthy(wsClientRespOkP(hdrs, expectedAccept))
                ? wsMakeConn(fd, true, opts, rest, reqPath, hdrs, null)
                : (() => {
                  net.acrTcpClose(fd);
                  return null;
                })()
            ));
          }
          return null;
        }
      }
    }
  }

  /** Connect as a WebSocket client to host:port at path using default WsOpts. */
  /** @caps (!io !fs-ro !actors) */
  export function acrWsConnect(host: string, port: bigint, path: string): WsConn | null {
    return acrWsConnectOpts(host, port, path, acrWsDefaultOpts());
  }

  /** Send a complete RFC 6455 text frame (opcode 0x1, FIN=1), rejecting invalid UTF-8 and returning t on success. */
  /** @caps !actors */
  export function acrWsSendText(conn: WsConn, text: string): boolean {
    if ((!al_truthy(wire.wsValidUtf8P(text)))) {
      return null;
    } else {
      return writerSendFrame(wsconnWriter(conn), 1n, true, text);
    }
  }

  /** Send a complete RFC 6455 binary frame (opcode 0x2, FIN=1), returning t on success. */
  /** @caps !actors */
  export function acrWsSendBinary(conn: WsConn, data: string): boolean {
    return writerSendFrame(wsconnWriter(conn), 2n, true, data);
  }

  /** Send an individual data or continuation frame (opcode 0x0/0x1/0x2, explicit fin flag). */
  /** @caps !actors */
  export function acrWsSendFragment(conn: WsConn, opcode: bigint, fin: boolean, payload: string): boolean {
    if ((!((opcode === 0n) || (opcode === 1n) || (opcode === 2n)))) {
      return null;
    } else if (((opcode === 1n) && al_truthy(fin) && (!al_truthy(wire.wsValidUtf8P(payload))))) {
      return null;
    } else {
      return writerSendFrame(wsconnWriter(conn), opcode, fin, payload);
    }
  }

  /** Send an RFC 6455 Ping control frame (opcode 0x9, payload <= 125 bytes), returning t on success. */
  /** @caps !actors */
  export function acrWsPing(conn: WsConn, payload: string): boolean {
    if ((al_len(payload) > 125n)) {
      return null;
    } else {
      return writerSendFrame(wsconnWriter(conn), 9n, true, payload);
    }
  }

  /** Discard reader answers left over from an earlier call; receives are synchronous, so none are current. */
  // local
  /** @caps !actors */
  function wsFlushReadAnswers(): boolean {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return true;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsReadAns")) {
        return wsFlushReadAnswers();
      }
      return null;
    }
  }

  /**
   * Retire a reader that missed its answer deadline: kill it, wait for its 'down so it can send nothing
   * more, then drop any answer it sent meanwhile, so a late answer can never satisfy a later receive.
   */
  // local
  /** @caps !actors */
  function wsAbandonReader(reader: Pid<WsReaderCmd>): boolean {
    monitor(reader);
    sup.exitActor(reader, sym("kill"));
    {
      const __xar_msg = recvTimeout(1000n); // recv-match
      if (__xar_msg === null) {
        null;
      } else {
        const __xar_m = __xar_msg[1];
        if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
          ((p) => al_equal(p, reader))(head(tail(__xar_m))))) {
          const p = head(tail(__xar_m));
          true;
        }
      }
    }
    return wsFlushReadAnswers();
  }

  /** Wait indefinitely for reader's answer, checking liveness on doubling slices so a closed/dead reader never hangs. */
  // local
  /** @caps !actors */
  function wsAwaitReadInf(reader: Pid<WsReaderCmd>, sliceMs: bigint): WsMessage | null {
    const got = (() => {
      const __xar_msg = recvTimeout(sliceMs); // recv-match
      if (__xar_msg === null) {
        return cons(null, null);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsReadAns")) {
          const from = __xar_m.from;
          const msg = __xar_m.msg;
          if (al_equal(from, reader)) {
            return cons(true, msg);
          }
        }
        return null;
      }
    })();
    if (al_truthy(head(got))) {
      return tail(got);
    } else if (al_truthy(__acr_rt_pid_alive(reader))) {
      return wsAwaitReadInf(reader, ((sliceMs < 500n) ? al_wrap((sliceMs * 2n)) : 1000n));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsReadAns")) {
          const from = __xar_m.from;
          const msg = __xar_m.msg;
          if (al_equal(from, reader)) {
            return msg;
          }
        }
        return null;
      }
    }
  }

  /** Wait up to rem-ms for reader's answer, returning nil promptly if reader exits and abandoning it on deadline miss. */
  // local
  /** @caps !actors */
  function wsAwaitReadBounded(reader: Pid<WsReaderCmd>, sliceMs: bigint, remMs: bigint): WsMessage | null {
    if ((remMs <= 0n)) {
      wsAbandonReader(reader);
      return null;
    } else {
      const w = ((remMs < sliceMs) ? remMs : sliceMs);
      const got = (() => {
        const __xar_msg = recvTimeout(w); // recv-match
        if (__xar_msg === null) {
          return cons(null, null);
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsReadAns")) {
            const from = __xar_m.from;
            const msg = __xar_m.msg;
            if (al_equal(from, reader)) {
              return cons(true, msg);
            }
          }
          return null;
        }
      })();
      if (al_truthy(head(got))) {
        return tail(got);
      } else if ((al_wrap((remMs - w)) <= 0n)) {
        wsAbandonReader(reader);
        return null;
      } else if (al_truthy(__acr_rt_pid_alive(reader))) {
        return wsAwaitReadBounded(reader, ((sliceMs < 500n) ? al_wrap((sliceMs * 2n)) : 1000n), al_wrap((remMs - w)));
      } else {
        const __xar_msg = recvTimeout(0n); // recv-match
        if (__xar_msg === null) {
          return null;
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsReadAns")) {
            const from = __xar_m.from;
            const msg = __xar_m.msg;
            if (al_equal(from, reader)) {
              return msg;
            }
          }
          return null;
        }
      }
    }
  }

  /**
   * Receive the next WebSocket message with explicit timeout-ms (handling fragmentation and Ping->Pong).
   * Values < 0 or > 1e12 ms wait until a message arrives or the reader exits, 0 polls non-blockingly, and
   * other values return nil on timeout (killing an unresponsive reader after timeout-ms + 5 s).
   */
  /** @caps !actors */
  export function acrWsRecvTimeout(conn: WsConn, timeoutMs: bigint): WsMessage | null {
    const me = self();
    const reader = wsconnReader(conn);
    wsFlushReadAnswers();
    if ((!al_truthy(__acr_rt_pid_alive(reader)))) {
      return null;
    } else {
      send(reader, WsReadMsg(me, timeoutMs));
      if (((timeoutMs < 0n) || (timeoutMs > 1000000000000n))) {
        return wsAwaitReadInf(reader, 50n);
      } else {
        return wsAwaitReadBounded(reader, 50n, al_wrap((timeoutMs + 5000n)));
      }
    }
  }

  /** Receive the next WebSocket message using the connection's configured read timeout. */
  /** @caps !actors */
  export function acrWsRecv(conn: WsConn): WsMessage | null {
    return acrWsRecvTimeout(conn, wsconnTimeoutMs(conn));
  }

  /**
   * Abandon a wedged Close handshake: kill the reader (and with it any TLS pump) and queue WsWriterStop,
   * which the writer runs as soon as its bounded in-progress write returns, closing the socket exactly once.
   */
  // local
  /** @caps !actors */
  function wsForceTeardown(conn: WsConn): boolean {
    const me = self();
    const writer = wsconnWriter(conn);
    const reader = wsconnReader(conn);
    sup.exitActor(reader, sym("kill"));
    send(writer, WsWriterStop(me));
    {
      const __xar_msg = recvTimeout(1000n); // recv-match
      if (__xar_msg === null) {
        null;
      } else {
        const __xar_m = __xar_msg[1];
        if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
          ((p) => al_equal(p, reader))(head(tail(__xar_m))))) {
          const p = head(tail(__xar_m));
          true;
        }
      }
    }
    return wsFlushReadAnswers();
  }

  /**
   * Perform a clean, idempotent RFC 6455 Close handshake (validating UTF-8 reason and wire close code),
   * stop helper actors, drain monitor notices, and close fd. Returns nil for an invalid code/reason or
   * when the writer could not finish within 5 s (the connection is then torn down forcibly).
   */
  /** @caps !actors */
  export function acrWsClose(conn: WsConn, code: bigint, reason: string): boolean {
    if (((!al_truthy(wire.wsValidUtf8P(reason))) ||
      ((code <= 0n) && (al_len(reason) > 0n)) ||
      ((code > 0n) && (!al_truthy(wire.wsValidCloseCodeP(code)))))) {
      return null;
    } else {
      const me = self();
      const writer = wsconnWriter(conn);
      const reader = wsconnReader(conn);
      wsFlushReadAnswers();
      wsFlushWriteAcks();
      monitor(writer);
      monitor(reader);
      send(writer, WsWriteClose(me, code, reason, null));
      const wState = (() => {
        const __xar_msg = recvTimeout(5000n); // recv-match
        if (__xar_msg === null) {
          return sym("timeout");
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsWriteAck")) {
            const from = __xar_m.from;
            const already = __xar_m.alreadyClosed;
            if (al_equal(from, writer)) {
              if (al_truthy(already)) {
                return sym("already");
              } else {
                return sym("sent");
              }
            }
          }
          if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
            const p = head(tail(__xar_m));
            if (al_equal(p, writer)) {
              return sym("dead");
            }
          }
          return null;
        }
      })();
      if (al_eq(wState, sym("dead"))) {
        {
          const __xar_msg = recvTimeout(50n); // recv-match
          if (__xar_msg === null) {
            true;
          } else {
            const __xar_m = __xar_msg[1];
            if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
              ((p) => al_equal(p, reader))(head(tail(__xar_m))))) {
              const p = head(tail(__xar_m));
              true;
            }
          }
        }
        return true;
      } else if (al_eq(wState, sym("timeout"))) {
        wsForceTeardown(conn);
        return null;
      } else {
        if (al_eq(wState, sym("sent"))) {
          send(reader, WsReaderDrainClose(me, 500n));
        } else {
          send(reader, WsReaderStop(me));
        }
        {
          const answered = (() => {
            const __xar_msg = recvTimeout(1500n); // recv-match
            if (__xar_msg === null) {
              return null;
            } else {
              const __xar_m = __xar_msg[1];
              if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsReadAns")) {
                const from = __xar_m.from;
                if (al_equal(from, reader)) {
                  return true;
                }
              }
              if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
                const p = head(tail(__xar_m));
                if (al_equal(p, reader)) {
                  return true;
                }
              }
              return null;
            }
          })();
          if (al_truthy(answered)) {
            null;
          } else {
            sup.exitActor(reader, sym("kill"));
          }
        }
        send(writer, WsWriterStop(me));
        {
          const __xar_msg = recvTimeout(2000n); // recv-match
          if (__xar_msg === null) {
            null;
          } else {
            const __xar_m = __xar_msg[1];
            if (((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsWriteAck") &&
              ((from) => al_equal(from, writer))(__xar_m.from))) {
              const from = __xar_m.from;
              true;
            } else if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
              ((p) => al_equal(p, writer))(head(tail(__xar_m))))) {
              const p = head(tail(__xar_m));
              true;
            }
          }
        }
        {
          const __xar_msg = recvTimeout(200n); // recv-match
          if (__xar_msg === null) {
            null;
          } else {
            const __xar_m = __xar_msg[1];
            if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
              ((p) => al_equal(p, writer))(head(tail(__xar_m))))) {
              const p = head(tail(__xar_m));
              true;
            }
          }
        }
        {
          const __xar_msg = recvTimeout(200n); // recv-match
          if (__xar_msg === null) {
            null;
          } else {
            const __xar_m = __xar_msg[1];
            if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
              ((p) => al_equal(p, reader))(head(tail(__xar_m))))) {
              const p = head(tail(__xar_m));
              true;
            }
          }
        }
        wsFlushReadAnswers();
        return true;
      }
    }
  }

  /** Per-connection green actor: performs Upgrade handshake, invokes user handler, and cleans up. */
  // local
  /** @caps (!io !fs-ro !actors !e) */
  function wsConnActor<R>(cfd: bigint, handler: ((a0: WsConn) => R), opts: WsOpts, reaper: Pid<WsReaperMsg>): string {
    const conn = wsUpgradeImpl(cfd, opts, self());
    if ((conn === null)) {
      net.acrTcpClose(cfd);
      send(reaper, WsReaperClosed(self()));
      return sym("bad-upgrade");
    } else {
      send(reaper, WsReaperTrack(self(), wsconnWriter(conn), wsconnReader(conn)));
      handler(conn);
      acrWsClose(conn, 1000n, "");
      send(reaper, WsReaperClosed(self()));
      return sym("ok");
    }
  }

  /** Cleanly close socket fd and terminate helper actors when a WebSocket connection actor crashes. */
  // local
  /** @caps (!io !actors) */
  function wsReaperCleanup(tr: WsConnTrack): boolean {
    const w = wsconntrackWriter(tr);
    const r = wsconntrackReader(tr);
    net.acrTcpClose(wsconntrackCfd(tr));
    if ((!(r === null))) {
      sup.exitActor(r, sym("kill"));
    }
    if ((!(w === null))) {
      sup.exitActor(w, sym("kill"));
    }
    return true;
  }

  /**
   * Close every active connection socket, monitor helper actors, kill all active actors, and return the
   * grouped set of handles still owing a 'down notice.
   */
  // local
  /** @caps (!io !actors) */
  function wsReaperKillAll(active: ReadonlyMap<Pid<WsConnReply>, WsConnTrack>, pids: readonly Pid<WsConnReply>[], pending: WsPendingDowns): WsPendingDowns {
    if ((pids === null)) {
      return pending;
    } else {
      const cpid = head(pids);
      const tr = (active.get(cpid) ?? null);
      const w = wsconntrackWriter(tr);
      const r = wsconntrackReader(tr);
      const p1 = makeWspendingdowns(
        mapPut(wspendingdownsConns(pending), cpid, true),
        wspendingdownsWriters(pending),
        wspendingdownsReaders(pending)
      );
      const p2 = (
        (!(r === null))
          ? (() => {
            monitor(r);
            return makeWspendingdowns(
              wspendingdownsConns(p1),
              wspendingdownsWriters(p1),
              mapPut(wspendingdownsReaders(p1), r, true)
            );
          })()
          : p1
      );
      const p3 = (
        (!(w === null))
          ? (() => {
            monitor(w);
            return makeWspendingdowns(
              wspendingdownsConns(p2),
              mapPut(wspendingdownsWriters(p2), w, true),
              wspendingdownsReaders(p2)
            );
          })()
          : p2
      );
      net.acrTcpClose(wsconntrackCfd(tr));
      sup.exitActor(cpid, sym("kill"));
      if ((!(r === null))) {
        sup.exitActor(r, sym("kill"));
      }
      if ((!(w === null))) {
        sup.exitActor(w, sym("kill"));
      }
      return wsReaperKillAll(active, tail(pids), p3);
    }
  }

  /** Count of killed actors still owing a 'down notice across all three protocol maps. */
  // local
  function wsPendingDownsCount(pending: WsPendingDowns): bigint {
    return al_wrap((al_len(wspendingdownsConns(pending)) + al_wrap((al_len(wspendingdownsWriters(pending)) + al_len(wspendingdownsReaders(pending))))));
  }

  /** Wait for 'down from every killed connection/reader/writer actor (or deadline), cleaning up late arrivals. */
  // local
  /** @caps (!io !actors) */
  function wsReaperAwaitDowns(pending: WsPendingDowns, deadlineNs: bigint): boolean {
    if ((wsPendingDownsCount(pending) === 0n)) {
      return true;
    } else {
      const remMs = al_div((deadlineNs - sysTimeNs()), 1000000n);
      if ((remMs <= 0n)) {
        return null;
      } else {
        const __xar_msg = recvTimeout(remMs); // recv-match
        if (__xar_msg === null) {
          return null;
        } else {
          const __xar_m = __xar_msg[1];
          if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
            const p = head(tail(__xar_m));
            return wsReaperAwaitDowns((
              al_truthy(pidp(p))
                ? (() => {
                  const cm = wspendingdownsConns(pending);
                  const wm = wspendingdownsWriters(pending);
                  const rm = wspendingdownsReaders(pending);
                  return makeWspendingdowns(
                    (cm.has(p) ? mapDel(cm, p) : cm),
                    (wm.has(p) ? mapDel(wm, p) : wm),
                    (rm.has(p) ? mapDel(rm, p) : rm)
                  );
                })()
                : pending
            ), deadlineNs);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsReaperTrack")) {
            const writer = __xar_m.writer;
            const reader = __xar_m.reader;
            monitor(reader);
            monitor(writer);
            sup.exitActor(reader, sym("kill"));
            sup.exitActor(writer, sym("kill"));
            return wsReaperAwaitDowns(makeWspendingdowns(
              wspendingdownsConns(pending),
              mapPut(wspendingdownsWriters(pending), writer, true),
              mapPut(wspendingdownsReaders(pending), reader, true)
            ), deadlineNs);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsReaperAccept")) {
            const cfd = __xar_m.cfd;
            net.acrTcpClose(cfd);
            return wsReaperAwaitDowns(pending, deadlineNs);
          }
          return null;
        }
      }
    }
  }

  /** Connection spawner & crash-cleanup reaper for supervised WebSocket servers. */
  // local
  /** @caps (!io !fs-ro !actors !e) */
  function wsReaperLoop<R>(handler: ((a0: WsConn) => R), opts: WsOpts, reaperSelf: Pid<WsReaperMsg>, active: ReadonlyMap<Pid<WsConnReply>, WsConnTrack>): string {
    const __xar_msg = recv(); // recv-match
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const cpid = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if ((al_truthy(pidp(cpid)) && active.has(cpid))) {
        if ((!(al_eq(reason, sym("normal"))))) {
          wsReaperCleanup((active.get(cpid) ?? null));
        }
        return wsReaperLoop(handler, opts, reaperSelf, mapDel(active, cpid));
      } else {
        return wsReaperLoop(handler, opts, reaperSelf, active);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaperAccept")) {
      const cfd = __xar_msg.cfd;
      const cpid = spawn(
        (() => {
          return wsConnActor(cfd, handler, opts, reaperSelf);
        }),
        null
      );
      monitor(cpid);
      return wsReaperLoop(handler, opts, reaperSelf, mapPut(active, cpid, makeWsconntrack(cfd, null, null)));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaperTrack")) {
      const cpid = __xar_msg.cpid;
      const writer = __xar_msg.writer;
      const reader = __xar_msg.reader;
      if (active.has(cpid)) {
        const tr = (active.get(cpid) ?? null);
        return wsReaperLoop(handler, opts, reaperSelf, mapPut(active, cpid, makeWsconntrack(wsconntrackCfd(tr), writer, reader)));
      } else {
        return wsReaperLoop(handler, opts, reaperSelf, active);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaperClosed")) {
      const cpid = __xar_msg.cpid;
      return wsReaperLoop(handler, opts, reaperSelf, (active.has(cpid) ? mapDel(active, cpid) : active));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaperStop")) {
      const replyTo = __xar_msg.replyTo;
      {
        const pending = wsReaperKillAll(active, mapKeys(active), makeWspendingdowns(new Map(), new Map(), new Map()));
        wsReaperAwaitDowns(pending, (sysTimeNs() + 2000000000n));
      }
      send(replyTo, WsReaperStopped(reaperSelf));
      return sym("stopped");
    }
    return wsReaperLoop(handler, opts, reaperSelf, active);
  }

  /** Supervised TCP accept loop forwarding each accepted socket to the WebSocket reaper. */
  // local
  /** @caps (!io !actors) */
  function wsAcceptLoop(lfd: bigint, reaper: Pid<WsReaperMsg>, pollMs: bigint): string {
    const cfd = net.acrTcpAcceptOpt(lfd, pollMs);
    if ((!(cfd === null))) {
      send(reaper, WsReaperAccept(cfd));
    }
    return wsAcceptLoop(lfd, reaper, pollMs);
  }

  /**
   * Open the shared WS/WSS TCP listener and supervise the accept loop feeding its reaper.
   * Return the server handle, or nil if the port cannot be bound.
   */
  // macro
  export function wsServeListener(port: unknown, opts: unknown, child: unknown, reaperExpr: unknown): unknown {
    return [sym("let"), [[sym("lp"), [sym("net/acr-tcp-listen-opt"), port]]], [sym("if"), [sym("null"), sym("lp")], null, [sym("let*"), [[sym("lfd"), [sym("car"), sym("lp")]], [sym("bound-port"), [sym("cdr"), sym("lp")]], [sym("poll-ms"), [sym("wsopts-accept-poll-ms"), opts]], [sym("reaper"), reaperExpr], [sym("specs"), [sym("list"), [sym("sup/acr-child-spec"), child, [sym("lambda"), null, [sym("ws-accept-loop"), sym("lfd"), sym("reaper"), sym("poll-ms")]]]]], [[sym("sup-pid"), [sym("pid"), sym("sup/supctl")]], [sym("sup/start-supervisor-typed-opts"), [sym("quote"), sym("one-for-one")], sym("specs"), 100n, 60n]], [sym("_ready"), [sym("recv-match"), [[sym("list"), [sym("quote"), sym("sup-ready")], sym("p"), sym("_")], sym(":when"), [sym("equal"), sym("p"), sym("sup-pid")], [sym("quote"), sym("ok")]], [[sym(":after"), 5000n], [sym("quote"), sym("timeout")]]]]], [sym("make-wsserver"), sym("lfd"), sym("bound-port"), sym("sup-pid"), sym("reaper")]]]];
  }

  /** Start a supervised green-actor WebSocket server on port (0 = ephemeral) with custom WsOpts. */
  /** @caps (!io !fs-ro !actors !e) */
  export function acrWsServeOpts<R>(port: bigint, handler: ((a0: WsConn) => R), opts: WsOpts): WsServer | null {
    return wsServeListener(port, opts, sym("ws-listener"), spawn(
      (() => {
        return wsReaperLoop(handler, opts, self(), new Map());
      }),
      null
    ));
  }

  /** Start a supervised green-actor WebSocket server on port (0 = ephemeral) with default WsOpts. */
  /** @caps (!io !fs-ro !actors !e) */
  export function acrWsServe<R>(port: bigint, handler: ((a0: WsConn) => R)): WsServer | null {
    return acrWsServeOpts(port, handler, acrWsDefaultOpts());
  }

  /** Return the bound TCP port number of a running WebSocket server. */
  export function acrWsPort(srv: WsServer): bigint {
    return wsserverPort(srv);
  }

  /** Cleanly stop a running WebSocket server: stop supervisor, close listener socket, stop reaper. */
  /** @caps (!io !actors) */
  export function acrWsStop(srv: WsServer): boolean {
    const supPid = wsserverSup(srv);
    const lfd = wsserverLfd(srv);
    const reaper = wsserverReaper(srv);
    const me = self();
    send(supPid, cons(sym("stop"), cons(me, null)));
    net.acrTcpClose(lfd);
    {
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        sym("timeout");
      } else {
        const __xar_m = __xar_msg[1];
        if (((isPair(__xar_m) && (head(__xar_m) === sym("sup-stopped")) && (isPair(tail(__xar_m)) && true && (tail(tail(__xar_m)) === null))) &&
          ((p) => al_equal(p, supPid))(head(tail(__xar_m))))) {
          const p = head(tail(__xar_m));
          sym("ok");
        }
      }
    }
    send(reaper, WsReaperStop(me));
    {
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        sym("timeout");
      } else {
        const __xar_m = __xar_msg[1];
        if (((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsReaperStopped") &&
          ((p) => al_equal(p, reaper))(__xar_m.from))) {
          const p = __xar_m.from;
          sym("ok");
        }
      }
    }
    return true;
  }

  /** Result of reading an HTTP Upgrade header block from a TLS stream; both carry the latest TLS state. */
  export type WssTlsHdr = { _tag: "WssTlsHdrOk"; tconn: tls.Tlsconnection; block: string; rest: string } | { _tag: "WssTlsHdrErr"; tconn: tls.Tlsconnection; tag: string; detail: string };
  export function WssTlsHdrOk(tconn: tls.Tlsconnection, block: string, rest: string): WssTlsHdr { return { _tag: "WssTlsHdrOk", tconn, block, rest }; }
  export function WssTlsHdrErr(tconn: tls.Tlsconnection, tag: string, detail: string): WssTlsHdr { return { _tag: "WssTlsHdrErr", tconn, tag, detail }; }

  /**
   * Result of parsing one WebSocket frame from buffered plaintext: bytes still needed past the offset,
   * a complete frame and the bytes it used, or a protocol error with its close code.
   */
  export type WssParse = { tag: "WssParseNeed"; need: bigint } | { tag: "WssParseFrame"; fin: boolean; opcode: bigint; payload: string; used: bigint } | { tag: "WssParseErr"; code: bigint; detail: string };
  export function WssParseNeed(need: bigint): WssParse { return { tag: "WssParseNeed", need }; }
  export function WssParseFrame(fin: boolean, opcode: bigint, payload: string, used: bigint): WssParse { return { tag: "WssParseFrame", fin, opcode, payload, used }; }
  export function WssParseErr(code: bigint, detail: string): WssParse { return { tag: "WssParseErr", code, detail }; }

  /** Messages accepted by a WSS TLS pump actor: credits returned by the reader as it consumes chunks. */
  export type WssPumpCmd = { tag: "WssPumpCredit"; n: bigint };
  export function WssPumpCredit(n: bigint): WssPumpCmd { return { tag: "WssPumpCredit", n }; }

  /**
   * WSS reader buffering state: plaintext buf from off, unjoined chunks (newest first) with their byte
   * count, bytes needed for progress, fragmented-message reassembly, pump EOF / terminal flags, and the
   * auto-Pong window: whether a Pong awaits the writer's acknowledgement, and the latest unanswered Ping.
   */
  export interface WssRd {
    readonly buf: string;
    readonly off: bigint;
    readonly pend: readonly string[];
    readonly pendLen: bigint;
    readonly need: bigint;
    readonly fragOp: bigint;
    readonly fragLen: bigint;
    readonly fragParts: readonly string[];
    readonly fragCount: bigint;
    readonly eof: boolean;
    readonly closed: boolean;
    readonly pongOut: boolean;
    readonly pongPend: string | null;
  }

  /** One reader step: the updated buffering state and the message to deliver (nil on timeout or EOF). */
  export interface WssRdOut {
    readonly st: WssRd;
    readonly msg: WsMessage | null;
  }

  /** Extract the underlying TCP socket descriptor from a TLSConnection. */
  // local
  function wssTlsFd(conn: tls.Tlsconnection): bigint {
    const __xar_m = conn;
    if (false) {
      return f;
    }
    return null;
  }

  /** Write complete plaintext data through TLS, returning the updated connection or nil (socket closed). */
  // local
  /** @caps !io */
  function wssTlsWriteAll(conn: tls.Tlsconnection, data: string): tls.Tlsconnection | null {
    return tls.acrTlsWrite(conn, data);
  }

  /** Milliseconds left before an absolute deadline (at least 1 while time remains, 0 once expired). */
  // local
  /** @caps !io */
  function wssMsLeft(deadlineNs: bigint): bigint {
    const left = al_wrap((deadlineNs - sysTimeNs()));
    if ((left <= 0n)) {
      return 0n;
    } else {
      return al_wrap((al_wrap(al_div(left, 1000000n)) + 1n));
    }
  }

  /** Absolute deadline for a relative timeout, or -1 for an infinite (negative or overflow-clamped) timeout. */
  // local
  /** @caps !io */
  function wssDeadline(timeoutMs: bigint): bigint {
    if ((timeoutMs < 0n)) {
      return -1n;
    } else {
      const now = sysTimeNs();
      const maxMs = al_wrap(al_div(al_wrap((1152921504606846975n - now)), 1000000n));
      if ((timeoutMs > maxMs)) {
        return -1n;
      } else {
        return al_wrap((now + al_wrap((timeoutMs * 1000000n))));
      }
    }
  }

  /** Split a completed WSS TLS Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes. */
  // local
  function wssTlsHdrSplit(conn: tls.Tlsconnection, full: string, idx: bigint, maxBytes: bigint): WssTlsHdr {
    if ((idx > maxBytes)) {
      return WssTlsHdrErr(conn, sym("too-large"), "header too large");
    } else {
      const after = al_wrap((idx + 4n));
      const flen = al_len(full);
      return WssTlsHdrOk(conn, al_sub(full, 0n, idx), ((after === flen) ? "" : al_sub(full, after, flen)));
    }
  }

  /**
   * O(N) TLS header gather loop: accumulates decrypted records in parts and probes only (tail + data)
   * for "\r\n\r\n" under one deadline-ns (prevents quadratic copying on 1-byte TLS record trickles).
   */
  // local
  /** @caps !io */
  function wssTlsHdrGather(conn: tls.Tlsconnection, parts: readonly string[], total: bigint, tail_2: string, maxBytes: bigint, deadlineNs: bigint, emptyBudget: bigint): WssTlsHdr {
    if ((total >= al_wrap((maxBytes + 4n)))) {
      return WssTlsHdrErr(conn, sym("too-large"), "header too large");
    } else {
      const ms = wsHdrMsLeft(deadlineNs);
      if ((ms === 0n)) {
        return WssTlsHdrErr(conn, sym("timeout"), "header read timeout");
      } else {
        const rd = tls.acrTlsRead(conn, ms);
        if ((rd === null)) {
          return WssTlsHdrErr(conn, sym("eof"), "tls read failed");
        } else if ((!stringp(tail(rd)))) {
          return WssTlsHdrErr(head(rd), sym("eof"), "unexpected eof in headers");
        } else if ((al_len(tail(rd)) === 0n)) {
          if ((emptyBudget <= 0n)) {
            return WssTlsHdrErr(head(rd), sym("eof"), "empty record flood");
          } else {
            return wssTlsHdrGather(head(rd), parts, total, tail_2, maxBytes, deadlineNs, al_wrap((emptyBudget - 1n)));
          }
        } else {
          const data = tail(rd);
          const probe = ((al_len(tail_2) === 0n) ? data : (tail_2 + data));
          const k = stringFind(probe, "\r\n\r\n", 0n);
          const nextParts = cons(data, parts);
          const nextTotal = al_wrap((total + al_len(data)));
          if ((k >= 0n)) {
            return wssTlsHdrSplit(head(rd), wsJoinChunks(nextParts), al_wrap((al_wrap((total - al_len(tail_2))) + k)), maxBytes);
          } else {
            return wssTlsHdrGather(head(rd), nextParts, nextTotal, wsTail(probe, 3n), maxBytes, deadlineNs, 32n);
          }
        }
      }
    }
  }

  /**
   * Read HTTP headers from TLS until "\r\n\r\n" (bounded by max-bytes and one absolute deadline) in O(N) time.
   * A nil TLS read is terminal, so every error returns the latest state for the caller to close.
   */
  // local
  /** @caps !io */
  function wssTlsReadHttpHdr(conn: tls.Tlsconnection, buf: string, maxBytes: bigint, deadlineNs: bigint, scanFrom: bigint, emptyBudget: bigint): WssTlsHdr {
    const blen = al_len(buf);
    const idx = ((blen === 0n) ? -1n : stringFind(buf, "\r\n\r\n", scanFrom));
    if ((idx >= 0n)) {
      return wssTlsHdrSplit(conn, buf, idx, maxBytes);
    } else if ((blen >= al_wrap((maxBytes + 4n)))) {
      return WssTlsHdrErr(conn, sym("too-large"), "header too large");
    } else {
      return wssTlsHdrGather(conn, ((blen === 0n) ? null : [buf]), blen, wsTail(buf, 3n), maxBytes, deadlineNs, emptyBudget);
    }
  }

  /**
   * Finish parsing once header and payload length are known: wait for the whole frame, then unmask it.
   * Guard against 61-bit fixnum wraparound when plen approaches 2^60 - 1.
   */
  // local
  function wssParseBody(buf: string, off: bigint, n: bigint, fin: boolean, opcode: bigint, masked: boolean, hlen: bigint, plen: bigint): WssParse {
    const hdr = al_wrap((hlen + (al_truthy(masked) ? 4n : 0n)));
    const fxMax = 1152921504606846975n;
    if (((n < hdr) || (plen > al_wrap((n - hdr))))) {
      return WssParseNeed(((plen > al_wrap((fxMax - hdr))) ? fxMax : al_wrap((hdr + plen))));
    } else {
      const pstart = al_wrap((off + hdr));
      return WssParseFrame(
        fin,
        opcode,
        (
          al_truthy(masked)
            ? wire.wsUnmask(buf, pstart, plen, al_wrap((off + hlen)))
            : al_sub(buf, pstart, al_wrap((pstart + plen)))
        ),
        al_wrap((hdr + plen))
      );
    }
  }

  /**
   * Parse and validate one RFC 6455 frame at buf[off..]: RSV, opcode, control-frame FIN and length,
   * mask direction, minimal length encoding, and max-frame-bytes, reporting errors as soon as known.
   */
  // local
  function wssParseFrame(buf: string, off: bigint, isClient: boolean, maxFrameBytes: bigint): WssParse {
    const n = al_wrap((al_len(buf) - off));
    if ((n < 2n)) {
      return WssParseNeed(2n);
    } else {
      const b0 = al_at(buf, off);
      const b1 = al_at(buf, al_wrap((off + 1n)));
      const fin = al_bool((!((b0 & 128n) === 0n)));
      const rsv = (b0 & 112n);
      const opcode = (b0 & 15n);
      const masked = al_bool((!((b1 & 128n) === 0n)));
      const len7 = (b1 & 127n);
      const isCtrl = al_bool((opcode >= 8n));
      const hlen = ((len7 === 126n) ? 4n : ((len7 === 127n) ? 10n : 2n));
      if ((!(rsv === 0n))) {
        return WssParseErr(1002n, "non-zero RSV bits");
      } else if ((!al_truthy(wire.wsValidOpcodeP(opcode)))) {
        return WssParseErr(1002n, "unsupported opcode");
      } else if ((al_truthy(isCtrl) && (!al_truthy(fin)))) {
        return WssParseErr(1002n, "fragmented control frame");
      } else if ((al_truthy(isCtrl) && (len7 > 125n))) {
        return WssParseErr(1002n, "control frame payload > 125");
      } else if (((!al_truthy(isClient)) && (!al_truthy(masked)))) {
        return WssParseErr(1002n, "unmasked client frame");
      } else if ((al_truthy(isClient) && al_truthy(masked))) {
        return WssParseErr(1002n, "masked server frame");
      } else if ((len7 <= 125n)) {
        if ((len7 > maxFrameBytes)) {
          return WssParseErr(1009n, "frame exceeds max-frame-bytes");
        } else {
          return wssParseBody(buf, off, n, fin, opcode, masked, 2n, len7);
        }
      } else if ((n < hlen)) {
        return WssParseNeed(hlen);
      } else if ((len7 === 126n)) {
        const plen = wire.u16BeAt(buf, al_wrap((off + 2n)));
        if ((plen < 126n)) {
          return WssParseErr(1002n, "non-minimal 16-bit payload length");
        } else if ((plen > maxFrameBytes)) {
          return WssParseErr(1009n, "frame exceeds max-frame-bytes");
        } else {
          return wssParseBody(buf, off, n, fin, opcode, masked, 4n, plen);
        }
      } else {
        const hi = wire.u32BeAt(buf, al_wrap((off + 2n)));
        const lo = wire.u32BeAt(buf, al_wrap((off + 6n)));
        const maxHi = (maxFrameBytes >> 32n);
        const maxLo = (maxFrameBytes & 4294967295n);
        if ((!((hi & 2147483648n) === 0n))) {
          return WssParseErr(1002n, "64-bit payload length has MSB set");
        } else if (((hi === 0n) && (lo < 65536n))) {
          return WssParseErr(1002n, "non-minimal 64-bit payload length");
        } else if (((hi > maxHi) || ((hi === maxHi) && (lo > maxLo)))) {
          return WssParseErr(1009n, "frame exceeds max-frame-bytes");
        } else {
          return wssParseBody(buf, off, n, fin, opcode, masked, 10n, (al_wrap((hi << 32n)) | lo));
        }
      }
    }
  }

  /** Maximum frames (including empty continuations) in one fragmented message, for ws:// and wss://. */
  // local
  function wssMaxFragments(): bigint {
    return 65536n;
  }

  /** Plaintext chunks the pump may forward before it must wait for reader credit. */
  // local
  function wssPumpWindow(): bigint {
    return 16n;
  }

  /** Fresh reader state holding the plaintext left over from the HTTP upgrade. */
  // local
  function wssRdInit(leftover: string): WssRd {
    return makeWssrd(leftover, 0n, null, 0n, 2n, 0n, 0n, null, 0n, null, null, null, null);
  }

  /**
   * Copy a WssRd, replacing the named fields: (wssrd-copy st buf expr off expr ...). Every other field is
   * read from st through its accessor, in declaration order.
   */
  // macro
  export function wssrdCopy(st: unknown, ...kvs: readonly unknown[]): unknown {
    const defaults = [
      cons(sym("buf"), [sym("wssrd-buf"), st]),
      cons(sym("off"), [sym("wssrd-off"), st]),
      cons(sym("pend"), [sym("wssrd-pend"), st]),
      cons(sym("pend-len"), [sym("wssrd-pend-len"), st]),
      cons(sym("need"), [sym("wssrd-need"), st]),
      cons(sym("frag-op"), [sym("wssrd-frag-op"), st]),
      cons(sym("frag-len"), [sym("wssrd-frag-len"), st]),
      cons(sym("frag-parts"), [sym("wssrd-frag-parts"), st]),
      cons(sym("frag-count"), [sym("wssrd-frag-count"), st]),
      cons(sym("eof"), [sym("wssrd-eof"), st]),
      cons(sym("closed"), [sym("wssrd-closed"), st]),
      cons(sym("pong-out"), [sym("wssrd-pong-out"), st]),
      cons(sym("pong-pend"), [sym("wssrd-pong-pend"), st])
    ];
    const find = ((self, k, xs) => {
      if ((xs === null)) {
        return null;
      } else if (al_eq(head(xs), k)) {
        return xs;
      } else {
        return self(self, k, tail(tail(xs)));
      }
    });
    const fill = ((self, fields) => {
      if ((fields === null)) {
        return null;
      } else {
        const field = head(fields);
        const hit = find(find, head(field), kvs);
        return cons(((hit === null) ? tail(field) : head(tail(hit))), self(self, tail(fields)));
      }
    });
    return [sym("make-wssrd"), ...(fill(fill, defaults))];
  }

  /** Copy a reader state with new buffer position, need, and fragment state. */
  // local
  function wssRdWith(st: WssRd, buf: string, off: bigint, need: bigint, fragOp: bigint, fragLen: bigint, fragParts: readonly string[], fragCount: bigint): WssRd {
    return wssrdCopy(st, buf, buf, off, off, need, need, fragOp, fragOp, fragLen, fragLen, fragParts, fragParts, fragCount, fragCount);
  }

  /** Terminal reader state: every buffer released and further reads answered with nil. */
  // local
  function wssRdClosed(st: WssRd): WssRd {
    return makeWssrd("", 0n, null, 0n, 2n, 0n, 0n, null, 0n, true, true, null, null);
  }

  /** Join pending chunks onto the unread tail of buf in one copy. */
  // local
  function wssRdCompact(st: WssRd): WssRd {
    const buf = wssrdBuf(st);
    const tail_2 = al_sub(buf, wssrdOff(st), al_len(buf));
    return wssrdCopy(st, buf, bytesConcat(cons(tail_2, reverse(wssrdPend(st)))), off, 0n, pend, null, pendLen, 0n);
  }

  /** Queue one plaintext chunk from the pump without copying the buffer. */
  // local
  function wssRdAddChunk(st: WssRd, chunk: string): WssRd {
    return wssrdCopy(st, pend, cons(chunk, wssrdPend(st)), pendLen, al_wrap((wssrdPendLen(st) + al_len(chunk))));
  }

  /** Record that the pump finished (TLS EOF, close_notify, or a terminal TLS error). */
  // local
  function wssRdSetEof(st: WssRd): WssRd {
    return wssrdCopy(st, eof, true);
  }

  /** Copy a reader state with a new auto-Pong window (in-flight flag and pending Ping payload). */
  // local
  function wssRdPong(st: WssRd, out: boolean, pending: string | null): WssRd {
    return wssrdCopy(st, pongOut, out, pongPend, pending);
  }

  /**
   * Queue a frame on the writer without waiting for its acknowledgement, so a backpressured writer cannot
   * stretch a receive past its deadline; the acknowledgement comes back to this reader.
   */
  // local
  /** @caps !actors */
  function wssPostFrame(writer: Pid<WsWriterCmd>, opcode: bigint, payload: string): boolean {
    const me: Pid<WsWriterReply> = self();
    return send(writer, WsWriteFrame(me, opcode, true, payload));
  }

  /**
   * Answer a Ping. At most one Pong is in flight: while the writer has not acknowledged it, only the
   * latest Ping payload is remembered (RFC 6455 5.5.3), so a Ping flood cannot queue unbounded Pong
   * records on the writer or acknowledgements on this reader.
   */
  // local
  /** @caps !actors */
  function wssRdQueuePong(st: WssRd, writer: Pid<WsWriterCmd>, payload: string): WssRd {
    if (al_truthy(wssrdPongOut(st))) {
      return wssRdPong(st, true, payload);
    } else {
      wssPostFrame(writer, 10n, payload);
      return wssRdPong(st, true, null);
    }
  }

  /**
   * A writer acknowledgement retires the in-flight Pong: send the latest pending Ping's Pong, if any,
   * or leave the window empty. Terminal states ignore it (only the Close acknowledgement remains).
   */
  // local
  /** @caps !actors */
  function wssRdPongAcked(st: WssRd, writer: Pid<WsWriterCmd>): WssRd {
    const pending = wssrdPongPend(st);
    if (al_truthy(wssrdClosed(st))) {
      return st;
    } else if ((pending === null)) {
      return wssRdPong(st, null, null);
    } else {
      wssPostFrame(writer, 10n, pending);
      return wssRdPong(st, true, null);
    }
  }

  /** Queue a Close frame (at most once per connection) on the writer, optionally closing the transport. */
  // local
  /** @caps !actors */
  function wssPostClose(writer: Pid<WsWriterCmd>, code: bigint, reason: string, shutdown: boolean): boolean {
    const me: Pid<WsWriterReply> = self();
    return send(writer, WsWriteClose(me, code, reason, shutdown));
  }

  /** Fail the connection with a protocol error: queue the Close and deliver a terminal 'error message. */
  // local
  /** @caps !actors */
  function wssRdFail(writer: Pid<WsWriterCmd>, code: bigint, detail: string): WssRdOut {
    wssPostClose(writer, code, detail, null);
    return makeWssrdout(wssRdClosed(wssRdInit("")), makeWsmessage(sym("error"), detail, code));
  }

  /** Handle a validated peer Close frame: check status code and UTF-8 reason, echo Close, and finish. */
  // local
  /** @caps !actors */
  function wssRdCloseFrame(writer: Pid<WsWriterCmd>, payload: string): WssRdOut {
    const plen = al_len(payload);
    const done = wssRdClosed(wssRdInit(""));
    if ((plen === 0n)) {
      wssPostClose(writer, 0n, "", null);
      return makeWssrdout(done, makeWsmessage(sym("close"), "", 1005n));
    } else if ((plen === 1n)) {
      return wssRdFail(writer, 1002n, "invalid close payload length");
    } else {
      const code = wire.u16BeAt(payload, 0n);
      const reason = ((plen > 2n) ? al_sub(payload, 2n, plen) : "");
      if ((!al_truthy(wire.wsValidCloseCodeP(code)))) {
        return wssRdFail(writer, 1002n, "invalid close status code");
      } else if ((!al_truthy(wire.wsValidUtf8P(reason)))) {
        return wssRdFail(writer, 1007n, "invalid UTF-8 in close reason");
      } else {
        wssPostClose(writer, code, reason, null);
        return makeWssrdout(done, makeWsmessage(sym("close"), reason, code));
      }
    }
  }

  /** True when a non-negative WSS deadline has elapsed. */
  // local
  /** @caps !io */
  function wssDeadlineExpiredP(deadlineNs: bigint): boolean {
    return (al_bool((deadlineNs >= 0n)) && al_bool((wssMsLeft(deadlineNs) === 0n)));
  }

  /**
   * Wait (until the deadline, -1 = forever, 0 ms = non-blocking poll of already-queued pump chunks) for the
   * pump's next chunk or EOF, returning credit for each chunk consumed and retiring the in-flight Pong on each
   * writer acknowledgement; on timeout the state is returned with a nil message.
   */
  // local
  /** @caps (!io !actors) */
  function wssRdWait(st: WssRd, isClient: boolean, maxFrameBytes: bigint, writer: Pid<WsWriterCmd>, pump: Pid<WssPumpCmd> | null, deadlineNs: bigint): WssRdOut {
    const ms = ((deadlineNs < 0n) ? -1n : wssMsLeft(deadlineNs));
    if ((ms < 0n)) {
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaderPumpData")) {
        const chunk = __xar_msg.chunk;
        if ((pump === null)) {
          null;
        } else {
          send(pump, WssPumpCredit(1n));
        }
        return wssRdNext(wssRdAddChunk(st, chunk), isClient, maxFrameBytes, writer, pump, deadlineNs);
      }
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaderPumpEof")) {
        return wssRdNext(wssRdSetEof(st), isClient, maxFrameBytes, writer, pump, deadlineNs);
      }
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsWriteAck")) {
        return wssRdWait(wssRdPongAcked(st, writer), isClient, maxFrameBytes, writer, pump, deadlineNs);
      }
      return null;
    } else {
      const __xar_msg = recvTimeout(ms); // recv-match
      if (__xar_msg === null) {
        return makeWssrdout(st, null);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsReaderPumpData")) {
          const chunk = __xar_m.chunk;
          if ((pump === null)) {
            null;
          } else {
            send(pump, WssPumpCredit(1n));
          }
          return wssRdNext(wssRdAddChunk(st, chunk), isClient, maxFrameBytes, writer, pump, deadlineNs);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsReaderPumpEof")) {
          return wssRdNext(wssRdSetEof(st), isClient, maxFrameBytes, writer, pump, deadlineNs);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsWriteAck")) {
          return wssRdWait(wssRdPongAcked(st, writer), isClient, maxFrameBytes, writer, pump, deadlineNs);
        }
        return null;
      }
    }
  }

  /**
   * Apply one parsed frame: answer Pings through the one-Pong window, deliver Pongs outside fragmentation,
   * finish on Close, and reassemble data/continuation frames with size, fragment-count, and UTF-8 checks.
   */
  // local
  /** @caps (!io !actors) */
  function wssRdFrame(st: WssRd, fin: boolean, opcode: bigint, payload: string, used: bigint, isClient: boolean, maxFrameBytes: bigint, writer: Pid<WsWriterCmd>, pump: Pid<WssPumpCmd> | null, deadlineNs: bigint): WssRdOut {
    const fragOp = wssrdFragOp(st);
    const fragLen = wssrdFragLen(st);
    const parts = wssrdFragParts(st);
    const fcount = wssrdFragCount(st);
    const buf = wssrdBuf(st);
    const off1 = al_wrap((wssrdOff(st) + used));
    const plen = al_len(payload);
    if ((opcode === 9n)) {
      const st1 = wssRdQueuePong(wssRdWith(st, buf, off1, 2n, fragOp, fragLen, parts, fcount), writer, payload);
      if (al_truthy(wssDeadlineExpiredP(deadlineNs))) {
        return makeWssrdout(st1, null);
      } else {
        return wssRdNext(st1, isClient, maxFrameBytes, writer, pump, deadlineNs);
      }
    } else if ((opcode === 10n)) {
      const st1 = wssRdWith(st, buf, off1, 2n, fragOp, fragLen, parts, fcount);
      if ((fragOp > 0n)) {
        if (al_truthy(wssDeadlineExpiredP(deadlineNs))) {
          return makeWssrdout(st1, null);
        } else {
          return wssRdNext(st1, isClient, maxFrameBytes, writer, pump, deadlineNs);
        }
      } else {
        return makeWssrdout(st1, makeWsmessage(sym("pong"), payload, 0n));
      }
    } else if ((opcode === 8n)) {
      return wssRdCloseFrame(writer, payload);
    } else if ((opcode === 0n)) {
      if ((fragOp === 0n)) {
        return wssRdFail(writer, 1002n, "unexpected continuation frame");
      } else if ((plen > al_wrap((maxFrameBytes - fragLen)))) {
        return wssRdFail(writer, 1009n, "fragmented message exceeds max-frame-bytes");
      } else if ((fcount >= wssMaxFragments())) {
        return wssRdFail(writer, 1009n, "fragmented message has too many frames");
      } else if (al_truthy(fin)) {
        const full = bytesConcat(reverse(((plen === 0n) ? parts : cons(payload, parts))));
        if (((fragOp === 1n) && (!al_truthy(wire.wsValidUtf8P(full))))) {
          return wssRdFail(writer, 1007n, "invalid UTF-8 in text message");
        } else {
          return makeWssrdout(
            wssRdWith(st, buf, off1, 2n, 0n, 0n, null, 0n),
            makeWsmessage(((fragOp === 1n) ? sym("text") : sym("binary")), full, 0n)
          );
        }
      } else {
        const st1 = wssRdWith(st, buf, off1, 2n, fragOp, al_wrap((fragLen + plen)), ((plen === 0n) ? parts : cons(payload, parts)), al_wrap((fcount + 1n)));
        if (al_truthy(wssDeadlineExpiredP(deadlineNs))) {
          return makeWssrdout(st1, null);
        } else {
          return wssRdNext(st1, isClient, maxFrameBytes, writer, pump, deadlineNs);
        }
      }
    } else if ((fragOp > 0n)) {
      return wssRdFail(writer, 1002n, "data frame interleaved in fragmented message");
    } else if (al_truthy(fin)) {
      if (((opcode === 1n) && (!al_truthy(wire.wsValidUtf8P(payload))))) {
        return wssRdFail(writer, 1007n, "invalid UTF-8 in text frame");
      } else {
        return makeWssrdout(
          wssRdWith(st, buf, off1, 2n, 0n, 0n, null, 0n),
          makeWsmessage(((opcode === 1n) ? sym("text") : sym("binary")), payload, 0n)
        );
      }
    } else {
      const st1 = wssRdWith(st, buf, off1, 2n, opcode, plen, ((plen === 0n) ? null : [payload]), 1n);
      if (al_truthy(wssDeadlineExpiredP(deadlineNs))) {
        return makeWssrdout(st1, null);
      } else {
        return wssRdNext(st1, isClient, maxFrameBytes, writer, pump, deadlineNs);
      }
    }
  }

  /**
   * Produce the next complete message from buffered plaintext, pulling pump chunks until the deadline.
   * Pending chunks are joined only once enough bytes for the next parse step have arrived.
   */
  // local
  /** @caps (!io !actors) */
  function wssRdNext(st: WssRd, isClient: boolean, maxFrameBytes: bigint, writer: Pid<WsWriterCmd>, pump: Pid<WssPumpCmd> | null, deadlineNs: bigint): WssRdOut {
    const avail = al_wrap((al_wrap((al_len(wssrdBuf(st)) - wssrdOff(st))) + wssrdPendLen(st)));
    if (al_truthy(wssrdClosed(st))) {
      return makeWssrdout(st, null);
    } else if (((!(wssrdPend(st) === null)) && (avail >= wssrdNeed(st)))) {
      return wssRdNext(wssRdCompact(st), isClient, maxFrameBytes, writer, pump, deadlineNs);
    } else {
      const __xar_m = wssParseFrame(wssrdBuf(st), wssrdOff(st), isClient, maxFrameBytes);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WssParseErr")) {
        const code = __xar_m.code;
        const detail = __xar_m.detail;
        return wssRdFail(writer, code, detail);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WssParseFrame")) {
        const fin = __xar_m.fin;
        const opcode = __xar_m.opcode;
        const payload = __xar_m.payload;
        const used = __xar_m.used;
        return wssRdFrame(st, fin, opcode, payload, used, isClient, maxFrameBytes, writer, pump, deadlineNs);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WssParseNeed")) {
        const k = __xar_m.need;
        const st1 = wssRdWith(st, wssrdBuf(st), wssrdOff(st), k, wssrdFragOp(st), wssrdFragLen(st), wssrdFragParts(st), wssrdFragCount(st));
        if (((!(wssrdPend(st) === null)) && (avail >= k))) {
          return wssRdNext(wssRdCompact(st1), isClient, maxFrameBytes, writer, pump, deadlineNs);
        } else if (al_truthy(wssrdEof(st))) {
          return makeWssrdout(wssRdClosed(st), null);
        } else {
          return wssRdWait(st1, isClient, maxFrameBytes, writer, pump, deadlineNs);
        }
      }
      return null;
    }
  }

  /**
   * After the peer's Close was requested, keep reading (discarding in-flight data and Pongs) until the
   * peer's Close, a protocol error, EOF, or the shared deadline.
   */
  // local
  /** @caps (!io !actors) */
  function wssRdDrain(st: WssRd, isClient: boolean, maxFrameBytes: bigint, writer: Pid<WsWriterCmd>, pump: Pid<WssPumpCmd> | null, deadlineNs: bigint): WsMessage | null {
    const out = wssRdNext(st, isClient, maxFrameBytes, writer, pump, deadlineNs);
    const msg = wssrdoutMsg(out);
    const st1 = wssrdoutSt(out);
    if (((msg === null) || al_truthy(wssrdClosed(st1)))) {
      return msg;
    } else if ((al_eq(wsmessageKind(msg), sym("close")) || al_eq(wsmessageKind(msg), sym("error")))) {
      return msg;
    } else {
      return wssRdDrain(st1, isClient, maxFrameBytes, writer, pump, deadlineNs);
    }
  }

  /**
   * Collect returned credits without blocking, then block for credit while the window is full; a dead
   * reader never returns credit, but its link then kills the pump.
   */
  // local
  /** @caps !actors */
  function wssPumpCredits(inflight: bigint): bigint {
    if ((inflight >= wssPumpWindow())) {
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WssPumpCredit")) {
        const n = __xar_msg.n;
        return wssPumpCredits(al_wrap((inflight - n)));
      }
      return null;
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return inflight;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WssPumpCredit")) {
          const n = __xar_m.n;
          return wssPumpCredits(al_wrap((inflight - n)));
        }
        return null;
      }
    }
  }

  /** Forward plaintext to the reader; signal authenticated KeyUpdate requests even without following data. */
  // local
  /** @caps (!io !actors) */
  function wssPumpLoop(conn: tls.Tlsconnection, reader: Pid<WsReaderCmd>, writer: Pid<WsWriterCmd>, inflight: bigint): string {
    const credit = wssPumpCredits(inflight);
    const rd = tls.acrTlsReadDuplex(
      conn,
      -1n,
      (() => {
        send(writer, WsWriteKeyUpdate());
        return true;
      })
    );
    if ((rd === null)) {
      send(reader, WsReaderPumpEof());
      return sym("tls-error");
    } else if ((!stringp(tail(rd)))) {
      send(reader, WsReaderPumpEof());
      return sym("close-notify");
    } else {
      const c1 = head(rd);
      const chunk = tail(rd);
      if ((al_len(chunk) === 0n)) {
        return wssPumpLoop(c1, reader, writer, credit);
      } else {
        send(reader, WsReaderPumpData(chunk));
        return wssPumpLoop(c1, reader, writer, al_wrap((credit + 1n)));
      }
    }
  }

  /** Prioritize already authenticated KeyUpdate requests over a queued application frame. */
  // local
  /** @caps (!io !actors) */
  function wssWriteReady(c: tls.Tlsconnection | null): tls.Tlsconnection | null {
    if ((c === null)) {
      return null;
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return c;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "WsWriteKeyUpdate")) {
          return wssWriteReady(tls.acrTlsKeyUpdate(c, null));
        }
        return null;
      }
    }
  }

  /**
   * Dedicated WSS writer actor serializing outgoing frames through TLS (never reuses AEAD nonces). It
   * also answers a KeyUpdate the peer requested and sends close_notify with its latest state.
   */
  // local
  /** @caps (!io !fs-ro !actors) */
  function wssWriterLoop(conn: tls.Tlsconnection | null, isClient: boolean, closeSent: boolean, connClosed: boolean, owner: Pid<WsConnReply> | null): string {
    const wself = self();
    const __xar_msg = recv(); // recv-match
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (((!(owner === null)) && al_equal(p, owner))) {
        if ((al_eq(reason, sym("normal")) && (!al_truthy(connClosed)) && (!(conn === null)))) {
          tls.acrTlsClose(conn);
        }
        return sym("owner-down");
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsWriteFrame")) {
      const replyTo = __xar_msg.replyTo;
      const opcode = __xar_msg.opcode;
      const fin = __xar_msg.fin;
      const payload = __xar_msg.payload;
      if ((al_truthy(closeSent) || al_truthy(connClosed) || (conn === null))) {
        send(replyTo, WsWriteAck(wself, null, true));
        return wssWriterLoop(conn, isClient, closeSent, connClosed, owner);
      } else {
        const mask4 = (al_truthy(isClient) ? acrWsRandBytes(4n) : "");
        const wire_2 = wire.encodeWsFrame(opcode, fin, isClient, mask4, payload);
        const ready = wssWriteReady(conn);
        const c1 = ((ready === null) ? null : wssTlsWriteAll(ready, wire_2));
        const ok = al_bool((!(c1 === null)));
        send(replyTo, WsWriteAck(wself, ok, null));
        return wssWriterLoop((al_truthy(ok) ? c1 : conn), isClient, closeSent, al_bool((!al_truthy(ok))), owner);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsWriteKeyUpdate")) {
      if ((al_truthy(connClosed) || (conn === null))) {
        return wssWriterLoop(conn, isClient, closeSent, connClosed, owner);
      } else {
        const c1 = tls.acrTlsKeyUpdate(conn, null);
        return wssWriterLoop(((c1 === null) ? conn : c1), isClient, closeSent, al_bool((c1 === null)), owner);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsWriteClose")) {
      const replyTo = __xar_msg.replyTo;
      const code = __xar_msg.code;
      const reason = __xar_msg.reason;
      const shutdownFd = __xar_msg.shutdownFd;
      const already = closeSent;
      const c1 = (
        (al_truthy(closeSent) || al_truthy(connClosed) || (conn === null))
          ? conn
          : (() => {
            const payload = wire.encodeClosePayload(code, reason);
            const mask4 = (al_truthy(isClient) ? acrWsRandBytes(4n) : "");
            const wire_2 = wire.encodeWsFrame(8n, true, isClient, mask4, payload);
            const ready = wssWriteReady(conn);
            if ((ready === null)) {
              return null;
            } else {
              return wssTlsWriteAll(ready, wire_2);
            }
          })()
      );
      const ok = (
        al_truthy(closeSent)
          ? closeSent
          : (al_truthy(connClosed) ? connClosed : (al_bool((conn === null)) || al_bool((!(c1 === null)))))
      );
      const writeFailed = (
        al_bool((!al_truthy(closeSent))) &&
        (al_bool((!al_truthy(connClosed))) && (al_bool((!(conn === null))) && al_bool((c1 === null))))
      );
      const alreadyClosed = (al_truthy(connClosed) ? connClosed : writeFailed);
      const _cl = (
        (al_truthy(shutdownFd) && (!al_truthy(alreadyClosed)) && (!(c1 === null)))
          ? tls.acrTlsClose(c1)
          : null
      );
      const nextClosed = (al_truthy(alreadyClosed) ? alreadyClosed : shutdownFd);
      send(replyTo, WsWriteAck(wself, ok, already));
      return wssWriterLoop(((c1 === null) ? conn : c1), isClient, true, nextClosed, owner);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsWriterStop")) {
      const replyTo = __xar_msg.replyTo;
      if (((!al_truthy(connClosed)) && (!(conn === null)))) {
        tls.acrTlsClose(conn);
      }
      send(replyTo, WsWriteAck(wself, true, true));
      return sym("stopped");
    }
    return wssWriterLoop(conn, isClient, closeSent, connClosed, owner);
  }

  /**
   * Unlink (so its death cannot propagate back to the reader), kill the pump if still running, and wait
   * briefly for its 'down so it is gone before the writer closes the socket.
   */
  // local
  /** @caps !actors */
  function wssStopPump(pump: Pid<WssPumpCmd> | null): boolean {
    if ((pump === null)) {
      return true;
    } else {
      sup.unlink(pump);
      monitor(pump);
      sup.exitActor(pump, sym("kill"));
      const __xar_msg = recvTimeout(1000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, pump)) {
            return true;
          }
        }
        return null;
      }
    }
  }

  /**
   * React to the reader reaching a terminal state: stop the pump, and on a client (which has no owning
   * connection actor) ask the writer to close the transport so a dropped handle leaks nothing.
   */
  // local
  /** @caps !actors */
  function wssRdTerminal(isClient: boolean, writer: Pid<WsWriterCmd>, pump: Pid<WssPumpCmd> | null, owner: Pid<WsConnReply> | null): boolean {
    wssStopPump(pump);
    if ((al_truthy(isClient) && (owner === null))) {
      return wssPostClose(writer, 0n, "", true);
    } else {
      return null;
    }
  }

  /**
   * Dedicated WSS reader actor: owns buffered plaintext and reassembly state, answers each request by its
   * deadline, and leaves pump chunks in its mailbox between requests (preserving TLS backpressure).
   */
  // local
  /** @caps (!io !actors) */
  function wssReaderLoop(st: WssRd, isClient: boolean, maxFrameBytes: bigint, writer: Pid<WsWriterCmd>, pump: Pid<WssPumpCmd> | null, owner: Pid<WsConnReply> | null): string {
    const rself = self();
    const __xar_msg = recv(); // recv-match
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      if (((!(owner === null)) && al_equal(p, owner))) {
        wssStopPump(pump);
        return sym("owner-down");
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReadMsg")) {
      const replyTo = __xar_msg.replyTo;
      const timeoutMs = __xar_msg.timeoutMs;
      const out = wssRdNext(st, isClient, maxFrameBytes, writer, pump, wssDeadline(timeoutMs));
      const st1 = wssrdoutSt(out);
      const nowClosed = (al_truthy(wssrdClosed(st1)) ? al_bool((!al_truthy(wssrdClosed(st)))) : null);
      if (al_truthy(nowClosed)) {
        wssRdTerminal(isClient, writer, pump, owner);
      }
      send(replyTo, WsReadAns(rself, wssrdoutMsg(out)));
      return wssReaderLoop(st1, isClient, maxFrameBytes, writer, (al_truthy(wssrdClosed(st1)) ? null : pump), owner);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaderDrainClose")) {
      const replyTo = __xar_msg.replyTo;
      const timeoutMs = __xar_msg.timeoutMs;
      const msg = (
        al_truthy(wssrdClosed(st))
          ? null
          : wssRdDrain(st, isClient, maxFrameBytes, writer, pump, wssDeadline(timeoutMs))
      );
      wssStopPump(pump);
      send(replyTo, WsReadAns(rself, msg));
      return sym("stopped");
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaderStop")) {
      const replyTo = __xar_msg.replyTo;
      wssStopPump(pump);
      send(replyTo, WsReadAns(rself, null));
      return sym("stopped");
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsWriteAck")) {
      return wssReaderLoop(wssRdPongAcked(st, writer), isClient, maxFrameBytes, writer, pump, owner);
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      return wssReaderLoop(st, isClient, maxFrameBytes, writer, pump, owner);
    }
    return null;
  }

  /** Give the writer only the sending capability and the linked pump only the receiving capability. */
  // local
  /** @caps (!io !fs-ro !actors) */
  function wssStartOwned(tx: tls.Tlsconnection, rx: tls.Tlsconnection, isClient: boolean, opts: WsOpts, leftover: string, path: string, headers: ReadonlyMap<string, string>, owner: Pid<WsConnReply> | null): WsConn {
    const maxFb = wsoptsMaxFrameBytes(opts);
    const rdTmo = wsoptsReadTimeoutMs(opts);
    const fd = wssTlsFd(tx);
    const writer: Pid<WsWriterCmd> = spawn(
      (() => {
        if ((!(owner === null))) {
          monitor(owner);
        }
        return wssWriterLoop(tx, isClient, null, null, owner);
      }),
      null
    );
    const reader: Pid<WsReaderCmd> = spawn(
      (() => {
        if ((!(owner === null))) {
          monitor(owner);
        }
        const rself: Pid<WsReaderCmd> = self();
        const pump: Pid<WssPumpCmd> = spawn(
          (() => {
            const __xar_msg = recv(); // recv-match
            if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WssPumpCredit")) {
              const n = __xar_msg.n;
              return wssPumpLoop(rx, rself, writer, n);
            }
            return null;
          }),
          null
        );
        const _lp = sup.link(pump);
        const _sp = send(pump, WssPumpCredit(0n));
        return wssReaderLoop(wssRdInit(leftover), isClient, maxFb, writer, pump, owner);
      }),
      null
    );
    return makeWsconn(fd, isClient, maxFb, rdTmo, writer, reader, path, headers);
  }

  /** Consume the upgraded TLS state before starting either actor, never by copying the original handle. */
  // local
  /** @caps (!io !fs-ro !actors) */
  function wssMakeConn(conn: tls.Tlsconnection, isClient: boolean, opts: WsOpts, leftover: string, path: string, headers: ReadonlyMap<string, string>, owner: Pid<WsConnReply> | null): WsConn | null {
    const owned = tls.acrTlsHandoffDuplex(conn);
    if ((owned === null)) {
      return null;
    } else {
      return wssStartOwned(head(owned), tail(owned), isClient, opts, leftover, path, headers, owner);
    }
  }

  /**
   * Send an HTTP rejection over TLS, then close with the state returned by that write (never an older
   * one, so close_notify cannot reuse the response's AEAD nonce); a nil write already closed the socket.
   */
  // local
  /** @caps !io */
  function wssReject(conn: tls.Tlsconnection, wire: string): boolean {
    const c1 = wssTlsWriteAll(conn, wire);
    if ((c1 === null)) {
      return null;
    } else {
      return tls.acrTlsClose(c1);
    }
  }

  /**
   * Perform HTTP/1.1 WebSocket Upgrade over an accepted TLS 1.3 connection. On any failure the TLS
   * connection is closed here with its latest state and nil returned; the caller must not close it again.
   */
  // local
  /** @caps (!io !fs-ro !actors) */
  function wssUpgradeImpl(tlsConn: tls.Tlsconnection, opts: WsOpts, owner: Pid<WsConnReply> | null): WsConn | null {
    const rdTmo = wsoptsReadTimeoutMs(opts);
    const __xar_m = wssTlsReadHttpHdr(tlsConn, "", 16384n, wssDeadline(((rdTmo > 0n) ? rdTmo : 15000n)), 0n, 32n);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "WssTlsHdrErr")) {
      const c1 = __xar_m.tconn;
      tls.acrTlsClose(c1);
      return null;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "WssTlsHdrOk")) {
      const c1 = __xar_m.tconn;
      const block = __xar_m.block;
      const rest = __xar_m.rest;
      return wsWithReqHead(block, path, hdrs, wsUpgradeDispatch(path, hdrs, wssReject(c1, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"), wssReject(c1, ("HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n" + "Content-Length: 0\r\nConnection: close\r\n\r\n")), wssReject(c1, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"), (() => {
        const accept = acrWsAcceptKey((hdrs.get("sec-websocket-key") ?? null));
        const resp = ws101Wire(accept);
        const c2 = wssTlsWriteAll(c1, resp);
        if ((c2 === null)) {
          return null;
        } else {
          return wssMakeConn(c2, null, opts, rest, path, hdrs, owner);
        }
      })()));
    }
    return null;
  }

  /**
   * Complete client-side HTTP/1.1 WebSocket Upgrade over an established TLS 1.3 connection, closing the
   * TLS connection with its latest state on any failure.
   */
  // local
  /** @caps (!io !fs-ro !actors) */
  function wssClientUpgrade(tlsConn: tls.Tlsconnection, host: string, port: bigint, reqPath: string, opts: WsOpts): WsConn | null {
    const rdTmo = wsoptsReadTimeoutMs(opts);
    const nonce16 = acrWsRandBytes(16n);
    const wsKey = acrWsBase64Encode(nonce16);
    const expectedAccept = acrWsAcceptKey(wsKey);
    const req = wsClientReqWire(reqPath, host, port, wsKey);
    const c1 = wssTlsWriteAll(tlsConn, req);
    if ((c1 === null)) {
      return null;
    } else {
      const __xar_m = wssTlsReadHttpHdr(c1, "", 16384n, wssDeadline(((rdTmo > 0n) ? rdTmo : 15000n)), 0n, 32n);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "WssTlsHdrErr")) {
        const c2 = __xar_m.tconn;
        tls.acrTlsClose(c2);
        return null;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "WssTlsHdrOk")) {
        const c2 = __xar_m.tconn;
        const block = __xar_m.block;
        const rest = __xar_m.rest;
        return wsWithRespHead(block, hdrs, (
          al_truthy(wsClientRespOkP(hdrs, expectedAccept))
            ? wssMakeConn(c2, true, opts, rest, reqPath, hdrs, null)
            : (() => {
              tls.acrTlsClose(c2);
              return null;
            })()
        ));
      }
      return null;
    }
  }

  /** Connect as a WSS client with Ed25519 public key pinning. */
  /** @caps (!io !fs-ro !actors) */
  export function acrWssConnectPinned(host: string, port: bigint, path: string, expectedPub: string, opts: WsOpts): WsConn | null {
    const reqPath = ((al_len(path) > 0n) ? path : "/");
    const rdTmo = wsoptsReadTimeoutMs(opts);
    if ((!(al_truthy(wire.wireAtomP(host)) && al_truthy(wire.wireAtomP(reqPath))))) {
      return null;
    } else {
      const tlsConn = tls.acrTlsConnectPinned(host, port, expectedPub, rdTmo);
      if ((tlsConn === null)) {
        return null;
      } else {
        return wssClientUpgrade(tlsConn, host, port, reqPath, opts);
      }
    }
  }

  /** Connect as a WSS client with CA-based certificate validation. */
  /** @caps (!io !fs-ro !actors) */
  export function acrWssConnectCa(host: string, port: bigint, sni: string, path: string, caPemOrPath: string, opts: WsOpts): WsConn | null {
    const reqPath = ((al_len(path) > 0n) ? path : "/");
    if ((!(al_truthy(wire.wireAtomP(host)) && al_truthy(wire.wireAtomP(reqPath))))) {
      return null;
    } else {
      const tlsConn = tls.acrTlsConnectCa(host, port, sni, caPemOrPath);
      if ((tlsConn === null)) {
        return null;
      } else {
        return wssClientUpgrade(tlsConn, host, port, reqPath, opts);
      }
    }
  }

  /**
   * Per-connection WSS green actor: runs the TLS handshake on the raw socket the reaper already tracks
   * (so a stalled client blocks only itself and is closed on stop), then upgrades and runs the handler.
   */
  // local
  /** @caps (!io !fs-ro !actors !e) */
  function wssConnActor<R>(cfd: bigint, certDer: string, privSeed: string, handler: ((a0: WsConn) => R), opts: WsOpts, reaper: Pid<WsReaperMsg>): string {
    const rdTmo = wsoptsReadTimeoutMs(opts);
    const tlsConn = tls.acrTlsAcceptFd(cfd, certDer, privSeed, ((rdTmo > 0n) ? rdTmo : 15000n));
    if ((tlsConn === null)) {
      send(reaper, WsReaperClosed(self()));
      return sym("bad-handshake");
    } else {
      const wsConn = wssUpgradeImpl(tlsConn, opts, self());
      if ((wsConn === null)) {
        send(reaper, WsReaperClosed(self()));
        return sym("bad-upgrade");
      } else {
        send(reaper, WsReaperTrack(self(), wsconnWriter(wsConn), wsconnReader(wsConn)));
        handler(wsConn);
        acrWsClose(wsConn, 1000n, "");
        send(reaper, WsReaperClosed(self()));
        return sym("ok");
      }
    }
  }

  /**
   * WSS reaper: takes ownership of each accepted socket before its handshake, spawns its connection
   * actor, and closes sockets / kills helpers of crashed or (on stop) still-running connections.
   */
  // local
  /** @caps (!io !fs-ro !actors !e) */
  function wssReaperLoop<R>(certDer: string, privSeed: string, handler: ((a0: WsConn) => R), opts: WsOpts, reaperSelf: Pid<WsReaperMsg>, active: ReadonlyMap<Pid<WsConnReply>, WsConnTrack>): string {
    const __xar_msg = recv(); // recv-match
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const cpid = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if ((al_truthy(pidp(cpid)) && active.has(cpid))) {
        if ((!(al_eq(reason, sym("normal"))))) {
          wsReaperCleanup((active.get(cpid) ?? null));
        }
        return wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, mapDel(active, cpid));
      } else {
        return wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, active);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaperAccept")) {
      const cfd = __xar_msg.cfd;
      const cpid = spawn(
        (() => {
          return wssConnActor(cfd, certDer, privSeed, handler, opts, reaperSelf);
        }),
        null
      );
      monitor(cpid);
      return wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, mapPut(active, cpid, makeWsconntrack(cfd, null, null)));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaperTrack")) {
      const cpid = __xar_msg.cpid;
      const writer = __xar_msg.writer;
      const reader = __xar_msg.reader;
      if (active.has(cpid)) {
        const tr = (active.get(cpid) ?? null);
        return wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, mapPut(active, cpid, makeWsconntrack(wsconntrackCfd(tr), writer, reader)));
      } else {
        return wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, active);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaperClosed")) {
      const cpid = __xar_msg.cpid;
      return wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, (active.has(cpid) ? mapDel(active, cpid) : active));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsReaperStop")) {
      const replyTo = __xar_msg.replyTo;
      {
        const pending = wsReaperKillAll(active, mapKeys(active), makeWspendingdowns(new Map(), new Map(), new Map()));
        wsReaperAwaitDowns(pending, (sysTimeNs() + 2000000000n));
      }
      send(replyTo, WsReaperStopped(reaperSelf));
      return sym("stopped");
    }
    return wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, active);
  }

  /**
   * Start a supervised green-actor WSS server on port (0 = ephemeral) with custom WsOpts. The accept loop
   * only accepts raw TCP (polling every accept-poll-ms); each TLS handshake runs in its own actor, bounded
   * by read-timeout-ms (15 s when <= 0). TLS record writes use acr_tls's fixed per-record write timeout.
   */
  /** @caps (!io !fs-ro !actors !e) */
  export function acrWssServeOpts<R>(port: bigint, certDer: string, privSeed: string, handler: ((a0: WsConn) => R), opts: WsOpts): WsServer | null {
    return wsServeListener(port, opts, sym("wss-listener"), spawn(
      (() => {
        return wssReaperLoop(certDer, privSeed, handler, opts, self(), new Map());
      }),
      null
    ));
  }

  /** Start a supervised green-actor WSS server on port (0 = ephemeral) with default WsOpts. */
  /** @caps (!io !fs-ro !actors !e) */
  export function acrWssServe<R>(port: bigint, certDer: string, privSeed: string, handler: ((a0: WsConn) => R)): WsServer | null {
    return acrWssServeOpts(port, certDer, privSeed, handler, acrWsDefaultOpts());
  }

}

