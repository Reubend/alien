# [Alien pure view (python) | 151 fns, 18 structs | 91 effectful]
# effects: spawn=11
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_h2

# export: h2transport, h2tcptransport, h2actortransport, h2transportcmd, h2trread, h2trwrite, h2trclose, h2transportreply, h2trreadres, h2trwriteres, h2trcloseres, h2frame, h2framedecoderes, h2frameok, h2frameneedmore, h2frameerr, hpackintres, hpackintok, hpackinterr, hpackctx, hpackdecoderes, hpackok, hpackerr, h2reqmap, h2respmap, h2result, h2ok, h2streamreset, h2goawayerr, h2err, h2client, h2streamhandle, h2server, make-h2frame, h2frame-ftype, h2frame-flags, h2frame-stream-id, h2frame-payload, h2streamhandle-stream-id, hpackctx-entries, hpackctx-size, hpackctx-max-size, acr-h2-preface, acr-h2-encode-frame, acr-h2-decode-frame, acr-h2-frame-settings, acr-h2-frame-settings-ack, acr-h2-frame-ping, acr-h2-frame-goaway, acr-h2-frame-rst-stream, acr-h2-frame-window-update, acr-h2-hpack-int-encode, acr-h2-hpack-int-decode, acr-h2-huffman-encode, acr-h2-huffman-decode, acr-h2-hpack-new, acr-h2-hpack-set-max-size, acr-h2-hpack-set-proto-max, acr-h2-hpack-encode, acr-h2-hpack-decode, acr-h2-tcp-transport, acr-h2-make-transport, acr-h2-response, acr-h2-req-method, acr-h2-req-path, acr-h2-req-scheme, acr-h2-req-authority, acr-h2-req-headers, acr-h2-req-body, acr-h2-req-trailers, acr-h2-default-max-body, acr-h2-max-header-list, acr-h2-max-conn-buffer, acr-h2-max-pending-ctl, acr-h2-max-ctl-frames, acr-h2-reader-window, acr-h2-resp-status, acr-h2-resp-headers, acr-h2-resp-body, acr-h2-serve-transport, acr-h2-serve-transport-opts, acr-h2-start, acr-h2-start-opts, acr-h2-serve, acr-h2-port, acr-h2-stop, acr-h2-connect-transport, acr-h2-connect-transport-opts, acr-h2-connect, acr-h2-connect-opts, acr-h2-request, acr-h2-request-timeout, acr-h2-request-async, acr-h2-request-async-within, acr-h2-await, acr-h2-reset-stream, acr-h2-cancel-stream, acr-h2-ping, acr-h2-close

import acr_net as net

import acr_supervisor as sup

import acr_h2_hpack as hp

import acr_h2_conn

# Commands accepted by a pluggable custom transport actor (e.g. TLS 1.3 ALPN h2).
@dataclass(frozen=True)
class AcrH2__H2TrRead:
    reply_to: Pid[AcrH2__H2TransportReply]
    max_bytes: int
    timeout_ms: int

@dataclass(frozen=True)
class AcrH2__H2TrWrite:
    reply_to: Pid[AcrH2__H2TransportReply]
    data: str
    timeout_ms: int

@dataclass(frozen=True)
class AcrH2__H2TrClose:
    reply_to: Pid[AcrH2__H2TransportReply]

AcrH2__H2TransportCmd = AcrH2__H2TrRead | AcrH2__H2TrWrite | AcrH2__H2TrClose

# Replies from a pluggable custom transport actor.
@dataclass(frozen=True)
class AcrH2__H2TrReadRes:
    from_: Pid[AcrH2__H2TransportCmd]
    data: str | None

@dataclass(frozen=True)
class AcrH2__H2TrWriteRes:
    from_: Pid[AcrH2__H2TransportCmd]
    wrote: int | None

@dataclass(frozen=True)
class AcrH2__H2TrCloseRes:
    from_: Pid[AcrH2__H2TransportCmd]
    ok: bool

AcrH2__H2TransportReply = AcrH2__H2TrReadRes | AcrH2__H2TrWriteRes | AcrH2__H2TrCloseRes

# Pluggable byte-stream transport (cleartext TCP h2c or full-duplex actor-backed TLS 1.3 ALPN h2).
@dataclass(frozen=True)
class AcrH2__H2TcpTransport:
    fd: int

@dataclass(frozen=True)
class AcrH2__H2ActorTransport:
    reader: Pid[AcrH2__H2TransportCmd]
    writer: Pid[AcrH2__H2TransportCmd]

AcrH2__H2Transport = AcrH2__H2TcpTransport | AcrH2__H2ActorTransport

# Decoded RFC 9113 HTTP/2 frame header and payload bytes (the record lives in lib/acr_h2_hpack.aln).
type AcrH2__H2Frame = hp.H2frame

# Build a decoded frame record from its type, flags, stream ID and payload.
def acr_h2__make_h2frame(ftype: int, flags: int, stream_id: int, payload: str) -> AcrH2__H2Frame:
    return hp.make_h2frame(ftype, flags, stream_id, payload)

# Frame type byte of a decoded frame.
def acr_h2__h2frame_ftype(f: AcrH2__H2Frame) -> int:
    return hp.h2frame_ftype(f)

# Flags byte of a decoded frame.
def acr_h2__h2frame_flags(f: AcrH2__H2Frame) -> int:
    return hp.h2frame_flags(f)

# 31-bit stream identifier of a decoded frame.
def acr_h2__h2frame_stream_id(f: AcrH2__H2Frame) -> int:
    return hp.h2frame_stream_id(f)

# Payload bytes of a decoded frame.
def acr_h2__h2frame_payload(f: AcrH2__H2Frame) -> str:
    return hp.h2frame_payload(f)

# RFC 7541 HPACK dynamic table state with cached Huffman tables (the record lives in lib/acr_h2_hpack.aln).
type AcrH2__HpackCtx = hp.Hpackctx

# Dynamic table entries of an HPACK context, newest first.
def acr_h2__hpackctx_entries(c: AcrH2__HpackCtx) -> list[tuple[str, str]]:
    return hp.hpackctx_entries(c)

# Current RFC 7541 size of the dynamic table in bytes.
def acr_h2__hpackctx_size(c: AcrH2__HpackCtx) -> int:
    return hp.hpackctx_size(c)

# Active maximum dynamic table size in bytes.
def acr_h2__hpackctx_max_size(c: AcrH2__HpackCtx) -> int:
    return hp.hpackctx_max_size(c)

# Result of decoding and validating one RFC 9113 frame from a byte buffer.
@dataclass(frozen=True)
class AcrH2__H2FrameOk:
    frame: AcrH2__H2Frame
    rest: str

@dataclass(frozen=True)
class AcrH2__H2FrameNeedMore:
    pass

@dataclass(frozen=True)
class AcrH2__H2FrameErr:
    code: int
    detail: str

AcrH2__H2FrameDecodeRes = AcrH2__H2FrameOk | AcrH2__H2FrameNeedMore | AcrH2__H2FrameErr

# Result of decoding an HPACK prefix-coded integer (value and next byte offset).
@dataclass(frozen=True)
class AcrH2__HpackIntOk:
    val: int
    next_pos: int

@dataclass(frozen=True)
class AcrH2__HpackIntErr:
    detail: str

AcrH2__HpackIntRes = AcrH2__HpackIntOk | AcrH2__HpackIntErr

# Result of decoding an HPACK header block.
@dataclass(frozen=True)
class AcrH2__HpackOk:
    headers: list[tuple[str, str]]
    ctx: AcrH2__HpackCtx

@dataclass(frozen=True)
class AcrH2__HpackErr:
    detail: str

AcrH2__HpackDecodeRes = AcrH2__HpackOk | AcrH2__HpackErr

# HTTP/2 request record containing :method, :path, :scheme, :authority, :headers, :trailers, :body.
type AcrH2__H2ReqMap = Annotated[dict[_AlSym, Any], "record :authority str, :body str, :headers (map str str), :method str, :path str, :scheme str, :trailers (map str str)"]

# HTTP/2 response record containing :status, :headers, :body.
type AcrH2__H2RespMap = Annotated[dict[_AlSym, Any], "record :body str, :headers (map str str), :status i64"]

# Outcome of an HTTP/2 client request; trailers are kept apart from the initial response headers.
@dataclass(frozen=True)
class AcrH2__H2Ok:
    status: int
    headers: dict[str, str]
    body: str
    stream_id: int
    trailers: dict[str, str]

@dataclass(frozen=True)
class AcrH2__H2StreamReset:
    stream_id: int
    err_code: int

@dataclass(frozen=True)
class AcrH2__H2GoAwayErr:
    last_stream_id: int
    err_code: int
    debug: str

@dataclass(frozen=True)
class AcrH2__H2Err:
    detail: str

AcrH2__H2Result = AcrH2__H2Ok | AcrH2__H2StreamReset | AcrH2__H2GoAwayErr | AcrH2__H2Err

# Replies sent from the client coordinator actor to callers.
@dataclass(frozen=True)
class AcrH2__H2StreamStarted:
    from_: Pid[AcrH2__H2ClientCmd]
    sid: int

@dataclass(frozen=True)
class AcrH2__H2StreamDone:
    from_: Pid[AcrH2__H2ClientCmd]
    sid: int
    res: AcrH2__H2Result

@dataclass(frozen=True)
class AcrH2__H2PingStarted:
    from_: Pid[AcrH2__H2ClientCmd]
    token: int

@dataclass(frozen=True)
class AcrH2__H2PingAns:
    from_: Pid[AcrH2__H2ClientCmd]
    token: int
    opaque: str | None

@dataclass(frozen=True)
class AcrH2__H2ResetAns:
    from_: Pid[AcrH2__H2ClientCmd]
    ok: bool

@dataclass(frozen=True)
class AcrH2__H2CloseAns:
    from_: Pid[AcrH2__H2ClientCmd]
    ok: bool

AcrH2__H2ClientReply = AcrH2__H2StreamStarted | AcrH2__H2StreamDone | AcrH2__H2PingStarted | AcrH2__H2PingAns | AcrH2__H2ResetAns | AcrH2__H2CloseAns

# Commands, writer events, and incoming frame events handled by the client coordinator actor.
@dataclass(frozen=True)
class AcrH2__H2CliReq:
    reply_to: Pid[AcrH2__H2ClientReply]
    method: str
    path: str
    headers: dict[str, str]
    body: str

@dataclass(frozen=True)
class AcrH2__H2CliPing:
    reply_to: Pid[AcrH2__H2ClientReply]
    opaque8: str

@dataclass(frozen=True)
class AcrH2__H2CliPingCancel:
    token: int

@dataclass(frozen=True)
class AcrH2__H2CliReset:
    reply_to: Pid[AcrH2__H2ClientReply]
    sid: int
    err_code: int

@dataclass(frozen=True)
class AcrH2__H2CliCancel:
    sid: int

@dataclass(frozen=True)
class AcrH2__H2CliClose:
    reply_to: Pid[AcrH2__H2ClientReply]

@dataclass(frozen=True)
class AcrH2__H2CliWriterEv:
    sid: int
    kind: int

@dataclass(frozen=True)
class AcrH2__H2CliCtlAck:
    pass

@dataclass(frozen=True)
class AcrH2__H2CliInFrame:
    frame: AcrH2__H2Frame

@dataclass(frozen=True)
class AcrH2__H2CliInErr:
    code: int
    detail: str

@dataclass(frozen=True)
class AcrH2__H2CliInEof:
    pass

AcrH2__H2ClientCmd = AcrH2__H2CliReq | AcrH2__H2CliPing | AcrH2__H2CliPingCancel | AcrH2__H2CliReset | AcrH2__H2CliCancel | AcrH2__H2CliClose | AcrH2__H2CliWriterEv | AcrH2__H2CliCtlAck | AcrH2__H2CliInFrame | AcrH2__H2CliInErr | AcrH2__H2CliInEof

# Per-stream client receive assembly state (clen is -1 when no content-length was received).
@dataclass(frozen=True)
class AcrH2__H2CliStream:
    reply_to: Pid[AcrH2__H2ClientReply]
    method: str
    status: int
    headers: dict[str, str]
    body_chunks: list[str]
    recv_bytes: int
    clen: int
    recv_win: int
    recv_consumed: int
    headers_done: bool
    interim: int

# A client request with an assigned stream ID waiting for a peer MAX_CONCURRENT_STREAMS slot.
@dataclass(frozen=True)
class AcrH2__H2CliQueued:
    sid: int
    reply_to: Pid[AcrH2__H2ClientReply]
    method: str
    path: str
    headers: dict[str, str]
    body: str

# Outstanding client PING keyed by opaque payload; a nil reply-to marks a timed-out (stale) waiter.
@dataclass(frozen=True)
class AcrH2__H2PingWait:
    token: int
    reply_to: Pid[AcrH2__H2ClientReply] | None

# Complete client coordinator state threaded through its actor loop; ctl-pending counts control
# replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames received,
# and rd-consumed counts frames awaiting a reader credit refill.
@dataclass(frozen=True)
class AcrH2__H2CliState:
    writer: Pid[H2writercmd]
    reader: Pid[H2readermsg]
    authority: str
    scheme: str
    next_sid: int
    last_sent: int
    hpack: AcrH2__HpackCtx
    streams: dict[int, AcrH2__H2CliStream]
    queue: list[AcrH2__H2CliQueued]
    pings: dict[str, AcrH2__H2PingWait]
    ping_seq: int
    cont_sid: int
    cont_chunks: list[str]
    cont_es: bool
    conn_win: int
    conn_consumed: int
    peer_init_win: int
    peer_max_frame: int
    peer_hdr_tbl: int
    peer_max_streams: int
    got_settings: bool
    goaway_recvd: bool
    max_body: int
    ctl_pending: int
    ctl_recv: int
    rd_consumed: int

# Handle to a multiplexed HTTP/2 client connection.
@dataclass(frozen=True)
class AcrH2__H2Client:
    coord: Pid[AcrH2__H2ClientCmd]
    authority: str
    scheme: str

# Handle to an in-flight asynchronous HTTP/2 client stream.
@dataclass(frozen=True)
class AcrH2__H2StreamHandle:
    stream_id: int
    coord: Pid[AcrH2__H2ClientCmd]

# Running multiplexed HTTP/2 server handle.
@dataclass(frozen=True)
class AcrH2__H2Server:
    lfd: int
    port: int
    mgr: Pid[H2srvmgrmsg]

# Writer actor state: open-stream send windows (swins doubles as the set of streams the writer
# may still send on), pending DATA, and the coordinator to notify when a stream ends or resets.
@dataclass(frozen=True)
class AcrH2__H2WState:
    tr: AcrH2__H2Transport
    hpack: AcrH2__HpackCtx
    conn_win: int
    peer_init_win: int
    max_frame: int
    swins: dict[int, int]
    pending: list[H2pendingdata]
    closed: bool
    srv_owner: Pid[H2srvcoordmsg] | None
    cli_owner: Pid[AcrH2__H2ClientCmd] | None
    out: H2outbuf
    rcache: H2resphpcache | None

# Result of one round-robin pass draining pending outbound DATA frames.
@dataclass(frozen=True)
class AcrH2__DrainPassRes:
    ws: AcrH2__H2WState
    progressed: bool

# Return the 24-byte RFC 9113 client connection preface.
def acr_h2__acr_h2_preface() -> str:
    return hp.acr_h2_preface()

# Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID).
def acr_h2__acr_h2_encode_frame(ftype: int, flags: int, stream_id: int, payload: str) -> str:
    return hp.acr_h2_encode_frame(ftype, flags, stream_id, payload)

# Decode and validate one RFC 9113 frame from buf, enforcing max-frame-size.
def acr_h2__acr_h2_decode_frame(buf: str, max_frame_size: int) -> AcrH2__H2FrameDecodeRes:
    blen = al_len(buf)
    if (blen < 9):
        return AcrH2__H2FrameNeedMore()
    else:
        plen = hp.read_u24_be(buf, 0)
        ftype = al_at(buf, 3)
        flags = al_at(buf, 4)
        sid = hp.read_u31_be(buf, 5)
        if (plen > max_frame_size):
            return AcrH2__H2FrameErr(6, "frame length exceeds SETTINGS_MAX_FRAME_SIZE")
        elif (blen < al_wrap((9 + plen))):
            return AcrH2__H2FrameNeedMore()
        else:
            payload = al_sub(buf, 9, al_wrap((9 + plen)))
            rest = ("" if al_num_eq(blen, al_wrap((9 + plen))) else al_sub(buf, al_wrap((9 + plen)), blen))
            frame = acr_h2__make_h2frame(ftype, flags, sid, payload)
            __xar_t18_tmp933 = hp.validate_h2_frame(frame)
            if (__xar_t18_tmp933 is None):
                return AcrH2__H2FrameOk(frame, rest)
            else:
                verr = __xar_t18_tmp933
                return AcrH2__H2FrameErr(head(verr), tail(verr))

# Build a SETTINGS frame from a list of (setting-id . value) pairs.
def acr_h2__acr_h2_frame_settings(pairs: list[tuple[int, int]]) -> str:
    return hp.acr_h2_frame_settings(pairs)

# Build an empty SETTINGS ACK frame.
def acr_h2__acr_h2_frame_settings_ack() -> str:
    return hp.acr_h2_frame_settings_ack()

# Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload.
def acr_h2__acr_h2_frame_ping(opaque8: str, ack: bool) -> str:
    return hp.acr_h2_frame_ping(opaque8, ack)

# Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes.
def acr_h2__acr_h2_frame_goaway(last_sid: int, err_code: int, debug: str) -> str:
    return hp.acr_h2_frame_goaway(last_sid, err_code, debug)

# Build a RST_STREAM frame for stream-id with a 32-bit error code.
def acr_h2__acr_h2_frame_rst_stream(sid: int, err_code: int) -> str:
    return hp.acr_h2_frame_rst_stream(sid, err_code)

# Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment.
def acr_h2__acr_h2_frame_window_update(sid: int, inc: int) -> str:
    return hp.acr_h2_frame_window_update(sid, inc)

# Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits.
def acr_h2__acr_h2_hpack_int_encode(val: int, prefix_bits: int, n: int) -> str:
    return hp.acr_h2_hpack_int_encode(val, prefix_bits, n)

# Encode s using RFC 7541 Appendix B Huffman coding.
def acr_h2__acr_h2_huffman_encode(s: str) -> str:
    return hp.acr_h2_huffman_encode(s)

# Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding.
def acr_h2__acr_h2_huffman_decode(s: str) -> str | None:
    return hp.acr_h2_huffman_decode(s)

# Construct a fresh HPACK context with the given initial and protocol max dynamic table size.
def acr_h2__acr_h2_hpack_new(max_table_size: int) -> AcrH2__HpackCtx:
    return hp.acr_h2_hpack_new(max_table_size)

# Update the HPACK context's active max dynamic table size, evicting entries as needed.
def acr_h2__acr_h2_hpack_set_max_size(ctx: AcrH2__HpackCtx, new_max: int) -> AcrH2__HpackCtx:
    return hp.acr_h2_hpack_set_max_size(ctx, new_max)

# Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context; a shrink evicts entries and
# queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
def acr_h2__acr_h2_hpack_set_proto_max(ctx: AcrH2__HpackCtx, proto_max: int) -> AcrH2__HpackCtx:
    return hp.acr_h2_hpack_set_proto_max(ctx, proto_max)

# Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx).
def acr_h2__acr_h2_hpack_encode(ctx: AcrH2__HpackCtx, headers: list[tuple[str, str]], use_huffman: bool) -> tuple[str, AcrH2__HpackCtx]:
    return hp.acr_h2_hpack_encode(ctx, headers, use_huffman)

# Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
# references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
# repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
def acr_h2__acr_h2_max_header_list() -> int:
    return hp.acr_h2_max_header_list()

# Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos.
def acr_h2__acr_h2_hpack_int_decode(s: str, pos: int, n: int) -> AcrH2__HpackIntRes:
    __xar_m = hp.hpack_int_decode(s, pos, n)
    if False:
        return AcrH2__HpackIntOk(v, p)
    elif False:
        return AcrH2__HpackIntErr(d)
    else:
        return None

# Decode an RFC 7541 HPACK header block, returning HpackOk(headers, updated-ctx) or HpackErr.
def acr_h2__acr_h2_hpack_decode(ctx: AcrH2__HpackCtx, block: str) -> AcrH2__HpackDecodeRes:
    __xar_m = hp.hpack_decode_block(ctx, block)
    if False:
        return AcrH2__HpackOk(hs, c)
    elif False:
        return AcrH2__HpackErr(d)
    else:
        return None

# Wrap a lib/acr_net.aln TCP socket descriptor in a pluggable H2Transport.
def acr_h2__acr_h2_tcp_transport(fd: int) -> AcrH2__H2Transport:
    return AcrH2__H2TcpTransport(fd)

# Actor loop backing a closure-based pluggable H2Transport; only the owns-close actor invokes cfn
# so the underlying descriptor is closed exactly once.
# The !e parameter publishes the closures' capabilities, so each call is statically effect-checked.
# local
# !caps: (!io !actors !e)
def acr_h2__h2_closure_tr_loop(rfn: Callable[[int, int], str | None], wfn: Callable[[str, int], int | None], cfn: Callable[[], bool], owns_close: bool) -> str:
    tself = self()
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrH2__H2TrRead(reply_to, max_bytes, timeout_ms):
            send(reply_to, AcrH2__H2TrReadRes(tself, rfn(max_bytes, timeout_ms)))
            return acr_h2__h2_closure_tr_loop(rfn, wfn, cfn, owns_close)
        case AcrH2__H2TrWrite(reply_to, data, timeout_ms):
            send(reply_to, AcrH2__H2TrWriteRes(tself, wfn(data, timeout_ms)))
            return acr_h2__h2_closure_tr_loop(rfn, wfn, cfn, owns_close)
        case AcrH2__H2TrClose(reply_to):
            send(reply_to, AcrH2__H2TrCloseRes(tself, (cfn() if al_truthy(owns_close) else True)))
            return sym("closed")

# Construct a full-duplex pluggable H2Transport from read, write, and close closures (e.g. TLS 1.3 ALPN h2).
# !caps: (!io !actors !e)
def acr_h2__acr_h2_make_transport(rfn: Callable[[int, int], str | None], wfn: Callable[[str, int], int | None], cfn: Callable[[], bool]) -> AcrH2__H2Transport:
    r_actor = spawn((lambda : acr_h2__h2_closure_tr_loop(rfn, wfn, cfn, None)), None)
    w_actor = spawn((lambda : acr_h2__h2_closure_tr_loop(rfn, wfn, cfn, True)), None)
    return AcrH2__H2ActorTransport(r_actor, w_actor)

# Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
# local
# !caps: !actors
def acr_h2____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Clamp a millisecond timeout to [0, 86400000] so adding 5000 ms never overflows 61-bit fixnums.
# local
def acr_h2__h2_clamp_tmo(ms: int) -> int:
    if (ms <= 0):
        return 0
    elif (ms > 86400000):
        return 86400000
    else:
        return ms

# Wait up to rem-ms for H2TrWriteRes from writer, fast-failing if writer exits (zero leaked monitors).
# local
# !caps: !actors
def acr_h2__tr_await_write(writer: Pid[AcrH2__H2TransportCmd], slice: int, rem: int) -> int | None:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = (
        lambda __xar_msg:
            (
                cons(None, None)
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda from_, wrote: cons(True, wrote))(__xar_m.from_, __xar_m.wrote)
                            if (isinstance(__xar_m, AcrH2__H2TrWriteRes) and (lambda from_, wrote: al_equal(from_, writer))(__xar_m.from_, __xar_m.wrote))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if al_truthy(head(got)):
        return tail(got)
    elif (al_wrap((rem - w)) <= 0):
        return None
    elif al_truthy(acr_h2____acr_rt_pid_alive(writer)):
        return acr_h2__tr_await_write(writer, (al_wrap((slice * 2)) if (slice < 250) else 500), al_wrap((rem - w)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH2__H2TrWriteRes(from_, wrote) if al_equal(from_, writer):
                    return wrote

# Perform one read on H2Transport tr; a negative timeout-ms waits indefinitely (idle connections).
# local
# !caps: (!io !actors)
def acr_h2__transport_read(tr: AcrH2__H2Transport, max_bytes: int, timeout_ms: int) -> str | None:
    match tr:
        case AcrH2__H2TcpTransport(fd):
            return net.acr_tcp_read_opt(fd, max_bytes, timeout_ms)
        case AcrH2__H2ActorTransport(reader, _writer):
            if (not al_truthy(acr_h2____acr_rt_pid_alive(reader))):
                return None
            else:
                send(reader, AcrH2__H2TrRead(self(), max_bytes, timeout_ms))
                if (timeout_ms < 0):
                    __xar_msg = recv()  # recv-match
                    match __xar_msg:
                        case AcrH2__H2TrReadRes(from_, data) if al_equal(from_, reader):
                            return data
                        case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, reader)):
                            return None
                else:
                    __xar_msg = recv_timeout(al_wrap((acr_h2__h2_clamp_tmo(timeout_ms) + 5000)))  # recv-match
                    if __xar_msg is None:
                        return None
                    else:
                        __xar_m = __xar_msg[1]
                        match __xar_m:
                            case AcrH2__H2TrReadRes(from_, data) if al_equal(from_, reader):
                                return data
                            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, reader)):
                                return None

# Monitor an actor-backed transport's read actor so close wakes an indefinitely blocked frame reader.
# local
# !caps: !actors
def acr_h2__transport_watch(tr: AcrH2__H2Transport) -> bool:
    match tr:
        case AcrH2__H2ActorTransport(reader, _writer):
            monitor(reader)
            return True
        case _:
            return None

# Perform one write on H2Transport tr, fast-failing if an actor-backed writer already exited.
# local
# !caps: (!io !actors)
def acr_h2__transport_write(tr: AcrH2__H2Transport, data: str, timeout_ms: int) -> int | None:
    match tr:
        case AcrH2__H2TcpTransport(fd):
            return net.acr_tcp_write_opt(fd, data, timeout_ms)
        case AcrH2__H2ActorTransport(_reader, writer):
            if (not al_truthy(acr_h2____acr_rt_pid_alive(writer))):
                return None
            else:
                send(writer, AcrH2__H2TrWrite(self(), data, timeout_ms))
                return acr_h2__tr_await_write(writer, 25, al_wrap((acr_h2__h2_clamp_tmo(timeout_ms) + 5000)))

# Close H2Transport tr within tmo-ms, monitoring actor writer so an already-exited writer never stalls.
# local
# !caps: (!io !actors)
def acr_h2__transport_close(tr: AcrH2__H2Transport, tmo_ms: int) -> bool:
    match tr:
        case AcrH2__H2TcpTransport(fd):
            return net.acr_tcp_close(fd)
        case AcrH2__H2ActorTransport(reader, writer):
            me = self()
            wait = (tmo_ms if (tmo_ms > 0) else 0)
            monitor(writer)
            send(writer, AcrH2__H2TrClose(me))
            ok = (
                lambda __xar_msg:
                    (
                        None
                        if (__xar_msg is None)
                        else (
                            lambda __xar_m:
                                (
                                    (lambda from_, res: res)(__xar_m.from_, __xar_m.ok)
                                    if (isinstance(__xar_m, AcrH2__H2TrCloseRes) and (lambda from_, res: al_equal(from_, writer))(__xar_m.from_, __xar_m.ok))
                                    else (
                                        (lambda p: None)(head(tail(__xar_m)))
                                        if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, writer))(head(tail(__xar_m))))
                                        else None
                                    )
                                )
                        )(__xar_msg[1])
                    )
            )(recv_timeout(wait))
            send(reader, AcrH2__H2TrClose(me))
            return ok

# Write all bytes of data to tr, returning t on full write or nil on error/EOF.
# local
# !caps: (!io !actors)
def acr_h2__transport_write_all(tr: AcrH2__H2Transport, data: str, timeout_ms: int) -> bool:
    n = al_len(data)
    if al_num_eq(n, 0):
        return True
    else:
        __xar_t18_tmp933 = acr_h2__transport_write(tr, data, timeout_ms)
        if (__xar_t18_tmp933 is None):
            return None
        else:
            wrote = __xar_t18_tmp933
            if (wrote <= 0):
                return None
            elif (wrote >= n):
                return True
            else:
                return acr_h2__transport_write_all(tr, al_sub(data, wrote, n), timeout_ms)

# Gather short transport reads without recopying the accumulated prefix or unread tail on every read.
# local
# !caps: (!io !actors)
def acr_h2__transport_read_more(tr: AcrH2__H2Transport, rem: int, timeout_ms: int, chunks: list[str]) -> H2exactres:
    __xar_t18_tmp933 = acr_h2__transport_read(tr, hp.fx_max(4096, rem), timeout_ms)
    if (__xar_t18_tmp933 is None):
        return h2exacteof()
    else:
        chunk = __xar_t18_tmp933
        n = al_len(chunk)
        if al_num_eq(n, 0):
            return h2exacteof()
        elif (n < rem):
            return acr_h2__transport_read_more(tr, al_wrap((rem - n)), timeout_ms, cons(chunk, chunks))
        else:
            last = (chunk if al_num_eq(n, rem) else al_sub(chunk, 0, rem))
            return h2exactok(
                (last if (chunks is None) else bytes_concat(reverse(cons(last, chunks)))),
                ("" if al_num_eq(n, rem) else chunk),
                (0 if al_num_eq(n, rem) else rem)
            )

# Read exactly need bytes from buf[off..) then tr, advancing off in place with zero O(N^2) tail copying.
# local
# !caps: (!io !actors)
def acr_h2__transport_read_exact(tr: AcrH2__H2Transport, buf: str, off: int, need: int, timeout_ms: int) -> H2exactres:
    blen = al_len(buf)
    avail = al_wrap((blen - off))
    if al_num_eq(need, 0):
        return h2exactok("", buf, off)
    elif al_num_eq(avail, need):
        return h2exactok((buf if al_num_eq(off, 0) else al_sub(buf, off, blen)), "", 0)
    elif (avail > need):
        return h2exactok(al_sub(buf, off, al_wrap((off + need))), buf, al_wrap((off + need)))
    else:
        return acr_h2__transport_read_more(tr, al_wrap((need - avail)), timeout_ms, (None if al_num_eq(avail, 0) else [(buf if al_num_eq(off, 0) else al_sub(buf, off, blen))]))

# Build a typed HTTP/2 response record with :status, :headers, and :body.
def acr_h2__acr_h2_response(status: int, headers: dict[str, str], body: str) -> AcrH2__H2RespMap:
    return {sym(":status"): status, sym(":headers"): headers, sym(":body"): body}

# Return the :method string from an HTTP/2 request record.
def acr_h2__acr_h2_req_method(req: AcrH2__H2ReqMap) -> str:
    __xar_t18_tmp933 = req
    __xar_t18_tmp934 = (isinstance(__xar_t18_tmp933, dict))
    __xar_t18_tmp935 = ((__xar_t18_tmp933).get(sym(":method")) if al_truthy(__xar_t18_tmp934) else None)
    __xar_t18_tmp936 = (
        ((sym(":method") in __xar_t18_tmp933) if (__xar_t18_tmp935 is None) else True)
        if al_truthy(__xar_t18_tmp934)
        else None
    )
    if (al_truthy(__xar_t18_tmp934) and al_truthy(__xar_t18_tmp936)):
        m = __xar_t18_tmp935
        return m
    else:
        return raise_err("Match failure")

# Return the :path string from an HTTP/2 request record.
def acr_h2__acr_h2_req_path(req: AcrH2__H2ReqMap) -> str:
    __xar_t18_tmp933 = req
    __xar_t18_tmp934 = (isinstance(__xar_t18_tmp933, dict))
    __xar_t18_tmp935 = ((__xar_t18_tmp933).get(sym(":path")) if al_truthy(__xar_t18_tmp934) else None)
    __xar_t18_tmp936 = (
        ((sym(":path") in __xar_t18_tmp933) if (__xar_t18_tmp935 is None) else True)
        if al_truthy(__xar_t18_tmp934)
        else None
    )
    if (al_truthy(__xar_t18_tmp934) and al_truthy(__xar_t18_tmp936)):
        p = __xar_t18_tmp935
        return p
    else:
        return raise_err("Match failure")

# Return the :scheme string from an HTTP/2 request record.
def acr_h2__acr_h2_req_scheme(req: AcrH2__H2ReqMap) -> str:
    __xar_t18_tmp933 = req
    __xar_t18_tmp934 = (isinstance(__xar_t18_tmp933, dict))
    __xar_t18_tmp935 = ((__xar_t18_tmp933).get(sym(":scheme")) if al_truthy(__xar_t18_tmp934) else None)
    __xar_t18_tmp936 = (
        ((sym(":scheme") in __xar_t18_tmp933) if (__xar_t18_tmp935 is None) else True)
        if al_truthy(__xar_t18_tmp934)
        else None
    )
    if (al_truthy(__xar_t18_tmp934) and al_truthy(__xar_t18_tmp936)):
        s = __xar_t18_tmp935
        return s
    else:
        return raise_err("Match failure")

# Return the :authority string from an HTTP/2 request record.
def acr_h2__acr_h2_req_authority(req: AcrH2__H2ReqMap) -> str:
    __xar_t18_tmp933 = req
    __xar_t18_tmp934 = (isinstance(__xar_t18_tmp933, dict))
    __xar_t18_tmp935 = ((__xar_t18_tmp933).get(sym(":authority")) if al_truthy(__xar_t18_tmp934) else None)
    __xar_t18_tmp936 = (
        ((sym(":authority") in __xar_t18_tmp933) if (__xar_t18_tmp935 is None) else True)
        if al_truthy(__xar_t18_tmp934)
        else None
    )
    if (al_truthy(__xar_t18_tmp934) and al_truthy(__xar_t18_tmp936)):
        a = __xar_t18_tmp935
        return a
    else:
        return raise_err("Match failure")

# Return the :headers map from an HTTP/2 request record.
def acr_h2__acr_h2_req_headers(req: AcrH2__H2ReqMap) -> dict[str, str]:
    __xar_t18_tmp933 = req
    __xar_t18_tmp934 = (isinstance(__xar_t18_tmp933, dict))
    __xar_t18_tmp935 = ((__xar_t18_tmp933).get(sym(":headers")) if al_truthy(__xar_t18_tmp934) else None)
    __xar_t18_tmp936 = (
        ((sym(":headers") in __xar_t18_tmp933) if (__xar_t18_tmp935 is None) else True)
        if al_truthy(__xar_t18_tmp934)
        else None
    )
    if (al_truthy(__xar_t18_tmp934) and al_truthy(__xar_t18_tmp936)):
        h = __xar_t18_tmp935
        return h
    else:
        return raise_err("Match failure")

# Return the :body string from an HTTP/2 request record.
def acr_h2__acr_h2_req_body(req: AcrH2__H2ReqMap) -> str:
    __xar_t18_tmp933 = req
    __xar_t18_tmp934 = (isinstance(__xar_t18_tmp933, dict))
    __xar_t18_tmp935 = ((__xar_t18_tmp933).get(sym(":body")) if al_truthy(__xar_t18_tmp934) else None)
    __xar_t18_tmp936 = (
        ((sym(":body") in __xar_t18_tmp933) if (__xar_t18_tmp935 is None) else True)
        if al_truthy(__xar_t18_tmp934)
        else None
    )
    if (al_truthy(__xar_t18_tmp934) and al_truthy(__xar_t18_tmp936)):
        b = __xar_t18_tmp935
        return b
    else:
        return raise_err("Match failure")

# Return the :status code from an HTTP/2 response record.
def acr_h2__acr_h2_resp_status(resp: AcrH2__H2RespMap) -> int:
    __xar_t18_tmp933 = resp
    __xar_t18_tmp934 = (isinstance(__xar_t18_tmp933, dict))
    __xar_t18_tmp935 = ((__xar_t18_tmp933).get(sym(":status")) if al_truthy(__xar_t18_tmp934) else None)
    __xar_t18_tmp936 = (
        ((sym(":status") in __xar_t18_tmp933) if (__xar_t18_tmp935 is None) else True)
        if al_truthy(__xar_t18_tmp934)
        else None
    )
    if (al_truthy(__xar_t18_tmp934) and al_truthy(__xar_t18_tmp936)):
        s = __xar_t18_tmp935
        return s
    else:
        return raise_err("Match failure")

# Return the :headers map from an HTTP/2 response record.
def acr_h2__acr_h2_resp_headers(resp: AcrH2__H2RespMap) -> dict[str, str]:
    __xar_t18_tmp933 = resp
    __xar_t18_tmp934 = (isinstance(__xar_t18_tmp933, dict))
    __xar_t18_tmp935 = ((__xar_t18_tmp933).get(sym(":headers")) if al_truthy(__xar_t18_tmp934) else None)
    __xar_t18_tmp936 = (
        ((sym(":headers") in __xar_t18_tmp933) if (__xar_t18_tmp935 is None) else True)
        if al_truthy(__xar_t18_tmp934)
        else None
    )
    if (al_truthy(__xar_t18_tmp934) and al_truthy(__xar_t18_tmp936)):
        h = __xar_t18_tmp935
        return h
    else:
        return raise_err("Match failure")

# Return the :body string from an HTTP/2 response record.
def acr_h2__acr_h2_resp_body(resp: AcrH2__H2RespMap) -> str:
    __xar_t18_tmp933 = resp
    __xar_t18_tmp934 = (isinstance(__xar_t18_tmp933, dict))
    __xar_t18_tmp935 = ((__xar_t18_tmp933).get(sym(":body")) if al_truthy(__xar_t18_tmp934) else None)
    __xar_t18_tmp936 = (
        ((sym(":body") in __xar_t18_tmp933) if (__xar_t18_tmp935 is None) else True)
        if al_truthy(__xar_t18_tmp934)
        else None
    )
    if (al_truthy(__xar_t18_tmp934) and al_truthy(__xar_t18_tmp936)):
        b = __xar_t18_tmp935
        return b
    else:
        return raise_err("Match failure")

# Return the request trailer fields (kept apart from :headers so trailers never override them).
def acr_h2__acr_h2_req_trailers(req: AcrH2__H2ReqMap) -> dict[str, str]:
    __xar_t18_tmp933 = req
    __xar_t18_tmp934 = (isinstance(__xar_t18_tmp933, dict))
    __xar_t18_tmp935 = ((__xar_t18_tmp933).get(sym(":trailers")) if al_truthy(__xar_t18_tmp934) else None)
    __xar_t18_tmp936 = (
        ((sym(":trailers") in __xar_t18_tmp933) if (__xar_t18_tmp935 is None) else True)
        if al_truthy(__xar_t18_tmp934)
        else None
    )
    if (al_truthy(__xar_t18_tmp934) and al_truthy(__xar_t18_tmp936)):
        tr = __xar_t18_tmp935
        return tr
    else:
        return raise_err("Match failure")

# Build an HTTP/2 request record from decoded pseudo-headers, regular headers, trailers, and body.
# local
def acr_h2__make_req_map(method: str, path: str, scheme: str, authority: str, headers: dict[str, str], trailers: dict[str, str], body: str) -> AcrH2__H2ReqMap:
    return {
        sym(":method"): method,
        sym(":path"): path,
        sym(":scheme"): scheme,
        sym(":authority"): authority,
        sym(":headers"): headers,
        sym(":trailers"): trailers,
        sym(":body"): body
    }

# Return the default receive body bound (16 MiB) applied by servers and clients.
def acr_h2__acr_h2_default_max_body() -> int:
    return hp.acr_h2_default_max_body()

# Aggregate request-body bytes one connection may buffer across all of its streams before the server
# withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
def acr_h2__acr_h2_max_conn_buffer() -> int:
    return hp.acr_h2_max_conn_buffer()

# Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
# has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
# ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
def acr_h2__acr_h2_max_pending_ctl() -> int:
    return hp.acr_h2_max_pending_ctl()

# PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
# flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
def acr_h2__acr_h2_max_ctl_frames() -> int:
    return hp.acr_h2_max_ctl_frames()

# Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
# coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
def acr_h2__acr_h2_reader_window() -> int:
    return hp.acr_h2_reader_window()

# Emit an HPACK header block split across contiguous HEADERS and CONTINUATION frames per peer-max-frame.
# local
# !caps: (!io !actors)
def acr_h2__write_header_block(ws: AcrH2__H2WState, sid: int, hblock: str, off: int, end_stream: bool, first: bool) -> AcrH2__H2WState:
    hlen = al_len(hblock)
    take = hp.fx_min(al_wrap((hlen - off)), acr_h2__h2wstate_max_frame(ws))
    is_last = al_bool((al_wrap((off + take)) >= hlen))
    f_es = (1 if (al_truthy(first) and al_truthy(end_stream)) else 0)
    f_eh = (4 if al_truthy(is_last) else 0)
    seg = (
        hblock
        if (al_num_eq(off, 0) and al_truthy(is_last))
        else al_sub(hblock, off, al_wrap((off + take)))
    )
    ws1 = acr_h2__writer_write(ws, acr_h2__acr_h2_encode_frame((1 if al_truthy(first) else 9), (f_es | f_eh), sid, seg))
    if (al_truthy(is_last) or al_truthy(acr_h2__h2wstate_closed(ws1))):
        return ws1
    else:
        return acr_h2__write_header_block(ws1, sid, hblock, al_wrap((off + take)), end_stream, None)

# Queue a coordinator event behind the frames already batched, so it is only reported once they
# have actually reached the transport.
# local
def acr_h2__writer_defer(ws: AcrH2__H2WState, ev: int) -> AcrH2__H2WState:
    return acr_h2__h2wstate_with_out(ws, outbuf_defer(acr_h2__h2wstate_out(ws), ev))

# Report to the owning coordinator that the writer finished sending (kind 0) or reset (kind 1) sid.
# local
def acr_h2__writer_notify(ws: AcrH2__H2WState, sid: int, kind: int) -> AcrH2__H2WState:
    return acr_h2__writer_defer(ws, al_wrap((al_wrap((sid * 2)) + kind)))

# Report that one control reply left the writer, returning its credit to the coordinator.
# local
def acr_h2__writer_ctl_ack(ws: AcrH2__H2WState) -> AcrH2__H2WState:
    return acr_h2__writer_defer(ws, -1)

# Deliver deferred coordinator events in the order they were queued.
# local
# !caps: !actors
def acr_h2__writer_emit_evs(ws: AcrH2__H2WState, evs: list[int]) -> bool:
    if (evs is None):
        return True
    else:
        so = acr_h2__h2wstate_srv_owner(ws)
        co = acr_h2__h2wstate_cli_owner(ws)
        ev = head(evs)
        if (ev < 0):
            __xar_t18_tmp933 = so
            if (__xar_t18_tmp933 is None):
                None
            else:
                s = __xar_t18_tmp933
                send(s, h2srvctlack())
            __xar_t18_tmp933 = co
            if (__xar_t18_tmp933 is None):
                None
            else:
                c = __xar_t18_tmp933
                send(c, AcrH2__H2CliCtlAck())
        else:
            __xar_t18_tmp933 = so
            if (__xar_t18_tmp933 is None):
                None
            else:
                s = __xar_t18_tmp933
                send(s, h2srvwriterev(al_wrap((ev // 2)), (ev & 1)))
            __xar_t18_tmp933 = co
            if (__xar_t18_tmp933 is None):
                None
            else:
                c = __xar_t18_tmp933
                send(c, AcrH2__H2CliWriterEv(al_wrap((ev // 2)), (ev & 1)))
        return acr_h2__writer_emit_evs(ws, tail(evs))

# Close the transport exactly once (waking the reader) and drop all send state and unsent bytes;
# deferred events stay queued so every coordinator waiter is still answered.
# local
# !caps: (!io !actors)
def acr_h2__writer_fail(ws: AcrH2__H2WState) -> AcrH2__H2WState:
    if al_truthy(acr_h2__h2wstate_closed(ws)):
        return ws
    else:
        acr_h2__transport_close(acr_h2__h2wstate_tr(ws), 5000)
        return acr_h2__h2wstate_with_out(
            acr_h2__h2wstate_with_closed(
                acr_h2__h2wstate_with_pending(acr_h2__h2wstate_with_swins(ws, {}), None),
                True
            ),
            outbuf_drop_bytes(acr_h2__h2wstate_out(ws))
        )

# Hand the whole batch to ONE transport write (a single TLS record / sendto when it fits), then
# release its deferred events; server events batch into one H2SrvWriterEvs message to cut lock contention.
# local
# !caps: (!io !actors)
def acr_h2__writer_flush(ws: AcrH2__H2WState, tmo: int) -> AcrH2__H2WState:
    ob = acr_h2__h2wstate_out(ws)
    ok = al_or(
        acr_h2__h2wstate_closed(ws),
        lambda: (
            True
            if al_num_eq(h2outbuf_bytes(ob), 0)
            else acr_h2__transport_write_all(acr_h2__h2wstate_tr(ws), outbuf_wire(ob), tmo)
        )
    )
    ws1 = (ws if al_truthy(ok) else acr_h2__writer_fail(ws))
    evs = h2outbuf_evs(ob)
    so = acr_h2__h2wstate_srv_owner(ws1)
    if ((not (so is None)) and (not (evs is None)) and (acr_h2__h2wstate_cli_owner(ws1) is None)):
        send(so, h2srvwriterevs(reverse(evs)))
    else:
        acr_h2__writer_emit_evs(ws1, reverse(evs))
    return acr_h2__h2wstate_with_out(ws1, outbuf_new())

# Flush queued wire bytes and close the transport, returning t iff BOTH flush and transport close succeeded.
# local
# !caps: (!io !actors)
def acr_h2__writer_flush_and_close(ws: AcrH2__H2WState, tmo: int) -> bool:
    ws1 = acr_h2__writer_flush(ws, tmo)
    flush_ok = al_bool((not al_truthy(acr_h2__h2wstate_closed(ws1))))
    close_ok = (acr_h2__transport_close(acr_h2__h2wstate_tr(ws1), tmo) if al_truthy(flush_ok) else None)
    return (close_ok if al_truthy(flush_ok) else None)

# Flush everything still batched, then close the transport.
# local
# !caps: (!io !actors)
def acr_h2__writer_close(ws: AcrH2__H2WState, tmo: int) -> AcrH2__H2WState:
    return acr_h2__writer_fail(acr_h2__writer_flush(ws, tmo))

# Per-write batch cap: one 16 KiB TLS plaintext record for actor-backed (TLS) transports, 64 KiB
# for cleartext h2c sockets.
# local
def acr_h2__writer_cap(ws: AcrH2__H2WState) -> int:
    match acr_h2__h2wstate_tr(ws):
        case AcrH2__H2TcpTransport(_fd):
            return 65536
        case _:
            return 16384

# Append wire bytes to the outbound batch unless already closed; a frame that would overflow the cap
# flushes the batch first, and a full batch is flushed at once, so wire order is always preserved.
# local
# !caps: (!io !actors)
def acr_h2__writer_write(ws: AcrH2__H2WState, wire: str) -> AcrH2__H2WState:
    if al_truthy(acr_h2__h2wstate_closed(ws)):
        return ws
    else:
        cap = acr_h2__writer_cap(ws)
        ws1 = (
            ws
            if al_truthy(outbuf_fits_p(acr_h2__h2wstate_out(ws), al_len(wire), cap))
            else acr_h2__writer_flush(ws, 15000)
        )
        if al_truthy(acr_h2__h2wstate_closed(ws1)):
            return ws1
        else:
            ws2 = acr_h2__h2wstate_with_out(ws1, outbuf_push(acr_h2__h2wstate_out(ws1), wire))
            if al_truthy(outbuf_full_p(acr_h2__h2wstate_out(ws2), cap)):
                return acr_h2__writer_flush(ws2, 15000)
            else:
                return ws2

# Forget stream sid: drop its send window (so late responses are discarded) and pending DATA.
# local
def acr_h2__writer_drop_stream(ws: AcrH2__H2WState, sid: int) -> AcrH2__H2WState:
    return acr_h2__h2wstate_with_pending(
        acr_h2__h2wstate_with_swins(ws, map_del(acr_h2__h2wstate_swins(ws), sid)),
        drop_pending_stream(acr_h2__h2wstate_pending(ws), sid, None)
    )

# Run one round-robin pass over pending DATA, sending up to one frame per unblocked open stream.
# local
# !caps: (!io !actors)
def acr_h2__drain_pending_pass(ws: AcrH2__H2WState, items: list[H2pendingdata], kept: list[H2pendingdata], progressed: bool) -> AcrH2__DrainPassRes:
    if al_truthy(acr_h2__h2wstate_closed(ws)):
        return acr_h2__make_drainpassres(ws, None)
    elif (items is None):
        return acr_h2__make_drainpassres(acr_h2__h2wstate_with_pending(ws, reverse(kept)), progressed)
    else:
        item = head(items)
        sid = h2pendingdata_sid(item)
        swins = acr_h2__h2wstate_swins(ws)
        if (not (sid in swins)):
            return acr_h2__drain_pending_pass(ws, tail(items), kept, progressed)
        else:
            data = h2pendingdata_data(item)
            off = h2pendingdata_off(item)
            es = h2pendingdata_end_stream(item)
            rem = al_wrap((al_len(data) - off))
            swin = swins.get(sid)
            cwin = acr_h2__h2wstate_conn_win(ws)
            avail = hp.fx_min(
                hp.fx_min(cwin, swin),
                hp.fx_min(
                    hp.fx_min(acr_h2__h2wstate_max_frame(ws), rem),
                    outbuf_data_limit(acr_h2__h2wstate_out(ws), acr_h2__writer_cap(ws), rem)
                )
            )
            if (avail <= 0):
                return acr_h2__drain_pending_pass(ws, tail(items), cons(item, kept), progressed)
            else:
                noff = al_wrap((off + avail))
                done = al_bool((noff >= al_len(data)))
                fin = (es if al_truthy(done) else None)
                wire = acr_h2__acr_h2_encode_frame(0, (1 if al_truthy(fin) else 0), sid, al_sub(data, off, noff))
                ws1 = acr_h2__writer_write(ws, wire)
                if al_truthy(acr_h2__h2wstate_closed(ws1)):
                    return acr_h2__make_drainpassres(ws1, None)
                else:
                    ws2 = acr_h2__h2wstate_with_conn_win(ws1, al_wrap((cwin - avail)))
                    ws3 = acr_h2__h2wstate_with_swins(
                        ws2,
                        (map_del(swins, sid) if al_truthy(fin) else map_put(swins, sid, al_wrap((swin - avail))))
                    )
                    kept1 = (kept if al_truthy(done) else cons(make_h2pendingdata(sid, data, noff, es), kept))
                    return acr_h2__drain_pending_pass((acr_h2__writer_notify(ws3, sid, 0) if al_truthy(fin) else ws3), tail(items), kept1, True)

# Repeatedly drain pending outbound DATA until all is sent or flow-control windows block.
# local
# !caps: (!io !actors)
def acr_h2__drain_pending_all(ws: AcrH2__H2WState) -> AcrH2__H2WState:
    if (al_truthy(acr_h2__h2wstate_closed(ws)) or
        (acr_h2__h2wstate_pending(ws) is None) or
        (acr_h2__h2wstate_conn_win(ws) <= 0)):
        return ws
    else:
        r = acr_h2__drain_pending_pass(ws, acr_h2__h2wstate_pending(ws), None, None)
        if al_truthy(acr_h2__drainpassres_progressed(r)):
            return acr_h2__drain_pending_all(acr_h2__drainpassres_ws(r))
        else:
            return acr_h2__drainpassres_ws(r)

# Emit a pre-encoded HPACK block and body; small bodies with open flow-control windows write directly.
# local
# !caps: (!io !actors)
def acr_h2__writer_emit_block(ws: AcrH2__H2WState, sid: int, hblock: str, body: str) -> AcrH2__H2WState:
    blen = al_len(body)
    ws1 = acr_h2__write_header_block(ws, sid, hblock, 0, al_bool(al_num_eq(blen, 0)), True)
    if al_truthy(acr_h2__h2wstate_closed(ws1)):
        return ws1
    elif al_num_eq(blen, 0):
        return acr_h2__h2wstate_with_swins(
            acr_h2__writer_notify(ws1, sid, 0),
            map_del(acr_h2__h2wstate_swins(ws1), sid)
        )
    else:
        sw = acr_h2__h2wstate_swins(ws1)
        swin = (sw.get(sid) if (sid in sw) else acr_h2__h2wstate_peer_init_win(ws1))
        cwin = acr_h2__h2wstate_conn_win(ws1)
        if ((acr_h2__h2wstate_pending(ws1) is None) and
            (blen <= cwin) and
            (blen <= swin) and
            (blen <= acr_h2__h2wstate_max_frame(ws1))):
            ws2 = acr_h2__writer_write(ws1, acr_h2__acr_h2_encode_frame(0, 1, sid, body))
            if al_truthy(acr_h2__h2wstate_closed(ws2)):
                return ws2
            else:
                return acr_h2__writer_notify(acr_h2__h2wstate_with_swins(
                    acr_h2__h2wstate_with_conn_win(ws2, al_wrap((cwin - blen))),
                    map_del(sw, sid)
                ), sid, 0)
        else:
            return acr_h2__drain_pending_all(acr_h2__h2wstate_with_pending(
                acr_h2__h2wstate_with_swins(ws1, (sw if (sid in sw) else map_put(sw, sid, swin))),
                append(acr_h2__h2wstate_pending(ws1), [make_h2pendingdata(sid, body, 0, True)])
            ))

# HPACK-encode and emit a header block for sid with optional body.
# local
# !caps: (!io !actors)
def acr_h2__writer_send_headers(ws: AcrH2__H2WState, sid: int, pseudo: list[tuple[str, str]], headers: dict[str, str], body: str) -> AcrH2__H2WState:
    enc = acr_h2__acr_h2_hpack_encode(acr_h2__h2wstate_hpack(ws), append(pseudo, map_to_header_pairs(headers, map_keys(headers), None)), True)
    return acr_h2__writer_emit_block(acr_h2__h2wstate_with_hpack(ws, tail(enc)), sid, head(enc), body)

# Emit a response using the single-slot HPACK response cache via acr_h2_conn/resp-hpack-encode.
# local
# !caps: (!io !actors)
def acr_h2__writer_send_resp(ws: AcrH2__H2WState, sid: int, st: int, headers: dict[str, str], body: str) -> AcrH2__H2WState:
    res = resp_hpack_encode(acr_h2__h2wstate_hpack(ws), acr_h2__h2wstate_rcache(ws), st, headers)
    ws1 = acr_h2__h2wstate_with_rcache(acr_h2__h2wstate_with_hpack(ws, al_at(res, 1)), al_at(res, 2))
    return acr_h2__writer_emit_block(ws1, sid, al_at(res, 0), body)

# HPACK-encode an interim 103 Early Hints HEADERS block (no END_STREAM) on a stream the writer still tracks.
# local
# !caps: (!io !actors)
def acr_h2__writer_send_info(ws: AcrH2__H2WState, sid: int, headers: dict[str, str]) -> AcrH2__H2WState:
    if (al_truthy(acr_h2__h2wstate_closed(ws)) or (not (sid in acr_h2__h2wstate_swins(ws)))):
        return ws
    else:
        enc = acr_h2__acr_h2_hpack_encode(acr_h2__h2wstate_hpack(ws), cons(cons(":status", "103"), map_to_header_pairs(headers, map_keys(headers), None)), True)
        return acr_h2__write_header_block(acr_h2__h2wstate_with_hpack(ws, tail(enc)), sid, head(enc), 0, None, True)

# Apply a peer WINDOW_UPDATE: connection overflow is a GOAWAY, stream overflow resets only that
# stream (notifying the coordinator), and updates for streams the writer no longer tracks are ignored.
# local
# !caps: (!io !actors)
def acr_h2__writer_window_update(ws: AcrH2__H2WState, sid: int, inc: int) -> AcrH2__H2WState:
    swins = acr_h2__h2wstate_swins(ws)
    if al_truthy(acr_h2__h2wstate_closed(ws)):
        return ws
    elif al_num_eq(sid, 0):
        nw = al_wrap((acr_h2__h2wstate_conn_win(ws) + inc))
        if (nw > 2147483647):
            return acr_h2__writer_close(acr_h2__writer_write(ws, acr_h2__acr_h2_frame_goaway(0, 3, "connection window overflow")), 5000)
        else:
            return acr_h2__drain_pending_all(acr_h2__h2wstate_with_conn_win(ws, nw))
    elif (not (sid in swins)):
        return ws
    else:
        nw = al_wrap((swins.get(sid) + inc))
        if (nw > 2147483647):
            return acr_h2__writer_notify(acr_h2__writer_drop_stream(acr_h2__writer_write(ws, acr_h2__acr_h2_frame_rst_stream(sid, 3)), sid), sid, 1)
        else:
            return acr_h2__drain_pending_all(acr_h2__h2wstate_with_swins(ws, map_put(swins, sid, nw)))

# Apply peer SETTINGS to the writer, failing closed with GOAWAY(FLOW_CONTROL_ERROR) when any
# INITIAL_WINDOW_SIZE entry (including intermediate duplicates) pushes a stream window above 2^31 - 1.
# local
# !caps: (!io !actors)
def acr_h2__writer_peer_settings(ws: AcrH2__H2WState, mf: int, iw: int, ht: int, min_ht: int, peak_iw: int) -> AcrH2__H2WState:
    if al_truthy(acr_h2__h2wstate_closed(ws)):
        return ws
    else:
        old_iw = acr_h2__h2wstate_peer_init_win(ws)
        sw0 = acr_h2__h2wstate_swins(ws)
        ks = map_keys(sw0)
        peak_ovf = (
            (
                stream_wins_overflow_p(adjust_stream_wins(sw0, ks, al_wrap((peak_iw - old_iw))), ks)
                if (peak_iw > old_iw)
                else None
            )
            if (peak_iw > iw)
            else None
        )
        delta = al_wrap((iw - old_iw))
        sw1 = (sw0 if al_num_eq(delta, 0) else adjust_stream_wins(sw0, ks, delta))
        hp1 = acr_h2__acr_h2_hpack_set_proto_max(acr_h2__acr_h2_hpack_set_proto_max(acr_h2__h2wstate_hpack(ws), min_ht), ht)
        ws1 = acr_h2__make_h2wstate(
            acr_h2__h2wstate_tr(ws),
            hp1,
            acr_h2__h2wstate_conn_win(ws),
            iw,
            mf,
            sw1,
            acr_h2__h2wstate_pending(ws),
            None,
            acr_h2__h2wstate_srv_owner(ws),
            acr_h2__h2wstate_cli_owner(ws),
            acr_h2__h2wstate_out(ws),
            None
        )
        if (al_truthy(peak_ovf) or al_truthy(stream_wins_overflow_p(sw1, ks))):
            return acr_h2__writer_close(acr_h2__writer_write(ws1, acr_h2__acr_h2_frame_goaway(0, 3, "initial window size overflow")), 5000)
        else:
            return acr_h2__drain_pending_all(ws1)

# Dedicated per-connection writer actor owning HPACK encoder, wire writes, and send flow control;
# any write failure closes the transport exactly once so descriptors never leak. Frames from every
# command already queued are batched and flushed in one write once the mailbox is momentarily empty.
# local
# !caps: (!io !actors)
def acr_h2__h2_writer_loop(ws: AcrH2__H2WState) -> str:
    __xar_msg = recv_timeout((3600000 if al_truthy(outbuf_idle_p(acr_h2__h2wstate_out(ws))) else 0))  # recv-match
    if __xar_msg is None:
        return acr_h2__h2_writer_loop(acr_h2__writer_flush(ws, 15000))
    else:
        __xar_m = __xar_msg[1]
        if False:
            return acr_h2__h2_writer_loop(acr_h2__writer_write(ws, wire))
        elif False:
            return acr_h2__h2_writer_loop(acr_h2__writer_ctl_ack(acr_h2__writer_write(ws, wire)))
        elif False:
            if al_truthy(acr_h2__h2wstate_closed(ws)):
                return acr_h2__h2_writer_loop(ws)
            else:
                return acr_h2__h2_writer_loop(acr_h2__h2wstate_with_swins(
                    ws,
                    map_put(acr_h2__h2wstate_swins(ws), sid, acr_h2__h2wstate_peer_init_win(ws))
                ))
        elif False:
            if al_truthy(acr_h2__h2wstate_closed(ws)):
                return acr_h2__h2_writer_loop(ws)
            else:
                return acr_h2__h2_writer_loop(acr_h2__writer_send_headers(ws, sid, (
                    [cons(":method", method), cons(":authority", authority)]
                    if al_equal(method, "CONNECT")
                    else [
                        cons(":method", method),
                        cons(":scheme", scheme),
                        cons(":authority", authority),
                        cons(":path", path)
                    ]
                ), headers, body))
        elif False:
            return acr_h2__h2_writer_loop(acr_h2__writer_send_info(ws, sid, headers))
        elif False:
            if (al_truthy(acr_h2__h2wstate_closed(ws)) or (not (sid in acr_h2__h2wstate_swins(ws)))):
                return acr_h2__h2_writer_loop(ws)
            else:
                st = (status if ((status >= 200) and (status <= 599)) else 500)
                return acr_h2__h2_writer_loop(acr_h2__writer_send_resp(ws, sid, st, headers, body))
        elif False:
            return acr_h2__h2_writer_loop(acr_h2__writer_window_update(ws, sid, inc))
        elif False:
            return acr_h2__h2_writer_loop(acr_h2__writer_peer_settings(ws, new_max_frame, new_init_win, new_hdr_tbl, min_ht, peak_iw))
        elif False:
            return acr_h2__h2_writer_loop(acr_h2__writer_drop_stream(ws, sid))
        elif False:
            return acr_h2__h2_writer_loop(acr_h2__writer_drop_stream(acr_h2__writer_write(ws, acr_h2__acr_h2_frame_rst_stream(sid, err_code)), sid))
        elif False:
            if (sid in acr_h2__h2wstate_swins(ws)):
                return acr_h2__h2_writer_loop(acr_h2__writer_drop_stream(acr_h2__writer_write(ws, acr_h2__acr_h2_frame_rst_stream(sid, err_code)), sid))
            else:
                return acr_h2__h2_writer_loop(ws)
        elif False:
            return acr_h2__h2_writer_loop(acr_h2__writer_write(ws, acr_h2__acr_h2_frame_goaway(last_sid, err_code, debug)))
        elif False:
            ok = acr_h2__writer_flush_and_close(acr_h2__writer_write(ws, acr_h2__acr_h2_frame_goaway(last_sid, err_code, debug)), 3000)
            writer_ack_close(reply_to, ok)
            return sym("closed")
        elif False:
            acr_h2__writer_close(ws, 3000)
            writer_ack(reply_to)
            return sym("stopped")
        else:
            return None

# Read one full validated RFC 9113 frame from tr + buf[off..) into a ReadFrameRes record in O(wire) time.
# local
# !caps: (!io !actors)
def acr_h2__read_frame_from_transport(tr: AcrH2__H2Transport, buf: str, off: int, max_frame: int) -> Readframeres:
    __xar_m = acr_h2__transport_read_exact(tr, buf, off, 9, -1)
    if False:
        return make_readframeres(sym("eof"), None, 0, "", "", 0)
    elif False:
        plen = hp.read_u24_be(hdr9, 0)
        ftype = al_at(hdr9, 3)
        flags = al_at(hdr9, 4)
        sid = hp.read_u31_be(hdr9, 5)
        if (plen > max_frame):
            return make_readframeres(sym("err"), None, 6, "frame exceeds SETTINGS_MAX_FRAME_SIZE", "", 0)
        else:
            __xar_m_2 = acr_h2__transport_read_exact(tr, buf1, off1, plen, -1)
            if False:
                return make_readframeres(sym("eof"), None, 0, "", "", 0)
            elif False:
                frame = acr_h2__make_h2frame(ftype, flags, sid, payload)
                __xar_t18_tmp933 = hp.validate_h2_frame(frame)
                if (__xar_t18_tmp933 is None):
                    return make_readframeres(sym("ok"), frame, 0, "", buf2, off2)
                else:
                    verr = __xar_t18_tmp933
                    return make_readframeres(sym("err"), None, head(verr), tail(verr), "", 0)
            else:
                return None
    else:
        return None

# Reader actor for a client connection: pushes decoded frames to the client coordinator, never more
# than acr-h2-reader-window ahead of it.
# local
# !caps: (!io !actors)
def acr_h2__h2_cli_reader_loop(tr: AcrH2__H2Transport, buf: str, off: int, max_frame: int, coord: Pid[AcrH2__H2ClientCmd], credits: int) -> str:
    cr = reader_await_credit(credits)
    if (cr < 0):
        return sym("stopped")
    else:
        r = acr_h2__read_frame_from_transport(tr, buf, off, max_frame)
        tag = readframeres_tag(r)
        mframe = readframeres_frame(r)
        if (al_eq(tag, sym("ok")) and (not (mframe is None))):
            send(coord, AcrH2__H2CliInFrame(mframe))
            return acr_h2__h2_cli_reader_loop(tr, readframeres_rest(r), readframeres_off(r), max_frame, coord, al_wrap((cr - 1)))
        elif al_eq(tag, sym("err")):
            send(coord, AcrH2__H2CliInErr(readframeres_err_code(r), readframeres_err_detail(r)))
            return sym("err")
        else:
            send(coord, AcrH2__H2CliInEof())
            return sym("eof")

# Reader actor for a server connection: pushes decoded frames to the server coordinator, never more
# than acr-h2-reader-window ahead of it.
# local
# !caps: (!io !actors)
def acr_h2__h2_srv_reader_loop(tr: AcrH2__H2Transport, buf: str, off: int, max_frame: int, coord: Pid[H2srvcoordmsg], credits: int) -> str:
    cr = reader_await_credit(credits)
    if (cr < 0):
        return sym("stopped")
    else:
        r = acr_h2__read_frame_from_transport(tr, buf, off, max_frame)
        tag = readframeres_tag(r)
        mframe = readframeres_frame(r)
        if (al_eq(tag, sym("ok")) and (not (mframe is None))):
            send(coord, h2srvinframe(mframe))
            return acr_h2__h2_srv_reader_loop(tr, readframeres_rest(r), readframeres_off(r), max_frame, coord, al_wrap((cr - 1)))
        elif al_eq(tag, sym("err")):
            send(coord, h2srvinerr(readframeres_err_code(r), readframeres_err_detail(r)))
            return sym("err")
        else:
            send(coord, h2srvineof())
            return sym("eof")

# Run one request on a pooled worker. Notify the coordinator before queueing the response on the writer so
# H2SrvWorkerDone is in the coordinator's FIFO mailbox before the peer can observe the response and send a
# follow-up request (the stream's open bit still holds its slot until the writer finishes); a large body asks
# to retire the worker (srv-small-job-p).
# local
# !caps: (!io !actors !e)
def acr_h2__srv_worker_run(handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap], writer: Pid[H2writercmd], coord: Pid[H2srvcoordmsg], sid: int, req: AcrH2__H2ReqMap) -> bool:
    __xar_t18_tmp933 = handler(req)
    __xar_t18_tmp934 = (isinstance(__xar_t18_tmp933, dict))
    __xar_t18_tmp935 = ((__xar_t18_tmp933).get(sym(":status")) if al_truthy(__xar_t18_tmp934) else None)
    __xar_t18_tmp936 = (
        ((sym(":status") in __xar_t18_tmp933) if (__xar_t18_tmp935 is None) else True)
        if al_truthy(__xar_t18_tmp934)
        else None
    )
    __xar_t18_tmp937 = (__xar_t18_tmp936 if al_truthy(__xar_t18_tmp934) else None)
    __xar_t18_tmp938 = ((__xar_t18_tmp933).get(sym(":headers")) if al_truthy(__xar_t18_tmp937) else None)
    __xar_t18_tmp939 = (
        ((sym(":headers") in __xar_t18_tmp933) if (__xar_t18_tmp938 is None) else True)
        if al_truthy(__xar_t18_tmp937)
        else None
    )
    __xar_t18_tmp940 = (__xar_t18_tmp939 if al_truthy(__xar_t18_tmp937) else None)
    __xar_t18_tmp941 = ((__xar_t18_tmp933).get(sym(":body")) if al_truthy(__xar_t18_tmp940) else None)
    __xar_t18_tmp942 = (
        ((sym(":body") in __xar_t18_tmp933) if (__xar_t18_tmp941 is None) else True)
        if al_truthy(__xar_t18_tmp940)
        else None
    )
    if (al_truthy(__xar_t18_tmp940) and al_truthy(__xar_t18_tmp942)):
        status = __xar_t18_tmp935
        hdrs = __xar_t18_tmp938
        body = __xar_t18_tmp941
        send(coord, h2srvworkerdone(sid, self(), srv_small_job_p(acr_h2__acr_h2_req_body(req), body)))
        srv_send_resp(writer, sid, status, hdrs, body)
        return True
    else:
        return raise_err("Match failure")

# Pooled handler worker of one connection (like an HTTP/1.1 keep-alive connection actor), one stream at a time;
# only clean completions of unreset streams are reused. It exits on a stop, a missing verdict, coordinator exit,
# or a minute idle (asking first, so a job already sent is still served); stray messages are dropped while idle.
# local
# !caps: (!io !actors !e)
def acr_h2__h2_srv_worker_loop(handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap], writer: Pid[H2writercmd], coord: Pid[H2srvcoordmsg], retiring: bool) -> str:
    __xar_msg = recv_timeout((5000 if al_truthy(retiring) else 60000))  # recv-match
    if __xar_msg is None:
        if al_truthy(retiring):
            return sym("retired")
        else:
            send(coord, h2srvworkeridleexit(self()))
            return acr_h2__h2_srv_worker_loop(handler, writer, coord, True)
    else:
        __xar_m = __xar_msg[1]
        if False:
            acr_h2__srv_worker_run(handler, writer, coord, sid, acr_h2__make_req_map(method, path, scheme, authority, headers, trailers, body))
            if al_truthy(srv_worker_verdict(coord, al_wrap((sys_time_ns() + 10000000000)), 10000)):
                return acr_h2__h2_srv_worker_loop(handler, writer, coord, None)
            else:
                return sym("stopped")
        elif False:
            return sym("stopped")
        elif ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and
            (lambda p: al_equal(p, coord))(head(tail(__xar_m)))):
            p = head(tail(__xar_m))
            return sym("orphaned")
        else:
            return acr_h2__h2_srv_worker_loop(handler, writer, coord, retiring)

# Spawn a pooled worker, each side monitoring the other; the handler closure is copied once per worker
# rather than once per stream.
# local
# !caps: (!io !actors !e)
def acr_h2__spawn_srv_worker(handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap], writer: Pid[H2writercmd]) -> Pid[H2workermsg]:
    coord = self()
    w: Pid[H2workermsg] = spawn(
        (lambda : (monitor(coord), acr_h2__h2_srv_worker_loop(handler, writer, coord, None))[-1]),
        None
    )
    monitor(w)
    return w

# Dispatch a complete request on sid to an idle pooled worker (spawning one only when none is idle) and
# mark the handler live.
# local
# !caps: (!io !actors !e)
def acr_h2__srv_dispatch(ss: H2srvstate, sid: int, method: str, path: str, scheme: str, authority: str, headers: dict[str, str], trailers: dict[str, str], body: str, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap]) -> H2srvstate:
    w = (
        lambda __xar_t18_tmp933:
            (
                acr_h2__spawn_srv_worker(handler, h2srvstate_writer(ss))
                if (__xar_t18_tmp933 is None)
                else (lambda pooled: pooled)(__xar_t18_tmp933)
            )
    )(srv_worker_take(ss))
    send(w, h2wkrun(sid, method, path, scheme, authority, headers, trailers, body))
    return h2srvstate_with_active(
        srv_drop_stream(srv_worker_assign(ss, w, sid), sid),
        active_set(h2srvstate_active(ss), sid, 2)
    )

# Open a new client stream: refuse past max-streams (counting reset streams whose handlers still
# run), reject malformed headers, and dispatch at once when the request carries no body.
# local
# !caps: (!io !actors !e)
def acr_h2__srv_on_new_stream(ss: H2srvstate, sid: int, pairs: list[tuple[str, str]], es: bool, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap]) -> H2srvstate | None:
    ss_2 = srv_await_slot(ss, 100)
    ph = parse_header_block(pairs, 0)
    writer = h2srvstate_writer(ss_2)
    if (al_len(h2srvstate_active(ss_2)) >= h2srvstate_max_streams(ss_2)):
        return srv_reset_stream_checked(ss_2, sid, 7)
    elif (not al_equal(h2parsedheaders_err(ph), "")):
        return srv_reset_stream_checked(ss_2, sid, 1)
    elif (h2parsedheaders_clen(ph) > h2srvstate_max_body(ss_2)):
        return srv_reset_stream_checked(ss_2, sid, 8)
    else:
        send(writer, h2wopenstream(sid))
        ss1 = h2srvstate_with_active(ss_2, active_set(h2srvstate_active(ss_2), sid, 1))
        if (al_truthy(es) and (h2parsedheaders_clen(ph) > 0)):
            return srv_reset_stream_checked(ss1, sid, 1)
        elif al_truthy(es):
            return acr_h2__srv_dispatch(ss1, sid, h2parsedheaders_method(ph), h2parsedheaders_path(ph), h2parsedheaders_scheme(ph), h2parsedheaders_authority(ph), h2parsedheaders_headers(ph), {}, "", handler)
        else:
            return h2srvstate_with_streams(
                ss1,
                map_put(h2srvstate_streams(ss1), sid, make_h2srvstream(
                    h2parsedheaders_method(ph),
                    h2parsedheaders_path(ph),
                    h2parsedheaders_scheme(ph),
                    h2parsedheaders_authority(ph),
                    h2parsedheaders_headers(ph),
                    None,
                    0,
                    h2parsedheaders_clen(ph),
                    65535,
                    0
                ))
            )

# Handle trailing HEADERS on an open server stream: it must carry END_STREAM, hold no
# pseudo-headers, and satisfy content-length; trailers are delivered apart from the headers.
# local
# !caps: (!io !actors !e)
def acr_h2__srv_on_trailers(ss: H2srvstate, sid: int, pairs: list[tuple[str, str]], es: bool, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap]) -> H2srvstate | None:
    st = h2srvstate_streams(ss).get(sid)
    ph = parse_header_block(pairs, 2)
    if ((not al_truthy(es)) or (not al_equal(h2parsedheaders_err(ph), ""))):
        return srv_reset_stream_checked(ss, sid, 1)
    elif ((h2srvstream_clen(st) >= 0) and
        (not al_num_eq(h2srvstream_clen(st), h2srvstream_recv_bytes(st)))):
        return srv_reset_stream_checked(ss, sid, 1)
    else:
        return acr_h2__srv_dispatch(ss, sid, h2srvstream_method(st), h2srvstream_path(st), h2srvstream_scheme(st), h2srvstream_authority(st), h2srvstream_headers(st), h2parsedheaders_headers(ph), bytes_concat(reverse(h2srvstream_body_chunks(st))), handler)

# Decode a complete server header block (keeping HPACK state in sync even for refused streams).
# local
# !caps: (!io !actors !e)
def acr_h2__srv_finish_headers(ss: H2srvstate, sid: int, hblock: str, es: bool, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap]) -> H2srvstate | None:
    __xar_m = hp.hpack_decode_block(h2srvstate_hpack(ss), hblock)
    if False:
        return srv_goaway(ss, 9, detail)
    elif False:
        ss1 = h2srvstate_with_hpack(ss, hpack1)
        if (sid in h2srvstate_streams(ss1)):
            return acr_h2__srv_on_trailers(ss1, sid, pairs, es, handler)
        else:
            return acr_h2__srv_on_new_stream(ss1, sid, pairs, es, handler)
    else:
        return None

# Handle a CONTINUATION frame while a header block is open on cont-sid.
# local
# !caps: (!io !actors !e)
def acr_h2__srv_on_continuation(ss: H2srvstate, frame: AcrH2__H2Frame, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap]) -> H2srvstate | None:
    cont_sid = h2srvstate_cont_sid(ss)
    if ((not al_num_eq(acr_h2__h2frame_ftype(frame), 9)) or
        (not al_num_eq(acr_h2__h2frame_stream_id(frame), cont_sid))):
        return srv_goaway(ss, 1, "expected CONTINUATION frame")
    else:
        chunks1 = cons(acr_h2__h2frame_payload(frame), h2srvstate_cont_chunks(ss))
        eh = al_bool((not al_num_eq((acr_h2__h2frame_flags(frame) & 4), 0)))
        if al_truthy(header_block_too_big(chunks1)):
            return srv_goaway(ss, 11, "header block too large")
        elif (not al_truthy(eh)):
            return h2srvstate_with_cont_chunks(ss, chunks1)
        else:
            return acr_h2__srv_finish_headers(srv_clear_cont(ss), cont_sid, bytes_concat(reverse(chunks1)), h2srvstate_cont_es(ss), handler)

# Handle a HEADERS frame: open a new stream (odd, increasing ID) or deliver trailers.
# local
# !caps: (!io !actors !e)
def acr_h2__srv_on_headers(ss: H2srvstate, frame: AcrH2__H2Frame, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap]) -> H2srvstate | None:
    sid = acr_h2__h2frame_stream_id(frame)
    flags = acr_h2__h2frame_flags(frame)
    if ((not (sid in h2srvstate_streams(ss))) and
        (al_num_eq((sid & 1), 0) or (sid <= h2srvstate_last_sid(ss)))):
        return srv_goaway(ss, 1, "invalid client stream ID")
    else:
        frag = hp.strip_headers_envelope(flags, acr_h2__h2frame_payload(frame))
        es = al_bool((not al_num_eq((flags & 1), 0)))
        eh = al_bool((not al_num_eq((flags & 4), 0)))
        is_new = al_bool((not (sid in h2srvstate_streams(ss))))
        ss0 = (srv_note_open(ss) if al_truthy(is_new) else ss)
        ss1 = h2srvstate_with_last_sid(ss0, hp.fx_max(sid, h2srvstate_last_sid(ss0)))
        if (not al_truthy(eh)):
            return h2srvstate_with_cont_es(h2srvstate_with_cont_chunks(h2srvstate_with_cont_sid(ss1, sid), [frag]), es)
        else:
            return acr_h2__srv_finish_headers(ss1, sid, frag, es, handler)

# Handle a DATA frame: connection flow control, idle/closed checks, stream window, max-body,
# content-length enforcement, the per-connection buffered-body budget, and dispatch on END_STREAM.
# local
# !caps: (!io !actors !e)
def acr_h2__srv_on_data(ss: H2srvstate, frame: AcrH2__H2Frame, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap]) -> H2srvstate | None:
    sid = acr_h2__h2frame_stream_id(frame)
    flags = acr_h2__h2frame_flags(frame)
    payload = acr_h2__h2frame_payload(frame)
    flen = al_len(payload)
    writer = h2srvstate_writer(ss)
    conn_win = h2srvstate_conn_win(ss)
    if (flen > conn_win):
        return srv_goaway(ss, 3, "connection receive window exceeded")
    else:
        cwin1 = al_wrap((conn_win - flen))
        ccons1 = al_wrap((h2srvstate_conn_consumed(ss) + flen))
        upd_c = al_bool((ccons1 >= 16384))
        ss1 = h2srvstate_with_conn_consumed(
            h2srvstate_with_conn_win(ss, (al_wrap((cwin1 + ccons1)) if al_truthy(upd_c) else cwin1)),
            (0 if al_truthy(upd_c) else ccons1)
        )
        if al_truthy(upd_c):
            send(writer, h2wsendraw(acr_h2__acr_h2_frame_window_update(0, ccons1)))
        if al_truthy(srv_idle_p(ss1, sid)):
            return srv_goaway(ss1, 1, "DATA on idle stream")
        elif (not (sid in h2srvstate_streams(ss1))):
            return srv_reset_stream_checked(ss1, sid, 5)
        else:
            st = h2srvstate_streams(ss1).get(sid)
            data = hp.strip_data_padding(flags, payload)
            dlen = al_len(data)
            nbytes = al_wrap((h2srvstream_recv_bytes(st) + dlen))
            nbuffered = al_wrap((h2srvstate_buffered(ss1) + dlen))
            clen = h2srvstream_clen(st)
            es = al_bool((not al_num_eq((flags & 1), 0)))
            chunks1 = (h2srvstream_body_chunks(st) if al_num_eq(dlen, 0) else cons(data, h2srvstream_body_chunks(st)))
            if (flen > h2srvstream_recv_win(st)):
                return srv_reset_stream_checked(ss1, sid, 3)
            elif (nbytes > h2srvstate_max_body(ss1)):
                return srv_reset_stream_checked(ss1, sid, 8)
            elif ((clen >= 0) and (nbytes > clen)):
                return srv_reset_stream_checked(ss1, sid, 1)
            elif (al_truthy(es) and (clen >= 0) and (not al_num_eq(nbytes, clen))):
                return srv_reset_stream_checked(ss1, sid, 1)
            elif al_truthy(es):
                return acr_h2__srv_dispatch(ss1, sid, h2srvstream_method(st), h2srvstream_path(st), h2srvstream_scheme(st), h2srvstream_authority(st), h2srvstream_headers(st), {}, bytes_concat(reverse(chunks1)), handler)
            elif (nbuffered > h2srvstate_buf_max(ss1)):
                return srv_reset_stream_checked(ss1, sid, 11)
            else:
                swin1 = al_wrap((h2srvstream_recv_win(st) - flen))
                scons1 = al_wrap((h2srvstream_recv_consumed(st) + flen))
                upd_s = al_bool((scons1 >= 16384))
                st1 = make_h2srvstream(
                    h2srvstream_method(st),
                    h2srvstream_path(st),
                    h2srvstream_scheme(st),
                    h2srvstream_authority(st),
                    h2srvstream_headers(st),
                    chunks1,
                    nbytes,
                    clen,
                    (al_wrap((swin1 + scons1)) if al_truthy(upd_s) else swin1),
                    (0 if al_truthy(upd_s) else scons1)
                )
                if al_truthy(upd_s):
                    send(writer, h2wsendraw(acr_h2__acr_h2_frame_window_update(sid, scons1)))
                return h2srvstate_with_buffered(
                    h2srvstate_with_streams(ss1, map_put(h2srvstate_streams(ss1), sid, st1)),
                    nbuffered
                )

# Dispatch one validated incoming frame on a server connection; nil ends the connection.
# local
# !caps: (!io !actors !e)
def acr_h2__srv_on_frame(ss: H2srvstate, frame: AcrH2__H2Frame, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap]) -> H2srvstate | None:
    ftype = acr_h2__h2frame_ftype(frame)
    flags = acr_h2__h2frame_flags(frame)
    sid = acr_h2__h2frame_stream_id(frame)
    payload = acr_h2__h2frame_payload(frame)
    writer = h2srvstate_writer(ss)
    if (h2srvstate_cont_sid(ss) > 0):
        return acr_h2__srv_on_continuation(ss, frame, handler)
    elif ((not al_truthy(h2srvstate_got_settings(ss))) and
        (not (al_num_eq(ftype, 4) and al_num_eq((flags & 1), 0)))):
        return srv_goaway(ss, 1, "first frame must be SETTINGS")
    elif al_num_eq(ftype, 9):
        return srv_goaway(ss, 1, "unexpected CONTINUATION frame")
    elif al_num_eq(ftype, 4):
        if (not al_num_eq((flags & 1), 0)):
            return ss
        else:
            return srv_on_settings(ss, payload)
    elif al_num_eq(ftype, 6):
        if al_num_eq((flags & 1), 0):
            return srv_send_ctl(ss, acr_h2__acr_h2_frame_ping(payload, True))
        else:
            return ss
    elif al_num_eq(ftype, 8):
        if al_num_eq(sid, 0):
            send(writer, h2wwindowupdate(0, hp.read_u31_be(payload, 0)))
            return ss
        elif al_truthy(srv_idle_p(ss, sid)):
            return srv_goaway(ss, 1, "WINDOW_UPDATE on idle stream")
        elif (sid in h2srvstate_active(ss)):
            send(writer, h2wwindowupdate(sid, hp.read_u31_be(payload, 0)))
            return ss
        else:
            return ss
    elif al_num_eq(ftype, 3):
        if al_truthy(srv_idle_p(ss, sid)):
            return srv_goaway(ss, 1, "RST_STREAM on idle stream")
        else:
            return srv_on_rst(ss, sid)
    elif al_num_eq(ftype, 7):
        send(writer, h2wstop(None))
        srv_wake_reader(ss)
        return None
    elif al_num_eq(ftype, 5):
        return srv_goaway(ss, 1, "PUSH_PROMISE from client")
    elif al_num_eq(ftype, 1):
        return acr_h2__srv_on_headers(ss, frame, handler)
    elif al_num_eq(ftype, 0):
        return acr_h2__srv_on_data(ss, frame, handler)
    else:
        return ss

# Confirm GOAWAY wire-buffer flush and transport close within 3.5 s; on stall kill writer & close transport.
# local
# !caps: (!io !actors)
def acr_h2__srv_stop_conn_close(ss: H2srvstate, tr: AcrH2__H2Transport) -> str:
    dl = al_wrap((net.acr_monotonic_ns() + 3500000000))
    w = h2srvstate_writer(ss)
    rep: Pid[H2writerack] = self()
    monitor(w)
    send(w, h2wgoawayandclose(h2srvstate_last_sid(ss), 0, "server stopping", rep))
    ok = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            res
                            if (False and al_equal(from_, w))
                            else (
                                (lambda p: None)(head(tail(__xar_m)))
                                if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, w))(head(tail(__xar_m))))
                                else None
                            )
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(3500))
    srv_wake_reader(ss)
    srv_stop_workers(ss)
    if al_truthy(ok):
        return sym("stopped")
    else:
        rem = al_wrap((al_wrap((dl - net.acr_monotonic_ns())) // 1000000))
        sup.unlink(w)
        sup.exit_actor(w, sym("kill"))
        if (not al_truthy(acr_h2__transport_close(tr, rem))):
            match tr:
                case AcrH2__H2ActorTransport(rd, wr):
                    sup.exit_actor(wr, sym("kill"))
                    sup.exit_actor(rd, sym("kill"))
                    None
                case _:
                    None
        return sym("timeout")

# Server connection coordinator loop: processes frames and lifecycle events without blocking on handlers.
# local
# !caps: (!io !actors !e)
def acr_h2__h2_srv_coord_loop(ss: H2srvstate, tr: AcrH2__H2Transport, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap]) -> str:
    __xar_msg = recv()  # recv-match
    if False:
        return acr_h2__srv_stop_conn_close(ss, tr)
    elif False:
        send(h2srvstate_writer(ss), h2wstop(None))
        srv_wake_reader(ss)
        srv_stop_workers(ss)
        return sym("eof")
    elif False:
        send(h2srvstate_writer(ss), h2wgoawayandclose(h2srvstate_last_sid(ss), code, detail, None))
        srv_wake_reader(ss)
        srv_stop_workers(ss)
        return sym("proto-err")
    elif False:
        __xar_t18_tmp933 = srv_check_writer_flood(srv_apply_writer_ev(ss, sid, kind))
        if (__xar_t18_tmp933 is None):
            srv_stop_workers(ss)
            return sym("closed")
        else:
            r = __xar_t18_tmp933
            return acr_h2__h2_srv_coord_loop(r, tr, handler)
    elif False:
        __xar_t18_tmp933 = srv_check_writer_flood(srv_apply_writer_evs(ss, evs))
        if (__xar_t18_tmp933 is None):
            srv_stop_workers(ss)
            return sym("closed")
        else:
            r = __xar_t18_tmp933
            return acr_h2__h2_srv_coord_loop(r, tr, handler)
    elif False:
        return acr_h2__h2_srv_coord_loop(h2srvstate_with_ctl_pending(ss, hp.fx_max(0, al_wrap((h2srvstate_ctl_pending(ss) - 1)))), tr, handler)
    elif False:
        return acr_h2__h2_srv_coord_loop(srv_worker_done(ss, sid, w, reuse), tr, handler)
    elif ((is_pair(__xar_msg) and al_equal(head(__xar_msg), sym("down")) and (is_pair(tail(__xar_msg)) and True and (is_pair(tail(tail(__xar_msg))) and True and (tail(tail(tail(__xar_msg))) is None)))) and
        (lambda p: (p in h2srvstate_workers(ss)))(head(tail(__xar_msg)))):
        p = head(tail(__xar_msg))
        return acr_h2__h2_srv_coord_loop(srv_worker_down(ss, p), tr, handler)
    elif False:
        return acr_h2__h2_srv_coord_loop(srv_worker_idle_exit(ss, w), tr, handler)
    elif False:
        __xar_t18_tmp933 = acr_h2__srv_on_frame(ss, frame, handler)
        if (__xar_t18_tmp933 is None):
            srv_stop_workers(ss)
            return sym("closed")
        else:
            r = __xar_t18_tmp933
            return acr_h2__h2_srv_coord_loop(srv_grant_credit(r), tr, handler)
    else:
        return None

# Run the HTTP/2 server protocol over a connected transport with explicit receive body and
# concurrent-stream bounds (advertised as SETTINGS_MAX_CONCURRENT_STREAMS).
# !caps: (!io !actors !e)
def acr_h2__acr_h2_serve_transport_opts(tr: AcrH2__H2Transport, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap], max_body: int, max_streams: int) -> str:
    __xar_m = acr_h2__transport_read_exact(tr, "", 0, 24, 10000)
    if False:
        acr_h2__transport_close(tr, 5000)
        return sym("bad-preface")
    elif False:
        if (not al_equal(pref, acr_h2__acr_h2_preface())):
            acr_h2__transport_close(tr, 5000)
            return sym("bad-preface")
        else:
            init_settings = acr_h2__acr_h2_frame_settings([cons(3, max_streams), cons(4, 65535), cons(5, 16384), cons(6, acr_h2__acr_h2_max_header_list())])
            ok_w = acr_h2__transport_write_all(tr, init_settings, 10000)
            if (not al_truthy(ok_w)):
                acr_h2__transport_close(tr, 5000)
                return sym("write-err")
            else:
                coord = self()
                writer = spawn(
                    (lambda : acr_h2__h2_writer_loop(acr_h2__make_h2wstate(
                        tr,
                        acr_h2__acr_h2_hpack_new(4096),
                        65535,
                        65535,
                        16384,
                        {},
                        None,
                        None,
                        coord,
                        None,
                        outbuf_new(),
                        None
                    ))),
                    None
                )
                _lw = sup.link(writer)
                reader: Pid[H2readermsg] = spawn(
                    (lambda : (
                        lambda __xar_m_2:
                            (
                                (acr_h2__transport_watch(tr), acr_h2__h2_srv_reader_loop(tr, rest, roff, 16384, coord, n))[-1]
                                if False
                                else (sym("stopped") if False else None)
                            )
                    )(recv())),
                    None
                )
                _lr = sup.link(reader)
                _sr = send(reader, h2rdcredit(acr_h2__acr_h2_reader_window()))
                return acr_h2__h2_srv_coord_loop(make_h2srvstate(
                    writer,
                    reader,
                    acr_h2__acr_h2_hpack_new(4096),
                    {},
                    {},
                    0,
                    None,
                    None,
                    65535,
                    0,
                    0,
                    65535,
                    16384,
                    4096,
                    None,
                    max_body,
                    max_streams,
                    0,
                    hp.fx_max(acr_h2__acr_h2_max_conn_buffer(), max_body),
                    0,
                    0,
                    0,
                    {},
                    None,
                    {},
                    0,
                    0
                ), tr, handler)
    else:
        return None

# Run the HTTP/2 server protocol over an already-connected pluggable H2Transport (h2c or TLS ALPN h2).
# !caps: (!io !actors !e)
def acr_h2__acr_h2_serve_transport(tr: AcrH2__H2Transport, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap]) -> str:
    return acr_h2__acr_h2_serve_transport_opts(tr, handler, acr_h2__acr_h2_default_max_body(), 128)

# Server manager actor tracking accepted connections; on stop it drains the accepter before
# closing the listener so no accepted descriptor is ever orphaned.
# local
# !caps: (!io !actors !e)
def acr_h2__h2_srv_mgr_loop(handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap], lfd: int, max_body: int, max_streams: int, acc: Pid[H2acceptmsg], conns: dict[Pid[H2srvcoordmsg], bool]) -> str:
    mself = self()
    __xar_msg = recv()  # recv-match
    if False:
        cpid = spawn(
            (lambda : (acr_h2__acr_h2_serve_transport_opts(acr_h2__acr_h2_tcp_transport(cfd), handler, max_body, max_streams), send(mself, h2mgrconndone(self())), sym("done"))[-1]),
            None
        )
        return acr_h2__h2_srv_mgr_loop(handler, lfd, max_body, max_streams, acc, map_put(conns, cpid, True))
    elif False:
        return acr_h2__h2_srv_mgr_loop(handler, lfd, max_body, max_streams, acc, map_del(conns, cpid))
    elif False:
        return acr_h2__h2_srv_mgr_loop(handler, lfd, max_body, max_streams, acc, conns)
    elif False:
        send(acc, h2acceptstop())
        h2_srv_mgr_drain()
        net.acr_tcp_close(lfd)
        stop_all_srv_conns(map_keys(conns))
        send(reply_to, h2mgrstopped(mself))
        return sym("stopped")
    else:
        return None

# Start a multiplexed HTTP/2 (h2c) server with explicit max request body and max concurrent streams.
# !caps: (!io !actors !e)
def acr_h2__acr_h2_start_opts(port: int, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap], max_body: int, max_streams: int) -> AcrH2__H2Server | None:
    __xar_t18_tmp933 = net.acr_tcp_listen_opt(port)
    if (__xar_t18_tmp933 is None):
        return None
    else:
        lp = __xar_t18_tmp933
        lfd = head(lp)
        bport = tail(lp)
        mgr = spawn(
            (lambda : (
                lambda mself:
                    (
                        lambda acc:
                            acr_h2__h2_srv_mgr_loop(handler, lfd, max_body, max_streams, acc, {})
                    )(spawn((lambda : h2_accept_loop(lfd, mself)), None))
            )(self())),
            None
        )
        return acr_h2__make_h2server(lfd, bport, mgr)

# Start a multiplexed HTTP/2 (h2c) server on port (0 for ephemeral) with handler and default bounds.
# !caps: (!io !actors !e)
def acr_h2__acr_h2_start(port: int, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap]) -> AcrH2__H2Server | None:
    return acr_h2__acr_h2_start_opts(port, handler, acr_h2__acr_h2_default_max_body(), 128)

# Alias for acr-h2-start matching acr_http/acr_ws naming conventions.
# !caps: (!io !actors !e)
def acr_h2__acr_h2_serve(port: int, handler: Callable[[AcrH2__H2ReqMap], AcrH2__H2RespMap]) -> AcrH2__H2Server | None:
    return acr_h2__acr_h2_start(port, handler)

# Return the bound TCP port of a running H2Server.
def acr_h2__acr_h2_port(srv: AcrH2__H2Server) -> int:
    return acr_h2__h2server_port(srv)

# Stop a running H2Server: the manager stops the accepter, closes late descriptors and the
# listener, and notifies active connections before confirming.
# !caps: (!io !actors)
def acr_h2__acr_h2_stop(srv: AcrH2__H2Server) -> bool:
    me = self()
    mgr = acr_h2__h2server_mgr(srv)
    send(mgr, h2mgrstop(me))
    __xar_msg = recv_timeout(10000)  # recv-match
    if __xar_msg is None:
        return None
    else:
        __xar_m = __xar_msg[1]
        if (False and al_equal(from_, mgr)):
            return True
        else:
            return None

# Fail all pending client streams with res.
# local
# !caps: !actors
def acr_h2__fail_all_cli_streams(streams: dict[int, AcrH2__H2CliStream], ks: list[int], cself: Pid[AcrH2__H2ClientCmd], res: AcrH2__H2Result) -> bool:
    if (ks is None):
        return True
    else:
        sid = head(ks)
        st = streams.get(sid)
        send(acr_h2__h2clistream_reply_to(st), AcrH2__H2StreamDone(cself, sid, res))
        return acr_h2__fail_all_cli_streams(streams, tail(ks), cself, res)

# Fail all queued (never sent) client requests with res.
# local
# !caps: !actors
def acr_h2__fail_cli_queue(q: list[AcrH2__H2CliQueued], cself: Pid[AcrH2__H2ClientCmd], res: AcrH2__H2Result) -> bool:
    if (q is None):
        return True
    else:
        item = head(q)
        send(
            acr_h2__h2cliqueued_reply_to(item),
            AcrH2__H2StreamDone(cself, acr_h2__h2cliqueued_sid(item), res)
        )
        return acr_h2__fail_cli_queue(tail(q), cself, res)

# Fail every live PING waiter with a nil answer.
# local
# !caps: !actors
def acr_h2__fail_all_ping_waiters(waiters: dict[str, AcrH2__H2PingWait], ks: list[str], cself: Pid[AcrH2__H2ClientCmd]) -> bool:
    if (ks is None):
        return True
    else:
        w = waiters.get(head(ks))
        __xar_t18_tmp933 = acr_h2__h2pingwait_reply_to(w)
        if (__xar_t18_tmp933 is None):
            None
        else:
            rt = __xar_t18_tmp933
            send(rt, AcrH2__H2PingAns(cself, acr_h2__h2pingwait_token(w), None))
        return acr_h2__fail_all_ping_waiters(waiters, tail(ks), cself)

# Fail every stream, queued request, and PING waiter of a client connection.
# local
# !caps: !actors
def acr_h2__cli_fail_everything(cs: AcrH2__H2CliState, res: AcrH2__H2Result) -> bool:
    cself = self()
    streams = acr_h2__h2clistate_streams(cs)
    pings = acr_h2__h2clistate_pings(cs)
    acr_h2__fail_all_cli_streams(streams, map_keys(streams), cself, res)
    acr_h2__fail_cli_queue(acr_h2__h2clistate_queue(cs), cself, res)
    return acr_h2__fail_all_ping_waiters(pings, map_keys(pings), cself)

# Tell this connection's reader to exit, so a reader parked on credit never outlives its
# coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
# local
# !caps: !actors
def acr_h2__cli_wake_reader(cs: AcrH2__H2CliState) -> bool:
    send(acr_h2__h2clistate_reader(cs), h2rdstop())
    return True

# Send a connection error GOAWAY, fail everything, and end the coordinator (nil result).
# local
# !caps: !actors
def acr_h2__cli_fatal(cs: AcrH2__H2CliState, code: int, detail: str) -> AcrH2__H2CliState | None:
    send(acr_h2__h2clistate_writer(cs), h2wgoawayandclose(0, code, detail, None))
    acr_h2__cli_wake_reader(cs)
    acr_h2__cli_fail_everything(cs, AcrH2__H2Err(detail))
    return None

# Hand one control reply (PING ACK / SETTINGS ACK) to the writer under bounded credit; past
# acr-h2-max-pending-ctl unflushed replies or acr-h2-max-ctl-frames control frames from this server,
# answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the connection rather than queueing without bound.
# local
# !caps: !actors
def acr_h2__cli_ctl_reserve(cs: AcrH2__H2CliState) -> AcrH2__H2CliState | None:
    nrecv = al_wrap((acr_h2__h2clistate_ctl_recv(cs) + 1))
    if ((acr_h2__h2clistate_ctl_pending(cs) >= acr_h2__acr_h2_max_pending_ctl()) or
        (nrecv > acr_h2__acr_h2_max_ctl_frames())):
        return acr_h2__cli_fatal(cs, 11, "control frame flood")
    else:
        return acr_h2__h2clistate_with_ctl_recv(
            acr_h2__h2clistate_with_ctl_pending(cs, al_wrap((acr_h2__h2clistate_ctl_pending(cs) + 1))),
            nrecv
        )

# Queue one reserved control reply for the writer.
# local
# !caps: !actors
def acr_h2__cli_ctl_emit(cs: AcrH2__H2CliState, wire: str) -> AcrH2__H2CliState:
    send(acr_h2__h2clistate_writer(cs), h2wsendctl(wire))
    return cs

# Reserve credit for one control reply and queue it.
# local
# !caps: !actors
def acr_h2__cli_send_ctl(cs: AcrH2__H2CliState, wire: str) -> AcrH2__H2CliState | None:
    __xar_t18_tmp933 = acr_h2__cli_ctl_reserve(cs)
    if (__xar_t18_tmp933 is None):
        return None
    else:
        res = __xar_t18_tmp933
        return acr_h2__cli_ctl_emit(res, wire)

# Count one consumed frame and refill the reader's credit window in batches.
# local
# !caps: !actors
def acr_h2__cli_grant_credit(cs: AcrH2__H2CliState) -> AcrH2__H2CliState:
    n = al_wrap((acr_h2__h2clistate_rd_consumed(cs) + 1))
    if (n < reader_refill()):
        return acr_h2__h2clistate_with_rd_consumed(cs, n)
    else:
        send(acr_h2__h2clistate_reader(cs), h2rdcredit(n))
        return acr_h2__h2clistate_with_rd_consumed(cs, 0)

# Send queued requests while the peer's MAX_CONCURRENT_STREAMS allows more open streams.
# local
# !caps: !actors
def acr_h2__cli_dispatch(cs: AcrH2__H2CliState) -> AcrH2__H2CliState:
    q = acr_h2__h2clistate_queue(cs)
    streams = acr_h2__h2clistate_streams(cs)
    if ((q is None) or
        al_truthy(acr_h2__h2clistate_goaway_recvd(cs)) or
        (al_len(streams) >= acr_h2__h2clistate_peer_max_streams(cs))):
        return cs
    else:
        item = head(q)
        sid = acr_h2__h2cliqueued_sid(item)
        st = acr_h2__make_h2clistream(
            acr_h2__h2cliqueued_reply_to(item),
            acr_h2__h2cliqueued_method(item),
            0,
            {},
            None,
            0,
            -1,
            65535,
            0,
            None,
            0
        )
        send(
            acr_h2__h2clistate_writer(cs),
            h2wsendreq(
                sid,
                acr_h2__h2cliqueued_method(item),
                acr_h2__h2cliqueued_path(item),
                acr_h2__h2clistate_scheme(cs),
                acr_h2__h2clistate_authority(cs),
                acr_h2__h2cliqueued_headers(item),
                acr_h2__h2cliqueued_body(item)
            )
        )
        return acr_h2__cli_dispatch(acr_h2__h2clistate_with_last_sent(
            acr_h2__h2clistate_with_streams(
                acr_h2__h2clistate_with_queue(cs, tail(q)),
                map_put(streams, sid, st)
            ),
            sid
        ))

# Complete stream sid with res, dropping any unsent upload body in the writer and freeing its slot.
# local
# !caps: !actors
def acr_h2__cli_stream_done(cs: AcrH2__H2CliState, sid: int, res: AcrH2__H2Result) -> AcrH2__H2CliState:
    st = acr_h2__h2clistate_streams(cs).get(sid)
    send(acr_h2__h2clistate_writer(cs), h2wcancelstream(sid))
    send(acr_h2__h2clistream_reply_to(st), AcrH2__H2StreamDone(self(), sid, res))
    return acr_h2__cli_dispatch(acr_h2__h2clistate_with_streams(cs, map_del(acr_h2__h2clistate_streams(cs), sid)))

# Reset stream sid with err-code and fail its caller with an H2Err detail.
# local
# !caps: !actors
def acr_h2__cli_stream_error(cs: AcrH2__H2CliState, sid: int, err_code: int, detail: str) -> AcrH2__H2CliState:
    send(acr_h2__h2clistate_writer(cs), h2wcancelandreset(sid, err_code))
    return acr_h2__cli_stream_done(cs, sid, AcrH2__H2Err(detail))

# Return t when sid is a stream this client never sent (or an even server-initiated ID).
# local
def acr_h2__cli_idle_p(cs: AcrH2__H2CliState, sid: int) -> bool:
    return (al_bool(al_num_eq((sid & 1), 0)) or al_bool((sid > acr_h2__h2clistate_last_sent(cs))))

# HEAD, 204 and 304 cannot carry content, regardless of their advertised length.
# local
def acr_h2__cli_bodyless_p(st: AcrH2__H2CliStream) -> bool:
    return (
        al_equal(acr_h2__h2clistream_method(st), "HEAD") or
        (
            al_bool(al_num_eq(acr_h2__h2clistream_status(st), 204)) or
            al_bool(al_num_eq(acr_h2__h2clistream_status(st), 304))
        )
    )

# Only responses that can carry content must match a declared length.
# local
def acr_h2__cli_clen_enforced(st: AcrH2__H2CliStream) -> bool:
    return (
        al_bool((not al_truthy(acr_h2__cli_bodyless_p(st)))) and
        al_bool((acr_h2__h2clistream_clen(st) >= 0))
    )

# Finish stream sid with H2Ok after verifying the received body against content-length.
# Cancel any still-open upload on sid (e.g. early trailers-only rejection) so the writer drops it.
# local
# !caps: !actors
def acr_h2__cli_complete(cs: AcrH2__H2CliState, sid: int, st: AcrH2__H2CliStream, trailers: dict[str, str]) -> AcrH2__H2CliState:
    if (al_truthy(acr_h2__cli_clen_enforced(st)) and
        (not al_num_eq(acr_h2__h2clistream_clen(st), acr_h2__h2clistream_recv_bytes(st)))):
        return acr_h2__cli_stream_error(cs, sid, 1, "content-length mismatch")
    else:
        send(acr_h2__h2clistate_writer(cs), h2wresetifopen(sid, 8))
        return acr_h2__cli_stream_done(cs, sid, AcrH2__H2Ok(
            acr_h2__h2clistream_status(st),
            acr_h2__h2clistream_headers(st),
            bytes_concat(reverse(acr_h2__h2clistream_body_chunks(st))),
            sid,
            trailers
        ))

# Handle the response HEADERS block: validate pseudo-headers, skip interim 1xx, and complete or record it.
# local
# !caps: !actors
def acr_h2__cli_on_response_headers(cs: AcrH2__H2CliState, sid: int, st: AcrH2__H2CliStream, pairs: list[tuple[str, str]], es: bool) -> AcrH2__H2CliState:
    ph = parse_header_block(pairs, 1)
    status = h2parsedheaders_status(ph)
    if (not al_equal(h2parsedheaders_err(ph), "")):
        return acr_h2__cli_stream_error(cs, sid, 1, ("malformed response headers: " + h2parsedheaders_err(ph)))
    elif (status < 200):
        if (al_truthy(es) or al_num_eq(status, 101)):
            return acr_h2__cli_stream_error(cs, sid, 1, "invalid interim response")
        elif (acr_h2__h2clistream_interim(st) >= 8):
            return acr_h2__cli_stream_error(cs, sid, 11, "too many interim responses")
        else:
            return acr_h2__h2clistate_with_streams(
                cs,
                map_put(acr_h2__h2clistate_streams(cs), sid, acr_h2__h2clistream_with_interim(st, al_wrap((acr_h2__h2clistream_interim(st) + 1))))
            )
    else:
        st1 = acr_h2__make_h2clistream(
            acr_h2__h2clistream_reply_to(st),
            acr_h2__h2clistream_method(st),
            status,
            h2parsedheaders_headers(ph),
            acr_h2__h2clistream_body_chunks(st),
            acr_h2__h2clistream_recv_bytes(st),
            h2parsedheaders_clen(ph),
            acr_h2__h2clistream_recv_win(st),
            acr_h2__h2clistream_recv_consumed(st),
            True,
            acr_h2__h2clistream_interim(st)
        )
        if al_truthy(es):
            return acr_h2__cli_complete(cs, sid, st1, {})
        else:
            return acr_h2__h2clistate_with_streams(cs, map_put(acr_h2__h2clistate_streams(cs), sid, st1))

# Handle trailing HEADERS: they must end the stream and hold no pseudo-headers.
# local
# !caps: !actors
def acr_h2__cli_on_trailers(cs: AcrH2__H2CliState, sid: int, st: AcrH2__H2CliStream, pairs: list[tuple[str, str]], es: bool) -> AcrH2__H2CliState:
    ph = parse_header_block(pairs, 2)
    if (not al_truthy(es)):
        return acr_h2__cli_stream_error(cs, sid, 1, "trailers without END_STREAM")
    elif (not al_equal(h2parsedheaders_err(ph), "")):
        return acr_h2__cli_stream_error(cs, sid, 1, ("malformed trailers: " + h2parsedheaders_err(ph)))
    else:
        return acr_h2__cli_complete(cs, sid, st, h2parsedheaders_headers(ph))

# Decode a complete client header block (HPACK state stays in sync for closed streams too).
# local
# !caps: !actors
def acr_h2__cli_finish_headers(cs: AcrH2__H2CliState, sid: int, hblock: str, es: bool) -> AcrH2__H2CliState | None:
    __xar_m = hp.hpack_decode_block(acr_h2__h2clistate_hpack(cs), hblock)
    if False:
        return acr_h2__cli_fatal(cs, 9, detail)
    elif False:
        cs1 = acr_h2__h2clistate_with_hpack(cs, hpack1)
        if (not (sid in acr_h2__h2clistate_streams(cs1))):
            return cs1
        else:
            st = acr_h2__h2clistate_streams(cs1).get(sid)
            if al_truthy(acr_h2__h2clistream_headers_done(st)):
                return acr_h2__cli_on_trailers(cs1, sid, st, pairs, es)
            else:
                return acr_h2__cli_on_response_headers(cs1, sid, st, pairs, es)
    else:
        return None

# Clear any pending CONTINUATION accumulation.
# local
def acr_h2__cli_clear_cont(cs: AcrH2__H2CliState) -> AcrH2__H2CliState:
    return acr_h2__h2clistate_with_cont_es(
        acr_h2__h2clistate_with_cont_chunks(acr_h2__h2clistate_with_cont_sid(cs, 0), None),
        None
    )

# Handle a CONTINUATION frame while a header block is open on cont-sid.
# local
# !caps: !actors
def acr_h2__cli_on_continuation(cs: AcrH2__H2CliState, frame: AcrH2__H2Frame) -> AcrH2__H2CliState | None:
    cont_sid = acr_h2__h2clistate_cont_sid(cs)
    if ((not al_num_eq(acr_h2__h2frame_ftype(frame), 9)) or
        (not al_num_eq(acr_h2__h2frame_stream_id(frame), cont_sid))):
        return acr_h2__cli_fatal(cs, 1, "expected CONTINUATION frame")
    else:
        chunks1 = cons(acr_h2__h2frame_payload(frame), acr_h2__h2clistate_cont_chunks(cs))
        eh = al_bool((not al_num_eq((acr_h2__h2frame_flags(frame) & 4), 0)))
        if al_truthy(header_block_too_big(chunks1)):
            return acr_h2__cli_fatal(cs, 11, "header block too large")
        elif (not al_truthy(eh)):
            return acr_h2__h2clistate_with_cont_chunks(cs, chunks1)
        else:
            return acr_h2__cli_finish_headers(acr_h2__cli_clear_cont(cs), cont_sid, bytes_concat(reverse(chunks1)), acr_h2__h2clistate_cont_es(cs))

# Handle DATA: enforce flow control, frame order, body rules and length, and complete on END_STREAM.
# local
# !caps: !actors
def acr_h2__cli_on_data(cs: AcrH2__H2CliState, frame: AcrH2__H2Frame) -> AcrH2__H2CliState | None:
    sid = acr_h2__h2frame_stream_id(frame)
    flags = acr_h2__h2frame_flags(frame)
    payload = acr_h2__h2frame_payload(frame)
    flen = al_len(payload)
    writer = acr_h2__h2clistate_writer(cs)
    conn_win = acr_h2__h2clistate_conn_win(cs)
    if (flen > conn_win):
        return acr_h2__cli_fatal(cs, 3, "connection receive window exceeded")
    else:
        cwin1 = al_wrap((conn_win - flen))
        ccons1 = al_wrap((acr_h2__h2clistate_conn_consumed(cs) + flen))
        upd_c = al_bool((ccons1 >= 16384))
        cs1 = acr_h2__h2clistate_with_conn_consumed(
            acr_h2__h2clistate_with_conn_win(cs, (al_wrap((cwin1 + ccons1)) if al_truthy(upd_c) else cwin1)),
            (0 if al_truthy(upd_c) else ccons1)
        )
        if al_truthy(upd_c):
            send(writer, h2wsendraw(acr_h2__acr_h2_frame_window_update(0, ccons1)))
        if al_truthy(acr_h2__cli_idle_p(cs1, sid)):
            return acr_h2__cli_fatal(cs1, 1, "DATA on idle stream")
        elif (not (sid in acr_h2__h2clistate_streams(cs1))):
            return cs1
        else:
            st = acr_h2__h2clistate_streams(cs1).get(sid)
            data = hp.strip_data_padding(flags, payload)
            nbytes = al_wrap((acr_h2__h2clistream_recv_bytes(st) + al_len(data)))
            es = al_bool((not al_num_eq((flags & 1), 0)))
            chunks1 = (
                acr_h2__h2clistream_body_chunks(st)
                if al_num_eq(al_len(data), 0)
                else cons(data, acr_h2__h2clistream_body_chunks(st))
            )
            swin1 = al_wrap((acr_h2__h2clistream_recv_win(st) - flen))
            scons1 = al_wrap((acr_h2__h2clistream_recv_consumed(st) + flen))
            upd_s = (al_bool((not al_truthy(es))) and al_bool((scons1 >= 16384)))
            st1 = acr_h2__make_h2clistream(
                acr_h2__h2clistream_reply_to(st),
                acr_h2__h2clistream_method(st),
                acr_h2__h2clistream_status(st),
                acr_h2__h2clistream_headers(st),
                chunks1,
                nbytes,
                acr_h2__h2clistream_clen(st),
                (al_wrap((swin1 + scons1)) if al_truthy(upd_s) else swin1),
                (0 if al_truthy(upd_s) else scons1),
                True,
                acr_h2__h2clistream_interim(st)
            )
            if (not al_truthy(acr_h2__h2clistream_headers_done(st))):
                return acr_h2__cli_stream_error(cs1, sid, 1, "DATA before response HEADERS")
            elif (flen > acr_h2__h2clistream_recv_win(st)):
                return acr_h2__cli_stream_error(cs1, sid, 3, "stream flow control error")
            elif ((al_len(data) > 0) and al_truthy(acr_h2__cli_bodyless_p(st))):
                return acr_h2__cli_stream_error(cs1, sid, 1, "DATA on bodyless response")
            elif (nbytes > acr_h2__h2clistate_max_body(cs1)):
                return acr_h2__cli_stream_error(cs1, sid, 8, "response body exceeds max-body")
            elif (al_truthy(acr_h2__cli_clen_enforced(st)) and (nbytes > acr_h2__h2clistream_clen(st))):
                return acr_h2__cli_stream_error(cs1, sid, 1, "content-length mismatch")
            elif al_truthy(es):
                return acr_h2__cli_complete(cs1, sid, st1, {})
            else:
                if al_truthy(upd_s):
                    send(writer, h2wsendraw(acr_h2__acr_h2_frame_window_update(sid, scons1)))
                return acr_h2__h2clistate_with_streams(cs1, map_put(acr_h2__h2clistate_streams(cs1), sid, st1))

# Handle a non-ACK SETTINGS frame from the server, including SETTINGS_MAX_CONCURRENT_STREAMS.
# local
# !caps: !actors
def acr_h2__cli_on_settings(cs: AcrH2__H2CliState, payload: str) -> AcrH2__H2CliState | None:
    ht0 = acr_h2__h2clistate_peer_hdr_tbl(cs)
    iw0 = acr_h2__h2clistate_peer_init_win(cs)
    sv = hp.parse_settings_for_role(
        payload,
        0,
        al_len(payload),
        hp.make_h2settingsvals(
            True,
            0,
            ht0,
            iw0,
            acr_h2__h2clistate_peer_max_frame(cs),
            acr_h2__h2clistate_peer_max_streams(cs),
            ht0,
            iw0
        ),
        True
    )
    if (not al_truthy(hp.h2settingsvals_ok(sv))):
        return acr_h2__cli_fatal(cs, hp.h2settingsvals_err_code(sv), "invalid peer SETTINGS")
    else:
        __xar_t18_tmp933 = acr_h2__cli_ctl_reserve(cs)
        if (__xar_t18_tmp933 is None):
            return None
        else:
            acked = __xar_t18_tmp933
            writer = acr_h2__h2clistate_writer(acked)
            send(
                writer,
                h2wpeersettings(
                    hp.h2settingsvals_max_frame(sv),
                    hp.h2settingsvals_init_win(sv),
                    hp.h2settingsvals_hdr_tbl(sv),
                    hp.h2settingsvals_min_hdr_tbl(sv),
                    hp.h2settingsvals_peak_init_win(sv)
                )
            )
            acr_h2__cli_ctl_emit(acked, acr_h2__acr_h2_frame_settings_ack())
            return acr_h2__cli_dispatch(acr_h2__h2clistate_with_got_settings(
                acr_h2__h2clistate_with_peer_max_streams(
                    acr_h2__h2clistate_with_peer_hdr_tbl(
                        acr_h2__h2clistate_with_peer_init_win(
                            acr_h2__h2clistate_with_peer_max_frame(acked, hp.h2settingsvals_max_frame(sv)),
                            hp.h2settingsvals_init_win(sv)
                        ),
                        hp.h2settingsvals_hdr_tbl(sv)
                    ),
                    hp.h2settingsvals_max_streams(sv)
                ),
                True
            ))

# Fail streams above last-sid on GOAWAY, cancelling their outbound uploads in the writer.
# local
# !caps: !actors
def acr_h2__fail_streams_after_goaway(cs: AcrH2__H2CliState, ks: list[int], last_sid: int, res: AcrH2__H2Result) -> AcrH2__H2CliState:
    if (ks is None):
        return cs
    else:
        sid = head(ks)
        if (sid > last_sid):
            st = acr_h2__h2clistate_streams(cs).get(sid)
            send(acr_h2__h2clistate_writer(cs), h2wcancelstream(sid))
            send(acr_h2__h2clistream_reply_to(st), AcrH2__H2StreamDone(self(), sid, res))
            return acr_h2__fail_streams_after_goaway(acr_h2__h2clistate_with_streams(cs, map_del(acr_h2__h2clistate_streams(cs), sid)), tail(ks), last_sid, res)
        else:
            return acr_h2__fail_streams_after_goaway(cs, tail(ks), last_sid, res)

# Handle a GOAWAY frame: unprocessed streams and every queued request fail; no new streams open.
# local
# !caps: !actors
def acr_h2__cli_on_goaway(cs: AcrH2__H2CliState, payload: str) -> AcrH2__H2CliState:
    lsid = hp.read_u31_be(payload, 0)
    ecode = hp.read_u32_be(payload, 4)
    dbg = (al_sub(payload, 8, al_len(payload)) if (al_len(payload) > 8) else "")
    res = AcrH2__H2GoAwayErr(lsid, ecode, dbg)
    cs1 = acr_h2__fail_streams_after_goaway(cs, map_keys(acr_h2__h2clistate_streams(cs)), lsid, res)
    acr_h2__fail_cli_queue(acr_h2__h2clistate_queue(cs1), self(), res)
    return acr_h2__h2clistate_with_goaway_recvd(acr_h2__h2clistate_with_queue(cs1, None), True)

# Handle a PING frame: answer pings under bounded control credit and resolve the matching waiter of
# a PING ACK.
# local
# !caps: !actors
def acr_h2__cli_on_ping(cs: AcrH2__H2CliState, flags: int, payload: str) -> AcrH2__H2CliState | None:
    pings = acr_h2__h2clistate_pings(cs)
    if al_num_eq((flags & 1), 0):
        return acr_h2__cli_send_ctl(cs, acr_h2__acr_h2_frame_ping(payload, True))
    elif (not (payload in pings)):
        return cs
    else:
        w = pings.get(payload)
        __xar_t18_tmp933 = acr_h2__h2pingwait_reply_to(w)
        if (__xar_t18_tmp933 is None):
            None
        else:
            rt = __xar_t18_tmp933
            send(rt, AcrH2__H2PingAns(self(), acr_h2__h2pingwait_token(w), payload))
        return acr_h2__h2clistate_with_pings(cs, map_del(pings, payload))

# Dispatch one validated incoming frame on a client connection; nil ends the connection.
# local
# !caps: !actors
def acr_h2__cli_on_frame(cs: AcrH2__H2CliState, frame: AcrH2__H2Frame) -> AcrH2__H2CliState | None:
    ftype = acr_h2__h2frame_ftype(frame)
    flags = acr_h2__h2frame_flags(frame)
    sid = acr_h2__h2frame_stream_id(frame)
    payload = acr_h2__h2frame_payload(frame)
    writer = acr_h2__h2clistate_writer(cs)
    if (acr_h2__h2clistate_cont_sid(cs) > 0):
        return acr_h2__cli_on_continuation(cs, frame)
    elif ((not al_truthy(acr_h2__h2clistate_got_settings(cs))) and
        (not (al_num_eq(ftype, 4) and al_num_eq((flags & 1), 0)))):
        return acr_h2__cli_fatal(cs, 1, "first server frame must be SETTINGS")
    elif al_num_eq(ftype, 9):
        return acr_h2__cli_fatal(cs, 1, "unexpected CONTINUATION frame")
    elif al_num_eq(ftype, 4):
        if (not al_num_eq((flags & 1), 0)):
            return cs
        else:
            return acr_h2__cli_on_settings(cs, payload)
    elif al_num_eq(ftype, 6):
        return acr_h2__cli_on_ping(cs, flags, payload)
    elif al_num_eq(ftype, 8):
        if ((not al_num_eq(sid, 0)) and al_truthy(acr_h2__cli_idle_p(cs, sid))):
            return acr_h2__cli_fatal(cs, 1, "WINDOW_UPDATE on idle stream")
        else:
            send(writer, h2wwindowupdate(sid, hp.read_u31_be(payload, 0)))
            return cs
    elif al_num_eq(ftype, 3):
        if al_truthy(acr_h2__cli_idle_p(cs, sid)):
            return acr_h2__cli_fatal(cs, 1, "RST_STREAM on idle stream")
        elif (sid in acr_h2__h2clistate_streams(cs)):
            send(writer, h2wcancelstream(sid))
            return acr_h2__cli_stream_done(cs, sid, AcrH2__H2StreamReset(sid, hp.read_u32_be(payload, 0)))
        else:
            return cs
    elif al_num_eq(ftype, 7):
        return acr_h2__cli_on_goaway(cs, payload)
    elif al_num_eq(ftype, 5):
        return acr_h2__cli_fatal(cs, 1, "PUSH_PROMISE received with ENABLE_PUSH=0")
    elif al_num_eq(ftype, 1):
        if al_truthy(acr_h2__cli_idle_p(cs, sid)):
            return acr_h2__cli_fatal(cs, 1, "HEADERS on idle stream")
        else:
            frag = hp.strip_headers_envelope(flags, payload)
            es = al_bool((not al_num_eq((flags & 1), 0)))
            eh = al_bool((not al_num_eq((flags & 4), 0)))
            if (not al_truthy(eh)):
                return acr_h2__h2clistate_with_cont_es(
                    acr_h2__h2clistate_with_cont_chunks(acr_h2__h2clistate_with_cont_sid(cs, sid), [frag]),
                    es
                )
            else:
                return acr_h2__cli_finish_headers(cs, sid, frag, es)
    elif al_num_eq(ftype, 0):
        return acr_h2__cli_on_data(cs, frame)
    else:
        return cs

# Queue a new request with the next stream ID (sent as soon as a concurrency slot is free).
# local
# !caps: !actors
def acr_h2__cli_on_req(cs: AcrH2__H2CliState, reply_to: Pid[AcrH2__H2ClientReply], method: str, path: str, headers: dict[str, str], body: str) -> AcrH2__H2CliState:
    sid = acr_h2__h2clistate_next_sid(cs)
    cself = self()
    if (al_truthy(acr_h2__h2clistate_goaway_recvd(cs)) or
        (sid > 2147483647) or
        (al_len(acr_h2__h2clistate_queue(cs)) >= 4096)):
        send(reply_to, AcrH2__H2StreamStarted(cself, -1))
        return cs
    else:
        send(reply_to, AcrH2__H2StreamStarted(cself, sid))
        return acr_h2__cli_dispatch(acr_h2__h2clistate_with_next_sid(
            acr_h2__h2clistate_with_queue(
                cs,
                append(
                    acr_h2__h2clistate_queue(cs),
                    [acr_h2__make_h2cliqueued(sid, reply_to, method, path, headers, body)]
                )
            ),
            al_wrap((sid + 2))
        ))

# Return t when q holds a queued request for sid.
# local
def acr_h2__cli_queue_has(q: list[AcrH2__H2CliQueued], sid: int) -> bool:
    if (q is None):
        return None
    elif al_num_eq(acr_h2__h2cliqueued_sid(head(q)), sid):
        return True
    else:
        return acr_h2__cli_queue_has(tail(q), sid)

# Remove the queued request for sid from q.
# local
def acr_h2__cli_queue_remove(q: list[AcrH2__H2CliQueued], sid: int, acc: list[AcrH2__H2CliQueued]) -> list[AcrH2__H2CliQueued]:
    if (q is None):
        return reverse(acc)
    elif al_num_eq(acr_h2__h2cliqueued_sid(head(q)), sid):
        return acr_h2__cli_queue_remove(tail(q), sid, acc)
    else:
        return acr_h2__cli_queue_remove(tail(q), sid, cons(head(q), acc))

# Cancel stream sid locally: RST_STREAM an open stream, or drop a queued (never sent) request.
# local
# !caps: !actors
def acr_h2__cli_cancel_stream(cs: AcrH2__H2CliState, sid: int, err_code: int) -> AcrH2__H2CliState:
    if (sid in acr_h2__h2clistate_streams(cs)):
        send(acr_h2__h2clistate_writer(cs), h2wcancelandreset(sid, err_code))
        return acr_h2__cli_dispatch(acr_h2__h2clistate_with_streams(cs, map_del(acr_h2__h2clistate_streams(cs), sid)))
    else:
        return acr_h2__h2clistate_with_queue(cs, acr_h2__cli_queue_remove(acr_h2__h2clistate_queue(cs), sid, None))

# Find the payload key of the oldest stale (timed-out, reply-to=nil) PING entry, or nil if none.
# local
def acr_h2__cli_oldest_stale_ping(pings: dict[str, AcrH2__H2PingWait], ks: list[str], best_k: str | None, best_tok: int) -> str | None:
    if (ks is None):
        return best_k
    else:
        k = head(ks)
        w = pings.get(k)
        tok = acr_h2__h2pingwait_token(w)
        if ((acr_h2__h2pingwait_reply_to(w) is None) and ((best_k is None) or (tok < best_tok))):
            return acr_h2__cli_oldest_stale_ping(pings, tail(ks), k, tok)
        else:
            return acr_h2__cli_oldest_stale_ping(pings, tail(ks), best_k, best_tok)

# Register a PING waiter; refuses any payload already in the 64-slot table (live or stale) to
# prevent ACK aliasing, and refuses when all 64 slots hold live waiters. When full for a distinct
# fresh payload, evicts the oldest stale timed-out entry so transient timeouts cannot wedge PINGs.
# local
# !caps: !actors
def acr_h2__cli_on_ping_req(cs: AcrH2__H2CliState, reply_to: Pid[AcrH2__H2ClientReply], opaque8: str) -> AcrH2__H2CliState:
    pings0 = acr_h2__h2clistate_pings(cs)
    cself = self()
    tok = acr_h2__h2clistate_ping_seq(cs)
    evict = (
        acr_h2__cli_oldest_stale_ping(pings0, map_keys(pings0), None, 0)
        if ((not (opaque8 in pings0)) and (al_len(pings0) >= 64))
        else None
    )
    pings = (pings0 if (evict is None) else map_del(pings0, evict))
    if ((opaque8 in pings) or (al_len(pings) >= 64)):
        send(reply_to, AcrH2__H2PingStarted(cself, -1))
        return cs
    else:
        send(acr_h2__h2clistate_writer(cs), h2wsendraw(acr_h2__acr_h2_frame_ping(opaque8, None)))
        send(reply_to, AcrH2__H2PingStarted(cself, tok))
        return acr_h2__h2clistate_with_ping_seq(
            acr_h2__h2clistate_with_pings(cs, map_put(pings, opaque8, acr_h2__make_h2pingwait(tok, reply_to))),
            al_wrap((tok + 1))
        )

# Mark the waiter holding token as stale so its late ACK is absorbed without answering anyone.
# local
def acr_h2__cli_ping_cancel_loop(pings: dict[str, AcrH2__H2PingWait], ks: list[str], tok: int) -> dict[str, AcrH2__H2PingWait]:
    if (ks is None):
        return pings
    else:
        w = pings.get(head(ks))
        if al_num_eq(acr_h2__h2pingwait_token(w), tok):
            return map_put(pings, head(ks), acr_h2__make_h2pingwait(tok, None))
        else:
            return acr_h2__cli_ping_cancel_loop(pings, tail(ks), tok)

# Client connection coordinator loop: multiplexes streams, flow control, PING, RST_STREAM, and GOAWAY.
# local
# !caps: !actors
def acr_h2__h2_cli_coord_loop(cs: AcrH2__H2CliState) -> str:
    cself = self()
    writer = acr_h2__h2clistate_writer(cs)
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrH2__H2CliReq(reply_to, method, path, headers, body):
            return acr_h2__h2_cli_coord_loop(acr_h2__cli_on_req(cs, reply_to, method, path, headers, body))
        case AcrH2__H2CliPing(reply_to, opaque8):
            return acr_h2__h2_cli_coord_loop(acr_h2__cli_on_ping_req(cs, reply_to, opaque8))
        case AcrH2__H2CliPingCancel(tok):
            pings = acr_h2__h2clistate_pings(cs)
            return acr_h2__h2_cli_coord_loop(acr_h2__h2clistate_with_pings(cs, acr_h2__cli_ping_cancel_loop(pings, map_keys(pings), tok)))
        case AcrH2__H2CliReset(reply_to, sid, err_code):
            known = (
                True
                if (sid in acr_h2__h2clistate_streams(cs))
                else acr_h2__cli_queue_has(acr_h2__h2clistate_queue(cs), sid)
            )
            send(reply_to, AcrH2__H2ResetAns(cself, known))
            return acr_h2__h2_cli_coord_loop(acr_h2__cli_cancel_stream(cs, sid, err_code))
        case AcrH2__H2CliCancel(sid):
            return acr_h2__h2_cli_coord_loop(acr_h2__cli_cancel_stream(cs, sid, 8))
        case AcrH2__H2CliWriterEv(sid, kind):
            if (al_num_eq(kind, 1) and (sid in acr_h2__h2clistate_streams(cs))):
                return acr_h2__h2_cli_coord_loop(acr_h2__cli_stream_done(cs, sid, AcrH2__H2StreamReset(sid, 3)))
            else:
                return acr_h2__h2_cli_coord_loop(cs)
        case AcrH2__H2CliCtlAck():
            return acr_h2__h2_cli_coord_loop(acr_h2__h2clistate_with_ctl_pending(
                cs,
                hp.fx_max(0, al_wrap((acr_h2__h2clistate_ctl_pending(cs) - 1)))
            ))
        case AcrH2__H2CliClose(reply_to):
            monitor(writer)
            send(writer, h2wgoawayandclose(0, 0, "client close", None))
            closed_ok = (
                lambda __xar_msg_2:
                    (
                        None
                        if (__xar_msg_2 is None)
                        else (
                            lambda __xar_m:
                                (
                                    (lambda p: True)(head(tail(__xar_m)))
                                    if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, writer))(head(tail(__xar_m))))
                                    else None
                                )
                        )(__xar_msg_2[1])
                    )
            )(recv_timeout(2000))
            acr_h2__cli_wake_reader(cs)
            acr_h2__cli_fail_everything(cs, AcrH2__H2Err("client closed"))
            send(reply_to, AcrH2__H2CloseAns(cself, closed_ok))
            return sym("closed")
        case AcrH2__H2CliInEof():
            send(writer, h2wstop(None))
            acr_h2__cli_wake_reader(cs)
            acr_h2__cli_fail_everything(cs, AcrH2__H2Err("connection closed"))
            return sym("eof")
        case AcrH2__H2CliInErr(code, detail):
            send(writer, h2wgoawayandclose(0, code, detail, None))
            acr_h2__cli_wake_reader(cs)
            acr_h2__cli_fail_everything(cs, AcrH2__H2Err(detail))
            return sym("proto-err")
        case AcrH2__H2CliInFrame(frame):
            __xar_t18_tmp933 = acr_h2__cli_on_frame(cs, frame)
            if (__xar_t18_tmp933 is None):
                return sym("closed")
            else:
                r = __xar_t18_tmp933
                return acr_h2__h2_cli_coord_loop(acr_h2__cli_grant_credit(r))

# Establish an HTTP/2 client connection over a transport with an explicit response body bound;
# the coordinator owns its writer (to receive stream lifecycle events) and reader.
# !caps: (!io !actors)
def acr_h2__acr_h2_connect_transport_opts(tr: AcrH2__H2Transport, authority: str, scheme: str, max_body: int) -> AcrH2__H2Client | None:
    init_wire = (acr_h2__acr_h2_preface() + acr_h2__acr_h2_frame_settings([cons(2, 0), cons(4, 65535), cons(5, 16384), cons(6, acr_h2__acr_h2_max_header_list())]))
    ok = acr_h2__transport_write_all(tr, init_wire, 10000)
    if (not al_truthy(ok)):
        acr_h2__transport_close(tr, 5000)
        return None
    else:
        coord = spawn(
            (lambda : (
                lambda cself:
                    (
                        lambda writer:
                            (
                                lambda reader:
                                    acr_h2__h2_cli_coord_loop(acr_h2__make_h2clistate(
                                        writer,
                                        reader,
                                        authority,
                                        scheme,
                                        1,
                                        0,
                                        acr_h2__acr_h2_hpack_new(4096),
                                        {},
                                        None,
                                        {},
                                        0,
                                        0,
                                        None,
                                        None,
                                        65535,
                                        0,
                                        65535,
                                        16384,
                                        4096,
                                        2147483647,
                                        None,
                                        None,
                                        max_body,
                                        0,
                                        0,
                                        0
                                    ))
                            )(spawn(
                                    (lambda : (acr_h2__transport_watch(tr), acr_h2__h2_cli_reader_loop(tr, "", 0, 16384, cself, acr_h2__acr_h2_reader_window()))[-1]),
                                    None
                                ))
                    )(spawn(
                            (lambda : acr_h2__h2_writer_loop(acr_h2__make_h2wstate(
                                tr,
                                acr_h2__acr_h2_hpack_new(4096),
                                65535,
                                65535,
                                16384,
                                {},
                                None,
                                None,
                                None,
                                cself,
                                outbuf_new(),
                                None
                            ))),
                            None
                        ))
            )(self())),
            None
        )
        return acr_h2__make_h2client(coord, authority, scheme)

# Establish an HTTP/2 client connection over an existing pluggable H2Transport (h2c or TLS ALPN h2).
# !caps: (!io !actors)
def acr_h2__acr_h2_connect_transport(tr: AcrH2__H2Transport, authority: str, scheme: str) -> AcrH2__H2Client | None:
    return acr_h2__acr_h2_connect_transport_opts(tr, authority, scheme, acr_h2__acr_h2_default_max_body())

# Connect a cleartext HTTP/2 (h2c) client to host:port with an explicit response body bound.
# !caps: (!io !actors)
def acr_h2__acr_h2_connect_opts(host: str, port: int, max_body: int) -> AcrH2__H2Client | None:
    __xar_t18_tmp933 = net.acr_tcp_connect_opt(host, port, 10000)
    if (__xar_t18_tmp933 is None):
        return None
    else:
        fd = __xar_t18_tmp933
        return acr_h2__acr_h2_connect_transport_opts(acr_h2__acr_h2_tcp_transport(fd), (host + ":" + str(port)), "http", max_body)

# Connect a cleartext HTTP/2 (h2c) client to host:port over ACR non-blocking TCP.
# !caps: (!io !actors)
def acr_h2__acr_h2_connect(host: str, port: int) -> AcrH2__H2Client | None:
    return acr_h2__acr_h2_connect_opts(host, port, acr_h2__acr_h2_default_max_body())

# Emit one liveness-sliced coordinator await helper (zero leaked monitors, drains final reply on exit).
# macro
def acr_h2__def_h2_coord_await(name, extra_params, extra_args, ret_ty, pat, guard, ok_expr, dead_expr, tmo_expr):
    return [sym("def-"), name, [[sym("coord"), [sym("pid"), sym("h2clientcmd")]], *extra_params, [sym("slice"), sym("i64")], [sym("rem"), sym("i64")]], sym("->"), ret_ty, sym("!actors"), [sym("let*"), [[sym("w"), [sym("cond"), [[sym("fx<="), sym("rem"), 0], 0], [[sym("fx<"), sym("rem"), sym("slice")], sym("rem")], [True, sym("slice")]]], [sym("got"), [sym("recv-match"), [pat, sym(":when"), guard, [sym("cons"), True, ok_expr]], [[sym(":after"), sym("w")], [sym("cons"), None, tmo_expr]]]]], [sym("cond"), [[sym("car"), sym("got")], [sym("cdr"), sym("got")]], [[sym("fx<="), [sym("fx-"), sym("rem"), sym("w")], 0], tmo_expr], [[sym("__acr_rt_pid_alive"), sym("coord")], [name, sym("coord"), *extra_args, [sym("if"), [sym("fx<"), sym("slice"), 250], [sym("fx*"), sym("slice"), 2], 500], [sym("fx-"), sym("rem"), sym("w")]]], [True, [sym("recv-match"), [pat, sym(":when"), guard, ok_expr], [[sym(":after"), 0], dead_expr]]]]]]

acr_h2__def_h2_coord_await(h2_await_started, None, None, i64, AcrH2__H2StreamStarted(from_, s), al_equal(from_, coord), s, -1, -1)

acr_h2__def_h2_coord_await(h2_await_done, sid(i64)(), sid(), acr_h2__h2result, AcrH2__H2StreamDone(from_, rsid, res), (al_equal(from_, coord) and al_bool(al_num_eq(rsid, sid))), res, AcrH2__H2Err("connection closed"), AcrH2__H2Err("request timeout"))

acr_h2__def_h2_coord_await(h2_await_reset, None, None, bool, AcrH2__H2ResetAns(from_, ok), al_equal(from_, coord), ok, None, None)

acr_h2__def_h2_coord_await(h2_await_ping_tok, None, None, i64, AcrH2__H2PingStarted(from_, tk), al_equal(from_, coord), tk, -1, -1)

acr_h2__def_h2_coord_await(h2_await_ping_ans, tok(i64)(), tok(), _p(str), AcrH2__H2PingAns(from_, tk, ans), (al_equal(from_, coord) and al_bool(al_num_eq(tk, tok))), ans, None, None)

# Start an asynchronous HTTP/2 request on client, returning its H2StreamHandle (sid -1 if closed/timeout).
# !caps: !actors
def acr_h2__acr_h2_request_async(client: AcrH2__H2Client, method: str, path: str, headers: dict[str, str], body: str) -> AcrH2__H2StreamHandle:
    return acr_h2__acr_h2_request_async_within(client, method, path, headers, body, 10000)

# acr-h2-request-async waiting at most admit-ms for the stream ID; fast-fails immediately when coord is dead.
# !caps: !actors
def acr_h2__acr_h2_request_async_within(client: AcrH2__H2Client, method: str, path: str, headers: dict[str, str], body: str, admit_ms: int) -> AcrH2__H2StreamHandle:
    coord = acr_h2__h2client_coord(client)
    if (not al_truthy(acr_h2____acr_rt_pid_alive(coord))):
        return acr_h2__make_h2streamhandle(-1, coord)
    else:
        send(coord, AcrH2__H2CliReq(self(), method, path, headers, body))
        return acr_h2__make_h2streamhandle(h2_await_started(coord, 25, hp.fx_max(admit_ms, 0)), coord)

# Wait up to timeout-ms for an asynchronous HTTP/2 stream handle to complete, fast-failing if coord dies.
# !caps: !actors
def acr_h2__acr_h2_await(handle: AcrH2__H2StreamHandle, timeout_ms: int) -> AcrH2__H2Result:
    sid = acr_h2__h2streamhandle_stream_id(handle)
    coord = acr_h2__h2streamhandle_coord(handle)
    if (sid < 0):
        return AcrH2__H2Err("stream failed to start")
    elif (not al_truthy(acr_h2____acr_rt_pid_alive(coord))):
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return AcrH2__H2Err("connection closed")
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH2__H2StreamDone(from_, rsid, res) if (al_equal(from_, coord) and al_num_eq(rsid, sid)):
                    return res
    else:
        return h2_await_done(coord, sid, 25, hp.fx_max(timeout_ms, 0))

# Perform a synchronous request with a deadline; on timeout the stream is cancelled (RST_STREAM CANCEL or dequeued).
# !caps: !actors
def acr_h2__acr_h2_request_timeout(client: AcrH2__H2Client, method: str, path: str, headers: dict[str, str], body: str, timeout_ms: int) -> AcrH2__H2Result:
    h = acr_h2__acr_h2_request_async(client, method, path, headers, body)
    r = acr_h2__acr_h2_await(h, timeout_ms)
    match r:
        case AcrH2__H2Err(d):
            if (al_equal(d, "request timeout") and (acr_h2__h2streamhandle_stream_id(h) >= 0)):
                send(acr_h2__h2streamhandle_coord(h), AcrH2__H2CliCancel(acr_h2__h2streamhandle_stream_id(h)))
            return r
        case _:
            return r

# Perform a synchronous HTTP/2 request on client (30 s deadline) and return its H2Result.
# !caps: !actors
def acr_h2__acr_h2_request(client: AcrH2__H2Client, method: str, path: str, headers: dict[str, str], body: str) -> AcrH2__H2Result:
    return acr_h2__acr_h2_request_timeout(client, method, path, headers, body, 30000)

# Cancel an active or queued client stream (RST_STREAM err-code); fast-fails immediately if coord is dead.
# !caps: !actors
def acr_h2__acr_h2_reset_stream(client: AcrH2__H2Client, stream_id: int, err_code: int) -> bool:
    coord = acr_h2__h2client_coord(client)
    if (not al_truthy(acr_h2____acr_rt_pid_alive(coord))):
        return None
    else:
        send(coord, AcrH2__H2CliReset(self(), stream_id, err_code))
        return h2_await_reset(coord, 25, 5000)

# Cancel a client stream like acr-h2-reset-stream with CANCEL (8) without waiting for an answer.
# !caps: !actors
def acr_h2__acr_h2_cancel_stream(client: AcrH2__H2Client, stream_id: int) -> bool:
    send(acr_h2__h2client_coord(client), AcrH2__H2CliCancel(stream_id))
    return True

# Send an HTTP/2 PING with an 8-byte opaque payload and wait up to timeout-ms for its ACK; fast-fails if coord died.
# !caps: !actors
def acr_h2__acr_h2_ping(client: AcrH2__H2Client, opaque8: str, timeout_ms: int) -> str | None:
    coord = acr_h2__h2client_coord(client)
    if ((not al_num_eq(al_len(opaque8), 8)) or (not al_truthy(acr_h2____acr_rt_pid_alive(coord)))):
        return None
    else:
        send(coord, AcrH2__H2CliPing(self(), opaque8))
        tok = h2_await_ping_tok(coord, 25, 5000)
        if (tok < 0):
            return None
        else:
            ans = h2_await_ping_ans(coord, tok, 25, hp.fx_max(timeout_ms, 0))
            if (ans is None):
                send(coord, AcrH2__H2CliPingCancel(tok))
                return None
            else:
                return ans

# Gracefully close an HTTP/2 client connection by sending GOAWAY(NO_ERROR) and closing transport.
# !caps: !actors
def acr_h2__acr_h2_close(client: AcrH2__H2Client) -> bool:
    me = self()
    coord = acr_h2__h2client_coord(client)
    if (not al_truthy(acr_h2____acr_rt_pid_alive(coord))):
        return None
    else:
        monitor(coord)
        send(coord, AcrH2__H2CliClose(me))
        __xar_msg = recv_timeout(5000)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH2__H2CloseAns(from_, ok) if al_equal(from_, coord):
                    __xar_msg_2 = recv_timeout(5000)  # recv-match
                    if __xar_msg_2 is None:
                        None
                    else:
                        __xar_m_2 = __xar_msg_2[1]
                        match __xar_m_2:
                            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, coord)):
                                True
                    return ok
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, coord)):
                    return None

