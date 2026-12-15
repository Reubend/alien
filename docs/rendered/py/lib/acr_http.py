# [Alien pure view (python) | 111 fns, 7 structs | 90 effectful]
# effects: spawn=6
from __future__ import annotations
from dataclasses import dataclass
from typing import Annotated, Any
def map_put(m, k, v): return {**m, k: v}
def map_del(m, k): return {kk: vv for kk, vv in m.items() if kk != k}
def cons(a, b): return (a, b)
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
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

# module acr_http

# export: httpreq, httpsendfilereq, httpresp, httpstreamhandle, httpstreamdone, httphandlerout, httpserverhandle, httpstartopts, httpclientresp, tlsgatecmd, acr-http-start, acr-http-listen, acr-http-serve, acr-http-serve-multi, acr-http-stop, acr-http-port, acr-http-response, acr-http-json, acr-http-text, acr-http-stream-start, acr-http-stream-chunk, acr-http-stream-end, acr-http-send-file, acr-http-router, acr-http-router-typed, acr-http-route, acr-http-route-prefix, route, acr-http-request, acr-http-get, acr-http-post, acr-http-pool-start, acr-http-pool-request, acr-http-pool-stats, acr-http-pool-stop, httppoolcmd, httpssession, acr-https-serve, acr-https-serve-opts, acr-https-serve-routes, acr-https-serve-routes-opts, acr-https-fetch-pinned, acr-https-connect-pinned, acr-https-session-request, acr-https-session-close

import acr_net as net

import acr_supervisor as sup

import acr_tls as tls

import acr_http_parse

import acr_http_client as hc

# Commands to a connection's TLS stream gate, the only encrypter of streamed HTTPS records: Claim hands over the
# request's TLSConnection and head for one epoch, Write sends a chunk (or the terminator) of stream sid, Close
# ends the epoch. Claim and Close come only from the connection actor; each command gets one keyed reply.
@dataclass(frozen=True)
class AcrHttp__TlsGateClaim:
    reply_to: Pid[AcrHttp__TlsGateAns]
    epoch: int
    nonce: int
    conn: tls.Tlsconnection
    wire: str
    ka: bool

@dataclass(frozen=True)
class AcrHttp__TlsGateWrite:
    reply_to: Pid[AcrHttp__TlsGateAns]
    sid: int
    nonce: int
    wire: str
    finish: bool

@dataclass(frozen=True)
class AcrHttp__TlsGateClose:
    reply_to: Pid[AcrHttp__TlsGateAns]
    epoch: int
    nonce: int

AcrHttp__TlsGateCmd = AcrHttp__TlsGateClaim | AcrHttp__TlsGateWrite | AcrHttp__TlsGateClose

# Gate replies: 'ok or 'fail for Claim and Write; for Close 'free (no stream, the connection's own state is
# current), 'done (finished: continue with conn) or 'abort (close without another record).
@dataclass(frozen=True)
class AcrHttp__TlsGateReply:
    from_: Pid[AcrHttp__TlsGateCmd]
    key: int
    nonce: int
    outcome: str
    conn: tls.Tlsconnection | None
    ka: bool

AcrHttp__TlsGateAns = AcrHttp__TlsGateReply

# A waited gate reply #(outcome conn ka); outcome is also 'gone (the gate is dead) or 'timeout.
type AcrHttp__GateRes = tuple[str, tls.Tlsconnection | None, bool]

# Mailbox protocol of a per-connection HTTP/HTTPS actor as the reaper sees it: the reaper only monitors and
# kills it, so it never sends a module message through this handle. The marker names that empty protocol and
# closes the reaper alias chain; no value of it is built or sent.
@dataclass(frozen=True)
class AcrHttp__HttpConnUnmodelled:
    pass

AcrHttp__HttpConnMsg = AcrHttp__HttpConnUnmodelled

# Messages accepted by the HTTPS reaper: (list 'accept-fd client-fd), (list 'closed conn-pid), (list 'drained
# acceptor), (list 'drain n reply-to) and (list 'stop reply-to). The accept loop hands over a raw accepted
# socket; its TLS handshake runs inside the per-connection actor the reaper spawns.
type AcrHttp__HttpsReaperMsg = list[str | int | Pid[AcrHttp__HttpConnMsg] | Pid[sup.Supnotice] | sup.Suppid]

# Messages accepted by the plain-HTTP connection reaper: a bare accepted client fd, or one of the
# list commands (list 'accept fd), (list 'closed conn-pid), (list 'drained acceptor), (list 'drain n reply-to)
# and (list 'stop reply-to). Typed senders build those commands with cons so the wire list keeps one
# closed-union element type.
type AcrHttp__HttpReaperMsg = int | list[str | int | Pid[AcrHttp__HttpConnMsg] | Pid[sup.Supnotice] | sup.Suppid]

# The manager transfers idle sockets; callers perform all connect/write/read operations.
@dataclass(frozen=True)
class AcrHttp__HttpPoolCheckout:
    reply_to: Pid[AcrHttp__HttpPoolReply]
    nonce: int
    key: str
    deadline: int

@dataclass(frozen=True)
class AcrHttp__HttpPoolClaim:
    reply_to: Pid[AcrHttp__HttpPoolReply]
    claim_nonce: int

@dataclass(frozen=True)
class AcrHttp__HttpPoolRelease:
    reply_to: Pid[AcrHttp__HttpPoolReply]
    claim_nonce: int

@dataclass(frozen=True)
class AcrHttp__HttpPoolCheckin:
    reply_to: Pid[AcrHttp__HttpPoolReply]
    nonce: int
    key: str
    fd: int | None
    hit: bool
    miss: bool

@dataclass(frozen=True)
class AcrHttp__HttpPoolStats:
    reply_to: Pid[AcrHttp__HttpPoolReply]
    nonce: int

@dataclass(frozen=True)
class AcrHttp__HttpPoolStop:
    reply_to: Pid[AcrHttp__HttpPoolReply]
    nonce: int

AcrHttp__HttpPoolCmd = AcrHttp__HttpPoolCheckout | AcrHttp__HttpPoolClaim | AcrHttp__HttpPoolRelease | AcrHttp__HttpPoolCheckin | AcrHttp__HttpPoolStats | AcrHttp__HttpPoolStop

# Re-export parsed client response record from acr_http_client.
type AcrHttp__HttpClientResp = hc.Httpclientresp

# HTTP/1.1 request record passed to server handlers (HTTPS adds optional :tls-conn and gate bindings).
type AcrHttp__HttpReq = Annotated[dict[_AlSym, Any], "record :body str, :fd i64, :headers httpheaders, :keep-alive bool, :method str, :path str, :query str, \":tls-conn\"?: tls.Tlsconnection, \":tls-epoch\"?: int, \":tls-gate\"?: Pid[AcrHttp__TlsGateCmd], \":tls-owner\"?: Pid[AcrHttp__TlsGateAns], :version str, :write-timeout-ms i64"]

# Minimal request record accepted by acr-http-stream-start (satisfied by HttpReq, extended maps, and bare map).
type AcrHttp__HttpStreamReq = Annotated[dict[Any, Any], "record :fd i64, :keep-alive bool, :method str, \":tls-conn\"?: tls.Tlsconnection, \":tls-epoch\"?: int, \":tls-gate\"?: Pid[AcrHttp__TlsGateCmd], \":tls-owner\"?: Pid[AcrHttp__TlsGateAns], :version str, :write-timeout-ms i64 open"]

# Minimal request record accepted by acr-http-send-file (satisfied by HttpReq and lightweight test maps).
type AcrHttp__HttpSendFileReq = Annotated[dict[Any, Any], "record \":fd\"?: int, \":keep-alive\"?: bool, :method str, \":tls-conn\"?: tls.Tlsconnection, \":write-timeout-ms\"?: int open"]

# Buffered HTTP/1.1 response record built by acr-http-response / acr-http-json / acr-http-text.
type AcrHttp__HttpResp = Annotated[dict[_AlSym, Any], "record :body str, :headers httprespheaders, :status i64"]

# Active chunked/SSE stream handle returned by acr-http-stream-start.
type AcrHttp__HttpStreamHandle = Annotated[dict[_AlSym, Any], "record :fd i64, :keep-alive bool, :no-body bool, :ok bool, :raw bool, :timeout-ms i64, \":tls-fd\"?: int, \":tls-gate\"?: Pid[AcrHttp__TlsGateCmd], \":tls-sid\"?: int, \":tls-starter\"?: Pid[AcrHttp__TlsGateAns]"]

# Stream completion marker returned by acr-http-stream-end and zero-copy acr-http-send-file.
type AcrHttp__HttpStreamDone = Annotated[dict[_AlSym, Any], "record :keep-alive bool, :ok bool, :streamed bool"]

# Handler return union: either a buffered HttpResp or an HttpStreamDone completion marker.
type AcrHttp__HttpHandlerOut = AcrHttp__HttpResp | AcrHttp__HttpStreamDone

# Running HTTP/HTTPS server handle returned by acr-http-start and acr-https-serve*.
type AcrHttp__HttpServerHandle = Annotated[dict[_AlSym, Any], "record \":acceptors\"?: int, :lfd i64, \":listeners\"?: list[int], :port i64, :reaper (or (pid httpreapermsg) (pid httpsreapermsg)), :sup (pid sup/supctl)"]

# Optional server startup configuration record accepted by acr-http-start and acr-https-serve-opts.
type AcrHttp__HttpStartOpts = Annotated[dict[Any, Any], "record \":accept-poll-ms\"?: int, \":acceptors\"?: int, \":handshake-timeout-ms\"?: int, \":max-body-bytes\"?: int, \":max-header-bytes\"?: int, \":max-keep-alive-requests\"?: int, \":read-timeout-ms\"?: int, \":reuseport\"?: bool, \":tls-session-tickets\"?: bool, \":write-timeout-ms\"?: int open"]

# Replies are correlated with the pool PID so independent pools can share a caller mailbox.
@dataclass(frozen=True)
class AcrHttp__HttpPoolSocket:
    from_: Pid[AcrHttp__HttpPoolCmd]
    nonce: int
    claim_nonce: int
    fd: int | None

@dataclass(frozen=True)
class AcrHttp__HttpPoolReturned:
    from_: Pid[AcrHttp__HttpPoolCmd]
    nonce: int

@dataclass(frozen=True)
class AcrHttp__HttpPoolCounts:
    from_: Pid[AcrHttp__HttpPoolCmd]
    nonce: int
    counts: dict[str, int]

@dataclass(frozen=True)
class AcrHttp__HttpPoolStopped:
    from_: Pid[AcrHttp__HttpPoolCmd]
    nonce: int

AcrHttp__HttpPoolReply = AcrHttp__HttpPoolSocket | AcrHttp__HttpPoolReturned | AcrHttp__HttpPoolCounts | AcrHttp__HttpPoolStopped

# Persistent keep-alive pinned HTTPS client session (thread latest returned value per request).
@dataclass(frozen=True)
class AcrHttp__HttpsSession:
    conn: tls.Tlsconnection
    host: str
    port: int
    buf: str

# Extract the underlying raw TCP file descriptor from an opaque TLSConnection without touching acr_tls.
# The pattern lists every TLSConnection field (fd first, then keys, sequences, traffic secrets, KeyUpdate flag).
# local
def acr_http__tls_conn_fd(conn: tls.Tlsconnection) -> int:
    __xar_m = conn
    if False:
        return fd
    else:
        return None

# Builds an HTTP response record with :status, :headers, and :body fields.
def acr_http__acr_http_response(status: int, headers: Httprespheaders | None, body: str) -> AcrHttp__HttpResp:
    return {
        sym(":status"): status,
        sym(":headers"): ({} if (headers is None) else headers),
        sym(":body"): (body if stringp(body) else "")
    }

# Builds a JSON HTTP response with Content-Type: application/json; charset=utf-8.
def acr_http__acr_http_json(status: int, body: str) -> AcrHttp__HttpResp:
    return acr_http__acr_http_response(status, {"content-type": "application/json; charset=utf-8"}, body)

# Builds a plain-text HTTP response with Content-Type: text/plain; charset=utf-8.
def acr_http__acr_http_text(status: int, body: str) -> AcrHttp__HttpResp:
    return acr_http__acr_http_response(status, {"content-type": "text/plain; charset=utf-8"}, body)

# Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_read) fd max-bytes timeout-ms).
# local
# !caps: !io
def acr_http____acr_rt_tcp_read(fd: int, max_bytes: int, timeout_ms: int) -> str | None:
    _t = sys_time_ns()
    if (al_num_eq(_t, 0) or (fd < 0) or (max_bytes < 0) or (timeout_ms < -1)):
        return None
    else:
        return ""

# Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_write) fd data timeout-ms).
# local
# !caps: !io
def acr_http____acr_rt_tcp_write(fd: int, data: str, timeout_ms: int) -> int | None:
    _t = sys_time_ns()
    if (al_num_eq(_t, 0) or (fd < 0) or (not stringp(data)) or (timeout_ms < -1)):
        return None
    else:
        return 0

# Writes an already framed response, checking that no partial write is reported as success.
# local
# !caps: !io
def acr_http__write_http_wire(fd: int, wire: str, timeout_ms: int) -> bool:
    __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, wire, timeout_ms)
    if (__xar_t18_tmp697 is None):
        return None
    else:
        nw = __xar_t18_tmp697
        return al_bool(al_num_eq(nw, al_len(wire)))

# Serializes and writes a complete non-chunked HTTP/1.1 response from pre-extracted fields.
# local
# !caps: !io
def acr_http__write_http_response_parts(fd: int, status: int, hdrs: Httprespheaders, body: str, keep_alive: bool, timeout_ms: int, head_p: bool) -> bool:
    return acr_http__write_http_wire(fd, format_http_response_parts(status, hdrs, body, keep_alive, head_p), timeout_ms)

# Serializes and writes a complete non-chunked HTTP/1.1 response to fd in a single write.
# local
# !caps: !io
def acr_http__write_http_response(fd: int, resp: AcrHttp__HttpResp, keep_alive: bool, timeout_ms: int, head_p: bool) -> bool:
    __xar_t18_tmp697 = resp
    __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
    __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":status")) if al_truthy(__xar_t18_tmp698) else None)
    __xar_t18_tmp700 = (
        ((sym(":status") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
        if al_truthy(__xar_t18_tmp698)
        else None
    )
    __xar_t18_tmp701 = (__xar_t18_tmp700 if al_truthy(__xar_t18_tmp698) else None)
    __xar_t18_tmp702 = ((__xar_t18_tmp697).get(sym(":headers")) if al_truthy(__xar_t18_tmp701) else None)
    __xar_t18_tmp703 = (
        ((sym(":headers") in __xar_t18_tmp697) if (__xar_t18_tmp702 is None) else True)
        if al_truthy(__xar_t18_tmp701)
        else None
    )
    __xar_t18_tmp704 = (__xar_t18_tmp703 if al_truthy(__xar_t18_tmp701) else None)
    __xar_t18_tmp705 = ((__xar_t18_tmp697).get(sym(":body")) if al_truthy(__xar_t18_tmp704) else None)
    __xar_t18_tmp706 = (
        ((sym(":body") in __xar_t18_tmp697) if (__xar_t18_tmp705 is None) else True)
        if al_truthy(__xar_t18_tmp704)
        else None
    )
    if (al_truthy(__xar_t18_tmp704) and al_truthy(__xar_t18_tmp706)):
        status = __xar_t18_tmp699
        hdrs = __xar_t18_tmp702
        body = __xar_t18_tmp705
        return acr_http__write_http_response_parts(fd, status, hdrs, body, keep_alive, timeout_ms, head_p)
    else:
        return raise_err("Match failure")

# Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3 from pre-extracted fields.
# local
# !caps: !io
def acr_http__tls_write_http_response_parts(conn: tls.Tlsconnection, status: int, hdrs: Httprespheaders, body: str, keep_alive: bool, head_p: bool) -> tls.Tlsconnection | None:
    wire = format_http_response_parts(status, hdrs, body, keep_alive, head_p)
    return tls.acr_tls_write(conn, wire)

# Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3, returning updated TLSConnection or nil.
# local
# !caps: !io
def acr_http__tls_write_http_response(conn: tls.Tlsconnection, resp: AcrHttp__HttpResp, keep_alive: bool, head_p: bool) -> tls.Tlsconnection | None:
    __xar_t18_tmp697 = resp
    __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
    __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":status")) if al_truthy(__xar_t18_tmp698) else None)
    __xar_t18_tmp700 = (
        ((sym(":status") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
        if al_truthy(__xar_t18_tmp698)
        else None
    )
    __xar_t18_tmp701 = (__xar_t18_tmp700 if al_truthy(__xar_t18_tmp698) else None)
    __xar_t18_tmp702 = ((__xar_t18_tmp697).get(sym(":headers")) if al_truthy(__xar_t18_tmp701) else None)
    __xar_t18_tmp703 = (
        ((sym(":headers") in __xar_t18_tmp697) if (__xar_t18_tmp702 is None) else True)
        if al_truthy(__xar_t18_tmp701)
        else None
    )
    __xar_t18_tmp704 = (__xar_t18_tmp703 if al_truthy(__xar_t18_tmp701) else None)
    __xar_t18_tmp705 = ((__xar_t18_tmp697).get(sym(":body")) if al_truthy(__xar_t18_tmp704) else None)
    __xar_t18_tmp706 = (
        ((sym(":body") in __xar_t18_tmp697) if (__xar_t18_tmp705 is None) else True)
        if al_truthy(__xar_t18_tmp704)
        else None
    )
    if (al_truthy(__xar_t18_tmp704) and al_truthy(__xar_t18_tmp706)):
        status = __xar_t18_tmp699
        hdrs = __xar_t18_tmp702
        body = __xar_t18_tmp705
        return acr_http__tls_write_http_response_parts(conn, status, hdrs, body, keep_alive, head_p)
    else:
        return raise_err("Match failure")

# Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p): whether a
# local pid names a live actor, with no monitor, spawn or allocation. Calls (self) so stock -O2 leaf inlining
# never eliminates the direct call site.
# local
# !caps: !actors
def acr_http____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Connection-scoped TLS stream gate. Holding the stream's TLSConnection here, not as a marker in the handler's
# mailbox, means no drain (recv, recv-timeout, wildcard recv-match) or ALIEN_ACR_MAX_MBOX can hide a hand-off:
# one Claim per epoch, and Close tells the connection actor whether its own state is still current.
# st: 'idle, 'open (streaming), 'done (conn kept for Close) or 'dead; used: some stream was ever granted.
# local
# !caps: (!io !actors)
def acr_http__tls_gate_loop(owner: Pid[AcrHttp__TlsGateAns], epoch: int, st: str, conn: tls.Tlsconnection | None, ka: bool, used: bool) -> str:
    me: Pid[AcrHttp__TlsGateCmd] = self()
    if (not al_truthy(acr_http____acr_rt_pid_alive(owner))):
        return acr_http__tls_gate_owner_down(me, used)
    else:
        __xar_msg = recv()  # recv-match
        match __xar_msg:
            case AcrHttp__TlsGateClaim(r, e, n, c, wire, k):
                if (al_eq(st, sym("idle")) and al_num_eq(e, epoch) and al_equal(r, owner)):
                    c2 = tls.acr_tls_write(c, wire)
                    send(r, AcrHttp__TlsGateReply(me, e, n, (sym("fail") if (c2 is None) else sym("ok")), None, None))
                    return acr_http__tls_gate_loop(owner, epoch, (sym("dead") if (c2 is None) else sym("open")), c2, k, True)
                else:
                    send(r, AcrHttp__TlsGateReply(me, e, n, sym("fail"), None, None))
                    return acr_http__tls_gate_loop(owner, epoch, st, conn, ka, used)
            case AcrHttp__TlsGateWrite(r, sid, n, wire, fin):
                if (al_eq(st, sym("open")) and al_num_eq(sid, epoch) and (not (conn is None))):
                    c2 = (conn if al_num_eq(al_len(wire), 0) else tls.acr_tls_write(conn, wire))
                    send(r, AcrHttp__TlsGateReply(me, sid, n, (sym("fail") if (c2 is None) else sym("ok")), None, None))
                    return acr_http__tls_gate_loop(owner, epoch, (sym("dead") if (c2 is None) else (sym("done") if al_truthy(fin) else sym("open"))), c2, ka, used)
                else:
                    send(r, AcrHttp__TlsGateReply(me, sid, n, sym("fail"), None, None))
                    return acr_http__tls_gate_loop(owner, epoch, st, conn, ka, used)
            case AcrHttp__TlsGateClose(r, e, n):
                if (not (al_equal(r, owner) and al_num_eq(e, epoch))):
                    send(r, AcrHttp__TlsGateReply(me, e, n, sym("abort"), None, None))
                    return acr_http__tls_gate_loop(owner, epoch, st, conn, ka, used)
                elif al_eq(st, sym("idle")):
                    send(r, AcrHttp__TlsGateReply(me, e, n, sym("free"), None, None))
                    return acr_http__tls_gate_loop(owner, al_wrap((epoch + 1)), sym("idle"), None, None, used)
                elif al_eq(st, sym("done")):
                    send(r, AcrHttp__TlsGateReply(me, e, n, sym("done"), conn, ka))
                    return acr_http__tls_gate_loop(owner, al_wrap((epoch + 1)), sym("idle"), None, None, used)
                else:
                    send(r, AcrHttp__TlsGateReply(me, e, n, sym("abort"), None, None))
                    return acr_http__tls_gate_loop(owner, epoch, sym("dead"), None, None, used)
            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, owner)):
                return acr_http__tls_gate_owner_down(me, used)
            case _:
                return acr_http__tls_gate_loop(owner, epoch, st, conn, ka, used)

# The gate's connection actor exited: a gate that never streamed exits at once (no producer can hold one of
# its handles); one that streamed lingers 500 ms first.
# local
# !caps: (!io !actors)
def acr_http__tls_gate_owner_down(me: Pid[AcrHttp__TlsGateCmd], used: bool) -> str:
    if al_truthy(used):
        return acr_http__tls_gate_linger(me, al_wrap((sys_time_ns() + 500000000)))
    else:
        return sym("owner-down")

# Linger until deadline-ns, failing every command (queued ones first) so a late producer returns at once; the
# deadline is checked before each receive, so continuous producer traffic cannot extend it. Later callers find
# the gate dead through the runtime's liveness check.
# local
# !caps: (!io !actors)
def acr_http__tls_gate_linger(me: Pid[AcrHttp__TlsGateCmd], deadline_ns: int) -> str:
    left_ms = al_wrap((al_wrap((deadline_ns - sys_time_ns())) // 1000000))
    if (left_ms <= 0):
        return sym("owner-down")
    else:
        __xar_msg = recv_timeout(left_ms)  # recv-match
        if __xar_msg is None:
            return sym("owner-down")
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrHttp__TlsGateWrite(r, sid, n, _w, _f):
                    send(r, AcrHttp__TlsGateReply(me, sid, n, sym("fail"), None, None))
                    return acr_http__tls_gate_linger(me, deadline_ns)
                case AcrHttp__TlsGateClaim(r, e, n, _c, _w, _k):
                    send(r, AcrHttp__TlsGateReply(me, e, n, sym("fail"), None, None))
                    return acr_http__tls_gate_linger(me, deadline_ns)
                case AcrHttp__TlsGateClose(r, e, n):
                    send(r, AcrHttp__TlsGateReply(me, e, n, sym("abort"), None, None))
                    return acr_http__tls_gate_linger(me, deadline_ns)
                case _:
                    return acr_http__tls_gate_linger(me, deadline_ns)

# Spawn the gate for connection actor owner; it exits with owner (after the grace period if it streamed).
# local
# !caps: (!io !actors)
def acr_http__tls_gate_spawn(owner: Pid[AcrHttp__TlsGateAns]) -> Pid[AcrHttp__TlsGateCmd]:
    return spawn(
        (lambda : (monitor(owner), acr_http__tls_gate_loop(owner, 1, sym("idle"), None, None, None))[-1]),
        None
    )

# Build a GateRes; the typed signature carries the tuple type out of recv-match clauses.
# local
def acr_http__gate_res(outcome: str, conn: tls.Tlsconnection | None, ka: bool) -> AcrHttp__GateRes:
    return [outcome, conn, ka]

# Wait for the gate's reply to (key, nonce) without monitoring it: after each silent slice (doubling to 1 s) ask
# the runtime whether the gate still lives. Returns the reply, 'gone (gate dead) or 'timeout at deadline-ns.
# local
# !caps: (!io !actors)
def acr_http__tls_gate_await(gate: Pid[AcrHttp__TlsGateCmd], key: int, nonce: int, slice_ms: int, deadline_ns: int) -> AcrHttp__GateRes:
    left_ms = al_wrap((al_wrap((deadline_ns - sys_time_ns())) // 1000000))
    last = al_bool((left_ms <= slice_ms))
    wait_ms = (slice_ms if (not al_truthy(last)) else (left_ms if (left_ms > 0) else 0))
    res: AcrHttp__GateRes = (
        lambda __xar_msg:
            (
                acr_http__gate_res((sym("timeout") if al_truthy(last) else sym("slow")), None, None)
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda from_, k, n, outcome, conn, ka: acr_http__gate_res(outcome, conn, ka))(__xar_m.from_, __xar_m.key, __xar_m.nonce, __xar_m.outcome, __xar_m.conn, __xar_m.ka)
                            if (isinstance(__xar_m, AcrHttp__TlsGateReply) and (lambda from_, k, n, outcome, conn, ka: (al_equal(from_, gate) and al_num_eq(k, key) and al_num_eq(n, nonce)))(__xar_m.from_, __xar_m.key, __xar_m.nonce, __xar_m.outcome, __xar_m.conn, __xar_m.ka))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(wait_ms))
    if (not al_eq(al_at(res, 0), sym("slow"))):
        return res
    elif al_truthy(acr_http____acr_rt_pid_alive(gate)):
        return acr_http__tls_gate_await(gate, key, nonce, (al_wrap((slice_ms * 2)) if (slice_ms < 500) else 1000), deadline_ns)
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return acr_http__gate_res(sym("gone"), None, None)
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrHttp__TlsGateReply(from_, k, n, outcome, conn, ka) if (al_equal(from_, gate) and al_num_eq(k, key) and al_num_eq(n, nonce)):
                    return acr_http__gate_res(outcome, conn, ka)

# Send cmd, keyed by key and nonce, to gate and wait up to wait-ms (1 ms to one day) for its reply; a gate that
# already exited answers 'gone at once. A timeout aborts the connection by closing raw-fd, which fails any
# blocked gate write at once, then collects that late reply.
# local
# !caps: (!io !actors)
def acr_http__tls_gate_request(gate: Pid[AcrHttp__TlsGateCmd], cmd: AcrHttp__TlsGateCmd, key: int, nonce: int, wait_ms: int, raw_fd: int) -> AcrHttp__GateRes:
    if (not al_truthy(acr_http____acr_rt_pid_alive(gate))):
        return acr_http__gate_res(sym("gone"), None, None)
    else:
        ms = (86400000 if (wait_ms > 86400000) else (1 if (wait_ms < 1) else wait_ms))
        _s = send(gate, cmd)
        res = acr_http__tls_gate_await(gate, key, nonce, 1, al_wrap((sys_time_ns() + al_wrap((ms * 1000000)))))
        if al_eq(al_at(res, 0), sym("timeout")):
            net.acr_tcp_close(raw_fd)
            acr_http__tls_gate_await(gate, key, nonce, 1, al_wrap((sys_time_ns() + 1000000000)))
            return res
        else:
            return res

# Write one chunk (finish nil) or the terminator (finish t) of HTTPS stream st through its gate, from the
# connection actor or any other actor, returning whether the gate encrypted and sent it.
# local
# !caps: (!io !actors)
def acr_http__tls_gate_call(st: AcrHttp__HttpStreamHandle, wire: str, finish: bool) -> bool:
    __xar_t18_tmp697 = st
    __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
    __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":tls-gate")) if al_truthy(__xar_t18_tmp698) else None)
    __xar_t18_tmp700 = (
        ((sym(":tls-gate") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
        if al_truthy(__xar_t18_tmp698)
        else None
    )
    __xar_t18_tmp701 = (__xar_t18_tmp700 if al_truthy(__xar_t18_tmp698) else None)
    __xar_t18_tmp702 = ((__xar_t18_tmp697).get(sym(":tls-sid")) if al_truthy(__xar_t18_tmp701) else None)
    __xar_t18_tmp703 = (
        ((sym(":tls-sid") in __xar_t18_tmp697) if (__xar_t18_tmp702 is None) else True)
        if al_truthy(__xar_t18_tmp701)
        else None
    )
    __xar_t18_tmp704 = (__xar_t18_tmp703 if al_truthy(__xar_t18_tmp701) else None)
    __xar_t18_tmp705 = ((__xar_t18_tmp697).get(sym(":tls-fd")) if al_truthy(__xar_t18_tmp704) else None)
    __xar_t18_tmp706 = (
        ((sym(":tls-fd") in __xar_t18_tmp697) if (__xar_t18_tmp705 is None) else True)
        if al_truthy(__xar_t18_tmp704)
        else None
    )
    __xar_t18_tmp707 = (__xar_t18_tmp706 if al_truthy(__xar_t18_tmp704) else None)
    __xar_t18_tmp708 = ((__xar_t18_tmp697).get(sym(":timeout-ms")) if al_truthy(__xar_t18_tmp707) else None)
    __xar_t18_tmp709 = (
        ((sym(":timeout-ms") in __xar_t18_tmp697) if (__xar_t18_tmp708 is None) else True)
        if al_truthy(__xar_t18_tmp707)
        else None
    )
    if (al_truthy(__xar_t18_tmp707) and al_truthy(__xar_t18_tmp709)):
        gate = __xar_t18_tmp699
        sid = __xar_t18_tmp702
        raw_fd = __xar_t18_tmp705
        tmo = __xar_t18_tmp708
        me: Pid[AcrHttp__TlsGateAns] = self()
        nonce = sys_time_ns()
        res = acr_http__tls_gate_request(gate, AcrHttp__TlsGateWrite(me, sid, nonce, wire, finish), sid, nonce, (tmo if (tmo > 0) else 15000), raw_fd)
        return al_eq(al_at(res, 0), sym("ok"))
    else:
        return None

# Start a chunked/SSE response, or a header-only response when the method or status forbids a body.
# Handler framing fields are replaced; an informational status never keeps the connection alive. Over HTTPS
# only the connection actor may start, with the unmodified current request record (anything else is refused
# without writing); its TLS gate grants one stream per request, whose handle any actor may write and end.
# RFC 9112 Section 6.1: an HTTP/1.0 request never gets Transfer-Encoding, so its body streams raw and the
# connection closes to delimit it (:raw), while HTTP/1.1 keeps chunked framing.
# !caps: (!io !actors)
def acr_http__acr_http_stream_start[K, U](rq: AcrHttp__HttpStreamReq, status0: int, headers: dict[K, U] | None) -> AcrHttp__HttpStreamHandle:
    __xar_t18_tmp697 = rq
    __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
    __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":fd")) if al_truthy(__xar_t18_tmp698) else None)
    __xar_t18_tmp700 = (
        ((sym(":fd") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
        if al_truthy(__xar_t18_tmp698)
        else None
    )
    __xar_t18_tmp701 = (__xar_t18_tmp700 if al_truthy(__xar_t18_tmp698) else None)
    __xar_t18_tmp702 = ((__xar_t18_tmp697).get(sym(":method")) if al_truthy(__xar_t18_tmp701) else None)
    __xar_t18_tmp703 = (
        ((sym(":method") in __xar_t18_tmp697) if (__xar_t18_tmp702 is None) else True)
        if al_truthy(__xar_t18_tmp701)
        else None
    )
    __xar_t18_tmp704 = (__xar_t18_tmp703 if al_truthy(__xar_t18_tmp701) else None)
    __xar_t18_tmp705 = ((__xar_t18_tmp697).get(sym(":version")) if al_truthy(__xar_t18_tmp704) else None)
    __xar_t18_tmp706 = (
        ((sym(":version") in __xar_t18_tmp697) if (__xar_t18_tmp705 is None) else True)
        if al_truthy(__xar_t18_tmp704)
        else None
    )
    __xar_t18_tmp707 = (__xar_t18_tmp706 if al_truthy(__xar_t18_tmp704) else None)
    __xar_t18_tmp708 = ((__xar_t18_tmp697).get(sym(":keep-alive")) if al_truthy(__xar_t18_tmp707) else None)
    __xar_t18_tmp709 = (
        ((sym(":keep-alive") in __xar_t18_tmp697) if (__xar_t18_tmp708 is None) else True)
        if al_truthy(__xar_t18_tmp707)
        else None
    )
    __xar_t18_tmp710 = (__xar_t18_tmp709 if al_truthy(__xar_t18_tmp707) else None)
    __xar_t18_tmp711 = ((__xar_t18_tmp697).get(sym(":write-timeout-ms")) if al_truthy(__xar_t18_tmp710) else None)
    __xar_t18_tmp712 = (
        ((sym(":write-timeout-ms") in __xar_t18_tmp697) if (__xar_t18_tmp711 is None) else True)
        if al_truthy(__xar_t18_tmp710)
        else None
    )
    if (al_truthy(__xar_t18_tmp710) and al_truthy(__xar_t18_tmp712)):
        fd = __xar_t18_tmp699
        method = __xar_t18_tmp702
        version = __xar_t18_tmp705
        req_ka = __xar_t18_tmp708
        tmo = __xar_t18_tmp711
        status = valid_http_status(status0)
        no_body = al_or(status_no_body_p(status), lambda: al_equal(method, "HEAD"))
        raw = (al_bool((not al_truthy(no_body))) and al_equal(version, "HTTP/1.0"))
        ka = (None if al_truthy(status_interim_p(status)) else req_ka)
        hdrs = ({} if (headers is None) else headers)
        ka_eff = (
            (al_bool((not al_truthy(raw))) and al_bool((not al_truthy(headers_closes_conn_p(hdrs)))))
            if al_truthy(ka)
            else None
        )
        wire = stream_head_wire(status, hdrs, no_body, raw, ka_eff)
        __xar_t18_tmp697_2 = rq
        __xar_t18_tmp698_2 = (isinstance(__xar_t18_tmp697_2, dict))
        __xar_t18_tmp699_2 = ((__xar_t18_tmp697_2).get(sym(":tls-conn")) if al_truthy(__xar_t18_tmp698_2) else None)
        __xar_t18_tmp700_2 = (
            ((sym(":tls-conn") in __xar_t18_tmp697_2) if (__xar_t18_tmp699_2 is None) else True)
            if al_truthy(__xar_t18_tmp698_2)
            else None
        )
        __xar_t18_tmp701_2 = (__xar_t18_tmp700_2 if al_truthy(__xar_t18_tmp698_2) else None)
        __xar_t18_tmp702_2 = ((__xar_t18_tmp697_2).get(sym(":tls-owner")) if al_truthy(__xar_t18_tmp701_2) else None)
        __xar_t18_tmp703_2 = (
            ((sym(":tls-owner") in __xar_t18_tmp697_2) if (__xar_t18_tmp702_2 is None) else True)
            if al_truthy(__xar_t18_tmp701_2)
            else None
        )
        __xar_t18_tmp704_2 = (__xar_t18_tmp703_2 if al_truthy(__xar_t18_tmp701_2) else None)
        __xar_t18_tmp705_2 = ((__xar_t18_tmp697_2).get(sym(":tls-gate")) if al_truthy(__xar_t18_tmp704_2) else None)
        __xar_t18_tmp706_2 = (
            ((sym(":tls-gate") in __xar_t18_tmp697_2) if (__xar_t18_tmp705_2 is None) else True)
            if al_truthy(__xar_t18_tmp704_2)
            else None
        )
        __xar_t18_tmp707_2 = (__xar_t18_tmp706_2 if al_truthy(__xar_t18_tmp704_2) else None)
        __xar_t18_tmp708_2 = ((__xar_t18_tmp697_2).get(sym(":tls-epoch")) if al_truthy(__xar_t18_tmp707_2) else None)
        __xar_t18_tmp709_2 = (
            ((sym(":tls-epoch") in __xar_t18_tmp697_2) if (__xar_t18_tmp708_2 is None) else True)
            if al_truthy(__xar_t18_tmp707_2)
            else None
        )
        if (al_truthy(__xar_t18_tmp707_2) and al_truthy(__xar_t18_tmp709_2)):
            tls_conn = __xar_t18_tmp699_2
            owner = __xar_t18_tmp702_2
            gate = __xar_t18_tmp705_2
            epoch = __xar_t18_tmp708_2
            me: Pid[AcrHttp__TlsGateAns] = self()
            if al_equal(me, owner):
                raw_fd = acr_http__tls_conn_fd(tls_conn)
                nonce = sys_time_ns()
                res = acr_http__tls_gate_request(gate, AcrHttp__TlsGateClaim(me, epoch, nonce, tls_conn, wire, ka_eff), epoch, nonce, (tmo if (tmo > 0) else 15000), raw_fd)
                return {
                    sym(":fd"): fd,
                    sym(":keep-alive"): ka_eff,
                    sym(":timeout-ms"): tmo,
                    sym(":ok"): al_eq(al_at(res, 0), sym("ok")),
                    sym(":no-body"): no_body,
                    sym(":raw"): raw,
                    sym(":tls-gate"): gate,
                    sym(":tls-sid"): epoch,
                    sym(":tls-fd"): raw_fd,
                    sym(":tls-starter"): me
                }
            else:
                return {
                    sym(":fd"): fd,
                    sym(":keep-alive"): None,
                    sym(":timeout-ms"): tmo,
                    sym(":ok"): None,
                    sym(":no-body"): no_body,
                    sym(":raw"): None
                }
        else:
            __xar_t18_tmp698_3 = (isinstance(__xar_t18_tmp697_2, dict))
            __xar_t18_tmp699_3 = ((__xar_t18_tmp697_2).get(sym(":tls-conn")) if al_truthy(__xar_t18_tmp698_3) else None)
            __xar_t18_tmp700_3 = (
                ((sym(":tls-conn") in __xar_t18_tmp697_2) if (__xar_t18_tmp699_3 is None) else True)
                if al_truthy(__xar_t18_tmp698_3)
                else None
            )
            if (al_truthy(__xar_t18_tmp698_3) and al_truthy(__xar_t18_tmp700_3)):
                return {
                    sym(":fd"): fd,
                    sym(":keep-alive"): None,
                    sym(":timeout-ms"): tmo,
                    sym(":ok"): None,
                    sym(":no-body"): no_body,
                    sym(":raw"): None
                }
            else:
                ok = (
                    lambda __xar_t18_tmp697_3:
                        (
                            None
                            if (__xar_t18_tmp697_3 is None)
                            else (lambda nw: al_bool(al_num_eq(nw, al_len(wire))))(__xar_t18_tmp697_3)
                        )
                )(net.acr_tcp_write_opt(fd, wire, tmo))
                return {
                    sym(":fd"): fd,
                    sym(":keep-alive"): ka_eff,
                    sym(":timeout-ms"): tmo,
                    sym(":ok"): ok,
                    sym(":no-body"): no_body,
                    sym(":raw"): raw
                }
    else:
        return raise_err("Match failure")

# Writes one HTTP/1.1 chunked transfer-encoding frame (raw bytes for an HTTP/1.0 :raw stream) to stream
# handle st (HTTP or HTTPS), returning t on success.
# !caps: (!io !actors)
def acr_http__acr_http_stream_chunk(st: AcrHttp__HttpStreamHandle, data: str) -> bool:
    __xar_t18_tmp697 = st
    __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
    __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":ok")) if al_truthy(__xar_t18_tmp698) else None)
    __xar_t18_tmp700 = (
        ((sym(":ok") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
        if al_truthy(__xar_t18_tmp698)
        else None
    )
    __xar_t18_tmp701 = (__xar_t18_tmp700 if al_truthy(__xar_t18_tmp698) else None)
    __xar_t18_tmp702 = ((__xar_t18_tmp697).get(sym(":no-body")) if al_truthy(__xar_t18_tmp701) else None)
    __xar_t18_tmp703 = (
        ((sym(":no-body") in __xar_t18_tmp697) if (__xar_t18_tmp702 is None) else True)
        if al_truthy(__xar_t18_tmp701)
        else None
    )
    __xar_t18_tmp704 = (__xar_t18_tmp703 if al_truthy(__xar_t18_tmp701) else None)
    __xar_t18_tmp705 = ((__xar_t18_tmp697).get(sym(":fd")) if al_truthy(__xar_t18_tmp704) else None)
    __xar_t18_tmp706 = (
        ((sym(":fd") in __xar_t18_tmp697) if (__xar_t18_tmp705 is None) else True)
        if al_truthy(__xar_t18_tmp704)
        else None
    )
    __xar_t18_tmp707 = (__xar_t18_tmp706 if al_truthy(__xar_t18_tmp704) else None)
    __xar_t18_tmp708 = ((__xar_t18_tmp697).get(sym(":timeout-ms")) if al_truthy(__xar_t18_tmp707) else None)
    __xar_t18_tmp709 = (
        ((sym(":timeout-ms") in __xar_t18_tmp697) if (__xar_t18_tmp708 is None) else True)
        if al_truthy(__xar_t18_tmp707)
        else None
    )
    __xar_t18_tmp710 = (__xar_t18_tmp709 if al_truthy(__xar_t18_tmp707) else None)
    __xar_t18_tmp711 = ((__xar_t18_tmp697).get(sym(":raw")) if al_truthy(__xar_t18_tmp710) else None)
    __xar_t18_tmp712 = (
        ((sym(":raw") in __xar_t18_tmp697) if (__xar_t18_tmp711 is None) else True)
        if al_truthy(__xar_t18_tmp710)
        else None
    )
    __xar_t18_tmp713 = (__xar_t18_tmp712 if al_truthy(__xar_t18_tmp710) else None)
    __xar_t18_tmp714 = ((__xar_t18_tmp697).get(sym(":tls-gate")) if al_truthy(__xar_t18_tmp713) else None)
    __xar_t18_tmp715 = (
        ((sym(":tls-gate") in __xar_t18_tmp697) if (__xar_t18_tmp714 is None) else True)
        if al_truthy(__xar_t18_tmp713)
        else None
    )
    if al_truthy(__xar_t18_tmp713):
        ok = __xar_t18_tmp699
        no_body = __xar_t18_tmp702
        fd = __xar_t18_tmp705
        tmo = __xar_t18_tmp708
        raw = __xar_t18_tmp711
        gate = __xar_t18_tmp714
        if (not al_truthy(ok)):
            return None
        elif (al_truthy(no_body) or al_num_eq(al_len(data), 0)):
            return True
        else:
            frame = (data if al_truthy(raw) else (int_to_hex(al_len(data)) + "\r\n" + data + "\r\n"))
            __xar_t18_tmp697_2 = gate
            if (__xar_t18_tmp697_2 is None):
                __xar_t18_tmp697_3 = net.acr_tcp_write_opt(fd, frame, tmo)
                if (__xar_t18_tmp697_3 is None):
                    return None
                else:
                    nw = __xar_t18_tmp697_3
                    return al_bool(al_num_eq(nw, al_len(frame)))
            else:
                return acr_http__tls_gate_call(st, frame, None)
    else:
        return raise_err("Match failure")

# Finish a chunked stream (no terminator on header-only or HTTP/1.0 :raw responses, whose close ends the body),
# returning a streamed completion marker record handlers can return directly; HTTPS final state stays at the gate.
# !caps: (!io !actors)
def acr_http__acr_http_stream_end(st: AcrHttp__HttpStreamHandle) -> AcrHttp__HttpStreamDone:
    __xar_t18_tmp697 = st
    __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
    __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":ok")) if al_truthy(__xar_t18_tmp698) else None)
    __xar_t18_tmp700 = (
        ((sym(":ok") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
        if al_truthy(__xar_t18_tmp698)
        else None
    )
    __xar_t18_tmp701 = (__xar_t18_tmp700 if al_truthy(__xar_t18_tmp698) else None)
    __xar_t18_tmp702 = ((__xar_t18_tmp697).get(sym(":keep-alive")) if al_truthy(__xar_t18_tmp701) else None)
    __xar_t18_tmp703 = (
        ((sym(":keep-alive") in __xar_t18_tmp697) if (__xar_t18_tmp702 is None) else True)
        if al_truthy(__xar_t18_tmp701)
        else None
    )
    __xar_t18_tmp704 = (__xar_t18_tmp703 if al_truthy(__xar_t18_tmp701) else None)
    __xar_t18_tmp705 = ((__xar_t18_tmp697).get(sym(":no-body")) if al_truthy(__xar_t18_tmp704) else None)
    __xar_t18_tmp706 = (
        ((sym(":no-body") in __xar_t18_tmp697) if (__xar_t18_tmp705 is None) else True)
        if al_truthy(__xar_t18_tmp704)
        else None
    )
    __xar_t18_tmp707 = (__xar_t18_tmp706 if al_truthy(__xar_t18_tmp704) else None)
    __xar_t18_tmp708 = ((__xar_t18_tmp697).get(sym(":raw")) if al_truthy(__xar_t18_tmp707) else None)
    __xar_t18_tmp709 = (
        ((sym(":raw") in __xar_t18_tmp697) if (__xar_t18_tmp708 is None) else True)
        if al_truthy(__xar_t18_tmp707)
        else None
    )
    __xar_t18_tmp710 = (__xar_t18_tmp709 if al_truthy(__xar_t18_tmp707) else None)
    __xar_t18_tmp711 = ((__xar_t18_tmp697).get(sym(":fd")) if al_truthy(__xar_t18_tmp710) else None)
    __xar_t18_tmp712 = (
        ((sym(":fd") in __xar_t18_tmp697) if (__xar_t18_tmp711 is None) else True)
        if al_truthy(__xar_t18_tmp710)
        else None
    )
    __xar_t18_tmp713 = (__xar_t18_tmp712 if al_truthy(__xar_t18_tmp710) else None)
    __xar_t18_tmp714 = ((__xar_t18_tmp697).get(sym(":timeout-ms")) if al_truthy(__xar_t18_tmp713) else None)
    __xar_t18_tmp715 = (
        ((sym(":timeout-ms") in __xar_t18_tmp697) if (__xar_t18_tmp714 is None) else True)
        if al_truthy(__xar_t18_tmp713)
        else None
    )
    __xar_t18_tmp716 = (__xar_t18_tmp715 if al_truthy(__xar_t18_tmp713) else None)
    __xar_t18_tmp717 = ((__xar_t18_tmp697).get(sym(":tls-gate")) if al_truthy(__xar_t18_tmp716) else None)
    __xar_t18_tmp718 = (
        ((sym(":tls-gate") in __xar_t18_tmp697) if (__xar_t18_tmp717 is None) else True)
        if al_truthy(__xar_t18_tmp716)
        else None
    )
    if al_truthy(__xar_t18_tmp716):
        ok = __xar_t18_tmp699
        ka = __xar_t18_tmp702
        no_body = __xar_t18_tmp705
        raw = __xar_t18_tmp708
        fd = __xar_t18_tmp711
        tmo = __xar_t18_tmp714
        gate = __xar_t18_tmp717
        if (not al_truthy(ok)):
            return {sym(":streamed"): True, sym(":keep-alive"): None, sym(":ok"): None}
        elif (not (gate is None)):
            wrote_ok = acr_http__tls_gate_call(st, ("" if (al_truthy(no_body) or al_truthy(raw)) else "0\r\n\r\n"), True)
            return {
                sym(":streamed"): True,
                sym(":keep-alive"): (ka if al_truthy(wrote_ok) else None),
                sym(":ok"): wrote_ok
            }
        elif (al_truthy(no_body) or al_truthy(raw)):
            return {sym(":streamed"): True, sym(":keep-alive"): ka, sym(":ok"): True}
        else:
            wrote_ok = (
                lambda __xar_t18_tmp697_2:
                    (
                        None
                        if (__xar_t18_tmp697_2 is None)
                        else (lambda nw: al_bool(al_num_eq(nw, 5)))(__xar_t18_tmp697_2)
                    )
            )(net.acr_tcp_write_opt(fd, "0\r\n\r\n", tmo))
            return {
                sym(":streamed"): True,
                sym(":keep-alive"): (ka if al_truthy(wrote_ok) else None),
                sym(":ok"): wrote_ok
            }
    else:
        return raise_err("Match failure")

# Read path into a buffered HTTP response for HTTPS or fd-less requests, turning any read failure into 404.
# local
# !caps: (!fs-ro !try)
def acr_http__send_file_read_fallback[K, U](status: int, hdrs: dict[K, U], closes: bool, path: str) -> AcrHttp__HttpHandlerOut:
    rd = xa_try((lambda : read_file(path)))
    hdrs_tls = copy_str_headers(hdrs, map_keys(hdrs), ({"connection": "close"} if al_truthy(closes) else {}))
    if (vecp(rd) and al_eq(al_at(rd, 0), sym("ok")) and stringp(al_at(rd, 1))):
        return acr_http__acr_http_response(status, hdrs_tls, al_at(rd, 1))
    else:
        return acr_http__acr_http_text(404, "Not Found")

# Zero-copy send-file path for plain TCP: writes headers and file bytes directly to fd.
# local
# !caps: (!io !fs-ro !actors)
def acr_http__send_file_zero_copy[K, U](fd: int, method: str, req_ka: bool, tmo: int, status: int, hdrs: dict[K, U], closes: bool, path: str, size: int) -> AcrHttp__HttpHandlerOut:
    bodyless = al_or(status_no_body_p(status), lambda: al_equal(method, "HEAD"))
    ka = (None if al_truthy(status_interim_p(status)) else req_ka)
    ka_eff = (al_bool((not al_truthy(closes))) if al_truthy(ka) else None)
    ft = format_headers_tracked(
        hdrs,
        map_keys(hdrs),
        [format_status_line(status)],
        None,
        None,
        None,
        None,
        True,
        True
    )
    h1 = al_at(ft, 0)
    h2 = (
        h1
        if al_truthy(status_no_body_p(status))
        else cons(("content-length: " + str(size) + "\r\n"), h1)
    )
    h3 = cons(("connection: keep-alive\r\n" if al_truthy(ka_eff) else "connection: close\r\n"), h2)
    wire = bytes_concat(reverse(cons("\r\n", h3)))
    body_cnt = (0 if al_truthy(bodyless) else size)
    if ((body_cnt + al_len(wire)) > 1152921504606846975):
        return acr_http__acr_http_text(500, "Internal Server Error")
    else:
        __xar_t18_tmp697 = net.acr_net_sendfile_status(fd, wire, path, 0, body_cnt, tmo)
        if (__xar_t18_tmp697 is None):
            return {sym(":streamed"): True, sym(":keep-alive"): None, sym(":ok"): None}
        else:
            nw = __xar_t18_tmp697
            if (nw < 0):
                return acr_http__acr_http_text(404, "Not Found")
            else:
                ok = al_bool(al_num_eq(nw, al_wrap((al_len(wire) + body_cnt))))
                return {
                    sym(":streamed"): True,
                    sym(":keep-alive"): (ka_eff if al_truthy(ok) else None),
                    sym(":ok"): ok
                }

# Serves regular file path as a complete response from inside a handler. Handler Content-Length,
# Transfer-Encoding and Connection entries are normalized (one canonical Connection: close is emitted
# if closing), on both transports. Over plain TCP (including HEAD/304) the runtime reopens path
# non-blocking and validates regular-file mode & size before writing headers + zero-copy body; over
# HTTPS the fallback catches open/read failures cleanly as 404. A missing, unreadable, or non-regular
# path (directory, FIFO, socket, device) yields a 404 response; a size beyond the fixnum range yields 500.
# !caps: (!io !actors !fs-ro !try)
def acr_http__acr_http_send_file[K, U](rq: AcrHttp__HttpSendFileReq, status0: int, headers: dict[K, U] | None, path: str) -> AcrHttp__HttpHandlerOut:
    status = valid_http_status(status0)
    st = sys_stat(path)
    hdrs0 = ({} if (headers is None) else headers)
    closes = headers_closes_conn_p(hdrs0)
    hdrs = strip_framing_loop(hdrs0, map_keys(hdrs0))
    if ((st is None) or (not al_num_eq((nth(2, st) & 61440), 32768))):
        return acr_http__acr_http_text(404, "Not Found")
    elif (head(st) > 1152921504606846975):
        return acr_http__acr_http_text(500, "Internal Server Error")
    else:
        __xar_t18_tmp697 = rq
        __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
        __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":tls-conn")) if al_truthy(__xar_t18_tmp698) else None)
        __xar_t18_tmp700 = (
            ((sym(":tls-conn") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
            if al_truthy(__xar_t18_tmp698)
            else None
        )
        if (al_truthy(__xar_t18_tmp698) and al_truthy(__xar_t18_tmp700)):
            return acr_http__send_file_read_fallback(status, hdrs, closes, path)
        else:
            __xar_t18_tmp698_2 = (isinstance(__xar_t18_tmp697, dict))
            __xar_t18_tmp699_2 = ((__xar_t18_tmp697).get(sym(":fd")) if al_truthy(__xar_t18_tmp698_2) else None)
            __xar_t18_tmp700_2 = (
                ((sym(":fd") in __xar_t18_tmp697) if (__xar_t18_tmp699_2 is None) else True)
                if al_truthy(__xar_t18_tmp698_2)
                else None
            )
            __xar_t18_tmp701 = (__xar_t18_tmp700_2 if al_truthy(__xar_t18_tmp698_2) else None)
            __xar_t18_tmp702 = ((__xar_t18_tmp697).get(sym(":method")) if al_truthy(__xar_t18_tmp701) else None)
            __xar_t18_tmp703 = (
                ((sym(":method") in __xar_t18_tmp697) if (__xar_t18_tmp702 is None) else True)
                if al_truthy(__xar_t18_tmp701)
                else None
            )
            __xar_t18_tmp704 = (__xar_t18_tmp703 if al_truthy(__xar_t18_tmp701) else None)
            __xar_t18_tmp705 = ((__xar_t18_tmp697).get(sym(":keep-alive")) if al_truthy(__xar_t18_tmp704) else None)
            __xar_t18_tmp706 = (
                ((sym(":keep-alive") in __xar_t18_tmp697) if (__xar_t18_tmp705 is None) else True)
                if al_truthy(__xar_t18_tmp704)
                else None
            )
            __xar_t18_tmp707 = ((__xar_t18_tmp697).get(sym(":write-timeout-ms")) if al_truthy(__xar_t18_tmp704) else None)
            __xar_t18_tmp708 = (
                ((sym(":write-timeout-ms") in __xar_t18_tmp697) if (__xar_t18_tmp707 is None) else True)
                if al_truthy(__xar_t18_tmp704)
                else None
            )
            if al_truthy(__xar_t18_tmp704):
                __xar_t18_tmp709 = (__xar_t18_tmp705 if al_truthy(__xar_t18_tmp706) else None)
                __xar_t18_tmp710 = (__xar_t18_tmp707 if al_truthy(__xar_t18_tmp708) else 15000)
                fd = __xar_t18_tmp699_2
                method = __xar_t18_tmp702
                req_ka = __xar_t18_tmp709
                tmo = __xar_t18_tmp710
                return acr_http__send_file_zero_copy(fd, method, req_ka, tmo, status, hdrs, closes, path, head(st))
            else:
                return acr_http__send_file_read_fallback(status, hdrs, closes, path)

# Checks whether route method matches request method ("*" matches any method).
# local
def acr_http__route_method_ok_p(route_method: str, req_method: str) -> bool:
    return (al_equal(route_method, "*") or al_equal(route_method, req_method))

# One dispatch entry: its method ("*" matches any), match path, prefix flag and request handler.
# The !e parameter publishes the handler's capabilities, so dispatch needs no dynamic call.
@dataclass(frozen=True)
class AcrHttp__Route:
    method: str
    path: str
    prefix: bool
    handler: Callable[[AcrHttp__HttpReq], AcrHttp__HttpHandlerOut]

# Builds an exact-path route for acr-http-router-typed ("*" as the method matches every method).
# !caps: !e
def acr_http__acr_http_route(method: str, path: str, handler: Callable[[AcrHttp__HttpReq], AcrHttp__HttpHandlerOut]) -> AcrHttp__Route:
    return acr_http__make_route(method, path, None, handler)

# Builds a prefix route matching every request path that starts with path.
# !caps: !e
def acr_http__acr_http_route_prefix(method: str, path: str, handler: Callable[[AcrHttp__HttpReq], AcrHttp__HttpHandlerOut]) -> AcrHttp__Route:
    return acr_http__make_route(method, path, True, handler)

# The rank lets earlier prefix and wildcard routes retain precedence over an exact hit.
type AcrHttp__ExactRoutes = dict[str, dict[str, int]]

# Index exact routes once, retaining the first declaration for each method/path pair.
# Two map levels avoid allocating a composite string at dispatch or conflating keys with spaces.
# local
# !caps: !e
def acr_http__index_routes(routes: list[AcrHttp__Route], rank: int, exact: AcrHttp__ExactRoutes, dynamic: list[int]) -> tuple[AcrHttp__ExactRoutes, list[int]]:
    if (routes is None):
        return cons(exact, reverse(dynamic))
    else:
        r = head(routes)
        method = acr_http__route_method(r)
        path = acr_http__route_path(r)
        if (al_truthy(acr_http__route_prefix(r)) or al_equal(method, "*")):
            return acr_http__index_routes(tail(routes), al_wrap((rank + 1)), exact, cons(rank, dynamic))
        else:
            paths = (
                lambda __xar_t18_tmp697:
                    ({} if (__xar_t18_tmp697 is None) else (lambda old: old)(__xar_t18_tmp697))
            )(exact.get(method))
            return acr_http__index_routes(tail(routes), al_wrap((rank + 1)), (exact if (path in paths) else map_put(exact, method, map_put(paths, path, rank))), dynamic)

# The request fields a router reads. A router checks only these: the route handler it calls checks the request
# as its own declaration demands, so a request is not checked twice on every call.
type AcrHttp__RouteReq = Annotated[dict[Any, Any], "record :method str, :path str open"]

# Only prefix or wildcard routes declared before an exact match can override it. The dead-branch union hands the
# request to the handler unchecked here (see RouteReq).
# local
# !caps: (!io !actors !e)
def acr_http__route_dispatch_loop(routes: list[AcrHttp__Route], dynamic: list[int], req: AcrHttp__RouteReq, method: str, path: str, exact: int | None) -> AcrHttp__HttpHandlerOut:
    if ((dynamic is None) or ((not (exact is None)) and (head(dynamic) >= exact))):
        if (exact is None):
            return acr_http__acr_http_text(404, "Not Found")
        else:
            return (acr_http__route_handler(al_at(routes, exact)))((sym("req") if al_num_eq(0, 1) else req))
    else:
        r = al_at(routes, head(dynamic))
        if (al_truthy(acr_http__route_method_ok_p(acr_http__route_method(r), method)) and
            al_truthy((
                starts_with_p(path, acr_http__route_path(r))
                if al_truthy(acr_http__route_prefix(r))
                else al_equal(path, acr_http__route_path(r))
            ))):
            return acr_http__route_handler(r)((sym("req") if al_num_eq(0, 1) else req))
        else:
            return acr_http__route_dispatch_loop(routes, tail(dynamic), req, method, path, exact)

# Builds a typed handler with constant-time exact lookup and declaration-order fallback. The closures declare no
# result type: each branch returns a route handler's HttpHandlerOut or a 404 HttpResp, so the result needs no
# second runtime check on every request, and they check only the RouteReq fields of the request.
# !caps: (!io !actors !e)
def acr_http__acr_http_router_typed(routes: list[AcrHttp__Route]) -> Callable[[AcrHttp__HttpReq], AcrHttp__HttpHandlerOut]:
    if ((not (routes is None)) and
        (tail(routes) is None) and
        (not al_truthy(acr_http__route_prefix(head(routes))))):
        r = head(routes)
        method = http_intern_method(acr_http__route_method(r))
        path = acr_http__route_path(r)
        action = acr_http__route_handler(r)
        any_method = al_equal(method, "*")
        return (lambda req: (
            lambda m, p:
                (
                    action((sym("req") if al_num_eq(0, 1) else req))
                    if ((al_truthy(any_method) or al_eq(method, m) or al_equal(method, m)) and
                        (al_eq(path, p) or al_equal(path, p)))
                    else acr_http__acr_http_text(404, "Not Found")
                )
        )(req.get(sym(":method")), req.get(sym(":path"))))
    else:
        table = acr_http__index_routes(routes, 0, {}, None)
        exact = head(table)
        dynamic = tail(table)
        entries: list[AcrHttp__Route] = vec(*routes)
        return (lambda req: (
            lambda __xar_t18_tmp697:
                (
                    lambda __xar_t18_tmp698:
                        (
                            lambda __xar_t18_tmp699:
                                (
                                    lambda __xar_t18_tmp700:
                                        (
                                            lambda __xar_t18_tmp701:
                                                (
                                                    lambda __xar_t18_tmp702:
                                                        (
                                                            lambda __xar_t18_tmp703:
                                                                (
                                                                    (
                                                                        lambda method, path:
                                                                            (
                                                                                lambda hit:
                                                                                    acr_http__route_dispatch_loop(entries, dynamic, req, method, path, hit)
                                                                            )((
                                                                                    lambda __xar_t18_tmp697_2:
                                                                                        (
                                                                                            None
                                                                                            if (__xar_t18_tmp697_2 is None)
                                                                                            else (lambda by_path: by_path.get(path))(__xar_t18_tmp697_2)
                                                                                        )
                                                                                )(exact.get(method)))
                                                                    )(__xar_t18_tmp699, __xar_t18_tmp702)
                                                                    if (al_truthy(__xar_t18_tmp701) and al_truthy(__xar_t18_tmp703))
                                                                    else raise_err("Match failure")
                                                                )
                                                        )((
                                                                ((sym(":path") in __xar_t18_tmp697) if (__xar_t18_tmp702 is None) else True)
                                                                if al_truthy(__xar_t18_tmp701)
                                                                else None
                                                            ))
                                                )(((__xar_t18_tmp697).get(sym(":path")) if al_truthy(__xar_t18_tmp701) else None))
                                        )((__xar_t18_tmp700 if al_truthy(__xar_t18_tmp698) else None))
                                )((
                                        ((sym(":method") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
                                        if al_truthy(__xar_t18_tmp698)
                                        else None
                                    ))
                        )(((__xar_t18_tmp697).get(sym(":method")) if al_truthy(__xar_t18_tmp698) else None))
                )((isinstance(__xar_t18_tmp697, dict)))
        )(req))

# Route table built from a legacy untyped route list: its handlers publish no effects, so the
# table is instantiated at !dyn and only the legacy adapter below pays for dynamic dispatch.
type AcrHttp__LegacyRoute = AcrHttp__Route

# Keeps a legacy route's method/path typed: a non-string field can never match a request.
# local
def acr_http__route_field_str[A](field: A) -> str:
    if stringp(field):
        return str(field)
    else:
        return ""

# Coerce a runtime-checked map into HttpRespHeaders at the shallow container guard boundary.
# local
def acr_http__coerce_resp_hdrs(h: Httprespheaders) -> Httprespheaders:
    return h

# Normalize any map returned by an untyped/legacy handler into HttpHandlerOut (defaulting missing
# :headers to an empty map, dropping unknown extra keys, and ignoring a falsy :streamed nil).
# local
def acr_http__normalize_handler_map[V](res: dict[str, V]) -> AcrHttp__HttpHandlerOut:
    if ((sym(":streamed") in res) and (not (res.get(sym(":streamed")) is None))):
        return {
            sym(":streamed"): True,
            sym(":keep-alive"): (al_bool((sym(":keep-alive") in res)) and al_bool((not (res.get(sym(":keep-alive")) is None)))),
            sym(":ok"): (al_bool((not (res.get(sym(":ok")) is None))) if (sym(":ok") in res) else True)
        }
    else:
        s0 = (res.get(sym(":status")) if (sym(":status") in res) else 200)
        status = (s0 if (al_truthy(fixnump(s0)) and (s0 >= 100) and (s0 <= 999)) else 200)
        h0 = (res.get(sym(":headers")) if (sym(":headers") in res) else None)
        hdrs = (acr_http__coerce_resp_hdrs(h0) if mapp(h0) else {})
        b0 = (res.get(sym(":body")) if (sym(":body") in res) else "")
        body = (b0 if stringp(b0) else "")
        return {sym(":status"): status, sym(":headers"): hdrs, sym(":body"): body}

# True when a legacy handler's map already is a normalized buffered response: exactly the three fields
# :status (a valid 3-digit fixnum), :headers (a map) and :body (a string), which normalize-handler-map copies unchanged.
# local
def acr_http__normalized_resp_p[V](res: dict[str, V]) -> bool:
    st = res.get(sym(":status"))
    return (
        (
            (
                al_bool((st >= 100)) and
                (al_bool((st <= 999)) and (mapp(res.get(sym(":headers"))) and stringp(res.get(sym(":body")))))
            )
            if al_truthy(fixnump(st))
            else None
        )
        if al_num_eq(al_len(res), 3)
        else None
    )

# Views a response map that normalized-resp-p accepted as an HttpResp; the parameter check proves the record.
# local
def acr_http__as_http_resp(r: AcrHttp__HttpResp) -> AcrHttp__HttpResp:
    return r

# Wrap an untyped legacy route handler in a closure whose return value is normalized to HttpHandlerOut.
# local
# !caps: !dyn
def acr_http__wrap_legacy_handler[H](handler: H) -> Callable[[AcrHttp__HttpReq], AcrHttp__HttpHandlerOut]:
    return (lambda req: (
        lambda out:
            (
                lambda res:
                    (acr_http__acr_http_text(500, "Invalid Handler Response") if (not mapp(res)) else (out if al_truthy(acr_http__normalized_resp_p(res)) else acr_http__normalize_handler_map(res)))
            )((sym("res") if al_num_eq(0, 1) else out))
    )((sym("fn") if al_num_eq(0, 1) else handler)((sym("req") if al_num_eq(0, 1) else req))))

# Converts one legacy (method path handler) or ('prefix method path handler) list into a Route,
# normalizing a trailing-star pattern to a prefix match; nil for a malformed entry.
# local
# !caps: !dyn
def acr_http__legacy_route[R](route0: R) -> AcrHttp__LegacyRoute | None:
    route = (sym("route") if al_num_eq(0, 1) else route0)
    if (not pairp(route)):
        return None
    elif al_eq(head(route), sym("prefix")):
        return acr_http__make_route(
            acr_http__route_field_str(nth(1, route)),
            acr_http__route_field_str(nth(2, route)),
            True,
            acr_http__wrap_legacy_handler(nth(3, route))
        )
    else:
        pattern = acr_http__route_field_str(nth(1, route))
        n = al_len(pattern)
        if ((n > 0) and al_num_eq(al_at(pattern, al_wrap((n - 1))), 42)):
            return acr_http__make_route(
                acr_http__route_field_str(nth(0, route)),
                al_sub(pattern, 0, al_wrap((n - 1))),
                True,
                acr_http__wrap_legacy_handler(nth(2, route))
            )
        else:
            return acr_http__make_route(
                acr_http__route_field_str(nth(0, route)),
                pattern,
                None,
                acr_http__wrap_legacy_handler(nth(2, route))
            )

# Builds the typed route table of a legacy route list, preserving declaration order and skipping malformed entries.
# local
# !caps: !dyn
def acr_http__legacy_routes[R](routes: list[R], acc: list[AcrHttp__LegacyRoute]) -> list[AcrHttp__LegacyRoute]:
    if (routes is None):
        return reverse(acc)
    else:
        rt = acr_http__legacy_route(head(routes))
        return acr_http__legacy_routes(tail(routes), (acc if (rt is None) else cons(rt, acc)))

# Dispatches a single exact 4..8B legacy route with direct closure call and zero-tag-check 32-bit path compares.
# local
# !caps: !dyn
def acr_http__legacy_single_exact_4_8[H](method: str, plen: int, w0: int, off1: int, w1: int, handler: H) -> Callable[[AcrHttp__HttpReq], AcrHttp__HttpHandlerOut]:
    return (lambda req: (
        acr_http__acr_http_text(404, "Not Found")
        if (not mapp(req))
        else (
            lambda m, p:
                (
                    (
                        lambda out:
                            (
                                lambda res:
                                    (acr_http__acr_http_text(500, "Invalid Handler Response") if (not mapp(res)) else (out if (al_eq(al_len(res), 3) and
                                        al_truthy((
                                            lambda st:
                                                ((al_bool((st >= 100)) and al_bool((st <= 999))) if al_truthy(fixnump(st)) else None)
                                        )(res.get(sym(":status")))) and
                                        mapp(res.get(sym(":headers"))) and
                                        stringp(res.get(sym(":body")))) else acr_http__normalize_handler_map(res)))
                            )((sym("res") if al_num_eq(0, 1) else out))
                    )((sym("fn") if al_num_eq(0, 1) else handler)((sym("req") if al_num_eq(0, 1) else req)))
                    if ((al_eq(method, m) or al_equal(method, m)) and
                        stringp(p) and
                        al_eq(al_len(p), plen) and
                        al_eq(bytes_u32_at(p, 0), w0) and
                        al_eq(bytes_u32_at(p, off1), w1))
                    else acr_http__acr_http_text(404, "Not Found")
                )
        )(req.get(sym(":method")), req.get(sym(":path")))
    ))

# Dispatches a single exact legacy route in one fused closure: specializes exact-method 4..8B paths into a
# typed-capture direct-call closure and keeps a compact fused closure for wildcard or non-4..8B paths.
# local
# !caps: !dyn
def acr_http__legacy_single_exact_router[H](method0: str, path: str, handler: H) -> Callable[[AcrHttp__HttpReq], AcrHttp__HttpHandlerOut]:
    method = http_intern_method(method0)
    any_method = al_equal(method, "*")
    plen = al_len(path)
    if ((not al_truthy(any_method)) and (plen >= 4) and (plen <= 8)):
        return acr_http__legacy_single_exact_4_8(method, plen, bytes_u32_at(path, 0), al_wrap((plen - 4)), bytes_u32_at(path, al_wrap((plen - 4))), handler)
    else:
        return (lambda req: (
            acr_http__acr_http_text(404, "Not Found")
            if (not mapp(req))
            else (
                lambda m, p:
                    (
                        (
                            lambda out:
                                (
                                    lambda res:
                                        (acr_http__acr_http_text(500, "Invalid Handler Response") if (not mapp(res)) else (out if al_truthy(acr_http__normalized_resp_p(res)) else acr_http__normalize_handler_map(res)))
                                )((sym("res") if al_num_eq(0, 1) else out))
                        )((sym("fn") if al_num_eq(0, 1) else handler)((sym("req") if al_num_eq(0, 1) else req)))
                        if ((al_truthy(any_method) or al_eq(method, m) or al_equal(method, m)) and
                            stringp(p) and
                            (al_eq(path, p) or al_equal(path, p)))
                        else acr_http__acr_http_text(404, "Not Found")
                    )
            )(req.get(sym(":method")), req.get(sym(":path")))
        ))

# Builds an HTTP request handler closure dispatching exact and prefix routes with 404 fallback.
# Legacy route lists carry untyped handlers, so their effects stay dynamic; acr-http-router-typed takes static tables.
# !caps: (!io !actors !dyn)
def acr_http__acr_http_router[R](routes: list[R]) -> Callable[[AcrHttp__HttpReq], AcrHttp__HttpHandlerOut]:
    if ((not (routes is None)) and (tail(routes) is None)):
        r0 = (sym("route") if al_num_eq(0, 1) else head(routes))
        if (pairp(r0) and (not al_eq(head(r0), sym("prefix")))):
            pat = acr_http__route_field_str(nth(1, r0))
            n = al_len(pat)
            if ((n > 0) and al_num_eq(al_at(pat, al_wrap((n - 1))), 42)):
                return acr_http__acr_http_router_typed(acr_http__legacy_routes(routes, None))
            else:
                return acr_http__legacy_single_exact_router(acr_http__route_field_str(nth(0, r0)), pat, nth(2, r0))
        else:
            return acr_http__acr_http_router_typed(acr_http__legacy_routes(routes, None))
    else:
        return acr_http__acr_http_router_typed(acr_http__legacy_routes(routes, None))

# Invokes the handler on every request, including cache hits, and reports whether to read again. The request
# type q is the handler's own parameter type, so a request the parser just built reaches the handler without a
# second record check here; the handler checks it as its own declaration demands.
# local
# !caps: (!io !actors !e)
def acr_http__serve_tcp_request[V, Q](fd: int, handler: Callable[[Q], dict[str, V]], req: Q, ka: bool, head_p: bool, wr_tmo: int) -> bool:
    return acr_http__serve_response(fd, handler(req), ka, head_p, wr_tmo)

# Writes one handler response and reports whether to read again.
# An informational response ends the connection: it cannot be followed by another final response.
# local
# !caps: !io
def acr_http__serve_response[V](fd: int, resp: dict[str, V], ka: bool, head_p: bool, wr_tmo: int) -> bool:
    if (not mapp(resp)):
        acr_http__write_http_response(fd, acr_http__acr_http_text(500, "Invalid Handler Response"), None, wr_tmo, None)
        return None
    elif ((sym(":streamed") in resp) and (not (resp.get(sym(":streamed")) is None))):
        return (
            (
                al_bool((sym(":keep-alive") in resp)) and
                al_bool((not (resp.get(sym(":keep-alive")) is None)))
            )
            if al_truthy(ka)
            else None
        )
    else:
        s0 = (resp.get(sym(":status")) if (sym(":status") in resp) else 200)
        status = (s0 if (al_truthy(fixnump(s0)) and (s0 >= 100) and (s0 <= 999)) else 200)
        line = ("HTTP/1.1 200 OK\r\n" if al_num_eq(status, 200) else ("HTTP/1.1 404 Not Found\r\n" if al_num_eq(status, 404) else None))
        h0 = (resp.get(sym(":headers")) if (sym(":headers") in resp) else None)
        hdrs = (acr_http__coerce_resp_hdrs(h0) if mapp(h0) else {})
        type_line = (
            canonical_content_type_line(hdrs.get("content-type"))
            if ((not (line is None)) and al_num_eq(al_len(hdrs), 1))
            else None
        )
        b0 = (resp.get(sym(":body")) if (sym(":body") in resp) else "")
        body = (b0 if stringp(b0) else "")
        if ((not (type_line is None)) and (not (line is None))):
            conn = ("connection: keep-alive\r\n\r\n" if al_truthy(ka) else "connection: close\r\n\r\n")
            wire = format_simple_response(
                line,
                type_line,
                conn,
                ("" if al_truthy(head_p) else body),
                al_len(body),
                None
            )
            return (ka if al_truthy(acr_http__write_http_wire(fd, wire, wr_tmo)) else None)
        else:
            keep = (
                (
                    al_bool((not al_truthy(status_interim_p(status)))) and
                    al_bool((not al_truthy(hdrs_closes_conn_p(hdrs))))
                )
                if al_truthy(ka)
                else None
            )
            return (
                keep
                if al_truthy(acr_http__write_http_response_parts(fd, status, hdrs, body, keep, wr_tmo, head_p))
                else None
            )

# Last canonical keep-alive response on this connection: #(status body content-type wire wire-len head-p headers
# resp). Kept as a tuple so per-request slot-7 identity reads avoid a struct-accessor HttpResp record check.
type AcrHttp__WireCache = tuple[int, str, str | None, str, int, bool, Httprespheaders | None, AcrHttp__HttpResp | None]

# Start each connection with no response to reuse.
# local
def acr_http__empty_wire_cache() -> AcrHttp__WireCache:
    return [0, "", None, "", 0, None, None, None]

# Inspect a fresh response header map only when it is not the cached single-entry map.
# local
def acr_http__repeat_content_type[H](headers0: H, cache: AcrHttp__WireCache) -> str | None:
    headers = (sym("headers") if al_num_eq(0, 1) else headers0)
    ch = al_at(cache, 6)
    if ((not (ch is None)) and al_eq(headers, ch)):
        return al_at(cache, 2)
    elif (mapp(headers) and al_num_eq(al_len(headers), 1)):
        ct = headers.get("content-type")
        if stringp(ct):
            return ct
        else:
            return None
    else:
        return None

# Handle a response that missed the cached-response pointer hit in serve-keep-alive, conn-serve-exact, or conn-serve-memo.
# local
# !caps: !io
def acr_http__serve_keep_alive_miss[V](fd: int, resp: dict[str, V], head_p: bool, wr_tmo: int, cache: AcrHttp__WireCache) -> AcrHttp__WireCache | None:
    if ((not mapp(resp)) or (not (resp.get(sym(":streamed")) is None))):
        if al_truthy(acr_http__serve_response(fd, resp, True, head_p, wr_tmo)):
            return cache
        else:
            return None
    else:
        return acr_http__serve_fresh_keep_alive(fd, resp, head_p, wr_tmo, cache)

# Always run the handler. Reuse response framing when the handler returns the cached response object itself, or
# when status, body and content-type objects match, and both requests agree on HEAD. Returns the next cache, or
# nil to stop. Generic in the request type q for the reason given at serve-tcp-request; a missing field reads as
# nil, so each is looked up once.
# local
# !caps: (!io !actors !e)
def acr_http__serve_keep_alive[V, Q](fd: int, handler: Callable[[Q], dict[str, V]], req: Q, head_p: bool, wr_tmo: int, cache: AcrHttp__WireCache) -> AcrHttp__WireCache | None:
    resp = handler(req)
    if (al_eq(resp, al_at(cache, 7)) and (not (resp is None)) and al_eq(head_p, al_at(cache, 5))):
        __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, al_at(cache, 3), wr_tmo)
        if (__xar_t18_tmp697 is None):
            return None
        else:
            nw = __xar_t18_tmp697
            if al_num_eq(nw, al_at(cache, 4)):
                return cache
            else:
                return None
    else:
        return acr_http__serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache)

# serve-keep-alive for a buffered response map that is not the cached response object.
# local
# !caps: !io
def acr_http__serve_fresh_keep_alive[V](fd: int, resp: dict[str, V], head_p: bool, wr_tmo: int, cache: AcrHttp__WireCache) -> AcrHttp__WireCache | None:
    s0 = resp.get(sym(":status"))
    status = (s0 if (al_truthy(fixnump(s0)) and (s0 >= 100) and (s0 <= 999)) else 200)
    hdrs0 = resp.get(sym(":headers"))
    b0 = resp.get(sym(":body"))
    body0 = (b0 if stringp(b0) else "")
    ct = acr_http__repeat_content_type(hdrs0, cache)
    if ((not (ct is None)) and
        al_num_eq(status, al_at(cache, 0)) and
        al_eq(body0, al_at(cache, 1)) and
        al_eq(ct, al_at(cache, 2)) and
        al_eq(head_p, al_at(cache, 5))):
        __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, al_at(cache, 3), wr_tmo)
        if (__xar_t18_tmp697 is None):
            return None
        else:
            nw = __xar_t18_tmp697
            if al_num_eq(nw, al_at(cache, 4)):
                return cache
            else:
                return None
    else:
        line = ("HTTP/1.1 200 OK\r\n" if al_num_eq(status, 200) else ("HTTP/1.1 404 Not Found\r\n" if al_num_eq(status, 404) else None))
        type_line = (canonical_content_type_line(ct) if ((not (line is None)) and (not (ct is None))) else None)
        if ((not (line is None)) and (not (type_line is None)) and stringp(ct)):
            wire = format_simple_response(
                line,
                type_line,
                "connection: keep-alive\r\n\r\n",
                ("" if al_truthy(head_p) else body0),
                al_len(body0),
                None
            )
            if al_truthy(acr_http__write_http_wire(fd, wire, wr_tmo)):
                return [
                    (200 if al_num_eq(status, 200) else 404),
                    body0,
                    ct,
                    wire,
                    al_len(wire),
                    head_p,
                    (acr_http__coerce_resp_hdrs(hdrs0) if mapp(hdrs0) else None),
                    (
                        acr_http__as_http_resp((sym("resp") if al_num_eq(0, 1) else resp))
                        if al_truthy(acr_http__normalized_resp_p(resp))
                        else None
                    )
                ]
            else:
                return None
        elif al_truthy(acr_http__serve_response(fd, resp, True, head_p, wr_tmo)):
            return cache
        else:
            return None

# Inline 7-byte SWAR visible non-space ASCII test [33..126]: proves both RFC 9112 non-CTL and zero OWS in one check.
# local
def acr_http__vis_nosp_word7_p(w: int) -> bool:
    high = 36170086419038336
    return (
        al_bool(al_num_eq((w & high), 0)) and
        (
            al_bool(al_num_eq((al_wrap(((w | high) - 9325100404908321)) & high), high)) and
            al_bool(al_num_eq((al_wrap((w + 282578800148737)) & high), 0))
        )
    )

# Inline 7-byte SWAR visible ASCII test [32..126] (private to acr_http for closed-world inlining in memo-extract-slow).
# local
def acr_http__vis_word7_p(w: int) -> bool:
    high = 36170086419038336
    return (
        al_bool(al_num_eq((w & high), 0)) and
        (
            al_bool(al_num_eq((al_wrap(((w | high) - 9042521604759584)) & high), high)) and
            al_bool(al_num_eq((al_wrap((w + 282578800148737)) & high), 0))
        )
    )

# Serve the first single-header-delta request after try-delta-step succeeds, then enter the unpacked memo loop.
# local
# !caps: (!io !actors !e)
def acr_http__conn_serve_delta_enter[V, U, R](fd: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], cfg: Httpcfg, rem_reqs: int, nwire: str, nreq: dict[str, U], nhdrs: Httpheaders, memo: Deltamemo, head_p: bool, want: int, rd_tmo: int, wr_tmo: int, cache: AcrHttp__WireCache, cwire: str, cwlen: int, cresp: R) -> str:
    resp = handler((sym("req") if al_num_eq(0, 1) else nreq))
    wlen = al_len(nwire)
    suflen = al_at(memo, 3)
    wel = al_wrap((wlen - suflen))
    wtail7 = (bytes_u56_at(nwire, al_wrap((wel - 7))) if (wel >= 7) else -1)
    if ((not (cresp is None)) and al_eq(resp, cresp)):
        __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, cwire, wr_tmo)
        if (__xar_t18_tmp697 is None):
            return sym("done")
        else:
            nw = __xar_t18_tmp697
            if al_num_eq(nw, cwlen):
                return acr_http__conn_serve_memo(fd, handler, cfg, al_wrap((rem_reqs - 1)), nwire, wlen, wtail7, nreq, nhdrs, al_at(memo, 0), al_at(memo, 1), al_at(memo, 2), suflen, al_at(memo, 4), head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
            else:
                return sym("done")
    else:
        __xar_t18_tmp697 = acr_http__serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache)
        if (__xar_t18_tmp697 is None):
            return sym("done")
        else:
            nc = __xar_t18_tmp697
            return acr_http__conn_serve_memo(fd, handler, cfg, al_wrap((rem_reqs - 1)), nwire, wlen, wtail7, nreq, nhdrs, al_at(memo, 0), al_at(memo, 1), al_at(memo, 2), suflen, al_at(memo, 4), head_p, want, rd_tmo, wr_tmo, nc, al_at(nc, 3), al_at(nc, 4), (al_at(nc, 7) if al_eq(head_p, al_at(nc, 5)) else None))

# Cold fallback for conn-serve-memo when the inline 7-byte SWAR fast path sees OWS, obs-text, long values or CTLs.
# local
def acr_http__memo_extract_slow(chunk: str, vlo0: int, nel: int) -> str | None:
    vl = al_wrap((nel - vlo0))
    if (not al_truthy((True if (vl <= 0) else ((
        True
        if (al_truthy(acr_http__vis_word7_p(bytes_u56_at(chunk, vlo0))) and
            al_truthy(acr_http__vis_word7_p(bytes_u56_at(chunk, al_wrap((nel - 7))))))
        else http_no_ctl_p(chunk, vlo0, nel)
    ) if ((vl >= 8) and (vl <= 14)) else (True if ((vl <= 7) and
        (nel >= 7) and
        al_truthy(acr_http__vis_word7_p(bytes_u56_at(chunk, al_wrap((nel - 7)))))) else http_no_ctl_p(chunk, vlo0, nel)))))):
        return None
    else:
        v1 = al_wrap((vlo0 + 1))
        vlo = (
            (
                v1
                if (al_num_eq(al_at(chunk, vlo0), 32) and (v1 < nel) and (al_at(chunk, v1) > 32))
                else http_trim_left(chunk, vlo0, nel)
            )
            if ((vlo0 < nel) and (al_at(chunk, vlo0) <= 32))
            else vlo0
        )
        vhi = (
            http_trim_right(chunk, vlo, nel)
            if ((nel > vlo) and (al_at(chunk, al_wrap((nel - 1))) <= 32))
            else nel
        )
        if (vlo < vhi):
            return al_sub(chunk, vlo, vhi)
        else:
            return ""

# Unpacked direct keep-alive loop for single-header-delta GET/HEAD requests; runs handlers outside any arena so
# large FBIP vectors keep in-place updates and fresh dynamic responses never trigger old-gen arena evacuation.
# local
# !caps: (!io !actors !e)
def acr_http__conn_serve_memo[V, U, R](fd: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], cfg: Httpcfg, rem_reqs: int, wire: str, wlen: int, wtail7: int, req: dict[str, U], hdrs: Httpheaders, pre: str, suf: str, vlo0: int, suflen: int, key: str, head_p: bool, want: int, rd_tmo: int, wr_tmo: int, cache: AcrHttp__WireCache, cwire: str, cwlen: int, cresp: R) -> str:
    chunk = acr_http____acr_rt_tcp_read(fd, want, rd_tmo)
    if (not stringp(chunk)):
        return sym("timeout")
    else:
        cn = al_len(chunk)
        nel = al_wrap((cn - suflen))
        if al_num_eq(cn, 0):
            return sym("eof")
        elif (rem_reqs <= 1):
            return acr_http__conn_serve_loop(fd, chunk, 0, handler, cfg, rem_reqs, cache, make_prev_req((sym("req") if al_num_eq(0, 1) else req), wire))
        elif ((cn > 256) or
            (nel < vlo0) or
            (not al_truthy(string_eq_at(chunk, nel, suf))) or
            (not al_truthy(string_eq_at(chunk, 0, pre)))):
            st, nreq, nhdrs, nmemo = try_delta_step(chunk, wire, req, hdrs, key)
            if (al_num_eq(st, 2) and (not (nmemo is None))):
                return acr_http__conn_serve_delta_enter(fd, handler, cfg, rem_reqs, chunk, nreq, nhdrs, nmemo, head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
            else:
                return acr_http__conn_serve_loop(fd, chunk, 0, handler, cfg, rem_reqs, cache, make_prev_req((sym("req") if al_num_eq(0, 1) else req), wire))
        else:
            has_t7 = al_bool((nel >= 7))
            tail7 = (bytes_u56_at(chunk, al_wrap((nel - 7))) if al_truthy(has_t7) else -1)
            same_val = (
                (
                    True
                    if al_num_eq(vlo0, nel)
                    else (
                        al_bool(al_num_eq(http_common_prefix_len(chunk, wire, vlo0, nel), nel))
                        if al_truthy((
                            al_bool(al_num_eq(tail7, wtail7))
                            if (al_truthy(has_t7) and (wtail7 >= 0))
                            else al_bool(al_num_eq(al_at(chunk, al_wrap((nel - 1))), al_at(wire, al_wrap((nel - 1)))))
                        ))
                        else None
                    )
                )
                if al_num_eq(cn, wlen)
                else None
            )
            if al_truthy(same_val):
                resp = handler((sym("req") if al_num_eq(0, 1) else req))
                if ((not (cresp is None)) and al_eq(resp, cresp)):
                    __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, cwire, wr_tmo)
                    if (__xar_t18_tmp697 is None):
                        return sym("done")
                    else:
                        nw = __xar_t18_tmp697
                        if al_num_eq(nw, cwlen):
                            return acr_http__conn_serve_memo(fd, handler, cfg, al_wrap((rem_reqs - 1)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
                        else:
                            return sym("done")
                else:
                    __xar_t18_tmp697 = acr_http__serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache)
                    if (__xar_t18_tmp697 is None):
                        return sym("done")
                    else:
                        nc = __xar_t18_tmp697
                        return acr_http__conn_serve_memo(fd, handler, cfg, al_wrap((rem_reqs - 1)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, head_p, want, rd_tmo, wr_tmo, nc, al_at(nc, 3), al_at(nc, 4), (al_at(nc, 7) if al_eq(head_p, al_at(nc, 5)) else None))
            else:
                vl = al_wrap((nel - vlo0))
                val = (al_sub(chunk, vlo0, nel) if ((vl >= 8) and
                    (vl <= 14) and
                    al_truthy(has_t7) and
                    al_truthy(acr_http__vis_nosp_word7_p(bytes_u56_at(chunk, vlo0))) and
                    al_truthy(acr_http__vis_nosp_word7_p(tail7))) else (al_sub(chunk, vlo0, nel) if ((vl > 0) and (vl <= 7) and al_truthy(has_t7) and al_truthy(acr_http__vis_nosp_word7_p(tail7))) else acr_http__memo_extract_slow(chunk, vlo0, nel)))
                if (val is None):
                    st, nreq, nhdrs, nmemo = try_delta_step(chunk, wire, req, hdrs, key)
                    if (al_num_eq(st, 2) and (not (nmemo is None))):
                        return acr_http__conn_serve_delta_enter(fd, handler, cfg, rem_reqs, chunk, nreq, nhdrs, nmemo, head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
                    else:
                        return acr_http__conn_serve_loop(fd, chunk, 0, handler, cfg, rem_reqs, cache, make_prev_req((sym("req") if al_num_eq(0, 1) else req), wire))
                else:
                    nhdrs = map_put(hdrs, key, val)
                    nreq = map_put(req, sym(":headers"), (req.get(sym(":headers")) if al_num_eq(0, 1) else nhdrs))
                    resp = handler((sym("req") if al_num_eq(0, 1) else nreq))
                    if ((not (cresp is None)) and al_eq(resp, cresp)):
                        __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, cwire, wr_tmo)
                        if (__xar_t18_tmp697 is None):
                            return sym("done")
                        else:
                            nw = __xar_t18_tmp697
                            if al_num_eq(nw, cwlen):
                                return acr_http__conn_serve_memo(fd, handler, cfg, al_wrap((rem_reqs - 1)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
                            else:
                                return sym("done")
                    else:
                        __xar_t18_tmp697 = acr_http__serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache)
                        if (__xar_t18_tmp697 is None):
                            return sym("done")
                        else:
                            nc = __xar_t18_tmp697
                            return acr_http__conn_serve_memo(fd, handler, cfg, al_wrap((rem_reqs - 1)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, head_p, want, rd_tmo, wr_tmo, nc, al_at(nc, 3), al_at(nc, 4), (al_at(nc, 7) if al_eq(head_p, al_at(nc, 5)) else None))

# Direct keep-alive loop for byte-identical GET/HEAD requests; promotes to conn-serve-memo on a single non-framing
# header delta, or falls back to conn-serve-loop on any other frame without opening an arena around user handlers.
# local
# !caps: (!io !actors !e)
def acr_http__conn_serve_exact[V, U, R](fd: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], cfg: Httpcfg, rem_reqs: int, wire: str, wlen: int, req: dict[str, U], hdrs: Httpheaders, head_p: bool, want: int, rd_tmo: int, wr_tmo: int, cache: AcrHttp__WireCache, cwire: str, cwlen: int, cresp: R) -> str:
    chunk = acr_http____acr_rt_tcp_read(fd, want, rd_tmo)
    if (not stringp(chunk)):
        return sym("timeout")
    else:
        cn = al_len(chunk)
        if al_num_eq(cn, 0):
            return sym("eof")
        elif (rem_reqs <= 1):
            return acr_http__conn_serve_loop(fd, chunk, 0, handler, cfg, rem_reqs, cache, make_prev_req((sym("req") if al_num_eq(0, 1) else req), wire))
        elif ((not al_num_eq(cn, wlen)) or (not al_truthy(string_eq_at(chunk, 0, wire)))):
            st, nreq, nhdrs, nmemo = try_delta_step(chunk, wire, req, hdrs, "")
            if (al_num_eq(st, 2) and (not (nmemo is None))):
                return acr_http__conn_serve_delta_enter(fd, handler, cfg, rem_reqs, chunk, nreq, nhdrs, nmemo, head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
            else:
                return acr_http__conn_serve_loop(fd, chunk, 0, handler, cfg, rem_reqs, cache, make_prev_req((sym("req") if al_num_eq(0, 1) else req), wire))
        else:
            resp = handler((sym("req") if al_num_eq(0, 1) else req))
            if ((not (cresp is None)) and al_eq(resp, cresp)):
                __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, cwire, wr_tmo)
                if (__xar_t18_tmp697 is None):
                    return sym("done")
                else:
                    nw = __xar_t18_tmp697
                    if al_num_eq(nw, cwlen):
                        return acr_http__conn_serve_exact(fd, handler, cfg, al_wrap((rem_reqs - 1)), wire, wlen, req, hdrs, head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
                    else:
                        return sym("done")
            else:
                __xar_t18_tmp697 = acr_http__serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache)
                if (__xar_t18_tmp697 is None):
                    return sym("done")
                else:
                    nc = __xar_t18_tmp697
                    return acr_http__conn_serve_exact(fd, handler, cfg, al_wrap((rem_reqs - 1)), wire, wlen, req, hdrs, head_p, want, rd_tmo, wr_tmo, nc, al_at(nc, 3), al_at(nc, 4), (al_at(nc, 7) if al_eq(head_p, al_at(nc, 5)) else None))

# Serves sequential requests, retaining an unread pipeline suffix via its cursor. prev is the previous parse
# on the connection, the template of the next request record (no-prev-req before the first).
# local
# !caps: (!io !actors !e)
def acr_http__conn_serve_loop[V](fd: int, buf: str, start: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], cfg: Httpcfg, rem_reqs: int, cache: AcrHttp__WireCache, prev: Tcpreq) -> str:
    if (rem_reqs <= 0):
        return sym("max-requests")
    else:
        __xar_t18_tmp697 = cfg
        __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
        __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":read-timeout-ms")) if al_truthy(__xar_t18_tmp698) else None)
        __xar_t18_tmp700 = (
            ((sym(":read-timeout-ms") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
            if al_truthy(__xar_t18_tmp698)
            else None
        )
        __xar_t18_tmp701 = (__xar_t18_tmp700 if al_truthy(__xar_t18_tmp698) else None)
        __xar_t18_tmp702 = ((__xar_t18_tmp697).get(sym(":write-timeout-ms")) if al_truthy(__xar_t18_tmp701) else None)
        __xar_t18_tmp703 = (
            ((sym(":write-timeout-ms") in __xar_t18_tmp697) if (__xar_t18_tmp702 is None) else True)
            if al_truthy(__xar_t18_tmp701)
            else None
        )
        __xar_t18_tmp704 = (__xar_t18_tmp703 if al_truthy(__xar_t18_tmp701) else None)
        __xar_t18_tmp705 = ((__xar_t18_tmp697).get(sym(":max-header-bytes")) if al_truthy(__xar_t18_tmp704) else None)
        __xar_t18_tmp706 = (
            ((sym(":max-header-bytes") in __xar_t18_tmp697) if (__xar_t18_tmp705 is None) else True)
            if al_truthy(__xar_t18_tmp704)
            else None
        )
        __xar_t18_tmp707 = (__xar_t18_tmp706 if al_truthy(__xar_t18_tmp704) else None)
        __xar_t18_tmp708 = ((__xar_t18_tmp697).get(sym(":max-body-bytes")) if al_truthy(__xar_t18_tmp707) else None)
        __xar_t18_tmp709 = (
            ((sym(":max-body-bytes") in __xar_t18_tmp697) if (__xar_t18_tmp708 is None) else True)
            if al_truthy(__xar_t18_tmp707)
            else None
        )
        if (al_truthy(__xar_t18_tmp707) and al_truthy(__xar_t18_tmp709)):
            rd_tmo = __xar_t18_tmp699
            wr_tmo = __xar_t18_tmp702
            max_hdr = __xar_t18_tmp705
            max_body = __xar_t18_tmp708
            rr = read_http_request_from(fd, buf, start, rd_tmo, max_hdr, max_body, wr_tmo, prev)
            req0 = al_at(rr, 2)
            if ((not al_eq(al_at(rr, 0), sym("ok"))) or (req0 is None)):
                tag = al_at(rr, 0)
                if al_eq(tag, sym("too-large")):
                    acr_http__write_http_response(fd, acr_http__acr_http_text(431, "Request Header Fields Too Large"), None, wr_tmo, None)
                elif al_eq(tag, sym("body-too-large")):
                    acr_http__write_http_response(fd, acr_http__acr_http_text(413, "Content Too Large"), None, wr_tmo, None)
                elif al_eq(tag, sym("bad-request")):
                    acr_http__write_http_response(fd, acr_http__acr_http_text(400, "Bad Request"), None, wr_tmo, None)
                else:
                    None
                return tag
            else:
                __xar_t18_tmp697_2 = req0
                __xar_t18_tmp698_2 = (isinstance(__xar_t18_tmp697_2, dict))
                __xar_t18_tmp699_2 = ((__xar_t18_tmp697_2).get(sym(":keep-alive")) if al_truthy(__xar_t18_tmp698_2) else None)
                __xar_t18_tmp700_2 = (
                    ((sym(":keep-alive") in __xar_t18_tmp697_2) if (__xar_t18_tmp699_2 is None) else True)
                    if al_truthy(__xar_t18_tmp698_2)
                    else None
                )
                __xar_t18_tmp701_2 = (__xar_t18_tmp700_2 if al_truthy(__xar_t18_tmp698_2) else None)
                __xar_t18_tmp702_2 = ((__xar_t18_tmp697_2).get(sym(":method")) if al_truthy(__xar_t18_tmp701_2) else None)
                __xar_t18_tmp703_2 = (
                    ((sym(":method") in __xar_t18_tmp697_2) if (__xar_t18_tmp702_2 is None) else True)
                    if al_truthy(__xar_t18_tmp701_2)
                    else None
                )
                __xar_t18_tmp704_2 = (__xar_t18_tmp703_2 if al_truthy(__xar_t18_tmp701_2) else None)
                __xar_t18_tmp705_2 = ((__xar_t18_tmp697_2).get(sym(":headers")) if al_truthy(__xar_t18_tmp704_2) else None)
                __xar_t18_tmp706_2 = (
                    ((sym(":headers") in __xar_t18_tmp697_2) if (__xar_t18_tmp705_2 is None) else True)
                    if al_truthy(__xar_t18_tmp704_2)
                    else None
                )
                if (al_truthy(__xar_t18_tmp704_2) and al_truthy(__xar_t18_tmp706_2)):
                    req_ka = __xar_t18_tmp699_2
                    method = __xar_t18_tmp702_2
                    hdrs = __xar_t18_tmp705_2
                    next_buf = al_at(rr, 3)
                    next_start = al_at(rr, 4)
                    ka = (al_bool((rem_reqs > 1)) if al_truthy(req_ka) else None)
                    req = (req0 if al_eq(req_ka, ka) else map_put(req0, sym(":keep-alive"), ka))
                    head_p = al_equal(method, "HEAD")
                    if (not al_truthy(ka)):
                        acr_http__serve_tcp_request(fd, handler, req, None, head_p, wr_tmo)
                        return sym("done")
                    else:
                        __xar_t18_tmp697_3 = acr_http__serve_keep_alive(fd, handler, req, head_p, wr_tmo, cache)
                        if (__xar_t18_tmp697_3 is None):
                            return sym("done")
                        else:
                            next = __xar_t18_tmp697_3
                            if al_truthy(al_at(rr, 5)):
                                lim = al_wrap((max_hdr + 4))
                                return acr_http__conn_serve_exact(fd, handler, cfg, al_wrap((rem_reqs - 1)), next_buf, al_len(next_buf), req, hdrs, head_p, (lim if (lim < 4096) else 4096), rd_tmo, wr_tmo, next, al_at(next, 3), al_at(next, 4), (al_at(next, 7) if al_eq(head_p, al_at(next, 5)) else None))
                            else:
                                return acr_http__conn_serve_loop(fd, next_buf, next_start, handler, cfg, al_wrap((rem_reqs - 1)), next, rr)
                else:
                    return raise_err("Match failure")
        else:
            return raise_err("Match failure")

# RFC 9112 9.6: closing a socket that still holds unread input makes the kernel reset the connection, which drops
# response bytes still queued for the client. Wait up to first-ms for input (0 only takes what is pending); once
# some arrives, discard input until the client closes or goes quiet for 100 ms (1 s at most) so the caller's close
# is graceful. Returns nil only when that budget ran out.
# local
# !caps: !io
def acr_http__linger_drain(fd: int, first_ms: int) -> bool:
    first = net.acr_tcp_read_opt(fd, 65536, first_ms)
    if ((first is None) or al_num_eq(al_len(first), 0)):
        return True
    else:
        return acr_http__linger_drain_loop(fd, al_wrap((sys_time_ns() + 1000000000)))

# Discard input in 64 KiB reads until EOF, an error, a 100 ms lull or deadline-ns.
# local
# !caps: !io
def acr_http__linger_drain_loop(fd: int, deadline_ns: int) -> bool:
    left_ms = al_wrap((al_wrap((deadline_ns - sys_time_ns())) // 1000000))
    if (left_ms <= 0):
        return None
    else:
        chunk = net.acr_tcp_read_opt(fd, 65536, (left_ms if (left_ms < 100) else 100))
        if ((chunk is None) or al_num_eq(al_len(chunk), 0)):
            return True
        else:
            return acr_http__linger_drain_loop(fd, deadline_ns)

# Per-connection green actor: serves requests, closes fd cleanly (lingering briefly on early error rejections
# per RFC 9112 9.6 so in-flight client writes do not provoke a TCP RST that drops the 400/413/431 response),
# and notifies reaper before exiting.
# local
# !caps: (!io !actors !e)
def acr_http__conn_actor[V](fd: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], cfg: Httpcfg, reaper: Pid[AcrHttp__HttpReaperMsg]) -> str:
    tag = acr_http__conn_serve_loop(fd, "", 0, handler, cfg, cfg.get(sym(":max-keep-alive-requests")), acr_http__empty_wire_cache(), no_prev_req())
    if (al_eq(tag, sym("eof")) or al_eq(tag, sym("eof-partial"))):
        None
    elif (al_eq(tag, sym("too-large")) or
        al_eq(tag, sym("body-too-large")) or
        al_eq(tag, sym("bad-request"))):
        acr_http__linger_drain(fd, 20)
    else:
        acr_http__linger_drain(fd, 0)
    net.acr_tcp_close(fd)
    send(reaper, cons(sym("closed"), cons(self(), None)))
    return sym("ok")

# Close every active connection socket (when fd >= 0) and forcefully kill its actor during server shutdown.
# local
# !caps: (!io !actors)
def acr_http__reaper_kill_all[M](active: dict[Pid[M], int], pids: list[Pid[M]]) -> bool:
    if (pids is None):
        return True
    else:
        cpid = head(pids)
        cfd = active.get(cpid)
        if (cfd >= 0):
            net.acr_tcp_close(cfd)
        sup.exit_actor(cpid, sym("kill"))
        return acr_http__reaper_kill_all(active, tail(pids))

# Wait for 'down from every killed plain-HTTP connection actor (or deadline), closing any late accepted sockets.
# local
# !caps: (!io !actors)
def acr_http__reaper_await_downs(active: dict[Pid[AcrHttp__HttpConnMsg], int], deadline_ns: int) -> bool:
    if al_num_eq(al_len(active), 0):
        return True
    else:
        rem_ms = al_div((deadline_ns - sys_time_ns()), 1000000)
        if (rem_ms <= 0):
            return None
        else:
            __xar_t18_tmp697 = recv_timeout(rem_ms)
            if (__xar_t18_tmp697 is None):
                return None
            else:
                got = __xar_t18_tmp697
                msg = tail(got)
                if (pairp(msg) and al_eq(head(msg), sym("down"))):
                    cpid = nth(1, msg)
                    return acr_http__reaper_await_downs((map_del(active, cpid) if (al_truthy(pidp(cpid)) and (cpid in active)) else active), deadline_ns)
                elif (numberp(msg) and (not f64p(msg))):
                    net.acr_tcp_close(msg)
                    return acr_http__reaper_await_downs(active, deadline_ns)
                elif (pairp(msg) and al_eq(head(msg), sym("accept"))):
                    net.acr_tcp_close(nth(1, msg))
                    return acr_http__reaper_await_downs(active, deadline_ns)
                else:
                    return acr_http__reaper_await_downs(active, deadline_ns)

# Ends a reaper drain: in their original order, every request set aside while draining is re-queued, except
# that a concurrent stop's own drain request is answered at once (this drain has just covered it).
# local
# !caps: !actors
def acr_http__reaper_drain_finish[H](held: list[H]) -> bool:
    if (held is None):
        return True
    else:
        msg = (sym("held") if al_num_eq(0, 1) else head(held))
        if (pairp(msg) and al_eq(head(msg), sym("drain"))):
            send(nth(2, msg), [sym("reaper-drained"), self()])
        else:
            send(self(), msg)
        return acr_http__reaper_drain_finish(tail(held))

# Stop-time drain of a plain or HTTPS reaper (acr-http-stop): until pending distinct acceptors have reported
# 'drained (each after handing over its last accepted fd; acked lists them, so a repeated report never counts
# twice) or deadline-ns passes, every accepted socket still arriving is closed instead of served, and connection
# exits are tracked as usual. Other requests are set aside for reaper-drain-finish.
# Returns the updated active map.
# local
# !caps: (!io !actors)
def acr_http__reaper_drain[M, A, H](active: dict[Pid[M], int], pending: int, acked: list[A], deadline_ns: int, held: list[H]) -> dict[Pid[M], int]:
    rem_ms = al_div((deadline_ns - sys_time_ns()), 1000000)
    if ((pending <= 0) or (rem_ms <= 0)):
        acr_http__reaper_drain_finish(reverse(held))
        return active
    else:
        got = recv_timeout(rem_ms)
        if (got is None):
            acr_http__reaper_drain_finish(reverse(held))
            return active
        else:
            msg = tail(got)
            if (numberp(msg) and (not f64p(msg))):
                net.acr_tcp_close(msg)
                return acr_http__reaper_drain(active, pending, acked, deadline_ns, held)
            elif (pairp(msg) and (al_eq(head(msg), sym("accept")) or al_eq(head(msg), sym("accept-fd")))):
                net.acr_tcp_close(nth(1, msg))
                return acr_http__reaper_drain(active, pending, acked, deadline_ns, held)
            elif (pairp(msg) and al_eq(head(msg), sym("drained"))):
                from_ = nth(1, msg)
                if al_truthy(member(from_, acked)):
                    return acr_http__reaper_drain(active, pending, acked, deadline_ns, held)
                else:
                    return acr_http__reaper_drain(active, al_wrap((pending - 1)), cons(from_, acked), deadline_ns, held)
            elif (pairp(msg) and al_eq(head(msg), sym("closed"))):
                cpid = nth(1, msg)
                return acr_http__reaper_drain((map_del(active, cpid) if (cpid in active) else active), pending, acked, deadline_ns, held)
            elif (pairp(msg) and al_eq(head(msg), sym("down"))):
                cpid = nth(1, msg)
                if (cpid in active):
                    cfd = active.get(cpid)
                    if ((not al_eq(nth(2, msg), sym("normal"))) and (cfd >= 0)):
                        net.acr_tcp_close(cfd)
                    return acr_http__reaper_drain(map_del(active, cpid), pending, acked, deadline_ns, held)
                else:
                    return acr_http__reaper_drain(active, pending, acked, deadline_ns, held)
            else:
                return acr_http__reaper_drain(active, pending, acked, deadline_ns, cons(msg, held))

# Waits for the acceptor drain only once per reaper.
# local
# !caps: (!io !actors)
def acr_http__reaper_start_drain(active: dict[Pid[AcrHttp__HttpConnMsg], int], n: int, drained: bool) -> dict[Pid[AcrHttp__HttpConnMsg], int]:
    if al_truthy(drained):
        return active
    else:
        return acr_http__reaper_drain(active, n, None, (sys_time_ns() + 3000000000), None)

# Spawns connection actors and closes their sockets if they crash.
# local
# !caps: (!io !actors !e)
def acr_http__conn_reaper_loop[V](handler: Callable[[AcrHttp__HttpReq], dict[str, V]], cfg: Httpcfg, reaper_self: Pid[AcrHttp__HttpReaperMsg], active: dict[Pid[AcrHttp__HttpConnMsg], int], drained: bool) -> str:
    msg = recv()
    if ((numberp(msg) and (not f64p(msg))) or (pairp(msg) and al_eq(head(msg), sym("accept")))):
        cfd = (nth(1, msg) if pairp(msg) else msg)
        if al_truthy(drained):
            net.acr_tcp_close(cfd)
            return acr_http__conn_reaper_loop(handler, cfg, reaper_self, active, True)
        else:
            cpid = spawn((lambda : acr_http__conn_actor(cfd, handler, cfg, reaper_self)), None)
            monitor(cpid)
            return acr_http__conn_reaper_loop(handler, cfg, reaper_self, map_put(active, cpid, cfd), None)
    elif (pairp(msg) and al_eq(head(msg), sym("closed"))):
        cpid = nth(1, msg)
        next_active = (map_del(active, cpid) if (cpid in active) else active)
        return acr_http__conn_reaper_loop(handler, cfg, reaper_self, next_active, drained)
    elif (pairp(msg) and al_eq(head(msg), sym("down"))):
        cpid = nth(1, msg)
        reason = nth(2, msg)
        if (cpid in active):
            if (not al_eq(reason, sym("normal"))):
                net.acr_tcp_close(active.get(cpid))
            return acr_http__conn_reaper_loop(handler, cfg, reaper_self, map_del(active, cpid), drained)
        else:
            return acr_http__conn_reaper_loop(handler, cfg, reaper_self, active, drained)
    elif (pairp(msg) and al_eq(head(msg), sym("drain"))):
        next = acr_http__reaper_start_drain(active, nth(1, msg), drained)
        send(nth(2, msg), [sym("reaper-drained"), reaper_self])
        return acr_http__conn_reaper_loop(handler, cfg, reaper_self, next, True)
    elif (pairp(msg) and al_eq(head(msg), sym("stop"))):
        acr_http__reaper_kill_all(active, map_keys(active))
        acr_http__reaper_await_downs(active, (sys_time_ns() + 2000000000))
        send(nth(1, msg), [sym("reaper-stopped"), reaper_self])
        return sym("stopped")
    else:
        return acr_http__conn_reaper_loop(handler, cfg, reaper_self, active, drained)

# True once listener handle lfd has been closed (acr-http-stop closes every listener before its acceptors drain).
# A zero-byte read only borrows the handle, never touching the socket: "" while it is open, nil once closed.
# local
# !caps: !io
def acr_http__listener_closed_p(lfd: int) -> bool:
    return al_bool((net.acr_tcp_read_opt(lfd, 0, 0) is None))

# A drained acceptor holds no socket and only waits for the supervisor to terminate it.
# local
# !caps: !actors
def acr_http__acceptor_park() -> str:
    _m = recv()
    return acr_http__acceptor_park()

# Supervised TCP accept loop forwarding each accepted client fd to the connection reaper. It drains on its own
# once its listener is closed: every fd it accepted has then been handed over, so it reports (drained self) to
# the reaper behind its last fd and parks, and the supervisor's stop never kills it while it holds a socket.
# local
# !caps: (!io !actors)
def acr_http__accept_loop_actor(lfd: int, reaper: Pid[AcrHttp__HttpReaperMsg], poll_ms: int) -> str:
    __xar_t18_tmp697 = net.acr_tcp_accept_opt(lfd, poll_ms)
    if (__xar_t18_tmp697 is None):
        if al_truthy(acr_http__listener_closed_p(lfd)):
            send(reaper, cons(sym("drained"), cons(self(), None)))
            return acr_http__acceptor_park()
        else:
            return acr_http__accept_loop_actor(lfd, reaper, poll_ms)
    else:
        cfd = __xar_t18_tmp697
        send(reaper, cfd)
        return acr_http__accept_loop_actor(lfd, reaper, poll_ms)

# Closes every listener acquired by this server, including partial groups on bind failure.
# local
# !caps: !io
def acr_http__close_http_listeners(listeners: list[int]) -> bool:
    if (listeners is None):
        return True
    else:
        net.acr_tcp_close(head(listeners))
        return acr_http__close_http_listeners(tail(listeners))

# Binds the rest of a reuseport group to the first socket's address and actual port.
# local
# !caps: !io
def acr_http__bind_http_listeners(port: int, remaining: int, listeners: list[int]) -> list[int]:
    if (remaining <= 0):
        return reverse(listeners)
    else:
        __xar_t18_tmp697 = net.acr_tcp_listen_reuseport_opt(port)
        if (__xar_t18_tmp697 is None):
            acr_http__close_http_listeners(listeners)
            return None
        else:
            lp = __xar_t18_tmp697
            return acr_http__bind_http_listeners(port, al_wrap((remaining - 1)), cons(head(lp), listeners))

# Repeats a shared listener for concurrent accept actors without binding the port again.
# local
def acr_http__http_shared_listeners(fd: int, n: int) -> list[int]:
    if (n <= 0):
        return None
    else:
        return cons(fd, acr_http__http_shared_listeners(fd, al_wrap((n - 1))))

# Builds supervisor specs for all listeners so shutdown covers the entire group; each listener child gets a
# distinct id (http-listener-<i>) because the supervisor rejects duplicate child ids.
# Each spec carries the listener's accept-actor thunk, so the supervisor starts it statically.
# local
# !caps: (!io !actors !e)
def acr_http__http_listener_specs(listeners: list[int], reaper: Pid[AcrHttp__HttpReaperMsg], poll_ms: int, idx: int) -> list[Any]:
    if (listeners is None):
        result = None
    else:
        result = cons(
            sup.acr_child_spec(
                string_to_symbol(("http-listener-" + str(idx))),
                (lambda : acr_http__accept_loop_actor(head(listeners), reaper, poll_ms))
            ),
            acr_http__http_listener_specs(tail(listeners), reaper, poll_ms, al_wrap((idx + 1)))
        )
    assert al_truthy(sup.childspec(sym, sym, _bange)), "ensures"
    return result

# Build an HttpCfg record from optional startup options.
# local
def acr_http__build_http_cfg(opts: AcrHttp__HttpStartOpts | None) -> Httpcfg:
    __xar_t18_tmp697 = opts
    if (__xar_t18_tmp697 is None):
        return {
            sym(":read-timeout-ms"): 15000,
            sym(":write-timeout-ms"): 15000,
            sym(":max-header-bytes"): 65536,
            sym(":max-body-bytes"): 16777216,
            sym(":max-keep-alive-requests"): 1000
        }
    else:
        __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
        __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":read-timeout-ms")) if al_truthy(__xar_t18_tmp698) else None)
        __xar_t18_tmp700 = (
            ((sym(":read-timeout-ms") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
            if al_truthy(__xar_t18_tmp698)
            else None
        )
        __xar_t18_tmp701 = ((__xar_t18_tmp697).get(sym(":write-timeout-ms")) if al_truthy(__xar_t18_tmp698) else None)
        __xar_t18_tmp702 = (
            ((sym(":write-timeout-ms") in __xar_t18_tmp697) if (__xar_t18_tmp701 is None) else True)
            if al_truthy(__xar_t18_tmp698)
            else None
        )
        __xar_t18_tmp703 = ((__xar_t18_tmp697).get(sym(":max-header-bytes")) if al_truthy(__xar_t18_tmp698) else None)
        __xar_t18_tmp704 = (
            ((sym(":max-header-bytes") in __xar_t18_tmp697) if (__xar_t18_tmp703 is None) else True)
            if al_truthy(__xar_t18_tmp698)
            else None
        )
        __xar_t18_tmp705 = ((__xar_t18_tmp697).get(sym(":max-body-bytes")) if al_truthy(__xar_t18_tmp698) else None)
        __xar_t18_tmp706 = (
            ((sym(":max-body-bytes") in __xar_t18_tmp697) if (__xar_t18_tmp705 is None) else True)
            if al_truthy(__xar_t18_tmp698)
            else None
        )
        __xar_t18_tmp707 = (
            (__xar_t18_tmp697).get(sym(":max-keep-alive-requests"))
            if al_truthy(__xar_t18_tmp698)
            else None
        )
        __xar_t18_tmp708 = (
            ((sym(":max-keep-alive-requests") in __xar_t18_tmp697) if (__xar_t18_tmp707 is None) else True)
            if al_truthy(__xar_t18_tmp698)
            else None
        )
        if al_truthy(__xar_t18_tmp698):
            __xar_t18_tmp709 = (__xar_t18_tmp699 if al_truthy(__xar_t18_tmp700) else 15000)
            __xar_t18_tmp710 = (__xar_t18_tmp701 if al_truthy(__xar_t18_tmp702) else 15000)
            __xar_t18_tmp711 = (__xar_t18_tmp703 if al_truthy(__xar_t18_tmp704) else 65536)
            __xar_t18_tmp712 = (__xar_t18_tmp705 if al_truthy(__xar_t18_tmp706) else 16777216)
            __xar_t18_tmp713 = (__xar_t18_tmp707 if al_truthy(__xar_t18_tmp708) else 1000)
            rd = __xar_t18_tmp709
            wr = __xar_t18_tmp710
            mh = __xar_t18_tmp711
            mb = __xar_t18_tmp712
            mk = __xar_t18_tmp713
            return {
                sym(":read-timeout-ms"): rd,
                sym(":write-timeout-ms"): wr,
                sym(":max-header-bytes"): mh,
                sym(":max-body-bytes"): mb,
                sym(":max-keep-alive-requests"): mk
            }
        else:
            return raise_err("Match failure")

# Acquires all listeners before starting actors, returning nil if any bind fails.
# local
# !caps: (!io !actors !e)
def acr_http__http_start_impl[V](port: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], opts: AcrHttp__HttpStartOpts | None, n: int, reuseport: bool) -> AcrHttp__HttpServerHandle | None:
    __xar_t18_tmp697 = (
        net.acr_tcp_listen_reuseport_opt(port)
        if al_truthy(reuseport)
        else net.acr_tcp_listen_opt(port)
    )
    if (__xar_t18_tmp697 is None):
        return None
    else:
        lp = __xar_t18_tmp697
        lfd = head(lp)
        bound_port = tail(lp)
        listeners = (
            acr_http__bind_http_listeners((al_wrap((0 - bound_port)) if (port < 0) else bound_port), al_wrap((n - 1)), [lfd])
            if al_truthy(reuseport)
            else [lfd]
        )
        accept_listeners = (listeners if al_truthy(reuseport) else acr_http__http_shared_listeners(lfd, n))
        if (listeners is None):
            return None
        else:
            cfg = acr_http__build_http_cfg(opts)
            poll_ms = (
                lambda __xar_t18_tmp697_2:
                    (
                        lambda __xar_t18_tmp698:
                            (
                                lambda __xar_t18_tmp699:
                                    (
                                        lambda __xar_t18_tmp700:
                                            (
                                                (
                                                    lambda __xar_t18_tmp701:
                                                        (lambda p: p)(__xar_t18_tmp701)
                                                )((__xar_t18_tmp699 if al_truthy(__xar_t18_tmp700) else 200))
                                                if al_truthy(__xar_t18_tmp698)
                                                else 200
                                            )
                                    )((
                                            ((sym(":accept-poll-ms") in __xar_t18_tmp697_2) if (__xar_t18_tmp699 is None) else True)
                                            if al_truthy(__xar_t18_tmp698)
                                            else None
                                        ))
                            )(((__xar_t18_tmp697_2).get(sym(":accept-poll-ms")) if al_truthy(__xar_t18_tmp698) else None))
                    )((isinstance(__xar_t18_tmp697_2, dict)))
            )(opts)
            reaper: Pid[AcrHttp__HttpReaperMsg] = spawn((lambda : acr_http__conn_reaper_loop(handler, cfg, self(), {}, None)), None)
            specs = acr_http__http_listener_specs(accept_listeners, reaper, poll_ms, 0)
            sup_pid = sup.start_supervisor_typed_opts(sym("one-for-one"), specs, 100, 60)
            handle = {
                sym(":lfd"): lfd,
                sym(":listeners"): listeners,
                sym(":port"): bound_port,
                sym(":sup"): sup_pid,
                sym(":reaper"): reaper,
                sym(":acceptors"): al_len(accept_listeners)
            }
            __xar_msg = recv_timeout(5000)  # recv-match
            if __xar_msg is None:
                acr_http__acr_http_stop(handle)
                return None
            else:
                __xar_m = __xar_msg[1]
                match __xar_m:
                    case [_xa_m0, p, _] if (_xa_m0 == sym("sup-ready") and al_equal(p, sup_pid)):
                        return handle

# Starts an exclusive HTTP server with concurrent acceptors sharing one listener by default.
# :reuseport t explicitly permits kernel port sharing; :acceptors sets the count (1..16).
# !caps: (!io !actors !e)
def acr_http__acr_http_start[V](port: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], opts: AcrHttp__HttpStartOpts | None) -> AcrHttp__HttpServerHandle | None:
    def_n = (1 if (port < 0) else 4)
    __xar_t18_tmp697 = opts
    if (__xar_t18_tmp697 is None):
        return acr_http__http_start_impl(port, handler, opts, def_n, None)
    else:
        __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
        __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":acceptors")) if al_truthy(__xar_t18_tmp698) else None)
        __xar_t18_tmp700 = (
            ((sym(":acceptors") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
            if al_truthy(__xar_t18_tmp698)
            else None
        )
        __xar_t18_tmp701 = ((__xar_t18_tmp697).get(sym(":reuseport")) if al_truthy(__xar_t18_tmp698) else None)
        __xar_t18_tmp702 = (
            ((sym(":reuseport") in __xar_t18_tmp697) if (__xar_t18_tmp701 is None) else True)
            if al_truthy(__xar_t18_tmp698)
            else None
        )
        if al_truthy(__xar_t18_tmp698):
            __xar_t18_tmp703 = (__xar_t18_tmp699 if al_truthy(__xar_t18_tmp700) else def_n)
            __xar_t18_tmp704 = (__xar_t18_tmp701 if al_truthy(__xar_t18_tmp702) else None)
            n = __xar_t18_tmp703
            reuseport = __xar_t18_tmp704
            return acr_http__http_start_impl(port, handler, opts, (1 if (n < 1) else (16 if (n > 16) else n)), reuseport)
        else:
            return raise_err("Match failure")

# Starts a green-actor HTTP/1.1 server on port with default options, returning a server handle record.
# !caps: (!io !actors !e)
def acr_http__acr_http_listen[V](port: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]]) -> AcrHttp__HttpServerHandle | None:
    return acr_http__acr_http_start(port, handler, {})

# Alias for acr-http-listen starting a green-actor HTTP/1.1 server on port with default options.
# !caps: (!io !actors !e)
def acr_http__acr_http_serve[V](port: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]]) -> AcrHttp__HttpServerHandle | None:
    return acr_http__acr_http_start(port, handler, {})

# Returns the bound TCP port number of a running HTTP server handle.
def acr_http__acr_http_port(handle: AcrHttp__HttpServerHandle | None) -> int:
    __xar_t18_tmp697 = handle
    if (__xar_t18_tmp697 is None):
        raise RuntimeError("acr-http-port: nil server handle")
    else:
        __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
        __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":port")) if al_truthy(__xar_t18_tmp698) else None)
        __xar_t18_tmp700 = (
            ((sym(":port") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
            if al_truthy(__xar_t18_tmp698)
            else None
        )
        if (al_truthy(__xar_t18_tmp698) and al_truthy(__xar_t18_tmp700)):
            port = __xar_t18_tmp699
            return port
        else:
            return raise_err("Match failure")

# Consumes one queued (tag from) acknowledgement if present so stop leaves no stale replies in the caller mailbox.
# local
# !caps: !actors
def acr_http__stop_drain_reply[P](tag: str, from_: P) -> bool:
    __xar_msg = recv_timeout(0)  # recv-match
    if __xar_msg is None:
        return None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case [k, pid] if (al_eq(k, tag) and al_equal(pid, from_)):
                return True

# Awaits the monitored child rather than its optional protocol acknowledgement.
# local
# !caps: !actors
def acr_http__stop_await_down[P](child: P) -> bool:
    __xar_msg = recv_timeout(5000)  # recv-match
    if __xar_msg is None:
        return None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case [_xa_m0, pid, _] if (_xa_m0 == sym("down") and al_equal(pid, child)):
                return True

# Drain accepts before shutdown, then monitor both children so concurrent or repeated stops do not wait on timeouts.
# !caps: (!io !actors)
def acr_http__acr_http_stop(handle: AcrHttp__HttpServerHandle | None) -> bool:
    __xar_t18_tmp697 = handle
    if (__xar_t18_tmp697 is None):
        return None
    else:
        __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
        __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":sup")) if al_truthy(__xar_t18_tmp698) else None)
        __xar_t18_tmp700 = (
            ((sym(":sup") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
            if al_truthy(__xar_t18_tmp698)
            else None
        )
        __xar_t18_tmp701 = (__xar_t18_tmp700 if al_truthy(__xar_t18_tmp698) else None)
        __xar_t18_tmp702 = ((__xar_t18_tmp697).get(sym(":lfd")) if al_truthy(__xar_t18_tmp701) else None)
        __xar_t18_tmp703 = (
            ((sym(":lfd") in __xar_t18_tmp697) if (__xar_t18_tmp702 is None) else True)
            if al_truthy(__xar_t18_tmp701)
            else None
        )
        __xar_t18_tmp704 = (__xar_t18_tmp703 if al_truthy(__xar_t18_tmp701) else None)
        __xar_t18_tmp705 = ((__xar_t18_tmp697).get(sym(":reaper")) if al_truthy(__xar_t18_tmp704) else None)
        __xar_t18_tmp706 = (
            ((sym(":reaper") in __xar_t18_tmp697) if (__xar_t18_tmp705 is None) else True)
            if al_truthy(__xar_t18_tmp704)
            else None
        )
        __xar_t18_tmp707 = (__xar_t18_tmp706 if al_truthy(__xar_t18_tmp704) else None)
        __xar_t18_tmp708 = ((__xar_t18_tmp697).get(sym(":acceptors")) if al_truthy(__xar_t18_tmp707) else None)
        __xar_t18_tmp709 = (
            ((sym(":acceptors") in __xar_t18_tmp697) if (__xar_t18_tmp708 is None) else True)
            if al_truthy(__xar_t18_tmp707)
            else None
        )
        if al_truthy(__xar_t18_tmp707):
            __xar_t18_tmp710 = (__xar_t18_tmp708 if al_truthy(__xar_t18_tmp709) else 1)
            sup_pid = __xar_t18_tmp699
            lfd = __xar_t18_tmp702
            reaper = __xar_t18_tmp705
            acceptors = __xar_t18_tmp710
            me: Pid[sup.Supnotice] = self()
            monitor(reaper)
            send(reaper, cons(sym("drain"), cons(acceptors, cons(me, None))))
            __xar_t18_tmp697_2 = handle
            __xar_t18_tmp698_2 = (isinstance(__xar_t18_tmp697_2, dict))
            __xar_t18_tmp699_2 = ((__xar_t18_tmp697_2).get(sym(":listeners")) if al_truthy(__xar_t18_tmp698_2) else None)
            __xar_t18_tmp700_2 = (
                ((sym(":listeners") in __xar_t18_tmp697_2) if (__xar_t18_tmp699_2 is None) else True)
                if al_truthy(__xar_t18_tmp698_2)
                else None
            )
            if (al_truthy(__xar_t18_tmp698_2) and al_truthy(__xar_t18_tmp700_2)):
                ls = __xar_t18_tmp699_2
                acr_http__close_http_listeners(ls)
            else:
                net.acr_tcp_close(lfd)
            reaper_dead = (
                lambda __xar_msg:
                    (
                        None
                        if (__xar_msg is None)
                        else (
                            lambda __xar_m:
                                (
                                    (lambda p: None)(head(tail(__xar_m)))
                                    if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("reaper-drained")) and (is_pair(tail(__xar_m)) and True and (tail(tail(__xar_m)) is None))) and (lambda p: al_equal(p, reaper))(head(tail(__xar_m))))
                                    else (
                                        (lambda p: True)(head(tail(__xar_m)))
                                        if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, reaper))(head(tail(__xar_m))))
                                        else None
                                    )
                                )
                        )(__xar_msg[1])
                    )
            )(recv_timeout(5000))
            monitor(sup_pid)
            send(sup_pid, cons(sym("stop"), cons(me, None)))
            acr_http__stop_await_down(sup_pid)
            acr_http__stop_drain_reply(sym("sup-stopped"), sup_pid)
            if al_truthy(reaper_dead):
                None
            else:
                send(reaper, cons(sym("stop"), cons(me, None)))
                acr_http__stop_await_down(reaper)
                acr_http__stop_drain_reply(sym("reaper-stopped"), reaper)
            acr_http__stop_drain_reply(sym("reaper-drained"), reaper)
            return True
        else:
            return raise_err("Match failure")

# Upgrade a parsed HTTPS request into HttpReq with its effective keep-alive flag and TLS gate binding.
# local
def acr_http__https_bind_req(req: AcrHttp__HttpReq, ka: bool, owner: Pid[AcrHttp__TlsGateAns], gate: Pid[AcrHttp__TlsGateCmd], epoch: int) -> AcrHttp__HttpReq:
    r1 = (req if al_eq(req.get(sym(":keep-alive")), ka) else map_put(req, sym(":keep-alive"), ka))
    return map_put(map_put(map_put(r1, sym(":tls-owner"), owner), sym(":tls-gate"), gate), sym(":tls-epoch"), epoch)

# Serves sequential keep-alive requests over one TLS 1.3 connection, closing each request's epoch at the
# connection's TLS gate (spawned with the first request) before writing: its own state only on 'free, the
# gate's final state on 'done, nothing otherwise. Returns the TLSConnection for close_notify, or nil.
# local
# !caps: (!io !actors !e)
def acr_http__https_conn_serve_loop[V](conn: tls.Tlsconnection, buf: str, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], cfg: Httpcfg, rem_reqs: int, gate0: Pid[AcrHttp__TlsGateCmd] | None, epoch: int) -> tls.Tlsconnection | None:
    if (rem_reqs <= 0):
        return conn
    else:
        rr = tls_read_http_request(conn, buf, cfg)
        req0 = al_at(rr, 2)
        c1 = al_at(rr, 4)
        if ((not al_eq(al_at(rr, 0), sym("ok"))) or (req0 is None)):
            tag = al_at(rr, 0)
            if al_eq(tag, sym("too-large")):
                return acr_http__tls_write_http_response(c1, acr_http__acr_http_text(431, "Request Header Fields Too Large"), None, None)
            elif al_eq(tag, sym("body-too-large")):
                return acr_http__tls_write_http_response(c1, acr_http__acr_http_text(413, "Content Too Large"), None, None)
            elif al_eq(tag, sym("bad-request")):
                return acr_http__tls_write_http_response(c1, acr_http__acr_http_text(400, "Bad Request"), None, None)
            else:
                return c1
        else:
            __xar_t18_tmp697 = req0
            __xar_t18_tmp698 = (isinstance(__xar_t18_tmp697, dict))
            __xar_t18_tmp699 = ((__xar_t18_tmp697).get(sym(":keep-alive")) if al_truthy(__xar_t18_tmp698) else None)
            __xar_t18_tmp700 = (
                ((sym(":keep-alive") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
                if al_truthy(__xar_t18_tmp698)
                else None
            )
            __xar_t18_tmp701 = (__xar_t18_tmp700 if al_truthy(__xar_t18_tmp698) else None)
            __xar_t18_tmp702 = ((__xar_t18_tmp697).get(sym(":method")) if al_truthy(__xar_t18_tmp701) else None)
            __xar_t18_tmp703 = (
                ((sym(":method") in __xar_t18_tmp697) if (__xar_t18_tmp702 is None) else True)
                if al_truthy(__xar_t18_tmp701)
                else None
            )
            if (al_truthy(__xar_t18_tmp701) and al_truthy(__xar_t18_tmp703)):
                req_ka = __xar_t18_tmp699
                method = __xar_t18_tmp702
                me: Pid[AcrHttp__TlsGateAns] = self()
                gate = (
                    lambda __xar_t18_tmp697_2:
                        (
                            acr_http__tls_gate_spawn(me)
                            if (__xar_t18_tmp697_2 is None)
                            else (lambda g: g)(__xar_t18_tmp697_2)
                        )
                )(gate0)
                next_buf = al_at(rr, 3)
                ka = (al_bool((rem_reqs > 1)) if al_truthy(req_ka) else None)
                req = acr_http__https_bind_req(req0, ka, me, gate, epoch)
                head_p = al_equal(method, "HEAD")
                resp = handler(req)
                tmo = cfg.get(sym(":write-timeout-ms"))
                nonce = sys_time_ns()
                closed = acr_http__tls_gate_request(gate, AcrHttp__TlsGateClose(me, epoch, nonce), epoch, nonce, (tmo if (tmo > 0) else 15000), acr_http__tls_conn_fd(c1))
                outcome = al_at(closed, 0)
                if al_eq(outcome, sym("done")):
                    __xar_t18_tmp697_2 = al_at(closed, 1)
                    if (__xar_t18_tmp697_2 is None):
                        return None
                    else:
                        cf = __xar_t18_tmp697_2
                        if (al_truthy(ka) and
                            al_truthy(al_at(closed, 2)) and
                            mapp(resp) and
                            (sym(":streamed") in resp) and
                            (not (resp.get(sym(":streamed")) is None)) and
                            (sym(":keep-alive") in resp) and
                            (not (resp.get(sym(":keep-alive")) is None))):
                            return acr_http__https_conn_serve_loop(cf, next_buf, handler, cfg, al_wrap((rem_reqs - 1)), gate, al_wrap((epoch + 1)))
                        else:
                            return cf
                elif (not al_eq(outcome, sym("free"))):
                    return None
                elif (not mapp(resp)):
                    return acr_http__tls_write_http_response(c1, acr_http__acr_http_text(500, "Invalid Handler Response"), None, None)
                elif ((sym(":streamed") in resp) and (not (resp.get(sym(":streamed")) is None))):
                    return None
                else:
                    s0 = (resp.get(sym(":status")) if (sym(":status") in resp) else 200)
                    status = (s0 if (al_truthy(fixnump(s0)) and (s0 >= 100) and (s0 <= 999)) else 200)
                    h0 = (resp.get(sym(":headers")) if (sym(":headers") in resp) else None)
                    hdrs = (acr_http__coerce_resp_hdrs(h0) if mapp(h0) else {})
                    b0 = (resp.get(sym(":body")) if (sym(":body") in resp) else "")
                    body = (b0 if stringp(b0) else "")
                    ka2 = (
                        (
                            al_bool((not al_truthy(status_interim_p(status)))) and
                            al_bool((not al_truthy(hdrs_closes_conn_p(hdrs))))
                        )
                        if al_truthy(ka)
                        else None
                    )
                    __xar_t18_tmp697_2 = acr_http__tls_write_http_response_parts(c1, status, hdrs, body, ka2, head_p)
                    if (__xar_t18_tmp697_2 is None):
                        return None
                    else:
                        c2 = __xar_t18_tmp697_2
                        if al_truthy(ka2):
                            return acr_http__https_conn_serve_loop(c2, next_buf, handler, cfg, al_wrap((rem_reqs - 1)), gate, al_wrap((epoch + 1)))
                        else:
                            return c2
            else:
                return raise_err("Match failure")

# Per-connection green actor for HTTPS: runs the TLS 1.3 handshake on the raw socket the reaper
# already tracks (so one slow or idle client blocks only itself, never the accept loop), then serves
# keep-alive requests, sends close_notify, lingers over unanswered input, closes, and notifies the reaper.
# local
# !caps: (!io !fs-ro !actors !e)
def acr_http__https_conn_actor[V](cfd: int, tcfg: tls.Tlsservercfg | None, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], cfg: Httpcfg, hs_tmo: int, reaper: Pid[AcrHttp__HttpsReaperMsg]) -> str:
    __xar_t18_tmp697 = (
        lambda __xar_t18_tmp697:
            (
                None
                if (__xar_t18_tmp697 is None)
                else (lambda tc: tls.acr_tls_accept_fd_opts(cfd, tc, hs_tmo))(__xar_t18_tmp697)
            )
    )(tcfg)
    if (__xar_t18_tmp697 is None):
        net.acr_tcp_close(cfd)
        send(reaper, cons(sym("closed"), cons(self(), None)))
        return sym("bad-handshake")
    else:
        conn = __xar_t18_tmp697
        __xar_t18_tmp697_2 = acr_http__https_conn_serve_loop(conn, "", handler, cfg, cfg.get(sym(":max-keep-alive-requests")), None, 1)
        if (__xar_t18_tmp697_2 is None):
            None
        else:
            final_conn = __xar_t18_tmp697_2
            tls.acr_tls_close_notify(final_conn)
            acr_http__linger_drain(cfd, 20)
        net.acr_tcp_close(cfd)
        send(reaper, cons(sym("closed"), cons(self(), None)))
        return sym("ok")

# Wait for 'down from every killed HTTPS connection actor (or deadline), closing any late accepted sockets.
# local
# !caps: (!io !actors)
def acr_http__https_reaper_await_downs(active: dict[Pid[AcrHttp__HttpConnMsg], int], deadline_ns: int) -> bool:
    if al_num_eq(al_len(active), 0):
        return True
    else:
        rem_ms = al_div((deadline_ns - sys_time_ns()), 1000000)
        if (rem_ms <= 0):
            return None
        else:
            __xar_t18_tmp697 = recv_timeout(rem_ms)
            if (__xar_t18_tmp697 is None):
                return None
            else:
                got = __xar_t18_tmp697
                msg = tail(got)
                if (pairp(msg) and al_eq(head(msg), sym("down"))):
                    cpid = nth(1, msg)
                    return acr_http__https_reaper_await_downs((map_del(active, cpid) if (al_truthy(pidp(cpid)) and (cpid in active)) else active), deadline_ns)
                elif (pairp(msg) and al_eq(head(msg), sym("accept-fd"))):
                    net.acr_tcp_close(nth(1, msg))
                    return acr_http__https_reaper_await_downs(active, deadline_ns)
                else:
                    return acr_http__https_reaper_await_downs(active, deadline_ns)

# Connection spawner & crash-cleanup reaper for HTTPS connections. Tracks only raw TCP fds (never TLS seq state),
# so cleanup cannot reuse an AEAD nonce; each TLS gate monitors its connection actor and ends with it.
# local
# !caps: (!io !fs-ro !actors !e)
def acr_http__https_reaper_loop[V](tcfg: tls.Tlsservercfg | None, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], cfg: Httpcfg, hs_tmo: int, reaper_self: Pid[AcrHttp__HttpsReaperMsg], active: dict[Pid[AcrHttp__HttpConnMsg], int], drained: bool) -> str:
    msg = recv()
    if (pairp(msg) and al_eq(head(msg), sym("accept-fd"))):
        cfd = nth(1, msg)
        if al_truthy(drained):
            net.acr_tcp_close(cfd)
            return acr_http__https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, active, drained)
        else:
            cpid = spawn((lambda : acr_http__https_conn_actor(cfd, tcfg, handler, cfg, hs_tmo, reaper_self)), None)
            monitor(cpid)
            return acr_http__https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, map_put(active, cpid, cfd), drained)
    elif (pairp(msg) and al_eq(head(msg), sym("closed"))):
        cpid = nth(1, msg)
        next_active = (map_del(active, cpid) if (cpid in active) else active)
        return acr_http__https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, next_active, drained)
    elif (pairp(msg) and al_eq(head(msg), sym("down"))):
        cpid = nth(1, msg)
        reason = nth(2, msg)
        if (cpid in active):
            if (not al_eq(reason, sym("normal"))):
                net.acr_tcp_close(active.get(cpid))
            return acr_http__https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, map_del(active, cpid), drained)
        else:
            return acr_http__https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, active, drained)
    elif (pairp(msg) and al_eq(head(msg), sym("drain"))):
        next = acr_http__reaper_start_drain(active, nth(1, msg), drained)
        send(nth(2, msg), [sym("reaper-drained"), reaper_self])
        return acr_http__https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, next, True)
    elif (pairp(msg) and al_eq(head(msg), sym("stop"))):
        acr_http__reaper_kill_all(active, map_keys(active))
        acr_http__https_reaper_await_downs(active, (sys_time_ns() + 2000000000))
        send(nth(1, msg), [sym("reaper-stopped"), reaper_self])
        return sym("stopped")
    else:
        return acr_http__https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, active, drained)

# Supervised TCP accept loop handing each accepted socket to the HTTPS reaper. Only the raw accept
# happens here: the TLS handshake runs in the per-connection actor, so an idle or stalled client
# cannot hold up every other connection for the handshake timeout. Drains like accept-loop-actor.
# local
# !caps: (!io !actors)
def acr_http__https_accept_loop_actor(lfd: int, reaper: Pid[AcrHttp__HttpsReaperMsg], poll_ms: int) -> str:
    __xar_t18_tmp697 = net.acr_tcp_accept_opt(lfd, poll_ms)
    if (__xar_t18_tmp697 is None):
        if al_truthy(acr_http__listener_closed_p(lfd)):
            send(reaper, cons(sym("drained"), cons(self(), None)))
            return acr_http__acceptor_park()
        else:
            return acr_http__https_accept_loop_actor(lfd, reaper, poll_ms)
    else:
        cfd = __xar_t18_tmp697
        send(reaper, cons(sym("accept-fd"), cons(cfd, None)))
        return acr_http__https_accept_loop_actor(lfd, reaper, poll_ms)

# Bind and supervise HTTPS once the shared TLS configuration has been validated.
# local
# !caps: (!io !fs-ro !actors !e)
def acr_http__https_start_impl[V](port: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], tcfg: tls.Tlsservercfg, opts: AcrHttp__HttpStartOpts | None) -> AcrHttp__HttpServerHandle | None:
    __xar_t18_tmp697 = net.acr_tcp_listen_opt(port)
    if (__xar_t18_tmp697 is None):
        return None
    else:
        lp = __xar_t18_tmp697
        lfd = head(lp)
        bound_port = tail(lp)
        cfg = acr_http__build_http_cfg(opts)
        rd_tmo = cfg.get(sym(":read-timeout-ms"))
        hs_tmo = (
            lambda __xar_t18_tmp697_2:
                (
                    lambda __xar_t18_tmp698:
                        (
                            lambda __xar_t18_tmp699:
                                (
                                    lambda __xar_t18_tmp700:
                                        (
                                            (
                                                lambda __xar_t18_tmp701:
                                                    (lambda h: h)(__xar_t18_tmp701)
                                            )((__xar_t18_tmp699 if al_truthy(__xar_t18_tmp700) else rd_tmo))
                                            if al_truthy(__xar_t18_tmp698)
                                            else rd_tmo
                                        )
                                )((
                                        ((sym(":handshake-timeout-ms") in __xar_t18_tmp697_2) if (__xar_t18_tmp699 is None) else True)
                                        if al_truthy(__xar_t18_tmp698)
                                        else None
                                    ))
                        )((
                                (__xar_t18_tmp697_2).get(sym(":handshake-timeout-ms"))
                                if al_truthy(__xar_t18_tmp698)
                                else None
                            ))
                )((isinstance(__xar_t18_tmp697_2, dict)))
        )(opts)
        poll_ms = (
            lambda __xar_t18_tmp697_2:
                (
                    lambda __xar_t18_tmp698:
                        (
                            lambda __xar_t18_tmp699:
                                (
                                    lambda __xar_t18_tmp700:
                                        (
                                            (
                                                lambda __xar_t18_tmp701:
                                                    (lambda p: p)(__xar_t18_tmp701)
                                            )((__xar_t18_tmp699 if al_truthy(__xar_t18_tmp700) else 200))
                                            if al_truthy(__xar_t18_tmp698)
                                            else 200
                                        )
                                )((
                                        ((sym(":accept-poll-ms") in __xar_t18_tmp697_2) if (__xar_t18_tmp699 is None) else True)
                                        if al_truthy(__xar_t18_tmp698)
                                        else None
                                    ))
                        )(((__xar_t18_tmp697_2).get(sym(":accept-poll-ms")) if al_truthy(__xar_t18_tmp698) else None))
                )((isinstance(__xar_t18_tmp697_2, dict)))
        )(opts)
        reaper: Pid[AcrHttp__HttpsReaperMsg] = spawn((lambda : acr_http__https_reaper_loop(tcfg, handler, cfg, hs_tmo, self(), {}, None)), None)
        specs = [
            sup.acr_child_spec(
                sym("https-listener"),
                (lambda : acr_http__https_accept_loop_actor(lfd, reaper, poll_ms))
            )
        ]
        sup_pid = sup.start_supervisor_typed_opts(sym("one-for-one"), specs, 100, 60)
        _ready = (
            lambda __xar_msg:
                (
                    sym("timeout")
                    if (__xar_msg is None)
                    else (
                        lambda __xar_m:
                            (
                                (lambda p: sym("ok"))(head(tail(__xar_m)))
                                if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("sup-ready")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, sup_pid))(head(tail(__xar_m))))
                                else None
                            )
                    )(__xar_msg[1])
                )
        )(recv_timeout(5000))
        return {
            sym(":lfd"): lfd,
            sym(":port"): bound_port,
            sym(":sup"): sup_pid,
            sym(":reaper"): reaper,
            sym(":acceptors"): 1
        }

# Starts a supervised green-actor HTTPS (TLS 1.3) server on port with handler, Ed25519 cert/seed, and opts.
# Returned server handle works with acr-http-port and acr-http-stop.
# !caps: (!io !fs-ro !actors !e)
def acr_http__acr_https_serve_opts[V](port: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], cert_der: str, priv_seed: str, opts: AcrHttp__HttpStartOpts | None) -> AcrHttp__HttpServerHandle | None:
    tickets = (
        lambda __xar_t18_tmp697:
            (
                lambda __xar_t18_tmp698:
                    (
                        lambda __xar_t18_tmp699:
                            (
                                lambda __xar_t18_tmp700:
                                    (
                                        (
                                            lambda __xar_t18_tmp701:
                                                (lambda enabled: enabled)(__xar_t18_tmp701)
                                        )((__xar_t18_tmp699 if al_truthy(__xar_t18_tmp700) else None))
                                        if al_truthy(__xar_t18_tmp698)
                                        else None
                                    )
                            )((
                                    ((sym(":tls-session-tickets") in __xar_t18_tmp697) if (__xar_t18_tmp699 is None) else True)
                                    if al_truthy(__xar_t18_tmp698)
                                    else None
                                ))
                    )(((__xar_t18_tmp697).get(sym(":tls-session-tickets")) if al_truthy(__xar_t18_tmp698) else None))
            )((isinstance(__xar_t18_tmp697, dict)))
    )(opts)
    topts = ({sym("session-tickets"): "true"} if al_truthy(tickets) else {})
    __xar_t18_tmp697 = tls.acr_tls_server_cfg_opts(cert_der, priv_seed, topts)
    if (__xar_t18_tmp697 is None):
        return None
    else:
        tcfg = __xar_t18_tmp697
        return acr_http__https_start_impl(port, handler, tcfg, opts)

# Starts a supervised green-actor HTTPS (TLS 1.3) server on port with default options.
# !caps: (!io !fs-ro !actors !e)
def acr_http__acr_https_serve[V](port: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], cert_der: str, priv_seed: str) -> AcrHttp__HttpServerHandle | None:
    return acr_http__acr_https_serve_opts(port, handler, cert_der, priv_seed, {})

# Starts a supervised HTTPS server dispatching routes via acr-http-router with custom options.
# !caps: (!io !fs-ro !actors !dyn)
def acr_http__acr_https_serve_routes_opts[E](port: int, routes: list[E], cert_der: str, priv_seed: str, opts: AcrHttp__HttpStartOpts | None) -> AcrHttp__HttpServerHandle | None:
    return acr_http__acr_https_serve_opts(port, acr_http__acr_http_router(routes), cert_der, priv_seed, opts)

# Starts a supervised HTTPS server dispatching routes via acr-http-router with default options.
# !caps: (!io !fs-ro !actors !dyn)
def acr_http__acr_https_serve_routes[E](port: int, routes: list[E], cert_der: str, priv_seed: str) -> AcrHttp__HttpServerHandle | None:
    return acr_http__acr_https_serve_opts(port, acr_http__acr_http_router(routes), cert_der, priv_seed, {})

# Performs an HTTP/1.1 request to host:port with method, path, headers map, body, and timeout-ms.
# Supports Content-Length and Transfer-Encoding: chunked responses; returns HttpClientResp or nil.
# Returns nil without connecting when method is not a token or path/host hold SP, CTL, or DEL bytes,
# so caller-supplied strings can never inject extra header lines or a second pipelined request.
# !caps: !io
def acr_http__acr_http_request[K, U](host: str, port: int, method: str, path: str, headers: dict[K, U] | None, body: str, timeout_ms: int) -> AcrHttp__HttpClientResp | None:
    return hc.http_request_impl(host, port, method, path, headers, body, timeout_ms)

# Convenience HTTP/1.1 GET client returning response record or nil on error.
# !caps: !io
def acr_http__acr_http_get(host: str, port: int, path: str) -> AcrHttp__HttpClientResp | None:
    return acr_http__acr_http_request(host, port, "GET", path, {}, "", 10000)

# Convenience HTTP/1.1 POST client returning response record or nil on error.
# !caps: !io
def acr_http__acr_http_post[K, U](host: str, port: int, path: str, headers: dict[K, U] | None, body: str) -> AcrHttp__HttpClientResp | None:
    return acr_http__acr_http_request(host, port, "POST", path, headers, body, 10000)

# Performs a one-shot pinned HTTPS/1.1 request returning the full HttpClientResp or nil.
# Pins server identity to the 32-byte Ed25519 public key expected-pub and validates request inputs.
# !caps: (!io !fs-ro)
def acr_http__acr_https_fetch_pinned[K, U](host: str, port: int, method: str, path: str, headers: dict[K, U] | None, body: str, expected_pub: str, timeout_ms: int) -> AcrHttp__HttpClientResp | None:
    return hc.https_fetch_pinned_impl(host, port, method, path, headers, body, expected_pub, timeout_ms)

# Opens a persistent pinned TLS 1.3 HTTPS keep-alive session to host:port.
# !caps: (!io !fs-ro)
def acr_http__acr_https_connect_pinned(host: str, port: int, expected_pub: str, timeout_ms: int) -> AcrHttp__HttpsSession | None:
    if (not (al_truthy(wire_atom_p(host)) and al_num_eq(al_len(expected_pub), 32))):
        return None
    else:
        __xar_t18_tmp697 = tls.acr_tls_connect_pinned(host, port, expected_pub, timeout_ms)
        if (__xar_t18_tmp697 is None):
            return None
        else:
            conn = __xar_t18_tmp697
            return acr_http__make_httpssession(conn, host, port, "")

# Internal implementation of acr-https-session-request returning (? (pair HttpsSession HttpClientResp)).
# Always closes the session TLS connection on invalid inputs or framing/read error before returning nil.
# local
# !caps: !io
def acr_http__https_session_request_impl[K, U](sess: AcrHttp__HttpsSession, method: str, path: str, headers: dict[K, U] | None, body: str, timeout_ms: int) -> tuple[AcrHttp__HttpsSession, AcrHttp__HttpClientResp] | None:
    req_path = (path if (stringp(path) and (al_len(path) > 0)) else "/")
    if (not (stringp(method) and
        al_truthy(http_token_range_p(method, 0, al_len(method))) and
        al_truthy(wire_atom_p(req_path)))):
        tls.acr_tls_close(acr_http__httpssession_conn(sess))
        return None
    else:
        conn = acr_http__httpssession_conn(sess)
        host = acr_http__httpssession_host(sess)
        port = acr_http__httpssession_port(sess)
        buf = acr_http__httpssession_buf(sess)
        wire = hc.format_http_request_wire(host, port, method, req_path, headers, body, True)
        __xar_t18_tmp697 = tls.acr_tls_write(conn, wire)
        if (__xar_t18_tmp697 is None):
            return None
        else:
            c2 = __xar_t18_tmp697
            rr = hc.tls_read_http_response_loop(c2, buf, method, timeout_ms, 16)
            resp = al_at(rr, 1)
            if (al_eq(al_at(rr, 0), sym("ok")) and (not (resp is None))):
                return cons(acr_http__make_httpssession(al_at(rr, 3), host, port, al_at(rr, 2)), resp)
            else:
                tls.acr_tls_close(al_at(rr, 3))
                return None

# Sends one HTTP/1.1 keep-alive request on an open pinned HttpsSession.
# Returns (cons updated-session response-record) on success, or nil on error (closing the session socket).
# !caps: !io
def acr_http__acr_https_session_request[K, U](sess: AcrHttp__HttpsSession, method: str, path: str, headers: dict[K, U] | None, body: str, timeout_ms: int) -> tuple[AcrHttp__HttpsSession, AcrHttp__HttpClientResp] | None:
    return acr_http__https_session_request_impl(sess, method, path, headers, body, timeout_ms)

# Cleanly closes a persistent pinned HttpsSession with authenticated TLS 1.3 close_notify.
# !caps: !io
def acr_http__acr_https_session_close(sess: AcrHttp__HttpsSession) -> bool:
    return tls.acr_tls_close(acr_http__httpssession_conn(sess))

# Starts a supervised HTTP/1.1 server with 1..16 listeners on the same bind address.
# !caps: (!io !actors !e)
def acr_http__acr_http_serve_multi[V](port: int, handler: Callable[[AcrHttp__HttpReq], dict[str, V]], n_acceptors: int, opts: AcrHttp__HttpStartOpts | None) -> AcrHttp__HttpServerHandle | None:
    return acr_http__http_start_impl(port, handler, opts, (1 if (n_acceptors < 1) else (16 if (n_acceptors > 16) else n_acceptors)), True)

# Unclaimed checkouts are retained until reconciliation, release, or sweep expiry.
# Each pending entry stores #(fd deadline claim-nonce) keyed by caller PID.
type AcrHttp__HttpPoolPending = dict[Pid[AcrHttp__HttpPoolReply], tuple[int, int, int]]

# Sweeps unclaimed checkouts 30 s after their deadline so queued claims have time to land.
# Checkout reconciliation, explicit release and graceful stop still close immediately.
# local
# !caps: !io
def acr_http__pool_expire_pending(pending: AcrHttp__HttpPoolPending, keys: list[Pid[AcrHttp__HttpPoolReply]], now: int, stop: bool) -> AcrHttp__HttpPoolPending:
    if (keys is None):
        return pending
    else:
        entry = pending.get(head(keys))
        if (al_truthy(stop) or (al_wrap((al_at(entry, 1) + 30000000000)) <= now)):
            net.acr_tcp_close(al_at(entry, 0))
            return acr_http__pool_expire_pending(map_del(pending, head(keys)), tail(keys), now, stop)
        else:
            return acr_http__pool_expire_pending(pending, tail(keys), now, stop)

# Only manages idle ownership and statistics; no connect/read/write can stall other callers.
# Full map sweeps run on idle timeout, every 64 messages, or on stats/stop; checkout and
# full-origin checkin still enforce exact per-entry expiry and pending reconciliation immediately.
# local
# !caps: (!io !actors)
def acr_http__pool_actor_loop(limit: int, idle_ns: int, old_idle: hc.Httppoolidle, old_pending: AcrHttp__HttpPoolPending, hits: int, misses: int, sweep_cnt: int, seq: int) -> str:
    got = recv_timeout(1000)
    now = net.acr_monotonic_ns()
    sweep_due = (al_bool((got is None)) or al_bool((sweep_cnt >= 63)))
    next_sweep = (0 if al_truthy(sweep_due) else al_wrap((sweep_cnt + 1)))
    idle = (
        hc.pool_expire_idle(old_idle, map_keys(old_idle), now, None)
        if (al_truthy(sweep_due) and (al_len(old_idle) > 0))
        else old_idle
    )
    pending = (
        acr_http__pool_expire_pending(old_pending, map_keys(old_pending), now, None)
        if (al_truthy(sweep_due) and (al_len(old_pending) > 0))
        else old_pending
    )
    match (None if (got is None) else tail(got)):
        case AcrHttp__HttpPoolCheckout(reply_to, nonce, key, deadline):
            entries = al_map_get_or(idle, key, None)
            popped = (
                cons(None, entries)
                if ((entries is None) or (now >= deadline))
                else hc.pool_pop_live(entries, now)
            )
            cached = head(popped)
            rem_entries = tail(popped)
            rest = (idle if (entries is None) else (map_del(idle, key) if (rem_entries is None) else (idle if ((cached is None) and (now >= deadline)) else map_put(idle, key, rem_entries))))
            prev_pend = al_map_get_or(pending, reply_to, None)
            pending1 = (
                pending
                if (prev_pend is None)
                else (net.acr_tcp_close(al_at(prev_pend, 0)), map_del(pending, reply_to))[-1]
            )
            next_seq = (seq if (cached is None) else al_wrap((seq + 1)))
            next_pending = (pending1 if (cached is None) else map_put(pending1, reply_to, [cached, deadline, next_seq]))
            send(
                reply_to,
                AcrHttp__HttpPoolSocket(self(), nonce, (0 if (cached is None) else next_seq), cached)
            )
            return acr_http__pool_actor_loop(limit, idle_ns, rest, next_pending, hits, misses, next_sweep, next_seq)
        case AcrHttp__HttpPoolClaim(reply_to, claim_nonce):
            cur = al_map_get_or(pending, reply_to, None)
            return acr_http__pool_actor_loop(limit, idle_ns, idle, (
                map_del(pending, reply_to)
                if ((not (cur is None)) and al_num_eq(al_at(cur, 2), claim_nonce))
                else pending
            ), hits, misses, next_sweep, seq)
        case AcrHttp__HttpPoolRelease(reply_to, claim_nonce):
            cur = al_map_get_or(pending, reply_to, None)
            if ((not (cur is None)) and al_num_eq(al_at(cur, 2), claim_nonce)):
                net.acr_tcp_close(al_at(cur, 0))
                return acr_http__pool_actor_loop(limit, idle_ns, idle, map_del(pending, reply_to), hits, misses, next_sweep, seq)
            else:
                return acr_http__pool_actor_loop(limit, idle_ns, idle, pending, hits, misses, next_sweep, seq)
        case AcrHttp__HttpPoolCheckin(reply_to, nonce, key, fd, hit, miss):
            entries = al_map_get_or(idle, key, None)
            live = (
                hc.pool_expire_entries(entries, now, None)
                if ((not (fd is None)) and (idle_ns > 0) and (al_len(entries) >= limit))
                else entries
            )
            retain = (al_bool((not (fd is None))) and (al_bool((idle_ns > 0)) and al_bool((al_len(live) < limit))))
            next_idle = ((idle if (fd is None) else map_put(idle, key, cons(cons(fd, al_wrap((now + idle_ns))), live))) if al_truthy(retain) else (map_del(idle, key) if ((not (entries is None)) and (live is None)) else (map_put(idle, key, live) if ((not (entries is None)) and (al_len(live) < al_len(entries))) else idle)))
            if ((not (fd is None)) and (not al_truthy(retain))):
                net.acr_tcp_close(fd)
            send(reply_to, AcrHttp__HttpPoolReturned(self(), nonce))
            return acr_http__pool_actor_loop(limit, idle_ns, next_idle, pending, (al_wrap((hits + 1)) if al_truthy(hit) else hits), (al_wrap((misses + 1)) if al_truthy(miss) else misses), next_sweep, seq)
        case AcrHttp__HttpPoolStats(reply_to, nonce):
            s_idle = (
                hc.pool_expire_idle(idle, map_keys(idle), now, None)
                if ((not al_truthy(sweep_due)) and (al_len(idle) > 0))
                else idle
            )
            s_pending = (
                acr_http__pool_expire_pending(pending, map_keys(pending), now, None)
                if ((not al_truthy(sweep_due)) and (al_len(pending) > 0))
                else pending
            )
            send(
                reply_to,
                AcrHttp__HttpPoolCounts(
                    self(),
                    nonce,
                    {
                        sym("hits"): hits,
                        sym("misses"): misses,
                        sym("idle"): hc.pool_idle_count(s_idle, map_keys(s_idle))
                    }
                )
            )
            return acr_http__pool_actor_loop(limit, idle_ns, s_idle, s_pending, hits, misses, 0, seq)
        case AcrHttp__HttpPoolStop(reply_to, nonce):
            hc.pool_expire_idle(idle, map_keys(idle), now, True)
            acr_http__pool_expire_pending(pending, map_keys(pending), now, True)
            send(reply_to, AcrHttp__HttpPoolStopped(self(), nonce))
            return sym("stopped")
        case _:
            return acr_http__pool_actor_loop(limit, idle_ns, idle, pending, hits, misses, next_sweep, seq)

# Wait up to rem-ms for a matching HttpPoolReply from pool, fast-failing if pool dies mid-RPC (zero leaked monitors).
# local
# !caps: !actors
def acr_http__pool_await_reply(pool: Pid[AcrHttp__HttpPoolCmd], nonce: int, slice: int, rem: int) -> AcrHttp__HttpPoolReply | None:
    w = (rem if (rem < slice) else slice)
    got = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda from_, tag, cn, fd: AcrHttp__HttpPoolSocket(from_, tag, cn, fd))(__xar_m.from_, __xar_m.nonce, __xar_m.claim_nonce, __xar_m.fd)
                            if (isinstance(__xar_m, AcrHttp__HttpPoolSocket) and (lambda from_, tag, cn, fd: (al_equal(from_, pool) and al_num_eq(tag, nonce)))(__xar_m.from_, __xar_m.nonce, __xar_m.claim_nonce, __xar_m.fd))
                            else (
                                (lambda from_, tag: AcrHttp__HttpPoolReturned(from_, tag))(__xar_m.from_, __xar_m.nonce)
                                if (isinstance(__xar_m, AcrHttp__HttpPoolReturned) and (lambda from_, tag: (al_equal(from_, pool) and al_num_eq(tag, nonce)))(__xar_m.from_, __xar_m.nonce))
                                else (
                                    (lambda from_, tag, c: AcrHttp__HttpPoolCounts(from_, tag, c))(__xar_m.from_, __xar_m.nonce, __xar_m.counts)
                                    if (isinstance(__xar_m, AcrHttp__HttpPoolCounts) and (lambda from_, tag, c: (al_equal(from_, pool) and al_num_eq(tag, nonce)))(__xar_m.from_, __xar_m.nonce, __xar_m.counts))
                                    else None
                                )
                            )
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if (not (got is None)):
        return got
    elif (al_wrap((rem - w)) <= 0):
        return None
    elif al_truthy(acr_http____acr_rt_pid_alive(pool)):
        return acr_http__pool_await_reply(pool, nonce, (al_wrap((slice * 2)) if (slice < 250) else 500), al_wrap((rem - w)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrHttp__HttpPoolSocket(from_, tag, cn, fd) if (al_equal(from_, pool) and al_num_eq(tag, nonce)):
                    return AcrHttp__HttpPoolSocket(from_, tag, cn, fd)
                case AcrHttp__HttpPoolReturned(from_, tag) if (al_equal(from_, pool) and al_num_eq(tag, nonce)):
                    return AcrHttp__HttpPoolReturned(from_, tag)
                case AcrHttp__HttpPoolCounts(from_, tag, c) if (al_equal(from_, pool) and al_num_eq(tag, nonce)):
                    return AcrHttp__HttpPoolCounts(from_, tag, c)

# Runs caller-owned I/O and retries a failed cached exchange once, only for GET/HEAD/OPTIONS.
# local
# !caps: (!io !actors)
def acr_http__pool_caller_exchange(pool: Pid[AcrHttp__HttpPoolCmd], key: str, cached: int | None, host: str, port: int, method: str, wire: str, timeout_ms: int) -> AcrHttp__HttpClientResp | None:
    clean = (al_bool((not (cached is None))) and al_bool((net.acr_tcp_read_opt(cached, 1, 0) is None)))
    fd = (
        cached
        if al_truthy(clean)
        else ((net.acr_tcp_close(cached) if (not (cached is None)) else None), net.acr_tcp_connect_opt(host, port, timeout_ms))[-1]
    )
    first = ([None, None, None] if (fd is None) else hc.pool_exchange(fd, wire, method, timeout_ms))
    retry = (
        (
            (al_bool((not al_truthy(al_at(first, 2)))) or al_bool((al_at(first, 0) is None))) and
            (al_equal(method, "GET") or (al_equal(method, "HEAD") or al_equal(method, "OPTIONS")))
        )
        if al_truthy(clean)
        else None
    )
    fresh = (
        ((net.acr_tcp_close(fd) if (not (fd is None)) else None), net.acr_tcp_connect_opt(host, port, timeout_ms))[-1]
        if al_truthy(retry)
        else fd
    )
    result = (
        ([None, None, None] if (fresh is None) else hc.pool_exchange(fresh, wire, method, timeout_ms))
        if al_truthy(retry)
        else first
    )
    retain = (al_at(result, 1) if (not (fresh is None)) else None)
    hit = (
        (al_bool((not (al_at(first, 0) is None))) if al_truthy(al_at(first, 2)) else None)
        if al_truthy(clean)
        else None
    )
    if ((not (fresh is None)) and (not al_truthy(retain))):
        net.acr_tcp_close(fresh)
    if (not al_truthy(acr_http____acr_rt_pid_alive(pool))):
        if (al_truthy(retain) and (not (fresh is None))):
            net.acr_tcp_close(fresh)
    else:
        nonce = net.acr_monotonic_ns()
        send(
            pool,
            AcrHttp__HttpPoolCheckin(
                self(),
                nonce,
                key,
                (fresh if al_truthy(retain) else None),
                hit,
                (True if (not al_truthy(clean)) else retry)
            )
        )
        if ((acr_http__pool_await_reply(pool, nonce, 25, 2000) is None) and
            al_truthy(retain) and
            (not (fresh is None))):
            net.acr_tcp_close(fresh)
    return al_at(result, 0)

# Starts a bounded per-origin idle pool; caller actors perform exchanges concurrently.
# !caps: (!io !actors)
def acr_http__acr_http_pool_start(max_idle_per_host: int, idle_timeout_ms: int) -> Pid[AcrHttp__HttpPoolCmd]:
    idle_ms = (0 if ((max_idle_per_host <= 0) or (idle_timeout_ms < 0)) else (86400000 if (idle_timeout_ms > 86400000) else idle_timeout_ms))
    return spawn(
        (lambda : acr_http__pool_actor_loop(max_idle_per_host, al_wrap((idle_ms * 1000000)), {}, {}, 0, 0, 0, 0)),
        None
    )

# Validates framing, checks out an idle socket, then performs TCP I/O in the caller.
# local
# !caps: (!io !actors)
def acr_http__pool_request_impl[K, U](pool: Pid[AcrHttp__HttpPoolCmd], host: str, port: int, method: str, path: str, headers: dict[K, U] | None, body: str, timeout_ms: int) -> AcrHttp__HttpClientResp | None:
    req_path = (path if (al_len(path) > 0) else "/")
    if ((not al_truthy(acr_http____acr_rt_pid_alive(pool))) or
        (not (al_truthy(http_token_range_p(method, 0, al_len(method))) and
            al_truthy(wire_atom_p(req_path)) and
            al_truthy(wire_atom_p(host)) and
            ((headers is None) or al_truthy(hc.pool_headers_safe_p(headers, map_keys(headers))))))):
        return None
    else:
        wire = hc.format_http_request_wire(host, port, method, req_path, headers, body, True)
        nonce = net.acr_monotonic_ns()
        key = (host + ":" + str(port))
        io_ms = (15000 if (timeout_ms < 0) else (86400000 if (timeout_ms > 86400000) else timeout_ms))
        deadline = al_wrap((nonce + 2000000000))
        send(pool, AcrHttp__HttpPoolCheckout(self(), nonce, key, deadline))
        rep = acr_http__pool_await_reply(pool, nonce, 25, 2000)
        if (rep is None):
            return None
        else:
            match rep:
                case AcrHttp__HttpPoolSocket(_, _, claim_nonce, fd):
                    if (net.acr_monotonic_ns() >= al_wrap((deadline - 50000000))):
                        if (not (fd is None)):
                            send(pool, AcrHttp__HttpPoolRelease(self(), claim_nonce))
                        return None
                    else:
                        if (not (fd is None)):
                            send(pool, AcrHttp__HttpPoolClaim(self(), claim_nonce))
                        return acr_http__pool_caller_exchange(pool, key, fd, host, port, method, wire, io_ms)
                case _:
                    return None

# Returns the response or nil; rejects caller Transfer-Encoding, Content-Length and Connection headers.
# !caps: (!io !actors)
def acr_http__acr_http_pool_request[K, U](pool: Pid[AcrHttp__HttpPoolCmd], host: str, port: int, method: str, path: str, headers: dict[K, U] | None, body: str, timeout_ms: int) -> AcrHttp__HttpClientResp | None:
    return acr_http__pool_request_impl(pool, host, port, method, path, headers, body, timeout_ms)

# Returns counts of reused, newly opened, and currently cached sockets (zero map if pool is stopped).
# !caps: (!io !actors)
def acr_http__acr_http_pool_stats(pool: Pid[AcrHttp__HttpPoolCmd]) -> dict[str, int]:
    if (not al_truthy(acr_http____acr_rt_pid_alive(pool))):
        return {sym("hits"): 0, sym("misses"): 0, sym("idle"): 0}
    else:
        nonce = sys_time_ns()
        send(pool, AcrHttp__HttpPoolStats(self(), nonce))
        rep = acr_http__pool_await_reply(pool, nonce, 25, 2000)
        if (rep is None):
            return {sym("hits"): 0, sym("misses"): 0, sym("idle"): 0}
        else:
            match rep:
                case AcrHttp__HttpPoolCounts(_, _, counts):
                    return counts
                case _:
                    return {sym("hits"): 0, sym("misses"): 0, sym("idle"): 0}

# Stops the pool, releasing idle sockets and consuming its DOWN notice before returning (zero stale mail).
# !caps: (!io !actors)
def acr_http__acr_http_pool_stop(pool: Pid[AcrHttp__HttpPoolCmd]) -> bool:
    if (not al_truthy(acr_http____acr_rt_pid_alive(pool))):
        return None
    else:
        nonce = sys_time_ns()
        monitor(pool)
        send(pool, AcrHttp__HttpPoolStop(self(), nonce))
        __xar_msg = recv_timeout(2000)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrHttp__HttpPoolStopped(from_, tag) if (al_equal(from_, pool) and al_num_eq(tag, nonce)):
                    __xar_msg_2 = recv_timeout(2000)  # recv-match
                    if __xar_msg_2 is None:
                        None
                    else:
                        __xar_m_2 = __xar_msg_2[1]
                        match __xar_m_2:
                            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, pool)):
                                True
                    return True
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, pool)):
                    return None

