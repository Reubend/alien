% [Alien pure view (erlang) | 149 fns, 4 structs | 39 effectful]
-module(acr_http_parse).
-export([int_to_hex/1, starts_with_p/2, format_status_line/1, wire_atom_p/1, http_intern_method/1, http_no_ctl_p/3, http_trim_left/3, http_trim_right/3, http_common_prefix_len/4, parse_status_line/1, read_header_block/5, read_until_eof_loop/5, tls_read_header_block/5, tls_read_exact_body/4, tls_read_chunked_loop/6, tls_read_until_eof_loop/5, dl_left_ms/1, read_header_range_dl/5, read_exact_loop_dl/4, read_line_crlf_dl/4, read_chunked_trailers_dl/3, read_chunked_loop_dl/6, read_until_eof_dl/5, sanitize_hdr_str/1, format_headers_tracked/9, http_ascii_lower/1, http_trim_ows/1, http_parse_nonneg_int/1, http_eq_ci_slice_p/4, http_token_range_p/3, http_header_has_token_ci_p/2, http_should_keep_alive_p/2, http_head_framing_ok_p/1, http_parse_headers/3, http_read_exact_body/4, http_read_chunked/4, try_delta_step/5, repeat_http_request/3, make_prev_req/2, no_prev_req/0, read_http_request_from/8, read_http_request/4, tls_read_http_request/3, status_no_body_p/1, status_interim_p/1, valid_http_status/1, headers_closes_conn_p/1, hdrs_closes_conn_p/1, canonical_content_type_line/1, format_simple_response/6, format_http_response_parts/5, strip_framing_loop/2, copy_str_headers/3, stream_head_wire/5]).
-export_type([httpheaders/0, httpcfg/0, rdres/0, reqline/0, statusline/0, hdrstate/0, deltamemo/0, httprespheaders/0]).

%% -dl reader result: tag 'ok, 'timeout, 'too-large, 'eof / 'err (nothing read), 'eof-partial / 'err-partial, or
%% 'bad (malformed framing); the bytes read (or a detail), the bytes buffered past them, and the latest source.
-record(dlres, {tag, data, rest, src}).

%% Parsed HTTP/1.1 header map: lowercase field names mapped to a string or (for repeated Set-Cookie) a list.
-type httpheaders() :: #{string() => string() | list(string())}.

%% Per-server HTTP/1.1 connection and framing configuration.
-type httpcfg() :: #{':max-body-bytes' := integer(), ':max-header-bytes' := integer(), ':max-keep-alive-requests' := integer(), ':read-timeout-ms' := integer(), ':write-timeout-ms' := integer()}.

%% Parsed HTTP/1.1 server request produced by plain TCP and TLS 1.3 request readers.
%% -type httpparsereq() :: #{':body' := string(), ':fd' := integer(), ':headers' := httpheaders(), ':keep-alive' := boolean(), ':method' := string(), ':path' := string(), ':query' := string(), ':tls-conn' => acr_tls:tlsconnection(), ':version' := string(), ':write-timeout-ms' := integer()}.

%% Reader result #(tag value rest): tag is 'ok or an error tag, value the bytes read (or the error
%% detail), and rest the bytes already buffered past them.
-type rdres() :: {atom(), string(), string()}.

%% Parsed request line #(tag method path query version); an 'err result carries its detail as method.
-type reqline() :: {atom(), string(), string(), string(), string()}.

%% Parsed status line #(tag version status reason); an 'err result carries its detail as version.
-type statusline() :: {atom(), string(), integer(), string()}.

%% Header serialization state #(reversed-chunks has-content-length has-connection has-te has-host).
-type hdrstate() :: {list(string()), boolean(), boolean(), boolean(), boolean()}.

%% Result of reading an HTTP header block over TLS 1.3 (threading latest TLSConnection).
%% -type tlshdrres() :: {tlshdrok, acr_tls:tlsconnection(), string(), string()} | {tlshdrerr, acr_tls:tlsconnection(), atom(), string()}.

%% Result of reading a body/chunked body/line over TLS 1.3 (threading latest TLSConnection).
%% -type tlsbufres() :: {tlsbufok, acr_tls:tlsconnection(), string(), string()} | {tlsbuftoolarge, acr_tls:tlsconnection(), string()} | {tlsbuferr, acr_tls:tlsconnection(), string()}.

%% A byte source of the -dl readers: a plain TCP fd, or a TLS 1.3 connection threaded through every read.
%% -type dlsrc() :: {dlfd, integer()} | {dltls, acr_tls:tlsconnection()}.

%% Request result #(tag detail req buf cursor reusable memo): a cursor into the unread buffer and whether the
%% complete head can be reused. A head delta result (delta-tcp-request) names in detail the field it changed and
%% keeps in memo the bytes of buf around that field's value: everything through its colon, and everything from the
%% CR ending its line (nil otherwise).
%% -type tcpreq() :: {atom(), string(), httpparsereq() | nil, string(), integer(), boolean(), {string(), string()} | nil}.

%% Cached framing #(pre suf pre-len suf-len key) around one varying non-framing field value on a keep-alive connection.
-type deltamemo() :: {string(), string(), integer(), integer(), string()}.

%% Response header map accepted by acr-http-response (nil value represents an empty repeated header list).
-type httprespheaders() :: #{string() => string() | list(string()) | nil}.

% module acr_http_parse

%% Lowercase field bytes without building and concatenating intermediate lists of chunks.
% local
% -spec ascii_lower(string()) -> string().
ascii_lower(S) ->
    bytes_ascii_downcase(S).

%% Advances index i past leading HTTP optional whitespace (SP, HTAB, CR, LF; any byte above SP stops at once).
% local
% -spec trim_left_idx(string(), integer(), integer()) -> integer().
trim_left_idx(S, I, N) ->
    case ((I >= N) orelse
        al_truthy(begin
            B = al_at(S, I),
            ((B > 32) orelse (not ((B =:= 32) orelse (B =:= 9) orelse (B =:= 13) orelse (B =:= 10))))
        end)) of
        true -> I;
        false -> trim_left_idx(S, al_wrap((I + 1)), N)
    end.

%% Retreats index hi past trailing HTTP optional whitespace, the bytes trim-left-idx skips.
% local
% -spec trim_right_idx(string(), integer(), integer()) -> integer().
trim_right_idx(S, Lo, Hi) ->
    case ((Hi =< Lo) orelse
        al_truthy(begin
            B = al_at(S, al_wrap((Hi - 1))),
            ((B > 32) orelse (not ((B =:= 32) orelse (B =:= 9) orelse (B =:= 13) orelse (B =:= 10))))
        end)) of
        true -> Hi;
        false -> trim_right_idx(S, Lo, al_wrap((Hi - 1)))
    end.

%% Trims leading and trailing HTTP optional whitespace from s.
% local
% -spec trim_ows(string()) -> string().
trim_ows(S) ->
    N = al_len(S),
    Lo = trim_left_idx(S, 0, N),
    Hi = trim_right_idx(S, Lo, N),
    case ((Lo =:= 0) andalso (Hi =:= N)) of
        true -> S;
        false -> al_sub(S, Lo, Hi)
    end.

%% Parses non-empty ASCII decimal digits into a non-negative i64, or returns -1 on error.
%% Rejects any value above the 61-bit fixnum maximum 1152921504606846975 instead of wrapping.
% local
% -spec parse_uint_loop(string(), integer(), integer(), integer()) -> integer().
parse_uint_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            B = al_at(S, I),
            case ((B < 48) orelse (B > 57)) of
                true -> -1;
                false ->
                    D = al_wrap((B - 48)),
                    case ((Acc > 115292150460684697) orelse ((Acc =:= 115292150460684697) andalso (D > 5))) of
                        true -> -1;
                        false -> parse_uint_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + D)))
                    end
            end
    end.

%% Parses a trimmed non-negative decimal integer string, returning -1 on invalid input.
% local
% -spec parse_nonneg_int(string()) -> integer().
parse_nonneg_int(Raw) ->
    S = trim_ows(Raw),
    N = al_len(S),
    case (N =:= 0) of
        true -> -1;
        false -> parse_uint_loop(S, 0, N, 0)
    end.

%% Converts an ASCII hex digit byte to 0..15, or returns -1 if not a hex digit.
% local
% -spec hex_digit_val(integer()) -> integer().
hex_digit_val(B) ->
    case ((B >= 48) andalso (B =< 57)) of
        true -> al_wrap((B - 48));
        false -> case ((B >= 97) andalso (B =< 102)) of
            true -> al_wrap((B - 87));
            false -> case ((B >= 65) andalso (B =< 70)) of
                true -> al_wrap((B - 55));
                false -> -1
            end
        end
    end.

%% Returns t if byte b is a control byte other than HTAB (never valid in field values or chunk extensions).
% local
% -spec ctl_byte_p(integer()) -> boolean().
ctl_byte_p(B) ->
    (((B < 32) andalso (not (B =:= 9))) orelse (B =:= 127)).

%% Fast-path seven visible ASCII bytes at once (a bytes-u56-at word); anything else goes through the exact CTL
%% check. With all input high bits clear, neither subtracting 0x20 after setting the high bits nor adding 1 can
%% carry between byte lanes. The two tests require each lane to be in [32, 126].
% local
% -spec visible_ascii_word_p(integer()) -> boolean().
visible_ascii_word_p(W) ->
    High = 36170086419038336,
    (((W band High) =:= 0) andalso
        ((al_wrap(((W bor High) - 9042521604759584)) band High) =:= High) andalso
        ((al_wrap((W + 282578800148737)) band High) =:= 0)).

%% Returns t if s[i..n) holds no control bytes other than HTAB (obs-text remains valid). Fewer than seven bytes
%% left are first tested with the visible word ending at n: it may overlap bytes before i, but when it passes,
%% every byte left is visible, and when it fails the exact byte test decides.
% local
% -spec no_ctl_loop(string(), integer(), integer()) -> boolean().
no_ctl_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case (al_wrap((I + 7)) =< N) of
            true -> W = bytes_u56_at(S, I),
            High = 36170086419038336,
            case (((W band High) =:= 0) andalso
                ((al_wrap(((W bor High) - 9042521604759584)) band High) =:= High) andalso
                ((al_wrap((W + 282578800148737)) band High) =:= 0)) of
                true -> no_ctl_loop(S, al_wrap((I + 7)), N);
                false ->
                    case (not al_truthy(ctl_byte_p(al_at(S, I)))) of
                        true ->
                            no_ctl_loop(S, al_wrap((I + 1)), N);
                        false -> nil
                    end
            end;
            false -> case ((N >= 7) andalso al_truthy(visible_ascii_word_p(bytes_u56_at(S, al_wrap((N - 7)))))) of
                true -> true;
                false -> case al_truthy(ctl_byte_p(al_at(S, I))) of
                    true -> nil;
                    false -> no_ctl_loop(S, al_wrap((I + 1)), N)
                end
            end
        end
    end.

%% Fast OWS left trim: skips the common single SP followed by a non-OWS byte without entering the loop.
% local
% -spec fast_trim_left(string(), integer(), integer()) -> integer().
fast_trim_left(S, Lo, Hi) ->
    Lo1 = case ((Lo < Hi) andalso (al_at(S, Lo) =:= 32)) of
        true -> al_wrap((Lo + 1));
        false -> Lo
    end,
    case ((Lo1 < Hi) andalso (al_at(S, Lo1) =< 32)) of
        true -> trim_left_idx(S, Lo1, Hi);
        false -> Lo1
    end.

%% Fast OWS right trim: checks the last byte before entering the loop.
% local
% -spec fast_trim_right(string(), integer(), integer()) -> integer().
fast_trim_right(S, Lo, Hi) ->
    case ((Hi > Lo) andalso (al_at(S, al_wrap((Hi - 1))) =< 32)) of
        true -> trim_right_idx(S, Lo, Hi);
        false -> Hi
    end.

%% Fast zero-loop RFC 9112 field-value CTL check over s[lo..hi): 1-2 SWAR 7-byte visible-ASCII tests cover
%% lengths 0..14 inline (falling back to no-ctl-loop for HTAB, obs-text, CTLs, or longer values).
% local
% -spec fast_no_ctl_p(string(), integer(), integer()) -> boolean().
fast_no_ctl_p(S, Lo, Hi) ->
    Vlen = al_wrap((Hi - Lo)),
    case (Vlen =< 0) of
        true -> true;
        false -> case (Vlen =< 7) of
            true -> case ((Hi >= 7) andalso al_truthy(visible_ascii_word_p(bytes_u56_at(S, al_wrap((Hi - 7)))))) of
                true -> true;
                false -> no_ctl_loop(S, Lo, Hi)
            end;
            false -> case (Vlen =< 14) of
                true -> case (al_truthy(visible_ascii_word_p(bytes_u56_at(S, Lo))) andalso
                    al_truthy(visible_ascii_word_p(bytes_u56_at(S, al_wrap((Hi - 7)))))) of
                    true -> true;
                    false -> no_ctl_loop(S, Lo, Hi)
                end;
                false -> no_ctl_loop(S, Lo, Hi)
            end
        end
    end.

%% Validates the text after chunk-size digits: end of line, or optional SP/HTAB then a ';' extension.
%% Trailing whitespace without an extension and any junk byte are rejected (RFC 9112 7.1).
% local
% -spec chunk_ext_ok_p(string(), integer(), integer(), boolean()) -> boolean().
chunk_ext_ok_p(S, I, N, SawWs) ->
    case (I >= N) of
        true -> (not al_truthy(SawWs));
        false ->
            B = al_at(S, I),
            case ((B =:= 32) orelse (B =:= 9)) of
                true -> chunk_ext_ok_p(S, al_wrap((I + 1)), N, true);
                false -> case (B =:= 59) of
                    true -> no_ctl_loop(S, al_wrap((I + 1)), N);
                    false -> nil
                end
            end
    end.

%% Parses leading ASCII hex digits of a chunk-size line, returning (values size ext-bytes) or (values -1 0) on error.
%% Rejects sizes above 2^60-1 so a lenient front end and this parser can never disagree on chunk boundaries.
% local
% -spec parse_hex_loop(string(), integer(), integer(), integer(), integer()) -> {integer(), integer()}.
parse_hex_loop(S, I, N, Acc, Digits) ->
    case (I >= N) of
        true ->
            case (Digits > 0) of
                true -> {values, Acc, 0};
                false -> {values, -1, 0}
            end;
        false ->
            V = hex_digit_val(al_at(S, I)),
            case (V >= 0) of
                true -> case (Acc > 72057594037927935) of
                    true -> {values, -1, 0};
                    false -> parse_hex_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 16)) + V)), al_wrap((Digits + 1)))
                end;
                false -> case ((Digits > 0) andalso al_truthy(chunk_ext_ok_p(S, I, N, nil))) of
                    true -> {values, Acc, al_wrap((N - I))};
                    false -> {values, -1, 0}
                end
            end
    end.

%% Parses an HTTP/1.1 chunk-size line directly from s[lo..hi) without slicing.
% local
% -spec parse_hex_int_ext_range(string(), integer(), integer()) -> {integer(), integer()}.
parse_hex_int_ext_range(S, Lo, Hi) ->
    case (Lo >= Hi) of
        true -> {values, -1, 0};
        false -> parse_hex_loop(S, Lo, Hi, 0, 0)
    end.

%% Encodes a single 0..15 nibble into its lowercase ASCII hex byte string.
% local
% -spec nibble_to_hex(integer()) -> string().
nibble_to_hex(D) ->
    bytes_byte(
        case (D < 10) of
            true -> al_wrap((48 + D));
            false -> al_wrap((87 + D))
        end
    ).

%% Builds reversed lowercase hex digit chunks for positive integer n.
% local
% -spec int_to_hex_loop(integer(), list(string())) -> string().
int_to_hex_loop(N, Acc) ->
    case (N =:= 0) of
        true -> bytes_concat(Acc);
        false -> int_to_hex_loop(al_div(N, 16), al_cons(nibble_to_hex(al_mod(N, 16)), Acc))
    end.

%% Formats a non-negative integer as a lowercase hexadecimal string.
% -spec int_to_hex(integer()) -> string().
int_to_hex(N) ->
    case (N =< 0) of
        true -> "0";
        false -> int_to_hex_loop(N, nil)
    end.

%% Returns t if string s begins with prefix.
% -spec starts_with_p(string(), string()) -> boolean().
starts_with_p(S, Prefix) ->
    Ns = al_len(S),
    Np = al_len(Prefix),
    case (Np =< Ns) of true -> string_eq_at(S, 0, Prefix); false -> nil end.

%% Returns the standard HTTP/1.1 reason phrase for status code.
% local
% -spec status_reason(integer()) -> string().
status_reason(Code) ->
    case Code of
        200 -> "OK";
        201 -> "Created";
        202 -> "Accepted";
        204 -> "No Content";
        301 -> "Moved Permanently";
        302 -> "Found";
        304 -> "Not Modified";
        307 -> "Temporary Redirect";
        308 -> "Permanent Redirect";
        400 -> "Bad Request";
        401 -> "Unauthorized";
        403 -> "Forbidden";
        404 -> "Not Found";
        405 -> "Method Not Allowed";
        408 -> "Request Timeout";
        409 -> "Conflict";
        413 -> "Content Too Large";
        422 -> "Unprocessable Content";
        429 -> "Too Many Requests";
        431 -> "Request Header Fields Too Large";
        500 -> "Internal Server Error";
        501 -> "Not Implemented";
        502 -> "Bad Gateway";
        503 -> "Service Unavailable";
        504 -> "Gateway Timeout";
        _ -> "OK"
    end.

%% Returns a pre-formatted HTTP/1.1 status line for common status codes, or formats one on demand.
% -spec format_status_line(integer()) -> string().
format_status_line(Code) ->
    case Code of
        200 -> "HTTP/1.1 200 OK\r\n";
        201 -> "HTTP/1.1 201 Created\r\n";
        202 -> "HTTP/1.1 202 Accepted\r\n";
        204 -> "HTTP/1.1 204 No Content\r\n";
        301 -> "HTTP/1.1 301 Moved Permanently\r\n";
        302 -> "HTTP/1.1 302 Found\r\n";
        304 -> "HTTP/1.1 304 Not Modified\r\n";
        400 -> "HTTP/1.1 400 Bad Request\r\n";
        401 -> "HTTP/1.1 401 Unauthorized\r\n";
        403 -> "HTTP/1.1 403 Forbidden\r\n";
        404 -> "HTTP/1.1 404 Not Found\r\n";
        405 -> "HTTP/1.1 405 Method Not Allowed\r\n";
        413 -> "HTTP/1.1 413 Content Too Large\r\n";
        431 -> "HTTP/1.1 431 Request Header Fields Too Large\r\n";
        500 -> "HTTP/1.1 500 Internal Server Error\r\n";
        503 -> "HTTP/1.1 503 Service Unavailable\r\n";
        _ -> C = case ((Code >= 100) andalso (Code =< 999)) of
            true -> Code;
            false -> 200
        end,
        ("HTTP/1.1 " ++ al_str(C) ++ " " ++ status_reason(C) ++ "\r\n")
    end.

%% Folds A-Z onto a-z in every lane of w, a 7-byte word of ASCII bytes (high bits clear): adding 0x3F sets a
%% lane's high bit exactly when it is at least 0x41 and adding 0x25 exactly when it is above 0x5A, and no lane
%% carries into the next, so the lanes that differ there are the uppercase letters, which gain 0x20.
% local
% -spec ascii_lower_word(integer()) -> integer().
ascii_lower_word(W) ->
    (W bor (((al_wrap((W + 17802464409370431)) bxor al_wrap((W + 10455415605503269))) band 36170086419038336) bsr 2)).

%% Case-insensitive ASCII equality check of raw[lo..hi) against lowercase literal target, 7 bytes at a time while
%% the raw bytes are ASCII (only A-Z fold, as in the byte step).
% local
% -spec eq_ci_slice_loop(string(), integer(), string(), integer(), integer()) -> boolean().
eq_ci_slice_loop(Raw, Lo, Target, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case ((al_wrap((I + 7)) =< N) andalso
            ((bytes_u56_at(Raw, al_wrap((Lo + I))) band 36170086419038336) =:= 0)) of
            true -> case (ascii_lower_word(bytes_u56_at(Raw, al_wrap((Lo + I)))) =:= bytes_u56_at(Target, I)) of
                true ->
                    eq_ci_slice_loop(Raw, Lo, Target, al_wrap((I + 7)), N);
                false -> nil
            end;
            false -> B0 = al_at(Raw, al_wrap((Lo + I))),
            B = case ((B0 >= 65) andalso (B0 =< 90)) of
                true -> al_wrap((B0 + 32));
                false -> B0
            end,
            case (B =:= al_at(Target, I)) of
                true ->
                    eq_ci_slice_loop(Raw, Lo, Target, al_wrap((I + 1)), N);
                false -> nil
            end
        end
    end.

%% Returns t if raw[lo..hi) equals lowercase ASCII string target case-insensitively.
% local
% -spec eq_ci_slice_p(string(), integer(), integer(), string()) -> boolean().
eq_ci_slice_p(Raw, Lo, Hi, Target) ->
    N = al_len(Target),
    case (al_wrap((Hi - Lo)) =:= N) of
        true ->
            case string_eq_at(Raw, Lo, Target) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    eq_ci_slice_loop(Raw, Lo, Target, 0, N)
            end;
        false -> nil
    end.

%% Case-insensitive match of field-name bytes raw[lo..lo+n) against target, a lowercase name of letters and '-' of
%% length n. OR-ing 0x20 folds an ASCII letter onto its lowercase form and keeps '-'; the only other byte that
%% folds onto either is CR (onto '-'), and a field name never holds one, so folded 4-byte words compare exactly.
% local
% -spec ci_name_eq_loop(string(), integer(), string(), integer(), integer()) -> boolean().
ci_name_eq_loop(Raw, Lo, Target, I, N) ->
    case (al_wrap((I + 4)) =< N) of
        true -> case ((bytes_u32_at(Raw, al_wrap((Lo + I))) bor 538976288) =:= bytes_u32_at(Target, I)) of
            true ->
                ci_name_eq_loop(Raw, Lo, Target, al_wrap((I + 4)), N);
            false -> nil
        end;
        false -> case (I < N) of
            true -> case ((al_at(Raw, al_wrap((Lo + I))) bor 32) =:= al_at(Target, I)) of
                true ->
                    ci_name_eq_loop(Raw, Lo, Target, al_wrap((I + 1)), N);
                false -> nil
            end;
            false -> true
        end
    end.

%% Returns target when field name raw[lo..lo+len(target)) equals it case-insensitively (see ci-name-eq-loop).
% local
% -spec ci_name_match(string(), integer(), string()) -> string() | nil.
ci_name_match(Raw, Lo, Target) ->
    case al_truthy(ci_name_eq_loop(Raw, Lo, Target, 0, al_len(Target))) of
        true -> Target;
        false -> nil
    end.

%% Recognizes common field-name tokens in place, avoiding a token scan or a lowercase copy. The caller passes a
%% name range with no CR, as ci-name-eq-loop requires; a matched name proves token syntax.
% local
% -spec common_header_name(string(), integer(), integer()) -> string() | nil.
common_header_name(Raw, Lo, Hi) ->
    case al_wrap((Hi - Lo)) of
        4 -> ci_name_match(Raw, Lo, "host");
        6 -> B = (al_at(Raw, Lo) bor 32),
        case (B =:= 97) of
            true -> ci_name_match(Raw, Lo, "accept");
            false -> case (B =:= 99) of
                true -> ci_name_match(Raw, Lo, "cookie");
                false -> case (B =:= 111) of
                    true -> ci_name_match(Raw, Lo, "origin");
                    false -> nil
                end
            end
        end;
        7 -> B_1 = (al_at(Raw, Lo) bor 32),
        case (B_1 =:= 114) of
            true -> ci_name_match(Raw, Lo, "referer");
            false -> case (B_1 =:= 117) of
                true -> ci_name_match(Raw, Lo, "upgrade");
                false -> nil
            end
        end;
        10 -> B_2 = (al_at(Raw, Lo) bor 32),
        case (B_2 =:= 99) of
            true -> ci_name_match(Raw, Lo, "connection");
            false -> case (B_2 =:= 117) of
                true -> ci_name_match(Raw, Lo, "user-agent");
                false -> case (B_2 =:= 115) of
                    true -> ci_name_match(Raw, Lo, "set-cookie");
                    false -> nil
                end
            end
        end;
        12 -> B_3 = (al_at(Raw, Lo) bor 32),
        case (B_3 =:= 99) of
            true -> ci_name_match(Raw, Lo, "content-type");
            false -> case (B_3 =:= 120) of
                true -> ci_name_match(Raw, Lo, "x-request-id");
                false -> nil
            end
        end;
        13 -> B_4 = (al_at(Raw, Lo) bor 32),
        case (B_4 =:= 97) of
            true -> ci_name_match(Raw, Lo, "authorization");
            false -> case (B_4 =:= 99) of
                true -> ci_name_match(Raw, Lo, "cache-control");
                false -> nil
            end
        end;
        14 -> ci_name_match(Raw, Lo, "content-length");
        15 -> B_5 = (al_at(Raw, Lo) bor 32),
        case (B_5 =:= 97) of
            true -> ci_name_match(Raw, Lo, "accept-encoding");
            false -> case (B_5 =:= 120) of
                true -> ci_name_match(Raw, Lo, "x-forwarded-for");
                false -> nil
            end
        end;
        17 -> ci_name_match(Raw, Lo, "transfer-encoding");
        _ -> nil
    end.

%% Returns t if byte b is an RFC 9110 tchar (field-name and method token constituent): ALPHA, DIGIT and
%% !#$%&'*+-.^_`|~, tested by byte range so a letter costs two or three compares.
% local
% -spec tchar_p(integer()) -> boolean().
tchar_p(B) ->
    case (B >= 97) of
        true -> ((B =< 122) orelse (B =:= 124) orelse (B =:= 126));
        false -> case (B >= 65) of
            true -> ((B =< 90) orelse (B =:= 94) orelse (B =:= 95) orelse (B =:= 96));
            false -> case (B >= 48) of
                true -> (B =< 57);
                false -> ((B =:= 45) orelse
                    (B =:= 46) orelse
                    (B =:= 33) orelse
                    (B =:= 35) orelse
                    (B =:= 36) orelse
                    (B =:= 37) orelse
                    (B =:= 38) orelse
                    (B =:= 39) orelse
                    (B =:= 42) orelse
                    (B =:= 43))
            end
        end
    end.

%% Returns t if every byte of s[i..n) is a tchar. Letters (OR-ing 0x20 folds exactly A-Z onto a-z) and '-',
%% nearly every field-name byte, are tested inline before the full tchar-p class test.
% local
% -spec token_loop(string(), integer(), integer()) -> boolean().
token_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            B = al_at(S, I),
            F = (B bor 32),
            case (((F >= 97) andalso (F =< 122)) orelse (B =:= 45) orelse al_truthy(tchar_p(B))) of
                true ->
                    token_loop(S, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Returns t if s[lo..hi) is a non-empty RFC 9110 token.
% local
% -spec token_range_p(string(), integer(), integer()) -> boolean().
token_range_p(S, Lo, Hi) ->
    case (Lo < Hi) of true -> token_loop(S, Lo, Hi); false -> nil end.

%% Validate unknown field names before normalizing; a known name already proves token syntax.
% local
% -spec parse_header_name(string(), integer(), integer()) -> string() | nil.
parse_header_name(Raw, Lo, Hi) ->
    Known = common_header_name(Raw, Lo, Hi),
    case al_truthy(Known) of
        true -> Known;
        false -> case al_truthy(token_range_p(Raw, Lo, Hi)) of
            true -> ascii_lower(al_sub(Raw, Lo, Hi));
            false -> nil
        end
    end.

%% Returns t if s[i..n) has no byte that could split a request line (SP, HTAB, CTL, or DEL).
% local
% -spec atom_loop(string(), integer(), integer()) -> boolean().
atom_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            B = al_at(S, I),
            ((B =< 32) orelse (B =:= 127))
        end) of
            true -> nil;
            false -> atom_loop(S, al_wrap((I + 1)), N)
        end
    end.

%% Returns t if s is non-empty and safe to place between spaces of an HTTP request line or in Host.
% -spec wire_atom_p(string()) -> boolean().
wire_atom_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) > 0) of true -> atom_loop(S, 0, al_len(S)); false -> nil end;
        false -> nil
    end.

%% Returns t if every LF found in s at or after pos is directly preceded by CR.
% local
% -spec lf_paired_loop(string(), integer()) -> boolean().
lf_paired_loop(S, Pos) ->
    I = bytes_find_byte(S, Pos, 10),
    case (I < 0) of
        true -> true;
        false -> case ((I =:= 0) orelse (not (al_at(S, al_wrap((I - 1))) =:= 13))) of
            true -> nil;
            false -> lf_paired_loop(S, al_wrap((I + 1)))
        end
    end.

%% Returns t if every CR found in s[pos..n) is directly followed by LF.
% local
% -spec cr_paired_loop(string(), integer(), integer()) -> boolean().
cr_paired_loop(S, Pos, N) ->
    I = bytes_find_byte(S, Pos, 13),
    case (I < 0) of
        true -> true;
        false -> case ((al_wrap((I + 1)) >= N) orelse (not (al_at(S, al_wrap((I + 1))) =:= 10))) of
            true -> nil;
            false -> cr_paired_loop(S, al_wrap((I + 1)), N)
        end
    end.

%% Returns t if a request head has no NUL byte and no bare CR or bare LF, so every recipient that
%% honors bare LF line ends or NUL truncation sees exactly the same field lines as this parser.
% local
% -spec head_framing_ok_p(string()) -> boolean().
head_framing_ok_p(Blk) ->
    case (bytes_find_byte(Blk, 0, 0) < 0) of
        true ->
            case al_truthy(cr_paired_loop(Blk, 0, al_len(Blk))) of
                true ->
                    lf_paired_loop(Blk, 0);
                false -> nil
            end;
        false -> nil
    end.

%% Prefixes ", " separators onto duplicate field values given newest-first, yielding arrival order.
% local
% -spec dup_chunks_loop(list(string()), list(string())) -> list(string()).
dup_chunks_loop(RevExtras, Acc) ->
    case (RevExtras =:= nil orelse RevExtras =:= []) of
        true -> Acc;
        false -> dup_chunks_loop(al_cdr(RevExtras), [", " | al_cons(al_car(RevExtras), Acc)])
    end.

%% Rewrites each duplicated field in acc to its values joined by ", " in arrival order; Set-Cookie becomes
%% a list instead, since a cookie's Expires attribute holds a comma (RFC 9110 5.3).
% local
% -spec merge_dups_loop(httpheaders(), #{string() => list(string())}, list(string())) -> httpheaders().
merge_dups_loop(Acc, Dups, Keys) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            Cur = maps:get(K, Acc, nil),
            First = case is_list(Cur) of
                true -> Cur;
                false -> ""
            end,
            Nv = case (K =:= "set-cookie") of
                true -> al_cons(First, lists:reverse(maps:get(K, Dups, nil)));
                false -> bytes_concat(al_cons(First, dup_chunks_loop(maps:get(K, Dups, nil), nil)))
            end,
            merge_dups_loop(al_put(Acc, K, Nv), Dups, al_cdr(Keys))
    end.

%% Parses header lines from raw[pos..n) into a map keyed by interned lowercase names, joining repeated
%% fields as merge-dups-loop does. Allocate the duplicate buffer only when a field repeats.
%% The first CR must be followed by LF within the range; token and value checks reject bare LF and
%% obs-fold. The final field line ends at n because the caller has already found the head delimiter.
% local
% -spec parse_headers_loop(string(), integer(), integer(), httpheaders(), #{string() => list(string())} | nil, boolean()) -> httpheaders() | nil.
parse_headers_loop(Raw, Pos, N, Acc, Dups, RejectDupHost) ->
    case (Pos >= N) of
        true ->
            case (Dups =:= nil orelse Dups =:= []) of
                true -> Acc;
                false -> merge_dups_loop(Acc, Dups, maps:keys(Dups))
            end;
        false ->
            Cr = bytes_find_byte(Raw, Pos, 13),
            Eol = case ((Cr >= 0) andalso (Cr < N)) of
                true -> Cr;
                false -> N
            end,
            NextPos = al_wrap((Eol + 2)),
            case ((Eol < N) andalso
                ((al_wrap((Eol + 1)) >= N) orelse (not (al_at(Raw, al_wrap((Eol + 1))) =:= 10)))) of
                true -> nil;
                false -> case (Eol =:= Pos) of
                    true -> parse_headers_loop(Raw, NextPos, N, Acc, Dups, RejectDupHost);
                    false -> Colon = bytes_find_byte(Raw, Pos, 58),
                    K = case ((Colon > Pos) andalso (Colon < Eol)) of
                        true -> parse_header_name(Raw, Pos, Colon);
                        false -> nil
                    end,
                    case ((K =:= nil orelse K =:= []) orelse
                        (not al_truthy(fast_no_ctl_p(Raw, al_wrap((Colon + 1)), Eol)))) of
                        true -> nil;
                        false ->
                            Vlo = fast_trim_left(Raw, al_wrap((Colon + 1)), Eol),
                            Vhi = fast_trim_right(Raw, Vlo, Eol),
                            V = case (Vlo >= Vhi) of
                                true -> "";
                                false -> case ((K =:= "connection") andalso
                                    (al_wrap((Vhi - Vlo)) =:= 10) andalso
                                    al_truthy(string_eq_at(Raw, Vlo, "keep-alive"))) of
                                    true -> "keep-alive";
                                    false -> case ((K =:= "connection") andalso
                                        (al_wrap((Vhi - Vlo)) =:= 5) andalso
                                        al_truthy(string_eq_at(Raw, Vlo, "close"))) of
                                        true -> "close";
                                        false -> al_sub(Raw, Vlo, Vhi)
                                    end
                                end
                            end,
                            case al_null(maps:get(K, Acc, nil)) of
                                true -> parse_headers_loop(Raw, NextPos, N, maps:put(K, V, Acc), Dups, RejectDupHost);
                                false -> case (al_truthy(RejectDupHost) andalso (K =:= "host")) of
                                    true -> nil;
                                    false -> Extras = case (Dups =:= nil orelse Dups =:= []) of
                                        true -> #{};
                                        false -> Dups
                                    end,
                                    parse_headers_loop(
                                        Raw,
                                        NextPos,
                                        N,
                                        Acc,
                                        maps:put(K, al_cons(V, maps:get(K, Extras, nil)), Extras),
                                        RejectDupHost
                                    )
                                end
                            end
                    end
                end
            end
    end.

%% Returns a canonical static method string when raw[lo..hi) matches a common HTTP method.
% local
% -spec intern_method(string(), integer(), integer()) -> string().
intern_method(Raw, Lo, Hi) ->
    N = al_wrap((Hi - Lo)),
    case ((N =:= 3) andalso al_truthy(string_eq_at(Raw, Lo, "GET"))) of
        true -> "GET";
        false -> case ((N =:= 4) andalso al_truthy(string_eq_at(Raw, Lo, "POST"))) of
            true -> "POST";
            false -> case ((N =:= 4) andalso al_truthy(string_eq_at(Raw, Lo, "HEAD"))) of
                true -> "HEAD";
                false -> case ((N =:= 3) andalso al_truthy(string_eq_at(Raw, Lo, "PUT"))) of
                    true -> "PUT";
                    false -> case ((N =:= 6) andalso al_truthy(string_eq_at(Raw, Lo, "DELETE"))) of
                        true -> "DELETE";
                        false -> al_sub(Raw, Lo, Hi)
                    end
                end
            end
        end
    end.

%% Returns the canonical static string for common HTTP methods so router dispatch matches by pointer identity.
% -spec http_intern_method(string()) -> string().
http_intern_method(M) ->
    case (M =:= "GET") of
        true -> "GET";
        false -> case (M =:= "POST") of
            true -> "POST";
            false -> case (M =:= "HEAD") of
                true -> "HEAD";
                false -> case (M =:= "PUT") of
                    true -> "PUT";
                    false -> case (M =:= "DELETE") of
                        true -> "DELETE";
                        false -> M
                    end
                end
            end
        end
    end.

%% Exported exact RFC 9112 CTL check over s[lo..hi) (cold fallback when inline SWAR check sees non-visible bytes).
% -spec http_no_ctl_p(string(), integer(), integer()) -> boolean().
http_no_ctl_p(S, Lo, Hi) ->
    no_ctl_loop(S, Lo, Hi).

%% Exported OWS left trim over s[lo..hi) (cold fallback for multi-space or HTAB values).
% -spec http_trim_left(string(), integer(), integer()) -> integer().
http_trim_left(S, Lo, Hi) ->
    trim_left_idx(S, Lo, Hi).

%% Exported OWS right trim over s[lo..hi) (cold fallback for trailing OWS values).
% -spec http_trim_right(string(), integer(), integer()) -> integer().
http_trim_right(S, Lo, Hi) ->
    trim_right_idx(S, Lo, Hi).

%% Exported common prefix length over a[i..n) and b[i..n) (cold fallback when last byte of varied value matches).
% -spec http_common_prefix_len(string(), string(), integer(), integer()) -> integer().
http_common_prefix_len(A, B, I, N) ->
    common_prefix_len(A, B, I, N).

%% Returns a canonical static HTTP version string when raw[lo..hi) matches HTTP/1.1 or HTTP/1.0.
% local
% -spec intern_version(string(), integer(), integer()) -> string().
intern_version(Raw, Lo, Hi) ->
    N = al_wrap((Hi - Lo)),
    case ((N =:= 8) andalso al_truthy(string_eq_at(Raw, Lo, "HTTP/1.1"))) of
        true -> "HTTP/1.1";
        false -> case ((N =:= 8) andalso al_truthy(string_eq_at(Raw, Lo, "HTTP/1.0"))) of
            true -> "HTTP/1.0";
            false -> al_sub(Raw, Lo, Hi)
        end
    end.

%% Returns t if raw[lo..hi) is "HTTP/1." followed by a single minor-version digit.
% local
% -spec http1_version_range_p(string(), integer(), integer()) -> boolean().
http1_version_range_p(Raw, Lo, Hi) ->
    case (al_wrap((Hi - Lo)) =:= 8) of
        true ->
            case al_truthy(string_eq_at(Raw, Lo, "HTTP/1.")) of
                true ->
                    begin
                        D = al_at(Raw, al_wrap((Lo + 7))),
                        ((D >= 48) andalso (D =< 57))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validate the bounded request target while finding its first '?'. Return end when there is no query.
% local
% -spec request_query_offset(string(), integer(), integer()) -> integer().
request_query_offset(Raw, Pos, End) ->
    case (Pos >= End) of
        true -> End;
        false ->
            B = al_at(Raw, Pos),
            case ((B =< 32) orelse (B =:= 127)) of
                true -> -1;
                false -> case (B =:= 63) of
                    true -> case al_truthy(atom_loop(Raw, al_wrap((Pos + 1)), End)) of
                        true -> Pos;
                        false -> -1
                    end;
                    false -> request_query_offset(Raw, al_wrap((Pos + 1)), End)
                end
            end
    end.

%% Returns old when raw[lo..hi) repeats its bytes, else a fresh copy of that range, so a request target that
%% repeats the previous one on the connection shares its string and needs no record update.
% local
% -spec reuse_range(string(), integer(), integer(), string()) -> string().
reuse_range(Raw, Lo, Hi, Old) ->
    case ((al_len(Old) =:= al_wrap((Hi - Lo))) andalso al_truthy(string_eq_at(Raw, Lo, Old))) of
        true -> Old;
        false -> al_sub(Raw, Lo, Hi)
    end.

%% The fixed-width HTTP version places the second space without scanning the target twice.
%% Common methods prove their token by matching the literal; other methods still need validation.
%% old-path and old-query are the previous request's target parts ("" when none), reused when repeated.
% local
% -spec parse_request_line_range(string(), integer(), integer(), string(), string()) -> reqline().
parse_request_line_range(Raw, Start, N, OldPath, OldQuery) ->
    Known = case al_truthy(string_eq_at(Raw, Start, "GET ")) of
        true -> "GET";
        false -> case al_truthy(string_eq_at(Raw, Start, "POST ")) of
            true -> "POST";
            false -> case al_truthy(string_eq_at(Raw, Start, "HEAD ")) of
                true -> "HEAD";
                false -> case al_truthy(string_eq_at(Raw, Start, "PUT ")) of
                    true -> "PUT";
                    false -> nil
                end
            end
        end
    end,
    Sp1 = case (Known =:= nil orelse Known =:= []) of
        true -> bytes_find_byte(Raw, Start, 32);
        false -> al_wrap((Start + al_len(Known)))
    end,
    Tlo = al_wrap((Sp1 + 1)),
    Sp2 = al_wrap((N - 9)),
    case (not ((Sp1 > Start) andalso
        (Tlo < Sp2) andalso
        (al_at(Raw, Sp2) =:= 32) andalso
        (al_truthy(Known) orelse al_truthy(token_range_p(Raw, Start, Sp1))) andalso
        al_truthy(http1_version_range_p(Raw, al_wrap((Sp2 + 1)), N)))) of
        true -> al_vec([err, "bad request line", "", "", ""]);
        false ->
            Qidx = request_query_offset(Raw, Tlo, Sp2),
            case (Qidx < 0) of
                true -> al_vec([err, "bad request line", "", "", ""]);
                false ->
                    al_vec([
                        ok,
                        case (Known =:= nil orelse Known =:= []) of
                            true -> intern_method(Raw, Start, Sp1);
                            false -> Known
                        end,
                        reuse_range(Raw, Tlo, Qidx, OldPath),
                        case (Qidx =:= Sp2) of
                            true -> "";
                            false -> reuse_range(Raw, al_wrap((Qidx + 1)), Sp2, OldQuery)
                        end,
                        case al_at(Raw, al_wrap((N - 1))) of
                            49 -> "HTTP/1.1";
                            48 -> "HTTP/1.0";
                            _ -> al_sub(Raw, al_wrap((Sp2 + 1)), N)
                        end
                    ])
            end
    end.

%% Returns t if s[lo..hi) is an exact 3-digit HTTP status code in 100..999.
% local
% -spec status_code_digits_p(string(), integer(), integer()) -> boolean().
status_code_digits_p(S, Lo, Hi) ->
    case (al_wrap((Hi - Lo)) =:= 3) of
        true ->
            begin
                D0 = al_at(S, Lo),
                D1 = al_at(S, al_wrap((Lo + 1))),
                D2 = al_at(S, al_wrap((Lo + 2))),
                ((D0 >= 49) andalso
                    (D0 =< 57) andalso
                    (D1 >= 48) andalso
                    (D1 =< 57) andalso
                    (D2 >= 48) andalso
                    (D2 =< 57))
            end;
        false -> nil
    end.

%% Parses an HTTP/1.x status line strictly into #('ok version status reason) or #('err detail 0 "").
% -spec parse_status_line(string()) -> statusline().
parse_status_line(Line) ->
    N = al_len(Line),
    Sp1 = bytes_find_byte(Line, 0, 32),
    case ((Sp1 =< 0) orelse (not al_truthy(http1_version_range_p(Line, 0, Sp1)))) of
        true -> al_vec([err, "bad status line", 0, ""]);
        false ->
            Sp2 = bytes_find_byte(Line, al_wrap((Sp1 + 1)), 32),
            CodeLo = al_wrap((Sp1 + 1)),
            CodeHi = case (Sp2 >= 0) of
                true -> Sp2;
                false -> N
            end,
            Rlo = case (Sp2 >= 0) of
                true -> al_wrap((Sp2 + 1));
                false -> N
            end,
            case ((not al_truthy(status_code_digits_p(Line, CodeLo, CodeHi))) orelse
                (not al_truthy(no_ctl_loop(Line, Rlo, N)))) of
                true -> al_vec([err, "invalid status code", 0, ""]);
                false ->
                    Code = al_wrap((al_wrap((al_wrap((al_at(Line, CodeLo) - 48)) * 100)) + al_wrap((al_wrap((al_wrap((al_at(Line, al_wrap((CodeLo + 1))) - 48)) * 10)) + al_wrap((al_at(Line, al_wrap((CodeLo + 2))) - 48)))))),
                    al_vec([
                        ok,
                        intern_version(Line, 0, Sp1),
                        Code,
                        case (Rlo < N) of
                            true -> al_sub(Line, Rlo, N);
                            false -> ""
                        end
                    ])
            end
    end.

%% Scans comma-separated HTTP header tokens in val[pos..n) for an exact case-insensitive match to target-lower.
% local
% -spec header_has_token_ci_loop(string(), integer(), integer(), string()) -> boolean().
header_has_token_ci_loop(Val, Pos, N, TargetLower) ->
    case (Pos >= N) of
        true -> nil;
        false ->
            Comma = bytes_find_byte(Val, Pos, 44),
            SegEnd = case (Comma >= 0) of
                true -> Comma;
                false -> N
            end,
            Lo = trim_left_idx(Val, Pos, SegEnd),
            Hi = trim_right_idx(Val, Lo, SegEnd),
            case al_truthy(eq_ci_slice_p(Val, Lo, Hi, TargetLower)) of
                true -> true;
                false -> case (Comma < 0) of
                    true -> nil;
                    false -> header_has_token_ci_loop(Val, al_wrap((Comma + 1)), N, TargetLower)
                end
            end
    end.

%% Returns t if comma-separated HTTP header value val contains exact token target-lower (case-insensitive).
% local
% -spec header_has_token_ci_p(string(), string()) -> boolean().
header_has_token_ci_p(Val, TargetLower) ->
    header_has_token_ci_loop(Val, 0, al_len(Val), TargetLower).

%% Determines whether an HTTP connection should be kept alive given version and lowercased headers.
% local
% -spec should_keep_alive_p(string(), httpheaders()) -> boolean().
should_keep_alive_p(Version, Headers) ->
    Conn0 = maps:get("connection", Headers, nil),
    Conn = case is_list(Conn0) of
        true -> Conn0;
        false -> ""
    end,
    case ((Conn =:= nil orelse Conn =:= []) orelse (al_len(Conn) =:= 0)) of
        true -> (not (Version =:= "HTTP/1.0"));
        false -> case ((Conn =:= "keep-alive") orelse (Conn =:= "Keep-Alive")) of
            true -> true;
            false -> case ((Conn =:= "close") orelse (Conn =:= "Close")) of
                true -> nil;
                false -> case al_truthy(header_has_token_ci_p(Conn, "close")) of
                    true -> nil;
                    false -> case (Version =:= "HTTP/1.0") of
                        true -> header_has_token_ci_p(Conn, "keep-alive");
                        false -> true
                    end
                end
            end
        end
    end.

%% Accepts URI unreserved and sub-delimiter bytes (ALPHA, DIGIT, -._~ and !$&'()*+,;=), tested by byte range;
%% duplicate Host lines are rejected separately.
% local
% -spec host_name_byte_p(integer()) -> boolean().
host_name_byte_p(B) ->
    case (B >= 97) of
        true -> ((B =< 122) orelse (B =:= 126));
        false -> case (B >= 65) of
            true -> ((B =< 90) orelse (B =:= 95));
            false -> case (B >= 48) of
                true -> ((B =< 57) orelse (B =:= 59) orelse (B =:= 61));
                false -> ((B =:= 45) orelse
                    (B =:= 46) orelse
                    (B =:= 33) orelse
                    (B =:= 36) orelse
                    ((B >= 38) andalso (B =< 44)))
            end
        end
    end.

%% Validates a URI registered name in place, including well-formed percent escapes.
% local
% -spec host_name_loop(string(), integer(), integer()) -> boolean().
host_name_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            B = al_at(S, I),
            case al_truthy(host_name_byte_p(B)) of
                true -> host_name_loop(S, al_wrap((I + 1)), N);
                false -> case (B =:= 37) of
                    true -> case (al_wrap((I + 2)) < N) of
                        true ->
                            case (hex_digit_val(al_at(S, al_wrap((I + 1)))) >= 0) of
                                true ->
                                    case (hex_digit_val(al_at(S, al_wrap((I + 2)))) >= 0) of
                                        true ->
                                            host_name_loop(S, al_wrap((I + 3)), N);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Checks a URI port's decimal syntax without imposing a machine-integer limit on the grammar.
% local
% -spec host_port_loop(string(), integer(), integer()) -> boolean().
host_port_loop(S, I, N) ->
    case (I >= N) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                B = al_at(S, I),
                case (B >= 48) of
                    true ->
                        case (B =< 57) of true -> host_port_loop(S, al_wrap((I + 1)), N); false -> nil end;
                    false -> nil
                end
            end
    end.

%% Checks the nonempty address suffix of an IPvFuture literal.
% local
% -spec host_future_address_loop(string(), integer(), integer()) -> boolean().
host_future_address_loop(S, I, End) ->
    case (I >= End) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                B = al_at(S, I),
                case (al_truthy(host_name_byte_p(B)) orelse (B =:= 58)) of
                    true ->
                        host_future_address_loop(S, al_wrap((I + 1)), End);
                    false -> nil
                end
            end
    end.

%% Checks the hex version before the separating dot in a bracketed IPvFuture literal.
% local
% -spec host_future_version_loop(string(), integer(), integer()) -> boolean().
host_future_version_loop(S, I, End) ->
    case (I < End) of
        true ->
            begin
                B = al_at(S, I),
                case (hex_digit_val(B) >= 0) of
                    true -> host_future_version_loop(S, al_wrap((I + 1)), End);
                    false -> case (B =:= 46) of
                        true -> case (I > 2) of
                            true ->
                                case (al_wrap((I + 1)) < End) of
                                    true ->
                                        host_future_address_loop(S, al_wrap((I + 1)), End);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end;
        false -> nil
    end.

%% Reuses TLS's IPv6 parser via exact IP identity matching rather than accepting malformed literals.
% local
% -spec host_ip_literal_p(string(), integer()) -> boolean().
host_ip_literal_p(S, End) ->
    First = al_at(S, 1),
    case ((First =:= 86) orelse (First =:= 118)) of
        true -> host_future_version_loop(S, 2, End);
        false ->
            Literal = al_sub(S, 0, al_wrap((End + 1))),
            case (bytes_find_byte(Literal, 1, 58) >= 0) of
                true ->
                    acr_tls:acr_tls_hostname_match(Literal, [Literal], "", true);
                false -> nil
            end
    end.

%% Detects an explicit target authority, for which an empty Host field is not valid.
% local
% -spec target_authority_p(string(), string()) -> boolean().
target_authority_p(Method, Path) ->
    case (Method =:= "CONNECT") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_truthy(starts_with_p(Path, "/"))) of
                true ->
                    begin
                        Colon = bytes_find_byte(Path, 0, 58),
                        First = al_wrap((Colon + 3)),
                        case (Colon > 0) of
                            true ->
                                case al_truthy(string_eq_at(Path, Colon, "://")) of
                                    true ->
                                        ((First < al_len(Path)) andalso (not (al_at(Path, First) =:= 47)));
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end
    end.

%% t when this request's Host value is nonempty and equals the one of pr, the previous request accepted on the
%% connection: request-host-ok-p already validated those bytes, and a nonempty value's validity depends on
%% them alone, so a client repeating its Host is not validated again on every request.
% local
% -spec host_repeats_p(httpparsereq() | nil, httpheaders()) -> boolean().
host_repeats_p(Pr, Headers) ->
    case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false ->
            H = maps:get("host", Headers, nil),
            Ph = maps:get("host", maps:get(':headers', Pr, nil), nil),
            (is_list(H) andalso is_list(Ph) andalso (al_len(H) > 0) andalso (H =:= Ph))
    end.

%% Validates the single Host field. HTTP/1.0 may omit it, and a target with no authority
%% may carry an explicitly empty value. The header parser has already removed outer OWS.
% local
% -spec request_host_ok_p(string(), string(), string(), httpheaders()) -> boolean().
request_host_ok_p(Version, Method, Path, Headers) ->
    Host = maps:get("host", Headers, nil),
    case (not is_list(Host)) of
        true ->
            case (Host =:= nil orelse Host =:= []) of
                true -> (Version =:= "HTTP/1.0");
                false -> nil
            end;
        false ->
            N = al_len(Host),
            case (N =:= 0) of
                true -> (not al_truthy(target_authority_p(Method, Path)));
                false -> case (al_at(Host, 0) =:= 91) of
                    true -> End = bytes_find_byte(Host, 1, 93),
                    After = al_wrap((End + 1)),
                    case (End > 1) of
                        true ->
                            case al_truthy(host_ip_literal_p(Host, End)) of
                                true ->
                                    case (After =:= N) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case (al_at(Host, After) =:= 58) of
                                                true ->
                                                    host_port_loop(Host, al_wrap((After + 1)), N);
                                                false -> nil
                                            end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> Colon = bytes_find_byte(Host, 0, 58),
                    End_1 = case (Colon < 0) of
                        true -> N;
                        false -> Colon
                    end,
                    case (End_1 > 0) of
                        true ->
                            case al_truthy(host_name_loop(Host, 0, End_1)) of
                                true ->
                                    case (End_1 =:= N) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            host_port_loop(Host, al_wrap((End_1 + 1)), N)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end
            end
    end.

%% Gather loop for read-header-range: accumulates chunks in O(N) and probes only (tail + chunk) for "\r\n\r\n".
% local
% !caps: !io
% -spec read_header_range_gather(integer(), list(string()), integer(), string(), integer(), integer()) -> {atom(), string(), integer(), integer()}.
read_header_range_gather(Fd, Parts, Pending, Tail, MaxBytes, TimeoutMs) ->
    case (Pending >= al_wrap((MaxBytes + 4))) of
        true -> al_vec(['too-large', "header too large", 0, 0]);
        false ->
            Rem = al_wrap((al_wrap((MaxBytes + 4)) - Pending)),
            Want = case (Rem < 4096) of
                true -> Rem;
                false -> 4096
            end,
            Chunk = acr_net:acr_tcp_read_opt(Fd, Want, TimeoutMs),
            case (Chunk =:= nil orelse Chunk =:= []) of
                true -> al_vec([timeout, "header read timeout", 0, 0]);
                false -> case (al_len(Chunk) =:= 0) of
                    true -> case (Pending =:= 0) of
                        true -> al_vec([eof, "clean eof", 0, 0]);
                        false -> al_vec(['eof-partial', "unexpected eof in headers", 0, 0])
                    end;
                    false -> Probe = case (al_len(Tail) =:= 0) of
                        true -> Chunk;
                        false -> (Tail ++ Chunk)
                    end,
                    K = string_find(Probe, "\r\n\r\n", 0),
                    NextParts = al_cons(Chunk, Parts),
                    NextPending = al_wrap((Pending + al_len(Chunk))),
                    case (K >= 0) of
                        true ->
                            Idx = al_wrap((al_wrap((Pending - al_len(Tail))) + K)),
                            case (Idx > MaxBytes) of
                                true -> al_vec(['too-large', "header too large", 0, 0]);
                                false -> al_vec([ok, dl_join(NextParts), Idx, 0])
                            end;
                        false -> read_header_range_gather(Fd, NextParts, NextPending, tls_tail(Probe, 3), MaxBytes, TimeoutMs)
                    end
                end
            end
    end.

%% Finds the delimiter from a pipeline cursor without copying the head. Multi-chunk reads accumulate
%% linearly via chunk lists and join once when "\r\n\r\n" arrives.
% local
% !caps: !io
% -spec read_header_range(integer(), string(), integer(), integer(), integer(), integer()) -> {atom(), string(), integer(), integer()}.
read_header_range(Fd, Buf, Start, MaxBytes, TimeoutMs, ScanFrom) ->
    Blen = al_len(Buf),
    Pending = al_wrap((Blen - Start)),
    Idx = case (Pending =:= 0) of
        true -> -1;
        false -> string_find(Buf, "\r\n\r\n", ScanFrom)
    end,
    case (Idx >= 0) of
        true -> case (al_wrap((Idx - Start)) > MaxBytes) of
            true -> al_vec(['too-large', "header too large", 0, 0]);
            false -> al_vec([ok, Buf, Idx, Start])
        end;
        false -> case (Pending >= al_wrap((MaxBytes + 4))) of
            true -> al_vec(['too-large', "header too large", 0, 0]);
            false -> case (Pending =:= 0) of
                true -> read_header_range_gather(Fd, nil, 0, "", MaxBytes, TimeoutMs);
                false -> Head = case (Start =:= 0) of
                    true -> Buf;
                    false -> al_sub(Buf, Start, Blen)
                end,
                read_header_range_gather(Fd, [Head], Pending, tls_tail(Head, 3), MaxBytes, TimeoutMs)
            end
        end
    end.

%% Extracts the body or pipeline bytes after the delimiter, sharing the empty string when possible.
% local
% -spec after_header(string(), integer()) -> string().
after_header(Buf, Idx) ->
    Start = al_wrap((Idx + 4)),
    N = al_len(Buf),
    case (Start =:= N) of
        true -> "";
        false -> al_sub(Buf, Start, N)
    end.

%% Materializes both parts for consumers that need an independent header string.
% !caps: !io
% -spec read_header_block(integer(), string(), integer(), integer(), integer()) -> rdres().
read_header_block(Fd, Buf, MaxBytes, TimeoutMs, ScanFrom) ->
    Hr = read_header_range(Fd, Buf, 0, MaxBytes, TimeoutMs, ScanFrom),
    case (al_at(Hr, 0) =:= ok) of
        true -> al_vec([ok, al_sub(al_at(Hr, 1), 0, al_at(Hr, 2)), after_header(al_at(Hr, 1), al_at(Hr, 2))]);
        false -> al_vec([al_at(Hr, 0), al_at(Hr, 1), ""])
    end.

%% Reads remaining bytes into reversed chunk list until exactly want bytes are collected.
% local
% !caps: !io
% -spec read_exact_loop(integer(), integer(), integer(), integer(), list(string())) -> rdres().
read_exact_loop(Fd, Want, Got, TimeoutMs, Chunks) ->
    case (Got >= Want) of
        true -> al_vec([ok, bytes_concat(lists:reverse(Chunks)), ""]);
        false ->
            Rem = al_wrap((Want - Got)),
            Ask = case (Rem < 16384) of
                true -> Rem;
                false -> 16384
            end,
            Chunk = acr_net:acr_tcp_read_opt(Fd, Ask, TimeoutMs),
            case ((Chunk =:= nil orelse Chunk =:= []) orelse (al_len(Chunk) =:= 0)) of
                true -> al_vec([err, "unexpected eof or timeout reading body", ""]);
                false -> read_exact_loop(Fd, Want, al_wrap((Got + al_len(Chunk))), TimeoutMs, al_cons(Chunk, Chunks))
            end
    end.

%% Reads exactly want bytes starting from buf then fd, returning #('ok body rest-buf) or #('err detail "").
% local
% !caps: !io
% -spec read_exact_body(integer(), string(), integer(), integer()) -> rdres().
read_exact_body(Fd, Buf, Want, TimeoutMs) ->
    Blen = al_len(Buf),
    case (Want =< 0) of
        true -> al_vec([ok, "", Buf]);
        false -> case (Blen >= Want) of
            true -> al_vec([ok, al_sub(Buf, 0, Want), al_sub(Buf, Want, Blen)]);
            false -> case (Blen =:= 0) of
                true -> read_exact_loop(Fd, Want, 0, TimeoutMs, nil);
                false -> read_exact_loop(Fd, Want, Blen, TimeoutMs, [Buf])
            end
        end
    end.

%% Gather loop for read-line-crlf: accumulates chunks in O(N) and probes only (tail + chunk) for "\r\n".
% local
% !caps: !io
% -spec read_line_crlf_gather(integer(), list(string()), integer(), string(), integer(), integer()) -> rdres().
read_line_crlf_gather(Fd, Parts, Total, Tail, MaxLine, TimeoutMs) ->
    case (Total >= al_wrap((MaxLine + 2))) of
        true -> al_vec([err, "line too long", ""]);
        false ->
            Rem = al_wrap((al_wrap((MaxLine + 2)) - Total)),
            Want = case (Rem < 1024) of
                true -> Rem;
                false -> 1024
            end,
            Chunk = acr_net:acr_tcp_read_opt(Fd, Want, TimeoutMs),
            case ((Chunk =:= nil orelse Chunk =:= []) orelse (al_len(Chunk) =:= 0)) of
                true -> al_vec([err, "unexpected eof or timeout reading line", ""]);
                false ->
                    Probe = case (al_len(Tail) =:= 0) of
                        true -> Chunk;
                        false -> (Tail ++ Chunk)
                    end,
                    K = string_find(Probe, "\r\n", 0),
                    NextParts = al_cons(Chunk, Parts),
                    NextTotal = al_wrap((Total + al_len(Chunk))),
                    case (K >= 0) of
                        true ->
                            Idx = al_wrap((al_wrap((Total - al_len(Tail))) + K)),
                            case (Idx > MaxLine) of
                                true -> al_vec([err, "line too long", ""]);
                                false ->
                                    Joined = dl_join(NextParts),
                                    al_vec([ok, al_sub(Joined, 0, Idx), al_sub(Joined, al_wrap((Idx + 2)), al_len(Joined))])
                            end;
                        false -> read_line_crlf_gather(Fd, NextParts, NextTotal, tls_tail(Probe, 1), MaxLine, TimeoutMs)
                    end
            end
    end.

%% Reads bytes until "\r\n" (bounded by max-line), returning #('ok line rest-buf) or #('err detail "").
% local
% !caps: !io
% -spec read_line_crlf(integer(), string(), integer(), integer(), integer()) -> rdres().
read_line_crlf(Fd, Buf, MaxLine, TimeoutMs, ScanFrom) ->
    Idx = string_find(Buf, "\r\n", ScanFrom),
    case (Idx >= 0) of
        true ->
            case (Idx > MaxLine) of
                true -> al_vec([err, "line too long", ""]);
                false -> al_vec([ok, al_sub(Buf, 0, Idx), al_sub(Buf, al_wrap((Idx + 2)), al_len(Buf))])
            end;
        false ->
            Blen = al_len(Buf),
            case (Blen >= al_wrap((MaxLine + 2))) of
                true -> al_vec([err, "line too long", ""]);
                false -> case (Blen =:= 0) of
                    true -> read_line_crlf_gather(Fd, nil, 0, "", MaxLine, TimeoutMs);
                    false -> read_line_crlf_gather(Fd, [Buf], Blen, tls_tail(Buf, 1), MaxLine, TimeoutMs)
                end
            end
    end.

%% Validates one non-empty chunked trailer line (RFC 9112 7.1.2): token name before ':',
%% no CTL bytes in value, and no forbidden framing/routing fields (Content-Length, Transfer-Encoding, Host).
% local
% -spec trailer_line_ok_p(string()) -> boolean().
trailer_line_ok_p(Line) ->
    N = al_len(Line),
    Colon = bytes_find_byte(Line, 0, 58),
    case (Colon > 0) of
        true ->
            case al_truthy(token_range_p(Line, 0, Colon)) of
                true ->
                    case al_truthy(no_ctl_loop(Line, al_wrap((Colon + 1)), N)) of
                        true ->
                            ((not al_truthy(eq_ci_slice_p(Line, 0, Colon, "content-length"))) andalso
                                (not al_truthy(eq_ci_slice_p(Line, 0, Colon, "transfer-encoding"))) andalso
                                (not al_truthy(eq_ci_slice_p(Line, 0, Colon, "host"))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Consumes trailing chunked headers until an empty CRLF line, returning #('ok "" rest-buf) or #('err detail "").
%% Rejects non-header, obs-fold, CTL-bearing, or forbidden framing trailer lines.
% local
% !caps: !io
% -spec consume_trailers(integer(), string(), integer(), integer()) -> rdres().
consume_trailers(Fd, Buf, TimeoutMs, MaxLines) ->
    case (MaxLines =< 0) of
        true -> al_vec([err, "too many trailer lines", ""]);
        false ->
            Lr = read_line_crlf(Fd, Buf, 8192, TimeoutMs, 0),
            case (not (al_at(Lr, 0) =:= ok)) of
                true -> Lr;
                false ->
                    Line = al_at(Lr, 1),
                    Rest = al_at(Lr, 2),
                    case (al_len(Line) =:= 0) of
                        true -> al_vec([ok, "", Rest]);
                        false -> case (not al_truthy(trailer_line_ok_p(Line))) of
                            true -> al_vec([err, "invalid trailer line", ""]);
                            false -> consume_trailers(Fd, Rest, TimeoutMs, al_wrap((MaxLines - 1)))
                        end
                    end
            end
    end.

%% Packed initial chunked amplification budget: (65536 chunks << 20) | 65536 cumulative extension bytes.
% local
% -spec chunk_budget_init() -> integer().
chunk_budget_init() ->
    68719542272.

%% Reads HTTP/1.1 chunked body from buf[pos..) and fd in O(wire) time with packed chunk-count (<= 65536) and
%% cumulative extension-byte (<= 64 KiB) bounds; advances cursor pos in place without copying the unread remainder.
% local
% !caps: !io
% -spec read_chunked_bounded(integer(), string(), integer(), integer(), integer(), integer(), integer(), list(string())) -> rdres().
read_chunked_bounded(Fd, Buf, Pos, MaxBody, TimeoutMs, Total, Budget, Parts) ->
    Blen = al_len(Buf),
    Eol = string_find(Buf, "\r\n", Pos),
    case (Eol < 0) of
        true -> Lr = read_line_crlf(
            Fd,
            case (Pos =:= 0) of
                true -> Buf;
                false -> al_sub(Buf, Pos, Blen)
            end,
            1024,
            TimeoutMs,
            0
        ),
        case (not (al_at(Lr, 0) =:= ok)) of
            true -> Lr;
            false ->
                read_chunked_bounded(
                    Fd,
                    (al_at(Lr, 1) ++ "\r\n" ++ al_at(Lr, 2)),
                    0,
                    MaxBody,
                    TimeoutMs,
                    Total,
                    Budget,
                    Parts
                )
        end;
        false -> case (al_wrap((Eol - Pos)) > 1024) of
            true -> al_vec([err, "line too long", ""]);
            false -> Pos1 = al_wrap((Eol + 2)),
            ChunksLeft = (Budget bsr 20),
            ExtLeft = (Budget band 1048575),
            {values, Sz, Elen} = parse_hex_int_ext_range(Buf, Pos, Eol),
            case (Sz < 0) of
                true -> al_vec([err, "invalid chunk size", ""]);
                false -> case (Elen > ExtLeft) of
                    true -> al_vec([err, "chunk extensions too large", ""]);
                    false -> case (Sz =:= 0) of
                        true -> Tr = consume_trailers(
                            Fd,
                            case (Pos1 =:= Blen) of
                                true -> "";
                                false -> al_sub(Buf, Pos1, Blen)
                            end,
                            TimeoutMs,
                            64
                        ),
                        case (not (al_at(Tr, 0) =:= ok)) of
                            true -> Tr;
                            false -> al_vec([ok, bytes_concat(lists:reverse(Parts)), al_at(Tr, 2)])
                        end;
                        false -> case (ChunksLeft =< 0) of
                            true -> al_vec([err, "too many chunks", ""]);
                            false -> case (Sz > al_wrap((1152921504606846973 - Total))) of
                                true -> al_vec([err, "chunk size overflow", ""]);
                                false -> case (Sz > al_wrap((MaxBody - Total))) of
                                    true -> al_vec(['body-too-large', "chunked body too large", ""]);
                                    false -> case ((al_wrap((Blen - Pos1)) >= 2) andalso (Sz =< al_wrap((al_wrap((Blen - Pos1)) - 2)))) of
                                        true -> Dend = al_wrap((Pos1 + Sz)),
                                        case ((al_at(Buf, Dend) =:= 13) andalso (al_at(Buf, al_wrap((Dend + 1))) =:= 10)) of
                                            true ->
                                                read_chunked_bounded(
                                                    Fd,
                                                    Buf,
                                                    al_wrap((Dend + 2)),
                                                    MaxBody,
                                                    TimeoutMs,
                                                    al_wrap((Total + Sz)),
                                                    al_wrap((al_wrap((Budget - 1048576)) - Elen)),
                                                    al_cons(al_sub(Buf, Pos1, Dend), Parts)
                                                );
                                            false -> al_vec([err, "missing chunk CRLF", ""])
                                        end;
                                        false -> Br = read_exact_body(
                                            Fd,
                                            case (Pos1 =:= Blen) of
                                                true -> "";
                                                false -> al_sub(Buf, Pos1, Blen)
                                            end,
                                            al_wrap((Sz + 2)),
                                            TimeoutMs
                                        ),
                                        case (not (al_at(Br, 0) =:= ok)) of
                                            true -> Br;
                                            false ->
                                                ChunkWire = al_at(Br, 1),
                                                case (not al_truthy(string_eq_at(ChunkWire, Sz, "\r\n"))) of
                                                    true -> al_vec([err, "missing chunk CRLF", ""]);
                                                    false ->
                                                        read_chunked_bounded(
                                                            Fd,
                                                            al_at(Br, 2),
                                                            0,
                                                            MaxBody,
                                                            TimeoutMs,
                                                            al_wrap((Total + Sz)),
                                                            al_wrap((al_wrap((Budget - 1048576)) - Elen)),
                                                            al_cons(al_sub(ChunkWire, 0, Sz), Parts)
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
        end
    end.

%% Reads HTTP/1.1 chunked transfer-encoded body chunks, returning #('ok body rest-buf),
%% #('body-too-large detail ""), or #('err detail ""). Checks 61-bit sum wrap before max-body - total.
% local
% !caps: !io
% -spec read_chunked_loop(integer(), string(), integer(), integer(), integer(), list(string())) -> rdres().
read_chunked_loop(Fd, Buf, MaxBody, TimeoutMs, Total, Parts) ->
    read_chunked_bounded(Fd, Buf, 0, MaxBody, TimeoutMs, Total, chunk_budget_init(), Parts).

%% Reads all remaining bytes from fd until clean EOF, allowing up to max-body bytes inclusively.
% !caps: !io
% -spec read_until_eof_loop(integer(), integer(), integer(), integer(), list(string())) -> rdres().
read_until_eof_loop(Fd, MaxBody, TimeoutMs, Total, Chunks) ->
    case (Total > MaxBody) of
        true -> al_vec([err, "body too large", ""]);
        false ->
            Rem = al_wrap((MaxBody - Total)),
            Ask = case (Rem < 16383) of
                true -> al_wrap((Rem + 1));
                false -> 16384
            end,
            Chunk = acr_net:acr_tcp_read_opt(Fd, Ask, TimeoutMs),
            case (Chunk =:= nil orelse Chunk =:= []) of
                true -> al_vec([err, "timeout reading body", ""]);
                false -> case (al_len(Chunk) =:= 0) of
                    true -> al_vec([ok, bytes_concat(lists:reverse(Chunks)), ""]);
                    false -> case (al_len(Chunk) > Rem) of
                        true -> al_vec([err, "body too large", ""]);
                        false -> read_until_eof_loop(
                            Fd,
                            MaxBody,
                            TimeoutMs,
                            al_wrap((Total + al_len(Chunk))),
                            al_cons(Chunk, Chunks)
                        )
                    end
                end
            end
    end.

%% Splits buf at the header delimiter offset idx, refusing a header block longer than max-bytes.
% local
% -spec tls_header_split(acr_tls:tlsconnection(), string(), integer(), integer()) -> tlshdrres().
tls_header_split(Conn, Buf, Idx, MaxBytes) ->
    case (Idx > MaxBytes) of
        true -> {tlshdrerr, Conn, 'too-large', "header too large"};
        false ->
            After = al_wrap((Idx + 4)),
            Blen = al_len(Buf),
            {tlshdrok, Conn, al_sub(Buf, 0, Idx), case (After =:= Blen) of
    true -> "";
    false -> al_sub(Buf, After, Blen)
end}
    end.

%% Reads bytes over TLS until "\r\n\r\n" is found (bounded by max-bytes), returning TlsHdrRes.
% !caps: !io
% -spec tls_read_header_block(acr_tls:tlsconnection(), string(), integer(), integer(), integer()) -> tlshdrres().
tls_read_header_block(Conn, Buf, MaxBytes, TimeoutMs, ScanFrom) ->
    Blen = al_len(Buf),
    Idx = case (Blen =:= 0) of
        true -> -1;
        false -> string_find(Buf, "\r\n\r\n", ScanFrom)
    end,
    case (Idx >= 0) of
        true -> tls_header_split(Conn, Buf, Idx, MaxBytes);
        false -> case (Blen >= al_wrap((MaxBytes + 4))) of
            true -> {tlshdrerr, Conn, 'too-large', "header too large"};
            false -> G = tls_gather_delim(
                Conn,
                case (Blen =:= 0) of
                    true -> nil;
                    false -> [Buf]
                end,
                Blen,
                tls_tail(Buf, 3),
                "\r\n\r\n",
                al_wrap((MaxBytes + 4)),
                TimeoutMs
            ),
            Tag = al_at(G, 0),
            C1 = al_at(G, 1),
            case (Tag =:= ok) of
                true -> tls_header_split(C1, al_at(G, 2), al_at(G, 3), MaxBytes);
                false -> case (Tag =:= cap) of
                    true -> {tlshdrerr, C1, 'too-large', "header too large"};
                    false -> case (Tag =:= timeout) of
                        true -> {tlshdrerr, C1, timeout, "header read timeout"};
                        false -> case (al_at(G, 3) =:= 0) of
                            true -> {tlshdrerr, C1, eof, "clean eof"};
                            false -> {tlshdrerr, C1, 'eof-partial', "unexpected eof in headers"}
                        end
                    end
                end
            end
        end
    end.

%% Reads remaining TLS bytes into reversed chunk list until at least want bytes are collected.
% local
% !caps: !io
% -spec tls_read_exact_loop(acr_tls:tlsconnection(), integer(), integer(), integer(), list(string())) -> tlsbufres().
tls_read_exact_loop(Conn, Want, Got, TimeoutMs, Chunks) ->
    case (Got >= Want) of
        true ->
            Joined = bytes_concat(lists:reverse(Chunks)),
            Jlen = al_len(Joined),
            {tlsbufok, Conn, al_sub(Joined, 0, Want), case (Jlen =:= Want) of
    true -> "";
    false -> al_sub(Joined, Want, Jlen)
end};
        false ->
            Rd = tls_read_chunk(Conn, TimeoutMs),
            case (Rd =:= nil orelse Rd =:= []) of
                true -> {tlsbuferr, Conn, "unexpected eof or timeout reading body"};
                false -> case (al_len(al_cdr(Rd)) =:= 0) of
                    true -> {tlsbuferr, al_car(Rd), "unexpected eof reading body"};
                    false -> tls_read_exact_loop(
                        al_car(Rd),
                        Want,
                        al_wrap((Got + al_len(al_cdr(Rd)))),
                        TimeoutMs,
                        al_cons(al_cdr(Rd), Chunks)
                    )
                end
            end
    end.

%% Reads exactly want bytes starting from buf then TLS connection conn, preserving excess bytes.
% !caps: !io
% -spec tls_read_exact_body(acr_tls:tlsconnection(), string(), integer(), integer()) -> tlsbufres().
tls_read_exact_body(Conn, Buf, Want, TimeoutMs) ->
    Blen = al_len(Buf),
    case (Want =< 0) of
        true -> {tlsbufok, Conn, "", Buf};
        false -> case (Blen >= Want) of
            true -> {tlsbufok, Conn, al_sub(Buf, 0, Want), al_sub(Buf, Want, Blen)};
            false -> case (Blen =:= 0) of
                true -> tls_read_exact_loop(Conn, Want, 0, TimeoutMs, nil);
                false -> tls_read_exact_loop(Conn, Want, Blen, TimeoutMs, [Buf])
            end
        end
    end.

%% Splits buf at the CRLF offset idx, refusing a line longer than max-line.
% local
% -spec tls_line_split(acr_tls:tlsconnection(), string(), integer(), integer()) -> tlsbufres().
tls_line_split(Conn, Buf, Idx, MaxLine) ->
    case (Idx > MaxLine) of
        true -> {tlsbuferr, Conn, "line too long"};
        false -> {tlsbufok, Conn, al_sub(Buf, 0, Idx), al_sub(Buf, al_wrap((Idx + 2)), al_len(Buf))}
    end.

%% Reads bytes over TLS until "\r\n" (bounded by max-line), returning TlsBufRes.
% local
% !caps: !io
% -spec tls_read_line_crlf(acr_tls:tlsconnection(), string(), integer(), integer(), integer()) -> tlsbufres().
tls_read_line_crlf(Conn, Buf, MaxLine, TimeoutMs, ScanFrom) ->
    Idx = string_find(Buf, "\r\n", ScanFrom),
    Blen = al_len(Buf),
    case (Idx >= 0) of
        true -> tls_line_split(Conn, Buf, Idx, MaxLine);
        false -> case (Blen >= al_wrap((MaxLine + 2))) of
            true -> {tlsbuferr, Conn, "line too long"};
            false -> G = tls_gather_delim(
                Conn,
                case (Blen =:= 0) of
                    true -> nil;
                    false -> [Buf]
                end,
                Blen,
                tls_tail(Buf, 1),
                "\r\n",
                al_wrap((MaxLine + 2)),
                TimeoutMs
            ),
            Tag = al_at(G, 0),
            C1 = al_at(G, 1),
            case (Tag =:= ok) of
                true -> tls_line_split(C1, al_at(G, 2), al_at(G, 3), MaxLine);
                false -> case (Tag =:= cap) of
                    true -> {tlsbuferr, C1, "line too long"};
                    false -> case (Tag =:= timeout) of
                        true -> {tlsbuferr, C1, "unexpected eof or timeout reading line"};
                        false -> {tlsbuferr, C1, "unexpected eof reading line"}
                    end
                end
            end
        end
    end.

%% Consumes trailing chunked headers over TLS until an empty CRLF line.
% local
% !caps: !io
% -spec tls_consume_trailers(acr_tls:tlsconnection(), string(), integer(), integer()) -> tlsbufres().
tls_consume_trailers(Conn, Buf, TimeoutMs, MaxLines) ->
    case (MaxLines =< 0) of
        true -> {tlsbuferr, Conn, "too many trailer lines"};
        false ->
            case tls_read_line_crlf(Conn, Buf, 8192, TimeoutMs, 0) of
                {tlsbuferr, C1, Msg} -> {tlsbuferr, C1, Msg};
                {tlsbuftoolarge, C1_1, Msg_1} -> {tlsbuftoolarge, C1_1, Msg_1};
                {tlsbufok, C1_2, Line, Rest} -> case (al_len(Line) =:= 0) of
                    true -> {tlsbufok, C1_2, "", Rest};
                    false -> case (not al_truthy(trailer_line_ok_p(Line))) of
                        true -> {tlsbuferr, C1_2, "invalid trailer line"};
                        false -> tls_consume_trailers(C1_2, Rest, TimeoutMs, al_wrap((MaxLines - 1)))
                    end
                end;
                _ -> nil
            end
    end.

%% Reads HTTP/1.1 chunked body over TLS 1.3 from buf[pos..) in O(wire) time with packed chunk-count and
%% cumulative extension-byte bounds; advances cursor pos in place without copying the unread remainder.
% local
% !caps: !io
% -spec tls_read_chunked_bounded(acr_tls:tlsconnection(), string(), integer(), integer(), integer(), integer(), integer(), list(string())) -> tlsbufres().
tls_read_chunked_bounded(Conn, Buf, Pos, MaxBody, TimeoutMs, Total, Budget, Parts) ->
    Blen = al_len(Buf),
    Eol = string_find(Buf, "\r\n", Pos),
    case (Eol < 0) of
        true -> case tls_read_line_crlf(
    Conn,
    case (Pos =:= 0) of
        true -> Buf;
        false -> al_sub(Buf, Pos, Blen)
    end,
    1024,
    TimeoutMs,
    0
) of
            {tlsbuferr, C1, Msg} -> {tlsbuferr, C1, Msg};
            {tlsbuftoolarge, C1_1, Msg_1} -> {tlsbuftoolarge, C1_1, Msg_1};
            {tlsbufok, C1_2, SzLine, Buf1} -> tls_read_chunked_bounded(
                C1_2,
                (SzLine ++ "\r\n" ++ Buf1),
                0,
                MaxBody,
                TimeoutMs,
                Total,
                Budget,
                Parts
            );
            _ -> nil
        end;
        false -> case (al_wrap((Eol - Pos)) > 1024) of
            true -> {tlsbuferr, Conn, "line too long"};
            false -> Pos1 = al_wrap((Eol + 2)),
            ChunksLeft = (Budget bsr 20),
            ExtLeft = (Budget band 1048575),
            {values, Sz, Elen} = parse_hex_int_ext_range(Buf, Pos, Eol),
            case (Sz < 0) of
                true -> {tlsbuferr, Conn, "invalid chunk size"};
                false -> case (Elen > ExtLeft) of
                    true -> {tlsbuferr, Conn, "chunk extensions too large"};
                    false -> case (Sz =:= 0) of
                        true -> case tls_consume_trailers(
    Conn,
    case (Pos1 =:= Blen) of
        true -> "";
        false -> al_sub(Buf, Pos1, Blen)
    end,
    TimeoutMs,
    64
) of
                            {tlsbuferr, C2, Msg_2} -> {tlsbuferr, C2, Msg_2};
                            {tlsbuftoolarge, C2_1, Msg_3} -> {tlsbuftoolarge, C2_1, Msg_3};
                            {tlsbufok, C2_2, _, Rest} -> {tlsbufok, C2_2, bytes_concat(lists:reverse(Parts)), Rest};
                            _ -> nil
                        end;
                        false -> case (ChunksLeft =< 0) of
                            true -> {tlsbuferr, Conn, "too many chunks"};
                            false -> case (Sz > al_wrap((1152921504606846973 - Total))) of
                                true -> {tlsbuferr, Conn, "chunk size overflow"};
                                false -> case (Sz > al_wrap((MaxBody - Total))) of
                                    true -> {tlsbuftoolarge, Conn, "chunked body too large"};
                                    false -> case ((al_wrap((Blen - Pos1)) >= 2) andalso (Sz =< al_wrap((al_wrap((Blen - Pos1)) - 2)))) of
                                        true -> Dend = al_wrap((Pos1 + Sz)),
                                        case ((al_at(Buf, Dend) =:= 13) andalso (al_at(Buf, al_wrap((Dend + 1))) =:= 10)) of
                                            true ->
                                                tls_read_chunked_bounded(
                                                    Conn,
                                                    Buf,
                                                    al_wrap((Dend + 2)),
                                                    MaxBody,
                                                    TimeoutMs,
                                                    al_wrap((Total + Sz)),
                                                    al_wrap((al_wrap((Budget - 1048576)) - Elen)),
                                                    al_cons(al_sub(Buf, Pos1, Dend), Parts)
                                                );
                                            false -> {tlsbuferr, Conn, "missing chunk CRLF"}
                                        end;
                                        false -> case tls_read_exact_body(
    Conn,
    case (Pos1 =:= Blen) of
        true -> "";
        false -> al_sub(Buf, Pos1, Blen)
    end,
    al_wrap((Sz + 2)),
    TimeoutMs
) of
                                            {tlsbuferr, C2_3, Msg_4} -> {tlsbuferr, C2_3, Msg_4};
                                            {tlsbuftoolarge, C2_4, Msg_5} -> {tlsbuftoolarge, C2_4, Msg_5};
                                            {tlsbufok, C2_5, ChunkWire, Buf2} -> case (not al_truthy(string_eq_at(ChunkWire, Sz, "\r\n"))) of
                                                true -> {tlsbuferr, C2_5, "missing chunk CRLF"};
                                                false ->
                                                    tls_read_chunked_bounded(
                                                        C2_5,
                                                        Buf2,
                                                        0,
                                                        MaxBody,
                                                        TimeoutMs,
                                                        al_wrap((Total + Sz)),
                                                        al_wrap((al_wrap((Budget - 1048576)) - Elen)),
                                                        al_cons(al_sub(ChunkWire, 0, Sz), Parts)
                                                    )
                                            end;
                                            _ -> nil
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

%% Reads HTTP/1.1 chunked transfer-encoded body chunks over TLS 1.3.
%% Checks 61-bit sum wrap before max-body - total and distinguishes body-too-large (413) from parse errors.
% !caps: !io
% -spec tls_read_chunked_loop(acr_tls:tlsconnection(), string(), integer(), integer(), integer(), list(string())) -> tlsbufres().
tls_read_chunked_loop(Conn, Buf, MaxBody, TimeoutMs, Total, Parts) ->
    tls_read_chunked_bounded(Conn, Buf, 0, MaxBody, TimeoutMs, Total, chunk_budget_init(), Parts).

%% Reads all remaining TLS application data until authenticated close_notify EOF, allowing up to max-body bytes inclusively.
% !caps: !io
% -spec tls_read_until_eof_loop(acr_tls:tlsconnection(), integer(), integer(), integer(), list(string())) -> tlsbufres().
tls_read_until_eof_loop(Conn, MaxBody, TimeoutMs, Total, Chunks) ->
    case (Total > MaxBody) of
        true -> {tlsbuftoolarge, Conn, "body too large"};
        false ->
            Rd = tls_read_chunk(Conn, TimeoutMs),
            case (Rd =:= nil orelse Rd =:= []) of
                true -> {tlsbuferr, Conn, "timeout reading body"};
                false -> case (al_len(al_cdr(Rd)) =:= 0) of
                    true -> {tlsbufok, al_car(Rd), bytes_concat(lists:reverse(Chunks)), ""};
                    false -> C1 = al_car(Rd),
                    D1 = al_cdr(Rd),
                    case (al_len(D1) > al_wrap((MaxBody - Total))) of
                        true -> {tlsbuftoolarge, C1, "body too large"};
                        false -> tls_read_until_eof_loop(C1, MaxBody, TimeoutMs, al_wrap((Total + al_len(D1))), al_cons(D1, Chunks))
                    end
                end
            end
    end.

make_dlres(Tag, Data, Rest, Src) -> #dlres{tag = Tag, data = Data, rest = Rest, src = Src}.
dlres_p(X) -> is_record(X, dlres).
dlres_tag(#dlres{tag = Val}) -> Val.
dlres_with_tag(Rec, Val) -> Rec#dlres{tag = Val}.
dlres_data(#dlres{data = Val}) -> Val.
dlres_with_data(Rec, Val) -> Rec#dlres{data = Val}.
dlres_rest(#dlres{rest = Val}) -> Val.
dlres_with_rest(Rec, Val) -> Rec#dlres{rest = Val}.
dlres_src(#dlres{src = Val}) -> Val.
dlres_with_src(Rec, Val) -> Rec#dlres{src = Val}.

%% Milliseconds left before the monotonic deadline dl-ns (0 once it passed).
% !caps: !io
% -spec dl_left_ms(integer()) -> integer().
dl_left_ms(DlNs) ->
    Rem = al_wrap((DlNs - acr_net:acr_monotonic_ns())),
    case (Rem =< 0) of
        true -> 0;
        false -> al_wrap(al_div(al_wrap((Rem + 999999)), 1000000))
    end.

%% Plain socket reads may resume after a one-second slice, but early failures are terminal.
% local
% !caps: !io
% -spec dl_read_fd(dlsrc(), integer(), integer(), integer()) -> {atom(), dlsrc(), string()}.
dl_read_fd(S, Fd, Want, Dl) ->
    Left = dl_left_ms(Dl),
    W = case (Left > 1000) of
        true -> 1000;
        false -> Left
    end,
    Slack = case (W < 40) of
        true -> al_wrap(al_div(al_wrap((W + 1)), 2));
        false -> 20
    end,
    T0 = acr_net:acr_monotonic_ns(),
    R = case (Left =< 0) of
        true -> nil;
        false -> acr_net:acr_tcp_read_opt(Fd, Want, W)
    end,
    case (not (R =:= nil orelse R =:= [])) of
        true -> al_vec([ok, S, R]);
        false -> case (Left =< 0) of
            true -> al_vec([timeout, S, ""]);
            false -> case (al_wrap((acr_net:acr_monotonic_ns() - T0)) < al_wrap((al_wrap((W - Slack)) * 1000000))) of
                true -> al_vec([err, S, ""]);
                false -> case (dl_left_ms(Dl) =< 0) of
                    true -> al_vec([timeout, S, ""]);
                    false -> dl_read_fd(S, Fd, Want, Dl)
                end
            end
        end
    end.

%% A TLS read claims its state and closes on failure, so it gets the full remaining deadline exactly once.
% local
% !caps: !io
% -spec dl_read(dlsrc(), integer(), integer()) -> {atom(), dlsrc(), string()}.
dl_read(S, Want, Dl) ->
    case S of
        {dlfd, Fd} -> dl_read_fd(S, Fd, Want, Dl);
        {dltls, C} -> R = tls_read_chunk_dl(C, Dl),
        al_vec([al_at(R, 0), {dltls, al_at(R, 1)}, al_at(R, 2)]);
        _ -> nil
    end.

%% DlRes for a failed dl-read: 'timeout, or err-tag for any other failure.
% local
% -spec dl_fail({atom(), dlsrc(), string()}, atom()) -> dlres().
dl_fail(Rd, ErrTag) ->
    make_dlres(
        case (al_at(Rd, 0) =:= timeout) of
            true -> timeout;
            false -> ErrTag
        end,
        "read failed",
        "",
        al_at(Rd, 1)
    ).

%% Joined reversed pieces.
% local
% -spec dl_join(list(string())) -> string().
dl_join(Parts) ->
    case al_null(al_cdr(Parts)) of
        true ->
            case (Parts =:= nil orelse Parts =:= []) of
                true -> "";
                false -> al_car(Parts)
            end;
        false -> bytes_concat(lists:reverse(Parts))
    end.

%% Bytes from buf then s until delim, the cap checked as bytes arrive: 'ok with the bytes before delim and the rest,
%% 'too-large once cap bytes hold no delimiter or it starts beyond cap (no byte after it is ever parsed).
% !caps: !io
% -spec read_header_range_dl(dlsrc(), string(), string(), integer(), integer()) -> dlres().
read_header_range_dl(S, Buf, Delim, Cap, Dl) ->
    K = string_find(Buf, Delim, 0),
    case (K > Cap) of
        true -> make_dlres('too-large', "head too large", "", S);
        false -> case (K >= 0) of
            true -> make_dlres(ok, al_sub(Buf, 0, K), al_sub(Buf, al_wrap((K + al_len(Delim))), al_len(Buf)), S);
            false -> case (al_len(Buf) >= al_wrap((Cap + al_len(Delim)))) of
                true -> make_dlres('too-large', "head too large", "", S);
                false -> delim_dl_loop(
                    S,
                    case (Buf =:= "") of
                        true -> nil;
                        false -> [Buf]
                    end,
                    al_len(Buf),
                    tls_tail(Buf, al_wrap((al_len(Delim) - 1))),
                    Delim,
                    Cap,
                    Dl
                )
            end
        end
    end.

%% Gather loop of read-header-range-dl: searches only each new read and the tail before it.
% local
% !caps: !io
% -spec delim_dl_loop(dlsrc(), list(string()), integer(), string(), string(), integer(), integer()) -> dlres().
delim_dl_loop(S, Parts, Total, Tail, Delim, Cap, Dl) ->
    Rd = dl_read(S, 4096, Dl),
    case (not (al_at(Rd, 0) =:= ok)) of
        true -> dl_fail(
            Rd,
            case (Total =:= 0) of
                true -> err;
                false -> 'err-partial'
            end
        );
        false -> case (al_len(al_at(Rd, 2)) =:= 0) of
            true -> make_dlres(
                case (Total =:= 0) of
                    true -> eof;
                    false -> 'eof-partial'
                end,
                "eof",
                "",
                al_at(Rd, 1)
            );
            false -> D = al_at(Rd, 2),
            Probe = (Tail ++ D),
            K = string_find(Probe, Delim, 0),
            N = al_wrap((Total + al_len(D))),
            case (K >= 0) of
                true -> read_header_range_dl(al_at(Rd, 1), dl_join(al_cons(D, Parts)), Delim, Cap, Dl);
                false -> case (N >= al_wrap((Cap + al_len(Delim)))) of
                    true -> make_dlres('too-large', "head too large", "", al_at(Rd, 1));
                    false -> delim_dl_loop(
                        al_at(Rd, 1),
                        al_cons(D, Parts),
                        N,
                        tls_tail(Probe, al_wrap((al_len(Delim) - 1))),
                        Delim,
                        Cap,
                        Dl
                    )
                end
            end
        end
    end.

%% Exactly want bytes from buf then s before dl: 'ok bytes rest, or 'timeout / 'err-partial / 'eof-partial.
% !caps: !io
% -spec read_exact_loop_dl(dlsrc(), string(), integer(), integer()) -> dlres().
read_exact_loop_dl(S, Buf, Want, Dl) ->
    case (al_len(Buf) >= Want) of
        true -> make_dlres(ok, al_sub(Buf, 0, Want), al_sub(Buf, Want, al_len(Buf)), S);
        false -> exact_dl_loop(S, [Buf], al_len(Buf), Want, Dl)
    end.

%% Read loop of read-exact-loop-dl over reversed pieces (no quadratic copying).
% local
% !caps: !io
% -spec exact_dl_loop(dlsrc(), list(string()), integer(), integer(), integer()) -> dlres().
exact_dl_loop(S, Parts, Got, Want, Dl) ->
    case (Got >= Want) of
        true -> read_exact_loop_dl(S, dl_join(Parts), Want, Dl);
        false ->
            Rd = dl_read(
                S,
                case (al_wrap((Want - Got)) < 16384) of
                    true -> al_wrap((Want - Got));
                    false -> 16384
                end,
                Dl
            ),
            case (not (al_at(Rd, 0) =:= ok)) of
                true -> dl_fail(Rd, 'err-partial');
                false -> case (al_len(al_at(Rd, 2)) =:= 0) of
                    true -> make_dlres('eof-partial', "eof in body", "", al_at(Rd, 1));
                    false -> exact_dl_loop(
                        al_at(Rd, 1),
                        al_cons(al_at(Rd, 2), Parts),
                        al_wrap((Got + al_len(al_at(Rd, 2)))),
                        Want,
                        Dl
                    )
                end
            end
    end.

%% One CRLF-terminated line of at most max-line bytes before dl.
% !caps: !io
% -spec read_line_crlf_dl(dlsrc(), string(), integer(), integer()) -> dlres().
read_line_crlf_dl(S, Buf, MaxLine, Dl) ->
    R = read_header_range_dl(S, Buf, "\r\n", MaxLine, Dl),
    case (dlres_tag(R) =:= 'too-large') of
        true -> make_dlres(bad, "line too long", "", dlres_src(R));
        false -> R
    end.

%% Chunked trailer lines until the empty line (each checked by trailer-line-ok-p, at most n lines).
% local
% !caps: !io
% -spec trailers_dl(dlsrc(), string(), integer(), integer()) -> dlres().
trailers_dl(S, Buf, Dl, N) ->
    Lr = read_line_crlf_dl(S, Buf, 8192, Dl),
    case (not (dlres_tag(Lr) =:= ok)) of
        true -> Lr;
        false -> case (al_len(dlres_data(Lr)) =:= 0) of
            true -> make_dlres(ok, "", dlres_rest(Lr), dlres_src(Lr));
            false -> case ((N =< 0) orelse (not al_truthy(trailer_line_ok_p(dlres_data(Lr))))) of
                true -> make_dlres(bad, "invalid trailer line", "", dlres_src(Lr));
                false -> trailers_dl(dlres_src(Lr), dlres_rest(Lr), Dl, al_wrap((N - 1)))
            end
        end
    end.

%% Discard up to 64 well-formed HTTP/1.1 trailers, requiring a final empty line before reporting success.
% !caps: !io
% -spec read_chunked_trailers_dl(dlsrc(), string(), integer()) -> dlres().
read_chunked_trailers_dl(S, Buf, Dl) ->
    trailers_dl(S, Buf, Dl, 64).

%% Deadline-bounded chunked body loop from buf[pos..) in O(wire) time with packed chunk-count and
%% cumulative extension-byte bounds; advances cursor pos in place without copying the unread remainder.
% local
% !caps: !io
% -spec read_chunked_dl_bounded(dlsrc(), string(), integer(), integer(), integer(), integer(), integer(), list(string())) -> dlres().
read_chunked_dl_bounded(S, Buf, Pos, MaxBody, Dl, Total, Budget, Parts) ->
    Blen = al_len(Buf),
    Eol = string_find(Buf, "\r\n", Pos),
    case (Eol < 0) of
        true -> Lr = read_line_crlf_dl(
            S,
            case (Pos =:= 0) of
                true -> Buf;
                false -> al_sub(Buf, Pos, Blen)
            end,
            1024,
            Dl
        ),
        case (not (dlres_tag(Lr) =:= ok)) of
            true -> Lr;
            false ->
                read_chunked_dl_bounded(
                    dlres_src(Lr),
                    (dlres_data(Lr) ++ "\r\n" ++ dlres_rest(Lr)),
                    0,
                    MaxBody,
                    Dl,
                    Total,
                    Budget,
                    Parts
                )
        end;
        false -> case (al_wrap((Eol - Pos)) > 1024) of
            true -> make_dlres(bad, "line too long", "", S);
            false -> Pos1 = al_wrap((Eol + 2)),
            ChunksLeft = (Budget bsr 20),
            ExtLeft = (Budget band 1048575),
            {values, Sz, Elen} = parse_hex_int_ext_range(Buf, Pos, Eol),
            case (Sz < 0) of
                true -> make_dlres(bad, "invalid chunk size", "", S);
                false -> case (Elen > ExtLeft) of
                    true -> make_dlres(bad, "chunk extensions too large", "", S);
                    false -> case (Sz =:= 0) of
                        true -> Tr = read_chunked_trailers_dl(
                            S,
                            case (Pos1 =:= Blen) of
                                true -> "";
                                false -> al_sub(Buf, Pos1, Blen)
                            end,
                            Dl
                        ),
                        case (dlres_tag(Tr) =:= ok) of
                            true -> make_dlres(ok, dl_join(Parts), dlres_rest(Tr), dlres_src(Tr));
                            false -> Tr
                        end;
                        false -> case (ChunksLeft =< 0) of
                            true -> make_dlres(bad, "too many chunks", "", S);
                            false -> case (Sz > al_wrap((1152921504606846973 - Total))) of
                                true -> make_dlres(bad, "chunk size overflow", "", S);
                                false -> case (Sz > al_wrap((MaxBody - Total))) of
                                    true -> make_dlres('too-large', "chunked body too large", "", S);
                                    false -> case ((al_wrap((Blen - Pos1)) >= 2) andalso (Sz =< al_wrap((al_wrap((Blen - Pos1)) - 2)))) of
                                        true -> Dend = al_wrap((Pos1 + Sz)),
                                        case ((al_at(Buf, Dend) =:= 13) andalso (al_at(Buf, al_wrap((Dend + 1))) =:= 10)) of
                                            true ->
                                                read_chunked_dl_bounded(
                                                    S,
                                                    Buf,
                                                    al_wrap((Dend + 2)),
                                                    MaxBody,
                                                    Dl,
                                                    al_wrap((Total + Sz)),
                                                    al_wrap((al_wrap((Budget - 1048576)) - Elen)),
                                                    al_cons(al_sub(Buf, Pos1, Dend), Parts)
                                                );
                                            false -> make_dlres(bad, "missing chunk CRLF", "", S)
                                        end;
                                        false -> Br = read_exact_loop_dl(
                                            S,
                                            case (Pos1 =:= Blen) of
                                                true -> "";
                                                false -> al_sub(Buf, Pos1, Blen)
                                            end,
                                            al_wrap((Sz + 2)),
                                            Dl
                                        ),
                                        case (not (dlres_tag(Br) =:= ok)) of
                                            true -> Br;
                                            false -> case (not al_truthy(string_eq_at(dlres_data(Br), Sz, "\r\n"))) of
                                                true -> make_dlres(bad, "missing chunk CRLF", "", dlres_src(Br));
                                                false -> read_chunked_dl_bounded(
                                                    dlres_src(Br),
                                                    dlres_rest(Br),
                                                    0,
                                                    MaxBody,
                                                    Dl,
                                                    al_wrap((Total + Sz)),
                                                    al_wrap((al_wrap((Budget - 1048576)) - Elen)),
                                                    al_cons(al_sub(dlres_data(Br), 0, Sz), Parts)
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
        end
    end.

%% Chunked body of at most max-body bytes before dl ('too-large past max-body, 'bad on malformed framing).
% !caps: !io
% -spec read_chunked_loop_dl(dlsrc(), string(), integer(), integer(), integer(), list(string())) -> dlres().
read_chunked_loop_dl(S, Buf, MaxBody, Dl, Total, Parts) ->
    read_chunked_dl_bounded(S, Buf, 0, MaxBody, Dl, Total, chunk_budget_init(), Parts).

%% Body delimited by connection close: every byte until EOF, at most max-body bytes, before dl.
% !caps: !io
% -spec read_until_eof_dl(dlsrc(), list(string()), integer(), integer(), integer()) -> dlres().
read_until_eof_dl(S, Parts, Total, MaxBody, Dl) ->
    case (Total > MaxBody) of
        true -> make_dlres('too-large', "body too large", "", S);
        false ->
            Rem = al_wrap((MaxBody - Total)),
            Ask = case (Rem < 16383) of
                true -> al_wrap((Rem + 1));
                false -> 16384
            end,
            Rd = dl_read(S, Ask, Dl),
            case (not (al_at(Rd, 0) =:= ok)) of
                true -> dl_fail(Rd, 'err-partial');
                false -> case (al_len(al_at(Rd, 2)) =:= 0) of
                    true -> make_dlres(ok, dl_join(Parts), "", al_at(Rd, 1));
                    false -> case (al_len(al_at(Rd, 2)) > Rem) of
                        true -> make_dlres('too-large', "body too large", "", al_at(Rd, 1));
                        false -> read_until_eof_dl(
                            al_at(Rd, 1),
                            al_cons(al_at(Rd, 2), Parts),
                            al_wrap((Total + al_len(al_at(Rd, 2)))),
                            MaxBody,
                            Dl
                        )
                    end
                end
            end
    end.

%% Accumulates s[i..n) into sb omitting all RFC 9110 forbidden control bytes (0x00..0x08, 0x0A..0x1F, 0x7F).
% local
% !unique: Sb: !strbuf
% -spec strip_ctl_loop(string(), integer(), integer(), strbuf()) -> string().
strip_ctl_loop(S, I, N, Sb) ->
    case (I >= N) of
        true -> strbuf_to_str(Sb);
        false ->
            C = al_at(S, I),
            case al_truthy(ctl_byte_p(C)) of
                true -> strip_ctl_loop(S, al_wrap((I + 1)), N, Sb);
                false -> strip_ctl_loop(S, al_wrap((I + 1)), N, strbuf_push_byte_bang(Sb, C))
            end
    end.

%% Sanitize a header value string by removing all RFC 9110/9112 forbidden CTL bytes (CR, LF, NUL, 0x01..0x08,
%% 0x0B..0x1F, 0x7F), preserving HTAB (0x09) and obs-text (>= 0x80); zero-copy when clean.
% -spec sanitize_hdr_str(string()) -> string().
sanitize_hdr_str(S) ->
    N = al_len(S),
    case al_truthy(fast_no_ctl_p(S, 0, N)) of
        true -> S;
        false -> strip_ctl_loop(S, 0, N, strbuf_new(N))
    end.

%% Serializes one reversed "Name: cookie" line per element of cookies (none for an empty list), because a
%% cookie's Expires attribute holds a comma and repeated Set-Cookie fields cannot be joined.
% local
% -spec format_cookies_loop(string(), C, list(string())) -> list(string()).
format_cookies_loop(Ks, Cookies0, Acc) ->
    Cookies = case (0 =:= 1) of
        true -> cs;
        false -> Cookies0
    end,
    case (is_list(Cookies) andalso Cookies =/= []) of
        true ->
            format_cookies_loop(
                Ks,
                al_cdr(Cookies),
                al_cons((Ks ++ ": " ++ sanitize_hdr_str(al_str(al_car(Cookies))) ++ "\r\n"), Acc)
            );
        false -> Acc
    end.

%% Emit only valid field names, and use the same OWS-trimmed spelling for wire output and framing.
%% Return #(chunks has-cl has-conn has-te has-host), with at most one caller-supplied Content-Length.
% -spec format_headers_tracked(#{K => U}, list(K), list(string()), boolean(), boolean(), boolean(), boolean(), boolean(), boolean()) -> hdrstate().
format_headers_tracked(Hdrs, Keys, Acc, HasCl, HasConn, HasTe, HasHost, DropCl, DropTe) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> al_vec([Acc, HasCl, HasConn, HasTe, HasHost]);
        false ->
            K0 = al_car(Keys),
            Name = trim_ows(al_str(K0)),
            N = al_len(Name),
            Cl = case (N =:= 14) of true -> eq_ci_slice_p(Name, 0, 14, "content-length"); false -> nil end,
            Te = case (N =:= 17) of true -> eq_ci_slice_p(Name, 0, 17, "transfer-encoding"); false -> nil end,
            case ((al_truthy(Cl) andalso (al_truthy(DropCl) orelse al_truthy(HasCl))) orelse
                (al_truthy(Te) andalso al_truthy(DropTe)) orelse
                (not al_truthy(token_range_p(Name, 0, N)))) of
                true -> format_headers_tracked(Hdrs, al_cdr(Keys), Acc, HasCl, HasConn, HasTe, HasHost, DropCl, DropTe);
                false ->
                    V = case (0 =:= 1) of
                        true -> v;
                        false -> maps:get(K0, Hdrs, nil)
                    end,
                    Lines = case ((N =:= 10) andalso
                        al_truthy(eq_ci_slice_p(Name, 0, 10, "set-cookie")) andalso
                        ((V =:= nil orelse V =:= []) orelse (is_list(V) andalso V =/= []))) of
                        true -> format_cookies_loop(Name, V, Acc);
                        false -> al_cons((Name ++ ": " ++ sanitize_hdr_str(al_str(V)) ++ "\r\n"), Acc)
                    end,
                    format_headers_tracked(
                        Hdrs,
                        al_cdr(Keys),
                        Lines,
                        case HasCl of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Cl end,
                        case HasConn of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case (N =:= 10) of true -> eq_ci_slice_p(Name, 0, 10, "connection"); false -> nil end
                        end,
                        case HasTe of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Te end,
                        case HasHost of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                case (N =:= 4) of true -> eq_ci_slice_p(Name, 0, 4, "host"); false -> nil end
                        end,
                        DropCl,
                        DropTe
                    )
            end
    end.

%% Lowercases ASCII letters of s (exported ascii-lower).
% -spec http_ascii_lower(string()) -> string().
http_ascii_lower(S) ->
    ascii_lower(S).

%% Trims HTTP optional whitespace from both ends of s (exported trim-ows).
% -spec http_trim_ows(string()) -> string().
http_trim_ows(S) ->
    trim_ows(S).

%% Parses an OWS-trimmed non-negative decimal integer, returning -1 on invalid input (exported parse-nonneg-int).
% -spec http_parse_nonneg_int(string()) -> integer().
http_parse_nonneg_int(Raw) ->
    parse_nonneg_int(Raw).

%% Case-insensitive ASCII equality of raw[lo..hi) and lowercase target (exported eq-ci-slice-p).
% -spec http_eq_ci_slice_p(string(), integer(), integer(), string()) -> boolean().
http_eq_ci_slice_p(Raw, Lo, Hi, Target) ->
    eq_ci_slice_p(Raw, Lo, Hi, Target).

%% True when s[lo..hi) is a non-empty RFC 9110 token (exported token-range-p).
% -spec http_token_range_p(string(), integer(), integer()) -> boolean().
http_token_range_p(S, Lo, Hi) ->
    token_range_p(S, Lo, Hi).

%% True when comma-separated header value val lists target-lower case-insensitively (exported header-has-token-ci-p).
% -spec http_header_has_token_ci_p(string(), string()) -> boolean().
http_header_has_token_ci_p(Val, TargetLower) ->
    header_has_token_ci_p(Val, TargetLower).

%% Keep-alive decision for an HTTP version and parsed headers (exported should-keep-alive-p).
% -spec http_should_keep_alive_p(string(), httpheaders()) -> boolean().
http_should_keep_alive_p(Version, Headers) ->
    should_keep_alive_p(Version, Headers).

%% True when an HTTP head block has no NUL byte and no bare CR or bare LF (exported head-framing-ok-p).
% -spec http_head_framing_ok_p(string()) -> boolean().
http_head_framing_ok_p(Blk) ->
    head_framing_ok_p(Blk).

%% Parses the response header fields of raw[pos..n) with strict RFC 9112 5.1 syntax, returning nil on malformed headers.
% -spec http_parse_headers(string(), integer(), integer()) -> httpheaders() | nil.
http_parse_headers(Raw, Pos, N) ->
    parse_headers_loop(Raw, Pos, N, #{}, nil, nil).

%% Reads exactly want body bytes starting from buf then fd (exported read-exact-body).
% !caps: !io
% -spec http_read_exact_body(integer(), string(), integer(), integer()) -> rdres().
http_read_exact_body(Fd, Buf, Want, TimeoutMs) ->
    read_exact_body(Fd, Buf, Want, TimeoutMs).

%% Reads a chunked body of at most max-body bytes from buf then fd (exported read-chunked-loop from a fresh total).
% !caps: !io
% -spec http_read_chunked(integer(), string(), integer(), integer()) -> rdres().
http_read_chunked(Fd, Buf, MaxBody, TimeoutMs) ->
    read_chunked_loop(Fd, Buf, MaxBody, TimeoutMs, 0, nil).

%% Reports a framing failure without retaining the rejected input.
% local
% -spec tcp_req_error(atom(), string()) -> tcpreq().
tcp_req_error(Tag, Detail) ->
    al_vec([Tag, Detail, nil, "", 0, nil, nil]).

%% Resolves framing before reading a request body. An empty field still counts as present.
% local
% !caps: !io
% -spec read_tcp_request_body(integer(), string(), string() | nil, string() | nil, integer(), integer()) -> rdres().
read_tcp_request_body(Fd, Rest, Te, Cl, MaxBody, TimeoutMs) ->
    case ((not (Te =:= nil orelse Te =:= [])) andalso (not (Cl =:= nil orelse Cl =:= []))) of
        true -> al_vec(['bad-request', "conflicting transfer-encoding and content-length", ""]);
        false -> case (not (Te =:= nil orelse Te =:= [])) of
            true -> case (ascii_lower(trim_ows(Te)) =:= "chunked") of
                true -> read_chunked_loop(Fd, Rest, MaxBody, TimeoutMs, 0, nil);
                false -> al_vec(['bad-request', "unsupported transfer-encoding", ""])
            end;
            false -> case (not (Cl =:= nil orelse Cl =:= [])) of
                true -> Size = parse_nonneg_int(Cl),
                case (Size < 0) of
                    true -> al_vec(['bad-request', "invalid content-length", ""]);
                    false -> case (Size > MaxBody) of
                        true -> al_vec(['body-too-large', "body too large", ""]);
                        false -> read_exact_body(Fd, Rest, Size, TimeoutMs)
                    end
                end;
                false -> al_vec([ok, "", Rest])
            end
        end
    end.

%% The request record of one parse. prev is the previous result on the same connection: when its request holds
%% exactly the nine plain fields it is the template, and only the fields whose values differ are put, which is
%% much cheaper than building a fresh nine-field record; otherwise a fresh record is built.
% local
% -spec build_tcp_req(tcpreq(), string(), string(), string(), string(), httpheaders(), string(), integer(), boolean(), integer()) -> httpparsereq().
build_tcp_req(Prev, Method, Path, Query, Version, Headers, Body, Fd, Ka, WrTmo) ->
    Pr = al_at(Prev, 2),
    case ((Pr =:= nil orelse Pr =:= []) orelse (not (al_len(Pr) =:= 9))) of
        true -> #{':method' => Method, ':path' => Path, ':query' => Query, ':version' => Version, ':headers' => Headers, ':body' => Body, ':fd' => Fd, ':keep-alive' => Ka, ':write-timeout-ms' => WrTmo};
        false ->
            R0 = case (maps:get(':method', Pr, nil) =:= Method) of
                true -> Pr;
                false -> maps:put(':method', Method, Pr)
            end,
            R1 = case (maps:get(':path', R0, nil) =:= Path) of
                true -> R0;
                false -> maps:put(':path', Path, R0)
            end,
            R2 = case (maps:get(':query', R1, nil) =:= Query) of
                true -> R1;
                false -> maps:put(':query', Query, R1)
            end,
            R3 = case (maps:get(':version', R2, nil) =:= Version) of
                true -> R2;
                false -> maps:put(':version', Version, R2)
            end,
            R4 = case (maps:get(':headers', R3, nil) =:= Headers) of
                true -> R3;
                false -> maps:put(':headers', Headers, R3)
            end,
            R5 = case (maps:get(':body', R4, nil) =:= Body) of
                true -> R4;
                false -> maps:put(':body', Body, R4)
            end,
            R6 = case (maps:get(':fd', R5, nil) =:= Fd) of
                true -> R5;
                false -> maps:put(':fd', Fd, R5)
            end,
            R7 = case (maps:get(':keep-alive', R6, nil) =:= Ka) of
                true -> R6;
                false -> maps:put(':keep-alive', Ka, R6)
            end,
            case (maps:get(':write-timeout-ms', R7, nil) =:= WrTmo) of
                true -> R7;
                false -> maps:put(':write-timeout-ms', WrTmo, R7)
            end
    end.

%% Validates a delimited head and copies the unread suffix only for a framed body. prev is the previous result on
%% the connection (see build-tcp-req), whose target strings are reused when the new request repeats them.
% local
% !caps: !io
% -spec parse_tcp_request(integer(), string(), integer(), integer(), integer(), integer(), integer(), tcpreq()) -> tcpreq().
parse_tcp_request(Fd, Raw, Base, End, RdTmo, MaxBody, WrTmo, Prev) ->
    Pr = al_at(Prev, 2),
    RlineEnd = string_find(Raw, "\r\n", Base),
    Rl = parse_request_line_range(
        Raw,
        Base,
        RlineEnd,
        case (Pr =:= nil orelse Pr =:= []) of
            true -> "";
            false -> maps:get(':path', Pr, nil)
        end,
        case (Pr =:= nil orelse Pr =:= []) of
            true -> "";
            false -> maps:get(':query', Pr, nil)
        end
    ),
    Headers = case (al_at(Rl, 0) =:= ok) of
        true -> parse_headers_loop(Raw, al_wrap((RlineEnd + 2)), End, #{}, nil, true);
        false -> nil
    end,
    case (not (al_at(Rl, 0) =:= ok)) of
        true -> tcp_req_error('bad-request', al_at(Rl, 1));
        false -> case (Headers =:= nil orelse Headers =:= []) of
            true -> tcp_req_error('bad-request', "invalid header field");
            false -> case (not (al_truthy(host_repeats_p(Pr, Headers)) orelse
                al_truthy(request_host_ok_p(al_at(Rl, 4), al_at(Rl, 1), al_at(Rl, 2), Headers)))) of
                true -> tcp_req_error('bad-request', "missing or invalid Host");
                false -> Method = al_at(Rl, 1),
                Version = al_at(Rl, 4),
                Te0 = maps:get("transfer-encoding", Headers, nil),
                Te = case is_list(Te0) of
                    true -> Te0;
                    false -> nil
                end,
                HasTe = (not (Te =:= nil orelse Te =:= [])),
                Ka = case (al_truthy(HasTe) andalso (Version =:= "HTTP/1.0")) of
                    true -> nil;
                    false -> should_keep_alive_p(Version, Headers)
                end,
                Cl0 = maps:get("content-length", Headers, nil),
                Cl = case is_list(Cl0) of
                    true -> Cl0;
                    false -> nil
                end,
                Framed = case HasTe of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not (Cl =:= nil orelse Cl =:= []))
                end,
                Next = al_wrap((End + 4)),
                Br = case al_truthy(Framed) of
                    true -> read_tcp_request_body(Fd, after_header(Raw, End), Te, Cl, MaxBody, RdTmo);
                    false -> nil
                end,
                case ((not (Br =:= nil orelse Br =:= [])) andalso (not (al_at(Br, 0) =:= ok))) of
                    true ->
                        tcp_req_error(
                            case (al_at(Br, 0) =:= 'body-too-large') of
                                true -> 'body-too-large';
                                false -> 'bad-request'
                            end,
                            al_at(Br, 1)
                        );
                    false ->
                        al_vec([
                            ok,
                            "",
                            build_tcp_req(
                                Prev,
                                Method,
                                al_at(Rl, 2),
                                al_at(Rl, 3),
                                Version,
                                Headers,
                                case (Br =:= nil orelse Br =:= []) of
                                    true -> "";
                                    false -> al_at(Br, 1)
                                end,
                                Fd,
                                Ka,
                                WrTmo
                            ),
                            case (Br =:= nil orelse Br =:= []) of
                                true -> Raw;
                                false -> al_at(Br, 2)
                            end,
                            case (Br =:= nil orelse Br =:= []) of
                                true -> Next;
                                false -> 0
                            end,
                            case (not al_truthy(Framed)) of
                                true ->
                                    case al_truthy(Ka) of
                                        true ->
                                            ((Base =:= 0) andalso
                                                (Next =< 256) andalso
                                                (Next =:= al_len(Raw)) andalso
                                                (Version =:= "HTTP/1.1") andalso
                                                ((Method =:= "GET") orelse (Method =:= "HEAD")));
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            nil
                        ])
                end
            end
        end
    end.

%% Length of the common prefix of a and b, scanning from i up to n (at most both lengths), 7 bytes at a time.
% local
% -spec common_prefix_len(string(), string(), integer(), integer()) -> integer().
common_prefix_len(A, B, I, N) ->
    case ((al_wrap((I + 7)) =< N) andalso (bytes_u56_at(A, I) =:= bytes_u56_at(B, I))) of
        true -> common_prefix_len(A, B, al_wrap((I + 7)), N);
        false -> case ((I < N) andalso (al_at(A, I) =:= al_at(B, I))) of
            true -> common_prefix_len(A, B, al_wrap((I + 1)), N);
            false -> I
        end
    end.

%% Length of the common suffix of a[..ae) and b[..be), counting from j matched bytes up to m, 7 bytes at a time.
% local
% -spec common_suffix_len(string(), integer(), string(), integer(), integer(), integer()) -> integer().
common_suffix_len(A, Ae, B, Be, J, M) ->
    case ((al_wrap((J + 7)) =< M) andalso
        (bytes_u56_at(A, al_wrap((Ae - al_wrap((J + 7))))) =:= bytes_u56_at(B, al_wrap((Be - al_wrap((J + 7))))))) of
        true -> common_suffix_len(A, Ae, B, Be, al_wrap((J + 7)), M);
        false -> case ((J < M) andalso
            (al_at(A, al_wrap((Ae - al_wrap((J + 1))))) =:= al_at(B, al_wrap((Be - al_wrap((J + 1))))))) of
            true -> common_suffix_len(A, Ae, B, Be, al_wrap((J + 1)), M);
            false -> J
        end
    end.

%% Start of the CRLF-terminated line of w that holds offset p, walking lines from pos.
% local
% -spec field_line_start(string(), integer(), integer()) -> integer().
field_line_start(W, Pos, P) ->
    Cr = bytes_find_byte(W, Pos, 13),
    case ((Cr < 0) orelse (Cr >= P)) of
        true -> Pos;
        false -> field_line_start(W, al_wrap((Cr + 2)), P)
    end.

%% Field names whose values drive Host validation, body framing or connection reuse: a head that changes one
%% of them always takes the full parse.
% local
% -spec framing_field_p(string()) -> boolean().
framing_field_p(K) ->
    case al_len(K) of
        4 -> (K =:= "host");
        10 -> (K =:= "connection");
        14 -> (K =:= "content-length");
        17 -> (K =:= "transfer-encoding");
        _ -> nil
    end.

%% The lowercase name of field raw[lo..hi): memo, the name the previous delta changed, when it matches (the match
%% folds only A-Z onto memo's lowercase token bytes, so it proves token syntax), else the parsed name.
% local
% -spec delta_field_name(string(), integer(), integer(), string()) -> string() | nil.
delta_field_name(Raw, Lo, Hi, Memo) ->
    case ((al_len(Memo) > 0) andalso al_truthy(eq_ci_slice_p(Raw, Lo, Hi, Memo))) of
        true -> Memo;
        false -> parse_header_name(Raw, Lo, Hi)
    end.

%% The previous field value of k when head w holds it on exactly one line, whose trimmed value is w[lo..hi): a
%% repeated field has a merged value longer than any one line's, and a Set-Cookie list is not a string.
% local
% -spec single_field_value(httpheaders(), string(), string(), integer(), integer()) -> string() | nil.
single_field_value(Hdrs, K, W, Lo, Hi) ->
    Pv = maps:get(K, Hdrs, nil),
    case (is_list(Pv) andalso
        (al_len(Pv) =:= al_wrap((Hi - Lo))) andalso
        al_truthy(string_eq_at(W, Lo, Pv))) of
        true -> Pv;
        false -> nil
    end.

%% Attempts a single non-framing field delta from w to chunk, returning (values status next-req next-hdrs next-memo).
%% status 2 = delta matched and memoized, 0 = fall back to full strict parse.
% -spec try_delta_step(string(), string(), #{atom() => V}, httpheaders(), string()) -> {integer(), #{atom() => V}, httpheaders(), deltamemo() | nil}.
try_delta_step(Chunk, W, Req, Hdrs, LastKey) ->
    Cn = al_len(Chunk),
    Wn = al_len(W),
    P = common_prefix_len(
        Chunk,
        W,
        0,
        case (Cn < Wn) of
            true -> Cn;
            false -> Wn
        end
    ),
    S = common_suffix_len(
        W,
        Wn,
        Chunk,
        Cn,
        0,
        al_wrap((case (Cn < Wn) of
            true -> Cn;
            false -> Wn
        end - P))
    ),
    RlEnd = string_find(W, "\r\n", 0),
    Pos = field_line_start(W, al_wrap((RlEnd + 2)), P),
    Eol = bytes_find_byte(W, Pos, 13),
    Colon = case (Eol > Pos) of
        true -> bytes_find_byte_in(W, Pos, Eol, 58);
        false -> -1
    end,
    Nel = al_wrap((Eol + al_wrap((Cn - Wn)))),
    case (not ((Cn =< 256) andalso
        (RlEnd >= 0) andalso
        (Colon > Pos) andalso
        (Colon < P) andalso
        (al_wrap((Wn - S)) =< Eol) andalso
        al_truthy(fast_no_ctl_p(Chunk, al_wrap((Colon + 1)), Nel)))) of
        true -> {values, 0, Req, Hdrs, nil};
        false ->
            K = delta_field_name(Chunk, Pos, Colon, LastKey),
            case ((K =:= nil orelse K =:= []) orelse al_truthy(framing_field_p(K))) of
                true -> {values, 0, Req, Hdrs, nil};
                false ->
                    Ovlo = fast_trim_left(W, al_wrap((Colon + 1)), Eol),
                    case al_null(single_field_value(Hdrs, K, W, Ovlo, fast_trim_right(W, Ovlo, Eol))) of
                        true -> {values, 0, Req, Hdrs, nil};
                        false ->
                            Vlo0 = al_wrap((Colon + 1)),
                            HasSp = ((Vlo0 < Nel) andalso (al_at(Chunk, Vlo0) =:= 32)),
                            PreEnd = case al_truthy(HasSp) of
                                true -> al_wrap((Vlo0 + 1));
                                false -> Vlo0
                            end,
                            Vlo = fast_trim_left(Chunk, PreEnd, Nel),
                            Vhi = fast_trim_right(Chunk, Vlo, Nel),
                            Val = case (Vlo < Vhi) of
                                true -> al_sub(Chunk, Vlo, Vhi);
                                false -> ""
                            end,
                            Nhdrs = maps:put(K, Val, Hdrs),
                            Nreq = maps:put(':headers', case (0 =:= 1) of
    true -> maps:get(':headers', Req, nil);
    false -> Nhdrs
end, Req),
                            Pre = al_sub(Chunk, 0, PreEnd),
                            Suf = al_sub(Chunk, Nel, Cn),
                            Nmemo = al_vec([Pre, Suf, PreEnd, al_wrap((Cn - Nel)), K]),
                            {values, 2, Nreq, Nhdrs, Nmemo}
                    end
            end
    end.

%% Exported legacy compatibility wrapper over try-delta-step: reuses rr on exact repeat or derives a TcpReq
%% for a single non-framing field-value delta, returning nil for any other head.
% -spec repeat_http_request(string(), string(), tcpreq()) -> tcpreq() | nil.
repeat_http_request(Chunk, W, Rr) ->
    Req = al_at(Rr, 2),
    case ((not al_truthy(al_at(Rr, 5))) orelse (Req =:= nil orelse Req =:= [])) of
        true -> nil;
        false -> case ((al_len(Chunk) =:= al_len(W)) andalso al_truthy(string_eq_at(Chunk, 0, W))) of
            true -> Rr;
            false -> Hdrs = maps:get(':headers', Req, nil),
            {values, St, _R, Nhdrs, Nmemo} = try_delta_step(Chunk, W, #{':headers' => Hdrs}, Hdrs, al_at(Rr, 1)),
            case (St =:= 2) of
                true ->
                    M = case (Nmemo =:= nil orelse Nmemo =:= []) of
                        true -> nil;
                        false -> al_cons(al_at(Nmemo, 0), al_at(Nmemo, 1))
                    end,
                    K = case (Nmemo =:= nil orelse Nmemo =:= []) of
                        true -> "";
                        false -> al_at(Nmemo, 4)
                    end,
                    al_vec([ok, K, maps:put(':headers', Nhdrs, Req), Chunk, al_len(Chunk), true, M]);
                false -> nil
            end
        end
    end.

%% Wraps an existing request record as a prev TcpReq template for fallback to read-http-request-from.
% -spec make_prev_req(httpparsereq(), string()) -> tcpreq().
make_prev_req(Req, Wire) ->
    al_vec([ok, "", Req, Wire, al_len(Wire), true, nil]).

%% A placeholder previous result for a connection's first request: no template request.
% -spec no_prev_req() -> tcpreq().
no_prev_req() ->
    al_vec([none, "", nil, "", 0, nil, nil]).

%% read-http-request with the connection limits passed directly (no record to check per request) and prev, the
%% previous result this function returned on the same connection (no-prev-req for the first): the new record
%% is built from its request (see build-tcp-req), and a repeated Host value is not validated again.
% !caps: !io
% -spec read_http_request_from(integer(), string(), integer(), integer(), integer(), integer(), integer(), tcpreq()) -> tcpreq().
read_http_request_from(Fd, Buf, Start, RdTmo, MaxHdr, MaxBody, WrTmo, Prev) ->
    Hr = read_header_range(Fd, Buf, Start, MaxHdr, RdTmo, Start),
    case (al_at(Hr, 0) =:= ok) of
        true -> parse_tcp_request(Fd, al_at(Hr, 1), al_at(Hr, 3), al_at(Hr, 2), RdTmo, MaxBody, WrTmo, Prev);
        false -> tcp_req_error(al_at(Hr, 0), al_at(Hr, 1))
    end.

%% Delimits the current request and dispatches it to the strict parser without copying the head.
% !caps: !io
% -spec read_http_request(integer(), string(), integer(), httpcfg()) -> tcpreq().
read_http_request(Fd, Buf, Start, Cfg) ->
    read_http_request_from(
        Fd,
        Buf,
        Start,
        maps:get(':read-timeout-ms', Cfg, nil),
        maps:get(':max-header-bytes', Cfg, nil),
        maps:get(':max-body-bytes', Cfg, nil),
        maps:get(':write-timeout-ms', Cfg, nil),
        no_prev_req()
    ).

%% Parses one complete HTTP/1.1 request over TLS 1.3, returning #('ok "" req next-buf conn1)
%% or #(err-tag detail nil "" conn1). Enforces identical strict RFC 9112 validation as plain HTTP.
% !caps: !io
% -spec tls_read_http_request(acr_tls:tlsconnection(), string(), httpcfg()) -> {atom(), string(), httpparsereq() | nil, string(), acr_tls:tlsconnection()}.
tls_read_http_request(Conn, Buf, Cfg) ->
    MaxHdr = maps:get(':max-header-bytes', Cfg, nil),
    MaxBody = maps:get(':max-body-bytes', Cfg, nil),
    RdTmo = maps:get(':read-timeout-ms', Cfg, nil),
    WrTmo = maps:get(':write-timeout-ms', Cfg, nil),
    case tls_read_header_block(Conn, Buf, MaxHdr, RdTmo, 0) of
        {tlshdrerr, C1, Tag, Detail} -> al_vec([Tag, Detail, nil, "", C1]);
        {tlshdrok, C1_1, HdrBlock, Rest0} -> Hblen = al_len(HdrBlock),
        FirstCrlf = string_find(HdrBlock, "\r\n", 0),
        RlineEnd = case (FirstCrlf >= 0) of
            true -> FirstCrlf;
            false -> Hblen
        end,
        HdrStart = case (FirstCrlf >= 0) of
            true -> al_wrap((FirstCrlf + 2));
            false -> Hblen
        end,
        Rl = case al_truthy(head_framing_ok_p(HdrBlock)) of
            true -> parse_request_line_range(HdrBlock, 0, RlineEnd, "", "");
            false -> al_vec([err, "invalid header framing", "", "", ""])
        end,
        Headers = case (al_at(Rl, 0) =:= ok) of
            true -> parse_headers_loop(HdrBlock, HdrStart, Hblen, #{}, nil, true);
            false -> nil
        end,
        case (not (al_at(Rl, 0) =:= ok)) of
            true -> al_vec(['bad-request', al_at(Rl, 1), nil, "", C1_1]);
            false -> case (Headers =:= nil orelse Headers =:= []) of
                true -> al_vec(['bad-request', "invalid header field", nil, "", C1_1]);
                false -> case (not al_truthy(request_host_ok_p(al_at(Rl, 4), al_at(Rl, 1), al_at(Rl, 2), Headers))) of
                    true -> al_vec(['bad-request', "missing or invalid Host", nil, "", C1_1]);
                    false -> Method = al_at(Rl, 1),
                    Path = al_at(Rl, 2),
                    Query = al_at(Rl, 3),
                    Version = al_at(Rl, 4),
                    HasTe = maps:is_key("transfer-encoding", Headers),
                    Ka = case (al_truthy(HasTe) andalso (Version =:= "HTTP/1.0")) of
                        true -> nil;
                        false -> should_keep_alive_p(Version, Headers)
                    end,
                    Te0 = case al_truthy(HasTe) of
                        true -> maps:get("transfer-encoding", Headers, nil);
                        false -> ""
                    end,
                    Te = case is_list(Te0) of
                        true -> Te0;
                        false -> ""
                    end,
                    HasCl = maps:is_key("content-length", Headers),
                    case (al_truthy(HasTe) andalso al_truthy(HasCl)) of
                        true -> al_vec(['bad-request', "conflicting transfer-encoding and content-length", nil, "", C1_1]);
                        false -> case al_truthy(HasTe) of
                            true -> case (not (ascii_lower(trim_ows(Te)) =:= "chunked")) of
                                true -> al_vec(['bad-request', "unsupported transfer-encoding", nil, "", C1_1]);
                                false ->
                                    case tls_read_chunked_loop(C1_1, Rest0, MaxBody, RdTmo, 0, nil) of
                                        {tlsbuftoolarge, C2, Msg} -> al_vec(['body-too-large', Msg, nil, "", C2]);
                                        {tlsbuferr, C2_1, Msg_1} -> al_vec(['bad-request', Msg_1, nil, "", C2_1]);
                                        {tlsbufok, C2_2, Body, Rest1} -> al_vec([
                                            ok,
                                            "",
                                            #{':method' => Method, ':path' => Path, ':query' => Query, ':version' => Version, ':headers' => Headers, ':body' => Body, ':fd' => -1, ':tls-conn' => C2_2, ':keep-alive' => Ka, ':write-timeout-ms' => WrTmo},
                                            Rest1,
                                            C2_2
                                        ]);
                                        _ -> nil
                                    end
                            end;
                            false -> case al_truthy(HasCl) of
                                true -> Cl0 = maps:get("content-length", Headers, nil),
                                Cl = case is_list(Cl0) of
                                    true -> parse_nonneg_int(Cl0);
                                    false -> -1
                                end,
                                case (Cl < 0) of
                                    true -> al_vec(['bad-request', "invalid content-length", nil, "", C1_1]);
                                    false -> case (Cl > MaxBody) of
                                        true -> al_vec(['body-too-large', "body too large", nil, "", C1_1]);
                                        false -> case tls_read_exact_body(C1_1, Rest0, Cl, RdTmo) of
                                            {tlsbuftoolarge, C2_3, Msg_2} -> al_vec(['body-too-large', Msg_2, nil, "", C2_3]);
                                            {tlsbuferr, C2_4, Msg_3} -> al_vec(['bad-request', Msg_3, nil, "", C2_4]);
                                            {tlsbufok, C2_5, Body_1, Rest1_1} -> al_vec([
                                                ok,
                                                "",
                                                #{':method' => Method, ':path' => Path, ':query' => Query, ':version' => Version, ':headers' => Headers, ':body' => Body_1, ':fd' => -1, ':tls-conn' => C2_5, ':keep-alive' => Ka, ':write-timeout-ms' => WrTmo},
                                                Rest1_1,
                                                C2_5
                                            ]);
                                            _ -> nil
                                        end
                                    end
                                end;
                                false -> al_vec([
                                    ok,
                                    "",
                                    #{':method' => Method, ':path' => Path, ':query' => Query, ':version' => Version, ':headers' => Headers, ':body' => "", ':fd' => -1, ':tls-conn' => C1_1, ':keep-alive' => Ka, ':write-timeout-ms' => WrTmo},
                                    Rest0,
                                    C1_1
                                ])
                            end
                        end
                    end
                end
            end
        end;
        _ -> nil
    end.

%% Returns t if status forbids a response body and an implied Content-Length (1xx, 204, 304).
% -spec status_no_body_p(integer()) -> boolean().
status_no_body_p(Status) ->
    (((Status >= 100) andalso (Status < 200)) orelse (Status =:= 204) orelse (Status =:= 304)).

%% Returns t if status is informational (1xx), which a client never takes as the final response to a request.
% -spec status_interim_p(integer()) -> boolean().
status_interim_p(Status) ->
    ((Status >= 100) andalso (Status < 200)).

%% Normalizes an HTTP status code to an RFC 9110 3-digit code (100..999), defaulting invalid values to 200.
% -spec valid_http_status(integer()) -> integer().
valid_http_status(Status) ->
    case ((Status >= 100) andalso (Status =< 999)) of
        true -> Status;
        false -> 200
    end.

%% Returns t if any header entry in hdrs specifies Connection containing exact token "close".
% local
% -spec headers_close_loop(#{K => U}, list(K)) -> boolean().
headers_close_loop(Hdrs, Keys) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> nil;
        false ->
            K0 = al_car(Keys),
            Name = trim_ows(al_str(K0)),
            case ((al_len(Name) =:= 10) andalso
                al_truthy(eq_ci_slice_p(Name, 0, 10, "connection")) andalso
                al_truthy(header_has_token_ci_p(sanitize_hdr_str(al_str(maps:get(K0, Hdrs, nil))), "close"))) of
                true -> true;
                false -> headers_close_loop(Hdrs, al_cdr(Keys))
            end
    end.

%% Returns t if headers map hdrs explicitly sets a Connection header with exact token "close".
% -spec headers_closes_conn_p(#{K => U}) -> boolean().
headers_closes_conn_p(Hdrs) ->
    headers_close_loop(Hdrs, maps:keys(Hdrs)).

%% Returns t if header map hdrs explicitly sets a Connection header with exact token "close".
% -spec hdrs_closes_conn_p(httprespheaders()) -> boolean().
hdrs_closes_conn_p(Hdrs) ->
    case (al_len(Hdrs) > 0) of
        true ->
            case (not ((al_len(Hdrs) =:= 1) andalso maps:is_key("content-type", Hdrs))) of
                true ->
                    headers_closes_conn_p(Hdrs);
                false -> nil
            end;
        false -> nil
    end.

%% Returns a complete wire line for either built-in media type without converting or sanitizing it.
% -spec canonical_content_type_line(U) -> string() | nil.
canonical_content_type_line(Ct) ->
    case (Ct =:= "application/json; charset=utf-8") of
        true -> "content-type: application/json; charset=utf-8\r\n";
        false -> case (Ct =:= "text/plain; charset=utf-8") of
            true -> "content-type: text/plain; charset=utf-8\r\n";
            false -> nil
        end
    end.

%% Small responses can reuse decimal length strings instead of allocating a conversion per write.
% local
% -spec body_length_text(integer()) -> string().
body_length_text(Size) ->
    case (Size < 100) of
        true ->
            al_at(al_vec([
    "0",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "10",
    "11",
    "12",
    "13",
    "14",
    "15",
    "16",
    "17",
    "18",
    "19",
    "20",
    "21",
    "22",
    "23",
    "24",
    "25",
    "26",
    "27",
    "28",
    "29",
    "30",
    "31",
    "32",
    "33",
    "34",
    "35",
    "36",
    "37",
    "38",
    "39",
    "40",
    "41",
    "42",
    "43",
    "44",
    "45",
    "46",
    "47",
    "48",
    "49",
    "50",
    "51",
    "52",
    "53",
    "54",
    "55",
    "56",
    "57",
    "58",
    "59",
    "60",
    "61",
    "62",
    "63",
    "64",
    "65",
    "66",
    "67",
    "68",
    "69",
    "70",
    "71",
    "72",
    "73",
    "74",
    "75",
    "76",
    "77",
    "78",
    "79",
    "80",
    "81",
    "82",
    "83",
    "84",
    "85",
    "86",
    "87",
    "88",
    "89",
    "90",
    "91",
    "92",
    "93",
    "94",
    "95",
    "96",
    "97",
    "98",
    "99"
]), Size);
        false -> al_str(Size)
    end.

%% Emits default framing and a canonical Content-Type (or no type) directly into one buffer.
% -spec format_simple_response(string(), string(), string(), string(), integer(), boolean()) -> string().
format_simple_response(StatusLine, TypeLine, ConnLine, Body, BodySize, NoBody) ->
    case al_truthy(NoBody) of
        true -> (StatusLine ++ TypeLine ++ ConnLine);
        false -> (StatusLine ++ TypeLine ++ "content-length: " ++ body_length_text(BodySize) ++ "\r\n" ++ ConnLine ++ Body)
    end.

%% Serializes a complete non-chunked HTTP/1.1 response into a single wire string.
% -spec format_http_response_parts(integer(), httprespheaders(), string(), boolean(), boolean()) -> string().
format_http_response_parts(Status0, Hdrs, Body0, KeepAlive, HeadP) ->
    Status = valid_http_status(Status0),
    NoBody = status_no_body_p(Status),
    Body = case (al_truthy(HeadP) orelse al_truthy(NoBody)) of
        true -> "";
        false -> Body0
    end,
    StatusLine = format_status_line(Status),
    Hlen = al_len(Hdrs),
    ConnHdr = case al_truthy(KeepAlive) of
        true -> "connection: keep-alive\r\n\r\n";
        false -> "connection: close\r\n\r\n"
    end,
    case (Hlen =:= 0) of
        true -> format_simple_response(StatusLine, "", ConnHdr, Body, al_len(Body0), NoBody);
        false -> case ((Hlen =:= 1) andalso maps:is_key("content-type", Hdrs)) of
            true -> Ct = maps:get("content-type", Hdrs, nil),
            format_simple_response(
                StatusLine,
                begin
                    _XarT18Tmp535 = canonical_content_type_line(Ct),
                    case (_XarT18Tmp535 =:= nil orelse _XarT18Tmp535 =:= false) of
                        true -> ("content-type: " ++ sanitize_hdr_str(al_str(Ct)) ++ "\r\n");
                        false ->
                            Line = _XarT18Tmp535,
                            Line
                    end
                end,
                ConnHdr,
                Body,
                al_len(Body0),
                NoBody
            );
            false -> KeepCl = case case al_truthy(HeadP) of true -> (not al_truthy(NoBody)); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (Status =:= 304)
            end,
            Ft = format_headers_tracked(
                Hdrs,
                maps:keys(Hdrs),
                [StatusLine],
                nil,
                nil,
                nil,
                nil,
                (not al_truthy(KeepCl)),
                true
            ),
            H1 = al_at(Ft, 0),
            HasCl = al_at(Ft, 1),
            HasConn = al_at(Ft, 2),
            HasTe = al_at(Ft, 3),
            H2 = case (al_truthy(NoBody) orelse al_truthy(HasCl) orelse al_truthy(HasTe)) of
                true -> H1;
                false -> al_cons(("content-length: " ++ al_str(al_len(Body0)) ++ "\r\n"), H1)
            end,
            H3 = case al_truthy(HasConn) of
                true -> H2;
                false ->
                    al_cons(case al_truthy(KeepAlive) of
    true -> "connection: keep-alive\r\n";
    false -> "connection: close\r\n"
end, H2)
            end,
            Parts = case (al_len(Body) > 0) of
                true -> [Body | al_cons("\r\n", H3)];
                false -> al_cons("\r\n", H3)
            end,
            bytes_concat(lists:reverse(Parts))
        end
    end.

%% Drops Content-Length, Transfer-Encoding and every Connection header variant from handler headers.
% -spec strip_framing_loop(#{K => U}, list(K)) -> #{K => U}.
strip_framing_loop(Hdrs, Keys) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Hdrs;
        false ->
            K0 = al_car(Keys),
            Name = trim_ows(al_str(K0)),
            N = al_len(Name),
            Drop = case case (N =:= 14) of true -> eq_ci_slice_p(Name, 0, 14, "content-length"); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (N =:= 17) of true -> eq_ci_slice_p(Name, 0, 17, "transfer-encoding"); false -> nil end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (N =:= 10) of true -> eq_ci_slice_p(Name, 0, 10, "connection"); false -> nil end
                    end
            end,
            strip_framing_loop(
                case al_truthy(Drop) of
                    true -> maps:remove(K0, Hdrs);
                    false -> Hdrs
                end,
                al_cdr(Keys)
            )
    end.

%% Copy headers into a canonical (map str str) so HTTPS fallback can attach canonical framing headers.
% -spec copy_str_headers(#{K => U}, list(K), #{string() => string()}) -> #{string() => string()}.
copy_str_headers(Hdrs, Keys, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K0 = al_car(Keys),
            copy_str_headers(Hdrs, al_cdr(Keys), al_put(Acc, al_str(K0), al_str(maps:get(K0, Hdrs, nil))))
    end.

%% Format the initial wire head for a chunked, raw HTTP/1.0, or header-only stream response.
% -spec stream_head_wire(integer(), #{K => U}, boolean(), boolean(), boolean()) -> string().
stream_head_wire(Status, Hdrs, NoBody, Raw, KaEff) ->
    StatusLine = format_status_line(Status),
    HdrsOut = case al_truthy(Raw) of
        true -> strip_framing_loop(Hdrs, maps:keys(Hdrs));
        false -> Hdrs
    end,
    Ft = format_headers_tracked(HdrsOut, maps:keys(HdrsOut), [StatusLine], nil, nil, nil, nil, true, true),
    H1 = al_at(Ft, 0),
    HasConn = al_at(Ft, 2),
    H2 = case (al_truthy(NoBody) orelse al_truthy(Raw)) of
        true -> H1;
        false -> al_cons("transfer-encoding: chunked\r\n", H1)
    end,
    H3 = case al_truthy(HasConn) of
        true -> H2;
        false ->
            al_cons(case al_truthy(KaEff) of
    true -> "connection: keep-alive\r\n";
    false -> "connection: close\r\n"
end, H2)
    end,
    bytes_concat(lists:reverse(al_cons("\r\n", H3))).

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

