# [Alien pure view (python) | 232 fns, 26 structs | 134 effectful]
# effects: spawn=9
from __future__ import annotations
from dataclasses import dataclass
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_grpc

# export: grpc-ok, grpc-cancelled, grpc-unknown, grpc-invalid-argument, grpc-deadline-exceeded, grpc-not-found, grpc-already-exists, grpc-permission-denied, grpc-resource-exhausted, grpc-failed-precondition, grpc-aborted, grpc-out-of-range, grpc-unimplemented, grpc-internal, grpc-unavailable, grpc-data-loss, grpc-unauthenticated, grpc-status-name, grpc-code, grpctlsctl, grpctlskeyupdate, grpctlslink, make-grpctlslink, grpctlslink-transport, grpctlslink-ctl, grpctlslink-cipher, grpctlslink-alpn, grpctlslink-peer-cert, grpcreply, make-grpcreply, grpcreply-payload, grpcreply-status, grpcreply-message, grpcreply-trailers, grpcstatus, make-grpcstatus, grpcstatus-status, grpcstatus-message, grpcstatus-trailers, grpcunaryfn, grpcstreamfn, grpcemitter, grpc-emit, grpcroutes, make-grpcroutes, grpcroutes-unary, grpcroutes-stream, grpcunaryfnof, grpcstreamfnof, grpcroutesof, make-grpcroutesof, grpcroutesof-unary, grpcroutesof-stream, grpcroutesof-client-stream, grpcroutesof-bidi, grpcunarym, make-grpcunarym, grpcunarym-f, grpcstreamm, make-grpcstreamm, grpcstreamm-f, grpcstream, grpcstream-sid, grpc-stream-recv, grpc-stream-recv-timeout, grpc-stream-send, grpcclientstreamfn, grpcclientstreamfnof, grpcclientstreamm, make-grpcclientstreamm, grpcclientstreamm-f, grpcbidifn, grpcbidifnof, grpcbidim, make-grpcbidim, grpcbidim-f, grpccallinfo, make-grpccallinfo, grpccallinfo-path, grpccallinfo-metadata, grpccallinfo-deadline-ns, grpccallinfo-kind, grpcinterceptres, grpcinterceptallow, grpcinterceptdeny, grpcinterceptorof, grpcinterceptorm, make-grpcinterceptorm, grpcinterceptorm-f, grpcpostinterceptorof, grpcpostinterceptorm, make-grpcpostinterceptorm, grpcpostinterceptorm-f, grpc-route-client-stream, grpc-route-bidi, grpc-with-interceptor, grpc-with-post-interceptor, grpcrecvitem, grpcrecvmsg, grpcrecveof, grpcrecverr, grpcstreamconn, grpcstreamconn-transport, grpcstreamconn-ctl, grpcstreamconn-authority, grpcstreamconn-cipher, grpcstreamconn-alpn, grpcstreamconn-peer-cert, grpcclientstream, grpcclientstream-sid, grpc-stream-connect, grpc-stream-connect-opts, grpc-stream-connect-tls, grpc-stream-connect-tls-opts, grpc-open-bidi, grpc-open-client-stream, grpc-client-send, grpc-client-close-send, grpc-client-recv, grpc-client-recv-timeout, grpc-client-cancel, grpc-client-finish, grpc-stream-rekey, grpc-stream-close, grpcresponse, make-grpcresponse, grpcresponse-status, grpcresponse-message, grpcresponse-payload, grpcresponse-headers, grpcresponse-trailers, grpcstreamresponse, make-grpcstreamresponse, grpcstreamresponse-status, grpcstreamresponse-message, grpcstreamresponse-messages, grpcstreamresponse-headers, grpcstreamresponse-trailers, grpcserveropts, make-grpcserveropts, grpcserveropts-max-recv, grpcserveropts-max-send, grpcserveropts-max-streams, grpcserveropts-max-handler-ms, grpcserveropts-acceptors, grpcserveropts-handshake-ms, grpcserveropts-idle-ms, grpc-max-message, grpcclient, grpcclient-h2, grpcclient-transport, grpcclient-ctl, grpcclient-authority, grpcclient-cipher, grpcclient-alpn, grpcclient-peer-cert, grpcserver, grpcserver-port, grpc-reply-full, grpc-ok, grpc-error, grpc-status-ok, grpc-status-error, grpc-new-routes, grpc-route-unary, grpc-route-stream, grpc-default-server-opts, grpc-pct-encode, grpc-pct-decode, grpc-base64-encode, grpc-base64-decode, grpc-binary-metadata-values, grpc-parse-timeout, grpc-format-timeout, grpc-http-status-to-code, grpc-h2-tls-transport, grpc-h2-start-tls, grpc-h2-connect-tls, grpc-h2-tls-rekey, grpc-server-start, grpc-server-start-opts, grpc-server-start-tls, grpc-server-start-tls-opts, gsmsg, gsdispatchof, grpc-dispatch-unary, grpc-dispatch-stream, grpc-server-start-dispatch-opts, grpc-server-start-dispatch-tls-opts, grpc-server-port, grpc-server-stop, grpc-connect, grpc-connect-tls, grpc-call, grpc-call-stream, grpc-call-raw, grpc-rekey, grpc-close

import acr_net as net

import acr_h2 as h2

import acr_tls as tls

import acr_proto as pb

import acr_supervisor as sup

import result

import acr_grpc_codec as gc

import acr_grpc_tls as gt

import acr_grpc_stream as gs

# gRPC status 0: the call completed successfully.
def acr_grpc__grpc_ok() -> int:
    return 0

# gRPC status 1: the call was cancelled (typically by the caller).
def acr_grpc__grpc_cancelled() -> int:
    return 1

# gRPC status 2: unknown error (also used for unmapped HTTP statuses and crashed handlers).
def acr_grpc__grpc_unknown() -> int:
    return 2

# gRPC status 3: the client supplied an invalid argument.
def acr_grpc__grpc_invalid_argument() -> int:
    return 3

# gRPC status 4: the deadline expired before the call completed.
def acr_grpc__grpc_deadline_exceeded() -> int:
    return 4

# gRPC status 5: a requested entity was not found.
def acr_grpc__grpc_not_found() -> int:
    return 5

# gRPC status 6: the entity the client tried to create already exists.
def acr_grpc__grpc_already_exists() -> int:
    return 6

# gRPC status 7: the caller lacks permission for the operation.
def acr_grpc__grpc_permission_denied() -> int:
    return 7

# gRPC status 8: a resource (such as the message size bound) was exhausted.
def acr_grpc__grpc_resource_exhausted() -> int:
    return 8

# gRPC status 9: the system is not in a state required for the operation.
def acr_grpc__grpc_failed_precondition() -> int:
    return 9

# gRPC status 10: the operation was aborted (concurrency conflict).
def acr_grpc__grpc_aborted() -> int:
    return 10

# gRPC status 11: the operation was attempted past the valid range.
def acr_grpc__grpc_out_of_range() -> int:
    return 11

# gRPC status 12: the method is not implemented or not registered.
def acr_grpc__grpc_unimplemented() -> int:
    return 12

# gRPC status 13: an internal invariant (including wire framing) was broken.
def acr_grpc__grpc_internal() -> int:
    return 13

# gRPC status 14: the service is unavailable (transport failure, refused stream, GOAWAY).
def acr_grpc__grpc_unavailable() -> int:
    return 14

# gRPC status 15: unrecoverable data loss or corruption.
def acr_grpc__grpc_data_loss() -> int:
    return 15

# gRPC status 16: the request lacks valid authentication credentials.
def acr_grpc__grpc_unauthenticated() -> int:
    return 16

# Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16.
def acr_grpc__grpc_status_name(code: int) -> str:
    return gs.grpc_status_name_impl(code)

# Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown.
def acr_grpc__grpc_code(name: str) -> int:
    return gs.grpc_code_impl(name)

# Control messages accepted by a TLS transport writer actor (defined in lib/acr_grpc_tls.aln).
type AcrGrpc__GrpcTlsCtl = gt.Grpctlsctl

# Ask a TLS transport writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys).
def acr_grpc__grpctlskeyupdate(request_peer: bool) -> AcrGrpc__GrpcTlsCtl:
    return gt.grpctlskeyupdate(request_peer)

# Established TLS 1.3 ALPN h2 link (defined in lib/acr_grpc_stream.aln).
type AcrGrpc__GrpcTlsLink = gs.Grpctlslink

# Construct a GrpcTlsLink (re-export wrapper).
def acr_grpc__make_grpctlslink(tr: h2.H2transport, ctl: Pid[AcrGrpc__GrpcTlsCtl], cipher: int, alpn: str, pc: str) -> AcrGrpc__GrpcTlsLink:
    return gs.make_grpctlslink(tr, ctl, cipher, alpn, pc)

# Transport of a GrpcTlsLink.
def acr_grpc__grpctlslink_transport(l: AcrGrpc__GrpcTlsLink) -> h2.H2transport:
    return gs.grpctlslink_transport(l)

# Control pid of a GrpcTlsLink.
def acr_grpc__grpctlslink_ctl(l: AcrGrpc__GrpcTlsLink) -> Pid[AcrGrpc__GrpcTlsCtl]:
    return gs.grpctlslink_ctl(l)

# Negotiated TLS cipher suite of a GrpcTlsLink.
def acr_grpc__grpctlslink_cipher(l: AcrGrpc__GrpcTlsLink) -> int:
    return gs.grpctlslink_cipher(l)

# Negotiated ALPN protocol of a GrpcTlsLink.
def acr_grpc__grpctlslink_alpn(l: AcrGrpc__GrpcTlsLink) -> str:
    return gs.grpctlslink_alpn(l)

# Peer DER certificate of a GrpcTlsLink.
def acr_grpc__grpctlslink_peer_cert(l: AcrGrpc__GrpcTlsLink) -> str:
    return gs.grpctlslink_peer_cert(l)

# Incremental receive item for server/client gRPC streams (defined in lib/acr_grpc_stream.aln).
type AcrGrpc__GrpcRecvItem = gs.Grpcrecvitem

# Construct a received message item.
def acr_grpc__grpcrecvmsg(payload: str) -> AcrGrpc__GrpcRecvItem:
    return gs.grpcrecvmsg(payload)

# Construct an end-of-stream item.
def acr_grpc__grpcrecveof() -> AcrGrpc__GrpcRecvItem:
    return gs.grpcrecveof()

# Construct a stream receive error item.
def acr_grpc__grpcrecverr(code: int, detail: str) -> AcrGrpc__GrpcRecvItem:
    return gs.grpcrecverr(code, detail)

# Multiplexed streaming gRPC client connection (defined in lib/acr_grpc_stream.aln).
type AcrGrpc__GrpcStreamConn = gs.Grpcstreamconn

# Open client/bidi stream handle on a GrpcStreamConn.
type AcrGrpc__GrpcClientStream = gs.Grpcclientstream

# Transport of a GrpcStreamConn.
def acr_grpc__grpcstreamconn_transport(c: AcrGrpc__GrpcStreamConn) -> h2.H2transport:
    return gs.grpcstreamconn_transport(c)

# TLS control handle of a GrpcStreamConn.
def acr_grpc__grpcstreamconn_ctl(c: AcrGrpc__GrpcStreamConn) -> Pid[AcrGrpc__GrpcTlsCtl] | None:
    return gs.grpcstreamconn_ctl(c)

# Authority string of a GrpcStreamConn.
def acr_grpc__grpcstreamconn_authority(c: AcrGrpc__GrpcStreamConn) -> str:
    return gs.grpcstreamconn_authority(c)

# Negotiated TLS cipher of a GrpcStreamConn.
def acr_grpc__grpcstreamconn_cipher(c: AcrGrpc__GrpcStreamConn) -> int:
    return gs.grpcstreamconn_cipher(c)

# Negotiated ALPN protocol of a GrpcStreamConn.
def acr_grpc__grpcstreamconn_alpn(c: AcrGrpc__GrpcStreamConn) -> str:
    return gs.grpcstreamconn_alpn(c)

# Peer DER certificate of a GrpcStreamConn.
def acr_grpc__grpcstreamconn_peer_cert(c: AcrGrpc__GrpcStreamConn) -> str:
    return gs.grpcstreamconn_peer_cert(c)

# HTTP/2 stream ID of an open GrpcClientStream.
def acr_grpc__grpcclientstream_sid(cs: AcrGrpc__GrpcClientStream) -> int:
    return gs.grpcclientstream_sid(cs)

# Unary handler result: response message bytes (sent only when status is GRPC-OK), status code,
# status message, and custom trailing metadata.
@dataclass(frozen=True)
class AcrGrpc__GrpcReply:
    payload: str
    status: int
    message: str
    trailers: dict[str, str]

# Final status of a server-streaming handler (its messages were already sent by emit).
@dataclass(frozen=True)
class AcrGrpc__GrpcStatus:
    status: int
    message: str
    trailers: dict[str, str]

# Unary method implementation: (request bytes, metadata) -> GrpcReply, publishing its own effects !e.
type AcrGrpc__GrpcUnaryFnOf = Callable[[str, dict[str, str]], AcrGrpc__GrpcReply]

# Unary handler at the default ACR handler effects, for callers naming the type without an !e.
type AcrGrpc__GrpcUnaryFn = AcrGrpc__GrpcUnaryFnOf

# One registered unary method; the nominal wrapper keeps route maps free of raw callback containers.
@dataclass(frozen=True)
class AcrGrpc__GrpcUnaryM:
    f: AcrGrpc__GrpcUnaryFnOf

# Handle given to a server-streaming handler for sending response messages with grpc-emit.
@dataclass(frozen=True)
class AcrGrpc__GrpcEmitter:
    coord: Pid[AcrGrpc__GsMsg]
    sid: int
    me: Pid[AcrGrpc__GsAck]

# Server-streaming method implementation: (request, metadata, emitter) -> GrpcStatus, effects !e.
type AcrGrpc__GrpcStreamFnOf = Callable[[str, dict[str, str], AcrGrpc__GrpcEmitter], AcrGrpc__GrpcStatus]

# Server-streaming handler at the default ACR handler effects.
type AcrGrpc__GrpcStreamFn = AcrGrpc__GrpcStreamFnOf

# One registered server-streaming method, wrapped like GrpcUnaryM.
@dataclass(frozen=True)
class AcrGrpc__GrpcStreamM:
    f: AcrGrpc__GrpcStreamFnOf

# Handle given to a client-streaming or bidirectional handler for incremental recv and optional send.
@dataclass(frozen=True)
class AcrGrpc__GrpcStream:
    coord: Pid[AcrGrpc__GsMsg]
    sid: int
    can_send: bool

# Client-streaming method implementation: (metadata, stream) -> GrpcReply, effects !e.
type AcrGrpc__GrpcClientStreamFnOf = Callable[[dict[str, str], AcrGrpc__GrpcStream], AcrGrpc__GrpcReply]

# Client-streaming handler at the default ACR handler effects.
type AcrGrpc__GrpcClientStreamFn = AcrGrpc__GrpcClientStreamFnOf

# One registered client-streaming method wrapper.
@dataclass(frozen=True)
class AcrGrpc__GrpcClientStreamM:
    f: AcrGrpc__GrpcClientStreamFnOf

# Bidirectional streaming method implementation: (metadata, stream) -> GrpcStatus, effects !e.
type AcrGrpc__GrpcBidiFnOf = Callable[[dict[str, str], AcrGrpc__GrpcStream], AcrGrpc__GrpcStatus]

# Bidirectional streaming handler at the default ACR handler effects.
type AcrGrpc__GrpcBidiFn = AcrGrpc__GrpcBidiFnOf

# One registered bidirectional streaming method wrapper.
@dataclass(frozen=True)
class AcrGrpc__GrpcBidiM:
    f: AcrGrpc__GrpcBidiFnOf

# Call context passed to server interceptors: method path, decoded metadata, monotonic deadline ns (0 = none),
# and RPC kind ('unary, 'server-stream, 'client-stream, 'bidi).
@dataclass(frozen=True)
class AcrGrpc__GrpcCallInfo:
    path: str
    metadata: dict[str, str]
    deadline_ns: int
    kind: str

# Result of a pre-call server interceptor: allow with updated metadata or reject immediately with status.
@dataclass(frozen=True)
class AcrGrpc__GrpcInterceptAllow:
    md: dict[str, str]

@dataclass(frozen=True)
class AcrGrpc__GrpcInterceptDeny:
    status: int
    message: str
    trailers: dict[str, str]

AcrGrpc__GrpcInterceptRes = AcrGrpc__GrpcInterceptAllow | AcrGrpc__GrpcInterceptDeny

# Pre-call server interceptor function with covariant effect variable !e.
type AcrGrpc__GrpcInterceptorOf = Callable[[AcrGrpc__GrpcCallInfo], AcrGrpc__GrpcInterceptRes]

# Nominal wrapper for one pre-call interceptor.
@dataclass(frozen=True)
class AcrGrpc__GrpcInterceptorM:
    f: AcrGrpc__GrpcInterceptorOf

# Post-call server interceptor receiving (info, status, message, trailers) and returning updated trailers.
type AcrGrpc__GrpcPostInterceptorOf = Callable[[AcrGrpc__GrpcCallInfo, int, str, dict[str, str]], dict[str, str]]

# Nominal wrapper for one post-call interceptor.
@dataclass(frozen=True)
class AcrGrpc__GrpcPostInterceptorM:
    f: AcrGrpc__GrpcPostInterceptorOf

# Route tables keyed by "/<service>/<method>" plus ordered pre/post interceptor chains; covariant !e
# publishes every handler and interceptor capability statically.
@dataclass(frozen=True)
class AcrGrpc__GrpcRoutesOf:
    unary: dict[str, AcrGrpc__GrpcUnaryM]
    stream: dict[str, AcrGrpc__GrpcStreamM]
    client_stream: dict[str, AcrGrpc__GrpcClientStreamM]
    bidi: dict[str, AcrGrpc__GrpcBidiM]
    interceptors: list[AcrGrpc__GrpcInterceptorM]
    post_interceptors: list[AcrGrpc__GrpcPostInterceptorM]

# Route table at the default ACR handler effects.
type AcrGrpc__GrpcRoutes = AcrGrpc__GrpcRoutesOf

# Outcome of a unary call (defined in lib/acr_grpc_stream.aln).
type AcrGrpc__GrpcResponse = gs.Grpcresponse

# Construct a GrpcResponse.
def acr_grpc__make_grpcresponse(status: int, msg: str, payload: str, hdrs: dict[str, str], trl: dict[str, str]) -> AcrGrpc__GrpcResponse:
    return gs.make_grpcresponse(status, msg, payload, hdrs, trl)

# Status code of a GrpcResponse.
def acr_grpc__grpcresponse_status(r: AcrGrpc__GrpcResponse) -> int:
    return gs.grpcresponse_status(r)

# Decoded status message of a GrpcResponse.
def acr_grpc__grpcresponse_message(r: AcrGrpc__GrpcResponse) -> str:
    return gs.grpcresponse_message(r)

# Payload bytes of a GrpcResponse.
def acr_grpc__grpcresponse_payload(r: AcrGrpc__GrpcResponse) -> str:
    return gs.grpcresponse_payload(r)

# Response headers of a GrpcResponse.
def acr_grpc__grpcresponse_headers(r: AcrGrpc__GrpcResponse) -> dict[str, str]:
    return gs.grpcresponse_headers(r)

# Response trailers of a GrpcResponse.
def acr_grpc__grpcresponse_trailers(r: AcrGrpc__GrpcResponse) -> dict[str, str]:
    return gs.grpcresponse_trailers(r)

# Outcome of a streaming call (defined in lib/acr_grpc_stream.aln).
type AcrGrpc__GrpcStreamResponse = gs.Grpcstreamresponse

# Construct a GrpcStreamResponse.
def acr_grpc__make_grpcstreamresponse(status: int, msg: str, msgs: list[str], hdrs: dict[str, str], trl: dict[str, str]) -> AcrGrpc__GrpcStreamResponse:
    return gs.make_grpcstreamresponse(status, msg, msgs, hdrs, trl)

# Status code of a GrpcStreamResponse.
def acr_grpc__grpcstreamresponse_status(r: AcrGrpc__GrpcStreamResponse) -> int:
    return gs.grpcstreamresponse_status(r)

# Decoded status message of a GrpcStreamResponse.
def acr_grpc__grpcstreamresponse_message(r: AcrGrpc__GrpcStreamResponse) -> str:
    return gs.grpcstreamresponse_message(r)

# Received message payloads of a GrpcStreamResponse.
def acr_grpc__grpcstreamresponse_messages(r: AcrGrpc__GrpcStreamResponse) -> list[str]:
    return gs.grpcstreamresponse_messages(r)

# Response headers of a GrpcStreamResponse.
def acr_grpc__grpcstreamresponse_headers(r: AcrGrpc__GrpcStreamResponse) -> dict[str, str]:
    return gs.grpcstreamresponse_headers(r)

# Response trailers of a GrpcStreamResponse.
def acr_grpc__grpcstreamresponse_trailers(r: AcrGrpc__GrpcStreamResponse) -> dict[str, str]:
    return gs.grpcstreamresponse_trailers(r)

# Server bounds: message sizes (clamped to the 16 MiB framing limit), streams per connection, RPC
# lifetime (0 = only grpc-timeout), acceptors (compatibility only), handshake timeout, and the idle
# budget after which a connection with no progress is closed with GOAWAY. 256 connections per server.
@dataclass(frozen=True)
class AcrGrpc__GrpcServerOpts:
    max_recv: int
    max_send: int
    max_streams: int
    max_handler_ms: int
    acceptors: int
    handshake_ms: int
    idle_ms: int

# Connected gRPC client handle (defined in lib/acr_grpc_stream.aln).
type AcrGrpc__GrpcClient = gs.Grpcclient

# Underlying H2Client of a GrpcClient.
def acr_grpc__grpcclient_h2(c: AcrGrpc__GrpcClient) -> h2.H2client:
    return gs.grpcclient_h2(c)

# Underlying H2Transport of a GrpcClient.
def acr_grpc__grpcclient_transport(c: AcrGrpc__GrpcClient) -> h2.H2transport:
    return gs.grpcclient_transport(c)

# TLS control handle of a GrpcClient.
def acr_grpc__grpcclient_ctl(c: AcrGrpc__GrpcClient) -> Pid[AcrGrpc__GrpcTlsCtl] | None:
    return gs.grpcclient_ctl(c)

# Authority string of a GrpcClient.
def acr_grpc__grpcclient_authority(c: AcrGrpc__GrpcClient) -> str:
    return gs.grpcclient_authority(c)

# Negotiated TLS cipher of a GrpcClient.
def acr_grpc__grpcclient_cipher(c: AcrGrpc__GrpcClient) -> int:
    return gs.grpcclient_cipher(c)

# Negotiated ALPN protocol of a GrpcClient.
def acr_grpc__grpcclient_alpn(c: AcrGrpc__GrpcClient) -> str:
    return gs.grpcclient_alpn(c)

# Peer DER certificate of a GrpcClient.
def acr_grpc__grpcclient_peer_cert(c: AcrGrpc__GrpcClient) -> str:
    return gs.grpcclient_peer_cert(c)

# Running gRPC server handle.
@dataclass(frozen=True)
class AcrGrpc__GrpcServer:
    lfd: int
    port: int
    mgr: Pid[gs.Gsmgrmsg]

# Messages to a pooled handler watcher: run stream sid in a fresh handler actor, or cancel stream sid (0 stops
# the watcher; a stale id is ignored).
@dataclass(frozen=True)
class AcrGrpc__GsWatchRun:
    sid: int
    path: str
    req: str
    md: dict[str, str]
    deadline: int

@dataclass(frozen=True)
class AcrGrpc__GsWatchCancel:
    sid: int

AcrGrpc__GsWatchMsg = AcrGrpc__GsWatchRun | AcrGrpc__GsWatchCancel

# Messages handled by a server connection coordinator: frames and end-of-input from its reader,
# streamed messages, client-stream pulls and final statuses from handler actors, idle reports, and stop.
@dataclass(frozen=True)
class AcrGrpc__GsInFrame:
    frame: h2.H2frame
    at_ns: int

@dataclass(frozen=True)
class AcrGrpc__GsInEnd:
    code: int
    detail: str

@dataclass(frozen=True)
class AcrGrpc__GsEmit:
    sid: int
    data: str
    reply_to: Pid[AcrGrpc__GsAck]
    token: int

@dataclass(frozen=True)
class AcrGrpc__GsEmitCancel:
    sid: int
    token: int

@dataclass(frozen=True)
class AcrGrpc__GsPull:
    sid: int
    reply_to: Pid[AcrGrpc__GsAck]
    token: int

@dataclass(frozen=True)
class AcrGrpc__GsPullCancel:
    sid: int
    token: int

@dataclass(frozen=True)
class AcrGrpc__GsFinish:
    sid: int
    status: int
    message: str
    payload: str
    unary: bool
    trailers: dict[str, str]

@dataclass(frozen=True)
class AcrGrpc__GsWatchIdle:
    w: Pid[AcrGrpc__GsWatchMsg]

@dataclass(frozen=True)
class AcrGrpc__GsStop:
    pass

AcrGrpc__GsMsg = AcrGrpc__GsInFrame | AcrGrpc__GsInEnd | AcrGrpc__GsEmit | AcrGrpc__GsEmitCancel | AcrGrpc__GsPull | AcrGrpc__GsPullCancel | AcrGrpc__GsFinish | AcrGrpc__GsWatchIdle | AcrGrpc__GsStop

# Acknowledgements to streaming handler emit and pull operations.
@dataclass(frozen=True)
class AcrGrpc__GsAckOk:
    token: int
    ok: bool

@dataclass(frozen=True)
class AcrGrpc__GsPullRes:
    token: int
    item: AcrGrpc__GrpcRecvItem

AcrGrpc__GsAck = AcrGrpc__GsAckOk | AcrGrpc__GsPullRes

# The coordinator admits just one frame at a time from the reader.
@dataclass(frozen=True)
class AcrGrpc__GsReadNext:
    pass

AcrGrpc__GsReadAck = AcrGrpc__GsReadNext

# Incremental segmented input, O(1) FIFO message queue, and pull waiter state for one stream.
@dataclass(frozen=True)
class AcrGrpc__GsInState:
    active: bool
    buf: gs.Grpcinput
    msgs: gs.Msgqueue
    err: tuple[int, str] | None
    waiter: tuple[Pid[AcrGrpc__GsAck], int] | None

# Per-stream server state: path, headers, chunks, windows, response queue, trailers, deadline, clen, and input.
@dataclass(frozen=True)
class AcrGrpc__GsStream:
    path: str
    headers: dict[str, str]
    chunks: list[str]
    recv_bytes: int
    recv_win: int
    unacked: int
    remote_closed: bool
    watcher: Pid[AcrGrpc__GsWatchMsg] | None
    send_win: int
    resp_started: bool
    out: list[str]
    out_off: int
    out_bytes: int
    trailers: list[tuple[str, str]] | None
    finished: bool
    waiter: tuple[Pid[AcrGrpc__GsAck], int] | None
    deadline: int
    rx_at: int
    clen: int
    data_bytes: int
    in_: AcrGrpc__GsInState

# Dispatch thunk of a running server: starts the method registered at path for one stream, as the entry of that
# stream's fresh handler actor. Its !e publishes the handler capabilities, so no dispatch here is dynamic. It should
# end by tail-calling grpc-dispatch-unary or grpc-dispatch-stream: work after the final status still holds an
# in-flight handler slot, with no stream deadline left to cancel it. A top-level function is spawned directly, so no
# closure is copied per call.
type AcrGrpc__GsDispatchOf = Callable[[Pid[AcrGrpc__GsMsg], int, str, str, dict[str, str]], bool]

# What a running server dispatches through: a caller-supplied thunk or a route table (use-routes
# selects). Both publish their handlers' effects as the covariant !e, so no call here is dynamic.
@dataclass(frozen=True)
class AcrGrpc__GsDisp:
    thunk: AcrGrpc__GsDispatchOf
    routes: AcrGrpc__GrpcRoutesOf
    use_routes: bool

# Server connection coordinator state threaded through its actor loop; wbuf holds wire bytes (newest
# first), progress-at the last progress event, activity its count, rx-progress the body bytes since
# the last unit, and watchers every live handler watcher (cancelled ones included) with the stream it runs (0 once
# its stream finished); idle holds the watchers that reported their handler gone and may take a new stream.
@dataclass(frozen=True)
class AcrGrpc__GsConn:
    tr: h2.H2transport
    dec: h2.Hpackctx
    enc: h2.Hpackctx
    streams: dict[int, AcrGrpc__GsStream]
    last_sid: int
    cont_sid: int
    cont_chunks: list[str]
    cont_es: bool
    conn_recv_win: int
    conn_unacked: int
    conn_send_win: int
    peer_init_win: int
    peer_max_frame: int
    got_settings: bool
    goaway_in: bool
    wbuf: list[str]
    wbytes: int
    routes_dispatch: AcrGrpc__GsDisp
    routes_paths: dict[str, int]
    opts: AcrGrpc__GrpcServerOpts
    peer_cert: str
    preface_until: int
    cont_at: int
    progress_at: int
    activity: int
    rx_progress: int
    buf_bytes: int
    watchers: dict[Pid[AcrGrpc__GsWatchMsg], int]
    idle: list[Pid[AcrGrpc__GsWatchMsg]]
    flood: gc.Gsflood

# Result of applying a SETTINGS payload: err is 0 or an HTTP/2 error code.
@dataclass(frozen=True)
class AcrGrpc__GsSet:
    err: int
    st: AcrGrpc__GsConn

# Result of one round-robin DATA drain pass.
@dataclass(frozen=True)
class AcrGrpc__GsPass:
    st: AcrGrpc__GsConn
    progressed: bool

# Percent-encode a status message for the grpc-message header.
def acr_grpc__grpc_pct_encode(s: str) -> str:
    return gc.grpc_pct_encode(s)

# Decode a percent-encoded grpc-message value.
def acr_grpc__grpc_pct_decode(s: str) -> str:
    return gc.grpc_pct_decode(s)

# Base64-encode binary metadata ("-bin" header values).
def acr_grpc__grpc_base64_encode(s: str) -> str:
    return gc.grpc_base64_encode(s)

# Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed.
def acr_grpc__grpc_base64_decode(s: str) -> str | None:
    return gc.grpc_base64_decode(s)

# Read all decoded occurrences of a binary metadata key, in wire order.
def acr_grpc__grpc_binary_metadata_values(md: dict[str, str], k: str) -> list[str]:
    return gc.grpc_binary_metadata_values(md, k)

# Parse a grpc-timeout value into milliseconds; -1 when malformed.
def acr_grpc__grpc_parse_timeout(s: str) -> int:
    return gc.grpc_parse_timeout(s)

# Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large).
def acr_grpc__grpc_format_timeout(ms: int) -> str:
    return gc.grpc_format_timeout(ms)

# Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping).
def acr_grpc__grpc_http_status_to_code(status: int) -> int:
    return gc.grpc_http_status_to_code(status)

# Build a unary handler reply.
def acr_grpc__grpc_reply_full(payload: str, status: int, message: str, trailers: dict[str, str]) -> AcrGrpc__GrpcReply:
    return acr_grpc__make_grpcreply(payload, status, message, trailers)

# Successful unary reply carrying payload and no custom trailers.
def acr_grpc__grpc_ok(payload: str) -> AcrGrpc__GrpcReply:
    return acr_grpc__make_grpcreply(payload, 0, "", {})

# Failed unary reply (sent as a trailers-only response).
def acr_grpc__grpc_error(status: int, message: str) -> AcrGrpc__GrpcReply:
    return acr_grpc__make_grpcreply("", status, message, {})

# Successful final status for a server-streaming handler.
def acr_grpc__grpc_status_ok() -> AcrGrpc__GrpcStatus:
    return acr_grpc__make_grpcstatus(0, "", {})

# Failed final status for a server-streaming handler.
def acr_grpc__grpc_status_error(status: int, message: str) -> AcrGrpc__GrpcStatus:
    return acr_grpc__make_grpcstatus(status, message, {})

# An empty route table. It is pure, so covariance widens it into whatever effects its methods use.
def acr_grpc__grpc_new_routes() -> AcrGrpc__GrpcRoutesOf:
    u: dict[str, AcrGrpc__GrpcUnaryM] = {}
    s: dict[str, AcrGrpc__GrpcStreamM] = {}
    c: dict[str, AcrGrpc__GrpcClientStreamM] = {}
    b: dict[str, AcrGrpc__GrpcBidiM] = {}
    return acr_grpc__make_grpcroutesof(u, s, c, b, None, None)

# Build a route table from its unary and server-streaming method maps (back-compat constructor).
# !caps: !e
def acr_grpc__make_grpcroutes(unary: dict[str, AcrGrpc__GrpcUnaryM], stream: dict[str, AcrGrpc__GrpcStreamM]) -> AcrGrpc__GrpcRoutesOf:
    c: dict[str, AcrGrpc__GrpcClientStreamM] = {}
    b: dict[str, AcrGrpc__GrpcBidiM] = {}
    return acr_grpc__make_grpcroutesof(unary, stream, c, b, None, None)

# Unary method map of a route table (back-compat accessor).
# !caps: !e
def acr_grpc__grpcroutes_unary(routes: AcrGrpc__GrpcRoutesOf) -> dict[str, AcrGrpc__GrpcUnaryM]:
    return acr_grpc__grpcroutesof_unary(routes)

# Server-streaming method map of a route table (back-compat accessor).
# !caps: !e
def acr_grpc__grpcroutes_stream(routes: AcrGrpc__GrpcRoutesOf) -> dict[str, AcrGrpc__GrpcStreamM]:
    return acr_grpc__grpcroutesof_stream(routes)

# Register a unary method under /<service>/<method> (replacing any method at that path).
# !caps: !e
def acr_grpc__grpc_route_unary(routes: AcrGrpc__GrpcRoutesOf, service: str, method: str, f: AcrGrpc__GrpcUnaryFnOf) -> AcrGrpc__GrpcRoutesOf:
    path = ("/" + service + "/" + method)
    return acr_grpc__make_grpcroutesof(
        map_put(acr_grpc__grpcroutesof_unary(routes), path, acr_grpc__make_grpcunarym(f)),
        map_del(acr_grpc__grpcroutesof_stream(routes), path),
        map_del(acr_grpc__grpcroutesof_client_stream(routes), path),
        map_del(acr_grpc__grpcroutesof_bidi(routes), path),
        acr_grpc__grpcroutesof_interceptors(routes),
        acr_grpc__grpcroutesof_post_interceptors(routes)
    )

# Register a server-streaming method under /<service>/<method> (replacing any method at that path).
# !caps: !e
def acr_grpc__grpc_route_stream(routes: AcrGrpc__GrpcRoutesOf, service: str, method: str, f: AcrGrpc__GrpcStreamFnOf) -> AcrGrpc__GrpcRoutesOf:
    path = ("/" + service + "/" + method)
    return acr_grpc__make_grpcroutesof(
        map_del(acr_grpc__grpcroutesof_unary(routes), path),
        map_put(acr_grpc__grpcroutesof_stream(routes), path, acr_grpc__make_grpcstreamm(f)),
        map_del(acr_grpc__grpcroutesof_client_stream(routes), path),
        map_del(acr_grpc__grpcroutesof_bidi(routes), path),
        acr_grpc__grpcroutesof_interceptors(routes),
        acr_grpc__grpcroutesof_post_interceptors(routes)
    )

# Register a client-streaming method under /<service>/<method> (replacing any method at that path).
# !caps: !e
def acr_grpc__grpc_route_client_stream(routes: AcrGrpc__GrpcRoutesOf, service: str, method: str, f: AcrGrpc__GrpcClientStreamFnOf) -> AcrGrpc__GrpcRoutesOf:
    path = ("/" + service + "/" + method)
    return acr_grpc__make_grpcroutesof(
        map_del(acr_grpc__grpcroutesof_unary(routes), path),
        map_del(acr_grpc__grpcroutesof_stream(routes), path),
        map_put(acr_grpc__grpcroutesof_client_stream(routes), path, acr_grpc__make_grpcclientstreamm(f)),
        map_del(acr_grpc__grpcroutesof_bidi(routes), path),
        acr_grpc__grpcroutesof_interceptors(routes),
        acr_grpc__grpcroutesof_post_interceptors(routes)
    )

# Register a bidirectional streaming method under /<service>/<method> (replacing any method at that path).
# !caps: !e
def acr_grpc__grpc_route_bidi(routes: AcrGrpc__GrpcRoutesOf, service: str, method: str, f: AcrGrpc__GrpcBidiFnOf) -> AcrGrpc__GrpcRoutesOf:
    path = ("/" + service + "/" + method)
    return acr_grpc__make_grpcroutesof(
        map_del(acr_grpc__grpcroutesof_unary(routes), path),
        map_del(acr_grpc__grpcroutesof_stream(routes), path),
        map_del(acr_grpc__grpcroutesof_client_stream(routes), path),
        map_put(acr_grpc__grpcroutesof_bidi(routes), path, acr_grpc__make_grpcbidim(f)),
        acr_grpc__grpcroutesof_interceptors(routes),
        acr_grpc__grpcroutesof_post_interceptors(routes)
    )

# Prepend a pre-call server interceptor to routes (outermost added runs first for all RPC kinds).
# !caps: !e
def acr_grpc__grpc_with_interceptor(routes: AcrGrpc__GrpcRoutesOf, ic: AcrGrpc__GrpcInterceptorOf) -> AcrGrpc__GrpcRoutesOf:
    return acr_grpc__grpcroutesof_with_interceptors(
        routes,
        cons(acr_grpc__make_grpcinterceptorm(ic), acr_grpc__grpcroutesof_interceptors(routes))
    )

# Prepend a post-call server interceptor to routes (runs after handler or denial for logging/trailers).
# !caps: !e
def acr_grpc__grpc_with_post_interceptor(routes: AcrGrpc__GrpcRoutesOf, ic: AcrGrpc__GrpcPostInterceptorOf) -> AcrGrpc__GrpcRoutesOf:
    return acr_grpc__grpcroutesof_with_post_interceptors(
        routes,
        cons(acr_grpc__make_grpcpostinterceptorm(ic), acr_grpc__grpcroutesof_post_interceptors(routes))
    )

# Add every key of a method map to a path-mode map (1 = buffered request, 2 = streaming input).
# local
def acr_grpc__path_set_add(ks: list[str], mode: int, acc: dict[str, int]) -> dict[str, int]:
    if (ks is None):
        return acc
    else:
        return acr_grpc__path_set_add(tail(ks), mode, map_put(acc, head(ks), mode))

# Registered method paths of a route table with dispatch mode (1 = unary/server-stream, 2 = client-stream/bidi).
# local
# !caps: !e
def acr_grpc__route_paths(routes: AcrGrpc__GrpcRoutesOf) -> dict[str, int]:
    return acr_grpc__path_set_add(map_keys(acr_grpc__grpcroutesof_unary(routes)), 1, acr_grpc__path_set_add(map_keys(acr_grpc__grpcroutesof_stream(routes)), 1, acr_grpc__path_set_add(map_keys(acr_grpc__grpcroutesof_client_stream(routes)), 2, acr_grpc__path_set_add(map_keys(acr_grpc__grpcroutesof_bidi(routes)), 2, {}))))

# Convert a legacy bool path set to buffered-request mode entries.
# local
def acr_grpc__bool_paths_to_modes(ps: dict[str, bool]) -> dict[str, int]:
    return acr_grpc__path_set_add(map_keys(ps), 1, {})

# Default server bounds: 4 MiB messages, 100 streams, no extra handler limit, acceptors 4 (unused),
# 10 s TLS handshakes, 15 s idle budget.
def acr_grpc__grpc_default_server_opts() -> AcrGrpc__GrpcServerOpts:
    return acr_grpc__make_grpcserveropts(4194304, 4194304, 100, 0, 4, 10000, 15000)

# Largest gRPC message the 5-byte framing carries (16 MiB); max-recv and max-send are clamped to it.
def acr_grpc__grpc_max_message() -> int:
    return 16777216

# Clamp v into [lo, hi], replacing a non-positive value with dflt first.
# local
def acr_grpc__clamp_opt(v: int, dflt: int, lo: int, hi: int) -> int:
    x = (v if (v > 0) else dflt)
    if (x < lo):
        return lo
    elif (x > hi):
        return hi
    else:
        return x

# Normalize server bounds once at start: message limits within the framing limit, at least one
# stream, acceptors within 1..256, and positive handshake and idle budgets.
# local
def acr_grpc__gs_norm_opts(o: AcrGrpc__GrpcServerOpts) -> AcrGrpc__GrpcServerOpts:
    return acr_grpc__make_grpcserveropts(
        acr_grpc__clamp_opt(acr_grpc__grpcserveropts_max_recv(o), 4194304, 1, acr_grpc__grpc_max_message()),
        acr_grpc__clamp_opt(acr_grpc__grpcserveropts_max_send(o), 4194304, 1, acr_grpc__grpc_max_message()),
        acr_grpc__clamp_opt(acr_grpc__grpcserveropts_max_streams(o), 100, 1, 2147483647),
        (
            gc.imin(acr_grpc__grpcserveropts_max_handler_ms(o), 1000000000)
            if (acr_grpc__grpcserveropts_max_handler_ms(o) > 0)
            else 0
        ),
        acr_grpc__clamp_opt(acr_grpc__grpcserveropts_acceptors(o), 4, 1, 256),
        acr_grpc__clamp_opt(acr_grpc__grpcserveropts_handshake_ms(o), 10000, 1, 86400000),
        acr_grpc__clamp_opt(acr_grpc__grpcserveropts_idle_ms(o), 15000, 1, 86400000)
    )

# Consume an h2 TLS state through the one-shot handoff; nil on ALPN mismatch.
# !caps: (!io !actors !try)
def acr_grpc__grpc_h2_tls_transport(conn: tls.Tlsconnection) -> h2.H2transport | None:
    return gs.grpc_h2_tls_transport(conn)

# Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2".
# !caps: (!io !fs-ro !actors !try)
def acr_grpc__grpc_h2_start_tls(lfd: int, cert_der: str, key: str, opts: dict[str, str]) -> AcrGrpc__GrpcTlsLink | None:
    return gs.grpc_h2_start_tls(lfd, cert_der, key, opts)

# Connect TLS 1.3 to host:port offering only ALPN "h2".
# !caps: (!io !fs-ro !actors !try)
def acr_grpc__grpc_h2_connect_tls(host: str, port: int, sni: str, opts: dict[str, str]) -> AcrGrpc__GrpcTlsLink | None:
    return gs.grpc_h2_connect_tls(host, port, sni, opts)

# Ask a TLS link's writer to send a KeyUpdate.
# !caps: !actors
def acr_grpc__grpc_h2_tls_rekey(ctl: Pid[AcrGrpc__GrpcTlsCtl], request_peer: bool) -> bool:
    return gs.grpc_h2_tls_rekey(ctl, request_peer)

# Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation.
# local
def acr_grpc__gs_decode_frame(buf: str) -> h2.H2framedecoderes:
    return gs.gs_decode_frame_impl(buf)

# If a mailbox cannot take the terminal message, kill the coordinator so the manager's monitor closes
# the transport exactly once (avoiding double-close on raw TCP fds).
# local
# !caps: (!actors !try)
def acr_grpc__gs_reader_abort(coord: Pid[AcrGrpc__GsMsg]) -> str:
    sup.exit_actor(coord, sym("kill"))
    return sym("coord-unavailable")

# Forward EOF or a protocol error, with an out-of-band teardown on mailbox failure.
# local
# !caps: (!actors !try)
def acr_grpc__gs_reader_end(coord: Pid[AcrGrpc__GsMsg], code: int, detail: str) -> str:
    if al_truthy(gt.grpc_send(coord, AcrGrpc__GsInEnd(code, detail))):
        return sym("input-ended")
    else:
        return acr_grpc__gs_reader_abort(coord)

# Deliver one frame at a time, aborting when the coordinator cannot keep up.
# local
# !caps: (!io !actors !try)
def acr_grpc__gs_reader_loop(tr: h2.H2transport, buf: str, coord: Pid[AcrGrpc__GsMsg]) -> str:
    __xar_m = acr_grpc__gs_decode_frame(buf)
    if False:
        if (not al_truthy(gt.grpc_send(coord, AcrGrpc__GsInFrame(frame, net.acr_monotonic_ns())))):
            return acr_grpc__gs_reader_abort(coord)
        else:
            __xar_msg = recv_timeout(20000)  # recv-match
            if __xar_msg is None:
                return acr_grpc__gs_reader_abort(coord)
            else:
                __xar_m_2 = __xar_msg[1]
                match __xar_m_2:
                    case AcrGrpc__GsReadNext():
                        return acr_grpc__gs_reader_loop(tr, rest, coord)
                    case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, coord)):
                        return sym("coord-down")
    elif False:
        return acr_grpc__gs_reader_end(coord, code, detail)
    elif False:
        chunk = gt.tr_read(tr, 65536)
        if ((chunk is None) or al_num_eq(al_len(chunk), 0)):
            return acr_grpc__gs_reader_end(coord, 0, "eof")
        else:
            return acr_grpc__gs_reader_loop(tr, (buf + chunk), coord)
    else:
        return None

# Read and verify the 24-byte client connection preface, failing fast on the first mismatching byte.
# local
# !caps: (!io !actors !try)
def acr_grpc__gs_reader_preface(tr: h2.H2transport, buf: str, coord: Pid[AcrGrpc__GsMsg]) -> str:
    pre = h2.acr_h2_preface()
    n = gc.imin(al_len(buf), 24)
    if (not al_equal(al_sub(buf, 0, n), al_sub(pre, 0, n))):
        return acr_grpc__gs_reader_end(coord, 1, "invalid connection preface")
    elif (al_len(buf) >= 24):
        return acr_grpc__gs_reader_loop(tr, al_sub(buf, 24, al_len(buf)), coord)
    else:
        chunk = gt.tr_read(tr, 65536)
        if ((chunk is None) or al_num_eq(al_len(chunk), 0)):
            return acr_grpc__gs_reader_end(coord, 0, "eof")
        else:
            return acr_grpc__gs_reader_preface(tr, (buf + chunk), coord)

# Per-stream initial receive window advertised in our SETTINGS.
# local
def acr_grpc__gs_stream_window() -> int:
    return 1048576

# Connection receive window after our initial WINDOW_UPDATE.
# local
def acr_grpc__gs_conn_window() -> int:
    return 16777216

# Queued response bytes above which a streaming handler's emit waits for the peer.
# local
def acr_grpc__gs_emit_bound() -> int:
    return 1048576

# Append wire bytes to the connection's output buffer.
# local
# !caps: !e
def acr_grpc__gs_push(st: AcrGrpc__GsConn, wire: str) -> AcrGrpc__GsConn:
    return acr_grpc__gsconn_with_wbytes(
        acr_grpc__gsconn_with_wbuf(st, cons(wire, acr_grpc__gsconn_wbuf(st))),
        al_wrap((acr_grpc__gsconn_wbytes(st) + al_len(wire)))
    )

# HPACK-encode pairs (advancing the encoder state in wire order) and queue the header frames.
# local
# !caps: !e
def acr_grpc__gs_emit_headers(st: AcrGrpc__GsConn, sid: int, pairs: list[tuple[str, str]], es: bool) -> AcrGrpc__GsConn:
    enc = h2.acr_h2_hpack_encode(acr_grpc__gsconn_enc(st), pairs, True)
    return acr_grpc__gs_push(acr_grpc__gsconn_with_enc(st, tail(enc)), gc.header_frames(sid, head(enc), 0, acr_grpc__gsconn_peer_max_frame(st), es, True, None))

# Tell a waiting streaming handler whether its emit succeeded.
# local
# !caps: !actors
def acr_grpc__gs_ack(w: tuple[Pid[AcrGrpc__GsAck], int] | None, ok: bool) -> bool:
    if (w is None):
        None
    else:
        send(head(w), AcrGrpc__GsAckOk(tail(w), ok))
    return True

# Reply to a waiting streaming-input pull waiter.
# local
# !caps: !actors
def acr_grpc__gs_ack_pull(w: tuple[Pid[AcrGrpc__GsAck], int] | None, item: AcrGrpc__GrpcRecvItem) -> bool:
    if (w is None):
        None
    else:
        send(head(w), AcrGrpc__GsPullRes(tail(w), item))
    return True

# Forget stream sid: cancel its handler watcher, release buffered request bytes, and wake waiters.
# local
# !caps: (!actors !e)
def acr_grpc__gs_drop(st: AcrGrpc__GsConn, sid: int) -> AcrGrpc__GsConn:
    ss = acr_grpc__gsconn_streams(st)
    if (not (sid in ss)):
        return st
    else:
        s = ss.get(sid)
        w = acr_grpc__gsstream_watcher(s)
        nbuf = gs.grpc_buf_sub(acr_grpc__gsconn_buf_bytes(st), acr_grpc__gsstream_recv_bytes(s))
        if (w is None):
            None
        else:
            send(w, AcrGrpc__GsWatchCancel(sid))
        acr_grpc__gs_ack(acr_grpc__gsstream_waiter(s), None)
        acr_grpc__gs_ack_pull(acr_grpc__gsinstate_waiter(acr_grpc__gsstream_in(s)), gs.grpcrecverr(1, "stream cancelled"))
        return acr_grpc__gsconn_with_buf_bytes(acr_grpc__gsconn_with_streams(st, map_del(ss, sid)), nbuf)

# Reset stream sid with err-code and forget it.
# local
# !caps: (!actors !e)
def acr_grpc__gs_reset(st: AcrGrpc__GsConn, sid: int, err_code: int) -> AcrGrpc__GsConn:
    return acr_grpc__gs_drop(acr_grpc__gs_push(st, h2.acr_h2_frame_rst_stream(sid, err_code)), sid)

# Reset stream sid while counting against the rapid-reset / MadeYouReset flood budget (GOAWAY ENHANCE_YOUR_CALM).
# local
# !caps: (!io !actors !try !e)
def acr_grpc__gs_reset_checked(st: AcrGrpc__GsConn, sid: int, err_code: int) -> AcrGrpc__GsConn | None:
    fl = gc.gs_flood_reset(acr_grpc__gsconn_flood(st))
    if (fl is None):
        return acr_grpc__gs_fatal(st, 11, "rapid reset flood")
    else:
        return acr_grpc__gs_reset(acr_grpc__gsconn_with_flood(st, fl), sid, err_code)

# Send an HTTP-level error response (no gRPC status) and end the stream.
# local
# !caps: !e
def acr_grpc__gs_http_error(st: AcrGrpc__GsConn, sid: int, status: int) -> AcrGrpc__GsConn:
    return acr_grpc__gs_emit_headers(st, sid, [cons(":status", str(status)), cons("content-type", "text/plain")], True)

# Send a trailers-only gRPC response (HEADERS with :status 200, grpc-status and END_STREAM).
# local
# !caps: !e
def acr_grpc__gs_trailers_only(st: AcrGrpc__GsConn, sid: int, status: int, message: str, md: dict[str, str]) -> AcrGrpc__GsConn:
    return acr_grpc__gs_emit_headers(st, sid, append(gc.resp_pairs(), gc.status_pairs(status, message, md)), True)

# Reject a new stream before its body: answer with a trailers-only status, and when the client is
# still sending, reset with NO_ERROR so it stops (the stream is then forgotten).
# local
# !caps: (!actors !e)
def acr_grpc__gs_reject(st: AcrGrpc__GsConn, sid: int, es: bool, status: int, message: str) -> AcrGrpc__GsConn:
    st1 = acr_grpc__gs_trailers_only(st, sid, status, message, {})
    return acr_grpc__gs_drop((st1 if al_truthy(es) else acr_grpc__gs_push(st1, h2.acr_h2_frame_rst_stream(sid, 0))), sid)

# Reject with an HTTP status (405, 415) in the same way.
# local
# !caps: (!actors !e)
def acr_grpc__gs_reject_http(st: AcrGrpc__GsConn, sid: int, es: bool, status: int) -> AcrGrpc__GsConn:
    st1 = acr_grpc__gs_http_error(st, sid, status)
    return acr_grpc__gs_drop((st1 if al_truthy(es) else acr_grpc__gs_push(st1, h2.acr_h2_frame_rst_stream(sid, 0))), sid)

# Store an updated stream record.
# local
# !caps: !e
def acr_grpc__gs_put(st: AcrGrpc__GsConn, sid: int, s: AcrGrpc__GsStream) -> AcrGrpc__GsConn:
    return acr_grpc__gsconn_with_streams(st, map_put(acr_grpc__gsconn_streams(st), sid, s))

# Largest DATA payload sent per frame, whatever SETTINGS_MAX_FRAME_SIZE the peer allows, so one frame
# can never overshoot the per-iteration drain cap.
# local
def acr_grpc__gs_data_frame_max() -> int:
    return 16384

# Send one DATA frame for stream s when windows allow, returning the updated connection and stream.
# local
# !caps: !e
def acr_grpc__gs_send_one(st: AcrGrpc__GsConn, sid: int, s: AcrGrpc__GsStream) -> AcrGrpc__GsPass:
    out = acr_grpc__gsstream_out(s)
    if (out is None):
        return acr_grpc__make_gspass(st, None)
    else:
        head_2 = head(out)
        off = acr_grpc__gsstream_out_off(s)
        rem = al_wrap((al_len(head_2) - off))
        avail = gc.imin(
            gc.imin(acr_grpc__gsconn_conn_send_win(st), acr_grpc__gsstream_send_win(s)),
            gc.imin(gc.imin(acr_grpc__gsconn_peer_max_frame(st), acr_grpc__gs_data_frame_max()), rem)
        )
        if (avail <= 0):
            return acr_grpc__make_gspass(st, None)
        else:
            noff = al_wrap((off + avail))
            done = al_bool((noff >= al_len(head_2)))
            s1 = acr_grpc__gsstream_with_out_bytes(
                acr_grpc__gsstream_with_out_off(
                    acr_grpc__gsstream_with_out(
                        acr_grpc__gsstream_with_send_win(s, al_wrap((acr_grpc__gsstream_send_win(s) - avail))),
                        (tail(out) if al_truthy(done) else out)
                    ),
                    (0 if al_truthy(done) else noff)
                ),
                al_wrap((acr_grpc__gsstream_out_bytes(s) - avail))
            )
            st1 = acr_grpc__gs_push(acr_grpc__gs_bump(acr_grpc__gsconn_with_conn_send_win(st, al_wrap((acr_grpc__gsconn_conn_send_win(st) - avail)))), h2.acr_h2_encode_frame(0, 0, sid, al_sub(head_2, off, noff)))
            return acr_grpc__make_gspass(acr_grpc__gs_put(st1, sid, s1), True)

# After DATA progress: release an emit waiter below the bound, and once all bytes are out send
# the pending trailers with END_STREAM (plus RST_STREAM NO_ERROR if client still sending) and drop.
# local
# !caps: (!actors !e)
def acr_grpc__gs_stream_tail(st: AcrGrpc__GsConn, sid: int) -> AcrGrpc__GsConn:
    ss = acr_grpc__gsconn_streams(st)
    if (not (sid in ss)):
        return st
    else:
        s = ss.get(sid)
        w = acr_grpc__gsstream_waiter(s)
        trl = acr_grpc__gsstream_trailers(s)
        if ((acr_grpc__gsstream_out(s) is None) and (not (trl is None))):
            acr_grpc__gs_ack(w, True)
            st1 = (st if (w is None) else acr_grpc__gs_put(st, sid, acr_grpc__gsstream_with_waiter(s, None)))
            st2 = acr_grpc__gs_emit_headers(st1, sid, trl, True)
            return acr_grpc__gs_drop((
                st2
                if al_truthy(acr_grpc__gsstream_remote_closed(s))
                else acr_grpc__gs_push(st2, h2.acr_h2_frame_rst_stream(sid, 0))
            ), sid)
        elif ((not (w is None)) and (acr_grpc__gsstream_out_bytes(s) < acr_grpc__gs_emit_bound())):
            acr_grpc__gs_ack(w, True)
            return acr_grpc__gs_put(st, sid, acr_grpc__gsstream_with_waiter(s, None))
        else:
            return st

# One round-robin pass sending at most one DATA frame per stream in sids.
# local
# !caps: (!actors !e)
def acr_grpc__gs_drain_pass(st: AcrGrpc__GsConn, sids: list[int], progressed: bool) -> AcrGrpc__GsPass:
    if (sids is None):
        return acr_grpc__make_gspass(st, progressed)
    else:
        sid = head(sids)
        s = al_map_get_or(acr_grpc__gsconn_streams(st), sid, None)
        if ((s is None) or
            ((acr_grpc__gsstream_out(s) is None) and
                (acr_grpc__gsstream_trailers(s) is None) and
                (acr_grpc__gsstream_waiter(s) is None))):
            return acr_grpc__gs_drain_pass(st, tail(sids), progressed)
        else:
            r = acr_grpc__gs_send_one(st, sid, s)
            st1 = acr_grpc__gs_stream_tail(acr_grpc__gspass_st(r), sid)
            return acr_grpc__gs_drain_pass(st1, tail(sids), (progressed if al_truthy(progressed) else acr_grpc__gspass_progressed(r)))

# Most response DATA bytes queued by one drain, so the coordinator returns to its loop (deadlines,
# resets, window updates) between socket writes to a slow reader.
# local
def acr_grpc__gs_drain_cap() -> int:
    return 1048576

# Drain passes until nothing progresses or gs-drain-cap bytes left the connection window since win0.
# local
# !caps: (!actors !e)
def acr_grpc__gs_drain_from(st: AcrGrpc__GsConn, win0: int) -> AcrGrpc__GsConn:
    r = acr_grpc__gs_drain_pass(st, map_keys(acr_grpc__gsconn_streams(st)), None)
    if (al_truthy(acr_grpc__gspass_progressed(r)) and
        (al_wrap((win0 - acr_grpc__gsconn_conn_send_win(acr_grpc__gspass_st(r)))) < acr_grpc__gs_drain_cap())):
        return acr_grpc__gs_drain_from(acr_grpc__gspass_st(r), win0)
    else:
        return acr_grpc__gspass_st(r)

# Send queued DATA round-robin until everything is out, the windows block, or the drain cap is hit.
# local
# !caps: (!actors !e)
def acr_grpc__gs_drain(st: AcrGrpc__GsConn) -> AcrGrpc__GsConn:
    return acr_grpc__gs_drain_from(st, acr_grpc__gsconn_conn_send_win(st))

# True when some stream still has queued DATA the current windows allow sending.
# local
# !caps: !e
def acr_grpc__gs_sendable_p(st: AcrGrpc__GsConn, ks: list[int]) -> bool:
    if ((ks is None) or (acr_grpc__gsconn_conn_send_win(st) <= 0)):
        return None
    elif al_truthy((
        lambda s:
            (
                al_bool((not (acr_grpc__gsstream_out(s) is None))) and
                al_bool((acr_grpc__gsstream_send_win(s) > 0))
            )
    )(acr_grpc__gsconn_streams(st).get(head(ks)))):
        return True
    else:
        return acr_grpc__gs_sendable_p(st, tail(ks))

# Queue one encoded gRPC message on stream sid, sending the response HEADERS first if needed.
# local
# !caps: !e
def acr_grpc__gs_queue_msg(st: AcrGrpc__GsConn, sid: int, s: AcrGrpc__GsStream, wire: str) -> AcrGrpc__GsConn:
    st1 = (
        st
        if al_truthy(acr_grpc__gsstream_resp_started(s))
        else acr_grpc__gs_emit_headers(st, sid, gc.resp_pairs(), None)
    )
    s1 = acr_grpc__gsstream_with_out_bytes(
        acr_grpc__gsstream_with_out(
            acr_grpc__gsstream_with_resp_started(s, True),
            append(acr_grpc__gsstream_out(s), [wire])
        ),
        al_wrap((acr_grpc__gsstream_out_bytes(s) + al_len(wire)))
    )
    return acr_grpc__gs_put(st1, sid, s1)

# Handle a streamed message from a server-streaming handler.
# local
# !caps: (!actors !e)
def acr_grpc__gs_on_emit(st: AcrGrpc__GsConn, sid: int, data: str, reply_to: Pid[AcrGrpc__GsAck], token: int) -> AcrGrpc__GsConn:
    ss = acr_grpc__gsconn_streams(st)
    waiter = cons(reply_to, token)
    if ((not (sid in ss)) or
        al_truthy(acr_grpc__gsstream_finished(ss.get(sid))) or
        (not (acr_grpc__gsstream_waiter(ss.get(sid)) is None))):
        acr_grpc__gs_ack(waiter, None)
        return st
    elif (al_len(data) > acr_grpc__grpcserveropts_max_send(acr_grpc__gsconn_opts(st))):
        acr_grpc__gs_ack(waiter, None)
        return acr_grpc__gs_on_finish(st, sid, 8, "response message exceeds max send message size", "", None, {})
    else:
        __xar_m = pb.grpc_encode_frame(None, data)
        if False:
            acr_grpc__gs_ack(waiter, None)
            return acr_grpc__gs_on_finish(st, sid, 8, "response message exceeds gRPC framing limit", "", None, {})
        elif False:
            st1 = acr_grpc__gs_queue_msg(st, sid, ss.get(sid), wire)
            s1 = acr_grpc__gsconn_streams(st1).get(sid)
            st2 = acr_grpc__gs_put(st1, sid, acr_grpc__gsstream_with_waiter(s1, waiter))
            return acr_grpc__gs_drain(st2)
        else:
            return None

# Handle a handler's final status: the first one wins; unary success sends HEADERS + DATA + trailers,
# and any status before response headers becomes a trailers-only response.
# local
# !caps: (!actors !e)
def acr_grpc__gs_on_finish(st: AcrGrpc__GsConn, sid: int, status: int, message: str, payload: str, unary: bool, md: dict[str, str]) -> AcrGrpc__GsConn:
    ss = acr_grpc__gsconn_streams(st)
    if ((not (sid in ss)) or al_truthy(acr_grpc__gsstream_finished(ss.get(sid)))):
        return st
    else:
        too_big = (
            (
                al_bool(al_num_eq(status, 0)) and
                al_bool((al_len(payload) > acr_grpc__grpcserveropts_max_send(acr_grpc__gsconn_opts(st))))
            )
            if al_truthy(unary)
            else None
        )
        framed = (
            (lambda __xar_m: (w if False else (None if False else None)))(pb.grpc_encode_frame(None, payload))
            if (al_truthy(unary) and al_num_eq(status, 0) and (not al_truthy(too_big)))
            else ""
        )
        status1 = (8 if (al_truthy(too_big) or (framed is None)) else status)
        message1 = ("response exceeds max send message size" if al_truthy(too_big) else ("response exceeds gRPC framing limit" if (framed is None) else message))
        wire = ("" if (framed is None) else framed)
        st1 = acr_grpc__gs_bump((acr_grpc__gs_queue_msg(st, sid, ss.get(sid), wire) if (al_len(wire) > 0) else st))
        s1 = acr_grpc__gsconn_streams(st1).get(sid)
        if ((not al_truthy(acr_grpc__gsstream_resp_started(s1))) and (acr_grpc__gsstream_out(s1) is None)):
            st2 = acr_grpc__gs_trailers_only(st1, sid, status1, message1, md)
            return acr_grpc__gs_drop((
                st2
                if al_truthy(acr_grpc__gsstream_remote_closed(s1))
                else acr_grpc__gs_push(st2, h2.acr_h2_frame_rst_stream(sid, 0))
            ), sid)
        else:
            in1 = acr_grpc__gsstream_in(s1)
            nbuf = gs.grpc_buf_sub(acr_grpc__gsconn_buf_bytes(st1), acr_grpc__gsstream_recv_bytes(s1))
            s2 = acr_grpc__gsstream_with_recv_bytes(
                acr_grpc__gsstream_with_in(
                    acr_grpc__gsstream_with_finished(
                        acr_grpc__gsstream_with_trailers(s1, gc.status_pairs(status1, message1, md)),
                        True
                    ),
                    acr_grpc__make_gsinstate(
                        acr_grpc__gsinstate_active(in1),
                        gs.grpc_input_empty(),
                        gs.mq_empty(),
                        None,
                        None
                    )
                ),
                0
            )
            acr_grpc__gs_ack_pull(acr_grpc__gsinstate_waiter(in1), gs.grpcrecverr(1, "stream closed"))
            return acr_grpc__gs_drain(acr_grpc__gs_put(acr_grpc__gsconn_with_buf_bytes(st1, nbuf), sid, s2))

# Credit stream receive window based solely on complete unconsumed queued messages (excluding the
# in-progress frame in buf so large single messages up to max-recv never deadlock), charging
# 64 B per-message overhead and enforcing mq-max-queued-msgs against zero-length message DoS.
# local
# !caps: !e
def acr_grpc__gs_credit_stream_in(st: AcrGrpc__GsConn, sid: int) -> AcrGrpc__GsConn:
    ss = acr_grpc__gsconn_streams(st)
    if (not (sid in ss)):
        return st
    else:
        s = ss.get(sid)
        in_ = acr_grpc__gsstream_in(s)
        un = acr_grpc__gsstream_unacked(s)
        mq = acr_grpc__gsinstate_msgs(in_)
        if ((not al_truthy(acr_grpc__gsstream_remote_closed(s))) and
            (un >= al_wrap((acr_grpc__gs_stream_window() // 4))) and
            (gs.mq_pressure_bytes(mq) < al_wrap((acr_grpc__gs_stream_window() // 2))) and
            (gs.msgqueue_count(mq) < gs.mq_max_queued_msgs())):
            s1 = acr_grpc__gsstream_with_unacked(
                acr_grpc__gsstream_with_recv_win(s, al_wrap((acr_grpc__gsstream_recv_win(s) + un))),
                0
            )
            return acr_grpc__gs_push(acr_grpc__gs_put(st, sid, s1), h2.acr_h2_frame_window_update(sid, un))
        else:
            return st

# Handle GsPull from a client-streaming or bidi handler: pop buffered message in O(1), return EOF/error, or park.
# local
# !caps: (!actors !e)
def acr_grpc__gs_on_pull(st: AcrGrpc__GsConn, sid: int, reply_to: Pid[AcrGrpc__GsAck], token: int) -> AcrGrpc__GsConn:
    ss = acr_grpc__gsconn_streams(st)
    w = cons(reply_to, token)
    if ((not (sid in ss)) or al_truthy(acr_grpc__gsstream_finished(ss.get(sid)))):
        acr_grpc__gs_ack_pull(w, gs.grpcrecverr(1, "stream closed"))
        return st
    else:
        s = ss.get(sid)
        in_ = acr_grpc__gsstream_in(s)
        mq = acr_grpc__gsinstate_msgs(in_)
        err = acr_grpc__gsinstate_err(in_)
        if (not al_truthy(gs.mq_empty_p(mq))):
            pr = gs.mq_pop(mq)
            m = head(pr)
            new_held = gs.grpc_in_buffered(acr_grpc__gsinstate_buf(in_), tail(pr))
            nbuf = al_wrap((gs.grpc_buf_sub(acr_grpc__gsconn_buf_bytes(st), acr_grpc__gsstream_recv_bytes(s)) + new_held))
            if (not (m is None)):
                acr_grpc__gs_ack_pull(w, gs.grpcrecvmsg(m))
            return acr_grpc__gs_credit_stream_in(acr_grpc__gs_put(acr_grpc__gsconn_with_buf_bytes(st, nbuf), sid, acr_grpc__gsstream_with_recv_bytes(
                acr_grpc__gsstream_with_in(s, acr_grpc__gsinstate_with_msgs(in_, tail(pr))),
                new_held
            )), sid)
        elif (not (err is None)):
            acr_grpc__gs_ack_pull(w, gs.grpcrecverr(head(err), tail(err)))
            return st
        elif al_truthy(acr_grpc__gsstream_remote_closed(s)):
            acr_grpc__gs_ack_pull(w, gs.grpcrecveof())
            return st
        else:
            if (not (acr_grpc__gsinstate_waiter(in_) is None)):
                acr_grpc__gs_ack_pull(acr_grpc__gsinstate_waiter(in_), gs.grpcrecverr(1, "superseded recv"))
            return acr_grpc__gs_put(st, sid, acr_grpc__gsstream_with_in(s, acr_grpc__gsinstate_with_waiter(in_, w)))

# Retract a timed-out pull waiter on stream sid without closing the stream.
# local
# !caps: !e
def acr_grpc__gs_cancel_pull(st: AcrGrpc__GsConn, sid: int, token: int) -> AcrGrpc__GsConn:
    s = al_map_get_or(acr_grpc__gsconn_streams(st), sid, None)
    if (s is None):
        return st
    else:
        in_ = acr_grpc__gsstream_in(s)
        w = acr_grpc__gsinstate_waiter(in_)
        if ((not (w is None)) and al_num_eq(tail(w), token)):
            return acr_grpc__gs_put(st, sid, acr_grpc__gsstream_with_in(s, acr_grpc__gsinstate_with_waiter(in_, None)))
        else:
            return st

# Run a unary handler in its actor and report its final status and payload.
# local
# !caps: (!io !actors !e)
def acr_grpc__gs_run_unary(coord: Pid[AcrGrpc__GsMsg], sid: int, f: Callable[[str, dict[str, str]], AcrGrpc__GrpcReply], req: str, md: dict[str, str]) -> bool:
    r = f(req, md)
    send(
        coord,
        AcrGrpc__GsFinish(
            sid,
            acr_grpc__grpcreply_status(r),
            acr_grpc__grpcreply_message(r),
            acr_grpc__grpcreply_payload(r),
            True,
            acr_grpc__grpcreply_trailers(r)
        )
    )
    return True

# Run a server-streaming handler in its actor with a synchronous emit, then report its final status.
# local
# !caps: (!io !actors !e)
def acr_grpc__gs_run_stream(coord: Pid[AcrGrpc__GsMsg], sid: int, f: Callable[[str, dict[str, str], AcrGrpc__GrpcEmitter], AcrGrpc__GrpcStatus], req: str, md: dict[str, str]) -> bool:
    me: Pid[AcrGrpc__GsAck] = self()
    r = f(req, md, acr_grpc__make_grpcemitter(coord, sid, me))
    send(
        coord,
        AcrGrpc__GsFinish(
            sid,
            acr_grpc__grpcstatus_status(r),
            acr_grpc__grpcstatus_message(r),
            "",
            None,
            acr_grpc__grpcstatus_trailers(r)
        )
    )
    return True

# Run a typed unary handler for stream sid, for a GsDispatchOf thunk: !e publishes the handler's
# capabilities, so a typed server dispatches its methods with no dynamic call at all.
# !caps: (!io !actors !e)
def acr_grpc__grpc_dispatch_unary(coord: Pid[AcrGrpc__GsMsg], sid: int, f: Callable[[str, dict[str, str]], AcrGrpc__GrpcReply], req: str, md: dict[str, str]) -> bool:
    return acr_grpc__gs_run_unary(coord, sid, f, req, md)

# Run a typed server-streaming handler for stream sid, for a GsDispatchOf thunk.
# !caps: (!io !actors !e)
def acr_grpc__grpc_dispatch_stream(coord: Pid[AcrGrpc__GsMsg], sid: int, f: Callable[[str, dict[str, str], AcrGrpc__GrpcEmitter], AcrGrpc__GrpcStatus], req: str, md: dict[str, str]) -> bool:
    return acr_grpc__gs_run_stream(coord, sid, f, req, md)

# Discard acknowledgements from earlier emits without extending the current wait.
# local
# !caps: (!io !actors)
def acr_grpc__gs_await_emit(coord: Pid[AcrGrpc__GsMsg], sid: int, token: int, until: int) -> bool:
    left = gc.ms_until(until, net.acr_monotonic_ns())
    if al_num_eq(left, 0):
        send(coord, AcrGrpc__GsEmitCancel(sid, token))
        return None
    else:
        __xar_msg = recv_timeout(left)  # recv-match
        if __xar_msg is None:
            send(coord, AcrGrpc__GsEmitCancel(sid, token))
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrGrpc__GsAckOk(tok, ok) if al_num_eq(tok, token):
                    return ok
                case AcrGrpc__GsAckOk(_, _):
                    return acr_grpc__gs_await_emit(coord, sid, token, until)

# Wait for this emit only. Timeout retracts its waiter by terminating the stream if still pending.
# !caps: (!io !actors)
def acr_grpc__grpc_emit(em: AcrGrpc__GrpcEmitter, msg: str) -> bool:
    coord = acr_grpc__grpcemitter_coord(em)
    sid = acr_grpc__grpcemitter_sid(em)
    token = net.acr_monotonic_ns()
    send(coord, AcrGrpc__GsEmit(sid, msg, acr_grpc__grpcemitter_me(em), token))
    return acr_grpc__gs_await_emit(coord, sid, token, al_wrap((token + 60000000000)))

# Send one framed response message from a bidirectional streaming handler; nil on client-stream or failure.
# !caps: (!io !actors)
def acr_grpc__grpc_stream_send(strm: AcrGrpc__GrpcStream, msg: str) -> bool:
    if (not al_truthy(acr_grpc__grpcstream_can_send(strm))):
        return None
    else:
        me: Pid[AcrGrpc__GsAck] = self()
        coord = acr_grpc__grpcstream_coord(strm)
        sid = acr_grpc__grpcstream_sid(strm)
        token = net.acr_monotonic_ns()
        send(coord, AcrGrpc__GsEmit(sid, msg, me, token))
        return acr_grpc__gs_await_emit(coord, sid, token, al_wrap((token + 60000000000)))

# Discard stale pull replies and wait up to until for token's GrpcRecvItem.
# local
# !caps: (!io !actors)
def acr_grpc__gs_await_pull(coord: Pid[AcrGrpc__GsMsg], sid: int, token: int, until: int) -> AcrGrpc__GrpcRecvItem:
    left = gc.ms_until(until, net.acr_monotonic_ns())
    if al_num_eq(left, 0):
        send(coord, AcrGrpc__GsPullCancel(sid, token))
        return gs.grpcrecverr(4, "recv timeout")
    else:
        __xar_msg = recv_timeout(left)  # recv-match
        if __xar_msg is None:
            send(coord, AcrGrpc__GsPullCancel(sid, token))
            return gs.grpcrecverr(4, "recv timeout")
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrGrpc__GsPullRes(tok, item) if al_num_eq(tok, token):
                    return item
                case AcrGrpc__GsPullRes(_, _):
                    return acr_grpc__gs_await_pull(coord, sid, token, until)

# Receive the next client message (or EOF/error) on a client-stream or bidi handler within timeout-ms.
# !caps: (!io !actors)
def acr_grpc__grpc_stream_recv_timeout(strm: AcrGrpc__GrpcStream, timeout_ms: int) -> AcrGrpc__GrpcRecvItem:
    me: Pid[AcrGrpc__GsAck] = self()
    coord = acr_grpc__grpcstream_coord(strm)
    sid = acr_grpc__grpcstream_sid(strm)
    token = net.acr_monotonic_ns()
    ms = (gc.imin(timeout_ms, 86400000) if (timeout_ms > 0) else 60000)
    send(coord, AcrGrpc__GsPull(sid, me, token))
    return acr_grpc__gs_await_pull(coord, sid, token, al_wrap((token + al_wrap((ms * 1000000)))))

# Receive the next client message (or EOF/error) on a client-stream or bidi handler.
# !caps: (!io !actors)
def acr_grpc__grpc_stream_recv(strm: AcrGrpc__GrpcStream) -> AcrGrpc__GrpcRecvItem:
    return acr_grpc__grpc_stream_recv_timeout(strm, 60000)

# Run pre-call interceptors in order, threading modified metadata or short-circuiting on denial.
# local
# !caps: !e
def acr_grpc__gs_run_pre(ics: list[AcrGrpc__GrpcInterceptorM], info: AcrGrpc__GrpcCallInfo) -> AcrGrpc__GrpcInterceptRes:
    if (ics is None):
        return AcrGrpc__GrpcInterceptAllow(acr_grpc__grpccallinfo_metadata(info))
    else:
        match acr_grpc__grpcinterceptorm_f(head(ics))(info):
            case AcrGrpc__GrpcInterceptAllow(md1):
                return acr_grpc__gs_run_pre(tail(ics), acr_grpc__grpccallinfo_with_metadata(info, md1))
            case AcrGrpc__GrpcInterceptDeny(code, msg, trl):
                return AcrGrpc__GrpcInterceptDeny(code, msg, trl)

# Run post-call interceptors in order, threading response trailers.
# local
# !caps: !e
def acr_grpc__gs_run_post(pics: list[AcrGrpc__GrpcPostInterceptorM], info: AcrGrpc__GrpcCallInfo, status: int, msg: str, trl: dict[str, str]) -> dict[str, str]:
    if (pics is None):
        return trl
    else:
        return acr_grpc__gs_run_post(tail(pics), info, status, msg, acr_grpc__grpcpostinterceptorm_f(head(pics))(info, status, msg, trl))

# Identify the RPC kind registered for path in routes.
# local
# !caps: !e
def acr_grpc__gs_route_kind(routes: AcrGrpc__GrpcRoutesOf, path: str) -> str:
    if (path in acr_grpc__grpcroutesof_unary(routes)):
        return sym("unary")
    elif (path in acr_grpc__grpcroutesof_stream(routes)):
        return sym("server-stream")
    elif (path in acr_grpc__grpcroutesof_client_stream(routes)):
        return sym("client-stream")
    else:
        return sym("bidi")

# Run post-call interceptors and send GsFinish to the connection coordinator.
# local
# !caps: (!actors !e)
def acr_grpc__gs_finish_send(coord: Pid[AcrGrpc__GsMsg], sid: int, pics: list[AcrGrpc__GrpcPostInterceptorM], info: AcrGrpc__GrpcCallInfo, status: int, msg: str, payload: str, unary: bool, trl: dict[str, str]) -> bool:
    trl1 = acr_grpc__gs_run_post(pics, info, status, msg, trl)
    send(coord, AcrGrpc__GsFinish(sid, status, msg, payload, unary, trl1))
    return True

# Run the method registered at path (unary, server-stream, client-stream, or bidi) wrapped by any
# configured pre/post interceptors.
# local
# !caps: (!io !actors !e)
def acr_grpc__gs_run_handler(coord: Pid[AcrGrpc__GsMsg], sid: int, routes: AcrGrpc__GrpcRoutesOf, path: str, req: str, md: dict[str, str], deadline: int) -> bool:
    kind = acr_grpc__gs_route_kind(routes, path)
    info0 = acr_grpc__make_grpccallinfo(path, md, deadline, kind)
    pics = acr_grpc__grpcroutesof_post_interceptors(routes)
    match acr_grpc__gs_run_pre(acr_grpc__grpcroutesof_interceptors(routes), info0):
        case AcrGrpc__GrpcInterceptDeny(code, msg, trl):
            return acr_grpc__gs_finish_send(coord, sid, pics, info0, code, msg, "", None, trl)
        case AcrGrpc__GrpcInterceptAllow(md1):
            info1 = acr_grpc__grpccallinfo_with_metadata(info0, md1)
            if al_eq(kind, sym("unary")):
                r = acr_grpc__grpcunarym_f(acr_grpc__grpcroutesof_unary(routes).get(path))(req, md1)
                return acr_grpc__gs_finish_send(coord, sid, pics, info1, acr_grpc__grpcreply_status(r), acr_grpc__grpcreply_message(r), acr_grpc__grpcreply_payload(r), True, acr_grpc__grpcreply_trailers(r))
            elif al_eq(kind, sym("server-stream")):
                me: Pid[AcrGrpc__GsAck] = self()
                r = acr_grpc__grpcstreamm_f(acr_grpc__grpcroutesof_stream(routes).get(path))(req, md1, acr_grpc__make_grpcemitter(coord, sid, me))
                return acr_grpc__gs_finish_send(coord, sid, pics, info1, acr_grpc__grpcstatus_status(r), acr_grpc__grpcstatus_message(r), "", None, acr_grpc__grpcstatus_trailers(r))
            elif al_eq(kind, sym("client-stream")):
                r = acr_grpc__grpcclientstreamm_f(acr_grpc__grpcroutesof_client_stream(routes).get(path))(md1, acr_grpc__make_grpcstream(coord, sid, None))
                return acr_grpc__gs_finish_send(coord, sid, pics, info1, acr_grpc__grpcreply_status(r), acr_grpc__grpcreply_message(r), acr_grpc__grpcreply_payload(r), True, acr_grpc__grpcreply_trailers(r))
            else:
                r = acr_grpc__grpcbidim_f(acr_grpc__grpcroutesof_bidi(routes).get(path))(md1, acr_grpc__make_grpcstream(coord, sid, True))
                return acr_grpc__gs_finish_send(coord, sid, pics, info1, acr_grpc__grpcstatus_status(r), acr_grpc__grpcstatus_message(r), "", None, acr_grpc__grpcstatus_trailers(r))

# Placeholder thunk stored by a route-table dispatch source; it is never called.
# local
# !caps: !e
def acr_grpc__gs_no_dispatch(coord: Pid[AcrGrpc__GsMsg], sid: int, path: str, req: str, md: dict[str, str]) -> bool:
    return None

# Kill the handler and exit only once it is really gone (a handler in dirty I/O dies late), so the
# watcher's exit, which frees the coordinator's in-flight slot, never precedes the handler's.
# local
# !caps: (!actors !try)
def acr_grpc__gs_kill_handler(hp: Pid[AcrGrpc__GsAck]) -> str:
    sup.exit_actor(hp, sym("kill"))
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, hp)):
            return sym("cancelled")

# Run post-call interceptors on handler crash safely inside xa-try, returning updated trailers.
# local
# !caps: (!e !try)
def acr_grpc__gs_crash_trailers(dispatch: AcrGrpc__GsDisp, info: AcrGrpc__GrpcCallInfo) -> dict[str, str]:
    if (not al_truthy(acr_grpc__gsdisp_use_routes(dispatch))):
        return {}
    else:
        pics = acr_grpc__grpcroutesof_post_interceptors(acr_grpc__gsdisp_routes(dispatch))
        r = (
            None
            if (pics is None)
            else xa_try((lambda : acr_grpc__gs_run_post(pics, info, 2, "handler crashed", {})))
        )
        if (vecp(r) and al_eq(al_at(r, 0), sym("ok"))):
            return al_at(r, 1)
        else:
            return {}

# Supervise the fresh handler of stream sid: kill it when the stream is cancelled or the coordinator exits.
# Once it is gone, report the watcher idle after a normal exit (its final status was sent first), or run
# post-interceptors and report any other exit as a crash.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_watch(coord: Pid[AcrGrpc__GsMsg], dispatch: AcrGrpc__GsDisp, sid: int, hp: Pid[AcrGrpc__GsAck], info: AcrGrpc__GrpcCallInfo) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrGrpc__GsWatchCancel(c) if (al_num_eq(c, sid) or al_num_eq(c, 0)):
            return acr_grpc__gs_kill_handler(hp)
        case AcrGrpc__GsWatchCancel(_):
            return acr_grpc__gs_watch(coord, dispatch, sid, hp, info)
        case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, coord)):
            return acr_grpc__gs_kill_handler(hp)
        case [_xa_m0, p, reason] if (_xa_m0 == sym("down") and al_equal(p, hp)):
            if (not al_eq(reason, sym("normal"))):
                trl = acr_grpc__gs_crash_trailers(dispatch, info)
                if al_truthy(gt.grpc_send(coord, AcrGrpc__GsFinish(sid, 2, "handler crashed", "", None, trl))):
                    None
                else:
                    sup.exit_actor(coord, sym("kill"))
                return sym("crashed")
            elif al_truthy(gt.grpc_send(coord, AcrGrpc__GsWatchIdle(self()))):
                return acr_grpc__gs_watch_idle(coord, dispatch)
            else:
                sup.exit_actor(coord, sym("kill"))
                return sym("crashed")

# An idle pooled watcher: run the next stream in a fresh handler actor (so no mailbox, link or monitor of one
# call reaches the next), or exit when stopped or when the coordinator exits.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_watch_idle(coord: Pid[AcrGrpc__GsMsg], dispatch: AcrGrpc__GsDisp) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrGrpc__GsWatchRun(sid, path, req, md, deadline):
            kind = (
                acr_grpc__gs_route_kind(acr_grpc__gsdisp_routes(dispatch), path)
                if al_truthy(acr_grpc__gsdisp_use_routes(dispatch))
                else sym("unary")
            )
            info = acr_grpc__make_grpccallinfo(path, md, deadline, kind)
            hp = acr_grpc__gs_spawn_handler(coord, dispatch, sid, path, req, md, deadline)
            monitor(hp)
            return acr_grpc__gs_watch(coord, dispatch, sid, hp, info)
        case AcrGrpc__GsWatchCancel(c) if al_num_eq(c, 0):
            return sym("stopped")
        case AcrGrpc__GsWatchCancel(_):
            return acr_grpc__gs_watch_idle(coord, dispatch)
        case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, coord)):
            return sym("coordinator-down")

# Spawn a dispatch thunk as the entry of a fresh handler actor with plain arguments: a top-level function is
# spawned without copying any closure (a capturing lambda still has its captures copied).
# local
# !caps: (!io !actors !e)
def acr_grpc__gs_spawn_thunk(thunk: AcrGrpc__GsDispatchOf, coord: Pid[AcrGrpc__GsMsg], sid: int, path: str, req: str, md: dict[str, str]) -> Pid[AcrGrpc__GsAck]:
    return spawn(thunk, [coord, sid, path, req, md])

# Spawn the fresh handler actor of one stream: the server's dispatch thunk itself, or a closure over its route
# table (spawning a closure copies what it captures). Watchers run no user code.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_spawn_handler(coord: Pid[AcrGrpc__GsMsg], disp: AcrGrpc__GsDisp, sid: int, path: str, req: str, md: dict[str, str], deadline: int) -> Pid[AcrGrpc__GsAck]:
    if al_truthy(acr_grpc__gsdisp_use_routes(disp)):
        routes = acr_grpc__gsdisp_routes(disp)
        return spawn((lambda : acr_grpc__gs_run_handler(coord, sid, routes, path, req, md, deadline)), None)
    else:
        return acr_grpc__gs_spawn_thunk(acr_grpc__gsdisp_thunk(disp), coord, sid, path, req, md)

# Spawn a pooled watcher. Watchers outlive their streams (only their handlers are per call), so a busy
# connection spawns one actor per RPC rather than two.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_spawn_watcher(coord: Pid[AcrGrpc__GsMsg], dispatch: AcrGrpc__GsDisp) -> Pid[AcrGrpc__GsWatchMsg]:
    return spawn((lambda : (monitor(coord), acr_grpc__gs_watch_idle(coord, dispatch))[-1]), None)

# Idle watchers a connection keeps for reuse (never more than max-streams); a watcher reporting idle past this
# bound is stopped.
# local
def acr_grpc__gs_pool_cap() -> int:
    return 64

# Live watchers that are not idle: running a handler, finishing one, or being cancelled.
# local
# !caps: !e
def acr_grpc__gs_busy_handlers(st: AcrGrpc__GsConn) -> int:
    return al_wrap((al_len(acr_grpc__gsconn_watchers(st)) - al_len(acr_grpc__gsconn_idle(st))))

# Run stream sid through an idle watcher, or a new monitored one, and record it on the stream.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_start_handler(st: AcrGrpc__GsConn, sid: int, s0: AcrGrpc__GsStream, req: str, md: dict[str, str]) -> AcrGrpc__GsConn:
    idle = acr_grpc__gsconn_idle(st)
    w: Pid[AcrGrpc__GsWatchMsg] = (
        acr_grpc__gs_spawn_watcher(self(), acr_grpc__gsconn_routes_dispatch(st))
        if (idle is None)
        else head(idle)
    )
    if (idle is None):
        monitor(w)
    send(
        w,
        AcrGrpc__GsWatchRun(sid, acr_grpc__gsstream_path(s0), req, md, acr_grpc__gsstream_deadline(s0))
    )
    return acr_grpc__gs_put(acr_grpc__gs_bump(acr_grpc__gsconn_with_watchers(
        acr_grpc__gsconn_with_idle(st, (idle if (idle is None) else tail(idle))),
        map_put(acr_grpc__gsconn_watchers(st), w, sid)
    )), sid, acr_grpc__gsstream_with_watcher(s0, w))

# Unlink watcher w from stream sid, if the stream still names it, so completing or dropping the stream no
# longer cancels a watcher whose handler already finished.
# local
# !caps: !e
def acr_grpc__gs_detach(st: AcrGrpc__GsConn, sid: int, w: Pid[AcrGrpc__GsWatchMsg]) -> AcrGrpc__GsConn:
    s = al_map_get_or(acr_grpc__gsconn_streams(st), sid, None)
    if ((s is None) or (not al_equal(acr_grpc__gsstream_watcher(s), w))):
        return st
    else:
        return acr_grpc__gs_put(st, sid, acr_grpc__gsstream_with_watcher(s, None))

# A handler reported stream sid's final status: unlink the stream's watcher first (it reports idle once the
# handler is gone).
# local
# !caps: !e
def acr_grpc__gs_finished_by(st: AcrGrpc__GsConn, sid: int) -> AcrGrpc__GsConn:
    s = al_map_get_or(acr_grpc__gsconn_streams(st), sid, None)
    w = (None if (s is None) else acr_grpc__gsstream_watcher(s))
    if ((w is None) or (not al_equal(al_map_get_or(acr_grpc__gsconn_watchers(st), w, 0), sid))):
        return st
    else:
        return acr_grpc__gs_detach(acr_grpc__gsconn_with_watchers(st, map_put(acr_grpc__gsconn_watchers(st), w, 0)), sid, w)

# A watcher's handler exited normally: fail its stream if no final status arrived first (a handler that ended
# itself early), then pool the watcher, or stop it past the pool bound.
# local
# !caps: (!actors !e)
def acr_grpc__gs_watcher_idle(st: AcrGrpc__GsConn, w: Pid[AcrGrpc__GsWatchMsg]) -> AcrGrpc__GsConn:
    sid = al_map_get_or(acr_grpc__gsconn_watchers(st), w, -1)
    if (sid < 0):
        return st
    else:
        s = al_map_get_or(acr_grpc__gsconn_streams(st), sid, None)
        st0 = acr_grpc__gsconn_with_watchers(st, map_put(acr_grpc__gsconn_watchers(st), w, 0))
        st1 = (
            st0
            if ((s is None) or (not al_equal(acr_grpc__gsstream_watcher(s), w)))
            else acr_grpc__gs_on_finish(acr_grpc__gs_detach(st0, sid, w), sid, 2, "handler exited without a status", "", None, {})
        )
        if (al_len(acr_grpc__gsconn_idle(st1)) >= gc.imin(acr_grpc__gs_pool_cap(), acr_grpc__grpcserveropts_max_streams(acr_grpc__gsconn_opts(st1)))):
            send(w, AcrGrpc__GsWatchCancel(0))
            return st1
        else:
            return acr_grpc__gsconn_with_idle(st1, cons(w, acr_grpc__gsconn_idle(st1)))

# Handler metadata: request headers with "-bin" values decoded, client-sent grpc-peer-cert-bin
# removed, and the verified mTLS client certificate (DER) added under grpc-peer-cert-bin.
# local
# !caps: !e
def acr_grpc__gs_handler_md(st: AcrGrpc__GsConn, hdrs: dict[str, str]) -> dict[str, str]:
    md = gc.md_decode(map_del(map_del(hdrs, "grpc-peer-cert-bin"), "grpc-peer-cert"))
    if al_num_eq(al_len(acr_grpc__gsconn_peer_cert(st)), 0):
        return md
    else:
        return map_put(md, "grpc-peer-cert-bin", acr_grpc__gsconn_peer_cert(st))

# Calculate one RPC deadline from the first HEADERS, including the configured server cap.
# Clamps effective duration to 1_000_000_000 ms (~11.5 days) so ns conversion never wraps i64.
# local
# !caps: !e
def acr_grpc__gs_deadline(st: AcrGrpc__GsConn, hdrs: dict[str, str], at_ns: int) -> int:
    cap = acr_grpc__grpcserveropts_max_handler_ms(acr_grpc__gsconn_opts(st))
    tmo = (acr_grpc__grpc_parse_timeout(hdrs.get("grpc-timeout")) if ("grpc-timeout" in hdrs) else -1)
    eff0 = ((cap if (cap > 0) else -1) if (tmo < 0) else (gc.imin(cap, tmo) if (cap > 0) else tmo))
    eff = (1000000000 if (eff0 > 1000000000) else eff0)
    if (eff < 0):
        return 0
    else:
        return al_wrap((at_ns + al_wrap((eff * 1000000))))

# Detect expiration without treating the zero sentinel as an elapsed deadline.
# local
def acr_grpc__gs_expired_p(s: AcrGrpc__GsStream, now: int) -> bool:
    return (
        al_bool((acr_grpc__gsstream_deadline(s) > 0)) and
        al_bool((acr_grpc__gsstream_deadline(s) <= now))
    )

# Drop unsent DATA at expiration. Reset if sending trailers would leave a partial gRPC message.
# local
# !caps: (!actors !e)
def acr_grpc__gs_expire(st: AcrGrpc__GsConn, sid: int, s: AcrGrpc__GsStream) -> AcrGrpc__GsConn:
    if (not al_truthy(acr_grpc__gsstream_resp_started(s))):
        return acr_grpc__gs_reject(st, sid, acr_grpc__gsstream_remote_closed(s), 4, "deadline exceeded")
    elif (acr_grpc__gsstream_out_off(s) > 0):
        return acr_grpc__gs_reset(st, sid, 8)
    else:
        return acr_grpc__gs_drop(acr_grpc__gs_emit_headers(st, sid, gc.status_pairs(4, "deadline exceeded", {}), True), sid)

# Validate a complete request body (exactly one uncompressed message within max-recv, else INTERNAL or
# RESOURCE_EXHAUSTED), then start the handler actor unless max-streams handlers are already live.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_dispatch_body(st: AcrGrpc__GsConn, sid: int, s0: AcrGrpc__GsStream, body: str) -> AcrGrpc__GsConn:
    __xar_m = pb.grpc_decode_stream(body)
    if False:
        return acr_grpc__gs_drop(acr_grpc__gs_trailers_only(st, sid, 13, ("malformed grpc request frame: " + e), {}), sid)
    elif False:
        if (not al_num_eq(al_len(frames), 1)):
            return acr_grpc__gs_drop(acr_grpc__gs_trailers_only(st, sid, 13, ("unary request must carry exactly one message, got " + str(al_len(frames))), {}), sid)
        elif al_truthy(pb.grpcframe_compressed(head(frames))):
            return acr_grpc__gs_drop(acr_grpc__gs_trailers_only(st, sid, 13, "compressed message without grpc-encoding", {}), sid)
        elif (al_len(pb.grpcframe_payload(head(frames))) > acr_grpc__grpcserveropts_max_recv(acr_grpc__gsconn_opts(st))):
            return acr_grpc__gs_drop(acr_grpc__gs_trailers_only(st, sid, 8, "request exceeds max receive message size", {}), sid)
        elif (acr_grpc__gs_busy_handlers(st) >= acr_grpc__grpcserveropts_max_streams(acr_grpc__gsconn_opts(st))):
            return acr_grpc__gs_drop(acr_grpc__gs_trailers_only(st, sid, 14, "too many in-flight handlers", {}), sid)
        else:
            md = acr_grpc__gs_handler_md(st, acr_grpc__gsstream_headers(s0))
            if al_truthy(acr_grpc__gs_expired_p(s0, net.acr_monotonic_ns())):
                return acr_grpc__gs_expire(st, sid, s0)
            else:
                return acr_grpc__gs_start_handler(st, sid, s0, pb.grpcframe_payload(head(frames)), md)
    else:
        return None

# Dispatch a stream whose request is complete; releases buffered request bytes before running the
# handler. Only a started handler counts as idle-budget progress.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_dispatch(st: AcrGrpc__GsConn, sid: int, s: AcrGrpc__GsStream) -> AcrGrpc__GsConn:
    nbuf = gs.grpc_buf_sub(acr_grpc__gsconn_buf_bytes(st), acr_grpc__gsstream_recv_bytes(s))
    s0 = acr_grpc__gsstream_with_recv_bytes(acr_grpc__gsstream_with_chunks(s, None), 0)
    st0 = acr_grpc__gs_put(acr_grpc__gsconn_with_buf_bytes(st, nbuf), sid, s0)
    if al_truthy(acr_grpc__gs_expired_p(s0, net.acr_monotonic_ns())):
        return acr_grpc__gs_expire(st0, sid, s0)
    else:
        return acr_grpc__gs_dispatch_body(st0, sid, s0, bytes_concat(reverse(acr_grpc__gsstream_chunks(s))))

# Open a validated new stream: answer HTTP and gRPC protocol errors at once, otherwise record it
# (dispatching immediately when the HEADERS already ended the stream).
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_open_stream(st: AcrGrpc__GsConn, sid: int, pairs: list[tuple[str, str]], es: bool, at_ns: int) -> AcrGrpc__GsConn | None:
    r = gc.gs_req_hdrs(pairs)
    ps = gc.gsreqhdrs_pseudo(r)
    hs = gc.gsreqhdrs_headers(r)
    path = al_map_get_or(ps, ":path", "")
    tmo_s = al_map_get_or(hs, "grpc-timeout", "")
    enc = al_map_get_or(hs, "grpc-encoding", "identity")
    clen = gc.gs_hdr_clen(hs)
    if (not al_equal(gc.gsreqhdrs_err(r), "")):
        return acr_grpc__gs_reset_checked(st, sid, 1)
    elif (al_truthy(es) and (clen > 0)):
        return acr_grpc__gs_reset_checked(st, sid, 1)
    elif (not al_equal(ps.get(":method"), "POST")):
        return acr_grpc__gs_reject_http(st, sid, es, 405)
    elif (not al_truthy(gc.grpc_content_type_p(al_map_get_or(hs, "content-type", "")))):
        return acr_grpc__gs_reject_http(st, sid, es, 415)
    elif (not al_equal(al_map_get_or(hs, "te", ""), "trailers")):
        return acr_grpc__gs_reject(st, sid, es, 13, "te: trailers required")
    elif (not al_equal(enc, "identity")):
        return acr_grpc__gs_reject(st, sid, es, 12, ("unsupported grpc-encoding " + enc))
    elif (("grpc-timeout" in hs) and (acr_grpc__grpc_parse_timeout(tmo_s) < 0)):
        return acr_grpc__gs_reject(st, sid, es, 13, "malformed grpc-timeout")
    elif (not (path in acr_grpc__gsconn_routes_paths(st))):
        return acr_grpc__gs_reject(st, sid, es, 12, ("unknown method " + path))
    else:
        stream_in = al_bool(al_num_eq(acr_grpc__gsconn_routes_paths(st).get(path), 2))
        s = acr_grpc__make_gsstream(
            path,
            hs,
            None,
            0,
            acr_grpc__gs_stream_window(),
            0,
            es,
            None,
            acr_grpc__gsconn_peer_init_win(st),
            None,
            None,
            0,
            0,
            None,
            None,
            None,
            acr_grpc__gs_deadline(st, hs, at_ns),
            at_ns,
            clen,
            0,
            acr_grpc__make_gsinstate(stream_in, gs.grpc_input_empty(), gs.mq_empty(), None, None)
        )
        st1 = acr_grpc__gs_put(st, sid, s)
        if ((not al_truthy(stream_in)) and
            (clen > al_wrap((acr_grpc__grpcserveropts_max_recv(acr_grpc__gsconn_opts(st)) + 5)))):
            return acr_grpc__gs_reject(st1, sid, es, 8, "request exceeds max receive message size")
        elif al_truthy(acr_grpc__gs_expired_p(s, net.acr_monotonic_ns())):
            return acr_grpc__gs_expire(st1, sid, s)
        elif al_truthy(stream_in):
            if (acr_grpc__gs_busy_handlers(st1) >= acr_grpc__grpcserveropts_max_streams(acr_grpc__gsconn_opts(st1))):
                return acr_grpc__gs_reject(st1, sid, es, 14, "too many in-flight handlers")
            else:
                return acr_grpc__gs_start_handler(st1, sid, s, "", acr_grpc__gs_handler_md(st1, hs))
        elif al_truthy(es):
            return acr_grpc__gs_dispatch(st1, sid, s)
        else:
            return st1

# Decode before admitting the stream, since all header blocks share a dynamic table.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_finish_headers(st: AcrGrpc__GsConn, sid: int, block: str, es: bool, at_ns: int) -> AcrGrpc__GsConn | None:
    __xar_m = gc.gs_hpack_decode(acr_grpc__gsconn_dec(st), block, 0, 0, 0, 0, None)
    if False:
        return acr_grpc__gs_fatal(st, 9, detail)
    elif False:
        st1 = acr_grpc__gsconn_with_dec(st, dec1)
        ss = acr_grpc__gsconn_streams(st1)
        if (sid in ss):
            s = ss.get(sid)
            if al_truthy(acr_grpc__gsstream_remote_closed(s)):
                return acr_grpc__gs_reset_checked(st1, sid, 5)
            elif (not al_truthy(es)):
                return acr_grpc__gs_reset_checked(st1, sid, 1)
            elif (not al_equal(gc.gsreqhdrs_err(gc.gs_parse_hdrs(pairs, True, None, gc.make_gsreqhdrs("", {}, {}), {})), "")):
                return acr_grpc__gs_reset_checked(st1, sid, 1)
            elif ((acr_grpc__gsstream_clen(s) >= 0) and
                (not al_num_eq(acr_grpc__gsstream_data_bytes(s), acr_grpc__gsstream_clen(s)))):
                return acr_grpc__gs_reset_checked(st1, sid, 1)
            elif al_truthy(acr_grpc__gsstream_finished(s)):
                return acr_grpc__gs_put(st1, sid, acr_grpc__gsstream_with_remote_closed(s, True))
            elif al_truthy(acr_grpc__gsinstate_active(acr_grpc__gsstream_in(s))):
                return acr_grpc__gs_on_data_stream(st1, sid, s, "", 0, True, at_ns)
            else:
                s1 = acr_grpc__gsstream_with_remote_closed(s, True)
                return acr_grpc__gs_dispatch(acr_grpc__gs_put(st1, sid, s1), sid, s1)
        elif al_num_eq((sid & 1), 0):
            return acr_grpc__gs_fatal(st1, 1, "even stream id from client")
        elif (sid <= acr_grpc__gsconn_last_sid(st1)):
            return acr_grpc__gs_fatal(st1, 1, "HEADERS on closed or non-increasing stream ID")
        else:
            st2 = acr_grpc__gsconn_with_flood(
                acr_grpc__gsconn_with_last_sid(st1, sid),
                gc.gs_flood_open(acr_grpc__gsconn_flood(st1))
            )
            if al_truthy(acr_grpc__gsconn_goaway_in(st2)):
                return acr_grpc__gs_reset_checked(st2, sid, 7)
            elif ((al_len(acr_grpc__gsconn_streams(st2)) >= acr_grpc__grpcserveropts_max_streams(acr_grpc__gsconn_opts(st2))) or
                (acr_grpc__gs_busy_handlers(st2) >= acr_grpc__grpcserveropts_max_streams(acr_grpc__gsconn_opts(st2)))):
                return acr_grpc__gs_reset_checked(st2, sid, 7)
            else:
                return acr_grpc__gs_open_stream(st2, sid, pairs, es, at_ns)
    else:
        return None

# Handle HEADERS: start a CONTINUATION sequence or finish the block now.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_on_headers(st: AcrGrpc__GsConn, frame: h2.H2frame, at_ns: int) -> AcrGrpc__GsConn | None:
    flags = h2.h2frame_flags(frame)
    sid = h2.h2frame_stream_id(frame)
    es = al_bool((not al_num_eq((flags & 1), 0)))
    block = gc.strip_headers(flags, h2.h2frame_payload(frame))
    if al_num_eq((flags & 4), 0):
        return acr_grpc__gsconn_with_cont_at(
            acr_grpc__gsconn_with_cont_es(
                acr_grpc__gsconn_with_cont_chunks(acr_grpc__gsconn_with_cont_sid(st, sid), [block]),
                es
            ),
            at_ns
        )
    else:
        return acr_grpc__gs_finish_headers(st, sid, block, es, at_ns)

# Handle a frame while a header block is open: only CONTINUATION on the same stream is legal, and
# blocks over 64 frames or 256 KiB are refused (ENHANCE_YOUR_CALM).
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_on_continuation(st: AcrGrpc__GsConn, frame: h2.H2frame) -> AcrGrpc__GsConn | None:
    sid = acr_grpc__gsconn_cont_sid(st)
    if ((not al_num_eq(h2.h2frame_ftype(frame), 9)) or
        (not al_num_eq(h2.h2frame_stream_id(frame), sid))):
        return acr_grpc__gs_fatal(st, 1, "expected CONTINUATION")
    else:
        chunks = cons(h2.h2frame_payload(frame), acr_grpc__gsconn_cont_chunks(st))
        if ((al_len(chunks) > 64) or (gc.chunks_len(chunks, 0) > 262144)):
            return acr_grpc__gs_fatal(st, 11, "header block too large")
        elif al_num_eq((h2.h2frame_flags(frame) & 4), 0):
            return acr_grpc__gsconn_with_cont_chunks(st, chunks)
        else:
            es = acr_grpc__gsconn_cont_es(st)
            return acr_grpc__gs_finish_headers(acr_grpc__gsconn_with_cont_es(
                acr_grpc__gsconn_with_cont_chunks(acr_grpc__gsconn_with_cont_sid(st, 0), None),
                None
            ), sid, bytes_concat(reverse(chunks)), es, acr_grpc__gsconn_cont_at(st))

# Credit the connection receive window once a quarter of it has been consumed.
# local
# !caps: !e
def acr_grpc__gs_credit_conn(st: AcrGrpc__GsConn, n: int) -> AcrGrpc__GsConn:
    un = al_wrap((acr_grpc__gsconn_conn_unacked(st) + n))
    if (un >= al_wrap((acr_grpc__gs_conn_window() // 4))):
        return acr_grpc__gs_push(acr_grpc__gsconn_with_conn_unacked(
            acr_grpc__gsconn_with_conn_recv_win(st, al_wrap((acr_grpc__gsconn_conn_recv_win(st) + un))),
            0
        ), h2.acr_h2_frame_window_update(0, un))
    else:
        return acr_grpc__gsconn_with_conn_unacked(st, un)

# Request body bytes that count as one unit of idle-budget progress, so a 1-byte trickle cannot
# keep an otherwise idle connection alive.
# local
def acr_grpc__gs_rx_unit() -> int:
    return 16384

# Record one progress event (first SETTINGS, handler start or finish, response DATA, request body).
# local
# !caps: !e
def acr_grpc__gs_bump(st: AcrGrpc__GsConn) -> AcrGrpc__GsConn:
    return acr_grpc__gsconn_with_activity(st, al_wrap((acr_grpc__gsconn_activity(st) + 1)))

# Count accepted request body bytes, recording progress once per gs-rx-unit bytes.
# local
# !caps: !e
def acr_grpc__gs_rx_credit(st: AcrGrpc__GsConn, n: int) -> AcrGrpc__GsConn:
    total = al_wrap((acr_grpc__gsconn_rx_progress(st) + n))
    if (total >= acr_grpc__gs_rx_unit()):
        return acr_grpc__gs_bump(acr_grpc__gsconn_with_rx_progress(st, 0))
    else:
        return acr_grpc__gsconn_with_rx_progress(st, total)

# Feed DATA bytes into a streaming-input (client-stream or bidi) stream in O(1) amortized queue time,
# enforcing the per-connection buffered request cap and waking a pull waiter or failing on framing error.
# local
# !caps: (!io !actors !try !e)
def acr_grpc__gs_on_data_stream(st: AcrGrpc__GsConn, sid: int, s: AcrGrpc__GsStream, data: str, n: int, es: bool, at_ns: int) -> AcrGrpc__GsConn | None:
    in_ = acr_grpc__gsstream_in(s)
    pw = acr_grpc__gsinstate_waiter(in_)
    base_buf = gs.grpc_buf_sub(acr_grpc__gsconn_buf_bytes(st), acr_grpc__gsstream_recv_bytes(s))
    if ((pw is None) and
        (al_wrap((acr_grpc__gsconn_buf_bytes(st) + al_len(data))) > gs.grpc_max_conn_buf())):
        return acr_grpc__gs_reset_checked(st, sid, 11)
    else:
        fr = gs.grpc_feed_frames(
            acr_grpc__gsinstate_buf(in_),
            data,
            acr_grpc__grpcserveropts_max_recv(acr_grpc__gsconn_opts(st)),
            es
        )
        ferr = gs.grpcfeedres_err(fr)
        mq1 = gs.mq_push_list(acr_grpc__gsinstate_msgs(in_), gs.grpcfeedres_msgs(fr))
        deliver_msg = (al_bool((not (pw is None))) and al_bool((not al_truthy(gs.mq_empty_p(mq1)))))
        deliver_err = (
            al_bool((not al_truthy(deliver_msg))) and
            (al_bool((not (pw is None))) and al_bool((not (ferr is None))))
        )
        deliver_eof = (
            ((es if (not (pw is None)) else None) if (not al_truthy(deliver_err)) else None)
            if (not al_truthy(deliver_msg))
            else None
        )
        pop_res = (gs.mq_pop(mq1) if al_truthy(deliver_msg) else cons(None, mq1))
        pop_m = head(pop_res)
        new_held = gs.grpc_in_buffered(gs.grpcfeedres_buf(fr), tail(pop_res))
        nbuf = al_wrap((base_buf + new_held))
        if (nbuf > gs.grpc_max_conn_buf()):
            return acr_grpc__gs_reset_checked(st, sid, 11)
        else:
            in1 = acr_grpc__make_gsinstate(
                True,
                gs.grpcfeedres_buf(fr),
                tail(pop_res),
                (ferr if (acr_grpc__gsinstate_err(in_) is None) else acr_grpc__gsinstate_err(in_)),
                (None if (al_truthy(deliver_msg) or al_truthy(deliver_err) or al_truthy(deliver_eof)) else pw)
            )
            s1 = acr_grpc__gsstream_with_in(
                acr_grpc__gsstream_with_rx_at(
                    acr_grpc__gsstream_with_remote_closed(
                        acr_grpc__gsstream_with_unacked(
                            acr_grpc__gsstream_with_recv_win(
                                acr_grpc__gsstream_with_recv_bytes(s, new_held),
                                al_wrap((acr_grpc__gsstream_recv_win(s) - n))
                            ),
                            al_wrap((acr_grpc__gsstream_unacked(s) + n))
                        ),
                        es
                    ),
                    (at_ns if (al_len(data) > 0) else acr_grpc__gsstream_rx_at(s))
                ),
                in1
            )
            st1 = acr_grpc__gs_credit_stream_in(acr_grpc__gs_put(acr_grpc__gs_rx_credit(acr_grpc__gsconn_with_buf_bytes(st, nbuf), al_len(data)), sid, s1), sid)
            if (al_truthy(deliver_msg) and (not (pw is None)) and (not (pop_m is None))):
                acr_grpc__gs_ack_pull(pw, gs.grpcrecvmsg(pop_m))
            elif (al_truthy(deliver_err) and (not (pw is None)) and (not (ferr is None))):
                acr_grpc__gs_ack_pull(pw, gs.grpcrecverr(head(ferr), tail(ferr)))
            elif (al_truthy(deliver_eof) and (not (pw is None))):
                acr_grpc__gs_ack_pull(pw, gs.grpcrecveof())
            else:
                None
            if (not (ferr is None)):
                return acr_grpc__gs_on_finish(st1, sid, head(ferr), tail(ferr), "", None, {})
            else:
                return st1

# Handle DATA: enforce connection and stream receive windows, per-stream and per-connection request
# buffer caps, content-length, and stream state; buffer the body (or decode incrementally) and dispatch on END_STREAM.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_on_data(st: AcrGrpc__GsConn, frame: h2.H2frame, at_ns: int) -> AcrGrpc__GsConn | None:
    sid = h2.h2frame_stream_id(frame)
    flags = h2.h2frame_flags(frame)
    payload = h2.h2frame_payload(frame)
    n = al_len(payload)
    es = al_bool((not al_num_eq((flags & 1), 0)))
    cwin = al_wrap((acr_grpc__gsconn_conn_recv_win(st) - n))
    if (cwin < 0):
        return acr_grpc__gs_fatal(st, 3, "connection receive window exceeded")
    else:
        st0 = acr_grpc__gs_credit_conn(acr_grpc__gsconn_with_conn_recv_win(st, cwin), n)
        ss = acr_grpc__gsconn_streams(st0)
        s0 = al_map_get_or(ss, sid, None)
        if ((s0 is None) and al_truthy(acr_grpc__gs_idle_sid_p(st0, sid))):
            return acr_grpc__gs_fatal(st0, 1, "DATA on idle stream")
        elif (s0 is None):
            return st0
        elif al_truthy(acr_grpc__gsstream_remote_closed(s0)):
            return acr_grpc__gs_reset_checked(st0, sid, 5)
        elif (al_wrap((acr_grpc__gsstream_recv_win(s0) - n)) < 0):
            return acr_grpc__gs_reset_checked(st0, sid, 3)
        elif al_truthy(acr_grpc__gsstream_finished(s0)):
            return acr_grpc__gs_put(st0, sid, acr_grpc__gsstream_with_remote_closed(
                acr_grpc__gsstream_with_recv_win(s0, al_wrap((acr_grpc__gsstream_recv_win(s0) - n))),
                es
            ))
        else:
            data = gc.strip_data(flags, payload)
            dlen = al_len(data)
            dtot = al_wrap((acr_grpc__gsstream_data_bytes(s0) + dlen))
            clen = acr_grpc__gsstream_clen(s0)
            s = acr_grpc__gsstream_with_data_bytes(s0, dtot)
            if ((clen >= 0) and ((dtot > clen) or (al_truthy(es) and (not al_num_eq(dtot, clen))))):
                return acr_grpc__gs_reset_checked(st0, sid, 1)
            elif al_truthy(acr_grpc__gsinstate_active(acr_grpc__gsstream_in(s))):
                return acr_grpc__gs_on_data_stream(st0, sid, s, data, n, es, at_ns)
            else:
                total = al_wrap((acr_grpc__gsstream_recv_bytes(s) + dlen))
                nbuf = al_wrap((acr_grpc__gsconn_buf_bytes(st0) + dlen))
                if (total > al_wrap((acr_grpc__grpcserveropts_max_recv(acr_grpc__gsconn_opts(st0)) + 5))):
                    return acr_grpc__gs_reject(st0, sid, es, 8, "request exceeds max receive message size")
                elif (nbuf > gs.grpc_max_conn_buf()):
                    return acr_grpc__gs_reset_checked(st0, sid, 11)
                else:
                    un = al_wrap((acr_grpc__gsstream_unacked(s) + n))
                    credit = (al_bool((not al_truthy(es))) and al_bool((un >= al_wrap((acr_grpc__gs_stream_window() // 4)))))
                    s1 = acr_grpc__gsstream_with_rx_at(
                        acr_grpc__gsstream_with_remote_closed(
                            acr_grpc__gsstream_with_unacked(
                                acr_grpc__gsstream_with_recv_win(
                                    acr_grpc__gsstream_with_recv_bytes(
                                        acr_grpc__gsstream_with_chunks(
                                            s,
                                            (cons(data, acr_grpc__gsstream_chunks(s)) if (dlen > 0) else acr_grpc__gsstream_chunks(s))
                                        ),
                                        total
                                    ),
                                    al_wrap((al_wrap((acr_grpc__gsstream_recv_win(s) - n)) + (un if al_truthy(credit) else 0)))
                                ),
                                (0 if al_truthy(credit) else un)
                            ),
                            es
                        ),
                        (at_ns if (dlen > 0) else acr_grpc__gsstream_rx_at(s))
                    )
                    st1 = acr_grpc__gs_put(acr_grpc__gs_rx_credit(acr_grpc__gsconn_with_buf_bytes(
                        (acr_grpc__gs_push(st0, h2.acr_h2_frame_window_update(sid, un)) if al_truthy(credit) else st0),
                        nbuf
                    ), dlen), sid, s1)
                    if al_truthy(es):
                        return acr_grpc__gs_dispatch(st1, sid, s1)
                    else:
                        return st1

# Maximum send window across active server streams (or -2^32 when none are open).
# local
def acr_grpc__gs_max_win(ss: dict[int, AcrGrpc__GsStream], ks: list[int], best: int) -> int:
    if (ks is None):
        return best
    else:
        w = acr_grpc__gsstream_send_win(ss.get(head(ks)))
        return acr_grpc__gs_max_win(ss, tail(ks), (w if (w > best) else best))

# Add delta to every stream send window in one linear pass (overflow already checked against peak).
# local
def acr_grpc__gs_adjust_wins(ss: dict[int, AcrGrpc__GsStream], ks: list[int], delta: int) -> dict[int, AcrGrpc__GsStream]:
    if (ks is None):
        return ss
    else:
        s = ss.get(head(ks))
        nw = al_wrap((acr_grpc__gsstream_send_win(s) + delta))
        return acr_grpc__gs_adjust_wins(map_put(ss, head(ks), acr_grpc__gsstream_with_send_win(s, nw)), tail(ks), delta)

# Apply peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning the first error code or 0.
# local
# !caps: !e
def acr_grpc__gs_settings_loop(st: AcrGrpc__GsConn, p: str, _off: int) -> AcrGrpc__GsSet:
    ss = acr_grpc__gsconn_streams(st)
    old_iw = acr_grpc__gsconn_peer_init_win(st)
    mw = (
        acr_grpc__gs_max_win(ss, map_keys(ss), -4294967296)
        if al_truthy(gc.grpc_settings_has_iws_p(p, 0, al_len(p)))
        else -4294967296
    )
    res = gc.grpc_parse_settings(p, old_iw, mw, acr_grpc__gsconn_peer_max_frame(st), 0, None)
    err = gc.grpcsettings_err(res)
    if (not al_num_eq(err, 0)):
        return acr_grpc__make_gsset(err, st)
    else:
        enc0 = acr_grpc__gsconn_enc(st)
        enc1 = (
            h2.acr_h2_hpack_set_proto_max(
                h2.acr_h2_hpack_set_proto_max(enc0, gc.grpcsettings_min_ht(res)),
                gc.grpcsettings_ht(res)
            )
            if al_truthy(gc.grpcsettings_has_ht(res))
            else enc0
        )
        iw = gc.grpcsettings_iw(res)
        delta = al_wrap((iw - old_iw))
        ss1 = (ss if al_num_eq(delta, 0) else acr_grpc__gs_adjust_wins(ss, map_keys(ss), delta))
        return acr_grpc__make_gsset(
            0,
            acr_grpc__gsconn_with_peer_max_frame(
                acr_grpc__gsconn_with_peer_init_win(
                    acr_grpc__gsconn_with_streams(acr_grpc__gsconn_with_enc(st, enc1), ss1),
                    iw
                ),
                gc.grpcsettings_mf(res)
            )
        )

# True for a stream ID that is still idle: every even ID (the server never pushes) and every odd ID
# above the highest one the client opened (RFC 9113 Sections 5.1 and 5.1.1).
# local
# !caps: !e
def acr_grpc__gs_idle_sid_p(st: AcrGrpc__GsConn, sid: int) -> bool:
    return (al_bool(al_num_eq((sid & 1), 0)) or al_bool((sid > acr_grpc__gsconn_last_sid(st))))

# Handle WINDOW_UPDATE for the connection or one stream, then send any DATA it unblocked.
# local
# !caps: (!io !actors !try !e)
def acr_grpc__gs_on_window_update(st: AcrGrpc__GsConn, sid: int, inc: int) -> AcrGrpc__GsConn | None:
    ss = acr_grpc__gsconn_streams(st)
    if (al_num_eq(inc, 0) and al_num_eq(sid, 0)):
        return acr_grpc__gs_fatal(st, 1, "zero connection WINDOW_UPDATE")
    elif (al_num_eq(inc, 0) and (not (sid in ss)) and al_truthy(acr_grpc__gs_idle_sid_p(st, sid))):
        return acr_grpc__gs_fatal(st, 1, "WINDOW_UPDATE on idle stream")
    elif al_num_eq(inc, 0):
        return acr_grpc__gs_reset_checked(st, sid, 1)
    elif al_num_eq(sid, 0):
        nw = al_wrap((acr_grpc__gsconn_conn_send_win(st) + inc))
        if (nw > 2147483647):
            return acr_grpc__gs_fatal(st, 3, "connection window overflow")
        else:
            return acr_grpc__gs_drain(acr_grpc__gsconn_with_conn_send_win(st, nw))
    elif (sid in ss):
        nw = al_wrap((acr_grpc__gsstream_send_win(ss.get(sid)) + inc))
        if (nw > 2147483647):
            return acr_grpc__gs_reset_checked(st, sid, 3)
        else:
            return acr_grpc__gs_drain(acr_grpc__gs_put(st, sid, acr_grpc__gsstream_with_send_win(ss.get(sid), nw)))
    elif al_truthy(acr_grpc__gs_idle_sid_p(st, sid)):
        return acr_grpc__gs_fatal(st, 1, "WINDOW_UPDATE on idle stream")
    else:
        return st

# Dispatch one validated frame by type; nil means the connection was torn down.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_on_frame(st: AcrGrpc__GsConn, frame: h2.H2frame, at_ns: int) -> AcrGrpc__GsConn | None:
    ftype = h2.h2frame_ftype(frame)
    flags = h2.h2frame_flags(frame)
    sid = h2.h2frame_stream_id(frame)
    payload = h2.h2frame_payload(frame)
    if (not al_num_eq(acr_grpc__gsconn_cont_sid(st), 0)):
        return acr_grpc__gs_on_continuation(st, frame)
    elif ((not al_truthy(acr_grpc__gsconn_got_settings(st))) and
        (not (al_num_eq(ftype, 4) and al_num_eq((flags & 1), 0)))):
        return acr_grpc__gs_fatal(st, 1, "first frame must be SETTINGS")
    elif al_num_eq(ftype, 0):
        return acr_grpc__gs_on_data(st, frame, at_ns)
    elif al_num_eq(ftype, 1):
        return acr_grpc__gs_on_headers(st, frame, at_ns)
    elif al_num_eq(ftype, 3):
        if ((not (sid in acr_grpc__gsconn_streams(st))) and al_truthy(acr_grpc__gs_idle_sid_p(st, sid))):
            return acr_grpc__gs_fatal(st, 1, "RST_STREAM on idle stream")
        else:
            fl = gc.gs_flood_reset(acr_grpc__gsconn_flood(st))
            if (fl is None):
                return acr_grpc__gs_fatal(st, 11, "rapid reset flood")
            else:
                return acr_grpc__gs_drop(acr_grpc__gsconn_with_flood(st, fl), sid)
    elif al_num_eq(ftype, 4):
        if (not al_num_eq((flags & 1), 0)):
            return st
        else:
            fl = gc.gs_flood_ctl(acr_grpc__gsconn_flood(st))
            if (fl is None):
                return acr_grpc__gs_fatal(st, 11, "control frame flood")
            else:
                r = acr_grpc__gs_settings_loop(acr_grpc__gsconn_with_flood(
                    (
                        st
                        if al_truthy(acr_grpc__gsconn_got_settings(st))
                        else acr_grpc__gs_bump(acr_grpc__gsconn_with_got_settings(st, True))
                    ),
                    fl
                ), payload, 0)
                if al_num_eq(acr_grpc__gsset_err(r), 0):
                    return acr_grpc__gs_drain(acr_grpc__gs_push(acr_grpc__gsset_st(r), h2.acr_h2_frame_settings_ack()))
                else:
                    return acr_grpc__gs_fatal(st, acr_grpc__gsset_err(r), "invalid SETTINGS")
    elif al_num_eq(ftype, 5):
        return acr_grpc__gs_fatal(st, 1, "PUSH_PROMISE from client")
    elif al_num_eq(ftype, 6):
        if (not al_num_eq((flags & 1), 0)):
            return st
        else:
            fl = gc.gs_flood_ctl(acr_grpc__gsconn_flood(st))
            if (fl is None):
                return acr_grpc__gs_fatal(st, 11, "control frame flood")
            else:
                return acr_grpc__gs_push(acr_grpc__gsconn_with_flood(st, fl), h2.acr_h2_frame_ping(payload, True))
    elif al_num_eq(ftype, 7):
        return acr_grpc__gsconn_with_goaway_in(st, True)
    elif al_num_eq(ftype, 8):
        return acr_grpc__gs_on_window_update(st, sid, (gc.rd_u32(payload, 0) & 2147483647))
    elif al_num_eq(ftype, 9):
        return acr_grpc__gs_fatal(st, 1, "unexpected CONTINUATION")
    else:
        return st

# Cancel every live handler watcher and release every waiting emit.
# local
# !caps: (!actors !e)
def acr_grpc__gs_cancel_all(st: AcrGrpc__GsConn, ks: list[int]) -> bool:
    if (ks is None):
        return True
    else:
        acr_grpc__gs_drop(st, head(ks))
        return acr_grpc__gs_cancel_all(st, tail(ks))

# Reset the wire batch after a successful write without copying an already-empty state.
# local
# !caps: !e
def acr_grpc__gs_clear_out(st: AcrGrpc__GsConn) -> AcrGrpc__GsConn:
    if (acr_grpc__gsconn_wbuf(st) is None):
        return st
    else:
        return acr_grpc__gsconn_with_wbytes(acr_grpc__gsconn_with_wbuf(st, None), 0)

# Flush the output buffer under budget ms (at least 1).
# local
# !caps: (!io !actors !try !e)
def acr_grpc__gs_write_out_ms(st: AcrGrpc__GsConn, ms: int) -> bool:
    wb = acr_grpc__gsconn_wbuf(st)
    if (wb is None):
        return True
    else:
        return gs.gs_write_loop_impl(
            acr_grpc__gsconn_tr(st),
            bytes_concat(reverse(wb)),
            0,
            (1 if (ms < 1) else ms)
        )

# Try to deliver already queued frames on input failure without holding teardown behind a slow peer.
# local
# !caps: (!io !actors !try !e)
def acr_grpc__gs_input_closed(st: AcrGrpc__GsConn) -> AcrGrpc__GsConn | None:
    acr_grpc__gs_write_out_ms(st, 1000)
    acr_grpc__gs_shutdown(st)
    return None

# Flush the output buffer: bounded by the preface deadline until SETTINGS arrived, then 10 s per chunk.
# local
# !caps: (!io !actors !try !e)
def acr_grpc__gs_write_out(st: AcrGrpc__GsConn) -> bool:
    return acr_grpc__gs_write_out_ms(st, (
        10000
        if al_truthy(acr_grpc__gsconn_got_settings(st))
        else gc.ms_until(acr_grpc__gsconn_preface_until(st), net.acr_monotonic_ns())
    ))

# Tear the connection down: cancel handlers, stop idle watchers and close the transport exactly once.
# local
# !caps: (!io !actors !try !e)
def acr_grpc__gs_shutdown(st: AcrGrpc__GsConn) -> bool:
    acr_grpc__gs_cancel_all(st, map_keys(acr_grpc__gsconn_streams(st)))
    acr_grpc__gs_stop_idle(acr_grpc__gsconn_idle(st))
    return gt.tr_close(acr_grpc__gsconn_tr(st))

# Stop every idle pooled watcher.
# local
# !caps: !actors
def acr_grpc__gs_stop_idle(ws: list[Pid[AcrGrpc__GsWatchMsg]]) -> bool:
    if (ws is None):
        return True
    else:
        send(head(ws), AcrGrpc__GsWatchCancel(0))
        return acr_grpc__gs_stop_idle(tail(ws))

# Connection error: queue GOAWAY with code and detail, write it (1 s budget: the peer may be the
# reason the connection is going away), and tear down (always nil).
# local
# !caps: (!io !actors !try !e)
def acr_grpc__gs_fatal(st: AcrGrpc__GsConn, code: int, detail: str) -> AcrGrpc__GsConn | None:
    st1 = acr_grpc__gs_push(st, h2.acr_h2_frame_goaway(acr_grpc__gsconn_last_sid(st), code, detail))
    acr_grpc__gs_write_out_ms(st1, 1000)
    acr_grpc__gs_shutdown(st1)
    return None

# Idle budget of a connection in nanoseconds.
# local
# !caps: !e
def acr_grpc__gs_idle_ns(st: AcrGrpc__GsConn) -> int:
    return al_wrap((acr_grpc__grpcserveropts_idle_ms(acr_grpc__gsconn_opts(st)) * 1000000))

# True for a stream still waiting for its request (no END_STREAM yet, so no handler).
# local
def acr_grpc__gs_awaiting_p(s: AcrGrpc__GsStream) -> bool:
    return (
        al_bool((not al_truthy(acr_grpc__gsstream_remote_closed(s)))) and
        al_bool((acr_grpc__gsstream_watcher(s) is None))
    )

# True for an incomplete request that received no bytes for the idle budget.
# local
def acr_grpc__gs_stalled_p(s: AcrGrpc__GsStream, now: int, idle_ns: int) -> bool:
    return (
        al_bool((al_wrap((acr_grpc__gsstream_rx_at(s) + idle_ns)) <= now))
        if al_truthy(acr_grpc__gs_awaiting_p(s))
        else None
    )

# Expire all due RPCs and cancel stalled requests before processing another frame or handler output.
# local
# !caps: (!actors !e)
def acr_grpc__gs_expire_due(st: AcrGrpc__GsConn, keys: list[int], now: int) -> AcrGrpc__GsConn:
    if (keys is None):
        return st
    else:
        sid = head(keys)
        s = acr_grpc__gsconn_streams(st).get(sid)
        return acr_grpc__gs_expire_due((acr_grpc__gs_expire(st, sid, s) if al_truthy(acr_grpc__gs_expired_p(s, now)) else ((
            acr_grpc__gs_reset(st, sid, 8)
            if al_truthy(acr_grpc__gsstream_resp_started(s))
            else acr_grpc__gs_reject(st, sid, None, 1, "request idle timeout")
        ) if al_truthy(acr_grpc__gs_stalled_p(s, now, acr_grpc__gs_idle_ns(st))) else st)), tail(keys), now)

# Recheck expiry after a blocking receive, before accepting new work for any stream.
# local
# !caps: (!io !actors !e)
def acr_grpc__gs_check_deadlines(st: AcrGrpc__GsConn) -> AcrGrpc__GsConn:
    return acr_grpc__gs_expire_due(st, map_keys(acr_grpc__gsconn_streams(st)), net.acr_monotonic_ns())

# Bound the next blocking operation by the earliest RPC deadline or stalled-request cutoff.
# local
def acr_grpc__gs_next_deadline(streams: dict[int, AcrGrpc__GsStream], keys: list[int], until: int, idle_ns: int) -> int:
    if (keys is None):
        return until
    else:
        s = streams.get(head(keys))
        d = acr_grpc__gsstream_deadline(s)
        u1 = (gc.imin(until, d) if (d > 0) else until)
        u2 = (
            gc.imin(u1, al_wrap((acr_grpc__gsstream_rx_at(s) + idle_ns)))
            if al_truthy(acr_grpc__gs_awaiting_p(s))
            else u1
        )
        return acr_grpc__gs_next_deadline(streams, tail(keys), u2, idle_ns)

# True when some stream's handler is still running: the connection then never counts as idle.
# local
def acr_grpc__gs_busy_p(streams: dict[int, AcrGrpc__GsStream], keys: list[int]) -> bool:
    if (keys is None):
        return None
    elif al_truthy((
        lambda s:
            (
                al_bool((not (acr_grpc__gsstream_watcher(s) is None))) and
                al_bool((not al_truthy(acr_grpc__gsstream_finished(s))))
            )
    )(streams.get(head(keys)))):
        return True
    else:
        return acr_grpc__gs_busy_p(streams, tail(keys))

# Retract a timed-out emit, leaving a later emit's waiter untouched.
# local
# !caps: (!actors !e)
def acr_grpc__gs_cancel_emit(st: AcrGrpc__GsConn, sid: int, token: int) -> AcrGrpc__GsConn:
    s = al_map_get_or(acr_grpc__gsconn_streams(st), sid, None)
    if (s is None):
        return st
    else:
        w = acr_grpc__gsstream_waiter(s)
        if ((not (w is None)) and al_num_eq(tail(w), token)):
            return acr_grpc__gs_reset(st, sid, 8)
        else:
            return st

# Forget a watcher that exited, freeing its in-flight slot. A stream it was still running fails with UNKNOWN,
# so a stream handed to a watcher that died first never waits for its deadline.
# local
# !caps: (!actors !e)
def acr_grpc__gs_watcher_down(st: AcrGrpc__GsConn, w: Pid[AcrGrpc__GsWatchMsg]) -> AcrGrpc__GsConn:
    if (not (w in acr_grpc__gsconn_watchers(st))):
        return st
    else:
        sid = acr_grpc__gsconn_watchers(st).get(w)
        st1 = acr_grpc__gsconn_with_idle(
            acr_grpc__gsconn_with_watchers(st, map_del(acr_grpc__gsconn_watchers(st), w)),
            acr_grpc__gs_without(acr_grpc__gsconn_idle(st), w, None)
        )
        s = al_map_get_or(acr_grpc__gsconn_streams(st1), sid, None)
        if ((s is None) or (not al_equal(acr_grpc__gsstream_watcher(s), w))):
            return st1
        else:
            return acr_grpc__gs_on_finish(acr_grpc__gs_detach(st1, sid, w), sid, 2, "handler crashed", "", None, {})

# ws without w.
# local
def acr_grpc__gs_without(ws: list[Pid[AcrGrpc__GsWatchMsg]], w: Pid[AcrGrpc__GsWatchMsg], acc: list[Pid[AcrGrpc__GsWatchMsg]]) -> list[Pid[AcrGrpc__GsWatchMsg]]:
    if (ws is None):
        return reverse(acc)
    elif al_equal(head(ws), w):
        return acr_grpc__gs_without(tail(ws), w, acc)
    else:
        return acr_grpc__gs_without(tail(ws), w, cons(head(ws), acc))

# Coalesce small writes across ready events in FIFO order, without waiting for more work. The
# turn and byte caps bound control-frame delay; a full TLS plaintext record flushes immediately.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_loop(st: AcrGrpc__GsConn, reader: Pid[AcrGrpc__GsReadAck], seen: int, turn: int) -> str:
    now = net.acr_monotonic_ns()
    init = al_bool((not al_truthy(acr_grpc__gsconn_got_settings(st))))
    in_cont = al_bool((not al_num_eq(acr_grpc__gsconn_cont_sid(st), 0)))
    cont_until = (al_wrap((acr_grpc__gsconn_cont_at(st) + 2000000000)) if al_truthy(in_cont) else 0)
    s0 = acr_grpc__gs_expire_due(st, map_keys(acr_grpc__gsconn_streams(st)), now)
    sendable = acr_grpc__gs_sendable_p(s0, map_keys(acr_grpc__gsconn_streams(s0)))
    s1 = (acr_grpc__gs_drain(s0) if al_truthy(sendable) else s0)
    ss = acr_grpc__gsconn_streams(s1)
    keys = map_keys(ss)
    busy = acr_grpc__gs_busy_p(ss, keys)
    s = (
        acr_grpc__gsconn_with_progress_at(s1, now)
        if (al_truthy(busy) or (not al_num_eq(acr_grpc__gsconn_activity(s1), seen)))
        else s1
    )
    idle_ns = acr_grpc__gs_idle_ns(s)
    idle_at = al_wrap((acr_grpc__gsconn_progress_at(s) + idle_ns))
    base_until = (acr_grpc__gsconn_preface_until(s) if al_truthy(init) else idle_at)
    batch = (
        al_bool((turn > 0)) and
        (al_bool((acr_grpc__gsconn_wbytes(s) > 0)) and al_bool((acr_grpc__gsconn_wbytes(s) < 16384)))
    )
    until = (
        now
        if (al_truthy(batch) or (al_truthy(sendable) and al_truthy(acr_grpc__gs_sendable_p(s, keys))))
        else acr_grpc__gs_next_deadline(ss, keys, (gc.imin(base_until, cont_until) if al_truthy(in_cont) else base_until), idle_ns)
    )
    if (al_truthy(init) and (now >= acr_grpc__gsconn_preface_until(s))):
        acr_grpc__gs_shutdown(s)
        return sym("preface-timeout")
    elif (al_truthy(in_cont) and (now >= cont_until)):
        acr_grpc__gs_fatal(s, 1, "header block timeout")
        return sym("header-timeout")
    elif ((not al_truthy(init)) and (not al_truthy(busy)) and (now >= idle_at)):
        acr_grpc__gs_fatal(s, 0, "idle timeout")
        return sym("idle-timeout")
    elif ((not al_truthy(batch)) and (not al_truthy(acr_grpc__gs_write_out(s)))):
        acr_grpc__gs_shutdown(s)
        return sym("write-failed")
    else:
        s2: AcrGrpc__GsConn = (s if al_truthy(batch) else acr_grpc__gs_clear_out(s))
        r: AcrGrpc__GsConn | None = (
            lambda __xar_msg:
                (
                    (s2 if (not al_truthy(batch)) else (acr_grpc__gs_clear_out(s2) if al_truthy(acr_grpc__gs_write_out(s2)) else (acr_grpc__gs_shutdown(s2), None)[-1]))
                    if (__xar_msg is None)
                    else (
                        lambda __xar_m:
                            (
                                (lambda frame, at_ns: (
                                    acr_grpc__gs_on_frame(acr_grpc__gs_check_deadlines(s2), frame, at_ns)
                                    if al_truthy(gt.grpc_send(reader, AcrGrpc__GsReadNext()))
                                    else acr_grpc__gs_input_closed(s2)
                                ))(__xar_m.frame, __xar_m.at_ns)
                                if isinstance(__xar_m, AcrGrpc__GsInFrame)
                                else (
                                    (lambda code, detail: (acr_grpc__gs_input_closed(s2) if al_num_eq(code, 0) else acr_grpc__gs_fatal(s2, code, detail)))(__xar_m.code, __xar_m.detail)
                                    if isinstance(__xar_m, AcrGrpc__GsInEnd)
                                    else (
                                        (lambda p: acr_grpc__gs_input_closed(s2))(head(tail(__xar_m)))
                                        if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, reader))(head(tail(__xar_m))))
                                        else (
                                            (lambda p: acr_grpc__gs_watcher_down(s2, p))(head(tail(__xar_m)))
                                            if (is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None))))
                                            else (
                                                (lambda sid, data, reply_to, token: acr_grpc__gs_on_emit(acr_grpc__gs_check_deadlines(s2), sid, data, reply_to, token))(__xar_m.sid, __xar_m.data, __xar_m.reply_to, __xar_m.token)
                                                if isinstance(__xar_m, AcrGrpc__GsEmit)
                                                else (
                                                    (lambda sid, token: acr_grpc__gs_cancel_emit(s2, sid, token))(__xar_m.sid, __xar_m.token)
                                                    if isinstance(__xar_m, AcrGrpc__GsEmitCancel)
                                                    else (
                                                        (lambda sid, reply_to, token: acr_grpc__gs_on_pull(acr_grpc__gs_check_deadlines(s2), sid, reply_to, token))(__xar_m.sid, __xar_m.reply_to, __xar_m.token)
                                                        if isinstance(__xar_m, AcrGrpc__GsPull)
                                                        else (
                                                            (lambda sid, token: acr_grpc__gs_cancel_pull(s2, sid, token))(__xar_m.sid, __xar_m.token)
                                                            if isinstance(__xar_m, AcrGrpc__GsPullCancel)
                                                            else (
                                                                (lambda sid, status, message, payload, unary, md: acr_grpc__gs_on_finish(acr_grpc__gs_finished_by(acr_grpc__gs_check_deadlines(s2), sid), sid, status, message, payload, unary, md))(__xar_m.sid, __xar_m.status, __xar_m.message, __xar_m.payload, __xar_m.unary, __xar_m.trailers)
                                                                if isinstance(__xar_m, AcrGrpc__GsFinish)
                                                                else (
                                                                    (lambda w: acr_grpc__gs_watcher_idle(s2, w))(__xar_m.w)
                                                                    if isinstance(__xar_m, AcrGrpc__GsWatchIdle)
                                                                    else (acr_grpc__gs_fatal(s2, 0, "server shutdown") if isinstance(__xar_m, AcrGrpc__GsStop) else None)
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                    )(__xar_msg[1])
                )
        )(recv_timeout(gc.ms_until(until, net.acr_monotonic_ns())))
        if (r is None):
            return sym("closed")
        elif (al_truthy(acr_grpc__gsconn_goaway_in(r)) and al_num_eq(al_len(acr_grpc__gsconn_streams(r)), 0)):
            acr_grpc__gs_write_out_ms(r, 1000)
            acr_grpc__gs_shutdown(r)
            return sym("goaway")
        else:
            return acr_grpc__gs_loop(r, reader, acr_grpc__gsconn_activity(s), (al_wrap((turn - 1)) if al_truthy(batch) else 8))

# Run one server connection: spawn its frame reader, send SETTINGS and the connection window
# increment, then enter the coordinator loop.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_conn_run(tr: h2.H2transport, dispatch: AcrGrpc__GsDisp, paths: dict[str, int], opts: AcrGrpc__GrpcServerOpts, peer_cert: str) -> str:
    me: Pid[AcrGrpc__GsMsg] = self()
    now = net.acr_monotonic_ns()
    until = al_wrap((now + 2000000000))
    reader: Pid[AcrGrpc__GsReadAck] = spawn((lambda : (monitor(me), gt.tr_watch(tr), acr_grpc__gs_reader_preface(tr, "", me))[-1]), None)
    init = (h2.acr_h2_frame_settings(
        [
            cons(3, acr_grpc__grpcserveropts_max_streams(opts)),
            cons(4, acr_grpc__gs_stream_window()),
            cons(6, 65536)
        ]
    ) + h2.acr_h2_frame_window_update(0, al_wrap((acr_grpc__gs_conn_window() - 65535))))
    st = acr_grpc__make_gsconn(
        tr,
        h2.acr_h2_hpack_new(4096),
        h2.acr_h2_hpack_new(4096),
        {},
        0,
        0,
        None,
        None,
        acr_grpc__gs_conn_window(),
        0,
        65535,
        65535,
        16384,
        None,
        None,
        [init],
        al_len(init),
        dispatch,
        paths,
        opts,
        peer_cert,
        until,
        0,
        now,
        0,
        0,
        0,
        {},
        None,
        gc.gs_flood_new()
    )
    monitor(reader)
    return acr_grpc__gs_loop(st, reader, 0, 0)

# Live connections: coordinator pid to its transport (closed by the manager if the coordinator crashes).
type AcrGrpc__GsConns = dict[Pid[AcrGrpc__GsMsg], h2.H2transport]

# Server manager state: routes, bounds, live connections, and the count of acceptor loops (the h2c
# accept loop or the TLS handshake pool) that have not reported done.
@dataclass(frozen=True)
class AcrGrpc__GsMgr:
    routes_dispatch: AcrGrpc__GsDisp
    routes_paths: dict[str, int]
    opts: AcrGrpc__GrpcServerOpts
    conns: AcrGrpc__GsConns
    loops: int

# Live connections per server.
# local
def acr_grpc__gs_conn_cap() -> int:
    return 256

# Ask every connection coordinator to stop.
# local
# !caps: (!actors !try)
def acr_grpc__gs_stop_conns(ks: list[Pid[AcrGrpc__GsMsg]]) -> bool:
    if (ks is None):
        return True
    else:
        if al_truthy(gt.grpc_send(head(ks), AcrGrpc__GsStop())):
            None
        else:
            sup.exit_actor(head(ks), sym("kill"))
        return acr_grpc__gs_stop_conns(tail(ks))

# Forget a coordinator that went down; one that did not exit normally may not have closed its
# transport, so a helper actor closes it (without blocking the manager on an unresponsive transport).
# local
# !caps: (!io !actors !try)
def acr_grpc__gs_conn_down(conns: AcrGrpc__GsConns, p: Pid[AcrGrpc__GsMsg], reason: str) -> AcrGrpc__GsConns:
    if (not (p in conns)):
        return conns
    else:
        tr = conns.get(p)
        if al_eq(reason, sym("normal")):
            None
        else:
            spawn((lambda : gt.tr_close(tr)), None)
        return map_del(conns, p)

# Drain after stop: refuse late-accepted transports and wait (bounded by deadline-ns) until every
# acceptor loop reported done and every connection is down.
# local
# !caps: (!io !actors !try !e)
def acr_grpc__gs_mgr_drain(m: AcrGrpc__GsMgr, deadline_ns: int) -> bool:
    left = al_wrap((al_wrap((deadline_ns - net.acr_monotonic_ns())) // 1000000))
    done = (
        al_bool(al_num_eq(al_len(acr_grpc__gsmgr_conns(m)), 0)) and
        al_bool((acr_grpc__gsmgr_loops(m) <= 0))
    )
    if (al_truthy(done) or (left <= 0)):
        return done
    else:
        __xar_msg = recv_timeout(left)  # recv-match
        if __xar_msg is None:
            return acr_grpc__gs_mgr_drain(m, deadline_ns)
        else:
            __xar_m = __xar_msg[1]
            if False:
                gt.grpc_send(acceptor, gs.gsacceptacked(deadline, None))
                return acr_grpc__gs_mgr_drain(m, deadline_ns)
            elif False:
                return acr_grpc__gs_mgr_drain(acr_grpc__gsmgr_with_loops(m, al_wrap((acr_grpc__gsmgr_loops(m) - 1))), deadline_ns)
            elif (is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))):
                p = head(tail(__xar_m))
                reason = head(tail(tail(__xar_m)))
                return acr_grpc__gs_mgr_drain(acr_grpc__gsmgr_with_conns(m, acr_grpc__gs_conn_down(acr_grpc__gsmgr_conns(m), p, reason)), deadline_ns)
            else:
                return None

# Admit one handed-off transport: spawn and monitor its coordinator unless the server is at its
# connection cap or the offer already expired; the acceptor closes the transport when not owned.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_mgr_admit(m: AcrGrpc__GsMgr, tr: h2.H2transport, pc: str, acceptor: Pid[gs.Gsacceptack], deadline: int) -> AcrGrpc__GsMgr:
    if ((not (net.acr_monotonic_ns() < deadline)) or
        (al_len(acr_grpc__gsmgr_conns(m)) >= acr_grpc__gs_conn_cap())):
        gt.grpc_send(acceptor, gs.gsacceptacked(deadline, None))
        return m
    else:
        dispatch = acr_grpc__gsmgr_routes_dispatch(m)
        paths = acr_grpc__gsmgr_routes_paths(m)
        opts = acr_grpc__gsmgr_opts(m)
        c: Pid[AcrGrpc__GsMsg] = spawn((lambda : acr_grpc__gs_conn_run(tr, dispatch, paths, opts, pc)), None)
        monitor(c)
        if al_truthy(gt.grpc_send(acceptor, gs.gsacceptacked(deadline, True))):
            None
        elif al_truthy(gt.grpc_send(c, AcrGrpc__GsStop())):
            None
        else:
            sup.exit_actor(c, sym("kill"))
        return acr_grpc__gsmgr_with_conns(m, map_put(acr_grpc__gsmgr_conns(m), c, tr))

# Manager loop: spawns and monitors one coordinator per accepted transport and stops them all on
# GsMgrStop, replying once draining completes.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_mgr_loop(m: AcrGrpc__GsMgr) -> str:
    __xar_msg = recv()  # recv-match
    if False:
        return acr_grpc__gs_mgr_loop(acr_grpc__gs_mgr_admit(m, tr, pc, acceptor, deadline))
    elif False:
        return acr_grpc__gs_mgr_loop(acr_grpc__gsmgr_with_loops(m, al_wrap((acr_grpc__gsmgr_loops(m) - 1))))
    elif (is_pair(__xar_msg) and al_equal(head(__xar_msg), sym("down")) and (is_pair(tail(__xar_msg)) and True and (is_pair(tail(tail(__xar_msg))) and True and (tail(tail(tail(__xar_msg))) is None)))):
        p = head(tail(__xar_msg))
        reason = head(tail(tail(__xar_msg)))
        return acr_grpc__gs_mgr_loop(acr_grpc__gsmgr_with_conns(m, acr_grpc__gs_conn_down(acr_grpc__gsmgr_conns(m), p, reason)))
    elif False:
        acr_grpc__gs_stop_conns(map_keys(acr_grpc__gsmgr_conns(m)))
        ok = acr_grpc__gs_mgr_drain(m, al_wrap((net.acr_monotonic_ns() + al_wrap((al_wrap((acr_grpc__grpcserveropts_handshake_ms(acr_grpc__gsmgr_opts(m)) + 3000)) * 1000000)))))
        gt.grpc_send(reply_to, gs.gsmgrstopped(ok))
        return sym("stopped")
    else:
        return None

# Spawn the server manager actor expecting loops acceptor-loop done reports.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_spawn_mgr(dispatch: AcrGrpc__GsDisp, paths: dict[str, int], opts: AcrGrpc__GrpcServerOpts, loops: int) -> Pid[gs.Gsmgrmsg]:
    return spawn(
        (lambda : acr_grpc__gs_mgr_loop(acr_grpc__make_gsmgr(dispatch, paths, opts, {}, loops))),
        None
    )

# Bind port (0 picks an ephemeral one) and run an h2c server over a dispatch source; nil when the
# port cannot be bound.
# local
# !caps: (!io !actors !e !try)
def acr_grpc__gs_start_h2c(port: int, disp: AcrGrpc__GsDisp, paths: dict[str, int], opts: AcrGrpc__GrpcServerOpts) -> AcrGrpc__GrpcServer | None:
    lr = net.acr_tcp_listen_opt(port)
    if (lr is None):
        return None
    else:
        lfd = head(lr)
        mgr = acr_grpc__gs_spawn_mgr(disp, paths, acr_grpc__gs_norm_opts(opts), 1)
        spawn((lambda : (monitor(mgr), gs.gs_tcp_accept_loop(lfd, mgr))[-1]), None)
        return acr_grpc__make_grpcserver(lfd, tail(lr), mgr)

# Start a cleartext h2c gRPC server dispatching through a statically effect-checked thunk: paths
# names every method the server answers (anything else is UNIMPLEMENTED) and dispatch starts the
# method at path in its handler actor. No dynamic dispatch, whatever capabilities the handlers use.
# !caps: (!io !actors !e !try)
def acr_grpc__grpc_server_start_dispatch_opts(port: int, dispatch: AcrGrpc__GsDispatchOf, paths: dict[str, bool], opts: AcrGrpc__GrpcServerOpts) -> AcrGrpc__GrpcServer | None:
    return acr_grpc__gs_start_h2c(port, acr_grpc__make_gsdisp(dispatch, acr_grpc__grpc_new_routes(), None), acr_grpc__bool_paths_to_modes(paths), opts)

# Start a cleartext h2c gRPC server on port (0 picks an ephemeral port) with explicit bounds.
# !caps: (!io !actors !e !try)
def acr_grpc__grpc_server_start_opts(port: int, routes: AcrGrpc__GrpcRoutesOf, opts: AcrGrpc__GrpcServerOpts) -> AcrGrpc__GrpcServer | None:
    return acr_grpc__gs_start_h2c(port, acr_grpc__make_gsdisp(acr_grpc__gs_no_dispatch, routes, True), acr_grpc__route_paths(routes), opts)

# Start a cleartext h2c gRPC server with default bounds.
# !caps: (!io !actors !e !try)
def acr_grpc__grpc_server_start(port: int, routes: AcrGrpc__GrpcRoutesOf) -> AcrGrpc__GrpcServer | None:
    return acr_grpc__grpc_server_start_opts(port, routes, acr_grpc__grpc_default_server_opts())

# Bind port and run a TLS 1.3 ALPN h2 server over a dispatch source: the options are parsed once and
# one accept loop hands every socket to its own handshake actor. nil on invalid options or bind failure.
# local
# !caps: (!io !fs-ro !actors !e !try)
def acr_grpc__gs_start_tls(port: int, disp: AcrGrpc__GsDisp, paths: dict[str, int], cert_der: str, key: str, topts: dict[str, str], opts: AcrGrpc__GrpcServerOpts) -> AcrGrpc__GrpcServer | None:
    o = acr_grpc__gs_norm_opts(opts)
    tmo = gs.gs_hs_ms_impl(topts, acr_grpc__grpcserveropts_handshake_ms(o))
    cfg = (
        (
            lambda r:
                (al_at(r, 1) if (vecp(r) and al_eq(al_at(r, 0), sym("ok"))) else None)
        )(xa_try((lambda : tls.acr_tls_server_cfg_opts(cert_der, key, map_put(topts, sym("alpn"), "h2")))))
        if (al_truthy(gs.tls_opts_ok_impl(key, cert_der, topts)) and (tmo > 0))
        else None
    )
    if (cfg is None):
        return None
    else:
        lr = net.acr_tcp_listen_opt(port)
        if (lr is None):
            return None
        else:
            lfd = head(lr)
            mgr = acr_grpc__gs_spawn_mgr(disp, paths, o, 1)
            spawn((lambda : (monitor(mgr), gs.gs_tls_accept_loop(lfd, cfg, tmo, mgr, {}))[-1]), None)
            return acr_grpc__make_grpcserver(lfd, tail(lr), mgr)

# Start a TLS 1.3 ALPN h2 gRPC server dispatching through a statically effect-checked thunk: cert-der
# and key (32-byte Ed25519 seed or P-256 scalar per 'key-kind) plus acr-tls-accept-opts options
# ('cipher-pref, 'client-ca-pem, 'require-client-cert for mTLS, 'timeout-ms); ALPN is always "h2".
# !caps: (!io !fs-ro !actors !e !try)
def acr_grpc__grpc_server_start_dispatch_tls_opts(port: int, dispatch: AcrGrpc__GsDispatchOf, paths: dict[str, bool], cert_der: str, key: str, topts: dict[str, str], opts: AcrGrpc__GrpcServerOpts) -> AcrGrpc__GrpcServer | None:
    return acr_grpc__gs_start_tls(port, acr_grpc__make_gsdisp(dispatch, acr_grpc__grpc_new_routes(), None), acr_grpc__bool_paths_to_modes(paths), cert_der, key, topts, opts)

# Start a TLS 1.3 ALPN h2 gRPC server from a route table, with explicit bounds.
# !caps: (!io !fs-ro !actors !e !try)
def acr_grpc__grpc_server_start_tls_opts(port: int, routes: AcrGrpc__GrpcRoutesOf, cert_der: str, key: str, topts: dict[str, str], opts: AcrGrpc__GrpcServerOpts) -> AcrGrpc__GrpcServer | None:
    return acr_grpc__gs_start_tls(port, acr_grpc__make_gsdisp(acr_grpc__gs_no_dispatch, routes, True), acr_grpc__route_paths(routes), cert_der, key, topts, opts)

# Start a TLS 1.3 ALPN h2 gRPC server with default bounds.
# !caps: (!io !fs-ro !actors !e !try)
def acr_grpc__grpc_server_start_tls(port: int, routes: AcrGrpc__GrpcRoutesOf, cert_der: str, key: str, topts: dict[str, str]) -> AcrGrpc__GrpcServer | None:
    return acr_grpc__grpc_server_start_tls_opts(port, routes, cert_der, key, topts, acr_grpc__grpc_default_server_opts())

# Bound port of a running server.
def acr_grpc__grpc_server_port(srv: AcrGrpc__GrpcServer) -> int:
    return acr_grpc__grpcserver_port(srv)

# Stop a server: close the listener, GOAWAY and close every connection, and wait until acceptors and
# connections are gone; t on a timely shutdown. The caller's mailbox is left exactly as it was.
# !caps: (!io !actors)
def acr_grpc__grpc_server_stop(srv: AcrGrpc__GrpcServer) -> bool:
    me: Pid[gs.Gsmgrreply] = self()
    mgr = acr_grpc__grpcserver_mgr(srv)
    net.acr_tcp_close(acr_grpc__grpcserver_lfd(srv))
    monitor(mgr)
    send(mgr, gs.gsmgrstop(me))
    __xar_msg = recv_timeout(30000)  # recv-match
    if __xar_msg is None:
        return None
    else:
        __xar_m = __xar_msg[1]
        if False:
            __xar_msg_2 = recv_timeout(5000)  # recv-match
            if __xar_msg_2 is None:
                None
            else:
                __xar_m_2 = __xar_msg_2[1]
                match __xar_m_2:
                    case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, mgr)):
                        True
            return ok
        elif ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and
            (lambda p: al_equal(p, mgr))(head(tail(__xar_m)))):
            p = head(tail(__xar_m))
            return None
        else:
            return None

# Connect a cleartext h2c gRPC client to host:port; nil on failure.
# !caps: (!io !actors)
def acr_grpc__grpc_connect(host: str, port: int) -> AcrGrpc__GrpcClient | None:
    return gs.grpc_connect_impl(host, port)

# Connect a gRPC client over TLS 1.3 offering only ALPN "h2".
# !caps: (!io !fs-ro !actors !try)
def acr_grpc__grpc_connect_tls(host: str, port: int, sni: str, opts: dict[str, str]) -> AcrGrpc__GrpcClient | None:
    return gs.grpc_connect_tls_impl(host, port, sni, opts)

# Execute a raw gRPC call under one deadline.
# !caps: (!io !actors)
def acr_grpc__grpc_call_raw(c: AcrGrpc__GrpcClient, path: str, body: str, md: dict[str, str], timeout_ms: int) -> AcrGrpc__GrpcStreamResponse:
    return gs.grpc_call_raw_impl(acr_grpc__grpcclient_h2(c), path, body, md, timeout_ms)

# Perform a server-streaming call returning every response message.
# !caps: (!io !actors)
def acr_grpc__grpc_call_stream(c: AcrGrpc__GrpcClient, service: str, method: str, req: str, md: dict[str, str], timeout_ms: int) -> AcrGrpc__GrpcStreamResponse:
    return gs.grpc_call_stream_impl(c, service, method, req, md, timeout_ms)

# Perform a unary call: a successful response must carry exactly one message.
# !caps: (!io !actors)
def acr_grpc__grpc_call(c: AcrGrpc__GrpcClient, service: str, method: str, req: str, md: dict[str, str], timeout_ms: int) -> AcrGrpc__GrpcResponse:
    return gs.grpc_call_impl(c, service, method, req, md, timeout_ms)

# Rotate the client's TLS sending keys; nil on h2c.
# !caps: !actors
def acr_grpc__grpc_rekey(c: AcrGrpc__GrpcClient, request_peer: bool) -> bool:
    return gs.grpc_rekey_impl(c, request_peer)

# Close a client and confirm transport closure.
# !caps: (!io !actors)
def acr_grpc__grpc_close(c: AcrGrpc__GrpcClient) -> bool:
    return gs.grpc_close_impl(c)

# Connect a cleartext h2c multiplexed streaming gRPC client.
# !caps: (!io !actors !try)
def acr_grpc__grpc_stream_connect(host: str, port: int) -> AcrGrpc__GrpcStreamConn | None:
    return gs.grpc_stream_connect(host, port)

# Connect a cleartext h2c multiplexed streaming gRPC client with explicit message size bounds.
# !caps: (!io !actors !try)
def acr_grpc__grpc_stream_connect_opts(host: str, port: int, max_recv: int, max_send: int) -> AcrGrpc__GrpcStreamConn | None:
    return gs.grpc_stream_connect_opts(host, port, max_recv, max_send)

# Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client.
# !caps: (!io !fs-ro !actors !try)
def acr_grpc__grpc_stream_connect_tls(host: str, port: int, sni: str, opts: dict[str, str]) -> AcrGrpc__GrpcStreamConn | None:
    return gs.grpc_stream_connect_tls(host, port, sni, opts)

# Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client with explicit message size bounds.
# !caps: (!io !fs-ro !actors !try)
def acr_grpc__grpc_stream_connect_tls_opts(host: str, port: int, sni: str, opts: dict[str, str], max_recv: int, max_send: int) -> AcrGrpc__GrpcStreamConn | None:
    return gs.grpc_stream_connect_tls_opts(host, port, sni, opts, max_recv, max_send)

# Open a bidirectional streaming RPC on conn.
# !caps: (!io !actors)
def acr_grpc__grpc_open_bidi(conn: AcrGrpc__GrpcStreamConn, service: str, method: str, md: dict[str, str], timeout_ms: int) -> AcrGrpc__GrpcClientStream | None:
    return gs.grpc_open_bidi(conn, service, method, md, timeout_ms)

# Open a client-streaming RPC on conn.
# !caps: (!io !actors)
def acr_grpc__grpc_open_client_stream(conn: AcrGrpc__GrpcStreamConn, service: str, method: str, md: dict[str, str], timeout_ms: int) -> AcrGrpc__GrpcClientStream | None:
    return gs.grpc_open_client_stream(conn, service, method, md, timeout_ms)

# Send one framed payload message on an open client/bidi stream.
# !caps: (!io !actors)
def acr_grpc__grpc_client_send(cs: AcrGrpc__GrpcClientStream, payload: str) -> bool:
    return gs.grpc_client_send(cs, payload)

# Half-close the client send side (END_STREAM) on an open client/bidi stream.
# !caps: (!io !actors)
def acr_grpc__grpc_client_close_send(cs: AcrGrpc__GrpcClientStream) -> bool:
    return gs.grpc_client_close_send(cs)

# Receive the next framed server message (or EOF/error) on an open client/bidi stream.
# !caps: (!io !actors)
def acr_grpc__grpc_client_recv(cs: AcrGrpc__GrpcClientStream) -> AcrGrpc__GrpcRecvItem:
    return gs.grpc_client_recv(cs)

# Receive the next framed server message (or EOF/error) within timeout-ms.
# !caps: (!io !actors)
def acr_grpc__grpc_client_recv_timeout(cs: AcrGrpc__GrpcClientStream, timeout_ms: int) -> AcrGrpc__GrpcRecvItem:
    return gs.grpc_client_recv_timeout(cs, timeout_ms)

# Cancel an active client/bidi stream with HTTP/2 RST_STREAM(CANCEL).
# !caps: !actors
def acr_grpc__grpc_client_cancel(cs: AcrGrpc__GrpcClientStream) -> bool:
    return gs.grpc_client_cancel(cs)

# Await stream completion and return final gRPC status, message, trailers, and any unread messages.
# !caps: (!io !actors)
def acr_grpc__grpc_client_finish(cs: AcrGrpc__GrpcClientStream) -> AcrGrpc__GrpcStreamResponse:
    return gs.grpc_client_finish(cs)

# Rotate TLS sending keys on a streaming client connection.
# !caps: !actors
def acr_grpc__grpc_stream_rekey(conn: AcrGrpc__GrpcStreamConn, request_peer: bool) -> bool:
    return gs.grpc_stream_rekey(conn, request_peer)

# Gracefully close a streaming client connection.
# !caps: (!io !actors !try)
def acr_grpc__grpc_stream_close(conn: AcrGrpc__GrpcStreamConn) -> bool:
    return gs.grpc_stream_close(conn)

