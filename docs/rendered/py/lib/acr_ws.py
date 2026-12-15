# [Alien pure view (python) | 109 fns, 23 structs | 81 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_ws

# export: wsconn, wsmessage, wsserver, wsopts, make-wsopts, wsopts-max-frame-bytes, wsopts-read-timeout-ms, wsopts-write-timeout-ms, wsopts-accept-poll-ms, wsmessage-kind, wsmessage-data, wsmessage-code, wsconn-path, wsconn-headers, wsconn-is-client, wsconn-max-frame-bytes, acr-ws-sha1, acr-ws-base64-encode, acr-ws-accept-key, acr-ws-rand-bytes, acr-ws-default-opts, acr-ws-upgrade, acr-ws-serve-opts, acr-ws-serve, acr-ws-port, acr-ws-stop, acr-ws-connect-opts, acr-ws-connect, acr-ws-send-text, acr-ws-send-binary, acr-ws-send-fragment, acr-ws-ping, acr-ws-recv, acr-ws-recv-timeout, acr-ws-close, acr-wss-serve, acr-wss-serve-opts, acr-wss-connect-pinned, acr-wss-connect-ca

import acr_net as net

import acr_supervisor as sup

import acr_tls as tls

import acr_ws_wire as wire

import http1_lex as h1x

# Configuration options for WebSocket servers, upgrades, and clients.
# max-frame-bytes caps both single frames and reassembled fragmented messages (default 4 MiB).
@dataclass(frozen=True)
class AcrWs__WsOpts:
    max_frame_bytes: int
    read_timeout_ms: int
    write_timeout_ms: int
    accept_poll_ms: int

# Full-duplex-safe actor-native WebSocket connection handle.
# Dedicated writer and reader actors serialize concurrent sends and buffered reads across green actors.
@dataclass(frozen=True)
class AcrWs__WsConn:
    fd: int
    is_client: bool
    max_frame_bytes: int
    timeout_ms: int
    writer: Pid[AcrWs__WsWriterCmd]
    reader: Pid[AcrWs__WsReaderCmd]
    path: str
    headers: dict[str, str]

# Decoded WebSocket message returned by acr-ws-recv / acr-ws-recv-timeout.
# kind is one of 'text, 'binary, 'pong, 'close, or 'error; code is status code (0 for data/pong).
@dataclass(frozen=True)
class AcrWs__WsMessage:
    kind: str
    data: str
    code: int

# Running supervised WebSocket server handle.
@dataclass(frozen=True)
class AcrWs__WsServer:
    lfd: int
    port: int
    sup: Pid[sup.Supctl]
    reaper: Pid[AcrWs__WsReaperMsg]

# Replies an actor owning a WsConn receives from the connection's dedicated writer and reader actors.
type AcrWs__WsConnReply = AcrWs__WsWriterReply | AcrWs__WsReaderReply

# Messages sent to a connection's dedicated writer actor.
@dataclass(frozen=True)
class AcrWs__WsWriteFrame:
    reply_to: Pid[AcrWs__WsWriterReply]
    opcode: int
    fin: bool
    payload: str

@dataclass(frozen=True)
class AcrWs__WsWriteClose:
    reply_to: Pid[AcrWs__WsWriterReply]
    code: int
    reason: str
    shutdown_fd: bool

@dataclass(frozen=True)
class AcrWs__WsWriterStop:
    reply_to: Pid[AcrWs__WsWriterReply]

@dataclass(frozen=True)
class AcrWs__WsWriteKeyUpdate:
    pass

AcrWs__WsWriterCmd = AcrWs__WsWriteFrame | AcrWs__WsWriteClose | AcrWs__WsWriterStop | AcrWs__WsWriteKeyUpdate

# Reply from writer actor confirming whether the frame/close completed, tagged with writer pid.
@dataclass(frozen=True)
class AcrWs__WsWriteAck:
    from_: Pid[AcrWs__WsWriterCmd]
    ok: bool
    already_closed: bool

AcrWs__WsWriterReply = AcrWs__WsWriteAck

# Messages sent to a connection's dedicated reader actor.
# WsReaderPumpData / WsReaderPumpEof carry decrypted plaintext from a WSS connection's TLS pump.
@dataclass(frozen=True)
class AcrWs__WsReadMsg:
    reply_to: Pid[AcrWs__WsReaderReply]
    timeout_ms: int

@dataclass(frozen=True)
class AcrWs__WsReaderDrainClose:
    reply_to: Pid[AcrWs__WsReaderReply]
    timeout_ms: int

@dataclass(frozen=True)
class AcrWs__WsReaderStop:
    reply_to: Pid[AcrWs__WsReaderReply]

@dataclass(frozen=True)
class AcrWs__WsReaderPumpData:
    chunk: str

@dataclass(frozen=True)
class AcrWs__WsReaderPumpEof:
    pass

AcrWs__WsReaderCmd = AcrWs__WsReadMsg | AcrWs__WsReaderDrainClose | AcrWs__WsReaderStop | AcrWs__WsReaderPumpData | AcrWs__WsReaderPumpEof

# Reply from reader actor carrying decoded message or nil on timeout/EOF, tagged with reader pid.
# Callers drain stale answers and kill a reader that misses its deadline, so tags never go stale.
@dataclass(frozen=True)
class AcrWs__WsReadAns:
    from_: Pid[AcrWs__WsReaderCmd]
    msg: AcrWs__WsMessage | None

AcrWs__WsReaderReply = AcrWs__WsReadAns

# Internal messages handled by the WebSocket server connection reaper actor.
@dataclass(frozen=True)
class AcrWs__WsReaperAccept:
    cfd: int

@dataclass(frozen=True)
class AcrWs__WsReaperTrack:
    cpid: Pid[AcrWs__WsConnReply]
    writer: Pid[AcrWs__WsWriterCmd]
    reader: Pid[AcrWs__WsReaderCmd]

@dataclass(frozen=True)
class AcrWs__WsReaperClosed:
    cpid: Pid[AcrWs__WsConnReply]

@dataclass(frozen=True)
class AcrWs__WsReaperStop:
    reply_to: Pid[AcrWs__WsReaperReply]

AcrWs__WsReaperMsg = AcrWs__WsReaperAccept | AcrWs__WsReaperTrack | AcrWs__WsReaperClosed | AcrWs__WsReaperStop

# Reply from the reaper actor confirming shutdown, tagged with the reaper pid.
@dataclass(frozen=True)
class AcrWs__WsReaperStopped:
    from_: Pid[AcrWs__WsReaperMsg]

AcrWs__WsReaperReply = AcrWs__WsReaperStopped

# Tracked resource record for one active server connection actor.
@dataclass(frozen=True)
class AcrWs__WsConnTrack:
    cfd: int
    writer: Pid[AcrWs__WsWriterCmd] | None
    reader: Pid[AcrWs__WsReaderCmd] | None

# Actors the reaper killed and still owes a 'down notice, kept one map per protocol so every
# tracked handle keeps its own invariant message type.
@dataclass(frozen=True)
class AcrWs__WsPendingDowns:
    conns: dict[Pid[AcrWs__WsConnReply], bool]
    writers: dict[Pid[AcrWs__WsWriterCmd], bool]
    readers: dict[Pid[AcrWs__WsReaderCmd], bool]

# Result of reading one raw WebSocket frame from the buffered TCP stream at cursor (next-buf, next-off).
@dataclass(frozen=True)
class AcrWs__WsFrameOk:
    fin: bool
    rsv: int
    opcode: int
    masked: bool
    payload: str
    next_buf: str
    next_off: int

@dataclass(frozen=True)
class AcrWs__WsFrameProtoErr:
    code: int
    detail: str
    next_buf: str
    next_off: int

@dataclass(frozen=True)
class AcrWs__WsFrameTimeout:
    partial_buf: str
    partial_off: int

@dataclass(frozen=True)
class AcrWs__WsFrameEof:
    pass

AcrWs__WsFrameRes = AcrWs__WsFrameOk | AcrWs__WsFrameProtoErr | AcrWs__WsFrameTimeout | AcrWs__WsFrameEof

# Result of reading an HTTP Upgrade header block from a socket.
@dataclass(frozen=True)
class AcrWs__WsHdrOk:
    block: str
    rest: str

@dataclass(frozen=True)
class AcrWs__WsHdrErr:
    tag: str
    detail: str

AcrWs__WsHdrReadRes = AcrWs__WsHdrOk | AcrWs__WsHdrErr

# Result of gathering at least want bytes from a buffered TCP stream, preserving partial bytes on timeout.
@dataclass(frozen=True)
class AcrWs__WsExactOk:
    data: str

@dataclass(frozen=True)
class AcrWs__WsExactTimeout:
    partial_buf: str

@dataclass(frozen=True)
class AcrWs__WsExactErr:
    pass

AcrWs__WsExactRes = AcrWs__WsExactOk | AcrWs__WsExactTimeout | AcrWs__WsExactErr

# In-progress fragmented message state preserved across ws:// receive timeouts.
@dataclass(frozen=True)
class AcrWs__WsFragState:
    op: int
    total_len: int
    parts: list[str]
    count: int

# One-slot auto-Pong credit window for ws:// reader (mirrors WssRd pong-out/pong-pend, RFC 6455 5.5.3).
@dataclass(frozen=True)
class AcrWs__WsPongWin:
    out: bool
    pend: str | None

# Outcome of one ws-read-message-loop invocation: decoded message, leftover cursor, fragment state, pong window, and terminal flag.
@dataclass(frozen=True)
class AcrWs__WsReadStep:
    msg: AcrWs__WsMessage | None
    next_buf: str
    next_off: int
    frag: AcrWs__WsFragState
    pong: AcrWs__WsPongWin
    terminal: bool

# Compute the raw 20-byte SHA-1 digest of msg (RFC 3174).
def acr_ws__acr_ws_sha1(msg: str) -> str:
    return wire.acr_ws_sha1(msg)

# Encode raw byte string data using standard RFC 4648 Base64 with '=' padding.
def acr_ws__acr_ws_base64_encode(data: str) -> str:
    return wire.acr_ws_base64_encode(data)

# Compute RFC 6455 Sec-WebSocket-Accept = Base64(SHA-1(key + GUID)).
def acr_ws__acr_ws_accept_key(client_key: str) -> str:
    return wire.acr_ws_accept_key(client_key)

# Generate n cryptographic random bytes from the OS CSPRNG (0 <= n <= 1048576).
# !caps: !fs-ro
def acr_ws__acr_ws_rand_bytes(n: int) -> str:
    return wire.acr_ws_rand_bytes(n)

# Return the last n bytes of s (or all of s when shorter) for O(N) delimiter overlap probing.
# local
def acr_ws__ws_tail(s: str, n: int) -> str:
    m = al_len(s)
    if (m <= n):
        return s
    else:
        return al_sub(s, al_wrap((m - n)), m)

# Timeout for the next header read: -1 (wait forever) for the infinite deadline -1, 0 once it expired.
# local
# !caps: !io
def acr_ws__ws_hdr_ms_left(deadline_ns: int) -> int:
    if (deadline_ns < 0):
        return -1
    else:
        return acr_ws__wss_ms_left(deadline_ns)

# Split a completed HTTP Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes.
# local
def acr_ws__ws_hdr_split(full: str, idx: int, max_bytes: int) -> AcrWs__WsHdrReadRes:
    if (idx > max_bytes):
        return AcrWs__WsHdrErr(sym("too-large"), "header too large")
    else:
        after = al_wrap((idx + 4))
        flen = al_len(full)
        return AcrWs__WsHdrOk(al_sub(full, 0, idx), ("" if al_num_eq(after, flen) else al_sub(full, after, flen)))

# O(N) gather loop behind read-http-hdr-block: accumulates chunks in parts and probes only (tail + chunk)
# for "\r\n\r\n" under one monotonic deadline-ns (prevents quadratic copying on 1-byte TCP trickles).
# local
# !caps: !io
def acr_ws__read_http_hdr_gather(fd: int, parts: list[str], total: int, tail_2: str, max_bytes: int, deadline_ns: int) -> AcrWs__WsHdrReadRes:
    ms = acr_ws__ws_hdr_ms_left(deadline_ns)
    if (total >= al_wrap((max_bytes + 4))):
        return AcrWs__WsHdrErr(sym("too-large"), "header too large")
    elif al_num_eq(ms, 0):
        return AcrWs__WsHdrErr(sym("timeout"), "header read timeout")
    else:
        rem = al_wrap((al_wrap((max_bytes + 4)) - total))
        want = (rem if (rem < 4096) else 4096)
        chunk = net.acr_tcp_read_opt(fd, want, ms)
        if (chunk is None):
            return AcrWs__WsHdrErr(sym("timeout"), "header read timeout")
        elif al_num_eq(al_len(chunk), 0):
            return AcrWs__WsHdrErr(
                sym("eof"),
                ("unexpected eof" if al_num_eq(total, 0) else "unexpected eof in headers")
            )
        else:
            probe = (chunk if al_num_eq(al_len(tail_2), 0) else (tail_2 + chunk))
            k = string_find(probe, "\r\n\r\n", 0)
            next_parts = cons(chunk, parts)
            next_total = al_wrap((total + al_len(chunk)))
            if (k >= 0):
                return acr_ws__ws_hdr_split(acr_ws__ws_join_chunks(next_parts), al_wrap((al_wrap((total - al_len(tail_2))) + k)), max_bytes)
            else:
                return acr_ws__read_http_hdr_gather(fd, next_parts, next_total, acr_ws__ws_tail(probe, 3), max_bytes, deadline_ns)

# Read HTTP headers until "\r\n\r\n" (bounded by max-bytes and one deadline of timeout-ms across all reads,
# like the WSS handshake, so a 1-byte trickle cannot hold the handshake open or cause O(N^2) copying).
# local
# !caps: !io
def acr_ws__read_http_hdr_block(fd: int, buf: str, max_bytes: int, timeout_ms: int, scan_from: int) -> AcrWs__WsHdrReadRes:
    blen = al_len(buf)
    idx = (-1 if al_num_eq(blen, 0) else string_find(buf, "\r\n\r\n", scan_from))
    if (idx >= 0):
        return acr_ws__ws_hdr_split(buf, idx, max_bytes)
    elif (blen >= al_wrap((max_bytes + 4))):
        return AcrWs__WsHdrErr(sym("too-large"), "header too large")
    else:
        return acr_ws__read_http_hdr_gather(fd, (None if al_num_eq(blen, 0) else [buf]), blen, acr_ws__ws_tail(buf, 3), max_bytes, acr_ws__wss_deadline(timeout_ms))

# Return an empty ws:// fragmentation state.
# local
def acr_ws__ws_empty_frag() -> AcrWs__WsFragState:
    return acr_ws__make_wsfragstate(0, 0, None, 0)

# Return an idle ws:// auto-Pong credit window with no Pong in flight.
# local
def acr_ws__ws_empty_pong() -> AcrWs__WsPongWin:
    return acr_ws__make_wspongwin(None, None)

# Retire one in-flight ws:// Pong on writer ack: dispatch the latest queued Ping payload if any, unless closed.
# local
# !caps: !actors
def acr_ws__ws_pong_acked(pw: AcrWs__WsPongWin, writer: Pid[AcrWs__WsWriterCmd], closed: bool) -> AcrWs__WsPongWin:
    pending = acr_ws__wspongwin_pend(pw)
    if al_truthy(closed):
        return acr_ws__ws_empty_pong()
    elif (pending is None):
        return acr_ws__make_wspongwin(None, None)
    else:
        acr_ws__wss_post_frame(writer, 10, pending)
        return acr_ws__make_wspongwin(True, None)

# Non-blockingly drain ready writer acknowledgements in the ws:// reader mailbox to free Pong credit.
# local
# !caps: !actors
def acr_ws__ws_pong_drain_acks(pw: AcrWs__WsPongWin, writer: Pid[AcrWs__WsWriterCmd]) -> AcrWs__WsPongWin:
    __xar_msg = recv_timeout(0)  # recv-match
    if __xar_msg is None:
        return pw
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrWs__WsWriteAck(_, _, _):
                return acr_ws__ws_pong_drain_acks(acr_ws__ws_pong_acked(pw, writer, None), writer)

# Answer a ws:// Ping with at most one in-flight Pong (RFC 6455 5.5.3), never blocking on writer backpressure.
# local
# !caps: !actors
def acr_ws__ws_queue_pong(pw: AcrWs__WsPongWin, writer: Pid[AcrWs__WsWriterCmd], payload: str) -> AcrWs__WsPongWin:
    pw1 = acr_ws__ws_pong_drain_acks(pw, writer)
    if al_truthy(acr_ws__wspongwin_out(pw1)):
        return acr_ws__make_wspongwin(True, payload)
    else:
        acr_ws__wss_post_frame(writer, 10, payload)
        return acr_ws__make_wspongwin(True, None)

# Join a reversed chunk list into one contiguous byte string.
# local
def acr_ws__ws_join_chunks(chunks: list[str]) -> str:
    if (chunks is None):
        return ""
    elif (tail(chunks) is None):
        return head(chunks)
    else:
        return bytes_concat(reverse(chunks))

# Convert a relative ws:// read timeout-ms to a deadline token: -1 infinite, -2 non-blocking poll (0), or >= 0 ns.
# local
# !caps: !io
def acr_ws__ws_read_deadline(timeout_ms: int) -> int:
    if (timeout_ms < 0):
        return -1
    elif al_num_eq(timeout_ms, 0):
        return -2
    else:
        return acr_ws__wss_deadline(timeout_ms)

# True when a non-blocking poll (-2) has completed one step or a monotonic deadline-ns has elapsed.
# local
# !caps: !io
def acr_ws__ws_deadline_expired_p(deadline_ns: int) -> bool:
    return (
        al_bool(al_num_eq(deadline_ns, -2)) or
        (al_bool((deadline_ns >= 0)) and al_bool(al_num_eq(acr_ws__wss_ms_left(deadline_ns), 0)))
    )

# Read from fd into reversed chunk list until at least want bytes are gathered, preserving all
# already-read bytes on timeout. deadline-ns is -1 (infinite), -2 (non-blocking MSG_DONTWAIT), or >= 0.
# local
# !caps: !io
def acr_ws__read_at_least_more(fd: int, want: int, got: int, deadline_ns: int, chunks: list[str]) -> AcrWs__WsExactRes:
    if (got >= want):
        return AcrWs__WsExactOk(acr_ws__ws_join_chunks(chunks))
    else:
        rem = al_wrap((want - got))
        ask = (4096 if (rem < 4096) else (65536 if (rem > 65536) else rem))
        ms = (-1 if al_num_eq(deadline_ns, -1) else (0 if al_num_eq(deadline_ns, -2) else acr_ws__wss_ms_left(deadline_ns)))
        chunk = (None if ((deadline_ns >= 0) and al_num_eq(ms, 0)) else net.acr_tcp_read_opt(fd, ask, ms))
        if (chunk is None):
            return AcrWs__WsExactTimeout(acr_ws__ws_join_chunks(chunks))
        elif al_num_eq(al_len(chunk), 0):
            return AcrWs__WsExactErr()
        else:
            return acr_ws__read_at_least_more(fd, want, al_wrap((got + al_len(chunk))), deadline_ns, cons(chunk, chunks))

# Write complete string data to fd within timeout-ms, returning t iff every byte was sent.
# local
# !caps: !io
def acr_ws__tcp_write_all(fd: int, data: str, timeout_ms: int) -> bool:
    nw = net.acr_tcp_write_opt(fd, data, timeout_ms)
    return (al_bool((not (nw is None))) and al_bool(al_num_eq(nw, al_len(data))))

# Read and validate one RFC 6455 frame from fd + buf[off..) in O(wire) time using wss-parse-frame:
# advances off in place without copying the unread remainder, compacting only when more bytes are needed.
# local
# !caps: !io
def acr_ws__read_one_frame(fd: int, buf: str, off: int, is_client: bool, max_frame_bytes: int, deadline_ns: int) -> AcrWs__WsFrameRes:
    match acr_ws__wss_parse_frame(buf, off, is_client, max_frame_bytes):
        case AcrWs__WssParseFrame(fin, opcode, payload, used):
            off1 = al_wrap((off + used))
            blen = al_len(buf)
            if al_num_eq(off1, blen):
                return AcrWs__WsFrameOk(fin, 0, opcode, None, payload, "", 0)
            else:
                return AcrWs__WsFrameOk(fin, 0, opcode, None, payload, buf, off1)
        case AcrWs__WssParseErr(code, detail):
            return AcrWs__WsFrameProtoErr(code, detail, buf, off)
        case AcrWs__WssParseNeed(need):
            blen = al_len(buf)
            rest = (buf if al_num_eq(off, 0) else al_sub(buf, off, blen))
            rlen = al_len(rest)
            match acr_ws__read_at_least_more(fd, need, rlen, deadline_ns, (None if al_num_eq(rlen, 0) else [rest])):
                case AcrWs__WsExactOk(buf1):
                    return acr_ws__read_one_frame(fd, buf1, 0, is_client, max_frame_bytes, deadline_ns)
                case AcrWs__WsExactTimeout(partial):
                    return AcrWs__WsFrameTimeout(partial, 0)
                case AcrWs__WsExactErr():
                    return AcrWs__WsFrameEof()

# Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p):
# registration-free local actor liveness check (no monitor allocation per send/recv).
# local
# !caps: !actors
def acr_ws____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Discard writer acknowledgements left over from an earlier timed-out request (requests are synchronous).
# local
# !caps: !actors
def acr_ws__ws_flush_write_acks() -> bool:
    __xar_msg = recv_timeout(0)  # recv-match
    if __xar_msg is None:
        return True
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrWs__WsWriteAck(_, _, _):
                return acr_ws__ws_flush_write_acks()

# Wait up to rem-ms for writer's acknowledgement, checking liveness on doubling slices so a closed or
# crashed writer returns nil promptly instead of stalling for 30 s.
# local
# !caps: !actors
def acr_ws__ws_await_write_ack(writer: Pid[AcrWs__WsWriterCmd], slice_ms: int, rem_ms: int) -> bool:
    if (rem_ms <= 0):
        return None
    else:
        w = (rem_ms if (rem_ms < slice_ms) else slice_ms)
        st = (
            lambda __xar_msg:
                (
                    sym("wait")
                    if (__xar_msg is None)
                    else (
                        lambda __xar_m:
                            (
                                (lambda from_, ok: (sym("ok") if al_truthy(ok) else sym("fail")))(__xar_m.from_, __xar_m.ok)
                                if (isinstance(__xar_m, AcrWs__WsWriteAck) and (lambda from_, ok: al_equal(from_, writer))(__xar_m.from_, __xar_m.ok))
                                else None
                            )
                    )(__xar_msg[1])
                )
        )(recv_timeout(w))
        if al_eq(st, sym("ok")):
            return True
        elif al_eq(st, sym("fail")):
            return None
        elif al_truthy(acr_ws____acr_rt_pid_alive(writer)):
            return acr_ws__ws_await_write_ack(writer, (al_wrap((slice_ms * 2)) if (slice_ms < 500) else 500), al_wrap((rem_ms - w)))
        else:
            __xar_msg = recv_timeout(0)  # recv-match
            if __xar_msg is None:
                return None
            else:
                __xar_m = __xar_msg[1]
                match __xar_m:
                    case AcrWs__WsWriteAck(from_, ok, _) if al_equal(from_, writer):
                        return ok

# Synchronously request writer actor to transmit one frame, returning t on success (nil immediately if dead).
# local
# !caps: !actors
def acr_ws__writer_send_frame(writer: Pid[AcrWs__WsWriterCmd], opcode: int, fin: bool, payload: str) -> bool:
    acr_ws__ws_flush_write_acks()
    if (not al_truthy(acr_ws____acr_rt_pid_alive(writer))):
        return None
    else:
        me = self()
        send(writer, AcrWs__WsWriteFrame(me, opcode, fin, payload))
        return acr_ws__ws_await_write_ack(writer, 50, 30000)

# Dedicated per-connection writer actor serializing all outgoing frames and close handshake on fd.
# local
# !caps: (!io !fs-ro !actors)
def acr_ws__ws_writer_loop(fd: int, is_client: bool, write_tmo: int, close_sent: bool, fd_closed: bool, owner: Pid[AcrWs__WsConnReply] | None) -> str:
    wself = self()
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case [_xa_m0, p, reason] if (_xa_m0 == sym("down") and ((not (owner is None)) and al_equal(p, owner))):
            if (al_eq(reason, sym("normal")) and (not al_truthy(fd_closed))):
                net.acr_tcp_close(fd)
            return sym("owner-down")
        case AcrWs__WsWriteFrame(reply_to, opcode, fin, payload):
            if (al_truthy(close_sent) or al_truthy(fd_closed)):
                send(reply_to, AcrWs__WsWriteAck(wself, None, True))
                return acr_ws__ws_writer_loop(fd, is_client, write_tmo, close_sent, fd_closed, owner)
            else:
                mask4 = (acr_ws__acr_ws_rand_bytes(4) if al_truthy(is_client) else "")
                wire_2 = wire.encode_ws_frame(opcode, fin, is_client, mask4, payload)
                ok = acr_ws__tcp_write_all(fd, wire_2, write_tmo)
                send(reply_to, AcrWs__WsWriteAck(wself, ok, None))
                return acr_ws__ws_writer_loop(fd, is_client, write_tmo, close_sent, fd_closed, owner)
        case AcrWs__WsWriteClose(reply_to, code, reason, shutdown_fd):
            already = close_sent
            ok = (
                True
                if (al_truthy(close_sent) or al_truthy(fd_closed))
                else (
                    lambda payload:
                        (
                            lambda mask4:
                                (
                                    lambda wire_2:
                                        acr_ws__tcp_write_all(fd, wire_2, write_tmo)
                                )(wire.encode_ws_frame(8, True, is_client, mask4, payload))
                        )((acr_ws__acr_ws_rand_bytes(4) if al_truthy(is_client) else ""))
                )(wire.encode_close_payload(code, reason))
            )
            _cl = (net.acr_tcp_close(fd) if (al_truthy(shutdown_fd) and (not al_truthy(fd_closed))) else None)
            next_closed = (fd_closed if al_truthy(fd_closed) else shutdown_fd)
            send(reply_to, AcrWs__WsWriteAck(wself, ok, already))
            return acr_ws__ws_writer_loop(fd, is_client, write_tmo, True, next_closed, owner)
        case AcrWs__WsWriterStop(reply_to):
            if (not al_truthy(fd_closed)):
                net.acr_tcp_close(fd)
            send(reply_to, AcrWs__WsWriteAck(wself, True, True))
            return sym("stopped")
        case _:
            return acr_ws__ws_writer_loop(fd, is_client, write_tmo, close_sent, fd_closed, owner)

# Read one complete WebSocket message (handling fragmentation, credit-bounded auto-Pong on Ping, and
# Close reply) under one shared monotonic deadline-ns (-1 = infinite, -2 = non-blocking poll, >= 0 = ns)
# so Ping floods or Slowloris frames cannot stretch a receive past its timeout while preserving partial
# cursor, fragment state, and in-flight Pong state across timeouts.
# local
# !caps: (!io !actors)
def acr_ws__ws_read_message_loop(fd: int, buf: str, off: int, is_client: bool, max_frame_bytes: int, deadline_ns: int, writer: Pid[AcrWs__WsWriterCmd], frag: AcrWs__WsFragState, pong: AcrWs__WsPongWin) -> AcrWs__WsReadStep:
    frag_op = acr_ws__wsfragstate_op(frag)
    frag_len = acr_ws__wsfragstate_total_len(frag)
    frag_parts = acr_ws__wsfragstate_parts(frag)
    frag_count = acr_ws__wsfragstate_count(frag)
    match acr_ws__read_one_frame(fd, buf, off, is_client, max_frame_bytes, deadline_ns):
        case AcrWs__WsFrameTimeout(partial_buf, partial_off):
            return acr_ws__make_wsreadstep(None, partial_buf, partial_off, frag, pong, None)
        case AcrWs__WsFrameEof():
            return acr_ws__make_wsreadstep(None, "", 0, acr_ws__ws_empty_frag(), acr_ws__ws_empty_pong(), True)
        case AcrWs__WsFrameProtoErr(code, detail, buf1, off1):
            acr_ws__wss_post_close(writer, code, detail, None)
            return acr_ws__make_wsreadstep(
                acr_ws__make_wsmessage(sym("error"), detail, code),
                buf1,
                off1,
                acr_ws__ws_empty_frag(),
                acr_ws__ws_empty_pong(),
                True
            )
        case AcrWs__WsFrameOk(fin, _rsv, opcode, _masked, payload, buf1, off1):
            if al_num_eq(opcode, 9):
                pong1 = acr_ws__ws_queue_pong(pong, writer, payload)
                if al_truthy(acr_ws__ws_deadline_expired_p(deadline_ns)):
                    return acr_ws__make_wsreadstep(None, buf1, off1, frag, pong1, None)
                else:
                    return acr_ws__ws_read_message_loop(fd, buf1, off1, is_client, max_frame_bytes, deadline_ns, writer, frag, pong1)
            elif al_num_eq(opcode, 10):
                if (frag_op > 0):
                    if al_truthy(acr_ws__ws_deadline_expired_p(deadline_ns)):
                        return acr_ws__make_wsreadstep(None, buf1, off1, frag, pong, None)
                    else:
                        return acr_ws__ws_read_message_loop(fd, buf1, off1, is_client, max_frame_bytes, deadline_ns, writer, frag, pong)
                else:
                    return acr_ws__make_wsreadstep(
                        acr_ws__make_wsmessage(sym("pong"), payload, 0),
                        buf1,
                        off1,
                        acr_ws__ws_empty_frag(),
                        pong,
                        None
                    )
            elif al_num_eq(opcode, 8):
                plen = al_len(payload)
                if al_num_eq(plen, 0):
                    acr_ws__wss_post_close(writer, 0, "", None)
                    return acr_ws__make_wsreadstep(
                        acr_ws__make_wsmessage(sym("close"), "", 1005),
                        buf1,
                        off1,
                        acr_ws__ws_empty_frag(),
                        acr_ws__ws_empty_pong(),
                        True
                    )
                elif al_num_eq(plen, 1):
                    acr_ws__wss_post_close(writer, 1002, "invalid close payload length", None)
                    return acr_ws__make_wsreadstep(
                        acr_ws__make_wsmessage(sym("error"), "invalid close payload length", 1002),
                        buf1,
                        off1,
                        acr_ws__ws_empty_frag(),
                        acr_ws__ws_empty_pong(),
                        True
                    )
                else:
                    code = wire.u16_be_at(payload, 0)
                    reason = (al_sub(payload, 2, plen) if (plen > 2) else "")
                    if (not al_truthy(wire.ws_valid_close_code_p(code))):
                        acr_ws__wss_post_close(writer, 1002, "invalid close status code", None)
                        return acr_ws__make_wsreadstep(
                            acr_ws__make_wsmessage(sym("error"), "invalid close status code", 1002),
                            buf1,
                            off1,
                            acr_ws__ws_empty_frag(),
                            acr_ws__ws_empty_pong(),
                            True
                        )
                    elif (not al_truthy(wire.ws_valid_utf8_p(reason))):
                        acr_ws__wss_post_close(writer, 1007, "invalid UTF-8 in close reason", None)
                        return acr_ws__make_wsreadstep(
                            acr_ws__make_wsmessage(sym("error"), "invalid UTF-8 in close reason", 1007),
                            buf1,
                            off1,
                            acr_ws__ws_empty_frag(),
                            acr_ws__ws_empty_pong(),
                            True
                        )
                    else:
                        acr_ws__wss_post_close(writer, code, reason, None)
                        return acr_ws__make_wsreadstep(
                            acr_ws__make_wsmessage(sym("close"), reason, code),
                            buf1,
                            off1,
                            acr_ws__ws_empty_frag(),
                            acr_ws__ws_empty_pong(),
                            True
                        )
            elif al_num_eq(opcode, 0):
                if al_num_eq(frag_op, 0):
                    acr_ws__wss_post_close(writer, 1002, "unexpected continuation frame", None)
                    return acr_ws__make_wsreadstep(
                        acr_ws__make_wsmessage(sym("error"), "unexpected continuation frame", 1002),
                        buf1,
                        off1,
                        acr_ws__ws_empty_frag(),
                        acr_ws__ws_empty_pong(),
                        True
                    )
                elif (al_len(payload) > al_wrap((max_frame_bytes - frag_len))):
                    acr_ws__wss_post_close(writer, 1009, "fragmented message exceeds max-frame-bytes", None)
                    return acr_ws__make_wsreadstep(
                        acr_ws__make_wsmessage(sym("error"), "fragmented message exceeds max-frame-bytes", 1009),
                        buf1,
                        off1,
                        acr_ws__ws_empty_frag(),
                        acr_ws__ws_empty_pong(),
                        True
                    )
                elif (frag_count >= acr_ws__wss_max_fragments()):
                    acr_ws__wss_post_close(writer, 1009, "fragmented message has too many frames", None)
                    return acr_ws__make_wsreadstep(
                        acr_ws__make_wsmessage(sym("error"), "fragmented message has too many frames", 1009),
                        buf1,
                        off1,
                        acr_ws__ws_empty_frag(),
                        acr_ws__ws_empty_pong(),
                        True
                    )
                else:
                    parts1 = (frag_parts if al_num_eq(al_len(payload), 0) else cons(payload, frag_parts))
                    frag1 = acr_ws__make_wsfragstate(
                        frag_op,
                        al_wrap((frag_len + al_len(payload))),
                        parts1,
                        al_wrap((frag_count + 1))
                    )
                    if al_truthy(fin):
                        full = bytes_concat(reverse(parts1))
                        if (al_num_eq(frag_op, 1) and (not al_truthy(wire.ws_valid_utf8_p(full)))):
                            acr_ws__wss_post_close(writer, 1007, "invalid UTF-8 in text message", None)
                            return acr_ws__make_wsreadstep(
                                acr_ws__make_wsmessage(sym("error"), "invalid UTF-8 in text message", 1007),
                                buf1,
                                off1,
                                acr_ws__ws_empty_frag(),
                                acr_ws__ws_empty_pong(),
                                True
                            )
                        else:
                            kind = (sym("text") if al_num_eq(frag_op, 1) else sym("binary"))
                            return acr_ws__make_wsreadstep(
                                acr_ws__make_wsmessage(kind, full, 0),
                                buf1,
                                off1,
                                acr_ws__ws_empty_frag(),
                                pong,
                                None
                            )
                    elif al_truthy(acr_ws__ws_deadline_expired_p(deadline_ns)):
                        return acr_ws__make_wsreadstep(None, buf1, off1, frag1, pong, None)
                    else:
                        return acr_ws__ws_read_message_loop(fd, buf1, off1, is_client, max_frame_bytes, deadline_ns, writer, frag1, pong)
            else:
                if (frag_op > 0):
                    acr_ws__wss_post_close(writer, 1002, "data frame interleaved in fragmented message", None)
                    return acr_ws__make_wsreadstep(
                        acr_ws__make_wsmessage(sym("error"), "data frame interleaved in fragmented message", 1002),
                        buf1,
                        off1,
                        acr_ws__ws_empty_frag(),
                        acr_ws__ws_empty_pong(),
                        True
                    )
                elif al_truthy(fin):
                    if (al_num_eq(opcode, 1) and (not al_truthy(wire.ws_valid_utf8_p(payload)))):
                        acr_ws__wss_post_close(writer, 1007, "invalid UTF-8 in text frame", None)
                        return acr_ws__make_wsreadstep(
                            acr_ws__make_wsmessage(sym("error"), "invalid UTF-8 in text frame", 1007),
                            buf1,
                            off1,
                            acr_ws__ws_empty_frag(),
                            acr_ws__ws_empty_pong(),
                            True
                        )
                    else:
                        kind = (sym("text") if al_num_eq(opcode, 1) else sym("binary"))
                        return acr_ws__make_wsreadstep(
                            acr_ws__make_wsmessage(kind, payload, 0),
                            buf1,
                            off1,
                            acr_ws__ws_empty_frag(),
                            pong,
                            None
                        )
                else:
                    frag1 = acr_ws__make_wsfragstate(
                        opcode,
                        al_len(payload),
                        (None if al_num_eq(al_len(payload), 0) else [payload]),
                        1
                    )
                    if al_truthy(acr_ws__ws_deadline_expired_p(deadline_ns)):
                        return acr_ws__make_wsreadstep(None, buf1, off1, frag1, pong, None)
                    else:
                        return acr_ws__ws_read_message_loop(fd, buf1, off1, is_client, max_frame_bytes, deadline_ns, writer, frag1, pong)

# After this side sent Close, keep reading (discarding in-flight data and Pong messages) until the
# peer's Close, a protocol error, EOF, or the shared deadline; returns the terminating message or nil.
# local
# !caps: (!io !actors)
def acr_ws__ws_drain_close_loop(fd: int, buf: str, off: int, is_client: bool, max_frame_bytes: int, writer: Pid[AcrWs__WsWriterCmd], frag: AcrWs__WsFragState, pong: AcrWs__WsPongWin, deadline_ns: int) -> AcrWs__WsMessage | None:
    if al_num_eq(acr_ws__ws_hdr_ms_left(deadline_ns), 0):
        return None
    else:
        step = acr_ws__ws_read_message_loop(fd, buf, off, is_client, max_frame_bytes, deadline_ns, writer, frag, pong)
        msg = acr_ws__wsreadstep_msg(step)
        if ((msg is None) or al_truthy(acr_ws__wsreadstep_terminal(step))):
            return msg
        elif (al_eq(acr_ws__wsmessage_kind(msg), sym("close")) or
            al_eq(acr_ws__wsmessage_kind(msg), sym("error"))):
            return msg
        else:
            return acr_ws__ws_drain_close_loop(fd, acr_ws__wsreadstep_next_buf(step), acr_ws__wsreadstep_next_off(step), is_client, max_frame_bytes, writer, acr_ws__wsreadstep_frag(step), acr_ws__wsreadstep_pong(step), deadline_ns)

# Dedicated per-connection reader actor owning the leftover byte cursor, reassembly state, and Pong window.
# Retires in-flight auto-Pong acknowledgements between reads so Pong bursts never backpressure the reader.
# local
# !caps: (!io !actors)
def acr_ws__ws_reader_loop(fd: int, buf: str, off: int, is_client: bool, max_frame_bytes: int, writer: Pid[AcrWs__WsWriterCmd], frag: AcrWs__WsFragState, pong: AcrWs__WsPongWin, closed: bool, owner: Pid[AcrWs__WsConnReply] | None) -> str:
    rself = self()
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case [_xa_m0, p, _] if (_xa_m0 == sym("down") and ((not (owner is None)) and al_equal(p, owner))):
            return sym("owner-down")
        case AcrWs__WsWriteAck(_, _, _):
            return acr_ws__ws_reader_loop(fd, buf, off, is_client, max_frame_bytes, writer, frag, acr_ws__ws_pong_acked(pong, writer, closed), closed, owner)
        case AcrWs__WsReadMsg(reply_to, timeout_ms):
            if al_truthy(closed):
                send(reply_to, AcrWs__WsReadAns(rself, None))
                return acr_ws__ws_reader_loop(fd, "", 0, is_client, max_frame_bytes, writer, acr_ws__ws_empty_frag(), acr_ws__ws_empty_pong(), True, owner)
            else:
                step = acr_ws__ws_read_message_loop(fd, buf, off, is_client, max_frame_bytes, acr_ws__ws_read_deadline(timeout_ms), writer, frag, pong)
                msg = acr_ws__wsreadstep_msg(step)
                buf1 = acr_ws__wsreadstep_next_buf(step)
                off1 = acr_ws__wsreadstep_next_off(step)
                frag1 = acr_ws__wsreadstep_frag(step)
                pong1 = acr_ws__wsreadstep_pong(step)
                is_term = acr_ws__wsreadstep_terminal(step)
                send(reply_to, AcrWs__WsReadAns(rself, msg))
                return acr_ws__ws_reader_loop(fd, ("" if al_truthy(is_term) else buf1), (0 if al_truthy(is_term) else off1), is_client, max_frame_bytes, writer, (acr_ws__ws_empty_frag() if al_truthy(is_term) else frag1), (acr_ws__ws_empty_pong() if al_truthy(is_term) else pong1), is_term, owner)
        case AcrWs__WsReaderDrainClose(reply_to, timeout_ms):
            if al_truthy(closed):
                send(reply_to, AcrWs__WsReadAns(rself, None))
                return sym("stopped")
            else:
                msg = acr_ws__ws_drain_close_loop(fd, buf, off, is_client, max_frame_bytes, writer, frag, pong, acr_ws__wss_deadline(timeout_ms))
                send(reply_to, AcrWs__WsReadAns(rself, msg))
                return sym("stopped")
        case AcrWs__WsReaderStop(reply_to):
            send(reply_to, AcrWs__WsReadAns(rself, None))
            return sym("stopped")
        case _:
            return acr_ws__ws_reader_loop(fd, buf, off, is_client, max_frame_bytes, writer, frag, pong, closed, owner)

# Construct a WsConn spawning its dedicated writer and reader green actors (monitoring owner when set).
# local
# !caps: (!io !fs-ro !actors)
def acr_ws__ws_make_conn(fd: int, is_client: bool, opts: AcrWs__WsOpts, leftover: str, path: str, headers: dict[str, str], owner: Pid[AcrWs__WsConnReply] | None) -> AcrWs__WsConn:
    max_fb = acr_ws__wsopts_max_frame_bytes(opts)
    rd_tmo = acr_ws__wsopts_read_timeout_ms(opts)
    wr_tmo = acr_ws__wsopts_write_timeout_ms(opts)
    writer = spawn(
        (lambda : ((monitor(owner) if (not (owner is None)) else None), acr_ws__ws_writer_loop(fd, is_client, wr_tmo, None, None, owner))[-1]),
        None
    )
    reader = spawn(
        (lambda : ((monitor(owner) if (not (owner is None)) else None), acr_ws__ws_reader_loop(fd, leftover, 0, is_client, max_fb, writer, acr_ws__ws_empty_frag(), acr_ws__ws_empty_pong(), None, owner))[-1]),
        None
    )
    return acr_ws__make_wsconn(fd, is_client, max_fb, rd_tmo, writer, reader, path, headers)

# Return default WebSocket options (4 MiB max frame/message size, 30s read, 15s write, 200ms accept poll).
def acr_ws__acr_ws_default_opts() -> AcrWs__WsOpts:
    return acr_ws__make_wsopts(4194304, 30000, 15000, 200)

# Send an HTTP error response on a failed WebSocket Upgrade handshake.
# local
# !caps: !io
def acr_ws__send_upgrade_reject(fd: int, status_line: str, body: str, tmo: int) -> bool:
    wire_2 = (status_line + "Content-Type: text/plain\r\n" + "Content-Length: " + str(al_len(body)) + "\r\n" + "Connection: close\r\n\r\n" + body)
    return acr_ws__tcp_write_all(fd, wire_2, tmo)

# Validate an HTTP/1.1 Upgrade request line "GET <path> HTTP/1.1", returning (? path).
# local
def acr_ws__parse_ws_req_line(line: str) -> str | None:
    sp1 = bytes_find_byte(line, 0, 32)
    if (sp1 <= 0):
        return None
    else:
        sp2 = bytes_find_byte(line, al_wrap((sp1 + 1)), 32)
        if ((sp2 <= al_wrap((sp1 + 1))) or (al_wrap((sp2 + 1)) >= al_len(line))):
            return None
        else:
            method = al_sub(line, 0, sp1)
            target = al_sub(line, al_wrap((sp1 + 1)), sp2)
            ver = al_sub(line, al_wrap((sp2 + 1)), al_len(line))
            if (al_equal(method, "GET") and al_equal(ver, "HTTP/1.1") and al_truthy(wire.wire_atom_p(target))):
                return target
            else:
                return None

# Return t if Host header value is a non-empty, OWS-trimmed, valid RFC 9110 host[:port].
# local
def acr_ws__ws_valid_host_p(host: str) -> bool:
    trimmed = wire.trim_ows(host)
    return (
        (h1x.valid_host_value_p(trimmed) if al_equal(trimmed, host) else None)
        if (al_len(trimmed) > 0)
        else None
    )

# Bind path and hdrs from a parsed HTTP/1.1 Upgrade request head (hdrs is nil unless the request line and
# framing are valid), then evaluate body. Shared by the plain-TCP and TLS server upgrades.
# macro
def acr_ws__ws_with_req_head(block, path, hdrs, body):
    return [sym("let*"), [[sym("blen"), [sym("len"), block]], [sym("first-crlf"), [sym("string-find"), block, "\r\n", 0]], [sym("rline"), [sym("if"), [sym("fx>="), sym("first-crlf"), 0], [sym("sub"), block, 0, sym("first-crlf")], block]], [sym("hdr-start"), [sym("if"), [sym("fx>="), sym("first-crlf"), 0], [sym("fx+"), sym("first-crlf"), 2], sym("blen")]], [path, [sym("if"), [sym("wire/head-framing-ok-p"), block], [sym("parse-ws-req-line"), sym("rline")], None]], [hdrs, [sym("if"), [sym("null"), path], None, [sym("wire/parse-headers-loop"), block, sym("hdr-start"), sym("blen"), [sym("map")]]]]], body]

# Bind hdrs from a parsed HTTP/1.1 101 response head (nil unless status line and framing are valid), then
# evaluate body. Shared by the plain-TCP and TLS clients.
# macro
def acr_ws__ws_with_resp_head(block, hdrs, body):
    return [sym("let*"), [[sym("blen"), [sym("len"), block]], [sym("first-crlf"), [sym("string-find"), block, "\r\n", 0]], [sym("sline"), [sym("if"), [sym("fx>="), sym("first-crlf"), 0], [sym("sub"), block, 0, sym("first-crlf")], block]], [sym("hdr-start"), [sym("if"), [sym("fx>="), sym("first-crlf"), 0], [sym("fx+"), sym("first-crlf"), 2], sym("blen")]], [hdrs, [sym("if"), [sym("and"), [sym("wire/head-framing-ok-p"), block], [sym("ws-status-101-p"), sym("sline")]], [sym("wire/parse-headers-loop"), block, sym("hdr-start"), sym("blen"), [sym("map")]], None]]], body]

# True when an HTTP/1.1 Upgrade request carries Transfer-Encoding or a non-zero/duplicate Content-Length
# (RFC 9112 / RFC 6455 request smuggling: body bytes would otherwise be parsed as WebSocket frames).
# local
def acr_ws__ws_req_body_framing_p(hdrs: dict[str, str]) -> bool:
    return (
        al_bool(("transfer-encoding" in hdrs)) or
        (
            al_bool(("content-length" in hdrs)) and
            al_bool((not al_equal(hdrs.get("content-length"), "0")))
        )
    )

# Validate the Upgrade request in order: request line, body framing, version, then headers.
# Run the matching rejection and return nil, or run the success form.
# macro
def acr_ws__ws_upgrade_dispatch(path, hdrs, bad_req, bad_ver, bad_hdrs, ok):
    return [sym("cond"), [[sym("or"), [sym("null"), path], [sym("null"), hdrs], [sym("ws-req-body-framing-p"), hdrs]], bad_req, None], [[sym("not"), [sym("equal"), [sym("get-or"), hdrs, "sec-websocket-version", ""], "13"]], bad_ver, None], [[sym("not"), [sym("and"), [sym("ws-valid-host-p"), [sym("get-or"), hdrs, "host", ""]], [sym("wire/header-has-token-ci"), [sym("get-or"), hdrs, "upgrade", ""], "websocket"], [sym("wire/header-has-token-ci"), [sym("get-or"), hdrs, "connection", ""], "upgrade"], [sym("wire/ws-valid-client-key-p"), [sym("get-or"), hdrs, "sec-websocket-key", ""]]]], bad_hdrs, None], [True, ok]]

# The 101 Switching Protocols response wire text carrying the computed accept value.
# macro
def acr_ws__ws_101_wire(accept):
    return [sym("cat"), "HTTP/1.1 101 Switching Protocols\r\n", "Upgrade: websocket\r\n", "Connection: Upgrade\r\n", "Sec-WebSocket-Accept: ", accept, "\r\n\r\n"]

# The client Upgrade request for host:port at req-path with key ws-key (bracketing raw IPv6 literals).
# macro
def acr_ws__ws_client_req_wire(req_path, host, port, ws_key):
    return [sym("let"), [[sym("host-hdr#"), [sym("if"), [sym("and"), [sym("fx>"), [sym("len"), host], 0], [sym("fx>="), [sym("bytes-find-byte"), host, 0, 58], 0], [sym("not"), [sym("fx="), [sym("byte"), host, 0], 91]]], [sym("cat"), "[", host, "]"], host]]], [sym("cat"), "GET ", req_path, " HTTP/1.1\r\n", "Host: ", sym("host-hdr#"), ":", [sym("str"), port], "\r\n", "Upgrade: websocket\r\n", "Connection: Upgrade\r\n", "Sec-WebSocket-Key: ", ws_key, "\r\n", "Sec-WebSocket-Version: 13\r\n\r\n"]]

# t when the parsed 101 response hdrs is non-nil, carries no forbidden 1xx body framing headers
# (RFC 9112 Section 6.1/6.3), upgrades to websocket, offers neither a subprotocol nor an extension
# (the client offered none), and carries the exact expected Sec-WebSocket-Accept.
# macro
def acr_ws__ws_client_resp_ok_p(hdrs, expected_accept):
    return [sym("and"), [sym("not"), [sym("null"), hdrs]], [sym("not"), [sym("has"), hdrs, "transfer-encoding"]], [sym("not"), [sym("has"), hdrs, "content-length"]], [sym("wire/header-has-token-ci"), [sym("get-or"), hdrs, "upgrade", ""], "websocket"], [sym("wire/header-has-token-ci"), [sym("get-or"), hdrs, "connection", ""], "upgrade"], [sym("not"), [sym("has"), hdrs, "sec-websocket-protocol"]], [sym("not"), [sym("has"), hdrs, "sec-websocket-extensions"]], [sym("wire/bytes-ct-eq"), [sym("get-or"), hdrs, "sec-websocket-accept", ""], expected_accept]]

# Internal HTTP/1.1 Upgrade handshake allowing server connections to bind reader/writer lifetime to owner.
# local
# !caps: (!io !fs-ro !actors)
def acr_ws__ws_upgrade_impl(fd: int, opts: AcrWs__WsOpts, owner: Pid[AcrWs__WsConnReply] | None) -> AcrWs__WsConn | None:
    rd_tmo = acr_ws__wsopts_read_timeout_ms(opts)
    wr_tmo = acr_ws__wsopts_write_timeout_ms(opts)
    match acr_ws__read_http_hdr_block(fd, "", 16384, rd_tmo, 0):
        case AcrWs__WsHdrErr(_, _):
            return None
        case AcrWs__WsHdrOk(block, rest):
            return acr_ws__ws_with_req_head(block, path, hdrs, acr_ws__ws_upgrade_dispatch(path, hdrs, acr_ws__send_upgrade_reject(fd, "HTTP/1.1 400 Bad Request\r\n", "Bad WebSocket Upgrade Request", wr_tmo), acr_ws__send_upgrade_reject(fd, "HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n", "Unsupported WebSocket Version", wr_tmo), acr_ws__send_upgrade_reject(fd, "HTTP/1.1 400 Bad Request\r\n", "Missing or Invalid WebSocket Headers", wr_tmo), (
                lambda accept:
                    (
                        lambda resp:
                            (
                                None
                                if (not al_truthy(acr_ws__tcp_write_all(fd, resp, wr_tmo)))
                                else acr_ws__ws_make_conn(fd, None, opts, rest, path, hdrs, owner)
                            )
                    )(acr_ws__ws_101_wire(accept))
            )(acr_ws__acr_ws_accept_key(hdrs.get("sec-websocket-key")))))

# Upgrade an already-accepted TCP socket fd via RFC 6455 HTTP/1.1 Upgrade handshake.
# Returns WsConn on success, or sends 400/426 and returns nil on invalid handshake.
# !caps: (!io !fs-ro !actors)
def acr_ws__acr_ws_upgrade(fd: int, opts: AcrWs__WsOpts) -> AcrWs__WsConn | None:
    return acr_ws__ws_upgrade_impl(fd, opts, None)

# Validate HTTP/1.1 101 Switching Protocols response status line, rejecting CTL/DEL bytes in the reason phrase.
# local
def acr_ws__ws_status_101_p(line: str) -> bool:
    sp1 = bytes_find_byte(line, 0, 32)
    if (sp1 <= 0):
        return None
    else:
        ver = al_sub(line, 0, sp1)
        sp2 = bytes_find_byte(line, al_wrap((sp1 + 1)), 32)
        code = (
            al_sub(line, al_wrap((sp1 + 1)), sp2)
            if (sp2 >= 0)
            else al_sub(line, al_wrap((sp1 + 1)), al_len(line))
        )
        return (
            (
                (True if (sp2 < 0) else h1x.all_field_bytes_loop(line, al_wrap((sp2 + 1)), al_len(line)))
                if al_equal(code, "101")
                else None
            )
            if al_equal(ver, "HTTP/1.1")
            else None
        )

# Connect as a WebSocket client to host:port at path with custom WsOpts.
# Generates a cryptographic 16-byte Sec-WebSocket-Key and verifies 101 + Sec-WebSocket-Accept exact match.
# !caps: (!io !fs-ro !actors)
def acr_ws__acr_ws_connect_opts(host: str, port: int, path: str, opts: AcrWs__WsOpts) -> AcrWs__WsConn | None:
    req_path = (path if (al_len(path) > 0) else "/")
    rd_tmo = acr_ws__wsopts_read_timeout_ms(opts)
    wr_tmo = acr_ws__wsopts_write_timeout_ms(opts)
    if (not (al_truthy(wire.wire_atom_p(host)) and al_truthy(wire.wire_atom_p(req_path)))):
        return None
    else:
        fd = net.acr_tcp_connect_opt(host, port, rd_tmo)
        if (fd is None):
            return None
        else:
            nonce16 = acr_ws__acr_ws_rand_bytes(16)
            ws_key = acr_ws__acr_ws_base64_encode(nonce16)
            expected_accept = acr_ws__acr_ws_accept_key(ws_key)
            req = acr_ws__ws_client_req_wire(req_path, host, port, ws_key)
            if (not al_truthy(acr_ws__tcp_write_all(fd, req, wr_tmo))):
                net.acr_tcp_close(fd)
                return None
            else:
                match acr_ws__read_http_hdr_block(fd, "", 16384, rd_tmo, 0):
                    case AcrWs__WsHdrErr(_, _):
                        net.acr_tcp_close(fd)
                        return None
                    case AcrWs__WsHdrOk(block, rest):
                        return acr_ws__ws_with_resp_head(block, hdrs, (
                            acr_ws__ws_make_conn(fd, True, opts, rest, req_path, hdrs, None)
                            if al_truthy(acr_ws__ws_client_resp_ok_p(hdrs, expected_accept))
                            else (net.acr_tcp_close(fd), None)[-1]
                        ))

# Connect as a WebSocket client to host:port at path using default WsOpts.
# !caps: (!io !fs-ro !actors)
def acr_ws__acr_ws_connect(host: str, port: int, path: str) -> AcrWs__WsConn | None:
    return acr_ws__acr_ws_connect_opts(host, port, path, acr_ws__acr_ws_default_opts())

# Send a complete RFC 6455 text frame (opcode 0x1, FIN=1), rejecting invalid UTF-8 and returning t on success.
# !caps: !actors
def acr_ws__acr_ws_send_text(conn: AcrWs__WsConn, text: str) -> bool:
    if (not al_truthy(wire.ws_valid_utf8_p(text))):
        return None
    else:
        return acr_ws__writer_send_frame(acr_ws__wsconn_writer(conn), 1, True, text)

# Send a complete RFC 6455 binary frame (opcode 0x2, FIN=1), returning t on success.
# !caps: !actors
def acr_ws__acr_ws_send_binary(conn: AcrWs__WsConn, data: str) -> bool:
    return acr_ws__writer_send_frame(acr_ws__wsconn_writer(conn), 2, True, data)

# Send an individual data or continuation frame (opcode 0x0/0x1/0x2, explicit fin flag).
# !caps: !actors
def acr_ws__acr_ws_send_fragment(conn: AcrWs__WsConn, opcode: int, fin: bool, payload: str) -> bool:
    if (not (al_num_eq(opcode, 0) or al_num_eq(opcode, 1) or al_num_eq(opcode, 2))):
        return None
    elif (al_num_eq(opcode, 1) and al_truthy(fin) and (not al_truthy(wire.ws_valid_utf8_p(payload)))):
        return None
    else:
        return acr_ws__writer_send_frame(acr_ws__wsconn_writer(conn), opcode, fin, payload)

# Send an RFC 6455 Ping control frame (opcode 0x9, payload <= 125 bytes), returning t on success.
# !caps: !actors
def acr_ws__acr_ws_ping(conn: AcrWs__WsConn, payload: str) -> bool:
    if (al_len(payload) > 125):
        return None
    else:
        return acr_ws__writer_send_frame(acr_ws__wsconn_writer(conn), 9, True, payload)

# Discard reader answers left over from an earlier call; receives are synchronous, so none are current.
# local
# !caps: !actors
def acr_ws__ws_flush_read_answers() -> bool:
    __xar_msg = recv_timeout(0)  # recv-match
    if __xar_msg is None:
        return True
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrWs__WsReadAns(_, _):
                return acr_ws__ws_flush_read_answers()

# Retire a reader that missed its answer deadline: kill it, wait for its 'down so it can send nothing
# more, then drop any answer it sent meanwhile, so a late answer can never satisfy a later receive.
# local
# !caps: !actors
def acr_ws__ws_abandon_reader(reader: Pid[AcrWs__WsReaderCmd]) -> bool:
    monitor(reader)
    sup.exit_actor(reader, sym("kill"))
    __xar_msg = recv_timeout(1000)  # recv-match
    if __xar_msg is None:
        None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, reader)):
                True
    return acr_ws__ws_flush_read_answers()

# Wait indefinitely for reader's answer, checking liveness on doubling slices so a closed/dead reader never hangs.
# local
# !caps: !actors
def acr_ws__ws_await_read_inf(reader: Pid[AcrWs__WsReaderCmd], slice_ms: int) -> AcrWs__WsMessage | None:
    got = (
        lambda __xar_msg:
            (
                cons(None, None)
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda from_, msg: cons(True, msg))(__xar_m.from_, __xar_m.msg)
                            if (isinstance(__xar_m, AcrWs__WsReadAns) and (lambda from_, msg: al_equal(from_, reader))(__xar_m.from_, __xar_m.msg))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(slice_ms))
    if al_truthy(head(got)):
        return tail(got)
    elif al_truthy(acr_ws____acr_rt_pid_alive(reader)):
        return acr_ws__ws_await_read_inf(reader, (al_wrap((slice_ms * 2)) if (slice_ms < 500) else 1000))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrWs__WsReadAns(from_, msg) if al_equal(from_, reader):
                    return msg

# Wait up to rem-ms for reader's answer, returning nil promptly if reader exits and abandoning it on deadline miss.
# local
# !caps: !actors
def acr_ws__ws_await_read_bounded(reader: Pid[AcrWs__WsReaderCmd], slice_ms: int, rem_ms: int) -> AcrWs__WsMessage | None:
    if (rem_ms <= 0):
        acr_ws__ws_abandon_reader(reader)
        return None
    else:
        w = (rem_ms if (rem_ms < slice_ms) else slice_ms)
        got = (
            lambda __xar_msg:
                (
                    cons(None, None)
                    if (__xar_msg is None)
                    else (
                        lambda __xar_m:
                            (
                                (lambda from_, msg: cons(True, msg))(__xar_m.from_, __xar_m.msg)
                                if (isinstance(__xar_m, AcrWs__WsReadAns) and (lambda from_, msg: al_equal(from_, reader))(__xar_m.from_, __xar_m.msg))
                                else None
                            )
                    )(__xar_msg[1])
                )
        )(recv_timeout(w))
        if al_truthy(head(got)):
            return tail(got)
        elif (al_wrap((rem_ms - w)) <= 0):
            acr_ws__ws_abandon_reader(reader)
            return None
        elif al_truthy(acr_ws____acr_rt_pid_alive(reader)):
            return acr_ws__ws_await_read_bounded(reader, (al_wrap((slice_ms * 2)) if (slice_ms < 500) else 1000), al_wrap((rem_ms - w)))
        else:
            __xar_msg = recv_timeout(0)  # recv-match
            if __xar_msg is None:
                return None
            else:
                __xar_m = __xar_msg[1]
                match __xar_m:
                    case AcrWs__WsReadAns(from_, msg) if al_equal(from_, reader):
                        return msg

# Receive the next WebSocket message with explicit timeout-ms (handling fragmentation and Ping->Pong).
# Values < 0 or > 1e12 ms wait until a message arrives or the reader exits, 0 polls non-blockingly, and
# other values return nil on timeout (killing an unresponsive reader after timeout-ms + 5 s).
# !caps: !actors
def acr_ws__acr_ws_recv_timeout(conn: AcrWs__WsConn, timeout_ms: int) -> AcrWs__WsMessage | None:
    me = self()
    reader = acr_ws__wsconn_reader(conn)
    acr_ws__ws_flush_read_answers()
    if (not al_truthy(acr_ws____acr_rt_pid_alive(reader))):
        return None
    else:
        send(reader, AcrWs__WsReadMsg(me, timeout_ms))
        if ((timeout_ms < 0) or (timeout_ms > 1000000000000)):
            return acr_ws__ws_await_read_inf(reader, 50)
        else:
            return acr_ws__ws_await_read_bounded(reader, 50, al_wrap((timeout_ms + 5000)))

# Receive the next WebSocket message using the connection's configured read timeout.
# !caps: !actors
def acr_ws__acr_ws_recv(conn: AcrWs__WsConn) -> AcrWs__WsMessage | None:
    return acr_ws__acr_ws_recv_timeout(conn, acr_ws__wsconn_timeout_ms(conn))

# Abandon a wedged Close handshake: kill the reader (and with it any TLS pump) and queue WsWriterStop,
# which the writer runs as soon as its bounded in-progress write returns, closing the socket exactly once.
# local
# !caps: !actors
def acr_ws__ws_force_teardown(conn: AcrWs__WsConn) -> bool:
    me = self()
    writer = acr_ws__wsconn_writer(conn)
    reader = acr_ws__wsconn_reader(conn)
    sup.exit_actor(reader, sym("kill"))
    send(writer, AcrWs__WsWriterStop(me))
    __xar_msg = recv_timeout(1000)  # recv-match
    if __xar_msg is None:
        None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, reader)):
                True
    return acr_ws__ws_flush_read_answers()

# Perform a clean, idempotent RFC 6455 Close handshake (validating UTF-8 reason and wire close code),
# stop helper actors, drain monitor notices, and close fd. Returns nil for an invalid code/reason or
# when the writer could not finish within 5 s (the connection is then torn down forcibly).
# !caps: !actors
def acr_ws__acr_ws_close(conn: AcrWs__WsConn, code: int, reason: str) -> bool:
    if ((not al_truthy(wire.ws_valid_utf8_p(reason))) or
        ((code <= 0) and (al_len(reason) > 0)) or
        ((code > 0) and (not al_truthy(wire.ws_valid_close_code_p(code))))):
        return None
    else:
        me = self()
        writer = acr_ws__wsconn_writer(conn)
        reader = acr_ws__wsconn_reader(conn)
        acr_ws__ws_flush_read_answers()
        acr_ws__ws_flush_write_acks()
        monitor(writer)
        monitor(reader)
        send(writer, AcrWs__WsWriteClose(me, code, reason, None))
        w_state = (
            lambda __xar_msg:
                (
                    sym("timeout")
                    if (__xar_msg is None)
                    else (
                        lambda __xar_m:
                            (
                                (lambda from_, already: (sym("already") if al_truthy(already) else sym("sent")))(__xar_m.from_, __xar_m.already_closed)
                                if (isinstance(__xar_m, AcrWs__WsWriteAck) and (lambda from_, already: al_equal(from_, writer))(__xar_m.from_, __xar_m.already_closed))
                                else (
                                    (lambda p: sym("dead"))(head(tail(__xar_m)))
                                    if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, writer))(head(tail(__xar_m))))
                                    else None
                                )
                            )
                    )(__xar_msg[1])
                )
        )(recv_timeout(5000))
        if al_eq(w_state, sym("dead")):
            __xar_msg = recv_timeout(50)  # recv-match
            if __xar_msg is None:
                True
            else:
                __xar_m = __xar_msg[1]
                match __xar_m:
                    case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, reader)):
                        True
            return True
        elif al_eq(w_state, sym("timeout")):
            acr_ws__ws_force_teardown(conn)
            return None
        else:
            if al_eq(w_state, sym("sent")):
                send(reader, AcrWs__WsReaderDrainClose(me, 500))
            else:
                send(reader, AcrWs__WsReaderStop(me))
            answered = (
                lambda __xar_msg:
                    (
                        None
                        if (__xar_msg is None)
                        else (
                            lambda __xar_m:
                                (
                                    (lambda from_: True)(__xar_m.from_)
                                    if (isinstance(__xar_m, AcrWs__WsReadAns) and (lambda from_: al_equal(from_, reader))(__xar_m.from_))
                                    else (
                                        (lambda p: True)(head(tail(__xar_m)))
                                        if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, reader))(head(tail(__xar_m))))
                                        else None
                                    )
                                )
                        )(__xar_msg[1])
                    )
            )(recv_timeout(1500))
            if al_truthy(answered):
                None
            else:
                sup.exit_actor(reader, sym("kill"))
            send(writer, AcrWs__WsWriterStop(me))
            __xar_msg = recv_timeout(2000)  # recv-match
            if __xar_msg is None:
                None
            else:
                __xar_m = __xar_msg[1]
                match __xar_m:
                    case AcrWs__WsWriteAck(from_, _, _) if al_equal(from_, writer):
                        True
                    case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, writer)):
                        True
            __xar_msg = recv_timeout(200)  # recv-match
            if __xar_msg is None:
                None
            else:
                __xar_m = __xar_msg[1]
                match __xar_m:
                    case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, writer)):
                        True
            __xar_msg = recv_timeout(200)  # recv-match
            if __xar_msg is None:
                None
            else:
                __xar_m = __xar_msg[1]
                match __xar_m:
                    case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, reader)):
                        True
            acr_ws__ws_flush_read_answers()
            return True

# Per-connection green actor: performs Upgrade handshake, invokes user handler, and cleans up.
# local
# !caps: (!io !fs-ro !actors !e)
def acr_ws__ws_conn_actor[R](cfd: int, handler: Callable[[AcrWs__WsConn], R], opts: AcrWs__WsOpts, reaper: Pid[AcrWs__WsReaperMsg]) -> str:
    conn = acr_ws__ws_upgrade_impl(cfd, opts, self())
    if (conn is None):
        net.acr_tcp_close(cfd)
        send(reaper, AcrWs__WsReaperClosed(self()))
        return sym("bad-upgrade")
    else:
        send(reaper, AcrWs__WsReaperTrack(self(), acr_ws__wsconn_writer(conn), acr_ws__wsconn_reader(conn)))
        handler(conn)
        acr_ws__acr_ws_close(conn, 1000, "")
        send(reaper, AcrWs__WsReaperClosed(self()))
        return sym("ok")

# Cleanly close socket fd and terminate helper actors when a WebSocket connection actor crashes.
# local
# !caps: (!io !actors)
def acr_ws__ws_reaper_cleanup(tr: AcrWs__WsConnTrack) -> bool:
    w = acr_ws__wsconntrack_writer(tr)
    r = acr_ws__wsconntrack_reader(tr)
    net.acr_tcp_close(acr_ws__wsconntrack_cfd(tr))
    if (not (r is None)):
        sup.exit_actor(r, sym("kill"))
    if (not (w is None)):
        sup.exit_actor(w, sym("kill"))
    return True

# Close every active connection socket, monitor helper actors, kill all active actors, and return the
# grouped set of handles still owing a 'down notice.
# local
# !caps: (!io !actors)
def acr_ws__ws_reaper_kill_all(active: dict[Pid[AcrWs__WsConnReply], AcrWs__WsConnTrack], pids: list[Pid[AcrWs__WsConnReply]], pending: AcrWs__WsPendingDowns) -> AcrWs__WsPendingDowns:
    if (pids is None):
        return pending
    else:
        cpid = head(pids)
        tr = active.get(cpid)
        w = acr_ws__wsconntrack_writer(tr)
        r = acr_ws__wsconntrack_reader(tr)
        p1 = acr_ws__make_wspendingdowns(
            map_put(acr_ws__wspendingdowns_conns(pending), cpid, True),
            acr_ws__wspendingdowns_writers(pending),
            acr_ws__wspendingdowns_readers(pending)
        )
        p2 = (
            (monitor(r), acr_ws__make_wspendingdowns(
                acr_ws__wspendingdowns_conns(p1),
                acr_ws__wspendingdowns_writers(p1),
                map_put(acr_ws__wspendingdowns_readers(p1), r, True)
            ))[-1]
            if (not (r is None))
            else p1
        )
        p3 = (
            (monitor(w), acr_ws__make_wspendingdowns(
                acr_ws__wspendingdowns_conns(p2),
                map_put(acr_ws__wspendingdowns_writers(p2), w, True),
                acr_ws__wspendingdowns_readers(p2)
            ))[-1]
            if (not (w is None))
            else p2
        )
        net.acr_tcp_close(acr_ws__wsconntrack_cfd(tr))
        sup.exit_actor(cpid, sym("kill"))
        if (not (r is None)):
            sup.exit_actor(r, sym("kill"))
        if (not (w is None)):
            sup.exit_actor(w, sym("kill"))
        return acr_ws__ws_reaper_kill_all(active, tail(pids), p3)

# Count of killed actors still owing a 'down notice across all three protocol maps.
# local
def acr_ws__ws_pending_downs_count(pending: AcrWs__WsPendingDowns) -> int:
    return al_wrap((al_len(acr_ws__wspendingdowns_conns(pending)) + al_wrap((al_len(acr_ws__wspendingdowns_writers(pending)) + al_len(acr_ws__wspendingdowns_readers(pending))))))

# Wait for 'down from every killed connection/reader/writer actor (or deadline), cleaning up late arrivals.
# local
# !caps: (!io !actors)
def acr_ws__ws_reaper_await_downs(pending: AcrWs__WsPendingDowns, deadline_ns: int) -> bool:
    if al_num_eq(acr_ws__ws_pending_downs_count(pending), 0):
        return True
    else:
        rem_ms = al_div((deadline_ns - sys_time_ns()), 1000000)
        if (rem_ms <= 0):
            return None
        else:
            __xar_msg = recv_timeout(rem_ms)  # recv-match
            if __xar_msg is None:
                return None
            else:
                __xar_m = __xar_msg[1]
                match __xar_m:
                    case [_xa_m0, p, _] if _xa_m0 == sym("down"):
                        return acr_ws__ws_reaper_await_downs((
                            (
                                lambda cm, wm, rm:
                                    acr_ws__make_wspendingdowns(
                                        (map_del(cm, p) if (p in cm) else cm),
                                        (map_del(wm, p) if (p in wm) else wm),
                                        (map_del(rm, p) if (p in rm) else rm)
                                    )
                            )(acr_ws__wspendingdowns_conns(pending), acr_ws__wspendingdowns_writers(pending), acr_ws__wspendingdowns_readers(pending))
                            if al_truthy(pidp(p))
                            else pending
                        ), deadline_ns)
                    case AcrWs__WsReaperTrack(_, writer, reader):
                        monitor(reader)
                        monitor(writer)
                        sup.exit_actor(reader, sym("kill"))
                        sup.exit_actor(writer, sym("kill"))
                        return acr_ws__ws_reaper_await_downs(acr_ws__make_wspendingdowns(
                            acr_ws__wspendingdowns_conns(pending),
                            map_put(acr_ws__wspendingdowns_writers(pending), writer, True),
                            map_put(acr_ws__wspendingdowns_readers(pending), reader, True)
                        ), deadline_ns)
                    case AcrWs__WsReaperAccept(cfd):
                        net.acr_tcp_close(cfd)
                        return acr_ws__ws_reaper_await_downs(pending, deadline_ns)

# Connection spawner & crash-cleanup reaper for supervised WebSocket servers.
# local
# !caps: (!io !fs-ro !actors !e)
def acr_ws__ws_reaper_loop[R](handler: Callable[[AcrWs__WsConn], R], opts: AcrWs__WsOpts, reaper_self: Pid[AcrWs__WsReaperMsg], active: dict[Pid[AcrWs__WsConnReply], AcrWs__WsConnTrack]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case [_xa_m0, cpid, reason] if _xa_m0 == sym("down"):
            if (al_truthy(pidp(cpid)) and (cpid in active)):
                if (not al_eq(reason, sym("normal"))):
                    acr_ws__ws_reaper_cleanup(active.get(cpid))
                return acr_ws__ws_reaper_loop(handler, opts, reaper_self, map_del(active, cpid))
            else:
                return acr_ws__ws_reaper_loop(handler, opts, reaper_self, active)
        case AcrWs__WsReaperAccept(cfd):
            cpid = spawn((lambda : acr_ws__ws_conn_actor(cfd, handler, opts, reaper_self)), None)
            monitor(cpid)
            return acr_ws__ws_reaper_loop(handler, opts, reaper_self, map_put(active, cpid, acr_ws__make_wsconntrack(cfd, None, None)))
        case AcrWs__WsReaperTrack(cpid, writer, reader):
            if (cpid in active):
                tr = active.get(cpid)
                return acr_ws__ws_reaper_loop(handler, opts, reaper_self, map_put(active, cpid, acr_ws__make_wsconntrack(acr_ws__wsconntrack_cfd(tr), writer, reader)))
            else:
                return acr_ws__ws_reaper_loop(handler, opts, reaper_self, active)
        case AcrWs__WsReaperClosed(cpid):
            return acr_ws__ws_reaper_loop(handler, opts, reaper_self, (map_del(active, cpid) if (cpid in active) else active))
        case AcrWs__WsReaperStop(reply_to):
            pending = acr_ws__ws_reaper_kill_all(active, map_keys(active), acr_ws__make_wspendingdowns({}, {}, {}))
            acr_ws__ws_reaper_await_downs(pending, (sys_time_ns() + 2000000000))
            send(reply_to, AcrWs__WsReaperStopped(reaper_self))
            return sym("stopped")
        case _:
            return acr_ws__ws_reaper_loop(handler, opts, reaper_self, active)

# Supervised TCP accept loop forwarding each accepted socket to the WebSocket reaper.
# local
# !caps: (!io !actors)
def acr_ws__ws_accept_loop(lfd: int, reaper: Pid[AcrWs__WsReaperMsg], poll_ms: int) -> str:
    cfd = net.acr_tcp_accept_opt(lfd, poll_ms)
    if (not (cfd is None)):
        send(reaper, AcrWs__WsReaperAccept(cfd))
    return acr_ws__ws_accept_loop(lfd, reaper, poll_ms)

# Open the shared WS/WSS TCP listener and supervise the accept loop feeding its reaper.
# Return the server handle, or nil if the port cannot be bound.
# macro
def acr_ws__ws_serve_listener(port, opts, child, reaper_expr):
    return [sym("let"), [[sym("lp"), [sym("net/acr-tcp-listen-opt"), port]]], [sym("if"), [sym("null"), sym("lp")], None, [sym("let*"), [[sym("lfd"), [sym("car"), sym("lp")]], [sym("bound-port"), [sym("cdr"), sym("lp")]], [sym("poll-ms"), [sym("wsopts-accept-poll-ms"), opts]], [sym("reaper"), reaper_expr], [sym("specs"), [sym("list"), [sym("sup/acr-child-spec"), child, [sym("lambda"), None, [sym("ws-accept-loop"), sym("lfd"), sym("reaper"), sym("poll-ms")]]]]], [[sym("sup-pid"), [sym("pid"), sym("sup/supctl")]], [sym("sup/start-supervisor-typed-opts"), [sym("quote"), sym("one-for-one")], sym("specs"), 100, 60]], [sym("_ready"), [sym("recv-match"), [[sym("list"), [sym("quote"), sym("sup-ready")], sym("p"), sym("_")], sym(":when"), [sym("equal"), sym("p"), sym("sup-pid")], [sym("quote"), sym("ok")]], [[sym(":after"), 5000], [sym("quote"), sym("timeout")]]]]], [sym("make-wsserver"), sym("lfd"), sym("bound-port"), sym("sup-pid"), sym("reaper")]]]]

# Start a supervised green-actor WebSocket server on port (0 = ephemeral) with custom WsOpts.
# !caps: (!io !fs-ro !actors !e)
def acr_ws__acr_ws_serve_opts[R](port: int, handler: Callable[[AcrWs__WsConn], R], opts: AcrWs__WsOpts) -> AcrWs__WsServer | None:
    return acr_ws__ws_serve_listener(port, opts, sym("ws-listener"), spawn((lambda : acr_ws__ws_reaper_loop(handler, opts, self(), {})), None))

# Start a supervised green-actor WebSocket server on port (0 = ephemeral) with default WsOpts.
# !caps: (!io !fs-ro !actors !e)
def acr_ws__acr_ws_serve[R](port: int, handler: Callable[[AcrWs__WsConn], R]) -> AcrWs__WsServer | None:
    return acr_ws__acr_ws_serve_opts(port, handler, acr_ws__acr_ws_default_opts())

# Return the bound TCP port number of a running WebSocket server.
def acr_ws__acr_ws_port(srv: AcrWs__WsServer) -> int:
    return acr_ws__wsserver_port(srv)

# Cleanly stop a running WebSocket server: stop supervisor, close listener socket, stop reaper.
# !caps: (!io !actors)
def acr_ws__acr_ws_stop(srv: AcrWs__WsServer) -> bool:
    sup_pid = acr_ws__wsserver_sup(srv)
    lfd = acr_ws__wsserver_lfd(srv)
    reaper = acr_ws__wsserver_reaper(srv)
    me = self()
    send(sup_pid, cons(sym("stop"), cons(me, None)))
    net.acr_tcp_close(lfd)
    __xar_msg = recv_timeout(5000)  # recv-match
    if __xar_msg is None:
        sym("timeout")
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case [_xa_m0, p] if (_xa_m0 == sym("sup-stopped") and al_equal(p, sup_pid)):
                sym("ok")
    send(reaper, AcrWs__WsReaperStop(me))
    __xar_msg = recv_timeout(5000)  # recv-match
    if __xar_msg is None:
        sym("timeout")
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrWs__WsReaperStopped(p) if al_equal(p, reaper):
                sym("ok")
    return True

# Result of reading an HTTP Upgrade header block from a TLS stream; both carry the latest TLS state.
@dataclass(frozen=True)
class AcrWs__WssTlsHdrOk:
    tconn: tls.Tlsconnection
    block: str
    rest: str

@dataclass(frozen=True)
class AcrWs__WssTlsHdrErr:
    tconn: tls.Tlsconnection
    tag: str
    detail: str

AcrWs__WssTlsHdr = AcrWs__WssTlsHdrOk | AcrWs__WssTlsHdrErr

# Result of parsing one WebSocket frame from buffered plaintext: bytes still needed past the offset,
# a complete frame and the bytes it used, or a protocol error with its close code.
@dataclass(frozen=True)
class AcrWs__WssParseNeed:
    need: int

@dataclass(frozen=True)
class AcrWs__WssParseFrame:
    fin: bool
    opcode: int
    payload: str
    used: int

@dataclass(frozen=True)
class AcrWs__WssParseErr:
    code: int
    detail: str

AcrWs__WssParse = AcrWs__WssParseNeed | AcrWs__WssParseFrame | AcrWs__WssParseErr

# Messages accepted by a WSS TLS pump actor: credits returned by the reader as it consumes chunks.
@dataclass(frozen=True)
class AcrWs__WssPumpCredit:
    n: int

AcrWs__WssPumpCmd = AcrWs__WssPumpCredit

# WSS reader buffering state: plaintext buf from off, unjoined chunks (newest first) with their byte
# count, bytes needed for progress, fragmented-message reassembly, pump EOF / terminal flags, and the
# auto-Pong window: whether a Pong awaits the writer's acknowledgement, and the latest unanswered Ping.
@dataclass(frozen=True)
class AcrWs__WssRd:
    buf: str
    off: int
    pend: list[str]
    pend_len: int
    need: int
    frag_op: int
    frag_len: int
    frag_parts: list[str]
    frag_count: int
    eof: bool
    closed: bool
    pong_out: bool
    pong_pend: str | None

# One reader step: the updated buffering state and the message to deliver (nil on timeout or EOF).
@dataclass(frozen=True)
class AcrWs__WssRdOut:
    st: AcrWs__WssRd
    msg: AcrWs__WsMessage | None

# Extract the underlying TCP socket descriptor from a TLSConnection.
# local
def acr_ws__wss_tls_fd(conn: tls.Tlsconnection) -> int:
    __xar_m = conn
    if False:
        return f
    else:
        return None

# Write complete plaintext data through TLS, returning the updated connection or nil (socket closed).
# local
# !caps: !io
def acr_ws__wss_tls_write_all(conn: tls.Tlsconnection, data: str) -> tls.Tlsconnection | None:
    return tls.acr_tls_write(conn, data)

# Milliseconds left before an absolute deadline (at least 1 while time remains, 0 once expired).
# local
# !caps: !io
def acr_ws__wss_ms_left(deadline_ns: int) -> int:
    left = al_wrap((deadline_ns - sys_time_ns()))
    if (left <= 0):
        return 0
    else:
        return al_wrap((al_wrap((left // 1000000)) + 1))

# Absolute deadline for a relative timeout, or -1 for an infinite (negative or overflow-clamped) timeout.
# local
# !caps: !io
def acr_ws__wss_deadline(timeout_ms: int) -> int:
    if (timeout_ms < 0):
        return -1
    else:
        now = sys_time_ns()
        max_ms = al_wrap((al_wrap((1152921504606846975 - now)) // 1000000))
        if (timeout_ms > max_ms):
            return -1
        else:
            return al_wrap((now + al_wrap((timeout_ms * 1000000))))

# Split a completed WSS TLS Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes.
# local
def acr_ws__wss_tls_hdr_split(conn: tls.Tlsconnection, full: str, idx: int, max_bytes: int) -> AcrWs__WssTlsHdr:
    if (idx > max_bytes):
        return AcrWs__WssTlsHdrErr(conn, sym("too-large"), "header too large")
    else:
        after = al_wrap((idx + 4))
        flen = al_len(full)
        return AcrWs__WssTlsHdrOk(
            conn,
            al_sub(full, 0, idx),
            ("" if al_num_eq(after, flen) else al_sub(full, after, flen))
        )

# O(N) TLS header gather loop: accumulates decrypted records in parts and probes only (tail + data)
# for "\r\n\r\n" under one deadline-ns (prevents quadratic copying on 1-byte TLS record trickles).
# local
# !caps: !io
def acr_ws__wss_tls_hdr_gather(conn: tls.Tlsconnection, parts: list[str], total: int, tail_2: str, max_bytes: int, deadline_ns: int, empty_budget: int) -> AcrWs__WssTlsHdr:
    if (total >= al_wrap((max_bytes + 4))):
        return AcrWs__WssTlsHdrErr(conn, sym("too-large"), "header too large")
    else:
        ms = acr_ws__ws_hdr_ms_left(deadline_ns)
        if al_num_eq(ms, 0):
            return AcrWs__WssTlsHdrErr(conn, sym("timeout"), "header read timeout")
        else:
            rd = tls.acr_tls_read(conn, ms)
            if (rd is None):
                return AcrWs__WssTlsHdrErr(conn, sym("eof"), "tls read failed")
            elif (not stringp(tail(rd))):
                return AcrWs__WssTlsHdrErr(head(rd), sym("eof"), "unexpected eof in headers")
            elif al_num_eq(al_len(tail(rd)), 0):
                if (empty_budget <= 0):
                    return AcrWs__WssTlsHdrErr(head(rd), sym("eof"), "empty record flood")
                else:
                    return acr_ws__wss_tls_hdr_gather(head(rd), parts, total, tail_2, max_bytes, deadline_ns, al_wrap((empty_budget - 1)))
            else:
                data = tail(rd)
                probe = (data if al_num_eq(al_len(tail_2), 0) else (tail_2 + data))
                k = string_find(probe, "\r\n\r\n", 0)
                next_parts = cons(data, parts)
                next_total = al_wrap((total + al_len(data)))
                if (k >= 0):
                    return acr_ws__wss_tls_hdr_split(head(rd), acr_ws__ws_join_chunks(next_parts), al_wrap((al_wrap((total - al_len(tail_2))) + k)), max_bytes)
                else:
                    return acr_ws__wss_tls_hdr_gather(head(rd), next_parts, next_total, acr_ws__ws_tail(probe, 3), max_bytes, deadline_ns, 32)

# Read HTTP headers from TLS until "\r\n\r\n" (bounded by max-bytes and one absolute deadline) in O(N) time.
# A nil TLS read is terminal, so every error returns the latest state for the caller to close.
# local
# !caps: !io
def acr_ws__wss_tls_read_http_hdr(conn: tls.Tlsconnection, buf: str, max_bytes: int, deadline_ns: int, scan_from: int, empty_budget: int) -> AcrWs__WssTlsHdr:
    blen = al_len(buf)
    idx = (-1 if al_num_eq(blen, 0) else string_find(buf, "\r\n\r\n", scan_from))
    if (idx >= 0):
        return acr_ws__wss_tls_hdr_split(conn, buf, idx, max_bytes)
    elif (blen >= al_wrap((max_bytes + 4))):
        return AcrWs__WssTlsHdrErr(conn, sym("too-large"), "header too large")
    else:
        return acr_ws__wss_tls_hdr_gather(conn, (None if al_num_eq(blen, 0) else [buf]), blen, acr_ws__ws_tail(buf, 3), max_bytes, deadline_ns, empty_budget)

# Finish parsing once header and payload length are known: wait for the whole frame, then unmask it.
# Guard against 61-bit fixnum wraparound when plen approaches 2^60 - 1.
# local
def acr_ws__wss_parse_body(buf: str, off: int, n: int, fin: bool, opcode: int, masked: bool, hlen: int, plen: int) -> AcrWs__WssParse:
    hdr = al_wrap((hlen + (4 if al_truthy(masked) else 0)))
    fx_max = 1152921504606846975
    if ((n < hdr) or (plen > al_wrap((n - hdr)))):
        return AcrWs__WssParseNeed((fx_max if (plen > al_wrap((fx_max - hdr))) else al_wrap((hdr + plen))))
    else:
        pstart = al_wrap((off + hdr))
        return AcrWs__WssParseFrame(
            fin,
            opcode,
            (
                wire.ws_unmask(buf, pstart, plen, al_wrap((off + hlen)))
                if al_truthy(masked)
                else al_sub(buf, pstart, al_wrap((pstart + plen)))
            ),
            al_wrap((hdr + plen))
        )

# Parse and validate one RFC 6455 frame at buf[off..]: RSV, opcode, control-frame FIN and length,
# mask direction, minimal length encoding, and max-frame-bytes, reporting errors as soon as known.
# local
def acr_ws__wss_parse_frame(buf: str, off: int, is_client: bool, max_frame_bytes: int) -> AcrWs__WssParse:
    n = al_wrap((al_len(buf) - off))
    if (n < 2):
        return AcrWs__WssParseNeed(2)
    else:
        b0 = al_at(buf, off)
        b1 = al_at(buf, al_wrap((off + 1)))
        fin = al_bool((not al_num_eq((b0 & 128), 0)))
        rsv = (b0 & 112)
        opcode = (b0 & 15)
        masked = al_bool((not al_num_eq((b1 & 128), 0)))
        len7 = (b1 & 127)
        is_ctrl = al_bool((opcode >= 8))
        hlen = (4 if al_num_eq(len7, 126) else (10 if al_num_eq(len7, 127) else 2))
        if (not al_num_eq(rsv, 0)):
            return AcrWs__WssParseErr(1002, "non-zero RSV bits")
        elif (not al_truthy(wire.ws_valid_opcode_p(opcode))):
            return AcrWs__WssParseErr(1002, "unsupported opcode")
        elif (al_truthy(is_ctrl) and (not al_truthy(fin))):
            return AcrWs__WssParseErr(1002, "fragmented control frame")
        elif (al_truthy(is_ctrl) and (len7 > 125)):
            return AcrWs__WssParseErr(1002, "control frame payload > 125")
        elif ((not al_truthy(is_client)) and (not al_truthy(masked))):
            return AcrWs__WssParseErr(1002, "unmasked client frame")
        elif (al_truthy(is_client) and al_truthy(masked)):
            return AcrWs__WssParseErr(1002, "masked server frame")
        elif (len7 <= 125):
            if (len7 > max_frame_bytes):
                return AcrWs__WssParseErr(1009, "frame exceeds max-frame-bytes")
            else:
                return acr_ws__wss_parse_body(buf, off, n, fin, opcode, masked, 2, len7)
        elif (n < hlen):
            return AcrWs__WssParseNeed(hlen)
        elif al_num_eq(len7, 126):
            plen = wire.u16_be_at(buf, al_wrap((off + 2)))
            if (plen < 126):
                return AcrWs__WssParseErr(1002, "non-minimal 16-bit payload length")
            elif (plen > max_frame_bytes):
                return AcrWs__WssParseErr(1009, "frame exceeds max-frame-bytes")
            else:
                return acr_ws__wss_parse_body(buf, off, n, fin, opcode, masked, 4, plen)
        else:
            hi = wire.u32_be_at(buf, al_wrap((off + 2)))
            lo = wire.u32_be_at(buf, al_wrap((off + 6)))
            max_hi = (max_frame_bytes >> 32)
            max_lo = (max_frame_bytes & 4294967295)
            if (not al_num_eq((hi & 2147483648), 0)):
                return AcrWs__WssParseErr(1002, "64-bit payload length has MSB set")
            elif (al_num_eq(hi, 0) and (lo < 65536)):
                return AcrWs__WssParseErr(1002, "non-minimal 64-bit payload length")
            elif ((hi > max_hi) or (al_num_eq(hi, max_hi) and (lo > max_lo))):
                return AcrWs__WssParseErr(1009, "frame exceeds max-frame-bytes")
            else:
                return acr_ws__wss_parse_body(buf, off, n, fin, opcode, masked, 10, (al_wrap((hi << 32)) | lo))

# Maximum frames (including empty continuations) in one fragmented message, for ws:// and wss://.
# local
def acr_ws__wss_max_fragments() -> int:
    return 65536

# Plaintext chunks the pump may forward before it must wait for reader credit.
# local
def acr_ws__wss_pump_window() -> int:
    return 16

# Fresh reader state holding the plaintext left over from the HTTP upgrade.
# local
def acr_ws__wss_rd_init(leftover: str) -> AcrWs__WssRd:
    return acr_ws__make_wssrd(leftover, 0, None, 0, 2, 0, 0, None, 0, None, None, None, None)

# Copy a WssRd, replacing the named fields: (wssrd-copy st buf expr off expr ...). Every other field is
# read from st through its accessor, in declaration order.
# macro
def acr_ws__wssrd_copy(st, *kvs):
    defaults = [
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
    ]
    find = (lambda self, k, xs: (None if (xs is None) else (xs if al_eq(head(xs), k) else self(self, k, tail(tail(xs))))))
    fill = (lambda self, fields: (
        None
        if (fields is None)
        else (
            lambda field:
                (
                    lambda hit:
                        cons((tail(field) if (hit is None) else head(tail(hit))), self(self, tail(fields)))
                )(find(find, head(field), kvs))
        )(head(fields))
    ))
    return [sym("make-wssrd"), *(fill(fill, defaults))]

# Copy a reader state with new buffer position, need, and fragment state.
# local
def acr_ws__wss_rd_with(st: AcrWs__WssRd, buf: str, off: int, need: int, frag_op: int, frag_len: int, frag_parts: list[str], frag_count: int) -> AcrWs__WssRd:
    return acr_ws__wssrd_copy(st, buf, buf, off, off, need, need, frag_op, frag_op, frag_len, frag_len, frag_parts, frag_parts, frag_count, frag_count)

# Terminal reader state: every buffer released and further reads answered with nil.
# local
def acr_ws__wss_rd_closed(st: AcrWs__WssRd) -> AcrWs__WssRd:
    return acr_ws__make_wssrd("", 0, None, 0, 2, 0, 0, None, 0, True, True, None, None)

# Join pending chunks onto the unread tail of buf in one copy.
# local
def acr_ws__wss_rd_compact(st: AcrWs__WssRd) -> AcrWs__WssRd:
    buf = acr_ws__wssrd_buf(st)
    tail_2 = al_sub(buf, acr_ws__wssrd_off(st), al_len(buf))
    return acr_ws__wssrd_copy(st, buf, bytes_concat(cons(tail_2, reverse(acr_ws__wssrd_pend(st)))), off, 0, pend, None, pend_len, 0)

# Queue one plaintext chunk from the pump without copying the buffer.
# local
def acr_ws__wss_rd_add_chunk(st: AcrWs__WssRd, chunk: str) -> AcrWs__WssRd:
    return acr_ws__wssrd_copy(st, pend, cons(chunk, acr_ws__wssrd_pend(st)), pend_len, al_wrap((acr_ws__wssrd_pend_len(st) + al_len(chunk))))

# Record that the pump finished (TLS EOF, close_notify, or a terminal TLS error).
# local
def acr_ws__wss_rd_set_eof(st: AcrWs__WssRd) -> AcrWs__WssRd:
    return acr_ws__wssrd_copy(st, eof, True)

# Copy a reader state with a new auto-Pong window (in-flight flag and pending Ping payload).
# local
def acr_ws__wss_rd_pong(st: AcrWs__WssRd, out: bool, pending: str | None) -> AcrWs__WssRd:
    return acr_ws__wssrd_copy(st, pong_out, out, pong_pend, pending)

# Queue a frame on the writer without waiting for its acknowledgement, so a backpressured writer cannot
# stretch a receive past its deadline; the acknowledgement comes back to this reader.
# local
# !caps: !actors
def acr_ws__wss_post_frame(writer: Pid[AcrWs__WsWriterCmd], opcode: int, payload: str) -> bool:
    me: Pid[AcrWs__WsWriterReply] = self()
    return send(writer, AcrWs__WsWriteFrame(me, opcode, True, payload))

# Answer a Ping. At most one Pong is in flight: while the writer has not acknowledged it, only the
# latest Ping payload is remembered (RFC 6455 5.5.3), so a Ping flood cannot queue unbounded Pong
# records on the writer or acknowledgements on this reader.
# local
# !caps: !actors
def acr_ws__wss_rd_queue_pong(st: AcrWs__WssRd, writer: Pid[AcrWs__WsWriterCmd], payload: str) -> AcrWs__WssRd:
    if al_truthy(acr_ws__wssrd_pong_out(st)):
        return acr_ws__wss_rd_pong(st, True, payload)
    else:
        acr_ws__wss_post_frame(writer, 10, payload)
        return acr_ws__wss_rd_pong(st, True, None)

# A writer acknowledgement retires the in-flight Pong: send the latest pending Ping's Pong, if any,
# or leave the window empty. Terminal states ignore it (only the Close acknowledgement remains).
# local
# !caps: !actors
def acr_ws__wss_rd_pong_acked(st: AcrWs__WssRd, writer: Pid[AcrWs__WsWriterCmd]) -> AcrWs__WssRd:
    pending = acr_ws__wssrd_pong_pend(st)
    if al_truthy(acr_ws__wssrd_closed(st)):
        return st
    elif (pending is None):
        return acr_ws__wss_rd_pong(st, None, None)
    else:
        acr_ws__wss_post_frame(writer, 10, pending)
        return acr_ws__wss_rd_pong(st, True, None)

# Queue a Close frame (at most once per connection) on the writer, optionally closing the transport.
# local
# !caps: !actors
def acr_ws__wss_post_close(writer: Pid[AcrWs__WsWriterCmd], code: int, reason: str, shutdown: bool) -> bool:
    me: Pid[AcrWs__WsWriterReply] = self()
    return send(writer, AcrWs__WsWriteClose(me, code, reason, shutdown))

# Fail the connection with a protocol error: queue the Close and deliver a terminal 'error message.
# local
# !caps: !actors
def acr_ws__wss_rd_fail(writer: Pid[AcrWs__WsWriterCmd], code: int, detail: str) -> AcrWs__WssRdOut:
    acr_ws__wss_post_close(writer, code, detail, None)
    return acr_ws__make_wssrdout(
        acr_ws__wss_rd_closed(acr_ws__wss_rd_init("")),
        acr_ws__make_wsmessage(sym("error"), detail, code)
    )

# Handle a validated peer Close frame: check status code and UTF-8 reason, echo Close, and finish.
# local
# !caps: !actors
def acr_ws__wss_rd_close_frame(writer: Pid[AcrWs__WsWriterCmd], payload: str) -> AcrWs__WssRdOut:
    plen = al_len(payload)
    done = acr_ws__wss_rd_closed(acr_ws__wss_rd_init(""))
    if al_num_eq(plen, 0):
        acr_ws__wss_post_close(writer, 0, "", None)
        return acr_ws__make_wssrdout(done, acr_ws__make_wsmessage(sym("close"), "", 1005))
    elif al_num_eq(plen, 1):
        return acr_ws__wss_rd_fail(writer, 1002, "invalid close payload length")
    else:
        code = wire.u16_be_at(payload, 0)
        reason = (al_sub(payload, 2, plen) if (plen > 2) else "")
        if (not al_truthy(wire.ws_valid_close_code_p(code))):
            return acr_ws__wss_rd_fail(writer, 1002, "invalid close status code")
        elif (not al_truthy(wire.ws_valid_utf8_p(reason))):
            return acr_ws__wss_rd_fail(writer, 1007, "invalid UTF-8 in close reason")
        else:
            acr_ws__wss_post_close(writer, code, reason, None)
            return acr_ws__make_wssrdout(done, acr_ws__make_wsmessage(sym("close"), reason, code))

# True when a non-negative WSS deadline has elapsed.
# local
# !caps: !io
def acr_ws__wss_deadline_expired_p(deadline_ns: int) -> bool:
    return (al_bool((deadline_ns >= 0)) and al_bool(al_num_eq(acr_ws__wss_ms_left(deadline_ns), 0)))

# Wait (until the deadline, -1 = forever, 0 ms = non-blocking poll of already-queued pump chunks) for the
# pump's next chunk or EOF, returning credit for each chunk consumed and retiring the in-flight Pong on each
# writer acknowledgement; on timeout the state is returned with a nil message.
# local
# !caps: (!io !actors)
def acr_ws__wss_rd_wait(st: AcrWs__WssRd, is_client: bool, max_frame_bytes: int, writer: Pid[AcrWs__WsWriterCmd], pump: Pid[AcrWs__WssPumpCmd] | None, deadline_ns: int) -> AcrWs__WssRdOut:
    ms = (-1 if (deadline_ns < 0) else acr_ws__wss_ms_left(deadline_ns))
    if (ms < 0):
        __xar_msg = recv()  # recv-match
        match __xar_msg:
            case AcrWs__WsReaderPumpData(chunk):
                if (pump is None):
                    None
                else:
                    send(pump, AcrWs__WssPumpCredit(1))
                return acr_ws__wss_rd_next(acr_ws__wss_rd_add_chunk(st, chunk), is_client, max_frame_bytes, writer, pump, deadline_ns)
            case AcrWs__WsReaderPumpEof():
                return acr_ws__wss_rd_next(acr_ws__wss_rd_set_eof(st), is_client, max_frame_bytes, writer, pump, deadline_ns)
            case AcrWs__WsWriteAck(_, _, _):
                return acr_ws__wss_rd_wait(acr_ws__wss_rd_pong_acked(st, writer), is_client, max_frame_bytes, writer, pump, deadline_ns)
    else:
        __xar_msg = recv_timeout(ms)  # recv-match
        if __xar_msg is None:
            return acr_ws__make_wssrdout(st, None)
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrWs__WsReaderPumpData(chunk):
                    if (pump is None):
                        None
                    else:
                        send(pump, AcrWs__WssPumpCredit(1))
                    return acr_ws__wss_rd_next(acr_ws__wss_rd_add_chunk(st, chunk), is_client, max_frame_bytes, writer, pump, deadline_ns)
                case AcrWs__WsReaderPumpEof():
                    return acr_ws__wss_rd_next(acr_ws__wss_rd_set_eof(st), is_client, max_frame_bytes, writer, pump, deadline_ns)
                case AcrWs__WsWriteAck(_, _, _):
                    return acr_ws__wss_rd_wait(acr_ws__wss_rd_pong_acked(st, writer), is_client, max_frame_bytes, writer, pump, deadline_ns)

# Apply one parsed frame: answer Pings through the one-Pong window, deliver Pongs outside fragmentation,
# finish on Close, and reassemble data/continuation frames with size, fragment-count, and UTF-8 checks.
# local
# !caps: (!io !actors)
def acr_ws__wss_rd_frame(st: AcrWs__WssRd, fin: bool, opcode: int, payload: str, used: int, is_client: bool, max_frame_bytes: int, writer: Pid[AcrWs__WsWriterCmd], pump: Pid[AcrWs__WssPumpCmd] | None, deadline_ns: int) -> AcrWs__WssRdOut:
    frag_op = acr_ws__wssrd_frag_op(st)
    frag_len = acr_ws__wssrd_frag_len(st)
    parts = acr_ws__wssrd_frag_parts(st)
    fcount = acr_ws__wssrd_frag_count(st)
    buf = acr_ws__wssrd_buf(st)
    off1 = al_wrap((acr_ws__wssrd_off(st) + used))
    plen = al_len(payload)
    if al_num_eq(opcode, 9):
        st1 = acr_ws__wss_rd_queue_pong(acr_ws__wss_rd_with(st, buf, off1, 2, frag_op, frag_len, parts, fcount), writer, payload)
        if al_truthy(acr_ws__wss_deadline_expired_p(deadline_ns)):
            return acr_ws__make_wssrdout(st1, None)
        else:
            return acr_ws__wss_rd_next(st1, is_client, max_frame_bytes, writer, pump, deadline_ns)
    elif al_num_eq(opcode, 10):
        st1 = acr_ws__wss_rd_with(st, buf, off1, 2, frag_op, frag_len, parts, fcount)
        if (frag_op > 0):
            if al_truthy(acr_ws__wss_deadline_expired_p(deadline_ns)):
                return acr_ws__make_wssrdout(st1, None)
            else:
                return acr_ws__wss_rd_next(st1, is_client, max_frame_bytes, writer, pump, deadline_ns)
        else:
            return acr_ws__make_wssrdout(st1, acr_ws__make_wsmessage(sym("pong"), payload, 0))
    elif al_num_eq(opcode, 8):
        return acr_ws__wss_rd_close_frame(writer, payload)
    elif al_num_eq(opcode, 0):
        if al_num_eq(frag_op, 0):
            return acr_ws__wss_rd_fail(writer, 1002, "unexpected continuation frame")
        elif (plen > al_wrap((max_frame_bytes - frag_len))):
            return acr_ws__wss_rd_fail(writer, 1009, "fragmented message exceeds max-frame-bytes")
        elif (fcount >= acr_ws__wss_max_fragments()):
            return acr_ws__wss_rd_fail(writer, 1009, "fragmented message has too many frames")
        elif al_truthy(fin):
            full = bytes_concat(reverse((parts if al_num_eq(plen, 0) else cons(payload, parts))))
            if (al_num_eq(frag_op, 1) and (not al_truthy(wire.ws_valid_utf8_p(full)))):
                return acr_ws__wss_rd_fail(writer, 1007, "invalid UTF-8 in text message")
            else:
                return acr_ws__make_wssrdout(
                    acr_ws__wss_rd_with(st, buf, off1, 2, 0, 0, None, 0),
                    acr_ws__make_wsmessage((sym("text") if al_num_eq(frag_op, 1) else sym("binary")), full, 0)
                )
        else:
            st1 = acr_ws__wss_rd_with(st, buf, off1, 2, frag_op, al_wrap((frag_len + plen)), (parts if al_num_eq(plen, 0) else cons(payload, parts)), al_wrap((fcount + 1)))
            if al_truthy(acr_ws__wss_deadline_expired_p(deadline_ns)):
                return acr_ws__make_wssrdout(st1, None)
            else:
                return acr_ws__wss_rd_next(st1, is_client, max_frame_bytes, writer, pump, deadline_ns)
    elif (frag_op > 0):
        return acr_ws__wss_rd_fail(writer, 1002, "data frame interleaved in fragmented message")
    elif al_truthy(fin):
        if (al_num_eq(opcode, 1) and (not al_truthy(wire.ws_valid_utf8_p(payload)))):
            return acr_ws__wss_rd_fail(writer, 1007, "invalid UTF-8 in text frame")
        else:
            return acr_ws__make_wssrdout(
                acr_ws__wss_rd_with(st, buf, off1, 2, 0, 0, None, 0),
                acr_ws__make_wsmessage((sym("text") if al_num_eq(opcode, 1) else sym("binary")), payload, 0)
            )
    else:
        st1 = acr_ws__wss_rd_with(st, buf, off1, 2, opcode, plen, (None if al_num_eq(plen, 0) else [payload]), 1)
        if al_truthy(acr_ws__wss_deadline_expired_p(deadline_ns)):
            return acr_ws__make_wssrdout(st1, None)
        else:
            return acr_ws__wss_rd_next(st1, is_client, max_frame_bytes, writer, pump, deadline_ns)

# Produce the next complete message from buffered plaintext, pulling pump chunks until the deadline.
# Pending chunks are joined only once enough bytes for the next parse step have arrived.
# local
# !caps: (!io !actors)
def acr_ws__wss_rd_next(st: AcrWs__WssRd, is_client: bool, max_frame_bytes: int, writer: Pid[AcrWs__WsWriterCmd], pump: Pid[AcrWs__WssPumpCmd] | None, deadline_ns: int) -> AcrWs__WssRdOut:
    avail = al_wrap((al_wrap((al_len(acr_ws__wssrd_buf(st)) - acr_ws__wssrd_off(st))) + acr_ws__wssrd_pend_len(st)))
    if al_truthy(acr_ws__wssrd_closed(st)):
        return acr_ws__make_wssrdout(st, None)
    elif ((not (acr_ws__wssrd_pend(st) is None)) and (avail >= acr_ws__wssrd_need(st))):
        return acr_ws__wss_rd_next(acr_ws__wss_rd_compact(st), is_client, max_frame_bytes, writer, pump, deadline_ns)
    else:
        match acr_ws__wss_parse_frame(acr_ws__wssrd_buf(st), acr_ws__wssrd_off(st), is_client, max_frame_bytes):
            case AcrWs__WssParseErr(code, detail):
                return acr_ws__wss_rd_fail(writer, code, detail)
            case AcrWs__WssParseFrame(fin, opcode, payload, used):
                return acr_ws__wss_rd_frame(st, fin, opcode, payload, used, is_client, max_frame_bytes, writer, pump, deadline_ns)
            case AcrWs__WssParseNeed(k):
                st1 = acr_ws__wss_rd_with(st, acr_ws__wssrd_buf(st), acr_ws__wssrd_off(st), k, acr_ws__wssrd_frag_op(st), acr_ws__wssrd_frag_len(st), acr_ws__wssrd_frag_parts(st), acr_ws__wssrd_frag_count(st))
                if ((not (acr_ws__wssrd_pend(st) is None)) and (avail >= k)):
                    return acr_ws__wss_rd_next(acr_ws__wss_rd_compact(st1), is_client, max_frame_bytes, writer, pump, deadline_ns)
                elif al_truthy(acr_ws__wssrd_eof(st)):
                    return acr_ws__make_wssrdout(acr_ws__wss_rd_closed(st), None)
                else:
                    return acr_ws__wss_rd_wait(st1, is_client, max_frame_bytes, writer, pump, deadline_ns)

# After the peer's Close was requested, keep reading (discarding in-flight data and Pongs) until the
# peer's Close, a protocol error, EOF, or the shared deadline.
# local
# !caps: (!io !actors)
def acr_ws__wss_rd_drain(st: AcrWs__WssRd, is_client: bool, max_frame_bytes: int, writer: Pid[AcrWs__WsWriterCmd], pump: Pid[AcrWs__WssPumpCmd] | None, deadline_ns: int) -> AcrWs__WsMessage | None:
    out = acr_ws__wss_rd_next(st, is_client, max_frame_bytes, writer, pump, deadline_ns)
    msg = acr_ws__wssrdout_msg(out)
    st1 = acr_ws__wssrdout_st(out)
    if ((msg is None) or al_truthy(acr_ws__wssrd_closed(st1))):
        return msg
    elif (al_eq(acr_ws__wsmessage_kind(msg), sym("close")) or
        al_eq(acr_ws__wsmessage_kind(msg), sym("error"))):
        return msg
    else:
        return acr_ws__wss_rd_drain(st1, is_client, max_frame_bytes, writer, pump, deadline_ns)

# Collect returned credits without blocking, then block for credit while the window is full; a dead
# reader never returns credit, but its link then kills the pump.
# local
# !caps: !actors
def acr_ws__wss_pump_credits(inflight: int) -> int:
    if (inflight >= acr_ws__wss_pump_window()):
        __xar_msg = recv()  # recv-match
        match __xar_msg:
            case AcrWs__WssPumpCredit(n):
                return acr_ws__wss_pump_credits(al_wrap((inflight - n)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return inflight
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrWs__WssPumpCredit(n):
                    return acr_ws__wss_pump_credits(al_wrap((inflight - n)))

# Forward plaintext to the reader; signal authenticated KeyUpdate requests even without following data.
# local
# !caps: (!io !actors)
def acr_ws__wss_pump_loop(conn: tls.Tlsconnection, reader: Pid[AcrWs__WsReaderCmd], writer: Pid[AcrWs__WsWriterCmd], inflight: int) -> str:
    credit = acr_ws__wss_pump_credits(inflight)
    rd = tls.acr_tls_read_duplex(conn, -1, (lambda : (send(writer, AcrWs__WsWriteKeyUpdate()), True)[-1]))
    if (rd is None):
        send(reader, AcrWs__WsReaderPumpEof())
        return sym("tls-error")
    elif (not stringp(tail(rd))):
        send(reader, AcrWs__WsReaderPumpEof())
        return sym("close-notify")
    else:
        c1 = head(rd)
        chunk = tail(rd)
        if al_num_eq(al_len(chunk), 0):
            return acr_ws__wss_pump_loop(c1, reader, writer, credit)
        else:
            send(reader, AcrWs__WsReaderPumpData(chunk))
            return acr_ws__wss_pump_loop(c1, reader, writer, al_wrap((credit + 1)))

# Prioritize already authenticated KeyUpdate requests over a queued application frame.
# local
# !caps: (!io !actors)
def acr_ws__wss_write_ready(c: tls.Tlsconnection | None) -> tls.Tlsconnection | None:
    if (c is None):
        return None
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return c
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrWs__WsWriteKeyUpdate():
                    return acr_ws__wss_write_ready(tls.acr_tls_key_update(c, None))

# Dedicated WSS writer actor serializing outgoing frames through TLS (never reuses AEAD nonces). It
# also answers a KeyUpdate the peer requested and sends close_notify with its latest state.
# local
# !caps: (!io !fs-ro !actors)
def acr_ws__wss_writer_loop(conn: tls.Tlsconnection | None, is_client: bool, close_sent: bool, conn_closed: bool, owner: Pid[AcrWs__WsConnReply] | None) -> str:
    wself = self()
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case [_xa_m0, p, reason] if (_xa_m0 == sym("down") and ((not (owner is None)) and al_equal(p, owner))):
            if (al_eq(reason, sym("normal")) and (not al_truthy(conn_closed)) and (not (conn is None))):
                tls.acr_tls_close(conn)
            return sym("owner-down")
        case AcrWs__WsWriteFrame(reply_to, opcode, fin, payload):
            if (al_truthy(close_sent) or al_truthy(conn_closed) or (conn is None)):
                send(reply_to, AcrWs__WsWriteAck(wself, None, True))
                return acr_ws__wss_writer_loop(conn, is_client, close_sent, conn_closed, owner)
            else:
                mask4 = (acr_ws__acr_ws_rand_bytes(4) if al_truthy(is_client) else "")
                wire_2 = wire.encode_ws_frame(opcode, fin, is_client, mask4, payload)
                ready = acr_ws__wss_write_ready(conn)
                c1 = (None if (ready is None) else acr_ws__wss_tls_write_all(ready, wire_2))
                ok = al_bool((not (c1 is None)))
                send(reply_to, AcrWs__WsWriteAck(wself, ok, None))
                return acr_ws__wss_writer_loop((c1 if al_truthy(ok) else conn), is_client, close_sent, al_bool((not al_truthy(ok))), owner)
        case AcrWs__WsWriteKeyUpdate():
            if (al_truthy(conn_closed) or (conn is None)):
                return acr_ws__wss_writer_loop(conn, is_client, close_sent, conn_closed, owner)
            else:
                c1 = tls.acr_tls_key_update(conn, None)
                return acr_ws__wss_writer_loop((conn if (c1 is None) else c1), is_client, close_sent, al_bool((c1 is None)), owner)
        case AcrWs__WsWriteClose(reply_to, code, reason, shutdown_fd):
            already = close_sent
            c1 = (
                conn
                if (al_truthy(close_sent) or al_truthy(conn_closed) or (conn is None))
                else (
                    lambda payload:
                        (
                            lambda mask4:
                                (
                                    lambda wire_2:
                                        (
                                            lambda ready:
                                                (None if (ready is None) else acr_ws__wss_tls_write_all(ready, wire_2))
                                        )(acr_ws__wss_write_ready(conn))
                                )(wire.encode_ws_frame(8, True, is_client, mask4, payload))
                        )((acr_ws__acr_ws_rand_bytes(4) if al_truthy(is_client) else ""))
                )(wire.encode_close_payload(code, reason))
            )
            ok = (
                close_sent
                if al_truthy(close_sent)
                else (
                    conn_closed
                    if al_truthy(conn_closed)
                    else (al_bool((conn is None)) or al_bool((not (c1 is None))))
                )
            )
            write_failed = (
                al_bool((not al_truthy(close_sent))) and
                (
                    al_bool((not al_truthy(conn_closed))) and
                    (al_bool((not (conn is None))) and al_bool((c1 is None)))
                )
            )
            already_closed = (conn_closed if al_truthy(conn_closed) else write_failed)
            _cl = (
                tls.acr_tls_close(c1)
                if (al_truthy(shutdown_fd) and (not al_truthy(already_closed)) and (not (c1 is None)))
                else None
            )
            next_closed = (already_closed if al_truthy(already_closed) else shutdown_fd)
            send(reply_to, AcrWs__WsWriteAck(wself, ok, already))
            return acr_ws__wss_writer_loop((conn if (c1 is None) else c1), is_client, True, next_closed, owner)
        case AcrWs__WsWriterStop(reply_to):
            if ((not al_truthy(conn_closed)) and (not (conn is None))):
                tls.acr_tls_close(conn)
            send(reply_to, AcrWs__WsWriteAck(wself, True, True))
            return sym("stopped")
        case _:
            return acr_ws__wss_writer_loop(conn, is_client, close_sent, conn_closed, owner)

# Unlink (so its death cannot propagate back to the reader), kill the pump if still running, and wait
# briefly for its 'down so it is gone before the writer closes the socket.
# local
# !caps: !actors
def acr_ws__wss_stop_pump(pump: Pid[AcrWs__WssPumpCmd] | None) -> bool:
    if (pump is None):
        return True
    else:
        sup.unlink(pump)
        monitor(pump)
        sup.exit_actor(pump, sym("kill"))
        __xar_msg = recv_timeout(1000)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, pump)):
                    return True

# React to the reader reaching a terminal state: stop the pump, and on a client (which has no owning
# connection actor) ask the writer to close the transport so a dropped handle leaks nothing.
# local
# !caps: !actors
def acr_ws__wss_rd_terminal(is_client: bool, writer: Pid[AcrWs__WsWriterCmd], pump: Pid[AcrWs__WssPumpCmd] | None, owner: Pid[AcrWs__WsConnReply] | None) -> bool:
    acr_ws__wss_stop_pump(pump)
    if (al_truthy(is_client) and (owner is None)):
        return acr_ws__wss_post_close(writer, 0, "", True)
    else:
        return None

# Dedicated WSS reader actor: owns buffered plaintext and reassembly state, answers each request by its
# deadline, and leaves pump chunks in its mailbox between requests (preserving TLS backpressure).
# local
# !caps: (!io !actors)
def acr_ws__wss_reader_loop(st: AcrWs__WssRd, is_client: bool, max_frame_bytes: int, writer: Pid[AcrWs__WsWriterCmd], pump: Pid[AcrWs__WssPumpCmd] | None, owner: Pid[AcrWs__WsConnReply] | None) -> str:
    rself = self()
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case [_xa_m0, p, _] if (_xa_m0 == sym("down") and ((not (owner is None)) and al_equal(p, owner))):
            acr_ws__wss_stop_pump(pump)
            return sym("owner-down")
        case AcrWs__WsReadMsg(reply_to, timeout_ms):
            out = acr_ws__wss_rd_next(st, is_client, max_frame_bytes, writer, pump, acr_ws__wss_deadline(timeout_ms))
            st1 = acr_ws__wssrdout_st(out)
            now_closed = (
                al_bool((not al_truthy(acr_ws__wssrd_closed(st))))
                if al_truthy(acr_ws__wssrd_closed(st1))
                else None
            )
            if al_truthy(now_closed):
                acr_ws__wss_rd_terminal(is_client, writer, pump, owner)
            send(reply_to, AcrWs__WsReadAns(rself, acr_ws__wssrdout_msg(out)))
            return acr_ws__wss_reader_loop(st1, is_client, max_frame_bytes, writer, (None if al_truthy(acr_ws__wssrd_closed(st1)) else pump), owner)
        case AcrWs__WsReaderDrainClose(reply_to, timeout_ms):
            msg = (
                None
                if al_truthy(acr_ws__wssrd_closed(st))
                else acr_ws__wss_rd_drain(st, is_client, max_frame_bytes, writer, pump, acr_ws__wss_deadline(timeout_ms))
            )
            acr_ws__wss_stop_pump(pump)
            send(reply_to, AcrWs__WsReadAns(rself, msg))
            return sym("stopped")
        case AcrWs__WsReaderStop(reply_to):
            acr_ws__wss_stop_pump(pump)
            send(reply_to, AcrWs__WsReadAns(rself, None))
            return sym("stopped")
        case AcrWs__WsWriteAck(_, _, _):
            return acr_ws__wss_reader_loop(acr_ws__wss_rd_pong_acked(st, writer), is_client, max_frame_bytes, writer, pump, owner)
        case [_xa_m0, _, _] if _xa_m0 == sym("down"):
            return acr_ws__wss_reader_loop(st, is_client, max_frame_bytes, writer, pump, owner)

# Give the writer only the sending capability and the linked pump only the receiving capability.
# local
# !caps: (!io !fs-ro !actors)
def acr_ws__wss_start_owned(tx: tls.Tlsconnection, rx: tls.Tlsconnection, is_client: bool, opts: AcrWs__WsOpts, leftover: str, path: str, headers: dict[str, str], owner: Pid[AcrWs__WsConnReply] | None) -> AcrWs__WsConn:
    max_fb = acr_ws__wsopts_max_frame_bytes(opts)
    rd_tmo = acr_ws__wsopts_read_timeout_ms(opts)
    fd = acr_ws__wss_tls_fd(tx)
    writer: Pid[AcrWs__WsWriterCmd] = spawn(
        (lambda : ((monitor(owner) if (not (owner is None)) else None), acr_ws__wss_writer_loop(tx, is_client, None, None, owner))[-1]),
        None
    )
    reader: Pid[AcrWs__WsReaderCmd] = spawn(
        (lambda : ((monitor(owner) if (not (owner is None)) else None), (
            lambda rself:
                (
                    lambda pump:
                        (
                            lambda _lp:
                                (
                                    lambda _sp:
                                        acr_ws__wss_reader_loop(acr_ws__wss_rd_init(leftover), is_client, max_fb, writer, pump, owner)
                                )(send(pump, AcrWs__WssPumpCredit(0)))
                        )(sup.link(pump))
                )(spawn(
                        (lambda : (
                            lambda __xar_m:
                                (
                                    (lambda n: acr_ws__wss_pump_loop(rx, rself, writer, n))(__xar_m.n)
                                    if isinstance(__xar_m, AcrWs__WssPumpCredit)
                                    else None
                                )
                        )(recv())),
                        None
                    ))
        )(self()))[-1]),
        None
    )
    return acr_ws__make_wsconn(fd, is_client, max_fb, rd_tmo, writer, reader, path, headers)

# Consume the upgraded TLS state before starting either actor, never by copying the original handle.
# local
# !caps: (!io !fs-ro !actors)
def acr_ws__wss_make_conn(conn: tls.Tlsconnection, is_client: bool, opts: AcrWs__WsOpts, leftover: str, path: str, headers: dict[str, str], owner: Pid[AcrWs__WsConnReply] | None) -> AcrWs__WsConn | None:
    owned = tls.acr_tls_handoff_duplex(conn)
    if (owned is None):
        return None
    else:
        return acr_ws__wss_start_owned(head(owned), tail(owned), is_client, opts, leftover, path, headers, owner)

# Send an HTTP rejection over TLS, then close with the state returned by that write (never an older
# one, so close_notify cannot reuse the response's AEAD nonce); a nil write already closed the socket.
# local
# !caps: !io
def acr_ws__wss_reject(conn: tls.Tlsconnection, wire: str) -> bool:
    c1 = acr_ws__wss_tls_write_all(conn, wire)
    if (c1 is None):
        return None
    else:
        return tls.acr_tls_close(c1)

# Perform HTTP/1.1 WebSocket Upgrade over an accepted TLS 1.3 connection. On any failure the TLS
# connection is closed here with its latest state and nil returned; the caller must not close it again.
# local
# !caps: (!io !fs-ro !actors)
def acr_ws__wss_upgrade_impl(tls_conn: tls.Tlsconnection, opts: AcrWs__WsOpts, owner: Pid[AcrWs__WsConnReply] | None) -> AcrWs__WsConn | None:
    rd_tmo = acr_ws__wsopts_read_timeout_ms(opts)
    match acr_ws__wss_tls_read_http_hdr(tls_conn, "", 16384, acr_ws__wss_deadline((rd_tmo if (rd_tmo > 0) else 15000)), 0, 32):
        case AcrWs__WssTlsHdrErr(c1, _, _):
            tls.acr_tls_close(c1)
            return None
        case AcrWs__WssTlsHdrOk(c1, block, rest):
            return acr_ws__ws_with_req_head(block, path, hdrs, acr_ws__ws_upgrade_dispatch(path, hdrs, acr_ws__wss_reject(c1, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"), acr_ws__wss_reject(c1, ("HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n" + "Content-Length: 0\r\nConnection: close\r\n\r\n")), acr_ws__wss_reject(c1, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"), (
                lambda accept:
                    (
                        lambda resp:
                            (
                                lambda c2:
                                    (None if (c2 is None) else acr_ws__wss_make_conn(c2, None, opts, rest, path, hdrs, owner))
                            )(acr_ws__wss_tls_write_all(c1, resp))
                    )(acr_ws__ws_101_wire(accept))
            )(acr_ws__acr_ws_accept_key(hdrs.get("sec-websocket-key")))))

# Complete client-side HTTP/1.1 WebSocket Upgrade over an established TLS 1.3 connection, closing the
# TLS connection with its latest state on any failure.
# local
# !caps: (!io !fs-ro !actors)
def acr_ws__wss_client_upgrade(tls_conn: tls.Tlsconnection, host: str, port: int, req_path: str, opts: AcrWs__WsOpts) -> AcrWs__WsConn | None:
    rd_tmo = acr_ws__wsopts_read_timeout_ms(opts)
    nonce16 = acr_ws__acr_ws_rand_bytes(16)
    ws_key = acr_ws__acr_ws_base64_encode(nonce16)
    expected_accept = acr_ws__acr_ws_accept_key(ws_key)
    req = acr_ws__ws_client_req_wire(req_path, host, port, ws_key)
    c1 = acr_ws__wss_tls_write_all(tls_conn, req)
    if (c1 is None):
        return None
    else:
        match acr_ws__wss_tls_read_http_hdr(c1, "", 16384, acr_ws__wss_deadline((rd_tmo if (rd_tmo > 0) else 15000)), 0, 32):
            case AcrWs__WssTlsHdrErr(c2, _, _):
                tls.acr_tls_close(c2)
                return None
            case AcrWs__WssTlsHdrOk(c2, block, rest):
                return acr_ws__ws_with_resp_head(block, hdrs, (
                    acr_ws__wss_make_conn(c2, True, opts, rest, req_path, hdrs, None)
                    if al_truthy(acr_ws__ws_client_resp_ok_p(hdrs, expected_accept))
                    else (tls.acr_tls_close(c2), None)[-1]
                ))

# Connect as a WSS client with Ed25519 public key pinning.
# !caps: (!io !fs-ro !actors)
def acr_ws__acr_wss_connect_pinned(host: str, port: int, path: str, expected_pub: str, opts: AcrWs__WsOpts) -> AcrWs__WsConn | None:
    req_path = (path if (al_len(path) > 0) else "/")
    rd_tmo = acr_ws__wsopts_read_timeout_ms(opts)
    if (not (al_truthy(wire.wire_atom_p(host)) and al_truthy(wire.wire_atom_p(req_path)))):
        return None
    else:
        tls_conn = tls.acr_tls_connect_pinned(host, port, expected_pub, rd_tmo)
        if (tls_conn is None):
            return None
        else:
            return acr_ws__wss_client_upgrade(tls_conn, host, port, req_path, opts)

# Connect as a WSS client with CA-based certificate validation.
# !caps: (!io !fs-ro !actors)
def acr_ws__acr_wss_connect_ca(host: str, port: int, sni: str, path: str, ca_pem_or_path: str, opts: AcrWs__WsOpts) -> AcrWs__WsConn | None:
    req_path = (path if (al_len(path) > 0) else "/")
    if (not (al_truthy(wire.wire_atom_p(host)) and al_truthy(wire.wire_atom_p(req_path)))):
        return None
    else:
        tls_conn = tls.acr_tls_connect_ca(host, port, sni, ca_pem_or_path)
        if (tls_conn is None):
            return None
        else:
            return acr_ws__wss_client_upgrade(tls_conn, host, port, req_path, opts)

# Per-connection WSS green actor: runs the TLS handshake on the raw socket the reaper already tracks
# (so a stalled client blocks only itself and is closed on stop), then upgrades and runs the handler.
# local
# !caps: (!io !fs-ro !actors !e)
def acr_ws__wss_conn_actor[R](cfd: int, cert_der: str, priv_seed: str, handler: Callable[[AcrWs__WsConn], R], opts: AcrWs__WsOpts, reaper: Pid[AcrWs__WsReaperMsg]) -> str:
    rd_tmo = acr_ws__wsopts_read_timeout_ms(opts)
    tls_conn = tls.acr_tls_accept_fd(cfd, cert_der, priv_seed, (rd_tmo if (rd_tmo > 0) else 15000))
    if (tls_conn is None):
        send(reaper, AcrWs__WsReaperClosed(self()))
        return sym("bad-handshake")
    else:
        ws_conn = acr_ws__wss_upgrade_impl(tls_conn, opts, self())
        if (ws_conn is None):
            send(reaper, AcrWs__WsReaperClosed(self()))
            return sym("bad-upgrade")
        else:
            send(
                reaper,
                AcrWs__WsReaperTrack(self(), acr_ws__wsconn_writer(ws_conn), acr_ws__wsconn_reader(ws_conn))
            )
            handler(ws_conn)
            acr_ws__acr_ws_close(ws_conn, 1000, "")
            send(reaper, AcrWs__WsReaperClosed(self()))
            return sym("ok")

# WSS reaper: takes ownership of each accepted socket before its handshake, spawns its connection
# actor, and closes sockets / kills helpers of crashed or (on stop) still-running connections.
# local
# !caps: (!io !fs-ro !actors !e)
def acr_ws__wss_reaper_loop[R](cert_der: str, priv_seed: str, handler: Callable[[AcrWs__WsConn], R], opts: AcrWs__WsOpts, reaper_self: Pid[AcrWs__WsReaperMsg], active: dict[Pid[AcrWs__WsConnReply], AcrWs__WsConnTrack]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case [_xa_m0, cpid, reason] if _xa_m0 == sym("down"):
            if (al_truthy(pidp(cpid)) and (cpid in active)):
                if (not al_eq(reason, sym("normal"))):
                    acr_ws__ws_reaper_cleanup(active.get(cpid))
                return acr_ws__wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, map_del(active, cpid))
            else:
                return acr_ws__wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, active)
        case AcrWs__WsReaperAccept(cfd):
            cpid = spawn((lambda : acr_ws__wss_conn_actor(cfd, cert_der, priv_seed, handler, opts, reaper_self)), None)
            monitor(cpid)
            return acr_ws__wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, map_put(active, cpid, acr_ws__make_wsconntrack(cfd, None, None)))
        case AcrWs__WsReaperTrack(cpid, writer, reader):
            if (cpid in active):
                tr = active.get(cpid)
                return acr_ws__wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, map_put(active, cpid, acr_ws__make_wsconntrack(acr_ws__wsconntrack_cfd(tr), writer, reader)))
            else:
                return acr_ws__wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, active)
        case AcrWs__WsReaperClosed(cpid):
            return acr_ws__wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, (map_del(active, cpid) if (cpid in active) else active))
        case AcrWs__WsReaperStop(reply_to):
            pending = acr_ws__ws_reaper_kill_all(active, map_keys(active), acr_ws__make_wspendingdowns({}, {}, {}))
            acr_ws__ws_reaper_await_downs(pending, (sys_time_ns() + 2000000000))
            send(reply_to, AcrWs__WsReaperStopped(reaper_self))
            return sym("stopped")
        case _:
            return acr_ws__wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, active)

# Start a supervised green-actor WSS server on port (0 = ephemeral) with custom WsOpts. The accept loop
# only accepts raw TCP (polling every accept-poll-ms); each TLS handshake runs in its own actor, bounded
# by read-timeout-ms (15 s when <= 0). TLS record writes use acr_tls's fixed per-record write timeout.
# !caps: (!io !fs-ro !actors !e)
def acr_ws__acr_wss_serve_opts[R](port: int, cert_der: str, priv_seed: str, handler: Callable[[AcrWs__WsConn], R], opts: AcrWs__WsOpts) -> AcrWs__WsServer | None:
    return acr_ws__ws_serve_listener(port, opts, sym("wss-listener"), spawn((lambda : acr_ws__wss_reaper_loop(cert_der, priv_seed, handler, opts, self(), {})), None))

# Start a supervised green-actor WSS server on port (0 = ephemeral) with default WsOpts.
# !caps: (!io !fs-ro !actors !e)
def acr_ws__acr_wss_serve[R](port: int, cert_der: str, priv_seed: str, handler: Callable[[AcrWs__WsConn], R]) -> AcrWs__WsServer | None:
    return acr_ws__acr_wss_serve_opts(port, cert_der, priv_seed, handler, acr_ws__acr_ws_default_opts())

