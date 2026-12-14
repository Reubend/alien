// [Alien pure view (rust) | 25 fns, 0 structs | 0 effectful]
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }

pub mod acr_quic_sansio {
    // export: acr-quic-sansio-init-ctx, acr-quic-sansio-port, acr-quic-sansio-discard-hs-keys!, acr-quic-sansio-ku-retire-prev!, acr-quic-sansio-slots-live-p, acr-quic-sansio-epoch-keys-open, acr-quic-sansio-epoch-keys-live-p, acr-quic-sansio-epoch-seal-1rtt, acr-quic-sansio-epoch-open-1rtt, acr-quic-sansio-epoch-hp-mask, acr-quic-sansio-epoch-protect-1rtt-into, acr-quic-sansio-epoch-unprotect-1rtt-into, acr-quic-sansio-epoch-unprotect-1rtt-into!, acr-quic-sansio-epoch-keys-wipe!, acr-quic-sansio-build-server-flight, acr-quic-sansio-srv-seal-1rtt, acr-quic-sansio-srv-open-1rtt, acr-quic-sansio-srv-ku-advance!

    use result as res;

    use os_net_quic_access as qa;

    use os_net_quic_v1 as qv1;

    use acr_quic_sansio_core as core;

    /// Convert os_net_quic_v1 QuicCryptoCtx into core QsoCtx.
    // local
    fn to_core_ctx(cr: qv1::Quiccryptoctx) -> core::Qsoctx {
        core::make_qsoctx(
            qv1::quiccryptoctx_session_id(cr),
            qv1::quiccryptoctx_gen(cr),
            qv1::quiccryptoctx_suite_id(cr),
            qv1::quiccryptoctx_aead_limit(cr),
            qv1::quiccryptoctx_rx_ku_epoch(cr),
            qv1::quiccryptoctx_tx_ku_epoch(cr),
            qv1::quiccryptoctx_cur_rx_phase(cr),
            qv1::quiccryptoctx_cur_tx_phase(cr),
            qv1::quiccryptoctx_prev_key_live(cr),
            qv1::quiccryptoctx_scrubbed(cr),
            qv1::quiccryptoctx_opaque_handle(cr),
            qv1::quiccryptoctx_hs_state(cr)
        )
    }

    /// Convert core QsoCtx back into os_net_quic_v1 QuicCryptoCtx.
    // local
    fn from_core_ctx(cr: core::Qsoctx) -> qv1::Quiccryptoctx {
        qv1::make_quiccryptoctx(
            core::qsoctx_session_id(cr),
            core::qsoctx_gen(cr),
            core::qsoctx_suite_id(cr),
            core::qsoctx_aead_limit(cr),
            core::qsoctx_rx_ku_epoch(cr),
            core::qsoctx_tx_ku_epoch(cr),
            core::qsoctx_cur_rx_phase(cr),
            core::qsoctx_cur_tx_phase(cr),
            core::qsoctx_prev_key_live(cr),
            core::qsoctx_scrubbed(cr),
            core::qsoctx_opaque_handle(cr),
            core::qsoctx_hs_state(cr)
        )
    }

    /// Convert os_net_quic_v1 QuicTlsPolicy into core QsoPolicy.
    // local
    fn to_core_pol(pol: qv1::Quictlspolicy) -> core::Qsopolicy {
        core::make_qsopolicy(
            qv1::quictlspolicy_sni(pol),
            qv1::quictlspolicy_pins(pol),
            qv1::quictlspolicy_kex_policy(pol)
        )
    }

    /// Convert core QsoFacts into os_net_quic_v1 QuicTlsFacts.
    // local
    fn from_core_facts(f: core::Qsofacts) -> qv1::Quictlsfacts {
        qv1::make_quictlsfacts(
            core::qsofacts_tls_ver(f),
            core::qsofacts_chain_ok(f),
            core::qsofacts_san_ok(f),
            core::qsofacts_pin_ok(f),
            core::qsofacts_kex_hybrid(f),
            core::qsofacts_alpn(f),
            core::qsofacts_resumed(f),
            core::qsofacts_key_ok(f)
        )
    }

    /// Convert core QsoTlsStep into os_net_quic_v1 QuicTlsStep.
    // local
    fn from_core_step(st: core::Qsotlsstep) -> qv1::Quictlsstep {
        qv1::make_quictlsstep(
            core::qsotlsstep_tx_crypto_init(st),
            core::qsotlsstep_tx_crypto_hs(st),
            core::qsotlsstep_hs_keys_ready(st),
            core::qsotlsstep_app_keys_ready(st),
            core::qsotlsstep_verified_id_fin(st),
            core::qsotlsstep_alpn(st),
            core::qsotlsstep_tp_init_scid(st),
            core::qsotlsstep_tp_orig_dcid(st),
            core::qsotlsstep_tp_retry_scid(st),
            core::qsotlsstep_tp_max_data(st),
            core::qsotlsstep_tp_max_stream_data(st),
            core::qsotlsstep_tp_max_bidi(st),
            core::qsotlsstep_tp_max_uni(st),
            core::qsotlsstep_tp_reset_token(st),
            from_core_facts(core::qsotlsstep_facts(st))
        )
    }

    /// Convert core QsoCandToken into os_net_quic_v1 VerifiedCandToken.
    // local
    fn from_core_tok(tok: core::Qsocandtoken) -> qv1::Verifiedcandtoken {
        qv1::make_verifiedcandtoken(
            core::qsocandtoken_session_id(tok),
            core::qsocandtoken_gen(tok),
            core::qsocandtoken_prev_rx_epoch(tok),
            core::qsocandtoken_next_rx_epoch(tok),
            core::qsocandtoken_next_phase(tok),
            core::qsocandtoken_trigger_pn(tok),
            core::qsocandtoken_valid(tok)
        )
    }

    /// Map a core (Result (pair QsoCtx str) str) into (Result (pair QuicCryptoCtx str) str).
    // local
    fn map_ctx_bytes(r0: res::Result<(core::Qsoctx, String), String>) -> res::Result<(qv1::Quiccryptoctx, String), String> {
        let __xar_m = r0;
        if false {
            res::err(e)
        } else if false {
            res::ok(cons(from_core_ctx(head(pr)), tail(pr)))
        } else {
            None
        }
    }

    /// Initialize a SecretSlot-backed os_net_quic_v1 QuicCryptoCtx directly from (orig-dcid, client-scid, seed32).
    pub fn acr_quic_sansio_init_ctx(session_id: i64, gen: i64, orig_dcid: String, client_scid: String, seed32: String) -> res::Result<qv1::Quiccryptoctx, String> {
        let __xar_m = core::qso_init_ctx(session_id, gen, orig_dcid, client_scid, seed32);
        if false {
            res::err(e)
        } else if false {
            res::ok(from_core_ctx(cr))
        } else {
            None
        }
    }

    /// Explicitly discard retained Handshake keys on HANDSHAKE_DONE (clears hs-state == "").
    pub fn acr_quic_sansio_discard_hs_keys_bang(cr: qv1::Quiccryptoctx) -> qv1::Quiccryptoctx {
        from_core_ctx(core::qso_discard_hs_keys_bang(to_core_ctx(cr)))
    }

    /// Explicitly retire previous-epoch 1-RTT RX SecretSlot after 3-PTO window (restores hs-state == "").
    pub fn acr_quic_sansio_ku_retire_prev_bang(cr: qv1::Quiccryptoctx) -> qv1::Quiccryptoctx {
        from_core_ctx(core::qso_ku_retire_prev_bang(to_core_ctx(cr)))
    }

    /// True iff cr is unwiped and its SecretSlot opaque-handle is live.
    pub fn acr_quic_sansio_slots_live_p(cr: qv1::Quiccryptoctx) -> bool {
        core::qso_slots_live_p(to_core_ctx(cr))
    }

    /// Derive a persistent per-epoch Qso1RttKeys cache from an established os_net_quic_v1 QuicCryptoCtx.
    pub fn acr_quic_sansio_epoch_keys_open(cr: qv1::Quiccryptoctx) -> res::Result<core::Qso1rttkeys, String> {
        core::qso_epoch_keys_open(to_core_ctx(cr))
    }

    /// True iff every SecretSlot inside Qso1RttKeys k is live and unwiped.
    pub fn acr_quic_sansio_epoch_keys_live_p(k: core::Qso1rttkeys) -> bool {
        core::qso_epoch_keys_live_p(k)
    }

    /// Seal a 1-RTT QUIC packet using cached TX AES-128-GCM key slot.
    pub fn acr_quic_sansio_epoch_seal_1rtt(k: core::Qso1rttkeys, pn: i64, hdr: String, pt: String) -> res::Result<String, String> {
        core::qso_epoch_seal_1rtt(k, pn, hdr, pt)
    }

    /// Open a 1-RTT QUIC packet using cached RX AES-128-GCM key slot.
    pub fn acr_quic_sansio_epoch_open_1rtt(k: core::Qso1rttkeys, pn: i64, hdr: String, ct: String) -> res::Result<String, String> {
        core::qso_epoch_open_1rtt(k, pn, hdr, ct)
    }

    /// Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot.
    pub fn acr_quic_sansio_epoch_hp_mask(k: core::Qso1rttkeys, tx_p: bool, sample16: String) -> res::Result<String, String> {
        core::qso_epoch_hp_mask(k, tx_p, sample16)
    }

    /// Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB HP in place) using cached 44 B key bundle.
    // !unique: pkt: !u8-vec, -> !u8-vec
    pub fn acr_quic_sansio_epoch_protect_1rtt_into(pkt: Vec<u8>, k: core::Qso1rttkeys, pn: i64, pn_off: i64, pn_len: i64, pt: &[u8], pt_len: i64) -> Vec<u8> {
        core::qso_epoch_protect_1rtt_into(pkt, k, pn, pn_off, pn_len, pt, pt_len)
    }

    /// Zero-allocation 1-RTT packet unprotection (HP removal + PN recovery + AEAD open); nil on auth failure.
    // !unique: dst: !u8-vec
    pub fn acr_quic_sansio_epoch_unprotect_1rtt_into(dst: Vec<u8>, k: core::Qso1rttkeys, largest_pn: i64, pn_off: i64, pkt: &[u8], pkt_len: i64) -> Option<Vec<u8>> {
        core::qso_epoch_unprotect_1rtt_into(dst, k, largest_pn, pn_off, pkt, pkt_len)
    }

    /// Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure).
    // !unique: dst: !u8-vec, -> !u8-vec
    pub fn acr_quic_sansio_epoch_unprotect_1rtt_into_bang(dst: Vec<u8>, k: core::Qso1rttkeys, largest_pn: i64, pn_off: i64, pkt: &[u8], pkt_len: i64) -> Vec<u8> {
        core::qso_epoch_unprotect_1rtt_into_bang(dst, k, largest_pn, pn_off, pkt, pkt_len)
    }

    /// Deterministically wipe every SecretSlot in Qso1RttKeys k.
    pub fn acr_quic_sansio_epoch_keys_wipe_bang(k: core::Qso1rttkeys) -> core::Qso1rttkeys {
        core::qso_epoch_keys_wipe_bang(k)
    }

    /// Construct a pure (--caps none --strict-types) os_net_quic_v1/QuicCryptoPort backed by SecretSlot.
    /// Supports both pre-initialized contexts (acr-quic-sansio-init-ctx) and drop-in bootstrap from
    /// os_net_quic_host placeholder contexts (hs-state == "" on first Initial tls-step).
    pub fn acr_quic_sansio_port(orig_dcid: String, client_scid: String, eph_seed32: String) -> qv1::Quiccryptoport {
        let open_init_fn = (|cr: qv1::Quiccryptoctx, pn: i64, hdr: String, ct: String| -> res::Result<(qv1::Quiccryptoctx, String), String> {
            map_ctx_bytes(core::qso_open_initial(to_core_ctx(cr), pn, hdr, ct))
        });
        let seal_init_fn = (|cr: qv1::Quiccryptoctx, pn: i64, hdr: String, pt: String| -> res::Result<(qv1::Quiccryptoctx, String), String> {
            map_ctx_bytes(core::qso_seal_initial(to_core_ctx(cr), pn, hdr, pt))
        });
        let open_hs_fn = (|cr: qv1::Quiccryptoctx, pn: i64, hdr: String, ct: String| -> res::Result<(qv1::Quiccryptoctx, String), String> {
            map_ctx_bytes(core::qso_open_hs(to_core_ctx(cr), pn, hdr, ct))
        });
        let seal_hs_fn = (|cr: qv1::Quiccryptoctx, pn: i64, hdr: String, pt: String| -> res::Result<(qv1::Quiccryptoctx, String), String> {
            map_ctx_bytes(core::qso_seal_hs(to_core_ctx(cr), pn, hdr, pt))
        });
        let open_1rtt_cur_fn = (|cr: qv1::Quiccryptoctx, pn: i64, hdr: String, ct: String| -> res::Result<(qv1::Quiccryptoctx, String), String> {
            map_ctx_bytes(core::qso_open_1rtt_cur(to_core_ctx(cr), pn, hdr, ct))
        });
        let open_1rtt_prev_fn = (|cr: qv1::Quiccryptoctx, pn: i64, hdr: String, ct: String| -> res::Result<(qv1::Quiccryptoctx, String), String> {
            map_ctx_bytes(core::qso_open_1rtt_prev(to_core_ctx(cr), pn, hdr, ct))
        });
        let open_1rtt_cand_fn = (|cr: qv1::Quiccryptoctx, pn: i64, hdr: String, ct: String| -> res::Result<(String, qv1::Verifiedcandtoken), String> {
            let __xar_m = core::qso_open_1rtt_cand(to_core_ctx(cr), pn, hdr, ct);
            if false {
                res::err(e)
            } else if false {
                res::ok(cons(head(pr), from_core_tok(tail(pr))))
            } else {
                None
            }
        });
        let ku_commit_fn = (|cr: qv1::Quiccryptoctx, tok: qv1::Verifiedcandtoken| -> res::Result<qv1::Quiccryptoctx, String> {
            let __xar_m = core::qso_ku_commit_port_epoch_bang(
            to_core_ctx(cr),
            qv1::verifiedcandtoken_session_id(tok),
            qv1::verifiedcandtoken_gen(tok),
            qv1::verifiedcandtoken_prev_rx_epoch(tok),
            qv1::verifiedcandtoken_next_rx_epoch(tok),
            qv1::verifiedcandtoken_next_phase(tok),
            qv1::verifiedcandtoken_trigger_pn(tok),
            qv1::verifiedcandtoken_valid(tok)
        );
            if false {
                res::err(e)
            } else if false {
                res::ok(from_core_ctx(cr2))
            } else {
                None
            }
        });
        let ku_adv_tx_fn = (|cr: qv1::Quiccryptoctx| -> res::Result<qv1::Quiccryptoctx, String> {
            let __xar_m = core::qso_ku_advance_tx_port_bang(to_core_ctx(cr));
            if false {
                res::err(e)
            } else if false {
                res::ok(from_core_ctx(cr2))
            } else {
                None
            }
        });
        let seal_1rtt_fn = (|cr: qv1::Quiccryptoctx, pn: i64, hdr: String, pt: String| -> res::Result<(qv1::Quiccryptoctx, String), String> {
            map_ctx_bytes(core::qso_seal_1rtt(to_core_ctx(cr), pn, hdr, pt))
        });
        let retry_fn = (|od: String, rp: String| -> bool {
            core::qso_verify_retry_tag(od, rp)
        });
        let hp_fn = (|cr: qv1::Quiccryptoctx, sp: i64, s16: String| -> res::Result<String, String> {
            core::qso_hp_mask(to_core_ctx(cr), sp, s16)
        });
        let tls_fn = (|cr: qv1::Quiccryptoctx, sp: i64, in_c: String, pol: qv1::Quictlspolicy| -> res::Result<(qv1::Quiccryptoctx, qv1::Quictlsstep), String> {
            let q_in = to_core_ctx(cr);
            let is_placeholder = (
                (!al_truthy(&(qv1::quiccryptoctx_scrubbed(cr)))) &&
                (
                    (qv1::quiccryptoctx_hs_state(cr).len() == 0) &&
                    (
                        (!al_truthy(&(core::qso_slots_live_p(q_in)))) &&
                        (
                            (qv1::quiccryptoctx_rx_ku_epoch(cr) == 0) &&
                            (
                                (qv1::quiccryptoctx_tx_ku_epoch(cr) == 0) &&
                                ((sp == qa::quic_space_initial()) && (in_c.len() == 0))
                            )
                        )
                    )
                )
            );
            let c_init_r = if al_truthy(&(is_placeholder)) {
                core::qso_init_ctx(
                    qv1::quiccryptoctx_session_id(cr),
                    qv1::quiccryptoctx_gen(cr),
                    orig_dcid,
                    client_scid,
                    eph_seed32
                )
            } else {
                res::ok(q_in)
            };
            let __xar_m = c_init_r;
            if false {
                res::err(e)
            } else if false {
                let __xar_m_2 = core::qso_tls_step(q0, sp, in_c, to_core_pol(pol), eph_seed32);
                if false {
                    res::err(e)
                } else if false {
                    res::ok(cons(from_core_ctx(head(pr)), from_core_step(tail(pr))))
                } else {
                    None
                }
            } else {
                None
            }
        });
        let rekey_fn = (|cr: qv1::Quiccryptoctx, rscid: String| -> res::Result<qv1::Quiccryptoctx, String> {
            let __xar_m = core::qso_rekey_initial_bang(to_core_ctx(cr), rscid);
            if false {
                res::err(e)
            } else if false {
                res::ok(from_core_ctx(cr2))
            } else {
                None
            }
        });
        let scrub_fn = (|cr: qv1::Quiccryptoctx| -> qv1::Quiccryptoctx {
            from_core_ctx(core::qso_scrub_keys_bang(to_core_ctx(cr)))
        });
        qv1::make_quiccryptoport(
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
    }

    /// Build a deterministic RFC 9001 server flight bundle for zero-I/O loopback and boot self-tests.
    pub fn acr_quic_sansio_build_server_flight(client_ch: String, sni: String, orig_dcid: String, srv_scid: String, retry_scid: String, reset_tok16: String, srv_seed32: String) -> res::Result<core::Qsosrvflight, String> {
        core::qso_build_server_flight(
            client_ch,
            sni,
            orig_dcid,
            srv_scid,
            retry_scid,
            reset_tok16,
            srv_seed32
        )
    }

    /// Seal a server-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight.
    pub fn acr_quic_sansio_srv_seal_1rtt(srv_app_sl: i64, pn: i64, hdr: String, pt: String) -> Option<String> {
        core::qso_srv_seal_1rtt(srv_app_sl, pn, hdr, pt)
    }

    /// Open a client-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight.
    pub fn acr_quic_sansio_srv_open_1rtt(srv_app_sl: i64, pn: i64, hdr: String, ct: String) -> Option<String> {
        core::qso_srv_open_1rtt(srv_app_sl, pn, hdr, ct)
    }

    /// Advance server 96 B SecretSlot across one RFC 9001 Section 6 Key Update generation, wiping the old slot.
    pub fn acr_quic_sansio_srv_ku_advance_bang(srv_app_sl: i64, adv_tx: bool, adv_rx: bool) -> i64 {
        core::qso_srv_ku_advance_bang(srv_app_sl, adv_tx, adv_rx)
    }

}

