# [Alien pure view (python) | 125 fns, 22 structs | 74 effectful]
# effects: spawn=4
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

# module acr_grpc_stream

# export: grpctlslink, make-grpctlslink, grpctlslink-transport, grpctlslink-ctl, grpctlslink-cipher, grpctlslink-alpn, grpctlslink-peer-cert, grpcstreamresponse, make-grpcstreamresponse, grpcstreamresponse-status, grpcstreamresponse-message, grpcstreamresponse-messages, grpcstreamresponse-headers, grpcstreamresponse-trailers, grpcrecvitem, grpcrecvmsg, grpcrecveof, grpcrecverr, grpcfeedres, grpcfeedres-buf, grpcfeedres-msgs, grpcfeedres-err, grpcinput, grpc-input-empty, grpc-input-pending-p, grpc-feed-frames, grpc-msgs-bytes, msgqueue, make-msgqueue, msgqueue-front, msgqueue-back, msgqueue-count, msgqueue-bytes, mq-empty, mq-empty-p, mq-push-one, mq-push-list, mq-pop, mq-peek, mq-to-list, mq-pressure-bytes, mq-max-queued-msgs, grpc-max-conn-buf, grpc-in-buffered, grpc-buf-sub, grpc-tls-link, grpc-h2-tls-transport, grpc-h2-start-tls, grpc-h2-connect-tls, grpc-h2-tls-rekey, grpc-status-name-impl, grpc-code-impl, gs-decode-frame-impl, gs-write-loop-impl, tls-opts-ok-impl, gs-hs-ms-impl, gsreadframe, gsrfok, gsrferr, gsrfeof, gs-read-frame-step, grpcresponse, make-grpcresponse, grpcresponse-status, grpcresponse-message, grpcresponse-payload, grpcresponse-headers, grpcresponse-trailers, grpcclient, make-grpcclient, grpcclient-h2, grpcclient-transport, grpcclient-ctl, grpcclient-authority, grpcclient-cipher, grpcclient-alpn, grpcclient-peer-cert, grpc-connect-impl, grpc-connect-tls-impl, grpc-call-raw-impl, grpc-call-stream-impl, grpc-call-impl, grpc-rekey-impl, grpc-close-impl, grpcstreamconn, grpcstreamconn-transport, grpcstreamconn-ctl, grpcstreamconn-authority, grpcstreamconn-cipher, grpcstreamconn-alpn, grpcstreamconn-peer-cert, grpcclientstream, grpcclientstream-sid, grpc-stream-connect, grpc-stream-connect-opts, grpc-stream-connect-tls, grpc-stream-connect-tls-opts, grpc-open-bidi, grpc-open-client-stream, grpc-client-send, grpc-client-close-send, grpc-client-recv, grpc-client-recv-timeout, grpc-client-cancel, grpc-client-finish, grpc-stream-rekey, grpc-stream-close, gsmgrmsg, gsmgraccept, gsmgracceptordone, gsmgrstop, gspoolmsg, gshsdone, gsacceptack, gsacceptacked, gsmgrreply, gsmgrstopped, gs-tcp-accept-loop, gs-tls-accept-loop

import acr_net as net

import acr_h2 as h2

import acr_h2_hpack as hp

import acr_h2_conn as h2c

import acr_tls as tls

import acr_proto as pb

import acr_supervisor as sup

import result

import acr_grpc_codec as gc

import acr_grpc_tls as gt

# An established TLS 1.3 ALPN h2 link: actor-backed H2 transport, writer control handle,
# and negotiated cipher suite, ALPN protocol and peer certificate (DER, "" when none).
@dataclass(frozen=True)
class AcrGrpcStream__GrpcTlsLink:
    transport: h2.H2transport
    ctl: Pid[gt.Grpctlsctl]
    cipher: int
    alpn: str
    peer_cert: str

# Outcome of a unary call: status code, decoded grpc-message, response payload ("" unless OK),
# initial response headers, and trailers.
@dataclass(frozen=True)
class AcrGrpcStream__GrpcResponse:
    status: int
    message: str
    payload: str
    headers: dict[str, str]
    trailers: dict[str, str]

# A connected unary/server-streaming gRPC client over h2c or TLS 1.3 ALPN h2.
@dataclass(frozen=True)
class AcrGrpcStream__GrpcClient:
    h2: h2.H2client
    transport: h2.H2transport
    ctl: Pid[gt.Grpctlsctl] | None
    authority: str
    cipher: int
    alpn: str
    peer_cert: str

# Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16.
def acr_grpc_stream__grpc_status_name_impl(code: int) -> str:
    names = [
        "OK",
        "CANCELLED",
        "UNKNOWN",
        "INVALID_ARGUMENT",
        "DEADLINE_EXCEEDED",
        "NOT_FOUND",
        "ALREADY_EXISTS",
        "PERMISSION_DENIED",
        "RESOURCE_EXHAUSTED",
        "FAILED_PRECONDITION",
        "ABORTED",
        "OUT_OF_RANGE",
        "UNIMPLEMENTED",
        "INTERNAL",
        "UNAVAILABLE",
        "DATA_LOSS",
        "UNAUTHENTICATED"
    ]
    if ((code >= 0) and (code <= 16)):
        return nth(code, names)
    else:
        return ("CODE_" + str(code))

# Position of name in names from i, or -1.
# local
def acr_grpc_stream__code_index(names: list[str], name: str, i: int) -> int:
    if (names is None):
        return -1
    elif al_eq(head(names), name):
        return i
    else:
        return acr_grpc_stream__code_index(tail(names), name, al_wrap((i + 1)))

# Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown.
def acr_grpc_stream__grpc_code_impl(name: str) -> int:
    return acr_grpc_stream__code_index([
        sym("ok"),
        sym("cancelled"),
        sym("unknown"),
        sym("invalid-argument"),
        sym("deadline-exceeded"),
        sym("not-found"),
        sym("already-exists"),
        sym("permission-denied"),
        sym("resource-exhausted"),
        sym("failed-precondition"),
        sym("aborted"),
        sym("out-of-range"),
        sym("unimplemented"),
        sym("internal"),
        sym("unavailable"),
        sym("data-loss"),
        sym("unauthenticated")
    ], name, 0)

# Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation.
def acr_grpc_stream__gs_decode_frame_impl(buf: str) -> h2.H2framedecoderes:
    if ((al_len(buf) >= 13) and
        al_num_eq(al_at(buf, 0), 0) and
        al_num_eq(gc.rd_u16(buf, 1), 4) and
        al_num_eq(al_at(buf, 3), 8) and
        al_num_eq((gc.rd_u32(buf, 9) & 2147483647), 0)):
        return h2.h2frameok(
            h2.make_h2frame(8, al_at(buf, 4), (gc.rd_u32(buf, 5) & 2147483647), al_sub(buf, 9, 13)),
            al_sub(buf, 13, al_len(buf))
        )
    else:
        return h2.acr_h2_decode_frame(buf, 16384)

# Result of one O(N) cursor-based HTTP/2 frame read on a gRPC transport (zero per-read or per-frame O(N^2) copy).
@dataclass(frozen=True)
class AcrGrpcStream__GsRfOk:
    frame: h2.H2frame
    buf: str
    off: int

@dataclass(frozen=True)
class AcrGrpcStream__GsRfErr:
    code: int
    detail: str

@dataclass(frozen=True)
class AcrGrpcStream__GsRfEof:
    pass

AcrGrpcStream__GsReadFrame = AcrGrpcStream__GsRfOk | AcrGrpcStream__GsRfErr | AcrGrpcStream__GsRfEof

# Gather transport chunks in O(N) until at least need bytes are collected, joining once; returns nil on EOF.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gs_gather_at_least(tr: h2.H2transport, chunks: list[str], got: int, need: int) -> str | None:
    if (got >= need):
        if (tail(chunks) is None):
            return head(chunks)
        else:
            return bytes_concat(reverse(chunks))
    else:
        chunk = gt.tr_read(tr, 65536)
        if ((chunk is None) or al_num_eq(al_len(chunk), 0)):
            return None
        else:
            return acr_grpc_stream__gs_gather_at_least(tr, cons(chunk, chunks), al_wrap((got + al_len(chunk))), need)

# Read and validate one HTTP/2 frame from tr + buf[off..) in strictly O(wire) time, advancing off in place and
# compacting only when more bytes must be read from tr (preserving zero WINDOW_UPDATE stream IDs for scoped checks).
# !caps: (!io !actors !try)
def acr_grpc_stream__gs_read_frame_step(tr: h2.H2transport, buf: str, off: int) -> AcrGrpcStream__GsReadFrame:
    blen = al_len(buf)
    avail = al_wrap((blen - off))
    if (avail < 9):
        nb = acr_grpc_stream__gs_gather_at_least(tr, (None if al_num_eq(avail, 0) else [(buf if al_num_eq(off, 0) else al_sub(buf, off, blen))]), avail, 9)
        if (nb is None):
            return AcrGrpcStream__GsRfEof()
        else:
            return acr_grpc_stream__gs_read_frame_step(tr, nb, 0)
    else:
        plen = hp.read_u24_be(buf, off)
        ftype = al_at(buf, al_wrap((off + 3)))
        flags = al_at(buf, al_wrap((off + 4)))
        sid = hp.read_u31_be(buf, al_wrap((off + 5)))
        if (plen > 16384):
            return AcrGrpcStream__GsRfErr(6, "frame length exceeds SETTINGS_MAX_FRAME_SIZE")
        else:
            need = al_wrap((9 + plen))
            if (avail < need):
                nb = acr_grpc_stream__gs_gather_at_least(tr, [(buf if al_num_eq(off, 0) else al_sub(buf, off, blen))], avail, need)
                if (nb is None):
                    return AcrGrpcStream__GsRfEof()
                else:
                    return acr_grpc_stream__gs_read_frame_step(tr, nb, 0)
            else:
                pstart = al_wrap((off + 9))
                next = al_wrap((off + need))
                payload = ("" if al_num_eq(plen, 0) else al_sub(buf, pstart, next))
                nbuf = ("" if al_num_eq(next, blen) else buf)
                noff = (0 if al_num_eq(next, blen) else next)
                frame = h2.make_h2frame(ftype, flags, sid, payload)
                if (al_num_eq(ftype, 8) and al_num_eq(plen, 4) and al_num_eq(hp.read_u31_be(payload, 0), 0)):
                    return AcrGrpcStream__GsRfOk(frame, nbuf, noff)
                else:
                    __xar_t18_tmp807 = hp.validate_h2_frame(frame)
                    if (__xar_t18_tmp807 is None):
                        return AcrGrpcStream__GsRfOk(frame, nbuf, noff)
                    else:
                        verr = __xar_t18_tmp807
                        return AcrGrpcStream__GsRfErr(head(verr), tail(verr))

# Write data from off in 256 KiB chunks, each under its own ms budget.
# !caps: (!io !actors !try)
def acr_grpc_stream__gs_write_loop_impl(tr: h2.H2transport, data: str, off: int, ms: int) -> bool:
    if (off >= al_len(data)):
        return True
    else:
        end = gc.imin(al_len(data), al_wrap((off + 262144)))
        return (
            acr_grpc_stream__gs_write_loop_impl(tr, data, end, ms)
            if al_truthy(gt.tr_write_all(tr, al_sub(data, off, end), ms))
            else None
        )

# True for a TLS option value naming a supported key kind and cipher preference.
def acr_grpc_stream__tls_opts_ok_impl(key: str, cert_der: str, topts: dict[str, str]) -> bool:
    kk = al_map_get_or(topts, sym("key-kind"), "ed25519")
    cp = al_map_get_or(topts, sym("cipher-pref"), "")
    return (
        al_bool(al_num_eq(al_len(key), 32)) and
        (
            al_bool((al_len(cert_der) > 0)) and
            (
                (al_equal(kk, "ed25519") or al_equal(kk, "p256")) and
                (al_equal(cp, "") or (al_equal(cp, "aes128gcm") or al_equal(cp, "chacha20")))
            )
        )
    )

# Handshake budget from 'timeout-ms option (1..9 digits) or dflt; -1 if malformed.
def acr_grpc_stream__gs_hs_ms_impl(topts: dict[str, str], dflt: int) -> int:
    s = al_map_get_or(topts, sym("timeout-ms"), "")
    if (not (sym("timeout-ms") in topts)):
        return dflt
    elif (al_num_eq(al_len(s), 0) or (al_len(s) > 9)):
        return -1
    else:
        return gc.parse_digits(s, 0, al_len(s), 0)

# Outcome of a streaming or client-streaming call: status code, decoded grpc-message,
# received messages in order, initial response headers, and trailers.
@dataclass(frozen=True)
class AcrGrpcStream__GrpcStreamResponse:
    status: int
    message: str
    messages: list[str]
    headers: dict[str, str]
    trailers: dict[str, str]

# One item received incrementally from a server or client gRPC stream.
@dataclass(frozen=True)
class AcrGrpcStream__GrpcRecvMsg:
    payload: str

@dataclass(frozen=True)
class AcrGrpcStream__GrpcRecvEof:
    pass

@dataclass(frozen=True)
class AcrGrpcStream__GrpcRecvErr:
    code: int
    detail: str

AcrGrpcStream__GrpcRecvItem = AcrGrpcStream__GrpcRecvMsg | AcrGrpcStream__GrpcRecvEof | AcrGrpcStream__GrpcRecvErr

# Unfinished gRPC message. The prefix is at most four bytes; payload fragments are compacted in batches.
@dataclass(frozen=True)
class AcrGrpcStream__GrpcInput:
    prefix: str
    size: int
    buffered: int
    blocks: list[str]
    tail: list[str]
    tail_bytes: int

# Result of feeding one DATA chunk into an incremental 5-byte gRPC frame decoder.
@dataclass(frozen=True)
class AcrGrpcStream__GrpcFeedRes:
    buf: AcrGrpcStream__GrpcInput
    msgs: list[str]
    err: tuple[int, str] | None

# Sum of byte lengths across a list of decoded messages.
def acr_grpc_stream__grpc_msgs_bytes(msgs: list[str], acc: int) -> int:
    if (msgs is None):
        return acc
    else:
        return acr_grpc_stream__grpc_msgs_bytes(tail(msgs), al_wrap((acc + al_len(head(msgs)))))

# O(1) amortized two-list FIFO queue (front . rev-back) tracking message count and payload bytes.
@dataclass(frozen=True)
class AcrGrpcStream__MsgQueue:
    front: list[str]
    back: list[str]
    count: int
    bytes: int

# Construct an empty MsgQueue.
def acr_grpc_stream__mq_empty() -> AcrGrpcStream__MsgQueue:
    return acr_grpc_stream__make_msgqueue(None, None, 0, 0)

# True when MsgQueue q holds no messages.
def acr_grpc_stream__mq_empty_p(q: AcrGrpcStream__MsgQueue) -> bool:
    return al_bool(al_num_eq(acr_grpc_stream__msgqueue_count(q), 0))

# Push one message onto the back of q in O(1).
def acr_grpc_stream__mq_push_one(q: AcrGrpcStream__MsgQueue, m: str) -> AcrGrpcStream__MsgQueue:
    return acr_grpc_stream__make_msgqueue(
        acr_grpc_stream__msgqueue_front(q),
        cons(m, acr_grpc_stream__msgqueue_back(q)),
        al_wrap((acr_grpc_stream__msgqueue_count(q) + 1)),
        al_wrap((acr_grpc_stream__msgqueue_bytes(q) + al_len(m)))
    )

# Push a list of newly decoded messages (in chronological order) onto q in O(k).
def acr_grpc_stream__mq_push_list(q: AcrGrpcStream__MsgQueue, ms: list[str]) -> AcrGrpcStream__MsgQueue:
    if (ms is None):
        return q
    else:
        return acr_grpc_stream__mq_push_list(acr_grpc_stream__mq_push_one(q, head(ms)), tail(ms))

# Pop the oldest message from q in O(1) amortized time, returning (cons msg-or-nil updated-q).
def acr_grpc_stream__mq_pop(q: AcrGrpcStream__MsgQueue) -> tuple[str | None, AcrGrpcStream__MsgQueue]:
    fr = acr_grpc_stream__msgqueue_front(q)
    bk = acr_grpc_stream__msgqueue_back(q)
    if (not (fr is None)):
        m = head(fr)
        return cons(
            m,
            acr_grpc_stream__make_msgqueue(
                tail(fr),
                bk,
                al_wrap((acr_grpc_stream__msgqueue_count(q) - 1)),
                al_wrap((acr_grpc_stream__msgqueue_bytes(q) - al_len(m)))
            )
        )
    elif (not (bk is None)):
        rev = reverse(bk)
        m = head(rev)
        return cons(
            m,
            acr_grpc_stream__make_msgqueue(
                tail(rev),
                None,
                al_wrap((acr_grpc_stream__msgqueue_count(q) - 1)),
                al_wrap((acr_grpc_stream__msgqueue_bytes(q) - al_len(m)))
            )
        )
    else:
        return cons(None, q)

# Peek at the oldest message in q (normalizing front if needed), returning (cons msg-or-nil normalized-q).
def acr_grpc_stream__mq_peek(q: AcrGrpcStream__MsgQueue) -> tuple[str | None, AcrGrpcStream__MsgQueue]:
    fr = acr_grpc_stream__msgqueue_front(q)
    bk = acr_grpc_stream__msgqueue_back(q)
    if (not (fr is None)):
        return cons(head(fr), q)
    elif (not (bk is None)):
        rev = reverse(bk)
        return cons(
            head(rev),
            acr_grpc_stream__make_msgqueue(
                rev,
                None,
                acr_grpc_stream__msgqueue_count(q),
                acr_grpc_stream__msgqueue_bytes(q)
            )
        )
    else:
        return cons(None, q)

# Materialize all queued messages in FIFO order.
def acr_grpc_stream__mq_to_list(q: AcrGrpcStream__MsgQueue) -> list[str]:
    return append(acr_grpc_stream__msgqueue_front(q), reverse(acr_grpc_stream__msgqueue_back(q)))

# Backpressure byte accounting for complete queued messages: payload bytes + 64 bytes per message overhead.
def acr_grpc_stream__mq_pressure_bytes(q: AcrGrpcStream__MsgQueue) -> int:
    return al_wrap((acr_grpc_stream__msgqueue_bytes(q) + al_wrap((acr_grpc_stream__msgqueue_count(q) * 64))))

# Hard per-stream queued complete-message count cap above which WINDOW_UPDATE credit is withheld.
def acr_grpc_stream__mq_max_queued_msgs() -> int:
    return 4096

# Per-connection buffered request-body byte cap across all open server streams (16 MiB, matching acr_h2).
def acr_grpc_stream__grpc_max_conn_buf() -> int:
    return 16777216

# Total unread request bytes held in a streaming input buffer and its decoded message queue (including 64 B/msg overhead).
def acr_grpc_stream__grpc_in_buffered(buf: AcrGrpcStream__GrpcInput, mq: AcrGrpcStream__MsgQueue) -> int:
    return al_wrap((al_wrap((al_len(acr_grpc_stream__grpcinput_prefix(buf)) + acr_grpc_stream__grpcinput_buffered(buf))) + al_wrap((acr_grpc_stream__msgqueue_bytes(mq) + al_wrap((acr_grpc_stream__msgqueue_count(mq) * 64))))))

# Subtract released bytes from a connection buffer counter, clamping at zero.
def acr_grpc_stream__grpc_buf_sub(cur: int, delta: int) -> int:
    n = al_wrap((cur - delta))
    if (n > 0):
        return n
    else:
        return 0

# Start at a message boundary with no retained bytes.
def acr_grpc_stream__grpc_input_empty() -> AcrGrpcStream__GrpcInput:
    return acr_grpc_stream__make_grpcinput("", -1, 0, None, None, 0)

# True for an unfinished prefix or payload (including a parsed prefix with no payload yet).
def acr_grpc_stream__grpc_input_pending_p(in_: AcrGrpcStream__GrpcInput) -> bool:
    return (
        al_bool((acr_grpc_stream__grpcinput_size(in_) >= 0)) or
        al_bool((al_len(acr_grpc_stream__grpcinput_prefix(in_)) > 0))
    )

# Keep small fragments until 4 KiB is available, then compact once. Each stored block is at least
# 4 KiB and each unmerged fragment is nonempty, bounding list overhead even on one-byte DATA.
# local
def acr_grpc_stream__input_push(in_: AcrGrpcStream__GrpcInput, piece: str) -> AcrGrpcStream__GrpcInput:
    tail_2 = acr_grpc_stream__grpcinput_tail(in_)
    blocks = acr_grpc_stream__grpcinput_blocks(in_)
    pending = al_wrap((acr_grpc_stream__grpcinput_tail_bytes(in_) + al_len(piece)))
    total = al_wrap((acr_grpc_stream__grpcinput_buffered(in_) + al_len(piece)))
    size = acr_grpc_stream__grpcinput_size(in_)
    if (pending < 4096):
        return acr_grpc_stream__make_grpcinput("", size, total, blocks, cons(piece, tail_2), pending)
    else:
        block = (piece if (tail_2 is None) else bytes_concat(reverse(cons(piece, tail_2))))
        return acr_grpc_stream__make_grpcinput("", size, total, cons(block, blocks), None, 0)

# Flatten an entire payload once. Unfragmented messages need only the final slice.
# local
def acr_grpc_stream__input_finish(in_: AcrGrpcStream__GrpcInput, last: str) -> str:
    blocks = acr_grpc_stream__grpcinput_blocks(in_)
    tail_2 = acr_grpc_stream__grpcinput_tail(in_)
    if ((blocks is None) and (tail_2 is None)):
        return last
    else:
        return bytes_concat(append(reverse(blocks), reverse(cons(last, tail_2))))

# Parse each five-byte prefix once and walk new DATA by offset, retaining only unfinished payload segments.
# local
def acr_grpc_stream__feed_loop(in_: AcrGrpcStream__GrpcInput, chunk: str, off: int, max_recv: int, acc: list[str]) -> AcrGrpcStream__GrpcFeedRes:
    size = acr_grpc_stream__grpcinput_size(in_)
    avail = al_wrap((al_len(chunk) - off))
    if al_num_eq(avail, 0):
        return acr_grpc_stream__make_grpcfeedres(in_, reverse(acc), None)
    elif (size < 0):
        prefix = acr_grpc_stream__grpcinput_prefix(in_)
        need = al_wrap((5 - al_len(prefix)))
        if (avail < need):
            return acr_grpc_stream__make_grpcfeedres(
                acr_grpc_stream__make_grpcinput((prefix + al_sub(chunk, off, al_len(chunk))), -1, 0, None, None, 0),
                reverse(acc),
                None
            )
        else:
            end = al_wrap((off + need))
            buf = (chunk if al_num_eq(need, 5) else (prefix + al_sub(chunk, off, end)))
            start = (off if al_num_eq(need, 5) else 0)
            mlen = gc.rd_u32(buf, al_wrap((start + 1)))
            if (not al_num_eq(al_at(buf, start), 0)):
                return acr_grpc_stream__make_grpcfeedres(
                    acr_grpc_stream__grpc_input_empty(),
                    reverse(acc),
                    cons(13, "compressed message without grpc-encoding")
                )
            elif (mlen > max_recv):
                return acr_grpc_stream__make_grpcfeedres(
                    acr_grpc_stream__grpc_input_empty(),
                    reverse(acc),
                    cons(8, "message exceeds max receive message size")
                )
            elif al_num_eq(mlen, 0):
                return acr_grpc_stream__feed_loop(acr_grpc_stream__grpc_input_empty(), chunk, end, max_recv, cons("", acc))
            else:
                return acr_grpc_stream__feed_loop(acr_grpc_stream__make_grpcinput("", mlen, 0, None, None, 0), chunk, end, max_recv, acc)
    else:
        need = al_wrap((size - acr_grpc_stream__grpcinput_buffered(in_)))
        if (avail < need):
            return acr_grpc_stream__make_grpcfeedres(
                acr_grpc_stream__input_push(in_, al_sub(chunk, off, al_len(chunk))),
                reverse(acc),
                None
            )
        else:
            end = al_wrap((off + need))
            return acr_grpc_stream__feed_loop(acr_grpc_stream__grpc_input_empty(), chunk, end, max_recv, cons(acr_grpc_stream__input_finish(in_, al_sub(chunk, off, end)), acc))

# Decode all complete messages and reject an unfinished prefix or payload on END_STREAM.
def acr_grpc_stream__grpc_feed_frames(buf: AcrGrpcStream__GrpcInput, chunk: str, max_recv: int, es: bool) -> AcrGrpcStream__GrpcFeedRes:
    r = acr_grpc_stream__feed_loop(buf, chunk, 0, max_recv, None)
    if ((acr_grpc_stream__grpcfeedres_err(r) is None) and
        al_truthy(es) and
        al_truthy(acr_grpc_stream__grpc_input_pending_p(acr_grpc_stream__grpcfeedres_buf(r)))):
        return acr_grpc_stream__make_grpcfeedres(
            acr_grpc_stream__grpc_input_empty(),
            acr_grpc_stream__grpcfeedres_msgs(r),
            cons(13, "truncated grpc message frame")
        )
    else:
        return r

# Consume an h2 TLS state through the one-shot handoff. On ALPN mismatch, close only if still live.
# !caps: (!io !actors !try)
def acr_grpc_stream__grpc_h2_tls_transport(conn: tls.Tlsconnection) -> h2.H2transport | None:
    if al_equal(tls.acr_tls_alpn(conn), "h2"):
        sp = gt.tls_split(conn)
        if (sp is None):
            return None
        else:
            return head(sp)
    else:
        tls.acr_tls_close(conn)
        return None

# Build a GrpcTlsLink from a handshaken connection, failing closed unless negotiated ALPN is "h2".
# !caps: (!io !actors !try)
def acr_grpc_stream__grpc_tls_link(conn: tls.Tlsconnection | None) -> AcrGrpcStream__GrpcTlsLink | None:
    if (conn is None):
        return None
    elif (not al_equal(tls.acr_tls_alpn(conn), "h2")):
        tls.acr_tls_close(conn)
        return None
    else:
        sp = gt.tls_split(conn)
        if (sp is None):
            return None
        else:
            return acr_grpc_stream__make_grpctlslink(
                head(sp),
                tail(sp),
                tls.acr_tls_cipher(conn),
                tls.acr_tls_alpn(conn),
                tls.acr_tls_peer_cert(conn)
            )

# Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2".
# !caps: (!io !fs-ro !actors !try)
def acr_grpc_stream__grpc_h2_start_tls(lfd: int, cert_der: str, key: str, opts: dict[str, str]) -> AcrGrpcStream__GrpcTlsLink | None:
    return acr_grpc_stream__grpc_tls_link(tls.acr_tls_accept_opts(lfd, cert_der, key, map_put(opts, sym("alpn"), "h2")))

# Connect TLS 1.3 to host:port offering only ALPN "h2"; nil unless "h2" was negotiated.
# !caps: (!io !fs-ro !actors !try)
def acr_grpc_stream__grpc_h2_connect_tls(host: str, port: int, sni: str, opts: dict[str, str]) -> AcrGrpcStream__GrpcTlsLink | None:
    return acr_grpc_stream__grpc_tls_link(tls.acr_tls_connect_opts(host, port, sni, map_put(opts, sym("alpn"), "h2")))

# Ask a TLS link's writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys).
# !caps: !actors
def acr_grpc_stream__grpc_h2_tls_rekey(ctl: Pid[gt.Grpctlsctl], request_peer: bool) -> bool:
    send(ctl, gt.grpctlskeyupdate(request_peer))
    return True

# Build a failed GrpcStreamResponse for paths with neither messages nor metadata.
# local
def acr_grpc_stream__stream_err(code: int, detail: str) -> AcrGrpcStream__GrpcStreamResponse:
    return acr_grpc_stream__make_grpcstreamresponse(code, detail, None, {}, {})

# True when any decoded frame sets the compressed flag.
# local
def acr_grpc_stream__frames_compressed(fs: list[pb.Grpcframe]) -> bool:
    if (fs is None):
        return None
    elif al_truthy(pb.grpcframe_compressed(head(fs))):
        return True
    else:
        return acr_grpc_stream__frames_compressed(tail(fs))

# Payloads of decoded frames in order.
# local
def acr_grpc_stream__frame_payloads(fs: list[pb.Grpcframe], acc: list[str]) -> list[str]:
    if (fs is None):
        return reverse(acc)
    else:
        return acr_grpc_stream__frame_payloads(tail(fs), cons(pb.grpcframe_payload(head(fs)), acc))

# Interpret gRPC status and message framing from an H2Result.
# local
def acr_grpc_stream__interpret_h2(res: h2.H2result) -> AcrGrpcStream__GrpcStreamResponse:
    __xar_m = res
    if False:
        headers = gc.md_decode(hdrs)
        trailers = gc.md_decode(trl)
        src = (hdrs if (al_num_eq(al_len(trl), 0) and al_num_eq(al_len(body), 0)) else trl)
        code = gc.parse_status(al_map_get_or(src, "grpc-status", ""))
        msg = gc.grpc_pct_decode(al_map_get_or(src, "grpc-message", ""))
        if ((not al_num_eq(status, 200)) and ((code < 0) or al_num_eq(code, 0))):
            return acr_grpc_stream__make_grpcstreamresponse(
                gc.grpc_http_status_to_code(status),
                ("HTTP status " + str(status)),
                None,
                headers,
                trailers
            )
        elif ((not al_truthy(gc.grpc_content_type_p(al_map_get_or(hdrs, "content-type", "")))) and
            ((code < 0) or al_num_eq(code, 0))):
            return acr_grpc_stream__make_grpcstreamresponse(
                2,
                "invalid response content-type",
                None,
                headers,
                trailers
            )
        elif (code < 0):
            return acr_grpc_stream__make_grpcstreamresponse(
                13,
                "missing or malformed grpc-status",
                None,
                headers,
                trailers
            )
        else:
            __xar_m_2 = pb.grpc_decode_stream(body)
            if False:
                return acr_grpc_stream__make_grpcstreamresponse(
                    13,
                    ("malformed grpc response frame: " + e),
                    None,
                    headers,
                    trailers
                )
            elif False:
                if al_truthy(acr_grpc_stream__frames_compressed(frames)):
                    return acr_grpc_stream__make_grpcstreamresponse(
                        13,
                        "compressed message without grpc-encoding",
                        None,
                        headers,
                        trailers
                    )
                else:
                    return acr_grpc_stream__make_grpcstreamresponse(
                        code,
                        msg,
                        acr_grpc_stream__frame_payloads(frames, None),
                        headers,
                        trailers
                    )
            else:
                return None
    elif False:
        return acr_grpc_stream__stream_err((1 if al_num_eq(code, 8) else (14 if al_num_eq(code, 7) else 13)), ("stream reset (HTTP/2 error " + str(code) + ")"))
    elif False:
        return acr_grpc_stream__stream_err(14, ("connection GOAWAY (HTTP/2 error " + str(code) + ")"))
    elif False:
        if al_equal(detail, "request timeout"):
            return acr_grpc_stream__stream_err(4, "deadline exceeded")
        else:
            return acr_grpc_stream__stream_err(14, detail)
    else:
        return None

# One-shot replies isolate late admission, completion and reset messages from the next call.
@dataclass(frozen=True)
class AcrGrpcStream__GrpcCallDone:
    from_: Pid[AcrGrpcStream__GrpcCallReply]
    res: h2.H2result

AcrGrpcStream__GrpcCallReply = AcrGrpcStream__GrpcCallDone

# Perform one H2 request bounded by monotonic deadline until, cancelling on timeout.
# local
# !caps: (!io !actors)
def acr_grpc_stream__call_h2(client: h2.H2client, path: str, body: str, md: dict[str, str], timeout_p: bool, until: int) -> h2.H2result:
    left = gc.ms_until(until, net.acr_monotonic_ns())
    if al_num_eq(left, 0):
        return h2.h2err("request timeout")
    else:
        handle = h2.acr_h2_request_async_within(
            client,
            "POST",
            path,
            gc.call_headers(md, (left if al_truthy(timeout_p) else 0)),
            body,
            left
        )
        remaining = gc.ms_until(until, net.acr_monotonic_ns())
        r = (h2.h2err("request timeout") if al_num_eq(remaining, 0) else h2.acr_h2_await(handle, remaining))
        sid = h2.h2streamhandle_stream_id(handle)
        __xar_m = r
        if False:
            if (al_equal(detail, "request timeout") and (sid >= 0)):
                h2.acr_h2_cancel_stream(client, sid)
        else:
            None
        return r

# Consume the down notice of a proxy that is exiting so no monitor message outlives the call.
# local
# !caps: !actors
def acr_grpc_stream__call_reap(proxy: Pid[AcrGrpcStream__GrpcCallReply]) -> bool:
    __xar_msg = recv_timeout(2000)  # recv-match
    if __xar_msg is None:
        return None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, proxy)):
                return True

# After the caller's deadline, collect the proxy's final reply or normal exit.
# local
# !caps: !actors
def acr_grpc_stream__call_wind_down(proxy: Pid[AcrGrpcStream__GrpcCallReply]) -> h2.H2result:
    __xar_msg = recv_timeout(2000)  # recv-match
    if __xar_msg is None:
        return h2.h2err("request timeout")
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrGrpcStream__GrpcCallDone(from_, r) if al_equal(from_, proxy):
                acr_grpc_stream__call_reap(proxy)
                return r
            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, proxy)):
                return h2.h2err("request timeout")

# Wait for the proxy's reply until the deadline, consuming its down notice on every path.
# local
# !caps: (!io !actors)
def acr_grpc_stream__call_await(proxy: Pid[AcrGrpcStream__GrpcCallReply], until: int) -> h2.H2result:
    __xar_msg = recv_timeout(gc.ms_until(until, net.acr_monotonic_ns()))  # recv-match
    if __xar_msg is None:
        return acr_grpc_stream__call_wind_down(proxy)
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrGrpcStream__GrpcCallDone(from_, r) if al_equal(from_, proxy):
                acr_grpc_stream__call_reap(proxy)
                return r
            case [_xa_m0, p, reason] if (_xa_m0 == sym("down") and al_equal(p, proxy)):
                if al_eq(reason, sym("normal")):
                    return h2.h2err("request timeout")
                else:
                    return h2.h2err("request proxy failed")

# Proxy body of one unary/server-stream call, spawned with plain arguments.
# local
# !caps: (!io !actors)
def acr_grpc_stream__call_proxy(me: Pid[AcrGrpcStream__GrpcCallReply], client: h2.H2client, path: str, body: str, md: dict[str, str], timeout_p: bool, until: int) -> str:
    r = acr_grpc_stream__call_h2(client, path, body, md, timeout_p, until)
    if (gc.ms_until(until, net.acr_monotonic_ns()) > 0):
        send(me, AcrGrpcStream__GrpcCallDone(self(), r))
    return sym("done")

# Execute a raw gRPC call over an H2Client under one deadline in a monitored proxy actor.
# !caps: (!io !actors)
def acr_grpc_stream__grpc_call_raw_impl(client: h2.H2client, path: str, body: str, md: dict[str, str], timeout_ms: int) -> AcrGrpcStream__GrpcStreamResponse:
    if (not al_truthy(gc.grpc_path_ok(path))):
        return acr_grpc_stream__stream_err(3, "invalid grpc request path")
    else:
        wait = (gc.imin(timeout_ms, 86400000) if (timeout_ms > 0) else 3600000)
        until = al_wrap((net.acr_monotonic_ns() + al_wrap((wait * 1000000))))
        me: Pid[AcrGrpcStream__GrpcCallReply] = self()
        proxy: Pid[AcrGrpcStream__GrpcCallReply] = spawn(acr_grpc_stream__call_proxy, [me, client, path, body, md, al_bool((timeout_ms > 0)), until])
        monitor(proxy)
        return acr_grpc_stream__interpret_h2(acr_grpc_stream__call_await(proxy, until))

# Connect a cleartext h2c unary/server-streaming gRPC client to host:port; nil on failure.
# !caps: (!io !actors)
def acr_grpc_stream__grpc_connect_impl(host: str, port: int) -> AcrGrpcStream__GrpcClient | None:
    fd = net.acr_tcp_connect_opt(host, port, 10000)
    if (fd is None):
        return None
    else:
        tr = h2.h2tcptransport(fd)
        auth = (host + ":" + str(port))
        c = h2.acr_h2_connect_transport_opts(tr, auth, "http", 16777221)
        if (c is None):
            return None
        else:
            return acr_grpc_stream__make_grpcclient(c, tr, None, auth, 0, "", "")

# Connect a TLS 1.3 ALPN h2 unary/server-streaming gRPC client; nil on failure or ALPN mismatch.
# !caps: (!io !fs-ro !actors !try)
def acr_grpc_stream__grpc_connect_tls_impl(host: str, port: int, sni: str, opts: dict[str, str]) -> AcrGrpcStream__GrpcClient | None:
    link = acr_grpc_stream__grpc_h2_connect_tls(host, port, sni, opts)
    if (link is None):
        return None
    else:
        tr = acr_grpc_stream__grpctlslink_transport(link)
        auth = ((sni if (al_len(sni) > 0) else host) + ":" + str(port))
        c = h2.acr_h2_connect_transport_opts(tr, auth, "https", 16777221)
        if (c is None):
            return None
        else:
            return acr_grpc_stream__make_grpcclient(
                c,
                tr,
                acr_grpc_stream__grpctlslink_ctl(link),
                auth,
                acr_grpc_stream__grpctlslink_cipher(link),
                acr_grpc_stream__grpctlslink_alpn(link),
                acr_grpc_stream__grpctlslink_peer_cert(link)
            )

# Perform a server-streaming call returning every response message.
# !caps: (!io !actors)
def acr_grpc_stream__grpc_call_stream_impl(c: AcrGrpcStream__GrpcClient, service: str, method: str, req: str, md: dict[str, str], timeout_ms: int) -> AcrGrpcStream__GrpcStreamResponse:
    __xar_m = pb.grpc_encode_frame(None, req)
    if False:
        return acr_grpc_stream__stream_err(8, e)
    elif False:
        return acr_grpc_stream__grpc_call_raw_impl(acr_grpc_stream__grpcclient_h2(c), ("/" + service + "/" + method), wire, md, timeout_ms)
    else:
        return None

# Perform a unary call: a successful response must carry exactly one message.
# !caps: (!io !actors)
def acr_grpc_stream__grpc_call_impl(c: AcrGrpcStream__GrpcClient, service: str, method: str, req: str, md: dict[str, str], timeout_ms: int) -> AcrGrpcStream__GrpcResponse:
    r = acr_grpc_stream__grpc_call_stream_impl(c, service, method, req, md, timeout_ms)
    msgs = acr_grpc_stream__grpcstreamresponse_messages(r)
    hs = acr_grpc_stream__grpcstreamresponse_headers(r)
    ts = acr_grpc_stream__grpcstreamresponse_trailers(r)
    if (not al_num_eq(acr_grpc_stream__grpcstreamresponse_status(r), 0)):
        return acr_grpc_stream__make_grpcresponse(
            acr_grpc_stream__grpcstreamresponse_status(r),
            acr_grpc_stream__grpcstreamresponse_message(r),
            "",
            hs,
            ts
        )
    elif (not al_num_eq(al_len(msgs), 1)):
        return acr_grpc_stream__make_grpcresponse(
            13,
            ("unary response must carry exactly one message, got " + str(al_len(msgs))),
            "",
            hs,
            ts
        )
    else:
        return acr_grpc_stream__make_grpcresponse(
            0,
            acr_grpc_stream__grpcstreamresponse_message(r),
            head(msgs),
            hs,
            ts
        )

# Rotate a GrpcClient's TLS sending keys; nil on h2c.
# !caps: !actors
def acr_grpc_stream__grpc_rekey_impl(c: AcrGrpcStream__GrpcClient, request_peer: bool) -> bool:
    ctl = acr_grpc_stream__grpcclient_ctl(c)
    if (ctl is None):
        return None
    else:
        return acr_grpc_stream__grpc_h2_tls_rekey(ctl, request_peer)

# Close a GrpcClient and confirm transport closure within 5 s.
# !caps: (!io !actors)
def acr_grpc_stream__grpc_close_impl(c: AcrGrpcStream__GrpcClient) -> bool:
    __xar_m = acr_grpc_stream__grpcclient_transport(c)
    if False:
        return h2.acr_h2_close(acr_grpc_stream__grpcclient_h2(c))
    elif False:
        until = gt.tls_until(5000)
        monitor(writer)
        ok = h2.acr_h2_close(acr_grpc_stream__grpcclient_h2(c))
        __xar_msg = recv_timeout(gt.tls_left(until))  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m_2 = __xar_msg[1]
            match __xar_m_2:
                case [_xa_m0, p, reason] if (_xa_m0 == sym("down") and al_equal(p, writer)):
                    return (al_eq(reason, sym("normal")) if al_truthy(ok) else None)
    else:
        return None

# Replies sent from the streaming client coordinator back to caller actors.
@dataclass(frozen=True)
class AcrGrpcStream__GcOpenRes:
    tok: int
    sid: int

@dataclass(frozen=True)
class AcrGrpcStream__GcBoolRes:
    tok: int
    ok: bool

@dataclass(frozen=True)
class AcrGrpcStream__GcRecvRes:
    tok: int
    item: AcrGrpcStream__GrpcRecvItem

@dataclass(frozen=True)
class AcrGrpcStream__GcFinishRes:
    tok: int
    resp: AcrGrpcStream__GrpcStreamResponse

AcrGrpcStream__GcReply = AcrGrpcStream__GcOpenRes | AcrGrpcStream__GcBoolRes | AcrGrpcStream__GcRecvRes | AcrGrpcStream__GcFinishRes

# Reader flow-control acknowledgement so the client frame reader delivers one frame at a time.
@dataclass(frozen=True)
class AcrGrpcStream__GcReadNext:
    pass

AcrGrpcStream__GcReadAck = AcrGrpcStream__GcReadNext

# Commands accepted by the streaming client connection coordinator actor.
@dataclass(frozen=True)
class AcrGrpcStream__GcInFrame:
    frame: h2.H2frame

@dataclass(frozen=True)
class AcrGrpcStream__GcInEnd:
    code: int
    detail: str

@dataclass(frozen=True)
class AcrGrpcStream__GcOpen:
    path: str
    md: dict[str, str]
    timeout_ms: int
    reply_to: Pid[AcrGrpcStream__GcReply]
    tok: int

@dataclass(frozen=True)
class AcrGrpcStream__GcSend:
    sid: int
    payload: str
    reply_to: Pid[AcrGrpcStream__GcReply]
    tok: int

@dataclass(frozen=True)
class AcrGrpcStream__GcSendCancel:
    sid: int
    tok: int

@dataclass(frozen=True)
class AcrGrpcStream__GcCloseSend:
    sid: int
    reply_to: Pid[AcrGrpcStream__GcReply]
    tok: int

@dataclass(frozen=True)
class AcrGrpcStream__GcCloseSendCancel:
    sid: int
    tok: int

@dataclass(frozen=True)
class AcrGrpcStream__GcRecv:
    sid: int
    reply_to: Pid[AcrGrpcStream__GcReply]
    tok: int

@dataclass(frozen=True)
class AcrGrpcStream__GcRecvCancel:
    sid: int
    tok: int

@dataclass(frozen=True)
class AcrGrpcStream__GcCancel:
    sid: int

@dataclass(frozen=True)
class AcrGrpcStream__GcFinish:
    sid: int
    reply_to: Pid[AcrGrpcStream__GcReply]
    tok: int

@dataclass(frozen=True)
class AcrGrpcStream__GcClose:
    reply_to: Pid[AcrGrpcStream__GcReply]
    tok: int

AcrGrpcStream__GcMsg = AcrGrpcStream__GcInFrame | AcrGrpcStream__GcInEnd | AcrGrpcStream__GcOpen | AcrGrpcStream__GcSend | AcrGrpcStream__GcSendCancel | AcrGrpcStream__GcCloseSend | AcrGrpcStream__GcCloseSendCancel | AcrGrpcStream__GcRecv | AcrGrpcStream__GcRecvCancel | AcrGrpcStream__GcCancel | AcrGrpcStream__GcFinish | AcrGrpcStream__GcClose

# Multiplexed streaming gRPC client connection handle (supports concurrent bidi & client streams).
@dataclass(frozen=True)
class AcrGrpcStream__GrpcStreamConn:
    coord: Pid[AcrGrpcStream__GcMsg]
    transport: h2.H2transport
    ctl: Pid[gt.Grpctlsctl] | None
    authority: str
    cipher: int
    alpn: str
    peer_cert: str

# Handle to one open client-streaming or bidirectional gRPC stream on a GrpcStreamConn.
@dataclass(frozen=True)
class AcrGrpcStream__GrpcClientStream:
    coord: Pid[AcrGrpcStream__GcMsg]
    sid: int
    deadline: int

# Per-stream state tracked inside the streaming client connection coordinator.
@dataclass(frozen=True)
class AcrGrpcStream__GcStream:
    send_win: int
    out: AcrGrpcStream__MsgQueue
    out_off: int
    out_bytes: int
    local_closing: bool
    local_closed: bool
    recv_win: int
    unacked: int
    headers_done: bool
    http_status: int
    interim: int
    clen: int
    recv_bytes: int
    headers: dict[str, str]
    trailers: dict[str, str]
    in_buf: AcrGrpcStream__GrpcInput
    in_msgs: AcrGrpcStream__MsgQueue
    done: bool
    status: int
    message: str
    deadline: int
    send_waiter: tuple[Pid[AcrGrpcStream__GcReply], int] | None
    close_waiter: tuple[Pid[AcrGrpcStream__GcReply], int] | None
    recv_waiter: tuple[Pid[AcrGrpcStream__GcReply], int] | None
    finish_waiter: tuple[Pid[AcrGrpcStream__GcReply], int] | None

# Complete state of a streaming client connection coordinator.
@dataclass(frozen=True)
class AcrGrpcStream__GcConn:
    tr: h2.H2transport
    scheme: str
    authority: str
    dec: h2.Hpackctx
    enc: h2.Hpackctx
    streams: dict[int, AcrGrpcStream__GcStream]
    next_sid: int
    cont_sid: int
    cont_chunks: list[str]
    cont_es: bool
    conn_recv_win: int
    conn_unacked: int
    conn_send_win: int
    peer_init_win: int
    peer_max_frame: int
    peer_max_streams: int
    goaway_in: bool
    got_settings: bool
    ctl_recv: int
    max_recv: int
    max_send: int
    wbuf: list[str]

# Result of one outbound DATA drain pass on the streaming client.
@dataclass(frozen=True)
class AcrGrpcStream__GcPass:
    st: AcrGrpcStream__GcConn
    progressed: bool

# Per-stream initial receive window advertised by the streaming client (1 MiB).
# local
def acr_grpc_stream__gc_stream_win() -> int:
    return 1048576

# Connection receive window advertised by the streaming client (16 MiB).
# local
def acr_grpc_stream__gc_conn_win() -> int:
    return 16777216

# Queued outbound bytes per stream above which grpc-client-send blocks for backpressure.
# local
def acr_grpc_stream__gc_send_bound() -> int:
    return 1048576

# Append wire bytes to the coordinator's outbound buffer.
# local
def acr_grpc_stream__gc_push(st: AcrGrpcStream__GcConn, wire: str) -> AcrGrpcStream__GcConn:
    return acr_grpc_stream__gcconn_with_wbuf(st, cons(wire, acr_grpc_stream__gcconn_wbuf(st)))

# Store an updated per-stream record.
# local
def acr_grpc_stream__gc_put(st: AcrGrpcStream__GcConn, sid: int, s: AcrGrpcStream__GcStream) -> AcrGrpcStream__GcConn:
    return acr_grpc_stream__gcconn_with_streams(st, map_put(acr_grpc_stream__gcconn_streams(st), sid, s))

# HPACK-encode header pairs and queue HEADERS/CONTINUATION frames.
# local
def acr_grpc_stream__gc_emit_headers(st: AcrGrpcStream__GcConn, sid: int, pairs: list[tuple[str, str]], es: bool) -> AcrGrpcStream__GcConn:
    enc = h2.acr_h2_hpack_encode(acr_grpc_stream__gcconn_enc(st), pairs, True)
    return acr_grpc_stream__gc_push(acr_grpc_stream__gcconn_with_enc(st, tail(enc)), gc.header_frames(sid, head(enc), 0, acr_grpc_stream__gcconn_peer_max_frame(st), es, True, None))

# Reply with a boolean result to an optional waiter.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_ack_bool(w: tuple[Pid[AcrGrpcStream__GcReply], int] | None, ok: bool) -> bool:
    if (w is None):
        None
    else:
        gt.grpc_send(head(w), AcrGrpcStream__GcBoolRes(tail(w), ok))
    return True

# Reply with a received item to an optional waiter.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_ack_recv(w: tuple[Pid[AcrGrpcStream__GcReply], int] | None, item: AcrGrpcStream__GrpcRecvItem) -> bool:
    if (w is None):
        None
    else:
        gt.grpc_send(head(w), AcrGrpcStream__GcRecvRes(tail(w), item))
    return True

# Reply with a final GrpcStreamResponse to an optional finish waiter.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_ack_finish(w: tuple[Pid[AcrGrpcStream__GcReply], int] | None, resp: AcrGrpcStream__GrpcStreamResponse) -> bool:
    if (w is None):
        None
    else:
        gt.grpc_send(head(w), AcrGrpcStream__GcFinishRes(tail(w), resp))
    return True

# Convert a completed GcStream into its GrpcStreamResponse.
# local
def acr_grpc_stream__gc_stream_resp(s: AcrGrpcStream__GcStream) -> AcrGrpcStream__GrpcStreamResponse:
    return acr_grpc_stream__make_grpcstreamresponse(
        acr_grpc_stream__gcstream_status(s),
        acr_grpc_stream__gcstream_message(s),
        acr_grpc_stream__mq_to_list(acr_grpc_stream__gcstream_in_msgs(s)),
        acr_grpc_stream__gcstream_headers(s),
        acr_grpc_stream__gcstream_trailers(s)
    )

# Mark stream sid completed with status/message, waking pending send/close/recv/finish waiters.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_complete_stream(st: AcrGrpcStream__GcConn, sid: int, status: int, message: str, trailers: dict[str, str]) -> AcrGrpcStream__GcConn:
    ss = acr_grpc_stream__gcconn_streams(st)
    if ((not (sid in ss)) or al_truthy(acr_grpc_stream__gcstream_done(ss.get(sid)))):
        return st
    else:
        s = ss.get(sid)
        s1 = acr_grpc_stream__gcstream_with_trailers(
            acr_grpc_stream__gcstream_with_message(
                acr_grpc_stream__gcstream_with_status(acr_grpc_stream__gcstream_with_done(s, True), status),
                message
            ),
            trailers
        )
        acr_grpc_stream__gc_ack_bool(acr_grpc_stream__gcstream_send_waiter(s1), None)
        acr_grpc_stream__gc_ack_bool(acr_grpc_stream__gcstream_close_waiter(s1), None)
        rw = acr_grpc_stream__gcstream_recv_waiter(s1)
        mq = acr_grpc_stream__gcstream_in_msgs(s1)
        s2 = (s1 if (rw is None) else ((
            lambda pr:
                (
                    lambda m:
                        ((acr_grpc_stream__gc_ack_recv(rw, AcrGrpcStream__GrpcRecvMsg(m)) if (not (m is None)) else None), acr_grpc_stream__gcstream_with_recv_waiter(
                            acr_grpc_stream__gcstream_with_in_msgs(s1, tail(pr)),
                            None
                        ))[-1]
                )(head(pr))
        )(acr_grpc_stream__mq_pop(mq)) if (not al_truthy(acr_grpc_stream__mq_empty_p(mq))) else ((acr_grpc_stream__gc_ack_recv(rw, AcrGrpcStream__GrpcRecvEof()), acr_grpc_stream__gcstream_with_recv_waiter(s1, None))[-1] if al_num_eq(status, 0) else (acr_grpc_stream__gc_ack_recv(rw, AcrGrpcStream__GrpcRecvErr(status, message)), acr_grpc_stream__gcstream_with_recv_waiter(s1, None))[-1])))
        fw = acr_grpc_stream__gcstream_finish_waiter(s2)
        s3 = acr_grpc_stream__gcstream_with_close_waiter(
            acr_grpc_stream__gcstream_with_send_waiter(s2, None),
            None
        )
        if (not (fw is None)):
            acr_grpc_stream__gc_ack_finish(fw, acr_grpc_stream__gc_stream_resp(s3))
            return acr_grpc_stream__gcconn_with_streams(st, map_del(ss, sid))
        else:
            return acr_grpc_stream__gc_put(st, sid, s3)

# Send one outbound DATA frame for stream s when windows permit.
# local
def acr_grpc_stream__gc_send_one(st: AcrGrpcStream__GcConn, sid: int, s: AcrGrpcStream__GcStream) -> AcrGrpcStream__GcPass:
    out = acr_grpc_stream__gcstream_out(s)
    if (al_truthy(acr_grpc_stream__mq_empty_p(out)) or
        al_truthy(acr_grpc_stream__gcstream_done(s)) or
        al_truthy(acr_grpc_stream__gcstream_local_closed(s))):
        return acr_grpc_stream__make_gcpass(st, None)
    else:
        pk = acr_grpc_stream__mq_peek(out)
        head_2 = head(pk)
        out0 = tail(pk)
        off = acr_grpc_stream__gcstream_out_off(s)
        rem = (0 if (head_2 is None) else al_wrap((al_len(head_2) - off)))
        avail = gc.imin(
            gc.imin(acr_grpc_stream__gcconn_conn_send_win(st), acr_grpc_stream__gcstream_send_win(s)),
            gc.imin(gc.imin(acr_grpc_stream__gcconn_peer_max_frame(st), 16384), rem)
        )
        if ((head_2 is None) or (avail <= 0)):
            return acr_grpc_stream__make_gcpass(st, None)
        else:
            noff = al_wrap((off + avail))
            done = al_bool((noff >= al_len(head_2)))
            rest_out = (tail(acr_grpc_stream__mq_pop(out0)) if al_truthy(done) else out0)
            close_now = (
                acr_grpc_stream__gcstream_local_closing(s)
                if al_truthy(acr_grpc_stream__mq_empty_p(rest_out))
                else None
            )
            s1 = acr_grpc_stream__gcstream_with_local_closed(
                acr_grpc_stream__gcstream_with_out_bytes(
                    acr_grpc_stream__gcstream_with_out_off(
                        acr_grpc_stream__gcstream_with_out(
                            acr_grpc_stream__gcstream_with_send_win(s, al_wrap((acr_grpc_stream__gcstream_send_win(s) - avail))),
                            rest_out
                        ),
                        (0 if al_truthy(done) else noff)
                    ),
                    al_wrap((acr_grpc_stream__gcstream_out_bytes(s) - avail))
                ),
                close_now
            )
            frame = h2.acr_h2_encode_frame(0, (1 if al_truthy(close_now) else 0), sid, al_sub(head_2, off, noff))
            st1 = acr_grpc_stream__gc_push(acr_grpc_stream__gcconn_with_conn_send_win(
                st,
                al_wrap((acr_grpc_stream__gcconn_conn_send_win(st) - avail))
            ), frame)
            return acr_grpc_stream__make_gcpass(acr_grpc_stream__gc_put(st1, sid, s1), True)

# Release send/close waiters on stream sid once buffered outbound bytes/count drop below bounds or finish.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_stream_tail(st: AcrGrpcStream__GcConn, sid: int) -> AcrGrpcStream__GcConn:
    ss = acr_grpc_stream__gcconn_streams(st)
    if (not (sid in ss)):
        return st
    else:
        s = ss.get(sid)
        sw = acr_grpc_stream__gcstream_send_waiter(s)
        out = acr_grpc_stream__gcstream_out(s)
        under_bound = (
            al_bool((acr_grpc_stream__mq_pressure_bytes(out) < acr_grpc_stream__gc_send_bound())) and
            al_bool((acr_grpc_stream__msgqueue_count(out) < acr_grpc_stream__mq_max_queued_msgs()))
        )
        s1 = (
            (acr_grpc_stream__gc_ack_bool(sw, True), acr_grpc_stream__gcstream_with_send_waiter(s, None))[-1]
            if ((not (sw is None)) and al_truthy(under_bound))
            else s
        )
        emit_es = (
            (
                acr_grpc_stream__mq_empty_p(acr_grpc_stream__gcstream_out(s1))
                if (not al_truthy(acr_grpc_stream__gcstream_local_closed(s1)))
                else None
            )
            if al_truthy(acr_grpc_stream__gcstream_local_closing(s1))
            else None
        )
        st1 = (
            acr_grpc_stream__gc_push(st, h2.acr_h2_encode_frame(0, 1, sid, ""))
            if al_truthy(emit_es)
            else st
        )
        s2 = (acr_grpc_stream__gcstream_with_local_closed(s1, True) if al_truthy(emit_es) else s1)
        cw = acr_grpc_stream__gcstream_close_waiter(s2)
        s3 = (
            (acr_grpc_stream__gc_ack_bool(cw, True), acr_grpc_stream__gcstream_with_close_waiter(s2, None))[-1]
            if ((not (cw is None)) and al_truthy(acr_grpc_stream__gcstream_local_closed(s2)))
            else s2
        )
        return acr_grpc_stream__gc_put(st1, sid, s3)

# One round-robin pass draining outbound DATA across all streams.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_drain_pass(st: AcrGrpcStream__GcConn, sids: list[int], progressed: bool) -> AcrGrpcStream__GcPass:
    if (sids is None):
        return acr_grpc_stream__make_gcpass(st, progressed)
    else:
        sid = head(sids)
        ss = acr_grpc_stream__gcconn_streams(st)
        if (not (sid in ss)):
            return acr_grpc_stream__gc_drain_pass(st, tail(sids), progressed)
        else:
            r = acr_grpc_stream__gc_send_one(st, sid, ss.get(sid))
            st1 = acr_grpc_stream__gc_stream_tail(acr_grpc_stream__gcpass_st(r), sid)
            return acr_grpc_stream__gc_drain_pass(st1, tail(sids), (progressed if al_truthy(progressed) else acr_grpc_stream__gcpass_progressed(r)))

# Drain outbound DATA until blocked by flow control or 1 MiB leaves the connection window.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_drain_from(st: AcrGrpcStream__GcConn, win0: int) -> AcrGrpcStream__GcConn:
    r = acr_grpc_stream__gc_drain_pass(st, map_keys(acr_grpc_stream__gcconn_streams(st)), None)
    if (al_truthy(acr_grpc_stream__gcpass_progressed(r)) and
        (al_wrap((win0 - acr_grpc_stream__gcconn_conn_send_win(acr_grpc_stream__gcpass_st(r)))) < 1048576)):
        return acr_grpc_stream__gc_drain_from(acr_grpc_stream__gcpass_st(r), win0)
    else:
        return acr_grpc_stream__gcpass_st(r)

# Drain all sendable outbound DATA frames.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_drain(st: AcrGrpcStream__GcConn) -> AcrGrpcStream__GcConn:
    return acr_grpc_stream__gc_drain_from(st, acr_grpc_stream__gcconn_conn_send_win(st))

# Build ordered HTTP/2 request header pairs for opening a client gRPC stream.
# local
def acr_grpc_stream__gc_req_pairs(scheme: str, auth: str, path: str, md: dict[str, str], timeout_ms: int) -> list[tuple[str, str]]:
    hdrs = gc.call_headers(md, timeout_ms)
    ks = map_keys(hdrs)
    return append(
        [cons(":method", "POST"), cons(":scheme", scheme), cons(":path", path), cons(":authority", auth)],
        acr_grpc_stream__gc_map_pairs(hdrs, ks, None)
    )

# Convert a string map to a list of header pairs.
# local
def acr_grpc_stream__gc_map_pairs(m: dict[str, str], ks: list[str], acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (ks is None):
        return reverse(acc)
    else:
        return acr_grpc_stream__gc_map_pairs(m, tail(ks), cons(cons(head(ks), m.get(head(ks))), acc))

# Count active (non-completed) streams on the connection.
# local
def acr_grpc_stream__gc_active_count(ss: dict[int, AcrGrpcStream__GcStream], ks: list[int], acc: int) -> int:
    if (ks is None):
        return acc
    else:
        return acr_grpc_stream__gc_active_count(ss, tail(ks), (acc if al_truthy(acr_grpc_stream__gcstream_done(ss.get(head(ks)))) else al_wrap((acc + 1))))

# Handle GcOpen: validate path and limits, assign odd stream ID, send HEADERS without END_STREAM.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_on_open(st: AcrGrpcStream__GcConn, path: str, md: dict[str, str], timeout_ms: int, reply_to: Pid[AcrGrpcStream__GcReply], tok: int) -> AcrGrpcStream__GcConn:
    sid = acr_grpc_stream__gcconn_next_sid(st)
    if (al_truthy(acr_grpc_stream__gcconn_goaway_in(st)) or
        (not al_truthy(gc.grpc_path_ok(path))) or
        (sid > 2147483647) or
        (acr_grpc_stream__gc_active_count(acr_grpc_stream__gcconn_streams(st), map_keys(acr_grpc_stream__gcconn_streams(st)), 0) >= acr_grpc_stream__gcconn_peer_max_streams(st))):
        gt.grpc_send(reply_to, AcrGrpcStream__GcOpenRes(tok, -1))
        return st
    else:
        deadline = (
            al_wrap((net.acr_monotonic_ns() + al_wrap((gc.imin(timeout_ms, 86400000) * 1000000))))
            if (timeout_ms > 0)
            else 0
        )
        pairs = acr_grpc_stream__gc_req_pairs(acr_grpc_stream__gcconn_scheme(st), acr_grpc_stream__gcconn_authority(st), path, md, timeout_ms)
        s = acr_grpc_stream__make_gcstream(
            acr_grpc_stream__gcconn_peer_init_win(st),
            acr_grpc_stream__mq_empty(),
            0,
            0,
            None,
            None,
            acr_grpc_stream__gc_stream_win(),
            0,
            None,
            0,
            0,
            -1,
            0,
            {},
            {},
            acr_grpc_stream__grpc_input_empty(),
            acr_grpc_stream__mq_empty(),
            None,
            0,
            "",
            deadline,
            None,
            None,
            None,
            None
        )
        st1 = acr_grpc_stream__gc_emit_headers(acr_grpc_stream__gc_put(acr_grpc_stream__gcconn_with_next_sid(st, al_wrap((sid + 2))), sid, s), sid, pairs, None)
        gt.grpc_send(reply_to, AcrGrpcStream__GcOpenRes(tok, sid))
        return st1

# Handle GcSend: frame payload, enforce max-send, queue outbound DATA in O(1), and drain.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_on_send(st: AcrGrpcStream__GcConn, sid: int, payload: str, reply_to: Pid[AcrGrpcStream__GcReply], tok: int) -> AcrGrpcStream__GcConn:
    ss = acr_grpc_stream__gcconn_streams(st)
    w = cons(reply_to, tok)
    if ((not (sid in ss)) or
        al_truthy(acr_grpc_stream__gcstream_done(ss.get(sid))) or
        al_truthy(acr_grpc_stream__gcstream_local_closing(ss.get(sid))) or
        al_truthy(acr_grpc_stream__gcstream_local_closed(ss.get(sid))) or
        (not (acr_grpc_stream__gcstream_send_waiter(ss.get(sid)) is None))):
        acr_grpc_stream__gc_ack_bool(w, None)
        return st
    elif (al_len(payload) > acr_grpc_stream__gcconn_max_send(st)):
        acr_grpc_stream__gc_ack_bool(w, None)
        return st
    else:
        __xar_m = pb.grpc_encode_frame(None, payload)
        if False:
            acr_grpc_stream__gc_ack_bool(w, None)
            return st
        elif False:
            s = ss.get(sid)
            s1 = acr_grpc_stream__gcstream_with_send_waiter(
                acr_grpc_stream__gcstream_with_out_bytes(
                    acr_grpc_stream__gcstream_with_out(
                        s,
                        acr_grpc_stream__mq_push_one(acr_grpc_stream__gcstream_out(s), wire)
                    ),
                    al_wrap((acr_grpc_stream__gcstream_out_bytes(s) + al_len(wire)))
                ),
                w
            )
            return acr_grpc_stream__gc_drain(acr_grpc_stream__gc_put(st, sid, s1))
        else:
            return None

# Handle GcCloseSend: mark stream half-closing and emit END_STREAM once queued DATA is flushed.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_on_close_send(st: AcrGrpcStream__GcConn, sid: int, reply_to: Pid[AcrGrpcStream__GcReply], tok: int) -> AcrGrpcStream__GcConn:
    ss = acr_grpc_stream__gcconn_streams(st)
    w = cons(reply_to, tok)
    if ((not (sid in ss)) or al_truthy(acr_grpc_stream__gcstream_done(ss.get(sid)))):
        acr_grpc_stream__gc_ack_bool(w, None)
        return st
    elif al_truthy(acr_grpc_stream__gcstream_local_closed(ss.get(sid))):
        acr_grpc_stream__gc_ack_bool(w, True)
        return st
    else:
        s = ss.get(sid)
        s1 = acr_grpc_stream__gcstream_with_close_waiter(
            acr_grpc_stream__gcstream_with_local_closing(s, True),
            w
        )
        return acr_grpc_stream__gc_stream_tail(acr_grpc_stream__gc_drain(acr_grpc_stream__gc_put(st, sid, s1)), sid)

# Credit stream receive window based solely on complete unconsumed queued messages (excluding the
# in-progress frame in in-buf so large single messages up to max-recv never deadlock), charging
# 64 B per-message overhead and enforcing mq-max-queued-msgs to prevent zero-length message DoS.
# local
def acr_grpc_stream__gc_credit_stream(st: AcrGrpcStream__GcConn, sid: int) -> AcrGrpcStream__GcConn:
    ss = acr_grpc_stream__gcconn_streams(st)
    if (not (sid in ss)):
        return st
    else:
        s = ss.get(sid)
        un = acr_grpc_stream__gcstream_unacked(s)
        mq = acr_grpc_stream__gcstream_in_msgs(s)
        if ((not al_truthy(acr_grpc_stream__gcstream_done(s))) and
            (un >= al_wrap((acr_grpc_stream__gc_stream_win() // 4))) and
            (acr_grpc_stream__mq_pressure_bytes(mq) < al_wrap((acr_grpc_stream__gc_stream_win() // 2))) and
            (acr_grpc_stream__msgqueue_count(mq) < acr_grpc_stream__mq_max_queued_msgs())):
            s1 = acr_grpc_stream__gcstream_with_unacked(
                acr_grpc_stream__gcstream_with_recv_win(s, al_wrap((acr_grpc_stream__gcstream_recv_win(s) + un))),
                0
            )
            return acr_grpc_stream__gc_push(acr_grpc_stream__gc_put(st, sid, s1), h2.acr_h2_frame_window_update(sid, un))
        else:
            return st

# Handle GcRecv: deliver next queued message in O(1), EOF/error if done, or park waiter until data arrives.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_on_recv(st: AcrGrpcStream__GcConn, sid: int, reply_to: Pid[AcrGrpcStream__GcReply], tok: int) -> AcrGrpcStream__GcConn:
    ss = acr_grpc_stream__gcconn_streams(st)
    w = cons(reply_to, tok)
    if (not (sid in ss)):
        acr_grpc_stream__gc_ack_recv(w, AcrGrpcStream__GrpcRecvErr(1, "stream closed"))
        return st
    else:
        s = ss.get(sid)
        mq = acr_grpc_stream__gcstream_in_msgs(s)
        if (not al_truthy(acr_grpc_stream__mq_empty_p(mq))):
            pr = acr_grpc_stream__mq_pop(mq)
            m = head(pr)
            if (not (m is None)):
                acr_grpc_stream__gc_ack_recv(w, AcrGrpcStream__GrpcRecvMsg(m))
            return acr_grpc_stream__gc_credit_stream(acr_grpc_stream__gc_put(st, sid, acr_grpc_stream__gcstream_with_in_msgs(s, tail(pr))), sid)
        elif al_truthy(acr_grpc_stream__gcstream_done(s)):
            if al_num_eq(acr_grpc_stream__gcstream_status(s), 0):
                acr_grpc_stream__gc_ack_recv(w, AcrGrpcStream__GrpcRecvEof())
            else:
                acr_grpc_stream__gc_ack_recv(w, AcrGrpcStream__GrpcRecvErr(
                    acr_grpc_stream__gcstream_status(s),
                    acr_grpc_stream__gcstream_message(s)
                ))
            return st
        else:
            if (not (acr_grpc_stream__gcstream_recv_waiter(s) is None)):
                acr_grpc_stream__gc_ack_recv(acr_grpc_stream__gcstream_recv_waiter(s), AcrGrpcStream__GrpcRecvErr(1, "superseded recv"))
            return acr_grpc_stream__gc_put(st, sid, acr_grpc_stream__gcstream_with_recv_waiter(s, w))

# Retract a timed-out recv waiter without cancelling the stream.
# local
def acr_grpc_stream__gc_on_recv_cancel(st: AcrGrpcStream__GcConn, sid: int, tok: int) -> AcrGrpcStream__GcConn:
    ss = acr_grpc_stream__gcconn_streams(st)
    if (not (sid in ss)):
        return st
    else:
        s = ss.get(sid)
        rw = acr_grpc_stream__gcstream_recv_waiter(s)
        if ((not (rw is None)) and al_num_eq(tail(rw), tok)):
            return acr_grpc_stream__gc_put(st, sid, acr_grpc_stream__gcstream_with_recv_waiter(s, None))
        else:
            return st

# Retract a timed-out send waiter so subsequent sends are not wedged.
# local
def acr_grpc_stream__gc_on_send_cancel(st: AcrGrpcStream__GcConn, sid: int, tok: int) -> AcrGrpcStream__GcConn:
    ss = acr_grpc_stream__gcconn_streams(st)
    if (not (sid in ss)):
        return st
    else:
        s = ss.get(sid)
        sw = acr_grpc_stream__gcstream_send_waiter(s)
        if ((not (sw is None)) and al_num_eq(tail(sw), tok)):
            return acr_grpc_stream__gc_put(st, sid, acr_grpc_stream__gcstream_with_send_waiter(s, None))
        else:
            return st

# Retract a timed-out close-send waiter without wedging the stream.
# local
def acr_grpc_stream__gc_on_close_send_cancel(st: AcrGrpcStream__GcConn, sid: int, tok: int) -> AcrGrpcStream__GcConn:
    ss = acr_grpc_stream__gcconn_streams(st)
    if (not (sid in ss)):
        return st
    else:
        s = ss.get(sid)
        cw = acr_grpc_stream__gcstream_close_waiter(s)
        if ((not (cw is None)) and al_num_eq(tail(cw), tok)):
            return acr_grpc_stream__gc_put(st, sid, acr_grpc_stream__gcstream_with_close_waiter(s, None))
        else:
            return st

# Handle GcCancel: send RST_STREAM(CANCEL) if still active and delete stream state immediately.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_on_cancel(st: AcrGrpcStream__GcConn, sid: int) -> AcrGrpcStream__GcConn:
    ss = acr_grpc_stream__gcconn_streams(st)
    if (not (sid in ss)):
        return st
    else:
        s = ss.get(sid)
        st1 = (
            st
            if al_truthy(acr_grpc_stream__gcstream_done(s))
            else acr_grpc_stream__gc_push(st, h2.acr_h2_frame_rst_stream(sid, 8))
        )
        acr_grpc_stream__gc_ack_bool(acr_grpc_stream__gcstream_send_waiter(s), None)
        acr_grpc_stream__gc_ack_bool(acr_grpc_stream__gcstream_close_waiter(s), None)
        acr_grpc_stream__gc_ack_recv(acr_grpc_stream__gcstream_recv_waiter(s), AcrGrpcStream__GrpcRecvErr(1, "cancelled"))
        acr_grpc_stream__gc_ack_finish(acr_grpc_stream__gcstream_finish_waiter(s), acr_grpc_stream__stream_err(1, "cancelled"))
        return acr_grpc_stream__gcconn_with_streams(st1, map_del(acr_grpc_stream__gcconn_streams(st1), sid))

# Handle GcFinish: return final status/trailers/remaining-messages immediately if done, else wait.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_on_finish(st: AcrGrpcStream__GcConn, sid: int, reply_to: Pid[AcrGrpcStream__GcReply], tok: int) -> AcrGrpcStream__GcConn:
    ss = acr_grpc_stream__gcconn_streams(st)
    w = cons(reply_to, tok)
    if (not (sid in ss)):
        acr_grpc_stream__gc_ack_finish(w, acr_grpc_stream__stream_err(1, "stream closed"))
        return st
    else:
        s = ss.get(sid)
        if al_truthy(acr_grpc_stream__gcstream_done(s)):
            acr_grpc_stream__gc_ack_finish(w, acr_grpc_stream__gc_stream_resp(s))
            return acr_grpc_stream__gcconn_with_streams(st, map_del(ss, sid))
        else:
            return acr_grpc_stream__gc_put(st, sid, acr_grpc_stream__gcstream_with_finish_waiter(s, w))

# True when stream id sid is invalid or still idle on this client connection (even or >= next-sid).
# local
def acr_grpc_stream__gc_idle_or_bad_sid_p(st: AcrGrpcStream__GcConn, sid: int) -> bool:
    return (
        al_bool((sid <= 0)) or
        (al_bool(al_num_eq((sid & 1), 0)) or al_bool((sid >= acr_grpc_stream__gcconn_next_sid(st))))
    )

# Interpret terminal gRPC status from response headers or trailers.
# local
def acr_grpc_stream__gc_resolve_status(http_status: int, hdrs: dict[str, str], trl: dict[str, str], trailers_only: bool) -> tuple[int, str]:
    src = (hdrs if al_truthy(trailers_only) else trl)
    code = gc.parse_status(al_map_get_or(src, "grpc-status", ""))
    msg = gc.grpc_pct_decode(al_map_get_or(src, "grpc-message", ""))
    if ((not al_num_eq(http_status, 200)) and ((code < 0) or al_num_eq(code, 0))):
        return cons(gc.grpc_http_status_to_code(http_status), ("HTTP status " + str(http_status)))
    elif ((not al_truthy(gc.grpc_content_type_p(al_map_get_or(hdrs, "content-type", "")))) and
        ((code < 0) or al_num_eq(code, 0))):
        return cons(2, "invalid response content-type")
    elif (code < 0):
        return cons(13, "missing or malformed grpc-status")
    else:
        return cons(code, msg)

# Send GOAWAY with exact RFC 9113 error code, flush, close transport, fail unfinished streams,
# and serve pending GcRecv/GcFinish/GcClose calls until all streams are collected.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_fatal(st: AcrGrpcStream__GcConn, code: int, detail: str) -> AcrGrpcStream__GcConn | None:
    st1 = acr_grpc_stream__gc_push(st, h2.acr_h2_frame_goaway(0, code, detail))
    acr_grpc_stream__gc_flush(st1)
    acr_grpc_stream__gc_closed_loop(acr_grpc_stream__gc_shutdown(st1, detail))
    return None

# Enforce the RFC 9113 control-frame ACK budget for server PING and SETTINGS frames.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_ctl_reserve(st: AcrGrpcStream__GcConn) -> AcrGrpcStream__GcConn | None:
    nrecv = al_wrap((acr_grpc_stream__gcconn_ctl_recv(st) + 1))
    if (nrecv > h2.acr_h2_max_ctl_frames()):
        return acr_grpc_stream__gc_fatal(st, 11, "control frame flood")
    else:
        return acr_grpc_stream__gcconn_with_ctl_recv(st, nrecv)

# Process a complete decoded HEADERS/CONTINUATION block for client stream sid.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_finish_headers(st: AcrGrpcStream__GcConn, sid: int, block: str, es: bool) -> AcrGrpcStream__GcConn | None:
    __xar_m = gc.gs_hpack_decode(acr_grpc_stream__gcconn_dec(st), block, 0, 0, 0, 0, None)
    if False:
        return acr_grpc_stream__gc_fatal(st, 9, detail)
    elif False:
        st1 = acr_grpc_stream__gcconn_with_dec(st, dec1)
        ss = acr_grpc_stream__gcconn_streams(st1)
        if ((not (sid in ss)) or al_truthy(acr_grpc_stream__gcstream_done(ss.get(sid)))):
            return st1
        else:
            s = ss.get(sid)
            if (not al_truthy(acr_grpc_stream__gcstream_headers_done(s))):
                ph = h2c.parse_header_block(pairs, 1)
                perr = h2c.h2parsedheaders_err(ph)
                hst = h2c.h2parsedheaders_status(ph)
                clen = h2c.h2parsedheaders_clen(ph)
                hdrs = gc.md_decode(h2c.h2parsedheaders_headers(ph))
                if (not al_equal(perr, "")):
                    return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st1, h2.acr_h2_frame_rst_stream(sid, 1)), sid, 13, ("malformed response headers: " + perr), {})
                elif ((hst >= 100) and (hst < 200)):
                    if (al_truthy(es) or al_num_eq(hst, 101)):
                        return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st1, h2.acr_h2_frame_rst_stream(sid, 1)), sid, 13, "invalid informational response", {})
                    elif (acr_grpc_stream__gcstream_interim(s) >= 8):
                        return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st1, h2.acr_h2_frame_rst_stream(sid, 11)), sid, 13, "too many interim responses", {})
                    else:
                        return acr_grpc_stream__gc_put(st1, sid, acr_grpc_stream__gcstream_with_interim(s, al_wrap((acr_grpc_stream__gcstream_interim(s) + 1))))
                elif (al_truthy(es) and (clen > 0)):
                    return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st1, h2.acr_h2_frame_rst_stream(sid, 1)), sid, 13, "content-length mismatch", {})
                elif al_truthy(es):
                    st_msg = acr_grpc_stream__gc_resolve_status(hst, hdrs, {}, True)
                    s1 = acr_grpc_stream__gcstream_with_clen(
                        acr_grpc_stream__gcstream_with_headers(
                            acr_grpc_stream__gcstream_with_http_status(
                                acr_grpc_stream__gcstream_with_headers_done(s, True),
                                hst
                            ),
                            hdrs
                        ),
                        clen
                    )
                    return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_put(st1, sid, s1), sid, head(st_msg), tail(st_msg), {})
                else:
                    return acr_grpc_stream__gc_put(st1, sid, acr_grpc_stream__gcstream_with_clen(
                        acr_grpc_stream__gcstream_with_headers(
                            acr_grpc_stream__gcstream_with_http_status(
                                acr_grpc_stream__gcstream_with_headers_done(s, True),
                                hst
                            ),
                            hdrs
                        ),
                        clen
                    ))
            elif (not al_truthy(es)):
                return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st1, h2.acr_h2_frame_rst_stream(sid, 1)), sid, 13, "trailers without END_STREAM", {})
            elif ((acr_grpc_stream__gcstream_clen(s) >= 0) and
                (not al_num_eq(acr_grpc_stream__gcstream_recv_bytes(s), acr_grpc_stream__gcstream_clen(s)))):
                return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st1, h2.acr_h2_frame_rst_stream(sid, 1)), sid, 13, "content-length mismatch", {})
            else:
                ph = h2c.parse_header_block(pairs, 2)
                perr = h2c.h2parsedheaders_err(ph)
                if (not al_equal(perr, "")):
                    return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st1, h2.acr_h2_frame_rst_stream(sid, 1)), sid, 13, ("malformed trailers: " + perr), {})
                else:
                    trl = gc.md_decode(h2c.h2parsedheaders_headers(ph))
                    fr = (
                        cons(13, "truncated grpc response frame")
                        if al_truthy(acr_grpc_stream__grpc_input_pending_p(acr_grpc_stream__gcstream_in_buf(s)))
                        else None
                    )
                    st_msg = (
                        fr
                        if (not (fr is None))
                        else acr_grpc_stream__gc_resolve_status(acr_grpc_stream__gcstream_http_status(s), acr_grpc_stream__gcstream_headers(s), trl, None)
                    )
                    return acr_grpc_stream__gc_complete_stream(st1, sid, head(st_msg), tail(st_msg), trl)
    else:
        return None

# Credit the connection receive window once a quarter of it is consumed.
# local
def acr_grpc_stream__gc_credit_conn(st: AcrGrpcStream__GcConn, n: int) -> AcrGrpcStream__GcConn:
    un = al_wrap((acr_grpc_stream__gcconn_conn_unacked(st) + n))
    if (un >= al_wrap((acr_grpc_stream__gc_conn_win() // 4))):
        return acr_grpc_stream__gc_push(acr_grpc_stream__gcconn_with_conn_unacked(
            acr_grpc_stream__gcconn_with_conn_recv_win(
                st,
                al_wrap((acr_grpc_stream__gcconn_conn_recv_win(st) + un))
            ),
            0
        ), h2.acr_h2_frame_window_update(0, un))
    else:
        return acr_grpc_stream__gcconn_with_conn_unacked(st, un)

# Handle an incoming DATA frame on client stream sid.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_on_data(st: AcrGrpcStream__GcConn, frame: h2.H2frame) -> AcrGrpcStream__GcConn | None:
    sid = h2.h2frame_stream_id(frame)
    flags = h2.h2frame_flags(frame)
    payload = h2.h2frame_payload(frame)
    n = al_len(payload)
    es = al_bool((not al_num_eq((flags & 1), 0)))
    cwin = al_wrap((acr_grpc_stream__gcconn_conn_recv_win(st) - n))
    if al_truthy(acr_grpc_stream__gc_idle_or_bad_sid_p(st, sid)):
        return acr_grpc_stream__gc_fatal(st, 1, "DATA on idle or invalid stream")
    elif (cwin < 0):
        return acr_grpc_stream__gc_fatal(st, 3, "connection receive window exceeded")
    else:
        st0 = acr_grpc_stream__gc_credit_conn(acr_grpc_stream__gcconn_with_conn_recv_win(st, cwin), n)
        ss = acr_grpc_stream__gcconn_streams(st0)
        if ((not (sid in ss)) or al_truthy(acr_grpc_stream__gcstream_done(ss.get(sid)))):
            return st0
        else:
            s = ss.get(sid)
            swin = al_wrap((acr_grpc_stream__gcstream_recv_win(s) - n))
            if (not al_truthy(acr_grpc_stream__gcstream_headers_done(s))):
                return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st0, h2.acr_h2_frame_rst_stream(sid, 1)), sid, 13, "DATA before response HEADERS", {})
            elif (swin < 0):
                return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st0, h2.acr_h2_frame_rst_stream(sid, 3)), sid, 13, "stream flow control error", {})
            else:
                data = gc.strip_data(flags, payload)
                nbytes = al_wrap((acr_grpc_stream__gcstream_recv_bytes(s) + al_len(data)))
                clen = acr_grpc_stream__gcstream_clen(s)
                if ((clen >= 0) and ((nbytes > clen) or (al_truthy(es) and (not al_num_eq(nbytes, clen))))):
                    return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st0, h2.acr_h2_frame_rst_stream(sid, 1)), sid, 13, "content-length mismatch", {})
                else:
                    fr = acr_grpc_stream__grpc_feed_frames(acr_grpc_stream__gcstream_in_buf(s), data, acr_grpc_stream__gcconn_max_recv(st0), es)
                    ferr = acr_grpc_stream__grpcfeedres_err(fr)
                    mq1 = acr_grpc_stream__mq_push_list(acr_grpc_stream__gcstream_in_msgs(s), acr_grpc_stream__grpcfeedres_msgs(fr))
                    rw = acr_grpc_stream__gcstream_recv_waiter(s)
                    deliver = (al_bool((not (rw is None))) and al_bool((not al_truthy(acr_grpc_stream__mq_empty_p(mq1)))))
                    pop_res = (acr_grpc_stream__mq_pop(mq1) if al_truthy(deliver) else cons(None, mq1))
                    pop_m = head(pop_res)
                    rem_mq = tail(pop_res)
                    s1 = acr_grpc_stream__gcstream_with_recv_bytes(
                        acr_grpc_stream__gcstream_with_recv_waiter(
                            acr_grpc_stream__gcstream_with_in_msgs(
                                acr_grpc_stream__gcstream_with_in_buf(
                                    acr_grpc_stream__gcstream_with_unacked(
                                        acr_grpc_stream__gcstream_with_recv_win(s, swin),
                                        al_wrap((acr_grpc_stream__gcstream_unacked(s) + n))
                                    ),
                                    acr_grpc_stream__grpcfeedres_buf(fr)
                                ),
                                rem_mq
                            ),
                            (None if al_truthy(deliver) else rw)
                        ),
                        nbytes
                    )
                    st1 = acr_grpc_stream__gc_credit_stream(acr_grpc_stream__gc_put(st0, sid, s1), sid)
                    if (al_truthy(deliver) and (not (pop_m is None))):
                        acr_grpc_stream__gc_ack_recv(rw, AcrGrpcStream__GrpcRecvMsg(pop_m))
                    if (not (ferr is None)):
                        return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st1, h2.acr_h2_frame_rst_stream(sid, 8)), sid, head(ferr), tail(ferr), {})
                    elif al_truthy(es):
                        st_msg = acr_grpc_stream__gc_resolve_status(acr_grpc_stream__gcstream_http_status(s1), acr_grpc_stream__gcstream_headers(s1), {}, al_bool(al_num_eq(nbytes, 0)))
                        return acr_grpc_stream__gc_complete_stream(st1, sid, head(st_msg), tail(st_msg), {})
                    else:
                        return st1

# Maximum send window across active (non-done) client streams (or -2^32 when none are active).
# local
def acr_grpc_stream__gc_max_win(ss: dict[int, AcrGrpcStream__GcStream], ks: list[int], best: int) -> int:
    if (ks is None):
        return best
    else:
        s = ss.get(head(ks))
        if al_truthy(acr_grpc_stream__gcstream_done(s)):
            return acr_grpc_stream__gc_max_win(ss, tail(ks), best)
        else:
            w = acr_grpc_stream__gcstream_send_win(s)
            return acr_grpc_stream__gc_max_win(ss, tail(ks), (w if (w > best) else best))

# Adjust every active stream send window by delta in one linear pass (overflow already checked against peak).
# local
def acr_grpc_stream__gc_adjust_wins(ss: dict[int, AcrGrpcStream__GcStream], ks: list[int], delta: int) -> dict[int, AcrGrpcStream__GcStream]:
    if (ks is None):
        return ss
    else:
        sid = head(ks)
        s = ss.get(sid)
        if al_truthy(acr_grpc_stream__gcstream_done(s)):
            return acr_grpc_stream__gc_adjust_wins(ss, tail(ks), delta)
        else:
            return acr_grpc_stream__gc_adjust_wins(map_put(ss, sid, acr_grpc_stream__gcstream_with_send_win(s, al_wrap((acr_grpc_stream__gcstream_send_win(s) + delta)))), tail(ks), delta)

# Apply and validate peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning (cons err-code st).
# local
def acr_grpc_stream__gc_settings_loop(st: AcrGrpcStream__GcConn, p: str, _off: int) -> tuple[int, AcrGrpcStream__GcConn]:
    ss = acr_grpc_stream__gcconn_streams(st)
    old_iw = acr_grpc_stream__gcconn_peer_init_win(st)
    mw = (
        acr_grpc_stream__gc_max_win(ss, map_keys(ss), -4294967296)
        if al_truthy(gc.grpc_settings_has_iws_p(p, 0, al_len(p)))
        else -4294967296
    )
    res = gc.grpc_parse_settings(
        p,
        old_iw,
        mw,
        acr_grpc_stream__gcconn_peer_max_frame(st),
        acr_grpc_stream__gcconn_peer_max_streams(st),
        True
    )
    err = gc.grpcsettings_err(res)
    if (not al_num_eq(err, 0)):
        return cons(err, st)
    else:
        enc0 = acr_grpc_stream__gcconn_enc(st)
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
        ss1 = (ss if al_num_eq(delta, 0) else acr_grpc_stream__gc_adjust_wins(ss, map_keys(ss), delta))
        return cons(
            0,
            acr_grpc_stream__gcconn_with_peer_max_streams(
                acr_grpc_stream__gcconn_with_peer_max_frame(
                    acr_grpc_stream__gcconn_with_peer_init_win(
                        acr_grpc_stream__gcconn_with_streams(acr_grpc_stream__gcconn_with_enc(st, enc1), ss1),
                        iw
                    ),
                    gc.grpcsettings_mf(res)
                ),
                gc.grpcsettings_ms(res)
            )
        )

# Handle WINDOW_UPDATE enforcing RFC 9113 Section 6.9.1 zero-increment and 2^31 - 1 overflow rules.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_on_window_update(st: AcrGrpcStream__GcConn, sid: int, inc: int) -> AcrGrpcStream__GcConn | None:
    if (al_num_eq(inc, 0) and al_num_eq(sid, 0)):
        return acr_grpc_stream__gc_fatal(st, 1, "zero connection WINDOW_UPDATE")
    elif al_num_eq(inc, 0):
        if (sid in acr_grpc_stream__gcconn_streams(st)):
            return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st, h2.acr_h2_frame_rst_stream(sid, 1)), sid, 13, "zero stream WINDOW_UPDATE", {})
        elif ((sid >= acr_grpc_stream__gcconn_next_sid(st)) or al_num_eq((sid & 1), 0)):
            return acr_grpc_stream__gc_fatal(st, 1, "zero WINDOW_UPDATE on idle stream")
        else:
            return acr_grpc_stream__gc_push(st, h2.acr_h2_frame_rst_stream(sid, 1))
    elif al_num_eq(sid, 0):
        nw = al_wrap((acr_grpc_stream__gcconn_conn_send_win(st) + inc))
        if (nw > 2147483647):
            return acr_grpc_stream__gc_fatal(st, 3, "connection window overflow")
        else:
            return acr_grpc_stream__gc_drain(acr_grpc_stream__gcconn_with_conn_send_win(st, nw))
    elif (sid in acr_grpc_stream__gcconn_streams(st)):
        s = acr_grpc_stream__gcconn_streams(st).get(sid)
        nw = al_wrap((acr_grpc_stream__gcstream_send_win(s) + inc))
        if (nw > 2147483647):
            return acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st, h2.acr_h2_frame_rst_stream(sid, 3)), sid, 13, "stream send window overflow", {})
        else:
            return acr_grpc_stream__gc_drain(acr_grpc_stream__gc_put(st, sid, acr_grpc_stream__gcstream_with_send_win(s, nw)))
    elif al_truthy(acr_grpc_stream__gc_idle_or_bad_sid_p(st, sid)):
        return acr_grpc_stream__gc_fatal(st, 1, "WINDOW_UPDATE on idle or invalid stream")
    else:
        return st

# Fail all streams above last-sid when GOAWAY arrives or all streams when connection closes.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_fail_streams(st: AcrGrpcStream__GcConn, ks: list[int], last_sid: int, code: int, detail: str) -> AcrGrpcStream__GcConn:
    if (ks is None):
        return st
    else:
        sid = head(ks)
        return acr_grpc_stream__gc_fail_streams((acr_grpc_stream__gc_complete_stream(st, sid, code, detail, {}) if (sid > last_sid) else st), tail(ks), last_sid, code, detail)

# Dispatch one incoming HTTP/2 frame on the streaming client connection.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_on_frame(st: AcrGrpcStream__GcConn, frame: h2.H2frame) -> AcrGrpcStream__GcConn | None:
    ftype = h2.h2frame_ftype(frame)
    flags = h2.h2frame_flags(frame)
    sid = h2.h2frame_stream_id(frame)
    payload = h2.h2frame_payload(frame)
    if (not al_num_eq(acr_grpc_stream__gcconn_cont_sid(st), 0)):
        if ((not al_num_eq(ftype, 9)) or (not al_num_eq(sid, acr_grpc_stream__gcconn_cont_sid(st)))):
            return acr_grpc_stream__gc_fatal(st, 1, "expected CONTINUATION")
        else:
            chunks = cons(payload, acr_grpc_stream__gcconn_cont_chunks(st))
            if ((al_len(chunks) > 64) or (gc.chunks_len(chunks, 0) > 262144)):
                return acr_grpc_stream__gc_fatal(st, 11, "header block too large")
            elif al_num_eq((flags & 4), 0):
                return acr_grpc_stream__gcconn_with_cont_chunks(st, chunks)
            else:
                return acr_grpc_stream__gc_finish_headers(acr_grpc_stream__gcconn_with_cont_es(
                    acr_grpc_stream__gcconn_with_cont_chunks(acr_grpc_stream__gcconn_with_cont_sid(st, 0), None),
                    None
                ), sid, bytes_concat(reverse(chunks)), acr_grpc_stream__gcconn_cont_es(st))
    elif ((not al_truthy(acr_grpc_stream__gcconn_got_settings(st))) and
        (not (al_num_eq(ftype, 4) and al_num_eq((flags & 1), 0)))):
        return acr_grpc_stream__gc_fatal(st, 1, "first server frame must be SETTINGS")
    elif al_num_eq(ftype, 0):
        return acr_grpc_stream__gc_on_data(st, frame)
    elif al_num_eq(ftype, 1):
        if al_truthy(acr_grpc_stream__gc_idle_or_bad_sid_p(st, sid)):
            return acr_grpc_stream__gc_fatal(st, 1, "HEADERS on idle or invalid stream")
        else:
            es = al_bool((not al_num_eq((flags & 1), 0)))
            eh = al_bool((not al_num_eq((flags & 4), 0)))
            block = gc.strip_headers(flags, payload)
            if al_truthy(eh):
                return acr_grpc_stream__gc_finish_headers(st, sid, block, es)
            else:
                return acr_grpc_stream__gcconn_with_cont_es(
                    acr_grpc_stream__gcconn_with_cont_chunks(acr_grpc_stream__gcconn_with_cont_sid(st, sid), [block]),
                    es
                )
    elif al_num_eq(ftype, 3):
        if al_truthy(acr_grpc_stream__gc_idle_or_bad_sid_p(st, sid)):
            return acr_grpc_stream__gc_fatal(st, 1, "RST_STREAM on idle or invalid stream")
        else:
            ecode = gc.rd_u32(payload, 0)
            return acr_grpc_stream__gc_complete_stream(st, sid, (1 if al_num_eq(ecode, 8) else (14 if al_num_eq(ecode, 7) else (8 if al_num_eq(ecode, 11) else 13))), ("stream reset (HTTP/2 error " + str(ecode) + ")"), {})
    elif al_num_eq(ftype, 4):
        if (not al_num_eq((flags & 1), 0)):
            return st
        else:
            r = acr_grpc_stream__gc_settings_loop(st, payload, 0)
            if (not al_num_eq(head(r), 0)):
                return acr_grpc_stream__gc_fatal(st, head(r), "invalid SETTINGS")
            else:
                st1 = acr_grpc_stream__gc_ctl_reserve(acr_grpc_stream__gcconn_with_got_settings(tail(r), True))
                if (st1 is None):
                    return None
                else:
                    return acr_grpc_stream__gc_drain(acr_grpc_stream__gc_push(st1, h2.acr_h2_frame_settings_ack()))
    elif al_num_eq(ftype, 5):
        return acr_grpc_stream__gc_fatal(st, 1, "PUSH_PROMISE received with ENABLE_PUSH=0")
    elif al_num_eq(ftype, 6):
        if (not al_num_eq((flags & 1), 0)):
            return st
        else:
            st1 = acr_grpc_stream__gc_ctl_reserve(st)
            if (st1 is None):
                return None
            else:
                return acr_grpc_stream__gc_push(st1, h2.acr_h2_frame_ping(payload, True))
    elif al_num_eq(ftype, 7):
        lsid = (gc.rd_u32(payload, 0) & 2147483647)
        ecode = gc.rd_u32(payload, 4)
        return acr_grpc_stream__gc_fail_streams(acr_grpc_stream__gcconn_with_goaway_in(st, True), map_keys(acr_grpc_stream__gcconn_streams(st)), lsid, 14, ("connection GOAWAY (HTTP/2 error " + str(ecode) + ")"))
    elif al_num_eq(ftype, 8):
        return acr_grpc_stream__gc_on_window_update(st, sid, (gc.rd_u32(payload, 0) & 2147483647))
    elif al_num_eq(ftype, 9):
        return acr_grpc_stream__gc_fatal(st, 1, "unexpected CONTINUATION")
    else:
        return st

# Expire active streams whose per-RPC deadline elapsed, sending RST_STREAM(CANCEL).
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_expire_due(st: AcrGrpcStream__GcConn, ks: list[int], now: int) -> AcrGrpcStream__GcConn:
    if (ks is None):
        return st
    else:
        sid = head(ks)
        s = acr_grpc_stream__gcconn_streams(st).get(sid)
        d = acr_grpc_stream__gcstream_deadline(s)
        return acr_grpc_stream__gc_expire_due((
            acr_grpc_stream__gc_complete_stream(acr_grpc_stream__gc_push(st, h2.acr_h2_frame_rst_stream(sid, 8)), sid, 4, "deadline exceeded", {})
            if ((not al_truthy(acr_grpc_stream__gcstream_done(s))) and (d > 0) and (d <= now))
            else st
        ), tail(ks), now)

# Earliest active stream deadline in ns, or 0 when no active stream has a deadline.
# local
def acr_grpc_stream__gc_next_deadline(ss: dict[int, AcrGrpcStream__GcStream], ks: list[int], best: int) -> int:
    if (ks is None):
        return best
    else:
        s = ss.get(head(ks))
        d = acr_grpc_stream__gcstream_deadline(s)
        next = (
            d
            if ((not al_truthy(acr_grpc_stream__gcstream_done(s))) and
                (d > 0) and
                (al_num_eq(best, 0) or (d < best)))
            else best
        )
        return acr_grpc_stream__gc_next_deadline(ss, tail(ks), next)

# Flush buffered outbound frames to the transport.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_flush(st: AcrGrpcStream__GcConn) -> bool:
    wb = acr_grpc_stream__gcconn_wbuf(st)
    if (wb is None):
        return True
    else:
        return gt.tr_write_all(acr_grpc_stream__gcconn_tr(st), bytes_concat(reverse(wb)), 10000)

# Shutdown transport and mark every unfinished stream failed with UNAVAILABLE.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_shutdown(st: AcrGrpcStream__GcConn, detail: str) -> AcrGrpcStream__GcConn:
    gt.tr_close(acr_grpc_stream__gcconn_tr(st))
    return acr_grpc_stream__gc_fail_streams(st, map_keys(acr_grpc_stream__gcconn_streams(st)), 0, 14, detail)

# Serve remaining buffered messages and final responses after transport EOF until closed or empty.
# local
# !caps: (!actors !try)
def acr_grpc_stream__gc_closed_loop(st: AcrGrpcStream__GcConn) -> str:
    if al_num_eq(al_len(acr_grpc_stream__gcconn_streams(st)), 0):
        return sym("closed")
    else:
        __xar_msg = recv_timeout(5000)  # recv-match
        if __xar_msg is None:
            return sym("closed")
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrGrpcStream__GcRecv(sid, reply_to, tok):
                    return acr_grpc_stream__gc_closed_loop(acr_grpc_stream__gc_on_recv(st, sid, reply_to, tok))
                case AcrGrpcStream__GcFinish(sid, reply_to, tok):
                    return acr_grpc_stream__gc_closed_loop(acr_grpc_stream__gc_on_finish(st, sid, reply_to, tok))
                case AcrGrpcStream__GcSend(_sid, _p_2, reply_to, tok):
                    gt.grpc_send(reply_to, AcrGrpcStream__GcBoolRes(tok, None))
                    return acr_grpc_stream__gc_closed_loop(st)
                case AcrGrpcStream__GcCloseSend(_sid, reply_to, tok):
                    gt.grpc_send(reply_to, AcrGrpcStream__GcBoolRes(tok, None))
                    return acr_grpc_stream__gc_closed_loop(st)
                case AcrGrpcStream__GcOpen(_p_2, _m, _t, reply_to, tok):
                    gt.grpc_send(reply_to, AcrGrpcStream__GcOpenRes(tok, -1))
                    return acr_grpc_stream__gc_closed_loop(st)
                case AcrGrpcStream__GcCancel(sid):
                    return acr_grpc_stream__gc_closed_loop(acr_grpc_stream__gc_on_cancel(st, sid))
                case AcrGrpcStream__GcClose(reply_to, tok):
                    gt.grpc_send(reply_to, AcrGrpcStream__GcBoolRes(tok, True))
                    return sym("closed")

# Frame reader actor for a streaming client connection (O(wire) cursor + chunk-gather framing).
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_reader_loop(tr: h2.H2transport, buf: str, off: int, coord: Pid[AcrGrpcStream__GcMsg]) -> str:
    match acr_grpc_stream__gs_read_frame_step(tr, buf, off):
        case AcrGrpcStream__GsRfOk(frame, nbuf, noff):
            if (not al_truthy(gt.grpc_send(coord, AcrGrpcStream__GcInFrame(frame)))):
                return sym("coord-gone")
            else:
                __xar_msg = recv_timeout(20000)  # recv-match
                if __xar_msg is None:
                    return sym("coord-timeout")
                else:
                    __xar_m = __xar_msg[1]
                    match __xar_m:
                        case AcrGrpcStream__GcReadNext():
                            return acr_grpc_stream__gc_reader_loop(tr, nbuf, noff, coord)
                        case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, coord)):
                            return sym("coord-down")
        case AcrGrpcStream__GsRfErr(code, detail):
            gt.grpc_send(coord, AcrGrpcStream__GcInEnd(code, detail))
            return sym("proto-err")
        case AcrGrpcStream__GsRfEof():
            gt.grpc_send(coord, AcrGrpcStream__GcInEnd(0, "eof"))
            return sym("eof")

# Handle one coordinator message, returning updated state or nil when connection closed.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_handle_msg(st: AcrGrpcStream__GcConn, reader: Pid[AcrGrpcStream__GcReadAck], until: int) -> AcrGrpcStream__GcConn | None:
    wait_ms = (gc.ms_until(until, net.acr_monotonic_ns()) if (until > 0) else 60000)
    __xar_msg = recv_timeout(wait_ms)  # recv-match
    if __xar_msg is None:
        return st
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrGrpcStream__GcInFrame(frame):
                if al_truthy(gt.grpc_send(reader, AcrGrpcStream__GcReadNext())):
                    return acr_grpc_stream__gc_on_frame(st, frame)
                else:
                    acr_grpc_stream__gc_shutdown(st, "reader unavailable")
                    return None
            case AcrGrpcStream__GcInEnd(code, detail):
                if al_num_eq(code, 0):
                    st1 = acr_grpc_stream__gc_shutdown(st, detail)
                    acr_grpc_stream__gc_closed_loop(st1)
                    return None
                else:
                    return acr_grpc_stream__gc_fatal(st, code, detail)
            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, reader)):
                st1 = acr_grpc_stream__gc_shutdown(st, "connection closed")
                acr_grpc_stream__gc_closed_loop(st1)
                return None
            case AcrGrpcStream__GcOpen(path, md, tmo, reply_to, tok):
                return acr_grpc_stream__gc_on_open(st, path, md, tmo, reply_to, tok)
            case AcrGrpcStream__GcSend(sid, payload, reply_to, tok):
                return acr_grpc_stream__gc_on_send(st, sid, payload, reply_to, tok)
            case AcrGrpcStream__GcSendCancel(sid, tok):
                return acr_grpc_stream__gc_on_send_cancel(st, sid, tok)
            case AcrGrpcStream__GcCloseSend(sid, reply_to, tok):
                return acr_grpc_stream__gc_on_close_send(st, sid, reply_to, tok)
            case AcrGrpcStream__GcCloseSendCancel(sid, tok):
                return acr_grpc_stream__gc_on_close_send_cancel(st, sid, tok)
            case AcrGrpcStream__GcRecv(sid, reply_to, tok):
                return acr_grpc_stream__gc_on_recv(st, sid, reply_to, tok)
            case AcrGrpcStream__GcRecvCancel(sid, tok):
                return acr_grpc_stream__gc_on_recv_cancel(st, sid, tok)
            case AcrGrpcStream__GcCancel(sid):
                return acr_grpc_stream__gc_on_cancel(st, sid)
            case AcrGrpcStream__GcFinish(sid, reply_to, tok):
                return acr_grpc_stream__gc_on_finish(st, sid, reply_to, tok)
            case AcrGrpcStream__GcClose(reply_to, tok):
                st1 = acr_grpc_stream__gc_push(st, h2.acr_h2_frame_goaway(0, 0, "client close"))
                acr_grpc_stream__gc_flush(st1)
                ok = gt.tr_close(acr_grpc_stream__gcconn_tr(st1))
                acr_grpc_stream__gc_fail_streams(st1, map_keys(acr_grpc_stream__gcconn_streams(st1)), 0, 14, "client closed")
                gt.grpc_send(reply_to, AcrGrpcStream__GcBoolRes(tok, ok))
                return None

# Main coordinator loop for a streaming gRPC client connection.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_loop(st: AcrGrpcStream__GcConn, reader: Pid[AcrGrpcStream__GcReadAck]) -> str:
    now = net.acr_monotonic_ns()
    s0 = acr_grpc_stream__gc_drain(acr_grpc_stream__gc_expire_due(st, map_keys(acr_grpc_stream__gcconn_streams(st)), now))
    if (not al_truthy(acr_grpc_stream__gc_flush(s0))):
        acr_grpc_stream__gc_shutdown(s0, "write failed")
        return sym("write-failed")
    else:
        s1 = acr_grpc_stream__gcconn_with_wbuf(s0, None)
        until = acr_grpc_stream__gc_next_deadline(acr_grpc_stream__gcconn_streams(s1), map_keys(acr_grpc_stream__gcconn_streams(s1)), 0)
        r = acr_grpc_stream__gc_handle_msg(s1, reader, until)
        if (r is None):
            return sym("closed")
        else:
            return acr_grpc_stream__gc_loop(r, reader)

# Start a streaming client coordinator over transport tr.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gc_start_conn(tr: h2.H2transport, ctl: Pid[gt.Grpctlsctl] | None, scheme: str, auth: str, cipher: int, alpn: str, peer_cert: str, max_recv: int, max_send: int) -> AcrGrpcStream__GrpcStreamConn | None:
    init_wire = (h2.acr_h2_preface() + h2.acr_h2_frame_settings([cons(2, 0), cons(4, acr_grpc_stream__gc_stream_win()), cons(5, 16384), cons(6, 65536)]) + h2.acr_h2_frame_window_update(0, al_wrap((acr_grpc_stream__gc_conn_win() - 65535))))
    mr = (gc.imin(max_recv, 16777216) if (max_recv > 0) else 4194304)
    ms = (gc.imin(max_send, 16777216) if (max_send > 0) else 4194304)
    if (not al_truthy(gt.tr_write_all(tr, init_wire, 10000))):
        gt.tr_close(tr)
        return None
    else:
        coord = spawn(
            (lambda : (
                lambda me:
                    (
                        lambda reader:
                            (
                                lambda st:
                                    (monitor(reader), acr_grpc_stream__gc_loop(st, reader))[-1]
                            )(acr_grpc_stream__make_gcconn(
                                    tr,
                                    scheme,
                                    auth,
                                    h2.acr_h2_hpack_new(4096),
                                    h2.acr_h2_hpack_new(4096),
                                    {},
                                    1,
                                    0,
                                    None,
                                    None,
                                    acr_grpc_stream__gc_conn_win(),
                                    0,
                                    65535,
                                    65535,
                                    16384,
                                    100,
                                    None,
                                    None,
                                    0,
                                    mr,
                                    ms,
                                    None
                                ))
                    )(spawn(
                            (lambda : (monitor(me), gt.tr_watch(tr), acr_grpc_stream__gc_reader_loop(tr, "", 0, me))[-1]),
                            None
                        ))
            )(self())),
            None
        )
        return acr_grpc_stream__make_grpcstreamconn(coord, tr, ctl, auth, cipher, alpn, peer_cert)

# Connect a cleartext h2c streaming gRPC client with explicit message size bounds.
# !caps: (!io !actors !try)
def acr_grpc_stream__grpc_stream_connect_opts(host: str, port: int, max_recv: int, max_send: int) -> AcrGrpcStream__GrpcStreamConn | None:
    fd = net.acr_tcp_connect_opt(host, port, 10000)
    if (fd is None):
        return None
    else:
        return acr_grpc_stream__gc_start_conn(h2.h2tcptransport(fd), None, "http", (host + ":" + str(port)), 0, "", "", max_recv, max_send)

# Connect a cleartext h2c streaming gRPC client with default 4 MiB message bounds.
# !caps: (!io !actors !try)
def acr_grpc_stream__grpc_stream_connect(host: str, port: int) -> AcrGrpcStream__GrpcStreamConn | None:
    return acr_grpc_stream__grpc_stream_connect_opts(host, port, 4194304, 4194304)

# Connect a TLS 1.3 ALPN h2 streaming gRPC client with explicit message size bounds.
# !caps: (!io !fs-ro !actors !try)
def acr_grpc_stream__grpc_stream_connect_tls_opts(host: str, port: int, sni: str, opts: dict[str, str], max_recv: int, max_send: int) -> AcrGrpcStream__GrpcStreamConn | None:
    link = acr_grpc_stream__grpc_h2_connect_tls(host, port, sni, opts)
    if (link is None):
        return None
    else:
        auth = ((sni if (al_len(sni) > 0) else host) + ":" + str(port))
        return acr_grpc_stream__gc_start_conn(acr_grpc_stream__grpctlslink_transport(link), acr_grpc_stream__grpctlslink_ctl(link), "https", auth, acr_grpc_stream__grpctlslink_cipher(link), acr_grpc_stream__grpctlslink_alpn(link), acr_grpc_stream__grpctlslink_peer_cert(link), max_recv, max_send)

# Connect a TLS 1.3 ALPN h2 streaming gRPC client with default 4 MiB message bounds.
# !caps: (!io !fs-ro !actors !try)
def acr_grpc_stream__grpc_stream_connect_tls(host: str, port: int, sni: str, opts: dict[str, str]) -> AcrGrpcStream__GrpcStreamConn | None:
    return acr_grpc_stream__grpc_stream_connect_tls_opts(host, port, sni, opts, 4194304, 4194304)

# Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
# local
# !caps: !actors
def acr_grpc_stream____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Await any GcReply matching tok from coord up to rem ms, fast-failing if coord exits (zero leaked monitors).
# local
# !caps: !actors
def acr_grpc_stream__await_gc_reply(coord: Pid[AcrGrpcStream__GcMsg], tok: int, slice: int, rem: int) -> AcrGrpcStream__GcReply | None:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda t0, s: AcrGrpcStream__GcOpenRes(t0, s))(__xar_m.tok, __xar_m.sid)
                            if (isinstance(__xar_m, AcrGrpcStream__GcOpenRes) and (lambda t0, s: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.sid))
                            else (
                                (lambda t0, ok: AcrGrpcStream__GcBoolRes(t0, ok))(__xar_m.tok, __xar_m.ok)
                                if (isinstance(__xar_m, AcrGrpcStream__GcBoolRes) and (lambda t0, ok: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.ok))
                                else (
                                    (lambda t0, item: AcrGrpcStream__GcRecvRes(t0, item))(__xar_m.tok, __xar_m.item)
                                    if (isinstance(__xar_m, AcrGrpcStream__GcRecvRes) and (lambda t0, item: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.item))
                                    else (
                                        (lambda t0, resp: AcrGrpcStream__GcFinishRes(t0, resp))(__xar_m.tok, __xar_m.resp)
                                        if (isinstance(__xar_m, AcrGrpcStream__GcFinishRes) and (lambda t0, resp: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.resp))
                                        else None
                                    )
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
    elif al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord)):
        return acr_grpc_stream__await_gc_reply(coord, tok, (al_wrap((slice * 2)) if (slice < 250) else 250), al_wrap((rem - w)))
    else:
        return acr_grpc_stream__await_gc_reply(coord, tok, 0, 0)

# Open a streaming gRPC RPC (bidi or client-stream) on conn; returns nil when refused, closed, or invalid.
# local
# !caps: (!io !actors)
def acr_grpc_stream__open_stream_impl(conn: AcrGrpcStream__GrpcStreamConn, service: str, method: str, md: dict[str, str], timeout_ms: int) -> AcrGrpcStream__GrpcClientStream | None:
    coord = acr_grpc_stream__grpcstreamconn_coord(conn)
    if (not al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord))):
        return None
    else:
        path = ("/" + service + "/" + method)
        tok = net.acr_monotonic_ns()
        deadline = (al_wrap((tok + al_wrap((gc.imin(timeout_ms, 86400000) * 1000000)))) if (timeout_ms > 0) else 0)
        me: Pid[AcrGrpcStream__GcReply] = self()
        send(coord, AcrGrpcStream__GcOpen(path, md, timeout_ms, me, tok))
        sid = (lambda __xar_m: ((lambda s: s)(__xar_m.sid) if isinstance(__xar_m, AcrGrpcStream__GcOpenRes) else -1))(acr_grpc_stream__await_gc_reply(coord, tok, 25, 10000))
        if (sid < 0):
            return None
        else:
            return acr_grpc_stream__make_grpcclientstream(coord, sid, deadline)

# Open a bidirectional streaming RPC on conn; returns nil if the stream cannot be opened.
# !caps: (!io !actors)
def acr_grpc_stream__grpc_open_bidi(conn: AcrGrpcStream__GrpcStreamConn, service: str, method: str, md: dict[str, str], timeout_ms: int) -> AcrGrpcStream__GrpcClientStream | None:
    return acr_grpc_stream__open_stream_impl(conn, service, method, md, timeout_ms)

# Open a client-streaming RPC on conn; returns nil if the stream cannot be opened.
# !caps: (!io !actors)
def acr_grpc_stream__grpc_open_client_stream(conn: AcrGrpcStream__GrpcStreamConn, service: str, method: str, md: dict[str, str], timeout_ms: int) -> AcrGrpcStream__GrpcClientStream | None:
    return acr_grpc_stream__open_stream_impl(conn, service, method, md, timeout_ms)

# Remaining wait budget in ms for a client stream operation (clamped to cap-ms).
# local
# !caps: !io
def acr_grpc_stream__stream_wait_ms(cs: AcrGrpcStream__GrpcClientStream, cap_ms: int) -> int:
    d = acr_grpc_stream__grpcclientstream_deadline(cs)
    if (d > 0):
        return gc.imin(cap_ms, al_wrap((gc.ms_until(d, net.acr_monotonic_ns()) + 2000)))
    else:
        return cap_ms

# Send one framed protobuf payload message on an open client/bidi stream; nil if closed/failed.
# !caps: (!io !actors)
def acr_grpc_stream__grpc_client_send(cs: AcrGrpcStream__GrpcClientStream, payload: str) -> bool:
    coord = acr_grpc_stream__grpcclientstream_coord(cs)
    if (not al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord))):
        return None
    else:
        sid = acr_grpc_stream__grpcclientstream_sid(cs)
        tok = net.acr_monotonic_ns()
        me: Pid[AcrGrpcStream__GcReply] = self()
        wait = acr_grpc_stream__stream_wait_ms(cs, 60000)
        send(coord, AcrGrpcStream__GcSend(sid, payload, me, tok))
        match acr_grpc_stream__await_gc_reply(coord, tok, 25, wait):
            case AcrGrpcStream__GcBoolRes(_, ok):
                return ok
            case _:
                if al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord)):
                    send(coord, AcrGrpcStream__GcSendCancel(sid, tok))
                return None

# Half-close the client send side (HTTP/2 END_STREAM on DATA) after flushing queued messages.
# !caps: (!io !actors)
def acr_grpc_stream__grpc_client_close_send(cs: AcrGrpcStream__GrpcClientStream) -> bool:
    coord = acr_grpc_stream__grpcclientstream_coord(cs)
    if (not al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord))):
        return None
    else:
        sid = acr_grpc_stream__grpcclientstream_sid(cs)
        tok = net.acr_monotonic_ns()
        me: Pid[AcrGrpcStream__GcReply] = self()
        wait = acr_grpc_stream__stream_wait_ms(cs, 30000)
        send(coord, AcrGrpcStream__GcCloseSend(sid, me, tok))
        match acr_grpc_stream__await_gc_reply(coord, tok, 25, wait):
            case AcrGrpcStream__GcBoolRes(_, ok):
                return ok
            case _:
                if al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord)):
                    send(coord, AcrGrpcStream__GcCloseSendCancel(sid, tok))
                return None

# Receive the next framed message (or EOF/error) from the server, waiting at most timeout-ms.
# !caps: (!io !actors)
def acr_grpc_stream__grpc_client_recv_timeout(cs: AcrGrpcStream__GrpcClientStream, timeout_ms: int) -> AcrGrpcStream__GrpcRecvItem:
    coord = acr_grpc_stream__grpcclientstream_coord(cs)
    if (not al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord))):
        return AcrGrpcStream__GrpcRecvErr(14, "connection closed")
    else:
        sid = acr_grpc_stream__grpcclientstream_sid(cs)
        tok = net.acr_monotonic_ns()
        me: Pid[AcrGrpcStream__GcReply] = self()
        wait = (timeout_ms if (timeout_ms > 0) else acr_grpc_stream__stream_wait_ms(cs, 60000))
        send(coord, AcrGrpcStream__GcRecv(sid, me, tok))
        match acr_grpc_stream__await_gc_reply(coord, tok, 25, wait):
            case AcrGrpcStream__GcRecvRes(_, item):
                return item
            case _:
                if al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord)):
                    send(coord, AcrGrpcStream__GcRecvCancel(sid, tok))
                    return AcrGrpcStream__GrpcRecvErr(4, "recv timeout")
                else:
                    return AcrGrpcStream__GrpcRecvErr(14, "connection closed")

# Receive the next framed message (or EOF/error) from the server, bounded by the RPC deadline.
# !caps: (!io !actors)
def acr_grpc_stream__grpc_client_recv(cs: AcrGrpcStream__GrpcClientStream) -> AcrGrpcStream__GrpcRecvItem:
    return acr_grpc_stream__grpc_client_recv_timeout(cs, 0)

# Cancel an active client/bidi stream immediately with HTTP/2 RST_STREAM(CANCEL).
# !caps: !actors
def acr_grpc_stream__grpc_client_cancel(cs: AcrGrpcStream__GrpcClientStream) -> bool:
    send(
        acr_grpc_stream__grpcclientstream_coord(cs),
        AcrGrpcStream__GcCancel(acr_grpc_stream__grpcclientstream_sid(cs))
    )
    return True

# Await stream completion and return final gRPC status, message, headers, trailers, and any unread messages.
# !caps: (!io !actors)
def acr_grpc_stream__grpc_client_finish(cs: AcrGrpcStream__GrpcClientStream) -> AcrGrpcStream__GrpcStreamResponse:
    coord = acr_grpc_stream__grpcclientstream_coord(cs)
    if (not al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord))):
        return acr_grpc_stream__stream_err(14, "connection closed")
    else:
        tok = net.acr_monotonic_ns()
        me: Pid[AcrGrpcStream__GcReply] = self()
        wait = acr_grpc_stream__stream_wait_ms(cs, 60000)
        send(coord, AcrGrpcStream__GcFinish(acr_grpc_stream__grpcclientstream_sid(cs), me, tok))
        match acr_grpc_stream__await_gc_reply(coord, tok, 25, wait):
            case AcrGrpcStream__GcFinishRes(_, resp):
                return resp
            case _:
                if al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord)):
                    return acr_grpc_stream__stream_err(4, "deadline exceeded")
                else:
                    return acr_grpc_stream__stream_err(14, "connection closed")

# Rotate TLS sending keys on a streaming client connection; nil on h2c.
# !caps: !actors
def acr_grpc_stream__grpc_stream_rekey(conn: AcrGrpcStream__GrpcStreamConn, request_peer: bool) -> bool:
    ctl = acr_grpc_stream__grpcstreamconn_ctl(conn)
    if (ctl is None):
        return None
    else:
        return acr_grpc_stream__grpc_h2_tls_rekey(ctl, request_peer)

# Gracefully close a streaming client connection with GOAWAY(NO_ERROR) and wait for closure.
# !caps: (!io !actors !try)
def acr_grpc_stream__grpc_stream_close(conn: AcrGrpcStream__GrpcStreamConn) -> bool:
    coord = acr_grpc_stream__grpcstreamconn_coord(conn)
    tok = net.acr_monotonic_ns()
    me: Pid[AcrGrpcStream__GcReply] = self()
    monitor(coord)
    __xar_m = acr_grpc_stream__grpcstreamconn_transport(conn)
    if False:
        None
    elif False:
        monitor(writer)
    send(coord, AcrGrpcStream__GcClose(me, tok))
    ok = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda t0, r: ((
                                lambda __xar_msg_2:
                                    (
                                        None
                                        if (__xar_msg_2 is None)
                                        else (
                                            lambda __xar_m_2:
                                                (
                                                    (lambda p: True)(head(tail(__xar_m_2)))
                                                    if ((is_pair(__xar_m_2) and al_equal(head(__xar_m_2), sym("down")) and (is_pair(tail(__xar_m_2)) and True and (is_pair(tail(tail(__xar_m_2))) and True and (tail(tail(tail(__xar_m_2))) is None)))) and (lambda p: al_equal(p, coord))(head(tail(__xar_m_2))))
                                                    else None
                                                )
                                        )(__xar_msg_2[1])
                                    )
                            )(recv_timeout(5000)), r)[-1])(__xar_m.tok, __xar_m.ok)
                            if (isinstance(__xar_m, AcrGrpcStream__GcBoolRes) and (lambda t0, r: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.ok))
                            else (
                                (lambda p: None)(head(tail(__xar_m)))
                                if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, coord))(head(tail(__xar_m))))
                                else None
                            )
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(5000))
    __xar_m = acr_grpc_stream__grpcstreamconn_transport(conn)
    if False:
        return ok
    elif False:
        __xar_msg = recv_timeout(5000)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m_2 = __xar_msg[1]
            match __xar_m_2:
                case [_xa_m0, p, reason] if (_xa_m0 == sym("down") and al_equal(p, writer)):
                    return ((al_eq(reason, sym("normal")) or al_eq(reason, sym("noproc"))) if al_truthy(ok) else None)
    else:
        return None

# Messages handled by the server manager actor that owns every live connection.
@dataclass(frozen=True)
class AcrGrpcStream__GsMgrAccept:
    tr: h2.H2transport
    peer_cert: str
    acceptor: Pid[AcrGrpcStream__GsAcceptAck]
    deadline: int

@dataclass(frozen=True)
class AcrGrpcStream__GsMgrAcceptorDone:
    pass

@dataclass(frozen=True)
class AcrGrpcStream__GsMgrStop:
    reply_to: Pid[AcrGrpcStream__GsMgrReply]

AcrGrpcStream__GsMgrMsg = AcrGrpcStream__GsMgrAccept | AcrGrpcStream__GsMgrAcceptorDone | AcrGrpcStream__GsMgrStop

# Report from a TLS handshake actor to its accept loop: its socket is no longer the loop's to close.
@dataclass(frozen=True)
class AcrGrpcStream__GsHsDone:
    acceptor: Pid[AcrGrpcStream__GsAcceptAck]

AcrGrpcStream__GsPoolMsg = AcrGrpcStream__GsHsDone

# Acknowledgement transfers transport ownership; the acceptor closes on refusal or timeout.
@dataclass(frozen=True)
class AcrGrpcStream__GsAcceptAcked:
    deadline: int
    owned: bool

AcrGrpcStream__GsAcceptAck = AcrGrpcStream__GsAcceptAcked

# Reply from the server manager once shutdown completed.
@dataclass(frozen=True)
class AcrGrpcStream__GsMgrStopped:
    ok: bool

AcrGrpcStream__GsMgrReply = AcrGrpcStream__GsMgrStopped

# In-flight TLS handshakes: handshake actor to the accepted socket the loop still owns.
type AcrGrpcStream__GsHs = dict[Pid[AcrGrpcStream__GsAcceptAck], int]

# Transfer a transport only after acknowledged admission; otherwise close it here.
# local
# !caps: (!io !actors !try)
def acr_grpc_stream__gs_handoff(mgr: Pid[AcrGrpcStream__GsMgrMsg], tr: h2.H2transport, pc: str) -> bool:
    deadline = al_wrap((net.acr_monotonic_ns() + 1000000000))
    if (al_truthy(gt.grpc_send(mgr, AcrGrpcStream__GsMgrAccept(tr, pc, self(), deadline))) and
        al_truthy((
            lambda __xar_m:
                (
                    (lambda d, owned: owned)(__xar_m.deadline, __xar_m.owned)
                    if (isinstance(__xar_m, AcrGrpcStream__GsAcceptAcked) and (lambda d, owned: al_num_eq(d, deadline))(__xar_m.deadline, __xar_m.owned))
                    else (
                        (lambda p: None)(head(tail(__xar_m)))
                        if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, mgr))(head(tail(__xar_m))))
                        else None
                    )
                )
        )(recv()))):
        return True
    else:
        gt.tr_close(tr)
        return None

# One TLS handshake actor: run the parsed server profile (ALPN h2 enforced) on one accepted socket.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_grpc_stream__gs_tls_hs_one(fd: int, cfg: tls.Tlsservercfg, tmo: int, mgr: Pid[AcrGrpcStream__GsMgrMsg], lp: Pid[AcrGrpcStream__GsPoolMsg]) -> str:
    link = acr_grpc_stream__grpc_tls_link(tls.acr_tls_accept_fd_opts(fd, cfg, tmo))
    me: Pid[AcrGrpcStream__GsAcceptAck] = self()
    gt.grpc_send(lp, AcrGrpcStream__GsHsDone(me))
    if (link is None):
        return sym("failed")
    else:
        acr_grpc_stream__gs_handoff(mgr, acr_grpc_stream__grpctlslink_transport(link), acr_grpc_stream__grpctlslink_peer_cert(link))
        return sym("accepted")

# Forget finished handshakes whose reports already arrived, closing sockets of crashed handshake actors.
# local
# !caps: (!io !actors)
def acr_grpc_stream__gs_hs_reap(hs: AcrGrpcStream__GsHs) -> AcrGrpcStream__GsHs:
    __xar_msg = recv_timeout(0)  # recv-match
    if __xar_msg is None:
        return hs
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrGrpcStream__GsHsDone(a):
                return acr_grpc_stream__gs_hs_reap(map_del(hs, a))
            case [_xa_m0, a, _] if _xa_m0 == sym("down"):
                if (a in hs):
                    net.acr_tcp_close(hs.get(a))
                return acr_grpc_stream__gs_hs_reap(map_del(hs, a))

# Close every in-flight handshake socket so a stopping server never waits for slow clients.
# local
# !caps: !io
def acr_grpc_stream__gs_hs_cancel(hs: AcrGrpcStream__GsHs, ks: list[Pid[AcrGrpcStream__GsAcceptAck]]) -> bool:
    if (ks is None):
        return True
    else:
        net.acr_tcp_close(hs.get(head(ks)))
        return acr_grpc_stream__gs_hs_cancel(hs, tail(ks))

# Wait (bounded by until) for cancelled handshake actors to report or exit.
# local
# !caps: (!io !actors)
def acr_grpc_stream__gs_hs_drain(hs: AcrGrpcStream__GsHs, until: int) -> bool:
    left = gc.ms_until(until, net.acr_monotonic_ns())
    if (al_num_eq(al_len(hs), 0) or al_num_eq(left, 0)):
        return al_bool(al_num_eq(al_len(hs), 0))
    else:
        __xar_msg = recv_timeout(left)  # recv-match
        if __xar_msg is None:
            return acr_grpc_stream__gs_hs_drain(hs, until)
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrGrpcStream__GsHsDone(a):
                    return acr_grpc_stream__gs_hs_drain(map_del(hs, a), until)
                case [_xa_m0, a, _] if _xa_m0 == sym("down"):
                    return acr_grpc_stream__gs_hs_drain(map_del(hs, a), until)

# TLS accept loop: accept TCP sockets and spawn one bounded handshake actor per socket (max 256).
# !caps: (!io !fs-ro !actors !try)
def acr_grpc_stream__gs_tls_accept_loop(lfd: int, cfg: tls.Tlsservercfg, tmo: int, mgr: Pid[AcrGrpcStream__GsMgrMsg], hs: AcrGrpcStream__GsHs) -> str:
    fd = net.acr_tcp_accept_opt(lfd, -1)
    hs1 = acr_grpc_stream__gs_hs_reap(hs)
    if (not (fd is None)):
        if (al_len(hs1) >= 256):
            net.acr_tcp_close(fd)
            return acr_grpc_stream__gs_tls_accept_loop(lfd, cfg, tmo, mgr, hs1)
        else:
            lp: Pid[AcrGrpcStream__GsPoolMsg] = self()
            a: Pid[AcrGrpcStream__GsAcceptAck] = spawn((lambda : (monitor(mgr), acr_grpc_stream__gs_tls_hs_one(fd, cfg, tmo, mgr, lp))[-1]), None)
            monitor(a)
            return acr_grpc_stream__gs_tls_accept_loop(lfd, cfg, tmo, mgr, map_put(hs1, a, fd))
    elif (net.acr_tcp_read_opt(lfd, 0, 0) is None):
        acr_grpc_stream__gs_hs_cancel(hs1, map_keys(hs1))
        acr_grpc_stream__gs_hs_drain(hs1, al_wrap((net.acr_monotonic_ns() + 2000000000)))
        gt.grpc_send(mgr, AcrGrpcStream__GsMgrAcceptorDone())
        return sym("stopped")
    else:
        __xar_msg = recv_timeout(20)  # recv-match
        if __xar_msg is None:
            None
        else:
            pass
        return acr_grpc_stream__gs_tls_accept_loop(lfd, cfg, tmo, mgr, hs1)

# Cleartext h2c accept loop: hand each accepted socket to the manager until the listener closes.
# !caps: (!io !actors !try)
def acr_grpc_stream__gs_tcp_accept_loop(lfd: int, mgr: Pid[AcrGrpcStream__GsMgrMsg]) -> str:
    fd = net.acr_tcp_accept_opt(lfd, -1)
    if (not (fd is None)):
        acr_grpc_stream__gs_handoff(mgr, h2.h2tcptransport(fd), "")
        return acr_grpc_stream__gs_tcp_accept_loop(lfd, mgr)
    elif (net.acr_tcp_read_opt(lfd, 0, 0) is None):
        gt.grpc_send(mgr, AcrGrpcStream__GsMgrAcceptorDone())
        return sym("stopped")
    else:
        __xar_msg = recv_timeout(20)  # recv-match
        if __xar_msg is None:
            None
        else:
            pass
        return acr_grpc_stream__gs_tcp_accept_loop(lfd, mgr)

