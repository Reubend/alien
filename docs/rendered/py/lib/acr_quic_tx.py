# [Alien pure view (python) | 80 fns, 10 structs | 11 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_quic_tx

# export: qgso, make-qgso, qgso-ok, qgso-gro, qgso-bursts, qgso-pkts, qgso-with-ok, qgso-with-gro, tx-gso-send, gro-drain, qkeyup, make-qkeyup, qkeyup-tx-sec, qkeyup-rx-sec, qkeyup-tx-phase, qkeyup-rx-phase, qkeyup-updates, qkeyup-first-tx-pn, qkeyup-first-rx-pn, qkeyup-prev-rx-key, qkeyup-prev-rx-iv, qkeyup-tx-pkts, qkeyup-rx-fails, qkeyup-integ-limit, qkeyup-conf-limit, qkeyup-with-tx-pkts, qkeyup-with-integ-limit, qkeyup-with-conf-limit, kuopenres, kuopenres-status, kuopenres-pn, kuopenres-payload, kuopenres-b0, kuopenres-ku, kuopenres-rx-key, kuopenres-rx-iv, kuopenres-rotate-tx, ku-empty, ku-init, ku-can-initiate, ku-derive-key-iv, ku-rotate-tx, ku-inc-tx-pkts, ku-clear-prev, ku-precompute-next-rx, ku-unprotect-1rtt, ku-unprotect-1rtt-cached, qslotku, qslotku-tx-phase, qslotku-rx-phase, qslotku-updates, qslotku-first-tx-pn, qslotku-first-rx-pn, qslotku-tx-pkts, qslotku-rx-fails, qslotku-integ-limit, qslotku-conf-limit, qslotku-with-tx-pkts, qslotku-with-integ-limit, qslotku-with-conf-limit, skuopenres, skuopenres-status, skuopenres-pn, skuopenres-payload, skuopenres-b0, skuopenres-ku, skuopenres-rotate-tx, sku-empty, sku-init, sku-live-p, sku-can-initiate, sku-clear-prev!, sku-rotate-tx!, sku-inc-tx-pkts, sku-unprotect-1rtt, sku-commit-rx!, sku-protect-1rtt, sku-mig-finish-probe, sku-wipe!, hsstepres, hsstepres-err, hsstepres-reason, hsstepres-hs, hsstepres-flow, hsstepres-c0, hsstepres-c1, hsstepres-hs-tx, hsstepres-hs-rx, hsstepres-ap-tx, hsstepres-ap-rx, hsstepres-est, hsstepres-discard, hs-step-msg, streampartres, streampartres-err, streampartres-msg, streampartres-streams, streampartres-new, streampartres-flow, stream-part-check, mig-build-probe, ack-fold, stream-gc-ready, rxpull, rxpull-data, rxpull-rest, rxpull-rest-len, rxpull-fin, pull-rx-chunks, stream-append-tx, stream-reset-tx, fillstep, fillstep-ok, fillstep-st, fillstep-fl, fillstep-off, fillstep-data, fillstep-fin, fillstep-used, fillstep-more, fill-one-stream, split-send-chunks, pto-deadline-val, chunk-dgrams, recv-dgram-batch, stop-reader-generic, close-after-reader-generic, kill-all-generic, close-all-generic, app-frame-room, ku-next-deadline, close-space-idx, mig-finish-probe, protect-space-pkt, bind-any-udp, initial-secrets-raw, conn-idle-expired, pid-alive-p

import acr_net as net

import acr_tls as tls

import acr_supervisor as sup

import acr_quic_wire as w

import acr_quic_crypto as qc

import acr_quic_cc as qcc

import acr_tls_crypto as tc

# Per-connection UDP GSO/GRO runtime state and transmit telemetry.
@dataclass(frozen=True)
class AcrQuicTx__QGso:
    ok: bool
    gro: bool
    bursts: int
    pkts: int

# True when a negative sendmsg(UDP_SEGMENT) errno indicates unsupported GSO on this host/kernel/QEMU.
# local
def acr_quic_tx__gso_unsupported_errno(rc: int) -> bool:
    return (
        al_bool(al_num_eq(rc, -92)) or
        (
            al_bool(al_num_eq(rc, -5)) or
            (al_bool(al_num_eq(rc, -22)) or (al_bool(al_num_eq(rc, -38)) or al_bool(al_num_eq(rc, -95))))
        )
    )

# Take a maximal prefix of pkts suitable for one UDP_SEGMENT GSO sendmsg: up to 48 packets and
# 60 KiB where all leading packets have length seg and an optional trailing packet has length <= seg.
# local
def acr_quic_tx__take_gso_run(pkts: list[str], seg: int, tot: int, cnt: int, acc: list[str]) -> tuple[list[str], list[str]]:
    if ((pkts is None) or (cnt >= 48)):
        return cons(reverse(acc), pkts)
    else:
        p = head(pkts)
        n = al_len(p)
        if ((n <= 0) or (al_wrap((tot + n)) > 60000)):
            return cons(reverse(acc), pkts)
        elif al_num_eq(n, seg):
            return acr_quic_tx__take_gso_run(tail(pkts), seg, al_wrap((tot + n)), al_wrap((cnt + 1)), cons(p, acc))
        elif (n < seg):
            return cons(reverse(cons(p, acc)), tail(pkts))
        else:
            return cons(reverse(acc), pkts)

# Transmit forward-ordered pkts via UDP_SEGMENT GSO bursts where eligible, falling back transparently
# to sendmmsg on unsupported kernels or non-GSO runs; returns updated QGso telemetry.
# local
# !caps: !io
def acr_quic_tx__tx_gso_loop(fd: int, ip: str, port: int, pkts: list[str], g: AcrQuicTx__QGso) -> AcrQuicTx__QGso:
    if (pkts is None):
        return g
    elif (tail(pkts) is None):
        net.acr_udp_send_to_opt(fd, ip, port, head(pkts), 0)
        return g
    elif (not al_truthy(acr_quic_tx__qgso_ok(g))):
        net.udp_send_batch(fd, ip, port, pkts, 0)
        return g
    else:
        seg = al_len(head(pkts))
        run = (acr_quic_tx__take_gso_run(pkts, seg, 0, 0, None) if (seg > 0) else cons(None, pkts))
        grp = head(run)
        rest = tail(run)
        cnt = al_len(grp)
        if (cnt < 2):
            net.acr_udp_send_to_opt(fd, ip, port, head(pkts), 0)
            return acr_quic_tx__tx_gso_loop(fd, ip, port, tail(pkts), g)
        else:
            rc = net.acr_udp_send_gso(fd, ip, port, bytes_concat(grp), seg, 0)
            if (rc >= 0):
                return acr_quic_tx__tx_gso_loop(fd, ip, port, rest, acr_quic_tx__make_qgso(
                    True,
                    acr_quic_tx__qgso_gro(g),
                    al_wrap((acr_quic_tx__qgso_bursts(g) + 1)),
                    al_wrap((acr_quic_tx__qgso_pkts(g) + cnt))
                ))
            elif al_truthy(acr_quic_tx__gso_unsupported_errno(rc)):
                net.udp_send_batch(fd, ip, port, pkts, 0)
                return acr_quic_tx__qgso_with_ok(g, None)
            else:
                net.udp_send_batch(fd, ip, port, pkts, 0)
                return g

# Transmit a reversed packet list acc to ip:port using GSO coalescing with sendmmsg/sendto fallback.
# !caps: !io
def acr_quic_tx__tx_gso_send(fd: int, ip: str, port: int, acc: list[str], g: AcrQuicTx__QGso) -> AcrQuicTx__QGso:
    if (acc is None):
        return g
    elif (tail(acc) is None):
        net.acr_udp_send_to_opt(fd, ip, port, head(acc), 0)
        return g
    else:
        return acr_quic_tx__tx_gso_loop(fd, ip, port, reverse(acc), g)

# Non-blocking drain of up to n additional ready UDP datagrams on a GRO socket.
# !caps: !io
def acr_quic_tx__gro_drain(fd: int, n: int, acc: list[tuple[str, tuple[str, list[int]]]]) -> list[tuple[str, tuple[str, list[int]]]]:
    if (n <= 0):
        return acc
    else:
        more = net.acr_udp_recv_gro(fd, 65535, 0)
        if (more is None):
            return acc
        else:
            return acr_quic_tx__gro_drain(fd, al_wrap((n - 1)), append(acc, more))

# Per-connection 1-RTT Key Update secrets, phase bits, previous read keys, and AEAD limit counters.
@dataclass(frozen=True)
class AcrQuicTx__QKeyUp:
    tx_sec: str
    rx_sec: str
    tx_phase: int
    rx_phase: int
    updates: int
    first_tx_pn: int
    first_rx_pn: int
    prev_rx_key: str
    prev_rx_iv: str
    tx_pkts: int
    rx_fails: int
    integ_limit: int
    conf_limit: int

# Outcome of 1-RTT short-header unprotect: status 0 auth failure, 1 current/prev phase ok, 2 key update committed.
@dataclass(frozen=True)
class AcrQuicTx__KuOpenRes:
    status: int
    pn: int
    payload: str
    b0: int
    ku: AcrQuicTx__QKeyUp
    rx_key: str
    rx_iv: str
    rotate_tx: bool

# Empty Key Update state before 1-RTT keys are installed.
def acr_quic_tx__ku_empty() -> AcrQuicTx__QKeyUp:
    return acr_quic_tx__make_qkeyup("", "", 0, 0, 0, -1, 0, "", "", 0, 0, 4503599627370496, 8388608)

# Initialize 1-RTT Key Update state from the initial application traffic secrets and negotiated cipher.
def acr_quic_tx__ku_init(cipher: int, tx_sec: str, rx_sec: str) -> AcrQuicTx__QKeyUp:
    return acr_quic_tx__make_qkeyup(
        tx_sec,
        rx_sec,
        0,
        0,
        0,
        0,
        0,
        "",
        "",
        0,
        0,
        qc.quic_aead_integ_limit(cipher),
        qc.quic_aead_conf_limit(cipher)
    )

# True when this endpoint is permitted to initiate a Key Update (RFC 9001 Section 6.2): no local update
# is still awaiting peer confirmation and at least one packet from the current phase was acknowledged.
def acr_quic_tx__ku_can_initiate(ku: AcrQuicTx__QKeyUp, largest_acked: int) -> bool:
    return (
        (
            al_bool(al_num_eq(acr_quic_tx__qkeyup_tx_phase(ku), acr_quic_tx__qkeyup_rx_phase(ku))) and
            (
                al_bool((acr_quic_tx__qkeyup_first_tx_pn(ku) >= 0)) and
                al_bool((largest_acked >= acr_quic_tx__qkeyup_first_tx_pn(ku)))
            )
        )
        if al_truthy(qc.quic_secret_len_ok(acr_quic_tx__qkeyup_tx_sec(ku)))
        else None
    )

# Discard previous-phase 1-RTT receive keys once the 3-PTO reordering window expires (RFC 9001 Section 6.5).
def acr_quic_tx__ku_clear_prev(ku: AcrQuicTx__QKeyUp) -> AcrQuicTx__QKeyUp:
    if al_num_eq(al_len(acr_quic_tx__qkeyup_prev_rx_key(ku)), 0):
        return ku
    else:
        return acr_quic_tx__qkeyup_with_prev_rx_iv(acr_quic_tx__qkeyup_with_prev_rx_key(ku, ""), "")

# Derive (key . iv) for a rotated 1-RTT application secret under its hash (HKDF-SHA384 for a 48-byte
# TLS_AES_256_GCM_SHA384 secret, else HKDF-SHA256); the header protection key never changes.
def acr_quic_tx__ku_derive_key_iv(cipher: int, sec: str) -> tuple[str, str]:
    return cons(
        qc.quic_hkdf_label(sec, "quic key", qc.quic_key_len(cipher)),
        qc.quic_hkdf_label(sec, "quic iv", 12)
    )

# Advance local 1-RTT write keys to the next key phase, returning (updated-ku . (new-key . new-iv)).
def acr_quic_tx__ku_rotate_tx(ku: AcrQuicTx__QKeyUp, cipher: int, next_pn: int) -> tuple[AcrQuicTx__QKeyUp, tuple[str, str]]:
    ns = qc.quic_next_app_secret(acr_quic_tx__qkeyup_tx_sec(ku))
    kv = acr_quic_tx__ku_derive_key_iv(cipher, ns)
    np = (acr_quic_tx__qkeyup_tx_phase(ku) ^ 1)
    ku2 = acr_quic_tx__make_qkeyup(
        ns,
        acr_quic_tx__qkeyup_rx_sec(ku),
        np,
        acr_quic_tx__qkeyup_rx_phase(ku),
        acr_quic_tx__qkeyup_updates(ku),
        next_pn,
        acr_quic_tx__qkeyup_first_rx_pn(ku),
        acr_quic_tx__qkeyup_prev_rx_key(ku),
        acr_quic_tx__qkeyup_prev_rx_iv(ku),
        0,
        acr_quic_tx__qkeyup_rx_fails(ku),
        acr_quic_tx__qkeyup_integ_limit(ku),
        acr_quic_tx__qkeyup_conf_limit(ku)
    )
    return cons(ku2, kv)

# Increment the count of packets encrypted under the current 1-RTT write key.
def acr_quic_tx__ku_inc_tx_pkts(ku: AcrQuicTx__QKeyUp) -> AcrQuicTx__QKeyUp:
    return acr_quic_tx__qkeyup_with_tx_pkts(ku, al_wrap((acr_quic_tx__qkeyup_tx_pkts(ku) + 1)))

# Record one 1-RTT AEAD authentication failure without mutating any key material or phase state.
# local
def acr_quic_tx__ku_fail(ku: AcrQuicTx__QKeyUp) -> AcrQuicTx__KuOpenRes:
    return acr_quic_tx__make_kuopenres(
        0,
        -1,
        "",
        0,
        acr_quic_tx__qkeyup_with_rx_fails(ku, al_wrap((acr_quic_tx__qkeyup_rx_fails(ku) + 1))),
        "",
        "",
        None
    )

# Pre-derive the next-phase 1-RTT receive (secret . (key . iv)) once per epoch so forged flipped-phase packets do 0 HKDF work.
def acr_quic_tx__ku_precompute_next_rx(cipher: int, rx_sec: str) -> tuple[str, tuple[str, str]]:
    if (not al_truthy(qc.quic_secret_len_ok(rx_sec))):
        return cons("", cons("", ""))
    else:
        ns = qc.quic_next_app_secret(rx_sec)
        kv = acr_quic_tx__ku_derive_key_iv(cipher, ns)
        return cons(ns, kv)

# Unprotect a 1-RTT short header packet with RFC 9001 Section 6 Key Update and Section 6.4 out-of-order
# previous-phase key retention; AEAD authentication MUST succeed before any key update is committed.
# Uses precomputed next-phase (n-sec, n-key, n-iv) when provided so unauthenticated packets never trigger HKDF.
def acr_quic_tx__ku_unprotect_1rtt_cached(ku: AcrQuicTx__QKeyUp, cipher: int, pkt: str, pnoff: int, end: int, cur_key: str, cur_iv: str, hp: str, largest: int, n_sec: str, n_key: str, n_iv: str) -> AcrQuicTx__KuOpenRes:
    u = qc.unmask_short_cipher(cipher, pkt, pnoff, end, hp, largest)
    if (u is None):
        return acr_quic_tx__ku_fail(ku)
    else:
        pn = qc.unmaskedshort_pn(u)
        b0 = qc.unmaskedshort_b0(u)
        kp = ((b0 >> 2) & 1)
        rxp = acr_quic_tx__qkeyup_rx_phase(ku)
        if al_num_eq(kp, rxp):
            pt = qc.open_short_unmasked(cipher, pkt, u, end, cur_key, cur_iv)
            if (pt is None):
                return acr_quic_tx__ku_fail(ku)
            else:
                ku2 = (
                    acr_quic_tx__qkeyup_with_first_rx_pn(ku, pn)
                    if (pn < acr_quic_tx__qkeyup_first_rx_pn(ku))
                    else ku
                )
                return acr_quic_tx__make_kuopenres(1, pn, pt, b0, ku2, "", "", None)
        elif (pn < acr_quic_tx__qkeyup_first_rx_pn(ku)):
            if (al_len(acr_quic_tx__qkeyup_prev_rx_key(ku)) > 0):
                pt = qc.open_short_unmasked(
                    cipher,
                    pkt,
                    u,
                    end,
                    acr_quic_tx__qkeyup_prev_rx_key(ku),
                    acr_quic_tx__qkeyup_prev_rx_iv(ku)
                )
                if (pt is None):
                    return acr_quic_tx__ku_fail(ku)
                else:
                    return acr_quic_tx__make_kuopenres(1, pn, pt, b0, ku, "", "", None)
            else:
                return acr_quic_tx__ku_fail(ku)
        elif (not al_truthy(qc.quic_secret_len_ok(acr_quic_tx__qkeyup_rx_sec(ku)))):
            return acr_quic_tx__ku_fail(ku)
        else:
            use_cache = (
                al_bool((al_len(n_sec) > 0)) and
                (al_bool((al_len(n_key) > 0)) and al_bool((al_len(n_iv) > 0)))
            )
            ns = (n_sec if al_truthy(use_cache) else qc.quic_next_app_secret(acr_quic_tx__qkeyup_rx_sec(ku)))
            nk = (n_key if al_truthy(use_cache) else head(acr_quic_tx__ku_derive_key_iv(cipher, ns)))
            niv = (n_iv if al_truthy(use_cache) else tail(acr_quic_tx__ku_derive_key_iv(cipher, ns)))
            pt = qc.open_short_unmasked(cipher, pkt, u, end, nk, niv)
            if (pt is None):
                return acr_quic_tx__ku_fail(ku)
            else:
                rot_tx = al_bool((not al_num_eq(acr_quic_tx__qkeyup_tx_phase(ku), kp)))
                ku2 = acr_quic_tx__make_qkeyup(
                    acr_quic_tx__qkeyup_tx_sec(ku),
                    ns,
                    acr_quic_tx__qkeyup_tx_phase(ku),
                    kp,
                    al_wrap((acr_quic_tx__qkeyup_updates(ku) + 1)),
                    acr_quic_tx__qkeyup_first_tx_pn(ku),
                    pn,
                    cur_key,
                    cur_iv,
                    acr_quic_tx__qkeyup_tx_pkts(ku),
                    acr_quic_tx__qkeyup_rx_fails(ku),
                    acr_quic_tx__qkeyup_integ_limit(ku),
                    acr_quic_tx__qkeyup_conf_limit(ku)
                )
                return acr_quic_tx__make_kuopenres(2, pn, pt, b0, ku2, nk, niv, rot_tx)

# Unprotect a 1-RTT short header packet without a precomputed next-phase key cache (derives on demand).
def acr_quic_tx__ku_unprotect_1rtt(ku: AcrQuicTx__QKeyUp, cipher: int, pkt: str, pnoff: int, end: int, cur_key: str, cur_iv: str, hp: str, largest: int) -> AcrQuicTx__KuOpenRes:
    return acr_quic_tx__ku_unprotect_1rtt_cached(ku, cipher, pkt, pnoff, end, cur_key, cur_iv, hp, largest, "", "", "")

# Live 1-RTT connection key state backed by non-moving wipeable SecretSlots (zero GC traffic secrets/keys).
@dataclass(frozen=True)
class AcrQuicTx__QSlotKu:
    cipher: int
    tx_sec_sl: int
    rx_sec_sl: int
    tx_phase: int
    rx_phase: int
    updates: int
    first_tx_pn: int
    first_rx_pn: int
    tx_key_sl: int
    tx_iv: str
    tx_hp_sl: int
    tx_hp: str
    rx_key_sl: int
    rx_iv: str
    rx_hp_sl: int
    rx_hp: str
    prev_rx_key_sl: int
    prev_rx_iv: str
    next_rx_sec_sl: int
    next_rx_key_sl: int
    next_rx_iv: str
    tx_pkts: int
    rx_fails: int
    integ_limit: int
    conf_limit: int

# Outcome of 1-RTT SecretSlot unprotect: status 0 auth fail, 1 cur/prev ok, 2 candidate KU authenticated.
@dataclass(frozen=True)
class AcrQuicTx__SkuOpenRes:
    status: int
    pn: int
    payload: str
    b0: int
    ku: AcrQuicTx__QSlotKu
    rotate_tx: bool

# RFC 8446 / 9001 HkdfLabel wire encoding for secret-slot-hkdf-expand / -iv12.
# local
def acr_quic_tx__sku_hkdf_info(out_len: int, label: str) -> str:
    full = ("tls13 " + label)
    return (bytes_byte(((out_len >> 8) & 255)) + bytes_byte((out_len & 255)) + bytes_byte(al_len(full)) + full + bytes_byte(0))

# Hash algorithm ID (1=SHA-256, 2=SHA-384) and secret length (32/48) for cipher.
# local
def acr_quic_tx__sku_halg(cipher: int) -> int:
    if al_num_eq(cipher, qc.cipher_aes_256_gcm()):
        return 2
    else:
        return 1

# Secret length in bytes (48 for AES-256-GCM-SHA384, 32 otherwise).
# local
def acr_quic_tx__sku_seclen(cipher: int) -> int:
    if al_num_eq(cipher, qc.cipher_aes_256_gcm()):
        return 48
    else:
        return 32

# Wipe a SecretSlot handle if positive and live.
# local
def acr_quic_tx__wipe_if(h: int) -> bool:
    if ((h > 0) and al_truthy(secret_slot_live_p(h))):
        return secret_slot_wipe_bang(h)
    else:
        return None

# Empty SecretSlot 1-RTT key state prior to handshake completion.
def acr_quic_tx__sku_empty() -> AcrQuicTx__QSlotKu:
    return acr_quic_tx__make_qslotku(
        0,
        0,
        0,
        0,
        0,
        0,
        -1,
        0,
        0,
        "",
        0,
        "",
        0,
        "",
        0,
        "",
        0,
        "",
        0,
        0,
        "",
        0,
        0,
        4503599627370496,
        8388608
    )

# True iff live 1-RTT TX and RX AEAD SecretSlots are installed.
def acr_quic_tx__sku_live_p(sk: AcrQuicTx__QSlotKu) -> bool:
    return (
        (
            (
                secret_slot_live_p(acr_quic_tx__qslotku_rx_key_sl(sk))
                if (acr_quic_tx__qslotku_rx_key_sl(sk) > 0)
                else None
            )
            if al_truthy(secret_slot_live_p(acr_quic_tx__qslotku_tx_key_sl(sk)))
            else None
        )
        if (acr_quic_tx__qslotku_tx_key_sl(sk) > 0)
        else None
    )

# Initialize QSlotKu from initial 1-RTT application traffic secrets, moving all keys/secrets into SecretSlots
# and precomputing the next RX key phase directly SecretSlot -> SecretSlot.
def acr_quic_tx__sku_init(cipher: int, tx_sec: str, rx_sec: str) -> AcrQuicTx__QSlotKu:
    halg = (2 if al_num_eq(al_len(rx_sec), 48) else 1)
    hl = al_len(rx_sec)
    kl = qc.quic_key_len(cipher)
    t_ss = secret_slot_from_bytes(tx_sec)
    r_ss = secret_slot_from_bytes(rx_sec)
    t_ks = secret_slot_hkdf_expand(halg, t_ss, acr_quic_tx__sku_hkdf_info(kl, "quic key"), kl)
    t_iv = secret_slot_hkdf_iv12(halg, t_ss, acr_quic_tx__sku_hkdf_info(12, "quic iv"))
    r_ks = secret_slot_hkdf_expand(halg, r_ss, acr_quic_tx__sku_hkdf_info(kl, "quic key"), kl)
    r_iv = secret_slot_hkdf_iv12(halg, r_ss, acr_quic_tx__sku_hkdf_info(12, "quic iv"))
    aes128 = al_bool(al_num_eq(cipher, qc.cipher_aes_128_gcm()))
    t_hps = (
        secret_slot_hkdf_expand(halg, t_ss, acr_quic_tx__sku_hkdf_info(16, "quic hp"), 16)
        if al_truthy(aes128)
        else 0
    )
    t_hp = ("" if al_truthy(aes128) else qc.quic_hkdf_label(tx_sec, "quic hp", kl))
    r_hps = (
        secret_slot_hkdf_expand(halg, r_ss, acr_quic_tx__sku_hkdf_info(16, "quic hp"), 16)
        if al_truthy(aes128)
        else 0
    )
    r_hp = ("" if al_truthy(aes128) else qc.quic_hkdf_label(rx_sec, "quic hp", kl))
    nr_ss = secret_slot_hkdf_expand(halg, r_ss, acr_quic_tx__sku_hkdf_info(hl, "quic ku"), hl)
    nr_ks = secret_slot_hkdf_expand(halg, nr_ss, acr_quic_tx__sku_hkdf_info(kl, "quic key"), kl)
    nr_iv = secret_slot_hkdf_iv12(halg, nr_ss, acr_quic_tx__sku_hkdf_info(12, "quic iv"))
    return acr_quic_tx__make_qslotku(
        cipher,
        t_ss,
        r_ss,
        0,
        0,
        0,
        0,
        0,
        t_ks,
        t_iv,
        t_hps,
        t_hp,
        r_ks,
        r_iv,
        r_hps,
        r_hp,
        0,
        "",
        nr_ss,
        nr_ks,
        nr_iv,
        0,
        0,
        qc.quic_aead_integ_limit(cipher),
        qc.quic_aead_conf_limit(cipher)
    )

# True when local 1-RTT Key Update initiation is permitted per RFC 9001 Section 6.2.
def acr_quic_tx__sku_can_initiate(sk: AcrQuicTx__QSlotKu, largest_acked: int) -> bool:
    return (
        (
            (
                (
                    al_bool(al_num_eq(acr_quic_tx__qslotku_tx_phase(sk), acr_quic_tx__qslotku_rx_phase(sk))) and
                    (
                        al_bool((acr_quic_tx__qslotku_first_tx_pn(sk) >= 0)) and
                        al_bool((largest_acked >= acr_quic_tx__qslotku_first_tx_pn(sk)))
                    )
                )
                if al_truthy(secret_slot_live_p(acr_quic_tx__qslotku_tx_sec_sl(sk)))
                else None
            )
            if (acr_quic_tx__qslotku_tx_sec_sl(sk) > 0)
            else None
        )
        if al_truthy(acr_quic_tx__sku_live_p(sk))
        else None
    )

# Deterministically wipe and clear previous-phase 1-RTT RX SecretSlot once 3-PTO window expires.
def acr_quic_tx__sku_clear_prev_bang(sk: AcrQuicTx__QSlotKu) -> AcrQuicTx__QSlotKu:
    psl = acr_quic_tx__qslotku_prev_rx_key_sl(sk)
    if (psl <= 0):
        return sk
    else:
        _w = acr_quic_tx__wipe_if(psl)
        return acr_quic_tx__qslotku_with_prev_rx_iv(acr_quic_tx__qslotku_with_prev_rx_key_sl(sk, 0), "")

# Advance local 1-RTT TX SecretSlots to the next key phase directly SecretSlot -> SecretSlot, wiping old TX slots.
def acr_quic_tx__sku_rotate_tx_bang(sk: AcrQuicTx__QSlotKu, next_pn: int) -> AcrQuicTx__QSlotKu:
    cipher = acr_quic_tx__qslotku_cipher(sk)
    old_ss = acr_quic_tx__qslotku_tx_sec_sl(sk)
    old_ks = acr_quic_tx__qslotku_tx_key_sl(sk)
    hl = acr_quic_tx__sku_seclen(cipher)
    halg = acr_quic_tx__sku_halg(cipher)
    kl = qc.quic_key_len(cipher)
    nss = secret_slot_hkdf_expand(halg, old_ss, acr_quic_tx__sku_hkdf_info(hl, "quic ku"), hl)
    nks = secret_slot_hkdf_expand(halg, nss, acr_quic_tx__sku_hkdf_info(kl, "quic key"), kl)
    niv = secret_slot_hkdf_iv12(halg, nss, acr_quic_tx__sku_hkdf_info(12, "quic iv"))
    _w1 = acr_quic_tx__wipe_if(old_ks)
    _w2 = acr_quic_tx__wipe_if(old_ss)
    return acr_quic_tx__make_qslotku(
        cipher,
        nss,
        acr_quic_tx__qslotku_rx_sec_sl(sk),
        (acr_quic_tx__qslotku_tx_phase(sk) ^ 1),
        acr_quic_tx__qslotku_rx_phase(sk),
        acr_quic_tx__qslotku_updates(sk),
        next_pn,
        acr_quic_tx__qslotku_first_rx_pn(sk),
        nks,
        niv,
        acr_quic_tx__qslotku_tx_hp_sl(sk),
        acr_quic_tx__qslotku_tx_hp(sk),
        acr_quic_tx__qslotku_rx_key_sl(sk),
        acr_quic_tx__qslotku_rx_iv(sk),
        acr_quic_tx__qslotku_rx_hp_sl(sk),
        acr_quic_tx__qslotku_rx_hp(sk),
        acr_quic_tx__qslotku_prev_rx_key_sl(sk),
        acr_quic_tx__qslotku_prev_rx_iv(sk),
        acr_quic_tx__qslotku_next_rx_sec_sl(sk),
        acr_quic_tx__qslotku_next_rx_key_sl(sk),
        acr_quic_tx__qslotku_next_rx_iv(sk),
        0,
        acr_quic_tx__qslotku_rx_fails(sk),
        acr_quic_tx__qslotku_integ_limit(sk),
        acr_quic_tx__qslotku_conf_limit(sk)
    )

# Increment the count of packets encrypted under the current 1-RTT TX SecretSlot.
def acr_quic_tx__sku_inc_tx_pkts(sk: AcrQuicTx__QSlotKu) -> AcrQuicTx__QSlotKu:
    return acr_quic_tx__qslotku_with_tx_pkts(sk, al_wrap((acr_quic_tx__qslotku_tx_pkts(sk) + 1)))

# Record one 1-RTT AEAD authentication failure without mutating any SecretSlot.
# local
def acr_quic_tx__sku_fail(sk: AcrQuicTx__QSlotKu) -> AcrQuicTx__SkuOpenRes:
    return acr_quic_tx__make_skuopenres(
        0,
        -1,
        "",
        0,
        acr_quic_tx__qslotku_with_rx_fails(sk, al_wrap((acr_quic_tx__qslotku_rx_fails(sk) + 1))),
        None
    )

# Unprotect a 1-RTT packet using SecretSlot current/prev/next keys WITHOUT committing a candidate Key Update
# until caller passes state/reserved-bit/dup-PN checks (zero SecretSlot mutation on rejected candidate).
def acr_quic_tx__sku_unprotect_1rtt(sk: AcrQuicTx__QSlotKu, pkt: str, pnoff: int, end: int, largest: int) -> AcrQuicTx__SkuOpenRes:
    if (not al_truthy(acr_quic_tx__sku_live_p(sk))):
        return acr_quic_tx__sku_fail(sk)
    else:
        cipher = acr_quic_tx__qslotku_cipher(sk)
        u = qc.unmask_short_slot_cipher(
            cipher,
            pkt,
            pnoff,
            end,
            acr_quic_tx__qslotku_rx_hp_sl(sk),
            acr_quic_tx__qslotku_rx_hp(sk),
            largest
        )
        if (u is None):
            return acr_quic_tx__sku_fail(sk)
        else:
            pn = qc.unmaskedshort_pn(u)
            b0 = qc.unmaskedshort_b0(u)
            kp = ((b0 >> 2) & 1)
            rxp = acr_quic_tx__qslotku_rx_phase(sk)
            if al_num_eq(kp, rxp):
                pt = qc.open_short_slot_unmasked(
                    cipher,
                    pkt,
                    u,
                    end,
                    acr_quic_tx__qslotku_rx_key_sl(sk),
                    acr_quic_tx__qslotku_rx_iv(sk)
                )
                if (pt is None):
                    return acr_quic_tx__sku_fail(sk)
                else:
                    sk2 = (
                        acr_quic_tx__qslotku_with_first_rx_pn(sk, pn)
                        if (pn < acr_quic_tx__qslotku_first_rx_pn(sk))
                        else sk
                    )
                    return acr_quic_tx__make_skuopenres(1, pn, pt, b0, sk2, None)
            elif (pn < acr_quic_tx__qslotku_first_rx_pn(sk)):
                if (acr_quic_tx__qslotku_prev_rx_key_sl(sk) > 0):
                    pt = qc.open_short_slot_unmasked(
                        cipher,
                        pkt,
                        u,
                        end,
                        acr_quic_tx__qslotku_prev_rx_key_sl(sk),
                        acr_quic_tx__qslotku_prev_rx_iv(sk)
                    )
                    if (pt is None):
                        return acr_quic_tx__sku_fail(sk)
                    else:
                        return acr_quic_tx__make_skuopenres(1, pn, pt, b0, sk, None)
                else:
                    return acr_quic_tx__sku_fail(sk)
            elif ((acr_quic_tx__qslotku_next_rx_key_sl(sk) <= 0) or
                (not al_truthy(secret_slot_live_p(acr_quic_tx__qslotku_next_rx_key_sl(sk))))):
                return acr_quic_tx__sku_fail(sk)
            else:
                pt = qc.open_short_slot_unmasked(
                    cipher,
                    pkt,
                    u,
                    end,
                    acr_quic_tx__qslotku_next_rx_key_sl(sk),
                    acr_quic_tx__qslotku_next_rx_iv(sk)
                )
                if (pt is None):
                    return acr_quic_tx__sku_fail(sk)
                else:
                    return acr_quic_tx__make_skuopenres(
                        2,
                        pn,
                        pt,
                        b0,
                        sk,
                        al_bool((not al_num_eq(acr_quic_tx__qslotku_tx_phase(sk), kp)))
                    )

# Commit an authenticated candidate 1-RTT Key Update: wipes old rx-sec & old prev-rx-key SecretSlots,
# moves current rx-key into prev-rx-key, promotes next-rx -> current, precomputes fresh next-rx directly
# SecretSlot -> SecretSlot, and rotates TX if rotate-tx is true.
def acr_quic_tx__sku_commit_rx_bang(sk: AcrQuicTx__QSlotKu, pn: int, rot_tx: bool, next_tx_pn: int) -> AcrQuicTx__QSlotKu:
    cipher = acr_quic_tx__qslotku_cipher(sk)
    hl = acr_quic_tx__sku_seclen(cipher)
    halg = acr_quic_tx__sku_halg(cipher)
    kl = qc.quic_key_len(cipher)
    new_rx_ss = acr_quic_tx__qslotku_next_rx_sec_sl(sk)
    new_rx_ks = acr_quic_tx__qslotku_next_rx_key_sl(sk)
    new_rx_iv = acr_quic_tx__qslotku_next_rx_iv(sk)
    _w1 = acr_quic_tx__wipe_if(acr_quic_tx__qslotku_rx_sec_sl(sk))
    _w2 = acr_quic_tx__wipe_if(acr_quic_tx__qslotku_prev_rx_key_sl(sk))
    nn_ss = secret_slot_hkdf_expand(halg, new_rx_ss, acr_quic_tx__sku_hkdf_info(hl, "quic ku"), hl)
    nn_ks = secret_slot_hkdf_expand(halg, nn_ss, acr_quic_tx__sku_hkdf_info(kl, "quic key"), kl)
    nn_iv = secret_slot_hkdf_iv12(halg, nn_ss, acr_quic_tx__sku_hkdf_info(12, "quic iv"))
    sk1 = acr_quic_tx__make_qslotku(
        cipher,
        acr_quic_tx__qslotku_tx_sec_sl(sk),
        new_rx_ss,
        acr_quic_tx__qslotku_tx_phase(sk),
        (acr_quic_tx__qslotku_rx_phase(sk) ^ 1),
        al_wrap((acr_quic_tx__qslotku_updates(sk) + 1)),
        acr_quic_tx__qslotku_first_tx_pn(sk),
        pn,
        acr_quic_tx__qslotku_tx_key_sl(sk),
        acr_quic_tx__qslotku_tx_iv(sk),
        acr_quic_tx__qslotku_tx_hp_sl(sk),
        acr_quic_tx__qslotku_tx_hp(sk),
        new_rx_ks,
        new_rx_iv,
        acr_quic_tx__qslotku_rx_hp_sl(sk),
        acr_quic_tx__qslotku_rx_hp(sk),
        acr_quic_tx__qslotku_rx_key_sl(sk),
        acr_quic_tx__qslotku_rx_iv(sk),
        nn_ss,
        nn_ks,
        nn_iv,
        acr_quic_tx__qslotku_tx_pkts(sk),
        acr_quic_tx__qslotku_rx_fails(sk),
        acr_quic_tx__qslotku_integ_limit(sk),
        acr_quic_tx__qslotku_conf_limit(sk)
    )
    if al_truthy(rot_tx):
        return acr_quic_tx__sku_rotate_tx_bang(sk1, next_tx_pn)
    else:
        return sk1

# Protect a 1-RTT short header packet directly from QSlotKu TX SecretSlots (optional 1200 B path padding).
def acr_quic_tx__sku_protect_1rtt(sk: AcrQuicTx__QSlotKu, dcid: str, pn: int, la: int, raw: str, pad_path: bool) -> str:
    if (not al_truthy(acr_quic_tx__sku_live_p(sk))):
        return ""
    else:
        payload = (w.pad_short_1200(raw, al_len(dcid), pn, la) if al_truthy(pad_path) else raw)
        return qc.protect_short_slot_cipher(
            acr_quic_tx__qslotku_cipher(sk),
            acr_quic_tx__qslotku_tx_phase(sk),
            dcid,
            pn,
            la,
            payload,
            acr_quic_tx__qslotku_tx_key_sl(sk),
            acr_quic_tx__qslotku_tx_iv(sk),
            acr_quic_tx__qslotku_tx_hp_sl(sk),
            acr_quic_tx__qslotku_tx_hp(sk)
        )

# Build a padded migration probe packet directly from QSlotKu TX SecretSlots if anti-amplification permits.
def acr_quic_tx__sku_mig_finish_probe(p1: qcc.Qpath, sk: AcrQuicTx__QSlotKu, dcid: str, pn: int, la: int, raw: str) -> tuple[qcc.Qpath, bool]:
    ppkt = acr_quic_tx__sku_protect_1rtt(sk, dcid, pn, la, raw, qcc.path_amp_ok(p1, 1200))
    ok = (qcc.path_amp_ok(p1, al_len(ppkt)) if (al_len(ppkt) > 0) else None)
    return cons((qcc.qpath_with_probe(qcc.path_add_tx(p1, al_len(ppkt)), ppkt) if al_truthy(ok) else p1), ok)

# Deterministically wipe (store-rel + fence) every live SecretSlot owned by QSlotKu.
def acr_quic_tx__sku_wipe_bang(sk: AcrQuicTx__QSlotKu) -> AcrQuicTx__QSlotKu:
    _1 = acr_quic_tx__wipe_if(acr_quic_tx__qslotku_tx_sec_sl(sk))
    _2 = acr_quic_tx__wipe_if(acr_quic_tx__qslotku_rx_sec_sl(sk))
    _3 = acr_quic_tx__wipe_if(acr_quic_tx__qslotku_tx_key_sl(sk))
    _4 = acr_quic_tx__wipe_if(acr_quic_tx__qslotku_rx_key_sl(sk))
    _5 = acr_quic_tx__wipe_if(acr_quic_tx__qslotku_prev_rx_key_sl(sk))
    _6 = acr_quic_tx__wipe_if(acr_quic_tx__qslotku_next_rx_sec_sl(sk))
    _7 = acr_quic_tx__wipe_if(acr_quic_tx__qslotku_next_rx_key_sl(sk))
    _8 = acr_quic_tx__wipe_if(acr_quic_tx__qslotku_tx_hp_sl(sk))
    _9 = acr_quic_tx__wipe_if(acr_quic_tx__qslotku_rx_hp_sl(sk))
    return acr_quic_tx__sku_empty()

# Outcome of processing one TLS 1.3 handshake message inside QUIC CRYPTO frames.
@dataclass(frozen=True)
class AcrQuicTx__HsStepRes:
    err: int
    reason: str
    hs: w.Qhs
    flow: w.Qflow
    c0: str
    c1: str
    hs_tx: str
    hs_rx: str
    ap_tx: str
    ap_rx: str
    est: bool
    discard: int

# Construct an error handshake step result.
# local
def acr_quic_tx__hs_err(code: int, reason: str, hs: w.Qhs, fl: w.Qflow) -> AcrQuicTx__HsStepRes:
    return acr_quic_tx__make_hsstepres(code, reason, hs, fl, "", "", "", "", "", "", None, 0)

# Construct a successful handshake step result updating only hs and flow.
# local
def acr_quic_tx__hs_ok(hs: w.Qhs, fl: w.Qflow) -> AcrQuicTx__HsStepRes:
    return acr_quic_tx__make_hsstepres(-1, "", hs, fl, "", "", "", "", "", "", None, 0)

# Drop ephemeral private material, handshake secrets, and transcript once handshake completes so live QHs cannot
# reconstruct initial 1-RTT secrets after key updates.
# local
def acr_quic_tx__qhs_scrub(hs: w.Qhs, step: int) -> w.Qhs:
    return w.make_qhs(
        "",
        "",
        "",
        "",
        "",
        "",
        "",
        w.qhs_peer_key(hs),
        step,
        w.qhs_cipher(hs),
        w.qhs_cipher_pref(hs)
    )

# Client: ServerHello -> cipher suite, X25519/X25519MLKEM768 secret, handshake traffic secrets.
# local
def acr_quic_tx__hs_cli_sh(hs: w.Qhs, fl: w.Qflow, body: str, raw: str) -> AcrQuicTx__HsStepRes:
    sh = qc.tls_parse_sh(body, w.qhs_cipher_pref(hs))
    if (sh is None):
        return acr_quic_tx__hs_err(306, "bad ServerHello", hs, fl)
    else:
        cipher = head(sh)
        shared = qc.quic_cli_kex(w.qhs_priv(hs), tail(sh))
        if al_num_eq(al_len(shared), 0):
            return acr_quic_tx__hs_err(303, "degenerate key share", hs, fl)
        else:
            tr = (w.qhs_transcript(hs) + raw)
            sec = w.hs_secrets(shared, tc.tls_th(cipher, tr))
            hs2 = w.qhs_with_priv(
                w.qhs_with_cipher(
                    w.qhs_with_step(
                        w.qhs_with_s_hs(
                            w.qhs_with_c_hs(w.qhs_with_hs_secret(w.qhs_with_transcript(hs, tr), nth(0, sec)), nth(1, sec)),
                            nth(2, sec)
                        ),
                        1
                    ),
                    cipher
                ),
                ""
            )
            return acr_quic_tx__make_hsstepres(-1, "", hs2, fl, "", "", nth(1, sec), nth(2, sec), "", "", None, 0)

# Client: EncryptedExtensions -> ALPN check and peer transport parameters.
# local
def acr_quic_tx__hs_cli_ee(hs: w.Qhs, fl: w.Qflow, alpn: str, dcid: str, odcid: str, body: str, raw: str) -> AcrQuicTx__HsStepRes:
    ee = qc.tls_parse_ee(body)
    if (ee is None):
        return acr_quic_tx__hs_err(306, "bad EncryptedExtensions", hs, fl)
    else:
        tpm = w.decode_tp(tail(ee), 0, {})
        if (not al_equal(head(ee), alpn)):
            return acr_quic_tx__hs_err(376, "ALPN mismatch", hs, fl)
        elif (tpm is None):
            return acr_quic_tx__hs_err(8, "malformed transport parameters", hs, fl)
        else:
            fl2 = w.peer_tp_flow(tpm, fl, True, dcid, odcid)
            if (fl2 is None):
                return acr_quic_tx__hs_err(8, "transport parameter error", hs, fl)
            else:
                return acr_quic_tx__hs_ok(w.qhs_with_step(w.qhs_with_transcript(hs, (w.qhs_transcript(hs) + raw)), 2), fl2)

# Client: Certificate (X.509 DER Ed25519 or ML-DSA-44/65/87) -> extract the leaf public key and verify the pin.
# local
def acr_quic_tx__hs_cli_cert(hs: w.Qhs, fl: w.Qflow, pin: str, body: str, raw: str) -> AcrQuicTx__HsStepRes:
    ck = qc.tls_parse_cert_key(body)
    pub = ("" if (ck is None) else tail(ck))
    if al_num_eq(al_len(pub), 0):
        return acr_quic_tx__hs_err(298, "bad certificate", hs, fl)
    elif ((al_len(pin) > 0) and (not al_equal(pin, pub))):
        return acr_quic_tx__hs_err(298, "server key does not match pin", hs, fl)
    else:
        return acr_quic_tx__hs_ok(w.qhs_with_step(
            w.qhs_with_peer_key(w.qhs_with_transcript(hs, (w.qhs_transcript(hs) + raw)), pub),
            3
        ), fl)

# Client: CertificateVerify -> Ed25519 or ML-DSA proof of possession over the suite's transcript hash.
# local
def acr_quic_tx__hs_cli_cv(hs: w.Qhs, fl: w.Qflow, body: str, raw: str) -> AcrQuicTx__HsStepRes:
    th = tc.tls_th(w.qhs_cipher(hs), w.qhs_transcript(hs))
    cv = qc.tls_parse_cv(body)
    if ((cv is None) or (not al_truthy(qc.quic_cv_verify(w.qhs_peer_key(hs), head(cv), tail(cv), th)))):
        return acr_quic_tx__hs_err(307, "CertificateVerify failed", hs, fl)
    else:
        return acr_quic_tx__hs_ok(w.qhs_with_step(w.qhs_with_transcript(hs, (w.qhs_transcript(hs) + raw)), 4), fl)

# Client: server Finished -> 1-RTT secrets, client Finished, discard Initial space.
# local
def acr_quic_tx__hs_cli_fin(hs: w.Qhs, fl: w.Qflow, body: str, raw: str) -> AcrQuicTx__HsStepRes:
    expect = w.finished_mac(w.qhs_s_hs(hs), tc.tls_th(w.qhs_cipher(hs), w.qhs_transcript(hs)))
    if (not al_truthy(w.ct_eq(body, expect))):
        return acr_quic_tx__hs_err(307, "server Finished mismatch", hs, fl)
    else:
        tr = (w.qhs_transcript(hs) + raw)
        th = tc.tls_th(w.qhs_cipher(hs), tr)
        aps = w.ap_secrets(w.qhs_hs_secret(hs), th)
        cfin = w.hs_wrap(20, w.finished_mac(w.qhs_c_hs(hs), th))
        hs2 = acr_quic_tx__qhs_scrub(hs, 5)
        return acr_quic_tx__make_hsstepres(-1, "", hs2, fl, "", cfin, "", "", head(aps), tail(aps), True, 1)

# Server: ClientHello -> ServerHello, full server flight, handshake and 1-RTT traffic secrets.
# local
def acr_quic_tx__hs_srv_ch(hs: w.Qhs, fl: w.Qflow, alpn: str, seed: str, pub: str, dcid: str, odcid: str, local_tp: str, body: str, raw: str) -> AcrQuicTx__HsStepRes:
    ch = qc.tls_parse_ch(body, alpn, w.qhs_cipher_pref(hs))
    if (not al_num_eq(qc.tlschparsed_err(ch), 0)):
        return acr_quic_tx__hs_err(qc.tlschparsed_err(ch), "bad ClientHello", hs, fl)
    else:
        tpm = w.decode_tp(qc.tlschparsed_tp(ch), 0, {})
        kx = qc.quic_srv_kex(w.qhs_priv(hs), qc.tlschparsed_peer_pub(ch))
        if (tpm is None):
            return acr_quic_tx__hs_err(8, "malformed transport parameters", hs, fl)
        elif al_num_eq(al_len(tail(kx)), 0):
            return acr_quic_tx__hs_err(303, "degenerate key share", hs, fl)
        elif (not al_truthy(qc.tls_ch_sig_offered(body, qc.quic_server_scheme(seed, pub)))):
            return acr_quic_tx__hs_err(296, "no common signature algorithm", hs, fl)
        else:
            fl2 = w.peer_tp_flow(tpm, fl, None, dcid, odcid)
            if (fl2 is None):
                return acr_quic_tx__hs_err(8, "transport parameter error", hs, fl)
            else:
                cipher = qc.tlschparsed_cipher(ch)
                sh = qc.tls_build_sh(w.qhs_random(hs), qc.tlschparsed_session_id(ch), cipher, head(kx))
                tr1 = (raw + sh)
                sec = w.hs_secrets(tail(kx), tc.tls_th(cipher, tr1))
                ee = qc.tls_build_ee(qc.tlschparsed_alpn(ch), local_tp)
                cert = qc.tls_build_cert(qc.quic_server_cert(seed, pub))
                tr2 = (tr1 + ee + cert)
                cv = qc.quic_server_cv(
                    seed,
                    pub,
                    tc.tls_th(cipher, tr2),
                    tls.hkdf_expand_label(w.qhs_priv(hs), "quic mldsa rnd", "", 32)
                )
                tr3 = (tr2 + cv)
                sfin = w.hs_wrap(20, w.finished_mac(nth(2, sec), tc.tls_th(cipher, tr3)))
                tr4 = (tr3 + sfin)
                aps = w.ap_secrets(nth(0, sec), tc.tls_th(cipher, tr4))
                hs2 = w.qhs_with_priv(
                    w.qhs_with_cipher(
                        w.qhs_with_step(
                            w.qhs_with_s_hs(
                                w.qhs_with_c_hs(w.qhs_with_hs_secret(w.qhs_with_transcript(hs, tr4), nth(0, sec)), nth(1, sec)),
                                nth(2, sec)
                            ),
                            11
                        ),
                        cipher
                    ),
                    ""
                )
                return acr_quic_tx__make_hsstepres(
                    -1,
                    "",
                    hs2,
                    fl2,
                    sh,
                    (ee + cert + cv + sfin),
                    nth(2, sec),
                    nth(1, sec),
                    tail(aps),
                    head(aps),
                    None,
                    0
                )

# Server: client Finished -> verify MAC, scrub handshake secrets, and mark handshake established.
# local
def acr_quic_tx__hs_srv_fin(hs: w.Qhs, fl: w.Qflow, body: str) -> AcrQuicTx__HsStepRes:
    expect = w.finished_mac(w.qhs_c_hs(hs), tc.tls_th(w.qhs_cipher(hs), w.qhs_transcript(hs)))
    if (not al_truthy(w.ct_eq(body, expect))):
        return acr_quic_tx__hs_err(307, "client Finished mismatch", hs, fl)
    else:
        return acr_quic_tx__make_hsstepres(
            -1,
            "",
            acr_quic_tx__qhs_scrub(hs, 12),
            fl,
            "",
            "",
            "",
            "",
            "",
            "",
            True,
            2
        )

# Dispatch one complete TLS 1.3 handshake message by role, space, and expected step.
def acr_quic_tx__hs_step_msg(cl: bool, i: int, mt: int, hs: w.Qhs, fl: w.Qflow, alpn: str, seed: str, pub: str, dcid: str, odcid: str, local_tp: str, body: str, raw: str) -> AcrQuicTx__HsStepRes:
    step = w.qhs_step(hs)
    if (al_truthy(cl) and al_num_eq(i, 0) and al_num_eq(mt, 2) and al_num_eq(step, 0)):
        return acr_quic_tx__hs_cli_sh(hs, fl, body, raw)
    elif (al_truthy(cl) and al_num_eq(i, 1) and al_num_eq(mt, 8) and al_num_eq(step, 1)):
        return acr_quic_tx__hs_cli_ee(hs, fl, alpn, dcid, odcid, body, raw)
    elif (al_truthy(cl) and al_num_eq(i, 1) and al_num_eq(mt, 11) and al_num_eq(step, 2)):
        return acr_quic_tx__hs_cli_cert(hs, fl, pub, body, raw)
    elif (al_truthy(cl) and al_num_eq(i, 1) and al_num_eq(mt, 15) and al_num_eq(step, 3)):
        return acr_quic_tx__hs_cli_cv(hs, fl, body, raw)
    elif (al_truthy(cl) and al_num_eq(i, 1) and al_num_eq(mt, 20) and al_num_eq(step, 4)):
        return acr_quic_tx__hs_cli_fin(hs, fl, body, raw)
    elif ((not al_truthy(cl)) and al_num_eq(i, 0) and al_num_eq(mt, 1) and al_num_eq(step, 10)):
        return acr_quic_tx__hs_srv_ch(hs, fl, alpn, seed, pub, dcid, odcid, local_tp, body, raw)
    elif ((not al_truthy(cl)) and al_num_eq(i, 1) and al_num_eq(mt, 20) and al_num_eq(step, 11)):
        return acr_quic_tx__hs_srv_fin(hs, fl, body)
    else:
        return acr_quic_tx__hs_err(266, "unexpected handshake message", hs, fl)

# Result of validating a receive- or send-side stream frame and opening implicit peer streams.
@dataclass(frozen=True)
class AcrQuicTx__StreamPartRes:
    err: int
    msg: str
    streams: dict[int, w.Qstream]
    new: list[int]
    flow: w.Qflow

# Implicitly open peer streams of one type with indices from..to in O(n) via reversed accumulation (RFC 9000 3.2).
# local
def acr_quic_tx__open_peer_acc(cl: bool, uni: bool, from_: int, to: int, msd: int, sm: dict[int, w.Qstream], acc: list[int], ns: list[int], fl: w.Qflow) -> AcrQuicTx__StreamPartRes:
    if (from_ > to):
        return acr_quic_tx__make_streampartres(
            -1,
            "",
            sm,
            append(ns, reverse(acc)),
            (
                w.qflow_with_peer_uni_count(fl, al_wrap((to + 1)))
                if al_truthy(uni)
                else w.qflow_with_peer_bidi_count(fl, al_wrap((to + 1)))
            )
        )
    else:
        sid = al_wrap((al_wrap((from_ * 4)) + al_wrap(((1 if al_truthy(cl) else 0) + (2 if al_truthy(uni) else 0)))))
        st = w.new_stream(sid, (0 if al_truthy(uni) else w.qflow_peer_sd_bl(fl)), msd)
        return acr_quic_tx__open_peer_acc(cl, uni, al_wrap((from_ + 1)), to, msd, map_put(sm, sid, st), cons(sid, acc), ns, fl)

# Implicitly open peer streams of one type with indices from..to (RFC 9000 Section 3.2).
# local
def acr_quic_tx__open_peer_loop(cl: bool, uni: bool, from_: int, to: int, msd: int, sm: dict[int, w.Qstream], ns: list[int], fl: w.Qflow) -> AcrQuicTx__StreamPartRes:
    return acr_quic_tx__open_peer_acc(cl, uni, from_, to, msd, sm, None, ns, fl)

# Validate a receive-side (send-side = nil) or send-side (send-side = t) stream frame,
# enforcing direction/limits and opening implicit peer streams as required by RFC 9000 Section 3.2.
def acr_quic_tx__stream_part_check(cl: bool, send_side: bool, sid: int, what: str, msd: int, sm: dict[int, w.Qstream], ns: list[int], fl: w.Qflow) -> AcrQuicTx__StreamPartRes:
    local = al_bool(al_num_eq((sid & 1), (0 if al_truthy(cl) else 1)))
    uni = w.uni_sid(sid)
    idx = (sid >> 2)
    if ((not al_truthy(send_side)) and al_truthy(local) and al_truthy(uni)):
        return acr_quic_tx__make_streampartres(5, (what + " on send-only stream"), sm, ns, fl)
    elif (al_truthy(send_side) and al_truthy(uni) and (not al_truthy(local))):
        return acr_quic_tx__make_streampartres(5, (what + " on receive-only stream"), sm, ns, fl)
    elif (sid in sm):
        return acr_quic_tx__make_streampartres(-1, "", sm, ns, fl)
    elif al_truthy(local):
        nxt = (w.qflow_next_uni(fl) if (al_truthy(send_side) and al_truthy(uni)) else w.qflow_next_bidi(fl))
        if (idx < nxt):
            return acr_quic_tx__make_streampartres(-1, "", sm, ns, fl)
        else:
            return acr_quic_tx__make_streampartres(5, (what + " on unopened stream"), sm, ns, fl)
    else:
        cnt = (
            w.qflow_peer_uni_count(fl)
            if ((not al_truthy(send_side)) and al_truthy(uni))
            else w.qflow_peer_bidi_count(fl)
        )
        lim = (
            w.qflow_our_max_uni(fl)
            if ((not al_truthy(send_side)) and al_truthy(uni))
            else w.qflow_our_max_bidi(fl)
        )
        if (idx < cnt):
            return acr_quic_tx__make_streampartres(-1, "", sm, ns, fl)
        elif (idx >= lim):
            return acr_quic_tx__make_streampartres(4, "stream limit exceeded", sm, ns, fl)
        else:
            return acr_quic_tx__open_peer_loop(cl, (uni if (not al_truthy(send_side)) else None), cnt, idx, msd, sm, ns, fl)

# Build a padded RFC 9000 Section 8.2.1 1-RTT migration probe packet if candidate-path budget allows.
def acr_quic_tx__mig_build_probe(cipher: int, phase: int, dcid: str, pn: int, la: int, raw: str, key: str, iv: str, hp: str, pad1200: bool) -> str:
    pl = (w.pad_short_1200(raw, al_len(dcid), pn, la) if al_truthy(pad1200) else raw)
    return qc.protect_short_cipher(cipher, phase, dcid, pn, la, pl, key, iv, hp)

# Fold newly acknowledged packets ps (in order) through CUBIC.
# local
def acr_quic_tx__ack_cc_fold[F](cc: w.Qcong, ps: list[w.Qsent[F]], now: int) -> w.Qcong:
    if (ps is None):
        return cc
    else:
        return acr_quic_tx__ack_cc_fold(qcc.cubic_on_ack(cc, head(ps), now), tail(ps), now)

# Retire the packets ps that the ACK ranges rs cover from SentTree (one O(log n) range cut per ACK range,
# not one delete per packet) and fold them through CUBIC, without copying QConn.
def acr_quic_tx__ack_fold[F](sent: w.Senttree[F], cc: w.Qcong, ps: list[w.Qsent[F]], rs: list[tuple[int, int]], now: int) -> tuple[w.Senttree[F], w.Qcong]:
    return cons(w.sn_del_acked(sent, rs), acr_quic_tx__ack_cc_fold(cc, ps, now))

# True when both receive and transmit directions of stream st are finished so it can be garbage collected.
def acr_quic_tx__stream_gc_ready(st: w.Qstream, local: bool, uni: bool) -> bool:
    return (
        al_or(
            (al_bool((not al_truthy(local))) if al_truthy(uni) else None),
            lambda: al_or(w.qstream_tx_reset(st), lambda: w.stream_tx_done(st))
        )
        if al_truthy(al_or(
            (local if al_truthy(uni) else None),
            lambda: al_or(w.qstream_fin_delivered(st), lambda: al_bool((w.qstream_rx_reset(st) >= 0)))
        ))
        else None
    )

# Result of pulling up to max-bytes of ready stream chunks (fitting within the 4 KiB actor message slab).
@dataclass(frozen=True)
class AcrQuicTx__RxPull:
    data: str
    rest: list[str]
    rest_len: int
    fin: bool

# Take leading chunks from forward-ordered xs up to max-bytes (always taking at least one chunk).
# local
def acr_quic_tx__take_rx_chunks(xs: list[str], max_b: int, got: int, acc: list[str]) -> tuple[list[str], list[str]]:
    if (xs is None):
        return cons(reverse(acc), None)
    else:
        c = head(xs)
        n = al_len(c)
        if ((not (acc is None)) and (al_wrap((got + n)) > max_b)):
            return cons(reverse(acc), xs)
        else:
            return acr_quic_tx__take_rx_chunks(tail(xs), max_b, al_wrap((got + n)), cons(c, acc))

# Pull up to max-b bytes from reversed ready queue rq (total length rlen), preserving chunk order.
def acr_quic_tx__pull_rx_chunks(rq: list[str], rlen: int, fin_all: bool, max_b: int) -> AcrQuicTx__RxPull:
    if (rq is None):
        return acr_quic_tx__make_rxpull("", None, 0, fin_all)
    elif (rlen <= max_b):
        data = (head(rq) if (tail(rq) is None) else bytes_concat(reverse(rq)))
        return acr_quic_tx__make_rxpull(data, None, 0, fin_all)
    else:
        fwd = reverse(rq)
        tk = acr_quic_tx__take_rx_chunks(fwd, max_b, 0, None)
        taken = head(tk)
        rem = tail(tk)
        data = (head(taken) if (tail(taken) is None) else bytes_concat(taken))
        return acr_quic_tx__make_rxpull(
            data,
            reverse(rem),
            al_wrap((rlen - al_len(data))),
            (al_bool((rem is None)) if al_truthy(fin_all) else None)
        )

# Stream st with its whole send side replaced in one record copy: head chunk, read position in it, forward
# (q) and reversed (rq) tail chunks, unsent byte total, next send offset, FIN requested and FIN sent.
# local
def acr_quic_tx__with_tx(st: w.Qstream, head_2: str, pos: int, q: list[str], rq: list[str], unsent: int, off: int, fin: bool, fin_sent: bool) -> w.Qstream:
    return w.make_qstream(
        w.qstream_id(st),
        head_2,
        pos,
        q,
        rq,
        unsent,
        off,
        fin,
        fin_sent,
        w.qstream_tx_max(st),
        w.qstream_tx_reset(st),
        w.qstream_rx_chunks(st),
        w.qstream_rx_off(st),
        w.qstream_rx_ready(st),
        w.qstream_rx_ready_len(st),
        w.qstream_rx_fin(st),
        w.qstream_rx_high(st),
        w.qstream_rx_max(st),
        w.qstream_rx_read(st),
        w.qstream_rx_reset(st),
        w.qstream_fin_delivered(st)
    )

# Append outbound data (and a latched FIN) onto st in O(1): an empty queue takes data as its head chunk, a busy
# one conses it onto the reversed tail; an empty write stores no chunk and returns st itself when FIN is unchanged.
def acr_quic_tx__stream_append_tx(st: w.Qstream, data: str, fin: bool) -> w.Qstream:
    n = al_len(data)
    u = w.qstream_tx_unsent(st)
    f = al_or(w.qstream_tx_fin(st), lambda: fin)
    if al_num_eq(n, 0):
        if al_eq(f, w.qstream_tx_fin(st)):
            return st
        else:
            return w.qstream_with_tx_fin(st, f)
    elif al_num_eq(u, 0):
        return acr_quic_tx__with_tx(st, data, 0, None, None, n, w.qstream_tx_off(st), f, w.qstream_tx_fin_sent(st))
    else:
        return acr_quic_tx__with_tx(st, w.qstream_tx_head(st), w.qstream_tx_pos(st), w.qstream_tx_q(st), cons(data, w.qstream_tx_rq(st)), al_wrap((u + n)), w.qstream_tx_off(st), f, w.qstream_tx_fin_sent(st))

# Abandon the send side (RFC 9000 Section 3.1 "Reset Sent"): mark st reset and drop every queued chunk.
def acr_quic_tx__stream_reset_tx(st: w.Qstream) -> w.Qstream:
    return w.qstream_with_tx_reset(
        acr_quic_tx__with_tx(st, "", 0, None, None, 0, w.qstream_tx_off(st), w.qstream_tx_fin(st), w.qstream_tx_fin_sent(st)),
        True
    )

# Bytes taken off the front of a send queue and the queue (head, pos, q, rq) left behind.
@dataclass(frozen=True)
class AcrQuicTx__TxTake:
    data: str
    head: str
    pos: int
    q: list[str]
    rq: list[str]

# One frame payload from the reversed pieces ps (zero-copy when a single piece).
# local
def acr_quic_tx__txq_join(ps: list[str]) -> str:
    if (tail(ps) is None):
        return head(ps)
    else:
        return bytes_concat(reverse(ps))

# Take n > 0 bytes from pos of head on, then from q, then from rq reversed once per refill (amortized O(1) per chunk);
# pieces holds earlier parts newest first. A whole unread head passes through uncopied; an emptied queue leaves "".
# local
def acr_quic_tx__txq_take(head_2: str, pos: int, q: list[str], rq: list[str], n: int, pieces: list[str]) -> AcrQuicTx__TxTake:
    hl = al_len(head_2)
    r = al_wrap((hl - pos))
    if (n < r):
        return acr_quic_tx__make_txtake(
            acr_quic_tx__txq_join(cons(al_sub(head_2, pos, al_wrap((pos + n))), pieces)),
            head_2,
            al_wrap((pos + n)),
            q,
            rq
        )
    else:
        ps = cons((head_2 if al_num_eq(pos, 0) else al_sub(head_2, pos, hl)), pieces)
        fq = (reverse(rq) if (q is None) else q)
        frq = (None if (q is None) else rq)
        if (fq is None):
            return acr_quic_tx__make_txtake(acr_quic_tx__txq_join(ps), "", 0, None, None)
        elif al_num_eq(n, r):
            return acr_quic_tx__make_txtake(acr_quic_tx__txq_join(ps), head(fq), 0, tail(fq), frq)
        else:
            return acr_quic_tx__txq_take(head(fq), 0, tail(fq), frq, al_wrap((n - r)), ps)

# Result of carving one STREAM frame payload out of a stream within room and flow credit.
@dataclass(frozen=True)
class AcrQuicTx__FillStep:
    ok: bool
    st: w.Qstream
    fl: w.Qflow
    off: int
    data: str
    fin: bool
    used: int
    more: bool

# Carve one STREAM frame out of st within room bytes and stream/connection flow credit, coalescing across
# queued chunk boundaries; FIN rides on the frame that drains the queue (or alone once it is empty).
def acr_quic_tx__fill_one_stream(st: w.Qstream, fl: w.Qflow, sid: int, room: int) -> AcrQuicTx__FillStep:
    rem = w.qstream_tx_unsent(st)
    off = w.qstream_tx_off(st)
    hdr = al_wrap((3 + al_wrap((w.vlq_len(sid) + (w.vlq_len(off) if (off > 0) else 0)))))
    credit = w.imin(
        al_wrap((w.qstream_tx_max(st) - off)),
        al_wrap((w.qflow_peer_max_data(fl) - w.qflow_tx_data(fl)))
    )
    n = w.imax(0, w.imin(w.imin(rem, credit), al_wrap((room - hdr))))
    fin_now = (
        (al_bool((not al_truthy(w.qstream_tx_fin_sent(st)))) and al_bool(al_num_eq(n, rem)))
        if al_truthy(w.qstream_tx_fin(st))
        else None
    )
    if (al_truthy(w.qstream_tx_reset(st)) or
        (room < hdr) or
        (al_num_eq(n, 0) and (not al_truthy(fin_now)))):
        return acr_quic_tx__make_fillstep(None, st, fl, off, "", None, 0, None)
    else:
        tk = (
            acr_quic_tx__txq_take(w.qstream_tx_head(st), w.qstream_tx_pos(st), w.qstream_tx_q(st), w.qstream_tx_rq(st), n, None)
            if (n > 0)
            else acr_quic_tx__make_txtake("", "", 0, None, None)
        )
        d = acr_quic_tx__txtake_data(tk)
        m = al_len(d)
        st2 = acr_quic_tx__with_tx(st, acr_quic_tx__txtake_head(tk), acr_quic_tx__txtake_pos(tk), acr_quic_tx__txtake_q(tk), acr_quic_tx__txtake_rq(tk), al_wrap((rem - m)), al_wrap((off + m)), w.qstream_tx_fin(st), al_or(w.qstream_tx_fin_sent(st), lambda: fin_now))
        fl2 = w.qflow_with_tx_data(fl, al_wrap((w.qflow_tx_data(fl) + m)))
        return acr_quic_tx__make_fillstep(
            True,
            st2,
            fl2,
            off,
            d,
            fin_now,
            al_wrap((hdr + m)),
            w.stream_sendable(st2)
        )

# Split a payload string into <= chunk-sz pieces so cross-actor stream sends hit the 4 KiB slab cache.
# local
def acr_quic_tx__split_chunks_loop(s: str, pos: int, n: int, csz: int, acc: list[str]) -> list[str]:
    if (pos >= n):
        return reverse(acc)
    else:
        e = w.imin(n, al_wrap((pos + csz)))
        return acr_quic_tx__split_chunks_loop(s, e, n, csz, cons(al_sub(s, pos, e), acc))

# Split s into <= csz byte slices (zero-copy single-element list when csz <= 0 or (len s) <= csz).
def acr_quic_tx__split_send_chunks(s: str, csz: int) -> list[str]:
    if ((csz <= 0) or (al_len(s) <= csz)):
        return [s]
    else:
        return acr_quic_tx__split_chunks_loop(s, 0, al_len(s), csz, None)

# Compute PTO deadline for space i given latest in-flight send time ls and congestion state cc, or -1.
def acr_quic_tx__pto_deadline_val(ls: int, has_tx: bool, cc: w.Qcong, i: int) -> int:
    if ((ls < 0) or (not al_truthy(has_tx))):
        return -1
    else:
        return w.fx_sat_add(
            ls,
            w.fx_sat_mul_pos(
                w.pto_period(cc, i),
                al_wrap((1 << (w.imin(10, w.imax(0, w.qcong_pto_count(cc))) & 63)))
            )
        )

# Partition a batch of UDP datagrams into <= 3400 B sublists so every actor message hits the 4 KiB slab cache.
# local
def acr_quic_tx__chunk_dgrams_loop(ds: list[tuple[str, tuple[str, list[int]]]], bytes: int, cur: list[tuple[str, tuple[str, list[int]]]], out: list[list[tuple[str, tuple[str, list[int]]]]]) -> list[list[tuple[str, tuple[str, list[int]]]]]:
    if (ds is None):
        return reverse((out if (cur is None) else cons(reverse(cur), out)))
    else:
        it = head(ds)
        sz = al_wrap((al_len(head(it)) + 96))
        if ((not (cur is None)) and (al_wrap((bytes + sz)) > 3400)):
            return acr_quic_tx__chunk_dgrams_loop(tail(ds), sz, [it], cons(reverse(cur), out))
        else:
            return acr_quic_tx__chunk_dgrams_loop(tail(ds), al_wrap((bytes + sz)), cons(it, cur), out)

# Partition ds into <= 3400 B arrival-order sublists for lock-free 4 KiB actor mailbox delivery.
def acr_quic_tx__chunk_dgrams(ds: list[tuple[str, tuple[str, list[int]]]]) -> list[list[tuple[str, tuple[str, list[int]]]]]:
    return acr_quic_tx__chunk_dgrams_loop(ds, 0, None, None)

# Receive a batch of UDP datagrams via UDP_GRO recvmsg (with small-packet drain) or recvmmsg(2).
# !caps: !io
def acr_quic_tx__recv_dgram_batch(fd: int, gro: bool) -> list[tuple[str, tuple[str, list[int]]]]:
    b0 = (
        net.acr_udp_recv_gro(fd, 65535, 100)
        if al_truthy(gro)
        else net.udp_recv_batch(fd, 2048, 24, 100)
    )
    if (al_truthy(gro) and
        (not (b0 is None)) and
        (tail(b0) is None) and
        (al_len(head(head(b0))) < 400)):
        return acr_quic_tx__gro_drain(fd, 7, b0)
    else:
        return b0

# Kill a monitored socket reader and wait for its :DOWN notice, retrying up to tries times (2 s each).
# !caps: (!io !actors)
def acr_quic_tx__stop_reader_generic[M](rd: Pid[M], tries: int) -> bool:
    if (tries <= 0):
        return None
    else:
        sup.exit_actor(rd, sym("kill"))
        __xar_msg = recv_timeout(2000)  # recv-match
        if __xar_msg is None:
            return acr_quic_tx__stop_reader_generic(rd, al_wrap((tries - 1)))
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, rd)):
                    return True

# Close fd only after the reader actor's exit is confirmed by :DOWN.
# !caps: (!io !actors)
def acr_quic_tx__close_after_reader_generic[M](rd: Pid[M], fd: int) -> bool:
    if al_truthy(acr_quic_tx__stop_reader_generic(rd, 10)):
        net.acr_udp_close(fd)
        return True
    else:
        return None

# Force-kill every actor in ps.
# !caps: !actors
def acr_quic_tx__kill_all_generic[M](ps: list[Pid[M]]) -> bool:
    if (ps is None):
        return True
    else:
        sup.exit_actor(head(ps), sym("kill"))
        return acr_quic_tx__kill_all_generic(tail(ps))

# Send msg once to every distinct pid in ps.
# !caps: !actors
def acr_quic_tx__close_all_generic[M](ps: list[Pid[M]], seen: list[Pid[M]], msg: M) -> bool:
    if (ps is None):
        return True
    elif al_truthy(member(head(ps), seen)):
        return acr_quic_tx__close_all_generic(tail(ps), seen, msg)
    else:
        send(head(ps), msg)
        return acr_quic_tx__close_all_generic(tail(ps), cons(head(ps), seen), msg)

# Compute safe 1-RTT frame room from local max-dgram (default 1200) and peer max_udp_payload_size.
def acr_quic_tx__app_frame_room(max_dgram: int, peer_max_udp: int) -> int:
    lim = w.imin(max_dgram, peer_max_udp)
    if (lim <= 1200):
        return 1140
    else:
        return w.imax(1140, al_wrap((lim - 48)))

# Convert idle-ms to nanoseconds, clamped to [0, 57646075230] ms (~1.8 yr) so 61-bit ns math never wraps.
# local
def acr_quic_tx__idle_timeout_ns(idle_ms: int) -> int:
    return al_wrap((w.imax(0, w.imin(idle_ms, 57646075230)) * 1000000))

# Compute earliest connection timer deadline across calls, close, handshake, idle, PTO, and loss.
def acr_quic_tx__ku_next_deadline(state: int, client: bool, calls: int, crd: int, linger: int, born: int, hs_tmo: int, last_rx: int, idle_ms: int, pto: int, l0: int, l1: int, l2: int) -> int:
    if (state >= 2):
        return w.dl_min(calls, linger)
    else:
        return w.dl_min(
            w.dl_min(calls, crd),
            w.dl_min(
                (
                    -1
                    if (al_truthy(client) or (not al_num_eq(state, 0)))
                    else w.fx_sat_add(born, w.imax(0, hs_tmo))
                ),
                w.dl_min(
                    w.fx_sat_add(last_rx, acr_quic_tx__idle_timeout_ns(idle_ms)),
                    w.dl_min(pto, w.dl_min(l0, w.dl_min(l1, l2)))
                )
            )
        )

# Highest space with send keys, preferring 1-RTT for application closes.
def acr_quic_tx__close_space_idx(k0: bool, k1: bool, k2: bool, state: int) -> int:
    if al_truthy(k2):
        if al_num_eq(state, 1):
            return 2
        elif al_truthy(k1):
            return 1
        else:
            return 2
    elif al_truthy(k1):
        return 1
    elif al_truthy(k0):
        return 0
    else:
        return -1

# Build a padded migration probe packet for candidate path p1 if anti-amplification budget permits.
def acr_quic_tx__mig_finish_probe(p1: qcc.Qpath, cipher: int, phase: int, dcid: str, pn: int, la: int, raw: str, key: str, iv: str, hp: str) -> tuple[qcc.Qpath, bool]:
    ppkt = acr_quic_tx__mig_build_probe(cipher, phase, dcid, pn, la, raw, key, iv, hp, qcc.path_amp_ok(p1, 1200))
    ok = qcc.path_amp_ok(p1, al_len(ppkt))
    return cons((qcc.qpath_with_probe(qcc.path_add_tx(p1, al_len(ppkt)), ppkt) if al_truthy(ok) else p1), ok)

# Protect a single packet in space i (0 Initial, 1 Handshake, 2 1-RTT) with optional path padding.
def acr_quic_tx__protect_space_pkt(i: int, cipher: int, phase: int, dcid: str, scid: str, pn: int, la: int, raw: str, key: str, iv: str, hp: str, pad_path: bool) -> str:
    payload = (w.pad_min(raw, 1162) if al_num_eq(i, 0) else (w.pad_short_1200(raw, al_len(dcid), pn, la) if (al_num_eq(i, 2) and al_truthy(pad_path)) else raw))
    if (i < 0):
        return ""
    elif al_num_eq(i, 2):
        return qc.protect_short_cipher(cipher, phase, dcid, pn, la, payload, key, iv, hp)
    else:
        return qc.protect_long_cipher(
            qc.quic_suite_for_key(cipher, key),
            (0 if al_num_eq(i, 0) else 2),
            dcid,
            scid,
            "",
            pn,
            la,
            payload,
            key,
            iv,
            hp
        )

# Bind an ephemeral local UDP socket matching the address family of peer ip.
# !caps: !io
def acr_quic_tx__bind_any_udp(ip: str) -> tuple[int, int] | None:
    return net.acr_udp_bind_opt(("::" if (bytes_find_byte(ip, 0, 58) >= 0) else "0.0.0.0"), 0)

# RFC 9001 Section 5.2 Initial secrets (client . server) for the client's original DCID.
def acr_quic_tx__initial_secrets_raw(odcid: str) -> tuple[str, str]:
    init = tls.hkdf_extract(w.hexc("38762cf7f55934b34d179ae6a4c80cadccbb7f0a"), odcid)
    return cons(
        tls.hkdf_expand_label(init, "client in", "", 32),
        tls.hkdf_expand_label(init, "server in", "", 32)
    )

# True when a connection has hit its idle timeout or unestablished server handshake timeout.
def acr_quic_tx__conn_idle_expired(now: int, last_rx: int, idle_ms: int, client: bool, state: int, born: int, hs_tmo: int) -> bool:
    return (
        al_bool((al_wrap((now - last_rx)) >= acr_quic_tx__idle_timeout_ns(idle_ms))) or
        (
            al_bool((not al_truthy(client))) and
            (al_bool(al_num_eq(state, 0)) and al_bool((al_wrap((now - born)) >= hs_tmo)))
        )
    )

# Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
# local
# !caps: !actors
def acr_quic_tx____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Return t iff local actor p is still alive (zero leaked monitors).
# !caps: !actors
def acr_quic_tx__pid_alive_p[M](p: Pid[M]) -> bool:
    return acr_quic_tx____acr_rt_pid_alive(p)

