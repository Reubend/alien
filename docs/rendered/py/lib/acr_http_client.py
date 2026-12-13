# [Alien pure view (python) | 35 fns, 2 structs | 20 effectful]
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

# module acr_http_client

# export: httpclientresp, format-http-request-wire, read-http-response-loop, read-http-response-cap, http-request-impl, tls-read-http-response-loop, tls-read-http-response-cap, https-fetch-pinned-impl, https-fetch-dial-impl, tls-connect-safe, http-ipv4-literal-p, http-authority-split, httprespex, make-httprespex, httprespex-p, httprespex-status, httprespex-version, httprespex-header-list, httprespex-head-bytes, httprespex-body, httprespex-keep-alive, httpreadex, make-httpreadex, httpreadex-p, httpreadex-tag, httpreadex-why, httpreadex-resp, httpreadex-rest, httpreadex-src, read-http-response-ex, tls-read-http-response-ex, httppoolidle, pool-expire-entries, pool-idle-count, pool-expire-idle, pool-exchange, pool-pop-live, pool-headers-safe-p

import acr_net as net

import acr_tls as tls

import acr_http_parse

# Parsed HTTP/1.1 client response record returned by plain TCP and TLS 1.3 client readers.
type AcrHttpClient__HttpClientResp = Annotated[dict[_AlSym, Any], "record :body str, :headers (map str (or str (list str))), :reason str, :status i64, :version str"]

# Copies s[i..n) into sb omitting all ASCII whitespace and control bytes (<= 0x20 or 0x7F).
# local
# !unique: sb: !strbuf
def acr_http_client__strip_wire_atom_loop(s: str, i: int, n: int, sb: Strbuf) -> str:
    if (i >= n):
        return strbuf_to_str(sb)
    else:
        c = al_at(s, i)
        if ((c <= 32) or al_num_eq(c, 127)):
            return acr_http_client__strip_wire_atom_loop(s, al_wrap((i + 1)), n, sb)
        else:
            return acr_http_client__strip_wire_atom_loop(s, al_wrap((i + 1)), n, strbuf_push_byte_bang(sb, c))

# Sanitizes a request-line or Host authority atom against CRLF/CTL/space smuggling (zero-copy when already clean).
# local
def acr_http_client__sanitize_wire_atom(s: str) -> str:
    if al_truthy(wire_atom_p(s)):
        return s
    else:
        return acr_http_client__strip_wire_atom_loop(s, 0, al_len(s), strbuf_new(al_len(s)))

# Formats a validated HTTP/1.1 request wire message with sanitized request-line, headers, Host, Connection, and
# Content-Length. Suppresses Content-Length when Transfer-Encoding is already supplied.
def acr_http_client__format_http_request_wire[K, U](host: str, port: int, method: str, req_path: str, headers: dict[K, U] | None, body: str, keep_alive: bool) -> str:
    hdrs = (headers if mapp(headers) else {})
    req_body = (body if stringp(body) else "")
    safe_method = acr_http_client__sanitize_wire_atom(method)
    safe_path = (lambda sp: (sp if (al_len(sp) > 0) else "/"))(acr_http_client__sanitize_wire_atom(req_path))
    safe_host = acr_http_client__sanitize_wire_atom(host)
    req_line = (safe_method + " " + safe_path + " HTTP/1.1\r\n")
    ft = format_headers_tracked(hdrs, map_keys(hdrs), [req_line], None, None, None, None, True, None)
    h1 = al_at(ft, 0)
    has_cl = al_at(ft, 1)
    has_conn = al_at(ft, 2)
    has_te = al_at(ft, 3)
    has_host = al_at(ft, 4)
    host_hdr = (
        ("[" + safe_host + "]")
        if ((al_len(safe_host) > 0) and
            (bytes_find_byte(safe_host, 0, 58) >= 0) and
            (not al_num_eq(al_at(safe_host, 0), 91)))
        else safe_host
    )
    h2 = (h1 if al_truthy(has_host) else cons(("Host: " + host_hdr + ":" + str(port) + "\r\n"), h1))
    h3 = (
        h2
        if al_truthy(has_conn)
        else cons(("Connection: keep-alive\r\n" if al_truthy(keep_alive) else "Connection: close\r\n"), h2)
    )
    h4 = (
        h3
        if (al_truthy(has_cl) or
            al_truthy(has_te) or
            (al_num_eq(al_len(req_body), 0) and
                (al_equal(safe_method, "GET") or al_equal(safe_method, "HEAD"))))
        else cons(("Content-Length: " + str(al_len(req_body)) + "\r\n"), h3)
    )
    parts = (cons(req_body, cons("\r\n", h4)) if (al_len(req_body) > 0) else cons("\r\n", h4))
    return bytes_concat(reverse(parts))

# read-http-response-cap with the default 16 MiB response body bound.
# !caps: !io
def acr_http_client__read_http_response_loop(fd: int, buf: str, method: str, timeout_ms: int, rem_1xx: int) -> tuple[AcrHttpClient__HttpClientResp | None, bool]:
    return acr_http_client__read_http_response_cap(fd, buf, method, timeout_ms, rem_1xx, 16777216)

# Reads and parses an HTTP/1.1 response from connected socket fd, skipping bounded 1xx interim
# responses (other than 101 Switching Protocols) per RFC 9110/9112 before parsing the final response;
# a body (declared or read) over max-body fails the read.
# !caps: !io
def acr_http_client__read_http_response_cap(fd: int, buf: str, method: str, timeout_ms: int, rem_1xx: int, max_body: int) -> tuple[AcrHttpClient__HttpClientResp | None, bool]:
    hr = read_header_block(fd, buf, 65536, timeout_ms, 0)
    if (not al_eq(al_at(hr, 0), sym("ok"))):
        return cons(None, None)
    else:
        hdr_block = al_at(hr, 1)
        rest0 = al_at(hr, 2)
        hblen = al_len(hdr_block)
        first_crlf = string_find(hdr_block, "\r\n", 0)
        sline = (al_sub(hdr_block, 0, first_crlf) if (first_crlf >= 0) else hdr_block)
        hdr_start = (al_wrap((first_crlf + 2)) if (first_crlf >= 0) else hblen)
        sl = (
            parse_status_line(sline)
            if al_truthy(http_head_framing_ok_p(hdr_block))
            else [sym("err"), "invalid header framing", 0, ""]
        )
        if (not al_eq(al_at(sl, 0), sym("ok"))):
            return cons(None, None)
        else:
            version = al_at(sl, 1)
            status = al_at(sl, 2)
            reason = al_at(sl, 3)
            headers0 = http_parse_headers(hdr_block, hdr_start, hblen)
            headers = ({} if (headers0 is None) else headers0)
            has_te = al_bool(("transfer-encoding" in headers))
            te0 = (headers.get("transfer-encoding") if al_truthy(has_te) else "")
            te = (te0 if stringp(te0) else "")
            has_cl = al_bool(("content-length" in headers))
            is_interim = (
                al_bool((status >= 100)) and
                (al_bool((status < 200)) and al_bool((not al_num_eq(status, 101))))
            )
            upgrade = (
                al_bool(al_num_eq(status, 101)) or
                (al_equal(method, "CONNECT") and (al_bool((status >= 200)) and al_bool((status < 300))))
            )
            no_body = (
                upgrade
                if al_truthy(upgrade)
                else (
                    al_equal(method, "HEAD") or
                    (al_bool(al_num_eq(status, 204)) or al_bool(al_num_eq(status, 304)))
                )
            )
            if (headers0 is None):
                return cons(None, None)
            elif al_truthy(is_interim):
                if (al_truthy(has_te) or al_truthy(has_cl) or (rem_1xx <= 0)):
                    return cons(None, None)
                else:
                    return acr_http_client__read_http_response_cap(fd, rest0, method, timeout_ms, al_wrap((rem_1xx - 1)), max_body)
            elif ((al_num_eq(status, 101) or al_num_eq(status, 204)) and
                (al_truthy(has_te) or al_truthy(has_cl))):
                return cons(None, None)
            elif al_truthy(no_body):
                return cons(
                    {
                        sym(":status"): status,
                        sym(":reason"): reason,
                        sym(":version"): version,
                        sym(":headers"): headers,
                        sym(":body"): ""
                    },
                    None
                )
            elif (al_truthy(has_te) and al_truthy(has_cl)):
                return cons(None, None)
            else:
                cl0 = (headers.get("content-length") if al_truthy(has_cl) else "")
                cl = (http_parse_nonneg_int(cl0) if (al_truthy(has_cl) and stringp(cl0)) else -1)
                br = ((
                    http_read_chunked(fd, rest0, max_body, timeout_ms)
                    if al_equal(http_ascii_lower(http_trim_ows(te)), "chunked")
                    else [sym("err"), "unsupported transfer encoding", ""]
                ) if al_truthy(has_te) else ((
                    http_read_exact_body(fd, rest0, cl, timeout_ms)
                    if ((cl >= 0) and (cl <= max_body))
                    else [sym("err"), "invalid content length", ""]
                ) if al_truthy(has_cl) else (read_until_eof_loop(fd, max_body, timeout_ms, al_len(rest0), [rest0]) if (al_len(rest0) > 0) else read_until_eof_loop(fd, max_body, timeout_ms, 0, None))))
                if (not al_eq(al_at(br, 0), sym("ok"))):
                    return cons(None, None)
                else:
                    return cons(
                        {
                            sym(":status"): status,
                            sym(":reason"): reason,
                            sym(":version"): version,
                            sym(":headers"): headers,
                            sym(":body"): al_at(br, 1)
                        },
                        (
                            (
                                (
                                    http_should_keep_alive_p(version, headers)
                                    if (not (al_truthy(has_te) and al_equal(version, "HTTP/1.0")))
                                    else None
                                )
                                if al_num_eq(al_len(al_at(br, 2)), 0)
                                else None
                            )
                            if al_truthy((has_te if al_truthy(has_te) else has_cl))
                            else None
                        )
                    )

# Reads and parses an HTTP/1.1 response from connected socket fd, returning response record or nil.
# local
# !caps: !io
def acr_http_client__read_http_response(fd: int, method: str, timeout_ms: int) -> AcrHttpClient__HttpClientResp | None:
    return head(acr_http_client__read_http_response_loop(fd, "", method, timeout_ms, 16))

# Validates the request target and performs the request for acr-http-request, returning the response or nil.
# !caps: !io
def acr_http_client__http_request_impl[K, U](host: str, port: int, method: str, path: str, headers: dict[K, U] | None, body: str, timeout_ms: int) -> AcrHttpClient__HttpClientResp | None:
    req_path = (path if (stringp(path) and (al_len(path) > 0)) else "/")
    if (not (stringp(method) and
        al_truthy(http_token_range_p(method, 0, al_len(method))) and
        al_truthy(wire_atom_p(req_path)) and
        al_truthy(wire_atom_p(host)))):
        return None
    else:
        return acr_http_client__acr_http_send_request(host, port, method, req_path, headers, body, timeout_ms)

# Connects, writes one validated HTTP/1.1 request, and reads the response for acr-http-request.
# local
# !caps: !io
def acr_http_client__acr_http_send_request[K, U](host: str, port: int, method: str, req_path: str, headers: dict[K, U] | None, body: str, timeout_ms: int) -> AcrHttpClient__HttpClientResp | None:
    fd = net.acr_tcp_connect_opt(host, port, timeout_ms)
    if (fd is None):
        return None
    else:
        wire = acr_http_client__format_http_request_wire(host, port, method, req_path, headers, body, None)
        nw = net.acr_tcp_write_opt(fd, wire, timeout_ms)
        if ((nw is None) or (not al_num_eq(nw, al_len(wire)))):
            net.acr_tcp_close(fd)
            return None
        else:
            resp = acr_http_client__read_http_response(fd, method, timeout_ms)
            net.acr_tcp_close(fd)
            return resp

# tls-read-http-response-cap with the default 16 MiB response body bound.
# !caps: !io
def acr_http_client__tls_read_http_response_loop(conn: tls.Tlsconnection, buf: str, method: str, timeout_ms: int, rem_1xx: int) -> tuple[str, AcrHttpClient__HttpClientResp | None, str, tls.Tlsconnection]:
    return acr_http_client__tls_read_http_response_cap(conn, buf, method, timeout_ms, rem_1xx, 16777216)

# Reads and parses an HTTP/1.1 response over TLS 1.3, skipping bounded 1xx interim responses
# (other than 101 Switching Protocols) per RFC 9110/9112; a body over max-body fails the read.
# Returns #('ok resp next-buf conn1) or #('err nil "" conn1).
# !caps: !io
def acr_http_client__tls_read_http_response_cap(conn: tls.Tlsconnection, buf: str, method: str, timeout_ms: int, rem_1xx: int, max_body: int) -> tuple[str, AcrHttpClient__HttpClientResp | None, str, tls.Tlsconnection]:
    __xar_m = tls_read_header_block(conn, buf, 65536, timeout_ms, 0)
    if False:
        return [sym("err"), None, "", c1]
    elif False:
        hblen = al_len(hdr_block)
        first_crlf = string_find(hdr_block, "\r\n", 0)
        sline = (al_sub(hdr_block, 0, first_crlf) if (first_crlf >= 0) else hdr_block)
        hdr_start = (al_wrap((first_crlf + 2)) if (first_crlf >= 0) else hblen)
        sl = (
            parse_status_line(sline)
            if al_truthy(http_head_framing_ok_p(hdr_block))
            else [sym("err"), "invalid header framing", 0, ""]
        )
        if (not al_eq(al_at(sl, 0), sym("ok"))):
            return [sym("err"), None, "", c1]
        else:
            version = al_at(sl, 1)
            status = al_at(sl, 2)
            reason = al_at(sl, 3)
            headers0 = http_parse_headers(hdr_block, hdr_start, hblen)
            headers = ({} if (headers0 is None) else headers0)
            has_te = al_bool(("transfer-encoding" in headers))
            te0 = (headers.get("transfer-encoding") if al_truthy(has_te) else "")
            te = (te0 if stringp(te0) else "")
            has_cl = al_bool(("content-length" in headers))
            is_interim = (
                al_bool((status >= 100)) and
                (al_bool((status < 200)) and al_bool((not al_num_eq(status, 101))))
            )
            upgrade = (
                al_bool(al_num_eq(status, 101)) or
                (al_equal(method, "CONNECT") and (al_bool((status >= 200)) and al_bool((status < 300))))
            )
            no_body = (
                upgrade
                if al_truthy(upgrade)
                else (
                    al_equal(method, "HEAD") or
                    (al_bool(al_num_eq(status, 204)) or al_bool(al_num_eq(status, 304)))
                )
            )
            if (headers0 is None):
                return [sym("err"), None, "", c1]
            elif al_truthy(is_interim):
                if (al_truthy(has_te) or al_truthy(has_cl) or (rem_1xx <= 0)):
                    return [sym("err"), None, "", c1]
                else:
                    return acr_http_client__tls_read_http_response_cap(c1, rest0, method, timeout_ms, al_wrap((rem_1xx - 1)), max_body)
            elif ((al_num_eq(status, 101) or al_num_eq(status, 204)) and
                (al_truthy(has_te) or al_truthy(has_cl))):
                return [sym("err"), None, "", c1]
            elif al_truthy(no_body):
                return [
                    sym("ok"),
                    {
                        sym(":status"): status,
                        sym(":reason"): reason,
                        sym(":version"): version,
                        sym(":headers"): headers,
                        sym(":body"): ""
                    },
                    rest0,
                    c1
                ]
            elif (al_truthy(has_te) and al_truthy(has_cl)):
                return [sym("err"), None, "", c1]
            elif al_truthy(has_te):
                if (not al_equal(http_ascii_lower(http_trim_ows(te)), "chunked")):
                    return [sym("err"), None, "", c1]
                else:
                    __xar_m_2 = tls_read_chunked_loop(c1, rest0, max_body, timeout_ms, 0, None)
                    if False:
                        return [sym("err"), None, "", c2]
                    elif False:
                        return [sym("err"), None, "", c2]
                    elif False:
                        return [
                            sym("ok"),
                            {
                                sym(":status"): status,
                                sym(":reason"): reason,
                                sym(":version"): version,
                                sym(":headers"): headers,
                                sym(":body"): body
                            },
                            rest1,
                            c2
                        ]
                    else:
                        return None
            elif al_truthy(has_cl):
                cl0 = headers.get("content-length")
                cl = (http_parse_nonneg_int(cl0) if stringp(cl0) else -1)
                if ((cl < 0) or (cl > max_body)):
                    return [sym("err"), None, "", c1]
                else:
                    __xar_m_2 = tls_read_exact_body(c1, rest0, cl, timeout_ms)
                    if False:
                        return [sym("err"), None, "", c2]
                    elif False:
                        return [sym("err"), None, "", c2]
                    elif False:
                        return [
                            sym("ok"),
                            {
                                sym(":status"): status,
                                sym(":reason"): reason,
                                sym(":version"): version,
                                sym(":headers"): headers,
                                sym(":body"): body
                            },
                            rest1,
                            c2
                        ]
                    else:
                        return None
            else:
                br = (
                    tls_read_until_eof_loop(c1, max_body, timeout_ms, al_len(rest0), [rest0])
                    if (al_len(rest0) > 0)
                    else tls_read_until_eof_loop(c1, max_body, timeout_ms, 0, None)
                )
                __xar_m_2 = br
                if False:
                    return [sym("err"), None, "", c2]
                elif False:
                    return [sym("err"), None, "", c2]
                elif False:
                    return [
                        sym("ok"),
                        {
                            sym(":status"): status,
                            sym(":reason"): reason,
                            sym(":version"): version,
                            sym(":headers"): headers,
                            sym(":body"): body
                        },
                        rest1,
                        c2
                    ]
                else:
                    return None
    else:
        return None

# Decimal value of s[i, hi), or -1 when any byte is not an ASCII digit.
# local
def acr_http_client__dec_val(s: str, i: int, hi: int, acc: int) -> int:
    if (i >= hi):
        return acc
    elif ((al_at(s, i) < 48) or (al_at(s, i) > 57)):
        return -1
    else:
        return acr_http_client__dec_val(s, al_wrap((i + 1)), hi, al_wrap((al_wrap((acc * 10)) + al_wrap((al_at(s, i) - 48)))))

# True when s[lo, hi) is a canonical decimal (1-5 digits, no leading zero) within [min-v, max-v].
# local
def acr_http_client__dec_ok_p(s: str, lo: int, hi: int, min_v: int, max_v: int) -> bool:
    n = al_wrap((hi - lo))
    return (
        (
            (
                (
                    lambda v:
                        (al_bool((v >= min_v)) and al_bool((v <= max_v)))
                )(acr_http_client__dec_val(s, lo, hi, 0))
                if (al_num_eq(n, 1) or (not al_num_eq(al_at(s, lo), 48)))
                else None
            )
            if (n <= 5)
            else None
        )
        if (n > 0)
        else None
    )

# True when ip[i..] completes a canonical IPv4 dotted quad.
# local
def acr_http_client__ipv4_octets_p(ip: str, i: int, n: int, parts: int) -> bool:
    d = bytes_find_byte(ip, i, 46)
    e = (n if (d < 0) else d)
    if (not al_truthy(acr_http_client__dec_ok_p(ip, i, e, 0, 255))):
        return None
    elif (d < 0):
        return al_bool(al_num_eq(parts, 3))
    else:
        return (
            acr_http_client__ipv4_octets_p(ip, al_wrap((d + 1)), n, al_wrap((parts + 1)))
            if (parts < 3)
            else None
        )

# True when ip is a canonical IPv4 dotted quad (no leading zeros), the only literal ACR TCP and TLS dial verbatim.
def acr_http_client__http_ipv4_literal_p(ip: str) -> bool:
    return (acr_http_client__ipv4_octets_p(ip, 0, al_len(ip), 0) if (al_len(ip) <= 15) else None)

# True when every byte of s[i, hi) is an ASCII letter, digit or '.', plus '-'/'_' (reg-name) or ':' (v6).
# local
def acr_http_client__host_chars_p(s: str, i: int, hi: int, v6: bool) -> bool:
    if (i >= hi):
        return True
    else:
        c = al_at(s, i)
        return (
            acr_http_client__host_chars_p(s, al_wrap((i + 1)), hi, v6)
            if al_truthy((
                True
                if ((c >= 48) and (c <= 57))
                else (
                    True
                    if ((c >= 97) and (c <= 122))
                    else (
                        True
                        if ((c >= 65) and (c <= 90))
                        else (
                            True
                            if al_num_eq(c, 46)
                            else (
                                al_bool(al_num_eq(c, 58))
                                if al_truthy(v6)
                                else (al_bool(al_num_eq(c, 45)) or al_bool(al_num_eq(c, 95)))
                            )
                        )
                    )
                )
            ))
            else None
        )

# Split a "host[:port]" or "[v6][:port]" authority into (host . port) with brackets stripped and port 0 when
# absent; host is "" when the authority is invalid (CTL, space, userinfo, path, bad port, or over 262 bytes).
def acr_http_client__http_authority_split(a: str) -> tuple[str, int]:
    n = al_len(a)
    if (al_num_eq(n, 0) or (n > 262)):
        return cons("", 0)
    elif al_num_eq(al_at(a, 0), 91):
        rb = bytes_find_byte(a, 0, 93)
        if (not ((rb > 1) and al_truthy(acr_http_client__host_chars_p(a, 1, rb, True)))):
            return cons("", 0)
        elif al_num_eq(al_wrap((rb + 1)), n):
            return cons(al_sub(a, 1, rb), 0)
        elif (al_num_eq(al_at(a, al_wrap((rb + 1))), 58) and
            al_truthy(acr_http_client__dec_ok_p(a, al_wrap((rb + 2)), n, 1, 65535))):
            return cons(al_sub(a, 1, rb), acr_http_client__dec_val(a, al_wrap((rb + 2)), n, 0))
        else:
            return cons("", 0)
    else:
        c = bytes_find_byte(a, 0, 58)
        if (c < 0):
            return cons((a if al_truthy(acr_http_client__host_chars_p(a, 0, n, None)) else ""), 0)
        elif ((c > 0) and
            al_truthy(acr_http_client__host_chars_p(a, 0, c, None)) and
            al_truthy(acr_http_client__dec_ok_p(a, al_wrap((c + 1)), n, 1, 65535))):
            return cons(al_sub(a, 0, c), acr_http_client__dec_val(a, al_wrap((c + 1)), n, 0))
        else:
            return cons("", 0)

# Write one request on an established TLS connection, read the response and close the connection.
# local
# !caps: !io
def acr_http_client__tls_exchange_once[K, U](conn: tls.Tlsconnection, host: str, port: int, method: str, req_path: str, headers: dict[K, U] | None, body: str, timeout_ms: int) -> AcrHttpClient__HttpClientResp | None:
    wire = acr_http_client__format_http_request_wire(host, port, method, req_path, headers, body, None)
    c2 = tls.acr_tls_write(conn, wire)
    if (c2 is None):
        return None
    else:
        rr = acr_http_client__tls_read_http_response_loop(c2, "", method, timeout_ms, 16)
        tls.acr_tls_close(al_at(rr, 3))
        if al_eq(al_at(rr, 0), sym("ok")):
            return al_at(rr, 1)
        else:
            return None

# True when method and request target are valid for one HTTP/1.1 request line.
# local
def acr_http_client__request_target_ok_p(method: str, req_path: str) -> bool:
    return (
        (wire_atom_p(req_path) if al_truthy(http_token_range_p(method, 0, al_len(method))) else None)
        if stringp(method)
        else None
    )

# Internal implementation of acr-https-fetch-pinned returning (? HttpClientResp).
# !caps: (!io !fs-ro)
def acr_http_client__https_fetch_pinned_impl[K, U](host: str, port: int, method: str, path: str, headers: dict[K, U] | None, body: str, expected_pub: str, timeout_ms: int) -> AcrHttpClient__HttpClientResp | None:
    req_path = (path if (stringp(path) and (al_len(path) > 0)) else "/")
    if (not (al_truthy(acr_http_client__request_target_ok_p(method, req_path)) and
        al_truthy(wire_atom_p(host)) and
        al_num_eq(al_len(expected_pub), 32))):
        return None
    else:
        conn = tls.acr_tls_connect_pinned(host, port, expected_pub, timeout_ms)
        if (conn is None):
            return None
        else:
            return acr_http_client__tls_exchange_once(conn, host, port, method, req_path, headers, body, timeout_ms)

# Fail-closed acr-tls-connect-opts: a CA or client identity load that throws (non-PEM string read as a path,
# NUL byte, missing or unreadable file) yields nil before any socket is opened instead of unwinding the caller.
# !caps: (!io !fs-ro !try)
def acr_http_client__tls_connect_safe(host: str, port: int, sni: str, opts: dict[str, str]) -> tls.Tlsconnection | None:
    r = xa_try((lambda : tls.acr_tls_connect_opts(host, port, sni, opts)))
    if (vecp(r) and al_eq(al_at(r, 0), sym("ok"))):
        return al_at(r, 1)
    else:
        return None

# One-shot DNS-rebind-safe HTTPS: dials the canonical IPv4 dial-ip verbatim while sending the non-empty DNS name
# sni as TLS server name (and as the default Host). tls-opts are acr-tls-connect-opts options that must carry a
# 32-byte 'pin or a 'ca-pem (checked against sni) and never 'insecure-skip-verify; returns nil (never throws) on
# bad input before connecting, on an unloadable 'ca-pem or client identity, or on any TLS/HTTP failure.
# !caps: (!io !fs-ro !try)
def acr_http_client__https_fetch_dial_impl[K, U](dial_ip: str, port: int, sni: str, method: str, path: str, headers: dict[K, U] | None, body: str, tls_opts: dict[str, str], timeout_ms: int) -> AcrHttpClient__HttpClientResp | None:
    req_path = (path if (stringp(path) and (al_len(path) > 0)) else "/")
    pin = al_map_get_or(tls_opts, sym("pin"), "")
    if (not (al_truthy(acr_http_client__request_target_ok_p(method, req_path)) and
        al_truthy(acr_http_client__http_ipv4_literal_p(dial_ip)) and
        (port > 0) and
        (port <= 65535) and
        (al_len(sni) > 0) and
        al_equal(acr_http_client__http_authority_split(sni), cons(sni, 0)) and
        al_equal(al_map_get_or(tls_opts, sym("insecure-skip-verify"), "false"), "false") and
        (al_num_eq(al_len(pin), 32) or
            (al_equal(pin, "") and (al_len(al_map_get_or(tls_opts, sym("ca-pem"), "")) > 0))))):
        return None
    else:
        conn = acr_http_client__tls_connect_safe(dial_ip, port, sni, map_put(tls_opts, sym("timeout-ms"), str(timeout_ms)))
        if (conn is None):
            return None
        else:
            return acr_http_client__tls_exchange_once(conn, sni, port, method, req_path, headers, body, timeout_ms)

# Typed final response: status, version, raw header lines (name . value) in wire order, the final head's raw byte
# count, the body, and whether the connection may be pooled (RFC 9112 framing, no bytes past the body).
@dataclass(frozen=True)
class AcrHttpClient__HttpRespEx:
    status: int
    version: str
    header_list: list[tuple[str, str]]
    head_bytes: int
    body: str
    keep_alive: bool

# Outcome of an -ex read: tag 'ok (resp set), 'timeout, 'head-too-large, 'body-too-large, 'protocol, 'closed (clean
# EOF before any response byte), 'reset0 (a read failure before any byte) or 'reset; a detail, the rest and the source.
@dataclass(frozen=True)
class AcrHttpClient__HttpReadEx:
    tag: str
    why: str
    resp: AcrHttpClient__HttpRespEx | None
    rest: str
    src: Dlsrc

# HttpReadEx of a failed -dl read: 'too-large becomes big, a clean EOF or read failure before any byte of the first
# head becomes 'closed / 'reset0. EOF or transport failure after any response bytes is 'reset.
# local
def acr_http_client__ex_fail(r: Dlres, first: bool, big: str) -> AcrHttpClient__HttpReadEx:
    tg = dlres_tag(r)
    return acr_http_client__make_httpreadex(
        (sym("timeout") if al_eq(tg, sym("timeout")) else (big if al_eq(tg, sym("too-large")) else (sym("closed") if (al_truthy(first) and al_eq(tg, sym("eof"))) else (sym("reset0") if (al_truthy(first) and al_eq(tg, sym("err"))) else (sym("reset") if (al_eq(tg, sym("err")) or
            al_eq(tg, sym("err-partial")) or
            al_eq(tg, sym("eof")) or
            al_eq(tg, sym("eof-partial"))) else sym("protocol")))))),
        dlres_data(r),
        None,
        "",
        dlres_src(r)
    )

# Raw (name . OWS-trimmed value) header lines of the validated head blk[i, n) in wire order.
# local
def acr_http_client__raw_header_list(blk: str, i: int, n: int, acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (i >= n):
        return reverse(acc)
    else:
        e0 = string_find(blk, "\r\n", i)
        e = (n if ((e0 < 0) or (e0 > n)) else e0)
        c = bytes_find_byte(blk, i, 58)
        return acr_http_client__raw_header_list(blk, al_wrap((e + 2)), n, (
            acc
            if ((c < 0) or (c > e))
            else cons(cons(al_sub(blk, i, c), http_trim_ows(al_sub(blk, al_wrap((c + 1)), e))), acc)
        ))

# One HTTP/1.1 response from s (buf already buffered) before the absolute monotonic deadline dl: the raw bytes of every
# interim 1xx head (at most 8; 101 is 'protocol "switching-protocols") and of the final head count against one
# cumulative max-head cap, enforced before any body byte is parsed or read; the body is capped at max-body.
# !caps: !io
def acr_http_client__read_http_response_ex(s: Dlsrc, buf: str, method: str, dl: int, max_head: int, max_body: int) -> AcrHttpClient__HttpReadEx:
    return acr_http_client__resp_ex_loop(s, buf, method, dl, max_head, max_body, 0, 0)

# read-http-response-ex over a TLS 1.3 connection (the result's source carries the latest connection).
# !caps: !io
def acr_http_client__tls_read_http_response_ex(conn: tls.Tlsconnection, buf: str, method: str, dl: int, max_head: int, max_body: int) -> AcrHttpClient__HttpReadEx:
    return acr_http_client__read_http_response_ex(dltls(conn), buf, method, dl, max_head, max_body)

# Head loop of read-http-response-ex: used raw head bytes so far and n interim heads consumed.
# local
# !caps: !io
def acr_http_client__resp_ex_loop(s: Dlsrc, buf: str, method: str, dl: int, max_head: int, max_body: int, used: int, n: int) -> AcrHttpClient__HttpReadEx:
    hr = (
        make_dlres(sym("too-large"), "head too large", "", s)
        if (al_wrap((max_head - used)) < 4)
        else read_header_range_dl(s, buf, "\r\n\r\n", al_wrap((al_wrap((max_head - used)) - 4)), dl)
    )
    if (not al_eq(dlres_tag(hr), sym("ok"))):
        return acr_http_client__ex_fail(hr, al_bool(al_num_eq(used, 0)), sym("head-too-large"))
    else:
        blk = dlres_data(hr)
        s1 = dlres_src(hr)
        fc0 = string_find(blk, "\r\n", 0)
        fc = (al_len(blk) if (fc0 < 0) else fc0)
        hs = (al_len(blk) if (fc0 < 0) else al_wrap((fc0 + 2)))
        sl = (
            parse_status_line(al_sub(blk, 0, fc))
            if al_truthy(http_head_framing_ok_p(blk))
            else [sym("err"), "invalid header framing", 0, ""]
        )
        hm = http_parse_headers(blk, hs, al_len(blk))
        st = al_at(sl, 2)
        if ((not al_eq(al_at(sl, 0), sym("ok"))) or (hm is None)):
            return acr_http_client__make_httpreadex(sym("protocol"), "malformed response head", None, "", s1)
        elif al_num_eq(st, 101):
            return acr_http_client__make_httpreadex(sym("protocol"), "switching-protocols", None, "", s1)
        elif ((st >= 100) and (st < 200)):
            if (("transfer-encoding" in hm) or ("content-length" in hm)):
                return acr_http_client__make_httpreadex(
                    sym("protocol"),
                    "framing header in interim response",
                    None,
                    "",
                    s1
                )
            elif (n >= 8):
                return acr_http_client__make_httpreadex(sym("head-too-large"), "too many interim heads", None, "", s1)
            else:
                return acr_http_client__resp_ex_loop(s1, dlres_rest(hr), method, dl, max_head, max_body, al_wrap((used + al_wrap((al_len(blk) + 4)))), al_wrap((n + 1)))
        else:
            return acr_http_client__resp_ex_body(s1, dlres_rest(hr), method, dl, max_body, al_at(sl, 1), st, hm, acr_http_client__raw_header_list(blk, hs, al_len(blk), None), al_wrap((al_len(blk) + 4)))

# Body of a final response (RFC 9112 framing: HEAD, 204 and 304 have none; Transfer-Encoding with Content-Length,
# a non-chunked coding or a bad length is 'protocol; a declared length over max-body fails before any body read).
# local
# !caps: !io
def acr_http_client__resp_ex_body(s: Dlsrc, rest: str, method: str, dl: int, max_body: int, ver: str, status: int, hm: Httpheaders, hl: list[tuple[str, str]], hb: int) -> AcrHttpClient__HttpReadEx:
    has_te = al_bool(("transfer-encoding" in hm))
    has_cl = al_bool(("content-length" in hm))
    te0 = (hm.get("transfer-encoding") if al_truthy(has_te) else "")
    te = (te0 if stringp(te0) else "")
    cl0 = (hm.get("content-length") if al_truthy(has_cl) else "")
    cl = (http_parse_nonneg_int(cl0) if stringp(cl0) else -1)
    no_body = (
        al_equal(method, "HEAD") or
        (
            al_bool(al_num_eq(status, 204)) or
            (
                al_bool(al_num_eq(status, 304)) or
                (al_equal(method, "CONNECT") and (al_bool((status >= 200)) and al_bool((status < 300))))
            )
        )
    )
    br = (make_dlres(sym("bad"), "framing header in 204 response", "", s) if (al_num_eq(status, 204) and (al_truthy(has_te) or al_truthy(has_cl))) else (make_dlres(sym("ok"), "", rest, s) if al_truthy(no_body) else (make_dlres(sym("bad"), "transfer-encoding with content-length", "", s) if (al_truthy(has_te) and al_truthy(has_cl)) else ((
        read_chunked_loop_dl(s, rest, max_body, dl, 0, None)
        if al_equal(http_ascii_lower(http_trim_ows(te)), "chunked")
        else make_dlres(sym("bad"), "unsupported transfer encoding", "", s)
    ) if al_truthy(has_te) else (make_dlres(sym("bad"), "invalid content length", "", s) if (al_truthy(has_cl) and (cl < 0)) else (make_dlres(sym("too-large"), "body too large", "", s) if (al_truthy(has_cl) and (cl > max_body)) else (read_exact_loop_dl(s, rest, cl, dl) if al_truthy(has_cl) else read_until_eof_dl(s, (None if al_equal(rest, "") else [rest]), al_len(rest), max_body, dl))))))))
    if (not al_eq(dlres_tag(br), sym("ok"))):
        return acr_http_client__ex_fail(br, None, sym("body-too-large"))
    else:
        return acr_http_client__make_httpreadex(
            sym("ok"),
            "",
            acr_http_client__make_httprespex(
                status,
                ver,
                hl,
                hb,
                dlres_data(br),
                (
                    (
                        (
                            (
                                (
                                    (
                                        http_should_keep_alive_p(ver, hm)
                                        if al_truthy((lambda __xar_m: (al_bool(al_num_eq(al_len(tls.acr_tls_read_ahead(c)), 0)) if False else True))(dlres_src(br)))
                                        else None
                                    )
                                    if (not (al_truthy(has_te) and al_equal(ver, "HTTP/1.0")))
                                    else None
                                )
                                if al_num_eq(al_len(dlres_rest(br)), 0)
                                else None
                            )
                            if al_truthy((has_te if al_truthy(has_te) else has_cl))
                            else None
                        )
                        if (not al_equal(method, "CONNECT"))
                        else None
                    )
                    if (not al_truthy(no_body))
                    else None
                )
            ),
            dlres_rest(br),
            dlres_src(br)
        )

# Each origin has a bounded list of truly idle sockets with monotonic expiries.
type AcrHttpClient__HttpPoolIdle = dict[str, list[tuple[int, int]]]

# Tail-recursive helper closing expired idle entries in O(1) stack while preserving live entry order.
# local
# !caps: !io
def acr_http_client__pool_expire_entries_loop(entries: list[tuple[int, int]], now: int, stop: bool, acc: list[tuple[int, int]]) -> list[tuple[int, int]]:
    if (entries is None):
        return reverse(acc)
    elif (al_truthy(stop) or (tail(head(entries)) <= now)):
        net.acr_tcp_close(head(head(entries)))
        return acr_http_client__pool_expire_entries_loop(tail(entries), now, stop, acc)
    else:
        return acr_http_client__pool_expire_entries_loop(tail(entries), now, stop, cons(head(entries), acc))

# Closes expired entries without probing TCP or waiting for network activity.
# !caps: !io
def acr_http_client__pool_expire_entries(entries: list[tuple[int, int]], now: int, stop: bool) -> list[tuple[int, int]]:
    return acr_http_client__pool_expire_entries_loop(entries, now, stop, None)

# Tail-recursive helper summing idle socket counts across origin keys in O(1) stack.
# local
def acr_http_client__pool_idle_count_loop(idle: AcrHttpClient__HttpPoolIdle, keys: list[str], acc: int) -> int:
    if (keys is None):
        return acc
    else:
        return acr_http_client__pool_idle_count_loop(idle, tail(keys), al_wrap((acc + al_len(idle.get(head(keys))))))

# Counts sockets rather than origins for the public idle statistic.
def acr_http_client__pool_idle_count(idle: AcrHttpClient__HttpPoolIdle, keys: list[str]) -> int:
    return acr_http_client__pool_idle_count_loop(idle, keys, 0)

# Releases expired sockets during a sweep, or all sockets on graceful stop.
# !caps: !io
def acr_http_client__pool_expire_idle(idle: AcrHttpClient__HttpPoolIdle, keys: list[str], now_ns: int, stop: bool) -> AcrHttpClient__HttpPoolIdle:
    if (keys is None):
        return idle
    else:
        key = head(keys)
        entries = acr_http_client__pool_expire_entries(idle.get(key), now_ns, stop)
        return acr_http_client__pool_expire_idle((map_del(idle, key) if (entries is None) else map_put(idle, key, entries)), tail(keys), now_ns, stop)

# Reports write completion separately so stale-cache failures are not counted as hits.
# !caps: !io
def acr_http_client__pool_exchange(fd: int, wire: str, method: str, timeout_ms: int) -> tuple[AcrHttpClient__HttpClientResp | None, bool, bool]:
    __xar_t18_tmp317 = net.acr_tcp_write_opt(fd, wire, timeout_ms)
    if (__xar_t18_tmp317 is None):
        return [None, None, None]
    else:
        nw = __xar_t18_tmp317
        if al_num_eq(nw, al_len(wire)):
            result = acr_http_client__read_http_response_loop(fd, "", method, timeout_ms, 16)
            return [head(result), tail(result), True]
        else:
            return [None, None, None]

# Pops the first non-expired idle socket for an origin, closing any expired entries found.
# !caps: !io
def acr_http_client__pool_pop_live(entries: list[tuple[int, int]], now: int) -> tuple[int | None, list[tuple[int, int]]]:
    if (entries is None):
        return cons(None, None)
    elif (tail(head(entries)) <= now):
        net.acr_tcp_close(head(head(entries)))
        return acr_http_client__pool_pop_live(tail(entries), now)
    else:
        return cons(head(head(entries)), tail(entries))

# Rejects caller-controlled framing and connection headers, including case aliases and lists.
def acr_http_client__pool_headers_safe_p[K, U](headers: dict[K, U], keys: list[K]) -> bool:
    if (keys is None):
        return True
    else:
        name = http_ascii_lower(http_trim_ows(str(head(keys))))
        return (
            acr_http_client__pool_headers_safe_p(headers, tail(keys))
            if (not (al_equal(name, "transfer-encoding") or
                al_equal(name, "content-length") or
                al_equal(name, "connection")))
            else None
        )

