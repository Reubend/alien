# [Alien pure view (python) | 103 fns, 8 structs | 0 effectful]
from __future__ import annotations
from dataclasses import dataclass
from collections.abc import Sequence
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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
def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
    if type(x) is int: return x
    if type(x) is float:
        if x != x or x == float("inf") or x == float("-inf"): raise ValueError("int of a non-finite float")
        return int(x)
    if type(x) is str:
        i, n = 0, len(x)
        while i < n and x[i] in " \t\n\r": i += 1
        j = i + 1 if i < n and x[i] in "+-" else i
        k = j
        while k < n and "0" <= x[k] <= "9": k += 1
        return int(x[i:k]) if k > j else 0
    raise TypeError("int: unsupported operand")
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

# module acr_quic_sansio_core

# export: qso-suite-gcm128, qso-aead-limit-gcm, qso-space-initial, qso-space-handshake, qso-space-1rtt, qsopolicy, make-qsopolicy, qsopolicy-sni, qsopolicy-pins, qsopolicy-kex-policy, qsofacts, make-qsofacts, qsofacts-tls-ver, qsofacts-chain-ok, qsofacts-san-ok, qsofacts-pin-ok, qsofacts-kex-hybrid, qsofacts-alpn, qsofacts-resumed, qsofacts-key-ok, qsotlsstep, make-qsotlsstep, qsotlsstep-tx-crypto-init, qsotlsstep-tx-crypto-hs, qsotlsstep-hs-keys-ready, qsotlsstep-app-keys-ready, qsotlsstep-verified-id-fin, qsotlsstep-alpn, qsotlsstep-tp-init-scid, qsotlsstep-tp-orig-dcid, qsotlsstep-tp-retry-scid, qsotlsstep-tp-max-data, qsotlsstep-tp-max-stream-data, qsotlsstep-tp-max-bidi, qsotlsstep-tp-max-uni, qsotlsstep-tp-reset-token, qsotlsstep-facts, qsoctx, make-qsoctx, qsoctx-session-id, qsoctx-gen, qsoctx-suite-id, qsoctx-aead-limit, qsoctx-rx-ku-epoch, qsoctx-tx-ku-epoch, qsoctx-cur-rx-phase, qsoctx-cur-tx-phase, qsoctx-prev-key-live, qsoctx-scrubbed, qsoctx-opaque-handle, qsoctx-hs-state, qsocandtoken, qsocandtoken-session-id, qsocandtoken-gen, qsocandtoken-prev-rx-epoch, qsocandtoken-next-rx-epoch, qsocandtoken-next-phase, qsocandtoken-trigger-pn, qsocandtoken-valid, qso-init-ctx, qso-rekey-initial!, qso-discard-hs-keys!, qso-ku-retire-prev!, qso-scrub-keys!, qso-slots-live-p, qso-seal-initial, qso-open-initial, qso-seal-hs, qso-open-hs, qso-seal-1rtt, qso-open-1rtt-cur, qso-open-1rtt-prev, qso-open-1rtt-cand, qso-ku-commit-rx-and-respond-tx!, qso-ku-commit-port-epoch!, qso-ku-advance-tx!, qso-ku-advance-tx-port!, qso-hp-mask, qso-verify-retry-tag, qso-compute-retry-tag, qso-tls-step, qso-decode-transport-params, qso1rttkeys, qso1rttkeys-tx-epoch, qso1rttkeys-rx-epoch, qso1rttkeys-wiped, qso-epoch-keys-open, qso-epoch-keys-live-p, qso-epoch-seal-1rtt, qso-epoch-open-1rtt, qso-epoch-seal-1rtt-into, qso-epoch-open-1rtt-into, qso-epoch-open-1rtt-into!, qso-epoch-hp-mask, qso-epoch-hp-mask!, qso-epoch-protect-1rtt-into, qso-epoch-unprotect-1rtt-into, qso-epoch-unprotect-1rtt-into!, qso-epoch-keys-wipe!, qsosrvflight, make-qsosrvflight, qsosrvflight-sh, qsosrvflight-hs-flight, qsosrvflight-init-slot, qsosrvflight-hs-slot, qsosrvflight-app-slot, qsosrvflight-leaf-pin, qsosrvflight-leaf-ed-pub, qso-build-server-flight, qso-srv-seal-1rtt, qso-srv-open-1rtt, qso-srv-ku-advance!

import result as r

import crypto as c

import crypto_mlkem as kem

import acr_tls_crypto as tc

import acr_tls_pqc as pqc

import x509 as x509

import x509_ext as xext

import x509_verify as xver

import x509_pqc as xpqc

# TLS_AES_128_GCM_SHA256 (0x1301).
def acr_quic_sansio_core__qso_suite_gcm128() -> int:
    return 4865

# RFC 9001 Section 6.6 AEAD confidentiality packet limit for AES-GCM (2^23).
def acr_quic_sansio_core__qso_aead_limit_gcm() -> int:
    return 8388608

# Packet number spaces matching os_net_quic_access.
def acr_quic_sansio_core__qso_space_initial() -> int:
    return 0

# Handshake packet number space.
def acr_quic_sansio_core__qso_space_handshake() -> int:
    return 1

# 1-RTT application packet number space.
def acr_quic_sansio_core__qso_space_1rtt() -> int:
    return 2

# Hard DoS limits for sans-I/O QUIC handshake buffering.
# local
def acr_quic_sansio_core__max_hs_buf() -> int:
    return 16384

# local
def acr_quic_sansio_core__max_transcript() -> int:
    return 24576

# Per-connection TLS policy passed into qso-tls-step.
@dataclass(frozen=True)
class AcrQuicSansioCore__QsoPolicy:
    sni: str
    pins: list[str]
    kex_policy: int

# Verified TLS 1.3 handshake facts returned on handshake completion.
@dataclass(frozen=True)
class AcrQuicSansioCore__QsoFacts:
    tls_ver: int
    chain_ok: int
    san_ok: int
    pin_ok: int
    kex_hybrid: int
    alpn: str
    resumed: int
    key_ok: int

# Output of one pure TLS-over-QUIC handshake step including RFC 9000 Section 7.3 CID params.
@dataclass(frozen=True)
class AcrQuicSansioCore__QsoTlsStep:
    tx_crypto_init: str
    tx_crypto_hs: str
    hs_keys_ready: bool
    app_keys_ready: bool
    verified_id_fin: bool
    alpn: str
    tp_init_scid: str
    tp_orig_dcid: str
    tp_retry_scid: str
    tp_max_data: int
    tp_max_stream_data: int
    tp_max_bidi: int
    tp_max_uni: int
    tp_reset_token: str
    facts: AcrQuicSansioCore__QsoFacts

# Pure sans-I/O QUIC crypto context; post-handshake opaque-handle holds ONE 128-byte SecretSlot
# (cur_tx_sec[32] || cur_rx_sec[32] || prev_rx_sec[32] || tx_hp[16] || rx_hp[16]) and hs-state == "".
@dataclass(frozen=True)
class AcrQuicSansioCore__QsoCtx:
    session_id: int
    gen: int
    suite_id: int
    aead_limit: int
    rx_ku_epoch: int
    tx_ku_epoch: int
    cur_rx_phase: int
    cur_tx_phase: int
    prev_key_live: bool
    scrubbed: bool
    opaque_handle: int
    hs_state: str

# Authenticated candidate KeyUpdate token minted ONLY on successful qso-open-1rtt-cand AEAD open.
@dataclass(frozen=True)
class AcrQuicSansioCore__QsoCandToken:
    session_id: int
    gen: int
    prev_rx_epoch: int
    next_rx_epoch: int
    next_phase: int
    trigger_pn: int
    valid: bool

# Deterministic RFC 9001 server flight bundle for self-tests and loopback interop.
@dataclass(frozen=True)
class AcrQuicSansioCore__QsoSrvFlight:
    sh: str
    hs_flight: str
    init_slot: int
    hs_slot: int
    app_slot: int
    leaf_pin: str
    leaf_ed_pub: str

# Wipe a SecretSlot handle if positive and live.
# local
def acr_quic_sansio_core__wipe_sl(h: int) -> bool:
    if ((h > 0) and al_truthy(secret_slot_live_p(h))):
        return secret_slot_wipe_bang(h)
    else:
        return None

# Big-endian 16-bit encoding.
# local
def acr_quic_sansio_core__u16be(v: int) -> str:
    return (bytes_byte(((v >> 8) & 255)) + bytes_byte((v & 255)))

# Big-endian 24-bit encoding.
# local
def acr_quic_sansio_core__u24be(v: int) -> str:
    return (bytes_byte(((v >> 16) & 255)) + bytes_byte(((v >> 8) & 255)) + bytes_byte((v & 255)))

# Read big-endian 16-bit integer at s[p..p+2).
# local
def acr_quic_sansio_core__rd16(s: str, p: int) -> int:
    return bytes_u16be_at(s, p)

# Read big-endian 24-bit integer at s[p..p+3).
# local
def acr_quic_sansio_core__rd24(s: str, p: int) -> int:
    return (al_wrap((bytes_u16be_at(s, p) << 8)) | al_at(s, al_wrap((p + 2))))

# Encode QUIC VLQ integer (RFC 9000 Section 16).
# local
def acr_quic_sansio_core__enc_vlq(v: int) -> str:
    if (v < 64):
        return bytes_byte(v)
    elif (v < 16384):
        return acr_quic_sansio_core__u16be((16384 | v))
    elif (v < 1073741824):
        return (acr_quic_sansio_core__u16be((32768 | (v >> 16))) + acr_quic_sansio_core__u16be((v & 65535)))
    else:
        return (acr_quic_sansio_core__u16be((49152 | (v >> 48))) + acr_quic_sansio_core__u16be(((v >> 32) & 65535)) + acr_quic_sansio_core__u16be(((v >> 16) & 65535)) + acr_quic_sansio_core__u16be((v & 65535)))

# Decode one QUIC VLQ integer at s[p..end), returning (val . next-p) or nil.
# local
def acr_quic_sansio_core__dec_vlq(s: str, p: int, end: int) -> tuple[int, int] | None:
    if (p >= end):
        return None
    else:
        b0 = al_at(s, p)
        k = (b0 >> 6)
        __xar_case_k = k
        if al_equal(__xar_case_k, 0):
            return cons((b0 & 63), al_wrap((p + 1)))
        elif al_equal(__xar_case_k, 1):
            if (al_wrap((p + 2)) > end):
                return None
            else:
                return cons((al_wrap(((b0 & 63) << 8)) | al_at(s, al_wrap((p + 1)))), al_wrap((p + 2)))
        elif al_equal(__xar_case_k, 2):
            if (al_wrap((p + 4)) > end):
                return None
            else:
                return cons(
                    (al_wrap(((b0 & 63) << 24)) | (al_wrap((al_at(s, al_wrap((p + 1))) << 16)) | bytes_u16be_at(s, al_wrap((p + 2))))),
                    al_wrap((p + 4))
                )
        else:
            if (al_wrap((p + 8)) > end):
                return None
            else:
                hi = (al_wrap(((b0 & 63) << 24)) | (al_wrap((al_at(s, al_wrap((p + 1))) << 16)) | bytes_u16be_at(s, al_wrap((p + 2)))))
                lo = bytes_u32be_at(s, al_wrap((p + 4)))
                if (hi > 268435455):
                    return None
                else:
                    return cons((al_wrap((hi << 32)) | lo), al_wrap((p + 8)))

# Length-prefixed 16-bit TLS vector.
# local
def acr_quic_sansio_core__vec16(s: str) -> str:
    return (acr_quic_sansio_core__u16be(al_len(s)) + s)

# Length-prefixed 24-bit TLS vector.
# local
def acr_quic_sansio_core__vec24(s: str) -> str:
    return (acr_quic_sansio_core__u24be(al_len(s)) + s)

# TLS extension (type u16, len u16, body).
# local
def acr_quic_sansio_core__tls_ext(etype: int, body: str) -> str:
    return (acr_quic_sansio_core__u16be(etype) + acr_quic_sansio_core__vec16(body))

# Wrap a TLS handshake message (type u8, len u24, body).
# local
def acr_quic_sansio_core__hs_wrap(mt: int, body: str) -> str:
    return (bytes_byte(mt) + acr_quic_sansio_core__vec24(body))

# Decode known-valid constant hex string.
# local
def acr_quic_sansio_core__hx(s: str) -> str:
    __xar_m = c.hex_decode(s)
    if False:
        return b
    elif False:
        return ""
    else:
        return None

# Produce n zero bytes.
# local
def acr_quic_sansio_core__zbytes(n: int) -> str:
    return acr_quic_sansio_core__zbytes_loop(strbuf_new(n), n)

# Append n zero bytes into sb.
# local
# !unique: sb: !strbuf
def acr_quic_sansio_core__zbytes_loop(sb: Strbuf, n: int) -> str:
    if (n <= 0):
        return strbuf_to_str(sb)
    else:
        return acr_quic_sansio_core__zbytes_loop(strbuf_push_byte_bang(sb, 0), al_wrap((n - 1)))

# RFC 8446 / 9001 HkdfLabel wire encoding (length u16 || "tls13 " + label || context).
# local
def acr_quic_sansio_core__hkdf_label_info(out_len: int, label: str, ctx: str) -> str:
    full = ("tls13 " + label)
    return (acr_quic_sansio_core__u16be(out_len) + bytes_byte(al_len(full)) + full + bytes_byte(al_len(ctx)) + ctx)

# Pre-encoded RFC 9001 HkdfLabel byte strings for hot packet-protection and KeyUpdate paths.
# local
def acr_quic_sansio_core__hkdf_quic_key() -> str:
    return acr_quic_sansio_core__hx("00100e746c7331332071756963206b657900")

# local
def acr_quic_sansio_core__hkdf_quic_iv() -> str:
    return acr_quic_sansio_core__hx("000c0d746c733133207175696320697600")

# local
def acr_quic_sansio_core__hkdf_quic_hp() -> str:
    return acr_quic_sansio_core__hx("00100d746c733133207175696320687000")

# local
def acr_quic_sansio_core__hkdf_quic_ku() -> str:
    return acr_quic_sansio_core__hx("00200d746c7331332071756963206b7500")

# Byte-swap an unsigned 32-bit integer (little-endian <-> big-endian) without branching.
# local
def acr_quic_sansio_core__bswap32(x: int) -> int:
    return (al_wrap(((x & 255) << 24)) | (al_wrap((((x >> 8) & 255) << 16)) | (al_wrap((((x >> 16) & 255) << 8)) | ((x >> 24) & 255))))

# XOR 12-byte base IV with 64-bit big-endian packet number pn (RFC 9001 Section 5.3; 3x u32 CT-verified).
# local
def acr_quic_sansio_core__pn_nonce(iv: str, pn: int) -> str:
    sb: Strbuf = strbuf_new(12)  # !unique
    sb_2: Strbuf = strbuf_push_u32_bang(sb, bytes_u32_at(iv, 0))  # !unique
    sb_3: Strbuf = strbuf_push_u32_bang(
        sb_2,
        (bytes_u32_at(iv, 4) ^ acr_quic_sansio_core__bswap32(((pn >> 32) & 4294967295)))
    )  # !unique
    return strbuf_to_str(strbuf_push_u32_bang(sb_3, (bytes_u32_at(iv, 8) ^ acr_quic_sansio_core__bswap32((pn & 4294967295)))))

# Derive RFC 9001 Section 5.2 Initial secrets (client_in[32] || server_in[32]) into ONE 64 B SecretSlot.
# local
def acr_quic_sansio_core__derive_initial_pair_slot(odcid: str) -> int:
    salt = acr_quic_sansio_core__hx("38762cf7f55934b34d179ae6a4c80cadccbb7f0a")
    init_prk = secret_slot_from_bytes(c.hkdf_extract(salt, odcid))
    c_sl = secret_slot_hkdf_expand(1, init_prk, acr_quic_sansio_core__hkdf_label_info(32, "client in", ""), 32)
    s_sl = secret_slot_hkdf_expand(1, init_prk, acr_quic_sansio_core__hkdf_label_info(32, "server in", ""), 32)
    pair_sl = secret_slot_concat(c_sl, s_sl)
    _w1 = acr_quic_sansio_core__wipe_sl(init_prk)
    _w2 = acr_quic_sansio_core__wipe_sl(c_sl)
    _w3 = acr_quic_sansio_core__wipe_sl(s_sl)
    return pair_sl

# Pack 4 post-handshake 1-RTT secrets (cur_tx[32] || cur_rx[32] || tx_hp[16] || rx_hp[16])
# into ONE 96-byte SecretSlot (exact SecretSlot payload capacity), wiping concat intermediates.
# local
def acr_quic_sansio_core__pack_1rtt_96(tx_sl: int, rx_sl: int, tx_hp: int, rx_hp: int) -> int:
    ab = secret_slot_concat(tx_sl, rx_sl)
    cd = secret_slot_concat(tx_hp, rx_hp)
    all = secret_slot_concat(ab, cd)
    _w1 = acr_quic_sansio_core__wipe_sl(ab)
    _w2 = acr_quic_sansio_core__wipe_sl(cd)
    return all

# Seal one AES-128-GCM QUIC packet using 32-byte traffic secret at [off..off+32) inside slot-h.
# local
def acr_quic_sansio_core__seal_from_sec_slice(slot_h: int, off: int, pn: int, hdr: str, pt: str) -> str | None:
    if ((slot_h <= 0) or (not al_truthy(secret_slot_live_p(slot_h))) or (pn < 0)):
        return None
    else:
        sec = secret_slot_slice(slot_h, off, 32)
        ks = secret_slot_hkdf_expand(1, sec, acr_quic_sansio_core__hkdf_quic_key(), 16)
        iv = secret_slot_hkdf_iv12(1, sec, acr_quic_sansio_core__hkdf_quic_iv())
        ct = secret_slot_aead_seal(1, ks, acr_quic_sansio_core__pn_nonce(iv, pn), hdr, pt)
        _w1 = acr_quic_sansio_core__wipe_sl(ks)
        _w2 = acr_quic_sansio_core__wipe_sl(sec)
        return ct

# Open one AES-128-GCM QUIC packet using 32-byte traffic secret at [off..off+32) inside slot-h.
# local
def acr_quic_sansio_core__open_from_sec_slice(slot_h: int, off: int, pn: int, hdr: str, ct: str) -> str | None:
    if ((slot_h <= 0) or (not al_truthy(secret_slot_live_p(slot_h))) or (pn < 0) or (al_len(ct) < 16)):
        return None
    else:
        sec = secret_slot_slice(slot_h, off, 32)
        ks = secret_slot_hkdf_expand(1, sec, acr_quic_sansio_core__hkdf_quic_key(), 16)
        iv = secret_slot_hkdf_iv12(1, sec, acr_quic_sansio_core__hkdf_quic_iv())
        pt = secret_slot_aead_open(1, ks, acr_quic_sansio_core__pn_nonce(iv, pn), hdr, ct)
        _w1 = acr_quic_sansio_core__wipe_sl(ks)
        _w2 = acr_quic_sansio_core__wipe_sl(sec)
        return pt

# Compute 5-byte AES-128-ECB HP mask from 32-byte traffic secret at [off..off+32) inside slot-h.
# local
def acr_quic_sansio_core__hp_from_sec_slice(slot_h: int, off: int, sample16: str) -> str | None:
    if ((slot_h <= 0) or
        (not al_truthy(secret_slot_live_p(slot_h))) or
        (not al_num_eq(al_len(sample16), 16))):
        return None
    else:
        sec = secret_slot_slice(slot_h, off, 32)
        hps = secret_slot_hkdf_expand(1, sec, acr_quic_sansio_core__hkdf_quic_hp(), 16)
        blk = secret_slot_aes128_ecb(hps, sample16)
        _w1 = acr_quic_sansio_core__wipe_sl(hps)
        _w2 = acr_quic_sansio_core__wipe_sl(sec)
        return al_sub(blk, 0, 5)

# XOR 3 pre-decoded little-endian u32 IV words with 64-bit big-endian packet number pn.
# local
def acr_quic_sansio_core__pn_nonce_w(w0: int, w1: int, w2: int, pn: int) -> str:
    sb: Strbuf = strbuf_new(12)  # !unique
    sb_2: Strbuf = strbuf_push_u32_bang(sb, w0)  # !unique
    sb_3: Strbuf = strbuf_push_u32_bang(sb_2, (w1 ^ acr_quic_sansio_core__bswap32(((pn >> 32) & 4294967295))))  # !unique
    return strbuf_to_str(strbuf_push_u32_bang(sb_3, (w2 ^ acr_quic_sansio_core__bswap32((pn & 4294967295)))))

# XOR 12-byte base IV with 64-bit big-endian packet number pn using fast 1-call bytes-patch-u32 when pn < 2^32.
# local
def acr_quic_sansio_core__pn_nonce_fast(iv: str, w0: int, w1: int, w2: int, pn: int) -> str:
    if al_num_eq((pn >> 32), 0):
        return bytes_patch_u32(iv, 8, (w2 ^ acr_quic_sansio_core__bswap32(pn)))
    else:
        return acr_quic_sansio_core__pn_nonce_w(w0, w1, w2, pn)

# Cached per-epoch 1-RTT SecretSlot key set (persistent TX/RX AES-128-GCM key slots, pre-decoded IVs, HP slots,
# and packed 44-byte `key(16) || iv(12) || hp(16)` bundles for single-call zero-allocation 1-RTT packet protection).
@dataclass(frozen=True)
class AcrQuicSansioCore__Qso1RttKeys:
    tx_epoch: int
    rx_epoch: int
    tx_key_sl: int
    tx_iv: str
    tx_w0: int
    tx_w1: int
    tx_w2: int
    rx_key_sl: int
    rx_iv: str
    rx_w0: int
    rx_w1: int
    rx_w2: int
    tx_hp_sl: int
    rx_hp_sl: int
    tx_quic_sl: int
    rx_quic_sl: int
    wiped: bool

# Pack `key(16) || iv(12) || hp(16)` into one 44-byte SecretSlot without copying secret bytes onto the GC heap.
# local
def acr_quic_sansio_core__pack_quic_44(ks: int, sec: int, hp: int) -> int:
    iv_sl = secret_slot_hkdf_expand(1, sec, acr_quic_sansio_core__hkdf_quic_iv(), 12)
    kiv = secret_slot_concat(ks, iv_sl)
    all = secret_slot_concat(kiv, hp)
    _w1 = acr_quic_sansio_core__wipe_sl(iv_sl)
    _w2 = acr_quic_sansio_core__wipe_sl(kiv)
    return all

# Derive a persistent per-epoch Qso1RttKeys cache from an established 1-RTT QsoCtx.
def acr_quic_sansio_core__qso_epoch_keys_open(cr: AcrQuicSansioCore__QsoCtx) -> r.Result[AcrQuicSansioCore__Qso1RttKeys, str]:
    if (not al_truthy(acr_quic_sansio_core__app_1rtt_ready_p(cr))):
        return r.err("ERR_STATE")
    else:
        sl = acr_quic_sansio_core__qsoctx_opaque_handle(cr)
        tx_sec = secret_slot_slice(sl, 0, 32)
        rx_sec = secret_slot_slice(sl, 32, 32)
        tx_ks = secret_slot_hkdf_expand(1, tx_sec, acr_quic_sansio_core__hkdf_quic_key(), 16)
        tx_iv = secret_slot_hkdf_iv12(1, tx_sec, acr_quic_sansio_core__hkdf_quic_iv())
        rx_ks = secret_slot_hkdf_expand(1, rx_sec, acr_quic_sansio_core__hkdf_quic_key(), 16)
        rx_iv = secret_slot_hkdf_iv12(1, rx_sec, acr_quic_sansio_core__hkdf_quic_iv())
        tx_hp = secret_slot_slice(sl, 64, 16)
        rx_hp = secret_slot_slice(sl, 80, 16)
        tx_qsl = acr_quic_sansio_core__pack_quic_44(tx_ks, tx_sec, tx_hp)
        rx_qsl = acr_quic_sansio_core__pack_quic_44(rx_ks, rx_sec, rx_hp)
        _w1 = acr_quic_sansio_core__wipe_sl(tx_sec)
        _w2 = acr_quic_sansio_core__wipe_sl(rx_sec)
        return r.ok(
            acr_quic_sansio_core__make_qso1rttkeys(
                acr_quic_sansio_core__qsoctx_tx_ku_epoch(cr),
                acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr),
                tx_ks,
                tx_iv,
                bytes_u32_at(tx_iv, 0),
                bytes_u32_at(tx_iv, 4),
                bytes_u32_at(tx_iv, 8),
                rx_ks,
                rx_iv,
                bytes_u32_at(rx_iv, 0),
                bytes_u32_at(rx_iv, 4),
                bytes_u32_at(rx_iv, 8),
                tx_hp,
                rx_hp,
                tx_qsl,
                rx_qsl,
                None
            )
        )

# True iff every SecretSlot inside Qso1RttKeys k is live and unwiped.
def acr_quic_sansio_core__qso_epoch_keys_live_p(k: AcrQuicSansioCore__Qso1RttKeys) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    secret_slot_live_p(acr_quic_sansio_core__qso1rttkeys_rx_quic_sl(k))
                                                    if (acr_quic_sansio_core__qso1rttkeys_rx_quic_sl(k) > 0)
                                                    else None
                                                )
                                                if al_truthy(secret_slot_live_p(acr_quic_sansio_core__qso1rttkeys_tx_quic_sl(k)))
                                                else None
                                            )
                                            if (acr_quic_sansio_core__qso1rttkeys_tx_quic_sl(k) > 0)
                                            else None
                                        )
                                        if al_truthy(secret_slot_live_p(acr_quic_sansio_core__qso1rttkeys_rx_hp_sl(k)))
                                        else None
                                    )
                                    if (acr_quic_sansio_core__qso1rttkeys_rx_hp_sl(k) > 0)
                                    else None
                                )
                                if al_truthy(secret_slot_live_p(acr_quic_sansio_core__qso1rttkeys_tx_hp_sl(k)))
                                else None
                            )
                            if (acr_quic_sansio_core__qso1rttkeys_tx_hp_sl(k) > 0)
                            else None
                        )
                        if al_truthy(secret_slot_live_p(acr_quic_sansio_core__qso1rttkeys_rx_key_sl(k)))
                        else None
                    )
                    if (acr_quic_sansio_core__qso1rttkeys_rx_key_sl(k) > 0)
                    else None
                )
                if al_truthy(secret_slot_live_p(acr_quic_sansio_core__qso1rttkeys_tx_key_sl(k)))
                else None
            )
            if (acr_quic_sansio_core__qso1rttkeys_tx_key_sl(k) > 0)
            else None
        )
        if (not al_truthy(acr_quic_sansio_core__qso1rttkeys_wiped(k)))
        else None
    )

# Seal a 1-RTT packet using cached TX AES-128-GCM key slot (zero per-packet HKDF/slot churn).
def acr_quic_sansio_core__qso_epoch_seal_1rtt(k: AcrQuicSansioCore__Qso1RttKeys, pn: int, hdr: str, pt: str) -> r.Result[str, str]:
    ks = acr_quic_sansio_core__qso1rttkeys_tx_key_sl(k)
    if (al_truthy(acr_quic_sansio_core__qso1rttkeys_wiped(k)) or
        (ks <= 0) or
        (not al_truthy(secret_slot_live_p(ks))) or
        (pn < 0)):
        return r.err("ERR_STATE")
    else:
        return r.ok(
            secret_slot_aead_seal(
                1,
                ks,
                acr_quic_sansio_core__pn_nonce_w(acr_quic_sansio_core__qso1rttkeys_tx_w0(k), acr_quic_sansio_core__qso1rttkeys_tx_w1(k), acr_quic_sansio_core__qso1rttkeys_tx_w2(k), pn),
                hdr,
                pt
            )
        )

# Open a 1-RTT packet using cached RX AES-128-GCM key slot (zero per-packet HKDF/slot churn).
def acr_quic_sansio_core__qso_epoch_open_1rtt(k: AcrQuicSansioCore__Qso1RttKeys, pn: int, hdr: str, ct: str) -> r.Result[str, str]:
    ks = acr_quic_sansio_core__qso1rttkeys_rx_key_sl(k)
    if (al_truthy(acr_quic_sansio_core__qso1rttkeys_wiped(k)) or
        (ks <= 0) or
        (not al_truthy(secret_slot_live_p(ks))) or
        (pn < 0) or
        (al_len(ct) < 16)):
        return r.err("ERR_STATE")
    else:
        pt = secret_slot_aead_open(
            1,
            ks,
            acr_quic_sansio_core__pn_nonce_w(acr_quic_sansio_core__qso1rttkeys_rx_w0(k), acr_quic_sansio_core__qso1rttkeys_rx_w1(k), acr_quic_sansio_core__qso1rttkeys_rx_w2(k), pn),
            hdr,
            ct
        )
        if (pt is None):
            return r.err("ERR_PROTO")
        else:
            return r.ok(pt)

# Zero-allocation FBIP 1-RTT seal directly into !u8-vec dst from &u8-vec pt[0..pt-len).
# secret-slot-aead-seal-into validates handle generation atomically under the slot lock.
# !unique: dst: !u8-vec, -> !u8-vec
def acr_quic_sansio_core__qso_epoch_seal_1rtt_into(dst: list[int], k: AcrQuicSansioCore__Qso1RttKeys, pn: int, hdr: str, pt: Sequence[int], pt_len: int) -> list[int]:
    ks = acr_quic_sansio_core__qso1rttkeys_tx_key_sl(k)
    if (al_truthy(acr_quic_sansio_core__qso1rttkeys_wiped(k)) or (ks <= 0) or (pn < 0)):
        raise RuntimeError("qso: wiped or invalid 1-RTT epoch key")
    else:
        return secret_slot_aead_seal_into(
            dst,
            1,
            ks,
            acr_quic_sansio_core__pn_nonce_fast(acr_quic_sansio_core__qso1rttkeys_tx_iv(k), acr_quic_sansio_core__qso1rttkeys_tx_w0(k), acr_quic_sansio_core__qso1rttkeys_tx_w1(k), acr_quic_sansio_core__qso1rttkeys_tx_w2(k), pn),
            hdr,
            pt,
            pt_len
        )

# Zero-allocation FBIP 1-RTT open directly into !u8-vec dst from &u8-vec ct[0..ct-len); nil on auth failure.
# !unique: dst: !u8-vec
def acr_quic_sansio_core__qso_epoch_open_1rtt_into(dst: list[int], k: AcrQuicSansioCore__Qso1RttKeys, pn: int, hdr: str, ct: Sequence[int], ct_len: int) -> list[int] | None:
    ks = acr_quic_sansio_core__qso1rttkeys_rx_key_sl(k)
    if (al_truthy(acr_quic_sansio_core__qso1rttkeys_wiped(k)) or
        (ks <= 0) or
        (not al_truthy(secret_slot_live_p(ks))) or
        (pn < 0) or
        (ct_len < 16)):
        return None
    else:
        return secret_slot_aead_open_into(
            dst,
            1,
            ks,
            acr_quic_sansio_core__pn_nonce_fast(acr_quic_sansio_core__qso1rttkeys_rx_iv(k), acr_quic_sansio_core__qso1rttkeys_rx_w0(k), acr_quic_sansio_core__qso1rttkeys_rx_w1(k), acr_quic_sansio_core__qso1rttkeys_rx_w2(k), pn),
            hdr,
            ct,
            ct_len
        )

# Zero-allocation FBIP 1-RTT open preserving !u8-vec uniqueness in-place (fails closed via error on auth failure).
# secret-slot-aead-open-into validates handle generation atomically under the slot lock.
# !unique: dst: !u8-vec, -> !u8-vec
def acr_quic_sansio_core__qso_epoch_open_1rtt_into_bang(dst: list[int], k: AcrQuicSansioCore__Qso1RttKeys, pn: int, hdr: str, ct: Sequence[int], ct_len: int) -> list[int]:
    ks = acr_quic_sansio_core__qso1rttkeys_rx_key_sl(k)
    if (al_truthy(acr_quic_sansio_core__qso1rttkeys_wiped(k)) or
        (ks <= 0) or
        (pn < 0) or
        (ct_len < 16)):
        raise RuntimeError("qso: wiped or invalid 1-RTT epoch key")
    else:
        res: list[int] | None = secret_slot_aead_open_into(
            dst,
            1,
            ks,
            acr_quic_sansio_core__pn_nonce_fast(acr_quic_sansio_core__qso1rttkeys_rx_iv(k), acr_quic_sansio_core__qso1rttkeys_rx_w0(k), acr_quic_sansio_core__qso1rttkeys_rx_w1(k), acr_quic_sansio_core__qso1rttkeys_rx_w2(k), pn),
            hdr,
            ct,
            ct_len
        )
        if isinstance(res, list):
            return res
        else:
            raise RuntimeError("qso: 1-RTT authentication failed")

# Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot (tx-p=t for TX, nil for RX).
def acr_quic_sansio_core__qso_epoch_hp_mask(k: AcrQuicSansioCore__Qso1RttKeys, tx_p: bool, sample16: str) -> r.Result[str, str]:
    hps = (
        acr_quic_sansio_core__qso1rttkeys_tx_hp_sl(k)
        if al_truthy(tx_p)
        else acr_quic_sansio_core__qso1rttkeys_rx_hp_sl(k)
    )
    if (al_truthy(acr_quic_sansio_core__qso1rttkeys_wiped(k)) or
        (hps <= 0) or
        (not al_truthy(secret_slot_live_p(hps))) or
        (not al_num_eq(al_len(sample16), 16))):
        return r.err("ERR_STATE")
    else:
        return r.ok(al_sub((secret_slot_aes128_ecb(hps, sample16)), 0, 5))

# Fast non-Result 5-byte 1-RTT AES-128-ECB header protection mask (fails closed via error on wiped/invalid key).
# secret-slot-aes128-ecb validates handle generation and sample length atomically.
def acr_quic_sansio_core__qso_epoch_hp_mask_bang(k: AcrQuicSansioCore__Qso1RttKeys, tx_p: bool, sample16: str) -> str:
    hps = (
        acr_quic_sansio_core__qso1rttkeys_tx_hp_sl(k)
        if al_truthy(tx_p)
        else acr_quic_sansio_core__qso1rttkeys_rx_hp_sl(k)
    )
    if (al_truthy(acr_quic_sansio_core__qso1rttkeys_wiped(k)) or (hps <= 0)):
        raise RuntimeError("qso: wiped or invalid 1-RTT HP key")
    else:
        return al_sub((secret_slot_aes128_ecb(hps, sample16)), 0, 5)

# Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB header protection in place inside `pkt`).
# !unique: pkt: !u8-vec, -> !u8-vec
def acr_quic_sansio_core__qso_epoch_protect_1rtt_into(pkt: list[int], k: AcrQuicSansioCore__Qso1RttKeys, pn: int, pn_off: int, pn_len: int, pt: Sequence[int], pt_len: int) -> list[int]:
    qsl = acr_quic_sansio_core__qso1rttkeys_tx_quic_sl(k)
    if (al_truthy(acr_quic_sansio_core__qso1rttkeys_wiped(k)) or (qsl <= 0) or (pn < 0)):
        raise RuntimeError("qso: wiped or invalid 1-RTT epoch key")
    else:
        return secret_slot_quic_1rtt_seal_into(pkt, 1, qsl, pn, pn_off, pn_len, pt, pt_len)

# Zero-allocation 1-RTT packet unprotection (HP removal + RFC 9000 App A.3 PN recovery + AEAD open); nil on failure.
# !unique: dst: !u8-vec
def acr_quic_sansio_core__qso_epoch_unprotect_1rtt_into(dst: list[int], k: AcrQuicSansioCore__Qso1RttKeys, largest_pn: int, pn_off: int, pkt: Sequence[int], pkt_len: int) -> list[int] | None:
    qsl = acr_quic_sansio_core__qso1rttkeys_rx_quic_sl(k)
    if (al_truthy(acr_quic_sansio_core__qso1rttkeys_wiped(k)) or
        (qsl <= 0) or
        (not al_truthy(secret_slot_live_p(qsl))) or
        (largest_pn < -1)):
        return None
    else:
        return secret_slot_quic_1rtt_open_into(dst, 1, qsl, largest_pn, pn_off, pkt, pkt_len)

# Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure).
# !unique: dst: !u8-vec, -> !u8-vec
def acr_quic_sansio_core__qso_epoch_unprotect_1rtt_into_bang(dst: list[int], k: AcrQuicSansioCore__Qso1RttKeys, largest_pn: int, pn_off: int, pkt: Sequence[int], pkt_len: int) -> list[int]:
    qsl = acr_quic_sansio_core__qso1rttkeys_rx_quic_sl(k)
    if (al_truthy(acr_quic_sansio_core__qso1rttkeys_wiped(k)) or (qsl <= 0) or (largest_pn < -1)):
        raise RuntimeError("qso: wiped or invalid 1-RTT epoch key")
    else:
        res: list[int] | None = secret_slot_quic_1rtt_open_into(dst, 1, qsl, largest_pn, pn_off, pkt, pkt_len)
        if isinstance(res, list):
            return res
        else:
            raise RuntimeError("qso: 1-RTT authentication failed")

# Deterministically wipe all six SecretSlots in Qso1RttKeys k.
def acr_quic_sansio_core__qso_epoch_keys_wipe_bang(k: AcrQuicSansioCore__Qso1RttKeys) -> AcrQuicSansioCore__Qso1RttKeys:
    _1 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__qso1rttkeys_tx_key_sl(k))
    _2 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__qso1rttkeys_rx_key_sl(k))
    _3 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__qso1rttkeys_tx_hp_sl(k))
    _4 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__qso1rttkeys_rx_hp_sl(k))
    _5 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__qso1rttkeys_tx_quic_sl(k))
    _6 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__qso1rttkeys_rx_quic_sl(k))
    return acr_quic_sansio_core__make_qso1rttkeys(
        acr_quic_sansio_core__qso1rttkeys_tx_epoch(k),
        acr_quic_sansio_core__qso1rttkeys_rx_epoch(k),
        0,
        "",
        0,
        0,
        0,
        0,
        "",
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        True
    )

# Compute 5-byte AES-128-ECB HP mask directly from 16-byte HP key at [off..off+16) inside 96 B 1-RTT slot.
# local
def acr_quic_sansio_core__hp_from_1rtt_slice(slot96: int, off: int, sample16: str) -> str | None:
    if ((slot96 <= 0) or
        (not al_truthy(secret_slot_live_p(slot96))) or
        (not al_num_eq(secret_slot_len(slot96), 96)) or
        (not al_num_eq(al_len(sample16), 16))):
        return None
    else:
        hps = secret_slot_slice(slot96, off, 16)
        blk = secret_slot_aes128_ecb(hps, sample16)
        _w = acr_quic_sansio_core__wipe_sl(hps)
        return al_sub(blk, 0, 5)

# Decoded non-secret handshake state (ALL secret keys live exclusively in SecretSlot handles;
# wrapped-fkc is AEAD-sealed under wrap-sl so zero plaintext secrets reside in hs-state).
@dataclass(frozen=True)
class AcrQuicSansioCore__HsState:
    stage: int
    init_sl: int
    hs_sl: int
    wrap_sl: int
    hs_sec_sl: int
    client_scid: str
    orig_dcid: str
    transcript: str
    hs_buf: str
    wrapped_fkc: str

# Encode a length-prefixed field (u32be len || bytes).
# local
def acr_quic_sansio_core__lp_enc(s: str) -> str:
    n = al_len(s)
    return (acr_quic_sansio_core__u16be((n >> 16)) + acr_quic_sansio_core__u16be((n & 65535)) + s)

# Encode an integer field as decimal ASCII length-prefixed string.
# local
def acr_quic_sansio_core__lp_int(v: int) -> str:
    return acr_quic_sansio_core__lp_enc(str(v))

# Decode one length-prefixed field at s[p..end) returning (bytes . next-p) or nil.
# local
def acr_quic_sansio_core__lp_dec(s: str, p: int, end: int) -> tuple[str, int] | None:
    if (al_wrap((p + 4)) > end):
        return None
    else:
        n = bytes_u32be_at(s, p)
        if ((n < 0) or (al_wrap((al_wrap((p + 4)) + n)) > end)):
            return None
        else:
            return cons(al_sub(s, al_wrap((p + 4)), al_wrap((al_wrap((p + 4)) + n))), al_wrap((al_wrap((p + 4)) + n)))

# Serialize HsState into hs-state string (non-secret handles + public TLS handshake bytes + AEAD-wrapped fk_c).
# local
def acr_quic_sansio_core__encode_hs_state(h: AcrQuicSansioCore__HsState) -> str:
    return ("QSO1" + acr_quic_sansio_core__lp_int(acr_quic_sansio_core__hsstate_stage(h)) + acr_quic_sansio_core__lp_int(acr_quic_sansio_core__hsstate_init_sl(h)) + acr_quic_sansio_core__lp_int(acr_quic_sansio_core__hsstate_hs_sl(h)) + acr_quic_sansio_core__lp_int(acr_quic_sansio_core__hsstate_wrap_sl(h)) + acr_quic_sansio_core__lp_int(acr_quic_sansio_core__hsstate_hs_sec_sl(h)) + acr_quic_sansio_core__lp_enc(acr_quic_sansio_core__hsstate_client_scid(h)) + acr_quic_sansio_core__lp_enc(acr_quic_sansio_core__hsstate_orig_dcid(h)) + acr_quic_sansio_core__lp_enc(acr_quic_sansio_core__hsstate_transcript(h)) + acr_quic_sansio_core__lp_enc(acr_quic_sansio_core__hsstate_hs_buf(h)) + acr_quic_sansio_core__lp_enc(acr_quic_sansio_core__hsstate_wrapped_fkc(h)))

# Extract string value from a proven non-null lp-dec pair.
# local
def acr_quic_sansio_core__lp_val(p: tuple[str, int] | None) -> str:
    if (p is None):
        return ""
    else:
        return head(p)

# Deserialize hs-state string back into HsState, or nil on empty/malformed state.
# local
def acr_quic_sansio_core__decode_hs_state(s: str) -> AcrQuicSansioCore__HsState | None:
    n = al_len(s)
    if ((n < 4) or (not al_equal(al_sub(s, 0, 4), "QSO1"))):
        return None
    else:
        f0 = acr_quic_sansio_core__lp_dec(s, 4, n)
        f1 = (None if (f0 is None) else acr_quic_sansio_core__lp_dec(s, tail(f0), n))
        f2 = (None if (f1 is None) else acr_quic_sansio_core__lp_dec(s, tail(f1), n))
        f3 = (None if (f2 is None) else acr_quic_sansio_core__lp_dec(s, tail(f2), n))
        f4 = (None if (f3 is None) else acr_quic_sansio_core__lp_dec(s, tail(f3), n))
        f5 = (None if (f4 is None) else acr_quic_sansio_core__lp_dec(s, tail(f4), n))
        f6 = (None if (f5 is None) else acr_quic_sansio_core__lp_dec(s, tail(f5), n))
        f7 = (None if (f6 is None) else acr_quic_sansio_core__lp_dec(s, tail(f6), n))
        f8 = (None if (f7 is None) else acr_quic_sansio_core__lp_dec(s, tail(f7), n))
        f9 = (None if (f8 is None) else acr_quic_sansio_core__lp_dec(s, tail(f8), n))
        if ((f9 is None) or (not al_num_eq(tail(f9), n))):
            return None
        else:
            return acr_quic_sansio_core__make_hsstate(
                al_int(acr_quic_sansio_core__lp_val(f0)),
                al_int(acr_quic_sansio_core__lp_val(f1)),
                al_int(acr_quic_sansio_core__lp_val(f2)),
                al_int(acr_quic_sansio_core__lp_val(f3)),
                al_int(acr_quic_sansio_core__lp_val(f4)),
                acr_quic_sansio_core__lp_val(f5),
                acr_quic_sansio_core__lp_val(f6),
                acr_quic_sansio_core__lp_val(f7),
                acr_quic_sansio_core__lp_val(f8),
                acr_quic_sansio_core__lp_val(f9)
            )

# Parse post-FIN pending Handshake TX handle "QHSF:<hs-sl>" (used solely to seal Client Finished once).
# local
def acr_quic_sansio_core__parse_pending_hs_sl(s: str) -> int:
    if ((al_len(s) > 5) and al_equal(al_sub(s, 0, 5), "QHSF:")):
        return al_int(al_sub(s, 5, al_len(s)))
    else:
        return 0

# Parse previous-epoch 1-RTT RX secret handle "QPRV:<prev-sl>" (transient 3-PTO KU overlap window).
# local
def acr_quic_sansio_core__parse_prev_rx_sl(s: str) -> int:
    if ((al_len(s) > 5) and al_equal(al_sub(s, 0, 5), "QPRV:")):
        return al_int(al_sub(s, 5, al_len(s)))
    else:
        return 0

# Wipe every SecretSlot referenced by HsState.
# local
def acr_quic_sansio_core__wipe_hs_state_bang(h: AcrQuicSansioCore__HsState | None) -> bool:
    if (h is None):
        return None
    else:
        _1 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__hsstate_init_sl(h))
        _2 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__hsstate_hs_sl(h))
        _3 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__hsstate_wrap_sl(h))
        _4 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__hsstate_hs_sec_sl(h))
        return True

# Initialize a pure sans-I/O QUIC crypto context from orig-dcid, client-scid, and a 32-byte seed.
# Moves seed and Initial secrets immediately into non-moving wipeable SecretSlots.
def acr_quic_sansio_core__qso_init_ctx(session_id: int, gen: int, orig_dcid: str, client_scid: str, seed32: str) -> r.Result[AcrQuicSansioCore__QsoCtx, str]:
    if ((al_len(orig_dcid) < 1) or (al_len(orig_dcid) > 20)):
        return r.err("ERR_ARG")
    elif (al_len(client_scid) > 20):
        return r.err("ERR_ARG")
    elif (not al_num_eq(al_len(seed32), 32)):
        return r.err("ERR_ARG")
    else:
        init_sl = acr_quic_sansio_core__derive_initial_pair_slot(orig_dcid)
        wrap_sl = secret_slot_from_bytes(c.sha256(("qso-wrap:" + seed32)))
        hs = acr_quic_sansio_core__make_hsstate(0, init_sl, 0, wrap_sl, 0, client_scid, orig_dcid, "", "", "")
        return r.ok(
            acr_quic_sansio_core__make_qsoctx(
                session_id,
                gen,
                acr_quic_sansio_core__qso_suite_gcm128(),
                acr_quic_sansio_core__qso_aead_limit_gcm(),
                0,
                0,
                0,
                0,
                None,
                None,
                init_sl,
                acr_quic_sansio_core__encode_hs_state(hs)
            )
        )

# Re-key Initial secrets after a verified RFC 9000 Retry packet (Stage 0/1 only; wipes previous Initial
# SecretSlot and resets handshake transcript/buffer for the post-Retry ClientHello).
def acr_quic_sansio_core__qso_rekey_initial_bang(cr: AcrQuicSansioCore__QsoCtx, retry_scid: str) -> r.Result[AcrQuicSansioCore__QsoCtx, str]:
    hs = acr_quic_sansio_core__decode_hs_state(acr_quic_sansio_core__qsoctx_hs_state(cr))
    if (al_truthy(acr_quic_sansio_core__qsoctx_scrubbed(cr)) or (hs is None)):
        return r.err("ERR_STATE")
    elif ((not al_num_eq(acr_quic_sansio_core__hsstate_stage(hs), 0)) and
        (not al_num_eq(acr_quic_sansio_core__hsstate_stage(hs), 1))):
        return r.err("ERR_STATE")
    elif ((al_len(retry_scid) < 1) or (al_len(retry_scid) > 20)):
        return r.err("ERR_ARG")
    else:
        _w = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__hsstate_init_sl(hs))
        ninit = acr_quic_sansio_core__derive_initial_pair_slot(retry_scid)
        hs2 = acr_quic_sansio_core__make_hsstate(
            0,
            ninit,
            acr_quic_sansio_core__hsstate_hs_sl(hs),
            acr_quic_sansio_core__hsstate_wrap_sl(hs),
            acr_quic_sansio_core__hsstate_hs_sec_sl(hs),
            acr_quic_sansio_core__hsstate_client_scid(hs),
            acr_quic_sansio_core__hsstate_orig_dcid(hs),
            "",
            "",
            ""
        )
        return r.ok(
            acr_quic_sansio_core__make_qsoctx(
                acr_quic_sansio_core__qsoctx_session_id(cr),
                acr_quic_sansio_core__qsoctx_gen(cr),
                acr_quic_sansio_core__qsoctx_suite_id(cr),
                acr_quic_sansio_core__qsoctx_aead_limit(cr),
                acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr),
                acr_quic_sansio_core__qsoctx_tx_ku_epoch(cr),
                acr_quic_sansio_core__qsoctx_cur_rx_phase(cr),
                acr_quic_sansio_core__qsoctx_cur_tx_phase(cr),
                acr_quic_sansio_core__qsoctx_prev_key_live(cr),
                None,
                ninit,
                acr_quic_sansio_core__encode_hs_state(hs2)
            )
        )

# Discard Handshake keys upon RFC 9001 Section 4.9.2 handshake confirmation (HANDSHAKE_DONE):
# wipes the retained post-FIN Handshake SecretSlot and clears hs-state to "".
def acr_quic_sansio_core__qso_discard_hs_keys_bang(cr: AcrQuicSansioCore__QsoCtx) -> AcrQuicSansioCore__QsoCtx:
    pend_sl = acr_quic_sansio_core__parse_pending_hs_sl(acr_quic_sansio_core__qsoctx_hs_state(cr))
    if (pend_sl <= 0):
        return cr
    else:
        _w = acr_quic_sansio_core__wipe_sl(pend_sl)
        return acr_quic_sansio_core__make_qsoctx(
            acr_quic_sansio_core__qsoctx_session_id(cr),
            acr_quic_sansio_core__qsoctx_gen(cr),
            acr_quic_sansio_core__qsoctx_suite_id(cr),
            acr_quic_sansio_core__qsoctx_aead_limit(cr),
            acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr),
            acr_quic_sansio_core__qsoctx_tx_ku_epoch(cr),
            acr_quic_sansio_core__qsoctx_cur_rx_phase(cr),
            acr_quic_sansio_core__qsoctx_cur_tx_phase(cr),
            acr_quic_sansio_core__qsoctx_prev_key_live(cr),
            acr_quic_sansio_core__qsoctx_scrubbed(cr),
            acr_quic_sansio_core__qsoctx_opaque_handle(cr),
            ""
        )

# Retire previous-epoch 1-RTT RX SecretSlot after RFC 9001 Section 6.5 3-PTO reordering window,
# restoring hs-state == "" and prev-key-live == nil for strict forward secrecy.
def acr_quic_sansio_core__qso_ku_retire_prev_bang(cr: AcrQuicSansioCore__QsoCtx) -> AcrQuicSansioCore__QsoCtx:
    prev_sl = acr_quic_sansio_core__parse_prev_rx_sl(acr_quic_sansio_core__qsoctx_hs_state(cr))
    if ((prev_sl <= 0) and (not al_truthy(acr_quic_sansio_core__qsoctx_prev_key_live(cr)))):
        return cr
    else:
        _w = acr_quic_sansio_core__wipe_sl(prev_sl)
        return acr_quic_sansio_core__make_qsoctx(
            acr_quic_sansio_core__qsoctx_session_id(cr),
            acr_quic_sansio_core__qsoctx_gen(cr),
            acr_quic_sansio_core__qsoctx_suite_id(cr),
            acr_quic_sansio_core__qsoctx_aead_limit(cr),
            acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr),
            acr_quic_sansio_core__qsoctx_tx_ku_epoch(cr),
            acr_quic_sansio_core__qsoctx_cur_rx_phase(cr),
            acr_quic_sansio_core__qsoctx_cur_tx_phase(cr),
            None,
            acr_quic_sansio_core__qsoctx_scrubbed(cr),
            acr_quic_sansio_core__qsoctx_opaque_handle(cr),
            ""
        )

# Unconditionally wipe EVERY live SecretSlot (handshake + pending FIN + prev RX + 1-RTT) and clear hs-state to "".
def acr_quic_sansio_core__qso_scrub_keys_bang(cr: AcrQuicSansioCore__QsoCtx) -> AcrQuicSansioCore__QsoCtx:
    _1 = acr_quic_sansio_core__wipe_hs_state_bang(acr_quic_sansio_core__decode_hs_state(acr_quic_sansio_core__qsoctx_hs_state(cr)))
    _2 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__parse_pending_hs_sl(acr_quic_sansio_core__qsoctx_hs_state(cr)))
    _3 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__parse_prev_rx_sl(acr_quic_sansio_core__qsoctx_hs_state(cr)))
    _4 = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__qsoctx_opaque_handle(cr))
    return acr_quic_sansio_core__make_qsoctx(
        acr_quic_sansio_core__qsoctx_session_id(cr),
        acr_quic_sansio_core__qsoctx_gen(cr),
        acr_quic_sansio_core__qsoctx_suite_id(cr),
        acr_quic_sansio_core__qsoctx_aead_limit(cr),
        acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr),
        acr_quic_sansio_core__qsoctx_tx_ku_epoch(cr),
        acr_quic_sansio_core__qsoctx_cur_rx_phase(cr),
        acr_quic_sansio_core__qsoctx_cur_tx_phase(cr),
        None,
        True,
        0,
        ""
    )

# True iff cr is unwiped and its opaque-handle SecretSlot is live.
def acr_quic_sansio_core__qso_slots_live_p(cr: AcrQuicSansioCore__QsoCtx) -> bool:
    return (
        (
            secret_slot_live_p(acr_quic_sansio_core__qsoctx_opaque_handle(cr))
            if (acr_quic_sansio_core__qsoctx_opaque_handle(cr) > 0)
            else None
        )
        if (not al_truthy(acr_quic_sansio_core__qsoctx_scrubbed(cr)))
        else None
    )

# Compute the 16-byte RFC 9001 Section 5.8 Retry Integrity Tag over orig-dcid and retry-pkt-without-tag.
def acr_quic_sansio_core__qso_compute_retry_tag(orig_dcid: str, retry_no_tag: str) -> str:
    key = acr_quic_sansio_core__hx("be0c690b9f66575a1d766b54e368c84e")
    nonce = acr_quic_sansio_core__hx("461599d35d632bf2239825bb")
    pseudo = (bytes_byte(al_len(orig_dcid)) + orig_dcid + retry_no_tag)
    return bytes_aes128_gcm_seal(key, nonce, pseudo, "")

# Verify RFC 9001 Section 5.8 Retry Integrity Tag on raw-retry-pkt in constant time.
def acr_quic_sansio_core__qso_verify_retry_tag(orig_dcid: str, raw_retry_pkt: str) -> bool:
    n = al_len(raw_retry_pkt)
    if ((al_len(orig_dcid) > 20) or (n < 17)):
        return None
    else:
        want = acr_quic_sansio_core__qso_compute_retry_tag(orig_dcid, al_sub(raw_retry_pkt, 0, al_wrap((n - 16))))
        got = al_sub(raw_retry_pkt, al_wrap((n - 16)), n)
        return c.ct_eq(want, got)

# Seal an Initial packet (client TX = [0..32) of init-sl).
def acr_quic_sansio_core__qso_seal_initial(cr: AcrQuicSansioCore__QsoCtx, pn: int, hdr: str, pt: str) -> r.Result[tuple[AcrQuicSansioCore__QsoCtx, str], str]:
    hs = acr_quic_sansio_core__decode_hs_state(acr_quic_sansio_core__qsoctx_hs_state(cr))
    if (al_truthy(acr_quic_sansio_core__qsoctx_scrubbed(cr)) or (hs is None)):
        return r.err("ERR_STATE")
    else:
        ct = acr_quic_sansio_core__seal_from_sec_slice(acr_quic_sansio_core__hsstate_init_sl(hs), 0, pn, hdr, pt)
        if (ct is None):
            return r.err("ERR_PROTO")
        else:
            return r.ok(cons(cr, ct))

# Open an Initial packet (client RX = [32..64) of init-sl).
def acr_quic_sansio_core__qso_open_initial(cr: AcrQuicSansioCore__QsoCtx, pn: int, hdr: str, ct: str) -> r.Result[tuple[AcrQuicSansioCore__QsoCtx, str], str]:
    hs = acr_quic_sansio_core__decode_hs_state(acr_quic_sansio_core__qsoctx_hs_state(cr))
    if (al_truthy(acr_quic_sansio_core__qsoctx_scrubbed(cr)) or (hs is None)):
        return r.err("ERR_STATE")
    else:
        pt = acr_quic_sansio_core__open_from_sec_slice(acr_quic_sansio_core__hsstate_init_sl(hs), 32, pn, hdr, ct)
        if (pt is None):
            return r.err("ERR_PROTO")
        else:
            return r.ok(cons(cr, pt))

# Seal a Handshake packet (client TX = [0..32) of hs-sl); keeps QHSF:<hs-sl> alive for HP masking and
# Client Finished retransmission until explicit qso-discard-hs-keys! on HANDSHAKE_DONE or qso-scrub-keys!.
def acr_quic_sansio_core__qso_seal_hs(cr: AcrQuicSansioCore__QsoCtx, pn: int, hdr: str, pt: str) -> r.Result[tuple[AcrQuicSansioCore__QsoCtx, str], str]:
    hs = acr_quic_sansio_core__decode_hs_state(acr_quic_sansio_core__qsoctx_hs_state(cr))
    pend_sl = acr_quic_sansio_core__parse_pending_hs_sl(acr_quic_sansio_core__qsoctx_hs_state(cr))
    if al_truthy(acr_quic_sansio_core__qsoctx_scrubbed(cr)):
        return r.err("ERR_STATE")
    elif ((not (hs is None)) and (acr_quic_sansio_core__hsstate_hs_sl(hs) > 0)):
        ct = acr_quic_sansio_core__seal_from_sec_slice(acr_quic_sansio_core__hsstate_hs_sl(hs), 0, pn, hdr, pt)
        if (ct is None):
            return r.err("ERR_PROTO")
        else:
            return r.ok(cons(cr, ct))
    elif (pend_sl > 0):
        ct = acr_quic_sansio_core__seal_from_sec_slice(pend_sl, 0, pn, hdr, pt)
        if (ct is None):
            return r.err("ERR_PROTO")
        else:
            return r.ok(cons(cr, ct))
    else:
        return r.err("ERR_STATE")

# Open a Handshake packet (client RX = [32..64) of hs-sl, including Handshake ACKs while QHSF:<hs-sl> is live).
def acr_quic_sansio_core__qso_open_hs(cr: AcrQuicSansioCore__QsoCtx, pn: int, hdr: str, ct: str) -> r.Result[tuple[AcrQuicSansioCore__QsoCtx, str], str]:
    hs = acr_quic_sansio_core__decode_hs_state(acr_quic_sansio_core__qsoctx_hs_state(cr))
    pend_sl = acr_quic_sansio_core__parse_pending_hs_sl(acr_quic_sansio_core__qsoctx_hs_state(cr))
    if al_truthy(acr_quic_sansio_core__qsoctx_scrubbed(cr)):
        return r.err("ERR_STATE")
    elif ((not (hs is None)) and (acr_quic_sansio_core__hsstate_hs_sl(hs) > 0)):
        pt = acr_quic_sansio_core__open_from_sec_slice(acr_quic_sansio_core__hsstate_hs_sl(hs), 32, pn, hdr, ct)
        if (pt is None):
            return r.err("ERR_PROTO")
        else:
            return r.ok(cons(cr, pt))
    elif (pend_sl > 0):
        pt = acr_quic_sansio_core__open_from_sec_slice(pend_sl, 32, pn, hdr, ct)
        if (pt is None):
            return r.err("ERR_PROTO")
        else:
            return r.ok(cons(cr, pt))
    else:
        return r.err("ERR_STATE")

# True iff cr holds an active 96-byte post-handshake 1-RTT SecretSlot.
# local
def acr_quic_sansio_core__app_1rtt_ready_p(cr: AcrQuicSansioCore__QsoCtx) -> bool:
    return (
        (
            (
                al_bool(al_num_eq(secret_slot_len(acr_quic_sansio_core__qsoctx_opaque_handle(cr)), 96))
                if al_truthy(secret_slot_live_p(acr_quic_sansio_core__qsoctx_opaque_handle(cr)))
                else None
            )
            if (acr_quic_sansio_core__qsoctx_opaque_handle(cr) > 0)
            else None
        )
        if (not al_truthy(acr_quic_sansio_core__qsoctx_scrubbed(cr)))
        else None
    )

# Seal a 1-RTT packet using cur_tx_sec at [0..32) of the 96 B SecretSlot.
def acr_quic_sansio_core__qso_seal_1rtt(cr: AcrQuicSansioCore__QsoCtx, pn: int, hdr: str, pt: str) -> r.Result[tuple[AcrQuicSansioCore__QsoCtx, str], str]:
    if (not al_truthy(acr_quic_sansio_core__app_1rtt_ready_p(cr))):
        return r.err("ERR_STATE")
    else:
        ct = acr_quic_sansio_core__seal_from_sec_slice(acr_quic_sansio_core__qsoctx_opaque_handle(cr), 0, pn, hdr, pt)
        if (ct is None):
            return r.err("ERR_PROTO")
        else:
            return r.ok(cons(cr, ct))

# Open a current-phase 1-RTT packet using cur_rx_sec at [32..64) of the 96 B SecretSlot.
def acr_quic_sansio_core__qso_open_1rtt_cur(cr: AcrQuicSansioCore__QsoCtx, pn: int, hdr: str, ct: str) -> r.Result[tuple[AcrQuicSansioCore__QsoCtx, str], str]:
    if (not al_truthy(acr_quic_sansio_core__app_1rtt_ready_p(cr))):
        return r.err("ERR_STATE")
    else:
        pt = acr_quic_sansio_core__open_from_sec_slice(acr_quic_sansio_core__qsoctx_opaque_handle(cr), 32, pn, hdr, ct)
        if (pt is None):
            return r.err("ERR_PROTO")
        else:
            return r.ok(cons(cr, pt))

# Open a reordered previous-phase 1-RTT packet using the retained prev_rx SecretSlot (only when prev-key-live).
def acr_quic_sansio_core__qso_open_1rtt_prev(cr: AcrQuicSansioCore__QsoCtx, pn: int, hdr: str, ct: str) -> r.Result[tuple[AcrQuicSansioCore__QsoCtx, str], str]:
    prev_sl = acr_quic_sansio_core__parse_prev_rx_sl(acr_quic_sansio_core__qsoctx_hs_state(cr))
    if ((not al_truthy(acr_quic_sansio_core__app_1rtt_ready_p(cr))) or
        (not al_truthy(acr_quic_sansio_core__qsoctx_prev_key_live(cr))) or
        (prev_sl <= 0)):
        return r.err("ERR_STATE")
    else:
        pt = acr_quic_sansio_core__open_from_sec_slice(prev_sl, 0, pn, hdr, ct)
        if (pt is None):
            return r.err("ERR_PROTO")
        else:
            return r.ok(cons(cr, pt))

# Probe a candidate opposite-phase 1-RTT packet under ku(cur_rx_sec) WITHOUT mutating cr;
# mints a valid QsoCandToken ONLY on AEAD authentication success.
def acr_quic_sansio_core__qso_open_1rtt_cand(cr: AcrQuicSansioCore__QsoCtx, pn: int, hdr: str, ct: str) -> r.Result[tuple[str, AcrQuicSansioCore__QsoCandToken], str]:
    if ((not al_truthy(acr_quic_sansio_core__app_1rtt_ready_p(cr))) or (pn < 0) or (al_len(ct) < 16)):
        return r.err("ERR_STATE")
    else:
        sl = acr_quic_sansio_core__qsoctx_opaque_handle(cr)
        cur_rx = secret_slot_slice(sl, 32, 32)
        cand_rx = secret_slot_hkdf_expand(1, cur_rx, acr_quic_sansio_core__hkdf_label_info(32, "quic ku", ""), 32)
        ks = secret_slot_hkdf_expand(1, cand_rx, acr_quic_sansio_core__hkdf_label_info(16, "quic key", ""), 16)
        iv = secret_slot_hkdf_iv12(1, cand_rx, acr_quic_sansio_core__hkdf_label_info(12, "quic iv", ""))
        pt = secret_slot_aead_open(1, ks, acr_quic_sansio_core__pn_nonce(iv, pn), hdr, ct)
        _w1 = acr_quic_sansio_core__wipe_sl(ks)
        _w2 = acr_quic_sansio_core__wipe_sl(cand_rx)
        _w3 = acr_quic_sansio_core__wipe_sl(cur_rx)
        if (pt is None):
            return r.err("ERR_PROTO")
        else:
            rx_ep = acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr)
            return r.ok(
                cons(
                    pt,
                    acr_quic_sansio_core__make_qsocandtoken(
                        acr_quic_sansio_core__qsoctx_session_id(cr),
                        acr_quic_sansio_core__qsoctx_gen(cr),
                        rx_ep,
                        al_wrap((rx_ep + 1)),
                        (acr_quic_sansio_core__qsoctx_cur_rx_phase(cr) ^ 1),
                        pn,
                        True
                    )
                )
            )

# Atomically commit a verified candidate RX Key Update and respond with TX rotation when rx_epoch' > tx_epoch
# (RFC 9001 Section 6.2), rejecting pre-confirmation KU and wiping superseded SecretSlots deterministically.
def acr_quic_sansio_core__qso_ku_commit_rx_and_respond_tx_bang(cr: AcrQuicSansioCore__QsoCtx, tok: AcrQuicSansioCore__QsoCandToken) -> r.Result[AcrQuicSansioCore__QsoCtx, str]:
    if ((not al_truthy(acr_quic_sansio_core__app_1rtt_ready_p(cr))) or
        (acr_quic_sansio_core__parse_pending_hs_sl(acr_quic_sansio_core__qsoctx_hs_state(cr)) > 0)):
        return r.err("ERR_STATE")
    elif ((not al_truthy(acr_quic_sansio_core__qsocandtoken_valid(tok))) or
        (not al_num_eq(acr_quic_sansio_core__qsocandtoken_session_id(tok), acr_quic_sansio_core__qsoctx_session_id(cr))) or
        (not al_num_eq(acr_quic_sansio_core__qsocandtoken_gen(tok), acr_quic_sansio_core__qsoctx_gen(cr))) or
        (not al_num_eq(acr_quic_sansio_core__qsocandtoken_prev_rx_epoch(tok), acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr))) or
        (not al_num_eq(acr_quic_sansio_core__qsocandtoken_next_rx_epoch(tok), al_wrap((acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr) + 1)))) or
        (not al_num_eq(acr_quic_sansio_core__qsocandtoken_next_phase(tok), (acr_quic_sansio_core__qsoctx_cur_rx_phase(cr) ^ 1)))):
        return r.err("ERR_PROTO")
    else:
        old_sl = acr_quic_sansio_core__qsoctx_opaque_handle(cr)
        old_prev = acr_quic_sansio_core__parse_prev_rx_sl(acr_quic_sansio_core__qsoctx_hs_state(cr))
        nrx_ep = acr_quic_sansio_core__qsocandtoken_next_rx_epoch(tok)
        rot_tx = al_bool((nrx_ep > acr_quic_sansio_core__qsoctx_tx_ku_epoch(cr)))
        old_tx = secret_slot_slice(old_sl, 0, 32)
        old_rx = secret_slot_slice(old_sl, 32, 32)
        tx_hp = secret_slot_slice(old_sl, 64, 16)
        rx_hp = secret_slot_slice(old_sl, 80, 16)
        new_rx = secret_slot_hkdf_expand(1, old_rx, acr_quic_sansio_core__hkdf_label_info(32, "quic ku", ""), 32)
        new_tx = (
            secret_slot_hkdf_expand(1, old_tx, acr_quic_sansio_core__hkdf_label_info(32, "quic ku", ""), 32)
            if al_truthy(rot_tx)
            else old_tx
        )
        new_sl = acr_quic_sansio_core__pack_1rtt_96(new_tx, new_rx, tx_hp, rx_hp)
        _w0 = acr_quic_sansio_core__wipe_sl(old_prev)
        _w1 = (acr_quic_sansio_core__wipe_sl(new_tx) if al_truthy(rot_tx) else None)
        _w2 = acr_quic_sansio_core__wipe_sl(new_rx)
        _w3 = acr_quic_sansio_core__wipe_sl(old_tx)
        _w5 = acr_quic_sansio_core__wipe_sl(tx_hp)
        _w6 = acr_quic_sansio_core__wipe_sl(rx_hp)
        _w7 = acr_quic_sansio_core__wipe_sl(old_sl)
        return r.ok(
            acr_quic_sansio_core__make_qsoctx(
                acr_quic_sansio_core__qsoctx_session_id(cr),
                acr_quic_sansio_core__qsoctx_gen(cr),
                acr_quic_sansio_core__qsoctx_suite_id(cr),
                acr_quic_sansio_core__qsoctx_aead_limit(cr),
                nrx_ep,
                (
                    al_wrap((acr_quic_sansio_core__qsoctx_tx_ku_epoch(cr) + 1))
                    if al_truthy(rot_tx)
                    else acr_quic_sansio_core__qsoctx_tx_ku_epoch(cr)
                ),
                acr_quic_sansio_core__qsocandtoken_next_phase(tok),
                (
                    (acr_quic_sansio_core__qsoctx_cur_tx_phase(cr) ^ 1)
                    if al_truthy(rot_tx)
                    else acr_quic_sansio_core__qsoctx_cur_tx_phase(cr)
                ),
                True,
                None,
                new_sl,
                ("QPRV:" + str(old_rx))
            )
        )

# Trusted QuicCryptoPort adapter bridge for os_net_quic_v1 Q8-verified peer Key Update: validates all
# epoch/phase/session/gen/trigger-pn invariants BEFORE mutating or discarding any retained QHSF Handshake
# SecretSlot (zero stale-slot side effects on error; callers must still authenticate via qso-open-1rtt-cand).
def acr_quic_sansio_core__qso_ku_commit_port_epoch_bang(cr: AcrQuicSansioCore__QsoCtx, sid: int, gen: int, prev_ep: int, next_ep: int, next_phase: int, trig_pn: int, valid: bool) -> r.Result[AcrQuicSansioCore__QsoCtx, str]:
    if (not al_truthy(acr_quic_sansio_core__app_1rtt_ready_p(cr))):
        return r.err("ERR_STATE")
    elif ((not al_truthy(valid)) or
        (trig_pn < 0) or
        (not al_num_eq(sid, acr_quic_sansio_core__qsoctx_session_id(cr))) or
        (not al_num_eq(gen, acr_quic_sansio_core__qsoctx_gen(cr))) or
        (not al_num_eq(prev_ep, acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr))) or
        (not al_num_eq(next_ep, al_wrap((acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr) + 1)))) or
        (not al_num_eq(next_phase, (acr_quic_sansio_core__qsoctx_cur_rx_phase(cr) ^ 1)))):
        return r.err("ERR_PROTO")
    else:
        c_clean = acr_quic_sansio_core__qso_discard_hs_keys_bang(cr)
        return acr_quic_sansio_core__qso_ku_commit_rx_and_respond_tx_bang(c_clean, acr_quic_sansio_core__make_qsocandtoken(sid, gen, prev_ep, next_ep, next_phase, trig_pn, True))

# Trusted QuicCryptoPort adapter bridge for os_net_quic_v1 Q8-confirmed local TX Key Update:
# validates 1-RTT readiness and tx_ku_epoch == rx_ku_epoch BEFORE discarding any retained QHSF slot.
def acr_quic_sansio_core__qso_ku_advance_tx_port_bang(cr: AcrQuicSansioCore__QsoCtx) -> r.Result[AcrQuicSansioCore__QsoCtx, str]:
    if ((not al_truthy(acr_quic_sansio_core__app_1rtt_ready_p(cr))) or
        (not al_num_eq(acr_quic_sansio_core__qsoctx_tx_ku_epoch(cr), acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr)))):
        return r.err("ERR_STATE")
    else:
        return acr_quic_sansio_core__qso_ku_advance_tx_bang(acr_quic_sansio_core__qso_discard_hs_keys_bang(cr))

# Locally initiate a 1-RTT TX Key Update (RFC 9001 Section 6.2): requires handshake confirmed
# (hs keys discarded) and tx_ku_epoch == rx_ku_epoch (no unconfirmed local update in flight).
def acr_quic_sansio_core__qso_ku_advance_tx_bang(cr: AcrQuicSansioCore__QsoCtx) -> r.Result[AcrQuicSansioCore__QsoCtx, str]:
    if ((not al_truthy(acr_quic_sansio_core__app_1rtt_ready_p(cr))) or
        (acr_quic_sansio_core__parse_pending_hs_sl(acr_quic_sansio_core__qsoctx_hs_state(cr)) > 0) or
        (not al_num_eq(acr_quic_sansio_core__qsoctx_tx_ku_epoch(cr), acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr)))):
        return r.err("ERR_STATE")
    else:
        old_sl = acr_quic_sansio_core__qsoctx_opaque_handle(cr)
        old_tx = secret_slot_slice(old_sl, 0, 32)
        cur_rx = secret_slot_slice(old_sl, 32, 32)
        tx_hp = secret_slot_slice(old_sl, 64, 16)
        rx_hp = secret_slot_slice(old_sl, 80, 16)
        new_tx = secret_slot_hkdf_expand(1, old_tx, acr_quic_sansio_core__hkdf_label_info(32, "quic ku", ""), 32)
        new_sl = acr_quic_sansio_core__pack_1rtt_96(new_tx, cur_rx, tx_hp, rx_hp)
        _w1 = acr_quic_sansio_core__wipe_sl(new_tx)
        _w2 = acr_quic_sansio_core__wipe_sl(old_tx)
        _w3 = acr_quic_sansio_core__wipe_sl(cur_rx)
        _w5 = acr_quic_sansio_core__wipe_sl(tx_hp)
        _w6 = acr_quic_sansio_core__wipe_sl(rx_hp)
        _w7 = acr_quic_sansio_core__wipe_sl(old_sl)
        return r.ok(
            acr_quic_sansio_core__make_qsoctx(
                acr_quic_sansio_core__qsoctx_session_id(cr),
                acr_quic_sansio_core__qsoctx_gen(cr),
                acr_quic_sansio_core__qsoctx_suite_id(cr),
                acr_quic_sansio_core__qsoctx_aead_limit(cr),
                acr_quic_sansio_core__qsoctx_rx_ku_epoch(cr),
                al_wrap((acr_quic_sansio_core__qsoctx_tx_ku_epoch(cr) + 1)),
                acr_quic_sansio_core__qsoctx_cur_rx_phase(cr),
                (acr_quic_sansio_core__qsoctx_cur_tx_phase(cr) ^ 1),
                acr_quic_sansio_core__qsoctx_prev_key_live(cr),
                None,
                new_sl,
                acr_quic_sansio_core__qsoctx_hs_state(cr)
            )
        )

# Compute 5-byte RFC 9001 Section 5.4.3 AES-128-ECB header protection mask for space (0/1/2 RX or 10/11/12 TX).
def acr_quic_sansio_core__qso_hp_mask(cr: AcrQuicSansioCore__QsoCtx, space: int, sample16: str) -> r.Result[str, str]:
    if (al_truthy(acr_quic_sansio_core__qsoctx_scrubbed(cr)) or (not al_num_eq(al_len(sample16), 16))):
        return r.err("ERR_STATE")
    elif (al_num_eq(space, 2) or al_num_eq(space, 12)):
        m = acr_quic_sansio_core__hp_from_1rtt_slice(acr_quic_sansio_core__qsoctx_opaque_handle(cr), (64 if al_num_eq(space, 12) else 80), sample16)
        if (m is None):
            return r.err("ERR_STATE")
        else:
            return r.ok(m)
    else:
        hs = acr_quic_sansio_core__decode_hs_state(acr_quic_sansio_core__qsoctx_hs_state(cr))
        pend_sl = acr_quic_sansio_core__parse_pending_hs_sl(acr_quic_sansio_core__qsoctx_hs_state(cr))
        if ((not (hs is None)) and (al_num_eq(space, 0) or al_num_eq(space, 10))):
            m = acr_quic_sansio_core__hp_from_sec_slice(acr_quic_sansio_core__hsstate_init_sl(hs), (0 if al_num_eq(space, 10) else 32), sample16)
            if (m is None):
                return r.err("ERR_STATE")
            else:
                return r.ok(m)
        elif ((not (hs is None)) and (al_num_eq(space, 1) or al_num_eq(space, 11))):
            m = acr_quic_sansio_core__hp_from_sec_slice(acr_quic_sansio_core__hsstate_hs_sl(hs), (0 if al_num_eq(space, 11) else 32), sample16)
            if (m is None):
                return r.err("ERR_STATE")
            else:
                return r.ok(m)
        elif ((pend_sl > 0) and (al_num_eq(space, 1) or al_num_eq(space, 11))):
            m = acr_quic_sansio_core__hp_from_sec_slice(pend_sl, (0 if al_num_eq(space, 11) else 32), sample16)
            if (m is None):
                return r.err("ERR_STATE")
            else:
                return r.ok(m)
        else:
            return r.err("ERR_STATE")

# Empty default QsoFacts before handshake verification.
# local
def acr_quic_sansio_core__empty_facts() -> AcrQuicSansioCore__QsoFacts:
    return acr_quic_sansio_core__make_qsofacts(0, 0, 0, 0, 0, "", 0, 0)

# Encode one QUIC transport parameter (id, bytes).
# local
def acr_quic_sansio_core__tp_bytes(id: int, b: str) -> str:
    return (acr_quic_sansio_core__enc_vlq(id) + acr_quic_sansio_core__enc_vlq(al_len(b)) + b)

# Encode one QUIC integer transport parameter.
# local
def acr_quic_sansio_core__tp_int(id: int, v: int) -> str:
    return acr_quic_sansio_core__tp_bytes(id, acr_quic_sansio_core__enc_vlq(v))

# Build client QUIC transport parameters carrying initial_source_connection_id and conservative limits.
# local
def acr_quic_sansio_core__build_client_tp(scid: str) -> str:
    return (acr_quic_sansio_core__tp_int(1, 30000) + acr_quic_sansio_core__tp_int(3, 1452) + acr_quic_sansio_core__tp_int(4, 1048576) + acr_quic_sansio_core__tp_int(5, 262144) + acr_quic_sansio_core__tp_int(6, 262144) + acr_quic_sansio_core__tp_int(7, 262144) + acr_quic_sansio_core__tp_int(8, 100) + acr_quic_sansio_core__tp_int(9, 100) + acr_quic_sansio_core__tp_int(14, 4) + acr_quic_sansio_core__tp_bytes(15, scid))

# Decode QUIC transport parameters into (map id -> raw bytes), rejecting duplicates and truncation.
# Parameter IDs span the full RFC 9000 62-bit VLQ range: IDs < 2^60 are stored by numeric i64 key in acc,
# while unknown IDs in [2^60, 2^62-1] have unique 8-byte wire encodings tracked in seen-hi for exact
# duplicate detection and skipped after checking their value length against remaining bytes (end - p).
# local
def acr_quic_sansio_core__decode_tp(s: str, off: int, end: int, acc: dict[int, str], seen_hi: dict[str, bool]) -> dict[int, str] | None:
    if (off >= end):
        return acc
    else:
        b0 = al_at(s, off)
        k = (b0 >> 6)
        if (al_num_eq(k, 3) and
            (al_wrap((off + 8)) <= end) and
            ((al_wrap(((b0 & 63) << 24)) | (al_wrap((al_at(s, al_wrap((off + 1))) << 16)) | bytes_u16be_at(s, al_wrap((off + 2))))) > 268435455)):
            raw_id = al_sub(s, off, al_wrap((off + 8)))
            len_r = acr_quic_sansio_core__dec_vlq(s, al_wrap((off + 8)), end)
            if ((len_r is None) or (raw_id in seen_hi)):
                return None
            else:
                p = tail(len_r)
                n = head(len_r)
                if ((n < 0) or (n > al_wrap((end - p)))):
                    return None
                else:
                    return acr_quic_sansio_core__decode_tp(s, al_wrap((p + n)), end, acc, map_put(seen_hi, raw_id, True))
        else:
            id_r = acr_quic_sansio_core__dec_vlq(s, off, end)
            if (id_r is None):
                return None
            else:
                len_r = acr_quic_sansio_core__dec_vlq(s, tail(id_r), end)
                if (len_r is None):
                    return None
                else:
                    p = tail(len_r)
                    n = head(len_r)
                    if ((n < 0) or (n > al_wrap((end - p))) or (head(id_r) in acc)):
                        return None
                    else:
                        return acr_quic_sansio_core__decode_tp(s, al_wrap((p + n)), end, map_put(acc, head(id_r), al_sub(s, p, al_wrap((p + n)))), seen_hi)

# Decode a raw QUIC transport_parameters extension body into (map id -> raw bytes) for IDs < 2^60, or nil on truncation or duplicates.
# Unknown IDs >= 2^60 (up to 2^62 - 1) are duplicate-checked and length-checked, then skipped rather than inserted into the map.
def acr_quic_sansio_core__qso_decode_transport_params(s: str) -> dict[int, str] | None:
    return acr_quic_sansio_core__decode_tp(s, 0, al_len(s), {}, {})

# Decode integer transport parameter or default/error (-1).
# local
def acr_quic_sansio_core__tp_get_int(m: dict[int, str], id: int, dflt: int) -> int:
    if (not (id in m)):
        return dflt
    else:
        raw = m.get(id)
        r0 = acr_quic_sansio_core__dec_vlq(raw, 0, al_len(raw))
        if ((not (r0 is None)) and al_num_eq(tail(r0), al_len(raw))):
            return head(r0)
        else:
            return -1

# Build TLS 1.3 QUIC ClientHello (ALPN "h3", TLS_AES_128_GCM_SHA256, X25519MLKEM768 + X25519, ext 0x0039).
# local
def acr_quic_sansio_core__build_quic_ch(sni: str, scid: str, seed32: str, kex_policy: int) -> r.Result[str, str]:
    rnd = tc.hkdf_expand_label_h(32, seed32, "qso ch random", "", 32)
    xpk = (
        ""
        if al_num_eq(kex_policy, 1)
        else (
            lambda xsk:
                (lambda __xar_m: (p if False else ("" if False else None)))(c.x25519_base(xsk))
        )(tc.hkdf_expand_label_h(32, seed32, "qso x25519", "", 32))
    )
    hyb_pk = (
        ""
        if al_num_eq(kex_policy, 2)
        else (
            lambda ml_seed, hyb_xsk:
                (lambda __xar_m: (p if False else ("" if False else None)))(kem.x25519_mlkem768_client_share(ml_seed, hyb_xsk))
        )(tc.hkdf_expand_label_h(32, seed32, "qso mlkem seed", "", 64), tc.hkdf_expand_label_h(32, seed32, "qso hyb x25519", "", 32))
    )
    if ((not al_num_eq(kex_policy, 1)) and (not al_num_eq(al_len(xpk), 32))):
        return r.err("ERR_PROTO")
    elif (al_num_eq(kex_policy, 1) and (not al_num_eq(al_len(hyb_pk), 1216))):
        return r.err("ERR_PROTO")
    else:
        sni_ext = (
            ""
            if al_num_eq(al_len(sni), 0)
            else acr_quic_sansio_core__tls_ext(0, acr_quic_sansio_core__vec16((bytes_byte(0) + acr_quic_sansio_core__vec16(sni))))
        )
        alpn_ext = acr_quic_sansio_core__tls_ext(16, acr_quic_sansio_core__vec16((bytes_byte(2) + "h3")))
        sv_ext = acr_quic_sansio_core__tls_ext(43, (bytes_byte(2) + acr_quic_sansio_core__u16be(772)))
        sa_ext = acr_quic_sansio_core__tls_ext(13, acr_quic_sansio_core__vec16((acr_quic_sansio_core__u16be(2055) + acr_quic_sansio_core__u16be(1027) + acr_quic_sansio_core__u16be(1283) + acr_quic_sansio_core__u16be(2052) + acr_quic_sansio_core__u16be(2308) + acr_quic_sansio_core__u16be(2309) + acr_quic_sansio_core__u16be(2310))))
        use_hyb = al_bool(al_num_eq(al_len(hyb_pk), 1216))
        only_hyb = (al_bool(al_num_eq(kex_policy, 1)) if al_truthy(use_hyb) else None)
        groups = (acr_quic_sansio_core__u16be(4588) if al_truthy(only_hyb) else ((acr_quic_sansio_core__u16be(4588) + acr_quic_sansio_core__u16be(29)) if al_truthy(use_hyb) else acr_quic_sansio_core__u16be(29)))
        shares = ((acr_quic_sansio_core__u16be(4588) + acr_quic_sansio_core__vec16(hyb_pk)) if al_truthy(only_hyb) else ((acr_quic_sansio_core__u16be(4588) + acr_quic_sansio_core__vec16(hyb_pk) + acr_quic_sansio_core__u16be(29) + acr_quic_sansio_core__vec16(xpk)) if al_truthy(use_hyb) else (acr_quic_sansio_core__u16be(29) + acr_quic_sansio_core__vec16(xpk))))
        sg_ext = acr_quic_sansio_core__tls_ext(10, acr_quic_sansio_core__vec16(groups))
        ks_ext = acr_quic_sansio_core__tls_ext(51, acr_quic_sansio_core__vec16(shares))
        tp_ext = acr_quic_sansio_core__tls_ext(57, acr_quic_sansio_core__build_client_tp(scid))
        exts = (sni_ext + alpn_ext + sv_ext + sa_ext + sg_ext + ks_ext + tp_ext)
        body = (acr_quic_sansio_core__u16be(771) + rnd + bytes_byte(0) + acr_quic_sansio_core__vec16(acr_quic_sansio_core__u16be(4865)) + (bytes_byte(1) + bytes_byte(0)) + acr_quic_sansio_core__vec16(exts))
        return r.ok(acr_quic_sansio_core__hs_wrap(1, body))

# Parse ServerHello extensions rejecting duplicates and malformed lengths on known extensions (43, 51).
# local
def acr_quic_sansio_core__parse_sh_exts(s: str, p: int, end: int, seen: dict[int, bool], ver: int, grp: int, sh: str) -> tuple[int, tuple[int, str]] | None:
    if al_num_eq(p, end):
        return cons(ver, cons(grp, sh))
    elif (al_wrap((p + 4)) > end):
        return None
    else:
        et = acr_quic_sansio_core__rd16(s, p)
        el = acr_quic_sansio_core__rd16(s, al_wrap((p + 2)))
        vp = al_wrap((p + 4))
        nxt = al_wrap((vp + el))
        if ((nxt > end) or (et in seen)):
            return None
        elif al_num_eq(et, 43):
            if (not al_num_eq(el, 2)):
                return None
            else:
                return acr_quic_sansio_core__parse_sh_exts(s, nxt, end, map_put(seen, et, True), acr_quic_sansio_core__rd16(s, vp), grp, sh)
        elif al_num_eq(et, 51):
            if (el < 4):
                return None
            else:
                g = acr_quic_sansio_core__rd16(s, vp)
                kl = acr_quic_sansio_core__rd16(s, al_wrap((vp + 2)))
                if (not al_num_eq(al_wrap((4 + kl)), el)):
                    return None
                else:
                    return acr_quic_sansio_core__parse_sh_exts(s, nxt, end, map_put(seen, et, True), ver, g, al_sub(s, al_wrap((vp + 4)), nxt))
        else:
            return acr_quic_sansio_core__parse_sh_exts(s, nxt, end, map_put(seen, et, True), ver, grp, sh)

# Parse ServerHello body, verifying legacy_version 0x0303, 0-byte echoed session ID, TLS 1.3 (0x0304),
# suite 0x1301, and rejecting HRR magic + RFC 8446 Section 4.1.3 downgrade sentinels.
# local
def acr_quic_sansio_core__parse_sh(body: str) -> tuple[int, str] | None:
    n = al_len(body)
    if (n < 40):
        return None
    else:
        lver = acr_quic_sansio_core__rd16(body, 0)
        rnd = al_sub(body, 2, 34)
        tail8 = al_sub(body, 26, 34)
        sid_len = al_at(body, 34)
        p1 = al_wrap((35 + sid_len))
        if ((not al_num_eq(lver, 771)) or
            (not al_num_eq(sid_len, 0)) or
            al_equal(rnd, acr_quic_sansio_core__hx("cf21ad74e59a6111be1d8c021e65b891c2a211167abb8c5e079e09e2c8a8339c")) or
            al_equal(tail8, acr_quic_sansio_core__hx("444f574e47524401")) or
            al_equal(tail8, acr_quic_sansio_core__hx("444f574e47524400")) or
            (al_wrap((p1 + 5)) > n)):
            return None
        else:
            cs = acr_quic_sansio_core__rd16(body, p1)
            comp = al_at(body, al_wrap((p1 + 2)))
            el = acr_quic_sansio_core__rd16(body, al_wrap((p1 + 3)))
            if ((not al_num_eq(cs, 4865)) or
                (not al_num_eq(comp, 0)) or
                (not al_num_eq(al_wrap((al_wrap((p1 + 5)) + el)), n))):
                return None
            else:
                ex = acr_quic_sansio_core__parse_sh_exts(body, al_wrap((p1 + 5)), n, {}, 0, 0, "")
                if ((ex is None) or (not al_num_eq(head(ex), 772))):
                    return None
                else:
                    return tail(ex)

# Parse EncryptedExtensions rejecting duplicates and malformed ALPN lengths; returns (alpn . tp-bytes) or nil.
# local
def acr_quic_sansio_core__parse_ee_loop(s: str, p: int, end: int, seen: dict[int, bool], alpn: str, tp: str) -> tuple[str, str] | None:
    if al_num_eq(p, end):
        return cons(alpn, tp)
    elif (al_wrap((p + 4)) > end):
        return None
    else:
        et = acr_quic_sansio_core__rd16(s, p)
        el = acr_quic_sansio_core__rd16(s, al_wrap((p + 2)))
        vp = al_wrap((p + 4))
        nxt = al_wrap((vp + el))
        if ((nxt > end) or (et in seen)):
            return None
        elif al_num_eq(et, 16):
            if (el < 4):
                return None
            else:
                ll = acr_quic_sansio_core__rd16(s, vp)
                pl = al_at(s, al_wrap((vp + 2)))
                if ((not al_num_eq(al_wrap((2 + ll)), el)) or
                    (not al_num_eq(al_wrap((1 + pl)), ll)) or
                    al_num_eq(pl, 0)):
                    return None
                else:
                    return acr_quic_sansio_core__parse_ee_loop(s, nxt, end, map_put(seen, et, True), al_sub(s, al_wrap((vp + 3)), nxt), tp)
        elif al_num_eq(et, 57):
            return acr_quic_sansio_core__parse_ee_loop(s, nxt, end, map_put(seen, et, True), alpn, al_sub(s, vp, nxt))
        else:
            return acr_quic_sansio_core__parse_ee_loop(s, nxt, end, map_put(seen, et, True), alpn, tp)

# Extract leaf DER certificate from a TLS 1.3 Certificate message body, requiring empty request context
# (RFC 8446 Section 4.4.2) and valid CertificateEntry extensions bounds, or "".
# local
def acr_quic_sansio_core__parse_cert_leaf(body: str) -> str:
    n = al_len(body)
    if ((n < 4) or (not al_num_eq(al_at(body, 0), 0))):
        return ""
    else:
        clen = acr_quic_sansio_core__rd24(body, 1)
        if ((not al_num_eq(al_wrap((4 + clen)), n)) or (clen < 5)):
            return ""
        else:
            dlen = acr_quic_sansio_core__rd24(body, 4)
            if ((dlen <= 0) or (al_wrap((9 + dlen)) > n)):
                return ""
            else:
                elen = acr_quic_sansio_core__rd16(body, al_wrap((7 + dlen)))
                if (al_wrap((al_wrap((9 + dlen)) + elen)) > n):
                    return ""
                else:
                    return al_sub(body, 7, al_wrap((7 + dlen)))

# True iff pins contains a 32-byte match for either SHA-256(spki-der) or raw 32-byte Ed25519 leaf pubkey.
# local
def acr_quic_sansio_core__pin_matches_p(pins: list[str], spki_pin: str, raw_ed: str) -> bool:
    if (pins is None):
        return None
    elif (al_num_eq(al_len(head(pins)), 32) and
        (al_truthy(c.ct_eq(head(pins), spki_pin)) or
            (al_num_eq(al_len(raw_ed), 32) and al_truthy(c.ct_eq(head(pins), raw_ed))))):
        return True
    else:
        return acr_quic_sansio_core__pin_matches_p(tail(pins), spki_pin, raw_ed)

# Verify TLS 1.3 CertificateVerify signature over transcript hash th using parsed leaf cert public key.
# local
def acr_quic_sansio_core__verify_leaf_cv(cert: xext.X509cert, scheme: int, sig: str, th: str) -> bool:
    msg = (acr_quic_sansio_core__zbytes(0) + "                                                                " + "TLS 1.3, server CertificateVerify" + bytes_byte(0) + th)
    pub = xext.x509cert_spki(cert)
    salg = (xext.make_sigalg("1.3.101.112", sym("ed25519"), None) if al_num_eq(scheme, 2055) else (xext.make_sigalg("1.2.840.10045.4.3.2", sym("ecdsa-sha256"), None) if al_num_eq(scheme, 1027) else (xext.make_sigalg("1.2.840.10045.4.3.3", sym("ecdsa-sha384"), None) if al_num_eq(scheme, 1283) else (xext.make_sigalg(
        "1.2.840.113549.1.1.10",
        sym("rsa-pss"),
        xext.make_pssparams(sym("sha256"), sym("sha256"), 32)
    ) if al_num_eq(scheme, 2052) else (xext.make_sigalg("2.16.840.1.101.3.4.3.17", sym("mldsa44"), None) if al_num_eq(scheme, 2308) else (xext.make_sigalg("2.16.840.1.101.3.4.3.18", sym("mldsa65"), None) if al_num_eq(scheme, 2309) else (xext.make_sigalg("2.16.840.1.101.3.4.3.19", sym("mldsa87"), None) if al_num_eq(scheme, 2310) else None)))))))
    if (salg is None):
        return None
    else:
        __xar_m = xver.x509_verify_signature(msg, salg, sig, pub, 2048, None)
        if False:
            return ok
        elif False:
            return None
        else:
            return None

# Walk TLS 1.3 Handshake flight messages (EE, Certificate, CertificateVerify, Finished) from buf.
# local
def acr_quic_sansio_core__parse_hs_flight(buf: str, p: int, n: int, acc: list[tuple[int, tuple[str, str]]]) -> r.Result[tuple[list[tuple[int, tuple[str, str]]], str], str]:
    if (al_wrap((n - p)) < 4):
        return r.ok(cons(reverse(acc), al_sub(buf, p, n)))
    else:
        mt = al_at(buf, p)
        ml = acr_quic_sansio_core__rd24(buf, al_wrap((p + 1)))
        if (ml > acr_quic_sansio_core__max_hs_buf()):
            return r.err("ERR_PROTO")
        elif (al_wrap((al_wrap((p + 4)) + ml)) > n):
            return r.ok(cons(reverse(acc), al_sub(buf, p, n)))
        else:
            end = al_wrap((al_wrap((p + 4)) + ml))
            return acr_quic_sansio_core__parse_hs_flight(buf, end, n, cons(cons(mt, cons(al_sub(buf, al_wrap((p + 4)), end), al_sub(buf, p, end))), acc))

# Complete Handshake flight verification (EE + Cert + CV + Fin), derive 1-RTT 128 B SecretSlot,
# wipe handshake SecretSlots, clear hs-state == "", and return Client Finished in tx-crypto-hs.
# local
def acr_quic_sansio_core__finish_hs_flight(cr: AcrQuicSansioCore__QsoCtx, hs: AcrQuicSansioCore__HsState, msgs: list[tuple[int, tuple[str, str]]], pol: AcrQuicSansioCore__QsoPolicy) -> r.Result[tuple[AcrQuicSansioCore__QsoCtx, AcrQuicSansioCore__QsoTlsStep], str]:
    if (not al_num_eq(al_len(msgs), 4)):
        return r.err("ERR_PROTO")
    else:
        m_ee = nth(0, msgs)
        m_ct = nth(1, msgs)
        m_cv = nth(2, msgs)
        m_fn = nth(3, msgs)
        if (not (al_num_eq(head(m_ee), 8) and
            al_num_eq(head(m_ct), 11) and
            al_num_eq(head(m_cv), 15) and
            al_num_eq(head(m_fn), 20))):
            return r.err("ERR_PROTO")
        else:
            ee_b = head(tail(m_ee))
            ee_r = (
                acr_quic_sansio_core__parse_ee_loop(ee_b, 2, al_len(ee_b), {}, "", "")
                if ((al_len(ee_b) >= 2) and
                    al_num_eq(al_wrap((2 + acr_quic_sansio_core__rd16(ee_b, 0))), al_len(ee_b)))
                else None
            )
            tpm = (None if (ee_r is None) else acr_quic_sansio_core__qso_decode_transport_params(tail(ee_r)))
            if ((ee_r is None) or (tpm is None) or al_num_eq(al_len(tail(ee_r)), 0)):
                return r.err("ERR_PROTO")
            else:
                alpn = head(ee_r)
                tp_odcid = al_map_get_or(tpm, 0, "")
                tp_iscid = al_map_get_or(tpm, 15, "")
                tp_md = acr_quic_sansio_core__tp_get_int(tpm, 4, 0)
                tp_sd_bl = acr_quic_sansio_core__tp_get_int(tpm, 5, 0)
                tp_sd_br = acr_quic_sansio_core__tp_get_int(tpm, 6, 0)
                tp_sd_u = acr_quic_sansio_core__tp_get_int(tpm, 7, 0)
                tp_mb = acr_quic_sansio_core__tp_get_int(tpm, 8, 0)
                tp_mu = acr_quic_sansio_core__tp_get_int(tpm, 9, 0)
                tp_ade = acr_quic_sansio_core__tp_get_int(tpm, 10, 3)
                tp_mad = acr_quic_sansio_core__tp_get_int(tpm, 11, 25)
                tp_acl = acr_quic_sansio_core__tp_get_int(tpm, 14, 2)
                tp_mig_bad = (al_bool((12 in tpm)) and al_bool((not al_num_eq(al_len(tpm.get(12)), 0))))
                rtok = al_map_get_or(tpm, 2, "")
                tp_ok = (
                    (
                        (
                            (
                                al_bool((15 in tpm)) and
                                (
                                    al_bool((al_len(tp_iscid) > 0)) and
                                    (
                                        al_bool((al_len(tp_iscid) <= 20)) and
                                        (
                                            (al_bool((not (2 in tpm))) or al_bool(al_num_eq(al_len(rtok), 16))) and
                                            (
                                                al_bool((not al_truthy(tp_mig_bad))) and
                                                (
                                                    al_bool((tp_md >= 0)) and
                                                    (
                                                        al_bool((tp_sd_bl >= 0)) and
                                                        (
                                                            al_bool((tp_sd_br >= 0)) and
                                                            (
                                                                al_bool((tp_sd_u >= 0)) and
                                                                (
                                                                    al_bool((tp_mb >= 0)) and
                                                                    (
                                                                        al_bool((tp_mu >= 0)) and
                                                                        (
                                                                            al_bool((tp_ade >= 0)) and
                                                                            (
                                                                                al_bool((tp_ade <= 20)) and
                                                                                (al_bool((tp_mad >= 0)) and (al_bool((tp_mad < 16384)) and al_bool((tp_acl >= 2))))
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
                            if al_truthy(c.ct_eq(tp_odcid, acr_quic_sansio_core__hsstate_orig_dcid(hs)))
                            else None
                        )
                        if (0 in tpm)
                        else None
                    )
                    if al_equal(alpn, "h3")
                    else None
                )
                leaf_der = acr_quic_sansio_core__parse_cert_leaf(head(tail(m_ct)))
                cert_r = (
                    x509.x509_parse_der(leaf_der)
                    if (al_truthy(tp_ok) and (al_len(leaf_der) > 0))
                    else r.err("bad")
                )
                cv_b = head(tail(m_cv))
                tr_ee = (acr_quic_sansio_core__hsstate_transcript(hs) + tail(tail(m_ee)))
                tr_ct = (tr_ee + tail(tail(m_ct)))
                tr_cv = (tr_ct + tail(tail(m_cv)))
                tr_sf = (tr_cv + tail(tail(m_fn)))
                __xar_m = cert_r
                if False:
                    return r.err("ERR_PROTO")
                elif False:
                    if ((al_len(cv_b) < 4) or
                        (not al_num_eq(al_wrap((4 + acr_quic_sansio_core__rd16(cv_b, 2))), al_len(cv_b)))):
                        return r.err("ERR_PROTO")
                    else:
                        cv_ok = acr_quic_sansio_core__verify_leaf_cv(cert, acr_quic_sansio_core__rd16(cv_b, 0), al_sub(cv_b, 4, al_len(cv_b)), c.sha256(tr_ct))
                        has_sni = al_bool((al_len(acr_quic_sansio_core__qsopolicy_sni(pol)) > 0))
                        san_ok = (
                            (lambda __xar_m_2: (ok if False else (None if False else None)))(xext.x509_verify_host(cert, acr_quic_sansio_core__qsopolicy_sni(pol), True))
                            if al_truthy(has_sni)
                            else None
                        )
                        spki_pin = c.sha256(xext.x509cert_spki_der(cert))
                        raw_ed = (lambda __xar_m_2: (pk if False else ""))(xext.x509cert_spki(cert))
                        pin_ok = acr_quic_sansio_core__pin_matches_p(acr_quic_sansio_core__qsopolicy_pins(pol), spki_pin, raw_ed)
                        sfin_raw = head(tail(m_fn))
                        fin_ok = (
                            None
                            if (not al_num_eq(al_len(sfin_raw), 32))
                            else (
                                lambda s_hs_sl:
                                    (
                                        lambda fk_s_sl:
                                            (
                                                lambda exp_sfin_sl:
                                                    (
                                                        lambda got_sfin_sl:
                                                            (
                                                                lambda eq_ok:
                                                                    (
                                                                        lambda _wf1:
                                                                            (
                                                                                lambda _wf2:
                                                                                    (
                                                                                        lambda _wf3:
                                                                                            (lambda _wf4: eq_ok)(acr_quic_sansio_core__wipe_sl(got_sfin_sl))
                                                                                    )(acr_quic_sansio_core__wipe_sl(exp_sfin_sl))
                                                                            )(acr_quic_sansio_core__wipe_sl(fk_s_sl))
                                                                    )(acr_quic_sansio_core__wipe_sl(s_hs_sl))
                                                            )(secret_slot_ct_eq(exp_sfin_sl, got_sfin_sl))
                                                    )(secret_slot_from_bytes(sfin_raw))
                                            )(secret_slot_hmac_into(1, fk_s_sl, c.sha256(tr_cv)))
                                    )(secret_slot_hkdf_expand(1, s_hs_sl, acr_quic_sansio_core__hkdf_label_info(32, "finished", ""), 32))
                            )(secret_slot_slice(acr_quic_sansio_core__hsstate_hs_sl(hs), 32, 32))
                        )
                        if ((not al_truthy(cv_ok)) or (not al_truthy(fin_ok))):
                            return r.err("ERR_PROTO")
                        elif ((not al_truthy(san_ok)) or (not al_truthy(pin_ok))):
                            return r.err("ERR_RIGHTS")
                        else:
                            hs_sec_sl = acr_quic_sansio_core__hsstate_hs_sec_sl(hs)
                            d_sl = secret_slot_hkdf_expand(
                                1,
                                hs_sec_sl,
                                acr_quic_sansio_core__hkdf_label_info(32, "derived", c.sha256("")),
                                32
                            )
                            master_sl = secret_slot_hmac_into(1, d_sl, acr_quic_sansio_core__zbytes(32))
                            th_sf = c.sha256(tr_sf)
                            c_ap_sl = secret_slot_hkdf_expand(
                                1,
                                master_sl,
                                acr_quic_sansio_core__hkdf_label_info(32, "c ap traffic", th_sf),
                                32
                            )
                            s_ap_sl = secret_slot_hkdf_expand(
                                1,
                                master_sl,
                                acr_quic_sansio_core__hkdf_label_info(32, "s ap traffic", th_sf),
                                32
                            )
                            tx_hp_sl = secret_slot_hkdf_expand(1, c_ap_sl, acr_quic_sansio_core__hkdf_label_info(16, "quic hp", ""), 16)
                            rx_hp_sl = secret_slot_hkdf_expand(1, s_ap_sl, acr_quic_sansio_core__hkdf_label_info(16, "quic hp", ""), 16)
                            slot96 = acr_quic_sansio_core__pack_1rtt_96(c_ap_sl, s_ap_sl, tx_hp_sl, rx_hp_sl)
                            fk_c = secret_slot_aead_open(
                                2,
                                acr_quic_sansio_core__hsstate_wrap_sl(hs),
                                acr_quic_sansio_core__zbytes(12),
                                "qso-fkc",
                                acr_quic_sansio_core__hsstate_wrapped_fkc(hs)
                            )
                            cfin_vd = (c.hmac_sha256(fk_c, th_sf) if ((not (fk_c is None)) and al_num_eq(al_len(fk_c), 32)) else "")
                            _wm1 = acr_quic_sansio_core__wipe_sl(d_sl)
                            _wm2 = acr_quic_sansio_core__wipe_sl(master_sl)
                            _wm3 = acr_quic_sansio_core__wipe_sl(c_ap_sl)
                            _wm4 = acr_quic_sansio_core__wipe_sl(s_ap_sl)
                            _wm6 = acr_quic_sansio_core__wipe_sl(tx_hp_sl)
                            _wm7 = acr_quic_sansio_core__wipe_sl(rx_hp_sl)
                            _wi = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__hsstate_init_sl(hs))
                            _ww = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__hsstate_wrap_sl(hs))
                            _ws = acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__hsstate_hs_sec_sl(hs))
                            hyb_bit = (1 if al_num_eq(acr_quic_sansio_core__hsstate_stage(hs), 2) else 0)
                            if (not al_num_eq(al_len(cfin_vd), 32)):
                                acr_quic_sansio_core__wipe_sl(acr_quic_sansio_core__hsstate_hs_sl(hs))
                                acr_quic_sansio_core__wipe_sl(slot96)
                                return r.err("ERR_STATE")
                            else:
                                cfin_msg = acr_quic_sansio_core__hs_wrap(20, cfin_vd)
                                cr2 = acr_quic_sansio_core__make_qsoctx(
                                    acr_quic_sansio_core__qsoctx_session_id(cr),
                                    acr_quic_sansio_core__qsoctx_gen(cr),
                                    acr_quic_sansio_core__qso_suite_gcm128(),
                                    acr_quic_sansio_core__qsoctx_aead_limit(cr),
                                    0,
                                    0,
                                    0,
                                    0,
                                    None,
                                    None,
                                    slot96,
                                    ("QHSF:" + str(acr_quic_sansio_core__hsstate_hs_sl(hs)))
                                )
                                facts = acr_quic_sansio_core__make_qsofacts(
                                    772,
                                    0,
                                    (1 if al_truthy(san_ok) else 0),
                                    (1 if al_truthy(pin_ok) else 0),
                                    hyb_bit,
                                    alpn,
                                    0,
                                    1
                                )
                                step = acr_quic_sansio_core__make_qsotlsstep(
                                    "",
                                    cfin_msg,
                                    True,
                                    True,
                                    True,
                                    alpn,
                                    tp_iscid,
                                    tp_odcid,
                                    al_map_get_or(tpm, 16, ""),
                                    tp_md,
                                    tp_sd_br,
                                    tp_mb,
                                    tp_mu,
                                    rtok,
                                    facts
                                )
                                return r.ok(cons(cr2, step))
                else:
                    return None

# Execute one pure TLS-over-QUIC 1.3 handshake step (Initial CH/SH with fragmented SH buffering, or
# Handshake EE+Cert+CV+Fin). Requires a 32-byte eph-seed32 during Stages 0 and 1.
def acr_quic_sansio_core__qso_tls_step(cr: AcrQuicSansioCore__QsoCtx, space: int, in_crypto: str, pol: AcrQuicSansioCore__QsoPolicy, eph_seed32: str) -> r.Result[tuple[AcrQuicSansioCore__QsoCtx, AcrQuicSansioCore__QsoTlsStep], str]:
    hs = acr_quic_sansio_core__decode_hs_state(acr_quic_sansio_core__qsoctx_hs_state(cr))
    if (al_truthy(acr_quic_sansio_core__qsoctx_scrubbed(cr)) or (hs is None)):
        return r.err("ERR_STATE")
    elif (al_num_eq(acr_quic_sansio_core__hsstate_stage(hs), 0) and
        al_num_eq(space, acr_quic_sansio_core__qso_space_initial()) and
        al_num_eq(al_len(in_crypto), 0)):
        if (not al_num_eq(al_len(eph_seed32), 32)):
            return r.err("ERR_ARG")
        else:
            __xar_m = acr_quic_sansio_core__build_quic_ch(acr_quic_sansio_core__qsopolicy_sni(pol), acr_quic_sansio_core__hsstate_client_scid(hs), eph_seed32, acr_quic_sansio_core__qsopolicy_kex_policy(pol))
            if False:
                return r.err(e)
            elif False:
                hs2 = acr_quic_sansio_core__make_hsstate(
                    1,
                    acr_quic_sansio_core__hsstate_init_sl(hs),
                    0,
                    acr_quic_sansio_core__hsstate_wrap_sl(hs),
                    0,
                    acr_quic_sansio_core__hsstate_client_scid(hs),
                    acr_quic_sansio_core__hsstate_orig_dcid(hs),
                    ch,
                    "",
                    ""
                )
                cr2 = acr_quic_sansio_core__make_qsoctx(
                    acr_quic_sansio_core__qsoctx_session_id(cr),
                    acr_quic_sansio_core__qsoctx_gen(cr),
                    acr_quic_sansio_core__qsoctx_suite_id(cr),
                    acr_quic_sansio_core__qsoctx_aead_limit(cr),
                    0,
                    0,
                    0,
                    0,
                    None,
                    None,
                    acr_quic_sansio_core__hsstate_init_sl(hs),
                    acr_quic_sansio_core__encode_hs_state(hs2)
                )
                st0 = acr_quic_sansio_core__make_qsotlsstep(
                    ch,
                    "",
                    None,
                    None,
                    None,
                    "",
                    "",
                    "",
                    "",
                    0,
                    0,
                    0,
                    0,
                    "",
                    acr_quic_sansio_core__empty_facts()
                )
                return r.ok(cons(cr2, st0))
            else:
                return None
    elif (al_num_eq(acr_quic_sansio_core__hsstate_stage(hs), 1) and
        al_num_eq(space, acr_quic_sansio_core__qso_space_initial())):
        shbuf = (acr_quic_sansio_core__hsstate_hs_buf(hs) + in_crypto)
        if (not al_num_eq(al_len(eph_seed32), 32)):
            return r.err("ERR_ARG")
        elif (al_len(shbuf) > acr_quic_sansio_core__max_hs_buf()):
            return r.err("ERR_PROTO")
        elif (al_len(shbuf) < 4):
            hs2 = acr_quic_sansio_core__make_hsstate(
                1,
                acr_quic_sansio_core__hsstate_init_sl(hs),
                0,
                acr_quic_sansio_core__hsstate_wrap_sl(hs),
                0,
                acr_quic_sansio_core__hsstate_client_scid(hs),
                acr_quic_sansio_core__hsstate_orig_dcid(hs),
                acr_quic_sansio_core__hsstate_transcript(hs),
                shbuf,
                ""
            )
            cr2 = acr_quic_sansio_core__make_qsoctx(
                acr_quic_sansio_core__qsoctx_session_id(cr),
                acr_quic_sansio_core__qsoctx_gen(cr),
                acr_quic_sansio_core__qsoctx_suite_id(cr),
                acr_quic_sansio_core__qsoctx_aead_limit(cr),
                0,
                0,
                0,
                0,
                None,
                None,
                acr_quic_sansio_core__hsstate_init_sl(hs),
                acr_quic_sansio_core__encode_hs_state(hs2)
            )
            return r.ok(
                cons(
                    cr2,
                    acr_quic_sansio_core__make_qsotlsstep(
                        "",
                        "",
                        None,
                        None,
                        None,
                        "",
                        "",
                        "",
                        "",
                        0,
                        0,
                        0,
                        0,
                        "",
                        acr_quic_sansio_core__empty_facts()
                    )
                )
            )
        else:
            mt = al_at(shbuf, 0)
            ml = acr_quic_sansio_core__rd24(shbuf, 1)
            if ((not al_num_eq(mt, 2)) or (ml > acr_quic_sansio_core__max_hs_buf())):
                return r.err("ERR_PROTO")
            elif (al_len(shbuf) < al_wrap((4 + ml))):
                hs2 = acr_quic_sansio_core__make_hsstate(
                    1,
                    acr_quic_sansio_core__hsstate_init_sl(hs),
                    0,
                    acr_quic_sansio_core__hsstate_wrap_sl(hs),
                    0,
                    acr_quic_sansio_core__hsstate_client_scid(hs),
                    acr_quic_sansio_core__hsstate_orig_dcid(hs),
                    acr_quic_sansio_core__hsstate_transcript(hs),
                    shbuf,
                    ""
                )
                cr2 = acr_quic_sansio_core__make_qsoctx(
                    acr_quic_sansio_core__qsoctx_session_id(cr),
                    acr_quic_sansio_core__qsoctx_gen(cr),
                    acr_quic_sansio_core__qsoctx_suite_id(cr),
                    acr_quic_sansio_core__qsoctx_aead_limit(cr),
                    0,
                    0,
                    0,
                    0,
                    None,
                    None,
                    acr_quic_sansio_core__hsstate_init_sl(hs),
                    acr_quic_sansio_core__encode_hs_state(hs2)
                )
                return r.ok(
                    cons(
                        cr2,
                        acr_quic_sansio_core__make_qsotlsstep(
                            "",
                            "",
                            None,
                            None,
                            None,
                            "",
                            "",
                            "",
                            "",
                            0,
                            0,
                            0,
                            0,
                            "",
                            acr_quic_sansio_core__empty_facts()
                        )
                    )
                )
            elif (not al_num_eq(al_wrap((4 + ml)), al_len(shbuf))):
                return r.err("ERR_PROTO")
            else:
                sh = acr_quic_sansio_core__parse_sh(al_sub(shbuf, 4, al_len(shbuf)))
                if (sh is None):
                    return r.err("ERR_PROTO")
                else:
                    grp = head(sh)
                    peer_share = tail(sh)
                    is_hyb = al_bool(al_num_eq(grp, 4588))
                    pol_ok = (is_hyb if al_num_eq(acr_quic_sansio_core__qsopolicy_kex_policy(pol), 1) else (al_bool(al_num_eq(grp, 29)) if al_num_eq(acr_quic_sansio_core__qsopolicy_kex_policy(pol), 2) else (is_hyb if al_truthy(is_hyb) else al_bool(al_num_eq(grp, 29)))))
                    ss = ("" if (not al_truthy(pol_ok)) else ((
                        lambda ml_seed, hxsk:
                            (lambda __xar_m: (s if False else ("" if False else None)))(kem.x25519_mlkem768_client_decaps(ml_seed, hxsk, peer_share))
                    )(tc.hkdf_expand_label_h(32, eph_seed32, "qso mlkem seed", "", 64), tc.hkdf_expand_label_h(32, eph_seed32, "qso hyb x25519", "", 32)) if (al_truthy(is_hyb) and al_num_eq(al_len(peer_share), 1120)) else ((
                        lambda xsk:
                            (lambda __xar_m: (s if False else ("" if False else None)))(c.x25519(xsk, peer_share))
                    )(tc.hkdf_expand_label_h(32, eph_seed32, "qso x25519", "", 32)) if (al_num_eq(grp, 29) and al_num_eq(al_len(peer_share), 32)) else "")))
                    if al_num_eq(al_len(ss), 0):
                        return r.err("ERR_PROTO")
                    else:
                        tr = (acr_quic_sansio_core__hsstate_transcript(hs) + shbuf)
                        th = c.sha256(tr)
                        early = c.hkdf_extract(acr_quic_sansio_core__zbytes(32), acr_quic_sansio_core__zbytes(32))
                        d0 = tc.derive_secret_h(32, early, "derived", "")
                        hs_sec_raw = c.hkdf_extract(d0, ss)
                        hs_sec_sl = secret_slot_from_bytes(hs_sec_raw)
                        c_hs_raw = tc.hkdf_expand_label_h(32, hs_sec_raw, "c hs traffic", th, 32)
                        fk_c_raw = tc.hkdf_expand_label_h(32, c_hs_raw, "finished", "", 32)
                        wrapped_fkc = secret_slot_aead_seal(
                            2,
                            acr_quic_sansio_core__hsstate_wrap_sl(hs),
                            acr_quic_sansio_core__zbytes(12),
                            "qso-fkc",
                            fk_c_raw
                        )
                        c_hs_sl = secret_slot_hkdf_expand(
                            1,
                            hs_sec_sl,
                            acr_quic_sansio_core__hkdf_label_info(32, "c hs traffic", th),
                            32
                        )
                        s_hs_sl = secret_slot_hkdf_expand(
                            1,
                            hs_sec_sl,
                            acr_quic_sansio_core__hkdf_label_info(32, "s hs traffic", th),
                            32
                        )
                        hs_pair_sl = secret_slot_concat(c_hs_sl, s_hs_sl)
                        _w1 = acr_quic_sansio_core__wipe_sl(c_hs_sl)
                        _w2 = acr_quic_sansio_core__wipe_sl(s_hs_sl)
                        hs2 = acr_quic_sansio_core__make_hsstate(
                            (2 if al_truthy(is_hyb) else 3),
                            acr_quic_sansio_core__hsstate_init_sl(hs),
                            hs_pair_sl,
                            acr_quic_sansio_core__hsstate_wrap_sl(hs),
                            hs_sec_sl,
                            acr_quic_sansio_core__hsstate_client_scid(hs),
                            acr_quic_sansio_core__hsstate_orig_dcid(hs),
                            tr,
                            "",
                            wrapped_fkc
                        )
                        cr2 = acr_quic_sansio_core__make_qsoctx(
                            acr_quic_sansio_core__qsoctx_session_id(cr),
                            acr_quic_sansio_core__qsoctx_gen(cr),
                            acr_quic_sansio_core__qsoctx_suite_id(cr),
                            acr_quic_sansio_core__qsoctx_aead_limit(cr),
                            0,
                            0,
                            0,
                            0,
                            None,
                            None,
                            hs_pair_sl,
                            acr_quic_sansio_core__encode_hs_state(hs2)
                        )
                        st1 = acr_quic_sansio_core__make_qsotlsstep(
                            "",
                            "",
                            True,
                            None,
                            None,
                            "",
                            "",
                            "",
                            "",
                            0,
                            0,
                            0,
                            0,
                            "",
                            acr_quic_sansio_core__empty_facts()
                        )
                        return r.ok(cons(cr2, st1))
    elif ((al_num_eq(acr_quic_sansio_core__hsstate_stage(hs), 2) or
            al_num_eq(acr_quic_sansio_core__hsstate_stage(hs), 3)) and
        al_num_eq(space, acr_quic_sansio_core__qso_space_handshake())):
        nbuf = (acr_quic_sansio_core__hsstate_hs_buf(hs) + in_crypto)
        if (al_len(nbuf) > acr_quic_sansio_core__max_hs_buf()):
            return r.err("ERR_PROTO")
        else:
            __xar_m = acr_quic_sansio_core__parse_hs_flight(nbuf, 0, al_len(nbuf), None)
            if False:
                return r.err(e)
            elif False:
                msgs = head(pr)
                rem = tail(pr)
                if (al_len(msgs) < 4):
                    hs2 = acr_quic_sansio_core__make_hsstate(
                        acr_quic_sansio_core__hsstate_stage(hs),
                        acr_quic_sansio_core__hsstate_init_sl(hs),
                        acr_quic_sansio_core__hsstate_hs_sl(hs),
                        acr_quic_sansio_core__hsstate_wrap_sl(hs),
                        acr_quic_sansio_core__hsstate_hs_sec_sl(hs),
                        acr_quic_sansio_core__hsstate_client_scid(hs),
                        acr_quic_sansio_core__hsstate_orig_dcid(hs),
                        acr_quic_sansio_core__hsstate_transcript(hs),
                        nbuf,
                        acr_quic_sansio_core__hsstate_wrapped_fkc(hs)
                    )
                    cr2 = acr_quic_sansio_core__make_qsoctx(
                        acr_quic_sansio_core__qsoctx_session_id(cr),
                        acr_quic_sansio_core__qsoctx_gen(cr),
                        acr_quic_sansio_core__qsoctx_suite_id(cr),
                        acr_quic_sansio_core__qsoctx_aead_limit(cr),
                        0,
                        0,
                        0,
                        0,
                        None,
                        None,
                        acr_quic_sansio_core__qsoctx_opaque_handle(cr),
                        acr_quic_sansio_core__encode_hs_state(hs2)
                    )
                    return r.ok(
                        cons(
                            cr2,
                            acr_quic_sansio_core__make_qsotlsstep(
                                "",
                                "",
                                True,
                                None,
                                None,
                                "",
                                "",
                                "",
                                "",
                                0,
                                0,
                                0,
                                0,
                                "",
                                acr_quic_sansio_core__empty_facts()
                            )
                        )
                    )
                elif (al_len(rem) > 0):
                    return r.err("ERR_PROTO")
                else:
                    return acr_quic_sansio_core__finish_hs_flight(cr, hs, msgs, pol)
            else:
                return None
    else:
        return r.err("ERR_STATE")

# Extract client key share (group . share-bytes) from a ClientHello built by build-quic-ch.
# local
def acr_quic_sansio_core__find_ch_share(s: str, p: int, end: int) -> tuple[int, str] | None:
    if (al_wrap((p + 4)) > end):
        return None
    else:
        et = acr_quic_sansio_core__rd16(s, p)
        el = acr_quic_sansio_core__rd16(s, al_wrap((p + 2)))
        vp = al_wrap((p + 4))
        nxt = al_wrap((vp + el))
        if (nxt > end):
            return None
        elif (al_num_eq(et, 51) and (el >= 6)):
            g = acr_quic_sansio_core__rd16(s, al_wrap((vp + 2)))
            kl = acr_quic_sansio_core__rd16(s, al_wrap((vp + 4)))
            if (al_wrap((al_wrap((vp + 6)) + kl)) > nxt):
                return None
            else:
                return cons(g, al_sub(s, al_wrap((vp + 6)), al_wrap((al_wrap((vp + 6)) + kl))))
        else:
            return acr_quic_sansio_core__find_ch_share(s, nxt, end)

# Build a complete RFC 9001 server handshake flight (SH + EE/Cert/CV/Fin) + server SecretSlots
# answering client-ch for sni, orig-dcid, srv-scid, retry-scid ("" if no Retry), and 16-byte reset-token.
def acr_quic_sansio_core__qso_build_server_flight(client_ch: str, sni: str, orig_dcid: str, srv_scid: str, retry_scid: str, reset_tok16: str, srv_seed32: str) -> r.Result[AcrQuicSansioCore__QsoSrvFlight, str]:
    if ((al_len(client_ch) < 45) or (not al_num_eq(al_len(srv_seed32), 32))):
        return r.err("ERR_ARG")
    else:
        ch_b = al_sub(client_ch, 4, al_len(client_ch))
        p1 = al_wrap((35 + al_at(ch_b, 34)))
        p2 = al_wrap((al_wrap((p1 + 2)) + acr_quic_sansio_core__rd16(ch_b, p1)))
        p3 = al_wrap((al_wrap((p2 + 1)) + al_at(ch_b, p2)))
        ex_end = al_wrap((al_wrap((p3 + 2)) + acr_quic_sansio_core__rd16(ch_b, p3)))
        ks = (
            acr_quic_sansio_core__find_ch_share(ch_b, al_wrap((p3 + 2)), ex_end)
            if (ex_end <= al_len(ch_b))
            else None
        )
        if (ks is None):
            return r.err("ERR_PROTO")
        else:
            grp = head(ks)
            cli_pub = tail(ks)
            kex_r = (
                (lambda __xar_m: (cons(kem.kemenc_ct(e), kem.kemenc_ss(e)) if False else (cons("", "") if False else None)))(kem.x25519_mlkem768_server_encaps(
                    cli_pub,
                    tc.hkdf_expand_label_h(32, srv_seed32, "qso srv m", "", 32),
                    tc.hkdf_expand_label_h(32, srv_seed32, "qso srv hyb x", "", 32)
                ))
                if al_num_eq(grp, 4588)
                else (
                    lambda xsk:
                        (lambda __xar_m: (
                            (lambda __xar_m_2: (cons(pk, ss) if False else (cons("", "") if False else None)))(c.x25519_base(xsk))
                            if False
                            else (cons("", "") if False else None)
                        ))(c.x25519(xsk, cli_pub))
                )(tc.hkdf_expand_label_h(32, srv_seed32, "qso srv x", "", 32))
            )
            srv_share = head(kex_r)
            ss = tail(kex_r)
            if al_num_eq(al_len(ss), 0):
                return r.err("ERR_PROTO")
            else:
                srnd = tc.hkdf_expand_label_h(32, srv_seed32, "qso sh rnd", "", 32)
                sh_exts = (acr_quic_sansio_core__tls_ext(43, acr_quic_sansio_core__u16be(772)) + acr_quic_sansio_core__tls_ext(51, (acr_quic_sansio_core__u16be(grp) + acr_quic_sansio_core__vec16(srv_share))))
                sh = acr_quic_sansio_core__hs_wrap(2, (acr_quic_sansio_core__u16be(771) + srnd + bytes_byte(0) + acr_quic_sansio_core__u16be(4865) + bytes_byte(0) + acr_quic_sansio_core__vec16(sh_exts)))
                tr_sh = (client_ch + sh)
                th_sh = c.sha256(tr_sh)
                early = c.hkdf_extract(acr_quic_sansio_core__zbytes(32), acr_quic_sansio_core__zbytes(32))
                d0 = tc.derive_secret_h(32, early, "derived", "")
                hs_sec = c.hkdf_extract(d0, ss)
                c_hs = tc.hkdf_expand_label_h(32, hs_sec, "c hs traffic", th_sh, 32)
                s_hs = tc.hkdf_expand_label_h(32, hs_sec, "s hs traffic", th_sh, 32)
                ed_seed = tc.hkdf_expand_label_h(32, srv_seed32, "qso leaf ed25519", "", 32)
                ed_pub = (lambda __xar_m: (p if False else ("" if False else None)))(c.ed25519_public_key(ed_seed))
                dn = [cons("CN", sni)]
                spec = x509.make_certbuildspec(
                    1,
                    dn,
                    dn,
                    1700000000,
                    1900000000,
                    None,
                    None,
                    0,
                    xext.ku_digital_signature(),
                    [xext.oid_eku_server_auth()],
                    [sni],
                    None,
                    None,
                    None,
                    None,
                    None,
                    None,
                    None
                )
                leaf_der = (lambda __xar_m: (d if False else ("" if False else None)))(x509.x509_build_cert(spec, xext.pked25519(ed_pub), x509.prived25519(ed_seed, ed_pub)))
                leaf_cert = (lambda __xar_m: (ct if False else (raise_err(e) if False else None)))(x509.x509_parse_der(leaf_der))
                leaf_pin = c.sha256(xext.x509cert_spki_der(leaf_cert))
                srv_tp = (acr_quic_sansio_core__tp_bytes(0, orig_dcid) + (acr_quic_sansio_core__tp_bytes(2, reset_tok16) if al_num_eq(al_len(reset_tok16), 16) else "") + acr_quic_sansio_core__tp_int(4, 1048576) + acr_quic_sansio_core__tp_int(5, 262144) + acr_quic_sansio_core__tp_int(6, 262144) + acr_quic_sansio_core__tp_int(7, 262144) + acr_quic_sansio_core__tp_int(8, 100) + acr_quic_sansio_core__tp_int(9, 100) + acr_quic_sansio_core__tp_bytes(15, srv_scid) + (acr_quic_sansio_core__tp_bytes(16, retry_scid) if (al_len(retry_scid) > 0) else ""))
                ee = acr_quic_sansio_core__hs_wrap(8, acr_quic_sansio_core__vec16((acr_quic_sansio_core__tls_ext(16, acr_quic_sansio_core__vec16((bytes_byte(2) + "h3"))) + acr_quic_sansio_core__tls_ext(57, srv_tp))))
                cert_msg = acr_quic_sansio_core__hs_wrap(11, (bytes_byte(0) + acr_quic_sansio_core__vec24((acr_quic_sansio_core__vec24(leaf_der) + acr_quic_sansio_core__u16be(0)))))
                tr_ct = (tr_sh + ee + cert_msg)
                cv_msg_bytes = ("                                                                " + "TLS 1.3, server CertificateVerify" + bytes_byte(0) + c.sha256(tr_ct))
                cv_sig = (lambda __xar_m: (sg if False else ("" if False else None)))(c.ed25519_sign(ed_seed, cv_msg_bytes))
                cv = acr_quic_sansio_core__hs_wrap(15, (acr_quic_sansio_core__u16be(2055) + acr_quic_sansio_core__vec16(cv_sig)))
                tr_cv = (tr_ct + cv)
                sfin = acr_quic_sansio_core__hs_wrap(20, tc.tls13_finished_verify(s_hs, c.sha256(tr_cv)))
                tr_sf = (tr_cv + sfin)
                th_sf = c.sha256(tr_sf)
                d1 = tc.derive_secret_h(32, hs_sec, "derived", "")
                master = c.hkdf_extract(d1, acr_quic_sansio_core__zbytes(32))
                c_ap = tc.hkdf_expand_label_h(32, master, "c ap traffic", th_sf, 32)
                s_ap = tc.hkdf_expand_label_h(32, master, "s ap traffic", th_sf, 32)
                s_ap_sl = secret_slot_from_bytes(s_ap)
                c_ap_sl = secret_slot_from_bytes(c_ap)
                tx_hp = secret_slot_hkdf_expand(1, s_ap_sl, acr_quic_sansio_core__hkdf_label_info(16, "quic hp", ""), 16)
                rx_hp = secret_slot_hkdf_expand(1, c_ap_sl, acr_quic_sansio_core__hkdf_label_info(16, "quic hp", ""), 16)
                srv_app_sl = acr_quic_sansio_core__pack_1rtt_96(s_ap_sl, c_ap_sl, tx_hp, rx_hp)
                srv_init_sl = acr_quic_sansio_core__derive_initial_pair_slot(orig_dcid)
                c_hs_sl = secret_slot_from_bytes(c_hs)
                s_hs_sl = secret_slot_from_bytes(s_hs)
                srv_hs_sl = secret_slot_concat(c_hs_sl, s_hs_sl)
                _w1 = acr_quic_sansio_core__wipe_sl(s_ap_sl)
                _w2 = acr_quic_sansio_core__wipe_sl(c_ap_sl)
                _w4 = acr_quic_sansio_core__wipe_sl(tx_hp)
                _w5 = acr_quic_sansio_core__wipe_sl(rx_hp)
                _w6 = acr_quic_sansio_core__wipe_sl(c_hs_sl)
                _w7 = acr_quic_sansio_core__wipe_sl(s_hs_sl)
                return r.ok(
                    acr_quic_sansio_core__make_qsosrvflight(
                        sh,
                        (ee + cert_msg + cv + sfin),
                        srv_init_sl,
                        srv_hs_sl,
                        srv_app_sl,
                        leaf_pin,
                        ed_pub
                    )
                )

# Server-side 1-RTT seal using server 96 B SecretSlot ([0..32) = s_ap).
def acr_quic_sansio_core__qso_srv_seal_1rtt(srv_app_sl: int, pn: int, hdr: str, pt: str) -> str | None:
    return acr_quic_sansio_core__seal_from_sec_slice(srv_app_sl, 0, pn, hdr, pt)

# Server-side 1-RTT open using server 96 B SecretSlot ([32..64) = c_ap).
def acr_quic_sansio_core__qso_srv_open_1rtt(srv_app_sl: int, pn: int, hdr: str, ct: str) -> str | None:
    return acr_quic_sansio_core__open_from_sec_slice(srv_app_sl, 32, pn, hdr, ct)

# Advance server 96 B SecretSlot (tx and/or rx) by one RFC 9001 Key Update generation, wiping old slot.
def acr_quic_sansio_core__qso_srv_ku_advance_bang(srv_app_sl: int, adv_tx: bool, adv_rx: bool) -> int:
    old_tx = secret_slot_slice(srv_app_sl, 0, 32)
    old_rx = secret_slot_slice(srv_app_sl, 32, 32)
    tx_hp = secret_slot_slice(srv_app_sl, 64, 16)
    rx_hp = secret_slot_slice(srv_app_sl, 80, 16)
    new_tx = (
        secret_slot_hkdf_expand(1, old_tx, acr_quic_sansio_core__hkdf_label_info(32, "quic ku", ""), 32)
        if al_truthy(adv_tx)
        else old_tx
    )
    new_rx = (
        secret_slot_hkdf_expand(1, old_rx, acr_quic_sansio_core__hkdf_label_info(32, "quic ku", ""), 32)
        if al_truthy(adv_rx)
        else old_rx
    )
    new_sl = acr_quic_sansio_core__pack_1rtt_96(new_tx, new_rx, tx_hp, rx_hp)
    _w1 = (acr_quic_sansio_core__wipe_sl(new_tx) if al_truthy(adv_tx) else None)
    _w2 = (acr_quic_sansio_core__wipe_sl(new_rx) if al_truthy(adv_rx) else None)
    _w3 = acr_quic_sansio_core__wipe_sl(old_tx)
    _w4 = acr_quic_sansio_core__wipe_sl(old_rx)
    _w6 = acr_quic_sansio_core__wipe_sl(tx_hp)
    _w7 = acr_quic_sansio_core__wipe_sl(rx_hp)
    _w8 = acr_quic_sansio_core__wipe_sl(srv_app_sl)
    return new_sl

