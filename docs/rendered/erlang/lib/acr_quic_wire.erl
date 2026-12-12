% [Alien pure view (erlang) | 152 fns, 13 structs | 2 effectful]
-module(acr_quic_wire).
-export([b1/1, be32/1, rd24/2, rd32/2, be_int/4, zeros/1, xor_bytes/2, ct_eq/2, imin/2, imax/2, fx_sat_add/2, fx_sat_sub/2, fx_sat_mul_pos/2, hex_loop/3, unhex/1, hexc/1, vlq_ceiling/0, vlq_encode/1, vlq/1, vlq_size_at/2, vlq_ok/3, vlq_at/2, vlq_decode/2, vlqs/5, pn_bytes/2, enc_ack/2, max_stream_count/0, zero_run/3, stream_count_at/3, dec_ack_ranges/6, dec_lenbytes/3, pn_nonce/2, hp_mask/2, pad_min/2, pad_short_1200/4, reserved_set/2, new_stream/3, seed_bytes/2, random_seed/0, sent_bytes/2, take_ranges/3, ranges_add_loop/3, drop_ranges/2, ranges_has/2, stream_chunk_cap/0, crypto_chunk_cap/0, ck_count/1, ck_bytes/1, reasm_insert/5, chunks_len/2, rev_onto/2, tp_int/2, tp_bytes/2, decode_tp/3, peer_tp_flow/5, hs_wrap/2, hs_secrets/2, ap_secrets/2, finished_mac/2, cv_content/1, alpn_bytes/1, sn_count/1, sn_tmax/1, sn_put/2, sn_get/2, sn_min/1, sn_drop_min/1, sn_del/2, sn_del_acked/2, sn_range_desc/4, sn_all/2, loss_delay/1, pto_period/2, rtt_update/2, cc_on_ack/2, cc_on_loss/3, acked_packets/2, lost_packets/4, loss_deadline_loop/3, dl_min/2, uni_sid/1, stream_sendable/1, stream_tx_done/1, drop_sid/3, max_path_resps/0, pn_sum/2, max_pkt/0, deadline_after/2, max_server_conns/0, dgram_dcid/1, call_tag/0, vlq_len/1, vlq_decode_min/2, pn_encode_len/2, pn_decode/3, pn_window_add/3, pn_window_dup/3, parse_hdr_raw/2, map_keys_for/4, list_drop_eq/3, map_del_keys/2, map_put_val/3, dec_ack_raw/4, dec_stream_raw/4, dec_close_raw/4, dec_new_cid_raw/3, stream_totals_map/5, window_end/2, encode_tp_raw/8, stream_rx_step/5, stream_reset_step/4, flow_credit_streams/3, flow_open_stream/4, flow_consume_credit/5]).

%% One sent ack-eliciting packet awaiting acknowledgement.
-record(qsent, {pn, time, size, frames}).

%% One stream: chunked send queue (head chunk and read position, forward and reversed tail chunks, unsent bytes), send
%% offset/FIN/limit/reset, and receive reassembly, ready queue (reversed), final size, high offset, limit, read, reset.
-record(qstream, {id, tx_head, tx_pos, tx_q, tx_rq, tx_unsent, tx_off, tx_fin, tx_fin_sent, tx_max, tx_reset, rx_chunks, rx_off, rx_ready, rx_ready_len, rx_fin, rx_high, rx_max, rx_read, rx_reset, fin_delivered}).

%% RFC 9002 / RFC 9438 CUBIC congestion, HyStart++ and RTT state (nanoseconds).
-record(qcong, {cwnd, ssthresh, bif, recovery, srtt, rttvar, latest, pto_count, probes, w_max, w_last_max, epoch_start, origin_point, k_ms, w_est, min_rtt, curr_rtt_min, rtt_samples, css_rounds}).

%% Connection flow control, stream accounting and migration transport parameter flags.
-record(qflow, {peer_max_data, tx_data, rx_max_data, rx_data, rx_read, peer_sd_bl, peer_sd_br, peer_sd_uni, peer_max_bidi, peer_max_uni, next_bidi, next_uni, peer_bidi_count, peer_uni_count, our_max_bidi, our_max_uni, peer_bidi_closed, peer_uni_closed, peer_acl, peer_no_mig, local_no_mig, peer_max_udp}).

%% Packet counters.
-record(qcnt, {sent, recv, lost, retx, dropped, app_elic}).

%% Handshake secrets, progress (client steps 0..5, server steps 10..12) and negotiated TLS 1.3 cipher.
-record(qhs, {priv, pub, random, transcript, hs_secret, c_hs, s_hs, peer_key, step, cipher, cipher_pref}).

%% Reassembly outcome: remaining out-of-order chunks (disjoint, all above off), new contiguous offset,
%% newly contiguous data, and ok nil when the insert would exceed the chunk-count cap.
-record(rxins, {chunks, off, data, ok}).

%% Parsed raw QUIC header fields before wrapping in QHdr.
-record(hdrraw, {long, ptype, dcid, scid, token, pnoff, end_}).

%% Result of validating and reassembling one STREAM frame against a stream and flow state (err < 0 = ok).
-record(streamrxres, {err, msg, st, fl}).

%% Result of validating a peer RESET_STREAM against an existing stream (err < 0 = ok, credit = bytes to return).
-record(streamresetres, {err, msg, st, fl, credit}).

%% Result of advancing stream and connection receive windows after consuming n bytes (0 = no update).
-record(creditres, {st, fl, smax, cmax}).

%% Out-of-order reassembly chunks of one CRYPTO or STREAM receive side, ordered by start offset: an AVL
%% tree whose nodes cache their height and chunk count (CkTip is the empty tree).
%% -type chunktree() :: {cktip} | {cknode, chunktree(), integer(), string(), chunktree(), integer(), integer()}.

%% In-flight packets of one packet number space, ordered by packet number: an AVL tree whose nodes cache
%% their height, packet count and latest send time (SnTip is the empty tree).
%% -type senttree(F) :: {sntip} | {snnode, senttree(F), qsent(F), senttree(F), integer(), integer(), integer()}.

% module acr_quic_wire

%% Encode the low 8 bits of v as one byte.
% -spec b1(integer()) -> string().
b1(V) ->
    bytes_byte((V band 255)).

%% Encode the low 16 bits of v big-endian.
% local
% -spec be16(integer()) -> string().
be16(V) ->
    (b1((V bsr 8)) ++ b1(V)).

%% Swap the 4 bytes of an unsigned 32-bit word between big-endian and little-endian order.
% local
% -spec swap32(integer()) -> integer().
swap32(V) ->
    ((al_wrap(((V band 255) bsl 24)) bor al_wrap(((V band 65280) bsl 8))) bor (((V bsr 8) band 65280) bor ((V bsr 24) band 255))).

%% Encode the low 24 bits of v big-endian (handshake message lengths).
% local
% -spec be24(integer()) -> string().
be24(V) ->
    (b1((V bsr 16)) ++ b1((V bsr 8)) ++ b1(V)).

%% Encode the low 32 bits of v big-endian via a single native bytes-u32 allocation.
% -spec be32(integer()) -> string().
be32(V) ->
    bytes_u32(swap32(V)).

%% Encode a non-negative fixnum as 8 big-endian bytes (AEAD nonce packet number).
% local
% -spec be64(integer()) -> string().
be64(V) ->
    (be32((V bsr 32)) ++ be32(V)).

%% Read a big-endian 24-bit integer at offset i.
% -spec rd24(string(), integer()) -> integer().
rd24(S, I) ->
    (al_wrap((al_at(S, I) bsl 16)) bor (al_wrap((al_at(S, al_wrap((I + 1))) bsl 8)) bor al_at(S, al_wrap((I + 2))))).

%% Read a big-endian 32-bit integer at offset i.
% -spec rd32(string(), integer()) -> integer().
rd32(S, I) ->
    (al_wrap((rd24(S, I) bsl 8)) bor al_at(S, al_wrap((I + 3)))).

%% Fold a bounded big-endian byte span into an integer for packet numbers and varints.
% -spec be_int(string(), integer(), integer(), integer()) -> integer().
be_int(S, I, End, Acc) ->
    case (I >= End) of
        true -> Acc;
        false -> be_int(S, al_wrap((I + 1)), End, (al_wrap((Acc bsl 8)) bor al_at(S, I)))
    end.

%% Accumulate n copies of byte b into chunk list acc.
% local
% -spec rep_loop(integer(), string(), list(string())) -> string().
rep_loop(N, B, Acc) ->
    case (N =< 0) of
        true -> bytes_concat(Acc);
        false -> rep_loop(al_wrap((N - 1)), B, al_cons(B, Acc))
    end.

%% Build n zero bytes for padding, nonces and HKDF inputs.
% -spec zeros(integer()) -> string().
zeros(N) ->
    case (N =< 0) of
        true -> "";
        false -> zeros_pos(N)
    end.

%% n > 0 zero bytes built from 8-byte chunks.
% local
% -spec zeros_pos(integer()) -> string().
zeros_pos(N) ->
    rep_loop((N bsr 3), bytes_u64(0), [al_sub(bytes_u64(0), 0, (N band 7))]).

%% Append XOR of a[i..n) and b[i..n) into sb.
% local
% !unique: Sb: !strbuf
% -spec xor_sb_loop(string(), string(), integer(), integer(), strbuf()) -> string().
xor_sb_loop(A, B, I, N, Sb) ->
    case (I >= N) of
        true -> strbuf_to_str(Sb);
        false -> xor_sb_loop(A, B, al_wrap((I + 1)), N, strbuf_push_byte_bang(Sb, (al_at(A, I) bxor al_at(B, I))))
    end.

%% XOR equal-length byte strings with zero-loop fast paths for 1..4 byte packet number masks.
% -spec xor_bytes(string(), string()) -> string().
xor_bytes(A, B) ->
    N = al_len(A),
    case (N =:= 1) of
        true -> bytes_byte((al_at(A, 0) bxor al_at(B, 0)));
        false -> case (N =:= 2) of
            true -> (bytes_byte((al_at(A, 0) bxor al_at(B, 0))) ++ bytes_byte((al_at(A, 1) bxor al_at(B, 1))));
            false -> case (N =:= 4) of
                true -> bytes_u32((bytes_u32_at(A, 0) bxor bytes_u32_at(B, 0)));
                false -> xor_sb_loop(A, B, 0, N, strbuf_new(N))
            end
        end
    end.

%% Accumulate byte differences so the comparison time depends only on the length.
% local
% -spec ct_eq_loop(string(), string(), integer(), integer()) -> boolean().
ct_eq_loop(A, B, I, D) ->
    case (I >= al_len(A)) of
        true -> (D =:= 0);
        false -> ct_eq_loop(A, B, al_wrap((I + 1)), (D bor (al_at(A, I) bxor al_at(B, I))))
    end.

%% Constant-time equality for Finished verification.
% -spec ct_eq(string(), string()) -> boolean().
ct_eq(A, B) ->
    case (al_len(A) =:= al_len(B)) of true -> ct_eq_loop(A, B, 0, 0); false -> nil end.

%% Smaller of two fixnums.
% -spec imin(integer(), integer()) -> integer().
imin(A, B) ->
    case (A < B) of
        true -> A;
        false -> B
    end.

%% Larger of two fixnums.
% -spec imax(integer(), integer()) -> integer().
imax(A, B) ->
    case (A > B) of
        true -> A;
        false -> B
    end.

%% Saturating 61-bit signed fixnum addition (clamps at +/-2^60 boundaries instead of wrapping).
% -spec fx_sat_add(integer(), integer()) -> integer().
fx_sat_add(A, B) ->
    case ((B > 0) andalso (A > al_wrap((1152921504606846975 - B)))) of
        true -> 1152921504606846975;
        false -> case ((B < 0) andalso (A < al_wrap((-1152921504606846976 - B)))) of
            true -> -1152921504606846976;
            false -> al_wrap((A + B))
        end
    end.

%% Saturating 61-bit signed fixnum subtraction (clamps at +/-2^60 boundaries instead of wrapping).
% -spec fx_sat_sub(integer(), integer()) -> integer().
fx_sat_sub(A, B) ->
    case ((B < 0) andalso (A > al_wrap((1152921504606846975 + B)))) of
        true -> 1152921504606846975;
        false -> case ((B > 0) andalso (A < al_wrap((-1152921504606846976 + B)))) of
            true -> -1152921504606846976;
            false -> al_wrap((A - B))
        end
    end.

%% Saturating 61-bit multiplication for non-negative fixnums (returns 0 when either operand <= 0).
% -spec fx_sat_mul_pos(integer(), integer()) -> integer().
fx_sat_mul_pos(A, B) ->
    case ((A =< 0) orelse (B =< 0)) of
        true -> 0;
        false -> case (A > al_wrap(al_div(1152921504606846975, B))) of
            true -> 1152921504606846975;
            false -> al_wrap((A * B))
        end
    end.

%% Lowercase hex digit for a nibble.
% local
% -spec hex_nib(integer()) -> string().
hex_nib(V) ->
    bytes_byte(
        case (V < 10) of
            true -> al_wrap((48 + V));
            false -> al_wrap((87 + V))
        end
    ).

%% Hex-encode s from the end so the chunk list comes out in order.
% -spec hex_loop(string(), integer(), list(string())) -> string().
hex_loop(S, I, Acc) ->
    case (I < 0) of
        true -> bytes_concat(Acc);
        false ->
            hex_loop(
                S,
                al_wrap((I - 1)),
                [hex_nib((al_at(S, I) bsr 4)) | al_cons(hex_nib((al_at(S, I) band 15)), Acc)]
            )
    end.

%% Decode one hex digit to 0..15, or -1 when invalid.
% local
% -spec unhex_val(integer()) -> integer().
unhex_val(C) ->
    case ((C >= 48) andalso (C =< 57)) of
        true -> al_wrap((C - 48));
        false -> case ((C >= 97) andalso (C =< 102)) of
            true -> al_wrap((C - 87));
            false -> case ((C >= 65) andalso (C =< 70)) of
                true -> al_wrap((C - 55));
                false -> -1
            end
        end
    end.

%% Decode hex pairs from offset i, failing on any invalid digit.
% local
% -spec unhex_loop(string(), integer(), list(string())) -> string() | nil.
unhex_loop(S, I, Acc) ->
    case (I >= al_len(S)) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            H = unhex_val(al_at(S, I)),
            L = unhex_val(al_at(S, al_wrap((I + 1)))),
            case ((H < 0) orelse (L < 0)) of
                true -> nil;
                false -> unhex_loop(S, al_wrap((I + 2)), al_cons(b1((al_wrap((H bsl 4)) bor L)), Acc))
            end
    end.

%% Decode a hex string to bytes, or nil for odd length or invalid digits.
% -spec unhex(string()) -> string() | nil.
unhex(S) ->
    case ((al_len(S) band 1) =:= 1) of
        true -> nil;
        false -> unhex_loop(S, 0, nil)
    end.

%% Decode a trusted constant hex string, failing loudly on a typo.
% -spec hexc(string()) -> string().
hexc(S) ->
    R = unhex(S),
    case (R =:= nil orelse R =:= []) of
        true -> error("acr_quic: bad hex constant");
        false -> R
    end.

%% Largest varint this implementation represents (fixnum ceiling 2^60-1, below the RFC's 2^62-1).
% -spec vlq_ceiling() -> integer().
vlq_ceiling() ->
    1152921504606846975.

%% Minimal varint encoding of v, or nil when v is negative or above the fixnum ceiling.
% -spec vlq_encode(integer()) -> string() | nil.
vlq_encode(V) ->
    case ((V < 0) orelse (V > vlq_ceiling())) of
        true -> nil;
        false -> case (V < 64) of
            true -> b1(V);
            false -> case (V < 16384) of
                true -> be16((V bor 16384));
                false -> case (V < 1073741824) of
                    true -> be32((V bor 2147483648));
                    false -> (be32(((V bsr 32) bor 3221225472)) ++ be32(V))
                end
            end
        end
    end.

%% Encode a varint the implementation produced itself; an out-of-range value is a bug.
% -spec vlq(integer()) -> string().
vlq(V) ->
    E = vlq_encode(V),
    case (E =:= nil orelse E =:= []) of
        true -> error("acr_quic: varint out of range");
        false -> E
    end.

%% Encoded size announced by the two high bits of the first byte.
% -spec vlq_size_at(string(), integer()) -> integer().
vlq_size_at(S, Off) ->
    al_wrap((1 bsl ((al_at(S, Off) bsr 6) band 63))).

%% True when a complete varint fits before end and its value stays within the fixnum ceiling.
% -spec vlq_ok(string(), integer(), integer()) -> boolean().
vlq_ok(S, Off, End) ->
    ((Off >= 0) andalso
        (Off < End) andalso
        (al_wrap((Off + vlq_size_at(S, Off))) =< End) andalso
        ((al_at(S, Off) < 192) orelse ((al_at(S, Off) band 63) < 16))).

%% Value of the varint at off (caller has checked vlq-ok).
% -spec vlq_at(string(), integer()) -> integer().
vlq_at(S, Off) ->
    be_int(S, al_wrap((Off + 1)), al_wrap((Off + vlq_size_at(S, Off))), (al_at(S, Off) band 63)).

%% Decode a varint at off as (value . next-offset), or nil when truncated or overflowing.
% -spec vlq_decode(string(), integer()) -> {integer(), integer()} | nil.
vlq_decode(S, Off) ->
    case al_truthy(vlq_ok(S, Off, al_len(S))) of
        true -> al_cons(vlq_at(S, Off), al_wrap((Off + vlq_size_at(S, Off))));
        false -> nil
    end.

%% Read n consecutive varints before end as (values . next-offset), or nil when malformed.
% -spec vlqs(string(), integer(), integer(), integer(), list(integer())) -> {list(integer()), integer()} | nil.
vlqs(S, Off, End, N, Acc) ->
    case (N =< 0) of
        true -> al_cons(lists:reverse(Acc), Off);
        false -> case al_truthy(vlq_ok(S, Off, End)) of
            true -> vlqs(S, al_wrap((Off + vlq_size_at(S, Off))), End, al_wrap((N - 1)), al_cons(vlq_at(S, Off), Acc));
            false -> nil
        end
    end.

%% Low n bytes of pn, big-endian (fast paths for common 1- and 2-byte packet numbers).
% -spec pn_bytes(integer(), integer()) -> string().
pn_bytes(Pn, N) ->
    case (N =:= 1) of
        true -> bytes_byte((Pn band 255));
        false -> case (N =:= 2) of
            true -> (bytes_byte(((Pn bsr 8) band 255)) ++ bytes_byte((Pn band 255)));
            false -> case (N =:= 4) of
                true -> be32(Pn);
                false -> al_sub(be32(Pn), al_wrap((4 - N)), 4)
            end
        end
    end.

%% Encode the additional ACK ranges as gap/length varint pairs after the first range.
% local
% -spec enc_ack_ranges(integer(), list({integer(), integer()}), list(string())) -> string().
enc_ack_ranges(PrevLo, Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Hi = al_car(al_car(Rs)),
            Lo = al_cdr(al_car(Rs)),
            enc_ack_ranges(
                Lo,
                al_cdr(Rs),
                al_cons((vlq(al_wrap((al_wrap((PrevLo - Hi)) - 2))) ++ vlq(al_wrap((Hi - Lo)))), Acc)
            )
    end.

%% Encode an ACK frame (type 0x02) from descending ranges.
% -spec enc_ack(integer(), list({integer(), integer()})) -> string().
enc_ack(Delay, Rs) ->
    Hi = al_car(al_car(Rs)),
    Lo = al_cdr(al_car(Rs)),
    (b1(2) ++ vlq(Hi) ++ vlq(Delay) ++ vlq(al_wrap((al_len(Rs) - 1))) ++ vlq(al_wrap((Hi - Lo))) ++ enc_ack_ranges(Lo, al_cdr(Rs), nil)).

%% Largest stream count we open or grant (index n has ID 4n+3, so more would pass the fixnum ceiling 2^60-1);
%% received counts up to the RFC 9000 maximum 2^60 are legal and are clamped to it.
% -spec max_stream_count() -> integer().
max_stream_count() ->
    288230376151711744.

%% Count a run of zero bytes (consecutive PADDING frames).
% -spec zero_run(string(), integer(), integer()) -> integer().
zero_run(S, I, End) ->
    case ((I < End) andalso (al_at(S, I) =:= 0)) of
        true -> zero_run(S, al_wrap((I + 1)), End);
        false -> I
    end.

%% Stream count at off as (count . next-offset), nil when truncated or above the RFC 9000 maximum 2^60 (Sections
%% 4.6, 18.2, 19.11, 19.14); 2^60's only encoding (d0 00 .. 00) exceeds the fixnum ceiling and reads as 2^60-1.
% -spec stream_count_at(string(), integer(), integer()) -> {integer(), integer()} | nil.
stream_count_at(S, Off, End) ->
    case al_truthy(vlq_ok(S, Off, End)) of
        true -> al_cons(vlq_at(S, Off), al_wrap((Off + vlq_size_at(S, Off))));
        false -> case ((Off >= 0) andalso
            (al_wrap((Off + 8)) =< End) andalso
            (al_at(S, Off) =:= 208) andalso
            (zero_run(S, al_wrap((Off + 1)), al_wrap((Off + 8))) =:= al_wrap((Off + 8)))) of
            true -> al_cons(vlq_ceiling(), al_wrap((Off + 8)));
            false -> nil
        end
    end.

%% Decode additional ACK ranges, rejecting any that would go below packet number zero.
% -spec dec_ack_ranges(string(), integer(), integer(), integer(), integer(), list({integer(), integer()})) -> {list({integer(), integer()}), integer()} | nil.
dec_ack_ranges(S, P, End, N, PrevLo, Acc) ->
    case (N =< 0) of
        true -> al_cons(lists:reverse(Acc), P);
        false ->
            R = vlqs(S, P, End, 2, nil),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    Gap = al_nth(0, al_car(R)),
                    Rl = al_nth(1, al_car(R)),
                    case ((Gap < 0) orelse (PrevLo < 2) orelse (Gap > al_wrap((PrevLo - 2)))) of
                        true -> nil;
                        false ->
                            Hi = al_wrap((al_wrap((PrevLo - Gap)) - 2)),
                            case ((Rl < 0) orelse (Rl > Hi)) of
                                true -> nil;
                                false ->
                                    dec_ack_ranges(
                                        S,
                                        al_cdr(R),
                                        End,
                                        al_wrap((N - 1)),
                                        al_wrap((Hi - Rl)),
                                        al_cons(al_cons(Hi, al_wrap((Hi - Rl))), Acc)
                                    )
                            end
                    end
            end
    end.

%% Decode a varint length followed by that many bytes as (bytes . next), or nil.
% -spec dec_lenbytes(string(), integer(), integer()) -> {string(), integer()} | nil.
dec_lenbytes(S, P, End) ->
    case (not al_truthy(vlq_ok(S, P, End))) of
        true -> nil;
        false ->
            N = vlq_at(S, P),
            Q = al_wrap((P + vlq_size_at(S, P))),
            case ((N < 0) orelse (N > al_wrap((End - Q)))) of
                true -> nil;
                false -> al_cons(al_sub(S, Q, al_wrap((Q + N))), al_wrap((Q + N)))
            end
    end.

%% Per-packet AEAD nonce: the 12-byte IV XORed with the left-padded 64-bit big-endian packet number.
% -spec pn_nonce(string(), integer()) -> string().
pn_nonce(Iv, Pn) ->
    W1 = (bytes_u32_at(Iv, 4) bxor swap32((Pn bsr 32))),
    W2 = (bytes_u32_at(Iv, 8) bxor swap32(Pn)),
    (al_sub(Iv, 0, 4) ++ bytes_u32(W1) ++ bytes_u32(W2)).

%% ChaCha20 header protection mask (RFC 9001 Section 5.4.4): counter and nonce come from the sample.
% -spec hp_mask(string(), string()) -> string().
hp_mask(Hp, Sample) ->
    al_sub(acr_tls:chacha20_block(Hp, bytes_u32_at(Sample, 0), al_sub(Sample, 4, 16)), 0, 5).

%% Append zero bytes (PADDING frames) until payload has at least n bytes.
% -spec pad_min(string(), integer()) -> string().
pad_min(Payload, N) ->
    case (al_len(Payload) >= N) of
        true -> Payload;
        false -> (Payload ++ zeros(al_wrap((N - al_len(Payload)))))
    end.

%% Pad a 1-RTT short-header payload so the protected datagram reaches at least 1200 bytes (RFC 9000 Section 8.2.1).
% -spec pad_short_1200(string(), integer(), integer(), integer()) -> string().
pad_short_1200(Payload, DcidLen, Pn, LargestAcked) ->
    pad_min(Payload, imax(0, al_wrap((al_wrap((1183 - DcidLen)) - pn_encode_len(Pn, LargestAcked))))).

%% True when the reserved bits of an unmasked first byte are set (long 0x0c, short 0x18).
% -spec reserved_set(boolean(), integer()) -> boolean().
reserved_set(Long, B0) ->
    (not ((B0 band case al_truthy(Long) of
    true -> 12;
    false -> 24
end) =:= 0)).

make_qsent(Pn, Time, Size, Frames) -> #qsent{pn = Pn, time = Time, size = Size, frames = Frames}.
qsent_p(X) -> is_record(X, qsent).
qsent_pn(#qsent{pn = Val}) -> Val.
qsent_with_pn(Rec, Val) -> Rec#qsent{pn = Val}.
qsent_time(#qsent{time = Val}) -> Val.
qsent_with_time(Rec, Val) -> Rec#qsent{time = Val}.
qsent_size(#qsent{size = Val}) -> Val.
qsent_with_size(Rec, Val) -> Rec#qsent{size = Val}.
qsent_frames(#qsent{frames = Val}) -> Val.
qsent_with_frames(Rec, Val) -> Rec#qsent{frames = Val}.

make_qstream(Id, TxHead, TxPos, TxQ, TxRq, TxUnsent, TxOff, TxFin, TxFinSent, TxMax, TxReset, RxChunks, RxOff, RxReady, RxReadyLen, RxFin, RxHigh, RxMax, RxRead, RxReset, FinDelivered) -> #qstream{id = Id, tx_head = TxHead, tx_pos = TxPos, tx_q = TxQ, tx_rq = TxRq, tx_unsent = TxUnsent, tx_off = TxOff, tx_fin = TxFin, tx_fin_sent = TxFinSent, tx_max = TxMax, tx_reset = TxReset, rx_chunks = RxChunks, rx_off = RxOff, rx_ready = RxReady, rx_ready_len = RxReadyLen, rx_fin = RxFin, rx_high = RxHigh, rx_max = RxMax, rx_read = RxRead, rx_reset = RxReset, fin_delivered = FinDelivered}.
qstream_p(X) -> is_record(X, qstream).
qstream_id(#qstream{id = Val}) -> Val.
qstream_with_id(Rec, Val) -> Rec#qstream{id = Val}.
qstream_tx_head(#qstream{tx_head = Val}) -> Val.
qstream_with_tx_head(Rec, Val) -> Rec#qstream{tx_head = Val}.
qstream_tx_pos(#qstream{tx_pos = Val}) -> Val.
qstream_with_tx_pos(Rec, Val) -> Rec#qstream{tx_pos = Val}.
qstream_tx_q(#qstream{tx_q = Val}) -> Val.
qstream_with_tx_q(Rec, Val) -> Rec#qstream{tx_q = Val}.
qstream_tx_rq(#qstream{tx_rq = Val}) -> Val.
qstream_with_tx_rq(Rec, Val) -> Rec#qstream{tx_rq = Val}.
qstream_tx_unsent(#qstream{tx_unsent = Val}) -> Val.
qstream_with_tx_unsent(Rec, Val) -> Rec#qstream{tx_unsent = Val}.
qstream_tx_off(#qstream{tx_off = Val}) -> Val.
qstream_with_tx_off(Rec, Val) -> Rec#qstream{tx_off = Val}.
qstream_tx_fin(#qstream{tx_fin = Val}) -> Val.
qstream_with_tx_fin(Rec, Val) -> Rec#qstream{tx_fin = Val}.
qstream_tx_fin_sent(#qstream{tx_fin_sent = Val}) -> Val.
qstream_with_tx_fin_sent(Rec, Val) -> Rec#qstream{tx_fin_sent = Val}.
qstream_tx_max(#qstream{tx_max = Val}) -> Val.
qstream_with_tx_max(Rec, Val) -> Rec#qstream{tx_max = Val}.
qstream_tx_reset(#qstream{tx_reset = Val}) -> Val.
qstream_with_tx_reset(Rec, Val) -> Rec#qstream{tx_reset = Val}.
qstream_rx_chunks(#qstream{rx_chunks = Val}) -> Val.
qstream_with_rx_chunks(Rec, Val) -> Rec#qstream{rx_chunks = Val}.
qstream_rx_off(#qstream{rx_off = Val}) -> Val.
qstream_with_rx_off(Rec, Val) -> Rec#qstream{rx_off = Val}.
qstream_rx_ready(#qstream{rx_ready = Val}) -> Val.
qstream_with_rx_ready(Rec, Val) -> Rec#qstream{rx_ready = Val}.
qstream_rx_ready_len(#qstream{rx_ready_len = Val}) -> Val.
qstream_with_rx_ready_len(Rec, Val) -> Rec#qstream{rx_ready_len = Val}.
qstream_rx_fin(#qstream{rx_fin = Val}) -> Val.
qstream_with_rx_fin(Rec, Val) -> Rec#qstream{rx_fin = Val}.
qstream_rx_high(#qstream{rx_high = Val}) -> Val.
qstream_with_rx_high(Rec, Val) -> Rec#qstream{rx_high = Val}.
qstream_rx_max(#qstream{rx_max = Val}) -> Val.
qstream_with_rx_max(Rec, Val) -> Rec#qstream{rx_max = Val}.
qstream_rx_read(#qstream{rx_read = Val}) -> Val.
qstream_with_rx_read(Rec, Val) -> Rec#qstream{rx_read = Val}.
qstream_rx_reset(#qstream{rx_reset = Val}) -> Val.
qstream_with_rx_reset(Rec, Val) -> Rec#qstream{rx_reset = Val}.
qstream_fin_delivered(#qstream{fin_delivered = Val}) -> Val.
qstream_with_fin_delivered(Rec, Val) -> Rec#qstream{fin_delivered = Val}.

make_qcong(Cwnd, Ssthresh, Bif, Recovery, Srtt, Rttvar, Latest, PtoCount, Probes, WMax, WLastMax, EpochStart, OriginPoint, KMs, WEst, MinRtt, CurrRttMin, RttSamples, CssRounds) -> #qcong{cwnd = Cwnd, ssthresh = Ssthresh, bif = Bif, recovery = Recovery, srtt = Srtt, rttvar = Rttvar, latest = Latest, pto_count = PtoCount, probes = Probes, w_max = WMax, w_last_max = WLastMax, epoch_start = EpochStart, origin_point = OriginPoint, k_ms = KMs, w_est = WEst, min_rtt = MinRtt, curr_rtt_min = CurrRttMin, rtt_samples = RttSamples, css_rounds = CssRounds}.
qcong_p(X) -> is_record(X, qcong).
qcong_cwnd(#qcong{cwnd = Val}) -> Val.
qcong_with_cwnd(Rec, Val) -> Rec#qcong{cwnd = Val}.
qcong_ssthresh(#qcong{ssthresh = Val}) -> Val.
qcong_with_ssthresh(Rec, Val) -> Rec#qcong{ssthresh = Val}.
qcong_bif(#qcong{bif = Val}) -> Val.
qcong_with_bif(Rec, Val) -> Rec#qcong{bif = Val}.
qcong_recovery(#qcong{recovery = Val}) -> Val.
qcong_with_recovery(Rec, Val) -> Rec#qcong{recovery = Val}.
qcong_srtt(#qcong{srtt = Val}) -> Val.
qcong_with_srtt(Rec, Val) -> Rec#qcong{srtt = Val}.
qcong_rttvar(#qcong{rttvar = Val}) -> Val.
qcong_with_rttvar(Rec, Val) -> Rec#qcong{rttvar = Val}.
qcong_latest(#qcong{latest = Val}) -> Val.
qcong_with_latest(Rec, Val) -> Rec#qcong{latest = Val}.
qcong_pto_count(#qcong{pto_count = Val}) -> Val.
qcong_with_pto_count(Rec, Val) -> Rec#qcong{pto_count = Val}.
qcong_probes(#qcong{probes = Val}) -> Val.
qcong_with_probes(Rec, Val) -> Rec#qcong{probes = Val}.
qcong_w_max(#qcong{w_max = Val}) -> Val.
qcong_with_w_max(Rec, Val) -> Rec#qcong{w_max = Val}.
qcong_w_last_max(#qcong{w_last_max = Val}) -> Val.
qcong_with_w_last_max(Rec, Val) -> Rec#qcong{w_last_max = Val}.
qcong_epoch_start(#qcong{epoch_start = Val}) -> Val.
qcong_with_epoch_start(Rec, Val) -> Rec#qcong{epoch_start = Val}.
qcong_origin_point(#qcong{origin_point = Val}) -> Val.
qcong_with_origin_point(Rec, Val) -> Rec#qcong{origin_point = Val}.
qcong_k_ms(#qcong{k_ms = Val}) -> Val.
qcong_with_k_ms(Rec, Val) -> Rec#qcong{k_ms = Val}.
qcong_w_est(#qcong{w_est = Val}) -> Val.
qcong_with_w_est(Rec, Val) -> Rec#qcong{w_est = Val}.
qcong_min_rtt(#qcong{min_rtt = Val}) -> Val.
qcong_with_min_rtt(Rec, Val) -> Rec#qcong{min_rtt = Val}.
qcong_curr_rtt_min(#qcong{curr_rtt_min = Val}) -> Val.
qcong_with_curr_rtt_min(Rec, Val) -> Rec#qcong{curr_rtt_min = Val}.
qcong_rtt_samples(#qcong{rtt_samples = Val}) -> Val.
qcong_with_rtt_samples(Rec, Val) -> Rec#qcong{rtt_samples = Val}.
qcong_css_rounds(#qcong{css_rounds = Val}) -> Val.
qcong_with_css_rounds(Rec, Val) -> Rec#qcong{css_rounds = Val}.

make_qflow(PeerMaxData, TxData, RxMaxData, RxData, RxRead, PeerSdBl, PeerSdBr, PeerSdUni, PeerMaxBidi, PeerMaxUni, NextBidi, NextUni, PeerBidiCount, PeerUniCount, OurMaxBidi, OurMaxUni, PeerBidiClosed, PeerUniClosed, PeerAcl, PeerNoMig, LocalNoMig, PeerMaxUdp) -> #qflow{peer_max_data = PeerMaxData, tx_data = TxData, rx_max_data = RxMaxData, rx_data = RxData, rx_read = RxRead, peer_sd_bl = PeerSdBl, peer_sd_br = PeerSdBr, peer_sd_uni = PeerSdUni, peer_max_bidi = PeerMaxBidi, peer_max_uni = PeerMaxUni, next_bidi = NextBidi, next_uni = NextUni, peer_bidi_count = PeerBidiCount, peer_uni_count = PeerUniCount, our_max_bidi = OurMaxBidi, our_max_uni = OurMaxUni, peer_bidi_closed = PeerBidiClosed, peer_uni_closed = PeerUniClosed, peer_acl = PeerAcl, peer_no_mig = PeerNoMig, local_no_mig = LocalNoMig, peer_max_udp = PeerMaxUdp}.
qflow_p(X) -> is_record(X, qflow).
qflow_peer_max_data(#qflow{peer_max_data = Val}) -> Val.
qflow_with_peer_max_data(Rec, Val) -> Rec#qflow{peer_max_data = Val}.
qflow_tx_data(#qflow{tx_data = Val}) -> Val.
qflow_with_tx_data(Rec, Val) -> Rec#qflow{tx_data = Val}.
qflow_rx_max_data(#qflow{rx_max_data = Val}) -> Val.
qflow_with_rx_max_data(Rec, Val) -> Rec#qflow{rx_max_data = Val}.
qflow_rx_data(#qflow{rx_data = Val}) -> Val.
qflow_with_rx_data(Rec, Val) -> Rec#qflow{rx_data = Val}.
qflow_rx_read(#qflow{rx_read = Val}) -> Val.
qflow_with_rx_read(Rec, Val) -> Rec#qflow{rx_read = Val}.
qflow_peer_sd_bl(#qflow{peer_sd_bl = Val}) -> Val.
qflow_with_peer_sd_bl(Rec, Val) -> Rec#qflow{peer_sd_bl = Val}.
qflow_peer_sd_br(#qflow{peer_sd_br = Val}) -> Val.
qflow_with_peer_sd_br(Rec, Val) -> Rec#qflow{peer_sd_br = Val}.
qflow_peer_sd_uni(#qflow{peer_sd_uni = Val}) -> Val.
qflow_with_peer_sd_uni(Rec, Val) -> Rec#qflow{peer_sd_uni = Val}.
qflow_peer_max_bidi(#qflow{peer_max_bidi = Val}) -> Val.
qflow_with_peer_max_bidi(Rec, Val) -> Rec#qflow{peer_max_bidi = Val}.
qflow_peer_max_uni(#qflow{peer_max_uni = Val}) -> Val.
qflow_with_peer_max_uni(Rec, Val) -> Rec#qflow{peer_max_uni = Val}.
qflow_next_bidi(#qflow{next_bidi = Val}) -> Val.
qflow_with_next_bidi(Rec, Val) -> Rec#qflow{next_bidi = Val}.
qflow_next_uni(#qflow{next_uni = Val}) -> Val.
qflow_with_next_uni(Rec, Val) -> Rec#qflow{next_uni = Val}.
qflow_peer_bidi_count(#qflow{peer_bidi_count = Val}) -> Val.
qflow_with_peer_bidi_count(Rec, Val) -> Rec#qflow{peer_bidi_count = Val}.
qflow_peer_uni_count(#qflow{peer_uni_count = Val}) -> Val.
qflow_with_peer_uni_count(Rec, Val) -> Rec#qflow{peer_uni_count = Val}.
qflow_our_max_bidi(#qflow{our_max_bidi = Val}) -> Val.
qflow_with_our_max_bidi(Rec, Val) -> Rec#qflow{our_max_bidi = Val}.
qflow_our_max_uni(#qflow{our_max_uni = Val}) -> Val.
qflow_with_our_max_uni(Rec, Val) -> Rec#qflow{our_max_uni = Val}.
qflow_peer_bidi_closed(#qflow{peer_bidi_closed = Val}) -> Val.
qflow_with_peer_bidi_closed(Rec, Val) -> Rec#qflow{peer_bidi_closed = Val}.
qflow_peer_uni_closed(#qflow{peer_uni_closed = Val}) -> Val.
qflow_with_peer_uni_closed(Rec, Val) -> Rec#qflow{peer_uni_closed = Val}.
qflow_peer_acl(#qflow{peer_acl = Val}) -> Val.
qflow_with_peer_acl(Rec, Val) -> Rec#qflow{peer_acl = Val}.
qflow_peer_no_mig(#qflow{peer_no_mig = Val}) -> Val.
qflow_with_peer_no_mig(Rec, Val) -> Rec#qflow{peer_no_mig = Val}.
qflow_local_no_mig(#qflow{local_no_mig = Val}) -> Val.
qflow_with_local_no_mig(Rec, Val) -> Rec#qflow{local_no_mig = Val}.
qflow_peer_max_udp(#qflow{peer_max_udp = Val}) -> Val.
qflow_with_peer_max_udp(Rec, Val) -> Rec#qflow{peer_max_udp = Val}.

make_qcnt(Sent, Recv, Lost, Retx, Dropped, AppElic) -> #qcnt{sent = Sent, recv = Recv, lost = Lost, retx = Retx, dropped = Dropped, app_elic = AppElic}.
qcnt_p(X) -> is_record(X, qcnt).
qcnt_sent(#qcnt{sent = Val}) -> Val.
qcnt_with_sent(Rec, Val) -> Rec#qcnt{sent = Val}.
qcnt_recv(#qcnt{recv = Val}) -> Val.
qcnt_with_recv(Rec, Val) -> Rec#qcnt{recv = Val}.
qcnt_lost(#qcnt{lost = Val}) -> Val.
qcnt_with_lost(Rec, Val) -> Rec#qcnt{lost = Val}.
qcnt_retx(#qcnt{retx = Val}) -> Val.
qcnt_with_retx(Rec, Val) -> Rec#qcnt{retx = Val}.
qcnt_dropped(#qcnt{dropped = Val}) -> Val.
qcnt_with_dropped(Rec, Val) -> Rec#qcnt{dropped = Val}.
qcnt_app_elic(#qcnt{app_elic = Val}) -> Val.
qcnt_with_app_elic(Rec, Val) -> Rec#qcnt{app_elic = Val}.

make_qhs(Priv, Pub, Random, Transcript, HsSecret, CHs, SHs, PeerKey, Step, Cipher, CipherPref) -> #qhs{priv = Priv, pub = Pub, random = Random, transcript = Transcript, hs_secret = HsSecret, c_hs = CHs, s_hs = SHs, peer_key = PeerKey, step = Step, cipher = Cipher, cipher_pref = CipherPref}.
qhs_p(X) -> is_record(X, qhs).
qhs_priv(#qhs{priv = Val}) -> Val.
qhs_with_priv(Rec, Val) -> Rec#qhs{priv = Val}.
qhs_pub(#qhs{pub = Val}) -> Val.
qhs_with_pub(Rec, Val) -> Rec#qhs{pub = Val}.
qhs_random(#qhs{random = Val}) -> Val.
qhs_with_random(Rec, Val) -> Rec#qhs{random = Val}.
qhs_transcript(#qhs{transcript = Val}) -> Val.
qhs_with_transcript(Rec, Val) -> Rec#qhs{transcript = Val}.
qhs_hs_secret(#qhs{hs_secret = Val}) -> Val.
qhs_with_hs_secret(Rec, Val) -> Rec#qhs{hs_secret = Val}.
qhs_c_hs(#qhs{c_hs = Val}) -> Val.
qhs_with_c_hs(Rec, Val) -> Rec#qhs{c_hs = Val}.
qhs_s_hs(#qhs{s_hs = Val}) -> Val.
qhs_with_s_hs(Rec, Val) -> Rec#qhs{s_hs = Val}.
qhs_peer_key(#qhs{peer_key = Val}) -> Val.
qhs_with_peer_key(Rec, Val) -> Rec#qhs{peer_key = Val}.
qhs_step(#qhs{step = Val}) -> Val.
qhs_with_step(Rec, Val) -> Rec#qhs{step = Val}.
qhs_cipher(#qhs{cipher = Val}) -> Val.
qhs_with_cipher(Rec, Val) -> Rec#qhs{cipher = Val}.
qhs_cipher_pref(#qhs{cipher_pref = Val}) -> Val.
qhs_with_cipher_pref(Rec, Val) -> Rec#qhs{cipher_pref = Val}.

%% Fresh stream with the given send and receive limits.
% -spec new_stream(integer(), integer(), integer()) -> qstream().
new_stream(Sid, TxMax, RxMax) ->
    make_qstream(
        Sid,
        "",
        0,
        nil,
        nil,
        0,
        0,
        nil,
        nil,
        TxMax,
        nil,
        {cktip},
        0,
        nil,
        0,
        -1,
        0,
        RxMax,
        0,
        -1,
        nil
    ).

%% Derive 32 independent bytes for purpose label from a connection seed.
% -spec seed_bytes(string(), string()) -> string().
seed_bytes(Seed, Label) ->
    hmac_sha256(Seed, Label).

%% Fresh 32-byte connection seed straight from the OS CSPRNG (runtime PAL getrandom / arc4random_buf /
%% BCryptGenRandom); sys-random-bytes raises instead of returning short or predictable output.
% !caps: !fs-ro
% -spec random_seed() -> string().
random_seed() ->
    R = sys_random_bytes(32),
    case (al_len(R) =:= 32) of
        true -> R;
        false -> error("acr_quic: OS CSPRNG returned short output")
    end.

%% Sum the in-flight bytes of sent packets.
% -spec sent_bytes(list(qsent(F)), integer()) -> integer().
sent_bytes(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> sent_bytes(al_cdr(Ps), al_wrap((Acc + qsent_size(al_car(Ps)))))
    end.

%% Keep at most n leading ranges.
% -spec take_ranges(list({integer(), integer()}), integer(), list({integer(), integer()})) -> list({integer(), integer()}).
take_ranges(Rs, N, Acc) ->
    case ((Rs =:= nil orelse Rs =:= []) orelse (N =< 0)) of
        true -> lists:reverse(Acc);
        false -> take_ranges(al_cdr(Rs), al_wrap((N - 1)), al_cons(al_car(Rs), Acc))
    end.

%% Insert pn into descending disjoint ranges, merging neighbours (overflow-safe at hi = 2^60 - 1).
% -spec ranges_add_loop(list({integer(), integer()}), integer(), list({integer(), integer()})) -> list({integer(), integer()}).
ranges_add_loop(Rs, Pn, Prefix) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> (lists:reverse(Prefix) ++ [al_cons(Pn, Pn)]);
        false ->
            Hi = al_car(al_car(Rs)),
            Lo = al_cdr(al_car(Rs)),
            case ((Pn > Hi) andalso (al_wrap((Pn - Hi)) > 1)) of
                true -> (lists:reverse(Prefix) ++ al_cons(al_cons(Pn, Pn), Rs));
                false -> case ((Pn > Hi) andalso (al_wrap((Pn - Hi)) =:= 1)) of
                    true -> (lists:reverse(Prefix) ++ al_cons(al_cons(Pn, Lo), al_cdr(Rs)));
                    false -> case (Pn >= Lo) of
                        true -> (lists:reverse(Prefix) ++ Rs);
                        false -> case (al_wrap((Lo - Pn)) =:= 1) of
                            true -> Rest = al_cdr(Rs),
                            case ((not (Rest =:= nil orelse Rest =:= [])) andalso
                                (Pn > al_car(al_car(Rest))) andalso
                                (al_wrap((Pn - al_car(al_car(Rest)))) =:= 1)) of
                                true -> (lists:reverse(Prefix) ++ al_cons(al_cons(Hi, al_cdr(al_car(Rest))), al_cdr(Rest)));
                                false -> (lists:reverse(Prefix) ++ al_cons(al_cons(Hi, Pn), Rest))
                            end;
                            false -> ranges_add_loop(al_cdr(Rs), Pn, al_cons(al_car(Rs), Prefix))
                        end
                    end
                end
            end
    end.

%% Ranges after the first n (the ones take-ranges drops).
% -spec drop_ranges(list({integer(), integer()}), integer()) -> list({integer(), integer()}).
drop_ranges(Rs, N) ->
    case ((Rs =:= nil orelse Rs =:= []) orelse (N =< 0)) of
        true -> Rs;
        false -> drop_ranges(al_cdr(Rs), al_wrap((N - 1)))
    end.

%% True when pn was already received (duplicate suppression).
% -spec ranges_has(list({integer(), integer()}), integer()) -> boolean().
ranges_has(Rs, Pn) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case ((Pn =< al_car(al_car(Rs))) andalso (Pn >= al_cdr(al_car(Rs)))) of
            true -> true;
            false -> ranges_has(al_cdr(Rs), Pn)
        end
    end.

%% True when pn lies in one of the acknowledged ranges.
% local
% -spec in_ranges(list({integer(), integer()}), integer()) -> boolean().
in_ranges(Rs, Pn) ->
    ranges_has(Rs, Pn).

make_rxins(Chunks, Off, Data, Ok) -> #rxins{chunks = Chunks, off = Off, data = Data, ok = Ok}.
rxins_p(X) -> is_record(X, rxins).
rxins_chunks(#rxins{chunks = Val}) -> Val.
rxins_with_chunks(Rec, Val) -> Rec#rxins{chunks = Val}.
rxins_off(#rxins{off = Val}) -> Val.
rxins_with_off(Rec, Val) -> Rec#rxins{off = Val}.
rxins_data(#rxins{data = Val}) -> Val.
rxins_with_data(Rec, Val) -> Rec#rxins{data = Val}.
rxins_ok(#rxins{ok = Val}) -> Val.
rxins_with_ok(Rec, Val) -> Rec#rxins{ok = Val}.

%% Most out-of-order chunks buffered per stream (legitimate 1000-byte framing of a 256 KiB window
%% needs about 262).
% -spec stream_chunk_cap() -> integer().
stream_chunk_cap() ->
    1024.

%% Most out-of-order CRYPTO chunks buffered per packet number space (a 64 KiB window of 900-byte
%% frames needs about 73).
% -spec crypto_chunk_cap() -> integer().
crypto_chunk_cap() ->
    256.

%% Height of a chunk tree (0 when empty).
% local
% -spec ck_height(chunktree()) -> integer().
ck_height(Ck) ->
    case Ck of
        {cknode, _, _, _, _, H, _} -> H;
        _ -> 0
    end.

%% Number of chunks in a chunk tree, cached in every node so the chunk-cap check is O(1).
% -spec ck_count(chunktree()) -> integer().
ck_count(Ck) ->
    case Ck of
        {cknode, _, _, _, _, _, N} -> N;
        _ -> 0
    end.

%% Node over two subtrees with its cached height and chunk count.
% local
% -spec ck_node(chunktree(), integer(), string(), chunktree()) -> chunktree().
ck_node(L, K, V, R) ->
    {cknode, L, K, V, R, al_wrap((1 + imax(ck_height(L), ck_height(R)))), al_wrap((1 + al_wrap((ck_count(L) + ck_count(R)))))}.

%% Node over subtrees whose heights differ by at most 2, rotated back into AVL balance.
% local
% -spec ck_balance(chunktree(), integer(), string(), chunktree()) -> chunktree().
ck_balance(L, K, V, R) ->
    Hl = ck_height(L),
    Hr = ck_height(R),
    case (Hl > al_wrap((Hr + 1))) of
        true -> case L of
            {cknode, Ll, Lk, Lv, Lr, _, _} -> case (ck_height(Ll) >= ck_height(Lr)) of
                true -> ck_node(Ll, Lk, Lv, ck_node(Lr, K, V, R));
                false ->
                    case Lr of
                        {cknode, Ml, Mk, Mv, Mr, _, _} -> ck_node(ck_node(Ll, Lk, Lv, Ml), Mk, Mv, ck_node(Mr, K, V, R));
                        _ -> ck_node(L, K, V, R)
                    end
            end;
            _ -> ck_node(L, K, V, R)
        end;
        false -> case (Hr > al_wrap((Hl + 1))) of
            true -> case R of
                {cknode, Rl, Rk, Rv, Rr, _, _} -> case (ck_height(Rr) >= ck_height(Rl)) of
                    true -> ck_node(ck_node(L, K, V, Rl), Rk, Rv, Rr);
                    false ->
                        case Rl of
                            {cknode, Ml_1, Mk_1, Mv_1, Mr_1, _, _} -> ck_node(ck_node(L, K, V, Ml_1), Mk_1, Mv_1, ck_node(Mr_1, Rk, Rv, Rr));
                            _ -> ck_node(L, K, V, R)
                        end
                end;
                _ -> ck_node(L, K, V, R)
            end;
            false -> ck_node(L, K, V, R)
        end
    end.

%% Insert the chunk v starting at k (replacing a chunk with an equal start).
% local
% -spec ck_put(chunktree(), integer(), string()) -> chunktree().
ck_put(Ck, K, V) ->
    case Ck of
        {cknode, L, K0, V0, R, _, _} -> case (K < K0) of
            true -> ck_balance(ck_put(L, K, V), K0, V0, R);
            false -> case (K > K0) of
                true -> ck_balance(L, K0, V0, ck_put(R, K, V));
                false -> ck_node(L, K, V, R)
            end
        end;
        _ -> ck_node({cktip}, K, V, {cktip})
    end.

%% Lowest chunk as (start . data), or nil when the tree is empty.
% local
% -spec ck_min(chunktree()) -> {integer(), string()} | nil.
ck_min(Ck) ->
    case Ck of
        {cknode, L, K, V, _, _, _} -> case (ck_count(L) =:= 0) of
            true -> al_cons(K, V);
            false -> ck_min(L)
        end;
        _ -> nil
    end.

%% Tree without its lowest chunk.
% local
% -spec ck_drop_min(chunktree()) -> chunktree().
ck_drop_min(Ck) ->
    case Ck of
        {cknode, L, K, V, R, _, _} -> case (ck_count(L) =:= 0) of
            true -> R;
            false -> ck_balance(ck_drop_min(L), K, V, R)
        end;
        _ -> Ck
    end.

%% Chunk with the greatest start at or below x as (start . data), else best.
% local
% -spec ck_floor(chunktree(), integer(), {integer(), string()} | nil) -> {integer(), string()} | nil.
ck_floor(Ck, X, Best) ->
    case Ck of
        {cknode, L, K, V, R, _, _} -> case (K =:= X) of
            true -> al_cons(K, V);
            false -> case (K < X) of
                true -> ck_floor(R, X, al_cons(K, V));
                false -> ck_floor(L, X, Best)
            end
        end;
        _ -> Best
    end.

%% Chunks starting in [lo, hi) as (start . data) in ascending start order, prepended to acc.
% local
% -spec ck_range(chunktree(), integer(), integer(), list({integer(), string()})) -> list({integer(), string()}).
ck_range(Ck, Lo, Hi, Acc) ->
    case Ck of
        {cknode, L, K, V, R, _, _} -> Acc1 = case (al_wrap((K + 1)) < Hi) of
            true -> ck_range(R, Lo, Hi, Acc);
            false -> Acc
        end,
        Acc2 = case ((K >= Lo) andalso (K < Hi)) of
            true -> al_cons(al_cons(K, V), Acc1);
            false -> Acc1
        end,
        case (K > Lo) of
            true -> ck_range(L, Lo, Hi, Acc2);
            false -> Acc2
        end;
        _ -> Acc
    end.

%% Total bytes buffered in a chunk tree.
% -spec ck_bytes(chunktree()) -> integer().
ck_bytes(Ck) ->
    case Ck of
        {cknode, L, _, V, R, _, _} -> al_wrap((al_len(V) + al_wrap((ck_bytes(L) + ck_bytes(R)))));
        _ -> 0
    end.

%% Maximal sub-ranges of d (placed at off, ending at end) that the ascending buffered chunks cs leave
%% uncovered from a onward, prepended to acc.
% local
% -spec gap_pieces(string(), integer(), integer(), integer(), list({integer(), string()}), list({integer(), string()})) -> list({integer(), string()}).
gap_pieces(D, Off, End, A, Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true ->
            case (A < End) of
                true -> al_cons(al_cons(A, al_sub(D, al_wrap((A - Off)), al_wrap((End - Off)))), Acc);
                false -> Acc
            end;
        false ->
            K = al_car(al_car(Cs)),
            Acc1 = case (A < K) of
                true -> al_cons(al_cons(A, al_sub(D, al_wrap((A - Off)), al_wrap((K - Off)))), Acc);
                false -> Acc
            end,
            gap_pieces(D, Off, End, imax(A, al_wrap((K + al_len(al_cdr(al_car(Cs)))))), al_cdr(Cs), Acc1)
    end.

%% Pieces of d at off that no buffered chunk covers yet. Only the chunk starting at or below off and the
%% chunks starting inside the frame can overlap it, so this costs O(log n) plus the overlapped chunks.
% local
% -spec uncovered_pieces(chunktree(), integer(), string()) -> list({integer(), string()}).
uncovered_pieces(Ck, Off, D) ->
    End = al_wrap((Off + al_len(D))),
    P = ck_floor(Ck, Off, nil),
    A = case (P =:= nil orelse P =:= []) of
        true -> Off;
        false -> imax(Off, al_wrap((al_car(P) + al_len(al_cdr(P)))))
    end,
    gap_pieces(D, Off, End, A, ck_range(Ck, al_wrap((Off + 1)), End, nil), nil).

%% Store disjoint pieces in the chunk tree.
% local
% -spec put_pieces(chunktree(), list({integer(), string()})) -> chunktree().
put_pieces(Ck, Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Ck;
        false -> put_pieces(ck_put(Ck, al_car(al_car(Ps)), al_cdr(al_car(Ps))), al_cdr(Ps))
    end.

%% Drop buffered chunks that start below end (newly covered by contiguous data), lowest first, returning
%% (chunks . tail) where tail is the part of the one chunk that may straddle end.
% local
% -spec absorb(chunktree(), integer(), string()) -> {chunktree(), string()}.
absorb(Ck, End, Tail) ->
    M = ck_min(Ck),
    case (M =:= nil orelse M =:= []) of
        true -> al_cons(Ck, Tail);
        false ->
            K = al_car(M),
            X = al_cdr(M),
            case (K >= End) of
                true -> al_cons(Ck, Tail);
                false ->
                    absorb(
                        ck_drop_min(Ck),
                        End,
                        case (al_wrap((K + al_len(X))) > End) of
                            true -> al_sub(X, al_wrap((End - K)), al_len(X));
                            false -> Tail
                        end
                    )
            end
    end.

%% Pull buffered chunks that start exactly at the contiguous offset rxo (chunks are disjoint and above rxo).
% local
% -spec reasm_drain(chunktree(), integer(), list(string())) -> rxins().
reasm_drain(Ck, Rxo, Acc) ->
    M = ck_min(Ck),
    case (M =:= nil orelse M =:= []) of
        true -> make_rxins(Ck, Rxo, lists:reverse(Acc), true);
        false -> case (not (al_car(M) =:= Rxo)) of
            true -> make_rxins(Ck, Rxo, lists:reverse(Acc), true);
            false -> reasm_drain(ck_drop_min(Ck), al_wrap((Rxo + al_len(al_cdr(M)))), al_cons(al_cdr(M), Acc))
        end
    end.

%% Insert data at off into a reassembly buffer whose contiguous prefix ends at rxo. Overlaps are
%% trimmed on insert so buffered bytes never exceed the receive window, and at most cap chunks are
%% held (ok nil when an insert would exceed it or off + len(d) would wrap past 2^60-1); empty data
%% is a no-op so it never replaces a buffered chunk or spends the chunk cap. The ordered chunk tree
%% keeps every frame, duplicates included, at O(log n) plus the chunks it overlaps, never a pass
%% over every buffered chunk.
% -spec reasm_insert(chunktree(), integer(), integer(), string(), integer()) -> rxins().
reasm_insert(Chunks, Rxo, Off, D, Cap) ->
    Dlen = al_len(D),
    case ((Off < 0) orelse (Off > al_wrap((vlq_ceiling() - Dlen)))) of
        true -> make_rxins(Chunks, Rxo, nil, nil);
        false ->
            End = al_wrap((Off + Dlen)),
            case ((Dlen =:= 0) orelse (End =< Rxo)) of
                true -> make_rxins(Chunks, Rxo, nil, true);
                false -> case (Off =< Rxo) of
                    true -> Head = al_sub(D, al_wrap((Rxo - Off)), Dlen),
                    Ab = absorb(Chunks, End, ""),
                    First = case (al_len(al_cdr(Ab)) =:= 0) of
                        true -> [Head];
                        false -> [al_cdr(Ab), Head]
                    end,
                    reasm_drain(al_car(Ab), al_wrap((End + al_len(al_cdr(Ab)))), First);
                    false -> Ps = uncovered_pieces(Chunks, Off, D),
                    case (Ps =:= nil orelse Ps =:= []) of
                        true -> make_rxins(Chunks, Rxo, nil, true);
                        false -> case (al_wrap((ck_count(Chunks) + al_len(Ps))) > Cap) of
                            true -> make_rxins(Chunks, Rxo, nil, nil);
                            false -> make_rxins(put_pieces(Chunks, Ps), Rxo, nil, true)
                        end
                    end
                end
            end
    end.

%% Total length of byte chunks.
% -spec chunks_len(list(string()), integer()) -> integer().
chunks_len(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> chunks_len(al_cdr(Xs), al_wrap((Acc + al_len(al_car(Xs)))))
    end.

%% Prepend xs onto acc in reverse (pushes in-order chunks onto a reversed queue).
% -spec rev_onto(list(string()), list(string())) -> list(string()).
rev_onto(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> rev_onto(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Encode one integer transport parameter.
% -spec tp_int(integer(), integer()) -> string().
tp_int(Id, V) ->
    E = vlq(V),
    (vlq(Id) ++ vlq(al_len(E)) ++ E).

%% Encode one byte-string transport parameter.
% -spec tp_bytes(integer(), string()) -> string().
tp_bytes(Id, B) ->
    (vlq(Id) ++ vlq(al_len(B)) ++ B).

%% Decode transport parameters into id -> raw value, rejecting duplicates and truncation.
% -spec decode_tp(string(), integer(), #{integer() => string()}) -> #{integer() => string()} | nil.
decode_tp(S, Off, Acc) ->
    case (Off >= al_len(S)) of
        true -> Acc;
        false -> case (not al_truthy(vlq_ok(S, Off, al_len(S)))) of
            true -> nil;
            false -> Id = vlq_at(S, Off),
            Rs = dec_lenbytes(S, al_wrap((Off + vlq_size_at(S, Off))), al_len(S)),
            case ((Rs =:= nil orelse Rs =:= []) orelse maps:is_key(Id, Acc)) of
                true -> nil;
                false -> decode_tp(S, al_cdr(Rs), al_put(Acc, Id, al_car(Rs)))
            end
        end
    end.

%% Integer transport parameter id, dflt when absent, or -1 when malformed.
% local
% -spec tp_get(#{integer() => string()}, integer(), integer()) -> integer().
tp_get(M, Id, Dflt) ->
    case (not maps:is_key(Id, M)) of
        true -> Dflt;
        false ->
            Raw = maps:get(Id, M, nil),
            R = vlq_decode(Raw, 0),
            case ((not (R =:= nil orelse R =:= [])) andalso (al_cdr(R) =:= al_len(Raw))) of
                true -> al_car(R);
                false -> -1
            end
    end.

%% Stream-count transport parameter (initial_max_streams_bidi/uni) clamped to max-stream-count, dflt when
%% absent, or -1 when malformed or above the RFC 9000 Section 18.2 maximum 2^60.
% local
% -spec tp_stream_count(#{integer() => string()}, integer(), integer()) -> integer().
tp_stream_count(M, Id, Dflt) ->
    case (not maps:is_key(Id, M)) of
        true -> Dflt;
        false ->
            Raw = maps:get(Id, M, nil),
            R = stream_count_at(Raw, 0, al_len(Raw)),
            case ((not (R =:= nil orelse R =:= [])) andalso (al_cdr(R) =:= al_len(Raw))) of
                true -> imin(al_car(R), max_stream_count());
                false -> -1
            end
    end.

%% Authenticate the peer's transport parameters (RFC 9000 Sections 7.3, 18.2) and fold its limits into fl,
%% or nil on any violation: a client must not send server-only parameters (0x00, 0x02, 0x0d, 0x10),
%% 0x02 (stateless_reset_token) must be 16 bytes, 0x0d (preferred_address) must be 41 + cid_len (cid_len <= 20),
%% and without Retry neither side sends 0x10.
% -spec peer_tp_flow(#{integer() => string()}, qflow(), boolean(), string(), string()) -> qflow() | nil.
peer_tp_flow(M, Fl, Client, Dcid, Odcid) ->
    Idle = tp_get(M, 1, 0),
    Udp = tp_get(M, 3, 65527),
    Md = tp_get(M, 4, 0),
    Bl = tp_get(M, 5, 0),
    Br = tp_get(M, 6, 0),
    Uni = tp_get(M, 7, 0),
    Mb = tp_stream_count(M, 8, 0),
    Mu = tp_stream_count(M, 9, 0),
    Ade = tp_get(M, 10, 3),
    Mad = tp_get(M, 11, 25),
    Acl = tp_get(M, 14, 2),
    MigBad = (maps:is_key(12, M) andalso (not (al_len(maps:get(12, M, nil)) =:= 0))),
    SrtBad = (maps:is_key(2, M) andalso (not (al_len(maps:get(2, M, nil)) =:= 16))),
    PaBad = case maps:is_key(13, M) of
        true ->
            begin
                Pa = maps:get(13, M, nil),
                case (al_len(Pa) < 41) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        begin
                            Cl = al_at(Pa, 24),
                            ((Cl > 20) orelse (not (al_len(Pa) =:= al_wrap((41 + Cl)))))
                        end
                end
            end;
        false -> nil
    end,
    CidOk = (maps:is_key(15, M) andalso (maps:get(15, M, nil) =:= Dcid)),
    OdcidOk = ((not al_truthy(Client)) orelse (maps:is_key(0, M) andalso (maps:get(0, M, nil) =:= Odcid))),
    RoleOk = case al_truthy(Client) of
        true -> (not maps:is_key(16, M));
        false -> (not (maps:is_key(0, M) orelse maps:is_key(2, M) orelse maps:is_key(13, M) orelse maps:is_key(16, M)))
    end,
    Bad = case MigBad of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            case SrtBad of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case PaBad of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            ((Idle < 0) orelse
                                (Udp < 1200) orelse
                                (Md < 0) orelse
                                (Bl < 0) orelse
                                (Br < 0) orelse
                                (Uni < 0) orelse
                                (Mb < 0) orelse
                                (Mu < 0) orelse
                                (Ade < 0) orelse
                                (Ade > 20) orelse
                                (Mad < 0) orelse
                                (Mad >= 16384) orelse
                                (Acl < 2))
                    end
            end
    end,
    case (al_truthy(Bad) orelse
        (not al_truthy(CidOk)) orelse
        (not al_truthy(OdcidOk)) orelse
        (not al_truthy(RoleOk))) of
        true -> nil;
        false ->
            qflow_with_peer_max_udp(
                qflow_with_peer_no_mig(
                    qflow_with_peer_acl(
                        qflow_with_peer_max_uni(
                            qflow_with_peer_max_bidi(
                                qflow_with_peer_sd_uni(
                                    qflow_with_peer_sd_br(qflow_with_peer_sd_bl(qflow_with_peer_max_data(Fl, Md), Bl), Br),
                                    Uni
                                ),
                                Mb
                            ),
                            Mu
                        ),
                        Acl
                    ),
                    maps:is_key(12, M)
                ),
                imin(1452, Udp)
            )
    end.

%% Frame one handshake message as type, 24-bit length and body.
% -spec hs_wrap(integer(), string()) -> string().
hs_wrap(Mt, Body) ->
    (b1(Mt) ++ be24(al_len(Body)) ++ Body).

%% TLS 1.3 handshake secrets (hs-secret c-hs s-hs) from the (EC)DHE secret and hello transcript hash; a 48-byte
%% hash selects the TLS_AES_256_GCM_SHA384 schedule (HKDF-SHA384, 48-byte secrets), any other SHA-256.
% -spec hs_secrets(string(), string()) -> list(string()).
hs_secrets(Shared, Th) ->
    Hl = case (al_len(Th) =:= 48) of
        true -> 48;
        false -> 32
    end,
    Z = zeros(Hl),
    Early = acr_tls_crypto:hkdf_extract_h(Hl, Z, Z),
    Hs = acr_tls_crypto:hkdf_extract_h(Hl, acr_tls_crypto:derive_secret_h(Hl, Early, "derived", ""), Shared),
    [
        Hs,
        acr_tls_crypto:hkdf_expand_label_h(Hl, Hs, "c hs traffic", Th, Hl),
        acr_tls_crypto:hkdf_expand_label_h(Hl, Hs, "s hs traffic", Th, Hl)
    ].

%% TLS 1.3 application secrets (c-ap . s-ap) from the handshake secret and full transcript hash (SHA-384 when the
%% hash is 48 bytes).
% -spec ap_secrets(string(), string()) -> {string(), string()}.
ap_secrets(Hs, Th) ->
    Hl = case (al_len(Th) =:= 48) of
        true -> 48;
        false -> 32
    end,
    Master = acr_tls_crypto:hkdf_extract_h(Hl, acr_tls_crypto:derive_secret_h(Hl, Hs, "derived", ""), zeros(Hl)),
    al_cons(acr_tls_crypto:hkdf_expand_label_h(Hl, Master, "c ap traffic", Th, Hl), acr_tls_crypto:hkdf_expand_label_h(Hl, Master, "s ap traffic", Th, Hl)).

%% Finished verify_data: HMAC of the transcript hash under the finished key of base (HMAC-SHA384 for a 48-byte
%% SHA-384 traffic secret, else HMAC-SHA256).
% -spec finished_mac(string(), string()) -> string().
finished_mac(Base, Th) ->
    acr_tls_crypto:tls13_finished_verify(Base, Th).

%% TLS 1.3 CertificateVerify signed content for the server.
% -spec cv_content(string()) -> string().
cv_content(Th) ->
    (rep_loop(64, " ", nil) ++ "TLS 1.3, server CertificateVerify" ++ b1(0) ++ Th).

%% Encode ALPN as a one-byte length prefix and the protocol name.
% -spec alpn_bytes(string()) -> string().
alpn_bytes(Alpn) ->
    (b1(al_len(Alpn)) ++ Alpn).

%% Height of a sent-packet tree (0 when empty).
% local
% -spec sn_height(senttree(F)) -> integer().
sn_height(St) ->
    case St of
        {snnode, _, _, _, H, _, _} -> H;
        _ -> 0
    end.

%% Number of in-flight packets in a sent-packet tree, cached in every node.
% -spec sn_count(senttree(F)) -> integer().
sn_count(St) ->
    case St of
        {snnode, _, _, _, _, N, _} -> N;
        _ -> 0
    end.

%% Latest send time in a sent-packet tree, cached in every node; never below -1, the empty tree's value.
% -spec sn_tmax(senttree(F)) -> integer().
sn_tmax(St) ->
    case St of
        {snnode, _, _, _, _, _, Tm} -> Tm;
        _ -> -1
    end.

%% Node over two subtrees with its cached height, packet count and latest send time (at least -1). Reads
%% each child's cached fields with one match instead of six accessor calls: this is the SentTree hot path.
% local
% -spec sn_node(senttree(F), qsent(F), senttree(F)) -> senttree(F).
sn_node(L, P, R) ->
    Tp = qsent_time(P),
    case L of
        {snnode, _, _, _, Hl, Nl, Tl} -> T1 = case (Tp > Tl) of
            true -> Tp;
            false -> Tl
        end,
        case R of
            {snnode, _, _, _, Hr, Nr, Tr} -> {snnode, L, P, R, al_wrap((1 + case (Hl > Hr) of
    true -> Hl;
    false -> Hr
end)), al_wrap((1 + al_wrap((Nl + Nr)))), case (T1 > Tr) of
    true -> T1;
    false -> Tr
end};
            _ -> {snnode, L, P, R, al_wrap((1 + Hl)), al_wrap((1 + Nl)), T1}
        end;
        _ -> case R of
            {snnode, _, _, _, Hr_1, Nr_1, Tr_1} -> {snnode, L, P, R, al_wrap((1 + Hr_1)), al_wrap((1 + Nr_1)), case (Tp > Tr_1) of
    true -> Tp;
    false -> Tr_1
end};
            _ -> {snnode, L, P, R, 1, 1, case (Tp > -1) of
    true -> Tp;
    false -> -1
end}
        end
    end.

%% Node over subtrees whose heights differ by at most 2, rotated back into AVL balance.
% local
% -spec sn_balance(senttree(F), qsent(F), senttree(F)) -> senttree(F).
sn_balance(L, P, R) ->
    Hl = case L of
        {snnode, _, _, _, H, _, _} -> H;
        _ -> 0
    end,
    Hr = case R of
        {snnode, _, _, _, H_1, _, _} -> H_1;
        _ -> 0
    end,
    case (Hl > al_wrap((Hr + 1))) of
        true -> case L of
            {snnode, Ll, Lp, Lr, _, _, _} -> case (sn_height(Ll) >= sn_height(Lr)) of
                true -> sn_node(Ll, Lp, sn_node(Lr, P, R));
                false ->
                    case Lr of
                        {snnode, Ml, Mp, Mr, _, _, _} -> sn_node(sn_node(Ll, Lp, Ml), Mp, sn_node(Mr, P, R));
                        _ -> sn_node(L, P, R)
                    end
            end;
            _ -> sn_node(L, P, R)
        end;
        false -> case (Hr > al_wrap((Hl + 1))) of
            true -> case R of
                {snnode, Rl, Rp, Rr, _, _, _} -> case (sn_height(Rr) >= sn_height(Rl)) of
                    true -> sn_node(sn_node(L, P, Rl), Rp, Rr);
                    false ->
                        case Rl of
                            {snnode, Ml_1, Mp_1, Mr_1, _, _, _} -> sn_node(sn_node(L, P, Ml_1), Mp_1, sn_node(Mr_1, Rp, Rr));
                            _ -> sn_node(L, P, R)
                        end
                end;
                _ -> sn_node(L, P, R)
            end;
            false -> sn_node(L, P, R)
        end
    end.

%% Insert packet p (replacing an entry with the same packet number).
% -spec sn_put(senttree(F), qsent(F)) -> senttree(F).
sn_put(St, P) ->
    case St of
        {snnode, L, Q, R, _, _, _} -> case (qsent_pn(P) < qsent_pn(Q)) of
            true -> sn_balance(sn_put(L, P), Q, R);
            false -> case (qsent_pn(P) > qsent_pn(Q)) of
                true -> sn_balance(L, Q, sn_put(R, P));
                false -> sn_node(L, P, R)
            end
        end;
        _ -> sn_node({sntip}, P, {sntip})
    end.

%% In-flight packet pn, or nil.
% -spec sn_get(senttree(F), integer()) -> qsent(F) | nil.
sn_get(St, Pn) ->
    case St of
        {snnode, L, Q, R, _, _, _} -> case (Pn < qsent_pn(Q)) of
            true -> sn_get(L, Pn);
            false -> case (Pn > qsent_pn(Q)) of
                true -> sn_get(R, Pn);
                false -> Q
            end
        end;
        _ -> nil
    end.

%% Oldest (lowest numbered) in-flight packet, or nil when the tree is empty.
% -spec sn_min(senttree(F)) -> qsent(F) | nil.
sn_min(St) ->
    case St of
        {snnode, L, Q, _, _, _, _} -> case (sn_count(L) =:= 0) of
            true -> Q;
            false -> sn_min(L)
        end;
        _ -> nil
    end.

%% Tree without its lowest numbered packet.
% -spec sn_drop_min(senttree(F)) -> senttree(F).
sn_drop_min(St) ->
    case St of
        {snnode, L, Q, R, _, _, _} -> case (sn_count(L) =:= 0) of
            true -> R;
            false -> sn_balance(sn_drop_min(L), Q, R)
        end;
        _ -> St
    end.

%% Tree without packet pn (unchanged when pn is not in flight).
% -spec sn_del(senttree(F), integer()) -> senttree(F).
sn_del(St, Pn) ->
    case St of
        {snnode, L, Q, R, _, _, _} -> case (Pn < qsent_pn(Q)) of
            true -> sn_balance(sn_del(L, Pn), Q, R);
            false -> case (Pn > qsent_pn(Q)) of
                true -> sn_balance(L, Q, sn_del(R, Pn));
                false -> M = sn_min(R),
                case (M =:= nil orelse M =:= []) of
                    true -> L;
                    false -> sn_balance(L, M, sn_drop_min(R))
                end
            end
        end;
        _ -> St
    end.

%% Join l, p and r, where every packet of l is numbered below p and every packet of r above it, into one
%% AVL tree in O(|height l - height r|) by descending the taller side's inner spine.
% local
% -spec sn_join3(senttree(F), qsent(F), senttree(F)) -> senttree(F).
sn_join3(L, P, R) ->
    Hl = sn_height(L),
    Hr = sn_height(R),
    case (Hl > al_wrap((Hr + 1))) of
        true -> case L of
            {snnode, Ll, Lp, Lr, _, _, _} -> sn_balance(Ll, Lp, sn_join3(Lr, P, R));
            _ -> sn_node(L, P, R)
        end;
        false -> case (Hr > al_wrap((Hl + 1))) of
            true -> case R of
                {snnode, Rl, Rp, Rr, _, _, _} -> sn_balance(sn_join3(L, P, Rl), Rp, Rr);
                _ -> sn_node(L, P, R)
            end;
            false -> sn_node(L, P, R)
        end
    end.

%% Join two trees where every packet of l is numbered below every packet of r (r itself when l is empty, so the
%% right boundary of a cut stays O(log n)).
% local
% -spec sn_join2(senttree(F), senttree(F)) -> senttree(F).
sn_join2(L, R) ->
    case L of
        {snnode, _, _, _, _, _, _} -> M = sn_min(R),
        case (M =:= nil orelse M =:= []) of
            true -> L;
            false -> sn_join3(L, M, sn_drop_min(R))
        end;
        _ -> R
    end.

%% Tree without packets numbered in [lo, hi], where every packet of st is numbered in [a, b]: a subtree inside the
%% range drops whole, so a range costs O(log n) rebuilds however many packets it removes (st itself when none).
% local
% -spec sn_cut(senttree(F), integer(), integer(), integer(), integer()) -> senttree(F).
sn_cut(St, Lo, Hi, A, B) ->
    case St of
        {snnode, L, Q, R, _, _, _} -> K = qsent_pn(Q),
        Lb = case (K > A) of
            true -> al_wrap((K - 1));
            false -> K
        end,
        Rb = case (K < B) of
            true -> al_wrap((K + 1));
            false -> K
        end,
        case ((A >= Lo) andalso (B =< Hi)) of
            true -> {sntip};
            false -> case (K < Lo) of
                true -> R2 = sn_cut(R, Lo, Hi, Rb, B),
                case (R2 =:= R) of
                    true -> St;
                    false -> sn_join3(L, Q, R2)
                end;
                false -> case (K > Hi) of
                    true -> L2 = sn_cut(L, Lo, Hi, A, Lb),
                    case (L2 =:= L) of
                        true -> St;
                        false -> sn_join3(L2, Q, R)
                    end;
                    false -> sn_join2(sn_cut(L, Lo, Hi, A, Lb), sn_cut(R, Lo, Hi, Rb, B))
                end
            end
        end;
        _ -> St
    end.

%% Tree without every packet that any (hi . lo) range of rs acknowledges: exactly the packets acked-packets
%% returns for rs, removed one range at a time instead of one O(log n) delete per acknowledged packet.
% -spec sn_del_acked(senttree(F), list({integer(), integer()})) -> senttree(F).
sn_del_acked(St, Rs) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> St;
        false ->
            sn_del_acked(
                sn_cut(St, al_cdr(al_car(Rs)), al_car(al_car(Rs)), -1152921504606846976, 1152921504606846975),
                al_cdr(Rs)
            )
    end.

%% Packets numbered in [lo, hi] in descending packet number order, prepended to acc: O(log n) plus the
%% packets returned.
% -spec sn_range_desc(senttree(F), integer(), integer(), list(qsent(F))) -> list(qsent(F)).
sn_range_desc(St, Lo, Hi, Acc) ->
    case St of
        {snnode, L, Q, R, _, _, _} -> K = qsent_pn(Q),
        Acc1 = case (K > Lo) of
            true -> sn_range_desc(L, Lo, Hi, Acc);
            false -> Acc
        end,
        Acc2 = case ((K >= Lo) andalso (K =< Hi)) of
            true -> al_cons(Q, Acc1);
            false -> Acc1
        end,
        case (K < Hi) of
            true -> sn_range_desc(R, Lo, Hi, Acc2);
            false -> Acc2
        end;
        _ -> Acc
    end.

%% Every in-flight packet in descending packet number order, prepended to acc.
% -spec sn_all(senttree(F), list(qsent(F))) -> list(qsent(F)).
sn_all(St, Acc) ->
    case St of
        {snnode, L, Q, R, _, _, _} -> sn_all(R, al_cons(Q, sn_all(L, Acc)));
        _ -> Acc
    end.

%% Time-threshold loss delay: 9/8 of the larger RTT estimate without 61-bit multiply or add wrap, at least 1 ms.
% -spec loss_delay(qcong()) -> integer().
loss_delay(Cc) ->
    R = imax(0, imax(qcong_srtt(Cc), qcong_latest(Cc))),
    imax(1000000, fx_sat_add(R, al_wrap(al_div(R, 8)))).

%% Probe timeout period for space i, before exponential backoff (saturating 61-bit ns math).
% -spec pto_period(qcong(), integer()) -> integer().
pto_period(Cc, I) ->
    fx_sat_add(
        imax(0, qcong_srtt(Cc)),
        fx_sat_add(
            imax(fx_sat_mul_pos(4, imax(0, qcong_rttvar(Cc))), 1000000),
            case (I =:= 2) of
                true -> 5000000;
                false -> 0
            end
        )
    ).

%% Fold an RTT sample into the smoothed estimates (RFC 9002 Section 5.3) without 61-bit multiply wrap.
% -spec rtt_update(qcong(), integer()) -> qcong().
rtt_update(Cc, Sample) ->
    S = imax(Sample, 1000),
    case (qcong_latest(Cc) =:= 0) of
        true -> qcong_with_latest(qcong_with_rttvar(qcong_with_srtt(Cc, S), al_wrap(al_div(S, 2))), S);
        false ->
            Srtt = qcong_srtt(Cc),
            Rv = qcong_rttvar(Cc),
            Diff = case (Srtt >= S) of
                true -> al_wrap((Srtt - S));
                false -> al_wrap((S - Srtt))
            end,
            Rv34 = al_wrap((al_wrap((al_wrap(al_div(Rv, 4)) * 3)) + al_wrap(al_div(al_wrap(((Rv band 3) * 3)), 4)))),
            Var = al_wrap((Rv34 + al_wrap(al_div(Diff, 4)))),
            Sr78 = al_wrap((al_wrap((al_wrap(al_div(Srtt, 8)) * 7)) + al_wrap(al_div(al_wrap(((Srtt band 7) * 7)), 8)))),
            qcong_with_latest(
                qcong_with_rttvar(qcong_with_srtt(Cc, al_wrap((Sr78 + al_wrap(al_div(S, 8))))), Var),
                S
            )
    end.

%% NewReno growth for one acknowledged packet: slow start below ssthresh, else congestion avoidance.
% -spec cc_on_ack(qcong(), qsent(F)) -> qcong().
cc_on_ack(Cc, P) ->
    Sz = imax(0, qsent_size(P)),
    Cw = imax(1, qcong_cwnd(Cc)),
    Bif = qcong_with_bif(Cc, imax(0, fx_sat_sub(qcong_bif(Cc), Sz))),
    case (qsent_time(P) =< qcong_recovery(Cc)) of
        true -> Bif;
        false -> case (qcong_cwnd(Cc) < qcong_ssthresh(Cc)) of
            true -> qcong_with_cwnd(Bif, fx_sat_add(Cw, Sz));
            false -> Inc = case (Sz =< al_wrap(al_div(1152921504606846975, 1200))) of
                true -> al_wrap(al_div(al_wrap((1200 * Sz)), Cw));
                false -> fx_sat_mul_pos(1200, al_wrap(al_div(Sz, Cw)))
            end,
            qcong_with_cwnd(Bif, fx_sat_add(Cw, imax(1, Inc)))
        end
    end.

%% NewReno congestion event: halve the window once per recovery period.
% -spec cc_on_loss(qcong(), integer(), integer()) -> qcong().
cc_on_loss(Cc, SentTime, Now) ->
    case (SentTime =< qcong_recovery(Cc)) of
        true -> Cc;
        false ->
            Half = imax(2400, al_wrap(al_div(qcong_cwnd(Cc), 2))),
            qcong_with_cwnd(qcong_with_ssthresh(qcong_with_recovery(Cc, Now), Half), Half)
    end.

%% True when every range of rs is non-empty and lies strictly below the range before it, as in every
%% decoded ACK frame, so no packet number falls in two ranges.
% local
% -spec ranges_descending(list({integer(), integer()})) -> boolean().
ranges_descending(Rs) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> true;
        false -> ranges_desc_loop(al_cdr(Rs), al_car(Rs))
    end.

%% ranges-descending step: prev is the range before rs.
% local
% -spec ranges_desc_loop(list({integer(), integer()}), {integer(), integer()}) -> boolean().
ranges_desc_loop(Rs, Prev) ->
    case (al_cdr(Prev) > al_car(Prev)) of
        true -> nil;
        false -> case (Rs =:= nil orelse Rs =:= []) of
            true -> true;
            false -> case (al_car(al_car(Rs)) >= al_cdr(Prev)) of
                true -> nil;
                false -> ranges_desc_loop(al_cdr(Rs), al_car(Rs))
            end
        end
    end.

%% In-flight packets of ps (ascending) inside any range of rs, prepended to acc (so in descending order).
% local
% -spec acked_scan(list(qsent(F)), list({integer(), integer()}), list(qsent(F))) -> list(qsent(F)).
acked_scan(Ps, Rs, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            acked_scan(
                al_cdr(Ps),
                Rs,
                case al_truthy(in_ranges(Rs, qsent_pn(al_car(Ps)))) of
                    true -> al_cons(al_car(Ps), Acc);
                    false -> Acc
                end
            )
    end.

%% In-flight packets of the ascending disjoint ranges rs, each range prepended to acc in descending order.
% local
% -spec acked_ranges_loop(senttree(F), list({integer(), integer()}), list(qsent(F))) -> list(qsent(F)).
acked_ranges_loop(Sent, Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            acked_ranges_loop(
                Sent,
                al_cdr(Rs),
                sn_range_desc(Sent, al_cdr(al_car(Rs)), al_car(al_car(Rs)), Acc)
            )
    end.

%% In-flight packets the ACK ranges cover, in descending packet number order. Decoded ranges are disjoint
%% and descending, so each costs one O(log n) range query plus the packets it acknowledges, never a pass
%% over every packet in flight; any other range list (built only by local callers) is scanned in full.
% -spec acked_packets(senttree(F), list({integer(), integer()})) -> list(qsent(F)).
acked_packets(Sent, Rs) ->
    case al_truthy(ranges_descending(Rs)) of
        true -> acked_ranges_loop(Sent, lists:reverse(Rs), nil);
        false -> acked_scan(lists:reverse(sn_all(Sent, nil)), Rs, nil)
    end.

%% Packets of ps (in flight, numbered below la, descending) that cross the packet or time threshold, in
%% the same order.
% -spec lost_packets(list(qsent(F)), integer(), integer(), list(qsent(F))) -> list(qsent(F)).
lost_packets(Ps, La, Cutoff, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            lost_packets(
                al_cdr(Ps),
                La,
                Cutoff,
                case ((al_wrap((La - qsent_pn(P))) >= 3) orelse (qsent_time(P) =< Cutoff)) of
                    true -> al_cons(P, Acc);
                    false -> Acc
                end
            )
    end.

%% Earliest non-negative deadline of ps (send time plus delay, saturating), else best.
% -spec loss_deadline_loop(list(qsent(F)), integer(), integer()) -> integer().
loss_deadline_loop(Ps, Delay, Best) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Best;
        false ->
            Dl = fx_sat_add(qsent_time(al_car(Ps)), imax(0, Delay)),
            loss_deadline_loop(
                al_cdr(Ps),
                Delay,
                case ((Dl >= 0) andalso ((Best < 0) orelse (Dl < Best))) of
                    true -> Dl;
                    false -> Best
                end
            )
    end.

%% Minimum of two deadlines where -1 means none.
% -spec dl_min(integer(), integer()) -> integer().
dl_min(A, B) ->
    case (A < 0) of
        true -> B;
        false -> case (B < 0) of
            true -> A;
            false -> case (A < B) of
                true -> A;
                false -> B
            end
        end
    end.

%% True for unidirectional stream ids.
% -spec uni_sid(integer()) -> boolean().
uni_sid(Sid) ->
    ((Sid band 2) =:= 2).

%% True when a stream has bytes or a FIN waiting to be sent.
% -spec stream_sendable(qstream()) -> boolean().
stream_sendable(St) ->
    case (not al_truthy(qstream_tx_reset(St))) of
        true ->
            case (qstream_tx_unsent(St) > 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(qstream_tx_fin(St)) of
                        true ->
                            (not al_truthy(qstream_tx_fin_sent(St)));
                        false -> nil
                    end
            end;
        false -> nil
    end.

%% True once every queued byte and the FIN have been sent (RFC 9000 Section 3.1 "Data Sent" or later).
% -spec stream_tx_done(qstream()) -> boolean().
stream_tx_done(St) ->
    case al_truthy(qstream_tx_fin_sent(St)) of
        true ->
            (qstream_tx_unsent(St) =:= 0);
        false -> nil
    end.

%% Remove sid from a pending accept queue, so a collected stream never stays queued and the queue
%% stays bounded by the live stream map (itself bounded by MAX_STREAMS).
% -spec drop_sid(list(integer()), integer(), list(integer())) -> list(integer()).
drop_sid(Xs, Sid, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= Sid) of
            true -> drop_sid(al_cdr(Xs), Sid, Acc);
            false -> drop_sid(al_cdr(Xs), Sid, al_cons(al_car(Xs), Acc))
        end
    end.

%% Most PATH_RESPONSE frames queued at once; further PATH_CHALLENGEs are dropped until one is sent.
% -spec max_path_resps() -> integer().
max_path_resps() ->
    8.

%% Sum of the packet numbers of ps.
% -spec pn_sum(list(qsent(F)), integer()) -> integer().
pn_sum(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> pn_sum(al_cdr(Ps), al_wrap((Acc + qsent_pn(al_car(Ps)))))
    end.

%% Largest protected packet the send path builds (padded Initial with a 20-byte DCID), used to keep
%% the anti-amplification check conservative.
% -spec max_pkt() -> integer().
max_pkt() ->
    1300.

%% Absolute deadline tmo milliseconds after now (saturates at 2^60 - 1 instead of wrapping).
% -spec deadline_after(integer(), integer()) -> integer().
deadline_after(Now, Tmo) ->
    fx_sat_add(Now, fx_sat_mul_pos(imax(0, Tmo), 1000000)).

%% Most concurrently live server connections per listener.
% -spec max_server_conns() -> integer().
max_server_conns() ->
    512.

%% Destination connection ID of a datagram's first packet, or "".
% -spec dgram_dcid(string()) -> string().
dgram_dcid(D) ->
    case (al_len(D) < 9) of
        true -> "";
        false -> case ((al_at(D, 0) band 128) =:= 0) of
            true -> al_sub(D, 1, 9);
            false -> case (al_wrap((6 + al_at(D, 5))) > al_len(D)) of
                true -> "";
                false -> al_sub(D, 6, al_wrap((6 + al_at(D, 5))))
            end
        end
    end.

%% Unique tag for correlating one call with its reply.
% !caps: !io
% -spec call_tag() -> integer().
call_tag() ->
    sys_time_ns().

%% Minimal encoded size of v in bytes (1, 2, 4 or 8).
% -spec vlq_len(integer()) -> integer().
vlq_len(V) ->
    case (V < 64) of
        true -> 1;
        false -> case (V < 16384) of
            true -> 2;
            false -> case (V < 1073741824) of
                true -> 4;
                false -> 8
            end
        end
    end.

%% Decode a minimally encoded varint at off as (value . next-offset), or nil.
% -spec vlq_decode_min(string(), integer()) -> {integer(), integer()} | nil.
vlq_decode_min(S, Off) ->
    case (al_truthy(vlq_ok(S, Off, al_len(S))) andalso (vlq_size_at(S, Off) =:= vlq_len(vlq_at(S, Off)))) of
        true -> al_cons(vlq_at(S, Off), al_wrap((Off + vlq_size_at(S, Off))));
        false -> nil
    end.

%% Bytes needed to encode pn so the peer can recover it given our largest acknowledged packet.
% -spec pn_encode_len(integer(), integer()) -> integer().
pn_encode_len(Pn, LargestAcked) ->
    Num = case (LargestAcked < 0) of
        true -> fx_sat_add(imax(0, Pn), 1);
        false -> imax(0, fx_sat_sub(Pn, LargestAcked))
    end,
    case (Num < 128) of
        true -> 1;
        false -> case (Num < 32768) of
            true -> 2;
            false -> case (Num < 8388608) of
                true -> 3;
                false -> 4
            end
        end
    end.

%% Recover a full packet number from its truncated nbits encoding (RFC 9000 Appendix A.3).
% -spec pn_decode(integer(), integer(), integer()) -> integer().
pn_decode(Largest, Truncated, Nbits) ->
    Expected = case (Largest < 0) of
        true -> 0;
        false -> case (Largest >= vlq_ceiling()) of
            true -> vlq_ceiling();
            false -> al_wrap((Largest + 1))
        end
    end,
    Win = al_wrap((1 bsl (imax(1, imin(32, Nbits)) band 63))),
    Hwin = (Win bsr 1),
    Mask = al_wrap((Win - 1)),
    Cand = (al_wrap((Expected - (Expected band Mask))) bor (Truncated band Mask)),
    case ((Cand =< al_wrap((Expected - Hwin))) andalso (Cand < al_wrap((vlq_ceiling() - Win)))) of
        true -> al_wrap((Cand + Win));
        false -> case ((al_wrap((Cand - Hwin)) > Expected) andalso (Cand >= Win)) of
            true -> al_wrap((Cand - Win));
            false -> Cand
        end
    end.

%% Record pn in the received ranges (keeping the 32 most recent) and raise the replay floor past evicted ranges.
% -spec pn_window_add(list({integer(), integer()}), integer(), integer()) -> {list({integer(), integer()}), integer()}.
pn_window_add(Rs, Floor, Pn) ->
    All = ranges_add_loop(Rs, Pn, nil),
    Gone = drop_ranges(All, 32),
    al_cons(take_ranges(All, 32, nil), case (Gone =:= nil orelse Gone =:= []) of
    true -> Floor;
    false -> imax(Floor, al_wrap((al_car(al_car(Gone)) + 1)))
end).

%% True when pn was already received or lies below the replay floor.
% -spec pn_window_dup(list({integer(), integer()}), integer(), integer()) -> boolean().
pn_window_dup(Rs, Floor, Pn) ->
    case (Pn < Floor) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ranges_has(Rs, Pn)
    end.

make_hdrraw(Long, Ptype, Dcid, Scid, Token, Pnoff, End) -> #hdrraw{long = Long, ptype = Ptype, dcid = Dcid, scid = Scid, token = Token, pnoff = Pnoff, end_ = End}.
hdrraw_p(X) -> is_record(X, hdrraw).
hdrraw_long(#hdrraw{long = Val}) -> Val.
hdrraw_with_long(Rec, Val) -> Rec#hdrraw{long = Val}.
hdrraw_ptype(#hdrraw{ptype = Val}) -> Val.
hdrraw_with_ptype(Rec, Val) -> Rec#hdrraw{ptype = Val}.
hdrraw_dcid(#hdrraw{dcid = Val}) -> Val.
hdrraw_with_dcid(Rec, Val) -> Rec#hdrraw{dcid = Val}.
hdrraw_scid(#hdrraw{scid = Val}) -> Val.
hdrraw_with_scid(Rec, Val) -> Rec#hdrraw{scid = Val}.
hdrraw_token(#hdrraw{token = Val}) -> Val.
hdrraw_with_token(Rec, Val) -> Rec#hdrraw{token = Val}.
hdrraw_pnoff(#hdrraw{pnoff = Val}) -> Val.
hdrraw_with_pnoff(Rec, Val) -> Rec#hdrraw{pnoff = Val}.
hdrraw_end(#hdrraw{end_ = Val}) -> Val.
hdrraw_with_end(Rec, Val) -> Rec#hdrraw{end_ = Val}.

%% Parse the invariant and version 1 header fields of the first packet in s.
% -spec parse_hdr_raw(string(), integer()) -> hdrraw() | nil.
parse_hdr_raw(S, ShortDcidLen) ->
    N = al_len(S),
    case (N < 1) of
        true -> nil;
        false -> case ((al_at(S, 0) band 64) =:= 0) of
            true -> nil;
            false -> case ((al_at(S, 0) band 128) =:= 0) of
                true -> case ((ShortDcidLen < 0) orelse (ShortDcidLen > 20) orelse (N < al_wrap((1 + ShortDcidLen)))) of
                    true -> nil;
                    false ->
                        make_hdrraw(
                            nil,
                            3,
                            al_sub(S, 1, al_wrap((1 + ShortDcidLen))),
                            "",
                            "",
                            al_wrap((1 + ShortDcidLen)),
                            N
                        )
                end;
                false -> case ((N < 7) orelse (not (rd32(S, 1) =:= 1))) of
                    true -> nil;
                    false -> Ptype = ((al_at(S, 0) bsr 4) band 3),
                    Dl = al_at(S, 5),
                    P1 = al_wrap((6 + Dl)),
                    case ((Dl > 20) orelse (P1 >= N) orelse (Ptype =:= 3)) of
                        true -> nil;
                        false ->
                            Sl = al_at(S, P1),
                            P2 = al_wrap((al_wrap((P1 + 1)) + Sl)),
                            case ((Sl > 20) orelse (P2 > N)) of
                                true -> nil;
                                false ->
                                    Tk = case (Ptype =:= 0) of
                                        true -> dec_lenbytes(S, P2, N);
                                        false -> al_cons("", P2)
                                    end,
                                    case ((Tk =:= nil orelse Tk =:= []) orelse (not al_truthy(vlq_ok(S, al_cdr(Tk), N)))) of
                                        true -> nil;
                                        false ->
                                            Plen = vlq_at(S, al_cdr(Tk)),
                                            Pnoff = al_wrap((al_cdr(Tk) + vlq_size_at(S, al_cdr(Tk)))),
                                            case ((Plen < 0) orelse (Plen > al_wrap((N - Pnoff)))) of
                                                true -> nil;
                                                false ->
                                                    make_hdrraw(
                                                        true,
                                                        Ptype,
                                                        al_sub(S, 6, P1),
                                                        al_sub(S, al_wrap((P1 + 1)), P2),
                                                        al_car(Tk),
                                                        Pnoff,
                                                        al_wrap((Pnoff + Plen))
                                                    )
                                            end
                                    end
                            end
                    end
                end
            end
        end
    end.

%% Keys of map m whose value equals target.
% -spec map_keys_for(#{string() => V}, list(string()), V, list(string())) -> list(string()).
map_keys_for(M, Ks, Target, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case (maps:get(al_car(Ks), M, nil) =:= Target) of
            true -> map_keys_for(M, al_cdr(Ks), Target, al_cons(al_car(Ks), Acc));
            false -> map_keys_for(M, al_cdr(Ks), Target, Acc)
        end
    end.

%% Remove all entries equal to target from xs, preserving order.
% -spec list_drop_eq(list(V), V, list(V)) -> list(V).
list_drop_eq(Xs, Target, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= Target) of
            true -> list_drop_eq(al_cdr(Xs), Target, Acc);
            false -> list_drop_eq(al_cdr(Xs), Target, al_cons(al_car(Xs), Acc))
        end
    end.

%% Delete every key in ks from map m.
% -spec map_del_keys(#{string() => V}, list(string())) -> #{string() => V}.
map_del_keys(M, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            map_del_keys(
                case maps:is_key(al_car(Ks), M) of
                    true -> maps:remove(al_car(Ks), M);
                    false -> M
                end,
                al_cdr(Ks)
            )
    end.

%% Associate every key in ks with val in map m.
% -spec map_put_val(#{string() => V}, list(string()), V) -> #{string() => V}.
map_put_val(M, Ks, Val) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> map_put_val(al_put(M, al_car(Ks), Val), al_cdr(Ks), Val)
    end.

%% Decode an ACK frame body into ((delay . ranges) . next-offset), or nil.
% -spec dec_ack_raw(string(), integer(), integer(), boolean()) -> {{integer(), list({integer(), integer()})}, integer()} | nil.
dec_ack_raw(S, P, End, Ecn) ->
    R = vlqs(S, P, End, 4, nil),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false ->
            Vs = al_car(R),
            Largest = al_nth(0, Vs),
            Delay = al_nth(1, Vs),
            Cnt = al_nth(2, Vs),
            First = al_nth(3, Vs),
            case ((First > Largest) orelse (Cnt > 256)) of
                true -> nil;
                false ->
                    Rr = dec_ack_ranges(S, al_cdr(R), End, Cnt, al_wrap((Largest - First)), nil),
                    case (Rr =:= nil orelse Rr =:= []) of
                        true -> nil;
                        false ->
                            After = case al_truthy(Ecn) of
                                true -> vlqs(S, al_cdr(Rr), End, 3, nil);
                                false -> al_cons(nil, al_cdr(Rr))
                            end,
                            case (After =:= nil orelse After =:= []) of
                                true -> nil;
                                false -> al_cons([Delay | al_cons(al_cons(Largest, al_wrap((Largest - First))), al_car(Rr))], al_cdr(After))
                            end
                    end
            end
    end.

%% Decode a STREAM frame body into (((sid . off) . (data . fin)) . next-offset), or nil.
% -spec dec_stream_raw(string(), integer(), integer(), integer()) -> {{{integer(), integer()}, {string(), boolean()}}, integer()} | nil.
dec_stream_raw(S, P, End, Ft) ->
    case (not al_truthy(vlq_ok(S, P, End))) of
        true -> nil;
        false ->
            Sid = vlq_at(S, P),
            P1 = al_wrap((P + vlq_size_at(S, P))),
            HasOff = ((Ft band 4) =:= 4),
            HasLen = ((Ft band 2) =:= 2),
            case (al_truthy(HasOff) andalso (not al_truthy(vlq_ok(S, P1, End)))) of
                true -> nil;
                false ->
                    Off = case al_truthy(HasOff) of
                        true -> vlq_at(S, P1);
                        false -> 0
                    end,
                    P2 = case al_truthy(HasOff) of
                        true -> al_wrap((P1 + vlq_size_at(S, P1)));
                        false -> P1
                    end,
                    case (al_truthy(HasLen) andalso (not al_truthy(vlq_ok(S, P2, End)))) of
                        true -> nil;
                        false ->
                            N = case al_truthy(HasLen) of
                                true -> vlq_at(S, P2);
                                false -> al_wrap((End - P2))
                            end,
                            P3 = case al_truthy(HasLen) of
                                true -> al_wrap((P2 + vlq_size_at(S, P2)));
                                false -> P2
                            end,
                            case ((N < 0) orelse (N > al_wrap((End - P3))) orelse (Off > al_wrap((vlq_ceiling() - N)))) of
                                true -> nil;
                                false -> al_cons([al_cons(Sid, Off) | al_cons(al_sub(S, P3, al_wrap((P3 + N))), ((Ft band 1) =:= 1))], al_wrap((P3 + N)))
                            end
                    end
            end
    end.

%% Decode a CONNECTION_CLOSE body into (((code . ftype) . reason) . next-offset), or nil.
% -spec dec_close_raw(string(), integer(), integer(), boolean()) -> {{{integer(), integer()}, string()}, integer()} | nil.
dec_close_raw(S, P, End, App) ->
    R = vlqs(
        S,
        P,
        End,
        case al_truthy(App) of
            true -> 1;
            false -> 2
        end,
        nil
    ),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false ->
            Rs = dec_lenbytes(S, al_cdr(R), End),
            case (Rs =:= nil orelse Rs =:= []) of
                true -> nil;
                false ->
                    al_cons(al_cons(al_cons(al_nth(0, al_car(R)), case al_truthy(App) of
    true -> 0;
    false -> al_nth(1, al_car(R))
end), al_car(Rs)), al_cdr(Rs))
            end
    end.

%% Decode a NEW_CONNECTION_ID (0x18) frame body into ((seq . retire) . ((cid . token) . next)), or nil.
%% Enforces RFC 9000 Section 19.15: seq >= 1, 0 <= retire_prior_to <= seq, 1 <= cid_len <= 20, 16-byte token.
% -spec dec_new_cid_raw(string(), integer(), integer()) -> {{integer(), integer()}, {{string(), string()}, integer()}} | nil.
dec_new_cid_raw(S, P, End) ->
    R = vlqs(S, P, End, 2, nil),
    case ((R =:= nil orelse R =:= []) orelse (al_cdr(R) >= End)) of
        true -> nil;
        false ->
            Seq = al_nth(0, al_car(R)),
            Ret = al_nth(1, al_car(R)),
            Q = al_cdr(R),
            Cl = al_at(S, Q),
            C0 = al_wrap((Q + 1)),
            C1 = al_wrap((C0 + Cl)),
            Nxt = al_wrap((C1 + 16)),
            case ((Seq < 1) orelse
                (Ret < 0) orelse
                (Ret > Seq) orelse
                (Cl < 1) orelse
                (Cl > 20) orelse
                (Nxt > End)) of
                true -> nil;
                false -> [al_cons(Seq, Ret) | al_cons(al_cons(al_sub(S, C0, C1), al_sub(S, C1, Nxt)), Nxt)]
            end
    end.

%% Sum (buffered-bytes chunk-count contiguous-offset) over streams in map m.
% -spec stream_totals_map(#{integer() => qstream()}, list(integer()), integer(), integer(), integer()) -> list(integer()).
stream_totals_map(M, Ks, B, N, Off) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> [B, N, Off];
        false ->
            St = maps:get(al_car(Ks), M, nil),
            Ch = qstream_rx_chunks(St),
            stream_totals_map(
                M,
                al_cdr(Ks),
                al_wrap((B + ck_bytes(Ch))),
                al_wrap((N + ck_count(Ch))),
                al_wrap((Off + qstream_rx_off(St)))
            )
    end.

%% Receive limit consumed + w, capped at the varint ceiling 2^60-1 instead of wrapping past it.
% -spec window_end(integer(), integer()) -> integer().
window_end(Consumed, W) ->
    C = imax(0, Consumed),
    Win = imax(0, W),
    case (Win > al_wrap((vlq_ceiling() - C))) of
        true -> vlq_ceiling();
        false -> al_wrap((C + Win))
    end.

%% Encode standard RFC 9000 Section 18 transport parameters (active_connection_id_limit = 4, optional 0x0c).
% -spec encode_tp_raw(boolean(), string(), string(), integer(), integer(), integer(), integer(), boolean()) -> string().
encode_tp_raw(Client, Odcid, Scid, IdleMs, MaxData, Msd, Ms, NoMig) ->
    (case al_truthy(Client) of
    true -> "";
    false -> tp_bytes(0, Odcid)
end ++ tp_int(1, IdleMs) ++ tp_int(3, 1452) ++ tp_int(4, MaxData) ++ tp_int(5, Msd) ++ tp_int(6, Msd) ++ tp_int(7, Msd) ++ tp_int(8, Ms) ++ tp_int(9, Ms) ++ tp_int(10, 3) ++ tp_int(11, 25) ++ case al_truthy(NoMig) of
    true -> tp_bytes(12, "");
    false -> ""
end ++ tp_int(14, 4) ++ tp_bytes(15, Scid)).

make_streamrxres(Err, Msg, St, Fl) -> #streamrxres{err = Err, msg = Msg, st = St, fl = Fl}.
streamrxres_p(X) -> is_record(X, streamrxres).
streamrxres_err(#streamrxres{err = Val}) -> Val.
streamrxres_with_err(Rec, Val) -> Rec#streamrxres{err = Val}.
streamrxres_msg(#streamrxres{msg = Val}) -> Val.
streamrxres_with_msg(Rec, Val) -> Rec#streamrxres{msg = Val}.
streamrxres_st(#streamrxres{st = Val}) -> Val.
streamrxres_with_st(Rec, Val) -> Rec#streamrxres{st = Val}.
streamrxres_fl(#streamrxres{fl = Val}) -> Val.
streamrxres_with_fl(Rec, Val) -> Rec#streamrxres{fl = Val}.

%% Apply one STREAM frame to an existing stream with flow-control, final-size and reassembly checks.
% -spec stream_rx_step(qstream(), qflow(), integer(), string(), boolean()) -> streamrxres().
stream_rx_step(St, Fl, Off, D, Fin) ->
    Sid = qstream_id(St),
    Rxfin = qstream_rx_fin(St),
    High = qstream_rx_high(St),
    End = case ((Off < 0) orelse (Off > al_wrap((qstream_rx_max(St) - al_len(D))))) of
        true -> -1;
        false -> al_wrap((Off + al_len(D)))
    end,
    case (Off < 0) of
        true -> make_streamrxres(7, "negative STREAM offset", St, Fl);
        false -> case ((qstream_rx_reset(St) >= 0) andalso (Off > al_wrap((Rxfin - al_len(D))))) of
            true -> make_streamrxres(6, "data beyond reset final size", St, Fl);
            false -> case ((qstream_rx_reset(St) >= 0) andalso
                al_truthy(Fin) andalso
                (not (al_wrap((Off + al_len(D))) =:= Rxfin))) of
                true -> make_streamrxres(6, "final size changed after reset", St, Fl);
                false -> case (qstream_rx_reset(St) >= 0) of
                    true -> make_streamrxres(-1, "", St, Fl);
                    false -> case (End < 0) of
                        true -> make_streamrxres(3, "stream flow control exceeded", St, Fl);
                        false -> case ((Rxfin >= 0) andalso (End > Rxfin)) of
                            true -> make_streamrxres(6, "data beyond final size", St, Fl);
                            false -> case (al_truthy(Fin) andalso (Rxfin >= 0) andalso (not (End =:= Rxfin))) of
                                true -> make_streamrxres(6, "final size changed", St, Fl);
                                false -> case (al_truthy(Fin) andalso (End < High)) of
                                    true -> make_streamrxres(6, "final size below received data", St, Fl);
                                    false -> Delta = imax(0, al_wrap((End - High))),
                                    case (Delta > al_wrap((qflow_rx_max_data(Fl) - qflow_rx_data(Fl)))) of
                                        true -> make_streamrxres(3, "connection flow control exceeded", St, Fl);
                                        false ->
                                            Rxo = qstream_rx_off(St),
                                            Ch = qstream_rx_chunks(St),
                                            Dlen = al_len(D),
                                            case ((Off =:= Rxo) andalso
                                                al_truthy(case Ch of
                                                    {cktip} -> true;
                                                    _ -> nil
                                                end)) of
                                                true ->
                                                    St2 = make_qstream(
                                                        Sid,
                                                        qstream_tx_head(St),
                                                        qstream_tx_pos(St),
                                                        qstream_tx_q(St),
                                                        qstream_tx_rq(St),
                                                        qstream_tx_unsent(St),
                                                        qstream_tx_off(St),
                                                        qstream_tx_fin(St),
                                                        qstream_tx_fin_sent(St),
                                                        qstream_tx_max(St),
                                                        qstream_tx_reset(St),
                                                        Ch,
                                                        End,
                                                        case (Dlen > 0) of
                                                            true -> al_cons(D, qstream_rx_ready(St));
                                                            false -> qstream_rx_ready(St)
                                                        end,
                                                        al_wrap((qstream_rx_ready_len(St) + Dlen)),
                                                        case al_truthy(Fin) of
                                                            true -> End;
                                                            false -> Rxfin
                                                        end,
                                                        imax(High, End),
                                                        qstream_rx_max(St),
                                                        qstream_rx_read(St),
                                                        qstream_rx_reset(St),
                                                        qstream_fin_delivered(St)
                                                    ),
                                                    make_streamrxres(
                                                        -1,
                                                        "",
                                                        St2,
                                                        case (Delta =:= 0) of
                                                            true -> Fl;
                                                            false -> qflow_with_rx_data(Fl, al_wrap((qflow_rx_data(Fl) + Delta)))
                                                        end
                                                    );
                                                false ->
                                                    Ins = reasm_insert(Ch, Rxo, Off, D, stream_chunk_cap()),
                                                    case (not al_truthy(rxins_ok(Ins))) of
                                                        true -> make_streamrxres(10, "too many out-of-order stream fragments", St, Fl);
                                                        false ->
                                                            New = rxins_data(Ins),
                                                            St2_1 = make_qstream(
                                                                Sid,
                                                                qstream_tx_head(St),
                                                                qstream_tx_pos(St),
                                                                qstream_tx_q(St),
                                                                qstream_tx_rq(St),
                                                                qstream_tx_unsent(St),
                                                                qstream_tx_off(St),
                                                                qstream_tx_fin(St),
                                                                qstream_tx_fin_sent(St),
                                                                qstream_tx_max(St),
                                                                qstream_tx_reset(St),
                                                                rxins_chunks(Ins),
                                                                rxins_off(Ins),
                                                                rev_onto(New, qstream_rx_ready(St)),
                                                                al_wrap((qstream_rx_ready_len(St) + chunks_len(New, 0))),
                                                                case al_truthy(Fin) of
                                                                    true -> End;
                                                                    false -> Rxfin
                                                                end,
                                                                imax(High, End),
                                                                qstream_rx_max(St),
                                                                qstream_rx_read(St),
                                                                qstream_rx_reset(St),
                                                                qstream_fin_delivered(St)
                                                            ),
                                                            make_streamrxres(-1, "", St2_1, qflow_with_rx_data(Fl, al_wrap((qflow_rx_data(Fl) + Delta))))
                                                    end
                                            end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

make_streamresetres(Err, Msg, St, Fl, Credit) -> #streamresetres{err = Err, msg = Msg, st = St, fl = Fl, credit = Credit}.
streamresetres_p(X) -> is_record(X, streamresetres).
streamresetres_err(#streamresetres{err = Val}) -> Val.
streamresetres_with_err(Rec, Val) -> Rec#streamresetres{err = Val}.
streamresetres_msg(#streamresetres{msg = Val}) -> Val.
streamresetres_with_msg(Rec, Val) -> Rec#streamresetres{msg = Val}.
streamresetres_st(#streamresetres{st = Val}) -> Val.
streamresetres_with_st(Rec, Val) -> Rec#streamresetres{st = Val}.
streamresetres_fl(#streamresetres{fl = Val}) -> Val.
streamresetres_with_fl(Rec, Val) -> Rec#streamresetres{fl = Val}.
streamresetres_credit(#streamresetres{credit = Val}) -> Val.
streamresetres_with_credit(Rec, Val) -> Rec#streamresetres{credit = Val}.

%% Validate and apply a peer RESET_STREAM to an existing stream, returning updated state and credit delta.
% -spec stream_reset_step(qstream(), qflow(), integer(), integer()) -> streamresetres().
stream_reset_step(St, Fl, Code, Final) ->
    Delta = imax(0, al_wrap((Final - qstream_rx_high(St)))),
    case (qstream_rx_reset(St) >= 0) of
        true -> case (Final =:= qstream_rx_fin(St)) of
            true -> make_streamresetres(-1, "", St, Fl, -1);
            false -> make_streamresetres(6, "reset final size changed", St, Fl, 0)
        end;
        false -> case (Final < qstream_rx_high(St)) of
            true -> make_streamresetres(6, "reset final size below received data", St, Fl, 0);
            false -> case ((qstream_rx_fin(St) >= 0) andalso (not (Final =:= qstream_rx_fin(St)))) of
                true -> make_streamresetres(6, "reset final size changed", St, Fl, 0);
                false -> case (Final > qstream_rx_max(St)) of
                    true -> make_streamresetres(3, "reset final size exceeds stream flow control", St, Fl, 0);
                    false -> case (Delta > al_wrap((qflow_rx_max_data(Fl) - qflow_rx_data(Fl)))) of
                        true -> make_streamresetres(3, "reset final size exceeds connection flow control", St, Fl, 0);
                        false -> St2 = qstream_with_rx_chunks(
                            qstream_with_rx_ready_len(
                                qstream_with_rx_ready(qstream_with_rx_fin(qstream_with_rx_reset(St, Code), Final), nil),
                                0
                            ),
                            {cktip}
                        ),
                        make_streamresetres(
                            -1,
                            "",
                            St2,
                            qflow_with_rx_data(Fl, al_wrap((qflow_rx_data(Fl) + Delta))),
                            imax(0, al_wrap((Final - qstream_rx_read(St))))
                        )
                    end
                end
            end
        end
    end.

%% Count a closed peer stream and compute any MAX_STREAMS update as (updated-flow . new-limit-or-0),
%% clamping at max-stream-count without 61-bit overflow.
% -spec flow_credit_streams(qflow(), integer(), boolean()) -> {qflow(), integer()}.
flow_credit_streams(Fl, W, Uni) ->
    Closed = al_wrap((1 + case al_truthy(Uni) of
    true -> qflow_peer_uni_closed(Fl);
    false -> qflow_peer_bidi_closed(Fl)
end)),
    Lim = case al_truthy(Uni) of
        true -> qflow_our_max_uni(Fl);
        false -> qflow_our_max_bidi(Fl)
    end,
    Fl1 = case al_truthy(Uni) of
        true -> qflow_with_peer_uni_closed(Fl, Closed);
        false -> qflow_with_peer_bidi_closed(Fl, Closed)
    end,
    case (al_wrap((Lim - Closed)) >= imax(1, al_wrap(al_div(W, 2)))) of
        true -> al_cons(Fl1, 0);
        false ->
            Cap = max_stream_count(),
            Wpos = imax(0, W),
            Nl = case ((Closed >= Cap) orelse (Wpos > al_wrap((Cap - Closed)))) of
                true -> Cap;
                false -> al_wrap((Closed + Wpos))
            end,
            case (Nl =< Lim) of
                true -> al_cons(Fl1, 0);
                false ->
                    al_cons(case al_truthy(Uni) of
    true -> qflow_with_our_max_uni(Fl1, Nl);
    false -> qflow_with_our_max_bidi(Fl1, Nl)
end, Nl)
            end
    end.

%% Open the next local stream in fl if within peer limits and max-stream-count, returning (updated-flow . new-stream) or nil.
% -spec flow_open_stream(qflow(), boolean(), boolean(), integer()) -> {qflow(), qstream()} | nil.
flow_open_stream(Fl, Client, Bidi, RxMax) ->
    N = case al_truthy(Bidi) of
        true -> qflow_next_bidi(Fl);
        false -> qflow_next_uni(Fl)
    end,
    Lim = case al_truthy(Bidi) of
        true -> qflow_peer_max_bidi(Fl);
        false -> qflow_peer_max_uni(Fl)
    end,
    case ((N < 0) orelse (N >= Lim) orelse (N >= max_stream_count())) of
        true -> nil;
        false ->
            Sid = al_wrap((al_wrap((N * 4)) + al_wrap((case al_truthy(Client) of
    true -> 0;
    false -> 1
end + case al_truthy(Bidi) of
    true -> 0;
    false -> 2
end)))),
            al_cons(case al_truthy(Bidi) of
    true -> qflow_with_next_bidi(Fl, al_wrap((N + 1)));
    false -> qflow_with_next_uni(Fl, al_wrap((N + 1)))
end, new_stream(
    Sid,
    case al_truthy(Bidi) of
        true -> qflow_peer_sd_br(Fl);
        false -> qflow_peer_sd_uni(Fl)
    end,
    case al_truthy(Bidi) of
        true -> RxMax;
        false -> 0
    end
))
    end.

make_creditres(St, Fl, Smax, Cmax) -> #creditres{st = St, fl = Fl, smax = Smax, cmax = Cmax}.
creditres_p(X) -> is_record(X, creditres).
creditres_st(#creditres{st = Val}) -> Val.
creditres_with_st(Rec, Val) -> Rec#creditres{st = Val}.
creditres_fl(#creditres{fl = Val}) -> Val.
creditres_with_fl(Rec, Val) -> Rec#creditres{fl = Val}.
creditres_smax(#creditres{smax = Val}) -> Val.
creditres_with_smax(Rec, Val) -> Rec#creditres{smax = Val}.
creditres_cmax(#creditres{cmax = Val}) -> Val.
creditres_with_cmax(Rec, Val) -> Rec#creditres{cmax = Val}.

%% Advance stream and connection receive windows after consuming n bytes, returning updated state and new limits.
% -spec flow_consume_credit(qstream(), qflow(), integer(), integer(), integer()) -> creditres().
flow_consume_credit(St, Fl, W, Cw, N) ->
    Dn = imax(0, N),
    Read = fx_sat_add(imax(0, qstream_rx_read(St)), Dn),
    Smax = window_end(Read, W),
    Bump = ((qstream_rx_fin(St) < 0) andalso
        (fx_sat_sub(qstream_rx_max(St), Read) < imax(1, al_wrap(al_div(imax(0, W), 2)))) andalso
        (Smax > qstream_rx_max(St))),
    St2 = qstream_with_rx_max(
        qstream_with_rx_read(St, Read),
        case al_truthy(Bump) of
            true -> Smax;
            false -> qstream_rx_max(St)
        end
    ),
    Tot = fx_sat_add(imax(0, qflow_rx_read(Fl)), Dn),
    Cmax = window_end(Tot, Cw),
    Cbump = ((fx_sat_sub(qflow_rx_max_data(Fl), Tot) < imax(1, al_wrap(al_div(imax(0, Cw), 2)))) andalso
        (Cmax > qflow_rx_max_data(Fl))),
    Fl2 = qflow_with_rx_max_data(
        qflow_with_rx_read(Fl, Tot),
        case al_truthy(Cbump) of
            true -> Cmax;
            false -> qflow_rx_max_data(Fl)
        end
    ),
    make_creditres(
        St2,
        Fl2,
        case al_truthy(Bump) of
            true -> Smax;
            false -> 0
        end,
        case al_truthy(Cbump) of
            true -> Cmax;
            false -> 0
        end
    ).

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

