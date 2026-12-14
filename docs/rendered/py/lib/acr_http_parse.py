# [Alien pure view (python) | 150 fns, 4 structs | 39 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_http_parse

# export: httpheaders, httpcfg, httpparsereq, tcpreq, rdres, statusline, hdrstate, tlshdrres, tlshdrok, tlshdrerr, tlsbufres, tlsbufok, tlsbuftoolarge, tlsbuferr, format-status-line, int-to-hex, starts-with-p, wire-atom-p, sanitize-hdr-str, format-headers-tracked, parse-status-line, read-header-block, read-until-eof-loop, tls-read-header-block, tls-read-exact-body, tls-read-chunked-loop, tls-read-until-eof-loop, read-http-request, read-http-request-from, repeat-http-request, deltamemo, http-intern-method, http-no-ctl-p, http-trim-left, http-trim-right, http-common-prefix-len, try-delta-step, make-prev-req, no-prev-req, tls-read-http-request, http-ascii-lower, http-trim-ows, http-parse-nonneg-int, http-eq-ci-slice-p, http-token-range-p, http-header-has-token-ci-p, http-should-keep-alive-p, http-head-framing-ok-p, http-parse-headers, http-read-exact-body, http-read-chunked, dlsrc, dlfd, dltls, dlres, make-dlres, dlres-tag, dlres-data, dlres-rest, dlres-src, dl-left-ms, read-header-range-dl, read-exact-loop-dl, read-line-crlf-dl, read-chunked-loop-dl, read-chunked-trailers-dl, read-until-eof-dl, httprespheaders, status-no-body-p, status-interim-p, valid-http-status, headers-closes-conn-p, hdrs-closes-conn-p, canonical-content-type-line, format-simple-response, format-http-response-parts, stream-head-wire, strip-framing-loop, copy-str-headers

import acr_net as net

import acr_tls as tls

import acr_http_tls_buf

# Parsed HTTP/1.1 header map: lowercase field names mapped to a string or (for repeated Set-Cookie) a list.
type AcrHttpParse__HttpHeaders = dict[str, str | list[str]]

# Per-server HTTP/1.1 connection and framing configuration.
type AcrHttpParse__HttpCfg = Annotated[dict[_AlSym, Any], "record :max-body-bytes i64, :max-header-bytes i64, :max-keep-alive-requests i64, :read-timeout-ms i64, :write-timeout-ms i64"]

# Parsed HTTP/1.1 server request produced by plain TCP and TLS 1.3 request readers.
type AcrHttpParse__HttpParseReq = Annotated[dict[_AlSym, Any], "record :body str, :fd i64, :headers httpheaders, :keep-alive bool, :method str, :path str, :query str, \":tls-conn\"?: tls.Tlsconnection, :version str, :write-timeout-ms i64"]

# Reader result #(tag value rest): tag is 'ok or an error tag, value the bytes read (or the error
# detail), and rest the bytes already buffered past them.
type AcrHttpParse__RdRes = tuple[str, str, str]

# Parsed request line #(tag method path query version); an 'err result carries its detail as method.
type AcrHttpParse__ReqLine = tuple[str, str, str, str, str]

# Parsed status line #(tag version status reason); an 'err result carries its detail as version.
type AcrHttpParse__StatusLine = tuple[str, str, int, str]

# Header serialization state #(reversed-chunks has-content-length has-connection has-te has-host).
type AcrHttpParse__HdrState = tuple[list[str], bool, bool, bool, bool]

# Result of reading an HTTP header block over TLS 1.3 (threading latest TLSConnection).
@dataclass(frozen=True)
class AcrHttpParse__TlsHdrOk:
    conn: tls.Tlsconnection
    block: str
    rest: str

@dataclass(frozen=True)
class AcrHttpParse__TlsHdrErr:
    conn: tls.Tlsconnection
    tag: str
    detail: str

AcrHttpParse__TlsHdrRes = AcrHttpParse__TlsHdrOk | AcrHttpParse__TlsHdrErr

# Result of reading a body/chunked body/line over TLS 1.3 (threading latest TLSConnection).
@dataclass(frozen=True)
class AcrHttpParse__TlsBufOk:
    conn: tls.Tlsconnection
    data: str
    rest: str

@dataclass(frozen=True)
class AcrHttpParse__TlsBufTooLarge:
    conn: tls.Tlsconnection
    detail: str

@dataclass(frozen=True)
class AcrHttpParse__TlsBufErr:
    conn: tls.Tlsconnection
    detail: str

AcrHttpParse__TlsBufRes = AcrHttpParse__TlsBufOk | AcrHttpParse__TlsBufTooLarge | AcrHttpParse__TlsBufErr

# Lowercase field bytes without building and concatenating intermediate lists of chunks.
# local
def acr_http_parse__ascii_lower(s: str) -> str:
    return bytes_ascii_downcase(s)

# Advances index i past leading HTTP optional whitespace (SP, HTAB, CR, LF; any byte above SP stops at once).
# local
def acr_http_parse__trim_left_idx(s: str, i: int, n: int) -> int:
    if ((i >= n) or
        al_truthy((
            lambda b:
                (
                    al_bool((b > 32)) or
                    al_bool((not (al_num_eq(b, 32) or al_num_eq(b, 9) or al_num_eq(b, 13) or al_num_eq(b, 10))))
                )
        )(al_at(s, i)))):
        return i
    else:
        return acr_http_parse__trim_left_idx(s, al_wrap((i + 1)), n)

# Retreats index hi past trailing HTTP optional whitespace, the bytes trim-left-idx skips.
# local
def acr_http_parse__trim_right_idx(s: str, lo: int, hi: int) -> int:
    if ((hi <= lo) or
        al_truthy((
            lambda b:
                (
                    al_bool((b > 32)) or
                    al_bool((not (al_num_eq(b, 32) or al_num_eq(b, 9) or al_num_eq(b, 13) or al_num_eq(b, 10))))
                )
        )(al_at(s, al_wrap((hi - 1)))))):
        return hi
    else:
        return acr_http_parse__trim_right_idx(s, lo, al_wrap((hi - 1)))

# Trims leading and trailing HTTP optional whitespace from s.
# local
def acr_http_parse__trim_ows(s: str) -> str:
    n = al_len(s)
    lo = acr_http_parse__trim_left_idx(s, 0, n)
    hi = acr_http_parse__trim_right_idx(s, lo, n)
    if (al_num_eq(lo, 0) and al_num_eq(hi, n)):
        return s
    else:
        return al_sub(s, lo, hi)

# Parses non-empty ASCII decimal digits into a non-negative i64, or returns -1 on error.
# Rejects any value above the 61-bit fixnum maximum 1152921504606846975 instead of wrapping.
# local
def acr_http_parse__parse_uint_loop(s: str, i: int, n: int, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        b = al_at(s, i)
        if ((b < 48) or (b > 57)):
            return -1
        else:
            d = al_wrap((b - 48))
            if ((acc > 115292150460684697) or (al_num_eq(acc, 115292150460684697) and (d > 5))):
                return -1
            else:
                return acr_http_parse__parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))

# Parses a trimmed non-negative decimal integer string, returning -1 on invalid input.
# local
def acr_http_parse__parse_nonneg_int(raw: str) -> int:
    s = acr_http_parse__trim_ows(raw)
    n = al_len(s)
    if al_num_eq(n, 0):
        return -1
    else:
        return acr_http_parse__parse_uint_loop(s, 0, n, 0)

# Converts an ASCII hex digit byte to 0..15, or returns -1 if not a hex digit.
# local
def acr_http_parse__hex_digit_val(b: int) -> int:
    if ((b >= 48) and (b <= 57)):
        return al_wrap((b - 48))
    elif ((b >= 97) and (b <= 102)):
        return al_wrap((b - 87))
    elif ((b >= 65) and (b <= 70)):
        return al_wrap((b - 55))
    else:
        return -1

# Returns t if byte b is a control byte other than HTAB (never valid in field values or chunk extensions).
# local
def acr_http_parse__ctl_byte_p(b: int) -> bool:
    return ((al_bool((b < 32)) and al_bool((not al_num_eq(b, 9)))) or al_bool(al_num_eq(b, 127)))

# Fast-path seven visible ASCII bytes at once (a bytes-u56-at word); anything else goes through the exact CTL
# check. With all input high bits clear, neither subtracting 0x20 after setting the high bits nor adding 1 can
# carry between byte lanes. The two tests require each lane to be in [32, 126].
# local
def acr_http_parse__visible_ascii_word_p(w: int) -> bool:
    high = 36170086419038336
    return (
        al_bool(al_num_eq((w & high), 0)) and
        (
            al_bool(al_num_eq((al_wrap(((w | high) - 9042521604759584)) & high), high)) and
            al_bool(al_num_eq((al_wrap((w + 282578800148737)) & high), 0))
        )
    )

# Returns t if s[i..n) holds no control bytes other than HTAB (obs-text remains valid). Fewer than seven bytes
# left are first tested with the visible word ending at n: it may overlap bytes before i, but when it passes,
# every byte left is visible, and when it fails the exact byte test decides.
# local
def acr_http_parse__no_ctl_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif (al_wrap((i + 7)) <= n):
        w = bytes_u56_at(s, i)
        high = 36170086419038336
        if (al_num_eq((w & high), 0) and
            al_num_eq((al_wrap(((w | high) - 9042521604759584)) & high), high) and
            al_num_eq((al_wrap((w + 282578800148737)) & high), 0)):
            return acr_http_parse__no_ctl_loop(s, al_wrap((i + 7)), n)
        else:
            return (
                acr_http_parse__no_ctl_loop(s, al_wrap((i + 1)), n)
                if (not al_truthy(acr_http_parse__ctl_byte_p(al_at(s, i))))
                else None
            )
    elif ((n >= 7) and
        al_truthy(acr_http_parse__visible_ascii_word_p(bytes_u56_at(s, al_wrap((n - 7)))))):
        return True
    elif al_truthy(acr_http_parse__ctl_byte_p(al_at(s, i))):
        return None
    else:
        return acr_http_parse__no_ctl_loop(s, al_wrap((i + 1)), n)

# Fast OWS left trim: skips the common single SP followed by a non-OWS byte without entering the loop.
# local
def acr_http_parse__fast_trim_left(s: str, lo: int, hi: int) -> int:
    lo1 = (al_wrap((lo + 1)) if ((lo < hi) and al_num_eq(al_at(s, lo), 32)) else lo)
    if ((lo1 < hi) and (al_at(s, lo1) <= 32)):
        return acr_http_parse__trim_left_idx(s, lo1, hi)
    else:
        return lo1

# Fast OWS right trim: checks the last byte before entering the loop.
# local
def acr_http_parse__fast_trim_right(s: str, lo: int, hi: int) -> int:
    if ((hi > lo) and (al_at(s, al_wrap((hi - 1))) <= 32)):
        return acr_http_parse__trim_right_idx(s, lo, hi)
    else:
        return hi

# Fast zero-loop RFC 9112 field-value CTL check over s[lo..hi): 1-2 SWAR 7-byte visible-ASCII tests cover
# lengths 0..14 inline (falling back to no-ctl-loop for HTAB, obs-text, CTLs, or longer values).
# local
def acr_http_parse__fast_no_ctl_p(s: str, lo: int, hi: int) -> bool:
    vlen = al_wrap((hi - lo))
    if (vlen <= 0):
        return True
    elif (vlen <= 7):
        if ((hi >= 7) and
            al_truthy(acr_http_parse__visible_ascii_word_p(bytes_u56_at(s, al_wrap((hi - 7)))))):
            return True
        else:
            return acr_http_parse__no_ctl_loop(s, lo, hi)
    elif (vlen <= 14):
        if (al_truthy(acr_http_parse__visible_ascii_word_p(bytes_u56_at(s, lo))) and
            al_truthy(acr_http_parse__visible_ascii_word_p(bytes_u56_at(s, al_wrap((hi - 7)))))):
            return True
        else:
            return acr_http_parse__no_ctl_loop(s, lo, hi)
    else:
        return acr_http_parse__no_ctl_loop(s, lo, hi)

# Validates the text after chunk-size digits: end of line, or optional SP/HTAB then a ';' extension.
# Trailing whitespace without an extension and any junk byte are rejected (RFC 9112 7.1).
# local
def acr_http_parse__chunk_ext_ok_p(s: str, i: int, n: int, saw_ws: bool) -> bool:
    if (i >= n):
        return al_bool((not al_truthy(saw_ws)))
    else:
        b = al_at(s, i)
        if (al_num_eq(b, 32) or al_num_eq(b, 9)):
            return acr_http_parse__chunk_ext_ok_p(s, al_wrap((i + 1)), n, True)
        elif al_num_eq(b, 59):
            return acr_http_parse__no_ctl_loop(s, al_wrap((i + 1)), n)
        else:
            return None

# Parses leading ASCII hex digits of a chunk-size line, returning (values size ext-bytes) or (values -1 0) on error.
# Rejects sizes above 2^60-1 so a lenient front end and this parser can never disagree on chunk boundaries.
# local
def acr_http_parse__parse_hex_loop(s: str, i: int, n: int, acc: int, digits: int) -> tuple[int, int]:
    if (i >= n):
        if (digits > 0):
            return (acc, 0)
        else:
            return (-1, 0)
    else:
        v = acr_http_parse__hex_digit_val(al_at(s, i))
        if (v >= 0):
            if (acc > 72057594037927935):
                return (-1, 0)
            else:
                return acr_http_parse__parse_hex_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 16)) + v)), al_wrap((digits + 1)))
        elif ((digits > 0) and al_truthy(acr_http_parse__chunk_ext_ok_p(s, i, n, None))):
            return (acc, al_wrap((n - i)))
        else:
            return (-1, 0)

# Parses an HTTP/1.1 chunk-size line directly from s[lo..hi) without slicing.
# local
def acr_http_parse__parse_hex_int_ext_range(s: str, lo: int, hi: int) -> tuple[int, int]:
    if (lo >= hi):
        return (-1, 0)
    else:
        return acr_http_parse__parse_hex_loop(s, lo, hi, 0, 0)

# Parses an HTTP/1.1 chunk-size line strictly (1*HEXDIG with an optional ';ext'), returning (values size ext-bytes).
# local
def acr_http_parse__parse_hex_int_ext(s: str) -> tuple[int, int]:
    return acr_http_parse__parse_hex_int_ext_range(s, 0, al_len(s))

# Encodes a single 0..15 nibble into its lowercase ASCII hex byte string.
# local
def acr_http_parse__nibble_to_hex(d: int) -> str:
    return bytes_byte((al_wrap((48 + d)) if (d < 10) else al_wrap((87 + d))))

# Builds reversed lowercase hex digit chunks for positive integer n.
# local
def acr_http_parse__int_to_hex_loop(n: int, acc: list[str]) -> str:
    if al_num_eq(n, 0):
        return bytes_concat(acc)
    else:
        return acr_http_parse__int_to_hex_loop(al_div(n, 16), cons(acr_http_parse__nibble_to_hex((n % 16)), acc))

# Formats a non-negative integer as a lowercase hexadecimal string.
def acr_http_parse__int_to_hex(n: int) -> str:
    if (n <= 0):
        return "0"
    else:
        return acr_http_parse__int_to_hex_loop(n, None)

# Returns t if string s begins with prefix.
def acr_http_parse__starts_with_p(s: str, prefix: str) -> bool:
    ns = al_len(s)
    np = al_len(prefix)
    return (string_eq_at(s, 0, prefix) if (np <= ns) else None)

# Returns the standard HTTP/1.1 reason phrase for status code.
# local
def acr_http_parse__status_reason(code: int) -> str:
    __xar_case_k = code
    if al_equal(__xar_case_k, 200):
        return "OK"
    elif al_equal(__xar_case_k, 201):
        return "Created"
    elif al_equal(__xar_case_k, 202):
        return "Accepted"
    elif al_equal(__xar_case_k, 204):
        return "No Content"
    elif al_equal(__xar_case_k, 301):
        return "Moved Permanently"
    elif al_equal(__xar_case_k, 302):
        return "Found"
    elif al_equal(__xar_case_k, 304):
        return "Not Modified"
    elif al_equal(__xar_case_k, 307):
        return "Temporary Redirect"
    elif al_equal(__xar_case_k, 308):
        return "Permanent Redirect"
    elif al_equal(__xar_case_k, 400):
        return "Bad Request"
    elif al_equal(__xar_case_k, 401):
        return "Unauthorized"
    elif al_equal(__xar_case_k, 403):
        return "Forbidden"
    elif al_equal(__xar_case_k, 404):
        return "Not Found"
    elif al_equal(__xar_case_k, 405):
        return "Method Not Allowed"
    elif al_equal(__xar_case_k, 408):
        return "Request Timeout"
    elif al_equal(__xar_case_k, 409):
        return "Conflict"
    elif al_equal(__xar_case_k, 413):
        return "Content Too Large"
    elif al_equal(__xar_case_k, 422):
        return "Unprocessable Content"
    elif al_equal(__xar_case_k, 429):
        return "Too Many Requests"
    elif al_equal(__xar_case_k, 431):
        return "Request Header Fields Too Large"
    elif al_equal(__xar_case_k, 500):
        return "Internal Server Error"
    elif al_equal(__xar_case_k, 501):
        return "Not Implemented"
    elif al_equal(__xar_case_k, 502):
        return "Bad Gateway"
    elif al_equal(__xar_case_k, 503):
        return "Service Unavailable"
    elif al_equal(__xar_case_k, 504):
        return "Gateway Timeout"
    else:
        return "OK"

# Returns a pre-formatted HTTP/1.1 status line for common status codes, or formats one on demand.
def acr_http_parse__format_status_line(code: int) -> str:
    __xar_case_k = code
    if al_equal(__xar_case_k, 200):
        return "HTTP/1.1 200 OK\r\n"
    elif al_equal(__xar_case_k, 201):
        return "HTTP/1.1 201 Created\r\n"
    elif al_equal(__xar_case_k, 202):
        return "HTTP/1.1 202 Accepted\r\n"
    elif al_equal(__xar_case_k, 204):
        return "HTTP/1.1 204 No Content\r\n"
    elif al_equal(__xar_case_k, 301):
        return "HTTP/1.1 301 Moved Permanently\r\n"
    elif al_equal(__xar_case_k, 302):
        return "HTTP/1.1 302 Found\r\n"
    elif al_equal(__xar_case_k, 304):
        return "HTTP/1.1 304 Not Modified\r\n"
    elif al_equal(__xar_case_k, 400):
        return "HTTP/1.1 400 Bad Request\r\n"
    elif al_equal(__xar_case_k, 401):
        return "HTTP/1.1 401 Unauthorized\r\n"
    elif al_equal(__xar_case_k, 403):
        return "HTTP/1.1 403 Forbidden\r\n"
    elif al_equal(__xar_case_k, 404):
        return "HTTP/1.1 404 Not Found\r\n"
    elif al_equal(__xar_case_k, 405):
        return "HTTP/1.1 405 Method Not Allowed\r\n"
    elif al_equal(__xar_case_k, 413):
        return "HTTP/1.1 413 Content Too Large\r\n"
    elif al_equal(__xar_case_k, 431):
        return "HTTP/1.1 431 Request Header Fields Too Large\r\n"
    elif al_equal(__xar_case_k, 500):
        return "HTTP/1.1 500 Internal Server Error\r\n"
    elif al_equal(__xar_case_k, 503):
        return "HTTP/1.1 503 Service Unavailable\r\n"
    else:
        c = (code if ((code >= 100) and (code <= 999)) else 200)
        return ("HTTP/1.1 " + str(c) + " " + acr_http_parse__status_reason(c) + "\r\n")

# Folds A-Z onto a-z in every lane of w, a 7-byte word of ASCII bytes (high bits clear): adding 0x3F sets a
# lane's high bit exactly when it is at least 0x41 and adding 0x25 exactly when it is above 0x5A, and no lane
# carries into the next, so the lanes that differ there are the uppercase letters, which gain 0x20.
# local
def acr_http_parse__ascii_lower_word(w: int) -> int:
    return (w | (((al_wrap((w + 17802464409370431)) ^ al_wrap((w + 10455415605503269))) & 36170086419038336) >> 2))

# Case-insensitive ASCII equality check of raw[lo..hi) against lowercase literal target, 7 bytes at a time while
# the raw bytes are ASCII (only A-Z fold, as in the byte step).
# local
def acr_http_parse__eq_ci_slice_loop(raw: str, lo: int, target: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif ((al_wrap((i + 7)) <= n) and
        al_num_eq((bytes_u56_at(raw, al_wrap((lo + i))) & 36170086419038336), 0)):
        return (
            acr_http_parse__eq_ci_slice_loop(raw, lo, target, al_wrap((i + 7)), n)
            if al_num_eq(acr_http_parse__ascii_lower_word(bytes_u56_at(raw, al_wrap((lo + i)))), bytes_u56_at(target, i))
            else None
        )
    else:
        b0 = al_at(raw, al_wrap((lo + i)))
        b = (al_wrap((b0 + 32)) if ((b0 >= 65) and (b0 <= 90)) else b0)
        return (
            acr_http_parse__eq_ci_slice_loop(raw, lo, target, al_wrap((i + 1)), n)
            if al_num_eq(b, al_at(target, i))
            else None
        )

# Returns t if raw[lo..hi) equals lowercase ASCII string target case-insensitively.
# local
def acr_http_parse__eq_ci_slice_p(raw: str, lo: int, hi: int, target: str) -> bool:
    n = al_len(target)
    return (
        al_or(
            string_eq_at(raw, lo, target),
            lambda: acr_http_parse__eq_ci_slice_loop(raw, lo, target, 0, n)
        )
        if al_num_eq(al_wrap((hi - lo)), n)
        else None
    )

# Case-insensitive match of field-name bytes raw[lo..lo+n) against target, a lowercase name of letters and '-' of
# length n. OR-ing 0x20 folds an ASCII letter onto its lowercase form and keeps '-'; the only other byte that
# folds onto either is CR (onto '-'), and a field name never holds one, so folded 4-byte words compare exactly.
# local
def acr_http_parse__ci_name_eq_loop(raw: str, lo: int, target: str, i: int, n: int) -> bool:
    if (al_wrap((i + 4)) <= n):
        return (
            acr_http_parse__ci_name_eq_loop(raw, lo, target, al_wrap((i + 4)), n)
            if al_num_eq((bytes_u32_at(raw, al_wrap((lo + i))) | 538976288), bytes_u32_at(target, i))
            else None
        )
    elif (i < n):
        return (
            acr_http_parse__ci_name_eq_loop(raw, lo, target, al_wrap((i + 1)), n)
            if al_num_eq((al_at(raw, al_wrap((lo + i))) | 32), al_at(target, i))
            else None
        )
    else:
        return True

# Returns target when field name raw[lo..lo+len(target)) equals it case-insensitively (see ci-name-eq-loop).
# local
def acr_http_parse__ci_name_match(raw: str, lo: int, target: str) -> str | None:
    if al_truthy(acr_http_parse__ci_name_eq_loop(raw, lo, target, 0, al_len(target))):
        return target
    else:
        return None

# Recognizes common field-name tokens in place, avoiding a token scan or a lowercase copy. The caller passes a
# name range with no CR, as ci-name-eq-loop requires; a matched name proves token syntax.
# local
def acr_http_parse__common_header_name(raw: str, lo: int, hi: int) -> str | None:
    __xar_case_k = al_wrap((hi - lo))
    if al_equal(__xar_case_k, 4):
        return acr_http_parse__ci_name_match(raw, lo, "host")
    elif al_equal(__xar_case_k, 6):
        b = (al_at(raw, lo) | 32)
        if al_num_eq(b, 97):
            return acr_http_parse__ci_name_match(raw, lo, "accept")
        elif al_num_eq(b, 99):
            return acr_http_parse__ci_name_match(raw, lo, "cookie")
        elif al_num_eq(b, 111):
            return acr_http_parse__ci_name_match(raw, lo, "origin")
        else:
            return None
    elif al_equal(__xar_case_k, 7):
        b = (al_at(raw, lo) | 32)
        if al_num_eq(b, 114):
            return acr_http_parse__ci_name_match(raw, lo, "referer")
        elif al_num_eq(b, 117):
            return acr_http_parse__ci_name_match(raw, lo, "upgrade")
        else:
            return None
    elif al_equal(__xar_case_k, 10):
        b = (al_at(raw, lo) | 32)
        if al_num_eq(b, 99):
            return acr_http_parse__ci_name_match(raw, lo, "connection")
        elif al_num_eq(b, 117):
            return acr_http_parse__ci_name_match(raw, lo, "user-agent")
        elif al_num_eq(b, 115):
            return acr_http_parse__ci_name_match(raw, lo, "set-cookie")
        else:
            return None
    elif al_equal(__xar_case_k, 12):
        b = (al_at(raw, lo) | 32)
        if al_num_eq(b, 99):
            return acr_http_parse__ci_name_match(raw, lo, "content-type")
        elif al_num_eq(b, 120):
            return acr_http_parse__ci_name_match(raw, lo, "x-request-id")
        else:
            return None
    elif al_equal(__xar_case_k, 13):
        b = (al_at(raw, lo) | 32)
        if al_num_eq(b, 97):
            return acr_http_parse__ci_name_match(raw, lo, "authorization")
        elif al_num_eq(b, 99):
            return acr_http_parse__ci_name_match(raw, lo, "cache-control")
        else:
            return None
    elif al_equal(__xar_case_k, 14):
        return acr_http_parse__ci_name_match(raw, lo, "content-length")
    elif al_equal(__xar_case_k, 15):
        b = (al_at(raw, lo) | 32)
        if al_num_eq(b, 97):
            return acr_http_parse__ci_name_match(raw, lo, "accept-encoding")
        elif al_num_eq(b, 120):
            return acr_http_parse__ci_name_match(raw, lo, "x-forwarded-for")
        else:
            return None
    elif al_equal(__xar_case_k, 17):
        return acr_http_parse__ci_name_match(raw, lo, "transfer-encoding")
    else:
        return None

# Returns t if byte b is an RFC 9110 tchar (field-name and method token constituent): ALPHA, DIGIT and
# !#$%&'*+-.^_`|~, tested by byte range so a letter costs two or three compares.
# local
def acr_http_parse__tchar_p(b: int) -> bool:
    if (b >= 97):
        return (al_bool((b <= 122)) or (al_bool(al_num_eq(b, 124)) or al_bool(al_num_eq(b, 126))))
    elif (b >= 65):
        return (
            al_bool((b <= 90)) or
            (al_bool(al_num_eq(b, 94)) or (al_bool(al_num_eq(b, 95)) or al_bool(al_num_eq(b, 96))))
        )
    elif (b >= 48):
        return al_bool((b <= 57))
    else:
        return (
            al_bool(al_num_eq(b, 45)) or
            (
                al_bool(al_num_eq(b, 46)) or
                (
                    al_bool(al_num_eq(b, 33)) or
                    (
                        al_bool(al_num_eq(b, 35)) or
                        (
                            al_bool(al_num_eq(b, 36)) or
                            (
                                al_bool(al_num_eq(b, 37)) or
                                (
                                    al_bool(al_num_eq(b, 38)) or
                                    (al_bool(al_num_eq(b, 39)) or (al_bool(al_num_eq(b, 42)) or al_bool(al_num_eq(b, 43))))
                                )
                            )
                        )
                    )
                )
            )
        )

# Returns t if every byte of s[i..n) is a tchar. Letters (OR-ing 0x20 folds exactly A-Z onto a-z) and '-',
# nearly every field-name byte, are tested inline before the full tchar-p class test.
# local
def acr_http_parse__token_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        b = al_at(s, i)
        f = (b | 32)
        return (
            acr_http_parse__token_loop(s, al_wrap((i + 1)), n)
            if al_truthy((
                True
                if ((f >= 97) and (f <= 122))
                else (True if al_num_eq(b, 45) else acr_http_parse__tchar_p(b))
            ))
            else None
        )

# Returns t if s[lo..hi) is a non-empty RFC 9110 token.
# local
def acr_http_parse__token_range_p(s: str, lo: int, hi: int) -> bool:
    return (acr_http_parse__token_loop(s, lo, hi) if (lo < hi) else None)

# Validate unknown field names before normalizing; a known name already proves token syntax.
# local
def acr_http_parse__parse_header_name(raw: str, lo: int, hi: int) -> str | None:
    known = acr_http_parse__common_header_name(raw, lo, hi)
    if al_truthy(known):
        return known
    elif al_truthy(acr_http_parse__token_range_p(raw, lo, hi)):
        return acr_http_parse__ascii_lower(al_sub(raw, lo, hi))
    else:
        return None

# Returns t if s[i..n) has no byte that could split a request line (SP, HTAB, CTL, or DEL).
# local
def acr_http_parse__atom_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy((lambda b: (al_bool((b <= 32)) or al_bool(al_num_eq(b, 127))))(al_at(s, i))):
        return None
    else:
        return acr_http_parse__atom_loop(s, al_wrap((i + 1)), n)

# Returns t if s is non-empty and safe to place between spaces of an HTTP request line or in Host.
def acr_http_parse__wire_atom_p(s: str) -> bool:
    return (
        (acr_http_parse__atom_loop(s, 0, al_len(s)) if (al_len(s) > 0) else None)
        if stringp(s)
        else None
    )

# Returns t if every LF found in s at or after pos is directly preceded by CR.
# local
def acr_http_parse__lf_paired_loop(s: str, pos: int) -> bool:
    i = bytes_find_byte(s, pos, 10)
    if (i < 0):
        return True
    elif (al_num_eq(i, 0) or (not al_num_eq(al_at(s, al_wrap((i - 1))), 13))):
        return None
    else:
        return acr_http_parse__lf_paired_loop(s, al_wrap((i + 1)))

# Returns t if every CR found in s[pos..n) is directly followed by LF.
# local
def acr_http_parse__cr_paired_loop(s: str, pos: int, n: int) -> bool:
    i = bytes_find_byte(s, pos, 13)
    if (i < 0):
        return True
    elif ((al_wrap((i + 1)) >= n) or (not al_num_eq(al_at(s, al_wrap((i + 1))), 10))):
        return None
    else:
        return acr_http_parse__cr_paired_loop(s, al_wrap((i + 1)), n)

# Returns t if a request head has no NUL byte and no bare CR or bare LF, so every recipient that
# honors bare LF line ends or NUL truncation sees exactly the same field lines as this parser.
# local
def acr_http_parse__head_framing_ok_p(blk: str) -> bool:
    return (
        (
            acr_http_parse__lf_paired_loop(blk, 0)
            if al_truthy(acr_http_parse__cr_paired_loop(blk, 0, al_len(blk)))
            else None
        )
        if (bytes_find_byte(blk, 0, 0) < 0)
        else None
    )

# Prefixes ", " separators onto duplicate field values given newest-first, yielding arrival order.
# local
def acr_http_parse__dup_chunks_loop(rev_extras: list[str], acc: list[str]) -> list[str]:
    if (rev_extras is None):
        return acc
    else:
        return acr_http_parse__dup_chunks_loop(tail(rev_extras), cons(", ", cons(head(rev_extras), acc)))

# Rewrites each duplicated field in acc to its values joined by ", " in arrival order; Set-Cookie becomes
# a list instead, since a cookie's Expires attribute holds a comma (RFC 9110 5.3).
# local
def acr_http_parse__merge_dups_loop(acc: AcrHttpParse__HttpHeaders, dups: dict[str, list[str]], keys: list[str]) -> AcrHttpParse__HttpHeaders:
    if (keys is None):
        return acc
    else:
        k = head(keys)
        cur = acc.get(k)
        first = (cur if stringp(cur) else "")
        nv = (
            cons(first, reverse(dups.get(k)))
            if al_equal(k, "set-cookie")
            else bytes_concat(cons(first, acr_http_parse__dup_chunks_loop(dups.get(k), None)))
        )
        return acr_http_parse__merge_dups_loop(map_put(acc, k, nv), dups, tail(keys))

# Parses header lines from raw[pos..n) into a map keyed by interned lowercase names, joining repeated
# fields as merge-dups-loop does. Allocate the duplicate buffer only when a field repeats.
# The first CR must be followed by LF within the range; token and value checks reject bare LF and
# obs-fold. The final field line ends at n because the caller has already found the head delimiter.
# local
def acr_http_parse__parse_headers_loop(raw: str, pos: int, n: int, acc: AcrHttpParse__HttpHeaders, dups: dict[str, list[str]] | None, reject_dup_host: bool) -> AcrHttpParse__HttpHeaders | None:
    if (pos >= n):
        if (dups is None):
            return acc
        else:
            return acr_http_parse__merge_dups_loop(acc, dups, map_keys(dups))
    else:
        cr = bytes_find_byte(raw, pos, 13)
        eol = (cr if ((cr >= 0) and (cr < n)) else n)
        next_pos = al_wrap((eol + 2))
        if ((eol < n) and
            ((al_wrap((eol + 1)) >= n) or (not al_num_eq(al_at(raw, al_wrap((eol + 1))), 10)))):
            return None
        elif al_num_eq(eol, pos):
            return acr_http_parse__parse_headers_loop(raw, next_pos, n, acc, dups, reject_dup_host)
        else:
            colon = bytes_find_byte(raw, pos, 58)
            k = (
                acr_http_parse__parse_header_name(raw, pos, colon)
                if ((colon > pos) and (colon < eol))
                else None
            )
            if ((k is None) or (not al_truthy(acr_http_parse__fast_no_ctl_p(raw, al_wrap((colon + 1)), eol)))):
                return None
            else:
                vlo = acr_http_parse__fast_trim_left(raw, al_wrap((colon + 1)), eol)
                vhi = acr_http_parse__fast_trim_right(raw, vlo, eol)
                v = ("" if (vlo >= vhi) else ("keep-alive" if (al_equal(k, "connection") and
                    al_num_eq(al_wrap((vhi - vlo)), 10) and
                    al_truthy(string_eq_at(raw, vlo, "keep-alive"))) else ("close" if (al_equal(k, "connection") and
                    al_num_eq(al_wrap((vhi - vlo)), 5) and
                    al_truthy(string_eq_at(raw, vlo, "close"))) else al_sub(raw, vlo, vhi))))
                if (acc.get(k) is None):
                    return acr_http_parse__parse_headers_loop(raw, next_pos, n, map_put(acc, k, v), dups, reject_dup_host)
                elif (al_truthy(reject_dup_host) and al_equal(k, "host")):
                    return None
                else:
                    extras = ({} if (dups is None) else dups)
                    return acr_http_parse__parse_headers_loop(raw, next_pos, n, acc, map_put(extras, k, cons(v, extras.get(k))), reject_dup_host)

# Returns a canonical static method string when raw[lo..hi) matches a common HTTP method.
# local
def acr_http_parse__intern_method(raw: str, lo: int, hi: int) -> str:
    n = al_wrap((hi - lo))
    if (al_num_eq(n, 3) and al_truthy(string_eq_at(raw, lo, "GET"))):
        return "GET"
    elif (al_num_eq(n, 4) and al_truthy(string_eq_at(raw, lo, "POST"))):
        return "POST"
    elif (al_num_eq(n, 4) and al_truthy(string_eq_at(raw, lo, "HEAD"))):
        return "HEAD"
    elif (al_num_eq(n, 3) and al_truthy(string_eq_at(raw, lo, "PUT"))):
        return "PUT"
    elif (al_num_eq(n, 6) and al_truthy(string_eq_at(raw, lo, "DELETE"))):
        return "DELETE"
    else:
        return al_sub(raw, lo, hi)

# Returns the canonical static string for common HTTP methods so router dispatch matches by pointer identity.
def acr_http_parse__http_intern_method(m: str) -> str:
    if al_equal(m, "GET"):
        return "GET"
    elif al_equal(m, "POST"):
        return "POST"
    elif al_equal(m, "HEAD"):
        return "HEAD"
    elif al_equal(m, "PUT"):
        return "PUT"
    elif al_equal(m, "DELETE"):
        return "DELETE"
    else:
        return m

# Exported exact RFC 9112 CTL check over s[lo..hi) (cold fallback when inline SWAR check sees non-visible bytes).
def acr_http_parse__http_no_ctl_p(s: str, lo: int, hi: int) -> bool:
    return acr_http_parse__no_ctl_loop(s, lo, hi)

# Exported OWS left trim over s[lo..hi) (cold fallback for multi-space or HTAB values).
def acr_http_parse__http_trim_left(s: str, lo: int, hi: int) -> int:
    return acr_http_parse__trim_left_idx(s, lo, hi)

# Exported OWS right trim over s[lo..hi) (cold fallback for trailing OWS values).
def acr_http_parse__http_trim_right(s: str, lo: int, hi: int) -> int:
    return acr_http_parse__trim_right_idx(s, lo, hi)

# Exported common prefix length over a[i..n) and b[i..n) (cold fallback when last byte of varied value matches).
def acr_http_parse__http_common_prefix_len(a: str, b: str, i: int, n: int) -> int:
    return acr_http_parse__common_prefix_len(a, b, i, n)

# Returns a canonical static HTTP version string when raw[lo..hi) matches HTTP/1.1 or HTTP/1.0.
# local
def acr_http_parse__intern_version(raw: str, lo: int, hi: int) -> str:
    n = al_wrap((hi - lo))
    if (al_num_eq(n, 8) and al_truthy(string_eq_at(raw, lo, "HTTP/1.1"))):
        return "HTTP/1.1"
    elif (al_num_eq(n, 8) and al_truthy(string_eq_at(raw, lo, "HTTP/1.0"))):
        return "HTTP/1.0"
    else:
        return al_sub(raw, lo, hi)

# Returns t if raw[lo..hi) is "HTTP/1." followed by a single minor-version digit.
# local
def acr_http_parse__http1_version_range_p(raw: str, lo: int, hi: int) -> bool:
    return (
        (
            (lambda d: (al_bool((d >= 48)) and al_bool((d <= 57))))(al_at(raw, al_wrap((lo + 7))))
            if al_truthy(string_eq_at(raw, lo, "HTTP/1."))
            else None
        )
        if al_num_eq(al_wrap((hi - lo)), 8)
        else None
    )

# Validate the bounded request target while finding its first '?'. Return end when there is no query.
# local
def acr_http_parse__request_query_offset(raw: str, pos: int, end: int) -> int:
    if (pos >= end):
        return end
    else:
        b = al_at(raw, pos)
        if ((b <= 32) or al_num_eq(b, 127)):
            return -1
        elif al_num_eq(b, 63):
            if al_truthy(acr_http_parse__atom_loop(raw, al_wrap((pos + 1)), end)):
                return pos
            else:
                return -1
        else:
            return acr_http_parse__request_query_offset(raw, al_wrap((pos + 1)), end)

# Returns old when raw[lo..hi) repeats its bytes, else a fresh copy of that range, so a request target that
# repeats the previous one on the connection shares its string and needs no record update.
# local
def acr_http_parse__reuse_range(raw: str, lo: int, hi: int, old: str) -> str:
    if (al_num_eq(al_len(old), al_wrap((hi - lo))) and al_truthy(string_eq_at(raw, lo, old))):
        return old
    else:
        return al_sub(raw, lo, hi)

# The fixed-width HTTP version places the second space without scanning the target twice.
# Common methods prove their token by matching the literal; other methods still need validation.
# old-path and old-query are the previous request's target parts ("" when none), reused when repeated.
# local
def acr_http_parse__parse_request_line_range(raw: str, start: int, n: int, old_path: str, old_query: str) -> AcrHttpParse__ReqLine:
    known = ("GET" if al_truthy(string_eq_at(raw, start, "GET ")) else ("POST" if al_truthy(string_eq_at(raw, start, "POST ")) else ("HEAD" if al_truthy(string_eq_at(raw, start, "HEAD ")) else ("PUT" if al_truthy(string_eq_at(raw, start, "PUT ")) else None))))
    sp1 = (bytes_find_byte(raw, start, 32) if (known is None) else al_wrap((start + al_len(known))))
    tlo = al_wrap((sp1 + 1))
    sp2 = al_wrap((n - 9))
    if (not ((sp1 > start) and
        (tlo < sp2) and
        al_num_eq(al_at(raw, sp2), 32) and
        (al_truthy(known) or al_truthy(acr_http_parse__token_range_p(raw, start, sp1))) and
        al_truthy(acr_http_parse__http1_version_range_p(raw, al_wrap((sp2 + 1)), n)))):
        return [sym("err"), "bad request line", "", "", ""]
    else:
        qidx = acr_http_parse__request_query_offset(raw, tlo, sp2)
        if (qidx < 0):
            return [sym("err"), "bad request line", "", "", ""]
        else:
            return [
                sym("ok"),
                (acr_http_parse__intern_method(raw, start, sp1) if (known is None) else known),
                acr_http_parse__reuse_range(raw, tlo, qidx, old_path),
                (
                    ""
                    if al_num_eq(qidx, sp2)
                    else acr_http_parse__reuse_range(raw, al_wrap((qidx + 1)), sp2, old_query)
                ),
                (lambda __xar_k: ("HTTP/1.1" if al_equal(__xar_k, 49) else ("HTTP/1.0" if al_equal(__xar_k, 48) else al_sub(raw, al_wrap((sp2 + 1)), n))))(al_at(raw, al_wrap((n - 1))))
            ]

# Returns t if s[lo..hi) is an exact 3-digit HTTP status code in 100..999.
# local
def acr_http_parse__status_code_digits_p(s: str, lo: int, hi: int) -> bool:
    return (
        (
            lambda d0, d1, d2:
                (
                    al_bool((d0 >= 49)) and
                    (
                        al_bool((d0 <= 57)) and
                        (
                            al_bool((d1 >= 48)) and
                            (al_bool((d1 <= 57)) and (al_bool((d2 >= 48)) and al_bool((d2 <= 57))))
                        )
                    )
                )
        )(al_at(s, lo), al_at(s, al_wrap((lo + 1))), al_at(s, al_wrap((lo + 2))))
        if al_num_eq(al_wrap((hi - lo)), 3)
        else None
    )

# Parses an HTTP/1.x status line strictly into #('ok version status reason) or #('err detail 0 "").
def acr_http_parse__parse_status_line(line: str) -> AcrHttpParse__StatusLine:
    n = al_len(line)
    sp1 = bytes_find_byte(line, 0, 32)
    if ((sp1 <= 0) or (not al_truthy(acr_http_parse__http1_version_range_p(line, 0, sp1)))):
        return [sym("err"), "bad status line", 0, ""]
    else:
        sp2 = bytes_find_byte(line, al_wrap((sp1 + 1)), 32)
        code_lo = al_wrap((sp1 + 1))
        code_hi = (sp2 if (sp2 >= 0) else n)
        rlo = (al_wrap((sp2 + 1)) if (sp2 >= 0) else n)
        if ((not al_truthy(acr_http_parse__status_code_digits_p(line, code_lo, code_hi))) or
            (not al_truthy(acr_http_parse__no_ctl_loop(line, rlo, n)))):
            return [sym("err"), "invalid status code", 0, ""]
        else:
            code = al_wrap((al_wrap((al_wrap((al_at(line, code_lo) - 48)) * 100)) + al_wrap((al_wrap((al_wrap((al_at(line, al_wrap((code_lo + 1))) - 48)) * 10)) + al_wrap((al_at(line, al_wrap((code_lo + 2))) - 48))))))
            return [
                sym("ok"),
                acr_http_parse__intern_version(line, 0, sp1),
                code,
                (al_sub(line, rlo, n) if (rlo < n) else "")
            ]

# Scans comma-separated HTTP header tokens in val[pos..n) for an exact case-insensitive match to target-lower.
# local
def acr_http_parse__header_has_token_ci_loop(val: str, pos: int, n: int, target_lower: str) -> bool:
    if (pos >= n):
        return None
    else:
        comma = bytes_find_byte(val, pos, 44)
        seg_end = (comma if (comma >= 0) else n)
        lo = acr_http_parse__trim_left_idx(val, pos, seg_end)
        hi = acr_http_parse__trim_right_idx(val, lo, seg_end)
        if al_truthy(acr_http_parse__eq_ci_slice_p(val, lo, hi, target_lower)):
            return True
        elif (comma < 0):
            return None
        else:
            return acr_http_parse__header_has_token_ci_loop(val, al_wrap((comma + 1)), n, target_lower)

# Returns t if comma-separated HTTP header value val contains exact token target-lower (case-insensitive).
# local
def acr_http_parse__header_has_token_ci_p(val: str, target_lower: str) -> bool:
    return acr_http_parse__header_has_token_ci_loop(val, 0, al_len(val), target_lower)

# Determines whether an HTTP connection should be kept alive given version and lowercased headers.
# local
def acr_http_parse__should_keep_alive_p(version: str, headers: AcrHttpParse__HttpHeaders) -> bool:
    conn0 = headers.get("connection")
    conn = (conn0 if stringp(conn0) else "")
    if ((conn is None) or al_num_eq(al_len(conn), 0)):
        return al_bool((not al_equal(version, "HTTP/1.0")))
    elif (al_equal(conn, "keep-alive") or al_equal(conn, "Keep-Alive")):
        return True
    elif (al_equal(conn, "close") or al_equal(conn, "Close")):
        return None
    elif al_truthy(acr_http_parse__header_has_token_ci_p(conn, "close")):
        return None
    elif al_equal(version, "HTTP/1.0"):
        return acr_http_parse__header_has_token_ci_p(conn, "keep-alive")
    else:
        return True

# Accepts URI unreserved and sub-delimiter bytes (ALPHA, DIGIT, -._~ and !$&'()*+,;=), tested by byte range;
# duplicate Host lines are rejected separately.
# local
def acr_http_parse__host_name_byte_p(b: int) -> bool:
    if (b >= 97):
        return (al_bool((b <= 122)) or al_bool(al_num_eq(b, 126)))
    elif (b >= 65):
        return (al_bool((b <= 90)) or al_bool(al_num_eq(b, 95)))
    elif (b >= 48):
        return (al_bool((b <= 57)) or (al_bool(al_num_eq(b, 59)) or al_bool(al_num_eq(b, 61))))
    else:
        return (
            al_bool(al_num_eq(b, 45)) or
            (
                al_bool(al_num_eq(b, 46)) or
                (
                    al_bool(al_num_eq(b, 33)) or
                    (al_bool(al_num_eq(b, 36)) or (al_bool((b >= 38)) and al_bool((b <= 44))))
                )
            )
        )

# Validates a URI registered name in place, including well-formed percent escapes.
# local
def acr_http_parse__host_name_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        b = al_at(s, i)
        if al_truthy(acr_http_parse__host_name_byte_p(b)):
            return acr_http_parse__host_name_loop(s, al_wrap((i + 1)), n)
        elif al_num_eq(b, 37):
            return (
                (
                    (
                        acr_http_parse__host_name_loop(s, al_wrap((i + 3)), n)
                        if (acr_http_parse__hex_digit_val(al_at(s, al_wrap((i + 2)))) >= 0)
                        else None
                    )
                    if (acr_http_parse__hex_digit_val(al_at(s, al_wrap((i + 1)))) >= 0)
                    else None
                )
                if (al_wrap((i + 2)) < n)
                else None
            )
        else:
            return None

# Checks a URI port's decimal syntax without imposing a machine-integer limit on the grammar.
# local
def acr_http_parse__host_port_loop(s: str, i: int, n: int) -> bool:
    return (
        True
        if (i >= n)
        else (
            lambda b:
                (
                    (acr_http_parse__host_port_loop(s, al_wrap((i + 1)), n) if (b <= 57) else None)
                    if (b >= 48)
                    else None
                )
        )(al_at(s, i))
    )

# Checks the nonempty address suffix of an IPvFuture literal.
# local
def acr_http_parse__host_future_address_loop(s: str, i: int, end: int) -> bool:
    return (
        True
        if (i >= end)
        else (
            lambda b:
                (
                    acr_http_parse__host_future_address_loop(s, al_wrap((i + 1)), end)
                    if al_truthy(al_or(acr_http_parse__host_name_byte_p(b), lambda: al_bool(al_num_eq(b, 58))))
                    else None
                )
        )(al_at(s, i))
    )

# Checks the hex version before the separating dot in a bracketed IPvFuture literal.
# local
def acr_http_parse__host_future_version_loop(s: str, i: int, end: int) -> bool:
    return (
        (
            lambda b:
                (acr_http_parse__host_future_version_loop(s, al_wrap((i + 1)), end) if (acr_http_parse__hex_digit_val(b) >= 0) else ((
                    (
                        acr_http_parse__host_future_address_loop(s, al_wrap((i + 1)), end)
                        if (al_wrap((i + 1)) < end)
                        else None
                    )
                    if (i > 2)
                    else None
                ) if al_num_eq(b, 46) else None))
        )(al_at(s, i))
        if (i < end)
        else None
    )

# Reuses TLS's IPv6 parser via exact IP identity matching rather than accepting malformed literals.
# local
def acr_http_parse__host_ip_literal_p(s: str, end: int) -> bool:
    first = al_at(s, 1)
    if (al_num_eq(first, 86) or al_num_eq(first, 118)):
        return acr_http_parse__host_future_version_loop(s, 2, end)
    else:
        literal = al_sub(s, 0, al_wrap((end + 1)))
        return (
            tls.acr_tls_hostname_match(literal, [literal], "", True)
            if (bytes_find_byte(literal, 1, 58) >= 0)
            else None
        )

# Detects an explicit target authority, for which an empty Host field is not valid.
# local
def acr_http_parse__target_authority_p(method: str, path: str) -> bool:
    return (
        True
        if al_equal(method, "CONNECT")
        else (
            (
                lambda colon:
                    (
                        lambda first:
                            (
                                (
                                    (al_bool((first < al_len(path))) and al_bool((not al_num_eq(al_at(path, first), 47))))
                                    if al_truthy(string_eq_at(path, colon, "://"))
                                    else None
                                )
                                if (colon > 0)
                                else None
                            )
                    )(al_wrap((colon + 3)))
            )(bytes_find_byte(path, 0, 58))
            if (not al_truthy(acr_http_parse__starts_with_p(path, "/")))
            else None
        )
    )

# t when this request's Host value is nonempty and equals the one of pr, the previous request accepted on the
# connection: request-host-ok-p already validated those bytes, and a nonempty value's validity depends on
# them alone, so a client repeating its Host is not validated again on every request.
# local
def acr_http_parse__host_repeats_p(pr: AcrHttpParse__HttpParseReq | None, headers: AcrHttpParse__HttpHeaders) -> bool:
    if (pr is None):
        return None
    else:
        h = headers.get("host")
        ph = pr.get(sym(":headers")).get("host")
        return (stringp(h) and (stringp(ph) and (al_bool((al_len(h) > 0)) and al_equal(h, ph))))

# Validates the single Host field. HTTP/1.0 may omit it, and a target with no authority
# may carry an explicitly empty value. The header parser has already removed outer OWS.
# local
def acr_http_parse__request_host_ok_p(version: str, method: str, path: str, headers: AcrHttpParse__HttpHeaders) -> bool:
    host = headers.get("host")
    if (not stringp(host)):
        if (host is None):
            return al_equal(version, "HTTP/1.0")
        else:
            return None
    else:
        n = al_len(host)
        if al_num_eq(n, 0):
            return al_bool((not al_truthy(acr_http_parse__target_authority_p(method, path))))
        elif al_num_eq(al_at(host, 0), 91):
            end = bytes_find_byte(host, 1, 93)
            after = al_wrap((end + 1))
            return (
                (
                    (
                        True
                        if al_num_eq(after, n)
                        else (
                            acr_http_parse__host_port_loop(host, al_wrap((after + 1)), n)
                            if al_num_eq(al_at(host, after), 58)
                            else None
                        )
                    )
                    if al_truthy(acr_http_parse__host_ip_literal_p(host, end))
                    else None
                )
                if (end > 1)
                else None
            )
        else:
            colon = bytes_find_byte(host, 0, 58)
            end = (n if (colon < 0) else colon)
            return (
                (
                    (True if al_num_eq(end, n) else acr_http_parse__host_port_loop(host, al_wrap((end + 1)), n))
                    if al_truthy(acr_http_parse__host_name_loop(host, 0, end))
                    else None
                )
                if (end > 0)
                else None
            )

# Gather loop for read-header-range: accumulates chunks in O(N) and probes only (tail + chunk) for "\r\n\r\n".
# local
# !caps: !io
def acr_http_parse__read_header_range_gather(fd: int, parts: list[str], pending: int, tail_2: str, max_bytes: int, timeout_ms: int) -> tuple[str, str, int, int]:
    if (pending >= al_wrap((max_bytes + 4))):
        return [sym("too-large"), "header too large", 0, 0]
    else:
        rem = al_wrap((al_wrap((max_bytes + 4)) - pending))
        want = (rem if (rem < 4096) else 4096)
        chunk = net.acr_tcp_read_opt(fd, want, timeout_ms)
        if (chunk is None):
            return [sym("timeout"), "header read timeout", 0, 0]
        elif al_num_eq(al_len(chunk), 0):
            if al_num_eq(pending, 0):
                return [sym("eof"), "clean eof", 0, 0]
            else:
                return [sym("eof-partial"), "unexpected eof in headers", 0, 0]
        else:
            probe = (chunk if al_num_eq(al_len(tail_2), 0) else (tail_2 + chunk))
            k = string_find(probe, "\r\n\r\n", 0)
            next_parts = cons(chunk, parts)
            next_pending = al_wrap((pending + al_len(chunk)))
            if (k >= 0):
                idx = al_wrap((al_wrap((pending - al_len(tail_2))) + k))
                if (idx > max_bytes):
                    return [sym("too-large"), "header too large", 0, 0]
                else:
                    return [sym("ok"), acr_http_parse__dl_join(next_parts), idx, 0]
            else:
                return acr_http_parse__read_header_range_gather(fd, next_parts, next_pending, tls_tail(probe, 3), max_bytes, timeout_ms)

# Finds the delimiter from a pipeline cursor without copying the head. Multi-chunk reads accumulate
# linearly via chunk lists and join once when "\r\n\r\n" arrives.
# local
# !caps: !io
def acr_http_parse__read_header_range(fd: int, buf: str, start: int, max_bytes: int, timeout_ms: int, scan_from: int) -> tuple[str, str, int, int]:
    blen = al_len(buf)
    pending = al_wrap((blen - start))
    idx = (-1 if al_num_eq(pending, 0) else string_find(buf, "\r\n\r\n", scan_from))
    if (idx >= 0):
        if (al_wrap((idx - start)) > max_bytes):
            return [sym("too-large"), "header too large", 0, 0]
        else:
            return [sym("ok"), buf, idx, start]
    elif (pending >= al_wrap((max_bytes + 4))):
        return [sym("too-large"), "header too large", 0, 0]
    elif al_num_eq(pending, 0):
        return acr_http_parse__read_header_range_gather(fd, None, 0, "", max_bytes, timeout_ms)
    else:
        head_2 = (buf if al_num_eq(start, 0) else al_sub(buf, start, blen))
        return acr_http_parse__read_header_range_gather(fd, [head_2], pending, tls_tail(head_2, 3), max_bytes, timeout_ms)

# Extracts the body or pipeline bytes after the delimiter, sharing the empty string when possible.
# local
def acr_http_parse__after_header(buf: str, idx: int) -> str:
    start = al_wrap((idx + 4))
    n = al_len(buf)
    if al_num_eq(start, n):
        return ""
    else:
        return al_sub(buf, start, n)

# Materializes both parts for consumers that need an independent header string.
# !caps: !io
def acr_http_parse__read_header_block(fd: int, buf: str, max_bytes: int, timeout_ms: int, scan_from: int) -> AcrHttpParse__RdRes:
    hr = acr_http_parse__read_header_range(fd, buf, 0, max_bytes, timeout_ms, scan_from)
    if al_eq(al_at(hr, 0), sym("ok")):
        return [
            sym("ok"),
            al_sub((al_at(hr, 1)), 0, al_at(hr, 2)),
            acr_http_parse__after_header(al_at(hr, 1), al_at(hr, 2))
        ]
    else:
        return [al_at(hr, 0), al_at(hr, 1), ""]

# Reads remaining bytes into reversed chunk list until exactly want bytes are collected.
# local
# !caps: !io
def acr_http_parse__read_exact_loop(fd: int, want: int, got: int, timeout_ms: int, chunks: list[str]) -> AcrHttpParse__RdRes:
    if (got >= want):
        return [sym("ok"), bytes_concat(reverse(chunks)), ""]
    else:
        rem = al_wrap((want - got))
        ask = (rem if (rem < 16384) else 16384)
        chunk = net.acr_tcp_read_opt(fd, ask, timeout_ms)
        if ((chunk is None) or al_num_eq(al_len(chunk), 0)):
            return [sym("err"), "unexpected eof or timeout reading body", ""]
        else:
            return acr_http_parse__read_exact_loop(fd, want, al_wrap((got + al_len(chunk))), timeout_ms, cons(chunk, chunks))

# Reads exactly want bytes starting from buf then fd, returning #('ok body rest-buf) or #('err detail "").
# local
# !caps: !io
def acr_http_parse__read_exact_body(fd: int, buf: str, want: int, timeout_ms: int) -> AcrHttpParse__RdRes:
    blen = al_len(buf)
    if (want <= 0):
        return [sym("ok"), "", buf]
    elif (blen >= want):
        return [sym("ok"), al_sub(buf, 0, want), al_sub(buf, want, blen)]
    elif al_num_eq(blen, 0):
        return acr_http_parse__read_exact_loop(fd, want, 0, timeout_ms, None)
    else:
        return acr_http_parse__read_exact_loop(fd, want, blen, timeout_ms, [buf])

# Gather loop for read-line-crlf: accumulates chunks in O(N) and probes only (tail + chunk) for "\r\n".
# local
# !caps: !io
def acr_http_parse__read_line_crlf_gather(fd: int, parts: list[str], total: int, tail_2: str, max_line: int, timeout_ms: int) -> AcrHttpParse__RdRes:
    if (total >= al_wrap((max_line + 2))):
        return [sym("err"), "line too long", ""]
    else:
        rem = al_wrap((al_wrap((max_line + 2)) - total))
        want = (rem if (rem < 1024) else 1024)
        chunk = net.acr_tcp_read_opt(fd, want, timeout_ms)
        if ((chunk is None) or al_num_eq(al_len(chunk), 0)):
            return [sym("err"), "unexpected eof or timeout reading line", ""]
        else:
            probe = (chunk if al_num_eq(al_len(tail_2), 0) else (tail_2 + chunk))
            k = string_find(probe, "\r\n", 0)
            next_parts = cons(chunk, parts)
            next_total = al_wrap((total + al_len(chunk)))
            if (k >= 0):
                idx = al_wrap((al_wrap((total - al_len(tail_2))) + k))
                if (idx > max_line):
                    return [sym("err"), "line too long", ""]
                else:
                    joined = acr_http_parse__dl_join(next_parts)
                    return [sym("ok"), al_sub(joined, 0, idx), al_sub(joined, al_wrap((idx + 2)), al_len(joined))]
            else:
                return acr_http_parse__read_line_crlf_gather(fd, next_parts, next_total, tls_tail(probe, 1), max_line, timeout_ms)

# Reads bytes until "\r\n" (bounded by max-line), returning #('ok line rest-buf) or #('err detail "").
# local
# !caps: !io
def acr_http_parse__read_line_crlf(fd: int, buf: str, max_line: int, timeout_ms: int, scan_from: int) -> AcrHttpParse__RdRes:
    idx = string_find(buf, "\r\n", scan_from)
    if (idx >= 0):
        if (idx > max_line):
            return [sym("err"), "line too long", ""]
        else:
            return [sym("ok"), al_sub(buf, 0, idx), al_sub(buf, al_wrap((idx + 2)), al_len(buf))]
    else:
        blen = al_len(buf)
        if (blen >= al_wrap((max_line + 2))):
            return [sym("err"), "line too long", ""]
        elif al_num_eq(blen, 0):
            return acr_http_parse__read_line_crlf_gather(fd, None, 0, "", max_line, timeout_ms)
        else:
            return acr_http_parse__read_line_crlf_gather(fd, [buf], blen, tls_tail(buf, 1), max_line, timeout_ms)

# Validates one non-empty chunked trailer line (RFC 9112 7.1.2): token name before ':',
# no CTL bytes in value, and no forbidden framing/routing fields (Content-Length, Transfer-Encoding, Host).
# local
def acr_http_parse__trailer_line_ok_p(line: str) -> bool:
    n = al_len(line)
    colon = bytes_find_byte(line, 0, 58)
    return (
        (
            (
                (
                    al_bool((not al_truthy(acr_http_parse__eq_ci_slice_p(line, 0, colon, "content-length")))) and
                    (
                        al_bool((not al_truthy(acr_http_parse__eq_ci_slice_p(line, 0, colon, "transfer-encoding")))) and
                        al_bool((not al_truthy(acr_http_parse__eq_ci_slice_p(line, 0, colon, "host"))))
                    )
                )
                if al_truthy(acr_http_parse__no_ctl_loop(line, al_wrap((colon + 1)), n))
                else None
            )
            if al_truthy(acr_http_parse__token_range_p(line, 0, colon))
            else None
        )
        if (colon > 0)
        else None
    )

# Consumes trailing chunked headers until an empty CRLF line, returning #('ok "" rest-buf) or #('err detail "").
# Rejects non-header, obs-fold, CTL-bearing, or forbidden framing trailer lines.
# local
# !caps: !io
def acr_http_parse__consume_trailers(fd: int, buf: str, timeout_ms: int, max_lines: int) -> AcrHttpParse__RdRes:
    if (max_lines <= 0):
        return [sym("err"), "too many trailer lines", ""]
    else:
        lr = acr_http_parse__read_line_crlf(fd, buf, 8192, timeout_ms, 0)
        if (not al_eq(al_at(lr, 0), sym("ok"))):
            return lr
        else:
            line = al_at(lr, 1)
            rest = al_at(lr, 2)
            if al_num_eq(al_len(line), 0):
                return [sym("ok"), "", rest]
            elif (not al_truthy(acr_http_parse__trailer_line_ok_p(line))):
                return [sym("err"), "invalid trailer line", ""]
            else:
                return acr_http_parse__consume_trailers(fd, rest, timeout_ms, al_wrap((max_lines - 1)))

# Packed initial chunked amplification budget: (65536 chunks << 20) | 65536 cumulative extension bytes.
# local
def acr_http_parse__chunk_budget_init() -> int:
    return 68719542272

# Reads HTTP/1.1 chunked body from buf[pos..) and fd in O(wire) time with packed chunk-count (<= 65536) and
# cumulative extension-byte (<= 64 KiB) bounds; advances cursor pos in place without copying the unread remainder.
# local
# !caps: !io
def acr_http_parse__read_chunked_bounded(fd: int, buf: str, pos: int, max_body: int, timeout_ms: int, total: int, budget: int, parts: list[str]) -> AcrHttpParse__RdRes:
    blen = al_len(buf)
    eol = string_find(buf, "\r\n", pos)
    if (eol < 0):
        lr = acr_http_parse__read_line_crlf(fd, (buf if al_num_eq(pos, 0) else al_sub(buf, pos, blen)), 1024, timeout_ms, 0)
        if (not al_eq(al_at(lr, 0), sym("ok"))):
            return lr
        else:
            return acr_http_parse__read_chunked_bounded(fd, (al_at(lr, 1) + "\r\n" + al_at(lr, 2)), 0, max_body, timeout_ms, total, budget, parts)
    elif (al_wrap((eol - pos)) > 1024):
        return [sym("err"), "line too long", ""]
    else:
        pos1 = al_wrap((eol + 2))
        chunks_left = (budget >> 20)
        ext_left = (budget & 1048575)
        sz, elen = acr_http_parse__parse_hex_int_ext_range(buf, pos, eol)
        if (sz < 0):
            return [sym("err"), "invalid chunk size", ""]
        elif (elen > ext_left):
            return [sym("err"), "chunk extensions too large", ""]
        elif al_num_eq(sz, 0):
            tr = acr_http_parse__consume_trailers(fd, ("" if al_num_eq(pos1, blen) else al_sub(buf, pos1, blen)), timeout_ms, 64)
            if (not al_eq(al_at(tr, 0), sym("ok"))):
                return tr
            else:
                return [sym("ok"), bytes_concat(reverse(parts)), al_at(tr, 2)]
        elif (chunks_left <= 0):
            return [sym("err"), "too many chunks", ""]
        elif (sz > al_wrap((1152921504606846973 - total))):
            return [sym("err"), "chunk size overflow", ""]
        elif (sz > al_wrap((max_body - total))):
            return [sym("body-too-large"), "chunked body too large", ""]
        elif ((al_wrap((blen - pos1)) >= 2) and (sz <= al_wrap((al_wrap((blen - pos1)) - 2)))):
            dend = al_wrap((pos1 + sz))
            if (al_num_eq(al_at(buf, dend), 13) and al_num_eq(al_at(buf, al_wrap((dend + 1))), 10)):
                return acr_http_parse__read_chunked_bounded(fd, buf, al_wrap((dend + 2)), max_body, timeout_ms, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576)) - elen)), cons(al_sub(buf, pos1, dend), parts))
            else:
                return [sym("err"), "missing chunk CRLF", ""]
        else:
            br = acr_http_parse__read_exact_body(fd, ("" if al_num_eq(pos1, blen) else al_sub(buf, pos1, blen)), al_wrap((sz + 2)), timeout_ms)
            if (not al_eq(al_at(br, 0), sym("ok"))):
                return br
            else:
                chunk_wire = al_at(br, 1)
                if (not al_truthy(string_eq_at(chunk_wire, sz, "\r\n"))):
                    return [sym("err"), "missing chunk CRLF", ""]
                else:
                    return acr_http_parse__read_chunked_bounded(fd, al_at(br, 2), 0, max_body, timeout_ms, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576)) - elen)), cons(al_sub(chunk_wire, 0, sz), parts))

# Reads HTTP/1.1 chunked transfer-encoded body chunks, returning #('ok body rest-buf),
# #('body-too-large detail ""), or #('err detail ""). Checks 61-bit sum wrap before max-body - total.
# local
# !caps: !io
def acr_http_parse__read_chunked_loop(fd: int, buf: str, max_body: int, timeout_ms: int, total: int, parts: list[str]) -> AcrHttpParse__RdRes:
    return acr_http_parse__read_chunked_bounded(fd, buf, 0, max_body, timeout_ms, total, acr_http_parse__chunk_budget_init(), parts)

# Reads all remaining bytes from fd until clean EOF, allowing up to max-body bytes inclusively.
# !caps: !io
def acr_http_parse__read_until_eof_loop(fd: int, max_body: int, timeout_ms: int, total: int, chunks: list[str]) -> AcrHttpParse__RdRes:
    if (total > max_body):
        return [sym("err"), "body too large", ""]
    else:
        rem = al_wrap((max_body - total))
        ask = (al_wrap((rem + 1)) if (rem < 16383) else 16384)
        chunk = net.acr_tcp_read_opt(fd, ask, timeout_ms)
        if (chunk is None):
            return [sym("err"), "timeout reading body", ""]
        elif al_num_eq(al_len(chunk), 0):
            return [sym("ok"), bytes_concat(reverse(chunks)), ""]
        elif (al_len(chunk) > rem):
            return [sym("err"), "body too large", ""]
        else:
            return acr_http_parse__read_until_eof_loop(fd, max_body, timeout_ms, al_wrap((total + al_len(chunk))), cons(chunk, chunks))

# Splits buf at the header delimiter offset idx, refusing a header block longer than max-bytes.
# local
def acr_http_parse__tls_header_split(conn: tls.Tlsconnection, buf: str, idx: int, max_bytes: int) -> AcrHttpParse__TlsHdrRes:
    if (idx > max_bytes):
        return AcrHttpParse__TlsHdrErr(conn, sym("too-large"), "header too large")
    else:
        after = al_wrap((idx + 4))
        blen = al_len(buf)
        return AcrHttpParse__TlsHdrOk(
            conn,
            al_sub(buf, 0, idx),
            ("" if al_num_eq(after, blen) else al_sub(buf, after, blen))
        )

# Reads bytes over TLS until "\r\n\r\n" is found (bounded by max-bytes), returning TlsHdrRes.
# !caps: !io
def acr_http_parse__tls_read_header_block(conn: tls.Tlsconnection, buf: str, max_bytes: int, timeout_ms: int, scan_from: int) -> AcrHttpParse__TlsHdrRes:
    blen = al_len(buf)
    idx = (-1 if al_num_eq(blen, 0) else string_find(buf, "\r\n\r\n", scan_from))
    if (idx >= 0):
        return acr_http_parse__tls_header_split(conn, buf, idx, max_bytes)
    elif (blen >= al_wrap((max_bytes + 4))):
        return AcrHttpParse__TlsHdrErr(conn, sym("too-large"), "header too large")
    else:
        g = tls_gather_delim(
            conn,
            (None if al_num_eq(blen, 0) else [buf]),
            blen,
            tls_tail(buf, 3),
            "\r\n\r\n",
            al_wrap((max_bytes + 4)),
            timeout_ms
        )
        tag = al_at(g, 0)
        c1 = al_at(g, 1)
        if al_eq(tag, sym("ok")):
            return acr_http_parse__tls_header_split(c1, al_at(g, 2), al_at(g, 3), max_bytes)
        elif al_eq(tag, sym("cap")):
            return AcrHttpParse__TlsHdrErr(c1, sym("too-large"), "header too large")
        elif al_eq(tag, sym("timeout")):
            return AcrHttpParse__TlsHdrErr(c1, sym("timeout"), "header read timeout")
        elif al_num_eq(al_at(g, 3), 0):
            return AcrHttpParse__TlsHdrErr(c1, sym("eof"), "clean eof")
        else:
            return AcrHttpParse__TlsHdrErr(c1, sym("eof-partial"), "unexpected eof in headers")

# Reads remaining TLS bytes into reversed chunk list until at least want bytes are collected.
# local
# !caps: !io
def acr_http_parse__tls_read_exact_loop(conn: tls.Tlsconnection, want: int, got: int, timeout_ms: int, chunks: list[str]) -> AcrHttpParse__TlsBufRes:
    if (got >= want):
        joined = bytes_concat(reverse(chunks))
        jlen = al_len(joined)
        return AcrHttpParse__TlsBufOk(
            conn,
            al_sub(joined, 0, want),
            ("" if al_num_eq(jlen, want) else al_sub(joined, want, jlen))
        )
    else:
        rd = tls_read_chunk(conn, timeout_ms)
        if (rd is None):
            return AcrHttpParse__TlsBufErr(conn, "unexpected eof or timeout reading body")
        elif al_num_eq(al_len(tail(rd)), 0):
            return AcrHttpParse__TlsBufErr(head(rd), "unexpected eof reading body")
        else:
            return acr_http_parse__tls_read_exact_loop(head(rd), want, al_wrap((got + al_len(tail(rd)))), timeout_ms, cons(tail(rd), chunks))

# Reads exactly want bytes starting from buf then TLS connection conn, preserving excess bytes.
# !caps: !io
def acr_http_parse__tls_read_exact_body(conn: tls.Tlsconnection, buf: str, want: int, timeout_ms: int) -> AcrHttpParse__TlsBufRes:
    blen = al_len(buf)
    if (want <= 0):
        return AcrHttpParse__TlsBufOk(conn, "", buf)
    elif (blen >= want):
        return AcrHttpParse__TlsBufOk(conn, al_sub(buf, 0, want), al_sub(buf, want, blen))
    elif al_num_eq(blen, 0):
        return acr_http_parse__tls_read_exact_loop(conn, want, 0, timeout_ms, None)
    else:
        return acr_http_parse__tls_read_exact_loop(conn, want, blen, timeout_ms, [buf])

# Splits buf at the CRLF offset idx, refusing a line longer than max-line.
# local
def acr_http_parse__tls_line_split(conn: tls.Tlsconnection, buf: str, idx: int, max_line: int) -> AcrHttpParse__TlsBufRes:
    if (idx > max_line):
        return AcrHttpParse__TlsBufErr(conn, "line too long")
    else:
        return AcrHttpParse__TlsBufOk(conn, al_sub(buf, 0, idx), al_sub(buf, al_wrap((idx + 2)), al_len(buf)))

# Reads bytes over TLS until "\r\n" (bounded by max-line), returning TlsBufRes.
# local
# !caps: !io
def acr_http_parse__tls_read_line_crlf(conn: tls.Tlsconnection, buf: str, max_line: int, timeout_ms: int, scan_from: int) -> AcrHttpParse__TlsBufRes:
    idx = string_find(buf, "\r\n", scan_from)
    blen = al_len(buf)
    if (idx >= 0):
        return acr_http_parse__tls_line_split(conn, buf, idx, max_line)
    elif (blen >= al_wrap((max_line + 2))):
        return AcrHttpParse__TlsBufErr(conn, "line too long")
    else:
        g = tls_gather_delim(
            conn,
            (None if al_num_eq(blen, 0) else [buf]),
            blen,
            tls_tail(buf, 1),
            "\r\n",
            al_wrap((max_line + 2)),
            timeout_ms
        )
        tag = al_at(g, 0)
        c1 = al_at(g, 1)
        if al_eq(tag, sym("ok")):
            return acr_http_parse__tls_line_split(c1, al_at(g, 2), al_at(g, 3), max_line)
        elif al_eq(tag, sym("cap")):
            return AcrHttpParse__TlsBufErr(c1, "line too long")
        elif al_eq(tag, sym("timeout")):
            return AcrHttpParse__TlsBufErr(c1, "unexpected eof or timeout reading line")
        else:
            return AcrHttpParse__TlsBufErr(c1, "unexpected eof reading line")

# Consumes trailing chunked headers over TLS until an empty CRLF line.
# local
# !caps: !io
def acr_http_parse__tls_consume_trailers(conn: tls.Tlsconnection, buf: str, timeout_ms: int, max_lines: int) -> AcrHttpParse__TlsBufRes:
    if (max_lines <= 0):
        return AcrHttpParse__TlsBufErr(conn, "too many trailer lines")
    else:
        match acr_http_parse__tls_read_line_crlf(conn, buf, 8192, timeout_ms, 0):
            case AcrHttpParse__TlsBufErr(c1, msg):
                return AcrHttpParse__TlsBufErr(c1, msg)
            case AcrHttpParse__TlsBufTooLarge(c1, msg):
                return AcrHttpParse__TlsBufTooLarge(c1, msg)
            case AcrHttpParse__TlsBufOk(c1, line, rest):
                if al_num_eq(al_len(line), 0):
                    return AcrHttpParse__TlsBufOk(c1, "", rest)
                elif (not al_truthy(acr_http_parse__trailer_line_ok_p(line))):
                    return AcrHttpParse__TlsBufErr(c1, "invalid trailer line")
                else:
                    return acr_http_parse__tls_consume_trailers(c1, rest, timeout_ms, al_wrap((max_lines - 1)))

# Reads HTTP/1.1 chunked body over TLS 1.3 from buf[pos..) in O(wire) time with packed chunk-count and
# cumulative extension-byte bounds; advances cursor pos in place without copying the unread remainder.
# local
# !caps: !io
def acr_http_parse__tls_read_chunked_bounded(conn: tls.Tlsconnection, buf: str, pos: int, max_body: int, timeout_ms: int, total: int, budget: int, parts: list[str]) -> AcrHttpParse__TlsBufRes:
    blen = al_len(buf)
    eol = string_find(buf, "\r\n", pos)
    if (eol < 0):
        match acr_http_parse__tls_read_line_crlf(conn, (buf if al_num_eq(pos, 0) else al_sub(buf, pos, blen)), 1024, timeout_ms, 0):
            case AcrHttpParse__TlsBufErr(c1, msg):
                return AcrHttpParse__TlsBufErr(c1, msg)
            case AcrHttpParse__TlsBufTooLarge(c1, msg):
                return AcrHttpParse__TlsBufTooLarge(c1, msg)
            case AcrHttpParse__TlsBufOk(c1, sz_line, buf1):
                return acr_http_parse__tls_read_chunked_bounded(c1, (sz_line + "\r\n" + buf1), 0, max_body, timeout_ms, total, budget, parts)
    elif (al_wrap((eol - pos)) > 1024):
        return AcrHttpParse__TlsBufErr(conn, "line too long")
    else:
        pos1 = al_wrap((eol + 2))
        chunks_left = (budget >> 20)
        ext_left = (budget & 1048575)
        sz, elen = acr_http_parse__parse_hex_int_ext_range(buf, pos, eol)
        if (sz < 0):
            return AcrHttpParse__TlsBufErr(conn, "invalid chunk size")
        elif (elen > ext_left):
            return AcrHttpParse__TlsBufErr(conn, "chunk extensions too large")
        elif al_num_eq(sz, 0):
            match acr_http_parse__tls_consume_trailers(conn, ("" if al_num_eq(pos1, blen) else al_sub(buf, pos1, blen)), timeout_ms, 64):
                case AcrHttpParse__TlsBufErr(c2, msg):
                    return AcrHttpParse__TlsBufErr(c2, msg)
                case AcrHttpParse__TlsBufTooLarge(c2, msg):
                    return AcrHttpParse__TlsBufTooLarge(c2, msg)
                case AcrHttpParse__TlsBufOk(c2, _, rest):
                    return AcrHttpParse__TlsBufOk(c2, bytes_concat(reverse(parts)), rest)
        elif (chunks_left <= 0):
            return AcrHttpParse__TlsBufErr(conn, "too many chunks")
        elif (sz > al_wrap((1152921504606846973 - total))):
            return AcrHttpParse__TlsBufErr(conn, "chunk size overflow")
        elif (sz > al_wrap((max_body - total))):
            return AcrHttpParse__TlsBufTooLarge(conn, "chunked body too large")
        elif ((al_wrap((blen - pos1)) >= 2) and (sz <= al_wrap((al_wrap((blen - pos1)) - 2)))):
            dend = al_wrap((pos1 + sz))
            if (al_num_eq(al_at(buf, dend), 13) and al_num_eq(al_at(buf, al_wrap((dend + 1))), 10)):
                return acr_http_parse__tls_read_chunked_bounded(conn, buf, al_wrap((dend + 2)), max_body, timeout_ms, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576)) - elen)), cons(al_sub(buf, pos1, dend), parts))
            else:
                return AcrHttpParse__TlsBufErr(conn, "missing chunk CRLF")
        else:
            match acr_http_parse__tls_read_exact_body(conn, ("" if al_num_eq(pos1, blen) else al_sub(buf, pos1, blen)), al_wrap((sz + 2)), timeout_ms):
                case AcrHttpParse__TlsBufErr(c2, msg):
                    return AcrHttpParse__TlsBufErr(c2, msg)
                case AcrHttpParse__TlsBufTooLarge(c2, msg):
                    return AcrHttpParse__TlsBufTooLarge(c2, msg)
                case AcrHttpParse__TlsBufOk(c2, chunk_wire, buf2):
                    if (not al_truthy(string_eq_at(chunk_wire, sz, "\r\n"))):
                        return AcrHttpParse__TlsBufErr(c2, "missing chunk CRLF")
                    else:
                        return acr_http_parse__tls_read_chunked_bounded(c2, buf2, 0, max_body, timeout_ms, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576)) - elen)), cons(al_sub(chunk_wire, 0, sz), parts))

# Reads HTTP/1.1 chunked transfer-encoded body chunks over TLS 1.3.
# Checks 61-bit sum wrap before max-body - total and distinguishes body-too-large (413) from parse errors.
# !caps: !io
def acr_http_parse__tls_read_chunked_loop(conn: tls.Tlsconnection, buf: str, max_body: int, timeout_ms: int, total: int, parts: list[str]) -> AcrHttpParse__TlsBufRes:
    return acr_http_parse__tls_read_chunked_bounded(conn, buf, 0, max_body, timeout_ms, total, acr_http_parse__chunk_budget_init(), parts)

# Reads all remaining TLS application data until authenticated close_notify EOF, allowing up to max-body bytes inclusively.
# !caps: !io
def acr_http_parse__tls_read_until_eof_loop(conn: tls.Tlsconnection, max_body: int, timeout_ms: int, total: int, chunks: list[str]) -> AcrHttpParse__TlsBufRes:
    if (total > max_body):
        return AcrHttpParse__TlsBufTooLarge(conn, "body too large")
    else:
        rd = tls_read_chunk(conn, timeout_ms)
        if (rd is None):
            return AcrHttpParse__TlsBufErr(conn, "timeout reading body")
        elif al_num_eq(al_len(tail(rd)), 0):
            return AcrHttpParse__TlsBufOk(head(rd), bytes_concat(reverse(chunks)), "")
        else:
            c1 = head(rd)
            d1 = tail(rd)
            if (al_len(d1) > al_wrap((max_body - total))):
                return AcrHttpParse__TlsBufTooLarge(c1, "body too large")
            else:
                return acr_http_parse__tls_read_until_eof_loop(c1, max_body, timeout_ms, al_wrap((total + al_len(d1))), cons(d1, chunks))

# A byte source of the -dl readers: a plain TCP fd, or a TLS 1.3 connection threaded through every read.
@dataclass(frozen=True)
class AcrHttpParse__DlFd:
    fd: int

@dataclass(frozen=True)
class AcrHttpParse__DlTls:
    conn: tls.Tlsconnection

AcrHttpParse__DlSrc = AcrHttpParse__DlFd | AcrHttpParse__DlTls

# -dl reader result: tag 'ok, 'timeout, 'too-large, 'eof / 'err (nothing read), 'eof-partial / 'err-partial, or
# 'bad (malformed framing); the bytes read (or a detail), the bytes buffered past them, and the latest source.
@dataclass(frozen=True)
class AcrHttpParse__DlRes:
    tag: str
    data: str
    rest: str
    src: AcrHttpParse__DlSrc

# Milliseconds left before the monotonic deadline dl-ns (0 once it passed).
# !caps: !io
def acr_http_parse__dl_left_ms(dl_ns: int) -> int:
    rem = al_wrap((dl_ns - net.acr_monotonic_ns()))
    if (rem <= 0):
        return 0
    else:
        return al_wrap((al_wrap((rem + 999999)) // 1000000))

# Plain socket reads may resume after a one-second slice, but early failures are terminal.
# local
# !caps: !io
def acr_http_parse__dl_read_fd(s: AcrHttpParse__DlSrc, fd: int, want: int, dl: int) -> tuple[str, AcrHttpParse__DlSrc, str]:
    left = acr_http_parse__dl_left_ms(dl)
    w = (1000 if (left > 1000) else left)
    slack = (al_wrap((al_wrap((w + 1)) // 2)) if (w < 40) else 20)
    t0 = net.acr_monotonic_ns()
    r = (None if (left <= 0) else net.acr_tcp_read_opt(fd, want, w))
    if (not (r is None)):
        return [sym("ok"), s, r]
    elif (left <= 0):
        return [sym("timeout"), s, ""]
    elif (al_wrap((net.acr_monotonic_ns() - t0)) < al_wrap((al_wrap((w - slack)) * 1000000))):
        return [sym("err"), s, ""]
    elif (acr_http_parse__dl_left_ms(dl) <= 0):
        return [sym("timeout"), s, ""]
    else:
        return acr_http_parse__dl_read_fd(s, fd, want, dl)

# A TLS read claims its state and closes on failure, so it gets the full remaining deadline exactly once.
# local
# !caps: !io
def acr_http_parse__dl_read(s: AcrHttpParse__DlSrc, want: int, dl: int) -> tuple[str, AcrHttpParse__DlSrc, str]:
    match s:
        case AcrHttpParse__DlFd(fd):
            return acr_http_parse__dl_read_fd(s, fd, want, dl)
        case AcrHttpParse__DlTls(c):
            r = tls_read_chunk_dl(c, dl)
            return [al_at(r, 0), AcrHttpParse__DlTls(al_at(r, 1)), al_at(r, 2)]

# DlRes for a failed dl-read: 'timeout, or err-tag for any other failure.
# local
def acr_http_parse__dl_fail(rd: tuple[str, AcrHttpParse__DlSrc, str], err_tag: str) -> AcrHttpParse__DlRes:
    return acr_http_parse__make_dlres(
        (sym("timeout") if al_eq(al_at(rd, 0), sym("timeout")) else err_tag),
        "read failed",
        "",
        al_at(rd, 1)
    )

# Joined reversed pieces.
# local
def acr_http_parse__dl_join(parts: list[str]) -> str:
    if (tail(parts) is None):
        if (parts is None):
            return ""
        else:
            return head(parts)
    else:
        return bytes_concat(reverse(parts))

# Bytes from buf then s until delim, the cap checked as bytes arrive: 'ok with the bytes before delim and the rest,
# 'too-large once cap bytes hold no delimiter or it starts beyond cap (no byte after it is ever parsed).
# !caps: !io
def acr_http_parse__read_header_range_dl(s: AcrHttpParse__DlSrc, buf: str, delim: str, cap: int, dl: int) -> AcrHttpParse__DlRes:
    k = string_find(buf, delim, 0)
    if (k > cap):
        return acr_http_parse__make_dlres(sym("too-large"), "head too large", "", s)
    elif (k >= 0):
        return acr_http_parse__make_dlres(
            sym("ok"),
            al_sub(buf, 0, k),
            al_sub(buf, al_wrap((k + al_len(delim))), al_len(buf)),
            s
        )
    elif (al_len(buf) >= al_wrap((cap + al_len(delim)))):
        return acr_http_parse__make_dlres(sym("too-large"), "head too large", "", s)
    else:
        return acr_http_parse__delim_dl_loop(s, (None if al_equal(buf, "") else [buf]), al_len(buf), tls_tail(buf, al_wrap((al_len(delim) - 1))), delim, cap, dl)

# Gather loop of read-header-range-dl: searches only each new read and the tail before it.
# local
# !caps: !io
def acr_http_parse__delim_dl_loop(s: AcrHttpParse__DlSrc, parts: list[str], total: int, tail_2: str, delim: str, cap: int, dl: int) -> AcrHttpParse__DlRes:
    rd = acr_http_parse__dl_read(s, 4096, dl)
    if (not al_eq(al_at(rd, 0), sym("ok"))):
        return acr_http_parse__dl_fail(rd, (sym("err") if al_num_eq(total, 0) else sym("err-partial")))
    elif al_num_eq(al_len(al_at(rd, 2)), 0):
        return acr_http_parse__make_dlres(
            (sym("eof") if al_num_eq(total, 0) else sym("eof-partial")),
            "eof",
            "",
            al_at(rd, 1)
        )
    else:
        d = al_at(rd, 2)
        probe = (tail_2 + d)
        k = string_find(probe, delim, 0)
        n = al_wrap((total + al_len(d)))
        if (k >= 0):
            return acr_http_parse__read_header_range_dl(al_at(rd, 1), acr_http_parse__dl_join(cons(d, parts)), delim, cap, dl)
        elif (n >= al_wrap((cap + al_len(delim)))):
            return acr_http_parse__make_dlres(sym("too-large"), "head too large", "", al_at(rd, 1))
        else:
            return acr_http_parse__delim_dl_loop(al_at(rd, 1), cons(d, parts), n, tls_tail(probe, al_wrap((al_len(delim) - 1))), delim, cap, dl)

# Exactly want bytes from buf then s before dl: 'ok bytes rest, or 'timeout / 'err-partial / 'eof-partial.
# !caps: !io
def acr_http_parse__read_exact_loop_dl(s: AcrHttpParse__DlSrc, buf: str, want: int, dl: int) -> AcrHttpParse__DlRes:
    if (al_len(buf) >= want):
        return acr_http_parse__make_dlres(sym("ok"), al_sub(buf, 0, want), al_sub(buf, want, al_len(buf)), s)
    else:
        return acr_http_parse__exact_dl_loop(s, [buf], al_len(buf), want, dl)

# Read loop of read-exact-loop-dl over reversed pieces (no quadratic copying).
# local
# !caps: !io
def acr_http_parse__exact_dl_loop(s: AcrHttpParse__DlSrc, parts: list[str], got: int, want: int, dl: int) -> AcrHttpParse__DlRes:
    if (got >= want):
        return acr_http_parse__read_exact_loop_dl(s, acr_http_parse__dl_join(parts), want, dl)
    else:
        rd = acr_http_parse__dl_read(s, (al_wrap((want - got)) if (al_wrap((want - got)) < 16384) else 16384), dl)
        if (not al_eq(al_at(rd, 0), sym("ok"))):
            return acr_http_parse__dl_fail(rd, sym("err-partial"))
        elif al_num_eq(al_len(al_at(rd, 2)), 0):
            return acr_http_parse__make_dlres(sym("eof-partial"), "eof in body", "", al_at(rd, 1))
        else:
            return acr_http_parse__exact_dl_loop(al_at(rd, 1), cons(al_at(rd, 2), parts), al_wrap((got + al_len(al_at(rd, 2)))), want, dl)

# One CRLF-terminated line of at most max-line bytes before dl.
# !caps: !io
def acr_http_parse__read_line_crlf_dl(s: AcrHttpParse__DlSrc, buf: str, max_line: int, dl: int) -> AcrHttpParse__DlRes:
    r = acr_http_parse__read_header_range_dl(s, buf, "\r\n", max_line, dl)
    if al_eq(acr_http_parse__dlres_tag(r), sym("too-large")):
        return acr_http_parse__make_dlres(sym("bad"), "line too long", "", acr_http_parse__dlres_src(r))
    else:
        return r

# Chunked trailer lines until the empty line (each checked by trailer-line-ok-p, at most n lines).
# local
# !caps: !io
def acr_http_parse__trailers_dl(s: AcrHttpParse__DlSrc, buf: str, dl: int, n: int) -> AcrHttpParse__DlRes:
    lr = acr_http_parse__read_line_crlf_dl(s, buf, 8192, dl)
    if (not al_eq(acr_http_parse__dlres_tag(lr), sym("ok"))):
        return lr
    elif al_num_eq(al_len(acr_http_parse__dlres_data(lr)), 0):
        return acr_http_parse__make_dlres(
            sym("ok"),
            "",
            acr_http_parse__dlres_rest(lr),
            acr_http_parse__dlres_src(lr)
        )
    elif ((n <= 0) or (not al_truthy(acr_http_parse__trailer_line_ok_p(acr_http_parse__dlres_data(lr))))):
        return acr_http_parse__make_dlres(sym("bad"), "invalid trailer line", "", acr_http_parse__dlres_src(lr))
    else:
        return acr_http_parse__trailers_dl(acr_http_parse__dlres_src(lr), acr_http_parse__dlres_rest(lr), dl, al_wrap((n - 1)))

# Discard up to 64 well-formed HTTP/1.1 trailers, requiring a final empty line before reporting success.
# !caps: !io
def acr_http_parse__read_chunked_trailers_dl(s: AcrHttpParse__DlSrc, buf: str, dl: int) -> AcrHttpParse__DlRes:
    return acr_http_parse__trailers_dl(s, buf, dl, 64)

# Deadline-bounded chunked body loop from buf[pos..) in O(wire) time with packed chunk-count and
# cumulative extension-byte bounds; advances cursor pos in place without copying the unread remainder.
# local
# !caps: !io
def acr_http_parse__read_chunked_dl_bounded(s: AcrHttpParse__DlSrc, buf: str, pos: int, max_body: int, dl: int, total: int, budget: int, parts: list[str]) -> AcrHttpParse__DlRes:
    blen = al_len(buf)
    eol = string_find(buf, "\r\n", pos)
    if (eol < 0):
        lr = acr_http_parse__read_line_crlf_dl(s, (buf if al_num_eq(pos, 0) else al_sub(buf, pos, blen)), 1024, dl)
        if (not al_eq(acr_http_parse__dlres_tag(lr), sym("ok"))):
            return lr
        else:
            return acr_http_parse__read_chunked_dl_bounded(acr_http_parse__dlres_src(lr), (acr_http_parse__dlres_data(lr) + "\r\n" + acr_http_parse__dlres_rest(lr)), 0, max_body, dl, total, budget, parts)
    elif (al_wrap((eol - pos)) > 1024):
        return acr_http_parse__make_dlres(sym("bad"), "line too long", "", s)
    else:
        pos1 = al_wrap((eol + 2))
        chunks_left = (budget >> 20)
        ext_left = (budget & 1048575)
        sz, elen = acr_http_parse__parse_hex_int_ext_range(buf, pos, eol)
        if (sz < 0):
            return acr_http_parse__make_dlres(sym("bad"), "invalid chunk size", "", s)
        elif (elen > ext_left):
            return acr_http_parse__make_dlres(sym("bad"), "chunk extensions too large", "", s)
        elif al_num_eq(sz, 0):
            tr = acr_http_parse__read_chunked_trailers_dl(s, ("" if al_num_eq(pos1, blen) else al_sub(buf, pos1, blen)), dl)
            if al_eq(acr_http_parse__dlres_tag(tr), sym("ok")):
                return acr_http_parse__make_dlres(
                    sym("ok"),
                    acr_http_parse__dl_join(parts),
                    acr_http_parse__dlres_rest(tr),
                    acr_http_parse__dlres_src(tr)
                )
            else:
                return tr
        elif (chunks_left <= 0):
            return acr_http_parse__make_dlres(sym("bad"), "too many chunks", "", s)
        elif (sz > al_wrap((1152921504606846973 - total))):
            return acr_http_parse__make_dlres(sym("bad"), "chunk size overflow", "", s)
        elif (sz > al_wrap((max_body - total))):
            return acr_http_parse__make_dlres(sym("too-large"), "chunked body too large", "", s)
        elif ((al_wrap((blen - pos1)) >= 2) and (sz <= al_wrap((al_wrap((blen - pos1)) - 2)))):
            dend = al_wrap((pos1 + sz))
            if (al_num_eq(al_at(buf, dend), 13) and al_num_eq(al_at(buf, al_wrap((dend + 1))), 10)):
                return acr_http_parse__read_chunked_dl_bounded(s, buf, al_wrap((dend + 2)), max_body, dl, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576)) - elen)), cons(al_sub(buf, pos1, dend), parts))
            else:
                return acr_http_parse__make_dlres(sym("bad"), "missing chunk CRLF", "", s)
        else:
            br = acr_http_parse__read_exact_loop_dl(s, ("" if al_num_eq(pos1, blen) else al_sub(buf, pos1, blen)), al_wrap((sz + 2)), dl)
            if (not al_eq(acr_http_parse__dlres_tag(br), sym("ok"))):
                return br
            elif (not al_truthy(string_eq_at(acr_http_parse__dlres_data(br), sz, "\r\n"))):
                return acr_http_parse__make_dlres(sym("bad"), "missing chunk CRLF", "", acr_http_parse__dlres_src(br))
            else:
                return acr_http_parse__read_chunked_dl_bounded(acr_http_parse__dlres_src(br), acr_http_parse__dlres_rest(br), 0, max_body, dl, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576)) - elen)), cons(al_sub(acr_http_parse__dlres_data(br), 0, sz), parts))

# Chunked body of at most max-body bytes before dl ('too-large past max-body, 'bad on malformed framing).
# !caps: !io
def acr_http_parse__read_chunked_loop_dl(s: AcrHttpParse__DlSrc, buf: str, max_body: int, dl: int, total: int, parts: list[str]) -> AcrHttpParse__DlRes:
    return acr_http_parse__read_chunked_dl_bounded(s, buf, 0, max_body, dl, total, acr_http_parse__chunk_budget_init(), parts)

# Body delimited by connection close: every byte until EOF, at most max-body bytes, before dl.
# !caps: !io
def acr_http_parse__read_until_eof_dl(s: AcrHttpParse__DlSrc, parts: list[str], total: int, max_body: int, dl: int) -> AcrHttpParse__DlRes:
    if (total > max_body):
        return acr_http_parse__make_dlres(sym("too-large"), "body too large", "", s)
    else:
        rd = acr_http_parse__dl_read(s, 16384, dl)
        if (not al_eq(al_at(rd, 0), sym("ok"))):
            return acr_http_parse__dl_fail(rd, sym("err-partial"))
        elif al_num_eq(al_len(al_at(rd, 2)), 0):
            return acr_http_parse__make_dlres(sym("ok"), acr_http_parse__dl_join(parts), "", al_at(rd, 1))
        else:
            return acr_http_parse__read_until_eof_dl(al_at(rd, 1), cons(al_at(rd, 2), parts), al_wrap((total + al_len(al_at(rd, 2)))), max_body, dl)

# Accumulates s[i..n) into sb omitting all RFC 9110 forbidden control bytes (0x00..0x08, 0x0A..0x1F, 0x7F).
# local
# !unique: sb: !strbuf
def acr_http_parse__strip_ctl_loop(s: str, i: int, n: int, sb: Strbuf) -> str:
    if (i >= n):
        return strbuf_to_str(sb)
    else:
        c = al_at(s, i)
        if al_truthy(acr_http_parse__ctl_byte_p(c)):
            return acr_http_parse__strip_ctl_loop(s, al_wrap((i + 1)), n, sb)
        else:
            return acr_http_parse__strip_ctl_loop(s, al_wrap((i + 1)), n, strbuf_push_byte_bang(sb, c))

# Sanitize a header value string by removing all RFC 9110/9112 forbidden CTL bytes (CR, LF, NUL, 0x01..0x08,
# 0x0B..0x1F, 0x7F), preserving HTAB (0x09) and obs-text (>= 0x80); zero-copy when clean.
def acr_http_parse__sanitize_hdr_str(s: str) -> str:
    n = al_len(s)
    if al_truthy(acr_http_parse__fast_no_ctl_p(s, 0, n)):
        return s
    else:
        return acr_http_parse__strip_ctl_loop(s, 0, n, strbuf_new(n))

# Serializes one reversed "Name: cookie" line per element of cookies (none for an empty list), because a
# cookie's Expires attribute holds a comma and repeated Set-Cookie fields cannot be joined.
# local
def acr_http_parse__format_cookies_loop[C](ks: str, cookies0: C, acc: list[str]) -> list[str]:
    cookies = (sym("cs") if al_num_eq(0, 1) else cookies0)
    if pairp(cookies):
        return acr_http_parse__format_cookies_loop(ks, tail(cookies), cons((ks + ": " + acr_http_parse__sanitize_hdr_str(str(head(cookies))) + "\r\n"), acc))
    else:
        return acc

# Emit only valid field names, and use the same OWS-trimmed spelling for wire output and framing.
# Return #(chunks has-cl has-conn has-te has-host), with at most one caller-supplied Content-Length.
def acr_http_parse__format_headers_tracked[K, U](hdrs: dict[K, U], keys: list[K], acc: list[str], has_cl: bool, has_conn: bool, has_te: bool, has_host: bool, drop_cl: bool, drop_te: bool) -> AcrHttpParse__HdrState:
    if (keys is None):
        return [acc, has_cl, has_conn, has_te, has_host]
    else:
        k0 = head(keys)
        name = acr_http_parse__trim_ows(str(k0))
        n = al_len(name)
        cl = (acr_http_parse__eq_ci_slice_p(name, 0, 14, "content-length") if al_num_eq(n, 14) else None)
        te = (acr_http_parse__eq_ci_slice_p(name, 0, 17, "transfer-encoding") if al_num_eq(n, 17) else None)
        if ((al_truthy(cl) and (al_truthy(drop_cl) or al_truthy(has_cl))) or
            (al_truthy(te) and al_truthy(drop_te)) or
            (not al_truthy(acr_http_parse__token_range_p(name, 0, n)))):
            return acr_http_parse__format_headers_tracked(hdrs, tail(keys), acc, has_cl, has_conn, has_te, has_host, drop_cl, drop_te)
        else:
            v = (sym("v") if al_num_eq(0, 1) else hdrs.get(k0))
            lines = (
                acr_http_parse__format_cookies_loop(name, v, acc)
                if (al_num_eq(n, 10) and
                    al_truthy(acr_http_parse__eq_ci_slice_p(name, 0, 10, "set-cookie")) and
                    ((v is None) or pairp(v)))
                else cons((name + ": " + acr_http_parse__sanitize_hdr_str(str(v)) + "\r\n"), acc)
            )
            return acr_http_parse__format_headers_tracked(hdrs, tail(keys), lines, (has_cl if al_truthy(has_cl) else cl), (
                has_conn
                if al_truthy(has_conn)
                else (acr_http_parse__eq_ci_slice_p(name, 0, 10, "connection") if al_num_eq(n, 10) else None)
            ), (has_te if al_truthy(has_te) else te), (
                has_host
                if al_truthy(has_host)
                else (acr_http_parse__eq_ci_slice_p(name, 0, 4, "host") if al_num_eq(n, 4) else None)
            ), drop_cl, drop_te)

# Lowercases ASCII letters of s (exported ascii-lower).
def acr_http_parse__http_ascii_lower(s: str) -> str:
    return acr_http_parse__ascii_lower(s)

# Trims HTTP optional whitespace from both ends of s (exported trim-ows).
def acr_http_parse__http_trim_ows(s: str) -> str:
    return acr_http_parse__trim_ows(s)

# Parses an OWS-trimmed non-negative decimal integer, returning -1 on invalid input (exported parse-nonneg-int).
def acr_http_parse__http_parse_nonneg_int(raw: str) -> int:
    return acr_http_parse__parse_nonneg_int(raw)

# Case-insensitive ASCII equality of raw[lo..hi) and lowercase target (exported eq-ci-slice-p).
def acr_http_parse__http_eq_ci_slice_p(raw: str, lo: int, hi: int, target: str) -> bool:
    return acr_http_parse__eq_ci_slice_p(raw, lo, hi, target)

# True when s[lo..hi) is a non-empty RFC 9110 token (exported token-range-p).
def acr_http_parse__http_token_range_p(s: str, lo: int, hi: int) -> bool:
    return acr_http_parse__token_range_p(s, lo, hi)

# True when comma-separated header value val lists target-lower case-insensitively (exported header-has-token-ci-p).
def acr_http_parse__http_header_has_token_ci_p(val: str, target_lower: str) -> bool:
    return acr_http_parse__header_has_token_ci_p(val, target_lower)

# Keep-alive decision for an HTTP version and parsed headers (exported should-keep-alive-p).
def acr_http_parse__http_should_keep_alive_p(version: str, headers: AcrHttpParse__HttpHeaders) -> bool:
    return acr_http_parse__should_keep_alive_p(version, headers)

# True when an HTTP head block has no NUL byte and no bare CR or bare LF (exported head-framing-ok-p).
def acr_http_parse__http_head_framing_ok_p(blk: str) -> bool:
    return acr_http_parse__head_framing_ok_p(blk)

# Parses the response header fields of raw[pos..n) with strict RFC 9112 5.1 syntax, returning nil on malformed headers.
def acr_http_parse__http_parse_headers(raw: str, pos: int, n: int) -> AcrHttpParse__HttpHeaders | None:
    return acr_http_parse__parse_headers_loop(raw, pos, n, {}, None, None)

# Reads exactly want body bytes starting from buf then fd (exported read-exact-body).
# !caps: !io
def acr_http_parse__http_read_exact_body(fd: int, buf: str, want: int, timeout_ms: int) -> AcrHttpParse__RdRes:
    return acr_http_parse__read_exact_body(fd, buf, want, timeout_ms)

# Reads a chunked body of at most max-body bytes from buf then fd (exported read-chunked-loop from a fresh total).
# !caps: !io
def acr_http_parse__http_read_chunked(fd: int, buf: str, max_body: int, timeout_ms: int) -> AcrHttpParse__RdRes:
    return acr_http_parse__read_chunked_loop(fd, buf, max_body, timeout_ms, 0, None)

# Request result #(tag detail req buf cursor reusable memo): a cursor into the unread buffer and whether the
# complete head can be reused. A head delta result (delta-tcp-request) names in detail the field it changed and
# keeps in memo the bytes of buf around that field's value: everything through its colon, and everything from the
# CR ending its line (nil otherwise).
type AcrHttpParse__TcpReq = tuple[str, str, AcrHttpParse__HttpParseReq | None, str, int, bool, tuple[str, str] | None]

# Reports a framing failure without retaining the rejected input.
# local
def acr_http_parse__tcp_req_error(tag: str, detail: str) -> AcrHttpParse__TcpReq:
    return [tag, detail, None, "", 0, None, None]

# Resolves framing before reading a request body. An empty field still counts as present.
# local
# !caps: !io
def acr_http_parse__read_tcp_request_body(fd: int, rest: str, te: str | None, cl: str | None, max_body: int, timeout_ms: int) -> AcrHttpParse__RdRes:
    if ((not (te is None)) and (not (cl is None))):
        return [sym("bad-request"), "conflicting transfer-encoding and content-length", ""]
    elif (not (te is None)):
        if al_equal(acr_http_parse__ascii_lower(acr_http_parse__trim_ows(te)), "chunked"):
            return acr_http_parse__read_chunked_loop(fd, rest, max_body, timeout_ms, 0, None)
        else:
            return [sym("bad-request"), "unsupported transfer-encoding", ""]
    elif (not (cl is None)):
        size = acr_http_parse__parse_nonneg_int(cl)
        if (size < 0):
            return [sym("bad-request"), "invalid content-length", ""]
        elif (size > max_body):
            return [sym("body-too-large"), "body too large", ""]
        else:
            return acr_http_parse__read_exact_body(fd, rest, size, timeout_ms)
    else:
        return [sym("ok"), "", rest]

# The request record of one parse. prev is the previous result on the same connection: when its request holds
# exactly the nine plain fields it is the template, and only the fields whose values differ are put, which is
# much cheaper than building a fresh nine-field record; otherwise a fresh record is built.
# local
def acr_http_parse__build_tcp_req(prev: AcrHttpParse__TcpReq, method: str, path: str, query: str, version: str, headers: AcrHttpParse__HttpHeaders, body: str, fd: int, ka: bool, wr_tmo: int) -> AcrHttpParse__HttpParseReq:
    pr = al_at(prev, 2)
    if ((pr is None) or (not al_num_eq(al_len(pr), 9))):
        return {
            sym(":method"): method,
            sym(":path"): path,
            sym(":query"): query,
            sym(":version"): version,
            sym(":headers"): headers,
            sym(":body"): body,
            sym(":fd"): fd,
            sym(":keep-alive"): ka,
            sym(":write-timeout-ms"): wr_tmo
        }
    else:
        r0 = (pr if al_eq(pr.get(sym(":method")), method) else map_put(pr, sym(":method"), method))
        r1 = (r0 if al_eq(r0.get(sym(":path")), path) else map_put(r0, sym(":path"), path))
        r2 = (r1 if al_eq(r1.get(sym(":query")), query) else map_put(r1, sym(":query"), query))
        r3 = (r2 if al_eq(r2.get(sym(":version")), version) else map_put(r2, sym(":version"), version))
        r4 = (r3 if al_eq(r3.get(sym(":headers")), headers) else map_put(r3, sym(":headers"), headers))
        r5 = (r4 if al_eq(r4.get(sym(":body")), body) else map_put(r4, sym(":body"), body))
        r6 = (r5 if al_num_eq(r5.get(sym(":fd")), fd) else map_put(r5, sym(":fd"), fd))
        r7 = (r6 if al_eq(r6.get(sym(":keep-alive")), ka) else map_put(r6, sym(":keep-alive"), ka))
        if al_num_eq(r7.get(sym(":write-timeout-ms")), wr_tmo):
            return r7
        else:
            return map_put(r7, sym(":write-timeout-ms"), wr_tmo)

# Validates a delimited head and copies the unread suffix only for a framed body. prev is the previous result on
# the connection (see build-tcp-req), whose target strings are reused when the new request repeats them.
# local
# !caps: !io
def acr_http_parse__parse_tcp_request(fd: int, raw: str, base: int, end: int, rd_tmo: int, max_body: int, wr_tmo: int, prev: AcrHttpParse__TcpReq) -> AcrHttpParse__TcpReq:
    pr = al_at(prev, 2)
    rline_end = string_find(raw, "\r\n", base)
    rl = acr_http_parse__parse_request_line_range(raw, base, rline_end, ("" if (pr is None) else pr.get(sym(":path"))), ("" if (pr is None) else pr.get(sym(":query"))))
    headers = (
        acr_http_parse__parse_headers_loop(raw, al_wrap((rline_end + 2)), end, {}, None, True)
        if al_eq(al_at(rl, 0), sym("ok"))
        else None
    )
    if (not al_eq(al_at(rl, 0), sym("ok"))):
        return acr_http_parse__tcp_req_error(sym("bad-request"), al_at(rl, 1))
    elif (headers is None):
        return acr_http_parse__tcp_req_error(sym("bad-request"), "invalid header field")
    elif (not (al_truthy(acr_http_parse__host_repeats_p(pr, headers)) or
        al_truthy(acr_http_parse__request_host_ok_p(al_at(rl, 4), al_at(rl, 1), al_at(rl, 2), headers)))):
        return acr_http_parse__tcp_req_error(sym("bad-request"), "missing or invalid Host")
    else:
        method = al_at(rl, 1)
        version = al_at(rl, 4)
        te0 = headers.get("transfer-encoding")
        te = (te0 if stringp(te0) else None)
        has_te = al_bool((not (te is None)))
        ka = (
            None
            if (al_truthy(has_te) and al_equal(version, "HTTP/1.0"))
            else acr_http_parse__should_keep_alive_p(version, headers)
        )
        cl0 = headers.get("content-length")
        cl = (cl0 if stringp(cl0) else None)
        framed = (has_te if al_truthy(has_te) else al_bool((not (cl is None))))
        next = al_wrap((end + 4))
        br = (
            acr_http_parse__read_tcp_request_body(fd, acr_http_parse__after_header(raw, end), te, cl, max_body, rd_tmo)
            if al_truthy(framed)
            else None
        )
        if ((not (br is None)) and (not al_eq(al_at(br, 0), sym("ok")))):
            return acr_http_parse__tcp_req_error((sym("body-too-large") if al_eq(al_at(br, 0), sym("body-too-large")) else sym("bad-request")), al_at(br, 1))
        else:
            return [
                sym("ok"),
                "",
                acr_http_parse__build_tcp_req(prev, method, al_at(rl, 2), al_at(rl, 3), version, headers, ("" if (br is None) else al_at(br, 1)), fd, ka, wr_tmo),
                (raw if (br is None) else al_at(br, 2)),
                (next if (br is None) else 0),
                (
                    (
                        (
                            al_bool(al_num_eq(base, 0)) and
                            (
                                al_bool((next <= 256)) and
                                (
                                    al_bool(al_num_eq(next, al_len(raw))) and
                                    (al_equal(version, "HTTP/1.1") and (al_equal(method, "GET") or al_equal(method, "HEAD")))
                                )
                            )
                        )
                        if al_truthy(ka)
                        else None
                    )
                    if (not al_truthy(framed))
                    else None
                ),
                None
            ]

# Cached framing #(pre suf pre-len suf-len key) around one varying non-framing field value on a keep-alive connection.
type AcrHttpParse__DeltaMemo = tuple[str, str, int, int, str]

# Length of the common prefix of a and b, scanning from i up to n (at most both lengths), 7 bytes at a time.
# local
def acr_http_parse__common_prefix_len(a: str, b: str, i: int, n: int) -> int:
    if ((al_wrap((i + 7)) <= n) and al_num_eq(bytes_u56_at(a, i), bytes_u56_at(b, i))):
        return acr_http_parse__common_prefix_len(a, b, al_wrap((i + 7)), n)
    elif ((i < n) and al_num_eq(al_at(a, i), al_at(b, i))):
        return acr_http_parse__common_prefix_len(a, b, al_wrap((i + 1)), n)
    else:
        return i

# Length of the common suffix of a[..ae) and b[..be), counting from j matched bytes up to m, 7 bytes at a time.
# local
def acr_http_parse__common_suffix_len(a: str, ae: int, b: str, be: int, j: int, m: int) -> int:
    if ((al_wrap((j + 7)) <= m) and
        al_num_eq(bytes_u56_at(a, al_wrap((ae - al_wrap((j + 7))))), bytes_u56_at(b, al_wrap((be - al_wrap((j + 7))))))):
        return acr_http_parse__common_suffix_len(a, ae, b, be, al_wrap((j + 7)), m)
    elif ((j < m) and
        al_num_eq(al_at(a, al_wrap((ae - al_wrap((j + 1))))), al_at(b, al_wrap((be - al_wrap((j + 1))))))):
        return acr_http_parse__common_suffix_len(a, ae, b, be, al_wrap((j + 1)), m)
    else:
        return j

# Start of the CRLF-terminated line of w that holds offset p, walking lines from pos.
# local
def acr_http_parse__field_line_start(w: str, pos: int, p: int) -> int:
    cr = bytes_find_byte(w, pos, 13)
    if ((cr < 0) or (cr >= p)):
        return pos
    else:
        return acr_http_parse__field_line_start(w, al_wrap((cr + 2)), p)

# Field names whose values drive Host validation, body framing or connection reuse: a head that changes one
# of them always takes the full parse.
# local
def acr_http_parse__framing_field_p(k: str) -> bool:
    __xar_case_k = al_len(k)
    if al_equal(__xar_case_k, 4):
        return al_equal(k, "host")
    elif al_equal(__xar_case_k, 10):
        return al_equal(k, "connection")
    elif al_equal(__xar_case_k, 14):
        return al_equal(k, "content-length")
    elif al_equal(__xar_case_k, 17):
        return al_equal(k, "transfer-encoding")
    else:
        return None

# The lowercase name of field raw[lo..hi): memo, the name the previous delta changed, when it matches (the match
# folds only A-Z onto memo's lowercase token bytes, so it proves token syntax), else the parsed name.
# local
def acr_http_parse__delta_field_name(raw: str, lo: int, hi: int, memo: str) -> str | None:
    if ((al_len(memo) > 0) and al_truthy(acr_http_parse__eq_ci_slice_p(raw, lo, hi, memo))):
        return memo
    else:
        return acr_http_parse__parse_header_name(raw, lo, hi)

# The previous field value of k when head w holds it on exactly one line, whose trimmed value is w[lo..hi): a
# repeated field has a merged value longer than any one line's, and a Set-Cookie list is not a string.
# local
def acr_http_parse__single_field_value(hdrs: AcrHttpParse__HttpHeaders, k: str, w: str, lo: int, hi: int) -> str | None:
    pv = hdrs.get(k)
    if (stringp(pv) and
        al_num_eq(al_len(pv), al_wrap((hi - lo))) and
        al_truthy(string_eq_at(w, lo, pv))):
        return pv
    else:
        return None

# Attempts a single non-framing field delta from w to chunk, returning (values status next-req next-hdrs next-memo).
# status 2 = delta matched and memoized, 0 = fall back to full strict parse.
def acr_http_parse__try_delta_step[V](chunk: str, w: str, req: dict[str, V], hdrs: AcrHttpParse__HttpHeaders, last_key: str) -> tuple[int, dict[str, V], AcrHttpParse__HttpHeaders, AcrHttpParse__DeltaMemo | None]:
    cn = al_len(chunk)
    wn = al_len(w)
    p = acr_http_parse__common_prefix_len(chunk, w, 0, (cn if (cn < wn) else wn))
    s = acr_http_parse__common_suffix_len(w, wn, chunk, cn, 0, al_wrap(((cn if (cn < wn) else wn) - p)))
    rl_end = string_find(w, "\r\n", 0)
    pos = acr_http_parse__field_line_start(w, al_wrap((rl_end + 2)), p)
    eol = bytes_find_byte(w, pos, 13)
    colon = (bytes_find_byte_in(w, pos, eol, 58) if (eol > pos) else -1)
    nel = al_wrap((eol + al_wrap((cn - wn))))
    if (not ((cn <= 256) and
        (rl_end >= 0) and
        (colon > pos) and
        (colon < p) and
        (al_wrap((wn - s)) <= eol) and
        al_truthy(acr_http_parse__fast_no_ctl_p(chunk, al_wrap((colon + 1)), nel)))):
        return (0, req, hdrs, None)
    else:
        k = acr_http_parse__delta_field_name(chunk, pos, colon, last_key)
        if ((k is None) or al_truthy(acr_http_parse__framing_field_p(k))):
            return (0, req, hdrs, None)
        else:
            ovlo = acr_http_parse__fast_trim_left(w, al_wrap((colon + 1)), eol)
            if (acr_http_parse__single_field_value(hdrs, k, w, ovlo, acr_http_parse__fast_trim_right(w, ovlo, eol)) is None):
                return (0, req, hdrs, None)
            else:
                vlo0 = al_wrap((colon + 1))
                has_sp = (al_bool((vlo0 < nel)) and al_bool(al_num_eq(al_at(chunk, vlo0), 32)))
                pre_end = (al_wrap((vlo0 + 1)) if al_truthy(has_sp) else vlo0)
                vlo = acr_http_parse__fast_trim_left(chunk, pre_end, nel)
                vhi = acr_http_parse__fast_trim_right(chunk, vlo, nel)
                val = (al_sub(chunk, vlo, vhi) if (vlo < vhi) else "")
                nhdrs = map_put(hdrs, k, val)
                nreq = map_put(req, sym(":headers"), (req.get(sym(":headers")) if al_num_eq(0, 1) else nhdrs))
                pre = al_sub(chunk, 0, pre_end)
                suf = al_sub(chunk, nel, cn)
                nmemo = [pre, suf, pre_end, al_wrap((cn - nel)), k]
                return (2, nreq, nhdrs, nmemo)

# Exported legacy compatibility wrapper over try-delta-step: reuses rr on exact repeat or derives a TcpReq
# for a single non-framing field-value delta, returning nil for any other head.
def acr_http_parse__repeat_http_request(chunk: str, w: str, rr: AcrHttpParse__TcpReq) -> AcrHttpParse__TcpReq | None:
    req = al_at(rr, 2)
    if ((not al_truthy(al_at(rr, 5))) or (req is None)):
        return None
    elif (al_num_eq(al_len(chunk), al_len(w)) and al_truthy(string_eq_at(chunk, 0, w))):
        return rr
    else:
        hdrs = req.get(sym(":headers"))
        st, _r, nhdrs, nmemo = acr_http_parse__try_delta_step(chunk, w, {sym(":headers"): hdrs}, hdrs, al_at(rr, 1))
        if al_num_eq(st, 2):
            m = (None if (nmemo is None) else cons(al_at(nmemo, 0), al_at(nmemo, 1)))
            k = ("" if (nmemo is None) else al_at(nmemo, 4))
            return [sym("ok"), k, map_put(req, sym(":headers"), nhdrs), chunk, al_len(chunk), True, m]
        else:
            return None

# Wraps an existing request record as a prev TcpReq template for fallback to read-http-request-from.
def acr_http_parse__make_prev_req(req: AcrHttpParse__HttpParseReq, wire: str) -> AcrHttpParse__TcpReq:
    return [sym("ok"), "", req, wire, al_len(wire), True, None]

# A placeholder previous result for a connection's first request: no template request.
def acr_http_parse__no_prev_req() -> AcrHttpParse__TcpReq:
    return [sym("none"), "", None, "", 0, None, None]

# read-http-request with the connection limits passed directly (no record to check per request) and prev, the
# previous result this function returned on the same connection (no-prev-req for the first): the new record
# is built from its request (see build-tcp-req), and a repeated Host value is not validated again.
# !caps: !io
def acr_http_parse__read_http_request_from(fd: int, buf: str, start: int, rd_tmo: int, max_hdr: int, max_body: int, wr_tmo: int, prev: AcrHttpParse__TcpReq) -> AcrHttpParse__TcpReq:
    hr = acr_http_parse__read_header_range(fd, buf, start, max_hdr, rd_tmo, start)
    if al_eq(al_at(hr, 0), sym("ok")):
        return acr_http_parse__parse_tcp_request(fd, al_at(hr, 1), al_at(hr, 3), al_at(hr, 2), rd_tmo, max_body, wr_tmo, prev)
    else:
        return acr_http_parse__tcp_req_error(al_at(hr, 0), al_at(hr, 1))

# Delimits the current request and dispatches it to the strict parser without copying the head.
# !caps: !io
def acr_http_parse__read_http_request(fd: int, buf: str, start: int, cfg: AcrHttpParse__HttpCfg) -> AcrHttpParse__TcpReq:
    return acr_http_parse__read_http_request_from(fd, buf, start, cfg.get(sym(":read-timeout-ms")), cfg.get(sym(":max-header-bytes")), cfg.get(sym(":max-body-bytes")), cfg.get(sym(":write-timeout-ms")), acr_http_parse__no_prev_req())

# Parses one complete HTTP/1.1 request over TLS 1.3, returning #('ok "" req next-buf conn1)
# or #(err-tag detail nil "" conn1). Enforces identical strict RFC 9112 validation as plain HTTP.
# !caps: !io
def acr_http_parse__tls_read_http_request(conn: tls.Tlsconnection, buf: str, cfg: AcrHttpParse__HttpCfg) -> tuple[str, str, AcrHttpParse__HttpParseReq | None, str, tls.Tlsconnection]:
    max_hdr = cfg.get(sym(":max-header-bytes"))
    max_body = cfg.get(sym(":max-body-bytes"))
    rd_tmo = cfg.get(sym(":read-timeout-ms"))
    wr_tmo = cfg.get(sym(":write-timeout-ms"))
    match acr_http_parse__tls_read_header_block(conn, buf, max_hdr, rd_tmo, 0):
        case AcrHttpParse__TlsHdrErr(c1, tag, detail):
            return [tag, detail, None, "", c1]
        case AcrHttpParse__TlsHdrOk(c1, hdr_block, rest0):
            hblen = al_len(hdr_block)
            first_crlf = string_find(hdr_block, "\r\n", 0)
            rline_end = (first_crlf if (first_crlf >= 0) else hblen)
            hdr_start = (al_wrap((first_crlf + 2)) if (first_crlf >= 0) else hblen)
            rl = (
                acr_http_parse__parse_request_line_range(hdr_block, 0, rline_end, "", "")
                if al_truthy(acr_http_parse__head_framing_ok_p(hdr_block))
                else [sym("err"), "invalid header framing", "", "", ""]
            )
            headers = (
                acr_http_parse__parse_headers_loop(hdr_block, hdr_start, hblen, {}, None, True)
                if al_eq(al_at(rl, 0), sym("ok"))
                else None
            )
            if (not al_eq(al_at(rl, 0), sym("ok"))):
                return [sym("bad-request"), al_at(rl, 1), None, "", c1]
            elif (headers is None):
                return [sym("bad-request"), "invalid header field", None, "", c1]
            elif (not al_truthy(acr_http_parse__request_host_ok_p(al_at(rl, 4), al_at(rl, 1), al_at(rl, 2), headers))):
                return [sym("bad-request"), "missing or invalid Host", None, "", c1]
            else:
                method = al_at(rl, 1)
                path = al_at(rl, 2)
                query = al_at(rl, 3)
                version = al_at(rl, 4)
                has_te = al_bool(("transfer-encoding" in headers))
                ka = (
                    None
                    if (al_truthy(has_te) and al_equal(version, "HTTP/1.0"))
                    else acr_http_parse__should_keep_alive_p(version, headers)
                )
                te0 = (headers.get("transfer-encoding") if al_truthy(has_te) else "")
                te = (te0 if stringp(te0) else "")
                has_cl = al_bool(("content-length" in headers))
                if (al_truthy(has_te) and al_truthy(has_cl)):
                    return [sym("bad-request"), "conflicting transfer-encoding and content-length", None, "", c1]
                elif al_truthy(has_te):
                    if (not al_equal(acr_http_parse__ascii_lower(acr_http_parse__trim_ows(te)), "chunked")):
                        return [sym("bad-request"), "unsupported transfer-encoding", None, "", c1]
                    else:
                        match acr_http_parse__tls_read_chunked_loop(c1, rest0, max_body, rd_tmo, 0, None):
                            case AcrHttpParse__TlsBufTooLarge(c2, msg):
                                return [sym("body-too-large"), msg, None, "", c2]
                            case AcrHttpParse__TlsBufErr(c2, msg):
                                return [sym("bad-request"), msg, None, "", c2]
                            case AcrHttpParse__TlsBufOk(c2, body, rest1):
                                return [
                                    sym("ok"),
                                    "",
                                    {
                                        sym(":method"): method,
                                        sym(":path"): path,
                                        sym(":query"): query,
                                        sym(":version"): version,
                                        sym(":headers"): headers,
                                        sym(":body"): body,
                                        sym(":fd"): -1,
                                        sym(":tls-conn"): c2,
                                        sym(":keep-alive"): ka,
                                        sym(":write-timeout-ms"): wr_tmo
                                    },
                                    rest1,
                                    c2
                                ]
                elif al_truthy(has_cl):
                    cl0 = headers.get("content-length")
                    cl = (acr_http_parse__parse_nonneg_int(cl0) if stringp(cl0) else -1)
                    if (cl < 0):
                        return [sym("bad-request"), "invalid content-length", None, "", c1]
                    elif (cl > max_body):
                        return [sym("body-too-large"), "body too large", None, "", c1]
                    else:
                        match acr_http_parse__tls_read_exact_body(c1, rest0, cl, rd_tmo):
                            case AcrHttpParse__TlsBufTooLarge(c2, msg):
                                return [sym("body-too-large"), msg, None, "", c2]
                            case AcrHttpParse__TlsBufErr(c2, msg):
                                return [sym("bad-request"), msg, None, "", c2]
                            case AcrHttpParse__TlsBufOk(c2, body, rest1):
                                return [
                                    sym("ok"),
                                    "",
                                    {
                                        sym(":method"): method,
                                        sym(":path"): path,
                                        sym(":query"): query,
                                        sym(":version"): version,
                                        sym(":headers"): headers,
                                        sym(":body"): body,
                                        sym(":fd"): -1,
                                        sym(":tls-conn"): c2,
                                        sym(":keep-alive"): ka,
                                        sym(":write-timeout-ms"): wr_tmo
                                    },
                                    rest1,
                                    c2
                                ]
                else:
                    return [
                        sym("ok"),
                        "",
                        {
                            sym(":method"): method,
                            sym(":path"): path,
                            sym(":query"): query,
                            sym(":version"): version,
                            sym(":headers"): headers,
                            sym(":body"): "",
                            sym(":fd"): -1,
                            sym(":tls-conn"): c1,
                            sym(":keep-alive"): ka,
                            sym(":write-timeout-ms"): wr_tmo
                        },
                        rest0,
                        c1
                    ]

# Response header map accepted by acr-http-response (nil value represents an empty repeated header list).
type AcrHttpParse__HttpRespHeaders = dict[str, str | list[str] | None]

# Returns t if status forbids a response body and an implied Content-Length (1xx, 204, 304).
def acr_http_parse__status_no_body_p(status: int) -> bool:
    return (
        (al_bool((status >= 100)) and al_bool((status < 200))) or
        (al_bool(al_num_eq(status, 204)) or al_bool(al_num_eq(status, 304)))
    )

# Returns t if status is informational (1xx), which a client never takes as the final response to a request.
def acr_http_parse__status_interim_p(status: int) -> bool:
    return (al_bool((status >= 100)) and al_bool((status < 200)))

# Normalizes an HTTP status code to an RFC 9110 3-digit code (100..999), defaulting invalid values to 200.
def acr_http_parse__valid_http_status(status: int) -> int:
    if ((status >= 100) and (status <= 999)):
        return status
    else:
        return 200

# Returns t if any header entry in hdrs specifies Connection containing exact token "close".
# local
def acr_http_parse__headers_close_loop[K, U](hdrs: dict[K, U], keys: list[K]) -> bool:
    if (keys is None):
        return None
    else:
        k0 = head(keys)
        name = acr_http_parse__trim_ows(str(k0))
        if (al_num_eq(al_len(name), 10) and
            al_truthy(acr_http_parse__eq_ci_slice_p(name, 0, 10, "connection")) and
            al_truthy(acr_http_parse__header_has_token_ci_p(acr_http_parse__sanitize_hdr_str(str(hdrs.get(k0))), "close"))):
            return True
        else:
            return acr_http_parse__headers_close_loop(hdrs, tail(keys))

# Returns t if headers map hdrs explicitly sets a Connection header with exact token "close".
def acr_http_parse__headers_closes_conn_p[K, U](hdrs: dict[K, U]) -> bool:
    return acr_http_parse__headers_close_loop(hdrs, map_keys(hdrs))

# Returns t if header map hdrs explicitly sets a Connection header with exact token "close".
def acr_http_parse__hdrs_closes_conn_p(hdrs: AcrHttpParse__HttpRespHeaders) -> bool:
    return (
        (
            acr_http_parse__headers_closes_conn_p(hdrs)
            if (not (al_num_eq(al_len(hdrs), 1) and ("content-type" in hdrs)))
            else None
        )
        if (al_len(hdrs) > 0)
        else None
    )

# Returns a complete wire line for either built-in media type without converting or sanitizing it.
def acr_http_parse__canonical_content_type_line[U](ct: U) -> str | None:
    if al_equal(ct, "application/json; charset=utf-8"):
        return "content-type: application/json; charset=utf-8\r\n"
    elif al_equal(ct, "text/plain; charset=utf-8"):
        return "content-type: text/plain; charset=utf-8\r\n"
    else:
        return None

# Small responses can reuse decimal length strings instead of allocating a conversion per write.
# local
def acr_http_parse__body_length_text(size: int) -> str:
    if (size < 100):
        return al_at(["0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63", "64", "65", "66", "67", "68", "69", "70", "71", "72", "73", "74", "75", "76", "77", "78", "79", "80", "81", "82", "83", "84", "85", "86", "87", "88", "89", "90", "91", "92", "93", "94", "95", "96", "97", "98", "99"], size)
    else:
        return str(size)

# Emits default framing and a canonical Content-Type (or no type) directly into one buffer.
def acr_http_parse__format_simple_response(status_line: str, type_line: str, conn_line: str, body: str, body_size: int, no_body: bool) -> str:
    if al_truthy(no_body):
        return (status_line + type_line + conn_line)
    else:
        return (status_line + type_line + "content-length: " + acr_http_parse__body_length_text(body_size) + "\r\n" + conn_line + body)

# Serializes a complete non-chunked HTTP/1.1 response into a single wire string.
def acr_http_parse__format_http_response_parts(status0: int, hdrs: AcrHttpParse__HttpRespHeaders, body0: str, keep_alive: bool, head_p: bool) -> str:
    status = acr_http_parse__valid_http_status(status0)
    no_body = acr_http_parse__status_no_body_p(status)
    body = ("" if (al_truthy(head_p) or al_truthy(no_body)) else body0)
    status_line = acr_http_parse__format_status_line(status)
    hlen = al_len(hdrs)
    conn_hdr = ("connection: keep-alive\r\n\r\n" if al_truthy(keep_alive) else "connection: close\r\n\r\n")
    if al_num_eq(hlen, 0):
        return acr_http_parse__format_simple_response(status_line, "", conn_hdr, body, al_len(body0), no_body)
    elif (al_num_eq(hlen, 1) and ("content-type" in hdrs)):
        ct = hdrs.get("content-type")
        return acr_http_parse__format_simple_response(status_line, (
            lambda __xar_t18_tmp536:
                (
                    ("content-type: " + acr_http_parse__sanitize_hdr_str(str(ct)) + "\r\n")
                    if (__xar_t18_tmp536 is None)
                    else (lambda line: line)(__xar_t18_tmp536)
                )
        )(acr_http_parse__canonical_content_type_line(ct)), conn_hdr, body, al_len(body0), no_body)
    else:
        keep_cl = al_or(
            (al_bool((not al_truthy(no_body))) if al_truthy(head_p) else None),
            lambda: al_bool(al_num_eq(status, 304))
        )
        ft = acr_http_parse__format_headers_tracked(hdrs, map_keys(hdrs), [status_line], None, None, None, None, al_bool((not al_truthy(keep_cl))), True)
        h1 = al_at(ft, 0)
        has_cl = al_at(ft, 1)
        has_conn = al_at(ft, 2)
        has_te = al_at(ft, 3)
        h2 = (
            h1
            if (al_truthy(no_body) or al_truthy(has_cl) or al_truthy(has_te))
            else cons(("content-length: " + str(al_len(body0)) + "\r\n"), h1)
        )
        h3 = (
            h2
            if al_truthy(has_conn)
            else cons(("connection: keep-alive\r\n" if al_truthy(keep_alive) else "connection: close\r\n"), h2)
        )
        parts = (cons(body, cons("\r\n", h3)) if (al_len(body) > 0) else cons("\r\n", h3))
        return bytes_concat(reverse(parts))

# Drops Content-Length, Transfer-Encoding and every Connection header variant from handler headers.
def acr_http_parse__strip_framing_loop[K, U](hdrs: dict[K, U], keys: list[K]) -> dict[K, U]:
    if (keys is None):
        return hdrs
    else:
        k0 = head(keys)
        name = acr_http_parse__trim_ows(str(k0))
        n = al_len(name)
        drop = al_or(
            (acr_http_parse__eq_ci_slice_p(name, 0, 14, "content-length") if al_num_eq(n, 14) else None),
            lambda: al_or(
                (acr_http_parse__eq_ci_slice_p(name, 0, 17, "transfer-encoding") if al_num_eq(n, 17) else None),
                lambda: (acr_http_parse__eq_ci_slice_p(name, 0, 10, "connection") if al_num_eq(n, 10) else None)
            )
        )
        return acr_http_parse__strip_framing_loop((map_del(hdrs, k0) if al_truthy(drop) else hdrs), tail(keys))

# Copy headers into a canonical (map str str) so HTTPS fallback can attach canonical framing headers.
def acr_http_parse__copy_str_headers[K, U](hdrs: dict[K, U], keys: list[K], acc: dict[str, str]) -> dict[str, str]:
    if (keys is None):
        return acc
    else:
        k0 = head(keys)
        return acr_http_parse__copy_str_headers(hdrs, tail(keys), map_put(acc, str(k0), str(hdrs.get(k0))))

# Format the initial wire head for a chunked, raw HTTP/1.0, or header-only stream response.
def acr_http_parse__stream_head_wire[K, U](status: int, hdrs: dict[K, U], no_body: bool, raw: bool, ka_eff: bool) -> str:
    status_line = acr_http_parse__format_status_line(status)
    hdrs_out = (acr_http_parse__strip_framing_loop(hdrs, map_keys(hdrs)) if al_truthy(raw) else hdrs)
    ft = acr_http_parse__format_headers_tracked(hdrs_out, map_keys(hdrs_out), [status_line], None, None, None, None, True, True)
    h1 = al_at(ft, 0)
    has_conn = al_at(ft, 2)
    h2 = (h1 if (al_truthy(no_body) or al_truthy(raw)) else cons("transfer-encoding: chunked\r\n", h1))
    h3 = (
        h2
        if al_truthy(has_conn)
        else cons(("connection: keep-alive\r\n" if al_truthy(ka_eff) else "connection: close\r\n"), h2)
    )
    return bytes_concat(reverse(cons("\r\n", h3)))

