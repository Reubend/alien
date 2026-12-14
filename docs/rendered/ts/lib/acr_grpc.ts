// [Alien pure view (ts) | 232 fns, 26 structs | 134 effectful]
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

import * as h2 from "./acr_h2";

import * as tls from "./acr_tls";

import * as pb from "./acr_proto";

import * as sup from "./acr_supervisor";

import * as result from "./result";

import * as gc from "./acr_grpc_codec";

import * as gt from "./acr_grpc_tls";

import * as gs from "./acr_grpc_stream";

export namespace acr_grpc {
  // export: grpc-ok, grpc-cancelled, grpc-unknown, grpc-invalid-argument, grpc-deadline-exceeded, grpc-not-found, grpc-already-exists, grpc-permission-denied, grpc-resource-exhausted, grpc-failed-precondition, grpc-aborted, grpc-out-of-range, grpc-unimplemented, grpc-internal, grpc-unavailable, grpc-data-loss, grpc-unauthenticated, grpc-status-name, grpc-code, grpctlsctl, grpctlskeyupdate, grpctlslink, make-grpctlslink, grpctlslink-transport, grpctlslink-ctl, grpctlslink-cipher, grpctlslink-alpn, grpctlslink-peer-cert, grpcreply, make-grpcreply, grpcreply-payload, grpcreply-status, grpcreply-message, grpcreply-trailers, grpcstatus, make-grpcstatus, grpcstatus-status, grpcstatus-message, grpcstatus-trailers, grpcunaryfn, grpcstreamfn, grpcemitter, grpc-emit, grpcroutes, make-grpcroutes, grpcroutes-unary, grpcroutes-stream, grpcunaryfnof, grpcstreamfnof, grpcroutesof, make-grpcroutesof, grpcroutesof-unary, grpcroutesof-stream, grpcroutesof-client-stream, grpcroutesof-bidi, grpcunarym, make-grpcunarym, grpcunarym-f, grpcstreamm, make-grpcstreamm, grpcstreamm-f, grpcstream, grpcstream-sid, grpc-stream-recv, grpc-stream-recv-timeout, grpc-stream-send, grpcclientstreamfn, grpcclientstreamfnof, grpcclientstreamm, make-grpcclientstreamm, grpcclientstreamm-f, grpcbidifn, grpcbidifnof, grpcbidim, make-grpcbidim, grpcbidim-f, grpccallinfo, make-grpccallinfo, grpccallinfo-path, grpccallinfo-metadata, grpccallinfo-deadline-ns, grpccallinfo-kind, grpcinterceptres, grpcinterceptallow, grpcinterceptdeny, grpcinterceptorof, grpcinterceptorm, make-grpcinterceptorm, grpcinterceptorm-f, grpcpostinterceptorof, grpcpostinterceptorm, make-grpcpostinterceptorm, grpcpostinterceptorm-f, grpc-route-client-stream, grpc-route-bidi, grpc-with-interceptor, grpc-with-post-interceptor, grpcrecvitem, grpcrecvmsg, grpcrecveof, grpcrecverr, grpcstreamconn, grpcstreamconn-transport, grpcstreamconn-ctl, grpcstreamconn-authority, grpcstreamconn-cipher, grpcstreamconn-alpn, grpcstreamconn-peer-cert, grpcclientstream, grpcclientstream-sid, grpc-stream-connect, grpc-stream-connect-opts, grpc-stream-connect-tls, grpc-stream-connect-tls-opts, grpc-open-bidi, grpc-open-client-stream, grpc-client-send, grpc-client-close-send, grpc-client-recv, grpc-client-recv-timeout, grpc-client-cancel, grpc-client-finish, grpc-stream-rekey, grpc-stream-close, grpcresponse, make-grpcresponse, grpcresponse-status, grpcresponse-message, grpcresponse-payload, grpcresponse-headers, grpcresponse-trailers, grpcstreamresponse, make-grpcstreamresponse, grpcstreamresponse-status, grpcstreamresponse-message, grpcstreamresponse-messages, grpcstreamresponse-headers, grpcstreamresponse-trailers, grpcserveropts, make-grpcserveropts, grpcserveropts-max-recv, grpcserveropts-max-send, grpcserveropts-max-streams, grpcserveropts-max-handler-ms, grpcserveropts-acceptors, grpcserveropts-handshake-ms, grpcserveropts-idle-ms, grpc-max-message, grpcclient, grpcclient-h2, grpcclient-transport, grpcclient-ctl, grpcclient-authority, grpcclient-cipher, grpcclient-alpn, grpcclient-peer-cert, grpcserver, grpcserver-port, grpc-reply-full, grpc-ok, grpc-error, grpc-status-ok, grpc-status-error, grpc-new-routes, grpc-route-unary, grpc-route-stream, grpc-default-server-opts, grpc-pct-encode, grpc-pct-decode, grpc-base64-encode, grpc-base64-decode, grpc-binary-metadata-values, grpc-parse-timeout, grpc-format-timeout, grpc-http-status-to-code, grpc-h2-tls-transport, grpc-h2-start-tls, grpc-h2-connect-tls, grpc-h2-tls-rekey, grpc-server-start, grpc-server-start-opts, grpc-server-start-tls, grpc-server-start-tls-opts, gsmsg, gsdispatchof, grpc-dispatch-unary, grpc-dispatch-stream, grpc-server-start-dispatch-opts, grpc-server-start-dispatch-tls-opts, grpc-server-port, grpc-server-stop, grpc-connect, grpc-connect-tls, grpc-call, grpc-call-stream, grpc-call-raw, grpc-rekey, grpc-close

  /** gRPC status 0: the call completed successfully. */
  export function grpcOk(): bigint {
    return 0n;
  }

  /** gRPC status 1: the call was cancelled (typically by the caller). */
  export function grpcCancelled(): bigint {
    return 1n;
  }

  /** gRPC status 2: unknown error (also used for unmapped HTTP statuses and crashed handlers). */
  export function grpcUnknown(): bigint {
    return 2n;
  }

  /** gRPC status 3: the client supplied an invalid argument. */
  export function grpcInvalidArgument(): bigint {
    return 3n;
  }

  /** gRPC status 4: the deadline expired before the call completed. */
  export function grpcDeadlineExceeded(): bigint {
    return 4n;
  }

  /** gRPC status 5: a requested entity was not found. */
  export function grpcNotFound(): bigint {
    return 5n;
  }

  /** gRPC status 6: the entity the client tried to create already exists. */
  export function grpcAlreadyExists(): bigint {
    return 6n;
  }

  /** gRPC status 7: the caller lacks permission for the operation. */
  export function grpcPermissionDenied(): bigint {
    return 7n;
  }

  /** gRPC status 8: a resource (such as the message size bound) was exhausted. */
  export function grpcResourceExhausted(): bigint {
    return 8n;
  }

  /** gRPC status 9: the system is not in a state required for the operation. */
  export function grpcFailedPrecondition(): bigint {
    return 9n;
  }

  /** gRPC status 10: the operation was aborted (concurrency conflict). */
  export function grpcAborted(): bigint {
    return 10n;
  }

  /** gRPC status 11: the operation was attempted past the valid range. */
  export function grpcOutOfRange(): bigint {
    return 11n;
  }

  /** gRPC status 12: the method is not implemented or not registered. */
  export function grpcUnimplemented(): bigint {
    return 12n;
  }

  /** gRPC status 13: an internal invariant (including wire framing) was broken. */
  export function grpcInternal(): bigint {
    return 13n;
  }

  /** gRPC status 14: the service is unavailable (transport failure, refused stream, GOAWAY). */
  export function grpcUnavailable(): bigint {
    return 14n;
  }

  /** gRPC status 15: unrecoverable data loss or corruption. */
  export function grpcDataLoss(): bigint {
    return 15n;
  }

  /** gRPC status 16: the request lacks valid authentication credentials. */
  export function grpcUnauthenticated(): bigint {
    return 16n;
  }

  /** Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16. */
  export function grpcStatusName(code: bigint): string {
    return gs.grpcStatusNameImpl(code);
  }

  /** Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown. */
  export function grpcCode(name: string): bigint {
    return gs.grpcCodeImpl(name);
  }

  /** Control messages accepted by a TLS transport writer actor (defined in lib/acr_grpc_tls.aln). */
  export type GrpcTlsCtl = gt.Grpctlsctl;

  /** Ask a TLS transport writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys). */
  export function grpctlskeyupdate(requestPeer: boolean): GrpcTlsCtl {
    return gt.grpctlskeyupdate(requestPeer);
  }

  /** Established TLS 1.3 ALPN h2 link (defined in lib/acr_grpc_stream.aln). */
  export type GrpcTlsLink = gs.Grpctlslink;

  /** Construct a GrpcTlsLink (re-export wrapper). */
  export function makeGrpctlslink(tr: h2.H2transport, ctl: Pid<GrpcTlsCtl>, cipher: bigint, alpn: string, pc: string): GrpcTlsLink {
    return gs.makeGrpctlslink(tr, ctl, cipher, alpn, pc);
  }

  /** Transport of a GrpcTlsLink. */
  export function grpctlslinkTransport(l: GrpcTlsLink): h2.H2transport {
    return gs.grpctlslinkTransport(l);
  }

  /** Control pid of a GrpcTlsLink. */
  export function grpctlslinkCtl(l: GrpcTlsLink): Pid<GrpcTlsCtl> {
    return gs.grpctlslinkCtl(l);
  }

  /** Negotiated TLS cipher suite of a GrpcTlsLink. */
  export function grpctlslinkCipher(l: GrpcTlsLink): bigint {
    return gs.grpctlslinkCipher(l);
  }

  /** Negotiated ALPN protocol of a GrpcTlsLink. */
  export function grpctlslinkAlpn(l: GrpcTlsLink): string {
    return gs.grpctlslinkAlpn(l);
  }

  /** Peer DER certificate of a GrpcTlsLink. */
  export function grpctlslinkPeerCert(l: GrpcTlsLink): string {
    return gs.grpctlslinkPeerCert(l);
  }

  /** Incremental receive item for server/client gRPC streams (defined in lib/acr_grpc_stream.aln). */
  export type GrpcRecvItem = gs.Grpcrecvitem;

  /** Construct a received message item. */
  export function grpcrecvmsg(payload: string): GrpcRecvItem {
    return gs.grpcrecvmsg(payload);
  }

  /** Construct an end-of-stream item. */
  export function grpcrecveof(): GrpcRecvItem {
    return gs.grpcrecveof();
  }

  /** Construct a stream receive error item. */
  export function grpcrecverr(code: bigint, detail: string): GrpcRecvItem {
    return gs.grpcrecverr(code, detail);
  }

  /** Multiplexed streaming gRPC client connection (defined in lib/acr_grpc_stream.aln). */
  export type GrpcStreamConn = gs.Grpcstreamconn;

  /** Open client/bidi stream handle on a GrpcStreamConn. */
  export type GrpcClientStream = gs.Grpcclientstream;

  /** Transport of a GrpcStreamConn. */
  export function grpcstreamconnTransport(c: GrpcStreamConn): h2.H2transport {
    return gs.grpcstreamconnTransport(c);
  }

  /** TLS control handle of a GrpcStreamConn. */
  export function grpcstreamconnCtl(c: GrpcStreamConn): Pid<GrpcTlsCtl> | null {
    return gs.grpcstreamconnCtl(c);
  }

  /** Authority string of a GrpcStreamConn. */
  export function grpcstreamconnAuthority(c: GrpcStreamConn): string {
    return gs.grpcstreamconnAuthority(c);
  }

  /** Negotiated TLS cipher of a GrpcStreamConn. */
  export function grpcstreamconnCipher(c: GrpcStreamConn): bigint {
    return gs.grpcstreamconnCipher(c);
  }

  /** Negotiated ALPN protocol of a GrpcStreamConn. */
  export function grpcstreamconnAlpn(c: GrpcStreamConn): string {
    return gs.grpcstreamconnAlpn(c);
  }

  /** Peer DER certificate of a GrpcStreamConn. */
  export function grpcstreamconnPeerCert(c: GrpcStreamConn): string {
    return gs.grpcstreamconnPeerCert(c);
  }

  /** HTTP/2 stream ID of an open GrpcClientStream. */
  export function grpcclientstreamSid(cs: GrpcClientStream): bigint {
    return gs.grpcclientstreamSid(cs);
  }

  /**
   * Unary handler result: response message bytes (sent only when status is GRPC-OK), status code,
   * status message, and custom trailing metadata.
   */
  export interface GrpcReply {
    readonly payload: string;
    readonly status: bigint;
    readonly message: string;
    readonly trailers: ReadonlyMap<string, string>;
  }

  /** Final status of a server-streaming handler (its messages were already sent by emit). */
  export interface GrpcStatus {
    readonly status: bigint;
    readonly message: string;
    readonly trailers: ReadonlyMap<string, string>;
  }

  /** Unary method implementation: (request bytes, metadata) -> GrpcReply, publishing its own effects !e. */
  export type GrpcUnaryFnOf = ((a0: string, a1: ReadonlyMap<string, string>) => GrpcReply);

  /** Unary handler at the default ACR handler effects, for callers naming the type without an !e. */
  export type GrpcUnaryFn = GrpcUnaryFnOf;

  /** One registered unary method; the nominal wrapper keeps route maps free of raw callback containers. */
  export interface GrpcUnaryM {
    readonly f: GrpcUnaryFnOf;
  }

  /** Handle given to a server-streaming handler for sending response messages with grpc-emit. */
  export interface GrpcEmitter {
    readonly coord: Pid<GsMsg>;
    readonly sid: bigint;
    readonly me: Pid<GsAck>;
  }

  /** Server-streaming method implementation: (request, metadata, emitter) -> GrpcStatus, effects !e. */
  export type GrpcStreamFnOf = ((a0: string, a1: ReadonlyMap<string, string>, a2: GrpcEmitter) => GrpcStatus);

  /** Server-streaming handler at the default ACR handler effects. */
  export type GrpcStreamFn = GrpcStreamFnOf;

  /** One registered server-streaming method, wrapped like GrpcUnaryM. */
  export interface GrpcStreamM {
    readonly f: GrpcStreamFnOf;
  }

  /** Handle given to a client-streaming or bidirectional handler for incremental recv and optional send. */
  export interface GrpcStream {
    readonly coord: Pid<GsMsg>;
    readonly sid: bigint;
    readonly canSend: boolean;
  }

  /** Client-streaming method implementation: (metadata, stream) -> GrpcReply, effects !e. */
  export type GrpcClientStreamFnOf = ((a0: ReadonlyMap<string, string>, a1: GrpcStream) => GrpcReply);

  /** Client-streaming handler at the default ACR handler effects. */
  export type GrpcClientStreamFn = GrpcClientStreamFnOf;

  /** One registered client-streaming method wrapper. */
  export interface GrpcClientStreamM {
    readonly f: GrpcClientStreamFnOf;
  }

  /** Bidirectional streaming method implementation: (metadata, stream) -> GrpcStatus, effects !e. */
  export type GrpcBidiFnOf = ((a0: ReadonlyMap<string, string>, a1: GrpcStream) => GrpcStatus);

  /** Bidirectional streaming handler at the default ACR handler effects. */
  export type GrpcBidiFn = GrpcBidiFnOf;

  /** One registered bidirectional streaming method wrapper. */
  export interface GrpcBidiM {
    readonly f: GrpcBidiFnOf;
  }

  /**
   * Call context passed to server interceptors: method path, decoded metadata, monotonic deadline ns (0 = none),
   * and RPC kind ('unary, 'server-stream, 'client-stream, 'bidi).
   */
  export interface GrpcCallInfo {
    readonly path: string;
    readonly metadata: ReadonlyMap<string, string>;
    readonly deadlineNs: bigint;
    readonly kind: string;
  }

  /** Result of a pre-call server interceptor: allow with updated metadata or reject immediately with status. */
  export type GrpcInterceptRes = { tag: "GrpcInterceptAllow"; md: ReadonlyMap<string, string> } | { tag: "GrpcInterceptDeny"; status: bigint; message: string; trailers: ReadonlyMap<string, string> };
  export function GrpcInterceptAllow(md: ReadonlyMap<string, string>): GrpcInterceptRes { return { tag: "GrpcInterceptAllow", md }; }
  export function GrpcInterceptDeny(status: bigint, message: string, trailers: ReadonlyMap<string, string>): GrpcInterceptRes { return { tag: "GrpcInterceptDeny", status, message, trailers }; }

  /** Pre-call server interceptor function with covariant effect variable !e. */
  export type GrpcInterceptorOf = ((a0: GrpcCallInfo) => GrpcInterceptRes);

  /** Nominal wrapper for one pre-call interceptor. */
  export interface GrpcInterceptorM {
    readonly f: GrpcInterceptorOf;
  }

  /** Post-call server interceptor receiving (info, status, message, trailers) and returning updated trailers. */
  export type GrpcPostInterceptorOf = ((a0: GrpcCallInfo, a1: bigint, a2: string, a3: ReadonlyMap<string, string>) => ReadonlyMap<string, string>);

  /** Nominal wrapper for one post-call interceptor. */
  export interface GrpcPostInterceptorM {
    readonly f: GrpcPostInterceptorOf;
  }

  /**
   * Route tables keyed by "/<service>/<method>" plus ordered pre/post interceptor chains; covariant !e
   * publishes every handler and interceptor capability statically.
   */
  export interface GrpcRoutesOf {
    readonly unary: ReadonlyMap<string, GrpcUnaryM>;
    readonly stream: ReadonlyMap<string, GrpcStreamM>;
    readonly clientStream: ReadonlyMap<string, GrpcClientStreamM>;
    readonly bidi: ReadonlyMap<string, GrpcBidiM>;
    readonly interceptors: readonly GrpcInterceptorM[];
    readonly postInterceptors: readonly GrpcPostInterceptorM[];
  }

  /** Route table at the default ACR handler effects. */
  export type GrpcRoutes = GrpcRoutesOf;

  /** Outcome of a unary call (defined in lib/acr_grpc_stream.aln). */
  export type GrpcResponse = gs.Grpcresponse;

  /** Construct a GrpcResponse. */
  export function makeGrpcresponse(status: bigint, msg: string, payload: string, hdrs: ReadonlyMap<string, string>, trl: ReadonlyMap<string, string>): GrpcResponse {
    return gs.makeGrpcresponse(status, msg, payload, hdrs, trl);
  }

  /** Status code of a GrpcResponse. */
  export function grpcresponseStatus(r: GrpcResponse): bigint {
    return gs.grpcresponseStatus(r);
  }

  /** Decoded status message of a GrpcResponse. */
  export function grpcresponseMessage(r: GrpcResponse): string {
    return gs.grpcresponseMessage(r);
  }

  /** Payload bytes of a GrpcResponse. */
  export function grpcresponsePayload(r: GrpcResponse): string {
    return gs.grpcresponsePayload(r);
  }

  /** Response headers of a GrpcResponse. */
  export function grpcresponseHeaders(r: GrpcResponse): ReadonlyMap<string, string> {
    return gs.grpcresponseHeaders(r);
  }

  /** Response trailers of a GrpcResponse. */
  export function grpcresponseTrailers(r: GrpcResponse): ReadonlyMap<string, string> {
    return gs.grpcresponseTrailers(r);
  }

  /** Outcome of a streaming call (defined in lib/acr_grpc_stream.aln). */
  export type GrpcStreamResponse = gs.Grpcstreamresponse;

  /** Construct a GrpcStreamResponse. */
  export function makeGrpcstreamresponse(status: bigint, msg: string, msgs: readonly string[], hdrs: ReadonlyMap<string, string>, trl: ReadonlyMap<string, string>): GrpcStreamResponse {
    return gs.makeGrpcstreamresponse(status, msg, msgs, hdrs, trl);
  }

  /** Status code of a GrpcStreamResponse. */
  export function grpcstreamresponseStatus(r: GrpcStreamResponse): bigint {
    return gs.grpcstreamresponseStatus(r);
  }

  /** Decoded status message of a GrpcStreamResponse. */
  export function grpcstreamresponseMessage(r: GrpcStreamResponse): string {
    return gs.grpcstreamresponseMessage(r);
  }

  /** Received message payloads of a GrpcStreamResponse. */
  export function grpcstreamresponseMessages(r: GrpcStreamResponse): readonly string[] {
    return gs.grpcstreamresponseMessages(r);
  }

  /** Response headers of a GrpcStreamResponse. */
  export function grpcstreamresponseHeaders(r: GrpcStreamResponse): ReadonlyMap<string, string> {
    return gs.grpcstreamresponseHeaders(r);
  }

  /** Response trailers of a GrpcStreamResponse. */
  export function grpcstreamresponseTrailers(r: GrpcStreamResponse): ReadonlyMap<string, string> {
    return gs.grpcstreamresponseTrailers(r);
  }

  /**
   * Server bounds: message sizes (clamped to the 16 MiB framing limit), streams per connection, RPC
   * lifetime (0 = only grpc-timeout), acceptors (compatibility only), handshake timeout, and the idle
   * budget after which a connection with no progress is closed with GOAWAY. 256 connections per server.
   */
  export interface GrpcServerOpts {
    readonly maxRecv: bigint;
    readonly maxSend: bigint;
    readonly maxStreams: bigint;
    readonly maxHandlerMs: bigint;
    readonly acceptors: bigint;
    readonly handshakeMs: bigint;
    readonly idleMs: bigint;
  }

  /** Connected gRPC client handle (defined in lib/acr_grpc_stream.aln). */
  export type GrpcClient = gs.Grpcclient;

  /** Underlying H2Client of a GrpcClient. */
  export function grpcclientH2(c: GrpcClient): h2.H2client {
    return gs.grpcclientH2(c);
  }

  /** Underlying H2Transport of a GrpcClient. */
  export function grpcclientTransport(c: GrpcClient): h2.H2transport {
    return gs.grpcclientTransport(c);
  }

  /** TLS control handle of a GrpcClient. */
  export function grpcclientCtl(c: GrpcClient): Pid<GrpcTlsCtl> | null {
    return gs.grpcclientCtl(c);
  }

  /** Authority string of a GrpcClient. */
  export function grpcclientAuthority(c: GrpcClient): string {
    return gs.grpcclientAuthority(c);
  }

  /** Negotiated TLS cipher of a GrpcClient. */
  export function grpcclientCipher(c: GrpcClient): bigint {
    return gs.grpcclientCipher(c);
  }

  /** Negotiated ALPN protocol of a GrpcClient. */
  export function grpcclientAlpn(c: GrpcClient): string {
    return gs.grpcclientAlpn(c);
  }

  /** Peer DER certificate of a GrpcClient. */
  export function grpcclientPeerCert(c: GrpcClient): string {
    return gs.grpcclientPeerCert(c);
  }

  /** Running gRPC server handle. */
  export interface GrpcServer {
    readonly lfd: bigint;
    readonly port: bigint;
    readonly mgr: Pid<gs.Gsmgrmsg>;
  }

  /**
   * Messages to a pooled handler watcher: run stream sid in a fresh handler actor, or cancel stream sid (0 stops
   * the watcher; a stale id is ignored).
   */
  export type GsWatchMsg = { tag: "GsWatchRun"; sid: bigint; path: string; req: string; md: ReadonlyMap<string, string>; deadline: bigint } | { tag: "GsWatchCancel"; sid: bigint };
  export function GsWatchRun(sid: bigint, path: string, req: string, md: ReadonlyMap<string, string>, deadline: bigint): GsWatchMsg { return { tag: "GsWatchRun", sid, path, req, md, deadline }; }
  export function GsWatchCancel(sid: bigint): GsWatchMsg { return { tag: "GsWatchCancel", sid }; }

  /**
   * Messages handled by a server connection coordinator: frames and end-of-input from its reader,
   * streamed messages, client-stream pulls and final statuses from handler actors, idle reports, and stop.
   */
  export type GsMsg = { tag: "GsInFrame"; frame: h2.H2frame; atNs: bigint } | { tag: "GsInEnd"; code: bigint; detail: string } | { tag: "GsEmit"; sid: bigint; data: string; replyTo: Pid<GsAck>; token: bigint } | { tag: "GsEmitCancel"; sid: bigint; token: bigint } | { tag: "GsPull"; sid: bigint; replyTo: Pid<GsAck>; token: bigint } | { tag: "GsPullCancel"; sid: bigint; token: bigint } | { tag: "GsFinish"; sid: bigint; status: bigint; message: string; payload: string; unary: boolean; trailers: ReadonlyMap<string, string> } | { tag: "GsWatchIdle"; w: Pid<GsWatchMsg> } | { tag: "GsStop" };
  export function GsInFrame(frame: h2.H2frame, atNs: bigint): GsMsg { return { tag: "GsInFrame", frame, atNs }; }
  export function GsInEnd(code: bigint, detail: string): GsMsg { return { tag: "GsInEnd", code, detail }; }
  export function GsEmit(sid: bigint, data: string, replyTo: Pid<GsAck>, token: bigint): GsMsg { return { tag: "GsEmit", sid, data, replyTo, token }; }
  export function GsEmitCancel(sid: bigint, token: bigint): GsMsg { return { tag: "GsEmitCancel", sid, token }; }
  export function GsPull(sid: bigint, replyTo: Pid<GsAck>, token: bigint): GsMsg { return { tag: "GsPull", sid, replyTo, token }; }
  export function GsPullCancel(sid: bigint, token: bigint): GsMsg { return { tag: "GsPullCancel", sid, token }; }
  export function GsFinish(sid: bigint, status: bigint, message: string, payload: string, unary: boolean, trailers: ReadonlyMap<string, string>): GsMsg { return { tag: "GsFinish", sid, status, message, payload, unary, trailers }; }
  export function GsWatchIdle(w: Pid<GsWatchMsg>): GsMsg { return { tag: "GsWatchIdle", w }; }
  export function GsStop(): GsMsg { return { tag: "GsStop" }; }

  /** Acknowledgements to streaming handler emit and pull operations. */
  export type GsAck = { tag: "GsAckOk"; token: bigint; ok: boolean } | { tag: "GsPullRes"; token: bigint; item: GrpcRecvItem };
  export function GsAckOk(token: bigint, ok: boolean): GsAck { return { tag: "GsAckOk", token, ok }; }
  export function GsPullRes(token: bigint, item: GrpcRecvItem): GsAck { return { tag: "GsPullRes", token, item }; }

  /** The coordinator admits just one frame at a time from the reader. */
  export type GsReadAck = { tag: "GsReadNext" };
  export function GsReadNext(): GsReadAck { return { tag: "GsReadNext" }; }

  /** Incremental segmented input, O(1) FIFO message queue, and pull waiter state for one stream. */
  export interface GsInState {
    readonly active: boolean;
    readonly buf: gs.Grpcinput;
    readonly msgs: gs.Msgqueue;
    readonly err: [bigint, string] | null;
    readonly waiter: [Pid<GsAck>, bigint] | null;
  }

  /** Per-stream server state: path, headers, chunks, windows, response queue, trailers, deadline, clen, and input. */
  export interface GsStream {
    readonly path: string;
    readonly headers: ReadonlyMap<string, string>;
    readonly chunks: readonly string[];
    readonly recvBytes: bigint;
    readonly recvWin: bigint;
    readonly unacked: bigint;
    readonly remoteClosed: boolean;
    readonly watcher: Pid<GsWatchMsg> | null;
    readonly sendWin: bigint;
    readonly respStarted: boolean;
    readonly out: readonly string[];
    readonly outOff: bigint;
    readonly outBytes: bigint;
    readonly trailers: readonly [string, string][] | null;
    readonly finished: boolean;
    readonly waiter: [Pid<GsAck>, bigint] | null;
    readonly deadline: bigint;
    readonly rxAt: bigint;
    readonly clen: bigint;
    readonly dataBytes: bigint;
    readonly in_: GsInState;
  }

  /**
   * Dispatch thunk of a running server: starts the method registered at path for one stream, as the entry of that
   * stream's fresh handler actor. Its !e publishes the handler capabilities, so no dispatch here is dynamic. It should
   * end by tail-calling grpc-dispatch-unary or grpc-dispatch-stream: work after the final status still holds an
   * in-flight handler slot, with no stream deadline left to cancel it. A top-level function is spawned directly, so no
   * closure is copied per call.
   */
  export type GsDispatchOf = ((a0: Pid<GsMsg>, a1: bigint, a2: string, a3: string, a4: ReadonlyMap<string, string>) => boolean);

  /**
   * What a running server dispatches through: a caller-supplied thunk or a route table (use-routes
   * selects). Both publish their handlers' effects as the covariant !e, so no call here is dynamic.
   */
  export interface GsDisp {
    readonly thunk: GsDispatchOf;
    readonly routes: GrpcRoutesOf;
    readonly useRoutes: boolean;
  }

  /**
   * Server connection coordinator state threaded through its actor loop; wbuf holds wire bytes (newest
   * first), progress-at the last progress event, activity its count, rx-progress the body bytes since
   * the last unit, and watchers every live handler watcher (cancelled ones included) with the stream it runs (0 once
   * its stream finished); idle holds the watchers that reported their handler gone and may take a new stream.
   */
  export interface GsConn {
    readonly tr: h2.H2transport;
    readonly dec: h2.Hpackctx;
    readonly enc: h2.Hpackctx;
    readonly streams: ReadonlyMap<bigint, GsStream>;
    readonly lastSid: bigint;
    readonly contSid: bigint;
    readonly contChunks: readonly string[];
    readonly contEs: boolean;
    readonly connRecvWin: bigint;
    readonly connUnacked: bigint;
    readonly connSendWin: bigint;
    readonly peerInitWin: bigint;
    readonly peerMaxFrame: bigint;
    readonly gotSettings: boolean;
    readonly goawayIn: boolean;
    readonly wbuf: readonly string[];
    readonly wbytes: bigint;
    readonly routesDispatch: GsDisp;
    readonly routesPaths: ReadonlyMap<string, bigint>;
    readonly opts: GrpcServerOpts;
    readonly peerCert: string;
    readonly prefaceUntil: bigint;
    readonly contAt: bigint;
    readonly progressAt: bigint;
    readonly activity: bigint;
    readonly rxProgress: bigint;
    readonly bufBytes: bigint;
    readonly watchers: ReadonlyMap<Pid<GsWatchMsg>, bigint>;
    readonly idle: readonly Pid<GsWatchMsg>[];
    readonly flood: gc.Gsflood;
  }

  /** Result of applying a SETTINGS payload: err is 0 or an HTTP/2 error code. */
  export interface GsSet {
    readonly err: bigint;
    readonly st: GsConn;
  }

  /** Result of one round-robin DATA drain pass. */
  export interface GsPass {
    readonly st: GsConn;
    readonly progressed: boolean;
  }

  /** Percent-encode a status message for the grpc-message header. */
  export function grpcPctEncode(s: string): string {
    return gc.grpcPctEncode(s);
  }

  /** Decode a percent-encoded grpc-message value. */
  export function grpcPctDecode(s: string): string {
    return gc.grpcPctDecode(s);
  }

  /** Base64-encode binary metadata ("-bin" header values). */
  export function grpcBase64Encode(s: string): string {
    return gc.grpcBase64Encode(s);
  }

  /** Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed. */
  export function grpcBase64Decode(s: string): string | null {
    return gc.grpcBase64Decode(s);
  }

  /** Read all decoded occurrences of a binary metadata key, in wire order. */
  export function grpcBinaryMetadataValues(md: ReadonlyMap<string, string>, k: string): readonly string[] {
    return gc.grpcBinaryMetadataValues(md, k);
  }

  /** Parse a grpc-timeout value into milliseconds; -1 when malformed. */
  export function grpcParseTimeout(s: string): bigint {
    return gc.grpcParseTimeout(s);
  }

  /** Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large). */
  export function grpcFormatTimeout(ms: bigint): string {
    return gc.grpcFormatTimeout(ms);
  }

  /** Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping). */
  export function grpcHttpStatusToCode(status: bigint): bigint {
    return gc.grpcHttpStatusToCode(status);
  }

  /** Build a unary handler reply. */
  export function grpcReplyFull(payload: string, status: bigint, message: string, trailers: ReadonlyMap<string, string>): GrpcReply {
    return makeGrpcreply(payload, status, message, trailers);
  }

  /** Successful unary reply carrying payload and no custom trailers. */
  export function grpcOk(payload: string): GrpcReply {
    return makeGrpcreply(payload, 0n, "", new Map());
  }

  /** Failed unary reply (sent as a trailers-only response). */
  export function grpcError(status: bigint, message: string): GrpcReply {
    return makeGrpcreply("", status, message, new Map());
  }

  /** Successful final status for a server-streaming handler. */
  export function grpcStatusOk(): GrpcStatus {
    return makeGrpcstatus(0n, "", new Map());
  }

  /** Failed final status for a server-streaming handler. */
  export function grpcStatusError(status: bigint, message: string): GrpcStatus {
    return makeGrpcstatus(status, message, new Map());
  }

  /** An empty route table. It is pure, so covariance widens it into whatever effects its methods use. */
  export function grpcNewRoutes(): GrpcRoutesOf {
    const u: ReadonlyMap<string, GrpcUnaryM> = new Map();
    const s: ReadonlyMap<string, GrpcStreamM> = new Map();
    const c: ReadonlyMap<string, GrpcClientStreamM> = new Map();
    const b: ReadonlyMap<string, GrpcBidiM> = new Map();
    return makeGrpcroutesof(u, s, c, b, null, null);
  }

  /** Build a route table from its unary and server-streaming method maps (back-compat constructor). */
  /** @caps !e */
  export function makeGrpcroutes(unary: ReadonlyMap<string, GrpcUnaryM>, stream: ReadonlyMap<string, GrpcStreamM>): GrpcRoutesOf {
    const c: ReadonlyMap<string, GrpcClientStreamM> = new Map();
    const b: ReadonlyMap<string, GrpcBidiM> = new Map();
    return makeGrpcroutesof(unary, stream, c, b, null, null);
  }

  /** Unary method map of a route table (back-compat accessor). */
  /** @caps !e */
  export function grpcroutesUnary(routes: GrpcRoutesOf): ReadonlyMap<string, GrpcUnaryM> {
    return grpcroutesofUnary(routes);
  }

  /** Server-streaming method map of a route table (back-compat accessor). */
  /** @caps !e */
  export function grpcroutesStream(routes: GrpcRoutesOf): ReadonlyMap<string, GrpcStreamM> {
    return grpcroutesofStream(routes);
  }

  /** Register a unary method under /<service>/<method> (replacing any method at that path). */
  /** @caps !e */
  export function grpcRouteUnary(routes: GrpcRoutesOf, service: string, method: string, f: GrpcUnaryFnOf): GrpcRoutesOf {
    const path = ("/" + service + "/" + method);
    return makeGrpcroutesof(
      mapPut(grpcroutesofUnary(routes), path, makeGrpcunarym(f)),
      mapDel(grpcroutesofStream(routes), path),
      mapDel(grpcroutesofClientStream(routes), path),
      mapDel(grpcroutesofBidi(routes), path),
      grpcroutesofInterceptors(routes),
      grpcroutesofPostInterceptors(routes)
    );
  }

  /** Register a server-streaming method under /<service>/<method> (replacing any method at that path). */
  /** @caps !e */
  export function grpcRouteStream(routes: GrpcRoutesOf, service: string, method: string, f: GrpcStreamFnOf): GrpcRoutesOf {
    const path = ("/" + service + "/" + method);
    return makeGrpcroutesof(
      mapDel(grpcroutesofUnary(routes), path),
      mapPut(grpcroutesofStream(routes), path, makeGrpcstreamm(f)),
      mapDel(grpcroutesofClientStream(routes), path),
      mapDel(grpcroutesofBidi(routes), path),
      grpcroutesofInterceptors(routes),
      grpcroutesofPostInterceptors(routes)
    );
  }

  /** Register a client-streaming method under /<service>/<method> (replacing any method at that path). */
  /** @caps !e */
  export function grpcRouteClientStream(routes: GrpcRoutesOf, service: string, method: string, f: GrpcClientStreamFnOf): GrpcRoutesOf {
    const path = ("/" + service + "/" + method);
    return makeGrpcroutesof(
      mapDel(grpcroutesofUnary(routes), path),
      mapDel(grpcroutesofStream(routes), path),
      mapPut(grpcroutesofClientStream(routes), path, makeGrpcclientstreamm(f)),
      mapDel(grpcroutesofBidi(routes), path),
      grpcroutesofInterceptors(routes),
      grpcroutesofPostInterceptors(routes)
    );
  }

  /** Register a bidirectional streaming method under /<service>/<method> (replacing any method at that path). */
  /** @caps !e */
  export function grpcRouteBidi(routes: GrpcRoutesOf, service: string, method: string, f: GrpcBidiFnOf): GrpcRoutesOf {
    const path = ("/" + service + "/" + method);
    return makeGrpcroutesof(
      mapDel(grpcroutesofUnary(routes), path),
      mapDel(grpcroutesofStream(routes), path),
      mapDel(grpcroutesofClientStream(routes), path),
      mapPut(grpcroutesofBidi(routes), path, makeGrpcbidim(f)),
      grpcroutesofInterceptors(routes),
      grpcroutesofPostInterceptors(routes)
    );
  }

  /** Prepend a pre-call server interceptor to routes (outermost added runs first for all RPC kinds). */
  /** @caps !e */
  export function grpcWithInterceptor(routes: GrpcRoutesOf, ic: GrpcInterceptorOf): GrpcRoutesOf {
    return grpcroutesofWithInterceptors(
      routes,
      cons(makeGrpcinterceptorm(ic), grpcroutesofInterceptors(routes))
    );
  }

  /** Prepend a post-call server interceptor to routes (runs after handler or denial for logging/trailers). */
  /** @caps !e */
  export function grpcWithPostInterceptor(routes: GrpcRoutesOf, ic: GrpcPostInterceptorOf): GrpcRoutesOf {
    return grpcroutesofWithPostInterceptors(
      routes,
      cons(makeGrpcpostinterceptorm(ic), grpcroutesofPostInterceptors(routes))
    );
  }

  /** Add every key of a method map to a path-mode map (1 = buffered request, 2 = streaming input). */
  // local
  function pathSetAdd(ks: readonly string[], mode: bigint, acc: ReadonlyMap<string, bigint>): ReadonlyMap<string, bigint> {
    if ((ks === null)) {
      return acc;
    } else {
      return pathSetAdd(tail(ks), mode, mapPut(acc, head(ks), mode));
    }
  }

  /** Registered method paths of a route table with dispatch mode (1 = unary/server-stream, 2 = client-stream/bidi). */
  // local
  /** @caps !e */
  function routePaths(routes: GrpcRoutesOf): ReadonlyMap<string, bigint> {
    return pathSetAdd(mapKeys(grpcroutesofUnary(routes)), 1n, pathSetAdd(mapKeys(grpcroutesofStream(routes)), 1n, pathSetAdd(mapKeys(grpcroutesofClientStream(routes)), 2n, pathSetAdd(mapKeys(grpcroutesofBidi(routes)), 2n, new Map()))));
  }

  /** Convert a legacy bool path set to buffered-request mode entries. */
  // local
  function boolPathsToModes(ps: ReadonlyMap<string, boolean>): ReadonlyMap<string, bigint> {
    return pathSetAdd(mapKeys(ps), 1n, new Map());
  }

  /**
   * Default server bounds: 4 MiB messages, 100 streams, no extra handler limit, acceptors 4 (unused),
   * 10 s TLS handshakes, 15 s idle budget.
   */
  export function grpcDefaultServerOpts(): GrpcServerOpts {
    return makeGrpcserveropts(4194304n, 4194304n, 100n, 0n, 4n, 10000n, 15000n);
  }

  /** Largest gRPC message the 5-byte framing carries (16 MiB); max-recv and max-send are clamped to it. */
  export function grpcMaxMessage(): bigint {
    return 16777216n;
  }

  /** Clamp v into [lo, hi], replacing a non-positive value with dflt first. */
  // local
  function clampOpt(v: bigint, dflt: bigint, lo: bigint, hi: bigint): bigint {
    const x = ((v > 0n) ? v : dflt);
    if ((x < lo)) {
      return lo;
    } else if ((x > hi)) {
      return hi;
    } else {
      return x;
    }
  }

  /**
   * Normalize server bounds once at start: message limits within the framing limit, at least one
   * stream, acceptors within 1..256, and positive handshake and idle budgets.
   */
  // local
  function gsNormOpts(o: GrpcServerOpts): GrpcServerOpts {
    return makeGrpcserveropts(
      clampOpt(grpcserveroptsMaxRecv(o), 4194304n, 1n, grpcMaxMessage()),
      clampOpt(grpcserveroptsMaxSend(o), 4194304n, 1n, grpcMaxMessage()),
      clampOpt(grpcserveroptsMaxStreams(o), 100n, 1n, 2147483647n),
      (
        (grpcserveroptsMaxHandlerMs(o) > 0n)
          ? gc.imin(grpcserveroptsMaxHandlerMs(o), 1000000000n)
          : 0n
      ),
      clampOpt(grpcserveroptsAcceptors(o), 4n, 1n, 256n),
      clampOpt(grpcserveroptsHandshakeMs(o), 10000n, 1n, 86400000n),
      clampOpt(grpcserveroptsIdleMs(o), 15000n, 1n, 86400000n)
    );
  }

  /** Consume an h2 TLS state through the one-shot handoff; nil on ALPN mismatch. */
  /** @caps (!io !actors !try) */
  export function grpcH2TlsTransport(conn: tls.Tlsconnection): h2.H2transport | null {
    return gs.grpcH2TlsTransport(conn);
  }

  /** Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2". */
  /** @caps (!io !fs-ro !actors !try) */
  export function grpcH2StartTls(lfd: bigint, certDer: string, key: string, opts: ReadonlyMap<string, string>): GrpcTlsLink | null {
    return gs.grpcH2StartTls(lfd, certDer, key, opts);
  }

  /** Connect TLS 1.3 to host:port offering only ALPN "h2". */
  /** @caps (!io !fs-ro !actors !try) */
  export function grpcH2ConnectTls(host: string, port: bigint, sni: string, opts: ReadonlyMap<string, string>): GrpcTlsLink | null {
    return gs.grpcH2ConnectTls(host, port, sni, opts);
  }

  /** Ask a TLS link's writer to send a KeyUpdate. */
  /** @caps !actors */
  export function grpcH2TlsRekey(ctl: Pid<GrpcTlsCtl>, requestPeer: boolean): boolean {
    return gs.grpcH2TlsRekey(ctl, requestPeer);
  }

  /** Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation. */
  // local
  function gsDecodeFrame(buf: string): h2.H2framedecoderes {
    return gs.gsDecodeFrameImpl(buf);
  }

  /**
   * If a mailbox cannot take the terminal message, kill the coordinator so the manager's monitor closes
   * the transport exactly once (avoiding double-close on raw TCP fds).
   */
  // local
  /** @caps (!actors !try) */
  function gsReaderAbort(coord: Pid<GsMsg>): string {
    sup.exitActor(coord, sym("kill"));
    return sym("coord-unavailable");
  }

  /** Forward EOF or a protocol error, with an out-of-band teardown on mailbox failure. */
  // local
  /** @caps (!actors !try) */
  function gsReaderEnd(coord: Pid<GsMsg>, code: bigint, detail: string): string {
    if (al_truthy(gt.grpcSend(coord, GsInEnd(code, detail)))) {
      return sym("input-ended");
    } else {
      return gsReaderAbort(coord);
    }
  }

  /** Deliver one frame at a time, aborting when the coordinator cannot keep up. */
  // local
  /** @caps (!io !actors !try) */
  function gsReaderLoop(tr: h2.H2transport, buf: string, coord: Pid<GsMsg>): string {
    const __xar_m = gsDecodeFrame(buf);
    if (false) {
      if ((!(al_truthy(gt.grpcSend(coord, GsInFrame(frame, net.acrMonotonicNs())))))) {
        return gsReaderAbort(coord);
      } else {
        const __xar_msg = recvTimeout(20000n); // recv-match
        if (__xar_msg === null) {
          return gsReaderAbort(coord);
        } else {
          const __xar_m_2 = __xar_msg[1];
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "GsReadNext")) {
            return gsReaderLoop(tr, rest, coord);
          }
          if ((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null))))) {
            const p = head(tail(__xar_m_2));
            if (al_equal(p, coord)) {
              return sym("coord-down");
            }
          }
          return null;
        }
      }
    }
    if (false) {
      return gsReaderEnd(coord, code, detail);
    }
    if (false) {
      const chunk = gt.trRead(tr, 65536n);
      if (((chunk === null) || (al_len(chunk) === 0n))) {
        return gsReaderEnd(coord, 0n, "eof");
      } else {
        return gsReaderLoop(tr, (buf + chunk), coord);
      }
    }
    return null;
  }

  /** Read and verify the 24-byte client connection preface, failing fast on the first mismatching byte. */
  // local
  /** @caps (!io !actors !try) */
  function gsReaderPreface(tr: h2.H2transport, buf: string, coord: Pid<GsMsg>): string {
    const pre = h2.acrH2Preface();
    const n = gc.imin(al_len(buf), 24n);
    if ((!(al_equal(al_sub(buf, 0n, n), al_sub(pre, 0n, n))))) {
      return gsReaderEnd(coord, 1n, "invalid connection preface");
    } else if ((al_len(buf) >= 24n)) {
      return gsReaderLoop(tr, al_sub(buf, 24n, al_len(buf)), coord);
    } else {
      const chunk = gt.trRead(tr, 65536n);
      if (((chunk === null) || (al_len(chunk) === 0n))) {
        return gsReaderEnd(coord, 0n, "eof");
      } else {
        return gsReaderPreface(tr, (buf + chunk), coord);
      }
    }
  }

  /** Per-stream initial receive window advertised in our SETTINGS. */
  // local
  function gsStreamWindow(): bigint {
    return 1048576n;
  }

  /** Connection receive window after our initial WINDOW_UPDATE. */
  // local
  function gsConnWindow(): bigint {
    return 16777216n;
  }

  /** Queued response bytes above which a streaming handler's emit waits for the peer. */
  // local
  function gsEmitBound(): bigint {
    return 1048576n;
  }

  /** Append wire bytes to the connection's output buffer. */
  // local
  /** @caps !e */
  function gsPush(st: GsConn, wire: string): GsConn {
    return gsconnWithWbytes(
      gsconnWithWbuf(st, cons(wire, gsconnWbuf(st))),
      al_wrap((gsconnWbytes(st) + al_len(wire)))
    );
  }

  /** HPACK-encode pairs (advancing the encoder state in wire order) and queue the header frames. */
  // local
  /** @caps !e */
  function gsEmitHeaders(st: GsConn, sid: bigint, pairs: readonly [string, string][], es: boolean): GsConn {
    const enc = h2.acrH2HpackEncode(gsconnEnc(st), pairs, true);
    return gsPush(gsconnWithEnc(st, tail(enc)), gc.headerFrames(sid, head(enc), 0n, gsconnPeerMaxFrame(st), es, true, null));
  }

  /** Tell a waiting streaming handler whether its emit succeeded. */
  // local
  /** @caps !actors */
  function gsAck(w: [Pid<GsAck>, bigint] | null, ok: boolean): boolean {
    if ((w === null)) {
      null;
    } else {
      send(head(w), GsAckOk(tail(w), ok));
    }
    return true;
  }

  /** Reply to a waiting streaming-input pull waiter. */
  // local
  /** @caps !actors */
  function gsAckPull(w: [Pid<GsAck>, bigint] | null, item: GrpcRecvItem): boolean {
    if ((w === null)) {
      null;
    } else {
      send(head(w), GsPullRes(tail(w), item));
    }
    return true;
  }

  /** Forget stream sid: cancel its handler watcher, release buffered request bytes, and wake waiters. */
  // local
  /** @caps (!actors !e) */
  function gsDrop(st: GsConn, sid: bigint): GsConn {
    const ss = gsconnStreams(st);
    if ((!ss.has(sid))) {
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const w = gsstreamWatcher(s);
      const nbuf = gs.grpcBufSub(gsconnBufBytes(st), gsstreamRecvBytes(s));
      if ((w === null)) {
        null;
      } else {
        send(w, GsWatchCancel(sid));
      }
      gsAck(gsstreamWaiter(s), null);
      gsAckPull(gsinstateWaiter(gsstreamIn(s)), gs.grpcrecverr(1n, "stream cancelled"));
      return gsconnWithBufBytes(gsconnWithStreams(st, mapDel(ss, sid)), nbuf);
    }
  }

  /** Reset stream sid with err-code and forget it. */
  // local
  /** @caps (!actors !e) */
  function gsReset(st: GsConn, sid: bigint, errCode: bigint): GsConn {
    return gsDrop(gsPush(st, h2.acrH2FrameRstStream(sid, errCode)), sid);
  }

  /** Reset stream sid while counting against the rapid-reset / MadeYouReset flood budget (GOAWAY ENHANCE_YOUR_CALM). */
  // local
  /** @caps (!io !actors !try !e) */
  function gsResetChecked(st: GsConn, sid: bigint, errCode: bigint): GsConn | null {
    const fl = gc.gsFloodReset(gsconnFlood(st));
    if ((fl === null)) {
      return gsFatal(st, 11n, "rapid reset flood");
    } else {
      return gsReset(gsconnWithFlood(st, fl), sid, errCode);
    }
  }

  /** Send an HTTP-level error response (no gRPC status) and end the stream. */
  // local
  /** @caps !e */
  function gsHttpError(st: GsConn, sid: bigint, status: bigint): GsConn {
    return gsEmitHeaders(st, sid, [cons(":status", al_str(status)), cons("content-type", "text/plain")], true);
  }

  /** Send a trailers-only gRPC response (HEADERS with :status 200, grpc-status and END_STREAM). */
  // local
  /** @caps !e */
  function gsTrailersOnly(st: GsConn, sid: bigint, status: bigint, message: string, md: ReadonlyMap<string, string>): GsConn {
    return gsEmitHeaders(st, sid, append(gc.respPairs(), gc.statusPairs(status, message, md)), true);
  }

  /**
   * Reject a new stream before its body: answer with a trailers-only status, and when the client is
   * still sending, reset with NO_ERROR so it stops (the stream is then forgotten).
   */
  // local
  /** @caps (!actors !e) */
  function gsReject(st: GsConn, sid: bigint, es: boolean, status: bigint, message: string): GsConn {
    const st1 = gsTrailersOnly(st, sid, status, message, new Map());
    return gsDrop((al_truthy(es) ? st1 : gsPush(st1, h2.acrH2FrameRstStream(sid, 0n))), sid);
  }

  /** Reject with an HTTP status (405, 415) in the same way. */
  // local
  /** @caps (!actors !e) */
  function gsRejectHttp(st: GsConn, sid: bigint, es: boolean, status: bigint): GsConn {
    const st1 = gsHttpError(st, sid, status);
    return gsDrop((al_truthy(es) ? st1 : gsPush(st1, h2.acrH2FrameRstStream(sid, 0n))), sid);
  }

  /** Store an updated stream record. */
  // local
  /** @caps !e */
  function gsPut(st: GsConn, sid: bigint, s: GsStream): GsConn {
    return gsconnWithStreams(st, mapPut(gsconnStreams(st), sid, s));
  }

  /**
   * Largest DATA payload sent per frame, whatever SETTINGS_MAX_FRAME_SIZE the peer allows, so one frame
   * can never overshoot the per-iteration drain cap.
   */
  // local
  function gsDataFrameMax(): bigint {
    return 16384n;
  }

  /** Send one DATA frame for stream s when windows allow, returning the updated connection and stream. */
  // local
  /** @caps !e */
  function gsSendOne(st: GsConn, sid: bigint, s: GsStream): GsPass {
    const out = gsstreamOut(s);
    if ((out === null)) {
      return makeGspass(st, null);
    } else {
      const head_2 = head(out);
      const off = gsstreamOutOff(s);
      const rem = al_wrap((al_len(head_2) - off));
      const avail = gc.imin(
        gc.imin(gsconnConnSendWin(st), gsstreamSendWin(s)),
        gc.imin(gc.imin(gsconnPeerMaxFrame(st), gsDataFrameMax()), rem)
      );
      if ((avail <= 0n)) {
        return makeGspass(st, null);
      } else {
        const noff = al_wrap((off + avail));
        const done = al_bool((noff >= al_len(head_2)));
        const s1 = gsstreamWithOutBytes(
          gsstreamWithOutOff(
            gsstreamWithOut(
              gsstreamWithSendWin(s, al_wrap((gsstreamSendWin(s) - avail))),
              (al_truthy(done) ? tail(out) : out)
            ),
            (al_truthy(done) ? 0n : noff)
          ),
          al_wrap((gsstreamOutBytes(s) - avail))
        );
        const st1 = gsPush(gsBump(gsconnWithConnSendWin(st, al_wrap((gsconnConnSendWin(st) - avail)))), h2.acrH2EncodeFrame(0n, 0n, sid, al_sub(head_2, off, noff)));
        return makeGspass(gsPut(st1, sid, s1), true);
      }
    }
  }

  /**
   * After DATA progress: release an emit waiter below the bound, and once all bytes are out send
   * the pending trailers with END_STREAM (plus RST_STREAM NO_ERROR if client still sending) and drop.
   */
  // local
  /** @caps (!actors !e) */
  function gsStreamTail(st: GsConn, sid: bigint): GsConn {
    const ss = gsconnStreams(st);
    if ((!ss.has(sid))) {
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const w = gsstreamWaiter(s);
      const trl = gsstreamTrailers(s);
      if (((gsstreamOut(s) === null) && (!(trl === null)))) {
        gsAck(w, true);
        const st1 = ((w === null) ? st : gsPut(st, sid, gsstreamWithWaiter(s, null)));
        const st2 = gsEmitHeaders(st1, sid, trl, true);
        return gsDrop((al_truthy(gsstreamRemoteClosed(s)) ? st2 : gsPush(st2, h2.acrH2FrameRstStream(sid, 0n))), sid);
      } else if (((!(w === null)) && (gsstreamOutBytes(s) < gsEmitBound()))) {
        gsAck(w, true);
        return gsPut(st, sid, gsstreamWithWaiter(s, null));
      } else {
        return st;
      }
    }
  }

  /** One round-robin pass sending at most one DATA frame per stream in sids. */
  // local
  /** @caps (!actors !e) */
  function gsDrainPass(st: GsConn, sids: readonly bigint[], progressed: boolean): GsPass {
    if ((sids === null)) {
      return makeGspass(st, progressed);
    } else {
      const sid = head(sids);
      const s = al_map_get_or(gsconnStreams(st), sid, null);
      if (((s === null) ||
        ((gsstreamOut(s) === null) && (gsstreamTrailers(s) === null) && (gsstreamWaiter(s) === null)))) {
        return gsDrainPass(st, tail(sids), progressed);
      } else {
        const r = gsSendOne(st, sid, s);
        const st1 = gsStreamTail(gspassSt(r), sid);
        return gsDrainPass(st1, tail(sids), (al_truthy(progressed) ? progressed : gspassProgressed(r)));
      }
    }
  }

  /**
   * Most response DATA bytes queued by one drain, so the coordinator returns to its loop (deadlines,
   * resets, window updates) between socket writes to a slow reader.
   */
  // local
  function gsDrainCap(): bigint {
    return 1048576n;
  }

  /** Drain passes until nothing progresses or gs-drain-cap bytes left the connection window since win0. */
  // local
  /** @caps (!actors !e) */
  function gsDrainFrom(st: GsConn, win0: bigint): GsConn {
    const r = gsDrainPass(st, mapKeys(gsconnStreams(st)), null);
    if ((al_truthy(gspassProgressed(r)) &&
      (al_wrap((win0 - gsconnConnSendWin(gspassSt(r)))) < gsDrainCap()))) {
      return gsDrainFrom(gspassSt(r), win0);
    } else {
      return gspassSt(r);
    }
  }

  /** Send queued DATA round-robin until everything is out, the windows block, or the drain cap is hit. */
  // local
  /** @caps (!actors !e) */
  function gsDrain(st: GsConn): GsConn {
    return gsDrainFrom(st, gsconnConnSendWin(st));
  }

  /** True when some stream still has queued DATA the current windows allow sending. */
  // local
  /** @caps !e */
  function gsSendableP(st: GsConn, ks: readonly bigint[]): boolean {
    if (((ks === null) || (gsconnConnSendWin(st) <= 0n))) {
      return null;
    } else if (al_truthy((() => {
      const s = (gsconnStreams(st).get(head(ks)) ?? null);
      return (al_bool((!(gsstreamOut(s) === null))) && al_bool((gsstreamSendWin(s) > 0n)));
    })())) {
      return true;
    } else {
      return gsSendableP(st, tail(ks));
    }
  }

  /** Queue one encoded gRPC message on stream sid, sending the response HEADERS first if needed. */
  // local
  /** @caps !e */
  function gsQueueMsg(st: GsConn, sid: bigint, s: GsStream, wire: string): GsConn {
    const st1 = (al_truthy(gsstreamRespStarted(s)) ? st : gsEmitHeaders(st, sid, gc.respPairs(), null));
    const s1 = gsstreamWithOutBytes(
      gsstreamWithOut(gsstreamWithRespStarted(s, true), append(gsstreamOut(s), [wire])),
      al_wrap((gsstreamOutBytes(s) + al_len(wire)))
    );
    return gsPut(st1, sid, s1);
  }

  /** Handle a streamed message from a server-streaming handler. */
  // local
  /** @caps (!actors !e) */
  function gsOnEmit(st: GsConn, sid: bigint, data: string, replyTo: Pid<GsAck>, token: bigint): GsConn {
    const ss = gsconnStreams(st);
    const waiter = cons(replyTo, token);
    if (((!ss.has(sid)) ||
      al_truthy(gsstreamFinished((ss.get(sid) ?? null))) ||
      (!(gsstreamWaiter((ss.get(sid) ?? null)) === null)))) {
      gsAck(waiter, null);
      return st;
    } else if ((al_len(data) > grpcserveroptsMaxSend(gsconnOpts(st)))) {
      gsAck(waiter, null);
      return gsOnFinish(st, sid, 8n, "response message exceeds max send message size", "", null, new Map());
    } else {
      const __xar_m = pb.grpcEncodeFrame(null, data);
      if (false) {
        gsAck(waiter, null);
        return gsOnFinish(st, sid, 8n, "response message exceeds gRPC framing limit", "", null, new Map());
      }
      if (false) {
        const st1 = gsQueueMsg(st, sid, (ss.get(sid) ?? null), wire);
        const s1 = (gsconnStreams(st1).get(sid) ?? null);
        const st2 = gsPut(st1, sid, gsstreamWithWaiter(s1, waiter));
        return gsDrain(st2);
      }
      return null;
    }
  }

  /**
   * Handle a handler's final status: the first one wins; unary success sends HEADERS + DATA + trailers,
   * and any status before response headers becomes a trailers-only response.
   */
  // local
  /** @caps (!actors !e) */
  function gsOnFinish(st: GsConn, sid: bigint, status: bigint, message: string, payload: string, unary: boolean, md: ReadonlyMap<string, string>): GsConn {
    const ss = gsconnStreams(st);
    if (((!ss.has(sid)) || al_truthy(gsstreamFinished((ss.get(sid) ?? null))))) {
      return st;
    } else {
      const tooBig = (
        al_truthy(unary)
          ? (al_bool((status === 0n)) && al_bool((al_len(payload) > grpcserveroptsMaxSend(gsconnOpts(st)))))
          : null
      );
      const framed = (
        (al_truthy(unary) && (status === 0n) && (!al_truthy(tooBig)))
          ? (() => {
            const __xar_m = pb.grpcEncodeFrame(null, payload);
            if (false) {
              return w;
            }
            if (false) {
              return null;
            }
            return null;
          })()
          : ""
      );
      const status1 = ((al_truthy(tooBig) || (framed === null)) ? 8n : status);
      const message1 = (al_truthy(tooBig) ? "response exceeds max send message size" : ((framed === null) ? "response exceeds gRPC framing limit" : message));
      const wire = ((framed === null) ? "" : framed);
      const st1 = gsBump(((al_len(wire) > 0n) ? gsQueueMsg(st, sid, (ss.get(sid) ?? null), wire) : st));
      const s1 = (gsconnStreams(st1).get(sid) ?? null);
      if (((!al_truthy(gsstreamRespStarted(s1))) && (gsstreamOut(s1) === null))) {
        const st2 = gsTrailersOnly(st1, sid, status1, message1, md);
        return gsDrop((al_truthy(gsstreamRemoteClosed(s1)) ? st2 : gsPush(st2, h2.acrH2FrameRstStream(sid, 0n))), sid);
      } else {
        const in1 = gsstreamIn(s1);
        const nbuf = gs.grpcBufSub(gsconnBufBytes(st1), gsstreamRecvBytes(s1));
        const s2 = gsstreamWithRecvBytes(
          gsstreamWithIn(
            gsstreamWithFinished(gsstreamWithTrailers(s1, gc.statusPairs(status1, message1, md)), true),
            makeGsinstate(gsinstateActive(in1), gs.grpcInputEmpty(), gs.mqEmpty(), null, null)
          ),
          0n
        );
        gsAckPull(gsinstateWaiter(in1), gs.grpcrecverr(1n, "stream closed"));
        return gsDrain(gsPut(gsconnWithBufBytes(st1, nbuf), sid, s2));
      }
    }
  }

  /**
   * Credit stream receive window based solely on complete unconsumed queued messages (excluding the
   * in-progress frame in buf so large single messages up to max-recv never deadlock), charging
   * 64 B per-message overhead and enforcing mq-max-queued-msgs against zero-length message DoS.
   */
  // local
  /** @caps !e */
  function gsCreditStreamIn(st: GsConn, sid: bigint): GsConn {
    const ss = gsconnStreams(st);
    if ((!ss.has(sid))) {
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const in_ = gsstreamIn(s);
      const un = gsstreamUnacked(s);
      const mq = gsinstateMsgs(in_);
      if (((!al_truthy(gsstreamRemoteClosed(s))) &&
        (un >= al_wrap(al_div(gsStreamWindow(), 4n))) &&
        (gs.mqPressureBytes(mq) < al_wrap(al_div(gsStreamWindow(), 2n))) &&
        (gs.msgqueueCount(mq) < gs.mqMaxQueuedMsgs()))) {
        const s1 = gsstreamWithUnacked(gsstreamWithRecvWin(s, al_wrap((gsstreamRecvWin(s) + un))), 0n);
        return gsPush(gsPut(st, sid, s1), h2.acrH2FrameWindowUpdate(sid, un));
      } else {
        return st;
      }
    }
  }

  /** Handle GsPull from a client-streaming or bidi handler: pop buffered message in O(1), return EOF/error, or park. */
  // local
  /** @caps (!actors !e) */
  function gsOnPull(st: GsConn, sid: bigint, replyTo: Pid<GsAck>, token: bigint): GsConn {
    const ss = gsconnStreams(st);
    const w = cons(replyTo, token);
    if (((!ss.has(sid)) || al_truthy(gsstreamFinished((ss.get(sid) ?? null))))) {
      gsAckPull(w, gs.grpcrecverr(1n, "stream closed"));
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const in_ = gsstreamIn(s);
      const mq = gsinstateMsgs(in_);
      const err = gsinstateErr(in_);
      if ((!al_truthy(gs.mqEmptyP(mq)))) {
        const pr = gs.mqPop(mq);
        const m = head(pr);
        const newHeld = gs.grpcInBuffered(gsinstateBuf(in_), tail(pr));
        const nbuf = al_wrap((gs.grpcBufSub(gsconnBufBytes(st), gsstreamRecvBytes(s)) + newHeld));
        if ((!(m === null))) {
          gsAckPull(w, gs.grpcrecvmsg(m));
        }
        return gsCreditStreamIn(gsPut(gsconnWithBufBytes(st, nbuf), sid, gsstreamWithRecvBytes(gsstreamWithIn(s, gsinstateWithMsgs(in_, tail(pr))), newHeld)), sid);
      } else if ((!(err === null))) {
        gsAckPull(w, gs.grpcrecverr(head(err), tail(err)));
        return st;
      } else if (al_truthy(gsstreamRemoteClosed(s))) {
        gsAckPull(w, gs.grpcrecveof());
        return st;
      } else {
        if ((!(gsinstateWaiter(in_) === null))) {
          gsAckPull(gsinstateWaiter(in_), gs.grpcrecverr(1n, "superseded recv"));
        }
        return gsPut(st, sid, gsstreamWithIn(s, gsinstateWithWaiter(in_, w)));
      }
    }
  }

  /** Retract a timed-out pull waiter on stream sid without closing the stream. */
  // local
  /** @caps !e */
  function gsCancelPull(st: GsConn, sid: bigint, token: bigint): GsConn {
    const s = al_map_get_or(gsconnStreams(st), sid, null);
    if ((s === null)) {
      return st;
    } else {
      const in_ = gsstreamIn(s);
      const w = gsinstateWaiter(in_);
      if (((!(w === null)) && (tail(w) === token))) {
        return gsPut(st, sid, gsstreamWithIn(s, gsinstateWithWaiter(in_, null)));
      } else {
        return st;
      }
    }
  }

  /** Run a unary handler in its actor and report its final status and payload. */
  // local
  /** @caps (!io !actors !e) */
  function gsRunUnary(coord: Pid<GsMsg>, sid: bigint, f: ((a0: string, a1: ReadonlyMap<string, string>) => GrpcReply), req: string, md: ReadonlyMap<string, string>): boolean {
    const r = f(req, md);
    send(
      coord,
      GsFinish(
        sid,
        grpcreplyStatus(r),
        grpcreplyMessage(r),
        grpcreplyPayload(r),
        true,
        grpcreplyTrailers(r)
      )
    );
    return true;
  }

  /** Run a server-streaming handler in its actor with a synchronous emit, then report its final status. */
  // local
  /** @caps (!io !actors !e) */
  function gsRunStream(coord: Pid<GsMsg>, sid: bigint, f: ((a0: string, a1: ReadonlyMap<string, string>, a2: GrpcEmitter) => GrpcStatus), req: string, md: ReadonlyMap<string, string>): boolean {
    const me: Pid<GsAck> = self();
    const r = f(req, md, makeGrpcemitter(coord, sid, me));
    send(
      coord,
      GsFinish(sid, grpcstatusStatus(r), grpcstatusMessage(r), "", null, grpcstatusTrailers(r))
    );
    return true;
  }

  /**
   * Run a typed unary handler for stream sid, for a GsDispatchOf thunk: !e publishes the handler's
   * capabilities, so a typed server dispatches its methods with no dynamic call at all.
   */
  /** @caps (!io !actors !e) */
  export function grpcDispatchUnary(coord: Pid<GsMsg>, sid: bigint, f: ((a0: string, a1: ReadonlyMap<string, string>) => GrpcReply), req: string, md: ReadonlyMap<string, string>): boolean {
    return gsRunUnary(coord, sid, f, req, md);
  }

  /** Run a typed server-streaming handler for stream sid, for a GsDispatchOf thunk. */
  /** @caps (!io !actors !e) */
  export function grpcDispatchStream(coord: Pid<GsMsg>, sid: bigint, f: ((a0: string, a1: ReadonlyMap<string, string>, a2: GrpcEmitter) => GrpcStatus), req: string, md: ReadonlyMap<string, string>): boolean {
    return gsRunStream(coord, sid, f, req, md);
  }

  /** Discard acknowledgements from earlier emits without extending the current wait. */
  // local
  /** @caps (!io !actors) */
  function gsAwaitEmit(coord: Pid<GsMsg>, sid: bigint, token: bigint, until: bigint): boolean {
    const left = gc.msUntil(until, net.acrMonotonicNs());
    if ((left === 0n)) {
      send(coord, GsEmitCancel(sid, token));
      return null;
    } else {
      const __xar_msg = recvTimeout(left); // recv-match
      if (__xar_msg === null) {
        send(coord, GsEmitCancel(sid, token));
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsAckOk")) {
          const tok = __xar_m.token;
          const ok = __xar_m.ok;
          if ((tok === token)) {
            return ok;
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsAckOk")) {
          return gsAwaitEmit(coord, sid, token, until);
        }
        return null;
      }
    }
  }

  /** Wait for this emit only. Timeout retracts its waiter by terminating the stream if still pending. */
  /** @caps (!io !actors) */
  export function grpcEmit(em: GrpcEmitter, msg: string): boolean {
    const coord = grpcemitterCoord(em);
    const sid = grpcemitterSid(em);
    const token = net.acrMonotonicNs();
    send(coord, GsEmit(sid, msg, grpcemitterMe(em), token));
    return gsAwaitEmit(coord, sid, token, al_wrap((token + 60000000000n)));
  }

  /** Send one framed response message from a bidirectional streaming handler; nil on client-stream or failure. */
  /** @caps (!io !actors) */
  export function grpcStreamSend(strm: GrpcStream, msg: string): boolean {
    if ((!al_truthy(grpcstreamCanSend(strm)))) {
      return null;
    } else {
      const me: Pid<GsAck> = self();
      const coord = grpcstreamCoord(strm);
      const sid = grpcstreamSid(strm);
      const token = net.acrMonotonicNs();
      send(coord, GsEmit(sid, msg, me, token));
      return gsAwaitEmit(coord, sid, token, al_wrap((token + 60000000000n)));
    }
  }

  /** Discard stale pull replies and wait up to until for token's GrpcRecvItem. */
  // local
  /** @caps (!io !actors) */
  function gsAwaitPull(coord: Pid<GsMsg>, sid: bigint, token: bigint, until: bigint): GrpcRecvItem {
    const left = gc.msUntil(until, net.acrMonotonicNs());
    if ((left === 0n)) {
      send(coord, GsPullCancel(sid, token));
      return gs.grpcrecverr(4n, "recv timeout");
    } else {
      const __xar_msg = recvTimeout(left); // recv-match
      if (__xar_msg === null) {
        send(coord, GsPullCancel(sid, token));
        return gs.grpcrecverr(4n, "recv timeout");
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsPullRes")) {
          const tok = __xar_m.token;
          const item = __xar_m.item;
          if ((tok === token)) {
            return item;
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsPullRes")) {
          return gsAwaitPull(coord, sid, token, until);
        }
        return null;
      }
    }
  }

  /** Receive the next client message (or EOF/error) on a client-stream or bidi handler within timeout-ms. */
  /** @caps (!io !actors) */
  export function grpcStreamRecvTimeout(strm: GrpcStream, timeoutMs: bigint): GrpcRecvItem {
    const me: Pid<GsAck> = self();
    const coord = grpcstreamCoord(strm);
    const sid = grpcstreamSid(strm);
    const token = net.acrMonotonicNs();
    const ms = ((timeoutMs > 0n) ? gc.imin(timeoutMs, 86400000n) : 60000n);
    send(coord, GsPull(sid, me, token));
    return gsAwaitPull(coord, sid, token, al_wrap((token + al_wrap((ms * 1000000n)))));
  }

  /** Receive the next client message (or EOF/error) on a client-stream or bidi handler. */
  /** @caps (!io !actors) */
  export function grpcStreamRecv(strm: GrpcStream): GrpcRecvItem {
    return grpcStreamRecvTimeout(strm, 60000n);
  }

  /** Run pre-call interceptors in order, threading modified metadata or short-circuiting on denial. */
  // local
  /** @caps !e */
  function gsRunPre(ics: readonly GrpcInterceptorM[], info: GrpcCallInfo): GrpcInterceptRes {
    if ((ics === null)) {
      return GrpcInterceptAllow(grpccallinfoMetadata(info));
    } else {
      const __xar_m = grpcinterceptormF(head(ics))(info);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GrpcInterceptAllow")) {
        const md1 = __xar_m.md;
        return gsRunPre(tail(ics), grpccallinfoWithMetadata(info, md1));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GrpcInterceptDeny")) {
        const code = __xar_m.status;
        const msg = __xar_m.message;
        const trl = __xar_m.trailers;
        return GrpcInterceptDeny(code, msg, trl);
      }
      return null;
    }
  }

  /** Run post-call interceptors in order, threading response trailers. */
  // local
  /** @caps !e */
  function gsRunPost(pics: readonly GrpcPostInterceptorM[], info: GrpcCallInfo, status: bigint, msg: string, trl: ReadonlyMap<string, string>): ReadonlyMap<string, string> {
    if ((pics === null)) {
      return trl;
    } else {
      return gsRunPost(tail(pics), info, status, msg, grpcpostinterceptormF(head(pics))(info, status, msg, trl));
    }
  }

  /** Identify the RPC kind registered for path in routes. */
  // local
  /** @caps !e */
  function gsRouteKind(routes: GrpcRoutesOf, path: string): string {
    if (grpcroutesofUnary(routes).has(path)) {
      return sym("unary");
    } else if (grpcroutesofStream(routes).has(path)) {
      return sym("server-stream");
    } else if (grpcroutesofClientStream(routes).has(path)) {
      return sym("client-stream");
    } else {
      return sym("bidi");
    }
  }

  /** Run post-call interceptors and send GsFinish to the connection coordinator. */
  // local
  /** @caps (!actors !e) */
  function gsFinishSend(coord: Pid<GsMsg>, sid: bigint, pics: readonly GrpcPostInterceptorM[], info: GrpcCallInfo, status: bigint, msg: string, payload: string, unary: boolean, trl: ReadonlyMap<string, string>): boolean {
    const trl1 = gsRunPost(pics, info, status, msg, trl);
    send(coord, GsFinish(sid, status, msg, payload, unary, trl1));
    return true;
  }

  /**
   * Run the method registered at path (unary, server-stream, client-stream, or bidi) wrapped by any
   * configured pre/post interceptors.
   */
  // local
  /** @caps (!io !actors !e) */
  function gsRunHandler(coord: Pid<GsMsg>, sid: bigint, routes: GrpcRoutesOf, path: string, req: string, md: ReadonlyMap<string, string>, deadline: bigint): boolean {
    const kind = gsRouteKind(routes, path);
    const info0 = makeGrpccallinfo(path, md, deadline, kind);
    const pics = grpcroutesofPostInterceptors(routes);
    const __xar_m = gsRunPre(grpcroutesofInterceptors(routes), info0);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GrpcInterceptDeny")) {
      const code = __xar_m.status;
      const msg = __xar_m.message;
      const trl = __xar_m.trailers;
      return gsFinishSend(coord, sid, pics, info0, code, msg, "", null, trl);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GrpcInterceptAllow")) {
      const md1 = __xar_m.md;
      const info1 = grpccallinfoWithMetadata(info0, md1);
      if (al_eq(kind, sym("unary"))) {
        const r = (grpcunarymF((grpcroutesofUnary(routes).get(path) ?? null)))(req, md1);
        return gsFinishSend(coord, sid, pics, info1, grpcreplyStatus(r), grpcreplyMessage(r), grpcreplyPayload(r), true, grpcreplyTrailers(r));
      } else if (al_eq(kind, sym("server-stream"))) {
        const me: Pid<GsAck> = self();
        const r = (grpcstreammF((grpcroutesofStream(routes).get(path) ?? null)))(req, md1, makeGrpcemitter(coord, sid, me));
        return gsFinishSend(coord, sid, pics, info1, grpcstatusStatus(r), grpcstatusMessage(r), "", null, grpcstatusTrailers(r));
      } else if (al_eq(kind, sym("client-stream"))) {
        const r = (grpcclientstreammF((grpcroutesofClientStream(routes).get(path) ?? null)))(md1, makeGrpcstream(coord, sid, null));
        return gsFinishSend(coord, sid, pics, info1, grpcreplyStatus(r), grpcreplyMessage(r), grpcreplyPayload(r), true, grpcreplyTrailers(r));
      } else {
        const r = (grpcbidimF((grpcroutesofBidi(routes).get(path) ?? null)))(md1, makeGrpcstream(coord, sid, true));
        return gsFinishSend(coord, sid, pics, info1, grpcstatusStatus(r), grpcstatusMessage(r), "", null, grpcstatusTrailers(r));
      }
    }
    return null;
  }

  /** Placeholder thunk stored by a route-table dispatch source; it is never called. */
  // local
  /** @caps !e */
  function gsNoDispatch(coord: Pid<GsMsg>, sid: bigint, path: string, req: string, md: ReadonlyMap<string, string>): boolean {
    return null;
  }

  /**
   * Kill the handler and exit only once it is really gone (a handler in dirty I/O dies late), so the
   * watcher's exit, which frees the coordinator's in-flight slot, never precedes the handler's.
   */
  // local
  /** @caps (!actors !try) */
  function gsKillHandler(hp: Pid<GsAck>): string {
    sup.exitActor(hp, sym("kill"));
    const __xar_msg = recv(); // recv-match
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      if (al_equal(p, hp)) {
        return sym("cancelled");
      }
    }
    return null;
  }

  /** Run post-call interceptors on handler crash safely inside xa-try, returning updated trailers. */
  // local
  /** @caps (!e !try) */
  function gsCrashTrailers(dispatch: GsDisp, info: GrpcCallInfo): ReadonlyMap<string, string> {
    if ((!al_truthy(gsdispUseRoutes(dispatch)))) {
      return new Map();
    } else {
      const pics = grpcroutesofPostInterceptors(gsdispRoutes(dispatch));
      const r = (
        (pics === null)
          ? null
          : xaTry(
            ((): ReadonlyMap<string, string> => {
              return gsRunPost(pics, info, 2n, "handler crashed", new Map());
            })
          )
      );
      if ((vecp(r) && al_eq(al_at(r, 0n), sym("ok")))) {
        return al_at(r, 1n);
      } else {
        return new Map();
      }
    }
  }

  /**
   * Supervise the fresh handler of stream sid: kill it when the stream is cancelled or the coordinator exits.
   * Once it is gone, report the watcher idle after a normal exit (its final status was sent first), or run
   * post-interceptors and report any other exit as a crash.
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsWatch(coord: Pid<GsMsg>, dispatch: GsDisp, sid: bigint, hp: Pid<GsAck>, info: GrpcCallInfo): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "GsWatchCancel")) {
      const c = __xar_msg.sid;
      if (((c === sid) || (c === 0n))) {
        return gsKillHandler(hp);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "GsWatchCancel")) {
      return gsWatch(coord, dispatch, sid, hp, info);
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      if (al_equal(p, coord)) {
        return gsKillHandler(hp);
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (al_equal(p, hp)) {
        if ((!(al_eq(reason, sym("normal"))))) {
          {
            const trl = gsCrashTrailers(dispatch, info);
            if (al_truthy(gt.grpcSend(coord, GsFinish(sid, 2n, "handler crashed", "", null, trl)))) {
              null;
            } else {
              sup.exitActor(coord, sym("kill"));
            }
          }
          return sym("crashed");
        } else if (al_truthy(gt.grpcSend(coord, GsWatchIdle(self())))) {
          return gsWatchIdle(coord, dispatch);
        } else {
          sup.exitActor(coord, sym("kill"));
          return sym("crashed");
        }
      }
    }
    return null;
  }

  /**
   * An idle pooled watcher: run the next stream in a fresh handler actor (so no mailbox, link or monitor of one
   * call reaches the next), or exit when stopped or when the coordinator exits.
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsWatchIdle(coord: Pid<GsMsg>, dispatch: GsDisp): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "GsWatchRun")) {
      const sid = __xar_msg.sid;
      const path = __xar_msg.path;
      const req = __xar_msg.req;
      const md = __xar_msg.md;
      const deadline = __xar_msg.deadline;
      const kind = (
        al_truthy(gsdispUseRoutes(dispatch))
          ? gsRouteKind(gsdispRoutes(dispatch), path)
          : sym("unary")
      );
      const info = makeGrpccallinfo(path, md, deadline, kind);
      const hp = gsSpawnHandler(coord, dispatch, sid, path, req, md, deadline);
      monitor(hp);
      return gsWatch(coord, dispatch, sid, hp, info);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "GsWatchCancel")) {
      const c = __xar_msg.sid;
      if ((c === 0n)) {
        return sym("stopped");
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "GsWatchCancel")) {
      return gsWatchIdle(coord, dispatch);
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      if (al_equal(p, coord)) {
        return sym("coordinator-down");
      }
    }
    return null;
  }

  /**
   * Spawn a dispatch thunk as the entry of a fresh handler actor with plain arguments: a top-level function is
   * spawned without copying any closure (a capturing lambda still has its captures copied).
   */
  // local
  /** @caps (!io !actors !e) */
  function gsSpawnThunk(thunk: GsDispatchOf, coord: Pid<GsMsg>, sid: bigint, path: string, req: string, md: ReadonlyMap<string, string>): Pid<GsAck> {
    return spawn(thunk, [coord, sid, path, req, md]);
  }

  /**
   * Spawn the fresh handler actor of one stream: the server's dispatch thunk itself, or a closure over its route
   * table (spawning a closure copies what it captures). Watchers run no user code.
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsSpawnHandler(coord: Pid<GsMsg>, disp: GsDisp, sid: bigint, path: string, req: string, md: ReadonlyMap<string, string>, deadline: bigint): Pid<GsAck> {
    if (al_truthy(gsdispUseRoutes(disp))) {
      const routes = gsdispRoutes(disp);
      return spawn(
        (() => {
          return gsRunHandler(coord, sid, routes, path, req, md, deadline);
        }),
        null
      );
    } else {
      return gsSpawnThunk(gsdispThunk(disp), coord, sid, path, req, md);
    }
  }

  /**
   * Spawn a pooled watcher. Watchers outlive their streams (only their handlers are per call), so a busy
   * connection spawns one actor per RPC rather than two.
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsSpawnWatcher(coord: Pid<GsMsg>, dispatch: GsDisp): Pid<GsWatchMsg> {
    return spawn(
      (() => {
        monitor(coord);
        return gsWatchIdle(coord, dispatch);
      }),
      null
    );
  }

  /**
   * Idle watchers a connection keeps for reuse (never more than max-streams); a watcher reporting idle past this
   * bound is stopped.
   */
  // local
  function gsPoolCap(): bigint {
    return 64n;
  }

  /** Live watchers that are not idle: running a handler, finishing one, or being cancelled. */
  // local
  /** @caps !e */
  function gsBusyHandlers(st: GsConn): bigint {
    return al_wrap((al_len(gsconnWatchers(st)) - al_len(gsconnIdle(st))));
  }

  /** Run stream sid through an idle watcher, or a new monitored one, and record it on the stream. */
  // local
  /** @caps (!io !actors !e !try) */
  function gsStartHandler(st: GsConn, sid: bigint, s0: GsStream, req: string, md: ReadonlyMap<string, string>): GsConn {
    const idle = gsconnIdle(st);
    const w: Pid<GsWatchMsg> = ((idle === null) ? gsSpawnWatcher(self(), gsconnRoutesDispatch(st)) : head(idle));
    if ((idle === null)) {
      monitor(w);
    }
    send(w, GsWatchRun(sid, gsstreamPath(s0), req, md, gsstreamDeadline(s0)));
    return gsPut(gsBump(gsconnWithWatchers(
      gsconnWithIdle(st, ((idle === null) ? idle : tail(idle))),
      mapPut(gsconnWatchers(st), w, sid)
    )), sid, gsstreamWithWatcher(s0, w));
  }

  /**
   * Unlink watcher w from stream sid, if the stream still names it, so completing or dropping the stream no
   * longer cancels a watcher whose handler already finished.
   */
  // local
  /** @caps !e */
  function gsDetach(st: GsConn, sid: bigint, w: Pid<GsWatchMsg>): GsConn {
    const s = al_map_get_or(gsconnStreams(st), sid, null);
    if (((s === null) || (!(al_equal(gsstreamWatcher(s), w))))) {
      return st;
    } else {
      return gsPut(st, sid, gsstreamWithWatcher(s, null));
    }
  }

  /**
   * A handler reported stream sid's final status: unlink the stream's watcher first (it reports idle once the
   * handler is gone).
   */
  // local
  /** @caps !e */
  function gsFinishedBy(st: GsConn, sid: bigint): GsConn {
    const s = al_map_get_or(gsconnStreams(st), sid, null);
    const w = ((s === null) ? null : gsstreamWatcher(s));
    if (((w === null) || (!(al_equal(al_map_get_or(gsconnWatchers(st), w, 0n), sid))))) {
      return st;
    } else {
      return gsDetach(gsconnWithWatchers(st, mapPut(gsconnWatchers(st), w, 0n)), sid, w);
    }
  }

  /**
   * A watcher's handler exited normally: fail its stream if no final status arrived first (a handler that ended
   * itself early), then pool the watcher, or stop it past the pool bound.
   */
  // local
  /** @caps (!actors !e) */
  function gsWatcherIdle(st: GsConn, w: Pid<GsWatchMsg>): GsConn {
    const sid = al_map_get_or(gsconnWatchers(st), w, -1n);
    if ((sid < 0n)) {
      return st;
    } else {
      const s = al_map_get_or(gsconnStreams(st), sid, null);
      const st0 = gsconnWithWatchers(st, mapPut(gsconnWatchers(st), w, 0n));
      const st1 = (
        ((s === null) || (!(al_equal(gsstreamWatcher(s), w))))
          ? st0
          : gsOnFinish(gsDetach(st0, sid, w), sid, 2n, "handler exited without a status", "", null, new Map())
      );
      if ((al_len(gsconnIdle(st1)) >= gc.imin(gsPoolCap(), grpcserveroptsMaxStreams(gsconnOpts(st1))))) {
        send(w, GsWatchCancel(0n));
        return st1;
      } else {
        return gsconnWithIdle(st1, cons(w, gsconnIdle(st1)));
      }
    }
  }

  /**
   * Handler metadata: request headers with "-bin" values decoded, client-sent grpc-peer-cert-bin
   * removed, and the verified mTLS client certificate (DER) added under grpc-peer-cert-bin.
   */
  // local
  /** @caps !e */
  function gsHandlerMd(st: GsConn, hdrs: ReadonlyMap<string, string>): ReadonlyMap<string, string> {
    const md = gc.mdDecode(mapDel(mapDel(hdrs, "grpc-peer-cert-bin"), "grpc-peer-cert"));
    if ((al_len(gsconnPeerCert(st)) === 0n)) {
      return md;
    } else {
      return mapPut(md, "grpc-peer-cert-bin", gsconnPeerCert(st));
    }
  }

  /**
   * Calculate one RPC deadline from the first HEADERS, including the configured server cap.
   * Clamps effective duration to 1_000_000_000 ms (~11.5 days) so ns conversion never wraps i64.
   */
  // local
  /** @caps !e */
  function gsDeadline(st: GsConn, hdrs: ReadonlyMap<string, string>, atNs: bigint): bigint {
    const cap = grpcserveroptsMaxHandlerMs(gsconnOpts(st));
    const tmo = (hdrs.has("grpc-timeout") ? grpcParseTimeout((hdrs.get("grpc-timeout") ?? null)) : -1n);
    const eff0 = ((tmo < 0n) ? ((cap > 0n) ? cap : -1n) : ((cap > 0n) ? gc.imin(cap, tmo) : tmo));
    const eff = ((eff0 > 1000000000n) ? 1000000000n : eff0);
    if ((eff < 0n)) {
      return 0n;
    } else {
      return al_wrap((atNs + al_wrap((eff * 1000000n))));
    }
  }

  /** Detect expiration without treating the zero sentinel as an elapsed deadline. */
  // local
  function gsExpiredP(s: GsStream, now: bigint): boolean {
    return (al_bool((gsstreamDeadline(s) > 0n)) && al_bool((gsstreamDeadline(s) <= now)));
  }

  /** Drop unsent DATA at expiration. Reset if sending trailers would leave a partial gRPC message. */
  // local
  /** @caps (!actors !e) */
  function gsExpire(st: GsConn, sid: bigint, s: GsStream): GsConn {
    if ((!al_truthy(gsstreamRespStarted(s)))) {
      return gsReject(st, sid, gsstreamRemoteClosed(s), 4n, "deadline exceeded");
    } else if ((gsstreamOutOff(s) > 0n)) {
      return gsReset(st, sid, 8n);
    } else {
      return gsDrop(gsEmitHeaders(st, sid, gc.statusPairs(4n, "deadline exceeded", new Map()), true), sid);
    }
  }

  /**
   * Validate a complete request body (exactly one uncompressed message within max-recv, else INTERNAL or
   * RESOURCE_EXHAUSTED), then start the handler actor unless max-streams handlers are already live.
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsDispatchBody(st: GsConn, sid: bigint, s0: GsStream, body: string): GsConn {
    const __xar_m = pb.grpcDecodeStream(body);
    if (false) {
      return gsDrop(gsTrailersOnly(st, sid, 13n, ("malformed grpc request frame: " + e), new Map()), sid);
    }
    if (false) {
      if ((!(al_len(frames) === 1n))) {
        return gsDrop(gsTrailersOnly(st, sid, 13n, ("unary request must carry exactly one message, got " + al_str(al_len(frames))), new Map()), sid);
      } else if (al_truthy(pb.grpcframeCompressed(head(frames)))) {
        return gsDrop(gsTrailersOnly(st, sid, 13n, "compressed message without grpc-encoding", new Map()), sid);
      } else if ((al_len(pb.grpcframePayload(head(frames))) > grpcserveroptsMaxRecv(gsconnOpts(st)))) {
        return gsDrop(gsTrailersOnly(st, sid, 8n, "request exceeds max receive message size", new Map()), sid);
      } else if ((gsBusyHandlers(st) >= grpcserveroptsMaxStreams(gsconnOpts(st)))) {
        return gsDrop(gsTrailersOnly(st, sid, 14n, "too many in-flight handlers", new Map()), sid);
      } else {
        const md = gsHandlerMd(st, gsstreamHeaders(s0));
        if (al_truthy(gsExpiredP(s0, net.acrMonotonicNs()))) {
          return gsExpire(st, sid, s0);
        } else {
          return gsStartHandler(st, sid, s0, pb.grpcframePayload(head(frames)), md);
        }
      }
    }
    return null;
  }

  /**
   * Dispatch a stream whose request is complete; releases buffered request bytes before running the
   * handler. Only a started handler counts as idle-budget progress.
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsDispatch(st: GsConn, sid: bigint, s: GsStream): GsConn {
    const nbuf = gs.grpcBufSub(gsconnBufBytes(st), gsstreamRecvBytes(s));
    const s0 = gsstreamWithRecvBytes(gsstreamWithChunks(s, null), 0n);
    const st0 = gsPut(gsconnWithBufBytes(st, nbuf), sid, s0);
    if (al_truthy(gsExpiredP(s0, net.acrMonotonicNs()))) {
      return gsExpire(st0, sid, s0);
    } else {
      return gsDispatchBody(st0, sid, s0, bytesConcat(reverse(gsstreamChunks(s))));
    }
  }

  /**
   * Open a validated new stream: answer HTTP and gRPC protocol errors at once, otherwise record it
   * (dispatching immediately when the HEADERS already ended the stream).
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsOpenStream(st: GsConn, sid: bigint, pairs: readonly [string, string][], es: boolean, atNs: bigint): GsConn | null {
    const r = gc.gsReqHdrs(pairs);
    const ps = gc.gsreqhdrsPseudo(r);
    const hs = gc.gsreqhdrsHeaders(r);
    const path = al_map_get_or(ps, ":path", "");
    const tmoS = al_map_get_or(hs, "grpc-timeout", "");
    const enc = al_map_get_or(hs, "grpc-encoding", "identity");
    const clen = gc.gsHdrClen(hs);
    if ((!(al_equal(gc.gsreqhdrsErr(r), "")))) {
      return gsResetChecked(st, sid, 1n);
    } else if ((al_truthy(es) && (clen > 0n))) {
      return gsResetChecked(st, sid, 1n);
    } else if ((!(al_equal((ps.get(":method") ?? null), "POST")))) {
      return gsRejectHttp(st, sid, es, 405n);
    } else if ((!(al_truthy(gc.grpcContentTypeP(al_map_get_or(hs, "content-type", "")))))) {
      return gsRejectHttp(st, sid, es, 415n);
    } else if ((!(al_equal(al_map_get_or(hs, "te", ""), "trailers")))) {
      return gsReject(st, sid, es, 13n, "te: trailers required");
    } else if ((!(al_equal(enc, "identity")))) {
      return gsReject(st, sid, es, 12n, ("unsupported grpc-encoding " + enc));
    } else if ((hs.has("grpc-timeout") && (grpcParseTimeout(tmoS) < 0n))) {
      return gsReject(st, sid, es, 13n, "malformed grpc-timeout");
    } else if ((!gsconnRoutesPaths(st).has(path))) {
      return gsReject(st, sid, es, 12n, ("unknown method " + path));
    } else {
      const streamIn = al_bool(((gsconnRoutesPaths(st).get(path) ?? null) === 2n));
      const s = makeGsstream(
        path,
        hs,
        null,
        0n,
        gsStreamWindow(),
        0n,
        es,
        null,
        gsconnPeerInitWin(st),
        null,
        null,
        0n,
        0n,
        null,
        null,
        null,
        gsDeadline(st, hs, atNs),
        atNs,
        clen,
        0n,
        makeGsinstate(streamIn, gs.grpcInputEmpty(), gs.mqEmpty(), null, null)
      );
      const st1 = gsPut(st, sid, s);
      if (((!al_truthy(streamIn)) && (clen > al_wrap((grpcserveroptsMaxRecv(gsconnOpts(st)) + 5n))))) {
        return gsReject(st1, sid, es, 8n, "request exceeds max receive message size");
      } else if (al_truthy(gsExpiredP(s, net.acrMonotonicNs()))) {
        return gsExpire(st1, sid, s);
      } else if (al_truthy(streamIn)) {
        if ((gsBusyHandlers(st1) >= grpcserveroptsMaxStreams(gsconnOpts(st1)))) {
          return gsReject(st1, sid, es, 14n, "too many in-flight handlers");
        } else {
          return gsStartHandler(st1, sid, s, "", gsHandlerMd(st1, hs));
        }
      } else if (al_truthy(es)) {
        return gsDispatch(st1, sid, s);
      } else {
        return st1;
      }
    }
  }

  /** Decode before admitting the stream, since all header blocks share a dynamic table. */
  // local
  /** @caps (!io !actors !e !try) */
  function gsFinishHeaders(st: GsConn, sid: bigint, block: string, es: boolean, atNs: bigint): GsConn | null {
    const __xar_m = gc.gsHpackDecode(gsconnDec(st), block, 0n, 0n, 0n, 0n, null);
    if (false) {
      return gsFatal(st, 9n, detail);
    }
    if (false) {
      const st1 = gsconnWithDec(st, dec1);
      const ss = gsconnStreams(st1);
      if (ss.has(sid)) {
        const s = (ss.get(sid) ?? null);
        if (al_truthy(gsstreamRemoteClosed(s))) {
          return gsResetChecked(st1, sid, 5n);
        } else if ((!al_truthy(es))) {
          return gsResetChecked(st1, sid, 1n);
        } else if ((!(al_equal(gc.gsreqhdrsErr(gc.gsParseHdrs(pairs, true, null, gc.makeGsreqhdrs("", new Map(), new Map()), new Map())), "")))) {
          return gsResetChecked(st1, sid, 1n);
        } else if (((gsstreamClen(s) >= 0n) && (!(gsstreamDataBytes(s) === gsstreamClen(s))))) {
          return gsResetChecked(st1, sid, 1n);
        } else if (al_truthy(gsstreamFinished(s))) {
          return gsPut(st1, sid, gsstreamWithRemoteClosed(s, true));
        } else if (al_truthy(gsinstateActive(gsstreamIn(s)))) {
          return gsOnDataStream(st1, sid, s, "", 0n, true, atNs);
        } else {
          const s1 = gsstreamWithRemoteClosed(s, true);
          return gsDispatch(gsPut(st1, sid, s1), sid, s1);
        }
      } else if (((sid & 1n) === 0n)) {
        return gsFatal(st1, 1n, "even stream id from client");
      } else if ((sid <= gsconnLastSid(st1))) {
        return gsFatal(st1, 1n, "HEADERS on closed or non-increasing stream ID");
      } else {
        const st2 = gsconnWithFlood(gsconnWithLastSid(st1, sid), gc.gsFloodOpen(gsconnFlood(st1)));
        if (al_truthy(gsconnGoawayIn(st2))) {
          return gsResetChecked(st2, sid, 7n);
        } else if (((al_len(gsconnStreams(st2)) >= grpcserveroptsMaxStreams(gsconnOpts(st2))) ||
          (gsBusyHandlers(st2) >= grpcserveroptsMaxStreams(gsconnOpts(st2))))) {
          return gsResetChecked(st2, sid, 7n);
        } else {
          return gsOpenStream(st2, sid, pairs, es, atNs);
        }
      }
    }
    return null;
  }

  /** Handle HEADERS: start a CONTINUATION sequence or finish the block now. */
  // local
  /** @caps (!io !actors !e !try) */
  function gsOnHeaders(st: GsConn, frame: h2.H2frame, atNs: bigint): GsConn | null {
    const flags = h2.h2frameFlags(frame);
    const sid = h2.h2frameStreamId(frame);
    const es = al_bool((!((flags & 1n) === 0n)));
    const block = gc.stripHeaders(flags, h2.h2framePayload(frame));
    if (((flags & 4n) === 0n)) {
      return gsconnWithContAt(
        gsconnWithContEs(gsconnWithContChunks(gsconnWithContSid(st, sid), [block]), es),
        atNs
      );
    } else {
      return gsFinishHeaders(st, sid, block, es, atNs);
    }
  }

  /**
   * Handle a frame while a header block is open: only CONTINUATION on the same stream is legal, and
   * blocks over 64 frames or 256 KiB are refused (ENHANCE_YOUR_CALM).
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsOnContinuation(st: GsConn, frame: h2.H2frame): GsConn | null {
    const sid = gsconnContSid(st);
    if (((!(h2.h2frameFtype(frame) === 9n)) || (!(h2.h2frameStreamId(frame) === sid)))) {
      return gsFatal(st, 1n, "expected CONTINUATION");
    } else {
      const chunks = cons(h2.h2framePayload(frame), gsconnContChunks(st));
      if (((al_len(chunks) > 64n) || (gc.chunksLen(chunks, 0n) > 262144n))) {
        return gsFatal(st, 11n, "header block too large");
      } else if (((h2.h2frameFlags(frame) & 4n) === 0n)) {
        return gsconnWithContChunks(st, chunks);
      } else {
        const es = gsconnContEs(st);
        return gsFinishHeaders(gsconnWithContEs(gsconnWithContChunks(gsconnWithContSid(st, 0n), null), null), sid, bytesConcat(reverse(chunks)), es, gsconnContAt(st));
      }
    }
  }

  /** Credit the connection receive window once a quarter of it has been consumed. */
  // local
  /** @caps !e */
  function gsCreditConn(st: GsConn, n: bigint): GsConn {
    const un = al_wrap((gsconnConnUnacked(st) + n));
    if ((un >= al_wrap(al_div(gsConnWindow(), 4n)))) {
      return gsPush(gsconnWithConnUnacked(gsconnWithConnRecvWin(st, al_wrap((gsconnConnRecvWin(st) + un))), 0n), h2.acrH2FrameWindowUpdate(0n, un));
    } else {
      return gsconnWithConnUnacked(st, un);
    }
  }

  /**
   * Request body bytes that count as one unit of idle-budget progress, so a 1-byte trickle cannot
   * keep an otherwise idle connection alive.
   */
  // local
  function gsRxUnit(): bigint {
    return 16384n;
  }

  /** Record one progress event (first SETTINGS, handler start or finish, response DATA, request body). */
  // local
  /** @caps !e */
  function gsBump(st: GsConn): GsConn {
    return gsconnWithActivity(st, al_wrap((gsconnActivity(st) + 1n)));
  }

  /** Count accepted request body bytes, recording progress once per gs-rx-unit bytes. */
  // local
  /** @caps !e */
  function gsRxCredit(st: GsConn, n: bigint): GsConn {
    const total = al_wrap((gsconnRxProgress(st) + n));
    if ((total >= gsRxUnit())) {
      return gsBump(gsconnWithRxProgress(st, 0n));
    } else {
      return gsconnWithRxProgress(st, total);
    }
  }

  /**
   * Feed DATA bytes into a streaming-input (client-stream or bidi) stream in O(1) amortized queue time,
   * enforcing the per-connection buffered request cap and waking a pull waiter or failing on framing error.
   */
  // local
  /** @caps (!io !actors !try !e) */
  function gsOnDataStream(st: GsConn, sid: bigint, s: GsStream, data: string, n: bigint, es: boolean, atNs: bigint): GsConn | null {
    const in_ = gsstreamIn(s);
    const pw = gsinstateWaiter(in_);
    const baseBuf = gs.grpcBufSub(gsconnBufBytes(st), gsstreamRecvBytes(s));
    if (((pw === null) && (al_wrap((gsconnBufBytes(st) + al_len(data))) > gs.grpcMaxConnBuf()))) {
      return gsResetChecked(st, sid, 11n);
    } else {
      const fr = gs.grpcFeedFrames(gsinstateBuf(in_), data, grpcserveroptsMaxRecv(gsconnOpts(st)), es);
      const ferr = gs.grpcfeedresErr(fr);
      const mq1 = gs.mqPushList(gsinstateMsgs(in_), gs.grpcfeedresMsgs(fr));
      const deliverMsg = (al_bool((!(pw === null))) && al_bool((!al_truthy(gs.mqEmptyP(mq1)))));
      const deliverErr = (
        al_bool((!al_truthy(deliverMsg))) &&
        (al_bool((!(pw === null))) && al_bool((!(ferr === null))))
      );
      const deliverEof = (
        (!al_truthy(deliverMsg))
          ? ((!al_truthy(deliverErr)) ? ((!(pw === null)) ? es : null) : null)
          : null
      );
      const popRes = (al_truthy(deliverMsg) ? gs.mqPop(mq1) : cons(null, mq1));
      const popM = head(popRes);
      const newHeld = gs.grpcInBuffered(gs.grpcfeedresBuf(fr), tail(popRes));
      const nbuf = al_wrap((baseBuf + newHeld));
      if ((nbuf > gs.grpcMaxConnBuf())) {
        return gsResetChecked(st, sid, 11n);
      } else {
        const in1 = makeGsinstate(
          true,
          gs.grpcfeedresBuf(fr),
          tail(popRes),
          ((gsinstateErr(in_) === null) ? ferr : gsinstateErr(in_)),
          ((al_truthy(deliverMsg) || al_truthy(deliverErr) || al_truthy(deliverEof)) ? null : pw)
        );
        const s1 = gsstreamWithIn(
          gsstreamWithRxAt(
            gsstreamWithRemoteClosed(
              gsstreamWithUnacked(
                gsstreamWithRecvWin(gsstreamWithRecvBytes(s, newHeld), al_wrap((gsstreamRecvWin(s) - n))),
                al_wrap((gsstreamUnacked(s) + n))
              ),
              es
            ),
            ((al_len(data) > 0n) ? atNs : gsstreamRxAt(s))
          ),
          in1
        );
        const st1 = gsCreditStreamIn(gsPut(gsRxCredit(gsconnWithBufBytes(st, nbuf), al_len(data)), sid, s1), sid);
        if ((al_truthy(deliverMsg) && (!(pw === null)) && (!(popM === null)))) {
          gsAckPull(pw, gs.grpcrecvmsg(popM));
        } else if ((al_truthy(deliverErr) && (!(pw === null)) && (!(ferr === null)))) {
          gsAckPull(pw, gs.grpcrecverr(head(ferr), tail(ferr)));
        } else if ((al_truthy(deliverEof) && (!(pw === null)))) {
          gsAckPull(pw, gs.grpcrecveof());
        } else {
          null;
        }
        if ((!(ferr === null))) {
          return gsOnFinish(st1, sid, head(ferr), tail(ferr), "", null, new Map());
        } else {
          return st1;
        }
      }
    }
  }

  /**
   * Handle DATA: enforce connection and stream receive windows, per-stream and per-connection request
   * buffer caps, content-length, and stream state; buffer the body (or decode incrementally) and dispatch on END_STREAM.
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsOnData(st: GsConn, frame: h2.H2frame, atNs: bigint): GsConn | null {
    const sid = h2.h2frameStreamId(frame);
    const flags = h2.h2frameFlags(frame);
    const payload = h2.h2framePayload(frame);
    const n = al_len(payload);
    const es = al_bool((!((flags & 1n) === 0n)));
    const cwin = al_wrap((gsconnConnRecvWin(st) - n));
    if ((cwin < 0n)) {
      return gsFatal(st, 3n, "connection receive window exceeded");
    } else {
      const st0 = gsCreditConn(gsconnWithConnRecvWin(st, cwin), n);
      const ss = gsconnStreams(st0);
      const s0 = al_map_get_or(ss, sid, null);
      if (((s0 === null) && al_truthy(gsIdleSidP(st0, sid)))) {
        return gsFatal(st0, 1n, "DATA on idle stream");
      } else if ((s0 === null)) {
        return st0;
      } else if (al_truthy(gsstreamRemoteClosed(s0))) {
        return gsResetChecked(st0, sid, 5n);
      } else if ((al_wrap((gsstreamRecvWin(s0) - n)) < 0n)) {
        return gsResetChecked(st0, sid, 3n);
      } else if (al_truthy(gsstreamFinished(s0))) {
        return gsPut(st0, sid, gsstreamWithRemoteClosed(gsstreamWithRecvWin(s0, al_wrap((gsstreamRecvWin(s0) - n))), es));
      } else {
        const data = gc.stripData(flags, payload);
        const dlen = al_len(data);
        const dtot = al_wrap((gsstreamDataBytes(s0) + dlen));
        const clen = gsstreamClen(s0);
        const s = gsstreamWithDataBytes(s0, dtot);
        if (((clen >= 0n) && ((dtot > clen) || (al_truthy(es) && (!(dtot === clen)))))) {
          return gsResetChecked(st0, sid, 1n);
        } else if (al_truthy(gsinstateActive(gsstreamIn(s)))) {
          return gsOnDataStream(st0, sid, s, data, n, es, atNs);
        } else {
          const total = al_wrap((gsstreamRecvBytes(s) + dlen));
          const nbuf = al_wrap((gsconnBufBytes(st0) + dlen));
          if ((total > al_wrap((grpcserveroptsMaxRecv(gsconnOpts(st0)) + 5n)))) {
            return gsReject(st0, sid, es, 8n, "request exceeds max receive message size");
          } else if ((nbuf > gs.grpcMaxConnBuf())) {
            return gsResetChecked(st0, sid, 11n);
          } else {
            const un = al_wrap((gsstreamUnacked(s) + n));
            const credit = (al_bool((!al_truthy(es))) && al_bool((un >= al_wrap(al_div(gsStreamWindow(), 4n)))));
            const s1 = gsstreamWithRxAt(
              gsstreamWithRemoteClosed(
                gsstreamWithUnacked(
                  gsstreamWithRecvWin(
                    gsstreamWithRecvBytes(
                      gsstreamWithChunks(s, ((dlen > 0n) ? cons(data, gsstreamChunks(s)) : gsstreamChunks(s))),
                      total
                    ),
                    al_wrap((al_wrap((gsstreamRecvWin(s) - n)) + (al_truthy(credit) ? un : 0n)))
                  ),
                  (al_truthy(credit) ? 0n : un)
                ),
                es
              ),
              ((dlen > 0n) ? atNs : gsstreamRxAt(s))
            );
            const st1 = gsPut(gsRxCredit(gsconnWithBufBytes(
              (al_truthy(credit) ? gsPush(st0, h2.acrH2FrameWindowUpdate(sid, un)) : st0),
              nbuf
            ), dlen), sid, s1);
            if (al_truthy(es)) {
              return gsDispatch(st1, sid, s1);
            } else {
              return st1;
            }
          }
        }
      }
    }
  }

  /** Maximum send window across active server streams (or -2^32 when none are open). */
  // local
  function gsMaxWin(ss: ReadonlyMap<bigint, GsStream>, ks: readonly bigint[], best: bigint): bigint {
    if ((ks === null)) {
      return best;
    } else {
      const w = gsstreamSendWin((ss.get(head(ks)) ?? null));
      return gsMaxWin(ss, tail(ks), ((w > best) ? w : best));
    }
  }

  /** Add delta to every stream send window in one linear pass (overflow already checked against peak). */
  // local
  function gsAdjustWins(ss: ReadonlyMap<bigint, GsStream>, ks: readonly bigint[], delta: bigint): ReadonlyMap<bigint, GsStream> {
    if ((ks === null)) {
      return ss;
    } else {
      const s = (ss.get(head(ks)) ?? null);
      const nw = al_wrap((gsstreamSendWin(s) + delta));
      return gsAdjustWins(mapPut(ss, head(ks), gsstreamWithSendWin(s, nw)), tail(ks), delta);
    }
  }

  /** Apply peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning the first error code or 0. */
  // local
  /** @caps !e */
  function gsSettingsLoop(st: GsConn, p: string, _off: bigint): GsSet {
    const ss = gsconnStreams(st);
    const oldIw = gsconnPeerInitWin(st);
    const mw = (
      al_truthy(gc.grpcSettingsHasIwsP(p, 0n, al_len(p)))
        ? gsMaxWin(ss, mapKeys(ss), -4294967296n)
        : -4294967296n
    );
    const res = gc.grpcParseSettings(p, oldIw, mw, gsconnPeerMaxFrame(st), 0n, null);
    const err = gc.grpcsettingsErr(res);
    if ((!(err === 0n))) {
      return makeGsset(err, st);
    } else {
      const enc0 = gsconnEnc(st);
      const enc1 = (
        al_truthy(gc.grpcsettingsHasHt(res))
          ? h2.acrH2HpackSetProtoMax(
            h2.acrH2HpackSetProtoMax(enc0, gc.grpcsettingsMinHt(res)),
            gc.grpcsettingsHt(res)
          )
          : enc0
      );
      const iw = gc.grpcsettingsIw(res);
      const delta = al_wrap((iw - oldIw));
      const ss1 = ((delta === 0n) ? ss : gsAdjustWins(ss, mapKeys(ss), delta));
      return makeGsset(
        0n,
        gsconnWithPeerMaxFrame(
          gsconnWithPeerInitWin(gsconnWithStreams(gsconnWithEnc(st, enc1), ss1), iw),
          gc.grpcsettingsMf(res)
        )
      );
    }
  }

  /**
   * True for a stream ID that is still idle: every even ID (the server never pushes) and every odd ID
   * above the highest one the client opened (RFC 9113 Sections 5.1 and 5.1.1).
   */
  // local
  /** @caps !e */
  function gsIdleSidP(st: GsConn, sid: bigint): boolean {
    return (al_bool(((sid & 1n) === 0n)) || al_bool((sid > gsconnLastSid(st))));
  }

  /** Handle WINDOW_UPDATE for the connection or one stream, then send any DATA it unblocked. */
  // local
  /** @caps (!io !actors !try !e) */
  function gsOnWindowUpdate(st: GsConn, sid: bigint, inc: bigint): GsConn | null {
    const ss = gsconnStreams(st);
    if (((inc === 0n) && (sid === 0n))) {
      return gsFatal(st, 1n, "zero connection WINDOW_UPDATE");
    } else if (((inc === 0n) && (!ss.has(sid)) && al_truthy(gsIdleSidP(st, sid)))) {
      return gsFatal(st, 1n, "WINDOW_UPDATE on idle stream");
    } else if ((inc === 0n)) {
      return gsResetChecked(st, sid, 1n);
    } else if ((sid === 0n)) {
      const nw = al_wrap((gsconnConnSendWin(st) + inc));
      if ((nw > 2147483647n)) {
        return gsFatal(st, 3n, "connection window overflow");
      } else {
        return gsDrain(gsconnWithConnSendWin(st, nw));
      }
    } else if (ss.has(sid)) {
      const nw = al_wrap((gsstreamSendWin((ss.get(sid) ?? null)) + inc));
      if ((nw > 2147483647n)) {
        return gsResetChecked(st, sid, 3n);
      } else {
        return gsDrain(gsPut(st, sid, gsstreamWithSendWin((ss.get(sid) ?? null), nw)));
      }
    } else if (al_truthy(gsIdleSidP(st, sid))) {
      return gsFatal(st, 1n, "WINDOW_UPDATE on idle stream");
    } else {
      return st;
    }
  }

  /** Dispatch one validated frame by type; nil means the connection was torn down. */
  // local
  /** @caps (!io !actors !e !try) */
  function gsOnFrame(st: GsConn, frame: h2.H2frame, atNs: bigint): GsConn | null {
    const ftype = h2.h2frameFtype(frame);
    const flags = h2.h2frameFlags(frame);
    const sid = h2.h2frameStreamId(frame);
    const payload = h2.h2framePayload(frame);
    if ((!(gsconnContSid(st) === 0n))) {
      return gsOnContinuation(st, frame);
    } else if (((!al_truthy(gsconnGotSettings(st))) && (!((ftype === 4n) && ((flags & 1n) === 0n))))) {
      return gsFatal(st, 1n, "first frame must be SETTINGS");
    } else if ((ftype === 0n)) {
      return gsOnData(st, frame, atNs);
    } else if ((ftype === 1n)) {
      return gsOnHeaders(st, frame, atNs);
    } else if ((ftype === 3n)) {
      if (((!gsconnStreams(st).has(sid)) && al_truthy(gsIdleSidP(st, sid)))) {
        return gsFatal(st, 1n, "RST_STREAM on idle stream");
      } else {
        const fl = gc.gsFloodReset(gsconnFlood(st));
        if ((fl === null)) {
          return gsFatal(st, 11n, "rapid reset flood");
        } else {
          return gsDrop(gsconnWithFlood(st, fl), sid);
        }
      }
    } else if ((ftype === 4n)) {
      if ((!((flags & 1n) === 0n))) {
        return st;
      } else {
        const fl = gc.gsFloodCtl(gsconnFlood(st));
        if ((fl === null)) {
          return gsFatal(st, 11n, "control frame flood");
        } else {
          const r = gsSettingsLoop(gsconnWithFlood(
            (al_truthy(gsconnGotSettings(st)) ? st : gsBump(gsconnWithGotSettings(st, true))),
            fl
          ), payload, 0n);
          if ((gssetErr(r) === 0n)) {
            return gsDrain(gsPush(gssetSt(r), h2.acrH2FrameSettingsAck()));
          } else {
            return gsFatal(st, gssetErr(r), "invalid SETTINGS");
          }
        }
      }
    } else if ((ftype === 5n)) {
      return gsFatal(st, 1n, "PUSH_PROMISE from client");
    } else if ((ftype === 6n)) {
      if ((!((flags & 1n) === 0n))) {
        return st;
      } else {
        const fl = gc.gsFloodCtl(gsconnFlood(st));
        if ((fl === null)) {
          return gsFatal(st, 11n, "control frame flood");
        } else {
          return gsPush(gsconnWithFlood(st, fl), h2.acrH2FramePing(payload, true));
        }
      }
    } else if ((ftype === 7n)) {
      return gsconnWithGoawayIn(st, true);
    } else if ((ftype === 8n)) {
      return gsOnWindowUpdate(st, sid, (gc.rdU32(payload, 0n) & 2147483647n));
    } else if ((ftype === 9n)) {
      return gsFatal(st, 1n, "unexpected CONTINUATION");
    } else {
      return st;
    }
  }

  /** Cancel every live handler watcher and release every waiting emit. */
  // local
  /** @caps (!actors !e) */
  function gsCancelAll(st: GsConn, ks: readonly bigint[]): boolean {
    if ((ks === null)) {
      return true;
    } else {
      gsDrop(st, head(ks));
      return gsCancelAll(st, tail(ks));
    }
  }

  /** Reset the wire batch after a successful write without copying an already-empty state. */
  // local
  /** @caps !e */
  function gsClearOut(st: GsConn): GsConn {
    if ((gsconnWbuf(st) === null)) {
      return st;
    } else {
      return gsconnWithWbytes(gsconnWithWbuf(st, null), 0n);
    }
  }

  /** Flush the output buffer under budget ms (at least 1). */
  // local
  /** @caps (!io !actors !try !e) */
  function gsWriteOutMs(st: GsConn, ms: bigint): boolean {
    const wb = gsconnWbuf(st);
    if ((wb === null)) {
      return true;
    } else {
      return gs.gsWriteLoopImpl(gsconnTr(st), bytesConcat(reverse(wb)), 0n, ((ms < 1n) ? 1n : ms));
    }
  }

  /** Try to deliver already queued frames on input failure without holding teardown behind a slow peer. */
  // local
  /** @caps (!io !actors !try !e) */
  function gsInputClosed(st: GsConn): GsConn | null {
    gsWriteOutMs(st, 1000n);
    gsShutdown(st);
    return null;
  }

  /** Flush the output buffer: bounded by the preface deadline until SETTINGS arrived, then 10 s per chunk. */
  // local
  /** @caps (!io !actors !try !e) */
  function gsWriteOut(st: GsConn): boolean {
    return gsWriteOutMs(st, (
      al_truthy(gsconnGotSettings(st))
        ? 10000n
        : gc.msUntil(gsconnPrefaceUntil(st), net.acrMonotonicNs())
    ));
  }

  /** Tear the connection down: cancel handlers, stop idle watchers and close the transport exactly once. */
  // local
  /** @caps (!io !actors !try !e) */
  function gsShutdown(st: GsConn): boolean {
    gsCancelAll(st, mapKeys(gsconnStreams(st)));
    gsStopIdle(gsconnIdle(st));
    return gt.trClose(gsconnTr(st));
  }

  /** Stop every idle pooled watcher. */
  // local
  /** @caps !actors */
  function gsStopIdle(ws: readonly Pid<GsWatchMsg>[]): boolean {
    if ((ws === null)) {
      return true;
    } else {
      send(head(ws), GsWatchCancel(0n));
      return gsStopIdle(tail(ws));
    }
  }

  /**
   * Connection error: queue GOAWAY with code and detail, write it (1 s budget: the peer may be the
   * reason the connection is going away), and tear down (always nil).
   */
  // local
  /** @caps (!io !actors !try !e) */
  function gsFatal(st: GsConn, code: bigint, detail: string): GsConn | null {
    const st1 = gsPush(st, h2.acrH2FrameGoaway(gsconnLastSid(st), code, detail));
    gsWriteOutMs(st1, 1000n);
    gsShutdown(st1);
    return null;
  }

  /** Idle budget of a connection in nanoseconds. */
  // local
  /** @caps !e */
  function gsIdleNs(st: GsConn): bigint {
    return al_wrap((grpcserveroptsIdleMs(gsconnOpts(st)) * 1000000n));
  }

  /** True for a stream still waiting for its request (no END_STREAM yet, so no handler). */
  // local
  function gsAwaitingP(s: GsStream): boolean {
    return (al_bool((!al_truthy(gsstreamRemoteClosed(s)))) && al_bool((gsstreamWatcher(s) === null)));
  }

  /** True for an incomplete request that received no bytes for the idle budget. */
  // local
  function gsStalledP(s: GsStream, now: bigint, idleNs: bigint): boolean {
    return (al_truthy(gsAwaitingP(s)) ? al_bool((al_wrap((gsstreamRxAt(s) + idleNs)) <= now)) : null);
  }

  /** Expire all due RPCs and cancel stalled requests before processing another frame or handler output. */
  // local
  /** @caps (!actors !e) */
  function gsExpireDue(st: GsConn, keys: readonly bigint[], now: bigint): GsConn {
    if ((keys === null)) {
      return st;
    } else {
      const sid = head(keys);
      const s = (gsconnStreams(st).get(sid) ?? null);
      return gsExpireDue((al_truthy(gsExpiredP(s, now)) ? gsExpire(st, sid, s) : (al_truthy(gsStalledP(s, now, gsIdleNs(st))) ? (
        al_truthy(gsstreamRespStarted(s))
          ? gsReset(st, sid, 8n)
          : gsReject(st, sid, null, 1n, "request idle timeout")
      ) : st)), tail(keys), now);
    }
  }

  /** Recheck expiry after a blocking receive, before accepting new work for any stream. */
  // local
  /** @caps (!io !actors !e) */
  function gsCheckDeadlines(st: GsConn): GsConn {
    return gsExpireDue(st, mapKeys(gsconnStreams(st)), net.acrMonotonicNs());
  }

  /** Bound the next blocking operation by the earliest RPC deadline or stalled-request cutoff. */
  // local
  function gsNextDeadline(streams: ReadonlyMap<bigint, GsStream>, keys: readonly bigint[], until: bigint, idleNs: bigint): bigint {
    if ((keys === null)) {
      return until;
    } else {
      const s = (streams.get(head(keys)) ?? null);
      const d = gsstreamDeadline(s);
      const u1 = ((d > 0n) ? gc.imin(until, d) : until);
      const u2 = (al_truthy(gsAwaitingP(s)) ? gc.imin(u1, al_wrap((gsstreamRxAt(s) + idleNs))) : u1);
      return gsNextDeadline(streams, tail(keys), u2, idleNs);
    }
  }

  /** True when some stream's handler is still running: the connection then never counts as idle. */
  // local
  function gsBusyP(streams: ReadonlyMap<bigint, GsStream>, keys: readonly bigint[]): boolean {
    if ((keys === null)) {
      return null;
    } else if (al_truthy((() => {
      const s = (streams.get(head(keys)) ?? null);
      return (al_bool((!(gsstreamWatcher(s) === null))) && al_bool((!al_truthy(gsstreamFinished(s)))));
    })())) {
      return true;
    } else {
      return gsBusyP(streams, tail(keys));
    }
  }

  /** Retract a timed-out emit, leaving a later emit's waiter untouched. */
  // local
  /** @caps (!actors !e) */
  function gsCancelEmit(st: GsConn, sid: bigint, token: bigint): GsConn {
    const s = al_map_get_or(gsconnStreams(st), sid, null);
    if ((s === null)) {
      return st;
    } else {
      const w = gsstreamWaiter(s);
      if (((!(w === null)) && (tail(w) === token))) {
        return gsReset(st, sid, 8n);
      } else {
        return st;
      }
    }
  }

  /**
   * Forget a watcher that exited, freeing its in-flight slot. A stream it was still running fails with UNKNOWN,
   * so a stream handed to a watcher that died first never waits for its deadline.
   */
  // local
  /** @caps (!actors !e) */
  function gsWatcherDown(st: GsConn, w: Pid<GsWatchMsg>): GsConn {
    if ((!gsconnWatchers(st).has(w))) {
      return st;
    } else {
      const sid = (gsconnWatchers(st).get(w) ?? null);
      const st1 = gsconnWithIdle(
        gsconnWithWatchers(st, mapDel(gsconnWatchers(st), w)),
        gsWithout(gsconnIdle(st), w, null)
      );
      const s = al_map_get_or(gsconnStreams(st1), sid, null);
      if (((s === null) || (!(al_equal(gsstreamWatcher(s), w))))) {
        return st1;
      } else {
        return gsOnFinish(gsDetach(st1, sid, w), sid, 2n, "handler crashed", "", null, new Map());
      }
    }
  }

  /** ws without w. */
  // local
  function gsWithout(ws: readonly Pid<GsWatchMsg>[], w: Pid<GsWatchMsg>, acc: readonly Pid<GsWatchMsg>[]): readonly Pid<GsWatchMsg>[] {
    if ((ws === null)) {
      return reverse(acc);
    } else if (al_equal(head(ws), w)) {
      return gsWithout(tail(ws), w, acc);
    } else {
      return gsWithout(tail(ws), w, cons(head(ws), acc));
    }
  }

  /**
   * Coalesce small writes across ready events in FIFO order, without waiting for more work. The
   * turn and byte caps bound control-frame delay; a full TLS plaintext record flushes immediately.
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsLoop(st: GsConn, reader: Pid<GsReadAck>, seen: bigint, turn: bigint): string {
    const now = net.acrMonotonicNs();
    const init = al_bool((!al_truthy(gsconnGotSettings(st))));
    const inCont = al_bool((!(gsconnContSid(st) === 0n)));
    const contUntil = (al_truthy(inCont) ? al_wrap((gsconnContAt(st) + 2000000000n)) : 0n);
    const s0 = gsExpireDue(st, mapKeys(gsconnStreams(st)), now);
    const sendable = gsSendableP(s0, mapKeys(gsconnStreams(s0)));
    const s1 = (al_truthy(sendable) ? gsDrain(s0) : s0);
    const ss = gsconnStreams(s1);
    const keys = mapKeys(ss);
    const busy = gsBusyP(ss, keys);
    const s = ((al_truthy(busy) || (!(gsconnActivity(s1) === seen))) ? gsconnWithProgressAt(s1, now) : s1);
    const idleNs = gsIdleNs(s);
    const idleAt = al_wrap((gsconnProgressAt(s) + idleNs));
    const baseUntil = (al_truthy(init) ? gsconnPrefaceUntil(s) : idleAt);
    const batch = (
      al_bool((turn > 0n)) &&
      (al_bool((gsconnWbytes(s) > 0n)) && al_bool((gsconnWbytes(s) < 16384n)))
    );
    const until = (
      (al_truthy(batch) || (al_truthy(sendable) && al_truthy(gsSendableP(s, keys))))
        ? now
        : gsNextDeadline(ss, keys, (al_truthy(inCont) ? gc.imin(baseUntil, contUntil) : baseUntil), idleNs)
    );
    if ((al_truthy(init) && (now >= gsconnPrefaceUntil(s)))) {
      gsShutdown(s);
      return sym("preface-timeout");
    } else if ((al_truthy(inCont) && (now >= contUntil))) {
      gsFatal(s, 1n, "header block timeout");
      return sym("header-timeout");
    } else if (((!al_truthy(init)) && (!al_truthy(busy)) && (now >= idleAt))) {
      gsFatal(s, 0n, "idle timeout");
      return sym("idle-timeout");
    } else if (((!al_truthy(batch)) && (!al_truthy(gsWriteOut(s))))) {
      gsShutdown(s);
      return sym("write-failed");
    } else {
      const s2: GsConn = (al_truthy(batch) ? s : gsClearOut(s));
      const r: GsConn | null = (() => {
        const __xar_msg = recvTimeout(gc.msUntil(until, net.acrMonotonicNs())); // recv-match
        if (__xar_msg === null) {
          if ((!al_truthy(batch))) {
            return s2;
          } else if (al_truthy(gsWriteOut(s2))) {
            return gsClearOut(s2);
          } else {
            gsShutdown(s2);
            return null;
          }
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsInFrame")) {
            const frame = __xar_m.frame;
            const atNs = __xar_m.atNs;
            if (al_truthy(gt.grpcSend(reader, GsReadNext()))) {
              return gsOnFrame(gsCheckDeadlines(s2), frame, atNs);
            } else {
              return gsInputClosed(s2);
            }
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsInEnd")) {
            const code = __xar_m.code;
            const detail = __xar_m.detail;
            if ((code === 0n)) {
              return gsInputClosed(s2);
            } else {
              return gsFatal(s2, code, detail);
            }
          }
          if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
            const p = head(tail(__xar_m));
            if (al_equal(p, reader)) {
              return gsInputClosed(s2);
            }
          }
          if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
            const p = head(tail(__xar_m));
            return gsWatcherDown(s2, p);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsEmit")) {
            const sid = __xar_m.sid;
            const data = __xar_m.data;
            const replyTo = __xar_m.replyTo;
            const token = __xar_m.token;
            return gsOnEmit(gsCheckDeadlines(s2), sid, data, replyTo, token);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsEmitCancel")) {
            const sid = __xar_m.sid;
            const token = __xar_m.token;
            return gsCancelEmit(s2, sid, token);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsPull")) {
            const sid = __xar_m.sid;
            const replyTo = __xar_m.replyTo;
            const token = __xar_m.token;
            return gsOnPull(gsCheckDeadlines(s2), sid, replyTo, token);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsPullCancel")) {
            const sid = __xar_m.sid;
            const token = __xar_m.token;
            return gsCancelPull(s2, sid, token);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsFinish")) {
            const sid = __xar_m.sid;
            const status = __xar_m.status;
            const message = __xar_m.message;
            const payload = __xar_m.payload;
            const unary = __xar_m.unary;
            const md = __xar_m.trailers;
            return gsOnFinish(gsFinishedBy(gsCheckDeadlines(s2), sid), sid, status, message, payload, unary, md);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsWatchIdle")) {
            const w = __xar_m.w;
            return gsWatcherIdle(s2, w);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsStop")) {
            return gsFatal(s2, 0n, "server shutdown");
          }
          return null;
        }
      })();
      if ((r === null)) {
        return sym("closed");
      } else if ((al_truthy(gsconnGoawayIn(r)) && (al_len(gsconnStreams(r)) === 0n))) {
        gsWriteOutMs(r, 1000n);
        gsShutdown(r);
        return sym("goaway");
      } else {
        return gsLoop(r, reader, gsconnActivity(s), (al_truthy(batch) ? al_wrap((turn - 1n)) : 8n));
      }
    }
  }

  /**
   * Run one server connection: spawn its frame reader, send SETTINGS and the connection window
   * increment, then enter the coordinator loop.
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsConnRun(tr: h2.H2transport, dispatch: GsDisp, paths: ReadonlyMap<string, bigint>, opts: GrpcServerOpts, peerCert: string): string {
    const me: Pid<GsMsg> = self();
    const now = net.acrMonotonicNs();
    const until = al_wrap((now + 2000000000n));
    const reader: Pid<GsReadAck> = spawn(
      (() => {
        monitor(me);
        gt.trWatch(tr);
        return gsReaderPreface(tr, "", me);
      }),
      null
    );
    const init = (h2.acrH2FrameSettings([cons(3n, grpcserveroptsMaxStreams(opts)), cons(4n, gsStreamWindow()), cons(6n, 65536n)]) + h2.acrH2FrameWindowUpdate(0n, al_wrap((gsConnWindow() - 65535n))));
    const st = makeGsconn(
      tr,
      h2.acrH2HpackNew(4096n),
      h2.acrH2HpackNew(4096n),
      new Map(),
      0n,
      0n,
      null,
      null,
      gsConnWindow(),
      0n,
      65535n,
      65535n,
      16384n,
      null,
      null,
      [init],
      al_len(init),
      dispatch,
      paths,
      opts,
      peerCert,
      until,
      0n,
      now,
      0n,
      0n,
      0n,
      new Map(),
      null,
      gc.gsFloodNew()
    );
    monitor(reader);
    return gsLoop(st, reader, 0n, 0n);
  }

  /** Live connections: coordinator pid to its transport (closed by the manager if the coordinator crashes). */
  export type GsConns = ReadonlyMap<Pid<GsMsg>, h2.H2transport>;

  /**
   * Server manager state: routes, bounds, live connections, and the count of acceptor loops (the h2c
   * accept loop or the TLS handshake pool) that have not reported done.
   */
  export interface GsMgr {
    readonly routesDispatch: GsDisp;
    readonly routesPaths: ReadonlyMap<string, bigint>;
    readonly opts: GrpcServerOpts;
    readonly conns: GsConns;
    readonly loops: bigint;
  }

  /** Live connections per server. */
  // local
  function gsConnCap(): bigint {
    return 256n;
  }

  /** Ask every connection coordinator to stop. */
  // local
  /** @caps (!actors !try) */
  function gsStopConns(ks: readonly Pid<GsMsg>[]): boolean {
    if ((ks === null)) {
      return true;
    } else {
      if (al_truthy(gt.grpcSend(head(ks), GsStop()))) {
        null;
      } else {
        sup.exitActor(head(ks), sym("kill"));
      }
      return gsStopConns(tail(ks));
    }
  }

  /**
   * Forget a coordinator that went down; one that did not exit normally may not have closed its
   * transport, so a helper actor closes it (without blocking the manager on an unresponsive transport).
   */
  // local
  /** @caps (!io !actors !try) */
  function gsConnDown(conns: GsConns, p: Pid<GsMsg>, reason: string): GsConns {
    if ((!conns.has(p))) {
      return conns;
    } else {
      const tr = (conns.get(p) ?? null);
      if (al_eq(reason, sym("normal"))) {
        null;
      } else {
        spawn(
          (() => {
            return gt.trClose(tr);
          }),
          null
        );
      }
      return mapDel(conns, p);
    }
  }

  /**
   * Drain after stop: refuse late-accepted transports and wait (bounded by deadline-ns) until every
   * acceptor loop reported done and every connection is down.
   */
  // local
  /** @caps (!io !actors !try !e) */
  function gsMgrDrain(m: GsMgr, deadlineNs: bigint): boolean {
    const left = al_wrap(al_div(al_wrap((deadlineNs - net.acrMonotonicNs())), 1000000n));
    const done = (al_bool((al_len(gsmgrConns(m)) === 0n)) && al_bool((gsmgrLoops(m) <= 0n)));
    if ((al_truthy(done) || (left <= 0n))) {
      return done;
    } else {
      const __xar_msg = recvTimeout(left); // recv-match
      if (__xar_msg === null) {
        return gsMgrDrain(m, deadlineNs);
      } else {
        const __xar_m = __xar_msg[1];
        if (false) {
          gt.grpcSend(acceptor, gs.gsacceptacked(deadline, null));
          return gsMgrDrain(m, deadlineNs);
        }
        if (false) {
          return gsMgrDrain(gsmgrWithLoops(m, al_wrap((gsmgrLoops(m) - 1n))), deadlineNs);
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          const reason = head(tail(tail(__xar_m)));
          return gsMgrDrain(gsmgrWithConns(m, gsConnDown(gsmgrConns(m), p, reason)), deadlineNs);
        }
        return null;
      }
    }
  }

  /**
   * Admit one handed-off transport: spawn and monitor its coordinator unless the server is at its
   * connection cap or the offer already expired; the acceptor closes the transport when not owned.
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsMgrAdmit(m: GsMgr, tr: h2.H2transport, pc: string, acceptor: Pid<gs.Gsacceptack>, deadline: bigint): GsMgr {
    if (((!(net.acrMonotonicNs() < deadline)) || (al_len(gsmgrConns(m)) >= gsConnCap()))) {
      gt.grpcSend(acceptor, gs.gsacceptacked(deadline, null));
      return m;
    } else {
      const dispatch = gsmgrRoutesDispatch(m);
      const paths = gsmgrRoutesPaths(m);
      const opts = gsmgrOpts(m);
      const c: Pid<GsMsg> = spawn(
        (() => {
          return gsConnRun(tr, dispatch, paths, opts, pc);
        }),
        null
      );
      monitor(c);
      if (al_truthy(gt.grpcSend(acceptor, gs.gsacceptacked(deadline, true)))) {
        null;
      } else if (al_truthy(gt.grpcSend(c, GsStop()))) {
        null;
      } else {
        sup.exitActor(c, sym("kill"));
      }
      return gsmgrWithConns(m, mapPut(gsmgrConns(m), c, tr));
    }
  }

  /**
   * Manager loop: spawns and monitors one coordinator per accepted transport and stops them all on
   * GsMgrStop, replying once draining completes.
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsMgrLoop(m: GsMgr): string {
    const __xar_msg = recv(); // recv-match
    if (false) {
      return gsMgrLoop(gsMgrAdmit(m, tr, pc, acceptor, deadline));
    }
    if (false) {
      return gsMgrLoop(gsmgrWithLoops(m, al_wrap((gsmgrLoops(m) - 1n))));
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      return gsMgrLoop(gsmgrWithConns(m, gsConnDown(gsmgrConns(m), p, reason)));
    }
    if (false) {
      gsStopConns(mapKeys(gsmgrConns(m)));
      const ok = gsMgrDrain(m, al_wrap((net.acrMonotonicNs() + al_wrap((al_wrap((grpcserveroptsHandshakeMs(gsmgrOpts(m)) + 3000n)) * 1000000n)))));
      gt.grpcSend(replyTo, gs.gsmgrstopped(ok));
      return sym("stopped");
    }
    return null;
  }

  /** Spawn the server manager actor expecting loops acceptor-loop done reports. */
  // local
  /** @caps (!io !actors !e !try) */
  function gsSpawnMgr(dispatch: GsDisp, paths: ReadonlyMap<string, bigint>, opts: GrpcServerOpts, loops: bigint): Pid<gs.Gsmgrmsg> {
    return spawn(
      (() => {
        return gsMgrLoop(makeGsmgr(dispatch, paths, opts, new Map(), loops));
      }),
      null
    );
  }

  /**
   * Bind port (0 picks an ephemeral one) and run an h2c server over a dispatch source; nil when the
   * port cannot be bound.
   */
  // local
  /** @caps (!io !actors !e !try) */
  function gsStartH2c(port: bigint, disp: GsDisp, paths: ReadonlyMap<string, bigint>, opts: GrpcServerOpts): GrpcServer | null {
    const lr = net.acrTcpListenOpt(port);
    if ((lr === null)) {
      return null;
    } else {
      const lfd = head(lr);
      const mgr = gsSpawnMgr(disp, paths, gsNormOpts(opts), 1n);
      spawn(
        (() => {
          monitor(mgr);
          return gs.gsTcpAcceptLoop(lfd, mgr);
        }),
        null
      );
      return makeGrpcserver(lfd, tail(lr), mgr);
    }
  }

  /**
   * Start a cleartext h2c gRPC server dispatching through a statically effect-checked thunk: paths
   * names every method the server answers (anything else is UNIMPLEMENTED) and dispatch starts the
   * method at path in its handler actor. No dynamic dispatch, whatever capabilities the handlers use.
   */
  /** @caps (!io !actors !e !try) */
  export function grpcServerStartDispatchOpts(port: bigint, dispatch: GsDispatchOf, paths: ReadonlyMap<string, boolean>, opts: GrpcServerOpts): GrpcServer | null {
    return gsStartH2c(port, makeGsdisp(dispatch, grpcNewRoutes(), null), boolPathsToModes(paths), opts);
  }

  /** Start a cleartext h2c gRPC server on port (0 picks an ephemeral port) with explicit bounds. */
  /** @caps (!io !actors !e !try) */
  export function grpcServerStartOpts(port: bigint, routes: GrpcRoutesOf, opts: GrpcServerOpts): GrpcServer | null {
    return gsStartH2c(port, makeGsdisp(gsNoDispatch, routes, true), routePaths(routes), opts);
  }

  /** Start a cleartext h2c gRPC server with default bounds. */
  /** @caps (!io !actors !e !try) */
  export function grpcServerStart(port: bigint, routes: GrpcRoutesOf): GrpcServer | null {
    return grpcServerStartOpts(port, routes, grpcDefaultServerOpts());
  }

  /**
   * Bind port and run a TLS 1.3 ALPN h2 server over a dispatch source: the options are parsed once and
   * one accept loop hands every socket to its own handshake actor. nil on invalid options or bind failure.
   */
  // local
  /** @caps (!io !fs-ro !actors !e !try) */
  function gsStartTls(port: bigint, disp: GsDisp, paths: ReadonlyMap<string, bigint>, certDer: string, key: string, topts: ReadonlyMap<string, string>, opts: GrpcServerOpts): GrpcServer | null {
    const o = gsNormOpts(opts);
    const tmo = gs.gsHsMsImpl(topts, grpcserveroptsHandshakeMs(o));
    const cfg = (
      (al_truthy(gs.tlsOptsOkImpl(key, certDer, topts)) && (tmo > 0n))
        ? (() => {
          const r = xaTry(
            ((): tls.Tlsservercfg | null => {
              return tls.acrTlsServerCfgOpts(certDer, key, mapPut(topts, sym("alpn"), "h2"));
            })
          );
          if ((vecp(r) && al_eq(al_at(r, 0n), sym("ok")))) {
            return al_at(r, 1n);
          } else {
            return null;
          }
        })()
        : null
    );
    if ((cfg === null)) {
      return null;
    } else {
      const lr = net.acrTcpListenOpt(port);
      if ((lr === null)) {
        return null;
      } else {
        const lfd = head(lr);
        const mgr = gsSpawnMgr(disp, paths, o, 1n);
        spawn(
          (() => {
            monitor(mgr);
            return gs.gsTlsAcceptLoop(lfd, cfg, tmo, mgr, new Map());
          }),
          null
        );
        return makeGrpcserver(lfd, tail(lr), mgr);
      }
    }
  }

  /**
   * Start a TLS 1.3 ALPN h2 gRPC server dispatching through a statically effect-checked thunk: cert-der
   * and key (32-byte Ed25519 seed or P-256 scalar per 'key-kind) plus acr-tls-accept-opts options
   * ('cipher-pref, 'client-ca-pem, 'require-client-cert for mTLS, 'timeout-ms); ALPN is always "h2".
   */
  /** @caps (!io !fs-ro !actors !e !try) */
  export function grpcServerStartDispatchTlsOpts(port: bigint, dispatch: GsDispatchOf, paths: ReadonlyMap<string, boolean>, certDer: string, key: string, topts: ReadonlyMap<string, string>, opts: GrpcServerOpts): GrpcServer | null {
    return gsStartTls(port, makeGsdisp(dispatch, grpcNewRoutes(), null), boolPathsToModes(paths), certDer, key, topts, opts);
  }

  /** Start a TLS 1.3 ALPN h2 gRPC server from a route table, with explicit bounds. */
  /** @caps (!io !fs-ro !actors !e !try) */
  export function grpcServerStartTlsOpts(port: bigint, routes: GrpcRoutesOf, certDer: string, key: string, topts: ReadonlyMap<string, string>, opts: GrpcServerOpts): GrpcServer | null {
    return gsStartTls(port, makeGsdisp(gsNoDispatch, routes, true), routePaths(routes), certDer, key, topts, opts);
  }

  /** Start a TLS 1.3 ALPN h2 gRPC server with default bounds. */
  /** @caps (!io !fs-ro !actors !e !try) */
  export function grpcServerStartTls(port: bigint, routes: GrpcRoutesOf, certDer: string, key: string, topts: ReadonlyMap<string, string>): GrpcServer | null {
    return grpcServerStartTlsOpts(port, routes, certDer, key, topts, grpcDefaultServerOpts());
  }

  /** Bound port of a running server. */
  export function grpcServerPort(srv: GrpcServer): bigint {
    return grpcserverPort(srv);
  }

  /**
   * Stop a server: close the listener, GOAWAY and close every connection, and wait until acceptors and
   * connections are gone; t on a timely shutdown. The caller's mailbox is left exactly as it was.
   */
  /** @caps (!io !actors) */
  export function grpcServerStop(srv: GrpcServer): boolean {
    const me: Pid<gs.Gsmgrreply> = self();
    const mgr = grpcserverMgr(srv);
    net.acrTcpClose(grpcserverLfd(srv));
    monitor(mgr);
    send(mgr, gs.gsmgrstop(me));
    const __xar_msg = recvTimeout(30000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if (false) {
        {
          const __xar_msg_2 = recvTimeout(5000n); // recv-match
          if (__xar_msg_2 === null) {
            null;
          } else {
            const __xar_m_2 = __xar_msg_2[1];
            if (((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null)))) &&
              ((p) => al_equal(p, mgr))(head(tail(__xar_m_2))))) {
              const p = head(tail(__xar_m_2));
              true;
            }
          }
        }
        return ok;
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, mgr)) {
          return null;
        }
      }
      return null;
    }
  }

  /** Connect a cleartext h2c gRPC client to host:port; nil on failure. */
  /** @caps (!io !actors) */
  export function grpcConnect(host: string, port: bigint): GrpcClient | null {
    return gs.grpcConnectImpl(host, port);
  }

  /** Connect a gRPC client over TLS 1.3 offering only ALPN "h2". */
  /** @caps (!io !fs-ro !actors !try) */
  export function grpcConnectTls(host: string, port: bigint, sni: string, opts: ReadonlyMap<string, string>): GrpcClient | null {
    return gs.grpcConnectTlsImpl(host, port, sni, opts);
  }

  /** Execute a raw gRPC call under one deadline. */
  /** @caps (!io !actors) */
  export function grpcCallRaw(c: GrpcClient, path: string, body: string, md: ReadonlyMap<string, string>, timeoutMs: bigint): GrpcStreamResponse {
    return gs.grpcCallRawImpl(grpcclientH2(c), path, body, md, timeoutMs);
  }

  /** Perform a server-streaming call returning every response message. */
  /** @caps (!io !actors) */
  export function grpcCallStream(c: GrpcClient, service: string, method: string, req: string, md: ReadonlyMap<string, string>, timeoutMs: bigint): GrpcStreamResponse {
    return gs.grpcCallStreamImpl(c, service, method, req, md, timeoutMs);
  }

  /** Perform a unary call: a successful response must carry exactly one message. */
  /** @caps (!io !actors) */
  export function grpcCall(c: GrpcClient, service: string, method: string, req: string, md: ReadonlyMap<string, string>, timeoutMs: bigint): GrpcResponse {
    return gs.grpcCallImpl(c, service, method, req, md, timeoutMs);
  }

  /** Rotate the client's TLS sending keys; nil on h2c. */
  /** @caps !actors */
  export function grpcRekey(c: GrpcClient, requestPeer: boolean): boolean {
    return gs.grpcRekeyImpl(c, requestPeer);
  }

  /** Close a client and confirm transport closure. */
  /** @caps (!io !actors) */
  export function grpcClose(c: GrpcClient): boolean {
    return gs.grpcCloseImpl(c);
  }

  /** Connect a cleartext h2c multiplexed streaming gRPC client. */
  /** @caps (!io !actors !try) */
  export function grpcStreamConnect(host: string, port: bigint): GrpcStreamConn | null {
    return gs.grpcStreamConnect(host, port);
  }

  /** Connect a cleartext h2c multiplexed streaming gRPC client with explicit message size bounds. */
  /** @caps (!io !actors !try) */
  export function grpcStreamConnectOpts(host: string, port: bigint, maxRecv: bigint, maxSend: bigint): GrpcStreamConn | null {
    return gs.grpcStreamConnectOpts(host, port, maxRecv, maxSend);
  }

  /** Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client. */
  /** @caps (!io !fs-ro !actors !try) */
  export function grpcStreamConnectTls(host: string, port: bigint, sni: string, opts: ReadonlyMap<string, string>): GrpcStreamConn | null {
    return gs.grpcStreamConnectTls(host, port, sni, opts);
  }

  /** Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client with explicit message size bounds. */
  /** @caps (!io !fs-ro !actors !try) */
  export function grpcStreamConnectTlsOpts(host: string, port: bigint, sni: string, opts: ReadonlyMap<string, string>, maxRecv: bigint, maxSend: bigint): GrpcStreamConn | null {
    return gs.grpcStreamConnectTlsOpts(host, port, sni, opts, maxRecv, maxSend);
  }

  /** Open a bidirectional streaming RPC on conn. */
  /** @caps (!io !actors) */
  export function grpcOpenBidi(conn: GrpcStreamConn, service: string, method: string, md: ReadonlyMap<string, string>, timeoutMs: bigint): GrpcClientStream | null {
    return gs.grpcOpenBidi(conn, service, method, md, timeoutMs);
  }

  /** Open a client-streaming RPC on conn. */
  /** @caps (!io !actors) */
  export function grpcOpenClientStream(conn: GrpcStreamConn, service: string, method: string, md: ReadonlyMap<string, string>, timeoutMs: bigint): GrpcClientStream | null {
    return gs.grpcOpenClientStream(conn, service, method, md, timeoutMs);
  }

  /** Send one framed payload message on an open client/bidi stream. */
  /** @caps (!io !actors) */
  export function grpcClientSend(cs: GrpcClientStream, payload: string): boolean {
    return gs.grpcClientSend(cs, payload);
  }

  /** Half-close the client send side (END_STREAM) on an open client/bidi stream. */
  /** @caps (!io !actors) */
  export function grpcClientCloseSend(cs: GrpcClientStream): boolean {
    return gs.grpcClientCloseSend(cs);
  }

  /** Receive the next framed server message (or EOF/error) on an open client/bidi stream. */
  /** @caps (!io !actors) */
  export function grpcClientRecv(cs: GrpcClientStream): GrpcRecvItem {
    return gs.grpcClientRecv(cs);
  }

  /** Receive the next framed server message (or EOF/error) within timeout-ms. */
  /** @caps (!io !actors) */
  export function grpcClientRecvTimeout(cs: GrpcClientStream, timeoutMs: bigint): GrpcRecvItem {
    return gs.grpcClientRecvTimeout(cs, timeoutMs);
  }

  /** Cancel an active client/bidi stream with HTTP/2 RST_STREAM(CANCEL). */
  /** @caps !actors */
  export function grpcClientCancel(cs: GrpcClientStream): boolean {
    return gs.grpcClientCancel(cs);
  }

  /** Await stream completion and return final gRPC status, message, trailers, and any unread messages. */
  /** @caps (!io !actors) */
  export function grpcClientFinish(cs: GrpcClientStream): GrpcStreamResponse {
    return gs.grpcClientFinish(cs);
  }

  /** Rotate TLS sending keys on a streaming client connection. */
  /** @caps !actors */
  export function grpcStreamRekey(conn: GrpcStreamConn, requestPeer: boolean): boolean {
    return gs.grpcStreamRekey(conn, requestPeer);
  }

  /** Gracefully close a streaming client connection. */
  /** @caps (!io !actors !try) */
  export function grpcStreamClose(conn: GrpcStreamConn): boolean {
    return gs.grpcStreamClose(conn);
  }

}

