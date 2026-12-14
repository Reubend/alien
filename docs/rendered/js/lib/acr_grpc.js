// [Alien pure view (js) | 232 fns, 26 structs | 134 effectful]
// effects: spawn=9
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
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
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

// module acr_grpc

// export: grpc-ok, grpc-cancelled, grpc-unknown, grpc-invalid-argument, grpc-deadline-exceeded, grpc-not-found, grpc-already-exists, grpc-permission-denied, grpc-resource-exhausted, grpc-failed-precondition, grpc-aborted, grpc-out-of-range, grpc-unimplemented, grpc-internal, grpc-unavailable, grpc-data-loss, grpc-unauthenticated, grpc-status-name, grpc-code, grpctlsctl, grpctlskeyupdate, grpctlslink, make-grpctlslink, grpctlslink-transport, grpctlslink-ctl, grpctlslink-cipher, grpctlslink-alpn, grpctlslink-peer-cert, grpcreply, make-grpcreply, grpcreply-payload, grpcreply-status, grpcreply-message, grpcreply-trailers, grpcstatus, make-grpcstatus, grpcstatus-status, grpcstatus-message, grpcstatus-trailers, grpcunaryfn, grpcstreamfn, grpcemitter, grpc-emit, grpcroutes, make-grpcroutes, grpcroutes-unary, grpcroutes-stream, grpcunaryfnof, grpcstreamfnof, grpcroutesof, make-grpcroutesof, grpcroutesof-unary, grpcroutesof-stream, grpcroutesof-client-stream, grpcroutesof-bidi, grpcunarym, make-grpcunarym, grpcunarym-f, grpcstreamm, make-grpcstreamm, grpcstreamm-f, grpcstream, grpcstream-sid, grpc-stream-recv, grpc-stream-recv-timeout, grpc-stream-send, grpcclientstreamfn, grpcclientstreamfnof, grpcclientstreamm, make-grpcclientstreamm, grpcclientstreamm-f, grpcbidifn, grpcbidifnof, grpcbidim, make-grpcbidim, grpcbidim-f, grpccallinfo, make-grpccallinfo, grpccallinfo-path, grpccallinfo-metadata, grpccallinfo-deadline-ns, grpccallinfo-kind, grpcinterceptres, grpcinterceptallow, grpcinterceptdeny, grpcinterceptorof, grpcinterceptorm, make-grpcinterceptorm, grpcinterceptorm-f, grpcpostinterceptorof, grpcpostinterceptorm, make-grpcpostinterceptorm, grpcpostinterceptorm-f, grpc-route-client-stream, grpc-route-bidi, grpc-with-interceptor, grpc-with-post-interceptor, grpcrecvitem, grpcrecvmsg, grpcrecveof, grpcrecverr, grpcstreamconn, grpcstreamconn-transport, grpcstreamconn-ctl, grpcstreamconn-authority, grpcstreamconn-cipher, grpcstreamconn-alpn, grpcstreamconn-peer-cert, grpcclientstream, grpcclientstream-sid, grpc-stream-connect, grpc-stream-connect-opts, grpc-stream-connect-tls, grpc-stream-connect-tls-opts, grpc-open-bidi, grpc-open-client-stream, grpc-client-send, grpc-client-close-send, grpc-client-recv, grpc-client-recv-timeout, grpc-client-cancel, grpc-client-finish, grpc-stream-rekey, grpc-stream-close, grpcresponse, make-grpcresponse, grpcresponse-status, grpcresponse-message, grpcresponse-payload, grpcresponse-headers, grpcresponse-trailers, grpcstreamresponse, make-grpcstreamresponse, grpcstreamresponse-status, grpcstreamresponse-message, grpcstreamresponse-messages, grpcstreamresponse-headers, grpcstreamresponse-trailers, grpcserveropts, make-grpcserveropts, grpcserveropts-max-recv, grpcserveropts-max-send, grpcserveropts-max-streams, grpcserveropts-max-handler-ms, grpcserveropts-acceptors, grpcserveropts-handshake-ms, grpcserveropts-idle-ms, grpc-max-message, grpcclient, grpcclient-h2, grpcclient-transport, grpcclient-ctl, grpcclient-authority, grpcclient-cipher, grpcclient-alpn, grpcclient-peer-cert, grpcserver, grpcserver-port, grpc-reply-full, grpc-ok, grpc-error, grpc-status-ok, grpc-status-error, grpc-new-routes, grpc-route-unary, grpc-route-stream, grpc-default-server-opts, grpc-pct-encode, grpc-pct-decode, grpc-base64-encode, grpc-base64-decode, grpc-binary-metadata-values, grpc-parse-timeout, grpc-format-timeout, grpc-http-status-to-code, grpc-h2-tls-transport, grpc-h2-start-tls, grpc-h2-connect-tls, grpc-h2-tls-rekey, grpc-server-start, grpc-server-start-opts, grpc-server-start-tls, grpc-server-start-tls-opts, gsmsg, gsdispatchof, grpc-dispatch-unary, grpc-dispatch-stream, grpc-server-start-dispatch-opts, grpc-server-start-dispatch-tls-opts, grpc-server-port, grpc-server-stop, grpc-connect, grpc-connect-tls, grpc-call, grpc-call-stream, grpc-call-raw, grpc-rekey, grpc-close

// import acr_net as net

// import acr_h2 as h2

// import acr_tls as tls

// import acr_proto as pb

// import acr_supervisor as sup

// import result

// import acr_grpc_codec as gc

// import acr_grpc_tls as gt

// import acr_grpc_stream as gs

/** gRPC status 0: the call completed successfully. */
/** @returns {bigint} */
function acr_grpc__grpcOk() {
  return 0n;
}

/** gRPC status 1: the call was cancelled (typically by the caller). */
/** @returns {bigint} */
function acr_grpc__grpcCancelled() {
  return 1n;
}

/** gRPC status 2: unknown error (also used for unmapped HTTP statuses and crashed handlers). */
/** @returns {bigint} */
function acr_grpc__grpcUnknown() {
  return 2n;
}

/** gRPC status 3: the client supplied an invalid argument. */
/** @returns {bigint} */
function acr_grpc__grpcInvalidArgument() {
  return 3n;
}

/** gRPC status 4: the deadline expired before the call completed. */
/** @returns {bigint} */
function acr_grpc__grpcDeadlineExceeded() {
  return 4n;
}

/** gRPC status 5: a requested entity was not found. */
/** @returns {bigint} */
function acr_grpc__grpcNotFound() {
  return 5n;
}

/** gRPC status 6: the entity the client tried to create already exists. */
/** @returns {bigint} */
function acr_grpc__grpcAlreadyExists() {
  return 6n;
}

/** gRPC status 7: the caller lacks permission for the operation. */
/** @returns {bigint} */
function acr_grpc__grpcPermissionDenied() {
  return 7n;
}

/** gRPC status 8: a resource (such as the message size bound) was exhausted. */
/** @returns {bigint} */
function acr_grpc__grpcResourceExhausted() {
  return 8n;
}

/** gRPC status 9: the system is not in a state required for the operation. */
/** @returns {bigint} */
function acr_grpc__grpcFailedPrecondition() {
  return 9n;
}

/** gRPC status 10: the operation was aborted (concurrency conflict). */
/** @returns {bigint} */
function acr_grpc__grpcAborted() {
  return 10n;
}

/** gRPC status 11: the operation was attempted past the valid range. */
/** @returns {bigint} */
function acr_grpc__grpcOutOfRange() {
  return 11n;
}

/** gRPC status 12: the method is not implemented or not registered. */
/** @returns {bigint} */
function acr_grpc__grpcUnimplemented() {
  return 12n;
}

/** gRPC status 13: an internal invariant (including wire framing) was broken. */
/** @returns {bigint} */
function acr_grpc__grpcInternal() {
  return 13n;
}

/** gRPC status 14: the service is unavailable (transport failure, refused stream, GOAWAY). */
/** @returns {bigint} */
function acr_grpc__grpcUnavailable() {
  return 14n;
}

/** gRPC status 15: unrecoverable data loss or corruption. */
/** @returns {bigint} */
function acr_grpc__grpcDataLoss() {
  return 15n;
}

/** gRPC status 16: the request lacks valid authentication credentials. */
/** @returns {bigint} */
function acr_grpc__grpcUnauthenticated() {
  return 16n;
}

/** Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16. */
/** @param {bigint} code @returns {string} */
function acr_grpc__grpcStatusName(code) {
  return gs.grpcStatusNameImpl(code);
}

/** Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown. */
/** @param {string} name @returns {bigint} */
function acr_grpc__grpcCode(name) {
  return gs.grpcCodeImpl(name);
}

/** Control messages accepted by a TLS transport writer actor (defined in lib/acr_grpc_tls.aln). */
/** @typedef {gt.Grpctlsctl} AcrGrpc__GrpcTlsCtl */

/** Ask a TLS transport writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys). */
/** @param {boolean} requestPeer @returns {AcrGrpc__GrpcTlsCtl} */
function acr_grpc__grpctlskeyupdate(requestPeer) {
  return gt.grpctlskeyupdate(requestPeer);
}

/** Established TLS 1.3 ALPN h2 link (defined in lib/acr_grpc_stream.aln). */
/** @typedef {gs.Grpctlslink} AcrGrpc__GrpcTlsLink */

/** Construct a GrpcTlsLink (re-export wrapper). */
/** @param {h2.H2transport} tr @param {Pid<AcrGrpc__GrpcTlsCtl>} ctl @param {bigint} cipher @param {string} alpn @param {string} pc @returns {AcrGrpc__GrpcTlsLink} */
function acr_grpc__makeGrpctlslink(tr, ctl, cipher, alpn, pc) {
  return gs.makeGrpctlslink(tr, ctl, cipher, alpn, pc);
}

/** Transport of a GrpcTlsLink. */
/** @param {AcrGrpc__GrpcTlsLink} l @returns {h2.H2transport} */
function acr_grpc__grpctlslinkTransport(l) {
  return gs.grpctlslinkTransport(l);
}

/** Control pid of a GrpcTlsLink. */
/** @param {AcrGrpc__GrpcTlsLink} l @returns {Pid<AcrGrpc__GrpcTlsCtl>} */
function acr_grpc__grpctlslinkCtl(l) {
  return gs.grpctlslinkCtl(l);
}

/** Negotiated TLS cipher suite of a GrpcTlsLink. */
/** @param {AcrGrpc__GrpcTlsLink} l @returns {bigint} */
function acr_grpc__grpctlslinkCipher(l) {
  return gs.grpctlslinkCipher(l);
}

/** Negotiated ALPN protocol of a GrpcTlsLink. */
/** @param {AcrGrpc__GrpcTlsLink} l @returns {string} */
function acr_grpc__grpctlslinkAlpn(l) {
  return gs.grpctlslinkAlpn(l);
}

/** Peer DER certificate of a GrpcTlsLink. */
/** @param {AcrGrpc__GrpcTlsLink} l @returns {string} */
function acr_grpc__grpctlslinkPeerCert(l) {
  return gs.grpctlslinkPeerCert(l);
}

/** Incremental receive item for server/client gRPC streams (defined in lib/acr_grpc_stream.aln). */
/** @typedef {gs.Grpcrecvitem} AcrGrpc__GrpcRecvItem */

/** Construct a received message item. */
/** @param {string} payload @returns {AcrGrpc__GrpcRecvItem} */
function acr_grpc__grpcrecvmsg(payload) {
  return gs.grpcrecvmsg(payload);
}

/** Construct an end-of-stream item. */
/** @returns {AcrGrpc__GrpcRecvItem} */
function acr_grpc__grpcrecveof() {
  return gs.grpcrecveof();
}

/** Construct a stream receive error item. */
/** @param {bigint} code @param {string} detail @returns {AcrGrpc__GrpcRecvItem} */
function acr_grpc__grpcrecverr(code, detail) {
  return gs.grpcrecverr(code, detail);
}

/** Multiplexed streaming gRPC client connection (defined in lib/acr_grpc_stream.aln). */
/** @typedef {gs.Grpcstreamconn} AcrGrpc__GrpcStreamConn */

/** Open client/bidi stream handle on a GrpcStreamConn. */
/** @typedef {gs.Grpcclientstream} AcrGrpc__GrpcClientStream */

/** Transport of a GrpcStreamConn. */
/** @param {AcrGrpc__GrpcStreamConn} c @returns {h2.H2transport} */
function acr_grpc__grpcstreamconnTransport(c) {
  return gs.grpcstreamconnTransport(c);
}

/** TLS control handle of a GrpcStreamConn. */
/** @param {AcrGrpc__GrpcStreamConn} c @returns {(Pid<AcrGrpc__GrpcTlsCtl> | null)} */
function acr_grpc__grpcstreamconnCtl(c) {
  return gs.grpcstreamconnCtl(c);
}

/** Authority string of a GrpcStreamConn. */
/** @param {AcrGrpc__GrpcStreamConn} c @returns {string} */
function acr_grpc__grpcstreamconnAuthority(c) {
  return gs.grpcstreamconnAuthority(c);
}

/** Negotiated TLS cipher of a GrpcStreamConn. */
/** @param {AcrGrpc__GrpcStreamConn} c @returns {bigint} */
function acr_grpc__grpcstreamconnCipher(c) {
  return gs.grpcstreamconnCipher(c);
}

/** Negotiated ALPN protocol of a GrpcStreamConn. */
/** @param {AcrGrpc__GrpcStreamConn} c @returns {string} */
function acr_grpc__grpcstreamconnAlpn(c) {
  return gs.grpcstreamconnAlpn(c);
}

/** Peer DER certificate of a GrpcStreamConn. */
/** @param {AcrGrpc__GrpcStreamConn} c @returns {string} */
function acr_grpc__grpcstreamconnPeerCert(c) {
  return gs.grpcstreamconnPeerCert(c);
}

/** HTTP/2 stream ID of an open GrpcClientStream. */
/** @param {AcrGrpc__GrpcClientStream} cs @returns {bigint} */
function acr_grpc__grpcclientstreamSid(cs) {
  return gs.grpcclientstreamSid(cs);
}

/**
 * Unary handler result: response message bytes (sent only when status is GRPC-OK), status code,
 * status message, and custom trailing metadata.
 */
class AcrGrpc__GrpcReply {
  constructor(payload, status, message, trailers) {
    this.payload = payload;
    this.status = status;
    this.message = message;
    this.trailers = trailers;
    Object.freeze(this);
  }
}

/** Final status of a server-streaming handler (its messages were already sent by emit). */
class AcrGrpc__GrpcStatus {
  constructor(status, message, trailers) {
    this.status = status;
    this.message = message;
    this.trailers = trailers;
    Object.freeze(this);
  }
}

/** Unary method implementation: (request bytes, metadata) -> GrpcReply, publishing its own effects !e. */
/** @typedef {((a0: string, a1: ReadonlyMap<string, string>) => AcrGrpc__GrpcReply)} AcrGrpc__GrpcUnaryFnOf */

/** Unary handler at the default ACR handler effects, for callers naming the type without an !e. */
/** @typedef {AcrGrpc__GrpcUnaryFnOf} AcrGrpc__GrpcUnaryFn */

/** One registered unary method; the nominal wrapper keeps route maps free of raw callback containers. */
class AcrGrpc__GrpcUnaryM {
  constructor(f) {
    this.f = f;
    Object.freeze(this);
  }
}

/** Handle given to a server-streaming handler for sending response messages with grpc-emit. */
class AcrGrpc__GrpcEmitter {
  constructor(coord, sid, me) {
    this.coord = coord;
    this.sid = sid;
    this.me = me;
    Object.freeze(this);
  }
}

/** Server-streaming method implementation: (request, metadata, emitter) -> GrpcStatus, effects !e. */
/** @typedef {((a0: string, a1: ReadonlyMap<string, string>, a2: AcrGrpc__GrpcEmitter) => AcrGrpc__GrpcStatus)} AcrGrpc__GrpcStreamFnOf */

/** Server-streaming handler at the default ACR handler effects. */
/** @typedef {AcrGrpc__GrpcStreamFnOf} AcrGrpc__GrpcStreamFn */

/** One registered server-streaming method, wrapped like GrpcUnaryM. */
class AcrGrpc__GrpcStreamM {
  constructor(f) {
    this.f = f;
    Object.freeze(this);
  }
}

/** Handle given to a client-streaming or bidirectional handler for incremental recv and optional send. */
class AcrGrpc__GrpcStream {
  constructor(coord, sid, canSend) {
    this.coord = coord;
    this.sid = sid;
    this.canSend = canSend;
    Object.freeze(this);
  }
}

/** Client-streaming method implementation: (metadata, stream) -> GrpcReply, effects !e. */
/** @typedef {((a0: ReadonlyMap<string, string>, a1: AcrGrpc__GrpcStream) => AcrGrpc__GrpcReply)} AcrGrpc__GrpcClientStreamFnOf */

/** Client-streaming handler at the default ACR handler effects. */
/** @typedef {AcrGrpc__GrpcClientStreamFnOf} AcrGrpc__GrpcClientStreamFn */

/** One registered client-streaming method wrapper. */
class AcrGrpc__GrpcClientStreamM {
  constructor(f) {
    this.f = f;
    Object.freeze(this);
  }
}

/** Bidirectional streaming method implementation: (metadata, stream) -> GrpcStatus, effects !e. */
/** @typedef {((a0: ReadonlyMap<string, string>, a1: AcrGrpc__GrpcStream) => AcrGrpc__GrpcStatus)} AcrGrpc__GrpcBidiFnOf */

/** Bidirectional streaming handler at the default ACR handler effects. */
/** @typedef {AcrGrpc__GrpcBidiFnOf} AcrGrpc__GrpcBidiFn */

/** One registered bidirectional streaming method wrapper. */
class AcrGrpc__GrpcBidiM {
  constructor(f) {
    this.f = f;
    Object.freeze(this);
  }
}

/**
 * Call context passed to server interceptors: method path, decoded metadata, monotonic deadline ns (0 = none),
 * and RPC kind ('unary, 'server-stream, 'client-stream, 'bidi).
 */
class AcrGrpc__GrpcCallInfo {
  constructor(path, metadata, deadlineNs, kind) {
    this.path = path;
    this.metadata = metadata;
    this.deadlineNs = deadlineNs;
    this.kind = kind;
    Object.freeze(this);
  }
}

/** Result of a pre-call server interceptor: allow with updated metadata or reject immediately with status. */
/** @typedef {{ tag: "AcrGrpc__GrpcInterceptAllow", md: ReadonlyMap<string, string> } | { tag: "AcrGrpc__GrpcInterceptDeny", status: bigint, message: string, trailers: ReadonlyMap<string, string> }} AcrGrpc__GrpcInterceptRes */
/** @param {ReadonlyMap<string, string>} md @returns {AcrGrpc__GrpcInterceptRes} */
function AcrGrpc__GrpcInterceptAllow(md) { return { tag: "AcrGrpc__GrpcInterceptAllow", md }; }
/** @param {bigint} status @param {string} message @param {ReadonlyMap<string, string>} trailers @returns {AcrGrpc__GrpcInterceptRes} */
function AcrGrpc__GrpcInterceptDeny(status, message, trailers) { return { tag: "AcrGrpc__GrpcInterceptDeny", status, message, trailers }; }

/** Pre-call server interceptor function with covariant effect variable !e. */
/** @typedef {((a0: AcrGrpc__GrpcCallInfo) => AcrGrpc__GrpcInterceptRes)} AcrGrpc__GrpcInterceptorOf */

/** Nominal wrapper for one pre-call interceptor. */
class AcrGrpc__GrpcInterceptorM {
  constructor(f) {
    this.f = f;
    Object.freeze(this);
  }
}

/** Post-call server interceptor receiving (info, status, message, trailers) and returning updated trailers. */
/** @typedef {((a0: AcrGrpc__GrpcCallInfo, a1: bigint, a2: string, a3: ReadonlyMap<string, string>) => ReadonlyMap<string, string>)} AcrGrpc__GrpcPostInterceptorOf */

/** Nominal wrapper for one post-call interceptor. */
class AcrGrpc__GrpcPostInterceptorM {
  constructor(f) {
    this.f = f;
    Object.freeze(this);
  }
}

/**
 * Route tables keyed by "/<service>/<method>" plus ordered pre/post interceptor chains; covariant !e
 * publishes every handler and interceptor capability statically.
 */
class AcrGrpc__GrpcRoutesOf {
  constructor(unary, stream, clientStream, bidi, interceptors, postInterceptors) {
    this.unary = unary;
    this.stream = stream;
    this.clientStream = clientStream;
    this.bidi = bidi;
    this.interceptors = interceptors;
    this.postInterceptors = postInterceptors;
    Object.freeze(this);
  }
}

/** Route table at the default ACR handler effects. */
/** @typedef {AcrGrpc__GrpcRoutesOf} AcrGrpc__GrpcRoutes */

/** Outcome of a unary call (defined in lib/acr_grpc_stream.aln). */
/** @typedef {gs.Grpcresponse} AcrGrpc__GrpcResponse */

/** Construct a GrpcResponse. */
/** @param {bigint} status @param {string} msg @param {string} payload @param {ReadonlyMap<string, string>} hdrs @param {ReadonlyMap<string, string>} trl @returns {AcrGrpc__GrpcResponse} */
function acr_grpc__makeGrpcresponse(status, msg, payload, hdrs, trl) {
  return gs.makeGrpcresponse(status, msg, payload, hdrs, trl);
}

/** Status code of a GrpcResponse. */
/** @param {AcrGrpc__GrpcResponse} r @returns {bigint} */
function acr_grpc__grpcresponseStatus(r) {
  return gs.grpcresponseStatus(r);
}

/** Decoded status message of a GrpcResponse. */
/** @param {AcrGrpc__GrpcResponse} r @returns {string} */
function acr_grpc__grpcresponseMessage(r) {
  return gs.grpcresponseMessage(r);
}

/** Payload bytes of a GrpcResponse. */
/** @param {AcrGrpc__GrpcResponse} r @returns {string} */
function acr_grpc__grpcresponsePayload(r) {
  return gs.grpcresponsePayload(r);
}

/** Response headers of a GrpcResponse. */
/** @param {AcrGrpc__GrpcResponse} r @returns {ReadonlyMap<string, string>} */
function acr_grpc__grpcresponseHeaders(r) {
  return gs.grpcresponseHeaders(r);
}

/** Response trailers of a GrpcResponse. */
/** @param {AcrGrpc__GrpcResponse} r @returns {ReadonlyMap<string, string>} */
function acr_grpc__grpcresponseTrailers(r) {
  return gs.grpcresponseTrailers(r);
}

/** Outcome of a streaming call (defined in lib/acr_grpc_stream.aln). */
/** @typedef {gs.Grpcstreamresponse} AcrGrpc__GrpcStreamResponse */

/** Construct a GrpcStreamResponse. */
/** @param {bigint} status @param {string} msg @param {readonly string[]} msgs @param {ReadonlyMap<string, string>} hdrs @param {ReadonlyMap<string, string>} trl @returns {AcrGrpc__GrpcStreamResponse} */
function acr_grpc__makeGrpcstreamresponse(status, msg, msgs, hdrs, trl) {
  return gs.makeGrpcstreamresponse(status, msg, msgs, hdrs, trl);
}

/** Status code of a GrpcStreamResponse. */
/** @param {AcrGrpc__GrpcStreamResponse} r @returns {bigint} */
function acr_grpc__grpcstreamresponseStatus(r) {
  return gs.grpcstreamresponseStatus(r);
}

/** Decoded status message of a GrpcStreamResponse. */
/** @param {AcrGrpc__GrpcStreamResponse} r @returns {string} */
function acr_grpc__grpcstreamresponseMessage(r) {
  return gs.grpcstreamresponseMessage(r);
}

/** Received message payloads of a GrpcStreamResponse. */
/** @param {AcrGrpc__GrpcStreamResponse} r @returns {readonly string[]} */
function acr_grpc__grpcstreamresponseMessages(r) {
  return gs.grpcstreamresponseMessages(r);
}

/** Response headers of a GrpcStreamResponse. */
/** @param {AcrGrpc__GrpcStreamResponse} r @returns {ReadonlyMap<string, string>} */
function acr_grpc__grpcstreamresponseHeaders(r) {
  return gs.grpcstreamresponseHeaders(r);
}

/** Response trailers of a GrpcStreamResponse. */
/** @param {AcrGrpc__GrpcStreamResponse} r @returns {ReadonlyMap<string, string>} */
function acr_grpc__grpcstreamresponseTrailers(r) {
  return gs.grpcstreamresponseTrailers(r);
}

/**
 * Server bounds: message sizes (clamped to the 16 MiB framing limit), streams per connection, RPC
 * lifetime (0 = only grpc-timeout), acceptors (compatibility only), handshake timeout, and the idle
 * budget after which a connection with no progress is closed with GOAWAY. 256 connections per server.
 */
class AcrGrpc__GrpcServerOpts {
  constructor(maxRecv, maxSend, maxStreams, maxHandlerMs, acceptors, handshakeMs, idleMs) {
    this.maxRecv = maxRecv;
    this.maxSend = maxSend;
    this.maxStreams = maxStreams;
    this.maxHandlerMs = maxHandlerMs;
    this.acceptors = acceptors;
    this.handshakeMs = handshakeMs;
    this.idleMs = idleMs;
    Object.freeze(this);
  }
}

/** Connected gRPC client handle (defined in lib/acr_grpc_stream.aln). */
/** @typedef {gs.Grpcclient} AcrGrpc__GrpcClient */

/** Underlying H2Client of a GrpcClient. */
/** @param {AcrGrpc__GrpcClient} c @returns {h2.H2client} */
function acr_grpc__grpcclientH2(c) {
  return gs.grpcclientH2(c);
}

/** Underlying H2Transport of a GrpcClient. */
/** @param {AcrGrpc__GrpcClient} c @returns {h2.H2transport} */
function acr_grpc__grpcclientTransport(c) {
  return gs.grpcclientTransport(c);
}

/** TLS control handle of a GrpcClient. */
/** @param {AcrGrpc__GrpcClient} c @returns {(Pid<AcrGrpc__GrpcTlsCtl> | null)} */
function acr_grpc__grpcclientCtl(c) {
  return gs.grpcclientCtl(c);
}

/** Authority string of a GrpcClient. */
/** @param {AcrGrpc__GrpcClient} c @returns {string} */
function acr_grpc__grpcclientAuthority(c) {
  return gs.grpcclientAuthority(c);
}

/** Negotiated TLS cipher of a GrpcClient. */
/** @param {AcrGrpc__GrpcClient} c @returns {bigint} */
function acr_grpc__grpcclientCipher(c) {
  return gs.grpcclientCipher(c);
}

/** Negotiated ALPN protocol of a GrpcClient. */
/** @param {AcrGrpc__GrpcClient} c @returns {string} */
function acr_grpc__grpcclientAlpn(c) {
  return gs.grpcclientAlpn(c);
}

/** Peer DER certificate of a GrpcClient. */
/** @param {AcrGrpc__GrpcClient} c @returns {string} */
function acr_grpc__grpcclientPeerCert(c) {
  return gs.grpcclientPeerCert(c);
}

/** Running gRPC server handle. */
class AcrGrpc__GrpcServer {
  constructor(lfd, port, mgr) {
    this.lfd = lfd;
    this.port = port;
    this.mgr = mgr;
    Object.freeze(this);
  }
}

/**
 * Messages to a pooled handler watcher: run stream sid in a fresh handler actor, or cancel stream sid (0 stops
 * the watcher; a stale id is ignored).
 */
/** @typedef {{ tag: "AcrGrpc__GsWatchRun", sid: bigint, path: string, req: string, md: ReadonlyMap<string, string>, deadline: bigint } | { tag: "AcrGrpc__GsWatchCancel", sid: bigint }} AcrGrpc__GsWatchMsg */
/** @param {bigint} sid @param {string} path @param {string} req @param {ReadonlyMap<string, string>} md @param {bigint} deadline @returns {AcrGrpc__GsWatchMsg} */
function AcrGrpc__GsWatchRun(sid, path, req, md, deadline) { return { tag: "AcrGrpc__GsWatchRun", sid, path, req, md, deadline }; }
/** @param {bigint} sid @returns {AcrGrpc__GsWatchMsg} */
function AcrGrpc__GsWatchCancel(sid) { return { tag: "AcrGrpc__GsWatchCancel", sid }; }

/**
 * Messages handled by a server connection coordinator: frames and end-of-input from its reader,
 * streamed messages, client-stream pulls and final statuses from handler actors, idle reports, and stop.
 */
/** @typedef {{ tag: "AcrGrpc__GsInFrame", frame: h2.H2frame, atNs: bigint } | { tag: "AcrGrpc__GsInEnd", code: bigint, detail: string } | { tag: "AcrGrpc__GsEmit", sid: bigint, data: string, replyTo: Pid<AcrGrpc__GsAck>, token: bigint } | { tag: "AcrGrpc__GsEmitCancel", sid: bigint, token: bigint } | { tag: "AcrGrpc__GsPull", sid: bigint, replyTo: Pid<AcrGrpc__GsAck>, token: bigint } | { tag: "AcrGrpc__GsPullCancel", sid: bigint, token: bigint } | { tag: "AcrGrpc__GsFinish", sid: bigint, status: bigint, message: string, payload: string, unary: boolean, trailers: ReadonlyMap<string, string> } | { tag: "AcrGrpc__GsWatchIdle", w: Pid<AcrGrpc__GsWatchMsg> } | { tag: "AcrGrpc__GsStop" }} AcrGrpc__GsMsg */
/** @param {h2.H2frame} frame @param {bigint} atNs @returns {AcrGrpc__GsMsg} */
function AcrGrpc__GsInFrame(frame, atNs) { return { tag: "AcrGrpc__GsInFrame", frame, atNs }; }
/** @param {bigint} code @param {string} detail @returns {AcrGrpc__GsMsg} */
function AcrGrpc__GsInEnd(code, detail) { return { tag: "AcrGrpc__GsInEnd", code, detail }; }
/** @param {bigint} sid @param {string} data @param {Pid<AcrGrpc__GsAck>} replyTo @param {bigint} token @returns {AcrGrpc__GsMsg} */
function AcrGrpc__GsEmit(sid, data, replyTo, token) { return { tag: "AcrGrpc__GsEmit", sid, data, replyTo, token }; }
/** @param {bigint} sid @param {bigint} token @returns {AcrGrpc__GsMsg} */
function AcrGrpc__GsEmitCancel(sid, token) { return { tag: "AcrGrpc__GsEmitCancel", sid, token }; }
/** @param {bigint} sid @param {Pid<AcrGrpc__GsAck>} replyTo @param {bigint} token @returns {AcrGrpc__GsMsg} */
function AcrGrpc__GsPull(sid, replyTo, token) { return { tag: "AcrGrpc__GsPull", sid, replyTo, token }; }
/** @param {bigint} sid @param {bigint} token @returns {AcrGrpc__GsMsg} */
function AcrGrpc__GsPullCancel(sid, token) { return { tag: "AcrGrpc__GsPullCancel", sid, token }; }
/** @param {bigint} sid @param {bigint} status @param {string} message @param {string} payload @param {boolean} unary @param {ReadonlyMap<string, string>} trailers @returns {AcrGrpc__GsMsg} */
function AcrGrpc__GsFinish(sid, status, message, payload, unary, trailers) { return { tag: "AcrGrpc__GsFinish", sid, status, message, payload, unary, trailers }; }
/** @param {Pid<AcrGrpc__GsWatchMsg>} w @returns {AcrGrpc__GsMsg} */
function AcrGrpc__GsWatchIdle(w) { return { tag: "AcrGrpc__GsWatchIdle", w }; }
/** @returns {AcrGrpc__GsMsg} */
function AcrGrpc__GsStop() { return { tag: "AcrGrpc__GsStop" }; }

/** Acknowledgements to streaming handler emit and pull operations. */
/** @typedef {{ tag: "AcrGrpc__GsAckOk", token: bigint, ok: boolean } | { tag: "AcrGrpc__GsPullRes", token: bigint, item: AcrGrpc__GrpcRecvItem }} AcrGrpc__GsAck */
/** @param {bigint} token @param {boolean} ok @returns {AcrGrpc__GsAck} */
function AcrGrpc__GsAckOk(token, ok) { return { tag: "AcrGrpc__GsAckOk", token, ok }; }
/** @param {bigint} token @param {AcrGrpc__GrpcRecvItem} item @returns {AcrGrpc__GsAck} */
function AcrGrpc__GsPullRes(token, item) { return { tag: "AcrGrpc__GsPullRes", token, item }; }

/** The coordinator admits just one frame at a time from the reader. */
/** @typedef {{ tag: "AcrGrpc__GsReadNext" }} AcrGrpc__GsReadAck */
/** @returns {AcrGrpc__GsReadAck} */
function AcrGrpc__GsReadNext() { return { tag: "AcrGrpc__GsReadNext" }; }

/** Incremental segmented input, O(1) FIFO message queue, and pull waiter state for one stream. */
class AcrGrpc__GsInState {
  constructor(active, buf, msgs, err, waiter) {
    this.active = active;
    this.buf = buf;
    this.msgs = msgs;
    this.err = err;
    this.waiter = waiter;
    Object.freeze(this);
  }
}

/** Per-stream server state: path, headers, chunks, windows, response queue, trailers, deadline, clen, and input. */
class AcrGrpc__GsStream {
  constructor(path, headers, chunks, recvBytes, recvWin, unacked, remoteClosed, watcher, sendWin, respStarted, out, outOff, outBytes, trailers, finished, waiter, deadline, rxAt, clen, dataBytes, in_) {
    this.path = path;
    this.headers = headers;
    this.chunks = chunks;
    this.recvBytes = recvBytes;
    this.recvWin = recvWin;
    this.unacked = unacked;
    this.remoteClosed = remoteClosed;
    this.watcher = watcher;
    this.sendWin = sendWin;
    this.respStarted = respStarted;
    this.out = out;
    this.outOff = outOff;
    this.outBytes = outBytes;
    this.trailers = trailers;
    this.finished = finished;
    this.waiter = waiter;
    this.deadline = deadline;
    this.rxAt = rxAt;
    this.clen = clen;
    this.dataBytes = dataBytes;
    this.in_ = in_;
    Object.freeze(this);
  }
}

/**
 * Dispatch thunk of a running server: starts the method registered at path for one stream, as the entry of that
 * stream's fresh handler actor. Its !e publishes the handler capabilities, so no dispatch here is dynamic. It should
 * end by tail-calling grpc-dispatch-unary or grpc-dispatch-stream: work after the final status still holds an
 * in-flight handler slot, with no stream deadline left to cancel it. A top-level function is spawned directly, so no
 * closure is copied per call.
 */
/** @typedef {((a0: Pid<AcrGrpc__GsMsg>, a1: bigint, a2: string, a3: string, a4: ReadonlyMap<string, string>) => boolean)} AcrGrpc__GsDispatchOf */

/**
 * What a running server dispatches through: a caller-supplied thunk or a route table (use-routes
 * selects). Both publish their handlers' effects as the covariant !e, so no call here is dynamic.
 */
class AcrGrpc__GsDisp {
  constructor(thunk, routes, useRoutes) {
    this.thunk = thunk;
    this.routes = routes;
    this.useRoutes = useRoutes;
    Object.freeze(this);
  }
}

/**
 * Server connection coordinator state threaded through its actor loop; wbuf holds wire bytes (newest
 * first), progress-at the last progress event, activity its count, rx-progress the body bytes since
 * the last unit, and watchers every live handler watcher (cancelled ones included) with the stream it runs (0 once
 * its stream finished); idle holds the watchers that reported their handler gone and may take a new stream.
 */
class AcrGrpc__GsConn {
  constructor(tr, dec, enc, streams, lastSid, contSid, contChunks, contEs, connRecvWin, connUnacked, connSendWin, peerInitWin, peerMaxFrame, gotSettings, goawayIn, wbuf, wbytes, routesDispatch, routesPaths, opts, peerCert, prefaceUntil, contAt, progressAt, activity, rxProgress, bufBytes, watchers, idle, flood) {
    this.tr = tr;
    this.dec = dec;
    this.enc = enc;
    this.streams = streams;
    this.lastSid = lastSid;
    this.contSid = contSid;
    this.contChunks = contChunks;
    this.contEs = contEs;
    this.connRecvWin = connRecvWin;
    this.connUnacked = connUnacked;
    this.connSendWin = connSendWin;
    this.peerInitWin = peerInitWin;
    this.peerMaxFrame = peerMaxFrame;
    this.gotSettings = gotSettings;
    this.goawayIn = goawayIn;
    this.wbuf = wbuf;
    this.wbytes = wbytes;
    this.routesDispatch = routesDispatch;
    this.routesPaths = routesPaths;
    this.opts = opts;
    this.peerCert = peerCert;
    this.prefaceUntil = prefaceUntil;
    this.contAt = contAt;
    this.progressAt = progressAt;
    this.activity = activity;
    this.rxProgress = rxProgress;
    this.bufBytes = bufBytes;
    this.watchers = watchers;
    this.idle = idle;
    this.flood = flood;
    Object.freeze(this);
  }
}

/** Result of applying a SETTINGS payload: err is 0 or an HTTP/2 error code. */
class AcrGrpc__GsSet {
  constructor(err, st) {
    this.err = err;
    this.st = st;
    Object.freeze(this);
  }
}

/** Result of one round-robin DATA drain pass. */
class AcrGrpc__GsPass {
  constructor(st, progressed) {
    this.st = st;
    this.progressed = progressed;
    Object.freeze(this);
  }
}

/** Percent-encode a status message for the grpc-message header. */
/** @param {string} s @returns {string} */
function acr_grpc__grpcPctEncode(s) {
  return gc.grpcPctEncode(s);
}

/** Decode a percent-encoded grpc-message value. */
/** @param {string} s @returns {string} */
function acr_grpc__grpcPctDecode(s) {
  return gc.grpcPctDecode(s);
}

/** Base64-encode binary metadata ("-bin" header values). */
/** @param {string} s @returns {string} */
function acr_grpc__grpcBase64Encode(s) {
  return gc.grpcBase64Encode(s);
}

/** Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed. */
/** @param {string} s @returns {(string | null)} */
function acr_grpc__grpcBase64Decode(s) {
  return gc.grpcBase64Decode(s);
}

/** Read all decoded occurrences of a binary metadata key, in wire order. */
/** @param {ReadonlyMap<string, string>} md @param {string} k @returns {readonly string[]} */
function acr_grpc__grpcBinaryMetadataValues(md, k) {
  return gc.grpcBinaryMetadataValues(md, k);
}

/** Parse a grpc-timeout value into milliseconds; -1 when malformed. */
/** @param {string} s @returns {bigint} */
function acr_grpc__grpcParseTimeout(s) {
  return gc.grpcParseTimeout(s);
}

/** Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large). */
/** @param {bigint} ms @returns {string} */
function acr_grpc__grpcFormatTimeout(ms) {
  return gc.grpcFormatTimeout(ms);
}

/** Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping). */
/** @param {bigint} status @returns {bigint} */
function acr_grpc__grpcHttpStatusToCode(status) {
  return gc.grpcHttpStatusToCode(status);
}

/** Build a unary handler reply. */
/** @param {string} payload @param {bigint} status @param {string} message @param {ReadonlyMap<string, string>} trailers @returns {AcrGrpc__GrpcReply} */
function acr_grpc__grpcReplyFull(payload, status, message, trailers) {
  return acr_grpc__makeGrpcreply(payload, status, message, trailers);
}

/** Successful unary reply carrying payload and no custom trailers. */
/** @param {string} payload @returns {AcrGrpc__GrpcReply} */
function acr_grpc__grpcOk(payload) {
  return acr_grpc__makeGrpcreply(payload, 0n, "", new Map());
}

/** Failed unary reply (sent as a trailers-only response). */
/** @param {bigint} status @param {string} message @returns {AcrGrpc__GrpcReply} */
function acr_grpc__grpcError(status, message) {
  return acr_grpc__makeGrpcreply("", status, message, new Map());
}

/** Successful final status for a server-streaming handler. */
/** @returns {AcrGrpc__GrpcStatus} */
function acr_grpc__grpcStatusOk() {
  return acr_grpc__makeGrpcstatus(0n, "", new Map());
}

/** Failed final status for a server-streaming handler. */
/** @param {bigint} status @param {string} message @returns {AcrGrpc__GrpcStatus} */
function acr_grpc__grpcStatusError(status, message) {
  return acr_grpc__makeGrpcstatus(status, message, new Map());
}

/** An empty route table. It is pure, so covariance widens it into whatever effects its methods use. */
/** @returns {AcrGrpc__GrpcRoutesOf} */
function acr_grpc__grpcNewRoutes() {
  const u = new Map();
  const s = new Map();
  const c = new Map();
  const b = new Map();
  return acr_grpc__makeGrpcroutesof(u, s, c, b, null, null);
}

/** Build a route table from its unary and server-streaming method maps (back-compat constructor). */
/** @param {ReadonlyMap<string, AcrGrpc__GrpcUnaryM>} unary @param {ReadonlyMap<string, AcrGrpc__GrpcStreamM>} stream @caps !e @returns {AcrGrpc__GrpcRoutesOf} */
function acr_grpc__makeGrpcroutes(unary, stream) {
  const c = new Map();
  const b = new Map();
  return acr_grpc__makeGrpcroutesof(unary, stream, c, b, null, null);
}

/** Unary method map of a route table (back-compat accessor). */
/** @param {AcrGrpc__GrpcRoutesOf} routes @caps !e @returns {ReadonlyMap<string, AcrGrpc__GrpcUnaryM>} */
function acr_grpc__grpcroutesUnary(routes) {
  return acr_grpc__grpcroutesofUnary(routes);
}

/** Server-streaming method map of a route table (back-compat accessor). */
/** @param {AcrGrpc__GrpcRoutesOf} routes @caps !e @returns {ReadonlyMap<string, AcrGrpc__GrpcStreamM>} */
function acr_grpc__grpcroutesStream(routes) {
  return acr_grpc__grpcroutesofStream(routes);
}

/** Register a unary method under /<service>/<method> (replacing any method at that path). */
/** @param {AcrGrpc__GrpcRoutesOf} routes @param {string} service @param {string} method @param {AcrGrpc__GrpcUnaryFnOf} f @caps !e @returns {AcrGrpc__GrpcRoutesOf} */
function acr_grpc__grpcRouteUnary(routes, service, method, f) {
  const path = ("/" + service + "/" + method);
  return acr_grpc__makeGrpcroutesof(
    mapPut(acr_grpc__grpcroutesofUnary(routes), path, acr_grpc__makeGrpcunarym(f)),
    mapDel(acr_grpc__grpcroutesofStream(routes), path),
    mapDel(acr_grpc__grpcroutesofClientStream(routes), path),
    mapDel(acr_grpc__grpcroutesofBidi(routes), path),
    acr_grpc__grpcroutesofInterceptors(routes),
    acr_grpc__grpcroutesofPostInterceptors(routes)
  );
}

/** Register a server-streaming method under /<service>/<method> (replacing any method at that path). */
/** @param {AcrGrpc__GrpcRoutesOf} routes @param {string} service @param {string} method @param {AcrGrpc__GrpcStreamFnOf} f @caps !e @returns {AcrGrpc__GrpcRoutesOf} */
function acr_grpc__grpcRouteStream(routes, service, method, f) {
  const path = ("/" + service + "/" + method);
  return acr_grpc__makeGrpcroutesof(
    mapDel(acr_grpc__grpcroutesofUnary(routes), path),
    mapPut(acr_grpc__grpcroutesofStream(routes), path, acr_grpc__makeGrpcstreamm(f)),
    mapDel(acr_grpc__grpcroutesofClientStream(routes), path),
    mapDel(acr_grpc__grpcroutesofBidi(routes), path),
    acr_grpc__grpcroutesofInterceptors(routes),
    acr_grpc__grpcroutesofPostInterceptors(routes)
  );
}

/** Register a client-streaming method under /<service>/<method> (replacing any method at that path). */
/** @param {AcrGrpc__GrpcRoutesOf} routes @param {string} service @param {string} method @param {AcrGrpc__GrpcClientStreamFnOf} f @caps !e @returns {AcrGrpc__GrpcRoutesOf} */
function acr_grpc__grpcRouteClientStream(routes, service, method, f) {
  const path = ("/" + service + "/" + method);
  return acr_grpc__makeGrpcroutesof(
    mapDel(acr_grpc__grpcroutesofUnary(routes), path),
    mapDel(acr_grpc__grpcroutesofStream(routes), path),
    mapPut(acr_grpc__grpcroutesofClientStream(routes), path, acr_grpc__makeGrpcclientstreamm(f)),
    mapDel(acr_grpc__grpcroutesofBidi(routes), path),
    acr_grpc__grpcroutesofInterceptors(routes),
    acr_grpc__grpcroutesofPostInterceptors(routes)
  );
}

/** Register a bidirectional streaming method under /<service>/<method> (replacing any method at that path). */
/** @param {AcrGrpc__GrpcRoutesOf} routes @param {string} service @param {string} method @param {AcrGrpc__GrpcBidiFnOf} f @caps !e @returns {AcrGrpc__GrpcRoutesOf} */
function acr_grpc__grpcRouteBidi(routes, service, method, f) {
  const path = ("/" + service + "/" + method);
  return acr_grpc__makeGrpcroutesof(
    mapDel(acr_grpc__grpcroutesofUnary(routes), path),
    mapDel(acr_grpc__grpcroutesofStream(routes), path),
    mapDel(acr_grpc__grpcroutesofClientStream(routes), path),
    mapPut(acr_grpc__grpcroutesofBidi(routes), path, acr_grpc__makeGrpcbidim(f)),
    acr_grpc__grpcroutesofInterceptors(routes),
    acr_grpc__grpcroutesofPostInterceptors(routes)
  );
}

/** Prepend a pre-call server interceptor to routes (outermost added runs first for all RPC kinds). */
/** @param {AcrGrpc__GrpcRoutesOf} routes @param {AcrGrpc__GrpcInterceptorOf} ic @caps !e @returns {AcrGrpc__GrpcRoutesOf} */
function acr_grpc__grpcWithInterceptor(routes, ic) {
  return acr_grpc__grpcroutesofWithInterceptors(
    routes,
    cons(acr_grpc__makeGrpcinterceptorm(ic), acr_grpc__grpcroutesofInterceptors(routes))
  );
}

/** Prepend a post-call server interceptor to routes (runs after handler or denial for logging/trailers). */
/** @param {AcrGrpc__GrpcRoutesOf} routes @param {AcrGrpc__GrpcPostInterceptorOf} ic @caps !e @returns {AcrGrpc__GrpcRoutesOf} */
function acr_grpc__grpcWithPostInterceptor(routes, ic) {
  return acr_grpc__grpcroutesofWithPostInterceptors(
    routes,
    cons(acr_grpc__makeGrpcpostinterceptorm(ic), acr_grpc__grpcroutesofPostInterceptors(routes))
  );
}

/** Add every key of a method map to a path-mode map (1 = buffered request, 2 = streaming input). */
// local
/** @param {readonly string[]} ks @param {bigint} mode @param {ReadonlyMap<string, bigint>} acc @returns {ReadonlyMap<string, bigint>} */
function acr_grpc__pathSetAdd(ks, mode, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return acr_grpc__pathSetAdd(tail(ks), mode, mapPut(acc, head(ks), mode));
  }
}

/** Registered method paths of a route table with dispatch mode (1 = unary/server-stream, 2 = client-stream/bidi). */
// local
/** @param {AcrGrpc__GrpcRoutesOf} routes @caps !e @returns {ReadonlyMap<string, bigint>} */
function acr_grpc__routePaths(routes) {
  return acr_grpc__pathSetAdd(mapKeys(acr_grpc__grpcroutesofUnary(routes)), 1n, acr_grpc__pathSetAdd(mapKeys(acr_grpc__grpcroutesofStream(routes)), 1n, acr_grpc__pathSetAdd(mapKeys(acr_grpc__grpcroutesofClientStream(routes)), 2n, acr_grpc__pathSetAdd(mapKeys(acr_grpc__grpcroutesofBidi(routes)), 2n, new Map()))));
}

/** Convert a legacy bool path set to buffered-request mode entries. */
// local
/** @param {ReadonlyMap<string, boolean>} ps @returns {ReadonlyMap<string, bigint>} */
function acr_grpc__boolPathsToModes(ps) {
  return acr_grpc__pathSetAdd(mapKeys(ps), 1n, new Map());
}

/**
 * Default server bounds: 4 MiB messages, 100 streams, no extra handler limit, acceptors 4 (unused),
 * 10 s TLS handshakes, 15 s idle budget.
 */
/** @returns {AcrGrpc__GrpcServerOpts} */
function acr_grpc__grpcDefaultServerOpts() {
  return acr_grpc__makeGrpcserveropts(4194304n, 4194304n, 100n, 0n, 4n, 10000n, 15000n);
}

/** Largest gRPC message the 5-byte framing carries (16 MiB); max-recv and max-send are clamped to it. */
/** @returns {bigint} */
function acr_grpc__grpcMaxMessage() {
  return 16777216n;
}

/** Clamp v into [lo, hi], replacing a non-positive value with dflt first. */
// local
/** @param {bigint} v @param {bigint} dflt @param {bigint} lo @param {bigint} hi @returns {bigint} */
function acr_grpc__clampOpt(v, dflt, lo, hi) {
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
/** @param {AcrGrpc__GrpcServerOpts} o @returns {AcrGrpc__GrpcServerOpts} */
function acr_grpc__gsNormOpts(o) {
  return acr_grpc__makeGrpcserveropts(
    acr_grpc__clampOpt(acr_grpc__grpcserveroptsMaxRecv(o), 4194304n, 1n, acr_grpc__grpcMaxMessage()),
    acr_grpc__clampOpt(acr_grpc__grpcserveroptsMaxSend(o), 4194304n, 1n, acr_grpc__grpcMaxMessage()),
    acr_grpc__clampOpt(acr_grpc__grpcserveroptsMaxStreams(o), 100n, 1n, 2147483647n),
    (
      (acr_grpc__grpcserveroptsMaxHandlerMs(o) > 0n)
        ? gc.imin(acr_grpc__grpcserveroptsMaxHandlerMs(o), 1000000000n)
        : 0n
    ),
    acr_grpc__clampOpt(acr_grpc__grpcserveroptsAcceptors(o), 4n, 1n, 256n),
    acr_grpc__clampOpt(acr_grpc__grpcserveroptsHandshakeMs(o), 10000n, 1n, 86400000n),
    acr_grpc__clampOpt(acr_grpc__grpcserveroptsIdleMs(o), 15000n, 1n, 86400000n)
  );
}

/** Consume an h2 TLS state through the one-shot handoff; nil on ALPN mismatch. */
/** @param {tls.Tlsconnection} conn @caps (!io !actors !try) @returns {(h2.H2transport | null)} */
function acr_grpc__grpcH2TlsTransport(conn) {
  return gs.grpcH2TlsTransport(conn);
}

/** Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2". */
/** @param {bigint} lfd @param {string} certDer @param {string} key @param {ReadonlyMap<string, string>} opts @caps (!io !fs-ro !actors !try) @returns {(AcrGrpc__GrpcTlsLink | null)} */
function acr_grpc__grpcH2StartTls(lfd, certDer, key, opts) {
  return gs.grpcH2StartTls(lfd, certDer, key, opts);
}

/** Connect TLS 1.3 to host:port offering only ALPN "h2". */
/** @param {string} host @param {bigint} port @param {string} sni @param {ReadonlyMap<string, string>} opts @caps (!io !fs-ro !actors !try) @returns {(AcrGrpc__GrpcTlsLink | null)} */
function acr_grpc__grpcH2ConnectTls(host, port, sni, opts) {
  return gs.grpcH2ConnectTls(host, port, sni, opts);
}

/** Ask a TLS link's writer to send a KeyUpdate. */
/** @param {Pid<AcrGrpc__GrpcTlsCtl>} ctl @param {boolean} requestPeer @caps !actors @returns {boolean} */
function acr_grpc__grpcH2TlsRekey(ctl, requestPeer) {
  return gs.grpcH2TlsRekey(ctl, requestPeer);
}

/** Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation. */
// local
/** @param {string} buf @returns {h2.H2framedecoderes} */
function acr_grpc__gsDecodeFrame(buf) {
  return gs.gsDecodeFrameImpl(buf);
}

/**
 * If a mailbox cannot take the terminal message, kill the coordinator so the manager's monitor closes
 * the transport exactly once (avoiding double-close on raw TCP fds).
 */
// local
/** @param {Pid<AcrGrpc__GsMsg>} coord @caps (!actors !try) @returns {string} */
function acr_grpc__gsReaderAbort(coord) {
  sup.exitActor(coord, sym("kill"));
  return sym("coord-unavailable");
}

/** Forward EOF or a protocol error, with an out-of-band teardown on mailbox failure. */
// local
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {bigint} code @param {string} detail @caps (!actors !try) @returns {string} */
function acr_grpc__gsReaderEnd(coord, code, detail) {
  if (al_truthy(gt.grpcSend(coord, AcrGrpc__GsInEnd(code, detail)))) {
    return sym("input-ended");
  } else {
    return acr_grpc__gsReaderAbort(coord);
  }
}

/** Deliver one frame at a time, aborting when the coordinator cannot keep up. */
// local
/** @param {h2.H2transport} tr @param {string} buf @param {Pid<AcrGrpc__GsMsg>} coord @caps (!io !actors !try) @returns {string} */
function acr_grpc__gsReaderLoop(tr, buf, coord) {
  const __xar_m = acr_grpc__gsDecodeFrame(buf);
  if (false) {
    if ((!(al_truthy(gt.grpcSend(coord, AcrGrpc__GsInFrame(frame, net.acrMonotonicNs())))))) {
      return acr_grpc__gsReaderAbort(coord);
    } else {
      const __xar_msg = recvTimeout(20000n); // recv-match
      if (__xar_msg === null) {
        return acr_grpc__gsReaderAbort(coord);
      } else {
        const __xar_m_2 = __xar_msg[1];
        if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrGrpc__GsReadNext")) {
          return acr_grpc__gsReaderLoop(tr, rest, coord);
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
    return acr_grpc__gsReaderEnd(coord, code, detail);
  }
  if (false) {
    const chunk = gt.trRead(tr, 65536n);
    if (((chunk === null) || (al_len(chunk) === 0n))) {
      return acr_grpc__gsReaderEnd(coord, 0n, "eof");
    } else {
      return acr_grpc__gsReaderLoop(tr, (buf + chunk), coord);
    }
  }
  return null;
}

/** Read and verify the 24-byte client connection preface, failing fast on the first mismatching byte. */
// local
/** @param {h2.H2transport} tr @param {string} buf @param {Pid<AcrGrpc__GsMsg>} coord @caps (!io !actors !try) @returns {string} */
function acr_grpc__gsReaderPreface(tr, buf, coord) {
  const pre = h2.acrH2Preface();
  const n = gc.imin(al_len(buf), 24n);
  if ((!(al_equal(al_sub(buf, 0n, n), al_sub(pre, 0n, n))))) {
    return acr_grpc__gsReaderEnd(coord, 1n, "invalid connection preface");
  } else if ((al_len(buf) >= 24n)) {
    return acr_grpc__gsReaderLoop(tr, al_sub(buf, 24n, al_len(buf)), coord);
  } else {
    const chunk = gt.trRead(tr, 65536n);
    if (((chunk === null) || (al_len(chunk) === 0n))) {
      return acr_grpc__gsReaderEnd(coord, 0n, "eof");
    } else {
      return acr_grpc__gsReaderPreface(tr, (buf + chunk), coord);
    }
  }
}

/** Per-stream initial receive window advertised in our SETTINGS. */
// local
/** @returns {bigint} */
function acr_grpc__gsStreamWindow() {
  return 1048576n;
}

/** Connection receive window after our initial WINDOW_UPDATE. */
// local
/** @returns {bigint} */
function acr_grpc__gsConnWindow() {
  return 16777216n;
}

/** Queued response bytes above which a streaming handler's emit waits for the peer. */
// local
/** @returns {bigint} */
function acr_grpc__gsEmitBound() {
  return 1048576n;
}

/** Append wire bytes to the connection's output buffer. */
// local
/** @param {AcrGrpc__GsConn} st @param {string} wire @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsPush(st, wire) {
  return acr_grpc__gsconnWithWbytes(
    acr_grpc__gsconnWithWbuf(st, cons(wire, acr_grpc__gsconnWbuf(st))),
    al_wrap((acr_grpc__gsconnWbytes(st) + al_len(wire)))
  );
}

/** HPACK-encode pairs (advancing the encoder state in wire order) and queue the header frames. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {readonly [string, string][]} pairs @param {boolean} es @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsEmitHeaders(st, sid, pairs, es) {
  const enc = h2.acrH2HpackEncode(acr_grpc__gsconnEnc(st), pairs, true);
  return acr_grpc__gsPush(acr_grpc__gsconnWithEnc(st, tail(enc)), gc.headerFrames(sid, head(enc), 0n, acr_grpc__gsconnPeerMaxFrame(st), es, true, null));
}

/** Tell a waiting streaming handler whether its emit succeeded. */
// local
/** @param {([Pid<AcrGrpc__GsAck>, bigint] | null)} w @param {boolean} ok @caps !actors @returns {boolean} */
function acr_grpc__gsAck(w, ok) {
  if ((w === null)) {
    null;
  } else {
    send(head(w), AcrGrpc__GsAckOk(tail(w), ok));
  }
  return true;
}

/** Reply to a waiting streaming-input pull waiter. */
// local
/** @param {([Pid<AcrGrpc__GsAck>, bigint] | null)} w @param {AcrGrpc__GrpcRecvItem} item @caps !actors @returns {boolean} */
function acr_grpc__gsAckPull(w, item) {
  if ((w === null)) {
    null;
  } else {
    send(head(w), AcrGrpc__GsPullRes(tail(w), item));
  }
  return true;
}

/** Forget stream sid: cancel its handler watcher, release buffered request bytes, and wake waiters. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsDrop(st, sid) {
  const ss = acr_grpc__gsconnStreams(st);
  if ((!ss.has(sid))) {
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const w = acr_grpc__gsstreamWatcher(s);
    const nbuf = gs.grpcBufSub(acr_grpc__gsconnBufBytes(st), acr_grpc__gsstreamRecvBytes(s));
    if ((w === null)) {
      null;
    } else {
      send(w, AcrGrpc__GsWatchCancel(sid));
    }
    acr_grpc__gsAck(acr_grpc__gsstreamWaiter(s), null);
    acr_grpc__gsAckPull(acr_grpc__gsinstateWaiter(acr_grpc__gsstreamIn(s)), gs.grpcrecverr(1n, "stream cancelled"));
    return acr_grpc__gsconnWithBufBytes(acr_grpc__gsconnWithStreams(st, mapDel(ss, sid)), nbuf);
  }
}

/** Reset stream sid with err-code and forget it. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {bigint} errCode @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsReset(st, sid, errCode) {
  return acr_grpc__gsDrop(acr_grpc__gsPush(st, h2.acrH2FrameRstStream(sid, errCode)), sid);
}

/** Reset stream sid while counting against the rapid-reset / MadeYouReset flood budget (GOAWAY ENHANCE_YOUR_CALM). */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {bigint} errCode @caps (!io !actors !try !e) @returns {(AcrGrpc__GsConn | null)} */
function acr_grpc__gsResetChecked(st, sid, errCode) {
  const fl = gc.gsFloodReset(acr_grpc__gsconnFlood(st));
  if ((fl === null)) {
    return acr_grpc__gsFatal(st, 11n, "rapid reset flood");
  } else {
    return acr_grpc__gsReset(acr_grpc__gsconnWithFlood(st, fl), sid, errCode);
  }
}

/** Send an HTTP-level error response (no gRPC status) and end the stream. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {bigint} status @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsHttpError(st, sid, status) {
  return acr_grpc__gsEmitHeaders(st, sid, [cons(":status", al_str(status)), cons("content-type", "text/plain")], true);
}

/** Send a trailers-only gRPC response (HEADERS with :status 200, grpc-status and END_STREAM). */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {bigint} status @param {string} message @param {ReadonlyMap<string, string>} md @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsTrailersOnly(st, sid, status, message, md) {
  return acr_grpc__gsEmitHeaders(st, sid, append(gc.respPairs(), gc.statusPairs(status, message, md)), true);
}

/**
 * Reject a new stream before its body: answer with a trailers-only status, and when the client is
 * still sending, reset with NO_ERROR so it stops (the stream is then forgotten).
 */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {boolean} es @param {bigint} status @param {string} message @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsReject(st, sid, es, status, message) {
  const st1 = acr_grpc__gsTrailersOnly(st, sid, status, message, new Map());
  return acr_grpc__gsDrop((al_truthy(es) ? st1 : acr_grpc__gsPush(st1, h2.acrH2FrameRstStream(sid, 0n))), sid);
}

/** Reject with an HTTP status (405, 415) in the same way. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {boolean} es @param {bigint} status @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsRejectHttp(st, sid, es, status) {
  const st1 = acr_grpc__gsHttpError(st, sid, status);
  return acr_grpc__gsDrop((al_truthy(es) ? st1 : acr_grpc__gsPush(st1, h2.acrH2FrameRstStream(sid, 0n))), sid);
}

/** Store an updated stream record. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {AcrGrpc__GsStream} s @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsPut(st, sid, s) {
  return acr_grpc__gsconnWithStreams(st, mapPut(acr_grpc__gsconnStreams(st), sid, s));
}

/**
 * Largest DATA payload sent per frame, whatever SETTINGS_MAX_FRAME_SIZE the peer allows, so one frame
 * can never overshoot the per-iteration drain cap.
 */
// local
/** @returns {bigint} */
function acr_grpc__gsDataFrameMax() {
  return 16384n;
}

/** Send one DATA frame for stream s when windows allow, returning the updated connection and stream. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {AcrGrpc__GsStream} s @caps !e @returns {AcrGrpc__GsPass} */
function acr_grpc__gsSendOne(st, sid, s) {
  const out = acr_grpc__gsstreamOut(s);
  if ((out === null)) {
    return acr_grpc__makeGspass(st, null);
  } else {
    const head_2 = head(out);
    const off = acr_grpc__gsstreamOutOff(s);
    const rem = al_wrap((al_len(head_2) - off));
    const avail = gc.imin(
      gc.imin(acr_grpc__gsconnConnSendWin(st), acr_grpc__gsstreamSendWin(s)),
      gc.imin(gc.imin(acr_grpc__gsconnPeerMaxFrame(st), acr_grpc__gsDataFrameMax()), rem)
    );
    if ((avail <= 0n)) {
      return acr_grpc__makeGspass(st, null);
    } else {
      const noff = al_wrap((off + avail));
      const done = al_bool((noff >= al_len(head_2)));
      const s1 = acr_grpc__gsstreamWithOutBytes(
        acr_grpc__gsstreamWithOutOff(
          acr_grpc__gsstreamWithOut(
            acr_grpc__gsstreamWithSendWin(s, al_wrap((acr_grpc__gsstreamSendWin(s) - avail))),
            (al_truthy(done) ? tail(out) : out)
          ),
          (al_truthy(done) ? 0n : noff)
        ),
        al_wrap((acr_grpc__gsstreamOutBytes(s) - avail))
      );
      const st1 = acr_grpc__gsPush(acr_grpc__gsBump(acr_grpc__gsconnWithConnSendWin(st, al_wrap((acr_grpc__gsconnConnSendWin(st) - avail)))), h2.acrH2EncodeFrame(0n, 0n, sid, al_sub(head_2, off, noff)));
      return acr_grpc__makeGspass(acr_grpc__gsPut(st1, sid, s1), true);
    }
  }
}

/**
 * After DATA progress: release an emit waiter below the bound, and once all bytes are out send
 * the pending trailers with END_STREAM (plus RST_STREAM NO_ERROR if client still sending) and drop.
 */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsStreamTail(st, sid) {
  const ss = acr_grpc__gsconnStreams(st);
  if ((!ss.has(sid))) {
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const w = acr_grpc__gsstreamWaiter(s);
    const trl = acr_grpc__gsstreamTrailers(s);
    if (((acr_grpc__gsstreamOut(s) === null) && (!(trl === null)))) {
      acr_grpc__gsAck(w, true);
      const st1 = ((w === null) ? st : acr_grpc__gsPut(st, sid, acr_grpc__gsstreamWithWaiter(s, null)));
      const st2 = acr_grpc__gsEmitHeaders(st1, sid, trl, true);
      return acr_grpc__gsDrop((
        al_truthy(acr_grpc__gsstreamRemoteClosed(s))
          ? st2
          : acr_grpc__gsPush(st2, h2.acrH2FrameRstStream(sid, 0n))
      ), sid);
    } else if (((!(w === null)) && (acr_grpc__gsstreamOutBytes(s) < acr_grpc__gsEmitBound()))) {
      acr_grpc__gsAck(w, true);
      return acr_grpc__gsPut(st, sid, acr_grpc__gsstreamWithWaiter(s, null));
    } else {
      return st;
    }
  }
}

/** One round-robin pass sending at most one DATA frame per stream in sids. */
// local
/** @param {AcrGrpc__GsConn} st @param {readonly bigint[]} sids @param {boolean} progressed @caps (!actors !e) @returns {AcrGrpc__GsPass} */
function acr_grpc__gsDrainPass(st, sids, progressed) {
  if ((sids === null)) {
    return acr_grpc__makeGspass(st, progressed);
  } else {
    const sid = head(sids);
    const s = al_map_get_or(acr_grpc__gsconnStreams(st), sid, null);
    if (((s === null) ||
      ((acr_grpc__gsstreamOut(s) === null) &&
        (acr_grpc__gsstreamTrailers(s) === null) &&
        (acr_grpc__gsstreamWaiter(s) === null)))) {
      return acr_grpc__gsDrainPass(st, tail(sids), progressed);
    } else {
      const r = acr_grpc__gsSendOne(st, sid, s);
      const st1 = acr_grpc__gsStreamTail(acr_grpc__gspassSt(r), sid);
      return acr_grpc__gsDrainPass(st1, tail(sids), (al_truthy(progressed) ? progressed : acr_grpc__gspassProgressed(r)));
    }
  }
}

/**
 * Most response DATA bytes queued by one drain, so the coordinator returns to its loop (deadlines,
 * resets, window updates) between socket writes to a slow reader.
 */
// local
/** @returns {bigint} */
function acr_grpc__gsDrainCap() {
  return 1048576n;
}

/** Drain passes until nothing progresses or gs-drain-cap bytes left the connection window since win0. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} win0 @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsDrainFrom(st, win0) {
  const r = acr_grpc__gsDrainPass(st, mapKeys(acr_grpc__gsconnStreams(st)), null);
  if ((al_truthy(acr_grpc__gspassProgressed(r)) &&
    (al_wrap((win0 - acr_grpc__gsconnConnSendWin(acr_grpc__gspassSt(r)))) < acr_grpc__gsDrainCap()))) {
    return acr_grpc__gsDrainFrom(acr_grpc__gspassSt(r), win0);
  } else {
    return acr_grpc__gspassSt(r);
  }
}

/** Send queued DATA round-robin until everything is out, the windows block, or the drain cap is hit. */
// local
/** @param {AcrGrpc__GsConn} st @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsDrain(st) {
  return acr_grpc__gsDrainFrom(st, acr_grpc__gsconnConnSendWin(st));
}

/** True when some stream still has queued DATA the current windows allow sending. */
// local
/** @param {AcrGrpc__GsConn} st @param {readonly bigint[]} ks @caps !e @returns {boolean} */
function acr_grpc__gsSendableP(st, ks) {
  if (((ks === null) || (acr_grpc__gsconnConnSendWin(st) <= 0n))) {
    return null;
  } else if (al_truthy((() => {
    const s = (acr_grpc__gsconnStreams(st).get(head(ks)) ?? null);
    return (
      al_bool((!(acr_grpc__gsstreamOut(s) === null))) &&
      al_bool((acr_grpc__gsstreamSendWin(s) > 0n))
    );
  })())) {
    return true;
  } else {
    return acr_grpc__gsSendableP(st, tail(ks));
  }
}

/** Queue one encoded gRPC message on stream sid, sending the response HEADERS first if needed. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {AcrGrpc__GsStream} s @param {string} wire @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsQueueMsg(st, sid, s, wire) {
  const st1 = (
    al_truthy(acr_grpc__gsstreamRespStarted(s))
      ? st
      : acr_grpc__gsEmitHeaders(st, sid, gc.respPairs(), null)
  );
  const s1 = acr_grpc__gsstreamWithOutBytes(
    acr_grpc__gsstreamWithOut(
      acr_grpc__gsstreamWithRespStarted(s, true),
      append(acr_grpc__gsstreamOut(s), [wire])
    ),
    al_wrap((acr_grpc__gsstreamOutBytes(s) + al_len(wire)))
  );
  return acr_grpc__gsPut(st1, sid, s1);
}

/** Handle a streamed message from a server-streaming handler. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {string} data @param {Pid<AcrGrpc__GsAck>} replyTo @param {bigint} token @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsOnEmit(st, sid, data, replyTo, token) {
  const ss = acr_grpc__gsconnStreams(st);
  const waiter = cons(replyTo, token);
  if (((!ss.has(sid)) ||
    al_truthy(acr_grpc__gsstreamFinished((ss.get(sid) ?? null))) ||
    (!(acr_grpc__gsstreamWaiter((ss.get(sid) ?? null)) === null)))) {
    acr_grpc__gsAck(waiter, null);
    return st;
  } else if ((al_len(data) > acr_grpc__grpcserveroptsMaxSend(acr_grpc__gsconnOpts(st)))) {
    acr_grpc__gsAck(waiter, null);
    return acr_grpc__gsOnFinish(st, sid, 8n, "response message exceeds max send message size", "", null, new Map());
  } else {
    const __xar_m = pb.grpcEncodeFrame(null, data);
    if (false) {
      acr_grpc__gsAck(waiter, null);
      return acr_grpc__gsOnFinish(st, sid, 8n, "response message exceeds gRPC framing limit", "", null, new Map());
    }
    if (false) {
      const st1 = acr_grpc__gsQueueMsg(st, sid, (ss.get(sid) ?? null), wire);
      const s1 = (acr_grpc__gsconnStreams(st1).get(sid) ?? null);
      const st2 = acr_grpc__gsPut(st1, sid, acr_grpc__gsstreamWithWaiter(s1, waiter));
      return acr_grpc__gsDrain(st2);
    }
    return null;
  }
}

/**
 * Handle a handler's final status: the first one wins; unary success sends HEADERS + DATA + trailers,
 * and any status before response headers becomes a trailers-only response.
 */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {bigint} status @param {string} message @param {string} payload @param {boolean} unary @param {ReadonlyMap<string, string>} md @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsOnFinish(st, sid, status, message, payload, unary, md) {
  const ss = acr_grpc__gsconnStreams(st);
  if (((!ss.has(sid)) || al_truthy(acr_grpc__gsstreamFinished((ss.get(sid) ?? null))))) {
    return st;
  } else {
    const tooBig = (
      al_truthy(unary)
        ? (
          al_bool((status === 0n)) &&
          al_bool((al_len(payload) > acr_grpc__grpcserveroptsMaxSend(acr_grpc__gsconnOpts(st))))
        )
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
    const st1 = acr_grpc__gsBump(((al_len(wire) > 0n) ? acr_grpc__gsQueueMsg(st, sid, (ss.get(sid) ?? null), wire) : st));
    const s1 = (acr_grpc__gsconnStreams(st1).get(sid) ?? null);
    if (((!al_truthy(acr_grpc__gsstreamRespStarted(s1))) && (acr_grpc__gsstreamOut(s1) === null))) {
      const st2 = acr_grpc__gsTrailersOnly(st1, sid, status1, message1, md);
      return acr_grpc__gsDrop((
        al_truthy(acr_grpc__gsstreamRemoteClosed(s1))
          ? st2
          : acr_grpc__gsPush(st2, h2.acrH2FrameRstStream(sid, 0n))
      ), sid);
    } else {
      const in1 = acr_grpc__gsstreamIn(s1);
      const nbuf = gs.grpcBufSub(acr_grpc__gsconnBufBytes(st1), acr_grpc__gsstreamRecvBytes(s1));
      const s2 = acr_grpc__gsstreamWithRecvBytes(
        acr_grpc__gsstreamWithIn(
          acr_grpc__gsstreamWithFinished(
            acr_grpc__gsstreamWithTrailers(s1, gc.statusPairs(status1, message1, md)),
            true
          ),
          acr_grpc__makeGsinstate(
            acr_grpc__gsinstateActive(in1),
            gs.grpcInputEmpty(),
            gs.mqEmpty(),
            null,
            null
          )
        ),
        0n
      );
      acr_grpc__gsAckPull(acr_grpc__gsinstateWaiter(in1), gs.grpcrecverr(1n, "stream closed"));
      return acr_grpc__gsDrain(acr_grpc__gsPut(acr_grpc__gsconnWithBufBytes(st1, nbuf), sid, s2));
    }
  }
}

/**
 * Credit stream receive window based solely on complete unconsumed queued messages (excluding the
 * in-progress frame in buf so large single messages up to max-recv never deadlock), charging
 * 64 B per-message overhead and enforcing mq-max-queued-msgs against zero-length message DoS.
 */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsCreditStreamIn(st, sid) {
  const ss = acr_grpc__gsconnStreams(st);
  if ((!ss.has(sid))) {
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const in_ = acr_grpc__gsstreamIn(s);
    const un = acr_grpc__gsstreamUnacked(s);
    const mq = acr_grpc__gsinstateMsgs(in_);
    if (((!al_truthy(acr_grpc__gsstreamRemoteClosed(s))) &&
      (un >= al_wrap(al_div(acr_grpc__gsStreamWindow(), 4n))) &&
      (gs.mqPressureBytes(mq) < al_wrap(al_div(acr_grpc__gsStreamWindow(), 2n))) &&
      (gs.msgqueueCount(mq) < gs.mqMaxQueuedMsgs()))) {
      const s1 = acr_grpc__gsstreamWithUnacked(
        acr_grpc__gsstreamWithRecvWin(s, al_wrap((acr_grpc__gsstreamRecvWin(s) + un))),
        0n
      );
      return acr_grpc__gsPush(acr_grpc__gsPut(st, sid, s1), h2.acrH2FrameWindowUpdate(sid, un));
    } else {
      return st;
    }
  }
}

/** Handle GsPull from a client-streaming or bidi handler: pop buffered message in O(1), return EOF/error, or park. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {Pid<AcrGrpc__GsAck>} replyTo @param {bigint} token @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsOnPull(st, sid, replyTo, token) {
  const ss = acr_grpc__gsconnStreams(st);
  const w = cons(replyTo, token);
  if (((!ss.has(sid)) || al_truthy(acr_grpc__gsstreamFinished((ss.get(sid) ?? null))))) {
    acr_grpc__gsAckPull(w, gs.grpcrecverr(1n, "stream closed"));
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const in_ = acr_grpc__gsstreamIn(s);
    const mq = acr_grpc__gsinstateMsgs(in_);
    const err = acr_grpc__gsinstateErr(in_);
    if ((!al_truthy(gs.mqEmptyP(mq)))) {
      const pr = gs.mqPop(mq);
      const m = head(pr);
      const newHeld = gs.grpcInBuffered(acr_grpc__gsinstateBuf(in_), tail(pr));
      const nbuf = al_wrap((gs.grpcBufSub(acr_grpc__gsconnBufBytes(st), acr_grpc__gsstreamRecvBytes(s)) + newHeld));
      if ((!(m === null))) {
        acr_grpc__gsAckPull(w, gs.grpcrecvmsg(m));
      }
      return acr_grpc__gsCreditStreamIn(acr_grpc__gsPut(acr_grpc__gsconnWithBufBytes(st, nbuf), sid, acr_grpc__gsstreamWithRecvBytes(
        acr_grpc__gsstreamWithIn(s, acr_grpc__gsinstateWithMsgs(in_, tail(pr))),
        newHeld
      )), sid);
    } else if ((!(err === null))) {
      acr_grpc__gsAckPull(w, gs.grpcrecverr(head(err), tail(err)));
      return st;
    } else if (al_truthy(acr_grpc__gsstreamRemoteClosed(s))) {
      acr_grpc__gsAckPull(w, gs.grpcrecveof());
      return st;
    } else {
      if ((!(acr_grpc__gsinstateWaiter(in_) === null))) {
        acr_grpc__gsAckPull(acr_grpc__gsinstateWaiter(in_), gs.grpcrecverr(1n, "superseded recv"));
      }
      return acr_grpc__gsPut(st, sid, acr_grpc__gsstreamWithIn(s, acr_grpc__gsinstateWithWaiter(in_, w)));
    }
  }
}

/** Retract a timed-out pull waiter on stream sid without closing the stream. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {bigint} token @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsCancelPull(st, sid, token) {
  const s = al_map_get_or(acr_grpc__gsconnStreams(st), sid, null);
  if ((s === null)) {
    return st;
  } else {
    const in_ = acr_grpc__gsstreamIn(s);
    const w = acr_grpc__gsinstateWaiter(in_);
    if (((!(w === null)) && (tail(w) === token))) {
      return acr_grpc__gsPut(st, sid, acr_grpc__gsstreamWithIn(s, acr_grpc__gsinstateWithWaiter(in_, null)));
    } else {
      return st;
    }
  }
}

/** Run a unary handler in its actor and report its final status and payload. */
// local
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {bigint} sid @param {((a0: string, a1: ReadonlyMap<string, string>) => AcrGrpc__GrpcReply)} f @param {string} req @param {ReadonlyMap<string, string>} md @caps (!io !actors !e) @returns {boolean} */
function acr_grpc__gsRunUnary(coord, sid, f, req, md) {
  const r = f(req, md);
  send(
    coord,
    AcrGrpc__GsFinish(
      sid,
      acr_grpc__grpcreplyStatus(r),
      acr_grpc__grpcreplyMessage(r),
      acr_grpc__grpcreplyPayload(r),
      true,
      acr_grpc__grpcreplyTrailers(r)
    )
  );
  return true;
}

/** Run a server-streaming handler in its actor with a synchronous emit, then report its final status. */
// local
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {bigint} sid @param {((a0: string, a1: ReadonlyMap<string, string>, a2: AcrGrpc__GrpcEmitter) => AcrGrpc__GrpcStatus)} f @param {string} req @param {ReadonlyMap<string, string>} md @caps (!io !actors !e) @returns {boolean} */
function acr_grpc__gsRunStream(coord, sid, f, req, md) {
  const me = self();
  const r = f(req, md, acr_grpc__makeGrpcemitter(coord, sid, me));
  send(
    coord,
    AcrGrpc__GsFinish(
      sid,
      acr_grpc__grpcstatusStatus(r),
      acr_grpc__grpcstatusMessage(r),
      "",
      null,
      acr_grpc__grpcstatusTrailers(r)
    )
  );
  return true;
}

/**
 * Run a typed unary handler for stream sid, for a GsDispatchOf thunk: !e publishes the handler's
 * capabilities, so a typed server dispatches its methods with no dynamic call at all.
 */
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {bigint} sid @param {((a0: string, a1: ReadonlyMap<string, string>) => AcrGrpc__GrpcReply)} f @param {string} req @param {ReadonlyMap<string, string>} md @caps (!io !actors !e) @returns {boolean} */
function acr_grpc__grpcDispatchUnary(coord, sid, f, req, md) {
  return acr_grpc__gsRunUnary(coord, sid, f, req, md);
}

/** Run a typed server-streaming handler for stream sid, for a GsDispatchOf thunk. */
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {bigint} sid @param {((a0: string, a1: ReadonlyMap<string, string>, a2: AcrGrpc__GrpcEmitter) => AcrGrpc__GrpcStatus)} f @param {string} req @param {ReadonlyMap<string, string>} md @caps (!io !actors !e) @returns {boolean} */
function acr_grpc__grpcDispatchStream(coord, sid, f, req, md) {
  return acr_grpc__gsRunStream(coord, sid, f, req, md);
}

/** Discard acknowledgements from earlier emits without extending the current wait. */
// local
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {bigint} sid @param {bigint} token @param {bigint} until @caps (!io !actors) @returns {boolean} */
function acr_grpc__gsAwaitEmit(coord, sid, token, until) {
  const left = gc.msUntil(until, net.acrMonotonicNs());
  if ((left === 0n)) {
    send(coord, AcrGrpc__GsEmitCancel(sid, token));
    return null;
  } else {
    const __xar_msg = recvTimeout(left); // recv-match
    if (__xar_msg === null) {
      send(coord, AcrGrpc__GsEmitCancel(sid, token));
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsAckOk")) {
        const tok = __xar_m.token;
        const ok = __xar_m.ok;
        if ((tok === token)) {
          return ok;
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsAckOk")) {
        return acr_grpc__gsAwaitEmit(coord, sid, token, until);
      }
      return null;
    }
  }
}

/** Wait for this emit only. Timeout retracts its waiter by terminating the stream if still pending. */
/** @param {AcrGrpc__GrpcEmitter} em @param {string} msg @caps (!io !actors) @returns {boolean} */
function acr_grpc__grpcEmit(em, msg) {
  const coord = acr_grpc__grpcemitterCoord(em);
  const sid = acr_grpc__grpcemitterSid(em);
  const token = net.acrMonotonicNs();
  send(coord, AcrGrpc__GsEmit(sid, msg, acr_grpc__grpcemitterMe(em), token));
  return acr_grpc__gsAwaitEmit(coord, sid, token, al_wrap((token + 60000000000n)));
}

/** Send one framed response message from a bidirectional streaming handler; nil on client-stream or failure. */
/** @param {AcrGrpc__GrpcStream} strm @param {string} msg @caps (!io !actors) @returns {boolean} */
function acr_grpc__grpcStreamSend(strm, msg) {
  if ((!al_truthy(acr_grpc__grpcstreamCanSend(strm)))) {
    return null;
  } else {
    const me = self();
    const coord = acr_grpc__grpcstreamCoord(strm);
    const sid = acr_grpc__grpcstreamSid(strm);
    const token = net.acrMonotonicNs();
    send(coord, AcrGrpc__GsEmit(sid, msg, me, token));
    return acr_grpc__gsAwaitEmit(coord, sid, token, al_wrap((token + 60000000000n)));
  }
}

/** Discard stale pull replies and wait up to until for token's GrpcRecvItem. */
// local
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {bigint} sid @param {bigint} token @param {bigint} until @caps (!io !actors) @returns {AcrGrpc__GrpcRecvItem} */
function acr_grpc__gsAwaitPull(coord, sid, token, until) {
  const left = gc.msUntil(until, net.acrMonotonicNs());
  if ((left === 0n)) {
    send(coord, AcrGrpc__GsPullCancel(sid, token));
    return gs.grpcrecverr(4n, "recv timeout");
  } else {
    const __xar_msg = recvTimeout(left); // recv-match
    if (__xar_msg === null) {
      send(coord, AcrGrpc__GsPullCancel(sid, token));
      return gs.grpcrecverr(4n, "recv timeout");
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsPullRes")) {
        const tok = __xar_m.token;
        const item = __xar_m.item;
        if ((tok === token)) {
          return item;
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsPullRes")) {
        return acr_grpc__gsAwaitPull(coord, sid, token, until);
      }
      return null;
    }
  }
}

/** Receive the next client message (or EOF/error) on a client-stream or bidi handler within timeout-ms. */
/** @param {AcrGrpc__GrpcStream} strm @param {bigint} timeoutMs @caps (!io !actors) @returns {AcrGrpc__GrpcRecvItem} */
function acr_grpc__grpcStreamRecvTimeout(strm, timeoutMs) {
  const me = self();
  const coord = acr_grpc__grpcstreamCoord(strm);
  const sid = acr_grpc__grpcstreamSid(strm);
  const token = net.acrMonotonicNs();
  const ms = ((timeoutMs > 0n) ? gc.imin(timeoutMs, 86400000n) : 60000n);
  send(coord, AcrGrpc__GsPull(sid, me, token));
  return acr_grpc__gsAwaitPull(coord, sid, token, al_wrap((token + al_wrap((ms * 1000000n)))));
}

/** Receive the next client message (or EOF/error) on a client-stream or bidi handler. */
/** @param {AcrGrpc__GrpcStream} strm @caps (!io !actors) @returns {AcrGrpc__GrpcRecvItem} */
function acr_grpc__grpcStreamRecv(strm) {
  return acr_grpc__grpcStreamRecvTimeout(strm, 60000n);
}

/** Run pre-call interceptors in order, threading modified metadata or short-circuiting on denial. */
// local
/** @param {readonly AcrGrpc__GrpcInterceptorM[]} ics @param {AcrGrpc__GrpcCallInfo} info @caps !e @returns {AcrGrpc__GrpcInterceptRes} */
function acr_grpc__gsRunPre(ics, info) {
  if ((ics === null)) {
    return AcrGrpc__GrpcInterceptAllow(acr_grpc__grpccallinfoMetadata(info));
  } else {
    const __xar_m = acr_grpc__grpcinterceptormF(head(ics))(info);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GrpcInterceptAllow")) {
      const md1 = __xar_m.md;
      return acr_grpc__gsRunPre(tail(ics), acr_grpc__grpccallinfoWithMetadata(info, md1));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GrpcInterceptDeny")) {
      const code = __xar_m.status;
      const msg = __xar_m.message;
      const trl = __xar_m.trailers;
      return AcrGrpc__GrpcInterceptDeny(code, msg, trl);
    }
    return null;
  }
}

/** Run post-call interceptors in order, threading response trailers. */
// local
/** @param {readonly AcrGrpc__GrpcPostInterceptorM[]} pics @param {AcrGrpc__GrpcCallInfo} info @param {bigint} status @param {string} msg @param {ReadonlyMap<string, string>} trl @caps !e @returns {ReadonlyMap<string, string>} */
function acr_grpc__gsRunPost(pics, info, status, msg, trl) {
  if ((pics === null)) {
    return trl;
  } else {
    return acr_grpc__gsRunPost(tail(pics), info, status, msg, acr_grpc__grpcpostinterceptormF(head(pics))(info, status, msg, trl));
  }
}

/** Identify the RPC kind registered for path in routes. */
// local
/** @param {AcrGrpc__GrpcRoutesOf} routes @param {string} path @caps !e @returns {string} */
function acr_grpc__gsRouteKind(routes, path) {
  if (acr_grpc__grpcroutesofUnary(routes).has(path)) {
    return sym("unary");
  } else if (acr_grpc__grpcroutesofStream(routes).has(path)) {
    return sym("server-stream");
  } else if (acr_grpc__grpcroutesofClientStream(routes).has(path)) {
    return sym("client-stream");
  } else {
    return sym("bidi");
  }
}

/** Run post-call interceptors and send GsFinish to the connection coordinator. */
// local
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {bigint} sid @param {readonly AcrGrpc__GrpcPostInterceptorM[]} pics @param {AcrGrpc__GrpcCallInfo} info @param {bigint} status @param {string} msg @param {string} payload @param {boolean} unary @param {ReadonlyMap<string, string>} trl @caps (!actors !e) @returns {boolean} */
function acr_grpc__gsFinishSend(coord, sid, pics, info, status, msg, payload, unary, trl) {
  const trl1 = acr_grpc__gsRunPost(pics, info, status, msg, trl);
  send(coord, AcrGrpc__GsFinish(sid, status, msg, payload, unary, trl1));
  return true;
}

/**
 * Run the method registered at path (unary, server-stream, client-stream, or bidi) wrapped by any
 * configured pre/post interceptors.
 */
// local
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {bigint} sid @param {AcrGrpc__GrpcRoutesOf} routes @param {string} path @param {string} req @param {ReadonlyMap<string, string>} md @param {bigint} deadline @caps (!io !actors !e) @returns {boolean} */
function acr_grpc__gsRunHandler(coord, sid, routes, path, req, md, deadline) {
  const kind = acr_grpc__gsRouteKind(routes, path);
  const info0 = acr_grpc__makeGrpccallinfo(path, md, deadline, kind);
  const pics = acr_grpc__grpcroutesofPostInterceptors(routes);
  const __xar_m = acr_grpc__gsRunPre(acr_grpc__grpcroutesofInterceptors(routes), info0);
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GrpcInterceptDeny")) {
    const code = __xar_m.status;
    const msg = __xar_m.message;
    const trl = __xar_m.trailers;
    return acr_grpc__gsFinishSend(coord, sid, pics, info0, code, msg, "", null, trl);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GrpcInterceptAllow")) {
    const md1 = __xar_m.md;
    const info1 = acr_grpc__grpccallinfoWithMetadata(info0, md1);
    if (al_eq(kind, sym("unary"))) {
      const r = (acr_grpc__grpcunarymF((acr_grpc__grpcroutesofUnary(routes).get(path) ?? null)))(req, md1);
      return acr_grpc__gsFinishSend(coord, sid, pics, info1, acr_grpc__grpcreplyStatus(r), acr_grpc__grpcreplyMessage(r), acr_grpc__grpcreplyPayload(r), true, acr_grpc__grpcreplyTrailers(r));
    } else if (al_eq(kind, sym("server-stream"))) {
      const me = self();
      const r = (acr_grpc__grpcstreammF((acr_grpc__grpcroutesofStream(routes).get(path) ?? null)))(req, md1, acr_grpc__makeGrpcemitter(coord, sid, me));
      return acr_grpc__gsFinishSend(coord, sid, pics, info1, acr_grpc__grpcstatusStatus(r), acr_grpc__grpcstatusMessage(r), "", null, acr_grpc__grpcstatusTrailers(r));
    } else if (al_eq(kind, sym("client-stream"))) {
      const r = (acr_grpc__grpcclientstreammF((acr_grpc__grpcroutesofClientStream(routes).get(path) ?? null)))(md1, acr_grpc__makeGrpcstream(coord, sid, null));
      return acr_grpc__gsFinishSend(coord, sid, pics, info1, acr_grpc__grpcreplyStatus(r), acr_grpc__grpcreplyMessage(r), acr_grpc__grpcreplyPayload(r), true, acr_grpc__grpcreplyTrailers(r));
    } else {
      const r = (acr_grpc__grpcbidimF((acr_grpc__grpcroutesofBidi(routes).get(path) ?? null)))(md1, acr_grpc__makeGrpcstream(coord, sid, true));
      return acr_grpc__gsFinishSend(coord, sid, pics, info1, acr_grpc__grpcstatusStatus(r), acr_grpc__grpcstatusMessage(r), "", null, acr_grpc__grpcstatusTrailers(r));
    }
  }
  return null;
}

/** Placeholder thunk stored by a route-table dispatch source; it is never called. */
// local
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {bigint} sid @param {string} path @param {string} req @param {ReadonlyMap<string, string>} md @caps !e @returns {boolean} */
function acr_grpc__gsNoDispatch(coord, sid, path, req, md) {
  return null;
}

/**
 * Kill the handler and exit only once it is really gone (a handler in dirty I/O dies late), so the
 * watcher's exit, which frees the coordinator's in-flight slot, never precedes the handler's.
 */
// local
/** @param {Pid<AcrGrpc__GsAck>} hp @caps (!actors !try) @returns {string} */
function acr_grpc__gsKillHandler(hp) {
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
/** @param {AcrGrpc__GsDisp} dispatch @param {AcrGrpc__GrpcCallInfo} info @caps (!e !try) @returns {ReadonlyMap<string, string>} */
function acr_grpc__gsCrashTrailers(dispatch, info) {
  if ((!al_truthy(acr_grpc__gsdispUseRoutes(dispatch)))) {
    return new Map();
  } else {
    const pics = acr_grpc__grpcroutesofPostInterceptors(acr_grpc__gsdispRoutes(dispatch));
    const r = (
      (pics === null)
        ? null
        : xaTry(
          (() => {
            return acr_grpc__gsRunPost(pics, info, 2n, "handler crashed", new Map());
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
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {AcrGrpc__GsDisp} dispatch @param {bigint} sid @param {Pid<AcrGrpc__GsAck>} hp @param {AcrGrpc__GrpcCallInfo} info @caps (!io !actors !e !try) @returns {string} */
function acr_grpc__gsWatch(coord, dispatch, sid, hp, info) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrGrpc__GsWatchCancel")) {
    const c = __xar_msg.sid;
    if (((c === sid) || (c === 0n))) {
      return acr_grpc__gsKillHandler(hp);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrGrpc__GsWatchCancel")) {
    return acr_grpc__gsWatch(coord, dispatch, sid, hp, info);
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    if (al_equal(p, coord)) {
      return acr_grpc__gsKillHandler(hp);
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if (al_equal(p, hp)) {
      if ((!(al_eq(reason, sym("normal"))))) {
        {
          const trl = acr_grpc__gsCrashTrailers(dispatch, info);
          if (al_truthy(gt.grpcSend(coord, AcrGrpc__GsFinish(sid, 2n, "handler crashed", "", null, trl)))) {
            null;
          } else {
            sup.exitActor(coord, sym("kill"));
          }
        }
        return sym("crashed");
      } else if (al_truthy(gt.grpcSend(coord, AcrGrpc__GsWatchIdle(self())))) {
        return acr_grpc__gsWatchIdle(coord, dispatch);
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
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {AcrGrpc__GsDisp} dispatch @caps (!io !actors !e !try) @returns {string} */
function acr_grpc__gsWatchIdle(coord, dispatch) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrGrpc__GsWatchRun")) {
    const sid = __xar_msg.sid;
    const path = __xar_msg.path;
    const req = __xar_msg.req;
    const md = __xar_msg.md;
    const deadline = __xar_msg.deadline;
    const kind = (
      al_truthy(acr_grpc__gsdispUseRoutes(dispatch))
        ? acr_grpc__gsRouteKind(acr_grpc__gsdispRoutes(dispatch), path)
        : sym("unary")
    );
    const info = acr_grpc__makeGrpccallinfo(path, md, deadline, kind);
    const hp = acr_grpc__gsSpawnHandler(coord, dispatch, sid, path, req, md, deadline);
    monitor(hp);
    return acr_grpc__gsWatch(coord, dispatch, sid, hp, info);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrGrpc__GsWatchCancel")) {
    const c = __xar_msg.sid;
    if ((c === 0n)) {
      return sym("stopped");
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrGrpc__GsWatchCancel")) {
    return acr_grpc__gsWatchIdle(coord, dispatch);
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
/** @param {AcrGrpc__GsDispatchOf} thunk @param {Pid<AcrGrpc__GsMsg>} coord @param {bigint} sid @param {string} path @param {string} req @param {ReadonlyMap<string, string>} md @caps (!io !actors !e) @returns {Pid<AcrGrpc__GsAck>} */
function acr_grpc__gsSpawnThunk(thunk, coord, sid, path, req, md) {
  return spawn(thunk, [coord, sid, path, req, md]);
}

/**
 * Spawn the fresh handler actor of one stream: the server's dispatch thunk itself, or a closure over its route
 * table (spawning a closure copies what it captures). Watchers run no user code.
 */
// local
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {AcrGrpc__GsDisp} disp @param {bigint} sid @param {string} path @param {string} req @param {ReadonlyMap<string, string>} md @param {bigint} deadline @caps (!io !actors !e !try) @returns {Pid<AcrGrpc__GsAck>} */
function acr_grpc__gsSpawnHandler(coord, disp, sid, path, req, md, deadline) {
  if (al_truthy(acr_grpc__gsdispUseRoutes(disp))) {
    const routes = acr_grpc__gsdispRoutes(disp);
    return spawn(
      (() => {
        return acr_grpc__gsRunHandler(coord, sid, routes, path, req, md, deadline);
      }),
      null
    );
  } else {
    return acr_grpc__gsSpawnThunk(acr_grpc__gsdispThunk(disp), coord, sid, path, req, md);
  }
}

/**
 * Spawn a pooled watcher. Watchers outlive their streams (only their handlers are per call), so a busy
 * connection spawns one actor per RPC rather than two.
 */
// local
/** @param {Pid<AcrGrpc__GsMsg>} coord @param {AcrGrpc__GsDisp} dispatch @caps (!io !actors !e !try) @returns {Pid<AcrGrpc__GsWatchMsg>} */
function acr_grpc__gsSpawnWatcher(coord, dispatch) {
  return spawn(
    (() => {
      monitor(coord);
      return acr_grpc__gsWatchIdle(coord, dispatch);
    }),
    null
  );
}

/**
 * Idle watchers a connection keeps for reuse (never more than max-streams); a watcher reporting idle past this
 * bound is stopped.
 */
// local
/** @returns {bigint} */
function acr_grpc__gsPoolCap() {
  return 64n;
}

/** Live watchers that are not idle: running a handler, finishing one, or being cancelled. */
// local
/** @param {AcrGrpc__GsConn} st @caps !e @returns {bigint} */
function acr_grpc__gsBusyHandlers(st) {
  return al_wrap((al_len(acr_grpc__gsconnWatchers(st)) - al_len(acr_grpc__gsconnIdle(st))));
}

/** Run stream sid through an idle watcher, or a new monitored one, and record it on the stream. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {AcrGrpc__GsStream} s0 @param {string} req @param {ReadonlyMap<string, string>} md @caps (!io !actors !e !try) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsStartHandler(st, sid, s0, req, md) {
  const idle = acr_grpc__gsconnIdle(st);
  const w = (
    (idle === null)
      ? acr_grpc__gsSpawnWatcher(self(), acr_grpc__gsconnRoutesDispatch(st))
      : head(idle)
  );
  if ((idle === null)) {
    monitor(w);
  }
  send(
    w,
    AcrGrpc__GsWatchRun(sid, acr_grpc__gsstreamPath(s0), req, md, acr_grpc__gsstreamDeadline(s0))
  );
  return acr_grpc__gsPut(acr_grpc__gsBump(acr_grpc__gsconnWithWatchers(
    acr_grpc__gsconnWithIdle(st, ((idle === null) ? idle : tail(idle))),
    mapPut(acr_grpc__gsconnWatchers(st), w, sid)
  )), sid, acr_grpc__gsstreamWithWatcher(s0, w));
}

/**
 * Unlink watcher w from stream sid, if the stream still names it, so completing or dropping the stream no
 * longer cancels a watcher whose handler already finished.
 */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {Pid<AcrGrpc__GsWatchMsg>} w @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsDetach(st, sid, w) {
  const s = al_map_get_or(acr_grpc__gsconnStreams(st), sid, null);
  if (((s === null) || (!(al_equal(acr_grpc__gsstreamWatcher(s), w))))) {
    return st;
  } else {
    return acr_grpc__gsPut(st, sid, acr_grpc__gsstreamWithWatcher(s, null));
  }
}

/**
 * A handler reported stream sid's final status: unlink the stream's watcher first (it reports idle once the
 * handler is gone).
 */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsFinishedBy(st, sid) {
  const s = al_map_get_or(acr_grpc__gsconnStreams(st), sid, null);
  const w = ((s === null) ? null : acr_grpc__gsstreamWatcher(s));
  if (((w === null) || (!(al_equal(al_map_get_or(acr_grpc__gsconnWatchers(st), w, 0n), sid))))) {
    return st;
  } else {
    return acr_grpc__gsDetach(acr_grpc__gsconnWithWatchers(st, mapPut(acr_grpc__gsconnWatchers(st), w, 0n)), sid, w);
  }
}

/**
 * A watcher's handler exited normally: fail its stream if no final status arrived first (a handler that ended
 * itself early), then pool the watcher, or stop it past the pool bound.
 */
// local
/** @param {AcrGrpc__GsConn} st @param {Pid<AcrGrpc__GsWatchMsg>} w @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsWatcherIdle(st, w) {
  const sid = al_map_get_or(acr_grpc__gsconnWatchers(st), w, -1n);
  if ((sid < 0n)) {
    return st;
  } else {
    const s = al_map_get_or(acr_grpc__gsconnStreams(st), sid, null);
    const st0 = acr_grpc__gsconnWithWatchers(st, mapPut(acr_grpc__gsconnWatchers(st), w, 0n));
    const st1 = (
      ((s === null) || (!(al_equal(acr_grpc__gsstreamWatcher(s), w))))
        ? st0
        : acr_grpc__gsOnFinish(acr_grpc__gsDetach(st0, sid, w), sid, 2n, "handler exited without a status", "", null, new Map())
    );
    if ((al_len(acr_grpc__gsconnIdle(st1)) >= gc.imin(acr_grpc__gsPoolCap(), acr_grpc__grpcserveroptsMaxStreams(acr_grpc__gsconnOpts(st1))))) {
      send(w, AcrGrpc__GsWatchCancel(0n));
      return st1;
    } else {
      return acr_grpc__gsconnWithIdle(st1, cons(w, acr_grpc__gsconnIdle(st1)));
    }
  }
}

/**
 * Handler metadata: request headers with "-bin" values decoded, client-sent grpc-peer-cert-bin
 * removed, and the verified mTLS client certificate (DER) added under grpc-peer-cert-bin.
 */
// local
/** @param {AcrGrpc__GsConn} st @param {ReadonlyMap<string, string>} hdrs @caps !e @returns {ReadonlyMap<string, string>} */
function acr_grpc__gsHandlerMd(st, hdrs) {
  const md = gc.mdDecode(mapDel(mapDel(hdrs, "grpc-peer-cert-bin"), "grpc-peer-cert"));
  if ((al_len(acr_grpc__gsconnPeerCert(st)) === 0n)) {
    return md;
  } else {
    return mapPut(md, "grpc-peer-cert-bin", acr_grpc__gsconnPeerCert(st));
  }
}

/**
 * Calculate one RPC deadline from the first HEADERS, including the configured server cap.
 * Clamps effective duration to 1_000_000_000 ms (~11.5 days) so ns conversion never wraps i64.
 */
// local
/** @param {AcrGrpc__GsConn} st @param {ReadonlyMap<string, string>} hdrs @param {bigint} atNs @caps !e @returns {bigint} */
function acr_grpc__gsDeadline(st, hdrs, atNs) {
  const cap = acr_grpc__grpcserveroptsMaxHandlerMs(acr_grpc__gsconnOpts(st));
  const tmo = (
    hdrs.has("grpc-timeout")
      ? acr_grpc__grpcParseTimeout((hdrs.get("grpc-timeout") ?? null))
      : -1n
  );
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
/** @param {AcrGrpc__GsStream} s @param {bigint} now @returns {boolean} */
function acr_grpc__gsExpiredP(s, now) {
  return (
    al_bool((acr_grpc__gsstreamDeadline(s) > 0n)) &&
    al_bool((acr_grpc__gsstreamDeadline(s) <= now))
  );
}

/** Drop unsent DATA at expiration. Reset if sending trailers would leave a partial gRPC message. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {AcrGrpc__GsStream} s @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsExpire(st, sid, s) {
  if ((!al_truthy(acr_grpc__gsstreamRespStarted(s)))) {
    return acr_grpc__gsReject(st, sid, acr_grpc__gsstreamRemoteClosed(s), 4n, "deadline exceeded");
  } else if ((acr_grpc__gsstreamOutOff(s) > 0n)) {
    return acr_grpc__gsReset(st, sid, 8n);
  } else {
    return acr_grpc__gsDrop(acr_grpc__gsEmitHeaders(st, sid, gc.statusPairs(4n, "deadline exceeded", new Map()), true), sid);
  }
}

/**
 * Validate a complete request body (exactly one uncompressed message within max-recv, else INTERNAL or
 * RESOURCE_EXHAUSTED), then start the handler actor unless max-streams handlers are already live.
 */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {AcrGrpc__GsStream} s0 @param {string} body @caps (!io !actors !e !try) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsDispatchBody(st, sid, s0, body) {
  const __xar_m = pb.grpcDecodeStream(body);
  if (false) {
    return acr_grpc__gsDrop(acr_grpc__gsTrailersOnly(st, sid, 13n, ("malformed grpc request frame: " + e), new Map()), sid);
  }
  if (false) {
    if ((!(al_len(frames) === 1n))) {
      return acr_grpc__gsDrop(acr_grpc__gsTrailersOnly(st, sid, 13n, ("unary request must carry exactly one message, got " + al_str(al_len(frames))), new Map()), sid);
    } else if (al_truthy(pb.grpcframeCompressed(head(frames)))) {
      return acr_grpc__gsDrop(acr_grpc__gsTrailersOnly(st, sid, 13n, "compressed message without grpc-encoding", new Map()), sid);
    } else if ((al_len(pb.grpcframePayload(head(frames))) > acr_grpc__grpcserveroptsMaxRecv(acr_grpc__gsconnOpts(st)))) {
      return acr_grpc__gsDrop(acr_grpc__gsTrailersOnly(st, sid, 8n, "request exceeds max receive message size", new Map()), sid);
    } else if ((acr_grpc__gsBusyHandlers(st) >= acr_grpc__grpcserveroptsMaxStreams(acr_grpc__gsconnOpts(st)))) {
      return acr_grpc__gsDrop(acr_grpc__gsTrailersOnly(st, sid, 14n, "too many in-flight handlers", new Map()), sid);
    } else {
      const md = acr_grpc__gsHandlerMd(st, acr_grpc__gsstreamHeaders(s0));
      if (al_truthy(acr_grpc__gsExpiredP(s0, net.acrMonotonicNs()))) {
        return acr_grpc__gsExpire(st, sid, s0);
      } else {
        return acr_grpc__gsStartHandler(st, sid, s0, pb.grpcframePayload(head(frames)), md);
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
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {AcrGrpc__GsStream} s @caps (!io !actors !e !try) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsDispatch(st, sid, s) {
  const nbuf = gs.grpcBufSub(acr_grpc__gsconnBufBytes(st), acr_grpc__gsstreamRecvBytes(s));
  const s0 = acr_grpc__gsstreamWithRecvBytes(acr_grpc__gsstreamWithChunks(s, null), 0n);
  const st0 = acr_grpc__gsPut(acr_grpc__gsconnWithBufBytes(st, nbuf), sid, s0);
  if (al_truthy(acr_grpc__gsExpiredP(s0, net.acrMonotonicNs()))) {
    return acr_grpc__gsExpire(st0, sid, s0);
  } else {
    return acr_grpc__gsDispatchBody(st0, sid, s0, bytesConcat(reverse(acr_grpc__gsstreamChunks(s))));
  }
}

/**
 * Open a validated new stream: answer HTTP and gRPC protocol errors at once, otherwise record it
 * (dispatching immediately when the HEADERS already ended the stream).
 */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {readonly [string, string][]} pairs @param {boolean} es @param {bigint} atNs @caps (!io !actors !e !try) @returns {(AcrGrpc__GsConn | null)} */
function acr_grpc__gsOpenStream(st, sid, pairs, es, atNs) {
  const r = gc.gsReqHdrs(pairs);
  const ps = gc.gsreqhdrsPseudo(r);
  const hs = gc.gsreqhdrsHeaders(r);
  const path = al_map_get_or(ps, ":path", "");
  const tmoS = al_map_get_or(hs, "grpc-timeout", "");
  const enc = al_map_get_or(hs, "grpc-encoding", "identity");
  const clen = gc.gsHdrClen(hs);
  if ((!(al_equal(gc.gsreqhdrsErr(r), "")))) {
    return acr_grpc__gsResetChecked(st, sid, 1n);
  } else if ((al_truthy(es) && (clen > 0n))) {
    return acr_grpc__gsResetChecked(st, sid, 1n);
  } else if ((!(al_equal((ps.get(":method") ?? null), "POST")))) {
    return acr_grpc__gsRejectHttp(st, sid, es, 405n);
  } else if ((!(al_truthy(gc.grpcContentTypeP(al_map_get_or(hs, "content-type", "")))))) {
    return acr_grpc__gsRejectHttp(st, sid, es, 415n);
  } else if ((!(al_equal(al_map_get_or(hs, "te", ""), "trailers")))) {
    return acr_grpc__gsReject(st, sid, es, 13n, "te: trailers required");
  } else if ((!(al_equal(enc, "identity")))) {
    return acr_grpc__gsReject(st, sid, es, 12n, ("unsupported grpc-encoding " + enc));
  } else if ((hs.has("grpc-timeout") && (acr_grpc__grpcParseTimeout(tmoS) < 0n))) {
    return acr_grpc__gsReject(st, sid, es, 13n, "malformed grpc-timeout");
  } else if ((!acr_grpc__gsconnRoutesPaths(st).has(path))) {
    return acr_grpc__gsReject(st, sid, es, 12n, ("unknown method " + path));
  } else {
    const streamIn = al_bool(((acr_grpc__gsconnRoutesPaths(st).get(path) ?? null) === 2n));
    const s = acr_grpc__makeGsstream(
      path,
      hs,
      null,
      0n,
      acr_grpc__gsStreamWindow(),
      0n,
      es,
      null,
      acr_grpc__gsconnPeerInitWin(st),
      null,
      null,
      0n,
      0n,
      null,
      null,
      null,
      acr_grpc__gsDeadline(st, hs, atNs),
      atNs,
      clen,
      0n,
      acr_grpc__makeGsinstate(streamIn, gs.grpcInputEmpty(), gs.mqEmpty(), null, null)
    );
    const st1 = acr_grpc__gsPut(st, sid, s);
    if (((!al_truthy(streamIn)) &&
      (clen > al_wrap((acr_grpc__grpcserveroptsMaxRecv(acr_grpc__gsconnOpts(st)) + 5n))))) {
      return acr_grpc__gsReject(st1, sid, es, 8n, "request exceeds max receive message size");
    } else if (al_truthy(acr_grpc__gsExpiredP(s, net.acrMonotonicNs()))) {
      return acr_grpc__gsExpire(st1, sid, s);
    } else if (al_truthy(streamIn)) {
      if ((acr_grpc__gsBusyHandlers(st1) >= acr_grpc__grpcserveroptsMaxStreams(acr_grpc__gsconnOpts(st1)))) {
        return acr_grpc__gsReject(st1, sid, es, 14n, "too many in-flight handlers");
      } else {
        return acr_grpc__gsStartHandler(st1, sid, s, "", acr_grpc__gsHandlerMd(st1, hs));
      }
    } else if (al_truthy(es)) {
      return acr_grpc__gsDispatch(st1, sid, s);
    } else {
      return st1;
    }
  }
}

/** Decode before admitting the stream, since all header blocks share a dynamic table. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {string} block @param {boolean} es @param {bigint} atNs @caps (!io !actors !e !try) @returns {(AcrGrpc__GsConn | null)} */
function acr_grpc__gsFinishHeaders(st, sid, block, es, atNs) {
  const __xar_m = gc.gsHpackDecode(acr_grpc__gsconnDec(st), block, 0n, 0n, 0n, 0n, null);
  if (false) {
    return acr_grpc__gsFatal(st, 9n, detail);
  }
  if (false) {
    const st1 = acr_grpc__gsconnWithDec(st, dec1);
    const ss = acr_grpc__gsconnStreams(st1);
    if (ss.has(sid)) {
      const s = (ss.get(sid) ?? null);
      if (al_truthy(acr_grpc__gsstreamRemoteClosed(s))) {
        return acr_grpc__gsResetChecked(st1, sid, 5n);
      } else if ((!al_truthy(es))) {
        return acr_grpc__gsResetChecked(st1, sid, 1n);
      } else if ((!(al_equal(gc.gsreqhdrsErr(gc.gsParseHdrs(pairs, true, null, gc.makeGsreqhdrs("", new Map(), new Map()), new Map())), "")))) {
        return acr_grpc__gsResetChecked(st1, sid, 1n);
      } else if (((acr_grpc__gsstreamClen(s) >= 0n) &&
        (!(acr_grpc__gsstreamDataBytes(s) === acr_grpc__gsstreamClen(s))))) {
        return acr_grpc__gsResetChecked(st1, sid, 1n);
      } else if (al_truthy(acr_grpc__gsstreamFinished(s))) {
        return acr_grpc__gsPut(st1, sid, acr_grpc__gsstreamWithRemoteClosed(s, true));
      } else if (al_truthy(acr_grpc__gsinstateActive(acr_grpc__gsstreamIn(s)))) {
        return acr_grpc__gsOnDataStream(st1, sid, s, "", 0n, true, atNs);
      } else {
        const s1 = acr_grpc__gsstreamWithRemoteClosed(s, true);
        return acr_grpc__gsDispatch(acr_grpc__gsPut(st1, sid, s1), sid, s1);
      }
    } else if (((sid & 1n) === 0n)) {
      return acr_grpc__gsFatal(st1, 1n, "even stream id from client");
    } else if ((sid <= acr_grpc__gsconnLastSid(st1))) {
      return acr_grpc__gsFatal(st1, 1n, "HEADERS on closed or non-increasing stream ID");
    } else {
      const st2 = acr_grpc__gsconnWithFlood(
        acr_grpc__gsconnWithLastSid(st1, sid),
        gc.gsFloodOpen(acr_grpc__gsconnFlood(st1))
      );
      if (al_truthy(acr_grpc__gsconnGoawayIn(st2))) {
        return acr_grpc__gsResetChecked(st2, sid, 7n);
      } else if (((al_len(acr_grpc__gsconnStreams(st2)) >= acr_grpc__grpcserveroptsMaxStreams(acr_grpc__gsconnOpts(st2))) ||
        (acr_grpc__gsBusyHandlers(st2) >= acr_grpc__grpcserveroptsMaxStreams(acr_grpc__gsconnOpts(st2))))) {
        return acr_grpc__gsResetChecked(st2, sid, 7n);
      } else {
        return acr_grpc__gsOpenStream(st2, sid, pairs, es, atNs);
      }
    }
  }
  return null;
}

/** Handle HEADERS: start a CONTINUATION sequence or finish the block now. */
// local
/** @param {AcrGrpc__GsConn} st @param {h2.H2frame} frame @param {bigint} atNs @caps (!io !actors !e !try) @returns {(AcrGrpc__GsConn | null)} */
function acr_grpc__gsOnHeaders(st, frame, atNs) {
  const flags = h2.h2frameFlags(frame);
  const sid = h2.h2frameStreamId(frame);
  const es = al_bool((!((flags & 1n) === 0n)));
  const block = gc.stripHeaders(flags, h2.h2framePayload(frame));
  if (((flags & 4n) === 0n)) {
    return acr_grpc__gsconnWithContAt(
      acr_grpc__gsconnWithContEs(
        acr_grpc__gsconnWithContChunks(acr_grpc__gsconnWithContSid(st, sid), [block]),
        es
      ),
      atNs
    );
  } else {
    return acr_grpc__gsFinishHeaders(st, sid, block, es, atNs);
  }
}

/**
 * Handle a frame while a header block is open: only CONTINUATION on the same stream is legal, and
 * blocks over 64 frames or 256 KiB are refused (ENHANCE_YOUR_CALM).
 */
// local
/** @param {AcrGrpc__GsConn} st @param {h2.H2frame} frame @caps (!io !actors !e !try) @returns {(AcrGrpc__GsConn | null)} */
function acr_grpc__gsOnContinuation(st, frame) {
  const sid = acr_grpc__gsconnContSid(st);
  if (((!(h2.h2frameFtype(frame) === 9n)) || (!(h2.h2frameStreamId(frame) === sid)))) {
    return acr_grpc__gsFatal(st, 1n, "expected CONTINUATION");
  } else {
    const chunks = cons(h2.h2framePayload(frame), acr_grpc__gsconnContChunks(st));
    if (((al_len(chunks) > 64n) || (gc.chunksLen(chunks, 0n) > 262144n))) {
      return acr_grpc__gsFatal(st, 11n, "header block too large");
    } else if (((h2.h2frameFlags(frame) & 4n) === 0n)) {
      return acr_grpc__gsconnWithContChunks(st, chunks);
    } else {
      const es = acr_grpc__gsconnContEs(st);
      return acr_grpc__gsFinishHeaders(acr_grpc__gsconnWithContEs(
        acr_grpc__gsconnWithContChunks(acr_grpc__gsconnWithContSid(st, 0n), null),
        null
      ), sid, bytesConcat(reverse(chunks)), es, acr_grpc__gsconnContAt(st));
    }
  }
}

/** Credit the connection receive window once a quarter of it has been consumed. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} n @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsCreditConn(st, n) {
  const un = al_wrap((acr_grpc__gsconnConnUnacked(st) + n));
  if ((un >= al_wrap(al_div(acr_grpc__gsConnWindow(), 4n)))) {
    return acr_grpc__gsPush(acr_grpc__gsconnWithConnUnacked(
      acr_grpc__gsconnWithConnRecvWin(st, al_wrap((acr_grpc__gsconnConnRecvWin(st) + un))),
      0n
    ), h2.acrH2FrameWindowUpdate(0n, un));
  } else {
    return acr_grpc__gsconnWithConnUnacked(st, un);
  }
}

/**
 * Request body bytes that count as one unit of idle-budget progress, so a 1-byte trickle cannot
 * keep an otherwise idle connection alive.
 */
// local
/** @returns {bigint} */
function acr_grpc__gsRxUnit() {
  return 16384n;
}

/** Record one progress event (first SETTINGS, handler start or finish, response DATA, request body). */
// local
/** @param {AcrGrpc__GsConn} st @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsBump(st) {
  return acr_grpc__gsconnWithActivity(st, al_wrap((acr_grpc__gsconnActivity(st) + 1n)));
}

/** Count accepted request body bytes, recording progress once per gs-rx-unit bytes. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} n @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsRxCredit(st, n) {
  const total = al_wrap((acr_grpc__gsconnRxProgress(st) + n));
  if ((total >= acr_grpc__gsRxUnit())) {
    return acr_grpc__gsBump(acr_grpc__gsconnWithRxProgress(st, 0n));
  } else {
    return acr_grpc__gsconnWithRxProgress(st, total);
  }
}

/**
 * Feed DATA bytes into a streaming-input (client-stream or bidi) stream in O(1) amortized queue time,
 * enforcing the per-connection buffered request cap and waking a pull waiter or failing on framing error.
 */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {AcrGrpc__GsStream} s @param {string} data @param {bigint} n @param {boolean} es @param {bigint} atNs @caps (!io !actors !try !e) @returns {(AcrGrpc__GsConn | null)} */
function acr_grpc__gsOnDataStream(st, sid, s, data, n, es, atNs) {
  const in_ = acr_grpc__gsstreamIn(s);
  const pw = acr_grpc__gsinstateWaiter(in_);
  const baseBuf = gs.grpcBufSub(acr_grpc__gsconnBufBytes(st), acr_grpc__gsstreamRecvBytes(s));
  if (((pw === null) &&
    (al_wrap((acr_grpc__gsconnBufBytes(st) + al_len(data))) > gs.grpcMaxConnBuf()))) {
    return acr_grpc__gsResetChecked(st, sid, 11n);
  } else {
    const fr = gs.grpcFeedFrames(
      acr_grpc__gsinstateBuf(in_),
      data,
      acr_grpc__grpcserveroptsMaxRecv(acr_grpc__gsconnOpts(st)),
      es
    );
    const ferr = gs.grpcfeedresErr(fr);
    const mq1 = gs.mqPushList(acr_grpc__gsinstateMsgs(in_), gs.grpcfeedresMsgs(fr));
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
      return acr_grpc__gsResetChecked(st, sid, 11n);
    } else {
      const in1 = acr_grpc__makeGsinstate(
        true,
        gs.grpcfeedresBuf(fr),
        tail(popRes),
        ((acr_grpc__gsinstateErr(in_) === null) ? ferr : acr_grpc__gsinstateErr(in_)),
        ((al_truthy(deliverMsg) || al_truthy(deliverErr) || al_truthy(deliverEof)) ? null : pw)
      );
      const s1 = acr_grpc__gsstreamWithIn(
        acr_grpc__gsstreamWithRxAt(
          acr_grpc__gsstreamWithRemoteClosed(
            acr_grpc__gsstreamWithUnacked(
              acr_grpc__gsstreamWithRecvWin(
                acr_grpc__gsstreamWithRecvBytes(s, newHeld),
                al_wrap((acr_grpc__gsstreamRecvWin(s) - n))
              ),
              al_wrap((acr_grpc__gsstreamUnacked(s) + n))
            ),
            es
          ),
          ((al_len(data) > 0n) ? atNs : acr_grpc__gsstreamRxAt(s))
        ),
        in1
      );
      const st1 = acr_grpc__gsCreditStreamIn(acr_grpc__gsPut(acr_grpc__gsRxCredit(acr_grpc__gsconnWithBufBytes(st, nbuf), al_len(data)), sid, s1), sid);
      if ((al_truthy(deliverMsg) && (!(pw === null)) && (!(popM === null)))) {
        acr_grpc__gsAckPull(pw, gs.grpcrecvmsg(popM));
      } else if ((al_truthy(deliverErr) && (!(pw === null)) && (!(ferr === null)))) {
        acr_grpc__gsAckPull(pw, gs.grpcrecverr(head(ferr), tail(ferr)));
      } else if ((al_truthy(deliverEof) && (!(pw === null)))) {
        acr_grpc__gsAckPull(pw, gs.grpcrecveof());
      } else {
        null;
      }
      if ((!(ferr === null))) {
        return acr_grpc__gsOnFinish(st1, sid, head(ferr), tail(ferr), "", null, new Map());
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
/** @param {AcrGrpc__GsConn} st @param {h2.H2frame} frame @param {bigint} atNs @caps (!io !actors !e !try) @returns {(AcrGrpc__GsConn | null)} */
function acr_grpc__gsOnData(st, frame, atNs) {
  const sid = h2.h2frameStreamId(frame);
  const flags = h2.h2frameFlags(frame);
  const payload = h2.h2framePayload(frame);
  const n = al_len(payload);
  const es = al_bool((!((flags & 1n) === 0n)));
  const cwin = al_wrap((acr_grpc__gsconnConnRecvWin(st) - n));
  if ((cwin < 0n)) {
    return acr_grpc__gsFatal(st, 3n, "connection receive window exceeded");
  } else {
    const st0 = acr_grpc__gsCreditConn(acr_grpc__gsconnWithConnRecvWin(st, cwin), n);
    const ss = acr_grpc__gsconnStreams(st0);
    const s0 = al_map_get_or(ss, sid, null);
    if (((s0 === null) && al_truthy(acr_grpc__gsIdleSidP(st0, sid)))) {
      return acr_grpc__gsFatal(st0, 1n, "DATA on idle stream");
    } else if ((s0 === null)) {
      return st0;
    } else if (al_truthy(acr_grpc__gsstreamRemoteClosed(s0))) {
      return acr_grpc__gsResetChecked(st0, sid, 5n);
    } else if ((al_wrap((acr_grpc__gsstreamRecvWin(s0) - n)) < 0n)) {
      return acr_grpc__gsResetChecked(st0, sid, 3n);
    } else if (al_truthy(acr_grpc__gsstreamFinished(s0))) {
      return acr_grpc__gsPut(st0, sid, acr_grpc__gsstreamWithRemoteClosed(
        acr_grpc__gsstreamWithRecvWin(s0, al_wrap((acr_grpc__gsstreamRecvWin(s0) - n))),
        es
      ));
    } else {
      const data = gc.stripData(flags, payload);
      const dlen = al_len(data);
      const dtot = al_wrap((acr_grpc__gsstreamDataBytes(s0) + dlen));
      const clen = acr_grpc__gsstreamClen(s0);
      const s = acr_grpc__gsstreamWithDataBytes(s0, dtot);
      if (((clen >= 0n) && ((dtot > clen) || (al_truthy(es) && (!(dtot === clen)))))) {
        return acr_grpc__gsResetChecked(st0, sid, 1n);
      } else if (al_truthy(acr_grpc__gsinstateActive(acr_grpc__gsstreamIn(s)))) {
        return acr_grpc__gsOnDataStream(st0, sid, s, data, n, es, atNs);
      } else {
        const total = al_wrap((acr_grpc__gsstreamRecvBytes(s) + dlen));
        const nbuf = al_wrap((acr_grpc__gsconnBufBytes(st0) + dlen));
        if ((total > al_wrap((acr_grpc__grpcserveroptsMaxRecv(acr_grpc__gsconnOpts(st0)) + 5n)))) {
          return acr_grpc__gsReject(st0, sid, es, 8n, "request exceeds max receive message size");
        } else if ((nbuf > gs.grpcMaxConnBuf())) {
          return acr_grpc__gsResetChecked(st0, sid, 11n);
        } else {
          const un = al_wrap((acr_grpc__gsstreamUnacked(s) + n));
          const credit = (al_bool((!al_truthy(es))) && al_bool((un >= al_wrap(al_div(acr_grpc__gsStreamWindow(), 4n)))));
          const s1 = acr_grpc__gsstreamWithRxAt(
            acr_grpc__gsstreamWithRemoteClosed(
              acr_grpc__gsstreamWithUnacked(
                acr_grpc__gsstreamWithRecvWin(
                  acr_grpc__gsstreamWithRecvBytes(
                    acr_grpc__gsstreamWithChunks(
                      s,
                      ((dlen > 0n) ? cons(data, acr_grpc__gsstreamChunks(s)) : acr_grpc__gsstreamChunks(s))
                    ),
                    total
                  ),
                  al_wrap((al_wrap((acr_grpc__gsstreamRecvWin(s) - n)) + (al_truthy(credit) ? un : 0n)))
                ),
                (al_truthy(credit) ? 0n : un)
              ),
              es
            ),
            ((dlen > 0n) ? atNs : acr_grpc__gsstreamRxAt(s))
          );
          const st1 = acr_grpc__gsPut(acr_grpc__gsRxCredit(acr_grpc__gsconnWithBufBytes(
            (al_truthy(credit) ? acr_grpc__gsPush(st0, h2.acrH2FrameWindowUpdate(sid, un)) : st0),
            nbuf
          ), dlen), sid, s1);
          if (al_truthy(es)) {
            return acr_grpc__gsDispatch(st1, sid, s1);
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
/** @param {ReadonlyMap<bigint, AcrGrpc__GsStream>} ss @param {readonly bigint[]} ks @param {bigint} best @returns {bigint} */
function acr_grpc__gsMaxWin(ss, ks, best) {
  if ((ks === null)) {
    return best;
  } else {
    const w = acr_grpc__gsstreamSendWin((ss.get(head(ks)) ?? null));
    return acr_grpc__gsMaxWin(ss, tail(ks), ((w > best) ? w : best));
  }
}

/** Add delta to every stream send window in one linear pass (overflow already checked against peak). */
// local
/** @param {ReadonlyMap<bigint, AcrGrpc__GsStream>} ss @param {readonly bigint[]} ks @param {bigint} delta @returns {ReadonlyMap<bigint, AcrGrpc__GsStream>} */
function acr_grpc__gsAdjustWins(ss, ks, delta) {
  if ((ks === null)) {
    return ss;
  } else {
    const s = (ss.get(head(ks)) ?? null);
    const nw = al_wrap((acr_grpc__gsstreamSendWin(s) + delta));
    return acr_grpc__gsAdjustWins(mapPut(ss, head(ks), acr_grpc__gsstreamWithSendWin(s, nw)), tail(ks), delta);
  }
}

/** Apply peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning the first error code or 0. */
// local
/** @param {AcrGrpc__GsConn} st @param {string} p @param {bigint} _off @caps !e @returns {AcrGrpc__GsSet} */
function acr_grpc__gsSettingsLoop(st, p, _off) {
  const ss = acr_grpc__gsconnStreams(st);
  const oldIw = acr_grpc__gsconnPeerInitWin(st);
  const mw = (
    al_truthy(gc.grpcSettingsHasIwsP(p, 0n, al_len(p)))
      ? acr_grpc__gsMaxWin(ss, mapKeys(ss), -4294967296n)
      : -4294967296n
  );
  const res = gc.grpcParseSettings(p, oldIw, mw, acr_grpc__gsconnPeerMaxFrame(st), 0n, null);
  const err = gc.grpcsettingsErr(res);
  if ((!(err === 0n))) {
    return acr_grpc__makeGsset(err, st);
  } else {
    const enc0 = acr_grpc__gsconnEnc(st);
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
    const ss1 = ((delta === 0n) ? ss : acr_grpc__gsAdjustWins(ss, mapKeys(ss), delta));
    return acr_grpc__makeGsset(
      0n,
      acr_grpc__gsconnWithPeerMaxFrame(
        acr_grpc__gsconnWithPeerInitWin(
          acr_grpc__gsconnWithStreams(acr_grpc__gsconnWithEnc(st, enc1), ss1),
          iw
        ),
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
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @caps !e @returns {boolean} */
function acr_grpc__gsIdleSidP(st, sid) {
  return (al_bool(((sid & 1n) === 0n)) || al_bool((sid > acr_grpc__gsconnLastSid(st))));
}

/** Handle WINDOW_UPDATE for the connection or one stream, then send any DATA it unblocked. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {bigint} inc @caps (!io !actors !try !e) @returns {(AcrGrpc__GsConn | null)} */
function acr_grpc__gsOnWindowUpdate(st, sid, inc) {
  const ss = acr_grpc__gsconnStreams(st);
  if (((inc === 0n) && (sid === 0n))) {
    return acr_grpc__gsFatal(st, 1n, "zero connection WINDOW_UPDATE");
  } else if (((inc === 0n) && (!ss.has(sid)) && al_truthy(acr_grpc__gsIdleSidP(st, sid)))) {
    return acr_grpc__gsFatal(st, 1n, "WINDOW_UPDATE on idle stream");
  } else if ((inc === 0n)) {
    return acr_grpc__gsResetChecked(st, sid, 1n);
  } else if ((sid === 0n)) {
    const nw = al_wrap((acr_grpc__gsconnConnSendWin(st) + inc));
    if ((nw > 2147483647n)) {
      return acr_grpc__gsFatal(st, 3n, "connection window overflow");
    } else {
      return acr_grpc__gsDrain(acr_grpc__gsconnWithConnSendWin(st, nw));
    }
  } else if (ss.has(sid)) {
    const nw = al_wrap((acr_grpc__gsstreamSendWin((ss.get(sid) ?? null)) + inc));
    if ((nw > 2147483647n)) {
      return acr_grpc__gsResetChecked(st, sid, 3n);
    } else {
      return acr_grpc__gsDrain(acr_grpc__gsPut(st, sid, acr_grpc__gsstreamWithSendWin((ss.get(sid) ?? null), nw)));
    }
  } else if (al_truthy(acr_grpc__gsIdleSidP(st, sid))) {
    return acr_grpc__gsFatal(st, 1n, "WINDOW_UPDATE on idle stream");
  } else {
    return st;
  }
}

/** Dispatch one validated frame by type; nil means the connection was torn down. */
// local
/** @param {AcrGrpc__GsConn} st @param {h2.H2frame} frame @param {bigint} atNs @caps (!io !actors !e !try) @returns {(AcrGrpc__GsConn | null)} */
function acr_grpc__gsOnFrame(st, frame, atNs) {
  const ftype = h2.h2frameFtype(frame);
  const flags = h2.h2frameFlags(frame);
  const sid = h2.h2frameStreamId(frame);
  const payload = h2.h2framePayload(frame);
  if ((!(acr_grpc__gsconnContSid(st) === 0n))) {
    return acr_grpc__gsOnContinuation(st, frame);
  } else if (((!al_truthy(acr_grpc__gsconnGotSettings(st))) && (!((ftype === 4n) && ((flags & 1n) === 0n))))) {
    return acr_grpc__gsFatal(st, 1n, "first frame must be SETTINGS");
  } else if ((ftype === 0n)) {
    return acr_grpc__gsOnData(st, frame, atNs);
  } else if ((ftype === 1n)) {
    return acr_grpc__gsOnHeaders(st, frame, atNs);
  } else if ((ftype === 3n)) {
    if (((!acr_grpc__gsconnStreams(st).has(sid)) && al_truthy(acr_grpc__gsIdleSidP(st, sid)))) {
      return acr_grpc__gsFatal(st, 1n, "RST_STREAM on idle stream");
    } else {
      const fl = gc.gsFloodReset(acr_grpc__gsconnFlood(st));
      if ((fl === null)) {
        return acr_grpc__gsFatal(st, 11n, "rapid reset flood");
      } else {
        return acr_grpc__gsDrop(acr_grpc__gsconnWithFlood(st, fl), sid);
      }
    }
  } else if ((ftype === 4n)) {
    if ((!((flags & 1n) === 0n))) {
      return st;
    } else {
      const fl = gc.gsFloodCtl(acr_grpc__gsconnFlood(st));
      if ((fl === null)) {
        return acr_grpc__gsFatal(st, 11n, "control frame flood");
      } else {
        const r = acr_grpc__gsSettingsLoop(acr_grpc__gsconnWithFlood(
          (
            al_truthy(acr_grpc__gsconnGotSettings(st))
              ? st
              : acr_grpc__gsBump(acr_grpc__gsconnWithGotSettings(st, true))
          ),
          fl
        ), payload, 0n);
        if ((acr_grpc__gssetErr(r) === 0n)) {
          return acr_grpc__gsDrain(acr_grpc__gsPush(acr_grpc__gssetSt(r), h2.acrH2FrameSettingsAck()));
        } else {
          return acr_grpc__gsFatal(st, acr_grpc__gssetErr(r), "invalid SETTINGS");
        }
      }
    }
  } else if ((ftype === 5n)) {
    return acr_grpc__gsFatal(st, 1n, "PUSH_PROMISE from client");
  } else if ((ftype === 6n)) {
    if ((!((flags & 1n) === 0n))) {
      return st;
    } else {
      const fl = gc.gsFloodCtl(acr_grpc__gsconnFlood(st));
      if ((fl === null)) {
        return acr_grpc__gsFatal(st, 11n, "control frame flood");
      } else {
        return acr_grpc__gsPush(acr_grpc__gsconnWithFlood(st, fl), h2.acrH2FramePing(payload, true));
      }
    }
  } else if ((ftype === 7n)) {
    return acr_grpc__gsconnWithGoawayIn(st, true);
  } else if ((ftype === 8n)) {
    return acr_grpc__gsOnWindowUpdate(st, sid, (gc.rdU32(payload, 0n) & 2147483647n));
  } else if ((ftype === 9n)) {
    return acr_grpc__gsFatal(st, 1n, "unexpected CONTINUATION");
  } else {
    return st;
  }
}

/** Cancel every live handler watcher and release every waiting emit. */
// local
/** @param {AcrGrpc__GsConn} st @param {readonly bigint[]} ks @caps (!actors !e) @returns {boolean} */
function acr_grpc__gsCancelAll(st, ks) {
  if ((ks === null)) {
    return true;
  } else {
    acr_grpc__gsDrop(st, head(ks));
    return acr_grpc__gsCancelAll(st, tail(ks));
  }
}

/** Reset the wire batch after a successful write without copying an already-empty state. */
// local
/** @param {AcrGrpc__GsConn} st @caps !e @returns {AcrGrpc__GsConn} */
function acr_grpc__gsClearOut(st) {
  if ((acr_grpc__gsconnWbuf(st) === null)) {
    return st;
  } else {
    return acr_grpc__gsconnWithWbytes(acr_grpc__gsconnWithWbuf(st, null), 0n);
  }
}

/** Flush the output buffer under budget ms (at least 1). */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} ms @caps (!io !actors !try !e) @returns {boolean} */
function acr_grpc__gsWriteOutMs(st, ms) {
  const wb = acr_grpc__gsconnWbuf(st);
  if ((wb === null)) {
    return true;
  } else {
    return gs.gsWriteLoopImpl(acr_grpc__gsconnTr(st), bytesConcat(reverse(wb)), 0n, ((ms < 1n) ? 1n : ms));
  }
}

/** Try to deliver already queued frames on input failure without holding teardown behind a slow peer. */
// local
/** @param {AcrGrpc__GsConn} st @caps (!io !actors !try !e) @returns {(AcrGrpc__GsConn | null)} */
function acr_grpc__gsInputClosed(st) {
  acr_grpc__gsWriteOutMs(st, 1000n);
  acr_grpc__gsShutdown(st);
  return null;
}

/** Flush the output buffer: bounded by the preface deadline until SETTINGS arrived, then 10 s per chunk. */
// local
/** @param {AcrGrpc__GsConn} st @caps (!io !actors !try !e) @returns {boolean} */
function acr_grpc__gsWriteOut(st) {
  return acr_grpc__gsWriteOutMs(st, (
    al_truthy(acr_grpc__gsconnGotSettings(st))
      ? 10000n
      : gc.msUntil(acr_grpc__gsconnPrefaceUntil(st), net.acrMonotonicNs())
  ));
}

/** Tear the connection down: cancel handlers, stop idle watchers and close the transport exactly once. */
// local
/** @param {AcrGrpc__GsConn} st @caps (!io !actors !try !e) @returns {boolean} */
function acr_grpc__gsShutdown(st) {
  acr_grpc__gsCancelAll(st, mapKeys(acr_grpc__gsconnStreams(st)));
  acr_grpc__gsStopIdle(acr_grpc__gsconnIdle(st));
  return gt.trClose(acr_grpc__gsconnTr(st));
}

/** Stop every idle pooled watcher. */
// local
/** @param {readonly Pid<AcrGrpc__GsWatchMsg>[]} ws @caps !actors @returns {boolean} */
function acr_grpc__gsStopIdle(ws) {
  if ((ws === null)) {
    return true;
  } else {
    send(head(ws), AcrGrpc__GsWatchCancel(0n));
    return acr_grpc__gsStopIdle(tail(ws));
  }
}

/**
 * Connection error: queue GOAWAY with code and detail, write it (1 s budget: the peer may be the
 * reason the connection is going away), and tear down (always nil).
 */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} code @param {string} detail @caps (!io !actors !try !e) @returns {(AcrGrpc__GsConn | null)} */
function acr_grpc__gsFatal(st, code, detail) {
  const st1 = acr_grpc__gsPush(st, h2.acrH2FrameGoaway(acr_grpc__gsconnLastSid(st), code, detail));
  acr_grpc__gsWriteOutMs(st1, 1000n);
  acr_grpc__gsShutdown(st1);
  return null;
}

/** Idle budget of a connection in nanoseconds. */
// local
/** @param {AcrGrpc__GsConn} st @caps !e @returns {bigint} */
function acr_grpc__gsIdleNs(st) {
  return al_wrap((acr_grpc__grpcserveroptsIdleMs(acr_grpc__gsconnOpts(st)) * 1000000n));
}

/** True for a stream still waiting for its request (no END_STREAM yet, so no handler). */
// local
/** @param {AcrGrpc__GsStream} s @returns {boolean} */
function acr_grpc__gsAwaitingP(s) {
  return (
    al_bool((!al_truthy(acr_grpc__gsstreamRemoteClosed(s)))) &&
    al_bool((acr_grpc__gsstreamWatcher(s) === null))
  );
}

/** True for an incomplete request that received no bytes for the idle budget. */
// local
/** @param {AcrGrpc__GsStream} s @param {bigint} now @param {bigint} idleNs @returns {boolean} */
function acr_grpc__gsStalledP(s, now, idleNs) {
  return (
    al_truthy(acr_grpc__gsAwaitingP(s))
      ? al_bool((al_wrap((acr_grpc__gsstreamRxAt(s) + idleNs)) <= now))
      : null
  );
}

/** Expire all due RPCs and cancel stalled requests before processing another frame or handler output. */
// local
/** @param {AcrGrpc__GsConn} st @param {readonly bigint[]} keys @param {bigint} now @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsExpireDue(st, keys, now) {
  if ((keys === null)) {
    return st;
  } else {
    const sid = head(keys);
    const s = (acr_grpc__gsconnStreams(st).get(sid) ?? null);
    return acr_grpc__gsExpireDue((al_truthy(acr_grpc__gsExpiredP(s, now)) ? acr_grpc__gsExpire(st, sid, s) : (al_truthy(acr_grpc__gsStalledP(s, now, acr_grpc__gsIdleNs(st))) ? (
      al_truthy(acr_grpc__gsstreamRespStarted(s))
        ? acr_grpc__gsReset(st, sid, 8n)
        : acr_grpc__gsReject(st, sid, null, 1n, "request idle timeout")
    ) : st)), tail(keys), now);
  }
}

/** Recheck expiry after a blocking receive, before accepting new work for any stream. */
// local
/** @param {AcrGrpc__GsConn} st @caps (!io !actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsCheckDeadlines(st) {
  return acr_grpc__gsExpireDue(st, mapKeys(acr_grpc__gsconnStreams(st)), net.acrMonotonicNs());
}

/** Bound the next blocking operation by the earliest RPC deadline or stalled-request cutoff. */
// local
/** @param {ReadonlyMap<bigint, AcrGrpc__GsStream>} streams @param {readonly bigint[]} keys @param {bigint} until @param {bigint} idleNs @returns {bigint} */
function acr_grpc__gsNextDeadline(streams, keys, until, idleNs) {
  if ((keys === null)) {
    return until;
  } else {
    const s = (streams.get(head(keys)) ?? null);
    const d = acr_grpc__gsstreamDeadline(s);
    const u1 = ((d > 0n) ? gc.imin(until, d) : until);
    const u2 = (
      al_truthy(acr_grpc__gsAwaitingP(s))
        ? gc.imin(u1, al_wrap((acr_grpc__gsstreamRxAt(s) + idleNs)))
        : u1
    );
    return acr_grpc__gsNextDeadline(streams, tail(keys), u2, idleNs);
  }
}

/** True when some stream's handler is still running: the connection then never counts as idle. */
// local
/** @param {ReadonlyMap<bigint, AcrGrpc__GsStream>} streams @param {readonly bigint[]} keys @returns {boolean} */
function acr_grpc__gsBusyP(streams, keys) {
  if ((keys === null)) {
    return null;
  } else if (al_truthy((() => {
    const s = (streams.get(head(keys)) ?? null);
    return (
      al_bool((!(acr_grpc__gsstreamWatcher(s) === null))) &&
      al_bool((!al_truthy(acr_grpc__gsstreamFinished(s))))
    );
  })())) {
    return true;
  } else {
    return acr_grpc__gsBusyP(streams, tail(keys));
  }
}

/** Retract a timed-out emit, leaving a later emit's waiter untouched. */
// local
/** @param {AcrGrpc__GsConn} st @param {bigint} sid @param {bigint} token @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsCancelEmit(st, sid, token) {
  const s = al_map_get_or(acr_grpc__gsconnStreams(st), sid, null);
  if ((s === null)) {
    return st;
  } else {
    const w = acr_grpc__gsstreamWaiter(s);
    if (((!(w === null)) && (tail(w) === token))) {
      return acr_grpc__gsReset(st, sid, 8n);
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
/** @param {AcrGrpc__GsConn} st @param {Pid<AcrGrpc__GsWatchMsg>} w @caps (!actors !e) @returns {AcrGrpc__GsConn} */
function acr_grpc__gsWatcherDown(st, w) {
  if ((!acr_grpc__gsconnWatchers(st).has(w))) {
    return st;
  } else {
    const sid = (acr_grpc__gsconnWatchers(st).get(w) ?? null);
    const st1 = acr_grpc__gsconnWithIdle(
      acr_grpc__gsconnWithWatchers(st, mapDel(acr_grpc__gsconnWatchers(st), w)),
      acr_grpc__gsWithout(acr_grpc__gsconnIdle(st), w, null)
    );
    const s = al_map_get_or(acr_grpc__gsconnStreams(st1), sid, null);
    if (((s === null) || (!(al_equal(acr_grpc__gsstreamWatcher(s), w))))) {
      return st1;
    } else {
      return acr_grpc__gsOnFinish(acr_grpc__gsDetach(st1, sid, w), sid, 2n, "handler crashed", "", null, new Map());
    }
  }
}

/** ws without w. */
// local
/** @param {readonly Pid<AcrGrpc__GsWatchMsg>[]} ws @param {Pid<AcrGrpc__GsWatchMsg>} w @param {readonly Pid<AcrGrpc__GsWatchMsg>[]} acc @returns {readonly Pid<AcrGrpc__GsWatchMsg>[]} */
function acr_grpc__gsWithout(ws, w, acc) {
  if ((ws === null)) {
    return reverse(acc);
  } else if (al_equal(head(ws), w)) {
    return acr_grpc__gsWithout(tail(ws), w, acc);
  } else {
    return acr_grpc__gsWithout(tail(ws), w, cons(head(ws), acc));
  }
}

/**
 * Coalesce small writes across ready events in FIFO order, without waiting for more work. The
 * turn and byte caps bound control-frame delay; a full TLS plaintext record flushes immediately.
 */
// local
/** @param {AcrGrpc__GsConn} st @param {Pid<AcrGrpc__GsReadAck>} reader @param {bigint} seen @param {bigint} turn @caps (!io !actors !e !try) @returns {string} */
function acr_grpc__gsLoop(st, reader, seen, turn) {
  const now = net.acrMonotonicNs();
  const init = al_bool((!al_truthy(acr_grpc__gsconnGotSettings(st))));
  const inCont = al_bool((!(acr_grpc__gsconnContSid(st) === 0n)));
  const contUntil = (al_truthy(inCont) ? al_wrap((acr_grpc__gsconnContAt(st) + 2000000000n)) : 0n);
  const s0 = acr_grpc__gsExpireDue(st, mapKeys(acr_grpc__gsconnStreams(st)), now);
  const sendable = acr_grpc__gsSendableP(s0, mapKeys(acr_grpc__gsconnStreams(s0)));
  const s1 = (al_truthy(sendable) ? acr_grpc__gsDrain(s0) : s0);
  const ss = acr_grpc__gsconnStreams(s1);
  const keys = mapKeys(ss);
  const busy = acr_grpc__gsBusyP(ss, keys);
  const s = (
    (al_truthy(busy) || (!(acr_grpc__gsconnActivity(s1) === seen)))
      ? acr_grpc__gsconnWithProgressAt(s1, now)
      : s1
  );
  const idleNs = acr_grpc__gsIdleNs(s);
  const idleAt = al_wrap((acr_grpc__gsconnProgressAt(s) + idleNs));
  const baseUntil = (al_truthy(init) ? acr_grpc__gsconnPrefaceUntil(s) : idleAt);
  const batch = (
    al_bool((turn > 0n)) &&
    (al_bool((acr_grpc__gsconnWbytes(s) > 0n)) && al_bool((acr_grpc__gsconnWbytes(s) < 16384n)))
  );
  const until = (
    (al_truthy(batch) || (al_truthy(sendable) && al_truthy(acr_grpc__gsSendableP(s, keys))))
      ? now
      : acr_grpc__gsNextDeadline(ss, keys, (al_truthy(inCont) ? gc.imin(baseUntil, contUntil) : baseUntil), idleNs)
  );
  if ((al_truthy(init) && (now >= acr_grpc__gsconnPrefaceUntil(s)))) {
    acr_grpc__gsShutdown(s);
    return sym("preface-timeout");
  } else if ((al_truthy(inCont) && (now >= contUntil))) {
    acr_grpc__gsFatal(s, 1n, "header block timeout");
    return sym("header-timeout");
  } else if (((!al_truthy(init)) && (!al_truthy(busy)) && (now >= idleAt))) {
    acr_grpc__gsFatal(s, 0n, "idle timeout");
    return sym("idle-timeout");
  } else if (((!al_truthy(batch)) && (!al_truthy(acr_grpc__gsWriteOut(s))))) {
    acr_grpc__gsShutdown(s);
    return sym("write-failed");
  } else {
    const s2 = (al_truthy(batch) ? s : acr_grpc__gsClearOut(s));
    const r = (() => {
      const __xar_msg = recvTimeout(gc.msUntil(until, net.acrMonotonicNs())); // recv-match
      if (__xar_msg === null) {
        if ((!al_truthy(batch))) {
          return s2;
        } else if (al_truthy(acr_grpc__gsWriteOut(s2))) {
          return acr_grpc__gsClearOut(s2);
        } else {
          acr_grpc__gsShutdown(s2);
          return null;
        }
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsInFrame")) {
          const frame = __xar_m.frame;
          const atNs = __xar_m.atNs;
          if (al_truthy(gt.grpcSend(reader, AcrGrpc__GsReadNext()))) {
            return acr_grpc__gsOnFrame(acr_grpc__gsCheckDeadlines(s2), frame, atNs);
          } else {
            return acr_grpc__gsInputClosed(s2);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsInEnd")) {
          const code = __xar_m.code;
          const detail = __xar_m.detail;
          if ((code === 0n)) {
            return acr_grpc__gsInputClosed(s2);
          } else {
            return acr_grpc__gsFatal(s2, code, detail);
          }
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, reader)) {
            return acr_grpc__gsInputClosed(s2);
          }
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          return acr_grpc__gsWatcherDown(s2, p);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsEmit")) {
          const sid = __xar_m.sid;
          const data = __xar_m.data;
          const replyTo = __xar_m.replyTo;
          const token = __xar_m.token;
          return acr_grpc__gsOnEmit(acr_grpc__gsCheckDeadlines(s2), sid, data, replyTo, token);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsEmitCancel")) {
          const sid = __xar_m.sid;
          const token = __xar_m.token;
          return acr_grpc__gsCancelEmit(s2, sid, token);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsPull")) {
          const sid = __xar_m.sid;
          const replyTo = __xar_m.replyTo;
          const token = __xar_m.token;
          return acr_grpc__gsOnPull(acr_grpc__gsCheckDeadlines(s2), sid, replyTo, token);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsPullCancel")) {
          const sid = __xar_m.sid;
          const token = __xar_m.token;
          return acr_grpc__gsCancelPull(s2, sid, token);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsFinish")) {
          const sid = __xar_m.sid;
          const status = __xar_m.status;
          const message = __xar_m.message;
          const payload = __xar_m.payload;
          const unary = __xar_m.unary;
          const md = __xar_m.trailers;
          return acr_grpc__gsOnFinish(acr_grpc__gsFinishedBy(acr_grpc__gsCheckDeadlines(s2), sid), sid, status, message, payload, unary, md);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsWatchIdle")) {
          const w = __xar_m.w;
          return acr_grpc__gsWatcherIdle(s2, w);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpc__GsStop")) {
          return acr_grpc__gsFatal(s2, 0n, "server shutdown");
        }
        return null;
      }
    })();
    if ((r === null)) {
      return sym("closed");
    } else if ((al_truthy(acr_grpc__gsconnGoawayIn(r)) && (al_len(acr_grpc__gsconnStreams(r)) === 0n))) {
      acr_grpc__gsWriteOutMs(r, 1000n);
      acr_grpc__gsShutdown(r);
      return sym("goaway");
    } else {
      return acr_grpc__gsLoop(r, reader, acr_grpc__gsconnActivity(s), (al_truthy(batch) ? al_wrap((turn - 1n)) : 8n));
    }
  }
}

/**
 * Run one server connection: spawn its frame reader, send SETTINGS and the connection window
 * increment, then enter the coordinator loop.
 */
// local
/** @param {h2.H2transport} tr @param {AcrGrpc__GsDisp} dispatch @param {ReadonlyMap<string, bigint>} paths @param {AcrGrpc__GrpcServerOpts} opts @param {string} peerCert @caps (!io !actors !e !try) @returns {string} */
function acr_grpc__gsConnRun(tr, dispatch, paths, opts, peerCert) {
  const me = self();
  const now = net.acrMonotonicNs();
  const until = al_wrap((now + 2000000000n));
  const reader = spawn(
    (() => {
      monitor(me);
      gt.trWatch(tr);
      return acr_grpc__gsReaderPreface(tr, "", me);
    }),
    null
  );
  const init = (h2.acrH2FrameSettings(
    [
      cons(3n, acr_grpc__grpcserveroptsMaxStreams(opts)),
      cons(4n, acr_grpc__gsStreamWindow()),
      cons(6n, 65536n)
    ]
  ) + h2.acrH2FrameWindowUpdate(0n, al_wrap((acr_grpc__gsConnWindow() - 65535n))));
  const st = acr_grpc__makeGsconn(
    tr,
    h2.acrH2HpackNew(4096n),
    h2.acrH2HpackNew(4096n),
    new Map(),
    0n,
    0n,
    null,
    null,
    acr_grpc__gsConnWindow(),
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
  return acr_grpc__gsLoop(st, reader, 0n, 0n);
}

/** Live connections: coordinator pid to its transport (closed by the manager if the coordinator crashes). */
/** @typedef {ReadonlyMap<Pid<AcrGrpc__GsMsg>, h2.H2transport>} AcrGrpc__GsConns */

/**
 * Server manager state: routes, bounds, live connections, and the count of acceptor loops (the h2c
 * accept loop or the TLS handshake pool) that have not reported done.
 */
class AcrGrpc__GsMgr {
  constructor(routesDispatch, routesPaths, opts, conns, loops) {
    this.routesDispatch = routesDispatch;
    this.routesPaths = routesPaths;
    this.opts = opts;
    this.conns = conns;
    this.loops = loops;
    Object.freeze(this);
  }
}

/** Live connections per server. */
// local
/** @returns {bigint} */
function acr_grpc__gsConnCap() {
  return 256n;
}

/** Ask every connection coordinator to stop. */
// local
/** @param {readonly Pid<AcrGrpc__GsMsg>[]} ks @caps (!actors !try) @returns {boolean} */
function acr_grpc__gsStopConns(ks) {
  if ((ks === null)) {
    return true;
  } else {
    if (al_truthy(gt.grpcSend(head(ks), AcrGrpc__GsStop()))) {
      null;
    } else {
      sup.exitActor(head(ks), sym("kill"));
    }
    return acr_grpc__gsStopConns(tail(ks));
  }
}

/**
 * Forget a coordinator that went down; one that did not exit normally may not have closed its
 * transport, so a helper actor closes it (without blocking the manager on an unresponsive transport).
 */
// local
/** @param {AcrGrpc__GsConns} conns @param {Pid<AcrGrpc__GsMsg>} p @param {string} reason @caps (!io !actors !try) @returns {AcrGrpc__GsConns} */
function acr_grpc__gsConnDown(conns, p, reason) {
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
/** @param {AcrGrpc__GsMgr} m @param {bigint} deadlineNs @caps (!io !actors !try !e) @returns {boolean} */
function acr_grpc__gsMgrDrain(m, deadlineNs) {
  const left = al_wrap(al_div(al_wrap((deadlineNs - net.acrMonotonicNs())), 1000000n));
  const done = (al_bool((al_len(acr_grpc__gsmgrConns(m)) === 0n)) && al_bool((acr_grpc__gsmgrLoops(m) <= 0n)));
  if ((al_truthy(done) || (left <= 0n))) {
    return done;
  } else {
    const __xar_msg = recvTimeout(left); // recv-match
    if (__xar_msg === null) {
      return acr_grpc__gsMgrDrain(m, deadlineNs);
    } else {
      const __xar_m = __xar_msg[1];
      if (false) {
        gt.grpcSend(acceptor, gs.gsacceptacked(deadline, null));
        return acr_grpc__gsMgrDrain(m, deadlineNs);
      }
      if (false) {
        return acr_grpc__gsMgrDrain(acr_grpc__gsmgrWithLoops(m, al_wrap((acr_grpc__gsmgrLoops(m) - 1n))), deadlineNs);
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        const reason = head(tail(tail(__xar_m)));
        return acr_grpc__gsMgrDrain(acr_grpc__gsmgrWithConns(m, acr_grpc__gsConnDown(acr_grpc__gsmgrConns(m), p, reason)), deadlineNs);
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
/** @param {AcrGrpc__GsMgr} m @param {h2.H2transport} tr @param {string} pc @param {Pid<gs.Gsacceptack>} acceptor @param {bigint} deadline @caps (!io !actors !e !try) @returns {AcrGrpc__GsMgr} */
function acr_grpc__gsMgrAdmit(m, tr, pc, acceptor, deadline) {
  if (((!(net.acrMonotonicNs() < deadline)) ||
    (al_len(acr_grpc__gsmgrConns(m)) >= acr_grpc__gsConnCap()))) {
    gt.grpcSend(acceptor, gs.gsacceptacked(deadline, null));
    return m;
  } else {
    const dispatch = acr_grpc__gsmgrRoutesDispatch(m);
    const paths = acr_grpc__gsmgrRoutesPaths(m);
    const opts = acr_grpc__gsmgrOpts(m);
    const c = spawn(
      (() => {
        return acr_grpc__gsConnRun(tr, dispatch, paths, opts, pc);
      }),
      null
    );
    monitor(c);
    if (al_truthy(gt.grpcSend(acceptor, gs.gsacceptacked(deadline, true)))) {
      null;
    } else if (al_truthy(gt.grpcSend(c, AcrGrpc__GsStop()))) {
      null;
    } else {
      sup.exitActor(c, sym("kill"));
    }
    return acr_grpc__gsmgrWithConns(m, mapPut(acr_grpc__gsmgrConns(m), c, tr));
  }
}

/**
 * Manager loop: spawns and monitors one coordinator per accepted transport and stops them all on
 * GsMgrStop, replying once draining completes.
 */
// local
/** @param {AcrGrpc__GsMgr} m @caps (!io !actors !e !try) @returns {string} */
function acr_grpc__gsMgrLoop(m) {
  const __xar_msg = recv(); // recv-match
  if (false) {
    return acr_grpc__gsMgrLoop(acr_grpc__gsMgrAdmit(m, tr, pc, acceptor, deadline));
  }
  if (false) {
    return acr_grpc__gsMgrLoop(acr_grpc__gsmgrWithLoops(m, al_wrap((acr_grpc__gsmgrLoops(m) - 1n))));
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    return acr_grpc__gsMgrLoop(acr_grpc__gsmgrWithConns(m, acr_grpc__gsConnDown(acr_grpc__gsmgrConns(m), p, reason)));
  }
  if (false) {
    acr_grpc__gsStopConns(mapKeys(acr_grpc__gsmgrConns(m)));
    const ok = acr_grpc__gsMgrDrain(m, al_wrap((net.acrMonotonicNs() + al_wrap((al_wrap((acr_grpc__grpcserveroptsHandshakeMs(acr_grpc__gsmgrOpts(m)) + 3000n)) * 1000000n)))));
    gt.grpcSend(replyTo, gs.gsmgrstopped(ok));
    return sym("stopped");
  }
  return null;
}

/** Spawn the server manager actor expecting loops acceptor-loop done reports. */
// local
/** @param {AcrGrpc__GsDisp} dispatch @param {ReadonlyMap<string, bigint>} paths @param {AcrGrpc__GrpcServerOpts} opts @param {bigint} loops @caps (!io !actors !e !try) @returns {Pid<gs.Gsmgrmsg>} */
function acr_grpc__gsSpawnMgr(dispatch, paths, opts, loops) {
  return spawn(
    (() => {
      return acr_grpc__gsMgrLoop(acr_grpc__makeGsmgr(dispatch, paths, opts, new Map(), loops));
    }),
    null
  );
}

/**
 * Bind port (0 picks an ephemeral one) and run an h2c server over a dispatch source; nil when the
 * port cannot be bound.
 */
// local
/** @param {bigint} port @param {AcrGrpc__GsDisp} disp @param {ReadonlyMap<string, bigint>} paths @param {AcrGrpc__GrpcServerOpts} opts @caps (!io !actors !e !try) @returns {(AcrGrpc__GrpcServer | null)} */
function acr_grpc__gsStartH2c(port, disp, paths, opts) {
  const lr = net.acrTcpListenOpt(port);
  if ((lr === null)) {
    return null;
  } else {
    const lfd = head(lr);
    const mgr = acr_grpc__gsSpawnMgr(disp, paths, acr_grpc__gsNormOpts(opts), 1n);
    spawn(
      (() => {
        monitor(mgr);
        return gs.gsTcpAcceptLoop(lfd, mgr);
      }),
      null
    );
    return acr_grpc__makeGrpcserver(lfd, tail(lr), mgr);
  }
}

/**
 * Start a cleartext h2c gRPC server dispatching through a statically effect-checked thunk: paths
 * names every method the server answers (anything else is UNIMPLEMENTED) and dispatch starts the
 * method at path in its handler actor. No dynamic dispatch, whatever capabilities the handlers use.
 */
/** @param {bigint} port @param {AcrGrpc__GsDispatchOf} dispatch @param {ReadonlyMap<string, boolean>} paths @param {AcrGrpc__GrpcServerOpts} opts @caps (!io !actors !e !try) @returns {(AcrGrpc__GrpcServer | null)} */
function acr_grpc__grpcServerStartDispatchOpts(port, dispatch, paths, opts) {
  return acr_grpc__gsStartH2c(port, acr_grpc__makeGsdisp(dispatch, acr_grpc__grpcNewRoutes(), null), acr_grpc__boolPathsToModes(paths), opts);
}

/** Start a cleartext h2c gRPC server on port (0 picks an ephemeral port) with explicit bounds. */
/** @param {bigint} port @param {AcrGrpc__GrpcRoutesOf} routes @param {AcrGrpc__GrpcServerOpts} opts @caps (!io !actors !e !try) @returns {(AcrGrpc__GrpcServer | null)} */
function acr_grpc__grpcServerStartOpts(port, routes, opts) {
  return acr_grpc__gsStartH2c(port, acr_grpc__makeGsdisp(acr_grpc__gsNoDispatch, routes, true), acr_grpc__routePaths(routes), opts);
}

/** Start a cleartext h2c gRPC server with default bounds. */
/** @param {bigint} port @param {AcrGrpc__GrpcRoutesOf} routes @caps (!io !actors !e !try) @returns {(AcrGrpc__GrpcServer | null)} */
function acr_grpc__grpcServerStart(port, routes) {
  return acr_grpc__grpcServerStartOpts(port, routes, acr_grpc__grpcDefaultServerOpts());
}

/**
 * Bind port and run a TLS 1.3 ALPN h2 server over a dispatch source: the options are parsed once and
 * one accept loop hands every socket to its own handshake actor. nil on invalid options or bind failure.
 */
// local
/** @param {bigint} port @param {AcrGrpc__GsDisp} disp @param {ReadonlyMap<string, bigint>} paths @param {string} certDer @param {string} key @param {ReadonlyMap<string, string>} topts @param {AcrGrpc__GrpcServerOpts} opts @caps (!io !fs-ro !actors !e !try) @returns {(AcrGrpc__GrpcServer | null)} */
function acr_grpc__gsStartTls(port, disp, paths, certDer, key, topts, opts) {
  const o = acr_grpc__gsNormOpts(opts);
  const tmo = gs.gsHsMsImpl(topts, acr_grpc__grpcserveroptsHandshakeMs(o));
  const cfg = (
    (al_truthy(gs.tlsOptsOkImpl(key, certDer, topts)) && (tmo > 0n))
      ? (() => {
        const r = xaTry(
          (() => {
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
      const mgr = acr_grpc__gsSpawnMgr(disp, paths, o, 1n);
      spawn(
        (() => {
          monitor(mgr);
          return gs.gsTlsAcceptLoop(lfd, cfg, tmo, mgr, new Map());
        }),
        null
      );
      return acr_grpc__makeGrpcserver(lfd, tail(lr), mgr);
    }
  }
}

/**
 * Start a TLS 1.3 ALPN h2 gRPC server dispatching through a statically effect-checked thunk: cert-der
 * and key (32-byte Ed25519 seed or P-256 scalar per 'key-kind) plus acr-tls-accept-opts options
 * ('cipher-pref, 'client-ca-pem, 'require-client-cert for mTLS, 'timeout-ms); ALPN is always "h2".
 */
/** @param {bigint} port @param {AcrGrpc__GsDispatchOf} dispatch @param {ReadonlyMap<string, boolean>} paths @param {string} certDer @param {string} key @param {ReadonlyMap<string, string>} topts @param {AcrGrpc__GrpcServerOpts} opts @caps (!io !fs-ro !actors !e !try) @returns {(AcrGrpc__GrpcServer | null)} */
function acr_grpc__grpcServerStartDispatchTlsOpts(port, dispatch, paths, certDer, key, topts, opts) {
  return acr_grpc__gsStartTls(port, acr_grpc__makeGsdisp(dispatch, acr_grpc__grpcNewRoutes(), null), acr_grpc__boolPathsToModes(paths), certDer, key, topts, opts);
}

/** Start a TLS 1.3 ALPN h2 gRPC server from a route table, with explicit bounds. */
/** @param {bigint} port @param {AcrGrpc__GrpcRoutesOf} routes @param {string} certDer @param {string} key @param {ReadonlyMap<string, string>} topts @param {AcrGrpc__GrpcServerOpts} opts @caps (!io !fs-ro !actors !e !try) @returns {(AcrGrpc__GrpcServer | null)} */
function acr_grpc__grpcServerStartTlsOpts(port, routes, certDer, key, topts, opts) {
  return acr_grpc__gsStartTls(port, acr_grpc__makeGsdisp(acr_grpc__gsNoDispatch, routes, true), acr_grpc__routePaths(routes), certDer, key, topts, opts);
}

/** Start a TLS 1.3 ALPN h2 gRPC server with default bounds. */
/** @param {bigint} port @param {AcrGrpc__GrpcRoutesOf} routes @param {string} certDer @param {string} key @param {ReadonlyMap<string, string>} topts @caps (!io !fs-ro !actors !e !try) @returns {(AcrGrpc__GrpcServer | null)} */
function acr_grpc__grpcServerStartTls(port, routes, certDer, key, topts) {
  return acr_grpc__grpcServerStartTlsOpts(port, routes, certDer, key, topts, acr_grpc__grpcDefaultServerOpts());
}

/** Bound port of a running server. */
/** @param {AcrGrpc__GrpcServer} srv @returns {bigint} */
function acr_grpc__grpcServerPort(srv) {
  return acr_grpc__grpcserverPort(srv);
}

/**
 * Stop a server: close the listener, GOAWAY and close every connection, and wait until acceptors and
 * connections are gone; t on a timely shutdown. The caller's mailbox is left exactly as it was.
 */
/** @param {AcrGrpc__GrpcServer} srv @caps (!io !actors) @returns {boolean} */
function acr_grpc__grpcServerStop(srv) {
  const me = self();
  const mgr = acr_grpc__grpcserverMgr(srv);
  net.acrTcpClose(acr_grpc__grpcserverLfd(srv));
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
/** @param {string} host @param {bigint} port @caps (!io !actors) @returns {(AcrGrpc__GrpcClient | null)} */
function acr_grpc__grpcConnect(host, port) {
  return gs.grpcConnectImpl(host, port);
}

/** Connect a gRPC client over TLS 1.3 offering only ALPN "h2". */
/** @param {string} host @param {bigint} port @param {string} sni @param {ReadonlyMap<string, string>} opts @caps (!io !fs-ro !actors !try) @returns {(AcrGrpc__GrpcClient | null)} */
function acr_grpc__grpcConnectTls(host, port, sni, opts) {
  return gs.grpcConnectTlsImpl(host, port, sni, opts);
}

/** Execute a raw gRPC call under one deadline. */
/** @param {AcrGrpc__GrpcClient} c @param {string} path @param {string} body @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @caps (!io !actors) @returns {AcrGrpc__GrpcStreamResponse} */
function acr_grpc__grpcCallRaw(c, path, body, md, timeoutMs) {
  return gs.grpcCallRawImpl(acr_grpc__grpcclientH2(c), path, body, md, timeoutMs);
}

/** Perform a server-streaming call returning every response message. */
/** @param {AcrGrpc__GrpcClient} c @param {string} service @param {string} method @param {string} req @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @caps (!io !actors) @returns {AcrGrpc__GrpcStreamResponse} */
function acr_grpc__grpcCallStream(c, service, method, req, md, timeoutMs) {
  return gs.grpcCallStreamImpl(c, service, method, req, md, timeoutMs);
}

/** Perform a unary call: a successful response must carry exactly one message. */
/** @param {AcrGrpc__GrpcClient} c @param {string} service @param {string} method @param {string} req @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @caps (!io !actors) @returns {AcrGrpc__GrpcResponse} */
function acr_grpc__grpcCall(c, service, method, req, md, timeoutMs) {
  return gs.grpcCallImpl(c, service, method, req, md, timeoutMs);
}

/** Rotate the client's TLS sending keys; nil on h2c. */
/** @param {AcrGrpc__GrpcClient} c @param {boolean} requestPeer @caps !actors @returns {boolean} */
function acr_grpc__grpcRekey(c, requestPeer) {
  return gs.grpcRekeyImpl(c, requestPeer);
}

/** Close a client and confirm transport closure. */
/** @param {AcrGrpc__GrpcClient} c @caps (!io !actors) @returns {boolean} */
function acr_grpc__grpcClose(c) {
  return gs.grpcCloseImpl(c);
}

/** Connect a cleartext h2c multiplexed streaming gRPC client. */
/** @param {string} host @param {bigint} port @caps (!io !actors !try) @returns {(AcrGrpc__GrpcStreamConn | null)} */
function acr_grpc__grpcStreamConnect(host, port) {
  return gs.grpcStreamConnect(host, port);
}

/** Connect a cleartext h2c multiplexed streaming gRPC client with explicit message size bounds. */
/** @param {string} host @param {bigint} port @param {bigint} maxRecv @param {bigint} maxSend @caps (!io !actors !try) @returns {(AcrGrpc__GrpcStreamConn | null)} */
function acr_grpc__grpcStreamConnectOpts(host, port, maxRecv, maxSend) {
  return gs.grpcStreamConnectOpts(host, port, maxRecv, maxSend);
}

/** Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client. */
/** @param {string} host @param {bigint} port @param {string} sni @param {ReadonlyMap<string, string>} opts @caps (!io !fs-ro !actors !try) @returns {(AcrGrpc__GrpcStreamConn | null)} */
function acr_grpc__grpcStreamConnectTls(host, port, sni, opts) {
  return gs.grpcStreamConnectTls(host, port, sni, opts);
}

/** Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client with explicit message size bounds. */
/** @param {string} host @param {bigint} port @param {string} sni @param {ReadonlyMap<string, string>} opts @param {bigint} maxRecv @param {bigint} maxSend @caps (!io !fs-ro !actors !try) @returns {(AcrGrpc__GrpcStreamConn | null)} */
function acr_grpc__grpcStreamConnectTlsOpts(host, port, sni, opts, maxRecv, maxSend) {
  return gs.grpcStreamConnectTlsOpts(host, port, sni, opts, maxRecv, maxSend);
}

/** Open a bidirectional streaming RPC on conn. */
/** @param {AcrGrpc__GrpcStreamConn} conn @param {string} service @param {string} method @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @caps (!io !actors) @returns {(AcrGrpc__GrpcClientStream | null)} */
function acr_grpc__grpcOpenBidi(conn, service, method, md, timeoutMs) {
  return gs.grpcOpenBidi(conn, service, method, md, timeoutMs);
}

/** Open a client-streaming RPC on conn. */
/** @param {AcrGrpc__GrpcStreamConn} conn @param {string} service @param {string} method @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @caps (!io !actors) @returns {(AcrGrpc__GrpcClientStream | null)} */
function acr_grpc__grpcOpenClientStream(conn, service, method, md, timeoutMs) {
  return gs.grpcOpenClientStream(conn, service, method, md, timeoutMs);
}

/** Send one framed payload message on an open client/bidi stream. */
/** @param {AcrGrpc__GrpcClientStream} cs @param {string} payload @caps (!io !actors) @returns {boolean} */
function acr_grpc__grpcClientSend(cs, payload) {
  return gs.grpcClientSend(cs, payload);
}

/** Half-close the client send side (END_STREAM) on an open client/bidi stream. */
/** @param {AcrGrpc__GrpcClientStream} cs @caps (!io !actors) @returns {boolean} */
function acr_grpc__grpcClientCloseSend(cs) {
  return gs.grpcClientCloseSend(cs);
}

/** Receive the next framed server message (or EOF/error) on an open client/bidi stream. */
/** @param {AcrGrpc__GrpcClientStream} cs @caps (!io !actors) @returns {AcrGrpc__GrpcRecvItem} */
function acr_grpc__grpcClientRecv(cs) {
  return gs.grpcClientRecv(cs);
}

/** Receive the next framed server message (or EOF/error) within timeout-ms. */
/** @param {AcrGrpc__GrpcClientStream} cs @param {bigint} timeoutMs @caps (!io !actors) @returns {AcrGrpc__GrpcRecvItem} */
function acr_grpc__grpcClientRecvTimeout(cs, timeoutMs) {
  return gs.grpcClientRecvTimeout(cs, timeoutMs);
}

/** Cancel an active client/bidi stream with HTTP/2 RST_STREAM(CANCEL). */
/** @param {AcrGrpc__GrpcClientStream} cs @caps !actors @returns {boolean} */
function acr_grpc__grpcClientCancel(cs) {
  return gs.grpcClientCancel(cs);
}

/** Await stream completion and return final gRPC status, message, trailers, and any unread messages. */
/** @param {AcrGrpc__GrpcClientStream} cs @caps (!io !actors) @returns {AcrGrpc__GrpcStreamResponse} */
function acr_grpc__grpcClientFinish(cs) {
  return gs.grpcClientFinish(cs);
}

/** Rotate TLS sending keys on a streaming client connection. */
/** @param {AcrGrpc__GrpcStreamConn} conn @param {boolean} requestPeer @caps !actors @returns {boolean} */
function acr_grpc__grpcStreamRekey(conn, requestPeer) {
  return gs.grpcStreamRekey(conn, requestPeer);
}

/** Gracefully close a streaming client connection. */
/** @param {AcrGrpc__GrpcStreamConn} conn @caps (!io !actors !try) @returns {boolean} */
function acr_grpc__grpcStreamClose(conn) {
  return gs.grpcStreamClose(conn);
}

