% [Alien pure view (erlang) | 169 fns, 16 structs | 63 effectful]
% effects: spawn=9
-module(acr_h3).
-export([qpack_encode_int/3, qpack_decode_int/3, qpack_static_count/0, qpack_static_entry/1, qpack_encode_field_section/1, qpack_decode_field_section/1, h3_header_get/2, h3_encode_frame/1, h3_encode_frames/1, h3_decode_frames/1, h3_parse_request/1, h3_parse_response/2, h3_parse_response_with/3, h3_request_frame_check/2, h3_scan_data_bytes/1, h3_control_check/1, h3_control_check_client/1, h3_uni_check/2, h3_qpack_enc_check/2, h3_qpack_parse_probe/3, acr_h3_start_qpack/7, acr_h3_start_opts/5, acr_h3_start/4, acr_h3_port/1, acr_h3_stop/1, acr_h3_stop_deadline/2, acr_h3_connect_qpack/6, acr_h3_connect/4, acr_h3_client_with_authority/2, acr_h3_qpack_stats/1, acr_h3_goaway/1, acr_h3_client_polling/1, acr_h3_request/6, acr_h3_request_cap/7, acr_h3_request_cap_result/7, acr_h3_close/1]).

%% An HTTP/3 request as seen by handlers (headers exclude pseudo-header fields).
-record(h3request, {method, path, authority, headers, body}).

%% An HTTP/3 response (headers exclude :status).
-record(h3response, {status, headers, body}).

%% Running HTTP/3 server handle.
-record(h3server, {lst, pid, port}).

%% Connected HTTP/3 client handle: QUIC connection, control stream id, helper actor, authority, and QPACK flag.
-record(h3client, {conn, ctl_sid, ctl, host, qpack}).

%% Preserve connection-level framing errors without allocating a frame list.
-record(h3parsed, {code, fields, status, body}).

%% Incremental response scan for the wire/body caps. Negative ft marks start (-1), a framing error (-2),
%% or an exhausted frame budget (-3). hb holds a split header; left counts ignorable frame slots; hdrs
%% counts HEADERS frames and phase tracks DATA/trailers (0 before DATA, 1 after DATA, 2 after trailers).
-record(h3scan, {ft, rem_, data, hb, left, hdrs, phase}).

%% Outcome of examining a frame at off in a control stream buffer: code 0 means more data is needed, 1
%% means one frame was consumed (next offset, GOAWAY id or -1, SETTINGS flag, peer QPACK cap & blocked),
%% and any code >= 256 is the H3 error to close the connection with.
-record(h3ctlstep, {code, next, goaway, settings, qcap, qblk}).

%% One stream blocked awaiting Required Insert Count <= decoder insert-count.
-record(h3qpackblk, {reply, tag, sid, blk, ric}).

%% Linear chunk-list accumulator for peer QPACK encoder stream bytes: buffers incomplete chunks in O(1)
%% per arrival and flattens only once enough bytes arrive to decode or validate the next instruction.
-record(h3qpackencstate, {tbl, chunks, bytes, need, err}).

%% Per-connection QPACK state owned by server-conn or client-ctl.
-record(h3qpackctx, {local_cap, local_blk, enc_sid, dec_sid, dec_acked, enc_tbl, dec_tbl, enc_chunks, enc_bytes, enc_need, dec_buf, blocked}).

%% Outcome of reading one request stream: the frames (nil on error, timeout, size limit or refusal),
%% the bytes reserved from the connection budget (to release) and whether the budget refused it.
-record(h3body, {wire, held, refused}).

%% Per-connection request-body accounting: the byte cap, the bytes currently reserved and each request
%% actor's share (released when its body is complete or the actor exits).
-record(h3budget, {cap, held, charged}).

%% HTTP/3 frames; H3Unknown keeps reserved/unknown frame types so receivers can skip them.
%% -type h3frame() :: {h3data, string()} | {h3headers, string()} | {h3settings, list({integer(), integer()})} | {h3goaway, integer()} | {h3cancelpush, integer()} | {h3maxpushid, integer()} | {h3unknown, integer(), string()}.

%% Command protocol for pooled per-connection HTTP/3 request worker actors.
%% -type h3wkcmd() :: {h3wkrun, integer(), boolean(), string(), boolean()} | {h3wkpooled} | {h3wkstop}.

%% Control protocol of HTTP/3 server and client helper actors. H3Charge asks a server connection
%% actor to reserve n buffered request-body bytes for the sending stream (n <= 0 releases, unanswered).
%% -type h3ctl() :: {h3stop, pid(), integer()} | {h3stopdeadline, pid(), integer(), integer()} | {h3goawayseen, integer()} | {h3peersettings, integer(), integer()} | {h3qpackencbytes, string()} | {h3qpackdecbytes, string()} | {h3qpackencreq, pid(), integer(), integer(), list({string(), string()})} | {h3qpackdecreq, pid(), integer(), integer(), string()} | {h3qpackcancel, integer()} | {h3qpackstats, pid(), integer()} | {h3query, pid(), integer()} | {h3polling, pid(), integer()} | {h3claim, pid(), integer(), integer()} | {h3charge, pid(), integer(), integer()} | {h3wkdone, pid(), integer(), boolean()}.

%% Replies to H3Ctl RPCs.
%% -type h3ack() :: {h3ok, integer(), integer()} | {h3encreply, integer(), string()} | {h3decreply, integer(), list({string(), string()}) | nil, integer()} | {h3pair, integer(), integer(), integer()}.

% module acr_h3

%% Encode v with an n-bit prefix; flags supplies the bits above the prefix in the first byte.
% -spec qpack_encode_int(integer(), integer(), integer()) -> string().
qpack_encode_int(Flags, N, V) ->
    acr_h3_qpack:qpack_encode_int(Flags, N, V).

%% Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized.
% -spec qpack_decode_int(string(), integer(), integer()) -> {integer(), integer()} | nil.
qpack_decode_int(S, Off, N) ->
    acr_h3_qpack:qpack_decode_int(S, Off, N).

%% Number of static table entries (99).
% -spec qpack_static_count() -> integer().
qpack_static_count() ->
    acr_h3_qpack:qpack_static_count().

%% Static table entry i as (name . value); i must be 0..98.
% -spec qpack_static_entry(integer()) -> {string(), string()}.
qpack_static_entry(I) ->
    acr_h3_qpack:qpack_static_entry(I).

%% Encode a static-only field section (Required Insert Count = 0, Delta Base = 0).
% -spec qpack_encode_field_section(list({string(), string()})) -> string().
qpack_encode_field_section(Fields) ->
    acr_h3_qpack:qpack_encode_field_section_static(Fields).

%% Decode a static-only field section (rejecting dynamic references and Huffman literals).
% -spec qpack_decode_field_section(string()) -> list({string(), string()}) | nil.
qpack_decode_field_section(S) ->
    acr_h3_qpack:qpack_decode_field_section_static(S).

%% Value of the first field named name, or "".
% -spec h3_header_get(list({string(), string()}), string()) -> string().
h3_header_get(Fs, Name) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> "";
        false -> case (al_car(al_car(Fs)) =:= Name) of
            true -> al_cdr(al_car(Fs));
            false -> h3_header_get(al_cdr(Fs), Name)
        end
    end.

%% Encode a varint the library produced itself; an out-of-range value is a bug.
% local
% -spec vlq(integer()) -> string().
vlq(V) ->
    E = acr_quic:quic_vlq_encode(V),
    case (E =:= nil orelse E =:= []) of
        true -> error("acr_h3: varint out of range");
        false -> E
    end.

%% Encode SETTINGS identifier/value pairs.
% local
% -spec enc_settings(list({integer(), integer()}), list(string())) -> string().
enc_settings(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> enc_settings(al_cdr(Ps), al_cons((vlq(al_car(al_car(Ps))) ++ vlq(al_cdr(al_car(Ps)))), Acc))
    end.

%% Frame type and payload of a frame.
% local
% -spec frame_parts(h3frame()) -> {integer(), string()}.
frame_parts(F) ->
    case F of
        {h3data, D} -> al_cons(0, D);
        {h3headers, B} -> al_cons(1, B);
        {h3settings, Ps} -> al_cons(4, enc_settings(Ps, nil));
        {h3goaway, Id} -> al_cons(7, vlq(Id));
        {h3cancelpush, Id_1} -> al_cons(3, vlq(Id_1));
        {h3maxpushid, Id_2} -> al_cons(13, vlq(Id_2));
        {h3unknown, Ft, P} -> al_cons(Ft, P);
        _ -> nil
    end.

%% Wire encoding: type varint, length varint, payload.
% -spec h3_encode_frame(h3frame()) -> string().
h3_encode_frame(F) ->
    P = frame_parts(F),
    (vlq(al_car(P)) ++ vlq(al_len(al_cdr(P))) ++ al_cdr(P)).

%% Append type varint, length varint, and payload of each frame into a single reversed chunk list.
% local
% -spec h3_enc_parts(list(h3frame()), list(string())) -> list(string()).
h3_enc_parts(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = frame_parts(al_car(Fs)),
            h3_enc_parts(al_cdr(Fs), [al_cdr(P) | [vlq(al_len(al_cdr(P))) | al_cons(vlq(al_car(P)), Acc)]])
    end.

%% Concatenated wire encoding of several frames in a single bytes-concat allocation.
% -spec h3_encode_frames(list(h3frame())) -> string().
h3_encode_frames(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> "";
        false -> bytes_concat(h3_enc_parts(Fs, nil))
    end.

%% True for identifiers reserved for greasing (0x1f * N + 0x21).
% local
% -spec reserved_id(integer()) -> boolean().
reserved_id(V) ->
    ((V >= 33) andalso (al_mod(al_wrap((V - 33)), 31) =:= 0)).

%% True when a SETTINGS payload is a complete list of pairs with no duplicate and no HTTP/2-only ids;
%% seen ids live in a map so the duplicate check stays linear.
% local
% -spec settings_valid(string(), integer(), #{integer() => boolean()}) -> boolean().
settings_valid(S, Off, Seen) ->
    case (Off >= al_len(S)) of
        true -> true;
        false ->
            K = acr_quic:quic_vlq_decode(S, Off),
            case (K =:= nil orelse K =:= []) of
                true -> nil;
                false ->
                    V = acr_quic:quic_vlq_decode(S, al_cdr(K)),
                    case (V =:= nil orelse V =:= []) of
                        true -> nil;
                        false -> case ((al_car(K) =:= 0) orelse ((al_car(K) >= 2) andalso (al_car(K) =< 5))) of
                            true -> nil;
                            false -> case maps:is_key(al_car(K), Seen) of
                                true -> nil;
                                false -> settings_valid(S, al_cdr(V), al_put(Seen, al_car(K), true))
                            end
                        end
                    end
            end
    end.

%% Bind adjacent QUIC varint results without attempting the second read when the first fails.
% @macro
with_vlq_pair(Names, S, Off, Body) ->
    Fst = al_car(Names),
    Snd = al_car(al_cdr(Names)),
    (['let*'] ++ [[[Fst, ['q/quic-vlq-decode', S, Off]], [Snd, ['if', [null, Fst], nil, ['q/quic-vlq-decode', S, [cdr, Fst]]]]]] ++ Body).

%% Decode the pairs of a validated SETTINGS payload.
% local
% -spec dec_settings(string(), integer(), list({integer(), integer()})) -> list({integer(), integer()}).
dec_settings(S, Off, Acc) ->
    with_vlq_pair(
        k(v),
        S,
        Off,
        [case ((k =:= nil orelse k =:= []) orelse (v =:= nil orelse v =:= [])) of
            true -> lists:reverse(Acc);
            false -> dec_settings(S, al_cdr(v), al_cons(al_cons(al_car(k), al_car(v)), Acc))
        end]
    ).

%% Decode a payload that must be exactly one varint.
% local
% -spec dec_one(string()) -> integer().
dec_one(P) ->
    R = acr_quic:quic_vlq_decode(P, 0),
    case ((not (R =:= nil orelse R =:= [])) andalso (al_cdr(R) =:= al_len(P))) of
        true -> al_car(R);
        false -> -1
    end.

%% Build a frame of type ft from its payload; nil for malformed payloads, PUSH_PROMISE and HTTP/2 types.
% local
% -spec make_frame(integer(), string()) -> h3frame() | nil.
make_frame(Ft, P) ->
    case (Ft =:= 0) of
        true -> {h3data, P};
        false -> case (Ft =:= 1) of
            true -> {h3headers, P};
            false -> case (Ft =:= 4) of
                true -> case al_truthy(settings_valid(P, 0, #{})) of
                    true -> {h3settings, dec_settings(P, 0, nil)};
                    false -> nil
                end;
                false -> case ((Ft =:= 3) orelse (Ft =:= 7) orelse (Ft =:= 13)) of
                    true -> V = dec_one(P),
                    case (V < 0) of
                        true -> nil;
                        false -> case (Ft =:= 3) of
                            true -> {h3cancelpush, V};
                            false -> case (Ft =:= 7) of
                                true -> {h3goaway, V};
                                false -> {h3maxpushid, V}
                            end
                        end
                    end;
                    false -> case ((Ft =:= 2) orelse (Ft =:= 5) orelse (Ft =:= 6) orelse (Ft =:= 8) orelse (Ft =:= 9)) of
                        true -> nil;
                        false -> {h3unknown, Ft, P}
                    end
                end
            end
        end
    end.

%% Status of the frame at off: 1 complete, 0 incomplete, -1 malformed (a varint that does not decode
%% although 8 bytes are present); bounds use subtraction so a huge length cannot wrap.
% local
% -spec frame_status(string(), integer()) -> integer().
frame_status(S, Off) ->
    T1 = acr_quic:quic_vlq_decode(S, Off),
    case (T1 =:= nil orelse T1 =:= []) of
        true ->
            case (8 =< al_wrap((al_len(S) - Off))) of
                true -> -1;
                false -> 0
            end;
        false ->
            L1 = acr_quic:quic_vlq_decode(S, al_cdr(T1)),
            case (L1 =:= nil orelse L1 =:= []) of
                true -> case (8 =< al_wrap((al_len(S) - al_cdr(T1)))) of
                    true -> -1;
                    false -> 0
                end;
                false -> case ((al_car(L1) < 0) orelse (al_car(L1) > al_wrap((al_len(S) - al_cdr(L1))))) of
                    true -> 0;
                    false -> 1
                end
            end
    end.

%% Decode the complete frame at off as (frame . next).
% local
% -spec frame_at(string(), integer()) -> {h3frame(), integer()} | nil.
frame_at(S, Off) ->
    with_vlq_pair(
        t1(l1),
        S,
        Off,
        [case ((t1 =:= nil orelse t1 =:= []) orelse (l1 =:= nil orelse l1 =:= [])) of
            true -> nil;
            false ->
                P0 = al_cdr(l1),
                N = al_car(l1),
                F = case ((N < 0) orelse (N > al_wrap((al_len(S) - P0)))) of
                    true -> nil;
                    false -> make_frame(al_car(t1), al_sub(S, P0, al_wrap((P0 + N))))
                end,
                case (F =:= nil orelse F =:= []) of
                    true -> nil;
                    false -> al_cons(F, al_wrap((P0 + N)))
                end
        end]
    ).

%% Decode every frame in a complete buffer.
% local
% -spec dec_frames(string(), integer(), list(h3frame())) -> list(h3frame()) | nil.
dec_frames(S, Off, Acc) ->
    case (Off >= al_len(S)) of
        true -> lists:reverse(Acc);
        false ->
            R = frame_at(S, Off),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> dec_frames(S, al_cdr(R), al_cons(al_car(R), Acc))
            end
    end.

%% Decode a complete sequence of frames (a finished request or response stream), or nil.
% -spec h3_decode_frames(string()) -> list(h3frame()) | nil.
h3_decode_frames(S) ->
    dec_frames(S, 0, nil).

make_h3request(Method, Path, Authority, Headers, Body) -> #h3request{method = Method, path = Path, authority = Authority, headers = Headers, body = Body}.
h3request_p(X) -> is_record(X, h3request).
h3request_method(#h3request{method = Val}) -> Val.
h3request_with_method(Rec, Val) -> Rec#h3request{method = Val}.
h3request_path(#h3request{path = Val}) -> Val.
h3request_with_path(Rec, Val) -> Rec#h3request{path = Val}.
h3request_authority(#h3request{authority = Val}) -> Val.
h3request_with_authority(Rec, Val) -> Rec#h3request{authority = Val}.
h3request_headers(#h3request{headers = Val}) -> Val.
h3request_with_headers(Rec, Val) -> Rec#h3request{headers = Val}.
h3request_body(#h3request{body = Val}) -> Val.
h3request_with_body(Rec, Val) -> Rec#h3request{body = Val}.

make_h3response(Status, Headers, Body) -> #h3response{status = Status, headers = Headers, body = Body}.
h3response_p(X) -> is_record(X, h3response).
h3response_status(#h3response{status = Val}) -> Val.
h3response_with_status(Rec, Val) -> Rec#h3response{status = Val}.
h3response_headers(#h3response{headers = Val}) -> Val.
h3response_with_headers(Rec, Val) -> Rec#h3response{headers = Val}.
h3response_body(#h3response{body = Val}) -> Val.
h3response_with_body(Rec, Val) -> Rec#h3response{body = Val}.

make_h3server(Lst, Pid, Port) -> #h3server{lst = Lst, pid = Pid, port = Port}.
h3server_p(X) -> is_record(X, h3server).
h3server_lst(#h3server{lst = Val}) -> Val.
h3server_with_lst(Rec, Val) -> Rec#h3server{lst = Val}.
h3server_pid(#h3server{pid = Val}) -> Val.
h3server_with_pid(Rec, Val) -> Rec#h3server{pid = Val}.
h3server_port(#h3server{port = Val}) -> Val.
h3server_with_port(Rec, Val) -> Rec#h3server{port = Val}.

make_h3client(Conn, CtlSid, Ctl, Host, Qpack) -> #h3client{conn = Conn, ctl_sid = CtlSid, ctl = Ctl, host = Host, qpack = Qpack}.
h3client_p(X) -> is_record(X, h3client).
h3client_conn(#h3client{conn = Val}) -> Val.
h3client_with_conn(Rec, Val) -> Rec#h3client{conn = Val}.
h3client_ctl_sid(#h3client{ctl_sid = Val}) -> Val.
h3client_with_ctl_sid(Rec, Val) -> Rec#h3client{ctl_sid = Val}.
h3client_ctl(#h3client{ctl = Val}) -> Val.
h3client_with_ctl(Rec, Val) -> Rec#h3client{ctl = Val}.
h3client_host(#h3client{host = Val}) -> Val.
h3client_with_host(Rec, Val) -> Rec#h3client{host = Val}.
h3client_qpack(#h3client{qpack = Val}) -> Val.
h3client_with_qpack(Rec, Val) -> Rec#h3client{qpack = Val}.

%% Our SETTINGS: QPACK table capacity & blocked stream cap, 64 KiB field sections, plus one grease pair.
% local
% -spec our_settings(integer(), integer()) -> h3frame().
our_settings(Qcap, Qblocked) ->
    {h3settings, [al_cons(1, Qcap), al_cons(7, Qblocked), al_cons(6, 65536), al_cons(64, 7)]}.

%% Control stream preface: stream type 0x00, SETTINGS, then a reserved frame receivers must skip.
% local
% -spec control_preface(integer(), integer()) -> string().
control_preface(Qcap, Qblocked) ->
    (bytes_byte(0) ++ h3_encode_frame(our_settings(Qcap, Qblocked)) ++ h3_encode_frame({h3unknown, 33, "grease"})).

%% Lowercase ASCII header names (RFC 9114 Section 4.2 requires lowercase field names).
% local
% -spec lower_loop(string(), integer(), list(string())) -> string().
lower_loop(S, I, Acc) ->
    case (I >= al_len(S)) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            C = al_at(S, I),
            lower_loop(
                S,
                al_wrap((I + 1)),
                al_cons(bytes_byte(
                    case ((C >= 65) andalso (C =< 90)) of
                        true -> al_wrap((C + 32));
                        false -> C
                    end
                ), Acc)
            )
    end.

%% Lowercase every header name.
% local
% -spec lower_headers(list({string(), string()}), list({string(), string()})) -> list({string(), string()}).
lower_headers(Hs, Acc) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            lower_headers(
                al_cdr(Hs),
                al_cons(al_cons(lower_loop(al_car(al_car(Hs)), 0, nil), al_cdr(al_car(Hs))), Acc)
            )
    end.

%% True for an RFC 9110 tchar that may appear in an HTTP/3 field name: lowercase letters, digits and
%% !#$%&'*+-.^_`|~ (uppercase is malformed in HTTP/3, RFC 9114 Section 4.2).
% local
% -spec tchar_lower(integer()) -> boolean().
tchar_lower(C) ->
    (((C >= 97) andalso (C =< 122)) orelse
        ((C >= 48) andalso (C =< 57)) orelse
        (C =:= 33) orelse
        (C =:= 35) orelse
        (C =:= 36) orelse
        (C =:= 37) orelse
        (C =:= 38) orelse
        (C =:= 39) orelse
        (C =:= 42) orelse
        (C =:= 43) orelse
        (C =:= 45) orelse
        (C =:= 46) orelse
        (C =:= 94) orelse
        (C =:= 95) orelse
        (C =:= 96) orelse
        (C =:= 124) orelse
        (C =:= 126)).

%% True when s[i..] is non-empty and made only of lowercase tchar bytes (an RFC 9110 token).
% local
% -spec token_lower(string(), integer()) -> boolean().
token_lower(S, I) ->
    case (I >= al_len(S)) of
        true -> (I > 0);
        false -> case al_truthy(tchar_lower(al_at(S, I))) of
            true -> token_lower(S, al_wrap((I + 1)));
            false -> nil
        end
    end.

%% True for any RFC 9110 tchar byte (including uppercase letters, used to validate :method).
% local
% -spec tchar(integer()) -> boolean().
tchar(C) ->
    case ((C >= 65) andalso (C =< 90)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            tchar_lower(C)
    end.

%% True when s[i..] is non-empty and made only of RFC 9110 tchar bytes.
% local
% -spec token_ok(string(), integer()) -> boolean().
token_ok(S, I) ->
    case (I >= al_len(S)) of
        true -> (I > 0);
        false -> case al_truthy(tchar(al_at(S, I))) of
            true -> token_ok(S, al_wrap((I + 1)));
            false -> nil
        end
    end.

%% True for an ASCII letter (A-Z or a-z).
% local
% -spec alpha_p(integer()) -> boolean().
alpha_p(C) ->
    (((C >= 65) andalso (C =< 90)) orelse ((C >= 97) andalso (C =< 122))).

%% True when s[i..] matches RFC 3986 Section 3.1 scheme tail characters (ALPHA / DIGIT / "+" / "-" / ".").
% local
% -spec scheme_tail(string(), integer()) -> boolean().
scheme_tail(S, I) ->
    case (I >= al_len(S)) of
        true -> true;
        false ->
            C = al_at(S, I),
            case (al_truthy(alpha_p(C)) orelse
                ((C >= 48) andalso (C =< 57)) orelse
                (C =:= 43) orelse
                (C =:= 45) orelse
                (C =:= 46)) of
                true -> scheme_tail(S, al_wrap((I + 1)));
                false -> nil
            end
    end.

%% True when s is a valid RFC 3986 URI scheme.
% local
% -spec scheme_ok(string()) -> boolean().
scheme_ok(S) ->
    case (al_len(S) > 0) of
        true ->
            case al_truthy(alpha_p(al_at(S, 0))) of true -> scheme_tail(S, 1); false -> nil end;
        false -> nil
    end.

%% True when s contains ASCII space or horizontal tab.
% local
% -spec has_ws(string()) -> boolean().
has_ws(S) ->
    ((bytes_find_byte(S, 0, 32) >= 0) orelse (bytes_find_byte(S, 0, 9) >= 0)).

%% True when s is a well-formed RFC 9114 Section 4.3.1 :authority or host value (non-empty host[:port]).
% local
% -spec authority_ok(string()) -> boolean().
authority_ok(S) ->
    case (al_len(S) > 0) of true -> http1_lex:valid_host_value_p(S); false -> nil end.

%% True when validated authority a carries an explicit ":port" suffix (RFC 9114 Section 4.4 CONNECT).
% local
% -spec has_port_p(string()) -> boolean().
has_port_p(A) ->
    N = al_len(A),
    case (N =:= 0) of
        true -> nil;
        false -> case (al_at(A, 0) =:= 91) of
            true -> Rb = bytes_find_byte(A, 1, 93),
            ((Rb > 1) andalso (al_wrap((Rb + 2)) < N) andalso (al_at(A, al_wrap((Rb + 1))) =:= 58));
            false -> (bytes_find_byte(A, 0, 58) > 0)
        end
    end.

%% True when n is a valid field name: a lowercase token, or ':' followed by one for pseudo-headers.
% local
% -spec name_ok(string()) -> boolean().
name_ok(N) ->
    case al_truthy(pseudo_p(N)) of
        true -> case (al_len(N) > 1) of true -> token_lower(al_sub(N, 1, al_len(N)), 0); false -> nil end;
        false -> token_lower(N, 0)
    end.

%% True for a byte allowed in a field value: HTAB, SP, VCHAR or obs-text (RFC 9110 Section 5.5).
% local
% -spec value_byte(integer()) -> boolean().
value_byte(B) ->
    ((B =:= 9) orelse ((B >= 32) andalso (B =< 126)) orelse (B >= 128)).

%% True when s[i..] holds only field value bytes.
% local
% -spec value_bytes(string(), integer()) -> boolean().
value_bytes(S, I) ->
    case (I >= al_len(S)) of
        true -> true;
        false -> case al_truthy(value_byte(al_at(S, I))) of
            true -> value_bytes(S, al_wrap((I + 1)));
            false -> nil
        end
    end.

%% True when b is SP or HTAB.
% local
% -spec ows_byte(integer()) -> boolean().
ows_byte(B) ->
    ((B =:= 32) orelse (B =:= 9)).

%% True when s is not a valid field-content sequence: a control byte (NUL, CR, LF and other CTLs, DEL)
%% or leading/trailing SP/HTAB makes the field malformed (RFC 9114 Sections 4.2 and 10.3).
% local
% -spec has_ctl(string()) -> boolean().
has_ctl(S) ->
    case (not al_truthy(value_bytes(S, 0))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_len(S) > 0) of
                true ->
                    case ows_byte(al_at(S, 0)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ows_byte(al_at(S, al_wrap((al_len(S) - 1))))
                    end;
                false -> nil
            end
    end.

%% True when field names are lowercase RFC 9110 tokens, every value is valid field-content and every
%% pseudo-header precedes the regular fields.
% local
% -spec fields_valid(list({string(), string()}), boolean()) -> boolean().
fields_valid(Fs, SeenRegular) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false ->
            N = al_car(al_car(Fs)),
            Pseudo = pseudo_p(N),
            case ((not al_truthy(name_ok(N))) orelse al_truthy(has_ctl(al_cdr(al_car(Fs))))) of
                true -> nil;
                false -> case (al_truthy(Pseudo) andalso al_truthy(SeenRegular)) of
                    true -> nil;
                    false -> fields_valid(
                        al_cdr(Fs),
                        case SeenRegular of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (not al_truthy(Pseudo))
                        end
                    )
                end
            end
    end.

%% True for a pseudo-header field name (leading colon).
% local
% -spec pseudo_p(string()) -> boolean().
pseudo_p(N) ->
    ((al_len(N) > 0) andalso (al_at(N, 0) =:= 58)).

%% True for connection-specific fields that make an HTTP/3 message malformed (RFC 9114 Section 4.2);
%% te is allowed only with the value "trailers".
% local
% -spec conn_specific(string(), string()) -> boolean().
conn_specific(N, V) ->
    ((N =:= "connection") orelse
        (N =:= "keep-alive") orelse
        (N =:= "proxy-connection") orelse
        (N =:= "transfer-encoding") orelse
        (N =:= "upgrade") orelse
        ((N =:= "te") andalso (not (V =:= "trailers")))).

%% True when every pseudo-header is one of allowed and appears once, no connection-specific field is present,
%% and te: trailers appears at most once (RFC 9114 Sections 4.2 and 4.3).
% local
% -spec fields_allowed(list({string(), string()}), list(string()), list(string())) -> boolean().
fields_allowed(Fs, Allowed, Seen) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false ->
            N = al_car(al_car(Fs)),
            case al_truthy(conn_specific(N, al_cdr(al_car(Fs)))) of
                true -> nil;
                false -> case (N =:= "te") of
                    true -> case (not al_null(member("te", Seen))) of
                        true -> nil;
                        false -> fields_allowed(al_cdr(Fs), Allowed, al_cons("te", Seen))
                    end;
                    false -> case al_truthy(pseudo_p(N)) of
                        true -> case (al_null(member(N, Allowed)) orelse (not al_null(member(N, Seen)))) of
                            true -> nil;
                            false -> fields_allowed(al_cdr(Fs), Allowed, al_cons(N, Seen))
                        end;
                        false -> fields_allowed(al_cdr(Fs), Allowed, Seen)
                    end
                end
            end
    end.

%% Number of fields named name.
% local
% -spec count_field(list({string(), string()}), string(), integer()) -> integer().
count_field(Fs, Name, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            count_field(
                al_cdr(Fs),
                Name,
                case (al_car(al_car(Fs)) =:= Name) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% True when :authority and host headers (when present) are valid and consistent (RFC 9114 Section 4.3.1).
% local
% -spec host_authority_ok(list({string(), string()})) -> boolean().
host_authority_ok(Fs) ->
    Ac = count_field(Fs, ":authority", 0),
    Hc = count_field(Fs, "host", 0),
    Au = h3_header_get(Fs, ":authority"),
    Ho = h3_header_get(Fs, "host"),
    case (Hc =< 1) of
        true ->
            case ((Ac =:= 0) orelse al_truthy(authority_ok(Au))) of
                true ->
                    case (Hc =:= 0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(authority_ok(Ho)) of
                                true ->
                                    ((Ac =:= 0) orelse (lower_loop(Au, 0, nil) =:= lower_loop(Ho, 0, nil)));
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when :path is valid for the request scheme and method (RFC 9114 Section 4.3.1).
% local
% -spec path_ok(string(), string(), string()) -> boolean().
path_ok(M, Sc, P) ->
    Sl = lower_loop(Sc, 0, nil),
    ((al_len(P) > 0) andalso
        (not al_truthy(has_ws(P))) andalso
        ((not ((Sl =:= "http") orelse (Sl =:= "https"))) orelse
            (al_at(P, 0) =:= 47) orelse
            ((M =:= "OPTIONS") andalso (P =:= "*")))).

%% True for a well-formed request header section: valid names/values, only request pseudo-headers, each at
%% most once, valid :method token, consistent :authority/host, and :scheme plus :path for every method but CONNECT.
% local
% -spec request_fields_ok(list({string(), string()})) -> boolean().
request_fields_ok(Fs) ->
    M = h3_header_get(Fs, ":method"),
    Sc = h3_header_get(Fs, ":scheme"),
    P = h3_header_get(Fs, ":path"),
    case al_truthy(fields_valid(Fs, nil)) of
        true ->
            case al_truthy(fields_allowed(Fs, [":method", ":scheme", ":authority", ":path"], nil)) of
                true ->
                    case al_truthy(token_ok(M, 0)) of
                        true ->
                            case al_truthy(host_authority_ok(Fs)) of
                                true ->
                                    case (M =:= "CONNECT") of
                                        true ->
                                            case (count_field(Fs, ":scheme", 0) =:= 0) of
                                                true ->
                                                    case (count_field(Fs, ":path", 0) =:= 0) of
                                                        true ->
                                                            case (count_field(Fs, ":authority", 0) =:= 1) of
                                                                true ->
                                                                    has_port_p(h3_header_get(Fs, ":authority"));
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> case al_truthy(scheme_ok(Sc)) of true -> path_ok(M, Sc, P); false -> nil end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True for a well-formed response header section: valid names and exactly one :status pseudo-header.
% local
% -spec response_fields_ok(list({string(), string()})) -> boolean().
response_fields_ok(Fs) ->
    case al_truthy(fields_valid(Fs, nil)) of
        true ->
            case al_truthy(fields_allowed(Fs, [":status"], nil)) of
                true ->
                    (count_field(Fs, ":status", 0) =:= 1);
                false -> nil
            end;
        false -> nil
    end.

%% True when a decoded trailer section is well formed: valid names, no pseudo-headers, no
%% connection-specific fields, and no forbidden framing/routing trailers (RFC 9114 Section 4.1, RFC 9110 Section 6.5.1).
% local
% -spec trailers_fields_ok(list({string(), string()}) | nil) -> boolean().
trailers_fields_ok(Fs) ->
    case (not (Fs =:= nil orelse Fs =:= [])) of
        true ->
            case al_truthy(fields_valid(Fs, nil)) of
                true ->
                    case al_truthy(fields_allowed(Fs, nil, nil)) of
                        true ->
                            ((count_field(Fs, "content-length", 0) =:= 0) andalso
                                (count_field(Fs, "host", 0) =:= 0) andalso
                                (count_field(Fs, "te", 0) =:= 0));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Regular (non-pseudo) fields in order.
% local
% -spec regular_fields(list({string(), string()}), list({string(), string()})) -> list({string(), string()}).
regular_fields(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            regular_fields(
                al_cdr(Fs),
                case al_truthy(pseudo_p(al_car(al_car(Fs)))) of
                    true -> Acc;
                    false -> al_cons(al_car(Fs), Acc)
                end
            )
    end.

%% Split DATA bodies into frames of at most 16 KiB (zero-copy fast path for <= 16 KiB).
% local
% -spec data_frames(string(), integer(), list(h3frame())) -> list(h3frame()).
data_frames(Body, Off, Acc) ->
    case ((Off =:= 0) andalso (al_len(Body) =:= 0)) of
        true -> nil;
        false -> case ((Off =:= 0) andalso (al_len(Body) =< 16384)) of
            true -> [{h3data, Body}];
            false -> case (Off >= al_len(Body)) of
                true -> lists:reverse(Acc);
                false -> E = case (al_wrap((Off + 16384)) < al_len(Body)) of
                    true -> al_wrap((Off + 16384));
                    false -> al_len(Body)
                end,
                data_frames(Body, E, al_cons({h3data, al_sub(Body, Off, E)}, Acc))
            end
        end
    end.

%% Parse a decimal string of 1..18 digits, or -1.
% local
% -spec parse_dec(string(), integer(), integer()) -> integer().
parse_dec(S, I, Acc) ->
    case ((al_len(S) =:= 0) orelse (al_len(S) > 18)) of
        true -> -1;
        false -> case (I >= al_len(S)) of
            true -> Acc;
            false -> case ((al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
                true -> parse_dec(S, al_wrap((I + 1)), al_wrap((al_wrap((Acc * 10)) + al_wrap((al_at(S, I) - 48)))));
                false -> -1
            end
        end
    end.

%% True when content-length appears at most once with a decimal value that (when check) equals the
%% received body length; duplicate, empty or non-numeric values are malformed.
% local
% -spec length_ok(list({string(), string()}), integer(), boolean()) -> boolean().
length_ok(Fields, N, Check) ->
    K = count_field(Fields, "content-length", 0),
    case (K =:= 0) of
        true -> true;
        false -> case (K > 1) of
            true -> nil;
            false -> V = parse_dec(h3_header_get(Fields, "content-length"), 0, 0),
            ((V >= 0) andalso ((not al_truthy(Check)) orelse (V =:= N)))
        end
    end.

%% Parse a three-digit :status value in 100..599, or -1.
% local
% -spec parse_status(string()) -> integer().
parse_status(S) ->
    case (not (al_len(S) =:= 3)) of
        true -> -1;
        false ->
            A = al_wrap((al_at(S, 0) - 48)),
            B = al_wrap((al_at(S, 1) - 48)),
            C = al_wrap((al_at(S, 2) - 48)),
            case ((A < 1) orelse (A > 5) orelse (B < 0) orelse (B > 9) orelse (C < 0) orelse (C > 9)) of
                true -> -1;
                false -> al_wrap((al_wrap((A * 100)) + al_wrap((al_wrap((B * 10)) + C))))
            end
    end.

make_h3parsed(Code, Fields, Status, Body) -> #h3parsed{code = Code, fields = Fields, status = Status, body = Body}.
h3parsed_p(X) -> is_record(X, h3parsed).
h3parsed_code(#h3parsed{code = Val}) -> Val.
h3parsed_with_code(Rec, Val) -> Rec#h3parsed{code = Val}.
h3parsed_fields(#h3parsed{fields = Val}) -> Val.
h3parsed_with_fields(Rec, Val) -> Rec#h3parsed{fields = Val}.
h3parsed_status(#h3parsed{status = Val}) -> Val.
h3parsed_with_status(Rec, Val) -> Rec#h3parsed{status = Val}.
h3parsed_body(#h3parsed{body = Val}) -> Val.
h3parsed_with_body(Rec, Val) -> Rec#h3parsed{body = Val}.

%% Bound work on frames that make no progress on headers or body bytes.
% local
% -spec ignorable_frame_limit() -> integer().
ignorable_frame_limit() ->
    8192.

%% Maximum interim 1xx HEADERS frames accepted on one response stream (matches HTTP/1.1).
% local
% -spec interim_limit() -> integer().
interim_limit() ->
    8.

%% Charge empty DATA and extensions only, after checking for forbidden frame types.
% local
% -spec ignorable_frame(integer(), integer()) -> boolean().
ignorable_frame(Ft, N) ->
    case (Ft =:= 0) of
        true -> (N =:= 0);
        false -> (not (Ft =:= 1))
    end.

%% Connection-level error for a prohibited type or truncated frame header/payload.
% local
% -spec message_frame_error(integer(), boolean(), boolean()) -> integer().
message_frame_error(Ft, Valid, Response) ->
    case (Ft =:= 5) of
        true -> case al_truthy(Response) of
            true -> 264;
            false -> 261
        end;
        false -> case al_truthy(req_forbidden(Ft)) of
            true -> 261;
            false -> case (not al_truthy(Valid)) of
                true -> 262;
                false -> 0
            end
        end
    end.

%% Verify initial headers. A valid interim response has status 1 until final headers arrive.
% local
% -spec message_status(list({string(), string()}), boolean()) -> integer().
message_status(Fs, Response) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> -1;
        false -> case (not al_truthy(Response)) of
            true -> case al_truthy(request_fields_ok(Fs)) of
                true -> 0;
                false -> -1
            end;
            false -> case (not al_truthy(response_fields_ok(Fs))) of
                true -> -1;
                false -> St = parse_status(h3_header_get(Fs, ":status")),
                case ((St < 0) orelse (St =:= 101)) of
                    true -> -1;
                    false -> case (St >= 200) of
                        true -> St;
                        false -> case ((count_field(Fs, "content-length", 0) > 0) orelse
                            (count_field(Fs, "transfer-encoding", 0) > 0)) of
                            true -> -1;
                            false -> 1
                        end
                    end
                end
            end
        end
    end.

%% Static QPACK field-section decoder adapter returning (fields . timed-out).
% local
% -spec decode_static(string()) -> {list({string(), string()}) | nil, boolean()}.
decode_static(Blk) ->
    [qpack_decode_field_section(Blk)].

%% Assemble DATA in an affine, growing buffer, with no per-frame slices or retained list cells.
%% Negative status (-1 malformed, -2 QPACK timeout) still checks frame envelopes but stops collecting payloads.
% local
% !caps: !e
% !unique: Body: !strbuf
% -spec message_loop(string(), integer(), integer(), integer(), boolean(), fun((string()) -> {list({string(), string()}) | nil, boolean()}), list({string(), string()}), integer(), strbuf(), boolean()) -> h3parsed().
message_loop(Wire, Off, Left, Interim, Response, Decode, Fs, St, Body, Trailers) ->
    case (Off =:= al_len(Wire)) of
        true -> make_h3parsed(
            case (St =:= -2) of
                true -> -1;
                false -> 0
            end,
            Fs,
            St,
            case (St < 0) of
                true -> "";
                false -> strbuf_to_str(Body)
            end
        );
        false -> Size = al_len(Wire),
        TypeOk = acr_quic_wire:vlq_ok(Wire, Off, Size),
        Ft = case al_truthy(TypeOk) of
            true -> acr_quic_wire:vlq_at(Wire, Off);
            false -> -1
        end,
        Lo = case al_truthy(TypeOk) of
            true -> al_wrap((Off + acr_quic_wire:vlq_size_at(Wire, Off)));
            false -> Off
        end,
        LenOk = case al_truthy(TypeOk) of true -> acr_quic_wire:vlq_ok(Wire, Lo, Size); false -> nil end,
        P = case al_truthy(LenOk) of
            true -> al_wrap((Lo + acr_quic_wire:vlq_size_at(Wire, Lo)));
            false -> Off
        end,
        N = case al_truthy(LenOk) of
            true -> acr_quic_wire:vlq_at(Wire, Lo);
            false -> 0
        end,
        Rem = case al_truthy(ignorable_frame(Ft, N)) of
            true -> al_wrap((Left - 1));
            false -> Left
        end,
        Err = message_frame_error(
            Ft,
            case al_truthy(LenOk) of true -> (N =< al_wrap((Size - P))); false -> nil end,
            Response
        ),
        End = case (Err =:= 0) of
            true -> al_wrap((P + N));
            false -> P
        end,
        case (Err > 0) of
            true -> make_h3parsed(Err, nil, -1, "");
            false -> case (Rem < 0) of
                true -> make_h3parsed(0, nil, -1, "");
                false -> case (St < 0) of
                    true -> message_loop(Wire, End, Rem, Interim, Response, Decode, nil, St, Body, nil);
                    false -> case (Ft =:= 0) of
                        true -> case ((Fs =:= nil orelse Fs =:= []) orelse al_truthy(Trailers)) of
                            true -> message_loop(Wire, End, Rem, Interim, Response, Decode, nil, -1, Body, nil);
                            false -> case (N =:= 0) of
                                true -> message_loop(Wire, End, Rem, Interim, Response, Decode, Fs, St, Body, nil);
                                false -> message_loop(
                                    Wire,
                                    End,
                                    Rem,
                                    Interim,
                                    Response,
                                    Decode,
                                    Fs,
                                    St,
                                    strbuf_push_slice_bang(Body, Wire, P, End),
                                    nil
                                )
                            end
                        end;
                        false -> case (Ft =:= 1) of
                            true -> case (Fs =:= nil orelse Fs =:= []) of
                                true -> Dec = Decode(al_sub(Wire, P, End)),
                                Fields = al_car(Dec),
                                Status = case al_truthy(al_cdr(Dec)) of
                                    true -> -2;
                                    false -> message_status(Fields, Response)
                                end,
                                case ((Status =:= 1) andalso (Interim >= interim_limit())) of
                                    true -> make_h3parsed(0, nil, -1, "");
                                    false ->
                                        message_loop(
                                            Wire,
                                            End,
                                            Rem,
                                            case (Status =:= 1) of
                                                true -> al_wrap((Interim + 1));
                                                false -> Interim
                                            end,
                                            Response,
                                            Decode,
                                            case ((Status < 0) orelse (Status =:= 1)) of
                                                true -> nil;
                                                false -> Fields
                                            end,
                                            Status,
                                            Body,
                                            nil
                                        )
                                end;
                                false -> case (not al_truthy(Trailers)) of
                                    true -> Dec_1 = Decode(al_sub(Wire, P, End)),
                                    case al_truthy(al_cdr(Dec_1)) of
                                        true -> message_loop(Wire, End, Rem, Interim, Response, Decode, nil, -2, Body, nil);
                                        false -> case al_truthy(trailers_fields_ok(al_car(Dec_1))) of
                                            true -> message_loop(Wire, End, Rem, Interim, Response, Decode, Fs, St, Body, true);
                                            false -> message_loop(Wire, End, Rem, Interim, Response, Decode, nil, -1, Body, nil)
                                        end
                                    end;
                                    false -> message_loop(Wire, End, Rem, Interim, Response, Decode, nil, -1, Body, nil)
                                end
                            end;
                            false -> message_loop(Wire, End, Rem, Interim, Response, Decode, Fs, St, Body, Trailers)
                        end
                    end
                end
            end
        end
    end.

%% Build a validated request, checking content-length against the assembled DATA.
% local
% -spec parsed_request(h3parsed()) -> h3request() | nil.
parsed_request(P) ->
    Fs = h3parsed_fields(P),
    Body = h3parsed_body(P),
    case ((Fs =:= nil orelse Fs =:= []) orelse (not al_truthy(length_ok(Fs, al_len(Body), true)))) of
        true -> nil;
        false ->
            make_h3request(
                h3_header_get(Fs, ":method"),
                h3_header_get(Fs, ":path"),
                h3_header_get(Fs, ":authority"),
                regular_fields(Fs, nil),
                Body
            )
    end.

%% Build a final response; HEAD, 204 and 304 forbid content independently of content-length.
% local
% -spec parsed_response(h3parsed(), boolean()) -> h3response() | nil.
parsed_response(P, Head) ->
    Fs = h3parsed_fields(P),
    Body = h3parsed_body(P),
    St = h3parsed_status(P),
    NoContent = case Head of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((St =:= 204) orelse (St =:= 304))
    end,
    case ((Fs =:= nil orelse Fs =:= []) orelse
        (al_truthy(NoContent) andalso (al_len(Body) > 0)) orelse
        (not al_truthy(length_ok(Fs, al_len(Body), (not al_truthy(NoContent)))))) of
        true -> nil;
        false -> make_h3response(St, regular_fields(Fs, nil), Body)
    end.

%% Parse a complete request with static QPACK, or nil on malformed or excessive framing.
% -spec h3_parse_request(string()) -> h3request() | nil.
h3_parse_request(Wire) ->
    parsed_request(
        message_loop(
            Wire,
            0,
            ignorable_frame_limit(),
            0,
            nil,
            fun decode_static/1,
            nil,
            0,
            strbuf_new(0),
            nil
        )
    ).

%% Parse a complete response with static QPACK, skipping valid interim responses.
% -spec h3_parse_response(string(), boolean()) -> h3response() | nil.
h3_parse_response(Wire, Head) ->
    parsed_response(
        message_loop(
            Wire,
            0,
            ignorable_frame_limit(),
            0,
            true,
            fun decode_static/1,
            nil,
            0,
            strbuf_new(0),
            nil
        ),
        Head
    ).

%% Parse a complete response with a caller-provided QPACK decoder for both headers and trailers.
% !caps: !e
% -spec h3_parse_response_with(string(), boolean(), fun((string()) -> list({string(), string()}) | nil)) -> h3response() | nil.
h3_parse_response_with(Wire, Head, Decode) ->
    parsed_response(
        message_loop(
            Wire,
            0,
            ignorable_frame_limit(),
            0,
            true,
            fun(Blk) -> [Decode(Blk)] end,
            nil,
            0,
            strbuf_new(0),
            nil
        ),
        Head
    ).

%% Drop pseudo-headers, content-length, connection-specific, and invalid/CTL-bearing fields so
%% the library-generated message stays well formed and immune to header injection.
% local
% -spec user_headers(list({string(), string()}), list({string(), string()})) -> list({string(), string()}).
user_headers(Hs, Acc) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            N = al_car(al_car(Hs)),
            V = al_cdr(al_car(Hs)),
            user_headers(
                al_cdr(Hs),
                case (al_truthy(pseudo_p(N)) orelse
                    (not al_truthy(name_ok(N))) orelse
                    al_truthy(has_ctl(V)) orelse
                    (N =:= "content-length") orelse
                    (N =:= "te") orelse
                    al_truthy(conn_specific(N, V))) of
                    true -> Acc;
                    false -> al_cons(al_car(Hs), Acc)
                end
            )
    end.

%% Response header fields for r. A HEAD response sends no content (RFC 9110 8.6): a strict decimal content-length
%% supplied by the handler is the GET length it reports; without one the body length is used when a body was
%% supplied, and content-length is omitted for an empty body.
% local
% -spec response_fields(h3response(), boolean()) -> list({string(), string()}).
response_fields(R, Head) ->
    Body = h3response_body(R),
    St = h3response_status(R),
    Bare = ((St =:= 204) orelse (St =:= 304)),
    Uhs = h3response_headers(R),
    Hcl = case al_truthy(Head) of
        true -> parse_dec(h3_header_get(lower_headers(Uhs, nil), "content-length"), 0, 0);
        false -> -1
    end,
    Cl = case al_truthy(Bare) of
        true -> nil;
        false -> case (Hcl >= 0) of
            true -> [al_cons("content-length", al_str(Hcl))];
            false -> case (al_truthy(Head) andalso (al_len(Body) =:= 0)) of
                true -> nil;
                false -> [al_cons("content-length", al_str(al_len(Body)))]
            end
        end
    end,
    case (Uhs =:= nil orelse Uhs =:= []) of
        true -> al_cons(al_cons(":status", al_str(St)), Cl);
        false -> append([al_cons(":status", al_str(St))], user_headers(lower_headers(Uhs, nil), nil), Cl)
    end.

%% Wire form of a response using a pre-encoded QPACK header block blk.
% local
% -spec response_wire_blk(h3response(), boolean(), string()) -> string().
response_wire_blk(R, Head, Blk) ->
    St = h3response_status(R),
    h3_encode_frames(
        al_cons({h3headers, Blk}, case (al_truthy(Head) orelse (St =:= 204) orelse (St =:= 304)) of
            true -> nil;
            false -> data_frames(h3response_body(R), 0, nil)
        end)
    ).

%% Wire form of a response using static-only QPACK encoding.
% local
% -spec response_wire(h3response(), boolean()) -> string().
response_wire(R, Head) ->
    response_wire_blk(R, Head, qpack_encode_field_section(response_fields(R, Head))).

%% H3 connection error for the first frame that may not appear on a request stream (RFC 9114 Sections
%% 7.1, 7.2): HTTP/2-only types (0x02, 0x06, 0x08, 0x09) and control-only frames (CANCEL_PUSH,
%% SETTINGS, GOAWAY, MAX_PUSH_ID) are H3_FRAME_UNEXPECTED (261), as is a client's PUSH_PROMISE; a
%% server's PUSH_PROMISE is H3_ID_ERROR (264) since push is never enabled, and a frame truncated by the
%% end of the stream is H3_FRAME_ERROR (262). Budget exhaustion is stream-local, so returns 0.
% local
% -spec request_frame_code(string(), integer(), boolean(), integer()) -> integer().
request_frame_code(S, Off, FromServer, Left) ->
    case (Off =:= al_len(S)) of
        true -> 0;
        false ->
            with_vlq_pair(
                t1(l1),
                S,
                Off,
                [begin
                    Ft = case (t1 =:= nil orelse t1 =:= []) of
                        true -> -1;
                        false -> al_car(t1)
                    end,
                    Err = message_frame_error(
                        Ft,
                        ((not (l1 =:= nil orelse l1 =:= [])) andalso (al_car(l1) =< al_wrap((al_len(S) - al_cdr(l1))))),
                        FromServer
                    ),
                    case ((Err > 0) orelse (l1 =:= nil orelse l1 =:= [])) of
                        true -> Err;
                        false -> case (not al_truthy(ignorable_frame(Ft, al_car(l1)))) of
                            true -> request_frame_code(S, al_wrap((al_cdr(l1) + al_car(l1))), FromServer, Left);
                            false -> case (Left =:= 0) of
                                true -> 0;
                                false -> request_frame_code(S, al_wrap((al_cdr(l1) + al_car(l1))), FromServer, al_wrap((Left - 1)))
                            end
                        end
                    end
                end]
            )
    end.

%% Frame types never allowed on a request stream (RFC 9114 Section 7.2): reserved HTTP/2 types, SETTINGS,
%% PUSH_PROMISE, GOAWAY and MAX_PUSH_ID.
% local
% -spec req_forbidden(integer()) -> boolean().
req_forbidden(Ft) ->
    (((Ft >= 2) andalso (Ft =< 9)) orelse (Ft =:= 13)).

%% Test hook: the H3 connection error for a complete request (from-server nil) or response stream, or 0.
% -spec h3_request_frame_check(string(), boolean()) -> integer().
h3_request_frame_check(Wire, FromServer) ->
    request_frame_code(Wire, 0, FromServer, ignorable_frame_limit()).

make_h3scan(Ft, Rem, Data, Hb, Left, Hdrs, Phase) -> #h3scan{ft = Ft, rem_ = Rem, data = Data, hb = Hb, left = Left, hdrs = Hdrs, phase = Phase}.
h3scan_p(X) -> is_record(X, h3scan).
h3scan_ft(#h3scan{ft = Val}) -> Val.
h3scan_with_ft(Rec, Val) -> Rec#h3scan{ft = Val}.
h3scan_rem(#h3scan{rem_ = Val}) -> Val.
h3scan_with_rem(Rec, Val) -> Rec#h3scan{rem_ = Val}.
h3scan_data(#h3scan{data = Val}) -> Val.
h3scan_with_data(Rec, Val) -> Rec#h3scan{data = Val}.
h3scan_hb(#h3scan{hb = Val}) -> Val.
h3scan_with_hb(Rec, Val) -> Rec#h3scan{hb = Val}.
h3scan_left(#h3scan{left = Val}) -> Val.
h3scan_with_left(Rec, Val) -> Rec#h3scan{left = Val}.
h3scan_hdrs(#h3scan{hdrs = Val}) -> Val.
h3scan_with_hdrs(Rec, Val) -> Rec#h3scan{hdrs = Val}.
h3scan_phase(#h3scan{phase = Val}) -> Val.
h3scan_with_phase(Rec, Val) -> Rec#h3scan{phase = Val}.

%% Advance the response byte counter without per-frame allocations. Only a split header needs copying.
% local
% -spec scan_chunk_loop(string(), integer(), integer(), integer(), integer(), string(), integer(), integer(), integer()) -> h3scan().
scan_chunk_loop(S, I, Ft, Rem, N, Hb, Left, Hdrs, Phase) ->
    case ((I >= al_len(S)) orelse (Ft =< -2)) of
        true -> make_h3scan(Ft, Rem, N, Hb, Left, Hdrs, Phase);
        false -> case (Rem > 0) of
            true -> K = case (Rem < al_wrap((al_len(S) - I))) of
                true -> Rem;
                false -> al_wrap((al_len(S) - I))
            end,
            scan_chunk_loop(
                S,
                al_wrap((I + K)),
                Ft,
                al_wrap((Rem - K)),
                case (Ft =:= 0) of
                    true -> al_wrap((N + K));
                    false -> N
                end,
                "",
                Left,
                Hdrs,
                Phase
            );
            false -> Carry = al_len(Hb),
            Start = case (Carry =:= 0) of
                true -> I;
                false -> 0
            end,
            End = case (al_wrap((I + 16)) < al_len(S)) of
                true -> al_wrap((I + 16));
                false -> al_len(S)
            end,
            B = case (Carry =:= 0) of
                true -> S;
                false -> (Hb ++ al_sub(S, I, End))
            end,
            TypeOk = acr_quic_wire:vlq_ok(B, Start, al_len(B)),
            Ty = case al_truthy(TypeOk) of
                true -> acr_quic_wire:vlq_at(B, Start);
                false -> -1
            end,
            Lo = case al_truthy(TypeOk) of
                true -> al_wrap((Start + acr_quic_wire:vlq_size_at(B, Start)));
                false -> Start
            end,
            LenOk = case al_truthy(TypeOk) of true -> acr_quic_wire:vlq_ok(B, Lo, al_len(B)); false -> nil end,
            case (al_truthy(req_forbidden(Ty)) orelse
                ((not al_truthy(LenOk)) andalso (al_wrap((al_len(B) - Lo)) >= 8))) of
                true -> make_h3scan(-2, 0, N, "", Left, Hdrs, Phase);
                false -> case al_truthy(LenOk) of
                    true -> Next = al_wrap((Lo + acr_quic_wire:vlq_size_at(B, Lo))),
                    Size = acr_quic_wire:vlq_at(B, Lo),
                    Slots = case al_truthy(ignorable_frame(Ty, Size)) of
                        true -> al_wrap((Left - 1));
                        false -> Left
                    end,
                    HdrOver = case (Ty =:= 1) of
                        true -> case (Phase =:= 0) of
                            true -> (Hdrs >= al_wrap((interim_limit() + 2)));
                            false -> case (Phase =:= 1) of
                                true -> nil;
                                false -> true
                            end
                        end;
                        false -> case ((Ty =:= 0) andalso (Phase =:= 0)) of
                            true -> (Hdrs > al_wrap((interim_limit() + 1)));
                            false -> nil
                        end
                    end,
                    Nhdrs = case (Ty =:= 1) of
                        true -> al_wrap((Hdrs + 1));
                        false -> Hdrs
                    end,
                    Nphase = case ((Ty =:= 1) andalso (Phase =:= 1)) of
                        true -> 2;
                        false -> case ((Ty =:= 0) andalso (Phase =:= 0) andalso (Hdrs > 0)) of
                            true -> 1;
                            false -> Phase
                        end
                    end,
                    case ((Slots < 0) orelse al_truthy(HdrOver)) of
                        true -> make_h3scan(-3, 0, N, "", 0, Nhdrs, Nphase);
                        false ->
                            scan_chunk_loop(
                                S,
                                case (Carry =:= 0) of
                                    true -> Next;
                                    false -> al_wrap((I + al_wrap((Next - Carry))))
                                end,
                                Ty,
                                Size,
                                N,
                                "",
                                Slots,
                                Nhdrs,
                                Nphase
                            )
                    end;
                    false -> make_h3scan(Ft, 0, N, (Hb ++ al_sub(S, I, al_len(S))), Left, Hdrs, Phase)
                end
            end
        end
    end.

%% Count DATA while receiving, so over-cap responses can be refused before FIN.
% local
% -spec scan_chunk(h3scan(), string(), integer()) -> h3scan().
scan_chunk(Sc, S, I) ->
    scan_chunk_loop(
        S,
        I,
        h3scan_ft(Sc),
        h3scan_rem(Sc),
        h3scan_data(Sc),
        h3scan_hb(Sc),
        h3scan_left(Sc),
        h3scan_hdrs(Sc),
        h3scan_phase(Sc)
    ).

%% Test hook: DATA bytes counted across chunks, -1 for a bad header, or -2 for frame-budget exhaustion.
% -spec h3_scan_data_bytes(list(string())) -> integer().
h3_scan_data_bytes(Chunks) ->
    Sc = scan_all(make_h3scan(-1, 0, 0, "", ignorable_frame_limit(), 0, 0), Chunks),
    Ft = h3scan_ft(Sc),
    case (Ft =:= -3) of
        true -> -2;
        false -> case (Ft =:= -2) of
            true -> -1;
            false -> h3scan_data(Sc)
        end
    end.

%% Scan every chunk in order.
% local
% -spec scan_all(h3scan(), list(string())) -> h3scan().
scan_all(Sc, Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Sc;
        false -> scan_all(scan_chunk(Sc, al_car(Cs), 0), al_cdr(Cs))
    end.

%% Scan a response stream as chunks arrive. Pass FIN or bad framing to the final parser but report the
%% ignorable-frame budget, byte caps (64 MiB raw or cap + 128 KiB) and deadline separately.
% local
% !caps: (!io !actors)
% -spec read_response(acr_quic:quicconn(), integer(), list(string()), integer(), h3scan(), boolean(), integer(), integer()) -> {atom(), string()}.
read_response(C, Sid, Acc, Total, Sc, Fin, Cap, Deadline) ->
    Left = al_wrap(al_div(al_wrap((Deadline - sys_time_ns())), 1000000)),
    Raw = case ((Cap >= 0) andalso (Cap < al_wrap((67108864 - 131072)))) of
        true -> al_wrap((Cap + 131072));
        false -> 67108864
    end,
    case (h3scan_ft(Sc) =:= -3) of
        true -> al_cons('frame-budget', "");
        false -> case ((not (h3scan_ft(Sc) =:= -2)) andalso
            ((Total > Raw) orelse ((Cap >= 0) andalso (h3scan_data(Sc) > Cap)))) of
            true -> al_cons('too-large', "");
            false -> case (al_truthy(Fin) orelse (h3scan_ft(Sc) =:= -2)) of
                true -> al_cons(ok, case al_null(al_cdr(Acc)) of
    true -> al_car(Acc);
    false -> bytes_concat(lists:reverse(Acc))
end);
                false -> case (Left =< 0) of
                    true -> al_cons(timeout, "");
                    false -> R = acr_quic:quic_stream_recv(
                        C,
                        Sid,
                        case (Left < 5000) of
                            true -> Left;
                            false -> 5000
                        end
                    ),
                    case (R =:= nil orelse R =:= []) of
                        true -> al_cons(transport, "");
                        false ->
                            read_response(
                                C,
                                Sid,
                                al_cons(al_car(R), Acc),
                                al_wrap((Total + al_len(al_car(R)))),
                                scan_chunk(Sc, al_car(R), 0),
                                al_cdr(R),
                                Cap,
                                Deadline
                            )
                    end
                end
            end
        end
    end.

%% Abort only this stream, then drain for up to 10 s to return connection credit and collect the stream state.
% local
% !caps: (!io !actors)
% -spec cancel_stream(acr_quic:quicconn(), integer(), integer()) -> boolean().
cancel_stream(C, Sid, Code) ->
    acr_quic:quic_stream_abort(C, Sid, Code),
    spawn(fun() -> al_apply(fun() -> drain_until(C, Sid, al_wrap((sys_time_ns() + 10000000000))) end, nil) end),
    true.

%% Look up setting identifier k in decoded SETTINGS pairs, returning defval when absent.
% local
% -spec setting_val(list({integer(), integer()}), integer(), integer()) -> integer().
setting_val(Ps, K, Defval) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Defval;
        false -> case (al_car(al_car(Ps)) =:= K) of
            true -> al_cdr(al_car(Ps));
            false -> setting_val(al_cdr(Ps), K, Defval)
        end
    end.

make_h3ctlstep(Code, Next, Goaway, Settings, Qcap, Qblk) -> #h3ctlstep{code = Code, next = Next, goaway = Goaway, settings = Settings, qcap = Qcap, qblk = Qblk}.
h3ctlstep_p(X) -> is_record(X, h3ctlstep).
h3ctlstep_code(#h3ctlstep{code = Val}) -> Val.
h3ctlstep_with_code(Rec, Val) -> Rec#h3ctlstep{code = Val}.
h3ctlstep_next(#h3ctlstep{next = Val}) -> Val.
h3ctlstep_with_next(Rec, Val) -> Rec#h3ctlstep{next = Val}.
h3ctlstep_goaway(#h3ctlstep{goaway = Val}) -> Val.
h3ctlstep_with_goaway(Rec, Val) -> Rec#h3ctlstep{goaway = Val}.
h3ctlstep_settings(#h3ctlstep{settings = Val}) -> Val.
h3ctlstep_with_settings(Rec, Val) -> Rec#h3ctlstep{settings = Val}.
h3ctlstep_qcap(#h3ctlstep{qcap = Val}) -> Val.
h3ctlstep_with_qcap(Rec, Val) -> Rec#h3ctlstep{qcap = Val}.
h3ctlstep_qblk(#h3ctlstep{qblk = Val}) -> Val.
h3ctlstep_with_qblk(Rec, Val) -> Rec#h3ctlstep{qblk = Val}.

%% Largest control stream buffer kept while waiting for a frame to complete (64 KiB).
% local
% -spec ctl_buf_max() -> integer().
ctl_buf_max() ->
    65536.

%% H3 error for a complete control frame at off that failed to decode: malformed SETTINGS is
%% H3_SETTINGS_ERROR, other malformed known frames H3_FRAME_ERROR and reserved HTTP/2 or
%% PUSH_PROMISE types H3_FRAME_UNEXPECTED, all preceded by the SETTINGS-first rule.
% local
% -spec bad_ctl_code(string(), integer(), boolean()) -> integer().
bad_ctl_code(Buf, Off, Got) ->
    T1 = acr_quic:quic_vlq_decode(Buf, Off),
    Ft = case (T1 =:= nil orelse T1 =:= []) of
        true -> -1;
        false -> al_car(T1)
    end,
    case (Ft =:= 4) of
        true -> case al_truthy(Got) of
            true -> 261;
            false -> 265
        end;
        false -> case (not al_truthy(Got)) of
            true -> 266;
            false -> case ((Ft =:= 3) orelse (Ft =:= 7) orelse (Ft =:= 13)) of
                true -> 262;
                false -> 261
            end
        end
    end.

%% Declared payload length of the frame at off in buf, or -1 while its header is incomplete.
% local
% -spec declared_len(string(), integer()) -> integer().
declared_len(Buf, Off) ->
    with_vlq_pair(
        t1(l1),
        Buf,
        Off,
        [case (l1 =:= nil orelse l1 =:= []) of
            true -> -1;
            false -> al_car(l1)
        end]
    ).

%% Apply the control stream rules (RFC 9114 Sections 5.2, 6.2.1, 7.2, 9) to the frame at off in buf.
% local
% -spec control_next(string(), integer(), boolean(), boolean(), integer()) -> h3ctlstep().
control_next(Buf, Off, Got, Client, Last) ->
    St = frame_status(Buf, Off),
    case (St < 0) of
        true -> make_h3ctlstep(262, 0, -1, nil, 0, 0);
        false -> case (declared_len(Buf, Off) > ctl_buf_max()) of
            true -> make_h3ctlstep(263, 0, -1, nil, 0, 0);
            false -> case (St =:= 0) of
                true -> case (al_wrap((al_len(Buf) - Off)) > al_wrap((ctl_buf_max() + 16))) of
                    true -> make_h3ctlstep(263, 0, -1, nil, 0, 0);
                    false -> make_h3ctlstep(0, 0, -1, nil, 0, 0)
                end;
                false -> R = frame_at(Buf, Off),
                case (R =:= nil orelse R =:= []) of
                    true -> make_h3ctlstep(bad_ctl_code(Buf, Off, Got), 0, -1, nil, 0, 0);
                    false ->
                        Nx = al_cdr(R),
                        case al_car(R) of
                            {h3settings, Ps} -> case al_truthy(Got) of
                                true -> make_h3ctlstep(261, 0, -1, nil, 0, 0);
                                false -> make_h3ctlstep(1, Nx, -1, true, setting_val(Ps, 1, 0), setting_val(Ps, 7, 0))
                            end;
                            {h3goaway, Id} -> case (not al_truthy(Got)) of
                                true -> make_h3ctlstep(266, 0, -1, nil, 0, 0);
                                false -> case ((al_truthy(Client) andalso (not ((Id band 3) =:= 0))) orelse ((Last >= 0) andalso (Id > Last))) of
                                    true -> make_h3ctlstep(264, 0, -1, nil, 0, 0);
                                    false -> make_h3ctlstep(1, Nx, Id, nil, 0, 0)
                                end
                            end;
                            {h3unknown, _, _} -> case al_truthy(Got) of
                                true -> make_h3ctlstep(1, Nx, -1, nil, 0, 0);
                                false -> make_h3ctlstep(266, 0, -1, nil, 0, 0)
                            end;
                            {h3maxpushid, _} -> case (not al_truthy(Got)) of
                                true -> make_h3ctlstep(266, 0, -1, nil, 0, 0);
                                false -> case al_truthy(Client) of
                                    true -> make_h3ctlstep(261, 0, -1, nil, 0, 0);
                                    false -> make_h3ctlstep(1, Nx, -1, nil, 0, 0)
                                end
                            end;
                            {h3cancelpush, _} -> case al_truthy(Got) of
                                true -> make_h3ctlstep(1, Nx, -1, nil, 0, 0);
                                false -> make_h3ctlstep(266, 0, -1, nil, 0, 0)
                            end;
                            _ -> make_h3ctlstep(
                                case al_truthy(Got) of
                                    true -> 261;
                                    false -> 266
                                end,
                                0,
                                -1,
                                nil,
                                0,
                                0
                            )
                        end
                end
            end
        end
    end.

%% Fold control-next over buf by offset (zero per-frame copies), returning the first H3 error code or 0.
% local
% -spec ctl_check(string(), integer(), boolean(), boolean(), integer()) -> integer().
ctl_check(Buf, Off, Got, Client, Last) ->
    S = control_next(Buf, Off, Got, Client, Last),
    case (h3ctlstep_code(S) =:= 1) of
        true ->
            ctl_check(
                Buf,
                h3ctlstep_next(S),
                case Got of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        h3ctlstep_settings(S)
                end,
                Client,
                case (h3ctlstep_goaway(S) >= 0) of
                    true -> h3ctlstep_goaway(S);
                    false -> Last
                end
            );
        false -> h3ctlstep_code(S)
    end.

%% Test hook: run the control stream rules a server applies to a client's control stream bytes
%% (after the stream type); returns the H3 error code the connection would close with, or 0.
% -spec h3_control_check(string()) -> integer().
h3_control_check(Buf) ->
    ctl_check(Buf, 0, nil, nil, -1).

%% Test hook: the control stream rules a client applies to a server's control stream bytes.
% -spec h3_control_check_client(string()) -> integer().
h3_control_check_client(Buf) ->
    ctl_check(Buf, 0, nil, true, -1).

%% H3 error for a new peer unidirectional stream of type ty given the critical types already seen:
%% push streams and duplicate control/QPACK streams are H3_STREAM_CREATION_ERROR (259), else 0.
% -spec h3_uni_check(list(integer()), integer()) -> integer().
h3_uni_check(Claimed, Ty) ->
    case (Ty =:= 1) of
        true -> 259;
        false -> case (((Ty =:= 0) orelse (Ty =:= 2) orelse (Ty =:= 3)) andalso (not al_null(member(Ty, Claimed)))) of
            true -> 259;
            false -> 0
        end
    end.

%% True while the QUIC connection is still open (a closed or vanished connection ends reads quietly).
% local
% !caps: (!io !actors)
% -spec conn_open(acr_quic:quicconn()) -> boolean().
conn_open(C) ->
    St = acr_quic:quic_stats(C),
    ((not (St =:= nil orelse St =:= [])) andalso (acr_quic:quicstats_state(St) < 2)).

%% A critical stream ended: close with H3_CLOSED_CRITICAL_STREAM unless the connection is already closing.
% local
% !caps: (!io !actors)
% -spec critical_closed(acr_quic:quicconn()) -> atom().
critical_closed(C) ->
    case al_truthy(conn_open(C)) of
        true ->
            acr_quic:quic_close(C, 260, "critical stream closed"),
            error;
        false -> closed
    end.

%% Bytes required before the leading control frame in buf can decode: exact header + payload length
%% once both QUIC varints arrive, -2 if declared length exceeds ctl-buf-max, or -1 on invalid varint.
% local
% -spec ctl_frame_need(string()) -> integer().
ctl_frame_need(Buf) ->
    N = al_len(Buf),
    case (N =:= 0) of
        true -> 2;
        false ->
            T1 = acr_quic:quic_vlq_decode(Buf, 0),
            case (T1 =:= nil orelse T1 =:= []) of
                true ->
                    Ts = al_wrap((1 bsl ((al_at(Buf, 0) bsr 6) band 63))),
                    case (Ts > N) of
                        true -> al_wrap((Ts + 1));
                        false -> -1
                    end;
                false ->
                    P1 = al_cdr(T1),
                    case (P1 >= N) of
                        true -> al_wrap((P1 + 1));
                        false ->
                            L1 = acr_quic:quic_vlq_decode(Buf, P1),
                            case (L1 =:= nil orelse L1 =:= []) of
                                true ->
                                    Ls = al_wrap((1 bsl ((al_at(Buf, P1) bsr 6) band 63))),
                                    case (al_wrap((P1 + Ls)) > N) of
                                        true -> al_wrap((P1 + Ls));
                                        false -> -1
                                    end;
                                false ->
                                    Plen = al_car(L1),
                                    case (Plen > ctl_buf_max()) of
                                        true -> -2;
                                        false -> al_wrap((al_cdr(L1) + Plen))
                                    end
                            end
                    end
            end
    end.

%% Accumulate trickled control-stream chunks in O(1) per arrival without copying until have >= need,
%% then join once and hand the complete frame buffer back to control-loop (prevents O(N^2) buffer copy DoS).
% local
% !caps: (!io !actors)
% -spec control_fill(acr_quic:quicconn(), integer(), list(string()), integer(), integer(), boolean(), pid(), boolean(), integer()) -> atom().
control_fill(C, Sid, Chunks, Have, Need, GotSettings, Owner, Client, Last) ->
    case (Have >= Need) of
        true ->
            Joined = case (Chunks =:= nil orelse Chunks =:= []) of
                true -> "";
                false -> case al_null(al_cdr(Chunks)) of
                    true -> al_car(Chunks);
                    false -> bytes_concat(lists:reverse(Chunks))
                end
            end,
            Need2 = ctl_frame_need(Joined),
            case (Need2 =:= -2) of
                true -> acr_quic:quic_close(C, 263, "control stream error"),
                error;
                false -> case ((Need2 < 0) orelse (Have >= Need2)) of
                    true -> control_loop(C, Sid, Joined, 0, GotSettings, Owner, Client, Last);
                    false -> control_fill(C, Sid, [Joined], Have, Need2, GotSettings, Owner, Client, Last)
                end
            end;
        false ->
            R = acr_quic:quic_stream_recv(C, Sid, 30000),
            case ((R =:= nil orelse R =:= []) orelse al_truthy(al_cdr(R))) of
                true -> critical_closed(C);
                false -> case (al_len(al_car(R)) =:= 0) of
                    true -> control_fill(C, Sid, Chunks, Have, Need, GotSettings, Owner, Client, Last);
                    false -> Ch = al_car(R),
                    control_fill(
                        C,
                        Sid,
                        al_cons(Ch, Chunks),
                        al_wrap((Have + al_len(Ch))),
                        Need,
                        GotSettings,
                        Owner,
                        Client,
                        Last
                    )
                end
            end
    end.

%% Read and act on a peer control stream: SETTINGS first, GOAWAY reported to owner; walks buf by offset
%% and accumulates trickled frames in a chunk list (O(N) copies). Violations close with the H3 error;
%% stream EOF closes with 260.
% local
% !caps: (!io !actors)
% -spec control_loop(acr_quic:quicconn(), integer(), string(), integer(), boolean(), pid(), boolean(), integer()) -> atom().
control_loop(C, Sid, Buf, Off, GotSettings, Owner, Client, Last) ->
    S = control_next(Buf, Off, GotSettings, Client, Last),
    Code = h3ctlstep_code(S),
    case (Code >= 256) of
        true -> acr_quic:quic_close(C, Code, "control stream error"),
        error;
        false -> case (Code =:= 1) of
            true -> case al_truthy(h3ctlstep_settings(S)) of
                true -> (Owner ! {h3peersettings, h3ctlstep_qcap(S), h3ctlstep_qblk(S)});
                false -> nil
            end,
            case (h3ctlstep_goaway(S) >= 0) of
                true -> (Owner ! {h3goawayseen, h3ctlstep_goaway(S)});
                false -> nil
            end,
            control_loop(
                C,
                Sid,
                Buf,
                h3ctlstep_next(S),
                case GotSettings of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        h3ctlstep_settings(S)
                end,
                Owner,
                Client,
                case (h3ctlstep_goaway(S) >= 0) of
                    true -> h3ctlstep_goaway(S);
                    false -> Last
                end
            );
            false -> Rem = case (Off =:= 0) of
                true -> Buf;
                false -> case (Off >= al_len(Buf)) of
                    true -> "";
                    false -> al_sub(Buf, Off, al_len(Buf))
                end
            end,
            Rlen = al_len(Rem),
            Nd0 = ctl_frame_need(Rem),
            case (Nd0 =:= -2) of
                true ->
                    acr_quic:quic_close(C, 263, "control stream error"),
                    error;
                false ->
                    Need = case (Nd0 > Rlen) of
                        true -> Nd0;
                        false -> al_wrap((Rlen + 1))
                    end,
                    control_fill(
                        C,
                        Sid,
                        case (Rlen =:= 0) of
                            true -> nil;
                            false -> [Rem]
                        end,
                        Rlen,
                        Need,
                        GotSettings,
                        Owner,
                        Client,
                        Last
                    )
            end
        end
    end.

%% Discard the rest of an unknown unidirectional stream.
% local
% !caps: (!io !actors)
% -spec drain_loop(acr_quic:quicconn(), integer()) -> atom().
drain_loop(C, Sid) ->
    R = acr_quic:quic_stream_recv(C, Sid, 30000),
    case ((R =:= nil orelse R =:= []) orelse al_truthy(al_cdr(R))) of
        true -> done;
        false -> drain_loop(C, Sid)
    end.

%% Forward QPACK encoder (0x02) or decoder (0x03) stream bytes to owner; closing is H3_CLOSED_CRITICAL_STREAM.
% local
% !caps: (!io !actors)
% -spec qpack_uni_loop(acr_quic:quicconn(), integer(), pid(), boolean(), string()) -> atom().
qpack_uni_loop(C, Sid, Owner, IsEnc, Init) ->
    case (al_len(Init) > 0) of
        true ->
            (Owner ! case al_truthy(IsEnc) of
    true -> {h3qpackencbytes, Init};
    false -> {h3qpackdecbytes, Init}
end);
        false -> nil
    end,
    R = acr_quic:quic_stream_recv(C, Sid, 30000),
    case ((R =:= nil orelse R =:= []) orelse al_truthy(al_cdr(R))) of
        true -> critical_closed(C);
        false -> qpack_uni_loop(C, Sid, Owner, IsEnc, al_car(R))
    end.

%% Ask the connection owner to register a critical stream type; returns the H3 error code (0 = ok,
%% -1 when the owner did not answer).
% local
% !caps: (!io !actors)
% -spec claim_type(pid(), integer()) -> integer().
claim_type(Owner, Ty) ->
    Tag = sys_time_ns(),
    (Owner ! {h3claim, self(), Tag, Ty}),
    receive
        {h3ok, Tg, V} when (Tg =:= Tag) -> V
    after 5000 ->
        -1
    end.

%% Peer unidirectional stream: dispatch on the stream type varint (at most 8 bytes; larger types
%% are unknown and drained); control and QPACK streams are registered with the owner first.
% local
% !caps: (!io !actors)
% -spec uni_stream(acr_quic:quicconn(), integer(), pid(), string(), boolean()) -> atom().
uni_stream(C, Sid, Owner, Buf, Client) ->
    Ty = acr_quic:quic_vlq_decode(Buf, 0),
    case ((Ty =:= nil orelse Ty =:= []) andalso (al_len(Buf) >= 8)) of
        true -> drain_loop(C, Sid);
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> R = acr_quic:quic_stream_recv(C, Sid, 30000),
            case ((R =:= nil orelse R =:= []) orelse (al_truthy(al_cdr(R)) andalso (al_len(al_car(R)) =:= 0))) of
                true -> closed;
                false -> uni_stream(C, Sid, Owner, (Buf ++ al_car(R)), Client)
            end;
            false -> case (al_car(Ty) > 3) of
                true -> drain_loop(C, Sid);
                false -> Code = claim_type(Owner, al_car(Ty)),
                Rest = al_sub(Buf, al_cdr(Ty), al_len(Buf)),
                case (Code < 0) of
                    true -> closed;
                    false -> case (Code > 0) of
                        true -> acr_quic:quic_close(C, Code, "unidirectional stream not allowed"),
                        error;
                        false -> case (al_car(Ty) =:= 0) of
                            true -> control_loop(C, Sid, Rest, 0, nil, Owner, Client, -1);
                            false -> case (al_car(Ty) =:= 2) of
                                true -> qpack_uni_loop(C, Sid, Owner, true, Rest);
                                false -> qpack_uni_loop(C, Sid, Owner, nil, Rest)
                            end
                        end
                    end
                end
            end
        end
    end.

make_h3qpackblk(Reply, Tag, Sid, Blk, Ric) -> #h3qpackblk{reply = Reply, tag = Tag, sid = Sid, blk = Blk, ric = Ric}.
h3qpackblk_p(X) -> is_record(X, h3qpackblk).
h3qpackblk_reply(#h3qpackblk{reply = Val}) -> Val.
h3qpackblk_with_reply(Rec, Val) -> Rec#h3qpackblk{reply = Val}.
h3qpackblk_tag(#h3qpackblk{tag = Val}) -> Val.
h3qpackblk_with_tag(Rec, Val) -> Rec#h3qpackblk{tag = Val}.
h3qpackblk_sid(#h3qpackblk{sid = Val}) -> Val.
h3qpackblk_with_sid(Rec, Val) -> Rec#h3qpackblk{sid = Val}.
h3qpackblk_blk(#h3qpackblk{blk = Val}) -> Val.
h3qpackblk_with_blk(Rec, Val) -> Rec#h3qpackblk{blk = Val}.
h3qpackblk_ric(#h3qpackblk{ric = Val}) -> Val.
h3qpackblk_with_ric(Rec, Val) -> Rec#h3qpackblk{ric = Val}.

make_h3qpackencstate(Tbl, Chunks, Bytes, Need, Err) -> #h3qpackencstate{tbl = Tbl, chunks = Chunks, bytes = Bytes, need = Need, err = Err}.
h3qpackencstate_p(X) -> is_record(X, h3qpackencstate).
h3qpackencstate_tbl(#h3qpackencstate{tbl = Val}) -> Val.
h3qpackencstate_with_tbl(Rec, Val) -> Rec#h3qpackencstate{tbl = Val}.
h3qpackencstate_chunks(#h3qpackencstate{chunks = Val}) -> Val.
h3qpackencstate_with_chunks(Rec, Val) -> Rec#h3qpackencstate{chunks = Val}.
h3qpackencstate_bytes(#h3qpackencstate{bytes = Val}) -> Val.
h3qpackencstate_with_bytes(Rec, Val) -> Rec#h3qpackencstate{bytes = Val}.
h3qpackencstate_need(#h3qpackencstate{need = Val}) -> Val.
h3qpackencstate_with_need(Rec, Val) -> Rec#h3qpackencstate{need = Val}.
h3qpackencstate_err(#h3qpackencstate{err = Val}) -> Val.
h3qpackencstate_with_err(Rec, Val) -> Rec#h3qpackencstate{err = Val}.

make_h3qpackctx(LocalCap, LocalBlk, EncSid, DecSid, DecAcked, EncTbl, DecTbl, EncChunks, EncBytes, EncNeed, DecBuf, Blocked) -> #h3qpackctx{local_cap = LocalCap, local_blk = LocalBlk, enc_sid = EncSid, dec_sid = DecSid, dec_acked = DecAcked, enc_tbl = EncTbl, dec_tbl = DecTbl, enc_chunks = EncChunks, enc_bytes = EncBytes, enc_need = EncNeed, dec_buf = DecBuf, blocked = Blocked}.
h3qpackctx_p(X) -> is_record(X, h3qpackctx).
h3qpackctx_local_cap(#h3qpackctx{local_cap = Val}) -> Val.
h3qpackctx_with_local_cap(Rec, Val) -> Rec#h3qpackctx{local_cap = Val}.
h3qpackctx_local_blk(#h3qpackctx{local_blk = Val}) -> Val.
h3qpackctx_with_local_blk(Rec, Val) -> Rec#h3qpackctx{local_blk = Val}.
h3qpackctx_enc_sid(#h3qpackctx{enc_sid = Val}) -> Val.
h3qpackctx_with_enc_sid(Rec, Val) -> Rec#h3qpackctx{enc_sid = Val}.
h3qpackctx_dec_sid(#h3qpackctx{dec_sid = Val}) -> Val.
h3qpackctx_with_dec_sid(Rec, Val) -> Rec#h3qpackctx{dec_sid = Val}.
h3qpackctx_dec_acked(#h3qpackctx{dec_acked = Val}) -> Val.
h3qpackctx_with_dec_acked(Rec, Val) -> Rec#h3qpackctx{dec_acked = Val}.
h3qpackctx_enc_tbl(#h3qpackctx{enc_tbl = Val}) -> Val.
h3qpackctx_with_enc_tbl(Rec, Val) -> Rec#h3qpackctx{enc_tbl = Val}.
h3qpackctx_dec_tbl(#h3qpackctx{dec_tbl = Val}) -> Val.
h3qpackctx_with_dec_tbl(Rec, Val) -> Rec#h3qpackctx{dec_tbl = Val}.
h3qpackctx_enc_chunks(#h3qpackctx{enc_chunks = Val}) -> Val.
h3qpackctx_with_enc_chunks(Rec, Val) -> Rec#h3qpackctx{enc_chunks = Val}.
h3qpackctx_enc_bytes(#h3qpackctx{enc_bytes = Val}) -> Val.
h3qpackctx_with_enc_bytes(Rec, Val) -> Rec#h3qpackctx{enc_bytes = Val}.
h3qpackctx_enc_need(#h3qpackctx{enc_need = Val}) -> Val.
h3qpackctx_with_enc_need(Rec, Val) -> Rec#h3qpackctx{enc_need = Val}.
h3qpackctx_dec_buf(#h3qpackctx{dec_buf = Val}) -> Val.
h3qpackctx_with_dec_buf(Rec, Val) -> Rec#h3qpackctx{dec_buf = Val}.
h3qpackctx_blocked(#h3qpackctx{blocked = Val}) -> Val.
h3qpackctx_with_blocked(Rec, Val) -> Rec#h3qpackctx{blocked = Val}.

%% Build initial QPACK connection context (enc-tbl stays cap=0 until peer SETTINGS advertises > 0).
% local
% -spec h3_qpack_new(integer(), integer(), integer(), integer()) -> h3qpackctx().
h3_qpack_new(LocalCap, LocalBlk, EncSid, DecSid) ->
    make_h3qpackctx(
        LocalCap,
        LocalBlk,
        EncSid,
        DecSid,
        0,
        acr_h3_qpack:qpack_table_new(0, 0),
        acr_h3_qpack:qpack_table_new(LocalCap, LocalBlk),
        nil,
        0,
        0,
        "",
        nil
    ).

%% Open local QPACK encoder (0x02) and decoder (0x03) uni streams when local-cap > 0; returns (enc . dec).
% local
% !caps: (!io !actors)
% -spec open_qpack_streams(acr_quic:quicconn(), integer()) -> {integer(), integer()}.
open_qpack_streams(C, LocalCap) ->
    case (LocalCap =< 0) of
        true -> al_cons(-1, -1);
        false ->
            Es = acr_quic:quic_open_stream(C, nil),
            Ds = acr_quic:quic_open_stream(C, nil),
            case (Es >= 0) of
                true -> acr_quic:quic_stream_send(C, Es, bytes_byte(2), nil);
                false -> nil
            end,
            case (Ds >= 0) of
                true -> acr_quic:quic_stream_send(C, Ds, bytes_byte(3), nil);
                false -> nil
            end,
            al_cons(Es, Ds)
    end.

%% Apply peer's advertised SETTINGS_QPACK_MAX_TABLE_CAPACITY and SETTINGS_QPACK_BLOCKED_STREAMS,
%% preserving peer-max-cap separately from active eff-cap for RFC 9204 Section 3.2.3 MaxEntries.
% local
% !caps: (!io !actors)
% -spec h3_qpack_on_settings(acr_quic:quicconn(), h3qpackctx(), integer(), integer()) -> h3qpackctx().
h3_qpack_on_settings(C, Qctx, Pcap, Pblk) ->
    Lcap = h3qpackctx_local_cap(Qctx),
    Eff = case ((Lcap =< 0) orelse (Pcap =< 0)) of
        true -> 0;
        false -> case (Lcap < Pcap) of
            true -> Lcap;
            false -> Pcap
        end
    end,
    Es = h3qpackctx_enc_sid(Qctx),
    case ((Eff =< 0) orelse (Es < 0)) of
        true -> Qctx;
        false ->
            T1 = acr_h3_qpack:qpack_table_new_encoder(Pcap, Eff, Pblk),
            case (T1 =:= nil orelse T1 =:= []) of
                true -> Qctx;
                false ->
                    acr_quic:quic_stream_send(C, Es, acr_h3_qpack:qpack_enc_set_cap(Eff), nil),
                    h3qpackctx_with_enc_tbl(Qctx, T1)
            end
    end.

%% Retry blocked QPACK decode waiters after dec-tbl insert-count advances; returns (kept . dec-acked).
% local
% !caps: (!io !actors)
% -spec h3_qpack_unblock(acr_quic:quicconn(), integer(), acr_h3_qpack:qpacktable(), list(h3qpackblk()), list(h3qpackblk()), integer()) -> {list(h3qpackblk()), integer()}.
h3_qpack_unblock(C, DecSid, Dt, Ws, Keep, Dack) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> al_cons(lists:reverse(Keep), Dack);
        false ->
            W = al_car(Ws),
            case (h3qpackblk_ric(W) > acr_h3_qpack:qpacktable_insert_count(Dt)) of
                true -> h3_qpack_unblock(C, DecSid, Dt, al_cdr(Ws), al_cons(W, Keep), Dack);
                false ->
                    R = acr_h3_qpack:qpack_decode_section_dyn(Dt, h3qpackblk_blk(W)),
                    case (acr_h3_qpack:qpackdecres_status(R) =:= 0) of
                        true -> Ric = acr_h3_qpack:qpackdecres_ric(R),
                        Ndack = case ((Ric > 0) andalso (DecSid >= 0)) of
                            true ->
                                acr_quic:quic_stream_send(C, DecSid, acr_h3_qpack:qpack_enc_section_ack(h3qpackblk_sid(W)), nil),
                                case (Ric > Dack) of
                                    true -> Ric;
                                    false -> Dack
                                end;
                            false -> Dack
                        end,
                        (h3qpackblk_reply(W) ! {h3decreply, h3qpackblk_tag(W), acr_h3_qpack:qpackdecres_fields(R), 0}),
                        h3_qpack_unblock(C, DecSid, Dt, al_cdr(Ws), Keep, Ndack);
                        false -> acr_quic:quic_close(C, 512, "QPACK decompression failed"),
                        (h3qpackblk_reply(W) ! {h3decreply, h3qpackblk_tag(W), nil, 512}),
                        h3_qpack_unblock(C, DecSid, Dt, al_cdr(Ws), Keep, Dack)
                    end
            end
    end.

%% Maximum bytes buffered for one incomplete QPACK encoder stream instruction (active cap + header overhead).
% local
% -spec h3_qpack_enc_cap(acr_h3_qpack:qpacktable()) -> integer().
h3_qpack_enc_cap(Dt) ->
    al_wrap((acr_h3_qpack:qpacktable_cap(Dt) + 32)).

%% Store residual encoder stream bytes into an H3QpackEncState, computing the next byte target or error 513.
% local
% -spec h3_qpack_enc_store(acr_h3_qpack:qpacktable(), string()) -> h3qpackencstate().
h3_qpack_enc_store(Dt, Rest) ->
    Rlen = al_len(Rest),
    case (Rlen =:= 0) of
        true -> make_h3qpackencstate(Dt, nil, 0, 0, 0);
        false ->
            Need = acr_h3_qpack:qpack_enc_stream_need(Dt, Rest),
            case ((Need < 0) orelse (Rlen > h3_qpack_enc_cap(Dt))) of
                true -> make_h3qpackencstate(Dt, nil, 0, 0, 513);
                false -> make_h3qpackencstate(Dt, [Rest], Rlen, Need, 0)
            end
    end.

%% Advance the encoder stream chunk accumulator by one incoming chunk without quadratic copying.
% local
% -spec h3_qpack_enc_step(h3qpackencstate(), string()) -> h3qpackencstate().
h3_qpack_enc_step(St, Chunk) ->
    Clen = al_len(Chunk),
    case (h3qpackencstate_err(St) > 0) of
        true -> St;
        false -> case (Clen =:= 0) of
            true -> St;
            false -> Dt0 = h3qpackencstate_tbl(St),
            Prev = h3qpackencstate_chunks(St),
            Chunks1 = al_cons(Chunk, Prev),
            Nbytes = al_wrap((h3qpackencstate_bytes(St) + Clen)),
            Need = h3qpackencstate_need(St),
            case ((Need > 0) andalso (Nbytes < Need)) of
                true ->
                    case (Nbytes > h3_qpack_enc_cap(Dt0)) of
                        true -> make_h3qpackencstate(Dt0, nil, 0, 0, 513);
                        false -> make_h3qpackencstate(Dt0, Chunks1, Nbytes, Need, 0)
                    end;
                false ->
                    Buf = case (Prev =:= nil orelse Prev =:= []) of
                        true -> Chunk;
                        false -> bytes_concat(lists:reverse(Chunks1))
                    end,
                    R = acr_h3_qpack:qpack_apply_encoder_stream(Dt0, Buf),
                    case (acr_h3_qpack:qpackstreamres_err(R) > 0) of
                        true -> make_h3qpackencstate(Dt0, nil, 0, 0, acr_h3_qpack:qpackstreamres_err(R));
                        false -> h3_qpack_enc_store(acr_h3_qpack:qpackstreamres_tbl(R), acr_h3_qpack:qpackstreamres_rest(R))
                    end
            end
        end
    end.

%% Fold chunks through h3-qpack-enc-step, returning (err . (insert-count . chunks-consumed)).
% local
% -spec h3_qpack_enc_check_loop(h3qpackencstate(), list(string()), integer()) -> {integer(), {integer(), integer()}}.
h3_qpack_enc_check_loop(St, Chunks, N) ->
    case (h3qpackencstate_err(St) > 0) of
        true -> [h3qpackencstate_err(St) | al_cons(acr_h3_qpack:qpacktable_insert_count(h3qpackencstate_tbl(St)), N)];
        false -> case (Chunks =:= nil orelse Chunks =:= []) of
            true -> [0 | al_cons(acr_h3_qpack:qpacktable_insert_count(h3qpackencstate_tbl(St)), N)];
            false -> h3_qpack_enc_check_loop(h3_qpack_enc_step(St, al_car(Chunks)), al_cdr(Chunks), al_wrap((N + 1)))
        end
    end.

%% Test hook: feed peer QPACK encoder stream chunks through the linear accumulator with decoder max-cap;
%% returns (err . (insert-count . chunks-consumed)) stopping immediately on error 513.
% -spec h3_qpack_enc_check(integer(), list(string())) -> {integer(), {integer(), integer()}}.
h3_qpack_enc_check(MaxCap, Chunks) ->
    h3_qpack_enc_check_loop(
        make_h3qpackencstate(acr_h3_qpack:qpack_table_new(MaxCap, 16), nil, 0, 0, 0),
        Chunks,
        0
    ).

%% Apply incoming peer QPACK encoder stream bytes (0x02), buffering incomplete chunks linearly in a list,
%% waking unblocked streams, and emitting Insert Count Increment for inserts not covered by Section Ack.
% local
% !caps: (!io !actors)
% -spec h3_qpack_on_enc(acr_quic:quicconn(), h3qpackctx(), string()) -> h3qpackctx().
h3_qpack_on_enc(C, Qctx, Chunk) ->
    Dt0 = h3qpackctx_dec_tbl(Qctx),
    St0 = make_h3qpackencstate(
        Dt0,
        h3qpackctx_enc_chunks(Qctx),
        h3qpackctx_enc_bytes(Qctx),
        h3qpackctx_enc_need(Qctx),
        0
    ),
    St1 = h3_qpack_enc_step(St0, Chunk),
    case (h3qpackencstate_err(St1) > 0) of
        true ->
            acr_quic:quic_close(C, h3qpackencstate_err(St1), "QPACK encoder stream error"),
            h3qpackctx_with_enc_need(h3qpackctx_with_enc_bytes(h3qpackctx_with_enc_chunks(Qctx, nil), 0), 0);
        false ->
            Dt2 = h3qpackencstate_tbl(St1),
            Ds = h3qpackctx_dec_sid(Qctx),
            Dack0 = h3qpackctx_dec_acked(Qctx),
            Nic = acr_h3_qpack:qpacktable_insert_count(Dt2),
            Ub = case (al_null(h3qpackctx_blocked(Qctx)) orelse (Nic =:= acr_h3_qpack:qpacktable_insert_count(Dt0))) of
                true -> al_cons(h3qpackctx_blocked(Qctx), Dack0);
                false -> h3_qpack_unblock(C, Ds, Dt2, h3qpackctx_blocked(Qctx), nil, Dack0)
            end,
            Rem = al_car(Ub),
            Dack1 = al_cdr(Ub),
            Dack2 = case ((Nic > Dack1) andalso (Ds >= 0)) of
                true ->
                    acr_quic:quic_stream_send(C, Ds, acr_h3_qpack:qpack_enc_ic_inc(al_wrap((Nic - Dack1))), nil),
                    Nic;
                false -> Dack1
            end,
            h3qpackctx_with_dec_acked(
                h3qpackctx_with_blocked(
                    h3qpackctx_with_enc_need(
                        h3qpackctx_with_enc_bytes(
                            h3qpackctx_with_enc_chunks(h3qpackctx_with_dec_tbl(Qctx, Dt2), h3qpackencstate_chunks(St1)),
                            h3qpackencstate_bytes(St1)
                        ),
                        h3qpackencstate_need(St1)
                    ),
                    Rem
                ),
                Dack2
            )
    end.

%% Apply incoming peer QPACK decoder stream bytes (0x03).
% local
% !caps: (!io !actors)
% -spec h3_qpack_on_dec(acr_quic:quicconn(), h3qpackctx(), string()) -> h3qpackctx().
h3_qpack_on_dec(C, Qctx, Chunk) ->
    Buf = case (al_len(h3qpackctx_dec_buf(Qctx)) =:= 0) of
        true -> Chunk;
        false -> (h3qpackctx_dec_buf(Qctx) ++ Chunk)
    end,
    R = acr_h3_qpack:qpack_apply_decoder_stream(h3qpackctx_enc_tbl(Qctx), Buf),
    case (acr_h3_qpack:qpackstreamres_err(R) > 0) of
        true ->
            acr_quic:quic_close(C, acr_h3_qpack:qpackstreamres_err(R), "QPACK decoder stream error"),
            Qctx;
        false ->
            h3qpackctx_with_dec_buf(
                h3qpackctx_with_enc_tbl(Qctx, acr_h3_qpack:qpackstreamres_tbl(R)),
                acr_h3_qpack:qpackstreamres_rest(R)
            )
    end.

%% Partition blocked waiters removing entries for sid; returns (kept . removed-any).
% local
% -spec drop_blocked_sid(list(h3qpackblk()), integer(), list(h3qpackblk()), boolean()) -> {list(h3qpackblk()), boolean()}.
drop_blocked_sid(Ws, Sid, Keep, Hit) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> al_cons(lists:reverse(Keep), Hit);
        false -> case (h3qpackblk_sid(al_car(Ws)) =:= Sid) of
            true -> drop_blocked_sid(al_cdr(Ws), Sid, Keep, true);
            false -> drop_blocked_sid(al_cdr(Ws), Sid, al_cons(al_car(Ws), Keep), Hit)
        end
    end.

%% Release any blocked QPACK decoder entry for stream sid and emit RFC 9204 Section 4.4.2
%% Stream Cancellation whenever QPACK dynamic table decoding is active.
% local
% !caps: (!io !actors)
% -spec h3_qpack_cancel_sid(acr_quic:quicconn(), h3qpackctx(), integer()) -> h3qpackctx().
h3_qpack_cancel_sid(C, Qctx, Sid) ->
    Ds = h3qpackctx_dec_sid(Qctx),
    Active = ((Sid >= 0) andalso
        (Ds >= 0) andalso
        (acr_h3_qpack:qpacktable_max_cap(h3qpackctx_dec_tbl(Qctx)) > 0)),
    R = case al_null(h3qpackctx_blocked(Qctx)) of
        true -> [nil];
        false -> drop_blocked_sid(h3qpackctx_blocked(Qctx), Sid, nil, nil)
    end,
    case al_truthy(Active) of
        true -> acr_quic:quic_stream_send(C, Ds, acr_h3_qpack:qpack_enc_stream_cancel(Sid), nil);
        false -> nil
    end,
    case al_truthy(al_cdr(R)) of
        true -> h3qpackctx_with_blocked(Qctx, al_car(R));
        false -> Qctx
    end.

%% Encode outbound fields for stream sid via dynamic table, transmitting encoder stream instructions first.
% local
% !caps: (!io !actors)
% -spec h3_qpack_do_enc(acr_quic:quicconn(), h3qpackctx(), pid(), integer(), integer(), list({string(), string()})) -> h3qpackctx().
h3_qpack_do_enc(C, Qctx, Reply, Tag, Sid, Fields) ->
    R = acr_h3_qpack:qpack_encode_section_stream(h3qpackctx_enc_tbl(Qctx), Sid, Fields, true),
    Insts = acr_h3_qpack:qpackencres_enc_insts(R),
    case ((al_len(Insts) > 0) andalso (h3qpackctx_enc_sid(Qctx) >= 0)) of
        true -> acr_quic:quic_stream_send(C, h3qpackctx_enc_sid(Qctx), Insts, nil);
        false -> nil
    end,
    (Reply ! {h3encreply, Tag, acr_h3_qpack:qpackencres_block(R)}),
    h3qpackctx_with_enc_tbl(Qctx, acr_h3_qpack:qpackencres_tbl(R)).

%% Decode an inbound HEADERS block via dynamic table, enforcing 64 KiB blocked cap & SETTINGS_QPACK_BLOCKED_STREAMS.
% local
% !caps: (!io !actors)
% -spec h3_qpack_do_dec(acr_quic:quicconn(), h3qpackctx(), pid(), integer(), integer(), string()) -> h3qpackctx().
h3_qpack_do_dec(C, Qctx, Reply, Tag, Sid, Blk) ->
    case (al_len(Blk) > 65536) of
        true ->
            acr_quic:quic_close(C, 512, "QPACK field section exceeds 64 KiB cap"),
            (Reply ! {h3decreply, Tag, nil, 512}),
            Qctx;
        false ->
            R = acr_h3_qpack:qpack_decode_section_dyn(h3qpackctx_dec_tbl(Qctx), Blk),
            case (acr_h3_qpack:qpackdecres_status(R) =:= 0) of
                true -> Ric = acr_h3_qpack:qpackdecres_ric(R),
                Ds = h3qpackctx_dec_sid(Qctx),
                Dack = h3qpackctx_dec_acked(Qctx),
                Ndack = case ((Ric > 0) andalso (Ds >= 0)) of
                    true ->
                        acr_quic:quic_stream_send(C, Ds, acr_h3_qpack:qpack_enc_section_ack(Sid), nil),
                        case (Ric > Dack) of
                            true -> Ric;
                            false -> Dack
                        end;
                    false -> Dack
                end,
                (Reply ! {h3decreply, Tag, acr_h3_qpack:qpackdecres_fields(R), 0}),
                case (Ndack =:= Dack) of
                    true -> Qctx;
                    false -> h3qpackctx_with_dec_acked(Qctx, Ndack)
                end;
                false -> case (acr_h3_qpack:qpackdecres_status(R) =:= 1) of
                    true -> case (al_len(h3qpackctx_blocked(Qctx)) >= h3qpackctx_local_blk(Qctx)) of
                        true ->
                            acr_quic:quic_close(C, 512, "QPACK blocked streams exceeded"),
                            (Reply ! {h3decreply, Tag, nil, 512}),
                            Qctx;
                        false ->
                            h3qpackctx_with_blocked(
                                Qctx,
                                (h3qpackctx_blocked(Qctx) ++ [make_h3qpackblk(Reply, Tag, Sid, Blk, acr_h3_qpack:qpackdecres_ric(R))])
                            )
                    end;
                    false -> acr_quic:quic_close(C, 512, "QPACK decompression failed"),
                    (Reply ! {h3decreply, Tag, nil, 512}),
                    Qctx
                end
            end
    end.

%% RPC helper: encode fields for stream sid via owner's QPACK encoder stream; returns nil on 5 s timeout.
% local
% !caps: (!io !actors)
% -spec qpack_rpc_enc_opt(pid(), integer(), list({string(), string()})) -> string() | nil.
qpack_rpc_enc_opt(Owner, Sid, Fields) ->
    Tag = sys_time_ns(),
    (Owner ! {h3qpackencreq, self(), Tag, Sid, Fields}),
    receive
        {h3encreply, Tg, Blk} when (Tg =:= Tag) -> Blk
    after 5000 ->
        nil
    end.

%% RPC helper: encode fields for stream sid via owner's QPACK encoder stream, falling back to static encoding on timeout.
% local
% !caps: (!io !actors)
% -spec qpack_rpc_enc(pid(), integer(), list({string(), string()})) -> string().
qpack_rpc_enc(Owner, Sid, Fields) ->
    Blk = qpack_rpc_enc_opt(Owner, Sid, Fields),
    case (Blk =:= nil orelse Blk =:= []) of
        true -> qpack_encode_field_section(Fields);
        false -> Blk
    end.

%% RPC helper: decode HEADERS block via owner's QPACK decoder table, canceling blocked slot on timeout. Returns
%% (fields . timed-out); waits at most 5 s and uses ceiling ms up to dl (absolute sys-time-ns, 0 for none) so a
%% sub-millisecond remaining window never truncates to 0 and deadline aborts are always classified as 'timeout.
% local
% !caps: (!io !actors)
% -spec qpack_rpc_dec(pid(), integer(), string(), integer()) -> {list({string(), string()}) | nil, boolean()}.
qpack_rpc_dec(Owner, Sid, Blk, Dl) ->
    Tag = sys_time_ns(),
    RemNs = case (Dl =< 0) of
        true -> 5000000000;
        false -> al_wrap((Dl - Tag))
    end,
    Wait = case (RemNs =< 0) of
        true -> 0;
        false -> case (RemNs >= 5000000000) of
            true -> 5000;
            false -> al_wrap(al_div(al_wrap((RemNs + 999999)), 1000000))
        end
    end,
    case (Wait =< 0) of
        true -> al_cons(nil, true);
        false ->
            (Owner ! {h3qpackdecreq, self(), Tag, Sid, Blk}),
            receive
                {h3decreply, Tg, Fs, _} when (Tg =:= Tag) -> [Fs]
            after Wait ->
                (Owner ! {h3qpackcancel, Sid}),
                al_cons(nil, true)
            end
    end.

%% Largest request (frames as received) one stream may buffer before it is refused (16 MiB).
% local
% -spec max_request_bytes() -> integer().
max_request_bytes() ->
    16777216.

%% Default request-body bytes one server connection may buffer across all of its unfinished request
%% streams (16 MiB, the acr_h2 per-connection cap; acr-h3-start-opts sets another); without it a single peer
%% could pin up to 100 streams x 16 MiB, since QUIC keeps granting credit while each stream's reader consumes.
% local
% -spec conn_body_budget() -> integer().
conn_body_budget() ->
    16777216.

%% Bytes each request stream buffers before charging the connection budget, and the reservation step
%% after that, so requests up to 64 KiB never message the connection actor.
% local
% -spec body_quantum() -> integer().
body_quantum() ->
    65536.

%% Ask the connection actor to reserve n more buffered request bytes for this stream; nil when the
%% connection budget is exhausted or the actor does not answer.
% local
% !caps: (!io !actors)
% -spec reserve(pid(), integer()) -> boolean().
reserve(Owner, N) ->
    Tag = sys_time_ns(),
    (Owner ! {h3charge, self(), Tag, N}),
    receive
        {h3ok, Tg, V} when (Tg =:= Tag) -> (V =:= 1)
    after 5000 ->
        nil
    end.

make_h3body(Wire, Held, Refused) -> #h3body{wire = Wire, held = Held, refused = Refused}.
h3body_p(X) -> is_record(X, h3body).
h3body_wire(#h3body{wire = Val}) -> Val.
h3body_with_wire(Rec, Val) -> Rec#h3body{wire = Val}.
h3body_held(#h3body{held = Val}) -> Val.
h3body_with_held(Rec, Val) -> Rec#h3body{held = Val}.
h3body_refused(#h3body{refused = Val}) -> Val.
h3body_with_refused(Rec, Val) -> Rec#h3body{refused = Val}.

%% Server read-to-fin: past the free first quantum, buffered bytes are reserved from the connection
%% budget one quantum at a time, and a refusal stops buffering at once.
% local
% !caps: (!io !actors)
% -spec read_request(acr_quic:quicconn(), integer(), pid(), list(string()), integer(), integer(), integer()) -> h3body().
read_request(C, Sid, Owner, Acc, Total, Held, Deadline) ->
    Left = al_wrap(al_div(al_wrap((Deadline - sys_time_ns())), 1000000)),
    case (Left =< 0) of
        true -> make_h3body(nil, Held, nil);
        false ->
            R = acr_quic:quic_stream_recv(
                C,
                Sid,
                case (Left < 5000) of
                    true -> Left;
                    false -> 5000
                end
            ),
            case (R =:= nil orelse R =:= []) of
                true -> make_h3body(nil, Held, nil);
                false ->
                    N = al_wrap((Total + al_len(al_car(R)))),
                    Need = al_wrap((N - al_wrap((body_quantum() + Held)))),
                    Grant = case (Need =< 0) of
                        true -> 0;
                        false -> al_wrap((body_quantum() * al_wrap(al_div(al_wrap((Need + al_wrap((body_quantum() - 1)))), body_quantum()))))
                    end,
                    case (N > max_request_bytes()) of
                        true -> make_h3body(nil, Held, nil);
                        false -> case ((Grant > 0) andalso (not al_truthy(reserve(Owner, Grant)))) of
                            true -> make_h3body(nil, Held, true);
                            false -> case al_truthy(al_cdr(R)) of
                                true -> make_h3body(
                                    case (Acc =:= nil orelse Acc =:= []) of
                                        true -> al_car(R);
                                        false -> bytes_concat(lists:reverse(al_cons(al_car(R), Acc)))
                                    end,
                                    al_wrap((Held + Grant)),
                                    nil
                                );
                                false -> read_request(C, Sid, Owner, al_cons(al_car(R), Acc), N, al_wrap((Held + Grant)), Deadline)
                            end
                        end
                    end
            end
    end.

%% Discard the rest of a refused request stream until FIN, reset or the deadline: without
%% STOP_SENDING the peer keeps sending, and only reading returns that flow-control credit.
% local
% !caps: (!io !actors)
% -spec drain_until(acr_quic:quicconn(), integer(), integer()) -> atom().
drain_until(C, Sid, Deadline) ->
    Left = al_wrap(al_div(al_wrap((Deadline - sys_time_ns())), 1000000)),
    case (Left =< 0) of
        true -> drained;
        false ->
            R = acr_quic:quic_stream_recv(
                C,
                Sid,
                case (Left < 5000) of
                    true -> Left;
                    false -> 5000
                end
            ),
            case ((R =:= nil orelse R =:= []) orelse al_truthy(al_cdr(R))) of
                true -> drained;
                false -> drain_until(C, Sid, Deadline)
            end
    end.

%% Parse a stream with optional dynamic QPACK, using the same bounded frame walk in both modes. Dynamic decodes
%% (each interim response, the final response and its trailers) share the deadline dl (absolute sys-time-ns, 0 for none).
% local
% !caps: (!io !actors)
% -spec parse_message_opt(string(), integer(), pid(), boolean(), boolean(), integer()) -> h3parsed().
parse_message_opt(Wire, Sid, Owner, Response, QpackOn, Dl) ->
    case al_truthy(QpackOn) of
        true ->
            message_loop(
                Wire,
                0,
                ignorable_frame_limit(),
                0,
                Response,
                fun(Blk) -> qpack_rpc_dec(Owner, Sid, Blk, Dl) end,
                nil,
                0,
                strbuf_new(0),
                nil
            );
        false ->
            message_loop(
                Wire,
                0,
                ignorable_frame_limit(),
                0,
                Response,
                fun decode_static/1,
                nil,
                0,
                strbuf_new(0),
                nil
            )
    end.

%% Stand-in QPACK owner for h3-qpack-parse-probe: answers each decode request with the static decoding after
%% delay-ms, and answers H3QpackStats with the number of decode requests it answered, then exits.
% local
% !caps: (!actors)
% -spec probe_owner_loop(integer(), integer()) -> boolean().
probe_owner_loop(DelayMs, N) ->
    receive
        {h3qpackdecreq, R, Tag, _, Blk} -> receive
        after DelayMs ->
            nil
        end,
        (R ! {h3decreply, Tag, qpack_decode_field_section(Blk), 0}),
        probe_owner_loop(DelayMs, al_wrap((N + 1)));
        {h3qpackstats, R_1, Tag_1} -> (R_1 ! {h3pair, Tag_1, N, 0}),
        true;
        {h3qpackcancel, _} -> probe_owner_loop(DelayMs, N)
    after 30000 ->
        true
    end.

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

%% Clamp a non-negative timeout in ms to [0, 86400000] so ms->ns conversion never overflows 61-bit fixnums.
% local
% -spec h3_clamp_ms(integer()) -> integer().
h3_clamp_ms(Ms) ->
    case (Ms =< 0) of
        true -> 0;
        false -> case (Ms > 86400000) of
            true -> 86400000;
            false -> Ms
        end
    end.

%% Clamp a positive microsecond deadline to [1, 86400000000] so us->ns conversion never overflows 61-bit fixnums.
% local
% -spec h3_clamp_us(integer()) -> integer().
h3_clamp_us(Us) ->
    case (Us > 86400000000) of
        true -> 86400000000;
        false -> Us
    end.

%% Test hook: parse a response stream through the dynamic-QPACK decode path against a stand-in owner that answers
%% every field section after delay-ms, under a deadline dl-us microseconds from now (0 for none); returns
%% (Result H3Response sym . decodes answered), matching finish-response's 'timeout vs 'invalid-response classification.
% !caps: (!io !actors)
% -spec h3_qpack_parse_probe(string(), integer(), integer()) -> {result:result(h3response(), atom()), integer()}.
h3_qpack_parse_probe(Wire, DelayMs, DlUs) ->
    Owner = spawn(fun() -> al_apply(fun() -> probe_owner_loop(DelayMs, 0) end, nil) end),
    Dl = case (DlUs =< 0) of
        true -> 0;
        false -> al_wrap((sys_time_ns() + al_wrap((h3_clamp_us(DlUs) * 1000))))
    end,
    Parsed = parse_message_opt(Wire, 0, Owner, true, true, Dl),
    Code = h3parsed_code(Parsed),
    Pr = parsed_response(Parsed, nil),
    Res = case (Code > 0) of
        true -> result:err('invalid-response');
        false -> case (not (Pr =:= nil orelse Pr =:= [])) of
            true -> result:ok(Pr);
            false -> case (Code < 0) of
                true -> result:err(timeout);
                false -> result:err('invalid-response')
            end
        end
    end,
    Tag = sys_time_ns(),
    (Owner ! {h3qpackstats, self(), Tag}),
    al_cons(Res, receive
    {h3pair, Tg, N, _} when (Tg =:= Tag) -> N
after 30000 ->
    -1
end).

%% Serve one HTTP/3 request stream: consume pre-delivered bytes (or read within the connection budget),
%% release any reservation, run the handler and write the response with FIN asynchronously.
%% Skips the deadline clock read on the fast path where the complete request arrived in init.
% local
% !caps: (!io !actors !e)
% -spec request_actor(acr_quic:quicconn(), integer(), pid(), fun((h3request()) -> h3response()), boolean(), string(), boolean()) -> boolean().
request_actor(C, Sid, Owner, Handler, QpackOn, Init, InitFin) ->
    Ilen = al_len(Init),
    Fast = case al_truthy(InitFin) of true -> (Ilen =< body_quantum()); false -> nil end,
    Deadline = case al_truthy(Fast) of
        true -> 0;
        false -> al_wrap((sys_time_ns() + 30000000000))
    end,
    Rd = case al_truthy(Fast) of
        true -> make_h3body(Init, 0, nil);
        false -> case (Ilen > 0) of
            true -> Need = al_wrap((Ilen - body_quantum())),
            Grant = case (Need =< 0) of
                true -> 0;
                false -> al_wrap((body_quantum() * al_wrap(al_div(al_wrap((Need + al_wrap((body_quantum() - 1)))), body_quantum()))))
            end,
            case (Ilen > max_request_bytes()) of
                true -> make_h3body(nil, 0, nil);
                false -> case ((Grant > 0) andalso (not al_truthy(reserve(Owner, Grant)))) of
                    true -> make_h3body(nil, 0, true);
                    false -> case al_truthy(InitFin) of
                        true -> make_h3body(Init, Grant, nil);
                        false -> read_request(C, Sid, Owner, [Init], Ilen, Grant, Deadline)
                    end
                end
            end;
            false -> read_request(C, Sid, Owner, nil, 0, 0, Deadline)
        end
    end,
    Wire = h3body_wire(Rd),
    Parsed = case (Wire =:= nil orelse Wire =:= []) of
        true -> make_h3parsed(0, nil, -1, "");
        false -> parse_message_opt(Wire, Sid, Owner, nil, QpackOn, Deadline)
    end,
    Code = h3parsed_code(Parsed),
    Req = parsed_request(Parsed),
    _Rel = case (h3body_held(Rd) > 0) of
        true -> (Owner ! {h3charge, self(), 0, al_wrap((0 - h3body_held(Rd)))});
        false -> nil
    end,
    case (Code > 0) of
        true -> acr_quic:quic_close(C, Code, "frame not allowed on request stream"),
        nil;
        false -> case (Req =:= nil orelse Req =:= []) of
            true -> case al_truthy(QpackOn) of
                true -> (Owner ! {h3qpackcancel, Sid});
                false -> nil
            end,
            acr_quic:quic_stream_reset(
                C,
                Sid,
                case al_truthy(h3body_refused(Rd)) of
                    true -> 263;
                    false -> 270
                end
            ),
            case (Wire =:= nil orelse Wire =:= []) of
                true ->
                    drain_until(
                        C,
                        Sid,
                        case (Deadline =:= 0) of
                            true -> al_wrap((sys_time_ns() + 30000000000));
                            false -> Deadline
                        end
                    );
                false -> nil
            end,
            nil;
            false -> Resp = Handler(Req),
            Head = (h3request_method(Req) =:= "HEAD"),
            EncBlk = case al_truthy(QpackOn) of
                true -> qpack_rpc_enc_opt(Owner, Sid, response_fields(Resp, Head));
                false -> nil
            end,
            EncOk = ((not al_truthy(QpackOn)) orelse (not (EncBlk =:= nil orelse EncBlk =:= []))),
            Out = case al_truthy(QpackOn) of
                true ->
                    response_wire_blk(
                        Resp,
                        Head,
                        case (EncBlk =:= nil orelse EncBlk =:= []) of
                            true -> qpack_encode_field_section(response_fields(Resp, Head));
                            false -> EncBlk
                        end
                    );
                false -> response_wire(Resp, Head)
            end,
            acr_quic:quic_stream_send_async(C, Sid, Out, true),
            case al_truthy(Fast) of
                true ->
                    case al_truthy(EncOk) of
                        true ->
                            ((h3response_status(Resp) < 500) andalso (al_len(Out) =< 16384));
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Wait for the connection actor's pool verdict after H3WkDone, draining any stray messages left
%% behind by the handler or late RPC replies so the next request sees a clean mailbox.
% local
% !caps: (!io !actors)
% -spec worker_verdict(pid(), integer(), integer()) -> boolean().
worker_verdict(Owner, DeadlineNs, RemMs) ->
    case (RemMs =< 0) of
        true -> nil;
        false ->
            receive
                {h3wkpooled} -> true;
                {h3wkstop} -> nil;
                [down, P, _] when (P =:= Owner) -> nil;
                _ -> worker_verdict(Owner, DeadlineNs, al_wrap(al_div(al_wrap((DeadlineNs - sys_time_ns())), 1000000)))
            after RemMs ->
                nil
            end
    end.

%% Pooled per-connection HTTP/3 request worker: serves small requests repeatedly without per-stream spawn/monitor.
%% Waits for the owner's pool verdict after each reusable request to drain stray mailbox messages before reuse.
% local
% !caps: (!io !actors !e)
% -spec request_worker_loop(acr_quic:quicconn(), pid(), fun((h3request()) -> h3response())) -> atom().
request_worker_loop(C, Owner, Handler) ->
    receive
        {h3wkrun, Sid, Qon, Init, Fin} -> Reuse = request_actor(C, Sid, Owner, Handler, Qon, Init, Fin),
        Me = self(),
        (Owner ! {h3wkdone, Me, Sid, Reuse}),
        case (al_truthy(Reuse) andalso
            al_truthy(worker_verdict(Owner, al_wrap((sys_time_ns() + 10000000000)), 10000))) of
            true -> request_worker_loop(C, Owner, Handler);
            false -> retired
        end;
        {h3wkstop} -> stopped;
        [down, P, _] when (P =:= Owner) -> orphaned;
        _ -> request_worker_loop(C, Owner, Handler)
    end.

%% Send H3WkStop to every idle worker in ws.
% local
% !caps: !actors
% -spec stop_idle_workers(list(pid())) -> boolean().
stop_idle_workers(Ws) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> true;
        false ->
            (al_car(Ws) ! {h3wkstop}),
            stop_idle_workers(al_cdr(Ws))
    end.

%% Remove worker p from an idle worker list.
% local
% -spec drop_idle_worker(list(pid()), pid(), list(pid())) -> list(pid()).
drop_idle_worker(Ws, P, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ws) =:= P) of
            true -> drop_idle_worker(al_cdr(Ws), P, Acc);
            false -> drop_idle_worker(al_cdr(Ws), P, al_cons(al_car(Ws), Acc))
        end
    end.

make_h3budget(Cap, Held, Charged) -> #h3budget{cap = Cap, held = Held, charged = Charged}.
h3budget_p(X) -> is_record(X, h3budget).
h3budget_cap(#h3budget{cap = Val}) -> Val.
h3budget_with_cap(Rec, Val) -> Rec#h3budget{cap = Val}.
h3budget_held(#h3budget{held = Val}) -> Val.
h3budget_with_held(Rec, Val) -> Rec#h3budget{held = Val}.
h3budget_charged(#h3budget{charged = Val}) -> Val.
h3budget_with_charged(Rec, Val) -> Rec#h3budget{charged = Val}.

%% Apply one H3Charge of n bytes from requester r (n <= 0 releases at most what r holds): returns
%% (reply . budget), reply 1 when granted and 0 when the cap would be exceeded.
% local
% -spec budget_step(h3budget(), pid(), integer()) -> {integer(), h3budget()}.
budget_step(B, R, N) ->
    Charged = h3budget_charged(B),
    Held = h3budget_held(B),
    Cap = h3budget_cap(B),
    Have = al_map_get_or(Charged, R, 0),
    D = case (N > 0) of
        true -> case ((Held =< Cap) andalso (N =< al_wrap((Cap - Held)))) of
            true -> N;
            false -> 0
        end;
        false -> case (N < al_wrap((0 - Have))) of
            true -> al_wrap((0 - Have));
            false -> N
        end
    end,
    Left = al_wrap((Have + D)),
    al_cons(case ((N =< 0) orelse (D > 0)) of
    true -> 1;
    false -> 0
end, make_h3budget(
    Cap,
    al_wrap((Held + D)),
    case (Left > 0) of
        true -> al_put(Charged, R, Left);
        false -> case maps:is_key(R, Charged) of
            true -> maps:remove(R, Charged);
            false -> Charged
        end
    end
)).

%% Release whatever an exited request actor p still held.
% local
% -spec budget_drop(h3budget(), pid()) -> h3budget().
budget_drop(B, P) ->
    Charged = h3budget_charged(B),
    case maps:is_key(P, Charged) of
        true ->
            make_h3budget(
                h3budget_cap(B),
                al_wrap((h3budget_held(B) - maps:get(P, Charged, nil))),
                maps:remove(P, Charged)
            );
        false -> B
    end.

%% Remove one entry from a request tracking map if present.
% local
% -spec untrack(#{pid() => integer()}, pid()) -> #{pid() => integer()}.
untrack(Active, P) ->
    case maps:is_key(P, Active) of
        true -> maps:remove(P, Active);
        false -> Active
    end.

%% Wait for in-flight requests to finish (bounded), then close with H3_NO_ERROR. Budget requests keep
%% being answered so uploads already in flight can complete during the drain.
% local
% !caps: (!io !actors)
% -spec conn_drain(acr_quic:quicconn(), #{pid() => integer()}, integer(), h3budget()) -> boolean().
conn_drain(C, Active, Deadline, Bud) ->
    case ((al_len(maps:keys(Active)) =:= 0) orelse (sys_time_ns() >= Deadline)) of
        true -> acr_quic:quic_close(C, 256, "server shutdown");
        false ->
            receive
                {h3wkdone, W, _, Reuse} -> case al_truthy(Reuse) of
                    true -> (W ! {h3wkstop});
                    false -> nil
                end,
                conn_drain(C, untrack(Active, W), Deadline, Bud);
                [down, P, _] -> conn_drain(C, untrack(Active, P), Deadline, budget_drop(Bud, P));
                {h3charge, Reply, Rtag, N} -> R = budget_step(Bud, Reply, N),
                case (N > 0) of
                    true -> (Reply ! {h3ok, Rtag, al_car(R)});
                    false -> nil
                end,
                conn_drain(C, Active, Deadline, al_cdr(R))
            after 50 ->
                conn_drain(C, Active, Deadline, Bud)
            end
    end.

%% Per-connection server actor: control stream, pooled request worker dispatch, critical unidirectional stream
%% registration, QPACK dynamic table encoder/decoder streams, request-body budget, and graceful GOAWAY.
% local
% !caps: (!io !actors !e)
% -spec server_conn(acr_quic:quicconn(), fun((h3request()) -> h3response()), integer(), integer(), #{pid() => integer()}, list(pid()), integer(), list(integer()), h3budget(), h3qpackctx()) -> atom().
server_conn(C, Handler, CtlSid, Tag, Active, Idle, MaxBidi, Claimed, Bud, Qctx) ->
    receive
        _ ->
            case (tg =:= Tag) of
                true -> case (sid >= 0) of
                true -> Me = self(),
                Ntag = al_wrap((Tag + 1)),
                _Acc = acr_quic:quic_accept_stream_data_async(C, Ntag, 1000),
                case ((sid band 2) =:= 2) of
                    true ->
                        Up = spawn(fun() -> al_apply(fun() -> uni_stream(C, sid, Me, "", nil) end, nil) end),
                        erlang:monitor(process, Up),
                        server_conn(C, Handler, CtlSid, Ntag, Active, Idle, MaxBidi, Claimed, Bud, Qctx);
                    false ->
                        Qon = (h3qpackctx_local_cap(Qctx) > 0),
                        HaveIdle = (not (Idle =:= nil orelse Idle =:= [])),
                        W = case al_truthy(HaveIdle) of
                            true -> al_car(Idle);
                            false ->
                                Nw = spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Me),
    request_worker_loop(C, Me, Handler) end, nil) end),
                                erlang:monitor(process, Nw),
                                Nw
                        end,
                        Idle1 = case al_truthy(HaveIdle) of
                            true -> al_cdr(Idle);
                            false -> Idle
                        end,
                        (W ! {h3wkrun, sid, Qon, init, fin}),
                        server_conn(
                            C,
                            Handler,
                            CtlSid,
                            Ntag,
                            al_put(Active, W, sid),
                            Idle1,
                            case (sid > MaxBidi) of
                                true -> sid;
                                false -> MaxBidi
                            end,
                            Claimed,
                            Bud,
                            Qctx
                        )
                end;
                false -> case (not al_truthy(conn_open(C))) of
                    true ->
                        stop_idle_workers(Idle),
                        closed;
                    false ->
                        Ntag_1 = al_wrap((Tag + 1)),
                        acr_quic:quic_accept_stream_data_async(C, Ntag_1, 1000),
                        server_conn(C, Handler, CtlSid, Ntag_1, Active, Idle, MaxBidi, Claimed, Bud, Qctx)
                end
            end;
                false -> error(invalid_message)
            end;
        {h3wkdone, W_1, Sid, Reuse} -> Qctx2 = case al_null(h3qpackctx_blocked(Qctx)) of
            true -> Qctx;
            false ->
                R = drop_blocked_sid(h3qpackctx_blocked(Qctx), Sid, nil, nil),
                case al_truthy(al_cdr(R)) of
                    true -> h3_qpack_cancel_sid(C, Qctx, Sid);
                    false -> Qctx
                end
        end,
        PoolOk = case al_truthy(Reuse) of true -> (al_len(Idle) < 32); false -> nil end,
        Idle1_1 = case al_truthy(PoolOk) of
            true -> al_cons(W_1, Idle);
            false -> Idle
        end,
        case al_truthy(Reuse) of
            true ->
                (W_1 ! case al_truthy(PoolOk) of
    true -> {h3wkpooled};
    false -> {h3wkstop}
end);
            false -> nil
        end,
        server_conn(C, Handler, CtlSid, Tag, untrack(Active, W_1), Idle1_1, MaxBidi, Claimed, Bud, Qctx2);
        {h3claim, Reply, Rtag, Ty} -> Code = h3_uni_check(Claimed, Ty),
        (Reply ! {h3ok, Rtag, Code}),
        server_conn(
            C,
            Handler,
            CtlSid,
            Tag,
            Active,
            Idle,
            MaxBidi,
            case (Code =:= 0) of
                true -> al_cons(Ty, Claimed);
                false -> Claimed
            end,
            Bud,
            Qctx
        );
        {h3peersettings, Pcap, Pblk} -> server_conn(
            C,
            Handler,
            CtlSid,
            Tag,
            Active,
            Idle,
            MaxBidi,
            Claimed,
            Bud,
            h3_qpack_on_settings(C, Qctx, Pcap, Pblk)
        );
        {h3qpackencbytes, Chunk} -> server_conn(
            C,
            Handler,
            CtlSid,
            Tag,
            Active,
            Idle,
            MaxBidi,
            Claimed,
            Bud,
            h3_qpack_on_enc(C, Qctx, Chunk)
        );
        {h3qpackdecbytes, Chunk_1} -> server_conn(
            C,
            Handler,
            CtlSid,
            Tag,
            Active,
            Idle,
            MaxBidi,
            Claimed,
            Bud,
            h3_qpack_on_dec(C, Qctx, Chunk_1)
        );
        {h3qpackencreq, Reply_1, Rtag_1, Sid_1, Fields} -> server_conn(
            C,
            Handler,
            CtlSid,
            Tag,
            Active,
            Idle,
            MaxBidi,
            Claimed,
            Bud,
            h3_qpack_do_enc(C, Qctx, Reply_1, Rtag_1, Sid_1, Fields)
        );
        {h3qpackdecreq, Reply_2, Rtag_2, Sid_2, Blk} -> server_conn(
            C,
            Handler,
            CtlSid,
            Tag,
            Active,
            Idle,
            MaxBidi,
            Claimed,
            Bud,
            h3_qpack_do_dec(C, Qctx, Reply_2, Rtag_2, Sid_2, Blk)
        );
        {h3qpackcancel, Sid_3} -> server_conn(
            C,
            Handler,
            CtlSid,
            Tag,
            Active,
            Idle,
            MaxBidi,
            Claimed,
            Bud,
            h3_qpack_cancel_sid(C, Qctx, Sid_3)
        );
        {h3charge, Reply_3, Rtag_3, N} -> R_1 = budget_step(Bud, Reply_3, N),
        case (N > 0) of
            true -> (Reply_3 ! {h3ok, Rtag_3, al_car(R_1)});
            false -> nil
        end,
        server_conn(C, Handler, CtlSid, Tag, Active, Idle, MaxBidi, Claimed, al_cdr(R_1), Qctx);
        [down, P, Reason] -> Qctx2_1 = case maps:is_key(P, Active) of
            true ->
                Asid = maps:get(P, Active, nil),
                case (not (Reason =:= normal)) of
                    true -> acr_quic:quic_stream_reset(C, Asid, 258),
                    h3_qpack_cancel_sid(C, Qctx, Asid);
                    false -> case al_null(h3qpackctx_blocked(Qctx)) of
                        true -> Qctx;
                        false -> R_2 = drop_blocked_sid(h3qpackctx_blocked(Qctx), Asid, nil, nil),
                        case al_truthy(al_cdr(R_2)) of
                            true -> h3_qpack_cancel_sid(C, Qctx, Asid);
                            false -> Qctx
                        end
                    end
                end;
            false -> Qctx
        end,
        server_conn(
            C,
            Handler,
            CtlSid,
            Tag,
            untrack(Active, P),
            drop_idle_worker(Idle, P, nil),
            MaxBidi,
            Claimed,
            budget_drop(Bud, P),
            Qctx2_1
        );
        {h3stop, Reply_4, Rtag_4} -> Goaway = case (MaxBidi < 0) of
            true -> 0;
            false -> case (MaxBidi > al_wrap((acr_quic_wire:vlq_ceiling() - 4))) of
                true -> acr_quic_wire:vlq_ceiling();
                false -> al_wrap((MaxBidi + 4))
            end
        end,
        stop_idle_workers(Idle),
        acr_quic:quic_stream_send(C, CtlSid, h3_encode_frame({h3goaway, Goaway}), nil),
        conn_drain(C, Active, al_wrap((sys_time_ns() + 5000000000)), Bud),
        (Reply_4 ! {h3ok, Rtag_4, Goaway}),
        stopped;
        {h3stopdeadline, Reply_5, Rtag_5, DlNs} -> Goaway_1 = case (MaxBidi < 0) of
            true -> 0;
            false -> case (MaxBidi > al_wrap((acr_quic_wire:vlq_ceiling() - 4))) of
                true -> acr_quic_wire:vlq_ceiling();
                false -> al_wrap((MaxBidi + 4))
            end
        end,
        Rem = al_wrap((DlNs - acr_net:acr_monotonic_ns())),
        Span = case (Rem =< 0) of
            true -> 0;
            false -> case (Rem < 5000000000) of
                true -> Rem;
                false -> 5000000000
            end
        end,
        stop_idle_workers(Idle),
        acr_quic:quic_stream_send(C, CtlSid, h3_encode_frame({h3goaway, Goaway_1}), nil),
        conn_drain(C, Active, al_wrap((sys_time_ns() + Span)), Bud),
        (Reply_5 ! {h3ok, Rtag_5, Goaway_1}),
        stopped;
        {h3goawayseen, _} -> server_conn(C, Handler, CtlSid, Tag, Active, Idle, MaxBidi, Claimed, Bud, Qctx)
    after 60000 ->
        server_conn(C, Handler, CtlSid, Tag, Active, Idle, MaxBidi, Claimed, Bud, Qctx)
    end.

%% Per-connection actor entry: open the control stream (and QPACK uni streams if enabled), then serve.
% local
% !caps: (!io !actors !e)
% -spec server_conn_start(acr_quic:quicconn(), fun((h3request()) -> h3response()), integer(), integer(), integer()) -> atom().
server_conn_start(C, Handler, Cap, Qcap, Qblk) ->
    Ctl = acr_quic:quic_open_stream(C, nil),
    Tag = 1,
    case (Ctl < 0) of
        true ->
            acr_quic:quic_close(C, 259, "cannot open control stream"),
            error;
        false ->
            Qs = open_qpack_streams(C, Qcap),
            acr_quic:quic_stream_send(C, Ctl, control_preface(Qcap, Qblk), nil),
            acr_quic:quic_accept_stream_data_async(C, Tag, 1000),
            server_conn(
                C,
                Handler,
                Ctl,
                Tag,
                #{},
                nil,
                -1,
                nil,
                make_h3budget(Cap, 0, #{}),
                h3_qpack_new(Qcap, Qblk, al_car(Qs), al_cdr(Qs))
            )
    end.

%% Ask every connection actor to shut down gracefully, all at once.
% local
% !caps: !actors
% -spec send_stops(list(pid()), integer()) -> boolean().
send_stops(Ps, Tag) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            (al_car(Ps) ! {h3stop, self(), Tag}),
            send_stops(al_cdr(Ps), Tag)
    end.

%% Ask every connection actor to shut down within dl-ns, all at once.
% local
% !caps: !actors
% -spec send_stops_dl(list(pid()), integer(), integer()) -> boolean().
send_stops_dl(Ps, Tag, DlNs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            (al_car(Ps) ! {h3stopdeadline, self(), Tag, DlNs}),
            send_stops_dl(al_cdr(Ps), Tag, DlNs)
    end.

%% Run live acr_quic's 60 s quic-listener-close inside a spawned bounded-wait helper clipped to dl-ns.
%% Kills the wait helper on timeout and returns nil so callers report ShutdownDeadlineExpired.
% local
% !caps: (!io !actors)
% -spec close_quic_listener_bounded(acr_quic:quiclistener(), integer()) -> boolean().
close_quic_listener_bounded(L, DlNs) ->
    Tag = acr_net:acr_monotonic_ns(),
    Me = self(),
    Helper = spawn(fun() -> al_apply(fun() -> Ok = acr_quic:quic_listener_close(L),
    (Me ! {h3ok, Tag, case al_truthy(Ok) of
    true -> 1;
    false -> 0
end}),
    Ok end, nil) end),
    RemMs = al_wrap(al_div(al_wrap((DlNs - acr_net:acr_monotonic_ns())), 1000000)),
    WaitMs = case (RemMs > 0) of
        true -> RemMs;
        false -> 0
    end,
    receive
        {h3ok, Tg, V} when (Tg =:= Tag) -> (V =:= 1)
    after WaitMs ->
        acr_supervisor:exit_actor(Helper, kill),
        nil
    end.

%% Wait (bounded by deadline) until every connection actor acknowledged or exited.
% local
% !caps: (!io !actors)
% -spec await_stops(list(pid()), integer(), integer()) -> boolean().
await_stops(Ps, Tag, Deadline) ->
    Left = al_wrap(al_div(al_wrap((Deadline - sys_time_ns())), 1000000)),
    case ((Ps =:= nil orelse Ps =:= []) orelse (Left =< 0)) of
        true -> (Ps =:= nil orelse Ps =:= []);
        false ->
            receive
                [down, P, _] -> await_stops(remove_pid(Ps, P, nil), Tag, Deadline);
                {h3ok, Tg, _} when (Tg =:= Tag) -> await_stops(Ps, Tag, Deadline)
            after Left ->
                nil
            end
    end.

%% Force-kill surviving H3 connection actors after deadline expiry so none are orphaned.
% local
% !caps: !actors
% -spec kill_h3_conns(list(pid())) -> boolean().
kill_h3_conns(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            acr_supervisor:exit_actor(al_car(Ps), kill),
            kill_h3_conns(al_cdr(Ps))
    end.

%% Wait (bounded by deadline) until every connection actor exits; kills survivors on expiry.
% local
% !caps: (!io !actors)
% -spec await_stops_kill(list(pid()), integer(), integer()) -> boolean().
await_stops_kill(Ps, Tag, Deadline) ->
    Left = al_wrap(al_div(al_wrap((Deadline - sys_time_ns())), 1000000)),
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (Left =< 0) of
            true -> kill_h3_conns(Ps);
            false -> receive
                [down, P, _] -> await_stops_kill(remove_pid(Ps, P, nil), Tag, Deadline);
                {h3ok, Tg, _} when (Tg =:= Tag) -> await_stops_kill(Ps, Tag, Deadline)
            after Left ->
                kill_h3_conns(Ps)
            end
        end
    end.

%% Remove a pid from a list.
% local
% -spec remove_pid(list(pid()), pid(), list(pid())) -> list(pid()).
remove_pid(Ps, P, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ps) =:= P) of
            true -> remove_pid(al_cdr(Ps), P, Acc);
            false -> remove_pid(al_cdr(Ps), P, al_cons(al_car(Ps), Acc))
        end
    end.

%% Acceptor actor: accept QUIC connections and spawn a server actor for each until stopped.
% local
% !caps: (!io !actors !e)
% -spec acceptor(acr_quic:quiclistener(), fun((h3request()) -> h3response()), integer(), list(pid()), integer(), integer(), integer()) -> atom().
acceptor(L, Handler, Tag, Conns, Cap, Qcap, Qblk) ->
    receive
        _ ->
            case (tg =:= Tag) of
                true -> Ntag = sys_time_ns(),
            acr_quic:quic_accept_async(L, Ntag, 1000),
            case is_pid(p) of
                true ->
                    Qc = acr_quic:make_quicconn(p, nil),
                    Cp = spawn(fun() -> al_apply(fun() -> server_conn_start(Qc, Handler, Cap, Qcap, Qblk) end, nil) end),
                    erlang:monitor(process, Cp),
                    acceptor(L, Handler, Ntag, al_cons(Cp, Conns), Cap, Qcap, Qblk);
                false -> acceptor(L, Handler, Ntag, Conns, Cap, Qcap, Qblk)
            end;
                false -> error(invalid_message)
            end;
        [down, P, _] -> acceptor(L, Handler, Tag, remove_pid(Conns, P, nil), Cap, Qcap, Qblk);
        {h3stop, Reply, Rtag} -> begin
            Tag2 = sys_time_ns(),
            send_stops(Conns, Tag2),
            await_stops(Conns, Tag2, al_wrap((sys_time_ns() + 20000000000)))
        end,
        acr_quic:quic_listener_close(L),
        (Reply ! {h3ok, Rtag, al_len(Conns)}),
        stopped;
        {h3stopdeadline, Reply_1, Rtag_1, DlNs} -> Tag2_1 = sys_time_ns(),
        Rem = al_wrap((DlNs - acr_net:acr_monotonic_ns())),
        Cdl = al_wrap((sys_time_ns() + case (Rem > 0) of
    true -> Rem;
    false -> 0
end)),
        send_stops_dl(Conns, Tag2_1, DlNs),
        ConnsOk = await_stops_kill(Conns, Tag2_1, Cdl),
        QOk = close_quic_listener_bounded(L, DlNs),
        (Reply_1 ! {h3ok, Rtag_1, case (al_truthy(ConnsOk) andalso al_truthy(QOk)) of
    true -> 1;
    false -> 0
end}),
        stopped
    after 60000 ->
        acceptor(L, Handler, Tag, Conns, Cap, Qcap, Qblk)
    end.

%% Start an HTTP/3 server with explicit request-body budget and RFC 9204 QPACK dynamic table limits.
% !caps: (!io !actors !fs-ro !e)
% -spec acr_h3_start_qpack(string(), integer(), acr_quic:quicconfig(), fun((h3request()) -> h3response()), integer(), integer(), integer()) -> h3server() | nil.
acr_h3_start_qpack(Host, Port, Cfg, Handler, MaxBuffered, QpackCap, QpackBlocked) ->
    L = acr_quic:quic_listen(Host, Port, Cfg),
    Cap = case (MaxBuffered < 0) of
        true -> 0;
        false -> MaxBuffered
    end,
    Qc = case (QpackCap < 0) of
        true -> 0;
        false -> case (QpackCap > 65536) of
            true -> 65536;
            false -> QpackCap
        end
    end,
    Qb = case (QpackBlocked < 0) of
        true -> 0;
        false -> case (QpackBlocked > 1024) of
            true -> 1024;
            false -> QpackBlocked
        end
    end,
    case (L =:= nil orelse L =:= []) of
        true -> nil;
        false ->
            P = spawn(fun() -> al_apply(fun() -> Tag = sys_time_ns(),
    acr_quic:quic_accept_async(L, Tag, 1000),
    acceptor(L, Handler, Tag, nil, Cap, Qc, Qb) end, nil) end),
            make_h3server(L, P, acr_quic:quic_listener_port(L))
    end.

%% Start an HTTP/3 server on host:port with max-buffered request-body budget and static QPACK (cap=0).
% !caps: (!io !actors !fs-ro !e)
% -spec acr_h3_start_opts(string(), integer(), acr_quic:quicconfig(), fun((h3request()) -> h3response()), integer()) -> h3server() | nil.
acr_h3_start_opts(Host, Port, Cfg, Handler, MaxBuffered) ->
    acr_h3_start_qpack(Host, Port, Cfg, Handler, MaxBuffered, 0, 0).

%% Start an HTTP/3 server with the default 16 MiB per-connection request-body budget.
% !caps: (!io !actors !fs-ro !e)
% -spec acr_h3_start(string(), integer(), acr_quic:quicconfig(), fun((h3request()) -> h3response())) -> h3server() | nil.
acr_h3_start(Host, Port, Cfg, Handler) ->
    acr_h3_start_opts(Host, Port, Cfg, Handler, conn_body_budget()).

%% Bound UDP port of a server.
% -spec acr_h3_port(h3server()) -> integer().
acr_h3_port(S) ->
    h3server_port(S).

%% Gracefully stop: GOAWAY on every connection, drain in-flight requests, CONNECTION_CLOSE
%% with H3_NO_ERROR, then close the listener. Fast-fails if the acceptor is already gone and
%% consumes its DOWN notice so zero stale mail leaks.
% !caps: (!io !actors)
% -spec acr_h3_stop(h3server()) -> boolean().
acr_h3_stop(S) ->
    Ap = h3server_pid(S),
    case (not al_truthy(a___acr_rt_pid_alive(Ap))) of
        true -> nil;
        false ->
            Tag = sys_time_ns(),
            erlang:monitor(process, Ap),
            (Ap ! {h3stop, self(), Tag}),
            receive
                {h3ok, Tg, _} when (Tg =:= Tag) -> receive
                    [down, P, _] when (P =:= Ap) -> true
                after 2000 ->
                    nil
                end,
                true;
                [down, P_1, _] when (P_1 =:= Ap) -> nil
            after 30000 ->
                nil
            end
    end.

%% Bounded deadline stop: bounds connection drain and quic-listener-close to monotonic dl-ns
%% with a 250 ms inner margin so the acceptor completes force-kill cleanup before the caller times out.
% !caps: (!io !actors)
% -spec acr_h3_stop_deadline(h3server(), integer()) -> boolean().
acr_h3_stop_deadline(S, DlNs) ->
    Ap = h3server_pid(S),
    case (not al_truthy(a___acr_rt_pid_alive(Ap))) of
        true -> nil;
        false ->
            Now = acr_net:acr_monotonic_ns(),
            Inner0 = al_wrap((DlNs - 250000000)),
            InnerDl = case (Inner0 > Now) of
                true -> Inner0;
                false -> Now
            end,
            Tag = Now,
            Me = self(),
            RemMs = al_wrap(al_div(al_wrap((DlNs - Now)), 1000000)),
            WaitMs = case (RemMs > 0) of
                true -> RemMs;
                false -> 0
            end,
            erlang:monitor(process, Ap),
            (Ap ! {h3stopdeadline, Me, Tag, InnerDl}),
            receive
                {h3ok, Tg, V} when (Tg =:= Tag) -> receive
                    [down, P, _] when (P =:= Ap) -> true
                after 2000 ->
                    nil
                end,
                (V =:= 1);
                [down, P_1, _] when (P_1 =:= Ap) -> nil
            after WaitMs ->
                acr_supervisor:exit_actor(Ap, kill),
                receive
                    [down, P_2, _] when (P_2 =:= Ap) -> true
                after 500 ->
                    nil
                end,
                nil
            end
    end.

%% Client helper actor: read server unidirectional streams, enforce critical stream uniqueness,
%% drive RFC 9204 QPACK dynamic table streams, and track GOAWAY until the QUIC connection closes.
% local
% !caps: (!io !actors)
% -spec client_ctl(acr_quic:quicconn(), integer(), integer(), list(integer()), h3qpackctx()) -> atom().
client_ctl(C, Tag, Goaway, Claimed, Qctx) ->
    receive
        [down, P, _] ->
            case (P =:= acr_quic:quicconn_pid(C)) of
                true -> client_ctl_closed(Goaway);
                false -> error(invalid_message)
            end;
        _ ->
            case (tg =:= Tag) of
                true -> case ((sid < 0) andalso (not al_truthy(conn_open(C)))) of
                true -> client_ctl_closed(Goaway);
                false -> case ((sid >= 0) andalso ((sid band 2) =:= 0)) of
                    true -> acr_quic:quic_close(C, 259, "server-initiated bidirectional stream"),
                    client_ctl_closed(Goaway);
                    false -> Ntag = sys_time_ns(),
                    Me = self(),
                    case (sid >= 0) of
                        true -> spawn(fun() -> al_apply(fun() -> uni_stream(C, sid, Me, "", true) end, nil) end);
                        false -> nil
                    end,
                    acr_quic:quic_accept_stream_async(C, Ntag, 1000),
                    client_ctl(C, Ntag, Goaway, Claimed, Qctx)
                end
            end;
                false -> error(invalid_message)
            end;
        {h3claim, Reply, Rtag, Ty} -> Code = h3_uni_check(Claimed, Ty),
        (Reply ! {h3ok, Rtag, Code}),
        client_ctl(
            C,
            Tag,
            Goaway,
            case (Code =:= 0) of
                true -> al_cons(Ty, Claimed);
                false -> Claimed
            end,
            Qctx
        );
        {h3peersettings, Pcap, Pblk} -> client_ctl(C, Tag, Goaway, Claimed, h3_qpack_on_settings(C, Qctx, Pcap, Pblk));
        {h3qpackencbytes, Chunk} -> client_ctl(C, Tag, Goaway, Claimed, h3_qpack_on_enc(C, Qctx, Chunk));
        {h3qpackdecbytes, Chunk_1} -> client_ctl(C, Tag, Goaway, Claimed, h3_qpack_on_dec(C, Qctx, Chunk_1));
        {h3qpackencreq, Reply_1, Rtag_1, Sid, Fields} -> client_ctl(C, Tag, Goaway, Claimed, h3_qpack_do_enc(C, Qctx, Reply_1, Rtag_1, Sid, Fields));
        {h3qpackdecreq, Reply_2, Rtag_2, Sid_1, Blk} -> client_ctl(C, Tag, Goaway, Claimed, h3_qpack_do_dec(C, Qctx, Reply_2, Rtag_2, Sid_1, Blk));
        {h3qpackcancel, Sid_2} -> client_ctl(C, Tag, Goaway, Claimed, h3_qpack_cancel_sid(C, Qctx, Sid_2));
        {h3qpackstats, Reply_3, Rtag_3} -> (Reply_3 ! {h3pair, Rtag_3, acr_h3_qpack:qpacktable_insert_count(h3qpackctx_enc_tbl(Qctx)), acr_h3_qpack:qpacktable_insert_count(h3qpackctx_dec_tbl(Qctx))}),
        client_ctl(C, Tag, Goaway, Claimed, Qctx);
        {h3goawayseen, Id} -> case ((Goaway >= 0) andalso (Id > Goaway)) of
            true ->
                acr_quic:quic_close(C, 264, "GOAWAY id increased"),
                client_ctl(C, Tag, Goaway, Claimed, Qctx);
            false ->
                acr_quic:quic_set_goaway(C, Id),
                client_ctl(C, Tag, Id, Claimed, Qctx)
        end;
        {h3query, Reply_4, Rtag_4} -> (Reply_4 ! {h3ok, Rtag_4, Goaway}),
        client_ctl(C, Tag, Goaway, Claimed, Qctx);
        {h3polling, Reply_5, Rtag_5} -> (Reply_5 ! {h3ok, Rtag_5, 1}),
        client_ctl(C, Tag, Goaway, Claimed, Qctx);
        {h3stop, Reply_6, Rtag_6} -> (Reply_6 ! {h3ok, Rtag_6, Goaway}),
        stopped
    after 60000 ->
        case al_truthy(conn_open(C)) of
            true -> client_ctl(C, Tag, Goaway, Claimed, Qctx);
            false -> client_ctl_closed(Goaway)
        end
    end.

%% Client helper after the QUIC connection closed: answer queries without polling the connection.
% local
% !caps: !actors
% -spec client_ctl_closed(integer()) -> atom().
client_ctl_closed(Goaway) ->
    receive
        {h3goawayseen, Id} -> client_ctl_closed(
            case (Goaway < 0) of
                true -> Id;
                false -> Goaway
            end
        );
        {h3claim, Reply, Rtag, _} -> (Reply ! {h3ok, Rtag, 0}),
        client_ctl_closed(Goaway);
        {h3query, Reply_1, Rtag_1} -> (Reply_1 ! {h3ok, Rtag_1, Goaway}),
        client_ctl_closed(Goaway);
        {h3polling, Reply_2, Rtag_2} -> (Reply_2 ! {h3ok, Rtag_2, 0}),
        client_ctl_closed(Goaway);
        {h3qpackstats, Reply_3, Rtag_3} -> (Reply_3 ! {h3pair, Rtag_3, 0, 0}),
        client_ctl_closed(Goaway);
        {h3qpackdecreq, Reply_4, Rtag_4, _, _} -> (Reply_4 ! {h3decreply, Rtag_4, nil, 512}),
        client_ctl_closed(Goaway);
        {h3qpackencreq, Reply_5, Rtag_5, _, Fields} -> (Reply_5 ! {h3encreply, Rtag_5, qpack_encode_field_section(Fields)}),
        client_ctl_closed(Goaway);
        {h3qpackcancel, _} -> client_ctl_closed(Goaway);
        {h3stop, Reply_6, Rtag_6} -> (Reply_6 ! {h3ok, Rtag_6, Goaway}),
        closed
    after 60000 ->
        closed
    end.

%% Connect to an HTTP/3 server with explicit RFC 9204 QPACK dynamic table capacity and blocked-stream cap.
% !caps: (!io !actors !fs-ro)
% -spec acr_h3_connect_qpack(string(), integer(), acr_quic:quicconfig(), integer(), integer(), integer()) -> h3client() | nil.
acr_h3_connect_qpack(Host, Port, Cfg, Tmo, QpackCap, QpackBlocked) ->
    C = acr_quic:quic_connect(Host, Port, Cfg, Tmo),
    Qc = case (QpackCap < 0) of
        true -> 0;
        false -> case (QpackCap > 65536) of
            true -> 65536;
            false -> QpackCap
        end
    end,
    Qb = case (QpackBlocked < 0) of
        true -> 0;
        false -> case (QpackBlocked > 1024) of
            true -> 1024;
            false -> QpackBlocked
        end
    end,
    case (C =:= nil orelse C =:= []) of
        true -> nil;
        false ->
            Ctl = acr_quic:quic_open_stream(C, nil),
            case ((Ctl < 0) orelse
                (not al_truthy(acr_quic:quic_stream_send(C, Ctl, control_preface(Qc, Qb), nil)))) of
                true ->
                    acr_quic:quic_close(C, 258, "control stream"),
                    nil;
                false ->
                    Qs = open_qpack_streams(C, Qc),
                    Qctx = h3_qpack_new(Qc, Qb, al_car(Qs), al_cdr(Qs)),
                    P = spawn(fun() -> al_apply(fun() -> Tag = sys_time_ns(),
    erlang:monitor(process, acr_quic:quicconn_pid(C)),
    acr_quic:quic_accept_stream_async(C, Tag, 1000),
    client_ctl(C, Tag, -1, nil, Qctx) end, nil) end),
                    make_h3client(C, Ctl, P, Host, (Qc > 0))
            end
    end.

%% Connect to an HTTP/3 server with static QPACK (SETTINGS_QPACK_MAX_TABLE_CAPACITY = 0).
% !caps: (!io !actors !fs-ro)
% -spec acr_h3_connect(string(), integer(), acr_quic:quicconfig(), integer()) -> h3client() | nil.
acr_h3_connect(Host, Port, Cfg, Tmo) ->
    acr_h3_connect_qpack(Host, Port, Cfg, Tmo, 0, 0).

%% Return a copy of cl sending explicit RFC 9114 :authority (e.g. "host:port") on requests.
% -spec acr_h3_client_with_authority(h3client(), string()) -> h3client().
acr_h3_client_with_authority(Cl, Authority) ->
    h3client_with_host(Cl, Authority).

%% Wait up to rem-ms for H3Pair(tag) from ctl, fast-failing if ctl exits (zero leaked monitors).
% local
% !caps: !actors
% -spec h3_await_pair(pid(), integer(), integer(), integer()) -> {integer(), integer()}.
h3_await_pair(Ctl, Tag, Slice, Rem) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = receive
        {h3pair, Tg, A, B} when (Tg =:= Tag) -> [true | al_cons(A, B)]
    after W ->
        [nil | al_cons(0, 0)]
    end,
    case al_truthy(al_car(Got)) of
        true -> al_cdr(Got);
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> al_cons(0, 0);
            false -> case al_truthy(a___acr_rt_pid_alive(Ctl)) of
                true -> h3_await_pair(
                    Ctl,
                    Tag,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 500
                    end,
                    al_wrap((Rem - W))
                );
                false -> receive
                    {h3pair, Tg_1, A_1, B_1} when (Tg_1 =:= Tag) -> al_cons(A_1, B_1)
                after 0 ->
                    al_cons(0, 0)
                end
            end
        end
    end.

%% Wait up to rem-ms for H3Ok(tag) from ctl, fast-failing if ctl exits (zero leaked monitors).
% local
% !caps: !actors
% -spec h3_await_ok(pid(), integer(), integer(), integer()) -> integer().
h3_await_ok(Ctl, Tag, Slice, Rem) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = receive
        {h3ok, Tg, V} when (Tg =:= Tag) -> al_cons(true, V)
    after W ->
        al_cons(nil, -1)
    end,
    case al_truthy(al_car(Got)) of
        true -> al_cdr(Got);
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> -1;
            false -> case al_truthy(a___acr_rt_pid_alive(Ctl)) of
                true -> h3_await_ok(
                    Ctl,
                    Tag,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 500
                    end,
                    al_wrap((Rem - W))
                );
                false -> receive
                    {h3ok, Tg_1, V_1} when (Tg_1 =:= Tag) -> V_1
                after 0 ->
                    -1
                end
            end
        end
    end.

%% Return (encoder-insert-count . decoder-insert-count) for an HTTP/3 client connection (fast-fails if closed).
% !caps: (!io !actors)
% -spec acr_h3_qpack_stats(h3client()) -> {integer(), integer()}.
acr_h3_qpack_stats(Cl) ->
    Ctl = h3client_ctl(Cl),
    case (not al_truthy(a___acr_rt_pid_alive(Ctl))) of
        true -> al_cons(0, 0);
        false ->
            Tag = sys_time_ns(),
            (Ctl ! {h3qpackstats, self(), Tag}),
            h3_await_pair(Ctl, Tag, 25, 5000)
    end.

%% GOAWAY stream id received from the server, or -1 when none arrived yet or the client is closed.
% !caps: (!io !actors)
% -spec acr_h3_goaway(h3client()) -> integer().
acr_h3_goaway(Cl) ->
    Ctl = h3client_ctl(Cl),
    case (not al_truthy(a___acr_rt_pid_alive(Ctl))) of
        true -> -1;
        false ->
            Tag = sys_time_ns(),
            (Ctl ! {h3query, self(), Tag}),
            h3_await_ok(Ctl, Tag, 25, 5000)
    end.

%% Diagnostic hook: 1 while the client helper still polls the QUIC connection for peer streams, 0
%% once it noticed the connection is gone, -1 when the helper does not answer or is closed.
% !caps: (!io !actors)
% -spec acr_h3_client_polling(h3client()) -> integer().
acr_h3_client_polling(Cl) ->
    Ctl = h3client_ctl(Cl),
    case (not al_truthy(a___acr_rt_pid_alive(Ctl))) of
        true -> -1;
        false ->
            Tag = sys_time_ns(),
            (Ctl ! {h3polling, self(), Tag}),
            h3_await_ok(Ctl, Tag, 25, 5000)
    end.

%% Send one request on a new bidirectional stream (single-RPC quic-stream-rpc when static, or explicit
%% stream open + stream-scoped QPACK dynamic encoding when QPACK is enabled) and wait up to tmo ms.
% !caps: (!io !actors)
% -spec acr_h3_request(h3client(), string(), string(), list({string(), string()}), string(), integer()) -> h3response() | nil.
acr_h3_request(Cl, Method, Path, Headers, Body, Tmo) ->
    acr_h3_request_cap(Cl, Method, Path, Headers, Body, Tmo, -1).

%% As acr-h3-request, but with max-bytes >= 0 a response whose DATA payload exceeds max-bytes is refused while
%% it streams in: only its stream is cancelled (H3_REQUEST_CANCELLED) and nil is returned, so the shared QUIC
%% connection keeps serving concurrent and later requests. A timed-out request is cancelled the same way.
% !caps: (!io !actors)
% -spec acr_h3_request_cap(h3client(), string(), string(), list({string(), string()}), string(), integer(), integer()) -> h3response() | nil.
acr_h3_request_cap(Cl, Method, Path, Headers, Body, Tmo, MaxBytes) ->
    case acr_h3_request_cap_result(Cl, Method, Path, Headers, Body, Tmo, MaxBytes) of
        _ -> r;
        _ -> nil;
        _ -> nil
    end.

%% Capped request with a diagnostic result. 'frame-budget means too many empty DATA or extension frames;
%% 'too-large, 'timeout, 'transport and 'invalid-response distinguish other known failures.
% !caps: (!io !actors)
% -spec acr_h3_request_cap_result(h3client(), string(), string(), list({string(), string()}), string(), integer(), integer()) -> result:result(h3response(), atom()).
acr_h3_request_cap_result(Cl, Method, Path, Headers, Body, Tmo, MaxBytes) ->
    C = h3client_conn(Cl),
    Qon = h3client_qpack(Cl),
    Base = [
        al_cons(":method", Method),
        al_cons(":scheme", "https"),
        al_cons(":authority", h3client_host(Cl)),
        al_cons(":path", Path)
    ],
    Tail = case (al_len(Body) > 0) of
        true -> [al_cons("content-length", al_str(al_len(Body)))];
        false -> nil
    end,
    Fields = case (Headers =:= nil orelse Headers =:= []) of
        true ->
            case (Tail =:= nil orelse Tail =:= []) of
                true -> Base;
                false -> (Base ++ Tail)
            end;
        false -> append(Base, user_headers(lower_headers(Headers, nil), nil), Tail)
    end,
    TmoC = h3_clamp_ms(Tmo),
    Deadline = al_wrap((sys_time_ns() + al_wrap((TmoC * 1000000)))),
    Sc0 = make_h3scan(-1, 0, 0, "", ignorable_frame_limit(), 0, 0),
    case (not al_truthy(Qon)) of
        true -> Wire = h3_encode_frames(al_cons({h3headers, qpack_encode_field_section(Fields)}, data_frames(Body, 0, nil))),
        R0 = acr_quic:quic_stream_rpc(C, Wire, TmoC),
        case (R0 =:= nil orelse R0 =:= []) of
            true -> result:err(transport);
            false ->
                Sid = al_car(R0),
                First = al_car(al_cdr(R0)),
                finish_response(
                    Cl,
                    Sid,
                    read_response(
                        C,
                        Sid,
                        [First],
                        al_len(First),
                        scan_chunk(Sc0, First, 0),
                        al_cdr(al_cdr(R0)),
                        MaxBytes,
                        Deadline
                    ),
                    (Method =:= "HEAD"),
                    Deadline
                )
        end;
        false -> case (acr_h3_goaway(Cl) >= 0) of
            true -> result:err(transport);
            false -> Sid_1 = acr_quic:quic_open_stream(C, true),
            case (Sid_1 < 0) of
                true -> result:err(transport);
                false ->
                    Hblk = qpack_rpc_enc(h3client_ctl(Cl), Sid_1, Fields),
                    Wire_1 = h3_encode_frames(al_cons({h3headers, Hblk}, data_frames(Body, 0, nil))),
                    _S = acr_quic:quic_stream_send_async(C, Sid_1, Wire_1, true),
                    finish_response(
                        Cl,
                        Sid_1,
                        read_response(C, Sid_1, [""], 0, Sc0, nil, MaxBytes, Deadline),
                        (Method =:= "HEAD"),
                        Deadline
                    )
            end
        end
    end.

%% Parse the response or return a stream-local error. Only framing violations close the connection. Dynamic-QPACK
%% decodes share the request deadline, and a parse cut short by it reports 'timeout.
% local
% !caps: (!io !actors)
% -spec finish_response(h3client(), integer(), {atom(), string()}, boolean(), integer()) -> result:result(h3response(), atom()).
finish_response(Cl, Sid, Rr, Head, Deadline) ->
    C = h3client_conn(Cl),
    Qon = h3client_qpack(Cl),
    Tag = al_car(Rr),
    Parsed = case (Tag =:= ok) of
        true -> parse_message_opt(al_cdr(Rr), Sid, h3client_ctl(Cl), true, Qon, Deadline);
        false -> make_h3parsed(0, nil, -1, "")
    end,
    Code = h3parsed_code(Parsed),
    Pr = parsed_response(Parsed, Head),
    case (Code > 0) of
        true -> acr_quic:quic_close(C, Code, "frame not allowed on request stream"),
        result:err('invalid-response');
        false -> case (not (Pr =:= nil orelse Pr =:= [])) of
            true -> result:ok(Pr);
            false -> case al_truthy(Qon) of
                true -> (h3client_ctl(Cl) ! {h3qpackcancel, Sid});
                false -> nil
            end,
            case (Tag =:= 'frame-budget') of
                true -> cancel_stream(C, Sid, 263);
                false -> case ((Tag =:= 'too-large') orelse (Tag =:= timeout)) of
                    true -> cancel_stream(C, Sid, 268);
                    false -> nil
                end
            end,
            result:err(
                case (not (Tag =:= ok)) of
                    true -> Tag;
                    false -> case (Code < 0) of
                        true -> timeout;
                        false -> 'invalid-response'
                    end
                end
            )
        end
    end.

%% Close the client: GOAWAY on the control stream, stop the helper (consuming its DOWN), then close QUIC.
% !caps: (!io !actors)
% -spec acr_h3_close(h3client()) -> boolean().
acr_h3_close(Cl) ->
    C = h3client_conn(Cl),
    Ctl = h3client_ctl(Cl),
    case al_truthy(a___acr_rt_pid_alive(Ctl)) of
        true ->
            Tag = sys_time_ns(),
            acr_quic:quic_stream_send(C, h3client_ctl_sid(Cl), h3_encode_frame({h3goaway, 0}), nil),
            erlang:monitor(process, Ctl),
            (Ctl ! {h3stop, self(), Tag}),
            receive
                {h3ok, Tg, _} when (Tg =:= Tag) -> receive
                    [down, P, _] when (P =:= Ctl) -> true
                after 2000 ->
                    nil
                end,
                true;
                [down, P_1, _] when (P_1 =:= Ctl) -> true
            after 2000 ->
                nil
            end;
        false -> nil
    end,
    acr_quic:quic_close(C, 256, "client done").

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

