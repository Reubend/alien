% [Alien pure view (erlang) | 108 fns, 14 structs | 50 effectful]
% effects: spawn=3
-module(acr_redis).
-export([resp_max_depth/0, resp_max_bulk_len/0, resp_max_elems/0, resp_max_line_len/0, resp_max_push_skip/0, redis_max_timeout_ms/0, redis_pool_checkout_ms/0, resp_encode/1, resp_encode_cmd/1, resp_decode_at/2, resp_decode/1, redis_connect/3, redis_cmd/2, redis_get/2, redis_set/3, redis_del/2, redis_incr/2, redis_pipeline/2, redis_close/1, redis_pool_start/4, redis_pool_checkout/2, redis_pool_checkin/2, redis_pool_drop/2, redis_pool_cmd_opts/3, redis_pool_cmd/2, redis_pool_stats/1, redis_pool_stop/1]).

%% Handle wrapping a live Redis TCP connection actor and its per-request timeout.
-record(redisconn, {actor, timeout_ms}).

%% Snapshot of pool accounting: idle and leased connections, open slots (idle + leased + pending
%% connects), queued waiters, in-flight background connects, and whether the pool is stopping.
-record(redispoolstats, {idle, leased, open, waiters, pending, stopping}).

%% Handle wrapping a running Redis connection pool manager actor.
-record(redispool, {actor}).

%% Incremental O(N) RESP2/RESP3 frame-completion scanner for trickled reads (avoids O(N^2) buffer copy & re-parse).
%% status: 0 = need more bytes, 1 = frame complete or malformed (join chunks once and run resp-decode-at).
-record(respscan, {status, rem_, skip, line_chunks, line_len, prev_cr}).

%% Static pool configuration used by background connector actors.
-record(poolcfg, {host, port, timeout_ms, size}).

%% Queued pool checkout request: the caller pid and its per-request correlation ref.
-record(poolwaiter, {reply, ref}).

%% Active lease: the monitored caller holding conn under checkout ref.
-record(poollease, {holder, ref, conn}).

%% Pool manager state. open counts idle + leased + pending connects and never exceeds the pool size;
%% waiters are newest-first; mons lists callers already monitored for crash cleanup.
-record(poolst, {idle, waiters, leases, open, pending, mons, stopping}).

%% Unified RESP3 and RESP2 value AST supporting all wire types.
%% -type respval() :: {respsimple, string()} | {resperror, string()} | {respint, integer()} | {respbulk, string()} | {respnull} | {respbool, boolean()} | {respdouble, float()} | {respbignum, string()} | {respbloberror, string()} | {respverbatim, string(), string()} | {resparray, list(respval())} | {respmap, list({respval(), respval()})} | {respset, list(respval())} | {resppush, list(respval())}.

%% Typed request protocol sent to a Redis connection actor (RConnShutdown closes without a reply).
%% -type redisconnmsg() :: {rconncmd, pid(), integer(), list(string())} | {rconnpipeline, pid(), integer(), list(list(string()))} | {rconnclose, pid(), integer()} | {rconnshutdown}.

%% Typed response protocol returned by a Redis connection actor.
%% -type redisconnreply() :: {rconnvalreply, integer(), result(respval(), string())} | {rconnpipereply, integer(), result(list(respval()), string())} | {rconnclosereply, integer(), boolean()}.

%% Typed request protocol sent to a Redis connection pool manager actor. RPoolConnected is sent
%% only by the pool's own background connector actors.
%% -type redispoolmsg() :: {rpoolcheckout, pid(), integer()} | {rpoolcheckin, redisconn()} | {rpooldrop, redisconn()} | {rpoolcancel, pid(), integer()} | {rpoolconnected, result(redisconn(), string())} | {rpoolstats, pid(), integer()} | {rpoolstop, pid(), integer()}.

%% Typed response protocol returned by a Redis connection pool manager actor.
%% -type redispoolreply() :: {rpoolconnreply, integer(), result(redisconn(), string())} | {rpoolcancelack, integer()} | {rpoolstatsreply, integer(), redispoolstats()} | {rpoolstopreply, integer(), boolean()}.

%% Explicit continuation frame for O(1)-stack RESP3 aggregate decoding under Wasm32 --wasm-no-tail-call.
%% DecSeq kind: 0 = RespArray, 1 = RespSet, 2 = RespPush.
%% -type respdecframe() :: {decseq, integer(), integer(), list(respval())} | {decmap, integer(), respval() | nil, list({respval(), respval()})} | {decattr, integer()}.

% module acr_redis

%% Maximum aggregate nesting depth allowed during RESP3/RESP2 encoding and decoding.
% -spec resp_max_depth() -> integer().
resp_max_depth() ->
    64.

%% Maximum bulk string, blob error, or verbatim string payload length (16 MiB).
% -spec resp_max_bulk_len() -> integer().
resp_max_bulk_len() ->
    16777216.

%% Maximum element count allowed in a single RESP3 array, map, set, or push.
% -spec resp_max_elems() -> integer().
resp_max_elems() ->
    65536.

%% Maximum single RESP header/simple line length before CRLF (64 KiB).
% -spec resp_max_line_len() -> integer().
resp_max_line_len() ->
    65536.

%% Maximum consecutive out-of-band RESP3 Push frames skipped while awaiting one command reply.
% -spec resp_max_push_skip() -> integer().
resp_max_push_skip() ->
    4096.

%% Largest accepted per-request timeout-ms for Redis connections (1 hour); timeouts must be >= 1.
% -spec redis_max_timeout_ms() -> integer().
redis_max_timeout_ms() ->
    3600000.

%% Default time redis-pool-cmd waits for a pool checkout before cancelling its queued request.
% -spec redis_pool_checkout_ms() -> integer().
redis_pool_checkout_ms() ->
    30000.

make_redisconn(Actor, TimeoutMs) -> #redisconn{actor = Actor, timeout_ms = TimeoutMs}.
redisconn_p(X) -> is_record(X, redisconn).
redisconn_actor(#redisconn{actor = Val}) -> Val.
redisconn_with_actor(Rec, Val) -> Rec#redisconn{actor = Val}.
redisconn_timeout_ms(#redisconn{timeout_ms = Val}) -> Val.
redisconn_with_timeout_ms(Rec, Val) -> Rec#redisconn{timeout_ms = Val}.

make_redispoolstats(Idle, Leased, Open, Waiters, Pending, Stopping) -> #redispoolstats{idle = Idle, leased = Leased, open = Open, waiters = Waiters, pending = Pending, stopping = Stopping}.
redispoolstats_p(X) -> is_record(X, redispoolstats).
redispoolstats_idle(#redispoolstats{idle = Val}) -> Val.
redispoolstats_with_idle(Rec, Val) -> Rec#redispoolstats{idle = Val}.
redispoolstats_leased(#redispoolstats{leased = Val}) -> Val.
redispoolstats_with_leased(Rec, Val) -> Rec#redispoolstats{leased = Val}.
redispoolstats_open(#redispoolstats{open = Val}) -> Val.
redispoolstats_with_open(Rec, Val) -> Rec#redispoolstats{open = Val}.
redispoolstats_waiters(#redispoolstats{waiters = Val}) -> Val.
redispoolstats_with_waiters(Rec, Val) -> Rec#redispoolstats{waiters = Val}.
redispoolstats_pending(#redispoolstats{pending = Val}) -> Val.
redispoolstats_with_pending(Rec, Val) -> Rec#redispoolstats{pending = Val}.
redispoolstats_stopping(#redispoolstats{stopping = Val}) -> Val.
redispoolstats_with_stopping(Rec, Val) -> Rec#redispoolstats{stopping = Val}.

make_redispool(Actor) -> #redispool{actor = Actor}.
redispool_p(X) -> is_record(X, redispool).
redispool_actor(#redispool{actor = Val}) -> Val.
redispool_with_actor(Rec, Val) -> Rec#redispool{actor = Val}.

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

%% Process-wide unique correlation ref via acr-make-ref (falling back to monotonic clock on stock runtime).
% local
% !caps: (!io !actors)
% -spec fresh_ref() -> integer().
fresh_ref() ->
    R = acr_ref:acr_make_ref(),
    case (R =:= nil orelse R =:= []) of
        true -> sys_time_ns();
        false -> R
    end.

%% Pre-allocated decimal strings for 0..63 to avoid per-token integer formatting allocations.
% local
% -spec small_int_table() -> list(string()).
small_int_table() ->
    al_vec([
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
        "63"
    ]).

%% Format integer n as decimal string, using the zero-alloc constant table for 0..63.
% local
% -spec int_str(integer()) -> string().
int_str(N) ->
    case ((N >= 0) andalso (N < 64)) of
        true -> al_at(small_int_table(), N);
        false -> al_str(N)
    end.

%% Return t iff s can be framed as a RESP line: no CR or LF bytes and at most RESP-MAX-LINE-LEN bytes.
% local
% -spec line_safe_p(string()) -> boolean().
line_safe_p(S) ->
    ((al_len(S) =< 65536) andalso
        (bytes_find_byte(S, 0, 13) < 0) andalso
        (bytes_find_byte(S, 0, 10) < 0)).

%% Push a length-prefixed blob (bulk string or blob error) onto reversed chunk list acc.
% local
% -spec push_blob(string(), string(), list(string())) -> result(list(string()), string()).
push_blob(Prefix, S, Acc) ->
    N = al_len(S),
    case (N > 16777216) of
        true -> err("limit: RESP bulk payload exceeds 16 MiB");
        false -> ok(["\r\n" | [S | ["\r\n" | [int_str(N) | al_cons(Prefix, Acc)]]]])
    end.

%% Prepend reversed RespVal items tagged with depth onto worklist rest in wire order (O(1) stack).
% local
% -spec push_enc_items_rev(list(respval()), integer(), list({respval(), integer()})) -> list({respval(), integer()}).
push_enc_items_rev(Rxs, Depth, Rest) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Rest;
        false -> push_enc_items_rev(al_cdr(Rxs), Depth, al_cons(al_cons(al_car(Rxs), Depth), Rest))
    end.

%% Prepend reversed (key . val) RespVal pairs tagged with depth onto worklist rest so keys precede values (O(1) stack).
% local
% -spec push_enc_pairs_rev(list({respval(), respval()}), integer(), list({respval(), integer()})) -> list({respval(), integer()}).
push_enc_pairs_rev(Rxs, Depth, Rest) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Rest;
        false ->
            Kv = al_car(Rxs),
            push_enc_pairs_rev(
                al_cdr(Rxs),
                Depth,
                [al_cons(al_car(Kv), Depth) | al_cons(al_cons(al_cdr(Kv), Depth), Rest)]
            )
    end.

%% Strictly self-tail-recursive explicit-worklist RESP3 encoder (O(1) stack under Wasm32 --wasm-no-tail-call).
% local
% -spec encode_stack_loop(list({respval(), integer()}), list(string())) -> result(list(string()), string()).
encode_stack_loop(Work, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> ok(Acc);
        false ->
            Item = al_car(Work),
            V = al_car(Item),
            Depth = al_cdr(Item),
            Tail = al_cdr(Work),
            case (Depth > 64) of
                true -> err("limit: RESP nesting depth exceeds 64");
                false ->
                    case V of
                        {respsimple, S} -> case al_truthy(line_safe_p(S)) of
                            true -> encode_stack_loop(Tail, ["\r\n" | [S | al_cons("+", Acc)]]);
                            false -> err("protocol: CR/LF in RESP simple string")
                        end;
                        {resperror, S_1} -> case al_truthy(line_safe_p(S_1)) of
                            true -> encode_stack_loop(Tail, ["\r\n" | [S_1 | al_cons("-", Acc)]]);
                            false -> err("protocol: CR/LF in RESP simple error")
                        end;
                        {respint, N} -> encode_stack_loop(Tail, ["\r\n" | [int_str(N) | al_cons(":", Acc)]]);
                        {respbulk, S_2} -> case push_blob("$", S_2, Acc) of
                            _ -> err(e);
                            _ -> encode_stack_loop(Tail, acc1);
                            _ -> nil
                        end;
                        {respnull} -> encode_stack_loop(Tail, al_cons("_\r\n", Acc));
                        {respbool, B} -> encode_stack_loop(
                            Tail,
                            al_cons(case al_truthy(B) of
                                true -> "#t\r\n";
                                false -> "#f\r\n"
                            end, Acc)
                        );
                        {respdouble, D} -> S_3 = al_str(D),
                        case parse_resp_double(S_3) of
                            _ -> err("protocol: RESP3 double has no valid wire form");
                            _ -> encode_stack_loop(Tail, ["\r\n" | [S_3 | al_cons(",", Acc)]]);
                            _ -> nil
                        end;
                        {respbignum, S_4} -> case (al_truthy(line_safe_p(S_4)) andalso al_truthy(valid_bignum_p(S_4))) of
                            true -> encode_stack_loop(Tail, ["\r\n" | [S_4 | al_cons("(", Acc)]]);
                            false -> err("protocol: invalid RESP3 bignum")
                        end;
                        {respbloberror, S_5} -> case push_blob("!", S_5, Acc) of
                            _ -> err(e);
                            _ -> encode_stack_loop(Tail, acc1);
                            _ -> nil
                        end;
                        {respverbatim, Enc, S_6} -> case (not (al_len(Enc) =:= 3)) of
                            true -> err("protocol: RESP3 verbatim encoding must be 3 bytes");
                            false ->
                                N_1 = al_wrap((4 + al_len(S_6))),
                                case (N_1 > 16777216) of
                                    true -> err("limit: RESP bulk payload exceeds 16 MiB");
                                    false ->
                                        encode_stack_loop(
                                            Tail,
                                            ["\r\n" | [S_6 | [":" | [Enc | ["\r\n" | [int_str(N_1) | al_cons("=", Acc)]]]]]]
                                        )
                                end
                        end;
                        {resparray, Items} -> Cnt = al_len(Items),
                        case (Cnt > 65536) of
                            true -> err("limit: RESP aggregate exceeds 65536 elements");
                            false ->
                                encode_stack_loop(
                                    push_enc_items_rev(lists:reverse(Items), al_wrap((Depth + 1)), Tail),
                                    ["\r\n" | [int_str(Cnt) | al_cons("*", Acc)]]
                                )
                        end;
                        {respmap, Entries} -> Cnt_1 = al_len(Entries),
                        case (Cnt_1 > 65536) of
                            true -> err("limit: RESP aggregate exceeds 65536 elements");
                            false ->
                                encode_stack_loop(
                                    push_enc_pairs_rev(lists:reverse(Entries), al_wrap((Depth + 1)), Tail),
                                    ["\r\n" | [int_str(Cnt_1) | al_cons("%", Acc)]]
                                )
                        end;
                        {respset, Items_1} -> Cnt_2 = al_len(Items_1),
                        case (Cnt_2 > 65536) of
                            true -> err("limit: RESP aggregate exceeds 65536 elements");
                            false ->
                                encode_stack_loop(
                                    push_enc_items_rev(lists:reverse(Items_1), al_wrap((Depth + 1)), Tail),
                                    ["\r\n" | [int_str(Cnt_2) | al_cons("~", Acc)]]
                                )
                        end;
                        {resppush, Items_2} -> Cnt_3 = al_len(Items_2),
                        case (Cnt_3 > 65536) of
                            true -> err("limit: RESP aggregate exceeds 65536 elements");
                            false ->
                                encode_stack_loop(
                                    push_enc_items_rev(lists:reverse(Items_2), al_wrap((Depth + 1)), Tail),
                                    ["\r\n" | [int_str(Cnt_3) | al_cons(">", Acc)]]
                                )
                        end;
                        _ -> nil
                    end
            end
    end.

%% Encode one RespVal at nesting depth onto reversed chunk list acc using O(1) call stack.
% local
% -spec encode_depth_acc(respval(), integer(), list(string())) -> result(list(string()), string()).
encode_depth_acc(V, Depth, Acc) ->
    encode_stack_loop([al_cons(V, Depth)], Acc).

%% Encode any RespVal into canonical RESP3 wire bytes in a single pass, or (Err msg) on error.
% -spec resp_encode(respval()) -> result(string(), string()).
resp_encode(V) ->
    case V of
        {respsimple, S} -> case al_truthy(line_safe_p(S)) of
            true -> ok(("+" ++ S ++ "\r\n"));
            false -> err("protocol: CR/LF in RESP simple string")
        end;
        {resperror, S_1} -> case al_truthy(line_safe_p(S_1)) of
            true -> ok(("-" ++ S_1 ++ "\r\n"));
            false -> err("protocol: CR/LF in RESP simple error")
        end;
        {respint, N} -> ok((":" ++ int_str(N) ++ "\r\n"));
        {respbulk, S_2} -> N_1 = al_len(S_2),
        case (N_1 > 16777216) of
            true -> err("limit: RESP bulk payload exceeds 16 MiB");
            false -> ok(("$" ++ int_str(N_1) ++ "\r\n" ++ S_2 ++ "\r\n"))
        end;
        {respnull} -> ok("_\r\n");
        {respbool, B} -> ok(
            case al_truthy(B) of
                true -> "#t\r\n";
                false -> "#f\r\n"
            end
        );
        _ -> case encode_depth_acc(V, 0, nil) of
            _ -> err(e);
            _ -> ok(bytes_concat(lists:reverse(chunks)));
            _ -> nil
        end
    end.

%% Push bulk string argument tokens onto reversed chunk list acc.
% local
% -spec push_cmd_args(list(string()), list(string())) -> list(string()).
push_cmd_args(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            A = al_car(Args),
            push_cmd_args(al_cdr(Args), ["\r\n" | [A | ["\r\n" | [int_str(al_len(A)) | al_cons("$", Acc)]]]])
    end.

%% Encode a Redis command (list of argument strings) as a RESP array of length-prefixed bulk strings,
%% which is binary-safe and therefore immune to CRLF frame injection. Fast-paths 1..4 arg commands.
% -spec resp_encode_cmd(list(string())) -> string().
resp_encode_cmd(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> "*0\r\n";
        false ->
            A0 = al_car(Args),
            R1 = al_cdr(Args),
            case (R1 =:= nil orelse R1 =:= []) of
                true -> ("*1\r\n$" ++ int_str(al_len(A0)) ++ "\r\n" ++ A0 ++ "\r\n");
                false ->
                    A1 = al_car(R1),
                    R2 = al_cdr(R1),
                    case (R2 =:= nil orelse R2 =:= []) of
                        true -> ("*2\r\n$" ++ int_str(al_len(A0)) ++ "\r\n" ++ A0 ++ "\r\n$" ++ int_str(al_len(A1)) ++ "\r\n" ++ A1 ++ "\r\n");
                        false ->
                            A2 = al_car(R2),
                            R3 = al_cdr(R2),
                            case (R3 =:= nil orelse R3 =:= []) of
                                true -> ("*3\r\n$" ++ int_str(al_len(A0)) ++ "\r\n" ++ A0 ++ "\r\n$" ++ int_str(al_len(A1)) ++ "\r\n" ++ A1 ++ "\r\n$" ++ int_str(al_len(A2)) ++ "\r\n" ++ A2 ++ "\r\n");
                                false ->
                                    A3 = al_car(R3),
                                    R4 = al_cdr(R3),
                                    case (R4 =:= nil orelse R4 =:= []) of
                                        true -> ("*4\r\n$" ++ int_str(al_len(A0)) ++ "\r\n" ++ A0 ++ "\r\n$" ++ int_str(al_len(A1)) ++ "\r\n" ++ A1 ++ "\r\n$" ++ int_str(al_len(A2)) ++ "\r\n" ++ A2 ++ "\r\n$" ++ int_str(al_len(A3)) ++ "\r\n" ++ A3 ++ "\r\n");
                                        false -> bytes_concat(lists:reverse(push_cmd_args(Args, ["\r\n" | [int_str(al_len(Args)) | ["*"]]])))
                                    end
                            end
                    end
            end
    end.

%% Find the next CRLF starting at pos within limit bytes, rejecting bare CR or LF inside the line.
%% Returns >= 0 on found, -1 if incomplete, -2 if line exceeds limit, -3 on bare CR or LF.
% local
% -spec find_crlf(string(), integer(), integer(), integer()) -> integer().
find_crlf(Buf, N, Pos, Limit) ->
    Cr = bytes_find_byte(Buf, Pos, 13),
    Lf = bytes_find_byte(Buf, Pos, 10),
    case ((Lf >= 0) andalso ((Cr < 0) orelse (Lf < Cr))) of
        true -> case (al_wrap((Lf - Pos)) > Limit) of
            true -> -2;
            false -> -3
        end;
        false -> case (Cr < 0) of
            true -> case (al_wrap((N - Pos)) > Limit) of
                true -> -2;
                false -> -1
            end;
            false -> case (al_wrap((Cr - Pos)) > Limit) of
                true -> -2;
                false -> case (al_wrap((Cr + 1)) >= N) of
                    true -> -1;
                    false -> case (al_at(Buf, al_wrap((Cr + 1))) =:= 10) of
                        true -> Cr;
                        false -> -3
                    end
                end
            end
        end
    end.

%% Strictly parse decimal digits in s[pos..end) by accumulating negative values so -2^60 fits exactly.
% local
% -spec parse_strict_int_loop(string(), integer(), integer(), boolean(), integer()) -> result(integer(), string()).
parse_strict_int_loop(S, Pos, End, Neg, Acc) ->
    case (Pos =:= End) of
        true ->
            ok(
                case al_truthy(Neg) of
                    true -> Acc;
                    false -> al_wrap((0 - Acc))
                end
            );
        false ->
            C = al_at(S, Pos),
            case ((C < 48) orelse (C > 57)) of
                true -> err("protocol: invalid integer digit in RESP frame");
                false ->
                    D = al_wrap((C - 48)),
                    MaxLast = case al_truthy(Neg) of
                        true -> 6;
                        false -> 5
                    end,
                    case ((Acc < -115292150460684697) orelse ((Acc =:= -115292150460684697) andalso (D > MaxLast))) of
                        true -> err("limit: RESP integer overflows 61-bit i64");
                        false -> parse_strict_int_loop(S, al_wrap((Pos + 1)), End, Neg, al_wrap((al_wrap((Acc * 10)) - D)))
                    end
            end
    end.

%% Strictly parse an exact signed 61-bit decimal integer from s[start..end) with zero slicing
%% (non-empty, optional leading '-' or '+').
% local
% -spec parse_strict_int_range(string(), integer(), integer()) -> result(integer(), string()).
parse_strict_int_range(S, Start, End) ->
    case (Start >= End) of
        true -> err("protocol: empty integer in RESP frame");
        false -> case (al_at(S, Start) =:= 45) of
            true -> case (al_wrap((Start + 1)) =:= End) of
                true -> err("protocol: lone minus sign in RESP integer");
                false -> parse_strict_int_loop(S, al_wrap((Start + 1)), End, true, 0)
            end;
            false -> case (al_at(S, Start) =:= 43) of
                true -> case (al_wrap((Start + 1)) =:= End) of
                    true -> err("protocol: lone plus sign in RESP integer");
                    false -> parse_strict_int_loop(S, al_wrap((Start + 1)), End, nil, 0)
                end;
                false -> parse_strict_int_loop(S, Start, End, nil, 0)
            end
        end
    end.

%% Parse a non-negative RESP length directly from s[start..end) with zero slicing, rejecting '+'
%% signs, '-0', and negative lengths other than literal "-1" when allow-neg1 is true.
% local
% -spec parse_resp_len_range(string(), integer(), integer(), boolean()) -> result(integer(), string()).
parse_resp_len_range(S, Start, End, AllowNeg1) ->
    case (Start >= End) of
        true -> err("protocol: empty length in RESP frame");
        false -> case (al_truthy(AllowNeg1) andalso
            (al_wrap((End - Start)) =:= 2) andalso
            (al_at(S, Start) =:= 45) andalso
            (al_at(S, al_wrap((Start + 1))) =:= 49)) of
            true -> ok(-1);
            false -> case (al_at(S, Start) =:= 45) of
                true -> err("protocol: invalid negative RESP length");
                false -> case (al_at(S, Start) =:= 43) of
                    true -> err("protocol: invalid signed RESP length");
                    false -> parse_strict_int_loop(S, Start, End, nil, 0)
                end
            end
        end
    end.

%% Verify that s is a syntactically valid decimal big number (optional '-' or '+', 1+ ASCII digits).
% local
% -spec valid_bignum_loop(string(), integer(), integer()) -> boolean().
valid_bignum_loop(S, Pos, N) ->
    case (Pos =:= N) of
        true -> true;
        false ->
            C = al_at(S, Pos),
            case ((C >= 48) andalso (C =< 57)) of
                true -> valid_bignum_loop(S, al_wrap((Pos + 1)), N);
                false -> nil
            end
    end.

%% Validate a RESP3 BigNumber payload string.
% local
% -spec valid_bignum_p(string()) -> boolean().
valid_bignum_p(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case ((al_at(S, 0) =:= 45) orelse (al_at(S, 0) =:= 43)) of
            true -> case (N > 1) of true -> valid_bignum_loop(S, 1, N); false -> nil end;
            false -> valid_bignum_loop(S, 0, N)
        end
    end.

%% Return the index of the first non-digit byte in s at or after pos (n when all digits).
% local
% -spec skip_digits(string(), integer(), integer()) -> integer().
skip_digits(S, Pos, N) ->
    case ((Pos < N) andalso (al_at(S, Pos) >= 48) andalso (al_at(S, Pos) =< 57)) of
        true -> skip_digits(S, al_wrap((Pos + 1)), N);
        false -> Pos
    end.

%% Validate the exponent tail `[eE][+-]?digit+` (or nothing) of a RESP3 double starting at pos.
% local
% -spec valid_double_exp(string(), integer(), integer()) -> boolean().
valid_double_exp(S, Pos, N) ->
    case (Pos =:= N) of
        true -> true;
        false -> case (not ((al_at(S, Pos) =:= 101) orelse (al_at(S, Pos) =:= 69))) of
            true -> nil;
            false -> P1 = al_wrap((Pos + 1)),
            P2 = case ((P1 < N) andalso ((al_at(S, P1) =:= 43) orelse (al_at(S, P1) =:= 45))) of
                true -> al_wrap((P1 + 1));
                false -> P1
            end,
            P3 = skip_digits(S, P2, N),
            ((P3 > P2) andalso (P3 =:= N))
        end
    end.

%% Validate a finite RESP3 double `[+-]?digit+(.digit+)?([eE][+-]?digit+)?` before calling f64.
% local
% -spec valid_double_p(string()) -> boolean().
valid_double_p(S) ->
    N = al_len(S),
    P0 = case ((N > 0) andalso ((al_at(S, 0) =:= 45) orelse (al_at(S, 0) =:= 43))) of
        true -> 1;
        false -> 0
    end,
    P1 = skip_digits(S, P0, N),
    case (P1 =:= P0) of
        true -> nil;
        false -> case ((P1 < N) andalso (al_at(S, P1) =:= 46)) of
            true -> P2 = skip_digits(S, al_wrap((P1 + 1)), N),
            case (P2 > al_wrap((P1 + 1))) of true -> valid_double_exp(S, P2, N); false -> nil end;
            false -> valid_double_exp(S, P1, N)
        end
    end.

%% Parse a RESP3 double payload (supporting inf, +inf, -inf, nan, and finite decimal/scientific forms).
% local
% -spec parse_resp_double(string()) -> result(float(), string()).
parse_resp_double(S) ->
    case ((S =:= "inf") orelse (S =:= "+inf")) of
        true -> ok(al_f64("inf"));
        false -> case (S =:= "-inf") of
            true -> ok(al_f64("-inf"));
            false -> case (S =:= "nan") of
                true -> ok(al_f64("nan"));
                false -> case al_truthy(valid_double_p(S)) of
                    true -> ok(al_f64(S));
                    false -> err("protocol: invalid RESP3 double literal")
                end
            end
        end
    end.

%% Decode a length-prefixed bulk payload starting after the header CRLF.
% local
% -spec decode_bulk_payload(string(), integer(), integer(), integer()) -> result({string(), integer()}, string()).
decode_bulk_payload(Buf, N, BodyStart, Blen) ->
    case (Blen > 16777216) of
        true -> err("limit: RESP bulk length exceeds 16 MiB");
        false -> case (Blen < 0) of
            true -> err("protocol: invalid negative RESP bulk length");
            false -> case (al_wrap((al_wrap((BodyStart + Blen)) + 2)) > N) of
                true -> err("incomplete: bulk payload truncated");
                false -> End = al_wrap((BodyStart + Blen)),
                case ((al_at(Buf, End) =:= 13) andalso (al_at(Buf, al_wrap((End + 1))) =:= 10)) of
                    true -> ok(al_cons(al_sub(Buf, BodyStart, End), al_wrap((End + 2))));
                    false -> err("protocol: missing CRLF after RESP bulk payload")
                end
            end
        end
    end.

%% Unwrap Result bindings sequentially, short-circuiting immediately on Err.
% @macro
let_ok(Bnds, Body) ->
    Go = fun(Self, Bs) -> case (Bs =:= nil orelse Bs =:= []) of
            true ->
                case al_null(al_cdr(Body)) of
                    true -> al_car(Body);
                    false -> al_cons(progn, Body)
                end;
            false ->
                V = al_car(al_car(Bs)),
                Expr = al_car(al_cdr(al_car(Bs))),
                [match, Expr, [[err, '__e'], [err, '__e']], [[ok, V], Self(Self, al_cdr(Bs))]]
        end end,
    Go(Go, Bnds).

%% Find the header CRLF at lstart, binding cr-var on success or returning the standard RESP header Err.
% @macro
with_crlf(CrVar, Buf, N, Lstart, Body) ->
    [
        'let',
        [[CrVar, ['find-crlf', Buf, N, Lstart, 65536]]],
        [
            'cond',
            [['fx=', CrVar, -1], [err, "incomplete: header line awaiting CRLF"]],
            [['fx=', CrVar, -2], [err, "limit: RESP header line exceeds 64 KiB"]],
            [['fx=', CrVar, -3], [err, "protocol: bare CR or LF in RESP header line"]],
            [true, Body]
        ]
    ].

%% Emit an inline bounds + CRLF check for a fast-path RESP bulk string slice.
% @macro
decode_bulk_slice(Buf, N, Bstart, Blen) ->
    [
        'let*',
        [['__bl', Blen], ['__bs', Bstart], ['__end', ['fx+', '__bs', '__bl']]],
        [
            'cond',
            [['fx>', ['fx+', '__end', 2], N], [err, "incomplete: bulk payload truncated"]],
            [
                ['and', ['fx=', [byte, Buf, '__end'], 13], ['fx=', [byte, Buf, ['fx+', '__end', 1]], 10]],
                [ok, [cons, [respbulk, [sub, Buf, '__bs', '__end']], ['fx+', '__end', 2]]]
            ],
            [true, [err, "protocol: missing CRLF after RESP bulk payload"]]
        ]
    ].

%% Wrap a completed sequence of RESP items according to DecSeq kind (0=Array, 1=Set, 2=Push).
% local
% -spec wrap_seq_val(integer(), list(respval())) -> respval().
wrap_seq_val(Kind, Items) ->
    case (Kind =:= 0) of
        true -> {resparray, Items};
        false -> case (Kind =:= 1) of
            true -> {respset, Items};
            false -> {resppush, Items}
        end
    end.

%% Unwind completed aggregate frames after decoding one RespVal; returns (values done? top-val frames depth).
% local
% -spec deliver_resp_frames(respval(), list(respdecframe()), integer()) -> {boolean(), respval(), list(respdecframe()), integer()}.
deliver_resp_frames(Val, Frames, Depth) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true -> {values, true, Val, nil, Depth};
        false ->
            Top = al_car(Frames),
            Rest = al_cdr(Frames),
            case Top of
                {decseq, Kind, Rem, Items} -> Items1 = al_cons(Val, Items),
                Rem1 = al_wrap((Rem - 1)),
                case (Rem1 =:= 0) of
                    true -> deliver_resp_frames(wrap_seq_val(Kind, lists:reverse(Items1)), Rest, al_wrap((Depth - 1)));
                    false -> {values, nil, Val, al_cons({decseq, Kind, Rem1, Items1}, Rest), Depth}
                end;
                {decmap, Rem_1, Key, Entries} -> case (Key =:= nil orelse Key =:= []) of
                    true -> {values, nil, Val, al_cons({decmap, Rem_1, Val, Entries}, Rest), Depth};
                    false ->
                        Entries1 = al_cons(al_cons(Key, Val), Entries),
                        Rem1_1 = al_wrap((Rem_1 - 1)),
                        case (Rem1_1 =:= 0) of
                            true -> deliver_resp_frames({respmap, lists:reverse(Entries1)}, Rest, al_wrap((Depth - 1)));
                            false -> {values, nil, Val, al_cons({decmap, Rem1_1, nil, Entries1}, Rest), Depth}
                        end
                end;
                {decattr, RemVals} -> case (RemVals =:= 0) of
                    true -> deliver_resp_frames(Val, Rest, al_wrap((Depth - 1)));
                    false -> {values, nil, Val, al_cons({decattr, al_wrap((RemVals - 1))}, Rest), Depth}
                end;
                _ -> nil
            end
    end.

%% General bulk string decoder fallback after prefix '$' when length is not 1-2 ASCII digits.
% local
% -spec decode_bulk_slow(string(), integer(), integer()) -> result({respval(), integer()}, string()).
decode_bulk_slow(Buf, N, Lstart) ->
    with_crlf(
        cr,
        Buf,
        N,
        Lstart,
        let_ok(
            (blen(parse_resp_len_range(Buf, Lstart, cr, true)))(),
            [case (blen =:= -1) of
                true -> ok(al_cons({respnull}, al_wrap((cr + 2))));
                false ->
                    let_ok(
                        (p(decode_bulk_payload(Buf, N, al_wrap((cr + 2)), blen)))(),
                        [ok(al_cons({respbulk, al_car(p)}, al_cdr(p)))]
                    )
            end]
        )
    ).

%% Fast-path bulk string decode after prefix '$': handles 1-digit and 2-digit lengths without
%% calling find-crlf or allocating intermediate Result/pair wrappers.
% local
% -spec decode_bulk_fast(string(), integer(), integer()) -> result({respval(), integer()}, string()).
decode_bulk_fast(Buf, N, Lstart) ->
    B0 = case (Lstart < N) of
        true -> al_at(Buf, Lstart);
        false -> -1
    end,
    case ((B0 >= 48) andalso (B0 =< 57) andalso (al_wrap((Lstart + 2)) < N)) of
        true ->
            B1 = al_at(Buf, al_wrap((Lstart + 1))),
            case ((B1 =:= 13) andalso (al_at(Buf, al_wrap((Lstart + 2))) =:= 10)) of
                true -> decode_bulk_slice(Buf, N, al_wrap((Lstart + 3)), al_wrap((B0 - 48)));
                false -> case ((B1 >= 48) andalso
                    (B1 =< 57) andalso
                    (al_wrap((Lstart + 3)) < N) andalso
                    (al_at(Buf, al_wrap((Lstart + 2))) =:= 13) andalso
                    (al_at(Buf, al_wrap((Lstart + 3))) =:= 10)) of
                    true -> decode_bulk_slice(
                        Buf,
                        N,
                        al_wrap((Lstart + 4)),
                        al_wrap((al_wrap((al_wrap((B0 - 48)) * 10)) + al_wrap((B1 - 48))))
                    );
                    false -> decode_bulk_slow(Buf, N, Lstart)
                end
            end;
        false -> decode_bulk_slow(Buf, N, Lstart)
    end.

%% Decode one leaf (non-aggregate) RESP3/RESP2 frame whose header line spans buf[lstart..cr).
% local
% -spec decode_leaf_frame(integer(), string(), integer(), integer(), integer(), integer()) -> result({respval(), integer()}, string()).
decode_leaf_frame(Prefix, Buf, N, Lstart, Cr, Next) ->
    case (Prefix =:= 43) of
        true -> ok(al_cons({respsimple, al_sub(Buf, Lstart, Cr)}, Next));
        false -> case (Prefix =:= 58) of
            true -> let_ok((v(parse_strict_int_range(Buf, Lstart, Cr)))(), [ok(al_cons({respint, v}, Next))]);
            false -> case (Prefix =:= 45) of
                true -> ok(al_cons({resperror, al_sub(Buf, Lstart, Cr)}, Next));
                false -> case (Prefix =:= 95) of
                    true -> case (Cr =:= Lstart) of
                        true -> ok(al_cons({respnull}, Next));
                        false -> err("protocol: non-empty RESP3 null frame")
                    end;
                    false -> case (Prefix =:= 35) of
                        true -> case (al_wrap((Cr - Lstart)) =:= 1) of
                            true ->
                                Bc = al_at(Buf, Lstart),
                                case (Bc =:= 116) of
                                    true -> ok(al_cons({respbool, true}, Next));
                                    false -> case (Bc =:= 102) of
                                        true -> ok(al_cons({respbool, nil}, Next));
                                        false -> err("protocol: invalid RESP3 boolean (expected t or f)")
                                    end
                                end;
                            false -> err("protocol: invalid RESP3 boolean (expected t or f)")
                        end;
                        false -> case (Prefix =:= 44) of
                            true -> let_ok((d(parse_resp_double(al_sub(Buf, Lstart, Cr))))(), [ok(al_cons({respdouble, d}, Next))]);
                            false -> case (Prefix =:= 40) of
                                true -> Line = al_sub(Buf, Lstart, Cr),
                                case al_truthy(valid_bignum_p(Line)) of
                                    true -> ok(al_cons({respbignum, Line}, Next));
                                    false -> err("protocol: invalid RESP3 bignum")
                                end;
                                false -> case (Prefix =:= 33) of
                                    true -> let_ok(
                                        (blen(parse_resp_len_range(Buf, Lstart, Cr, nil)))(p(decode_bulk_payload(Buf, N, Next, blen))),
                                        [ok(al_cons({respbloberror, al_car(p)}, al_cdr(p)))]
                                    );
                                    false -> case (Prefix =:= 61) of
                                        true -> let_ok(
                                            (blen(parse_resp_len_range(Buf, Lstart, Cr, nil)))(),
                                            [case (blen < 4) of
                                                true -> err("protocol: RESP3 verbatim length < 4");
                                                false ->
                                                    let_ok(
                                                        (p(decode_bulk_payload(Buf, N, Next, blen)))(),
                                                        [begin
                                                            Body = al_car(p),
                                                            case (not (al_at(Body, 3) =:= 58)) of
                                                                true -> err("protocol: RESP3 verbatim missing ':' separator");
                                                                false -> ok(al_cons({respverbatim, al_sub(Body, 0, 3), al_sub(Body, 4, al_len(Body))}, al_cdr(p)))
                                                            end
                                                        end]
                                                    )
                                            end]
                                        );
                                        false -> err("protocol: unknown RESP prefix byte")
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Strictly self-tail-recursive explicit-stack RESP3/RESP2 decoder (O(1) stack on Wasm32 --wasm-no-tail-call).
% local
% -spec decode_resp_loop(string(), integer(), integer(), integer(), list(respdecframe())) -> result({respval(), integer()}, string()).
decode_resp_loop(Buf, N, Pos, Depth, Frames) ->
    case (Depth > 64) of
        true -> err("limit: RESP nesting depth exceeds 64");
        false -> case (Pos >= N) of
            true -> err("incomplete: empty buffer");
            false -> Prefix = al_at(Buf, Pos),
            Lstart = al_wrap((Pos + 1)),
            case (Prefix =:= 36) of
                true ->
                    let_ok(
                        (p(decode_bulk_fast(Buf, N, Lstart)))(),
                        [begin
                            {values, Done, V, Fs, D1} = deliver_resp_frames(al_car(p), Frames, Depth),
                            case al_truthy(Done) of
                                true -> ok(al_cons(V, al_cdr(p)));
                                false -> decode_resp_loop(Buf, N, al_cdr(p), D1, Fs)
                            end
                        end]
                    );
                false ->
                    with_crlf(
                        cr,
                        Buf,
                        N,
                        Lstart,
                        begin
                            Next = al_wrap((cr + 2)),
                            case ((Prefix =:= 42) orelse (Prefix =:= 126) orelse (Prefix =:= 62)) of
                                true -> let_ok(
                                    (cnt(parse_resp_len_range(Buf, Lstart, cr, (Prefix =:= 42))))(),
                                    [case ((Prefix =:= 42) andalso (cnt =:= -1)) of
                                        true -> {values, Done_1, V_1, Fs_1, D1_1} = deliver_resp_frames({respnull}, Frames, Depth),
                                        case al_truthy(Done_1) of
                                            true -> ok(al_cons(V_1, Next));
                                            false -> decode_resp_loop(Buf, N, Next, D1_1, Fs_1)
                                        end;
                                        false -> case ((cnt < 0) orelse (cnt > 65536)) of
                                            true -> err(
                                                case (Prefix =:= 42) of
                                                    true -> "limit: RESP array length out of bounds";
                                                    false -> case (Prefix =:= 126) of
                                                        true -> "limit: RESP3 set length out of bounds";
                                                        false -> "limit: RESP3 push length out of bounds"
                                                    end
                                                end
                                            );
                                            false -> case (cnt =:= 0) of
                                                true -> EmptyV = case (Prefix =:= 42) of
                                                    true -> {resparray, nil};
                                                    false -> case (Prefix =:= 126) of
                                                        true -> {respset, nil};
                                                        false -> {resppush, nil}
                                                    end
                                                end,
                                                {values, Done_2, V_2, Fs_2, D1_2} = deliver_resp_frames(EmptyV, Frames, Depth),
                                                case al_truthy(Done_2) of
                                                    true -> ok(al_cons(V_2, Next));
                                                    false -> decode_resp_loop(Buf, N, Next, D1_2, Fs_2)
                                                end;
                                                false -> Kind = case (Prefix =:= 42) of
                                                    true -> 0;
                                                    false -> case (Prefix =:= 126) of
                                                        true -> 1;
                                                        false -> 2
                                                    end
                                                end,
                                                decode_resp_loop(Buf, N, Next, al_wrap((Depth + 1)), al_cons({decseq, Kind, cnt, nil}, Frames))
                                            end
                                        end
                                    end]
                                );
                                false -> case (Prefix =:= 37) of
                                    true -> let_ok(
                                        (cnt(parse_resp_len_range(Buf, Lstart, cr, nil)))(),
                                        [case ((cnt < 0) orelse (cnt > 65536)) of
                                            true -> err("limit: RESP3 map length out of bounds");
                                            false -> case (cnt =:= 0) of
                                                true -> {values, Done_3, V_3, Fs_3, D1_3} = deliver_resp_frames({respmap, nil}, Frames, Depth),
                                                case al_truthy(Done_3) of
                                                    true -> ok(al_cons(V_3, Next));
                                                    false -> decode_resp_loop(Buf, N, Next, D1_3, Fs_3)
                                                end;
                                                false -> decode_resp_loop(Buf, N, Next, al_wrap((Depth + 1)), al_cons({decmap, cnt, nil, nil}, Frames))
                                            end
                                        end]
                                    );
                                    false -> case (Prefix =:= 124) of
                                        true -> let_ok(
                                            (cnt(parse_resp_len_range(Buf, Lstart, cr, nil)))(),
                                            [case ((cnt < 0) orelse (cnt > 65536)) of
                                                true -> err("limit: RESP3 attribute length out of bounds");
                                                false ->
                                                    decode_resp_loop(
                                                        Buf,
                                                        N,
                                                        Next,
                                                        al_wrap((Depth + 1)),
                                                        al_cons({decattr, al_wrap((cnt bsl 1))}, Frames)
                                                    )
                                            end]
                                        );
                                        false -> let_ok(
                                            (p(decode_leaf_frame(Prefix, Buf, N, Lstart, cr, Next)))(),
                                            [begin
                                                {values, Done_4, V_4, Fs_4, D1_4} = deliver_resp_frames(al_car(p), Frames, Depth),
                                                case al_truthy(Done_4) of
                                                    true -> ok(al_cons(V_4, al_cdr(p)));
                                                    false -> decode_resp_loop(Buf, N, al_cdr(p), D1_4, Fs_4)
                                                end
                                            end]
                                        )
                                    end
                                end
                            end
                        end
                    )
            end
        end
    end.

%% Decode one RESP3/RESP2 frame at pos with explicit nesting depth guard in O(1) call stack.
% local
% -spec decode_resp_depth(string(), integer(), integer(), integer()) -> result({respval(), integer()}, string()).
decode_resp_depth(Buf, N, Pos, Depth) ->
    decode_resp_loop(Buf, N, Pos, Depth, nil).

%% Decode one RESP3/RESP2 frame starting at pos, returning (Ok (cons RespVal next-pos)).
% -spec resp_decode_at(string(), integer()) -> result({respval(), integer()}, string()).
resp_decode_at(Buf, Pos) ->
    case (Pos < 0) of
        true -> err("protocol: negative decode offset");
        false -> decode_resp_depth(Buf, al_len(Buf), Pos, 0)
    end.

%% Decode a single RESP3/RESP2 frame from buf starting at offset 0.
% -spec resp_decode(string()) -> result(respval(), string()).
resp_decode(Buf) ->
    let_ok((p(resp_decode_at(Buf, 0)))(), [ok(al_car(p))]).

%% Return t iff err starts with "incomplete:" (meaning more TCP bytes are required).
% local
% -spec err_incomplete_p(string()) -> boolean().
err_incomplete_p(Err) ->
    string_eq_at(Err, 0, "incomplete:").

%% Monotonic deadline in nanoseconds timeout-ms from now.
% local
% !caps: !io
% -spec deadline_after(integer()) -> integer().
deadline_after(TimeoutMs) ->
    al_wrap((sys_time_ns() + al_wrap((TimeoutMs * 1000000)))).

%% Milliseconds left before deadline (rounded up), or 0 once it has passed.
% local
% !caps: !io
% -spec remaining_ms(integer()) -> integer().
remaining_ms(Deadline) ->
    Left = al_wrap((Deadline - sys_time_ns())),
    case (Left =< 0) of
        true -> 0;
        false -> al_wrap((al_wrap(al_div(Left, 1000000)) + 1))
    end.

%% Write all bytes of data to fd before deadline, returning t on full write.
% local
% !caps: !io
% -spec tcp_write_all(integer(), string(), integer()) -> boolean().
tcp_write_all(Fd, Data, Deadline) ->
    Tmo = remaining_ms(Deadline),
    case (Tmo =< 0) of
        true -> nil;
        false ->
            W = acr_net:acr_tcp_write_opt(Fd, Data, Tmo),
            ((not (W =:= nil orelse W =:= [])) andalso (W =:= al_len(Data)))
    end.

%% Join a newest-first chunk list into one buffer with a single copy.
% local
% -spec join_chunks(list(string())) -> string().
join_chunks(Chunks) ->
    case al_null(al_cdr(Chunks)) of
        true -> al_car(Chunks);
        false -> bytes_concat(lists:reverse(Chunks))
    end.

make_respscan(Status, Rem, Skip, LineChunks, LineLen, PrevCr) -> #respscan{status = Status, rem_ = Rem, skip = Skip, line_chunks = LineChunks, line_len = LineLen, prev_cr = PrevCr}.
respscan_p(X) -> is_record(X, respscan).
respscan_status(#respscan{status = Val}) -> Val.
respscan_with_status(Rec, Val) -> Rec#respscan{status = Val}.
respscan_rem(#respscan{rem_ = Val}) -> Val.
respscan_with_rem(Rec, Val) -> Rec#respscan{rem_ = Val}.
respscan_skip(#respscan{skip = Val}) -> Val.
respscan_with_skip(Rec, Val) -> Rec#respscan{skip = Val}.
respscan_line_chunks(#respscan{line_chunks = Val}) -> Val.
respscan_with_line_chunks(Rec, Val) -> Rec#respscan{line_chunks = Val}.
respscan_line_len(#respscan{line_len = Val}) -> Val.
respscan_with_line_len(Rec, Val) -> Rec#respscan{line_len = Val}.
respscan_prev_cr(#respscan{prev_cr = Val}) -> Val.
respscan_with_prev_cr(Rec, Val) -> Rec#respscan{prev_cr = Val}.

%% Construct a terminal RespScan signaling resp-fill to join once and run resp-decode-at.
% local
% -spec resp_scan_done() -> respscan().
resp_scan_done() ->
    make_respscan(1, 0, 0, nil, 0, nil).

%% Advance RespScan over one complete CRLF-terminated header line s[lo..hi).
% local
% -spec resp_scan_line_range(string(), integer(), integer(), integer()) -> respscan().
resp_scan_line_range(S, Lo, Hi, Rem) ->
    case (Lo >= Hi) of
        true -> resp_scan_done();
        false ->
            Prefix = al_at(S, Lo),
            Lstart = al_wrap((Lo + 1)),
            case ((Prefix =:= 36) orelse (Prefix =:= 33) orelse (Prefix =:= 61)) of
                true -> case parse_resp_len_range(S, Lstart, Hi, (Prefix =:= 36)) of
                    _ -> resp_scan_done();
                    _ -> case ((Prefix =:= 36) andalso (blen =:= -1)) of
                        true -> Rem1 = al_wrap((Rem - 1)),
                        case (Rem1 =< 0) of
                            true -> resp_scan_done();
                            false -> make_respscan(0, Rem1, 0, nil, 0, nil)
                        end;
                        false -> case ((blen < 0) orelse (blen > 16777216)) of
                            true -> resp_scan_done();
                            false -> make_respscan(0, Rem, al_wrap((blen + 2)), nil, 0, nil)
                        end
                    end;
                    _ -> nil
                end;
                false -> case ((Prefix =:= 42) orelse (Prefix =:= 126) orelse (Prefix =:= 62)) of
                    true -> case parse_resp_len_range(S, Lstart, Hi, (Prefix =:= 42)) of
                        _ -> resp_scan_done();
                        _ -> case ((Prefix =:= 42) andalso (cnt =:= -1)) of
                            true -> Rem1_1 = al_wrap((Rem - 1)),
                            case (Rem1_1 =< 0) of
                                true -> resp_scan_done();
                                false -> make_respscan(0, Rem1_1, 0, nil, 0, nil)
                            end;
                            false -> case ((cnt < 0) orelse (cnt > 65536)) of
                                true -> resp_scan_done();
                                false -> Rem1_2 = al_wrap((al_wrap((Rem - 1)) + cnt)),
                                case ((Rem1_2 =< 0) orelse (Rem1_2 > 16842768)) of
                                    true -> resp_scan_done();
                                    false -> make_respscan(0, Rem1_2, 0, nil, 0, nil)
                                end
                            end
                        end;
                        _ -> nil
                    end;
                    false -> case ((Prefix =:= 37) orelse (Prefix =:= 124)) of
                        true -> case parse_resp_len_range(S, Lstart, Hi, nil) of
                            _ -> resp_scan_done();
                            _ -> case ((cnt < 0) orelse (cnt > 65536)) of
                                true -> resp_scan_done();
                                false ->
                                    Rem1_3 = al_wrap((case (Prefix =:= 37) of
    true -> al_wrap((Rem - 1));
    false -> Rem
end + al_wrap((cnt bsl 1)))),
                                    case ((Rem1_3 =< 0) orelse (Rem1_3 > 16842768)) of
                                        true -> resp_scan_done();
                                        false -> make_respscan(0, Rem1_3, 0, nil, 0, nil)
                                    end
                            end;
                            _ -> nil
                        end;
                        false -> case ((Prefix =:= 43) orelse
                            (Prefix =:= 45) orelse
                            (Prefix =:= 58) orelse
                            (Prefix =:= 95) orelse
                            (Prefix =:= 35) orelse
                            (Prefix =:= 44) orelse
                            (Prefix =:= 40)) of
                            true -> Rem1_4 = al_wrap((Rem - 1)),
                            case (Rem1_4 =< 0) of
                                true -> resp_scan_done();
                                false -> make_respscan(0, Rem1_4, 0, nil, 0, nil)
                            end;
                            false -> resp_scan_done()
                        end
                    end
                end
            end
    end.

%% Incrementally scan newly arrived chunk[pos..n) in O(|chunk|), skipping bulk payloads in O(1).
% local
% -spec resp_scan_chunk(respscan(), string(), integer(), integer()) -> respscan().
resp_scan_chunk(Sc, Chunk, Pos, N) ->
    case ((not (respscan_status(Sc) =:= 0)) orelse (Pos >= N)) of
        true -> Sc;
        false -> case (respscan_skip(Sc) > 0) of
            true -> Avail = al_wrap((N - Pos)),
            Sk = respscan_skip(Sc),
            case (Avail < Sk) of
                true -> respscan_with_skip(Sc, al_wrap((Sk - Avail)));
                false ->
                    Rem1 = al_wrap((respscan_rem(Sc) - 1)),
                    case (Rem1 =< 0) of
                        true -> resp_scan_done();
                        false -> resp_scan_chunk(make_respscan(0, Rem1, 0, nil, 0, nil), Chunk, al_wrap((Pos + Sk)), N)
                    end
            end;
            false -> case (al_truthy(respscan_prev_cr(Sc)) andalso (al_at(Chunk, Pos) =:= 10)) of
                true -> Raw = join_chunks(respscan_line_chunks(Sc)),
                Rlen = al_len(Raw),
                Sc1 = resp_scan_line_range(
                    Raw,
                    0,
                    case (Rlen > 0) of
                        true -> al_wrap((Rlen - 1));
                        false -> 0
                    end,
                    respscan_rem(Sc)
                ),
                resp_scan_chunk(Sc1, Chunk, al_wrap((Pos + 1)), N);
                false -> Lf = bytes_find_byte(Chunk, Pos, 10),
                Lcs = respscan_line_chunks(Sc),
                Llen = respscan_line_len(Sc),
                case (Lf < 0) of
                    true -> Nl = al_wrap((Llen + al_wrap((N - Pos)))),
                    case (Nl > 65538) of
                        true -> resp_scan_done();
                        false ->
                            Seg = case (Pos =:= 0) of
                                true -> Chunk;
                                false -> al_sub(Chunk, Pos, N)
                            end,
                            make_respscan(
                                0,
                                respscan_rem(Sc),
                                0,
                                al_cons(Seg, Lcs),
                                Nl,
                                (al_at(Chunk, al_wrap((N - 1))) =:= 13)
                            )
                    end;
                    false -> case ((Lf > Pos) andalso (al_at(Chunk, al_wrap((Lf - 1))) =:= 13)) of
                        true -> Sc1_1 = case (Lcs =:= nil orelse Lcs =:= []) of
                            true -> resp_scan_line_range(Chunk, Pos, al_wrap((Lf - 1)), respscan_rem(Sc));
                            false ->
                                Line = join_chunks(al_cons(al_sub(Chunk, Pos, al_wrap((Lf - 1))), Lcs)),
                                resp_scan_line_range(Line, 0, al_len(Line), respscan_rem(Sc))
                        end,
                        resp_scan_chunk(Sc1_1, Chunk, al_wrap((Lf + 1)), N);
                        false -> Nl_1 = al_wrap((Llen + al_wrap((al_wrap((Lf + 1)) - Pos)))),
                        case (Nl_1 > 65538) of
                            true -> resp_scan_done();
                            false ->
                                resp_scan_chunk(
                                    make_respscan(
                                        0,
                                        respscan_rem(Sc),
                                        0,
                                        al_cons(al_sub(Chunk, Pos, al_wrap((Lf + 1))), Lcs),
                                        Nl_1,
                                        nil
                                    ),
                                    Chunk,
                                    al_wrap((Lf + 1)),
                                    N
                                )
                        end
                    end
                end
            end
        end
    end.

%% Read one socket chunk into chunks before deadline, advancing RespScan and continuing resp-fill.
% local
% !caps: !io
% -spec resp_fill_read(integer(), list(string()), integer(), respscan(), integer(), boolean()) -> result({respval(), {string(), integer()}}, string()).
resp_fill_read(Fd, Chunks, Total, Sc, Deadline, Blocking) ->
    Tmo = case al_truthy(Blocking) of
        true -> remaining_ms(Deadline);
        false -> 0
    end,
    RemCap = al_wrap((16842768 - Total)),
    Sk = respscan_skip(Sc),
    RemExact = case ((Sk > 0) andalso (respscan_rem(Sc) =:= 1)) of
        true -> Sk;
        false -> RemCap
    end,
    Want0 = case (RemExact < RemCap) of
        true -> RemExact;
        false -> RemCap
    end,
    Want = case (Want0 > 65536) of
        true -> 65536;
        false -> case (Want0 < 1) of
            true -> 1;
            false -> Want0
        end
    end,
    case (al_truthy(Blocking) andalso (Tmo =< 0)) of
        true -> err("io: Redis request deadline exceeded");
        false ->
            Chunk = acr_net:acr_tcp_read_opt(Fd, Want, Tmo),
            case (Chunk =:= nil orelse Chunk =:= []) of
                true -> case al_truthy(Blocking) of
                    true -> err("io: TCP read timeout or error");
                    false -> resp_fill_read(Fd, Chunks, Total, Sc, Deadline, true)
                end;
                false -> case (al_len(Chunk) =:= 0) of
                    true -> Joined = join_chunks(Chunks),
                    case resp_decode_at(Joined, 0) of
                        _ -> ok([al_car(p) | al_cons(Joined, al_cdr(p))]);
                        _ -> case al_truthy(err_incomplete_p(e)) of
                            true -> err("io: unexpected EOF from Redis server");
                            false -> err(e)
                        end;
                        _ -> nil
                    end;
                    false -> Cn = al_len(Chunk),
                    Sc1 = resp_scan_chunk(Sc, Chunk, 0, Cn),
                    resp_fill(Fd, al_cons(Chunk, Chunks), al_wrap((Total + Cn)), Sc1, Deadline, nil)
                end
            end
    end.

%% Self-tail-recursive RESP read/decode loop: accumulates trickled chunks without intermediate copies
%% or re-parses, joining and invoking resp-decode-at once when RespScan marks the frame complete (O(N)).
%% On an incomplete decode after a scanner stop, forces a blocking socket read via resp-fill-read so
%% the loop can never spin without I/O progress or bypass deadline.
% local
% !caps: !io
% -spec resp_fill(integer(), list(string()), integer(), respscan(), integer(), boolean()) -> result({respval(), {string(), integer()}}, string()).
resp_fill(Fd, Chunks, Total, Sc, Deadline, Blocking) ->
    case ((not (respscan_status(Sc) =:= 0)) orelse (Total >= 16842768)) of
        true ->
            Joined = join_chunks(Chunks),
            case resp_decode_at(Joined, 0) of
                _ -> ok([al_car(p) | al_cons(Joined, al_cdr(p))]);
                _ -> case al_truthy(err_incomplete_p(e)) of
                    true ->
                        case (Total >= 16842768) of
                            true -> err("limit: RESP frame buffer exceeded 16 MiB");
                            false ->
                                Sc2 = resp_scan_chunk(make_respscan(0, 1, 0, nil, 0, nil), Joined, 0, Total),
                                resp_fill_read(Fd, [Joined], Total, Sc2, Deadline, true)
                        end;
                    false -> err(e)
                end;
                _ -> nil
            end;
        false -> resp_fill_read(Fd, Chunks, Total, Sc, Deadline, Blocking)
    end.

%% Read one complete RESP frame at cursor cur (buffer . offset). Frames already buffered decode in
%% place without copying; otherwise the unread tail is compacted once and more bytes are read.
% local
% !caps: !io
% -spec read_one_resp(integer(), {string(), integer()}, integer()) -> result({respval(), {string(), integer()}}, string()).
read_one_resp(Fd, Cur, Deadline) ->
    Buf = al_car(Cur),
    Pos = al_cdr(Cur),
    case resp_decode_at(Buf, Pos) of
        _ -> ok([al_car(p) | al_cons(Buf, al_cdr(p))]);
        _ -> case al_truthy(err_incomplete_p(e)) of
            true ->
                Rest = case (Pos =:= 0) of
                    true -> Buf;
                    false -> al_sub(Buf, Pos, al_len(Buf))
                end,
                Rlen = al_len(Rest),
                Sc0 = resp_scan_chunk(make_respscan(0, 1, 0, nil, 0, nil), Rest, 0, Rlen),
                resp_fill(
                    Fd,
                    case (Rlen =:= 0) of
                        true -> nil;
                        false -> [Rest]
                    end,
                    Rlen,
                    Sc0,
                    Deadline,
                    true
                );
            false -> err(e)
        end;
        _ -> nil
    end.

%% Read the reply to one command, skipping (at most RESP-MAX-PUSH-SKIP) out-of-band RESP3 Push frames
%% so unsolicited pushes never shift command/reply correlation.
% local
% !caps: !io
% -spec read_reply(integer(), {string(), integer()}, integer(), integer()) -> result({respval(), {string(), integer()}}, string()).
read_reply(Fd, Cur, Deadline, Skipped) ->
    case read_one_resp(Fd, Cur, Deadline) of
        _ -> err(e);
        _ -> case al_car(p) of
            {resppush, _} -> case (Skipped >= 4096) of
                true -> err("limit: too many out-of-band RESP3 push frames");
                false -> read_reply(Fd, al_cdr(p), Deadline, al_wrap((Skipped + 1)))
            end;
            _ -> ok(p)
        end;
        _ -> nil
    end.

%% Read rem consecutive command replies for a pipelined batch, returning the replies and the cursor.
% local
% !caps: !io
% -spec read_n_resps(integer(), {string(), integer()}, integer(), integer(), list(respval())) -> result({list(respval()), {string(), integer()}}, string()).
read_n_resps(Fd, Cur, Deadline, Rem, Acc) ->
    case (Rem =:= 0) of
        true -> ok(al_cons(lists:reverse(Acc), Cur));
        false ->
            case read_reply(Fd, Cur, Deadline, 0) of
                _ -> err(e);
                _ -> read_n_resps(Fd, al_cdr(p), Deadline, al_wrap((Rem - 1)), al_cons(al_car(p), Acc));
                _ -> nil
            end
    end.

%% Compact a cursor to its unread tail, copying at most once per request.
% local
% -spec cur_rest({string(), integer()}) -> string().
cur_rest(Cur) ->
    Buf = al_car(Cur),
    Pos = al_cdr(Cur),
    case (Pos =:= 0) of
        true -> Buf;
        false -> case (Pos >= al_len(Buf)) of
            true -> "";
            false -> al_sub(Buf, Pos, al_len(Buf))
        end
    end.

%% Reject an empty Redis command locally (Redis does not reply to *0, which would otherwise stall
%% until timeout), without capping argument count or argument size below what Redis accepts.
% local
% -spec validate_cmd_args(list(string())) -> string() | nil.
validate_cmd_args(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> "protocol: empty Redis command";
        false -> nil
    end.

%% Reject any empty command inside a pipelined batch so reply framing stays aligned with cmds.
% local
% -spec validate_pipeline_cmds(list(list(string()))) -> string() | nil.
validate_pipeline_cmds(Cmds) ->
    case (Cmds =:= nil orelse Cmds =:= []) of
        true -> nil;
        false -> case al_null(al_car(Cmds)) of
            true -> "protocol: empty Redis command";
            false -> validate_pipeline_cmds(al_cdr(Cmds))
        end
    end.

%% Encode a list of Redis commands into one contiguous pipelined byte buffer in a single pass.
% local
% -spec encode_pipeline(list(list(string())), list(string())) -> string().
encode_pipeline(Cmds, Acc) ->
    case (Cmds =:= nil orelse Cmds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Args = al_car(Cmds),
            encode_pipeline(
                al_cdr(Cmds),
                push_cmd_args(Args, ["\r\n" | [int_str(al_len(Args)) | al_cons("*", Acc)]])
            )
    end.

%% Tail-recursive Wave-T9A connection actor owning the TCP socket fd and leftover read buffer.
%% Each request runs against one monotonic deadline of timeout-ms covering its write and all reads.
% local
% !caps: (!io !actors)
% -spec redis_conn_loop(integer(), string(), integer(), boolean()) -> atom().
redis_conn_loop(Fd, Buf, TimeoutMs, Closed) ->
    receive
        {rconncmd, Reply, Ref, Args} -> Verr = validate_cmd_args(Args),
        case al_truthy(Closed) of
            true -> (Reply ! {rconnvalreply, Ref, err("io: connection closed")}),
            redis_conn_loop(Fd, Buf, TimeoutMs, true);
            false -> case (not (Verr =:= nil orelse Verr =:= [])) of
                true -> (Reply ! {rconnvalreply, Ref, err(Verr)}),
                redis_conn_loop(Fd, Buf, TimeoutMs, nil);
                false -> Wire = resp_encode_cmd(Args),
                Deadline = deadline_after(TimeoutMs),
                case (not al_truthy(tcp_write_all(Fd, Wire, Deadline))) of
                    true ->
                        acr_net:acr_tcp_close(Fd),
                        (Reply ! {rconnvalreply, Ref, err("io: TCP write failed")}),
                        redis_conn_loop(Fd, "", TimeoutMs, true);
                    false ->
                        case read_reply(Fd, al_cons(Buf, 0), Deadline, 0) of
                            _ -> (Reply ! {rconnvalreply, Ref, ok(al_car(p))}),
                            redis_conn_loop(Fd, cur_rest(al_cdr(p)), TimeoutMs, nil);
                            _ -> acr_net:acr_tcp_close(Fd),
                            (Reply ! {rconnvalreply, Ref, err(e)}),
                            redis_conn_loop(Fd, "", TimeoutMs, true);
                            _ -> nil
                        end
                end
            end
        end;
        {rconnpipeline, Reply_1, Ref_1, Cmds} -> Verr_1 = case (Cmds =:= nil orelse Cmds =:= []) of
            true -> nil;
            false -> validate_pipeline_cmds(Cmds)
        end,
        case al_truthy(Closed) of
            true -> (Reply_1 ! {rconnpipereply, Ref_1, err("io: connection closed")}),
            redis_conn_loop(Fd, Buf, TimeoutMs, true);
            false -> case (Cmds =:= nil orelse Cmds =:= []) of
                true -> (Reply_1 ! {rconnpipereply, Ref_1, ok(nil)}),
                redis_conn_loop(Fd, Buf, TimeoutMs, nil);
                false -> case (not (Verr_1 =:= nil orelse Verr_1 =:= [])) of
                    true -> (Reply_1 ! {rconnpipereply, Ref_1, err(Verr_1)}),
                    redis_conn_loop(Fd, Buf, TimeoutMs, nil);
                    false -> Wire_1 = encode_pipeline(Cmds, nil),
                    Deadline_1 = deadline_after(TimeoutMs),
                    case (not al_truthy(tcp_write_all(Fd, Wire_1, Deadline_1))) of
                        true ->
                            acr_net:acr_tcp_close(Fd),
                            (Reply_1 ! {rconnpipereply, Ref_1, err("io: TCP pipeline write failed")}),
                            redis_conn_loop(Fd, "", TimeoutMs, true);
                        false ->
                            case read_n_resps(Fd, al_cons(Buf, 0), Deadline_1, al_len(Cmds), nil) of
                                _ -> (Reply_1 ! {rconnpipereply, Ref_1, ok(al_car(p))}),
                                redis_conn_loop(Fd, cur_rest(al_cdr(p)), TimeoutMs, nil);
                                _ -> acr_net:acr_tcp_close(Fd),
                                (Reply_1 ! {rconnpipereply, Ref_1, err(e)}),
                                redis_conn_loop(Fd, "", TimeoutMs, true);
                                _ -> nil
                            end
                    end
                end
            end
        end;
        {rconnclose, Reply_2, Ref_2} -> case (not al_truthy(Closed)) of
            true -> acr_net:acr_tcp_close(Fd);
            false -> nil
        end,
        (Reply_2 ! {rconnclosereply, Ref_2, true}),
        closed;
        {rconnshutdown} -> case (not al_truthy(Closed)) of
            true -> acr_net:acr_tcp_close(Fd);
            false -> nil
        end,
        closed
    end.

%% Open a non-blocking ACR TCP connection to a Redis server at host:port and spawn its actor.
%% timeout-ms (1..REDIS-MAX-TIMEOUT-MS) bounds the connect and every later request end to end.
% !caps: (!io !actors)
% -spec redis_connect(string(), integer(), integer()) -> result(redisconn(), string()).
redis_connect(Host, Port, TimeoutMs) ->
    case ((TimeoutMs < 1) orelse (TimeoutMs > 3600000)) of
        true -> err("io: Redis timeout-ms must be in 1..3600000");
        false ->
            Fd = acr_net:acr_tcp_connect_opt(Host, Port, TimeoutMs),
            case (Fd =:= nil orelse Fd =:= []) of
                true -> err("io: failed to connect to Redis server");
                false ->
                    Actor = spawn(fun() -> al_apply(fun() -> redis_conn_loop(Fd, "", TimeoutMs, nil) end, nil) end),
                    ok(make_redisconn(Actor, TimeoutMs))
            end
    end.

%% Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack.
% local
% -spec reply_wait_ms(redisconn()) -> integer().
reply_wait_ms(Conn) ->
    al_wrap((al_wrap((2 * redisconn_timeout_ms(Conn))) + 1000)).

%% Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller.
% local
% !caps: !actors
% -spec drain_conn_replies() -> boolean().
drain_conn_replies() ->
    Got = receive
        {rconnvalreply, _, _} -> true;
        {rconnpipereply, _, _} -> true;
        {rconnclosereply, _, _} -> true
    after 0 ->
        nil
    end,
    case al_truthy(Got) of
        true -> drain_conn_replies();
        false -> true
    end.

%% Await RConnValReply matching ref from actor up to rem ms, probing actor liveness on exponential slices.
% local
% !caps: !actors
% -spec await_rconn_val(pid(), integer(), integer(), integer(), result(respval(), string()), result(respval(), string())) -> result(respval(), string()).
await_rconn_val(Actor, Ref, Slice, Rem, DeadVal, TimeoutVal) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = receive
        {rconnvalreply, R, Val} when (R =:= Ref) -> al_cons(true, Val)
    after W ->
        al_cons(nil, TimeoutVal)
    end,
    case al_truthy(al_car(Got)) of
        true -> al_cdr(Got);
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> TimeoutVal;
            false -> case al_truthy(a___acr_rt_pid_alive(Actor)) of
                true -> await_rconn_val(
                    Actor,
                    Ref,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 250
                    end,
                    al_wrap((Rem - W)),
                    DeadVal,
                    TimeoutVal
                );
                false -> receive
                    {rconnvalreply, R_1, Val_1} when (R_1 =:= Ref) -> Val_1
                after 0 ->
                    DeadVal
                end
            end
        end
    end.

%% Await RConnPipeReply matching ref from actor up to rem ms, probing actor liveness on exponential slices.
% local
% !caps: !actors
% -spec await_rconn_pipe(pid(), integer(), integer(), integer(), result(list(respval()), string()), result(list(respval()), string())) -> result(list(respval()), string()).
await_rconn_pipe(Actor, Ref, Slice, Rem, DeadVal, TimeoutVal) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = receive
        {rconnpipereply, R, Val} when (R =:= Ref) -> al_cons(true, Val)
    after W ->
        al_cons(nil, TimeoutVal)
    end,
    case al_truthy(al_car(Got)) of
        true -> al_cdr(Got);
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> TimeoutVal;
            false -> case al_truthy(a___acr_rt_pid_alive(Actor)) of
                true -> await_rconn_pipe(
                    Actor,
                    Ref,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 250
                    end,
                    al_wrap((Rem - W)),
                    DeadVal,
                    TimeoutVal
                );
                false -> receive
                    {rconnpipereply, R_1, Val_1} when (R_1 =:= Ref) -> Val_1
                after 0 ->
                    DeadVal
                end
            end
        end
    end.

%% Emit a synchronous Redis connection-actor RPC: fast-fail if dead, drain stale replies, send req,
%% and await matching ref via sliced liveness probing (zero leaked monitors).
% @macro
conn_rpc(Conn, ReqCtor, ReqArgs, AwaitFn, DeadVal, TimeoutVal) ->
    [
        'let',
        [[actor, ['redisconn-actor', Conn]]],
        [
            'if',
            ['not', ['__acr_rt_pid_alive', actor]],
            DeadVal,
            [
                progn,
                ['drain-conn-replies'],
                [
                    'let',
                    [[ref, ['fresh-ref']], [wait, ['reply-wait-ms', Conn]]],
                    [send, actor, [ReqCtor | [[self] | al_cons(ref, ReqArgs)]]],
                    [AwaitFn, actor, ref, 25, wait, DeadVal, TimeoutVal]
                ]
            ]
        ]
    ].

%% Run a Redis command and match its RespVal against clauses, mapping RespError/RespBlobError/unexpected to Err.
% @macro
redis_cmd_match(Conn, CmdExpr, CmdName, Clauses) ->
    [
        'let-ok',
        [['__v', ['redis-cmd', Conn, CmdExpr]]],
        [match | al_cons('__v', (Clauses ++ [
            [[resperror, '__msg'], [err, '__msg']],
            [[respbloberror, '__msg'], [err, '__msg']],
            ['_', [err, ("protocol: unexpected RESP type for " ++ CmdName)]]
        ]))]
    ].

%% Execute a raw Redis command (list of argument strings) and return the decoded RespVal.
% !caps: (!io !actors)
% -spec redis_cmd(redisconn(), list(string())) -> result(respval(), string()).
redis_cmd(Conn, Args) ->
    conn_rpc(
        Conn,
        rconncmd,
        Args(),
        fun await_rconn_val/6,
        err("io: connection closed"),
        err("io: redis-cmd actor reply timeout")
    ).

%% Execute GET key, returning (Ok nil) on RESP null, (Ok val) on string, or (Err msg).
% !caps: (!io !actors)
% -spec redis_get(redisconn(), string()) -> result(string() | nil, string()).
redis_get(Conn, Key) ->
    redis_cmd_match(
        Conn,
        ["GET", Key],
        "GET",
        [({respnull})(ok(nil)), ({respbulk, s})(ok(s)), ({respsimple, s})(ok(s))]
    ).

%% Execute SET key val, returning (Ok t) on success or (Err msg) on error.
% !caps: (!io !actors)
% -spec redis_set(redisconn(), string(), string()) -> result(boolean(), string()).
redis_set(Conn, Key, Val) ->
    redis_cmd_match(
        Conn,
        ["SET", Key, Val],
        "SET",
        [({respsimple, s})(case (s =:= "OK") of
            true -> ok(true);
            false -> err(s)
        end), ({respbulk, s})(case (s =:= "OK") of
            true -> ok(true);
            false -> err(s)
        end)]
    ).

%% Execute DEL key, returning the integer count of removed keys.
% !caps: (!io !actors)
% -spec redis_del(redisconn(), string()) -> result(integer(), string()).
redis_del(Conn, Key) ->
    redis_cmd_match(Conn, ["DEL", Key], "DEL", [({respint, n})(ok(n))]).

%% Execute INCR key, returning the incremented integer value.
% !caps: (!io !actors)
% -spec redis_incr(redisconn(), string()) -> result(integer(), string()).
redis_incr(Conn, Key) ->
    redis_cmd_match(Conn, ["INCR", Key], "INCR", [({respint, n})(ok(n))]).

%% Send a batch of Redis commands in a single TCP write and return all RespVal replies in order.
% !caps: (!io !actors)
% -spec redis_pipeline(redisconn(), list(list(string()))) -> result(list(respval()), string()).
redis_pipeline(Conn, Cmds) ->
    conn_rpc(
        Conn,
        rconnpipeline,
        Cmds(),
        fun await_rconn_pipe/6,
        err("io: connection closed"),
        err("io: redis-pipeline actor reply timeout")
    ).

%% Close the underlying Redis TCP connection, stop its connection actor, and consume its DOWN so
%% subsequent operations observe the closed actor immediately with zero stale mail.
% !caps: (!io !actors)
% -spec redis_close(redisconn()) -> boolean().
redis_close(Conn) ->
    Actor = redisconn_actor(Conn),
    case (not al_truthy(a___acr_rt_pid_alive(Actor))) of
        true -> nil;
        false ->
            drain_conn_replies(),
            Ref = fresh_ref(),
            Wait = reply_wait_ms(Conn),
            erlang:monitor(process, Actor),
            (Actor ! {rconnclose, self(), Ref}),
            receive
                {rconnclosereply, R, Ok} when (R =:= Ref) -> receive
                    [down, P, _] when (P =:= Actor) -> true
                after 2000 ->
                    nil
                end,
                Ok;
                [down, P_1, _] when (P_1 =:= Actor) -> nil
            after Wait ->
                nil
            end
    end.

make_poolcfg(Host, Port, TimeoutMs, Size) -> #poolcfg{host = Host, port = Port, timeout_ms = TimeoutMs, size = Size}.
poolcfg_p(X) -> is_record(X, poolcfg).
poolcfg_host(#poolcfg{host = Val}) -> Val.
poolcfg_with_host(Rec, Val) -> Rec#poolcfg{host = Val}.
poolcfg_port(#poolcfg{port = Val}) -> Val.
poolcfg_with_port(Rec, Val) -> Rec#poolcfg{port = Val}.
poolcfg_timeout_ms(#poolcfg{timeout_ms = Val}) -> Val.
poolcfg_with_timeout_ms(Rec, Val) -> Rec#poolcfg{timeout_ms = Val}.
poolcfg_size(#poolcfg{size = Val}) -> Val.
poolcfg_with_size(Rec, Val) -> Rec#poolcfg{size = Val}.

make_poolwaiter(Reply, Ref) -> #poolwaiter{reply = Reply, ref = Ref}.
poolwaiter_p(X) -> is_record(X, poolwaiter).
poolwaiter_reply(#poolwaiter{reply = Val}) -> Val.
poolwaiter_with_reply(Rec, Val) -> Rec#poolwaiter{reply = Val}.
poolwaiter_ref(#poolwaiter{ref = Val}) -> Val.
poolwaiter_with_ref(Rec, Val) -> Rec#poolwaiter{ref = Val}.

make_poollease(Holder, Ref, Conn) -> #poollease{holder = Holder, ref = Ref, conn = Conn}.
poollease_p(X) -> is_record(X, poollease).
poollease_holder(#poollease{holder = Val}) -> Val.
poollease_with_holder(Rec, Val) -> Rec#poollease{holder = Val}.
poollease_ref(#poollease{ref = Val}) -> Val.
poollease_with_ref(Rec, Val) -> Rec#poollease{ref = Val}.
poollease_conn(#poollease{conn = Val}) -> Val.
poollease_with_conn(Rec, Val) -> Rec#poollease{conn = Val}.

make_poolst(Idle, Waiters, Leases, Open, Pending, Mons, Stopping) -> #poolst{idle = Idle, waiters = Waiters, leases = Leases, open = Open, pending = Pending, mons = Mons, stopping = Stopping}.
poolst_p(X) -> is_record(X, poolst).
poolst_idle(#poolst{idle = Val}) -> Val.
poolst_with_idle(Rec, Val) -> Rec#poolst{idle = Val}.
poolst_waiters(#poolst{waiters = Val}) -> Val.
poolst_with_waiters(Rec, Val) -> Rec#poolst{waiters = Val}.
poolst_leases(#poolst{leases = Val}) -> Val.
poolst_with_leases(Rec, Val) -> Rec#poolst{leases = Val}.
poolst_open(#poolst{open = Val}) -> Val.
poolst_with_open(Rec, Val) -> Rec#poolst{open = Val}.
poolst_pending(#poolst{pending = Val}) -> Val.
poolst_with_pending(Rec, Val) -> Rec#poolst{pending = Val}.
poolst_mons(#poolst{mons = Val}) -> Val.
poolst_with_mons(Rec, Val) -> Rec#poolst{mons = Val}.
poolst_stopping(#poolst{stopping = Val}) -> Val.
poolst_with_stopping(Rec, Val) -> Rec#poolst{stopping = Val}.

%% Ask a connection actor to close its socket and exit without waiting (never blocks the pool loop).
% local
% !caps: !actors
% -spec shutdown_conn(redisconn()) -> boolean().
shutdown_conn(C) ->
    (redisconn_actor(C) ! {rconnshutdown}),
    true.

%% Shut down every RedisConn in a list without waiting.
% local
% !caps: !actors
% -spec shutdown_conn_list(list(redisconn())) -> boolean().
shutdown_conn_list(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            shutdown_conn(al_car(Xs)),
            shutdown_conn_list(al_cdr(Xs))
    end.

%% Open count Redis connections upfront for a pool, shutting down partial connections on failure.
% local
% !caps: (!io !actors)
% -spec open_pool_conns(string(), integer(), integer(), integer(), list(redisconn())) -> result(list(redisconn()), string()).
open_pool_conns(Host, Port, TimeoutMs, Rem, Acc) ->
    case (Rem =< 0) of
        true -> ok(lists:reverse(Acc));
        false ->
            case redis_connect(Host, Port, TimeoutMs) of
                _ -> open_pool_conns(Host, Port, TimeoutMs, al_wrap((Rem - 1)), al_cons(c, Acc));
                _ -> shutdown_conn_list(Acc),
                err(e);
                _ -> nil
            end
    end.

%% Return t iff connections a and b share the same connection actor.
% local
% -spec same_conn_p(redisconn(), redisconn()) -> boolean().
same_conn_p(A, B) ->
    (redisconn_actor(A) =:= redisconn_actor(B)).

%% Return t iff pid p appears in xs.
% local
% -spec pid_member_p(list(pid()), pid()) -> boolean().
pid_member_p(Xs, P) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= P) of
            true -> true;
            false -> pid_member_p(al_cdr(Xs), P)
        end
    end.

%% Remove every occurrence of pid p from xs.
% local
% -spec pid_remove(list(pid()), pid(), list(pid())) -> list(pid()).
pid_remove(Xs, P, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= P) of
            true -> pid_remove(al_cdr(Xs), P, Acc);
            false -> pid_remove(al_cdr(Xs), P, al_cons(al_car(Xs), Acc))
        end
    end.

%% Find the lease holding conn, or nil when conn is not currently leased (stale or duplicate return).
% local
% -spec find_lease_conn(list(poollease()), redisconn()) -> poollease() | nil.
find_lease_conn(Ls, Conn) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> nil;
        false -> case al_truthy(same_conn_p(poollease_conn(al_car(Ls)), Conn)) of
            true -> al_car(Ls);
            false -> find_lease_conn(al_cdr(Ls), Conn)
        end
    end.

%% Remove the lease holding conn.
% local
% -spec remove_lease_conn(list(poollease()), redisconn(), list(poollease())) -> list(poollease()).
remove_lease_conn(Ls, Conn, Acc) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(same_conn_p(poollease_conn(al_car(Ls)), Conn)) of
            true -> remove_lease_conn(al_cdr(Ls), Conn, Acc);
            false -> remove_lease_conn(al_cdr(Ls), Conn, al_cons(al_car(Ls), Acc))
        end
    end.

%% Find the lease granted to holder under checkout ref, or nil.
% local
% -spec find_lease_ref(list(poollease()), pid(), integer()) -> poollease() | nil.
find_lease_ref(Ls, Holder, Ref) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> nil;
        false -> case ((poollease_ref(al_car(Ls)) =:= Ref) andalso (poollease_holder(al_car(Ls)) =:= Holder)) of
            true -> al_car(Ls);
            false -> find_lease_ref(al_cdr(Ls), Holder, Ref)
        end
    end.

%% Return t iff a waiter (reply, ref) is queued.
% local
% -spec waiter_member_p(list(poolwaiter()), pid(), integer()) -> boolean().
waiter_member_p(Ws, Reply, Ref) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> nil;
        false -> case ((poolwaiter_ref(al_car(Ws)) =:= Ref) andalso (poolwaiter_reply(al_car(Ws)) =:= Reply)) of
            true -> true;
            false -> waiter_member_p(al_cdr(Ws), Reply, Ref)
        end
    end.

%% Remove the queued waiter (reply, ref), preserving queue order.
% local
% -spec waiter_remove(list(poolwaiter()), pid(), integer(), list(poolwaiter())) -> list(poolwaiter()).
waiter_remove(Ws, Reply, Ref, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((poolwaiter_ref(al_car(Ws)) =:= Ref) andalso (poolwaiter_reply(al_car(Ws)) =:= Reply)) of
            true -> waiter_remove(al_cdr(Ws), Reply, Ref, Acc);
            false -> waiter_remove(al_cdr(Ws), Reply, Ref, al_cons(al_car(Ws), Acc))
        end
    end.

%% Remove every queued waiter belonging to caller p (used when p exits).
% local
% -spec waiters_without(list(poolwaiter()), pid(), list(poolwaiter())) -> list(poolwaiter()).
waiters_without(Ws, P, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> lists:reverse(Acc);
        false -> case (poolwaiter_reply(al_car(Ws)) =:= P) of
            true -> waiters_without(al_cdr(Ws), P, Acc);
            false -> waiters_without(al_cdr(Ws), P, al_cons(al_car(Ws), Acc))
        end
    end.

%% Split leases into those held by p (shut down, returning the count) and the rest.
% local
% !caps: !actors
% -spec reap_holder(list(poollease()), pid(), list(poollease()), integer()) -> {list(poollease()), integer()}.
reap_holder(Ls, P, Keep, N) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> al_cons(lists:reverse(Keep), N);
        false -> case (poollease_holder(al_car(Ls)) =:= P) of
            true -> shutdown_conn(poollease_conn(al_car(Ls))),
            reap_holder(al_cdr(Ls), P, Keep, al_wrap((N + 1)));
            false -> reap_holder(al_cdr(Ls), P, al_cons(al_car(Ls), Keep), N)
        end
    end.

%% Notify all queued checkout waiters (oldest first) of failure why.
% local
% !caps: !actors
% -spec fail_waiters(list(poolwaiter()), string()) -> boolean().
fail_waiters(Ws, Why) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> true;
        false ->
            W = al_car(Ws),
            (poolwaiter_reply(W) ! {rpoolconnreply, poolwaiter_ref(W), err(Why)}),
            fail_waiters(al_cdr(Ws), Why)
    end.

%% Lease conn to waiter w and record the lease.
% local
% !caps: !actors
% -spec pool_grant(poolst(), poolwaiter(), redisconn()) -> poolst().
pool_grant(St, W, Conn) ->
    (poolwaiter_reply(W) ! {rpoolconnreply, poolwaiter_ref(W), ok(Conn)}),
    poolst_with_leases(
        St,
        al_cons(make_poollease(poolwaiter_reply(W), poolwaiter_ref(W), Conn), poolst_leases(St))
    ).

%% Return a healthy unleased conn to service: shut it down while stopping, hand it to the oldest
%% waiter, or park it idle.
% local
% !caps: !actors
% -spec pool_release(poolst(), redisconn()) -> poolst().
pool_release(St, Conn) ->
    case al_truthy(poolst_stopping(St)) of
        true -> shutdown_conn(Conn),
        poolst_with_open(St, al_wrap((poolst_open(St) - 1)));
        false -> case (not al_null(poolst_waiters(St))) of
            true -> Rev = lists:reverse(poolst_waiters(St)),
            pool_grant(poolst_with_waiters(St, lists:reverse(al_cdr(Rev))), al_car(Rev), Conn);
            false -> poolst_with_idle(St, al_cons(Conn, poolst_idle(St)))
        end
    end.

%% Start background connects (off the pool loop) while waiters outnumber in-flight connects and
%% open capacity remains, so a transient failure never permanently shrinks the pool.
% local
% !caps: (!io !actors)
% -spec pool_ensure_connects(poolcfg(), poolst(), pid()) -> poolst().
pool_ensure_connects(Cfg, St, Pself) ->
    case ((not al_truthy(poolst_stopping(St))) andalso
        (poolst_pending(St) < al_len(poolst_waiters(St))) andalso
        (poolst_open(St) < poolcfg_size(Cfg))) of
        true ->
            Host = poolcfg_host(Cfg),
            Port = poolcfg_port(Cfg),
            Tmo = poolcfg_timeout_ms(Cfg),
            spawn(fun() -> al_apply(fun() -> (Pself ! {rpoolconnected, redis_connect(Host, Port, Tmo)}) end, nil) end),
            pool_ensure_connects(
                Cfg,
                poolst_with_open(
                    poolst_with_pending(St, al_wrap((poolst_pending(St) + 1))),
                    al_wrap((poolst_open(St) + 1))
                ),
                Pself
            );
        false -> St
    end.

%% Monitor caller p once so its leases and queued waiters are reclaimed if it exits.
% local
% !caps: !actors
% -spec pool_monitor(poolst(), pid()) -> poolst().
pool_monitor(St, P) ->
    case al_truthy(pid_member_p(poolst_mons(St), P)) of
        true -> St;
        false ->
            erlang:monitor(process, P),
            poolst_with_mons(St, al_cons(P, poolst_mons(St)))
    end.

%% Snapshot pool accounting for redis-pool-stats.
% local
% -spec pool_stats_of(poolst()) -> redispoolstats().
pool_stats_of(St) ->
    make_redispoolstats(
        al_len(poolst_idle(St)),
        al_len(poolst_leases(St)),
        poolst_open(St),
        al_len(poolst_waiters(St)),
        poolst_pending(St),
        poolst_stopping(St)
    ).

%% Handle a checkout: refuse while stopping, lease an idle conn, or queue and connect lazily.
% local
% !caps: (!io !actors)
% -spec pool_on_checkout(poolcfg(), poolst(), pid(), pid(), integer()) -> poolst().
pool_on_checkout(Cfg, St, Pself, Reply, Ref) ->
    case al_truthy(poolst_stopping(St)) of
        true ->
            (Reply ! {rpoolconnreply, Ref, err("pool: stopped")}),
            St;
        false ->
            St1 = pool_monitor(St, Reply),
            W = make_poolwaiter(Reply, Ref),
            case (not al_null(poolst_idle(St1))) of
                true -> pool_grant(poolst_with_idle(St1, al_cdr(poolst_idle(St1))), W, al_car(poolst_idle(St1)));
                false -> pool_ensure_connects(Cfg, poolst_with_waiters(St1, al_cons(W, poolst_waiters(St1))), Pself)
            end
    end.

%% Handle a background connect result; on failure with nothing left to serve waiters, fail them.
% local
% !caps: (!io !actors)
% -spec pool_on_connected(poolcfg(), poolst(), pid(), result(redisconn(), string())) -> poolst().
pool_on_connected(Cfg, St, Pself, Res) ->
    St1 = poolst_with_pending(St, al_wrap((poolst_pending(St) - 1))),
    case Res of
        _ -> pool_ensure_connects(Cfg, pool_release(St1, c), Pself);
        _ -> St2 = poolst_with_open(St1, al_wrap((poolst_open(St1) - 1))),
        case (al_null(poolst_leases(St2)) andalso (poolst_pending(St2) =:= 0)) of
            true ->
                fail_waiters(lists:reverse(poolst_waiters(St2)), ("pool: reconnect failed: " ++ e)),
                poolst_with_waiters(St2, nil);
            false -> St2
        end;
        _ -> nil
    end.

%% Handle a caller exit notice: drop its waiters, shut down its leased conns, and refill capacity.
% local
% !caps: (!io !actors)
% -spec pool_on_down(poolcfg(), poolst(), pid(), pid()) -> poolst().
pool_on_down(Cfg, St, Pself, P) ->
    Reaped = reap_holder(poolst_leases(St), P, nil, 0),
    St1 = make_poolst(
        poolst_idle(St),
        waiters_without(poolst_waiters(St), P, nil),
        al_car(Reaped),
        al_wrap((poolst_open(St) - al_cdr(Reaped))),
        poolst_pending(St),
        pid_remove(poolst_mons(St), P, nil),
        poolst_stopping(St)
    ),
    pool_ensure_connects(Cfg, St1, Pself).

%% Handle a checkout cancel: dequeue the waiter, or reclaim a lease granted just before the cancel.
% local
% !caps: !actors
% -spec pool_on_cancel(poolst(), pid(), integer()) -> poolst().
pool_on_cancel(St, Reply, Ref) ->
    St1 = case al_truthy(waiter_member_p(poolst_waiters(St), Reply, Ref)) of
        true -> poolst_with_waiters(St, waiter_remove(poolst_waiters(St), Reply, Ref, nil));
        false ->
            L = find_lease_ref(poolst_leases(St), Reply, Ref),
            case (L =:= nil orelse L =:= []) of
                true -> St;
                false ->
                    pool_release(
                        poolst_with_leases(St, remove_lease_conn(poolst_leases(St), poollease_conn(L), nil)),
                        poollease_conn(L)
                    )
            end
    end,
    (Reply ! {rpoolcancelack, Ref}),
    St1.

%% Dispatch one pool manager message and return the next state.
% local
% !caps: (!io !actors)
% -spec pool_step(poolcfg(), poolst(), pid()) -> poolst().
pool_step(Cfg, St, Pself) ->
    receive
        {rpoolcheckout, Reply, Ref} -> pool_on_checkout(Cfg, St, Pself, Reply, Ref);
        {rpoolcheckin, Conn} -> case al_null(find_lease_conn(poolst_leases(St), Conn)) of
            true -> St;
            false -> pool_release(poolst_with_leases(St, remove_lease_conn(poolst_leases(St), Conn, nil)), Conn)
        end;
        {rpooldrop, Conn_1} -> case al_null(find_lease_conn(poolst_leases(St), Conn_1)) of
            true -> St;
            false ->
                shutdown_conn(Conn_1),
                pool_ensure_connects(
                    Cfg,
                    poolst_with_open(
                        poolst_with_leases(St, remove_lease_conn(poolst_leases(St), Conn_1, nil)),
                        al_wrap((poolst_open(St) - 1))
                    ),
                    Pself
                )
        end;
        {rpoolcancel, Reply_1, Ref_1} -> pool_on_cancel(St, Reply_1, Ref_1);
        {rpoolconnected, Res} -> pool_on_connected(Cfg, St, Pself, Res);
        {rpoolstats, Reply_2, Ref_2} -> (Reply_2 ! {rpoolstatsreply, Ref_2, pool_stats_of(St)}),
        St;
        {rpoolstop, Reply_3, Ref_3} -> shutdown_conn_list(poolst_idle(St)),
        fail_waiters(lists:reverse(poolst_waiters(St)), "pool: stopped"),
        (Reply_3 ! {rpoolstopreply, Ref_3, true}),
        make_poolst(
            nil,
            nil,
            poolst_leases(St),
            al_wrap((poolst_open(St) - al_len(poolst_idle(St)))),
            poolst_pending(St),
            poolst_mons(St),
            true
        );
        [down, P, _] -> pool_on_down(Cfg, St, Pself, P);
        _ -> St
    end.

%% Tail-recursive Wave-T9A pool manager actor. It never blocks on network I/O: connects run in
%% background actors and closes are fire-and-forget. After RPoolStop it keeps running until every
%% leased conn is returned (and shut down) or its holder exits, then stops.
% local
% !caps: (!io !actors)
% -spec redis_pool_loop(poolcfg(), poolst()) -> atom().
redis_pool_loop(Cfg, St) ->
    St2 = pool_step(Cfg, St, self()),
    case (al_truthy(poolst_stopping(St2)) andalso (poolst_open(St2) =< 0)) of
        true -> stopped;
        false -> redis_pool_loop(Cfg, St2)
    end.

%% Start an ACR Redis connection pool with pool-size pre-connected sockets.
% !caps: (!io !actors)
% -spec redis_pool_start(string(), integer(), integer(), integer()) -> result(redispool(), string()).
redis_pool_start(Host, Port, PoolSize, TimeoutMs) ->
    case ((PoolSize < 1) orelse (PoolSize > 256)) of
        true -> err("pool: pool-size must be in 1..256");
        false ->
            case open_pool_conns(Host, Port, TimeoutMs, PoolSize, nil) of
                _ -> err(e);
                _ -> Cfg = make_poolcfg(Host, Port, TimeoutMs, PoolSize),
                St = make_poolst(conns, nil, nil, PoolSize, 0, nil, nil),
                Actor = spawn(fun() -> al_apply(fun() -> redis_pool_loop(Cfg, St) end, nil) end),
                ok(make_redispool(Actor));
                _ -> nil
            end
    end.

%% Discard stale pool replies left by this caller's earlier timed-out requests. Any stale lease was
%% already reclaimed by the pool when it processed the matching RPoolCancel.
% local
% !caps: !actors
% -spec drain_pool_replies() -> boolean().
drain_pool_replies() ->
    Got = receive
        {rpoolconnreply, _, _} -> true;
        {rpoolcancelack, _} -> true;
        {rpoolstatsreply, _, _} -> true;
        {rpoolstopreply, _, _} -> true
    after 0 ->
        nil
    end,
    case al_truthy(Got) of
        true -> drain_pool_replies();
        false -> true
    end.

%% Await RPoolConnReply matching ref from pactor up to rem ms, returning nil on timeout or dead pool.
% local
% !caps: !actors
% -spec await_rpool_conn(pid(), integer(), integer(), integer()) -> a__p().
await_rpool_conn(Pactor, Ref, Slice, Rem) ->
    Result_1 = begin
        W = case (Rem =< 0) of
            true -> 0;
            false -> case (Rem < Slice) of
                true -> Rem;
                false -> Slice
            end
        end,
        Got = receive
            {rpoolconnreply, R, Res} when (R =:= Ref) -> Res
        after W ->
            nil
        end,
        case (not (Got =:= nil orelse Got =:= [])) of
            true -> Got;
            false -> case (al_wrap((Rem - W)) =< 0) of
                true -> nil;
                false -> case al_truthy(a___acr_rt_pid_alive(Pactor)) of
                    true -> await_rpool_conn(
                        Pactor,
                        Ref,
                        case (Slice < 250) of
                            true -> al_wrap((Slice * 2));
                            false -> 250
                        end,
                        al_wrap((Rem - W))
                    );
                    false -> receive
                        {rpoolconnreply, R_1, Res_1} when (R_1 =:= Ref) -> Res_1
                    after 0 ->
                        nil
                    end
                end
            end
        end
    end,
    al_assert(al_truthy(Result_1(redisconn, str)), "ensures"),
    Result_1.

%% Await RPoolCancelAck matching ref from pactor up to rem ms, fast-failing if pactor exits.
% local
% !caps: !actors
% -spec await_rpool_cancel(pid(), integer(), integer(), integer()) -> boolean().
await_rpool_cancel(Pactor, Ref, Slice, Rem) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = receive
        {rpoolcancelack, R} when (R =:= Ref) -> true
    after W ->
        nil
    end,
    case al_truthy(Got) of
        true -> true;
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> nil;
            false -> case al_truthy(a___acr_rt_pid_alive(Pactor)) of
                true -> await_rpool_cancel(
                    Pactor,
                    Ref,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 250
                    end,
                    al_wrap((Rem - W))
                );
                false -> receive
                    {rpoolcancelack, R_1} when (R_1 =:= Ref) -> true
                after 0 ->
                    nil
                end
            end
        end
    end.

%% Check out a pooled connection within timeout-ms. Fails immediately if the pool has exited; on
%% timeout the request is cancelled with the pool (which dequeues it or reclaims a just-granted lease).
% !caps: (!io !actors)
% -spec redis_pool_checkout(redispool(), integer()) -> result(redisconn(), string()).
redis_pool_checkout(Pool, TimeoutMs) ->
    Pactor = redispool_actor(Pool),
    case (TimeoutMs < 0) of
        true -> err("pool: checkout timeout-ms must be >= 0");
        false -> case (not al_truthy(a___acr_rt_pid_alive(Pactor))) of
            true -> err("pool: stopped");
            false -> drain_pool_replies(),
            Ref = fresh_ref(),
            Me = self(),
            (Pactor ! {rpoolcheckout, Me, Ref}),
            _XarT18Tmp475 = await_rpool_conn(Pactor, Ref, 25, TimeoutMs),
            case (_XarT18Tmp475 =:= nil orelse _XarT18Tmp475 =:= false) of
                true ->
                    case al_truthy(a___acr_rt_pid_alive(Pactor)) of
                        true ->
                            (Pactor ! {rpoolcancel, Me, Ref}),
                            await_rpool_cancel(Pactor, Ref, 25, 5000);
                        false -> nil
                    end,
                    drain_pool_replies(),
                    case al_truthy(a___acr_rt_pid_alive(Pactor)) of
                        true -> err("pool: checkout timeout");
                        false -> err("pool: stopped")
                    end;
                false ->
                    Res = _XarT18Tmp475,
                    Res
            end
        end
    end.

%% Return a healthy checked-out connection to the pool.
% !caps: !actors
% -spec redis_pool_checkin(redispool(), redisconn()) -> boolean().
redis_pool_checkin(Pool, Conn) ->
    (redispool_actor(Pool) ! {rpoolcheckin, Conn}),
    true.

%% Return a broken checked-out connection; the pool shuts it down and reconnects lazily on demand.
% !caps: !actors
% -spec redis_pool_drop(redispool(), redisconn()) -> boolean().
redis_pool_drop(Pool, Conn) ->
    (redispool_actor(Pool) ! {rpooldrop, Conn}),
    true.

%% Execute a Redis command on a connection checked out within checkout-ms, returning it to the pool
%% (or dropping it on an I/O or protocol error).
% !caps: (!io !actors)
% -spec redis_pool_cmd_opts(redispool(), list(string()), integer()) -> result(respval(), string()).
redis_pool_cmd_opts(Pool, Args, CheckoutMs) ->
    case redis_pool_checkout(Pool, CheckoutMs) of
        _ -> err(e);
        _ -> Res = redis_cmd(conn, Args),
        case Res of
            _ -> redis_pool_checkin(Pool, conn),
            ok(v);
            _ -> redis_pool_drop(Pool, conn),
            err(e);
            _ -> nil
        end;
        _ -> nil
    end.

%% Execute a Redis command on a pooled connection with the default REDIS-POOL-CHECKOUT-MS checkout wait.
% !caps: (!io !actors)
% -spec redis_pool_cmd(redispool(), list(string())) -> result(respval(), string()).
redis_pool_cmd(Pool, Args) ->
    redis_pool_cmd_opts(Pool, Args, 30000).

%% Await RPoolStatsReply matching ref from pactor up to rem ms, fast-failing if pactor exits.
% local
% !caps: !actors
% -spec await_rpool_stats(pid(), integer(), integer(), integer()) -> redispoolstats() | nil.
await_rpool_stats(Pactor, Ref, Slice, Rem) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = receive
        {rpoolstatsreply, R, Val} when (R =:= Ref) -> Val
    after W ->
        nil
    end,
    case (not (Got =:= nil orelse Got =:= [])) of
        true -> Got;
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> nil;
            false -> case al_truthy(a___acr_rt_pid_alive(Pactor)) of
                true -> await_rpool_stats(
                    Pactor,
                    Ref,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 250
                    end,
                    al_wrap((Rem - W))
                );
                false -> receive
                    {rpoolstatsreply, R_1, Val_1} when (R_1 =:= Ref) -> Val_1
                after 0 ->
                    nil
                end
            end
        end
    end.

%% Await RPoolStopReply matching ref from pactor up to rem ms, fast-failing if pactor exits.
% local
% !caps: !actors
% -spec await_rpool_stop(pid(), integer(), integer(), integer()) -> boolean().
await_rpool_stop(Pactor, Ref, Slice, Rem) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = receive
        {rpoolstopreply, R, Val} when (R =:= Ref) -> al_cons(true, Val)
    after W ->
        [nil]
    end,
    case al_truthy(al_car(Got)) of
        true -> al_cdr(Got);
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> nil;
            false -> case al_truthy(a___acr_rt_pid_alive(Pactor)) of
                true -> await_rpool_stop(
                    Pactor,
                    Ref,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 250
                    end,
                    al_wrap((Rem - W))
                );
                false -> receive
                    {rpoolstopreply, R_1, Val_1} when (R_1 =:= Ref) -> Val_1
                after 0 ->
                    nil
                end
            end
        end
    end.

%% Emit a synchronous Redis pool-actor RPC: fast-fail if dead, drain stale replies, send req,
%% and await matching ref via sliced liveness probing (zero leaked monitors).
% @macro
pool_rpc(Pool, ReqCtor, AwaitFn, TimeoutMs) ->
    [
        'let',
        [[pactor, ['redispool-actor', Pool]]],
        [
            'if',
            ['not', ['__acr_rt_pid_alive', pactor]],
            nil,
            [
                progn,
                ['drain-pool-replies'],
                [
                    'let',
                    [[ref, ['fresh-ref']]],
                    [send, pactor, [ReqCtor, [self], ref]],
                    [AwaitFn, pactor, ref, 25, TimeoutMs]
                ]
            ]
        ]
    ].

%% Query pool accounting, returning nil if the pool does not answer within 5 seconds.
% !caps: (!io !actors)
% -spec redis_pool_stats(redispool()) -> redispoolstats() | nil.
redis_pool_stats(Pool) ->
    pool_rpc(Pool, rpoolstats, fun await_rpool_stats/4, 5000).

%% Stop a Redis connection pool: reject new checkouts, fail queued waiters, shut down idle conns now,
%% and shut down leased conns as they are returned or their holders exit.
% !caps: (!io !actors)
% -spec redis_pool_stop(redispool()) -> boolean().
redis_pool_stop(Pool) ->
    pool_rpc(Pool, rpoolstop, fun await_rpool_stop/4, 10000).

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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

