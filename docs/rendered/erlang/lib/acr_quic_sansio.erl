% [Alien pure view (erlang) | 25 fns, 0 structs | 0 effectful]
-module(acr_quic_sansio).
-export([acr_quic_sansio_init_ctx/5, acr_quic_sansio_discard_hs_keys_bang/1, acr_quic_sansio_ku_retire_prev_bang/1, acr_quic_sansio_slots_live_p/1, acr_quic_sansio_epoch_keys_open/1, acr_quic_sansio_epoch_keys_live_p/1, acr_quic_sansio_epoch_seal_1rtt/4, acr_quic_sansio_epoch_open_1rtt/4, acr_quic_sansio_epoch_hp_mask/3, acr_quic_sansio_epoch_protect_1rtt_into/7, acr_quic_sansio_epoch_unprotect_1rtt_into/6, acr_quic_sansio_epoch_unprotect_1rtt_into_bang/6, acr_quic_sansio_epoch_keys_wipe_bang/1, acr_quic_sansio_port/3, acr_quic_sansio_build_server_flight/7, acr_quic_sansio_srv_seal_1rtt/4, acr_quic_sansio_srv_open_1rtt/4, acr_quic_sansio_srv_ku_advance_bang/3]).

% module acr_quic_sansio

%% Convert os_net_quic_v1 QuicCryptoCtx into core QsoCtx.
% local
% -spec to_core_ctx(os_net_quic_v1:quiccryptoctx()) -> acr_quic_sansio_core:qsoctx().
to_core_ctx(Cr) ->
    acr_quic_sansio_core:make_qsoctx(
        os_net_quic_v1:quiccryptoctx_session_id(Cr),
        os_net_quic_v1:quiccryptoctx_gen(Cr),
        os_net_quic_v1:quiccryptoctx_suite_id(Cr),
        os_net_quic_v1:quiccryptoctx_aead_limit(Cr),
        os_net_quic_v1:quiccryptoctx_rx_ku_epoch(Cr),
        os_net_quic_v1:quiccryptoctx_tx_ku_epoch(Cr),
        os_net_quic_v1:quiccryptoctx_cur_rx_phase(Cr),
        os_net_quic_v1:quiccryptoctx_cur_tx_phase(Cr),
        os_net_quic_v1:quiccryptoctx_prev_key_live(Cr),
        os_net_quic_v1:quiccryptoctx_scrubbed(Cr),
        os_net_quic_v1:quiccryptoctx_opaque_handle(Cr),
        os_net_quic_v1:quiccryptoctx_hs_state(Cr)
    ).

%% Convert core QsoCtx back into os_net_quic_v1 QuicCryptoCtx.
% local
% -spec from_core_ctx(acr_quic_sansio_core:qsoctx()) -> os_net_quic_v1:quiccryptoctx().
from_core_ctx(Cr) ->
    os_net_quic_v1:make_quiccryptoctx(
        acr_quic_sansio_core:qsoctx_session_id(Cr),
        acr_quic_sansio_core:qsoctx_gen(Cr),
        acr_quic_sansio_core:qsoctx_suite_id(Cr),
        acr_quic_sansio_core:qsoctx_aead_limit(Cr),
        acr_quic_sansio_core:qsoctx_rx_ku_epoch(Cr),
        acr_quic_sansio_core:qsoctx_tx_ku_epoch(Cr),
        acr_quic_sansio_core:qsoctx_cur_rx_phase(Cr),
        acr_quic_sansio_core:qsoctx_cur_tx_phase(Cr),
        acr_quic_sansio_core:qsoctx_prev_key_live(Cr),
        acr_quic_sansio_core:qsoctx_scrubbed(Cr),
        acr_quic_sansio_core:qsoctx_opaque_handle(Cr),
        acr_quic_sansio_core:qsoctx_hs_state(Cr)
    ).

%% Convert os_net_quic_v1 QuicTlsPolicy into core QsoPolicy.
% local
% -spec to_core_pol(os_net_quic_v1:quictlspolicy()) -> acr_quic_sansio_core:qsopolicy().
to_core_pol(Pol) ->
    acr_quic_sansio_core:make_qsopolicy(
        os_net_quic_v1:quictlspolicy_sni(Pol),
        os_net_quic_v1:quictlspolicy_pins(Pol),
        os_net_quic_v1:quictlspolicy_kex_policy(Pol)
    ).

%% Convert core QsoFacts into os_net_quic_v1 QuicTlsFacts.
% local
% -spec from_core_facts(acr_quic_sansio_core:qsofacts()) -> os_net_quic_v1:quictlsfacts().
from_core_facts(F) ->
    os_net_quic_v1:make_quictlsfacts(
        acr_quic_sansio_core:qsofacts_tls_ver(F),
        acr_quic_sansio_core:qsofacts_chain_ok(F),
        acr_quic_sansio_core:qsofacts_san_ok(F),
        acr_quic_sansio_core:qsofacts_pin_ok(F),
        acr_quic_sansio_core:qsofacts_kex_hybrid(F),
        acr_quic_sansio_core:qsofacts_alpn(F),
        acr_quic_sansio_core:qsofacts_resumed(F),
        acr_quic_sansio_core:qsofacts_key_ok(F)
    ).

%% Convert core QsoTlsStep into os_net_quic_v1 QuicTlsStep.
% local
% -spec from_core_step(acr_quic_sansio_core:qsotlsstep()) -> os_net_quic_v1:quictlsstep().
from_core_step(St) ->
    os_net_quic_v1:make_quictlsstep(
        acr_quic_sansio_core:qsotlsstep_tx_crypto_init(St),
        acr_quic_sansio_core:qsotlsstep_tx_crypto_hs(St),
        acr_quic_sansio_core:qsotlsstep_hs_keys_ready(St),
        acr_quic_sansio_core:qsotlsstep_app_keys_ready(St),
        acr_quic_sansio_core:qsotlsstep_verified_id_fin(St),
        acr_quic_sansio_core:qsotlsstep_alpn(St),
        acr_quic_sansio_core:qsotlsstep_tp_init_scid(St),
        acr_quic_sansio_core:qsotlsstep_tp_orig_dcid(St),
        acr_quic_sansio_core:qsotlsstep_tp_retry_scid(St),
        acr_quic_sansio_core:qsotlsstep_tp_max_data(St),
        acr_quic_sansio_core:qsotlsstep_tp_max_stream_data(St),
        acr_quic_sansio_core:qsotlsstep_tp_max_bidi(St),
        acr_quic_sansio_core:qsotlsstep_tp_max_uni(St),
        acr_quic_sansio_core:qsotlsstep_tp_reset_token(St),
        from_core_facts(acr_quic_sansio_core:qsotlsstep_facts(St))
    ).

%% Convert core QsoCandToken into os_net_quic_v1 VerifiedCandToken.
% local
% -spec from_core_tok(acr_quic_sansio_core:qsocandtoken()) -> os_net_quic_v1:verifiedcandtoken().
from_core_tok(Tok) ->
    os_net_quic_v1:make_verifiedcandtoken(
        acr_quic_sansio_core:qsocandtoken_session_id(Tok),
        acr_quic_sansio_core:qsocandtoken_gen(Tok),
        acr_quic_sansio_core:qsocandtoken_prev_rx_epoch(Tok),
        acr_quic_sansio_core:qsocandtoken_next_rx_epoch(Tok),
        acr_quic_sansio_core:qsocandtoken_next_phase(Tok),
        acr_quic_sansio_core:qsocandtoken_trigger_pn(Tok),
        acr_quic_sansio_core:qsocandtoken_valid(Tok)
    ).

%% Map a core (Result (pair QsoCtx str) str) into (Result (pair QuicCryptoCtx str) str).
% local
% -spec map_ctx_bytes(result:result({acr_quic_sansio_core:qsoctx(), string()}, string())) -> result:result({os_net_quic_v1:quiccryptoctx(), string()}, string()).
map_ctx_bytes(R0) ->
    case R0 of
        _ -> result:err(e);
        _ -> result:ok(al_cons(from_core_ctx(al_car(pr)), al_cdr(pr)));
        _ -> nil
    end.

%% Initialize a SecretSlot-backed os_net_quic_v1 QuicCryptoCtx directly from (orig-dcid, client-scid, seed32).
% -spec acr_quic_sansio_init_ctx(integer(), integer(), string(), string(), string()) -> result:result(os_net_quic_v1:quiccryptoctx(), string()).
acr_quic_sansio_init_ctx(SessionId, Gen, OrigDcid, ClientScid, Seed32) ->
    case acr_quic_sansio_core:qso_init_ctx(SessionId, Gen, OrigDcid, ClientScid, Seed32) of
        _ -> result:err(e);
        _ -> result:ok(from_core_ctx(cr));
        _ -> nil
    end.

%% Explicitly discard retained Handshake keys on HANDSHAKE_DONE (clears hs-state == "").
% -spec acr_quic_sansio_discard_hs_keys_bang(os_net_quic_v1:quiccryptoctx()) -> os_net_quic_v1:quiccryptoctx().
acr_quic_sansio_discard_hs_keys_bang(Cr) ->
    from_core_ctx(acr_quic_sansio_core:qso_discard_hs_keys_bang(to_core_ctx(Cr))).

%% Explicitly retire previous-epoch 1-RTT RX SecretSlot after 3-PTO window (restores hs-state == "").
% -spec acr_quic_sansio_ku_retire_prev_bang(os_net_quic_v1:quiccryptoctx()) -> os_net_quic_v1:quiccryptoctx().
acr_quic_sansio_ku_retire_prev_bang(Cr) ->
    from_core_ctx(acr_quic_sansio_core:qso_ku_retire_prev_bang(to_core_ctx(Cr))).

%% True iff cr is unwiped and its SecretSlot opaque-handle is live.
% -spec acr_quic_sansio_slots_live_p(os_net_quic_v1:quiccryptoctx()) -> boolean().
acr_quic_sansio_slots_live_p(Cr) ->
    acr_quic_sansio_core:qso_slots_live_p(to_core_ctx(Cr)).

%% Derive a persistent per-epoch Qso1RttKeys cache from an established os_net_quic_v1 QuicCryptoCtx.
% -spec acr_quic_sansio_epoch_keys_open(os_net_quic_v1:quiccryptoctx()) -> result:result(acr_quic_sansio_core:qso1rttkeys(), string()).
acr_quic_sansio_epoch_keys_open(Cr) ->
    acr_quic_sansio_core:qso_epoch_keys_open(to_core_ctx(Cr)).

%% True iff every SecretSlot inside Qso1RttKeys k is live and unwiped.
% -spec acr_quic_sansio_epoch_keys_live_p(acr_quic_sansio_core:qso1rttkeys()) -> boolean().
acr_quic_sansio_epoch_keys_live_p(K) ->
    acr_quic_sansio_core:qso_epoch_keys_live_p(K).

%% Seal a 1-RTT QUIC packet using cached TX AES-128-GCM key slot.
% -spec acr_quic_sansio_epoch_seal_1rtt(acr_quic_sansio_core:qso1rttkeys(), integer(), string(), string()) -> result:result(string(), string()).
acr_quic_sansio_epoch_seal_1rtt(K, Pn, Hdr, Pt) ->
    acr_quic_sansio_core:qso_epoch_seal_1rtt(K, Pn, Hdr, Pt).

%% Open a 1-RTT QUIC packet using cached RX AES-128-GCM key slot.
% -spec acr_quic_sansio_epoch_open_1rtt(acr_quic_sansio_core:qso1rttkeys(), integer(), string(), string()) -> result:result(string(), string()).
acr_quic_sansio_epoch_open_1rtt(K, Pn, Hdr, Ct) ->
    acr_quic_sansio_core:qso_epoch_open_1rtt(K, Pn, Hdr, Ct).

%% Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot.
% -spec acr_quic_sansio_epoch_hp_mask(acr_quic_sansio_core:qso1rttkeys(), boolean(), string()) -> result:result(string(), string()).
acr_quic_sansio_epoch_hp_mask(K, TxP, Sample16) ->
    acr_quic_sansio_core:qso_epoch_hp_mask(K, TxP, Sample16).

%% Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB HP in place) using cached 44 B key bundle.
% !unique: Pkt: !u8-vec, -> !u8-vec
% &borrow: Pt: &u8-vec
% -spec acr_quic_sansio_epoch_protect_1rtt_into(list(integer()), acr_quic_sansio_core:qso1rttkeys(), integer(), integer(), integer(), list(integer()), integer()) -> list(integer()).
acr_quic_sansio_epoch_protect_1rtt_into(Pkt, K, Pn, PnOff, PnLen, Pt, PtLen) ->
    acr_quic_sansio_core:qso_epoch_protect_1rtt_into(Pkt, K, Pn, PnOff, PnLen, Pt, PtLen).

%% Zero-allocation 1-RTT packet unprotection (HP removal + PN recovery + AEAD open); nil on auth failure.
% !unique: Dst: !u8-vec
% &borrow: Pkt: &u8-vec
% -spec acr_quic_sansio_epoch_unprotect_1rtt_into(list(integer()), acr_quic_sansio_core:qso1rttkeys(), integer(), integer(), list(integer()), integer()) -> list(integer()) | nil.
acr_quic_sansio_epoch_unprotect_1rtt_into(Dst, K, LargestPn, PnOff, Pkt, PktLen) ->
    acr_quic_sansio_core:qso_epoch_unprotect_1rtt_into(Dst, K, LargestPn, PnOff, Pkt, PktLen).

%% Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure).
% !unique: Dst: !u8-vec, -> !u8-vec
% &borrow: Pkt: &u8-vec
% -spec acr_quic_sansio_epoch_unprotect_1rtt_into_bang(list(integer()), acr_quic_sansio_core:qso1rttkeys(), integer(), integer(), list(integer()), integer()) -> list(integer()).
acr_quic_sansio_epoch_unprotect_1rtt_into_bang(Dst, K, LargestPn, PnOff, Pkt, PktLen) ->
    acr_quic_sansio_core:qso_epoch_unprotect_1rtt_into_bang(Dst, K, LargestPn, PnOff, Pkt, PktLen).

%% Deterministically wipe every SecretSlot in Qso1RttKeys k.
% -spec acr_quic_sansio_epoch_keys_wipe_bang(acr_quic_sansio_core:qso1rttkeys()) -> acr_quic_sansio_core:qso1rttkeys().
acr_quic_sansio_epoch_keys_wipe_bang(K) ->
    acr_quic_sansio_core:qso_epoch_keys_wipe_bang(K).

%% Construct a pure (--caps none --strict-types) os_net_quic_v1/QuicCryptoPort backed by SecretSlot.
%% Supports both pre-initialized contexts (acr-quic-sansio-init-ctx) and drop-in bootstrap from
%% os_net_quic_host placeholder contexts (hs-state == "" on first Initial tls-step).
% -spec acr_quic_sansio_port(string(), string(), string()) -> os_net_quic_v1:quiccryptoport().
acr_quic_sansio_port(OrigDcid, ClientScid, EphSeed32) ->
    OpenInitFn = fun(Cr, Pn, Hdr, Ct) -> map_ctx_bytes(acr_quic_sansio_core:qso_open_initial(to_core_ctx(Cr), Pn, Hdr, Ct)) end,
    SealInitFn = fun(Cr_1, Pn_1, Hdr_1, Pt) -> map_ctx_bytes(acr_quic_sansio_core:qso_seal_initial(to_core_ctx(Cr_1), Pn_1, Hdr_1, Pt)) end,
    OpenHsFn = fun(Cr_2, Pn_2, Hdr_2, Ct_1) -> map_ctx_bytes(acr_quic_sansio_core:qso_open_hs(to_core_ctx(Cr_2), Pn_2, Hdr_2, Ct_1)) end,
    SealHsFn = fun(Cr_3, Pn_3, Hdr_3, Pt_1) -> map_ctx_bytes(acr_quic_sansio_core:qso_seal_hs(to_core_ctx(Cr_3), Pn_3, Hdr_3, Pt_1)) end,
    Open1rttCurFn = fun(Cr_4, Pn_4, Hdr_4, Ct_2) -> map_ctx_bytes(acr_quic_sansio_core:qso_open_1rtt_cur(to_core_ctx(Cr_4), Pn_4, Hdr_4, Ct_2)) end,
    Open1rttPrevFn = fun(Cr_5, Pn_5, Hdr_5, Ct_3) -> map_ctx_bytes(acr_quic_sansio_core:qso_open_1rtt_prev(to_core_ctx(Cr_5), Pn_5, Hdr_5, Ct_3)) end,
    Open1rttCandFn = fun(Cr_6, Pn_6, Hdr_6, Ct_4) -> case acr_quic_sansio_core:qso_open_1rtt_cand(to_core_ctx(Cr_6), Pn_6, Hdr_6, Ct_4) of
            _ -> result:err(e);
            _ -> result:ok(al_cons(al_car(pr), from_core_tok(al_cdr(pr))));
            _ -> nil
        end end,
    KuCommitFn = fun(Cr_7, Tok) -> case acr_quic_sansio_core:qso_ku_commit_port_epoch_bang(
    to_core_ctx(Cr_7),
    os_net_quic_v1:verifiedcandtoken_session_id(Tok),
    os_net_quic_v1:verifiedcandtoken_gen(Tok),
    os_net_quic_v1:verifiedcandtoken_prev_rx_epoch(Tok),
    os_net_quic_v1:verifiedcandtoken_next_rx_epoch(Tok),
    os_net_quic_v1:verifiedcandtoken_next_phase(Tok),
    os_net_quic_v1:verifiedcandtoken_trigger_pn(Tok),
    os_net_quic_v1:verifiedcandtoken_valid(Tok)
) of
            _ -> result:err(e);
            _ -> result:ok(from_core_ctx(cr2));
            _ -> nil
        end end,
    KuAdvTxFn = fun(Cr_8) -> case acr_quic_sansio_core:qso_ku_advance_tx_port_bang(to_core_ctx(Cr_8)) of
            _ -> result:err(e);
            _ -> result:ok(from_core_ctx(cr2));
            _ -> nil
        end end,
    Seal1rttFn = fun(Cr_9, Pn_7, Hdr_7, Pt_2) -> map_ctx_bytes(acr_quic_sansio_core:qso_seal_1rtt(to_core_ctx(Cr_9), Pn_7, Hdr_7, Pt_2)) end,
    RetryFn = fun(Od, Rp) -> acr_quic_sansio_core:qso_verify_retry_tag(Od, Rp) end,
    HpFn = fun(Cr_10, Sp, S16) -> acr_quic_sansio_core:qso_hp_mask(to_core_ctx(Cr_10), Sp, S16) end,
    TlsFn = fun(Cr_11, Sp_1, InC, Pol) -> QIn = to_core_ctx(Cr_11),
        IsPlaceholder = ((not al_truthy(os_net_quic_v1:quiccryptoctx_scrubbed(Cr_11))) andalso
            (al_len(os_net_quic_v1:quiccryptoctx_hs_state(Cr_11)) =:= 0) andalso
            (not al_truthy(acr_quic_sansio_core:qso_slots_live_p(QIn))) andalso
            (os_net_quic_v1:quiccryptoctx_rx_ku_epoch(Cr_11) =:= 0) andalso
            (os_net_quic_v1:quiccryptoctx_tx_ku_epoch(Cr_11) =:= 0) andalso
            (Sp_1 =:= os_net_quic_access:quic_space_initial()) andalso
            (al_len(InC) =:= 0)),
        CInitR = case al_truthy(IsPlaceholder) of
            true ->
                acr_quic_sansio_core:qso_init_ctx(
                    os_net_quic_v1:quiccryptoctx_session_id(Cr_11),
                    os_net_quic_v1:quiccryptoctx_gen(Cr_11),
                    OrigDcid,
                    ClientScid,
                    EphSeed32
                );
            false -> result:ok(QIn)
        end,
        case CInitR of
            _ -> result:err(e);
            _ -> case acr_quic_sansio_core:qso_tls_step(q0, Sp_1, InC, to_core_pol(Pol), EphSeed32) of
                _ -> result:err(e);
                _ -> result:ok(al_cons(from_core_ctx(al_car(pr)), from_core_step(al_cdr(pr))));
                _ -> nil
            end;
            _ -> nil
        end end,
    RekeyFn = fun(Cr_12, Rscid) -> case acr_quic_sansio_core:qso_rekey_initial_bang(to_core_ctx(Cr_12), Rscid) of
            _ -> result:err(e);
            _ -> result:ok(from_core_ctx(cr2));
            _ -> nil
        end end,
    ScrubFn = fun(Cr_13) -> from_core_ctx(acr_quic_sansio_core:qso_scrub_keys_bang(to_core_ctx(Cr_13))) end,
    os_net_quic_v1:make_quiccryptoport(
        OpenInitFn,
        SealInitFn,
        OpenHsFn,
        SealHsFn,
        Open1rttCurFn,
        Open1rttPrevFn,
        Open1rttCandFn,
        KuCommitFn,
        KuAdvTxFn,
        Seal1rttFn,
        RetryFn,
        HpFn,
        TlsFn,
        RekeyFn,
        ScrubFn
    ).

%% Build a deterministic RFC 9001 server flight bundle for zero-I/O loopback and boot self-tests.
% -spec acr_quic_sansio_build_server_flight(string(), string(), string(), string(), string(), string(), string()) -> result:result(acr_quic_sansio_core:qsosrvflight(), string()).
acr_quic_sansio_build_server_flight(ClientCh, Sni, OrigDcid, SrvScid, RetryScid, ResetTok16, SrvSeed32) ->
    acr_quic_sansio_core:qso_build_server_flight(
        ClientCh,
        Sni,
        OrigDcid,
        SrvScid,
        RetryScid,
        ResetTok16,
        SrvSeed32
    ).

%% Seal a server-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight.
% -spec acr_quic_sansio_srv_seal_1rtt(integer(), integer(), string(), string()) -> string() | nil.
acr_quic_sansio_srv_seal_1rtt(SrvAppSl, Pn, Hdr, Pt) ->
    acr_quic_sansio_core:qso_srv_seal_1rtt(SrvAppSl, Pn, Hdr, Pt).

%% Open a client-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight.
% -spec acr_quic_sansio_srv_open_1rtt(integer(), integer(), string(), string()) -> string() | nil.
acr_quic_sansio_srv_open_1rtt(SrvAppSl, Pn, Hdr, Ct) ->
    acr_quic_sansio_core:qso_srv_open_1rtt(SrvAppSl, Pn, Hdr, Ct).

%% Advance server 96 B SecretSlot across one RFC 9001 Section 6 Key Update generation, wiping the old slot.
% -spec acr_quic_sansio_srv_ku_advance_bang(integer(), boolean(), boolean()) -> integer().
acr_quic_sansio_srv_ku_advance_bang(SrvAppSl, AdvTx, AdvRx) ->
    acr_quic_sansio_core:qso_srv_ku_advance_bang(SrvAppSl, AdvTx, AdvRx).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

