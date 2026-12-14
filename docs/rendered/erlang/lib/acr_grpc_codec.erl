% [Alien pure view (erlang) | 82 fns, 3 structs | 0 effectful]
-module(acr_grpc_codec).
-export([imin/2, ms_until/2, u32_be/1, u16_be/1, rd_u16/2, rd_u32/2, starts_with/2, ends_with/2, grpc_pct_encode/1, grpc_pct_decode/1, grpc_base64_encode/1, grpc_base64_decode/1, parse_digits/4, grpc_parse_timeout/1, grpc_format_timeout/1, grpc_http_status_to_code/1, md_to_wire/3, grpc_binary_metadata_values/2, md_decode/1, pairs_to_map/2, grpc_content_type_p/1, gs_flood_new/0, gs_flood_ctl/1, gs_flood_open/1, gs_flood_reset/1, gs_hdr_clen/1, make_gsreqhdrs_err/3, gs_parse_hdrs/5, gs_req_hdrs/1, gs_hpack_decode/7, strip_headers/2, strip_data/2, chunks_len/2, header_frames/7, status_pairs/3, resp_pairs/0, call_headers/2, parse_status/1, grpc_path_ok/1, grpc_settings_has_iws_p/3, grpc_parse_settings/6]).

%% Validated request header block: err is "" when well-formed.
-record(gsreqhdrs, {err, pseudo, headers}).

%% Per-connection HTTP/2 control-frame and rapid-reset flood counters (CVE-2019-9512/9515, CVE-2023-44487).
-record(gsflood, {ctl_frames, opened, resets}).

%% Summary of one validated RFC 9113 SETTINGS frame applied in O(K + M) instead of O(K * M).
-record(grpcsettings, {err, has_ht, ht, min_ht, iw, mf, ms}).

% module acr_grpc_codec

%% Smaller of two integers.
% -spec imin(integer(), integer()) -> integer().
imin(A, B) ->
    case (A < B) of
        true -> A;
        false -> B
    end.

%% Convert a monotonic deadline to a receive timeout without expiring early or wrapping 61-bit fixnums.
% -spec ms_until(integer(), integer()) -> integer().
ms_until(Deadline, Now) ->
    case (Deadline =< Now) of
        true -> 0;
        false -> case ((Deadline >= 0) andalso (Now < 0)) of
            true -> D1 = al_wrap(al_div(Deadline, 1000000)),
            R1 = al_mod(Deadline, 1000000),
            A2 = al_wrap((-1 - Now)),
            Q2 = al_wrap(al_div(A2, 1000000)),
            R2 = al_wrap((al_mod(A2, 1000000) + 1)),
            Rs = al_wrap((R1 + R2)),
            al_wrap((al_wrap((D1 + Q2)) + case (Rs =:= 0) of
    true -> 0;
    false -> case (Rs =< 1000000) of
        true -> 1;
        false -> 2
    end
end));
            false -> Diff = al_wrap((Deadline - Now)),
            Q = al_wrap(al_div(Diff, 1000000)),
            case (al_mod(Diff, 1000000) =:= 0) of
                true -> Q;
                false -> al_wrap((Q + 1))
            end
        end
    end.

%% Encode v as 4 big-endian bytes.
% -spec u32_be(integer()) -> string().
u32_be(V) ->
    (bytes_byte(((V bsr 24) band 255)) ++ bytes_byte(((V bsr 16) band 255)) ++ bytes_byte(((V bsr 8) band 255)) ++ bytes_byte((V band 255))).

%% Encode v as 2 big-endian bytes.
% -spec u16_be(integer()) -> string().
u16_be(V) ->
    (bytes_byte(((V bsr 8) band 255)) ++ bytes_byte((V band 255))).

%% Read a big-endian 16-bit integer at off.
% -spec rd_u16(string(), integer()) -> integer().
rd_u16(S, Off) ->
    (al_wrap((al_at(S, Off) bsl 8)) bor al_at(S, al_wrap((Off + 1)))).

%% Read a big-endian 32-bit integer at off.
% -spec rd_u32(string(), integer()) -> integer().
rd_u32(S, Off) ->
    (al_wrap((al_at(S, Off) bsl 24)) bor (al_wrap((al_at(S, al_wrap((Off + 1))) bsl 16)) bor (al_wrap((al_at(S, al_wrap((Off + 2))) bsl 8)) bor al_at(S, al_wrap((Off + 3)))))).

%% True when s begins with prefix.
% -spec starts_with(string(), string()) -> boolean().
starts_with(S, Prefix) ->
    ((al_len(S) >= al_len(Prefix)) andalso (al_sub(S, 0, al_len(Prefix)) =:= Prefix)).

%% True when s ends with suffix.
% -spec ends_with(string(), string()) -> boolean().
ends_with(S, Suffix) ->
    N = al_len(S),
    K = al_len(Suffix),
    ((N >= K) andalso (al_sub(S, al_wrap((N - K)), N) =:= Suffix)).

%% Upper-case hexadecimal digit for a nibble.
% local
% -spec hex_char(integer()) -> string().
hex_char(N) ->
    al_sub("0123456789ABCDEF", N, al_wrap((N + 1))).

%% Value of an ASCII hexadecimal digit, or -1.
% local
% -spec hex_val(integer()) -> integer().
hex_val(C) ->
    case ((C >= 48) andalso (C =< 57)) of
        true -> al_wrap((C - 48));
        false -> case ((C >= 65) andalso (C =< 70)) of
            true -> al_wrap((C - 55));
            false -> case ((C >= 97) andalso (C =< 102)) of
                true -> al_wrap((C - 87));
                false -> -1
            end
        end
    end.

%% Percent-encode bytes outside printable ASCII and '%' (gRPC grpc-message encoding), plus a leading
%% or trailing space, which RFC 9113 Section 8.2.1 forbids at the edges of a field value.
% local
% -spec pct_enc_loop(string(), integer(), integer(), list(string())) -> string().
pct_enc_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            C = al_at(S, I),
            pct_enc_loop(
                S,
                al_wrap((I + 1)),
                N,
                al_cons(case ((C < 32) orelse
                    (C > 126) orelse
                    (C =:= 37) orelse
                    ((C =:= 32) andalso ((I =:= 0) orelse (I =:= al_wrap((N - 1)))))) of
                    true -> ("%" ++ hex_char((C bsr 4)) ++ hex_char((C band 15)));
                    false -> al_sub(S, I, al_wrap((I + 1)))
                end, Acc)
            )
    end.

%% Percent-encode a status message for the grpc-message header.
% -spec grpc_pct_encode(string()) -> string().
grpc_pct_encode(S) ->
    pct_enc_loop(S, 0, al_len(S), nil).

%% Decode %XX escapes; malformed escapes are kept verbatim as the gRPC spec requires.
% local
% -spec pct_dec_loop(string(), integer(), integer(), list(string())) -> string().
pct_dec_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            C = al_at(S, I),
            case ((C =:= 37) andalso
                (al_wrap((I + 2)) < N) andalso
                (hex_val(al_at(S, al_wrap((I + 1)))) >= 0) andalso
                (hex_val(al_at(S, al_wrap((I + 2)))) >= 0)) of
                true ->
                    pct_dec_loop(
                        S,
                        al_wrap((I + 3)),
                        N,
                        al_cons(bytes_byte((al_wrap((hex_val(al_at(S, al_wrap((I + 1)))) bsl 4)) bor hex_val(al_at(S, al_wrap((I + 2)))))), Acc)
                    );
                false -> pct_dec_loop(S, al_wrap((I + 1)), N, al_cons(al_sub(S, I, al_wrap((I + 1))), Acc))
            end
    end.

%% Decode a percent-encoded grpc-message value.
% -spec grpc_pct_decode(string()) -> string().
grpc_pct_decode(S) ->
    pct_dec_loop(S, 0, al_len(S), nil).

%% The standard Base64 alphabet.
% local
% -spec b64_alpha() -> string().
b64_alpha() ->
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/".

%% One Base64 output character for a 6-bit value.
% local
% -spec b64_char(integer()) -> string().
b64_char(V) ->
    al_sub(b64_alpha(), V, al_wrap((V + 1))).

%% Padded Base64 encoding, three input bytes per step.
% local
% -spec b64_enc_loop(string(), integer(), integer(), list(string())) -> string().
b64_enc_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            R = al_wrap((N - I)),
            B0 = al_at(S, I),
            B1 = case (R > 1) of
                true -> al_at(S, al_wrap((I + 1)));
                false -> 0
            end,
            B2 = case (R > 2) of
                true -> al_at(S, al_wrap((I + 2)));
                false -> 0
            end,
            Chunk = (b64_char((B0 bsr 2)) ++ b64_char((al_wrap(((B0 band 3) bsl 4)) bor (B1 bsr 4))) ++ case (R > 1) of
    true -> b64_char((al_wrap(((B1 band 15) bsl 2)) bor (B2 bsr 6)));
    false -> "="
end ++ case (R > 2) of
    true -> b64_char((B2 band 63));
    false -> "="
end),
            b64_enc_loop(S, al_wrap((I + 3)), N, al_cons(Chunk, Acc))
    end.

%% Base64-encode binary metadata ("-bin" header values).
% -spec grpc_base64_encode(string()) -> string().
grpc_base64_encode(S) ->
    b64_enc_loop(S, 0, al_len(S), nil).

%% Value of a standard RFC 4648 Base64 character, or -1.
% local
% -spec b64_val(integer()) -> integer().
b64_val(C) ->
    case ((C >= 65) andalso (C =< 90)) of
        true -> al_wrap((C - 65));
        false -> case ((C >= 97) andalso (C =< 122)) of
            true -> al_wrap((C - 71));
            false -> case ((C >= 48) andalso (C =< 57)) of
                true -> al_wrap((C + 4));
                false -> case (C =:= 43) of
                    true -> 62;
                    false -> case (C =:= 47) of
                        true -> 63;
                        false -> -1
                    end
                end
            end
        end
    end.

%% Decode Base64 sextets from i, accumulating bits; nil on any invalid character.
% local
% -spec b64_dec_loop(string(), integer(), integer(), integer(), integer(), list(string())) -> string() | nil.
b64_dec_loop(S, I, N, Bits, Nbits, Acc) ->
    case (I >= N) of
        true ->
            case ((Nbits >= 6) orelse (not ((Bits band al_wrap((al_wrap((1 bsl (Nbits band 63))) - 1))) =:= 0))) of
                true -> nil;
                false -> bytes_concat(lists:reverse(Acc))
            end;
        false ->
            V = b64_val(al_at(S, I)),
            case (V < 0) of
                true -> nil;
                false ->
                    B = ((al_wrap((Bits bsl 6)) bor V) band 4095),
                    Nb = al_wrap((Nbits + 6)),
                    case (Nb >= 8) of
                        true ->
                            b64_dec_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                B,
                                al_wrap((Nb - 8)),
                                al_cons(bytes_byte(((B bsr (al_wrap((Nb - 8)) band 63)) band 255)), Acc)
                            );
                        false -> b64_dec_loop(S, al_wrap((I + 1)), N, B, Nb, Acc)
                    end
            end
    end.

%% Strip trailing '=' padding (at most two) before decoding.
% local
% -spec b64_unpadded_len(string(), integer(), integer()) -> integer().
b64_unpadded_len(S, N, K) ->
    case ((N > 0) andalso (K < 2) andalso (al_at(S, al_wrap((N - 1))) =:= 61)) of
        true -> b64_unpadded_len(S, al_wrap((N - 1)), al_wrap((K + 1)));
        false -> N
    end.

%% Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed.
% -spec grpc_base64_decode(string()) -> string() | nil.
grpc_base64_decode(S) ->
    N = b64_unpadded_len(S, al_len(S), 0),
    R = al_mod(N, 4),
    Pad = al_wrap((al_len(S) - N)),
    case ((R =:= 1) orelse ((Pad > 0) andalso ((R < 2) orelse (not (Pad =:= al_wrap((4 - R))))))) of
        true -> nil;
        false -> b64_dec_loop(S, 0, N, 0, 0, nil)
    end.

%% Parse decimal digits s[i..n) into a 61-bit fixnum; -1 on any non-digit or overflow.
% -spec parse_digits(string(), integer(), integer(), integer()) -> integer().
parse_digits(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true ->
                    D = al_wrap((C - 48)),
                    case ((Acc > 115292150460684697) orelse ((Acc =:= 115292150460684697) andalso (D > 5))) of
                        true -> -1;
                        false -> parse_digits(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + D)))
                    end;
                false -> -1
            end
    end.

%% Ceiling division for non-negative operands.
% local
% -spec ceil_div(integer(), integer()) -> integer().
ceil_div(A, B) ->
    al_wrap(al_div(al_wrap((A + al_wrap((B - 1)))), B)).

%% Parse a grpc-timeout value (1..8 ASCII digits plus unit H, M, S, m, u or n) into milliseconds,
%% rounding sub-millisecond units up; -1 when malformed.
% -spec grpc_parse_timeout(string()) -> integer().
grpc_parse_timeout(S) ->
    N = al_len(S),
    case ((N < 2) orelse (N > 9)) of
        true -> -1;
        false ->
            V = parse_digits(S, 0, al_wrap((N - 1)), 0),
            Unit = al_at(S, al_wrap((N - 1))),
            case (V < 0) of
                true -> -1;
                false -> case (Unit =:= 72) of
                    true -> al_wrap((V * 3600000));
                    false -> case (Unit =:= 77) of
                        true -> al_wrap((V * 60000));
                        false -> case (Unit =:= 83) of
                            true -> al_wrap((V * 1000));
                            false -> case (Unit =:= 109) of
                                true -> V;
                                false -> case (Unit =:= 117) of
                                    true -> ceil_div(V, 1000);
                                    false -> case (Unit =:= 110) of
                                        true -> ceil_div(V, 1000000);
                                        false -> -1
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large); a non-positive
%% one is "0m" and seconds round up without overflowing, so the value is always 1..8 digits plus a unit.
% -spec grpc_format_timeout(integer()) -> string().
grpc_format_timeout(Ms) ->
    case (Ms =< 0) of
        true -> "0m";
        false -> case (Ms =< 99999999) of
            true -> (al_str(Ms) ++ "m");
            false -> (al_str(imin(
    al_wrap((al_wrap(al_div(Ms, 1000)) + case (al_mod(Ms, 1000) =:= 0) of
        true -> 0;
        false -> 1
    end)),
    99999999
)) ++ "S")
        end
    end.

%% Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping).
% -spec grpc_http_status_to_code(integer()) -> integer().
grpc_http_status_to_code(Status) ->
    case (Status =:= 400) of
        true -> 13;
        false -> case (Status =:= 401) of
            true -> 16;
            false -> case (Status =:= 403) of
                true -> 7;
                false -> case (Status =:= 404) of
                    true -> 12;
                    false -> case ((Status =:= 429) orelse (Status =:= 502) orelse (Status =:= 503) orelse (Status =:= 504)) of
                        true -> 14;
                        false -> 2
                    end
                end
            end
        end
    end.

%% True for a valid lowercase metadata name byte: a-z, 0-9, '-', '_', '.'.
% local
% -spec md_name_byte_ok(integer()) -> boolean().
md_name_byte_ok(C) ->
    (((C >= 97) andalso (C =< 122)) orelse
        ((C >= 48) andalso (C =< 57)) orelse
        (C =:= 45) orelse
        (C =:= 95) orelse
        (C =:= 46)).

%% Check every byte of a metadata name from i.
% local
% -spec md_name_loop(string(), integer(), integer()) -> boolean().
md_name_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(md_name_byte_ok(al_at(S, I))) of
            true -> md_name_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% True for a non-empty, lowercase gRPC metadata name.
% local
% -spec md_name_ok(string()) -> boolean().
md_name_ok(S) ->
    case (al_len(S) > 0) of true -> md_name_loop(S, 0, al_len(S)); false -> nil end.

%% Check every byte of an ASCII metadata value from i (printable ASCII and space only).
% local
% -spec md_value_loop(string(), integer(), integer()) -> boolean().
md_value_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case ((al_at(S, I) >= 32) andalso (al_at(S, I) =< 126)) of
            true -> md_value_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% True for a printable-ASCII metadata value.
% local
% -spec md_value_ok(string()) -> boolean().
md_value_ok(S) ->
    md_value_loop(S, 0, al_len(S)).

%% Names an application may never set as custom metadata (transport and gRPC-reserved headers).
% local
% -spec md_reserved(string()) -> boolean().
md_reserved(K) ->
    case starts_with(K, "grpc-") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((K =:= "content-type") orelse
                (K =:= "te") orelse
                (K =:= "user-agent") orelse
                (K =:= "host") orelse
                (K =:= "connection") orelse
                (K =:= "keep-alive") orelse
                (K =:= "proxy-connection") orelse
                (K =:= "transfer-encoding") orelse
                (K =:= "upgrade") orelse
                (K =:= "content-length"))
    end.

%% Encode custom metadata into wire header pairs: names are lowercased, reserved or invalid names
%% are dropped, "-bin" values are Base64-encoded, and other values have surrounding SP/HTAB trimmed
%% (RFC 9113 Section 8.2.1 forbids them on the wire) and must be printable ASCII.
% -spec md_to_wire(#{string() => string()}, list(string()), list({string(), string()})) -> list({string(), string()}).
md_to_wire(Md, Keys, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K0 = al_car(Keys),
            K = string:lowercase(K0),
            V0 = maps:get(K0, Md, nil),
            Start = md_left(V0, 0, al_len(V0)),
            V = case al_truthy(ends_with(K, "-bin")) of
                true -> V0;
                false -> al_sub(V0, Start, md_right(V0, Start, al_len(V0)))
            end,
            case ((not al_truthy(md_name_ok(K))) orelse al_truthy(md_reserved(K))) of
                true -> md_to_wire(Md, al_cdr(Keys), Acc);
                false -> case al_truthy(ends_with(K, "-bin")) of
                    true -> md_to_wire(Md, al_cdr(Keys), al_cons(al_cons(K, grpc_base64_encode(V)), Acc));
                    false -> case al_truthy(md_value_ok(V)) of
                        true -> md_to_wire(Md, al_cdr(Keys), al_cons(al_cons(K, V), Acc));
                        false -> md_to_wire(Md, al_cdr(Keys), Acc)
                    end
                end
            end
    end.

%% Trim HTTP optional whitespace from the left of one metadata value.
% local
% -spec md_left(string(), integer(), integer()) -> integer().
md_left(S, I, End) ->
    case ((I < End) andalso ((al_at(S, I) =:= 32) orelse (al_at(S, I) =:= 9))) of
        true -> md_left(S, al_wrap((I + 1)), End);
        false -> I
    end.

%% Trim HTTP optional whitespace from the right of one metadata value.
% local
% -spec md_right(string(), integer(), integer()) -> integer().
md_right(S, Start, End) ->
    case ((Start < End) andalso
        ((al_at(S, al_wrap((End - 1))) =:= 32) orelse (al_at(S, al_wrap((End - 1))) =:= 9))) of
        true -> md_right(S, Start, al_wrap((End - 1)));
        false -> End
    end.

%% Decode each comma-separated binary metadata occurrence; nil if any occurrence is malformed.
% local
% -spec md_bin_decode(string(), integer(), list(string())) -> list(string()).
md_bin_decode(S, I, Acc) ->
    Comma = bytes_find_byte(S, I, 44),
    End = case (Comma < 0) of
        true -> al_len(S);
        false -> Comma
    end,
    Start = md_left(S, I, End),
    V = grpc_base64_decode(al_sub(S, Start, md_right(S, Start, End))),
    case (V =:= nil orelse V =:= []) of
        true -> nil;
        false -> case (Comma < 0) of
            true -> lists:reverse(al_cons(V, Acc));
            false -> md_bin_decode(S, al_wrap((Comma + 1)), al_cons(V, Acc))
        end
    end.

%% Use a key that cannot occur on the wire to retain repeated binary values alongside the first.
% local
% -spec md_bin_key(string()) -> string().
md_bin_key(K) ->
    (":grpc-bin:" ++ K).

%% Read all decoded occurrences of a binary metadata key, in wire order.
%% The ordinary metadata lookup still returns the first occurrence for compatibility.
% -spec grpc_binary_metadata_values(#{string() => string()}, string()) -> list(string()).
grpc_binary_metadata_values(Md, K) ->
    Multi = md_bin_key(K),
    case maps:is_key(Multi, Md) of
        true -> md_bin_decode(maps:get(Multi, Md, nil), 0, nil);
        false -> case (al_truthy(ends_with(K, "-bin")) andalso maps:is_key(K, Md)) of
            true -> [maps:get(K, Md, nil)];
            false -> nil
        end
    end.

%% Decode binary metadata, retaining repeated occurrences and dropping malformed values.
% local
% -spec md_from_wire(#{string() => string()}, list(string()), #{string() => string()}) -> #{string() => string()}.
md_from_wire(Hdrs, Keys, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            V = maps:get(K, Hdrs, nil),
            case al_truthy(ends_with(K, "-bin")) of
                true ->
                    Ds = md_bin_decode(V, 0, nil),
                    md_from_wire(
                        Hdrs,
                        al_cdr(Keys),
                        case (Ds =:= nil orelse Ds =:= []) of
                            true -> Acc;
                            false -> case al_null(al_cdr(Ds)) of
                                true -> al_put(Acc, K, al_car(Ds));
                                false -> al_put(al_put(Acc, K, al_car(Ds)), md_bin_key(K), V)
                            end
                        end
                    );
                false -> md_from_wire(Hdrs, al_cdr(Keys), al_put(Acc, K, V))
            end
    end.

%% Decode all "-bin" values of a header map.
% -spec md_decode(#{string() => string()}) -> #{string() => string()}.
md_decode(Hdrs) ->
    md_from_wire(Hdrs, maps:keys(Hdrs), #{}).

%% Convert a list of header pairs into a map (later duplicates overwrite earlier ones).
% -spec pairs_to_map(list({string(), string()}), #{string() => string()}) -> #{string() => string()}.
pairs_to_map(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> pairs_to_map(al_cdr(Ps), al_put(Acc, al_car(al_car(Ps)), al_cdr(al_car(Ps))))
    end.

%% True when a content-type names the gRPC protocol ("application/grpc", "+proto", ";params").
% -spec grpc_content_type_p(string()) -> boolean().
grpc_content_type_p(Ct) ->
    C = string:lowercase(Ct),
    case (C =:= "application/grpc") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case starts_with(C, "application/grpc+") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    starts_with(C, "application/grpc;")
            end
    end.

make_gsreqhdrs(Err, Pseudo, Headers) -> #gsreqhdrs{err = Err, pseudo = Pseudo, headers = Headers}.
gsreqhdrs_p(X) -> is_record(X, gsreqhdrs).
gsreqhdrs_err(#gsreqhdrs{err = Val}) -> Val.
gsreqhdrs_with_err(Rec, Val) -> Rec#gsreqhdrs{err = Val}.
gsreqhdrs_pseudo(#gsreqhdrs{pseudo = Val}) -> Val.
gsreqhdrs_with_pseudo(Rec, Val) -> Rec#gsreqhdrs{pseudo = Val}.
gsreqhdrs_headers(#gsreqhdrs{headers = Val}) -> Val.
gsreqhdrs_with_headers(Rec, Val) -> Rec#gsreqhdrs{headers = Val}.

make_gsflood(CtlFrames, Opened, Resets) -> #gsflood{ctl_frames = CtlFrames, opened = Opened, resets = Resets}.
gsflood_p(X) -> is_record(X, gsflood).
gsflood_ctl_frames(#gsflood{ctl_frames = Val}) -> Val.
gsflood_with_ctl_frames(Rec, Val) -> Rec#gsflood{ctl_frames = Val}.
gsflood_opened(#gsflood{opened = Val}) -> Val.
gsflood_with_opened(Rec, Val) -> Rec#gsflood{opened = Val}.
gsflood_resets(#gsflood{resets = Val}) -> Val.
gsflood_with_resets(Rec, Val) -> Rec#gsflood{resets = Val}.

%% Construct zeroed flood counters for a fresh gRPC HTTP/2 connection.
% -spec gs_flood_new() -> gsflood().
gs_flood_new() ->
    make_gsflood(0, 0, 0).

%% Count one non-ACK PING or SETTINGS control frame; returns nil once the 1024-frame flood cap is exceeded.
% -spec gs_flood_ctl(gsflood()) -> gsflood() | nil.
gs_flood_ctl(Fl) ->
    N = al_wrap((gsflood_ctl_frames(Fl) + 1)),
    case (N > 1024) of
        true -> nil;
        false -> gsflood_with_ctl_frames(Fl, N)
    end.

%% Count one newly opened peer stream for rapid-reset ratio accounting.
% -spec gs_flood_open(gsflood()) -> gsflood().
gs_flood_open(Fl) ->
    gsflood_with_opened(Fl, al_wrap((gsflood_opened(Fl) + 1))).

%% Count one peer RST_STREAM; returns nil once resets exceed opened/2 + 100 (CVE-2023-44487 rapid-reset cap).
% -spec gs_flood_reset(gsflood()) -> gsflood() | nil.
gs_flood_reset(Fl) ->
    Nr = al_wrap((gsflood_resets(Fl) + 1)),
    case (Nr > al_wrap(((gsflood_opened(Fl) bsr 1) + 100))) of
        true -> nil;
        false -> gsflood_with_resets(Fl, Nr)
    end.

%% Connection-specific header names forbidden in HTTP/2 (RFC 9113 Section 8.2.2).
% local
% -spec conn_specific_p(string()) -> boolean().
conn_specific_p(K) ->
    ((K =:= "connection") orelse
        (K =:= "keep-alive") orelse
        (K =:= "proxy-connection") orelse
        (K =:= "transfer-encoding") orelse
        (K =:= "upgrade")).

%% True when a header value holds only RFC 9110 field-content bytes (HTAB, SP, VCHAR, obs-text; no CTL/DEL).
% local
% -spec hv_ok_loop(string(), integer(), integer()) -> boolean().
hv_ok_loop(V, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            C = al_at(V, I),
            (((C < 32) andalso (not (C =:= 9))) orelse (C =:= 127))
        end) of
            true -> nil;
            false -> hv_ok_loop(V, al_wrap((I + 1)), N)
        end
    end.

%% True for ASCII SP or HTAB.
% local
% -spec ws_byte_p(integer()) -> boolean().
ws_byte_p(C) ->
    ((C =:= 32) orelse (C =:= 9)).

%% RFC 9113 Section 8.2.1 field value check: valid field-content bytes only and no leading or trailing SP/HTAB.
% local
% -spec hv_ok(string()) -> boolean().
hv_ok(V) ->
    N = al_len(V),
    case al_truthy(hv_ok_loop(V, 0, N)) of
        true ->
            ((N =:= 0) orelse
                (not (al_truthy(ws_byte_p(al_at(V, 0))) orelse al_truthy(ws_byte_p(al_at(V, al_wrap((N - 1))))))));
        false -> nil
    end.

%% True for a lowercase RFC 9110 tchar byte (RFC 9113 Section 8.2.1 regular field-name alphabet).
% local
% -spec hn_tchar_lower_p(integer()) -> boolean().
hn_tchar_lower_p(C) ->
    (((C >= 97) andalso (C =< 122)) orelse
        ((C >= 48) andalso (C =< 57)) orelse
        (C =:= 45) orelse
        (C =:= 95) orelse
        (C =:= 46) orelse
        (C =:= 33) orelse
        (C =:= 35) orelse
        (C =:= 36) orelse
        (C =:= 37) orelse
        (C =:= 38) orelse
        (C =:= 39) orelse
        (C =:= 42) orelse
        (C =:= 43) orelse
        (C =:= 94) orelse
        (C =:= 96) orelse
        (C =:= 124) orelse
        (C =:= 126)).

%% True when a header name consists strictly of lowercase RFC 9110 tchar bytes.
% local
% -spec hn_ok_loop(string(), integer(), integer()) -> boolean().
hn_ok_loop(K, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(hn_tchar_lower_p(al_at(K, I))) of
            true -> hn_ok_loop(K, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% True for a non-empty RFC 9110 token (tchar including A-Z, for :method).
% local
% -spec pseudo_token_loop(string(), integer(), integer()) -> boolean().
pseudo_token_loop(S, I, N) ->
    case (I >= N) of
        true -> (N > 0);
        false -> case al_truthy(begin
            C = al_at(S, I),
            case ((C >= 65) andalso (C =< 90)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    hn_tchar_lower_p(C)
            end
        end) of
            true -> pseudo_token_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% True for an ASCII letter (A-Z or a-z).
% local
% -spec ascii_alpha_p(integer()) -> boolean().
ascii_alpha_p(C) ->
    (((C >= 65) andalso (C =< 90)) orelse ((C >= 97) andalso (C =< 122))).

%% True for an RFC 3986 Section 3.1 scheme tail: *(ALPHA / DIGIT / "+" / "-" / ".").
% local
% -spec pseudo_scheme_loop(string(), integer(), integer()) -> boolean().
pseudo_scheme_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            C = al_at(S, I),
            case ascii_alpha_p(C) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (((C >= 48) andalso (C =< 57)) orelse (C =:= 43) orelse (C =:= 45) orelse (C =:= 46))
            end
        end) of
            true -> pseudo_scheme_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% True for a valid RFC 3986 :scheme pseudo-header.
% local
% -spec pseudo_scheme_ok(string()) -> boolean().
pseudo_scheme_ok(S) ->
    case (al_len(S) > 0) of
        true ->
            case al_truthy(ascii_alpha_p(al_at(S, 0))) of
                true ->
                    pseudo_scheme_loop(S, 1, al_len(S));
                false -> nil
            end;
        false -> nil
    end.

%% True for a valid RFC 9113 Section 8.3.1 :authority or host value (non-empty host[:port]).
% local
% -spec pseudo_authority_ok(string()) -> boolean().
pseudo_authority_ok(A) ->
    case (al_len(A) > 0) of true -> http1_lex:valid_host_value_p(A); false -> nil end.

%% True for message-framing/routing headers forbidden in trailers (RFC 9110 Section 6.5.1).
% local
% -spec gs_forbidden_trailer_p(string()) -> boolean().
gs_forbidden_trailer_p(K) ->
    ((K =:= "content-length") orelse (K =:= "host") orelse (K =:= "te")).

%% Parse a non-empty decimal content-length value, or -1 if malformed or overflowing.
% local
% -spec gs_parse_clen(string()) -> integer().
gs_parse_clen(V) ->
    case (al_len(V) =:= 0) of
        true -> -1;
        false -> parse_digits(V, 0, al_len(V), 0)
    end.

%% Declared request content-length from validated headers, or -1 when absent.
% -spec gs_hdr_clen(#{string() => string()}) -> integer().
gs_hdr_clen(Hs) ->
    case maps:is_key("content-length", Hs) of
        true -> gs_parse_clen(maps:get("content-length", Hs, nil));
        false -> -1
    end.

%% True for a valid RFC 9113 Section 8.3.1 :path (visible non-space ASCII; starts with '/' or '*' for OPTIONS).
% local
% -spec pseudo_path_ok(string(), string(), string()) -> boolean().
pseudo_path_ok(Method, Scheme, Path) ->
    N = al_len(Path),
    Sl = string:lowercase(Scheme),
    case (N > 0) of
        true ->
            case al_truthy(path_ok_loop(Path, 0, N)) of
                true ->
                    ((not ((Sl =:= "http") orelse (Sl =:= "https"))) orelse
                        (al_at(Path, 0) =:= 47) orelse
                        ((Method =:= "OPTIONS") andalso (Path =:= "*")));
                false -> nil
            end;
        false -> nil
    end.

%% A failed header validation result carrying detail d.
% -spec make_gsreqhdrs_err(#{string() => string()}, #{string() => string()}, string()) -> gsreqhdrs().
make_gsreqhdrs_err(Ps, Hs, D) ->
    make_gsreqhdrs(D, Ps, Hs).

%% Join each field once, in wire order, keeping cookies' distinct HTTP/2 separator.
% local
% -spec gs_join_hdrs(#{string() => list(string())}, list(string()), #{string() => string()}) -> #{string() => string()}.
gs_join_hdrs(Frags, Ks, Out) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Out;
        false ->
            K = al_car(Ks),
            Parts = maps:get(K, Frags, nil),
            gs_join_hdrs(Frags, al_cdr(Ks), al_put(Out, K, bytes_concat(lists:reverse(Parts))))
    end.

%% Validate decoded fields in wire order; hold duplicates as fragments until the entire list is valid.
% -spec gs_parse_hdrs(list({string(), string()}), boolean(), boolean(), gsreqhdrs(), #{string() => list(string())}) -> gsreqhdrs().
gs_parse_hdrs(Pairs, TrailersP, SeenReg, R, Frags) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true ->
            gsreqhdrs_with_headers(
                R,
                case al_truthy(TrailersP) of
                    true -> #{};
                    false -> gs_join_hdrs(Frags, maps:keys(Frags), #{})
                end
            );
        false ->
            K = al_car(al_car(Pairs)),
            V = al_cdr(al_car(Pairs)),
            Ps = gsreqhdrs_pseudo(R),
            Hs = gsreqhdrs_headers(R),
            case (al_len(K) =:= 0) of
                true -> make_gsreqhdrs_err(Ps, Hs, "empty header name");
                false -> case (not al_truthy(hv_ok(V))) of
                    true -> make_gsreqhdrs_err(Ps, Hs, "invalid header value");
                    false -> case (al_at(K, 0) =:= 58) of
                        true -> case al_truthy(TrailersP) of
                            true -> make_gsreqhdrs_err(Ps, Hs, "pseudo-header in trailers");
                            false -> case al_truthy(SeenReg) of
                                true -> make_gsreqhdrs_err(Ps, Hs, "pseudo-header after regular header");
                                false -> case (not ((K =:= ":method") orelse (K =:= ":scheme") orelse (K =:= ":path") orelse (K =:= ":authority"))) of
                                    true -> make_gsreqhdrs_err(Ps, Hs, ("unknown pseudo-header " ++ K));
                                    false -> case maps:is_key(K, Ps) of
                                        true -> make_gsreqhdrs_err(Ps, Hs, ("duplicate pseudo-header " ++ K));
                                        false -> gs_parse_hdrs(al_cdr(Pairs), TrailersP, nil, gsreqhdrs_with_pseudo(R, al_put(Ps, K, V)), Frags)
                                    end
                                end
                            end
                        end;
                        false -> case (not al_truthy(hn_ok_loop(K, 0, al_len(K)))) of
                            true -> make_gsreqhdrs_err(Ps, Hs, "invalid header name");
                            false -> case al_truthy(conn_specific_p(K)) of
                                true -> make_gsreqhdrs_err(Ps, Hs, ("connection-specific header " ++ K));
                                false -> case (al_truthy(TrailersP) andalso al_truthy(gs_forbidden_trailer_p(K))) of
                                    true -> make_gsreqhdrs_err(Ps, Hs, ("forbidden trailer header " ++ K));
                                    false -> case (K =:= "te") of
                                        true -> case ((not (V =:= "trailers")) orelse maps:is_key("te", Frags)) of
                                            true -> make_gsreqhdrs_err(Ps, Hs, "te other than single trailers");
                                            false -> gs_parse_hdrs(al_cdr(Pairs), TrailersP, true, R, al_put(Frags, K, [V]))
                                        end;
                                        false -> case ((not al_truthy(TrailersP)) andalso (K =:= "host")) of
                                            true -> case (maps:is_key("host", Frags) orelse (not al_truthy(pseudo_authority_ok(V)))) of
                                                true -> make_gsreqhdrs_err(Ps, Hs, "duplicate or invalid host header");
                                                false -> gs_parse_hdrs(al_cdr(Pairs), TrailersP, true, R, al_put(Frags, K, [V]))
                                            end;
                                            false -> case ((not al_truthy(TrailersP)) andalso (K =:= "content-length")) of
                                                true -> N = gs_parse_clen(V),
                                                Prev = al_map_get_or(Frags, "content-length", nil),
                                                case (N < 0) of
                                                    true -> make_gsreqhdrs_err(Ps, Hs, "invalid content-length");
                                                    false -> case ((not (Prev =:= nil orelse Prev =:= [])) andalso (not (gs_parse_clen(al_car(Prev)) =:= N))) of
                                                        true -> make_gsreqhdrs_err(Ps, Hs, "conflicting content-length");
                                                        false -> gs_parse_hdrs(
                                                            al_cdr(Pairs),
                                                            TrailersP,
                                                            true,
                                                            R,
                                                            case (Prev =:= nil orelse Prev =:= []) of
                                                                true -> al_put(Frags, K, [V]);
                                                                false -> Frags
                                                            end
                                                        )
                                                    end
                                                end;
                                                false -> Prev_1 = al_map_get_or(Frags, K, nil),
                                                Parts = case (Prev_1 =:= nil orelse Prev_1 =:= []) of
                                                    true -> [V];
                                                    false ->
                                                        [V | al_cons(case (K =:= "cookie") of
    true -> "; ";
    false -> ", "
end, Prev_1)]
                                                end,
                                                gs_parse_hdrs(
                                                    al_cdr(Pairs),
                                                    TrailersP,
                                                    true,
                                                    R,
                                                    case al_truthy(TrailersP) of
                                                        true -> Frags;
                                                        false -> al_put(Frags, K, Parts)
                                                    end
                                                )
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

%% Check required request pseudo-headers and their syntax after parsing (RFC 9113 Section 8.3.1).
% -spec gs_req_hdrs(list({string(), string()})) -> gsreqhdrs().
gs_req_hdrs(Pairs) ->
    R = gs_parse_hdrs(Pairs, nil, nil, make_gsreqhdrs("", #{}, #{}), #{}),
    Ps = gsreqhdrs_pseudo(R),
    Hs = gsreqhdrs_headers(R),
    case (not (gsreqhdrs_err(R) =:= "")) of
        true -> R;
        false -> case (not (maps:is_key(":method", Ps) andalso maps:is_key(":scheme", Ps) andalso maps:is_key(":path", Ps))) of
            true -> gsreqhdrs_with_err(R, "missing required pseudo-header");
            false -> M = maps:get(":method", Ps, nil),
            Sc = maps:get(":scheme", Ps, nil),
            P = maps:get(":path", Ps, nil),
            case (not al_truthy(pseudo_token_loop(M, 0, al_len(M)))) of
                true -> gsreqhdrs_with_err(R, "invalid :method pseudo-header");
                false -> case (not al_truthy(pseudo_scheme_ok(Sc))) of
                    true -> gsreqhdrs_with_err(R, "invalid :scheme pseudo-header");
                    false -> case (not al_truthy(pseudo_path_ok(M, Sc, P))) of
                        true -> gsreqhdrs_with_err(R, "invalid :path pseudo-header");
                        false -> case (maps:is_key(":authority", Ps) andalso
                            (not al_truthy(pseudo_authority_ok(maps:get(":authority", Ps, nil))))) of
                            true -> gsreqhdrs_with_err(R, "invalid :authority pseudo-header");
                            false -> case (maps:is_key(":authority", Ps) andalso
                                maps:is_key("host", Hs) andalso
                                (not (string:lowercase(maps:get(":authority", Ps, nil)) =:= string:lowercase(maps:get("host", Hs, nil))))) of
                                true -> gsreqhdrs_with_err(R, "conflicting :authority and host");
                                false -> R
                            end
                        end
                    end
                end
            end
        end
    end.

%% Skip a length-prefixed HPACK literal without decoding its string bytes.
% local
% -spec gs_hpack_skip_str(string(), integer()) -> integer().
gs_hpack_skip_str(Block, Pos) ->
    case acr_h2:acr_h2_hpack_int_decode(Block, Pos, 7) of
        _ -> -1;
        _ -> case (size > al_wrap((al_len(Block) - start))) of
            true -> -1;
            false -> al_wrap((start + size))
        end;
        _ -> nil
    end.

%% Locate the end of a literal field; indexed fields and size updates end at the prefix integer.
% local
% -spec gs_hpack_field_end(string(), integer(), integer()) -> integer().
gs_hpack_field_end(Block, Pos, Prefix) ->
    case acr_h2:acr_h2_hpack_int_decode(Block, Pos, Prefix) of
        _ -> -1;
        _ -> case ((Prefix =:= 7) orelse (Prefix =:= 5)) of
            true -> next;
            false ->
                Val = case (idx =:= 0) of
                    true -> gs_hpack_skip_str(Block, next);
                    false -> next
                end,
                case (Val < 0) of
                    true -> -1;
                    false -> gs_hpack_skip_str(Block, Val)
                end
        end;
        _ -> nil
    end.

%% Decode one representation at a time, charging RFC 7541 field sizes and bounding leading dynamic
%% table size updates before retaining any pair. On overflow close the connection.
% -spec gs_hpack_decode(acr_h2:hpackctx(), string(), integer(), integer(), integer(), integer(), list({string(), string()})) -> acr_h2:hpackdecoderes().
gs_hpack_decode(Ctx, Block, Pos, Size, Count, Upds, Acc) ->
    case (Pos =:= al_len(Block)) of
        true -> acr_h2:hpackok(lists:reverse(Acc), Ctx);
        false ->
            B = al_at(Block, Pos),
            Prefix = case (B >= 128) of
                true -> 7;
                false -> case (B >= 64) of
                    true -> 6;
                    false -> case (B >= 32) of
                        true -> 5;
                        false -> 4
                    end
                end
            end,
            Next = gs_hpack_field_end(Block, Pos, Prefix),
            case (Next < 0) of
                true -> acr_h2:hpackerr("truncated HPACK representation");
                false -> case ((Prefix =:= 5) andalso (Count > 0)) of
                    true -> acr_h2:hpackerr("HPACK size update after header field");
                    false -> case ((Prefix =:= 5) andalso (Upds >= 32)) of
                        true -> acr_h2:hpackerr("too many HPACK dynamic table size updates");
                        false -> case ((not (Prefix =:= 5)) andalso (Count >= 128)) of
                            true -> acr_h2:hpackerr("too many decoded header fields");
                            false -> case acr_h2:acr_h2_hpack_decode(Ctx, al_sub(Block, Pos, Next)) of
                                _ -> acr_h2:hpackerr(detail);
                                _ -> case (fields =:= nil orelse fields =:= []) of
                                    true -> gs_hpack_decode(ctx1, Block, Next, Size, Count, al_wrap((Upds + 1)), Acc);
                                    false ->
                                        P = al_car(fields),
                                        Total = al_wrap((Size + al_wrap((32 + al_wrap((al_len(al_car(P)) + al_len(al_cdr(P)))))))),
                                        case (Total > 65536) of
                                            true -> acr_h2:hpackerr("decoded header list exceeds 64 KiB");
                                            false -> gs_hpack_decode(ctx1, Block, Next, Total, al_wrap((Count + 1)), Upds, al_cons(P, Acc))
                                        end
                                end;
                                _ -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Strip PADDED and PRIORITY fields from a HEADERS payload, failing closed to "" if truncated or over-padded.
% -spec strip_headers(integer(), string()) -> string().
strip_headers(Flags, Payload) ->
    N = al_len(Payload),
    Padded = (not ((Flags band 8) =:= 0)),
    Prio = (not ((Flags band 32) =:= 0)),
    Start = al_wrap((case al_truthy(Padded) of
    true -> 1;
    false -> 0
end + case al_truthy(Prio) of
    true -> 5;
    false -> 0
end)),
    case (Start > N) of
        true -> "";
        false ->
            Pad = case al_truthy(Padded) of
                true -> al_at(Payload, 0);
                false -> 0
            end,
            End = al_wrap((N - Pad)),
            case (End =< Start) of
                true -> "";
                false -> al_sub(Payload, Start, End)
            end
    end.

%% Strip PADDED bytes from a DATA payload, failing closed to "" if empty or over-padded.
% -spec strip_data(integer(), string()) -> string().
strip_data(Flags, Payload) ->
    case ((Flags band 8) =:= 0) of
        true -> Payload;
        false ->
            N = al_len(Payload),
            case (N =< 0) of
                true -> "";
                false ->
                    End = al_wrap((N - al_at(Payload, 0))),
                    case (End =< 1) of
                        true -> "";
                        false -> al_sub(Payload, 1, End)
                    end
            end
    end.

%% Sum of fragment lengths.
% -spec chunks_len(list(string()), integer()) -> integer().
chunks_len(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> chunks_len(al_cdr(Xs), al_wrap((Acc + al_len(al_car(Xs)))))
    end.

%% Split an HPACK block into HEADERS + CONTINUATION frames no larger than max-frame (clamped >= 1 to guarantee progress).
% -spec header_frames(integer(), string(), integer(), integer(), boolean(), boolean(), list(string())) -> string().
header_frames(Sid, Block, Off, MaxFrame, Es, First, Acc) ->
    N = al_len(Block),
    Pos = case (Off < 0) of
        true -> 0;
        false -> case (Off > N) of
            true -> N;
            false -> Off
        end
    end,
    Mf = case (MaxFrame < 1) of
        true -> 16384;
        false -> MaxFrame
    end,
    Take = imin(al_wrap((N - Pos)), Mf),
    Last = (al_wrap((Pos + Take)) >= N),
    Flags = (case (al_truthy(First) andalso al_truthy(Es)) of
    true -> 1;
    false -> 0
end bor case al_truthy(Last) of
    true -> 4;
    false -> 0
end),
    Frame = acr_h2:acr_h2_encode_frame(
        case al_truthy(First) of
            true -> 1;
            false -> 9
        end,
        Flags,
        Sid,
        al_sub(Block, Pos, al_wrap((Pos + Take)))
    ),
    Acc1 = al_cons(Frame, Acc),
    case al_truthy(Last) of
        true -> bytes_concat(lists:reverse(Acc1));
        false -> header_frames(Sid, Block, al_wrap((Pos + Take)), Mf, Es, nil, Acc1)
    end.

%% Trailer pairs carrying grpc-status, an optional percent-encoded grpc-message, and validated custom
%% metadata (the same rules as client metadata).
% -spec status_pairs(integer(), string(), #{string() => string()}) -> list({string(), string()}).
status_pairs(Status, Message, Md) ->
    Base = case (al_len(Message) =:= 0) of
        true -> [al_cons("grpc-status", al_str(Status))];
        false -> [al_cons("grpc-status", al_str(Status)), al_cons("grpc-message", grpc_pct_encode(Message))]
    end,
    (Base ++ md_to_wire(Md, maps:keys(Md), nil)).

%% Initial response header pairs for a gRPC response.
% -spec resp_pairs() -> list({string(), string()}).
resp_pairs() ->
    [
        al_cons(":status", "200"),
        al_cons("content-type", "application/grpc"),
        al_cons("grpc-accept-encoding", "identity")
    ].

%% Request headers for a call: gRPC content-type, te: trailers, optional grpc-timeout, user agent,
%% and validated custom metadata.
% -spec call_headers(#{string() => string()}, integer()) -> #{string() => string()}.
call_headers(Md, TimeoutMs) ->
    Base = #{"content-type" => "application/grpc", "te" => "trailers", "user-agent" => "alien-grpc/1.0"},
    B1 = case (TimeoutMs > 0) of
        true -> al_put(Base, "grpc-timeout", grpc_format_timeout(TimeoutMs));
        false -> Base
    end,
    pairs_to_map(md_to_wire(Md, maps:keys(Md), nil), B1).

%% Parse a grpc-status value: a decimal code, or -1 when malformed.
% -spec parse_status(string()) -> integer().
parse_status(S) ->
    case ((al_len(S) =:= 0) orelse (al_len(S) > 2)) of
        true -> -1;
        false ->
            V = parse_digits(S, 0, al_len(S), 0),
            case (V > 16) of
                true -> -1;
                false -> V
            end
    end.

%% Check every byte of a request :path from i (visible non-space ASCII only, preventing header injection).
% local
% -spec path_ok_loop(string(), integer(), integer()) -> boolean().
path_ok_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            C = al_at(S, I),
            ((C >= 33) andalso (C =< 126))
        end) of
            true -> path_ok_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% True for a non-empty HTTP/2 :path beginning with '/' and holding only visible ASCII bytes.
% -spec grpc_path_ok(string()) -> boolean().
grpc_path_ok(Path) ->
    case (al_len(Path) > 0) of
        true ->
            case (al_at(Path, 0) =:= 47) of true -> path_ok_loop(Path, 0, al_len(Path)); false -> nil end;
        false -> nil
    end.

make_grpcsettings(Err, HasHt, Ht, MinHt, Iw, Mf, Ms) -> #grpcsettings{err = Err, has_ht = HasHt, ht = Ht, min_ht = MinHt, iw = Iw, mf = Mf, ms = Ms}.
grpcsettings_p(X) -> is_record(X, grpcsettings).
grpcsettings_err(#grpcsettings{err = Val}) -> Val.
grpcsettings_with_err(Rec, Val) -> Rec#grpcsettings{err = Val}.
grpcsettings_has_ht(#grpcsettings{has_ht = Val}) -> Val.
grpcsettings_with_has_ht(Rec, Val) -> Rec#grpcsettings{has_ht = Val}.
grpcsettings_ht(#grpcsettings{ht = Val}) -> Val.
grpcsettings_with_ht(Rec, Val) -> Rec#grpcsettings{ht = Val}.
grpcsettings_min_ht(#grpcsettings{min_ht = Val}) -> Val.
grpcsettings_with_min_ht(Rec, Val) -> Rec#grpcsettings{min_ht = Val}.
grpcsettings_iw(#grpcsettings{iw = Val}) -> Val.
grpcsettings_with_iw(Rec, Val) -> Rec#grpcsettings{iw = Val}.
grpcsettings_mf(#grpcsettings{mf = Val}) -> Val.
grpcsettings_with_mf(Rec, Val) -> Rec#grpcsettings{mf = Val}.
grpcsettings_ms(#grpcsettings{ms = Val}) -> Val.
grpcsettings_with_ms(Rec, Val) -> Rec#grpcsettings{ms = Val}.

%% Return t iff SETTINGS payload p[off..n) contains any SETTINGS_INITIAL_WINDOW_SIZE (id 4) entry.
% -spec grpc_settings_has_iws_p(string(), integer(), integer()) -> boolean().
grpc_settings_has_iws_p(P, Off, N) ->
    case (Off >= N) of
        true -> nil;
        false -> case (rd_u16(P, Off) =:= 4) of
            true -> true;
            false -> grpc_settings_has_iws_p(P, al_wrap((Off + 6)), N)
        end
    end.

%% Single-pass RFC 9113 Section 6.5.2/6.5.3 SETTINGS validator checking in-order window overflow
%% against max-win and tracking min HEADER_TABLE_SIZE so callers adjust streams and HPACK once.
% local
% -spec parse_settings_go(string(), integer(), integer(), integer(), integer(), boolean(), boolean(), integer(), integer(), integer(), integer(), integer()) -> grpcsettings().
parse_settings_go(P, Off, N, OldIw, MaxWin, FromServer, HasHt, Ht, MinHt, Iw, Mf, Ms) ->
    case (Off >= N) of
        true -> make_grpcsettings(0, HasHt, Ht, MinHt, Iw, Mf, Ms);
        false ->
            Id = rd_u16(P, Off),
            V = rd_u32(P, al_wrap((Off + 2))),
            Next = al_wrap((Off + 6)),
            case (Id =:= 1) of
                true -> parse_settings_go(
                    P,
                    Next,
                    N,
                    OldIw,
                    MaxWin,
                    FromServer,
                    true,
                    V,
                    case al_truthy(HasHt) of
                        true -> imin(MinHt, V);
                        false -> V
                    end,
                    Iw,
                    Mf,
                    Ms
                );
                false -> case (Id =:= 2) of
                    true -> case al_truthy(case al_truthy(FromServer) of
                        true -> (not (V =:= 0));
                        false -> (V > 1)
                    end) of
                        true -> make_grpcsettings(1, nil, 0, 0, Iw, Mf, Ms);
                        false -> parse_settings_go(P, Next, N, OldIw, MaxWin, FromServer, HasHt, Ht, MinHt, Iw, Mf, Ms)
                    end;
                    false -> case (Id =:= 3) of
                        true -> parse_settings_go(P, Next, N, OldIw, MaxWin, FromServer, HasHt, Ht, MinHt, Iw, Mf, V);
                        false -> case (Id =:= 4) of
                            true -> case ((V > 2147483647) orelse (al_wrap((MaxWin + al_wrap((V - OldIw)))) > 2147483647)) of
                                true -> make_grpcsettings(3, nil, 0, 0, Iw, Mf, Ms);
                                false -> parse_settings_go(P, Next, N, OldIw, MaxWin, FromServer, HasHt, Ht, MinHt, V, Mf, Ms)
                            end;
                            false -> case (Id =:= 5) of
                                true -> case ((V < 16384) orelse (V > 16777215)) of
                                    true -> make_grpcsettings(1, nil, 0, 0, Iw, Mf, Ms);
                                    false -> parse_settings_go(P, Next, N, OldIw, MaxWin, FromServer, HasHt, Ht, MinHt, Iw, V, Ms)
                                end;
                                false -> parse_settings_go(P, Next, N, OldIw, MaxWin, FromServer, HasHt, Ht, MinHt, Iw, Mf, Ms)
                            end
                        end
                    end
                end
            end
    end.

%% Validate SETTINGS payload p in O(K), checking intermediate INITIAL_WINDOW_SIZE overflow against max-win.
% -spec grpc_parse_settings(string(), integer(), integer(), integer(), integer(), boolean()) -> grpcsettings().
grpc_parse_settings(P, OldIw, MaxWin, OldMf, OldMs, FromServer) ->
    parse_settings_go(P, 0, al_len(P), OldIw, MaxWin, FromServer, nil, 0, 0, OldIw, OldMf, OldMs).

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

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

