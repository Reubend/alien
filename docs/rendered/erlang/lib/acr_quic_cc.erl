% [Alien pure view (erlang) | 36 fns, 4 structs | 0 effectful]
-module(acr_quic_cc).
-export([empty_path/1, path_clear/1, path_next_token/3, path_record_client_chal/3, path_start_probe/5, path_amp_ok/2, path_add_rx/2, path_add_tx/2, icbrt/1, cubic_k_ms/1, cubic_w_cubic/3, cubic_new_cong/0, cubic_on_path_change/3, cubic_rtt_update/2, cubic_on_ack/3, cubic_on_loss/3, cubic_burst_cap/1, cids_init/1, cids_has_local/2, cids_local_list/1, cids_issue_local/3, cids_retire_local/2, cids_clear_ep/1, cids_on_peer_new/6, cids_pop_peer/1]).

%% Candidate peer address awaiting PATH_CHALLENGE / PATH_RESPONSE validation (ip "" = none),
%% plus per-connection 32-byte CSPRNG secret and monotonic counter for unpredictable tokens.
-record(qpath, {ip, port, challenge, rx, tx, sent_ns, probe, secret, seq}).

%% One spare peer-issued Connection ID received via NEW_CONNECTION_ID.
-record(qpeercid, {seq, cid, tok}).

%% One active locally issued Connection ID (seq 0 is initial scid; seq >= 1 issued via NEW_CONNECTION_ID).
-record(qlocalcid, {seq, cid}).

%% Per-connection CID pool tracking active peer DCID seq, retire_prior_to watermark, bounded spare peer
%% CIDs (max 8), active local SCIDs and pending endpoint routing table updates.
-record(qcids, {active_seq, retire_hi, peer, local, local_max, ep_reg, ep_unreg}).

% module acr_quic_cc

make_qpath(Ip, Port, Challenge, Rx, Tx, SentNs, Probe, Secret, Seq) -> #qpath{ip = Ip, port = Port, challenge = Challenge, rx = Rx, tx = Tx, sent_ns = SentNs, probe = Probe, secret = Secret, seq = Seq}.
qpath_p(X) -> is_record(X, qpath).
qpath_ip(#qpath{ip = Val}) -> Val.
qpath_with_ip(Rec, Val) -> Rec#qpath{ip = Val}.
qpath_port(#qpath{port = Val}) -> Val.
qpath_with_port(Rec, Val) -> Rec#qpath{port = Val}.
qpath_challenge(#qpath{challenge = Val}) -> Val.
qpath_with_challenge(Rec, Val) -> Rec#qpath{challenge = Val}.
qpath_rx(#qpath{rx = Val}) -> Val.
qpath_with_rx(Rec, Val) -> Rec#qpath{rx = Val}.
qpath_tx(#qpath{tx = Val}) -> Val.
qpath_with_tx(Rec, Val) -> Rec#qpath{tx = Val}.
qpath_sent_ns(#qpath{sent_ns = Val}) -> Val.
qpath_with_sent_ns(Rec, Val) -> Rec#qpath{sent_ns = Val}.
qpath_probe(#qpath{probe = Val}) -> Val.
qpath_with_probe(Rec, Val) -> Rec#qpath{probe = Val}.
qpath_secret(#qpath{secret = Val}) -> Val.
qpath_with_secret(Rec, Val) -> Rec#qpath{secret = Val}.
qpath_seq(#qpath{seq = Val}) -> Val.
qpath_with_seq(Rec, Val) -> Rec#qpath{seq = Val}.

%% Empty path state carrying the connection's 32-byte CSPRNG path secret.
% -spec empty_path(string()) -> qpath().
empty_path(Secret) ->
    make_qpath("", 0, "", 0, 0, 0, "", Secret, 0).

%% Clear the active candidate path while preserving the connection's CSPRNG secret and counter.
% -spec path_clear(qpath()) -> qpath().
path_clear(P) ->
    make_qpath("", 0, "", 0, 0, 0, "", qpath_secret(P), qpath_seq(P)).

%% Derive an unpredictable 8-byte PATH_CHALLENGE token via sha256(secret || counter || ip || port)
%% and increment the monotonic per-connection counter (RFC 9000 Section 8.2.1).
% -spec path_next_token(qpath(), string(), integer()) -> {qpath(), string()}.
path_next_token(P, Ip, Port) ->
    N = al_wrap((qpath_seq(P) + 1)),
    Cnt = (acr_quic_wire:be32((N bsr 32)) ++ acr_quic_wire:be32(N)),
    Tok = al_sub(sha256((qpath_secret(P) ++ Cnt ++ Ip ++ ":" ++ al_str(Port))), 0, 8),
    al_cons(qpath_with_seq(P, N), Tok).

%% Record a client-initiated PATH_CHALLENGE token awaiting matching PATH_RESPONSE (RFC 9000 Section 9.2).
% -spec path_record_client_chal(qpath(), string(), integer()) -> qpath().
path_record_client_chal(P, Tok, Now) ->
    make_qpath("", 0, Tok, 0, 0, Now, "", qpath_secret(P), qpath_seq(P)).

%% Start or continue probing candidate path (ip, port): reuse challenge on same candidate, else mint fresh token.
% -spec path_start_probe(qpath(), string(), integer(), integer(), integer()) -> qpath().
path_start_probe(P, Ip, Port, Rx, Now) ->
    case ((Ip =:= qpath_ip(P)) andalso (Port =:= qpath_port(P)) andalso (al_len(qpath_challenge(P)) > 0)) of
        true -> path_add_rx(P, Rx);
        false ->
            Nt = path_next_token(P, Ip, Port),
            make_qpath(Ip, Port, al_cdr(Nt), Rx, 0, Now, "", qpath_secret(al_car(Nt)), qpath_seq(al_car(Nt)))
    end.

%% True when sending n bytes to the unvalidated candidate path respects the 3x anti-amplification limit.
% -spec path_amp_ok(qpath(), integer()) -> boolean().
path_amp_ok(P, N) ->
    ((N >= 0) andalso
        (acr_quic_wire:fx_sat_add(acr_quic_wire:imax(0, qpath_tx(P)), N) =< acr_quic_wire:fx_sat_mul_pos(3, acr_quic_wire:imax(0, qpath_rx(P))))).

%% Credit n received bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1).
% -spec path_add_rx(qpath(), integer()) -> qpath().
path_add_rx(P, N) ->
    qpath_with_rx(
        P,
        acr_quic_wire:fx_sat_add(acr_quic_wire:imax(0, qpath_rx(P)), acr_quic_wire:imax(0, N))
    ).

%% Debit n transmitted bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1).
% -spec path_add_tx(qpath(), integer()) -> qpath().
path_add_tx(P, N) ->
    qpath_with_tx(
        P,
        acr_quic_wire:fx_sat_add(acr_quic_wire:imax(0, qpath_tx(P)), acr_quic_wire:imax(0, N))
    ).

%% Binary search for floor(cbrt(n)) over [lo, hi] with hi <= 1048575 so mid^3 stays below 2^60.
% local
% -spec icbrt_loop(integer(), integer(), integer()) -> integer().
icbrt_loop(N, Lo, Hi) ->
    case (Lo > Hi) of
        true -> Hi;
        false ->
            Mid = (al_wrap((Lo + Hi)) bsr 1),
            Cube = al_wrap((al_wrap((Mid * Mid)) * Mid)),
            case (Cube =:= N) of
                true -> Mid;
                false -> case (Cube < N) of
                    true -> icbrt_loop(N, al_wrap((Mid + 1)), Hi);
                    false -> icbrt_loop(N, Lo, al_wrap((Mid - 1)))
                end
            end
    end.

%% Exact integer floor cube root for non-negative fixnums.
% -spec icbrt(integer()) -> integer().
icbrt(N) ->
    case (N =< 0) of
        true -> 0;
        false -> case (N =< 1) of
            true -> 1;
            false -> icbrt_loop(N, 1, acr_quic_wire:imin(N, 1048575))
        end
    end.

%% RFC 9438 Section 4.1 inflection time K in milliseconds: cbrt((W_max / SMSS) * (1 - beta) / C) * 1000
%% = cbrt(W_max * 625000) for SMSS = 1200, beta = 0.7, C = 0.4.
% -spec cubic_k_ms(integer()) -> integer().
cubic_k_ms(WMax) ->
    case (WMax =< 0) of
        true -> 0;
        false -> icbrt(al_wrap((acr_quic_wire:imin(WMax, 1000000000) * 625000)))
    end.

%% RFC 9438 Section 4.1 W_cubic(t) in bytes at elapsed time t-ms (ms) for origin w-max and K = k-ms.
%% W_cubic(t) = W_max + 0.4 * 1200 * ((t - K) / 1000)^3 = W_max + (480 * (t - K)^3) / 10^9.
% -spec cubic_w_cubic(integer(), integer(), integer()) -> integer().
cubic_w_cubic(WMax, KMs, TMs) ->
    Raw = acr_quic_wire:fx_sat_sub(TMs, KMs),
    D = acr_quic_wire:imax(-100000, acr_quic_wire:imin(100000, Raw)),
    Delta = case ((D >= -10000) andalso (D =< 10000)) of
        true -> al_wrap(al_div(al_wrap((al_wrap((al_wrap((D * D)) * D)) * 480)), 1000000000));
        false -> al_wrap(al_div(al_wrap((al_wrap((al_wrap(al_div(al_wrap((D * D)), 1000)) * D)) * 480)), 1000000))
    end,
    acr_quic_wire:imax(2400, acr_quic_wire:fx_sat_add(WMax, Delta)).

%% Fresh RFC 9438 CUBIC congestion state (10-packet initial window = 12000 B, 333 ms initial SRTT).
% -spec cubic_new_cong() -> acr_quic_wire:qcong().
cubic_new_cong() ->
    acr_quic_wire:make_qcong(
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
    ).

%% RFC 9000 Section 9.4: reset congestion controller and RTT estimator when peer IP changes;
%% preserve state across port-only NAT rebinding.
% -spec cubic_on_path_change(acr_quic_wire:qcong(), string(), string()) -> acr_quic_wire:qcong().
cubic_on_path_change(Cc, OldIp, NewIp) ->
    case (OldIp =:= NewIp) of
        true -> Cc;
        false -> cubic_new_cong()
    end.

%% Update RFC 9002 RTT estimates and HyStart++ (RFC 9406) slow-start delay detector.
% -spec cubic_rtt_update(acr_quic_wire:qcong(), integer()) -> acr_quic_wire:qcong().
cubic_rtt_update(Cc, Sample) ->
    S = acr_quic_wire:imax(Sample, 1000),
    Cc1 = acr_quic_wire:rtt_update(Cc, S),
    Mr0 = acr_quic_wire:qcong_min_rtt(Cc1),
    Mr = case ((Mr0 =< 0) orelse (S < Mr0)) of
        true -> S;
        false -> Mr0
    end,
    Cc2 = acr_quic_wire:qcong_with_min_rtt(Cc1, Mr),
    case ((acr_quic_wire:qcong_cwnd(Cc2) >= acr_quic_wire:qcong_ssthresh(Cc2)) orelse
        (acr_quic_wire:qcong_cwnd(Cc2) < 19200)) of
        true -> Cc2;
        false ->
            Cm0 = acr_quic_wire:qcong_curr_rtt_min(Cc2),
            Cm = case ((Cm0 =< 0) orelse (S < Cm0)) of
                true -> S;
                false -> Cm0
            end,
            N = al_wrap((acr_quic_wire:qcong_rtt_samples(Cc2) + 1)),
            case (N < 8) of
                true -> acr_quic_wire:qcong_with_rtt_samples(acr_quic_wire:qcong_with_curr_rtt_min(Cc2, Cm), N);
                false ->
                    Thresh = acr_quic_wire:imax(4000000, acr_quic_wire:imin(16000000, al_wrap(al_div(Mr, 8)))),
                    Spike = (Cm >= acr_quic_wire:fx_sat_add(Mr, Thresh)),
                    Css = acr_quic_wire:qcong_css_rounds(Cc2),
                    Cc3 = acr_quic_wire:qcong_with_rtt_samples(acr_quic_wire:qcong_with_curr_rtt_min(Cc2, 0), 0),
                    case (al_truthy(Spike) andalso (Css =:= 0)) of
                        true -> acr_quic_wire:qcong_with_css_rounds(Cc3, 5);
                        false -> case (al_truthy(Spike) andalso (Css =:= 1)) of
                            true -> acr_quic_wire:qcong_with_css_rounds(
                                acr_quic_wire:qcong_with_ssthresh(Cc3, acr_quic_wire:qcong_cwnd(Cc3)),
                                0
                            );
                            false -> case (Css > 0) of
                                true -> acr_quic_wire:qcong_with_css_rounds(Cc3, al_wrap((Css - 1)));
                                false -> Cc3
                            end
                        end
                    end
            end
    end.

%% Overflow-free floor((acked * 10800) / (17 * cw-safe)) for Reno-friendly W_est increment.
% local
% -spec cubic_west_inc(integer(), integer()) -> integer().
cubic_west_inc(Acked, CwSafe) ->
    case ((Acked =< 100000000000000) andalso (CwSafe =< 67818912035696880)) of
        true -> al_wrap(al_div(al_wrap((Acked * 10800)), al_wrap((17 * CwSafe))));
        false -> al_wrap(al_div(acr_quic_wire:fx_sat_mul_pos(al_wrap(al_div(Acked, 17)), 10800), CwSafe))
    end.

%% Overflow-free floor((diff * acked) / cw-safe) with diff > 0, acked >= 0, cw-safe >= 1200.
% local
% -spec cubic_scale_div(integer(), integer(), integer()) -> integer().
cubic_scale_div(Diff, Acked, CwSafe) ->
    case (Acked =< 0) of
        true -> 0;
        false -> case (Diff =< al_wrap(al_div(1152921504606846975, Acked))) of
            true -> al_wrap(al_div(al_wrap((Diff * Acked)), CwSafe));
            false -> case (Acked >= CwSafe) of
                true -> acr_quic_wire:fx_sat_add(
                    acr_quic_wire:fx_sat_mul_pos(al_wrap(al_div(Acked, CwSafe)), Diff),
                    al_wrap(al_div(acr_quic_wire:fx_sat_mul_pos(al_mod(Acked, CwSafe), (Diff bsr 30)), acr_quic_wire:imax(1, (CwSafe bsr 30))))
                );
                false -> al_wrap(al_div(acr_quic_wire:fx_sat_mul_pos((Diff bsr 30), Acked), acr_quic_wire:imax(1, (CwSafe bsr 30))))
            end
        end
    end.

%% Exact overflow-free floor((cw * num) / den) for small positive den (10 or 20) up to 2^60 - 1.
% local
% -spec cubic_mul_ratio(integer(), integer(), integer()) -> integer().
cubic_mul_ratio(Cw, Num, Den) ->
    C = acr_quic_wire:imax(0, Cw),
    al_wrap((al_wrap((al_wrap(al_div(C, Den)) * Num)) + al_wrap(al_div(al_wrap((al_mod(C, Den) * Num)), Den)))).

%% CUBIC congestion avoidance step on one acknowledged packet of size acked at timestamp now (ns).
% local
% -spec cubic_ca_ack(acr_quic_wire:qcong(), integer(), integer()) -> acr_quic_wire:qcong().
cubic_ca_ack(Cc, Acked, Now) ->
    Cw = acr_quic_wire:imax(0, acr_quic_wire:qcong_cwnd(Cc)),
    Ap = acr_quic_wire:imax(0, Acked),
    Ep0 = acr_quic_wire:qcong_epoch_start(Cc),
    Cc1 = case (Ep0 > 0) of
        true -> Cc;
        false ->
            Wm = acr_quic_wire:qcong_w_max(Cc),
            Orig = case (Cw < Wm) of
                true -> Wm;
                false -> Cw
            end,
            Kms = case (Cw < Wm) of
                true -> cubic_k_ms(Wm);
                false -> 0
            end,
            acr_quic_wire:qcong_with_w_est(
                acr_quic_wire:qcong_with_k_ms(
                    acr_quic_wire:qcong_with_origin_point(
                        acr_quic_wire:qcong_with_epoch_start(Cc, acr_quic_wire:imax(1, Now)),
                        Orig
                    ),
                    Kms
                ),
                Cw
            )
    end,
    TMs = acr_quic_wire:imax(
        0,
        al_wrap(al_div(acr_quic_wire:fx_sat_sub(Now, acr_quic_wire:qcong_epoch_start(Cc1)), 1000000))
    ),
    RttMs = acr_quic_wire:imax(
        1,
        al_wrap(al_div(acr_quic_wire:imax(0, acr_quic_wire:qcong_srtt(Cc1)), 1000000))
    ),
    Wt = cubic_w_cubic(
        acr_quic_wire:qcong_origin_point(Cc1),
        acr_quic_wire:qcong_k_ms(Cc1),
        acr_quic_wire:fx_sat_add(TMs, RttMs)
    ),
    CwSafe = acr_quic_wire:imax(1200, Cw),
    West = acr_quic_wire:fx_sat_add(
        acr_quic_wire:qcong_w_est(Cc1),
        acr_quic_wire:imax(1, cubic_west_inc(Ap, CwSafe))
    ),
    Cap15 = acr_quic_wire:fx_sat_add(Cw, al_wrap(al_div(Cw, 2))),
    Target = acr_quic_wire:imin(Cap15, acr_quic_wire:imax(Wt, West)),
    Inc = case (Target > Cw) of
        true -> acr_quic_wire:imax(1, cubic_scale_div(al_wrap((Target - Cw)), Ap, CwSafe));
        false ->
            acr_quic_wire:imax(
                1,
                case (Ap =< al_wrap(al_div(1152921504606846975, 12))) of
                    true -> al_wrap(al_div(al_wrap((Ap * 12)), CwSafe));
                    false -> acr_quic_wire:fx_sat_mul_pos(12, al_wrap(al_div(Ap, CwSafe)))
                end
            )
    end,
    acr_quic_wire:qcong_with_w_est(
        acr_quic_wire:qcong_with_cwnd(Cc1, acr_quic_wire:fx_sat_add(Cw, Inc)),
        West
    ).

%% RFC 9438 CUBIC window growth for one acknowledged packet at timestamp now (ns).
% -spec cubic_on_ack(acr_quic_wire:qcong(), acr_quic_wire:qsent(F), integer()) -> acr_quic_wire:qcong().
cubic_on_ack(Cc, P, Now) ->
    Sz = acr_quic_wire:imax(0, acr_quic_wire:qsent_size(P)),
    Bif = acr_quic_wire:qcong_with_bif(
        Cc,
        acr_quic_wire:imax(0, acr_quic_wire:fx_sat_sub(acr_quic_wire:qcong_bif(Cc), Sz))
    ),
    case (acr_quic_wire:qsent_time(P) =< acr_quic_wire:qcong_recovery(Cc)) of
        true -> Bif;
        false -> case (acr_quic_wire:qcong_cwnd(Cc) < acr_quic_wire:qcong_ssthresh(Cc)) of
            true -> Grow = case (acr_quic_wire:qcong_css_rounds(Cc) > 0) of
                true -> acr_quic_wire:imax(1, (Sz bsr 2));
                false -> Sz
            end,
            acr_quic_wire:qcong_with_cwnd(
                Bif,
                acr_quic_wire:fx_sat_add(acr_quic_wire:imax(0, acr_quic_wire:qcong_cwnd(Cc)), Grow)
            );
            false -> cubic_ca_ack(Bif, Sz, Now)
        end
    end.

%% RFC 9438 Section 4.6/4.7 CUBIC congestion event: multiplicative decrease beta = 0.7 with fast convergence.
% -spec cubic_on_loss(acr_quic_wire:qcong(), integer(), integer()) -> acr_quic_wire:qcong().
cubic_on_loss(Cc, SentTime, Now) ->
    case (SentTime =< acr_quic_wire:qcong_recovery(Cc)) of
        true -> Cc;
        false ->
            Cw = acr_quic_wire:imax(0, acr_quic_wire:qcong_cwnd(Cc)),
            Wlast = acr_quic_wire:qcong_w_last_max(Cc),
            Wmax = case (Cw < Wlast) of
                true -> cubic_mul_ratio(Cw, 17, 20);
                false -> Cw
            end,
            Ncw = acr_quic_wire:imax(2400, cubic_mul_ratio(Cw, 7, 10)),
            acr_quic_wire:qcong_with_css_rounds(
                acr_quic_wire:qcong_with_epoch_start(
                    acr_quic_wire:qcong_with_w_last_max(
                        acr_quic_wire:qcong_with_w_max(
                            acr_quic_wire:qcong_with_cwnd(
                                acr_quic_wire:qcong_with_ssthresh(acr_quic_wire:qcong_with_recovery(Cc, Now), Ncw),
                                Ncw
                            ),
                            Wmax
                        ),
                        Cw
                    ),
                    0
                ),
                0
            )
    end.

%% Paced burst cap (in packets) for a single 1-RTT flush based on available congestion window.
% -spec cubic_burst_cap(acr_quic_wire:qcong()) -> integer().
cubic_burst_cap(Cc) ->
    case (acr_quic_wire:qcong_probes(Cc) > 0) of
        true -> 2;
        false ->
            Avail = acr_quic_wire:imax(
                0,
                acr_quic_wire:fx_sat_sub(acr_quic_wire:qcong_cwnd(Cc), acr_quic_wire:qcong_bif(Cc))
            ),
            case (Avail >= 38400) of
                true -> 32;
                false -> acr_quic_wire:imax(1, al_wrap(al_div(al_wrap((Avail + 1199)), 1200)))
            end
    end.

make_qpeercid(Seq, Cid, Tok) -> #qpeercid{seq = Seq, cid = Cid, tok = Tok}.
qpeercid_p(X) -> is_record(X, qpeercid).
qpeercid_seq(#qpeercid{seq = Val}) -> Val.
qpeercid_with_seq(Rec, Val) -> Rec#qpeercid{seq = Val}.
qpeercid_cid(#qpeercid{cid = Val}) -> Val.
qpeercid_with_cid(Rec, Val) -> Rec#qpeercid{cid = Val}.
qpeercid_tok(#qpeercid{tok = Val}) -> Val.
qpeercid_with_tok(Rec, Val) -> Rec#qpeercid{tok = Val}.

make_qlocalcid(Seq, Cid) -> #qlocalcid{seq = Seq, cid = Cid}.
qlocalcid_p(X) -> is_record(X, qlocalcid).
qlocalcid_seq(#qlocalcid{seq = Val}) -> Val.
qlocalcid_with_seq(Rec, Val) -> Rec#qlocalcid{seq = Val}.
qlocalcid_cid(#qlocalcid{cid = Val}) -> Val.
qlocalcid_with_cid(Rec, Val) -> Rec#qlocalcid{cid = Val}.

make_qcids(ActiveSeq, RetireHi, Peer, Local, LocalMax, EpReg, EpUnreg) -> #qcids{active_seq = ActiveSeq, retire_hi = RetireHi, peer = Peer, local = Local, local_max = LocalMax, ep_reg = EpReg, ep_unreg = EpUnreg}.
qcids_p(X) -> is_record(X, qcids).
qcids_active_seq(#qcids{active_seq = Val}) -> Val.
qcids_with_active_seq(Rec, Val) -> Rec#qcids{active_seq = Val}.
qcids_retire_hi(#qcids{retire_hi = Val}) -> Val.
qcids_with_retire_hi(Rec, Val) -> Rec#qcids{retire_hi = Val}.
qcids_peer(#qcids{peer = Val}) -> Val.
qcids_with_peer(Rec, Val) -> Rec#qcids{peer = Val}.
qcids_local(#qcids{local = Val}) -> Val.
qcids_with_local(Rec, Val) -> Rec#qcids{local = Val}.
qcids_local_max(#qcids{local_max = Val}) -> Val.
qcids_with_local_max(Rec, Val) -> Rec#qcids{local_max = Val}.
qcids_ep_reg(#qcids{ep_reg = Val}) -> Val.
qcids_with_ep_reg(Rec, Val) -> Rec#qcids{ep_reg = Val}.
qcids_ep_unreg(#qcids{ep_unreg = Val}) -> Val.
qcids_with_ep_unreg(Rec, Val) -> Rec#qcids{ep_unreg = Val}.

%% Initial CID pool seeded with the connection's initial local SCID at sequence number 0.
% -spec cids_init(string()) -> qcids().
cids_init(Scid) ->
    make_qcids(0, 0, nil, [make_qlocalcid(0, Scid)], 0, nil, nil).

%% True when cid matches any currently active local CID in xs.
% local
% -spec local_has_loop(list(qlocalcid()), string()) -> boolean().
local_has_loop(Xs, Cid) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (qlocalcid_cid(al_car(Xs)) =:= Cid) of
            true -> true;
            false -> local_has_loop(al_cdr(Xs), Cid)
        end
    end.

%% True when cid is an active local Connection ID for this connection.
% -spec cids_has_local(qcids(), string()) -> boolean().
cids_has_local(Cs, Cid) ->
    local_has_loop(qcids_local(Cs), Cid).

%% Extract the raw byte strings of all active local CIDs.
% local
% -spec local_cids_loop(list(qlocalcid()), list(string())) -> list(string()).
local_cids_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> local_cids_loop(al_cdr(Xs), al_cons(qlocalcid_cid(al_car(Xs)), Acc))
    end.

%% List of all active local CID strings (for endpoint cleanup on close).
% -spec cids_local_list(qcids()) -> list(string()).
cids_local_list(Cs) ->
    local_cids_loop(qcids_local(Cs), nil).

%% Mint rem fresh 8-byte CSPRNG-derived local CIDs and 16-byte stateless reset tokens starting at seq.
% local
% -spec issue_local_loop(string(), integer(), integer(), list(qlocalcid()), list(string()), list({integer(), {string(), string()}})) -> {list(qlocalcid()), {list(string()), list({integer(), {string(), string()}})}}.
issue_local_loop(Secret, Seq, Rem, Loc, Reg, Out) ->
    case (Rem =< 0) of
        true -> [Loc | al_cons(Reg, lists:reverse(Out))];
        false ->
            Cid = al_sub(sha256((Secret ++ "cid-id:" ++ al_str(Seq))), 0, 8),
            Tok = al_sub(sha256((Secret ++ "cid-rst:" ++ al_str(Seq))), 0, 16),
            issue_local_loop(
                Secret,
                al_wrap((Seq + 1)),
                al_wrap((Rem - 1)),
                (Loc ++ [make_qlocalcid(Seq, Cid)]),
                al_cons(Cid, Reg),
                al_cons([Seq | al_cons(Cid, Tok)], Out)
            )
    end.

%% Issue count spare local CIDs, recording them in local and ep-reg and returning (cs . ((seq . (cid . tok)) ...)).
% -spec cids_issue_local(qcids(), string(), integer()) -> {qcids(), list({integer(), {string(), string()}})}.
cids_issue_local(Cs, Secret, Count) ->
    case (Count =< 0) of
        true -> [Cs];
        false ->
            Start = al_wrap((qcids_local_max(Cs) + 1)),
            R = issue_local_loop(Secret, Start, Count, qcids_local(Cs), qcids_ep_reg(Cs), nil),
            Cs1 = make_qcids(
                qcids_active_seq(Cs),
                qcids_retire_hi(Cs),
                qcids_peer(Cs),
                al_car(R),
                al_wrap((qcids_local_max(Cs) + Count)),
                al_car(al_cdr(R)),
                qcids_ep_unreg(Cs)
            ),
            al_cons(Cs1, al_cdr(al_cdr(R)))
    end.

%% Remove local CID with sequence number seq, returning (remaining-reversed . retired-cid-or-empty).
% local
% -spec drop_local_seq(list(qlocalcid()), integer(), list(qlocalcid()), string()) -> {list(qlocalcid()), string()}.
drop_local_seq(Xs, Seq, Acc, Found) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Found);
        false -> case (qlocalcid_seq(al_car(Xs)) =:= Seq) of
            true -> drop_local_seq(al_cdr(Xs), Seq, Acc, qlocalcid_cid(al_car(Xs)));
            false -> drop_local_seq(al_cdr(Xs), Seq, al_cons(al_car(Xs), Acc), Found)
        end
    end.

%% Handle RETIRE_CONNECTION_ID(seq): status 1 = PROTOCOL_VIOLATION (unknown seq), 0 = ok (unregisters retired CID).
% -spec cids_retire_local(qcids(), integer()) -> {qcids(), integer()}.
cids_retire_local(Cs, Seq) ->
    case ((Seq < 0) orelse (Seq > qcids_local_max(Cs))) of
        true -> al_cons(Cs, 1);
        false -> case (al_len(qcids_local(Cs)) =< 1) of
            true -> al_cons(Cs, 0);
            false -> R = drop_local_seq(qcids_local(Cs), Seq, nil, ""),
            Rcid = al_cdr(R),
            case (al_len(Rcid) =:= 0) of
                true -> al_cons(Cs, 0);
                false ->
                    al_cons(make_qcids(
    qcids_active_seq(Cs),
    qcids_retire_hi(Cs),
    qcids_peer(Cs),
    al_car(R),
    qcids_local_max(Cs),
    qcids_ep_reg(Cs),
    al_cons(Rcid, qcids_ep_unreg(Cs))
), 0)
            end
        end
    end.

%% Clear pending endpoint registration/unregistration queues after flushing them to the endpoint actor.
% -spec cids_clear_ep(qcids()) -> qcids().
cids_clear_ep(Cs) ->
    make_qcids(
        qcids_active_seq(Cs),
        qcids_retire_hi(Cs),
        qcids_peer(Cs),
        qcids_local(Cs),
        qcids_local_max(Cs),
        nil,
        nil
    ).

%% True when peer CID sequence number seq is already stored in xs.
% local
% -spec peer_has_seq(list(qpeercid()), integer()) -> boolean().
peer_has_seq(Xs, Seq) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (qpeercid_seq(al_car(Xs)) =:= Seq) of
            true -> true;
            false -> peer_has_seq(al_cdr(Xs), Seq)
        end
    end.

%% Drop peer CIDs with seq < rhi, returning (kept . retired-seqs).
% local
% -spec peer_retire_below(list(qpeercid()), integer(), list(qpeercid()), list(integer())) -> {list(qpeercid()), list(integer())}.
peer_retire_below(Xs, Rhi, Kept, Rseqs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Kept), lists:reverse(Rseqs));
        false ->
            E = al_car(Xs),
            case (qpeercid_seq(E) < Rhi) of
                true -> peer_retire_below(al_cdr(Xs), Rhi, Kept, al_cons(qpeercid_seq(E), Rseqs));
                false -> peer_retire_below(al_cdr(Xs), Rhi, al_cons(E, Kept), Rseqs)
            end
    end.

%% Record a validated peer NEW_CONNECTION_ID(seq, ret, cid, tok), enforcing retire_prior_to and 8-entry cap.
%% Sequence numbers already below the prior retire_prior_to watermark are ignored (no duplicate retires).
%% Returns (updated-cs . (active-dcid . retire-seqs-to-send)).
% -spec cids_on_peer_new(qcids(), string(), integer(), integer(), string(), string()) -> {qcids(), {string(), list(integer())}}.
cids_on_peer_new(Cs, CurDcid, Seq, Ret, Cid, Tok) ->
    OldRhi = qcids_retire_hi(Cs),
    Rhi = acr_quic_wire:imax(OldRhi, Ret),
    Aseq = qcids_active_seq(Cs),
    case (Seq < OldRhi) of
        true -> [Cs | [CurDcid]];
        false -> case (Seq < Rhi) of
            true -> [Cs | al_cons(CurDcid, case (Seq =:= Aseq) of
    true -> nil;
    false -> [Seq]
end)];
            false -> Pr = peer_retire_below(qcids_peer(Cs), Rhi, nil, nil),
            Kept = al_car(Pr),
            Rseqs = al_cdr(Pr),
            Add = ((not (Seq =:= Aseq)) andalso
                (not al_truthy(peer_has_seq(Kept, Seq))) andalso
                (al_len(Kept) < 8)),
            Kept2 = case al_truthy(Add) of
                true -> (Kept ++ [make_qpeercid(Seq, Cid, Tok)]);
                false -> Kept
            end,
            case ((Aseq < Rhi) andalso (not (Kept2 =:= nil orelse Kept2 =:= []))) of
                true ->
                    Nxt = al_car(Kept2),
                    [make_qcids(
    qpeercid_seq(Nxt),
    Rhi,
    al_cdr(Kept2),
    qcids_local(Cs),
    qcids_local_max(Cs),
    qcids_ep_reg(Cs),
    qcids_ep_unreg(Cs)
) | [qpeercid_cid(Nxt) | al_cons(Aseq, Rseqs)]];
                false ->
                    [make_qcids(
    Aseq,
    Rhi,
    Kept2,
    qcids_local(Cs),
    qcids_local_max(Cs),
    qcids_ep_reg(Cs),
    qcids_ep_unreg(Cs)
) | al_cons(CurDcid, Rseqs)]
            end
        end
    end.

%% Pop the next unused spare peer CID for active migration (RFC 9000 Section 9.5), returning
%% (updated-cs . (old-active-seq . new-dcid)), or nil when no unused peer CID is available.
% -spec cids_pop_peer(qcids()) -> {qcids(), {integer(), string()}} | nil.
cids_pop_peer(Cs) ->
    Ps = qcids_peer(Cs),
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            Nxt = al_car(Ps),
            OldSeq = qcids_active_seq(Cs),
            Cs1 = make_qcids(
                qpeercid_seq(Nxt),
                qcids_retire_hi(Cs),
                al_cdr(Ps),
                qcids_local(Cs),
                qcids_local_max(Cs),
                qcids_ep_reg(Cs),
                qcids_ep_unreg(Cs)
            ),
            [Cs1 | al_cons(OldSeq, qpeercid_cid(Nxt))]
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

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

