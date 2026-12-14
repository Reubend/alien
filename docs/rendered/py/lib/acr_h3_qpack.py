# [Alien pure view (python) | 79 fns, 6 structs | 0 effectful]
from __future__ import annotations
from dataclasses import dataclass
# Alien semantics helpers used below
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_h3_qpack

# export: qpackentry, make-qpackentry, qpackentry-abs-idx, qpackentry-name, qpackentry-value, qpackentry-size, qpacksecref, make-qpacksecref, qpacksecref-ric, qpacksecref-min-ref, qpacktable, make-qpacktable, qpacktable-max-cap, qpacktable-peer-max-cap, qpacktable-cap, qpacktable-size, qpacktable-insert-count, qpacktable-dropped-count, qpacktable-known-received, qpacktable-max-blocked, qpacktable-entries, qpacktable-unacked, qpacktable-unacked-count, qpacktable-huff, qpackstreamres, qpackstreamres-tbl, qpackstreamres-rest, qpackstreamres-err, qpackencres, qpackencres-tbl, qpackencres-enc-insts, qpackencres-block, qpackencres-ric, qpackdecres, qpackdecres-status, qpackdecres-fields, qpackdecres-ric, qpackdecres-err, qpack-static-count, qpack-static-name, qpack-static-val, qpack-static-entry, qpack-static-find, qpack-encode-int, qpack-decode-int, qpack-encode-str, qpack-decode-str, qpack-entry-size, qpack-table-new, qpack-table-new-encoder, qpack-table-set-cap, qpack-table-insert, qpack-table-get-abs, qpack-table-find, qpack-table-blocked-count, qpack-encode-ric, qpack-decode-ric, qpack-enc-set-cap, qpack-enc-insert-name-ref, qpack-enc-insert-literal, qpack-enc-duplicate, qpack-enc-section-ack, qpack-enc-stream-cancel, qpack-enc-ic-inc, qpack-enc-stream-need, qpack-apply-encoder-stream, qpack-apply-decoder-stream, qpack-encode-field-section-static, qpack-decode-field-section-static, qpack-encode-section-dyn, qpack-encode-section-stream, qpack-decode-section-dyn

import acr_huff as huff

import result as res

# Largest prefix integer accepted (2^53 - 1) so arithmetic never overflows 61-bit fixnums.
# local
def acr_h3_qpack__qint_max() -> int:
    return 9007199254740991

# Maximum uncompressed field section size (RFC 9114 Section 4.2.2) and field line count.
# local
def acr_h3_qpack__max_field_section_size() -> int:
    return 65536

# local
def acr_h3_qpack__max_field_lines() -> int:
    return 1024

# Hard ceiling on dynamic table capacity to prevent unbounded memory claims.
# local
def acr_h3_qpack__hard_max_table_cap() -> int:
    return 65536

# Maximum tracked unacknowledged dynamic field sections per connection (RFC 9204 DoS bound).
# local
def acr_h3_qpack__max_unacked_sections() -> int:
    return 256

# Emit the continuation bytes of a prefix integer, 7 bits at a time.
# local
def acr_h3_qpack__qint_tail(v: int, acc: list[str]) -> str:
    if (v < 128):
        return bytes_concat(reverse(cons(bytes_byte(v), acc)))
    else:
        return acr_h3_qpack__qint_tail((v >> 7), cons(bytes_byte((128 | (v & 127))), acc))

# Encode v with an n-bit prefix (clamped to 1..8, v >= 0); flags supplies the bits above the prefix.
def acr_h3_qpack__qpack_encode_int(flags: int, n: int, v: int) -> str:
    nb = (1 if (n < 1) else (8 if (n > 8) else n))
    val = (0 if (v < 0) else v)
    maxp = al_wrap((al_wrap((1 << (nb & 63))) - 1))
    fmask = (flags & (255 ^ maxp))
    if (val < maxp):
        return bytes_byte((fmask | val))
    else:
        return (bytes_byte((fmask | maxp)) + acr_h3_qpack__qint_tail(al_wrap((val - maxp)), None))

# Fold continuation bytes, rejecting shifts beyond 49 bits and values above qint-max.
# local
def acr_h3_qpack__qint_loop(s: str, off: int, acc: int, shift: int) -> tuple[int, int] | None:
    if ((off >= al_len(s)) or (shift > 49)):
        return None
    elif (al_at(s, off) < 128):
        v = al_wrap((acc + al_wrap((al_at(s, off) << (shift & 63)))))
        if ((v < 0) or (v > acr_h3_qpack__qint_max())):
            return None
        else:
            return cons(v, al_wrap((off + 1)))
    else:
        return acr_h3_qpack__qint_loop(s, al_wrap((off + 1)), al_wrap((acc + al_wrap(((al_at(s, off) & 127) << (shift & 63))))), al_wrap((shift + 7)))

# Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized.
def acr_h3_qpack__qpack_decode_int(s: str, off: int, n: int) -> tuple[int, int] | None:
    if ((off < 0) or (off >= al_len(s)) or (n < 1) or (n > 8)):
        return None
    else:
        maxp = al_wrap((al_wrap((1 << (n & 63))) - 1))
        v = (al_at(s, off) & maxp)
        if (v < maxp):
            return cons(v, al_wrap((off + 1)))
        else:
            return acr_h3_qpack__qint_loop(s, al_wrap((off + 1)), maxp, 0)

# Encode a string literal with an n-bit length prefix under flags, optionally using Huffman coding
# when use-huff is set and the Huffman form is strictly shorter than raw bytes.
def acr_h3_qpack__qpack_encode_str(flags: int, n: int, s: str, use_huff: bool, ht: huff.Hufftable | None) -> str:
    if (al_truthy(use_huff) and (not (ht is None)) and (al_len(s) > 0)):
        hs = huff.acr_huff_encode_with(ht, s)
        if (al_len(hs) < al_len(s)):
            return (acr_h3_qpack__qpack_encode_int((flags | al_wrap((1 << (n & 63)))), n, al_len(hs)) + hs)
        else:
            return (acr_h3_qpack__qpack_encode_int(flags, n, al_len(s)) + s)
    else:
        return (acr_h3_qpack__qpack_encode_int(flags, n, al_len(s)) + s)

# Decode a string literal whose H bit is bit n of the first byte, enforcing max-out decoded bytes.
# Rejects Huffman strings when allow-huff is nil, and rejects invalid RFC 7541 padding/EOS when t.
def acr_h3_qpack__qpack_decode_str(s: str, off: int, n: int, allow_huff: bool, ht: huff.Hufftable | None, max_out: int) -> tuple[str, int] | None:
    if ((off < 0) or (off >= al_len(s)) or (n < 1) or (n > 7)):
        return None
    else:
        hbit = al_bool((not al_num_eq((al_at(s, off) & al_wrap((1 << (n & 63)))), 0)))
        if (al_truthy(hbit) and (not al_truthy(allow_huff))):
            return None
        else:
            r = acr_h3_qpack__qpack_decode_int(s, off, n)
            if ((r is None) or (head(r) < 0) or (head(r) > al_wrap((al_len(s) - tail(r))))):
                return None
            else:
                start = tail(r)
                end = al_wrap((start + head(r)))
                if (not al_truthy(hbit)):
                    if (head(r) > max_out):
                        return None
                    else:
                        return cons(al_sub(s, start, end), end)
                else:
                    tbl = (huff.acr_huff_build_table() if (ht is None) else ht)
                    __xar_m = huff.acr_huff_decode_range_with(tbl, s, start, end, max_out)
                    if False:
                        return cons(v, end)
                    elif False:
                        return None
                    else:
                        return None

# Number of RFC 9204 static table entries.
def acr_h3_qpack__qpack_static_count() -> int:
    return 99

# Zero-allocation O(1) lookup of static table field name for indices 0..49.
# local
def acr_h3_qpack__st_name_lo(i: int) -> str:
    __xar_case_k = i
    if al_equal(__xar_case_k, 0):
        return ":authority"
    elif al_equal(__xar_case_k, 1):
        return ":path"
    elif al_equal(__xar_case_k, 2):
        return "age"
    elif al_equal(__xar_case_k, 3):
        return "content-disposition"
    elif al_equal(__xar_case_k, 4):
        return "content-length"
    elif al_equal(__xar_case_k, 5):
        return "cookie"
    elif al_equal(__xar_case_k, 6):
        return "date"
    elif al_equal(__xar_case_k, 7):
        return "etag"
    elif al_equal(__xar_case_k, 8):
        return "if-modified-since"
    elif al_equal(__xar_case_k, 9):
        return "if-none-match"
    elif al_equal(__xar_case_k, 10):
        return "last-modified"
    elif al_equal(__xar_case_k, 11):
        return "link"
    elif al_equal(__xar_case_k, 12):
        return "location"
    elif al_equal(__xar_case_k, 13):
        return "referer"
    elif al_equal(__xar_case_k, 14):
        return "set-cookie"
    elif al_equal(__xar_case_k, 15):
        return ":method"
    elif al_equal(__xar_case_k, 16):
        return ":method"
    elif al_equal(__xar_case_k, 17):
        return ":method"
    elif al_equal(__xar_case_k, 18):
        return ":method"
    elif al_equal(__xar_case_k, 19):
        return ":method"
    elif al_equal(__xar_case_k, 20):
        return ":method"
    elif al_equal(__xar_case_k, 21):
        return ":method"
    elif al_equal(__xar_case_k, 22):
        return ":scheme"
    elif al_equal(__xar_case_k, 23):
        return ":scheme"
    elif al_equal(__xar_case_k, 24):
        return ":status"
    elif al_equal(__xar_case_k, 25):
        return ":status"
    elif al_equal(__xar_case_k, 26):
        return ":status"
    elif al_equal(__xar_case_k, 27):
        return ":status"
    elif al_equal(__xar_case_k, 28):
        return ":status"
    elif al_equal(__xar_case_k, 29):
        return "accept"
    elif al_equal(__xar_case_k, 30):
        return "accept"
    elif al_equal(__xar_case_k, 31):
        return "accept-encoding"
    elif al_equal(__xar_case_k, 32):
        return "accept-ranges"
    elif al_equal(__xar_case_k, 33):
        return "access-control-allow-headers"
    elif al_equal(__xar_case_k, 34):
        return "access-control-allow-headers"
    elif al_equal(__xar_case_k, 35):
        return "access-control-allow-origin"
    elif al_equal(__xar_case_k, 36):
        return "cache-control"
    elif al_equal(__xar_case_k, 37):
        return "cache-control"
    elif al_equal(__xar_case_k, 38):
        return "cache-control"
    elif al_equal(__xar_case_k, 39):
        return "cache-control"
    elif al_equal(__xar_case_k, 40):
        return "cache-control"
    elif al_equal(__xar_case_k, 41):
        return "cache-control"
    elif al_equal(__xar_case_k, 42):
        return "content-encoding"
    elif al_equal(__xar_case_k, 43):
        return "content-encoding"
    elif al_equal(__xar_case_k, 44):
        return "content-type"
    elif al_equal(__xar_case_k, 45):
        return "content-type"
    elif al_equal(__xar_case_k, 46):
        return "content-type"
    elif al_equal(__xar_case_k, 47):
        return "content-type"
    elif al_equal(__xar_case_k, 48):
        return "content-type"
    elif al_equal(__xar_case_k, 49):
        return "content-type"
    else:
        return ""

# Zero-allocation O(1) lookup of static table field name for indices 50..98.
# local
def acr_h3_qpack__st_name_hi(i: int) -> str:
    __xar_case_k = i
    if al_equal(__xar_case_k, 50):
        return "content-type"
    elif al_equal(__xar_case_k, 51):
        return "content-type"
    elif al_equal(__xar_case_k, 52):
        return "content-type"
    elif al_equal(__xar_case_k, 53):
        return "content-type"
    elif al_equal(__xar_case_k, 54):
        return "content-type"
    elif al_equal(__xar_case_k, 55):
        return "range"
    elif al_equal(__xar_case_k, 56):
        return "strict-transport-security"
    elif al_equal(__xar_case_k, 57):
        return "strict-transport-security"
    elif al_equal(__xar_case_k, 58):
        return "strict-transport-security"
    elif al_equal(__xar_case_k, 59):
        return "vary"
    elif al_equal(__xar_case_k, 60):
        return "vary"
    elif al_equal(__xar_case_k, 61):
        return "x-content-type-options"
    elif al_equal(__xar_case_k, 62):
        return "x-xss-protection"
    elif al_equal(__xar_case_k, 63):
        return ":status"
    elif al_equal(__xar_case_k, 64):
        return ":status"
    elif al_equal(__xar_case_k, 65):
        return ":status"
    elif al_equal(__xar_case_k, 66):
        return ":status"
    elif al_equal(__xar_case_k, 67):
        return ":status"
    elif al_equal(__xar_case_k, 68):
        return ":status"
    elif al_equal(__xar_case_k, 69):
        return ":status"
    elif al_equal(__xar_case_k, 70):
        return ":status"
    elif al_equal(__xar_case_k, 71):
        return ":status"
    elif al_equal(__xar_case_k, 72):
        return "accept-language"
    elif al_equal(__xar_case_k, 73):
        return "access-control-allow-credentials"
    elif al_equal(__xar_case_k, 74):
        return "access-control-allow-credentials"
    elif al_equal(__xar_case_k, 75):
        return "access-control-allow-headers"
    elif al_equal(__xar_case_k, 76):
        return "access-control-allow-methods"
    elif al_equal(__xar_case_k, 77):
        return "access-control-allow-methods"
    elif al_equal(__xar_case_k, 78):
        return "access-control-allow-methods"
    elif al_equal(__xar_case_k, 79):
        return "access-control-expose-headers"
    elif al_equal(__xar_case_k, 80):
        return "access-control-request-headers"
    elif al_equal(__xar_case_k, 81):
        return "access-control-request-method"
    elif al_equal(__xar_case_k, 82):
        return "access-control-request-method"
    elif al_equal(__xar_case_k, 83):
        return "alt-svc"
    elif al_equal(__xar_case_k, 84):
        return "authorization"
    elif al_equal(__xar_case_k, 85):
        return "content-security-policy"
    elif al_equal(__xar_case_k, 86):
        return "early-data"
    elif al_equal(__xar_case_k, 87):
        return "expect-ct"
    elif al_equal(__xar_case_k, 88):
        return "forwarded"
    elif al_equal(__xar_case_k, 89):
        return "if-range"
    elif al_equal(__xar_case_k, 90):
        return "origin"
    elif al_equal(__xar_case_k, 91):
        return "purpose"
    elif al_equal(__xar_case_k, 92):
        return "server"
    elif al_equal(__xar_case_k, 93):
        return "timing-allow-origin"
    elif al_equal(__xar_case_k, 94):
        return "upgrade-insecure-requests"
    elif al_equal(__xar_case_k, 95):
        return "user-agent"
    elif al_equal(__xar_case_k, 96):
        return "x-forwarded-for"
    elif al_equal(__xar_case_k, 97):
        return "x-frame-options"
    elif al_equal(__xar_case_k, 98):
        return "x-frame-options"
    else:
        return ""

# Zero-allocation O(1) lookup of static table field value for indices 0..49.
# local
def acr_h3_qpack__st_val_lo(i: int) -> str:
    __xar_case_k = i
    if al_equal(__xar_case_k, 1):
        return "/"
    elif al_equal(__xar_case_k, 2):
        return "0"
    elif al_equal(__xar_case_k, 4):
        return "0"
    elif al_equal(__xar_case_k, 15):
        return "CONNECT"
    elif al_equal(__xar_case_k, 16):
        return "DELETE"
    elif al_equal(__xar_case_k, 17):
        return "GET"
    elif al_equal(__xar_case_k, 18):
        return "HEAD"
    elif al_equal(__xar_case_k, 19):
        return "OPTIONS"
    elif al_equal(__xar_case_k, 20):
        return "POST"
    elif al_equal(__xar_case_k, 21):
        return "PUT"
    elif al_equal(__xar_case_k, 22):
        return "http"
    elif al_equal(__xar_case_k, 23):
        return "https"
    elif al_equal(__xar_case_k, 24):
        return "103"
    elif al_equal(__xar_case_k, 25):
        return "200"
    elif al_equal(__xar_case_k, 26):
        return "304"
    elif al_equal(__xar_case_k, 27):
        return "404"
    elif al_equal(__xar_case_k, 28):
        return "503"
    elif al_equal(__xar_case_k, 29):
        return "*/*"
    elif al_equal(__xar_case_k, 30):
        return "application/dns-message"
    elif al_equal(__xar_case_k, 31):
        return "gzip, deflate, br"
    elif al_equal(__xar_case_k, 32):
        return "bytes"
    elif al_equal(__xar_case_k, 33):
        return "cache-control"
    elif al_equal(__xar_case_k, 34):
        return "content-type"
    elif al_equal(__xar_case_k, 35):
        return "*"
    elif al_equal(__xar_case_k, 36):
        return "max-age=0"
    elif al_equal(__xar_case_k, 37):
        return "max-age=2592000"
    elif al_equal(__xar_case_k, 38):
        return "max-age=604800"
    elif al_equal(__xar_case_k, 39):
        return "no-cache"
    elif al_equal(__xar_case_k, 40):
        return "no-store"
    elif al_equal(__xar_case_k, 41):
        return "public, max-age=31536000"
    elif al_equal(__xar_case_k, 42):
        return "br"
    elif al_equal(__xar_case_k, 43):
        return "gzip"
    elif al_equal(__xar_case_k, 44):
        return "application/dns-message"
    elif al_equal(__xar_case_k, 45):
        return "application/javascript"
    elif al_equal(__xar_case_k, 46):
        return "application/json"
    elif al_equal(__xar_case_k, 47):
        return "application/x-www-form-urlencoded"
    elif al_equal(__xar_case_k, 48):
        return "image/gif"
    elif al_equal(__xar_case_k, 49):
        return "image/jpeg"
    else:
        return ""

# Zero-allocation O(1) lookup of static table field value for indices 50..98.
# local
def acr_h3_qpack__st_val_hi(i: int) -> str:
    __xar_case_k = i
    if al_equal(__xar_case_k, 50):
        return "image/png"
    elif al_equal(__xar_case_k, 51):
        return "text/css"
    elif al_equal(__xar_case_k, 52):
        return "text/html; charset=utf-8"
    elif al_equal(__xar_case_k, 53):
        return "text/plain"
    elif al_equal(__xar_case_k, 54):
        return "text/plain;charset=utf-8"
    elif al_equal(__xar_case_k, 55):
        return "bytes=0-"
    elif al_equal(__xar_case_k, 56):
        return "max-age=31536000"
    elif al_equal(__xar_case_k, 57):
        return "max-age=31536000; includesubdomains"
    elif al_equal(__xar_case_k, 58):
        return "max-age=31536000; includesubdomains; preload"
    elif al_equal(__xar_case_k, 59):
        return "accept-encoding"
    elif al_equal(__xar_case_k, 60):
        return "origin"
    elif al_equal(__xar_case_k, 61):
        return "nosniff"
    elif al_equal(__xar_case_k, 62):
        return "1; mode=block"
    elif al_equal(__xar_case_k, 63):
        return "100"
    elif al_equal(__xar_case_k, 64):
        return "204"
    elif al_equal(__xar_case_k, 65):
        return "206"
    elif al_equal(__xar_case_k, 66):
        return "302"
    elif al_equal(__xar_case_k, 67):
        return "400"
    elif al_equal(__xar_case_k, 68):
        return "403"
    elif al_equal(__xar_case_k, 69):
        return "421"
    elif al_equal(__xar_case_k, 70):
        return "425"
    elif al_equal(__xar_case_k, 71):
        return "500"
    elif al_equal(__xar_case_k, 73):
        return "FALSE"
    elif al_equal(__xar_case_k, 74):
        return "TRUE"
    elif al_equal(__xar_case_k, 75):
        return "*"
    elif al_equal(__xar_case_k, 76):
        return "get"
    elif al_equal(__xar_case_k, 77):
        return "get, post, options"
    elif al_equal(__xar_case_k, 78):
        return "options"
    elif al_equal(__xar_case_k, 79):
        return "content-length"
    elif al_equal(__xar_case_k, 80):
        return "content-type"
    elif al_equal(__xar_case_k, 81):
        return "get"
    elif al_equal(__xar_case_k, 82):
        return "post"
    elif al_equal(__xar_case_k, 83):
        return "clear"
    elif al_equal(__xar_case_k, 85):
        return "script-src 'none'; object-src 'none'; base-uri 'none'"
    elif al_equal(__xar_case_k, 86):
        return "1"
    elif al_equal(__xar_case_k, 91):
        return "prefetch"
    elif al_equal(__xar_case_k, 93):
        return "*"
    elif al_equal(__xar_case_k, 94):
        return "1"
    elif al_equal(__xar_case_k, 97):
        return "deny"
    elif al_equal(__xar_case_k, 98):
        return "sameorigin"
    else:
        return ""

# Static table field name for index i (0..98).
def acr_h3_qpack__qpack_static_name(i: int) -> str:
    if (i < 50):
        return acr_h3_qpack__st_name_lo(i)
    else:
        return acr_h3_qpack__st_name_hi(i)

# Static table field value for index i (0..98).
def acr_h3_qpack__qpack_static_val(i: int) -> str:
    if (i < 50):
        return acr_h3_qpack__st_val_lo(i)
    else:
        return acr_h3_qpack__st_val_hi(i)

# Static table entry i (0..98) as (name . value).
def acr_h3_qpack__qpack_static_entry(i: int) -> tuple[str, str]:
    return cons(acr_h3_qpack__qpack_static_name(i), acr_h3_qpack__qpack_static_val(i))

# Linear scan of static table entries from i..98; returns matching index or -1.
# local
def acr_h3_qpack__st_find_loop(name: str, value: str, want_value: bool, i: int) -> int:
    if (i >= 99):
        return -1
    elif (al_equal(acr_h3_qpack__qpack_static_name(i), name) and
        ((not al_truthy(want_value)) or al_equal(acr_h3_qpack__qpack_static_val(i), value))):
        return i
    else:
        return acr_h3_qpack__st_find_loop(name, value, want_value, al_wrap((i + 1)))

# Find first static table entry matching name (and value when want-value), or -1.
def acr_h3_qpack__qpack_static_find(name: str, value: str, want_value: bool) -> int:
    return acr_h3_qpack__st_find_loop(name, value, want_value, 0)

# One entry stored in the QPACK dynamic table with its RFC 9204 Section 3.2.1 byte size.
@dataclass(frozen=True)
class AcrH3Qpack__QpackEntry:
    abs_idx: int
    name: str
    value: str
    size: int

# One unacknowledged field section sent on a stream: its Required Insert Count (> 0) and lowest
# referenced absolute dynamic entry index (>= 0, < ric).
@dataclass(frozen=True)
class AcrH3Qpack__QpackSecRef:
    ric: int
    min_ref: int

# QPACK dynamic table state: FIFO ring indexed by absolute insert count, peer's advertised
# SETTINGS_QPACK_MAX_TABLE_CAPACITY (for MaxEntries), per-stream unacknowledged refs with a running
# section count, and Huffman table.
@dataclass(frozen=True)
class AcrH3Qpack__QpackTable:
    max_cap: int
    peer_max_cap: int
    cap: int
    size: int
    insert_count: int
    dropped_count: int
    known_received: int
    max_blocked: int
    entries: dict[int, AcrH3Qpack__QpackEntry]
    unacked: dict[int, list[AcrH3Qpack__QpackSecRef]]
    unacked_count: int
    huff: huff.Hufftable

# Result of applying an encoder or decoder unidirectional stream buffer.
@dataclass(frozen=True)
class AcrH3Qpack__QpackStreamRes:
    tbl: AcrH3Qpack__QpackTable
    rest: str
    err: int

# Result of dynamic QPACK field section encoding: updated table, encoder stream bytes, block, and RIC.
@dataclass(frozen=True)
class AcrH3Qpack__QpackEncRes:
    tbl: AcrH3Qpack__QpackTable
    enc_insts: str
    block: str
    ric: int

# Result of dynamic QPACK field section decoding: status 0 ok, 1 blocked (needs ric), 2 error (512).
@dataclass(frozen=True)
class AcrH3Qpack__QpackDecRes:
    status: int
    fields: list[tuple[str, str]]
    ric: int
    err: int

# RFC 9204 Section 3.2.1 entry size: len(name) + len(value) + 32.
def acr_h3_qpack__qpack_entry_size(name: str, value: str) -> int:
    return al_wrap((32 + al_wrap((al_len(name) + al_len(value)))))

# Construct an empty QPACK dynamic table bounded by max-cap and max-blocked streams.
def acr_h3_qpack__qpack_table_new(max_cap: int, max_blocked: int) -> AcrH3Qpack__QpackTable:
    mc = (0 if (max_cap < 0) else (acr_h3_qpack__hard_max_table_cap() if (max_cap > acr_h3_qpack__hard_max_table_cap()) else max_cap))
    mb = (0 if (max_blocked < 0) else (1024 if (max_blocked > 1024) else max_blocked))
    return acr_h3_qpack__make_qpacktable(mc, mc, 0, 0, 0, 0, 0, mb, {}, {}, 0, huff.acr_huff_build_table())

# Construct an encoder QPACK dynamic table storing peer's advertised SETTINGS_QPACK_MAX_TABLE_CAPACITY
# separately from the active capacity eff-cap (RFC 9204 Section 3.2.3 & Section 4.5.1.1).
def acr_h3_qpack__qpack_table_new_encoder(peer_max_cap: int, eff_cap: int, max_blocked: int) -> AcrH3Qpack__QpackTable | None:
    if ((peer_max_cap < 0) or (eff_cap < 0)):
        return None
    else:
        pmc = (acr_h3_qpack__qint_max() if (peer_max_cap > acr_h3_qpack__qint_max()) else peer_max_cap)
        lim = (pmc if (pmc < acr_h3_qpack__hard_max_table_cap()) else acr_h3_qpack__hard_max_table_cap())
        ec = (lim if (eff_cap > lim) else eff_cap)
        mb = (0 if (max_blocked < 0) else (1024 if (max_blocked > 1024) else max_blocked))
        return acr_h3_qpack__make_qpacktable(ec, pmc, ec, 0, 0, 0, 0, mb, {}, {}, 0, huff.acr_huff_build_table())

# True when a QpackTable's counters, caps, and entry map length are structurally consistent.
# local
def acr_h3_qpack__table_consistent_p(t: AcrH3Qpack__QpackTable) -> bool:
    mc = acr_h3_qpack__qpacktable_max_cap(t)
    cap = acr_h3_qpack__qpacktable_cap(t)
    sz = acr_h3_qpack__qpacktable_size(t)
    ic = acr_h3_qpack__qpacktable_insert_count(t)
    dr = acr_h3_qpack__qpacktable_dropped_count(t)
    return (
        al_bool((mc >= 0)) and
        (
            al_bool((mc <= acr_h3_qpack__hard_max_table_cap())) and
            (
                al_bool((cap >= 0)) and
                (
                    al_bool((cap <= mc)) and
                    (
                        al_bool((sz >= 0)) and
                        (
                            al_bool((dr >= 0)) and
                            (
                                al_bool((ic >= dr)) and
                                al_bool(al_num_eq(al_len(acr_h3_qpack__qpacktable_entries(t)), al_wrap((ic - dr))))
                            )
                        )
                    )
                )
            )
        )
    )

# Evict oldest entries (lowest absolute indices) until current size <= target-size.
# local
def acr_h3_qpack__evict_loop(entries: dict[int, AcrH3Qpack__QpackEntry], size: int, dropped: int, ic: int, target: int) -> tuple[dict[int, AcrH3Qpack__QpackEntry], tuple[int, int]]:
    if ((size <= target) or (dropped >= ic)):
        return cons(entries, cons((0 if (size < 0) else size), dropped))
    elif (not (dropped in entries)):
        return cons(entries, cons(0, ic))
    else:
        e = entries.get(dropped)
        ns = al_wrap((size - acr_h3_qpack__qpackentry_size(e)))
        return acr_h3_qpack__evict_loop(map_del(entries, dropped), (0 if (ns < 0) else ns), al_wrap((dropped + 1)), ic, target)

# Set active dynamic table capacity (0 <= new-cap <= max-cap), evicting oldest entries as needed.
def acr_h3_qpack__qpack_table_set_cap(t: AcrH3Qpack__QpackTable, new_cap: int) -> AcrH3Qpack__QpackTable | None:
    if ((not al_truthy(acr_h3_qpack__table_consistent_p(t))) or
        (new_cap < 0) or
        (new_cap > acr_h3_qpack__qpacktable_max_cap(t))):
        return None
    else:
        ev = acr_h3_qpack__evict_loop(acr_h3_qpack__qpacktable_entries(t), acr_h3_qpack__qpacktable_size(t), acr_h3_qpack__qpacktable_dropped_count(t), acr_h3_qpack__qpacktable_insert_count(t), new_cap)
        return acr_h3_qpack__make_qpacktable(
            acr_h3_qpack__qpacktable_max_cap(t),
            acr_h3_qpack__qpacktable_peer_max_cap(t),
            new_cap,
            head(tail(ev)),
            acr_h3_qpack__qpacktable_insert_count(t),
            tail(tail(ev)),
            acr_h3_qpack__qpacktable_known_received(t),
            acr_h3_qpack__qpacktable_max_blocked(t),
            head(ev),
            acr_h3_qpack__qpacktable_unacked(t),
            acr_h3_qpack__qpacktable_unacked_count(t),
            acr_h3_qpack__qpacktable_huff(t)
        )

# Insert (name, value) into the dynamic table; returns nil if entry size exceeds active capacity.
def acr_h3_qpack__qpack_table_insert(t: AcrH3Qpack__QpackTable, name: str, value: str) -> AcrH3Qpack__QpackTable | None:
    if (not al_truthy(acr_h3_qpack__table_consistent_p(t))):
        return None
    else:
        esz = acr_h3_qpack__qpack_entry_size(name, value)
        cap = acr_h3_qpack__qpacktable_cap(t)
        if (esz > cap):
            return None
        else:
            ic = acr_h3_qpack__qpacktable_insert_count(t)
            ev = acr_h3_qpack__evict_loop(acr_h3_qpack__qpacktable_entries(t), acr_h3_qpack__qpacktable_size(t), acr_h3_qpack__qpacktable_dropped_count(t), ic, al_wrap((cap - esz)))
            ent = acr_h3_qpack__make_qpackentry(ic, name, value, esz)
            return acr_h3_qpack__make_qpacktable(
                acr_h3_qpack__qpacktable_max_cap(t),
                acr_h3_qpack__qpacktable_peer_max_cap(t),
                cap,
                al_wrap((head(tail(ev)) + esz)),
                al_wrap((ic + 1)),
                tail(tail(ev)),
                acr_h3_qpack__qpacktable_known_received(t),
                acr_h3_qpack__qpacktable_max_blocked(t),
                map_put(head(ev), ic, ent),
                acr_h3_qpack__qpacktable_unacked(t),
                acr_h3_qpack__qpacktable_unacked_count(t),
                acr_h3_qpack__qpacktable_huff(t)
            )

# Look up a live dynamic table entry by absolute index, or nil if evicted or out of range.
def acr_h3_qpack__qpack_table_get_abs(t: AcrH3Qpack__QpackTable, abs_2: int) -> AcrH3Qpack__QpackEntry | None:
    if ((abs_2 < acr_h3_qpack__qpacktable_dropped_count(t)) or
        (abs_2 >= acr_h3_qpack__qpacktable_insert_count(t))):
        return None
    elif (abs_2 in acr_h3_qpack__qpacktable_entries(t)):
        return acr_h3_qpack__qpacktable_entries(t).get(abs_2)
    else:
        return None

# Scan dynamic entries from newest (abs) down to dropped for exact or name-only match; -1 on miss.
# local
def acr_h3_qpack__dyn_find_loop(entries: dict[int, AcrH3Qpack__QpackEntry], abs_2: int, dropped: int, name: str, value: str, want_value: bool) -> int:
    if ((abs_2 < dropped) or (not (abs_2 in entries))):
        return -1
    else:
        e = entries.get(abs_2)
        if (al_equal(acr_h3_qpack__qpackentry_name(e), name) and
            ((not al_truthy(want_value)) or al_equal(acr_h3_qpack__qpackentry_value(e), value))):
            return abs_2
        else:
            return acr_h3_qpack__dyn_find_loop(entries, al_wrap((abs_2 - 1)), dropped, name, value, want_value)

# Find the newest live dynamic table entry matching name (and value when want-value), or -1.
def acr_h3_qpack__qpack_table_find(t: AcrH3Qpack__QpackTable, name: str, value: str, want_value: bool) -> int:
    if (not al_truthy(acr_h3_qpack__table_consistent_p(t))):
        return -1
    else:
        return acr_h3_qpack__dyn_find_loop(acr_h3_qpack__qpacktable_entries(t), al_wrap((acr_h3_qpack__qpacktable_insert_count(t) - 1)), acr_h3_qpack__qpacktable_dropped_count(t), name, value, want_value)

# RFC 9204 Section 4.5.1.1 wire encoding of Required Insert Count.
def acr_h3_qpack__qpack_encode_ric(max_cap: int, ric: int) -> int:
    me = al_wrap((max_cap // 32))
    if ((ric <= 0) or (me <= 0)):
        return 0
    else:
        return al_wrap(((ric % al_wrap((2 * me))) + 1))

# RFC 9204 Section 4.5.1.1 wire decoding of Encoded Insert Count; returns decoded RIC >= 0, or -1 on error.
def acr_h3_qpack__qpack_decode_ric(max_cap: int, total_inserts: int, enc_ric: int) -> int:
    if al_num_eq(enc_ric, 0):
        return 0
    elif ((max_cap < 0) or (total_inserts < 0)):
        return -1
    else:
        me = al_wrap((max_cap // 32))
        if ((me <= 0) or (total_inserts > al_wrap((1152921504606846975 - me)))):
            return -1
        else:
            fr = al_wrap((2 * me))
            if ((enc_ric < 0) or (enc_ric > fr)):
                return -1
            else:
                maxv = al_wrap((total_inserts + me))
                maxw = al_wrap((al_wrap((maxv // fr)) * fr))
                if (al_wrap((enc_ric - 1)) > al_wrap((1152921504606846975 - maxw))):
                    return -1
                else:
                    r0 = al_wrap((maxw + al_wrap((enc_ric - 1))))
                    if (r0 <= maxv):
                        if al_num_eq(r0, 0):
                            return -1
                        else:
                            return r0
                    elif (r0 <= fr):
                        return -1
                    else:
                        r1 = al_wrap((r0 - fr))
                        if (r1 <= 0):
                            return -1
                        else:
                            return r1

# Encode Set Dynamic Table Capacity (001xxxxx, 5-bit prefix).
def acr_h3_qpack__qpack_enc_set_cap(cap: int) -> str:
    return acr_h3_qpack__qpack_encode_int(32, 5, cap)

# Encode Insert With Name Reference (1Txxxxxx, 6-bit prefix + value string literal).
def acr_h3_qpack__qpack_enc_insert_name_ref(static: bool, idx: int, val: str, use_huff: bool, ht: huff.Hufftable) -> str:
    return (acr_h3_qpack__qpack_encode_int((192 if al_truthy(static) else 128), 6, idx) + acr_h3_qpack__qpack_encode_str(0, 7, val, use_huff, ht))

# Encode Insert With Literal Name (01Hxxxxx, 5-bit prefix name + 7-bit prefix value).
def acr_h3_qpack__qpack_enc_insert_literal(name: str, val: str, use_huff: bool, ht: huff.Hufftable) -> str:
    return (acr_h3_qpack__qpack_encode_str(64, 5, name, use_huff, ht) + acr_h3_qpack__qpack_encode_str(0, 7, val, use_huff, ht))

# Encode Duplicate (000xxxxx, 5-bit prefix relative dynamic index).
def acr_h3_qpack__qpack_enc_duplicate(rel_idx: int) -> str:
    return acr_h3_qpack__qpack_encode_int(0, 5, rel_idx)

# Encode Section Acknowledgment (1xxxxxxx, 7-bit prefix stream id).
def acr_h3_qpack__qpack_enc_section_ack(sid: int) -> str:
    return acr_h3_qpack__qpack_encode_int(128, 7, sid)

# Encode Stream Cancellation (01xxxxxx, 6-bit prefix stream id).
def acr_h3_qpack__qpack_enc_stream_cancel(sid: int) -> str:
    return acr_h3_qpack__qpack_encode_int(64, 6, sid)

# Encode Insert Count Increment (00xxxxxx, 6-bit prefix increment > 0).
def acr_h3_qpack__qpack_enc_ic_inc(inc: int) -> str:
    return acr_h3_qpack__qpack_encode_int(0, 6, inc)

# Walk continuation bytes to distinguish truncation from shift overflow or value > max-val.
# local
def acr_h3_qpack__int_trunc_loop(s: str, off: int, acc: int, shift: int, max_val: int) -> bool:
    if ((shift > 49) or (acc > max_val)):
        return None
    elif (off >= al_len(s)):
        return True
    elif (al_at(s, off) < 128):
        return None
    else:
        next_acc = al_wrap((acc + al_wrap(((al_at(s, off) & 127) << (shift & 63)))))
        if ((next_acc < 0) or (next_acc > max_val)):
            return None
        else:
            return acr_h3_qpack__int_trunc_loop(s, al_wrap((off + 1)), next_acc, al_wrap((shift + 7)), max_val)

# True when a prefix integer starting at off is truncated and can still decode <= max-val.
# local
def acr_h3_qpack__int_truncated_bounded_p(s: str, off: int, n: int, max_val: int) -> bool:
    lim = al_len(s)
    if (max_val < 0):
        return None
    elif (off >= lim):
        return True
    else:
        maxp = al_wrap((al_wrap((1 << (n & 63))) - 1))
        if (((al_at(s, off) & maxp) < maxp) or (maxp > max_val)):
            return None
        else:
            return acr_h3_qpack__int_trunc_loop(s, al_wrap((off + 1)), maxp, 0, max_val)

# True when a prefix integer starting at off is merely truncated (more stream bytes may complete it).
# local
def acr_h3_qpack__int_truncated_p(s: str, off: int, n: int) -> bool:
    return acr_h3_qpack__int_truncated_bounded_p(s, off, n, acr_h3_qpack__qint_max())

# Maximum wire bytes for a string literal of at most max-len decoded bytes.
# When the Huffman H bit (bit n) is set, RFC 7541 Appendix B codes use up to 30 bits/byte + 7 pad bits.
# local
def acr_h3_qpack__str_wire_max(s: str, off: int, n: int, max_len: int) -> int:
    if ((off >= 0) and
        (off < al_len(s)) and
        (not al_num_eq((al_at(s, off) & al_wrap((1 << (n & 63)))), 0))):
        return al_wrap((al_wrap((al_wrap((max_len * 30)) + 7)) // 8))
    else:
        return max_len

# True when a string literal starting at off is truncated and its declared wire length fits in str-wire-max.
# local
def acr_h3_qpack__str_truncated_p(s: str, off: int, n: int, max_len: int) -> bool:
    if (max_len < 0):
        return None
    elif (off >= al_len(s)):
        return True
    else:
        wmax = acr_h3_qpack__str_wire_max(s, off, n, max_len)
        r = acr_h3_qpack__qpack_decode_int(s, off, n)
        if (r is None):
            return acr_h3_qpack__int_truncated_bounded_p(s, off, n, wmax)
        else:
            return (
                al_bool((head(r) >= 0)) and
                (al_bool((head(r) <= wmax)) and al_bool((head(r) > al_wrap((al_len(s) - tail(r))))))
            )

# Resolve a QPACK encoder name reference: fixed table when is-st, else relative dynamic index; nil if invalid.
# local
def acr_h3_qpack__enc_ref_name(tbl: AcrH3Qpack__QpackTable, is_st: bool, idx: int) -> str | None:
    if al_truthy(is_st):
        if ((idx < 0) or (idx >= 99)):
            return None
        else:
            return acr_h3_qpack__qpack_static_name(idx)
    else:
        e = acr_h3_qpack__qpack_table_get_abs(tbl, al_wrap((al_wrap((acr_h3_qpack__qpacktable_insert_count(tbl) - 1)) - idx)))
        if (e is None):
            return None
        else:
            return acr_h3_qpack__qpackentry_name(e)

# Minimum total buffer length needed for a string literal at off (plus tail following bytes),
# 0 when all bytes are already present, or -1 if invalid/oversized for str-wire-max.
# local
def acr_h3_qpack__str_need_bytes(s: str, off: int, n: int, max_len: int, tail_2: int) -> int:
    slen = al_len(s)
    if (max_len < 0):
        return -1
    elif (off >= slen):
        return al_wrap((off + al_wrap((1 + tail_2))))
    else:
        wmax = acr_h3_qpack__str_wire_max(s, off, n, max_len)
        r = acr_h3_qpack__qpack_decode_int(s, off, n)
        if (r is None):
            if al_truthy(acr_h3_qpack__int_truncated_bounded_p(s, off, n, wmax)):
                return al_wrap((slen + 1))
            else:
                return -1
        else:
            dlen = head(r)
            start = tail(r)
            if ((dlen < 0) or (dlen > wmax)):
                return -1
            else:
                need = al_wrap((al_wrap((start + dlen)) + tail_2))
                if (need > slen):
                    return need
                else:
                    return 0

# Minimum total bytes required before the pending encoder stream instruction at offset 0 of buf
# can complete: returns > len(buf) when more bytes are needed, 0 when ready to decode, or -1 on error 513.
def acr_h3_qpack__qpack_enc_stream_need(tbl: AcrH3Qpack__QpackTable, buf: str) -> int:
    slen = al_len(buf)
    if al_num_eq(slen, 0):
        return 0
    else:
        b = al_at(buf, 0)
        cap = acr_h3_qpack__qpacktable_cap(tbl)
        if al_num_eq((b & 128), 128):
            if (cap < 32):
                return -1
            else:
                is_st = al_bool(al_num_eq((b & 64), 64))
                ri = acr_h3_qpack__qpack_decode_int(buf, 0, 6)
                if (ri is None):
                    if al_truthy(acr_h3_qpack__int_truncated_bounded_p(buf, 0, 6, (98 if al_truthy(is_st) else al_wrap((acr_h3_qpack__qpacktable_insert_count(tbl) - 1))))):
                        return al_wrap((slen + 1))
                    else:
                        return -1
                else:
                    nm = acr_h3_qpack__enc_ref_name(tbl, is_st, head(ri))
                    if (nm is None):
                        return -1
                    else:
                        return acr_h3_qpack__str_need_bytes(buf, tail(ri), 7, al_wrap((al_wrap((cap - 32)) - al_len(nm))), 0)
        elif al_num_eq((b & 192), 64):
            name_max = al_wrap((cap - 32))
            nn = acr_h3_qpack__str_need_bytes(buf, 0, 5, name_max, 1)
            if (not al_num_eq(nn, 0)):
                return nn
            else:
                rn = acr_h3_qpack__qpack_decode_str(buf, 0, 5, True, acr_h3_qpack__qpacktable_huff(tbl), name_max)
                if (rn is None):
                    return -1
                else:
                    return acr_h3_qpack__str_need_bytes(buf, tail(rn), 7, al_wrap((name_max - al_len(head(rn)))), 0)
        elif al_num_eq((b & 224), 32):
            rc = acr_h3_qpack__qpack_decode_int(buf, 0, 5)
            if (rc is None):
                if al_truthy(acr_h3_qpack__int_truncated_bounded_p(buf, 0, 5, acr_h3_qpack__qpacktable_max_cap(tbl))):
                    return al_wrap((slen + 1))
                else:
                    return -1
            elif ((head(rc) < 0) or (head(rc) > acr_h3_qpack__qpacktable_max_cap(tbl))):
                return -1
            else:
                return 0
        else:
            rd = acr_h3_qpack__qpack_decode_int(buf, 0, 5)
            if (rd is None):
                if al_truthy(acr_h3_qpack__int_truncated_bounded_p(buf, 0, 5, al_wrap((acr_h3_qpack__qpacktable_insert_count(tbl) - 1)))):
                    return al_wrap((slen + 1))
                else:
                    return -1
            else:
                return 0

# Apply Insert With Name Reference (1Txxxxxx) at off; status 0=ok, 1=need-more, 2=error 513.
# local
def acr_h3_qpack__enc_inst_name_ref(tbl: AcrH3Qpack__QpackTable, s: str, off: int, is_st: bool) -> tuple[int, tuple[AcrH3Qpack__QpackTable, int]]:
    cap = acr_h3_qpack__qpacktable_cap(tbl)
    ht = acr_h3_qpack__qpacktable_huff(tbl)
    if (cap < 32):
        return cons(2, cons(tbl, off))
    else:
        ri = acr_h3_qpack__qpack_decode_int(s, off, 6)
        if (ri is None):
            return cons(
                (
                    1
                    if al_truthy(acr_h3_qpack__int_truncated_bounded_p(s, off, 6, (98 if al_truthy(is_st) else al_wrap((acr_h3_qpack__qpacktable_insert_count(tbl) - 1)))))
                    else 2
                ),
                cons(tbl, off)
            )
        else:
            nm = acr_h3_qpack__enc_ref_name(tbl, is_st, head(ri))
            if (nm is None):
                return cons(2, cons(tbl, off))
            else:
                val_max = al_wrap((al_wrap((cap - 32)) - al_len(nm)))
                if (val_max < 0):
                    return cons(2, cons(tbl, off))
                else:
                    rv = acr_h3_qpack__qpack_decode_str(s, tail(ri), 7, True, ht, val_max)
                    if (rv is None):
                        return cons(
                            (1 if al_truthy(acr_h3_qpack__str_truncated_p(s, tail(ri), 7, val_max)) else 2),
                            cons(tbl, off)
                        )
                    else:
                        t2 = acr_h3_qpack__qpack_table_insert(tbl, nm, head(rv))
                        if (t2 is None):
                            return cons(2, cons(tbl, off))
                        else:
                            return cons(0, cons(t2, tail(rv)))

# Apply Insert With Literal Name (01Hxxxxx) at off; status 0=ok, 1=need-more, 2=error 513.
# local
def acr_h3_qpack__enc_inst_lit_name(tbl: AcrH3Qpack__QpackTable, s: str, off: int) -> tuple[int, tuple[AcrH3Qpack__QpackTable, int]]:
    name_max = al_wrap((acr_h3_qpack__qpacktable_cap(tbl) - 32))
    ht = acr_h3_qpack__qpacktable_huff(tbl)
    if (name_max < 0):
        return cons(2, cons(tbl, off))
    else:
        rn = acr_h3_qpack__qpack_decode_str(s, off, 5, True, ht, name_max)
        if (rn is None):
            return cons((1 if al_truthy(acr_h3_qpack__str_truncated_p(s, off, 5, name_max)) else 2), cons(tbl, off))
        else:
            val_max = al_wrap((name_max - al_len(head(rn))))
            if (val_max < 0):
                return cons(2, cons(tbl, off))
            else:
                rv = acr_h3_qpack__qpack_decode_str(s, tail(rn), 7, True, ht, val_max)
                if (rv is None):
                    return cons(
                        (1 if al_truthy(acr_h3_qpack__str_truncated_p(s, tail(rn), 7, val_max)) else 2),
                        cons(tbl, off)
                    )
                else:
                    t2 = acr_h3_qpack__qpack_table_insert(tbl, head(rn), head(rv))
                    if (t2 is None):
                        return cons(2, cons(tbl, off))
                    else:
                        return cons(0, cons(t2, tail(rv)))

# Apply one QPACK encoder stream instruction at off; returns (status . (tbl . next-off)) where
# status 0 = consumed, 1 = need more bytes, 2 = QPACK_ENCODER_STREAM_ERROR (513).
# local
def acr_h3_qpack__enc_inst_step(tbl: AcrH3Qpack__QpackTable, s: str, off: int) -> tuple[int, tuple[AcrH3Qpack__QpackTable, int]]:
    b = al_at(s, off)
    if al_num_eq((b & 128), 128):
        return acr_h3_qpack__enc_inst_name_ref(tbl, s, off, al_bool(al_num_eq((b & 64), 64)))
    elif al_num_eq((b & 192), 64):
        return acr_h3_qpack__enc_inst_lit_name(tbl, s, off)
    elif al_num_eq((b & 224), 32):
        rc = acr_h3_qpack__qpack_decode_int(s, off, 5)
        if (rc is None):
            return cons(
                (
                    1
                    if al_truthy(acr_h3_qpack__int_truncated_bounded_p(s, off, 5, acr_h3_qpack__qpacktable_max_cap(tbl)))
                    else 2
                ),
                cons(tbl, off)
            )
        else:
            t2 = acr_h3_qpack__qpack_table_set_cap(tbl, head(rc))
            if (t2 is None):
                return cons(2, cons(tbl, off))
            else:
                return cons(0, cons(t2, tail(rc)))
    else:
        rd = acr_h3_qpack__qpack_decode_int(s, off, 5)
        if (rd is None):
            return cons(
                (
                    1
                    if al_truthy(acr_h3_qpack__int_truncated_bounded_p(s, off, 5, al_wrap((acr_h3_qpack__qpacktable_insert_count(tbl) - 1))))
                    else 2
                ),
                cons(tbl, off)
            )
        else:
            e = acr_h3_qpack__qpack_table_get_abs(tbl, al_wrap((al_wrap((acr_h3_qpack__qpacktable_insert_count(tbl) - 1)) - head(rd))))
            if (e is None):
                return cons(2, cons(tbl, off))
            else:
                t2 = acr_h3_qpack__qpack_table_insert(tbl, acr_h3_qpack__qpackentry_name(e), acr_h3_qpack__qpackentry_value(e))
                if (t2 is None):
                    return cons(2, cons(tbl, off))
                else:
                    return cons(0, cons(t2, tail(rd)))

# Fold encoder stream instructions over buf[off..len(buf)).
# local
def acr_h3_qpack__enc_stream_loop(tbl: AcrH3Qpack__QpackTable, buf: str, off: int) -> AcrH3Qpack__QpackStreamRes:
    if (off >= al_len(buf)):
        return acr_h3_qpack__make_qpackstreamres(tbl, "", 0)
    else:
        r = acr_h3_qpack__enc_inst_step(tbl, buf, off)
        if al_num_eq(head(r), 0):
            return acr_h3_qpack__enc_stream_loop(head(tail(r)), buf, tail(tail(r)))
        elif al_num_eq(head(r), 1):
            return acr_h3_qpack__make_qpackstreamres(tbl, al_sub(buf, off, al_len(buf)), 0)
        else:
            return acr_h3_qpack__make_qpackstreamres(tbl, "", 513)

# Apply incoming bytes from the peer's QPACK encoder stream (0x02); err=513 on protocol violation.
def acr_h3_qpack__qpack_apply_encoder_stream(tbl: AcrH3Qpack__QpackTable, buf: str) -> AcrH3Qpack__QpackStreamRes:
    return acr_h3_qpack__enc_stream_loop(tbl, buf, 0)

# Fold decoder stream (0x03) instructions over buf[off..len(buf)); err=514 on protocol violation.
# local
def acr_h3_qpack__dec_stream_loop(tbl: AcrH3Qpack__QpackTable, buf: str, off: int) -> AcrH3Qpack__QpackStreamRes:
    if (off >= al_len(buf)):
        return acr_h3_qpack__make_qpackstreamres(tbl, "", 0)
    else:
        b = al_at(buf, off)
        if al_num_eq((b & 128), 128):
            r = acr_h3_qpack__qpack_decode_int(buf, off, 7)
            if (r is None):
                if al_truthy(acr_h3_qpack__int_truncated_p(buf, off, 7)):
                    return acr_h3_qpack__make_qpackstreamres(tbl, al_sub(buf, off, al_len(buf)), 0)
                else:
                    return acr_h3_qpack__make_qpackstreamres(tbl, "", 514)
            elif (head(r) < 0):
                return acr_h3_qpack__make_qpackstreamres(tbl, "", 514)
            else:
                sid = head(r)
                ua = acr_h3_qpack__qpacktable_unacked(tbl)
                if ((not (sid in ua)) or (ua.get(sid) is None)):
                    return acr_h3_qpack__make_qpackstreamres(tbl, "", 514)
                else:
                    refs = ua.get(sid)
                    ref = head(refs)
                    rest_refs = tail(refs)
                    ua2 = (map_del(ua, sid) if (rest_refs is None) else map_put(ua, sid, rest_refs))
                    uc2 = (lambda n: (0 if (n < 0) else n))(al_wrap((acr_h3_qpack__qpacktable_unacked_count(tbl) - 1)))
                    kr = acr_h3_qpack__qpacktable_known_received(tbl)
                    kr2 = (acr_h3_qpack__qpacksecref_ric(ref) if (acr_h3_qpack__qpacksecref_ric(ref) > kr) else kr)
                    tbl2 = acr_h3_qpack__qpacktable_with_unacked_count(
                        acr_h3_qpack__qpacktable_with_known_received(acr_h3_qpack__qpacktable_with_unacked(tbl, ua2), kr2),
                        uc2
                    )
                    return acr_h3_qpack__dec_stream_loop(tbl2, buf, tail(r))
        elif al_num_eq((b & 192), 64):
            r = acr_h3_qpack__qpack_decode_int(buf, off, 6)
            if (r is None):
                if al_truthy(acr_h3_qpack__int_truncated_p(buf, off, 6)):
                    return acr_h3_qpack__make_qpackstreamres(tbl, al_sub(buf, off, al_len(buf)), 0)
                else:
                    return acr_h3_qpack__make_qpackstreamres(tbl, "", 514)
            elif (head(r) < 0):
                return acr_h3_qpack__make_qpackstreamres(tbl, "", 514)
            else:
                sid = head(r)
                ua = acr_h3_qpack__qpacktable_unacked(tbl)
                tbl2 = (
                    (
                        lambda drop_n:
                            (
                                lambda uc2:
                                    acr_h3_qpack__qpacktable_with_unacked_count(
                                        acr_h3_qpack__qpacktable_with_unacked(tbl, map_del(ua, sid)),
                                        (0 if (uc2 < 0) else uc2)
                                    )
                            )(al_wrap((acr_h3_qpack__qpacktable_unacked_count(tbl) - drop_n)))
                    )(al_len(ua.get(sid)))
                    if (sid in ua)
                    else tbl
                )
                return acr_h3_qpack__dec_stream_loop(tbl2, buf, tail(r))
        else:
            r = acr_h3_qpack__qpack_decode_int(buf, off, 6)
            if (r is None):
                if al_truthy(acr_h3_qpack__int_truncated_p(buf, off, 6)):
                    return acr_h3_qpack__make_qpackstreamres(tbl, al_sub(buf, off, al_len(buf)), 0)
                else:
                    return acr_h3_qpack__make_qpackstreamres(tbl, "", 514)
            elif ((head(r) <= 0) or
                (head(r) > al_wrap((acr_h3_qpack__qpacktable_insert_count(tbl) - acr_h3_qpack__qpacktable_known_received(tbl))))):
                return acr_h3_qpack__make_qpackstreamres(tbl, "", 514)
            else:
                return acr_h3_qpack__dec_stream_loop(acr_h3_qpack__qpacktable_with_known_received(
                    tbl,
                    al_wrap((acr_h3_qpack__qpacktable_known_received(tbl) + head(r)))
                ), buf, tail(r))

# Apply incoming bytes from the peer's QPACK decoder stream (0x03); err=514 on protocol violation.
def acr_h3_qpack__qpack_apply_decoder_stream(tbl: AcrH3Qpack__QpackTable, buf: str) -> AcrH3Qpack__QpackStreamRes:
    return acr_h3_qpack__dec_stream_loop(tbl, buf, 0)

# Fast-path static QPACK encoding for common HTTP/3 headers (zero static-table linear scan).
# local
def acr_h3_qpack__enc_field_fast(name: str, value: str) -> str:
    if (al_equal(name, ":method") and al_equal(value, "GET")):
        return bytes_byte(209)
    elif (al_equal(name, ":method") and al_equal(value, "POST")):
        return bytes_byte(212)
    elif (al_equal(name, ":scheme") and al_equal(value, "https")):
        return bytes_byte(215)
    elif (al_equal(name, ":status") and al_equal(value, "200")):
        return bytes_byte(217)
    elif (al_equal(name, ":path") and al_equal(value, "/")):
        return bytes_byte(193)
    elif al_equal(name, ":path"):
        return (bytes_byte(81) + acr_h3_qpack__qpack_encode_str(0, 7, value, None, None))
    elif (al_equal(name, ":authority") and (al_len(value) > 0)):
        return (bytes_byte(80) + acr_h3_qpack__qpack_encode_str(0, 7, value, None, None))
    elif al_equal(name, "content-length"):
        if al_equal(value, "0"):
            return bytes_byte(196)
        else:
            return (bytes_byte(84) + acr_h3_qpack__qpack_encode_str(0, 7, value, None, None))
    elif (al_equal(name, "x-content-type-options") and al_equal(value, "nosniff")):
        return bytes_byte(253)
    elif al_equal(name, "content-type"):
        if al_equal(value, "application/json"):
            return bytes_byte(238)
        elif al_equal(value, "text/html; charset=utf-8"):
            return bytes_byte(244)
        elif al_equal(value, "text/plain"):
            return bytes_byte(245)
        elif (al_equal(value, "application/json; charset=utf-8") or
            al_equal(value, "text/plain; charset=utf-8")):
            return (bytes_byte(95) + bytes_byte(29) + acr_h3_qpack__qpack_encode_str(0, 7, value, None, None))
        else:
            return ""
    else:
        return ""

# Encode one field line using only the static table and raw literals.
# local
def acr_h3_qpack__enc_field_static(name: str, value: str) -> str:
    fast = acr_h3_qpack__enc_field_fast(name, value)
    if (al_len(fast) > 0):
        return fast
    else:
        exact = acr_h3_qpack__qpack_static_find(name, value, True)
        if (exact >= 0):
            return acr_h3_qpack__qpack_encode_int(192, 6, exact)
        else:
            ni = acr_h3_qpack__qpack_static_find(name, "", None)
            if (ni >= 0):
                return (acr_h3_qpack__qpack_encode_int(80, 4, ni) + acr_h3_qpack__qpack_encode_str(0, 7, value, None, None))
            else:
                return (acr_h3_qpack__qpack_encode_str(32, 3, name, None, None) + acr_h3_qpack__qpack_encode_str(0, 7, value, None, None))

# Encode static-only field lines in order.
# local
def acr_h3_qpack__enc_fields_static(fs: list[tuple[str, str]], acc: list[str]) -> str:
    if (fs is None):
        return bytes_concat(reverse(acc))
    else:
        return acr_h3_qpack__enc_fields_static(tail(fs), cons(acr_h3_qpack__enc_field_static(head(head(fs)), tail(head(fs))), acc))

# Encode a static-only field section (Required Insert Count = 0, Delta Base = 0).
def acr_h3_qpack__qpack_encode_field_section_static(fields: list[tuple[str, str]]) -> str:
    return (bytes_byte(0) + bytes_byte(0) + acr_h3_qpack__enc_fields_static(fields, None))

# Decode one static-only field line at off (rejecting dynamic refs and Huffman literals), bounded by rem bytes.
# local
def acr_h3_qpack__dec_field_static(s: str, off: int, rem: int) -> tuple[tuple[str, str], int] | None:
    if (rem < 0):
        return None
    else:
        b = al_at(s, off)
        if al_num_eq((b & 192), 192):
            r = acr_h3_qpack__qpack_decode_int(s, off, 6)
            if ((r is None) or (head(r) < 0) or (head(r) >= 99)):
                return None
            else:
                return cons(
                    cons(acr_h3_qpack__qpack_static_name(head(r)), acr_h3_qpack__qpack_static_val(head(r))),
                    tail(r)
                )
        elif al_num_eq((b & 208), 80):
            r = acr_h3_qpack__qpack_decode_int(s, off, 4)
            if ((r is None) or (head(r) < 0) or (head(r) >= 99)):
                return None
            else:
                nm = acr_h3_qpack__qpack_static_name(head(r))
                vbud = al_wrap((rem - al_len(nm)))
                if (vbud < 0):
                    return None
                else:
                    v = acr_h3_qpack__qpack_decode_str(s, tail(r), 7, None, None, vbud)
                    if (v is None):
                        return None
                    else:
                        return cons(cons(nm, head(v)), tail(v))
        elif al_num_eq((b & 224), 32):
            nm = acr_h3_qpack__qpack_decode_str(s, off, 3, None, None, rem)
            if (nm is None):
                return None
            else:
                vbud = al_wrap((rem - al_len(head(nm))))
                if (vbud < 0):
                    return None
                else:
                    v = acr_h3_qpack__qpack_decode_str(s, tail(nm), 7, None, None, vbud)
                    if (v is None):
                        return None
                    else:
                        return cons(cons(head(nm), head(v)), tail(v))
        else:
            return None

# Decode static-only field lines enforcing RFC 9114 field section size and line limits before allocating literals.
# local
def acr_h3_qpack__dec_fields_static(s: str, off: int, size: int, n: int, acc: list[tuple[str, str]]) -> list[tuple[str, str]] | None:
    if (off >= al_len(s)):
        return reverse(acc)
    elif (n >= acr_h3_qpack__max_field_lines()):
        return None
    else:
        r = acr_h3_qpack__dec_field_static(s, off, al_wrap((al_wrap((acr_h3_qpack__max_field_section_size() - size)) - 32)))
        if (r is None):
            return None
        else:
            sz = al_wrap((size + al_wrap((32 + al_wrap((al_len(head(head(r))) + al_len(tail(head(r)))))))))
            if (sz > acr_h3_qpack__max_field_section_size()):
                return None
            else:
                return acr_h3_qpack__dec_fields_static(s, tail(r), sz, al_wrap((n + 1)), cons(head(r), acc))

# Decode a static-only field section (zero RIC, non-negative base, no dynamic refs or Huffman).
def acr_h3_qpack__qpack_decode_field_section_static(s: str) -> list[tuple[str, str]] | None:
    ric = acr_h3_qpack__qpack_decode_int(s, 0, 8)
    if ((ric is None) or
        (not al_num_eq(head(ric), 0)) or
        (tail(ric) >= al_len(s)) or
        al_num_eq((al_at(s, tail(ric)) & 128), 128)):
        return None
    else:
        base = acr_h3_qpack__qpack_decode_int(s, tail(ric), 7)
        if (base is None):
            return None
        else:
            return acr_h3_qpack__dec_fields_static(s, tail(base), 0, 0, None)

# Minimum referenced absolute index across a stream's unacknowledged sections.
# local
def acr_h3_qpack__refs_min_abs(rs: list[AcrH3Qpack__QpackSecRef], best: int) -> int:
    if (rs is None):
        return best
    else:
        m = acr_h3_qpack__qpacksecref_min_ref(head(rs))
        return acr_h3_qpack__refs_min_abs(tail(rs), (m if (m < best) else best))

# Minimum referenced absolute index across all streams in unacked, bounded above by best.
# local
def acr_h3_qpack__unacked_min_abs(ua: dict[int, list[AcrH3Qpack__QpackSecRef]], ks: list[int], best: int) -> int:
    if (ks is None):
        return best
    else:
        return acr_h3_qpack__unacked_min_abs(ua, tail(ks), acr_h3_qpack__refs_min_abs(ua.get(head(ks)), best))

# Exclusive upper bound on absolute indices safe to evict (never evict unacked or >= known-received).
# local
def acr_h3_qpack__safe_evict_limit(tbl: AcrH3Qpack__QpackTable, cur_min_abs: int) -> int:
    kr = acr_h3_qpack__qpacktable_known_received(tbl)
    u = (
        kr
        if (acr_h3_qpack__qpacktable_unacked_count(tbl) <= 0)
        else acr_h3_qpack__unacked_min_abs(acr_h3_qpack__qpacktable_unacked(tbl), map_keys(acr_h3_qpack__qpacktable_unacked(tbl)), kr)
    )
    if ((cur_min_abs >= 0) and (cur_min_abs < u)):
        return cur_min_abs
    else:
        return u

# True when evicting only entries strictly below lim suffices to bring table size <= target.
# local
def acr_h3_qpack__can_evict_to(entries: dict[int, AcrH3Qpack__QpackEntry], size: int, dropped: int, lim: int, target: int) -> bool:
    if (size <= target):
        return True
    elif ((dropped >= lim) or (not (dropped in entries))):
        return None
    else:
        ns = al_wrap((size - acr_h3_qpack__qpackentry_size(entries.get(dropped))))
        return acr_h3_qpack__can_evict_to(entries, (0 if (ns < 0) else ns), al_wrap((dropped + 1)), lim, target)

# True when any unacknowledged section in rs has Required Insert Count > known-received.
# local
def acr_h3_qpack__refs_blocking_p(rs: list[AcrH3Qpack__QpackSecRef], kr: int) -> bool:
    if (rs is None):
        return None
    elif (acr_h3_qpack__qpacksecref_ric(head(rs)) > kr):
        return True
    else:
        return acr_h3_qpack__refs_blocking_p(tail(rs), kr)

# Count streams with at least one potentially blocking unacknowledged section.
# local
def acr_h3_qpack__count_blocked_loop(ua: dict[int, list[AcrH3Qpack__QpackSecRef]], ks: list[int], kr: int, acc: int) -> int:
    if (ks is None):
        return acc
    else:
        return acr_h3_qpack__count_blocked_loop(ua, tail(ks), kr, (al_wrap((acc + 1)) if al_truthy(acr_h3_qpack__refs_blocking_p(ua.get(head(ks)), kr)) else acc))

# Number of currently potentially-blocking streams tracked by encoder table tbl (RFC 9204 Section 2.1.2).
def acr_h3_qpack__qpack_table_blocked_count(tbl: AcrH3Qpack__QpackTable) -> int:
    if (acr_h3_qpack__qpacktable_unacked_count(tbl) <= 0):
        return 0
    else:
        return acr_h3_qpack__count_blocked_loop(acr_h3_qpack__qpacktable_unacked(tbl), map_keys(acr_h3_qpack__qpacktable_unacked(tbl)), acr_h3_qpack__qpacktable_known_received(tbl), 0)

# True when stream sid is permitted to emit a blocking section (RIC > known-received) under max-blocked.
# local
def acr_h3_qpack__can_block_stream(tbl: AcrH3Qpack__QpackTable, sid: int) -> bool:
    mb = acr_h3_qpack__qpacktable_max_blocked(tbl)
    if (mb <= 0):
        return None
    elif ((sid >= 0) and
        (sid in acr_h3_qpack__qpacktable_unacked(tbl)) and
        al_truthy(acr_h3_qpack__refs_blocking_p(acr_h3_qpack__qpacktable_unacked(tbl).get(sid), acr_h3_qpack__qpacktable_known_received(tbl)))):
        return True
    else:
        return al_bool((acr_h3_qpack__qpack_table_blocked_count(tbl) < mb))

# Encode a literal field line with static name ref when available, else literal name.
# local
def acr_h3_qpack__enc_lit_field(sni: int, name: str, value: str, use_huff: bool, ht: huff.Hufftable) -> str:
    if (sni >= 0):
        return (acr_h3_qpack__qpack_encode_int(80, 4, sni) + acr_h3_qpack__qpack_encode_str(0, 7, value, use_huff, ht))
    else:
        return (acr_h3_qpack__qpack_encode_str(32, 3, name, use_huff, ht) + acr_h3_qpack__qpack_encode_str(0, 7, value, use_huff, ht))

# Encode one field line with safe eviction and peer blocked-stream enforcement; tracks (max-abs . min-abs).
# Returns (tbl . (inst-str . (field-line-str . (max-abs . min-abs)))).
# local
def acr_h3_qpack__enc_field_dyn(tbl: AcrH3Qpack__QpackTable, base: int, name: str, value: str, use_huff: bool, can_block: bool, max_abs: int, min_abs: int) -> tuple[AcrH3Qpack__QpackTable, tuple[str, tuple[str, tuple[int, int]]]]:
    ht = acr_h3_qpack__qpacktable_huff(tbl)
    fast = acr_h3_qpack__enc_field_fast(name, value)
    mm = cons(max_abs, min_abs)
    if (al_len(fast) > 0):
        return cons(tbl, cons("", cons(fast, mm)))
    else:
        sexact = acr_h3_qpack__qpack_static_find(name, value, True)
        if (sexact >= 0):
            return cons(tbl, cons("", cons(acr_h3_qpack__qpack_encode_int(192, 6, sexact), mm)))
        else:
            max_ref = (
                al_wrap((acr_h3_qpack__qpacktable_insert_count(tbl) - 1))
                if al_truthy(can_block)
                else al_wrap((acr_h3_qpack__qpacktable_known_received(tbl) - 1))
            )
            dexact = acr_h3_qpack__dyn_find_loop(acr_h3_qpack__qpacktable_entries(tbl), max_ref, acr_h3_qpack__qpacktable_dropped_count(tbl), name, value, True)
            if (dexact >= 0):
                line = (
                    acr_h3_qpack__qpack_encode_int(128, 6, al_wrap((al_wrap((base - 1)) - dexact)))
                    if (dexact < base)
                    else acr_h3_qpack__qpack_encode_int(16, 4, al_wrap((dexact - base)))
                )
                nmax = (dexact if (dexact > max_abs) else max_abs)
                nmin = (dexact if ((min_abs < 0) or (dexact < min_abs)) else min_abs)
                return cons(tbl, cons("", cons(line, cons(nmax, nmin))))
            else:
                esz = acr_h3_qpack__qpack_entry_size(name, value)
                cap = acr_h3_qpack__qpacktable_cap(tbl)
                sni = acr_h3_qpack__qpack_static_find(name, "", None)
                lit = acr_h3_qpack__enc_lit_field(sni, name, value, use_huff, ht)
                already = (
                    al_bool((not al_truthy(can_block))) and
                    al_bool((acr_h3_qpack__qpack_table_find(tbl, name, value, True) >= 0))
                )
                ev_lim = acr_h3_qpack__safe_evict_limit(tbl, min_abs)
                safe_ins = (
                    (
                        (
                            acr_h3_qpack__can_evict_to(acr_h3_qpack__qpacktable_entries(tbl), acr_h3_qpack__qpacktable_size(tbl), acr_h3_qpack__qpacktable_dropped_count(tbl), ev_lim, al_wrap((cap - esz)))
                            if (esz <= cap)
                            else None
                        )
                        if (cap > 0)
                        else None
                    )
                    if (not al_truthy(already))
                    else None
                )
                if (not al_truthy(safe_ins)):
                    return cons(tbl, cons("", cons(lit, mm)))
                else:
                    dni = (-1 if (sni >= 0) else acr_h3_qpack__qpack_table_find(tbl, name, "", None))
                    inst = (acr_h3_qpack__qpack_enc_insert_name_ref(True, sni, value, use_huff, ht) if (sni >= 0) else (acr_h3_qpack__qpack_enc_insert_name_ref(None, al_wrap((al_wrap((acr_h3_qpack__qpacktable_insert_count(tbl) - 1)) - dni)), value, use_huff, ht) if (dni >= 0) else acr_h3_qpack__qpack_enc_insert_literal(name, value, use_huff, ht)))
                    t2 = acr_h3_qpack__qpack_table_insert(tbl, name, value)
                    if (t2 is None):
                        return cons(tbl, cons("", cons(lit, mm)))
                    elif (not al_truthy(can_block)):
                        return cons(t2, cons(inst, cons(lit, mm)))
                    else:
                        nabs = al_wrap((acr_h3_qpack__qpacktable_insert_count(t2) - 1))
                        line = acr_h3_qpack__qpack_encode_int(16, 4, al_wrap((nabs - base)))
                        nmax = (nabs if (nabs > max_abs) else max_abs)
                        nmin = (nabs if ((min_abs < 0) or (nabs < min_abs)) else min_abs)
                        return cons(t2, cons(inst, cons(line, cons(nmax, nmin))))

# Fold dynamic field line encoding across fields with fixed Base = initial insert-count.
# local
def acr_h3_qpack__enc_fields_dyn_loop(tbl: AcrH3Qpack__QpackTable, sid: int, base: int, fs: list[tuple[str, str]], use_huff: bool, can_block: bool, insts: list[str], lines: list[str], max_abs: int, min_abs: int) -> AcrH3Qpack__QpackEncRes:
    if (fs is None):
        ric = (0 if (max_abs < 0) else al_wrap((max_abs + 1)))
        eric = acr_h3_qpack__qpack_encode_ric(acr_h3_qpack__qpacktable_peer_max_cap(tbl), ric)
        prefix = ((bytes_byte(0) + bytes_byte(0)) if al_num_eq(ric, 0) else ((acr_h3_qpack__qpack_encode_int(0, 8, eric) + acr_h3_qpack__qpack_encode_int(0, 7, al_wrap((base - ric)))) if (base >= ric) else (acr_h3_qpack__qpack_encode_int(0, 8, eric) + acr_h3_qpack__qpack_encode_int(128, 7, al_wrap((al_wrap((ric - base)) - 1))))))
        tbl2 = (
            tbl
            if (ric <= 0)
            else (
                lambda ua:
                    (
                        lambda prev:
                            acr_h3_qpack__qpacktable_with_unacked_count(
                                acr_h3_qpack__qpacktable_with_unacked(
                                    tbl,
                                    map_put(ua, sid, append(prev, [acr_h3_qpack__make_qpacksecref(ric, min_abs)]))
                                ),
                                al_wrap((acr_h3_qpack__qpacktable_unacked_count(tbl) + 1))
                            )
                    )((ua.get(sid) if (sid in ua) else None))
            )(acr_h3_qpack__qpacktable_unacked(tbl))
        )
        return acr_h3_qpack__make_qpackencres(
            tbl2,
            bytes_concat(reverse(insts)),
            (prefix + bytes_concat(reverse(lines))),
            ric
        )
    else:
        f = head(fs)
        r = acr_h3_qpack__enc_field_dyn(tbl, base, head(f), tail(f), use_huff, can_block, max_abs, min_abs)
        t2 = head(r)
        inst = head(tail(r))
        line = head(tail(tail(r)))
        mm = tail(tail(tail(r)))
        return acr_h3_qpack__enc_fields_dyn_loop(t2, sid, base, tail(fs), use_huff, can_block, (cons(inst, insts) if (al_len(inst) > 0) else insts), cons(line, lines), head(mm), tail(mm))

# Encode a field section for stream sid using QPACK dynamic table tbl (static-only when cap == 0
# or when tracked unacknowledged sections reach max-unacked-sections).
def acr_h3_qpack__qpack_encode_section_stream(tbl: AcrH3Qpack__QpackTable, sid: int, fields: list[tuple[str, str]], use_huff: bool) -> AcrH3Qpack__QpackEncRes:
    if ((acr_h3_qpack__qpacktable_cap(tbl) <= 0) or
        (acr_h3_qpack__qpacktable_unacked_count(tbl) >= acr_h3_qpack__max_unacked_sections())):
        return acr_h3_qpack__make_qpackencres(tbl, "", acr_h3_qpack__qpack_encode_field_section_static(fields), 0)
    else:
        return acr_h3_qpack__enc_fields_dyn_loop(tbl, sid, acr_h3_qpack__qpacktable_insert_count(tbl), fields, use_huff, acr_h3_qpack__can_block_stream(tbl, sid), None, None, -1, -1)

# Encode a field section using QPACK dynamic table tbl without an explicit stream id (sid = -1).
def acr_h3_qpack__qpack_encode_section_dyn(tbl: AcrH3Qpack__QpackTable, fields: list[tuple[str, str]], use_huff: bool) -> AcrH3Qpack__QpackEncRes:
    return acr_h3_qpack__qpack_encode_section_stream(tbl, -1, fields, use_huff)

# Look up a dynamic entry at abs-idx, verifying it is strictly below ric and not evicted.
# local
def acr_h3_qpack__dyn_checked(tbl: AcrH3Qpack__QpackTable, abs_2: int, ric: int) -> AcrH3Qpack__QpackEntry | None:
    if ((abs_2 < 0) or (abs_2 >= ric)):
        return None
    else:
        return acr_h3_qpack__qpack_table_get_abs(tbl, abs_2)

# Decode one dynamic-capable RFC 9204 Section 4.5 field line at off, validating indices and enforcing rem budget first.
# local
def acr_h3_qpack__dec_field_dyn(tbl: AcrH3Qpack__QpackTable, base: int, ric: int, s: str, off: int, rem: int) -> tuple[tuple[str, str], int] | None:
    if (rem < 0):
        return None
    else:
        b = al_at(s, off)
        ht = acr_h3_qpack__qpacktable_huff(tbl)
        if al_num_eq((b & 128), 128):
            is_st = al_bool(al_num_eq((b & 64), 64))
            r = acr_h3_qpack__qpack_decode_int(s, off, 6)
            if (r is None):
                return None
            elif al_truthy(is_st):
                if ((head(r) < 0) or (head(r) >= 99)):
                    return None
                else:
                    return cons(
                        cons(acr_h3_qpack__qpack_static_name(head(r)), acr_h3_qpack__qpack_static_val(head(r))),
                        tail(r)
                    )
            else:
                e = acr_h3_qpack__dyn_checked(tbl, al_wrap((al_wrap((base - 1)) - head(r))), ric)
                if (e is None):
                    return None
                else:
                    return cons(cons(acr_h3_qpack__qpackentry_name(e), acr_h3_qpack__qpackentry_value(e)), tail(r))
        elif al_num_eq((b & 240), 16):
            r = acr_h3_qpack__qpack_decode_int(s, off, 4)
            if (r is None):
                return None
            else:
                e = acr_h3_qpack__dyn_checked(tbl, al_wrap((base + head(r))), ric)
                if (e is None):
                    return None
                else:
                    return cons(cons(acr_h3_qpack__qpackentry_name(e), acr_h3_qpack__qpackentry_value(e)), tail(r))
        elif al_num_eq((b & 192), 64):
            is_st = al_bool(al_num_eq((b & 16), 16))
            r = acr_h3_qpack__qpack_decode_int(s, off, 4)
            if (r is None):
                return None
            else:
                nm = (
                    (None if ((head(r) < 0) or (head(r) >= 99)) else acr_h3_qpack__qpack_static_name(head(r)))
                    if al_truthy(is_st)
                    else (
                        lambda e:
                            (None if (e is None) else acr_h3_qpack__qpackentry_name(e))
                    )(acr_h3_qpack__dyn_checked(tbl, al_wrap((al_wrap((base - 1)) - head(r))), ric))
                )
                if (nm is None):
                    return None
                else:
                    vbud = al_wrap((rem - al_len(nm)))
                    if (vbud < 0):
                        return None
                    else:
                        v = acr_h3_qpack__qpack_decode_str(s, tail(r), 7, True, ht, vbud)
                        if (v is None):
                            return None
                        else:
                            return cons(cons(nm, head(v)), tail(v))
        elif al_num_eq((b & 224), 32):
            nm = acr_h3_qpack__qpack_decode_str(s, off, 3, True, ht, rem)
            if (nm is None):
                return None
            else:
                vbud = al_wrap((rem - al_len(head(nm))))
                if (vbud < 0):
                    return None
                else:
                    v = acr_h3_qpack__qpack_decode_str(s, tail(nm), 7, True, ht, vbud)
                    if (v is None):
                        return None
                    else:
                        return cons(cons(head(nm), head(v)), tail(v))
        elif al_num_eq((b & 240), 0):
            r = acr_h3_qpack__qpack_decode_int(s, off, 3)
            if (r is None):
                return None
            else:
                e = acr_h3_qpack__dyn_checked(tbl, al_wrap((base + head(r))), ric)
                if (e is None):
                    return None
                else:
                    vbud = al_wrap((rem - al_len(acr_h3_qpack__qpackentry_name(e))))
                    if (vbud < 0):
                        return None
                    else:
                        v = acr_h3_qpack__qpack_decode_str(s, tail(r), 7, True, ht, vbud)
                        if (v is None):
                            return None
                        else:
                            return cons(cons(acr_h3_qpack__qpackentry_name(e), head(v)), tail(v))
        else:
            return None

# Decode dynamic field lines until end of section, enforcing size and line-count limits before decoding literals.
# local
def acr_h3_qpack__dec_fields_dyn_loop(tbl: AcrH3Qpack__QpackTable, base: int, ric: int, s: str, off: int, size: int, n: int, acc: list[tuple[str, str]]) -> AcrH3Qpack__QpackDecRes:
    if (off >= al_len(s)):
        return acr_h3_qpack__make_qpackdecres(0, reverse(acc), ric, 0)
    elif (n >= acr_h3_qpack__max_field_lines()):
        return acr_h3_qpack__make_qpackdecres(2, None, 0, 512)
    else:
        r = acr_h3_qpack__dec_field_dyn(tbl, base, ric, s, off, al_wrap((al_wrap((acr_h3_qpack__max_field_section_size() - size)) - 32)))
        if (r is None):
            return acr_h3_qpack__make_qpackdecres(2, None, 0, 512)
        else:
            sz = al_wrap((size + al_wrap((32 + al_wrap((al_len(head(head(r))) + al_len(tail(head(r)))))))))
            if (sz > acr_h3_qpack__max_field_section_size()):
                return acr_h3_qpack__make_qpackdecres(2, None, 0, 512)
            else:
                return acr_h3_qpack__dec_fields_dyn_loop(tbl, base, ric, s, tail(r), sz, al_wrap((n + 1)), cons(head(r), acc))

# Decode a QPACK field section against dynamic table tbl: returns status 0 (ok), 1 (blocked on ric),
# or 2 (QPACK_DECOMPRESSION_FAILED = 512).
def acr_h3_qpack__qpack_decode_section_dyn(tbl: AcrH3Qpack__QpackTable, s: str) -> AcrH3Qpack__QpackDecRes:
    eric = acr_h3_qpack__qpack_decode_int(s, 0, 8)
    if ((eric is None) or (tail(eric) >= al_len(s))):
        return acr_h3_qpack__make_qpackdecres(2, None, 0, 512)
    else:
        ric = acr_h3_qpack__qpack_decode_ric(acr_h3_qpack__qpacktable_max_cap(tbl), acr_h3_qpack__qpacktable_insert_count(tbl), head(eric))
        if (ric < 0):
            return acr_h3_qpack__make_qpackdecres(2, None, 0, 512)
        elif (ric > acr_h3_qpack__qpacktable_insert_count(tbl)):
            return acr_h3_qpack__make_qpackdecres(1, None, ric, 0)
        else:
            sb = al_at(s, tail(eric))
            neg = al_bool(al_num_eq((sb & 128), 128))
            db = acr_h3_qpack__qpack_decode_int(s, tail(eric), 7)
            if (db is None):
                return acr_h3_qpack__make_qpackdecres(2, None, 0, 512)
            else:
                base = (al_wrap((al_wrap((ric - head(db))) - 1)) if al_truthy(neg) else al_wrap((ric + head(db))))
                if (base < 0):
                    return acr_h3_qpack__make_qpackdecres(2, None, 0, 512)
                else:
                    return acr_h3_qpack__dec_fields_dyn_loop(tbl, base, ric, s, tail(db), 0, 0, None)

