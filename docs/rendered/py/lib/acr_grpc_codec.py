# [Alien pure view (python) | 82 fns, 3 structs | 0 effectful]
from __future__ import annotations
from dataclasses import dataclass
# Alien semantics helpers used below
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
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

# module acr_grpc_codec

# export: imin, ms-until, u32-be, u16-be, rd-u16, rd-u32, starts-with, ends-with, grpc-pct-encode, grpc-pct-decode, grpc-base64-encode, grpc-base64-decode, grpc-binary-metadata-values, grpc-parse-timeout, grpc-format-timeout, grpc-http-status-to-code, parse-digits, md-to-wire, md-decode, pairs-to-map, grpc-content-type-p, gsreqhdrs, make-gsreqhdrs, gsreqhdrs-err, gsreqhdrs-pseudo, gsreqhdrs-headers, gsflood, gs-flood-new, gs-flood-ctl, gs-flood-open, gs-flood-reset, gs-parse-hdrs, gs-req-hdrs, gs-hdr-clen, gs-hpack-decode, strip-headers, strip-data, chunks-len, header-frames, status-pairs, resp-pairs, call-headers, parse-status, grpc-path-ok, grpcsettings, grpcsettings-err, grpcsettings-has-ht, grpcsettings-ht, grpcsettings-min-ht, grpcsettings-iw, grpcsettings-mf, grpcsettings-ms, grpc-settings-has-iws-p, grpc-parse-settings

import acr_h2 as h2

import http1_lex as h1x

# Smaller of two integers.
def acr_grpc_codec__imin(a: int, b: int) -> int:
    if (a < b):
        return a
    else:
        return b

# Convert a monotonic deadline to a receive timeout without expiring early or wrapping 61-bit fixnums.
def acr_grpc_codec__ms_until(deadline: int, now: int) -> int:
    if (deadline <= now):
        return 0
    elif ((deadline >= 0) and (now < 0)):
        d1 = al_wrap((deadline // 1000000))
        r1 = (deadline % 1000000)
        a2 = al_wrap((-1 - now))
        q2 = al_wrap((a2 // 1000000))
        r2 = al_wrap(((a2 % 1000000) + 1))
        rs = al_wrap((r1 + r2))
        return al_wrap((al_wrap((d1 + q2)) + (0 if al_num_eq(rs, 0) else (1 if (rs <= 1000000) else 2))))
    else:
        diff = al_wrap((deadline - now))
        q = al_wrap((diff // 1000000))
        if al_num_eq((diff % 1000000), 0):
            return q
        else:
            return al_wrap((q + 1))

# Encode v as 4 big-endian bytes.
def acr_grpc_codec__u32_be(v: int) -> str:
    return (bytes_byte(((v >> 24) & 255)) + bytes_byte(((v >> 16) & 255)) + bytes_byte(((v >> 8) & 255)) + bytes_byte((v & 255)))

# Encode v as 2 big-endian bytes.
def acr_grpc_codec__u16_be(v: int) -> str:
    return (bytes_byte(((v >> 8) & 255)) + bytes_byte((v & 255)))

# Read a big-endian 16-bit integer at off.
def acr_grpc_codec__rd_u16(s: str, off: int) -> int:
    return (al_wrap((al_at(s, off) << 8)) | al_at(s, al_wrap((off + 1))))

# Read a big-endian 32-bit integer at off.
def acr_grpc_codec__rd_u32(s: str, off: int) -> int:
    return (al_wrap((al_at(s, off) << 24)) | (al_wrap((al_at(s, al_wrap((off + 1))) << 16)) | (al_wrap((al_at(s, al_wrap((off + 2))) << 8)) | al_at(s, al_wrap((off + 3))))))

# True when s begins with prefix.
def acr_grpc_codec__starts_with(s: str, prefix: str) -> bool:
    return (al_bool((al_len(s) >= al_len(prefix))) and al_equal(al_sub(s, 0, al_len(prefix)), prefix))

# True when s ends with suffix.
def acr_grpc_codec__ends_with(s: str, suffix: str) -> bool:
    n = al_len(s)
    k = al_len(suffix)
    return (al_bool((n >= k)) and al_equal(al_sub(s, al_wrap((n - k)), n), suffix))

# Upper-case hexadecimal digit for a nibble.
# local
def acr_grpc_codec__hex_char(n: int) -> str:
    return al_sub("0123456789ABCDEF", n, al_wrap((n + 1)))

# Value of an ASCII hexadecimal digit, or -1.
# local
def acr_grpc_codec__hex_val(c: int) -> int:
    if ((c >= 48) and (c <= 57)):
        return al_wrap((c - 48))
    elif ((c >= 65) and (c <= 70)):
        return al_wrap((c - 55))
    elif ((c >= 97) and (c <= 102)):
        return al_wrap((c - 87))
    else:
        return -1

# Percent-encode bytes outside printable ASCII and '%' (gRPC grpc-message encoding), plus a leading
# or trailing space, which RFC 9113 Section 8.2.1 forbids at the edges of a field value.
# local
def acr_grpc_codec__pct_enc_loop(s: str, i: int, n: int, acc: list[str]) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        c = al_at(s, i)
        return acr_grpc_codec__pct_enc_loop(s, al_wrap((i + 1)), n, cons(
            (
                ("%" + acr_grpc_codec__hex_char((c >> 4)) + acr_grpc_codec__hex_char((c & 15)))
                if ((c < 32) or
                    (c > 126) or
                    al_num_eq(c, 37) or
                    (al_num_eq(c, 32) and (al_num_eq(i, 0) or al_num_eq(i, al_wrap((n - 1))))))
                else al_sub(s, i, al_wrap((i + 1)))
            ),
            acc
        ))

# Percent-encode a status message for the grpc-message header.
def acr_grpc_codec__grpc_pct_encode(s: str) -> str:
    return acr_grpc_codec__pct_enc_loop(s, 0, al_len(s), None)

# Decode %XX escapes; malformed escapes are kept verbatim as the gRPC spec requires.
# local
def acr_grpc_codec__pct_dec_loop(s: str, i: int, n: int, acc: list[str]) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 37) and
            (al_wrap((i + 2)) < n) and
            (acr_grpc_codec__hex_val(al_at(s, al_wrap((i + 1)))) >= 0) and
            (acr_grpc_codec__hex_val(al_at(s, al_wrap((i + 2)))) >= 0)):
            return acr_grpc_codec__pct_dec_loop(s, al_wrap((i + 3)), n, cons(
                bytes_byte((al_wrap((acr_grpc_codec__hex_val(al_at(s, al_wrap((i + 1)))) << 4)) | acr_grpc_codec__hex_val(al_at(s, al_wrap((i + 2)))))),
                acc
            ))
        else:
            return acr_grpc_codec__pct_dec_loop(s, al_wrap((i + 1)), n, cons(al_sub(s, i, al_wrap((i + 1))), acc))

# Decode a percent-encoded grpc-message value.
def acr_grpc_codec__grpc_pct_decode(s: str) -> str:
    return acr_grpc_codec__pct_dec_loop(s, 0, al_len(s), None)

# The standard Base64 alphabet.
# local
def acr_grpc_codec__b64_alpha() -> str:
    return "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"

# One Base64 output character for a 6-bit value.
# local
def acr_grpc_codec__b64_char(v: int) -> str:
    return al_sub(acr_grpc_codec__b64_alpha(), v, al_wrap((v + 1)))

# Padded Base64 encoding, three input bytes per step.
# local
def acr_grpc_codec__b64_enc_loop(s: str, i: int, n: int, acc: list[str]) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        r = al_wrap((n - i))
        b0 = al_at(s, i)
        b1 = (al_at(s, al_wrap((i + 1))) if (r > 1) else 0)
        b2 = (al_at(s, al_wrap((i + 2))) if (r > 2) else 0)
        chunk = (acr_grpc_codec__b64_char((b0 >> 2)) + acr_grpc_codec__b64_char((al_wrap(((b0 & 3) << 4)) | (b1 >> 4))) + (acr_grpc_codec__b64_char((al_wrap(((b1 & 15) << 2)) | (b2 >> 6))) if (r > 1) else "=") + (acr_grpc_codec__b64_char((b2 & 63)) if (r > 2) else "="))
        return acr_grpc_codec__b64_enc_loop(s, al_wrap((i + 3)), n, cons(chunk, acc))

# Base64-encode binary metadata ("-bin" header values).
def acr_grpc_codec__grpc_base64_encode(s: str) -> str:
    return acr_grpc_codec__b64_enc_loop(s, 0, al_len(s), None)

# Value of a standard RFC 4648 Base64 character, or -1.
# local
def acr_grpc_codec__b64_val(c: int) -> int:
    if ((c >= 65) and (c <= 90)):
        return al_wrap((c - 65))
    elif ((c >= 97) and (c <= 122)):
        return al_wrap((c - 71))
    elif ((c >= 48) and (c <= 57)):
        return al_wrap((c + 4))
    elif al_num_eq(c, 43):
        return 62
    elif al_num_eq(c, 47):
        return 63
    else:
        return -1

# Decode Base64 sextets from i, accumulating bits; nil on any invalid character.
# local
def acr_grpc_codec__b64_dec_loop(s: str, i: int, n: int, bits: int, nbits: int, acc: list[str]) -> str | None:
    if (i >= n):
        if ((nbits >= 6) or (not al_num_eq((bits & al_wrap((al_wrap((1 << (nbits & 63))) - 1))), 0))):
            return None
        else:
            return bytes_concat(reverse(acc))
    else:
        v = acr_grpc_codec__b64_val(al_at(s, i))
        if (v < 0):
            return None
        else:
            b = ((al_wrap((bits << 6)) | v) & 4095)
            nb = al_wrap((nbits + 6))
            if (nb >= 8):
                return acr_grpc_codec__b64_dec_loop(s, al_wrap((i + 1)), n, b, al_wrap((nb - 8)), cons(bytes_byte(((b >> (al_wrap((nb - 8)) & 63)) & 255)), acc))
            else:
                return acr_grpc_codec__b64_dec_loop(s, al_wrap((i + 1)), n, b, nb, acc)

# Strip trailing '=' padding (at most two) before decoding.
# local
def acr_grpc_codec__b64_unpadded_len(s: str, n: int, k: int) -> int:
    if ((n > 0) and (k < 2) and al_num_eq(al_at(s, al_wrap((n - 1))), 61)):
        return acr_grpc_codec__b64_unpadded_len(s, al_wrap((n - 1)), al_wrap((k + 1)))
    else:
        return n

# Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed.
def acr_grpc_codec__grpc_base64_decode(s: str) -> str | None:
    n = acr_grpc_codec__b64_unpadded_len(s, al_len(s), 0)
    r = (n % 4)
    pad = al_wrap((al_len(s) - n))
    if (al_num_eq(r, 1) or ((pad > 0) and ((r < 2) or (not al_num_eq(pad, al_wrap((4 - r))))))):
        return None
    else:
        return acr_grpc_codec__b64_dec_loop(s, 0, n, 0, 0, None)

# Parse decimal digits s[i..n) into a 61-bit fixnum; -1 on any non-digit or overflow.
def acr_grpc_codec__parse_digits(s: str, i: int, n: int, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            d = al_wrap((c - 48))
            if ((acc > 115292150460684697) or (al_num_eq(acc, 115292150460684697) and (d > 5))):
                return -1
            else:
                return acr_grpc_codec__parse_digits(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
        else:
            return -1

# Ceiling division for non-negative operands.
# local
def acr_grpc_codec__ceil_div(a: int, b: int) -> int:
    return al_wrap((al_wrap((a + al_wrap((b - 1)))) // b))

# Parse a grpc-timeout value (1..8 ASCII digits plus unit H, M, S, m, u or n) into milliseconds,
# rounding sub-millisecond units up; -1 when malformed.
def acr_grpc_codec__grpc_parse_timeout(s: str) -> int:
    n = al_len(s)
    if ((n < 2) or (n > 9)):
        return -1
    else:
        v = acr_grpc_codec__parse_digits(s, 0, al_wrap((n - 1)), 0)
        unit = al_at(s, al_wrap((n - 1)))
        if (v < 0):
            return -1
        elif al_num_eq(unit, 72):
            return al_wrap((v * 3600000))
        elif al_num_eq(unit, 77):
            return al_wrap((v * 60000))
        elif al_num_eq(unit, 83):
            return al_wrap((v * 1000))
        elif al_num_eq(unit, 109):
            return v
        elif al_num_eq(unit, 117):
            return acr_grpc_codec__ceil_div(v, 1000)
        elif al_num_eq(unit, 110):
            return acr_grpc_codec__ceil_div(v, 1000000)
        else:
            return -1

# Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large); a non-positive
# one is "0m" and seconds round up without overflowing, so the value is always 1..8 digits plus a unit.
def acr_grpc_codec__grpc_format_timeout(ms: int) -> str:
    if (ms <= 0):
        return "0m"
    elif (ms <= 99999999):
        return (str(ms) + "m")
    else:
        return (str(acr_grpc_codec__imin(al_wrap((al_wrap((ms // 1000)) + (0 if al_num_eq((ms % 1000), 0) else 1))), 99999999)) + "S")

# Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping).
def acr_grpc_codec__grpc_http_status_to_code(status: int) -> int:
    if al_num_eq(status, 400):
        return 13
    elif al_num_eq(status, 401):
        return 16
    elif al_num_eq(status, 403):
        return 7
    elif al_num_eq(status, 404):
        return 12
    elif (al_num_eq(status, 429) or
        al_num_eq(status, 502) or
        al_num_eq(status, 503) or
        al_num_eq(status, 504)):
        return 14
    else:
        return 2

# True for a valid lowercase metadata name byte: a-z, 0-9, '-', '_', '.'.
# local
def acr_grpc_codec__md_name_byte_ok(c: int) -> bool:
    return (
        (al_bool((c >= 97)) and al_bool((c <= 122))) or
        (
            (al_bool((c >= 48)) and al_bool((c <= 57))) or
            (al_bool(al_num_eq(c, 45)) or (al_bool(al_num_eq(c, 95)) or al_bool(al_num_eq(c, 46))))
        )
    )

# Check every byte of a metadata name from i.
# local
def acr_grpc_codec__md_name_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy(acr_grpc_codec__md_name_byte_ok(al_at(s, i))):
        return acr_grpc_codec__md_name_loop(s, al_wrap((i + 1)), n)
    else:
        return None

# True for a non-empty, lowercase gRPC metadata name.
# local
def acr_grpc_codec__md_name_ok(s: str) -> bool:
    return (acr_grpc_codec__md_name_loop(s, 0, al_len(s)) if (al_len(s) > 0) else None)

# Check every byte of an ASCII metadata value from i (printable ASCII and space only).
# local
def acr_grpc_codec__md_value_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif ((al_at(s, i) >= 32) and (al_at(s, i) <= 126)):
        return acr_grpc_codec__md_value_loop(s, al_wrap((i + 1)), n)
    else:
        return None

# True for a printable-ASCII metadata value.
# local
def acr_grpc_codec__md_value_ok(s: str) -> bool:
    return acr_grpc_codec__md_value_loop(s, 0, al_len(s))

# Names an application may never set as custom metadata (transport and gRPC-reserved headers).
# local
def acr_grpc_codec__md_reserved(k: str) -> bool:
    return al_or(
        acr_grpc_codec__starts_with(k, "grpc-"),
        lambda: (
            al_equal(k, "content-type") or
            (
                al_equal(k, "te") or
                (
                    al_equal(k, "user-agent") or
                    (
                        al_equal(k, "host") or
                        (
                            al_equal(k, "connection") or
                            (
                                al_equal(k, "keep-alive") or
                                (
                                    al_equal(k, "proxy-connection") or
                                    (al_equal(k, "transfer-encoding") or (al_equal(k, "upgrade") or al_equal(k, "content-length")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Encode custom metadata into wire header pairs: names are lowercased, reserved or invalid names
# are dropped, "-bin" values are Base64-encoded, and other values have surrounding SP/HTAB trimmed
# (RFC 9113 Section 8.2.1 forbids them on the wire) and must be printable ASCII.
def acr_grpc_codec__md_to_wire(md: dict[str, str], keys: list[str], acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (keys is None):
        return reverse(acc)
    else:
        k0 = head(keys)
        k = string_downcase(k0)
        v0 = md.get(k0)
        start = acr_grpc_codec__md_left(v0, 0, al_len(v0))
        v = (
            v0
            if al_truthy(acr_grpc_codec__ends_with(k, "-bin"))
            else al_sub(v0, start, acr_grpc_codec__md_right(v0, start, al_len(v0)))
        )
        if ((not al_truthy(acr_grpc_codec__md_name_ok(k))) or al_truthy(acr_grpc_codec__md_reserved(k))):
            return acr_grpc_codec__md_to_wire(md, tail(keys), acc)
        elif al_truthy(acr_grpc_codec__ends_with(k, "-bin")):
            return acr_grpc_codec__md_to_wire(md, tail(keys), cons(cons(k, acr_grpc_codec__grpc_base64_encode(v)), acc))
        elif al_truthy(acr_grpc_codec__md_value_ok(v)):
            return acr_grpc_codec__md_to_wire(md, tail(keys), cons(cons(k, v), acc))
        else:
            return acr_grpc_codec__md_to_wire(md, tail(keys), acc)

# Trim HTTP optional whitespace from the left of one metadata value.
# local
def acr_grpc_codec__md_left(s: str, i: int, end: int) -> int:
    if ((i < end) and (al_num_eq(al_at(s, i), 32) or al_num_eq(al_at(s, i), 9))):
        return acr_grpc_codec__md_left(s, al_wrap((i + 1)), end)
    else:
        return i

# Trim HTTP optional whitespace from the right of one metadata value.
# local
def acr_grpc_codec__md_right(s: str, start: int, end: int) -> int:
    if ((start < end) and
        (al_num_eq(al_at(s, al_wrap((end - 1))), 32) or al_num_eq(al_at(s, al_wrap((end - 1))), 9))):
        return acr_grpc_codec__md_right(s, start, al_wrap((end - 1)))
    else:
        return end

# Decode each comma-separated binary metadata occurrence; nil if any occurrence is malformed.
# local
def acr_grpc_codec__md_bin_decode(s: str, i: int, acc: list[str]) -> list[str]:
    comma = bytes_find_byte(s, i, 44)
    end = (al_len(s) if (comma < 0) else comma)
    start = acr_grpc_codec__md_left(s, i, end)
    v = acr_grpc_codec__grpc_base64_decode(al_sub(s, start, acr_grpc_codec__md_right(s, start, end)))
    if (v is None):
        return None
    elif (comma < 0):
        return reverse(cons(v, acc))
    else:
        return acr_grpc_codec__md_bin_decode(s, al_wrap((comma + 1)), cons(v, acc))

# Use a key that cannot occur on the wire to retain repeated binary values alongside the first.
# local
def acr_grpc_codec__md_bin_key(k: str) -> str:
    return (":grpc-bin:" + k)

# Read all decoded occurrences of a binary metadata key, in wire order.
# The ordinary metadata lookup still returns the first occurrence for compatibility.
def acr_grpc_codec__grpc_binary_metadata_values(md: dict[str, str], k: str) -> list[str]:
    multi = acr_grpc_codec__md_bin_key(k)
    if (multi in md):
        return acr_grpc_codec__md_bin_decode(md.get(multi), 0, None)
    elif (al_truthy(acr_grpc_codec__ends_with(k, "-bin")) and (k in md)):
        return [md.get(k)]
    else:
        return None

# Decode binary metadata, retaining repeated occurrences and dropping malformed values.
# local
def acr_grpc_codec__md_from_wire(hdrs: dict[str, str], keys: list[str], acc: dict[str, str]) -> dict[str, str]:
    if (keys is None):
        return acc
    else:
        k = head(keys)
        v = hdrs.get(k)
        if al_truthy(acr_grpc_codec__ends_with(k, "-bin")):
            ds = acr_grpc_codec__md_bin_decode(v, 0, None)
            return acr_grpc_codec__md_from_wire(hdrs, tail(keys), (acc if (ds is None) else (map_put(acc, k, head(ds)) if (tail(ds) is None) else map_put(map_put(acc, k, head(ds)), acr_grpc_codec__md_bin_key(k), v))))
        else:
            return acr_grpc_codec__md_from_wire(hdrs, tail(keys), map_put(acc, k, v))

# Decode all "-bin" values of a header map.
def acr_grpc_codec__md_decode(hdrs: dict[str, str]) -> dict[str, str]:
    return acr_grpc_codec__md_from_wire(hdrs, map_keys(hdrs), {})

# Convert a list of header pairs into a map (later duplicates overwrite earlier ones).
def acr_grpc_codec__pairs_to_map(ps: list[tuple[str, str]], acc: dict[str, str]) -> dict[str, str]:
    if (ps is None):
        return acc
    else:
        return acr_grpc_codec__pairs_to_map(tail(ps), map_put(acc, head(head(ps)), tail(head(ps))))

# True when a content-type names the gRPC protocol ("application/grpc", "+proto", ";params").
def acr_grpc_codec__grpc_content_type_p(ct: str) -> bool:
    c = string_downcase(ct)
    return (
        True
        if al_equal(c, "application/grpc")
        else al_or(
            acr_grpc_codec__starts_with(c, "application/grpc+"),
            lambda: acr_grpc_codec__starts_with(c, "application/grpc;")
        )
    )

# Validated request header block: err is "" when well-formed.
@dataclass(frozen=True)
class AcrGrpcCodec__GsReqHdrs:
    err: str
    pseudo: dict[str, str]
    headers: dict[str, str]

# Per-connection HTTP/2 control-frame and rapid-reset flood counters (CVE-2019-9512/9515, CVE-2023-44487).
@dataclass(frozen=True)
class AcrGrpcCodec__GsFlood:
    ctl_frames: int
    opened: int
    resets: int

# Construct zeroed flood counters for a fresh gRPC HTTP/2 connection.
def acr_grpc_codec__gs_flood_new() -> AcrGrpcCodec__GsFlood:
    return acr_grpc_codec__make_gsflood(0, 0, 0)

# Count one non-ACK PING or SETTINGS control frame; returns nil once the 1024-frame flood cap is exceeded.
def acr_grpc_codec__gs_flood_ctl(fl: AcrGrpcCodec__GsFlood) -> AcrGrpcCodec__GsFlood | None:
    n = al_wrap((acr_grpc_codec__gsflood_ctl_frames(fl) + 1))
    if (n > 1024):
        return None
    else:
        return acr_grpc_codec__gsflood_with_ctl_frames(fl, n)

# Count one newly opened peer stream for rapid-reset ratio accounting.
def acr_grpc_codec__gs_flood_open(fl: AcrGrpcCodec__GsFlood) -> AcrGrpcCodec__GsFlood:
    return acr_grpc_codec__gsflood_with_opened(fl, al_wrap((acr_grpc_codec__gsflood_opened(fl) + 1)))

# Count one peer RST_STREAM; returns nil once resets exceed opened/2 + 100 (CVE-2023-44487 rapid-reset cap).
def acr_grpc_codec__gs_flood_reset(fl: AcrGrpcCodec__GsFlood) -> AcrGrpcCodec__GsFlood | None:
    nr = al_wrap((acr_grpc_codec__gsflood_resets(fl) + 1))
    if (nr > al_wrap(((acr_grpc_codec__gsflood_opened(fl) >> 1) + 100))):
        return None
    else:
        return acr_grpc_codec__gsflood_with_resets(fl, nr)

# Connection-specific header names forbidden in HTTP/2 (RFC 9113 Section 8.2.2).
# local
def acr_grpc_codec__conn_specific_p(k: str) -> bool:
    return (
        al_equal(k, "connection") or
        (
            al_equal(k, "keep-alive") or
            (
                al_equal(k, "proxy-connection") or
                (al_equal(k, "transfer-encoding") or al_equal(k, "upgrade"))
            )
        )
    )

# True when a header value holds only RFC 9110 field-content bytes (HTAB, SP, VCHAR, obs-text; no CTL/DEL).
# local
def acr_grpc_codec__hv_ok_loop(v: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy((
        lambda c:
            ((al_bool((c < 32)) and al_bool((not al_num_eq(c, 9)))) or al_bool(al_num_eq(c, 127)))
    )(al_at(v, i))):
        return None
    else:
        return acr_grpc_codec__hv_ok_loop(v, al_wrap((i + 1)), n)

# True for ASCII SP or HTAB.
# local
def acr_grpc_codec__ws_byte_p(c: int) -> bool:
    return (al_bool(al_num_eq(c, 32)) or al_bool(al_num_eq(c, 9)))

# RFC 9113 Section 8.2.1 field value check: valid field-content bytes only and no leading or trailing SP/HTAB.
# local
def acr_grpc_codec__hv_ok(v: str) -> bool:
    n = al_len(v)
    return (
        (
            al_bool(al_num_eq(n, 0)) or
            al_bool((not (al_truthy(acr_grpc_codec__ws_byte_p(al_at(v, 0))) or
                al_truthy(acr_grpc_codec__ws_byte_p(al_at(v, al_wrap((n - 1))))))))
        )
        if al_truthy(acr_grpc_codec__hv_ok_loop(v, 0, n))
        else None
    )

# True for a lowercase RFC 9110 tchar byte (RFC 9113 Section 8.2.1 regular field-name alphabet).
# local
def acr_grpc_codec__hn_tchar_lower_p(c: int) -> bool:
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

# True when a header name consists strictly of lowercase RFC 9110 tchar bytes.
# local
def acr_grpc_codec__hn_ok_loop(k: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy(acr_grpc_codec__hn_tchar_lower_p(al_at(k, i))):
        return acr_grpc_codec__hn_ok_loop(k, al_wrap((i + 1)), n)
    else:
        return None

# True for a non-empty RFC 9110 token (tchar including A-Z, for :method).
# local
def acr_grpc_codec__pseudo_token_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return al_bool((n > 0))
    elif al_truthy((
        lambda c:
            (True if ((c >= 65) and (c <= 90)) else acr_grpc_codec__hn_tchar_lower_p(c))
    )(al_at(s, i))):
        return acr_grpc_codec__pseudo_token_loop(s, al_wrap((i + 1)), n)
    else:
        return None

# True for an ASCII letter (A-Z or a-z).
# local
def acr_grpc_codec__ascii_alpha_p(c: int) -> bool:
    return ((al_bool((c >= 65)) and al_bool((c <= 90))) or (al_bool((c >= 97)) and al_bool((c <= 122))))

# True for an RFC 3986 Section 3.1 scheme tail: *(ALPHA / DIGIT / "+" / "-" / ".").
# local
def acr_grpc_codec__pseudo_scheme_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy((
        lambda c:
            al_or(
                acr_grpc_codec__ascii_alpha_p(c),
                lambda: (
                    (al_bool((c >= 48)) and al_bool((c <= 57))) or
                    (al_bool(al_num_eq(c, 43)) or (al_bool(al_num_eq(c, 45)) or al_bool(al_num_eq(c, 46))))
                )
            )
    )(al_at(s, i))):
        return acr_grpc_codec__pseudo_scheme_loop(s, al_wrap((i + 1)), n)
    else:
        return None

# True for a valid RFC 3986 :scheme pseudo-header.
# local
def acr_grpc_codec__pseudo_scheme_ok(s: str) -> bool:
    return (
        (
            acr_grpc_codec__pseudo_scheme_loop(s, 1, al_len(s))
            if al_truthy(acr_grpc_codec__ascii_alpha_p(al_at(s, 0)))
            else None
        )
        if (al_len(s) > 0)
        else None
    )

# True for a valid RFC 9113 Section 8.3.1 :authority or host value (non-empty host[:port]).
# local
def acr_grpc_codec__pseudo_authority_ok(a: str) -> bool:
    return (h1x.valid_host_value_p(a) if (al_len(a) > 0) else None)

# True for message-framing/routing headers forbidden in trailers (RFC 9110 Section 6.5.1).
# local
def acr_grpc_codec__gs_forbidden_trailer_p(k: str) -> bool:
    return (al_equal(k, "content-length") or (al_equal(k, "host") or al_equal(k, "te")))

# Parse a non-empty decimal content-length value, or -1 if malformed or overflowing.
# local
def acr_grpc_codec__gs_parse_clen(v: str) -> int:
    if al_num_eq(al_len(v), 0):
        return -1
    else:
        return acr_grpc_codec__parse_digits(v, 0, al_len(v), 0)

# Declared request content-length from validated headers, or -1 when absent.
def acr_grpc_codec__gs_hdr_clen(hs: dict[str, str]) -> int:
    if ("content-length" in hs):
        return acr_grpc_codec__gs_parse_clen(hs.get("content-length"))
    else:
        return -1

# True for a valid RFC 9113 Section 8.3.1 :path (visible non-space ASCII; starts with '/' or '*' for OPTIONS).
# local
def acr_grpc_codec__pseudo_path_ok(method: str, scheme: str, path: str) -> bool:
    n = al_len(path)
    sl = string_downcase(scheme)
    return (
        (
            (
                al_bool((not (al_equal(sl, "http") or al_equal(sl, "https")))) or
                (
                    al_bool(al_num_eq(al_at(path, 0), 47)) or
                    (al_equal(method, "OPTIONS") and al_equal(path, "*"))
                )
            )
            if al_truthy(acr_grpc_codec__path_ok_loop(path, 0, n))
            else None
        )
        if (n > 0)
        else None
    )

# A failed header validation result carrying detail d.
def acr_grpc_codec__make_gsreqhdrs_err(ps: dict[str, str], hs: dict[str, str], d: str) -> AcrGrpcCodec__GsReqHdrs:
    return acr_grpc_codec__make_gsreqhdrs(d, ps, hs)

# Join each field once, in wire order, keeping cookies' distinct HTTP/2 separator.
# local
def acr_grpc_codec__gs_join_hdrs(frags: dict[str, list[str]], ks: list[str], out: dict[str, str]) -> dict[str, str]:
    if (ks is None):
        return out
    else:
        k = head(ks)
        parts = frags.get(k)
        return acr_grpc_codec__gs_join_hdrs(frags, tail(ks), map_put(out, k, bytes_concat(reverse(parts))))

# Validate decoded fields in wire order; hold duplicates as fragments until the entire list is valid.
def acr_grpc_codec__gs_parse_hdrs(pairs: list[tuple[str, str]], trailers_p: bool, seen_reg: bool, r: AcrGrpcCodec__GsReqHdrs, frags: dict[str, list[str]]) -> AcrGrpcCodec__GsReqHdrs:
    if (pairs is None):
        return acr_grpc_codec__gsreqhdrs_with_headers(
            r,
            ({} if al_truthy(trailers_p) else acr_grpc_codec__gs_join_hdrs(frags, map_keys(frags), {}))
        )
    else:
        k = head(head(pairs))
        v = tail(head(pairs))
        ps = acr_grpc_codec__gsreqhdrs_pseudo(r)
        hs = acr_grpc_codec__gsreqhdrs_headers(r)
        if al_num_eq(al_len(k), 0):
            return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, "empty header name")
        elif (not al_truthy(acr_grpc_codec__hv_ok(v))):
            return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, "invalid header value")
        elif al_num_eq(al_at(k, 0), 58):
            if al_truthy(trailers_p):
                return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, "pseudo-header in trailers")
            elif al_truthy(seen_reg):
                return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, "pseudo-header after regular header")
            elif (not (al_equal(k, ":method") or
                al_equal(k, ":scheme") or
                al_equal(k, ":path") or
                al_equal(k, ":authority"))):
                return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, ("unknown pseudo-header " + k))
            elif (k in ps):
                return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, ("duplicate pseudo-header " + k))
            else:
                return acr_grpc_codec__gs_parse_hdrs(tail(pairs), trailers_p, None, acr_grpc_codec__gsreqhdrs_with_pseudo(r, map_put(ps, k, v)), frags)
        elif (not al_truthy(acr_grpc_codec__hn_ok_loop(k, 0, al_len(k)))):
            return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, "invalid header name")
        elif al_truthy(acr_grpc_codec__conn_specific_p(k)):
            return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, ("connection-specific header " + k))
        elif (al_truthy(trailers_p) and al_truthy(acr_grpc_codec__gs_forbidden_trailer_p(k))):
            return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, ("forbidden trailer header " + k))
        elif al_equal(k, "te"):
            if ((not al_equal(v, "trailers")) or ("te" in frags)):
                return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, "te other than single trailers")
            else:
                return acr_grpc_codec__gs_parse_hdrs(tail(pairs), trailers_p, True, r, map_put(frags, k, [v]))
        elif ((not al_truthy(trailers_p)) and al_equal(k, "host")):
            if (("host" in frags) or (not al_truthy(acr_grpc_codec__pseudo_authority_ok(v)))):
                return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, "duplicate or invalid host header")
            else:
                return acr_grpc_codec__gs_parse_hdrs(tail(pairs), trailers_p, True, r, map_put(frags, k, [v]))
        elif ((not al_truthy(trailers_p)) and al_equal(k, "content-length")):
            n = acr_grpc_codec__gs_parse_clen(v)
            prev = al_map_get_or(frags, "content-length", None)
            if (n < 0):
                return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, "invalid content-length")
            elif ((not (prev is None)) and (not al_num_eq(acr_grpc_codec__gs_parse_clen(head(prev)), n))):
                return acr_grpc_codec__make_gsreqhdrs_err(ps, hs, "conflicting content-length")
            else:
                return acr_grpc_codec__gs_parse_hdrs(tail(pairs), trailers_p, True, r, (map_put(frags, k, [v]) if (prev is None) else frags))
        else:
            prev = al_map_get_or(frags, k, None)
            parts = ([v] if (prev is None) else cons(v, cons(("; " if al_equal(k, "cookie") else ", "), prev)))
            return acr_grpc_codec__gs_parse_hdrs(tail(pairs), trailers_p, True, r, (frags if al_truthy(trailers_p) else map_put(frags, k, parts)))

# Check required request pseudo-headers and their syntax after parsing (RFC 9113 Section 8.3.1).
def acr_grpc_codec__gs_req_hdrs(pairs: list[tuple[str, str]]) -> AcrGrpcCodec__GsReqHdrs:
    r = acr_grpc_codec__gs_parse_hdrs(pairs, None, None, acr_grpc_codec__make_gsreqhdrs("", {}, {}), {})
    ps = acr_grpc_codec__gsreqhdrs_pseudo(r)
    hs = acr_grpc_codec__gsreqhdrs_headers(r)
    if (not al_equal(acr_grpc_codec__gsreqhdrs_err(r), "")):
        return r
    elif (not ((":method" in ps) and (":scheme" in ps) and (":path" in ps))):
        return acr_grpc_codec__gsreqhdrs_with_err(r, "missing required pseudo-header")
    else:
        m = ps.get(":method")
        sc = ps.get(":scheme")
        p = ps.get(":path")
        if (not al_truthy(acr_grpc_codec__pseudo_token_loop(m, 0, al_len(m)))):
            return acr_grpc_codec__gsreqhdrs_with_err(r, "invalid :method pseudo-header")
        elif (not al_truthy(acr_grpc_codec__pseudo_scheme_ok(sc))):
            return acr_grpc_codec__gsreqhdrs_with_err(r, "invalid :scheme pseudo-header")
        elif (not al_truthy(acr_grpc_codec__pseudo_path_ok(m, sc, p))):
            return acr_grpc_codec__gsreqhdrs_with_err(r, "invalid :path pseudo-header")
        elif ((":authority" in ps) and
            (not al_truthy(acr_grpc_codec__pseudo_authority_ok(ps.get(":authority"))))):
            return acr_grpc_codec__gsreqhdrs_with_err(r, "invalid :authority pseudo-header")
        elif ((":authority" in ps) and
            ("host" in hs) and
            (not al_equal(string_downcase(ps.get(":authority")), string_downcase(hs.get("host"))))):
            return acr_grpc_codec__gsreqhdrs_with_err(r, "conflicting :authority and host")
        else:
            return r

# Skip a length-prefixed HPACK literal without decoding its string bytes.
# local
def acr_grpc_codec__gs_hpack_skip_str(block: str, pos: int) -> int:
    __xar_m = h2.acr_h2_hpack_int_decode(block, pos, 7)
    if False:
        return -1
    elif False:
        if (size > al_wrap((al_len(block) - start))):
            return -1
        else:
            return al_wrap((start + size))
    else:
        return None

# Locate the end of a literal field; indexed fields and size updates end at the prefix integer.
# local
def acr_grpc_codec__gs_hpack_field_end(block: str, pos: int, prefix: int) -> int:
    __xar_m = h2.acr_h2_hpack_int_decode(block, pos, prefix)
    if False:
        return -1
    elif False:
        if (al_num_eq(prefix, 7) or al_num_eq(prefix, 5)):
            return next
        else:
            val = (acr_grpc_codec__gs_hpack_skip_str(block, next) if al_num_eq(idx, 0) else next)
            if (val < 0):
                return -1
            else:
                return acr_grpc_codec__gs_hpack_skip_str(block, val)
    else:
        return None

# Decode one representation at a time, charging RFC 7541 field sizes and bounding leading dynamic
# table size updates before retaining any pair. On overflow close the connection.
def acr_grpc_codec__gs_hpack_decode(ctx: h2.Hpackctx, block: str, pos: int, size: int, count: int, upds: int, acc: list[tuple[str, str]]) -> h2.Hpackdecoderes:
    if al_num_eq(pos, al_len(block)):
        return h2.hpackok(reverse(acc), ctx)
    else:
        b = al_at(block, pos)
        prefix = (7 if (b >= 128) else (6 if (b >= 64) else (5 if (b >= 32) else 4)))
        next = acr_grpc_codec__gs_hpack_field_end(block, pos, prefix)
        if (next < 0):
            return h2.hpackerr("truncated HPACK representation")
        elif (al_num_eq(prefix, 5) and (count > 0)):
            return h2.hpackerr("HPACK size update after header field")
        elif (al_num_eq(prefix, 5) and (upds >= 32)):
            return h2.hpackerr("too many HPACK dynamic table size updates")
        elif ((not al_num_eq(prefix, 5)) and (count >= 128)):
            return h2.hpackerr("too many decoded header fields")
        else:
            __xar_m = h2.acr_h2_hpack_decode(ctx, al_sub(block, pos, next))
            if False:
                return h2.hpackerr(detail)
            elif False:
                if (fields is None):
                    return acr_grpc_codec__gs_hpack_decode(ctx1, block, next, size, count, al_wrap((upds + 1)), acc)
                else:
                    p = head(fields)
                    total = al_wrap((size + al_wrap((32 + al_wrap((al_len(head(p)) + al_len(tail(p))))))))
                    if (total > 65536):
                        return h2.hpackerr("decoded header list exceeds 64 KiB")
                    else:
                        return acr_grpc_codec__gs_hpack_decode(ctx1, block, next, total, al_wrap((count + 1)), upds, cons(p, acc))
            else:
                return None

# Strip PADDED and PRIORITY fields from a HEADERS payload, failing closed to "" if truncated or over-padded.
def acr_grpc_codec__strip_headers(flags: int, payload: str) -> str:
    n = al_len(payload)
    padded = al_bool((not al_num_eq((flags & 8), 0)))
    prio = al_bool((not al_num_eq((flags & 32), 0)))
    start = al_wrap(((1 if al_truthy(padded) else 0) + (5 if al_truthy(prio) else 0)))
    if (start > n):
        return ""
    else:
        pad = (al_at(payload, 0) if al_truthy(padded) else 0)
        end = al_wrap((n - pad))
        if (end <= start):
            return ""
        else:
            return al_sub(payload, start, end)

# Strip PADDED bytes from a DATA payload, failing closed to "" if empty or over-padded.
def acr_grpc_codec__strip_data(flags: int, payload: str) -> str:
    if al_num_eq((flags & 8), 0):
        return payload
    else:
        n = al_len(payload)
        if (n <= 0):
            return ""
        else:
            end = al_wrap((n - al_at(payload, 0)))
            if (end <= 1):
                return ""
            else:
                return al_sub(payload, 1, end)

# Sum of fragment lengths.
def acr_grpc_codec__chunks_len(xs: list[str], acc: int) -> int:
    if (xs is None):
        return acc
    else:
        return acr_grpc_codec__chunks_len(tail(xs), al_wrap((acc + al_len(head(xs)))))

# Split an HPACK block into HEADERS + CONTINUATION frames no larger than max-frame (clamped >= 1 to guarantee progress).
def acr_grpc_codec__header_frames(sid: int, block: str, off: int, max_frame: int, es: bool, first: bool, acc: list[str]) -> str:
    n = al_len(block)
    pos = (0 if (off < 0) else (n if (off > n) else off))
    mf = (16384 if (max_frame < 1) else max_frame)
    take = acr_grpc_codec__imin(al_wrap((n - pos)), mf)
    last = al_bool((al_wrap((pos + take)) >= n))
    flags = ((1 if (al_truthy(first) and al_truthy(es)) else 0) | (4 if al_truthy(last) else 0))
    frame = h2.acr_h2_encode_frame(
        (1 if al_truthy(first) else 9),
        flags,
        sid,
        al_sub(block, pos, al_wrap((pos + take)))
    )
    acc1 = cons(frame, acc)
    if al_truthy(last):
        return bytes_concat(reverse(acc1))
    else:
        return acr_grpc_codec__header_frames(sid, block, al_wrap((pos + take)), mf, es, None, acc1)

# Trailer pairs carrying grpc-status, an optional percent-encoded grpc-message, and validated custom
# metadata (the same rules as client metadata).
def acr_grpc_codec__status_pairs(status: int, message: str, md: dict[str, str]) -> list[tuple[str, str]]:
    base = (
        [cons("grpc-status", str(status))]
        if al_num_eq(al_len(message), 0)
        else [cons("grpc-status", str(status)), cons("grpc-message", acr_grpc_codec__grpc_pct_encode(message))]
    )
    return append(base, acr_grpc_codec__md_to_wire(md, map_keys(md), None))

# Initial response header pairs for a gRPC response.
def acr_grpc_codec__resp_pairs() -> list[tuple[str, str]]:
    return [
        cons(":status", "200"),
        cons("content-type", "application/grpc"),
        cons("grpc-accept-encoding", "identity")
    ]

# Request headers for a call: gRPC content-type, te: trailers, optional grpc-timeout, user agent,
# and validated custom metadata.
def acr_grpc_codec__call_headers(md: dict[str, str], timeout_ms: int) -> dict[str, str]:
    base = {"content-type": "application/grpc", "te": "trailers", "user-agent": "alien-grpc/1.0"}
    b1 = (
        map_put(base, "grpc-timeout", acr_grpc_codec__grpc_format_timeout(timeout_ms))
        if (timeout_ms > 0)
        else base
    )
    return acr_grpc_codec__pairs_to_map(acr_grpc_codec__md_to_wire(md, map_keys(md), None), b1)

# Parse a grpc-status value: a decimal code, or -1 when malformed.
def acr_grpc_codec__parse_status(s: str) -> int:
    if (al_num_eq(al_len(s), 0) or (al_len(s) > 2)):
        return -1
    else:
        v = acr_grpc_codec__parse_digits(s, 0, al_len(s), 0)
        if (v > 16):
            return -1
        else:
            return v

# Check every byte of a request :path from i (visible non-space ASCII only, preventing header injection).
# local
def acr_grpc_codec__path_ok_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy((lambda c: (al_bool((c >= 33)) and al_bool((c <= 126))))(al_at(s, i))):
        return acr_grpc_codec__path_ok_loop(s, al_wrap((i + 1)), n)
    else:
        return None

# True for a non-empty HTTP/2 :path beginning with '/' and holding only visible ASCII bytes.
def acr_grpc_codec__grpc_path_ok(path: str) -> bool:
    return (
        (acr_grpc_codec__path_ok_loop(path, 0, al_len(path)) if al_num_eq(al_at(path, 0), 47) else None)
        if (al_len(path) > 0)
        else None
    )

# Summary of one validated RFC 9113 SETTINGS frame applied in O(K + M) instead of O(K * M).
@dataclass(frozen=True)
class AcrGrpcCodec__GrpcSettings:
    err: int
    has_ht: bool
    ht: int
    min_ht: int
    iw: int
    mf: int
    ms: int

# Return t iff SETTINGS payload p[off..n) contains any SETTINGS_INITIAL_WINDOW_SIZE (id 4) entry.
def acr_grpc_codec__grpc_settings_has_iws_p(p: str, off: int, n: int) -> bool:
    if (off >= n):
        return None
    elif al_num_eq(acr_grpc_codec__rd_u16(p, off), 4):
        return True
    else:
        return acr_grpc_codec__grpc_settings_has_iws_p(p, al_wrap((off + 6)), n)

# Single-pass RFC 9113 Section 6.5.2/6.5.3 SETTINGS validator checking in-order window overflow
# against max-win and tracking min HEADER_TABLE_SIZE so callers adjust streams and HPACK once.
# local
def acr_grpc_codec__parse_settings_go(p: str, off: int, n: int, old_iw: int, max_win: int, from_server: bool, has_ht: bool, ht: int, min_ht: int, iw: int, mf: int, ms: int) -> AcrGrpcCodec__GrpcSettings:
    if (off >= n):
        return acr_grpc_codec__make_grpcsettings(0, has_ht, ht, min_ht, iw, mf, ms)
    else:
        id = acr_grpc_codec__rd_u16(p, off)
        v = acr_grpc_codec__rd_u32(p, al_wrap((off + 2)))
        next = al_wrap((off + 6))
        if al_num_eq(id, 1):
            return acr_grpc_codec__parse_settings_go(p, next, n, old_iw, max_win, from_server, True, v, (acr_grpc_codec__imin(min_ht, v) if al_truthy(has_ht) else v), iw, mf, ms)
        elif al_num_eq(id, 2):
            if al_truthy((al_bool((not al_num_eq(v, 0))) if al_truthy(from_server) else al_bool((v > 1)))):
                return acr_grpc_codec__make_grpcsettings(1, None, 0, 0, iw, mf, ms)
            else:
                return acr_grpc_codec__parse_settings_go(p, next, n, old_iw, max_win, from_server, has_ht, ht, min_ht, iw, mf, ms)
        elif al_num_eq(id, 3):
            return acr_grpc_codec__parse_settings_go(p, next, n, old_iw, max_win, from_server, has_ht, ht, min_ht, iw, mf, v)
        elif al_num_eq(id, 4):
            if ((v > 2147483647) or (al_wrap((max_win + al_wrap((v - old_iw)))) > 2147483647)):
                return acr_grpc_codec__make_grpcsettings(3, None, 0, 0, iw, mf, ms)
            else:
                return acr_grpc_codec__parse_settings_go(p, next, n, old_iw, max_win, from_server, has_ht, ht, min_ht, v, mf, ms)
        elif al_num_eq(id, 5):
            if ((v < 16384) or (v > 16777215)):
                return acr_grpc_codec__make_grpcsettings(1, None, 0, 0, iw, mf, ms)
            else:
                return acr_grpc_codec__parse_settings_go(p, next, n, old_iw, max_win, from_server, has_ht, ht, min_ht, iw, v, ms)
        else:
            return acr_grpc_codec__parse_settings_go(p, next, n, old_iw, max_win, from_server, has_ht, ht, min_ht, iw, mf, ms)

# Validate SETTINGS payload p in O(K), checking intermediate INITIAL_WINDOW_SIZE overflow against max-win.
def acr_grpc_codec__grpc_parse_settings(p: str, old_iw: int, max_win: int, old_mf: int, old_ms: int, from_server: bool) -> AcrGrpcCodec__GrpcSettings:
    return acr_grpc_codec__parse_settings_go(p, 0, al_len(p), old_iw, max_win, from_server, None, 0, 0, old_iw, old_mf, old_ms)

