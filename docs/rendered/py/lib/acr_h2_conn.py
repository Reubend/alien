# [Alien pure view (python) | 96 fns, 16 structs | 31 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_h2_conn

# export: h2pendingdata, make-h2pendingdata, h2pendingdata-sid, h2pendingdata-data, h2pendingdata-off, h2pendingdata-end-stream, h2writercmd, h2wsendraw, h2wsendctl, h2wopenstream, h2wsendreq, h2wsendresp, h2wwindowupdate, h2wpeersettings, h2wcancelstream, h2wcancelandreset, h2wresetifopen, h2wgoaway, h2wgoawayandclose, h2wstop, h2srvstream, make-h2srvstream, h2srvstream-method, h2srvstream-path, h2srvstream-scheme, h2srvstream-authority, h2srvstream-headers, h2srvstream-body-chunks, h2srvstream-recv-bytes, h2srvstream-clen, h2srvstream-recv-win, h2srvstream-recv-consumed, h2srvcoordmsg, h2srvinframe, h2srvinerr, h2srvineof, h2srvwriterev, h2srvwriterevs, h2srvctlack, h2srvworkerdone, h2srvworkeridleexit, h2srvstopconn, h2readermsg, h2rdcredit, h2rdstop, h2srvstate, make-h2srvstate, h2srvstate-writer, h2srvstate-hpack, h2srvstate-streams, h2srvstate-active, h2srvstate-cont-sid, h2srvstate-cont-chunks, h2srvstate-cont-es, h2srvstate-conn-win, h2srvstate-conn-consumed, h2srvstate-last-sid, h2srvstate-got-settings, h2srvstate-max-body, h2srvstate-max-streams, h2srvstate-buffered, h2srvstate-buf-max, h2srvstate-ctl-pending, h2srvstate-with-hpack, h2srvstate-with-streams, h2srvstate-with-active, h2srvstate-with-cont-sid, h2srvstate-with-cont-chunks, h2srvstate-with-cont-es, h2srvstate-with-conn-win, h2srvstate-with-conn-consumed, h2srvstate-with-last-sid, h2srvstate-with-buffered, h2srvstate-with-ctl-pending, h2srvstate-workers, h2srvstate-idle, h2srvstate-wsid, h2workermsg, h2wkrun, h2wkpooled, h2wkstop, h2srvmgrmsg, h2mgraccept, h2mgraccepterdone, h2mgrconndone, h2mgrstop, h2mgrstopped, h2acceptmsg, h2acceptstop, h2exactres, h2exactok, h2exacteof, h2parsedheaders, h2parsedheaders-err, h2parsedheaders-method, h2parsedheaders-path, h2parsedheaders-scheme, h2parsedheaders-authority, h2parsedheaders-status, h2parsedheaders-headers, h2parsedheaders-clen, readframeres, make-readframeres, readframeres-tag, readframeres-frame, readframeres-err-code, readframeres-err-detail, readframeres-rest, readframeres-off, reader-refill, parse-header-block, map-to-header-pairs, drop-pending-stream, adjust-stream-wins, stream-wins-overflow-p, writer-ack, writer-ack-close, reader-await-credit, header-block-too-big, active-set, active-clear, srv-idle-p, srv-wake-reader, srv-goaway, srv-drop-stream, srv-send-ctl, srv-grant-credit, srv-reset-stream, srv-reset-stream-checked, srv-check-writer-flood, srv-apply-writer-ev, srv-apply-writer-evs, srv-await-slot, srv-clear-cont, srv-on-settings, stop-all-srv-conns, h2-srv-mgr-drain, h2-accept-loop, h2writerack, h2wdone, h2wcloseresult, srv-pool-cap, srv-worker-take, srv-worker-assign, srv-worker-cancel, srv-worker-done, srv-worker-down, srv-worker-idle-exit, srv-stop-workers, srv-worker-verdict, srv-small-job-p, h2srvmgrreply, h2outbuf, h2outbuf-bytes, h2outbuf-evs, outbuf-new, outbuf-push, outbuf-defer, outbuf-drop-bytes, outbuf-wire, outbuf-fits-p, outbuf-full-p, outbuf-idle-p, outbuf-data-limit, h2resphpcache, resp-hpack-encode, h2wsendinfo, srv-send-resp, srv-note-open, srv-on-rst

import acr_net as net

import acr_h2_hpack

import http1_lex as h1x

# Cached HPACK response header block when a response's headers are already indexed without mutating HpackCtx.
@dataclass(frozen=True)
class AcrH2Conn__H2RespHpCache:
    st: int
    hdrs: dict[str, str]
    hp: Hpackctx
    blk: str

# Pending outbound DATA buffer for one stream awaiting connection or stream flow-control window.
@dataclass(frozen=True)
class AcrH2Conn__H2PendingData:
    sid: int
    data: str
    off: int
    end_stream: bool

# Frames the writer encoded but has not yet handed to the transport (newest first), flushed as one
# write; evs holds coordinator events (-1 = control-reply ack, else sid*2+kind) released after it.
@dataclass(frozen=True)
class AcrH2Conn__H2OutBuf:
    chunks: list[str]
    bytes: int
    frames: int
    evs: list[int]

# Commands accepted by a connection's dedicated writer actor.
@dataclass(frozen=True)
class AcrH2Conn__H2WSendRaw:
    wire: str

@dataclass(frozen=True)
class AcrH2Conn__H2WSendCtl:
    wire: str

@dataclass(frozen=True)
class AcrH2Conn__H2WOpenStream:
    sid: int

@dataclass(frozen=True)
class AcrH2Conn__H2WSendReq:
    sid: int
    method: str
    path: str
    scheme: str
    authority: str
    headers: dict[str, str]
    body: str

@dataclass(frozen=True)
class AcrH2Conn__H2WSendResp:
    sid: int
    status: int
    headers: dict[str, str]
    body: str

@dataclass(frozen=True)
class AcrH2Conn__H2WSendInfo:
    sid: int
    headers: dict[str, str]

@dataclass(frozen=True)
class AcrH2Conn__H2WWindowUpdate:
    sid: int
    inc: int

@dataclass(frozen=True)
class AcrH2Conn__H2WPeerSettings:
    max_frame: int
    init_win: int
    hdr_tbl: int
    min_hdr_tbl: int
    peak_init_win: int

@dataclass(frozen=True)
class AcrH2Conn__H2WCancelStream:
    sid: int

@dataclass(frozen=True)
class AcrH2Conn__H2WCancelAndReset:
    sid: int
    err_code: int

@dataclass(frozen=True)
class AcrH2Conn__H2WResetIfOpen:
    sid: int
    err_code: int

@dataclass(frozen=True)
class AcrH2Conn__H2WGoAway:
    last_sid: int
    err_code: int
    debug: str

@dataclass(frozen=True)
class AcrH2Conn__H2WGoAwayAndClose:
    last_sid: int
    err_code: int
    debug: str
    reply_to: Pid[AcrH2Conn__H2WriterAck] | None

@dataclass(frozen=True)
class AcrH2Conn__H2WStop:
    reply_to: Pid[AcrH2Conn__H2WriterAck] | None

AcrH2Conn__H2WriterCmd = AcrH2Conn__H2WSendRaw | AcrH2Conn__H2WSendCtl | AcrH2Conn__H2WOpenStream | AcrH2Conn__H2WSendReq | AcrH2Conn__H2WSendResp | AcrH2Conn__H2WSendInfo | AcrH2Conn__H2WWindowUpdate | AcrH2Conn__H2WPeerSettings | AcrH2Conn__H2WCancelStream | AcrH2Conn__H2WCancelAndReset | AcrH2Conn__H2WResetIfOpen | AcrH2Conn__H2WGoAway | AcrH2Conn__H2WGoAwayAndClose | AcrH2Conn__H2WStop

# Synchronous completion acknowledgement from the writer actor on shutdown.
@dataclass(frozen=True)
class AcrH2Conn__H2WDone:
    from_: Pid[AcrH2Conn__H2WriterCmd]

@dataclass(frozen=True)
class AcrH2Conn__H2WCloseResult:
    from_: Pid[AcrH2Conn__H2WriterCmd]
    ok: bool

AcrH2Conn__H2WriterAck = AcrH2Conn__H2WDone | AcrH2Conn__H2WCloseResult

# Per-stream server receive assembly state (clen is -1 when no content-length was received).
@dataclass(frozen=True)
class AcrH2Conn__H2SrvStream:
    method: str
    path: str
    scheme: str
    authority: str
    headers: dict[str, str]
    body_chunks: list[str]
    recv_bytes: int
    clen: int
    recv_win: int
    recv_consumed: int

# Messages to a pooled per-connection handler worker: run one complete request of stream sid, the
# coordinator's verdict on a finished job (pooled for reuse), or exit.
@dataclass(frozen=True)
class AcrH2Conn__H2WkRun:
    sid: int
    method: str
    path: str
    scheme: str
    authority: str
    headers: dict[str, str]
    trailers: dict[str, str]
    body: str

@dataclass(frozen=True)
class AcrH2Conn__H2WkPooled:
    pass

@dataclass(frozen=True)
class AcrH2Conn__H2WkStop:
    pass

AcrH2Conn__H2WorkerMsg = AcrH2Conn__H2WkRun | AcrH2Conn__H2WkPooled | AcrH2Conn__H2WkStop

# Incoming frame events, writer/worker lifecycle events, and control signals for a server connection.
# H2SrvWorkerDone reports a clean handler completion (reuse nil after a large body: retire, do not pool the
# worker); H2SrvWorkerIdleExit asks to retire an idle worker.
@dataclass(frozen=True)
class AcrH2Conn__H2SrvInFrame:
    frame: H2frame

@dataclass(frozen=True)
class AcrH2Conn__H2SrvInErr:
    code: int
    detail: str

@dataclass(frozen=True)
class AcrH2Conn__H2SrvInEof:
    pass

@dataclass(frozen=True)
class AcrH2Conn__H2SrvWriterEv:
    sid: int
    kind: int

@dataclass(frozen=True)
class AcrH2Conn__H2SrvWriterEvs:
    evs: list[int]

@dataclass(frozen=True)
class AcrH2Conn__H2SrvCtlAck:
    pass

@dataclass(frozen=True)
class AcrH2Conn__H2SrvWorkerDone:
    sid: int
    w: Pid[AcrH2Conn__H2WorkerMsg]
    reuse: bool

@dataclass(frozen=True)
class AcrH2Conn__H2SrvWorkerIdleExit:
    w: Pid[AcrH2Conn__H2WorkerMsg]

@dataclass(frozen=True)
class AcrH2Conn__H2SrvStopConn:
    pass

AcrH2Conn__H2SrvCoordMsg = AcrH2Conn__H2SrvInFrame | AcrH2Conn__H2SrvInErr | AcrH2Conn__H2SrvInEof | AcrH2Conn__H2SrvWriterEv | AcrH2Conn__H2SrvWriterEvs | AcrH2Conn__H2SrvCtlAck | AcrH2Conn__H2SrvWorkerDone | AcrH2Conn__H2SrvWorkerIdleExit | AcrH2Conn__H2SrvStopConn

# Receive credit a coordinator grants its frame reader actor, bounding frames in flight between them
# so a flood cannot grow the coordinator mailbox without limit.
@dataclass(frozen=True)
class AcrH2Conn__H2RdCredit:
    n: int

@dataclass(frozen=True)
class AcrH2Conn__H2RdStop:
    pass

AcrH2Conn__H2ReaderMsg = AcrH2Conn__H2RdCredit | AcrH2Conn__H2RdStop

# Complete server connection coordinator state; active maps a stream ID to a bit set
# (1 = stream open until its response ends or it is reset, 2 = handler still running). buffered is
# the total request-body bytes held across live streams (bounded by buf-max), ctl-pending counts
# control replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames
# received on this connection, and rd-consumed counts frames awaiting a reader credit refill.
# workers maps each live monitored handler worker to its state (0 idle, sid > 0 running stream sid,
# -sid still running stream sid after the client reset it, srv-retired-tag stopping), idle lists
# the pooled idle workers, and wsid maps a running stream to its worker.
@dataclass(frozen=True)
class AcrH2Conn__H2SrvState:
    writer: Pid[AcrH2Conn__H2WriterCmd]
    reader: Pid[AcrH2Conn__H2ReaderMsg]
    hpack: Hpackctx
    streams: dict[int, AcrH2Conn__H2SrvStream]
    active: dict[int, int]
    cont_sid: int
    cont_chunks: list[str]
    cont_es: bool
    conn_win: int
    conn_consumed: int
    last_sid: int
    peer_init_win: int
    peer_max_frame: int
    peer_hdr_tbl: int
    got_settings: bool
    max_body: int
    max_streams: int
    buffered: int
    buf_max: int
    ctl_pending: int
    ctl_recv: int
    rd_consumed: int
    workers: dict[Pid[AcrH2Conn__H2WorkerMsg], int]
    idle: list[Pid[AcrH2Conn__H2WorkerMsg]]
    wsid: dict[int, Pid[AcrH2Conn__H2WorkerMsg]]
    streams_opened: int
    rst_recv: int

# Messages handled by the server manager / connection tracker actor.
@dataclass(frozen=True)
class AcrH2Conn__H2MgrAccept:
    cfd: int

@dataclass(frozen=True)
class AcrH2Conn__H2MgrAccepterDone:
    pass

@dataclass(frozen=True)
class AcrH2Conn__H2MgrConnDone:
    cpid: Pid[AcrH2Conn__H2SrvCoordMsg]

@dataclass(frozen=True)
class AcrH2Conn__H2MgrStop:
    reply_to: Pid[AcrH2Conn__H2SrvMgrReply]

AcrH2Conn__H2SrvMgrMsg = AcrH2Conn__H2MgrAccept | AcrH2Conn__H2MgrAccepterDone | AcrH2Conn__H2MgrConnDone | AcrH2Conn__H2MgrStop

# Reply from the server manager confirming shutdown.
@dataclass(frozen=True)
class AcrH2Conn__H2MgrStopped:
    from_: Pid[AcrH2Conn__H2SrvMgrMsg]

AcrH2Conn__H2SrvMgrReply = AcrH2Conn__H2MgrStopped

# Stop request for the server accept loop actor.
@dataclass(frozen=True)
class AcrH2Conn__H2AcceptStop:
    pass

AcrH2Conn__H2AcceptMsg = AcrH2Conn__H2AcceptStop

# Result of reading exact byte count from a transport with leftover cursor (rest, off).
@dataclass(frozen=True)
class AcrH2Conn__H2ExactOk:
    data: str
    rest: str
    off: int

@dataclass(frozen=True)
class AcrH2Conn__H2ExactEof:
    pass

AcrH2Conn__H2ExactRes = AcrH2Conn__H2ExactOk | AcrH2Conn__H2ExactEof

# Validated RFC 9113 header block: err is "" when well-formed, status is -1 when absent,
# and clen is the declared content-length or -1.
@dataclass(frozen=True)
class AcrH2Conn__H2ParsedHeaders:
    err: str
    method: str
    path: str
    scheme: str
    authority: str
    status: int
    headers: dict[str, str]
    clen: int

# Result of reading one full validated frame from a transport with leftover cursor (rest, off).
@dataclass(frozen=True)
class AcrH2Conn__ReadFrameRes:
    tag: str
    frame: H2frame | None
    err_code: int
    err_detail: str
    rest: str
    off: int

# Frames a coordinator consumes before granting the reader another batch of credit.
def acr_h2_conn__reader_refill() -> int:
    return 32

# Return t when c is an RFC 9110 tchar byte valid in lowercase HTTP/2 field names.
# local
def acr_h2_conn__lower_tchar_p(c: int) -> bool:
    return (
        (al_bool((c >= 97)) and al_bool((c <= 122))) or
        (
            (al_bool((c >= 48)) and al_bool((c <= 57))) or
            (
                al_bool(al_num_eq(c, 45)) or
                (
                    al_bool(al_num_eq(c, 95)) or
                    (
                        al_bool(al_num_eq(c, 46)) or
                        (
                            al_bool(al_num_eq(c, 33)) or
                            (
                                al_bool(al_num_eq(c, 35)) or
                                (
                                    al_bool(al_num_eq(c, 36)) or
                                    (
                                        al_bool(al_num_eq(c, 37)) or
                                        (
                                            al_bool(al_num_eq(c, 38)) or
                                            (
                                                al_bool(al_num_eq(c, 39)) or
                                                (
                                                    al_bool(al_num_eq(c, 42)) or
                                                    (
                                                        al_bool(al_num_eq(c, 43)) or
                                                        (
                                                            al_bool(al_num_eq(c, 94)) or
                                                            (al_bool(al_num_eq(c, 96)) or (al_bool(al_num_eq(c, 124)) or al_bool(al_num_eq(c, 126))))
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
                )
            )
        )
    )

# Return t when c is any RFC 9110 tchar byte (including uppercase ASCII letters for :method).
# local
def acr_h2_conn__token_byte_p(c: int) -> bool:
    return (True if ((c >= 65) and (c <= 90)) else acr_h2_conn__lower_tchar_p(c))

# Check field-name bytes from i against strict lowercase RFC 9110 tchar (RFC 9113 Section 8.2.1).
# local
def acr_h2_conn__hdr_name_ok_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy(acr_h2_conn__lower_tchar_p(al_at(s, i))):
        return acr_h2_conn__hdr_name_ok_loop(s, al_wrap((i + 1)), n)
    else:
        return None

# Return t when name is a valid lowercase field name, or a pseudo-header with a valid suffix.
# local
def acr_h2_conn__hdr_name_ok(name: str) -> bool:
    n = al_len(name)
    if al_num_eq(n, 0):
        return None
    elif al_num_eq(al_at(name, 0), 58):
        return (acr_h2_conn__hdr_name_ok_loop(name, 1, n) if (n > 1) else None)
    else:
        return acr_h2_conn__hdr_name_ok_loop(name, 0, n)

# Check field-value bytes from i: HTAB (9), visible ASCII (32..126), or obs-text (>= 128) only.
# local
def acr_h2_conn__hdr_value_ok_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 9) or ((c >= 32) and (c <= 126)) or (c >= 128)):
            return acr_h2_conn__hdr_value_ok_loop(s, al_wrap((i + 1)), n)
        else:
            return None

# Return t when s[i..n) consists solely of RFC 9110 token bytes.
# local
def acr_h2_conn__token_ok_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        return (
            acr_h2_conn__token_ok_loop(s, al_wrap((i + 1)), n)
            if al_truthy(acr_h2_conn__token_byte_p(al_at(s, i)))
            else None
        )

# Return t when s is a non-empty RFC 9110 token (for :method).
# local
def acr_h2_conn__token_ok(s: str) -> bool:
    return (acr_h2_conn__token_ok_loop(s, 0, al_len(s)) if (al_len(s) > 0) else None)

# Return t when s[i..n) holds valid RFC 3986 scheme continuation bytes.
# local
def acr_h2_conn__scheme_tail_ok(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        c = al_at(s, i)
        if (((c >= 65) and (c <= 90)) or
            ((c >= 97) and (c <= 122)) or
            ((c >= 48) and (c <= 57)) or
            al_num_eq(c, 43) or
            al_num_eq(c, 45) or
            al_num_eq(c, 46)):
            return acr_h2_conn__scheme_tail_ok(s, al_wrap((i + 1)), n)
        else:
            return None

# Return t when s is a valid RFC 3986 scheme (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." )).
# local
def acr_h2_conn__scheme_ok(s: str) -> bool:
    n = al_len(s)
    return (
        (
            acr_h2_conn__scheme_tail_ok(s, 1, n)
            if al_truthy((
                lambda c0:
                    (
                        (al_bool((c0 >= 65)) and al_bool((c0 <= 90))) or
                        (al_bool((c0 >= 97)) and al_bool((c0 <= 122)))
                    )
            )(al_at(s, 0)))
            else None
        )
        if (n > 0)
        else None
    )

# Return t when s[i..n) contains no SP or HTAB bytes.
# local
def acr_h2_conn__no_ws_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 9)):
            return None
        else:
            return acr_h2_conn__no_ws_loop(s, al_wrap((i + 1)), n)

# Return t when s is a valid RFC 9113 Section 8.3.1 :authority or Host value (non-empty host[:port]).
# local
def acr_h2_conn__authority_ok(s: str) -> bool:
    return (h1x.valid_host_value_p(s) if (al_len(s) > 0) else None)

# Return t when validated authority a carries an explicit ":port" suffix (RFC 9113 Section 8.5 CONNECT).
# local
def acr_h2_conn__has_port_p(a: str) -> bool:
    n = al_len(a)
    if al_num_eq(n, 0):
        return None
    elif al_num_eq(al_at(a, 0), 91):
        rb = bytes_find_byte(a, 1, 93)
        return (
            al_bool((rb > 1)) and
            (al_bool((al_wrap((rb + 2)) < n)) and al_bool(al_num_eq(al_at(a, al_wrap((rb + 1))), 58)))
        )
    else:
        return al_bool((bytes_find_byte(a, 0, 58) > 0))

# Return t for message-framing/routing fields forbidden in trailers (RFC 9110 Section 6.5.1).
# local
def acr_h2_conn__forbidden_trailer_p(k: str) -> bool:
    return (al_equal(k, "content-length") or (al_equal(k, "host") or al_equal(k, "te")))

# Case-insensitive ASCII byte equality over equal-length strings a and b from index i.
# local
def acr_h2_conn__ascii_ci_eq_loop(a: str, b: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        la = (al_wrap((ca + 32)) if ((ca >= 65) and (ca <= 90)) else ca)
        lb = (al_wrap((cb + 32)) if ((cb >= 65) and (cb <= 90)) else cb)
        if al_num_eq(la, lb):
            return acr_h2_conn__ascii_ci_eq_loop(a, b, al_wrap((i + 1)), n)
        else:
            return None

# Return t when a and b match under ASCII case-insensitive equality.
# local
def acr_h2_conn__ascii_ci_eq(a: str, b: str) -> bool:
    return (acr_h2_conn__ascii_ci_eq_loop(a, b, 0, al_len(a)) if al_num_eq(al_len(a), al_len(b)) else None)

# Return t when scheme is "http" or "https" (ASCII case-insensitive).
# local
def acr_h2_conn__http_scheme_p(scheme: str) -> bool:
    return al_or(
        acr_h2_conn__ascii_ci_eq(scheme, "http"),
        lambda: acr_h2_conn__ascii_ci_eq(scheme, "https")
    )

# Return t for space or horizontal tab.
# local
def acr_h2_conn__hdr_ws_p(c: int) -> bool:
    return (al_bool(al_num_eq(c, 32)) or al_bool(al_num_eq(c, 9)))

# Return t when a field value has only valid RFC 9110 bytes and no leading or trailing whitespace.
# local
def acr_h2_conn__hdr_value_ok(v: str) -> bool:
    n = al_len(v)
    if al_num_eq(n, 0):
        return True
    else:
        return (
            (
                acr_h2_conn__hdr_value_ok_loop(v, 0, n)
                if (not al_truthy(acr_h2_conn__hdr_ws_p(al_at(v, al_wrap((n - 1))))))
                else None
            )
            if (not al_truthy(acr_h2_conn__hdr_ws_p(al_at(v, 0))))
            else None
        )

# Return t for connection-specific fields that RFC 9113 Section 8.2.2 forbids in HTTP/2.
# local
def acr_h2_conn__conn_specific_hdr_p(k: str) -> bool:
    return (
        al_equal(k, "connection") or
        (
            al_equal(k, "transfer-encoding") or
            (al_equal(k, "keep-alive") or (al_equal(k, "proxy-connection") or al_equal(k, "upgrade")))
        )
    )

# Parse a 3-digit :status value into 100..599, or -1 when malformed.
# local
def acr_h2_conn__parse_status(v: str) -> int:
    if (not al_num_eq(al_len(v), 3)):
        return -1
    else:
        n = parse_dec(v)
        if ((n >= 100) and (n <= 599)):
            return n
        else:
            return -1

# Separator for a repeated regular field: cookie joins with "; " (RFC 9113 Section 8.2.3), set-cookie
# joins with LF (never valid inside a value, so the split is lossless), and others join with ", ".
# local
def acr_h2_conn__hdr_join_sep(k: str) -> str:
    if al_equal(k, "cookie"):
        return "; "
    elif al_equal(k, "set-cookie"):
        return "\n"
    else:
        return ", "

# Record one regular field value, newest first, so repeated fields are joined once (linear time).
# local
def acr_h2_conn__hdr_frag_add(frags: dict[str, list[str]], k: str, v: str) -> dict[str, list[str]]:
    return map_put(frags, k, cons(v, (frags.get(k) if (k in frags) else None)))

# Join each field's collected values once with its separator into the regular header map.
# local
def acr_h2_conn__hdr_join_frags(frags: dict[str, list[str]], keys: list[str], hdrs: dict[str, str]) -> dict[str, str]:
    if (keys is None):
        return hdrs
    else:
        k = head(keys)
        return acr_h2_conn__hdr_join_frags(frags, tail(keys), map_put(hdrs, k, string_join(reverse(frags.get(k)), acr_h2_conn__hdr_join_sep(k))))

# Return ph marked malformed with detail.
# local
def acr_h2_conn__ph_fail(ph: AcrH2Conn__H2ParsedHeaders, detail: str) -> AcrH2Conn__H2ParsedHeaders:
    return acr_h2_conn__h2parsedheaders_with_err(ph, detail)

# Record one request pseudo-header, validating its syntax and rejecting unknown names (mode 0 only).
# local
def acr_h2_conn__ph_set_req_pseudo(ph: AcrH2Conn__H2ParsedHeaders, k: str, v: str) -> AcrH2Conn__H2ParsedHeaders:
    if al_equal(k, ":method"):
        if al_truthy(acr_h2_conn__token_ok(v)):
            return acr_h2_conn__h2parsedheaders_with_method(ph, v)
        else:
            return acr_h2_conn__ph_fail(ph, "invalid :method")
    elif al_equal(k, ":path"):
        if ((al_len(v) > 0) and al_truthy(acr_h2_conn__no_ws_loop(v, 0, al_len(v)))):
            return acr_h2_conn__h2parsedheaders_with_path(ph, v)
        else:
            return acr_h2_conn__ph_fail(ph, "invalid :path")
    elif al_equal(k, ":scheme"):
        if al_truthy(acr_h2_conn__scheme_ok(v)):
            return acr_h2_conn__h2parsedheaders_with_scheme(ph, v)
        else:
            return acr_h2_conn__ph_fail(ph, "invalid :scheme")
    elif al_equal(k, ":authority"):
        if al_truthy(acr_h2_conn__authority_ok(v)):
            return acr_h2_conn__h2parsedheaders_with_authority(ph, v)
        else:
            return acr_h2_conn__ph_fail(ph, "invalid :authority")
    else:
        return acr_h2_conn__ph_fail(ph, ("unknown request pseudo-header " + k))

# Record one content-length field, rejecting malformed or conflicting duplicates.
# local
def acr_h2_conn__ph_add_clen(ph: AcrH2Conn__H2ParsedHeaders, v: str) -> AcrH2Conn__H2ParsedHeaders:
    n = parse_dec(v)
    old = acr_h2_conn__h2parsedheaders_clen(ph)
    if (n < 0):
        return acr_h2_conn__ph_fail(ph, "invalid content-length")
    elif ((old >= 0) and (not al_num_eq(old, n))):
        return acr_h2_conn__ph_fail(ph, "conflicting content-length")
    elif (old >= 0):
        return ph
    else:
        return acr_h2_conn__h2parsedheaders_with_headers(
            acr_h2_conn__h2parsedheaders_with_clen(ph, n),
            map_put(acr_h2_conn__h2parsedheaders_headers(ph), "content-length", v)
        )

# Validate header pairs in order for mode 0 (request), 1 (response), or 2 (trailers).
# local
def acr_h2_conn__parse_hdr_loop(pairs: list[tuple[str, str]], mode: int, seen_reg: bool, seen: dict[str, bool], ph: AcrH2Conn__H2ParsedHeaders, frags: dict[str, list[str]]) -> AcrH2Conn__H2ParsedHeaders:
    if (not al_equal(acr_h2_conn__h2parsedheaders_err(ph), "")):
        return ph
    elif (pairs is None):
        return acr_h2_conn__finish_parsed_headers(acr_h2_conn__h2parsedheaders_with_headers(
            ph,
            acr_h2_conn__hdr_join_frags(frags, map_keys(frags), acr_h2_conn__h2parsedheaders_headers(ph))
        ), mode, seen)
    else:
        k = head(head(pairs))
        v = tail(head(pairs))
        rest = tail(pairs)
        if (not al_truthy(acr_h2_conn__hdr_name_ok(k))):
            return acr_h2_conn__ph_fail(ph, "invalid header field name")
        elif (not al_truthy(acr_h2_conn__hdr_value_ok(v))):
            return acr_h2_conn__ph_fail(ph, ("invalid header field value for " + k))
        elif al_num_eq(al_at(k, 0), 58):
            if al_truthy(seen_reg):
                return acr_h2_conn__ph_fail(ph, "pseudo-header after regular header")
            elif al_num_eq(mode, 2):
                return acr_h2_conn__ph_fail(ph, "pseudo-header in trailers")
            elif (k in seen):
                return acr_h2_conn__ph_fail(ph, ("duplicate pseudo-header " + k))
            elif al_num_eq(mode, 1):
                if al_equal(k, ":status"):
                    return acr_h2_conn__parse_hdr_loop(rest, mode, None, map_put(seen, k, True), acr_h2_conn__h2parsedheaders_with_status(ph, acr_h2_conn__parse_status(v)), frags)
                else:
                    return acr_h2_conn__ph_fail(ph, ("unknown response pseudo-header " + k))
            else:
                return acr_h2_conn__parse_hdr_loop(rest, mode, None, map_put(seen, k, True), acr_h2_conn__ph_set_req_pseudo(ph, k, v), frags)
        elif al_truthy(acr_h2_conn__conn_specific_hdr_p(k)):
            return acr_h2_conn__ph_fail(ph, ("connection-specific header " + k))
        elif (al_num_eq(mode, 2) and al_truthy(acr_h2_conn__forbidden_trailer_p(k))):
            return acr_h2_conn__ph_fail(ph, ("forbidden trailer header " + k))
        elif al_equal(k, "te"):
            if ((not al_equal(v, "trailers")) or ("te" in frags)):
                return acr_h2_conn__ph_fail(ph, "TE other than single trailers")
            else:
                return acr_h2_conn__parse_hdr_loop(rest, mode, True, seen, ph, acr_h2_conn__hdr_frag_add(frags, k, v))
        elif (al_num_eq(mode, 0) and al_equal(k, "host")):
            if (("host" in frags) or (not al_truthy(acr_h2_conn__authority_ok(v)))):
                return acr_h2_conn__ph_fail(ph, "duplicate or invalid host header")
            else:
                return acr_h2_conn__parse_hdr_loop(rest, mode, True, seen, ph, acr_h2_conn__hdr_frag_add(frags, k, v))
        elif al_equal(k, "content-length"):
            return acr_h2_conn__parse_hdr_loop(rest, mode, True, seen, acr_h2_conn__ph_add_clen(ph, v), frags)
        else:
            return acr_h2_conn__parse_hdr_loop(rest, mode, True, seen, ph, acr_h2_conn__hdr_frag_add(frags, k, v))

# Apply the required pseudo-header and host/:authority consistency rules once all fields are parsed.
# local
def acr_h2_conn__finish_parsed_headers(ph: AcrH2Conn__H2ParsedHeaders, mode: int, seen: dict[str, bool]) -> AcrH2Conn__H2ParsedHeaders:
    method = acr_h2_conn__h2parsedheaders_method(ph)
    path = acr_h2_conn__h2parsedheaders_path(ph)
    scheme = acr_h2_conn__h2parsedheaders_scheme(ph)
    auth = acr_h2_conn__h2parsedheaders_authority(ph)
    hdrs = acr_h2_conn__h2parsedheaders_headers(ph)
    host_v = (hdrs.get("host") if ("host" in hdrs) else "")
    if al_num_eq(mode, 1):
        st = acr_h2_conn__h2parsedheaders_status(ph)
        if (st < 100):
            return acr_h2_conn__ph_fail(ph, "missing or invalid :status")
        elif al_num_eq(st, 101):
            return acr_h2_conn__ph_fail(ph, ":status 101 is not allowed in HTTP/2")
        elif ((acr_h2_conn__h2parsedheaders_clen(ph) >= 0) and ((st < 200) or al_num_eq(st, 204))):
            return acr_h2_conn__ph_fail(ph, "content-length forbidden on 1xx/204 response")
        else:
            return ph
    elif al_num_eq(mode, 2):
        return ph
    elif ((not (":method" in seen)) or al_num_eq(al_len(method), 0)):
        return acr_h2_conn__ph_fail(ph, "missing :method")
    elif ((":authority" in seen) and
        ("host" in hdrs) and
        (not al_truthy(acr_h2_conn__ascii_ci_eq(auth, host_v)))):
        return acr_h2_conn__ph_fail(ph, "conflicting :authority and host")
    elif al_equal(method, "CONNECT"):
        if ((":scheme" in seen) or (":path" in seen) or (not al_truthy(acr_h2_conn__has_port_p(auth)))):
            return acr_h2_conn__ph_fail(ph, "malformed CONNECT request")
        else:
            return ph
    elif ((not (":scheme" in seen)) or (not (":path" in seen))):
        return acr_h2_conn__ph_fail(ph, "missing :scheme or :path")
    elif (al_num_eq(al_len(path), 0) or al_num_eq(al_len(scheme), 0)):
        return acr_h2_conn__ph_fail(ph, "empty :path or :scheme")
    elif (al_truthy(acr_h2_conn__http_scheme_p(scheme)) and
        (not (al_num_eq(al_at(path, 0), 47) or (al_equal(method, "OPTIONS") and al_equal(path, "*"))))):
        return acr_h2_conn__ph_fail(ph, "invalid :path form for http/https")
    else:
        return ph

# Validate a decoded header block for mode 0 (request), 1 (response), or 2 (trailers).
def acr_h2_conn__parse_header_block(pairs: list[tuple[str, str]], mode: int) -> AcrH2Conn__H2ParsedHeaders:
    return acr_h2_conn__parse_hdr_loop(pairs, mode, None, {}, acr_h2_conn__make_h2parsedheaders("", "", "", "", "", -1, {}, -1), {})

# Split s on LF bytes from i into a reversed list of pieces.
# local
def acr_h2_conn__split_lf_loop(s: str, i: int, start: int, n: int, acc: list[str]) -> list[str]:
    if (i >= n):
        return cons(al_sub(s, start, n), acc)
    elif al_num_eq(al_at(s, i), 10):
        return acr_h2_conn__split_lf_loop(s, al_wrap((i + 1)), al_wrap((i + 1)), n, cons(al_sub(s, start, i), acc))
    else:
        return acr_h2_conn__split_lf_loop(s, al_wrap((i + 1)), start, n, acc)

# Append (name . value) pairs for each valid value piece onto acc (reversed order).
# local
def acr_h2_conn__push_hdr_values(name: str, vals: list[str], acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (vals is None):
        return acc
    else:
        return acr_h2_conn__push_hdr_values(name, tail(vals), (cons(cons(name, head(vals)), acc) if al_truthy(acr_h2_conn__hdr_value_ok(head(vals))) else acc))

# Convert a regular header map into lowercased HPACK (name . value) pairs: connection-specific,
# pseudo, and malformed names are dropped, set-cookie is split on LF into separate fields, and
# values containing NUL/CR/LF are dropped so handlers can never inject header lines.
def acr_h2_conn__map_to_header_pairs(m: dict[str, str], keys: list[str], acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (keys is None):
        return reverse(acc)
    else:
        k = head(keys)
        kl = string_downcase(k)
        v = m.get(k)
        if ((not al_truthy(acr_h2_conn__hdr_name_ok(kl))) or
            al_num_eq(al_at(kl, 0), 58) or
            al_truthy(acr_h2_conn__conn_specific_hdr_p(kl)) or
            (al_equal(kl, "te") and (not al_equal(v, "trailers")))):
            return acr_h2_conn__map_to_header_pairs(m, tail(keys), acc)
        elif al_equal(kl, "set-cookie"):
            return acr_h2_conn__map_to_header_pairs(m, tail(keys), acr_h2_conn__push_hdr_values(kl, reverse(acr_h2_conn__split_lf_loop(v, 0, 0, al_len(v), None)), acc))
        else:
            return acr_h2_conn__map_to_header_pairs(m, tail(keys), acr_h2_conn__push_hdr_values(kl, [v], acc))

# Remove all pending outbound DATA entries belonging to stream sid.
def acr_h2_conn__drop_pending_stream(xs: list[AcrH2Conn__H2PendingData], sid: int, acc: list[AcrH2Conn__H2PendingData]) -> list[AcrH2Conn__H2PendingData]:
    if (xs is None):
        return reverse(acc)
    else:
        p = head(xs)
        if al_num_eq(acr_h2_conn__h2pendingdata_sid(p), sid):
            return acr_h2_conn__drop_pending_stream(tail(xs), sid, acc)
        else:
            return acr_h2_conn__drop_pending_stream(tail(xs), sid, cons(p, acc))

# Adjust every open per-stream send window by delta when peer SETTINGS_INITIAL_WINDOW_SIZE changes.
def acr_h2_conn__adjust_stream_wins(swins: dict[int, int], ks: list[int], delta: int) -> dict[int, int]:
    if (ks is None):
        return swins
    else:
        sid = head(ks)
        return acr_h2_conn__adjust_stream_wins(map_put(swins, sid, al_wrap((swins.get(sid) + delta))), tail(ks), delta)

# Return t when any stream send window exceeds the 2^31 - 1 maximum (RFC 9113 Section 6.9.2).
def acr_h2_conn__stream_wins_overflow_p(swins: dict[int, int], ks: list[int]) -> bool:
    if (ks is None):
        return None
    elif (swins.get(head(ks)) > 2147483647):
        return True
    else:
        return acr_h2_conn__stream_wins_overflow_p(swins, tail(ks))

# Reply to an optional shutdown waiter.
# !caps: !actors
def acr_h2_conn__writer_ack(reply_to: Pid[AcrH2Conn__H2WriterAck] | None) -> bool:
    if (not (reply_to is None)):
        send(reply_to, AcrH2Conn__H2WDone(self()))
    return True

# Reply with confirmed GOAWAY flush and transport close status to an optional waiter.
# !caps: !actors
def acr_h2_conn__writer_ack_close(reply_to: Pid[AcrH2Conn__H2WriterAck] | None, ok: bool) -> bool:
    if (not (reply_to is None)):
        send(reply_to, AcrH2Conn__H2WCloseResult(self(), ok))
    return True

# Fresh empty writer output batch.
def acr_h2_conn__outbuf_new() -> AcrH2Conn__H2OutBuf:
    return acr_h2_conn__make_h2outbuf(None, 0, 0, None)

# Append one encoded frame to the batch, keeping wire order.
def acr_h2_conn__outbuf_push(ob: AcrH2Conn__H2OutBuf, wire: str) -> AcrH2Conn__H2OutBuf:
    return acr_h2_conn__make_h2outbuf(
        cons(wire, acr_h2_conn__h2outbuf_chunks(ob)),
        al_wrap((acr_h2_conn__h2outbuf_bytes(ob) + al_len(wire))),
        al_wrap((acr_h2_conn__h2outbuf_frames(ob) + 1)),
        acr_h2_conn__h2outbuf_evs(ob)
    )

# Defer one coordinator event until the bytes buffered so far have been flushed.
def acr_h2_conn__outbuf_defer(ob: AcrH2Conn__H2OutBuf, ev: int) -> AcrH2Conn__H2OutBuf:
    return acr_h2_conn__h2outbuf_with_evs(ob, cons(ev, acr_h2_conn__h2outbuf_evs(ob)))

# Drop the buffered bytes (the transport failed) while keeping the deferred events to deliver.
def acr_h2_conn__outbuf_drop_bytes(ob: AcrH2Conn__H2OutBuf) -> AcrH2Conn__H2OutBuf:
    return acr_h2_conn__make_h2outbuf(None, 0, 0, acr_h2_conn__h2outbuf_evs(ob))

# Concatenate the batch into the single byte string handed to one transport write.
def acr_h2_conn__outbuf_wire(ob: AcrH2Conn__H2OutBuf) -> str:
    cs = acr_h2_conn__h2outbuf_chunks(ob)
    if ((not (cs is None)) and (tail(cs) is None)):
        return head(cs)
    else:
        return bytes_concat(reverse(cs))

# Return t when n more bytes still fit the batch cap (an empty batch always accepts a frame).
def acr_h2_conn__outbuf_fits_p(ob: AcrH2Conn__H2OutBuf, n: int, cap: int) -> bool:
    cur = acr_h2_conn__h2outbuf_bytes(ob)
    return (
        al_bool(al_num_eq(cur, 0)) or
        (al_bool((n >= 0)) and (al_bool((cur <= cap)) and al_bool((n <= al_wrap((cap - cur))))))
    )

# Return t when the batch reached its byte cap or 64 frames and must be flushed now.
def acr_h2_conn__outbuf_full_p(ob: AcrH2Conn__H2OutBuf, cap: int) -> bool:
    return (
        al_bool((acr_h2_conn__h2outbuf_bytes(ob) >= cap)) or
        al_bool((acr_h2_conn__h2outbuf_frames(ob) >= 64))
    )

# Largest DATA payload to encode next: fill the rest of the batch when the remaining body fits or at
# least 1 KiB of room is left (so a TLS record is never split into a full record plus a 9-byte tail),
# otherwise size a fresh cap-sized frame that flushes the batch first.
def acr_h2_conn__outbuf_data_limit(ob: AcrH2Conn__H2OutBuf, cap: int, rem: int) -> int:
    fill = al_wrap((al_wrap((cap - acr_h2_conn__h2outbuf_bytes(ob))) - 9))
    if ((fill >= rem) or (fill >= 1024)):
        return fill
    else:
        return al_wrap((cap - 9))

# Return t when nothing is buffered and no event awaits a flush.
def acr_h2_conn__outbuf_idle_p(ob: AcrH2Conn__H2OutBuf) -> bool:
    return (
        al_bool((acr_h2_conn__h2outbuf_chunks(ob) is None)) and
        al_bool((acr_h2_conn__h2outbuf_evs(ob) is None))
    )

# Block until the coordinator grants more read credit, returning -1 once it tells this reader to
# stop. Every coordinator exit path sends that stop, so a parked reader never outlives its
# connection; the timeout is only a last resort for a coordinator that died without one.
# !caps: !actors
def acr_h2_conn__reader_await_credit(credits: int) -> int:
    if (credits > 0):
        return credits
    else:
        __xar_msg = recv_timeout(30000)  # recv-match
        if __xar_msg is None:
            return 1
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH2Conn__H2RdCredit(n):
                    return al_wrap((credits + n))
                case AcrH2Conn__H2RdStop():
                    return -1

# Sum the byte lengths of a list of header block fragments.
# local
def acr_h2_conn__chunks_total_len(xs: list[str], acc: int) -> int:
    if (xs is None):
        return acc
    else:
        return acr_h2_conn__chunks_total_len(tail(xs), al_wrap((acc + al_len(head(xs)))))

# Return t when an accumulating HEADERS+CONTINUATION block exceeds 64 frames or 256 KiB, the
# bound that stops CONTINUATION floods from growing memory without limit.
def acr_h2_conn__header_block_too_big(chunks: list[str]) -> bool:
    return (al_bool((al_len(chunks) > 64)) or al_bool((acr_h2_conn__chunks_total_len(chunks, 0) > 262144)))

# Set bit in the active-stream bit set for sid.
def acr_h2_conn__active_set(act: dict[int, int], sid: int, bit: int) -> dict[int, int]:
    return map_put(act, sid, (al_map_get_or(act, sid, 0) | bit))

# Clear bit for sid, dropping the entry once neither the stream nor its handler is live.
def acr_h2_conn__active_clear(act: dict[int, int], sid: int, bit: int) -> dict[int, int]:
    if (not (sid in act)):
        return act
    else:
        nv = (act.get(sid) & al_wrap((3 - bit)))
        if al_num_eq(nv, 0):
            return map_del(act, sid)
        else:
            return map_put(act, sid, nv)

# Return t when sid names a stream the client has not opened yet (or an even server-push ID).
def acr_h2_conn__srv_idle_p(ss: AcrH2Conn__H2SrvState, sid: int) -> bool:
    return (al_bool(al_num_eq((sid & 1), 0)) or al_bool((sid > acr_h2_conn__h2srvstate_last_sid(ss))))

# Tell this connection's reader to exit, so a reader parked on credit never outlives its
# coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
# !caps: !actors
def acr_h2_conn__srv_wake_reader(ss: AcrH2Conn__H2SrvState) -> bool:
    send(acr_h2_conn__h2srvstate_reader(ss), AcrH2Conn__H2RdStop())
    return True

# Send a connection error GOAWAY and end the coordinator (nil result).
# !caps: !actors
def acr_h2_conn__srv_goaway(ss: AcrH2Conn__H2SrvState, code: int, detail: str) -> AcrH2Conn__H2SrvState | None:
    send(
        acr_h2_conn__h2srvstate_writer(ss),
        AcrH2Conn__H2WGoAwayAndClose(acr_h2_conn__h2srvstate_last_sid(ss), code, detail, None)
    )
    acr_h2_conn__srv_wake_reader(ss)
    return None

# Drop stream sid's receive state, returning its buffered request-body bytes to the connection budget.
def acr_h2_conn__srv_drop_stream(ss: AcrH2Conn__H2SrvState, sid: int) -> AcrH2Conn__H2SrvState:
    streams = acr_h2_conn__h2srvstate_streams(ss)
    if (not (sid in streams)):
        return ss
    else:
        return acr_h2_conn__h2srvstate_with_streams(
            acr_h2_conn__h2srvstate_with_buffered(
                ss,
                fx_max(
                    0,
                    al_wrap((acr_h2_conn__h2srvstate_buffered(ss) - acr_h2_conn__h2srvstream_recv_bytes(streams.get(sid))))
                )
            ),
            map_del(streams, sid)
        )

# Discard incoming frames, keeping the reader credited, until deadline-ns. A socket closed while the
# peer still has frames in flight is reset, which would discard the GOAWAY the peer must read, so a
# flooding peer is drained briefly (and its frames thrown away) before the connection goes down.
# local
# !caps: (!io !actors)
def acr_h2_conn__srv_linger_drain(ss: AcrH2Conn__H2SrvState, deadline_ns: int) -> bool:
    rem = al_wrap((al_wrap((deadline_ns - sys_time_ns())) // 1000000))
    if (rem <= 0):
        return True
    else:
        __xar_msg = recv_timeout(rem)  # recv-match
        if __xar_msg is None:
            return True
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH2Conn__H2SrvInFrame(_f):
                    send(acr_h2_conn__h2srvstate_reader(ss), AcrH2Conn__H2RdCredit(1))
                    return acr_h2_conn__srv_linger_drain(ss, deadline_ns)
                case AcrH2Conn__H2SrvInEof():
                    return True
                case AcrH2Conn__H2SrvInErr(_code, _detail):
                    return True

# Answer an excessive-load peer with GOAWAY ENHANCE_YOUR_CALM, let it drain for a grace period so it
# actually receives that frame, then close. Ends the coordinator (nil result).
# local
# !caps: (!io !actors)
def acr_h2_conn__srv_goaway_calm(ss: AcrH2Conn__H2SrvState, detail: str) -> AcrH2Conn__H2SrvState | None:
    send(
        acr_h2_conn__h2srvstate_writer(ss),
        AcrH2Conn__H2WGoAway(acr_h2_conn__h2srvstate_last_sid(ss), 11, detail)
    )
    acr_h2_conn__srv_linger_drain(ss, al_wrap((sys_time_ns() + 300000000)))
    send(acr_h2_conn__h2srvstate_writer(ss), AcrH2Conn__H2WStop(None))
    acr_h2_conn__srv_wake_reader(ss)
    return None

# Reserve credit for one control reply (PING ACK / SETTINGS ACK): past acr-h2-max-pending-ctl
# replies the writer has not flushed, or acr-h2-max-ctl-frames control frames on this connection,
# the peer is generating excessive load, so answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the
# connection instead of queueing replies without bound.
# local
# !caps: (!io !actors)
def acr_h2_conn__srv_ctl_reserve(ss: AcrH2Conn__H2SrvState) -> AcrH2Conn__H2SrvState | None:
    nrecv = al_wrap((acr_h2_conn__h2srvstate_ctl_recv(ss) + 1))
    if ((acr_h2_conn__h2srvstate_ctl_pending(ss) >= acr_h2_max_pending_ctl()) or
        (nrecv > acr_h2_max_ctl_frames())):
        return acr_h2_conn__srv_goaway_calm(ss, "control frame flood")
    else:
        return acr_h2_conn__h2srvstate_with_ctl_recv(
            acr_h2_conn__h2srvstate_with_ctl_pending(ss, al_wrap((acr_h2_conn__h2srvstate_ctl_pending(ss) + 1))),
            nrecv
        )

# Queue one reserved control reply for the writer.
# local
# !caps: !actors
def acr_h2_conn__srv_ctl_emit(ss: AcrH2Conn__H2SrvState, wire: str) -> AcrH2Conn__H2SrvState:
    send(acr_h2_conn__h2srvstate_writer(ss), AcrH2Conn__H2WSendCtl(wire))
    return ss

# Reserve credit for one control reply and queue it.
# !caps: (!io !actors)
def acr_h2_conn__srv_send_ctl(ss: AcrH2Conn__H2SrvState, wire: str) -> AcrH2Conn__H2SrvState | None:
    res = acr_h2_conn__srv_ctl_reserve(ss)
    if (res is None):
        return None
    else:
        return acr_h2_conn__srv_ctl_emit(res, wire)

# Count one consumed frame and refill the reader's credit window in batches, bounding how far the
# reader may run ahead of this coordinator.
# !caps: !actors
def acr_h2_conn__srv_grant_credit(ss: AcrH2Conn__H2SrvState) -> AcrH2Conn__H2SrvState:
    n = al_wrap((acr_h2_conn__h2srvstate_rd_consumed(ss) + 1))
    if (n < acr_h2_conn__reader_refill()):
        return acr_h2_conn__h2srvstate_with_rd_consumed(ss, n)
    else:
        send(acr_h2_conn__h2srvstate_reader(ss), AcrH2Conn__H2RdCredit(n))
        return acr_h2_conn__h2srvstate_with_rd_consumed(ss, 0)

# Reset stream sid with err-code and drop its receive state and open bit.
# !caps: !actors
def acr_h2_conn__srv_reset_stream(ss: AcrH2Conn__H2SrvState, sid: int, err_code: int) -> AcrH2Conn__H2SrvState:
    send(acr_h2_conn__h2srvstate_writer(ss), AcrH2Conn__H2WCancelAndReset(sid, err_code))
    return acr_h2_conn__h2srvstate_with_active(
        acr_h2_conn__srv_drop_stream(ss, sid),
        acr_h2_conn__active_clear(acr_h2_conn__h2srvstate_active(ss), sid, 1)
    )

# True when cumulative client/server stream resets exceed the rapid-reset budget (streams-opened/2 + 1000).
# local
def acr_h2_conn__srv_rst_flooded_p(ss: AcrH2Conn__H2SrvState) -> bool:
    return al_bool((acr_h2_conn__h2srvstate_rst_recv(ss) > al_wrap(((acr_h2_conn__h2srvstate_streams_opened(ss) >> 1) + 1000))))

# Account for one client-triggered or server-emitted error RST_STREAM (CVE-2023-44487 / CVE-2025-8671);
# terminates with GOAWAY(ENHANCE_YOUR_CALM) once the rapid-reset budget is exceeded.
# local
# !caps: (!io !actors)
def acr_h2_conn__srv_count_rst(ss: AcrH2Conn__H2SrvState) -> AcrH2Conn__H2SrvState | None:
    ss1 = acr_h2_conn__h2srvstate_with_rst_recv(ss, al_wrap((acr_h2_conn__h2srvstate_rst_recv(ss) + 1)))
    if al_truthy(acr_h2_conn__srv_rst_flooded_p(ss1)):
        return acr_h2_conn__srv_goaway_calm(ss, "rapid reset flood")
    else:
        return ss1

# Reset stream sid with err-code and enforce the rapid-reset / MadeYouReset flood cap.
# !caps: (!io !actors)
def acr_h2_conn__srv_reset_stream_checked(ss: AcrH2Conn__H2SrvState, sid: int, err_code: int) -> AcrH2Conn__H2SrvState | None:
    __xar_t18_tmp502 = acr_h2_conn__srv_count_rst(ss)
    if (__xar_t18_tmp502 is None):
        return None
    else:
        ss1 = __xar_t18_tmp502
        return acr_h2_conn__srv_reset_stream(ss1, sid, err_code)

# Check whether writer-triggered stream resets (e.g. WINDOW_UPDATE overflow) pushed past the flood cap.
# !caps: (!io !actors)
def acr_h2_conn__srv_check_writer_flood(ss: AcrH2Conn__H2SrvState) -> AcrH2Conn__H2SrvState | None:
    if al_truthy(acr_h2_conn__srv_rst_flooded_p(ss)):
        return acr_h2_conn__srv_goaway_calm(ss, "rapid reset flood")
    else:
        return ss

# Apply a writer lifecycle event: the stream is no longer open (kind 1 also drops receive state and counts reset).
# !caps: !actors
def acr_h2_conn__srv_apply_writer_ev(ss: AcrH2Conn__H2SrvState, sid: int, kind: int) -> AcrH2Conn__H2SrvState:
    ss1 = acr_h2_conn__h2srvstate_with_active(
        ss,
        acr_h2_conn__active_clear(acr_h2_conn__h2srvstate_active(ss), sid, 1)
    )
    if al_num_eq(kind, 1):
        return acr_h2_conn__h2srvstate_with_rst_recv(
            acr_h2_conn__srv_drop_stream(ss1, sid),
            al_wrap((acr_h2_conn__h2srvstate_rst_recv(ss1) + 1))
        )
    else:
        return ss1

# Apply a batch of deferred writer events (control acks and stream completions/resets) in wire order.
# !caps: !actors
def acr_h2_conn__srv_apply_writer_evs(ss: AcrH2Conn__H2SrvState, evs: list[int]) -> AcrH2Conn__H2SrvState:
    if (evs is None):
        return ss
    else:
        ev = head(evs)
        if (ev < 0):
            return acr_h2_conn__srv_apply_writer_evs(acr_h2_conn__h2srvstate_with_ctl_pending(
                ss,
                fx_max(0, al_wrap((acr_h2_conn__h2srvstate_ctl_pending(ss) - 1)))
            ), tail(evs))
        else:
            return acr_h2_conn__srv_apply_writer_evs(acr_h2_conn__srv_apply_writer_ev(ss, al_wrap((ev // 2)), (ev & 1)), tail(evs))

# At the concurrency limit, absorb already-sent writer/handler completion events for up to ms so
# a stream whose END_STREAM was just written is not miscounted (the peer may legally reuse its slot).
# !caps: !actors
def acr_h2_conn__srv_await_slot(ss: AcrH2Conn__H2SrvState, ms: int) -> AcrH2Conn__H2SrvState:
    if ((al_len(acr_h2_conn__h2srvstate_active(ss)) < acr_h2_conn__h2srvstate_max_streams(ss)) or
        (ms <= 0)):
        return ss
    else:
        __xar_msg = recv_timeout(ms)  # recv-match
        if __xar_msg is None:
            return ss
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH2Conn__H2SrvWriterEv(sid, kind):
                    return acr_h2_conn__srv_await_slot(acr_h2_conn__srv_apply_writer_ev(ss, sid, kind), ms)
                case AcrH2Conn__H2SrvWriterEvs(evs):
                    return acr_h2_conn__srv_await_slot(acr_h2_conn__srv_apply_writer_evs(ss, evs), ms)
                case AcrH2Conn__H2SrvWorkerDone(sid, w, reuse):
                    return acr_h2_conn__srv_await_slot(acr_h2_conn__srv_worker_done(ss, sid, w, reuse), ms)
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and (p in acr_h2_conn__h2srvstate_workers(ss))):
                    return acr_h2_conn__srv_await_slot(acr_h2_conn__srv_worker_down(ss, p), ms)

# Clear any pending CONTINUATION accumulation.
def acr_h2_conn__srv_clear_cont(ss: AcrH2Conn__H2SrvState) -> AcrH2Conn__H2SrvState:
    return acr_h2_conn__h2srvstate_with_cont_es(
        acr_h2_conn__h2srvstate_with_cont_chunks(acr_h2_conn__h2srvstate_with_cont_sid(ss, 0), None),
        None
    )

# Record a newly opened client stream for CVE-2023-44487 rapid-reset rate accounting.
def acr_h2_conn__srv_note_open(ss: AcrH2Conn__H2SrvState) -> AcrH2Conn__H2SrvState:
    return acr_h2_conn__h2srvstate_with_streams_opened(
        ss,
        al_wrap((acr_h2_conn__h2srvstate_streams_opened(ss) + 1))
    )

# Handle a client RST_STREAM on non-idle sid; terminate with GOAWAY(ENHANCE_YOUR_CALM) on rapid-reset floods
# (allows up to streams-opened/2 + 1000 resets per connection, matching H7 burst headroom while stopping CVE-2023-44487).
# !caps: (!io !actors)
def acr_h2_conn__srv_on_rst(ss: AcrH2Conn__H2SrvState, sid: int) -> AcrH2Conn__H2SrvState | None:
    __xar_t18_tmp502 = acr_h2_conn__srv_count_rst(ss)
    if (__xar_t18_tmp502 is None):
        return None
    else:
        ss1 = __xar_t18_tmp502
        send(acr_h2_conn__h2srvstate_writer(ss1), AcrH2Conn__H2WCancelStream(sid))
        return acr_h2_conn__srv_worker_cancel(acr_h2_conn__h2srvstate_with_active(
            acr_h2_conn__srv_drop_stream(ss1, sid),
            acr_h2_conn__active_clear(acr_h2_conn__h2srvstate_active(ss1), sid, 1)
        ), sid)

# Handle a non-ACK SETTINGS frame from the client.
# !caps: (!io !actors)
def acr_h2_conn__srv_on_settings(ss: AcrH2Conn__H2SrvState, payload: str) -> AcrH2Conn__H2SrvState | None:
    ht0 = acr_h2_conn__h2srvstate_peer_hdr_tbl(ss)
    iw0 = acr_h2_conn__h2srvstate_peer_init_win(ss)
    sv = parse_settings_for_role(
        payload,
        0,
        al_len(payload),
        make_h2settingsvals(True, 0, ht0, iw0, acr_h2_conn__h2srvstate_peer_max_frame(ss), 0, ht0, iw0),
        None
    )
    if (not al_truthy(h2settingsvals_ok(sv))):
        return acr_h2_conn__srv_goaway(ss, h2settingsvals_err_code(sv), "invalid SETTINGS")
    else:
        acked = acr_h2_conn__srv_ctl_reserve(ss)
        if (acked is None):
            return None
        else:
            writer = acr_h2_conn__h2srvstate_writer(acked)
            send(
                writer,
                AcrH2Conn__H2WPeerSettings(
                    h2settingsvals_max_frame(sv),
                    h2settingsvals_init_win(sv),
                    h2settingsvals_hdr_tbl(sv),
                    h2settingsvals_min_hdr_tbl(sv),
                    h2settingsvals_peak_init_win(sv)
                )
            )
            acr_h2_conn__srv_ctl_emit(acked, acr_h2_frame_settings_ack())
            return acr_h2_conn__h2srvstate_with_got_settings(
                acr_h2_conn__h2srvstate_with_peer_hdr_tbl(
                    acr_h2_conn__h2srvstate_with_peer_init_win(
                        acr_h2_conn__h2srvstate_with_peer_max_frame(acked, h2settingsvals_max_frame(sv)),
                        h2settingsvals_init_win(sv)
                    ),
                    h2settingsvals_hdr_tbl(sv)
                ),
                True
            )

# Notify all active server connection coordinators to stop gracefully.
# !caps: !actors
def acr_h2_conn__stop_all_srv_conns(conns: list[Pid[AcrH2Conn__H2SrvCoordMsg]]) -> bool:
    if (conns is None):
        return True
    else:
        send(head(conns), AcrH2Conn__H2SrvStopConn())
        return acr_h2_conn__stop_all_srv_conns(tail(conns))

# After asking the accepter to stop, close every descriptor it still hands over until it confirms exit.
# !caps: (!io !actors)
def acr_h2_conn__h2_srv_mgr_drain() -> bool:
    __xar_msg = recv_timeout(5000)  # recv-match
    if __xar_msg is None:
        return None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrH2Conn__H2MgrAccept(cfd):
                net.acr_tcp_close(cfd)
                return acr_h2_conn__h2_srv_mgr_drain()
            case AcrH2Conn__H2MgrAccepterDone():
                return True

# TCP accept loop forwarding accepted fds to the manager; the stop request is checked before every
# accept, and the manager is told when the loop has exited.
# !caps: (!io !actors)
def acr_h2_conn__h2_accept_loop(lfd: int, mgr: Pid[AcrH2Conn__H2SrvMgrMsg]) -> str:
    __xar_msg = recv_timeout(0)  # recv-match
    if __xar_msg is None:
        cfd = net.acr_tcp_accept_opt(lfd, 200)
        if (not (cfd is None)):
            send(mgr, AcrH2Conn__H2MgrAccept(cfd))
        return acr_h2_conn__h2_accept_loop(lfd, mgr)
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrH2Conn__H2AcceptStop():
                send(mgr, AcrH2Conn__H2MgrAccepterDone())
                return sym("stopped")

# Worker state of a worker told to stop (pool full or idle retirement) whose down notice is pending.
# local
def acr_h2_conn__srv_retired_tag() -> int:
    return -1152921504606846976

# Idle workers a connection keeps for reuse: at most 32 and never more than max-streams.
def acr_h2_conn__srv_pool_cap(ss: AcrH2Conn__H2SrvState) -> int:
    return fx_min(32, acr_h2_conn__h2srvstate_max_streams(ss))

# Largest request or response body (bytes) a job may carry and still return its worker to the pool. An idle
# pooled worker keeps its whole heap until it next runs, so a larger body would stay resident for up to its
# minute of idleness on each of up to 32 idle workers per connection; such a worker is retired instead.
# local
def acr_h2_conn__srv_reuse_max_body() -> int:
    return 65535

# True when neither the request body nor the response body of a finished job exceeds srv-reuse-max-body,
# so its worker may be pooled.
def acr_h2_conn__srv_small_job_p(req_body: str, resp_body: str) -> bool:
    return (
        al_bool((al_len(req_body) <= acr_h2_conn__srv_reuse_max_body())) and
        al_bool((al_len(resp_body) <= acr_h2_conn__srv_reuse_max_body()))
    )

# Most recently pooled idle worker, or nil when none is idle (the caller then spawns a fresh one).
def acr_h2_conn__srv_worker_take(ss: AcrH2Conn__H2SrvState) -> Pid[AcrH2Conn__H2WorkerMsg] | None:
    idle = acr_h2_conn__h2srvstate_idle(ss)
    if (idle is None):
        return None
    else:
        return head(idle)

# Record worker w (the pooled head or a freshly spawned one) as running stream sid.
def acr_h2_conn__srv_worker_assign(ss: AcrH2Conn__H2SrvState, w: Pid[AcrH2Conn__H2WorkerMsg], sid: int) -> AcrH2Conn__H2SrvState:
    idle = acr_h2_conn__h2srvstate_idle(ss)
    return acr_h2_conn__h2srvstate_with_wsid(
        acr_h2_conn__h2srvstate_with_workers(
            acr_h2_conn__h2srvstate_with_idle(
                ss,
                (tail(idle) if ((not (idle is None)) and al_equal(head(idle), w)) else idle)
            ),
            map_put(acr_h2_conn__h2srvstate_workers(ss), w, sid)
        ),
        map_put(acr_h2_conn__h2srvstate_wsid(ss), sid, w)
    )

# After a client reset of stream sid, mark its running worker cancelled. As before pooling, the handler
# runs to completion and keeps its slot (the writer drops its response), but the worker is never reused.
def acr_h2_conn__srv_worker_cancel(ss: AcrH2Conn__H2SrvState, sid: int) -> AcrH2Conn__H2SrvState:
    m = acr_h2_conn__h2srvstate_wsid(ss)
    if (not (sid in m)):
        return ss
    else:
        return acr_h2_conn__h2srvstate_with_wsid(
            acr_h2_conn__h2srvstate_with_workers(
                ss,
                map_put(acr_h2_conn__h2srvstate_workers(ss), m.get(sid), al_wrap((0 - sid)))
            ),
            map_del(m, sid)
        )

# Tell worker w to exit, keeping it tracked until its down notice arrives.
# local
# !caps: !actors
def acr_h2_conn__srv_retire_worker(ss: AcrH2Conn__H2SrvState, w: Pid[AcrH2Conn__H2WorkerMsg]) -> AcrH2Conn__H2SrvState:
    send(w, AcrH2Conn__H2WkStop())
    return acr_h2_conn__h2srvstate_with_workers(
        ss,
        map_put(acr_h2_conn__h2srvstate_workers(ss), w, acr_h2_conn__srv_retired_tag())
    )

# Remove pid p from a worker list.
# local
def acr_h2_conn__remove_pid(xs: list[Pid[AcrH2Conn__H2WorkerMsg]], p: Pid[AcrH2Conn__H2WorkerMsg], acc: list[Pid[AcrH2Conn__H2WorkerMsg]]) -> list[Pid[AcrH2Conn__H2WorkerMsg]]:
    if (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), p):
        return acr_h2_conn__remove_pid(tail(xs), p, acc)
    else:
        return acr_h2_conn__remove_pid(tail(xs), p, cons(head(xs), acc))

# A worker finished stream sid cleanly (response queueing follows on the writer): release the handler
# bit (bit 1 remains held until writer completion) and pool the worker, or stop it past the pool bound,
# when the stream was reset, or when the job carried a large body (reuse nil).
# !caps: !actors
def acr_h2_conn__srv_worker_done(ss: AcrH2Conn__H2SrvState, sid: int, w: Pid[AcrH2Conn__H2WorkerMsg], reuse: bool) -> AcrH2Conn__H2SrvState:
    workers = acr_h2_conn__h2srvstate_workers(ss)
    st = al_map_get_or(workers, w, 0)
    if (not (al_num_eq(st, sid) or al_num_eq(st, al_wrap((0 - sid))))):
        return ss
    else:
        ss1 = acr_h2_conn__h2srvstate_with_wsid(
            acr_h2_conn__h2srvstate_with_active(
                ss,
                acr_h2_conn__active_clear(acr_h2_conn__h2srvstate_active(ss), sid, 2)
            ),
            map_del(acr_h2_conn__h2srvstate_wsid(ss), sid)
        )
        if (al_truthy(reuse) and
            al_num_eq(st, sid) and
            (al_len(acr_h2_conn__h2srvstate_idle(ss1)) < acr_h2_conn__srv_pool_cap(ss1))):
            send(w, AcrH2Conn__H2WkPooled())
            return acr_h2_conn__h2srvstate_with_idle(
                acr_h2_conn__h2srvstate_with_workers(ss1, map_put(workers, w, 0)),
                cons(w, acr_h2_conn__h2srvstate_idle(ss1))
            )
        else:
            return acr_h2_conn__srv_retire_worker(ss1, w)

# A monitored worker exited. One still running a stream crashed, so that stream is reset with INTERNAL_ERROR
# (when still open) and both its open and handler bits are cleared (the writer reports no end for a reset);
# a cancelled one releases the handler slot of its reset stream; an idle one leaves the pool.
# !caps: !actors
def acr_h2_conn__srv_worker_down(ss: AcrH2Conn__H2SrvState, p: Pid[AcrH2Conn__H2WorkerMsg]) -> AcrH2Conn__H2SrvState:
    st = acr_h2_conn__h2srvstate_workers(ss).get(p)
    ss1 = acr_h2_conn__h2srvstate_with_workers(ss, map_del(acr_h2_conn__h2srvstate_workers(ss), p))
    if al_num_eq(st, acr_h2_conn__srv_retired_tag()):
        return ss1
    elif al_num_eq(st, 0):
        return acr_h2_conn__h2srvstate_with_idle(
            ss1,
            acr_h2_conn__remove_pid(acr_h2_conn__h2srvstate_idle(ss1), p, None)
        )
    elif (st > 0):
        send(acr_h2_conn__h2srvstate_writer(ss1), AcrH2Conn__H2WResetIfOpen(st, 2))
        return acr_h2_conn__h2srvstate_with_wsid(
            acr_h2_conn__h2srvstate_with_active(
                ss1,
                acr_h2_conn__active_clear(acr_h2_conn__h2srvstate_active(ss1), st, 3)
            ),
            map_del(acr_h2_conn__h2srvstate_wsid(ss1), st)
        )
    else:
        return acr_h2_conn__h2srvstate_with_active(
            ss1,
            acr_h2_conn__active_clear(acr_h2_conn__h2srvstate_active(ss1), al_wrap((0 - st)), 2)
        )

# An idle worker asked to retire after a long idle spell: stop it while it is still idle (a job
# already sent to it wins, and the worker serves that job instead).
# !caps: !actors
def acr_h2_conn__srv_worker_idle_exit(ss: AcrH2Conn__H2SrvState, w: Pid[AcrH2Conn__H2WorkerMsg]) -> AcrH2Conn__H2SrvState:
    workers = acr_h2_conn__h2srvstate_workers(ss)
    if ((w in workers) and al_num_eq(workers.get(w), 0)):
        return acr_h2_conn__srv_retire_worker(acr_h2_conn__h2srvstate_with_idle(
            ss,
            acr_h2_conn__remove_pid(acr_h2_conn__h2srvstate_idle(ss), w, None)
        ), w)
    else:
        return ss

# After reporting a finished job, wait for the coordinator's verdict: t once pooled, nil to exit (told to
# stop, coordinator gone, or no verdict by deadline-ns because the coordinator loop ended while the handler
# swallowed its stop). Stray messages, such as a handler's leftovers, are dropped so no job inherits them.
# rem-ms is the wait left until deadline-ns, which the caller derives on entry, so stray messages never
# extend the deadline.
# !caps: (!io !actors)
def acr_h2_conn__srv_worker_verdict(coord: Pid[AcrH2Conn__H2SrvCoordMsg], deadline_ns: int, rem_ms: int) -> bool:
    if (rem_ms <= 0):
        return None
    else:
        __xar_msg = recv_timeout(rem_ms)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH2Conn__H2WkPooled():
                    return True
                case AcrH2Conn__H2WkStop():
                    return None
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, coord)):
                    return None
                case _:
                    return acr_h2_conn__srv_worker_verdict(coord, deadline_ns, al_wrap((al_wrap((deadline_ns - sys_time_ns())) // 1000000)))

# Send a stop to each worker in ws.
# local
# !caps: !actors
def acr_h2_conn__stop_worker_list(ws: list[Pid[AcrH2Conn__H2WorkerMsg]]) -> bool:
    if (ws is None):
        return True
    else:
        send(head(ws), AcrH2Conn__H2WkStop())
        return acr_h2_conn__stop_worker_list(tail(ws))

# Tell every live worker to exit as the connection ends: idle ones exit at once and running ones as soon
# as their handler returns (the closed writer drops their responses).
# !caps: !actors
def acr_h2_conn__srv_stop_workers(ss: AcrH2Conn__H2SrvState) -> bool:
    return acr_h2_conn__stop_worker_list(map_keys(acr_h2_conn__h2srvstate_workers(ss)))

# Encode response status + headers with a single-slot HPACK cache (reused when status, headers and HpackCtx match).
# Returns #(hblock new-hpack new-rcache).
def acr_h2_conn__resp_hpack_encode(hp: Hpackctx, rc: AcrH2Conn__H2RespHpCache | None, st: int, headers: dict[str, str]) -> tuple[str, Hpackctx, AcrH2Conn__H2RespHpCache | None]:
    if ((not (rc is None)) and
        al_num_eq(acr_h2_conn__h2resphpcache_st(rc), st) and
        al_eq(acr_h2_conn__h2resphpcache_hp(rc), hp) and
        al_num_eq(al_len(headers), al_len(acr_h2_conn__h2resphpcache_hdrs(rc))) and
        al_equal(acr_h2_conn__h2resphpcache_hdrs(rc), headers)):
        return [acr_h2_conn__h2resphpcache_blk(rc), hp, rc]
    else:
        sts = ("200" if al_num_eq(st, 200) else str(st))
        reg = acr_h2_conn__map_to_header_pairs(headers, map_keys(headers), None)
        enc = acr_h2_hpack_encode(hp, cons(cons(":status", sts), reg), True)
        hp1 = tail(enc)
        return [
            head(enc),
            hp1,
            (acr_h2_conn__make_h2resphpcache(st, headers, hp1, head(enc)) if al_eq(hp1, hp) else rc)
        ]

# Fields of the interim RFC 8297 103 Early Hints HEADERS frame a handler requested through the reserved
# :early-hints key (comma-joined Link values), or nil when absent, empty, or the final status is 304, 4xx or 5xx.
# local
def acr_h2_conn__resp_early_hints_info(st: int, headers: dict[str, str]) -> dict[str, str] | None:
    v = headers.get(":early-hints")
    if (stringp(v) and (al_len(v) > 0) and (st >= 200) and (st <= 399) and (not al_num_eq(st, 304))):
        return {"link": v}
    else:
        return None

# The final response fields without the reserved :early-hints key (zero copy when it is absent).
# local
def acr_h2_conn__resp_strip_early_hints(headers: dict[str, str]) -> dict[str, str]:
    if (":early-hints" in headers):
        return map_del(headers, ":early-hints")
    else:
        return headers

# Queue a handler response on the writer: the interim 103 Early Hints HEADERS frame first when requested
# (no END_STREAM), then the final HEADERS and DATA.
# !caps: !actors
def acr_h2_conn__srv_send_resp(writer: Pid[AcrH2Conn__H2WriterCmd], sid: int, status: int, headers: dict[str, str], body: str) -> bool:
    __xar_t18_tmp502 = acr_h2_conn__resp_early_hints_info(status, headers)
    if (__xar_t18_tmp502 is None):
        None
    else:
        info = __xar_t18_tmp502
        send(writer, AcrH2Conn__H2WSendInfo(sid, info))
    send(
        writer,
        AcrH2Conn__H2WSendResp(sid, status, acr_h2_conn__resp_strip_early_hints(headers), body)
    )
    return True

