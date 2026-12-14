% [Alien pure view (erlang) | 75 fns, 8 structs | 0 effectful]
-module(acr_h2_hpack).
-export([acr_h2_preface/0, read_u24_be/2, read_u32_be/2, read_u31_be/2, parse_dec/1, fx_min/2, fx_max/2, acr_h2_encode_frame/4, validate_h2_frame/1, acr_h2_frame_settings/1, acr_h2_frame_settings_ack/0, acr_h2_frame_ping/2, acr_h2_frame_goaway/3, acr_h2_frame_rst_stream/2, acr_h2_frame_window_update/2, strip_data_padding/2, strip_headers_envelope/2, parse_settings_for_role/5, parse_settings_loop/4, acr_h2_hpack_int_encode/3, hpack_int_decode/3, acr_h2_huffman_encode/1, acr_h2_huffman_decode/1, hpackctx_entries/1, acr_h2_hpack_new/1, acr_h2_hpack_set_max_size/2, acr_h2_hpack_set_proto_max/2, acr_h2_hpack_encode/3, acr_h2_max_header_list/0, hpack_decode_block/2, acr_h2_default_max_body/0, acr_h2_max_conn_buffer/0, acr_h2_max_pending_ctl/0, acr_h2_max_ctl_frames/0, acr_h2_reader_window/0]).

%% Decoded RFC 9113 HTTP/2 frame header and payload bytes.
-record(h2frame, {ftype, flags, stream_id, payload}).

%% RFC 7541 HPACK dynamic table state stored as an O(1)-indexed sequence map [tail..head) (head - 1 is newest).
-record(hpackctx, {table, tail, head, size, max_size, proto_max_size, huff, pending_upd, static_names}).

%% Parsed SETTINGS frame values threaded across updates, tracking minimum HEADER_TABLE_SIZE and
%% peak INITIAL_WINDOW_SIZE across duplicate entries in one frame (RFC 9113 Section 6.5.3).
-record(h2settingsvals, {ok, err_code, hdr_tbl, init_win, max_frame, max_streams, min_hdr_tbl, peak_init_win}).

%% Precomputed RFC 7541 Appendix B Huffman encode/decode tables.
-record(h2hufftable, {codes, lens, trie_left, trie_right, trie_sym}).

%% State threaded while inserting symbols into the Huffman binary decode trie.
-record(hufftrieacc, {left, right, syms, alloc}).

%% Internal result of decoding an HPACK prefix-coded integer (mirrors HpackIntRes).
%% -type hpintres() :: {hpintok, integer(), integer()} | {hpinterr, string()}.

%% Result of decoding an HPACK string literal (value and next byte offset).
%% -type hpackstrres() :: {hpackstrok, string(), integer()} | {hpackstrerr, string()}.

%% Internal result of decoding an HPACK header block (mirrors HpackDecodeRes).
%% -type hpdecres() :: {hpdecok, list({string(), string()}), hpackctx()} | {hpdecerr, string()}.

% module acr_h2_hpack

make_h2frame(Ftype, Flags, StreamId, Payload) -> #h2frame{ftype = Ftype, flags = Flags, stream_id = StreamId, payload = Payload}.
h2frame_p(X) -> is_record(X, h2frame).
h2frame_ftype(#h2frame{ftype = Val}) -> Val.
h2frame_with_ftype(Rec, Val) -> Rec#h2frame{ftype = Val}.
h2frame_flags(#h2frame{flags = Val}) -> Val.
h2frame_with_flags(Rec, Val) -> Rec#h2frame{flags = Val}.
h2frame_stream_id(#h2frame{stream_id = Val}) -> Val.
h2frame_with_stream_id(Rec, Val) -> Rec#h2frame{stream_id = Val}.
h2frame_payload(#h2frame{payload = Val}) -> Val.
h2frame_with_payload(Rec, Val) -> Rec#h2frame{payload = Val}.

make_hpackctx(Table, Tail, Head, Size, MaxSize, ProtoMaxSize, Huff, PendingUpd, StaticNames) -> #hpackctx{table = Table, tail = Tail, head = Head, size = Size, max_size = MaxSize, proto_max_size = ProtoMaxSize, huff = Huff, pending_upd = PendingUpd, static_names = StaticNames}.
hpackctx_p(X) -> is_record(X, hpackctx).
hpackctx_table(#hpackctx{table = Val}) -> Val.
hpackctx_with_table(Rec, Val) -> Rec#hpackctx{table = Val}.
hpackctx_tail(#hpackctx{tail = Val}) -> Val.
hpackctx_with_tail(Rec, Val) -> Rec#hpackctx{tail = Val}.
hpackctx_head(#hpackctx{head = Val}) -> Val.
hpackctx_with_head(Rec, Val) -> Rec#hpackctx{head = Val}.
hpackctx_size(#hpackctx{size = Val}) -> Val.
hpackctx_with_size(Rec, Val) -> Rec#hpackctx{size = Val}.
hpackctx_max_size(#hpackctx{max_size = Val}) -> Val.
hpackctx_with_max_size(Rec, Val) -> Rec#hpackctx{max_size = Val}.
hpackctx_proto_max_size(#hpackctx{proto_max_size = Val}) -> Val.
hpackctx_with_proto_max_size(Rec, Val) -> Rec#hpackctx{proto_max_size = Val}.
hpackctx_huff(#hpackctx{huff = Val}) -> Val.
hpackctx_with_huff(Rec, Val) -> Rec#hpackctx{huff = Val}.
hpackctx_pending_upd(#hpackctx{pending_upd = Val}) -> Val.
hpackctx_with_pending_upd(Rec, Val) -> Rec#hpackctx{pending_upd = Val}.
hpackctx_static_names(#hpackctx{static_names = Val}) -> Val.
hpackctx_with_static_names(Rec, Val) -> Rec#hpackctx{static_names = Val}.

make_h2settingsvals(Ok, ErrCode, HdrTbl, InitWin, MaxFrame, MaxStreams, MinHdrTbl, PeakInitWin) -> #h2settingsvals{ok = Ok, err_code = ErrCode, hdr_tbl = HdrTbl, init_win = InitWin, max_frame = MaxFrame, max_streams = MaxStreams, min_hdr_tbl = MinHdrTbl, peak_init_win = PeakInitWin}.
h2settingsvals_p(X) -> is_record(X, h2settingsvals).
h2settingsvals_ok(#h2settingsvals{ok = Val}) -> Val.
h2settingsvals_with_ok(Rec, Val) -> Rec#h2settingsvals{ok = Val}.
h2settingsvals_err_code(#h2settingsvals{err_code = Val}) -> Val.
h2settingsvals_with_err_code(Rec, Val) -> Rec#h2settingsvals{err_code = Val}.
h2settingsvals_hdr_tbl(#h2settingsvals{hdr_tbl = Val}) -> Val.
h2settingsvals_with_hdr_tbl(Rec, Val) -> Rec#h2settingsvals{hdr_tbl = Val}.
h2settingsvals_init_win(#h2settingsvals{init_win = Val}) -> Val.
h2settingsvals_with_init_win(Rec, Val) -> Rec#h2settingsvals{init_win = Val}.
h2settingsvals_max_frame(#h2settingsvals{max_frame = Val}) -> Val.
h2settingsvals_with_max_frame(Rec, Val) -> Rec#h2settingsvals{max_frame = Val}.
h2settingsvals_max_streams(#h2settingsvals{max_streams = Val}) -> Val.
h2settingsvals_with_max_streams(Rec, Val) -> Rec#h2settingsvals{max_streams = Val}.
h2settingsvals_min_hdr_tbl(#h2settingsvals{min_hdr_tbl = Val}) -> Val.
h2settingsvals_with_min_hdr_tbl(Rec, Val) -> Rec#h2settingsvals{min_hdr_tbl = Val}.
h2settingsvals_peak_init_win(#h2settingsvals{peak_init_win = Val}) -> Val.
h2settingsvals_with_peak_init_win(Rec, Val) -> Rec#h2settingsvals{peak_init_win = Val}.

make_h2hufftable(Codes, Lens, TrieLeft, TrieRight, TrieSym) -> #h2hufftable{codes = Codes, lens = Lens, trie_left = TrieLeft, trie_right = TrieRight, trie_sym = TrieSym}.
h2hufftable_p(X) -> is_record(X, h2hufftable).
h2hufftable_codes(#h2hufftable{codes = Val}) -> Val.
h2hufftable_with_codes(Rec, Val) -> Rec#h2hufftable{codes = Val}.
h2hufftable_lens(#h2hufftable{lens = Val}) -> Val.
h2hufftable_with_lens(Rec, Val) -> Rec#h2hufftable{lens = Val}.
h2hufftable_trie_left(#h2hufftable{trie_left = Val}) -> Val.
h2hufftable_with_trie_left(Rec, Val) -> Rec#h2hufftable{trie_left = Val}.
h2hufftable_trie_right(#h2hufftable{trie_right = Val}) -> Val.
h2hufftable_with_trie_right(Rec, Val) -> Rec#h2hufftable{trie_right = Val}.
h2hufftable_trie_sym(#h2hufftable{trie_sym = Val}) -> Val.
h2hufftable_with_trie_sym(Rec, Val) -> Rec#h2hufftable{trie_sym = Val}.

make_hufftrieacc(Left, Right, Syms, Alloc) -> #hufftrieacc{left = Left, right = Right, syms = Syms, alloc = Alloc}.
hufftrieacc_p(X) -> is_record(X, hufftrieacc).
hufftrieacc_left(#hufftrieacc{left = Val}) -> Val.
hufftrieacc_with_left(Rec, Val) -> Rec#hufftrieacc{left = Val}.
hufftrieacc_right(#hufftrieacc{right = Val}) -> Val.
hufftrieacc_with_right(Rec, Val) -> Rec#hufftrieacc{right = Val}.
hufftrieacc_syms(#hufftrieacc{syms = Val}) -> Val.
hufftrieacc_with_syms(Rec, Val) -> Rec#hufftrieacc{syms = Val}.
hufftrieacc_alloc(#hufftrieacc{alloc = Val}) -> Val.
hufftrieacc_with_alloc(Rec, Val) -> Rec#hufftrieacc{alloc = Val}.

%% Return the 24-byte RFC 9113 client connection preface.
% -spec acr_h2_preface() -> string().
acr_h2_preface() ->
    "PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n".

%% Encode an unsigned 16-bit integer as 2 big-endian bytes.
% local
% -spec u16_be(integer()) -> string().
u16_be(V) ->
    bytes_concat([bytes_byte(((V bsr 8) band 255)), bytes_byte((V band 255))]).

%% Reverse an unsigned 32-bit word for network-order reads and writes.
% local
% -spec swap_u32(integer()) -> integer().
swap_u32(V) ->
    (al_wrap(((V band 255) bsl 24)) bor (al_wrap(((V band 65280) bsl 8)) bor (((V bsr 8) band 65280) bor ((V bsr 24) band 255)))).

%% Encode an unsigned 32-bit integer as 4 big-endian bytes.
% local
% -spec u32_be(integer()) -> string().
u32_be(V) ->
    bytes_u32(swap_u32(V)).

%% Read an unsigned 16-bit big-endian integer from s at offset off.
% local
% -spec read_u16_be(string(), integer()) -> integer().
read_u16_be(S, Off) ->
    (al_wrap((al_at(S, Off) bsl 8)) bor al_at(S, al_wrap((Off + 1)))).

%% Read an unsigned 24-bit big-endian integer from s at offset off.
% -spec read_u24_be(string(), integer()) -> integer().
read_u24_be(S, Off) ->
    (al_wrap((al_at(S, Off) bsl 16)) bor (al_wrap((al_at(S, al_wrap((Off + 1))) bsl 8)) bor al_at(S, al_wrap((Off + 2))))).

%% Read an unsigned 32-bit big-endian integer from s at offset off.
% -spec read_u32_be(string(), integer()) -> integer().
read_u32_be(S, Off) ->
    swap_u32(bytes_u32_at(S, Off)).

%% Read a 31-bit big-endian integer (masking the reserved MSB) from s at offset off.
% -spec read_u31_be(string(), integer()) -> integer().
read_u31_be(S, Off) ->
    (read_u32_be(S, Off) band 2147483647).

%% Parse a non-negative ASCII decimal integer string, returning -1 on invalid input.
% local
% -spec parse_dec_loop(string(), integer(), integer(), integer()) -> integer().
parse_dec_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case ((C < 48) orelse (C > 57)) of
                true -> -1;
                false -> parse_dec_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + al_wrap((C - 48)))))
            end
    end.

%% Parse a non-empty ASCII decimal string into an integer, or -1 if malformed.
% -spec parse_dec(string()) -> integer().
parse_dec(S) ->
    N = al_len(S),
    case ((N =< 0) orelse (N > 12)) of
        true -> -1;
        false -> parse_dec_loop(S, 0, N, 0)
    end.

%% Return the smaller of two fixnums.
% -spec fx_min(integer(), integer()) -> integer().
fx_min(A, B) ->
    case (A < B) of
        true -> A;
        false -> B
    end.

%% Return the larger of two fixnums.
% -spec fx_max(integer(), integer()) -> integer().
fx_max(A, B) ->
    case (A > B) of
        true -> A;
        false -> B
    end.

%% Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID).
% -spec acr_h2_encode_frame(integer(), integer(), integer(), string()) -> string().
acr_h2_encode_frame(Ftype, Flags, StreamId, Payload) ->
    Plen = al_len(Payload),
    Sid = (StreamId band 2147483647),
    (u32_be((al_wrap(((Plen band 16777215) bsl 8)) bor (Ftype band 255))) ++ bytes_byte((Flags band 255)) ++ u32_be(Sid) ++ Payload).

%% Validate padding length inside a PADDED DATA or HEADERS payload, returning t if valid.
% local
% -spec validate_padded_payload(integer(), integer(), string()) -> boolean().
validate_padded_payload(Ftype, Flags, Payload) ->
    Plen = al_len(Payload),
    IsPadded = (not ((Flags band 8) =:= 0)),
    IsPrio = ((Ftype =:= 1) andalso (not ((Flags band 32) =:= 0))),
    PrioBytes = case al_truthy(IsPrio) of
        true -> 5;
        false -> 0
    end,
    case (not al_truthy(IsPadded)) of
        true -> (Plen >= PrioBytes);
        false -> case (Plen < al_wrap((1 + PrioBytes))) of
            true -> nil;
            false -> PadLen = al_at(Payload, 0),
            (al_wrap((1 + al_wrap((PrioBytes + PadLen)))) =< Plen)
        end
    end.

%% Validate RFC 9113 stream ID, length, and flag constraints for one decoded frame.
% -spec validate_h2_frame(h2frame()) -> {integer(), string()} | nil.
validate_h2_frame(Frame) ->
    Ftype = h2frame_ftype(Frame),
    Flags = h2frame_flags(Frame),
    Sid = h2frame_stream_id(Frame),
    Payload = h2frame_payload(Frame),
    Plen = al_len(h2frame_payload(Frame)),
    case (Ftype =:= 0) of
        true -> case (Sid =:= 0) of
            true -> al_cons(1, "DATA frame on stream 0");
            false -> case (not al_truthy(validate_padded_payload(0, Flags, Payload))) of
                true -> al_cons(1, "DATA pad length exceeds payload");
                false -> nil
            end
        end;
        false -> case (Ftype =:= 1) of
            true -> case (Sid =:= 0) of
                true -> al_cons(1, "HEADERS frame on stream 0");
                false -> case (not al_truthy(validate_padded_payload(1, Flags, Payload))) of
                    true -> al_cons(1, "HEADERS pad/priority exceeds payload");
                    false -> case ((not ((Flags band 32) =:= 0)) andalso
                        (read_u31_be(
                            Payload,
                            case (not ((Flags band 8) =:= 0)) of
                                true -> 1;
                                false -> 0
                            end
                        ) =:= Sid)) of
                        true -> al_cons(1, "HEADERS stream cannot depend on itself");
                        false -> nil
                    end
                end
            end;
            false -> case (Ftype =:= 2) of
                true -> case (Sid =:= 0) of
                    true -> al_cons(1, "PRIORITY frame on stream 0");
                    false -> case (not (Plen =:= 5)) of
                        true -> al_cons(6, "PRIORITY frame length must be 5");
                        false -> case (read_u31_be(Payload, 0) =:= Sid) of
                            true -> al_cons(1, "PRIORITY stream cannot depend on itself");
                            false -> nil
                        end
                    end
                end;
                false -> case (Ftype =:= 3) of
                    true -> case (Sid =:= 0) of
                        true -> al_cons(1, "RST_STREAM frame on stream 0");
                        false -> case (not (Plen =:= 4)) of
                            true -> al_cons(6, "RST_STREAM frame length must be 4");
                            false -> nil
                        end
                    end;
                    false -> case (Ftype =:= 4) of
                        true -> Ack = (not ((Flags band 1) =:= 0)),
                        case (not (Sid =:= 0)) of
                            true -> al_cons(1, "SETTINGS frame on non-zero stream");
                            false -> case (al_truthy(Ack) andalso (not (Plen =:= 0))) of
                                true -> al_cons(6, "SETTINGS ACK must have zero length");
                                false -> case (not (al_mod(Plen, 6) =:= 0)) of
                                    true -> al_cons(6, "SETTINGS length must be a multiple of 6");
                                    false -> nil
                                end
                            end
                        end;
                        false -> case (Ftype =:= 5) of
                            true -> Padded = (not ((Flags band 8) =:= 0)),
                            Hdr = case al_truthy(Padded) of
                                true -> 5;
                                false -> 4
                            end,
                            case (Sid =:= 0) of
                                true -> al_cons(1, "PUSH_PROMISE frame on stream 0");
                                false -> case (Plen < Hdr) of
                                    true -> al_cons(6, "PUSH_PROMISE frame too short");
                                    false -> case (al_truthy(Padded) andalso (al_wrap((Hdr + al_at(Payload, 0))) > Plen)) of
                                        true -> al_cons(1, "PUSH_PROMISE padding exceeds payload");
                                        false -> case (read_u31_be(
                                            Payload,
                                            case al_truthy(Padded) of
                                                true -> 1;
                                                false -> 0
                                            end
                                        ) =:= 0) of
                                            true -> al_cons(1, "PUSH_PROMISE promised stream ID is 0");
                                            false -> nil
                                        end
                                    end
                                end
                            end;
                            false -> case (Ftype =:= 6) of
                                true -> case (not (Sid =:= 0)) of
                                    true -> al_cons(1, "PING frame on non-zero stream");
                                    false -> case (not (Plen =:= 8)) of
                                        true -> al_cons(6, "PING frame length must be 8");
                                        false -> nil
                                    end
                                end;
                                false -> case (Ftype =:= 7) of
                                    true -> case (not (Sid =:= 0)) of
                                        true -> al_cons(1, "GOAWAY frame on non-zero stream");
                                        false -> case (Plen < 8) of
                                            true -> al_cons(6, "GOAWAY frame length must be >= 8");
                                            false -> nil
                                        end
                                    end;
                                    false -> case (Ftype =:= 8) of
                                        true -> case (not (Plen =:= 4)) of
                                            true -> al_cons(6, "WINDOW_UPDATE frame length must be 4");
                                            false -> case (read_u31_be(Payload, 0) =:= 0) of
                                                true -> al_cons(1, "WINDOW_UPDATE increment must be > 0");
                                                false -> nil
                                            end
                                        end;
                                        false -> case (Ftype =:= 9) of
                                            true -> case (Sid =:= 0) of
                                                true -> al_cons(1, "CONTINUATION frame on stream 0");
                                                false -> nil
                                            end;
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
    end.

%% Encode a list of (id . value) settings pairs into a SETTINGS frame payload.
% local
% -spec encode_settings_loop(list({integer(), integer()}), list(string())) -> string().
encode_settings_loop(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            P = al_car(Pairs),
            Chunk = (u16_be(al_car(P)) ++ u32_be(al_cdr(P))),
            encode_settings_loop(al_cdr(Pairs), al_cons(Chunk, Acc))
    end.

%% Build a SETTINGS frame from a list of (setting-id . value) pairs.
% -spec acr_h2_frame_settings(list({integer(), integer()})) -> string().
acr_h2_frame_settings(Pairs) ->
    acr_h2_encode_frame(4, 0, 0, encode_settings_loop(Pairs, nil)).

%% Build an empty SETTINGS ACK frame.
% -spec acr_h2_frame_settings_ack() -> string().
acr_h2_frame_settings_ack() ->
    acr_h2_encode_frame(4, 1, 0, "").

%% Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload.
% -spec acr_h2_frame_ping(string(), boolean()) -> string().
acr_h2_frame_ping(Opaque8, Ack) ->
    N = al_len(Opaque8),
    P8 = case (N =:= 8) of
        true -> Opaque8;
        false -> case (N > 8) of
            true -> al_sub(Opaque8, 0, 8);
            false -> (Opaque8 ++ al_sub((bytes_u32(0) ++ bytes_u32(0)), 0, al_wrap((8 - N))))
        end
    end,
    acr_h2_encode_frame(
        6,
        case al_truthy(Ack) of
            true -> 1;
            false -> 0
        end,
        0,
        P8
    ).

%% Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes.
% -spec acr_h2_frame_goaway(integer(), integer(), string()) -> string().
acr_h2_frame_goaway(LastSid, ErrCode, Debug) ->
    Payload = (u32_be((LastSid band 2147483647)) ++ u32_be(ErrCode) ++ Debug),
    acr_h2_encode_frame(7, 0, 0, Payload).

%% Build a RST_STREAM frame for stream-id with a 32-bit error code.
% -spec acr_h2_frame_rst_stream(integer(), integer()) -> string().
acr_h2_frame_rst_stream(Sid, ErrCode) ->
    acr_h2_encode_frame(3, 0, Sid, u32_be(ErrCode)).

%% Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment.
% -spec acr_h2_frame_window_update(integer(), integer()) -> string().
acr_h2_frame_window_update(Sid, Inc) ->
    acr_h2_encode_frame(8, 0, Sid, u32_be((Inc band 2147483647))).

%% Strip optional PADDED bytes from a DATA frame payload, failing closed to "" on malformed bounds.
% -spec strip_data_padding(integer(), string()) -> string().
strip_data_padding(Flags, Payload) ->
    case ((Flags band 8) =:= 0) of
        true -> Payload;
        false ->
            Plen = al_len(Payload),
            case (Plen < 1) of
                true -> "";
                false ->
                    End = al_wrap((Plen - al_at(Payload, 0))),
                    case (End =< 1) of
                        true -> "";
                        false -> al_sub(Payload, 1, End)
                    end
            end
    end.

%% Strip optional PADDED and PRIORITY fields from a HEADERS frame payload, failing closed to "" on bad bounds.
% -spec strip_headers_envelope(integer(), string()) -> string().
strip_headers_envelope(Flags, Payload) ->
    Plen = al_len(Payload),
    IsPadded = (not ((Flags band 8) =:= 0)),
    IsPrio = (not ((Flags band 32) =:= 0)),
    Start = al_wrap((case al_truthy(IsPadded) of
    true -> 1;
    false -> 0
end + case al_truthy(IsPrio) of
    true -> 5;
    false -> 0
end)),
    case (Plen < Start) of
        true -> "";
        false ->
            End = al_wrap((Plen - case al_truthy(IsPadded) of
    true -> al_at(Payload, 0);
    false -> 0
end)),
            case (End =< Start) of
                true -> "";
                false -> al_sub(Payload, Start, End)
            end
    end.

%% Inner loop parsing validated 6-byte SETTINGS entries from payload[off..plen).
% local
% -spec parse_settings_for_role_loop(string(), integer(), integer(), h2settingsvals(), boolean()) -> h2settingsvals().
parse_settings_for_role_loop(Payload, Off, Plen, St, FromServer) ->
    case (Off >= Plen) of
        true -> St;
        false ->
            Id = read_u16_be(Payload, Off),
            Val = read_u32_be(Payload, al_wrap((Off + 2))),
            Next = al_wrap((Off + 6)),
            case (Id =:= 1) of
                true -> parse_settings_for_role_loop(
                    Payload,
                    Next,
                    Plen,
                    h2settingsvals_with_min_hdr_tbl(
                        h2settingsvals_with_hdr_tbl(St, Val),
                        fx_min(h2settingsvals_min_hdr_tbl(St), Val)
                    ),
                    FromServer
                );
                false -> case (Id =:= 2) of
                    true -> case ((Val =:= 0) orelse ((not al_truthy(FromServer)) andalso (Val =:= 1))) of
                        true -> parse_settings_for_role_loop(Payload, Next, Plen, St, FromServer);
                        false -> make_h2settingsvals(nil, 1, 0, 0, 0, 0, 0, 0)
                    end;
                    false -> case (Id =:= 3) of
                        true -> parse_settings_for_role_loop(
                            Payload,
                            Next,
                            Plen,
                            h2settingsvals_with_max_streams(St, Val),
                            FromServer
                        );
                        false -> case (Id =:= 4) of
                            true -> case (Val > 2147483647) of
                                true -> make_h2settingsvals(nil, 3, 0, 0, 0, 0, 0, 0);
                                false ->
                                    parse_settings_for_role_loop(
                                        Payload,
                                        Next,
                                        Plen,
                                        h2settingsvals_with_peak_init_win(
                                            h2settingsvals_with_init_win(St, Val),
                                            fx_max(h2settingsvals_peak_init_win(St), Val)
                                        ),
                                        FromServer
                                    )
                            end;
                            false -> case (Id =:= 5) of
                                true -> case ((Val < 16384) orelse (Val > 16777215)) of
                                    true -> make_h2settingsvals(nil, 1, 0, 0, 0, 0, 0, 0);
                                    false ->
                                        parse_settings_for_role_loop(
                                            Payload,
                                            Next,
                                            Plen,
                                            h2settingsvals_with_max_frame(St, Val),
                                            FromServer
                                        )
                                end;
                                false -> parse_settings_for_role_loop(Payload, Next, Plen, St, FromServer)
                            end
                        end
                    end
                end
            end
    end.

%% Parse and validate a SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2 and 6.5.3).
%% When from-server is t, SETTINGS_ENABLE_PUSH must be 0 per Section 6.5.2.
% -spec parse_settings_for_role(string(), integer(), integer(), h2settingsvals(), boolean()) -> h2settingsvals().
parse_settings_for_role(Payload, Off, Plen, St, FromServer) ->
    case ((Off < 0) orelse
        (Plen < Off) orelse
        (Plen > al_len(Payload)) orelse
        (not (al_mod(al_wrap((Plen - Off)), 6) =:= 0))) of
        true -> make_h2settingsvals(nil, 6, 0, 0, 0, 0, 0, 0);
        false -> parse_settings_for_role_loop(Payload, Off, Plen, St, FromServer)
    end.

%% Parse and validate a client SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2).
% -spec parse_settings_loop(string(), integer(), integer(), h2settingsvals()) -> h2settingsvals().
parse_settings_loop(Payload, Off, Plen, St) ->
    parse_settings_for_role(Payload, Off, Plen, St, nil).

%% Encode continuation octets of a multi-byte HPACK integer after the prefix byte.
% local
% -spec hpack_int_cont_loop(integer(), list(string())) -> string().
hpack_int_cont_loop(Rem, Acc) ->
    case (Rem < 128) of
        true -> bytes_concat(lists:reverse(al_cons(bytes_byte(Rem), Acc)));
        false -> hpack_int_cont_loop((Rem bsr 7), al_cons(bytes_byte(((Rem band 127) bor 128)), Acc))
    end.

%% Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits.
% -spec acr_h2_hpack_int_encode(integer(), integer(), integer()) -> string().
acr_h2_hpack_int_encode(Val, PrefixBits, N) ->
    V = case (Val < 0) of
        true -> 0;
        false -> Val
    end,
    Nb = case (N < 1) of
        true -> 1;
        false -> case (N > 8) of
            true -> 8;
            false -> N
        end
    end,
    MaxP = al_wrap((al_wrap((1 bsl (Nb band 63))) - 1)),
    case (V < MaxP) of
        true -> bytes_byte((PrefixBits bor V));
        false -> hpack_int_cont_loop(al_wrap((V - MaxP)), [bytes_byte((PrefixBits bor MaxP))])
    end.

%% Decode continuation octets of a multi-byte HPACK integer with 31-bit overflow protection.
% local
% -spec hpack_int_dec_loop(string(), integer(), integer(), integer(), integer()) -> hpintres().
hpack_int_dec_loop(S, Pos, End, Acc, Shift) ->
    case (Pos >= End) of
        true -> {hpinterr, "truncated HPACK integer"};
        false ->
            B = al_at(S, Pos),
            Low7 = (B band 127),
            case ((Shift > 28) orelse ((Shift =:= 28) andalso (Low7 > 7))) of
                true -> {hpinterr, "HPACK integer overflow"};
                false ->
                    Nacc = al_wrap((Acc + al_wrap((Low7 bsl (Shift band 63))))),
                    case (Nacc > 2147483647) of
                        true -> {hpinterr, "HPACK integer exceeds 31-bit limit"};
                        false -> case ((B band 128) =:= 0) of
                            true -> {hpintok, Nacc, al_wrap((Pos + 1))};
                            false -> hpack_int_dec_loop(S, al_wrap((Pos + 1)), End, Nacc, al_wrap((Shift + 7)))
                        end
                    end
            end
    end.

%% Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos (1 <= n <= 8, 0 <= pos < len s).
% -spec hpack_int_decode(string(), integer(), integer()) -> hpintres().
hpack_int_decode(S, Pos, N) ->
    End = al_len(S),
    case ((Pos < 0) orelse (Pos >= End)) of
        true -> {hpinterr, "empty input for HPACK integer"};
        false -> case ((N < 1) orelse (N > 8)) of
            true -> {hpinterr, "invalid HPACK integer prefix bits"};
            false -> MaxP = al_wrap((al_wrap((1 bsl (N band 63))) - 1)),
            Val = (al_at(S, Pos) band MaxP),
            case (Val < MaxP) of
                true -> {hpintok, Val, al_wrap((Pos + 1))};
                false -> hpack_int_dec_loop(S, al_wrap((Pos + 1)), End, Val, 0)
            end
        end
    end.

%% Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256).
% local
% -spec huff_bitlens_vec() -> list(integer()).
huff_bitlens_vec() ->
    al_vec([
        13,
        23,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        24,
        30,
        28,
        28,
        30,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        30,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        6,
        10,
        10,
        12,
        13,
        6,
        8,
        11,
        10,
        10,
        8,
        11,
        8,
        6,
        6,
        6,
        5,
        5,
        5,
        6,
        6,
        6,
        6,
        6,
        6,
        6,
        7,
        8,
        15,
        6,
        12,
        10,
        13,
        6,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        8,
        7,
        8,
        13,
        19,
        13,
        14,
        6,
        15,
        5,
        6,
        5,
        6,
        5,
        6,
        6,
        6,
        5,
        7,
        7,
        6,
        6,
        6,
        5,
        6,
        7,
        6,
        5,
        5,
        6,
        7,
        7,
        7,
        7,
        7,
        15,
        11,
        14,
        13,
        28,
        20,
        22,
        20,
        20,
        22,
        22,
        22,
        23,
        22,
        23,
        23,
        23,
        23,
        23,
        24,
        23,
        24,
        24,
        22,
        23,
        24,
        23,
        23,
        23,
        23,
        21,
        22,
        23,
        22,
        23,
        23,
        24,
        22,
        21,
        20,
        22,
        22,
        23,
        23,
        21,
        23,
        22,
        22,
        24,
        21,
        22,
        23,
        23,
        21,
        21,
        22,
        21,
        23,
        22,
        23,
        23,
        20,
        22,
        22,
        22,
        23,
        22,
        22,
        23,
        26,
        26,
        20,
        19,
        22,
        23,
        22,
        25,
        26,
        26,
        26,
        27,
        27,
        26,
        24,
        25,
        19,
        21,
        26,
        27,
        27,
        26,
        27,
        24,
        21,
        21,
        26,
        26,
        28,
        27,
        27,
        27,
        20,
        24,
        20,
        21,
        22,
        21,
        21,
        23,
        22,
        22,
        25,
        25,
        24,
        24,
        26,
        23,
        26,
        27,
        26,
        26,
        27,
        27,
        27,
        27,
        27,
        28,
        27,
        27,
        27,
        27,
        27,
        26,
        30
    ]).

%% Count how many Huffman symbols have each bit length 1..30.
% local
% -spec huff_count_lens(list(integer()), integer(), list(integer())) -> list(integer()).
huff_count_lens(Lens, I, Counts) ->
    case (I >= 257) of
        true -> Counts;
        false ->
            Bl = al_at(Lens, I),
            C1 = i64_vec_set(Counts, Bl, al_wrap((al_at(Counts, Bl) + 1))),
            huff_count_lens(Lens, al_wrap((I + 1)), C1)
    end.

%% Compute the starting canonical Huffman code for each bit length 1..30.
% local
% -spec huff_next_codes(list(integer()), integer(), integer(), list(integer())) -> list(integer()).
huff_next_codes(Counts, Bl, Code, NextC) ->
    case (Bl > 30) of
        true -> NextC;
        false ->
            Nc = al_wrap((al_wrap((Code + al_at(Counts, al_wrap((Bl - 1))))) bsl 1)),
            NextC1 = i64_vec_set(NextC, Bl, Nc),
            huff_next_codes(Counts, al_wrap((Bl + 1)), Nc, NextC1)
    end.

%% Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order.
% local
% -spec huff_assign_codes(list(integer()), list(integer()), integer(), list(integer())) -> list(integer()).
huff_assign_codes(Lens, NextC, I, Codes) ->
    case (I >= 257) of
        true -> Codes;
        false ->
            Bl = al_at(Lens, I),
            C = al_at(NextC, Bl),
            Codes1 = i64_vec_set(Codes, I, C),
            NextC1 = i64_vec_set(NextC, Bl, al_wrap((C + 1))),
            huff_assign_codes(Lens, NextC1, al_wrap((I + 1)), Codes1)
    end.

%% Insert one Huffman symbol codeword into the binary decode trie, returning updated HuffTrieAcc.
% local
% -spec huff_trie_insert_bits(list(integer()), list(integer()), list(integer()), integer(), integer(), integer(), integer(), integer()) -> hufftrieacc().
huff_trie_insert_bits(Left, Right, Syms, Node, Code, BitIdx, Sym, Alloc) ->
    case (BitIdx < 0) of
        true -> make_hufftrieacc(Left, Right, i64_vec_set(Syms, Node, Sym), Alloc);
        false ->
            B = ((Code bsr (BitIdx band 63)) band 1),
            Child = case (B =:= 0) of
                true -> al_at(Left, Node);
                false -> al_at(Right, Node)
            end,
            case (Child >= 0) of
                true -> huff_trie_insert_bits(Left, Right, Syms, Child, Code, al_wrap((BitIdx - 1)), Sym, Alloc);
                false ->
                    Nn = Alloc,
                    case (B =:= 0) of
                        true ->
                            huff_trie_insert_bits(
                                i64_vec_set(Left, Node, Nn),
                                Right,
                                Syms,
                                Nn,
                                Code,
                                al_wrap((BitIdx - 1)),
                                Sym,
                                al_wrap((Alloc + 1))
                            );
                        false ->
                            huff_trie_insert_bits(
                                Left,
                                i64_vec_set(Right, Node, Nn),
                                Syms,
                                Nn,
                                Code,
                                al_wrap((BitIdx - 1)),
                                Sym,
                                al_wrap((Alloc + 1))
                            )
                    end
            end
    end.

%% Populate the Huffman decode trie for all 257 symbols (0..255 + EOS=256).
% local
% -spec huff_trie_build(list(integer()), list(integer()), list(integer()), list(integer()), list(integer()), integer(), integer()) -> hufftrieacc().
huff_trie_build(Codes, Lens, Left, Right, Syms, I, Alloc) ->
    case (I >= 257) of
        true -> make_hufftrieacc(Left, Right, Syms, Alloc);
        false ->
            Acc1 = huff_trie_insert_bits(
                Left,
                Right,
                Syms,
                0,
                al_at(Codes, I),
                al_wrap((al_at(Lens, I) - 1)),
                I,
                Alloc
            ),
            huff_trie_build(
                Codes,
                Lens,
                hufftrieacc_left(Acc1),
                hufftrieacc_right(Acc1),
                hufftrieacc_syms(Acc1),
                al_wrap((I + 1)),
                hufftrieacc_alloc(Acc1)
            )
    end.

%% Construct the complete RFC 7541 Appendix B Huffman encode and decode tables.
% local
% -spec build_huff_table() -> h2hufftable().
build_huff_table() ->
    Lens = huff_bitlens_vec(),
    Counts = huff_count_lens(Lens, 0, al_vec(lists:duplicate(32, 0))),
    NextC = huff_next_codes(Counts, 1, 0, al_vec(lists:duplicate(32, 0))),
    Codes = huff_assign_codes(Lens, NextC, 0, al_vec(lists:duplicate(257, 0))),
    Tacc = huff_trie_build(
        Codes,
        Lens,
        al_vec(lists:duplicate(520, -1)),
        al_vec(lists:duplicate(520, -1)),
        al_vec(lists:duplicate(520, -1)),
        0,
        1
    ),
    make_h2hufftable(
        Codes,
        Lens,
        hufftrieacc_left(Tacc),
        hufftrieacc_right(Tacc),
        hufftrieacc_syms(Tacc)
    ).

%% Drain the up-to-four trailing bytes (lowest byte first) and join output once.
% local
% -spec huff_finish(integer(), integer(), list(string())) -> string().
huff_finish(Word, N, Out) ->
    case (N =:= 0) of
        true -> bytes_concat(lists:reverse(Out));
        false -> huff_finish((Word bsr 8), al_wrap((N - 1)), al_cons(bytes_byte(Word), Out))
    end.

%% Encode full words without a temporary per input byte; keeps nbits <= 23 so nb1 <= 53 << 60 (never touches bit 60).
% local
% -spec huff_encode_loop(string(), integer(), integer(), list(integer()), list(integer()), integer(), integer(), list(string())) -> string().
huff_encode_loop(S, I, N, Codes, Lens, Acc, Nbits, Out) ->
    case (I >= N) of
        true ->
            Pad = (al_wrap((0 - Nbits)) band 7),
            Tail = (al_wrap((Acc bsl (Pad band 63))) bor al_wrap((al_wrap((1 bsl (Pad band 63))) - 1))),
            Bits = al_wrap((Nbits + Pad)),
            case (Bits =:= 0) of
                true -> huff_finish(0, 0, Out);
                false -> huff_finish(swap_u32(al_wrap((Tail bsl (al_wrap((32 - Bits)) band 63)))), (Bits bsr 3), Out)
            end;
        false ->
            B = al_at(S, I),
            Bl = al_at(Lens, B),
            Acc1 = (al_wrap((Acc bsl (Bl band 63))) bor al_at(Codes, B)),
            Nb1 = al_wrap((Nbits + Bl)),
            case (Nb1 >= 32) of
                true -> Rem = al_wrap((Nb1 - 32)),
                Word = ((Acc1 bsr (Rem band 63)) band 4294967295),
                huff_encode_loop(
                    S,
                    al_wrap((I + 1)),
                    N,
                    Codes,
                    Lens,
                    case (Rem =:= 0) of
                        true -> 0;
                        false -> (Acc1 band al_wrap((al_wrap((1 bsl (Rem band 63))) - 1)))
                    end,
                    Rem,
                    al_cons(u32_be(Word), Out)
                );
                false -> case (Nb1 >= 24) of
                    true -> Rem_1 = al_wrap((Nb1 - 16)),
                    W16 = ((Acc1 bsr (Rem_1 band 63)) band 65535),
                    huff_encode_loop(
                        S,
                        al_wrap((I + 1)),
                        N,
                        Codes,
                        Lens,
                        (Acc1 band al_wrap((al_wrap((1 bsl (Rem_1 band 63))) - 1))),
                        Rem_1,
                        al_cons((bytes_byte((W16 bsr 8)) ++ bytes_byte((W16 band 255))), Out)
                    );
                    false -> huff_encode_loop(S, al_wrap((I + 1)), N, Codes, Lens, Acc1, Nb1, Out)
                end
            end
    end.

%% Encode s using a prebuilt RFC 7541 Appendix B Huffman table.
% local
% -spec huff_encode_with_table(h2hufftable(), string()) -> string().
huff_encode_with_table(Ht, S) ->
    huff_encode_loop(S, 0, al_len(S), h2hufftable_codes(Ht), h2hufftable_lens(Ht), 0, 0, nil).

%% Encode s using RFC 7541 Appendix B Huffman coding.
% -spec acr_h2_huffman_encode(string()) -> string().
acr_h2_huffman_encode(S) ->
    huff_encode_with_table(build_huff_table(), S).

%% Traverse the trie within each input byte, carrying scalar state across byte boundaries.
%% Check the output limit before accepting each symbol, even when the word is not yet flushed.
% local
% -spec huff_decode_loop(string(), integer(), integer(), integer(), integer(), integer(), integer(), boolean(), list(integer()), list(integer()), list(integer()), integer(), list(string()), integer(), integer()) -> hpackstrres().
huff_decode_loop(S, I, N, Oct, BitIdx, Node, BitsInSym, AllOnes, Left, Right, Syms, Word, Out, Count, Limit) ->
    case (BitIdx < 0) of
        true -> case (I >= N) of
            true ->
                case ((BitsInSym =< 7) andalso ((BitsInSym =:= 0) orelse al_truthy(AllOnes))) of
                    true -> {hpackstrok, huff_finish(Word, (Count band 3), Out), N};
                    false -> {hpackstrerr, "invalid HPACK Huffman string"}
                end;
            false ->
                huff_decode_loop(
                    S,
                    al_wrap((I + 1)),
                    N,
                    al_at(S, I),
                    7,
                    Node,
                    BitsInSym,
                    AllOnes,
                    Left,
                    Right,
                    Syms,
                    Word,
                    Out,
                    Count,
                    Limit
                )
        end;
        false -> B = ((Oct bsr (BitIdx band 63)) band 1),
        Next = case (B =:= 0) of
            true -> al_at(Left, Node);
            false -> al_at(Right, Node)
        end,
        Bit1 = al_wrap((BitIdx - 1)),
        case (Next < 0) of
            true -> {hpackstrerr, "invalid HPACK Huffman string"};
            false ->
                Symbol = al_at(Syms, Next),
                case (Symbol =:= 256) of
                    true -> {hpackstrerr, "invalid HPACK Huffman string"};
                    false -> case (Symbol < 0) of
                        true -> huff_decode_loop(
                            S,
                            I,
                            N,
                            Oct,
                            Bit1,
                            Next,
                            al_wrap((BitsInSym + 1)),
                            case al_truthy(AllOnes) of true -> (B =:= 1); false -> nil end,
                            Left,
                            Right,
                            Syms,
                            Word,
                            Out,
                            Count,
                            Limit
                        );
                        false -> case (Count >= Limit) of
                            true -> {hpackstrerr, hpack_list_err()};
                            false -> Slot = (Count band 3),
                            Word1 = (Word bor al_wrap((Symbol bsl (al_wrap((Slot bsl 3)) band 63)))),
                            case (Slot =:= 3) of
                                true ->
                                    huff_decode_loop(
                                        S,
                                        I,
                                        N,
                                        Oct,
                                        Bit1,
                                        0,
                                        0,
                                        true,
                                        Left,
                                        Right,
                                        Syms,
                                        0,
                                        al_cons(bytes_u32(Word1), Out),
                                        al_wrap((Count + 1)),
                                        Limit
                                    );
                                false ->
                                    huff_decode_loop(
                                        S,
                                        I,
                                        N,
                                        Oct,
                                        Bit1,
                                        0,
                                        0,
                                        true,
                                        Left,
                                        Right,
                                        Syms,
                                        Word1,
                                        Out,
                                        al_wrap((Count + 1)),
                                        Limit
                                    )
                            end
                        end
                    end
                end
        end
    end.

%% Decode directly from a checked input range, allowing at most limit decoded bytes.
% local
% -spec huff_decode_bounded(h2hufftable(), string(), integer(), integer(), integer()) -> hpackstrres().
huff_decode_bounded(Ht, S, Start, End, Limit) ->
    huff_decode_loop(
        S,
        Start,
        End,
        0,
        -1,
        0,
        0,
        true,
        h2hufftable_trie_left(Ht),
        h2hufftable_trie_right(Ht),
        h2hufftable_trie_sym(Ht),
        0,
        nil,
        0,
        Limit
    ).

%% Decode a Huffman-encoded string using a prebuilt RFC 7541 Appendix B Huffman table.
% local
% -spec huff_decode_with_table(h2hufftable(), string()) -> string() | nil.
huff_decode_with_table(Ht, S) ->
    case huff_decode_bounded(Ht, S, 0, al_len(S), al_wrap((al_len(S) * 2))) of
        {hpackstrok, V, Np} -> V;
        {hpackstrerr, Detail} -> nil;
        _ -> nil
    end.

%% Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding.
% -spec acr_h2_huffman_decode(string()) -> string() | nil.
acr_h2_huffman_decode(S) ->
    huff_decode_with_table(build_huff_table(), S).

%% RFC 7541 Appendix A in wire-index order; slot zero is not a valid index.
% local
% -spec hpack_static_entries() -> list({string(), string()}).
hpack_static_entries() ->
    al_vec([
        ("")(""),
        (":authority")(""),
        (":method")("GET"),
        (":method")("POST"),
        (":path")("/"),
        (":path")("/index.html"),
        (":scheme")("http"),
        (":scheme")("https"),
        (":status")("200"),
        (":status")("204"),
        (":status")("206"),
        (":status")("304"),
        (":status")("400"),
        (":status")("404"),
        (":status")("500"),
        ("accept-charset")(""),
        ("accept-encoding")("gzip, deflate"),
        ("accept-language")(""),
        ("accept-ranges")(""),
        ("accept")(""),
        ("access-control-allow-origin")(""),
        ("age")(""),
        ("allow")(""),
        ("authorization")(""),
        ("cache-control")(""),
        ("content-disposition")(""),
        ("content-encoding")(""),
        ("content-language")(""),
        ("content-length")(""),
        ("content-location")(""),
        ("content-range")(""),
        ("content-type")(""),
        ("cookie")(""),
        ("date")(""),
        ("etag")(""),
        ("expect")(""),
        ("expires")(""),
        ("from")(""),
        ("host")(""),
        ("if-match")(""),
        ("if-modified-since")(""),
        ("if-none-match")(""),
        ("if-range")(""),
        ("if-unmodified-since")(""),
        ("last-modified")(""),
        ("link")(""),
        ("location")(""),
        ("max-forwards")(""),
        ("proxy-authenticate")(""),
        ("proxy-authorization")(""),
        ("range")(""),
        ("referer")(""),
        ("refresh")(""),
        ("retry-after")(""),
        ("server")(""),
        ("set-cookie")(""),
        ("strict-transport-security")(""),
        ("transfer-encoding")(""),
        ("user-agent")(""),
        ("vary")(""),
        ("via")(""),
        ("www-authenticate")("")
    ]).

%% Build the name-to-first-index lookup once when creating a context, from the wire table.
% local
% -spec hpack_index_names(integer(), #{string() => integer()}) -> #{string() => integer()}.
hpack_index_names(Idx, Names) ->
    case (Idx =:= 0) of
        true -> Names;
        false ->
            hpack_index_names(
                al_wrap((Idx - 1)),
                al_put(Names, al_car(al_at(hpack_static_entries(), Idx)), Idx)
            )
    end.

%% Compute the RFC 7541 Section 4.1 size of a dynamic table entry (name + value + 32).
% local
% -spec hpack_entry_size(string(), string()) -> integer().
hpack_entry_size(Name, Val) ->
    al_wrap((al_wrap((al_len(Name) + al_len(Val))) + 32)).

%% Collect dynamic table entries from seq up to head - 1 into newest-first list acc.
% local
% -spec hpack_entries_loop(#{integer() => {string(), string()}}, integer(), integer(), list({string(), string()})) -> list({string(), string()}).
hpack_entries_loop(Tbl, Seq, Head, Acc) ->
    case (Seq >= Head) of
        true -> Acc;
        false -> hpack_entries_loop(Tbl, al_wrap((Seq + 1)), Head, al_cons(maps:get(Seq, Tbl, nil), Acc))
    end.

%% Return dynamic table entries in newest-first RFC 7541 order.
% -spec hpackctx_entries(hpackctx()) -> list({string(), string()}).
hpackctx_entries(Ctx) ->
    hpack_entries_loop(hpackctx_table(Ctx), hpackctx_tail(Ctx), hpackctx_head(Ctx), nil).

%% Construct a fresh HPACK context with the given initial and protocol max dynamic table size (clamped >= 0).
% -spec acr_h2_hpack_new(integer()) -> hpackctx().
acr_h2_hpack_new(MaxTableSize) ->
    Msz = case (MaxTableSize < 0) of
        true -> 0;
        false -> MaxTableSize
    end,
    make_hpackctx(#{}, 0, 0, 0, Msz, Msz, build_huff_table(), -1, hpack_index_names(61, #{})).

%% Evict oldest entries in O(1) per evicted entry until dynamic table size fits within target-max;
%% emptying the table resets sequence indices to 0 in O(1) to prevent O(N^2) churn and 61-bit growth.
% local
% -spec hpack_evict(#{integer() => {string(), string()}}, integer(), integer(), integer(), integer()) -> {#{integer() => {string(), string()}}, integer(), integer(), integer()}.
hpack_evict(Tbl, Tail, Head, Sz, TargetMax) ->
    case ((TargetMax =< 0) orelse (Tail >= Head)) of
        true -> {values, #{}, 0, 0, 0};
        false -> case (Sz =< TargetMax) of
            true -> {values, Tbl, Tail, Head, Sz};
            false -> Old = maps:get(Tail, Tbl, nil),
            Esz = hpack_entry_size(al_car(Old), al_cdr(Old)),
            Ntail = al_wrap((Tail + 1)),
            case (Ntail >= Head) of
                true -> {values, #{}, 0, 0, 0};
                false -> hpack_evict(maps:remove(Tail, Tbl), Ntail, Head, al_wrap((Sz - Esz)), TargetMax)
            end
        end
    end.

%% Update the HPACK context's active max dynamic table size (clamped >= 0), evicting entries as needed.
% -spec acr_h2_hpack_set_max_size(hpackctx(), integer()) -> hpackctx().
acr_h2_hpack_set_max_size(Ctx, NewMax) ->
    Nm = case (NewMax < 0) of
        true -> 0;
        false -> NewMax
    end,
    {values, Tbl, Tail, Head, Sz} = hpack_evict(hpackctx_table(Ctx), hpackctx_tail(Ctx), hpackctx_head(Ctx), hpackctx_size(Ctx), Nm),
    make_hpackctx(
        Tbl,
        Tail,
        Head,
        Sz,
        Nm,
        hpackctx_proto_max_size(Ctx),
        hpackctx_huff(Ctx),
        hpackctx_pending_upd(Ctx),
        hpackctx_static_names(Ctx)
    ).

%% Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context (clamped >= 0); a shrink evicts entries and
%% queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
% -spec acr_h2_hpack_set_proto_max(hpackctx(), integer()) -> hpackctx().
acr_h2_hpack_set_proto_max(Ctx, ProtoMax) ->
    Pm = case (ProtoMax < 0) of
        true -> 0;
        false -> ProtoMax
    end,
    OldMax = hpackctx_max_size(Ctx),
    EffMax = fx_min(OldMax, Pm),
    Pend = case (EffMax =:= OldMax) of
        true -> hpackctx_pending_upd(Ctx);
        false -> EffMax
    end,
    {values, Tbl, Tail, Head, Sz} = hpack_evict(hpackctx_table(Ctx), hpackctx_tail(Ctx), hpackctx_head(Ctx), hpackctx_size(Ctx), EffMax),
    make_hpackctx(Tbl, Tail, Head, Sz, EffMax, Pm, hpackctx_huff(Ctx), Pend, hpackctx_static_names(Ctx)).

%% Insert (name . val) at the front of the HPACK dynamic table per RFC 7541 Section 4.4 in amortized O(1).
% local
% -spec hpack_insert(hpackctx(), string(), string()) -> hpackctx().
hpack_insert(Ctx, Name, Val) ->
    Esz = hpack_entry_size(Name, Val),
    Msz = hpackctx_max_size(Ctx),
    Pmsz = hpackctx_proto_max_size(Ctx),
    Ht = hpackctx_huff(Ctx),
    case (Esz > Msz) of
        true -> make_hpackctx(#{}, 0, 0, 0, Msz, Pmsz, Ht, hpackctx_pending_upd(Ctx), hpackctx_static_names(Ctx));
        false ->
            {values, Tbl, Tail, Head, Sz} = hpack_evict(
                hpackctx_table(Ctx),
                hpackctx_tail(Ctx),
                hpackctx_head(Ctx),
                hpackctx_size(Ctx),
                al_wrap((Msz - Esz))
            ),
            make_hpackctx(
                al_put(Tbl, Head, al_cons(Name, Val)),
                Tail,
                al_wrap((Head + 1)),
                al_wrap((Sz + Esz)),
                Msz,
                Pmsz,
                Ht,
                hpackctx_pending_upd(Ctx),
                hpackctx_static_names(Ctx)
            )
    end.

%% Look up 1-based HPACK index across static (1..61) and dynamic (62..) tables in O(1).
% local
% -spec hpack_table_get(hpackctx(), integer()) -> {string(), string()} | nil.
hpack_table_get(Ctx, Idx) ->
    case (Idx =< 0) of
        true -> nil;
        false -> case (Idx =< 61) of
            true -> al_at(hpack_static_entries(), Idx);
            false -> Rel = al_wrap((Idx - 62)),
            Head = hpackctx_head(Ctx),
            Tail = hpackctx_tail(Ctx),
            case (Rel >= al_wrap((Head - Tail))) of
                true -> nil;
                false -> maps:get(al_wrap((al_wrap((Head - 1)) - Rel)), hpackctx_table(Ctx), nil)
            end
        end
    end.

%% Check only the selected name's contiguous entries (at most seven, for :status).
% local
% -spec hpack_static_exact(string(), string(), integer()) -> integer().
hpack_static_exact(Name, Val, Idx) ->
    case (Idx > 61) of
        true -> 0;
        false ->
            Entry = al_at(hpack_static_entries(), Idx),
            case (not (al_car(Entry) =:= Name)) of
                true -> 0;
                false -> case (al_cdr(Entry) =:= Val) of
                    true -> Idx;
                    false -> hpack_static_exact(Name, Val, al_wrap((Idx + 1)))
                end
            end
    end.

%% Search dynamic table entries from seq down to tail (newest first) for exact or name-only match.
% local
% -spec hpack_find_dynamic(#{integer() => {string(), string()}}, integer(), integer(), string(), string(), integer(), integer()) -> {integer(), boolean()}.
hpack_find_dynamic(Tbl, Seq, Tail, Name, Val, Idx, NameIdx) ->
    case (Seq < Tail) of
        true -> [NameIdx];
        false ->
            E = maps:get(Seq, Tbl, nil),
            case (al_car(E) =:= Name) of
                true ->
                    case (al_cdr(E) =:= Val) of
                        true -> al_cons(Idx, true);
                        false ->
                            hpack_find_dynamic(
                                Tbl,
                                al_wrap((Seq - 1)),
                                Tail,
                                Name,
                                Val,
                                al_wrap((Idx + 1)),
                                case (NameIdx =:= 0) of
                                    true -> Idx;
                                    false -> NameIdx
                                end
                            )
                    end;
                false -> hpack_find_dynamic(Tbl, al_wrap((Seq - 1)), Tail, Name, Val, al_wrap((Idx + 1)), NameIdx)
            end
    end.

%% Search static then dynamic table for (name . val), returning (cons index exact-match-p).
% local
% -spec hpack_find(hpackctx(), string(), string()) -> {integer(), boolean()}.
hpack_find(Ctx, Name, Val) ->
    First = al_map_get_or(hpackctx_static_names(Ctx), Name, 0),
    Exact = case (First =:= 0) of
        true -> 0;
        false -> hpack_static_exact(Name, Val, First)
    end,
    case (Exact > 0) of
        true -> al_cons(Exact, true);
        false ->
            hpack_find_dynamic(
                hpackctx_table(Ctx),
                al_wrap((hpackctx_head(Ctx) - 1)),
                hpackctx_tail(Ctx),
                Name,
                Val,
                62,
                First
            )
    end.

%% Add the HPACK literal's prefix and body to the reverse wire list without copying the body.
% local
% -spec hpack_encode_str(h2hufftable(), string(), boolean(), list(string())) -> list(string()).
hpack_encode_str(Ht, S, UseHuffman, Acc) ->
    Hs = case al_truthy(UseHuffman) of
        true -> huff_encode_with_table(Ht, S);
        false -> S
    end,
    case (al_len(Hs) < al_len(S)) of
        true -> [Hs | al_cons(acr_h2_hpack_int_encode(al_len(Hs), 128, 7), Acc)];
        false -> [S | al_cons(acr_h2_hpack_int_encode(al_len(S), 0, 7), Acc)]
    end.

%% Encode header list sequentially, threading updated HpackCtx.
% local
% -spec hpack_encode_loop(hpackctx(), list({string(), string()}), boolean(), list(string())) -> {string(), hpackctx()}.
hpack_encode_loop(Ctx, Hdrs, UseHuffman, Acc) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> al_cons(bytes_concat(lists:reverse(Acc)), Ctx);
        false ->
            H = al_car(Hdrs),
            Name = al_car(H),
            Val = al_cdr(H),
            Found = hpack_find(Ctx, Name, Val),
            Idx = al_car(Found),
            Exact = al_cdr(Found),
            Ht = hpackctx_huff(Ctx),
            case al_truthy(Exact) of
                true -> Wire = acr_h2_hpack_int_encode(Idx, 128, 7),
                hpack_encode_loop(Ctx, al_cdr(Hdrs), UseHuffman, al_cons(Wire, Acc));
                false -> case (Idx > 0) of
                    true -> Chunks = hpack_encode_str(Ht, Val, UseHuffman, al_cons(acr_h2_hpack_int_encode(Idx, 64, 6), Acc)),
                    Ctx1 = hpack_insert(Ctx, Name, Val),
                    hpack_encode_loop(Ctx1, al_cdr(Hdrs), UseHuffman, Chunks);
                    false -> NameChunks = hpack_encode_str(Ht, Name, UseHuffman, al_cons(bytes_byte(64), Acc)),
                    Chunks_1 = hpack_encode_str(Ht, Val, UseHuffman, NameChunks),
                    Ctx1_1 = hpack_insert(Ctx, Name, Val),
                    hpack_encode_loop(Ctx1_1, al_cdr(Hdrs), UseHuffman, Chunks_1)
                end
            end
    end.

%% Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx).
% -spec acr_h2_hpack_encode(hpackctx(), list({string(), string()}), boolean()) -> {string(), hpackctx()}.
acr_h2_hpack_encode(Ctx, Headers, UseHuffman) ->
    Pend = hpackctx_pending_upd(Ctx),
    case (Pend < 0) of
        true -> hpack_encode_loop(Ctx, Headers, UseHuffman, nil);
        false ->
            Ctx1 = make_hpackctx(
                hpackctx_table(Ctx),
                hpackctx_tail(Ctx),
                hpackctx_head(Ctx),
                hpackctx_size(Ctx),
                hpackctx_max_size(Ctx),
                hpackctx_proto_max_size(Ctx),
                hpackctx_huff(Ctx),
                -1,
                hpackctx_static_names(Ctx)
            ),
            hpack_encode_loop(Ctx1, Headers, UseHuffman, [acr_h2_hpack_int_encode(Pend, 32, 5)])
    end.

%% Error detail for a decoded header list past acr-h2-max-header-list.
% local
% -spec hpack_list_err() -> string().
hpack_list_err() ->
    "HPACK decoded header list exceeds acr-h2-max-header-list".

%% Decode an HPACK string literal (raw or Huffman-coded) starting at pos in block, failing closed
%% before slicing or decoding once its decoded length would exceed budget bytes.
% local
% -spec hpack_decode_str(h2hufftable(), string(), integer(), integer()) -> hpackstrres().
hpack_decode_str(Ht, Block, Pos, Budget) ->
    Blen = al_len(Block),
    case (Pos >= Blen) of
        true -> {hpackstrerr, "truncated HPACK string"};
        false -> case (Budget < 0) of
            true -> {hpackstrerr, hpack_list_err()};
            false -> IsHuff = (not ((al_at(Block, Pos) band 128) =:= 0)),
            case hpack_int_decode(Block, Pos, 7) of
                {hpinterr, Detail} -> {hpackstrerr, Detail};
                {hpintok, Slen, P1} -> case (al_wrap((P1 + Slen)) > Blen) of
                    true -> {hpackstrerr, "HPACK string exceeds header block"};
                    false -> case (not al_truthy(IsHuff)) of
                        true -> case (Slen > Budget) of
                            true -> {hpackstrerr, hpack_list_err()};
                            false -> {hpackstrok, al_sub(Block, P1, al_wrap((P1 + Slen))), al_wrap((P1 + Slen))}
                        end;
                        false -> case (al_wrap((Slen * 8)) > al_wrap((al_wrap((Budget * 30)) + 7))) of
                            true -> {hpackstrerr, hpack_list_err()};
                            false -> huff_decode_bounded(Ht, Block, P1, al_wrap((P1 + Slen)), Budget)
                        end
                    end
                end;
                _ -> nil
            end
        end
    end.

%% Remaining decoded bytes available to the next field's name and value under the list bound.
% local
% -spec hpack_field_budget(integer()) -> integer().
hpack_field_budget(Used) ->
    al_wrap((al_wrap((acr_h2_max_header_list() - Used)) - 32)).

%% Decode one literal header field name+value step without recursing back into hpack-decode-loop.
%% Returns (values err-or-nil name val next-pos).
% local
% -spec hpack_decode_literal_step(hpackctx(), string(), integer(), integer(), integer()) -> {string() | nil, string(), string(), integer()}.
hpack_decode_literal_step(Ctx, Block, Pos, PrefixBits, Used) ->
    Ht = hpackctx_huff(Ctx),
    case hpack_int_decode(Block, Pos, PrefixBits) of
        {hpinterr, Detail} -> {values, Detail, "", "", Pos};
        {hpintok, NameIdx, P1} -> case (NameIdx > 0) of
            true ->
                Entry = hpack_table_get(Ctx, NameIdx),
                case (Entry =:= nil orelse Entry =:= []) of
                    true -> {values, "HPACK literal name index out of bounds", "", "", P1};
                    false ->
                        case hpack_decode_str(Ht, Block, P1, al_wrap((hpack_field_budget(Used) - al_len(al_car(Entry))))) of
                            {hpackstrerr, Detail_1} -> {values, Detail_1, "", "", P1};
                            {hpackstrok, Val, P2} -> {values, nil, al_car(Entry), Val, P2};
                            _ -> nil
                        end
                end;
            false ->
                case hpack_decode_str(Ht, Block, P1, hpack_field_budget(Used)) of
                    {hpackstrerr, Detail_2} -> {values, Detail_2, "", "", P1};
                    {hpackstrok, Name, P2_1} -> case hpack_decode_str(Ht, Block, P2_1, al_wrap((hpack_field_budget(Used) - al_len(Name)))) of
                        {hpackstrerr, Detail_3} -> {values, Detail_3, "", "", P2_1};
                        {hpackstrok, Val_1, P3} -> {values, nil, Name, Val_1, P3};
                        _ -> nil
                    end;
                    _ -> nil
                end
        end;
        _ -> nil
    end.

%% Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
%% references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
%% repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
% -spec acr_h2_max_header_list() -> integer().
acr_h2_max_header_list() ->
    65536.

%% Decode an HPACK header block byte-by-byte in a single self-tail-recursive loop (O(1) Wasm32 stack), enforcing
%% RFC 7541 rules, size update placement, a bound on consecutive leading dynamic table size updates (upds-left: -1
%% after any field), and the acr-h2-max-header-list budget (used) that bounds dynamic-table bombs before they allocate.
% local
% -spec hpack_decode_loop(hpackctx(), string(), integer(), integer(), integer(), list({string(), string()}), integer()) -> hpdecres().
hpack_decode_loop(Ctx, Block, Pos, Blen, UpdsLeft, Acc, Used) ->
    case (Pos >= Blen) of
        true -> {hpdecok, lists:reverse(Acc), Ctx};
        false ->
            B = al_at(Block, Pos),
            case (not ((B band 128) =:= 0)) of
                true -> case hpack_int_decode(Block, Pos, 7) of
                    {hpinterr, Detail} -> {hpdecerr, Detail};
                    {hpintok, Idx, P1} -> Entry = hpack_table_get(Ctx, Idx),
                    case (Entry =:= nil orelse Entry =:= []) of
                        true -> {hpdecerr, "HPACK indexed field out of bounds"};
                        false ->
                            Used1 = al_wrap((Used + hpack_entry_size(al_car(Entry), al_cdr(Entry)))),
                            case (Used1 > acr_h2_max_header_list()) of
                                true -> {hpdecerr, hpack_list_err()};
                                false -> hpack_decode_loop(Ctx, Block, P1, Blen, -1, al_cons(Entry, Acc), Used1)
                            end
                    end;
                    _ -> nil
                end;
                false -> case (((B band 64) =:= 0) andalso (not ((B band 32) =:= 0))) of
                    true -> case (UpdsLeft < 0) of
                        true -> {hpdecerr, "HPACK dynamic table size update after header field"};
                        false -> case (UpdsLeft =:= 0) of
                            true -> {hpdecerr, "too many HPACK dynamic table size updates"};
                            false -> case hpack_int_decode(Block, Pos, 5) of
                                {hpinterr, Detail_1} -> {hpdecerr, Detail_1};
                                {hpintok, Nsz, P1_1} -> case (Nsz > hpackctx_proto_max_size(Ctx)) of
                                    true -> {hpdecerr, "HPACK dynamic table size update exceeds protocol max"};
                                    false ->
                                        hpack_decode_loop(
                                            acr_h2_hpack_set_max_size(Ctx, Nsz),
                                            Block,
                                            P1_1,
                                            Blen,
                                            al_wrap((UpdsLeft - 1)),
                                            Acc,
                                            Used
                                        )
                                end;
                                _ -> nil
                            end
                        end
                    end;
                    false -> DoIndex = (not ((B band 64) =:= 0)),
                    Pbits = case (not ((B band 64) =:= 0)) of
                        true -> 6;
                        false -> 4
                    end,
                    {values, Err, Name, Val, P2} = hpack_decode_literal_step(Ctx, Block, Pos, Pbits, Used),
                    case (not (Err =:= nil orelse Err =:= [])) of
                        true -> {hpdecerr, Err};
                        false ->
                            Used1_1 = al_wrap((Used + hpack_entry_size(Name, Val))),
                            case (Used1_1 > acr_h2_max_header_list()) of
                                true -> {hpdecerr, hpack_list_err()};
                                false ->
                                    hpack_decode_loop(
                                        case al_truthy(DoIndex) of
                                            true -> hpack_insert(Ctx, Name, Val);
                                            false -> Ctx
                                        end,
                                        Block,
                                        P2,
                                        Blen,
                                        -1,
                                        al_cons(al_cons(Name, Val), Acc),
                                        Used1_1
                                    )
                            end
                    end
                end
            end
    end.

%% Decode an HPACK header block with the internal result type used by the decoder loop.
% -spec hpack_decode_block(hpackctx(), string()) -> hpdecres().
hpack_decode_block(Ctx, Block) ->
    hpack_decode_loop(Ctx, Block, 0, al_len(Block), 32, nil, 0).

%% Return the default receive body bound (16 MiB) applied by servers and clients.
% -spec acr_h2_default_max_body() -> integer().
acr_h2_default_max_body() ->
    16777216.

%% Aggregate request-body bytes one connection may buffer across all of its streams before the server
%% withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
% -spec acr_h2_max_conn_buffer() -> integer().
acr_h2_max_conn_buffer() ->
    16777216.

%% Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
%% has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
%% ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
% -spec acr_h2_max_pending_ctl() -> integer().
acr_h2_max_pending_ctl() ->
    128.

%% PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
%% flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
% -spec acr_h2_max_ctl_frames() -> integer().
acr_h2_max_ctl_frames() ->
    1024.

%% Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
%% coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
% -spec acr_h2_reader_window() -> integer().
acr_h2_reader_window() ->
    64.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_vec(Xs) -> {al_vec, Xs}.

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

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

