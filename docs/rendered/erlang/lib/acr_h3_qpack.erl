% [Alien pure view (erlang) | 79 fns, 6 structs | 0 effectful]
-module(acr_h3_qpack).
-export([qpack_encode_int/3, qpack_decode_int/3, qpack_encode_str/5, qpack_decode_str/6, qpack_static_count/0, qpack_static_name/1, qpack_static_val/1, qpack_static_entry/1, qpack_static_find/3, qpack_entry_size/2, qpack_table_new/2, qpack_table_new_encoder/3, qpack_table_set_cap/2, qpack_table_insert/3, qpack_table_get_abs/2, qpack_table_find/4, qpack_encode_ric/2, qpack_decode_ric/3, qpack_enc_set_cap/1, qpack_enc_insert_name_ref/5, qpack_enc_insert_literal/4, qpack_enc_duplicate/1, qpack_enc_section_ack/1, qpack_enc_stream_cancel/1, qpack_enc_ic_inc/1, qpack_enc_stream_need/2, qpack_apply_encoder_stream/2, qpack_apply_decoder_stream/2, qpack_encode_field_section_static/1, qpack_decode_field_section_static/1, qpack_table_blocked_count/1, qpack_encode_section_stream/4, qpack_encode_section_dyn/3, qpack_decode_section_dyn/2]).

%% One entry stored in the QPACK dynamic table with its RFC 9204 Section 3.2.1 byte size.
-record(qpackentry, {abs_idx, name, value, size}).

%% One unacknowledged field section sent on a stream: its Required Insert Count (> 0) and lowest
%% referenced absolute dynamic entry index (>= 0, < ric).
-record(qpacksecref, {ric, min_ref}).

%% QPACK dynamic table state: FIFO ring indexed by absolute insert count, peer's advertised
%% SETTINGS_QPACK_MAX_TABLE_CAPACITY (for MaxEntries), per-stream unacknowledged refs with a running
%% section count, and Huffman table.
-record(qpacktable, {max_cap, peer_max_cap, cap, size, insert_count, dropped_count, known_received, max_blocked, entries, unacked, unacked_count, huff}).

%% Result of applying an encoder or decoder unidirectional stream buffer.
-record(qpackstreamres, {tbl, rest, err}).

%% Result of dynamic QPACK field section encoding: updated table, encoder stream bytes, block, and RIC.
-record(qpackencres, {tbl, enc_insts, block, ric}).

%% Result of dynamic QPACK field section decoding: status 0 ok, 1 blocked (needs ric), 2 error (512).
-record(qpackdecres, {status, fields, ric, err}).

% module acr_h3_qpack

%% Largest prefix integer accepted (2^53 - 1) so arithmetic never overflows 61-bit fixnums.
% local
% -spec qint_max() -> integer().
qint_max() ->
    9007199254740991.

%% Maximum uncompressed field section size (RFC 9114 Section 4.2.2) and field line count.
% local
% -spec max_field_section_size() -> integer().
max_field_section_size() ->
    65536.

% local
% -spec max_field_lines() -> integer().
max_field_lines() ->
    1024.

%% Hard ceiling on dynamic table capacity to prevent unbounded memory claims.
% local
% -spec hard_max_table_cap() -> integer().
hard_max_table_cap() ->
    65536.

%% Maximum tracked unacknowledged dynamic field sections per connection (RFC 9204 DoS bound).
% local
% -spec max_unacked_sections() -> integer().
max_unacked_sections() ->
    256.

%% Emit the continuation bytes of a prefix integer, 7 bits at a time.
% local
% -spec qint_tail(integer(), list(string())) -> string().
qint_tail(V, Acc) ->
    case (V < 128) of
        true -> bytes_concat(lists:reverse(al_cons(bytes_byte(V), Acc)));
        false -> qint_tail((V bsr 7), al_cons(bytes_byte((128 bor (V band 127))), Acc))
    end.

%% Encode v with an n-bit prefix (clamped to 1..8, v >= 0); flags supplies the bits above the prefix.
% -spec qpack_encode_int(integer(), integer(), integer()) -> string().
qpack_encode_int(Flags, N, V) ->
    Nb = case (N < 1) of
        true -> 1;
        false -> case (N > 8) of
            true -> 8;
            false -> N
        end
    end,
    Val = case (V < 0) of
        true -> 0;
        false -> V
    end,
    Maxp = al_wrap((al_wrap((1 bsl (Nb band 63))) - 1)),
    Fmask = (Flags band (255 bxor Maxp)),
    case (Val < Maxp) of
        true -> bytes_byte((Fmask bor Val));
        false -> (bytes_byte((Fmask bor Maxp)) ++ qint_tail(al_wrap((Val - Maxp)), nil))
    end.

%% Fold continuation bytes, rejecting shifts beyond 49 bits and values above qint-max.
% local
% -spec qint_loop(string(), integer(), integer(), integer()) -> {integer(), integer()} | nil.
qint_loop(S, Off, Acc, Shift) ->
    case ((Off >= al_len(S)) orelse (Shift > 49)) of
        true -> nil;
        false -> case (al_at(S, Off) < 128) of
            true -> V = al_wrap((Acc + al_wrap((al_at(S, Off) bsl (Shift band 63))))),
            case ((V < 0) orelse (V > qint_max())) of
                true -> nil;
                false -> al_cons(V, al_wrap((Off + 1)))
            end;
            false -> qint_loop(
                S,
                al_wrap((Off + 1)),
                al_wrap((Acc + al_wrap(((al_at(S, Off) band 127) bsl (Shift band 63))))),
                al_wrap((Shift + 7))
            )
        end
    end.

%% Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized.
% -spec qpack_decode_int(string(), integer(), integer()) -> {integer(), integer()} | nil.
qpack_decode_int(S, Off, N) ->
    case ((Off < 0) orelse (Off >= al_len(S)) orelse (N < 1) orelse (N > 8)) of
        true -> nil;
        false ->
            Maxp = al_wrap((al_wrap((1 bsl (N band 63))) - 1)),
            V = (al_at(S, Off) band Maxp),
            case (V < Maxp) of
                true -> al_cons(V, al_wrap((Off + 1)));
                false -> qint_loop(S, al_wrap((Off + 1)), Maxp, 0)
            end
    end.

%% Encode a string literal with an n-bit length prefix under flags, optionally using Huffman coding
%% when use-huff is set and the Huffman form is strictly shorter than raw bytes.
% -spec qpack_encode_str(integer(), integer(), string(), boolean(), acr_huff:hufftable() | nil) -> string().
qpack_encode_str(Flags, N, S, UseHuff, Ht) ->
    case (al_truthy(UseHuff) andalso (not (Ht =:= nil orelse Ht =:= [])) andalso (al_len(S) > 0)) of
        true ->
            Hs = acr_huff:acr_huff_encode_with(Ht, S),
            case (al_len(Hs) < al_len(S)) of
                true -> (qpack_encode_int((Flags bor al_wrap((1 bsl (N band 63)))), N, al_len(Hs)) ++ Hs);
                false -> (qpack_encode_int(Flags, N, al_len(S)) ++ S)
            end;
        false -> (qpack_encode_int(Flags, N, al_len(S)) ++ S)
    end.

%% Decode a string literal whose H bit is bit n of the first byte, enforcing max-out decoded bytes.
%% Rejects Huffman strings when allow-huff is nil, and rejects invalid RFC 7541 padding/EOS when t.
% -spec qpack_decode_str(string(), integer(), integer(), boolean(), acr_huff:hufftable() | nil, integer()) -> {string(), integer()} | nil.
qpack_decode_str(S, Off, N, AllowHuff, Ht, MaxOut) ->
    case ((Off < 0) orelse (Off >= al_len(S)) orelse (N < 1) orelse (N > 7)) of
        true -> nil;
        false ->
            Hbit = (not ((al_at(S, Off) band al_wrap((1 bsl (N band 63)))) =:= 0)),
            case (al_truthy(Hbit) andalso (not al_truthy(AllowHuff))) of
                true -> nil;
                false ->
                    R = qpack_decode_int(S, Off, N),
                    case ((R =:= nil orelse R =:= []) orelse
                        (al_car(R) < 0) orelse
                        (al_car(R) > al_wrap((al_len(S) - al_cdr(R))))) of
                        true -> nil;
                        false ->
                            Start = al_cdr(R),
                            End = al_wrap((Start + al_car(R))),
                            case (not al_truthy(Hbit)) of
                                true ->
                                    case (al_car(R) > MaxOut) of
                                        true -> nil;
                                        false -> al_cons(al_sub(S, Start, End), End)
                                    end;
                                false ->
                                    Tbl = case (Ht =:= nil orelse Ht =:= []) of
                                        true -> acr_huff:acr_huff_build_table();
                                        false -> Ht
                                    end,
                                    case acr_huff:acr_huff_decode_range_with(Tbl, S, Start, End, MaxOut) of
                                        _ -> al_cons(v, End);
                                        _ -> nil;
                                        _ -> nil
                                    end
                            end
                    end
            end
    end.

%% Number of RFC 9204 static table entries.
% -spec qpack_static_count() -> integer().
qpack_static_count() ->
    99.

%% Zero-allocation O(1) lookup of static table field name for indices 0..49.
% local
% -spec st_name_lo(integer()) -> string().
st_name_lo(I) ->
    case I of
        0 -> ":authority";
        1 -> ":path";
        2 -> "age";
        3 -> "content-disposition";
        4 -> "content-length";
        5 -> "cookie";
        6 -> "date";
        7 -> "etag";
        8 -> "if-modified-since";
        9 -> "if-none-match";
        10 -> "last-modified";
        11 -> "link";
        12 -> "location";
        13 -> "referer";
        14 -> "set-cookie";
        15 -> ":method";
        16 -> ":method";
        17 -> ":method";
        18 -> ":method";
        19 -> ":method";
        20 -> ":method";
        21 -> ":method";
        22 -> ":scheme";
        23 -> ":scheme";
        24 -> ":status";
        25 -> ":status";
        26 -> ":status";
        27 -> ":status";
        28 -> ":status";
        29 -> "accept";
        30 -> "accept";
        31 -> "accept-encoding";
        32 -> "accept-ranges";
        33 -> "access-control-allow-headers";
        34 -> "access-control-allow-headers";
        35 -> "access-control-allow-origin";
        36 -> "cache-control";
        37 -> "cache-control";
        38 -> "cache-control";
        39 -> "cache-control";
        40 -> "cache-control";
        41 -> "cache-control";
        42 -> "content-encoding";
        43 -> "content-encoding";
        44 -> "content-type";
        45 -> "content-type";
        46 -> "content-type";
        47 -> "content-type";
        48 -> "content-type";
        49 -> "content-type";
        _ -> ""
    end.

%% Zero-allocation O(1) lookup of static table field name for indices 50..98.
% local
% -spec st_name_hi(integer()) -> string().
st_name_hi(I) ->
    case I of
        50 -> "content-type";
        51 -> "content-type";
        52 -> "content-type";
        53 -> "content-type";
        54 -> "content-type";
        55 -> "range";
        56 -> "strict-transport-security";
        57 -> "strict-transport-security";
        58 -> "strict-transport-security";
        59 -> "vary";
        60 -> "vary";
        61 -> "x-content-type-options";
        62 -> "x-xss-protection";
        63 -> ":status";
        64 -> ":status";
        65 -> ":status";
        66 -> ":status";
        67 -> ":status";
        68 -> ":status";
        69 -> ":status";
        70 -> ":status";
        71 -> ":status";
        72 -> "accept-language";
        73 -> "access-control-allow-credentials";
        74 -> "access-control-allow-credentials";
        75 -> "access-control-allow-headers";
        76 -> "access-control-allow-methods";
        77 -> "access-control-allow-methods";
        78 -> "access-control-allow-methods";
        79 -> "access-control-expose-headers";
        80 -> "access-control-request-headers";
        81 -> "access-control-request-method";
        82 -> "access-control-request-method";
        83 -> "alt-svc";
        84 -> "authorization";
        85 -> "content-security-policy";
        86 -> "early-data";
        87 -> "expect-ct";
        88 -> "forwarded";
        89 -> "if-range";
        90 -> "origin";
        91 -> "purpose";
        92 -> "server";
        93 -> "timing-allow-origin";
        94 -> "upgrade-insecure-requests";
        95 -> "user-agent";
        96 -> "x-forwarded-for";
        97 -> "x-frame-options";
        98 -> "x-frame-options";
        _ -> ""
    end.

%% Zero-allocation O(1) lookup of static table field value for indices 0..49.
% local
% -spec st_val_lo(integer()) -> string().
st_val_lo(I) ->
    case I of
        1 -> "/";
        2 -> "0";
        4 -> "0";
        15 -> "CONNECT";
        16 -> "DELETE";
        17 -> "GET";
        18 -> "HEAD";
        19 -> "OPTIONS";
        20 -> "POST";
        21 -> "PUT";
        22 -> "http";
        23 -> "https";
        24 -> "103";
        25 -> "200";
        26 -> "304";
        27 -> "404";
        28 -> "503";
        29 -> "*/*";
        30 -> "application/dns-message";
        31 -> "gzip, deflate, br";
        32 -> "bytes";
        33 -> "cache-control";
        34 -> "content-type";
        35 -> "*";
        36 -> "max-age=0";
        37 -> "max-age=2592000";
        38 -> "max-age=604800";
        39 -> "no-cache";
        40 -> "no-store";
        41 -> "public, max-age=31536000";
        42 -> "br";
        43 -> "gzip";
        44 -> "application/dns-message";
        45 -> "application/javascript";
        46 -> "application/json";
        47 -> "application/x-www-form-urlencoded";
        48 -> "image/gif";
        49 -> "image/jpeg";
        _ -> ""
    end.

%% Zero-allocation O(1) lookup of static table field value for indices 50..98.
% local
% -spec st_val_hi(integer()) -> string().
st_val_hi(I) ->
    case I of
        50 -> "image/png";
        51 -> "text/css";
        52 -> "text/html; charset=utf-8";
        53 -> "text/plain";
        54 -> "text/plain;charset=utf-8";
        55 -> "bytes=0-";
        56 -> "max-age=31536000";
        57 -> "max-age=31536000; includesubdomains";
        58 -> "max-age=31536000; includesubdomains; preload";
        59 -> "accept-encoding";
        60 -> "origin";
        61 -> "nosniff";
        62 -> "1; mode=block";
        63 -> "100";
        64 -> "204";
        65 -> "206";
        66 -> "302";
        67 -> "400";
        68 -> "403";
        69 -> "421";
        70 -> "425";
        71 -> "500";
        73 -> "FALSE";
        74 -> "TRUE";
        75 -> "*";
        76 -> "get";
        77 -> "get, post, options";
        78 -> "options";
        79 -> "content-length";
        80 -> "content-type";
        81 -> "get";
        82 -> "post";
        83 -> "clear";
        85 -> "script-src 'none'; object-src 'none'; base-uri 'none'";
        86 -> "1";
        91 -> "prefetch";
        93 -> "*";
        94 -> "1";
        97 -> "deny";
        98 -> "sameorigin";
        _ -> ""
    end.

%% Static table field name for index i (0..98).
% -spec qpack_static_name(integer()) -> string().
qpack_static_name(I) ->
    case (I < 50) of
        true -> st_name_lo(I);
        false -> st_name_hi(I)
    end.

%% Static table field value for index i (0..98).
% -spec qpack_static_val(integer()) -> string().
qpack_static_val(I) ->
    case (I < 50) of
        true -> st_val_lo(I);
        false -> st_val_hi(I)
    end.

%% Static table entry i (0..98) as (name . value).
% -spec qpack_static_entry(integer()) -> {string(), string()}.
qpack_static_entry(I) ->
    al_cons(qpack_static_name(I), qpack_static_val(I)).

%% Linear scan of static table entries from i..98; returns matching index or -1.
% local
% -spec st_find_loop(string(), string(), boolean(), integer()) -> integer().
st_find_loop(Name, Value, WantValue, I) ->
    case (I >= 99) of
        true -> -1;
        false -> case ((qpack_static_name(I) =:= Name) andalso
            ((not al_truthy(WantValue)) orelse (qpack_static_val(I) =:= Value))) of
            true -> I;
            false -> st_find_loop(Name, Value, WantValue, al_wrap((I + 1)))
        end
    end.

%% Find first static table entry matching name (and value when want-value), or -1.
% -spec qpack_static_find(string(), string(), boolean()) -> integer().
qpack_static_find(Name, Value, WantValue) ->
    st_find_loop(Name, Value, WantValue, 0).

make_qpackentry(AbsIdx, Name, Value, Size) -> #qpackentry{abs_idx = AbsIdx, name = Name, value = Value, size = Size}.
qpackentry_p(X) -> is_record(X, qpackentry).
qpackentry_abs_idx(#qpackentry{abs_idx = Val}) -> Val.
qpackentry_with_abs_idx(Rec, Val) -> Rec#qpackentry{abs_idx = Val}.
qpackentry_name(#qpackentry{name = Val}) -> Val.
qpackentry_with_name(Rec, Val) -> Rec#qpackentry{name = Val}.
qpackentry_value(#qpackentry{value = Val}) -> Val.
qpackentry_with_value(Rec, Val) -> Rec#qpackentry{value = Val}.
qpackentry_size(#qpackentry{size = Val}) -> Val.
qpackentry_with_size(Rec, Val) -> Rec#qpackentry{size = Val}.

make_qpacksecref(Ric, MinRef) -> #qpacksecref{ric = Ric, min_ref = MinRef}.
qpacksecref_p(X) -> is_record(X, qpacksecref).
qpacksecref_ric(#qpacksecref{ric = Val}) -> Val.
qpacksecref_with_ric(Rec, Val) -> Rec#qpacksecref{ric = Val}.
qpacksecref_min_ref(#qpacksecref{min_ref = Val}) -> Val.
qpacksecref_with_min_ref(Rec, Val) -> Rec#qpacksecref{min_ref = Val}.

make_qpacktable(MaxCap, PeerMaxCap, Cap, Size, InsertCount, DroppedCount, KnownReceived, MaxBlocked, Entries, Unacked, UnackedCount, Huff) -> #qpacktable{max_cap = MaxCap, peer_max_cap = PeerMaxCap, cap = Cap, size = Size, insert_count = InsertCount, dropped_count = DroppedCount, known_received = KnownReceived, max_blocked = MaxBlocked, entries = Entries, unacked = Unacked, unacked_count = UnackedCount, huff = Huff}.
qpacktable_p(X) -> is_record(X, qpacktable).
qpacktable_max_cap(#qpacktable{max_cap = Val}) -> Val.
qpacktable_with_max_cap(Rec, Val) -> Rec#qpacktable{max_cap = Val}.
qpacktable_peer_max_cap(#qpacktable{peer_max_cap = Val}) -> Val.
qpacktable_with_peer_max_cap(Rec, Val) -> Rec#qpacktable{peer_max_cap = Val}.
qpacktable_cap(#qpacktable{cap = Val}) -> Val.
qpacktable_with_cap(Rec, Val) -> Rec#qpacktable{cap = Val}.
qpacktable_size(#qpacktable{size = Val}) -> Val.
qpacktable_with_size(Rec, Val) -> Rec#qpacktable{size = Val}.
qpacktable_insert_count(#qpacktable{insert_count = Val}) -> Val.
qpacktable_with_insert_count(Rec, Val) -> Rec#qpacktable{insert_count = Val}.
qpacktable_dropped_count(#qpacktable{dropped_count = Val}) -> Val.
qpacktable_with_dropped_count(Rec, Val) -> Rec#qpacktable{dropped_count = Val}.
qpacktable_known_received(#qpacktable{known_received = Val}) -> Val.
qpacktable_with_known_received(Rec, Val) -> Rec#qpacktable{known_received = Val}.
qpacktable_max_blocked(#qpacktable{max_blocked = Val}) -> Val.
qpacktable_with_max_blocked(Rec, Val) -> Rec#qpacktable{max_blocked = Val}.
qpacktable_entries(#qpacktable{entries = Val}) -> Val.
qpacktable_with_entries(Rec, Val) -> Rec#qpacktable{entries = Val}.
qpacktable_unacked(#qpacktable{unacked = Val}) -> Val.
qpacktable_with_unacked(Rec, Val) -> Rec#qpacktable{unacked = Val}.
qpacktable_unacked_count(#qpacktable{unacked_count = Val}) -> Val.
qpacktable_with_unacked_count(Rec, Val) -> Rec#qpacktable{unacked_count = Val}.
qpacktable_huff(#qpacktable{huff = Val}) -> Val.
qpacktable_with_huff(Rec, Val) -> Rec#qpacktable{huff = Val}.

make_qpackstreamres(Tbl, Rest, Err) -> #qpackstreamres{tbl = Tbl, rest = Rest, err = Err}.
qpackstreamres_p(X) -> is_record(X, qpackstreamres).
qpackstreamres_tbl(#qpackstreamres{tbl = Val}) -> Val.
qpackstreamres_with_tbl(Rec, Val) -> Rec#qpackstreamres{tbl = Val}.
qpackstreamres_rest(#qpackstreamres{rest = Val}) -> Val.
qpackstreamres_with_rest(Rec, Val) -> Rec#qpackstreamres{rest = Val}.
qpackstreamres_err(#qpackstreamres{err = Val}) -> Val.
qpackstreamres_with_err(Rec, Val) -> Rec#qpackstreamres{err = Val}.

make_qpackencres(Tbl, EncInsts, Block, Ric) -> #qpackencres{tbl = Tbl, enc_insts = EncInsts, block = Block, ric = Ric}.
qpackencres_p(X) -> is_record(X, qpackencres).
qpackencres_tbl(#qpackencres{tbl = Val}) -> Val.
qpackencres_with_tbl(Rec, Val) -> Rec#qpackencres{tbl = Val}.
qpackencres_enc_insts(#qpackencres{enc_insts = Val}) -> Val.
qpackencres_with_enc_insts(Rec, Val) -> Rec#qpackencres{enc_insts = Val}.
qpackencres_block(#qpackencres{block = Val}) -> Val.
qpackencres_with_block(Rec, Val) -> Rec#qpackencres{block = Val}.
qpackencres_ric(#qpackencres{ric = Val}) -> Val.
qpackencres_with_ric(Rec, Val) -> Rec#qpackencres{ric = Val}.

make_qpackdecres(Status, Fields, Ric, Err) -> #qpackdecres{status = Status, fields = Fields, ric = Ric, err = Err}.
qpackdecres_p(X) -> is_record(X, qpackdecres).
qpackdecres_status(#qpackdecres{status = Val}) -> Val.
qpackdecres_with_status(Rec, Val) -> Rec#qpackdecres{status = Val}.
qpackdecres_fields(#qpackdecres{fields = Val}) -> Val.
qpackdecres_with_fields(Rec, Val) -> Rec#qpackdecres{fields = Val}.
qpackdecres_ric(#qpackdecres{ric = Val}) -> Val.
qpackdecres_with_ric(Rec, Val) -> Rec#qpackdecres{ric = Val}.
qpackdecres_err(#qpackdecres{err = Val}) -> Val.
qpackdecres_with_err(Rec, Val) -> Rec#qpackdecres{err = Val}.

%% RFC 9204 Section 3.2.1 entry size: len(name) + len(value) + 32.
% -spec qpack_entry_size(string(), string()) -> integer().
qpack_entry_size(Name, Value) ->
    al_wrap((32 + al_wrap((al_len(Name) + al_len(Value))))).

%% Construct an empty QPACK dynamic table bounded by max-cap and max-blocked streams.
% -spec qpack_table_new(integer(), integer()) -> qpacktable().
qpack_table_new(MaxCap, MaxBlocked) ->
    Mc = case (MaxCap < 0) of
        true -> 0;
        false -> case (MaxCap > hard_max_table_cap()) of
            true -> hard_max_table_cap();
            false -> MaxCap
        end
    end,
    Mb = case (MaxBlocked < 0) of
        true -> 0;
        false -> case (MaxBlocked > 1024) of
            true -> 1024;
            false -> MaxBlocked
        end
    end,
    make_qpacktable(Mc, Mc, 0, 0, 0, 0, 0, Mb, #{}, #{}, 0, acr_huff:acr_huff_build_table()).

%% Construct an encoder QPACK dynamic table storing peer's advertised SETTINGS_QPACK_MAX_TABLE_CAPACITY
%% separately from the active capacity eff-cap (RFC 9204 Section 3.2.3 & Section 4.5.1.1).
% -spec qpack_table_new_encoder(integer(), integer(), integer()) -> qpacktable() | nil.
qpack_table_new_encoder(PeerMaxCap, EffCap, MaxBlocked) ->
    case ((PeerMaxCap < 0) orelse (EffCap < 0)) of
        true -> nil;
        false ->
            Pmc = case (PeerMaxCap > qint_max()) of
                true -> qint_max();
                false -> PeerMaxCap
            end,
            Lim = case (Pmc < hard_max_table_cap()) of
                true -> Pmc;
                false -> hard_max_table_cap()
            end,
            Ec = case (EffCap > Lim) of
                true -> Lim;
                false -> EffCap
            end,
            Mb = case (MaxBlocked < 0) of
                true -> 0;
                false -> case (MaxBlocked > 1024) of
                    true -> 1024;
                    false -> MaxBlocked
                end
            end,
            make_qpacktable(Ec, Pmc, Ec, 0, 0, 0, 0, Mb, #{}, #{}, 0, acr_huff:acr_huff_build_table())
    end.

%% True when a QpackTable's counters, caps, and entry map length are structurally consistent.
% local
% -spec table_consistent_p(qpacktable()) -> boolean().
table_consistent_p(T) ->
    Mc = qpacktable_max_cap(T),
    Cap = qpacktable_cap(T),
    Sz = qpacktable_size(T),
    Ic = qpacktable_insert_count(T),
    Dr = qpacktable_dropped_count(T),
    ((Mc >= 0) andalso
        (Mc =< hard_max_table_cap()) andalso
        (Cap >= 0) andalso
        (Cap =< Mc) andalso
        (Sz >= 0) andalso
        (Dr >= 0) andalso
        (Ic >= Dr) andalso
        (al_len(qpacktable_entries(T)) =:= al_wrap((Ic - Dr)))).

%% Evict oldest entries (lowest absolute indices) until current size <= target-size.
% local
% -spec evict_loop(#{integer() => qpackentry()}, integer(), integer(), integer(), integer()) -> {#{integer() => qpackentry()}, {integer(), integer()}}.
evict_loop(Entries, Size, Dropped, Ic, Target) ->
    case ((Size =< Target) orelse (Dropped >= Ic)) of
        true -> [Entries | al_cons(case (Size < 0) of
    true -> 0;
    false -> Size
end, Dropped)];
        false -> case (not maps:is_key(Dropped, Entries)) of
            true -> [Entries | al_cons(0, Ic)];
            false -> E = maps:get(Dropped, Entries, nil),
            Ns = al_wrap((Size - qpackentry_size(E))),
            evict_loop(
                maps:remove(Dropped, Entries),
                case (Ns < 0) of
                    true -> 0;
                    false -> Ns
                end,
                al_wrap((Dropped + 1)),
                Ic,
                Target
            )
        end
    end.

%% Set active dynamic table capacity (0 <= new-cap <= max-cap), evicting oldest entries as needed.
% -spec qpack_table_set_cap(qpacktable(), integer()) -> qpacktable() | nil.
qpack_table_set_cap(T, NewCap) ->
    case ((not al_truthy(table_consistent_p(T))) orelse
        (NewCap < 0) orelse
        (NewCap > qpacktable_max_cap(T))) of
        true -> nil;
        false ->
            Ev = evict_loop(
                qpacktable_entries(T),
                qpacktable_size(T),
                qpacktable_dropped_count(T),
                qpacktable_insert_count(T),
                NewCap
            ),
            make_qpacktable(
                qpacktable_max_cap(T),
                qpacktable_peer_max_cap(T),
                NewCap,
                al_car(al_cdr(Ev)),
                qpacktable_insert_count(T),
                al_cdr(al_cdr(Ev)),
                qpacktable_known_received(T),
                qpacktable_max_blocked(T),
                al_car(Ev),
                qpacktable_unacked(T),
                qpacktable_unacked_count(T),
                qpacktable_huff(T)
            )
    end.

%% Insert (name, value) into the dynamic table; returns nil if entry size exceeds active capacity.
% -spec qpack_table_insert(qpacktable(), string(), string()) -> qpacktable() | nil.
qpack_table_insert(T, Name, Value) ->
    case (not al_truthy(table_consistent_p(T))) of
        true -> nil;
        false ->
            Esz = qpack_entry_size(Name, Value),
            Cap = qpacktable_cap(T),
            case (Esz > Cap) of
                true -> nil;
                false ->
                    Ic = qpacktable_insert_count(T),
                    Ev = evict_loop(
                        qpacktable_entries(T),
                        qpacktable_size(T),
                        qpacktable_dropped_count(T),
                        Ic,
                        al_wrap((Cap - Esz))
                    ),
                    Ent = make_qpackentry(Ic, Name, Value, Esz),
                    make_qpacktable(
                        qpacktable_max_cap(T),
                        qpacktable_peer_max_cap(T),
                        Cap,
                        al_wrap((al_car(al_cdr(Ev)) + Esz)),
                        al_wrap((Ic + 1)),
                        al_cdr(al_cdr(Ev)),
                        qpacktable_known_received(T),
                        qpacktable_max_blocked(T),
                        al_put(al_car(Ev), Ic, Ent),
                        qpacktable_unacked(T),
                        qpacktable_unacked_count(T),
                        qpacktable_huff(T)
                    )
            end
    end.

%% Look up a live dynamic table entry by absolute index, or nil if evicted or out of range.
% -spec qpack_table_get_abs(qpacktable(), integer()) -> qpackentry() | nil.
qpack_table_get_abs(T, Abs) ->
    case ((Abs < qpacktable_dropped_count(T)) orelse (Abs >= qpacktable_insert_count(T))) of
        true -> nil;
        false ->
            case maps:is_key(Abs, qpacktable_entries(T)) of
                true -> maps:get(Abs, qpacktable_entries(T), nil);
                false -> nil
            end
    end.

%% Scan dynamic entries from newest (abs) down to dropped for exact or name-only match; -1 on miss.
% local
% -spec dyn_find_loop(#{integer() => qpackentry()}, integer(), integer(), string(), string(), boolean()) -> integer().
dyn_find_loop(Entries, Abs, Dropped, Name, Value, WantValue) ->
    case ((Abs < Dropped) orelse (not maps:is_key(Abs, Entries))) of
        true -> -1;
        false ->
            E = maps:get(Abs, Entries, nil),
            case ((qpackentry_name(E) =:= Name) andalso
                ((not al_truthy(WantValue)) orelse (qpackentry_value(E) =:= Value))) of
                true -> Abs;
                false -> dyn_find_loop(Entries, al_wrap((Abs - 1)), Dropped, Name, Value, WantValue)
            end
    end.

%% Find the newest live dynamic table entry matching name (and value when want-value), or -1.
% -spec qpack_table_find(qpacktable(), string(), string(), boolean()) -> integer().
qpack_table_find(T, Name, Value, WantValue) ->
    case (not al_truthy(table_consistent_p(T))) of
        true -> -1;
        false ->
            dyn_find_loop(
                qpacktable_entries(T),
                al_wrap((qpacktable_insert_count(T) - 1)),
                qpacktable_dropped_count(T),
                Name,
                Value,
                WantValue
            )
    end.

%% RFC 9204 Section 4.5.1.1 wire encoding of Required Insert Count.
% -spec qpack_encode_ric(integer(), integer()) -> integer().
qpack_encode_ric(MaxCap, Ric) ->
    Me = al_wrap(al_div(MaxCap, 32)),
    case ((Ric =< 0) orelse (Me =< 0)) of
        true -> 0;
        false -> al_wrap((al_mod(Ric, al_wrap((2 * Me))) + 1))
    end.

%% RFC 9204 Section 4.5.1.1 wire decoding of Encoded Insert Count; returns decoded RIC >= 0, or -1 on error.
% -spec qpack_decode_ric(integer(), integer(), integer()) -> integer().
qpack_decode_ric(MaxCap, TotalInserts, EncRic) ->
    case (EncRic =:= 0) of
        true -> 0;
        false -> case ((MaxCap < 0) orelse (TotalInserts < 0)) of
            true -> -1;
            false -> Me = al_wrap(al_div(MaxCap, 32)),
            case ((Me =< 0) orelse (TotalInserts > al_wrap((1152921504606846975 - Me)))) of
                true -> -1;
                false ->
                    Fr = al_wrap((2 * Me)),
                    case ((EncRic < 0) orelse (EncRic > Fr)) of
                        true -> -1;
                        false ->
                            Maxv = al_wrap((TotalInserts + Me)),
                            Maxw = al_wrap((al_wrap(al_div(Maxv, Fr)) * Fr)),
                            case (al_wrap((EncRic - 1)) > al_wrap((1152921504606846975 - Maxw))) of
                                true -> -1;
                                false ->
                                    R0 = al_wrap((Maxw + al_wrap((EncRic - 1)))),
                                    case (R0 =< Maxv) of
                                        true -> case (R0 =:= 0) of
                                            true -> -1;
                                            false -> R0
                                        end;
                                        false -> case (R0 =< Fr) of
                                            true -> -1;
                                            false -> R1 = al_wrap((R0 - Fr)),
                                            case (R1 =< 0) of
                                                true -> -1;
                                                false -> R1
                                            end
                                        end
                                    end
                            end
                    end
            end
        end
    end.

%% Encode Set Dynamic Table Capacity (001xxxxx, 5-bit prefix).
% -spec qpack_enc_set_cap(integer()) -> string().
qpack_enc_set_cap(Cap) ->
    qpack_encode_int(32, 5, Cap).

%% Encode Insert With Name Reference (1Txxxxxx, 6-bit prefix + value string literal).
% -spec qpack_enc_insert_name_ref(boolean(), integer(), string(), boolean(), acr_huff:hufftable()) -> string().
qpack_enc_insert_name_ref(Static, Idx, Val, UseHuff, Ht) ->
    (qpack_encode_int(
    case al_truthy(Static) of
        true -> 192;
        false -> 128
    end,
    6,
    Idx
) ++ qpack_encode_str(0, 7, Val, UseHuff, Ht)).

%% Encode Insert With Literal Name (01Hxxxxx, 5-bit prefix name + 7-bit prefix value).
% -spec qpack_enc_insert_literal(string(), string(), boolean(), acr_huff:hufftable()) -> string().
qpack_enc_insert_literal(Name, Val, UseHuff, Ht) ->
    (qpack_encode_str(64, 5, Name, UseHuff, Ht) ++ qpack_encode_str(0, 7, Val, UseHuff, Ht)).

%% Encode Duplicate (000xxxxx, 5-bit prefix relative dynamic index).
% -spec qpack_enc_duplicate(integer()) -> string().
qpack_enc_duplicate(RelIdx) ->
    qpack_encode_int(0, 5, RelIdx).

%% Encode Section Acknowledgment (1xxxxxxx, 7-bit prefix stream id).
% -spec qpack_enc_section_ack(integer()) -> string().
qpack_enc_section_ack(Sid) ->
    qpack_encode_int(128, 7, Sid).

%% Encode Stream Cancellation (01xxxxxx, 6-bit prefix stream id).
% -spec qpack_enc_stream_cancel(integer()) -> string().
qpack_enc_stream_cancel(Sid) ->
    qpack_encode_int(64, 6, Sid).

%% Encode Insert Count Increment (00xxxxxx, 6-bit prefix increment > 0).
% -spec qpack_enc_ic_inc(integer()) -> string().
qpack_enc_ic_inc(Inc) ->
    qpack_encode_int(0, 6, Inc).

%% Walk continuation bytes to distinguish truncation from shift overflow or value > max-val.
% local
% -spec int_trunc_loop(string(), integer(), integer(), integer(), integer()) -> boolean().
int_trunc_loop(S, Off, Acc, Shift, MaxVal) ->
    case ((Shift > 49) orelse (Acc > MaxVal)) of
        true -> nil;
        false -> case (Off >= al_len(S)) of
            true -> true;
            false -> case (al_at(S, Off) < 128) of
                true -> nil;
                false -> NextAcc = al_wrap((Acc + al_wrap(((al_at(S, Off) band 127) bsl (Shift band 63))))),
                case ((NextAcc < 0) orelse (NextAcc > MaxVal)) of
                    true -> nil;
                    false -> int_trunc_loop(S, al_wrap((Off + 1)), NextAcc, al_wrap((Shift + 7)), MaxVal)
                end
            end
        end
    end.

%% True when a prefix integer starting at off is truncated and can still decode <= max-val.
% local
% -spec int_truncated_bounded_p(string(), integer(), integer(), integer()) -> boolean().
int_truncated_bounded_p(S, Off, N, MaxVal) ->
    Lim = al_len(S),
    case (MaxVal < 0) of
        true -> nil;
        false -> case (Off >= Lim) of
            true -> true;
            false -> Maxp = al_wrap((al_wrap((1 bsl (N band 63))) - 1)),
            case (((al_at(S, Off) band Maxp) < Maxp) orelse (Maxp > MaxVal)) of
                true -> nil;
                false -> int_trunc_loop(S, al_wrap((Off + 1)), Maxp, 0, MaxVal)
            end
        end
    end.

%% True when a prefix integer starting at off is merely truncated (more stream bytes may complete it).
% local
% -spec int_truncated_p(string(), integer(), integer()) -> boolean().
int_truncated_p(S, Off, N) ->
    int_truncated_bounded_p(S, Off, N, qint_max()).

%% Maximum wire bytes for a string literal of at most max-len decoded bytes.
%% When the Huffman H bit (bit n) is set, RFC 7541 Appendix B codes use up to 30 bits/byte + 7 pad bits.
% local
% -spec str_wire_max(string(), integer(), integer(), integer()) -> integer().
str_wire_max(S, Off, N, MaxLen) ->
    case ((Off >= 0) andalso
        (Off < al_len(S)) andalso
        (not ((al_at(S, Off) band al_wrap((1 bsl (N band 63)))) =:= 0))) of
        true -> al_wrap(al_div(al_wrap((al_wrap((MaxLen * 30)) + 7)), 8));
        false -> MaxLen
    end.

%% True when a string literal starting at off is truncated and its declared wire length fits in str-wire-max.
% local
% -spec str_truncated_p(string(), integer(), integer(), integer()) -> boolean().
str_truncated_p(S, Off, N, MaxLen) ->
    case (MaxLen < 0) of
        true -> nil;
        false -> case (Off >= al_len(S)) of
            true -> true;
            false -> Wmax = str_wire_max(S, Off, N, MaxLen),
            R = qpack_decode_int(S, Off, N),
            case (R =:= nil orelse R =:= []) of
                true -> int_truncated_bounded_p(S, Off, N, Wmax);
                false ->
                    ((al_car(R) >= 0) andalso
                        (al_car(R) =< Wmax) andalso
                        (al_car(R) > al_wrap((al_len(S) - al_cdr(R)))))
            end
        end
    end.

%% Resolve a QPACK encoder name reference: fixed table when is-st, else relative dynamic index; nil if invalid.
% local
% -spec enc_ref_name(qpacktable(), boolean(), integer()) -> string() | nil.
enc_ref_name(Tbl, IsSt, Idx) ->
    case al_truthy(IsSt) of
        true ->
            case ((Idx < 0) orelse (Idx >= 99)) of
                true -> nil;
                false -> qpack_static_name(Idx)
            end;
        false ->
            E = qpack_table_get_abs(Tbl, al_wrap((al_wrap((qpacktable_insert_count(Tbl) - 1)) - Idx))),
            case (E =:= nil orelse E =:= []) of
                true -> nil;
                false -> qpackentry_name(E)
            end
    end.

%% Minimum total buffer length needed for a string literal at off (plus tail following bytes),
%% 0 when all bytes are already present, or -1 if invalid/oversized for str-wire-max.
% local
% -spec str_need_bytes(string(), integer(), integer(), integer(), integer()) -> integer().
str_need_bytes(S, Off, N, MaxLen, Tail) ->
    Slen = al_len(S),
    case (MaxLen < 0) of
        true -> -1;
        false -> case (Off >= Slen) of
            true -> al_wrap((Off + al_wrap((1 + Tail))));
            false -> Wmax = str_wire_max(S, Off, N, MaxLen),
            R = qpack_decode_int(S, Off, N),
            case (R =:= nil orelse R =:= []) of
                true ->
                    case al_truthy(int_truncated_bounded_p(S, Off, N, Wmax)) of
                        true -> al_wrap((Slen + 1));
                        false -> -1
                    end;
                false ->
                    Dlen = al_car(R),
                    Start = al_cdr(R),
                    case ((Dlen < 0) orelse (Dlen > Wmax)) of
                        true -> -1;
                        false ->
                            Need = al_wrap((al_wrap((Start + Dlen)) + Tail)),
                            case (Need > Slen) of
                                true -> Need;
                                false -> 0
                            end
                    end
            end
        end
    end.

%% Minimum total bytes required before the pending encoder stream instruction at offset 0 of buf
%% can complete: returns > len(buf) when more bytes are needed, 0 when ready to decode, or -1 on error 513.
% -spec qpack_enc_stream_need(qpacktable(), string()) -> integer().
qpack_enc_stream_need(Tbl, Buf) ->
    Slen = al_len(Buf),
    case (Slen =:= 0) of
        true -> 0;
        false ->
            B = al_at(Buf, 0),
            Cap = qpacktable_cap(Tbl),
            case ((B band 128) =:= 128) of
                true -> case (Cap < 32) of
                    true -> -1;
                    false ->
                        IsSt = ((B band 64) =:= 64),
                        Ri = qpack_decode_int(Buf, 0, 6),
                        case (Ri =:= nil orelse Ri =:= []) of
                            true ->
                                case al_truthy(int_truncated_bounded_p(
                                    Buf,
                                    0,
                                    6,
                                    case al_truthy(IsSt) of
                                        true -> 98;
                                        false -> al_wrap((qpacktable_insert_count(Tbl) - 1))
                                    end
                                )) of
                                    true -> al_wrap((Slen + 1));
                                    false -> -1
                                end;
                            false ->
                                Nm = enc_ref_name(Tbl, IsSt, al_car(Ri)),
                                case (Nm =:= nil orelse Nm =:= []) of
                                    true -> -1;
                                    false -> str_need_bytes(Buf, al_cdr(Ri), 7, al_wrap((al_wrap((Cap - 32)) - al_len(Nm))), 0)
                                end
                        end
                end;
                false -> case ((B band 192) =:= 64) of
                    true -> NameMax = al_wrap((Cap - 32)),
                    Nn = str_need_bytes(Buf, 0, 5, NameMax, 1),
                    case (not (Nn =:= 0)) of
                        true -> Nn;
                        false ->
                            Rn = qpack_decode_str(Buf, 0, 5, true, qpacktable_huff(Tbl), NameMax),
                            case (Rn =:= nil orelse Rn =:= []) of
                                true -> -1;
                                false -> str_need_bytes(Buf, al_cdr(Rn), 7, al_wrap((NameMax - al_len(al_car(Rn)))), 0)
                            end
                    end;
                    false -> case ((B band 224) =:= 32) of
                        true -> Rc = qpack_decode_int(Buf, 0, 5),
                        case (Rc =:= nil orelse Rc =:= []) of
                            true -> case al_truthy(int_truncated_bounded_p(Buf, 0, 5, qpacktable_max_cap(Tbl))) of
                                true -> al_wrap((Slen + 1));
                                false -> -1
                            end;
                            false -> case ((al_car(Rc) < 0) orelse (al_car(Rc) > qpacktable_max_cap(Tbl))) of
                                true -> -1;
                                false -> 0
                            end
                        end;
                        false -> Rd = qpack_decode_int(Buf, 0, 5),
                        case (Rd =:= nil orelse Rd =:= []) of
                            true ->
                                case al_truthy(int_truncated_bounded_p(Buf, 0, 5, al_wrap((qpacktable_insert_count(Tbl) - 1)))) of
                                    true -> al_wrap((Slen + 1));
                                    false -> -1
                                end;
                            false -> 0
                        end
                    end
                end
            end
    end.

%% Apply Insert With Name Reference (1Txxxxxx) at off; status 0=ok, 1=need-more, 2=error 513.
% local
% -spec enc_inst_name_ref(qpacktable(), string(), integer(), boolean()) -> {integer(), {qpacktable(), integer()}}.
enc_inst_name_ref(Tbl, S, Off, IsSt) ->
    Cap = qpacktable_cap(Tbl),
    Ht = qpacktable_huff(Tbl),
    case (Cap < 32) of
        true -> [2 | al_cons(Tbl, Off)];
        false ->
            Ri = qpack_decode_int(S, Off, 6),
            case (Ri =:= nil orelse Ri =:= []) of
                true ->
                    [case al_truthy(int_truncated_bounded_p(
    S,
    Off,
    6,
    case al_truthy(IsSt) of
        true -> 98;
        false -> al_wrap((qpacktable_insert_count(Tbl) - 1))
    end
)) of
    true -> 1;
    false -> 2
end | al_cons(Tbl, Off)];
                false ->
                    Nm = enc_ref_name(Tbl, IsSt, al_car(Ri)),
                    case (Nm =:= nil orelse Nm =:= []) of
                        true -> [2 | al_cons(Tbl, Off)];
                        false ->
                            ValMax = al_wrap((al_wrap((Cap - 32)) - al_len(Nm))),
                            case (ValMax < 0) of
                                true -> [2 | al_cons(Tbl, Off)];
                                false ->
                                    Rv = qpack_decode_str(S, al_cdr(Ri), 7, true, Ht, ValMax),
                                    case (Rv =:= nil orelse Rv =:= []) of
                                        true ->
                                            [case al_truthy(str_truncated_p(S, al_cdr(Ri), 7, ValMax)) of
    true -> 1;
    false -> 2
end | al_cons(Tbl, Off)];
                                        false ->
                                            T2 = qpack_table_insert(Tbl, Nm, al_car(Rv)),
                                            case (T2 =:= nil orelse T2 =:= []) of
                                                true -> [2 | al_cons(Tbl, Off)];
                                                false -> [0 | al_cons(T2, al_cdr(Rv))]
                                            end
                                    end
                            end
                    end
            end
    end.

%% Apply Insert With Literal Name (01Hxxxxx) at off; status 0=ok, 1=need-more, 2=error 513.
% local
% -spec enc_inst_lit_name(qpacktable(), string(), integer()) -> {integer(), {qpacktable(), integer()}}.
enc_inst_lit_name(Tbl, S, Off) ->
    NameMax = al_wrap((qpacktable_cap(Tbl) - 32)),
    Ht = qpacktable_huff(Tbl),
    case (NameMax < 0) of
        true -> [2 | al_cons(Tbl, Off)];
        false ->
            Rn = qpack_decode_str(S, Off, 5, true, Ht, NameMax),
            case (Rn =:= nil orelse Rn =:= []) of
                true ->
                    [case al_truthy(str_truncated_p(S, Off, 5, NameMax)) of
    true -> 1;
    false -> 2
end | al_cons(Tbl, Off)];
                false ->
                    ValMax = al_wrap((NameMax - al_len(al_car(Rn)))),
                    case (ValMax < 0) of
                        true -> [2 | al_cons(Tbl, Off)];
                        false ->
                            Rv = qpack_decode_str(S, al_cdr(Rn), 7, true, Ht, ValMax),
                            case (Rv =:= nil orelse Rv =:= []) of
                                true ->
                                    [case al_truthy(str_truncated_p(S, al_cdr(Rn), 7, ValMax)) of
    true -> 1;
    false -> 2
end | al_cons(Tbl, Off)];
                                false ->
                                    T2 = qpack_table_insert(Tbl, al_car(Rn), al_car(Rv)),
                                    case (T2 =:= nil orelse T2 =:= []) of
                                        true -> [2 | al_cons(Tbl, Off)];
                                        false -> [0 | al_cons(T2, al_cdr(Rv))]
                                    end
                            end
                    end
            end
    end.

%% Apply one QPACK encoder stream instruction at off; returns (status . (tbl . next-off)) where
%% status 0 = consumed, 1 = need more bytes, 2 = QPACK_ENCODER_STREAM_ERROR (513).
% local
% -spec enc_inst_step(qpacktable(), string(), integer()) -> {integer(), {qpacktable(), integer()}}.
enc_inst_step(Tbl, S, Off) ->
    B = al_at(S, Off),
    case ((B band 128) =:= 128) of
        true -> enc_inst_name_ref(Tbl, S, Off, ((B band 64) =:= 64));
        false -> case ((B band 192) =:= 64) of
            true -> enc_inst_lit_name(Tbl, S, Off);
            false -> case ((B band 224) =:= 32) of
                true -> Rc = qpack_decode_int(S, Off, 5),
                case (Rc =:= nil orelse Rc =:= []) of
                    true ->
                        [case al_truthy(int_truncated_bounded_p(S, Off, 5, qpacktable_max_cap(Tbl))) of
    true -> 1;
    false -> 2
end | al_cons(Tbl, Off)];
                    false ->
                        T2 = qpack_table_set_cap(Tbl, al_car(Rc)),
                        case (T2 =:= nil orelse T2 =:= []) of
                            true -> [2 | al_cons(Tbl, Off)];
                            false -> [0 | al_cons(T2, al_cdr(Rc))]
                        end
                end;
                false -> Rd = qpack_decode_int(S, Off, 5),
                case (Rd =:= nil orelse Rd =:= []) of
                    true ->
                        [case al_truthy(int_truncated_bounded_p(S, Off, 5, al_wrap((qpacktable_insert_count(Tbl) - 1)))) of
    true -> 1;
    false -> 2
end | al_cons(Tbl, Off)];
                    false ->
                        E = qpack_table_get_abs(Tbl, al_wrap((al_wrap((qpacktable_insert_count(Tbl) - 1)) - al_car(Rd)))),
                        case (E =:= nil orelse E =:= []) of
                            true -> [2 | al_cons(Tbl, Off)];
                            false ->
                                T2_1 = qpack_table_insert(Tbl, qpackentry_name(E), qpackentry_value(E)),
                                case (T2_1 =:= nil orelse T2_1 =:= []) of
                                    true -> [2 | al_cons(Tbl, Off)];
                                    false -> [0 | al_cons(T2_1, al_cdr(Rd))]
                                end
                        end
                end
            end
        end
    end.

%% Fold encoder stream instructions over buf[off..len(buf)).
% local
% -spec enc_stream_loop(qpacktable(), string(), integer()) -> qpackstreamres().
enc_stream_loop(Tbl, Buf, Off) ->
    case (Off >= al_len(Buf)) of
        true -> make_qpackstreamres(Tbl, "", 0);
        false ->
            R = enc_inst_step(Tbl, Buf, Off),
            case (al_car(R) =:= 0) of
                true -> enc_stream_loop(al_car(al_cdr(R)), Buf, al_cdr(al_cdr(R)));
                false -> case (al_car(R) =:= 1) of
                    true -> make_qpackstreamres(Tbl, al_sub(Buf, Off, al_len(Buf)), 0);
                    false -> make_qpackstreamres(Tbl, "", 513)
                end
            end
    end.

%% Apply incoming bytes from the peer's QPACK encoder stream (0x02); err=513 on protocol violation.
% -spec qpack_apply_encoder_stream(qpacktable(), string()) -> qpackstreamres().
qpack_apply_encoder_stream(Tbl, Buf) ->
    enc_stream_loop(Tbl, Buf, 0).

%% Fold decoder stream (0x03) instructions over buf[off..len(buf)); err=514 on protocol violation.
% local
% -spec dec_stream_loop(qpacktable(), string(), integer()) -> qpackstreamres().
dec_stream_loop(Tbl, Buf, Off) ->
    case (Off >= al_len(Buf)) of
        true -> make_qpackstreamres(Tbl, "", 0);
        false ->
            B = al_at(Buf, Off),
            case ((B band 128) =:= 128) of
                true -> R = qpack_decode_int(Buf, Off, 7),
                case (R =:= nil orelse R =:= []) of
                    true -> case al_truthy(int_truncated_p(Buf, Off, 7)) of
                        true -> make_qpackstreamres(Tbl, al_sub(Buf, Off, al_len(Buf)), 0);
                        false -> make_qpackstreamres(Tbl, "", 514)
                    end;
                    false -> case (al_car(R) < 0) of
                        true -> make_qpackstreamres(Tbl, "", 514);
                        false -> Sid = al_car(R),
                        Ua = qpacktable_unacked(Tbl),
                        case ((not maps:is_key(Sid, Ua)) orelse al_null(maps:get(Sid, Ua, nil))) of
                            true -> make_qpackstreamres(Tbl, "", 514);
                            false ->
                                Refs = maps:get(Sid, Ua, nil),
                                Ref = al_car(Refs),
                                RestRefs = al_cdr(Refs),
                                Ua2 = case (RestRefs =:= nil orelse RestRefs =:= []) of
                                    true -> maps:remove(Sid, Ua);
                                    false -> al_put(Ua, Sid, RestRefs)
                                end,
                                Uc2 = begin
                                    N = al_wrap((qpacktable_unacked_count(Tbl) - 1)),
                                    case (N < 0) of
                                        true -> 0;
                                        false -> N
                                    end
                                end,
                                Kr = qpacktable_known_received(Tbl),
                                Kr2 = case (qpacksecref_ric(Ref) > Kr) of
                                    true -> qpacksecref_ric(Ref);
                                    false -> Kr
                                end,
                                Tbl2 = qpacktable_with_unacked_count(
                                    qpacktable_with_known_received(qpacktable_with_unacked(Tbl, Ua2), Kr2),
                                    Uc2
                                ),
                                dec_stream_loop(Tbl2, Buf, al_cdr(R))
                        end
                    end
                end;
                false -> case ((B band 192) =:= 64) of
                    true -> R_1 = qpack_decode_int(Buf, Off, 6),
                    case (R_1 =:= nil orelse R_1 =:= []) of
                        true -> case al_truthy(int_truncated_p(Buf, Off, 6)) of
                            true -> make_qpackstreamres(Tbl, al_sub(Buf, Off, al_len(Buf)), 0);
                            false -> make_qpackstreamres(Tbl, "", 514)
                        end;
                        false -> case (al_car(R_1) < 0) of
                            true -> make_qpackstreamres(Tbl, "", 514);
                            false -> Sid_1 = al_car(R_1),
                            Ua_1 = qpacktable_unacked(Tbl),
                            Tbl2_1 = case maps:is_key(Sid_1, Ua_1) of
                                true ->
                                    DropN = al_len(maps:get(Sid_1, Ua_1, nil)),
                                    Uc2_1 = al_wrap((qpacktable_unacked_count(Tbl) - DropN)),
                                    qpacktable_with_unacked_count(
                                        qpacktable_with_unacked(Tbl, maps:remove(Sid_1, Ua_1)),
                                        case (Uc2_1 < 0) of
                                            true -> 0;
                                            false -> Uc2_1
                                        end
                                    );
                                false -> Tbl
                            end,
                            dec_stream_loop(Tbl2_1, Buf, al_cdr(R_1))
                        end
                    end;
                    false -> R_2 = qpack_decode_int(Buf, Off, 6),
                    case (R_2 =:= nil orelse R_2 =:= []) of
                        true -> case al_truthy(int_truncated_p(Buf, Off, 6)) of
                            true -> make_qpackstreamres(Tbl, al_sub(Buf, Off, al_len(Buf)), 0);
                            false -> make_qpackstreamres(Tbl, "", 514)
                        end;
                        false -> case ((al_car(R_2) =< 0) orelse
                            (al_car(R_2) > al_wrap((qpacktable_insert_count(Tbl) - qpacktable_known_received(Tbl))))) of
                            true -> make_qpackstreamres(Tbl, "", 514);
                            false -> dec_stream_loop(
                                qpacktable_with_known_received(Tbl, al_wrap((qpacktable_known_received(Tbl) + al_car(R_2)))),
                                Buf,
                                al_cdr(R_2)
                            )
                        end
                    end
                end
            end
    end.

%% Apply incoming bytes from the peer's QPACK decoder stream (0x03); err=514 on protocol violation.
% -spec qpack_apply_decoder_stream(qpacktable(), string()) -> qpackstreamres().
qpack_apply_decoder_stream(Tbl, Buf) ->
    dec_stream_loop(Tbl, Buf, 0).

%% Fast-path static QPACK encoding for common HTTP/3 headers (zero static-table linear scan).
% local
% -spec enc_field_fast(string(), string()) -> string().
enc_field_fast(Name, Value) ->
    case ((Name =:= ":method") andalso (Value =:= "GET")) of
        true -> bytes_byte(209);
        false -> case ((Name =:= ":method") andalso (Value =:= "POST")) of
            true -> bytes_byte(212);
            false -> case ((Name =:= ":scheme") andalso (Value =:= "https")) of
                true -> bytes_byte(215);
                false -> case ((Name =:= ":status") andalso (Value =:= "200")) of
                    true -> bytes_byte(217);
                    false -> case ((Name =:= ":path") andalso (Value =:= "/")) of
                        true -> bytes_byte(193);
                        false -> case (Name =:= ":path") of
                            true -> (bytes_byte(81) ++ qpack_encode_str(0, 7, Value, nil, nil));
                            false -> case ((Name =:= ":authority") andalso (al_len(Value) > 0)) of
                                true -> (bytes_byte(80) ++ qpack_encode_str(0, 7, Value, nil, nil));
                                false -> case (Name =:= "content-length") of
                                    true -> case (Value =:= "0") of
                                        true -> bytes_byte(196);
                                        false -> (bytes_byte(84) ++ qpack_encode_str(0, 7, Value, nil, nil))
                                    end;
                                    false -> case ((Name =:= "x-content-type-options") andalso (Value =:= "nosniff")) of
                                        true -> bytes_byte(253);
                                        false -> case (Name =:= "content-type") of
                                            true -> case (Value =:= "application/json") of
                                                true -> bytes_byte(238);
                                                false -> case (Value =:= "text/html; charset=utf-8") of
                                                    true -> bytes_byte(244);
                                                    false -> case (Value =:= "text/plain") of
                                                        true -> bytes_byte(245);
                                                        false -> case ((Value =:= "application/json; charset=utf-8") orelse (Value =:= "text/plain; charset=utf-8")) of
                                                            true -> (bytes_byte(95) ++ bytes_byte(29) ++ qpack_encode_str(0, 7, Value, nil, nil));
                                                            false -> ""
                                                        end
                                                    end
                                                end
                                            end;
                                            false -> ""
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

%% Encode one field line using only the static table and raw literals.
% local
% -spec enc_field_static(string(), string()) -> string().
enc_field_static(Name, Value) ->
    Fast = enc_field_fast(Name, Value),
    case (al_len(Fast) > 0) of
        true -> Fast;
        false ->
            Exact = qpack_static_find(Name, Value, true),
            case (Exact >= 0) of
                true -> qpack_encode_int(192, 6, Exact);
                false ->
                    Ni = qpack_static_find(Name, "", nil),
                    case (Ni >= 0) of
                        true -> (qpack_encode_int(80, 4, Ni) ++ qpack_encode_str(0, 7, Value, nil, nil));
                        false -> (qpack_encode_str(32, 3, Name, nil, nil) ++ qpack_encode_str(0, 7, Value, nil, nil))
                    end
            end
    end.

%% Encode static-only field lines in order.
% local
% -spec enc_fields_static(list({string(), string()}), list(string())) -> string().
enc_fields_static(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            enc_fields_static(
                al_cdr(Fs),
                al_cons(enc_field_static(al_car(al_car(Fs)), al_cdr(al_car(Fs))), Acc)
            )
    end.

%% Encode a static-only field section (Required Insert Count = 0, Delta Base = 0).
% -spec qpack_encode_field_section_static(list({string(), string()})) -> string().
qpack_encode_field_section_static(Fields) ->
    (bytes_byte(0) ++ bytes_byte(0) ++ enc_fields_static(Fields, nil)).

%% Decode one static-only field line at off (rejecting dynamic refs and Huffman literals), bounded by rem bytes.
% local
% -spec dec_field_static(string(), integer(), integer()) -> {{string(), string()}, integer()} | nil.
dec_field_static(S, Off, Rem) ->
    case (Rem < 0) of
        true -> nil;
        false ->
            B = al_at(S, Off),
            case ((B band 192) =:= 192) of
                true -> R = qpack_decode_int(S, Off, 6),
                case ((R =:= nil orelse R =:= []) orelse (al_car(R) < 0) orelse (al_car(R) >= 99)) of
                    true -> nil;
                    false -> al_cons(al_cons(qpack_static_name(al_car(R)), qpack_static_val(al_car(R))), al_cdr(R))
                end;
                false -> case ((B band 208) =:= 80) of
                    true -> R_1 = qpack_decode_int(S, Off, 4),
                    case ((R_1 =:= nil orelse R_1 =:= []) orelse (al_car(R_1) < 0) orelse (al_car(R_1) >= 99)) of
                        true -> nil;
                        false ->
                            Nm = qpack_static_name(al_car(R_1)),
                            Vbud = al_wrap((Rem - al_len(Nm))),
                            case (Vbud < 0) of
                                true -> nil;
                                false ->
                                    V = qpack_decode_str(S, al_cdr(R_1), 7, nil, nil, Vbud),
                                    case (V =:= nil orelse V =:= []) of
                                        true -> nil;
                                        false -> al_cons(al_cons(Nm, al_car(V)), al_cdr(V))
                                    end
                            end
                    end;
                    false -> case ((B band 224) =:= 32) of
                        true -> Nm_1 = qpack_decode_str(S, Off, 3, nil, nil, Rem),
                        case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                            true -> nil;
                            false ->
                                Vbud_1 = al_wrap((Rem - al_len(al_car(Nm_1)))),
                                case (Vbud_1 < 0) of
                                    true -> nil;
                                    false ->
                                        V_1 = qpack_decode_str(S, al_cdr(Nm_1), 7, nil, nil, Vbud_1),
                                        case (V_1 =:= nil orelse V_1 =:= []) of
                                            true -> nil;
                                            false -> al_cons(al_cons(al_car(Nm_1), al_car(V_1)), al_cdr(V_1))
                                        end
                                end
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Decode static-only field lines enforcing RFC 9114 field section size and line limits before allocating literals.
% local
% -spec dec_fields_static(string(), integer(), integer(), integer(), list({string(), string()})) -> list({string(), string()}) | nil.
dec_fields_static(S, Off, Size, N, Acc) ->
    case (Off >= al_len(S)) of
        true -> lists:reverse(Acc);
        false -> case (N >= max_field_lines()) of
            true -> nil;
            false -> R = dec_field_static(S, Off, al_wrap((al_wrap((max_field_section_size() - Size)) - 32))),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    Sz = al_wrap((Size + al_wrap((32 + al_wrap((al_len(al_car(al_car(R))) + al_len(al_cdr(al_car(R))))))))),
                    case (Sz > max_field_section_size()) of
                        true -> nil;
                        false -> dec_fields_static(S, al_cdr(R), Sz, al_wrap((N + 1)), al_cons(al_car(R), Acc))
                    end
            end
        end
    end.

%% Decode a static-only field section (zero RIC, non-negative base, no dynamic refs or Huffman).
% -spec qpack_decode_field_section_static(string()) -> list({string(), string()}) | nil.
qpack_decode_field_section_static(S) ->
    Ric = qpack_decode_int(S, 0, 8),
    case ((Ric =:= nil orelse Ric =:= []) orelse
        (not (al_car(Ric) =:= 0)) orelse
        (al_cdr(Ric) >= al_len(S)) orelse
        ((al_at(S, al_cdr(Ric)) band 128) =:= 128)) of
        true -> nil;
        false ->
            Base = qpack_decode_int(S, al_cdr(Ric), 7),
            case (Base =:= nil orelse Base =:= []) of
                true -> nil;
                false -> dec_fields_static(S, al_cdr(Base), 0, 0, nil)
            end
    end.

%% Minimum referenced absolute index across a stream's unacknowledged sections.
% local
% -spec refs_min_abs(list(qpacksecref()), integer()) -> integer().
refs_min_abs(Rs, Best) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Best;
        false ->
            M = qpacksecref_min_ref(al_car(Rs)),
            refs_min_abs(
                al_cdr(Rs),
                case (M < Best) of
                    true -> M;
                    false -> Best
                end
            )
    end.

%% Minimum referenced absolute index across all streams in unacked, bounded above by best.
% local
% -spec unacked_min_abs(#{integer() => list(qpacksecref())}, list(integer()), integer()) -> integer().
unacked_min_abs(Ua, Ks, Best) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Best;
        false -> unacked_min_abs(Ua, al_cdr(Ks), refs_min_abs(maps:get(al_car(Ks), Ua, nil), Best))
    end.

%% Exclusive upper bound on absolute indices safe to evict (never evict unacked or >= known-received).
% local
% -spec safe_evict_limit(qpacktable(), integer()) -> integer().
safe_evict_limit(Tbl, CurMinAbs) ->
    Kr = qpacktable_known_received(Tbl),
    U = case (qpacktable_unacked_count(Tbl) =< 0) of
        true -> Kr;
        false -> unacked_min_abs(qpacktable_unacked(Tbl), maps:keys(qpacktable_unacked(Tbl)), Kr)
    end,
    case ((CurMinAbs >= 0) andalso (CurMinAbs < U)) of
        true -> CurMinAbs;
        false -> U
    end.

%% True when evicting only entries strictly below lim suffices to bring table size <= target.
% local
% -spec can_evict_to(#{integer() => qpackentry()}, integer(), integer(), integer(), integer()) -> boolean().
can_evict_to(Entries, Size, Dropped, Lim, Target) ->
    case (Size =< Target) of
        true -> true;
        false -> case ((Dropped >= Lim) orelse (not maps:is_key(Dropped, Entries))) of
            true -> nil;
            false -> Ns = al_wrap((Size - qpackentry_size(maps:get(Dropped, Entries, nil)))),
            can_evict_to(
                Entries,
                case (Ns < 0) of
                    true -> 0;
                    false -> Ns
                end,
                al_wrap((Dropped + 1)),
                Lim,
                Target
            )
        end
    end.

%% True when any unacknowledged section in rs has Required Insert Count > known-received.
% local
% -spec refs_blocking_p(list(qpacksecref()), integer()) -> boolean().
refs_blocking_p(Rs, Kr) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case (qpacksecref_ric(al_car(Rs)) > Kr) of
            true -> true;
            false -> refs_blocking_p(al_cdr(Rs), Kr)
        end
    end.

%% Count streams with at least one potentially blocking unacknowledged section.
% local
% -spec count_blocked_loop(#{integer() => list(qpacksecref())}, list(integer()), integer(), integer()) -> integer().
count_blocked_loop(Ua, Ks, Kr, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            count_blocked_loop(
                Ua,
                al_cdr(Ks),
                Kr,
                case al_truthy(refs_blocking_p(maps:get(al_car(Ks), Ua, nil), Kr)) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Number of currently potentially-blocking streams tracked by encoder table tbl (RFC 9204 Section 2.1.2).
% -spec qpack_table_blocked_count(qpacktable()) -> integer().
qpack_table_blocked_count(Tbl) ->
    case (qpacktable_unacked_count(Tbl) =< 0) of
        true -> 0;
        false ->
            count_blocked_loop(
                qpacktable_unacked(Tbl),
                maps:keys(qpacktable_unacked(Tbl)),
                qpacktable_known_received(Tbl),
                0
            )
    end.

%% True when stream sid is permitted to emit a blocking section (RIC > known-received) under max-blocked.
% local
% -spec can_block_stream(qpacktable(), integer()) -> boolean().
can_block_stream(Tbl, Sid) ->
    Mb = qpacktable_max_blocked(Tbl),
    case (Mb =< 0) of
        true -> nil;
        false -> case ((Sid >= 0) andalso
            maps:is_key(Sid, qpacktable_unacked(Tbl)) andalso
            al_truthy(refs_blocking_p(maps:get(Sid, qpacktable_unacked(Tbl), nil), qpacktable_known_received(Tbl)))) of
            true -> true;
            false -> (qpack_table_blocked_count(Tbl) < Mb)
        end
    end.

%% Encode a literal field line with static name ref when available, else literal name.
% local
% -spec enc_lit_field(integer(), string(), string(), boolean(), acr_huff:hufftable()) -> string().
enc_lit_field(Sni, Name, Value, UseHuff, Ht) ->
    case (Sni >= 0) of
        true -> (qpack_encode_int(80, 4, Sni) ++ qpack_encode_str(0, 7, Value, UseHuff, Ht));
        false -> (qpack_encode_str(32, 3, Name, UseHuff, Ht) ++ qpack_encode_str(0, 7, Value, UseHuff, Ht))
    end.

%% Encode one field line with safe eviction and peer blocked-stream enforcement; tracks (max-abs . min-abs).
%% Returns (tbl . (inst-str . (field-line-str . (max-abs . min-abs)))).
% local
% -spec enc_field_dyn(qpacktable(), integer(), string(), string(), boolean(), boolean(), integer(), integer()) -> {qpacktable(), {string(), {string(), {integer(), integer()}}}}.
enc_field_dyn(Tbl, Base, Name, Value, UseHuff, CanBlock, MaxAbs, MinAbs) ->
    Ht = qpacktable_huff(Tbl),
    Fast = enc_field_fast(Name, Value),
    Mm = al_cons(MaxAbs, MinAbs),
    case (al_len(Fast) > 0) of
        true -> [Tbl | ["" | al_cons(Fast, Mm)]];
        false ->
            Sexact = qpack_static_find(Name, Value, true),
            case (Sexact >= 0) of
                true -> [Tbl | ["" | al_cons(qpack_encode_int(192, 6, Sexact), Mm)]];
                false ->
                    MaxRef = case al_truthy(CanBlock) of
                        true -> al_wrap((qpacktable_insert_count(Tbl) - 1));
                        false -> al_wrap((qpacktable_known_received(Tbl) - 1))
                    end,
                    Dexact = dyn_find_loop(qpacktable_entries(Tbl), MaxRef, qpacktable_dropped_count(Tbl), Name, Value, true),
                    case (Dexact >= 0) of
                        true ->
                            Line = case (Dexact < Base) of
                                true -> qpack_encode_int(128, 6, al_wrap((al_wrap((Base - 1)) - Dexact)));
                                false -> qpack_encode_int(16, 4, al_wrap((Dexact - Base)))
                            end,
                            Nmax = case (Dexact > MaxAbs) of
                                true -> Dexact;
                                false -> MaxAbs
                            end,
                            Nmin = case ((MinAbs < 0) orelse (Dexact < MinAbs)) of
                                true -> Dexact;
                                false -> MinAbs
                            end,
                            [Tbl | ["" | [Line | al_cons(Nmax, Nmin)]]];
                        false ->
                            Esz = qpack_entry_size(Name, Value),
                            Cap = qpacktable_cap(Tbl),
                            Sni = qpack_static_find(Name, "", nil),
                            Lit = enc_lit_field(Sni, Name, Value, UseHuff, Ht),
                            Already = ((not al_truthy(CanBlock)) andalso (qpack_table_find(Tbl, Name, Value, true) >= 0)),
                            EvLim = safe_evict_limit(Tbl, MinAbs),
                            SafeIns = case (not al_truthy(Already)) of
                                true ->
                                    case (Cap > 0) of
                                        true ->
                                            case (Esz =< Cap) of
                                                true ->
                                                    can_evict_to(
                                                        qpacktable_entries(Tbl),
                                                        qpacktable_size(Tbl),
                                                        qpacktable_dropped_count(Tbl),
                                                        EvLim,
                                                        al_wrap((Cap - Esz))
                                                    );
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            case (not al_truthy(SafeIns)) of
                                true -> [Tbl | ["" | al_cons(Lit, Mm)]];
                                false ->
                                    Dni = case (Sni >= 0) of
                                        true -> -1;
                                        false -> qpack_table_find(Tbl, Name, "", nil)
                                    end,
                                    Inst = case (Sni >= 0) of
                                        true -> qpack_enc_insert_name_ref(true, Sni, Value, UseHuff, Ht);
                                        false -> case (Dni >= 0) of
                                            true -> qpack_enc_insert_name_ref(
                                                nil,
                                                al_wrap((al_wrap((qpacktable_insert_count(Tbl) - 1)) - Dni)),
                                                Value,
                                                UseHuff,
                                                Ht
                                            );
                                            false -> qpack_enc_insert_literal(Name, Value, UseHuff, Ht)
                                        end
                                    end,
                                    T2 = qpack_table_insert(Tbl, Name, Value),
                                    case (T2 =:= nil orelse T2 =:= []) of
                                        true -> [Tbl | ["" | al_cons(Lit, Mm)]];
                                        false -> case (not al_truthy(CanBlock)) of
                                            true -> [T2 | [Inst | al_cons(Lit, Mm)]];
                                            false -> Nabs = al_wrap((qpacktable_insert_count(T2) - 1)),
                                            Line_1 = qpack_encode_int(16, 4, al_wrap((Nabs - Base))),
                                            Nmax_1 = case (Nabs > MaxAbs) of
                                                true -> Nabs;
                                                false -> MaxAbs
                                            end,
                                            Nmin_1 = case ((MinAbs < 0) orelse (Nabs < MinAbs)) of
                                                true -> Nabs;
                                                false -> MinAbs
                                            end,
                                            [T2 | [Inst | [Line_1 | al_cons(Nmax_1, Nmin_1)]]]
                                        end
                                    end
                            end
                    end
            end
    end.

%% Fold dynamic field line encoding across fields with fixed Base = initial insert-count.
% local
% -spec enc_fields_dyn_loop(qpacktable(), integer(), integer(), list({string(), string()}), boolean(), boolean(), list(string()), list(string()), integer(), integer()) -> qpackencres().
enc_fields_dyn_loop(Tbl, Sid, Base, Fs, UseHuff, CanBlock, Insts, Lines, MaxAbs, MinAbs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true ->
            Ric = case (MaxAbs < 0) of
                true -> 0;
                false -> al_wrap((MaxAbs + 1))
            end,
            Eric = qpack_encode_ric(qpacktable_peer_max_cap(Tbl), Ric),
            Prefix = case (Ric =:= 0) of
                true -> (bytes_byte(0) ++ bytes_byte(0));
                false -> case (Base >= Ric) of
                    true -> (qpack_encode_int(0, 8, Eric) ++ qpack_encode_int(0, 7, al_wrap((Base - Ric))));
                    false -> (qpack_encode_int(0, 8, Eric) ++ qpack_encode_int(128, 7, al_wrap((al_wrap((Ric - Base)) - 1))))
                end
            end,
            Tbl2 = case (Ric =< 0) of
                true -> Tbl;
                false ->
                    Ua = qpacktable_unacked(Tbl),
                    Prev = case maps:is_key(Sid, Ua) of
                        true -> maps:get(Sid, Ua, nil);
                        false -> nil
                    end,
                    qpacktable_with_unacked_count(
                        qpacktable_with_unacked(Tbl, al_put(Ua, Sid, (Prev ++ [make_qpacksecref(Ric, MinAbs)]))),
                        al_wrap((qpacktable_unacked_count(Tbl) + 1))
                    )
            end,
            make_qpackencres(
                Tbl2,
                bytes_concat(lists:reverse(Insts)),
                (Prefix ++ bytes_concat(lists:reverse(Lines))),
                Ric
            );
        false ->
            F = al_car(Fs),
            R = enc_field_dyn(Tbl, Base, al_car(F), al_cdr(F), UseHuff, CanBlock, MaxAbs, MinAbs),
            T2 = al_car(R),
            Inst = al_car(al_cdr(R)),
            Line = al_car(al_cdr(al_cdr(R))),
            Mm = al_cdr(al_cdr(al_cdr(R))),
            enc_fields_dyn_loop(
                T2,
                Sid,
                Base,
                al_cdr(Fs),
                UseHuff,
                CanBlock,
                case (al_len(Inst) > 0) of
                    true -> al_cons(Inst, Insts);
                    false -> Insts
                end,
                al_cons(Line, Lines),
                al_car(Mm),
                al_cdr(Mm)
            )
    end.

%% Encode a field section for stream sid using QPACK dynamic table tbl (static-only when cap == 0
%% or when tracked unacknowledged sections reach max-unacked-sections).
% -spec qpack_encode_section_stream(qpacktable(), integer(), list({string(), string()}), boolean()) -> qpackencres().
qpack_encode_section_stream(Tbl, Sid, Fields, UseHuff) ->
    case ((qpacktable_cap(Tbl) =< 0) orelse (qpacktable_unacked_count(Tbl) >= max_unacked_sections())) of
        true -> make_qpackencres(Tbl, "", qpack_encode_field_section_static(Fields), 0);
        false ->
            enc_fields_dyn_loop(
                Tbl,
                Sid,
                qpacktable_insert_count(Tbl),
                Fields,
                UseHuff,
                can_block_stream(Tbl, Sid),
                nil,
                nil,
                -1,
                -1
            )
    end.

%% Encode a field section using QPACK dynamic table tbl without an explicit stream id (sid = -1).
% -spec qpack_encode_section_dyn(qpacktable(), list({string(), string()}), boolean()) -> qpackencres().
qpack_encode_section_dyn(Tbl, Fields, UseHuff) ->
    qpack_encode_section_stream(Tbl, -1, Fields, UseHuff).

%% Look up a dynamic entry at abs-idx, verifying it is strictly below ric and not evicted.
% local
% -spec dyn_checked(qpacktable(), integer(), integer()) -> qpackentry() | nil.
dyn_checked(Tbl, Abs, Ric) ->
    case ((Abs < 0) orelse (Abs >= Ric)) of
        true -> nil;
        false -> qpack_table_get_abs(Tbl, Abs)
    end.

%% Decode one dynamic-capable RFC 9204 Section 4.5 field line at off, validating indices and enforcing rem budget first.
% local
% -spec dec_field_dyn(qpacktable(), integer(), integer(), string(), integer(), integer()) -> {{string(), string()}, integer()} | nil.
dec_field_dyn(Tbl, Base, Ric, S, Off, Rem) ->
    case (Rem < 0) of
        true -> nil;
        false ->
            B = al_at(S, Off),
            Ht = qpacktable_huff(Tbl),
            case ((B band 128) =:= 128) of
                true -> IsSt = ((B band 64) =:= 64),
                R = qpack_decode_int(S, Off, 6),
                case (R =:= nil orelse R =:= []) of
                    true -> nil;
                    false -> case al_truthy(IsSt) of
                        true -> case ((al_car(R) < 0) orelse (al_car(R) >= 99)) of
                            true -> nil;
                            false -> al_cons(al_cons(qpack_static_name(al_car(R)), qpack_static_val(al_car(R))), al_cdr(R))
                        end;
                        false -> E = dyn_checked(Tbl, al_wrap((al_wrap((Base - 1)) - al_car(R))), Ric),
                        case (E =:= nil orelse E =:= []) of
                            true -> nil;
                            false -> al_cons(al_cons(qpackentry_name(E), qpackentry_value(E)), al_cdr(R))
                        end
                    end
                end;
                false -> case ((B band 240) =:= 16) of
                    true -> R_1 = qpack_decode_int(S, Off, 4),
                    case (R_1 =:= nil orelse R_1 =:= []) of
                        true -> nil;
                        false ->
                            E_1 = dyn_checked(Tbl, al_wrap((Base + al_car(R_1))), Ric),
                            case (E_1 =:= nil orelse E_1 =:= []) of
                                true -> nil;
                                false -> al_cons(al_cons(qpackentry_name(E_1), qpackentry_value(E_1)), al_cdr(R_1))
                            end
                    end;
                    false -> case ((B band 192) =:= 64) of
                        true -> IsSt_1 = ((B band 16) =:= 16),
                        R_2 = qpack_decode_int(S, Off, 4),
                        case (R_2 =:= nil orelse R_2 =:= []) of
                            true -> nil;
                            false ->
                                Nm = case al_truthy(IsSt_1) of
                                    true ->
                                        case ((al_car(R_2) < 0) orelse (al_car(R_2) >= 99)) of
                                            true -> nil;
                                            false -> qpack_static_name(al_car(R_2))
                                        end;
                                    false ->
                                        E_2 = dyn_checked(Tbl, al_wrap((al_wrap((Base - 1)) - al_car(R_2))), Ric),
                                        case (E_2 =:= nil orelse E_2 =:= []) of
                                            true -> nil;
                                            false -> qpackentry_name(E_2)
                                        end
                                end,
                                case (Nm =:= nil orelse Nm =:= []) of
                                    true -> nil;
                                    false ->
                                        Vbud = al_wrap((Rem - al_len(Nm))),
                                        case (Vbud < 0) of
                                            true -> nil;
                                            false ->
                                                V = qpack_decode_str(S, al_cdr(R_2), 7, true, Ht, Vbud),
                                                case (V =:= nil orelse V =:= []) of
                                                    true -> nil;
                                                    false -> al_cons(al_cons(Nm, al_car(V)), al_cdr(V))
                                                end
                                        end
                                end
                        end;
                        false -> case ((B band 224) =:= 32) of
                            true -> Nm_1 = qpack_decode_str(S, Off, 3, true, Ht, Rem),
                            case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                                true -> nil;
                                false ->
                                    Vbud_1 = al_wrap((Rem - al_len(al_car(Nm_1)))),
                                    case (Vbud_1 < 0) of
                                        true -> nil;
                                        false ->
                                            V_1 = qpack_decode_str(S, al_cdr(Nm_1), 7, true, Ht, Vbud_1),
                                            case (V_1 =:= nil orelse V_1 =:= []) of
                                                true -> nil;
                                                false -> al_cons(al_cons(al_car(Nm_1), al_car(V_1)), al_cdr(V_1))
                                            end
                                    end
                            end;
                            false -> case ((B band 240) =:= 0) of
                                true -> R_3 = qpack_decode_int(S, Off, 3),
                                case (R_3 =:= nil orelse R_3 =:= []) of
                                    true -> nil;
                                    false ->
                                        E_3 = dyn_checked(Tbl, al_wrap((Base + al_car(R_3))), Ric),
                                        case (E_3 =:= nil orelse E_3 =:= []) of
                                            true -> nil;
                                            false ->
                                                Vbud_2 = al_wrap((Rem - al_len(qpackentry_name(E_3)))),
                                                case (Vbud_2 < 0) of
                                                    true -> nil;
                                                    false ->
                                                        V_2 = qpack_decode_str(S, al_cdr(R_3), 7, true, Ht, Vbud_2),
                                                        case (V_2 =:= nil orelse V_2 =:= []) of
                                                            true -> nil;
                                                            false -> al_cons(al_cons(qpackentry_name(E_3), al_car(V_2)), al_cdr(V_2))
                                                        end
                                                end
                                        end
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Decode dynamic field lines until end of section, enforcing size and line-count limits before decoding literals.
% local
% -spec dec_fields_dyn_loop(qpacktable(), integer(), integer(), string(), integer(), integer(), integer(), list({string(), string()})) -> qpackdecres().
dec_fields_dyn_loop(Tbl, Base, Ric, S, Off, Size, N, Acc) ->
    case (Off >= al_len(S)) of
        true -> make_qpackdecres(0, lists:reverse(Acc), Ric, 0);
        false -> case (N >= max_field_lines()) of
            true -> make_qpackdecres(2, nil, 0, 512);
            false -> R = dec_field_dyn(Tbl, Base, Ric, S, Off, al_wrap((al_wrap((max_field_section_size() - Size)) - 32))),
            case (R =:= nil orelse R =:= []) of
                true -> make_qpackdecres(2, nil, 0, 512);
                false ->
                    Sz = al_wrap((Size + al_wrap((32 + al_wrap((al_len(al_car(al_car(R))) + al_len(al_cdr(al_car(R))))))))),
                    case (Sz > max_field_section_size()) of
                        true -> make_qpackdecres(2, nil, 0, 512);
                        false -> dec_fields_dyn_loop(Tbl, Base, Ric, S, al_cdr(R), Sz, al_wrap((N + 1)), al_cons(al_car(R), Acc))
                    end
            end
        end
    end.

%% Decode a QPACK field section against dynamic table tbl: returns status 0 (ok), 1 (blocked on ric),
%% or 2 (QPACK_DECOMPRESSION_FAILED = 512).
% -spec qpack_decode_section_dyn(qpacktable(), string()) -> qpackdecres().
qpack_decode_section_dyn(Tbl, S) ->
    Eric = qpack_decode_int(S, 0, 8),
    case ((Eric =:= nil orelse Eric =:= []) orelse (al_cdr(Eric) >= al_len(S))) of
        true -> make_qpackdecres(2, nil, 0, 512);
        false ->
            Ric = qpack_decode_ric(qpacktable_max_cap(Tbl), qpacktable_insert_count(Tbl), al_car(Eric)),
            case (Ric < 0) of
                true -> make_qpackdecres(2, nil, 0, 512);
                false -> case (Ric > qpacktable_insert_count(Tbl)) of
                    true -> make_qpackdecres(1, nil, Ric, 0);
                    false -> Sb = al_at(S, al_cdr(Eric)),
                    Neg = ((Sb band 128) =:= 128),
                    Db = qpack_decode_int(S, al_cdr(Eric), 7),
                    case (Db =:= nil orelse Db =:= []) of
                        true -> make_qpackdecres(2, nil, 0, 512);
                        false ->
                            Base = case al_truthy(Neg) of
                                true -> al_wrap((al_wrap((Ric - al_car(Db))) - 1));
                                false -> al_wrap((Ric + al_car(Db)))
                            end,
                            case (Base < 0) of
                                true -> make_qpackdecres(2, nil, 0, 512);
                                false -> dec_fields_dyn_loop(Tbl, Base, Ric, S, al_cdr(Db), 0, 0, nil)
                            end
                    end
                end
            end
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

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

