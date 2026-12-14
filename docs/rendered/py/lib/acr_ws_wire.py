# [Alien pure view (python) | 52 fns, 0 structs | 2 effectful]
from __future__ import annotations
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_ws_wire

# export: u16-be-at, u32-be-at, acr-ws-sha1, acr-ws-base64-encode, acr-ws-accept-key, ws-valid-client-key-p, bytes-ct-eq, acr-ws-rand-bytes, trim-ows, wire-atom-p, header-has-token-ci, head-framing-ok-p, parse-headers-loop, ws-xor-mask-chunks, ws-unmask, encode-ws-frame, ws-valid-utf8-p, encode-close-payload, ws-valid-opcode-p, ws-valid-close-code-p, ws-fast-plen

# Encode an unsigned 32-bit word as 4 big-endian bytes.
# local
def acr_ws_wire__bytes_u32_be(v: int) -> str:
    return (bytes_byte(((v >> 24) & 255)) + bytes_byte(((v >> 16) & 255)) + bytes_byte(((v >> 8) & 255)) + bytes_byte((v & 255)))

# Encode an unsigned 16-bit word as 2 big-endian bytes.
# local
def acr_ws_wire__bytes_u16_be(v: int) -> str:
    return (bytes_byte(((v >> 8) & 255)) + bytes_byte((v & 255)))

# Read an unsigned 16-bit big-endian integer from s at byte offset i.
def acr_ws_wire__u16_be_at(s: str, i: int) -> int:
    return (al_wrap((al_at(s, i) << 8)) | al_at(s, al_wrap((i + 1))))

# Read an unsigned 32-bit big-endian integer from s at byte offset i.
def acr_ws_wire__u32_be_at(s: str, i: int) -> int:
    return (al_wrap((acr_ws_wire__u16_be_at(s, i) << 16)) | acr_ws_wire__u16_be_at(s, al_wrap((i + 2))))

# Compute the raw 20-byte SHA-1 digest of msg for RFC 6455 Sec-WebSocket-Accept.
def acr_ws_wire__acr_ws_sha1(msg: str) -> str:
    return bytes_sha1(msg)

# Map a 6-bit index 0..63 to its RFC 4648 standard Base64 character byte.
# local
def acr_ws_wire__b64_char_byte(idx: int) -> str:
    return bytes_byte((al_wrap((65 + idx)) if (idx < 26) else (al_wrap((71 + idx)) if (idx < 52) else (al_wrap((idx - 4)) if (idx < 62) else (43 if al_num_eq(idx, 62) else 47)))))

# Encode 3-byte triplets from data[i..n) into reversed 4-char chunks.
# local
def acr_ws_wire__b64_enc_loop(data: str, i: int, n: int, acc: list[str]) -> str:
    rem = al_wrap((n - i))
    if (rem <= 0):
        return bytes_concat(reverse(acc))
    elif (rem >= 3):
        b0 = al_at(data, i)
        b1 = al_at(data, al_wrap((i + 1)))
        b2 = al_at(data, al_wrap((i + 2)))
        c0 = acr_ws_wire__b64_char_byte((b0 >> 2))
        c1 = acr_ws_wire__b64_char_byte((al_wrap(((b0 & 3) << 4)) | (b1 >> 4)))
        c2 = acr_ws_wire__b64_char_byte((al_wrap(((b1 & 15) << 2)) | (b2 >> 6)))
        c3 = acr_ws_wire__b64_char_byte((b2 & 63))
        return acr_ws_wire__b64_enc_loop(data, al_wrap((i + 3)), n, cons((c0 + c1 + c2 + c3), acc))
    elif al_num_eq(rem, 2):
        b0 = al_at(data, i)
        b1 = al_at(data, al_wrap((i + 1)))
        c0 = acr_ws_wire__b64_char_byte((b0 >> 2))
        c1 = acr_ws_wire__b64_char_byte((al_wrap(((b0 & 3) << 4)) | (b1 >> 4)))
        c2 = acr_ws_wire__b64_char_byte(al_wrap(((b1 & 15) << 2)))
        return bytes_concat(reverse(cons((c0 + c1 + c2 + "="), acc)))
    else:
        b0 = al_at(data, i)
        c0 = acr_ws_wire__b64_char_byte((b0 >> 2))
        c1 = acr_ws_wire__b64_char_byte(al_wrap(((b0 & 3) << 4)))
        return bytes_concat(reverse(cons((c0 + c1 + "=="), acc)))

# Encode raw byte string data using standard RFC 4648 Base64 with '=' padding.
def acr_ws_wire__acr_ws_base64_encode(data: str) -> str:
    return acr_ws_wire__b64_enc_loop(data, 0, al_len(data), None)

# Compute RFC 6455 Sec-WebSocket-Accept = Base64(SHA-1(key + GUID)).
def acr_ws_wire__acr_ws_accept_key(client_key: str) -> str:
    return acr_ws_wire__acr_ws_base64_encode(acr_ws_wire__acr_ws_sha1((client_key + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11")))

# Return t if c is a valid RFC 4648 Base64 data character (A-Z, a-z, 0-9, +, /).
# local
def acr_ws_wire__b64_data_char_p(c: int) -> bool:
    return (
        (al_bool((c >= 65)) and al_bool((c <= 90))) or
        (
            (al_bool((c >= 97)) and al_bool((c <= 122))) or
            (
                (al_bool((c >= 48)) and al_bool((c <= 57))) or
                (al_bool(al_num_eq(c, 43)) or al_bool(al_num_eq(c, 47)))
            )
        )
    )

# Validate that s[i..end) contains only Base64 data characters.
# local
def acr_ws_wire__b64_chars_ok_loop(s: str, i: int, end: int) -> bool:
    if (i >= end):
        return True
    elif al_truthy(acr_ws_wire__b64_data_char_p(al_at(s, i))):
        return acr_ws_wire__b64_chars_ok_loop(s, al_wrap((i + 1)), end)
    else:
        return None

# Return t if c is a valid final Base64 character for 16 bytes (zero low 4 pad bits: A, Q, g, w).
# local
def acr_ws_wire__b64_pad4_char_p(c: int) -> bool:
    return (
        al_bool(al_num_eq(c, 65)) or
        (al_bool(al_num_eq(c, 81)) or (al_bool(al_num_eq(c, 103)) or al_bool(al_num_eq(c, 119))))
    )

# Validate an RFC 6455 Sec-WebSocket-Key: canonical Base64 of 16 bytes (24 chars ending in "[AQgw]==").
def acr_ws_wire__ws_valid_client_key_p(key: str) -> bool:
    return (
        (
            (
                (
                    acr_ws_wire__b64_chars_ok_loop(key, 0, 21)
                    if al_truthy(acr_ws_wire__b64_pad4_char_p(al_at(key, 21)))
                    else None
                )
                if al_num_eq(al_at(key, 23), 61)
                else None
            )
            if al_num_eq(al_at(key, 22), 61)
            else None
        )
        if al_num_eq(al_len(key), 24)
        else None
    )

# Constant-time byte-string equality check for Sec-WebSocket-Accept verification.
def acr_ws_wire__bytes_ct_eq_loop(a: str, b: str, i: int, n: int, diff: int) -> bool:
    if (i >= n):
        return al_bool(al_num_eq(diff, 0))
    else:
        return acr_ws_wire__bytes_ct_eq_loop(a, b, al_wrap((i + 1)), n, (diff | (al_at(a, i) ^ al_at(b, i))))

# Constant-time equality comparison for two byte strings.
def acr_ws_wire__bytes_ct_eq(a: str, b: str) -> bool:
    na = al_len(a)
    nb = al_len(b)
    if (not al_num_eq(na, nb)):
        return None
    else:
        return acr_ws_wire__bytes_ct_eq_loop(a, b, 0, na, 0)

# Accumulate rem OS CSPRNG bytes in chunks of at most 256 (the sys-random-bytes limit); fails closed on error.
# local
# !caps: !fs-ro
def acr_ws_wire__rand_bytes_loop(rem: int, acc: list[str]) -> str:
    if (rem <= 0):
        return bytes_concat(reverse(acc))
    else:
        k = (256 if (rem > 256) else rem)
        return acr_ws_wire__rand_bytes_loop(al_wrap((rem - k)), cons(sys_random_bytes(k), acc))

# Generate n cryptographic random bytes from the OS CSPRNG (0 <= n <= 1048576).
# !caps: !fs-ro
def acr_ws_wire__acr_ws_rand_bytes(n: int) -> str:
    if (n <= 0):
        return ""
    elif (n > 1048576):
        raise RuntimeError("acr_ws: acr-ws-rand-bytes n exceeds maximum")
    else:
        return acr_ws_wire__rand_bytes_loop(n, None)

# Return t if byte b is HTTP optional whitespace (SP or HTAB).
# local
def acr_ws_wire__ows_byte_p(b: int) -> bool:
    return (al_bool(al_num_eq(b, 32)) or al_bool(al_num_eq(b, 9)))

# Advance index past leading HTTP optional whitespace.
# local
def acr_ws_wire__trim_left(s: str, i: int, n: int) -> int:
    if ((i >= n) or (not al_truthy(acr_ws_wire__ows_byte_p(al_at(s, i))))):
        return i
    else:
        return acr_ws_wire__trim_left(s, al_wrap((i + 1)), n)

# Retreat index past trailing HTTP optional whitespace.
# local
def acr_ws_wire__trim_right(s: str, lo: int, hi: int) -> int:
    if ((hi <= lo) or (not al_truthy(acr_ws_wire__ows_byte_p(al_at(s, al_wrap((hi - 1))))))):
        return hi
    else:
        return acr_ws_wire__trim_right(s, lo, al_wrap((hi - 1)))

# Trim leading and trailing HTTP optional whitespace from s.
def acr_ws_wire__trim_ows(s: str) -> str:
    n = al_len(s)
    lo = acr_ws_wire__trim_left(s, 0, n)
    hi = acr_ws_wire__trim_right(s, lo, n)
    if (al_num_eq(lo, 0) and al_num_eq(hi, n)):
        return s
    else:
        return al_sub(s, lo, hi)

# Return t if byte b is an uppercase ASCII letter.
# local
def acr_ws_wire__ascii_upper_p(b: int) -> bool:
    return (al_bool((b >= 65)) and al_bool((b <= 90)))

# Convert ASCII uppercase letters in s[i..n) to lowercase.
# local
def acr_ws_wire__ascii_lower_loop(s: str, i: int, n: int, acc: list[str]) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        b = al_at(s, i)
        return acr_ws_wire__ascii_lower_loop(s, al_wrap((i + 1)), n, cons(bytes_byte((al_wrap((b + 32)) if al_truthy(acr_ws_wire__ascii_upper_p(b)) else b)), acc))

# Convert s to ASCII lowercase.
# local
def acr_ws_wire__ascii_lower(s: str) -> str:
    return acr_ws_wire__ascii_lower_loop(s, 0, al_len(s), None)

# Return t if s contains no SP, HTAB, CTL, or DEL bytes (safe in request-target / Host).
# local
def acr_ws_wire__wire_atom_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy((lambda b: (al_bool((b <= 32)) or al_bool(al_num_eq(b, 127))))(al_at(s, i))):
        return None
    else:
        return acr_ws_wire__wire_atom_loop(s, al_wrap((i + 1)), n)

# Validate that s is non-empty and contains no whitespace or control bytes.
def acr_ws_wire__wire_atom_p(s: str) -> bool:
    return (acr_ws_wire__wire_atom_loop(s, 0, al_len(s)) if (al_len(s) > 0) else None)

# Check whether comma-separated token list val contains token needle-lc (case-insensitive).
# local
def acr_ws_wire__has_token_ci_loop(s: str, pos: int, n: int, needle_lc: str) -> bool:
    if (pos >= n):
        return None
    else:
        comma = bytes_find_byte(s, pos, 44)
        end = (n if (comma < 0) else comma)
        tok = acr_ws_wire__ascii_lower(acr_ws_wire__trim_ows(al_sub(s, pos, end)))
        if al_equal(tok, needle_lc):
            return True
        elif (comma < 0):
            return None
        else:
            return acr_ws_wire__has_token_ci_loop(s, al_wrap((comma + 1)), n, needle_lc)

# Return t if comma-separated header value val contains token needle-lc.
def acr_ws_wire__header_has_token_ci(val: str, needle_lc: str) -> bool:
    return acr_ws_wire__has_token_ci_loop(val, 0, al_len(val), needle_lc)

# Return t if byte b is a control byte other than HTAB.
# local
def acr_ws_wire__ctl_byte_p(b: int) -> bool:
    return ((al_bool((b < 32)) and al_bool((not al_num_eq(b, 9)))) or al_bool(al_num_eq(b, 127)))

# Return t if s[i..n) contains no control bytes other than HTAB.
# local
def acr_ws_wire__no_ctl_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy(acr_ws_wire__ctl_byte_p(al_at(s, i))):
        return None
    else:
        return acr_ws_wire__no_ctl_loop(s, al_wrap((i + 1)), n)

# Return t if every LF in s from pos onward is preceded by CR.
# local
def acr_ws_wire__lf_paired_loop(s: str, pos: int) -> bool:
    i = bytes_find_byte(s, pos, 10)
    if (i < 0):
        return True
    elif (al_num_eq(i, 0) or (not al_num_eq(al_at(s, al_wrap((i - 1))), 13))):
        return None
    else:
        return acr_ws_wire__lf_paired_loop(s, al_wrap((i + 1)))

# Return t if every CR in s[pos..n) is followed by LF.
# local
def acr_ws_wire__cr_paired_loop(s: str, pos: int, n: int) -> bool:
    i = bytes_find_byte(s, pos, 13)
    if (i < 0):
        return True
    elif ((al_wrap((i + 1)) >= n) or (not al_num_eq(al_at(s, al_wrap((i + 1))), 10))):
        return None
    else:
        return acr_ws_wire__cr_paired_loop(s, al_wrap((i + 1)), n)

# Return t if an HTTP Upgrade header block has no NUL byte and no bare CR or bare LF.
def acr_ws_wire__head_framing_ok_p(blk: str) -> bool:
    return (
        (
            acr_ws_wire__lf_paired_loop(blk, 0)
            if al_truthy(acr_ws_wire__cr_paired_loop(blk, 0, al_len(blk)))
            else None
        )
        if (bytes_find_byte(blk, 0, 0) < 0)
        else None
    )

# Validate the field-name token directly in the source. No whitespace is allowed before the colon.
# local
def acr_ws_wire__header_name_loop(s: str, i: int, end: int) -> bool:
    if al_num_eq(i, end):
        return True
    else:
        b = al_at(s, i)
        return (
            acr_ws_wire__header_name_loop(s, al_wrap((i + 1)), end)
            if al_truthy((
                True
                if ((b >= 48) and (b <= 57))
                else al_or(
                    acr_ws_wire__ascii_upper_p(b),
                    lambda: (
                        (al_bool((b >= 97)) and al_bool((b <= 122))) or
                        (
                            al_bool(al_num_eq(b, 33)) or
                            (
                                (al_bool((b >= 35)) and al_bool((b <= 39))) or
                                (
                                    al_bool(al_num_eq(b, 42)) or
                                    (
                                        al_bool(al_num_eq(b, 43)) or
                                        (
                                            al_bool(al_num_eq(b, 45)) or
                                            (
                                                al_bool(al_num_eq(b, 46)) or
                                                (
                                                    al_bool(al_num_eq(b, 94)) or
                                                    (
                                                        al_bool(al_num_eq(b, 95)) or
                                                        (al_bool(al_num_eq(b, 96)) or (al_bool(al_num_eq(b, 124)) or al_bool(al_num_eq(b, 126))))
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
            ))
            else None
        )

# Join collected per-header value fragments in wire order into acc in O(N) total time.
# local
def acr_ws_wire__join_header_frags(frags: dict[str, list[str]], ks: list[str], acc: dict[str, str]) -> dict[str, str]:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        vals = frags.get(k)
        joined = (head(vals) if (tail(vals) is None) else string_join(reverse(vals), ", "))
        v1 = ((acc.get(k) + ", " + joined) if (k in acc) else joined)
        return acr_ws_wire__join_header_frags(frags, tail(ks), map_put(acc, k, v1))

# Scan header lines within raw[pos..n) into reversed per-key value lists without crossing bound n.
# local
def acr_ws_wire__parse_headers_frags(raw: str, pos: int, n: int, frags: dict[str, list[str]]) -> dict[str, list[str]] | None:
    if (pos >= n):
        return frags
    else:
        crlf0 = string_find(raw, "\r\n", pos)
        has_crlf = (al_bool((crlf0 >= 0)) and al_bool((crlf0 < n)))
        eol = (crlf0 if al_truthy(has_crlf) else n)
        next_pos = (al_wrap((crlf0 + 2)) if al_truthy(has_crlf) else n)
        colon = bytes_find_byte_in(raw, pos, eol, 58)
        if ((colon <= pos) or
            (colon >= eol) or
            (not al_truthy(acr_ws_wire__header_name_loop(raw, pos, colon))) or
            (not al_truthy(acr_ws_wire__no_ctl_loop(raw, al_wrap((colon + 1)), eol)))):
            return None
        else:
            k = acr_ws_wire__ascii_lower(al_sub(raw, pos, colon))
            v = acr_ws_wire__trim_ows(al_sub(raw, al_wrap((colon + 1)), eol))
            prev = (frags.get(k) if (k in frags) else None)
            return acr_ws_wire__parse_headers_frags(raw, next_pos, n, map_put(frags, k, cons(v, prev)))

# Parse HTTP header lines from raw[pos..n) into a lowercase-keyed map (joining duplicates with ", ").
# Reject obs-fold, invalid field names, and control bytes in values without reading past n.
def acr_ws_wire__parse_headers_loop(raw: str, pos: int, n: int, acc: dict[str, str]) -> dict[str, str] | None:
    lim = (lambda rlen: (n if (n < rlen) else rlen))(al_len(raw))
    frags = acr_ws_wire__parse_headers_frags(raw, pos, lim, {})
    if (frags is None):
        return None
    else:
        return acr_ws_wire__join_header_frags(frags, map_keys(frags), acc)

# Prepend the last few non-word-aligned payload bytes (payload byte i at data[base + i]) in wire order.
# local
def acr_ws_wire__xor_mask_tail(data: str, base: int, end: int, stop: int, mask_u32: int, acc: list[str]) -> list[str]:
    if al_num_eq(end, stop):
        return acc
    else:
        i = al_wrap((end - 1))
        k = ((mask_u32 >> (al_wrap(((i & 3) << 3)) & 63)) & 255)
        return acr_ws_wire__xor_mask_tail(data, base, i, stop, mask_u32, cons(bytes_byte((al_at(data, al_wrap((base + i))) ^ k)), acc))

# XOR eight payload bytes per iteration using two fixnum-safe words, prepending the chunks in wire order
# without a reversal; returns the chunk list.
# local
def acr_ws_wire__xor_mask_words(data: str, base: int, end: int, mask_u32: int, acc: list[str]) -> list[str]:
    if al_num_eq(end, 0):
        return acc
    else:
        i = al_wrap((end - 8))
        lo = bytes_u32((bytes_u32_at(data, al_wrap((base + i))) ^ mask_u32))
        hi = bytes_u32((bytes_u32_at(data, al_wrap((base + al_wrap((i + 4))))) ^ mask_u32))
        return acr_ws_wire__xor_mask_words(data, base, i, mask_u32, cons(lo, cons(hi, acc)))

# RFC 6455 XOR masking/unmasking of the n bytes data[base..base+n) with a 4-byte key, as a wire-order chunk
# list (masking is relative to the payload start, so base only selects where the payload lies).
def acr_ws_wire__ws_xor_mask_chunks(data: str, base: int, n: int, mask_u32: int) -> list[str]:
    dlen = al_len(data)
    if ((n <= 0) or (base < 0) or (base > dlen) or (n > al_wrap((dlen - base)))):
        return None
    else:
        aligned = (n & -8)
        return acr_ws_wire__xor_mask_words(data, base, aligned, mask_u32, acr_ws_wire__xor_mask_tail(data, base, n, aligned, mask_u32, None))

# Unmask the payload directly from its enclosing buffer, with the key at mask-off.
def acr_ws_wire__ws_unmask(buf: str, base: int, n: int, mask_off: int) -> str:
    blen = al_len(buf)
    if ((n <= 0) or
        (base < 0) or
        (base > blen) or
        (n > al_wrap((blen - base))) or
        (mask_off < 0) or
        (mask_off > al_wrap((blen - 4)))):
        return ""
    else:
        return bytes_concat(acr_ws_wire__ws_xor_mask_chunks(buf, base, n, bytes_u32_at(buf, mask_off)))

# Encode the RFC 6455 payload-length field (7-bit, 16-bit or 64-bit form) with the mask bit mbit.
# local
def acr_ws_wire__ws_len_hdr(plen: int, mbit: int) -> str:
    if (plen <= 125):
        return bytes_byte((mbit | plen))
    elif (plen <= 65535):
        return (bytes_byte((mbit | 126)) + acr_ws_wire__bytes_u16_be(plen))
    else:
        return (bytes_byte((mbit | 127)) + acr_ws_wire__bytes_u32_be((plen >> 32)) + acr_ws_wire__bytes_u32_be((plen & 4294967295)))

# Encode one complete RFC 6455 frame (masked with 4-byte mask4 iff masked-p is true); a masked frame is
# assembled in one concatenation of the header and the masked payload chunks.
def acr_ws_wire__encode_ws_frame(opcode: int, fin: bool, masked_p: bool, mask4: str, payload: str) -> str:
    b0 = ((128 if al_truthy(fin) else 0) | (opcode & 15))
    plen = al_len(payload)
    if al_truthy(masked_p):
        m4 = (mask4 if al_num_eq(al_len(mask4), 4) else (al_sub(mask4, 0, 4) if (al_len(mask4) > 4) else bytes_u32(0)))
        return bytes_concat(
            cons(
                bytes_byte(b0),
                cons(
                    acr_ws_wire__ws_len_hdr(plen, 128),
                    cons(m4, acr_ws_wire__ws_xor_mask_chunks(payload, 0, plen, bytes_u32_at(m4, 0)))
                )
            )
        )
    else:
        return (bytes_byte(b0) + acr_ws_wire__ws_len_hdr(plen, 0) + payload)

# Return t if byte b is a valid RFC 3629 UTF-8 continuation byte (0x80..0xBF).
# local
def acr_ws_wire__utf8_cont_p(b: int) -> bool:
    return (al_bool((b >= 128)) and al_bool((b <= 191)))

# Strictly validate s[i..n) as RFC 3629 UTF-8 (rejects invalid leads, truncations, overlongs, surrogates, >U+10FFFF).
# local
def acr_ws_wire__ws_valid_utf8_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif ((al_wrap((n - i)) >= 4) and al_num_eq((bytes_u32_at(s, i) & 2155905152), 0)):
        return acr_ws_wire__ws_valid_utf8_loop(s, al_wrap((i + 4)), n)
    else:
        b0 = al_at(s, i)
        if (b0 <= 127):
            return acr_ws_wire__ws_valid_utf8_loop(s, al_wrap((i + 1)), n)
        elif ((b0 >= 194) and (b0 <= 223)):
            if ((al_wrap((i + 1)) < n) and al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, al_wrap((i + 1)))))):
                return acr_ws_wire__ws_valid_utf8_loop(s, al_wrap((i + 2)), n)
            else:
                return None
        elif al_num_eq(b0, 224):
            if ((al_wrap((i + 2)) < n) and
                al_truthy((lambda b1: (al_bool((b1 >= 160)) and al_bool((b1 <= 191))))(al_at(s, al_wrap((i + 1))))) and
                al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, al_wrap((i + 2)))))):
                return acr_ws_wire__ws_valid_utf8_loop(s, al_wrap((i + 3)), n)
            else:
                return None
        elif (((b0 >= 225) and (b0 <= 236)) or ((b0 >= 238) and (b0 <= 239))):
            if ((al_wrap((i + 2)) < n) and
                al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, al_wrap((i + 1))))) and
                al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, al_wrap((i + 2)))))):
                return acr_ws_wire__ws_valid_utf8_loop(s, al_wrap((i + 3)), n)
            else:
                return None
        elif al_num_eq(b0, 237):
            if ((al_wrap((i + 2)) < n) and
                al_truthy((lambda b1: (al_bool((b1 >= 128)) and al_bool((b1 <= 159))))(al_at(s, al_wrap((i + 1))))) and
                al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, al_wrap((i + 2)))))):
                return acr_ws_wire__ws_valid_utf8_loop(s, al_wrap((i + 3)), n)
            else:
                return None
        elif al_num_eq(b0, 240):
            if ((al_wrap((i + 3)) < n) and
                al_truthy((lambda b1: (al_bool((b1 >= 144)) and al_bool((b1 <= 191))))(al_at(s, al_wrap((i + 1))))) and
                al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, al_wrap((i + 2))))) and
                al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, al_wrap((i + 3)))))):
                return acr_ws_wire__ws_valid_utf8_loop(s, al_wrap((i + 4)), n)
            else:
                return None
        elif ((b0 >= 241) and (b0 <= 243)):
            if ((al_wrap((i + 3)) < n) and
                al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, al_wrap((i + 1))))) and
                al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, al_wrap((i + 2))))) and
                al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, al_wrap((i + 3)))))):
                return acr_ws_wire__ws_valid_utf8_loop(s, al_wrap((i + 4)), n)
            else:
                return None
        elif al_num_eq(b0, 244):
            if ((al_wrap((i + 3)) < n) and
                al_truthy((lambda b1: (al_bool((b1 >= 128)) and al_bool((b1 <= 143))))(al_at(s, al_wrap((i + 1))))) and
                al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, al_wrap((i + 2))))) and
                al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, al_wrap((i + 3)))))):
                return acr_ws_wire__ws_valid_utf8_loop(s, al_wrap((i + 4)), n)
            else:
                return None
        else:
            return None

# Return t iff byte string s is valid RFC 3629 UTF-8.
def acr_ws_wire__ws_valid_utf8_p(s: str) -> bool:
    return acr_ws_wire__ws_valid_utf8_loop(s, 0, al_len(s))

# Retreat cut index past any trailing UTF-8 continuation bytes so s[0..cut) stays valid UTF-8.
# local
def acr_ws_wire__utf8_truncate_loop(s: str, cut: int) -> int:
    if (cut <= 0):
        return 0
    elif al_truthy(acr_ws_wire__utf8_cont_p(al_at(s, cut))):
        return acr_ws_wire__utf8_truncate_loop(s, al_wrap((cut - 1)))
    else:
        return cut

# Truncate valid UTF-8 string s to at most max-bytes on a UTF-8 code-point boundary.
# local
def acr_ws_wire__utf8_truncate(s: str, max_bytes: int) -> str:
    if (al_len(s) <= max_bytes):
        return s
    else:
        return al_sub(s, 0, acr_ws_wire__utf8_truncate_loop(s, max_bytes))

# Encode a Close frame payload (2-byte big-endian code + UTF-8 reason truncated safely to <= 123 bytes).
def acr_ws_wire__encode_close_payload(code: int, reason: str) -> str:
    if (code <= 0):
        return ""
    else:
        return (acr_ws_wire__bytes_u16_be(code) + acr_ws_wire__utf8_truncate(reason, 123))

# Return t iff opcode is a valid RFC 6455 opcode (0, 1, 2, 8, 9, 10).
def acr_ws_wire__ws_valid_opcode_p(op: int) -> bool:
    return (
        al_bool(al_num_eq(op, 0)) or
        (
            al_bool(al_num_eq(op, 1)) or
            (
                al_bool(al_num_eq(op, 2)) or
                (al_bool(al_num_eq(op, 8)) or (al_bool(al_num_eq(op, 9)) or al_bool(al_num_eq(op, 10))))
            )
        )
    )

# Return t iff code is a legal RFC 6455 Section 7.4.1/7.4.2 on-the-wire close status code under the IANA
# WebSocket Close Code registry: 1000-1003, 1007-1014 (assigned), and 3000-4999 (registered/private use).
# Rejects 0-999, 1004-1006 and 1015 (reserved, MUST NOT appear on the wire), unassigned 1016-2999, and 5000+.
def acr_ws_wire__ws_valid_close_code_p(code: int) -> bool:
    return (
        (al_bool((code >= 1000)) and al_bool((code <= 1003))) or
        (
            (al_bool((code >= 1007)) and al_bool((code <= 1014))) or
            (al_bool((code >= 3000)) and al_bool((code <= 4999)))
        )
    )

# Payload length of a frame whose header starts buf when it passes every check read-one-frame applies (the
# 7/16/64-bit forms, minimal encoding, 64-bit MSB clear, max-frame-bytes), else -1; ext is the extended-length
# byte count (0, 2 or 8) and buf holds at least 2 + ext bytes.
def acr_ws_wire__ws_fast_plen(buf: str, len7: int, ext: int, max_frame_bytes: int) -> int:
    if (max_frame_bytes < 0):
        return -1
    elif al_num_eq(ext, 0):
        if ((len7 < 0) or (len7 > max_frame_bytes)):
            return -1
        else:
            return len7
    elif al_num_eq(ext, 2):
        if (al_len(buf) < 4):
            return -1
        else:
            plen = acr_ws_wire__u16_be_at(buf, 2)
            if ((plen < 126) or (plen > max_frame_bytes)):
                return -1
            else:
                return plen
    elif al_num_eq(ext, 8):
        if (al_len(buf) < 10):
            return -1
        else:
            hi = acr_ws_wire__u32_be_at(buf, 2)
            lo = acr_ws_wire__u32_be_at(buf, 6)
            max_hi = (max_frame_bytes >> 32)
            max_lo = (max_frame_bytes & 4294967295)
            if ((not al_num_eq((hi & 2147483648), 0)) or
                (al_num_eq(hi, 0) and (lo < 65536)) or
                (hi > max_hi) or
                (al_num_eq(hi, max_hi) and (lo > max_lo))):
                return -1
            else:
                return (al_wrap((hi << 32)) | lo)
    else:
        return -1

