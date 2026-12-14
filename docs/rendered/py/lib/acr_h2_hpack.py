# [Alien pure view (python) | 75 fns, 8 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_h2_hpack

# export: h2frame, make-h2frame, h2frame-ftype, h2frame-flags, h2frame-stream-id, h2frame-payload, hpintok, hpinterr, hpackctx, hpdecok, hpdecerr, h2settingsvals, make-h2settingsvals, h2settingsvals-ok, h2settingsvals-err-code, h2settingsvals-hdr-tbl, h2settingsvals-init-win, h2settingsvals-max-frame, h2settingsvals-max-streams, h2settingsvals-min-hdr-tbl, h2settingsvals-peak-init-win, acr-h2-preface, read-u24-be, read-u32-be, read-u31-be, parse-dec, fx-min, fx-max, acr-h2-encode-frame, validate-h2-frame, acr-h2-frame-settings, acr-h2-frame-settings-ack, acr-h2-frame-ping, acr-h2-frame-goaway, acr-h2-frame-rst-stream, acr-h2-frame-window-update, strip-data-padding, strip-headers-envelope, parse-settings-loop, parse-settings-for-role, acr-h2-hpack-int-encode, hpack-int-decode, acr-h2-huffman-encode, acr-h2-huffman-decode, acr-h2-hpack-new, acr-h2-hpack-set-max-size, acr-h2-hpack-set-proto-max, acr-h2-hpack-encode, acr-h2-max-header-list, hpack-decode-block, acr-h2-default-max-body, acr-h2-max-conn-buffer, acr-h2-max-pending-ctl, acr-h2-max-ctl-frames, acr-h2-reader-window, hpackctx-entries, hpackctx-size, hpackctx-max-size, hpintres, hpackstrres, hpdecres, h2hufftable, hufftrieacc

# Decoded RFC 9113 HTTP/2 frame header and payload bytes.
@dataclass(frozen=True)
class AcrH2Hpack__H2Frame:
    ftype: int
    flags: int
    stream_id: int
    payload: str

# Internal result of decoding an HPACK prefix-coded integer (mirrors HpackIntRes).
@dataclass(frozen=True)
class AcrH2Hpack__HpIntOk:
    val: int
    next_pos: int

@dataclass(frozen=True)
class AcrH2Hpack__HpIntErr:
    detail: str

AcrH2Hpack__HpIntRes = AcrH2Hpack__HpIntOk | AcrH2Hpack__HpIntErr

# Result of decoding an HPACK string literal (value and next byte offset).
@dataclass(frozen=True)
class AcrH2Hpack__HpackStrOk:
    val: str
    next_pos: int

@dataclass(frozen=True)
class AcrH2Hpack__HpackStrErr:
    detail: str

AcrH2Hpack__HpackStrRes = AcrH2Hpack__HpackStrOk | AcrH2Hpack__HpackStrErr

# RFC 7541 HPACK dynamic table state stored as an O(1)-indexed sequence map [tail..head) (head - 1 is newest).
@dataclass(frozen=True)
class AcrH2Hpack__HpackCtx:
    table: dict[int, tuple[str, str]]
    tail: int
    head: int
    size: int
    max_size: int
    proto_max_size: int
    huff: AcrH2Hpack__H2HuffTable
    pending_upd: int
    static_names: dict[str, int]

# Internal result of decoding an HPACK header block (mirrors HpackDecodeRes).
@dataclass(frozen=True)
class AcrH2Hpack__HpDecOk:
    headers: list[tuple[str, str]]
    ctx: AcrH2Hpack__HpackCtx

@dataclass(frozen=True)
class AcrH2Hpack__HpDecErr:
    detail: str

AcrH2Hpack__HpDecRes = AcrH2Hpack__HpDecOk | AcrH2Hpack__HpDecErr

# Parsed SETTINGS frame values threaded across updates, tracking minimum HEADER_TABLE_SIZE and
# peak INITIAL_WINDOW_SIZE across duplicate entries in one frame (RFC 9113 Section 6.5.3).
@dataclass(frozen=True)
class AcrH2Hpack__H2SettingsVals:
    ok: bool
    err_code: int
    hdr_tbl: int
    init_win: int
    max_frame: int
    max_streams: int
    min_hdr_tbl: int
    peak_init_win: int

# Precomputed RFC 7541 Appendix B Huffman encode/decode tables.
@dataclass(frozen=True)
class AcrH2Hpack__H2HuffTable:
    codes: list[int]
    lens: list[int]
    trie_left: list[int]
    trie_right: list[int]
    trie_sym: list[int]

# State threaded while inserting symbols into the Huffman binary decode trie.
@dataclass(frozen=True)
class AcrH2Hpack__HuffTrieAcc:
    left: list[int]
    right: list[int]
    syms: list[int]
    alloc: int

# Return the 24-byte RFC 9113 client connection preface.
def acr_h2_hpack__acr_h2_preface() -> str:
    return "PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n"

# Encode an unsigned 16-bit integer as 2 big-endian bytes.
# local
def acr_h2_hpack__u16_be(v: int) -> str:
    return bytes_concat([bytes_byte(((v >> 8) & 255)), bytes_byte((v & 255))])

# Reverse an unsigned 32-bit word for network-order reads and writes.
# local
def acr_h2_hpack__swap_u32(v: int) -> int:
    return (al_wrap(((v & 255) << 24)) | (al_wrap(((v & 65280) << 8)) | (((v >> 8) & 65280) | ((v >> 24) & 255))))

# Encode an unsigned 32-bit integer as 4 big-endian bytes.
# local
def acr_h2_hpack__u32_be(v: int) -> str:
    return bytes_u32(acr_h2_hpack__swap_u32(v))

# Read an unsigned 16-bit big-endian integer from s at offset off.
# local
def acr_h2_hpack__read_u16_be(s: str, off: int) -> int:
    return (al_wrap((al_at(s, off) << 8)) | al_at(s, al_wrap((off + 1))))

# Read an unsigned 24-bit big-endian integer from s at offset off.
def acr_h2_hpack__read_u24_be(s: str, off: int) -> int:
    return (al_wrap((al_at(s, off) << 16)) | (al_wrap((al_at(s, al_wrap((off + 1))) << 8)) | al_at(s, al_wrap((off + 2)))))

# Read an unsigned 32-bit big-endian integer from s at offset off.
def acr_h2_hpack__read_u32_be(s: str, off: int) -> int:
    return acr_h2_hpack__swap_u32(bytes_u32_at(s, off))

# Read a 31-bit big-endian integer (masking the reserved MSB) from s at offset off.
def acr_h2_hpack__read_u31_be(s: str, off: int) -> int:
    return (acr_h2_hpack__read_u32_be(s, off) & 2147483647)

# Parse a non-negative ASCII decimal integer string, returning -1 on invalid input.
# local
def acr_h2_hpack__parse_dec_loop(s: str, i: int, n: int, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c < 48) or (c > 57)):
            return -1
        else:
            return acr_h2_hpack__parse_dec_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))

# Parse a non-empty ASCII decimal string into an integer, or -1 if malformed.
def acr_h2_hpack__parse_dec(s: str) -> int:
    n = al_len(s)
    if ((n <= 0) or (n > 12)):
        return -1
    else:
        return acr_h2_hpack__parse_dec_loop(s, 0, n, 0)

# Return the smaller of two fixnums.
def acr_h2_hpack__fx_min(a: int, b: int) -> int:
    if (a < b):
        return a
    else:
        return b

# Return the larger of two fixnums.
def acr_h2_hpack__fx_max(a: int, b: int) -> int:
    if (a > b):
        return a
    else:
        return b

# Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID).
def acr_h2_hpack__acr_h2_encode_frame(ftype: int, flags: int, stream_id: int, payload: str) -> str:
    plen = al_len(payload)
    sid = (stream_id & 2147483647)
    return (acr_h2_hpack__u32_be((al_wrap(((plen & 16777215) << 8)) | (ftype & 255))) + bytes_byte((flags & 255)) + acr_h2_hpack__u32_be(sid) + payload)

# Validate padding length inside a PADDED DATA or HEADERS payload, returning t if valid.
# local
def acr_h2_hpack__validate_padded_payload(ftype: int, flags: int, payload: str) -> bool:
    plen = al_len(payload)
    is_padded = al_bool((not al_num_eq((flags & 8), 0)))
    is_prio = (al_bool(al_num_eq(ftype, 1)) and al_bool((not al_num_eq((flags & 32), 0))))
    prio_bytes = (5 if al_truthy(is_prio) else 0)
    if (not al_truthy(is_padded)):
        return al_bool((plen >= prio_bytes))
    elif (plen < al_wrap((1 + prio_bytes))):
        return None
    else:
        pad_len = al_at(payload, 0)
        return al_bool((al_wrap((1 + al_wrap((prio_bytes + pad_len)))) <= plen))

# Validate RFC 9113 stream ID, length, and flag constraints for one decoded frame.
def acr_h2_hpack__validate_h2_frame(frame: AcrH2Hpack__H2Frame) -> tuple[int, str] | None:
    ftype = acr_h2_hpack__h2frame_ftype(frame)
    flags = acr_h2_hpack__h2frame_flags(frame)
    sid = acr_h2_hpack__h2frame_stream_id(frame)
    payload = acr_h2_hpack__h2frame_payload(frame)
    plen = al_len(acr_h2_hpack__h2frame_payload(frame))
    if al_num_eq(ftype, 0):
        if al_num_eq(sid, 0):
            return cons(1, "DATA frame on stream 0")
        elif (not al_truthy(acr_h2_hpack__validate_padded_payload(0, flags, payload))):
            return cons(1, "DATA pad length exceeds payload")
        else:
            return None
    elif al_num_eq(ftype, 1):
        if al_num_eq(sid, 0):
            return cons(1, "HEADERS frame on stream 0")
        elif (not al_truthy(acr_h2_hpack__validate_padded_payload(1, flags, payload))):
            return cons(1, "HEADERS pad/priority exceeds payload")
        elif ((not al_num_eq((flags & 32), 0)) and
            al_num_eq(acr_h2_hpack__read_u31_be(payload, (1 if (not al_num_eq((flags & 8), 0)) else 0)), sid)):
            return cons(1, "HEADERS stream cannot depend on itself")
        else:
            return None
    elif al_num_eq(ftype, 2):
        if al_num_eq(sid, 0):
            return cons(1, "PRIORITY frame on stream 0")
        elif (not al_num_eq(plen, 5)):
            return cons(6, "PRIORITY frame length must be 5")
        elif al_num_eq(acr_h2_hpack__read_u31_be(payload, 0), sid):
            return cons(1, "PRIORITY stream cannot depend on itself")
        else:
            return None
    elif al_num_eq(ftype, 3):
        if al_num_eq(sid, 0):
            return cons(1, "RST_STREAM frame on stream 0")
        elif (not al_num_eq(plen, 4)):
            return cons(6, "RST_STREAM frame length must be 4")
        else:
            return None
    elif al_num_eq(ftype, 4):
        ack = al_bool((not al_num_eq((flags & 1), 0)))
        if (not al_num_eq(sid, 0)):
            return cons(1, "SETTINGS frame on non-zero stream")
        elif (al_truthy(ack) and (not al_num_eq(plen, 0))):
            return cons(6, "SETTINGS ACK must have zero length")
        elif (not al_num_eq((plen % 6), 0)):
            return cons(6, "SETTINGS length must be a multiple of 6")
        else:
            return None
    elif al_num_eq(ftype, 5):
        padded = al_bool((not al_num_eq((flags & 8), 0)))
        hdr = (5 if al_truthy(padded) else 4)
        if al_num_eq(sid, 0):
            return cons(1, "PUSH_PROMISE frame on stream 0")
        elif (plen < hdr):
            return cons(6, "PUSH_PROMISE frame too short")
        elif (al_truthy(padded) and (al_wrap((hdr + al_at(payload, 0))) > plen)):
            return cons(1, "PUSH_PROMISE padding exceeds payload")
        elif al_num_eq(acr_h2_hpack__read_u31_be(payload, (1 if al_truthy(padded) else 0)), 0):
            return cons(1, "PUSH_PROMISE promised stream ID is 0")
        else:
            return None
    elif al_num_eq(ftype, 6):
        if (not al_num_eq(sid, 0)):
            return cons(1, "PING frame on non-zero stream")
        elif (not al_num_eq(plen, 8)):
            return cons(6, "PING frame length must be 8")
        else:
            return None
    elif al_num_eq(ftype, 7):
        if (not al_num_eq(sid, 0)):
            return cons(1, "GOAWAY frame on non-zero stream")
        elif (plen < 8):
            return cons(6, "GOAWAY frame length must be >= 8")
        else:
            return None
    elif al_num_eq(ftype, 8):
        if (not al_num_eq(plen, 4)):
            return cons(6, "WINDOW_UPDATE frame length must be 4")
        elif al_num_eq(acr_h2_hpack__read_u31_be(payload, 0), 0):
            return cons(1, "WINDOW_UPDATE increment must be > 0")
        else:
            return None
    elif al_num_eq(ftype, 9):
        if al_num_eq(sid, 0):
            return cons(1, "CONTINUATION frame on stream 0")
        else:
            return None
    else:
        return None

# Encode a list of (id . value) settings pairs into a SETTINGS frame payload.
# local
def acr_h2_hpack__encode_settings_loop(pairs: list[tuple[int, int]], acc: list[str]) -> str:
    if (pairs is None):
        return bytes_concat(reverse(acc))
    else:
        p = head(pairs)
        chunk = (acr_h2_hpack__u16_be(head(p)) + acr_h2_hpack__u32_be(tail(p)))
        return acr_h2_hpack__encode_settings_loop(tail(pairs), cons(chunk, acc))

# Build a SETTINGS frame from a list of (setting-id . value) pairs.
def acr_h2_hpack__acr_h2_frame_settings(pairs: list[tuple[int, int]]) -> str:
    return acr_h2_hpack__acr_h2_encode_frame(4, 0, 0, acr_h2_hpack__encode_settings_loop(pairs, None))

# Build an empty SETTINGS ACK frame.
def acr_h2_hpack__acr_h2_frame_settings_ack() -> str:
    return acr_h2_hpack__acr_h2_encode_frame(4, 1, 0, "")

# Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload.
def acr_h2_hpack__acr_h2_frame_ping(opaque8: str, ack: bool) -> str:
    n = al_len(opaque8)
    p8 = (opaque8 if al_num_eq(n, 8) else (al_sub(opaque8, 0, 8) if (n > 8) else (opaque8 + al_sub((bytes_u32(0) + bytes_u32(0)), 0, al_wrap((8 - n))))))
    return acr_h2_hpack__acr_h2_encode_frame(6, (1 if al_truthy(ack) else 0), 0, p8)

# Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes.
def acr_h2_hpack__acr_h2_frame_goaway(last_sid: int, err_code: int, debug: str) -> str:
    payload = (acr_h2_hpack__u32_be((last_sid & 2147483647)) + acr_h2_hpack__u32_be(err_code) + debug)
    return acr_h2_hpack__acr_h2_encode_frame(7, 0, 0, payload)

# Build a RST_STREAM frame for stream-id with a 32-bit error code.
def acr_h2_hpack__acr_h2_frame_rst_stream(sid: int, err_code: int) -> str:
    return acr_h2_hpack__acr_h2_encode_frame(3, 0, sid, acr_h2_hpack__u32_be(err_code))

# Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment.
def acr_h2_hpack__acr_h2_frame_window_update(sid: int, inc: int) -> str:
    return acr_h2_hpack__acr_h2_encode_frame(8, 0, sid, acr_h2_hpack__u32_be((inc & 2147483647)))

# Strip optional PADDED bytes from a DATA frame payload, failing closed to "" on malformed bounds.
def acr_h2_hpack__strip_data_padding(flags: int, payload: str) -> str:
    if al_num_eq((flags & 8), 0):
        return payload
    else:
        plen = al_len(payload)
        if (plen < 1):
            return ""
        else:
            end = al_wrap((plen - al_at(payload, 0)))
            if (end <= 1):
                return ""
            else:
                return al_sub(payload, 1, end)

# Strip optional PADDED and PRIORITY fields from a HEADERS frame payload, failing closed to "" on bad bounds.
def acr_h2_hpack__strip_headers_envelope(flags: int, payload: str) -> str:
    plen = al_len(payload)
    is_padded = al_bool((not al_num_eq((flags & 8), 0)))
    is_prio = al_bool((not al_num_eq((flags & 32), 0)))
    start = al_wrap(((1 if al_truthy(is_padded) else 0) + (5 if al_truthy(is_prio) else 0)))
    if (plen < start):
        return ""
    else:
        end = al_wrap((plen - (al_at(payload, 0) if al_truthy(is_padded) else 0)))
        if (end <= start):
            return ""
        else:
            return al_sub(payload, start, end)

# Inner loop parsing validated 6-byte SETTINGS entries from payload[off..plen).
# local
def acr_h2_hpack__parse_settings_for_role_loop(payload: str, off: int, plen: int, st: AcrH2Hpack__H2SettingsVals, from_server: bool) -> AcrH2Hpack__H2SettingsVals:
    if (off >= plen):
        return st
    else:
        id = acr_h2_hpack__read_u16_be(payload, off)
        val = acr_h2_hpack__read_u32_be(payload, al_wrap((off + 2)))
        next = al_wrap((off + 6))
        if al_num_eq(id, 1):
            return acr_h2_hpack__parse_settings_for_role_loop(payload, next, plen, acr_h2_hpack__h2settingsvals_with_min_hdr_tbl(
                acr_h2_hpack__h2settingsvals_with_hdr_tbl(st, val),
                acr_h2_hpack__fx_min(acr_h2_hpack__h2settingsvals_min_hdr_tbl(st), val)
            ), from_server)
        elif al_num_eq(id, 2):
            if (al_num_eq(val, 0) or ((not al_truthy(from_server)) and al_num_eq(val, 1))):
                return acr_h2_hpack__parse_settings_for_role_loop(payload, next, plen, st, from_server)
            else:
                return acr_h2_hpack__make_h2settingsvals(None, 1, 0, 0, 0, 0, 0, 0)
        elif al_num_eq(id, 3):
            return acr_h2_hpack__parse_settings_for_role_loop(payload, next, plen, acr_h2_hpack__h2settingsvals_with_max_streams(st, val), from_server)
        elif al_num_eq(id, 4):
            if (val > 2147483647):
                return acr_h2_hpack__make_h2settingsvals(None, 3, 0, 0, 0, 0, 0, 0)
            else:
                return acr_h2_hpack__parse_settings_for_role_loop(payload, next, plen, acr_h2_hpack__h2settingsvals_with_peak_init_win(
                    acr_h2_hpack__h2settingsvals_with_init_win(st, val),
                    acr_h2_hpack__fx_max(acr_h2_hpack__h2settingsvals_peak_init_win(st), val)
                ), from_server)
        elif al_num_eq(id, 5):
            if ((val < 16384) or (val > 16777215)):
                return acr_h2_hpack__make_h2settingsvals(None, 1, 0, 0, 0, 0, 0, 0)
            else:
                return acr_h2_hpack__parse_settings_for_role_loop(payload, next, plen, acr_h2_hpack__h2settingsvals_with_max_frame(st, val), from_server)
        else:
            return acr_h2_hpack__parse_settings_for_role_loop(payload, next, plen, st, from_server)

# Parse and validate a SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2 and 6.5.3).
# When from-server is t, SETTINGS_ENABLE_PUSH must be 0 per Section 6.5.2.
def acr_h2_hpack__parse_settings_for_role(payload: str, off: int, plen: int, st: AcrH2Hpack__H2SettingsVals, from_server: bool) -> AcrH2Hpack__H2SettingsVals:
    if ((off < 0) or
        (plen < off) or
        (plen > al_len(payload)) or
        (not al_num_eq((al_wrap((plen - off)) % 6), 0))):
        return acr_h2_hpack__make_h2settingsvals(None, 6, 0, 0, 0, 0, 0, 0)
    else:
        return acr_h2_hpack__parse_settings_for_role_loop(payload, off, plen, st, from_server)

# Parse and validate a client SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2).
def acr_h2_hpack__parse_settings_loop(payload: str, off: int, plen: int, st: AcrH2Hpack__H2SettingsVals) -> AcrH2Hpack__H2SettingsVals:
    return acr_h2_hpack__parse_settings_for_role(payload, off, plen, st, None)

# Encode continuation octets of a multi-byte HPACK integer after the prefix byte.
# local
def acr_h2_hpack__hpack_int_cont_loop(rem: int, acc: list[str]) -> str:
    if (rem < 128):
        return bytes_concat(reverse(cons(bytes_byte(rem), acc)))
    else:
        return acr_h2_hpack__hpack_int_cont_loop((rem >> 7), cons(bytes_byte(((rem & 127) | 128)), acc))

# Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits.
def acr_h2_hpack__acr_h2_hpack_int_encode(val: int, prefix_bits: int, n: int) -> str:
    v = (0 if (val < 0) else val)
    nb = (1 if (n < 1) else (8 if (n > 8) else n))
    max_p = al_wrap((al_wrap((1 << (nb & 63))) - 1))
    if (v < max_p):
        return bytes_byte((prefix_bits | v))
    else:
        return acr_h2_hpack__hpack_int_cont_loop(al_wrap((v - max_p)), [bytes_byte((prefix_bits | max_p))])

# Decode continuation octets of a multi-byte HPACK integer with 31-bit overflow protection.
# local
def acr_h2_hpack__hpack_int_dec_loop(s: str, pos: int, end: int, acc: int, shift: int) -> AcrH2Hpack__HpIntRes:
    if (pos >= end):
        return AcrH2Hpack__HpIntErr("truncated HPACK integer")
    else:
        b = al_at(s, pos)
        low7 = (b & 127)
        if ((shift > 28) or (al_num_eq(shift, 28) and (low7 > 7))):
            return AcrH2Hpack__HpIntErr("HPACK integer overflow")
        else:
            nacc = al_wrap((acc + al_wrap((low7 << (shift & 63)))))
            if (nacc > 2147483647):
                return AcrH2Hpack__HpIntErr("HPACK integer exceeds 31-bit limit")
            elif al_num_eq((b & 128), 0):
                return AcrH2Hpack__HpIntOk(nacc, al_wrap((pos + 1)))
            else:
                return acr_h2_hpack__hpack_int_dec_loop(s, al_wrap((pos + 1)), end, nacc, al_wrap((shift + 7)))

# Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos (1 <= n <= 8, 0 <= pos < len s).
def acr_h2_hpack__hpack_int_decode(s: str, pos: int, n: int) -> AcrH2Hpack__HpIntRes:
    end = al_len(s)
    if ((pos < 0) or (pos >= end)):
        return AcrH2Hpack__HpIntErr("empty input for HPACK integer")
    elif ((n < 1) or (n > 8)):
        return AcrH2Hpack__HpIntErr("invalid HPACK integer prefix bits")
    else:
        max_p = al_wrap((al_wrap((1 << (n & 63))) - 1))
        val = (al_at(s, pos) & max_p)
        if (val < max_p):
            return AcrH2Hpack__HpIntOk(val, al_wrap((pos + 1)))
        else:
            return acr_h2_hpack__hpack_int_dec_loop(s, al_wrap((pos + 1)), end, val, 0)

# Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256).
# local
def acr_h2_hpack__huff_bitlens_vec() -> list[int]:
    return [
        13,
        23,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        24,
        30,
        28,
        28,
        30,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        30,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        6,
        10,
        10,
        12,
        13,
        6,
        8,
        11,
        10,
        10,
        8,
        11,
        8,
        6,
        6,
        6,
        5,
        5,
        5,
        6,
        6,
        6,
        6,
        6,
        6,
        6,
        7,
        8,
        15,
        6,
        12,
        10,
        13,
        6,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        8,
        7,
        8,
        13,
        19,
        13,
        14,
        6,
        15,
        5,
        6,
        5,
        6,
        5,
        6,
        6,
        6,
        5,
        7,
        7,
        6,
        6,
        6,
        5,
        6,
        7,
        6,
        5,
        5,
        6,
        7,
        7,
        7,
        7,
        7,
        15,
        11,
        14,
        13,
        28,
        20,
        22,
        20,
        20,
        22,
        22,
        22,
        23,
        22,
        23,
        23,
        23,
        23,
        23,
        24,
        23,
        24,
        24,
        22,
        23,
        24,
        23,
        23,
        23,
        23,
        21,
        22,
        23,
        22,
        23,
        23,
        24,
        22,
        21,
        20,
        22,
        22,
        23,
        23,
        21,
        23,
        22,
        22,
        24,
        21,
        22,
        23,
        23,
        21,
        21,
        22,
        21,
        23,
        22,
        23,
        23,
        20,
        22,
        22,
        22,
        23,
        22,
        22,
        23,
        26,
        26,
        20,
        19,
        22,
        23,
        22,
        25,
        26,
        26,
        26,
        27,
        27,
        26,
        24,
        25,
        19,
        21,
        26,
        27,
        27,
        26,
        27,
        24,
        21,
        21,
        26,
        26,
        28,
        27,
        27,
        27,
        20,
        24,
        20,
        21,
        22,
        21,
        21,
        23,
        22,
        22,
        25,
        25,
        24,
        24,
        26,
        23,
        26,
        27,
        26,
        26,
        27,
        27,
        27,
        27,
        27,
        28,
        27,
        27,
        27,
        27,
        27,
        26,
        30
    ]

# Count how many Huffman symbols have each bit length 1..30.
# local
def acr_h2_hpack__huff_count_lens(lens: list[int], i: int, counts: list[int]) -> list[int]:
    if (i >= 257):
        return counts
    else:
        bl = al_at(lens, i)
        c1 = i64_vec_set(counts, bl, al_wrap((al_vec_ref(counts, bl) + 1)))
        return acr_h2_hpack__huff_count_lens(lens, al_wrap((i + 1)), c1)

# Compute the starting canonical Huffman code for each bit length 1..30.
# local
def acr_h2_hpack__huff_next_codes(counts: list[int], bl: int, code: int, next_c: list[int]) -> list[int]:
    if (bl > 30):
        return next_c
    else:
        nc = al_wrap((al_wrap((code + al_vec_ref(counts, al_wrap((bl - 1))))) << 1))
        next_c1 = i64_vec_set(next_c, bl, nc)
        return acr_h2_hpack__huff_next_codes(counts, al_wrap((bl + 1)), nc, next_c1)

# Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order.
# local
def acr_h2_hpack__huff_assign_codes(lens: list[int], next_c: list[int], i: int, codes: list[int]) -> list[int]:
    if (i >= 257):
        return codes
    else:
        bl = al_at(lens, i)
        c = al_vec_ref(next_c, bl)
        codes1 = i64_vec_set(codes, i, c)
        next_c1 = i64_vec_set(next_c, bl, al_wrap((c + 1)))
        return acr_h2_hpack__huff_assign_codes(lens, next_c1, al_wrap((i + 1)), codes1)

# Insert one Huffman symbol codeword into the binary decode trie, returning updated HuffTrieAcc.
# local
def acr_h2_hpack__huff_trie_insert_bits(left: list[int], right: list[int], syms: list[int], node: int, code: int, bit_idx: int, sym_2: int, alloc: int) -> AcrH2Hpack__HuffTrieAcc:
    if (bit_idx < 0):
        return acr_h2_hpack__make_hufftrieacc(left, right, i64_vec_set(syms, node, sym_2), alloc)
    else:
        b = ((code >> (bit_idx & 63)) & 1)
        child = (al_vec_ref(left, node) if al_num_eq(b, 0) else al_vec_ref(right, node))
        if (child >= 0):
            return acr_h2_hpack__huff_trie_insert_bits(left, right, syms, child, code, al_wrap((bit_idx - 1)), sym_2, alloc)
        else:
            nn = alloc
            if al_num_eq(b, 0):
                return acr_h2_hpack__huff_trie_insert_bits(i64_vec_set(left, node, nn), right, syms, nn, code, al_wrap((bit_idx - 1)), sym_2, al_wrap((alloc + 1)))
            else:
                return acr_h2_hpack__huff_trie_insert_bits(left, i64_vec_set(right, node, nn), syms, nn, code, al_wrap((bit_idx - 1)), sym_2, al_wrap((alloc + 1)))

# Populate the Huffman decode trie for all 257 symbols (0..255 + EOS=256).
# local
def acr_h2_hpack__huff_trie_build(codes: list[int], lens: list[int], left: list[int], right: list[int], syms: list[int], i: int, alloc: int) -> AcrH2Hpack__HuffTrieAcc:
    if (i >= 257):
        return acr_h2_hpack__make_hufftrieacc(left, right, syms, alloc)
    else:
        acc1 = acr_h2_hpack__huff_trie_insert_bits(left, right, syms, 0, al_vec_ref(codes, i), al_wrap((al_at(lens, i) - 1)), i, alloc)
        return acr_h2_hpack__huff_trie_build(codes, lens, acr_h2_hpack__hufftrieacc_left(acc1), acr_h2_hpack__hufftrieacc_right(acc1), acr_h2_hpack__hufftrieacc_syms(acc1), al_wrap((i + 1)), acr_h2_hpack__hufftrieacc_alloc(acc1))

# Construct the complete RFC 7541 Appendix B Huffman encode and decode tables.
# local
def acr_h2_hpack__build_huff_table() -> AcrH2Hpack__H2HuffTable:
    lens = acr_h2_hpack__huff_bitlens_vec()
    counts = acr_h2_hpack__huff_count_lens(lens, 0, ([0] * 32))
    next_c = acr_h2_hpack__huff_next_codes(counts, 1, 0, ([0] * 32))
    codes = acr_h2_hpack__huff_assign_codes(lens, next_c, 0, ([0] * 257))
    tacc = acr_h2_hpack__huff_trie_build(codes, lens, ([-1] * 520), ([-1] * 520), ([-1] * 520), 0, 1)
    return acr_h2_hpack__make_h2hufftable(
        codes,
        lens,
        acr_h2_hpack__hufftrieacc_left(tacc),
        acr_h2_hpack__hufftrieacc_right(tacc),
        acr_h2_hpack__hufftrieacc_syms(tacc)
    )

# Drain the up-to-four trailing bytes (lowest byte first) and join output once.
# local
def acr_h2_hpack__huff_finish(word: int, n: int, out: list[str]) -> str:
    if al_num_eq(n, 0):
        return bytes_concat(reverse(out))
    else:
        return acr_h2_hpack__huff_finish((word >> 8), al_wrap((n - 1)), cons(bytes_byte(word), out))

# Encode full words without a temporary per input byte; keeps nbits <= 23 so nb1 <= 53 << 60 (never touches bit 60).
# local
def acr_h2_hpack__huff_encode_loop(s: str, i: int, n: int, codes: list[int], lens: list[int], acc: int, nbits: int, out: list[str]) -> str:
    if (i >= n):
        pad = (al_wrap((0 - nbits)) & 7)
        tail_2 = (al_wrap((acc << (pad & 63))) | al_wrap((al_wrap((1 << (pad & 63))) - 1)))
        bits = al_wrap((nbits + pad))
        if al_num_eq(bits, 0):
            return acr_h2_hpack__huff_finish(0, 0, out)
        else:
            return acr_h2_hpack__huff_finish(acr_h2_hpack__swap_u32(al_wrap((tail_2 << (al_wrap((32 - bits)) & 63)))), (bits >> 3), out)
    else:
        b = al_at(s, i)
        bl = al_at(lens, b)
        acc1 = (al_wrap((acc << (bl & 63))) | al_vec_ref(codes, b))
        nb1 = al_wrap((nbits + bl))
        if (nb1 >= 32):
            rem = al_wrap((nb1 - 32))
            word = ((acc1 >> (rem & 63)) & 4294967295)
            return acr_h2_hpack__huff_encode_loop(s, al_wrap((i + 1)), n, codes, lens, (0 if al_num_eq(rem, 0) else (acc1 & al_wrap((al_wrap((1 << (rem & 63))) - 1)))), rem, cons(acr_h2_hpack__u32_be(word), out))
        elif (nb1 >= 24):
            rem = al_wrap((nb1 - 16))
            w16 = ((acc1 >> (rem & 63)) & 65535)
            return acr_h2_hpack__huff_encode_loop(s, al_wrap((i + 1)), n, codes, lens, (acc1 & al_wrap((al_wrap((1 << (rem & 63))) - 1))), rem, cons((bytes_byte((w16 >> 8)) + bytes_byte((w16 & 255))), out))
        else:
            return acr_h2_hpack__huff_encode_loop(s, al_wrap((i + 1)), n, codes, lens, acc1, nb1, out)

# Encode s using a prebuilt RFC 7541 Appendix B Huffman table.
# local
def acr_h2_hpack__huff_encode_with_table(ht: AcrH2Hpack__H2HuffTable, s: str) -> str:
    return acr_h2_hpack__huff_encode_loop(s, 0, al_len(s), acr_h2_hpack__h2hufftable_codes(ht), acr_h2_hpack__h2hufftable_lens(ht), 0, 0, None)

# Encode s using RFC 7541 Appendix B Huffman coding.
def acr_h2_hpack__acr_h2_huffman_encode(s: str) -> str:
    return acr_h2_hpack__huff_encode_with_table(acr_h2_hpack__build_huff_table(), s)

# Traverse the trie within each input byte, carrying scalar state across byte boundaries.
# Check the output limit before accepting each symbol, even when the word is not yet flushed.
# local
def acr_h2_hpack__huff_decode_loop(s: str, i: int, n: int, oct: int, bit_idx: int, node: int, bits_in_sym: int, all_ones: bool, left: list[int], right: list[int], syms: list[int], word: int, out: list[str], count: int, limit: int) -> AcrH2Hpack__HpackStrRes:
    if (bit_idx < 0):
        if (i >= n):
            if ((bits_in_sym <= 7) and (al_num_eq(bits_in_sym, 0) or al_truthy(all_ones))):
                return AcrH2Hpack__HpackStrOk(acr_h2_hpack__huff_finish(word, (count & 3), out), n)
            else:
                return AcrH2Hpack__HpackStrErr("invalid HPACK Huffman string")
        else:
            return acr_h2_hpack__huff_decode_loop(s, al_wrap((i + 1)), n, al_at(s, i), 7, node, bits_in_sym, all_ones, left, right, syms, word, out, count, limit)
    else:
        b = ((oct >> (bit_idx & 63)) & 1)
        next = (al_vec_ref(left, node) if al_num_eq(b, 0) else al_vec_ref(right, node))
        bit1 = al_wrap((bit_idx - 1))
        if (next < 0):
            return AcrH2Hpack__HpackStrErr("invalid HPACK Huffman string")
        else:
            symbol = al_vec_ref(syms, next)
            if al_num_eq(symbol, 256):
                return AcrH2Hpack__HpackStrErr("invalid HPACK Huffman string")
            elif (symbol < 0):
                return acr_h2_hpack__huff_decode_loop(s, i, n, oct, bit1, next, al_wrap((bits_in_sym + 1)), (al_bool(al_num_eq(b, 1)) if al_truthy(all_ones) else None), left, right, syms, word, out, count, limit)
            elif (count >= limit):
                return AcrH2Hpack__HpackStrErr(acr_h2_hpack__hpack_list_err())
            else:
                slot = (count & 3)
                word1 = (word | al_wrap((symbol << (al_wrap((slot << 3)) & 63))))
                if al_num_eq(slot, 3):
                    return acr_h2_hpack__huff_decode_loop(s, i, n, oct, bit1, 0, 0, True, left, right, syms, 0, cons(bytes_u32(word1), out), al_wrap((count + 1)), limit)
                else:
                    return acr_h2_hpack__huff_decode_loop(s, i, n, oct, bit1, 0, 0, True, left, right, syms, word1, out, al_wrap((count + 1)), limit)

# Decode directly from a checked input range, allowing at most limit decoded bytes.
# local
def acr_h2_hpack__huff_decode_bounded(ht: AcrH2Hpack__H2HuffTable, s: str, start: int, end: int, limit: int) -> AcrH2Hpack__HpackStrRes:
    return acr_h2_hpack__huff_decode_loop(s, start, end, 0, -1, 0, 0, True, acr_h2_hpack__h2hufftable_trie_left(ht), acr_h2_hpack__h2hufftable_trie_right(ht), acr_h2_hpack__h2hufftable_trie_sym(ht), 0, None, 0, limit)

# Decode a Huffman-encoded string using a prebuilt RFC 7541 Appendix B Huffman table.
# local
def acr_h2_hpack__huff_decode_with_table(ht: AcrH2Hpack__H2HuffTable, s: str) -> str | None:
    match acr_h2_hpack__huff_decode_bounded(ht, s, 0, al_len(s), al_wrap((al_len(s) * 2))):
        case AcrH2Hpack__HpackStrOk(v, np):
            return v
        case AcrH2Hpack__HpackStrErr(detail):
            return None

# Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding.
def acr_h2_hpack__acr_h2_huffman_decode(s: str) -> str | None:
    return acr_h2_hpack__huff_decode_with_table(acr_h2_hpack__build_huff_table(), s)

# RFC 7541 Appendix A in wire-index order; slot zero is not a valid index.
# local
def acr_h2_hpack__hpack_static_entries() -> list[tuple[str, str]]:
    return [""(""), ":authority"(""), ":method"("GET"), ":method"("POST"), ":path"("/"), ":path"("/index.html"), ":scheme"("http"), ":scheme"("https"), ":status"("200"), ":status"("204"), ":status"("206"), ":status"("304"), ":status"("400"), ":status"("404"), ":status"("500"), "accept-charset"(""), "accept-encoding"("gzip, deflate"), "accept-language"(""), "accept-ranges"(""), "accept"(""), "access-control-allow-origin"(""), "age"(""), "allow"(""), "authorization"(""), "cache-control"(""), "content-disposition"(""), "content-encoding"(""), "content-language"(""), "content-length"(""), "content-location"(""), "content-range"(""), "content-type"(""), "cookie"(""), "date"(""), "etag"(""), "expect"(""), "expires"(""), "from"(""), "host"(""), "if-match"(""), "if-modified-since"(""), "if-none-match"(""), "if-range"(""), "if-unmodified-since"(""), "last-modified"(""), "link"(""), "location"(""), "max-forwards"(""), "proxy-authenticate"(""), "proxy-authorization"(""), "range"(""), "referer"(""), "refresh"(""), "retry-after"(""), "server"(""), "set-cookie"(""), "strict-transport-security"(""), "transfer-encoding"(""), "user-agent"(""), "vary"(""), "via"(""), "www-authenticate"("")]

# Build the name-to-first-index lookup once when creating a context, from the wire table.
# local
def acr_h2_hpack__hpack_index_names(idx: int, names: dict[str, int]) -> dict[str, int]:
    if al_num_eq(idx, 0):
        return names
    else:
        return acr_h2_hpack__hpack_index_names(al_wrap((idx - 1)), map_put(names, head(al_at(acr_h2_hpack__hpack_static_entries(), idx)), idx))

# Compute the RFC 7541 Section 4.1 size of a dynamic table entry (name + value + 32).
# local
def acr_h2_hpack__hpack_entry_size(name: str, val: str) -> int:
    return al_wrap((al_wrap((al_len(name) + al_len(val))) + 32))

# Collect dynamic table entries from seq up to head - 1 into newest-first list acc.
# local
def acr_h2_hpack__hpack_entries_loop(tbl: dict[int, tuple[str, str]], seq: int, head_2: int, acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (seq >= head_2):
        return acc
    else:
        return acr_h2_hpack__hpack_entries_loop(tbl, al_wrap((seq + 1)), head_2, cons(tbl.get(seq), acc))

# Return dynamic table entries in newest-first RFC 7541 order.
def acr_h2_hpack__hpackctx_entries(ctx: AcrH2Hpack__HpackCtx) -> list[tuple[str, str]]:
    return acr_h2_hpack__hpack_entries_loop(acr_h2_hpack__hpackctx_table(ctx), acr_h2_hpack__hpackctx_tail(ctx), acr_h2_hpack__hpackctx_head(ctx), None)

# Construct a fresh HPACK context with the given initial and protocol max dynamic table size (clamped >= 0).
def acr_h2_hpack__acr_h2_hpack_new(max_table_size: int) -> AcrH2Hpack__HpackCtx:
    msz = (0 if (max_table_size < 0) else max_table_size)
    return acr_h2_hpack__make_hpackctx(
        {},
        0,
        0,
        0,
        msz,
        msz,
        acr_h2_hpack__build_huff_table(),
        -1,
        acr_h2_hpack__hpack_index_names(61, {})
    )

# Evict oldest entries in O(1) per evicted entry until dynamic table size fits within target-max;
# emptying the table resets sequence indices to 0 in O(1) to prevent O(N^2) churn and 61-bit growth.
# local
def acr_h2_hpack__hpack_evict(tbl: dict[int, tuple[str, str]], tail_2: int, head_2: int, sz: int, target_max: int) -> tuple[dict[int, tuple[str, str]], int, int, int]:
    if ((target_max <= 0) or (tail_2 >= head_2)):
        return ({}, 0, 0, 0)
    elif (sz <= target_max):
        return (tbl, tail_2, head_2, sz)
    else:
        old = tbl.get(tail_2)
        esz = acr_h2_hpack__hpack_entry_size(head(old), tail(old))
        ntail = al_wrap((tail_2 + 1))
        if (ntail >= head_2):
            return ({}, 0, 0, 0)
        else:
            return acr_h2_hpack__hpack_evict(map_del(tbl, tail_2), ntail, head_2, al_wrap((sz - esz)), target_max)

# Update the HPACK context's active max dynamic table size (clamped >= 0), evicting entries as needed.
def acr_h2_hpack__acr_h2_hpack_set_max_size(ctx: AcrH2Hpack__HpackCtx, new_max: int) -> AcrH2Hpack__HpackCtx:
    nm = (0 if (new_max < 0) else new_max)
    tbl, tail_2, head_2, sz = acr_h2_hpack__hpack_evict(acr_h2_hpack__hpackctx_table(ctx), acr_h2_hpack__hpackctx_tail(ctx), acr_h2_hpack__hpackctx_head(ctx), acr_h2_hpack__hpackctx_size(ctx), nm)
    return acr_h2_hpack__make_hpackctx(
        tbl,
        tail_2,
        head_2,
        sz,
        nm,
        acr_h2_hpack__hpackctx_proto_max_size(ctx),
        acr_h2_hpack__hpackctx_huff(ctx),
        acr_h2_hpack__hpackctx_pending_upd(ctx),
        acr_h2_hpack__hpackctx_static_names(ctx)
    )

# Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context (clamped >= 0); a shrink evicts entries and
# queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
def acr_h2_hpack__acr_h2_hpack_set_proto_max(ctx: AcrH2Hpack__HpackCtx, proto_max: int) -> AcrH2Hpack__HpackCtx:
    pm = (0 if (proto_max < 0) else proto_max)
    old_max = acr_h2_hpack__hpackctx_max_size(ctx)
    eff_max = acr_h2_hpack__fx_min(old_max, pm)
    pend = (acr_h2_hpack__hpackctx_pending_upd(ctx) if al_num_eq(eff_max, old_max) else eff_max)
    tbl, tail_2, head_2, sz = acr_h2_hpack__hpack_evict(acr_h2_hpack__hpackctx_table(ctx), acr_h2_hpack__hpackctx_tail(ctx), acr_h2_hpack__hpackctx_head(ctx), acr_h2_hpack__hpackctx_size(ctx), eff_max)
    return acr_h2_hpack__make_hpackctx(
        tbl,
        tail_2,
        head_2,
        sz,
        eff_max,
        pm,
        acr_h2_hpack__hpackctx_huff(ctx),
        pend,
        acr_h2_hpack__hpackctx_static_names(ctx)
    )

# Insert (name . val) at the front of the HPACK dynamic table per RFC 7541 Section 4.4 in amortized O(1).
# local
def acr_h2_hpack__hpack_insert(ctx: AcrH2Hpack__HpackCtx, name: str, val: str) -> AcrH2Hpack__HpackCtx:
    esz = acr_h2_hpack__hpack_entry_size(name, val)
    msz = acr_h2_hpack__hpackctx_max_size(ctx)
    pmsz = acr_h2_hpack__hpackctx_proto_max_size(ctx)
    ht = acr_h2_hpack__hpackctx_huff(ctx)
    if (esz > msz):
        return acr_h2_hpack__make_hpackctx(
            {},
            0,
            0,
            0,
            msz,
            pmsz,
            ht,
            acr_h2_hpack__hpackctx_pending_upd(ctx),
            acr_h2_hpack__hpackctx_static_names(ctx)
        )
    else:
        tbl, tail_2, head_2, sz = acr_h2_hpack__hpack_evict(acr_h2_hpack__hpackctx_table(ctx), acr_h2_hpack__hpackctx_tail(ctx), acr_h2_hpack__hpackctx_head(ctx), acr_h2_hpack__hpackctx_size(ctx), al_wrap((msz - esz)))
        return acr_h2_hpack__make_hpackctx(
            map_put(tbl, head_2, cons(name, val)),
            tail_2,
            al_wrap((head_2 + 1)),
            al_wrap((sz + esz)),
            msz,
            pmsz,
            ht,
            acr_h2_hpack__hpackctx_pending_upd(ctx),
            acr_h2_hpack__hpackctx_static_names(ctx)
        )

# Look up 1-based HPACK index across static (1..61) and dynamic (62..) tables in O(1).
# local
def acr_h2_hpack__hpack_table_get(ctx: AcrH2Hpack__HpackCtx, idx: int) -> tuple[str, str] | None:
    if (idx <= 0):
        return None
    elif (idx <= 61):
        return al_at(acr_h2_hpack__hpack_static_entries(), idx)
    else:
        rel = al_wrap((idx - 62))
        head_2 = acr_h2_hpack__hpackctx_head(ctx)
        tail_2 = acr_h2_hpack__hpackctx_tail(ctx)
        if (rel >= al_wrap((head_2 - tail_2))):
            return None
        else:
            return acr_h2_hpack__hpackctx_table(ctx).get(al_wrap((al_wrap((head_2 - 1)) - rel)))

# Check only the selected name's contiguous entries (at most seven, for :status).
# local
def acr_h2_hpack__hpack_static_exact(name: str, val: str, idx: int) -> int:
    if (idx > 61):
        return 0
    else:
        entry = al_at(acr_h2_hpack__hpack_static_entries(), idx)
        if (not al_equal(head(entry), name)):
            return 0
        elif al_equal(tail(entry), val):
            return idx
        else:
            return acr_h2_hpack__hpack_static_exact(name, val, al_wrap((idx + 1)))

# Search dynamic table entries from seq down to tail (newest first) for exact or name-only match.
# local
def acr_h2_hpack__hpack_find_dynamic(tbl: dict[int, tuple[str, str]], seq: int, tail_2: int, name: str, val: str, idx: int, name_idx: int) -> tuple[int, bool]:
    if (seq < tail_2):
        return cons(name_idx, None)
    else:
        e = tbl.get(seq)
        if al_equal(head(e), name):
            if al_equal(tail(e), val):
                return cons(idx, True)
            else:
                return acr_h2_hpack__hpack_find_dynamic(tbl, al_wrap((seq - 1)), tail_2, name, val, al_wrap((idx + 1)), (idx if al_num_eq(name_idx, 0) else name_idx))
        else:
            return acr_h2_hpack__hpack_find_dynamic(tbl, al_wrap((seq - 1)), tail_2, name, val, al_wrap((idx + 1)), name_idx)

# Search static then dynamic table for (name . val), returning (cons index exact-match-p).
# local
def acr_h2_hpack__hpack_find(ctx: AcrH2Hpack__HpackCtx, name: str, val: str) -> tuple[int, bool]:
    first = al_map_get_or(acr_h2_hpack__hpackctx_static_names(ctx), name, 0)
    exact = (0 if al_num_eq(first, 0) else acr_h2_hpack__hpack_static_exact(name, val, first))
    if (exact > 0):
        return cons(exact, True)
    else:
        return acr_h2_hpack__hpack_find_dynamic(acr_h2_hpack__hpackctx_table(ctx), al_wrap((acr_h2_hpack__hpackctx_head(ctx) - 1)), acr_h2_hpack__hpackctx_tail(ctx), name, val, 62, first)

# Add the HPACK literal's prefix and body to the reverse wire list without copying the body.
# local
def acr_h2_hpack__hpack_encode_str(ht: AcrH2Hpack__H2HuffTable, s: str, use_huffman: bool, acc: list[str]) -> list[str]:
    hs = (acr_h2_hpack__huff_encode_with_table(ht, s) if al_truthy(use_huffman) else s)
    if (al_len(hs) < al_len(s)):
        return cons(hs, cons(acr_h2_hpack__acr_h2_hpack_int_encode(al_len(hs), 128, 7), acc))
    else:
        return cons(s, cons(acr_h2_hpack__acr_h2_hpack_int_encode(al_len(s), 0, 7), acc))

# Encode header list sequentially, threading updated HpackCtx.
# local
def acr_h2_hpack__hpack_encode_loop(ctx: AcrH2Hpack__HpackCtx, hdrs: list[tuple[str, str]], use_huffman: bool, acc: list[str]) -> tuple[str, AcrH2Hpack__HpackCtx]:
    if (hdrs is None):
        return cons(bytes_concat(reverse(acc)), ctx)
    else:
        h = head(hdrs)
        name = head(h)
        val = tail(h)
        found = acr_h2_hpack__hpack_find(ctx, name, val)
        idx = head(found)
        exact = tail(found)
        ht = acr_h2_hpack__hpackctx_huff(ctx)
        if al_truthy(exact):
            wire = acr_h2_hpack__acr_h2_hpack_int_encode(idx, 128, 7)
            return acr_h2_hpack__hpack_encode_loop(ctx, tail(hdrs), use_huffman, cons(wire, acc))
        elif (idx > 0):
            chunks = acr_h2_hpack__hpack_encode_str(ht, val, use_huffman, cons(acr_h2_hpack__acr_h2_hpack_int_encode(idx, 64, 6), acc))
            ctx1 = acr_h2_hpack__hpack_insert(ctx, name, val)
            return acr_h2_hpack__hpack_encode_loop(ctx1, tail(hdrs), use_huffman, chunks)
        else:
            name_chunks = acr_h2_hpack__hpack_encode_str(ht, name, use_huffman, cons(bytes_byte(64), acc))
            chunks = acr_h2_hpack__hpack_encode_str(ht, val, use_huffman, name_chunks)
            ctx1 = acr_h2_hpack__hpack_insert(ctx, name, val)
            return acr_h2_hpack__hpack_encode_loop(ctx1, tail(hdrs), use_huffman, chunks)

# Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx).
def acr_h2_hpack__acr_h2_hpack_encode(ctx: AcrH2Hpack__HpackCtx, headers: list[tuple[str, str]], use_huffman: bool) -> tuple[str, AcrH2Hpack__HpackCtx]:
    pend = acr_h2_hpack__hpackctx_pending_upd(ctx)
    if (pend < 0):
        return acr_h2_hpack__hpack_encode_loop(ctx, headers, use_huffman, None)
    else:
        ctx1 = acr_h2_hpack__make_hpackctx(
            acr_h2_hpack__hpackctx_table(ctx),
            acr_h2_hpack__hpackctx_tail(ctx),
            acr_h2_hpack__hpackctx_head(ctx),
            acr_h2_hpack__hpackctx_size(ctx),
            acr_h2_hpack__hpackctx_max_size(ctx),
            acr_h2_hpack__hpackctx_proto_max_size(ctx),
            acr_h2_hpack__hpackctx_huff(ctx),
            -1,
            acr_h2_hpack__hpackctx_static_names(ctx)
        )
        return acr_h2_hpack__hpack_encode_loop(ctx1, headers, use_huffman, [acr_h2_hpack__acr_h2_hpack_int_encode(pend, 32, 5)])

# Error detail for a decoded header list past acr-h2-max-header-list.
# local
def acr_h2_hpack__hpack_list_err() -> str:
    return "HPACK decoded header list exceeds acr-h2-max-header-list"

# Decode an HPACK string literal (raw or Huffman-coded) starting at pos in block, failing closed
# before slicing or decoding once its decoded length would exceed budget bytes.
# local
def acr_h2_hpack__hpack_decode_str(ht: AcrH2Hpack__H2HuffTable, block: str, pos: int, budget: int) -> AcrH2Hpack__HpackStrRes:
    blen = al_len(block)
    if (pos >= blen):
        return AcrH2Hpack__HpackStrErr("truncated HPACK string")
    elif (budget < 0):
        return AcrH2Hpack__HpackStrErr(acr_h2_hpack__hpack_list_err())
    else:
        is_huff = al_bool((not al_num_eq((al_at(block, pos) & 128), 0)))
        match acr_h2_hpack__hpack_int_decode(block, pos, 7):
            case AcrH2Hpack__HpIntErr(detail):
                return AcrH2Hpack__HpackStrErr(detail)
            case AcrH2Hpack__HpIntOk(slen, p1):
                if (al_wrap((p1 + slen)) > blen):
                    return AcrH2Hpack__HpackStrErr("HPACK string exceeds header block")
                elif (not al_truthy(is_huff)):
                    if (slen > budget):
                        return AcrH2Hpack__HpackStrErr(acr_h2_hpack__hpack_list_err())
                    else:
                        return AcrH2Hpack__HpackStrOk(al_sub(block, p1, al_wrap((p1 + slen))), al_wrap((p1 + slen)))
                elif (al_wrap((slen * 8)) > al_wrap((al_wrap((budget * 30)) + 7))):
                    return AcrH2Hpack__HpackStrErr(acr_h2_hpack__hpack_list_err())
                else:
                    return acr_h2_hpack__huff_decode_bounded(ht, block, p1, al_wrap((p1 + slen)), budget)

# Remaining decoded bytes available to the next field's name and value under the list bound.
# local
def acr_h2_hpack__hpack_field_budget(used: int) -> int:
    return al_wrap((al_wrap((acr_h2_hpack__acr_h2_max_header_list() - used)) - 32))

# Decode one literal header field name+value step without recursing back into hpack-decode-loop.
# Returns (values err-or-nil name val next-pos).
# local
def acr_h2_hpack__hpack_decode_literal_step(ctx: AcrH2Hpack__HpackCtx, block: str, pos: int, prefix_bits: int, used: int) -> tuple[str | None, str, str, int]:
    ht = acr_h2_hpack__hpackctx_huff(ctx)
    match acr_h2_hpack__hpack_int_decode(block, pos, prefix_bits):
        case AcrH2Hpack__HpIntErr(detail):
            return (detail, "", "", pos)
        case AcrH2Hpack__HpIntOk(name_idx, p1):
            if (name_idx > 0):
                entry = acr_h2_hpack__hpack_table_get(ctx, name_idx)
                if (entry is None):
                    return ("HPACK literal name index out of bounds", "", "", p1)
                else:
                    match acr_h2_hpack__hpack_decode_str(ht, block, p1, al_wrap((acr_h2_hpack__hpack_field_budget(used) - al_len(head(entry))))):
                        case AcrH2Hpack__HpackStrErr(detail):
                            return (detail, "", "", p1)
                        case AcrH2Hpack__HpackStrOk(val, p2):
                            return (None, head(entry), val, p2)
            else:
                match acr_h2_hpack__hpack_decode_str(ht, block, p1, acr_h2_hpack__hpack_field_budget(used)):
                    case AcrH2Hpack__HpackStrErr(detail):
                        return (detail, "", "", p1)
                    case AcrH2Hpack__HpackStrOk(name, p2):
                        match acr_h2_hpack__hpack_decode_str(ht, block, p2, al_wrap((acr_h2_hpack__hpack_field_budget(used) - al_len(name)))):
                            case AcrH2Hpack__HpackStrErr(detail):
                                return (detail, "", "", p2)
                            case AcrH2Hpack__HpackStrOk(val, p3):
                                return (None, name, val, p3)

# Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
# references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
# repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
def acr_h2_hpack__acr_h2_max_header_list() -> int:
    return 65536

# Decode an HPACK header block byte-by-byte in a single self-tail-recursive loop (O(1) Wasm32 stack), enforcing
# RFC 7541 rules, size update placement, a bound on consecutive leading dynamic table size updates (upds-left: -1
# after any field), and the acr-h2-max-header-list budget (used) that bounds dynamic-table bombs before they allocate.
# local
def acr_h2_hpack__hpack_decode_loop(ctx: AcrH2Hpack__HpackCtx, block: str, pos: int, blen: int, upds_left: int, acc: list[tuple[str, str]], used: int) -> AcrH2Hpack__HpDecRes:
    if (pos >= blen):
        return AcrH2Hpack__HpDecOk(reverse(acc), ctx)
    else:
        b = al_at(block, pos)
        if (not al_num_eq((b & 128), 0)):
            match acr_h2_hpack__hpack_int_decode(block, pos, 7):
                case AcrH2Hpack__HpIntErr(detail):
                    return AcrH2Hpack__HpDecErr(detail)
                case AcrH2Hpack__HpIntOk(idx, p1):
                    entry = acr_h2_hpack__hpack_table_get(ctx, idx)
                    if (entry is None):
                        return AcrH2Hpack__HpDecErr("HPACK indexed field out of bounds")
                    else:
                        used1 = al_wrap((used + acr_h2_hpack__hpack_entry_size(head(entry), tail(entry))))
                        if (used1 > acr_h2_hpack__acr_h2_max_header_list()):
                            return AcrH2Hpack__HpDecErr(acr_h2_hpack__hpack_list_err())
                        else:
                            return acr_h2_hpack__hpack_decode_loop(ctx, block, p1, blen, -1, cons(entry, acc), used1)
        elif (al_num_eq((b & 64), 0) and (not al_num_eq((b & 32), 0))):
            if (upds_left < 0):
                return AcrH2Hpack__HpDecErr("HPACK dynamic table size update after header field")
            elif al_num_eq(upds_left, 0):
                return AcrH2Hpack__HpDecErr("too many HPACK dynamic table size updates")
            else:
                match acr_h2_hpack__hpack_int_decode(block, pos, 5):
                    case AcrH2Hpack__HpIntErr(detail):
                        return AcrH2Hpack__HpDecErr(detail)
                    case AcrH2Hpack__HpIntOk(nsz, p1):
                        if (nsz > acr_h2_hpack__hpackctx_proto_max_size(ctx)):
                            return AcrH2Hpack__HpDecErr("HPACK dynamic table size update exceeds protocol max")
                        else:
                            return acr_h2_hpack__hpack_decode_loop(acr_h2_hpack__acr_h2_hpack_set_max_size(ctx, nsz), block, p1, blen, al_wrap((upds_left - 1)), acc, used)
        else:
            do_index = al_bool((not al_num_eq((b & 64), 0)))
            pbits = (6 if (not al_num_eq((b & 64), 0)) else 4)
            err, name, val, p2 = acr_h2_hpack__hpack_decode_literal_step(ctx, block, pos, pbits, used)
            if (not (err is None)):
                return AcrH2Hpack__HpDecErr(err)
            else:
                used1 = al_wrap((used + acr_h2_hpack__hpack_entry_size(name, val)))
                if (used1 > acr_h2_hpack__acr_h2_max_header_list()):
                    return AcrH2Hpack__HpDecErr(acr_h2_hpack__hpack_list_err())
                else:
                    return acr_h2_hpack__hpack_decode_loop((acr_h2_hpack__hpack_insert(ctx, name, val) if al_truthy(do_index) else ctx), block, p2, blen, -1, cons(cons(name, val), acc), used1)

# Decode an HPACK header block with the internal result type used by the decoder loop.
def acr_h2_hpack__hpack_decode_block(ctx: AcrH2Hpack__HpackCtx, block: str) -> AcrH2Hpack__HpDecRes:
    return acr_h2_hpack__hpack_decode_loop(ctx, block, 0, al_len(block), 32, None, 0)

# Return the default receive body bound (16 MiB) applied by servers and clients.
def acr_h2_hpack__acr_h2_default_max_body() -> int:
    return 16777216

# Aggregate request-body bytes one connection may buffer across all of its streams before the server
# withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
def acr_h2_hpack__acr_h2_max_conn_buffer() -> int:
    return 16777216

# Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
# has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
# ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
def acr_h2_hpack__acr_h2_max_pending_ctl() -> int:
    return 128

# PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
# flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
def acr_h2_hpack__acr_h2_max_ctl_frames() -> int:
    return 1024

# Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
# coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
def acr_h2_hpack__acr_h2_reader_window() -> int:
    return 64

