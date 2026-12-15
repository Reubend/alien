# [Alien pure view (python) | 169 fns, 16 structs | 63 effectful]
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

# module acr_h3

# export: h3frame, h3data, h3headers, h3settings, h3goaway, h3cancelpush, h3maxpushid, h3unknown, h3request, h3response, h3server, h3client, make-h3request, h3request-method, h3request-path, h3request-authority, h3request-headers, h3request-body, make-h3response, h3response-status, h3response-headers, h3response-body, h3client-conn, qpack-static-count, qpack-static-entry, qpack-encode-int, qpack-decode-int, qpack-encode-field-section, qpack-decode-field-section, h3-encode-frame, h3-encode-frames, h3-decode-frames, h3-header-get, h3-parse-request, h3-parse-response, h3-parse-response-with, h3-control-check, h3-control-check-client, h3-request-frame-check, h3-uni-check, h3-scan-data-bytes, h3-qpack-enc-check, h3-qpack-parse-probe, acr-h3-start, acr-h3-start-opts, acr-h3-start-qpack, acr-h3-port, acr-h3-stop, acr-h3-stop-deadline, acr-h3-connect, acr-h3-connect-qpack, acr-h3-qpack-stats, acr-h3-client-with-authority, acr-h3-request, acr-h3-request-cap, acr-h3-request-cap-result, acr-h3-goaway, acr-h3-client-polling, acr-h3-close

import acr_net as net

import acr_supervisor as sup

import acr_quic as q

import acr_quic_wire as qw

import acr_h3_qpack as qp

import http1_lex as h1x

import result as res

# Encode v with an n-bit prefix; flags supplies the bits above the prefix in the first byte.
def acr_h3__qpack_encode_int(flags: int, n: int, v: int) -> str:
    return qp.qpack_encode_int(flags, n, v)

# Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized.
def acr_h3__qpack_decode_int(s: str, off: int, n: int) -> tuple[int, int] | None:
    return qp.qpack_decode_int(s, off, n)

# Number of static table entries (99).
def acr_h3__qpack_static_count() -> int:
    return qp.qpack_static_count()

# Static table entry i as (name . value); i must be 0..98.
def acr_h3__qpack_static_entry(i: int) -> tuple[str, str]:
    return qp.qpack_static_entry(i)

# Encode a static-only field section (Required Insert Count = 0, Delta Base = 0).
def acr_h3__qpack_encode_field_section(fields: list[tuple[str, str]]) -> str:
    return qp.qpack_encode_field_section_static(fields)

# Decode a static-only field section (rejecting dynamic references and Huffman literals).
def acr_h3__qpack_decode_field_section(s: str) -> list[tuple[str, str]] | None:
    return qp.qpack_decode_field_section_static(s)

# Value of the first field named name, or "".
def acr_h3__h3_header_get(fs: list[tuple[str, str]], name: str) -> str:
    if (fs is None):
        return ""
    elif al_equal(head(head(fs)), name):
        return tail(head(fs))
    else:
        return acr_h3__h3_header_get(tail(fs), name)

# HTTP/3 frames; H3Unknown keeps reserved/unknown frame types so receivers can skip them.
@dataclass(frozen=True)
class AcrH3__H3Data:
    data: str

@dataclass(frozen=True)
class AcrH3__H3Headers:
    block: str

@dataclass(frozen=True)
class AcrH3__H3Settings:
    pairs: list[tuple[int, int]]

@dataclass(frozen=True)
class AcrH3__H3Goaway:
    id: int

@dataclass(frozen=True)
class AcrH3__H3CancelPush:
    id: int

@dataclass(frozen=True)
class AcrH3__H3MaxPushId:
    id: int

@dataclass(frozen=True)
class AcrH3__H3Unknown:
    ftype: int
    payload: str

AcrH3__H3Frame = AcrH3__H3Data | AcrH3__H3Headers | AcrH3__H3Settings | AcrH3__H3Goaway | AcrH3__H3CancelPush | AcrH3__H3MaxPushId | AcrH3__H3Unknown

# Encode a varint the library produced itself; an out-of-range value is a bug.
# local
def acr_h3__vlq(v: int) -> str:
    e = q.quic_vlq_encode(v)
    if (e is None):
        raise RuntimeError("acr_h3: varint out of range")
    else:
        return e

# Encode SETTINGS identifier/value pairs.
# local
def acr_h3__enc_settings(ps: list[tuple[int, int]], acc: list[str]) -> str:
    if (ps is None):
        return bytes_concat(reverse(acc))
    else:
        return acr_h3__enc_settings(tail(ps), cons((acr_h3__vlq(head(head(ps))) + acr_h3__vlq(tail(head(ps)))), acc))

# Frame type and payload of a frame.
# local
def acr_h3__frame_parts(f: AcrH3__H3Frame) -> tuple[int, str]:
    match f:
        case AcrH3__H3Data(d):
            return cons(0, d)
        case AcrH3__H3Headers(b):
            return cons(1, b)
        case AcrH3__H3Settings(ps):
            return cons(4, acr_h3__enc_settings(ps, None))
        case AcrH3__H3Goaway(id):
            return cons(7, acr_h3__vlq(id))
        case AcrH3__H3CancelPush(id):
            return cons(3, acr_h3__vlq(id))
        case AcrH3__H3MaxPushId(id):
            return cons(13, acr_h3__vlq(id))
        case AcrH3__H3Unknown(ft, p):
            return cons(ft, p)

# Wire encoding: type varint, length varint, payload.
def acr_h3__h3_encode_frame(f: AcrH3__H3Frame) -> str:
    p = acr_h3__frame_parts(f)
    return (acr_h3__vlq(head(p)) + acr_h3__vlq(al_len(tail(p))) + tail(p))

# Append type varint, length varint, and payload of each frame into a single reversed chunk list.
# local
def acr_h3__h3_enc_parts(fs: list[AcrH3__H3Frame], acc: list[str]) -> list[str]:
    if (fs is None):
        return reverse(acc)
    else:
        p = acr_h3__frame_parts(head(fs))
        return acr_h3__h3_enc_parts(tail(fs), cons(tail(p), cons(acr_h3__vlq(al_len(tail(p))), cons(acr_h3__vlq(head(p)), acc))))

# Concatenated wire encoding of several frames in a single bytes-concat allocation.
def acr_h3__h3_encode_frames(fs: list[AcrH3__H3Frame]) -> str:
    if (fs is None):
        return ""
    else:
        return bytes_concat(acr_h3__h3_enc_parts(fs, None))

# True for identifiers reserved for greasing (0x1f * N + 0x21).
# local
def acr_h3__reserved_id(v: int) -> bool:
    return (al_bool((v >= 33)) and al_bool(al_num_eq((al_wrap((v - 33)) % 31), 0)))

# True when a SETTINGS payload is a complete list of pairs with no duplicate and no HTTP/2-only ids;
# seen ids live in a map so the duplicate check stays linear.
# local
def acr_h3__settings_valid(s: str, off: int, seen: dict[int, bool]) -> bool:
    if (off >= al_len(s)):
        return True
    else:
        k = q.quic_vlq_decode(s, off)
        if (k is None):
            return None
        else:
            v = q.quic_vlq_decode(s, tail(k))
            if (v is None):
                return None
            elif (al_num_eq(head(k), 0) or ((head(k) >= 2) and (head(k) <= 5))):
                return None
            elif (head(k) in seen):
                return None
            else:
                return acr_h3__settings_valid(s, tail(v), map_put(seen, head(k), True))

# Bind adjacent QUIC varint results without attempting the second read when the first fails.
# macro
def acr_h3__with_vlq_pair(names, s, off, *body):
    fst = head(names)
    snd = head(tail(names))
    return [sym("let*"), [[fst, [sym("q/quic-vlq-decode"), s, off]], [snd, [sym("if"), [sym("null"), fst], None, [sym("q/quic-vlq-decode"), s, [sym("cdr"), fst]]]]], *body]

# Decode the pairs of a validated SETTINGS payload.
# local
def acr_h3__dec_settings(s: str, off: int, acc: list[tuple[int, int]]) -> list[tuple[int, int]]:
    return acr_h3__with_vlq_pair(k(v), s, off, (
        reverse(acc)
        if ((k is None) or (v is None))
        else acr_h3__dec_settings(s, tail(v), cons(cons(head(k), head(v)), acc))
    ))

# Decode a payload that must be exactly one varint.
# local
def acr_h3__dec_one(p: str) -> int:
    r = q.quic_vlq_decode(p, 0)
    if ((not (r is None)) and al_num_eq(tail(r), al_len(p))):
        return head(r)
    else:
        return -1

# Build a frame of type ft from its payload; nil for malformed payloads, PUSH_PROMISE and HTTP/2 types.
# local
def acr_h3__make_frame(ft: int, p: str) -> AcrH3__H3Frame | None:
    if al_num_eq(ft, 0):
        return AcrH3__H3Data(p)
    elif al_num_eq(ft, 1):
        return AcrH3__H3Headers(p)
    elif al_num_eq(ft, 4):
        if al_truthy(acr_h3__settings_valid(p, 0, {})):
            return AcrH3__H3Settings(acr_h3__dec_settings(p, 0, None))
        else:
            return None
    elif (al_num_eq(ft, 3) or al_num_eq(ft, 7) or al_num_eq(ft, 13)):
        v = acr_h3__dec_one(p)
        if (v < 0):
            return None
        elif al_num_eq(ft, 3):
            return AcrH3__H3CancelPush(v)
        elif al_num_eq(ft, 7):
            return AcrH3__H3Goaway(v)
        else:
            return AcrH3__H3MaxPushId(v)
    elif (al_num_eq(ft, 2) or
        al_num_eq(ft, 5) or
        al_num_eq(ft, 6) or
        al_num_eq(ft, 8) or
        al_num_eq(ft, 9)):
        return None
    else:
        return AcrH3__H3Unknown(ft, p)

# Status of the frame at off: 1 complete, 0 incomplete, -1 malformed (a varint that does not decode
# although 8 bytes are present); bounds use subtraction so a huge length cannot wrap.
# local
def acr_h3__frame_status(s: str, off: int) -> int:
    t1 = q.quic_vlq_decode(s, off)
    if (t1 is None):
        if (8 <= al_wrap((al_len(s) - off))):
            return -1
        else:
            return 0
    else:
        l1 = q.quic_vlq_decode(s, tail(t1))
        if (l1 is None):
            if (8 <= al_wrap((al_len(s) - tail(t1)))):
                return -1
            else:
                return 0
        elif ((head(l1) < 0) or (head(l1) > al_wrap((al_len(s) - tail(l1))))):
            return 0
        else:
            return 1

# Decode the complete frame at off as (frame . next).
# local
def acr_h3__frame_at(s: str, off: int) -> tuple[AcrH3__H3Frame, int] | None:
    return acr_h3__with_vlq_pair(t1(l1), s, off, (
        None
        if ((t1 is None) or (l1 is None))
        else (
            lambda p0:
                (
                    lambda n:
                        (
                            lambda f:
                                (None if (f is None) else cons(f, al_wrap((p0 + n))))
                        )((
                                None
                                if ((n < 0) or (n > al_wrap((al_len(s) - p0))))
                                else acr_h3__make_frame(head(t1), al_sub(s, p0, al_wrap((p0 + n))))
                            ))
                )(head(l1))
        )(tail(l1))
    ))

# Decode every frame in a complete buffer.
# local
def acr_h3__dec_frames(s: str, off: int, acc: list[AcrH3__H3Frame]) -> list[AcrH3__H3Frame] | None:
    if (off >= al_len(s)):
        return reverse(acc)
    else:
        r = acr_h3__frame_at(s, off)
        if (r is None):
            return None
        else:
            return acr_h3__dec_frames(s, tail(r), cons(head(r), acc))

# Decode a complete sequence of frames (a finished request or response stream), or nil.
def acr_h3__h3_decode_frames(s: str) -> list[AcrH3__H3Frame] | None:
    return acr_h3__dec_frames(s, 0, None)

# An HTTP/3 request as seen by handlers (headers exclude pseudo-header fields).
@dataclass(frozen=True)
class AcrH3__H3Request:
    method: str
    path: str
    authority: str
    headers: list[tuple[str, str]]
    body: str

# An HTTP/3 response (headers exclude :status).
@dataclass(frozen=True)
class AcrH3__H3Response:
    status: int
    headers: list[tuple[str, str]]
    body: str

# Command protocol for pooled per-connection HTTP/3 request worker actors.
@dataclass(frozen=True)
class AcrH3__H3WkRun:
    sid: int
    qon: bool
    init: str
    init_fin: bool

@dataclass(frozen=True)
class AcrH3__H3WkPooled:
    pass

@dataclass(frozen=True)
class AcrH3__H3WkStop:
    pass

AcrH3__H3WkCmd = AcrH3__H3WkRun | AcrH3__H3WkPooled | AcrH3__H3WkStop

# Control protocol of HTTP/3 server and client helper actors. H3Charge asks a server connection
# actor to reserve n buffered request-body bytes for the sending stream (n <= 0 releases, unanswered).
@dataclass(frozen=True)
class AcrH3__H3Stop:
    reply: Pid[AcrH3__H3Ack]
    tag: int

@dataclass(frozen=True)
class AcrH3__H3StopDeadline:
    reply: Pid[AcrH3__H3Ack]
    tag: int
    dl_ns: int

@dataclass(frozen=True)
class AcrH3__H3GoawaySeen:
    id: int

@dataclass(frozen=True)
class AcrH3__H3PeerSettings:
    qcap: int
    qblocked: int

@dataclass(frozen=True)
class AcrH3__H3QpackEncBytes:
    data: str

@dataclass(frozen=True)
class AcrH3__H3QpackDecBytes:
    data: str

@dataclass(frozen=True)
class AcrH3__H3QpackEncReq:
    reply: Pid[AcrH3__H3Ack]
    tag: int
    sid: int
    fields: list[tuple[str, str]]

@dataclass(frozen=True)
class AcrH3__H3QpackDecReq:
    reply: Pid[AcrH3__H3Ack]
    tag: int
    sid: int
    blk: str

@dataclass(frozen=True)
class AcrH3__H3QpackCancel:
    sid: int

@dataclass(frozen=True)
class AcrH3__H3QpackStats:
    reply: Pid[AcrH3__H3Ack]
    tag: int

@dataclass(frozen=True)
class AcrH3__H3Query:
    reply: Pid[AcrH3__H3Ack]
    tag: int

@dataclass(frozen=True)
class AcrH3__H3Polling:
    reply: Pid[AcrH3__H3Ack]
    tag: int

@dataclass(frozen=True)
class AcrH3__H3Claim:
    reply: Pid[AcrH3__H3Ack]
    tag: int
    ty: int

@dataclass(frozen=True)
class AcrH3__H3Charge:
    reply: Pid[AcrH3__H3Ack]
    tag: int
    n: int

@dataclass(frozen=True)
class AcrH3__H3WkDone:
    w: Pid[AcrH3__H3WkCmd]
    sid: int
    reuse: bool

AcrH3__H3Ctl = AcrH3__H3Stop | AcrH3__H3StopDeadline | AcrH3__H3GoawaySeen | AcrH3__H3PeerSettings | AcrH3__H3QpackEncBytes | AcrH3__H3QpackDecBytes | AcrH3__H3QpackEncReq | AcrH3__H3QpackDecReq | AcrH3__H3QpackCancel | AcrH3__H3QpackStats | AcrH3__H3Query | AcrH3__H3Polling | AcrH3__H3Claim | AcrH3__H3Charge | AcrH3__H3WkDone

# Replies to H3Ctl RPCs.
@dataclass(frozen=True)
class AcrH3__H3Ok:
    tag: int
    v: int

@dataclass(frozen=True)
class AcrH3__H3EncReply:
    tag: int
    blk: str

@dataclass(frozen=True)
class AcrH3__H3DecReply:
    tag: int
    fields: list[tuple[str, str]] | None
    err: int

@dataclass(frozen=True)
class AcrH3__H3Pair:
    tag: int
    a: int
    b: int

AcrH3__H3Ack = AcrH3__H3Ok | AcrH3__H3EncReply | AcrH3__H3DecReply | AcrH3__H3Pair

# Running HTTP/3 server handle.
@dataclass(frozen=True)
class AcrH3__H3Server:
    lst: q.Quiclistener
    pid: Pid[AcrH3__H3Ctl]
    port: int

# Connected HTTP/3 client handle: QUIC connection, control stream id, helper actor, authority, and QPACK flag.
@dataclass(frozen=True)
class AcrH3__H3Client:
    conn: q.Quicconn
    ctl_sid: int
    ctl: Pid[AcrH3__H3Ctl]
    host: str
    qpack: bool

# Our SETTINGS: QPACK table capacity & blocked stream cap, 64 KiB field sections, plus one grease pair.
# local
def acr_h3__our_settings(qcap: int, qblocked: int) -> AcrH3__H3Frame:
    return AcrH3__H3Settings([cons(1, qcap), cons(7, qblocked), cons(6, 65536), cons(64, 7)])

# Control stream preface: stream type 0x00, SETTINGS, then a reserved frame receivers must skip.
# local
def acr_h3__control_preface(qcap: int, qblocked: int) -> str:
    return (bytes_byte(0) + acr_h3__h3_encode_frame(acr_h3__our_settings(qcap, qblocked)) + acr_h3__h3_encode_frame(AcrH3__H3Unknown(33, "grease")))

# Lowercase ASCII header names (RFC 9114 Section 4.2 requires lowercase field names).
# local
def acr_h3__lower_loop(s: str, i: int, acc: list[str]) -> str:
    if (i >= al_len(s)):
        return bytes_concat(reverse(acc))
    else:
        c = al_at(s, i)
        return acr_h3__lower_loop(s, al_wrap((i + 1)), cons(bytes_byte((al_wrap((c + 32)) if ((c >= 65) and (c <= 90)) else c)), acc))

# Lowercase every header name.
# local
def acr_h3__lower_headers(hs: list[tuple[str, str]], acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (hs is None):
        return reverse(acc)
    else:
        return acr_h3__lower_headers(tail(hs), cons(cons(acr_h3__lower_loop(head(head(hs)), 0, None), tail(head(hs))), acc))

# True for an RFC 9110 tchar that may appear in an HTTP/3 field name: lowercase letters, digits and
# !#$%&'*+-.^_`|~ (uppercase is malformed in HTTP/3, RFC 9114 Section 4.2).
# local
def acr_h3__tchar_lower(c: int) -> bool:
    return (
        (al_bool((c >= 97)) and al_bool((c <= 122))) or
        (
            (al_bool((c >= 48)) and al_bool((c <= 57))) or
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
                                                al_bool(al_num_eq(c, 45)) or
                                                (
                                                    al_bool(al_num_eq(c, 46)) or
                                                    (
                                                        al_bool(al_num_eq(c, 94)) or
                                                        (
                                                            al_bool(al_num_eq(c, 95)) or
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

# True when s[i..] is non-empty and made only of lowercase tchar bytes (an RFC 9110 token).
# local
def acr_h3__token_lower(s: str, i: int) -> bool:
    if (i >= al_len(s)):
        return al_bool((i > 0))
    elif al_truthy(acr_h3__tchar_lower(al_at(s, i))):
        return acr_h3__token_lower(s, al_wrap((i + 1)))
    else:
        return None

# True for any RFC 9110 tchar byte (including uppercase letters, used to validate :method).
# local
def acr_h3__tchar(c: int) -> bool:
    return (True if ((c >= 65) and (c <= 90)) else acr_h3__tchar_lower(c))

# True when s[i..] is non-empty and made only of RFC 9110 tchar bytes.
# local
def acr_h3__token_ok(s: str, i: int) -> bool:
    if (i >= al_len(s)):
        return al_bool((i > 0))
    elif al_truthy(acr_h3__tchar(al_at(s, i))):
        return acr_h3__token_ok(s, al_wrap((i + 1)))
    else:
        return None

# True for an ASCII letter (A-Z or a-z).
# local
def acr_h3__alpha_p(c: int) -> bool:
    return ((al_bool((c >= 65)) and al_bool((c <= 90))) or (al_bool((c >= 97)) and al_bool((c <= 122))))

# True when s[i..] matches RFC 3986 Section 3.1 scheme tail characters (ALPHA / DIGIT / "+" / "-" / ".").
# local
def acr_h3__scheme_tail(s: str, i: int) -> bool:
    if (i >= al_len(s)):
        return True
    else:
        c = al_at(s, i)
        if (al_truthy(acr_h3__alpha_p(c)) or
            ((c >= 48) and (c <= 57)) or
            al_num_eq(c, 43) or
            al_num_eq(c, 45) or
            al_num_eq(c, 46)):
            return acr_h3__scheme_tail(s, al_wrap((i + 1)))
        else:
            return None

# True when s is a valid RFC 3986 URI scheme.
# local
def acr_h3__scheme_ok(s: str) -> bool:
    return (
        (acr_h3__scheme_tail(s, 1) if al_truthy(acr_h3__alpha_p(al_at(s, 0))) else None)
        if (al_len(s) > 0)
        else None
    )

# True when s contains ASCII space or horizontal tab.
# local
def acr_h3__has_ws(s: str) -> bool:
    return (al_bool((bytes_find_byte(s, 0, 32) >= 0)) or al_bool((bytes_find_byte(s, 0, 9) >= 0)))

# True when s is a well-formed RFC 9114 Section 4.3.1 :authority or host value (non-empty host[:port]).
# local
def acr_h3__authority_ok(s: str) -> bool:
    return (h1x.valid_host_value_p(s) if (al_len(s) > 0) else None)

# True when validated authority a carries an explicit ":port" suffix (RFC 9114 Section 4.4 CONNECT).
# local
def acr_h3__has_port_p(a: str) -> bool:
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

# True when n is a valid field name: a lowercase token, or ':' followed by one for pseudo-headers.
# local
def acr_h3__name_ok(n: str) -> bool:
    if al_truthy(acr_h3__pseudo_p(n)):
        return (acr_h3__token_lower(al_sub(n, 1, al_len(n)), 0) if (al_len(n) > 1) else None)
    else:
        return acr_h3__token_lower(n, 0)

# True for a byte allowed in a field value: HTAB, SP, VCHAR or obs-text (RFC 9110 Section 5.5).
# local
def acr_h3__value_byte(b: int) -> bool:
    return (
        al_bool(al_num_eq(b, 9)) or
        ((al_bool((b >= 32)) and al_bool((b <= 126))) or al_bool((b >= 128)))
    )

# True when s[i..] holds only field value bytes.
# local
def acr_h3__value_bytes(s: str, i: int) -> bool:
    if (i >= al_len(s)):
        return True
    elif al_truthy(acr_h3__value_byte(al_at(s, i))):
        return acr_h3__value_bytes(s, al_wrap((i + 1)))
    else:
        return None

# True when b is SP or HTAB.
# local
def acr_h3__ows_byte(b: int) -> bool:
    return (al_bool(al_num_eq(b, 32)) or al_bool(al_num_eq(b, 9)))

# True when s is not a valid field-content sequence: a control byte (NUL, CR, LF and other CTLs, DEL)
# or leading/trailing SP/HTAB makes the field malformed (RFC 9114 Sections 4.2 and 10.3).
# local
def acr_h3__has_ctl(s: str) -> bool:
    return (
        True
        if (not al_truthy(acr_h3__value_bytes(s, 0)))
        else (
            al_or(
                acr_h3__ows_byte(al_at(s, 0)),
                lambda: acr_h3__ows_byte(al_at(s, al_wrap((al_len(s) - 1))))
            )
            if (al_len(s) > 0)
            else None
        )
    )

# True when field names are lowercase RFC 9110 tokens, every value is valid field-content and every
# pseudo-header precedes the regular fields.
# local
def acr_h3__fields_valid(fs: list[tuple[str, str]], seen_regular: bool) -> bool:
    if (fs is None):
        return True
    else:
        n = head(head(fs))
        pseudo = acr_h3__pseudo_p(n)
        if ((not al_truthy(acr_h3__name_ok(n))) or al_truthy(acr_h3__has_ctl(tail(head(fs))))):
            return None
        elif (al_truthy(pseudo) and al_truthy(seen_regular)):
            return None
        else:
            return acr_h3__fields_valid(tail(fs), (seen_regular if al_truthy(seen_regular) else al_bool((not al_truthy(pseudo)))))

# True for a pseudo-header field name (leading colon).
# local
def acr_h3__pseudo_p(n: str) -> bool:
    return (al_bool((al_len(n) > 0)) and al_bool(al_num_eq(al_at(n, 0), 58)))

# True for connection-specific fields that make an HTTP/3 message malformed (RFC 9114 Section 4.2);
# te is allowed only with the value "trailers".
# local
def acr_h3__conn_specific(n: str, v: str) -> bool:
    return (
        al_equal(n, "connection") or
        (
            al_equal(n, "keep-alive") or
            (
                al_equal(n, "proxy-connection") or
                (
                    al_equal(n, "transfer-encoding") or
                    (al_equal(n, "upgrade") or (al_equal(n, "te") and al_bool((not al_equal(v, "trailers")))))
                )
            )
        )
    )

# True when every pseudo-header is one of allowed and appears once, no connection-specific field is present,
# and te: trailers appears at most once (RFC 9114 Sections 4.2 and 4.3).
# local
def acr_h3__fields_allowed(fs: list[tuple[str, str]], allowed: list[str], seen: list[str]) -> bool:
    if (fs is None):
        return True
    else:
        n = head(head(fs))
        if al_truthy(acr_h3__conn_specific(n, tail(head(fs)))):
            return None
        elif al_equal(n, "te"):
            if (not (member("te", seen) is None)):
                return None
            else:
                return acr_h3__fields_allowed(tail(fs), allowed, cons("te", seen))
        elif al_truthy(acr_h3__pseudo_p(n)):
            if ((member(n, allowed) is None) or (not (member(n, seen) is None))):
                return None
            else:
                return acr_h3__fields_allowed(tail(fs), allowed, cons(n, seen))
        else:
            return acr_h3__fields_allowed(tail(fs), allowed, seen)

# Number of fields named name.
# local
def acr_h3__count_field(fs: list[tuple[str, str]], name: str, acc: int) -> int:
    if (fs is None):
        return acc
    else:
        return acr_h3__count_field(tail(fs), name, (al_wrap((acc + 1)) if al_equal(head(head(fs)), name) else acc))

# True when :authority and host headers (when present) are valid and consistent (RFC 9114 Section 4.3.1).
# local
def acr_h3__host_authority_ok(fs: list[tuple[str, str]]) -> bool:
    ac = acr_h3__count_field(fs, ":authority", 0)
    hc = acr_h3__count_field(fs, "host", 0)
    au = acr_h3__h3_header_get(fs, ":authority")
    ho = acr_h3__h3_header_get(fs, "host")
    return (
        (
            (
                True
                if al_num_eq(hc, 0)
                else (
                    (
                        al_bool(al_num_eq(ac, 0)) or
                        al_equal(acr_h3__lower_loop(au, 0, None), acr_h3__lower_loop(ho, 0, None))
                    )
                    if al_truthy(acr_h3__authority_ok(ho))
                    else None
                )
            )
            if al_truthy((True if al_num_eq(ac, 0) else acr_h3__authority_ok(au)))
            else None
        )
        if (hc <= 1)
        else None
    )

# True when :path is valid for the request scheme and method (RFC 9114 Section 4.3.1).
# local
def acr_h3__path_ok(m: str, sc: str, p: str) -> bool:
    sl = acr_h3__lower_loop(sc, 0, None)
    return (
        al_bool((al_len(p) > 0)) and
        (
            al_bool((not al_truthy(acr_h3__has_ws(p)))) and
            (
                al_bool((not (al_equal(sl, "http") or al_equal(sl, "https")))) or
                (al_bool(al_num_eq(al_at(p, 0), 47)) or (al_equal(m, "OPTIONS") and al_equal(p, "*")))
            )
        )
    )

# True for a well-formed request header section: valid names/values, only request pseudo-headers, each at
# most once, valid :method token, consistent :authority/host, and :scheme plus :path for every method but CONNECT.
# local
def acr_h3__request_fields_ok(fs: list[tuple[str, str]]) -> bool:
    m = acr_h3__h3_header_get(fs, ":method")
    sc = acr_h3__h3_header_get(fs, ":scheme")
    p = acr_h3__h3_header_get(fs, ":path")
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    acr_h3__has_port_p(acr_h3__h3_header_get(fs, ":authority"))
                                    if al_num_eq(acr_h3__count_field(fs, ":authority", 0), 1)
                                    else None
                                )
                                if al_num_eq(acr_h3__count_field(fs, ":path", 0), 0)
                                else None
                            )
                            if al_num_eq(acr_h3__count_field(fs, ":scheme", 0), 0)
                            else None
                        )
                        if al_equal(m, "CONNECT")
                        else (acr_h3__path_ok(m, sc, p) if al_truthy(acr_h3__scheme_ok(sc)) else None)
                    )
                    if al_truthy(acr_h3__host_authority_ok(fs))
                    else None
                )
                if al_truthy(acr_h3__token_ok(m, 0))
                else None
            )
            if al_truthy(acr_h3__fields_allowed(fs, [":method", ":scheme", ":authority", ":path"], None))
            else None
        )
        if al_truthy(acr_h3__fields_valid(fs, None))
        else None
    )

# True for a well-formed response header section: valid names and exactly one :status pseudo-header.
# local
def acr_h3__response_fields_ok(fs: list[tuple[str, str]]) -> bool:
    return (
        (
            al_bool(al_num_eq(acr_h3__count_field(fs, ":status", 0), 1))
            if al_truthy(acr_h3__fields_allowed(fs, [":status"], None))
            else None
        )
        if al_truthy(acr_h3__fields_valid(fs, None))
        else None
    )

# True when a decoded trailer section is well formed: valid names, no pseudo-headers, no
# connection-specific fields, and no forbidden framing/routing trailers (RFC 9114 Section 4.1, RFC 9110 Section 6.5.1).
# local
def acr_h3__trailers_fields_ok(fs: list[tuple[str, str]] | None) -> bool:
    return (
        (
            (
                (
                    al_bool(al_num_eq(acr_h3__count_field(fs, "content-length", 0), 0)) and
                    (
                        al_bool(al_num_eq(acr_h3__count_field(fs, "host", 0), 0)) and
                        al_bool(al_num_eq(acr_h3__count_field(fs, "te", 0), 0))
                    )
                )
                if al_truthy(acr_h3__fields_allowed(fs, None, None))
                else None
            )
            if al_truthy(acr_h3__fields_valid(fs, None))
            else None
        )
        if (not (fs is None))
        else None
    )

# Regular (non-pseudo) fields in order.
# local
def acr_h3__regular_fields(fs: list[tuple[str, str]], acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (fs is None):
        return reverse(acc)
    else:
        return acr_h3__regular_fields(tail(fs), (acc if al_truthy(acr_h3__pseudo_p(head(head(fs)))) else cons(head(fs), acc)))

# Split DATA bodies into frames of at most 16 KiB (zero-copy fast path for <= 16 KiB).
# local
def acr_h3__data_frames(body: str, off: int, acc: list[AcrH3__H3Frame]) -> list[AcrH3__H3Frame]:
    if (al_num_eq(off, 0) and al_num_eq(al_len(body), 0)):
        return None
    elif (al_num_eq(off, 0) and (al_len(body) <= 16384)):
        return [AcrH3__H3Data(body)]
    elif (off >= al_len(body)):
        return reverse(acc)
    else:
        e = (al_wrap((off + 16384)) if (al_wrap((off + 16384)) < al_len(body)) else al_len(body))
        return acr_h3__data_frames(body, e, cons(AcrH3__H3Data(al_sub(body, off, e)), acc))

# Parse a decimal string of 1..18 digits, or -1.
# local
def acr_h3__parse_dec(s: str, i: int, acc: int) -> int:
    if (al_num_eq(al_len(s), 0) or (al_len(s) > 18)):
        return -1
    elif (i >= al_len(s)):
        return acc
    elif ((al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        return acr_h3__parse_dec(s, al_wrap((i + 1)), al_wrap((al_wrap((acc * 10)) + al_wrap((al_at(s, i) - 48)))))
    else:
        return -1

# True when content-length appears at most once with a decimal value that (when check) equals the
# received body length; duplicate, empty or non-numeric values are malformed.
# local
def acr_h3__length_ok(fields: list[tuple[str, str]], n: int, check: bool) -> bool:
    k = acr_h3__count_field(fields, "content-length", 0)
    if al_num_eq(k, 0):
        return True
    elif (k > 1):
        return None
    else:
        v = acr_h3__parse_dec(acr_h3__h3_header_get(fields, "content-length"), 0, 0)
        return (al_bool((v >= 0)) and (al_bool((not al_truthy(check))) or al_bool(al_num_eq(v, n))))

# Parse a three-digit :status value in 100..599, or -1.
# local
def acr_h3__parse_status(s: str) -> int:
    if (not al_num_eq(al_len(s), 3)):
        return -1
    else:
        a = al_wrap((al_at(s, 0) - 48))
        b = al_wrap((al_at(s, 1) - 48))
        c = al_wrap((al_at(s, 2) - 48))
        if ((a < 1) or (a > 5) or (b < 0) or (b > 9) or (c < 0) or (c > 9)):
            return -1
        else:
            return al_wrap((al_wrap((a * 100)) + al_wrap((al_wrap((b * 10)) + c))))

# Preserve connection-level framing errors without allocating a frame list.
@dataclass(frozen=True)
class AcrH3__H3Parsed:
    code: int
    fields: list[tuple[str, str]]
    status: int
    body: str

# Bound work on frames that make no progress on headers or body bytes.
# local
def acr_h3__ignorable_frame_limit() -> int:
    return 8192

# Maximum interim 1xx HEADERS frames accepted on one response stream (matches HTTP/1.1).
# local
def acr_h3__interim_limit() -> int:
    return 8

# Charge empty DATA and extensions only, after checking for forbidden frame types.
# local
def acr_h3__ignorable_frame(ft: int, n: int) -> bool:
    if al_num_eq(ft, 0):
        return al_bool(al_num_eq(n, 0))
    else:
        return al_bool((not al_num_eq(ft, 1)))

# Connection-level error for a prohibited type or truncated frame header/payload.
# local
def acr_h3__message_frame_error(ft: int, valid: bool, response: bool) -> int:
    if al_num_eq(ft, 5):
        if al_truthy(response):
            return 264
        else:
            return 261
    elif al_truthy(acr_h3__req_forbidden(ft)):
        return 261
    elif (not al_truthy(valid)):
        return 262
    else:
        return 0

# Verify initial headers. A valid interim response has status 1 until final headers arrive.
# local
def acr_h3__message_status(fs: list[tuple[str, str]], response: bool) -> int:
    if (fs is None):
        return -1
    elif (not al_truthy(response)):
        if al_truthy(acr_h3__request_fields_ok(fs)):
            return 0
        else:
            return -1
    elif (not al_truthy(acr_h3__response_fields_ok(fs))):
        return -1
    else:
        st = acr_h3__parse_status(acr_h3__h3_header_get(fs, ":status"))
        if ((st < 0) or al_num_eq(st, 101)):
            return -1
        elif (st >= 200):
            return st
        elif ((acr_h3__count_field(fs, "content-length", 0) > 0) or
            (acr_h3__count_field(fs, "transfer-encoding", 0) > 0)):
            return -1
        else:
            return 1

# Static QPACK field-section decoder adapter returning (fields . timed-out).
# local
def acr_h3__decode_static(blk: str) -> tuple[list[tuple[str, str]] | None, bool]:
    return cons(acr_h3__qpack_decode_field_section(blk), None)

# Assemble DATA in an affine, growing buffer, with no per-frame slices or retained list cells.
# Negative status (-1 malformed, -2 QPACK timeout) still checks frame envelopes but stops collecting payloads.
# local
# !caps: !e
# !unique: body: !strbuf
def acr_h3__message_loop(wire: str, off: int, left: int, interim: int, response: bool, decode: Callable[[str], tuple[list[tuple[str, str]] | None, bool]], fs: list[tuple[str, str]], st: int, body: Strbuf, trailers: bool) -> AcrH3__H3Parsed:
    if al_num_eq(off, al_len(wire)):
        return acr_h3__make_h3parsed(
            (-1 if al_num_eq(st, -2) else 0),
            fs,
            st,
            ("" if (st < 0) else strbuf_to_str(body))
        )
    else:
        size = al_len(wire)
        type_ok = qw.vlq_ok(wire, off, size)
        ft = (qw.vlq_at(wire, off) if al_truthy(type_ok) else -1)
        lo = (al_wrap((off + qw.vlq_size_at(wire, off))) if al_truthy(type_ok) else off)
        len_ok = (qw.vlq_ok(wire, lo, size) if al_truthy(type_ok) else None)
        p = (al_wrap((lo + qw.vlq_size_at(wire, lo))) if al_truthy(len_ok) else off)
        n = (qw.vlq_at(wire, lo) if al_truthy(len_ok) else 0)
        rem = (al_wrap((left - 1)) if al_truthy(acr_h3__ignorable_frame(ft, n)) else left)
        err = acr_h3__message_frame_error(ft, (al_bool((n <= al_wrap((size - p)))) if al_truthy(len_ok) else None), response)
        end = (al_wrap((p + n)) if al_num_eq(err, 0) else p)
        if (err > 0):
            return acr_h3__make_h3parsed(err, None, -1, "")
        elif (rem < 0):
            return acr_h3__make_h3parsed(0, None, -1, "")
        elif (st < 0):
            return acr_h3__message_loop(wire, end, rem, interim, response, decode, None, st, body, None)
        elif al_num_eq(ft, 0):
            if ((fs is None) or al_truthy(trailers)):
                return acr_h3__message_loop(wire, end, rem, interim, response, decode, None, -1, body, None)
            elif al_num_eq(n, 0):
                return acr_h3__message_loop(wire, end, rem, interim, response, decode, fs, st, body, None)
            else:
                return acr_h3__message_loop(wire, end, rem, interim, response, decode, fs, st, strbuf_push_slice_bang(body, wire, p, end), None)
        elif al_num_eq(ft, 1):
            if (fs is None):
                dec = decode(al_sub(wire, p, end))
                fields = head(dec)
                status = (-2 if al_truthy(tail(dec)) else acr_h3__message_status(fields, response))
                if (al_num_eq(status, 1) and (interim >= acr_h3__interim_limit())):
                    return acr_h3__make_h3parsed(0, None, -1, "")
                else:
                    return acr_h3__message_loop(wire, end, rem, (al_wrap((interim + 1)) if al_num_eq(status, 1) else interim), response, decode, (None if ((status < 0) or al_num_eq(status, 1)) else fields), status, body, None)
            elif (not al_truthy(trailers)):
                dec = decode(al_sub(wire, p, end))
                if al_truthy(tail(dec)):
                    return acr_h3__message_loop(wire, end, rem, interim, response, decode, None, -2, body, None)
                elif al_truthy(acr_h3__trailers_fields_ok(head(dec))):
                    return acr_h3__message_loop(wire, end, rem, interim, response, decode, fs, st, body, True)
                else:
                    return acr_h3__message_loop(wire, end, rem, interim, response, decode, None, -1, body, None)
            else:
                return acr_h3__message_loop(wire, end, rem, interim, response, decode, None, -1, body, None)
        else:
            return acr_h3__message_loop(wire, end, rem, interim, response, decode, fs, st, body, trailers)

# Build a validated request, checking content-length against the assembled DATA.
# local
def acr_h3__parsed_request(p: AcrH3__H3Parsed) -> AcrH3__H3Request | None:
    fs = acr_h3__h3parsed_fields(p)
    body = acr_h3__h3parsed_body(p)
    if ((fs is None) or (not al_truthy(acr_h3__length_ok(fs, al_len(body), True)))):
        return None
    else:
        return acr_h3__make_h3request(
            acr_h3__h3_header_get(fs, ":method"),
            acr_h3__h3_header_get(fs, ":path"),
            acr_h3__h3_header_get(fs, ":authority"),
            acr_h3__regular_fields(fs, None),
            body
        )

# Build a final response; HEAD, 204 and 304 forbid content independently of content-length.
# local
def acr_h3__parsed_response(p: AcrH3__H3Parsed, head_2: bool) -> AcrH3__H3Response | None:
    fs = acr_h3__h3parsed_fields(p)
    body = acr_h3__h3parsed_body(p)
    st = acr_h3__h3parsed_status(p)
    no_content = (head_2 if al_truthy(head_2) else (al_bool(al_num_eq(st, 204)) or al_bool(al_num_eq(st, 304))))
    if ((fs is None) or
        (al_truthy(no_content) and (al_len(body) > 0)) or
        (not al_truthy(acr_h3__length_ok(fs, al_len(body), al_bool((not al_truthy(no_content))))))):
        return None
    else:
        return acr_h3__make_h3response(st, acr_h3__regular_fields(fs, None), body)

# Parse a complete request with static QPACK, or nil on malformed or excessive framing.
def acr_h3__h3_parse_request(wire: str) -> AcrH3__H3Request | None:
    return acr_h3__parsed_request(acr_h3__message_loop(wire, 0, acr_h3__ignorable_frame_limit(), 0, None, acr_h3__decode_static, None, 0, strbuf_new(0), None))

# Parse a complete response with static QPACK, skipping valid interim responses.
def acr_h3__h3_parse_response(wire: str, head_2: bool) -> AcrH3__H3Response | None:
    return acr_h3__parsed_response(acr_h3__message_loop(wire, 0, acr_h3__ignorable_frame_limit(), 0, True, acr_h3__decode_static, None, 0, strbuf_new(0), None), head_2)

# Parse a complete response with a caller-provided QPACK decoder for both headers and trailers.
# !caps: !e
def acr_h3__h3_parse_response_with(wire: str, head_2: bool, decode: Callable[[str], list[tuple[str, str]] | None]) -> AcrH3__H3Response | None:
    return acr_h3__parsed_response(acr_h3__message_loop(wire, 0, acr_h3__ignorable_frame_limit(), 0, True, (lambda blk: cons(decode(blk), None)), None, 0, strbuf_new(0), None), head_2)

# Drop pseudo-headers, content-length, connection-specific, and invalid/CTL-bearing fields so
# the library-generated message stays well formed and immune to header injection.
# local
def acr_h3__user_headers(hs: list[tuple[str, str]], acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (hs is None):
        return reverse(acc)
    else:
        n = head(head(hs))
        v = tail(head(hs))
        return acr_h3__user_headers(tail(hs), (
            acc
            if (al_truthy(acr_h3__pseudo_p(n)) or
                (not al_truthy(acr_h3__name_ok(n))) or
                al_truthy(acr_h3__has_ctl(v)) or
                al_equal(n, "content-length") or
                al_equal(n, "te") or
                al_truthy(acr_h3__conn_specific(n, v)))
            else cons(head(hs), acc)
        ))

# Response header fields for r. A HEAD response sends no content (RFC 9110 8.6): a strict decimal content-length
# supplied by the handler is the GET length it reports; without one the body length is used when a body was
# supplied, and content-length is omitted for an empty body.
# local
def acr_h3__response_fields(r: AcrH3__H3Response, head_2: bool) -> list[tuple[str, str]]:
    body = acr_h3__h3response_body(r)
    st = acr_h3__h3response_status(r)
    bare = (al_bool(al_num_eq(st, 204)) or al_bool(al_num_eq(st, 304)))
    uhs = acr_h3__h3response_headers(r)
    hcl = (
        acr_h3__parse_dec(acr_h3__h3_header_get(acr_h3__lower_headers(uhs, None), "content-length"), 0, 0)
        if al_truthy(head_2)
        else -1
    )
    cl = (None if al_truthy(bare) else ([cons("content-length", str(hcl))] if (hcl >= 0) else (None if (al_truthy(head_2) and al_num_eq(al_len(body), 0)) else [cons("content-length", str(al_len(body)))])))
    if (uhs is None):
        return cons(cons(":status", str(st)), cl)
    else:
        return append([cons(":status", str(st))], acr_h3__user_headers(acr_h3__lower_headers(uhs, None), None), cl)

# Wire form of a response using a pre-encoded QPACK header block blk.
# local
def acr_h3__response_wire_blk(r: AcrH3__H3Response, head_2: bool, blk: str) -> str:
    st = acr_h3__h3response_status(r)
    return acr_h3__h3_encode_frames(cons(
        AcrH3__H3Headers(blk),
        (
            None
            if (al_truthy(head_2) or al_num_eq(st, 204) or al_num_eq(st, 304))
            else acr_h3__data_frames(acr_h3__h3response_body(r), 0, None)
        )
    ))

# Wire form of a response using static-only QPACK encoding.
# local
def acr_h3__response_wire(r: AcrH3__H3Response, head_2: bool) -> str:
    return acr_h3__response_wire_blk(r, head_2, acr_h3__qpack_encode_field_section(acr_h3__response_fields(r, head_2)))

# H3 connection error for the first frame that may not appear on a request stream (RFC 9114 Sections
# 7.1, 7.2): HTTP/2-only types (0x02, 0x06, 0x08, 0x09) and control-only frames (CANCEL_PUSH,
# SETTINGS, GOAWAY, MAX_PUSH_ID) are H3_FRAME_UNEXPECTED (261), as is a client's PUSH_PROMISE; a
# server's PUSH_PROMISE is H3_ID_ERROR (264) since push is never enabled, and a frame truncated by the
# end of the stream is H3_FRAME_ERROR (262). Budget exhaustion is stream-local, so returns 0.
# local
def acr_h3__request_frame_code(s: str, off: int, from_server: bool, left: int) -> int:
    if al_num_eq(off, al_len(s)):
        return 0
    else:
        return acr_h3__with_vlq_pair(t1(l1), s, off, (
            lambda ft:
                (
                    lambda err:
                        (err if ((err > 0) or (l1 is None)) else (acr_h3__request_frame_code(s, al_wrap((tail(l1) + head(l1))), from_server, left) if (not al_truthy(acr_h3__ignorable_frame(ft, head(l1)))) else (0 if al_num_eq(left, 0) else acr_h3__request_frame_code(s, al_wrap((tail(l1) + head(l1))), from_server, al_wrap((left - 1))))))
                )(acr_h3__message_frame_error(ft, (al_bool((not (l1 is None))) and al_bool((head(l1) <= al_wrap((al_len(s) - tail(l1)))))), from_server))
        )((-1 if (t1 is None) else head(t1))))

# Frame types never allowed on a request stream (RFC 9114 Section 7.2): reserved HTTP/2 types, SETTINGS,
# PUSH_PROMISE, GOAWAY and MAX_PUSH_ID.
# local
def acr_h3__req_forbidden(ft: int) -> bool:
    return ((al_bool((ft >= 2)) and al_bool((ft <= 9))) or al_bool(al_num_eq(ft, 13)))

# Test hook: the H3 connection error for a complete request (from-server nil) or response stream, or 0.
def acr_h3__h3_request_frame_check(wire: str, from_server: bool) -> int:
    return acr_h3__request_frame_code(wire, 0, from_server, acr_h3__ignorable_frame_limit())

# Incremental response scan for the wire/body caps. Negative ft marks start (-1), a framing error (-2),
# or an exhausted frame budget (-3). hb holds a split header; left counts ignorable frame slots; hdrs
# counts HEADERS frames and phase tracks DATA/trailers (0 before DATA, 1 after DATA, 2 after trailers).
@dataclass(frozen=True)
class AcrH3__H3Scan:
    ft: int
    rem: int
    data: int
    hb: str
    left: int
    hdrs: int
    phase: int

# Advance the response byte counter without per-frame allocations. Only a split header needs copying.
# local
def acr_h3__scan_chunk_loop(s: str, i: int, ft: int, rem: int, n: int, hb: str, left: int, hdrs: int, phase: int) -> AcrH3__H3Scan:
    if ((i >= al_len(s)) or (ft <= -2)):
        return acr_h3__make_h3scan(ft, rem, n, hb, left, hdrs, phase)
    elif (rem > 0):
        k = (rem if (rem < al_wrap((al_len(s) - i))) else al_wrap((al_len(s) - i)))
        return acr_h3__scan_chunk_loop(s, al_wrap((i + k)), ft, al_wrap((rem - k)), (al_wrap((n + k)) if al_num_eq(ft, 0) else n), "", left, hdrs, phase)
    else:
        carry = al_len(hb)
        start = (i if al_num_eq(carry, 0) else 0)
        end = (al_wrap((i + 16)) if (al_wrap((i + 16)) < al_len(s)) else al_len(s))
        b = (s if al_num_eq(carry, 0) else (hb + al_sub(s, i, end)))
        type_ok = qw.vlq_ok(b, start, al_len(b))
        ty = (qw.vlq_at(b, start) if al_truthy(type_ok) else -1)
        lo = (al_wrap((start + qw.vlq_size_at(b, start))) if al_truthy(type_ok) else start)
        len_ok = (qw.vlq_ok(b, lo, al_len(b)) if al_truthy(type_ok) else None)
        if (al_truthy(acr_h3__req_forbidden(ty)) or
            ((not al_truthy(len_ok)) and (al_wrap((al_len(b) - lo)) >= 8))):
            return acr_h3__make_h3scan(-2, 0, n, "", left, hdrs, phase)
        elif al_truthy(len_ok):
            next = al_wrap((lo + qw.vlq_size_at(b, lo)))
            size = qw.vlq_at(b, lo)
            slots = (al_wrap((left - 1)) if al_truthy(acr_h3__ignorable_frame(ty, size)) else left)
            hdr_over = ((al_bool((hdrs >= al_wrap((acr_h3__interim_limit() + 2)))) if al_num_eq(phase, 0) else (None if al_num_eq(phase, 1) else True)) if al_num_eq(ty, 1) else (al_bool((hdrs > al_wrap((acr_h3__interim_limit() + 1)))) if (al_num_eq(ty, 0) and al_num_eq(phase, 0)) else None))
            nhdrs = (al_wrap((hdrs + 1)) if al_num_eq(ty, 1) else hdrs)
            nphase = (2 if (al_num_eq(ty, 1) and al_num_eq(phase, 1)) else (1 if (al_num_eq(ty, 0) and al_num_eq(phase, 0) and (hdrs > 0)) else phase))
            if ((slots < 0) or al_truthy(hdr_over)):
                return acr_h3__make_h3scan(-3, 0, n, "", 0, nhdrs, nphase)
            else:
                return acr_h3__scan_chunk_loop(s, (next if al_num_eq(carry, 0) else al_wrap((i + al_wrap((next - carry))))), ty, size, n, "", slots, nhdrs, nphase)
        else:
            return acr_h3__make_h3scan(ft, 0, n, (hb + al_sub(s, i, al_len(s))), left, hdrs, phase)

# Count DATA while receiving, so over-cap responses can be refused before FIN.
# local
def acr_h3__scan_chunk(sc: AcrH3__H3Scan, s: str, i: int) -> AcrH3__H3Scan:
    return acr_h3__scan_chunk_loop(s, i, acr_h3__h3scan_ft(sc), acr_h3__h3scan_rem(sc), acr_h3__h3scan_data(sc), acr_h3__h3scan_hb(sc), acr_h3__h3scan_left(sc), acr_h3__h3scan_hdrs(sc), acr_h3__h3scan_phase(sc))

# Test hook: DATA bytes counted across chunks, -1 for a bad header, or -2 for frame-budget exhaustion.
def acr_h3__h3_scan_data_bytes(chunks: list[str]) -> int:
    sc = acr_h3__scan_all(acr_h3__make_h3scan(-1, 0, 0, "", acr_h3__ignorable_frame_limit(), 0, 0), chunks)
    ft = acr_h3__h3scan_ft(sc)
    if al_num_eq(ft, -3):
        return -2
    elif al_num_eq(ft, -2):
        return -1
    else:
        return acr_h3__h3scan_data(sc)

# Scan every chunk in order.
# local
def acr_h3__scan_all(sc: AcrH3__H3Scan, cs: list[str]) -> AcrH3__H3Scan:
    if (cs is None):
        return sc
    else:
        return acr_h3__scan_all(acr_h3__scan_chunk(sc, head(cs), 0), tail(cs))

# Scan a response stream as chunks arrive. Pass FIN or bad framing to the final parser but report the
# ignorable-frame budget, byte caps (64 MiB raw or cap + 128 KiB) and deadline separately.
# local
# !caps: (!io !actors)
def acr_h3__read_response(c: q.Quicconn, sid: int, acc: list[str], total: int, sc: AcrH3__H3Scan, fin: bool, cap: int, deadline: int) -> tuple[str, str]:
    left = al_wrap((al_wrap((deadline - sys_time_ns())) // 1000000))
    raw = (al_wrap((cap + 131072)) if ((cap >= 0) and (cap < al_wrap((67108864 - 131072)))) else 67108864)
    if al_num_eq(acr_h3__h3scan_ft(sc), -3):
        return cons(sym("frame-budget"), "")
    elif ((not al_num_eq(acr_h3__h3scan_ft(sc), -2)) and
        ((total > raw) or ((cap >= 0) and (acr_h3__h3scan_data(sc) > cap)))):
        return cons(sym("too-large"), "")
    elif (al_truthy(fin) or al_num_eq(acr_h3__h3scan_ft(sc), -2)):
        return cons(sym("ok"), (head(acc) if (tail(acc) is None) else bytes_concat(reverse(acc))))
    elif (left <= 0):
        return cons(sym("timeout"), "")
    else:
        r = q.quic_stream_recv(c, sid, (left if (left < 5000) else 5000))
        if (r is None):
            return cons(sym("transport"), "")
        else:
            return acr_h3__read_response(c, sid, cons(head(r), acc), al_wrap((total + al_len(head(r)))), acr_h3__scan_chunk(sc, head(r), 0), tail(r), cap, deadline)

# Abort only this stream, then drain for up to 10 s to return connection credit and collect the stream state.
# local
# !caps: (!io !actors)
def acr_h3__cancel_stream(c: q.Quicconn, sid: int, code: int) -> bool:
    q.quic_stream_abort(c, sid, code)
    spawn((lambda : acr_h3__drain_until(c, sid, al_wrap((sys_time_ns() + 10000000000)))), None)
    return True

# Look up setting identifier k in decoded SETTINGS pairs, returning defval when absent.
# local
def acr_h3__setting_val(ps: list[tuple[int, int]], k: int, defval: int) -> int:
    if (ps is None):
        return defval
    elif al_num_eq(head(head(ps)), k):
        return tail(head(ps))
    else:
        return acr_h3__setting_val(tail(ps), k, defval)

# Outcome of examining a frame at off in a control stream buffer: code 0 means more data is needed, 1
# means one frame was consumed (next offset, GOAWAY id or -1, SETTINGS flag, peer QPACK cap & blocked),
# and any code >= 256 is the H3 error to close the connection with.
@dataclass(frozen=True)
class AcrH3__H3CtlStep:
    code: int
    next: int
    goaway: int
    settings: bool
    qcap: int
    qblk: int

# Largest control stream buffer kept while waiting for a frame to complete (64 KiB).
# local
def acr_h3__ctl_buf_max() -> int:
    return 65536

# H3 error for a complete control frame at off that failed to decode: malformed SETTINGS is
# H3_SETTINGS_ERROR, other malformed known frames H3_FRAME_ERROR and reserved HTTP/2 or
# PUSH_PROMISE types H3_FRAME_UNEXPECTED, all preceded by the SETTINGS-first rule.
# local
def acr_h3__bad_ctl_code(buf: str, off: int, got: bool) -> int:
    t1 = q.quic_vlq_decode(buf, off)
    ft = (-1 if (t1 is None) else head(t1))
    if al_num_eq(ft, 4):
        if al_truthy(got):
            return 261
        else:
            return 265
    elif (not al_truthy(got)):
        return 266
    elif (al_num_eq(ft, 3) or al_num_eq(ft, 7) or al_num_eq(ft, 13)):
        return 262
    else:
        return 261

# Declared payload length of the frame at off in buf, or -1 while its header is incomplete.
# local
def acr_h3__declared_len(buf: str, off: int) -> int:
    return acr_h3__with_vlq_pair(t1(l1), buf, off, (-1 if (l1 is None) else head(l1)))

# Apply the control stream rules (RFC 9114 Sections 5.2, 6.2.1, 7.2, 9) to the frame at off in buf.
# local
def acr_h3__control_next(buf: str, off: int, got: bool, client: bool, last: int) -> AcrH3__H3CtlStep:
    st = acr_h3__frame_status(buf, off)
    if (st < 0):
        return acr_h3__make_h3ctlstep(262, 0, -1, None, 0, 0)
    elif (acr_h3__declared_len(buf, off) > acr_h3__ctl_buf_max()):
        return acr_h3__make_h3ctlstep(263, 0, -1, None, 0, 0)
    elif al_num_eq(st, 0):
        if (al_wrap((al_len(buf) - off)) > al_wrap((acr_h3__ctl_buf_max() + 16))):
            return acr_h3__make_h3ctlstep(263, 0, -1, None, 0, 0)
        else:
            return acr_h3__make_h3ctlstep(0, 0, -1, None, 0, 0)
    else:
        r = acr_h3__frame_at(buf, off)
        if (r is None):
            return acr_h3__make_h3ctlstep(acr_h3__bad_ctl_code(buf, off, got), 0, -1, None, 0, 0)
        else:
            nx = tail(r)
            match head(r):
                case AcrH3__H3Settings(ps):
                    if al_truthy(got):
                        return acr_h3__make_h3ctlstep(261, 0, -1, None, 0, 0)
                    else:
                        return acr_h3__make_h3ctlstep(
                            1,
                            nx,
                            -1,
                            True,
                            acr_h3__setting_val(ps, 1, 0),
                            acr_h3__setting_val(ps, 7, 0)
                        )
                case AcrH3__H3Goaway(id):
                    if (not al_truthy(got)):
                        return acr_h3__make_h3ctlstep(266, 0, -1, None, 0, 0)
                    elif ((al_truthy(client) and (not al_num_eq((id & 3), 0))) or ((last >= 0) and (id > last))):
                        return acr_h3__make_h3ctlstep(264, 0, -1, None, 0, 0)
                    else:
                        return acr_h3__make_h3ctlstep(1, nx, id, None, 0, 0)
                case AcrH3__H3Unknown(_, _):
                    if al_truthy(got):
                        return acr_h3__make_h3ctlstep(1, nx, -1, None, 0, 0)
                    else:
                        return acr_h3__make_h3ctlstep(266, 0, -1, None, 0, 0)
                case AcrH3__H3MaxPushId(_):
                    if (not al_truthy(got)):
                        return acr_h3__make_h3ctlstep(266, 0, -1, None, 0, 0)
                    elif al_truthy(client):
                        return acr_h3__make_h3ctlstep(261, 0, -1, None, 0, 0)
                    else:
                        return acr_h3__make_h3ctlstep(1, nx, -1, None, 0, 0)
                case AcrH3__H3CancelPush(_):
                    if al_truthy(got):
                        return acr_h3__make_h3ctlstep(1, nx, -1, None, 0, 0)
                    else:
                        return acr_h3__make_h3ctlstep(266, 0, -1, None, 0, 0)
                case _:
                    return acr_h3__make_h3ctlstep((261 if al_truthy(got) else 266), 0, -1, None, 0, 0)

# Fold control-next over buf by offset (zero per-frame copies), returning the first H3 error code or 0.
# local
def acr_h3__ctl_check(buf: str, off: int, got: bool, client: bool, last: int) -> int:
    s = acr_h3__control_next(buf, off, got, client, last)
    if al_num_eq(acr_h3__h3ctlstep_code(s), 1):
        return acr_h3__ctl_check(buf, acr_h3__h3ctlstep_next(s), (got if al_truthy(got) else acr_h3__h3ctlstep_settings(s)), client, (acr_h3__h3ctlstep_goaway(s) if (acr_h3__h3ctlstep_goaway(s) >= 0) else last))
    else:
        return acr_h3__h3ctlstep_code(s)

# Test hook: run the control stream rules a server applies to a client's control stream bytes
# (after the stream type); returns the H3 error code the connection would close with, or 0.
def acr_h3__h3_control_check(buf: str) -> int:
    return acr_h3__ctl_check(buf, 0, None, None, -1)

# Test hook: the control stream rules a client applies to a server's control stream bytes.
def acr_h3__h3_control_check_client(buf: str) -> int:
    return acr_h3__ctl_check(buf, 0, None, True, -1)

# H3 error for a new peer unidirectional stream of type ty given the critical types already seen:
# push streams and duplicate control/QPACK streams are H3_STREAM_CREATION_ERROR (259), else 0.
def acr_h3__h3_uni_check(claimed: list[int], ty: int) -> int:
    if al_num_eq(ty, 1):
        return 259
    elif ((al_num_eq(ty, 0) or al_num_eq(ty, 2) or al_num_eq(ty, 3)) and
        (not (member(ty, claimed) is None))):
        return 259
    else:
        return 0

# True while the QUIC connection is still open (a closed or vanished connection ends reads quietly).
# local
# !caps: (!io !actors)
def acr_h3__conn_open(c: q.Quicconn) -> bool:
    st = q.quic_stats(c)
    return (al_bool((not (st is None))) and al_bool((q.quicstats_state(st) < 2)))

# A critical stream ended: close with H3_CLOSED_CRITICAL_STREAM unless the connection is already closing.
# local
# !caps: (!io !actors)
def acr_h3__critical_closed(c: q.Quicconn) -> str:
    if al_truthy(acr_h3__conn_open(c)):
        q.quic_close(c, 260, "critical stream closed")
        return sym("error")
    else:
        return sym("closed")

# Bytes required before the leading control frame in buf can decode: exact header + payload length
# once both QUIC varints arrive, -2 if declared length exceeds ctl-buf-max, or -1 on invalid varint.
# local
def acr_h3__ctl_frame_need(buf: str) -> int:
    n = al_len(buf)
    if al_num_eq(n, 0):
        return 2
    else:
        t1 = q.quic_vlq_decode(buf, 0)
        if (t1 is None):
            ts = al_wrap((1 << ((al_at(buf, 0) >> 6) & 63)))
            if (ts > n):
                return al_wrap((ts + 1))
            else:
                return -1
        else:
            p1 = tail(t1)
            if (p1 >= n):
                return al_wrap((p1 + 1))
            else:
                l1 = q.quic_vlq_decode(buf, p1)
                if (l1 is None):
                    ls = al_wrap((1 << ((al_at(buf, p1) >> 6) & 63)))
                    if (al_wrap((p1 + ls)) > n):
                        return al_wrap((p1 + ls))
                    else:
                        return -1
                else:
                    plen = head(l1)
                    if (plen > acr_h3__ctl_buf_max()):
                        return -2
                    else:
                        return al_wrap((tail(l1) + plen))

# Accumulate trickled control-stream chunks in O(1) per arrival without copying until have >= need,
# then join once and hand the complete frame buffer back to control-loop (prevents O(N^2) buffer copy DoS).
# local
# !caps: (!io !actors)
def acr_h3__control_fill(c: q.Quicconn, sid: int, chunks: list[str], have: int, need: int, got_settings: bool, owner: Pid[AcrH3__H3Ctl], client: bool, last: int) -> str:
    if (have >= need):
        joined = ("" if (chunks is None) else (head(chunks) if (tail(chunks) is None) else bytes_concat(reverse(chunks))))
        need2 = acr_h3__ctl_frame_need(joined)
        if al_num_eq(need2, -2):
            q.quic_close(c, 263, "control stream error")
            return sym("error")
        elif ((need2 < 0) or (have >= need2)):
            return acr_h3__control_loop(c, sid, joined, 0, got_settings, owner, client, last)
        else:
            return acr_h3__control_fill(c, sid, [joined], have, need2, got_settings, owner, client, last)
    else:
        r = q.quic_stream_recv(c, sid, 30000)
        if ((r is None) or al_truthy(tail(r))):
            return acr_h3__critical_closed(c)
        elif al_num_eq(al_len(head(r)), 0):
            return acr_h3__control_fill(c, sid, chunks, have, need, got_settings, owner, client, last)
        else:
            ch = head(r)
            return acr_h3__control_fill(c, sid, cons(ch, chunks), al_wrap((have + al_len(ch))), need, got_settings, owner, client, last)

# Read and act on a peer control stream: SETTINGS first, GOAWAY reported to owner; walks buf by offset
# and accumulates trickled frames in a chunk list (O(N) copies). Violations close with the H3 error;
# stream EOF closes with 260.
# local
# !caps: (!io !actors)
def acr_h3__control_loop(c: q.Quicconn, sid: int, buf: str, off: int, got_settings: bool, owner: Pid[AcrH3__H3Ctl], client: bool, last: int) -> str:
    s = acr_h3__control_next(buf, off, got_settings, client, last)
    code = acr_h3__h3ctlstep_code(s)
    if (code >= 256):
        q.quic_close(c, code, "control stream error")
        return sym("error")
    elif al_num_eq(code, 1):
        if al_truthy(acr_h3__h3ctlstep_settings(s)):
            send(owner, AcrH3__H3PeerSettings(acr_h3__h3ctlstep_qcap(s), acr_h3__h3ctlstep_qblk(s)))
        if (acr_h3__h3ctlstep_goaway(s) >= 0):
            send(owner, AcrH3__H3GoawaySeen(acr_h3__h3ctlstep_goaway(s)))
        return acr_h3__control_loop(c, sid, buf, acr_h3__h3ctlstep_next(s), (got_settings if al_truthy(got_settings) else acr_h3__h3ctlstep_settings(s)), owner, client, (acr_h3__h3ctlstep_goaway(s) if (acr_h3__h3ctlstep_goaway(s) >= 0) else last))
    else:
        rem = (buf if al_num_eq(off, 0) else ("" if (off >= al_len(buf)) else al_sub(buf, off, al_len(buf))))
        rlen = al_len(rem)
        nd0 = acr_h3__ctl_frame_need(rem)
        if al_num_eq(nd0, -2):
            q.quic_close(c, 263, "control stream error")
            return sym("error")
        else:
            need = (nd0 if (nd0 > rlen) else al_wrap((rlen + 1)))
            return acr_h3__control_fill(c, sid, (None if al_num_eq(rlen, 0) else [rem]), rlen, need, got_settings, owner, client, last)

# Discard the rest of an unknown unidirectional stream.
# local
# !caps: (!io !actors)
def acr_h3__drain_loop(c: q.Quicconn, sid: int) -> str:
    r = q.quic_stream_recv(c, sid, 30000)
    if ((r is None) or al_truthy(tail(r))):
        return sym("done")
    else:
        return acr_h3__drain_loop(c, sid)

# Forward QPACK encoder (0x02) or decoder (0x03) stream bytes to owner; closing is H3_CLOSED_CRITICAL_STREAM.
# local
# !caps: (!io !actors)
def acr_h3__qpack_uni_loop(c: q.Quicconn, sid: int, owner: Pid[AcrH3__H3Ctl], is_enc: bool, init: str) -> str:
    if (al_len(init) > 0):
        send(owner, (AcrH3__H3QpackEncBytes(init) if al_truthy(is_enc) else AcrH3__H3QpackDecBytes(init)))
    r = q.quic_stream_recv(c, sid, 30000)
    if ((r is None) or al_truthy(tail(r))):
        return acr_h3__critical_closed(c)
    else:
        return acr_h3__qpack_uni_loop(c, sid, owner, is_enc, head(r))

# Ask the connection owner to register a critical stream type; returns the H3 error code (0 = ok,
# -1 when the owner did not answer).
# local
# !caps: (!io !actors)
def acr_h3__claim_type(owner: Pid[AcrH3__H3Ctl], ty: int) -> int:
    tag = sys_time_ns()
    send(owner, AcrH3__H3Claim(self(), tag, ty))
    __xar_msg = recv_timeout(5000)  # recv-match
    if __xar_msg is None:
        return -1
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrH3__H3Ok(tg, v) if al_num_eq(tg, tag):
                return v

# Peer unidirectional stream: dispatch on the stream type varint (at most 8 bytes; larger types
# are unknown and drained); control and QPACK streams are registered with the owner first.
# local
# !caps: (!io !actors)
def acr_h3__uni_stream(c: q.Quicconn, sid: int, owner: Pid[AcrH3__H3Ctl], buf: str, client: bool) -> str:
    ty = q.quic_vlq_decode(buf, 0)
    if ((ty is None) and (al_len(buf) >= 8)):
        return acr_h3__drain_loop(c, sid)
    elif (ty is None):
        r = q.quic_stream_recv(c, sid, 30000)
        if ((r is None) or (al_truthy(tail(r)) and al_num_eq(al_len(head(r)), 0))):
            return sym("closed")
        else:
            return acr_h3__uni_stream(c, sid, owner, (buf + head(r)), client)
    elif (head(ty) > 3):
        return acr_h3__drain_loop(c, sid)
    else:
        code = acr_h3__claim_type(owner, head(ty))
        rest = al_sub(buf, tail(ty), al_len(buf))
        if (code < 0):
            return sym("closed")
        elif (code > 0):
            q.quic_close(c, code, "unidirectional stream not allowed")
            return sym("error")
        elif al_num_eq(head(ty), 0):
            return acr_h3__control_loop(c, sid, rest, 0, None, owner, client, -1)
        elif al_num_eq(head(ty), 2):
            return acr_h3__qpack_uni_loop(c, sid, owner, True, rest)
        else:
            return acr_h3__qpack_uni_loop(c, sid, owner, None, rest)

# One stream blocked awaiting Required Insert Count <= decoder insert-count.
@dataclass(frozen=True)
class AcrH3__H3QpackBlk:
    reply: Pid[AcrH3__H3Ack]
    tag: int
    sid: int
    blk: str
    ric: int

# Linear chunk-list accumulator for peer QPACK encoder stream bytes: buffers incomplete chunks in O(1)
# per arrival and flattens only once enough bytes arrive to decode or validate the next instruction.
@dataclass(frozen=True)
class AcrH3__H3QpackEncState:
    tbl: qp.Qpacktable
    chunks: list[str]
    bytes: int
    need: int
    err: int

# Per-connection QPACK state owned by server-conn or client-ctl.
@dataclass(frozen=True)
class AcrH3__H3QpackCtx:
    local_cap: int
    local_blk: int
    enc_sid: int
    dec_sid: int
    dec_acked: int
    enc_tbl: qp.Qpacktable
    dec_tbl: qp.Qpacktable
    enc_chunks: list[str]
    enc_bytes: int
    enc_need: int
    dec_buf: str
    blocked: list[AcrH3__H3QpackBlk]

# Build initial QPACK connection context (enc-tbl stays cap=0 until peer SETTINGS advertises > 0).
# local
def acr_h3__h3_qpack_new(local_cap: int, local_blk: int, enc_sid: int, dec_sid: int) -> AcrH3__H3QpackCtx:
    return acr_h3__make_h3qpackctx(
        local_cap,
        local_blk,
        enc_sid,
        dec_sid,
        0,
        qp.qpack_table_new(0, 0),
        qp.qpack_table_new(local_cap, local_blk),
        None,
        0,
        0,
        "",
        None
    )

# Open local QPACK encoder (0x02) and decoder (0x03) uni streams when local-cap > 0; returns (enc . dec).
# local
# !caps: (!io !actors)
def acr_h3__open_qpack_streams(c: q.Quicconn, local_cap: int) -> tuple[int, int]:
    if (local_cap <= 0):
        return cons(-1, -1)
    else:
        es = q.quic_open_stream(c, None)
        ds = q.quic_open_stream(c, None)
        if (es >= 0):
            q.quic_stream_send(c, es, bytes_byte(2), None)
        if (ds >= 0):
            q.quic_stream_send(c, ds, bytes_byte(3), None)
        return cons(es, ds)

# Apply peer's advertised SETTINGS_QPACK_MAX_TABLE_CAPACITY and SETTINGS_QPACK_BLOCKED_STREAMS,
# preserving peer-max-cap separately from active eff-cap for RFC 9204 Section 3.2.3 MaxEntries.
# local
# !caps: (!io !actors)
def acr_h3__h3_qpack_on_settings(c: q.Quicconn, qctx: AcrH3__H3QpackCtx, pcap: int, pblk: int) -> AcrH3__H3QpackCtx:
    lcap = acr_h3__h3qpackctx_local_cap(qctx)
    eff = (0 if ((lcap <= 0) or (pcap <= 0)) else (lcap if (lcap < pcap) else pcap))
    es = acr_h3__h3qpackctx_enc_sid(qctx)
    if ((eff <= 0) or (es < 0)):
        return qctx
    else:
        t1 = qp.qpack_table_new_encoder(pcap, eff, pblk)
        if (t1 is None):
            return qctx
        else:
            q.quic_stream_send(c, es, qp.qpack_enc_set_cap(eff), None)
            return acr_h3__h3qpackctx_with_enc_tbl(qctx, t1)

# Retry blocked QPACK decode waiters after dec-tbl insert-count advances; returns (kept . dec-acked).
# local
# !caps: (!io !actors)
def acr_h3__h3_qpack_unblock(c: q.Quicconn, dec_sid: int, dt: qp.Qpacktable, ws: list[AcrH3__H3QpackBlk], keep: list[AcrH3__H3QpackBlk], dack: int) -> tuple[list[AcrH3__H3QpackBlk], int]:
    if (ws is None):
        return cons(reverse(keep), dack)
    else:
        w = head(ws)
        if (acr_h3__h3qpackblk_ric(w) > qp.qpacktable_insert_count(dt)):
            return acr_h3__h3_qpack_unblock(c, dec_sid, dt, tail(ws), cons(w, keep), dack)
        else:
            r = qp.qpack_decode_section_dyn(dt, acr_h3__h3qpackblk_blk(w))
            if al_num_eq(qp.qpackdecres_status(r), 0):
                ric = qp.qpackdecres_ric(r)
                ndack = (
                    (q.quic_stream_send(c, dec_sid, qp.qpack_enc_section_ack(acr_h3__h3qpackblk_sid(w)), None), (ric if (ric > dack) else dack))[-1]
                    if ((ric > 0) and (dec_sid >= 0))
                    else dack
                )
                send(
                    acr_h3__h3qpackblk_reply(w),
                    AcrH3__H3DecReply(acr_h3__h3qpackblk_tag(w), qp.qpackdecres_fields(r), 0)
                )
                return acr_h3__h3_qpack_unblock(c, dec_sid, dt, tail(ws), keep, ndack)
            else:
                q.quic_close(c, 512, "QPACK decompression failed")
                send(acr_h3__h3qpackblk_reply(w), AcrH3__H3DecReply(acr_h3__h3qpackblk_tag(w), None, 512))
                return acr_h3__h3_qpack_unblock(c, dec_sid, dt, tail(ws), keep, dack)

# Maximum bytes buffered for one incomplete QPACK encoder stream instruction (active cap + header overhead).
# local
def acr_h3__h3_qpack_enc_cap(dt: qp.Qpacktable) -> int:
    return al_wrap((qp.qpacktable_cap(dt) + 32))

# Store residual encoder stream bytes into an H3QpackEncState, computing the next byte target or error 513.
# local
def acr_h3__h3_qpack_enc_store(dt: qp.Qpacktable, rest: str) -> AcrH3__H3QpackEncState:
    rlen = al_len(rest)
    if al_num_eq(rlen, 0):
        return acr_h3__make_h3qpackencstate(dt, None, 0, 0, 0)
    else:
        need = qp.qpack_enc_stream_need(dt, rest)
        if ((need < 0) or (rlen > acr_h3__h3_qpack_enc_cap(dt))):
            return acr_h3__make_h3qpackencstate(dt, None, 0, 0, 513)
        else:
            return acr_h3__make_h3qpackencstate(dt, [rest], rlen, need, 0)

# Advance the encoder stream chunk accumulator by one incoming chunk without quadratic copying.
# local
def acr_h3__h3_qpack_enc_step(st: AcrH3__H3QpackEncState, chunk: str) -> AcrH3__H3QpackEncState:
    clen = al_len(chunk)
    if (acr_h3__h3qpackencstate_err(st) > 0):
        return st
    elif al_num_eq(clen, 0):
        return st
    else:
        dt0 = acr_h3__h3qpackencstate_tbl(st)
        prev = acr_h3__h3qpackencstate_chunks(st)
        chunks1 = cons(chunk, prev)
        nbytes = al_wrap((acr_h3__h3qpackencstate_bytes(st) + clen))
        need = acr_h3__h3qpackencstate_need(st)
        if ((need > 0) and (nbytes < need)):
            if (nbytes > acr_h3__h3_qpack_enc_cap(dt0)):
                return acr_h3__make_h3qpackencstate(dt0, None, 0, 0, 513)
            else:
                return acr_h3__make_h3qpackencstate(dt0, chunks1, nbytes, need, 0)
        else:
            buf = (chunk if (prev is None) else bytes_concat(reverse(chunks1)))
            r = qp.qpack_apply_encoder_stream(dt0, buf)
            if (qp.qpackstreamres_err(r) > 0):
                return acr_h3__make_h3qpackencstate(dt0, None, 0, 0, qp.qpackstreamres_err(r))
            else:
                return acr_h3__h3_qpack_enc_store(qp.qpackstreamres_tbl(r), qp.qpackstreamres_rest(r))

# Fold chunks through h3-qpack-enc-step, returning (err . (insert-count . chunks-consumed)).
# local
def acr_h3__h3_qpack_enc_check_loop(st: AcrH3__H3QpackEncState, chunks: list[str], n: int) -> tuple[int, tuple[int, int]]:
    if (acr_h3__h3qpackencstate_err(st) > 0):
        return cons(
            acr_h3__h3qpackencstate_err(st),
            cons(qp.qpacktable_insert_count(acr_h3__h3qpackencstate_tbl(st)), n)
        )
    elif (chunks is None):
        return cons(0, cons(qp.qpacktable_insert_count(acr_h3__h3qpackencstate_tbl(st)), n))
    else:
        return acr_h3__h3_qpack_enc_check_loop(acr_h3__h3_qpack_enc_step(st, head(chunks)), tail(chunks), al_wrap((n + 1)))

# Test hook: feed peer QPACK encoder stream chunks through the linear accumulator with decoder max-cap;
# returns (err . (insert-count . chunks-consumed)) stopping immediately on error 513.
def acr_h3__h3_qpack_enc_check(max_cap: int, chunks: list[str]) -> tuple[int, tuple[int, int]]:
    return acr_h3__h3_qpack_enc_check_loop(acr_h3__make_h3qpackencstate(qp.qpack_table_new(max_cap, 16), None, 0, 0, 0), chunks, 0)

# Apply incoming peer QPACK encoder stream bytes (0x02), buffering incomplete chunks linearly in a list,
# waking unblocked streams, and emitting Insert Count Increment for inserts not covered by Section Ack.
# local
# !caps: (!io !actors)
def acr_h3__h3_qpack_on_enc(c: q.Quicconn, qctx: AcrH3__H3QpackCtx, chunk: str) -> AcrH3__H3QpackCtx:
    dt0 = acr_h3__h3qpackctx_dec_tbl(qctx)
    st0 = acr_h3__make_h3qpackencstate(
        dt0,
        acr_h3__h3qpackctx_enc_chunks(qctx),
        acr_h3__h3qpackctx_enc_bytes(qctx),
        acr_h3__h3qpackctx_enc_need(qctx),
        0
    )
    st1 = acr_h3__h3_qpack_enc_step(st0, chunk)
    if (acr_h3__h3qpackencstate_err(st1) > 0):
        q.quic_close(c, acr_h3__h3qpackencstate_err(st1), "QPACK encoder stream error")
        return acr_h3__h3qpackctx_with_enc_need(
            acr_h3__h3qpackctx_with_enc_bytes(acr_h3__h3qpackctx_with_enc_chunks(qctx, None), 0),
            0
        )
    else:
        dt2 = acr_h3__h3qpackencstate_tbl(st1)
        ds = acr_h3__h3qpackctx_dec_sid(qctx)
        dack0 = acr_h3__h3qpackctx_dec_acked(qctx)
        nic = qp.qpacktable_insert_count(dt2)
        ub = (
            cons(acr_h3__h3qpackctx_blocked(qctx), dack0)
            if ((acr_h3__h3qpackctx_blocked(qctx) is None) or al_num_eq(nic, qp.qpacktable_insert_count(dt0)))
            else acr_h3__h3_qpack_unblock(c, ds, dt2, acr_h3__h3qpackctx_blocked(qctx), None, dack0)
        )
        rem = head(ub)
        dack1 = tail(ub)
        dack2 = (
            (q.quic_stream_send(c, ds, qp.qpack_enc_ic_inc(al_wrap((nic - dack1))), None), nic)[-1]
            if ((nic > dack1) and (ds >= 0))
            else dack1
        )
        return acr_h3__h3qpackctx_with_dec_acked(
            acr_h3__h3qpackctx_with_blocked(
                acr_h3__h3qpackctx_with_enc_need(
                    acr_h3__h3qpackctx_with_enc_bytes(
                        acr_h3__h3qpackctx_with_enc_chunks(
                            acr_h3__h3qpackctx_with_dec_tbl(qctx, dt2),
                            acr_h3__h3qpackencstate_chunks(st1)
                        ),
                        acr_h3__h3qpackencstate_bytes(st1)
                    ),
                    acr_h3__h3qpackencstate_need(st1)
                ),
                rem
            ),
            dack2
        )

# Apply incoming peer QPACK decoder stream bytes (0x03).
# local
# !caps: (!io !actors)
def acr_h3__h3_qpack_on_dec(c: q.Quicconn, qctx: AcrH3__H3QpackCtx, chunk: str) -> AcrH3__H3QpackCtx:
    buf = (
        chunk
        if al_num_eq(al_len(acr_h3__h3qpackctx_dec_buf(qctx)), 0)
        else (acr_h3__h3qpackctx_dec_buf(qctx) + chunk)
    )
    r = qp.qpack_apply_decoder_stream(acr_h3__h3qpackctx_enc_tbl(qctx), buf)
    if (qp.qpackstreamres_err(r) > 0):
        q.quic_close(c, qp.qpackstreamres_err(r), "QPACK decoder stream error")
        return qctx
    else:
        return acr_h3__h3qpackctx_with_dec_buf(
            acr_h3__h3qpackctx_with_enc_tbl(qctx, qp.qpackstreamres_tbl(r)),
            qp.qpackstreamres_rest(r)
        )

# Partition blocked waiters removing entries for sid; returns (kept . removed-any).
# local
def acr_h3__drop_blocked_sid(ws: list[AcrH3__H3QpackBlk], sid: int, keep: list[AcrH3__H3QpackBlk], hit: bool) -> tuple[list[AcrH3__H3QpackBlk], bool]:
    if (ws is None):
        return cons(reverse(keep), hit)
    elif al_num_eq(acr_h3__h3qpackblk_sid(head(ws)), sid):
        return acr_h3__drop_blocked_sid(tail(ws), sid, keep, True)
    else:
        return acr_h3__drop_blocked_sid(tail(ws), sid, cons(head(ws), keep), hit)

# Release any blocked QPACK decoder entry for stream sid and emit RFC 9204 Section 4.4.2
# Stream Cancellation whenever QPACK dynamic table decoding is active.
# local
# !caps: (!io !actors)
def acr_h3__h3_qpack_cancel_sid(c: q.Quicconn, qctx: AcrH3__H3QpackCtx, sid: int) -> AcrH3__H3QpackCtx:
    ds = acr_h3__h3qpackctx_dec_sid(qctx)
    active = (
        al_bool((sid >= 0)) and
        (al_bool((ds >= 0)) and al_bool((qp.qpacktable_max_cap(acr_h3__h3qpackctx_dec_tbl(qctx)) > 0)))
    )
    r = (
        cons(None, None)
        if (acr_h3__h3qpackctx_blocked(qctx) is None)
        else acr_h3__drop_blocked_sid(acr_h3__h3qpackctx_blocked(qctx), sid, None, None)
    )
    if al_truthy(active):
        q.quic_stream_send(c, ds, qp.qpack_enc_stream_cancel(sid), None)
    if al_truthy(tail(r)):
        return acr_h3__h3qpackctx_with_blocked(qctx, head(r))
    else:
        return qctx

# Encode outbound fields for stream sid via dynamic table, transmitting encoder stream instructions first.
# local
# !caps: (!io !actors)
def acr_h3__h3_qpack_do_enc(c: q.Quicconn, qctx: AcrH3__H3QpackCtx, reply: Pid[AcrH3__H3Ack], tag: int, sid: int, fields: list[tuple[str, str]]) -> AcrH3__H3QpackCtx:
    r = qp.qpack_encode_section_stream(acr_h3__h3qpackctx_enc_tbl(qctx), sid, fields, True)
    insts = qp.qpackencres_enc_insts(r)
    if ((al_len(insts) > 0) and (acr_h3__h3qpackctx_enc_sid(qctx) >= 0)):
        q.quic_stream_send(c, acr_h3__h3qpackctx_enc_sid(qctx), insts, None)
    send(reply, AcrH3__H3EncReply(tag, qp.qpackencres_block(r)))
    return acr_h3__h3qpackctx_with_enc_tbl(qctx, qp.qpackencres_tbl(r))

# Decode an inbound HEADERS block via dynamic table, enforcing 64 KiB blocked cap & SETTINGS_QPACK_BLOCKED_STREAMS.
# local
# !caps: (!io !actors)
def acr_h3__h3_qpack_do_dec(c: q.Quicconn, qctx: AcrH3__H3QpackCtx, reply: Pid[AcrH3__H3Ack], tag: int, sid: int, blk: str) -> AcrH3__H3QpackCtx:
    if (al_len(blk) > 65536):
        q.quic_close(c, 512, "QPACK field section exceeds 64 KiB cap")
        send(reply, AcrH3__H3DecReply(tag, None, 512))
        return qctx
    else:
        r = qp.qpack_decode_section_dyn(acr_h3__h3qpackctx_dec_tbl(qctx), blk)
        if al_num_eq(qp.qpackdecres_status(r), 0):
            ric = qp.qpackdecres_ric(r)
            ds = acr_h3__h3qpackctx_dec_sid(qctx)
            dack = acr_h3__h3qpackctx_dec_acked(qctx)
            ndack = (
                (q.quic_stream_send(c, ds, qp.qpack_enc_section_ack(sid), None), (ric if (ric > dack) else dack))[-1]
                if ((ric > 0) and (ds >= 0))
                else dack
            )
            send(reply, AcrH3__H3DecReply(tag, qp.qpackdecres_fields(r), 0))
            if al_num_eq(ndack, dack):
                return qctx
            else:
                return acr_h3__h3qpackctx_with_dec_acked(qctx, ndack)
        elif al_num_eq(qp.qpackdecres_status(r), 1):
            if (al_len(acr_h3__h3qpackctx_blocked(qctx)) >= acr_h3__h3qpackctx_local_blk(qctx)):
                q.quic_close(c, 512, "QPACK blocked streams exceeded")
                send(reply, AcrH3__H3DecReply(tag, None, 512))
                return qctx
            else:
                return acr_h3__h3qpackctx_with_blocked(
                    qctx,
                    append(
                        acr_h3__h3qpackctx_blocked(qctx),
                        [acr_h3__make_h3qpackblk(reply, tag, sid, blk, qp.qpackdecres_ric(r))]
                    )
                )
        else:
            q.quic_close(c, 512, "QPACK decompression failed")
            send(reply, AcrH3__H3DecReply(tag, None, 512))
            return qctx

# RPC helper: encode fields for stream sid via owner's QPACK encoder stream; returns nil on 5 s timeout.
# local
# !caps: (!io !actors)
def acr_h3__qpack_rpc_enc_opt(owner: Pid[AcrH3__H3Ctl], sid: int, fields: list[tuple[str, str]]) -> str | None:
    tag = sys_time_ns()
    send(owner, AcrH3__H3QpackEncReq(self(), tag, sid, fields))
    __xar_msg = recv_timeout(5000)  # recv-match
    if __xar_msg is None:
        return None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrH3__H3EncReply(tg, blk) if al_num_eq(tg, tag):
                return blk

# RPC helper: encode fields for stream sid via owner's QPACK encoder stream, falling back to static encoding on timeout.
# local
# !caps: (!io !actors)
def acr_h3__qpack_rpc_enc(owner: Pid[AcrH3__H3Ctl], sid: int, fields: list[tuple[str, str]]) -> str:
    blk = acr_h3__qpack_rpc_enc_opt(owner, sid, fields)
    if (blk is None):
        return acr_h3__qpack_encode_field_section(fields)
    else:
        return blk

# RPC helper: decode HEADERS block via owner's QPACK decoder table, canceling blocked slot on timeout. Returns
# (fields . timed-out); waits at most 5 s and uses ceiling ms up to dl (absolute sys-time-ns, 0 for none) so a
# sub-millisecond remaining window never truncates to 0 and deadline aborts are always classified as 'timeout.
# local
# !caps: (!io !actors)
def acr_h3__qpack_rpc_dec(owner: Pid[AcrH3__H3Ctl], sid: int, blk: str, dl: int) -> tuple[list[tuple[str, str]] | None, bool]:
    tag = sys_time_ns()
    rem_ns = (5000000000 if (dl <= 0) else al_wrap((dl - tag)))
    wait = (0 if (rem_ns <= 0) else (5000 if (rem_ns >= 5000000000) else al_wrap((al_wrap((rem_ns + 999999)) // 1000000))))
    if (wait <= 0):
        return cons(None, True)
    else:
        send(owner, AcrH3__H3QpackDecReq(self(), tag, sid, blk))
        __xar_msg = recv_timeout(wait)  # recv-match
        if __xar_msg is None:
            send(owner, AcrH3__H3QpackCancel(sid))
            return cons(None, True)
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH3__H3DecReply(tg, fs, _) if al_num_eq(tg, tag):
                    return cons(fs, None)

# Largest request (frames as received) one stream may buffer before it is refused (16 MiB).
# local
def acr_h3__max_request_bytes() -> int:
    return 16777216

# Default request-body bytes one server connection may buffer across all of its unfinished request
# streams (16 MiB, the acr_h2 per-connection cap; acr-h3-start-opts sets another); without it a single peer
# could pin up to 100 streams x 16 MiB, since QUIC keeps granting credit while each stream's reader consumes.
# local
def acr_h3__conn_body_budget() -> int:
    return 16777216

# Bytes each request stream buffers before charging the connection budget, and the reservation step
# after that, so requests up to 64 KiB never message the connection actor.
# local
def acr_h3__body_quantum() -> int:
    return 65536

# Ask the connection actor to reserve n more buffered request bytes for this stream; nil when the
# connection budget is exhausted or the actor does not answer.
# local
# !caps: (!io !actors)
def acr_h3__reserve(owner: Pid[AcrH3__H3Ctl], n: int) -> bool:
    tag = sys_time_ns()
    send(owner, AcrH3__H3Charge(self(), tag, n))
    __xar_msg = recv_timeout(5000)  # recv-match
    if __xar_msg is None:
        return None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrH3__H3Ok(tg, v) if al_num_eq(tg, tag):
                return al_bool(al_num_eq(v, 1))

# Outcome of reading one request stream: the frames (nil on error, timeout, size limit or refusal),
# the bytes reserved from the connection budget (to release) and whether the budget refused it.
@dataclass(frozen=True)
class AcrH3__H3Body:
    wire: str | None
    held: int
    refused: bool

# Server read-to-fin: past the free first quantum, buffered bytes are reserved from the connection
# budget one quantum at a time, and a refusal stops buffering at once.
# local
# !caps: (!io !actors)
def acr_h3__read_request(c: q.Quicconn, sid: int, owner: Pid[AcrH3__H3Ctl], acc: list[str], total: int, held: int, deadline: int) -> AcrH3__H3Body:
    left = al_wrap((al_wrap((deadline - sys_time_ns())) // 1000000))
    if (left <= 0):
        return acr_h3__make_h3body(None, held, None)
    else:
        r = q.quic_stream_recv(c, sid, (left if (left < 5000) else 5000))
        if (r is None):
            return acr_h3__make_h3body(None, held, None)
        else:
            n = al_wrap((total + al_len(head(r))))
            need = al_wrap((n - al_wrap((acr_h3__body_quantum() + held))))
            grant = (
                0
                if (need <= 0)
                else al_wrap((acr_h3__body_quantum() * al_wrap((al_wrap((need + al_wrap((acr_h3__body_quantum() - 1)))) // acr_h3__body_quantum()))))
            )
            if (n > acr_h3__max_request_bytes()):
                return acr_h3__make_h3body(None, held, None)
            elif ((grant > 0) and (not al_truthy(acr_h3__reserve(owner, grant)))):
                return acr_h3__make_h3body(None, held, True)
            elif al_truthy(tail(r)):
                return acr_h3__make_h3body(
                    (head(r) if (acc is None) else bytes_concat(reverse(cons(head(r), acc)))),
                    al_wrap((held + grant)),
                    None
                )
            else:
                return acr_h3__read_request(c, sid, owner, cons(head(r), acc), n, al_wrap((held + grant)), deadline)

# Discard the rest of a refused request stream until FIN, reset or the deadline: without
# STOP_SENDING the peer keeps sending, and only reading returns that flow-control credit.
# local
# !caps: (!io !actors)
def acr_h3__drain_until(c: q.Quicconn, sid: int, deadline: int) -> str:
    left = al_wrap((al_wrap((deadline - sys_time_ns())) // 1000000))
    if (left <= 0):
        return sym("drained")
    else:
        r = q.quic_stream_recv(c, sid, (left if (left < 5000) else 5000))
        if ((r is None) or al_truthy(tail(r))):
            return sym("drained")
        else:
            return acr_h3__drain_until(c, sid, deadline)

# Parse a stream with optional dynamic QPACK, using the same bounded frame walk in both modes. Dynamic decodes
# (each interim response, the final response and its trailers) share the deadline dl (absolute sys-time-ns, 0 for none).
# local
# !caps: (!io !actors)
def acr_h3__parse_message_opt(wire: str, sid: int, owner: Pid[AcrH3__H3Ctl], response: bool, qpack_on: bool, dl: int) -> AcrH3__H3Parsed:
    if al_truthy(qpack_on):
        return acr_h3__message_loop(wire, 0, acr_h3__ignorable_frame_limit(), 0, response, (lambda blk: acr_h3__qpack_rpc_dec(owner, sid, blk, dl)), None, 0, strbuf_new(0), None)
    else:
        return acr_h3__message_loop(wire, 0, acr_h3__ignorable_frame_limit(), 0, response, acr_h3__decode_static, None, 0, strbuf_new(0), None)

# Stand-in QPACK owner for h3-qpack-parse-probe: answers each decode request with the static decoding after
# delay-ms, and answers H3QpackStats with the number of decode requests it answered, then exits.
# local
# !caps: (!actors)
def acr_h3__probe_owner_loop(delay_ms: int, n: int) -> bool:
    __xar_msg = recv_timeout(30000)  # recv-match
    if __xar_msg is None:
        return True
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrH3__H3QpackDecReq(r, tag, _, blk):
                __xar_msg_2 = recv_timeout(delay_ms)  # recv-match
                if __xar_msg_2 is None:
                    None
                else:
                    pass
                send(r, AcrH3__H3DecReply(tag, acr_h3__qpack_decode_field_section(blk), 0))
                return acr_h3__probe_owner_loop(delay_ms, al_wrap((n + 1)))
            case AcrH3__H3QpackStats(r, tag):
                send(r, AcrH3__H3Pair(tag, n, 0))
                return True
            case AcrH3__H3QpackCancel(_):
                return acr_h3__probe_owner_loop(delay_ms, n)

# Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
# local
# !caps: !actors
def acr_h3____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Clamp a non-negative timeout in ms to [0, 86400000] so ms->ns conversion never overflows 61-bit fixnums.
# local
def acr_h3__h3_clamp_ms(ms: int) -> int:
    if (ms <= 0):
        return 0
    elif (ms > 86400000):
        return 86400000
    else:
        return ms

# Clamp a positive microsecond deadline to [1, 86400000000] so us->ns conversion never overflows 61-bit fixnums.
# local
def acr_h3__h3_clamp_us(us: int) -> int:
    if (us > 86400000000):
        return 86400000000
    else:
        return us

# Test hook: parse a response stream through the dynamic-QPACK decode path against a stand-in owner that answers
# every field section after delay-ms, under a deadline dl-us microseconds from now (0 for none); returns
# (Result H3Response sym . decodes answered), matching finish-response's 'timeout vs 'invalid-response classification.
# !caps: (!io !actors)
def acr_h3__h3_qpack_parse_probe(wire: str, delay_ms: int, dl_us: int) -> tuple[res.Result[AcrH3__H3Response, str], int]:
    owner: Pid[AcrH3__H3Ctl] = spawn((lambda : acr_h3__probe_owner_loop(delay_ms, 0)), None)
    dl = (0 if (dl_us <= 0) else al_wrap((sys_time_ns() + al_wrap((acr_h3__h3_clamp_us(dl_us) * 1000)))))
    parsed = acr_h3__parse_message_opt(wire, 0, owner, True, True, dl)
    code = acr_h3__h3parsed_code(parsed)
    pr = acr_h3__parsed_response(parsed, None)
    res_2 = (res.err(sym("invalid-response")) if (code > 0) else (res.ok(pr) if (not (pr is None)) else (res.err(sym("timeout")) if (code < 0) else res.err(sym("invalid-response")))))
    tag = sys_time_ns()
    send(owner, AcrH3__H3QpackStats(self(), tag))
    return cons(
        res_2,
        (
            lambda __xar_msg:
                (
                    -1
                    if (__xar_msg is None)
                    else (
                        lambda __xar_m:
                            (
                                (lambda tg, n: n)(__xar_m.tag, __xar_m.a)
                                if (isinstance(__xar_m, AcrH3__H3Pair) and (lambda tg, n: al_num_eq(tg, tag))(__xar_m.tag, __xar_m.a))
                                else None
                            )
                    )(__xar_msg[1])
                )
        )(recv_timeout(30000))
    )

# Serve one HTTP/3 request stream: consume pre-delivered bytes (or read within the connection budget),
# release any reservation, run the handler and write the response with FIN asynchronously.
# Skips the deadline clock read on the fast path where the complete request arrived in init.
# local
# !caps: (!io !actors !e)
def acr_h3__request_actor(c: q.Quicconn, sid: int, owner: Pid[AcrH3__H3Ctl], handler: Callable[[AcrH3__H3Request], AcrH3__H3Response], qpack_on: bool, init: str, init_fin: bool) -> bool:
    ilen = al_len(init)
    fast = (al_bool((ilen <= acr_h3__body_quantum())) if al_truthy(init_fin) else None)
    deadline = (0 if al_truthy(fast) else al_wrap((sys_time_ns() + 30000000000)))
    rd = (acr_h3__make_h3body(init, 0, None) if al_truthy(fast) else ((
        lambda need:
            (
                lambda grant:
                    (acr_h3__make_h3body(None, 0, None) if (ilen > acr_h3__max_request_bytes()) else (acr_h3__make_h3body(None, 0, True) if ((grant > 0) and (not al_truthy(acr_h3__reserve(owner, grant)))) else (acr_h3__make_h3body(init, grant, None) if al_truthy(init_fin) else acr_h3__read_request(c, sid, owner, [init], ilen, grant, deadline))))
            )((
                    0
                    if (need <= 0)
                    else al_wrap((acr_h3__body_quantum() * al_wrap((al_wrap((need + al_wrap((acr_h3__body_quantum() - 1)))) // acr_h3__body_quantum()))))
                ))
    )(al_wrap((ilen - acr_h3__body_quantum()))) if (ilen > 0) else acr_h3__read_request(c, sid, owner, None, 0, 0, deadline)))
    wire = acr_h3__h3body_wire(rd)
    parsed = (
        acr_h3__make_h3parsed(0, None, -1, "")
        if (wire is None)
        else acr_h3__parse_message_opt(wire, sid, owner, None, qpack_on, deadline)
    )
    code = acr_h3__h3parsed_code(parsed)
    req = acr_h3__parsed_request(parsed)
    _rel = (
        send(owner, AcrH3__H3Charge(self(), 0, al_wrap((0 - acr_h3__h3body_held(rd)))))
        if (acr_h3__h3body_held(rd) > 0)
        else None
    )
    if (code > 0):
        q.quic_close(c, code, "frame not allowed on request stream")
        return None
    elif (req is None):
        if al_truthy(qpack_on):
            send(owner, AcrH3__H3QpackCancel(sid))
        q.quic_stream_reset(c, sid, (263 if al_truthy(acr_h3__h3body_refused(rd)) else 270))
        if (wire is None):
            acr_h3__drain_until(c, sid, (al_wrap((sys_time_ns() + 30000000000)) if al_num_eq(deadline, 0) else deadline))
        return None
    else:
        resp = handler(req)
        head_2 = al_equal(acr_h3__h3request_method(req), "HEAD")
        enc_blk = (
            acr_h3__qpack_rpc_enc_opt(owner, sid, acr_h3__response_fields(resp, head_2))
            if al_truthy(qpack_on)
            else None
        )
        enc_ok = (al_bool((not al_truthy(qpack_on))) or al_bool((not (enc_blk is None))))
        out = (
            acr_h3__response_wire_blk(resp, head_2, (
                acr_h3__qpack_encode_field_section(acr_h3__response_fields(resp, head_2))
                if (enc_blk is None)
                else enc_blk
            ))
            if al_truthy(qpack_on)
            else acr_h3__response_wire(resp, head_2)
        )
        q.quic_stream_send_async(c, sid, out, True)
        return (
            (
                (al_bool((acr_h3__h3response_status(resp) < 500)) and al_bool((al_len(out) <= 16384)))
                if al_truthy(enc_ok)
                else None
            )
            if al_truthy(fast)
            else None
        )

# Wait for the connection actor's pool verdict after H3WkDone, draining any stray messages left
# behind by the handler or late RPC replies so the next request sees a clean mailbox.
# local
# !caps: (!io !actors)
def acr_h3__worker_verdict(owner: Pid[AcrH3__H3Ctl], deadline_ns: int, rem_ms: int) -> bool:
    if (rem_ms <= 0):
        return None
    else:
        __xar_msg = recv_timeout(rem_ms)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH3__H3WkPooled():
                    return True
                case AcrH3__H3WkStop():
                    return None
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, owner)):
                    return None
                case _:
                    return acr_h3__worker_verdict(owner, deadline_ns, al_wrap((al_wrap((deadline_ns - sys_time_ns())) // 1000000)))

# Pooled per-connection HTTP/3 request worker: serves small requests repeatedly without per-stream spawn/monitor.
# Waits for the owner's pool verdict after each reusable request to drain stray mailbox messages before reuse.
# local
# !caps: (!io !actors !e)
def acr_h3__request_worker_loop(c: q.Quicconn, owner: Pid[AcrH3__H3Ctl], handler: Callable[[AcrH3__H3Request], AcrH3__H3Response]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrH3__H3WkRun(sid, qon, init, fin):
            reuse = acr_h3__request_actor(c, sid, owner, handler, qon, init, fin)
            me: Pid[AcrH3__H3WkCmd] = self()
            send(owner, AcrH3__H3WkDone(me, sid, reuse))
            if (al_truthy(reuse) and
                al_truthy(acr_h3__worker_verdict(owner, al_wrap((sys_time_ns() + 10000000000)), 10000))):
                return acr_h3__request_worker_loop(c, owner, handler)
            else:
                return sym("retired")
        case AcrH3__H3WkStop():
            return sym("stopped")
        case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, owner)):
            return sym("orphaned")
        case _:
            return acr_h3__request_worker_loop(c, owner, handler)

# Send H3WkStop to every idle worker in ws.
# local
# !caps: !actors
def acr_h3__stop_idle_workers(ws: list[Pid[AcrH3__H3WkCmd]]) -> bool:
    if (ws is None):
        return True
    else:
        send(head(ws), AcrH3__H3WkStop())
        return acr_h3__stop_idle_workers(tail(ws))

# Remove worker p from an idle worker list.
# local
def acr_h3__drop_idle_worker(ws: list[Pid[AcrH3__H3WkCmd]], p: Pid[AcrH3__H3WkCmd], acc: list[Pid[AcrH3__H3WkCmd]]) -> list[Pid[AcrH3__H3WkCmd]]:
    if (ws is None):
        return reverse(acc)
    elif al_equal(head(ws), p):
        return acr_h3__drop_idle_worker(tail(ws), p, acc)
    else:
        return acr_h3__drop_idle_worker(tail(ws), p, cons(head(ws), acc))

# Per-connection request-body accounting: the byte cap, the bytes currently reserved and each request
# actor's share (released when its body is complete or the actor exits).
@dataclass(frozen=True)
class AcrH3__H3Budget:
    cap: int
    held: int
    charged: dict[Pid[AcrH3__H3Ack], int]

# Apply one H3Charge of n bytes from requester r (n <= 0 releases at most what r holds): returns
# (reply . budget), reply 1 when granted and 0 when the cap would be exceeded.
# local
def acr_h3__budget_step(b: AcrH3__H3Budget, r: Pid[AcrH3__H3Ack], n: int) -> tuple[int, AcrH3__H3Budget]:
    charged = acr_h3__h3budget_charged(b)
    held = acr_h3__h3budget_held(b)
    cap = acr_h3__h3budget_cap(b)
    have = al_map_get_or(charged, r, 0)
    d = ((n if ((held <= cap) and (n <= al_wrap((cap - held)))) else 0) if (n > 0) else (al_wrap((0 - have)) if (n < al_wrap((0 - have))) else n))
    left = al_wrap((have + d))
    return cons(
        (1 if ((n <= 0) or (d > 0)) else 0),
        acr_h3__make_h3budget(
            cap,
            al_wrap((held + d)),
            (map_put(charged, r, left) if (left > 0) else (map_del(charged, r) if (r in charged) else charged))
        )
    )

# Release whatever an exited request actor p still held.
# local
def acr_h3__budget_drop(b: AcrH3__H3Budget, p: Pid[AcrH3__H3Ack]) -> AcrH3__H3Budget:
    charged = acr_h3__h3budget_charged(b)
    if (p in charged):
        return acr_h3__make_h3budget(
            acr_h3__h3budget_cap(b),
            al_wrap((acr_h3__h3budget_held(b) - charged.get(p))),
            map_del(charged, p)
        )
    else:
        return b

# Remove one entry from a request tracking map if present.
# local
def acr_h3__untrack(active: dict[Pid[AcrH3__H3WkCmd], int], p: Pid[AcrH3__H3WkCmd]) -> dict[Pid[AcrH3__H3WkCmd], int]:
    if (p in active):
        return map_del(active, p)
    else:
        return active

# Wait for in-flight requests to finish (bounded), then close with H3_NO_ERROR. Budget requests keep
# being answered so uploads already in flight can complete during the drain.
# local
# !caps: (!io !actors)
def acr_h3__conn_drain(c: q.Quicconn, active: dict[Pid[AcrH3__H3WkCmd], int], deadline: int, bud: AcrH3__H3Budget) -> bool:
    if (al_num_eq(al_len(map_keys(active)), 0) or (sys_time_ns() >= deadline)):
        return q.quic_close(c, 256, "server shutdown")
    else:
        __xar_msg = recv_timeout(50)  # recv-match
        if __xar_msg is None:
            return acr_h3__conn_drain(c, active, deadline, bud)
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH3__H3WkDone(w, _, reuse):
                    if al_truthy(reuse):
                        send(w, AcrH3__H3WkStop())
                    return acr_h3__conn_drain(c, acr_h3__untrack(active, w), deadline, bud)
                case [_xa_m0, p, _] if _xa_m0 == sym("down"):
                    return acr_h3__conn_drain(c, acr_h3__untrack(active, p), deadline, acr_h3__budget_drop(bud, p))
                case AcrH3__H3Charge(reply, rtag, n):
                    r = acr_h3__budget_step(bud, reply, n)
                    if (n > 0):
                        send(reply, AcrH3__H3Ok(rtag, head(r)))
                    return acr_h3__conn_drain(c, active, deadline, tail(r))

# Per-connection server actor: control stream, pooled request worker dispatch, critical unidirectional stream
# registration, QPACK dynamic table encoder/decoder streams, request-body budget, and graceful GOAWAY.
# local
# !caps: (!io !actors !e)
def acr_h3__server_conn(c: q.Quicconn, handler: Callable[[AcrH3__H3Request], AcrH3__H3Response], ctl_sid: int, tag: int, active: dict[Pid[AcrH3__H3WkCmd], int], idle: list[Pid[AcrH3__H3WkCmd]], max_bidi: int, claimed: list[int], bud: AcrH3__H3Budget, qctx: AcrH3__H3QpackCtx) -> str:
    __xar_msg = recv_timeout(60000)  # recv-match
    if __xar_msg is None:
        return acr_h3__server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, qctx)
    else:
        __xar_m = __xar_msg[1]
        if (False and al_num_eq(tg, tag)):
            if (sid >= 0):
                me = self()
                ntag = al_wrap((tag + 1))
                _acc = q.quic_accept_stream_data_async(c, ntag, 1000)
                if al_num_eq((sid & 2), 2):
                    up = spawn((lambda : acr_h3__uni_stream(c, sid, me, "", None)), None)
                    monitor(up)
                    return acr_h3__server_conn(c, handler, ctl_sid, ntag, active, idle, max_bidi, claimed, bud, qctx)
                else:
                    qon = al_bool((acr_h3__h3qpackctx_local_cap(qctx) > 0))
                    have_idle = al_bool((not (idle is None)))
                    w: Pid[AcrH3__H3WkCmd] = (
                        head(idle)
                        if al_truthy(have_idle)
                        else (
                            lambda nw:
                                (monitor(nw), nw)[-1]
                        )(spawn((lambda : (monitor(me), acr_h3__request_worker_loop(c, me, handler))[-1]), None))
                    )
                    idle1 = (tail(idle) if al_truthy(have_idle) else idle)
                    send(w, AcrH3__H3WkRun(sid, qon, init, fin))
                    return acr_h3__server_conn(c, handler, ctl_sid, ntag, map_put(active, w, sid), idle1, (sid if (sid > max_bidi) else max_bidi), claimed, bud, qctx)
            else:
                if (not al_truthy(acr_h3__conn_open(c))):
                    acr_h3__stop_idle_workers(idle)
                    return sym("closed")
                else:
                    ntag = al_wrap((tag + 1))
                    q.quic_accept_stream_data_async(c, ntag, 1000)
                    return acr_h3__server_conn(c, handler, ctl_sid, ntag, active, idle, max_bidi, claimed, bud, qctx)
        elif isinstance(__xar_m, AcrH3__H3WkDone):
            w = __xar_m.w
            sid = __xar_m.sid
            reuse = __xar_m.reuse
            qctx2 = (
                qctx
                if (acr_h3__h3qpackctx_blocked(qctx) is None)
                else (
                    lambda r:
                        (acr_h3__h3_qpack_cancel_sid(c, qctx, sid) if al_truthy(tail(r)) else qctx)
                )(acr_h3__drop_blocked_sid(acr_h3__h3qpackctx_blocked(qctx), sid, None, None))
            )
            pool_ok = (al_bool((al_len(idle) < 32)) if al_truthy(reuse) else None)
            idle1 = (cons(w, idle) if al_truthy(pool_ok) else idle)
            if al_truthy(reuse):
                send(w, (AcrH3__H3WkPooled() if al_truthy(pool_ok) else AcrH3__H3WkStop()))
            return acr_h3__server_conn(c, handler, ctl_sid, tag, acr_h3__untrack(active, w), idle1, max_bidi, claimed, bud, qctx2)
        elif isinstance(__xar_m, AcrH3__H3Claim):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            ty = __xar_m.ty
            code = acr_h3__h3_uni_check(claimed, ty)
            send(reply, AcrH3__H3Ok(rtag, code))
            return acr_h3__server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, (cons(ty, claimed) if al_num_eq(code, 0) else claimed), bud, qctx)
        elif isinstance(__xar_m, AcrH3__H3PeerSettings):
            pcap = __xar_m.qcap
            pblk = __xar_m.qblocked
            return acr_h3__server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, acr_h3__h3_qpack_on_settings(c, qctx, pcap, pblk))
        elif isinstance(__xar_m, AcrH3__H3QpackEncBytes):
            chunk = __xar_m.data
            return acr_h3__server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, acr_h3__h3_qpack_on_enc(c, qctx, chunk))
        elif isinstance(__xar_m, AcrH3__H3QpackDecBytes):
            chunk = __xar_m.data
            return acr_h3__server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, acr_h3__h3_qpack_on_dec(c, qctx, chunk))
        elif isinstance(__xar_m, AcrH3__H3QpackEncReq):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            sid = __xar_m.sid
            fields = __xar_m.fields
            return acr_h3__server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, acr_h3__h3_qpack_do_enc(c, qctx, reply, rtag, sid, fields))
        elif isinstance(__xar_m, AcrH3__H3QpackDecReq):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            sid = __xar_m.sid
            blk = __xar_m.blk
            return acr_h3__server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, acr_h3__h3_qpack_do_dec(c, qctx, reply, rtag, sid, blk))
        elif isinstance(__xar_m, AcrH3__H3QpackCancel):
            sid = __xar_m.sid
            return acr_h3__server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, acr_h3__h3_qpack_cancel_sid(c, qctx, sid))
        elif isinstance(__xar_m, AcrH3__H3Charge):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            n = __xar_m.n
            r = acr_h3__budget_step(bud, reply, n)
            if (n > 0):
                send(reply, AcrH3__H3Ok(rtag, head(r)))
            return acr_h3__server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, tail(r), qctx)
        elif (is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))):
            p = head(tail(__xar_m))
            reason = head(tail(tail(__xar_m)))
            qctx2 = (
                (
                    lambda asid:
                        ((q.quic_stream_reset(c, asid, 258), acr_h3__h3_qpack_cancel_sid(c, qctx, asid))[-1] if (not al_eq(reason, sym("normal"))) else (qctx if (acr_h3__h3qpackctx_blocked(qctx) is None) else (
                            lambda r:
                                (acr_h3__h3_qpack_cancel_sid(c, qctx, asid) if al_truthy(tail(r)) else qctx)
                        )(acr_h3__drop_blocked_sid(acr_h3__h3qpackctx_blocked(qctx), asid, None, None))))
                )(active.get(p))
                if (p in active)
                else qctx
            )
            return acr_h3__server_conn(c, handler, ctl_sid, tag, acr_h3__untrack(active, p), acr_h3__drop_idle_worker(idle, p, None), max_bidi, claimed, acr_h3__budget_drop(bud, p), qctx2)
        elif isinstance(__xar_m, AcrH3__H3Stop):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            goaway = (0 if (max_bidi < 0) else (qw.vlq_ceiling() if (max_bidi > al_wrap((qw.vlq_ceiling() - 4))) else al_wrap((max_bidi + 4))))
            acr_h3__stop_idle_workers(idle)
            q.quic_stream_send(c, ctl_sid, acr_h3__h3_encode_frame(AcrH3__H3Goaway(goaway)), None)
            acr_h3__conn_drain(c, active, al_wrap((sys_time_ns() + 5000000000)), bud)
            send(reply, AcrH3__H3Ok(rtag, goaway))
            return sym("stopped")
        elif isinstance(__xar_m, AcrH3__H3StopDeadline):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            dl_ns = __xar_m.dl_ns
            goaway = (0 if (max_bidi < 0) else (qw.vlq_ceiling() if (max_bidi > al_wrap((qw.vlq_ceiling() - 4))) else al_wrap((max_bidi + 4))))
            rem = al_wrap((dl_ns - net.acr_monotonic_ns()))
            span = (0 if (rem <= 0) else (rem if (rem < 5000000000) else 5000000000))
            acr_h3__stop_idle_workers(idle)
            q.quic_stream_send(c, ctl_sid, acr_h3__h3_encode_frame(AcrH3__H3Goaway(goaway)), None)
            acr_h3__conn_drain(c, active, al_wrap((sys_time_ns() + span)), bud)
            send(reply, AcrH3__H3Ok(rtag, goaway))
            return sym("stopped")
        elif isinstance(__xar_m, AcrH3__H3GoawaySeen):
            return acr_h3__server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, qctx)
        else:
            return None

# Per-connection actor entry: open the control stream (and QPACK uni streams if enabled), then serve.
# local
# !caps: (!io !actors !e)
def acr_h3__server_conn_start(c: q.Quicconn, handler: Callable[[AcrH3__H3Request], AcrH3__H3Response], cap: int, qcap: int, qblk: int) -> str:
    ctl = q.quic_open_stream(c, None)
    tag = 1
    if (ctl < 0):
        q.quic_close(c, 259, "cannot open control stream")
        return sym("error")
    else:
        qs = acr_h3__open_qpack_streams(c, qcap)
        q.quic_stream_send(c, ctl, acr_h3__control_preface(qcap, qblk), None)
        q.quic_accept_stream_data_async(c, tag, 1000)
        return acr_h3__server_conn(c, handler, ctl, tag, {}, None, -1, None, acr_h3__make_h3budget(cap, 0, {}), acr_h3__h3_qpack_new(qcap, qblk, head(qs), tail(qs)))

# Ask every connection actor to shut down gracefully, all at once.
# local
# !caps: !actors
def acr_h3__send_stops(ps: list[Pid[AcrH3__H3Ctl]], tag: int) -> bool:
    if (ps is None):
        return True
    else:
        send(head(ps), AcrH3__H3Stop(self(), tag))
        return acr_h3__send_stops(tail(ps), tag)

# Ask every connection actor to shut down within dl-ns, all at once.
# local
# !caps: !actors
def acr_h3__send_stops_dl(ps: list[Pid[AcrH3__H3Ctl]], tag: int, dl_ns: int) -> bool:
    if (ps is None):
        return True
    else:
        send(head(ps), AcrH3__H3StopDeadline(self(), tag, dl_ns))
        return acr_h3__send_stops_dl(tail(ps), tag, dl_ns)

# Run live acr_quic's 60 s quic-listener-close inside a spawned bounded-wait helper clipped to dl-ns.
# Kills the wait helper on timeout and returns nil so callers report ShutdownDeadlineExpired.
# local
# !caps: (!io !actors)
def acr_h3__close_quic_listener_bounded(l: q.Quiclistener, dl_ns: int) -> bool:
    tag = net.acr_monotonic_ns()
    me: Pid[AcrH3__H3Ack] = self()
    helper = spawn(
        (lambda : (
            lambda ok:
                (send(me, AcrH3__H3Ok(tag, (1 if al_truthy(ok) else 0))), ok)[-1]
        )(q.quic_listener_close(l))),
        None
    )
    rem_ms = al_wrap((al_wrap((dl_ns - net.acr_monotonic_ns())) // 1000000))
    wait_ms = (rem_ms if (rem_ms > 0) else 0)
    __xar_msg = recv_timeout(wait_ms)  # recv-match
    if __xar_msg is None:
        sup.exit_actor(helper, sym("kill"))
        return None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrH3__H3Ok(tg, v) if al_num_eq(tg, tag):
                return al_bool(al_num_eq(v, 1))

# Wait (bounded by deadline) until every connection actor acknowledged or exited.
# local
# !caps: (!io !actors)
def acr_h3__await_stops(ps: list[Pid[AcrH3__H3Ctl]], tag: int, deadline: int) -> bool:
    left = al_wrap((al_wrap((deadline - sys_time_ns())) // 1000000))
    if ((ps is None) or (left <= 0)):
        return al_bool((ps is None))
    else:
        __xar_msg = recv_timeout(left)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case [_xa_m0, p, _] if _xa_m0 == sym("down"):
                    return acr_h3__await_stops(acr_h3__remove_pid(ps, p, None), tag, deadline)
                case AcrH3__H3Ok(tg, _) if al_num_eq(tg, tag):
                    return acr_h3__await_stops(ps, tag, deadline)

# Force-kill surviving H3 connection actors after deadline expiry so none are orphaned.
# local
# !caps: !actors
def acr_h3__kill_h3_conns(ps: list[Pid[AcrH3__H3Ctl]]) -> bool:
    if (ps is None):
        return None
    else:
        sup.exit_actor(head(ps), sym("kill"))
        return acr_h3__kill_h3_conns(tail(ps))

# Wait (bounded by deadline) until every connection actor exits; kills survivors on expiry.
# local
# !caps: (!io !actors)
def acr_h3__await_stops_kill(ps: list[Pid[AcrH3__H3Ctl]], tag: int, deadline: int) -> bool:
    left = al_wrap((al_wrap((deadline - sys_time_ns())) // 1000000))
    if (ps is None):
        return True
    elif (left <= 0):
        return acr_h3__kill_h3_conns(ps)
    else:
        __xar_msg = recv_timeout(left)  # recv-match
        if __xar_msg is None:
            return acr_h3__kill_h3_conns(ps)
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case [_xa_m0, p, _] if _xa_m0 == sym("down"):
                    return acr_h3__await_stops_kill(acr_h3__remove_pid(ps, p, None), tag, deadline)
                case AcrH3__H3Ok(tg, _) if al_num_eq(tg, tag):
                    return acr_h3__await_stops_kill(ps, tag, deadline)

# Remove a pid from a list.
# local
def acr_h3__remove_pid(ps: list[Pid[AcrH3__H3Ctl]], p: Pid[AcrH3__H3Ctl], acc: list[Pid[AcrH3__H3Ctl]]) -> list[Pid[AcrH3__H3Ctl]]:
    if (ps is None):
        return reverse(acc)
    elif al_equal(head(ps), p):
        return acr_h3__remove_pid(tail(ps), p, acc)
    else:
        return acr_h3__remove_pid(tail(ps), p, cons(head(ps), acc))

# Acceptor actor: accept QUIC connections and spawn a server actor for each until stopped.
# local
# !caps: (!io !actors !e)
def acr_h3__acceptor(l: q.Quiclistener, handler: Callable[[AcrH3__H3Request], AcrH3__H3Response], tag: int, conns: list[Pid[AcrH3__H3Ctl]], cap: int, qcap: int, qblk: int) -> str:
    __xar_msg = recv_timeout(60000)  # recv-match
    if __xar_msg is None:
        return acr_h3__acceptor(l, handler, tag, conns, cap, qcap, qblk)
    else:
        __xar_m = __xar_msg[1]
        if (False and al_num_eq(tg, tag)):
            ntag = sys_time_ns()
            q.quic_accept_async(l, ntag, 1000)
            if al_truthy(pidp(p)):
                qc = q.make_quicconn(p, None)
                cp = spawn((lambda : acr_h3__server_conn_start(qc, handler, cap, qcap, qblk)), None)
                monitor(cp)
                return acr_h3__acceptor(l, handler, ntag, cons(cp, conns), cap, qcap, qblk)
            else:
                return acr_h3__acceptor(l, handler, ntag, conns, cap, qcap, qblk)
        elif (is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))):
            p = head(tail(__xar_m))
            return acr_h3__acceptor(l, handler, tag, acr_h3__remove_pid(conns, p, None), cap, qcap, qblk)
        elif isinstance(__xar_m, AcrH3__H3Stop):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            tag2 = sys_time_ns()
            acr_h3__send_stops(conns, tag2)
            acr_h3__await_stops(conns, tag2, al_wrap((sys_time_ns() + 20000000000)))
            q.quic_listener_close(l)
            send(reply, AcrH3__H3Ok(rtag, al_len(conns)))
            return sym("stopped")
        elif isinstance(__xar_m, AcrH3__H3StopDeadline):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            dl_ns = __xar_m.dl_ns
            tag2 = sys_time_ns()
            rem = al_wrap((dl_ns - net.acr_monotonic_ns()))
            cdl = al_wrap((sys_time_ns() + (rem if (rem > 0) else 0)))
            acr_h3__send_stops_dl(conns, tag2, dl_ns)
            conns_ok = acr_h3__await_stops_kill(conns, tag2, cdl)
            q_ok = acr_h3__close_quic_listener_bounded(l, dl_ns)
            send(reply, AcrH3__H3Ok(rtag, (1 if (al_truthy(conns_ok) and al_truthy(q_ok)) else 0)))
            return sym("stopped")
        else:
            return None

# Start an HTTP/3 server with explicit request-body budget and RFC 9204 QPACK dynamic table limits.
# !caps: (!io !actors !fs-ro !e)
def acr_h3__acr_h3_start_qpack(host: str, port: int, cfg: q.Quicconfig, handler: Callable[[AcrH3__H3Request], AcrH3__H3Response], max_buffered: int, qpack_cap: int, qpack_blocked: int) -> AcrH3__H3Server | None:
    l = q.quic_listen(host, port, cfg)
    cap = (0 if (max_buffered < 0) else max_buffered)
    qc = (0 if (qpack_cap < 0) else (65536 if (qpack_cap > 65536) else qpack_cap))
    qb = (0 if (qpack_blocked < 0) else (1024 if (qpack_blocked > 1024) else qpack_blocked))
    if (l is None):
        return None
    else:
        p = spawn(
            (lambda : (
                lambda tag:
                    (q.quic_accept_async(l, tag, 1000), acr_h3__acceptor(l, handler, tag, None, cap, qc, qb))[-1]
            )(sys_time_ns())),
            None
        )
        return acr_h3__make_h3server(l, p, q.quic_listener_port(l))

# Start an HTTP/3 server on host:port with max-buffered request-body budget and static QPACK (cap=0).
# !caps: (!io !actors !fs-ro !e)
def acr_h3__acr_h3_start_opts(host: str, port: int, cfg: q.Quicconfig, handler: Callable[[AcrH3__H3Request], AcrH3__H3Response], max_buffered: int) -> AcrH3__H3Server | None:
    return acr_h3__acr_h3_start_qpack(host, port, cfg, handler, max_buffered, 0, 0)

# Start an HTTP/3 server with the default 16 MiB per-connection request-body budget.
# !caps: (!io !actors !fs-ro !e)
def acr_h3__acr_h3_start(host: str, port: int, cfg: q.Quicconfig, handler: Callable[[AcrH3__H3Request], AcrH3__H3Response]) -> AcrH3__H3Server | None:
    return acr_h3__acr_h3_start_opts(host, port, cfg, handler, acr_h3__conn_body_budget())

# Bound UDP port of a server.
def acr_h3__acr_h3_port(s: AcrH3__H3Server) -> int:
    return acr_h3__h3server_port(s)

# Gracefully stop: GOAWAY on every connection, drain in-flight requests, CONNECTION_CLOSE
# with H3_NO_ERROR, then close the listener. Fast-fails if the acceptor is already gone and
# consumes its DOWN notice so zero stale mail leaks.
# !caps: (!io !actors)
def acr_h3__acr_h3_stop(s: AcrH3__H3Server) -> bool:
    ap = acr_h3__h3server_pid(s)
    if (not al_truthy(acr_h3____acr_rt_pid_alive(ap))):
        return None
    else:
        tag = sys_time_ns()
        monitor(ap)
        send(ap, AcrH3__H3Stop(self(), tag))
        __xar_msg = recv_timeout(30000)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH3__H3Ok(tg, _) if al_num_eq(tg, tag):
                    __xar_msg_2 = recv_timeout(2000)  # recv-match
                    if __xar_msg_2 is None:
                        None
                    else:
                        __xar_m_2 = __xar_msg_2[1]
                        match __xar_m_2:
                            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, ap)):
                                True
                    return True
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, ap)):
                    return None

# Bounded deadline stop: bounds connection drain and quic-listener-close to monotonic dl-ns
# with a 250 ms inner margin so the acceptor completes force-kill cleanup before the caller times out.
# !caps: (!io !actors)
def acr_h3__acr_h3_stop_deadline(s: AcrH3__H3Server, dl_ns: int) -> bool:
    ap = acr_h3__h3server_pid(s)
    if (not al_truthy(acr_h3____acr_rt_pid_alive(ap))):
        return None
    else:
        now = net.acr_monotonic_ns()
        inner0 = al_wrap((dl_ns - 250000000))
        inner_dl = (inner0 if (inner0 > now) else now)
        tag = now
        me: Pid[AcrH3__H3Ack] = self()
        rem_ms = al_wrap((al_wrap((dl_ns - now)) // 1000000))
        wait_ms = (rem_ms if (rem_ms > 0) else 0)
        monitor(ap)
        send(ap, AcrH3__H3StopDeadline(me, tag, inner_dl))
        __xar_msg = recv_timeout(wait_ms)  # recv-match
        if __xar_msg is None:
            sup.exit_actor(ap, sym("kill"))
            __xar_msg_2 = recv_timeout(500)  # recv-match
            if __xar_msg_2 is None:
                None
            else:
                __xar_m = __xar_msg_2[1]
                match __xar_m:
                    case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, ap)):
                        True
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH3__H3Ok(tg, v) if al_num_eq(tg, tag):
                    __xar_msg_2 = recv_timeout(2000)  # recv-match
                    if __xar_msg_2 is None:
                        None
                    else:
                        __xar_m_2 = __xar_msg_2[1]
                        match __xar_m_2:
                            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, ap)):
                                True
                    return al_bool(al_num_eq(v, 1))
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, ap)):
                    return None

# Client helper actor: read server unidirectional streams, enforce critical stream uniqueness,
# drive RFC 9204 QPACK dynamic table streams, and track GOAWAY until the QUIC connection closes.
# local
# !caps: (!io !actors)
def acr_h3__client_ctl(c: q.Quicconn, tag: int, goaway: int, claimed: list[int], qctx: AcrH3__H3QpackCtx) -> str:
    __xar_msg = recv_timeout(60000)  # recv-match
    if __xar_msg is None:
        if al_truthy(acr_h3__conn_open(c)):
            return acr_h3__client_ctl(c, tag, goaway, claimed, qctx)
        else:
            return acr_h3__client_ctl_closed(goaway)
    else:
        __xar_m = __xar_msg[1]
        if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and
            (lambda p: al_equal(p, q.quicconn_pid(c)))(head(tail(__xar_m)))):
            p = head(tail(__xar_m))
            return acr_h3__client_ctl_closed(goaway)
        elif (False and al_num_eq(tg, tag)):
            if ((sid < 0) and (not al_truthy(acr_h3__conn_open(c)))):
                return acr_h3__client_ctl_closed(goaway)
            elif ((sid >= 0) and al_num_eq((sid & 2), 0)):
                q.quic_close(c, 259, "server-initiated bidirectional stream")
                return acr_h3__client_ctl_closed(goaway)
            else:
                ntag = sys_time_ns()
                me = self()
                if (sid >= 0):
                    spawn((lambda : acr_h3__uni_stream(c, sid, me, "", True)), None)
                q.quic_accept_stream_async(c, ntag, 1000)
                return acr_h3__client_ctl(c, ntag, goaway, claimed, qctx)
        elif isinstance(__xar_m, AcrH3__H3Claim):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            ty = __xar_m.ty
            code = acr_h3__h3_uni_check(claimed, ty)
            send(reply, AcrH3__H3Ok(rtag, code))
            return acr_h3__client_ctl(c, tag, goaway, (cons(ty, claimed) if al_num_eq(code, 0) else claimed), qctx)
        elif isinstance(__xar_m, AcrH3__H3PeerSettings):
            pcap = __xar_m.qcap
            pblk = __xar_m.qblocked
            return acr_h3__client_ctl(c, tag, goaway, claimed, acr_h3__h3_qpack_on_settings(c, qctx, pcap, pblk))
        elif isinstance(__xar_m, AcrH3__H3QpackEncBytes):
            chunk = __xar_m.data
            return acr_h3__client_ctl(c, tag, goaway, claimed, acr_h3__h3_qpack_on_enc(c, qctx, chunk))
        elif isinstance(__xar_m, AcrH3__H3QpackDecBytes):
            chunk = __xar_m.data
            return acr_h3__client_ctl(c, tag, goaway, claimed, acr_h3__h3_qpack_on_dec(c, qctx, chunk))
        elif isinstance(__xar_m, AcrH3__H3QpackEncReq):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            sid = __xar_m.sid
            fields = __xar_m.fields
            return acr_h3__client_ctl(c, tag, goaway, claimed, acr_h3__h3_qpack_do_enc(c, qctx, reply, rtag, sid, fields))
        elif isinstance(__xar_m, AcrH3__H3QpackDecReq):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            sid = __xar_m.sid
            blk = __xar_m.blk
            return acr_h3__client_ctl(c, tag, goaway, claimed, acr_h3__h3_qpack_do_dec(c, qctx, reply, rtag, sid, blk))
        elif isinstance(__xar_m, AcrH3__H3QpackCancel):
            sid = __xar_m.sid
            return acr_h3__client_ctl(c, tag, goaway, claimed, acr_h3__h3_qpack_cancel_sid(c, qctx, sid))
        elif isinstance(__xar_m, AcrH3__H3QpackStats):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            send(
                reply,
                AcrH3__H3Pair(
                    rtag,
                    qp.qpacktable_insert_count(acr_h3__h3qpackctx_enc_tbl(qctx)),
                    qp.qpacktable_insert_count(acr_h3__h3qpackctx_dec_tbl(qctx))
                )
            )
            return acr_h3__client_ctl(c, tag, goaway, claimed, qctx)
        elif isinstance(__xar_m, AcrH3__H3GoawaySeen):
            id = __xar_m.id
            if ((goaway >= 0) and (id > goaway)):
                q.quic_close(c, 264, "GOAWAY id increased")
                return acr_h3__client_ctl(c, tag, goaway, claimed, qctx)
            else:
                q.quic_set_goaway(c, id)
                return acr_h3__client_ctl(c, tag, id, claimed, qctx)
        elif isinstance(__xar_m, AcrH3__H3Query):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            send(reply, AcrH3__H3Ok(rtag, goaway))
            return acr_h3__client_ctl(c, tag, goaway, claimed, qctx)
        elif isinstance(__xar_m, AcrH3__H3Polling):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            send(reply, AcrH3__H3Ok(rtag, 1))
            return acr_h3__client_ctl(c, tag, goaway, claimed, qctx)
        elif isinstance(__xar_m, AcrH3__H3Stop):
            reply = __xar_m.reply
            rtag = __xar_m.tag
            send(reply, AcrH3__H3Ok(rtag, goaway))
            return sym("stopped")
        else:
            return None

# Client helper after the QUIC connection closed: answer queries without polling the connection.
# local
# !caps: !actors
def acr_h3__client_ctl_closed(goaway: int) -> str:
    __xar_msg = recv_timeout(60000)  # recv-match
    if __xar_msg is None:
        return sym("closed")
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrH3__H3GoawaySeen(id):
                return acr_h3__client_ctl_closed((id if (goaway < 0) else goaway))
            case AcrH3__H3Claim(reply, rtag, _):
                send(reply, AcrH3__H3Ok(rtag, 0))
                return acr_h3__client_ctl_closed(goaway)
            case AcrH3__H3Query(reply, rtag):
                send(reply, AcrH3__H3Ok(rtag, goaway))
                return acr_h3__client_ctl_closed(goaway)
            case AcrH3__H3Polling(reply, rtag):
                send(reply, AcrH3__H3Ok(rtag, 0))
                return acr_h3__client_ctl_closed(goaway)
            case AcrH3__H3QpackStats(reply, rtag):
                send(reply, AcrH3__H3Pair(rtag, 0, 0))
                return acr_h3__client_ctl_closed(goaway)
            case AcrH3__H3QpackDecReq(reply, rtag, _, _):
                send(reply, AcrH3__H3DecReply(rtag, None, 512))
                return acr_h3__client_ctl_closed(goaway)
            case AcrH3__H3QpackEncReq(reply, rtag, _, fields):
                send(reply, AcrH3__H3EncReply(rtag, acr_h3__qpack_encode_field_section(fields)))
                return acr_h3__client_ctl_closed(goaway)
            case AcrH3__H3QpackCancel(_):
                return acr_h3__client_ctl_closed(goaway)
            case AcrH3__H3Stop(reply, rtag):
                send(reply, AcrH3__H3Ok(rtag, goaway))
                return sym("closed")

# Connect to an HTTP/3 server with explicit RFC 9204 QPACK dynamic table capacity and blocked-stream cap.
# !caps: (!io !actors !fs-ro)
def acr_h3__acr_h3_connect_qpack(host: str, port: int, cfg: q.Quicconfig, tmo: int, qpack_cap: int, qpack_blocked: int) -> AcrH3__H3Client | None:
    c = q.quic_connect(host, port, cfg, tmo)
    qc = (0 if (qpack_cap < 0) else (65536 if (qpack_cap > 65536) else qpack_cap))
    qb = (0 if (qpack_blocked < 0) else (1024 if (qpack_blocked > 1024) else qpack_blocked))
    if (c is None):
        return None
    else:
        ctl = q.quic_open_stream(c, None)
        if ((ctl < 0) or
            (not al_truthy(q.quic_stream_send(c, ctl, acr_h3__control_preface(qc, qb), None)))):
            q.quic_close(c, 258, "control stream")
            return None
        else:
            qs = acr_h3__open_qpack_streams(c, qc)
            qctx = acr_h3__h3_qpack_new(qc, qb, head(qs), tail(qs))
            p = spawn(
                (lambda : (
                    lambda tag:
                        (monitor(q.quicconn_pid(c)), q.quic_accept_stream_async(c, tag, 1000), acr_h3__client_ctl(c, tag, -1, None, qctx))[-1]
                )(sys_time_ns())),
                None
            )
            return acr_h3__make_h3client(c, ctl, p, host, al_bool((qc > 0)))

# Connect to an HTTP/3 server with static QPACK (SETTINGS_QPACK_MAX_TABLE_CAPACITY = 0).
# !caps: (!io !actors !fs-ro)
def acr_h3__acr_h3_connect(host: str, port: int, cfg: q.Quicconfig, tmo: int) -> AcrH3__H3Client | None:
    return acr_h3__acr_h3_connect_qpack(host, port, cfg, tmo, 0, 0)

# Return a copy of cl sending explicit RFC 9114 :authority (e.g. "host:port") on requests.
def acr_h3__acr_h3_client_with_authority(cl: AcrH3__H3Client, authority: str) -> AcrH3__H3Client:
    return acr_h3__h3client_with_host(cl, authority)

# Wait up to rem-ms for H3Pair(tag) from ctl, fast-failing if ctl exits (zero leaked monitors).
# local
# !caps: !actors
def acr_h3__h3_await_pair(ctl: Pid[AcrH3__H3Ctl], tag: int, slice: int, rem: int) -> tuple[int, int]:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = (
        lambda __xar_msg:
            (
                cons(None, cons(0, 0))
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda tg, a, b: cons(True, cons(a, b)))(__xar_m.tag, __xar_m.a, __xar_m.b)
                            if (isinstance(__xar_m, AcrH3__H3Pair) and (lambda tg, a, b: al_num_eq(tg, tag))(__xar_m.tag, __xar_m.a, __xar_m.b))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if al_truthy(head(got)):
        return tail(got)
    elif (al_wrap((rem - w)) <= 0):
        return cons(0, 0)
    elif al_truthy(acr_h3____acr_rt_pid_alive(ctl)):
        return acr_h3__h3_await_pair(ctl, tag, (al_wrap((slice * 2)) if (slice < 250) else 500), al_wrap((rem - w)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return cons(0, 0)
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH3__H3Pair(tg, a, b) if al_num_eq(tg, tag):
                    return cons(a, b)

# Wait up to rem-ms for H3Ok(tag) from ctl, fast-failing if ctl exits (zero leaked monitors).
# local
# !caps: !actors
def acr_h3__h3_await_ok(ctl: Pid[AcrH3__H3Ctl], tag: int, slice: int, rem: int) -> int:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = (
        lambda __xar_msg:
            (
                cons(None, -1)
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda tg, v: cons(True, v))(__xar_m.tag, __xar_m.v)
                            if (isinstance(__xar_m, AcrH3__H3Ok) and (lambda tg, v: al_num_eq(tg, tag))(__xar_m.tag, __xar_m.v))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if al_truthy(head(got)):
        return tail(got)
    elif (al_wrap((rem - w)) <= 0):
        return -1
    elif al_truthy(acr_h3____acr_rt_pid_alive(ctl)):
        return acr_h3__h3_await_ok(ctl, tag, (al_wrap((slice * 2)) if (slice < 250) else 500), al_wrap((rem - w)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return -1
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH3__H3Ok(tg, v) if al_num_eq(tg, tag):
                    return v

# Return (encoder-insert-count . decoder-insert-count) for an HTTP/3 client connection (fast-fails if closed).
# !caps: (!io !actors)
def acr_h3__acr_h3_qpack_stats(cl: AcrH3__H3Client) -> tuple[int, int]:
    ctl = acr_h3__h3client_ctl(cl)
    if (not al_truthy(acr_h3____acr_rt_pid_alive(ctl))):
        return cons(0, 0)
    else:
        tag = sys_time_ns()
        send(ctl, AcrH3__H3QpackStats(self(), tag))
        return acr_h3__h3_await_pair(ctl, tag, 25, 5000)

# GOAWAY stream id received from the server, or -1 when none arrived yet or the client is closed.
# !caps: (!io !actors)
def acr_h3__acr_h3_goaway(cl: AcrH3__H3Client) -> int:
    ctl = acr_h3__h3client_ctl(cl)
    if (not al_truthy(acr_h3____acr_rt_pid_alive(ctl))):
        return -1
    else:
        tag = sys_time_ns()
        send(ctl, AcrH3__H3Query(self(), tag))
        return acr_h3__h3_await_ok(ctl, tag, 25, 5000)

# Diagnostic hook: 1 while the client helper still polls the QUIC connection for peer streams, 0
# once it noticed the connection is gone, -1 when the helper does not answer or is closed.
# !caps: (!io !actors)
def acr_h3__acr_h3_client_polling(cl: AcrH3__H3Client) -> int:
    ctl = acr_h3__h3client_ctl(cl)
    if (not al_truthy(acr_h3____acr_rt_pid_alive(ctl))):
        return -1
    else:
        tag = sys_time_ns()
        send(ctl, AcrH3__H3Polling(self(), tag))
        return acr_h3__h3_await_ok(ctl, tag, 25, 5000)

# Send one request on a new bidirectional stream (single-RPC quic-stream-rpc when static, or explicit
# stream open + stream-scoped QPACK dynamic encoding when QPACK is enabled) and wait up to tmo ms.
# !caps: (!io !actors)
def acr_h3__acr_h3_request(cl: AcrH3__H3Client, method: str, path: str, headers: list[tuple[str, str]], body: str, tmo: int) -> AcrH3__H3Response | None:
    return acr_h3__acr_h3_request_cap(cl, method, path, headers, body, tmo, -1)

# As acr-h3-request, but with max-bytes >= 0 a response whose DATA payload exceeds max-bytes is refused while
# it streams in: only its stream is cancelled (H3_REQUEST_CANCELLED) and nil is returned, so the shared QUIC
# connection keeps serving concurrent and later requests. A timed-out request is cancelled the same way.
# !caps: (!io !actors)
def acr_h3__acr_h3_request_cap(cl: AcrH3__H3Client, method: str, path: str, headers: list[tuple[str, str]], body: str, tmo: int, max_bytes: int) -> AcrH3__H3Response | None:
    __xar_m = acr_h3__acr_h3_request_cap_result(cl, method, path, headers, body, tmo, max_bytes)
    if False:
        return r
    elif False:
        return None
    else:
        return None

# Capped request with a diagnostic result. 'frame-budget means too many empty DATA or extension frames;
# 'too-large, 'timeout, 'transport and 'invalid-response distinguish other known failures.
# !caps: (!io !actors)
def acr_h3__acr_h3_request_cap_result(cl: AcrH3__H3Client, method: str, path: str, headers: list[tuple[str, str]], body: str, tmo: int, max_bytes: int) -> res.Result[AcrH3__H3Response, str]:
    c = acr_h3__h3client_conn(cl)
    qon = acr_h3__h3client_qpack(cl)
    base = [
        cons(":method", method),
        cons(":scheme", "https"),
        cons(":authority", acr_h3__h3client_host(cl)),
        cons(":path", path)
    ]
    tail_2 = ([cons("content-length", str(al_len(body)))] if (al_len(body) > 0) else None)
    fields = (
        (base if (tail_2 is None) else append(base, tail_2))
        if (headers is None)
        else append(base, acr_h3__user_headers(acr_h3__lower_headers(headers, None), None), tail_2)
    )
    tmo_c = acr_h3__h3_clamp_ms(tmo)
    deadline = al_wrap((sys_time_ns() + al_wrap((tmo_c * 1000000))))
    sc0 = acr_h3__make_h3scan(-1, 0, 0, "", acr_h3__ignorable_frame_limit(), 0, 0)
    if (not al_truthy(qon)):
        wire = acr_h3__h3_encode_frames(cons(
            AcrH3__H3Headers(acr_h3__qpack_encode_field_section(fields)),
            acr_h3__data_frames(body, 0, None)
        ))
        r0 = q.quic_stream_rpc(c, wire, tmo_c)
        if (r0 is None):
            return res.err(sym("transport"))
        else:
            sid = head(r0)
            first = head(tail(r0))
            return acr_h3__finish_response(cl, sid, acr_h3__read_response(c, sid, [first], al_len(first), acr_h3__scan_chunk(sc0, first, 0), tail(tail(r0)), max_bytes, deadline), al_equal(method, "HEAD"), deadline)
    elif (acr_h3__acr_h3_goaway(cl) >= 0):
        return res.err(sym("transport"))
    else:
        sid = q.quic_open_stream(c, True)
        if (sid < 0):
            return res.err(sym("transport"))
        else:
            hblk = acr_h3__qpack_rpc_enc(acr_h3__h3client_ctl(cl), sid, fields)
            wire = acr_h3__h3_encode_frames(cons(AcrH3__H3Headers(hblk), acr_h3__data_frames(body, 0, None)))
            _s = q.quic_stream_send_async(c, sid, wire, True)
            return acr_h3__finish_response(cl, sid, acr_h3__read_response(c, sid, [""], 0, sc0, None, max_bytes, deadline), al_equal(method, "HEAD"), deadline)

# Parse the response or return a stream-local error. Only framing violations close the connection. Dynamic-QPACK
# decodes share the request deadline, and a parse cut short by it reports 'timeout.
# local
# !caps: (!io !actors)
def acr_h3__finish_response(cl: AcrH3__H3Client, sid: int, rr: tuple[str, str], head_2: bool, deadline: int) -> res.Result[AcrH3__H3Response, str]:
    c = acr_h3__h3client_conn(cl)
    qon = acr_h3__h3client_qpack(cl)
    tag = rr[0]
    parsed = (
        acr_h3__parse_message_opt(rr[1], sid, acr_h3__h3client_ctl(cl), True, qon, deadline)
        if al_eq(tag, sym("ok"))
        else acr_h3__make_h3parsed(0, None, -1, "")
    )
    code = acr_h3__h3parsed_code(parsed)
    pr = acr_h3__parsed_response(parsed, head_2)
    if (code > 0):
        q.quic_close(c, code, "frame not allowed on request stream")
        return res.err(sym("invalid-response"))
    elif (not (pr is None)):
        return res.ok(pr)
    else:
        if al_truthy(qon):
            send(acr_h3__h3client_ctl(cl), AcrH3__H3QpackCancel(sid))
        if al_eq(tag, sym("frame-budget")):
            acr_h3__cancel_stream(c, sid, 263)
        elif (al_eq(tag, sym("too-large")) or al_eq(tag, sym("timeout"))):
            acr_h3__cancel_stream(c, sid, 268)
        else:
            None
        return res.err((tag if (not al_eq(tag, sym("ok"))) else (sym("timeout") if (code < 0) else sym("invalid-response"))))

# Close the client: GOAWAY on the control stream, stop the helper (consuming its DOWN), then close QUIC.
# !caps: (!io !actors)
def acr_h3__acr_h3_close(cl: AcrH3__H3Client) -> bool:
    c = acr_h3__h3client_conn(cl)
    ctl = acr_h3__h3client_ctl(cl)
    if al_truthy(acr_h3____acr_rt_pid_alive(ctl)):
        tag = sys_time_ns()
        q.quic_stream_send(
            c,
            acr_h3__h3client_ctl_sid(cl),
            acr_h3__h3_encode_frame(AcrH3__H3Goaway(0)),
            None
        )
        monitor(ctl)
        send(ctl, AcrH3__H3Stop(self(), tag))
        __xar_msg = recv_timeout(2000)  # recv-match
        if __xar_msg is None:
            None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrH3__H3Ok(tg, _) if al_num_eq(tg, tag):
                    __xar_msg_2 = recv_timeout(2000)  # recv-match
                    if __xar_msg_2 is None:
                        None
                    else:
                        __xar_m_2 = __xar_msg_2[1]
                        match __xar_m_2:
                            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, ctl)):
                                True
                    True
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, ctl)):
                    True
    return q.quic_close(c, 256, "client done")

