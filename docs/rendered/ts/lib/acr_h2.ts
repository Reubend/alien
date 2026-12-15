// [Alien pure view (ts) | 151 fns, 18 structs | 91 effectful]
// effects: spawn=11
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

import * as hp from "./acr_h2_hpack";

import * as acr_h2_conn from "./acr_h2_conn";

export namespace acr_h2 {
  // export: h2transport, h2tcptransport, h2actortransport, h2transportcmd, h2trread, h2trwrite, h2trclose, h2transportreply, h2trreadres, h2trwriteres, h2trcloseres, h2frame, h2framedecoderes, h2frameok, h2frameneedmore, h2frameerr, hpackintres, hpackintok, hpackinterr, hpackctx, hpackdecoderes, hpackok, hpackerr, h2reqmap, h2respmap, h2result, h2ok, h2streamreset, h2goawayerr, h2err, h2client, h2streamhandle, h2server, make-h2frame, h2frame-ftype, h2frame-flags, h2frame-stream-id, h2frame-payload, h2streamhandle-stream-id, hpackctx-entries, hpackctx-size, hpackctx-max-size, acr-h2-preface, acr-h2-encode-frame, acr-h2-decode-frame, acr-h2-frame-settings, acr-h2-frame-settings-ack, acr-h2-frame-ping, acr-h2-frame-goaway, acr-h2-frame-rst-stream, acr-h2-frame-window-update, acr-h2-hpack-int-encode, acr-h2-hpack-int-decode, acr-h2-huffman-encode, acr-h2-huffman-decode, acr-h2-hpack-new, acr-h2-hpack-set-max-size, acr-h2-hpack-set-proto-max, acr-h2-hpack-encode, acr-h2-hpack-decode, acr-h2-tcp-transport, acr-h2-make-transport, acr-h2-response, acr-h2-req-method, acr-h2-req-path, acr-h2-req-scheme, acr-h2-req-authority, acr-h2-req-headers, acr-h2-req-body, acr-h2-req-trailers, acr-h2-default-max-body, acr-h2-max-header-list, acr-h2-max-conn-buffer, acr-h2-max-pending-ctl, acr-h2-max-ctl-frames, acr-h2-reader-window, acr-h2-resp-status, acr-h2-resp-headers, acr-h2-resp-body, acr-h2-serve-transport, acr-h2-serve-transport-opts, acr-h2-start, acr-h2-start-opts, acr-h2-serve, acr-h2-port, acr-h2-stop, acr-h2-connect-transport, acr-h2-connect-transport-opts, acr-h2-connect, acr-h2-connect-opts, acr-h2-request, acr-h2-request-timeout, acr-h2-request-async, acr-h2-request-async-within, acr-h2-await, acr-h2-reset-stream, acr-h2-cancel-stream, acr-h2-ping, acr-h2-close

  /** Commands accepted by a pluggable custom transport actor (e.g. TLS 1.3 ALPN h2). */
  export type H2TransportCmd = { tag: "H2TrRead"; replyTo: Pid<H2TransportReply>; maxBytes: bigint; timeoutMs: bigint } | { tag: "H2TrWrite"; replyTo: Pid<H2TransportReply>; data: string; timeoutMs: bigint } | { tag: "H2TrClose"; replyTo: Pid<H2TransportReply> };
  export function H2TrRead(replyTo: Pid<H2TransportReply>, maxBytes: bigint, timeoutMs: bigint): H2TransportCmd { return { tag: "H2TrRead", replyTo, maxBytes, timeoutMs }; }
  export function H2TrWrite(replyTo: Pid<H2TransportReply>, data: string, timeoutMs: bigint): H2TransportCmd { return { tag: "H2TrWrite", replyTo, data, timeoutMs }; }
  export function H2TrClose(replyTo: Pid<H2TransportReply>): H2TransportCmd { return { tag: "H2TrClose", replyTo }; }

  /** Replies from a pluggable custom transport actor. */
  export type H2TransportReply = { tag: "H2TrReadRes"; from: Pid<H2TransportCmd>; data: string | null } | { tag: "H2TrWriteRes"; from: Pid<H2TransportCmd>; wrote: bigint | null } | { tag: "H2TrCloseRes"; from: Pid<H2TransportCmd>; ok: boolean };
  export function H2TrReadRes(from: Pid<H2TransportCmd>, data: string | null): H2TransportReply { return { tag: "H2TrReadRes", from, data }; }
  export function H2TrWriteRes(from: Pid<H2TransportCmd>, wrote: bigint | null): H2TransportReply { return { tag: "H2TrWriteRes", from, wrote }; }
  export function H2TrCloseRes(from: Pid<H2TransportCmd>, ok: boolean): H2TransportReply { return { tag: "H2TrCloseRes", from, ok }; }

  /** Pluggable byte-stream transport (cleartext TCP h2c or full-duplex actor-backed TLS 1.3 ALPN h2). */
  export type H2Transport = { tag: "H2TcpTransport"; fd: bigint } | { tag: "H2ActorTransport"; reader: Pid<H2TransportCmd>; writer: Pid<H2TransportCmd> };
  export function H2TcpTransport(fd: bigint): H2Transport { return { tag: "H2TcpTransport", fd }; }
  export function H2ActorTransport(reader: Pid<H2TransportCmd>, writer: Pid<H2TransportCmd>): H2Transport { return { tag: "H2ActorTransport", reader, writer }; }

  /** Decoded RFC 9113 HTTP/2 frame header and payload bytes (the record lives in lib/acr_h2_hpack.aln). */
  export type H2Frame = hp.H2frame;

  /** Build a decoded frame record from its type, flags, stream ID and payload. */
  export function makeH2frame(ftype: bigint, flags: bigint, streamId: bigint, payload: string): H2Frame {
    return hp.makeH2frame(ftype, flags, streamId, payload);
  }

  /** Frame type byte of a decoded frame. */
  export function h2frameFtype(f: H2Frame): bigint {
    return hp.h2frameFtype(f);
  }

  /** Flags byte of a decoded frame. */
  export function h2frameFlags(f: H2Frame): bigint {
    return hp.h2frameFlags(f);
  }

  /** 31-bit stream identifier of a decoded frame. */
  export function h2frameStreamId(f: H2Frame): bigint {
    return hp.h2frameStreamId(f);
  }

  /** Payload bytes of a decoded frame. */
  export function h2framePayload(f: H2Frame): string {
    return hp.h2framePayload(f);
  }

  /** RFC 7541 HPACK dynamic table state with cached Huffman tables (the record lives in lib/acr_h2_hpack.aln). */
  export type HpackCtx = hp.Hpackctx;

  /** Dynamic table entries of an HPACK context, newest first. */
  export function hpackctxEntries(c: HpackCtx): readonly [string, string][] {
    return hp.hpackctxEntries(c);
  }

  /** Current RFC 7541 size of the dynamic table in bytes. */
  export function hpackctxSize(c: HpackCtx): bigint {
    return hp.hpackctxSize(c);
  }

  /** Active maximum dynamic table size in bytes. */
  export function hpackctxMaxSize(c: HpackCtx): bigint {
    return hp.hpackctxMaxSize(c);
  }

  /** Result of decoding and validating one RFC 9113 frame from a byte buffer. */
  export type H2FrameDecodeRes = { tag: "H2FrameOk"; frame: H2Frame; rest: string } | { tag: "H2FrameNeedMore" } | { tag: "H2FrameErr"; code: bigint; detail: string };
  export function H2FrameOk(frame: H2Frame, rest: string): H2FrameDecodeRes { return { tag: "H2FrameOk", frame, rest }; }
  export function H2FrameNeedMore(): H2FrameDecodeRes { return { tag: "H2FrameNeedMore" }; }
  export function H2FrameErr(code: bigint, detail: string): H2FrameDecodeRes { return { tag: "H2FrameErr", code, detail }; }

  /** Result of decoding an HPACK prefix-coded integer (value and next byte offset). */
  export type HpackIntRes = { tag: "HpackIntOk"; val: bigint; nextPos: bigint } | { tag: "HpackIntErr"; detail: string };
  export function HpackIntOk(val: bigint, nextPos: bigint): HpackIntRes { return { tag: "HpackIntOk", val, nextPos }; }
  export function HpackIntErr(detail: string): HpackIntRes { return { tag: "HpackIntErr", detail }; }

  /** Result of decoding an HPACK header block. */
  export type HpackDecodeRes = { tag: "HpackOk"; headers: readonly [string, string][]; ctx: HpackCtx } | { tag: "HpackErr"; detail: string };
  export function HpackOk(headers: readonly [string, string][], ctx: HpackCtx): HpackDecodeRes { return { tag: "HpackOk", headers, ctx }; }
  export function HpackErr(detail: string): HpackDecodeRes { return { tag: "HpackErr", detail }; }

  /** HTTP/2 request record containing :method, :path, :scheme, :authority, :headers, :trailers, :body. */
  export type H2ReqMap = AlRecord<{ ":authority": string; ":body": string; ":headers": ReadonlyMap<string, string>; ":method": string; ":path": string; ":scheme": string; ":trailers": ReadonlyMap<string, string> }>;

  /** HTTP/2 response record containing :status, :headers, :body. */
  export type H2RespMap = AlRecord<{ ":body": string; ":headers": ReadonlyMap<string, string>; ":status": bigint }>;

  /** Outcome of an HTTP/2 client request; trailers are kept apart from the initial response headers. */
  export type H2Result = { tag: "H2Ok"; status: bigint; headers: ReadonlyMap<string, string>; body: string; streamId: bigint; trailers: ReadonlyMap<string, string> } | { tag: "H2StreamReset"; streamId: bigint; errCode: bigint } | { tag: "H2GoAwayErr"; lastStreamId: bigint; errCode: bigint; debug: string } | { tag: "H2Err"; detail: string };
  export function H2Ok(status: bigint, headers: ReadonlyMap<string, string>, body: string, streamId: bigint, trailers: ReadonlyMap<string, string>): H2Result { return { tag: "H2Ok", status, headers, body, streamId, trailers }; }
  export function H2StreamReset(streamId: bigint, errCode: bigint): H2Result { return { tag: "H2StreamReset", streamId, errCode }; }
  export function H2GoAwayErr(lastStreamId: bigint, errCode: bigint, debug: string): H2Result { return { tag: "H2GoAwayErr", lastStreamId, errCode, debug }; }
  export function H2Err(detail: string): H2Result { return { tag: "H2Err", detail }; }

  /** Replies sent from the client coordinator actor to callers. */
  export type H2ClientReply = { tag: "H2StreamStarted"; from: Pid<H2ClientCmd>; sid: bigint } | { tag: "H2StreamDone"; from: Pid<H2ClientCmd>; sid: bigint; res: H2Result } | { tag: "H2PingStarted"; from: Pid<H2ClientCmd>; token: bigint } | { tag: "H2PingAns"; from: Pid<H2ClientCmd>; token: bigint; opaque: string | null } | { tag: "H2ResetAns"; from: Pid<H2ClientCmd>; ok: boolean } | { tag: "H2CloseAns"; from: Pid<H2ClientCmd>; ok: boolean };
  export function H2StreamStarted(from: Pid<H2ClientCmd>, sid: bigint): H2ClientReply { return { tag: "H2StreamStarted", from, sid }; }
  export function H2StreamDone(from: Pid<H2ClientCmd>, sid: bigint, res: H2Result): H2ClientReply { return { tag: "H2StreamDone", from, sid, res }; }
  export function H2PingStarted(from: Pid<H2ClientCmd>, token: bigint): H2ClientReply { return { tag: "H2PingStarted", from, token }; }
  export function H2PingAns(from: Pid<H2ClientCmd>, token: bigint, opaque: string | null): H2ClientReply { return { tag: "H2PingAns", from, token, opaque }; }
  export function H2ResetAns(from: Pid<H2ClientCmd>, ok: boolean): H2ClientReply { return { tag: "H2ResetAns", from, ok }; }
  export function H2CloseAns(from: Pid<H2ClientCmd>, ok: boolean): H2ClientReply { return { tag: "H2CloseAns", from, ok }; }

  /** Commands, writer events, and incoming frame events handled by the client coordinator actor. */
  export type H2ClientCmd = { tag: "H2CliReq"; replyTo: Pid<H2ClientReply>; method: string; path: string; headers: ReadonlyMap<string, string>; body: string } | { tag: "H2CliPing"; replyTo: Pid<H2ClientReply>; opaque8: string } | { tag: "H2CliPingCancel"; token: bigint } | { tag: "H2CliReset"; replyTo: Pid<H2ClientReply>; sid: bigint; errCode: bigint } | { tag: "H2CliCancel"; sid: bigint } | { tag: "H2CliClose"; replyTo: Pid<H2ClientReply> } | { tag: "H2CliWriterEv"; sid: bigint; kind: bigint } | { tag: "H2CliCtlAck" } | { tag: "H2CliInFrame"; frame: H2Frame } | { tag: "H2CliInErr"; code: bigint; detail: string } | { tag: "H2CliInEof" };
  export function H2CliReq(replyTo: Pid<H2ClientReply>, method: string, path: string, headers: ReadonlyMap<string, string>, body: string): H2ClientCmd { return { tag: "H2CliReq", replyTo, method, path, headers, body }; }
  export function H2CliPing(replyTo: Pid<H2ClientReply>, opaque8: string): H2ClientCmd { return { tag: "H2CliPing", replyTo, opaque8 }; }
  export function H2CliPingCancel(token: bigint): H2ClientCmd { return { tag: "H2CliPingCancel", token }; }
  export function H2CliReset(replyTo: Pid<H2ClientReply>, sid: bigint, errCode: bigint): H2ClientCmd { return { tag: "H2CliReset", replyTo, sid, errCode }; }
  export function H2CliCancel(sid: bigint): H2ClientCmd { return { tag: "H2CliCancel", sid }; }
  export function H2CliClose(replyTo: Pid<H2ClientReply>): H2ClientCmd { return { tag: "H2CliClose", replyTo }; }
  export function H2CliWriterEv(sid: bigint, kind: bigint): H2ClientCmd { return { tag: "H2CliWriterEv", sid, kind }; }
  export function H2CliCtlAck(): H2ClientCmd { return { tag: "H2CliCtlAck" }; }
  export function H2CliInFrame(frame: H2Frame): H2ClientCmd { return { tag: "H2CliInFrame", frame }; }
  export function H2CliInErr(code: bigint, detail: string): H2ClientCmd { return { tag: "H2CliInErr", code, detail }; }
  export function H2CliInEof(): H2ClientCmd { return { tag: "H2CliInEof" }; }

  /** Per-stream client receive assembly state (clen is -1 when no content-length was received). */
  export interface H2CliStream {
    readonly replyTo: Pid<H2ClientReply>;
    readonly method: string;
    readonly status: bigint;
    readonly headers: ReadonlyMap<string, string>;
    readonly bodyChunks: readonly string[];
    readonly recvBytes: bigint;
    readonly clen: bigint;
    readonly recvWin: bigint;
    readonly recvConsumed: bigint;
    readonly headersDone: boolean;
    readonly interim: bigint;
  }

  /** A client request with an assigned stream ID waiting for a peer MAX_CONCURRENT_STREAMS slot. */
  export interface H2CliQueued {
    readonly sid: bigint;
    readonly replyTo: Pid<H2ClientReply>;
    readonly method: string;
    readonly path: string;
    readonly headers: ReadonlyMap<string, string>;
    readonly body: string;
  }

  /** Outstanding client PING keyed by opaque payload; a nil reply-to marks a timed-out (stale) waiter. */
  export interface H2PingWait {
    readonly token: bigint;
    readonly replyTo: Pid<H2ClientReply> | null;
  }

  /**
   * Complete client coordinator state threaded through its actor loop; ctl-pending counts control
   * replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames received,
   * and rd-consumed counts frames awaiting a reader credit refill.
   */
  export interface H2CliState {
    readonly writer: Pid<H2writercmd>;
    readonly reader: Pid<H2readermsg>;
    readonly authority: string;
    readonly scheme: string;
    readonly nextSid: bigint;
    readonly lastSent: bigint;
    readonly hpack: HpackCtx;
    readonly streams: ReadonlyMap<bigint, H2CliStream>;
    readonly queue: readonly H2CliQueued[];
    readonly pings: ReadonlyMap<string, H2PingWait>;
    readonly pingSeq: bigint;
    readonly contSid: bigint;
    readonly contChunks: readonly string[];
    readonly contEs: boolean;
    readonly connWin: bigint;
    readonly connConsumed: bigint;
    readonly peerInitWin: bigint;
    readonly peerMaxFrame: bigint;
    readonly peerHdrTbl: bigint;
    readonly peerMaxStreams: bigint;
    readonly gotSettings: boolean;
    readonly goawayRecvd: boolean;
    readonly maxBody: bigint;
    readonly ctlPending: bigint;
    readonly ctlRecv: bigint;
    readonly rdConsumed: bigint;
  }

  /** Handle to a multiplexed HTTP/2 client connection. */
  export interface H2Client {
    readonly coord: Pid<H2ClientCmd>;
    readonly authority: string;
    readonly scheme: string;
  }

  /** Handle to an in-flight asynchronous HTTP/2 client stream. */
  export interface H2StreamHandle {
    readonly streamId: bigint;
    readonly coord: Pid<H2ClientCmd>;
  }

  /** Running multiplexed HTTP/2 server handle. */
  export interface H2Server {
    readonly lfd: bigint;
    readonly port: bigint;
    readonly mgr: Pid<H2srvmgrmsg>;
  }

  /**
   * Writer actor state: open-stream send windows (swins doubles as the set of streams the writer
   * may still send on), pending DATA, and the coordinator to notify when a stream ends or resets.
   */
  export interface H2WState {
    readonly tr: H2Transport;
    readonly hpack: HpackCtx;
    readonly connWin: bigint;
    readonly peerInitWin: bigint;
    readonly maxFrame: bigint;
    readonly swins: ReadonlyMap<bigint, bigint>;
    readonly pending: readonly H2pendingdata[];
    readonly closed: boolean;
    readonly srvOwner: Pid<H2srvcoordmsg> | null;
    readonly cliOwner: Pid<H2ClientCmd> | null;
    readonly out: H2outbuf;
    readonly rcache: H2resphpcache | null;
  }

  /** Result of one round-robin pass draining pending outbound DATA frames. */
  export interface DrainPassRes {
    readonly ws: H2WState;
    readonly progressed: boolean;
  }

  /** Return the 24-byte RFC 9113 client connection preface. */
  export function acrH2Preface(): string {
    return hp.acrH2Preface();
  }

  /** Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID). */
  export function acrH2EncodeFrame(ftype: bigint, flags: bigint, streamId: bigint, payload: string): string {
    return hp.acrH2EncodeFrame(ftype, flags, streamId, payload);
  }

  /** Decode and validate one RFC 9113 frame from buf, enforcing max-frame-size. */
  export function acrH2DecodeFrame(buf: string, maxFrameSize: bigint): H2FrameDecodeRes {
    const blen = al_len(buf);
    if ((blen < 9n)) {
      return H2FrameNeedMore();
    } else {
      const plen = hp.readU24Be(buf, 0n);
      const ftype = al_at(buf, 3n);
      const flags = al_at(buf, 4n);
      const sid = hp.readU31Be(buf, 5n);
      if ((plen > maxFrameSize)) {
        return H2FrameErr(6n, "frame length exceeds SETTINGS_MAX_FRAME_SIZE");
      } else if ((blen < al_wrap((9n + plen)))) {
        return H2FrameNeedMore();
      } else {
        const payload = al_sub(buf, 9n, al_wrap((9n + plen)));
        const rest = ((blen === al_wrap((9n + plen))) ? "" : al_sub(buf, al_wrap((9n + plen)), blen));
        const frame = makeH2frame(ftype, flags, sid, payload);
        const __xar_t18_tmp933 = hp.validateH2Frame(frame);
        if ((__xar_t18_tmp933 === null)) {
          return H2FrameOk(frame, rest);
        } else {
          const verr = __xar_t18_tmp933;
          return H2FrameErr(head(verr), tail(verr));
        }
      }
    }
  }

  /** Build a SETTINGS frame from a list of (setting-id . value) pairs. */
  export function acrH2FrameSettings(pairs: readonly [bigint, bigint][]): string {
    return hp.acrH2FrameSettings(pairs);
  }

  /** Build an empty SETTINGS ACK frame. */
  export function acrH2FrameSettingsAck(): string {
    return hp.acrH2FrameSettingsAck();
  }

  /** Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload. */
  export function acrH2FramePing(opaque8: string, ack: boolean): string {
    return hp.acrH2FramePing(opaque8, ack);
  }

  /** Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes. */
  export function acrH2FrameGoaway(lastSid: bigint, errCode: bigint, debug: string): string {
    return hp.acrH2FrameGoaway(lastSid, errCode, debug);
  }

  /** Build a RST_STREAM frame for stream-id with a 32-bit error code. */
  export function acrH2FrameRstStream(sid: bigint, errCode: bigint): string {
    return hp.acrH2FrameRstStream(sid, errCode);
  }

  /** Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment. */
  export function acrH2FrameWindowUpdate(sid: bigint, inc: bigint): string {
    return hp.acrH2FrameWindowUpdate(sid, inc);
  }

  /** Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits. */
  export function acrH2HpackIntEncode(val: bigint, prefixBits: bigint, n: bigint): string {
    return hp.acrH2HpackIntEncode(val, prefixBits, n);
  }

  /** Encode s using RFC 7541 Appendix B Huffman coding. */
  export function acrH2HuffmanEncode(s: string): string {
    return hp.acrH2HuffmanEncode(s);
  }

  /** Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding. */
  export function acrH2HuffmanDecode(s: string): string | null {
    return hp.acrH2HuffmanDecode(s);
  }

  /** Construct a fresh HPACK context with the given initial and protocol max dynamic table size. */
  export function acrH2HpackNew(maxTableSize: bigint): HpackCtx {
    return hp.acrH2HpackNew(maxTableSize);
  }

  /** Update the HPACK context's active max dynamic table size, evicting entries as needed. */
  export function acrH2HpackSetMaxSize(ctx: HpackCtx, newMax: bigint): HpackCtx {
    return hp.acrH2HpackSetMaxSize(ctx, newMax);
  }

  /**
   * Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context; a shrink evicts entries and
   * queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
   */
  export function acrH2HpackSetProtoMax(ctx: HpackCtx, protoMax: bigint): HpackCtx {
    return hp.acrH2HpackSetProtoMax(ctx, protoMax);
  }

  /** Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx). */
  export function acrH2HpackEncode(ctx: HpackCtx, headers: readonly [string, string][], useHuffman: boolean): [string, HpackCtx] {
    return hp.acrH2HpackEncode(ctx, headers, useHuffman);
  }

  /**
   * Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
   * references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
   * repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
   */
  export function acrH2MaxHeaderList(): bigint {
    return hp.acrH2MaxHeaderList();
  }

  /** Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos. */
  export function acrH2HpackIntDecode(s: string, pos: bigint, n: bigint): HpackIntRes {
    const __xar_m = hp.hpackIntDecode(s, pos, n);
    if (false) {
      return HpackIntOk(v, p);
    }
    if (false) {
      return HpackIntErr(d);
    }
    return null;
  }

  /** Decode an RFC 7541 HPACK header block, returning HpackOk(headers, updated-ctx) or HpackErr. */
  export function acrH2HpackDecode(ctx: HpackCtx, block: string): HpackDecodeRes {
    const __xar_m = hp.hpackDecodeBlock(ctx, block);
    if (false) {
      return HpackOk(hs, c);
    }
    if (false) {
      return HpackErr(d);
    }
    return null;
  }

  /** Wrap a lib/acr_net.aln TCP socket descriptor in a pluggable H2Transport. */
  export function acrH2TcpTransport(fd: bigint): H2Transport {
    return H2TcpTransport(fd);
  }

  /**
   * Actor loop backing a closure-based pluggable H2Transport; only the owns-close actor invokes cfn
   * so the underlying descriptor is closed exactly once.
   * The !e parameter publishes the closures' capabilities, so each call is statically effect-checked.
   */
  // local
  /** @caps (!io !actors !e) */
  function h2ClosureTrLoop(rfn: ((a0: bigint, a1: bigint) => string | null), wfn: ((a0: string, a1: bigint) => bigint | null), cfn: (() => boolean), ownsClose: boolean): string {
    const tself = self();
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2TrRead")) {
      const replyTo = __xar_msg.replyTo;
      const maxBytes = __xar_msg.maxBytes;
      const timeoutMs = __xar_msg.timeoutMs;
      send(replyTo, H2TrReadRes(tself, rfn(maxBytes, timeoutMs)));
      return h2ClosureTrLoop(rfn, wfn, cfn, ownsClose);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2TrWrite")) {
      const replyTo = __xar_msg.replyTo;
      const data = __xar_msg.data;
      const timeoutMs = __xar_msg.timeoutMs;
      send(replyTo, H2TrWriteRes(tself, wfn(data, timeoutMs)));
      return h2ClosureTrLoop(rfn, wfn, cfn, ownsClose);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2TrClose")) {
      const replyTo = __xar_msg.replyTo;
      send(replyTo, H2TrCloseRes(tself, (al_truthy(ownsClose) ? cfn() : true)));
      return sym("closed");
    }
    return null;
  }

  /** Construct a full-duplex pluggable H2Transport from read, write, and close closures (e.g. TLS 1.3 ALPN h2). */
  /** @caps (!io !actors !e) */
  export function acrH2MakeTransport(rfn: ((a0: bigint, a1: bigint) => string | null), wfn: ((a0: string, a1: bigint) => bigint | null), cfn: (() => boolean)): H2Transport {
    const rActor = spawn(
      (() => {
        return h2ClosureTrLoop(rfn, wfn, cfn, null);
      }),
      null
    );
    const wActor = spawn(
      (() => {
        return h2ClosureTrLoop(rfn, wfn, cfn, true);
      }),
      null
    );
    return H2ActorTransport(rActor, wActor);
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

  /** Clamp a millisecond timeout to [0, 86400000] so adding 5000 ms never overflows 61-bit fixnums. */
  // local
  function h2ClampTmo(ms: bigint): bigint {
    if ((ms <= 0n)) {
      return 0n;
    } else if ((ms > 86400000n)) {
      return 86400000n;
    } else {
      return ms;
    }
  }

  /** Wait up to rem-ms for H2TrWriteRes from writer, fast-failing if writer exits (zero leaked monitors). */
  // local
  /** @caps !actors */
  function trAwaitWrite(writer: Pid<H2TransportCmd>, slice: bigint, rem: bigint): bigint | null {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return cons(null, null);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2TrWriteRes")) {
          const from = __xar_m.from;
          const wrote = __xar_m.wrote;
          if (al_equal(from, writer)) {
            return cons(true, wrote);
          }
        }
        return null;
      }
    })();
    if (al_truthy(head(got))) {
      return tail(got);
    } else if ((al_wrap((rem - w)) <= 0n)) {
      return null;
    } else if (al_truthy(__acr_rt_pid_alive(writer))) {
      return trAwaitWrite(writer, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2TrWriteRes")) {
          const from = __xar_m.from;
          const wrote = __xar_m.wrote;
          if (al_equal(from, writer)) {
            return wrote;
          }
        }
        return null;
      }
    }
  }

  /** Perform one read on H2Transport tr; a negative timeout-ms waits indefinitely (idle connections). */
  // local
  /** @caps (!io !actors) */
  function transportRead(tr: H2Transport, maxBytes: bigint, timeoutMs: bigint): string | null {
    const __xar_m = tr;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2TcpTransport")) {
      const fd = __xar_m.fd;
      return net.acrTcpReadOpt(fd, maxBytes, timeoutMs);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2ActorTransport")) {
      const reader = __xar_m.reader;
      const _writer = __xar_m.writer;
      if ((!al_truthy(__acr_rt_pid_alive(reader)))) {
        return null;
      } else {
        send(reader, H2TrRead(self(), maxBytes, timeoutMs));
        if ((timeoutMs < 0n)) {
          const __xar_msg = recv(); // recv-match
          if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2TrReadRes")) {
            const from = __xar_msg.from;
            const data = __xar_msg.data;
            if (al_equal(from, reader)) {
              return data;
            }
          }
          if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
            const p = head(tail(__xar_msg));
            if (al_equal(p, reader)) {
              return null;
            }
          }
          return null;
        } else {
          const __xar_msg = recvTimeout(al_wrap((h2ClampTmo(timeoutMs) + 5000n))); // recv-match
          if (__xar_msg === null) {
            return null;
          } else {
            const __xar_m_2 = __xar_msg[1];
            if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "H2TrReadRes")) {
              const from = __xar_m_2.from;
              const data = __xar_m_2.data;
              if (al_equal(from, reader)) {
                return data;
              }
            }
            if ((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null))))) {
              const p = head(tail(__xar_m_2));
              if (al_equal(p, reader)) {
                return null;
              }
            }
            return null;
          }
        }
      }
    }
    return null;
  }

  /** Monitor an actor-backed transport's read actor so close wakes an indefinitely blocked frame reader. */
  // local
  /** @caps !actors */
  function transportWatch(tr: H2Transport): boolean {
    const __xar_m = tr;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2ActorTransport")) {
      const reader = __xar_m.reader;
      const _writer = __xar_m.writer;
      monitor(reader);
      return true;
    }
    return null;
  }

  /** Perform one write on H2Transport tr, fast-failing if an actor-backed writer already exited. */
  // local
  /** @caps (!io !actors) */
  function transportWrite(tr: H2Transport, data: string, timeoutMs: bigint): bigint | null {
    const __xar_m = tr;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2TcpTransport")) {
      const fd = __xar_m.fd;
      return net.acrTcpWriteOpt(fd, data, timeoutMs);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2ActorTransport")) {
      const _reader = __xar_m.reader;
      const writer = __xar_m.writer;
      if ((!al_truthy(__acr_rt_pid_alive(writer)))) {
        return null;
      } else {
        send(writer, H2TrWrite(self(), data, timeoutMs));
        return trAwaitWrite(writer, 25n, al_wrap((h2ClampTmo(timeoutMs) + 5000n)));
      }
    }
    return null;
  }

  /** Close H2Transport tr within tmo-ms, monitoring actor writer so an already-exited writer never stalls. */
  // local
  /** @caps (!io !actors) */
  function transportClose(tr: H2Transport, tmoMs: bigint): boolean {
    const __xar_m = tr;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2TcpTransport")) {
      const fd = __xar_m.fd;
      return net.acrTcpClose(fd);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2ActorTransport")) {
      const reader = __xar_m.reader;
      const writer = __xar_m.writer;
      const me = self();
      const wait = ((tmoMs > 0n) ? tmoMs : 0n);
      monitor(writer);
      send(writer, H2TrClose(me));
      const ok = (() => {
        const __xar_msg = recvTimeout(wait); // recv-match
        if (__xar_msg === null) {
          return null;
        } else {
          const __xar_m_2 = __xar_msg[1];
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "H2TrCloseRes")) {
            const from = __xar_m_2.from;
            const res = __xar_m_2.ok;
            if (al_equal(from, writer)) {
              return res;
            }
          }
          if ((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null))))) {
            const p = head(tail(__xar_m_2));
            if (al_equal(p, writer)) {
              return null;
            }
          }
          return null;
        }
      })();
      send(reader, H2TrClose(me));
      return ok;
    }
    return null;
  }

  /** Write all bytes of data to tr, returning t on full write or nil on error/EOF. */
  // local
  /** @caps (!io !actors) */
  function transportWriteAll(tr: H2Transport, data: string, timeoutMs: bigint): boolean {
    const n = al_len(data);
    if ((n === 0n)) {
      return true;
    } else {
      const __xar_t18_tmp933 = transportWrite(tr, data, timeoutMs);
      if ((__xar_t18_tmp933 === null)) {
        return null;
      } else {
        const wrote = __xar_t18_tmp933;
        if ((wrote <= 0n)) {
          return null;
        } else if ((wrote >= n)) {
          return true;
        } else {
          return transportWriteAll(tr, al_sub(data, wrote, n), timeoutMs);
        }
      }
    }
  }

  /** Gather short transport reads without recopying the accumulated prefix or unread tail on every read. */
  // local
  /** @caps (!io !actors) */
  function transportReadMore(tr: H2Transport, rem: bigint, timeoutMs: bigint, chunks: readonly string[]): H2exactres {
    const __xar_t18_tmp933 = transportRead(tr, hp.fxMax(4096n, rem), timeoutMs);
    if ((__xar_t18_tmp933 === null)) {
      return h2exacteof();
    } else {
      const chunk = __xar_t18_tmp933;
      const n = al_len(chunk);
      if ((n === 0n)) {
        return h2exacteof();
      } else if ((n < rem)) {
        return transportReadMore(tr, al_wrap((rem - n)), timeoutMs, cons(chunk, chunks));
      } else {
        const last = ((n === rem) ? chunk : al_sub(chunk, 0n, rem));
        return h2exactok(
          ((chunks === null) ? last : bytesConcat(reverse(cons(last, chunks)))),
          ((n === rem) ? "" : chunk),
          ((n === rem) ? 0n : rem)
        );
      }
    }
  }

  /** Read exactly need bytes from buf[off..) then tr, advancing off in place with zero O(N^2) tail copying. */
  // local
  /** @caps (!io !actors) */
  function transportReadExact(tr: H2Transport, buf: string, off: bigint, need: bigint, timeoutMs: bigint): H2exactres {
    const blen = al_len(buf);
    const avail = al_wrap((blen - off));
    if ((need === 0n)) {
      return h2exactok("", buf, off);
    } else if ((avail === need)) {
      return h2exactok(((off === 0n) ? buf : al_sub(buf, off, blen)), "", 0n);
    } else if ((avail > need)) {
      return h2exactok(al_sub(buf, off, al_wrap((off + need))), buf, al_wrap((off + need)));
    } else {
      return transportReadMore(tr, al_wrap((need - avail)), timeoutMs, ((avail === 0n) ? null : [((off === 0n) ? buf : al_sub(buf, off, blen))]));
    }
  }

  /** Build a typed HTTP/2 response record with :status, :headers, and :body. */
  export function acrH2Response(status: bigint, headers: ReadonlyMap<string, string>, body: string): H2RespMap {
    return new Map<any, any>([[sym(":status"), status], [sym(":headers"), headers], [sym(":body"), body]]);
  }

  /** Return the :method string from an HTTP/2 request record. */
  export function acrH2ReqMethod(req: H2ReqMap): string {
    const __xar_t18_tmp933 = req;
    const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
    const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":method")) ?? null) : null);
    const __xar_t18_tmp936 = (
      al_truthy(__xar_t18_tmp934)
        ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":method")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
      const m = __xar_t18_tmp935;
      return m;
    } else {
      throw new Error("Match failure");
    }
  }

  /** Return the :path string from an HTTP/2 request record. */
  export function acrH2ReqPath(req: H2ReqMap): string {
    const __xar_t18_tmp933 = req;
    const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
    const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":path")) ?? null) : null);
    const __xar_t18_tmp936 = (
      al_truthy(__xar_t18_tmp934)
        ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":path")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
      const p = __xar_t18_tmp935;
      return p;
    } else {
      throw new Error("Match failure");
    }
  }

  /** Return the :scheme string from an HTTP/2 request record. */
  export function acrH2ReqScheme(req: H2ReqMap): string {
    const __xar_t18_tmp933 = req;
    const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
    const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":scheme")) ?? null) : null);
    const __xar_t18_tmp936 = (
      al_truthy(__xar_t18_tmp934)
        ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":scheme")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
      const s = __xar_t18_tmp935;
      return s;
    } else {
      throw new Error("Match failure");
    }
  }

  /** Return the :authority string from an HTTP/2 request record. */
  export function acrH2ReqAuthority(req: H2ReqMap): string {
    const __xar_t18_tmp933 = req;
    const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
    const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":authority")) ?? null) : null);
    const __xar_t18_tmp936 = (
      al_truthy(__xar_t18_tmp934)
        ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":authority")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
      const a = __xar_t18_tmp935;
      return a;
    } else {
      throw new Error("Match failure");
    }
  }

  /** Return the :headers map from an HTTP/2 request record. */
  export function acrH2ReqHeaders(req: H2ReqMap): ReadonlyMap<string, string> {
    const __xar_t18_tmp933 = req;
    const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
    const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":headers")) ?? null) : null);
    const __xar_t18_tmp936 = (
      al_truthy(__xar_t18_tmp934)
        ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":headers")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
      const h = __xar_t18_tmp935;
      return h;
    } else {
      throw new Error("Match failure");
    }
  }

  /** Return the :body string from an HTTP/2 request record. */
  export function acrH2ReqBody(req: H2ReqMap): string {
    const __xar_t18_tmp933 = req;
    const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
    const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":body")) ?? null) : null);
    const __xar_t18_tmp936 = (
      al_truthy(__xar_t18_tmp934)
        ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":body")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
      const b = __xar_t18_tmp935;
      return b;
    } else {
      throw new Error("Match failure");
    }
  }

  /** Return the :status code from an HTTP/2 response record. */
  export function acrH2RespStatus(resp: H2RespMap): bigint {
    const __xar_t18_tmp933 = resp;
    const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
    const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":status")) ?? null) : null);
    const __xar_t18_tmp936 = (
      al_truthy(__xar_t18_tmp934)
        ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":status")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
      const s = __xar_t18_tmp935;
      return s;
    } else {
      throw new Error("Match failure");
    }
  }

  /** Return the :headers map from an HTTP/2 response record. */
  export function acrH2RespHeaders(resp: H2RespMap): ReadonlyMap<string, string> {
    const __xar_t18_tmp933 = resp;
    const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
    const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":headers")) ?? null) : null);
    const __xar_t18_tmp936 = (
      al_truthy(__xar_t18_tmp934)
        ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":headers")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
      const h = __xar_t18_tmp935;
      return h;
    } else {
      throw new Error("Match failure");
    }
  }

  /** Return the :body string from an HTTP/2 response record. */
  export function acrH2RespBody(resp: H2RespMap): string {
    const __xar_t18_tmp933 = resp;
    const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
    const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":body")) ?? null) : null);
    const __xar_t18_tmp936 = (
      al_truthy(__xar_t18_tmp934)
        ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":body")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
      const b = __xar_t18_tmp935;
      return b;
    } else {
      throw new Error("Match failure");
    }
  }

  /** Return the request trailer fields (kept apart from :headers so trailers never override them). */
  export function acrH2ReqTrailers(req: H2ReqMap): ReadonlyMap<string, string> {
    const __xar_t18_tmp933 = req;
    const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
    const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":trailers")) ?? null) : null);
    const __xar_t18_tmp936 = (
      al_truthy(__xar_t18_tmp934)
        ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":trailers")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
      const tr = __xar_t18_tmp935;
      return tr;
    } else {
      throw new Error("Match failure");
    }
  }

  /** Build an HTTP/2 request record from decoded pseudo-headers, regular headers, trailers, and body. */
  // local
  function makeReqMap(method: string, path: string, scheme: string, authority: string, headers: ReadonlyMap<string, string>, trailers: ReadonlyMap<string, string>, body: string): H2ReqMap {
    return new Map<any, any>([
      [sym(":method"), method],
      [sym(":path"), path],
      [sym(":scheme"), scheme],
      [sym(":authority"), authority],
      [sym(":headers"), headers],
      [sym(":trailers"), trailers],
      [sym(":body"), body]
    ]);
  }

  /** Return the default receive body bound (16 MiB) applied by servers and clients. */
  export function acrH2DefaultMaxBody(): bigint {
    return hp.acrH2DefaultMaxBody();
  }

  /**
   * Aggregate request-body bytes one connection may buffer across all of its streams before the server
   * withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
   */
  export function acrH2MaxConnBuffer(): bigint {
    return hp.acrH2MaxConnBuffer();
  }

  /**
   * Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
   * has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
   * ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
   */
  export function acrH2MaxPendingCtl(): bigint {
    return hp.acrH2MaxPendingCtl();
  }

  /**
   * PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
   * flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
   */
  export function acrH2MaxCtlFrames(): bigint {
    return hp.acrH2MaxCtlFrames();
  }

  /**
   * Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
   * coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
   */
  export function acrH2ReaderWindow(): bigint {
    return hp.acrH2ReaderWindow();
  }

  /** Emit an HPACK header block split across contiguous HEADERS and CONTINUATION frames per peer-max-frame. */
  // local
  /** @caps (!io !actors) */
  function writeHeaderBlock(ws: H2WState, sid: bigint, hblock: string, off: bigint, endStream: boolean, first: boolean): H2WState {
    const hlen = al_len(hblock);
    const take = hp.fxMin(al_wrap((hlen - off)), h2wstateMaxFrame(ws));
    const isLast = al_bool((al_wrap((off + take)) >= hlen));
    const fEs = ((al_truthy(first) && al_truthy(endStream)) ? 1n : 0n);
    const fEh = (al_truthy(isLast) ? 4n : 0n);
    const seg = (((off === 0n) && al_truthy(isLast)) ? hblock : al_sub(hblock, off, al_wrap((off + take))));
    const ws1 = writerWrite(ws, acrH2EncodeFrame((al_truthy(first) ? 1n : 9n), (fEs | fEh), sid, seg));
    if ((al_truthy(isLast) || al_truthy(h2wstateClosed(ws1)))) {
      return ws1;
    } else {
      return writeHeaderBlock(ws1, sid, hblock, al_wrap((off + take)), endStream, null);
    }
  }

  /**
   * Queue a coordinator event behind the frames already batched, so it is only reported once they
   * have actually reached the transport.
   */
  // local
  function writerDefer(ws: H2WState, ev: bigint): H2WState {
    return h2wstateWithOut(ws, outbufDefer(h2wstateOut(ws), ev));
  }

  /** Report to the owning coordinator that the writer finished sending (kind 0) or reset (kind 1) sid. */
  // local
  function writerNotify(ws: H2WState, sid: bigint, kind: bigint): H2WState {
    return writerDefer(ws, al_wrap((al_wrap((sid * 2n)) + kind)));
  }

  /** Report that one control reply left the writer, returning its credit to the coordinator. */
  // local
  function writerCtlAck(ws: H2WState): H2WState {
    return writerDefer(ws, -1n);
  }

  /** Deliver deferred coordinator events in the order they were queued. */
  // local
  /** @caps !actors */
  function writerEmitEvs(ws: H2WState, evs: readonly bigint[]): boolean {
    if ((evs === null)) {
      return true;
    } else {
      const so = h2wstateSrvOwner(ws);
      const co = h2wstateCliOwner(ws);
      const ev = head(evs);
      if ((ev < 0n)) {
        {
          const __xar_t18_tmp933 = so;
          if ((__xar_t18_tmp933 === null)) {
            null;
          } else {
            const s = __xar_t18_tmp933;
            send(s, h2srvctlack());
          }
        }
        const __xar_t18_tmp933 = co;
        if ((__xar_t18_tmp933 === null)) {
          null;
        } else {
          const c = __xar_t18_tmp933;
          send(c, H2CliCtlAck());
        }
      } else {
        {
          const __xar_t18_tmp933 = so;
          if ((__xar_t18_tmp933 === null)) {
            null;
          } else {
            const s = __xar_t18_tmp933;
            send(s, h2srvwriterev(al_wrap(al_div(ev, 2n)), (ev & 1n)));
          }
        }
        const __xar_t18_tmp933 = co;
        if ((__xar_t18_tmp933 === null)) {
          null;
        } else {
          const c = __xar_t18_tmp933;
          send(c, H2CliWriterEv(al_wrap(al_div(ev, 2n)), (ev & 1n)));
        }
      }
      return writerEmitEvs(ws, tail(evs));
    }
  }

  /**
   * Close the transport exactly once (waking the reader) and drop all send state and unsent bytes;
   * deferred events stay queued so every coordinator waiter is still answered.
   */
  // local
  /** @caps (!io !actors) */
  function writerFail(ws: H2WState): H2WState {
    if (al_truthy(h2wstateClosed(ws))) {
      return ws;
    } else {
      transportClose(h2wstateTr(ws), 5000n);
      return h2wstateWithOut(
        h2wstateWithClosed(h2wstateWithPending(h2wstateWithSwins(ws, new Map()), null), true),
        outbufDropBytes(h2wstateOut(ws))
      );
    }
  }

  /**
   * Hand the whole batch to ONE transport write (a single TLS record / sendto when it fits), then
   * release its deferred events; server events batch into one H2SrvWriterEvs message to cut lock contention.
   */
  // local
  /** @caps (!io !actors) */
  function writerFlush(ws: H2WState, tmo: bigint): H2WState {
    const ob = h2wstateOut(ws);
    const ok = al_or(
      h2wstateClosed(ws),
      () => ((h2outbufBytes(ob) === 0n) ? true : transportWriteAll(h2wstateTr(ws), outbufWire(ob), tmo))
    );
    const ws1 = (al_truthy(ok) ? ws : writerFail(ws));
    const evs = h2outbufEvs(ob);
    const so = h2wstateSrvOwner(ws1);
    if (((!(so === null)) && (!(evs === null)) && (h2wstateCliOwner(ws1) === null))) {
      send(so, h2srvwriterevs(reverse(evs)));
    } else {
      writerEmitEvs(ws1, reverse(evs));
    }
    return h2wstateWithOut(ws1, outbufNew());
  }

  /** Flush queued wire bytes and close the transport, returning t iff BOTH flush and transport close succeeded. */
  // local
  /** @caps (!io !actors) */
  function writerFlushAndClose(ws: H2WState, tmo: bigint): boolean {
    const ws1 = writerFlush(ws, tmo);
    const flushOk = al_bool((!al_truthy(h2wstateClosed(ws1))));
    const closeOk = (al_truthy(flushOk) ? transportClose(h2wstateTr(ws1), tmo) : null);
    return (al_truthy(flushOk) ? closeOk : null);
  }

  /** Flush everything still batched, then close the transport. */
  // local
  /** @caps (!io !actors) */
  function writerClose(ws: H2WState, tmo: bigint): H2WState {
    return writerFail(writerFlush(ws, tmo));
  }

  /**
   * Per-write batch cap: one 16 KiB TLS plaintext record for actor-backed (TLS) transports, 64 KiB
   * for cleartext h2c sockets.
   */
  // local
  function writerCap(ws: H2WState): bigint {
    const __xar_m = h2wstateTr(ws);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2TcpTransport")) {
      const _fd = __xar_m.fd;
      return 65536n;
    }
    return 16384n;
  }

  /**
   * Append wire bytes to the outbound batch unless already closed; a frame that would overflow the cap
   * flushes the batch first, and a full batch is flushed at once, so wire order is always preserved.
   */
  // local
  /** @caps (!io !actors) */
  function writerWrite(ws: H2WState, wire: string): H2WState {
    if (al_truthy(h2wstateClosed(ws))) {
      return ws;
    } else {
      const cap = writerCap(ws);
      const ws1 = (al_truthy(outbufFitsP(h2wstateOut(ws), al_len(wire), cap)) ? ws : writerFlush(ws, 15000n));
      if (al_truthy(h2wstateClosed(ws1))) {
        return ws1;
      } else {
        const ws2 = h2wstateWithOut(ws1, outbufPush(h2wstateOut(ws1), wire));
        if (al_truthy(outbufFullP(h2wstateOut(ws2), cap))) {
          return writerFlush(ws2, 15000n);
        } else {
          return ws2;
        }
      }
    }
  }

  /** Forget stream sid: drop its send window (so late responses are discarded) and pending DATA. */
  // local
  function writerDropStream(ws: H2WState, sid: bigint): H2WState {
    return h2wstateWithPending(
      h2wstateWithSwins(ws, mapDel(h2wstateSwins(ws), sid)),
      dropPendingStream(h2wstatePending(ws), sid, null)
    );
  }

  /** Run one round-robin pass over pending DATA, sending up to one frame per unblocked open stream. */
  // local
  /** @caps (!io !actors) */
  function drainPendingPass(ws: H2WState, items: readonly H2pendingdata[], kept: readonly H2pendingdata[], progressed: boolean): DrainPassRes {
    if (al_truthy(h2wstateClosed(ws))) {
      return makeDrainpassres(ws, null);
    } else if ((items === null)) {
      return makeDrainpassres(h2wstateWithPending(ws, reverse(kept)), progressed);
    } else {
      const item = head(items);
      const sid = h2pendingdataSid(item);
      const swins = h2wstateSwins(ws);
      if ((!swins.has(sid))) {
        return drainPendingPass(ws, tail(items), kept, progressed);
      } else {
        const data = h2pendingdataData(item);
        const off = h2pendingdataOff(item);
        const es = h2pendingdataEndStream(item);
        const rem = al_wrap((al_len(data) - off));
        const swin = (swins.get(sid) ?? null);
        const cwin = h2wstateConnWin(ws);
        const avail = hp.fxMin(
          hp.fxMin(cwin, swin),
          hp.fxMin(hp.fxMin(h2wstateMaxFrame(ws), rem), outbufDataLimit(h2wstateOut(ws), writerCap(ws), rem))
        );
        if ((avail <= 0n)) {
          return drainPendingPass(ws, tail(items), cons(item, kept), progressed);
        } else {
          const noff = al_wrap((off + avail));
          const done = al_bool((noff >= al_len(data)));
          const fin = (al_truthy(done) ? es : null);
          const wire = acrH2EncodeFrame(0n, (al_truthy(fin) ? 1n : 0n), sid, al_sub(data, off, noff));
          const ws1 = writerWrite(ws, wire);
          if (al_truthy(h2wstateClosed(ws1))) {
            return makeDrainpassres(ws1, null);
          } else {
            const ws2 = h2wstateWithConnWin(ws1, al_wrap((cwin - avail)));
            const ws3 = h2wstateWithSwins(
              ws2,
              (al_truthy(fin) ? mapDel(swins, sid) : mapPut(swins, sid, al_wrap((swin - avail))))
            );
            const kept1 = (al_truthy(done) ? kept : cons(makeH2pendingdata(sid, data, noff, es), kept));
            return drainPendingPass((al_truthy(fin) ? writerNotify(ws3, sid, 0n) : ws3), tail(items), kept1, true);
          }
        }
      }
    }
  }

  /** Repeatedly drain pending outbound DATA until all is sent or flow-control windows block. */
  // local
  /** @caps (!io !actors) */
  function drainPendingAll(ws: H2WState): H2WState {
    if ((al_truthy(h2wstateClosed(ws)) || (h2wstatePending(ws) === null) || (h2wstateConnWin(ws) <= 0n))) {
      return ws;
    } else {
      const r = drainPendingPass(ws, h2wstatePending(ws), null, null);
      if (al_truthy(drainpassresProgressed(r))) {
        return drainPendingAll(drainpassresWs(r));
      } else {
        return drainpassresWs(r);
      }
    }
  }

  /** Emit a pre-encoded HPACK block and body; small bodies with open flow-control windows write directly. */
  // local
  /** @caps (!io !actors) */
  function writerEmitBlock(ws: H2WState, sid: bigint, hblock: string, body: string): H2WState {
    const blen = al_len(body);
    const ws1 = writeHeaderBlock(ws, sid, hblock, 0n, al_bool((blen === 0n)), true);
    if (al_truthy(h2wstateClosed(ws1))) {
      return ws1;
    } else if ((blen === 0n)) {
      return h2wstateWithSwins(writerNotify(ws1, sid, 0n), mapDel(h2wstateSwins(ws1), sid));
    } else {
      const sw = h2wstateSwins(ws1);
      const swin = (sw.has(sid) ? (sw.get(sid) ?? null) : h2wstatePeerInitWin(ws1));
      const cwin = h2wstateConnWin(ws1);
      if (((h2wstatePending(ws1) === null) &&
        (blen <= cwin) &&
        (blen <= swin) &&
        (blen <= h2wstateMaxFrame(ws1)))) {
        const ws2 = writerWrite(ws1, acrH2EncodeFrame(0n, 1n, sid, body));
        if (al_truthy(h2wstateClosed(ws2))) {
          return ws2;
        } else {
          return writerNotify(h2wstateWithSwins(h2wstateWithConnWin(ws2, al_wrap((cwin - blen))), mapDel(sw, sid)), sid, 0n);
        }
      } else {
        return drainPendingAll(h2wstateWithPending(
          h2wstateWithSwins(ws1, (sw.has(sid) ? sw : mapPut(sw, sid, swin))),
          append(h2wstatePending(ws1), [makeH2pendingdata(sid, body, 0n, true)])
        ));
      }
    }
  }

  /** HPACK-encode and emit a header block for sid with optional body. */
  // local
  /** @caps (!io !actors) */
  function writerSendHeaders(ws: H2WState, sid: bigint, pseudo: readonly [string, string][], headers: ReadonlyMap<string, string>, body: string): H2WState {
    const enc = acrH2HpackEncode(h2wstateHpack(ws), append(pseudo, mapToHeaderPairs(headers, mapKeys(headers), null)), true);
    return writerEmitBlock(h2wstateWithHpack(ws, enc[1]), sid, enc[0], body);
  }

  /** Emit a response using the single-slot HPACK response cache via acr_h2_conn/resp-hpack-encode. */
  // local
  /** @caps (!io !actors) */
  function writerSendResp(ws: H2WState, sid: bigint, st: bigint, headers: ReadonlyMap<string, string>, body: string): H2WState {
    const res = respHpackEncode(h2wstateHpack(ws), h2wstateRcache(ws), st, headers);
    const ws1 = h2wstateWithRcache(h2wstateWithHpack(ws, al_at(res, 1n)), al_at(res, 2n));
    return writerEmitBlock(ws1, sid, al_at(res, 0n), body);
  }

  /** HPACK-encode an interim 103 Early Hints HEADERS block (no END_STREAM) on a stream the writer still tracks. */
  // local
  /** @caps (!io !actors) */
  function writerSendInfo(ws: H2WState, sid: bigint, headers: ReadonlyMap<string, string>): H2WState {
    if ((al_truthy(h2wstateClosed(ws)) || (!h2wstateSwins(ws).has(sid)))) {
      return ws;
    } else {
      const enc = acrH2HpackEncode(h2wstateHpack(ws), cons(cons(":status", "103"), mapToHeaderPairs(headers, mapKeys(headers), null)), true);
      return writeHeaderBlock(h2wstateWithHpack(ws, enc[1]), sid, enc[0], 0n, null, true);
    }
  }

  /**
   * Apply a peer WINDOW_UPDATE: connection overflow is a GOAWAY, stream overflow resets only that
   * stream (notifying the coordinator), and updates for streams the writer no longer tracks are ignored.
   */
  // local
  /** @caps (!io !actors) */
  function writerWindowUpdate(ws: H2WState, sid: bigint, inc: bigint): H2WState {
    const swins = h2wstateSwins(ws);
    if (al_truthy(h2wstateClosed(ws))) {
      return ws;
    } else if ((sid === 0n)) {
      const nw = al_wrap((h2wstateConnWin(ws) + inc));
      if ((nw > 2147483647n)) {
        return writerClose(writerWrite(ws, acrH2FrameGoaway(0n, 3n, "connection window overflow")), 5000n);
      } else {
        return drainPendingAll(h2wstateWithConnWin(ws, nw));
      }
    } else if ((!swins.has(sid))) {
      return ws;
    } else {
      const nw = al_wrap(((swins.get(sid) ?? null) + inc));
      if ((nw > 2147483647n)) {
        return writerNotify(writerDropStream(writerWrite(ws, acrH2FrameRstStream(sid, 3n)), sid), sid, 1n);
      } else {
        return drainPendingAll(h2wstateWithSwins(ws, mapPut(swins, sid, nw)));
      }
    }
  }

  /**
   * Apply peer SETTINGS to the writer, failing closed with GOAWAY(FLOW_CONTROL_ERROR) when any
   * INITIAL_WINDOW_SIZE entry (including intermediate duplicates) pushes a stream window above 2^31 - 1.
   */
  // local
  /** @caps (!io !actors) */
  function writerPeerSettings(ws: H2WState, mf: bigint, iw: bigint, ht: bigint, minHt: bigint, peakIw: bigint): H2WState {
    if (al_truthy(h2wstateClosed(ws))) {
      return ws;
    } else {
      const oldIw = h2wstatePeerInitWin(ws);
      const sw0 = h2wstateSwins(ws);
      const ks = mapKeys(sw0);
      const peakOvf = (
        (peakIw > iw)
          ? (
            (peakIw > oldIw)
              ? streamWinsOverflowP(adjustStreamWins(sw0, ks, al_wrap((peakIw - oldIw))), ks)
              : null
          )
          : null
      );
      const delta = al_wrap((iw - oldIw));
      const sw1 = ((delta === 0n) ? sw0 : adjustStreamWins(sw0, ks, delta));
      const hp1 = acrH2HpackSetProtoMax(acrH2HpackSetProtoMax(h2wstateHpack(ws), minHt), ht);
      const ws1 = makeH2wstate(
        h2wstateTr(ws),
        hp1,
        h2wstateConnWin(ws),
        iw,
        mf,
        sw1,
        h2wstatePending(ws),
        null,
        h2wstateSrvOwner(ws),
        h2wstateCliOwner(ws),
        h2wstateOut(ws),
        null
      );
      if ((al_truthy(peakOvf) || al_truthy(streamWinsOverflowP(sw1, ks)))) {
        return writerClose(writerWrite(ws1, acrH2FrameGoaway(0n, 3n, "initial window size overflow")), 5000n);
      } else {
        return drainPendingAll(ws1);
      }
    }
  }

  /**
   * Dedicated per-connection writer actor owning HPACK encoder, wire writes, and send flow control;
   * any write failure closes the transport exactly once so descriptors never leak. Frames from every
   * command already queued are batched and flushed in one write once the mailbox is momentarily empty.
   */
  // local
  /** @caps (!io !actors) */
  function h2WriterLoop(ws: H2WState): string {
    const __xar_msg = recvTimeout((al_truthy(outbufIdleP(h2wstateOut(ws))) ? 3600000n : 0n)); // recv-match
    if (__xar_msg === null) {
      return h2WriterLoop(writerFlush(ws, 15000n));
    } else {
      const __xar_m = __xar_msg[1];
      if (false) {
        return h2WriterLoop(writerWrite(ws, wire));
      }
      if (false) {
        return h2WriterLoop(writerCtlAck(writerWrite(ws, wire)));
      }
      if (false) {
        if (al_truthy(h2wstateClosed(ws))) {
          return h2WriterLoop(ws);
        } else {
          return h2WriterLoop(h2wstateWithSwins(ws, mapPut(h2wstateSwins(ws), sid, h2wstatePeerInitWin(ws))));
        }
      }
      if (false) {
        if (al_truthy(h2wstateClosed(ws))) {
          return h2WriterLoop(ws);
        } else {
          return h2WriterLoop(writerSendHeaders(ws, sid, (
            al_equal(method, "CONNECT")
              ? [cons(":method", method), cons(":authority", authority)]
              : [
                cons(":method", method),
                cons(":scheme", scheme),
                cons(":authority", authority),
                cons(":path", path)
              ]
          ), headers, body));
        }
      }
      if (false) {
        return h2WriterLoop(writerSendInfo(ws, sid, headers));
      }
      if (false) {
        if ((al_truthy(h2wstateClosed(ws)) || (!h2wstateSwins(ws).has(sid)))) {
          return h2WriterLoop(ws);
        } else {
          const st = (((status >= 200n) && (status <= 599n)) ? status : 500n);
          return h2WriterLoop(writerSendResp(ws, sid, st, headers, body));
        }
      }
      if (false) {
        return h2WriterLoop(writerWindowUpdate(ws, sid, inc));
      }
      if (false) {
        return h2WriterLoop(writerPeerSettings(ws, newMaxFrame, newInitWin, newHdrTbl, minHt, peakIw));
      }
      if (false) {
        return h2WriterLoop(writerDropStream(ws, sid));
      }
      if (false) {
        return h2WriterLoop(writerDropStream(writerWrite(ws, acrH2FrameRstStream(sid, errCode)), sid));
      }
      if (false) {
        if (h2wstateSwins(ws).has(sid)) {
          return h2WriterLoop(writerDropStream(writerWrite(ws, acrH2FrameRstStream(sid, errCode)), sid));
        } else {
          return h2WriterLoop(ws);
        }
      }
      if (false) {
        return h2WriterLoop(writerWrite(ws, acrH2FrameGoaway(lastSid, errCode, debug)));
      }
      if (false) {
        const ok = writerFlushAndClose(writerWrite(ws, acrH2FrameGoaway(lastSid, errCode, debug)), 3000n);
        writerAckClose(replyTo, ok);
        return sym("closed");
      }
      if (false) {
        writerClose(ws, 3000n);
        writerAck(replyTo);
        return sym("stopped");
      }
      return null;
    }
  }

  /** Read one full validated RFC 9113 frame from tr + buf[off..) into a ReadFrameRes record in O(wire) time. */
  // local
  /** @caps (!io !actors) */
  function readFrameFromTransport(tr: H2Transport, buf: string, off: bigint, maxFrame: bigint): Readframeres {
    const __xar_m = transportReadExact(tr, buf, off, 9n, -1n);
    if (false) {
      return makeReadframeres(sym("eof"), null, 0n, "", "", 0n);
    }
    if (false) {
      const plen = hp.readU24Be(hdr9, 0n);
      const ftype = al_at(hdr9, 3n);
      const flags = al_at(hdr9, 4n);
      const sid = hp.readU31Be(hdr9, 5n);
      if ((plen > maxFrame)) {
        return makeReadframeres(sym("err"), null, 6n, "frame exceeds SETTINGS_MAX_FRAME_SIZE", "", 0n);
      } else {
        const __xar_m_2 = transportReadExact(tr, buf1, off1, plen, -1n);
        if (false) {
          return makeReadframeres(sym("eof"), null, 0n, "", "", 0n);
        }
        if (false) {
          const frame = makeH2frame(ftype, flags, sid, payload);
          const __xar_t18_tmp933 = hp.validateH2Frame(frame);
          if ((__xar_t18_tmp933 === null)) {
            return makeReadframeres(sym("ok"), frame, 0n, "", buf2, off2);
          } else {
            const verr = __xar_t18_tmp933;
            return makeReadframeres(sym("err"), null, head(verr), tail(verr), "", 0n);
          }
        }
        return null;
      }
    }
    return null;
  }

  /**
   * Reader actor for a client connection: pushes decoded frames to the client coordinator, never more
   * than acr-h2-reader-window ahead of it.
   */
  // local
  /** @caps (!io !actors) */
  function h2CliReaderLoop(tr: H2Transport, buf: string, off: bigint, maxFrame: bigint, coord: Pid<H2ClientCmd>, credits: bigint): string {
    const cr = readerAwaitCredit(credits);
    if ((cr < 0n)) {
      return sym("stopped");
    } else {
      const r = readFrameFromTransport(tr, buf, off, maxFrame);
      const tag = readframeresTag(r);
      const mframe = readframeresFrame(r);
      if ((al_eq(tag, sym("ok")) && (!(mframe === null)))) {
        send(coord, H2CliInFrame(mframe));
        return h2CliReaderLoop(tr, readframeresRest(r), readframeresOff(r), maxFrame, coord, al_wrap((cr - 1n)));
      } else if (al_eq(tag, sym("err"))) {
        send(coord, H2CliInErr(readframeresErrCode(r), readframeresErrDetail(r)));
        return sym("err");
      } else {
        send(coord, H2CliInEof());
        return sym("eof");
      }
    }
  }

  /**
   * Reader actor for a server connection: pushes decoded frames to the server coordinator, never more
   * than acr-h2-reader-window ahead of it.
   */
  // local
  /** @caps (!io !actors) */
  function h2SrvReaderLoop(tr: H2Transport, buf: string, off: bigint, maxFrame: bigint, coord: Pid<H2srvcoordmsg>, credits: bigint): string {
    const cr = readerAwaitCredit(credits);
    if ((cr < 0n)) {
      return sym("stopped");
    } else {
      const r = readFrameFromTransport(tr, buf, off, maxFrame);
      const tag = readframeresTag(r);
      const mframe = readframeresFrame(r);
      if ((al_eq(tag, sym("ok")) && (!(mframe === null)))) {
        send(coord, h2srvinframe(mframe));
        return h2SrvReaderLoop(tr, readframeresRest(r), readframeresOff(r), maxFrame, coord, al_wrap((cr - 1n)));
      } else if (al_eq(tag, sym("err"))) {
        send(coord, h2srvinerr(readframeresErrCode(r), readframeresErrDetail(r)));
        return sym("err");
      } else {
        send(coord, h2srvineof());
        return sym("eof");
      }
    }
  }

  /**
   * Run one request on a pooled worker. Notify the coordinator before queueing the response on the writer so
   * H2SrvWorkerDone is in the coordinator's FIFO mailbox before the peer can observe the response and send a
   * follow-up request (the stream's open bit still holds its slot until the writer finishes); a large body asks
   * to retire the worker (srv-small-job-p).
   */
  // local
  /** @caps (!io !actors !e) */
  function srvWorkerRun(handler: ((a0: H2ReqMap) => H2RespMap), writer: Pid<H2writercmd>, coord: Pid<H2srvcoordmsg>, sid: bigint, req: H2ReqMap): boolean {
    const __xar_t18_tmp933 = handler(req);
    const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
    const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":status")) ?? null) : null);
    const __xar_t18_tmp936 = (
      al_truthy(__xar_t18_tmp934)
        ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":status")) : true)
        : null
    );
    const __xar_t18_tmp937 = (al_truthy(__xar_t18_tmp934) ? __xar_t18_tmp936 : null);
    const __xar_t18_tmp938 = (al_truthy(__xar_t18_tmp937) ? ((__xar_t18_tmp933).get(sym(":headers")) ?? null) : null);
    const __xar_t18_tmp939 = (
      al_truthy(__xar_t18_tmp937)
        ? ((__xar_t18_tmp938 === null) ? (__xar_t18_tmp933).has(sym(":headers")) : true)
        : null
    );
    const __xar_t18_tmp940 = (al_truthy(__xar_t18_tmp937) ? __xar_t18_tmp939 : null);
    const __xar_t18_tmp941 = (al_truthy(__xar_t18_tmp940) ? ((__xar_t18_tmp933).get(sym(":body")) ?? null) : null);
    const __xar_t18_tmp942 = (
      al_truthy(__xar_t18_tmp940)
        ? ((__xar_t18_tmp941 === null) ? (__xar_t18_tmp933).has(sym(":body")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp940) && al_truthy(__xar_t18_tmp942))) {
      const status = __xar_t18_tmp935;
      const hdrs = __xar_t18_tmp938;
      const body = __xar_t18_tmp941;
      send(coord, h2srvworkerdone(sid, self(), srvSmallJobP(acrH2ReqBody(req), body)));
      srvSendResp(writer, sid, status, hdrs, body);
      return true;
    } else {
      throw new Error("Match failure");
    }
  }

  /**
   * Pooled handler worker of one connection (like an HTTP/1.1 keep-alive connection actor), one stream at a time;
   * only clean completions of unreset streams are reused. It exits on a stop, a missing verdict, coordinator exit,
   * or a minute idle (asking first, so a job already sent is still served); stray messages are dropped while idle.
   */
  // local
  /** @caps (!io !actors !e) */
  function h2SrvWorkerLoop(handler: ((a0: H2ReqMap) => H2RespMap), writer: Pid<H2writercmd>, coord: Pid<H2srvcoordmsg>, retiring: boolean): string {
    const __xar_msg = recvTimeout((al_truthy(retiring) ? 5000n : 60000n)); // recv-match
    if (__xar_msg === null) {
      if (al_truthy(retiring)) {
        return sym("retired");
      } else {
        send(coord, h2srvworkeridleexit(self()));
        return h2SrvWorkerLoop(handler, writer, coord, true);
      }
    } else {
      const __xar_m = __xar_msg[1];
      if (false) {
        srvWorkerRun(handler, writer, coord, sid, makeReqMap(method, path, scheme, authority, headers, trailers, body));
        if (al_truthy(srvWorkerVerdict(coord, al_wrap((sysTimeNs() + 10000000000n)), 10000n))) {
          return h2SrvWorkerLoop(handler, writer, coord, null);
        } else {
          return sym("stopped");
        }
      }
      if (false) {
        return sym("stopped");
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, coord)) {
          return sym("orphaned");
        }
      }
      return h2SrvWorkerLoop(handler, writer, coord, retiring);
    }
  }

  /**
   * Spawn a pooled worker, each side monitoring the other; the handler closure is copied once per worker
   * rather than once per stream.
   */
  // local
  /** @caps (!io !actors !e) */
  function spawnSrvWorker(handler: ((a0: H2ReqMap) => H2RespMap), writer: Pid<H2writercmd>): Pid<H2workermsg> {
    const coord = self();
    const w: Pid<H2workermsg> = spawn(
      (() => {
        monitor(coord);
        return h2SrvWorkerLoop(handler, writer, coord, null);
      }),
      null
    );
    monitor(w);
    return w;
  }

  /**
   * Dispatch a complete request on sid to an idle pooled worker (spawning one only when none is idle) and
   * mark the handler live.
   */
  // local
  /** @caps (!io !actors !e) */
  function srvDispatch(ss: H2srvstate, sid: bigint, method: string, path: string, scheme: string, authority: string, headers: ReadonlyMap<string, string>, trailers: ReadonlyMap<string, string>, body: string, handler: ((a0: H2ReqMap) => H2RespMap)): H2srvstate {
    const w = (() => {
      const __xar_t18_tmp933 = srvWorkerTake(ss);
      if ((__xar_t18_tmp933 === null)) {
        return spawnSrvWorker(handler, h2srvstateWriter(ss));
      } else {
        const pooled = __xar_t18_tmp933;
        return pooled;
      }
    })();
    send(w, h2wkrun(sid, method, path, scheme, authority, headers, trailers, body));
    return h2srvstateWithActive(
      srvDropStream(srvWorkerAssign(ss, w, sid), sid),
      activeSet(h2srvstateActive(ss), sid, 2n)
    );
  }

  /**
   * Open a new client stream: refuse past max-streams (counting reset streams whose handlers still
   * run), reject malformed headers, and dispatch at once when the request carries no body.
   */
  // local
  /** @caps (!io !actors !e) */
  function srvOnNewStream(ss: H2srvstate, sid: bigint, pairs: readonly [string, string][], es: boolean, handler: ((a0: H2ReqMap) => H2RespMap)): H2srvstate | null {
    const ss_2 = srvAwaitSlot(ss, 100n);
    const ph = parseHeaderBlock(pairs, 0n);
    const writer = h2srvstateWriter(ss_2);
    if ((al_len(h2srvstateActive(ss_2)) >= h2srvstateMaxStreams(ss_2))) {
      return srvResetStreamChecked(ss_2, sid, 7n);
    } else if ((!(al_equal(h2parsedheadersErr(ph), "")))) {
      return srvResetStreamChecked(ss_2, sid, 1n);
    } else if ((h2parsedheadersClen(ph) > h2srvstateMaxBody(ss_2))) {
      return srvResetStreamChecked(ss_2, sid, 8n);
    } else {
      send(writer, h2wopenstream(sid));
      const ss1 = h2srvstateWithActive(ss_2, activeSet(h2srvstateActive(ss_2), sid, 1n));
      if ((al_truthy(es) && (h2parsedheadersClen(ph) > 0n))) {
        return srvResetStreamChecked(ss1, sid, 1n);
      } else if (al_truthy(es)) {
        return srvDispatch(ss1, sid, h2parsedheadersMethod(ph), h2parsedheadersPath(ph), h2parsedheadersScheme(ph), h2parsedheadersAuthority(ph), h2parsedheadersHeaders(ph), new Map(), "", handler);
      } else {
        return h2srvstateWithStreams(
          ss1,
          mapPut(h2srvstateStreams(ss1), sid, makeH2srvstream(
            h2parsedheadersMethod(ph),
            h2parsedheadersPath(ph),
            h2parsedheadersScheme(ph),
            h2parsedheadersAuthority(ph),
            h2parsedheadersHeaders(ph),
            null,
            0n,
            h2parsedheadersClen(ph),
            65535n,
            0n
          ))
        );
      }
    }
  }

  /**
   * Handle trailing HEADERS on an open server stream: it must carry END_STREAM, hold no
   * pseudo-headers, and satisfy content-length; trailers are delivered apart from the headers.
   */
  // local
  /** @caps (!io !actors !e) */
  function srvOnTrailers(ss: H2srvstate, sid: bigint, pairs: readonly [string, string][], es: boolean, handler: ((a0: H2ReqMap) => H2RespMap)): H2srvstate | null {
    const st = (h2srvstateStreams(ss).get(sid) ?? null);
    const ph = parseHeaderBlock(pairs, 2n);
    if (((!al_truthy(es)) || (!(al_equal(h2parsedheadersErr(ph), ""))))) {
      return srvResetStreamChecked(ss, sid, 1n);
    } else if (((h2srvstreamClen(st) >= 0n) && (!(h2srvstreamClen(st) === h2srvstreamRecvBytes(st))))) {
      return srvResetStreamChecked(ss, sid, 1n);
    } else {
      return srvDispatch(ss, sid, h2srvstreamMethod(st), h2srvstreamPath(st), h2srvstreamScheme(st), h2srvstreamAuthority(st), h2srvstreamHeaders(st), h2parsedheadersHeaders(ph), bytesConcat(reverse(h2srvstreamBodyChunks(st))), handler);
    }
  }

  /** Decode a complete server header block (keeping HPACK state in sync even for refused streams). */
  // local
  /** @caps (!io !actors !e) */
  function srvFinishHeaders(ss: H2srvstate, sid: bigint, hblock: string, es: boolean, handler: ((a0: H2ReqMap) => H2RespMap)): H2srvstate | null {
    const __xar_m = hp.hpackDecodeBlock(h2srvstateHpack(ss), hblock);
    if (false) {
      return srvGoaway(ss, 9n, detail);
    }
    if (false) {
      const ss1 = h2srvstateWithHpack(ss, hpack1);
      if (h2srvstateStreams(ss1).has(sid)) {
        return srvOnTrailers(ss1, sid, pairs, es, handler);
      } else {
        return srvOnNewStream(ss1, sid, pairs, es, handler);
      }
    }
    return null;
  }

  /** Handle a CONTINUATION frame while a header block is open on cont-sid. */
  // local
  /** @caps (!io !actors !e) */
  function srvOnContinuation(ss: H2srvstate, frame: H2Frame, handler: ((a0: H2ReqMap) => H2RespMap)): H2srvstate | null {
    const contSid = h2srvstateContSid(ss);
    if (((!(h2frameFtype(frame) === 9n)) || (!(h2frameStreamId(frame) === contSid)))) {
      return srvGoaway(ss, 1n, "expected CONTINUATION frame");
    } else {
      const chunks1 = cons(h2framePayload(frame), h2srvstateContChunks(ss));
      const eh = al_bool((!((h2frameFlags(frame) & 4n) === 0n)));
      if (al_truthy(headerBlockTooBig(chunks1))) {
        return srvGoaway(ss, 11n, "header block too large");
      } else if ((!al_truthy(eh))) {
        return h2srvstateWithContChunks(ss, chunks1);
      } else {
        return srvFinishHeaders(srvClearCont(ss), contSid, bytesConcat(reverse(chunks1)), h2srvstateContEs(ss), handler);
      }
    }
  }

  /** Handle a HEADERS frame: open a new stream (odd, increasing ID) or deliver trailers. */
  // local
  /** @caps (!io !actors !e) */
  function srvOnHeaders(ss: H2srvstate, frame: H2Frame, handler: ((a0: H2ReqMap) => H2RespMap)): H2srvstate | null {
    const sid = h2frameStreamId(frame);
    const flags = h2frameFlags(frame);
    if (((!h2srvstateStreams(ss).has(sid)) && (((sid & 1n) === 0n) || (sid <= h2srvstateLastSid(ss))))) {
      return srvGoaway(ss, 1n, "invalid client stream ID");
    } else {
      const frag = hp.stripHeadersEnvelope(flags, h2framePayload(frame));
      const es = al_bool((!((flags & 1n) === 0n)));
      const eh = al_bool((!((flags & 4n) === 0n)));
      const isNew = al_bool((!h2srvstateStreams(ss).has(sid)));
      const ss0 = (al_truthy(isNew) ? srvNoteOpen(ss) : ss);
      const ss1 = h2srvstateWithLastSid(ss0, hp.fxMax(sid, h2srvstateLastSid(ss0)));
      if ((!al_truthy(eh))) {
        return h2srvstateWithContEs(h2srvstateWithContChunks(h2srvstateWithContSid(ss1, sid), [frag]), es);
      } else {
        return srvFinishHeaders(ss1, sid, frag, es, handler);
      }
    }
  }

  /**
   * Handle a DATA frame: connection flow control, idle/closed checks, stream window, max-body,
   * content-length enforcement, the per-connection buffered-body budget, and dispatch on END_STREAM.
   */
  // local
  /** @caps (!io !actors !e) */
  function srvOnData(ss: H2srvstate, frame: H2Frame, handler: ((a0: H2ReqMap) => H2RespMap)): H2srvstate | null {
    const sid = h2frameStreamId(frame);
    const flags = h2frameFlags(frame);
    const payload = h2framePayload(frame);
    const flen = al_len(payload);
    const writer = h2srvstateWriter(ss);
    const connWin = h2srvstateConnWin(ss);
    if ((flen > connWin)) {
      return srvGoaway(ss, 3n, "connection receive window exceeded");
    } else {
      const cwin1 = al_wrap((connWin - flen));
      const ccons1 = al_wrap((h2srvstateConnConsumed(ss) + flen));
      const updC = al_bool((ccons1 >= 16384n));
      const ss1 = h2srvstateWithConnConsumed(
        h2srvstateWithConnWin(ss, (al_truthy(updC) ? al_wrap((cwin1 + ccons1)) : cwin1)),
        (al_truthy(updC) ? 0n : ccons1)
      );
      if (al_truthy(updC)) {
        send(writer, h2wsendraw(acrH2FrameWindowUpdate(0n, ccons1)));
      }
      if (al_truthy(srvIdleP(ss1, sid))) {
        return srvGoaway(ss1, 1n, "DATA on idle stream");
      } else if ((!h2srvstateStreams(ss1).has(sid))) {
        return srvResetStreamChecked(ss1, sid, 5n);
      } else {
        const st = (h2srvstateStreams(ss1).get(sid) ?? null);
        const data = hp.stripDataPadding(flags, payload);
        const dlen = al_len(data);
        const nbytes = al_wrap((h2srvstreamRecvBytes(st) + dlen));
        const nbuffered = al_wrap((h2srvstateBuffered(ss1) + dlen));
        const clen = h2srvstreamClen(st);
        const es = al_bool((!((flags & 1n) === 0n)));
        const chunks1 = ((dlen === 0n) ? h2srvstreamBodyChunks(st) : cons(data, h2srvstreamBodyChunks(st)));
        if ((flen > h2srvstreamRecvWin(st))) {
          return srvResetStreamChecked(ss1, sid, 3n);
        } else if ((nbytes > h2srvstateMaxBody(ss1))) {
          return srvResetStreamChecked(ss1, sid, 8n);
        } else if (((clen >= 0n) && (nbytes > clen))) {
          return srvResetStreamChecked(ss1, sid, 1n);
        } else if ((al_truthy(es) && (clen >= 0n) && (!(nbytes === clen)))) {
          return srvResetStreamChecked(ss1, sid, 1n);
        } else if (al_truthy(es)) {
          return srvDispatch(ss1, sid, h2srvstreamMethod(st), h2srvstreamPath(st), h2srvstreamScheme(st), h2srvstreamAuthority(st), h2srvstreamHeaders(st), new Map(), bytesConcat(reverse(chunks1)), handler);
        } else if ((nbuffered > h2srvstateBufMax(ss1))) {
          return srvResetStreamChecked(ss1, sid, 11n);
        } else {
          const swin1 = al_wrap((h2srvstreamRecvWin(st) - flen));
          const scons1 = al_wrap((h2srvstreamRecvConsumed(st) + flen));
          const updS = al_bool((scons1 >= 16384n));
          const st1 = makeH2srvstream(
            h2srvstreamMethod(st),
            h2srvstreamPath(st),
            h2srvstreamScheme(st),
            h2srvstreamAuthority(st),
            h2srvstreamHeaders(st),
            chunks1,
            nbytes,
            clen,
            (al_truthy(updS) ? al_wrap((swin1 + scons1)) : swin1),
            (al_truthy(updS) ? 0n : scons1)
          );
          if (al_truthy(updS)) {
            send(writer, h2wsendraw(acrH2FrameWindowUpdate(sid, scons1)));
          }
          return h2srvstateWithBuffered(
            h2srvstateWithStreams(ss1, mapPut(h2srvstateStreams(ss1), sid, st1)),
            nbuffered
          );
        }
      }
    }
  }

  /** Dispatch one validated incoming frame on a server connection; nil ends the connection. */
  // local
  /** @caps (!io !actors !e) */
  function srvOnFrame(ss: H2srvstate, frame: H2Frame, handler: ((a0: H2ReqMap) => H2RespMap)): H2srvstate | null {
    const ftype = h2frameFtype(frame);
    const flags = h2frameFlags(frame);
    const sid = h2frameStreamId(frame);
    const payload = h2framePayload(frame);
    const writer = h2srvstateWriter(ss);
    if ((h2srvstateContSid(ss) > 0n)) {
      return srvOnContinuation(ss, frame, handler);
    } else if (((!al_truthy(h2srvstateGotSettings(ss))) && (!((ftype === 4n) && ((flags & 1n) === 0n))))) {
      return srvGoaway(ss, 1n, "first frame must be SETTINGS");
    } else if ((ftype === 9n)) {
      return srvGoaway(ss, 1n, "unexpected CONTINUATION frame");
    } else if ((ftype === 4n)) {
      if ((!((flags & 1n) === 0n))) {
        return ss;
      } else {
        return srvOnSettings(ss, payload);
      }
    } else if ((ftype === 6n)) {
      if (((flags & 1n) === 0n)) {
        return srvSendCtl(ss, acrH2FramePing(payload, true));
      } else {
        return ss;
      }
    } else if ((ftype === 8n)) {
      if ((sid === 0n)) {
        send(writer, h2wwindowupdate(0n, hp.readU31Be(payload, 0n)));
        return ss;
      } else if (al_truthy(srvIdleP(ss, sid))) {
        return srvGoaway(ss, 1n, "WINDOW_UPDATE on idle stream");
      } else if (h2srvstateActive(ss).has(sid)) {
        send(writer, h2wwindowupdate(sid, hp.readU31Be(payload, 0n)));
        return ss;
      } else {
        return ss;
      }
    } else if ((ftype === 3n)) {
      if (al_truthy(srvIdleP(ss, sid))) {
        return srvGoaway(ss, 1n, "RST_STREAM on idle stream");
      } else {
        return srvOnRst(ss, sid);
      }
    } else if ((ftype === 7n)) {
      send(writer, h2wstop(null));
      srvWakeReader(ss);
      return null;
    } else if ((ftype === 5n)) {
      return srvGoaway(ss, 1n, "PUSH_PROMISE from client");
    } else if ((ftype === 1n)) {
      return srvOnHeaders(ss, frame, handler);
    } else if ((ftype === 0n)) {
      return srvOnData(ss, frame, handler);
    } else {
      return ss;
    }
  }

  /** Confirm GOAWAY wire-buffer flush and transport close within 3.5 s; on stall kill writer & close transport. */
  // local
  /** @caps (!io !actors) */
  function srvStopConnClose(ss: H2srvstate, tr: H2Transport): string {
    const dl = al_wrap((net.acrMonotonicNs() + 3500000000n));
    const w = h2srvstateWriter(ss);
    const rep: Pid<H2writerack> = self();
    monitor(w);
    send(w, h2wgoawayandclose(h2srvstateLastSid(ss), 0n, "server stopping", rep));
    const ok = (() => {
      const __xar_msg = recvTimeout(3500n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if (false) {
          if (al_equal(from, w)) {
            return res;
          }
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, w)) {
            return null;
          }
        }
        return null;
      }
    })();
    srvWakeReader(ss);
    srvStopWorkers(ss);
    if (al_truthy(ok)) {
      return sym("stopped");
    } else {
      const rem = al_wrap(al_div(al_wrap((dl - net.acrMonotonicNs())), 1000000n));
      sup.unlink(w);
      sup.exitActor(w, sym("kill"));
      if ((!(al_truthy(transportClose(tr, rem))))) {
        const __xar_m = tr;
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2ActorTransport")) {
          const rd = __xar_m.reader;
          const wr = __xar_m.writer;
          sup.exitActor(wr, sym("kill"));
          sup.exitActor(rd, sym("kill"));
          null;
        } else {
          null;
        }
      }
      return sym("timeout");
    }
  }

  /** Server connection coordinator loop: processes frames and lifecycle events without blocking on handlers. */
  // local
  /** @caps (!io !actors !e) */
  function h2SrvCoordLoop(ss: H2srvstate, tr: H2Transport, handler: ((a0: H2ReqMap) => H2RespMap)): string {
    const __xar_msg = recv(); // recv-match
    if (false) {
      return srvStopConnClose(ss, tr);
    }
    if (false) {
      send(h2srvstateWriter(ss), h2wstop(null));
      srvWakeReader(ss);
      srvStopWorkers(ss);
      return sym("eof");
    }
    if (false) {
      send(h2srvstateWriter(ss), h2wgoawayandclose(h2srvstateLastSid(ss), code, detail, null));
      srvWakeReader(ss);
      srvStopWorkers(ss);
      return sym("proto-err");
    }
    if (false) {
      const __xar_t18_tmp933 = srvCheckWriterFlood(srvApplyWriterEv(ss, sid, kind));
      if ((__xar_t18_tmp933 === null)) {
        srvStopWorkers(ss);
        return sym("closed");
      } else {
        const r = __xar_t18_tmp933;
        return h2SrvCoordLoop(r, tr, handler);
      }
    }
    if (false) {
      const __xar_t18_tmp933 = srvCheckWriterFlood(srvApplyWriterEvs(ss, evs));
      if ((__xar_t18_tmp933 === null)) {
        srvStopWorkers(ss);
        return sym("closed");
      } else {
        const r = __xar_t18_tmp933;
        return h2SrvCoordLoop(r, tr, handler);
      }
    }
    if (false) {
      return h2SrvCoordLoop(h2srvstateWithCtlPending(ss, hp.fxMax(0n, al_wrap((h2srvstateCtlPending(ss) - 1n)))), tr, handler);
    }
    if (false) {
      return h2SrvCoordLoop(srvWorkerDone(ss, sid, w, reuse), tr, handler);
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      if (h2srvstateWorkers(ss).has(p)) {
        return h2SrvCoordLoop(srvWorkerDown(ss, p), tr, handler);
      }
    }
    if (false) {
      return h2SrvCoordLoop(srvWorkerIdleExit(ss, w), tr, handler);
    }
    if (false) {
      const __xar_t18_tmp933 = srvOnFrame(ss, frame, handler);
      if ((__xar_t18_tmp933 === null)) {
        srvStopWorkers(ss);
        return sym("closed");
      } else {
        const r = __xar_t18_tmp933;
        return h2SrvCoordLoop(srvGrantCredit(r), tr, handler);
      }
    }
    return null;
  }

  /**
   * Run the HTTP/2 server protocol over a connected transport with explicit receive body and
   * concurrent-stream bounds (advertised as SETTINGS_MAX_CONCURRENT_STREAMS).
   */
  /** @caps (!io !actors !e) */
  export function acrH2ServeTransportOpts(tr: H2Transport, handler: ((a0: H2ReqMap) => H2RespMap), maxBody: bigint, maxStreams: bigint): string {
    const __xar_m = transportReadExact(tr, "", 0n, 24n, 10000n);
    if (false) {
      transportClose(tr, 5000n);
      return sym("bad-preface");
    }
    if (false) {
      if ((!(al_equal(pref, acrH2Preface())))) {
        transportClose(tr, 5000n);
        return sym("bad-preface");
      } else {
        const initSettings = acrH2FrameSettings([cons(3n, maxStreams), cons(4n, 65535n), cons(5n, 16384n), cons(6n, acrH2MaxHeaderList())]);
        const okW = transportWriteAll(tr, initSettings, 10000n);
        if ((!al_truthy(okW))) {
          transportClose(tr, 5000n);
          return sym("write-err");
        } else {
          const coord = self();
          const writer = spawn(
            (() => {
              return h2WriterLoop(makeH2wstate(
                tr,
                acrH2HpackNew(4096n),
                65535n,
                65535n,
                16384n,
                new Map(),
                null,
                null,
                coord,
                null,
                outbufNew(),
                null
              ));
            }),
            null
          );
          const _lw = sup.link(writer);
          const reader: Pid<H2readermsg> = spawn(
            (() => {
              const __xar_msg = recv(); // recv-match
              if (false) {
                transportWatch(tr);
                return h2SrvReaderLoop(tr, rest, roff, 16384n, coord, n);
              }
              if (false) {
                return sym("stopped");
              }
              return null;
            }),
            null
          );
          const _lr = sup.link(reader);
          const _sr = send(reader, h2rdcredit(acrH2ReaderWindow()));
          return h2SrvCoordLoop(makeH2srvstate(
            writer,
            reader,
            acrH2HpackNew(4096n),
            new Map(),
            new Map(),
            0n,
            null,
            null,
            65535n,
            0n,
            0n,
            65535n,
            16384n,
            4096n,
            null,
            maxBody,
            maxStreams,
            0n,
            hp.fxMax(acrH2MaxConnBuffer(), maxBody),
            0n,
            0n,
            0n,
            new Map(),
            null,
            new Map(),
            0n,
            0n
          ), tr, handler);
        }
      }
    }
    return null;
  }

  /** Run the HTTP/2 server protocol over an already-connected pluggable H2Transport (h2c or TLS ALPN h2). */
  /** @caps (!io !actors !e) */
  export function acrH2ServeTransport(tr: H2Transport, handler: ((a0: H2ReqMap) => H2RespMap)): string {
    return acrH2ServeTransportOpts(tr, handler, acrH2DefaultMaxBody(), 128n);
  }

  /**
   * Server manager actor tracking accepted connections; on stop it drains the accepter before
   * closing the listener so no accepted descriptor is ever orphaned.
   */
  // local
  /** @caps (!io !actors !e) */
  function h2SrvMgrLoop(handler: ((a0: H2ReqMap) => H2RespMap), lfd: bigint, maxBody: bigint, maxStreams: bigint, acc: Pid<H2acceptmsg>, conns: ReadonlyMap<Pid<H2srvcoordmsg>, boolean>): string {
    const mself = self();
    const __xar_msg = recv(); // recv-match
    if (false) {
      const cpid = spawn(
        (() => {
          acrH2ServeTransportOpts(acrH2TcpTransport(cfd), handler, maxBody, maxStreams);
          send(mself, h2mgrconndone(self()));
          return sym("done");
        }),
        null
      );
      return h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, mapPut(conns, cpid, true));
    }
    if (false) {
      return h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, mapDel(conns, cpid));
    }
    if (false) {
      return h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, conns);
    }
    if (false) {
      send(acc, h2acceptstop());
      h2SrvMgrDrain();
      net.acrTcpClose(lfd);
      stopAllSrvConns(mapKeys(conns));
      send(replyTo, h2mgrstopped(mself));
      return sym("stopped");
    }
    return null;
  }

  /** Start a multiplexed HTTP/2 (h2c) server with explicit max request body and max concurrent streams. */
  /** @caps (!io !actors !e) */
  export function acrH2StartOpts(port: bigint, handler: ((a0: H2ReqMap) => H2RespMap), maxBody: bigint, maxStreams: bigint): H2Server | null {
    const __xar_t18_tmp933 = net.acrTcpListenOpt(port);
    if ((__xar_t18_tmp933 === null)) {
      return null;
    } else {
      const lp = __xar_t18_tmp933;
      const lfd = head(lp);
      const bport = tail(lp);
      const mgr = spawn(
        (() => {
          const mself = self();
          const acc = spawn(
            (() => {
              return h2AcceptLoop(lfd, mself);
            }),
            null
          );
          return h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, new Map());
        }),
        null
      );
      return makeH2server(lfd, bport, mgr);
    }
  }

  /** Start a multiplexed HTTP/2 (h2c) server on port (0 for ephemeral) with handler and default bounds. */
  /** @caps (!io !actors !e) */
  export function acrH2Start(port: bigint, handler: ((a0: H2ReqMap) => H2RespMap)): H2Server | null {
    return acrH2StartOpts(port, handler, acrH2DefaultMaxBody(), 128n);
  }

  /** Alias for acr-h2-start matching acr_http/acr_ws naming conventions. */
  /** @caps (!io !actors !e) */
  export function acrH2Serve(port: bigint, handler: ((a0: H2ReqMap) => H2RespMap)): H2Server | null {
    return acrH2Start(port, handler);
  }

  /** Return the bound TCP port of a running H2Server. */
  export function acrH2Port(srv: H2Server): bigint {
    return h2serverPort(srv);
  }

  /**
   * Stop a running H2Server: the manager stops the accepter, closes late descriptors and the
   * listener, and notifies active connections before confirming.
   */
  /** @caps (!io !actors) */
  export function acrH2Stop(srv: H2Server): boolean {
    const me = self();
    const mgr = h2serverMgr(srv);
    send(mgr, h2mgrstop(me));
    const __xar_msg = recvTimeout(10000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if (false) {
        if (al_equal(from, mgr)) {
          return true;
        }
      }
      return null;
    }
  }

  /** Fail all pending client streams with res. */
  // local
  /** @caps !actors */
  function failAllCliStreams(streams: ReadonlyMap<bigint, H2CliStream>, ks: readonly bigint[], cself: Pid<H2ClientCmd>, res: H2Result): boolean {
    if ((ks === null)) {
      return true;
    } else {
      const sid = head(ks);
      const st = (streams.get(sid) ?? null);
      send(h2clistreamReplyTo(st), H2StreamDone(cself, sid, res));
      return failAllCliStreams(streams, tail(ks), cself, res);
    }
  }

  /** Fail all queued (never sent) client requests with res. */
  // local
  /** @caps !actors */
  function failCliQueue(q: readonly H2CliQueued[], cself: Pid<H2ClientCmd>, res: H2Result): boolean {
    if ((q === null)) {
      return true;
    } else {
      const item = head(q);
      send(h2cliqueuedReplyTo(item), H2StreamDone(cself, h2cliqueuedSid(item), res));
      return failCliQueue(tail(q), cself, res);
    }
  }

  /** Fail every live PING waiter with a nil answer. */
  // local
  /** @caps !actors */
  function failAllPingWaiters(waiters: ReadonlyMap<string, H2PingWait>, ks: readonly string[], cself: Pid<H2ClientCmd>): boolean {
    if ((ks === null)) {
      return true;
    } else {
      const w = (waiters.get(head(ks)) ?? null);
      {
        const __xar_t18_tmp933 = h2pingwaitReplyTo(w);
        if ((__xar_t18_tmp933 === null)) {
          null;
        } else {
          const rt = __xar_t18_tmp933;
          send(rt, H2PingAns(cself, h2pingwaitToken(w), null));
        }
      }
      return failAllPingWaiters(waiters, tail(ks), cself);
    }
  }

  /** Fail every stream, queued request, and PING waiter of a client connection. */
  // local
  /** @caps !actors */
  function cliFailEverything(cs: H2CliState, res: H2Result): boolean {
    const cself = self();
    const streams = h2clistateStreams(cs);
    const pings = h2clistatePings(cs);
    failAllCliStreams(streams, mapKeys(streams), cself, res);
    failCliQueue(h2clistateQueue(cs), cself, res);
    return failAllPingWaiters(pings, mapKeys(pings), cself);
  }

  /**
   * Tell this connection's reader to exit, so a reader parked on credit never outlives its
   * coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
   */
  // local
  /** @caps !actors */
  function cliWakeReader(cs: H2CliState): boolean {
    send(h2clistateReader(cs), h2rdstop());
    return true;
  }

  /** Send a connection error GOAWAY, fail everything, and end the coordinator (nil result). */
  // local
  /** @caps !actors */
  function cliFatal(cs: H2CliState, code: bigint, detail: string): H2CliState | null {
    send(h2clistateWriter(cs), h2wgoawayandclose(0n, code, detail, null));
    cliWakeReader(cs);
    cliFailEverything(cs, H2Err(detail));
    return null;
  }

  /**
   * Hand one control reply (PING ACK / SETTINGS ACK) to the writer under bounded credit; past
   * acr-h2-max-pending-ctl unflushed replies or acr-h2-max-ctl-frames control frames from this server,
   * answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the connection rather than queueing without bound.
   */
  // local
  /** @caps !actors */
  function cliCtlReserve(cs: H2CliState): H2CliState | null {
    const nrecv = al_wrap((h2clistateCtlRecv(cs) + 1n));
    if (((h2clistateCtlPending(cs) >= acrH2MaxPendingCtl()) || (nrecv > acrH2MaxCtlFrames()))) {
      return cliFatal(cs, 11n, "control frame flood");
    } else {
      return h2clistateWithCtlRecv(h2clistateWithCtlPending(cs, al_wrap((h2clistateCtlPending(cs) + 1n))), nrecv);
    }
  }

  /** Queue one reserved control reply for the writer. */
  // local
  /** @caps !actors */
  function cliCtlEmit(cs: H2CliState, wire: string): H2CliState {
    send(h2clistateWriter(cs), h2wsendctl(wire));
    return cs;
  }

  /** Reserve credit for one control reply and queue it. */
  // local
  /** @caps !actors */
  function cliSendCtl(cs: H2CliState, wire: string): H2CliState | null {
    const __xar_t18_tmp933 = cliCtlReserve(cs);
    if ((__xar_t18_tmp933 === null)) {
      return null;
    } else {
      const res = __xar_t18_tmp933;
      return cliCtlEmit(res, wire);
    }
  }

  /** Count one consumed frame and refill the reader's credit window in batches. */
  // local
  /** @caps !actors */
  function cliGrantCredit(cs: H2CliState): H2CliState {
    const n = al_wrap((h2clistateRdConsumed(cs) + 1n));
    if ((n < readerRefill())) {
      return h2clistateWithRdConsumed(cs, n);
    } else {
      send(h2clistateReader(cs), h2rdcredit(n));
      return h2clistateWithRdConsumed(cs, 0n);
    }
  }

  /** Send queued requests while the peer's MAX_CONCURRENT_STREAMS allows more open streams. */
  // local
  /** @caps !actors */
  function cliDispatch(cs: H2CliState): H2CliState {
    const q = h2clistateQueue(cs);
    const streams = h2clistateStreams(cs);
    if (((q === null) ||
      al_truthy(h2clistateGoawayRecvd(cs)) ||
      (al_len(streams) >= h2clistatePeerMaxStreams(cs)))) {
      return cs;
    } else {
      const item = head(q);
      const sid = h2cliqueuedSid(item);
      const st = makeH2clistream(
        h2cliqueuedReplyTo(item),
        h2cliqueuedMethod(item),
        0n,
        new Map(),
        null,
        0n,
        -1n,
        65535n,
        0n,
        null,
        0n
      );
      send(
        h2clistateWriter(cs),
        h2wsendreq(
          sid,
          h2cliqueuedMethod(item),
          h2cliqueuedPath(item),
          h2clistateScheme(cs),
          h2clistateAuthority(cs),
          h2cliqueuedHeaders(item),
          h2cliqueuedBody(item)
        )
      );
      return cliDispatch(h2clistateWithLastSent(
        h2clistateWithStreams(h2clistateWithQueue(cs, tail(q)), mapPut(streams, sid, st)),
        sid
      ));
    }
  }

  /** Complete stream sid with res, dropping any unsent upload body in the writer and freeing its slot. */
  // local
  /** @caps !actors */
  function cliStreamDone(cs: H2CliState, sid: bigint, res: H2Result): H2CliState {
    const st = (h2clistateStreams(cs).get(sid) ?? null);
    send(h2clistateWriter(cs), h2wcancelstream(sid));
    send(h2clistreamReplyTo(st), H2StreamDone(self(), sid, res));
    return cliDispatch(h2clistateWithStreams(cs, mapDel(h2clistateStreams(cs), sid)));
  }

  /** Reset stream sid with err-code and fail its caller with an H2Err detail. */
  // local
  /** @caps !actors */
  function cliStreamError(cs: H2CliState, sid: bigint, errCode: bigint, detail: string): H2CliState {
    send(h2clistateWriter(cs), h2wcancelandreset(sid, errCode));
    return cliStreamDone(cs, sid, H2Err(detail));
  }

  /** Return t when sid is a stream this client never sent (or an even server-initiated ID). */
  // local
  function cliIdleP(cs: H2CliState, sid: bigint): boolean {
    return (al_bool(((sid & 1n) === 0n)) || al_bool((sid > h2clistateLastSent(cs))));
  }

  /** HEAD, 204 and 304 cannot carry content, regardless of their advertised length. */
  // local
  function cliBodylessP(st: H2CliStream): boolean {
    return (
      al_equal(h2clistreamMethod(st), "HEAD") ||
      (al_bool((h2clistreamStatus(st) === 204n)) || al_bool((h2clistreamStatus(st) === 304n)))
    );
  }

  /** Only responses that can carry content must match a declared length. */
  // local
  function cliClenEnforced(st: H2CliStream): boolean {
    return (al_bool((!al_truthy(cliBodylessP(st)))) && al_bool((h2clistreamClen(st) >= 0n)));
  }

  /**
   * Finish stream sid with H2Ok after verifying the received body against content-length.
   * Cancel any still-open upload on sid (e.g. early trailers-only rejection) so the writer drops it.
   */
  // local
  /** @caps !actors */
  function cliComplete(cs: H2CliState, sid: bigint, st: H2CliStream, trailers: ReadonlyMap<string, string>): H2CliState {
    if ((al_truthy(cliClenEnforced(st)) && (!(h2clistreamClen(st) === h2clistreamRecvBytes(st))))) {
      return cliStreamError(cs, sid, 1n, "content-length mismatch");
    } else {
      send(h2clistateWriter(cs), h2wresetifopen(sid, 8n));
      return cliStreamDone(cs, sid, H2Ok(
        h2clistreamStatus(st),
        h2clistreamHeaders(st),
        bytesConcat(reverse(h2clistreamBodyChunks(st))),
        sid,
        trailers
      ));
    }
  }

  /** Handle the response HEADERS block: validate pseudo-headers, skip interim 1xx, and complete or record it. */
  // local
  /** @caps !actors */
  function cliOnResponseHeaders(cs: H2CliState, sid: bigint, st: H2CliStream, pairs: readonly [string, string][], es: boolean): H2CliState {
    const ph = parseHeaderBlock(pairs, 1n);
    const status = h2parsedheadersStatus(ph);
    if ((!(al_equal(h2parsedheadersErr(ph), "")))) {
      return cliStreamError(cs, sid, 1n, ("malformed response headers: " + h2parsedheadersErr(ph)));
    } else if ((status < 200n)) {
      if ((al_truthy(es) || (status === 101n))) {
        return cliStreamError(cs, sid, 1n, "invalid interim response");
      } else if ((h2clistreamInterim(st) >= 8n)) {
        return cliStreamError(cs, sid, 11n, "too many interim responses");
      } else {
        return h2clistateWithStreams(
          cs,
          mapPut(h2clistateStreams(cs), sid, h2clistreamWithInterim(st, al_wrap((h2clistreamInterim(st) + 1n))))
        );
      }
    } else {
      const st1 = makeH2clistream(
        h2clistreamReplyTo(st),
        h2clistreamMethod(st),
        status,
        h2parsedheadersHeaders(ph),
        h2clistreamBodyChunks(st),
        h2clistreamRecvBytes(st),
        h2parsedheadersClen(ph),
        h2clistreamRecvWin(st),
        h2clistreamRecvConsumed(st),
        true,
        h2clistreamInterim(st)
      );
      if (al_truthy(es)) {
        return cliComplete(cs, sid, st1, new Map());
      } else {
        return h2clistateWithStreams(cs, mapPut(h2clistateStreams(cs), sid, st1));
      }
    }
  }

  /** Handle trailing HEADERS: they must end the stream and hold no pseudo-headers. */
  // local
  /** @caps !actors */
  function cliOnTrailers(cs: H2CliState, sid: bigint, st: H2CliStream, pairs: readonly [string, string][], es: boolean): H2CliState {
    const ph = parseHeaderBlock(pairs, 2n);
    if ((!al_truthy(es))) {
      return cliStreamError(cs, sid, 1n, "trailers without END_STREAM");
    } else if ((!(al_equal(h2parsedheadersErr(ph), "")))) {
      return cliStreamError(cs, sid, 1n, ("malformed trailers: " + h2parsedheadersErr(ph)));
    } else {
      return cliComplete(cs, sid, st, h2parsedheadersHeaders(ph));
    }
  }

  /** Decode a complete client header block (HPACK state stays in sync for closed streams too). */
  // local
  /** @caps !actors */
  function cliFinishHeaders(cs: H2CliState, sid: bigint, hblock: string, es: boolean): H2CliState | null {
    const __xar_m = hp.hpackDecodeBlock(h2clistateHpack(cs), hblock);
    if (false) {
      return cliFatal(cs, 9n, detail);
    }
    if (false) {
      const cs1 = h2clistateWithHpack(cs, hpack1);
      if ((!h2clistateStreams(cs1).has(sid))) {
        return cs1;
      } else {
        const st = (h2clistateStreams(cs1).get(sid) ?? null);
        if (al_truthy(h2clistreamHeadersDone(st))) {
          return cliOnTrailers(cs1, sid, st, pairs, es);
        } else {
          return cliOnResponseHeaders(cs1, sid, st, pairs, es);
        }
      }
    }
    return null;
  }

  /** Clear any pending CONTINUATION accumulation. */
  // local
  function cliClearCont(cs: H2CliState): H2CliState {
    return h2clistateWithContEs(h2clistateWithContChunks(h2clistateWithContSid(cs, 0n), null), null);
  }

  /** Handle a CONTINUATION frame while a header block is open on cont-sid. */
  // local
  /** @caps !actors */
  function cliOnContinuation(cs: H2CliState, frame: H2Frame): H2CliState | null {
    const contSid = h2clistateContSid(cs);
    if (((!(h2frameFtype(frame) === 9n)) || (!(h2frameStreamId(frame) === contSid)))) {
      return cliFatal(cs, 1n, "expected CONTINUATION frame");
    } else {
      const chunks1 = cons(h2framePayload(frame), h2clistateContChunks(cs));
      const eh = al_bool((!((h2frameFlags(frame) & 4n) === 0n)));
      if (al_truthy(headerBlockTooBig(chunks1))) {
        return cliFatal(cs, 11n, "header block too large");
      } else if ((!al_truthy(eh))) {
        return h2clistateWithContChunks(cs, chunks1);
      } else {
        return cliFinishHeaders(cliClearCont(cs), contSid, bytesConcat(reverse(chunks1)), h2clistateContEs(cs));
      }
    }
  }

  /** Handle DATA: enforce flow control, frame order, body rules and length, and complete on END_STREAM. */
  // local
  /** @caps !actors */
  function cliOnData(cs: H2CliState, frame: H2Frame): H2CliState | null {
    const sid = h2frameStreamId(frame);
    const flags = h2frameFlags(frame);
    const payload = h2framePayload(frame);
    const flen = al_len(payload);
    const writer = h2clistateWriter(cs);
    const connWin = h2clistateConnWin(cs);
    if ((flen > connWin)) {
      return cliFatal(cs, 3n, "connection receive window exceeded");
    } else {
      const cwin1 = al_wrap((connWin - flen));
      const ccons1 = al_wrap((h2clistateConnConsumed(cs) + flen));
      const updC = al_bool((ccons1 >= 16384n));
      const cs1 = h2clistateWithConnConsumed(
        h2clistateWithConnWin(cs, (al_truthy(updC) ? al_wrap((cwin1 + ccons1)) : cwin1)),
        (al_truthy(updC) ? 0n : ccons1)
      );
      if (al_truthy(updC)) {
        send(writer, h2wsendraw(acrH2FrameWindowUpdate(0n, ccons1)));
      }
      if (al_truthy(cliIdleP(cs1, sid))) {
        return cliFatal(cs1, 1n, "DATA on idle stream");
      } else if ((!h2clistateStreams(cs1).has(sid))) {
        return cs1;
      } else {
        const st = (h2clistateStreams(cs1).get(sid) ?? null);
        const data = hp.stripDataPadding(flags, payload);
        const nbytes = al_wrap((h2clistreamRecvBytes(st) + al_len(data)));
        const es = al_bool((!((flags & 1n) === 0n)));
        const chunks1 = ((al_len(data) === 0n) ? h2clistreamBodyChunks(st) : cons(data, h2clistreamBodyChunks(st)));
        const swin1 = al_wrap((h2clistreamRecvWin(st) - flen));
        const scons1 = al_wrap((h2clistreamRecvConsumed(st) + flen));
        const updS = (al_bool((!al_truthy(es))) && al_bool((scons1 >= 16384n)));
        const st1 = makeH2clistream(
          h2clistreamReplyTo(st),
          h2clistreamMethod(st),
          h2clistreamStatus(st),
          h2clistreamHeaders(st),
          chunks1,
          nbytes,
          h2clistreamClen(st),
          (al_truthy(updS) ? al_wrap((swin1 + scons1)) : swin1),
          (al_truthy(updS) ? 0n : scons1),
          true,
          h2clistreamInterim(st)
        );
        if ((!al_truthy(h2clistreamHeadersDone(st)))) {
          return cliStreamError(cs1, sid, 1n, "DATA before response HEADERS");
        } else if ((flen > h2clistreamRecvWin(st))) {
          return cliStreamError(cs1, sid, 3n, "stream flow control error");
        } else if (((al_len(data) > 0n) && al_truthy(cliBodylessP(st)))) {
          return cliStreamError(cs1, sid, 1n, "DATA on bodyless response");
        } else if ((nbytes > h2clistateMaxBody(cs1))) {
          return cliStreamError(cs1, sid, 8n, "response body exceeds max-body");
        } else if ((al_truthy(cliClenEnforced(st)) && (nbytes > h2clistreamClen(st)))) {
          return cliStreamError(cs1, sid, 1n, "content-length mismatch");
        } else if (al_truthy(es)) {
          return cliComplete(cs1, sid, st1, new Map());
        } else {
          if (al_truthy(updS)) {
            send(writer, h2wsendraw(acrH2FrameWindowUpdate(sid, scons1)));
          }
          return h2clistateWithStreams(cs1, mapPut(h2clistateStreams(cs1), sid, st1));
        }
      }
    }
  }

  /** Handle a non-ACK SETTINGS frame from the server, including SETTINGS_MAX_CONCURRENT_STREAMS. */
  // local
  /** @caps !actors */
  function cliOnSettings(cs: H2CliState, payload: string): H2CliState | null {
    const ht0 = h2clistatePeerHdrTbl(cs);
    const iw0 = h2clistatePeerInitWin(cs);
    const sv = hp.parseSettingsForRole(
      payload,
      0n,
      al_len(payload),
      hp.makeH2settingsvals(
        true,
        0n,
        ht0,
        iw0,
        h2clistatePeerMaxFrame(cs),
        h2clistatePeerMaxStreams(cs),
        ht0,
        iw0
      ),
      true
    );
    if ((!al_truthy(hp.h2settingsvalsOk(sv)))) {
      return cliFatal(cs, hp.h2settingsvalsErrCode(sv), "invalid peer SETTINGS");
    } else {
      const __xar_t18_tmp933 = cliCtlReserve(cs);
      if ((__xar_t18_tmp933 === null)) {
        return null;
      } else {
        const acked = __xar_t18_tmp933;
        const writer = h2clistateWriter(acked);
        send(
          writer,
          h2wpeersettings(
            hp.h2settingsvalsMaxFrame(sv),
            hp.h2settingsvalsInitWin(sv),
            hp.h2settingsvalsHdrTbl(sv),
            hp.h2settingsvalsMinHdrTbl(sv),
            hp.h2settingsvalsPeakInitWin(sv)
          )
        );
        cliCtlEmit(acked, acrH2FrameSettingsAck());
        return cliDispatch(h2clistateWithGotSettings(
          h2clistateWithPeerMaxStreams(
            h2clistateWithPeerHdrTbl(
              h2clistateWithPeerInitWin(
                h2clistateWithPeerMaxFrame(acked, hp.h2settingsvalsMaxFrame(sv)),
                hp.h2settingsvalsInitWin(sv)
              ),
              hp.h2settingsvalsHdrTbl(sv)
            ),
            hp.h2settingsvalsMaxStreams(sv)
          ),
          true
        ));
      }
    }
  }

  /** Fail streams above last-sid on GOAWAY, cancelling their outbound uploads in the writer. */
  // local
  /** @caps !actors */
  function failStreamsAfterGoaway(cs: H2CliState, ks: readonly bigint[], lastSid: bigint, res: H2Result): H2CliState {
    if ((ks === null)) {
      return cs;
    } else {
      const sid = head(ks);
      if ((sid > lastSid)) {
        const st = (h2clistateStreams(cs).get(sid) ?? null);
        send(h2clistateWriter(cs), h2wcancelstream(sid));
        send(h2clistreamReplyTo(st), H2StreamDone(self(), sid, res));
        return failStreamsAfterGoaway(h2clistateWithStreams(cs, mapDel(h2clistateStreams(cs), sid)), tail(ks), lastSid, res);
      } else {
        return failStreamsAfterGoaway(cs, tail(ks), lastSid, res);
      }
    }
  }

  /** Handle a GOAWAY frame: unprocessed streams and every queued request fail; no new streams open. */
  // local
  /** @caps !actors */
  function cliOnGoaway(cs: H2CliState, payload: string): H2CliState {
    const lsid = hp.readU31Be(payload, 0n);
    const ecode = hp.readU32Be(payload, 4n);
    const dbg = ((al_len(payload) > 8n) ? al_sub(payload, 8n, al_len(payload)) : "");
    const res = H2GoAwayErr(lsid, ecode, dbg);
    const cs1 = failStreamsAfterGoaway(cs, mapKeys(h2clistateStreams(cs)), lsid, res);
    failCliQueue(h2clistateQueue(cs1), self(), res);
    return h2clistateWithGoawayRecvd(h2clistateWithQueue(cs1, null), true);
  }

  /**
   * Handle a PING frame: answer pings under bounded control credit and resolve the matching waiter of
   * a PING ACK.
   */
  // local
  /** @caps !actors */
  function cliOnPing(cs: H2CliState, flags: bigint, payload: string): H2CliState | null {
    const pings = h2clistatePings(cs);
    if (((flags & 1n) === 0n)) {
      return cliSendCtl(cs, acrH2FramePing(payload, true));
    } else if ((!pings.has(payload))) {
      return cs;
    } else {
      const w = (pings.get(payload) ?? null);
      {
        const __xar_t18_tmp933 = h2pingwaitReplyTo(w);
        if ((__xar_t18_tmp933 === null)) {
          null;
        } else {
          const rt = __xar_t18_tmp933;
          send(rt, H2PingAns(self(), h2pingwaitToken(w), payload));
        }
      }
      return h2clistateWithPings(cs, mapDel(pings, payload));
    }
  }

  /** Dispatch one validated incoming frame on a client connection; nil ends the connection. */
  // local
  /** @caps !actors */
  function cliOnFrame(cs: H2CliState, frame: H2Frame): H2CliState | null {
    const ftype = h2frameFtype(frame);
    const flags = h2frameFlags(frame);
    const sid = h2frameStreamId(frame);
    const payload = h2framePayload(frame);
    const writer = h2clistateWriter(cs);
    if ((h2clistateContSid(cs) > 0n)) {
      return cliOnContinuation(cs, frame);
    } else if (((!al_truthy(h2clistateGotSettings(cs))) && (!((ftype === 4n) && ((flags & 1n) === 0n))))) {
      return cliFatal(cs, 1n, "first server frame must be SETTINGS");
    } else if ((ftype === 9n)) {
      return cliFatal(cs, 1n, "unexpected CONTINUATION frame");
    } else if ((ftype === 4n)) {
      if ((!((flags & 1n) === 0n))) {
        return cs;
      } else {
        return cliOnSettings(cs, payload);
      }
    } else if ((ftype === 6n)) {
      return cliOnPing(cs, flags, payload);
    } else if ((ftype === 8n)) {
      if (((!(sid === 0n)) && al_truthy(cliIdleP(cs, sid)))) {
        return cliFatal(cs, 1n, "WINDOW_UPDATE on idle stream");
      } else {
        send(writer, h2wwindowupdate(sid, hp.readU31Be(payload, 0n)));
        return cs;
      }
    } else if ((ftype === 3n)) {
      if (al_truthy(cliIdleP(cs, sid))) {
        return cliFatal(cs, 1n, "RST_STREAM on idle stream");
      } else if (h2clistateStreams(cs).has(sid)) {
        send(writer, h2wcancelstream(sid));
        return cliStreamDone(cs, sid, H2StreamReset(sid, hp.readU32Be(payload, 0n)));
      } else {
        return cs;
      }
    } else if ((ftype === 7n)) {
      return cliOnGoaway(cs, payload);
    } else if ((ftype === 5n)) {
      return cliFatal(cs, 1n, "PUSH_PROMISE received with ENABLE_PUSH=0");
    } else if ((ftype === 1n)) {
      if (al_truthy(cliIdleP(cs, sid))) {
        return cliFatal(cs, 1n, "HEADERS on idle stream");
      } else {
        const frag = hp.stripHeadersEnvelope(flags, payload);
        const es = al_bool((!((flags & 1n) === 0n)));
        const eh = al_bool((!((flags & 4n) === 0n)));
        if ((!al_truthy(eh))) {
          return h2clistateWithContEs(h2clistateWithContChunks(h2clistateWithContSid(cs, sid), [frag]), es);
        } else {
          return cliFinishHeaders(cs, sid, frag, es);
        }
      }
    } else if ((ftype === 0n)) {
      return cliOnData(cs, frame);
    } else {
      return cs;
    }
  }

  /** Queue a new request with the next stream ID (sent as soon as a concurrency slot is free). */
  // local
  /** @caps !actors */
  function cliOnReq(cs: H2CliState, replyTo: Pid<H2ClientReply>, method: string, path: string, headers: ReadonlyMap<string, string>, body: string): H2CliState {
    const sid = h2clistateNextSid(cs);
    const cself = self();
    if ((al_truthy(h2clistateGoawayRecvd(cs)) ||
      (sid > 2147483647n) ||
      (al_len(h2clistateQueue(cs)) >= 4096n))) {
      send(replyTo, H2StreamStarted(cself, -1n));
      return cs;
    } else {
      send(replyTo, H2StreamStarted(cself, sid));
      return cliDispatch(h2clistateWithNextSid(
        h2clistateWithQueue(
          cs,
          append(h2clistateQueue(cs), [makeH2cliqueued(sid, replyTo, method, path, headers, body)])
        ),
        al_wrap((sid + 2n))
      ));
    }
  }

  /** Return t when q holds a queued request for sid. */
  // local
  function cliQueueHas(q: readonly H2CliQueued[], sid: bigint): boolean {
    if ((q === null)) {
      return null;
    } else if ((h2cliqueuedSid(head(q)) === sid)) {
      return true;
    } else {
      return cliQueueHas(tail(q), sid);
    }
  }

  /** Remove the queued request for sid from q. */
  // local
  function cliQueueRemove(q: readonly H2CliQueued[], sid: bigint, acc: readonly H2CliQueued[]): readonly H2CliQueued[] {
    if ((q === null)) {
      return reverse(acc);
    } else if ((h2cliqueuedSid(head(q)) === sid)) {
      return cliQueueRemove(tail(q), sid, acc);
    } else {
      return cliQueueRemove(tail(q), sid, cons(head(q), acc));
    }
  }

  /** Cancel stream sid locally: RST_STREAM an open stream, or drop a queued (never sent) request. */
  // local
  /** @caps !actors */
  function cliCancelStream(cs: H2CliState, sid: bigint, errCode: bigint): H2CliState {
    if (h2clistateStreams(cs).has(sid)) {
      send(h2clistateWriter(cs), h2wcancelandreset(sid, errCode));
      return cliDispatch(h2clistateWithStreams(cs, mapDel(h2clistateStreams(cs), sid)));
    } else {
      return h2clistateWithQueue(cs, cliQueueRemove(h2clistateQueue(cs), sid, null));
    }
  }

  /** Find the payload key of the oldest stale (timed-out, reply-to=nil) PING entry, or nil if none. */
  // local
  function cliOldestStalePing(pings: ReadonlyMap<string, H2PingWait>, ks: readonly string[], bestK: string | null, bestTok: bigint): string | null {
    if ((ks === null)) {
      return bestK;
    } else {
      const k = head(ks);
      const w = (pings.get(k) ?? null);
      const tok = h2pingwaitToken(w);
      if (((h2pingwaitReplyTo(w) === null) && ((bestK === null) || (tok < bestTok)))) {
        return cliOldestStalePing(pings, tail(ks), k, tok);
      } else {
        return cliOldestStalePing(pings, tail(ks), bestK, bestTok);
      }
    }
  }

  /**
   * Register a PING waiter; refuses any payload already in the 64-slot table (live or stale) to
   * prevent ACK aliasing, and refuses when all 64 slots hold live waiters. When full for a distinct
   * fresh payload, evicts the oldest stale timed-out entry so transient timeouts cannot wedge PINGs.
   */
  // local
  /** @caps !actors */
  function cliOnPingReq(cs: H2CliState, replyTo: Pid<H2ClientReply>, opaque8: string): H2CliState {
    const pings0 = h2clistatePings(cs);
    const cself = self();
    const tok = h2clistatePingSeq(cs);
    const evict = (
      ((!pings0.has(opaque8)) && (al_len(pings0) >= 64n))
        ? cliOldestStalePing(pings0, mapKeys(pings0), null, 0n)
        : null
    );
    const pings = ((evict === null) ? pings0 : mapDel(pings0, evict));
    if ((pings.has(opaque8) || (al_len(pings) >= 64n))) {
      send(replyTo, H2PingStarted(cself, -1n));
      return cs;
    } else {
      send(h2clistateWriter(cs), h2wsendraw(acrH2FramePing(opaque8, null)));
      send(replyTo, H2PingStarted(cself, tok));
      return h2clistateWithPingSeq(
        h2clistateWithPings(cs, mapPut(pings, opaque8, makeH2pingwait(tok, replyTo))),
        al_wrap((tok + 1n))
      );
    }
  }

  /** Mark the waiter holding token as stale so its late ACK is absorbed without answering anyone. */
  // local
  function cliPingCancelLoop(pings: ReadonlyMap<string, H2PingWait>, ks: readonly string[], tok: bigint): ReadonlyMap<string, H2PingWait> {
    if ((ks === null)) {
      return pings;
    } else {
      const w = (pings.get(head(ks)) ?? null);
      if ((h2pingwaitToken(w) === tok)) {
        return mapPut(pings, head(ks), makeH2pingwait(tok, null));
      } else {
        return cliPingCancelLoop(pings, tail(ks), tok);
      }
    }
  }

  /** Client connection coordinator loop: multiplexes streams, flow control, PING, RST_STREAM, and GOAWAY. */
  // local
  /** @caps !actors */
  function h2CliCoordLoop(cs: H2CliState): string {
    const cself = self();
    const writer = h2clistateWriter(cs);
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2CliReq")) {
      const replyTo = __xar_msg.replyTo;
      const method = __xar_msg.method;
      const path = __xar_msg.path;
      const headers = __xar_msg.headers;
      const body = __xar_msg.body;
      return h2CliCoordLoop(cliOnReq(cs, replyTo, method, path, headers, body));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2CliPing")) {
      const replyTo = __xar_msg.replyTo;
      const opaque8 = __xar_msg.opaque8;
      return h2CliCoordLoop(cliOnPingReq(cs, replyTo, opaque8));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2CliPingCancel")) {
      const tok = __xar_msg.token;
      const pings = h2clistatePings(cs);
      return h2CliCoordLoop(h2clistateWithPings(cs, cliPingCancelLoop(pings, mapKeys(pings), tok)));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2CliReset")) {
      const replyTo = __xar_msg.replyTo;
      const sid = __xar_msg.sid;
      const errCode = __xar_msg.errCode;
      const known = (h2clistateStreams(cs).has(sid) ? true : cliQueueHas(h2clistateQueue(cs), sid));
      send(replyTo, H2ResetAns(cself, known));
      return h2CliCoordLoop(cliCancelStream(cs, sid, errCode));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2CliCancel")) {
      const sid = __xar_msg.sid;
      return h2CliCoordLoop(cliCancelStream(cs, sid, 8n));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2CliWriterEv")) {
      const sid = __xar_msg.sid;
      const kind = __xar_msg.kind;
      if (((kind === 1n) && h2clistateStreams(cs).has(sid))) {
        return h2CliCoordLoop(cliStreamDone(cs, sid, H2StreamReset(sid, 3n)));
      } else {
        return h2CliCoordLoop(cs);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2CliCtlAck")) {
      return h2CliCoordLoop(h2clistateWithCtlPending(cs, hp.fxMax(0n, al_wrap((h2clistateCtlPending(cs) - 1n)))));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2CliClose")) {
      const replyTo = __xar_msg.replyTo;
      monitor(writer);
      send(writer, h2wgoawayandclose(0n, 0n, "client close", null));
      const closedOk = (() => {
        const __xar_msg_2 = recvTimeout(2000n); // recv-match
        if (__xar_msg_2 === null) {
          return null;
        } else {
          const __xar_m = __xar_msg_2[1];
          if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
            const p = head(tail(__xar_m));
            if (al_equal(p, writer)) {
              return true;
            }
          }
          return null;
        }
      })();
      cliWakeReader(cs);
      cliFailEverything(cs, H2Err("client closed"));
      send(replyTo, H2CloseAns(cself, closedOk));
      return sym("closed");
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2CliInEof")) {
      send(writer, h2wstop(null));
      cliWakeReader(cs);
      cliFailEverything(cs, H2Err("connection closed"));
      return sym("eof");
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2CliInErr")) {
      const code = __xar_msg.code;
      const detail = __xar_msg.detail;
      send(writer, h2wgoawayandclose(0n, code, detail, null));
      cliWakeReader(cs);
      cliFailEverything(cs, H2Err(detail));
      return sym("proto-err");
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H2CliInFrame")) {
      const frame = __xar_msg.frame;
      const __xar_t18_tmp933 = cliOnFrame(cs, frame);
      if ((__xar_t18_tmp933 === null)) {
        return sym("closed");
      } else {
        const r = __xar_t18_tmp933;
        return h2CliCoordLoop(cliGrantCredit(r));
      }
    }
    return null;
  }

  /**
   * Establish an HTTP/2 client connection over a transport with an explicit response body bound;
   * the coordinator owns its writer (to receive stream lifecycle events) and reader.
   */
  /** @caps (!io !actors) */
  export function acrH2ConnectTransportOpts(tr: H2Transport, authority: string, scheme: string, maxBody: bigint): H2Client | null {
    const initWire = (acrH2Preface() + acrH2FrameSettings([cons(2n, 0n), cons(4n, 65535n), cons(5n, 16384n), cons(6n, acrH2MaxHeaderList())]));
    const ok = transportWriteAll(tr, initWire, 10000n);
    if ((!al_truthy(ok))) {
      transportClose(tr, 5000n);
      return null;
    } else {
      const coord = spawn(
        (() => {
          const cself = self();
          const writer = spawn(
            (() => {
              return h2WriterLoop(makeH2wstate(
                tr,
                acrH2HpackNew(4096n),
                65535n,
                65535n,
                16384n,
                new Map(),
                null,
                null,
                null,
                cself,
                outbufNew(),
                null
              ));
            }),
            null
          );
          const reader: Pid<H2readermsg> = spawn(
            (() => {
              transportWatch(tr);
              return h2CliReaderLoop(tr, "", 0n, 16384n, cself, acrH2ReaderWindow());
            }),
            null
          );
          return h2CliCoordLoop(makeH2clistate(
            writer,
            reader,
            authority,
            scheme,
            1n,
            0n,
            acrH2HpackNew(4096n),
            new Map(),
            null,
            new Map(),
            0n,
            0n,
            null,
            null,
            65535n,
            0n,
            65535n,
            16384n,
            4096n,
            2147483647n,
            null,
            null,
            maxBody,
            0n,
            0n,
            0n
          ));
        }),
        null
      );
      return makeH2client(coord, authority, scheme);
    }
  }

  /** Establish an HTTP/2 client connection over an existing pluggable H2Transport (h2c or TLS ALPN h2). */
  /** @caps (!io !actors) */
  export function acrH2ConnectTransport(tr: H2Transport, authority: string, scheme: string): H2Client | null {
    return acrH2ConnectTransportOpts(tr, authority, scheme, acrH2DefaultMaxBody());
  }

  /** Connect a cleartext HTTP/2 (h2c) client to host:port with an explicit response body bound. */
  /** @caps (!io !actors) */
  export function acrH2ConnectOpts(host: string, port: bigint, maxBody: bigint): H2Client | null {
    const __xar_t18_tmp933 = net.acrTcpConnectOpt(host, port, 10000n);
    if ((__xar_t18_tmp933 === null)) {
      return null;
    } else {
      const fd = __xar_t18_tmp933;
      return acrH2ConnectTransportOpts(acrH2TcpTransport(fd), (host + ":" + al_str(port)), "http", maxBody);
    }
  }

  /** Connect a cleartext HTTP/2 (h2c) client to host:port over ACR non-blocking TCP. */
  /** @caps (!io !actors) */
  export function acrH2Connect(host: string, port: bigint): H2Client | null {
    return acrH2ConnectOpts(host, port, acrH2DefaultMaxBody());
  }

  /** Emit one liveness-sliced coordinator await helper (zero leaked monitors, drains final reply on exit). */
  // macro
  export function defH2CoordAwait(name: unknown, extraParams: unknown, extraArgs: unknown, retTy: unknown, pat: unknown, guard: unknown, okExpr: unknown, deadExpr: unknown, tmoExpr: unknown): unknown {
    return [sym("def-"), name, [[sym("coord"), [sym("pid"), sym("h2clientcmd")]], ...extraParams, [sym("slice"), sym("i64")], [sym("rem"), sym("i64")]], sym("->"), retTy, sym("!actors"), [sym("let*"), [[sym("w"), [sym("cond"), [[sym("fx<="), sym("rem"), 0n], 0n], [[sym("fx<"), sym("rem"), sym("slice")], sym("rem")], [true, sym("slice")]]], [sym("got"), [sym("recv-match"), [pat, sym(":when"), guard, [sym("cons"), true, okExpr]], [[sym(":after"), sym("w")], [sym("cons"), null, tmoExpr]]]]], [sym("cond"), [[sym("car"), sym("got")], [sym("cdr"), sym("got")]], [[sym("fx<="), [sym("fx-"), sym("rem"), sym("w")], 0n], tmoExpr], [[sym("__acr_rt_pid_alive"), sym("coord")], [name, sym("coord"), ...extraArgs, [sym("if"), [sym("fx<"), sym("slice"), 250n], [sym("fx*"), sym("slice"), 2n], 500n], [sym("fx-"), sym("rem"), sym("w")]]], [true, [sym("recv-match"), [pat, sym(":when"), guard, okExpr], [[sym(":after"), 0n], deadExpr]]]]]];
  }

  defH2CoordAwait(h2AwaitStarted, null, null, i64, H2StreamStarted(from, s), al_equal(from, coord), s, -1n, -1n);

  defH2CoordAwait(h2AwaitDone, sid(i64)(), sid(), h2result, H2StreamDone(from, rsid, res), (al_equal(from, coord) && al_bool((rsid === sid))), res, H2Err("connection closed"), H2Err("request timeout"));

  defH2CoordAwait(h2AwaitReset, null, null, bool, H2ResetAns(from, ok), al_equal(from, coord), ok, null, null);

  defH2CoordAwait(h2AwaitPingTok, null, null, i64, H2PingStarted(from, tk), al_equal(from, coord), tk, -1n, -1n);

  defH2CoordAwait(h2AwaitPingAns, tok(i64)(), tok(), P(str), H2PingAns(from, tk, ans), (al_equal(from, coord) && al_bool((tk === tok))), ans, null, null);

  /** Start an asynchronous HTTP/2 request on client, returning its H2StreamHandle (sid -1 if closed/timeout). */
  /** @caps !actors */
  export function acrH2RequestAsync(client: H2Client, method: string, path: string, headers: ReadonlyMap<string, string>, body: string): H2StreamHandle {
    return acrH2RequestAsyncWithin(client, method, path, headers, body, 10000n);
  }

  /** acr-h2-request-async waiting at most admit-ms for the stream ID; fast-fails immediately when coord is dead. */
  /** @caps !actors */
  export function acrH2RequestAsyncWithin(client: H2Client, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, admitMs: bigint): H2StreamHandle {
    const coord = h2clientCoord(client);
    if ((!al_truthy(__acr_rt_pid_alive(coord)))) {
      return makeH2streamhandle(-1n, coord);
    } else {
      send(coord, H2CliReq(self(), method, path, headers, body));
      return makeH2streamhandle(h2AwaitStarted(coord, 25n, hp.fxMax(admitMs, 0n)), coord);
    }
  }

  /** Wait up to timeout-ms for an asynchronous HTTP/2 stream handle to complete, fast-failing if coord dies. */
  /** @caps !actors */
  export function acrH2Await(handle: H2StreamHandle, timeoutMs: bigint): H2Result {
    const sid = h2streamhandleStreamId(handle);
    const coord = h2streamhandleCoord(handle);
    if ((sid < 0n)) {
      return H2Err("stream failed to start");
    } else if ((!al_truthy(__acr_rt_pid_alive(coord)))) {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return H2Err("connection closed");
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2StreamDone")) {
          const from = __xar_m.from;
          const rsid = __xar_m.sid;
          const res = __xar_m.res;
          if ((al_equal(from, coord) && (rsid === sid))) {
            return res;
          }
        }
        return null;
      }
    } else {
      return h2AwaitDone(coord, sid, 25n, hp.fxMax(timeoutMs, 0n));
    }
  }

  /** Perform a synchronous request with a deadline; on timeout the stream is cancelled (RST_STREAM CANCEL or dequeued). */
  /** @caps !actors */
  export function acrH2RequestTimeout(client: H2Client, method: string, path: string, headers: ReadonlyMap<string, string>, body: string, timeoutMs: bigint): H2Result {
    const h = acrH2RequestAsync(client, method, path, headers, body);
    const r = acrH2Await(h, timeoutMs);
    const __xar_m = r;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2Err")) {
      const d = __xar_m.detail;
      if ((al_equal(d, "request timeout") && (h2streamhandleStreamId(h) >= 0n))) {
        send(h2streamhandleCoord(h), H2CliCancel(h2streamhandleStreamId(h)));
      }
      return r;
    }
    return r;
  }

  /** Perform a synchronous HTTP/2 request on client (30 s deadline) and return its H2Result. */
  /** @caps !actors */
  export function acrH2Request(client: H2Client, method: string, path: string, headers: ReadonlyMap<string, string>, body: string): H2Result {
    return acrH2RequestTimeout(client, method, path, headers, body, 30000n);
  }

  /** Cancel an active or queued client stream (RST_STREAM err-code); fast-fails immediately if coord is dead. */
  /** @caps !actors */
  export function acrH2ResetStream(client: H2Client, streamId: bigint, errCode: bigint): boolean {
    const coord = h2clientCoord(client);
    if ((!al_truthy(__acr_rt_pid_alive(coord)))) {
      return null;
    } else {
      send(coord, H2CliReset(self(), streamId, errCode));
      return h2AwaitReset(coord, 25n, 5000n);
    }
  }

  /** Cancel a client stream like acr-h2-reset-stream with CANCEL (8) without waiting for an answer. */
  /** @caps !actors */
  export function acrH2CancelStream(client: H2Client, streamId: bigint): boolean {
    send(h2clientCoord(client), H2CliCancel(streamId));
    return true;
  }

  /** Send an HTTP/2 PING with an 8-byte opaque payload and wait up to timeout-ms for its ACK; fast-fails if coord died. */
  /** @caps !actors */
  export function acrH2Ping(client: H2Client, opaque8: string, timeoutMs: bigint): string | null {
    const coord = h2clientCoord(client);
    if (((!(al_len(opaque8) === 8n)) || (!al_truthy(__acr_rt_pid_alive(coord))))) {
      return null;
    } else {
      send(coord, H2CliPing(self(), opaque8));
      const tok = h2AwaitPingTok(coord, 25n, 5000n);
      if ((tok < 0n)) {
        return null;
      } else {
        const ans = h2AwaitPingAns(coord, tok, 25n, hp.fxMax(timeoutMs, 0n));
        if ((ans === null)) {
          send(coord, H2CliPingCancel(tok));
          return null;
        } else {
          return ans;
        }
      }
    }
  }

  /** Gracefully close an HTTP/2 client connection by sending GOAWAY(NO_ERROR) and closing transport. */
  /** @caps !actors */
  export function acrH2Close(client: H2Client): boolean {
    const me = self();
    const coord = h2clientCoord(client);
    if ((!al_truthy(__acr_rt_pid_alive(coord)))) {
      return null;
    } else {
      monitor(coord);
      send(coord, H2CliClose(me));
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2CloseAns")) {
          const from = __xar_m.from;
          const ok = __xar_m.ok;
          if (al_equal(from, coord)) {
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
            return ok;
          }
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, coord)) {
            return null;
          }
        }
        return null;
      }
    }
  }

}

