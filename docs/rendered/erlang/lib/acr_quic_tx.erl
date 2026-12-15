% [Alien pure view (erlang) | 80 fns, 10 structs | 11 effectful]
-module(acr_quic_tx).
-export([tx_gso_send/5, gro_drain/3, ku_empty/0, ku_init/3, ku_can_initiate/2, ku_clear_prev/1, ku_derive_key_iv/2, ku_rotate_tx/3, ku_inc_tx_pkts/1, ku_precompute_next_rx/2, ku_unprotect_1rtt_cached/12, ku_unprotect_1rtt/9, sku_empty/0, sku_live_p/1, sku_init/3, sku_can_initiate/2, sku_clear_prev_bang/1, sku_rotate_tx_bang/2, sku_inc_tx_pkts/1, sku_unprotect_1rtt/5, sku_commit_rx_bang/4, sku_protect_1rtt/6, sku_mig_finish_probe/6, sku_wipe_bang/1, hs_step_msg/13, stream_part_check/8, mig_build_probe/10, ack_fold/5, stream_gc_ready/3, pull_rx_chunks/4, stream_append_tx/3, stream_reset_tx/1, fill_one_stream/4, split_send_chunks/2, pto_deadline_val/4, chunk_dgrams/1, recv_dgram_batch/2, stop_reader_generic/2, close_after_reader_generic/2, kill_all_generic/1, close_all_generic/3, app_frame_room/2, ku_next_deadline/13, close_space_idx/4, mig_finish_probe/10, protect_space_pkt/12, bind_any_udp/1, initial_secrets_raw/1, conn_idle_expired/7, pid_alive_p/1]).

%% Per-connection UDP GSO/GRO runtime state and transmit telemetry.
-record(qgso, {ok, gro, bursts, pkts}).

%% Per-connection 1-RTT Key Update secrets, phase bits, previous read keys, and AEAD limit counters.
-record(qkeyup, {tx_sec, rx_sec, tx_phase, rx_phase, updates, first_tx_pn, first_rx_pn, prev_rx_key, prev_rx_iv, tx_pkts, rx_fails, integ_limit, conf_limit}).

%% Outcome of 1-RTT short-header unprotect: status 0 auth failure, 1 current/prev phase ok, 2 key update committed.
-record(kuopenres, {status, pn, payload, b0, ku, rx_key, rx_iv, rotate_tx}).

%% Live 1-RTT connection key state backed by non-moving wipeable SecretSlots (zero GC traffic secrets/keys).
-record(qslotku, {cipher, tx_sec_sl, rx_sec_sl, tx_phase, rx_phase, updates, first_tx_pn, first_rx_pn, tx_key_sl, tx_iv, tx_hp_sl, tx_hp, rx_key_sl, rx_iv, rx_hp_sl, rx_hp, prev_rx_key_sl, prev_rx_iv, next_rx_sec_sl, next_rx_key_sl, next_rx_iv, tx_pkts, rx_fails, integ_limit, conf_limit}).

%% Outcome of 1-RTT SecretSlot unprotect: status 0 auth fail, 1 cur/prev ok, 2 candidate KU authenticated.
-record(skuopenres, {status, pn, payload, b0, ku, rotate_tx}).

%% Outcome of processing one TLS 1.3 handshake message inside QUIC CRYPTO frames.
-record(hsstepres, {err, reason, hs, flow, c0, c1, hs_tx, hs_rx, ap_tx, ap_rx, est, discard}).

%% Result of validating a receive- or send-side stream frame and opening implicit peer streams.
-record(streampartres, {err, msg, streams, new, flow}).

%% Result of pulling up to max-bytes of ready stream chunks (fitting within the 4 KiB actor message slab).
-record(rxpull, {data, rest, rest_len, fin}).

%% Bytes taken off the front of a send queue and the queue (head, pos, q, rq) left behind.
-record(txtake, {data, head, pos, q, rq}).

%% Result of carving one STREAM frame payload out of a stream within room and flow credit.
-record(fillstep, {ok, st, fl, off, data, fin, used, more}).

% module acr_quic_tx

make_qgso(Ok, Gro, Bursts, Pkts) -> #qgso{ok = Ok, gro = Gro, bursts = Bursts, pkts = Pkts}.
qgso_p(X) -> is_record(X, qgso).
qgso_ok(#qgso{ok = Val}) -> Val.
qgso_with_ok(Rec, Val) -> Rec#qgso{ok = Val}.
qgso_gro(#qgso{gro = Val}) -> Val.
qgso_with_gro(Rec, Val) -> Rec#qgso{gro = Val}.
qgso_bursts(#qgso{bursts = Val}) -> Val.
qgso_with_bursts(Rec, Val) -> Rec#qgso{bursts = Val}.
qgso_pkts(#qgso{pkts = Val}) -> Val.
qgso_with_pkts(Rec, Val) -> Rec#qgso{pkts = Val}.

%% True when a negative sendmsg(UDP_SEGMENT) errno indicates unsupported GSO on this host/kernel/QEMU.
% local
% -spec gso_unsupported_errno(integer()) -> boolean().
gso_unsupported_errno(Rc) ->
    ((Rc =:= -92) orelse (Rc =:= -5) orelse (Rc =:= -22) orelse (Rc =:= -38) orelse (Rc =:= -95)).

%% Take a maximal prefix of pkts suitable for one UDP_SEGMENT GSO sendmsg: up to 48 packets and
%% 60 KiB where all leading packets have length seg and an optional trailing packet has length <= seg.
% local
% -spec take_gso_run(list(string()), integer(), integer(), integer(), list(string())) -> {list(string()), list(string())}.
take_gso_run(Pkts, Seg, Tot, Cnt, Acc) ->
    case ((Pkts =:= nil orelse Pkts =:= []) orelse (Cnt >= 48)) of
        true -> al_cons(lists:reverse(Acc), Pkts);
        false ->
            P = al_car(Pkts),
            N = al_len(P),
            case ((N =< 0) orelse (al_wrap((Tot + N)) > 60000)) of
                true -> al_cons(lists:reverse(Acc), Pkts);
                false -> case (N =:= Seg) of
                    true -> take_gso_run(al_cdr(Pkts), Seg, al_wrap((Tot + N)), al_wrap((Cnt + 1)), al_cons(P, Acc));
                    false -> case (N < Seg) of
                        true -> al_cons(lists:reverse(al_cons(P, Acc)), al_cdr(Pkts));
                        false -> al_cons(lists:reverse(Acc), Pkts)
                    end
                end
            end
    end.

%% Transmit forward-ordered pkts via UDP_SEGMENT GSO bursts where eligible, falling back transparently
%% to sendmmsg on unsupported kernels or non-GSO runs; returns updated QGso telemetry.
% local
% !caps: !io
% -spec tx_gso_loop(integer(), string(), integer(), list(string()), qgso()) -> qgso().
tx_gso_loop(Fd, Ip, Port, Pkts, G) ->
    case (Pkts =:= nil orelse Pkts =:= []) of
        true -> G;
        false -> case al_null(al_cdr(Pkts)) of
            true -> acr_net:acr_udp_send_to_opt(Fd, Ip, Port, al_car(Pkts), 0),
            G;
            false -> case (not al_truthy(qgso_ok(G))) of
                true -> acr_net:udp_send_batch(Fd, Ip, Port, Pkts, 0),
                G;
                false -> Seg = al_len(al_car(Pkts)),
                Run = case (Seg > 0) of
                    true -> take_gso_run(Pkts, Seg, 0, 0, nil);
                    false -> al_cons(nil, Pkts)
                end,
                Grp = al_car(Run),
                Rest = al_cdr(Run),
                Cnt = al_len(Grp),
                case (Cnt < 2) of
                    true ->
                        acr_net:acr_udp_send_to_opt(Fd, Ip, Port, al_car(Pkts), 0),
                        tx_gso_loop(Fd, Ip, Port, al_cdr(Pkts), G);
                    false ->
                        Rc = acr_net:acr_udp_send_gso(Fd, Ip, Port, bytes_concat(Grp), Seg, 0),
                        case (Rc >= 0) of
                            true -> tx_gso_loop(
                                Fd,
                                Ip,
                                Port,
                                Rest,
                                make_qgso(true, qgso_gro(G), al_wrap((qgso_bursts(G) + 1)), al_wrap((qgso_pkts(G) + Cnt)))
                            );
                            false -> case al_truthy(gso_unsupported_errno(Rc)) of
                                true -> acr_net:udp_send_batch(Fd, Ip, Port, Pkts, 0),
                                qgso_with_ok(G, nil);
                                false -> acr_net:udp_send_batch(Fd, Ip, Port, Pkts, 0),
                                G
                            end
                        end
                end
            end
        end
    end.

%% Transmit a reversed packet list acc to ip:port using GSO coalescing with sendmmsg/sendto fallback.
% !caps: !io
% -spec tx_gso_send(integer(), string(), integer(), list(string()), qgso()) -> qgso().
tx_gso_send(Fd, Ip, Port, Acc, G) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> G;
        false -> case al_null(al_cdr(Acc)) of
            true -> acr_net:acr_udp_send_to_opt(Fd, Ip, Port, al_car(Acc), 0),
            G;
            false -> tx_gso_loop(Fd, Ip, Port, lists:reverse(Acc), G)
        end
    end.

%% Non-blocking drain of up to n additional ready UDP datagrams on a GRO socket.
% !caps: !io
% -spec gro_drain(integer(), integer(), list({string(), {string(), list(integer())}})) -> list({string(), {string(), list(integer())}}).
gro_drain(Fd, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            More = acr_net:acr_udp_recv_gro(Fd, 65535, 0),
            case (More =:= nil orelse More =:= []) of
                true -> Acc;
                false -> gro_drain(Fd, al_wrap((N - 1)), (Acc ++ More))
            end
    end.

make_qkeyup(TxSec, RxSec, TxPhase, RxPhase, Updates, FirstTxPn, FirstRxPn, PrevRxKey, PrevRxIv, TxPkts, RxFails, IntegLimit, ConfLimit) -> #qkeyup{tx_sec = TxSec, rx_sec = RxSec, tx_phase = TxPhase, rx_phase = RxPhase, updates = Updates, first_tx_pn = FirstTxPn, first_rx_pn = FirstRxPn, prev_rx_key = PrevRxKey, prev_rx_iv = PrevRxIv, tx_pkts = TxPkts, rx_fails = RxFails, integ_limit = IntegLimit, conf_limit = ConfLimit}.
qkeyup_p(X) -> is_record(X, qkeyup).
qkeyup_tx_sec(#qkeyup{tx_sec = Val}) -> Val.
qkeyup_with_tx_sec(Rec, Val) -> Rec#qkeyup{tx_sec = Val}.
qkeyup_rx_sec(#qkeyup{rx_sec = Val}) -> Val.
qkeyup_with_rx_sec(Rec, Val) -> Rec#qkeyup{rx_sec = Val}.
qkeyup_tx_phase(#qkeyup{tx_phase = Val}) -> Val.
qkeyup_with_tx_phase(Rec, Val) -> Rec#qkeyup{tx_phase = Val}.
qkeyup_rx_phase(#qkeyup{rx_phase = Val}) -> Val.
qkeyup_with_rx_phase(Rec, Val) -> Rec#qkeyup{rx_phase = Val}.
qkeyup_updates(#qkeyup{updates = Val}) -> Val.
qkeyup_with_updates(Rec, Val) -> Rec#qkeyup{updates = Val}.
qkeyup_first_tx_pn(#qkeyup{first_tx_pn = Val}) -> Val.
qkeyup_with_first_tx_pn(Rec, Val) -> Rec#qkeyup{first_tx_pn = Val}.
qkeyup_first_rx_pn(#qkeyup{first_rx_pn = Val}) -> Val.
qkeyup_with_first_rx_pn(Rec, Val) -> Rec#qkeyup{first_rx_pn = Val}.
qkeyup_prev_rx_key(#qkeyup{prev_rx_key = Val}) -> Val.
qkeyup_with_prev_rx_key(Rec, Val) -> Rec#qkeyup{prev_rx_key = Val}.
qkeyup_prev_rx_iv(#qkeyup{prev_rx_iv = Val}) -> Val.
qkeyup_with_prev_rx_iv(Rec, Val) -> Rec#qkeyup{prev_rx_iv = Val}.
qkeyup_tx_pkts(#qkeyup{tx_pkts = Val}) -> Val.
qkeyup_with_tx_pkts(Rec, Val) -> Rec#qkeyup{tx_pkts = Val}.
qkeyup_rx_fails(#qkeyup{rx_fails = Val}) -> Val.
qkeyup_with_rx_fails(Rec, Val) -> Rec#qkeyup{rx_fails = Val}.
qkeyup_integ_limit(#qkeyup{integ_limit = Val}) -> Val.
qkeyup_with_integ_limit(Rec, Val) -> Rec#qkeyup{integ_limit = Val}.
qkeyup_conf_limit(#qkeyup{conf_limit = Val}) -> Val.
qkeyup_with_conf_limit(Rec, Val) -> Rec#qkeyup{conf_limit = Val}.

make_kuopenres(Status, Pn, Payload, B0, Ku, RxKey, RxIv, RotateTx) -> #kuopenres{status = Status, pn = Pn, payload = Payload, b0 = B0, ku = Ku, rx_key = RxKey, rx_iv = RxIv, rotate_tx = RotateTx}.
kuopenres_p(X) -> is_record(X, kuopenres).
kuopenres_status(#kuopenres{status = Val}) -> Val.
kuopenres_with_status(Rec, Val) -> Rec#kuopenres{status = Val}.
kuopenres_pn(#kuopenres{pn = Val}) -> Val.
kuopenres_with_pn(Rec, Val) -> Rec#kuopenres{pn = Val}.
kuopenres_payload(#kuopenres{payload = Val}) -> Val.
kuopenres_with_payload(Rec, Val) -> Rec#kuopenres{payload = Val}.
kuopenres_b0(#kuopenres{b0 = Val}) -> Val.
kuopenres_with_b0(Rec, Val) -> Rec#kuopenres{b0 = Val}.
kuopenres_ku(#kuopenres{ku = Val}) -> Val.
kuopenres_with_ku(Rec, Val) -> Rec#kuopenres{ku = Val}.
kuopenres_rx_key(#kuopenres{rx_key = Val}) -> Val.
kuopenres_with_rx_key(Rec, Val) -> Rec#kuopenres{rx_key = Val}.
kuopenres_rx_iv(#kuopenres{rx_iv = Val}) -> Val.
kuopenres_with_rx_iv(Rec, Val) -> Rec#kuopenres{rx_iv = Val}.
kuopenres_rotate_tx(#kuopenres{rotate_tx = Val}) -> Val.
kuopenres_with_rotate_tx(Rec, Val) -> Rec#kuopenres{rotate_tx = Val}.

%% Empty Key Update state before 1-RTT keys are installed.
% -spec ku_empty() -> qkeyup().
ku_empty() ->
    make_qkeyup("", "", 0, 0, 0, -1, 0, "", "", 0, 0, 4503599627370496, 8388608).

%% Initialize 1-RTT Key Update state from the initial application traffic secrets and negotiated cipher.
% -spec ku_init(integer(), string(), string()) -> qkeyup().
ku_init(Cipher, TxSec, RxSec) ->
    make_qkeyup(
        TxSec,
        RxSec,
        0,
        0,
        0,
        0,
        0,
        "",
        "",
        0,
        0,
        acr_quic_crypto:quic_aead_integ_limit(Cipher),
        acr_quic_crypto:quic_aead_conf_limit(Cipher)
    ).

%% True when this endpoint is permitted to initiate a Key Update (RFC 9001 Section 6.2): no local update
%% is still awaiting peer confirmation and at least one packet from the current phase was acknowledged.
% -spec ku_can_initiate(qkeyup(), integer()) -> boolean().
ku_can_initiate(Ku, LargestAcked) ->
    case al_truthy(acr_quic_crypto:quic_secret_len_ok(qkeyup_tx_sec(Ku))) of
        true ->
            ((qkeyup_tx_phase(Ku) =:= qkeyup_rx_phase(Ku)) andalso
                (qkeyup_first_tx_pn(Ku) >= 0) andalso
                (LargestAcked >= qkeyup_first_tx_pn(Ku)));
        false -> nil
    end.

%% Discard previous-phase 1-RTT receive keys once the 3-PTO reordering window expires (RFC 9001 Section 6.5).
% -spec ku_clear_prev(qkeyup()) -> qkeyup().
ku_clear_prev(Ku) ->
    case (al_len(qkeyup_prev_rx_key(Ku)) =:= 0) of
        true -> Ku;
        false -> qkeyup_with_prev_rx_iv(qkeyup_with_prev_rx_key(Ku, ""), "")
    end.

%% Derive (key . iv) for a rotated 1-RTT application secret under its hash (HKDF-SHA384 for a 48-byte
%% TLS_AES_256_GCM_SHA384 secret, else HKDF-SHA256); the header protection key never changes.
% -spec ku_derive_key_iv(integer(), string()) -> {string(), string()}.
ku_derive_key_iv(Cipher, Sec) ->
    al_cons(acr_quic_crypto:quic_hkdf_label(Sec, "quic key", acr_quic_crypto:quic_key_len(Cipher)), acr_quic_crypto:quic_hkdf_label(Sec, "quic iv", 12)).

%% Advance local 1-RTT write keys to the next key phase, returning (updated-ku . (new-key . new-iv)).
% -spec ku_rotate_tx(qkeyup(), integer(), integer()) -> {qkeyup(), {string(), string()}}.
ku_rotate_tx(Ku, Cipher, NextPn) ->
    Ns = acr_quic_crypto:quic_next_app_secret(qkeyup_tx_sec(Ku)),
    Kv = ku_derive_key_iv(Cipher, Ns),
    Np = (qkeyup_tx_phase(Ku) bxor 1),
    Ku2 = make_qkeyup(
        Ns,
        qkeyup_rx_sec(Ku),
        Np,
        qkeyup_rx_phase(Ku),
        qkeyup_updates(Ku),
        NextPn,
        qkeyup_first_rx_pn(Ku),
        qkeyup_prev_rx_key(Ku),
        qkeyup_prev_rx_iv(Ku),
        0,
        qkeyup_rx_fails(Ku),
        qkeyup_integ_limit(Ku),
        qkeyup_conf_limit(Ku)
    ),
    al_cons(Ku2, Kv).

%% Increment the count of packets encrypted under the current 1-RTT write key.
% -spec ku_inc_tx_pkts(qkeyup()) -> qkeyup().
ku_inc_tx_pkts(Ku) ->
    qkeyup_with_tx_pkts(Ku, al_wrap((qkeyup_tx_pkts(Ku) + 1))).

%% Record one 1-RTT AEAD authentication failure without mutating any key material or phase state.
% local
% -spec ku_fail(qkeyup()) -> kuopenres().
ku_fail(Ku) ->
    make_kuopenres(
        0,
        -1,
        "",
        0,
        qkeyup_with_rx_fails(Ku, al_wrap((qkeyup_rx_fails(Ku) + 1))),
        "",
        "",
        nil
    ).

%% Pre-derive the next-phase 1-RTT receive (secret . (key . iv)) once per epoch so forged flipped-phase packets do 0 HKDF work.
% -spec ku_precompute_next_rx(integer(), string()) -> {string(), {string(), string()}}.
ku_precompute_next_rx(Cipher, RxSec) ->
    case (not al_truthy(acr_quic_crypto:quic_secret_len_ok(RxSec))) of
        true -> ["" | al_cons("", "")];
        false ->
            Ns = acr_quic_crypto:quic_next_app_secret(RxSec),
            Kv = ku_derive_key_iv(Cipher, Ns),
            al_cons(Ns, Kv)
    end.

%% Unprotect a 1-RTT short header packet with RFC 9001 Section 6 Key Update and Section 6.4 out-of-order
%% previous-phase key retention; AEAD authentication MUST succeed before any key update is committed.
%% Uses precomputed next-phase (n-sec, n-key, n-iv) when provided so unauthenticated packets never trigger HKDF.
% -spec ku_unprotect_1rtt_cached(qkeyup(), integer(), string(), integer(), integer(), string(), string(), string(), integer(), string(), string(), string()) -> kuopenres().
ku_unprotect_1rtt_cached(Ku, Cipher, Pkt, Pnoff, End, CurKey, CurIv, Hp, Largest, NSec, NKey, NIv) ->
    U = acr_quic_crypto:unmask_short_cipher(Cipher, Pkt, Pnoff, End, Hp, Largest),
    case (U =:= nil orelse U =:= []) of
        true -> ku_fail(Ku);
        false ->
            Pn = acr_quic_crypto:unmaskedshort_pn(U),
            B0 = acr_quic_crypto:unmaskedshort_b0(U),
            Kp = ((B0 bsr 2) band 1),
            Rxp = qkeyup_rx_phase(Ku),
            case (Kp =:= Rxp) of
                true -> Pt = acr_quic_crypto:open_short_unmasked(Cipher, Pkt, U, End, CurKey, CurIv),
                case (Pt =:= nil orelse Pt =:= []) of
                    true -> ku_fail(Ku);
                    false ->
                        Ku2 = case (Pn < qkeyup_first_rx_pn(Ku)) of
                            true -> qkeyup_with_first_rx_pn(Ku, Pn);
                            false -> Ku
                        end,
                        make_kuopenres(1, Pn, Pt, B0, Ku2, "", "", nil)
                end;
                false -> case (Pn < qkeyup_first_rx_pn(Ku)) of
                    true -> case (al_len(qkeyup_prev_rx_key(Ku)) > 0) of
                        true ->
                            Pt_1 = acr_quic_crypto:open_short_unmasked(
                                Cipher,
                                Pkt,
                                U,
                                End,
                                qkeyup_prev_rx_key(Ku),
                                qkeyup_prev_rx_iv(Ku)
                            ),
                            case (Pt_1 =:= nil orelse Pt_1 =:= []) of
                                true -> ku_fail(Ku);
                                false -> make_kuopenres(1, Pn, Pt_1, B0, Ku, "", "", nil)
                            end;
                        false -> ku_fail(Ku)
                    end;
                    false -> case (not al_truthy(acr_quic_crypto:quic_secret_len_ok(qkeyup_rx_sec(Ku)))) of
                        true -> ku_fail(Ku);
                        false -> UseCache = ((al_len(NSec) > 0) andalso (al_len(NKey) > 0) andalso (al_len(NIv) > 0)),
                        Ns = case al_truthy(UseCache) of
                            true -> NSec;
                            false -> acr_quic_crypto:quic_next_app_secret(qkeyup_rx_sec(Ku))
                        end,
                        Nk = case al_truthy(UseCache) of
                            true -> NKey;
                            false -> al_car(ku_derive_key_iv(Cipher, Ns))
                        end,
                        Niv = case al_truthy(UseCache) of
                            true -> NIv;
                            false -> al_cdr(ku_derive_key_iv(Cipher, Ns))
                        end,
                        Pt_2 = acr_quic_crypto:open_short_unmasked(Cipher, Pkt, U, End, Nk, Niv),
                        case (Pt_2 =:= nil orelse Pt_2 =:= []) of
                            true -> ku_fail(Ku);
                            false ->
                                RotTx = (not (qkeyup_tx_phase(Ku) =:= Kp)),
                                Ku2_1 = make_qkeyup(
                                    qkeyup_tx_sec(Ku),
                                    Ns,
                                    qkeyup_tx_phase(Ku),
                                    Kp,
                                    al_wrap((qkeyup_updates(Ku) + 1)),
                                    qkeyup_first_tx_pn(Ku),
                                    Pn,
                                    CurKey,
                                    CurIv,
                                    qkeyup_tx_pkts(Ku),
                                    qkeyup_rx_fails(Ku),
                                    qkeyup_integ_limit(Ku),
                                    qkeyup_conf_limit(Ku)
                                ),
                                make_kuopenres(2, Pn, Pt_2, B0, Ku2_1, Nk, Niv, RotTx)
                        end
                    end
                end
            end
    end.

%% Unprotect a 1-RTT short header packet without a precomputed next-phase key cache (derives on demand).
% -spec ku_unprotect_1rtt(qkeyup(), integer(), string(), integer(), integer(), string(), string(), string(), integer()) -> kuopenres().
ku_unprotect_1rtt(Ku, Cipher, Pkt, Pnoff, End, CurKey, CurIv, Hp, Largest) ->
    ku_unprotect_1rtt_cached(Ku, Cipher, Pkt, Pnoff, End, CurKey, CurIv, Hp, Largest, "", "", "").

make_qslotku(Cipher, TxSecSl, RxSecSl, TxPhase, RxPhase, Updates, FirstTxPn, FirstRxPn, TxKeySl, TxIv, TxHpSl, TxHp, RxKeySl, RxIv, RxHpSl, RxHp, PrevRxKeySl, PrevRxIv, NextRxSecSl, NextRxKeySl, NextRxIv, TxPkts, RxFails, IntegLimit, ConfLimit) -> #qslotku{cipher = Cipher, tx_sec_sl = TxSecSl, rx_sec_sl = RxSecSl, tx_phase = TxPhase, rx_phase = RxPhase, updates = Updates, first_tx_pn = FirstTxPn, first_rx_pn = FirstRxPn, tx_key_sl = TxKeySl, tx_iv = TxIv, tx_hp_sl = TxHpSl, tx_hp = TxHp, rx_key_sl = RxKeySl, rx_iv = RxIv, rx_hp_sl = RxHpSl, rx_hp = RxHp, prev_rx_key_sl = PrevRxKeySl, prev_rx_iv = PrevRxIv, next_rx_sec_sl = NextRxSecSl, next_rx_key_sl = NextRxKeySl, next_rx_iv = NextRxIv, tx_pkts = TxPkts, rx_fails = RxFails, integ_limit = IntegLimit, conf_limit = ConfLimit}.
qslotku_p(X) -> is_record(X, qslotku).
qslotku_cipher(#qslotku{cipher = Val}) -> Val.
qslotku_with_cipher(Rec, Val) -> Rec#qslotku{cipher = Val}.
qslotku_tx_sec_sl(#qslotku{tx_sec_sl = Val}) -> Val.
qslotku_with_tx_sec_sl(Rec, Val) -> Rec#qslotku{tx_sec_sl = Val}.
qslotku_rx_sec_sl(#qslotku{rx_sec_sl = Val}) -> Val.
qslotku_with_rx_sec_sl(Rec, Val) -> Rec#qslotku{rx_sec_sl = Val}.
qslotku_tx_phase(#qslotku{tx_phase = Val}) -> Val.
qslotku_with_tx_phase(Rec, Val) -> Rec#qslotku{tx_phase = Val}.
qslotku_rx_phase(#qslotku{rx_phase = Val}) -> Val.
qslotku_with_rx_phase(Rec, Val) -> Rec#qslotku{rx_phase = Val}.
qslotku_updates(#qslotku{updates = Val}) -> Val.
qslotku_with_updates(Rec, Val) -> Rec#qslotku{updates = Val}.
qslotku_first_tx_pn(#qslotku{first_tx_pn = Val}) -> Val.
qslotku_with_first_tx_pn(Rec, Val) -> Rec#qslotku{first_tx_pn = Val}.
qslotku_first_rx_pn(#qslotku{first_rx_pn = Val}) -> Val.
qslotku_with_first_rx_pn(Rec, Val) -> Rec#qslotku{first_rx_pn = Val}.
qslotku_tx_key_sl(#qslotku{tx_key_sl = Val}) -> Val.
qslotku_with_tx_key_sl(Rec, Val) -> Rec#qslotku{tx_key_sl = Val}.
qslotku_tx_iv(#qslotku{tx_iv = Val}) -> Val.
qslotku_with_tx_iv(Rec, Val) -> Rec#qslotku{tx_iv = Val}.
qslotku_tx_hp_sl(#qslotku{tx_hp_sl = Val}) -> Val.
qslotku_with_tx_hp_sl(Rec, Val) -> Rec#qslotku{tx_hp_sl = Val}.
qslotku_tx_hp(#qslotku{tx_hp = Val}) -> Val.
qslotku_with_tx_hp(Rec, Val) -> Rec#qslotku{tx_hp = Val}.
qslotku_rx_key_sl(#qslotku{rx_key_sl = Val}) -> Val.
qslotku_with_rx_key_sl(Rec, Val) -> Rec#qslotku{rx_key_sl = Val}.
qslotku_rx_iv(#qslotku{rx_iv = Val}) -> Val.
qslotku_with_rx_iv(Rec, Val) -> Rec#qslotku{rx_iv = Val}.
qslotku_rx_hp_sl(#qslotku{rx_hp_sl = Val}) -> Val.
qslotku_with_rx_hp_sl(Rec, Val) -> Rec#qslotku{rx_hp_sl = Val}.
qslotku_rx_hp(#qslotku{rx_hp = Val}) -> Val.
qslotku_with_rx_hp(Rec, Val) -> Rec#qslotku{rx_hp = Val}.
qslotku_prev_rx_key_sl(#qslotku{prev_rx_key_sl = Val}) -> Val.
qslotku_with_prev_rx_key_sl(Rec, Val) -> Rec#qslotku{prev_rx_key_sl = Val}.
qslotku_prev_rx_iv(#qslotku{prev_rx_iv = Val}) -> Val.
qslotku_with_prev_rx_iv(Rec, Val) -> Rec#qslotku{prev_rx_iv = Val}.
qslotku_next_rx_sec_sl(#qslotku{next_rx_sec_sl = Val}) -> Val.
qslotku_with_next_rx_sec_sl(Rec, Val) -> Rec#qslotku{next_rx_sec_sl = Val}.
qslotku_next_rx_key_sl(#qslotku{next_rx_key_sl = Val}) -> Val.
qslotku_with_next_rx_key_sl(Rec, Val) -> Rec#qslotku{next_rx_key_sl = Val}.
qslotku_next_rx_iv(#qslotku{next_rx_iv = Val}) -> Val.
qslotku_with_next_rx_iv(Rec, Val) -> Rec#qslotku{next_rx_iv = Val}.
qslotku_tx_pkts(#qslotku{tx_pkts = Val}) -> Val.
qslotku_with_tx_pkts(Rec, Val) -> Rec#qslotku{tx_pkts = Val}.
qslotku_rx_fails(#qslotku{rx_fails = Val}) -> Val.
qslotku_with_rx_fails(Rec, Val) -> Rec#qslotku{rx_fails = Val}.
qslotku_integ_limit(#qslotku{integ_limit = Val}) -> Val.
qslotku_with_integ_limit(Rec, Val) -> Rec#qslotku{integ_limit = Val}.
qslotku_conf_limit(#qslotku{conf_limit = Val}) -> Val.
qslotku_with_conf_limit(Rec, Val) -> Rec#qslotku{conf_limit = Val}.

make_skuopenres(Status, Pn, Payload, B0, Ku, RotateTx) -> #skuopenres{status = Status, pn = Pn, payload = Payload, b0 = B0, ku = Ku, rotate_tx = RotateTx}.
skuopenres_p(X) -> is_record(X, skuopenres).
skuopenres_status(#skuopenres{status = Val}) -> Val.
skuopenres_with_status(Rec, Val) -> Rec#skuopenres{status = Val}.
skuopenres_pn(#skuopenres{pn = Val}) -> Val.
skuopenres_with_pn(Rec, Val) -> Rec#skuopenres{pn = Val}.
skuopenres_payload(#skuopenres{payload = Val}) -> Val.
skuopenres_with_payload(Rec, Val) -> Rec#skuopenres{payload = Val}.
skuopenres_b0(#skuopenres{b0 = Val}) -> Val.
skuopenres_with_b0(Rec, Val) -> Rec#skuopenres{b0 = Val}.
skuopenres_ku(#skuopenres{ku = Val}) -> Val.
skuopenres_with_ku(Rec, Val) -> Rec#skuopenres{ku = Val}.
skuopenres_rotate_tx(#skuopenres{rotate_tx = Val}) -> Val.
skuopenres_with_rotate_tx(Rec, Val) -> Rec#skuopenres{rotate_tx = Val}.

%% RFC 8446 / 9001 HkdfLabel wire encoding for secret-slot-hkdf-expand / -iv12.
% local
% -spec sku_hkdf_info(integer(), string()) -> string().
sku_hkdf_info(OutLen, Label) ->
    Full = ("tls13 " ++ Label),
    (bytes_byte(((OutLen bsr 8) band 255)) ++ bytes_byte((OutLen band 255)) ++ bytes_byte(al_len(Full)) ++ Full ++ bytes_byte(0)).

%% Hash algorithm ID (1=SHA-256, 2=SHA-384) and secret length (32/48) for cipher.
% local
% -spec sku_halg(integer()) -> integer().
sku_halg(Cipher) ->
    case (Cipher =:= acr_quic_crypto:cipher_aes_256_gcm()) of
        true -> 2;
        false -> 1
    end.

%% Secret length in bytes (48 for AES-256-GCM-SHA384, 32 otherwise).
% local
% -spec sku_seclen(integer()) -> integer().
sku_seclen(Cipher) ->
    case (Cipher =:= acr_quic_crypto:cipher_aes_256_gcm()) of
        true -> 48;
        false -> 32
    end.

%% Wipe a SecretSlot handle if positive and live.
% local
% -spec wipe_if(integer()) -> boolean().
wipe_if(H) ->
    case ((H > 0) andalso al_truthy(secret_slot_live_p(H))) of
        true -> secret_slot_wipe_bang(H);
        false -> nil
    end.

%% Empty SecretSlot 1-RTT key state prior to handshake completion.
% -spec sku_empty() -> qslotku().
sku_empty() ->
    make_qslotku(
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
    ).

%% True iff live 1-RTT TX and RX AEAD SecretSlots are installed.
% -spec sku_live_p(qslotku()) -> boolean().
sku_live_p(Sk) ->
    case (qslotku_tx_key_sl(Sk) > 0) of
        true ->
            case al_truthy(secret_slot_live_p(qslotku_tx_key_sl(Sk))) of
                true ->
                    case (qslotku_rx_key_sl(Sk) > 0) of
                        true ->
                            secret_slot_live_p(qslotku_rx_key_sl(Sk));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Initialize QSlotKu from initial 1-RTT application traffic secrets, moving all keys/secrets into SecretSlots
%% and precomputing the next RX key phase directly SecretSlot -> SecretSlot.
% -spec sku_init(integer(), string(), string()) -> qslotku().
sku_init(Cipher, TxSec, RxSec) ->
    Halg = case (al_len(RxSec) =:= 48) of
        true -> 2;
        false -> 1
    end,
    Hl = al_len(RxSec),
    Kl = acr_quic_crypto:quic_key_len(Cipher),
    TSs = secret_slot_from_bytes(TxSec),
    RSs = secret_slot_from_bytes(RxSec),
    TKs = secret_slot_hkdf_expand(Halg, TSs, sku_hkdf_info(Kl, "quic key"), Kl),
    TIv = secret_slot_hkdf_iv12(Halg, TSs, sku_hkdf_info(12, "quic iv")),
    RKs = secret_slot_hkdf_expand(Halg, RSs, sku_hkdf_info(Kl, "quic key"), Kl),
    RIv = secret_slot_hkdf_iv12(Halg, RSs, sku_hkdf_info(12, "quic iv")),
    Aes128 = (Cipher =:= acr_quic_crypto:cipher_aes_128_gcm()),
    THps = case al_truthy(Aes128) of
        true -> secret_slot_hkdf_expand(Halg, TSs, sku_hkdf_info(16, "quic hp"), 16);
        false -> 0
    end,
    THp = case al_truthy(Aes128) of
        true -> "";
        false -> acr_quic_crypto:quic_hkdf_label(TxSec, "quic hp", Kl)
    end,
    RHps = case al_truthy(Aes128) of
        true -> secret_slot_hkdf_expand(Halg, RSs, sku_hkdf_info(16, "quic hp"), 16);
        false -> 0
    end,
    RHp = case al_truthy(Aes128) of
        true -> "";
        false -> acr_quic_crypto:quic_hkdf_label(RxSec, "quic hp", Kl)
    end,
    NrSs = secret_slot_hkdf_expand(Halg, RSs, sku_hkdf_info(Hl, "quic ku"), Hl),
    NrKs = secret_slot_hkdf_expand(Halg, NrSs, sku_hkdf_info(Kl, "quic key"), Kl),
    NrIv = secret_slot_hkdf_iv12(Halg, NrSs, sku_hkdf_info(12, "quic iv")),
    make_qslotku(
        Cipher,
        TSs,
        RSs,
        0,
        0,
        0,
        0,
        0,
        TKs,
        TIv,
        THps,
        THp,
        RKs,
        RIv,
        RHps,
        RHp,
        0,
        "",
        NrSs,
        NrKs,
        NrIv,
        0,
        0,
        acr_quic_crypto:quic_aead_integ_limit(Cipher),
        acr_quic_crypto:quic_aead_conf_limit(Cipher)
    ).

%% True when local 1-RTT Key Update initiation is permitted per RFC 9001 Section 6.2.
% -spec sku_can_initiate(qslotku(), integer()) -> boolean().
sku_can_initiate(Sk, LargestAcked) ->
    case al_truthy(sku_live_p(Sk)) of
        true ->
            case (qslotku_tx_sec_sl(Sk) > 0) of
                true ->
                    case al_truthy(secret_slot_live_p(qslotku_tx_sec_sl(Sk))) of
                        true ->
                            ((qslotku_tx_phase(Sk) =:= qslotku_rx_phase(Sk)) andalso
                                (qslotku_first_tx_pn(Sk) >= 0) andalso
                                (LargestAcked >= qslotku_first_tx_pn(Sk)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Deterministically wipe and clear previous-phase 1-RTT RX SecretSlot once 3-PTO window expires.
% -spec sku_clear_prev_bang(qslotku()) -> qslotku().
sku_clear_prev_bang(Sk) ->
    Psl = qslotku_prev_rx_key_sl(Sk),
    case (Psl =< 0) of
        true -> Sk;
        false ->
            _W = wipe_if(Psl),
            qslotku_with_prev_rx_iv(qslotku_with_prev_rx_key_sl(Sk, 0), "")
    end.

%% Advance local 1-RTT TX SecretSlots to the next key phase directly SecretSlot -> SecretSlot, wiping old TX slots.
% -spec sku_rotate_tx_bang(qslotku(), integer()) -> qslotku().
sku_rotate_tx_bang(Sk, NextPn) ->
    Cipher = qslotku_cipher(Sk),
    OldSs = qslotku_tx_sec_sl(Sk),
    OldKs = qslotku_tx_key_sl(Sk),
    Hl = sku_seclen(Cipher),
    Halg = sku_halg(Cipher),
    Kl = acr_quic_crypto:quic_key_len(Cipher),
    Nss = secret_slot_hkdf_expand(Halg, OldSs, sku_hkdf_info(Hl, "quic ku"), Hl),
    Nks = secret_slot_hkdf_expand(Halg, Nss, sku_hkdf_info(Kl, "quic key"), Kl),
    Niv = secret_slot_hkdf_iv12(Halg, Nss, sku_hkdf_info(12, "quic iv")),
    _W1 = wipe_if(OldKs),
    _W2 = wipe_if(OldSs),
    make_qslotku(
        Cipher,
        Nss,
        qslotku_rx_sec_sl(Sk),
        (qslotku_tx_phase(Sk) bxor 1),
        qslotku_rx_phase(Sk),
        qslotku_updates(Sk),
        NextPn,
        qslotku_first_rx_pn(Sk),
        Nks,
        Niv,
        qslotku_tx_hp_sl(Sk),
        qslotku_tx_hp(Sk),
        qslotku_rx_key_sl(Sk),
        qslotku_rx_iv(Sk),
        qslotku_rx_hp_sl(Sk),
        qslotku_rx_hp(Sk),
        qslotku_prev_rx_key_sl(Sk),
        qslotku_prev_rx_iv(Sk),
        qslotku_next_rx_sec_sl(Sk),
        qslotku_next_rx_key_sl(Sk),
        qslotku_next_rx_iv(Sk),
        0,
        qslotku_rx_fails(Sk),
        qslotku_integ_limit(Sk),
        qslotku_conf_limit(Sk)
    ).

%% Increment the count of packets encrypted under the current 1-RTT TX SecretSlot.
% -spec sku_inc_tx_pkts(qslotku()) -> qslotku().
sku_inc_tx_pkts(Sk) ->
    qslotku_with_tx_pkts(Sk, al_wrap((qslotku_tx_pkts(Sk) + 1))).

%% Record one 1-RTT AEAD authentication failure without mutating any SecretSlot.
% local
% -spec sku_fail(qslotku()) -> skuopenres().
sku_fail(Sk) ->
    make_skuopenres(0, -1, "", 0, qslotku_with_rx_fails(Sk, al_wrap((qslotku_rx_fails(Sk) + 1))), nil).

%% Unprotect a 1-RTT packet using SecretSlot current/prev/next keys WITHOUT committing a candidate Key Update
%% until caller passes state/reserved-bit/dup-PN checks (zero SecretSlot mutation on rejected candidate).
% -spec sku_unprotect_1rtt(qslotku(), string(), integer(), integer(), integer()) -> skuopenres().
sku_unprotect_1rtt(Sk, Pkt, Pnoff, End, Largest) ->
    case (not al_truthy(sku_live_p(Sk))) of
        true -> sku_fail(Sk);
        false ->
            Cipher = qslotku_cipher(Sk),
            U = acr_quic_crypto:unmask_short_slot_cipher(
                Cipher,
                Pkt,
                Pnoff,
                End,
                qslotku_rx_hp_sl(Sk),
                qslotku_rx_hp(Sk),
                Largest
            ),
            case (U =:= nil orelse U =:= []) of
                true -> sku_fail(Sk);
                false ->
                    Pn = acr_quic_crypto:unmaskedshort_pn(U),
                    B0 = acr_quic_crypto:unmaskedshort_b0(U),
                    Kp = ((B0 bsr 2) band 1),
                    Rxp = qslotku_rx_phase(Sk),
                    case (Kp =:= Rxp) of
                        true -> Pt = acr_quic_crypto:open_short_slot_unmasked(
                            Cipher,
                            Pkt,
                            U,
                            End,
                            qslotku_rx_key_sl(Sk),
                            qslotku_rx_iv(Sk)
                        ),
                        case (Pt =:= nil orelse Pt =:= []) of
                            true -> sku_fail(Sk);
                            false ->
                                Sk2 = case (Pn < qslotku_first_rx_pn(Sk)) of
                                    true -> qslotku_with_first_rx_pn(Sk, Pn);
                                    false -> Sk
                                end,
                                make_skuopenres(1, Pn, Pt, B0, Sk2, nil)
                        end;
                        false -> case (Pn < qslotku_first_rx_pn(Sk)) of
                            true -> case (qslotku_prev_rx_key_sl(Sk) > 0) of
                                true ->
                                    Pt_1 = acr_quic_crypto:open_short_slot_unmasked(
                                        Cipher,
                                        Pkt,
                                        U,
                                        End,
                                        qslotku_prev_rx_key_sl(Sk),
                                        qslotku_prev_rx_iv(Sk)
                                    ),
                                    case (Pt_1 =:= nil orelse Pt_1 =:= []) of
                                        true -> sku_fail(Sk);
                                        false -> make_skuopenres(1, Pn, Pt_1, B0, Sk, nil)
                                    end;
                                false -> sku_fail(Sk)
                            end;
                            false -> case ((qslotku_next_rx_key_sl(Sk) =< 0) orelse
                                (not al_truthy(secret_slot_live_p(qslotku_next_rx_key_sl(Sk))))) of
                                true -> sku_fail(Sk);
                                false -> Pt_2 = acr_quic_crypto:open_short_slot_unmasked(
                                    Cipher,
                                    Pkt,
                                    U,
                                    End,
                                    qslotku_next_rx_key_sl(Sk),
                                    qslotku_next_rx_iv(Sk)
                                ),
                                case (Pt_2 =:= nil orelse Pt_2 =:= []) of
                                    true -> sku_fail(Sk);
                                    false -> make_skuopenres(2, Pn, Pt_2, B0, Sk, (not (qslotku_tx_phase(Sk) =:= Kp)))
                                end
                            end
                        end
                    end
            end
    end.

%% Commit an authenticated candidate 1-RTT Key Update: wipes old rx-sec & old prev-rx-key SecretSlots,
%% moves current rx-key into prev-rx-key, promotes next-rx -> current, precomputes fresh next-rx directly
%% SecretSlot -> SecretSlot, and rotates TX if rotate-tx is true.
% -spec sku_commit_rx_bang(qslotku(), integer(), boolean(), integer()) -> qslotku().
sku_commit_rx_bang(Sk, Pn, RotTx, NextTxPn) ->
    Cipher = qslotku_cipher(Sk),
    Hl = sku_seclen(Cipher),
    Halg = sku_halg(Cipher),
    Kl = acr_quic_crypto:quic_key_len(Cipher),
    NewRxSs = qslotku_next_rx_sec_sl(Sk),
    NewRxKs = qslotku_next_rx_key_sl(Sk),
    NewRxIv = qslotku_next_rx_iv(Sk),
    _W1 = wipe_if(qslotku_rx_sec_sl(Sk)),
    _W2 = wipe_if(qslotku_prev_rx_key_sl(Sk)),
    NnSs = secret_slot_hkdf_expand(Halg, NewRxSs, sku_hkdf_info(Hl, "quic ku"), Hl),
    NnKs = secret_slot_hkdf_expand(Halg, NnSs, sku_hkdf_info(Kl, "quic key"), Kl),
    NnIv = secret_slot_hkdf_iv12(Halg, NnSs, sku_hkdf_info(12, "quic iv")),
    Sk1 = make_qslotku(
        Cipher,
        qslotku_tx_sec_sl(Sk),
        NewRxSs,
        qslotku_tx_phase(Sk),
        (qslotku_rx_phase(Sk) bxor 1),
        al_wrap((qslotku_updates(Sk) + 1)),
        qslotku_first_tx_pn(Sk),
        Pn,
        qslotku_tx_key_sl(Sk),
        qslotku_tx_iv(Sk),
        qslotku_tx_hp_sl(Sk),
        qslotku_tx_hp(Sk),
        NewRxKs,
        NewRxIv,
        qslotku_rx_hp_sl(Sk),
        qslotku_rx_hp(Sk),
        qslotku_rx_key_sl(Sk),
        qslotku_rx_iv(Sk),
        NnSs,
        NnKs,
        NnIv,
        qslotku_tx_pkts(Sk),
        qslotku_rx_fails(Sk),
        qslotku_integ_limit(Sk),
        qslotku_conf_limit(Sk)
    ),
    case al_truthy(RotTx) of
        true -> sku_rotate_tx_bang(Sk1, NextTxPn);
        false -> Sk1
    end.

%% Protect a 1-RTT short header packet directly from QSlotKu TX SecretSlots (optional 1200 B path padding).
% -spec sku_protect_1rtt(qslotku(), string(), integer(), integer(), string(), boolean()) -> string().
sku_protect_1rtt(Sk, Dcid, Pn, La, Raw, PadPath) ->
    case (not al_truthy(sku_live_p(Sk))) of
        true -> "";
        false ->
            Payload = case al_truthy(PadPath) of
                true -> acr_quic_wire:pad_short_1200(Raw, al_len(Dcid), Pn, La);
                false -> Raw
            end,
            acr_quic_crypto:protect_short_slot_cipher(
                qslotku_cipher(Sk),
                qslotku_tx_phase(Sk),
                Dcid,
                Pn,
                La,
                Payload,
                qslotku_tx_key_sl(Sk),
                qslotku_tx_iv(Sk),
                qslotku_tx_hp_sl(Sk),
                qslotku_tx_hp(Sk)
            )
    end.

%% Build a padded migration probe packet directly from QSlotKu TX SecretSlots if anti-amplification permits.
% -spec sku_mig_finish_probe(acr_quic_cc:qpath(), qslotku(), string(), integer(), integer(), string()) -> {acr_quic_cc:qpath(), boolean()}.
sku_mig_finish_probe(P1, Sk, Dcid, Pn, La, Raw) ->
    Ppkt = sku_protect_1rtt(Sk, Dcid, Pn, La, Raw, acr_quic_cc:path_amp_ok(P1, 1200)),
    Ok = case (al_len(Ppkt) > 0) of true -> acr_quic_cc:path_amp_ok(P1, al_len(Ppkt)); false -> nil end,
    al_cons(case al_truthy(Ok) of
    true -> acr_quic_cc:qpath_with_probe(acr_quic_cc:path_add_tx(P1, al_len(Ppkt)), Ppkt);
    false -> P1
end, Ok).

%% Deterministically wipe (store-rel + fence) every live SecretSlot owned by QSlotKu.
% -spec sku_wipe_bang(qslotku()) -> qslotku().
sku_wipe_bang(Sk) ->
    _1 = wipe_if(qslotku_tx_sec_sl(Sk)),
    _2 = wipe_if(qslotku_rx_sec_sl(Sk)),
    _3 = wipe_if(qslotku_tx_key_sl(Sk)),
    _4 = wipe_if(qslotku_rx_key_sl(Sk)),
    _5 = wipe_if(qslotku_prev_rx_key_sl(Sk)),
    _6 = wipe_if(qslotku_next_rx_sec_sl(Sk)),
    _7 = wipe_if(qslotku_next_rx_key_sl(Sk)),
    _8 = wipe_if(qslotku_tx_hp_sl(Sk)),
    _9 = wipe_if(qslotku_rx_hp_sl(Sk)),
    sku_empty().

make_hsstepres(Err, Reason, Hs, Flow, C0, C1, HsTx, HsRx, ApTx, ApRx, Est, Discard) -> #hsstepres{err = Err, reason = Reason, hs = Hs, flow = Flow, c0 = C0, c1 = C1, hs_tx = HsTx, hs_rx = HsRx, ap_tx = ApTx, ap_rx = ApRx, est = Est, discard = Discard}.
hsstepres_p(X) -> is_record(X, hsstepres).
hsstepres_err(#hsstepres{err = Val}) -> Val.
hsstepres_with_err(Rec, Val) -> Rec#hsstepres{err = Val}.
hsstepres_reason(#hsstepres{reason = Val}) -> Val.
hsstepres_with_reason(Rec, Val) -> Rec#hsstepres{reason = Val}.
hsstepres_hs(#hsstepres{hs = Val}) -> Val.
hsstepres_with_hs(Rec, Val) -> Rec#hsstepres{hs = Val}.
hsstepres_flow(#hsstepres{flow = Val}) -> Val.
hsstepres_with_flow(Rec, Val) -> Rec#hsstepres{flow = Val}.
hsstepres_c0(#hsstepres{c0 = Val}) -> Val.
hsstepres_with_c0(Rec, Val) -> Rec#hsstepres{c0 = Val}.
hsstepres_c1(#hsstepres{c1 = Val}) -> Val.
hsstepres_with_c1(Rec, Val) -> Rec#hsstepres{c1 = Val}.
hsstepres_hs_tx(#hsstepres{hs_tx = Val}) -> Val.
hsstepres_with_hs_tx(Rec, Val) -> Rec#hsstepres{hs_tx = Val}.
hsstepres_hs_rx(#hsstepres{hs_rx = Val}) -> Val.
hsstepres_with_hs_rx(Rec, Val) -> Rec#hsstepres{hs_rx = Val}.
hsstepres_ap_tx(#hsstepres{ap_tx = Val}) -> Val.
hsstepres_with_ap_tx(Rec, Val) -> Rec#hsstepres{ap_tx = Val}.
hsstepres_ap_rx(#hsstepres{ap_rx = Val}) -> Val.
hsstepres_with_ap_rx(Rec, Val) -> Rec#hsstepres{ap_rx = Val}.
hsstepres_est(#hsstepres{est = Val}) -> Val.
hsstepres_with_est(Rec, Val) -> Rec#hsstepres{est = Val}.
hsstepres_discard(#hsstepres{discard = Val}) -> Val.
hsstepres_with_discard(Rec, Val) -> Rec#hsstepres{discard = Val}.

%% Construct an error handshake step result.
% local
% -spec hs_err(integer(), string(), acr_quic_wire:qhs(), acr_quic_wire:qflow()) -> hsstepres().
hs_err(Code, Reason, Hs, Fl) ->
    make_hsstepres(Code, Reason, Hs, Fl, "", "", "", "", "", "", nil, 0).

%% Construct a successful handshake step result updating only hs and flow.
% local
% -spec hs_ok(acr_quic_wire:qhs(), acr_quic_wire:qflow()) -> hsstepres().
hs_ok(Hs, Fl) ->
    make_hsstepres(-1, "", Hs, Fl, "", "", "", "", "", "", nil, 0).

%% Drop ephemeral private material, handshake secrets, and transcript once handshake completes so live QHs cannot
%% reconstruct initial 1-RTT secrets after key updates.
% local
% -spec qhs_scrub(acr_quic_wire:qhs(), integer()) -> acr_quic_wire:qhs().
qhs_scrub(Hs, Step) ->
    acr_quic_wire:make_qhs(
        "",
        "",
        "",
        "",
        "",
        "",
        "",
        acr_quic_wire:qhs_peer_key(Hs),
        Step,
        acr_quic_wire:qhs_cipher(Hs),
        acr_quic_wire:qhs_cipher_pref(Hs)
    ).

%% Client: ServerHello -> cipher suite, X25519/X25519MLKEM768 secret, handshake traffic secrets.
% local
% -spec hs_cli_sh(acr_quic_wire:qhs(), acr_quic_wire:qflow(), string(), string()) -> hsstepres().
hs_cli_sh(Hs, Fl, Body, Raw) ->
    Sh = acr_quic_crypto:tls_parse_sh(Body, acr_quic_wire:qhs_cipher_pref(Hs)),
    case (Sh =:= nil orelse Sh =:= []) of
        true -> hs_err(306, "bad ServerHello", Hs, Fl);
        false ->
            Cipher = al_car(Sh),
            Shared = acr_quic_crypto:quic_cli_kex(acr_quic_wire:qhs_priv(Hs), al_cdr(Sh)),
            case (al_len(Shared) =:= 0) of
                true -> hs_err(303, "degenerate key share", Hs, Fl);
                false ->
                    Tr = (acr_quic_wire:qhs_transcript(Hs) ++ Raw),
                    Sec = acr_quic_wire:hs_secrets(Shared, acr_tls_crypto:tls_th(Cipher, Tr)),
                    Hs2 = acr_quic_wire:qhs_with_priv(
                        acr_quic_wire:qhs_with_cipher(
                            acr_quic_wire:qhs_with_step(
                                acr_quic_wire:qhs_with_s_hs(
                                    acr_quic_wire:qhs_with_c_hs(
                                        acr_quic_wire:qhs_with_hs_secret(acr_quic_wire:qhs_with_transcript(Hs, Tr), al_nth(0, Sec)),
                                        al_nth(1, Sec)
                                    ),
                                    al_nth(2, Sec)
                                ),
                                1
                            ),
                            Cipher
                        ),
                        ""
                    ),
                    make_hsstepres(-1, "", Hs2, Fl, "", "", al_nth(1, Sec), al_nth(2, Sec), "", "", nil, 0)
            end
    end.

%% Client: EncryptedExtensions -> ALPN check and peer transport parameters.
% local
% -spec hs_cli_ee(acr_quic_wire:qhs(), acr_quic_wire:qflow(), string(), string(), string(), string(), string()) -> hsstepres().
hs_cli_ee(Hs, Fl, Alpn, Dcid, Odcid, Body, Raw) ->
    Ee = acr_quic_crypto:tls_parse_ee(Body),
    case (Ee =:= nil orelse Ee =:= []) of
        true -> hs_err(306, "bad EncryptedExtensions", Hs, Fl);
        false ->
            Tpm = acr_quic_wire:decode_tp(al_cdr(Ee), 0, #{}),
            case (not (al_car(Ee) =:= Alpn)) of
                true -> hs_err(376, "ALPN mismatch", Hs, Fl);
                false -> case (Tpm =:= nil orelse Tpm =:= []) of
                    true -> hs_err(8, "malformed transport parameters", Hs, Fl);
                    false -> Fl2 = acr_quic_wire:peer_tp_flow(Tpm, Fl, true, Dcid, Odcid),
                    case (Fl2 =:= nil orelse Fl2 =:= []) of
                        true -> hs_err(8, "transport parameter error", Hs, Fl);
                        false ->
                            hs_ok(
                                acr_quic_wire:qhs_with_step(
                                    acr_quic_wire:qhs_with_transcript(Hs, (acr_quic_wire:qhs_transcript(Hs) ++ Raw)),
                                    2
                                ),
                                Fl2
                            )
                    end
                end
            end
    end.

%% Client: Certificate (X.509 DER Ed25519 or ML-DSA-44/65/87) -> extract the leaf public key and verify the pin.
% local
% -spec hs_cli_cert(acr_quic_wire:qhs(), acr_quic_wire:qflow(), string(), string(), string()) -> hsstepres().
hs_cli_cert(Hs, Fl, Pin, Body, Raw) ->
    Ck = acr_quic_crypto:tls_parse_cert_key(Body),
    Pub = case (Ck =:= nil orelse Ck =:= []) of
        true -> "";
        false -> al_cdr(Ck)
    end,
    case (al_len(Pub) =:= 0) of
        true -> hs_err(298, "bad certificate", Hs, Fl);
        false -> case ((al_len(Pin) > 0) andalso (not (Pin =:= Pub))) of
            true -> hs_err(298, "server key does not match pin", Hs, Fl);
            false -> hs_ok(
                acr_quic_wire:qhs_with_step(
                    acr_quic_wire:qhs_with_peer_key(
                        acr_quic_wire:qhs_with_transcript(Hs, (acr_quic_wire:qhs_transcript(Hs) ++ Raw)),
                        Pub
                    ),
                    3
                ),
                Fl
            )
        end
    end.

%% Client: CertificateVerify -> Ed25519 or ML-DSA proof of possession over the suite's transcript hash.
% local
% -spec hs_cli_cv(acr_quic_wire:qhs(), acr_quic_wire:qflow(), string(), string()) -> hsstepres().
hs_cli_cv(Hs, Fl, Body, Raw) ->
    Th = acr_tls_crypto:tls_th(acr_quic_wire:qhs_cipher(Hs), acr_quic_wire:qhs_transcript(Hs)),
    Cv = acr_quic_crypto:tls_parse_cv(Body),
    case ((Cv =:= nil orelse Cv =:= []) orelse
        (not al_truthy(acr_quic_crypto:quic_cv_verify(acr_quic_wire:qhs_peer_key(Hs), al_car(Cv), al_cdr(Cv), Th)))) of
        true -> hs_err(307, "CertificateVerify failed", Hs, Fl);
        false ->
            hs_ok(
                acr_quic_wire:qhs_with_step(
                    acr_quic_wire:qhs_with_transcript(Hs, (acr_quic_wire:qhs_transcript(Hs) ++ Raw)),
                    4
                ),
                Fl
            )
    end.

%% Client: server Finished -> 1-RTT secrets, client Finished, discard Initial space.
% local
% -spec hs_cli_fin(acr_quic_wire:qhs(), acr_quic_wire:qflow(), string(), string()) -> hsstepres().
hs_cli_fin(Hs, Fl, Body, Raw) ->
    Expect = acr_quic_wire:finished_mac(
        acr_quic_wire:qhs_s_hs(Hs),
        acr_tls_crypto:tls_th(acr_quic_wire:qhs_cipher(Hs), acr_quic_wire:qhs_transcript(Hs))
    ),
    case (not al_truthy(acr_quic_wire:ct_eq(Body, Expect))) of
        true -> hs_err(307, "server Finished mismatch", Hs, Fl);
        false ->
            Tr = (acr_quic_wire:qhs_transcript(Hs) ++ Raw),
            Th = acr_tls_crypto:tls_th(acr_quic_wire:qhs_cipher(Hs), Tr),
            Aps = acr_quic_wire:ap_secrets(acr_quic_wire:qhs_hs_secret(Hs), Th),
            Cfin = acr_quic_wire:hs_wrap(20, acr_quic_wire:finished_mac(acr_quic_wire:qhs_c_hs(Hs), Th)),
            Hs2 = qhs_scrub(Hs, 5),
            make_hsstepres(-1, "", Hs2, Fl, "", Cfin, "", "", al_car(Aps), al_cdr(Aps), true, 1)
    end.

%% Server: ClientHello -> ServerHello, full server flight, handshake and 1-RTT traffic secrets.
% local
% -spec hs_srv_ch(acr_quic_wire:qhs(), acr_quic_wire:qflow(), string(), string(), string(), string(), string(), string(), string(), string()) -> hsstepres().
hs_srv_ch(Hs, Fl, Alpn, Seed, Pub, Dcid, Odcid, LocalTp, Body, Raw) ->
    Ch = acr_quic_crypto:tls_parse_ch(Body, Alpn, acr_quic_wire:qhs_cipher_pref(Hs)),
    case (not (acr_quic_crypto:tlschparsed_err(Ch) =:= 0)) of
        true -> hs_err(acr_quic_crypto:tlschparsed_err(Ch), "bad ClientHello", Hs, Fl);
        false ->
            Tpm = acr_quic_wire:decode_tp(acr_quic_crypto:tlschparsed_tp(Ch), 0, #{}),
            Kx = acr_quic_crypto:quic_srv_kex(acr_quic_wire:qhs_priv(Hs), acr_quic_crypto:tlschparsed_peer_pub(Ch)),
            case (Tpm =:= nil orelse Tpm =:= []) of
                true -> hs_err(8, "malformed transport parameters", Hs, Fl);
                false -> case (al_len(al_cdr(Kx)) =:= 0) of
                    true -> hs_err(303, "degenerate key share", Hs, Fl);
                    false -> case (not al_truthy(acr_quic_crypto:tls_ch_sig_offered(Body, acr_quic_crypto:quic_server_scheme(Seed, Pub)))) of
                        true -> hs_err(296, "no common signature algorithm", Hs, Fl);
                        false -> Fl2 = acr_quic_wire:peer_tp_flow(Tpm, Fl, nil, Dcid, Odcid),
                        case (Fl2 =:= nil orelse Fl2 =:= []) of
                            true -> hs_err(8, "transport parameter error", Hs, Fl);
                            false ->
                                Cipher = acr_quic_crypto:tlschparsed_cipher(Ch),
                                Sh = acr_quic_crypto:tls_build_sh(
                                    acr_quic_wire:qhs_random(Hs),
                                    acr_quic_crypto:tlschparsed_session_id(Ch),
                                    Cipher,
                                    al_car(Kx)
                                ),
                                Tr1 = (Raw ++ Sh),
                                Sec = acr_quic_wire:hs_secrets(al_cdr(Kx), acr_tls_crypto:tls_th(Cipher, Tr1)),
                                Ee = acr_quic_crypto:tls_build_ee(acr_quic_crypto:tlschparsed_alpn(Ch), LocalTp),
                                Cert = acr_quic_crypto:tls_build_cert(acr_quic_crypto:quic_server_cert(Seed, Pub)),
                                Tr2 = (Tr1 ++ Ee ++ Cert),
                                Cv = acr_quic_crypto:quic_server_cv(
                                    Seed,
                                    Pub,
                                    acr_tls_crypto:tls_th(Cipher, Tr2),
                                    acr_tls:hkdf_expand_label(acr_quic_wire:qhs_priv(Hs), "quic mldsa rnd", "", 32)
                                ),
                                Tr3 = (Tr2 ++ Cv),
                                Sfin = acr_quic_wire:hs_wrap(
                                    20,
                                    acr_quic_wire:finished_mac(al_nth(2, Sec), acr_tls_crypto:tls_th(Cipher, Tr3))
                                ),
                                Tr4 = (Tr3 ++ Sfin),
                                Aps = acr_quic_wire:ap_secrets(al_nth(0, Sec), acr_tls_crypto:tls_th(Cipher, Tr4)),
                                Hs2 = acr_quic_wire:qhs_with_priv(
                                    acr_quic_wire:qhs_with_cipher(
                                        acr_quic_wire:qhs_with_step(
                                            acr_quic_wire:qhs_with_s_hs(
                                                acr_quic_wire:qhs_with_c_hs(
                                                    acr_quic_wire:qhs_with_hs_secret(acr_quic_wire:qhs_with_transcript(Hs, Tr4), al_nth(0, Sec)),
                                                    al_nth(1, Sec)
                                                ),
                                                al_nth(2, Sec)
                                            ),
                                            11
                                        ),
                                        Cipher
                                    ),
                                    ""
                                ),
                                make_hsstepres(
                                    -1,
                                    "",
                                    Hs2,
                                    Fl2,
                                    Sh,
                                    (Ee ++ Cert ++ Cv ++ Sfin),
                                    al_nth(2, Sec),
                                    al_nth(1, Sec),
                                    al_cdr(Aps),
                                    al_car(Aps),
                                    nil,
                                    0
                                )
                        end
                    end
                end
            end
    end.

%% Server: client Finished -> verify MAC, scrub handshake secrets, and mark handshake established.
% local
% -spec hs_srv_fin(acr_quic_wire:qhs(), acr_quic_wire:qflow(), string()) -> hsstepres().
hs_srv_fin(Hs, Fl, Body) ->
    Expect = acr_quic_wire:finished_mac(
        acr_quic_wire:qhs_c_hs(Hs),
        acr_tls_crypto:tls_th(acr_quic_wire:qhs_cipher(Hs), acr_quic_wire:qhs_transcript(Hs))
    ),
    case (not al_truthy(acr_quic_wire:ct_eq(Body, Expect))) of
        true -> hs_err(307, "client Finished mismatch", Hs, Fl);
        false -> make_hsstepres(-1, "", qhs_scrub(Hs, 12), Fl, "", "", "", "", "", "", true, 2)
    end.

%% Dispatch one complete TLS 1.3 handshake message by role, space, and expected step.
% -spec hs_step_msg(boolean(), integer(), integer(), acr_quic_wire:qhs(), acr_quic_wire:qflow(), string(), string(), string(), string(), string(), string(), string(), string()) -> hsstepres().
hs_step_msg(Cl, I, Mt, Hs, Fl, Alpn, Seed, Pub, Dcid, Odcid, LocalTp, Body, Raw) ->
    Step = acr_quic_wire:qhs_step(Hs),
    case (al_truthy(Cl) andalso (I =:= 0) andalso (Mt =:= 2) andalso (Step =:= 0)) of
        true -> hs_cli_sh(Hs, Fl, Body, Raw);
        false -> case (al_truthy(Cl) andalso (I =:= 1) andalso (Mt =:= 8) andalso (Step =:= 1)) of
            true -> hs_cli_ee(Hs, Fl, Alpn, Dcid, Odcid, Body, Raw);
            false -> case (al_truthy(Cl) andalso (I =:= 1) andalso (Mt =:= 11) andalso (Step =:= 2)) of
                true -> hs_cli_cert(Hs, Fl, Pub, Body, Raw);
                false -> case (al_truthy(Cl) andalso (I =:= 1) andalso (Mt =:= 15) andalso (Step =:= 3)) of
                    true -> hs_cli_cv(Hs, Fl, Body, Raw);
                    false -> case (al_truthy(Cl) andalso (I =:= 1) andalso (Mt =:= 20) andalso (Step =:= 4)) of
                        true -> hs_cli_fin(Hs, Fl, Body, Raw);
                        false -> case ((not al_truthy(Cl)) andalso (I =:= 0) andalso (Mt =:= 1) andalso (Step =:= 10)) of
                            true -> hs_srv_ch(Hs, Fl, Alpn, Seed, Pub, Dcid, Odcid, LocalTp, Body, Raw);
                            false -> case ((not al_truthy(Cl)) andalso (I =:= 1) andalso (Mt =:= 20) andalso (Step =:= 11)) of
                                true -> hs_srv_fin(Hs, Fl, Body);
                                false -> hs_err(266, "unexpected handshake message", Hs, Fl)
                            end
                        end
                    end
                end
            end
        end
    end.

make_streampartres(Err, Msg, Streams, New, Flow) -> #streampartres{err = Err, msg = Msg, streams = Streams, new = New, flow = Flow}.
streampartres_p(X) -> is_record(X, streampartres).
streampartres_err(#streampartres{err = Val}) -> Val.
streampartres_with_err(Rec, Val) -> Rec#streampartres{err = Val}.
streampartres_msg(#streampartres{msg = Val}) -> Val.
streampartres_with_msg(Rec, Val) -> Rec#streampartres{msg = Val}.
streampartres_streams(#streampartres{streams = Val}) -> Val.
streampartres_with_streams(Rec, Val) -> Rec#streampartres{streams = Val}.
streampartres_new(#streampartres{new = Val}) -> Val.
streampartres_with_new(Rec, Val) -> Rec#streampartres{new = Val}.
streampartres_flow(#streampartres{flow = Val}) -> Val.
streampartres_with_flow(Rec, Val) -> Rec#streampartres{flow = Val}.

%% Implicitly open peer streams of one type with indices from..to in O(n) via reversed accumulation (RFC 9000 3.2).
% local
% -spec open_peer_acc(boolean(), boolean(), integer(), integer(), integer(), #{integer() => acr_quic_wire:qstream()}, list(integer()), list(integer()), acr_quic_wire:qflow()) -> streampartres().
open_peer_acc(Cl, Uni, From, To, Msd, Sm, Acc, Ns, Fl) ->
    case (From > To) of
        true ->
            make_streampartres(
                -1,
                "",
                Sm,
                (Ns ++ lists:reverse(Acc)),
                case al_truthy(Uni) of
                    true -> acr_quic_wire:qflow_with_peer_uni_count(Fl, al_wrap((To + 1)));
                    false -> acr_quic_wire:qflow_with_peer_bidi_count(Fl, al_wrap((To + 1)))
                end
            );
        false ->
            Sid = al_wrap((al_wrap((From * 4)) + al_wrap((case al_truthy(Cl) of
    true -> 1;
    false -> 0
end + case al_truthy(Uni) of
    true -> 2;
    false -> 0
end)))),
            St = acr_quic_wire:new_stream(
                Sid,
                case al_truthy(Uni) of
                    true -> 0;
                    false -> acr_quic_wire:qflow_peer_sd_bl(Fl)
                end,
                Msd
            ),
            open_peer_acc(Cl, Uni, al_wrap((From + 1)), To, Msd, al_put(Sm, Sid, St), al_cons(Sid, Acc), Ns, Fl)
    end.

%% Implicitly open peer streams of one type with indices from..to (RFC 9000 Section 3.2).
% local
% -spec open_peer_loop(boolean(), boolean(), integer(), integer(), integer(), #{integer() => acr_quic_wire:qstream()}, list(integer()), acr_quic_wire:qflow()) -> streampartres().
open_peer_loop(Cl, Uni, From, To, Msd, Sm, Ns, Fl) ->
    open_peer_acc(Cl, Uni, From, To, Msd, Sm, nil, Ns, Fl).

%% Validate a receive-side (send-side = nil) or send-side (send-side = t) stream frame,
%% enforcing direction/limits and opening implicit peer streams as required by RFC 9000 Section 3.2.
% -spec stream_part_check(boolean(), boolean(), integer(), string(), integer(), #{integer() => acr_quic_wire:qstream()}, list(integer()), acr_quic_wire:qflow()) -> streampartres().
stream_part_check(Cl, SendSide, Sid, What, Msd, Sm, Ns, Fl) ->
    Local = ((Sid band 1) =:= case al_truthy(Cl) of
    true -> 0;
    false -> 1
end),
    Uni = acr_quic_wire:uni_sid(Sid),
    Idx = (Sid bsr 2),
    case ((not al_truthy(SendSide)) andalso al_truthy(Local) andalso al_truthy(Uni)) of
        true -> make_streampartres(5, (What ++ " on send-only stream"), Sm, Ns, Fl);
        false -> case (al_truthy(SendSide) andalso al_truthy(Uni) andalso (not al_truthy(Local))) of
            true -> make_streampartres(5, (What ++ " on receive-only stream"), Sm, Ns, Fl);
            false -> case maps:is_key(Sid, Sm) of
                true -> make_streampartres(-1, "", Sm, Ns, Fl);
                false -> case al_truthy(Local) of
                    true -> Nxt = case (al_truthy(SendSide) andalso al_truthy(Uni)) of
                        true -> acr_quic_wire:qflow_next_uni(Fl);
                        false -> acr_quic_wire:qflow_next_bidi(Fl)
                    end,
                    case (Idx < Nxt) of
                        true -> make_streampartres(-1, "", Sm, Ns, Fl);
                        false -> make_streampartres(5, (What ++ " on unopened stream"), Sm, Ns, Fl)
                    end;
                    false -> Cnt = case ((not al_truthy(SendSide)) andalso al_truthy(Uni)) of
                        true -> acr_quic_wire:qflow_peer_uni_count(Fl);
                        false -> acr_quic_wire:qflow_peer_bidi_count(Fl)
                    end,
                    Lim = case ((not al_truthy(SendSide)) andalso al_truthy(Uni)) of
                        true -> acr_quic_wire:qflow_our_max_uni(Fl);
                        false -> acr_quic_wire:qflow_our_max_bidi(Fl)
                    end,
                    case (Idx < Cnt) of
                        true -> make_streampartres(-1, "", Sm, Ns, Fl);
                        false -> case (Idx >= Lim) of
                            true -> make_streampartres(4, "stream limit exceeded", Sm, Ns, Fl);
                            false -> open_peer_loop(
                                Cl,
                                case (not al_truthy(SendSide)) of true -> Uni; false -> nil end,
                                Cnt,
                                Idx,
                                Msd,
                                Sm,
                                Ns,
                                Fl
                            )
                        end
                    end
                end
            end
        end
    end.

%% Build a padded RFC 9000 Section 8.2.1 1-RTT migration probe packet if candidate-path budget allows.
% -spec mig_build_probe(integer(), integer(), string(), integer(), integer(), string(), string(), string(), string(), boolean()) -> string().
mig_build_probe(Cipher, Phase, Dcid, Pn, La, Raw, Key, Iv, Hp, Pad1200) ->
    Pl = case al_truthy(Pad1200) of
        true -> acr_quic_wire:pad_short_1200(Raw, al_len(Dcid), Pn, La);
        false -> Raw
    end,
    acr_quic_crypto:protect_short_cipher(Cipher, Phase, Dcid, Pn, La, Pl, Key, Iv, Hp).

%% Fold newly acknowledged packets ps (in order) through CUBIC.
% local
% -spec ack_cc_fold(acr_quic_wire:qcong(), list(acr_quic_wire:qsent(F)), integer()) -> acr_quic_wire:qcong().
ack_cc_fold(Cc, Ps, Now) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Cc;
        false -> ack_cc_fold(acr_quic_cc:cubic_on_ack(Cc, al_car(Ps), Now), al_cdr(Ps), Now)
    end.

%% Retire the packets ps that the ACK ranges rs cover from SentTree (one O(log n) range cut per ACK range,
%% not one delete per packet) and fold them through CUBIC, without copying QConn.
% -spec ack_fold(acr_quic_wire:senttree(F), acr_quic_wire:qcong(), list(acr_quic_wire:qsent(F)), list({integer(), integer()}), integer()) -> {acr_quic_wire:senttree(F), acr_quic_wire:qcong()}.
ack_fold(Sent, Cc, Ps, Rs, Now) ->
    al_cons(acr_quic_wire:sn_del_acked(Sent, Rs), ack_cc_fold(Cc, Ps, Now)).

%% True when both receive and transmit directions of stream st are finished so it can be garbage collected.
% -spec stream_gc_ready(acr_quic_wire:qstream(), boolean(), boolean()) -> boolean().
stream_gc_ready(St, Local, Uni) ->
    case ((al_truthy(Uni) andalso al_truthy(Local)) orelse
        al_truthy(acr_quic_wire:qstream_fin_delivered(St)) orelse
        (acr_quic_wire:qstream_rx_reset(St) >= 0)) of
        true ->
            case case al_truthy(Uni) of true -> (not al_truthy(Local)); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case acr_quic_wire:qstream_tx_reset(St) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            acr_quic_wire:stream_tx_done(St)
                    end
            end;
        false -> nil
    end.

make_rxpull(Data, Rest, RestLen, Fin) -> #rxpull{data = Data, rest = Rest, rest_len = RestLen, fin = Fin}.
rxpull_p(X) -> is_record(X, rxpull).
rxpull_data(#rxpull{data = Val}) -> Val.
rxpull_with_data(Rec, Val) -> Rec#rxpull{data = Val}.
rxpull_rest(#rxpull{rest = Val}) -> Val.
rxpull_with_rest(Rec, Val) -> Rec#rxpull{rest = Val}.
rxpull_rest_len(#rxpull{rest_len = Val}) -> Val.
rxpull_with_rest_len(Rec, Val) -> Rec#rxpull{rest_len = Val}.
rxpull_fin(#rxpull{fin = Val}) -> Val.
rxpull_with_fin(Rec, Val) -> Rec#rxpull{fin = Val}.

%% Take leading chunks from forward-ordered xs up to max-bytes (always taking at least one chunk).
% local
% -spec take_rx_chunks(list(string()), integer(), integer(), list(string())) -> {list(string()), list(string())}.
take_rx_chunks(Xs, MaxB, Got, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [lists:reverse(Acc)];
        false ->
            C = al_car(Xs),
            N = al_len(C),
            case ((not (Acc =:= nil orelse Acc =:= [])) andalso (al_wrap((Got + N)) > MaxB)) of
                true -> al_cons(lists:reverse(Acc), Xs);
                false -> take_rx_chunks(al_cdr(Xs), MaxB, al_wrap((Got + N)), al_cons(C, Acc))
            end
    end.

%% Pull up to max-b bytes from reversed ready queue rq (total length rlen), preserving chunk order.
% -spec pull_rx_chunks(list(string()), integer(), boolean(), integer()) -> rxpull().
pull_rx_chunks(Rq, Rlen, FinAll, MaxB) ->
    case (Rq =:= nil orelse Rq =:= []) of
        true -> make_rxpull("", nil, 0, FinAll);
        false -> case (Rlen =< MaxB) of
            true -> Data = case al_null(al_cdr(Rq)) of
                true -> al_car(Rq);
                false -> bytes_concat(lists:reverse(Rq))
            end,
            make_rxpull(Data, nil, 0, FinAll);
            false -> Fwd = lists:reverse(Rq),
            Tk = take_rx_chunks(Fwd, MaxB, 0, nil),
            Taken = al_car(Tk),
            Rem = al_cdr(Tk),
            Data_1 = case al_null(al_cdr(Taken)) of
                true -> al_car(Taken);
                false -> bytes_concat(Taken)
            end,
            make_rxpull(
                Data_1,
                lists:reverse(Rem),
                al_wrap((Rlen - al_len(Data_1))),
                case al_truthy(FinAll) of true -> (Rem =:= nil orelse Rem =:= []); false -> nil end
            )
        end
    end.

%% Stream st with its whole send side replaced in one record copy: head chunk, read position in it, forward
%% (q) and reversed (rq) tail chunks, unsent byte total, next send offset, FIN requested and FIN sent.
% local
% -spec with_tx(acr_quic_wire:qstream(), string(), integer(), list(string()), list(string()), integer(), integer(), boolean(), boolean()) -> acr_quic_wire:qstream().
with_tx(St, Head, Pos, Q, Rq, Unsent, Off, Fin, FinSent) ->
    acr_quic_wire:make_qstream(
        acr_quic_wire:qstream_id(St),
        Head,
        Pos,
        Q,
        Rq,
        Unsent,
        Off,
        Fin,
        FinSent,
        acr_quic_wire:qstream_tx_max(St),
        acr_quic_wire:qstream_tx_reset(St),
        acr_quic_wire:qstream_rx_chunks(St),
        acr_quic_wire:qstream_rx_off(St),
        acr_quic_wire:qstream_rx_ready(St),
        acr_quic_wire:qstream_rx_ready_len(St),
        acr_quic_wire:qstream_rx_fin(St),
        acr_quic_wire:qstream_rx_high(St),
        acr_quic_wire:qstream_rx_max(St),
        acr_quic_wire:qstream_rx_read(St),
        acr_quic_wire:qstream_rx_reset(St),
        acr_quic_wire:qstream_fin_delivered(St)
    ).

%% Append outbound data (and a latched FIN) onto st in O(1): an empty queue takes data as its head chunk, a busy
%% one conses it onto the reversed tail; an empty write stores no chunk and returns st itself when FIN is unchanged.
% -spec stream_append_tx(acr_quic_wire:qstream(), string(), boolean()) -> acr_quic_wire:qstream().
stream_append_tx(St, Data, Fin) ->
    N = al_len(Data),
    U = acr_quic_wire:qstream_tx_unsent(St),
    F = case acr_quic_wire:qstream_tx_fin(St) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            Fin
    end,
    case (N =:= 0) of
        true -> case (F =:= acr_quic_wire:qstream_tx_fin(St)) of
            true -> St;
            false -> acr_quic_wire:qstream_with_tx_fin(St, F)
        end;
        false -> case (U =:= 0) of
            true -> with_tx(
                St,
                Data,
                0,
                nil,
                nil,
                N,
                acr_quic_wire:qstream_tx_off(St),
                F,
                acr_quic_wire:qstream_tx_fin_sent(St)
            );
            false -> with_tx(
                St,
                acr_quic_wire:qstream_tx_head(St),
                acr_quic_wire:qstream_tx_pos(St),
                acr_quic_wire:qstream_tx_q(St),
                al_cons(Data, acr_quic_wire:qstream_tx_rq(St)),
                al_wrap((U + N)),
                acr_quic_wire:qstream_tx_off(St),
                F,
                acr_quic_wire:qstream_tx_fin_sent(St)
            )
        end
    end.

%% Abandon the send side (RFC 9000 Section 3.1 "Reset Sent"): mark st reset and drop every queued chunk.
% -spec stream_reset_tx(acr_quic_wire:qstream()) -> acr_quic_wire:qstream().
stream_reset_tx(St) ->
    acr_quic_wire:qstream_with_tx_reset(
        with_tx(
            St,
            "",
            0,
            nil,
            nil,
            0,
            acr_quic_wire:qstream_tx_off(St),
            acr_quic_wire:qstream_tx_fin(St),
            acr_quic_wire:qstream_tx_fin_sent(St)
        ),
        true
    ).

make_txtake(Data, Head, Pos, Q, Rq) -> #txtake{data = Data, head = Head, pos = Pos, q = Q, rq = Rq}.
txtake_p(X) -> is_record(X, txtake).
txtake_data(#txtake{data = Val}) -> Val.
txtake_with_data(Rec, Val) -> Rec#txtake{data = Val}.
txtake_head(#txtake{head = Val}) -> Val.
txtake_with_head(Rec, Val) -> Rec#txtake{head = Val}.
txtake_pos(#txtake{pos = Val}) -> Val.
txtake_with_pos(Rec, Val) -> Rec#txtake{pos = Val}.
txtake_q(#txtake{q = Val}) -> Val.
txtake_with_q(Rec, Val) -> Rec#txtake{q = Val}.
txtake_rq(#txtake{rq = Val}) -> Val.
txtake_with_rq(Rec, Val) -> Rec#txtake{rq = Val}.

%% One frame payload from the reversed pieces ps (zero-copy when a single piece).
% local
% -spec txq_join(list(string())) -> string().
txq_join(Ps) ->
    case al_null(al_cdr(Ps)) of
        true -> al_car(Ps);
        false -> bytes_concat(lists:reverse(Ps))
    end.

%% Take n > 0 bytes from pos of head on, then from q, then from rq reversed once per refill (amortized O(1) per chunk);
%% pieces holds earlier parts newest first. A whole unread head passes through uncopied; an emptied queue leaves "".
% local
% -spec txq_take(string(), integer(), list(string()), list(string()), integer(), list(string())) -> txtake().
txq_take(Head, Pos, Q, Rq, N, Pieces) ->
    Hl = al_len(Head),
    R = al_wrap((Hl - Pos)),
    case (N < R) of
        true ->
            make_txtake(
                txq_join(al_cons(al_sub(Head, Pos, al_wrap((Pos + N))), Pieces)),
                Head,
                al_wrap((Pos + N)),
                Q,
                Rq
            );
        false ->
            Ps = al_cons(case (Pos =:= 0) of
    true -> Head;
    false -> al_sub(Head, Pos, Hl)
end, Pieces),
            Fq = case (Q =:= nil orelse Q =:= []) of
                true -> lists:reverse(Rq);
                false -> Q
            end,
            Frq = case (Q =:= nil orelse Q =:= []) of
                true -> nil;
                false -> Rq
            end,
            case (Fq =:= nil orelse Fq =:= []) of
                true -> make_txtake(txq_join(Ps), "", 0, nil, nil);
                false -> case (N =:= R) of
                    true -> make_txtake(txq_join(Ps), al_car(Fq), 0, al_cdr(Fq), Frq);
                    false -> txq_take(al_car(Fq), 0, al_cdr(Fq), Frq, al_wrap((N - R)), Ps)
                end
            end
    end.

make_fillstep(Ok, St, Fl, Off, Data, Fin, Used, More) -> #fillstep{ok = Ok, st = St, fl = Fl, off = Off, data = Data, fin = Fin, used = Used, more = More}.
fillstep_p(X) -> is_record(X, fillstep).
fillstep_ok(#fillstep{ok = Val}) -> Val.
fillstep_with_ok(Rec, Val) -> Rec#fillstep{ok = Val}.
fillstep_st(#fillstep{st = Val}) -> Val.
fillstep_with_st(Rec, Val) -> Rec#fillstep{st = Val}.
fillstep_fl(#fillstep{fl = Val}) -> Val.
fillstep_with_fl(Rec, Val) -> Rec#fillstep{fl = Val}.
fillstep_off(#fillstep{off = Val}) -> Val.
fillstep_with_off(Rec, Val) -> Rec#fillstep{off = Val}.
fillstep_data(#fillstep{data = Val}) -> Val.
fillstep_with_data(Rec, Val) -> Rec#fillstep{data = Val}.
fillstep_fin(#fillstep{fin = Val}) -> Val.
fillstep_with_fin(Rec, Val) -> Rec#fillstep{fin = Val}.
fillstep_used(#fillstep{used = Val}) -> Val.
fillstep_with_used(Rec, Val) -> Rec#fillstep{used = Val}.
fillstep_more(#fillstep{more = Val}) -> Val.
fillstep_with_more(Rec, Val) -> Rec#fillstep{more = Val}.

%% Carve one STREAM frame out of st within room bytes and stream/connection flow credit, coalescing across
%% queued chunk boundaries; FIN rides on the frame that drains the queue (or alone once it is empty).
% -spec fill_one_stream(acr_quic_wire:qstream(), acr_quic_wire:qflow(), integer(), integer()) -> fillstep().
fill_one_stream(St, Fl, Sid, Room) ->
    Rem = acr_quic_wire:qstream_tx_unsent(St),
    Off = acr_quic_wire:qstream_tx_off(St),
    Hdr = al_wrap((3 + al_wrap((acr_quic_wire:vlq_len(Sid) + case (Off > 0) of
    true -> acr_quic_wire:vlq_len(Off);
    false -> 0
end)))),
    Credit = acr_quic_wire:imin(
        al_wrap((acr_quic_wire:qstream_tx_max(St) - Off)),
        al_wrap((acr_quic_wire:qflow_peer_max_data(Fl) - acr_quic_wire:qflow_tx_data(Fl)))
    ),
    N = acr_quic_wire:imax(0, acr_quic_wire:imin(acr_quic_wire:imin(Rem, Credit), al_wrap((Room - Hdr)))),
    FinNow = case al_truthy(acr_quic_wire:qstream_tx_fin(St)) of
        true ->
            ((not al_truthy(acr_quic_wire:qstream_tx_fin_sent(St))) andalso (N =:= Rem));
        false -> nil
    end,
    case (al_truthy(acr_quic_wire:qstream_tx_reset(St)) orelse
        (Room < Hdr) orelse
        ((N =:= 0) andalso (not al_truthy(FinNow)))) of
        true -> make_fillstep(nil, St, Fl, Off, "", nil, 0, nil);
        false ->
            Tk = case (N > 0) of
                true ->
                    txq_take(
                        acr_quic_wire:qstream_tx_head(St),
                        acr_quic_wire:qstream_tx_pos(St),
                        acr_quic_wire:qstream_tx_q(St),
                        acr_quic_wire:qstream_tx_rq(St),
                        N,
                        nil
                    );
                false -> make_txtake("", "", 0, nil, nil)
            end,
            D = txtake_data(Tk),
            M = al_len(D),
            St2 = with_tx(
                St,
                txtake_head(Tk),
                txtake_pos(Tk),
                txtake_q(Tk),
                txtake_rq(Tk),
                al_wrap((Rem - M)),
                al_wrap((Off + M)),
                acr_quic_wire:qstream_tx_fin(St),
                case acr_quic_wire:qstream_tx_fin_sent(St) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        FinNow
                end
            ),
            Fl2 = acr_quic_wire:qflow_with_tx_data(Fl, al_wrap((acr_quic_wire:qflow_tx_data(Fl) + M))),
            make_fillstep(
                true,
                St2,
                Fl2,
                Off,
                D,
                FinNow,
                al_wrap((Hdr + M)),
                acr_quic_wire:stream_sendable(St2)
            )
    end.

%% Split a payload string into <= chunk-sz pieces so cross-actor stream sends hit the 4 KiB slab cache.
% local
% -spec split_chunks_loop(string(), integer(), integer(), integer(), list(string())) -> list(string()).
split_chunks_loop(S, Pos, N, Csz, Acc) ->
    case (Pos >= N) of
        true -> lists:reverse(Acc);
        false ->
            E = acr_quic_wire:imin(N, al_wrap((Pos + Csz))),
            split_chunks_loop(S, E, N, Csz, al_cons(al_sub(S, Pos, E), Acc))
    end.

%% Split s into <= csz byte slices (zero-copy single-element list when csz <= 0 or (len s) <= csz).
% -spec split_send_chunks(string(), integer()) -> list(string()).
split_send_chunks(S, Csz) ->
    case ((Csz =< 0) orelse (al_len(S) =< Csz)) of
        true -> [S];
        false -> split_chunks_loop(S, 0, al_len(S), Csz, nil)
    end.

%% Compute PTO deadline for space i given latest in-flight send time ls and congestion state cc, or -1.
% -spec pto_deadline_val(integer(), boolean(), acr_quic_wire:qcong(), integer()) -> integer().
pto_deadline_val(Ls, HasTx, Cc, I) ->
    case ((Ls < 0) orelse (not al_truthy(HasTx))) of
        true -> -1;
        false ->
            acr_quic_wire:fx_sat_add(
                Ls,
                acr_quic_wire:fx_sat_mul_pos(
                    acr_quic_wire:pto_period(Cc, I),
                    al_wrap((1 bsl (acr_quic_wire:imin(10, acr_quic_wire:imax(0, acr_quic_wire:qcong_pto_count(Cc))) band 63)))
                )
            )
    end.

%% Partition a batch of UDP datagrams into <= 3400 B sublists so every actor message hits the 4 KiB slab cache.
% local
% -spec chunk_dgrams_loop(list({string(), {string(), list(integer())}}), integer(), list({string(), {string(), list(integer())}}), list(list({string(), {string(), list(integer())}}))) -> list(list({string(), {string(), list(integer())}})).
chunk_dgrams_loop(Ds, Bytes, Cur, Out) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true ->
            lists:reverse(case (Cur =:= nil orelse Cur =:= []) of
    true -> Out;
    false -> al_cons(lists:reverse(Cur), Out)
end);
        false ->
            It = al_car(Ds),
            Sz = al_wrap((al_len(al_car(It)) + 96)),
            case ((not (Cur =:= nil orelse Cur =:= [])) andalso (al_wrap((Bytes + Sz)) > 3400)) of
                true -> chunk_dgrams_loop(al_cdr(Ds), Sz, [It], al_cons(lists:reverse(Cur), Out));
                false -> chunk_dgrams_loop(al_cdr(Ds), al_wrap((Bytes + Sz)), al_cons(It, Cur), Out)
            end
    end.

%% Partition ds into <= 3400 B arrival-order sublists for lock-free 4 KiB actor mailbox delivery.
% -spec chunk_dgrams(list({string(), {string(), list(integer())}})) -> list(list({string(), {string(), list(integer())}})).
chunk_dgrams(Ds) ->
    chunk_dgrams_loop(Ds, 0, nil, nil).

%% Receive a batch of UDP datagrams via UDP_GRO recvmsg (with small-packet drain) or recvmmsg(2).
% !caps: !io
% -spec recv_dgram_batch(integer(), boolean()) -> list({string(), {string(), list(integer())}}).
recv_dgram_batch(Fd, Gro) ->
    B0 = case al_truthy(Gro) of
        true -> acr_net:acr_udp_recv_gro(Fd, 65535, 100);
        false -> acr_net:udp_recv_batch(Fd, 2048, 24, 100)
    end,
    case (al_truthy(Gro) andalso
        (not (B0 =:= nil orelse B0 =:= [])) andalso
        al_null(al_cdr(B0)) andalso
        (al_len(al_car(al_car(B0))) < 400)) of
        true -> gro_drain(Fd, 7, B0);
        false -> B0
    end.

%% Kill a monitored socket reader and wait for its :DOWN notice, retrying up to tries times (2 s each).
% !caps: (!io !actors)
% -spec stop_reader_generic(pid(), integer()) -> boolean().
stop_reader_generic(Rd, Tries) ->
    case (Tries =< 0) of
        true -> nil;
        false ->
            acr_supervisor:exit_actor(Rd, kill),
            receive
                [down, P, _] when (P =:= Rd) -> true
            after 2000 ->
                stop_reader_generic(Rd, al_wrap((Tries - 1)))
            end
    end.

%% Close fd only after the reader actor's exit is confirmed by :DOWN.
% !caps: (!io !actors)
% -spec close_after_reader_generic(pid(), integer()) -> boolean().
close_after_reader_generic(Rd, Fd) ->
    case al_truthy(stop_reader_generic(Rd, 10)) of
        true ->
            acr_net:acr_udp_close(Fd),
            true;
        false -> nil
    end.

%% Force-kill every actor in ps.
% !caps: !actors
% -spec kill_all_generic(list(pid())) -> boolean().
kill_all_generic(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            acr_supervisor:exit_actor(al_car(Ps), kill),
            kill_all_generic(al_cdr(Ps))
    end.

%% Send msg once to every distinct pid in ps.
% !caps: !actors
% -spec close_all_generic(list(pid()), list(pid()), M) -> boolean().
close_all_generic(Ps, Seen, Msg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(member(al_car(Ps), Seen)) of
            true -> close_all_generic(al_cdr(Ps), Seen, Msg);
            false -> (al_car(Ps) ! Msg),
            close_all_generic(al_cdr(Ps), al_cons(al_car(Ps), Seen), Msg)
        end
    end.

%% Compute safe 1-RTT frame room from local max-dgram (default 1200) and peer max_udp_payload_size.
% -spec app_frame_room(integer(), integer()) -> integer().
app_frame_room(MaxDgram, PeerMaxUdp) ->
    Lim = acr_quic_wire:imin(MaxDgram, PeerMaxUdp),
    case (Lim =< 1200) of
        true -> 1140;
        false -> acr_quic_wire:imax(1140, al_wrap((Lim - 48)))
    end.

%% Convert idle-ms to nanoseconds, clamped to [0, 57646075230] ms (~1.8 yr) so 61-bit ns math never wraps.
% local
% -spec idle_timeout_ns(integer()) -> integer().
idle_timeout_ns(IdleMs) ->
    al_wrap((acr_quic_wire:imax(0, acr_quic_wire:imin(IdleMs, 57646075230)) * 1000000)).

%% Compute earliest connection timer deadline across calls, close, handshake, idle, PTO, and loss.
% -spec ku_next_deadline(integer(), boolean(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> integer().
ku_next_deadline(State, Client, Calls, Crd, Linger, Born, HsTmo, LastRx, IdleMs, Pto, L0, L1, L2) ->
    case (State >= 2) of
        true -> acr_quic_wire:dl_min(Calls, Linger);
        false ->
            acr_quic_wire:dl_min(
                acr_quic_wire:dl_min(Calls, Crd),
                acr_quic_wire:dl_min(
                    case (al_truthy(Client) orelse (not (State =:= 0))) of
                        true -> -1;
                        false -> acr_quic_wire:fx_sat_add(Born, acr_quic_wire:imax(0, HsTmo))
                    end,
                    acr_quic_wire:dl_min(
                        acr_quic_wire:fx_sat_add(LastRx, idle_timeout_ns(IdleMs)),
                        acr_quic_wire:dl_min(Pto, acr_quic_wire:dl_min(L0, acr_quic_wire:dl_min(L1, L2)))
                    )
                )
            )
    end.

%% Highest space with send keys, preferring 1-RTT for application closes.
% -spec close_space_idx(boolean(), boolean(), boolean(), integer()) -> integer().
close_space_idx(K0, K1, K2, State) ->
    case al_truthy(K2) of
        true -> case (State =:= 1) of
            true -> 2;
            false -> case al_truthy(K1) of
                true -> 1;
                false -> 2
            end
        end;
        false -> case al_truthy(K1) of
            true -> 1;
            false -> case al_truthy(K0) of
                true -> 0;
                false -> -1
            end
        end
    end.

%% Build a padded migration probe packet for candidate path p1 if anti-amplification budget permits.
% -spec mig_finish_probe(acr_quic_cc:qpath(), integer(), integer(), string(), integer(), integer(), string(), string(), string(), string()) -> {acr_quic_cc:qpath(), boolean()}.
mig_finish_probe(P1, Cipher, Phase, Dcid, Pn, La, Raw, Key, Iv, Hp) ->
    Ppkt = mig_build_probe(Cipher, Phase, Dcid, Pn, La, Raw, Key, Iv, Hp, acr_quic_cc:path_amp_ok(P1, 1200)),
    Ok = acr_quic_cc:path_amp_ok(P1, al_len(Ppkt)),
    al_cons(case al_truthy(Ok) of
    true -> acr_quic_cc:qpath_with_probe(acr_quic_cc:path_add_tx(P1, al_len(Ppkt)), Ppkt);
    false -> P1
end, Ok).

%% Protect a single packet in space i (0 Initial, 1 Handshake, 2 1-RTT) with optional path padding.
% -spec protect_space_pkt(integer(), integer(), integer(), string(), string(), integer(), integer(), string(), string(), string(), string(), boolean()) -> string().
protect_space_pkt(I, Cipher, Phase, Dcid, Scid, Pn, La, Raw, Key, Iv, Hp, PadPath) ->
    Payload = case (I =:= 0) of
        true -> acr_quic_wire:pad_min(Raw, 1162);
        false -> case ((I =:= 2) andalso al_truthy(PadPath)) of
            true -> acr_quic_wire:pad_short_1200(Raw, al_len(Dcid), Pn, La);
            false -> Raw
        end
    end,
    case (I < 0) of
        true -> "";
        false -> case (I =:= 2) of
            true -> acr_quic_crypto:protect_short_cipher(Cipher, Phase, Dcid, Pn, La, Payload, Key, Iv, Hp);
            false -> acr_quic_crypto:protect_long_cipher(
                acr_quic_crypto:quic_suite_for_key(Cipher, Key),
                case (I =:= 0) of
                    true -> 0;
                    false -> 2
                end,
                Dcid,
                Scid,
                "",
                Pn,
                La,
                Payload,
                Key,
                Iv,
                Hp
            )
        end
    end.

%% Bind an ephemeral local UDP socket matching the address family of peer ip.
% !caps: !io
% -spec bind_any_udp(string()) -> {integer(), integer()} | nil.
bind_any_udp(Ip) ->
    acr_net:acr_udp_bind_opt(
        case (bytes_find_byte(Ip, 0, 58) >= 0) of
            true -> "::";
            false -> "0.0.0.0"
        end,
        0
    ).

%% RFC 9001 Section 5.2 Initial secrets (client . server) for the client's original DCID.
% -spec initial_secrets_raw(string()) -> {string(), string()}.
initial_secrets_raw(Odcid) ->
    Init = acr_tls:hkdf_extract(acr_quic_wire:hexc("38762cf7f55934b34d179ae6a4c80cadccbb7f0a"), Odcid),
    al_cons(acr_tls:hkdf_expand_label(Init, "client in", "", 32), acr_tls:hkdf_expand_label(Init, "server in", "", 32)).

%% True when a connection has hit its idle timeout or unestablished server handshake timeout.
% -spec conn_idle_expired(integer(), integer(), integer(), boolean(), integer(), integer(), integer()) -> boolean().
conn_idle_expired(Now, LastRx, IdleMs, Client, State, Born, HsTmo) ->
    ((al_wrap((Now - LastRx)) >= idle_timeout_ns(IdleMs)) orelse
        ((not al_truthy(Client)) andalso (State =:= 0) andalso (al_wrap((Now - Born)) >= HsTmo))).

%% Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
% local
% !caps: !actors
% -spec a___acr_rt_pid_alive(pid()) -> boolean().
a___acr_rt_pid_alive(P) ->
    _S = self(),
    case (P =:= _S) of
        true -> true;
        false -> is_pid(P)
    end.

%% Return t iff local actor p is still alive (zero leaked monitors).
% !caps: !actors
% -spec pid_alive_p(pid()) -> boolean().
pid_alive_p(P) ->
    a___acr_rt_pid_alive(P).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

