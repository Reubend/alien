# [Alien pure view (python) | 25 fns, 0 structs | 0 effectful]
from __future__ import annotations
from collections.abc import Sequence
# Alien semantics helpers used below
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))

# module acr_quic_sansio

# export: acr-quic-sansio-init-ctx, acr-quic-sansio-port, acr-quic-sansio-discard-hs-keys!, acr-quic-sansio-ku-retire-prev!, acr-quic-sansio-slots-live-p, acr-quic-sansio-epoch-keys-open, acr-quic-sansio-epoch-keys-live-p, acr-quic-sansio-epoch-seal-1rtt, acr-quic-sansio-epoch-open-1rtt, acr-quic-sansio-epoch-hp-mask, acr-quic-sansio-epoch-protect-1rtt-into, acr-quic-sansio-epoch-unprotect-1rtt-into, acr-quic-sansio-epoch-unprotect-1rtt-into!, acr-quic-sansio-epoch-keys-wipe!, acr-quic-sansio-build-server-flight, acr-quic-sansio-srv-seal-1rtt, acr-quic-sansio-srv-open-1rtt, acr-quic-sansio-srv-ku-advance!

import result as res

import os_net_quic_access as qa

import os_net_quic_v1 as qv1

import acr_quic_sansio_core as core

# Convert os_net_quic_v1 QuicCryptoCtx into core QsoCtx.
# local
def acr_quic_sansio__to_core_ctx(cr: qv1.Quiccryptoctx) -> core.Qsoctx:
    return core.make_qsoctx(
        qv1.quiccryptoctx_session_id(cr),
        qv1.quiccryptoctx_gen(cr),
        qv1.quiccryptoctx_suite_id(cr),
        qv1.quiccryptoctx_aead_limit(cr),
        qv1.quiccryptoctx_rx_ku_epoch(cr),
        qv1.quiccryptoctx_tx_ku_epoch(cr),
        qv1.quiccryptoctx_cur_rx_phase(cr),
        qv1.quiccryptoctx_cur_tx_phase(cr),
        qv1.quiccryptoctx_prev_key_live(cr),
        qv1.quiccryptoctx_scrubbed(cr),
        qv1.quiccryptoctx_opaque_handle(cr),
        qv1.quiccryptoctx_hs_state(cr)
    )

# Convert core QsoCtx back into os_net_quic_v1 QuicCryptoCtx.
# local
def acr_quic_sansio__from_core_ctx(cr: core.Qsoctx) -> qv1.Quiccryptoctx:
    return qv1.make_quiccryptoctx(
        core.qsoctx_session_id(cr),
        core.qsoctx_gen(cr),
        core.qsoctx_suite_id(cr),
        core.qsoctx_aead_limit(cr),
        core.qsoctx_rx_ku_epoch(cr),
        core.qsoctx_tx_ku_epoch(cr),
        core.qsoctx_cur_rx_phase(cr),
        core.qsoctx_cur_tx_phase(cr),
        core.qsoctx_prev_key_live(cr),
        core.qsoctx_scrubbed(cr),
        core.qsoctx_opaque_handle(cr),
        core.qsoctx_hs_state(cr)
    )

# Convert os_net_quic_v1 QuicTlsPolicy into core QsoPolicy.
# local
def acr_quic_sansio__to_core_pol(pol: qv1.Quictlspolicy) -> core.Qsopolicy:
    return core.make_qsopolicy(
        qv1.quictlspolicy_sni(pol),
        qv1.quictlspolicy_pins(pol),
        qv1.quictlspolicy_kex_policy(pol)
    )

# Convert core QsoFacts into os_net_quic_v1 QuicTlsFacts.
# local
def acr_quic_sansio__from_core_facts(f: core.Qsofacts) -> qv1.Quictlsfacts:
    return qv1.make_quictlsfacts(
        core.qsofacts_tls_ver(f),
        core.qsofacts_chain_ok(f),
        core.qsofacts_san_ok(f),
        core.qsofacts_pin_ok(f),
        core.qsofacts_kex_hybrid(f),
        core.qsofacts_alpn(f),
        core.qsofacts_resumed(f),
        core.qsofacts_key_ok(f)
    )

# Convert core QsoTlsStep into os_net_quic_v1 QuicTlsStep.
# local
def acr_quic_sansio__from_core_step(st: core.Qsotlsstep) -> qv1.Quictlsstep:
    return qv1.make_quictlsstep(
        core.qsotlsstep_tx_crypto_init(st),
        core.qsotlsstep_tx_crypto_hs(st),
        core.qsotlsstep_hs_keys_ready(st),
        core.qsotlsstep_app_keys_ready(st),
        core.qsotlsstep_verified_id_fin(st),
        core.qsotlsstep_alpn(st),
        core.qsotlsstep_tp_init_scid(st),
        core.qsotlsstep_tp_orig_dcid(st),
        core.qsotlsstep_tp_retry_scid(st),
        core.qsotlsstep_tp_max_data(st),
        core.qsotlsstep_tp_max_stream_data(st),
        core.qsotlsstep_tp_max_bidi(st),
        core.qsotlsstep_tp_max_uni(st),
        core.qsotlsstep_tp_reset_token(st),
        acr_quic_sansio__from_core_facts(core.qsotlsstep_facts(st))
    )

# Convert core QsoCandToken into os_net_quic_v1 VerifiedCandToken.
# local
def acr_quic_sansio__from_core_tok(tok: core.Qsocandtoken) -> qv1.Verifiedcandtoken:
    return qv1.make_verifiedcandtoken(
        core.qsocandtoken_session_id(tok),
        core.qsocandtoken_gen(tok),
        core.qsocandtoken_prev_rx_epoch(tok),
        core.qsocandtoken_next_rx_epoch(tok),
        core.qsocandtoken_next_phase(tok),
        core.qsocandtoken_trigger_pn(tok),
        core.qsocandtoken_valid(tok)
    )

# Map a core (Result (pair QsoCtx str) str) into (Result (pair QuicCryptoCtx str) str).
# local
def acr_quic_sansio__map_ctx_bytes(r0: res.Result[tuple[core.Qsoctx, str], str]) -> res.Result[tuple[qv1.Quiccryptoctx, str], str]:
    __xar_m = r0
    if False:
        return res.err(e)
    elif False:
        return res.ok(cons(acr_quic_sansio__from_core_ctx(head(pr)), tail(pr)))
    else:
        return None

# Initialize a SecretSlot-backed os_net_quic_v1 QuicCryptoCtx directly from (orig-dcid, client-scid, seed32).
def acr_quic_sansio__acr_quic_sansio_init_ctx(session_id: int, gen: int, orig_dcid: str, client_scid: str, seed32: str) -> res.Result[qv1.Quiccryptoctx, str]:
    __xar_m = core.qso_init_ctx(session_id, gen, orig_dcid, client_scid, seed32)
    if False:
        return res.err(e)
    elif False:
        return res.ok(acr_quic_sansio__from_core_ctx(cr))
    else:
        return None

# Explicitly discard retained Handshake keys on HANDSHAKE_DONE (clears hs-state == "").
def acr_quic_sansio__acr_quic_sansio_discard_hs_keys_bang(cr: qv1.Quiccryptoctx) -> qv1.Quiccryptoctx:
    return acr_quic_sansio__from_core_ctx(core.qso_discard_hs_keys_bang(acr_quic_sansio__to_core_ctx(cr)))

# Explicitly retire previous-epoch 1-RTT RX SecretSlot after 3-PTO window (restores hs-state == "").
def acr_quic_sansio__acr_quic_sansio_ku_retire_prev_bang(cr: qv1.Quiccryptoctx) -> qv1.Quiccryptoctx:
    return acr_quic_sansio__from_core_ctx(core.qso_ku_retire_prev_bang(acr_quic_sansio__to_core_ctx(cr)))

# True iff cr is unwiped and its SecretSlot opaque-handle is live.
def acr_quic_sansio__acr_quic_sansio_slots_live_p(cr: qv1.Quiccryptoctx) -> bool:
    return core.qso_slots_live_p(acr_quic_sansio__to_core_ctx(cr))

# Derive a persistent per-epoch Qso1RttKeys cache from an established os_net_quic_v1 QuicCryptoCtx.
def acr_quic_sansio__acr_quic_sansio_epoch_keys_open(cr: qv1.Quiccryptoctx) -> res.Result[core.Qso1rttkeys, str]:
    return core.qso_epoch_keys_open(acr_quic_sansio__to_core_ctx(cr))

# True iff every SecretSlot inside Qso1RttKeys k is live and unwiped.
def acr_quic_sansio__acr_quic_sansio_epoch_keys_live_p(k: core.Qso1rttkeys) -> bool:
    return core.qso_epoch_keys_live_p(k)

# Seal a 1-RTT QUIC packet using cached TX AES-128-GCM key slot.
def acr_quic_sansio__acr_quic_sansio_epoch_seal_1rtt(k: core.Qso1rttkeys, pn: int, hdr: str, pt: str) -> res.Result[str, str]:
    return core.qso_epoch_seal_1rtt(k, pn, hdr, pt)

# Open a 1-RTT QUIC packet using cached RX AES-128-GCM key slot.
def acr_quic_sansio__acr_quic_sansio_epoch_open_1rtt(k: core.Qso1rttkeys, pn: int, hdr: str, ct: str) -> res.Result[str, str]:
    return core.qso_epoch_open_1rtt(k, pn, hdr, ct)

# Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot.
def acr_quic_sansio__acr_quic_sansio_epoch_hp_mask(k: core.Qso1rttkeys, tx_p: bool, sample16: str) -> res.Result[str, str]:
    return core.qso_epoch_hp_mask(k, tx_p, sample16)

# Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB HP in place) using cached 44 B key bundle.
# !unique: pkt: !u8-vec, -> !u8-vec
def acr_quic_sansio__acr_quic_sansio_epoch_protect_1rtt_into(pkt: list[int], k: core.Qso1rttkeys, pn: int, pn_off: int, pn_len: int, pt: Sequence[int], pt_len: int) -> list[int]:
    return core.qso_epoch_protect_1rtt_into(pkt, k, pn, pn_off, pn_len, pt, pt_len)

# Zero-allocation 1-RTT packet unprotection (HP removal + PN recovery + AEAD open); nil on auth failure.
# !unique: dst: !u8-vec
def acr_quic_sansio__acr_quic_sansio_epoch_unprotect_1rtt_into(dst: list[int], k: core.Qso1rttkeys, largest_pn: int, pn_off: int, pkt: Sequence[int], pkt_len: int) -> list[int] | None:
    return core.qso_epoch_unprotect_1rtt_into(dst, k, largest_pn, pn_off, pkt, pkt_len)

# Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure).
# !unique: dst: !u8-vec, -> !u8-vec
def acr_quic_sansio__acr_quic_sansio_epoch_unprotect_1rtt_into_bang(dst: list[int], k: core.Qso1rttkeys, largest_pn: int, pn_off: int, pkt: Sequence[int], pkt_len: int) -> list[int]:
    return core.qso_epoch_unprotect_1rtt_into_bang(dst, k, largest_pn, pn_off, pkt, pkt_len)

# Deterministically wipe every SecretSlot in Qso1RttKeys k.
def acr_quic_sansio__acr_quic_sansio_epoch_keys_wipe_bang(k: core.Qso1rttkeys) -> core.Qso1rttkeys:
    return core.qso_epoch_keys_wipe_bang(k)

# Construct a pure (--caps none --strict-types) os_net_quic_v1/QuicCryptoPort backed by SecretSlot.
# Supports both pre-initialized contexts (acr-quic-sansio-init-ctx) and drop-in bootstrap from
# os_net_quic_host placeholder contexts (hs-state == "" on first Initial tls-step).
def acr_quic_sansio__acr_quic_sansio_port(orig_dcid: str, client_scid: str, eph_seed32: str) -> qv1.Quiccryptoport:
    open_init_fn = (lambda cr, pn, hdr, ct: acr_quic_sansio__map_ctx_bytes(core.qso_open_initial(acr_quic_sansio__to_core_ctx(cr), pn, hdr, ct)))
    seal_init_fn = (lambda cr, pn, hdr, pt: acr_quic_sansio__map_ctx_bytes(core.qso_seal_initial(acr_quic_sansio__to_core_ctx(cr), pn, hdr, pt)))
    open_hs_fn = (lambda cr, pn, hdr, ct: acr_quic_sansio__map_ctx_bytes(core.qso_open_hs(acr_quic_sansio__to_core_ctx(cr), pn, hdr, ct)))
    seal_hs_fn = (lambda cr, pn, hdr, pt: acr_quic_sansio__map_ctx_bytes(core.qso_seal_hs(acr_quic_sansio__to_core_ctx(cr), pn, hdr, pt)))
    open_1rtt_cur_fn = (lambda cr, pn, hdr, ct: acr_quic_sansio__map_ctx_bytes(core.qso_open_1rtt_cur(acr_quic_sansio__to_core_ctx(cr), pn, hdr, ct)))
    open_1rtt_prev_fn = (lambda cr, pn, hdr, ct: acr_quic_sansio__map_ctx_bytes(core.qso_open_1rtt_prev(acr_quic_sansio__to_core_ctx(cr), pn, hdr, ct)))
    open_1rtt_cand_fn = (lambda cr, pn, hdr, ct: (lambda __xar_m: (
        res.err(e)
        if False
        else (res.ok(cons(head(pr), acr_quic_sansio__from_core_tok(tail(pr)))) if False else None)
    ))(core.qso_open_1rtt_cand(acr_quic_sansio__to_core_ctx(cr), pn, hdr, ct)))
    ku_commit_fn = (lambda cr, tok: (lambda __xar_m: (res.err(e) if False else (res.ok(acr_quic_sansio__from_core_ctx(cr2)) if False else None)))(core.qso_ku_commit_port_epoch_bang(
        acr_quic_sansio__to_core_ctx(cr),
        qv1.verifiedcandtoken_session_id(tok),
        qv1.verifiedcandtoken_gen(tok),
        qv1.verifiedcandtoken_prev_rx_epoch(tok),
        qv1.verifiedcandtoken_next_rx_epoch(tok),
        qv1.verifiedcandtoken_next_phase(tok),
        qv1.verifiedcandtoken_trigger_pn(tok),
        qv1.verifiedcandtoken_valid(tok)
    )))
    ku_adv_tx_fn = (lambda cr: (lambda __xar_m: (res.err(e) if False else (res.ok(acr_quic_sansio__from_core_ctx(cr2)) if False else None)))(core.qso_ku_advance_tx_port_bang(acr_quic_sansio__to_core_ctx(cr))))
    seal_1rtt_fn = (lambda cr, pn, hdr, pt: acr_quic_sansio__map_ctx_bytes(core.qso_seal_1rtt(acr_quic_sansio__to_core_ctx(cr), pn, hdr, pt)))
    retry_fn = (lambda od, rp: core.qso_verify_retry_tag(od, rp))
    hp_fn = (lambda cr, sp, s16: core.qso_hp_mask(acr_quic_sansio__to_core_ctx(cr), sp, s16))
    tls_fn = (lambda cr, sp, in_c, pol: (
        lambda q_in:
            (
                lambda is_placeholder:
                    (
                        lambda c_init_r:
                            (lambda __xar_m: (
                                res.err(e)
                                if False
                                else (
                                    (lambda __xar_m_2: (
                                        res.err(e)
                                        if False
                                        else (
                                            res.ok(cons(acr_quic_sansio__from_core_ctx(head(pr)), acr_quic_sansio__from_core_step(tail(pr))))
                                            if False
                                            else None
                                        )
                                    ))(core.qso_tls_step(q0, sp, in_c, acr_quic_sansio__to_core_pol(pol), eph_seed32))
                                    if False
                                    else None
                                )
                            ))(c_init_r)
                    )((
                            core.qso_init_ctx(
                                qv1.quiccryptoctx_session_id(cr),
                                qv1.quiccryptoctx_gen(cr),
                                orig_dcid,
                                client_scid,
                                eph_seed32
                            )
                            if al_truthy(is_placeholder)
                            else res.ok(q_in)
                        ))
            )((
                    al_bool((not al_truthy(qv1.quiccryptoctx_scrubbed(cr)))) and
                    (
                        al_bool(al_num_eq(al_len(qv1.quiccryptoctx_hs_state(cr)), 0)) and
                        (
                            al_bool((not al_truthy(core.qso_slots_live_p(q_in)))) and
                            (
                                al_bool(al_num_eq(qv1.quiccryptoctx_rx_ku_epoch(cr), 0)) and
                                (
                                    al_bool(al_num_eq(qv1.quiccryptoctx_tx_ku_epoch(cr), 0)) and
                                    (al_bool(al_num_eq(sp, qa.quic_space_initial())) and al_bool(al_num_eq(al_len(in_c), 0)))
                                )
                            )
                        )
                    )
                ))
    )(acr_quic_sansio__to_core_ctx(cr)))
    rekey_fn = (lambda cr, rscid: (lambda __xar_m: (res.err(e) if False else (res.ok(acr_quic_sansio__from_core_ctx(cr2)) if False else None)))(core.qso_rekey_initial_bang(acr_quic_sansio__to_core_ctx(cr), rscid)))
    scrub_fn = (lambda cr: acr_quic_sansio__from_core_ctx(core.qso_scrub_keys_bang(acr_quic_sansio__to_core_ctx(cr))))
    return qv1.make_quiccryptoport(
        open_init_fn,
        seal_init_fn,
        open_hs_fn,
        seal_hs_fn,
        open_1rtt_cur_fn,
        open_1rtt_prev_fn,
        open_1rtt_cand_fn,
        ku_commit_fn,
        ku_adv_tx_fn,
        seal_1rtt_fn,
        retry_fn,
        hp_fn,
        tls_fn,
        rekey_fn,
        scrub_fn
    )

# Build a deterministic RFC 9001 server flight bundle for zero-I/O loopback and boot self-tests.
def acr_quic_sansio__acr_quic_sansio_build_server_flight(client_ch: str, sni: str, orig_dcid: str, srv_scid: str, retry_scid: str, reset_tok16: str, srv_seed32: str) -> res.Result[core.Qsosrvflight, str]:
    return core.qso_build_server_flight(
        client_ch,
        sni,
        orig_dcid,
        srv_scid,
        retry_scid,
        reset_tok16,
        srv_seed32
    )

# Seal a server-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight.
def acr_quic_sansio__acr_quic_sansio_srv_seal_1rtt(srv_app_sl: int, pn: int, hdr: str, pt: str) -> str | None:
    return core.qso_srv_seal_1rtt(srv_app_sl, pn, hdr, pt)

# Open a client-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight.
def acr_quic_sansio__acr_quic_sansio_srv_open_1rtt(srv_app_sl: int, pn: int, hdr: str, ct: str) -> str | None:
    return core.qso_srv_open_1rtt(srv_app_sl, pn, hdr, ct)

# Advance server 96 B SecretSlot across one RFC 9001 Section 6 Key Update generation, wiping the old slot.
def acr_quic_sansio__acr_quic_sansio_srv_ku_advance_bang(srv_app_sl: int, adv_tx: bool, adv_rx: bool) -> int:
    return core.qso_srv_ku_advance_bang(srv_app_sl, adv_tx, adv_rx)

