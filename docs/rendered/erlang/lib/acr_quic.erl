% [Alien pure view (erlang) | 218 fns, 16 structs | 73 effectful]
% effects: spawn=6
-module(acr_quic).
-export([quic_hex/1, quic_unhex/1, quic_vlq_len/1, quic_vlq_encode/1, quic_vlq_decode/2, quic_vlq_decode_min/2, quic_pn_encode_len/2, quic_pn_decode/3, quic_encode_frame/1, quic_encode_frames/1, quic_decode_frames/1, quic_derive_keys/1, quic_derive_aes128_keys/1, quic_derive_keys_for/2, quic_initial_secrets/1, quic_protect_short/5, quic_protect_long/8, quic_parse_header/2, quic_unprotect/4, quicconfig_max_dgram/1, quic_new_identity/0, quic_server_config/2, quic_client_config/2, quic_config_with_drop/2, quic_config_with_windows/3, quic_config_with_max_datagram/2, quic_pn_window_add/3, quic_pn_window_dup/3, quic_debug_frames/4, quic_debug_abort/4, quic_debug_dgrams/4, quic_debug_acks/6, quic_debug_mig/3, quic_debug_ku/9, quic_listen_cipher/4, quic_listen_no_mig/3, quic_listen/3, quic_listener_port/1, quic_accept_async/3, quic_accept/2, quic_listener_conns/1, quic_listener_close/1, quic_connect_cipher/5, quic_connect/4, quic_migrate/1, quic_open_stream/2, quic_stream_send/4, quic_stream_send_async/4, quic_open_send/4, quic_stream_rpc/3, quic_set_goaway/2, quic_key_update/1, quic_key_phase/1, quic_gso_stats/1, quic_stream_recv/3, quic_stream_reset/3, quic_stream_abort/3, quic_accept_stream_async/3, quic_accept_stream_data_async/3, quic_accept_stream/2, quic_close/3, quic_stats/1]).

%% Packet protection material for one direction of one packet number space ("" key = absent).
-record(qkeys, {key, iv, hp}).

%% Parsed but still protected packet header; pnoff and end are offsets into the packet bytes.
-record(qhdr, {long, ptype, dcid, scid, token, pnoff, end_}).

%% Successfully authenticated packet: full packet number, plaintext payload, unmasked first byte.
-record(qpacket, {pn, payload, first}).

%% Endpoint configuration: Ed25519 seed (server), server public key (server) or pinned key (client,
%% "" accepts any key that proves possession), ALPN, simulated loss, idle timeout, flow control
%% windows and peer stream limit (high bits 30..40 of max-streams store optional max-dgram 1200..1452).
-record(quicconfig, {seed, pub, alpn, drop_every, idle_ms, max_data, max_stream_data, max_streams}).

%% Server Ed25519 identity: 32-byte private seed and raw public key.
-record(quicidentity, {seed, pub}).

%% Snapshot of connection state: state 0 handshake, 1 established, 2 closing, 3 draining/closed;
%% close codes are -1 until a CONNECTION_CLOSE is received (peer) or sent (local).
-record(quicstats, {state, cwnd, ssthresh, bif, sent, recv, lost, retx, dropped, srtt_us, peer_code, local_code, streams, dcid}).

%% Handle to a QUIC connection actor.
-record(quicconn, {pid, client}).

%% Handle to a QUIC listener (endpoint actor, bound port and UDP socket handle).
-record(quiclistener, {pid, port, fd}).

%% One packet number space: numbering, received ranges and replay floor, sent packets, queued frames, CRYPTO
%% stream state (reassembly chunks, contiguous offset, unparsed handshake bytes) and keys.
-record(qspace, {next_pn, largest_rx, rx_ranges, rx_floor, ack_pending, largest_acked, sent, pending, crypto_tx, crypto_rx, crypto_rx_off, crypto_buf, tx, rx}).

%% A blocked API call waiting for data (rpc t sends QRRpc with sid), a peer stream or handshake completion.
-record(qpend, {reply, tag, sid, deadline, rpc}).

%% Complete connection actor state; born, rx-bytes, tx-bytes and validated drive the server
%% handshake timeout and the RFC 9000 Section 8.1 anti-amplification limit, and path-resps counts
%% queued PATH_RESPONSE frames so a PATH_CHALLENGE flood cannot grow the send queue.
-record(qconn, {client, fd, ip, port, dcid, scid, odcid, cfg, state, sp0, sp1, sp2, streams, sendq, new_streams, flow, cc, cnt, hs, reads, accepts, readys, endpoint, early, last_rx, err_code, err_reason, peer_code, local_code, close_req, close_code, close_reason, close_dgram, close_resends, close_due, linger, discard, announced, born, rx_bytes, tx_bytes, validated, path_resps, path, cids, rd, ku, ku_prev_exp, gso, app_goaway}).

%% Result of a read attempt: status 0 nothing yet, 1 data/FIN delivered, 2 error.
-record(rdres, {c, status, data, fin}).

%% Listener state: socket, routing table DCID -> connection, monitored live server connection actors,
%% accept queue, waiters, optional TLS 1.3 cipher preference and disable_active_migration flag.
-record(qep, {fd, port, cfg, conns, live, ready, waiters, stopping, kills, cipher_pref, no_mig}).

%% QUIC frames; FAck ranges are descending (largest . smallest) pairs, FBlocked kind is the
%% wire type 0x14..0x17 (DATA_BLOCKED, STREAM_DATA_BLOCKED, STREAMS_BLOCKED bidi/uni).
%% -type qframe() :: {fpadding, integer()} | {fping} | {fack, integer(), list({integer(), integer()})} | {fresetstream, integer(), integer(), integer()} | {fstopsending, integer(), integer()} | {fcrypto, integer(), string()} | {fnewtoken, string()} | {fstream, integer(), integer(), string(), boolean()} | {fmaxdata, integer()} | {fmaxstreamdata, integer(), integer()} | {fmaxstreams, boolean(), integer()} | {fblocked, integer(), integer(), integer()} | {fnewconnid, integer(), integer(), string(), string()} | {fretireconnid, integer()} | {fpathchallenge, string()} | {fpathresponse, string()} | {fconnclose, boolean(), integer(), integer(), string()} | {fhandshakedone}.

%% Mailbox protocol of the QUIC endpoint (listener) and connection actors.
%% -type qmsg() :: {qdgram, string(), string(), integer()} | {qdgrams, list({string(), {string(), list(integer())}})} | {qopen, pid(), integer(), boolean()} | {qsend, pid(), integer(), integer(), string(), boolean()} | {qsendasync, integer(), string(), boolean()} | {qsendpart, integer(), string()} | {qopensend, pid(), integer(), boolean(), string(), boolean()} | {qopenbuf, pid(), integer(), string()} | {qsendrecv, pid(), integer(), integer(), string(), integer()} | {qopensendrecv, pid(), integer(), string(), integer()} | {qsetgoaway, pid(), integer(), integer()} | {qrecv, pid(), integer(), integer(), integer()} | {qreset, pid(), integer(), integer(), integer()} | {qabort, integer(), integer()} | {qacceptstream, pid(), integer(), integer()} | {qacceptstreamdata, pid(), integer(), integer()} | {qwaitready, pid(), integer(), integer()} | {qclose, pid(), integer(), integer(), string()} | {qmigrate, pid(), integer()} | {qkeyupdate, pid(), integer()} | {qkuinfo, pid(), integer()} | {qgsoinfo, pid(), integer()} | {qinfo, pid(), integer()} | {qconnup, pid()} | {qconndown, list(string())} | {qregcids, pid(), list(string())} | {qaccept, pid(), integer(), integer()} | {qstop, pid(), integer()}.

%% Replies to API callers, correlated by the caller's tag. QRData: ok nil means error/reset/closed,
%% ok t with empty data and fin nil means the receive timed out.
%% -type qreply() :: {qrbool, integer(), boolean()} | {qrint, integer(), integer()} | {qrdata, integer(), string(), boolean(), boolean()} | {qrconn, integer(), pid() | nil} | {qrinfo, integer(), quicstats()} | {qrpair, integer(), integer(), integer()} | {qrrpc, integer(), integer(), string(), boolean(), boolean()}.

% module acr_quic

%% 1. Wire re-exports: hex, RFC 9000 Section 16 varints & Section 17.1 packet numbers
%% Lowercase hex encoding of a byte string, used by tests and diagnostics.
% -spec quic_hex(string()) -> string().
quic_hex(S) ->
    hex_loop(S, al_wrap((al_len(S) - 1)), nil).

%% Decode a hex string to bytes, or nil for odd length or invalid digits.
% -spec quic_unhex(string()) -> string() | nil.
quic_unhex(S) ->
    unhex(S).

%% Minimal encoded size of v in bytes (1, 2, 4 or 8).
% -spec quic_vlq_len(integer()) -> integer().
quic_vlq_len(V) ->
    vlq_len(V).

%% Minimal varint encoding of v, or nil when v is negative or above the fixnum ceiling.
% -spec quic_vlq_encode(integer()) -> string() | nil.
quic_vlq_encode(V) ->
    vlq_encode(V).

%% Decode a varint at off as (value . next-offset), or nil when truncated or overflowing.
% -spec quic_vlq_decode(string(), integer()) -> {integer(), integer()} | nil.
quic_vlq_decode(S, Off) ->
    vlq_decode(S, Off).

%% Like quic-vlq-decode but also rejects non-minimal encodings (required for frame types).
% -spec quic_vlq_decode_min(string(), integer()) -> {integer(), integer()} | nil.
quic_vlq_decode_min(S, Off) ->
    vlq_decode_min(S, Off).

%% Bytes needed to encode pn so the peer can recover it given our largest acknowledged packet.
% -spec quic_pn_encode_len(integer(), integer()) -> integer().
quic_pn_encode_len(Pn, LargestAcked) ->
    pn_encode_len(Pn, LargestAcked).

%% Recover a full packet number from its truncated nbits encoding (RFC 9000 Appendix A.3).
% -spec quic_pn_decode(integer(), integer(), integer()) -> integer().
quic_pn_decode(Largest, Truncated, Nbits) ->
    pn_decode(Largest, Truncated, Nbits).

%% STREAM frame header (type with OFF/LEN/FIN bits, stream id, optional offset, explicit length).
% local
% -spec stream_hdr(integer(), integer(), integer(), boolean()) -> string().
stream_hdr(Sid, Off, N, Fin) ->
    (b1(
    (10 bor (case (Off > 0) of
        true -> 4;
        false -> 0
    end bor case al_truthy(Fin) of
        true -> 1;
        false -> 0
    end))
) ++ vlq(Sid) ++ case (Off > 0) of
    true -> vlq(Off);
    false -> ""
end ++ vlq(N)).

%% Wire encoding of one frame; STREAM frames always carry an explicit length.
% -spec quic_encode_frame(qframe()) -> string().
quic_encode_frame(F) ->
    case F of
        {fpadding, N} -> zeros(N);
        {fping} -> b1(1);
        {fack, Delay, Rs} -> enc_ack(Delay, Rs);
        {fresetstream, Sid, Code, Fin} -> (b1(4) ++ vlq(Sid) ++ vlq(Code) ++ vlq(Fin));
        {fstopsending, Sid_1, Code_1} -> (b1(5) ++ vlq(Sid_1) ++ vlq(Code_1));
        {fcrypto, Off, D} -> (b1(6) ++ vlq(Off) ++ vlq(al_len(D)) ++ D);
        {fnewtoken, Tk} -> (b1(7) ++ vlq(al_len(Tk)) ++ Tk);
        {fstream, Sid_2, Off_1, D_1, Fin_1} -> (stream_hdr(Sid_2, Off_1, al_len(D_1), Fin_1) ++ D_1);
        {fmaxdata, N_1} -> (b1(16) ++ vlq(N_1));
        {fmaxstreamdata, Sid_3, N_2} -> (b1(17) ++ vlq(Sid_3) ++ vlq(N_2));
        {fmaxstreams, Bidi, N_3} -> (b1(
    case al_truthy(Bidi) of
        true -> 18;
        false -> 19
    end
) ++ vlq(N_3));
        {fblocked, Kind, Sid_4, N_4} -> case (Kind =:= 21) of
            true -> (b1(21) ++ vlq(Sid_4) ++ vlq(N_4));
            false -> (b1(Kind) ++ vlq(N_4))
        end;
        {fnewconnid, Seq, Ret, Cid, Tok} -> (b1(24) ++ vlq(Seq) ++ vlq(Ret) ++ b1(al_len(Cid)) ++ Cid ++ Tok);
        {fretireconnid, Seq_1} -> (b1(25) ++ vlq(Seq_1));
        {fpathchallenge, D_2} -> (b1(26) ++ D_2);
        {fpathresponse, D_3} -> (b1(27) ++ D_3);
        {fconnclose, App, Code_2, Ft, Reason} -> (b1(
    case al_truthy(App) of
        true -> 29;
        false -> 28
    end
) ++ vlq(Code_2) ++ case al_truthy(App) of
    true -> "";
    false -> vlq(Ft)
end ++ vlq(al_len(Reason)) ++ Reason);
        {fhandshakedone} -> b1(30);
        _ -> nil
    end.

%% Encode frames into chunks, preserving order; STREAM payloads join the final concat uncopied.
% local
% -spec enc_frames_loop(list(qframe()), list(string())) -> string().
enc_frames_loop(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            enc_frames_loop(
                al_cdr(Fs),
                case al_car(Fs) of
                    {fstream, Sid, Off, D, Fin} -> [D | al_cons(stream_hdr(Sid, Off, al_len(D), Fin), Acc)];
                    F -> al_cons(quic_encode_frame(F), Acc)
                end
            )
    end.

%% Concatenated wire encoding of a frame list (fast path for single-frame packets).
% -spec quic_encode_frames(list(qframe())) -> string().
quic_encode_frames(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> "";
        false -> case al_null(al_cdr(Fs)) of
            true -> quic_encode_frame(al_car(Fs));
            false -> enc_frames_loop(Fs, nil)
        end
    end.

%% Decode an ACK frame body (ECN counts are parsed and discarded for type 0x03).
% local
% -spec dec_ack(string(), integer(), integer(), boolean()) -> {qframe(), integer()} | nil.
dec_ack(S, P, End, Ecn) ->
    R = dec_ack_raw(S, P, End, Ecn),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> al_cons({fack, al_car(al_car(R)), al_cdr(al_car(R))}, al_cdr(R))
    end.

%% Decode a STREAM frame body using the OFF/LEN/FIN bits of its type byte.
% local
% -spec dec_stream(string(), integer(), integer(), integer()) -> {qframe(), integer()} | nil.
dec_stream(S, P, End, Ft) ->
    R = dec_stream_raw(S, P, End, Ft),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> al_cons({fstream, al_car(al_car(al_car(R))), al_cdr(al_car(al_car(R))), al_car(al_cdr(al_car(R))), al_cdr(al_cdr(al_car(R)))}, al_cdr(R))
    end.

%% Decode a CONNECTION_CLOSE body (transport 0x1c carries the offending frame type).
% local
% -spec dec_close(string(), integer(), integer(), boolean()) -> {qframe(), integer()} | nil.
dec_close(S, P, End, App) ->
    R = dec_close_raw(S, P, End, App),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> al_cons({fconnclose, App, al_car(al_car(al_car(R))), al_cdr(al_car(al_car(R))), al_cdr(al_car(R))}, al_cdr(R))
    end.

%% Decode a frame whose body is n varints, building it with mk.
% local
% -spec dec_ints(string(), integer(), integer(), integer(), fun((list(integer())) -> qframe())) -> {qframe(), integer()} | nil.
dec_ints(S, P, End, N, Mk) ->
    R = vlqs(S, P, End, N, nil),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> al_cons(Mk(al_car(R)), al_cdr(R))
    end.

%% Decode the body of a non-PADDING frame of wire type ft starting at p.
% local
% -spec dec_frame(string(), integer(), integer(), integer()) -> {qframe(), integer()} | nil.
dec_frame(S, P, End, Ft) ->
    case (Ft =:= 1) of
        true -> al_cons({fping}, P);
        false -> case ((Ft =:= 2) orelse (Ft =:= 3)) of
            true -> dec_ack(S, P, End, (Ft =:= 3));
            false -> case (Ft =:= 4) of
                true -> dec_ints(S, P, End, 3, fun(V) -> {fresetstream, al_nth(0, V), al_nth(1, V), al_nth(2, V)} end);
                false -> case (Ft =:= 5) of
                    true -> dec_ints(S, P, End, 2, fun(V_1) -> {fstopsending, al_nth(0, V_1), al_nth(1, V_1)} end);
                    false -> case (Ft =:= 6) of
                        true -> case (not al_truthy(vlq_ok(S, P, End))) of
                            true -> nil;
                            false ->
                                Rs = dec_lenbytes(S, al_wrap((P + vlq_size_at(S, P))), End),
                                case ((Rs =:= nil orelse Rs =:= []) orelse
                                    (vlq_at(S, P) > al_wrap((vlq_ceiling() - al_len(al_car(Rs)))))) of
                                    true -> nil;
                                    false -> al_cons({fcrypto, vlq_at(S, P), al_car(Rs)}, al_cdr(Rs))
                                end
                        end;
                        false -> case (Ft =:= 7) of
                            true -> Rs_1 = dec_lenbytes(S, P, End),
                            case ((Rs_1 =:= nil orelse Rs_1 =:= []) orelse (al_len(al_car(Rs_1)) =:= 0)) of
                                true -> nil;
                                false -> al_cons({fnewtoken, al_car(Rs_1)}, al_cdr(Rs_1))
                            end;
                            false -> case ((Ft >= 8) andalso (Ft =< 15)) of
                                true -> dec_stream(S, P, End, Ft);
                                false -> case (Ft =:= 16) of
                                    true -> dec_ints(S, P, End, 1, fun(V_2) -> {fmaxdata, al_nth(0, V_2)} end);
                                    false -> case (Ft =:= 17) of
                                        true -> dec_ints(S, P, End, 2, fun(V_3) -> {fmaxstreamdata, al_nth(0, V_3), al_nth(1, V_3)} end);
                                        false -> case ((Ft =:= 18) orelse (Ft =:= 19)) of
                                            true -> R = stream_count_at(S, P, End),
                                            case (R =:= nil orelse R =:= []) of
                                                true -> nil;
                                                false -> al_cons({fmaxstreams, (Ft =:= 18), al_car(R)}, al_cdr(R))
                                            end;
                                            false -> case (Ft =:= 21) of
                                                true -> dec_ints(S, P, End, 2, fun(V_4) -> {fblocked, 21, al_nth(0, V_4), al_nth(1, V_4)} end);
                                                false -> case (Ft =:= 20) of
                                                    true -> dec_ints(S, P, End, 1, fun(V_5) -> {fblocked, 20, 0, al_nth(0, V_5)} end);
                                                    false -> case ((Ft =:= 22) orelse (Ft =:= 23)) of
                                                        true -> R_1 = stream_count_at(S, P, End),
                                                        case (R_1 =:= nil orelse R_1 =:= []) of
                                                            true -> nil;
                                                            false -> al_cons({fblocked, Ft, 0, al_car(R_1)}, al_cdr(R_1))
                                                        end;
                                                        false -> case (Ft =:= 24) of
                                                            true -> R_2 = dec_new_cid_raw(S, P, End),
                                                            case (R_2 =:= nil orelse R_2 =:= []) of
                                                                true -> nil;
                                                                false -> al_cons({fnewconnid, al_car(al_car(R_2)), al_cdr(al_car(R_2)), al_car(al_car(al_cdr(R_2))), al_cdr(al_car(al_cdr(R_2)))}, al_cdr(al_cdr(R_2)))
                                                            end;
                                                            false -> case (Ft =:= 25) of
                                                                true -> case (not al_truthy(vlq_ok(S, P, End))) of
                                                                    true -> nil;
                                                                    false -> al_cons({fretireconnid, vlq_at(S, P)}, al_wrap((P + vlq_size_at(S, P))))
                                                                end;
                                                                false -> case ((Ft =:= 26) orelse (Ft =:= 27)) of
                                                                    true -> case (al_wrap((P + 8)) > End) of
                                                                        true -> nil;
                                                                        false ->
                                                                            al_cons(case (Ft =:= 26) of
    true -> {fpathchallenge, al_sub(S, P, al_wrap((P + 8)))};
    false -> {fpathresponse, al_sub(S, P, al_wrap((P + 8)))}
end, al_wrap((P + 8)))
                                                                    end;
                                                                    false -> case ((Ft =:= 28) orelse (Ft =:= 29)) of
                                                                        true -> dec_close(S, P, End, (Ft =:= 29));
                                                                        false -> case (Ft =:= 30) of
                                                                            true -> al_cons({fhandshakedone}, P);
                                                                            false -> nil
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
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Decode frames until end; frame types must be minimally encoded and fully present.
% local
% -spec dec_frames_loop(string(), integer(), integer(), list(qframe())) -> list(qframe()) | nil.
dec_frames_loop(S, Off, End, Acc) ->
    case (Off >= End) of
        true -> lists:reverse(Acc);
        false -> case (not al_truthy(vlq_ok(S, Off, End))) of
            true -> nil;
            false -> Ft = vlq_at(S, Off),
            Sz = vlq_size_at(S, Off),
            case (not (Sz =:= quic_vlq_len(Ft))) of
                true -> nil;
                false -> case (Ft =:= 0) of
                    true -> Stop = zero_run(S, Off, End),
                    dec_frames_loop(S, Stop, End, al_cons({fpadding, al_wrap((Stop - Off))}, Acc));
                    false -> R = dec_frame(S, al_wrap((Off + Sz)), End, Ft),
                    case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false -> dec_frames_loop(S, al_cdr(R), End, al_cons(al_car(R), Acc))
                    end
                end
            end
        end
    end.

%% Decode a packet payload into frames, or nil when empty or malformed (FRAME_ENCODING_ERROR).
% -spec quic_decode_frames(string()) -> list(qframe()) | nil.
quic_decode_frames(Payload) ->
    case (al_len(Payload) =:= 0) of
        true -> nil;
        false -> dec_frames_loop(Payload, 0, al_len(Payload), nil)
    end.

%% True when a frame obliges the peer to acknowledge its packet.
% local
% -spec frame_eliciting(qframe()) -> boolean().
frame_eliciting(F) ->
    case F of
        {fpadding, _} -> nil;
        {fack, _, _} -> nil;
        {fconnclose, _, _, _, _} -> nil;
        _ -> true
    end.

%% True when any frame in fs is ack-eliciting.
% local
% -spec frames_eliciting(list(qframe())) -> boolean().
frames_eliciting(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case al_truthy(frame_eliciting(al_car(Fs))) of
            true -> true;
            false -> frames_eliciting(al_cdr(Fs))
        end
    end.

make_qkeys(Key, Iv, Hp) -> #qkeys{key = Key, iv = Iv, hp = Hp}.
qkeys_p(X) -> is_record(X, qkeys).
qkeys_key(#qkeys{key = Val}) -> Val.
qkeys_with_key(Rec, Val) -> Rec#qkeys{key = Val}.
qkeys_iv(#qkeys{iv = Val}) -> Val.
qkeys_with_iv(Rec, Val) -> Rec#qkeys{iv = Val}.
qkeys_hp(#qkeys{hp = Val}) -> Val.
qkeys_with_hp(Rec, Val) -> Rec#qkeys{hp = Val}.

make_qhdr(Long, Ptype, Dcid, Scid, Token, Pnoff, End) -> #qhdr{long = Long, ptype = Ptype, dcid = Dcid, scid = Scid, token = Token, pnoff = Pnoff, end_ = End}.
qhdr_p(X) -> is_record(X, qhdr).
qhdr_long(#qhdr{long = Val}) -> Val.
qhdr_with_long(Rec, Val) -> Rec#qhdr{long = Val}.
qhdr_ptype(#qhdr{ptype = Val}) -> Val.
qhdr_with_ptype(Rec, Val) -> Rec#qhdr{ptype = Val}.
qhdr_dcid(#qhdr{dcid = Val}) -> Val.
qhdr_with_dcid(Rec, Val) -> Rec#qhdr{dcid = Val}.
qhdr_scid(#qhdr{scid = Val}) -> Val.
qhdr_with_scid(Rec, Val) -> Rec#qhdr{scid = Val}.
qhdr_token(#qhdr{token = Val}) -> Val.
qhdr_with_token(Rec, Val) -> Rec#qhdr{token = Val}.
qhdr_pnoff(#qhdr{pnoff = Val}) -> Val.
qhdr_with_pnoff(Rec, Val) -> Rec#qhdr{pnoff = Val}.
qhdr_end(#qhdr{end_ = Val}) -> Val.
qhdr_with_end(Rec, Val) -> Rec#qhdr{end_ = Val}.

make_qpacket(Pn, Payload, First) -> #qpacket{pn = Pn, payload = Payload, first = First}.
qpacket_p(X) -> is_record(X, qpacket).
qpacket_pn(#qpacket{pn = Val}) -> Val.
qpacket_with_pn(Rec, Val) -> Rec#qpacket{pn = Val}.
qpacket_payload(#qpacket{payload = Val}) -> Val.
qpacket_with_payload(Rec, Val) -> Rec#qpacket{payload = Val}.
qpacket_first(#qpacket{first = Val}) -> Val.
qpacket_with_first(Rec, Val) -> Rec#qpacket{first = Val}.

%% Absent key material for spaces whose keys are not yet derived or already discarded.
% local
% -spec no_keys() -> qkeys().
no_keys() ->
    make_qkeys("", "", "").

%% True when the keys can protect packets (16 B AES-128-GCM or 32 B ChaCha20-Poly1305).
% local
% -spec keys_ok(qkeys()) -> boolean().
keys_ok(K) ->
    ((al_len(qkeys_key(K)) =:= 16) orelse (al_len(qkeys_key(K)) =:= 32)).

%% Derive ChaCha20-Poly1305 packet keys from a traffic secret with the RFC 9001 labels.
% -spec quic_derive_keys(string()) -> qkeys().
quic_derive_keys(Secret) ->
    quic_derive_keys_for(acr_quic_crypto:cipher_chacha20_poly1305(), Secret).

%% Derive RFC 9001 AES-128-GCM packet keys (16-byte key/hp, 12-byte iv) for Initial and TLS_AES_128_GCM_SHA256.
% -spec quic_derive_aes128_keys(string()) -> qkeys().
quic_derive_aes128_keys(Secret) ->
    quic_derive_keys_for(acr_quic_crypto:cipher_aes_128_gcm(), Secret).

%% Derive packet keys matching the negotiated TLS 1.3 cipher suite (0x1301 AES-128-GCM or 0x1303 ChaCha20).
% -spec quic_derive_keys_for(integer(), string()) -> qkeys().
quic_derive_keys_for(Cipher, Secret) ->
    Ks = acr_quic_crypto:quic_packet_keys(Cipher, Secret),
    make_qkeys(al_nth(0, Ks), al_nth(1, Ks), al_nth(2, Ks)).

%% RFC 9001 Section 5.2 Initial secrets (client . server) for the client's original DCID.
% -spec quic_initial_secrets(string()) -> {string(), string()}.
quic_initial_secrets(Odcid) ->
    acr_quic_tx:initial_secrets_raw(Odcid).

%% Build a protected 1-RTT short header packet (spin and key phase bits zero).
% -spec quic_protect_short(string(), integer(), integer(), string(), qkeys()) -> string().
quic_protect_short(Dcid, Pn, LargestAcked, Payload, K) ->
    acr_quic_crypto:protect_short_raw(
        Dcid,
        Pn,
        LargestAcked,
        Payload,
        qkeys_key(K),
        qkeys_iv(K),
        qkeys_hp(K)
    ).

%% Build a protected long header packet; ptype 0 is Initial (with token) and 2 is Handshake.
% -spec quic_protect_long(integer(), string(), string(), string(), integer(), integer(), string(), qkeys()) -> string().
quic_protect_long(Ptype, Dcid, Scid, Token, Pn, LargestAcked, Payload, K) ->
    acr_quic_crypto:protect_long_raw(
        Ptype,
        Dcid,
        Scid,
        Token,
        Pn,
        LargestAcked,
        Payload,
        qkeys_key(K),
        qkeys_iv(K),
        qkeys_hp(K)
    ).

%% Parse the invariant and version 1 header fields of the first packet in s; short headers use
%% short-dcid-len. Returns nil for malformed, Retry, 0-RTT-less version mismatches and truncation.
% -spec quic_parse_header(string(), integer()) -> qhdr() | nil.
quic_parse_header(S, ShortDcidLen) ->
    R = parse_hdr_raw(S, ShortDcidLen),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false ->
            make_qhdr(
                hdrraw_long(R),
                hdrraw_ptype(R),
                hdrraw_dcid(R),
                hdrraw_scid(R),
                hdrraw_token(R),
                hdrraw_pnoff(R),
                hdrraw_end(R)
            )
    end.

%% Remove header protection and authenticate the packet; nil on any failure, including nonzero
%% reserved bits after unmasking and a short header Key Phase of 1 (key updates are not implemented).
% -spec quic_unprotect(string(), qhdr(), qkeys(), integer()) -> qpacket() | nil.
quic_unprotect(Pkt, H, K, Largest) ->
    R = acr_quic_crypto:unprotect_raw(
        Pkt,
        qhdr_pnoff(H),
        qhdr_end(H),
        qhdr_long(H),
        qkeys_key(K),
        qkeys_iv(K),
        qkeys_hp(K),
        Largest
    ),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> make_qpacket(al_car(R), al_car(al_cdr(R)), al_cdr(al_cdr(R)))
    end.

%% Header protection removal and AEAD authentication under negotiated suite cs, leaving reserved bits to the caller.
% local
% -spec unprotect_any(integer(), string(), qhdr(), qkeys(), integer()) -> qpacket() | nil.
unprotect_any(Cs, Pkt, H, K, Largest) ->
    R = acr_quic_crypto:unprotect_raw_any_for(
        Cs,
        Pkt,
        qhdr_pnoff(H),
        qhdr_end(H),
        qhdr_long(H),
        qkeys_key(K),
        qkeys_iv(K),
        qkeys_hp(K),
        Largest
    ),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> make_qpacket(al_car(R), al_car(al_cdr(R)), al_cdr(al_cdr(R)))
    end.

make_quicconfig(Seed, Pub, Alpn, DropEvery, IdleMs, MaxData, MaxStreamData, MaxStreams) -> #quicconfig{seed = Seed, pub = Pub, alpn = Alpn, drop_every = DropEvery, idle_ms = IdleMs, max_data = MaxData, max_stream_data = MaxStreamData, max_streams = MaxStreams}.
quicconfig_p(X) -> is_record(X, quicconfig).
quicconfig_seed(#quicconfig{seed = Val}) -> Val.
quicconfig_with_seed(Rec, Val) -> Rec#quicconfig{seed = Val}.
quicconfig_pub(#quicconfig{pub = Val}) -> Val.
quicconfig_with_pub(Rec, Val) -> Rec#quicconfig{pub = Val}.
quicconfig_alpn(#quicconfig{alpn = Val}) -> Val.
quicconfig_with_alpn(Rec, Val) -> Rec#quicconfig{alpn = Val}.
quicconfig_drop_every(#quicconfig{drop_every = Val}) -> Val.
quicconfig_with_drop_every(Rec, Val) -> Rec#quicconfig{drop_every = Val}.
quicconfig_idle_ms(#quicconfig{idle_ms = Val}) -> Val.
quicconfig_with_idle_ms(Rec, Val) -> Rec#quicconfig{idle_ms = Val}.
quicconfig_max_data(#quicconfig{max_data = Val}) -> Val.
quicconfig_with_max_data(Rec, Val) -> Rec#quicconfig{max_data = Val}.
quicconfig_max_stream_data(#quicconfig{max_stream_data = Val}) -> Val.
quicconfig_with_max_stream_data(Rec, Val) -> Rec#quicconfig{max_stream_data = Val}.
quicconfig_max_streams(#quicconfig{max_streams = Val}) -> Val.
quicconfig_with_max_streams(Rec, Val) -> Rec#quicconfig{max_streams = Val}.

%% Unpacked peer stream limit from QuicConfig, clamped safely below 2^30 (0..1073741823).
% local
% -spec cfg_max_streams(quicconfig()) -> integer().
cfg_max_streams(C) ->
    V = quicconfig_max_streams(C),
    case (V >= 0) of
        true -> imin(1073741823, V);
        false -> case ((V =< -1288490188800) andalso (V >= -1560146870271)) of
            true -> (al_wrap((0 - V)) band 1073741823);
            false -> 0
        end
    end.

%% Configured maximum 1-RTT UDP datagram size (1200..1452 bytes; defaults to RFC 9000 Section 14 safe 1200).
% -spec quicconfig_max_dgram(quicconfig()) -> integer().
quicconfig_max_dgram(C) ->
    V = quicconfig_max_streams(C),
    case ((V =< -1288490188800) andalso (V >= -1560146870271)) of
        true -> (al_wrap((0 - V)) bsr 30);
        false -> 1200
    end.

make_quicidentity(Seed, Pub) -> #quicidentity{seed = Seed, pub = Pub}.
quicidentity_p(X) -> is_record(X, quicidentity).
quicidentity_seed(#quicidentity{seed = Val}) -> Val.
quicidentity_with_seed(Rec, Val) -> Rec#quicidentity{seed = Val}.
quicidentity_pub(#quicidentity{pub = Val}) -> Val.
quicidentity_with_pub(Rec, Val) -> Rec#quicidentity{pub = Val}.

make_quicstats(State, Cwnd, Ssthresh, Bif, Sent, Recv, Lost, Retx, Dropped, SrttUs, PeerCode, LocalCode, Streams, Dcid) -> #quicstats{state = State, cwnd = Cwnd, ssthresh = Ssthresh, bif = Bif, sent = Sent, recv = Recv, lost = Lost, retx = Retx, dropped = Dropped, srtt_us = SrttUs, peer_code = PeerCode, local_code = LocalCode, streams = Streams, dcid = Dcid}.
quicstats_p(X) -> is_record(X, quicstats).
quicstats_state(#quicstats{state = Val}) -> Val.
quicstats_with_state(Rec, Val) -> Rec#quicstats{state = Val}.
quicstats_cwnd(#quicstats{cwnd = Val}) -> Val.
quicstats_with_cwnd(Rec, Val) -> Rec#quicstats{cwnd = Val}.
quicstats_ssthresh(#quicstats{ssthresh = Val}) -> Val.
quicstats_with_ssthresh(Rec, Val) -> Rec#quicstats{ssthresh = Val}.
quicstats_bif(#quicstats{bif = Val}) -> Val.
quicstats_with_bif(Rec, Val) -> Rec#quicstats{bif = Val}.
quicstats_sent(#quicstats{sent = Val}) -> Val.
quicstats_with_sent(Rec, Val) -> Rec#quicstats{sent = Val}.
quicstats_recv(#quicstats{recv = Val}) -> Val.
quicstats_with_recv(Rec, Val) -> Rec#quicstats{recv = Val}.
quicstats_lost(#quicstats{lost = Val}) -> Val.
quicstats_with_lost(Rec, Val) -> Rec#quicstats{lost = Val}.
quicstats_retx(#quicstats{retx = Val}) -> Val.
quicstats_with_retx(Rec, Val) -> Rec#quicstats{retx = Val}.
quicstats_dropped(#quicstats{dropped = Val}) -> Val.
quicstats_with_dropped(Rec, Val) -> Rec#quicstats{dropped = Val}.
quicstats_srtt_us(#quicstats{srtt_us = Val}) -> Val.
quicstats_with_srtt_us(Rec, Val) -> Rec#quicstats{srtt_us = Val}.
quicstats_peer_code(#quicstats{peer_code = Val}) -> Val.
quicstats_with_peer_code(Rec, Val) -> Rec#quicstats{peer_code = Val}.
quicstats_local_code(#quicstats{local_code = Val}) -> Val.
quicstats_with_local_code(Rec, Val) -> Rec#quicstats{local_code = Val}.
quicstats_streams(#quicstats{streams = Val}) -> Val.
quicstats_with_streams(Rec, Val) -> Rec#quicstats{streams = Val}.
quicstats_dcid(#quicstats{dcid = Val}) -> Val.
quicstats_with_dcid(Rec, Val) -> Rec#quicstats{dcid = Val}.

make_quicconn(Pid, Client) -> #quicconn{pid = Pid, client = Client}.
quicconn_p(X) -> is_record(X, quicconn).
quicconn_pid(#quicconn{pid = Val}) -> Val.
quicconn_with_pid(Rec, Val) -> Rec#quicconn{pid = Val}.
quicconn_client(#quicconn{client = Val}) -> Val.
quicconn_with_client(Rec, Val) -> Rec#quicconn{client = Val}.

make_quiclistener(Pid, Port, Fd) -> #quiclistener{pid = Pid, port = Port, fd = Fd}.
quiclistener_p(X) -> is_record(X, quiclistener).
quiclistener_pid(#quiclistener{pid = Val}) -> Val.
quiclistener_with_pid(Rec, Val) -> Rec#quiclistener{pid = Val}.
quiclistener_port(#quiclistener{port = Val}) -> Val.
quiclistener_with_port(Rec, Val) -> Rec#quiclistener{port = Val}.
quiclistener_fd(#quiclistener{fd = Val}) -> Val.
quiclistener_with_fd(Rec, Val) -> Rec#quiclistener{fd = Val}.

%% Create a fresh server identity from the kernel CSPRNG.
% !caps: !fs-ro
% -spec quic_new_identity() -> quicidentity().
quic_new_identity() ->
    Cert = acr_tls:acr_tls_self_signed_cert(),
    Pub = acr_tls:acr_tls_cert_pubkey(al_car(Cert)),
    case (Pub =:= nil orelse Pub =:= []) of
        true -> error("acr_quic: identity generation failed");
        false -> make_quicidentity(al_cdr(Cert), Pub)
    end.

%% Server configuration with defaults (30 s idle, 1 MiB connection / 256 KiB stream windows).
% -spec quic_server_config(quicidentity(), string()) -> quicconfig().
quic_server_config(Id, Alpn) ->
    make_quicconfig(quicidentity_seed(Id), quicidentity_pub(Id), Alpn, 0, 30000, 1048576, 262144, 100).

%% Client configuration pinning the server Ed25519 key (pin "" accepts any authenticated key).
% -spec quic_client_config(string(), string()) -> quicconfig().
quic_client_config(Pin, Alpn) ->
    make_quicconfig("", Pin, Alpn, 0, 30000, 1048576, 262144, 100).

%% Enable deterministic simulated loss of every nth outbound 1-RTT ack-eliciting packet.
% -spec quic_config_with_drop(quicconfig(), integer()) -> quicconfig().
quic_config_with_drop(C, N) ->
    quicconfig_with_drop_every(C, N).

%% Override the advertised connection and per-stream receive windows.
% -spec quic_config_with_windows(quicconfig(), integer(), integer()) -> quicconfig().
quic_config_with_windows(C, MaxData, MaxStreamData) ->
    quicconfig_with_max_stream_data(quicconfig_with_max_data(C, MaxData), MaxStreamData).

%% Opt into a larger validated 1-RTT datagram size (clamped to 1200..1452 bytes).
% -spec quic_config_with_max_datagram(quicconfig(), integer()) -> quicconfig().
quic_config_with_max_datagram(C, N) ->
    quicconfig_with_max_streams(
        C,
        al_wrap((0 - (cfg_max_streams(C) bor al_wrap((imax(1200, imin(1452, N)) bsl 30)))))
    ).

make_qspace(NextPn, LargestRx, RxRanges, RxFloor, AckPending, LargestAcked, Sent, Pending, CryptoTx, CryptoRx, CryptoRxOff, CryptoBuf, Tx, Rx) -> #qspace{next_pn = NextPn, largest_rx = LargestRx, rx_ranges = RxRanges, rx_floor = RxFloor, ack_pending = AckPending, largest_acked = LargestAcked, sent = Sent, pending = Pending, crypto_tx = CryptoTx, crypto_rx = CryptoRx, crypto_rx_off = CryptoRxOff, crypto_buf = CryptoBuf, tx = Tx, rx = Rx}.
qspace_p(X) -> is_record(X, qspace).
qspace_next_pn(#qspace{next_pn = Val}) -> Val.
qspace_with_next_pn(Rec, Val) -> Rec#qspace{next_pn = Val}.
qspace_largest_rx(#qspace{largest_rx = Val}) -> Val.
qspace_with_largest_rx(Rec, Val) -> Rec#qspace{largest_rx = Val}.
qspace_rx_ranges(#qspace{rx_ranges = Val}) -> Val.
qspace_with_rx_ranges(Rec, Val) -> Rec#qspace{rx_ranges = Val}.
qspace_rx_floor(#qspace{rx_floor = Val}) -> Val.
qspace_with_rx_floor(Rec, Val) -> Rec#qspace{rx_floor = Val}.
qspace_ack_pending(#qspace{ack_pending = Val}) -> Val.
qspace_with_ack_pending(Rec, Val) -> Rec#qspace{ack_pending = Val}.
qspace_largest_acked(#qspace{largest_acked = Val}) -> Val.
qspace_with_largest_acked(Rec, Val) -> Rec#qspace{largest_acked = Val}.
qspace_sent(#qspace{sent = Val}) -> Val.
qspace_with_sent(Rec, Val) -> Rec#qspace{sent = Val}.
qspace_pending(#qspace{pending = Val}) -> Val.
qspace_with_pending(Rec, Val) -> Rec#qspace{pending = Val}.
qspace_crypto_tx(#qspace{crypto_tx = Val}) -> Val.
qspace_with_crypto_tx(Rec, Val) -> Rec#qspace{crypto_tx = Val}.
qspace_crypto_rx(#qspace{crypto_rx = Val}) -> Val.
qspace_with_crypto_rx(Rec, Val) -> Rec#qspace{crypto_rx = Val}.
qspace_crypto_rx_off(#qspace{crypto_rx_off = Val}) -> Val.
qspace_with_crypto_rx_off(Rec, Val) -> Rec#qspace{crypto_rx_off = Val}.
qspace_crypto_buf(#qspace{crypto_buf = Val}) -> Val.
qspace_with_crypto_buf(Rec, Val) -> Rec#qspace{crypto_buf = Val}.
qspace_tx(#qspace{tx = Val}) -> Val.
qspace_with_tx(Rec, Val) -> Rec#qspace{tx = Val}.
qspace_rx(#qspace{rx = Val}) -> Val.
qspace_with_rx(Rec, Val) -> Rec#qspace{rx = Val}.

make_qpend(Reply, Tag, Sid, Deadline, Rpc) -> #qpend{reply = Reply, tag = Tag, sid = Sid, deadline = Deadline, rpc = Rpc}.
qpend_p(X) -> is_record(X, qpend).
qpend_reply(#qpend{reply = Val}) -> Val.
qpend_with_reply(Rec, Val) -> Rec#qpend{reply = Val}.
qpend_tag(#qpend{tag = Val}) -> Val.
qpend_with_tag(Rec, Val) -> Rec#qpend{tag = Val}.
qpend_sid(#qpend{sid = Val}) -> Val.
qpend_with_sid(Rec, Val) -> Rec#qpend{sid = Val}.
qpend_deadline(#qpend{deadline = Val}) -> Val.
qpend_with_deadline(Rec, Val) -> Rec#qpend{deadline = Val}.
qpend_rpc(#qpend{rpc = Val}) -> Val.
qpend_with_rpc(Rec, Val) -> Rec#qpend{rpc = Val}.

make_qconn(Client, Fd, Ip, Port, Dcid, Scid, Odcid, Cfg, State, Sp0, Sp1, Sp2, Streams, Sendq, NewStreams, Flow, Cc, Cnt, Hs, Reads, Accepts, Readys, Endpoint, Early, LastRx, ErrCode, ErrReason, PeerCode, LocalCode, CloseReq, CloseCode, CloseReason, CloseDgram, CloseResends, CloseDue, Linger, Discard, Announced, Born, RxBytes, TxBytes, Validated, PathResps, Path, Cids, Rd, Ku, KuPrevExp, Gso, AppGoaway) -> #qconn{client = Client, fd = Fd, ip = Ip, port = Port, dcid = Dcid, scid = Scid, odcid = Odcid, cfg = Cfg, state = State, sp0 = Sp0, sp1 = Sp1, sp2 = Sp2, streams = Streams, sendq = Sendq, new_streams = NewStreams, flow = Flow, cc = Cc, cnt = Cnt, hs = Hs, reads = Reads, accepts = Accepts, readys = Readys, endpoint = Endpoint, early = Early, last_rx = LastRx, err_code = ErrCode, err_reason = ErrReason, peer_code = PeerCode, local_code = LocalCode, close_req = CloseReq, close_code = CloseCode, close_reason = CloseReason, close_dgram = CloseDgram, close_resends = CloseResends, close_due = CloseDue, linger = Linger, discard = Discard, announced = Announced, born = Born, rx_bytes = RxBytes, tx_bytes = TxBytes, validated = Validated, path_resps = PathResps, path = Path, cids = Cids, rd = Rd, ku = Ku, ku_prev_exp = KuPrevExp, gso = Gso, app_goaway = AppGoaway}.
qconn_p(X) -> is_record(X, qconn).
qconn_client(#qconn{client = Val}) -> Val.
qconn_with_client(Rec, Val) -> Rec#qconn{client = Val}.
qconn_fd(#qconn{fd = Val}) -> Val.
qconn_with_fd(Rec, Val) -> Rec#qconn{fd = Val}.
qconn_ip(#qconn{ip = Val}) -> Val.
qconn_with_ip(Rec, Val) -> Rec#qconn{ip = Val}.
qconn_port(#qconn{port = Val}) -> Val.
qconn_with_port(Rec, Val) -> Rec#qconn{port = Val}.
qconn_dcid(#qconn{dcid = Val}) -> Val.
qconn_with_dcid(Rec, Val) -> Rec#qconn{dcid = Val}.
qconn_scid(#qconn{scid = Val}) -> Val.
qconn_with_scid(Rec, Val) -> Rec#qconn{scid = Val}.
qconn_odcid(#qconn{odcid = Val}) -> Val.
qconn_with_odcid(Rec, Val) -> Rec#qconn{odcid = Val}.
qconn_cfg(#qconn{cfg = Val}) -> Val.
qconn_with_cfg(Rec, Val) -> Rec#qconn{cfg = Val}.
qconn_state(#qconn{state = Val}) -> Val.
qconn_with_state(Rec, Val) -> Rec#qconn{state = Val}.
qconn_sp0(#qconn{sp0 = Val}) -> Val.
qconn_with_sp0(Rec, Val) -> Rec#qconn{sp0 = Val}.
qconn_sp1(#qconn{sp1 = Val}) -> Val.
qconn_with_sp1(Rec, Val) -> Rec#qconn{sp1 = Val}.
qconn_sp2(#qconn{sp2 = Val}) -> Val.
qconn_with_sp2(Rec, Val) -> Rec#qconn{sp2 = Val}.
qconn_streams(#qconn{streams = Val}) -> Val.
qconn_with_streams(Rec, Val) -> Rec#qconn{streams = Val}.
qconn_sendq(#qconn{sendq = Val}) -> Val.
qconn_with_sendq(Rec, Val) -> Rec#qconn{sendq = Val}.
qconn_new_streams(#qconn{new_streams = Val}) -> Val.
qconn_with_new_streams(Rec, Val) -> Rec#qconn{new_streams = Val}.
qconn_flow(#qconn{flow = Val}) -> Val.
qconn_with_flow(Rec, Val) -> Rec#qconn{flow = Val}.
qconn_cc(#qconn{cc = Val}) -> Val.
qconn_with_cc(Rec, Val) -> Rec#qconn{cc = Val}.
qconn_cnt(#qconn{cnt = Val}) -> Val.
qconn_with_cnt(Rec, Val) -> Rec#qconn{cnt = Val}.
qconn_hs(#qconn{hs = Val}) -> Val.
qconn_with_hs(Rec, Val) -> Rec#qconn{hs = Val}.
qconn_reads(#qconn{reads = Val}) -> Val.
qconn_with_reads(Rec, Val) -> Rec#qconn{reads = Val}.
qconn_accepts(#qconn{accepts = Val}) -> Val.
qconn_with_accepts(Rec, Val) -> Rec#qconn{accepts = Val}.
qconn_readys(#qconn{readys = Val}) -> Val.
qconn_with_readys(Rec, Val) -> Rec#qconn{readys = Val}.
qconn_endpoint(#qconn{endpoint = Val}) -> Val.
qconn_with_endpoint(Rec, Val) -> Rec#qconn{endpoint = Val}.
qconn_early(#qconn{early = Val}) -> Val.
qconn_with_early(Rec, Val) -> Rec#qconn{early = Val}.
qconn_last_rx(#qconn{last_rx = Val}) -> Val.
qconn_with_last_rx(Rec, Val) -> Rec#qconn{last_rx = Val}.
qconn_err_code(#qconn{err_code = Val}) -> Val.
qconn_with_err_code(Rec, Val) -> Rec#qconn{err_code = Val}.
qconn_err_reason(#qconn{err_reason = Val}) -> Val.
qconn_with_err_reason(Rec, Val) -> Rec#qconn{err_reason = Val}.
qconn_peer_code(#qconn{peer_code = Val}) -> Val.
qconn_with_peer_code(Rec, Val) -> Rec#qconn{peer_code = Val}.
qconn_local_code(#qconn{local_code = Val}) -> Val.
qconn_with_local_code(Rec, Val) -> Rec#qconn{local_code = Val}.
qconn_close_req(#qconn{close_req = Val}) -> Val.
qconn_with_close_req(Rec, Val) -> Rec#qconn{close_req = Val}.
qconn_close_code(#qconn{close_code = Val}) -> Val.
qconn_with_close_code(Rec, Val) -> Rec#qconn{close_code = Val}.
qconn_close_reason(#qconn{close_reason = Val}) -> Val.
qconn_with_close_reason(Rec, Val) -> Rec#qconn{close_reason = Val}.
qconn_close_dgram(#qconn{close_dgram = Val}) -> Val.
qconn_with_close_dgram(Rec, Val) -> Rec#qconn{close_dgram = Val}.
qconn_close_resends(#qconn{close_resends = Val}) -> Val.
qconn_with_close_resends(Rec, Val) -> Rec#qconn{close_resends = Val}.
qconn_close_due(#qconn{close_due = Val}) -> Val.
qconn_with_close_due(Rec, Val) -> Rec#qconn{close_due = Val}.
qconn_linger(#qconn{linger = Val}) -> Val.
qconn_with_linger(Rec, Val) -> Rec#qconn{linger = Val}.
qconn_discard(#qconn{discard = Val}) -> Val.
qconn_with_discard(Rec, Val) -> Rec#qconn{discard = Val}.
qconn_announced(#qconn{announced = Val}) -> Val.
qconn_with_announced(Rec, Val) -> Rec#qconn{announced = Val}.
qconn_born(#qconn{born = Val}) -> Val.
qconn_with_born(Rec, Val) -> Rec#qconn{born = Val}.
qconn_rx_bytes(#qconn{rx_bytes = Val}) -> Val.
qconn_with_rx_bytes(Rec, Val) -> Rec#qconn{rx_bytes = Val}.
qconn_tx_bytes(#qconn{tx_bytes = Val}) -> Val.
qconn_with_tx_bytes(Rec, Val) -> Rec#qconn{tx_bytes = Val}.
qconn_validated(#qconn{validated = Val}) -> Val.
qconn_with_validated(Rec, Val) -> Rec#qconn{validated = Val}.
qconn_path_resps(#qconn{path_resps = Val}) -> Val.
qconn_with_path_resps(Rec, Val) -> Rec#qconn{path_resps = Val}.
qconn_path(#qconn{path = Val}) -> Val.
qconn_with_path(Rec, Val) -> Rec#qconn{path = Val}.
qconn_cids(#qconn{cids = Val}) -> Val.
qconn_with_cids(Rec, Val) -> Rec#qconn{cids = Val}.
qconn_rd(#qconn{rd = Val}) -> Val.
qconn_with_rd(Rec, Val) -> Rec#qconn{rd = Val}.
qconn_ku(#qconn{ku = Val}) -> Val.
qconn_with_ku(Rec, Val) -> Rec#qconn{ku = Val}.
qconn_ku_prev_exp(#qconn{ku_prev_exp = Val}) -> Val.
qconn_with_ku_prev_exp(Rec, Val) -> Rec#qconn{ku_prev_exp = Val}.
qconn_gso(#qconn{gso = Val}) -> Val.
qconn_with_gso(Rec, Val) -> Rec#qconn{gso = Val}.
qconn_app_goaway(#qconn{app_goaway = Val}) -> Val.
qconn_with_app_goaway(Rec, Val) -> Rec#qconn{app_goaway = Val}.

%% True when space i has active send keys (1-RTT reads live SecretSlots from qconn-ku).
% local
% -spec space_tx_ok(qconn(), integer()) -> boolean().
space_tx_ok(C, I) ->
    case (I =:= 2) of
        true -> acr_quic_tx:sku_live_p(qconn_ku(C));
        false -> keys_ok(qspace_tx(cspace(C, I)))
    end.

%% Fresh packet number space with the given keys.
% local
% -spec new_space(qkeys(), qkeys()) -> qspace().
new_space(Tx, Rx) ->
    make_qspace(0, -1, nil, 0, nil, -1, sntip(), nil, 0, cktip(), 0, "", Tx, Rx).

%% Build connection state; RFC 9001 Initial keys (AES-128-GCM) come from the client's original DCID.
% local
% -spec new_conn(boolean(), integer(), string(), integer(), string(), string(), string(), quicconfig(), string(), integer(), pid() | nil, integer(), boolean(), pid() | nil) -> qconn().
new_conn(Client, Fd, Ip, Port, Dcid, Scid, Odcid, Cfg, Seed, Now, Endpoint, CipherPref, NoMig, Rd) ->
    Secs = quic_initial_secrets(Odcid),
    Ck = quic_derive_aes128_keys(al_car(Secs)),
    Sk = quic_derive_aes128_keys(al_cdr(Secs)),
    Priv = seed_bytes(Seed, "x25519"),
    Ms = cfg_max_streams(Cfg),
    Flow = make_qflow(
        0,
        0,
        quicconfig_max_data(Cfg),
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        Ms,
        Ms,
        0,
        0,
        2,
        nil,
        NoMig,
        1200
    ),
    Hs = make_qhs(
        Priv,
        acr_tls:x25519_base(Priv),
        seed_bytes(Seed, "random"),
        "",
        "",
        "",
        "",
        "",
        case al_truthy(Client) of
            true -> 0;
            false -> 10
        end,
        acr_quic_crypto:cipher_aes_128_gcm(),
        CipherPref
    ),
    make_qconn(
        Client,
        Fd,
        Ip,
        Port,
        Dcid,
        Scid,
        Odcid,
        Cfg,
        0,
        case al_truthy(Client) of
            true -> new_space(Ck, Sk);
            false -> new_space(Sk, Ck)
        end,
        new_space(no_keys(), no_keys()),
        new_space(no_keys(), no_keys()),
        #{},
        nil,
        nil,
        Flow,
        acr_quic_cc:cubic_new_cong(),
        make_qcnt(0, 0, 0, 0, 0, 0),
        Hs,
        nil,
        nil,
        nil,
        Endpoint,
        nil,
        Now,
        -1,
        "",
        -1,
        -1,
        nil,
        0,
        "",
        "",
        0,
        nil,
        0,
        0,
        nil,
        Now,
        0,
        0,
        Client,
        0,
        acr_quic_cc:empty_path(seed_bytes(Seed, "path-secret")),
        acr_quic_cc:cids_init(Scid),
        Rd,
        acr_quic_tx:sku_empty(),
        -1,
        acr_quic_tx:make_qgso(true, nil, 0, 0),
        -1
    ).

%% Space i of the connection (0 Initial, 1 Handshake, 2 application).
% local
% -spec cspace(qconn(), integer()) -> qspace().
cspace(C, I) ->
    case (I =:= 0) of
        true -> qconn_sp0(C);
        false -> case (I =:= 1) of
            true -> qconn_sp1(C);
            false -> qconn_sp2(C)
        end
    end.

%% Replace space i.
% local
% -spec cset(qconn(), integer(), qspace()) -> qconn().
cset(C, I, Sp) ->
    case (I =:= 0) of
        true -> qconn_with_sp0(C, Sp);
        false -> case (I =:= 1) of
            true -> qconn_with_sp1(C, Sp);
            false -> qconn_with_sp2(C, Sp)
        end
    end.

%% Record the first fatal error; the connection step closes with this transport error code.
% local
% -spec fail(qconn(), integer(), string()) -> qconn().
fail(C, Code, Reason) ->
    case (qconn_err_code(C) >= 0) of
        true -> C;
        false -> qconn_with_err_reason(qconn_with_err_code(C, Code), Reason)
    end.

%% True once the connection stopped processing packets.
% local
% -spec conn_done(qconn()) -> boolean().
conn_done(C) ->
    ((qconn_err_code(C) >= 0) orelse (qconn_state(C) >= 2)).

%% True when n more bytes may be sent: a server whose client address is not yet validated may send
%% at most three times the bytes it received (RFC 9000 Section 8.1).
% local
% -spec amp_ok(qconn(), integer()) -> boolean().
amp_ok(C, N) ->
    case qconn_validated(C) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((N >= 0) andalso
                (fx_sat_add(imax(0, qconn_tx_bytes(C)), N) =< fx_sat_mul_pos(3, imax(0, qconn_rx_bytes(C)))))
    end.

%% Account n transmitted bytes against the anti-amplification budget (no-op once address is validated).
% local
% -spec add_tx(qconn(), integer()) -> qconn().
add_tx(C, N) ->
    case al_truthy(qconn_validated(C)) of
        true -> C;
        false -> qconn_with_tx_bytes(C, fx_sat_add(imax(0, qconn_tx_bytes(C)), imax(0, N)))
    end.

%% Server handshake deadline: an unestablished server connection is dropped after 5 s (or the idle
%% timeout when shorter) so unauthenticated Initials cannot pin connection slots.
% local
% -spec hs_timeout_ns(qconn()) -> integer().
hs_timeout_ns(C) ->
    al_wrap((imin(5000, imax(0, quicconfig_idle_ms(qconn_cfg(C)))) * 1000000)).

%% Append a control frame to space i.
% local
% -spec queue_frame(qconn(), integer(), qframe()) -> qconn().
queue_frame(C, I, F) ->
    Sp = cspace(C, I),
    cset(C, I, qspace_with_pending(Sp, (qspace_pending(Sp) ++ [F]))).

%% Split handshake bytes into CRYPTO frames of at most 900 bytes.
% local
% -spec crypto_frames(string(), integer(), integer(), list(qframe())) -> list(qframe()).
crypto_frames(Data, Off, Pos, Acc) ->
    case (Pos >= al_len(Data)) of
        true -> lists:reverse(Acc);
        false ->
            N = imin(900, al_wrap((al_len(Data) - Pos))),
            crypto_frames(
                Data,
                Off,
                al_wrap((Pos + N)),
                al_cons({fcrypto, al_wrap((Off + Pos)), al_sub(Data, Pos, al_wrap((Pos + N)))}, Acc)
            )
    end.

%% Queue handshake bytes on the CRYPTO stream of space i.
% local
% -spec queue_crypto(qconn(), integer(), string()) -> qconn().
queue_crypto(C, I, Data) ->
    Sp = cspace(C, I),
    Fs = crypto_frames(Data, qspace_crypto_tx(Sp), 0, nil),
    cset(
        C,
        I,
        qspace_with_crypto_tx(
            qspace_with_pending(Sp, (qspace_pending(Sp) ++ Fs)),
            al_wrap((qspace_crypto_tx(Sp) + al_len(Data)))
        )
    ).

%% Install traffic keys for space i.
% local
% -spec install_keys(qconn(), integer(), qkeys(), qkeys()) -> qconn().
install_keys(C, I, Tx, Rx) ->
    cset(C, I, qspace_with_rx(qspace_with_tx(cspace(C, I), Tx), Rx)).

%% Discard space i (RFC 9001 Section 4.9): drop keys, queued frames and in-flight accounting.
% local
% -spec discard_space(qconn(), integer()) -> qconn().
discard_space(C, I) ->
    Sp = cspace(C, I),
    Sent = qspace_sent(Sp),
    Cc = qconn_cc(C),
    Freed = sent_bytes(sn_all(Sent, nil), 0),
    qconn_with_cc(
        cset(
            C,
            I,
            qspace_with_ack_pending(
                qspace_with_pending(
                    qspace_with_sent(qspace_with_rx(qspace_with_tx(Sp, no_keys()), no_keys()), sntip()),
                    nil
                ),
                nil
            )
        ),
        qcong_with_bif(Cc, imax(0, al_wrap((qcong_bif(Cc) - Freed))))
    ).

%% Record pn in the received ranges (keeping the 32 most recent) and raise the replay floor past evicted ranges.
% -spec quic_pn_window_add(list({integer(), integer()}), integer(), integer()) -> {list({integer(), integer()}), integer()}.
quic_pn_window_add(Rs, Floor, Pn) ->
    pn_window_add(Rs, Floor, Pn).

%% True when pn must be ignored: already received or below the replay floor (RFC 9000 Section 12.3).
% -spec quic_pn_window_dup(list({integer(), integer()}), integer(), integer()) -> boolean().
quic_pn_window_dup(Rs, Floor, Pn) ->
    pn_window_dup(Rs, Floor, Pn).

%% Our RFC 9000 Section 18 transport parameters (the server also echoes original_destination_connection_id).
% local
% -spec encode_tp(qconn()) -> string().
encode_tp(C) ->
    Cfg = qconn_cfg(C),
    encode_tp_raw(
        qconn_client(C),
        qconn_odcid(C),
        qconn_scid(C),
        quicconfig_idle_ms(Cfg),
        quicconfig_max_data(Cfg),
        quicconfig_max_stream_data(Cfg),
        cfg_max_streams(Cfg),
        qflow_local_no_mig(qconn_flow(C))
    ).

%% Start the client handshake by queueing a standard RFC 8446 TLS 1.3 ClientHello in the Initial space.
% local
% -spec client_start(qconn()) -> qconn().
client_start(C) ->
    Hs = qconn_hs(C),
    Ch = acr_quic_crypto:quic_build_ch(
        qhs_random(Hs),
        qhs_priv(Hs),
        quicconfig_alpn(qconn_cfg(C)),
        encode_tp(C),
        qhs_cipher_pref(Hs)
    ),
    queue_crypto(qconn_with_hs(C, qhs_with_transcript(Hs, Ch)), 0, Ch).

%% Queue NEW_CONNECTION_ID frames for newly minted local spare CIDs.
% local
% -spec queue_new_cids(qconn(), list({integer(), {string(), string()}})) -> qconn().
queue_new_cids(C, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> C;
        false ->
            E = al_car(Xs),
            queue_new_cids(
                queue_frame(C, 2, {fnewconnid, al_car(E), 0, al_car(al_cdr(E)), al_cdr(al_cdr(E))}),
                al_cdr(Xs)
            )
    end.

%% Server: once client Finished passes, queue HANDSHAKE_DONE and spare NEW_CONNECTION_IDs.
% local
% -spec srv_finish_est(qconn()) -> qconn().
srv_finish_est(C) ->
    C1 = queue_frame(C, 2, {fhandshakedone}),
    N = imin(2, imax(0, al_wrap((qflow_peer_acl(qconn_flow(C1)) - 1)))),
    R = acr_quic_cc:cids_issue_local(qconn_cids(C1), acr_quic_cc:qpath_secret(qconn_path(C1)), N),
    queue_new_cids(qconn_with_cids(C1, al_car(R)), al_cdr(R)).

%% Dispatch one complete handshake message via lib/acr_quic_tx.aln and apply its keys/crypto output.
% local
% -spec hs_msg(qconn(), integer(), integer(), string(), string()) -> qconn().
hs_msg(C, I, Mt, Body, Raw) ->
    Cfg = qconn_cfg(C),
    R = acr_quic_tx:hs_step_msg(
        qconn_client(C),
        I,
        Mt,
        qconn_hs(C),
        qconn_flow(C),
        quicconfig_alpn(Cfg),
        quicconfig_seed(Cfg),
        quicconfig_pub(Cfg),
        qconn_dcid(C),
        qconn_odcid(C),
        encode_tp(C),
        Body,
        Raw
    ),
    case (acr_quic_tx:hsstepres_err(R) >= 0) of
        true -> fail(C, acr_quic_tx:hsstepres_err(R), acr_quic_tx:hsstepres_reason(R));
        false ->
            Hs2 = acr_quic_tx:hsstepres_hs(R),
            Cipher = qhs_cipher(Hs2),
            C1 = qconn_with_flow(qconn_with_hs(C, Hs2), acr_quic_tx:hsstepres_flow(R)),
            C2 = case (al_len(acr_quic_tx:hsstepres_c0(R)) > 0) of
                true -> queue_crypto(C1, 0, acr_quic_tx:hsstepres_c0(R));
                false -> C1
            end,
            C3 = case (al_len(acr_quic_tx:hsstepres_hs_tx(R)) > 0) of
                true ->
                    install_keys(
                        C2,
                        1,
                        quic_derive_keys_for(Cipher, acr_quic_tx:hsstepres_hs_tx(R)),
                        quic_derive_keys_for(Cipher, acr_quic_tx:hsstepres_hs_rx(R))
                    );
                false -> C2
            end,
            C4 = case (al_len(acr_quic_tx:hsstepres_c1(R)) > 0) of
                true -> queue_crypto(C3, 1, acr_quic_tx:hsstepres_c1(R));
                false -> C3
            end,
            C5 = case (al_len(acr_quic_tx:hsstepres_ap_tx(R)) > 0) of
                true ->
                    _Old = acr_quic_tx:sku_wipe_bang(qconn_ku(C4)),
                    qconn_with_ku(
                        C4,
                        acr_quic_tx:sku_init(Cipher, acr_quic_tx:hsstepres_ap_tx(R), acr_quic_tx:hsstepres_ap_rx(R))
                    );
                false -> C4
            end,
            C6 = case (al_truthy(acr_quic_tx:hsstepres_est(R)) andalso (not al_truthy(qconn_client(C5)))) of
                true -> srv_finish_est(C5);
                false -> C5
            end,
            C7 = case al_truthy(acr_quic_tx:hsstepres_est(R)) of
                true -> qconn_with_state(C6, 1);
                false -> C6
            end,
            case (acr_quic_tx:hsstepres_discard(R) > 0) of
                true -> qconn_with_discard(C7, (qconn_discard(C7) bor acr_quic_tx:hsstepres_discard(R)));
                false -> C7
            end
    end.

%% Parse and dispatch every complete handshake message buffered in space i.
% local
% -spec hs_drive(qconn(), integer()) -> qconn().
hs_drive(C, I) ->
    Sp = cspace(C, I),
    Buf = qspace_crypto_buf(Sp),
    case ((al_len(Buf) < 4) orelse al_truthy(conn_done(C))) of
        true -> C;
        false ->
            Mlen = rd24(Buf, 1),
            case (Mlen > 16384) of
                true -> fail(C, 306, "handshake message too large");
                false -> case (al_wrap((4 + Mlen)) > al_len(Buf)) of
                    true -> C;
                    false -> Raw = al_sub(Buf, 0, al_wrap((4 + Mlen))),
                    C1 = cset(C, I, qspace_with_crypto_buf(Sp, al_sub(Buf, al_wrap((4 + Mlen)), al_len(Buf)))),
                    hs_drive(hs_msg(C1, I, al_at(Raw, 0), al_sub(Raw, 4, al_len(Raw)), Raw), I)
                end
            end
    end.

%% Reassemble CRYPTO data in space i and run the handshake on any newly contiguous bytes.
% local
% -spec on_crypto(qconn(), integer(), integer(), string()) -> qconn().
on_crypto(C, I, Off, D) ->
    Sp = cspace(C, I),
    Rxo = qspace_crypto_rx_off(Sp),
    case (Off < 0) of
        true -> fail(C, 7, "negative CRYPTO offset");
        false -> case (Off > al_wrap((al_wrap((Rxo + 65536)) - al_len(D)))) of
            true -> fail(C, 13, "CRYPTO buffer exceeded");
            false -> case (Off =< al_wrap((Rxo - al_len(D)))) of
                true -> C;
                false -> Ins = reasm_insert(qspace_crypto_rx(Sp), Rxo, Off, D, crypto_chunk_cap()),
                case (not al_truthy(rxins_ok(Ins))) of
                    true -> fail(C, 13, "too many CRYPTO fragments");
                    false ->
                        Sp2 = qspace_with_crypto_buf(
                            qspace_with_crypto_rx_off(qspace_with_crypto_rx(Sp, rxins_chunks(Ins)), rxins_off(Ins)),
                            bytes_concat(al_cons(qspace_crypto_buf(Sp), rxins_data(Ins)))
                        ),
                        hs_drive(cset(C, I, Sp2), I)
                end
            end
        end
    end.

%% Keep only frames worth retransmitting (ACK, PADDING, CLOSE and PATH_RESPONSE are regenerated).
% local
% -spec retx_frames(list(qframe()), list(qframe())) -> list(qframe()).
retx_frames(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            retx_frames(
                al_cdr(Fs),
                case al_car(Fs) of
                    {fack, _, _} -> Acc;
                    {fpadding, _} -> Acc;
                    {fconnclose, _, _, _, _} -> Acc;
                    {fpathresponse, _} -> Acc;
                    F -> al_cons(F, Acc)
                end
            )
    end.

%% Drop retransmissions of STREAM data for streams that were reset or garbage collected after FIN.
% local
% -spec live_frames(qconn(), list(qframe()), list(qframe())) -> list(qframe()).
live_frames(C, Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fs),
            Dead = case F of
                {fstream, Sid, _, _, _} -> case maps:is_key(Sid, qconn_streams(C)) of
                    true ->
                        qstream_tx_reset(maps:get(Sid, qconn_streams(C), nil));
                    false -> nil
                end;
                _ -> nil
            end,
            live_frames(
                C,
                al_cdr(Fs),
                case al_truthy(Dead) of
                    true -> Acc;
                    false -> al_cons(F, Acc)
                end
            )
    end.

%% Requeue the retransmittable frames of a lost packet ahead of other queued frames in space i.
% local
% -spec requeue(qconn(), integer(), qsent(qframe())) -> qconn().
requeue(C, I, P) ->
    Fs = live_frames(C, retx_frames(qsent_frames(P), nil), nil),
    Sp = cspace(C, I),
    Cnt = qconn_cnt(C),
    qconn_with_cnt(
        cset(C, I, qspace_with_pending(Sp, (Fs ++ qspace_pending(Sp)))),
        qcnt_with_retx(Cnt, al_wrap((qcnt_retx(Cnt) + al_len(Fs))))
    ).

%% Declare packets lost: release in-flight bytes, requeue their frames and react once to congestion.
% local
% -spec declare_lost(qconn(), integer(), list(qsent(qframe())), integer(), integer()) -> qconn().
declare_lost(C, I, Ps, Latest, Now) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> qconn_with_cc(C, acr_quic_cc:cubic_on_loss(qconn_cc(C), Latest, Now));
        false ->
            Sp = cspace(C, I),
            P = al_car(Ps),
            C1 = cset(C, I, qspace_with_sent(Sp, sn_del(qspace_sent(Sp), qsent_pn(P)))),
            Cc = qconn_cc(C1),
            Cnt = qconn_cnt(C1),
            C2 = qconn_with_cnt(
                qconn_with_cc(C1, qcong_with_bif(Cc, imax(0, al_wrap((qcong_bif(Cc) - qsent_size(P)))))),
                qcnt_with_lost(Cnt, al_wrap((qcnt_lost(Cnt) + 1)))
            ),
            declare_lost(requeue(C2, I, P), I, al_cdr(Ps), imax(Latest, qsent_time(P)), Now)
    end.

%% In-flight packets of space i numbered below its largest acknowledged packet, descending.
% local
% -spec below_largest_acked(qspace()) -> list().
below_largest_acked(Sp) ->
    Result_1 = sn_range_desc(qspace_sent(Sp), -1, al_wrap((qspace_largest_acked(Sp) - 1)), nil),
    al_assert(al_truthy(qsent(qframe)), "ensures"),
    Result_1.

%% Run packet- and time-threshold loss detection on space i.
% local
% -spec detect_loss(qconn(), integer(), integer()) -> qconn().
detect_loss(C, I, Now) ->
    Sp = cspace(C, I),
    La = qspace_largest_acked(Sp),
    case (La < 0) of
        true -> C;
        false ->
            Lost = lost_packets(below_largest_acked(Sp), La, al_wrap((Now - loss_delay(qconn_cc(C)))), nil),
            case (Lost =:= nil orelse Lost =:= []) of
                true -> C;
                false -> declare_lost(C, I, Lost, 0, Now)
            end
    end.

%% Handle an ACK frame for space i: release acked packets in one pass, sample RTT, then detect losses.
% local
% -spec on_ack(qconn(), integer(), list({integer(), integer()}), integer()) -> qconn().
on_ack(C, I, Rs, Now) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> fail(C, 7, "empty ACK ranges");
        false ->
            Sp = cspace(C, I),
            Largest = al_car(al_car(Rs)),
            case (Largest >= qspace_next_pn(Sp)) of
                true -> fail(C, 10, "ACK of unsent packet");
                false ->
                    Sent = qspace_sent(Sp),
                    Acked = acked_packets(Sent, Rs),
                    case (Acked =:= nil orelse Acked =:= []) of
                        true -> C;
                        false ->
                            Af = acr_quic_tx:ack_fold(Sent, qconn_cc(C), Acked, Rs, Now),
                            Lp = sn_get(Sent, Largest),
                            Cc1 = case (Lp =:= nil orelse Lp =:= []) of
                                true -> al_cdr(Af);
                                false -> acr_quic_cc:cubic_rtt_update(al_cdr(Af), al_wrap((Now - qsent_time(Lp))))
                            end,
                            Sp2 = qspace_with_largest_acked(qspace_with_sent(Sp, al_car(Af)), imax(Largest, qspace_largest_acked(Sp))),
                            C1 = qconn_with_cc(cset(C, I, Sp2), qcong_with_pto_count(Cc1, 0)),
                            detect_loss(C1, I, Now)
                    end
            end
    end.

%% Earliest time-threshold loss deadline for space i, or -1.
% local
% -spec loss_deadline(qconn(), integer()) -> integer().
loss_deadline(C, I) ->
    loss_deadline_loop(below_largest_acked(cspace(C, I)), loss_delay(qconn_cc(C)), -1).

%% PTO deadline for space i (backoff 2^pto-count), or -1 when nothing is in flight.
% local
% -spec pto_deadline(qconn(), integer()) -> integer().
pto_deadline(C, I) ->
    Sp = cspace(C, I),
    acr_quic_tx:pto_deadline_val(sn_tmax(qspace_sent(Sp)), space_tx_ok(C, I), qconn_cc(C), I).

%% Earliest PTO deadline across spaces.
% local
% -spec pto_any(qconn()) -> integer().
pto_any(C) ->
    dl_min(pto_deadline(C, 0), dl_min(pto_deadline(C, 1), pto_deadline(C, 2))).

%% Requeue the oldest in-flight packet of space i as a probe (counted as lost, without a cwnd cut).
% local
% -spec probe_space(qconn(), integer()) -> qconn().
probe_space(C, I) ->
    Sp = cspace(C, I),
    P = sn_min(qspace_sent(Sp)),
    case ((P =:= nil orelse P =:= []) orelse (not al_truthy(space_tx_ok(C, I)))) of
        true -> C;
        false ->
            C1 = cset(C, I, qspace_with_sent(Sp, sn_drop_min(qspace_sent(Sp)))),
            Cc = qconn_cc(C1),
            requeue(
                qconn_with_cc(C1, qcong_with_bif(Cc, imax(0, al_wrap((qcong_bif(Cc) - qsent_size(P)))))),
                I,
                P
            )
    end.

%% PTO expiry: back off and send up to two probe packets that bypass the congestion window.
% local
% -spec on_pto(qconn()) -> qconn().
on_pto(C) ->
    C1 = probe_space(probe_space(probe_space(C, 0), 1), 2),
    Cc = qconn_cc(C1),
    qconn_with_cc(
        C1,
        qcong_with_probes(qcong_with_pto_count(Cc, al_wrap((qcong_pto_count(Cc) + 1))), 2)
    ).

%% True when sid was initiated by this endpoint.
% local
% -spec local_sid(qconn(), integer()) -> boolean().
local_sid(C, Sid) ->
    ((Sid band 1) =:= case al_truthy(qconn_client(C)) of
    true -> 0;
    false -> 1
end).

%% Replace stream sid.
% local
% -spec put_stream(qconn(), qstream()) -> qconn().
put_stream(C, St) ->
    qconn_with_streams(C, al_put(qconn_streams(C), qstream_id(St), St)).

%% Append sid to the round-robin send queue unless already present.
% local
% -spec enqueue_send(qconn(), integer()) -> qconn().
enqueue_send(C, Sid) ->
    case al_truthy(member(Sid, qconn_sendq(C))) of
        true -> C;
        false -> qconn_with_sendq(C, (qconn_sendq(C) ++ [Sid]))
    end.

%% Re-enqueue every stream with pending data (after a MAX_DATA credit increase).
% local
% -spec enqueue_all(qconn(), list(integer())) -> qconn().
enqueue_all(C, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> C;
        false ->
            enqueue_all(
                case al_truthy(stream_sendable(maps:get(al_car(Ks), qconn_streams(C), nil))) of
                    true -> enqueue_send(C, al_car(Ks));
                    false -> C
                end,
                al_cdr(Ks)
            )
    end.

%% Validate a receive- or send-side stream frame and apply any implicitly opened peer streams.
% local
% -spec check_part_frame(qconn(), boolean(), integer(), string()) -> qconn().
check_part_frame(C, SendSide, Sid, What) ->
    R = acr_quic_tx:stream_part_check(
        qconn_client(C),
        SendSide,
        Sid,
        What,
        quicconfig_max_stream_data(qconn_cfg(C)),
        qconn_streams(C),
        qconn_new_streams(C),
        qconn_flow(C)
    ),
    case (acr_quic_tx:streampartres_err(R) >= 0) of
        true -> fail(C, acr_quic_tx:streampartres_err(R), acr_quic_tx:streampartres_msg(R));
        false -> case ((acr_quic_tx:streampartres_streams(R) =:= qconn_streams(C)) andalso
            (acr_quic_tx:streampartres_flow(R) =:= qconn_flow(C))) of
            true -> C;
            false -> qconn_with_flow(
                qconn_with_new_streams(
                    qconn_with_streams(C, acr_quic_tx:streampartres_streams(R)),
                    acr_quic_tx:streampartres_new(R)
                ),
                acr_quic_tx:streampartres_flow(R)
            )
        end
    end.

%% Garbage collect a stream once both directions are finished; peer streams return MAX_STREAMS credit.
% local
% -spec maybe_gc(qconn(), integer()) -> qconn().
maybe_gc(C, Sid) ->
    case (not maps:is_key(Sid, qconn_streams(C))) of
        true -> C;
        false ->
            Local = local_sid(C, Sid),
            Uni = uni_sid(Sid),
            case (not al_truthy(acr_quic_tx:stream_gc_ready(maps:get(Sid, qconn_streams(C), nil), Local, Uni))) of
                true -> C;
                false ->
                    C1 = qconn_with_new_streams(
                        qconn_with_streams(C, maps:remove(Sid, qconn_streams(C))),
                        drop_sid(qconn_new_streams(C), Sid, nil)
                    ),
                    case al_truthy(Local) of
                        true -> C1;
                        false -> credit_streams(C1, Uni)
                    end
            end
    end.

%% Count a closed peer stream and raise MAX_STREAMS when half the window has been used.
% local
% -spec credit_streams(qconn(), boolean()) -> qconn().
credit_streams(C, Uni) ->
    R = flow_credit_streams(qconn_flow(C), cfg_max_streams(qconn_cfg(C)), Uni),
    C1 = qconn_with_flow(C, al_car(R)),
    case (al_cdr(R) > 0) of
        true -> queue_frame(C1, 2, {fmaxstreams, (not al_truthy(Uni)), al_cdr(R)});
        false -> C1
    end.

%% Accept STREAM data for an existing stream with flow control and final size checks.
% local
% -spec stream_rx(qconn(), integer(), integer(), string(), boolean()) -> qconn().
stream_rx(C, Sid, Off, D, Fin) ->
    R = stream_rx_step(maps:get(Sid, qconn_streams(C), nil), qconn_flow(C), Off, D, Fin),
    case (streamrxres_err(R) >= 0) of
        true -> fail(C, streamrxres_err(R), streamrxres_msg(R));
        false -> qconn_with_flow(put_stream(C, streamrxres_st(R)), streamrxres_fl(R))
    end.

%% RESET_STREAM from the peer: validate final size and flow limits (RFC 9000 Sections 4.5, 19.4),
%% drop buffered data, return credit and collect the stream once both directions are done.
% local
% -spec on_reset(qconn(), integer(), integer(), integer()) -> qconn().
on_reset(C, Sid, Code, Final) ->
    C1 = check_part_frame(C, nil, Sid, "RESET_STREAM"),
    case (al_truthy(conn_done(C1)) orelse (not maps:is_key(Sid, qconn_streams(C1)))) of
        true -> C1;
        false ->
            R = stream_reset_step(maps:get(Sid, qconn_streams(C1), nil), qconn_flow(C1), Code, Final),
            case (streamresetres_err(R) >= 0) of
                true -> fail(C1, streamresetres_err(R), streamresetres_msg(R));
                false -> case (streamresetres_credit(R) < 0) of
                    true -> C1;
                    false -> St2 = streamresetres_st(R),
                    C2 = qconn_with_flow(put_stream(C1, St2), streamresetres_fl(R)),
                    maybe_gc(consume_credit(C2, St2, streamresetres_credit(R)), Sid)
                end
            end
    end.

%% Abandon sending on a stream with RESET_STREAM carrying the bytes already sent as final size.
% local
% -spec reset_local(qconn(), integer(), integer()) -> qconn().
reset_local(C, Sid, Code) ->
    case (not maps:is_key(Sid, qconn_streams(C))) of
        true -> C;
        false ->
            St = maps:get(Sid, qconn_streams(C), nil),
            case (al_truthy(qstream_tx_reset(St)) orelse
                (al_truthy(uni_sid(Sid)) andalso (not al_truthy(local_sid(C, Sid))))) of
                true -> C;
                false ->
                    maybe_gc(
                        queue_frame(
                            put_stream(C, acr_quic_tx:stream_reset_tx(St)),
                            2,
                            {fresetstream, Sid, Code, qstream_tx_off(St)}
                        ),
                        Sid
                    )
            end
    end.

%% Abandon sid (RFC 9000 Section 3.5): STOP_SENDING once (rx-reset -2 marks it), RESET_STREAM only while bytes or FIN are unsent.
% local
% -spec abort_stream(qconn(), integer(), integer()) -> qconn().
abort_stream(C, Sid, Code) ->
    case ((not (qconn_state(C) =:= 1)) orelse (not maps:is_key(Sid, qconn_streams(C)))) of
        true -> C;
        false ->
            St = maps:get(Sid, qconn_streams(C), nil),
            C1 = case ((qstream_rx_fin(St) >= 0) orelse
                (not (qstream_rx_reset(St) =:= -1)) orelse
                (al_truthy(uni_sid(Sid)) andalso al_truthy(local_sid(C, Sid)))) of
                true -> C;
                false -> queue_frame(put_stream(C, qstream_with_rx_reset(St, -2)), 2, {fstopsending, Sid, Code})
            end,
            case al_truthy(stream_tx_done(St)) of
                true -> C1;
                false -> reset_local(C1, Sid, Code)
            end
    end.

%% Apply a MAX_STREAM_DATA credit and wake the stream's sender.
% local
% -spec on_max_stream_data(qconn(), integer(), integer()) -> qconn().
on_max_stream_data(C, Sid, N) ->
    case (not maps:is_key(Sid, qconn_streams(C))) of
        true -> C;
        false ->
            St = maps:get(Sid, qconn_streams(C), nil),
            case (N =< qstream_tx_max(St)) of
                true -> C;
                false ->
                    C1 = put_stream(C, qstream_with_tx_max(St, N)),
                    case al_truthy(stream_sendable(St)) of
                        true -> enqueue_send(C1, Sid);
                        false -> C1
                    end
            end
    end.

%% Answer a PATH_CHALLENGE by prepending its PATH_RESPONSE (O(1), sent first) while fewer than
%% max-path-resps responses are queued.
% local
% -spec on_path_challenge(qconn(), string()) -> qconn().
on_path_challenge(C, D) ->
    case (qconn_path_resps(C) >= max_path_resps()) of
        true -> C;
        false ->
            Sp = cspace(C, 2),
            qconn_with_path_resps(
                cset(C, 2, qspace_with_pending(Sp, al_cons({fpathresponse, D}, qspace_pending(Sp)))),
                al_wrap((qconn_path_resps(C) + 1))
            )
    end.

%% Number of PATH_RESPONSE frames among fs.
% local
% -spec count_path_resps(list(qframe()), integer()) -> integer().
count_path_resps(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            count_path_resps(
                al_cdr(Fs),
                case al_car(Fs) of
                    {fpathresponse, _} -> al_wrap((Acc + 1));
                    _ -> Acc
                end
            )
    end.

%% Count queued RETIRE_CONNECTION_ID frames in pending space 2.
% local
% -spec count_retires(list(qframe()), integer()) -> integer().
count_retires(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            count_retires(
                al_cdr(Fs),
                case al_car(Fs) of
                    {fretireconnid, _} -> al_wrap((Acc + 1));
                    _ -> Acc
                end
            )
    end.

%% Queue RETIRE_CONNECTION_ID frames for sequence numbers retired by retire_prior_to.
% local
% -spec queue_retires(qconn(), list(integer())) -> qconn().
queue_retires(C, Seqs) ->
    case (Seqs =:= nil orelse Seqs =:= []) of
        true -> C;
        false -> queue_retires(queue_frame(C, 2, {fretireconnid, al_car(Seqs)}), al_cdr(Seqs))
    end.

%% Validate and apply a peer NEW_CONNECTION_ID frame (RFC 9000 Section 19.15), capping queued retires at 8.
% local
% -spec on_new_conn_id(qconn(), integer(), integer(), string(), string()) -> qconn().
on_new_conn_id(C, Seq, Ret, Cid, Tok) ->
    case ((Seq < 1) orelse
        (Ret < 0) orelse
        (Ret > Seq) orelse
        (al_len(Cid) < 1) orelse
        (al_len(Cid) > 20) orelse
        (not (al_len(Tok) =:= 16))) of
        true -> fail(C, 7, "invalid NEW_CONNECTION_ID");
        false ->
            R = acr_quic_cc:cids_on_peer_new(qconn_cids(C), qconn_dcid(C), Seq, Ret, Cid, Tok),
            Rseqs = al_cdr(al_cdr(R)),
            C1 = qconn_with_dcid(qconn_with_cids(C, al_car(R)), al_car(al_cdr(R))),
            case (al_wrap((count_retires(qspace_pending(qconn_sp2(C1)), 0) + al_len(Rseqs))) > 8) of
                true -> fail(C1, 9, "CONNECTION_ID_LIMIT_ERROR");
                false -> queue_retires(C1, Rseqs)
            end
    end.

%% Process an application-space-only frame.
% local
% -spec on_app_frame(qconn(), qframe()) -> qconn().
on_app_frame(C, F) ->
    case F of
        {fstream, Sid, Off, D, Fin} -> C1 = check_part_frame(C, nil, Sid, "STREAM"),
        case (al_truthy(conn_done(C1)) orelse (not maps:is_key(Sid, qconn_streams(C1)))) of
            true -> C1;
            false -> stream_rx(C1, Sid, Off, D, Fin)
        end;
        {fresetstream, Sid_1, Code, Final} -> on_reset(C, Sid_1, Code, Final);
        {fstopsending, Sid_2, Code_1} -> C1_1 = check_part_frame(C, true, Sid_2, "STOP_SENDING"),
        case al_truthy(conn_done(C1_1)) of
            true -> C1_1;
            false -> reset_local(C1_1, Sid_2, Code_1)
        end;
        {fmaxdata, N} -> Fl = qconn_flow(C),
        case (N =< qflow_peer_max_data(Fl)) of
            true -> C;
            false -> enqueue_all(qconn_with_flow(C, qflow_with_peer_max_data(Fl, N)), maps:keys(qconn_streams(C)))
        end;
        {fmaxstreamdata, Sid_3, N_1} -> C1_2 = check_part_frame(C, true, Sid_3, "MAX_STREAM_DATA"),
        case al_truthy(conn_done(C1_2)) of
            true -> C1_2;
            false -> on_max_stream_data(C1_2, Sid_3, N_1)
        end;
        {fmaxstreams, Bidi, N_2} -> Fl_1 = qconn_flow(C),
        Lim = imin(N_2, max_stream_count()),
        qconn_with_flow(
            C,
            case al_truthy(Bidi) of
                true -> qflow_with_peer_max_bidi(Fl_1, imax(Lim, qflow_peer_max_bidi(Fl_1)));
                false -> qflow_with_peer_max_uni(Fl_1, imax(Lim, qflow_peer_max_uni(Fl_1)))
            end
        );
        {fblocked, Kind, Sid_4, _} -> case (Kind =:= 21) of
            true -> check_part_frame(C, nil, Sid_4, "STREAM_DATA_BLOCKED");
            false -> C
        end;
        {fnewconnid, Seq, Ret, Cid, Tok} -> on_new_conn_id(C, Seq, Ret, Cid, Tok);
        {fretireconnid, Seq_1} -> R = acr_quic_cc:cids_retire_local(qconn_cids(C), Seq_1),
        case (not (al_cdr(R) =:= 0)) of
            true -> fail(C, 10, "invalid RETIRE_CONNECTION_ID");
            false -> qconn_with_cids(C, al_car(R))
        end;
        {fpathchallenge, D_1} -> on_path_challenge(C, D_1);
        {fpathresponse, D_2} -> Ch = acr_quic_cc:qpath_challenge(qconn_path(C)),
        case ((al_len(Ch) > 0) andalso al_truthy(ct_eq(D_2, Ch))) of
            true -> qconn_with_path(C, acr_quic_cc:path_clear(qconn_path(C)));
            false -> C
        end;
        {fnewtoken, _} -> case al_truthy(qconn_client(C)) of
            true -> C;
            false -> fail(C, 10, "NEW_TOKEN from client")
        end;
        {fhandshakedone} -> case al_truthy(qconn_client(C)) of
            true -> qconn_with_discard(C, (qconn_discard(C) bor 2));
            false -> fail(C, 10, "HANDSHAKE_DONE from client")
        end;
        _ -> C
    end.

%% Process one frame from space i.
% local
% -spec on_frame(qconn(), integer(), qframe(), integer()) -> qconn().
on_frame(C, I, F, Now) ->
    case F of
        {fpadding, _} -> C;
        {fping} -> C;
        {fack, _, Rs} -> on_ack(C, I, Rs, Now);
        {fcrypto, Off, D} -> on_crypto(C, I, Off, D);
        {fconnclose, App, Code, _, _} -> case (al_truthy(App) andalso (I < 2)) of
            true -> fail(C, 10, "application CONNECTION_CLOSE in handshake space");
            false -> qconn_with_peer_code(qconn_with_state(C, 3), Code)
        end;
        _ -> case (I < 2) of
            true -> fail(C, 10, "frame not permitted in handshake space");
            false -> on_app_frame(C, F)
        end
    end.

%% Process frames in order until an error or close.
% local
% -spec frames_loop(qconn(), integer(), list(qframe()), integer()) -> qconn().
frames_loop(C, I, Fs, Now) ->
    case ((Fs =:= nil orelse Fs =:= []) orelse al_truthy(conn_done(C))) of
        true -> C;
        false -> frames_loop(on_frame(C, I, al_car(Fs), Now), I, al_cdr(Fs), Now)
    end.

%% Record an authenticated packet and process its frames; a server treats an authenticated Handshake
%% packet as client address validation (RFC 9000 Section 8.1). Set reserved bits are PROTOCOL_VIOLATION
%% and a duplicate is only re-acknowledged when it is ack-eliciting and not below the replay floor.
% local
% -spec accept_packet(qconn(), integer(), qhdr(), qpacket(), integer()) -> qconn().
accept_packet(C, I, H, Up, Now) ->
    Sp = cspace(C, I),
    Pn = qpacket_pn(Up),
    Fs = quic_decode_frames(qpacket_payload(Up)),
    case al_truthy(reserved_set(qhdr_long(H), qpacket_first(Up))) of
        true -> fail(C, 10, "reserved header bits set");
        false -> case al_truthy(quic_pn_window_dup(qspace_rx_ranges(Sp), qspace_rx_floor(Sp), Pn)) of
            true -> case ((Pn >= qspace_rx_floor(Sp)) andalso
                (not (Fs =:= nil orelse Fs =:= [])) andalso
                al_truthy(frames_eliciting(Fs))) of
                true -> cset(C, I, qspace_with_ack_pending(Sp, true));
                false -> C
            end;
            false -> case (Fs =:= nil orelse Fs =:= []) of
                true -> fail(C, 7, "frame encoding error");
                false -> Win = quic_pn_window_add(qspace_rx_ranges(Sp), qspace_rx_floor(Sp), Pn),
                Sp2 = qspace_with_ack_pending(
                    qspace_with_largest_rx(
                        qspace_with_rx_floor(qspace_with_rx_ranges(Sp, al_car(Win)), al_cdr(Win)),
                        imax(Pn, qspace_largest_rx(Sp))
                    ),
                    case qspace_ack_pending(Sp) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            frames_eliciting(Fs)
                    end
                ),
                C1 = cset(C, I, Sp2),
                C2 = case (al_truthy(qconn_client(C1)) andalso (I < 2) andalso (qconn_dcid(C1) =:= qconn_odcid(C1))) of
                    true -> qconn_with_dcid(C1, qhdr_scid(H));
                    false -> C1
                end,
                Cnt = qconn_cnt(C2),
                C3 = qconn_with_last_rx(qconn_with_cnt(C2, qcnt_with_recv(Cnt, al_wrap((qcnt_recv(Cnt) + 1)))), Now),
                C3v = case (I =:= 1) of
                    true -> qconn_with_validated(C3, true);
                    false -> C3
                end,
                C4 = frames_loop(C3v, I, Fs, Now),
                case ((not al_truthy(qconn_client(C4))) andalso
                    (I =:= 1) andalso
                    al_truthy(keys_ok(qspace_tx(qconn_sp0(C4))))) of
                    true -> discard_space(C4, 0);
                    false -> C4
                end
            end
        end
    end.

%% Rotate local 1-RTT write SecretSlots to the next key phase, preserving the header protection key.
% local
% -spec rotate_tx_keys(qconn()) -> qconn().
rotate_tx_keys(C) ->
    qconn_with_ku(C, acr_quic_tx:sku_rotate_tx_bang(qconn_ku(C), qspace_next_pn(qconn_sp2(C)))).

%% Clear and wipe expired previous-phase 1-RTT receive SecretSlot once the 3-PTO window elapses (RFC 9001 Section 6.5).
% local
% -spec expire_prev_ku(qconn(), integer()) -> qconn().
expire_prev_ku(C, Now) ->
    Exp = qconn_ku_prev_exp(C),
    case ((Exp >= 0) andalso (Now >= Exp)) of
        true -> qconn_with_ku_prev_exp(qconn_with_ku(C, acr_quic_tx:sku_clear_prev_bang(qconn_ku(C))), -1);
        false -> C
    end.

%% Commit a verified 1-RTT SecretSlot Key Update result (status 1 or 2) after state, reserved-bit and dup-PN checks.
% local
% -spec commit_1rtt_ku(qconn(), acr_quic_tx:skuopenres(), integer(), acr_quic_tx:qslotku(), integer()) -> qconn().
commit_1rtt_ku(C, Res, St, Ku2, Now) ->
    case (St =:= 1) of
        true ->
            case (acr_quic_tx:qslotku_first_rx_pn(Ku2) =:= acr_quic_tx:qslotku_first_rx_pn(qconn_ku(C))) of
                true -> C;
                false -> qconn_with_ku(C, Ku2)
            end;
        false ->
            Exp = fx_sat_add(Now, fx_sat_mul_pos(3, imax(0, acr_quic_tx:pto_deadline_val(0, true, qconn_cc(C), 2)))),
            qconn_with_ku_prev_exp(
                qconn_with_ku(
                    C,
                    acr_quic_tx:sku_commit_rx_bang(
                        Ku2,
                        acr_quic_tx:skuopenres_pn(Res),
                        acr_quic_tx:skuopenres_rotate_tx(Res),
                        qspace_next_pn(qconn_sp2(C))
                    )
                ),
                Exp
            )
    end.

%% Count a 1-RTT authentication failure; reaching the integrity limit is AEAD_LIMIT_REACHED (RFC 9001 Section 6.6).
% local
% -spec open_failed(qconn(), acr_quic_tx:qslotku()) -> qconn().
open_failed(C, Ku2) ->
    C1 = qconn_with_ku(C, Ku2),
    case (acr_quic_tx:qslotku_rx_fails(Ku2) >= acr_quic_tx:qslotku_integ_limit(Ku2)) of
        true -> fail(C1, 15, "AEAD_LIMIT_REACHED");
        false -> C1
    end.

%% Unprotect a 1-RTT packet with SecretSlot RFC 9001 Section 6 Key Update, Section 6.4/6.5 bounded prev-phase keys,
%% and Section 6.6 AEAD integrity limit enforcement (AEAD_LIMIT_REACHED = 0x0f).
% local
% -spec on_1rtt_packet(qconn(), string(), qhdr(), integer()) -> qconn().
on_1rtt_packet(C0, Pkt, H, Now) ->
    C = expire_prev_ku(C0, Now),
    Sp = qconn_sp2(C),
    Res = acr_quic_tx:sku_unprotect_1rtt(qconn_ku(C), Pkt, qhdr_pnoff(H), qhdr_end(H), qspace_largest_rx(Sp)),
    St = acr_quic_tx:skuopenres_status(Res),
    Ku2 = acr_quic_tx:skuopenres_ku(Res),
    case (St =:= 0) of
        true -> open_failed(C, Ku2);
        false -> case ((St =:= 2) andalso (not (qconn_state(C) =:= 1))) of
            true -> fail(C, 14, "KEY_UPDATE_ERROR");
            false -> case ((St =:= 2) andalso al_truthy(reserved_set(nil, acr_quic_tx:skuopenres_b0(Res)))) of
                true -> fail(C, 10, "reserved header bits set");
                false -> case ((St =:= 2) andalso
                    al_truthy(quic_pn_window_dup(qspace_rx_ranges(Sp), qspace_rx_floor(Sp), acr_quic_tx:skuopenres_pn(Res)))) of
                    true -> C;
                    false -> accept_packet(
                        commit_1rtt_ku(C, Res, St, Ku2, Now),
                        2,
                        H,
                        make_qpacket(
                            acr_quic_tx:skuopenres_pn(Res),
                            acr_quic_tx:skuopenres_payload(Res),
                            acr_quic_tx:skuopenres_b0(Res)
                        ),
                        Now
                    )
                end
            end
        end
    end.

%% Total bytes currently held in pre-authentication early 1-RTT packet buffer.
% local
% -spec list_byte_sum(list(string()), integer()) -> integer().
list_byte_sum(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> list_byte_sum(al_cdr(Xs), al_wrap((Acc + al_len(al_car(Xs)))))
    end.

%% Decrypt and process one packet (pkt starts at the packet; h parsed from it); a client drops server
%% Initials with a non-empty token (RFC 9000 Section 17.2.2).
% local
% -spec on_packet(qconn(), string(), qhdr(), integer()) -> qconn().
on_packet(C, Pkt, H, Now) ->
    I = case (not al_truthy(qhdr_long(H))) of
        true -> 2;
        false -> case (qhdr_ptype(H) =:= 0) of
            true -> 0;
            false -> case (qhdr_ptype(H) =:= 2) of
                true -> 1;
                false -> -1
            end
        end
    end,
    Dcid = qhdr_dcid(H),
    DcidOk = case acr_quic_cc:cids_has_local(qconn_cids(C), Dcid) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((not al_truthy(qconn_client(C))) andalso (I < 2) andalso (Dcid =:= qconn_odcid(C)))
    end,
    case ((I < 0) orelse
        (not al_truthy(DcidOk)) orelse
        (al_truthy(qconn_client(C)) andalso (I =:= 0) andalso (al_len(qhdr_token(H)) > 0))) of
        true -> C;
        false ->
            Sp = cspace(C, I),
            case ((I =:= 2) andalso (not al_truthy(qconn_client(C))) andalso (qconn_state(C) =:= 0)) of
                true -> case ((al_len(qconn_early(C)) < 16) andalso
                    (al_len(Pkt) =< 1500) andalso
                    (al_wrap((list_byte_sum(qconn_early(C), 0) + al_len(Pkt))) =< 16384)) of
                    true -> qconn_with_early(C, (qconn_early(C) ++ [Pkt]));
                    false -> C
                end;
                false -> case ((I =:= 2) andalso al_truthy(acr_quic_tx:sku_live_p(qconn_ku(C)))) of
                    true -> on_1rtt_packet(C, Pkt, H, Now);
                    false -> case al_truthy(keys_ok(qspace_rx(Sp))) of
                        true -> Up = unprotect_any(qhs_cipher(qconn_hs(C)), Pkt, H, qspace_rx(Sp), qspace_largest_rx(Sp)),
                        case (Up =:= nil orelse Up =:= []) of
                            true -> C;
                            false -> accept_packet(C, I, H, Up, Now)
                        end;
                        false -> C
                    end
                end
            end
    end.

%% Server: 1-RTT packets that arrived before the handshake completed.
% local
% -spec replay_early(qconn(), list(string()), integer()) -> qconn().
replay_early(C, Xs, Now) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_truthy(conn_done(C))) of
        true -> C;
        false ->
            H = quic_parse_header(al_car(Xs), 8),
            replay_early(
                case (H =:= nil orelse H =:= []) of
                    true -> C;
                    false -> on_packet(C, al_car(Xs), H, Now)
                end,
                al_cdr(Xs),
                Now
            )
    end.

%% Process every coalesced packet in a datagram; a packet that would not advance strictly past its
%% packet number offset (or past the datagram) ends processing, so the loop always terminates.
% local
% -spec pkt_loop(qconn(), string(), integer()) -> qconn().
pkt_loop(C, D, Now) ->
    case ((al_len(D) =:= 0) orelse al_truthy(conn_done(C))) of
        true -> C;
        false ->
            H = quic_parse_header(D, 8),
            case (H =:= nil orelse H =:= []) of
                true -> C;
                false ->
                    End = qhdr_end(H),
                    case ((End =< qhdr_pnoff(H)) orelse (End =< 0) orelse (End > al_len(D))) of
                        true -> C;
                        false -> pkt_loop(on_packet(C, al_sub(D, 0, End), H, Now), al_sub(D, End, al_len(D)), Now)
                    end
            end
    end.

%% Find a PATH_RESPONSE matching want in fs.
% local
% -spec has_path_resp(list(qframe()), string()) -> boolean().
has_path_resp(Fs, Want) ->
    case (not (Fs =:= nil orelse Fs =:= [])) of
        true ->
            case case al_car(Fs) of
                {fpathresponse, D} -> ct_eq(D, Want);
                _ -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    has_path_resp(al_cdr(Fs), Want)
            end;
        false -> nil
    end.

%% Extract the first PATH_CHALLENGE token in fs, or "".
% local
% -spec first_path_chal(list(qframe())) -> string().
first_path_chal(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> "";
        false ->
            case al_car(Fs) of
                {fpathchallenge, D} -> D;
                _ -> first_path_chal(al_cdr(Fs))
            end
    end.

%% Handle an authenticated 1-RTT datagram from a new peer address (RFC 9000 Section 9):
%% drop unauthenticated or replayed (duplicate PN) packets before touching candidate state, promote on
%% matching PATH_RESPONSE (resetting CC/RTT on IP change per Section 9.4), else probe padded to 1200 B
%% when the 3x anti-amplification budget allows (RFC 9000 Section 8.2.1).
% local
% -spec on_mig_dgram(qconn(), string(), string(), integer(), integer()) -> qconn().
on_mig_dgram(C, D, Ip, Port, Now) ->
    case (not (qconn_state(C) =:= 1)) of
        true -> C;
        false ->
            H = quic_parse_header(D, 8),
            case ((H =:= nil orelse H =:= []) orelse
                al_truthy(qhdr_long(H)) orelse
                (not al_truthy(acr_quic_cc:cids_has_local(qconn_cids(C), qhdr_dcid(H)))) orelse
                (not al_truthy(acr_quic_tx:sku_live_p(qconn_ku(C))))) of
                true -> C;
                false ->
                    CEx = expire_prev_ku(C, Now),
                    Sp2 = qconn_sp2(CEx),
                    Res = acr_quic_tx:sku_unprotect_1rtt(qconn_ku(CEx), D, qhdr_pnoff(H), qhdr_end(H), qspace_largest_rx(Sp2)),
                    St = acr_quic_tx:skuopenres_status(Res),
                    Ku2 = acr_quic_tx:skuopenres_ku(Res),
                    case (St =:= 0) of
                        true -> open_failed(CEx, Ku2);
                        false -> case al_truthy(reserved_set(nil, acr_quic_tx:skuopenres_b0(Res))) of
                            true -> fail(CEx, 10, "reserved header bits set");
                            false -> case al_truthy(quic_pn_window_dup(qspace_rx_ranges(Sp2), qspace_rx_floor(Sp2), acr_quic_tx:skuopenres_pn(Res))) of
                                true -> CEx;
                                false -> Up = make_qpacket(
                                    acr_quic_tx:skuopenres_pn(Res),
                                    acr_quic_tx:skuopenres_payload(Res),
                                    acr_quic_tx:skuopenres_b0(Res)
                                ),
                                Fs = quic_decode_frames(qpacket_payload(Up)),
                                case (Fs =:= nil orelse Fs =:= []) of
                                    true -> fail(CEx, 7, "frame encoding error");
                                    false ->
                                        C0 = commit_1rtt_ku(CEx, Res, St, Ku2, Now),
                                        Sp2b = qconn_sp2(C0),
                                        P0 = qconn_path(C0),
                                        case ((Ip =:= acr_quic_cc:qpath_ip(P0)) andalso
                                            (Port =:= acr_quic_cc:qpath_port(P0)) andalso
                                            (al_len(acr_quic_cc:qpath_challenge(P0)) > 0) andalso
                                            al_truthy(has_path_resp(Fs, acr_quic_cc:qpath_challenge(P0)))) of
                                            true ->
                                                C1 = qconn_with_cc(C0, acr_quic_cc:cubic_on_path_change(qconn_cc(C0), qconn_ip(C0), Ip)),
                                                accept_packet(
                                                    qconn_with_path(qconn_with_port(qconn_with_ip(C1, Ip), Port), acr_quic_cc:path_clear(P0)),
                                                    2,
                                                    H,
                                                    Up,
                                                    Now
                                                );
                                            false ->
                                                P1 = acr_quic_cc:path_start_probe(P0, Ip, Port, al_len(D), Now),
                                                Rchal = first_path_chal(Fs),
                                                Pfs = case (al_len(Rchal) > 0) of
                                                    true -> [{fpathresponse, Rchal}, {fpathchallenge, acr_quic_cc:qpath_challenge(P1)}];
                                                    false -> [{fpathchallenge, acr_quic_cc:qpath_challenge(P1)}]
                                                end,
                                                KuM = qconn_ku(C0),
                                                CanSeal = (acr_quic_tx:qslotku_tx_pkts(KuM) < al_wrap((acr_quic_tx:qslotku_conf_limit(KuM) - 1))),
                                                Pn = qspace_next_pn(Sp2b),
                                                Pr = case al_truthy(CanSeal) of
                                                    true ->
                                                        acr_quic_tx:sku_mig_finish_probe(
                                                            P1,
                                                            KuM,
                                                            qconn_dcid(C0),
                                                            Pn,
                                                            qspace_largest_acked(Sp2b),
                                                            quic_encode_frames(Pfs)
                                                        );
                                                    false -> [P1]
                                                end,
                                                C1_1 = case al_truthy(al_cdr(Pr)) of
                                                    true ->
                                                        qconn_with_ku(
                                                            cset(C0, 2, qspace_with_next_pn(Sp2b, al_wrap((Pn + 1)))),
                                                            acr_quic_tx:sku_inc_tx_pkts(KuM)
                                                        );
                                                    false -> C0
                                                end,
                                                accept_packet(qconn_with_path(C1_1, al_car(Pr)), 2, H, Up, Now)
                                        end
                                end
                            end
                        end
                    end
            end
    end.

%% Entry point for a datagram from the network; closing connections answer with CONNECTION_CLOSE.
% local
% -spec on_dgram(qconn(), string(), string(), integer(), integer()) -> qconn().
on_dgram(C, D, Ip, Port, Now) ->
    case (not ((Ip =:= qconn_ip(C)) andalso (Port =:= qconn_port(C)))) of
        true -> on_mig_dgram(C, D, Ip, Port, Now);
        false -> case (qconn_state(C) =:= 2) of
            true -> C1 = qconn_with_rx_bytes(C, al_wrap((qconn_rx_bytes(C) + al_len(D)))),
            case (qconn_close_resends(C1) < 3) of
                true -> qconn_with_close_due(C1, true);
                false -> C1
            end;
            false -> case (qconn_state(C) =:= 3) of
                true -> C;
                false -> C0 = case al_truthy(qconn_validated(C)) of
                    true -> C;
                    false -> qconn_with_rx_bytes(C, al_wrap((qconn_rx_bytes(C) + al_len(D))))
                end,
                C1_1 = pkt_loop(C0, D, Now),
                case ((qconn_state(C1_1) =:= 1) andalso
                    (not al_truthy(qconn_client(C1_1))) andalso
                    (not al_null(qconn_early(C1_1)))) of
                    true -> replay_early(qconn_with_early(C1_1, nil), qconn_early(C1_1), Now);
                    false -> C1_1
                end
            end
        end
    end.

%% Process a batch of datagrams returned by udp-recv-batch.
% local
% -spec on_dgrams(qconn(), list({string(), {string(), list(integer())}}), integer()) -> qconn().
on_dgrams(C, Ds, Now) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> C;
        false ->
            It = al_car(Ds),
            on_dgrams(
                on_dgram(C, al_car(It), al_car(al_cdr(It)), al_car(al_cdr(al_cdr(It))), Now),
                al_cdr(Ds),
                Now
            )
    end.

%% Build a fresh offline connection for deterministic quic-debug-* test hooks.
% local
% -spec debug_conn(boolean(), string(), integer(), quicconfig(), string()) -> qconn().
debug_conn(Client, Ip, Port, Cfg, Seed) ->
    new_conn(Client, -1, Ip, Port, "peerscid", "ourscid1", "origdcid", Cfg, Seed, 0, nil, 0, nil, nil).

%% Test hook: process frames as the payload of one packet in space i of a fresh connection (space 2
%% starts established) and report (err-code close-space streams rx-data buffered-bytes chunks
%% contiguous-offset accept-queue app-pending rx-max-data).
% -spec quic_debug_frames(quicconfig(), boolean(), integer(), list(qframe())) -> list(integer()).
quic_debug_frames(Cfg, Client, I, Fs) ->
    C0 = debug_conn(Client, "", 0, Cfg, sha256("acr_quic debug")),
    C = frames_loop(
        case (I =:= 2) of
            true -> qconn_with_state(C0, 1);
            false -> C0
        end,
        I,
        Fs,
        0
    ),
    Sp = cspace(C, I),
    Cr = qspace_crypto_rx(Sp),
    Tot = stream_totals_map(qconn_streams(C), maps:keys(qconn_streams(C)), 0, 0, 0),
    [
        qconn_err_code(C),
        close_space(C),
        al_len(qconn_streams(C)),
        qflow_rx_data(qconn_flow(C)),
        al_wrap((al_nth(0, Tot) + ck_bytes(Cr))),
        al_wrap((al_nth(1, Tot) + ck_count(Cr))),
        al_wrap((al_nth(2, Tot) + qspace_crypto_rx_off(Sp))),
        al_len(qconn_new_streams(C)),
        al_len(qspace_pending(qconn_sp2(C))),
        qflow_rx_max_data(qconn_flow(C))
    ].

%% Test hook: abort (twice when abort, taking in-order then out-of-order STREAM data in between) bidi stream 0 of a fresh
%% client, its "GET" request buffered or sent with FIN (sent), then consume n bytes; return the frames queued for 1-RTT.
% -spec quic_debug_abort(quicconfig(), boolean(), boolean(), integer()) -> list(qframe()).
quic_debug_abort(Cfg, Sent, Abort, N) ->
    St = qstream_with_tx_fin(new_stream(0, 65536, 65536), true),
    C0 = put_stream(
        qconn_with_state(debug_conn(true, "", 0, Cfg, sha256("acr_quic debug")), 1),
        case al_truthy(Sent) of
            true -> qstream_with_tx_fin_sent(qstream_with_tx_off(St, 3), true);
            false -> acr_quic_tx:stream_append_tx(St, "GET", true)
        end
    ),
    C1 = case al_truthy(Abort) of
        true ->
            abort_stream(
                stream_rx(stream_rx(abort_stream(C0, 0, 268), 0, 0, "ab", nil), 0, 10, "xy", nil),
                0,
                268
            );
        false -> C0
    end,
    qspace_pending(
        qconn_sp2(
            case maps:is_key(0, qconn_streams(C1)) of
                true -> consume_credit(C1, maps:get(0, qconn_streams(C1), nil), N);
                false -> C1
            end
        )
    ).

%% Feed datagrams into conn (from its peer address) one at a time, recording (err-code ack-pending recv)
%% after each and clearing ack-pending as a flush would.
% local
% -spec debug_dgrams_loop(qconn(), integer(), list(string()), list(list(integer()))) -> list(list(integer())).
debug_dgrams_loop(C, I, Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            C1 = on_dgram(C, al_car(Ds), qconn_ip(C), qconn_port(C), 0),
            Sp = cspace(C1, I),
            debug_dgrams_loop(
                cset(C1, I, qspace_with_ack_pending(Sp, nil)),
                I,
                al_cdr(Ds),
                al_cons([
                    qconn_err_code(C1),
                    case al_truthy(qspace_ack_pending(Sp)) of
                        true -> 1;
                        false -> 0
                    end,
                    qcnt_recv(qconn_cnt(C1))
                ], Acc)
            )
    end.

%% Test hook: run raw datagrams through the receive path of a fresh connection (scid "ourscid1",
%% original DCID "origdcid", Initial keys only) and report (err-code ack-pending recv-count) of space i
%% after each datagram.
% -spec quic_debug_dgrams(quicconfig(), boolean(), integer(), list(string())) -> list(list(integer())).
quic_debug_dgrams(Cfg, Client, I, Ds) ->
    debug_dgrams_loop(debug_conn(Client, "", 0, Cfg, sha256("acr_quic debug")), I, Ds, nil).

%% Packets pn, pn+step, ... below hi added to st: packet pn has 1000 + 50 * (pn mod 5) bytes, was sent at
%% time 10 + pn and carries MAX_DATA pn.
% local
% -spec debug_sent(integer(), integer(), integer(), senttree(qframe())) -> senttree(qframe()).
debug_sent(Pn, Hi, Step, St) ->
    case (Pn >= Hi) of
        true -> St;
        false ->
            debug_sent(
                al_wrap((Pn + Step)),
                Hi,
                Step,
                sn_put(
                    St,
                    make_qsent(
                        Pn,
                        al_wrap((10 + Pn)),
                        al_wrap((1000 + al_wrap((50 * al_mod(Pn, 5))))),
                        [{fmaxdata, Pn}]
                    )
                )
            )
    end.

%% Order-sensitive digest of queued MAX_DATA frames: the sum of (position + 1) * limit.
% local
% -spec pending_digest(list(qframe()), integer(), integer()) -> integer().
pending_digest(Fs, I, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            pending_digest(
                al_cdr(Fs),
                al_wrap((I + 1)),
                case al_car(Fs) of
                    {fmaxdata, V} -> al_wrap((Acc + al_wrap((al_wrap((I + 1)) * V))));
                    _ -> Acc
                end
            )
    end.

%% Run k PTO expiries.
% local
% -spec debug_ptos(qconn(), integer()) -> qconn().
debug_ptos(C, K) ->
    case (K =< 0) of
        true -> C;
        false -> debug_ptos(on_pto(C), al_wrap((K - 1)))
    end.

%% Test hook: feed an ACK into an established connection with n/step packets in flight, then run PTOs.
% -spec quic_debug_acks(quicconfig(), integer(), integer(), list(qframe()), integer(), integer()) -> list(integer()).
quic_debug_acks(Cfg, N, Step, Fs, Now, Ptos) ->
    Sec = sha256("acr_quic debug acks"),
    C0 = qconn_with_ku(
        qconn_with_state(debug_conn(nil, "", 0, Cfg, sha256("acr_quic debug")), 1),
        acr_quic_tx:sku_init(acr_quic_crypto:cipher_chacha20_poly1305(), Sec, Sec)
    ),
    Sp = cspace(C0, 2),
    Sent = debug_sent(0, N, imax(Step, 1), sntip()),
    C1 = qconn_with_cc(
        cset(C0, 2, qspace_with_next_pn(qspace_with_sent(Sp, Sent), N)),
        qcong_with_bif(qconn_cc(C0), sent_bytes(sn_all(Sent, nil), 0))
    ),
    C = debug_ptos(frames_loop(C1, 2, Fs, Now), Ptos),
    Sp2 = cspace(C, 2),
    Left = sn_all(qspace_sent(Sp2), nil),
    PtoDl = pto_deadline(C, 2),
    _W = acr_quic_tx:sku_wipe_bang(qconn_ku(C)),
    [
        qconn_err_code(C),
        al_len(Left),
        qcong_bif(qconn_cc(C)),
        qspace_largest_acked(Sp2),
        qcong_cwnd(qconn_cc(C)),
        qcnt_lost(qconn_cnt(C)),
        al_len(qspace_pending(Sp2)),
        pn_sum(Left, 0),
        loss_deadline(C, 2),
        PtoDl,
        pending_digest(qspace_pending(Sp2), 0, 0)
    ].

%% Feed (dgram . (ip . port)) migration test datagrams into c.
% local
% -spec debug_mig_loop(qconn(), list({string(), {string(), integer()}}), integer()) -> qconn().
debug_mig_loop(C, Ds, Now) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> C;
        false ->
            X = al_car(Ds),
            debug_mig_loop(
                on_dgram(C, al_car(X), al_car(al_cdr(X)), al_cdr(al_cdr(X)), Now),
                al_cdr(Ds),
                al_wrap((Now + 1000))
            )
    end.

%% Test hook: run 1-RTT migration on a seeded path; return (ip port cwnd srtt challenge probe-len).
% -spec quic_debug_mig(quicconfig(), string(), list({string(), {string(), integer()}})) -> list(string()).
quic_debug_mig(Cfg, Seed, Ds) ->
    Sec = sha256("acr_quic debug mig"),
    Cc0 = qcong_with_srtt(qcong_with_cwnd(acr_quic_cc:cubic_new_cong(), 60000), 20000000),
    C00 = debug_conn(nil, "10.0.0.1", 4433, Cfg, Seed),
    C0 = qconn_with_hs(
        qconn_with_cc(
            qconn_with_ku(
                qconn_with_state(C00, 1),
                acr_quic_tx:sku_init(acr_quic_crypto:cipher_chacha20_poly1305(), Sec, Sec)
            ),
            Cc0
        ),
        qhs_with_cipher(qconn_hs(C00), acr_quic_crypto:cipher_chacha20_poly1305())
    ),
    C = debug_mig_loop(C0, Ds, 1000),
    _W = acr_quic_tx:sku_wipe_bang(qconn_ku(C)),
    [
        qconn_ip(C),
        al_str(qconn_port(C)),
        al_str(qcong_cwnd(qconn_cc(C))),
        al_str(qcong_srtt(qconn_cc(C))),
        acr_quic_cc:qpath_challenge(qconn_path(C)),
        al_str(al_len(acr_quic_cc:qpath_probe(qconn_path(C))))
    ].

%% Test hook: exercise 1-RTT Key Update, migration AEAD limits, build-packet short-circuit, and MTU cap.
% -spec quic_debug_ku(quicconfig(), integer(), string(), string(), integer(), integer(), integer(), integer(), list({string(), {string(), integer()}})) -> list(integer()).
quic_debug_ku(Cfg, Cipher, TxSec, RxSec, St0, IntegLim, ConfLim, Mode, Ds) ->
    Ku0 = acr_quic_tx:qslotku_with_conf_limit(
        acr_quic_tx:qslotku_with_integ_limit(acr_quic_tx:sku_init(Cipher, TxSec, RxSec), IntegLim),
        ConfLim
    ),
    C00 = debug_conn((St0 =:= 0), "10.0.0.1", 4433, Cfg, sha256("debug-ku")),
    C0 = qconn_with_flow(
        qconn_with_ku(
            qconn_with_hs(qconn_with_state(C00, St0), qhs_with_cipher(qconn_hs(C00), Cipher)),
            Ku0
        ),
        qflow_with_peer_max_udp(qflow_with_peer_max_data(qconn_flow(C00), 65536), 65527)
    ),
    Res = case (Mode =:= 0) of
        true -> al_cons(debug_mig_loop(C0, Ds, 1000), "");
        false -> case (Mode =:= 1) of
            true -> build_packet(qconn_with_ku(C0, acr_quic_tx:qslotku_with_tx_pkts(Ku0, ConfLim)), 2, [{fping}], 1000);
            false -> C1 = qconn_with_sendq(
                put_stream(C0, acr_quic_tx:stream_append_tx(new_stream(1, 65536, 65536), zeros(2000), nil)),
                [1]
            ),
            Np = next_packet(C1, 2),
            build_packet(al_car(Np), 2, al_cdr(Np), 1000)
        end
    end,
    Ku = qconn_ku(al_car(Res)),
    Out = [
        qconn_err_code(al_car(Res)),
        acr_quic_tx:qslotku_rx_phase(Ku),
        acr_quic_tx:qslotku_tx_phase(Ku),
        acr_quic_tx:qslotku_updates(Ku),
        acr_quic_tx:qslotku_rx_fails(Ku),
        acr_quic_tx:qslotku_tx_pkts(Ku),
        qspace_next_pn(qconn_sp2(al_car(Res))),
        al_len(al_cdr(Res))
    ],
    _W = acr_quic_tx:sku_wipe_bang(Ku),
    Out.

%% ACK frame for the received ranges of a space.
% local
% -spec make_ack(qspace()) -> qframe().
make_ack(Sp) ->
    {fack, 0, take_ranges(qspace_rx_ranges(Sp), 16, nil)}.

%% Take queued frames in order while they fit in room bytes; returns (taken-reversed . rest).
% local
% -spec take_pending(list(qframe()), integer(), list(qframe())) -> {list(qframe()), list(qframe())}.
take_pending(Fs, Room, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> [Acc];
        false ->
            N = al_len(quic_encode_frame(al_car(Fs))),
            case (N > Room) of
                true -> al_cons(Acc, Fs);
                false -> take_pending(al_cdr(Fs), al_wrap((Room - N)), al_cons(al_car(Fs), Acc))
            end
    end.

%% Pack STREAM frames round-robin; blocked streams rejoin on MAX_DATA or MAX_STREAM_DATA.
% local
% -spec fill_streams(qconn(), integer(), list(qframe()), integer()) -> {qconn(), list(qframe())}.
fill_streams(C, Room, Acc, Tries) ->
    Q = qconn_sendq(C),
    case ((Q =:= nil orelse Q =:= []) orelse (Room < 48) orelse (Tries > 64)) of
        true -> al_cons(C, Acc);
        false ->
            Sid = al_car(Q),
            Rest = al_cdr(Q),
            case (not maps:is_key(Sid, qconn_streams(C))) of
                true -> fill_streams(qconn_with_sendq(C, Rest), Room, Acc, Tries);
                false ->
                    Fs = acr_quic_tx:fill_one_stream(maps:get(Sid, qconn_streams(C), nil), qconn_flow(C), Sid, Room),
                    case (not al_truthy(acr_quic_tx:fillstep_ok(Fs))) of
                        true -> fill_streams(qconn_with_sendq(C, Rest), Room, Acc, al_wrap((Tries + 1)));
                        false ->
                            Nq = case al_truthy(acr_quic_tx:fillstep_more(Fs)) of
                                true -> (Rest ++ [Sid]);
                                false -> Rest
                            end,
                            C1 = qconn_with_flow(
                                qconn_with_sendq(put_stream(C, acr_quic_tx:fillstep_st(Fs)), Nq),
                                acr_quic_tx:fillstep_fl(Fs)
                            ),
                            C2 = case al_truthy(acr_quic_tx:fillstep_fin(Fs)) of
                                true -> maybe_gc(C1, Sid);
                                false -> C1
                            end,
                            fill_streams(
                                C2,
                                al_wrap((Room - acr_quic_tx:fillstep_used(Fs))),
                                al_cons({fstream, Sid, acr_quic_tx:fillstep_off(Fs), acr_quic_tx:fillstep_data(Fs), acr_quic_tx:fillstep_fin(Fs)}, Acc),
                                Tries
                            )
                    end
            end
    end.

%% Choose the frames of the next packet in space i: ACK first, then queued frames, then stream data,
%% with ack-eliciting content limited by the congestion window unless PTO probes are owed.
% local
% -spec next_packet(qconn(), integer()) -> {qconn(), list(qframe())}.
next_packet(C, I) ->
    Sp = cspace(C, I),
    Cc = qconn_cc(C),
    Ack = case al_truthy(qspace_ack_pending(Sp)) of
        true -> [make_ack(Sp)];
        false -> nil
    end,
    BaseRoom = case (I =:= 2) of
        true -> acr_quic_tx:app_frame_room(quicconfig_max_dgram(qconn_cfg(C)), qflow_peer_max_udp(qconn_flow(C)));
        false -> 1080
    end,
    Room = al_wrap((BaseRoom - case (Ack =:= nil orelse Ack =:= []) of
    true -> 0;
    false -> al_len(quic_encode_frame(al_car(Ack)))
end)),
    Can = ((qcong_probes(Cc) > 0) orelse (al_wrap((qcong_bif(Cc) + 1200)) =< qcong_cwnd(Cc))),
    Tp = case ((not al_truthy(Can)) orelse al_null(qspace_pending(Sp))) of
        true -> al_cons(nil, qspace_pending(Sp));
        false -> take_pending(qspace_pending(Sp), Room, nil)
    end,
    Taken = al_car(Tp),
    C0 = case ((Ack =:= nil orelse Ack =:= []) andalso (Taken =:= nil orelse Taken =:= [])) of
        true -> C;
        false -> cset(C, I, qspace_with_pending(qspace_with_ack_pending(Sp, nil), al_cdr(Tp)))
    end,
    Dpr = count_path_resps(Taken, 0),
    C1 = case (Dpr > 0) of
        true -> qconn_with_path_resps(C0, imax(0, al_wrap((qconn_path_resps(C0) - Dpr))));
        false -> C0
    end,
    Fr = case (al_truthy(Can) andalso
        (I =:= 2) andalso
        (qconn_state(C) =:= 1) andalso
        (not al_null(qconn_sendq(C1)))) of
        true ->
            fill_streams(
                C1,
                al_wrap((Room - case (Taken =:= nil orelse Taken =:= []) of
                    true -> 0;
                    false -> al_len(quic_encode_frames(Taken))
                end)),
                nil,
                0
            );
        false -> [C1]
    end,
    al_cons(al_car(Fr), append(Ack, lists:reverse(Taken), lists:reverse(al_cdr(Fr)))).

%% True when fs contains PATH_CHALLENGE or PATH_RESPONSE (must be padded to 1200 B per RFC 9000 Section 8.2.1).
% local
% -spec has_path_frame(list(qframe())) -> boolean().
has_path_frame(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false ->
            case al_car(Fs) of
                {fpathchallenge, _} -> true;
                {fpathresponse, _} -> true;
                _ -> has_path_frame(al_cdr(Fs))
            end
    end.

%% Protect frames as the next packet of space i (reserving 1 packet for terminal close at conf-limit - 1)
%% and flag client Initial discard upon sending the first Handshake packet (RFC 9001 Section 4.9.1).
% local
% -spec build_packet(qconn(), integer(), list(qframe()), integer()) -> {qconn(), string()}.
build_packet(C0, I, Fs, Now) ->
    Ku0 = qconn_ku(C0),
    C = case ((I =:= 2) andalso
        (acr_quic_tx:qslotku_tx_pkts(Ku0) >= al_wrap((acr_quic_tx:qslotku_conf_limit(Ku0) - 1)))) of
        true ->
            case al_truthy(acr_quic_tx:sku_can_initiate(Ku0, qspace_largest_acked(qconn_sp2(C0)))) of
                true -> rotate_tx_keys(C0);
                false -> fail(C0, 15, "AEAD_LIMIT_REACHED")
            end;
        false -> C0
    end,
    case al_truthy(conn_done(C)) of
        true -> al_cons(C, "");
        false ->
            Sp = cspace(C, I),
            Pn = qspace_next_pn(Sp),
            Elic = frames_eliciting(Fs),
            Tx = qspace_tx(Sp),
            RawFs = quic_encode_frames(Fs),
            Pkt = case (I =:= 2) of
                true ->
                    acr_quic_tx:sku_protect_1rtt(
                        qconn_ku(C),
                        qconn_dcid(C),
                        Pn,
                        qspace_largest_acked(Sp),
                        RawFs,
                        case al_truthy(has_path_frame(Fs)) of true -> amp_ok(C, 1200); false -> nil end
                    );
                false ->
                    acr_quic_tx:protect_space_pkt(
                        I,
                        qhs_cipher(qconn_hs(C)),
                        0,
                        qconn_dcid(C),
                        qconn_scid(C),
                        Pn,
                        qspace_largest_acked(Sp),
                        RawFs,
                        qkeys_key(Tx),
                        qkeys_iv(Tx),
                        qkeys_hp(Tx),
                        nil
                    )
            end,
            Cnt = qconn_cnt(C),
            App = case (I =:= 2) of true -> Elic; false -> nil end,
            Every = quicconfig_drop_every(qconn_cfg(C)),
            Drop = case al_truthy(App) of
                true ->
                    ((Every > 0) andalso (al_mod(qcnt_app_elic(Cnt), Every) =:= al_wrap((Every - 1))));
                false -> nil
            end,
            Cc = qconn_cc(C),
            Sp2 = qspace_with_next_pn(
                case al_truthy(Elic) of
                    true -> qspace_with_sent(Sp, sn_put(qspace_sent(Sp), make_qsent(Pn, Now, al_len(Pkt), Fs)));
                    false -> Sp
                end,
                al_wrap((Pn + 1))
            ),
            Cc2 = case al_truthy(Elic) of
                true ->
                    qcong_with_probes(
                        qcong_with_bif(Cc, al_wrap((qcong_bif(Cc) + al_len(Pkt)))),
                        imax(0, al_wrap((qcong_probes(Cc) - 1)))
                    );
                false -> Cc
            end,
            Cnt2 = qcnt_with_dropped(
                qcnt_with_app_elic(
                    qcnt_with_sent(Cnt, al_wrap((qcnt_sent(Cnt) + 1))),
                    al_wrap((qcnt_app_elic(Cnt) + case al_truthy(App) of
                        true -> 1;
                        false -> 0
                    end))
                ),
                al_wrap((qcnt_dropped(Cnt) + case al_truthy(Drop) of
                    true -> 1;
                    false -> 0
                end))
            ),
            C1 = case (I =:= 2) of
                true -> qconn_with_ku(C, acr_quic_tx:sku_inc_tx_pkts(qconn_ku(C)));
                false -> C
            end,
            C2 = case (al_truthy(qconn_client(C1)) andalso
                (I =:= 1) andalso
                al_truthy(keys_ok(qspace_tx(qconn_sp0(C1))))) of
                true -> qconn_with_discard(C1, (qconn_discard(C1) bor 1));
                false -> C1
            end,
            al_cons(add_tx(qconn_with_cnt(qconn_with_cc(cset(C2, I, Sp2), Cc2), Cnt2), al_len(Pkt)), case al_truthy(Drop) of
    true -> "";
    false -> Pkt
end)
    end.

%% Transmit accumulated burst acc via GSO/sendmmsg and update QGso only when telemetry changed.
% local
% !caps: !io
% -spec flush_gso(qconn(), list(string())) -> qconn().
flush_gso(C, Acc) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> C;
        false ->
            G0 = qconn_gso(C),
            G1 = acr_quic_tx:tx_gso_send(qconn_fd(C), qconn_ip(C), qconn_port(C), Acc, G0),
            case ((acr_quic_tx:qgso_ok(G0) =:= acr_quic_tx:qgso_ok(G1)) andalso
                (acr_quic_tx:qgso_bursts(G0) =:= acr_quic_tx:qgso_bursts(G1))) of
                true -> C;
                false -> qconn_with_gso(C, G1)
            end
    end.

%% Collect packets for space i up to burst cap and transmit via UDP_SEGMENT GSO with sendmmsg fallback.
% local
% !caps: !io
% -spec flush_batch(qconn(), integer(), integer(), integer(), integer(), list(string())) -> qconn().
flush_batch(C, I, Now, N, Lim, Acc) ->
    case ((N >= Lim) orelse
        al_truthy(conn_done(C)) orelse
        (not al_truthy(space_tx_ok(C, I))) orelse
        (not al_truthy(amp_ok(C, max_pkt())))) of
        true -> flush_gso(C, Acc);
        false ->
            R = next_packet(C, I),
            Fs = al_cdr(R),
            case (Fs =:= nil orelse Fs =:= []) of
                true -> flush_gso(al_car(R), Acc);
                false ->
                    Bp = build_packet(al_car(R), I, Fs, Now),
                    flush_batch(
                        al_car(Bp),
                        I,
                        Now,
                        al_wrap((N + 1)),
                        Lim,
                        case (al_len(al_cdr(Bp)) > 0) of
                            true -> al_cons(al_cdr(Bp), Acc);
                            false -> Acc
                        end
                    )
            end
    end.

%% Send packets in space i honouring CUBIC paced burst cap and anti-amplification budget.
% local
% !caps: !io
% -spec flush_space(qconn(), integer(), integer(), integer()) -> qconn().
flush_space(C, I, Now, N) ->
    case (not al_truthy(space_tx_ok(C, I))) of
        true -> C;
        false ->
            flush_batch(
                C,
                I,
                Now,
                N,
                case (I =:= 2) of
                    true -> acr_quic_cc:cubic_burst_cap(qconn_cc(C));
                    false -> 16
                end,
                nil
            )
    end.

%% Send any pending migration PATH_CHALLENGE/PATH_RESPONSE probe to the candidate peer address.
% local
% !caps: !io
% -spec flush_mig_probe(qconn()) -> qconn().
flush_mig_probe(C) ->
    P = qconn_path(C),
    Pkt = acr_quic_cc:qpath_probe(P),
    case (al_len(Pkt) =:= 0) of
        true -> C;
        false ->
            acr_net:acr_udp_send_to_opt(qconn_fd(C), acr_quic_cc:qpath_ip(P), acr_quic_cc:qpath_port(P), Pkt, 0),
            qconn_with_path(C, acr_quic_cc:qpath_with_probe(P, ""))
    end.

%% Discard the spaces flagged by the handshake once their final ACKs went out (no copy when none is flagged).
% local
% -spec apply_discards(qconn()) -> qconn().
apply_discards(C) ->
    D = qconn_discard(C),
    C1 = case ((D band 1) =:= 1) of
        true -> discard_space(C, 0);
        false -> C
    end,
    C2 = case ((D band 2) =:= 2) of
        true -> discard_space(C1, 1);
        false -> C1
    end,
    case (D =:= 0) of
        true -> C;
        false -> qconn_with_discard(C2, 0)
    end.

%% Transmit everything that is ready in all spaces; closing connections only repeat their close.
% local
% !caps: !io
% -spec flush(qconn(), integer()) -> qconn().
flush(C, Now) ->
    case (qconn_state(C) =:= 3) of
        true -> C;
        false -> case (qconn_state(C) =:= 2) of
            true -> case (not al_truthy(qconn_close_due(C))) of
                true -> C;
                false -> case (not al_truthy(amp_ok(C, al_len(qconn_close_dgram(C))))) of
                    true -> qconn_with_close_due(C, nil);
                    false -> acr_net:acr_udp_send_to_opt(qconn_fd(C), qconn_ip(C), qconn_port(C), qconn_close_dgram(C), 0),
                    add_tx(
                        qconn_with_close_resends(qconn_with_close_due(C, nil), al_wrap((qconn_close_resends(C) + 1))),
                        al_len(qconn_close_dgram(C))
                    )
                end
            end;
            false -> apply_discards(flush_space(flush_space(flush_space(flush_mig_probe(C), 0, Now, 0), 1, Now, 0), 2, Now, 0))
        end
    end.

%% Highest space with send keys, preferring 1-RTT for application closes.
% local
% -spec close_space(qconn()) -> integer().
close_space(C) ->
    acr_quic_tx:close_space_idx(
        keys_ok(qspace_tx(qconn_sp0(C))),
        keys_ok(qspace_tx(qconn_sp1(C))),
        acr_quic_tx:sku_live_p(qconn_ku(C)),
        qconn_state(C)
    ).

%% Send CONNECTION_CLOSE immediately and enter the closing state, enforcing the 1-RTT AEAD send budget.
% local
% !caps: !io
% -spec local_close(qconn(), boolean(), integer(), string(), integer()) -> qconn().
local_close(C, App, Code, Reason, Now) ->
    I = close_space(C),
    F = case (al_truthy(App) andalso (I =:= 2)) of
        true -> {fconnclose, true, Code, 0, Reason};
        false ->
            {fconnclose, nil, case al_truthy(App) of
    true -> 12;
    false -> Code
end, 0, Reason}
    end,
    Sp = case (I < 0) of
        true -> cspace(C, 0);
        false -> cspace(C, I)
    end,
    Tx = qspace_tx(Sp),
    Ku = qconn_ku(C),
    InBudget = ((not (I =:= 2)) orelse (acr_quic_tx:qslotku_tx_pkts(Ku) < acr_quic_tx:qslotku_conf_limit(Ku))),
    Pkt = case al_truthy(InBudget) of
        true ->
            case (I =:= 2) of
                true ->
                    acr_quic_tx:sku_protect_1rtt(
                        Ku,
                        qconn_dcid(C),
                        qspace_next_pn(Sp),
                        qspace_largest_acked(Sp),
                        quic_encode_frame(F),
                        nil
                    );
                false ->
                    acr_quic_tx:protect_space_pkt(
                        I,
                        qhs_cipher(qconn_hs(C)),
                        0,
                        qconn_dcid(C),
                        qconn_scid(C),
                        qspace_next_pn(Sp),
                        qspace_largest_acked(Sp),
                        quic_encode_frame(F),
                        qkeys_key(Tx),
                        qkeys_iv(Tx),
                        qkeys_hp(Tx),
                        nil
                    )
            end;
        false -> ""
    end,
    Sendable = case (al_len(Pkt) > 0) of true -> amp_ok(C, al_len(Pkt)); false -> nil end,
    _S = case al_truthy(Sendable) of
        true -> acr_net:acr_udp_send_to_opt(qconn_fd(C), qconn_ip(C), qconn_port(C), Pkt, 0);
        false -> nil
    end,
    C1 = case ((I =:= 2) andalso (al_len(Pkt) > 0)) of
        true -> qconn_with_ku(C, acr_quic_tx:sku_inc_tx_pkts(Ku));
        false -> C
    end,
    add_tx(
        qconn_with_local_code(qconn_with_close_dgram(qconn_with_state(C1, 2), Pkt), Code),
        case al_truthy(Sendable) of
            true -> al_len(Pkt);
            false -> 0
        end
    ).

make_rdres(C, Status, Data, Fin) -> #rdres{c = C, status = Status, data = Data, fin = Fin}.
rdres_p(X) -> is_record(X, rdres).
rdres_c(#rdres{c = Val}) -> Val.
rdres_with_c(Rec, Val) -> Rec#rdres{c = Val}.
rdres_status(#rdres{status = Val}) -> Val.
rdres_with_status(Rec, Val) -> Rec#rdres{status = Val}.
rdres_data(#rdres{data = Val}) -> Val.
rdres_with_data(Rec, Val) -> Rec#rdres{data = Val}.
rdres_fin(#rdres{fin = Val}) -> Val.
rdres_with_fin(Rec, Val) -> Rec#rdres{fin = Val}.

%% Raise the receive windows after the application consumed n bytes; a stopped or reset stream gets only MAX_DATA.
% local
% -spec consume_credit(qconn(), qstream(), integer()) -> qconn().
consume_credit(C, St, N) ->
    Cfg = qconn_cfg(C),
    W = case (qstream_rx_reset(St) =:= -1) of
        true -> quicconfig_max_stream_data(Cfg);
        false -> 0
    end,
    R = flow_consume_credit(St, qconn_flow(C), W, quicconfig_max_data(Cfg), N),
    C1 = qconn_with_flow(put_stream(C, creditres_st(R)), creditres_fl(R)),
    C2 = case (creditres_smax(R) > 0) of
        true -> queue_frame(C1, 2, {fmaxstreamdata, qstream_id(St), creditres_smax(R)});
        false -> C1
    end,
    case (creditres_cmax(R) > 0) of
        true -> queue_frame(C2, 2, {fmaxdata, creditres_cmax(R)});
        false -> C2
    end.

%% Deliver everything readable on stream sid.
% local
% -spec read_ready(qconn(), integer()) -> rdres().
read_ready(C, Sid) ->
    case (not maps:is_key(Sid, qconn_streams(C))) of
        true -> make_rdres(C, 2, "", nil);
        false ->
            St = maps:get(Sid, qconn_streams(C), nil),
            Fin = ((qstream_rx_fin(St) >= 0) andalso (qstream_rx_off(St) =:= qstream_rx_fin(St))),
            case (qstream_rx_reset(St) >= 0) of
                true -> make_rdres(C, 2, "", nil);
                false -> case (qstream_rx_ready_len(St) > 0) of
                    true -> P = acr_quic_tx:pull_rx_chunks(qstream_rx_ready(St), qstream_rx_ready_len(St), Fin, 3600),
                    Data = acr_quic_tx:rxpull_data(P),
                    Pfin = acr_quic_tx:rxpull_fin(P),
                    St2 = qstream_with_fin_delivered(
                        qstream_with_rx_ready_len(
                            qstream_with_rx_ready(St, acr_quic_tx:rxpull_rest(P)),
                            acr_quic_tx:rxpull_rest_len(P)
                        ),
                        Pfin
                    ),
                    C1 = consume_credit(C, St2, al_len(Data)),
                    make_rdres(
                        case al_truthy(Pfin) of
                            true -> maybe_gc(C1, Sid);
                            false -> C1
                        end,
                        1,
                        Data,
                        Pfin
                    );
                    false -> case al_truthy(Fin) of
                        true -> make_rdres(maybe_gc(put_stream(C, qstream_with_fin_delivered(St, true)), Sid), 1, "", true);
                        false -> case (qconn_state(C) >= 2) of
                            true -> make_rdres(C, 2, "", nil);
                            false -> case (al_truthy(local_sid(C, Sid)) andalso al_truthy(uni_sid(Sid))) of
                                true -> make_rdres(C, 2, "", nil);
                                false -> make_rdres(C, 0, "", nil)
                            end
                        end
                    end
                end
            end
    end.

%% Send a read reply in either QRRpc (for combined open+send+recv) or QRData shape.
% local
% !caps: !actors
% -spec reply_read(qpend(), string(), boolean(), boolean()) -> boolean().
reply_read(P, Data, Fin, Ok) ->
    (qpend_reply(P) ! case al_truthy(qpend_rpc(P)) of
    true -> {qrrpc, qpend_tag(P), qpend_sid(P), Data, Fin, Ok};
    false -> {qrdata, qpend_tag(P), Data, Fin, Ok}
end).

%% Answer or keep pending stream reads (c is returned as is when every waiter keeps waiting).
% local
% !caps: !actors
% -spec service_reads(qconn(), list(qpend()), list(qpend()), integer()) -> qconn().
service_reads(C, Ps, Keep, Now) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case (al_len(Keep) =:= al_len(qconn_reads(C))) of
                true -> C;
                false -> qconn_with_reads(C, lists:reverse(Keep))
            end;
        false ->
            P = al_car(Ps),
            R = read_ready(C, qpend_sid(P)),
            St = rdres_status(R),
            case (St =:= 1) of
                true -> reply_read(P, rdres_data(R), rdres_fin(R), true),
                service_reads(rdres_c(R), al_cdr(Ps), Keep, Now);
                false -> case (St =:= 2) of
                    true -> reply_read(P, "", nil, nil),
                    service_reads(rdres_c(R), al_cdr(Ps), Keep, Now);
                    false -> case (qpend_deadline(P) =< Now) of
                        true -> reply_read(P, "", nil, true),
                        service_reads(rdres_c(R), al_cdr(Ps), Keep, Now);
                        false -> service_reads(rdres_c(R), al_cdr(Ps), al_cons(P, Keep), Now)
                    end
                end
            end
    end.

%% Reply to an accept-stream waiter, optionally bundling ready bidi request bytes + FIN (rpc = t).
% local
% !caps: !actors
% -spec deliver_accept(qconn(), qpend(), integer()) -> qconn().
deliver_accept(C, P, Sid) ->
    case (not al_truthy(qpend_rpc(P))) of
        true ->
            (qpend_reply(P) ! {qrint, qpend_tag(P), Sid}),
            C;
        false ->
            R = case al_truthy(uni_sid(Sid)) of
                true -> make_rdres(C, 0, "", nil);
                false -> read_ready(C, Sid)
            end,
            case (rdres_status(R) =:= 1) of
                true ->
                    (qpend_reply(P) ! {qrrpc, qpend_tag(P), Sid, rdres_data(R), rdres_fin(R), true}),
                    rdres_c(R);
                false ->
                    (qpend_reply(P) ! {qrrpc, qpend_tag(P), Sid, "", nil, true}),
                    C
            end
    end.

%% Hand newly opened peer streams to waiting accept-stream calls.
% local
% !caps: !actors
% -spec service_accepts(qconn(), list(qpend()), list(qpend()), integer()) -> qconn().
service_accepts(C, Ps, Keep, Now) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case (al_len(Keep) =:= al_len(qconn_accepts(C))) of
                true -> C;
                false -> qconn_with_accepts(C, lists:reverse(Keep))
            end;
        false ->
            P = al_car(Ps),
            Ns = qconn_new_streams(C),
            case (not (Ns =:= nil orelse Ns =:= [])) of
                true -> service_accepts(
                    deliver_accept(qconn_with_new_streams(C, al_cdr(Ns)), P, al_car(Ns)),
                    al_cdr(Ps),
                    Keep,
                    Now
                );
                false -> case ((qconn_state(C) >= 2) orelse (qpend_deadline(P) =< Now)) of
                    true -> (qpend_reply(P) ! case al_truthy(qpend_rpc(P)) of
    true -> {qrrpc, qpend_tag(P), -1, "", nil, nil};
    false -> {qrint, qpend_tag(P), -1}
end),
                    service_accepts(C, al_cdr(Ps), Keep, Now);
                    false -> service_accepts(C, al_cdr(Ps), al_cons(P, Keep), Now)
                end
            end
    end.

%% Answer handshake completion waiters.
% local
% !caps: !actors
% -spec service_readys(qconn(), list(qpend()), list(qpend()), integer()) -> qconn().
service_readys(C, Ps, Keep, Now) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case (al_len(Keep) =:= al_len(qconn_readys(C))) of
                true -> C;
                false -> qconn_with_readys(C, lists:reverse(Keep))
            end;
        false ->
            P = al_car(Ps),
            case ((qconn_state(C) >= 1) orelse (qpend_deadline(P) =< Now)) of
                true -> (qpend_reply(P) ! {qrbool, qpend_tag(P), (qconn_state(C) =:= 1)}),
                service_readys(C, al_cdr(Ps), Keep, Now);
                false -> service_readys(C, al_cdr(Ps), al_cons(P, Keep), Now)
            end
    end.

%% Answer every kind of pending call (skipping empty waiter lists to avoid redundant QConn copies).
% local
% !caps: !actors
% -spec service(qconn(), integer()) -> qconn().
service(C, Now) ->
    C1 = case al_null(qconn_reads(C)) of
        true -> C;
        false -> service_reads(C, qconn_reads(C), nil, Now)
    end,
    C2 = case al_null(qconn_accepts(C1)) of
        true -> C1;
        false -> service_accepts(C1, qconn_accepts(C1), nil, Now)
    end,
    case al_null(qconn_readys(C2)) of
        true -> C2;
        false -> service_readys(C2, qconn_readys(C2), nil, Now)
    end.

%% Snapshot connection statistics.
% local
% -spec stats_of(qconn()) -> quicstats().
stats_of(C) ->
    Cc = qconn_cc(C),
    Cnt = qconn_cnt(C),
    make_quicstats(
        qconn_state(C),
        qcong_cwnd(Cc),
        imin(qcong_ssthresh(Cc), 1000000000),
        qcong_bif(Cc),
        qcnt_sent(Cnt),
        qcnt_recv(Cnt),
        qcnt_lost(Cnt),
        qcnt_retx(Cnt),
        qcnt_dropped(Cnt),
        al_wrap(al_div(qcong_srtt(Cc), 1000)),
        qconn_peer_code(C),
        qconn_local_code(C),
        al_len(qconn_streams(C)),
        qconn_dcid(C)
    ).

%% Open a local stream if the peer's stream limit allows; returns (conn . sid or -1).
% local
% -spec api_open(qconn(), boolean()) -> {qconn(), integer()}.
api_open(C, Bidi) ->
    case (not (qconn_state(C) =:= 1)) of
        true -> al_cons(C, -1);
        false ->
            R = flow_open_stream(qconn_flow(C), qconn_client(C), Bidi, quicconfig_max_stream_data(qconn_cfg(C))),
            case (R =:= nil orelse R =:= []) of
                true -> al_cons(C, -1);
                false -> al_cons(qconn_with_flow(put_stream(C, al_cdr(R)), al_car(R)), qstream_id(al_cdr(R)))
            end
    end.

%% Buffer application data (and FIN) on a stream we may send on.
% local
% -spec api_send(qconn(), integer(), string(), boolean()) -> {qconn(), boolean()}.
api_send(C, Sid, Data, Fin) ->
    case ((not maps:is_key(Sid, qconn_streams(C))) orelse (not (qconn_state(C) =:= 1))) of
        true -> [C];
        false ->
            St = maps:get(Sid, qconn_streams(C), nil),
            case (al_truthy(qstream_tx_fin(St)) orelse
                al_truthy(qstream_tx_reset(St)) orelse
                (al_truthy(uni_sid(Sid)) andalso (not al_truthy(local_sid(C, Sid))))) of
                true -> [C];
                false -> al_cons(enqueue_send(put_stream(C, acr_quic_tx:stream_append_tx(St, Data, Fin)), Sid), true)
            end
    end.

%% Earliest pending-call deadline.
% local
% -spec pend_deadline(list(qpend()), integer()) -> integer().
pend_deadline(Ps, Best) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Best;
        false -> pend_deadline(al_cdr(Ps), dl_min(Best, qpend_deadline(al_car(Ps))))
    end.

%% Next timer deadline: loss, PTO, call deadlines, idle and handshake timeouts, close drain and linger.
% local
% -spec next_deadline(qconn()) -> integer().
next_deadline(C) ->
    Calls = pend_deadline(qconn_reads(C), pend_deadline(qconn_accepts(C), pend_deadline(qconn_readys(C), -1))),
    Cr = qconn_close_req(C),
    acr_quic_tx:ku_next_deadline(
        qconn_state(C),
        qconn_client(C),
        Calls,
        case (Cr =:= nil orelse Cr =:= []) of
            true -> -1;
            false -> qpend_deadline(Cr)
        end,
        qconn_linger(C),
        qconn_born(C),
        hs_timeout_ns(C),
        qconn_last_rx(C),
        quicconfig_idle_ms(qconn_cfg(C)),
        pto_any(C),
        loss_deadline(C, 0),
        loss_deadline(C, 1),
        loss_deadline(C, 2)
    ).

%% Timer expiry: time-threshold losses, PTO probes, prev-phase key expiry, idle and server handshake timeouts.
% local
% -spec on_timer(qconn(), integer()) -> qconn().
on_timer(C, Now) ->
    case (qconn_state(C) >= 2) of
        true -> C;
        false ->
            C0 = expire_prev_ku(C, Now),
            C1 = detect_loss(detect_loss(detect_loss(C0, 0, Now), 1, Now), 2, Now),
            Pto = pto_any(C1),
            C2 = case ((Pto >= 0) andalso (Pto =< Now)) of
                true -> on_pto(C1);
                false -> C1
            end,
            case al_truthy(acr_quic_tx:conn_idle_expired(
                Now,
                qconn_last_rx(C2),
                quicconfig_idle_ms(qconn_cfg(C2)),
                qconn_client(C2),
                qconn_state(C2),
                qconn_born(C2),
                hs_timeout_ns(C2)
            )) of
                true -> qconn_with_state(C2, 3);
                false -> C2
            end
    end.

%% Apply fatal errors and graceful close requests, notify the endpoint and set the linger deadline
%% (1 s for server connections sharing the listener socket, 3 s for clients owning their socket).
% local
% !caps: (!io !actors)
% -spec check_close(qconn(), integer()) -> qconn().
check_close(C, Now) ->
    Cr = qconn_close_req(C),
    DoneAll = (al_null(qconn_sendq(C)) andalso
        al_null(qspace_pending(qconn_sp2(C))) andalso
        (sn_count(qspace_sent(qconn_sp2(C))) =:= 0)),
    C1 = case ((qconn_err_code(C) >= 0) andalso (qconn_state(C) < 2)) of
        true -> local_close(C, nil, qconn_err_code(C), qconn_err_reason(C), Now);
        false -> case ((not (Cr =:= nil orelse Cr =:= [])) andalso
            (qconn_state(C) < 2) andalso
            ((qconn_state(C) =:= 0) orelse al_truthy(DoneAll) orelse (qpend_deadline(Cr) =< Now))) of
            true -> local_close(C, true, qconn_close_code(C), qconn_close_reason(C), Now);
            false -> C
        end
    end,
    Done = (qconn_state(C1) >= 2),
    Cr1 = qconn_close_req(C1),
    C2 = case ((not al_truthy(Done)) orelse (Cr1 =:= nil orelse Cr1 =:= [])) of
        true -> C1;
        false ->
            (qpend_reply(Cr1) ! {qrbool, qpend_tag(Cr1), true}),
            qconn_with_close_req(C1, nil)
    end,
    Ep = qconn_endpoint(C2),
    case (al_truthy(Done) andalso (qconn_linger(C2) =:= 0)) of
        true ->
            case (Ep =:= nil orelse Ep =:= []) of
                true -> nil;
                false ->
                    (Ep ! {qconndown, case (qconn_state(C2) =:= 2) of
    true -> [qconn_odcid(C2)];
    false -> al_cons(qconn_odcid(C2), acr_quic_cc:cids_local_list(qconn_cids(C2)))
end})
            end,
            qconn_with_linger(
                C2,
                al_wrap((Now + case al_truthy(qconn_client(C2)) of
                    true -> 3000000000;
                    false -> 1000000000
                end))
            );
        false -> C2
    end.

%% Tell the endpoint a server connection is ready to be accepted (once).
% local
% !caps: !actors
% -spec announce(qconn()) -> qconn().
announce(C) ->
    Ep = qconn_endpoint(C),
    case (al_truthy(qconn_announced(C)) orelse
        (not (qconn_state(C) =:= 1)) orelse
        (Ep =:= nil orelse Ep =:= [])) of
        true -> C;
        false ->
            (Ep ! {qconnup, self()}),
            qconn_with_announced(C, true)
    end.

%% Absorb further queued datagrams before flushing so one flush acknowledges a burst.
% local
% !caps: (!io !actors)
% -spec drain_dgrams(qconn(), integer()) -> qconn().
drain_dgrams(C, N) ->
    case (N >= 32) of
        true -> C;
        false ->
            receive
                {qdgram, D, Ip, Port} -> drain_dgrams(on_dgram(C, D, Ip, Port, sys_time_ns()), al_wrap((N + 1)));
                {qdgrams, Ds} -> drain_dgrams(on_dgrams(C, Ds, sys_time_ns()), al_wrap((N + al_len(Ds))))
            after 0 ->
                C
            end
    end.

%% Rebind the client UDP socket to a fresh ephemeral port and initiate RFC 9000 Section 9 active
%% migration: refuse if peer sent disable_active_migration (0x0c) or no unused spare peer CID exists
%% (Section 9.5), rotate DCID, retire the old CID, and send a padded PATH_CHALLENGE awaiting response.
% local
% !caps: (!io !actors)
% -spec api_migrate(qconn()) -> {qconn(), boolean()}.
api_migrate(C) ->
    Ok = case al_truthy(qconn_client(C)) of
        true ->
            ((qconn_state(C) =:= 1) andalso (not al_truthy(qflow_peer_no_mig(qconn_flow(C)))));
        false -> nil
    end,
    Popped = case al_truthy(Ok) of
        true -> acr_quic_cc:cids_pop_peer(qconn_cids(C));
        false -> nil
    end,
    B = case (Popped =:= nil orelse Popped =:= []) of
        true -> nil;
        false -> acr_quic_tx:bind_any_udp(qconn_ip(C))
    end,
    case ((Popped =:= nil orelse Popped =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> [C];
        false ->
            Nfd = al_car(B),
            Me = self(),
            Nrd = spawn(fun() -> al_apply(fun() -> reader_start(Nfd, Me) end, nil) end),
            _M = erlang:monitor(process, Nrd),
            OldRd = qconn_rd(C),
            _Cl = case (OldRd =:= nil orelse OldRd =:= []) of
                true -> true;
                false -> acr_quic_tx:close_after_reader_generic(OldRd, qconn_fd(C))
            end,
            Nt = acr_quic_cc:path_next_token(qconn_path(C), qconn_ip(C), qconn_port(C)),
            P1 = acr_quic_cc:path_record_client_chal(al_car(Nt), al_cdr(Nt), sys_time_ns()),
            C1 = qconn_with_dcid(
                qconn_with_cids(qconn_with_path(qconn_with_rd(qconn_with_fd(C, Nfd), Nrd), P1), al_car(Popped)),
                al_cdr(al_cdr(Popped))
            ),
            C2 = queue_frame(
                queue_frame(C1, 2, {fpathchallenge, al_cdr(Nt)}),
                2,
                {fretireconnid, al_car(al_cdr(Popped))}
            ),
            al_cons(C2, true)
    end.

%% Synchronize newly issued or retired local CIDs with the endpoint's routing table before flushing.
% local
% !caps: !actors
% -spec sync_ep_cids(qconn()) -> qconn().
sync_ep_cids(C) ->
    Ep = qconn_endpoint(C),
    Cs = qconn_cids(C),
    case ((Ep =:= nil orelse Ep =:= []) orelse
        (al_null(acr_quic_cc:qcids_ep_reg(Cs)) andalso al_null(acr_quic_cc:qcids_ep_unreg(Cs)))) of
        true -> C;
        false ->
            case al_null(acr_quic_cc:qcids_ep_reg(Cs)) of
                true -> nil;
                false -> (Ep ! {qregcids, self(), acr_quic_cc:qcids_ep_reg(Cs)})
            end,
            case al_null(acr_quic_cc:qcids_ep_unreg(Cs)) of
                true -> nil;
                false -> (Ep ! {qconndown, acr_quic_cc:qcids_ep_unreg(Cs)})
            end,
            qconn_with_cids(C, acr_quic_cc:cids_clear_ep(Cs))
    end.

%% Answer every pending call before the connection actor exits, deterministically wipe all 1-RTT SecretSlots,
%% and close client reader/socket if owned.
% local
% !caps: (!io !actors)
% -spec conn_exit(qconn()) -> atom().
conn_exit(C) ->
    acr_quic_tx:sku_wipe_bang(qconn_ku(C)),
    service(C, al_wrap((sys_time_ns() + 1000000000000000))),
    begin
        Rd = qconn_rd(C),
        case (al_truthy(qconn_client(C)) andalso (not (Rd =:= nil orelse Rd =:= []))) of
            true -> acr_quic_tx:close_after_reader_generic(Rd, qconn_fd(C));
            false -> nil
        end
    end,
    closed.

%% Advance transmission and timers before handling a message already dequeued by the send batcher.
% local
% !caps: (!io !actors)
% -spec conn_step_next(qconn(), qmsg() | nil) -> atom().
conn_step_next(C, Next) ->
    Now = sys_time_ns(),
    C1 = sync_ep_cids(check_close(C, Now)),
    C2 = announce(flush(C1, Now)),
    C3 = service(C2, Now),
    case ((qconn_state(C3) >= 2) andalso (qconn_linger(C3) > 0) andalso (Now >= qconn_linger(C3))) of
        true -> conn_exit(C3);
        false -> case (Next =:= nil orelse Next =:= []) of
            true -> conn_loop(C3);
            false -> conn_on_msg(C3, Next)
        end
    end.

%% Run the normal connection progress step when no message has yet been dequeued.
% local
% !caps: (!io !actors)
% -spec conn_step(qconn()) -> atom().
conn_step(C) ->
    conn_step_next(C, nil).

%% Initiate an RFC 9001 Section 6.2 self-initiated Key Update when allowed; returns (conn . ok).
% local
% -spec api_key_update(qconn()) -> {qconn(), boolean()}.
api_key_update(C) ->
    case ((qconn_state(C) =:= 1) andalso
        al_truthy(acr_quic_tx:sku_can_initiate(qconn_ku(C), qspace_largest_acked(qconn_sp2(C))))) of
        true -> al_cons(queue_frame(rotate_tx_keys(C), 2, {fping}), true);
        false -> [C]
    end.

%% Append a waiter for reply/tag on sid that expires tmo ms from now (rpc t answers with QRRpc).
% local
% !caps: !io
% -spec park(list(qpend()), pid(), integer(), integer(), integer(), boolean()) -> list(qpend()).
park(Ps, Reply, Tag, Sid, Tmo, Rpc) ->
    (Ps ++ [make_qpend(Reply, Tag, Sid, deadline_after(sys_time_ns(), Tmo), Rpc)]).

%% Handle QRecv on the fast path: reply immediately if data/EOF/error is already buffered, else park.
% local
% !caps: (!io !actors)
% -spec handle_recv(qconn(), pid(), integer(), integer(), integer()) -> atom().
handle_recv(C, Reply, Tag, Sid, Tmo) ->
    R = read_ready(C, Sid),
    St = rdres_status(R),
    case (St =:= 1) of
        true -> (Reply ! {qrdata, Tag, rdres_data(R), rdres_fin(R), true}),
        C1 = rdres_c(R),
        case al_null(qspace_pending(qconn_sp2(C1))) of
            true -> conn_loop(C1);
            false -> conn_step(C1)
        end;
        false -> case (St =:= 2) of
            true -> (Reply ! {qrdata, Tag, "", nil, nil}),
            conn_loop(C);
            false -> case (Tmo =< 0) of
                true -> (Reply ! {qrdata, Tag, "", nil, true}),
                conn_loop(C);
                false -> conn_loop(qconn_with_reads(C, park(qconn_reads(C), Reply, Tag, Sid, Tmo, nil)))
            end
        end
    end.

%% Queue an RPC's final write and park its reader, or report that the stream cannot send.
% local
% !caps: (!io !actors)
% -spec queue_rpc(qconn(), pid(), integer(), integer(), string(), integer()) -> qconn().
queue_rpc(C, Reply, Tag, Sid, Data, Tmo) ->
    R = case (Sid < 0) of
        true -> [C];
        false -> api_send(C, Sid, Data, true)
    end,
    C1 = al_car(R),
    case al_truthy(al_cdr(R)) of
        true -> qconn_with_reads(C1, park(qconn_reads(C1), Reply, Tag, Sid, Tmo, true));
        false ->
            (Reply ! {qrrpc, Tag, Sid, "", nil, nil}),
            C1
    end.

%% Open a stream unless gated and GOAWAY has frozen opens; returns (conn . sid or -1).
% local
% -spec gated_open(qconn(), boolean(), boolean()) -> {qconn(), integer()}.
gated_open(C, Bidi, Gated) ->
    case (al_truthy(Gated) andalso (qconn_app_goaway(C) >= 0)) of
        true -> al_cons(C, -1);
        false -> api_open(C, Bidi)
    end.

%% Open a stream and buffer data (and FIN) on it, replying with its id or -1.
% local
% !caps: !actors
% -spec open_send(qconn(), pid(), integer(), boolean(), string(), boolean(), boolean()) -> qconn().
open_send(C, Reply, Tag, Bidi, Data, Fin, Gated) ->
    Ro = gated_open(C, Bidi, Gated),
    Rs = case (al_cdr(Ro) < 0) of
        true -> [al_car(Ro)];
        false -> api_send(al_car(Ro), al_cdr(Ro), Data, Fin)
    end,
    (Reply ! {qrint, Tag, case al_truthy(al_cdr(Rs)) of
    true -> al_cdr(Ro);
    false -> -1
end}),
    al_car(Rs).

%% Apply a stream write command as (conn . bytes written), or nil for any other message; a multiplexed RPC
%% allocates its bidirectional stream unless GOAWAY has frozen opens.
% local
% !caps: (!io !actors)
% -spec write_msg(qconn(), qmsg()) -> {qconn(), integer()} | nil.
write_msg(C, Msg) ->
    case Msg of
        {qsendasync, Sid, Data, Fin} -> al_cons(al_car(api_send(C, Sid, Data, Fin)), al_len(Data));
        {qsendpart, Sid_1, Data_1} -> al_cons(al_car(api_send(C, Sid_1, Data_1, nil)), al_len(Data_1));
        {qopensendrecv, Reply, Tag, Data_2, Tmo} -> R = gated_open(C, true, true),
        al_cons(queue_rpc(al_car(R), Reply, Tag, al_cdr(R), Data_2, Tmo), al_len(Data_2));
        {qsendrecv, Reply_1, Tag_1, Sid_2, Data_3, Tmo_1} -> al_cons(queue_rpc(C, Reply_1, Tag_1, Sid_2, Data_3, Tmo_1), al_len(Data_3));
        _ -> nil
    end.

%% Gather at most 16 slab-sized writes without waiting (a larger write ends the burst). Process received
%% datagrams before servicing readers, so DATA already dequeued can satisfy a read whose deadline fell during the burst.
% local
% !caps: (!io !actors)
% -spec conn_send_burst(qconn(), integer()) -> atom().
conn_send_burst(C, Left) ->
    case (Left =< 0) of
        true -> conn_step(C);
        false ->
            receive
                {qdgram, D, Ip, Port} -> conn_step(drain_dgrams(on_dgram(C, D, Ip, Port, sys_time_ns()), 0));
                {qdgrams, Ds} -> conn_step(drain_dgrams(on_dgrams(C, Ds, sys_time_ns()), 0));
                [down, _, _] -> conn_step(C);
                Next -> W = write_msg(C, Next),
                case (W =:= nil orelse W =:= []) of
                    true -> conn_step_next(C, Next);
                    false ->
                        conn_send_burst(
                            al_car(W),
                            case (al_cdr(W) > 3600) of
                                true -> 0;
                                false -> al_wrap((Left - 1))
                            end
                        )
                end
            after 0 ->
                conn_step(C)
            end
    end.

%% Wait for the first message or timer before starting another connection turn.
% local
% !caps: (!io !actors)
% -spec conn_loop(qconn()) -> atom().
conn_loop(C) ->
    Dl = next_deadline(C),
    Ms = case (Dl < 0) of
        true -> 60000;
        false -> imax(0, imin(60000, al_wrap(al_div(al_wrap((al_wrap((Dl - sys_time_ns())) + 999999)), 1000000))))
    end,
    receive
        [down, _, _] -> conn_loop(C);
        Msg -> conn_on_msg(C, Msg)
    after Ms ->
        conn_step(on_timer(C, sys_time_ns()))
    end.

%% Enforce absolute handshake deadline even during continuous datagram traffic.
% local
% -spec check_hs_deadline(qconn(), integer()) -> qconn().
check_hs_deadline(C, Now) ->
    case ((not al_truthy(qconn_client(C))) andalso
        (qconn_state(C) =:= 0) andalso
        al_truthy(acr_quic_tx:conn_idle_expired(
            Now,
            qconn_last_rx(C),
            quicconfig_idle_ms(qconn_cfg(C)),
            nil,
            0,
            qconn_born(C),
            hs_timeout_ns(C)
        ))) of
        true -> qconn_with_state(C, 3);
        false -> C
    end.

%% Dispatch one connection command or network datagram, preserving the per-stream send order.
% local
% !caps: (!io !actors)
% -spec conn_on_msg(qconn(), qmsg()) -> atom().
conn_on_msg(C, Msg) ->
    case Msg of
        {qdgram, D, Ip, Port} -> Now = sys_time_ns(),
        conn_step(check_hs_deadline(drain_dgrams(on_dgram(C, D, Ip, Port, Now), 0), Now));
        {qdgrams, Ds} -> Now_1 = sys_time_ns(),
        conn_step(check_hs_deadline(drain_dgrams(on_dgrams(C, Ds, Now_1), 0), Now_1));
        {qopen, Reply, Tag, Bidi} -> R = api_open(C, Bidi),
        (Reply ! {qrint, Tag, al_cdr(R)}),
        conn_loop(al_car(R));
        {qsend, Reply_1, Tag_1, Sid, Data, Fin} -> R_1 = api_send(C, Sid, Data, Fin),
        (Reply_1 ! {qrbool, Tag_1, al_cdr(R_1)}),
        conn_step(al_car(R_1));
        {qsendpart, Sid_1, Data_1} -> conn_loop(al_car(api_send(C, Sid_1, Data_1, nil)));
        {qopensend, Reply_2, Tag_2, Bidi_1, Data_2, Fin_1} -> conn_step(open_send(C, Reply_2, Tag_2, Bidi_1, Data_2, Fin_1, nil));
        {qopenbuf, Reply_3, Tag_3, Data_3} -> conn_loop(open_send(C, Reply_3, Tag_3, true, Data_3, nil, true));
        {qsetgoaway, Reply_4, Tag_4, Id} -> (Reply_4 ! {qrbool, Tag_4, true}),
        conn_loop(qconn_with_app_goaway(C, Id));
        {qrecv, Reply_5, Tag_5, Sid_2, Tmo} -> handle_recv(C, Reply_5, Tag_5, Sid_2, Tmo);
        {qreset, Reply_6, Tag_6, Sid_3, Code} -> Ok = ((qconn_state(C) =:= 1) andalso
            maps:is_key(Sid_3, qconn_streams(C)) andalso
            (not (al_truthy(uni_sid(Sid_3)) andalso (not al_truthy(local_sid(C, Sid_3)))))),
        (Reply_6 ! {qrbool, Tag_6, Ok}),
        conn_step(
            case al_truthy(Ok) of
                true -> reset_local(C, Sid_3, Code);
                false -> C
            end
        );
        {qabort, Sid_4, Code_1} -> conn_step(abort_stream(C, Sid_4, Code_1));
        {qacceptstream, Reply_7, Tag_7, Tmo_1} -> Ns = qconn_new_streams(C),
        case (not (Ns =:= nil orelse Ns =:= [])) of
            true ->
                (Reply_7 ! {qrint, Tag_7, al_car(Ns)}),
                conn_loop(qconn_with_new_streams(C, al_cdr(Ns)));
            false -> conn_step(qconn_with_accepts(C, park(qconn_accepts(C), Reply_7, Tag_7, -1, Tmo_1, nil)))
        end;
        {qacceptstreamdata, Reply_8, Tag_8, Tmo_2} -> Ns_1 = qconn_new_streams(C),
        case (not (Ns_1 =:= nil orelse Ns_1 =:= [])) of
            true ->
                C1 = deliver_accept(
                    qconn_with_new_streams(C, al_cdr(Ns_1)),
                    make_qpend(Reply_8, Tag_8, -1, 0, true),
                    al_car(Ns_1)
                ),
                case al_null(qspace_pending(qconn_sp2(C1))) of
                    true -> conn_loop(C1);
                    false -> conn_step(C1)
                end;
            false -> conn_loop(qconn_with_accepts(C, park(qconn_accepts(C), Reply_8, Tag_8, -1, Tmo_2, true)))
        end;
        {qwaitready, Reply_9, Tag_9, Tmo_3} -> conn_step(qconn_with_readys(C, park(qconn_readys(C), Reply_9, Tag_9, -1, Tmo_3, nil)));
        {qclose, Reply_10, Tag_10, Code_2, Reason} -> case ((qconn_state(C) >= 2) orelse (not al_null(qconn_close_req(C)))) of
            true ->
                (Reply_10 ! {qrbool, Tag_10, true}),
                conn_step(C);
            false ->
                conn_step(
                    qconn_with_close_reason(
                        qconn_with_close_code(
                            qconn_with_close_req(C, make_qpend(Reply_10, Tag_10, -1, deadline_after(sys_time_ns(), 2000), nil)),
                            Code_2
                        ),
                        Reason
                    )
                )
        end;
        {qmigrate, Reply_11, Tag_11} -> R_2 = api_migrate(C),
        (Reply_11 ! {qrbool, Tag_11, al_cdr(R_2)}),
        conn_step(al_car(R_2));
        {qkeyupdate, Reply_12, Tag_12} -> R_3 = api_key_update(C),
        (Reply_12 ! {qrbool, Tag_12, al_cdr(R_3)}),
        conn_step(al_car(R_3));
        {qkuinfo, Reply_13, Tag_13} -> Ku = qconn_ku(C),
        (Reply_13 ! {qrpair, Tag_13, acr_quic_tx:qslotku_tx_phase(Ku), acr_quic_tx:qslotku_updates(Ku)}),
        conn_loop(C);
        {qgsoinfo, Reply_14, Tag_14} -> G = qconn_gso(C),
        (Reply_14 ! {qrpair, Tag_14, acr_quic_tx:qgso_bursts(G), acr_quic_tx:qgso_pkts(G)}),
        conn_loop(C);
        {qinfo, Reply_15, Tag_15} -> (Reply_15 ! {qrinfo, Tag_15, stats_of(C)}),
        conn_loop(C);
        _ -> W = write_msg(C, Msg),
        case (W =:= nil orelse W =:= []) of
            true -> conn_loop(C);
            false ->
                conn_send_burst(
                    al_car(W),
                    case (al_cdr(W) > 3600) of
                        true -> 0;
                        false -> 15
                    end
                )
        end
    end.

%% Send pre-chunked datagram sublists to target as QDgram / QDgrams messages.
% local
% !caps: !actors
% -spec send_chunk_list(pid(), list(list({string(), {string(), list(integer())}}))) -> boolean().
send_chunk_list(Target, Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false ->
            G = al_car(Cs),
            case al_null(al_cdr(G)) of
                true ->
                    X = al_car(G),
                    (Target ! {qdgram, al_car(X), al_car(al_cdr(X)), al_car(al_cdr(al_cdr(X)))});
                false -> (Target ! {qdgrams, G})
            end,
            send_chunk_list(Target, al_cdr(Cs))
    end.

%% Forward batched datagrams from the UDP socket via UDP_GRO or recvmmsg(2) until owner exits.
% local
% !caps: (!io !actors)
% -spec reader_loop(integer(), pid(), boolean()) -> atom().
reader_loop(Fd, Target, Gro) ->
    Batch = acr_quic_tx:recv_dgram_batch(Fd, Gro),
    case (Batch =:= nil orelse Batch =:= []) of
        true -> nil;
        false -> send_chunk_list(Target, acr_quic_tx:chunk_dgrams(Batch))
    end,
    receive
        [down, _, _] -> 'owner-down'
    after 0 ->
        reader_loop(Fd, Target, Gro)
    end.

%% Reader actor entry: monitor the owner and enable UDP_GRO when supported by the kernel.
% local
% !caps: (!io !actors)
% -spec reader_start(integer(), pid()) -> atom().
reader_start(Fd, Target) ->
    Gro = acr_net:acr_udp_set_gro(Fd, true),
    erlang:monitor(process, Target),
    reader_loop(Fd, Target, Gro).

%% Client connection actor: own the UDP socket and reader, run the connection (conn-exit closes socket/reader).
% local
% !caps: (!io !actors)
% -spec client_actor(integer(), string(), integer(), quicconfig(), string(), integer()) -> atom().
client_actor(Fd, Ip, Port, Cfg, Seed, CipherPref) ->
    Me = self(),
    Rd = spawn(fun() -> al_apply(fun() -> reader_start(Fd, Me) end, nil) end),
    _M = erlang:monitor(process, Rd),
    Dcid = al_sub(seed_bytes(Seed, "dcid"), 0, 8),
    Scid = al_sub(seed_bytes(Seed, "scid"), 0, 8),
    C = new_conn(true, Fd, Ip, Port, Dcid, Scid, Dcid, Cfg, Seed, sys_time_ns(), nil, CipherPref, nil, Rd),
    conn_step(client_start(C)).

%% Server connection actor: created by the endpoint for a new client Initial.
% local
% !caps: (!io !actors)
% -spec server_actor(integer(), string(), integer(), string(), string(), string(), quicconfig(), string(), pid(), integer(), boolean()) -> atom().
server_actor(Fd, Ip, Port, PeerScid, Odcid, Scid, Cfg, Seed, Ep, CipherPref, NoMig) ->
    conn_loop(
        new_conn(
            nil,
            Fd,
            Ip,
            Port,
            PeerScid,
            Scid,
            Odcid,
            Cfg,
            Seed,
            sys_time_ns(),
            Ep,
            CipherPref,
            NoMig,
            nil
        )
    ).

make_qep(Fd, Port, Cfg, Conns, Live, Ready, Waiters, Stopping, Kills, CipherPref, NoMig) -> #qep{fd = Fd, port = Port, cfg = Cfg, conns = Conns, live = Live, ready = Ready, waiters = Waiters, stopping = Stopping, kills = Kills, cipher_pref = CipherPref, no_mig = NoMig}.
qep_p(X) -> is_record(X, qep).
qep_fd(#qep{fd = Val}) -> Val.
qep_with_fd(Rec, Val) -> Rec#qep{fd = Val}.
qep_port(#qep{port = Val}) -> Val.
qep_with_port(Rec, Val) -> Rec#qep{port = Val}.
qep_cfg(#qep{cfg = Val}) -> Val.
qep_with_cfg(Rec, Val) -> Rec#qep{cfg = Val}.
qep_conns(#qep{conns = Val}) -> Val.
qep_with_conns(Rec, Val) -> Rec#qep{conns = Val}.
qep_live(#qep{live = Val}) -> Val.
qep_with_live(Rec, Val) -> Rec#qep{live = Val}.
qep_ready(#qep{ready = Val}) -> Val.
qep_with_ready(Rec, Val) -> Rec#qep{ready = Val}.
qep_waiters(#qep{waiters = Val}) -> Val.
qep_with_waiters(Rec, Val) -> Rec#qep{waiters = Val}.
qep_stopping(#qep{stopping = Val}) -> Val.
qep_with_stopping(Rec, Val) -> Rec#qep{stopping = Val}.
qep_kills(#qep{kills = Val}) -> Val.
qep_with_kills(Rec, Val) -> Rec#qep{kills = Val}.
qep_cipher_pref(#qep{cipher_pref = Val}) -> Val.
qep_with_cipher_pref(Rec, Val) -> Rec#qep{cipher_pref = Val}.
qep_no_mig(#qep{no_mig = Val}) -> Val.
qep_with_no_mig(Rec, Val) -> Rec#qep{no_mig = Val}.

%% True when any frame is a non-empty CRYPTO frame.
% local
% -spec has_crypto(list(qframe())) -> boolean().
has_crypto(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false ->
            case al_car(Fs) of
                {fcrypto, _, D} -> case (al_len(D) > 0) of
                    true -> true;
                    false -> has_crypto(al_cdr(Fs))
                end;
                _ -> has_crypto(al_cdr(Fs))
            end
    end.

%% True when a new connection's first packet authenticates under RFC 9001 AES-128-GCM Initial keys
%% of its DCID and carries CRYPTO data; checked before any actor or routing entry exists.
% local
% -spec initial_ok(string(), qhdr()) -> boolean().
initial_ok(D, H) ->
    K = quic_derive_aes128_keys(al_car(quic_initial_secrets(qhdr_dcid(H)))),
    Up = quic_unprotect(D, H, K, -1),
    Fs = case (Up =:= nil orelse Up =:= []) of
        true -> nil;
        false -> quic_decode_frames(qpacket_payload(Up))
    end,
    case (not (Fs =:= nil orelse Fs =:= [])) of true -> has_crypto(Fs); false -> nil end.

%% Route a datagram to its connection, or create a server connection for a new Initial only after
%% the packet authenticated (junk never allocates an actor or a routing entry).
% local
% !caps: (!io !actors !fs-ro)
% -spec ep_route(qep(), string(), string(), integer()) -> qep().
ep_route(Ep, D, Ip, Port) ->
    Dcid = dgram_dcid(D),
    Conns = qep_conns(Ep),
    case maps:is_key(Dcid, Conns) of
        true -> (maps:get(Dcid, Conns, nil) ! {qdgram, D, Ip, Port}),
        Ep;
        false -> case ((not al_null(qep_stopping(Ep))) orelse
            (al_len(D) < 1200) orelse
            (al_len(qep_live(Ep)) >= max_server_conns())) of
            true -> Ep;
            false -> H = quic_parse_header(D, 8),
            case ((H =:= nil orelse H =:= []) orelse
                (not al_truthy(qhdr_long(H))) orelse
                (not (qhdr_ptype(H) =:= 0)) orelse
                (al_len(qhdr_dcid(H)) < 8) orelse
                (not al_truthy(initial_ok(D, H)))) of
                true -> Ep;
                false ->
                    Seed = random_seed(),
                    Scid = al_sub(seed_bytes(Seed, "scid"), 0, 8),
                    Me = self(),
                    Fd = qep_fd(Ep),
                    Cfg = qep_cfg(Ep),
                    Cp = qep_cipher_pref(Ep),
                    Nm = qep_no_mig(Ep),
                    Pscid = qhdr_scid(H),
                    Pid = spawn(fun() -> al_apply(fun() -> server_actor(Fd, Ip, Port, Pscid, Dcid, Scid, Cfg, Seed, Me, Cp, Nm) end, nil) end),
                    erlang:monitor(process, Pid),
                    (Pid ! {qdgram, D, Ip, Port}),
                    qep_with_live(
                        qep_with_conns(Ep, al_put(al_put(Conns, Dcid, Pid), Scid, Pid)),
                        al_put(qep_live(Ep), Pid, 1)
                    )
            end
        end
    end.

%% Send the datagrams gathered for connection cur (if any) as 4 KiB-slab-friendly QDgrams messages.
% local
% !caps: !actors
% -spec route_flush(pid() | nil, list({string(), {string(), list(integer())}})) -> boolean().
route_flush(Cur, Acc) ->
    case (Cur =:= nil orelse Cur =:= []) of
        true -> nil;
        false -> send_chunk_list(Cur, acr_quic_tx:chunk_dgrams(lists:reverse(Acc)))
    end.

%% Route a batch of datagrams returned by udp-recv-batch/acr-udp-recv-gro, coalescing consecutive
%% datagrams targeting the same connection pid.
% local
% !caps: (!io !actors !fs-ro)
% -spec ep_route_run(qep(), list({string(), {string(), list(integer())}}), pid() | nil, list({string(), {string(), list(integer())}})) -> qep().
ep_route_run(Ep, Ds, Cur, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true ->
            route_flush(Cur, Acc),
            Ep;
        false ->
            It = al_car(Ds),
            Conns = qep_conns(Ep),
            P = al_map_get_or(Conns, dgram_dcid(al_car(It)), nil),
            case ((not (P =:= nil orelse P =:= [])) andalso (P =:= Cur)) of
                true -> ep_route_run(Ep, al_cdr(Ds), Cur, al_cons(It, Acc));
                false -> case (not (P =:= nil orelse P =:= [])) of
                    true -> route_flush(Cur, Acc),
                    ep_route_run(Ep, al_cdr(Ds), P, [It]);
                    false -> route_flush(Cur, Acc),
                    ep_route_run(
                        ep_route(Ep, al_car(It), al_car(al_cdr(It)), al_car(al_cdr(al_cdr(It)))),
                        al_cdr(Ds),
                        nil,
                        nil
                    )
                end
            end
    end.

%% A server connection actor exited: forget it, remove it from the ready queue and drop its routing keys.
% local
% -spec ep_down(qep(), pid()) -> qep().
ep_down(Ep, P) ->
    Conns = qep_conns(Ep),
    Live = qep_live(Ep),
    qep_with_ready(
        qep_with_live(
            qep_with_conns(Ep, map_del_keys(Conns, map_keys_for(Conns, maps:keys(Conns), P, nil))),
            case maps:is_key(P, Live) of
                true -> maps:remove(P, Live);
                false -> Live
            end
        ),
        list_drop_eq(qep_ready(Ep), P, nil)
    ).

%% Match ready connections with accept waiters and expire waiters.
% local
% !caps: !actors
% -spec ep_service(qep(), list(qpend()), list(qpend()), integer()) -> qep().
ep_service(Ep, Ws, Keep, Now) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> qep_with_waiters(Ep, lists:reverse(Keep));
        false ->
            W = al_car(Ws),
            Rd = qep_ready(Ep),
            case ((not (Rd =:= nil orelse Rd =:= [])) orelse (qpend_deadline(W) =< Now)) of
                true -> (qpend_reply(W) ! {qrconn, qpend_tag(W), case (Rd =:= nil orelse Rd =:= []) of
    true -> nil;
    false -> al_car(Rd)
end}),
                ep_service(
                    case (Rd =:= nil orelse Rd =:= []) of
                        true -> Ep;
                        false -> qep_with_ready(Ep, al_cdr(Rd))
                    end,
                    al_cdr(Ws),
                    Keep,
                    Now
                );
                false -> ep_service(Ep, al_cdr(Ws), al_cons(W, Keep), Now)
            end
    end.

%% Endpoint event loop (message arms re-read the clock after waking); after QStop it waits for every server connection actor to exit, force-killing
%% lingering ones at each soft deadline (up to 10 rounds of 2 s), and closes the shared socket only
%% once every connection actor and the reader confirmed their exit with :DOWN.
% local
% !caps: (!io !actors !fs-ro)
% -spec ep_loop(qep(), pid()) -> atom().
ep_loop(Ep, Rd) ->
    Now = sys_time_ns(),
    St = qep_stopping(Ep),
    Dl = dl_min(
        pend_deadline(qep_waiters(Ep), -1),
        case (St =:= nil orelse St =:= []) of
            true -> -1;
            false -> qpend_deadline(St)
        end
    ),
    Ms = case (Dl < 0) of
        true -> 60000;
        false -> imax(0, imin(60000, al_wrap(al_div(al_wrap((al_wrap((Dl - Now)) + 999999)), 1000000))))
    end,
    case ((not (St =:= nil orelse St =:= [])) andalso
        ((al_len(qep_live(Ep)) =:= 0) orelse
            ((qpend_deadline(St) =< Now) andalso (qep_kills(Ep) >= 10)))) of
        true -> Clean = case (al_len(qep_live(Ep)) =:= 0) of
            true ->
                acr_quic_tx:stop_reader_generic(Rd, 10);
            false -> nil
        end,
        case al_truthy(Clean) of
            true -> acr_net:acr_udp_close(qep_fd(Ep));
            false -> nil
        end,
        ep_service(qep_with_ready(Ep, nil), qep_waiters(Ep), nil, al_wrap((Now + 1000000000000000))),
        (qpend_reply(St) ! {qrbool, qpend_tag(St), Clean}),
        stopped;
        false -> case ((not (St =:= nil orelse St =:= [])) andalso (qpend_deadline(St) =< Now)) of
            true -> acr_quic_tx:kill_all_generic(maps:keys(qep_live(Ep))),
            ep_loop(
                qep_with_kills(
                    qep_with_stopping(
                        Ep,
                        make_qpend(qpend_reply(St), qpend_tag(St), -1, deadline_after(Now, 2000), nil)
                    ),
                    al_wrap((qep_kills(Ep) + 1))
                ),
                Rd
            );
            false -> receive
                {qdgram, D, Ip, Port} -> ep_loop(ep_route(Ep, D, Ip, Port), Rd);
                {qdgrams, Ds} -> ep_loop(ep_route_run(Ep, Ds, nil, nil), Rd);
                {qconnup, P} -> ep_loop(
                    ep_service(qep_with_ready(Ep, (qep_ready(Ep) ++ [P])), qep_waiters(Ep), nil, sys_time_ns()),
                    Rd
                );
                {qconndown, Cids} -> ep_loop(qep_with_conns(Ep, map_del_keys(qep_conns(Ep), Cids)), Rd);
                {qregcids, P_1, Cids_1} -> ep_loop(
                    case maps:is_key(P_1, qep_live(Ep)) of
                        true -> qep_with_conns(Ep, map_put_val(qep_conns(Ep), Cids_1, P_1));
                        false -> Ep
                    end,
                    Rd
                );
                [down, P_2, _] -> ep_loop(ep_down(Ep, P_2), Rd);
                {qinfo, Reply, Tag} -> (Reply ! {qrint, Tag, al_len(qep_live(Ep))}),
                ep_loop(Ep, Rd);
                {qaccept, Reply_1, Tag_1, Tmo} -> ep_loop(ep_service(Ep, park(qep_waiters(Ep), Reply_1, Tag_1, -1, Tmo, nil), nil, sys_time_ns()), Rd);
                {qstop, Reply_2, Tag_2} -> case (not al_null(qep_stopping(Ep))) of
                    true ->
                        (Reply_2 ! {qrbool, Tag_2, nil}),
                        ep_loop(Ep, Rd);
                    false ->
                        acr_quic_tx:close_all_generic(
                            maps:keys(qep_live(Ep)),
                            nil,
                            {qclose, self(), 0, 0, "listener closed"}
                        ),
                        ep_loop(
                            qep_with_stopping(Ep, make_qpend(Reply_2, Tag_2, -1, deadline_after(sys_time_ns(), 3000), nil)),
                            Rd
                        )
                end;
                _ -> ep_loop(Ep, Rd)
            after Ms ->
                ep_loop(ep_service(Ep, qep_waiters(Ep), nil, sys_time_ns()), Rd)
            end
        end
    end.

%% Endpoint actor entry: spawn the socket reader, then serve.
% local
% !caps: (!io !actors !fs-ro)
% -spec ep_start(integer(), integer(), quicconfig(), integer(), boolean()) -> atom().
ep_start(Fd, Port, Cfg, CipherPref, NoMig) ->
    Me = self(),
    Rd = spawn(fun() -> al_apply(fun() -> reader_start(Fd, Me) end, nil) end),
    erlang:monitor(process, Rd),
    ep_loop(make_qep(Fd, Port, Cfg, #{}, #{}, nil, nil, nil, 0, CipherPref, NoMig), Rd).

%% Bind a UDP socket on host:port and start a QUIC listener with optional cipher preference and disable_active_migration.
% local
% !caps: (!io !actors !fs-ro)
% -spec listen_opts(string(), integer(), quicconfig(), integer(), boolean()) -> quiclistener() | nil.
listen_opts(Host, Port, Cfg, CipherPref, NoMig) ->
    B = acr_net:acr_udp_bind_opt(Host, Port),
    case (B =:= nil orelse B =:= []) of
        true -> nil;
        false ->
            Fd = al_car(B),
            P = al_cdr(B),
            Pid = spawn(fun() -> al_apply(fun() -> ep_start(Fd, P, Cfg, CipherPref, NoMig) end, nil) end),
            make_quiclistener(Pid, P, Fd)
    end.

%% Bind a UDP socket on host:port and start a QUIC listener with an optional cipher preference OR qc/kex-* bits.
% !caps: (!io !actors !fs-ro)
% -spec quic_listen_cipher(string(), integer(), quicconfig(), integer()) -> quiclistener() | nil.
quic_listen_cipher(Host, Port, Cfg, CipherPref) ->
    listen_opts(Host, Port, Cfg, CipherPref, nil).

%% Bind a UDP socket on host:port and start a QUIC listener advertising disable_active_migration (0x0c).
% !caps: (!io !actors !fs-ro)
% -spec quic_listen_no_mig(string(), integer(), quicconfig()) -> quiclistener() | nil.
quic_listen_no_mig(Host, Port, Cfg) ->
    listen_opts(Host, Port, Cfg, 0, true).

%% Bind a UDP socket on host:port (port 0 picks an ephemeral port) and start a QUIC listener.
% !caps: (!io !actors !fs-ro)
% -spec quic_listen(string(), integer(), quicconfig()) -> quiclistener() | nil.
quic_listen(Host, Port, Cfg) ->
    quic_listen_cipher(Host, Port, Cfg, 0).

%% Bound UDP port of a listener.
% -spec quic_listener_port(quiclistener()) -> integer().
quic_listener_port(L) ->
    quiclistener_port(L).

%% Ask the listener for the next established connection; the reply is (QRConn tag conn-or-nil).
% !caps: !actors
% -spec quic_accept_async(quiclistener(), integer(), integer()) -> boolean().
quic_accept_async(L, Tag, Tmo) ->
    (quiclistener_pid(L) ! {qaccept, self(), Tag, Tmo}).

%% Await any QReply matching tag from peer up to rem ms, fast-failing if peer exits (zero leaked monitors).
% local
% !caps: !actors
% -spec await_qreply(pid(), integer(), integer(), integer()) -> qreply() | nil.
await_qreply(Peer, Tag, Slice, Rem) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = receive
        {qrbool, Tg, V} when (Tg =:= Tag) -> {qrbool, Tg, V};
        {qrint, Tg_1, V_1} when (Tg_1 =:= Tag) -> {qrint, Tg_1, V_1};
        {qrdata, Tg_2, D, F, Ok} when (Tg_2 =:= Tag) -> {qrdata, Tg_2, D, F, Ok};
        {qrconn, Tg_3, P} when (Tg_3 =:= Tag) -> {qrconn, Tg_3, P};
        {qrinfo, Tg_4, Info} when (Tg_4 =:= Tag) -> {qrinfo, Tg_4, Info};
        {qrpair, Tg_5, A, B} when (Tg_5 =:= Tag) -> {qrpair, Tg_5, A, B};
        {qrrpc, Tg_6, S, D_1, F_1, Ok_1} when (Tg_6 =:= Tag) -> {qrrpc, Tg_6, S, D_1, F_1, Ok_1}
    after W ->
        nil
    end,
    case (not (Got =:= nil orelse Got =:= [])) of
        true -> Got;
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> nil;
            false -> case al_truthy(acr_quic_tx:pid_alive_p(Peer)) of
                true -> await_qreply(
                    Peer,
                    Tag,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 250
                    end,
                    al_wrap((Rem - W))
                );
                false -> await_qreply(Peer, Tag, 0, 0)
            end
        end
    end.

%% Wait for a reply whose first field matches tag from peer, fast-failing if peer exits.
% @macro
quic_await(Peer, Tag, Wait, Reply, Result, TimedOut) ->
    [match, ['await-qreply', Peer, Tag, 25, Wait], [Reply, Result], ['_', TimedOut]].

%% Wait up to tmo ms for the next established server connection.
% !caps: (!io !actors)
% -spec quic_accept(quiclistener(), integer()) -> quicconn() | nil.
quic_accept(L, Tmo) ->
    P = quiclistener_pid(L),
    case (not al_truthy(acr_quic_tx:pid_alive_p(P))) of
        true -> nil;
        false ->
            Tag = call_tag(),
            quic_accept_async(L, Tag, Tmo),
            quic_await(
                P,
                Tag,
                fx_sat_add(imax(0, Tmo), 5000),
                {qrconn, tg, c},
                case is_pid(c) of
                    true -> make_quicconn(c, nil);
                    false -> nil
                end,
                nil
            )
    end.

%% Number of live server connection actors of a listener (handshaking, established or lingering),
%% or -1 when the listener does not answer.
% !caps: (!io !actors)
% -spec quic_listener_conns(quiclistener()) -> integer().
quic_listener_conns(L) ->
    P = quiclistener_pid(L),
    case (not al_truthy(acr_quic_tx:pid_alive_p(P))) of
        true -> -1;
        false ->
            Tag = call_tag(),
            (P ! {qinfo, self(), Tag}),
            quic_await(P, Tag, 5000, {qrint, tg, v}, v, -1)
    end.

%% Close every connection of the listener, stop it and release its socket; true only when every
%% connection actor and the reader confirmed their exit before the socket was closed.
% !caps: (!io !actors)
% -spec quic_listener_close(quiclistener()) -> boolean().
quic_listener_close(L) ->
    P = quiclistener_pid(L),
    case (not al_truthy(acr_quic_tx:pid_alive_p(P))) of
        true -> nil;
        false ->
            Tag = call_tag(),
            (P ! {qstop, self(), Tag}),
            quic_await(P, Tag, 60000, {qrbool, tg, ok}, ok, nil)
    end.

%% Connect to host:port with an optional TLS 1.3 cipher preference (0, 0x1301, 0x1302 or 0x1303) OR qc/kex-* bits.
% !caps: (!io !actors !fs-ro)
% -spec quic_connect_cipher(string(), integer(), quicconfig(), integer(), integer()) -> quicconn() | nil.
quic_connect_cipher(Host, Port, Cfg, Tmo, CipherPref) ->
    Ip = case (Host =:= "localhost") of
        true -> "127.0.0.1";
        false -> Host
    end,
    B = acr_quic_tx:bind_any_udp(Ip),
    case (B =:= nil orelse B =:= []) of
        true -> nil;
        false ->
            Fd = al_car(B),
            Seed = random_seed(),
            Pid = spawn(fun() -> al_apply(fun() -> client_actor(Fd, Ip, Port, Cfg, Seed, CipherPref) end, nil) end),
            Tag = call_tag(),
            (Pid ! {qwaitready, self(), Tag, Tmo}),
            Ok = quic_await(Pid, Tag, fx_sat_add(imax(0, Tmo), 5000), {qrbool, tg, ok}, ok, nil),
            case al_truthy(Ok) of
                true -> make_quicconn(Pid, true);
                false ->
                    Ctag = call_tag(),
                    call_bool(make_quicconn(Pid, true), {qclose, self(), Ctag, 0, "connect failed"}, Ctag, 3000),
                    nil
            end
    end.

%% Connect to host:port (IP literal or "localhost") and complete the authenticated handshake.
% !caps: (!io !actors !fs-ro)
% -spec quic_connect(string(), integer(), quicconfig(), integer()) -> quicconn() | nil.
quic_connect(Host, Port, Cfg, Tmo) ->
    quic_connect_cipher(Host, Port, Cfg, Tmo, 0).

%% Trigger RFC 9000 Section 9 active connection migration on a client connection (rebind UDP socket + PATH_CHALLENGE).
% !caps: (!io !actors)
% -spec quic_migrate(quicconn()) -> boolean().
quic_migrate(C) ->
    Tag = call_tag(),
    call_bool(C, {qmigrate, self(), Tag}, Tag, 10000).

%% Send a request and wait for its QRInt reply, fast-failing if the connection actor is gone.
% local
% !caps: (!io !actors)
% -spec call_int(quicconn(), qmsg(), integer(), integer()) -> integer().
call_int(C, Msg, Tag, Wait) ->
    P = quicconn_pid(C),
    case (not al_truthy(acr_quic_tx:pid_alive_p(P))) of
        true -> -1;
        false ->
            (P ! Msg),
            quic_await(P, Tag, Wait, {qrint, tg, v}, v, -1)
    end.

%% Send a request and wait for its QRBool reply, fast-failing if the connection actor is gone.
% local
% !caps: (!io !actors)
% -spec call_bool(quicconn(), qmsg(), integer(), integer()) -> boolean().
call_bool(C, Msg, Tag, Wait) ->
    P = quicconn_pid(C),
    case (not al_truthy(acr_quic_tx:pid_alive_p(P))) of
        true -> nil;
        false ->
            (P ! Msg),
            quic_await(P, Tag, Wait, {qrbool, tg, v}, v, nil)
    end.

%% Open a bidirectional (bidi t) or unidirectional stream; returns its id or -1.
% !caps: (!io !actors)
% -spec quic_open_stream(quicconn(), boolean()) -> integer().
quic_open_stream(C, Bidi) ->
    Tag = call_tag(),
    call_int(C, {qopen, self(), Tag, Bidi}, Tag, 10000).

%% Queue data (and optionally FIN) on a stream; returns nil if the stream cannot send.
% !caps: (!io !actors)
% -spec quic_stream_send(quicconn(), integer(), string(), boolean()) -> boolean().
quic_stream_send(C, Sid, Data, Fin) ->
    Tag = call_tag(),
    call_bool(C, {qsend, self(), Tag, Sid, Data, Fin}, Tag, 10000).

%% Send every chunk of a non-empty list but the last as QSendPart and return the last one.
% local
% !caps: !actors
% -spec send_parts(pid(), integer(), list(string())) -> string().
send_parts(P, Sid, Cs) ->
    case al_null(al_cdr(Cs)) of
        true -> al_car(Cs);
        false ->
            (P ! {qsendpart, Sid, al_car(Cs)}),
            send_parts(P, Sid, al_cdr(Cs))
    end.

%% Queue data (and optionally FIN) on a stream asynchronously in <= 3600 B slab-friendly chunks.
% !caps: !actors
% -spec quic_stream_send_async(quicconn(), integer(), string(), boolean()) -> boolean().
quic_stream_send_async(C, Sid, Data, Fin) ->
    P = quicconn_pid(C),
    (P ! {qsendasync, Sid, send_parts(P, Sid, acr_quic_tx:split_send_chunks(Data, 3600)), Fin}).

%% Open a stream and queue data (and optionally FIN) in one actor message; returns stream id or -1.
% !caps: (!io !actors)
% -spec quic_open_send(quicconn(), boolean(), string(), boolean()) -> integer().
quic_open_send(C, Bidi, Data, Fin) ->
    Tag = call_tag(),
    call_int(C, {qopensend, self(), Tag, Bidi, Data, Fin}, Tag, 10000).

%% Open a bidi stream, send data+FIN in <= 3600 B slab-friendly chunks, and wait up to tmo ms for the
%% first response chunk as (sid . (data . fin)), or nil (also nil once quic-set-goaway was set).
% !caps: (!io !actors)
% -spec quic_stream_rpc(quicconn(), string(), integer()) -> {integer(), {string(), boolean()}} | nil.
quic_stream_rpc(C, Data, Tmo) ->
    P = quicconn_pid(C),
    case (not al_truthy(acr_quic_tx:pid_alive_p(P))) of
        true -> nil;
        false ->
            Tag = call_tag(),
            Big = (al_len(Data) > 3600),
            Cs = case al_truthy(Big) of
                true -> acr_quic_tx:split_send_chunks(Data, 3600);
                false -> nil
            end,
            Sid = case al_truthy(Big) of
                true -> call_int(C, {qopenbuf, self(), Tag, al_car(Cs)}, Tag, 10000);
                false -> 0
            end,
            Rtag = case al_truthy(Big) of
                true -> call_tag();
                false -> Tag
            end,
            case (Sid < 0) of
                true -> nil;
                false ->
                    (P ! case al_truthy(Big) of
    true -> {qsendrecv, self(), Rtag, Sid, send_parts(P, Sid, al_cdr(Cs)), Tmo};
    false -> {qopensendrecv, self(), Tag, Data, Tmo}
end),
                    quic_await(
                        P,
                        Rtag,
                        fx_sat_add(imax(0, Tmo), 5000),
                        {qrrpc, tg, s2, d, fin, ok},
                        case al_truthy(ok) of
                            true -> [s2 | al_cons(d, fin)];
                            false -> nil
                        end,
                        nil
                    )
            end
    end.

%% Record an application-level GOAWAY id on the QUIC connection so quic-stream-rpc fails fast without an extra RPC.
% !caps: (!io !actors)
% -spec quic_set_goaway(quicconn(), integer()) -> boolean().
quic_set_goaway(C, Id) ->
    Tag = call_tag(),
    call_bool(C, {qsetgoaway, self(), Tag, Id}, Tag, 5000).

%% Initiate an RFC 9001 Section 6.2 self-initiated 1-RTT Key Update; returns nil if not yet permitted.
% !caps: (!io !actors)
% -spec quic_key_update(quicconn()) -> boolean().
quic_key_update(C) ->
    Tag = call_tag(),
    call_bool(C, {qkeyupdate, self(), Tag}, Tag, 10000).

%% Send a request and wait for its QRPair reply, returning defval on timeout or dead connection.
% local
% !caps: (!io !actors)
% -spec call_pair(quicconn(), qmsg(), integer(), {integer(), integer()}) -> {integer(), integer()}.
call_pair(C, Msg, Tag, Defval) ->
    P = quicconn_pid(C),
    case (not al_truthy(acr_quic_tx:pid_alive_p(P))) of
        true -> Defval;
        false ->
            (P ! Msg),
            quic_await(P, Tag, 5000, {qrpair, tg, a, b}, al_cons(a, b), Defval)
    end.

%% Return (tx-key-phase . completed-key-updates) for a connection, or (-1 . -1) if closed.
% !caps: (!io !actors)
% -spec quic_key_phase(quicconn()) -> {integer(), integer()}.
quic_key_phase(C) ->
    Tag = call_tag(),
    call_pair(C, {qkuinfo, self(), Tag}, Tag, al_cons(-1, -1)).

%% Return (gso-bursts . gso-packets) transmitted on this connection, or (0 . 0) if closed.
% !caps: (!io !actors)
% -spec quic_gso_stats(quicconn()) -> {integer(), integer()}.
quic_gso_stats(C) ->
    Tag = call_tag(),
    call_pair(C, {qgsoinfo, self(), Tag}, Tag, al_cons(0, 0)).

%% Receive available stream data: (data . fin), ("" . nil) on timeout, nil on reset/close/error.
% !caps: (!io !actors)
% -spec quic_stream_recv(quicconn(), integer(), integer()) -> {string(), boolean()} | nil.
quic_stream_recv(C, Sid, Tmo) ->
    P = quicconn_pid(C),
    case (not al_truthy(acr_quic_tx:pid_alive_p(P))) of
        true -> nil;
        false ->
            Tag = call_tag(),
            (P ! {qrecv, self(), Tag, Sid, Tmo}),
            quic_await(
                P,
                Tag,
                fx_sat_add(imax(0, Tmo), 5000),
                {qrdata, tg, d, fin, ok},
                case al_truthy(ok) of
                    true -> al_cons(d, fin);
                    false -> nil
                end,
                nil
            )
    end.

%% Abort sending on a stream with RESET_STREAM and an application error code.
% !caps: (!io !actors)
% -spec quic_stream_reset(quicconn(), integer(), integer()) -> boolean().
quic_stream_reset(C, Sid, Code) ->
    Tag = call_tag(),
    call_bool(C, {qreset, self(), Tag, Sid, Code}, Tag, 10000).

%% Fire-and-forget cancel of both directions of a stream with one application error code: STOP_SENDING unless
%% the peer finished or the stream is our unidirectional one, RESET_STREAM unless it is the peer's; other streams go on.
% !caps: !actors
% -spec quic_stream_abort(quicconn(), integer(), integer()) -> boolean().
quic_stream_abort(C, Sid, Code) ->
    (quicconn_pid(C) ! {qabort, Sid, Code}).

%% Ask for the next peer-initiated stream; the reply is (QRInt tag sid-or--1).
% !caps: !actors
% -spec quic_accept_stream_async(quicconn(), integer(), integer()) -> boolean().
quic_accept_stream_async(C, Tag, Tmo) ->
    (quicconn_pid(C) ! {qacceptstream, self(), Tag, Tmo}).

%% Ask for the next peer-initiated stream plus any already-buffered bidi data; reply is (QRRpc tag sid data fin ok).
% !caps: !actors
% -spec quic_accept_stream_data_async(quicconn(), integer(), integer()) -> boolean().
quic_accept_stream_data_async(C, Tag, Tmo) ->
    (quicconn_pid(C) ! {qacceptstreamdata, self(), Tag, Tmo}).

%% Wait up to tmo ms for the next peer-initiated stream id, or -1.
% !caps: (!io !actors)
% -spec quic_accept_stream(quicconn(), integer()) -> integer().
quic_accept_stream(C, Tmo) ->
    Tag = call_tag(),
    call_int(C, {qacceptstream, self(), Tag, Tmo}, Tag, fx_sat_add(imax(0, Tmo), 5000)).

%% Gracefully close: wait (up to 2 s) for queued stream data to be acknowledged, then send an
%% application CONNECTION_CLOSE with code and reason.
% !caps: (!io !actors)
% -spec quic_close(quicconn(), integer(), string()) -> boolean().
quic_close(C, Code, Reason) ->
    Tag = call_tag(),
    call_bool(C, {qclose, self(), Tag, Code, Reason}, Tag, 10000).

%% Snapshot of congestion, loss and close statistics, or nil if the connection actor is gone.
% !caps: (!io !actors)
% -spec quic_stats(quicconn()) -> quicstats() | nil.
quic_stats(C) ->
    P = quicconn_pid(C),
    case (not al_truthy(acr_quic_tx:pid_alive_p(P))) of
        true -> nil;
        false ->
            Tag = call_tag(),
            (P ! {qinfo, self(), Tag}),
            quic_await(P, Tag, 5000, {qrinfo, tg, info}, info, nil)
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_assert(Cond, Kind) ->
    case al_truthy(Cond) of
        true -> ok;
        false -> erlang:error({contract_failed, Kind})
    end.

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

