# [Alien pure view (python) | 36 fns, 4 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_quic_cc

# export: qpath, make-qpath, qpath-ip, qpath-port, qpath-challenge, qpath-rx, qpath-tx, qpath-sent-ns, qpath-probe, qpath-secret, qpath-seq, qpath-with-rx, qpath-with-tx, qpath-with-probe, qpath-with-seq, empty-path, path-clear, path-next-token, path-record-client-chal, path-start-probe, path-amp-ok, path-add-rx, path-add-tx, qpeercid, make-qpeercid, qpeercid-seq, qpeercid-cid, qpeercid-tok, qlocalcid, make-qlocalcid, qlocalcid-seq, qlocalcid-cid, qcids, make-qcids, qcids-active-seq, qcids-retire-hi, qcids-peer, qcids-local, qcids-local-max, qcids-ep-reg, qcids-ep-unreg, cids-init, cids-has-local, cids-local-list, cids-issue-local, cids-retire-local, cids-clear-ep, cids-on-peer-new, cids-pop-peer, icbrt, cubic-k-ms, cubic-w-cubic, cubic-new-cong, cubic-on-path-change, cubic-rtt-update, cubic-on-ack, cubic-on-loss, cubic-burst-cap

import acr_quic_wire as w

# Candidate peer address awaiting PATH_CHALLENGE / PATH_RESPONSE validation (ip "" = none),
# plus per-connection 32-byte CSPRNG secret and monotonic counter for unpredictable tokens.
@dataclass(frozen=True)
class AcrQuicCc__QPath:
    ip: str
    port: int
    challenge: str
    rx: int
    tx: int
    sent_ns: int
    probe: str
    secret: str
    seq: int

# Empty path state carrying the connection's 32-byte CSPRNG path secret.
def acr_quic_cc__empty_path(secret: str) -> AcrQuicCc__QPath:
    return acr_quic_cc__make_qpath("", 0, "", 0, 0, 0, "", secret, 0)

# Clear the active candidate path while preserving the connection's CSPRNG secret and counter.
def acr_quic_cc__path_clear(p: AcrQuicCc__QPath) -> AcrQuicCc__QPath:
    return acr_quic_cc__make_qpath(
        "",
        0,
        "",
        0,
        0,
        0,
        "",
        acr_quic_cc__qpath_secret(p),
        acr_quic_cc__qpath_seq(p)
    )

# Derive an unpredictable 8-byte PATH_CHALLENGE token via sha256(secret || counter || ip || port)
# and increment the monotonic per-connection counter (RFC 9000 Section 8.2.1).
def acr_quic_cc__path_next_token(p: AcrQuicCc__QPath, ip: str, port: int) -> tuple[AcrQuicCc__QPath, str]:
    n = al_wrap((acr_quic_cc__qpath_seq(p) + 1))
    cnt = (w.be32((n >> 32)) + w.be32(n))
    tok = al_sub((sha256((acr_quic_cc__qpath_secret(p) + cnt + ip + ":" + str(port)))), 0, 8)
    return cons(acr_quic_cc__qpath_with_seq(p, n), tok)

# Record a client-initiated PATH_CHALLENGE token awaiting matching PATH_RESPONSE (RFC 9000 Section 9.2).
def acr_quic_cc__path_record_client_chal(p: AcrQuicCc__QPath, tok: str, now: int) -> AcrQuicCc__QPath:
    return acr_quic_cc__make_qpath(
        "",
        0,
        tok,
        0,
        0,
        now,
        "",
        acr_quic_cc__qpath_secret(p),
        acr_quic_cc__qpath_seq(p)
    )

# Start or continue probing candidate path (ip, port): reuse challenge on same candidate, else mint fresh token.
def acr_quic_cc__path_start_probe(p: AcrQuicCc__QPath, ip: str, port: int, rx: int, now: int) -> AcrQuicCc__QPath:
    if (al_equal(ip, acr_quic_cc__qpath_ip(p)) and
        al_num_eq(port, acr_quic_cc__qpath_port(p)) and
        (al_len(acr_quic_cc__qpath_challenge(p)) > 0)):
        return acr_quic_cc__path_add_rx(p, rx)
    else:
        nt = acr_quic_cc__path_next_token(p, ip, port)
        return acr_quic_cc__make_qpath(
            ip,
            port,
            tail(nt),
            rx,
            0,
            now,
            "",
            acr_quic_cc__qpath_secret(head(nt)),
            acr_quic_cc__qpath_seq(head(nt))
        )

# True when sending n bytes to the unvalidated candidate path respects the 3x anti-amplification limit.
def acr_quic_cc__path_amp_ok(p: AcrQuicCc__QPath, n: int) -> bool:
    return (
        al_bool((n >= 0)) and
        al_bool((w.fx_sat_add(w.imax(0, acr_quic_cc__qpath_tx(p)), n) <= w.fx_sat_mul_pos(3, w.imax(0, acr_quic_cc__qpath_rx(p)))))
    )

# Credit n received bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1).
def acr_quic_cc__path_add_rx(p: AcrQuicCc__QPath, n: int) -> AcrQuicCc__QPath:
    return acr_quic_cc__qpath_with_rx(p, w.fx_sat_add(w.imax(0, acr_quic_cc__qpath_rx(p)), w.imax(0, n)))

# Debit n transmitted bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1).
def acr_quic_cc__path_add_tx(p: AcrQuicCc__QPath, n: int) -> AcrQuicCc__QPath:
    return acr_quic_cc__qpath_with_tx(p, w.fx_sat_add(w.imax(0, acr_quic_cc__qpath_tx(p)), w.imax(0, n)))

# Binary search for floor(cbrt(n)) over [lo, hi] with hi <= 1048575 so mid^3 stays below 2^60.
# local
def acr_quic_cc__icbrt_loop(n: int, lo: int, hi: int) -> int:
    if (lo > hi):
        return hi
    else:
        mid = (al_wrap((lo + hi)) >> 1)
        cube = al_wrap((al_wrap((mid * mid)) * mid))
        if al_num_eq(cube, n):
            return mid
        elif (cube < n):
            return acr_quic_cc__icbrt_loop(n, al_wrap((mid + 1)), hi)
        else:
            return acr_quic_cc__icbrt_loop(n, lo, al_wrap((mid - 1)))

# Exact integer floor cube root for non-negative fixnums.
def acr_quic_cc__icbrt(n: int) -> int:
    if (n <= 0):
        return 0
    elif (n <= 1):
        return 1
    else:
        return acr_quic_cc__icbrt_loop(n, 1, w.imin(n, 1048575))

# RFC 9438 Section 4.1 inflection time K in milliseconds: cbrt((W_max / SMSS) * (1 - beta) / C) * 1000
# = cbrt(W_max * 625000) for SMSS = 1200, beta = 0.7, C = 0.4.
def acr_quic_cc__cubic_k_ms(w_max: int) -> int:
    if (w_max <= 0):
        return 0
    else:
        return acr_quic_cc__icbrt(al_wrap((w.imin(w_max, 1000000000) * 625000)))

# RFC 9438 Section 4.1 W_cubic(t) in bytes at elapsed time t-ms (ms) for origin w-max and K = k-ms.
# W_cubic(t) = W_max + 0.4 * 1200 * ((t - K) / 1000)^3 = W_max + (480 * (t - K)^3) / 10^9.
def acr_quic_cc__cubic_w_cubic(w_max: int, k_ms: int, t_ms: int) -> int:
    raw = w.fx_sat_sub(t_ms, k_ms)
    d = w.imax(-100000, w.imin(100000, raw))
    delta = (
        al_wrap((al_wrap((al_wrap((al_wrap((d * d)) * d)) * 480)) // 1000000000))
        if ((d >= -10000) and (d <= 10000))
        else al_wrap((al_wrap((al_wrap((al_wrap((al_wrap((d * d)) // 1000)) * d)) * 480)) // 1000000))
    )
    return w.imax(2400, w.fx_sat_add(w_max, delta))

# Fresh RFC 9438 CUBIC congestion state (10-packet initial window = 12000 B, 333 ms initial SRTT).
def acr_quic_cc__cubic_new_cong() -> w.Qcong:
    return w.make_qcong(
        12000,
        1000000000000,
        0,
        0,
        333000000,
        166000000,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        12000,
        0,
        0,
        0,
        0
    )

# RFC 9000 Section 9.4: reset congestion controller and RTT estimator when peer IP changes;
# preserve state across port-only NAT rebinding.
def acr_quic_cc__cubic_on_path_change(cc: w.Qcong, old_ip: str, new_ip: str) -> w.Qcong:
    if al_equal(old_ip, new_ip):
        return cc
    else:
        return acr_quic_cc__cubic_new_cong()

# Update RFC 9002 RTT estimates and HyStart++ (RFC 9406) slow-start delay detector.
def acr_quic_cc__cubic_rtt_update(cc: w.Qcong, sample: int) -> w.Qcong:
    s = w.imax(sample, 1000)
    cc1 = w.rtt_update(cc, s)
    mr0 = w.qcong_min_rtt(cc1)
    mr = (s if ((mr0 <= 0) or (s < mr0)) else mr0)
    cc2 = w.qcong_with_min_rtt(cc1, mr)
    if ((w.qcong_cwnd(cc2) >= w.qcong_ssthresh(cc2)) or (w.qcong_cwnd(cc2) < 19200)):
        return cc2
    else:
        cm0 = w.qcong_curr_rtt_min(cc2)
        cm = (s if ((cm0 <= 0) or (s < cm0)) else cm0)
        n = al_wrap((w.qcong_rtt_samples(cc2) + 1))
        if (n < 8):
            return w.qcong_with_rtt_samples(w.qcong_with_curr_rtt_min(cc2, cm), n)
        else:
            thresh = w.imax(4000000, w.imin(16000000, al_wrap((mr // 8))))
            spike = al_bool((cm >= w.fx_sat_add(mr, thresh)))
            css = w.qcong_css_rounds(cc2)
            cc3 = w.qcong_with_rtt_samples(w.qcong_with_curr_rtt_min(cc2, 0), 0)
            if (al_truthy(spike) and al_num_eq(css, 0)):
                return w.qcong_with_css_rounds(cc3, 5)
            elif (al_truthy(spike) and al_num_eq(css, 1)):
                return w.qcong_with_css_rounds(w.qcong_with_ssthresh(cc3, w.qcong_cwnd(cc3)), 0)
            elif (css > 0):
                return w.qcong_with_css_rounds(cc3, al_wrap((css - 1)))
            else:
                return cc3

# Overflow-free floor((acked * 10800) / (17 * cw-safe)) for Reno-friendly W_est increment.
# local
def acr_quic_cc__cubic_west_inc(acked: int, cw_safe: int) -> int:
    if ((acked <= 100000000000000) and (cw_safe <= 67818912035696880)):
        return al_wrap((al_wrap((acked * 10800)) // al_wrap((17 * cw_safe))))
    else:
        return al_wrap((w.fx_sat_mul_pos(al_wrap((acked // 17)), 10800) // cw_safe))

# Overflow-free floor((diff * acked) / cw-safe) with diff > 0, acked >= 0, cw-safe >= 1200.
# local
def acr_quic_cc__cubic_scale_div(diff: int, acked: int, cw_safe: int) -> int:
    if (acked <= 0):
        return 0
    elif (diff <= al_wrap((1152921504606846975 // acked))):
        return al_wrap((al_wrap((diff * acked)) // cw_safe))
    elif (acked >= cw_safe):
        return w.fx_sat_add(
            w.fx_sat_mul_pos(al_wrap((acked // cw_safe)), diff),
            al_wrap((w.fx_sat_mul_pos((acked % cw_safe), (diff >> 30)) // w.imax(1, (cw_safe >> 30))))
        )
    else:
        return al_wrap((w.fx_sat_mul_pos((diff >> 30), acked) // w.imax(1, (cw_safe >> 30))))

# Exact overflow-free floor((cw * num) / den) for small positive den (10 or 20) up to 2^60 - 1.
# local
def acr_quic_cc__cubic_mul_ratio(cw: int, num: int, den: int) -> int:
    c = w.imax(0, cw)
    return al_wrap((al_wrap((al_wrap((c // den)) * num)) + al_wrap((al_wrap(((c % den) * num)) // den))))

# CUBIC congestion avoidance step on one acknowledged packet of size acked at timestamp now (ns).
# local
def acr_quic_cc__cubic_ca_ack(cc: w.Qcong, acked: int, now: int) -> w.Qcong:
    cw = w.imax(0, w.qcong_cwnd(cc))
    ap = w.imax(0, acked)
    ep0 = w.qcong_epoch_start(cc)
    cc1 = (
        cc
        if (ep0 > 0)
        else (
            lambda wm:
                (
                    lambda orig:
                        (
                            lambda kms:
                                w.qcong_with_w_est(
                                    w.qcong_with_k_ms(
                                        w.qcong_with_origin_point(w.qcong_with_epoch_start(cc, w.imax(1, now)), orig),
                                        kms
                                    ),
                                    cw
                                )
                        )((acr_quic_cc__cubic_k_ms(wm) if (cw < wm) else 0))
                )((wm if (cw < wm) else cw))
        )(w.qcong_w_max(cc))
    )
    t_ms = w.imax(0, al_wrap((w.fx_sat_sub(now, w.qcong_epoch_start(cc1)) // 1000000)))
    rtt_ms = w.imax(1, al_wrap((w.imax(0, w.qcong_srtt(cc1)) // 1000000)))
    wt = acr_quic_cc__cubic_w_cubic(w.qcong_origin_point(cc1), w.qcong_k_ms(cc1), w.fx_sat_add(t_ms, rtt_ms))
    cw_safe = w.imax(1200, cw)
    west = w.fx_sat_add(w.qcong_w_est(cc1), w.imax(1, acr_quic_cc__cubic_west_inc(ap, cw_safe)))
    cap15 = w.fx_sat_add(cw, al_wrap((cw // 2)))
    target = w.imin(cap15, w.imax(wt, west))
    inc = (
        w.imax(1, acr_quic_cc__cubic_scale_div(al_wrap((target - cw)), ap, cw_safe))
        if (target > cw)
        else w.imax(
            1,
            (
                al_wrap((al_wrap((ap * 12)) // cw_safe))
                if (ap <= al_wrap((1152921504606846975 // 12)))
                else w.fx_sat_mul_pos(12, al_wrap((ap // cw_safe)))
            )
        )
    )
    return w.qcong_with_w_est(w.qcong_with_cwnd(cc1, w.fx_sat_add(cw, inc)), west)

# RFC 9438 CUBIC window growth for one acknowledged packet at timestamp now (ns).
def acr_quic_cc__cubic_on_ack[F](cc: w.Qcong, p: w.Qsent[F], now: int) -> w.Qcong:
    sz = w.imax(0, w.qsent_size(p))
    bif = w.qcong_with_bif(cc, w.imax(0, w.fx_sat_sub(w.qcong_bif(cc), sz)))
    if (w.qsent_time(p) <= w.qcong_recovery(cc)):
        return bif
    elif (w.qcong_cwnd(cc) < w.qcong_ssthresh(cc)):
        grow = (w.imax(1, (sz >> 2)) if (w.qcong_css_rounds(cc) > 0) else sz)
        return w.qcong_with_cwnd(bif, w.fx_sat_add(w.imax(0, w.qcong_cwnd(cc)), grow))
    else:
        return acr_quic_cc__cubic_ca_ack(bif, sz, now)

# RFC 9438 Section 4.6/4.7 CUBIC congestion event: multiplicative decrease beta = 0.7 with fast convergence.
def acr_quic_cc__cubic_on_loss(cc: w.Qcong, sent_time: int, now: int) -> w.Qcong:
    if (sent_time <= w.qcong_recovery(cc)):
        return cc
    else:
        cw = w.imax(0, w.qcong_cwnd(cc))
        wlast = w.qcong_w_last_max(cc)
        wmax = (acr_quic_cc__cubic_mul_ratio(cw, 17, 20) if (cw < wlast) else cw)
        ncw = w.imax(2400, acr_quic_cc__cubic_mul_ratio(cw, 7, 10))
        return w.qcong_with_css_rounds(
            w.qcong_with_epoch_start(
                w.qcong_with_w_last_max(
                    w.qcong_with_w_max(
                        w.qcong_with_cwnd(w.qcong_with_ssthresh(w.qcong_with_recovery(cc, now), ncw), ncw),
                        wmax
                    ),
                    cw
                ),
                0
            ),
            0
        )

# Paced burst cap (in packets) for a single 1-RTT flush based on available congestion window.
def acr_quic_cc__cubic_burst_cap(cc: w.Qcong) -> int:
    if (w.qcong_probes(cc) > 0):
        return 2
    else:
        avail = w.imax(0, w.fx_sat_sub(w.qcong_cwnd(cc), w.qcong_bif(cc)))
        if (avail >= 38400):
            return 32
        else:
            return w.imax(1, al_wrap((al_wrap((avail + 1199)) // 1200)))

# One spare peer-issued Connection ID received via NEW_CONNECTION_ID.
@dataclass(frozen=True)
class AcrQuicCc__QPeerCid:
    seq: int
    cid: str
    tok: str

# One active locally issued Connection ID (seq 0 is initial scid; seq >= 1 issued via NEW_CONNECTION_ID).
@dataclass(frozen=True)
class AcrQuicCc__QLocalCid:
    seq: int
    cid: str

# Per-connection CID pool tracking active peer DCID seq, retire_prior_to watermark, bounded spare peer
# CIDs (max 8), active local SCIDs and pending endpoint routing table updates.
@dataclass(frozen=True)
class AcrQuicCc__QCids:
    active_seq: int
    retire_hi: int
    peer: list[AcrQuicCc__QPeerCid]
    local: list[AcrQuicCc__QLocalCid]
    local_max: int
    ep_reg: list[str]
    ep_unreg: list[str]

# Initial CID pool seeded with the connection's initial local SCID at sequence number 0.
def acr_quic_cc__cids_init(scid: str) -> AcrQuicCc__QCids:
    return acr_quic_cc__make_qcids(0, 0, None, [acr_quic_cc__make_qlocalcid(0, scid)], 0, None, None)

# True when cid matches any currently active local CID in xs.
# local
def acr_quic_cc__local_has_loop(xs: list[AcrQuicCc__QLocalCid], cid: str) -> bool:
    if (xs is None):
        return None
    elif al_equal(acr_quic_cc__qlocalcid_cid(head(xs)), cid):
        return True
    else:
        return acr_quic_cc__local_has_loop(tail(xs), cid)

# True when cid is an active local Connection ID for this connection.
def acr_quic_cc__cids_has_local(cs: AcrQuicCc__QCids, cid: str) -> bool:
    return acr_quic_cc__local_has_loop(acr_quic_cc__qcids_local(cs), cid)

# Extract the raw byte strings of all active local CIDs.
# local
def acr_quic_cc__local_cids_loop(xs: list[AcrQuicCc__QLocalCid], acc: list[str]) -> list[str]:
    if (xs is None):
        return reverse(acc)
    else:
        return acr_quic_cc__local_cids_loop(tail(xs), cons(acr_quic_cc__qlocalcid_cid(head(xs)), acc))

# List of all active local CID strings (for endpoint cleanup on close).
def acr_quic_cc__cids_local_list(cs: AcrQuicCc__QCids) -> list[str]:
    return acr_quic_cc__local_cids_loop(acr_quic_cc__qcids_local(cs), None)

# Mint rem fresh 8-byte CSPRNG-derived local CIDs and 16-byte stateless reset tokens starting at seq.
# local
def acr_quic_cc__issue_local_loop(secret: str, seq: int, rem: int, loc: list[AcrQuicCc__QLocalCid], reg: list[str], out: list[tuple[int, tuple[str, str]]]) -> tuple[list[AcrQuicCc__QLocalCid], tuple[list[str], list[tuple[int, tuple[str, str]]]]]:
    if (rem <= 0):
        return cons(loc, cons(reg, reverse(out)))
    else:
        cid = al_sub((sha256((secret + "cid-id:" + str(seq)))), 0, 8)
        tok = al_sub((sha256((secret + "cid-rst:" + str(seq)))), 0, 16)
        return acr_quic_cc__issue_local_loop(secret, al_wrap((seq + 1)), al_wrap((rem - 1)), append(loc, [acr_quic_cc__make_qlocalcid(seq, cid)]), cons(cid, reg), cons(cons(seq, cons(cid, tok)), out))

# Issue count spare local CIDs, recording them in local and ep-reg and returning (cs . ((seq . (cid . tok)) ...)).
def acr_quic_cc__cids_issue_local(cs: AcrQuicCc__QCids, secret: str, count: int) -> tuple[AcrQuicCc__QCids, list[tuple[int, tuple[str, str]]]]:
    if (count <= 0):
        return cons(cs, None)
    else:
        start = al_wrap((acr_quic_cc__qcids_local_max(cs) + 1))
        r = acr_quic_cc__issue_local_loop(secret, start, count, acr_quic_cc__qcids_local(cs), acr_quic_cc__qcids_ep_reg(cs), None)
        cs1 = acr_quic_cc__make_qcids(
            acr_quic_cc__qcids_active_seq(cs),
            acr_quic_cc__qcids_retire_hi(cs),
            acr_quic_cc__qcids_peer(cs),
            head(r),
            al_wrap((acr_quic_cc__qcids_local_max(cs) + count)),
            head(tail(r)),
            acr_quic_cc__qcids_ep_unreg(cs)
        )
        return cons(cs1, tail(tail(r)))

# Remove local CID with sequence number seq, returning (remaining-reversed . retired-cid-or-empty).
# local
def acr_quic_cc__drop_local_seq(xs: list[AcrQuicCc__QLocalCid], seq: int, acc: list[AcrQuicCc__QLocalCid], found: str) -> tuple[list[AcrQuicCc__QLocalCid], str]:
    if (xs is None):
        return cons(reverse(acc), found)
    elif al_num_eq(acr_quic_cc__qlocalcid_seq(head(xs)), seq):
        return acr_quic_cc__drop_local_seq(tail(xs), seq, acc, acr_quic_cc__qlocalcid_cid(head(xs)))
    else:
        return acr_quic_cc__drop_local_seq(tail(xs), seq, cons(head(xs), acc), found)

# Handle RETIRE_CONNECTION_ID(seq): status 1 = PROTOCOL_VIOLATION (unknown seq), 0 = ok (unregisters retired CID).
def acr_quic_cc__cids_retire_local(cs: AcrQuicCc__QCids, seq: int) -> tuple[AcrQuicCc__QCids, int]:
    if ((seq < 0) or (seq > acr_quic_cc__qcids_local_max(cs))):
        return cons(cs, 1)
    elif (al_len(acr_quic_cc__qcids_local(cs)) <= 1):
        return cons(cs, 0)
    else:
        r = acr_quic_cc__drop_local_seq(acr_quic_cc__qcids_local(cs), seq, None, "")
        rcid = tail(r)
        if al_num_eq(al_len(rcid), 0):
            return cons(cs, 0)
        else:
            return cons(
                acr_quic_cc__make_qcids(
                    acr_quic_cc__qcids_active_seq(cs),
                    acr_quic_cc__qcids_retire_hi(cs),
                    acr_quic_cc__qcids_peer(cs),
                    head(r),
                    acr_quic_cc__qcids_local_max(cs),
                    acr_quic_cc__qcids_ep_reg(cs),
                    cons(rcid, acr_quic_cc__qcids_ep_unreg(cs))
                ),
                0
            )

# Clear pending endpoint registration/unregistration queues after flushing them to the endpoint actor.
def acr_quic_cc__cids_clear_ep(cs: AcrQuicCc__QCids) -> AcrQuicCc__QCids:
    return acr_quic_cc__make_qcids(
        acr_quic_cc__qcids_active_seq(cs),
        acr_quic_cc__qcids_retire_hi(cs),
        acr_quic_cc__qcids_peer(cs),
        acr_quic_cc__qcids_local(cs),
        acr_quic_cc__qcids_local_max(cs),
        None,
        None
    )

# True when peer CID sequence number seq is already stored in xs.
# local
def acr_quic_cc__peer_has_seq(xs: list[AcrQuicCc__QPeerCid], seq: int) -> bool:
    if (xs is None):
        return None
    elif al_num_eq(acr_quic_cc__qpeercid_seq(head(xs)), seq):
        return True
    else:
        return acr_quic_cc__peer_has_seq(tail(xs), seq)

# Drop peer CIDs with seq < rhi, returning (kept . retired-seqs).
# local
def acr_quic_cc__peer_retire_below(xs: list[AcrQuicCc__QPeerCid], rhi: int, kept: list[AcrQuicCc__QPeerCid], rseqs: list[int]) -> tuple[list[AcrQuicCc__QPeerCid], list[int]]:
    if (xs is None):
        return cons(reverse(kept), reverse(rseqs))
    else:
        e = head(xs)
        if (acr_quic_cc__qpeercid_seq(e) < rhi):
            return acr_quic_cc__peer_retire_below(tail(xs), rhi, kept, cons(acr_quic_cc__qpeercid_seq(e), rseqs))
        else:
            return acr_quic_cc__peer_retire_below(tail(xs), rhi, cons(e, kept), rseqs)

# Record a validated peer NEW_CONNECTION_ID(seq, ret, cid, tok), enforcing retire_prior_to and 8-entry cap.
# Sequence numbers already below the prior retire_prior_to watermark are ignored (no duplicate retires).
# Returns (updated-cs . (active-dcid . retire-seqs-to-send)).
def acr_quic_cc__cids_on_peer_new(cs: AcrQuicCc__QCids, cur_dcid: str, seq: int, ret: int, cid: str, tok: str) -> tuple[AcrQuicCc__QCids, tuple[str, list[int]]]:
    old_rhi = acr_quic_cc__qcids_retire_hi(cs)
    rhi = w.imax(old_rhi, ret)
    aseq = acr_quic_cc__qcids_active_seq(cs)
    if (seq < old_rhi):
        return cons(cs, cons(cur_dcid, None))
    elif (seq < rhi):
        return cons(cs, cons(cur_dcid, (None if al_num_eq(seq, aseq) else [seq])))
    else:
        pr = acr_quic_cc__peer_retire_below(acr_quic_cc__qcids_peer(cs), rhi, None, None)
        kept = head(pr)
        rseqs = tail(pr)
        add = (
            al_bool((not al_num_eq(seq, aseq))) and
            (al_bool((not al_truthy(acr_quic_cc__peer_has_seq(kept, seq)))) and al_bool((al_len(kept) < 8)))
        )
        kept2 = (append(kept, [acr_quic_cc__make_qpeercid(seq, cid, tok)]) if al_truthy(add) else kept)
        if ((aseq < rhi) and (not (kept2 is None))):
            nxt = head(kept2)
            return cons(
                acr_quic_cc__make_qcids(
                    acr_quic_cc__qpeercid_seq(nxt),
                    rhi,
                    tail(kept2),
                    acr_quic_cc__qcids_local(cs),
                    acr_quic_cc__qcids_local_max(cs),
                    acr_quic_cc__qcids_ep_reg(cs),
                    acr_quic_cc__qcids_ep_unreg(cs)
                ),
                cons(acr_quic_cc__qpeercid_cid(nxt), cons(aseq, rseqs))
            )
        else:
            return cons(
                acr_quic_cc__make_qcids(
                    aseq,
                    rhi,
                    kept2,
                    acr_quic_cc__qcids_local(cs),
                    acr_quic_cc__qcids_local_max(cs),
                    acr_quic_cc__qcids_ep_reg(cs),
                    acr_quic_cc__qcids_ep_unreg(cs)
                ),
                cons(cur_dcid, rseqs)
            )

# Pop the next unused spare peer CID for active migration (RFC 9000 Section 9.5), returning
# (updated-cs . (old-active-seq . new-dcid)), or nil when no unused peer CID is available.
def acr_quic_cc__cids_pop_peer(cs: AcrQuicCc__QCids) -> tuple[AcrQuicCc__QCids, tuple[int, str]] | None:
    ps = acr_quic_cc__qcids_peer(cs)
    if (ps is None):
        return None
    else:
        nxt = head(ps)
        old_seq = acr_quic_cc__qcids_active_seq(cs)
        cs1 = acr_quic_cc__make_qcids(
            acr_quic_cc__qpeercid_seq(nxt),
            acr_quic_cc__qcids_retire_hi(cs),
            tail(ps),
            acr_quic_cc__qcids_local(cs),
            acr_quic_cc__qcids_local_max(cs),
            acr_quic_cc__qcids_ep_reg(cs),
            acr_quic_cc__qcids_ep_unreg(cs)
        )
        return cons(cs1, cons(old_seq, acr_quic_cc__qpeercid_cid(nxt)))

