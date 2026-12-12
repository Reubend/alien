# [Alien pure view (python) | 152 fns, 13 structs | 2 effectful]
from __future__ import annotations
from dataclasses import dataclass
from typing import Generic, TypeVar
F = TypeVar("F")
# Alien semantics helpers used below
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_quic_wire

# export: b1, be32, rd24, rd32, be-int, zeros, xor-bytes, ct-eq, imin, imax, fx-sat-add, fx-sat-sub, fx-sat-mul-pos, hex-loop, unhex, hexc, vlq-ceiling, vlq-encode, vlq, vlq-size-at, vlq-ok, vlq-at, vlq-decode, vlqs, pn-bytes, enc-ack, max-stream-count, zero-run, stream-count-at, dec-ack-ranges, dec-lenbytes, pn-nonce, hp-mask, pad-min, pad-short-1200, reserved-set, qsent, make-qsent, qsent-pn, qsent-time, qsent-size, qsent-frames, chunktree, cktip, senttree, sntip, qstream, make-qstream, qstream-id, qstream-tx-head, qstream-tx-pos, qstream-tx-q, qstream-tx-rq, qstream-tx-unsent, qstream-tx-off, qstream-tx-fin, qstream-tx-fin-sent, qstream-tx-max, qstream-tx-reset, qstream-rx-chunks, qstream-rx-off, qstream-rx-ready, qstream-rx-ready-len, qstream-rx-fin, qstream-rx-high, qstream-rx-max, qstream-rx-read, qstream-rx-reset, qstream-fin-delivered, qstream-with-tx-off, qstream-with-tx-fin, qstream-with-tx-fin-sent, qstream-with-tx-max, qstream-with-tx-reset, qstream-with-rx-chunks, qstream-with-rx-ready, qstream-with-rx-ready-len, qstream-with-rx-fin, qstream-with-rx-max, qstream-with-rx-read, qstream-with-rx-reset, qstream-with-fin-delivered, qcong, make-qcong, qcong-cwnd, qcong-ssthresh, qcong-bif, qcong-recovery, qcong-srtt, qcong-rttvar, qcong-latest, qcong-pto-count, qcong-probes, qcong-w-max, qcong-w-last-max, qcong-epoch-start, qcong-origin-point, qcong-k-ms, qcong-w-est, qcong-min-rtt, qcong-curr-rtt-min, qcong-rtt-samples, qcong-css-rounds, qcong-with-cwnd, qcong-with-ssthresh, qcong-with-bif, qcong-with-recovery, qcong-with-srtt, qcong-with-rttvar, qcong-with-latest, qcong-with-pto-count, qcong-with-probes, qcong-with-w-max, qcong-with-w-last-max, qcong-with-epoch-start, qcong-with-origin-point, qcong-with-k-ms, qcong-with-w-est, qcong-with-min-rtt, qcong-with-curr-rtt-min, qcong-with-rtt-samples, qcong-with-css-rounds, qflow, make-qflow, qflow-peer-max-data, qflow-tx-data, qflow-rx-max-data, qflow-rx-data, qflow-rx-read, qflow-peer-sd-bl, qflow-peer-sd-br, qflow-peer-sd-uni, qflow-peer-max-bidi, qflow-peer-max-uni, qflow-next-bidi, qflow-next-uni, qflow-peer-bidi-count, qflow-peer-uni-count, qflow-our-max-bidi, qflow-our-max-uni, qflow-peer-bidi-closed, qflow-peer-uni-closed, qflow-peer-acl, qflow-peer-no-mig, qflow-local-no-mig, qflow-peer-max-udp, qflow-with-peer-max-data, qflow-with-tx-data, qflow-with-rx-max-data, qflow-with-rx-data, qflow-with-rx-read, qflow-with-peer-max-bidi, qflow-with-peer-max-uni, qflow-with-next-bidi, qflow-with-next-uni, qflow-with-peer-bidi-count, qflow-with-peer-uni-count, qflow-with-our-max-bidi, qflow-with-our-max-uni, qflow-with-peer-bidi-closed, qflow-with-peer-uni-closed, qflow-with-peer-acl, qflow-with-peer-no-mig, qflow-with-peer-max-udp, qcnt, make-qcnt, qcnt-sent, qcnt-recv, qcnt-lost, qcnt-retx, qcnt-dropped, qcnt-app-elic, qcnt-with-sent, qcnt-with-recv, qcnt-with-lost, qcnt-with-retx, qcnt-with-dropped, qcnt-with-app-elic, qhs, make-qhs, qhs-priv, qhs-pub, qhs-random, qhs-transcript, qhs-hs-secret, qhs-c-hs, qhs-s-hs, qhs-peer-key, qhs-step, qhs-cipher, qhs-cipher-pref, qhs-with-priv, qhs-with-transcript, qhs-with-hs-secret, qhs-with-c-hs, qhs-with-s-hs, qhs-with-peer-key, qhs-with-step, qhs-with-cipher, new-stream, seed-bytes, random-seed, sent-bytes, take-ranges, ranges-add-loop, drop-ranges, ranges-has, rxins, rxins-chunks, rxins-off, rxins-data, rxins-ok, stream-chunk-cap, crypto-chunk-cap, ck-count, ck-bytes, reasm-insert, chunks-len, rev-onto, tp-int, tp-bytes, decode-tp, peer-tp-flow, hs-wrap, hs-secrets, ap-secrets, finished-mac, cv-content, alpn-bytes, sn-count, sn-tmax, sn-put, sn-get, sn-min, sn-drop-min, sn-del, sn-del-acked, sn-range-desc, sn-all, loss-delay, pto-period, rtt-update, cc-on-ack, cc-on-loss, acked-packets, lost-packets, loss-deadline-loop, dl-min, uni-sid, stream-sendable, stream-tx-done, drop-sid, max-path-resps, pn-sum, max-pkt, deadline-after, max-server-conns, dgram-dcid, call-tag, vlq-len, vlq-decode-min, pn-encode-len, pn-decode, pn-window-add, pn-window-dup, hdrraw, hdrraw-long, hdrraw-ptype, hdrraw-dcid, hdrraw-scid, hdrraw-token, hdrraw-pnoff, hdrraw-end, parse-hdr-raw, map-keys-for, list-drop-eq, map-del-keys, map-put-val, dec-ack-raw, dec-stream-raw, dec-close-raw, dec-new-cid-raw, stream-totals-map, window-end, encode-tp-raw, streamrxres, streamrxres-err, streamrxres-msg, streamrxres-st, streamrxres-fl, stream-rx-step, streamresetres, streamresetres-err, streamresetres-msg, streamresetres-st, streamresetres-fl, streamresetres-credit, stream-reset-step, flow-credit-streams, flow-open-stream, creditres, creditres-st, creditres-fl, creditres-smax, creditres-cmax, flow-consume-credit

import acr_tls as tls

import acr_tls_crypto as tc

# Encode the low 8 bits of v as one byte.
def acr_quic_wire__b1(v: int) -> str:
    return bytes_byte((v & 255))

# Encode the low 16 bits of v big-endian.
# local
def acr_quic_wire__be16(v: int) -> str:
    return (acr_quic_wire__b1((v >> 8)) + acr_quic_wire__b1(v))

# Swap the 4 bytes of an unsigned 32-bit word between big-endian and little-endian order.
# local
def acr_quic_wire__swap32(v: int) -> int:
    return ((al_wrap(((v & 255) << 24)) | al_wrap(((v & 65280) << 8))) | (((v >> 8) & 65280) | ((v >> 24) & 255)))

# Encode the low 24 bits of v big-endian (handshake message lengths).
# local
def acr_quic_wire__be24(v: int) -> str:
    return (acr_quic_wire__b1((v >> 16)) + acr_quic_wire__b1((v >> 8)) + acr_quic_wire__b1(v))

# Encode the low 32 bits of v big-endian via a single native bytes-u32 allocation.
def acr_quic_wire__be32(v: int) -> str:
    return bytes_u32(acr_quic_wire__swap32(v))

# Encode a non-negative fixnum as 8 big-endian bytes (AEAD nonce packet number).
# local
def acr_quic_wire__be64(v: int) -> str:
    return (acr_quic_wire__be32((v >> 32)) + acr_quic_wire__be32(v))

# Read a big-endian 24-bit integer at offset i.
def acr_quic_wire__rd24(s: str, i: int) -> int:
    return (al_wrap((al_at(s, i) << 16)) | (al_wrap((al_at(s, al_wrap((i + 1))) << 8)) | al_at(s, al_wrap((i + 2)))))

# Read a big-endian 32-bit integer at offset i.
def acr_quic_wire__rd32(s: str, i: int) -> int:
    return (al_wrap((acr_quic_wire__rd24(s, i) << 8)) | al_at(s, al_wrap((i + 3))))

# Fold a bounded big-endian byte span into an integer for packet numbers and varints.
def acr_quic_wire__be_int(s: str, i: int, end: int, acc: int) -> int:
    if (i >= end):
        return acc
    else:
        return acr_quic_wire__be_int(s, al_wrap((i + 1)), end, (al_wrap((acc << 8)) | al_at(s, i)))

# Accumulate n copies of byte b into chunk list acc.
# local
def acr_quic_wire__rep_loop(n: int, b: str, acc: list[str]) -> str:
    if (n <= 0):
        return bytes_concat(acc)
    else:
        return acr_quic_wire__rep_loop(al_wrap((n - 1)), b, cons(b, acc))

# Build n zero bytes for padding, nonces and HKDF inputs.
def acr_quic_wire__zeros(n: int) -> str:
    if (n <= 0):
        return ""
    else:
        return acr_quic_wire__zeros_pos(n)

# n > 0 zero bytes built from 8-byte chunks.
# local
def acr_quic_wire__zeros_pos(n: int) -> str:
    return acr_quic_wire__rep_loop((n >> 3), bytes_u64(0), [al_sub(bytes_u64(0), 0, (n & 7))])

# Append XOR of a[i..n) and b[i..n) into sb.
# local
# !unique: sb: !strbuf
def acr_quic_wire__xor_sb_loop(a: str, b: str, i: int, n: int, sb: Strbuf) -> str:
    if (i >= n):
        return strbuf_to_str(sb)
    else:
        return acr_quic_wire__xor_sb_loop(a, b, al_wrap((i + 1)), n, strbuf_push_byte_bang(sb, (al_at(a, i) ^ al_at(b, i))))

# XOR equal-length byte strings with zero-loop fast paths for 1..4 byte packet number masks.
def acr_quic_wire__xor_bytes(a: str, b: str) -> str:
    n = al_len(a)
    if al_num_eq(n, 1):
        return bytes_byte((al_at(a, 0) ^ al_at(b, 0)))
    elif al_num_eq(n, 2):
        return (bytes_byte((al_at(a, 0) ^ al_at(b, 0))) + bytes_byte((al_at(a, 1) ^ al_at(b, 1))))
    elif al_num_eq(n, 4):
        return bytes_u32((bytes_u32_at(a, 0) ^ bytes_u32_at(b, 0)))
    else:
        return acr_quic_wire__xor_sb_loop(a, b, 0, n, strbuf_new(n))

# Accumulate byte differences so the comparison time depends only on the length.
# local
def acr_quic_wire__ct_eq_loop(a: str, b: str, i: int, d: int) -> bool:
    if (i >= al_len(a)):
        return al_bool(al_num_eq(d, 0))
    else:
        return acr_quic_wire__ct_eq_loop(a, b, al_wrap((i + 1)), (d | (al_at(a, i) ^ al_at(b, i))))

# Constant-time equality for Finished verification.
def acr_quic_wire__ct_eq(a: str, b: str) -> bool:
    return (acr_quic_wire__ct_eq_loop(a, b, 0, 0) if al_num_eq(al_len(a), al_len(b)) else None)

# Smaller of two fixnums.
def acr_quic_wire__imin(a: int, b: int) -> int:
    if (a < b):
        return a
    else:
        return b

# Larger of two fixnums.
def acr_quic_wire__imax(a: int, b: int) -> int:
    if (a > b):
        return a
    else:
        return b

# Saturating 61-bit signed fixnum addition (clamps at +/-2^60 boundaries instead of wrapping).
def acr_quic_wire__fx_sat_add(a: int, b: int) -> int:
    if ((b > 0) and (a > al_wrap((1152921504606846975 - b)))):
        return 1152921504606846975
    elif ((b < 0) and (a < al_wrap((-1152921504606846976 - b)))):
        return -1152921504606846976
    else:
        return al_wrap((a + b))

# Saturating 61-bit signed fixnum subtraction (clamps at +/-2^60 boundaries instead of wrapping).
def acr_quic_wire__fx_sat_sub(a: int, b: int) -> int:
    if ((b < 0) and (a > al_wrap((1152921504606846975 + b)))):
        return 1152921504606846975
    elif ((b > 0) and (a < al_wrap((-1152921504606846976 + b)))):
        return -1152921504606846976
    else:
        return al_wrap((a - b))

# Saturating 61-bit multiplication for non-negative fixnums (returns 0 when either operand <= 0).
def acr_quic_wire__fx_sat_mul_pos(a: int, b: int) -> int:
    if ((a <= 0) or (b <= 0)):
        return 0
    elif (a > al_wrap((1152921504606846975 // b))):
        return 1152921504606846975
    else:
        return al_wrap((a * b))

# Lowercase hex digit for a nibble.
# local
def acr_quic_wire__hex_nib(v: int) -> str:
    return bytes_byte((al_wrap((48 + v)) if (v < 10) else al_wrap((87 + v))))

# Hex-encode s from the end so the chunk list comes out in order.
def acr_quic_wire__hex_loop(s: str, i: int, acc: list[str]) -> str:
    if (i < 0):
        return bytes_concat(acc)
    else:
        return acr_quic_wire__hex_loop(s, al_wrap((i - 1)), cons(
            acr_quic_wire__hex_nib((al_at(s, i) >> 4)),
            cons(acr_quic_wire__hex_nib((al_at(s, i) & 15)), acc)
        ))

# Decode one hex digit to 0..15, or -1 when invalid.
# local
def acr_quic_wire__unhex_val(c: int) -> int:
    if ((c >= 48) and (c <= 57)):
        return al_wrap((c - 48))
    elif ((c >= 97) and (c <= 102)):
        return al_wrap((c - 87))
    elif ((c >= 65) and (c <= 70)):
        return al_wrap((c - 55))
    else:
        return -1

# Decode hex pairs from offset i, failing on any invalid digit.
# local
def acr_quic_wire__unhex_loop(s: str, i: int, acc: list[str]) -> str | None:
    if (i >= al_len(s)):
        return bytes_concat(reverse(acc))
    else:
        h = acr_quic_wire__unhex_val(al_at(s, i))
        l = acr_quic_wire__unhex_val(al_at(s, al_wrap((i + 1))))
        if ((h < 0) or (l < 0)):
            return None
        else:
            return acr_quic_wire__unhex_loop(s, al_wrap((i + 2)), cons(acr_quic_wire__b1((al_wrap((h << 4)) | l)), acc))

# Decode a hex string to bytes, or nil for odd length or invalid digits.
def acr_quic_wire__unhex(s: str) -> str | None:
    if al_num_eq((al_len(s) & 1), 1):
        return None
    else:
        return acr_quic_wire__unhex_loop(s, 0, None)

# Decode a trusted constant hex string, failing loudly on a typo.
def acr_quic_wire__hexc(s: str) -> str:
    r = acr_quic_wire__unhex(s)
    if (r is None):
        raise RuntimeError("acr_quic: bad hex constant")
    else:
        return r

# Largest varint this implementation represents (fixnum ceiling 2^60-1, below the RFC's 2^62-1).
def acr_quic_wire__vlq_ceiling() -> int:
    return 1152921504606846975

# Minimal varint encoding of v, or nil when v is negative or above the fixnum ceiling.
def acr_quic_wire__vlq_encode(v: int) -> str | None:
    if ((v < 0) or (v > acr_quic_wire__vlq_ceiling())):
        return None
    elif (v < 64):
        return acr_quic_wire__b1(v)
    elif (v < 16384):
        return acr_quic_wire__be16((v | 16384))
    elif (v < 1073741824):
        return acr_quic_wire__be32((v | 2147483648))
    else:
        return (acr_quic_wire__be32(((v >> 32) | 3221225472)) + acr_quic_wire__be32(v))

# Encode a varint the implementation produced itself; an out-of-range value is a bug.
def acr_quic_wire__vlq(v: int) -> str:
    e = acr_quic_wire__vlq_encode(v)
    if (e is None):
        raise RuntimeError("acr_quic: varint out of range")
    else:
        return e

# Encoded size announced by the two high bits of the first byte.
def acr_quic_wire__vlq_size_at(s: str, off: int) -> int:
    return al_wrap((1 << ((al_at(s, off) >> 6) & 63)))

# True when a complete varint fits before end and its value stays within the fixnum ceiling.
def acr_quic_wire__vlq_ok(s: str, off: int, end: int) -> bool:
    return (
        al_bool((off >= 0)) and
        (
            al_bool((off < end)) and
            (
                al_bool((al_wrap((off + acr_quic_wire__vlq_size_at(s, off))) <= end)) and
                (al_bool((al_at(s, off) < 192)) or al_bool(((al_at(s, off) & 63) < 16)))
            )
        )
    )

# Value of the varint at off (caller has checked vlq-ok).
def acr_quic_wire__vlq_at(s: str, off: int) -> int:
    return acr_quic_wire__be_int(s, al_wrap((off + 1)), al_wrap((off + acr_quic_wire__vlq_size_at(s, off))), (al_at(s, off) & 63))

# Decode a varint at off as (value . next-offset), or nil when truncated or overflowing.
def acr_quic_wire__vlq_decode(s: str, off: int) -> tuple[int, int] | None:
    if al_truthy(acr_quic_wire__vlq_ok(s, off, al_len(s))):
        return cons(acr_quic_wire__vlq_at(s, off), al_wrap((off + acr_quic_wire__vlq_size_at(s, off))))
    else:
        return None

# Read n consecutive varints before end as (values . next-offset), or nil when malformed.
def acr_quic_wire__vlqs(s: str, off: int, end: int, n: int, acc: list[int]) -> tuple[list[int], int] | None:
    if (n <= 0):
        return cons(reverse(acc), off)
    elif al_truthy(acr_quic_wire__vlq_ok(s, off, end)):
        return acr_quic_wire__vlqs(s, al_wrap((off + acr_quic_wire__vlq_size_at(s, off))), end, al_wrap((n - 1)), cons(acr_quic_wire__vlq_at(s, off), acc))
    else:
        return None

# Low n bytes of pn, big-endian (fast paths for common 1- and 2-byte packet numbers).
def acr_quic_wire__pn_bytes(pn: int, n: int) -> str:
    if al_num_eq(n, 1):
        return bytes_byte((pn & 255))
    elif al_num_eq(n, 2):
        return (bytes_byte(((pn >> 8) & 255)) + bytes_byte((pn & 255)))
    elif al_num_eq(n, 4):
        return acr_quic_wire__be32(pn)
    else:
        return al_sub(acr_quic_wire__be32(pn), al_wrap((4 - n)), 4)

# Encode the additional ACK ranges as gap/length varint pairs after the first range.
# local
def acr_quic_wire__enc_ack_ranges(prev_lo: int, rs: list[tuple[int, int]], acc: list[str]) -> str:
    if (rs is None):
        return bytes_concat(reverse(acc))
    else:
        hi = head(head(rs))
        lo = tail(head(rs))
        return acr_quic_wire__enc_ack_ranges(lo, tail(rs), cons(
            (acr_quic_wire__vlq(al_wrap((al_wrap((prev_lo - hi)) - 2))) + acr_quic_wire__vlq(al_wrap((hi - lo)))),
            acc
        ))

# Encode an ACK frame (type 0x02) from descending ranges.
def acr_quic_wire__enc_ack(delay: int, rs: list[tuple[int, int]]) -> str:
    hi = head(head(rs))
    lo = tail(head(rs))
    return (acr_quic_wire__b1(2) + acr_quic_wire__vlq(hi) + acr_quic_wire__vlq(delay) + acr_quic_wire__vlq(al_wrap((al_len(rs) - 1))) + acr_quic_wire__vlq(al_wrap((hi - lo))) + acr_quic_wire__enc_ack_ranges(lo, tail(rs), None))

# Largest stream count we open or grant (index n has ID 4n+3, so more would pass the fixnum ceiling 2^60-1);
# received counts up to the RFC 9000 maximum 2^60 are legal and are clamped to it.
def acr_quic_wire__max_stream_count() -> int:
    return 288230376151711744

# Count a run of zero bytes (consecutive PADDING frames).
def acr_quic_wire__zero_run(s: str, i: int, end: int) -> int:
    if ((i < end) and al_num_eq(al_at(s, i), 0)):
        return acr_quic_wire__zero_run(s, al_wrap((i + 1)), end)
    else:
        return i

# Stream count at off as (count . next-offset), nil when truncated or above the RFC 9000 maximum 2^60 (Sections
# 4.6, 18.2, 19.11, 19.14); 2^60's only encoding (d0 00 .. 00) exceeds the fixnum ceiling and reads as 2^60-1.
def acr_quic_wire__stream_count_at(s: str, off: int, end: int) -> tuple[int, int] | None:
    if al_truthy(acr_quic_wire__vlq_ok(s, off, end)):
        return cons(acr_quic_wire__vlq_at(s, off), al_wrap((off + acr_quic_wire__vlq_size_at(s, off))))
    elif ((off >= 0) and
        (al_wrap((off + 8)) <= end) and
        al_num_eq(al_at(s, off), 208) and
        al_num_eq(acr_quic_wire__zero_run(s, al_wrap((off + 1)), al_wrap((off + 8))), al_wrap((off + 8)))):
        return cons(acr_quic_wire__vlq_ceiling(), al_wrap((off + 8)))
    else:
        return None

# Decode additional ACK ranges, rejecting any that would go below packet number zero.
def acr_quic_wire__dec_ack_ranges(s: str, p: int, end: int, n: int, prev_lo: int, acc: list[tuple[int, int]]) -> tuple[list[tuple[int, int]], int] | None:
    if (n <= 0):
        return cons(reverse(acc), p)
    else:
        r = acr_quic_wire__vlqs(s, p, end, 2, None)
        if (r is None):
            return None
        else:
            gap = nth(0, head(r))
            rl = nth(1, head(r))
            if ((gap < 0) or (prev_lo < 2) or (gap > al_wrap((prev_lo - 2)))):
                return None
            else:
                hi = al_wrap((al_wrap((prev_lo - gap)) - 2))
                if ((rl < 0) or (rl > hi)):
                    return None
                else:
                    return acr_quic_wire__dec_ack_ranges(s, tail(r), end, al_wrap((n - 1)), al_wrap((hi - rl)), cons(cons(hi, al_wrap((hi - rl))), acc))

# Decode a varint length followed by that many bytes as (bytes . next), or nil.
def acr_quic_wire__dec_lenbytes(s: str, p: int, end: int) -> tuple[str, int] | None:
    if (not al_truthy(acr_quic_wire__vlq_ok(s, p, end))):
        return None
    else:
        n = acr_quic_wire__vlq_at(s, p)
        q = al_wrap((p + acr_quic_wire__vlq_size_at(s, p)))
        if ((n < 0) or (n > al_wrap((end - q)))):
            return None
        else:
            return cons(al_sub(s, q, al_wrap((q + n))), al_wrap((q + n)))

# Per-packet AEAD nonce: the 12-byte IV XORed with the left-padded 64-bit big-endian packet number.
def acr_quic_wire__pn_nonce(iv: str, pn: int) -> str:
    w1 = (bytes_u32_at(iv, 4) ^ acr_quic_wire__swap32((pn >> 32)))
    w2 = (bytes_u32_at(iv, 8) ^ acr_quic_wire__swap32(pn))
    return (al_sub(iv, 0, 4) + bytes_u32(w1) + bytes_u32(w2))

# ChaCha20 header protection mask (RFC 9001 Section 5.4.4): counter and nonce come from the sample.
def acr_quic_wire__hp_mask(hp: str, sample: str) -> str:
    return al_sub((tls.chacha20_block(hp, bytes_u32_at(sample, 0), al_sub(sample, 4, 16))), 0, 5)

# Append zero bytes (PADDING frames) until payload has at least n bytes.
def acr_quic_wire__pad_min(payload: str, n: int) -> str:
    if (al_len(payload) >= n):
        return payload
    else:
        return (payload + acr_quic_wire__zeros(al_wrap((n - al_len(payload)))))

# Pad a 1-RTT short-header payload so the protected datagram reaches at least 1200 bytes (RFC 9000 Section 8.2.1).
def acr_quic_wire__pad_short_1200(payload: str, dcid_len: int, pn: int, largest_acked: int) -> str:
    return acr_quic_wire__pad_min(payload, acr_quic_wire__imax(0, al_wrap((al_wrap((1183 - dcid_len)) - acr_quic_wire__pn_encode_len(pn, largest_acked)))))

# True when the reserved bits of an unmasked first byte are set (long 0x0c, short 0x18).
def acr_quic_wire__reserved_set(long: bool, b0: int) -> bool:
    return al_bool((not al_num_eq((b0 & (12 if al_truthy(long) else 24)), 0)))

# One sent ack-eliciting packet awaiting acknowledgement.
@dataclass(frozen=True)
class AcrQuicWire__QSent(Generic[F]):
    pn: int
    time: int
    size: int
    frames: list[F]

# Out-of-order reassembly chunks of one CRYPTO or STREAM receive side, ordered by start offset: an AVL
# tree whose nodes cache their height and chunk count (CkTip is the empty tree).
@dataclass(frozen=True)
class AcrQuicWire__CkTip:
    pass

@dataclass(frozen=True)
class AcrQuicWire__CkNode:
    l: AcrQuicWire__ChunkTree
    k: int
    v: str
    r: AcrQuicWire__ChunkTree
    h: int
    n: int

AcrQuicWire__ChunkTree = AcrQuicWire__CkTip | AcrQuicWire__CkNode

# In-flight packets of one packet number space, ordered by packet number: an AVL tree whose nodes cache
# their height, packet count and latest send time (SnTip is the empty tree).
@dataclass(frozen=True)
class AcrQuicWire__SnTip(Generic[F]):
    pass

@dataclass(frozen=True)
class AcrQuicWire__SnNode(Generic[F]):
    l: AcrQuicWire__SentTree[F]
    p: AcrQuicWire__QSent[F]
    r: AcrQuicWire__SentTree[F]
    h: int
    n: int
    tmax: int

AcrQuicWire__SentTree = AcrQuicWire__SnTip[F] | AcrQuicWire__SnNode[F]

# One stream: chunked send queue (head chunk and read position, forward and reversed tail chunks, unsent bytes), send
# offset/FIN/limit/reset, and receive reassembly, ready queue (reversed), final size, high offset, limit, read, reset.
@dataclass(frozen=True)
class AcrQuicWire__QStream:
    id: int
    tx_head: str
    tx_pos: int
    tx_q: list[str]
    tx_rq: list[str]
    tx_unsent: int
    tx_off: int
    tx_fin: bool
    tx_fin_sent: bool
    tx_max: int
    tx_reset: bool
    rx_chunks: AcrQuicWire__ChunkTree
    rx_off: int
    rx_ready: list[str]
    rx_ready_len: int
    rx_fin: int
    rx_high: int
    rx_max: int
    rx_read: int
    rx_reset: int
    fin_delivered: bool

# RFC 9002 / RFC 9438 CUBIC congestion, HyStart++ and RTT state (nanoseconds).
@dataclass(frozen=True)
class AcrQuicWire__QCong:
    cwnd: int
    ssthresh: int
    bif: int
    recovery: int
    srtt: int
    rttvar: int
    latest: int
    pto_count: int
    probes: int
    w_max: int
    w_last_max: int
    epoch_start: int
    origin_point: int
    k_ms: int
    w_est: int
    min_rtt: int
    curr_rtt_min: int
    rtt_samples: int
    css_rounds: int

# Connection flow control, stream accounting and migration transport parameter flags.
@dataclass(frozen=True)
class AcrQuicWire__QFlow:
    peer_max_data: int
    tx_data: int
    rx_max_data: int
    rx_data: int
    rx_read: int
    peer_sd_bl: int
    peer_sd_br: int
    peer_sd_uni: int
    peer_max_bidi: int
    peer_max_uni: int
    next_bidi: int
    next_uni: int
    peer_bidi_count: int
    peer_uni_count: int
    our_max_bidi: int
    our_max_uni: int
    peer_bidi_closed: int
    peer_uni_closed: int
    peer_acl: int
    peer_no_mig: bool
    local_no_mig: bool
    peer_max_udp: int

# Packet counters.
@dataclass(frozen=True)
class AcrQuicWire__QCnt:
    sent: int
    recv: int
    lost: int
    retx: int
    dropped: int
    app_elic: int

# Handshake secrets, progress (client steps 0..5, server steps 10..12) and negotiated TLS 1.3 cipher.
@dataclass(frozen=True)
class AcrQuicWire__QHs:
    priv: str
    pub: str
    random: str
    transcript: str
    hs_secret: str
    c_hs: str
    s_hs: str
    peer_key: str
    step: int
    cipher: int
    cipher_pref: int

# Fresh stream with the given send and receive limits.
def acr_quic_wire__new_stream(sid: int, tx_max: int, rx_max: int) -> AcrQuicWire__QStream:
    return acr_quic_wire__make_qstream(
        sid,
        "",
        0,
        None,
        None,
        0,
        0,
        None,
        None,
        tx_max,
        None,
        AcrQuicWire__CkTip(),
        0,
        None,
        0,
        -1,
        0,
        rx_max,
        0,
        -1,
        None
    )

# Derive 32 independent bytes for purpose label from a connection seed.
def acr_quic_wire__seed_bytes(seed: str, label: str) -> str:
    return hmac_sha256(seed, label)

# Fresh 32-byte connection seed straight from the OS CSPRNG (runtime PAL getrandom / arc4random_buf /
# BCryptGenRandom); sys-random-bytes raises instead of returning short or predictable output.
# !caps: !fs-ro
def acr_quic_wire__random_seed() -> str:
    r = sys_random_bytes(32)
    if al_num_eq(al_len(r), 32):
        return r
    else:
        raise RuntimeError("acr_quic: OS CSPRNG returned short output")

# Sum the in-flight bytes of sent packets.
def acr_quic_wire__sent_bytes[F](ps: list[AcrQuicWire__QSent[F]], acc: int) -> int:
    if (ps is None):
        return acc
    else:
        return acr_quic_wire__sent_bytes(tail(ps), al_wrap((acc + acr_quic_wire__qsent_size(head(ps)))))

# Keep at most n leading ranges.
def acr_quic_wire__take_ranges(rs: list[tuple[int, int]], n: int, acc: list[tuple[int, int]]) -> list[tuple[int, int]]:
    if ((rs is None) or (n <= 0)):
        return reverse(acc)
    else:
        return acr_quic_wire__take_ranges(tail(rs), al_wrap((n - 1)), cons(head(rs), acc))

# Insert pn into descending disjoint ranges, merging neighbours (overflow-safe at hi = 2^60 - 1).
def acr_quic_wire__ranges_add_loop(rs: list[tuple[int, int]], pn: int, prefix: list[tuple[int, int]]) -> list[tuple[int, int]]:
    if (rs is None):
        return append(reverse(prefix), [cons(pn, pn)])
    else:
        hi = head(head(rs))
        lo = tail(head(rs))
        if ((pn > hi) and (al_wrap((pn - hi)) > 1)):
            return append(reverse(prefix), cons(cons(pn, pn), rs))
        elif ((pn > hi) and al_num_eq(al_wrap((pn - hi)), 1)):
            return append(reverse(prefix), cons(cons(pn, lo), tail(rs)))
        elif (pn >= lo):
            return append(reverse(prefix), rs)
        elif al_num_eq(al_wrap((lo - pn)), 1):
            rest = tail(rs)
            if ((not (rest is None)) and
                (pn > head(head(rest))) and
                al_num_eq(al_wrap((pn - head(head(rest)))), 1)):
                return append(reverse(prefix), cons(cons(hi, tail(head(rest))), tail(rest)))
            else:
                return append(reverse(prefix), cons(cons(hi, pn), rest))
        else:
            return acr_quic_wire__ranges_add_loop(tail(rs), pn, cons(head(rs), prefix))

# Ranges after the first n (the ones take-ranges drops).
def acr_quic_wire__drop_ranges(rs: list[tuple[int, int]], n: int) -> list[tuple[int, int]]:
    if ((rs is None) or (n <= 0)):
        return rs
    else:
        return acr_quic_wire__drop_ranges(tail(rs), al_wrap((n - 1)))

# True when pn was already received (duplicate suppression).
def acr_quic_wire__ranges_has(rs: list[tuple[int, int]], pn: int) -> bool:
    if (rs is None):
        return None
    elif ((pn <= head(head(rs))) and (pn >= tail(head(rs)))):
        return True
    else:
        return acr_quic_wire__ranges_has(tail(rs), pn)

# True when pn lies in one of the acknowledged ranges.
# local
def acr_quic_wire__in_ranges(rs: list[tuple[int, int]], pn: int) -> bool:
    return acr_quic_wire__ranges_has(rs, pn)

# Reassembly outcome: remaining out-of-order chunks (disjoint, all above off), new contiguous offset,
# newly contiguous data, and ok nil when the insert would exceed the chunk-count cap.
@dataclass(frozen=True)
class AcrQuicWire__RxIns:
    chunks: AcrQuicWire__ChunkTree
    off: int
    data: list[str]
    ok: bool

# Most out-of-order chunks buffered per stream (legitimate 1000-byte framing of a 256 KiB window
# needs about 262).
def acr_quic_wire__stream_chunk_cap() -> int:
    return 1024

# Most out-of-order CRYPTO chunks buffered per packet number space (a 64 KiB window of 900-byte
# frames needs about 73).
def acr_quic_wire__crypto_chunk_cap() -> int:
    return 256

# Height of a chunk tree (0 when empty).
# local
def acr_quic_wire__ck_height(ck: AcrQuicWire__ChunkTree) -> int:
    match ck:
        case AcrQuicWire__CkNode(_, _, _, _, h, _):
            return h
        case _:
            return 0

# Number of chunks in a chunk tree, cached in every node so the chunk-cap check is O(1).
def acr_quic_wire__ck_count(ck: AcrQuicWire__ChunkTree) -> int:
    match ck:
        case AcrQuicWire__CkNode(_, _, _, _, _, n):
            return n
        case _:
            return 0

# Node over two subtrees with its cached height and chunk count.
# local
def acr_quic_wire__ck_node(l: AcrQuicWire__ChunkTree, k: int, v: str, r: AcrQuicWire__ChunkTree) -> AcrQuicWire__ChunkTree:
    return AcrQuicWire__CkNode(
        l,
        k,
        v,
        r,
        al_wrap((1 + acr_quic_wire__imax(acr_quic_wire__ck_height(l), acr_quic_wire__ck_height(r)))),
        al_wrap((1 + al_wrap((acr_quic_wire__ck_count(l) + acr_quic_wire__ck_count(r)))))
    )

# Node over subtrees whose heights differ by at most 2, rotated back into AVL balance.
# local
def acr_quic_wire__ck_balance(l: AcrQuicWire__ChunkTree, k: int, v: str, r: AcrQuicWire__ChunkTree) -> AcrQuicWire__ChunkTree:
    hl = acr_quic_wire__ck_height(l)
    hr = acr_quic_wire__ck_height(r)
    if (hl > al_wrap((hr + 1))):
        match l:
            case AcrQuicWire__CkNode(ll, lk, lv, lr, _, _):
                if (acr_quic_wire__ck_height(ll) >= acr_quic_wire__ck_height(lr)):
                    return acr_quic_wire__ck_node(ll, lk, lv, acr_quic_wire__ck_node(lr, k, v, r))
                else:
                    match lr:
                        case AcrQuicWire__CkNode(ml, mk, mv, mr, _, _):
                            return acr_quic_wire__ck_node(acr_quic_wire__ck_node(ll, lk, lv, ml), mk, mv, acr_quic_wire__ck_node(mr, k, v, r))
                        case _:
                            return acr_quic_wire__ck_node(l, k, v, r)
            case _:
                return acr_quic_wire__ck_node(l, k, v, r)
    elif (hr > al_wrap((hl + 1))):
        match r:
            case AcrQuicWire__CkNode(rl, rk, rv, rr, _, _):
                if (acr_quic_wire__ck_height(rr) >= acr_quic_wire__ck_height(rl)):
                    return acr_quic_wire__ck_node(acr_quic_wire__ck_node(l, k, v, rl), rk, rv, rr)
                else:
                    match rl:
                        case AcrQuicWire__CkNode(ml, mk, mv, mr, _, _):
                            return acr_quic_wire__ck_node(acr_quic_wire__ck_node(l, k, v, ml), mk, mv, acr_quic_wire__ck_node(mr, rk, rv, rr))
                        case _:
                            return acr_quic_wire__ck_node(l, k, v, r)
            case _:
                return acr_quic_wire__ck_node(l, k, v, r)
    else:
        return acr_quic_wire__ck_node(l, k, v, r)

# Insert the chunk v starting at k (replacing a chunk with an equal start).
# local
def acr_quic_wire__ck_put(ck: AcrQuicWire__ChunkTree, k: int, v: str) -> AcrQuicWire__ChunkTree:
    match ck:
        case AcrQuicWire__CkNode(l, k0, v0, r, _, _):
            if (k < k0):
                return acr_quic_wire__ck_balance(acr_quic_wire__ck_put(l, k, v), k0, v0, r)
            elif (k > k0):
                return acr_quic_wire__ck_balance(l, k0, v0, acr_quic_wire__ck_put(r, k, v))
            else:
                return acr_quic_wire__ck_node(l, k, v, r)
        case _:
            return acr_quic_wire__ck_node(AcrQuicWire__CkTip(), k, v, AcrQuicWire__CkTip())

# Lowest chunk as (start . data), or nil when the tree is empty.
# local
def acr_quic_wire__ck_min(ck: AcrQuicWire__ChunkTree) -> tuple[int, str] | None:
    match ck:
        case AcrQuicWire__CkNode(l, k, v, _, _, _):
            if al_num_eq(acr_quic_wire__ck_count(l), 0):
                return cons(k, v)
            else:
                return acr_quic_wire__ck_min(l)
        case _:
            return None

# Tree without its lowest chunk.
# local
def acr_quic_wire__ck_drop_min(ck: AcrQuicWire__ChunkTree) -> AcrQuicWire__ChunkTree:
    match ck:
        case AcrQuicWire__CkNode(l, k, v, r, _, _):
            if al_num_eq(acr_quic_wire__ck_count(l), 0):
                return r
            else:
                return acr_quic_wire__ck_balance(acr_quic_wire__ck_drop_min(l), k, v, r)
        case _:
            return ck

# Chunk with the greatest start at or below x as (start . data), else best.
# local
def acr_quic_wire__ck_floor(ck: AcrQuicWire__ChunkTree, x: int, best: tuple[int, str] | None) -> tuple[int, str] | None:
    match ck:
        case AcrQuicWire__CkNode(l, k, v, r, _, _):
            if al_num_eq(k, x):
                return cons(k, v)
            elif (k < x):
                return acr_quic_wire__ck_floor(r, x, cons(k, v))
            else:
                return acr_quic_wire__ck_floor(l, x, best)
        case _:
            return best

# Chunks starting in [lo, hi) as (start . data) in ascending start order, prepended to acc.
# local
def acr_quic_wire__ck_range(ck: AcrQuicWire__ChunkTree, lo: int, hi: int, acc: list[tuple[int, str]]) -> list[tuple[int, str]]:
    match ck:
        case AcrQuicWire__CkNode(l, k, v, r, _, _):
            acc1 = (acr_quic_wire__ck_range(r, lo, hi, acc) if (al_wrap((k + 1)) < hi) else acc)
            acc2 = (cons(cons(k, v), acc1) if ((k >= lo) and (k < hi)) else acc1)
            if (k > lo):
                return acr_quic_wire__ck_range(l, lo, hi, acc2)
            else:
                return acc2
        case _:
            return acc

# Total bytes buffered in a chunk tree.
def acr_quic_wire__ck_bytes(ck: AcrQuicWire__ChunkTree) -> int:
    match ck:
        case AcrQuicWire__CkNode(l, _, v, r, _, _):
            return al_wrap((al_len(v) + al_wrap((acr_quic_wire__ck_bytes(l) + acr_quic_wire__ck_bytes(r)))))
        case _:
            return 0

# Maximal sub-ranges of d (placed at off, ending at end) that the ascending buffered chunks cs leave
# uncovered from a onward, prepended to acc.
# local
def acr_quic_wire__gap_pieces(d: str, off: int, end: int, a: int, cs: list[tuple[int, str]], acc: list[tuple[int, str]]) -> list[tuple[int, str]]:
    if (cs is None):
        if (a < end):
            return cons(cons(a, al_sub(d, al_wrap((a - off)), al_wrap((end - off)))), acc)
        else:
            return acc
    else:
        k = head(head(cs))
        acc1 = (cons(cons(a, al_sub(d, al_wrap((a - off)), al_wrap((k - off)))), acc) if (a < k) else acc)
        return acr_quic_wire__gap_pieces(d, off, end, acr_quic_wire__imax(a, al_wrap((k + al_len(tail(head(cs)))))), tail(cs), acc1)

# Pieces of d at off that no buffered chunk covers yet. Only the chunk starting at or below off and the
# chunks starting inside the frame can overlap it, so this costs O(log n) plus the overlapped chunks.
# local
def acr_quic_wire__uncovered_pieces(ck: AcrQuicWire__ChunkTree, off: int, d: str) -> list[tuple[int, str]]:
    end = al_wrap((off + al_len(d)))
    p = acr_quic_wire__ck_floor(ck, off, None)
    a = (off if (p is None) else acr_quic_wire__imax(off, al_wrap((head(p) + al_len(tail(p))))))
    return acr_quic_wire__gap_pieces(d, off, end, a, acr_quic_wire__ck_range(ck, al_wrap((off + 1)), end, None), None)

# Store disjoint pieces in the chunk tree.
# local
def acr_quic_wire__put_pieces(ck: AcrQuicWire__ChunkTree, ps: list[tuple[int, str]]) -> AcrQuicWire__ChunkTree:
    if (ps is None):
        return ck
    else:
        return acr_quic_wire__put_pieces(acr_quic_wire__ck_put(ck, head(head(ps)), tail(head(ps))), tail(ps))

# Drop buffered chunks that start below end (newly covered by contiguous data), lowest first, returning
# (chunks . tail) where tail is the part of the one chunk that may straddle end.
# local
def acr_quic_wire__absorb(ck: AcrQuicWire__ChunkTree, end: int, tail_2: str) -> tuple[AcrQuicWire__ChunkTree, str]:
    m = acr_quic_wire__ck_min(ck)
    if (m is None):
        return cons(ck, tail_2)
    else:
        k = head(m)
        x = tail(m)
        if (k >= end):
            return cons(ck, tail_2)
        else:
            return acr_quic_wire__absorb(acr_quic_wire__ck_drop_min(ck), end, (al_sub(x, al_wrap((end - k)), al_len(x)) if (al_wrap((k + al_len(x))) > end) else tail_2))

# Pull buffered chunks that start exactly at the contiguous offset rxo (chunks are disjoint and above rxo).
# local
def acr_quic_wire__reasm_drain(ck: AcrQuicWire__ChunkTree, rxo: int, acc: list[str]) -> AcrQuicWire__RxIns:
    m = acr_quic_wire__ck_min(ck)
    if (m is None):
        return acr_quic_wire__make_rxins(ck, rxo, reverse(acc), True)
    elif (not al_num_eq(head(m), rxo)):
        return acr_quic_wire__make_rxins(ck, rxo, reverse(acc), True)
    else:
        return acr_quic_wire__reasm_drain(acr_quic_wire__ck_drop_min(ck), al_wrap((rxo + al_len(tail(m)))), cons(tail(m), acc))

# Insert data at off into a reassembly buffer whose contiguous prefix ends at rxo. Overlaps are
# trimmed on insert so buffered bytes never exceed the receive window, and at most cap chunks are
# held (ok nil when an insert would exceed it or off + len(d) would wrap past 2^60-1); empty data
# is a no-op so it never replaces a buffered chunk or spends the chunk cap. The ordered chunk tree
# keeps every frame, duplicates included, at O(log n) plus the chunks it overlaps, never a pass
# over every buffered chunk.
def acr_quic_wire__reasm_insert(chunks: AcrQuicWire__ChunkTree, rxo: int, off: int, d: str, cap: int) -> AcrQuicWire__RxIns:
    dlen = al_len(d)
    if ((off < 0) or (off > al_wrap((acr_quic_wire__vlq_ceiling() - dlen)))):
        return acr_quic_wire__make_rxins(chunks, rxo, None, None)
    else:
        end = al_wrap((off + dlen))
        if (al_num_eq(dlen, 0) or (end <= rxo)):
            return acr_quic_wire__make_rxins(chunks, rxo, None, True)
        elif (off <= rxo):
            head_2 = al_sub(d, al_wrap((rxo - off)), dlen)
            ab = acr_quic_wire__absorb(chunks, end, "")
            first = ([head_2] if al_num_eq(al_len(tail(ab)), 0) else [tail(ab), head_2])
            return acr_quic_wire__reasm_drain(head(ab), al_wrap((end + al_len(tail(ab)))), first)
        else:
            ps = acr_quic_wire__uncovered_pieces(chunks, off, d)
            if (ps is None):
                return acr_quic_wire__make_rxins(chunks, rxo, None, True)
            elif (al_wrap((acr_quic_wire__ck_count(chunks) + al_len(ps))) > cap):
                return acr_quic_wire__make_rxins(chunks, rxo, None, None)
            else:
                return acr_quic_wire__make_rxins(acr_quic_wire__put_pieces(chunks, ps), rxo, None, True)

# Total length of byte chunks.
def acr_quic_wire__chunks_len(xs: list[str], acc: int) -> int:
    if (xs is None):
        return acc
    else:
        return acr_quic_wire__chunks_len(tail(xs), al_wrap((acc + al_len(head(xs)))))

# Prepend xs onto acc in reverse (pushes in-order chunks onto a reversed queue).
def acr_quic_wire__rev_onto(xs: list[str], acc: list[str]) -> list[str]:
    if (xs is None):
        return acc
    else:
        return acr_quic_wire__rev_onto(tail(xs), cons(head(xs), acc))

# Encode one integer transport parameter.
def acr_quic_wire__tp_int(id: int, v: int) -> str:
    e = acr_quic_wire__vlq(v)
    return (acr_quic_wire__vlq(id) + acr_quic_wire__vlq(al_len(e)) + e)

# Encode one byte-string transport parameter.
def acr_quic_wire__tp_bytes(id: int, b: str) -> str:
    return (acr_quic_wire__vlq(id) + acr_quic_wire__vlq(al_len(b)) + b)

# Decode transport parameters into id -> raw value, rejecting duplicates and truncation.
def acr_quic_wire__decode_tp(s: str, off: int, acc: dict[int, str]) -> dict[int, str] | None:
    if (off >= al_len(s)):
        return acc
    elif (not al_truthy(acr_quic_wire__vlq_ok(s, off, al_len(s)))):
        return None
    else:
        id = acr_quic_wire__vlq_at(s, off)
        rs = acr_quic_wire__dec_lenbytes(s, al_wrap((off + acr_quic_wire__vlq_size_at(s, off))), al_len(s))
        if ((rs is None) or (id in acc)):
            return None
        else:
            return acr_quic_wire__decode_tp(s, tail(rs), map_put(acc, id, head(rs)))

# Integer transport parameter id, dflt when absent, or -1 when malformed.
# local
def acr_quic_wire__tp_get(m: dict[int, str], id: int, dflt: int) -> int:
    if (not (id in m)):
        return dflt
    else:
        raw = m.get(id)
        r = acr_quic_wire__vlq_decode(raw, 0)
        if ((not (r is None)) and al_num_eq(tail(r), al_len(raw))):
            return head(r)
        else:
            return -1

# Stream-count transport parameter (initial_max_streams_bidi/uni) clamped to max-stream-count, dflt when
# absent, or -1 when malformed or above the RFC 9000 Section 18.2 maximum 2^60.
# local
def acr_quic_wire__tp_stream_count(m: dict[int, str], id: int, dflt: int) -> int:
    if (not (id in m)):
        return dflt
    else:
        raw = m.get(id)
        r = acr_quic_wire__stream_count_at(raw, 0, al_len(raw))
        if ((not (r is None)) and al_num_eq(tail(r), al_len(raw))):
            return acr_quic_wire__imin(head(r), acr_quic_wire__max_stream_count())
        else:
            return -1

# Authenticate the peer's transport parameters (RFC 9000 Sections 7.3, 18.2) and fold its limits into fl,
# or nil on any violation: a client must not send server-only parameters (0x00, 0x02, 0x0d, 0x10),
# 0x02 (stateless_reset_token) must be 16 bytes, 0x0d (preferred_address) must be 41 + cid_len (cid_len <= 20),
# and without Retry neither side sends 0x10.
def acr_quic_wire__peer_tp_flow(m: dict[int, str], fl: AcrQuicWire__QFlow, client: bool, dcid: str, odcid: str) -> AcrQuicWire__QFlow | None:
    idle = acr_quic_wire__tp_get(m, 1, 0)
    udp = acr_quic_wire__tp_get(m, 3, 65527)
    md = acr_quic_wire__tp_get(m, 4, 0)
    bl = acr_quic_wire__tp_get(m, 5, 0)
    br = acr_quic_wire__tp_get(m, 6, 0)
    uni = acr_quic_wire__tp_get(m, 7, 0)
    mb = acr_quic_wire__tp_stream_count(m, 8, 0)
    mu = acr_quic_wire__tp_stream_count(m, 9, 0)
    ade = acr_quic_wire__tp_get(m, 10, 3)
    mad = acr_quic_wire__tp_get(m, 11, 25)
    acl = acr_quic_wire__tp_get(m, 14, 2)
    mig_bad = (al_bool((12 in m)) and al_bool((not al_num_eq(al_len(m.get(12)), 0))))
    srt_bad = (al_bool((2 in m)) and al_bool((not al_num_eq(al_len(m.get(2)), 16))))
    pa_bad = (
        (
            lambda pa:
                (
                    True
                    if (al_len(pa) < 41)
                    else (
                        lambda cl:
                            (al_bool((cl > 20)) or al_bool((not al_num_eq(al_len(pa), al_wrap((41 + cl))))))
                    )(al_at(pa, 24))
                )
        )(m.get(13))
        if (13 in m)
        else None
    )
    cid_ok = (al_bool((15 in m)) and al_equal(m.get(15), dcid))
    odcid_ok = (al_bool((not al_truthy(client))) or (al_bool((0 in m)) and al_equal(m.get(0), odcid)))
    role_ok = (
        al_bool((not (16 in m)))
        if al_truthy(client)
        else al_bool((not ((0 in m) or (2 in m) or (13 in m) or (16 in m))))
    )
    bad = (
        mig_bad
        if al_truthy(mig_bad)
        else (
            srt_bad
            if al_truthy(srt_bad)
            else (
                pa_bad
                if al_truthy(pa_bad)
                else (
                    al_bool((idle < 0)) or
                    (
                        al_bool((udp < 1200)) or
                        (
                            al_bool((md < 0)) or
                            (
                                al_bool((bl < 0)) or
                                (
                                    al_bool((br < 0)) or
                                    (
                                        al_bool((uni < 0)) or
                                        (
                                            al_bool((mb < 0)) or
                                            (
                                                al_bool((mu < 0)) or
                                                (
                                                    al_bool((ade < 0)) or
                                                    (al_bool((ade > 20)) or (al_bool((mad < 0)) or (al_bool((mad >= 16384)) or al_bool((acl < 2)))))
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
    if (al_truthy(bad) or
        (not al_truthy(cid_ok)) or
        (not al_truthy(odcid_ok)) or
        (not al_truthy(role_ok))):
        return None
    else:
        return acr_quic_wire__qflow_with_peer_max_udp(
            acr_quic_wire__qflow_with_peer_no_mig(
                acr_quic_wire__qflow_with_peer_acl(
                    acr_quic_wire__qflow_with_peer_max_uni(
                        acr_quic_wire__qflow_with_peer_max_bidi(
                            acr_quic_wire__qflow_with_peer_sd_uni(
                                acr_quic_wire__qflow_with_peer_sd_br(
                                    acr_quic_wire__qflow_with_peer_sd_bl(acr_quic_wire__qflow_with_peer_max_data(fl, md), bl),
                                    br
                                ),
                                uni
                            ),
                            mb
                        ),
                        mu
                    ),
                    acl
                ),
                al_bool((12 in m))
            ),
            acr_quic_wire__imin(1452, udp)
        )

# Frame one handshake message as type, 24-bit length and body.
def acr_quic_wire__hs_wrap(mt: int, body: str) -> str:
    return (acr_quic_wire__b1(mt) + acr_quic_wire__be24(al_len(body)) + body)

# TLS 1.3 handshake secrets (hs-secret c-hs s-hs) from the (EC)DHE secret and hello transcript hash; a 48-byte
# hash selects the TLS_AES_256_GCM_SHA384 schedule (HKDF-SHA384, 48-byte secrets), any other SHA-256.
def acr_quic_wire__hs_secrets(shared: str, th: str) -> list[str]:
    hl = (48 if al_num_eq(al_len(th), 48) else 32)
    z = acr_quic_wire__zeros(hl)
    early = tc.hkdf_extract_h(hl, z, z)
    hs = tc.hkdf_extract_h(hl, tc.derive_secret_h(hl, early, "derived", ""), shared)
    return [
        hs,
        tc.hkdf_expand_label_h(hl, hs, "c hs traffic", th, hl),
        tc.hkdf_expand_label_h(hl, hs, "s hs traffic", th, hl)
    ]

# TLS 1.3 application secrets (c-ap . s-ap) from the handshake secret and full transcript hash (SHA-384 when the
# hash is 48 bytes).
def acr_quic_wire__ap_secrets(hs: str, th: str) -> tuple[str, str]:
    hl = (48 if al_num_eq(al_len(th), 48) else 32)
    master = tc.hkdf_extract_h(hl, tc.derive_secret_h(hl, hs, "derived", ""), acr_quic_wire__zeros(hl))
    return cons(
        tc.hkdf_expand_label_h(hl, master, "c ap traffic", th, hl),
        tc.hkdf_expand_label_h(hl, master, "s ap traffic", th, hl)
    )

# Finished verify_data: HMAC of the transcript hash under the finished key of base (HMAC-SHA384 for a 48-byte
# SHA-384 traffic secret, else HMAC-SHA256).
def acr_quic_wire__finished_mac(base: str, th: str) -> str:
    return tc.tls13_finished_verify(base, th)

# TLS 1.3 CertificateVerify signed content for the server.
def acr_quic_wire__cv_content(th: str) -> str:
    return (acr_quic_wire__rep_loop(64, " ", None) + "TLS 1.3, server CertificateVerify" + acr_quic_wire__b1(0) + th)

# Encode ALPN as a one-byte length prefix and the protocol name.
def acr_quic_wire__alpn_bytes(alpn: str) -> str:
    return (acr_quic_wire__b1(al_len(alpn)) + alpn)

# Height of a sent-packet tree (0 when empty).
# local
def acr_quic_wire__sn_height[F](st: AcrQuicWire__SentTree[F]) -> int:
    match st:
        case AcrQuicWire__SnNode(_, _, _, h, _, _):
            return h
        case _:
            return 0

# Number of in-flight packets in a sent-packet tree, cached in every node.
def acr_quic_wire__sn_count[F](st: AcrQuicWire__SentTree[F]) -> int:
    match st:
        case AcrQuicWire__SnNode(_, _, _, _, n, _):
            return n
        case _:
            return 0

# Latest send time in a sent-packet tree, cached in every node; never below -1, the empty tree's value.
def acr_quic_wire__sn_tmax[F](st: AcrQuicWire__SentTree[F]) -> int:
    match st:
        case AcrQuicWire__SnNode(_, _, _, _, _, tm):
            return tm
        case _:
            return -1

# Node over two subtrees with its cached height, packet count and latest send time (at least -1). Reads
# each child's cached fields with one match instead of six accessor calls: this is the SentTree hot path.
# local
def acr_quic_wire__sn_node[F](l: AcrQuicWire__SentTree[F], p: AcrQuicWire__QSent[F], r: AcrQuicWire__SentTree[F]) -> AcrQuicWire__SentTree[F]:
    tp = acr_quic_wire__qsent_time(p)
    match l:
        case AcrQuicWire__SnNode(_, _, _, hl, nl, tl):
            t1 = (tp if (tp > tl) else tl)
            match r:
                case AcrQuicWire__SnNode(_, _, _, hr, nr, tr):
                    return AcrQuicWire__SnNode(
                        l,
                        p,
                        r,
                        al_wrap((1 + (hl if (hl > hr) else hr))),
                        al_wrap((1 + al_wrap((nl + nr)))),
                        (t1 if (t1 > tr) else tr)
                    )
                case _:
                    return AcrQuicWire__SnNode(l, p, r, al_wrap((1 + hl)), al_wrap((1 + nl)), t1)
        case _:
            match r:
                case AcrQuicWire__SnNode(_, _, _, hr, nr, tr):
                    return AcrQuicWire__SnNode(l, p, r, al_wrap((1 + hr)), al_wrap((1 + nr)), (tp if (tp > tr) else tr))
                case _:
                    return AcrQuicWire__SnNode(l, p, r, 1, 1, (tp if (tp > -1) else -1))

# Node over subtrees whose heights differ by at most 2, rotated back into AVL balance.
# local
def acr_quic_wire__sn_balance[F](l: AcrQuicWire__SentTree[F], p: AcrQuicWire__QSent[F], r: AcrQuicWire__SentTree[F]) -> AcrQuicWire__SentTree[F]:
    hl = (lambda __xar_m: ((lambda h: h)(__xar_m.h) if isinstance(__xar_m, AcrQuicWire__SnNode) else 0))(l)
    hr = (lambda __xar_m: ((lambda h: h)(__xar_m.h) if isinstance(__xar_m, AcrQuicWire__SnNode) else 0))(r)
    if (hl > al_wrap((hr + 1))):
        match l:
            case AcrQuicWire__SnNode(ll, lp, lr, _, _, _):
                if (acr_quic_wire__sn_height(ll) >= acr_quic_wire__sn_height(lr)):
                    return acr_quic_wire__sn_node(ll, lp, acr_quic_wire__sn_node(lr, p, r))
                else:
                    match lr:
                        case AcrQuicWire__SnNode(ml, mp, mr, _, _, _):
                            return acr_quic_wire__sn_node(acr_quic_wire__sn_node(ll, lp, ml), mp, acr_quic_wire__sn_node(mr, p, r))
                        case _:
                            return acr_quic_wire__sn_node(l, p, r)
            case _:
                return acr_quic_wire__sn_node(l, p, r)
    elif (hr > al_wrap((hl + 1))):
        match r:
            case AcrQuicWire__SnNode(rl, rp, rr, _, _, _):
                if (acr_quic_wire__sn_height(rr) >= acr_quic_wire__sn_height(rl)):
                    return acr_quic_wire__sn_node(acr_quic_wire__sn_node(l, p, rl), rp, rr)
                else:
                    match rl:
                        case AcrQuicWire__SnNode(ml, mp, mr, _, _, _):
                            return acr_quic_wire__sn_node(acr_quic_wire__sn_node(l, p, ml), mp, acr_quic_wire__sn_node(mr, rp, rr))
                        case _:
                            return acr_quic_wire__sn_node(l, p, r)
            case _:
                return acr_quic_wire__sn_node(l, p, r)
    else:
        return acr_quic_wire__sn_node(l, p, r)

# Insert packet p (replacing an entry with the same packet number).
def acr_quic_wire__sn_put[F](st: AcrQuicWire__SentTree[F], p: AcrQuicWire__QSent[F]) -> AcrQuicWire__SentTree[F]:
    match st:
        case AcrQuicWire__SnNode(l, q, r, _, _, _):
            if (acr_quic_wire__qsent_pn(p) < acr_quic_wire__qsent_pn(q)):
                return acr_quic_wire__sn_balance(acr_quic_wire__sn_put(l, p), q, r)
            elif (acr_quic_wire__qsent_pn(p) > acr_quic_wire__qsent_pn(q)):
                return acr_quic_wire__sn_balance(l, q, acr_quic_wire__sn_put(r, p))
            else:
                return acr_quic_wire__sn_node(l, p, r)
        case _:
            return acr_quic_wire__sn_node(AcrQuicWire__SnTip(), p, AcrQuicWire__SnTip())

# In-flight packet pn, or nil.
def acr_quic_wire__sn_get[F](st: AcrQuicWire__SentTree[F], pn: int) -> AcrQuicWire__QSent[F] | None:
    match st:
        case AcrQuicWire__SnNode(l, q, r, _, _, _):
            if (pn < acr_quic_wire__qsent_pn(q)):
                return acr_quic_wire__sn_get(l, pn)
            elif (pn > acr_quic_wire__qsent_pn(q)):
                return acr_quic_wire__sn_get(r, pn)
            else:
                return q
        case _:
            return None

# Oldest (lowest numbered) in-flight packet, or nil when the tree is empty.
def acr_quic_wire__sn_min[F](st: AcrQuicWire__SentTree[F]) -> AcrQuicWire__QSent[F] | None:
    match st:
        case AcrQuicWire__SnNode(l, q, _, _, _, _):
            if al_num_eq(acr_quic_wire__sn_count(l), 0):
                return q
            else:
                return acr_quic_wire__sn_min(l)
        case _:
            return None

# Tree without its lowest numbered packet.
def acr_quic_wire__sn_drop_min[F](st: AcrQuicWire__SentTree[F]) -> AcrQuicWire__SentTree[F]:
    match st:
        case AcrQuicWire__SnNode(l, q, r, _, _, _):
            if al_num_eq(acr_quic_wire__sn_count(l), 0):
                return r
            else:
                return acr_quic_wire__sn_balance(acr_quic_wire__sn_drop_min(l), q, r)
        case _:
            return st

# Tree without packet pn (unchanged when pn is not in flight).
def acr_quic_wire__sn_del[F](st: AcrQuicWire__SentTree[F], pn: int) -> AcrQuicWire__SentTree[F]:
    match st:
        case AcrQuicWire__SnNode(l, q, r, _, _, _):
            if (pn < acr_quic_wire__qsent_pn(q)):
                return acr_quic_wire__sn_balance(acr_quic_wire__sn_del(l, pn), q, r)
            elif (pn > acr_quic_wire__qsent_pn(q)):
                return acr_quic_wire__sn_balance(l, q, acr_quic_wire__sn_del(r, pn))
            else:
                m = acr_quic_wire__sn_min(r)
                if (m is None):
                    return l
                else:
                    return acr_quic_wire__sn_balance(l, m, acr_quic_wire__sn_drop_min(r))
        case _:
            return st

# Join l, p and r, where every packet of l is numbered below p and every packet of r above it, into one
# AVL tree in O(|height l - height r|) by descending the taller side's inner spine.
# local
def acr_quic_wire__sn_join3[F](l: AcrQuicWire__SentTree[F], p: AcrQuicWire__QSent[F], r: AcrQuicWire__SentTree[F]) -> AcrQuicWire__SentTree[F]:
    hl = acr_quic_wire__sn_height(l)
    hr = acr_quic_wire__sn_height(r)
    if (hl > al_wrap((hr + 1))):
        match l:
            case AcrQuicWire__SnNode(ll, lp, lr, _, _, _):
                return acr_quic_wire__sn_balance(ll, lp, acr_quic_wire__sn_join3(lr, p, r))
            case _:
                return acr_quic_wire__sn_node(l, p, r)
    elif (hr > al_wrap((hl + 1))):
        match r:
            case AcrQuicWire__SnNode(rl, rp, rr, _, _, _):
                return acr_quic_wire__sn_balance(acr_quic_wire__sn_join3(l, p, rl), rp, rr)
            case _:
                return acr_quic_wire__sn_node(l, p, r)
    else:
        return acr_quic_wire__sn_node(l, p, r)

# Join two trees where every packet of l is numbered below every packet of r (r itself when l is empty, so the
# right boundary of a cut stays O(log n)).
# local
def acr_quic_wire__sn_join2[F](l: AcrQuicWire__SentTree[F], r: AcrQuicWire__SentTree[F]) -> AcrQuicWire__SentTree[F]:
    match l:
        case AcrQuicWire__SnNode(_, _, _, _, _, _):
            m = acr_quic_wire__sn_min(r)
            if (m is None):
                return l
            else:
                return acr_quic_wire__sn_join3(l, m, acr_quic_wire__sn_drop_min(r))
        case _:
            return r

# Tree without packets numbered in [lo, hi], where every packet of st is numbered in [a, b]: a subtree inside the
# range drops whole, so a range costs O(log n) rebuilds however many packets it removes (st itself when none).
# local
def acr_quic_wire__sn_cut[F](st: AcrQuicWire__SentTree[F], lo: int, hi: int, a: int, b: int) -> AcrQuicWire__SentTree[F]:
    match st:
        case AcrQuicWire__SnNode(l, q, r, _, _, _):
            k = acr_quic_wire__qsent_pn(q)
            lb = (al_wrap((k - 1)) if (k > a) else k)
            rb = (al_wrap((k + 1)) if (k < b) else k)
            if ((a >= lo) and (b <= hi)):
                return AcrQuicWire__SnTip()
            elif (k < lo):
                r2 = acr_quic_wire__sn_cut(r, lo, hi, rb, b)
                if al_eq(r2, r):
                    return st
                else:
                    return acr_quic_wire__sn_join3(l, q, r2)
            elif (k > hi):
                l2 = acr_quic_wire__sn_cut(l, lo, hi, a, lb)
                if al_eq(l2, l):
                    return st
                else:
                    return acr_quic_wire__sn_join3(l2, q, r)
            else:
                return acr_quic_wire__sn_join2(acr_quic_wire__sn_cut(l, lo, hi, a, lb), acr_quic_wire__sn_cut(r, lo, hi, rb, b))
        case _:
            return st

# Tree without every packet that any (hi . lo) range of rs acknowledges: exactly the packets acked-packets
# returns for rs, removed one range at a time instead of one O(log n) delete per acknowledged packet.
def acr_quic_wire__sn_del_acked[F](st: AcrQuicWire__SentTree[F], rs: list[tuple[int, int]]) -> AcrQuicWire__SentTree[F]:
    if (rs is None):
        return st
    else:
        return acr_quic_wire__sn_del_acked(acr_quic_wire__sn_cut(st, tail(head(rs)), head(head(rs)), -1152921504606846976, 1152921504606846975), tail(rs))

# Packets numbered in [lo, hi] in descending packet number order, prepended to acc: O(log n) plus the
# packets returned.
def acr_quic_wire__sn_range_desc[F](st: AcrQuicWire__SentTree[F], lo: int, hi: int, acc: list[AcrQuicWire__QSent[F]]) -> list[AcrQuicWire__QSent[F]]:
    match st:
        case AcrQuicWire__SnNode(l, q, r, _, _, _):
            k = acr_quic_wire__qsent_pn(q)
            acc1 = (acr_quic_wire__sn_range_desc(l, lo, hi, acc) if (k > lo) else acc)
            acc2 = (cons(q, acc1) if ((k >= lo) and (k <= hi)) else acc1)
            if (k < hi):
                return acr_quic_wire__sn_range_desc(r, lo, hi, acc2)
            else:
                return acc2
        case _:
            return acc

# Every in-flight packet in descending packet number order, prepended to acc.
def acr_quic_wire__sn_all[F](st: AcrQuicWire__SentTree[F], acc: list[AcrQuicWire__QSent[F]]) -> list[AcrQuicWire__QSent[F]]:
    match st:
        case AcrQuicWire__SnNode(l, q, r, _, _, _):
            return acr_quic_wire__sn_all(r, cons(q, acr_quic_wire__sn_all(l, acc)))
        case _:
            return acc

# Time-threshold loss delay: 9/8 of the larger RTT estimate without 61-bit multiply or add wrap, at least 1 ms.
def acr_quic_wire__loss_delay(cc: AcrQuicWire__QCong) -> int:
    r = acr_quic_wire__imax(0, acr_quic_wire__imax(acr_quic_wire__qcong_srtt(cc), acr_quic_wire__qcong_latest(cc)))
    return acr_quic_wire__imax(1000000, acr_quic_wire__fx_sat_add(r, al_wrap((r // 8))))

# Probe timeout period for space i, before exponential backoff (saturating 61-bit ns math).
def acr_quic_wire__pto_period(cc: AcrQuicWire__QCong, i: int) -> int:
    return acr_quic_wire__fx_sat_add(acr_quic_wire__imax(0, acr_quic_wire__qcong_srtt(cc)), acr_quic_wire__fx_sat_add(acr_quic_wire__imax(acr_quic_wire__fx_sat_mul_pos(4, acr_quic_wire__imax(0, acr_quic_wire__qcong_rttvar(cc))), 1000000), (5000000 if al_num_eq(i, 2) else 0)))

# Fold an RTT sample into the smoothed estimates (RFC 9002 Section 5.3) without 61-bit multiply wrap.
def acr_quic_wire__rtt_update(cc: AcrQuicWire__QCong, sample: int) -> AcrQuicWire__QCong:
    s = acr_quic_wire__imax(sample, 1000)
    if al_num_eq(acr_quic_wire__qcong_latest(cc), 0):
        return acr_quic_wire__qcong_with_latest(
            acr_quic_wire__qcong_with_rttvar(acr_quic_wire__qcong_with_srtt(cc, s), al_wrap((s // 2))),
            s
        )
    else:
        srtt = acr_quic_wire__qcong_srtt(cc)
        rv = acr_quic_wire__qcong_rttvar(cc)
        diff = (al_wrap((srtt - s)) if (srtt >= s) else al_wrap((s - srtt)))
        rv34 = al_wrap((al_wrap((al_wrap((rv // 4)) * 3)) + al_wrap((al_wrap(((rv & 3) * 3)) // 4))))
        var = al_wrap((rv34 + al_wrap((diff // 4))))
        sr78 = al_wrap((al_wrap((al_wrap((srtt // 8)) * 7)) + al_wrap((al_wrap(((srtt & 7) * 7)) // 8))))
        return acr_quic_wire__qcong_with_latest(
            acr_quic_wire__qcong_with_rttvar(
                acr_quic_wire__qcong_with_srtt(cc, al_wrap((sr78 + al_wrap((s // 8))))),
                var
            ),
            s
        )

# NewReno growth for one acknowledged packet: slow start below ssthresh, else congestion avoidance.
def acr_quic_wire__cc_on_ack[F](cc: AcrQuicWire__QCong, p: AcrQuicWire__QSent[F]) -> AcrQuicWire__QCong:
    sz = acr_quic_wire__imax(0, acr_quic_wire__qsent_size(p))
    cw = acr_quic_wire__imax(1, acr_quic_wire__qcong_cwnd(cc))
    bif = acr_quic_wire__qcong_with_bif(
        cc,
        acr_quic_wire__imax(0, acr_quic_wire__fx_sat_sub(acr_quic_wire__qcong_bif(cc), sz))
    )
    if (acr_quic_wire__qsent_time(p) <= acr_quic_wire__qcong_recovery(cc)):
        return bif
    elif (acr_quic_wire__qcong_cwnd(cc) < acr_quic_wire__qcong_ssthresh(cc)):
        return acr_quic_wire__qcong_with_cwnd(bif, acr_quic_wire__fx_sat_add(cw, sz))
    else:
        inc = (
            al_wrap((al_wrap((1200 * sz)) // cw))
            if (sz <= al_wrap((1152921504606846975 // 1200)))
            else acr_quic_wire__fx_sat_mul_pos(1200, al_wrap((sz // cw)))
        )
        return acr_quic_wire__qcong_with_cwnd(bif, acr_quic_wire__fx_sat_add(cw, acr_quic_wire__imax(1, inc)))

# NewReno congestion event: halve the window once per recovery period.
def acr_quic_wire__cc_on_loss(cc: AcrQuicWire__QCong, sent_time: int, now: int) -> AcrQuicWire__QCong:
    if (sent_time <= acr_quic_wire__qcong_recovery(cc)):
        return cc
    else:
        half = acr_quic_wire__imax(2400, al_wrap((acr_quic_wire__qcong_cwnd(cc) // 2)))
        return acr_quic_wire__qcong_with_cwnd(
            acr_quic_wire__qcong_with_ssthresh(acr_quic_wire__qcong_with_recovery(cc, now), half),
            half
        )

# True when every range of rs is non-empty and lies strictly below the range before it, as in every
# decoded ACK frame, so no packet number falls in two ranges.
# local
def acr_quic_wire__ranges_descending(rs: list[tuple[int, int]]) -> bool:
    if (rs is None):
        return True
    else:
        return acr_quic_wire__ranges_desc_loop(tail(rs), head(rs))

# ranges-descending step: prev is the range before rs.
# local
def acr_quic_wire__ranges_desc_loop(rs: list[tuple[int, int]], prev: tuple[int, int]) -> bool:
    if (prev[1] > prev[0]):
        return None
    elif (rs is None):
        return True
    elif (head(rs)[0] >= prev[1]):
        return None
    else:
        return acr_quic_wire__ranges_desc_loop(tail(rs), head(rs))

# In-flight packets of ps (ascending) inside any range of rs, prepended to acc (so in descending order).
# local
def acr_quic_wire__acked_scan[F](ps: list[AcrQuicWire__QSent[F]], rs: list[tuple[int, int]], acc: list[AcrQuicWire__QSent[F]]) -> list[AcrQuicWire__QSent[F]]:
    if (ps is None):
        return acc
    else:
        return acr_quic_wire__acked_scan(tail(ps), rs, (
            cons(head(ps), acc)
            if al_truthy(acr_quic_wire__in_ranges(rs, acr_quic_wire__qsent_pn(head(ps))))
            else acc
        ))

# In-flight packets of the ascending disjoint ranges rs, each range prepended to acc in descending order.
# local
def acr_quic_wire__acked_ranges_loop[F](sent: AcrQuicWire__SentTree[F], rs: list[tuple[int, int]], acc: list[AcrQuicWire__QSent[F]]) -> list[AcrQuicWire__QSent[F]]:
    if (rs is None):
        return acc
    else:
        return acr_quic_wire__acked_ranges_loop(sent, tail(rs), acr_quic_wire__sn_range_desc(sent, tail(head(rs)), head(head(rs)), acc))

# In-flight packets the ACK ranges cover, in descending packet number order. Decoded ranges are disjoint
# and descending, so each costs one O(log n) range query plus the packets it acknowledges, never a pass
# over every packet in flight; any other range list (built only by local callers) is scanned in full.
def acr_quic_wire__acked_packets[F](sent: AcrQuicWire__SentTree[F], rs: list[tuple[int, int]]) -> list[AcrQuicWire__QSent[F]]:
    if al_truthy(acr_quic_wire__ranges_descending(rs)):
        return acr_quic_wire__acked_ranges_loop(sent, reverse(rs), None)
    else:
        return acr_quic_wire__acked_scan(reverse(acr_quic_wire__sn_all(sent, None)), rs, None)

# Packets of ps (in flight, numbered below la, descending) that cross the packet or time threshold, in
# the same order.
def acr_quic_wire__lost_packets[F](ps: list[AcrQuicWire__QSent[F]], la: int, cutoff: int, acc: list[AcrQuicWire__QSent[F]]) -> list[AcrQuicWire__QSent[F]]:
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        return acr_quic_wire__lost_packets(tail(ps), la, cutoff, (
            cons(p, acc)
            if ((al_wrap((la - acr_quic_wire__qsent_pn(p))) >= 3) or (acr_quic_wire__qsent_time(p) <= cutoff))
            else acc
        ))

# Earliest non-negative deadline of ps (send time plus delay, saturating), else best.
def acr_quic_wire__loss_deadline_loop[F](ps: list[AcrQuicWire__QSent[F]], delay: int, best: int) -> int:
    if (ps is None):
        return best
    else:
        dl = acr_quic_wire__fx_sat_add(acr_quic_wire__qsent_time(head(ps)), acr_quic_wire__imax(0, delay))
        return acr_quic_wire__loss_deadline_loop(tail(ps), delay, (dl if ((dl >= 0) and ((best < 0) or (dl < best))) else best))

# Minimum of two deadlines where -1 means none.
def acr_quic_wire__dl_min(a: int, b: int) -> int:
    if (a < 0):
        return b
    elif (b < 0):
        return a
    elif (a < b):
        return a
    else:
        return b

# True for unidirectional stream ids.
def acr_quic_wire__uni_sid(sid: int) -> bool:
    return al_bool(al_num_eq((sid & 2), 2))

# True when a stream has bytes or a FIN waiting to be sent.
def acr_quic_wire__stream_sendable(st: AcrQuicWire__QStream) -> bool:
    return (
        (
            True
            if (acr_quic_wire__qstream_tx_unsent(st) > 0)
            else (
                al_bool((not al_truthy(acr_quic_wire__qstream_tx_fin_sent(st))))
                if al_truthy(acr_quic_wire__qstream_tx_fin(st))
                else None
            )
        )
        if (not al_truthy(acr_quic_wire__qstream_tx_reset(st)))
        else None
    )

# True once every queued byte and the FIN have been sent (RFC 9000 Section 3.1 "Data Sent" or later).
def acr_quic_wire__stream_tx_done(st: AcrQuicWire__QStream) -> bool:
    return (
        al_bool(al_num_eq(acr_quic_wire__qstream_tx_unsent(st), 0))
        if al_truthy(acr_quic_wire__qstream_tx_fin_sent(st))
        else None
    )

# Remove sid from a pending accept queue, so a collected stream never stays queued and the queue
# stays bounded by the live stream map (itself bounded by MAX_STREAMS).
def acr_quic_wire__drop_sid(xs: list[int], sid: int, acc: list[int]) -> list[int]:
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(head(xs), sid):
        return acr_quic_wire__drop_sid(tail(xs), sid, acc)
    else:
        return acr_quic_wire__drop_sid(tail(xs), sid, cons(head(xs), acc))

# Most PATH_RESPONSE frames queued at once; further PATH_CHALLENGEs are dropped until one is sent.
def acr_quic_wire__max_path_resps() -> int:
    return 8

# Sum of the packet numbers of ps.
def acr_quic_wire__pn_sum[F](ps: list[AcrQuicWire__QSent[F]], acc: int) -> int:
    if (ps is None):
        return acc
    else:
        return acr_quic_wire__pn_sum(tail(ps), al_wrap((acc + acr_quic_wire__qsent_pn(head(ps)))))

# Largest protected packet the send path builds (padded Initial with a 20-byte DCID), used to keep
# the anti-amplification check conservative.
def acr_quic_wire__max_pkt() -> int:
    return 1300

# Absolute deadline tmo milliseconds after now (saturates at 2^60 - 1 instead of wrapping).
def acr_quic_wire__deadline_after(now: int, tmo: int) -> int:
    return acr_quic_wire__fx_sat_add(now, acr_quic_wire__fx_sat_mul_pos(acr_quic_wire__imax(0, tmo), 1000000))

# Most concurrently live server connections per listener.
def acr_quic_wire__max_server_conns() -> int:
    return 512

# Destination connection ID of a datagram's first packet, or "".
def acr_quic_wire__dgram_dcid(d: str) -> str:
    if (al_len(d) < 9):
        return ""
    elif al_num_eq((al_at(d, 0) & 128), 0):
        return al_sub(d, 1, 9)
    elif (al_wrap((6 + al_at(d, 5))) > al_len(d)):
        return ""
    else:
        return al_sub(d, 6, al_wrap((6 + al_at(d, 5))))

# Unique tag for correlating one call with its reply.
# !caps: !io
def acr_quic_wire__call_tag() -> int:
    return sys_time_ns()

# Minimal encoded size of v in bytes (1, 2, 4 or 8).
def acr_quic_wire__vlq_len(v: int) -> int:
    if (v < 64):
        return 1
    elif (v < 16384):
        return 2
    elif (v < 1073741824):
        return 4
    else:
        return 8

# Decode a minimally encoded varint at off as (value . next-offset), or nil.
def acr_quic_wire__vlq_decode_min(s: str, off: int) -> tuple[int, int] | None:
    if (al_truthy(acr_quic_wire__vlq_ok(s, off, al_len(s))) and
        al_num_eq(acr_quic_wire__vlq_size_at(s, off), acr_quic_wire__vlq_len(acr_quic_wire__vlq_at(s, off)))):
        return cons(acr_quic_wire__vlq_at(s, off), al_wrap((off + acr_quic_wire__vlq_size_at(s, off))))
    else:
        return None

# Bytes needed to encode pn so the peer can recover it given our largest acknowledged packet.
def acr_quic_wire__pn_encode_len(pn: int, largest_acked: int) -> int:
    num = (
        acr_quic_wire__fx_sat_add(acr_quic_wire__imax(0, pn), 1)
        if (largest_acked < 0)
        else acr_quic_wire__imax(0, acr_quic_wire__fx_sat_sub(pn, largest_acked))
    )
    if (num < 128):
        return 1
    elif (num < 32768):
        return 2
    elif (num < 8388608):
        return 3
    else:
        return 4

# Recover a full packet number from its truncated nbits encoding (RFC 9000 Appendix A.3).
def acr_quic_wire__pn_decode(largest: int, truncated: int, nbits: int) -> int:
    expected = (0 if (largest < 0) else (acr_quic_wire__vlq_ceiling() if (largest >= acr_quic_wire__vlq_ceiling()) else al_wrap((largest + 1))))
    win = al_wrap((1 << (acr_quic_wire__imax(1, acr_quic_wire__imin(32, nbits)) & 63)))
    hwin = (win >> 1)
    mask = al_wrap((win - 1))
    cand = (al_wrap((expected - (expected & mask))) | (truncated & mask))
    if ((cand <= al_wrap((expected - hwin))) and
        (cand < al_wrap((acr_quic_wire__vlq_ceiling() - win)))):
        return al_wrap((cand + win))
    elif ((al_wrap((cand - hwin)) > expected) and (cand >= win)):
        return al_wrap((cand - win))
    else:
        return cand

# Record pn in the received ranges (keeping the 32 most recent) and raise the replay floor past evicted ranges.
def acr_quic_wire__pn_window_add(rs: list[tuple[int, int]], floor: int, pn: int) -> tuple[list[tuple[int, int]], int]:
    all = acr_quic_wire__ranges_add_loop(rs, pn, None)
    gone = acr_quic_wire__drop_ranges(all, 32)
    return cons(
        acr_quic_wire__take_ranges(all, 32, None),
        (floor if (gone is None) else acr_quic_wire__imax(floor, al_wrap((head(head(gone)) + 1))))
    )

# True when pn was already received or lies below the replay floor.
def acr_quic_wire__pn_window_dup(rs: list[tuple[int, int]], floor: int, pn: int) -> bool:
    return (True if (pn < floor) else acr_quic_wire__ranges_has(rs, pn))

# Parsed raw QUIC header fields before wrapping in QHdr.
@dataclass(frozen=True)
class AcrQuicWire__HdrRaw:
    long: bool
    ptype: int
    dcid: str
    scid: str
    token: str
    pnoff: int
    end: int

# Parse the invariant and version 1 header fields of the first packet in s.
def acr_quic_wire__parse_hdr_raw(s: str, short_dcid_len: int) -> AcrQuicWire__HdrRaw | None:
    n = al_len(s)
    if (n < 1):
        return None
    elif al_num_eq((al_at(s, 0) & 64), 0):
        return None
    elif al_num_eq((al_at(s, 0) & 128), 0):
        if ((short_dcid_len < 0) or (short_dcid_len > 20) or (n < al_wrap((1 + short_dcid_len)))):
            return None
        else:
            return acr_quic_wire__make_hdrraw(
                None,
                3,
                al_sub(s, 1, al_wrap((1 + short_dcid_len))),
                "",
                "",
                al_wrap((1 + short_dcid_len)),
                n
            )
    elif ((n < 7) or (not al_num_eq(acr_quic_wire__rd32(s, 1), 1))):
        return None
    else:
        ptype = ((al_at(s, 0) >> 4) & 3)
        dl = al_at(s, 5)
        p1 = al_wrap((6 + dl))
        if ((dl > 20) or (p1 >= n) or al_num_eq(ptype, 3)):
            return None
        else:
            sl = al_at(s, p1)
            p2 = al_wrap((al_wrap((p1 + 1)) + sl))
            if ((sl > 20) or (p2 > n)):
                return None
            else:
                tk = (acr_quic_wire__dec_lenbytes(s, p2, n) if al_num_eq(ptype, 0) else cons("", p2))
                if ((tk is None) or (not al_truthy(acr_quic_wire__vlq_ok(s, tail(tk), n)))):
                    return None
                else:
                    plen = acr_quic_wire__vlq_at(s, tail(tk))
                    pnoff = al_wrap((tail(tk) + acr_quic_wire__vlq_size_at(s, tail(tk))))
                    if ((plen < 0) or (plen > al_wrap((n - pnoff)))):
                        return None
                    else:
                        return acr_quic_wire__make_hdrraw(
                            True,
                            ptype,
                            al_sub(s, 6, p1),
                            al_sub(s, al_wrap((p1 + 1)), p2),
                            head(tk),
                            pnoff,
                            al_wrap((pnoff + plen))
                        )

# Keys of map m whose value equals target.
def acr_quic_wire__map_keys_for[V](m: dict[str, V], ks: list[str], target: V, acc: list[str]) -> list[str]:
    if (ks is None):
        return acc
    elif al_equal(m.get(head(ks)), target):
        return acr_quic_wire__map_keys_for(m, tail(ks), target, cons(head(ks), acc))
    else:
        return acr_quic_wire__map_keys_for(m, tail(ks), target, acc)

# Remove all entries equal to target from xs, preserving order.
def acr_quic_wire__list_drop_eq[V](xs: list[V], target: V, acc: list[V]) -> list[V]:
    if (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), target):
        return acr_quic_wire__list_drop_eq(tail(xs), target, acc)
    else:
        return acr_quic_wire__list_drop_eq(tail(xs), target, cons(head(xs), acc))

# Delete every key in ks from map m.
def acr_quic_wire__map_del_keys[V](m: dict[str, V], ks: list[str]) -> dict[str, V]:
    if (ks is None):
        return m
    else:
        return acr_quic_wire__map_del_keys((map_del(m, head(ks)) if (head(ks) in m) else m), tail(ks))

# Associate every key in ks with val in map m.
def acr_quic_wire__map_put_val[V](m: dict[str, V], ks: list[str], val: V) -> dict[str, V]:
    if (ks is None):
        return m
    else:
        return acr_quic_wire__map_put_val(map_put(m, head(ks), val), tail(ks), val)

# Decode an ACK frame body into ((delay . ranges) . next-offset), or nil.
def acr_quic_wire__dec_ack_raw(s: str, p: int, end: int, ecn: bool) -> tuple[tuple[int, list[tuple[int, int]]], int] | None:
    r = acr_quic_wire__vlqs(s, p, end, 4, None)
    if (r is None):
        return None
    else:
        vs = head(r)
        largest = nth(0, vs)
        delay = nth(1, vs)
        cnt = nth(2, vs)
        first = nth(3, vs)
        if ((first > largest) or (cnt > 256)):
            return None
        else:
            rr = acr_quic_wire__dec_ack_ranges(s, tail(r), end, cnt, al_wrap((largest - first)), None)
            if (rr is None):
                return None
            else:
                after = (acr_quic_wire__vlqs(s, tail(rr), end, 3, None) if al_truthy(ecn) else cons(None, tail(rr)))
                if (after is None):
                    return None
                else:
                    return cons(cons(delay, cons(cons(largest, al_wrap((largest - first))), head(rr))), tail(after))

# Decode a STREAM frame body into (((sid . off) . (data . fin)) . next-offset), or nil.
def acr_quic_wire__dec_stream_raw(s: str, p: int, end: int, ft: int) -> tuple[tuple[tuple[int, int], tuple[str, bool]], int] | None:
    if (not al_truthy(acr_quic_wire__vlq_ok(s, p, end))):
        return None
    else:
        sid = acr_quic_wire__vlq_at(s, p)
        p1 = al_wrap((p + acr_quic_wire__vlq_size_at(s, p)))
        has_off = al_bool(al_num_eq((ft & 4), 4))
        has_len = al_bool(al_num_eq((ft & 2), 2))
        if (al_truthy(has_off) and (not al_truthy(acr_quic_wire__vlq_ok(s, p1, end)))):
            return None
        else:
            off = (acr_quic_wire__vlq_at(s, p1) if al_truthy(has_off) else 0)
            p2 = (al_wrap((p1 + acr_quic_wire__vlq_size_at(s, p1))) if al_truthy(has_off) else p1)
            if (al_truthy(has_len) and (not al_truthy(acr_quic_wire__vlq_ok(s, p2, end)))):
                return None
            else:
                n = (acr_quic_wire__vlq_at(s, p2) if al_truthy(has_len) else al_wrap((end - p2)))
                p3 = (al_wrap((p2 + acr_quic_wire__vlq_size_at(s, p2))) if al_truthy(has_len) else p2)
                if ((n < 0) or (n > al_wrap((end - p3))) or (off > al_wrap((acr_quic_wire__vlq_ceiling() - n)))):
                    return None
                else:
                    return cons(
                        cons(cons(sid, off), cons(al_sub(s, p3, al_wrap((p3 + n))), al_bool(al_num_eq((ft & 1), 1)))),
                        al_wrap((p3 + n))
                    )

# Decode a CONNECTION_CLOSE body into (((code . ftype) . reason) . next-offset), or nil.
def acr_quic_wire__dec_close_raw(s: str, p: int, end: int, app: bool) -> tuple[tuple[tuple[int, int], str], int] | None:
    r = acr_quic_wire__vlqs(s, p, end, (1 if al_truthy(app) else 2), None)
    if (r is None):
        return None
    else:
        rs = acr_quic_wire__dec_lenbytes(s, tail(r), end)
        if (rs is None):
            return None
        else:
            return cons(cons(cons(nth(0, head(r)), (0 if al_truthy(app) else nth(1, head(r)))), head(rs)), tail(rs))

# Decode a NEW_CONNECTION_ID (0x18) frame body into ((seq . retire) . ((cid . token) . next)), or nil.
# Enforces RFC 9000 Section 19.15: seq >= 1, 0 <= retire_prior_to <= seq, 1 <= cid_len <= 20, 16-byte token.
def acr_quic_wire__dec_new_cid_raw(s: str, p: int, end: int) -> tuple[tuple[int, int], tuple[tuple[str, str], int]] | None:
    r = acr_quic_wire__vlqs(s, p, end, 2, None)
    if ((r is None) or (tail(r) >= end)):
        return None
    else:
        seq = nth(0, head(r))
        ret = nth(1, head(r))
        q = tail(r)
        cl = al_at(s, q)
        c0 = al_wrap((q + 1))
        c1 = al_wrap((c0 + cl))
        nxt = al_wrap((c1 + 16))
        if ((seq < 1) or (ret < 0) or (ret > seq) or (cl < 1) or (cl > 20) or (nxt > end)):
            return None
        else:
            return cons(cons(seq, ret), cons(cons(al_sub(s, c0, c1), al_sub(s, c1, nxt)), nxt))

# Sum (buffered-bytes chunk-count contiguous-offset) over streams in map m.
def acr_quic_wire__stream_totals_map(m: dict[int, AcrQuicWire__QStream], ks: list[int], b: int, n: int, off: int) -> list[int]:
    if (ks is None):
        return [b, n, off]
    else:
        st = m.get(head(ks))
        ch = acr_quic_wire__qstream_rx_chunks(st)
        return acr_quic_wire__stream_totals_map(m, tail(ks), al_wrap((b + acr_quic_wire__ck_bytes(ch))), al_wrap((n + acr_quic_wire__ck_count(ch))), al_wrap((off + acr_quic_wire__qstream_rx_off(st))))

# Receive limit consumed + w, capped at the varint ceiling 2^60-1 instead of wrapping past it.
def acr_quic_wire__window_end(consumed: int, w: int) -> int:
    c = acr_quic_wire__imax(0, consumed)
    win = acr_quic_wire__imax(0, w)
    if (win > al_wrap((acr_quic_wire__vlq_ceiling() - c))):
        return acr_quic_wire__vlq_ceiling()
    else:
        return al_wrap((c + win))

# Encode standard RFC 9000 Section 18 transport parameters (active_connection_id_limit = 4, optional 0x0c).
def acr_quic_wire__encode_tp_raw(client: bool, odcid: str, scid: str, idle_ms: int, max_data: int, msd: int, ms: int, no_mig: bool) -> str:
    return (("" if al_truthy(client) else acr_quic_wire__tp_bytes(0, odcid)) + acr_quic_wire__tp_int(1, idle_ms) + acr_quic_wire__tp_int(3, 1452) + acr_quic_wire__tp_int(4, max_data) + acr_quic_wire__tp_int(5, msd) + acr_quic_wire__tp_int(6, msd) + acr_quic_wire__tp_int(7, msd) + acr_quic_wire__tp_int(8, ms) + acr_quic_wire__tp_int(9, ms) + acr_quic_wire__tp_int(10, 3) + acr_quic_wire__tp_int(11, 25) + (acr_quic_wire__tp_bytes(12, "") if al_truthy(no_mig) else "") + acr_quic_wire__tp_int(14, 4) + acr_quic_wire__tp_bytes(15, scid))

# Result of validating and reassembling one STREAM frame against a stream and flow state (err < 0 = ok).
@dataclass(frozen=True)
class AcrQuicWire__StreamRxRes:
    err: int
    msg: str
    st: AcrQuicWire__QStream
    fl: AcrQuicWire__QFlow

# Apply one STREAM frame to an existing stream with flow-control, final-size and reassembly checks.
def acr_quic_wire__stream_rx_step(st: AcrQuicWire__QStream, fl: AcrQuicWire__QFlow, off: int, d: str, fin: bool) -> AcrQuicWire__StreamRxRes:
    sid = acr_quic_wire__qstream_id(st)
    rxfin = acr_quic_wire__qstream_rx_fin(st)
    high = acr_quic_wire__qstream_rx_high(st)
    end = (
        -1
        if ((off < 0) or (off > al_wrap((acr_quic_wire__qstream_rx_max(st) - al_len(d)))))
        else al_wrap((off + al_len(d)))
    )
    if (off < 0):
        return acr_quic_wire__make_streamrxres(7, "negative STREAM offset", st, fl)
    elif ((acr_quic_wire__qstream_rx_reset(st) >= 0) and (off > al_wrap((rxfin - al_len(d))))):
        return acr_quic_wire__make_streamrxres(6, "data beyond reset final size", st, fl)
    elif ((acr_quic_wire__qstream_rx_reset(st) >= 0) and
        al_truthy(fin) and
        (not al_num_eq(al_wrap((off + al_len(d))), rxfin))):
        return acr_quic_wire__make_streamrxres(6, "final size changed after reset", st, fl)
    elif (acr_quic_wire__qstream_rx_reset(st) >= 0):
        return acr_quic_wire__make_streamrxres(-1, "", st, fl)
    elif (end < 0):
        return acr_quic_wire__make_streamrxres(3, "stream flow control exceeded", st, fl)
    elif ((rxfin >= 0) and (end > rxfin)):
        return acr_quic_wire__make_streamrxres(6, "data beyond final size", st, fl)
    elif (al_truthy(fin) and (rxfin >= 0) and (not al_num_eq(end, rxfin))):
        return acr_quic_wire__make_streamrxres(6, "final size changed", st, fl)
    elif (al_truthy(fin) and (end < high)):
        return acr_quic_wire__make_streamrxres(6, "final size below received data", st, fl)
    else:
        delta = acr_quic_wire__imax(0, al_wrap((end - high)))
        if (delta > al_wrap((acr_quic_wire__qflow_rx_max_data(fl) - acr_quic_wire__qflow_rx_data(fl)))):
            return acr_quic_wire__make_streamrxres(3, "connection flow control exceeded", st, fl)
        else:
            rxo = acr_quic_wire__qstream_rx_off(st)
            ch = acr_quic_wire__qstream_rx_chunks(st)
            dlen = al_len(d)
            if (al_num_eq(off, rxo) and
                al_truthy((lambda __xar_m: (True if isinstance(__xar_m, AcrQuicWire__CkTip) else None))(ch))):
                st2 = acr_quic_wire__make_qstream(
                    sid,
                    acr_quic_wire__qstream_tx_head(st),
                    acr_quic_wire__qstream_tx_pos(st),
                    acr_quic_wire__qstream_tx_q(st),
                    acr_quic_wire__qstream_tx_rq(st),
                    acr_quic_wire__qstream_tx_unsent(st),
                    acr_quic_wire__qstream_tx_off(st),
                    acr_quic_wire__qstream_tx_fin(st),
                    acr_quic_wire__qstream_tx_fin_sent(st),
                    acr_quic_wire__qstream_tx_max(st),
                    acr_quic_wire__qstream_tx_reset(st),
                    ch,
                    end,
                    (
                        cons(d, acr_quic_wire__qstream_rx_ready(st))
                        if (dlen > 0)
                        else acr_quic_wire__qstream_rx_ready(st)
                    ),
                    al_wrap((acr_quic_wire__qstream_rx_ready_len(st) + dlen)),
                    (end if al_truthy(fin) else rxfin),
                    acr_quic_wire__imax(high, end),
                    acr_quic_wire__qstream_rx_max(st),
                    acr_quic_wire__qstream_rx_read(st),
                    acr_quic_wire__qstream_rx_reset(st),
                    acr_quic_wire__qstream_fin_delivered(st)
                )
                return acr_quic_wire__make_streamrxres(
                    -1,
                    "",
                    st2,
                    (
                        fl
                        if al_num_eq(delta, 0)
                        else acr_quic_wire__qflow_with_rx_data(fl, al_wrap((acr_quic_wire__qflow_rx_data(fl) + delta)))
                    )
                )
            else:
                ins = acr_quic_wire__reasm_insert(ch, rxo, off, d, acr_quic_wire__stream_chunk_cap())
                if (not al_truthy(acr_quic_wire__rxins_ok(ins))):
                    return acr_quic_wire__make_streamrxres(10, "too many out-of-order stream fragments", st, fl)
                else:
                    new = acr_quic_wire__rxins_data(ins)
                    st2 = acr_quic_wire__make_qstream(
                        sid,
                        acr_quic_wire__qstream_tx_head(st),
                        acr_quic_wire__qstream_tx_pos(st),
                        acr_quic_wire__qstream_tx_q(st),
                        acr_quic_wire__qstream_tx_rq(st),
                        acr_quic_wire__qstream_tx_unsent(st),
                        acr_quic_wire__qstream_tx_off(st),
                        acr_quic_wire__qstream_tx_fin(st),
                        acr_quic_wire__qstream_tx_fin_sent(st),
                        acr_quic_wire__qstream_tx_max(st),
                        acr_quic_wire__qstream_tx_reset(st),
                        acr_quic_wire__rxins_chunks(ins),
                        acr_quic_wire__rxins_off(ins),
                        acr_quic_wire__rev_onto(new, acr_quic_wire__qstream_rx_ready(st)),
                        al_wrap((acr_quic_wire__qstream_rx_ready_len(st) + acr_quic_wire__chunks_len(new, 0))),
                        (end if al_truthy(fin) else rxfin),
                        acr_quic_wire__imax(high, end),
                        acr_quic_wire__qstream_rx_max(st),
                        acr_quic_wire__qstream_rx_read(st),
                        acr_quic_wire__qstream_rx_reset(st),
                        acr_quic_wire__qstream_fin_delivered(st)
                    )
                    return acr_quic_wire__make_streamrxres(
                        -1,
                        "",
                        st2,
                        acr_quic_wire__qflow_with_rx_data(fl, al_wrap((acr_quic_wire__qflow_rx_data(fl) + delta)))
                    )

# Result of validating a peer RESET_STREAM against an existing stream (err < 0 = ok, credit = bytes to return).
@dataclass(frozen=True)
class AcrQuicWire__StreamResetRes:
    err: int
    msg: str
    st: AcrQuicWire__QStream
    fl: AcrQuicWire__QFlow
    credit: int

# Validate and apply a peer RESET_STREAM to an existing stream, returning updated state and credit delta.
def acr_quic_wire__stream_reset_step(st: AcrQuicWire__QStream, fl: AcrQuicWire__QFlow, code: int, final: int) -> AcrQuicWire__StreamResetRes:
    delta = acr_quic_wire__imax(0, al_wrap((final - acr_quic_wire__qstream_rx_high(st))))
    if (acr_quic_wire__qstream_rx_reset(st) >= 0):
        if al_num_eq(final, acr_quic_wire__qstream_rx_fin(st)):
            return acr_quic_wire__make_streamresetres(-1, "", st, fl, -1)
        else:
            return acr_quic_wire__make_streamresetres(6, "reset final size changed", st, fl, 0)
    elif (final < acr_quic_wire__qstream_rx_high(st)):
        return acr_quic_wire__make_streamresetres(6, "reset final size below received data", st, fl, 0)
    elif ((acr_quic_wire__qstream_rx_fin(st) >= 0) and
        (not al_num_eq(final, acr_quic_wire__qstream_rx_fin(st)))):
        return acr_quic_wire__make_streamresetres(6, "reset final size changed", st, fl, 0)
    elif (final > acr_quic_wire__qstream_rx_max(st)):
        return acr_quic_wire__make_streamresetres(3, "reset final size exceeds stream flow control", st, fl, 0)
    elif (delta > al_wrap((acr_quic_wire__qflow_rx_max_data(fl) - acr_quic_wire__qflow_rx_data(fl)))):
        return acr_quic_wire__make_streamresetres(3, "reset final size exceeds connection flow control", st, fl, 0)
    else:
        st2 = acr_quic_wire__qstream_with_rx_chunks(
            acr_quic_wire__qstream_with_rx_ready_len(
                acr_quic_wire__qstream_with_rx_ready(
                    acr_quic_wire__qstream_with_rx_fin(acr_quic_wire__qstream_with_rx_reset(st, code), final),
                    None
                ),
                0
            ),
            AcrQuicWire__CkTip()
        )
        return acr_quic_wire__make_streamresetres(
            -1,
            "",
            st2,
            acr_quic_wire__qflow_with_rx_data(fl, al_wrap((acr_quic_wire__qflow_rx_data(fl) + delta))),
            acr_quic_wire__imax(0, al_wrap((final - acr_quic_wire__qstream_rx_read(st))))
        )

# Count a closed peer stream and compute any MAX_STREAMS update as (updated-flow . new-limit-or-0),
# clamping at max-stream-count without 61-bit overflow.
def acr_quic_wire__flow_credit_streams(fl: AcrQuicWire__QFlow, w: int, uni: bool) -> tuple[AcrQuicWire__QFlow, int]:
    closed = al_wrap((1 + (
        acr_quic_wire__qflow_peer_uni_closed(fl)
        if al_truthy(uni)
        else acr_quic_wire__qflow_peer_bidi_closed(fl)
    )))
    lim = (
        acr_quic_wire__qflow_our_max_uni(fl)
        if al_truthy(uni)
        else acr_quic_wire__qflow_our_max_bidi(fl)
    )
    fl1 = (
        acr_quic_wire__qflow_with_peer_uni_closed(fl, closed)
        if al_truthy(uni)
        else acr_quic_wire__qflow_with_peer_bidi_closed(fl, closed)
    )
    if (al_wrap((lim - closed)) >= acr_quic_wire__imax(1, al_wrap((w // 2)))):
        return cons(fl1, 0)
    else:
        cap = acr_quic_wire__max_stream_count()
        wpos = acr_quic_wire__imax(0, w)
        nl = (cap if ((closed >= cap) or (wpos > al_wrap((cap - closed)))) else al_wrap((closed + wpos)))
        if (nl <= lim):
            return cons(fl1, 0)
        else:
            return cons(
                (
                    acr_quic_wire__qflow_with_our_max_uni(fl1, nl)
                    if al_truthy(uni)
                    else acr_quic_wire__qflow_with_our_max_bidi(fl1, nl)
                ),
                nl
            )

# Open the next local stream in fl if within peer limits and max-stream-count, returning (updated-flow . new-stream) or nil.
def acr_quic_wire__flow_open_stream(fl: AcrQuicWire__QFlow, client: bool, bidi: bool, rx_max: int) -> tuple[AcrQuicWire__QFlow, AcrQuicWire__QStream] | None:
    n = (acr_quic_wire__qflow_next_bidi(fl) if al_truthy(bidi) else acr_quic_wire__qflow_next_uni(fl))
    lim = (
        acr_quic_wire__qflow_peer_max_bidi(fl)
        if al_truthy(bidi)
        else acr_quic_wire__qflow_peer_max_uni(fl)
    )
    if ((n < 0) or (n >= lim) or (n >= acr_quic_wire__max_stream_count())):
        return None
    else:
        sid = al_wrap((al_wrap((n * 4)) + al_wrap(((0 if al_truthy(client) else 1) + (0 if al_truthy(bidi) else 2)))))
        return cons(
            (
                acr_quic_wire__qflow_with_next_bidi(fl, al_wrap((n + 1)))
                if al_truthy(bidi)
                else acr_quic_wire__qflow_with_next_uni(fl, al_wrap((n + 1)))
            ),
            acr_quic_wire__new_stream(sid, (
                acr_quic_wire__qflow_peer_sd_br(fl)
                if al_truthy(bidi)
                else acr_quic_wire__qflow_peer_sd_uni(fl)
            ), (rx_max if al_truthy(bidi) else 0))
        )

# Result of advancing stream and connection receive windows after consuming n bytes (0 = no update).
@dataclass(frozen=True)
class AcrQuicWire__CreditRes:
    st: AcrQuicWire__QStream
    fl: AcrQuicWire__QFlow
    smax: int
    cmax: int

# Advance stream and connection receive windows after consuming n bytes, returning updated state and new limits.
def acr_quic_wire__flow_consume_credit(st: AcrQuicWire__QStream, fl: AcrQuicWire__QFlow, w: int, cw: int, n: int) -> AcrQuicWire__CreditRes:
    dn = acr_quic_wire__imax(0, n)
    read = acr_quic_wire__fx_sat_add(acr_quic_wire__imax(0, acr_quic_wire__qstream_rx_read(st)), dn)
    smax = acr_quic_wire__window_end(read, w)
    bump = (
        al_bool((acr_quic_wire__qstream_rx_fin(st) < 0)) and
        (
            al_bool((acr_quic_wire__fx_sat_sub(acr_quic_wire__qstream_rx_max(st), read) < acr_quic_wire__imax(1, al_wrap((acr_quic_wire__imax(0, w) // 2))))) and
            al_bool((smax > acr_quic_wire__qstream_rx_max(st)))
        )
    )
    st2 = acr_quic_wire__qstream_with_rx_max(
        acr_quic_wire__qstream_with_rx_read(st, read),
        (smax if al_truthy(bump) else acr_quic_wire__qstream_rx_max(st))
    )
    tot = acr_quic_wire__fx_sat_add(acr_quic_wire__imax(0, acr_quic_wire__qflow_rx_read(fl)), dn)
    cmax = acr_quic_wire__window_end(tot, cw)
    cbump = (
        al_bool((acr_quic_wire__fx_sat_sub(acr_quic_wire__qflow_rx_max_data(fl), tot) < acr_quic_wire__imax(1, al_wrap((acr_quic_wire__imax(0, cw) // 2))))) and
        al_bool((cmax > acr_quic_wire__qflow_rx_max_data(fl)))
    )
    fl2 = acr_quic_wire__qflow_with_rx_max_data(
        acr_quic_wire__qflow_with_rx_read(fl, tot),
        (cmax if al_truthy(cbump) else acr_quic_wire__qflow_rx_max_data(fl))
    )
    return acr_quic_wire__make_creditres(
        st2,
        fl2,
        (smax if al_truthy(bump) else 0),
        (cmax if al_truthy(cbump) else 0)
    )

