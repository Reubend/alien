% [Alien pure view (erlang) | 103 fns, 8 structs | 0 effectful]
-module(acr_quic_sansio_core).
-export([qso_suite_gcm128/0, qso_aead_limit_gcm/0, qso_space_initial/0, qso_space_handshake/0, qso_space_1rtt/0, qso_epoch_keys_open/1, qso_epoch_keys_live_p/1, qso_epoch_seal_1rtt/4, qso_epoch_open_1rtt/4, qso_epoch_seal_1rtt_into/6, qso_epoch_open_1rtt_into/6, qso_epoch_open_1rtt_into_bang/6, qso_epoch_hp_mask/3, qso_epoch_hp_mask_bang/3, qso_epoch_protect_1rtt_into/7, qso_epoch_unprotect_1rtt_into/6, qso_epoch_unprotect_1rtt_into_bang/6, qso_epoch_keys_wipe_bang/1, qso_init_ctx/5, qso_rekey_initial_bang/2, qso_discard_hs_keys_bang/1, qso_ku_retire_prev_bang/1, qso_scrub_keys_bang/1, qso_slots_live_p/1, qso_compute_retry_tag/2, qso_verify_retry_tag/2, qso_seal_initial/4, qso_open_initial/4, qso_seal_hs/4, qso_open_hs/4, qso_seal_1rtt/4, qso_open_1rtt_cur/4, qso_open_1rtt_prev/4, qso_open_1rtt_cand/4, qso_ku_commit_rx_and_respond_tx_bang/2, qso_ku_commit_port_epoch_bang/8, qso_ku_advance_tx_port_bang/1, qso_ku_advance_tx_bang/1, qso_hp_mask/3, qso_decode_transport_params/1, qso_tls_step/5, qso_build_server_flight/7, qso_srv_seal_1rtt/4, qso_srv_open_1rtt/4, qso_srv_ku_advance_bang/3]).

%% Per-connection TLS policy passed into qso-tls-step.
-record(qsopolicy, {sni, pins, kex_policy}).

%% Verified TLS 1.3 handshake facts returned on handshake completion.
-record(qsofacts, {tls_ver, chain_ok, san_ok, pin_ok, kex_hybrid, alpn, resumed, key_ok}).

%% Output of one pure TLS-over-QUIC handshake step including RFC 9000 Section 7.3 CID params.
-record(qsotlsstep, {tx_crypto_init, tx_crypto_hs, hs_keys_ready, app_keys_ready, verified_id_fin, alpn, tp_init_scid, tp_orig_dcid, tp_retry_scid, tp_max_data, tp_max_stream_data, tp_max_bidi, tp_max_uni, tp_reset_token, facts}).

%% Pure sans-I/O QUIC crypto context; post-handshake opaque-handle holds ONE 128-byte SecretSlot
%% (cur_tx_sec[32] || cur_rx_sec[32] || prev_rx_sec[32] || tx_hp[16] || rx_hp[16]) and hs-state == "".
-record(qsoctx, {session_id, gen, suite_id, aead_limit, rx_ku_epoch, tx_ku_epoch, cur_rx_phase, cur_tx_phase, prev_key_live, scrubbed, opaque_handle, hs_state}).

%% Authenticated candidate KeyUpdate token minted ONLY on successful qso-open-1rtt-cand AEAD open.
-record(qsocandtoken, {session_id, gen, prev_rx_epoch, next_rx_epoch, next_phase, trigger_pn, valid}).

%% Deterministic RFC 9001 server flight bundle for self-tests and loopback interop.
-record(qsosrvflight, {sh, hs_flight, init_slot, hs_slot, app_slot, leaf_pin, leaf_ed_pub}).

%% Cached per-epoch 1-RTT SecretSlot key set (persistent TX/RX AES-128-GCM key slots, pre-decoded IVs, HP slots,
%% and packed 44-byte `key(16) || iv(12) || hp(16)` bundles for single-call zero-allocation 1-RTT packet protection).
-record(qso1rttkeys, {tx_epoch, rx_epoch, tx_key_sl, tx_iv, tx_w0, tx_w1, tx_w2, rx_key_sl, rx_iv, rx_w0, rx_w1, rx_w2, tx_hp_sl, rx_hp_sl, tx_quic_sl, rx_quic_sl, wiped}).

%% Decoded non-secret handshake state (ALL secret keys live exclusively in SecretSlot handles;
%% wrapped-fkc is AEAD-sealed under wrap-sl so zero plaintext secrets reside in hs-state).
-record(hsstate, {stage, init_sl, hs_sl, wrap_sl, hs_sec_sl, client_scid, orig_dcid, transcript, hs_buf, wrapped_fkc}).

% module acr_quic_sansio_core

%% TLS_AES_128_GCM_SHA256 (0x1301).
% -spec qso_suite_gcm128() -> integer().
qso_suite_gcm128() ->
    4865.

%% RFC 9001 Section 6.6 AEAD confidentiality packet limit for AES-GCM (2^23).
% -spec qso_aead_limit_gcm() -> integer().
qso_aead_limit_gcm() ->
    8388608.

%% Packet number spaces matching os_net_quic_access.
% -spec qso_space_initial() -> integer().
qso_space_initial() ->
    0.

%% Handshake packet number space.
% -spec qso_space_handshake() -> integer().
qso_space_handshake() ->
    1.

%% 1-RTT application packet number space.
% -spec qso_space_1rtt() -> integer().
qso_space_1rtt() ->
    2.

%% Hard DoS limits for sans-I/O QUIC handshake buffering.
% local
% -spec max_hs_buf() -> integer().
max_hs_buf() ->
    16384.

% local
% -spec max_transcript() -> integer().
max_transcript() ->
    24576.

make_qsopolicy(Sni, Pins, KexPolicy) -> #qsopolicy{sni = Sni, pins = Pins, kex_policy = KexPolicy}.
qsopolicy_p(X) -> is_record(X, qsopolicy).
qsopolicy_sni(#qsopolicy{sni = Val}) -> Val.
qsopolicy_with_sni(Rec, Val) -> Rec#qsopolicy{sni = Val}.
qsopolicy_pins(#qsopolicy{pins = Val}) -> Val.
qsopolicy_with_pins(Rec, Val) -> Rec#qsopolicy{pins = Val}.
qsopolicy_kex_policy(#qsopolicy{kex_policy = Val}) -> Val.
qsopolicy_with_kex_policy(Rec, Val) -> Rec#qsopolicy{kex_policy = Val}.

make_qsofacts(TlsVer, ChainOk, SanOk, PinOk, KexHybrid, Alpn, Resumed, KeyOk) -> #qsofacts{tls_ver = TlsVer, chain_ok = ChainOk, san_ok = SanOk, pin_ok = PinOk, kex_hybrid = KexHybrid, alpn = Alpn, resumed = Resumed, key_ok = KeyOk}.
qsofacts_p(X) -> is_record(X, qsofacts).
qsofacts_tls_ver(#qsofacts{tls_ver = Val}) -> Val.
qsofacts_with_tls_ver(Rec, Val) -> Rec#qsofacts{tls_ver = Val}.
qsofacts_chain_ok(#qsofacts{chain_ok = Val}) -> Val.
qsofacts_with_chain_ok(Rec, Val) -> Rec#qsofacts{chain_ok = Val}.
qsofacts_san_ok(#qsofacts{san_ok = Val}) -> Val.
qsofacts_with_san_ok(Rec, Val) -> Rec#qsofacts{san_ok = Val}.
qsofacts_pin_ok(#qsofacts{pin_ok = Val}) -> Val.
qsofacts_with_pin_ok(Rec, Val) -> Rec#qsofacts{pin_ok = Val}.
qsofacts_kex_hybrid(#qsofacts{kex_hybrid = Val}) -> Val.
qsofacts_with_kex_hybrid(Rec, Val) -> Rec#qsofacts{kex_hybrid = Val}.
qsofacts_alpn(#qsofacts{alpn = Val}) -> Val.
qsofacts_with_alpn(Rec, Val) -> Rec#qsofacts{alpn = Val}.
qsofacts_resumed(#qsofacts{resumed = Val}) -> Val.
qsofacts_with_resumed(Rec, Val) -> Rec#qsofacts{resumed = Val}.
qsofacts_key_ok(#qsofacts{key_ok = Val}) -> Val.
qsofacts_with_key_ok(Rec, Val) -> Rec#qsofacts{key_ok = Val}.

make_qsotlsstep(TxCryptoInit, TxCryptoHs, HsKeysReady, AppKeysReady, VerifiedIdFin, Alpn, TpInitScid, TpOrigDcid, TpRetryScid, TpMaxData, TpMaxStreamData, TpMaxBidi, TpMaxUni, TpResetToken, Facts) -> #qsotlsstep{tx_crypto_init = TxCryptoInit, tx_crypto_hs = TxCryptoHs, hs_keys_ready = HsKeysReady, app_keys_ready = AppKeysReady, verified_id_fin = VerifiedIdFin, alpn = Alpn, tp_init_scid = TpInitScid, tp_orig_dcid = TpOrigDcid, tp_retry_scid = TpRetryScid, tp_max_data = TpMaxData, tp_max_stream_data = TpMaxStreamData, tp_max_bidi = TpMaxBidi, tp_max_uni = TpMaxUni, tp_reset_token = TpResetToken, facts = Facts}.
qsotlsstep_p(X) -> is_record(X, qsotlsstep).
qsotlsstep_tx_crypto_init(#qsotlsstep{tx_crypto_init = Val}) -> Val.
qsotlsstep_with_tx_crypto_init(Rec, Val) -> Rec#qsotlsstep{tx_crypto_init = Val}.
qsotlsstep_tx_crypto_hs(#qsotlsstep{tx_crypto_hs = Val}) -> Val.
qsotlsstep_with_tx_crypto_hs(Rec, Val) -> Rec#qsotlsstep{tx_crypto_hs = Val}.
qsotlsstep_hs_keys_ready(#qsotlsstep{hs_keys_ready = Val}) -> Val.
qsotlsstep_with_hs_keys_ready(Rec, Val) -> Rec#qsotlsstep{hs_keys_ready = Val}.
qsotlsstep_app_keys_ready(#qsotlsstep{app_keys_ready = Val}) -> Val.
qsotlsstep_with_app_keys_ready(Rec, Val) -> Rec#qsotlsstep{app_keys_ready = Val}.
qsotlsstep_verified_id_fin(#qsotlsstep{verified_id_fin = Val}) -> Val.
qsotlsstep_with_verified_id_fin(Rec, Val) -> Rec#qsotlsstep{verified_id_fin = Val}.
qsotlsstep_alpn(#qsotlsstep{alpn = Val}) -> Val.
qsotlsstep_with_alpn(Rec, Val) -> Rec#qsotlsstep{alpn = Val}.
qsotlsstep_tp_init_scid(#qsotlsstep{tp_init_scid = Val}) -> Val.
qsotlsstep_with_tp_init_scid(Rec, Val) -> Rec#qsotlsstep{tp_init_scid = Val}.
qsotlsstep_tp_orig_dcid(#qsotlsstep{tp_orig_dcid = Val}) -> Val.
qsotlsstep_with_tp_orig_dcid(Rec, Val) -> Rec#qsotlsstep{tp_orig_dcid = Val}.
qsotlsstep_tp_retry_scid(#qsotlsstep{tp_retry_scid = Val}) -> Val.
qsotlsstep_with_tp_retry_scid(Rec, Val) -> Rec#qsotlsstep{tp_retry_scid = Val}.
qsotlsstep_tp_max_data(#qsotlsstep{tp_max_data = Val}) -> Val.
qsotlsstep_with_tp_max_data(Rec, Val) -> Rec#qsotlsstep{tp_max_data = Val}.
qsotlsstep_tp_max_stream_data(#qsotlsstep{tp_max_stream_data = Val}) -> Val.
qsotlsstep_with_tp_max_stream_data(Rec, Val) -> Rec#qsotlsstep{tp_max_stream_data = Val}.
qsotlsstep_tp_max_bidi(#qsotlsstep{tp_max_bidi = Val}) -> Val.
qsotlsstep_with_tp_max_bidi(Rec, Val) -> Rec#qsotlsstep{tp_max_bidi = Val}.
qsotlsstep_tp_max_uni(#qsotlsstep{tp_max_uni = Val}) -> Val.
qsotlsstep_with_tp_max_uni(Rec, Val) -> Rec#qsotlsstep{tp_max_uni = Val}.
qsotlsstep_tp_reset_token(#qsotlsstep{tp_reset_token = Val}) -> Val.
qsotlsstep_with_tp_reset_token(Rec, Val) -> Rec#qsotlsstep{tp_reset_token = Val}.
qsotlsstep_facts(#qsotlsstep{facts = Val}) -> Val.
qsotlsstep_with_facts(Rec, Val) -> Rec#qsotlsstep{facts = Val}.

make_qsoctx(SessionId, Gen, SuiteId, AeadLimit, RxKuEpoch, TxKuEpoch, CurRxPhase, CurTxPhase, PrevKeyLive, Scrubbed, OpaqueHandle, HsState) -> #qsoctx{session_id = SessionId, gen = Gen, suite_id = SuiteId, aead_limit = AeadLimit, rx_ku_epoch = RxKuEpoch, tx_ku_epoch = TxKuEpoch, cur_rx_phase = CurRxPhase, cur_tx_phase = CurTxPhase, prev_key_live = PrevKeyLive, scrubbed = Scrubbed, opaque_handle = OpaqueHandle, hs_state = HsState}.
qsoctx_p(X) -> is_record(X, qsoctx).
qsoctx_session_id(#qsoctx{session_id = Val}) -> Val.
qsoctx_with_session_id(Rec, Val) -> Rec#qsoctx{session_id = Val}.
qsoctx_gen(#qsoctx{gen = Val}) -> Val.
qsoctx_with_gen(Rec, Val) -> Rec#qsoctx{gen = Val}.
qsoctx_suite_id(#qsoctx{suite_id = Val}) -> Val.
qsoctx_with_suite_id(Rec, Val) -> Rec#qsoctx{suite_id = Val}.
qsoctx_aead_limit(#qsoctx{aead_limit = Val}) -> Val.
qsoctx_with_aead_limit(Rec, Val) -> Rec#qsoctx{aead_limit = Val}.
qsoctx_rx_ku_epoch(#qsoctx{rx_ku_epoch = Val}) -> Val.
qsoctx_with_rx_ku_epoch(Rec, Val) -> Rec#qsoctx{rx_ku_epoch = Val}.
qsoctx_tx_ku_epoch(#qsoctx{tx_ku_epoch = Val}) -> Val.
qsoctx_with_tx_ku_epoch(Rec, Val) -> Rec#qsoctx{tx_ku_epoch = Val}.
qsoctx_cur_rx_phase(#qsoctx{cur_rx_phase = Val}) -> Val.
qsoctx_with_cur_rx_phase(Rec, Val) -> Rec#qsoctx{cur_rx_phase = Val}.
qsoctx_cur_tx_phase(#qsoctx{cur_tx_phase = Val}) -> Val.
qsoctx_with_cur_tx_phase(Rec, Val) -> Rec#qsoctx{cur_tx_phase = Val}.
qsoctx_prev_key_live(#qsoctx{prev_key_live = Val}) -> Val.
qsoctx_with_prev_key_live(Rec, Val) -> Rec#qsoctx{prev_key_live = Val}.
qsoctx_scrubbed(#qsoctx{scrubbed = Val}) -> Val.
qsoctx_with_scrubbed(Rec, Val) -> Rec#qsoctx{scrubbed = Val}.
qsoctx_opaque_handle(#qsoctx{opaque_handle = Val}) -> Val.
qsoctx_with_opaque_handle(Rec, Val) -> Rec#qsoctx{opaque_handle = Val}.
qsoctx_hs_state(#qsoctx{hs_state = Val}) -> Val.
qsoctx_with_hs_state(Rec, Val) -> Rec#qsoctx{hs_state = Val}.

make_qsocandtoken(SessionId, Gen, PrevRxEpoch, NextRxEpoch, NextPhase, TriggerPn, Valid) -> #qsocandtoken{session_id = SessionId, gen = Gen, prev_rx_epoch = PrevRxEpoch, next_rx_epoch = NextRxEpoch, next_phase = NextPhase, trigger_pn = TriggerPn, valid = Valid}.
qsocandtoken_p(X) -> is_record(X, qsocandtoken).
qsocandtoken_session_id(#qsocandtoken{session_id = Val}) -> Val.
qsocandtoken_with_session_id(Rec, Val) -> Rec#qsocandtoken{session_id = Val}.
qsocandtoken_gen(#qsocandtoken{gen = Val}) -> Val.
qsocandtoken_with_gen(Rec, Val) -> Rec#qsocandtoken{gen = Val}.
qsocandtoken_prev_rx_epoch(#qsocandtoken{prev_rx_epoch = Val}) -> Val.
qsocandtoken_with_prev_rx_epoch(Rec, Val) -> Rec#qsocandtoken{prev_rx_epoch = Val}.
qsocandtoken_next_rx_epoch(#qsocandtoken{next_rx_epoch = Val}) -> Val.
qsocandtoken_with_next_rx_epoch(Rec, Val) -> Rec#qsocandtoken{next_rx_epoch = Val}.
qsocandtoken_next_phase(#qsocandtoken{next_phase = Val}) -> Val.
qsocandtoken_with_next_phase(Rec, Val) -> Rec#qsocandtoken{next_phase = Val}.
qsocandtoken_trigger_pn(#qsocandtoken{trigger_pn = Val}) -> Val.
qsocandtoken_with_trigger_pn(Rec, Val) -> Rec#qsocandtoken{trigger_pn = Val}.
qsocandtoken_valid(#qsocandtoken{valid = Val}) -> Val.
qsocandtoken_with_valid(Rec, Val) -> Rec#qsocandtoken{valid = Val}.

make_qsosrvflight(Sh, HsFlight, InitSlot, HsSlot, AppSlot, LeafPin, LeafEdPub) -> #qsosrvflight{sh = Sh, hs_flight = HsFlight, init_slot = InitSlot, hs_slot = HsSlot, app_slot = AppSlot, leaf_pin = LeafPin, leaf_ed_pub = LeafEdPub}.
qsosrvflight_p(X) -> is_record(X, qsosrvflight).
qsosrvflight_sh(#qsosrvflight{sh = Val}) -> Val.
qsosrvflight_with_sh(Rec, Val) -> Rec#qsosrvflight{sh = Val}.
qsosrvflight_hs_flight(#qsosrvflight{hs_flight = Val}) -> Val.
qsosrvflight_with_hs_flight(Rec, Val) -> Rec#qsosrvflight{hs_flight = Val}.
qsosrvflight_init_slot(#qsosrvflight{init_slot = Val}) -> Val.
qsosrvflight_with_init_slot(Rec, Val) -> Rec#qsosrvflight{init_slot = Val}.
qsosrvflight_hs_slot(#qsosrvflight{hs_slot = Val}) -> Val.
qsosrvflight_with_hs_slot(Rec, Val) -> Rec#qsosrvflight{hs_slot = Val}.
qsosrvflight_app_slot(#qsosrvflight{app_slot = Val}) -> Val.
qsosrvflight_with_app_slot(Rec, Val) -> Rec#qsosrvflight{app_slot = Val}.
qsosrvflight_leaf_pin(#qsosrvflight{leaf_pin = Val}) -> Val.
qsosrvflight_with_leaf_pin(Rec, Val) -> Rec#qsosrvflight{leaf_pin = Val}.
qsosrvflight_leaf_ed_pub(#qsosrvflight{leaf_ed_pub = Val}) -> Val.
qsosrvflight_with_leaf_ed_pub(Rec, Val) -> Rec#qsosrvflight{leaf_ed_pub = Val}.

%% Wipe a SecretSlot handle if positive and live.
% local
% -spec wipe_sl(integer()) -> boolean().
wipe_sl(H) ->
    case ((H > 0) andalso al_truthy(secret_slot_live_p(H))) of
        true -> secret_slot_wipe_bang(H);
        false -> nil
    end.

%% Big-endian 16-bit encoding.
% local
% -spec u16be(integer()) -> string().
u16be(V) ->
    (bytes_byte(((V bsr 8) band 255)) ++ bytes_byte((V band 255))).

%% Big-endian 24-bit encoding.
% local
% -spec u24be(integer()) -> string().
u24be(V) ->
    (bytes_byte(((V bsr 16) band 255)) ++ bytes_byte(((V bsr 8) band 255)) ++ bytes_byte((V band 255))).

%% Read big-endian 16-bit integer at s[p..p+2).
% local
% -spec rd16(string(), integer()) -> integer().
rd16(S, P) ->
    bytes_u16be_at(S, P).

%% Read big-endian 24-bit integer at s[p..p+3).
% local
% -spec rd24(string(), integer()) -> integer().
rd24(S, P) ->
    (al_wrap((bytes_u16be_at(S, P) bsl 8)) bor al_at(S, al_wrap((P + 2)))).

%% Encode QUIC VLQ integer (RFC 9000 Section 16).
% local
% -spec enc_vlq(integer()) -> string().
enc_vlq(V) ->
    case (V < 64) of
        true -> bytes_byte(V);
        false -> case (V < 16384) of
            true -> u16be((16384 bor V));
            false -> case (V < 1073741824) of
                true -> (u16be((32768 bor (V bsr 16))) ++ u16be((V band 65535)));
                false -> (u16be((49152 bor (V bsr 48))) ++ u16be(((V bsr 32) band 65535)) ++ u16be(((V bsr 16) band 65535)) ++ u16be((V band 65535)))
            end
        end
    end.

%% Decode one QUIC VLQ integer at s[p..end), returning (val . next-p) or nil.
% local
% -spec dec_vlq(string(), integer(), integer()) -> {integer(), integer()} | nil.
dec_vlq(S, P, End) ->
    case (P >= End) of
        true -> nil;
        false ->
            B0 = al_at(S, P),
            K = (B0 bsr 6),
            case K of
                0 -> al_cons((B0 band 63), al_wrap((P + 1)));
                1 -> case (al_wrap((P + 2)) > End) of
                    true -> nil;
                    false -> al_cons((al_wrap(((B0 band 63) bsl 8)) bor al_at(S, al_wrap((P + 1)))), al_wrap((P + 2)))
                end;
                2 -> case (al_wrap((P + 4)) > End) of
                    true -> nil;
                    false -> al_cons((al_wrap(((B0 band 63) bsl 24)) bor (al_wrap((al_at(S, al_wrap((P + 1))) bsl 16)) bor bytes_u16be_at(S, al_wrap((P + 2))))), al_wrap((P + 4)))
                end;
                _ -> case (al_wrap((P + 8)) > End) of
                    true -> nil;
                    false ->
                        Hi = (al_wrap(((B0 band 63) bsl 24)) bor (al_wrap((al_at(S, al_wrap((P + 1))) bsl 16)) bor bytes_u16be_at(S, al_wrap((P + 2))))),
                        Lo = bytes_u32be_at(S, al_wrap((P + 4))),
                        case (Hi > 268435455) of
                            true -> nil;
                            false -> al_cons((al_wrap((Hi bsl 32)) bor Lo), al_wrap((P + 8)))
                        end
                end
            end
    end.

%% Length-prefixed 16-bit TLS vector.
% local
% -spec vec16(string()) -> string().
vec16(S) ->
    (u16be(al_len(S)) ++ S).

%% Length-prefixed 24-bit TLS vector.
% local
% -spec vec24(string()) -> string().
vec24(S) ->
    (u24be(al_len(S)) ++ S).

%% TLS extension (type u16, len u16, body).
% local
% -spec tls_ext(integer(), string()) -> string().
tls_ext(Etype, Body) ->
    (u16be(Etype) ++ vec16(Body)).

%% Wrap a TLS handshake message (type u8, len u24, body).
% local
% -spec hs_wrap(integer(), string()) -> string().
hs_wrap(Mt, Body) ->
    (bytes_byte(Mt) ++ vec24(Body)).

%% Decode known-valid constant hex string.
% local
% -spec hx(string()) -> string().
hx(S) ->
    case crypto:hex_decode(S) of
        _ -> b;
        _ -> "";
        _ -> nil
    end.

%% Produce n zero bytes.
% local
% -spec zbytes(integer()) -> string().
zbytes(N) ->
    zbytes_loop(strbuf_new(N), N).

%% Append n zero bytes into sb.
% local
% !unique: Sb: !strbuf
% -spec zbytes_loop(strbuf(), integer()) -> string().
zbytes_loop(Sb, N) ->
    case (N =< 0) of
        true -> strbuf_to_str(Sb);
        false -> zbytes_loop(strbuf_push_byte_bang(Sb, 0), al_wrap((N - 1)))
    end.

%% RFC 8446 / 9001 HkdfLabel wire encoding (length u16 || "tls13 " + label || context).
% local
% -spec hkdf_label_info(integer(), string(), string()) -> string().
hkdf_label_info(OutLen, Label, Ctx) ->
    Full = ("tls13 " ++ Label),
    (u16be(OutLen) ++ bytes_byte(al_len(Full)) ++ Full ++ bytes_byte(al_len(Ctx)) ++ Ctx).

%% Pre-encoded RFC 9001 HkdfLabel byte strings for hot packet-protection and KeyUpdate paths.
% local
% -spec hkdf_quic_key() -> string().
hkdf_quic_key() ->
    hx("00100e746c7331332071756963206b657900").

% local
% -spec hkdf_quic_iv() -> string().
hkdf_quic_iv() ->
    hx("000c0d746c733133207175696320697600").

% local
% -spec hkdf_quic_hp() -> string().
hkdf_quic_hp() ->
    hx("00100d746c733133207175696320687000").

% local
% -spec hkdf_quic_ku() -> string().
hkdf_quic_ku() ->
    hx("00200d746c7331332071756963206b7500").

%% Byte-swap an unsigned 32-bit integer (little-endian <-> big-endian) without branching.
% local
% -spec bswap32(integer()) -> integer().
bswap32(X) ->
    (al_wrap(((X band 255) bsl 24)) bor (al_wrap((((X bsr 8) band 255) bsl 16)) bor (al_wrap((((X bsr 16) band 255) bsl 8)) bor ((X bsr 24) band 255)))).

%% XOR 12-byte base IV with 64-bit big-endian packet number pn (RFC 9001 Section 5.3; 3x u32 CT-verified).
% local
% -spec pn_nonce(string(), integer()) -> string().
pn_nonce(Iv, Pn) ->
    Sb = strbuf_new(12),
    Sb_1 = strbuf_push_u32_bang(Sb, bytes_u32_at(Iv, 0)),
    Sb_2 = strbuf_push_u32_bang(Sb_1, (bytes_u32_at(Iv, 4) bxor bswap32(((Pn bsr 32) band 4294967295)))),
    strbuf_to_str(strbuf_push_u32_bang(Sb_2, (bytes_u32_at(Iv, 8) bxor bswap32((Pn band 4294967295))))).

%% Derive RFC 9001 Section 5.2 Initial secrets (client_in[32] || server_in[32]) into ONE 64 B SecretSlot.
% local
% -spec derive_initial_pair_slot(string()) -> integer().
derive_initial_pair_slot(Odcid) ->
    Salt = hx("38762cf7f55934b34d179ae6a4c80cadccbb7f0a"),
    InitPrk = secret_slot_from_bytes(crypto:hkdf_extract(Salt, Odcid)),
    CSl = secret_slot_hkdf_expand(1, InitPrk, hkdf_label_info(32, "client in", ""), 32),
    SSl = secret_slot_hkdf_expand(1, InitPrk, hkdf_label_info(32, "server in", ""), 32),
    PairSl = secret_slot_concat(CSl, SSl),
    _W1 = wipe_sl(InitPrk),
    _W2 = wipe_sl(CSl),
    _W3 = wipe_sl(SSl),
    PairSl.

%% Pack 4 post-handshake 1-RTT secrets (cur_tx[32] || cur_rx[32] || tx_hp[16] || rx_hp[16])
%% into ONE 96-byte SecretSlot (exact SecretSlot payload capacity), wiping concat intermediates.
% local
% -spec pack_1rtt_96(integer(), integer(), integer(), integer()) -> integer().
pack_1rtt_96(TxSl, RxSl, TxHp, RxHp) ->
    Ab = secret_slot_concat(TxSl, RxSl),
    Cd = secret_slot_concat(TxHp, RxHp),
    All = secret_slot_concat(Ab, Cd),
    _W1 = wipe_sl(Ab),
    _W2 = wipe_sl(Cd),
    All.

%% Seal one AES-128-GCM QUIC packet using 32-byte traffic secret at [off..off+32) inside slot-h.
% local
% -spec seal_from_sec_slice(integer(), integer(), integer(), string(), string()) -> string() | nil.
seal_from_sec_slice(SlotH, Off, Pn, Hdr, Pt) ->
    case ((SlotH =< 0) orelse (not al_truthy(secret_slot_live_p(SlotH))) orelse (Pn < 0)) of
        true -> nil;
        false ->
            Sec = secret_slot_slice(SlotH, Off, 32),
            Ks = secret_slot_hkdf_expand(1, Sec, hkdf_quic_key(), 16),
            Iv = secret_slot_hkdf_iv12(1, Sec, hkdf_quic_iv()),
            Ct = secret_slot_aead_seal(1, Ks, pn_nonce(Iv, Pn), Hdr, Pt),
            _W1 = wipe_sl(Ks),
            _W2 = wipe_sl(Sec),
            Ct
    end.

%% Open one AES-128-GCM QUIC packet using 32-byte traffic secret at [off..off+32) inside slot-h.
% local
% -spec open_from_sec_slice(integer(), integer(), integer(), string(), string()) -> string() | nil.
open_from_sec_slice(SlotH, Off, Pn, Hdr, Ct) ->
    case ((SlotH =< 0) orelse
        (not al_truthy(secret_slot_live_p(SlotH))) orelse
        (Pn < 0) orelse
        (al_len(Ct) < 16)) of
        true -> nil;
        false ->
            Sec = secret_slot_slice(SlotH, Off, 32),
            Ks = secret_slot_hkdf_expand(1, Sec, hkdf_quic_key(), 16),
            Iv = secret_slot_hkdf_iv12(1, Sec, hkdf_quic_iv()),
            Pt = secret_slot_aead_open(1, Ks, pn_nonce(Iv, Pn), Hdr, Ct),
            _W1 = wipe_sl(Ks),
            _W2 = wipe_sl(Sec),
            Pt
    end.

%% Compute 5-byte AES-128-ECB HP mask from 32-byte traffic secret at [off..off+32) inside slot-h.
% local
% -spec hp_from_sec_slice(integer(), integer(), string()) -> string() | nil.
hp_from_sec_slice(SlotH, Off, Sample16) ->
    case ((SlotH =< 0) orelse
        (not al_truthy(secret_slot_live_p(SlotH))) orelse
        (not (al_len(Sample16) =:= 16))) of
        true -> nil;
        false ->
            Sec = secret_slot_slice(SlotH, Off, 32),
            Hps = secret_slot_hkdf_expand(1, Sec, hkdf_quic_hp(), 16),
            Blk = secret_slot_aes128_ecb(Hps, Sample16),
            _W1 = wipe_sl(Hps),
            _W2 = wipe_sl(Sec),
            al_sub(Blk, 0, 5)
    end.

%% XOR 3 pre-decoded little-endian u32 IV words with 64-bit big-endian packet number pn.
% local
% -spec pn_nonce_w(integer(), integer(), integer(), integer()) -> string().
pn_nonce_w(W0, W1, W2, Pn) ->
    Sb = strbuf_new(12),
    Sb_1 = strbuf_push_u32_bang(Sb, W0),
    Sb_2 = strbuf_push_u32_bang(Sb_1, (W1 bxor bswap32(((Pn bsr 32) band 4294967295)))),
    strbuf_to_str(strbuf_push_u32_bang(Sb_2, (W2 bxor bswap32((Pn band 4294967295))))).

%% XOR 12-byte base IV with 64-bit big-endian packet number pn using fast 1-call bytes-patch-u32 when pn < 2^32.
% local
% -spec pn_nonce_fast(string(), integer(), integer(), integer(), integer()) -> string().
pn_nonce_fast(Iv, W0, W1, W2, Pn) ->
    case ((Pn bsr 32) =:= 0) of
        true -> bytes_patch_u32(Iv, 8, (W2 bxor bswap32(Pn)));
        false -> pn_nonce_w(W0, W1, W2, Pn)
    end.

make_qso1rttkeys(TxEpoch, RxEpoch, TxKeySl, TxIv, TxW0, TxW1, TxW2, RxKeySl, RxIv, RxW0, RxW1, RxW2, TxHpSl, RxHpSl, TxQuicSl, RxQuicSl, Wiped) -> #qso1rttkeys{tx_epoch = TxEpoch, rx_epoch = RxEpoch, tx_key_sl = TxKeySl, tx_iv = TxIv, tx_w0 = TxW0, tx_w1 = TxW1, tx_w2 = TxW2, rx_key_sl = RxKeySl, rx_iv = RxIv, rx_w0 = RxW0, rx_w1 = RxW1, rx_w2 = RxW2, tx_hp_sl = TxHpSl, rx_hp_sl = RxHpSl, tx_quic_sl = TxQuicSl, rx_quic_sl = RxQuicSl, wiped = Wiped}.
qso1rttkeys_p(X) -> is_record(X, qso1rttkeys).
qso1rttkeys_tx_epoch(#qso1rttkeys{tx_epoch = Val}) -> Val.
qso1rttkeys_with_tx_epoch(Rec, Val) -> Rec#qso1rttkeys{tx_epoch = Val}.
qso1rttkeys_rx_epoch(#qso1rttkeys{rx_epoch = Val}) -> Val.
qso1rttkeys_with_rx_epoch(Rec, Val) -> Rec#qso1rttkeys{rx_epoch = Val}.
qso1rttkeys_tx_key_sl(#qso1rttkeys{tx_key_sl = Val}) -> Val.
qso1rttkeys_with_tx_key_sl(Rec, Val) -> Rec#qso1rttkeys{tx_key_sl = Val}.
qso1rttkeys_tx_iv(#qso1rttkeys{tx_iv = Val}) -> Val.
qso1rttkeys_with_tx_iv(Rec, Val) -> Rec#qso1rttkeys{tx_iv = Val}.
qso1rttkeys_tx_w0(#qso1rttkeys{tx_w0 = Val}) -> Val.
qso1rttkeys_with_tx_w0(Rec, Val) -> Rec#qso1rttkeys{tx_w0 = Val}.
qso1rttkeys_tx_w1(#qso1rttkeys{tx_w1 = Val}) -> Val.
qso1rttkeys_with_tx_w1(Rec, Val) -> Rec#qso1rttkeys{tx_w1 = Val}.
qso1rttkeys_tx_w2(#qso1rttkeys{tx_w2 = Val}) -> Val.
qso1rttkeys_with_tx_w2(Rec, Val) -> Rec#qso1rttkeys{tx_w2 = Val}.
qso1rttkeys_rx_key_sl(#qso1rttkeys{rx_key_sl = Val}) -> Val.
qso1rttkeys_with_rx_key_sl(Rec, Val) -> Rec#qso1rttkeys{rx_key_sl = Val}.
qso1rttkeys_rx_iv(#qso1rttkeys{rx_iv = Val}) -> Val.
qso1rttkeys_with_rx_iv(Rec, Val) -> Rec#qso1rttkeys{rx_iv = Val}.
qso1rttkeys_rx_w0(#qso1rttkeys{rx_w0 = Val}) -> Val.
qso1rttkeys_with_rx_w0(Rec, Val) -> Rec#qso1rttkeys{rx_w0 = Val}.
qso1rttkeys_rx_w1(#qso1rttkeys{rx_w1 = Val}) -> Val.
qso1rttkeys_with_rx_w1(Rec, Val) -> Rec#qso1rttkeys{rx_w1 = Val}.
qso1rttkeys_rx_w2(#qso1rttkeys{rx_w2 = Val}) -> Val.
qso1rttkeys_with_rx_w2(Rec, Val) -> Rec#qso1rttkeys{rx_w2 = Val}.
qso1rttkeys_tx_hp_sl(#qso1rttkeys{tx_hp_sl = Val}) -> Val.
qso1rttkeys_with_tx_hp_sl(Rec, Val) -> Rec#qso1rttkeys{tx_hp_sl = Val}.
qso1rttkeys_rx_hp_sl(#qso1rttkeys{rx_hp_sl = Val}) -> Val.
qso1rttkeys_with_rx_hp_sl(Rec, Val) -> Rec#qso1rttkeys{rx_hp_sl = Val}.
qso1rttkeys_tx_quic_sl(#qso1rttkeys{tx_quic_sl = Val}) -> Val.
qso1rttkeys_with_tx_quic_sl(Rec, Val) -> Rec#qso1rttkeys{tx_quic_sl = Val}.
qso1rttkeys_rx_quic_sl(#qso1rttkeys{rx_quic_sl = Val}) -> Val.
qso1rttkeys_with_rx_quic_sl(Rec, Val) -> Rec#qso1rttkeys{rx_quic_sl = Val}.
qso1rttkeys_wiped(#qso1rttkeys{wiped = Val}) -> Val.
qso1rttkeys_with_wiped(Rec, Val) -> Rec#qso1rttkeys{wiped = Val}.

%% Pack `key(16) || iv(12) || hp(16)` into one 44-byte SecretSlot without copying secret bytes onto the GC heap.
% local
% -spec pack_quic_44(integer(), integer(), integer()) -> integer().
pack_quic_44(Ks, Sec, Hp) ->
    IvSl = secret_slot_hkdf_expand(1, Sec, hkdf_quic_iv(), 12),
    Kiv = secret_slot_concat(Ks, IvSl),
    All = secret_slot_concat(Kiv, Hp),
    _W1 = wipe_sl(IvSl),
    _W2 = wipe_sl(Kiv),
    All.

%% Derive a persistent per-epoch Qso1RttKeys cache from an established 1-RTT QsoCtx.
% -spec qso_epoch_keys_open(qsoctx()) -> result:result(qso1rttkeys(), string()).
qso_epoch_keys_open(Cr) ->
    case (not al_truthy(app_1rtt_ready_p(Cr))) of
        true -> result:err("ERR_STATE");
        false ->
            Sl = qsoctx_opaque_handle(Cr),
            TxSec = secret_slot_slice(Sl, 0, 32),
            RxSec = secret_slot_slice(Sl, 32, 32),
            TxKs = secret_slot_hkdf_expand(1, TxSec, hkdf_quic_key(), 16),
            TxIv = secret_slot_hkdf_iv12(1, TxSec, hkdf_quic_iv()),
            RxKs = secret_slot_hkdf_expand(1, RxSec, hkdf_quic_key(), 16),
            RxIv = secret_slot_hkdf_iv12(1, RxSec, hkdf_quic_iv()),
            TxHp = secret_slot_slice(Sl, 64, 16),
            RxHp = secret_slot_slice(Sl, 80, 16),
            TxQsl = pack_quic_44(TxKs, TxSec, TxHp),
            RxQsl = pack_quic_44(RxKs, RxSec, RxHp),
            _W1 = wipe_sl(TxSec),
            _W2 = wipe_sl(RxSec),
            result:ok(
                make_qso1rttkeys(
                    qsoctx_tx_ku_epoch(Cr),
                    qsoctx_rx_ku_epoch(Cr),
                    TxKs,
                    TxIv,
                    bytes_u32_at(TxIv, 0),
                    bytes_u32_at(TxIv, 4),
                    bytes_u32_at(TxIv, 8),
                    RxKs,
                    RxIv,
                    bytes_u32_at(RxIv, 0),
                    bytes_u32_at(RxIv, 4),
                    bytes_u32_at(RxIv, 8),
                    TxHp,
                    RxHp,
                    TxQsl,
                    RxQsl,
                    nil
                )
            )
    end.

%% True iff every SecretSlot inside Qso1RttKeys k is live and unwiped.
% -spec qso_epoch_keys_live_p(qso1rttkeys()) -> boolean().
qso_epoch_keys_live_p(K) ->
    case (not al_truthy(qso1rttkeys_wiped(K))) of
        true ->
            case (qso1rttkeys_tx_key_sl(K) > 0) of
                true ->
                    case al_truthy(secret_slot_live_p(qso1rttkeys_tx_key_sl(K))) of
                        true ->
                            case (qso1rttkeys_rx_key_sl(K) > 0) of
                                true ->
                                    case al_truthy(secret_slot_live_p(qso1rttkeys_rx_key_sl(K))) of
                                        true ->
                                            case (qso1rttkeys_tx_hp_sl(K) > 0) of
                                                true ->
                                                    case al_truthy(secret_slot_live_p(qso1rttkeys_tx_hp_sl(K))) of
                                                        true ->
                                                            case (qso1rttkeys_rx_hp_sl(K) > 0) of
                                                                true ->
                                                                    case al_truthy(secret_slot_live_p(qso1rttkeys_rx_hp_sl(K))) of
                                                                        true ->
                                                                            case (qso1rttkeys_tx_quic_sl(K) > 0) of
                                                                                true ->
                                                                                    case al_truthy(secret_slot_live_p(qso1rttkeys_tx_quic_sl(K))) of
                                                                                        true ->
                                                                                            case (qso1rttkeys_rx_quic_sl(K) > 0) of
                                                                                                true ->
                                                                                                    secret_slot_live_p(qso1rttkeys_rx_quic_sl(K));
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Seal a 1-RTT packet using cached TX AES-128-GCM key slot (zero per-packet HKDF/slot churn).
% -spec qso_epoch_seal_1rtt(qso1rttkeys(), integer(), string(), string()) -> result:result(string(), string()).
qso_epoch_seal_1rtt(K, Pn, Hdr, Pt) ->
    Ks = qso1rttkeys_tx_key_sl(K),
    case (al_truthy(qso1rttkeys_wiped(K)) orelse
        (Ks =< 0) orelse
        (not al_truthy(secret_slot_live_p(Ks))) orelse
        (Pn < 0)) of
        true -> result:err("ERR_STATE");
        false ->
            result:ok(
                secret_slot_aead_seal(
                    1,
                    Ks,
                    pn_nonce_w(qso1rttkeys_tx_w0(K), qso1rttkeys_tx_w1(K), qso1rttkeys_tx_w2(K), Pn),
                    Hdr,
                    Pt
                )
            )
    end.

%% Open a 1-RTT packet using cached RX AES-128-GCM key slot (zero per-packet HKDF/slot churn).
% -spec qso_epoch_open_1rtt(qso1rttkeys(), integer(), string(), string()) -> result:result(string(), string()).
qso_epoch_open_1rtt(K, Pn, Hdr, Ct) ->
    Ks = qso1rttkeys_rx_key_sl(K),
    case (al_truthy(qso1rttkeys_wiped(K)) orelse
        (Ks =< 0) orelse
        (not al_truthy(secret_slot_live_p(Ks))) orelse
        (Pn < 0) orelse
        (al_len(Ct) < 16)) of
        true -> result:err("ERR_STATE");
        false ->
            Pt = secret_slot_aead_open(
                1,
                Ks,
                pn_nonce_w(qso1rttkeys_rx_w0(K), qso1rttkeys_rx_w1(K), qso1rttkeys_rx_w2(K), Pn),
                Hdr,
                Ct
            ),
            case (Pt =:= nil orelse Pt =:= []) of
                true -> result:err("ERR_PROTO");
                false -> result:ok(Pt)
            end
    end.

%% Zero-allocation FBIP 1-RTT seal directly into !u8-vec dst from &u8-vec pt[0..pt-len).
%% secret-slot-aead-seal-into validates handle generation atomically under the slot lock.
% !unique: Dst: !u8-vec, -> !u8-vec
% &borrow: Pt: &u8-vec
% -spec qso_epoch_seal_1rtt_into(list(integer()), qso1rttkeys(), integer(), string(), list(integer()), integer()) -> list(integer()).
qso_epoch_seal_1rtt_into(Dst, K, Pn, Hdr, Pt, PtLen) ->
    Ks = qso1rttkeys_tx_key_sl(K),
    case (al_truthy(qso1rttkeys_wiped(K)) orelse (Ks =< 0) orelse (Pn < 0)) of
        true -> error("qso: wiped or invalid 1-RTT epoch key");
        false ->
            secret_slot_aead_seal_into(
                Dst,
                1,
                Ks,
                pn_nonce_fast(
                    qso1rttkeys_tx_iv(K),
                    qso1rttkeys_tx_w0(K),
                    qso1rttkeys_tx_w1(K),
                    qso1rttkeys_tx_w2(K),
                    Pn
                ),
                Hdr,
                Pt,
                PtLen
            )
    end.

%% Zero-allocation FBIP 1-RTT open directly into !u8-vec dst from &u8-vec ct[0..ct-len); nil on auth failure.
% !unique: Dst: !u8-vec
% &borrow: Ct: &u8-vec
% -spec qso_epoch_open_1rtt_into(list(integer()), qso1rttkeys(), integer(), string(), list(integer()), integer()) -> list(integer()) | nil.
qso_epoch_open_1rtt_into(Dst, K, Pn, Hdr, Ct, CtLen) ->
    Ks = qso1rttkeys_rx_key_sl(K),
    case (al_truthy(qso1rttkeys_wiped(K)) orelse
        (Ks =< 0) orelse
        (not al_truthy(secret_slot_live_p(Ks))) orelse
        (Pn < 0) orelse
        (CtLen < 16)) of
        true -> nil;
        false ->
            secret_slot_aead_open_into(
                Dst,
                1,
                Ks,
                pn_nonce_fast(
                    qso1rttkeys_rx_iv(K),
                    qso1rttkeys_rx_w0(K),
                    qso1rttkeys_rx_w1(K),
                    qso1rttkeys_rx_w2(K),
                    Pn
                ),
                Hdr,
                Ct,
                CtLen
            )
    end.

%% Zero-allocation FBIP 1-RTT open preserving !u8-vec uniqueness in-place (fails closed via error on auth failure).
%% secret-slot-aead-open-into validates handle generation atomically under the slot lock.
% !unique: Dst: !u8-vec, -> !u8-vec
% &borrow: Ct: &u8-vec
% -spec qso_epoch_open_1rtt_into_bang(list(integer()), qso1rttkeys(), integer(), string(), list(integer()), integer()) -> list(integer()).
qso_epoch_open_1rtt_into_bang(Dst, K, Pn, Hdr, Ct, CtLen) ->
    Ks = qso1rttkeys_rx_key_sl(K),
    case (al_truthy(qso1rttkeys_wiped(K)) orelse (Ks =< 0) orelse (Pn < 0) orelse (CtLen < 16)) of
        true -> error("qso: wiped or invalid 1-RTT epoch key");
        false ->
            Res = secret_slot_aead_open_into(
                Dst,
                1,
                Ks,
                pn_nonce_fast(
                    qso1rttkeys_rx_iv(K),
                    qso1rttkeys_rx_w0(K),
                    qso1rttkeys_rx_w1(K),
                    qso1rttkeys_rx_w2(K),
                    Pn
                ),
                Hdr,
                Ct,
                CtLen
            ),
            case (is_tuple(Res) andalso element(1, Res) =:= al_vec) of
                true -> Res;
                false -> error("qso: 1-RTT authentication failed")
            end
    end.

%% Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot (tx-p=t for TX, nil for RX).
% -spec qso_epoch_hp_mask(qso1rttkeys(), boolean(), string()) -> result:result(string(), string()).
qso_epoch_hp_mask(K, TxP, Sample16) ->
    Hps = case al_truthy(TxP) of
        true -> qso1rttkeys_tx_hp_sl(K);
        false -> qso1rttkeys_rx_hp_sl(K)
    end,
    case (al_truthy(qso1rttkeys_wiped(K)) orelse
        (Hps =< 0) orelse
        (not al_truthy(secret_slot_live_p(Hps))) orelse
        (not (al_len(Sample16) =:= 16))) of
        true -> result:err("ERR_STATE");
        false -> result:ok(al_sub(secret_slot_aes128_ecb(Hps, Sample16), 0, 5))
    end.

%% Fast non-Result 5-byte 1-RTT AES-128-ECB header protection mask (fails closed via error on wiped/invalid key).
%% secret-slot-aes128-ecb validates handle generation and sample length atomically.
% -spec qso_epoch_hp_mask_bang(qso1rttkeys(), boolean(), string()) -> string().
qso_epoch_hp_mask_bang(K, TxP, Sample16) ->
    Hps = case al_truthy(TxP) of
        true -> qso1rttkeys_tx_hp_sl(K);
        false -> qso1rttkeys_rx_hp_sl(K)
    end,
    case (al_truthy(qso1rttkeys_wiped(K)) orelse (Hps =< 0)) of
        true -> error("qso: wiped or invalid 1-RTT HP key");
        false -> al_sub(secret_slot_aes128_ecb(Hps, Sample16), 0, 5)
    end.

%% Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB header protection in place inside `pkt`).
% !unique: Pkt: !u8-vec, -> !u8-vec
% &borrow: Pt: &u8-vec
% -spec qso_epoch_protect_1rtt_into(list(integer()), qso1rttkeys(), integer(), integer(), integer(), list(integer()), integer()) -> list(integer()).
qso_epoch_protect_1rtt_into(Pkt, K, Pn, PnOff, PnLen, Pt, PtLen) ->
    Qsl = qso1rttkeys_tx_quic_sl(K),
    case (al_truthy(qso1rttkeys_wiped(K)) orelse (Qsl =< 0) orelse (Pn < 0)) of
        true -> error("qso: wiped or invalid 1-RTT epoch key");
        false -> secret_slot_quic_1rtt_seal_into(Pkt, 1, Qsl, Pn, PnOff, PnLen, Pt, PtLen)
    end.

%% Zero-allocation 1-RTT packet unprotection (HP removal + RFC 9000 App A.3 PN recovery + AEAD open); nil on failure.
% !unique: Dst: !u8-vec
% &borrow: Pkt: &u8-vec
% -spec qso_epoch_unprotect_1rtt_into(list(integer()), qso1rttkeys(), integer(), integer(), list(integer()), integer()) -> list(integer()) | nil.
qso_epoch_unprotect_1rtt_into(Dst, K, LargestPn, PnOff, Pkt, PktLen) ->
    Qsl = qso1rttkeys_rx_quic_sl(K),
    case (al_truthy(qso1rttkeys_wiped(K)) orelse
        (Qsl =< 0) orelse
        (not al_truthy(secret_slot_live_p(Qsl))) orelse
        (LargestPn < -1)) of
        true -> nil;
        false -> secret_slot_quic_1rtt_open_into(Dst, 1, Qsl, LargestPn, PnOff, Pkt, PktLen)
    end.

%% Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure).
% !unique: Dst: !u8-vec, -> !u8-vec
% &borrow: Pkt: &u8-vec
% -spec qso_epoch_unprotect_1rtt_into_bang(list(integer()), qso1rttkeys(), integer(), integer(), list(integer()), integer()) -> list(integer()).
qso_epoch_unprotect_1rtt_into_bang(Dst, K, LargestPn, PnOff, Pkt, PktLen) ->
    Qsl = qso1rttkeys_rx_quic_sl(K),
    case (al_truthy(qso1rttkeys_wiped(K)) orelse (Qsl =< 0) orelse (LargestPn < -1)) of
        true -> error("qso: wiped or invalid 1-RTT epoch key");
        false ->
            Res = secret_slot_quic_1rtt_open_into(Dst, 1, Qsl, LargestPn, PnOff, Pkt, PktLen),
            case (is_tuple(Res) andalso element(1, Res) =:= al_vec) of
                true -> Res;
                false -> error("qso: 1-RTT authentication failed")
            end
    end.

%% Deterministically wipe all six SecretSlots in Qso1RttKeys k.
% -spec qso_epoch_keys_wipe_bang(qso1rttkeys()) -> qso1rttkeys().
qso_epoch_keys_wipe_bang(K) ->
    _1 = wipe_sl(qso1rttkeys_tx_key_sl(K)),
    _2 = wipe_sl(qso1rttkeys_rx_key_sl(K)),
    _3 = wipe_sl(qso1rttkeys_tx_hp_sl(K)),
    _4 = wipe_sl(qso1rttkeys_rx_hp_sl(K)),
    _5 = wipe_sl(qso1rttkeys_tx_quic_sl(K)),
    _6 = wipe_sl(qso1rttkeys_rx_quic_sl(K)),
    make_qso1rttkeys(
        qso1rttkeys_tx_epoch(K),
        qso1rttkeys_rx_epoch(K),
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
        true
    ).

%% Compute 5-byte AES-128-ECB HP mask directly from 16-byte HP key at [off..off+16) inside 96 B 1-RTT slot.
% local
% -spec hp_from_1rtt_slice(integer(), integer(), string()) -> string() | nil.
hp_from_1rtt_slice(Slot96, Off, Sample16) ->
    case ((Slot96 =< 0) orelse
        (not al_truthy(secret_slot_live_p(Slot96))) orelse
        (not (secret_slot_len(Slot96) =:= 96)) orelse
        (not (al_len(Sample16) =:= 16))) of
        true -> nil;
        false ->
            Hps = secret_slot_slice(Slot96, Off, 16),
            Blk = secret_slot_aes128_ecb(Hps, Sample16),
            _W = wipe_sl(Hps),
            al_sub(Blk, 0, 5)
    end.

make_hsstate(Stage, InitSl, HsSl, WrapSl, HsSecSl, ClientScid, OrigDcid, Transcript, HsBuf, WrappedFkc) -> #hsstate{stage = Stage, init_sl = InitSl, hs_sl = HsSl, wrap_sl = WrapSl, hs_sec_sl = HsSecSl, client_scid = ClientScid, orig_dcid = OrigDcid, transcript = Transcript, hs_buf = HsBuf, wrapped_fkc = WrappedFkc}.
hsstate_p(X) -> is_record(X, hsstate).
hsstate_stage(#hsstate{stage = Val}) -> Val.
hsstate_with_stage(Rec, Val) -> Rec#hsstate{stage = Val}.
hsstate_init_sl(#hsstate{init_sl = Val}) -> Val.
hsstate_with_init_sl(Rec, Val) -> Rec#hsstate{init_sl = Val}.
hsstate_hs_sl(#hsstate{hs_sl = Val}) -> Val.
hsstate_with_hs_sl(Rec, Val) -> Rec#hsstate{hs_sl = Val}.
hsstate_wrap_sl(#hsstate{wrap_sl = Val}) -> Val.
hsstate_with_wrap_sl(Rec, Val) -> Rec#hsstate{wrap_sl = Val}.
hsstate_hs_sec_sl(#hsstate{hs_sec_sl = Val}) -> Val.
hsstate_with_hs_sec_sl(Rec, Val) -> Rec#hsstate{hs_sec_sl = Val}.
hsstate_client_scid(#hsstate{client_scid = Val}) -> Val.
hsstate_with_client_scid(Rec, Val) -> Rec#hsstate{client_scid = Val}.
hsstate_orig_dcid(#hsstate{orig_dcid = Val}) -> Val.
hsstate_with_orig_dcid(Rec, Val) -> Rec#hsstate{orig_dcid = Val}.
hsstate_transcript(#hsstate{transcript = Val}) -> Val.
hsstate_with_transcript(Rec, Val) -> Rec#hsstate{transcript = Val}.
hsstate_hs_buf(#hsstate{hs_buf = Val}) -> Val.
hsstate_with_hs_buf(Rec, Val) -> Rec#hsstate{hs_buf = Val}.
hsstate_wrapped_fkc(#hsstate{wrapped_fkc = Val}) -> Val.
hsstate_with_wrapped_fkc(Rec, Val) -> Rec#hsstate{wrapped_fkc = Val}.

%% Encode a length-prefixed field (u32be len || bytes).
% local
% -spec lp_enc(string()) -> string().
lp_enc(S) ->
    N = al_len(S),
    (u16be((N bsr 16)) ++ u16be((N band 65535)) ++ S).

%% Encode an integer field as decimal ASCII length-prefixed string.
% local
% -spec lp_int(integer()) -> string().
lp_int(V) ->
    lp_enc(al_str(V)).

%% Decode one length-prefixed field at s[p..end) returning (bytes . next-p) or nil.
% local
% -spec lp_dec(string(), integer(), integer()) -> {string(), integer()} | nil.
lp_dec(S, P, End) ->
    case (al_wrap((P + 4)) > End) of
        true -> nil;
        false ->
            N = bytes_u32be_at(S, P),
            case ((N < 0) orelse (al_wrap((al_wrap((P + 4)) + N)) > End)) of
                true -> nil;
                false -> al_cons(al_sub(S, al_wrap((P + 4)), al_wrap((al_wrap((P + 4)) + N))), al_wrap((al_wrap((P + 4)) + N)))
            end
    end.

%% Serialize HsState into hs-state string (non-secret handles + public TLS handshake bytes + AEAD-wrapped fk_c).
% local
% -spec encode_hs_state(hsstate()) -> string().
encode_hs_state(H) ->
    ("QSO1" ++ lp_int(hsstate_stage(H)) ++ lp_int(hsstate_init_sl(H)) ++ lp_int(hsstate_hs_sl(H)) ++ lp_int(hsstate_wrap_sl(H)) ++ lp_int(hsstate_hs_sec_sl(H)) ++ lp_enc(hsstate_client_scid(H)) ++ lp_enc(hsstate_orig_dcid(H)) ++ lp_enc(hsstate_transcript(H)) ++ lp_enc(hsstate_hs_buf(H)) ++ lp_enc(hsstate_wrapped_fkc(H))).

%% Extract string value from a proven non-null lp-dec pair.
% local
% -spec lp_val({string(), integer()} | nil) -> string().
lp_val(P) ->
    case (P =:= nil orelse P =:= []) of
        true -> "";
        false -> al_car(P)
    end.

%% Deserialize hs-state string back into HsState, or nil on empty/malformed state.
% local
% -spec decode_hs_state(string()) -> hsstate() | nil.
decode_hs_state(S) ->
    N = al_len(S),
    case ((N < 4) orelse (not (al_sub(S, 0, 4) =:= "QSO1"))) of
        true -> nil;
        false ->
            F0 = lp_dec(S, 4, N),
            F1 = case (F0 =:= nil orelse F0 =:= []) of
                true -> nil;
                false -> lp_dec(S, al_cdr(F0), N)
            end,
            F2 = case (F1 =:= nil orelse F1 =:= []) of
                true -> nil;
                false -> lp_dec(S, al_cdr(F1), N)
            end,
            F3 = case (F2 =:= nil orelse F2 =:= []) of
                true -> nil;
                false -> lp_dec(S, al_cdr(F2), N)
            end,
            F4 = case (F3 =:= nil orelse F3 =:= []) of
                true -> nil;
                false -> lp_dec(S, al_cdr(F3), N)
            end,
            F5 = case (F4 =:= nil orelse F4 =:= []) of
                true -> nil;
                false -> lp_dec(S, al_cdr(F4), N)
            end,
            F6 = case (F5 =:= nil orelse F5 =:= []) of
                true -> nil;
                false -> lp_dec(S, al_cdr(F5), N)
            end,
            F7 = case (F6 =:= nil orelse F6 =:= []) of
                true -> nil;
                false -> lp_dec(S, al_cdr(F6), N)
            end,
            F8 = case (F7 =:= nil orelse F7 =:= []) of
                true -> nil;
                false -> lp_dec(S, al_cdr(F7), N)
            end,
            F9 = case (F8 =:= nil orelse F8 =:= []) of
                true -> nil;
                false -> lp_dec(S, al_cdr(F8), N)
            end,
            case ((F9 =:= nil orelse F9 =:= []) orelse (not (al_cdr(F9) =:= N))) of
                true -> nil;
                false ->
                    make_hsstate(
                        al_int(lp_val(F0)),
                        al_int(lp_val(F1)),
                        al_int(lp_val(F2)),
                        al_int(lp_val(F3)),
                        al_int(lp_val(F4)),
                        lp_val(F5),
                        lp_val(F6),
                        lp_val(F7),
                        lp_val(F8),
                        lp_val(F9)
                    )
            end
    end.

%% Parse post-FIN pending Handshake TX handle "QHSF:<hs-sl>" (used solely to seal Client Finished once).
% local
% -spec parse_pending_hs_sl(string()) -> integer().
parse_pending_hs_sl(S) ->
    case ((al_len(S) > 5) andalso (al_sub(S, 0, 5) =:= "QHSF:")) of
        true -> al_int(al_sub(S, 5, al_len(S)));
        false -> 0
    end.

%% Parse previous-epoch 1-RTT RX secret handle "QPRV:<prev-sl>" (transient 3-PTO KU overlap window).
% local
% -spec parse_prev_rx_sl(string()) -> integer().
parse_prev_rx_sl(S) ->
    case ((al_len(S) > 5) andalso (al_sub(S, 0, 5) =:= "QPRV:")) of
        true -> al_int(al_sub(S, 5, al_len(S)));
        false -> 0
    end.

%% Wipe every SecretSlot referenced by HsState.
% local
% -spec wipe_hs_state_bang(hsstate() | nil) -> boolean().
wipe_hs_state_bang(H) ->
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false ->
            _1 = wipe_sl(hsstate_init_sl(H)),
            _2 = wipe_sl(hsstate_hs_sl(H)),
            _3 = wipe_sl(hsstate_wrap_sl(H)),
            _4 = wipe_sl(hsstate_hs_sec_sl(H)),
            true
    end.

%% Initialize a pure sans-I/O QUIC crypto context from orig-dcid, client-scid, and a 32-byte seed.
%% Moves seed and Initial secrets immediately into non-moving wipeable SecretSlots.
% -spec qso_init_ctx(integer(), integer(), string(), string(), string()) -> result:result(qsoctx(), string()).
qso_init_ctx(SessionId, Gen, OrigDcid, ClientScid, Seed32) ->
    case ((al_len(OrigDcid) < 1) orelse (al_len(OrigDcid) > 20)) of
        true -> result:err("ERR_ARG");
        false -> case (al_len(ClientScid) > 20) of
            true -> result:err("ERR_ARG");
            false -> case (not (al_len(Seed32) =:= 32)) of
                true -> result:err("ERR_ARG");
                false -> InitSl = derive_initial_pair_slot(OrigDcid),
                WrapSl = secret_slot_from_bytes(crypto:sha256(("qso-wrap:" ++ Seed32))),
                Hs = make_hsstate(0, InitSl, 0, WrapSl, 0, ClientScid, OrigDcid, "", "", ""),
                result:ok(
                    make_qsoctx(
                        SessionId,
                        Gen,
                        qso_suite_gcm128(),
                        qso_aead_limit_gcm(),
                        0,
                        0,
                        0,
                        0,
                        nil,
                        nil,
                        InitSl,
                        encode_hs_state(Hs)
                    )
                )
            end
        end
    end.

%% Re-key Initial secrets after a verified RFC 9000 Retry packet (Stage 0/1 only; wipes previous Initial
%% SecretSlot and resets handshake transcript/buffer for the post-Retry ClientHello).
% -spec qso_rekey_initial_bang(qsoctx(), string()) -> result:result(qsoctx(), string()).
qso_rekey_initial_bang(Cr, RetryScid) ->
    Hs = decode_hs_state(qsoctx_hs_state(Cr)),
    case (al_truthy(qsoctx_scrubbed(Cr)) orelse (Hs =:= nil orelse Hs =:= [])) of
        true -> result:err("ERR_STATE");
        false -> case ((not (hsstate_stage(Hs) =:= 0)) andalso (not (hsstate_stage(Hs) =:= 1))) of
            true -> result:err("ERR_STATE");
            false -> case ((al_len(RetryScid) < 1) orelse (al_len(RetryScid) > 20)) of
                true -> result:err("ERR_ARG");
                false -> _W = wipe_sl(hsstate_init_sl(Hs)),
                Ninit = derive_initial_pair_slot(RetryScid),
                Hs2 = make_hsstate(
                    0,
                    Ninit,
                    hsstate_hs_sl(Hs),
                    hsstate_wrap_sl(Hs),
                    hsstate_hs_sec_sl(Hs),
                    hsstate_client_scid(Hs),
                    hsstate_orig_dcid(Hs),
                    "",
                    "",
                    ""
                ),
                result:ok(
                    make_qsoctx(
                        qsoctx_session_id(Cr),
                        qsoctx_gen(Cr),
                        qsoctx_suite_id(Cr),
                        qsoctx_aead_limit(Cr),
                        qsoctx_rx_ku_epoch(Cr),
                        qsoctx_tx_ku_epoch(Cr),
                        qsoctx_cur_rx_phase(Cr),
                        qsoctx_cur_tx_phase(Cr),
                        qsoctx_prev_key_live(Cr),
                        nil,
                        Ninit,
                        encode_hs_state(Hs2)
                    )
                )
            end
        end
    end.

%% Discard Handshake keys upon RFC 9001 Section 4.9.2 handshake confirmation (HANDSHAKE_DONE):
%% wipes the retained post-FIN Handshake SecretSlot and clears hs-state to "".
% -spec qso_discard_hs_keys_bang(qsoctx()) -> qsoctx().
qso_discard_hs_keys_bang(Cr) ->
    PendSl = parse_pending_hs_sl(qsoctx_hs_state(Cr)),
    case (PendSl =< 0) of
        true -> Cr;
        false ->
            _W = wipe_sl(PendSl),
            make_qsoctx(
                qsoctx_session_id(Cr),
                qsoctx_gen(Cr),
                qsoctx_suite_id(Cr),
                qsoctx_aead_limit(Cr),
                qsoctx_rx_ku_epoch(Cr),
                qsoctx_tx_ku_epoch(Cr),
                qsoctx_cur_rx_phase(Cr),
                qsoctx_cur_tx_phase(Cr),
                qsoctx_prev_key_live(Cr),
                qsoctx_scrubbed(Cr),
                qsoctx_opaque_handle(Cr),
                ""
            )
    end.

%% Retire previous-epoch 1-RTT RX SecretSlot after RFC 9001 Section 6.5 3-PTO reordering window,
%% restoring hs-state == "" and prev-key-live == nil for strict forward secrecy.
% -spec qso_ku_retire_prev_bang(qsoctx()) -> qsoctx().
qso_ku_retire_prev_bang(Cr) ->
    PrevSl = parse_prev_rx_sl(qsoctx_hs_state(Cr)),
    case ((PrevSl =< 0) andalso (not al_truthy(qsoctx_prev_key_live(Cr)))) of
        true -> Cr;
        false ->
            _W = wipe_sl(PrevSl),
            make_qsoctx(
                qsoctx_session_id(Cr),
                qsoctx_gen(Cr),
                qsoctx_suite_id(Cr),
                qsoctx_aead_limit(Cr),
                qsoctx_rx_ku_epoch(Cr),
                qsoctx_tx_ku_epoch(Cr),
                qsoctx_cur_rx_phase(Cr),
                qsoctx_cur_tx_phase(Cr),
                nil,
                qsoctx_scrubbed(Cr),
                qsoctx_opaque_handle(Cr),
                ""
            )
    end.

%% Unconditionally wipe EVERY live SecretSlot (handshake + pending FIN + prev RX + 1-RTT) and clear hs-state to "".
% -spec qso_scrub_keys_bang(qsoctx()) -> qsoctx().
qso_scrub_keys_bang(Cr) ->
    _1 = wipe_hs_state_bang(decode_hs_state(qsoctx_hs_state(Cr))),
    _2 = wipe_sl(parse_pending_hs_sl(qsoctx_hs_state(Cr))),
    _3 = wipe_sl(parse_prev_rx_sl(qsoctx_hs_state(Cr))),
    _4 = wipe_sl(qsoctx_opaque_handle(Cr)),
    make_qsoctx(
        qsoctx_session_id(Cr),
        qsoctx_gen(Cr),
        qsoctx_suite_id(Cr),
        qsoctx_aead_limit(Cr),
        qsoctx_rx_ku_epoch(Cr),
        qsoctx_tx_ku_epoch(Cr),
        qsoctx_cur_rx_phase(Cr),
        qsoctx_cur_tx_phase(Cr),
        nil,
        true,
        0,
        ""
    ).

%% True iff cr is unwiped and its opaque-handle SecretSlot is live.
% -spec qso_slots_live_p(qsoctx()) -> boolean().
qso_slots_live_p(Cr) ->
    case (not al_truthy(qsoctx_scrubbed(Cr))) of
        true ->
            case (qsoctx_opaque_handle(Cr) > 0) of
                true ->
                    secret_slot_live_p(qsoctx_opaque_handle(Cr));
                false -> nil
            end;
        false -> nil
    end.

%% Compute the 16-byte RFC 9001 Section 5.8 Retry Integrity Tag over orig-dcid and retry-pkt-without-tag.
% -spec qso_compute_retry_tag(string(), string()) -> string().
qso_compute_retry_tag(OrigDcid, RetryNoTag) ->
    Key = hx("be0c690b9f66575a1d766b54e368c84e"),
    Nonce = hx("461599d35d632bf2239825bb"),
    Pseudo = (bytes_byte(al_len(OrigDcid)) ++ OrigDcid ++ RetryNoTag),
    bytes_aes128_gcm_seal(Key, Nonce, Pseudo, "").

%% Verify RFC 9001 Section 5.8 Retry Integrity Tag on raw-retry-pkt in constant time.
% -spec qso_verify_retry_tag(string(), string()) -> boolean().
qso_verify_retry_tag(OrigDcid, RawRetryPkt) ->
    N = al_len(RawRetryPkt),
    case ((al_len(OrigDcid) > 20) orelse (N < 17)) of
        true -> nil;
        false ->
            Want = qso_compute_retry_tag(OrigDcid, al_sub(RawRetryPkt, 0, al_wrap((N - 16)))),
            Got = al_sub(RawRetryPkt, al_wrap((N - 16)), N),
            crypto:ct_eq(Want, Got)
    end.

%% Seal an Initial packet (client TX = [0..32) of init-sl).
% -spec qso_seal_initial(qsoctx(), integer(), string(), string()) -> result:result({qsoctx(), string()}, string()).
qso_seal_initial(Cr, Pn, Hdr, Pt) ->
    Hs = decode_hs_state(qsoctx_hs_state(Cr)),
    case (al_truthy(qsoctx_scrubbed(Cr)) orelse (Hs =:= nil orelse Hs =:= [])) of
        true -> result:err("ERR_STATE");
        false ->
            Ct = seal_from_sec_slice(hsstate_init_sl(Hs), 0, Pn, Hdr, Pt),
            case (Ct =:= nil orelse Ct =:= []) of
                true -> result:err("ERR_PROTO");
                false -> result:ok(al_cons(Cr, Ct))
            end
    end.

%% Open an Initial packet (client RX = [32..64) of init-sl).
% -spec qso_open_initial(qsoctx(), integer(), string(), string()) -> result:result({qsoctx(), string()}, string()).
qso_open_initial(Cr, Pn, Hdr, Ct) ->
    Hs = decode_hs_state(qsoctx_hs_state(Cr)),
    case (al_truthy(qsoctx_scrubbed(Cr)) orelse (Hs =:= nil orelse Hs =:= [])) of
        true -> result:err("ERR_STATE");
        false ->
            Pt = open_from_sec_slice(hsstate_init_sl(Hs), 32, Pn, Hdr, Ct),
            case (Pt =:= nil orelse Pt =:= []) of
                true -> result:err("ERR_PROTO");
                false -> result:ok(al_cons(Cr, Pt))
            end
    end.

%% Seal a Handshake packet (client TX = [0..32) of hs-sl); keeps QHSF:<hs-sl> alive for HP masking and
%% Client Finished retransmission until explicit qso-discard-hs-keys! on HANDSHAKE_DONE or qso-scrub-keys!.
% -spec qso_seal_hs(qsoctx(), integer(), string(), string()) -> result:result({qsoctx(), string()}, string()).
qso_seal_hs(Cr, Pn, Hdr, Pt) ->
    Hs = decode_hs_state(qsoctx_hs_state(Cr)),
    PendSl = parse_pending_hs_sl(qsoctx_hs_state(Cr)),
    case al_truthy(qsoctx_scrubbed(Cr)) of
        true -> result:err("ERR_STATE");
        false -> case ((not (Hs =:= nil orelse Hs =:= [])) andalso (hsstate_hs_sl(Hs) > 0)) of
            true -> Ct = seal_from_sec_slice(hsstate_hs_sl(Hs), 0, Pn, Hdr, Pt),
            case (Ct =:= nil orelse Ct =:= []) of
                true -> result:err("ERR_PROTO");
                false -> result:ok(al_cons(Cr, Ct))
            end;
            false -> case (PendSl > 0) of
                true -> Ct_1 = seal_from_sec_slice(PendSl, 0, Pn, Hdr, Pt),
                case (Ct_1 =:= nil orelse Ct_1 =:= []) of
                    true -> result:err("ERR_PROTO");
                    false -> result:ok(al_cons(Cr, Ct_1))
                end;
                false -> result:err("ERR_STATE")
            end
        end
    end.

%% Open a Handshake packet (client RX = [32..64) of hs-sl, including Handshake ACKs while QHSF:<hs-sl> is live).
% -spec qso_open_hs(qsoctx(), integer(), string(), string()) -> result:result({qsoctx(), string()}, string()).
qso_open_hs(Cr, Pn, Hdr, Ct) ->
    Hs = decode_hs_state(qsoctx_hs_state(Cr)),
    PendSl = parse_pending_hs_sl(qsoctx_hs_state(Cr)),
    case al_truthy(qsoctx_scrubbed(Cr)) of
        true -> result:err("ERR_STATE");
        false -> case ((not (Hs =:= nil orelse Hs =:= [])) andalso (hsstate_hs_sl(Hs) > 0)) of
            true -> Pt = open_from_sec_slice(hsstate_hs_sl(Hs), 32, Pn, Hdr, Ct),
            case (Pt =:= nil orelse Pt =:= []) of
                true -> result:err("ERR_PROTO");
                false -> result:ok(al_cons(Cr, Pt))
            end;
            false -> case (PendSl > 0) of
                true -> Pt_1 = open_from_sec_slice(PendSl, 32, Pn, Hdr, Ct),
                case (Pt_1 =:= nil orelse Pt_1 =:= []) of
                    true -> result:err("ERR_PROTO");
                    false -> result:ok(al_cons(Cr, Pt_1))
                end;
                false -> result:err("ERR_STATE")
            end
        end
    end.

%% True iff cr holds an active 96-byte post-handshake 1-RTT SecretSlot.
% local
% -spec app_1rtt_ready_p(qsoctx()) -> boolean().
app_1rtt_ready_p(Cr) ->
    case (not al_truthy(qsoctx_scrubbed(Cr))) of
        true ->
            case (qsoctx_opaque_handle(Cr) > 0) of
                true ->
                    case al_truthy(secret_slot_live_p(qsoctx_opaque_handle(Cr))) of
                        true ->
                            (secret_slot_len(qsoctx_opaque_handle(Cr)) =:= 96);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Seal a 1-RTT packet using cur_tx_sec at [0..32) of the 96 B SecretSlot.
% -spec qso_seal_1rtt(qsoctx(), integer(), string(), string()) -> result:result({qsoctx(), string()}, string()).
qso_seal_1rtt(Cr, Pn, Hdr, Pt) ->
    case (not al_truthy(app_1rtt_ready_p(Cr))) of
        true -> result:err("ERR_STATE");
        false ->
            Ct = seal_from_sec_slice(qsoctx_opaque_handle(Cr), 0, Pn, Hdr, Pt),
            case (Ct =:= nil orelse Ct =:= []) of
                true -> result:err("ERR_PROTO");
                false -> result:ok(al_cons(Cr, Ct))
            end
    end.

%% Open a current-phase 1-RTT packet using cur_rx_sec at [32..64) of the 96 B SecretSlot.
% -spec qso_open_1rtt_cur(qsoctx(), integer(), string(), string()) -> result:result({qsoctx(), string()}, string()).
qso_open_1rtt_cur(Cr, Pn, Hdr, Ct) ->
    case (not al_truthy(app_1rtt_ready_p(Cr))) of
        true -> result:err("ERR_STATE");
        false ->
            Pt = open_from_sec_slice(qsoctx_opaque_handle(Cr), 32, Pn, Hdr, Ct),
            case (Pt =:= nil orelse Pt =:= []) of
                true -> result:err("ERR_PROTO");
                false -> result:ok(al_cons(Cr, Pt))
            end
    end.

%% Open a reordered previous-phase 1-RTT packet using the retained prev_rx SecretSlot (only when prev-key-live).
% -spec qso_open_1rtt_prev(qsoctx(), integer(), string(), string()) -> result:result({qsoctx(), string()}, string()).
qso_open_1rtt_prev(Cr, Pn, Hdr, Ct) ->
    PrevSl = parse_prev_rx_sl(qsoctx_hs_state(Cr)),
    case ((not al_truthy(app_1rtt_ready_p(Cr))) orelse
        (not al_truthy(qsoctx_prev_key_live(Cr))) orelse
        (PrevSl =< 0)) of
        true -> result:err("ERR_STATE");
        false ->
            Pt = open_from_sec_slice(PrevSl, 0, Pn, Hdr, Ct),
            case (Pt =:= nil orelse Pt =:= []) of
                true -> result:err("ERR_PROTO");
                false -> result:ok(al_cons(Cr, Pt))
            end
    end.

%% Probe a candidate opposite-phase 1-RTT packet under ku(cur_rx_sec) WITHOUT mutating cr;
%% mints a valid QsoCandToken ONLY on AEAD authentication success.
% -spec qso_open_1rtt_cand(qsoctx(), integer(), string(), string()) -> result:result({string(), qsocandtoken()}, string()).
qso_open_1rtt_cand(Cr, Pn, Hdr, Ct) ->
    case ((not al_truthy(app_1rtt_ready_p(Cr))) orelse (Pn < 0) orelse (al_len(Ct) < 16)) of
        true -> result:err("ERR_STATE");
        false ->
            Sl = qsoctx_opaque_handle(Cr),
            CurRx = secret_slot_slice(Sl, 32, 32),
            CandRx = secret_slot_hkdf_expand(1, CurRx, hkdf_label_info(32, "quic ku", ""), 32),
            Ks = secret_slot_hkdf_expand(1, CandRx, hkdf_label_info(16, "quic key", ""), 16),
            Iv = secret_slot_hkdf_iv12(1, CandRx, hkdf_label_info(12, "quic iv", "")),
            Pt = secret_slot_aead_open(1, Ks, pn_nonce(Iv, Pn), Hdr, Ct),
            _W1 = wipe_sl(Ks),
            _W2 = wipe_sl(CandRx),
            _W3 = wipe_sl(CurRx),
            case (Pt =:= nil orelse Pt =:= []) of
                true -> result:err("ERR_PROTO");
                false ->
                    RxEp = qsoctx_rx_ku_epoch(Cr),
                    result:ok(
                        al_cons(Pt, make_qsocandtoken(
                            qsoctx_session_id(Cr),
                            qsoctx_gen(Cr),
                            RxEp,
                            al_wrap((RxEp + 1)),
                            (qsoctx_cur_rx_phase(Cr) bxor 1),
                            Pn,
                            true
                        ))
                    )
            end
    end.

%% Atomically commit a verified candidate RX Key Update and respond with TX rotation when rx_epoch' > tx_epoch
%% (RFC 9001 Section 6.2), rejecting pre-confirmation KU and wiping superseded SecretSlots deterministically.
% -spec qso_ku_commit_rx_and_respond_tx_bang(qsoctx(), qsocandtoken()) -> result:result(qsoctx(), string()).
qso_ku_commit_rx_and_respond_tx_bang(Cr, Tok) ->
    case ((not al_truthy(app_1rtt_ready_p(Cr))) orelse (parse_pending_hs_sl(qsoctx_hs_state(Cr)) > 0)) of
        true -> result:err("ERR_STATE");
        false -> case ((not al_truthy(qsocandtoken_valid(Tok))) orelse
            (not (qsocandtoken_session_id(Tok) =:= qsoctx_session_id(Cr))) orelse
            (not (qsocandtoken_gen(Tok) =:= qsoctx_gen(Cr))) orelse
            (not (qsocandtoken_prev_rx_epoch(Tok) =:= qsoctx_rx_ku_epoch(Cr))) orelse
            (not (qsocandtoken_next_rx_epoch(Tok) =:= al_wrap((qsoctx_rx_ku_epoch(Cr) + 1)))) orelse
            (not (qsocandtoken_next_phase(Tok) =:= (qsoctx_cur_rx_phase(Cr) bxor 1)))) of
            true -> result:err("ERR_PROTO");
            false -> OldSl = qsoctx_opaque_handle(Cr),
            OldPrev = parse_prev_rx_sl(qsoctx_hs_state(Cr)),
            NrxEp = qsocandtoken_next_rx_epoch(Tok),
            RotTx = (NrxEp > qsoctx_tx_ku_epoch(Cr)),
            OldTx = secret_slot_slice(OldSl, 0, 32),
            OldRx = secret_slot_slice(OldSl, 32, 32),
            TxHp = secret_slot_slice(OldSl, 64, 16),
            RxHp = secret_slot_slice(OldSl, 80, 16),
            NewRx = secret_slot_hkdf_expand(1, OldRx, hkdf_label_info(32, "quic ku", ""), 32),
            NewTx = case al_truthy(RotTx) of
                true -> secret_slot_hkdf_expand(1, OldTx, hkdf_label_info(32, "quic ku", ""), 32);
                false -> OldTx
            end,
            NewSl = pack_1rtt_96(NewTx, NewRx, TxHp, RxHp),
            _W0 = wipe_sl(OldPrev),
            _W1 = case al_truthy(RotTx) of
                true -> wipe_sl(NewTx);
                false -> nil
            end,
            _W2 = wipe_sl(NewRx),
            _W3 = wipe_sl(OldTx),
            _W5 = wipe_sl(TxHp),
            _W6 = wipe_sl(RxHp),
            _W7 = wipe_sl(OldSl),
            result:ok(
                make_qsoctx(
                    qsoctx_session_id(Cr),
                    qsoctx_gen(Cr),
                    qsoctx_suite_id(Cr),
                    qsoctx_aead_limit(Cr),
                    NrxEp,
                    case al_truthy(RotTx) of
                        true -> al_wrap((qsoctx_tx_ku_epoch(Cr) + 1));
                        false -> qsoctx_tx_ku_epoch(Cr)
                    end,
                    qsocandtoken_next_phase(Tok),
                    case al_truthy(RotTx) of
                        true -> (qsoctx_cur_tx_phase(Cr) bxor 1);
                        false -> qsoctx_cur_tx_phase(Cr)
                    end,
                    true,
                    nil,
                    NewSl,
                    ("QPRV:" ++ al_str(OldRx))
                )
            )
        end
    end.

%% Trusted QuicCryptoPort adapter bridge for os_net_quic_v1 Q8-verified peer Key Update: validates all
%% epoch/phase/session/gen/trigger-pn invariants BEFORE mutating or discarding any retained QHSF Handshake
%% SecretSlot (zero stale-slot side effects on error; callers must still authenticate via qso-open-1rtt-cand).
% -spec qso_ku_commit_port_epoch_bang(qsoctx(), integer(), integer(), integer(), integer(), integer(), integer(), boolean()) -> result:result(qsoctx(), string()).
qso_ku_commit_port_epoch_bang(Cr, Sid, Gen, PrevEp, NextEp, NextPhase, TrigPn, Valid) ->
    case (not al_truthy(app_1rtt_ready_p(Cr))) of
        true -> result:err("ERR_STATE");
        false -> case ((not al_truthy(Valid)) orelse
            (TrigPn < 0) orelse
            (not (Sid =:= qsoctx_session_id(Cr))) orelse
            (not (Gen =:= qsoctx_gen(Cr))) orelse
            (not (PrevEp =:= qsoctx_rx_ku_epoch(Cr))) orelse
            (not (NextEp =:= al_wrap((qsoctx_rx_ku_epoch(Cr) + 1)))) orelse
            (not (NextPhase =:= (qsoctx_cur_rx_phase(Cr) bxor 1)))) of
            true -> result:err("ERR_PROTO");
            false -> CClean = qso_discard_hs_keys_bang(Cr),
            qso_ku_commit_rx_and_respond_tx_bang(
                CClean,
                make_qsocandtoken(Sid, Gen, PrevEp, NextEp, NextPhase, TrigPn, true)
            )
        end
    end.

%% Trusted QuicCryptoPort adapter bridge for os_net_quic_v1 Q8-confirmed local TX Key Update:
%% validates 1-RTT readiness and tx_ku_epoch == rx_ku_epoch BEFORE discarding any retained QHSF slot.
% -spec qso_ku_advance_tx_port_bang(qsoctx()) -> result:result(qsoctx(), string()).
qso_ku_advance_tx_port_bang(Cr) ->
    case ((not al_truthy(app_1rtt_ready_p(Cr))) orelse
        (not (qsoctx_tx_ku_epoch(Cr) =:= qsoctx_rx_ku_epoch(Cr)))) of
        true -> result:err("ERR_STATE");
        false -> qso_ku_advance_tx_bang(qso_discard_hs_keys_bang(Cr))
    end.

%% Locally initiate a 1-RTT TX Key Update (RFC 9001 Section 6.2): requires handshake confirmed
%% (hs keys discarded) and tx_ku_epoch == rx_ku_epoch (no unconfirmed local update in flight).
% -spec qso_ku_advance_tx_bang(qsoctx()) -> result:result(qsoctx(), string()).
qso_ku_advance_tx_bang(Cr) ->
    case ((not al_truthy(app_1rtt_ready_p(Cr))) orelse
        (parse_pending_hs_sl(qsoctx_hs_state(Cr)) > 0) orelse
        (not (qsoctx_tx_ku_epoch(Cr) =:= qsoctx_rx_ku_epoch(Cr)))) of
        true -> result:err("ERR_STATE");
        false ->
            OldSl = qsoctx_opaque_handle(Cr),
            OldTx = secret_slot_slice(OldSl, 0, 32),
            CurRx = secret_slot_slice(OldSl, 32, 32),
            TxHp = secret_slot_slice(OldSl, 64, 16),
            RxHp = secret_slot_slice(OldSl, 80, 16),
            NewTx = secret_slot_hkdf_expand(1, OldTx, hkdf_label_info(32, "quic ku", ""), 32),
            NewSl = pack_1rtt_96(NewTx, CurRx, TxHp, RxHp),
            _W1 = wipe_sl(NewTx),
            _W2 = wipe_sl(OldTx),
            _W3 = wipe_sl(CurRx),
            _W5 = wipe_sl(TxHp),
            _W6 = wipe_sl(RxHp),
            _W7 = wipe_sl(OldSl),
            result:ok(
                make_qsoctx(
                    qsoctx_session_id(Cr),
                    qsoctx_gen(Cr),
                    qsoctx_suite_id(Cr),
                    qsoctx_aead_limit(Cr),
                    qsoctx_rx_ku_epoch(Cr),
                    al_wrap((qsoctx_tx_ku_epoch(Cr) + 1)),
                    qsoctx_cur_rx_phase(Cr),
                    (qsoctx_cur_tx_phase(Cr) bxor 1),
                    qsoctx_prev_key_live(Cr),
                    nil,
                    NewSl,
                    qsoctx_hs_state(Cr)
                )
            )
    end.

%% Compute 5-byte RFC 9001 Section 5.4.3 AES-128-ECB header protection mask for space (0/1/2 RX or 10/11/12 TX).
% -spec qso_hp_mask(qsoctx(), integer(), string()) -> result:result(string(), string()).
qso_hp_mask(Cr, Space, Sample16) ->
    case (al_truthy(qsoctx_scrubbed(Cr)) orelse (not (al_len(Sample16) =:= 16))) of
        true -> result:err("ERR_STATE");
        false -> case ((Space =:= 2) orelse (Space =:= 12)) of
            true -> M = hp_from_1rtt_slice(
                qsoctx_opaque_handle(Cr),
                case (Space =:= 12) of
                    true -> 64;
                    false -> 80
                end,
                Sample16
            ),
            case (M =:= nil orelse M =:= []) of
                true -> result:err("ERR_STATE");
                false -> result:ok(M)
            end;
            false -> Hs = decode_hs_state(qsoctx_hs_state(Cr)),
            PendSl = parse_pending_hs_sl(qsoctx_hs_state(Cr)),
            case ((not (Hs =:= nil orelse Hs =:= [])) andalso ((Space =:= 0) orelse (Space =:= 10))) of
                true -> M_1 = hp_from_sec_slice(
                    hsstate_init_sl(Hs),
                    case (Space =:= 10) of
                        true -> 0;
                        false -> 32
                    end,
                    Sample16
                ),
                case (M_1 =:= nil orelse M_1 =:= []) of
                    true -> result:err("ERR_STATE");
                    false -> result:ok(M_1)
                end;
                false -> case ((not (Hs =:= nil orelse Hs =:= [])) andalso ((Space =:= 1) orelse (Space =:= 11))) of
                    true -> M_2 = hp_from_sec_slice(
                        hsstate_hs_sl(Hs),
                        case (Space =:= 11) of
                            true -> 0;
                            false -> 32
                        end,
                        Sample16
                    ),
                    case (M_2 =:= nil orelse M_2 =:= []) of
                        true -> result:err("ERR_STATE");
                        false -> result:ok(M_2)
                    end;
                    false -> case ((PendSl > 0) andalso ((Space =:= 1) orelse (Space =:= 11))) of
                        true -> M_3 = hp_from_sec_slice(
                            PendSl,
                            case (Space =:= 11) of
                                true -> 0;
                                false -> 32
                            end,
                            Sample16
                        ),
                        case (M_3 =:= nil orelse M_3 =:= []) of
                            true -> result:err("ERR_STATE");
                            false -> result:ok(M_3)
                        end;
                        false -> result:err("ERR_STATE")
                    end
                end
            end
        end
    end.

%% Empty default QsoFacts before handshake verification.
% local
% -spec empty_facts() -> qsofacts().
empty_facts() ->
    make_qsofacts(0, 0, 0, 0, 0, "", 0, 0).

%% Encode one QUIC transport parameter (id, bytes).
% local
% -spec tp_bytes(integer(), string()) -> string().
tp_bytes(Id, B) ->
    (enc_vlq(Id) ++ enc_vlq(al_len(B)) ++ B).

%% Encode one QUIC integer transport parameter.
% local
% -spec tp_int(integer(), integer()) -> string().
tp_int(Id, V) ->
    tp_bytes(Id, enc_vlq(V)).

%% Build client QUIC transport parameters carrying initial_source_connection_id and conservative limits.
% local
% -spec build_client_tp(string()) -> string().
build_client_tp(Scid) ->
    (tp_int(1, 30000) ++ tp_int(3, 1452) ++ tp_int(4, 1048576) ++ tp_int(5, 262144) ++ tp_int(6, 262144) ++ tp_int(7, 262144) ++ tp_int(8, 100) ++ tp_int(9, 100) ++ tp_int(14, 4) ++ tp_bytes(15, Scid)).

%% Decode QUIC transport parameters into (map id -> raw bytes), rejecting duplicates and truncation.
%% Parameter IDs span the full RFC 9000 62-bit VLQ range: IDs < 2^60 are stored by numeric i64 key in acc,
%% while unknown IDs in [2^60, 2^62-1] have unique 8-byte wire encodings tracked in seen-hi for exact
%% duplicate detection and skipped after checking their value length against remaining bytes (end - p).
% local
% -spec decode_tp(string(), integer(), integer(), #{integer() => string()}, #{string() => boolean()}) -> #{integer() => string()} | nil.
decode_tp(S, Off, End, Acc, SeenHi) ->
    case (Off >= End) of
        true -> Acc;
        false ->
            B0 = al_at(S, Off),
            K = (B0 bsr 6),
            case ((K =:= 3) andalso
                (al_wrap((Off + 8)) =< End) andalso
                ((al_wrap(((B0 band 63) bsl 24)) bor (al_wrap((al_at(S, al_wrap((Off + 1))) bsl 16)) bor bytes_u16be_at(S, al_wrap((Off + 2))))) > 268435455)) of
                true ->
                    RawId = al_sub(S, Off, al_wrap((Off + 8))),
                    LenR = dec_vlq(S, al_wrap((Off + 8)), End),
                    case ((LenR =:= nil orelse LenR =:= []) orelse maps:is_key(RawId, SeenHi)) of
                        true -> nil;
                        false ->
                            P = al_cdr(LenR),
                            N = al_car(LenR),
                            case ((N < 0) orelse (N > al_wrap((End - P)))) of
                                true -> nil;
                                false -> decode_tp(S, al_wrap((P + N)), End, Acc, al_put(SeenHi, RawId, true))
                            end
                    end;
                false ->
                    IdR = dec_vlq(S, Off, End),
                    case (IdR =:= nil orelse IdR =:= []) of
                        true -> nil;
                        false ->
                            LenR_1 = dec_vlq(S, al_cdr(IdR), End),
                            case (LenR_1 =:= nil orelse LenR_1 =:= []) of
                                true -> nil;
                                false ->
                                    P_1 = al_cdr(LenR_1),
                                    N_1 = al_car(LenR_1),
                                    case ((N_1 < 0) orelse (N_1 > al_wrap((End - P_1))) orelse maps:is_key(al_car(IdR), Acc)) of
                                        true -> nil;
                                        false ->
                                            decode_tp(
                                                S,
                                                al_wrap((P_1 + N_1)),
                                                End,
                                                al_put(Acc, al_car(IdR), al_sub(S, P_1, al_wrap((P_1 + N_1)))),
                                                SeenHi
                                            )
                                    end
                            end
                    end
            end
    end.

%% Decode a raw QUIC transport_parameters extension body into (map id -> raw bytes) for IDs < 2^60, or nil on truncation or duplicates.
%% Unknown IDs >= 2^60 (up to 2^62 - 1) are duplicate-checked and length-checked, then skipped rather than inserted into the map.
% -spec qso_decode_transport_params(string()) -> #{integer() => string()} | nil.
qso_decode_transport_params(S) ->
    decode_tp(S, 0, al_len(S), #{}, #{}).

%% Decode integer transport parameter or default/error (-1).
% local
% -spec tp_get_int(#{integer() => string()}, integer(), integer()) -> integer().
tp_get_int(M, Id, Dflt) ->
    case (not maps:is_key(Id, M)) of
        true -> Dflt;
        false ->
            Raw = maps:get(Id, M, nil),
            R0 = dec_vlq(Raw, 0, al_len(Raw)),
            case ((not (R0 =:= nil orelse R0 =:= [])) andalso (al_cdr(R0) =:= al_len(Raw))) of
                true -> al_car(R0);
                false -> -1
            end
    end.

%% Build TLS 1.3 QUIC ClientHello (ALPN "h3", TLS_AES_128_GCM_SHA256, X25519MLKEM768 + X25519, ext 0x0039).
% local
% -spec build_quic_ch(string(), string(), string(), integer()) -> result:result(string(), string()).
build_quic_ch(Sni, Scid, Seed32, KexPolicy) ->
    Rnd = acr_tls_crypto:hkdf_expand_label_h(32, Seed32, "qso ch random", "", 32),
    Xpk = case (KexPolicy =:= 1) of
        true -> "";
        false ->
            Xsk = acr_tls_crypto:hkdf_expand_label_h(32, Seed32, "qso x25519", "", 32),
            case crypto:x25519_base(Xsk) of
                _ -> p;
                _ -> "";
                _ -> nil
            end
    end,
    HybPk = case (KexPolicy =:= 2) of
        true -> "";
        false ->
            MlSeed = acr_tls_crypto:hkdf_expand_label_h(32, Seed32, "qso mlkem seed", "", 64),
            HybXsk = acr_tls_crypto:hkdf_expand_label_h(32, Seed32, "qso hyb x25519", "", 32),
            case crypto_mlkem:x25519_mlkem768_client_share(MlSeed, HybXsk) of
                _ -> p;
                _ -> "";
                _ -> nil
            end
    end,
    case ((not (KexPolicy =:= 1)) andalso (not (al_len(Xpk) =:= 32))) of
        true -> result:err("ERR_PROTO");
        false -> case ((KexPolicy =:= 1) andalso (not (al_len(HybPk) =:= 1216))) of
            true -> result:err("ERR_PROTO");
            false -> SniExt = case (al_len(Sni) =:= 0) of
                true -> "";
                false -> tls_ext(0, vec16((bytes_byte(0) ++ vec16(Sni))))
            end,
            AlpnExt = tls_ext(16, vec16((bytes_byte(2) ++ "h3"))),
            SvExt = tls_ext(43, (bytes_byte(2) ++ u16be(772))),
            SaExt = tls_ext(
                13,
                vec16((u16be(2055) ++ u16be(1027) ++ u16be(1283) ++ u16be(2052) ++ u16be(2308) ++ u16be(2309) ++ u16be(2310)))
            ),
            UseHyb = (al_len(HybPk) =:= 1216),
            OnlyHyb = case al_truthy(UseHyb) of true -> (KexPolicy =:= 1); false -> nil end,
            Groups = case al_truthy(OnlyHyb) of
                true -> u16be(4588);
                false -> case al_truthy(UseHyb) of
                    true -> (u16be(4588) ++ u16be(29));
                    false -> u16be(29)
                end
            end,
            Shares = case al_truthy(OnlyHyb) of
                true -> (u16be(4588) ++ vec16(HybPk));
                false -> case al_truthy(UseHyb) of
                    true -> (u16be(4588) ++ vec16(HybPk) ++ u16be(29) ++ vec16(Xpk));
                    false -> (u16be(29) ++ vec16(Xpk))
                end
            end,
            SgExt = tls_ext(10, vec16(Groups)),
            KsExt = tls_ext(51, vec16(Shares)),
            TpExt = tls_ext(57, build_client_tp(Scid)),
            Exts = (SniExt ++ AlpnExt ++ SvExt ++ SaExt ++ SgExt ++ KsExt ++ TpExt),
            Body = (u16be(771) ++ Rnd ++ bytes_byte(0) ++ vec16(u16be(4865)) ++ (bytes_byte(1) ++ bytes_byte(0)) ++ vec16(Exts)),
            result:ok(hs_wrap(1, Body))
        end
    end.

%% Parse ServerHello extensions rejecting duplicates and malformed lengths on known extensions (43, 51).
% local
% -spec parse_sh_exts(string(), integer(), integer(), #{integer() => boolean()}, integer(), integer(), string()) -> {integer(), {integer(), string()}} | nil.
parse_sh_exts(S, P, End, Seen, Ver, Grp, Sh) ->
    case (P =:= End) of
        true -> [Ver | al_cons(Grp, Sh)];
        false -> case (al_wrap((P + 4)) > End) of
            true -> nil;
            false -> Et = rd16(S, P),
            El = rd16(S, al_wrap((P + 2))),
            Vp = al_wrap((P + 4)),
            Nxt = al_wrap((Vp + El)),
            case ((Nxt > End) orelse maps:is_key(Et, Seen)) of
                true -> nil;
                false -> case (Et =:= 43) of
                    true -> case (not (El =:= 2)) of
                        true -> nil;
                        false -> parse_sh_exts(S, Nxt, End, al_put(Seen, Et, true), rd16(S, Vp), Grp, Sh)
                    end;
                    false -> case (Et =:= 51) of
                        true -> case (El < 4) of
                            true -> nil;
                            false ->
                                G = rd16(S, Vp),
                                Kl = rd16(S, al_wrap((Vp + 2))),
                                case (not (al_wrap((4 + Kl)) =:= El)) of
                                    true -> nil;
                                    false -> parse_sh_exts(S, Nxt, End, al_put(Seen, Et, true), Ver, G, al_sub(S, al_wrap((Vp + 4)), Nxt))
                                end
                        end;
                        false -> parse_sh_exts(S, Nxt, End, al_put(Seen, Et, true), Ver, Grp, Sh)
                    end
                end
            end
        end
    end.

%% Parse ServerHello body, verifying legacy_version 0x0303, 0-byte echoed session ID, TLS 1.3 (0x0304),
%% suite 0x1301, and rejecting HRR magic + RFC 8446 Section 4.1.3 downgrade sentinels.
% local
% -spec parse_sh(string()) -> {integer(), string()} | nil.
parse_sh(Body) ->
    N = al_len(Body),
    case (N < 40) of
        true -> nil;
        false ->
            Lver = rd16(Body, 0),
            Rnd = al_sub(Body, 2, 34),
            Tail8 = al_sub(Body, 26, 34),
            SidLen = al_at(Body, 34),
            P1 = al_wrap((35 + SidLen)),
            case ((not (Lver =:= 771)) orelse
                (not (SidLen =:= 0)) orelse
                (Rnd =:= hx("cf21ad74e59a6111be1d8c021e65b891c2a211167abb8c5e079e09e2c8a8339c")) orelse
                (Tail8 =:= hx("444f574e47524401")) orelse
                (Tail8 =:= hx("444f574e47524400")) orelse
                (al_wrap((P1 + 5)) > N)) of
                true -> nil;
                false ->
                    Cs = rd16(Body, P1),
                    Comp = al_at(Body, al_wrap((P1 + 2))),
                    El = rd16(Body, al_wrap((P1 + 3))),
                    case ((not (Cs =:= 4865)) orelse
                        (not (Comp =:= 0)) orelse
                        (not (al_wrap((al_wrap((P1 + 5)) + El)) =:= N))) of
                        true -> nil;
                        false ->
                            Ex = parse_sh_exts(Body, al_wrap((P1 + 5)), N, #{}, 0, 0, ""),
                            case ((Ex =:= nil orelse Ex =:= []) orelse (not (al_car(Ex) =:= 772))) of
                                true -> nil;
                                false -> al_cdr(Ex)
                            end
                    end
            end
    end.

%% Parse EncryptedExtensions rejecting duplicates and malformed ALPN lengths; returns (alpn . tp-bytes) or nil.
% local
% -spec parse_ee_loop(string(), integer(), integer(), #{integer() => boolean()}, string(), string()) -> {string(), string()} | nil.
parse_ee_loop(S, P, End, Seen, Alpn, Tp) ->
    case (P =:= End) of
        true -> al_cons(Alpn, Tp);
        false -> case (al_wrap((P + 4)) > End) of
            true -> nil;
            false -> Et = rd16(S, P),
            El = rd16(S, al_wrap((P + 2))),
            Vp = al_wrap((P + 4)),
            Nxt = al_wrap((Vp + El)),
            case ((Nxt > End) orelse maps:is_key(Et, Seen)) of
                true -> nil;
                false -> case (Et =:= 16) of
                    true -> case (El < 4) of
                        true -> nil;
                        false ->
                            Ll = rd16(S, Vp),
                            Pl = al_at(S, al_wrap((Vp + 2))),
                            case ((not (al_wrap((2 + Ll)) =:= El)) orelse (not (al_wrap((1 + Pl)) =:= Ll)) orelse (Pl =:= 0)) of
                                true -> nil;
                                false -> parse_ee_loop(S, Nxt, End, al_put(Seen, Et, true), al_sub(S, al_wrap((Vp + 3)), Nxt), Tp)
                            end
                    end;
                    false -> case (Et =:= 57) of
                        true -> parse_ee_loop(S, Nxt, End, al_put(Seen, Et, true), Alpn, al_sub(S, Vp, Nxt));
                        false -> parse_ee_loop(S, Nxt, End, al_put(Seen, Et, true), Alpn, Tp)
                    end
                end
            end
        end
    end.

%% Extract leaf DER certificate from a TLS 1.3 Certificate message body, requiring empty request context
%% (RFC 8446 Section 4.4.2) and valid CertificateEntry extensions bounds, or "".
% local
% -spec parse_cert_leaf(string()) -> string().
parse_cert_leaf(Body) ->
    N = al_len(Body),
    case ((N < 4) orelse (not (al_at(Body, 0) =:= 0))) of
        true -> "";
        false ->
            Clen = rd24(Body, 1),
            case ((not (al_wrap((4 + Clen)) =:= N)) orelse (Clen < 5)) of
                true -> "";
                false ->
                    Dlen = rd24(Body, 4),
                    case ((Dlen =< 0) orelse (al_wrap((9 + Dlen)) > N)) of
                        true -> "";
                        false ->
                            Elen = rd16(Body, al_wrap((7 + Dlen))),
                            case (al_wrap((al_wrap((9 + Dlen)) + Elen)) > N) of
                                true -> "";
                                false -> al_sub(Body, 7, al_wrap((7 + Dlen)))
                            end
                    end
            end
    end.

%% True iff pins contains a 32-byte match for either SHA-256(spki-der) or raw 32-byte Ed25519 leaf pubkey.
% local
% -spec pin_matches_p(list(string()), string(), string()) -> boolean().
pin_matches_p(Pins, SpkiPin, RawEd) ->
    case (Pins =:= nil orelse Pins =:= []) of
        true -> nil;
        false -> case ((al_len(al_car(Pins)) =:= 32) andalso
            (al_truthy(crypto:ct_eq(al_car(Pins), SpkiPin)) orelse
                ((al_len(RawEd) =:= 32) andalso al_truthy(crypto:ct_eq(al_car(Pins), RawEd))))) of
            true -> true;
            false -> pin_matches_p(al_cdr(Pins), SpkiPin, RawEd)
        end
    end.

%% Verify TLS 1.3 CertificateVerify signature over transcript hash th using parsed leaf cert public key.
% local
% -spec verify_leaf_cv(x509_ext:x509cert(), integer(), string(), string()) -> boolean().
verify_leaf_cv(Cert, Scheme, Sig, Th) ->
    Msg = (zbytes(0) ++ "                                                                " ++ "TLS 1.3, server CertificateVerify" ++ bytes_byte(0) ++ Th),
    Pub = x509_ext:x509cert_spki(Cert),
    Salg = case (Scheme =:= 2055) of
        true -> x509_ext:make_sigalg("1.3.101.112", ed25519, nil);
        false -> case (Scheme =:= 1027) of
            true -> x509_ext:make_sigalg("1.2.840.10045.4.3.2", 'ecdsa-sha256', nil);
            false -> case (Scheme =:= 1283) of
                true -> x509_ext:make_sigalg("1.2.840.10045.4.3.3", 'ecdsa-sha384', nil);
                false -> case (Scheme =:= 2052) of
                    true -> x509_ext:make_sigalg(
                        "1.2.840.113549.1.1.10",
                        'rsa-pss',
                        x509_ext:make_pssparams(sha256, sha256, 32)
                    );
                    false -> case (Scheme =:= 2308) of
                        true -> x509_ext:make_sigalg("2.16.840.1.101.3.4.3.17", mldsa44, nil);
                        false -> case (Scheme =:= 2309) of
                            true -> x509_ext:make_sigalg("2.16.840.1.101.3.4.3.18", mldsa65, nil);
                            false -> case (Scheme =:= 2310) of
                                true -> x509_ext:make_sigalg("2.16.840.1.101.3.4.3.19", mldsa87, nil);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end,
    case (Salg =:= nil orelse Salg =:= []) of
        true -> nil;
        false ->
            case x509_verify:x509_verify_signature(Msg, Salg, Sig, Pub, 2048, nil) of
                _ -> ok;
                _ -> nil;
                _ -> nil
            end
    end.

%% Walk TLS 1.3 Handshake flight messages (EE, Certificate, CertificateVerify, Finished) from buf.
% local
% -spec parse_hs_flight(string(), integer(), integer(), list({integer(), {string(), string()}})) -> result:result({list({integer(), {string(), string()}}), string()}, string()).
parse_hs_flight(Buf, P, N, Acc) ->
    case (al_wrap((N - P)) < 4) of
        true -> result:ok(al_cons(lists:reverse(Acc), al_sub(Buf, P, N)));
        false ->
            Mt = al_at(Buf, P),
            Ml = rd24(Buf, al_wrap((P + 1))),
            case (Ml > max_hs_buf()) of
                true -> result:err("ERR_PROTO");
                false -> case (al_wrap((al_wrap((P + 4)) + Ml)) > N) of
                    true -> result:ok(al_cons(lists:reverse(Acc), al_sub(Buf, P, N)));
                    false -> End = al_wrap((al_wrap((P + 4)) + Ml)),
                    parse_hs_flight(
                        Buf,
                        End,
                        N,
                        al_cons([Mt | al_cons(al_sub(Buf, al_wrap((P + 4)), End), al_sub(Buf, P, End))], Acc)
                    )
                end
            end
    end.

%% Complete Handshake flight verification (EE + Cert + CV + Fin), derive 1-RTT 128 B SecretSlot,
%% wipe handshake SecretSlots, clear hs-state == "", and return Client Finished in tx-crypto-hs.
% local
% -spec finish_hs_flight(qsoctx(), hsstate(), list({integer(), {string(), string()}}), qsopolicy()) -> result:result({qsoctx(), qsotlsstep()}, string()).
finish_hs_flight(Cr, Hs, Msgs, Pol) ->
    case (not (al_len(Msgs) =:= 4)) of
        true -> result:err("ERR_PROTO");
        false ->
            MEe = al_nth(0, Msgs),
            MCt = al_nth(1, Msgs),
            MCv = al_nth(2, Msgs),
            MFn = al_nth(3, Msgs),
            case (not ((al_car(MEe) =:= 8) andalso
                (al_car(MCt) =:= 11) andalso
                (al_car(MCv) =:= 15) andalso
                (al_car(MFn) =:= 20))) of
                true -> result:err("ERR_PROTO");
                false ->
                    EeB = al_car(al_cdr(MEe)),
                    EeR = case ((al_len(EeB) >= 2) andalso (al_wrap((2 + rd16(EeB, 0))) =:= al_len(EeB))) of
                        true -> parse_ee_loop(EeB, 2, al_len(EeB), #{}, "", "");
                        false -> nil
                    end,
                    Tpm = case (EeR =:= nil orelse EeR =:= []) of
                        true -> nil;
                        false -> qso_decode_transport_params(al_cdr(EeR))
                    end,
                    case ((EeR =:= nil orelse EeR =:= []) orelse
                        (Tpm =:= nil orelse Tpm =:= []) orelse
                        (al_len(al_cdr(EeR)) =:= 0)) of
                        true -> result:err("ERR_PROTO");
                        false ->
                            Alpn = al_car(EeR),
                            TpOdcid = al_map_get_or(Tpm, 0, ""),
                            TpIscid = al_map_get_or(Tpm, 15, ""),
                            TpMd = tp_get_int(Tpm, 4, 0),
                            TpSdBl = tp_get_int(Tpm, 5, 0),
                            TpSdBr = tp_get_int(Tpm, 6, 0),
                            TpSdU = tp_get_int(Tpm, 7, 0),
                            TpMb = tp_get_int(Tpm, 8, 0),
                            TpMu = tp_get_int(Tpm, 9, 0),
                            TpAde = tp_get_int(Tpm, 10, 3),
                            TpMad = tp_get_int(Tpm, 11, 25),
                            TpAcl = tp_get_int(Tpm, 14, 2),
                            TpMigBad = (maps:is_key(12, Tpm) andalso (not (al_len(maps:get(12, Tpm, nil)) =:= 0))),
                            Rtok = al_map_get_or(Tpm, 2, ""),
                            TpOk = case (Alpn =:= "h3") of
                                true ->
                                    case maps:is_key(0, Tpm) of
                                        true ->
                                            case al_truthy(crypto:ct_eq(TpOdcid, hsstate_orig_dcid(Hs))) of
                                                true ->
                                                    (maps:is_key(15, Tpm) andalso
                                                        (al_len(TpIscid) > 0) andalso
                                                        (al_len(TpIscid) =< 20) andalso
                                                        ((not maps:is_key(2, Tpm)) orelse (al_len(Rtok) =:= 16)) andalso
                                                        (not al_truthy(TpMigBad)) andalso
                                                        (TpMd >= 0) andalso
                                                        (TpSdBl >= 0) andalso
                                                        (TpSdBr >= 0) andalso
                                                        (TpSdU >= 0) andalso
                                                        (TpMb >= 0) andalso
                                                        (TpMu >= 0) andalso
                                                        (TpAde >= 0) andalso
                                                        (TpAde =< 20) andalso
                                                        (TpMad >= 0) andalso
                                                        (TpMad < 16384) andalso
                                                        (TpAcl >= 2));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            LeafDer = parse_cert_leaf(al_car(al_cdr(MCt))),
                            CertR = case (al_truthy(TpOk) andalso (al_len(LeafDer) > 0)) of
                                true -> x509:x509_parse_der(LeafDer);
                                false -> result:err("bad")
                            end,
                            CvB = al_car(al_cdr(MCv)),
                            TrEe = (hsstate_transcript(Hs) ++ al_cdr(al_cdr(MEe))),
                            TrCt = (TrEe ++ al_cdr(al_cdr(MCt))),
                            TrCv = (TrCt ++ al_cdr(al_cdr(MCv))),
                            TrSf = (TrCv ++ al_cdr(al_cdr(MFn))),
                            case CertR of
                                _ -> result:err("ERR_PROTO");
                                _ -> case ((al_len(CvB) < 4) orelse (not (al_wrap((4 + rd16(CvB, 2))) =:= al_len(CvB)))) of
                                    true -> result:err("ERR_PROTO");
                                    false ->
                                        CvOk = verify_leaf_cv(cert, rd16(CvB, 0), al_sub(CvB, 4, al_len(CvB)), crypto:sha256(TrCt)),
                                        HasSni = (al_len(qsopolicy_sni(Pol)) > 0),
                                        SanOk = case al_truthy(HasSni) of
                                            true ->
                                                case x509_ext:x509_verify_host(cert, qsopolicy_sni(Pol), true) of
                                                    _ -> ok;
                                                    _ -> nil;
                                                    _ -> nil
                                                end;
                                            false -> nil
                                        end,
                                        SpkiPin = crypto:sha256(x509_ext:x509cert_spki_der(cert)),
                                        RawEd = case x509_ext:x509cert_spki(cert) of
                                            _ -> pk;
                                            _ -> ""
                                        end,
                                        PinOk = pin_matches_p(qsopolicy_pins(Pol), SpkiPin, RawEd),
                                        SfinRaw = al_car(al_cdr(MFn)),
                                        FinOk = case (not (al_len(SfinRaw) =:= 32)) of
                                            true -> nil;
                                            false ->
                                                SHsSl = secret_slot_slice(hsstate_hs_sl(Hs), 32, 32),
                                                FkSSl = secret_slot_hkdf_expand(1, SHsSl, hkdf_label_info(32, "finished", ""), 32),
                                                ExpSfinSl = secret_slot_hmac_into(1, FkSSl, crypto:sha256(TrCv)),
                                                GotSfinSl = secret_slot_from_bytes(SfinRaw),
                                                EqOk = secret_slot_ct_eq(ExpSfinSl, GotSfinSl),
                                                _Wf1 = wipe_sl(SHsSl),
                                                _Wf2 = wipe_sl(FkSSl),
                                                _Wf3 = wipe_sl(ExpSfinSl),
                                                _Wf4 = wipe_sl(GotSfinSl),
                                                EqOk
                                        end,
                                        case ((not al_truthy(CvOk)) orelse (not al_truthy(FinOk))) of
                                            true -> result:err("ERR_PROTO");
                                            false -> case ((not al_truthy(SanOk)) orelse (not al_truthy(PinOk))) of
                                                true -> result:err("ERR_RIGHTS");
                                                false -> HsSecSl = hsstate_hs_sec_sl(Hs),
                                                DSl = secret_slot_hkdf_expand(1, HsSecSl, hkdf_label_info(32, "derived", crypto:sha256("")), 32),
                                                MasterSl = secret_slot_hmac_into(1, DSl, zbytes(32)),
                                                ThSf = crypto:sha256(TrSf),
                                                CApSl = secret_slot_hkdf_expand(1, MasterSl, hkdf_label_info(32, "c ap traffic", ThSf), 32),
                                                SApSl = secret_slot_hkdf_expand(1, MasterSl, hkdf_label_info(32, "s ap traffic", ThSf), 32),
                                                TxHpSl = secret_slot_hkdf_expand(1, CApSl, hkdf_label_info(16, "quic hp", ""), 16),
                                                RxHpSl = secret_slot_hkdf_expand(1, SApSl, hkdf_label_info(16, "quic hp", ""), 16),
                                                Slot96 = pack_1rtt_96(CApSl, SApSl, TxHpSl, RxHpSl),
                                                FkC = secret_slot_aead_open(2, hsstate_wrap_sl(Hs), zbytes(12), "qso-fkc", hsstate_wrapped_fkc(Hs)),
                                                CfinVd = case ((not (FkC =:= nil orelse FkC =:= [])) andalso (al_len(FkC) =:= 32)) of
                                                    true -> crypto:hmac_sha256(FkC, ThSf);
                                                    false -> ""
                                                end,
                                                _Wm1 = wipe_sl(DSl),
                                                _Wm2 = wipe_sl(MasterSl),
                                                _Wm3 = wipe_sl(CApSl),
                                                _Wm4 = wipe_sl(SApSl),
                                                _Wm6 = wipe_sl(TxHpSl),
                                                _Wm7 = wipe_sl(RxHpSl),
                                                _Wi = wipe_sl(hsstate_init_sl(Hs)),
                                                _Ww = wipe_sl(hsstate_wrap_sl(Hs)),
                                                _Ws = wipe_sl(hsstate_hs_sec_sl(Hs)),
                                                HybBit = case (hsstate_stage(Hs) =:= 2) of
                                                    true -> 1;
                                                    false -> 0
                                                end,
                                                case (not (al_len(CfinVd) =:= 32)) of
                                                    true ->
                                                        wipe_sl(hsstate_hs_sl(Hs)),
                                                        wipe_sl(Slot96),
                                                        result:err("ERR_STATE");
                                                    false ->
                                                        CfinMsg = hs_wrap(20, CfinVd),
                                                        Cr2 = make_qsoctx(
                                                            qsoctx_session_id(Cr),
                                                            qsoctx_gen(Cr),
                                                            qso_suite_gcm128(),
                                                            qsoctx_aead_limit(Cr),
                                                            0,
                                                            0,
                                                            0,
                                                            0,
                                                            nil,
                                                            nil,
                                                            Slot96,
                                                            ("QHSF:" ++ al_str(hsstate_hs_sl(Hs)))
                                                        ),
                                                        Facts = make_qsofacts(
                                                            772,
                                                            0,
                                                            case al_truthy(SanOk) of
                                                                true -> 1;
                                                                false -> 0
                                                            end,
                                                            case al_truthy(PinOk) of
                                                                true -> 1;
                                                                false -> 0
                                                            end,
                                                            HybBit,
                                                            Alpn,
                                                            0,
                                                            1
                                                        ),
                                                        Step = make_qsotlsstep(
                                                            "",
                                                            CfinMsg,
                                                            true,
                                                            true,
                                                            true,
                                                            Alpn,
                                                            TpIscid,
                                                            TpOdcid,
                                                            al_map_get_or(Tpm, 16, ""),
                                                            TpMd,
                                                            TpSdBr,
                                                            TpMb,
                                                            TpMu,
                                                            Rtok,
                                                            Facts
                                                        ),
                                                        result:ok(al_cons(Cr2, Step))
                                                end
                                            end
                                        end
                                end;
                                _ -> nil
                            end
                    end
            end
    end.

%% Execute one pure TLS-over-QUIC 1.3 handshake step (Initial CH/SH with fragmented SH buffering, or
%% Handshake EE+Cert+CV+Fin). Requires a 32-byte eph-seed32 during Stages 0 and 1.
% -spec qso_tls_step(qsoctx(), integer(), string(), qsopolicy(), string()) -> result:result({qsoctx(), qsotlsstep()}, string()).
qso_tls_step(Cr, Space, InCrypto, Pol, EphSeed32) ->
    Hs = decode_hs_state(qsoctx_hs_state(Cr)),
    case (al_truthy(qsoctx_scrubbed(Cr)) orelse (Hs =:= nil orelse Hs =:= [])) of
        true -> result:err("ERR_STATE");
        false -> case ((hsstate_stage(Hs) =:= 0) andalso
            (Space =:= qso_space_initial()) andalso
            (al_len(InCrypto) =:= 0)) of
            true -> case (not (al_len(EphSeed32) =:= 32)) of
                true -> result:err("ERR_ARG");
                false ->
                    case build_quic_ch(qsopolicy_sni(Pol), hsstate_client_scid(Hs), EphSeed32, qsopolicy_kex_policy(Pol)) of
                        _ -> result:err(e);
                        _ -> Hs2 = make_hsstate(
                            1,
                            hsstate_init_sl(Hs),
                            0,
                            hsstate_wrap_sl(Hs),
                            0,
                            hsstate_client_scid(Hs),
                            hsstate_orig_dcid(Hs),
                            ch,
                            "",
                            ""
                        ),
                        Cr2 = make_qsoctx(
                            qsoctx_session_id(Cr),
                            qsoctx_gen(Cr),
                            qsoctx_suite_id(Cr),
                            qsoctx_aead_limit(Cr),
                            0,
                            0,
                            0,
                            0,
                            nil,
                            nil,
                            hsstate_init_sl(Hs),
                            encode_hs_state(Hs2)
                        ),
                        St0 = make_qsotlsstep(ch, "", nil, nil, nil, "", "", "", "", 0, 0, 0, 0, "", empty_facts()),
                        result:ok(al_cons(Cr2, St0));
                        _ -> nil
                    end
            end;
            false -> case ((hsstate_stage(Hs) =:= 1) andalso (Space =:= qso_space_initial())) of
                true -> Shbuf = (hsstate_hs_buf(Hs) ++ InCrypto),
                case (not (al_len(EphSeed32) =:= 32)) of
                    true -> result:err("ERR_ARG");
                    false -> case (al_len(Shbuf) > max_hs_buf()) of
                        true -> result:err("ERR_PROTO");
                        false -> case (al_len(Shbuf) < 4) of
                            true -> Hs2_1 = make_hsstate(
                                1,
                                hsstate_init_sl(Hs),
                                0,
                                hsstate_wrap_sl(Hs),
                                0,
                                hsstate_client_scid(Hs),
                                hsstate_orig_dcid(Hs),
                                hsstate_transcript(Hs),
                                Shbuf,
                                ""
                            ),
                            Cr2_1 = make_qsoctx(
                                qsoctx_session_id(Cr),
                                qsoctx_gen(Cr),
                                qsoctx_suite_id(Cr),
                                qsoctx_aead_limit(Cr),
                                0,
                                0,
                                0,
                                0,
                                nil,
                                nil,
                                hsstate_init_sl(Hs),
                                encode_hs_state(Hs2_1)
                            ),
                            result:ok(al_cons(Cr2_1, make_qsotlsstep("", "", nil, nil, nil, "", "", "", "", 0, 0, 0, 0, "", empty_facts())));
                            false -> Mt = al_at(Shbuf, 0),
                            Ml = rd24(Shbuf, 1),
                            case ((not (Mt =:= 2)) orelse (Ml > max_hs_buf())) of
                                true -> result:err("ERR_PROTO");
                                false -> case (al_len(Shbuf) < al_wrap((4 + Ml))) of
                                    true -> Hs2_2 = make_hsstate(
                                        1,
                                        hsstate_init_sl(Hs),
                                        0,
                                        hsstate_wrap_sl(Hs),
                                        0,
                                        hsstate_client_scid(Hs),
                                        hsstate_orig_dcid(Hs),
                                        hsstate_transcript(Hs),
                                        Shbuf,
                                        ""
                                    ),
                                    Cr2_2 = make_qsoctx(
                                        qsoctx_session_id(Cr),
                                        qsoctx_gen(Cr),
                                        qsoctx_suite_id(Cr),
                                        qsoctx_aead_limit(Cr),
                                        0,
                                        0,
                                        0,
                                        0,
                                        nil,
                                        nil,
                                        hsstate_init_sl(Hs),
                                        encode_hs_state(Hs2_2)
                                    ),
                                    result:ok(al_cons(Cr2_2, make_qsotlsstep("", "", nil, nil, nil, "", "", "", "", 0, 0, 0, 0, "", empty_facts())));
                                    false -> case (not (al_wrap((4 + Ml)) =:= al_len(Shbuf))) of
                                        true -> result:err("ERR_PROTO");
                                        false -> Sh = parse_sh(al_sub(Shbuf, 4, al_len(Shbuf))),
                                        case (Sh =:= nil orelse Sh =:= []) of
                                            true -> result:err("ERR_PROTO");
                                            false ->
                                                Grp = al_car(Sh),
                                                PeerShare = al_cdr(Sh),
                                                IsHyb = (Grp =:= 4588),
                                                PolOk = case (qsopolicy_kex_policy(Pol) =:= 1) of
                                                    true -> IsHyb;
                                                    false -> case (qsopolicy_kex_policy(Pol) =:= 2) of
                                                        true -> (Grp =:= 29);
                                                        false -> case IsHyb of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Grp =:= 29) end
                                                    end
                                                end,
                                                Ss = case (not al_truthy(PolOk)) of
                                                    true -> "";
                                                    false -> case (al_truthy(IsHyb) andalso (al_len(PeerShare) =:= 1120)) of
                                                        true -> MlSeed = acr_tls_crypto:hkdf_expand_label_h(32, EphSeed32, "qso mlkem seed", "", 64),
                                                        Hxsk = acr_tls_crypto:hkdf_expand_label_h(32, EphSeed32, "qso hyb x25519", "", 32),
                                                        case crypto_mlkem:x25519_mlkem768_client_decaps(MlSeed, Hxsk, PeerShare) of
                                                            _ -> s;
                                                            _ -> "";
                                                            _ -> nil
                                                        end;
                                                        false -> case ((Grp =:= 29) andalso (al_len(PeerShare) =:= 32)) of
                                                            true -> Xsk = acr_tls_crypto:hkdf_expand_label_h(32, EphSeed32, "qso x25519", "", 32),
                                                            case crypto:x25519(Xsk, PeerShare) of
                                                                _ -> s;
                                                                _ -> "";
                                                                _ -> nil
                                                            end;
                                                            false -> ""
                                                        end
                                                    end
                                                end,
                                                case (al_len(Ss) =:= 0) of
                                                    true -> result:err("ERR_PROTO");
                                                    false ->
                                                        Tr = (hsstate_transcript(Hs) ++ Shbuf),
                                                        Th = crypto:sha256(Tr),
                                                        Early = crypto:hkdf_extract(zbytes(32), zbytes(32)),
                                                        D0 = acr_tls_crypto:derive_secret_h(32, Early, "derived", ""),
                                                        HsSecRaw = crypto:hkdf_extract(D0, Ss),
                                                        HsSecSl = secret_slot_from_bytes(HsSecRaw),
                                                        CHsRaw = acr_tls_crypto:hkdf_expand_label_h(32, HsSecRaw, "c hs traffic", Th, 32),
                                                        FkCRaw = acr_tls_crypto:hkdf_expand_label_h(32, CHsRaw, "finished", "", 32),
                                                        WrappedFkc = secret_slot_aead_seal(2, hsstate_wrap_sl(Hs), zbytes(12), "qso-fkc", FkCRaw),
                                                        CHsSl = secret_slot_hkdf_expand(1, HsSecSl, hkdf_label_info(32, "c hs traffic", Th), 32),
                                                        SHsSl = secret_slot_hkdf_expand(1, HsSecSl, hkdf_label_info(32, "s hs traffic", Th), 32),
                                                        HsPairSl = secret_slot_concat(CHsSl, SHsSl),
                                                        _W1 = wipe_sl(CHsSl),
                                                        _W2 = wipe_sl(SHsSl),
                                                        Hs2_3 = make_hsstate(
                                                            case al_truthy(IsHyb) of
                                                                true -> 2;
                                                                false -> 3
                                                            end,
                                                            hsstate_init_sl(Hs),
                                                            HsPairSl,
                                                            hsstate_wrap_sl(Hs),
                                                            HsSecSl,
                                                            hsstate_client_scid(Hs),
                                                            hsstate_orig_dcid(Hs),
                                                            Tr,
                                                            "",
                                                            WrappedFkc
                                                        ),
                                                        Cr2_3 = make_qsoctx(
                                                            qsoctx_session_id(Cr),
                                                            qsoctx_gen(Cr),
                                                            qsoctx_suite_id(Cr),
                                                            qsoctx_aead_limit(Cr),
                                                            0,
                                                            0,
                                                            0,
                                                            0,
                                                            nil,
                                                            nil,
                                                            HsPairSl,
                                                            encode_hs_state(Hs2_3)
                                                        ),
                                                        St1 = make_qsotlsstep("", "", true, nil, nil, "", "", "", "", 0, 0, 0, 0, "", empty_facts()),
                                                        result:ok(al_cons(Cr2_3, St1))
                                                end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case (((hsstate_stage(Hs) =:= 2) orelse (hsstate_stage(Hs) =:= 3)) andalso
                    (Space =:= qso_space_handshake())) of
                    true -> Nbuf = (hsstate_hs_buf(Hs) ++ InCrypto),
                    case (al_len(Nbuf) > max_hs_buf()) of
                        true -> result:err("ERR_PROTO");
                        false ->
                            case parse_hs_flight(Nbuf, 0, al_len(Nbuf), nil) of
                                _ -> result:err(e);
                                _ -> Msgs = al_car(pr),
                                Rem = al_cdr(pr),
                                case (al_len(Msgs) < 4) of
                                    true -> Hs2_4 = make_hsstate(
                                        hsstate_stage(Hs),
                                        hsstate_init_sl(Hs),
                                        hsstate_hs_sl(Hs),
                                        hsstate_wrap_sl(Hs),
                                        hsstate_hs_sec_sl(Hs),
                                        hsstate_client_scid(Hs),
                                        hsstate_orig_dcid(Hs),
                                        hsstate_transcript(Hs),
                                        Nbuf,
                                        hsstate_wrapped_fkc(Hs)
                                    ),
                                    Cr2_4 = make_qsoctx(
                                        qsoctx_session_id(Cr),
                                        qsoctx_gen(Cr),
                                        qsoctx_suite_id(Cr),
                                        qsoctx_aead_limit(Cr),
                                        0,
                                        0,
                                        0,
                                        0,
                                        nil,
                                        nil,
                                        qsoctx_opaque_handle(Cr),
                                        encode_hs_state(Hs2_4)
                                    ),
                                    result:ok(al_cons(Cr2_4, make_qsotlsstep("", "", true, nil, nil, "", "", "", "", 0, 0, 0, 0, "", empty_facts())));
                                    false -> case (al_len(Rem) > 0) of
                                        true -> result:err("ERR_PROTO");
                                        false -> finish_hs_flight(Cr, Hs, Msgs, Pol)
                                    end
                                end;
                                _ -> nil
                            end
                    end;
                    false -> result:err("ERR_STATE")
                end
            end
        end
    end.

%% Extract client key share (group . share-bytes) from a ClientHello built by build-quic-ch.
% local
% -spec find_ch_share(string(), integer(), integer()) -> {integer(), string()} | nil.
find_ch_share(S, P, End) ->
    case (al_wrap((P + 4)) > End) of
        true -> nil;
        false ->
            Et = rd16(S, P),
            El = rd16(S, al_wrap((P + 2))),
            Vp = al_wrap((P + 4)),
            Nxt = al_wrap((Vp + El)),
            case (Nxt > End) of
                true -> nil;
                false -> case ((Et =:= 51) andalso (El >= 6)) of
                    true -> G = rd16(S, al_wrap((Vp + 2))),
                    Kl = rd16(S, al_wrap((Vp + 4))),
                    case (al_wrap((al_wrap((Vp + 6)) + Kl)) > Nxt) of
                        true -> nil;
                        false -> al_cons(G, al_sub(S, al_wrap((Vp + 6)), al_wrap((al_wrap((Vp + 6)) + Kl))))
                    end;
                    false -> find_ch_share(S, Nxt, End)
                end
            end
    end.

%% Build a complete RFC 9001 server handshake flight (SH + EE/Cert/CV/Fin) + server SecretSlots
%% answering client-ch for sni, orig-dcid, srv-scid, retry-scid ("" if no Retry), and 16-byte reset-token.
% -spec qso_build_server_flight(string(), string(), string(), string(), string(), string(), string()) -> result:result(qsosrvflight(), string()).
qso_build_server_flight(ClientCh, Sni, OrigDcid, SrvScid, RetryScid, ResetTok16, SrvSeed32) ->
    case ((al_len(ClientCh) < 45) orelse (not (al_len(SrvSeed32) =:= 32))) of
        true -> result:err("ERR_ARG");
        false ->
            ChB = al_sub(ClientCh, 4, al_len(ClientCh)),
            P1 = al_wrap((35 + al_at(ChB, 34))),
            P2 = al_wrap((al_wrap((P1 + 2)) + rd16(ChB, P1))),
            P3 = al_wrap((al_wrap((P2 + 1)) + al_at(ChB, P2))),
            ExEnd = al_wrap((al_wrap((P3 + 2)) + rd16(ChB, P3))),
            Ks = case (ExEnd =< al_len(ChB)) of
                true -> find_ch_share(ChB, al_wrap((P3 + 2)), ExEnd);
                false -> nil
            end,
            case (Ks =:= nil orelse Ks =:= []) of
                true -> result:err("ERR_PROTO");
                false ->
                    Grp = al_car(Ks),
                    CliPub = al_cdr(Ks),
                    KexR = case (Grp =:= 4588) of
                        true ->
                            case crypto_mlkem:x25519_mlkem768_server_encaps(
    CliPub,
    acr_tls_crypto:hkdf_expand_label_h(32, SrvSeed32, "qso srv m", "", 32),
    acr_tls_crypto:hkdf_expand_label_h(32, SrvSeed32, "qso srv hyb x", "", 32)
) of
                                _ -> al_cons(crypto_mlkem:kemenc_ct(e), crypto_mlkem:kemenc_ss(e));
                                _ -> al_cons("", "");
                                _ -> nil
                            end;
                        false ->
                            Xsk = acr_tls_crypto:hkdf_expand_label_h(32, SrvSeed32, "qso srv x", "", 32),
                            case crypto:x25519(Xsk, CliPub) of
                                _ -> case crypto:x25519_base(Xsk) of
                                    _ -> al_cons(pk, ss);
                                    _ -> al_cons("", "");
                                    _ -> nil
                                end;
                                _ -> al_cons("", "");
                                _ -> nil
                            end
                    end,
                    SrvShare = al_car(KexR),
                    Ss = al_cdr(KexR),
                    case (al_len(Ss) =:= 0) of
                        true -> result:err("ERR_PROTO");
                        false ->
                            Srnd = acr_tls_crypto:hkdf_expand_label_h(32, SrvSeed32, "qso sh rnd", "", 32),
                            ShExts = (tls_ext(43, u16be(772)) ++ tls_ext(51, (u16be(Grp) ++ vec16(SrvShare)))),
                            Sh = hs_wrap(2, (u16be(771) ++ Srnd ++ bytes_byte(0) ++ u16be(4865) ++ bytes_byte(0) ++ vec16(ShExts))),
                            TrSh = (ClientCh ++ Sh),
                            ThSh = crypto:sha256(TrSh),
                            Early = crypto:hkdf_extract(zbytes(32), zbytes(32)),
                            D0 = acr_tls_crypto:derive_secret_h(32, Early, "derived", ""),
                            HsSec = crypto:hkdf_extract(D0, Ss),
                            CHs = acr_tls_crypto:hkdf_expand_label_h(32, HsSec, "c hs traffic", ThSh, 32),
                            SHs = acr_tls_crypto:hkdf_expand_label_h(32, HsSec, "s hs traffic", ThSh, 32),
                            EdSeed = acr_tls_crypto:hkdf_expand_label_h(32, SrvSeed32, "qso leaf ed25519", "", 32),
                            EdPub = case crypto:ed25519_public_key(EdSeed) of
                                _ -> p;
                                _ -> "";
                                _ -> nil
                            end,
                            Dn = [al_cons("CN", Sni)],
                            Spec = x509:make_certbuildspec(
                                1,
                                Dn,
                                Dn,
                                1700000000,
                                1900000000,
                                nil,
                                nil,
                                0,
                                x509_ext:ku_digital_signature(),
                                [x509_ext:oid_eku_server_auth()],
                                [Sni],
                                nil,
                                nil,
                                nil,
                                nil,
                                nil,
                                nil,
                                nil
                            ),
                            LeafDer = case x509:x509_build_cert(Spec, x509_ext:pked25519(EdPub), x509:prived25519(EdSeed, EdPub)) of
                                _ -> d;
                                _ -> "";
                                _ -> nil
                            end,
                            LeafCert = case x509:x509_parse_der(LeafDer) of
                                _ -> ct;
                                _ -> error(e);
                                _ -> nil
                            end,
                            LeafPin = crypto:sha256(x509_ext:x509cert_spki_der(LeafCert)),
                            SrvTp = (tp_bytes(0, OrigDcid) ++ case (al_len(ResetTok16) =:= 16) of
    true -> tp_bytes(2, ResetTok16);
    false -> ""
end ++ tp_int(4, 1048576) ++ tp_int(5, 262144) ++ tp_int(6, 262144) ++ tp_int(7, 262144) ++ tp_int(8, 100) ++ tp_int(9, 100) ++ tp_bytes(15, SrvScid) ++ case (al_len(RetryScid) > 0) of
    true -> tp_bytes(16, RetryScid);
    false -> ""
end),
                            Ee = hs_wrap(8, vec16((tls_ext(16, vec16((bytes_byte(2) ++ "h3"))) ++ tls_ext(57, SrvTp)))),
                            CertMsg = hs_wrap(11, (bytes_byte(0) ++ vec24((vec24(LeafDer) ++ u16be(0))))),
                            TrCt = (TrSh ++ Ee ++ CertMsg),
                            CvMsgBytes = ("                                                                " ++ "TLS 1.3, server CertificateVerify" ++ bytes_byte(0) ++ crypto:sha256(TrCt)),
                            CvSig = case crypto:ed25519_sign(EdSeed, CvMsgBytes) of
                                _ -> sg;
                                _ -> "";
                                _ -> nil
                            end,
                            Cv = hs_wrap(15, (u16be(2055) ++ vec16(CvSig))),
                            TrCv = (TrCt ++ Cv),
                            Sfin = hs_wrap(20, acr_tls_crypto:tls13_finished_verify(SHs, crypto:sha256(TrCv))),
                            TrSf = (TrCv ++ Sfin),
                            ThSf = crypto:sha256(TrSf),
                            D1 = acr_tls_crypto:derive_secret_h(32, HsSec, "derived", ""),
                            Master = crypto:hkdf_extract(D1, zbytes(32)),
                            CAp = acr_tls_crypto:hkdf_expand_label_h(32, Master, "c ap traffic", ThSf, 32),
                            SAp = acr_tls_crypto:hkdf_expand_label_h(32, Master, "s ap traffic", ThSf, 32),
                            SApSl = secret_slot_from_bytes(SAp),
                            CApSl = secret_slot_from_bytes(CAp),
                            TxHp = secret_slot_hkdf_expand(1, SApSl, hkdf_label_info(16, "quic hp", ""), 16),
                            RxHp = secret_slot_hkdf_expand(1, CApSl, hkdf_label_info(16, "quic hp", ""), 16),
                            SrvAppSl = pack_1rtt_96(SApSl, CApSl, TxHp, RxHp),
                            SrvInitSl = derive_initial_pair_slot(OrigDcid),
                            CHsSl = secret_slot_from_bytes(CHs),
                            SHsSl = secret_slot_from_bytes(SHs),
                            SrvHsSl = secret_slot_concat(CHsSl, SHsSl),
                            _W1 = wipe_sl(SApSl),
                            _W2 = wipe_sl(CApSl),
                            _W4 = wipe_sl(TxHp),
                            _W5 = wipe_sl(RxHp),
                            _W6 = wipe_sl(CHsSl),
                            _W7 = wipe_sl(SHsSl),
                            result:ok(make_qsosrvflight(Sh, (Ee ++ CertMsg ++ Cv ++ Sfin), SrvInitSl, SrvHsSl, SrvAppSl, LeafPin, EdPub))
                    end
            end
    end.

%% Server-side 1-RTT seal using server 96 B SecretSlot ([0..32) = s_ap).
% -spec qso_srv_seal_1rtt(integer(), integer(), string(), string()) -> string() | nil.
qso_srv_seal_1rtt(SrvAppSl, Pn, Hdr, Pt) ->
    seal_from_sec_slice(SrvAppSl, 0, Pn, Hdr, Pt).

%% Server-side 1-RTT open using server 96 B SecretSlot ([32..64) = c_ap).
% -spec qso_srv_open_1rtt(integer(), integer(), string(), string()) -> string() | nil.
qso_srv_open_1rtt(SrvAppSl, Pn, Hdr, Ct) ->
    open_from_sec_slice(SrvAppSl, 32, Pn, Hdr, Ct).

%% Advance server 96 B SecretSlot (tx and/or rx) by one RFC 9001 Key Update generation, wiping old slot.
% -spec qso_srv_ku_advance_bang(integer(), boolean(), boolean()) -> integer().
qso_srv_ku_advance_bang(SrvAppSl, AdvTx, AdvRx) ->
    OldTx = secret_slot_slice(SrvAppSl, 0, 32),
    OldRx = secret_slot_slice(SrvAppSl, 32, 32),
    TxHp = secret_slot_slice(SrvAppSl, 64, 16),
    RxHp = secret_slot_slice(SrvAppSl, 80, 16),
    NewTx = case al_truthy(AdvTx) of
        true -> secret_slot_hkdf_expand(1, OldTx, hkdf_label_info(32, "quic ku", ""), 32);
        false -> OldTx
    end,
    NewRx = case al_truthy(AdvRx) of
        true -> secret_slot_hkdf_expand(1, OldRx, hkdf_label_info(32, "quic ku", ""), 32);
        false -> OldRx
    end,
    NewSl = pack_1rtt_96(NewTx, NewRx, TxHp, RxHp),
    _W1 = case al_truthy(AdvTx) of
        true -> wipe_sl(NewTx);
        false -> nil
    end,
    _W2 = case al_truthy(AdvRx) of
        true -> wipe_sl(NewRx);
        false -> nil
    end,
    _W3 = wipe_sl(OldTx),
    _W4 = wipe_sl(OldRx),
    _W6 = wipe_sl(TxHp),
    _W7 = wipe_sl(RxHp),
    _W8 = wipe_sl(SrvAppSl),
    NewSl.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

