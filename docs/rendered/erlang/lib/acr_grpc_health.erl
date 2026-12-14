% [Alien pure view (erlang) | 29 fns, 7 structs | 16 effectful]
% effects: spawn=2
-module(acr_grpc_health).
-export([grpc_health_unknown/0, grpc_health_serving/0, grpc_health_not_serving/0, grpc_health_service_unknown/0, grpc_health_status_name/1, grpc_health_encode_req/1, grpc_health_decode_req/1, grpc_health_encode_resp/1, grpc_health_decode_resp/1, grpc_health_new/0, grpc_health_set/3, grpc_health_del/2, grpc_health_get/2, grpc_health_stop/1, grpc_health_mount/2, grpc_health_check/3]).

%% Handle to a running concurrency-safe gRPC health registry actor.
-record(grpchealth, {pid, tok_gen}).

%% Client result of a grpc.health.v1.Health/Check call.
-record(grpchealthcheckres, {grpc_status, serving_status, message}).

%% Monotonic token generator messages for correlating health registry replies.
%% -type htokreply() :: {htokval, integer()}.

%% -type htokcmd() :: {htoknext, pid()} | {htokstop}.

%% Replies returned by the health registry actor.
%% -type healthreply() :: {healthval, integer(), boolean(), integer()} | {healthack, integer(), boolean()}.

%% Internal tri-state lookup outcome distinguishing not-found from registry timeout/unavailable.
%% -type healthlookupres() :: {healthfound, integer()} | {healthnotfound} | {healthunavailable}.

%% Commands accepted by the health registry actor.
%% -type healthcmd() :: {healthset, integer(), string(), integer(), pid()} | {healthdel, integer(), string(), pid()} | {healthlookup, integer(), string(), pid()} | {healthstop, integer(), pid()}.

% module acr_grpc_health

%% HealthCheckResponse.ServingStatus UNKNOWN (0).
% -spec grpc_health_unknown() -> integer().
grpc_health_unknown() ->
    0.

%% HealthCheckResponse.ServingStatus SERVING (1).
% -spec grpc_health_serving() -> integer().
grpc_health_serving() ->
    1.

%% HealthCheckResponse.ServingStatus NOT_SERVING (2).
% -spec grpc_health_not_serving() -> integer().
grpc_health_not_serving() ->
    2.

%% HealthCheckResponse.ServingStatus SERVICE_UNKNOWN (3).
% -spec grpc_health_service_unknown() -> integer().
grpc_health_service_unknown() ->
    3.

%% Canonical enum name of a ServingStatus code.
% -spec grpc_health_status_name(integer()) -> string().
grpc_health_status_name(Status) ->
    case (Status =:= 0) of
        true -> "UNKNOWN";
        false -> case (Status =:= 1) of
            true -> "SERVING";
            false -> case (Status =:= 2) of
                true -> "NOT_SERVING";
                false -> case (Status =:= 3) of
                    true -> "SERVICE_UNKNOWN";
                    false -> ("STATUS_" ++ al_str(Status))
                end
            end
        end
    end.

%% Validate RFC 3629 UTF-8 encoding of string s over [i, n), rejecting overlongs and surrogates.
% local
% -spec utf8_valid_loop(string(), integer(), integer()) -> boolean().
utf8_valid_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            B0 = al_at(S, I),
            case (B0 =< 127) of
                true -> utf8_valid_loop(S, al_wrap((I + 1)), N);
                false -> case ((B0 >= 194) andalso (B0 =< 223)) of
                    true -> case (al_wrap((I + 2)) =< N) of
                        true ->
                            case al_truthy(common_util:utf8_cont_p(al_at(S, al_wrap((I + 1))))) of
                                true ->
                                    utf8_valid_loop(S, al_wrap((I + 2)), N);
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case ((B0 >= 224) andalso (B0 =< 239)) of
                        true -> case (al_wrap((I + 3)) =< N) of
                            true ->
                                begin
                                    B1 = al_at(S, al_wrap((I + 1))),
                                    B2 = al_at(S, al_wrap((I + 2))),
                                    case al_truthy(common_util:utf8_cont_p(B2)) of
                                        true ->
                                            case al_truthy(case (B0 =:= 224) of
                                                true -> ((B1 >= 160) andalso (B1 =< 191));
                                                false -> case (B0 =:= 237) of
                                                    true -> ((B1 >= 128) andalso (B1 =< 159));
                                                    false -> common_util:utf8_cont_p(B1)
                                                end
                                            end) of
                                                true ->
                                                    utf8_valid_loop(S, al_wrap((I + 3)), N);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                                end;
                            false -> nil
                        end;
                        false -> case ((B0 >= 240) andalso (B0 =< 244)) of
                            true -> case (al_wrap((I + 4)) =< N) of
                                true ->
                                    begin
                                        B1_1 = al_at(S, al_wrap((I + 1))),
                                        B2_1 = al_at(S, al_wrap((I + 2))),
                                        B3 = al_at(S, al_wrap((I + 3))),
                                        case al_truthy(common_util:utf8_cont_p(B2_1)) of
                                            true ->
                                                case al_truthy(common_util:utf8_cont_p(B3)) of
                                                    true ->
                                                        case al_truthy(case (B0 =:= 240) of
                                                            true -> ((B1_1 >= 144) andalso (B1_1 =< 191));
                                                            false -> case (B0 =:= 244) of
                                                                true -> ((B1_1 >= 128) andalso (B1_1 =< 143));
                                                                false -> common_util:utf8_cont_p(B1_1)
                                                            end
                                                        end) of
                                                            true ->
                                                                utf8_valid_loop(S, al_wrap((I + 4)), N);
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Find the LAST occurrence of field number num in fields (proto3 scalar last-wins semantics).
% local
% -spec find_last_field(list(acr_proto:protofield()), integer(), acr_proto:protofield() | nil) -> acr_proto:protofield() | nil.
find_last_field(Fields, Num, Best) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Best;
        false ->
            F = al_car(Fields),
            find_last_field(
                al_cdr(Fields),
                Num,
                case (acr_proto:protofield_num(F) =:= Num) of
                    true -> F;
                    false -> Best
                end
            )
    end.

%% Step backward from cut while pointing at a UTF-8 continuation byte so truncation stays valid UTF-8.
% local
% -spec utf8_trunc_pos(string(), integer()) -> integer().
utf8_trunc_pos(S, Cut) ->
    case ((Cut =< 0) orelse (not al_truthy(common_util:utf8_cont_p(al_at(S, Cut))))) of
        true -> Cut;
        false -> utf8_trunc_pos(S, al_wrap((Cut - 1)))
    end.

%% Bound a service name echoed into grpc-message trailers to at most 128 valid UTF-8 bytes.
% local
% -spec safe_echo_service(string()) -> string().
safe_echo_service(Svc) ->
    case (al_len(Svc) =< 128) of
        true -> Svc;
        false -> (al_sub(Svc, 0, utf8_trunc_pos(Svc, 125)) ++ "...")
    end.

%% Encode HealthCheckRequest { string service = 1; } (proto3 omits default empty string).
% -spec grpc_health_encode_req(string()) -> string().
grpc_health_encode_req(Service) ->
    case (al_len(Service) =:= 0) of
        true -> "";
        false ->
            case acr_proto:proto_field_string(1, Service) of
                _ -> w;
                _ -> error(("grpc-health-encode-req: " ++ e));
                _ -> nil
            end
    end.

%% Decode HealthCheckRequest { string service = 1; } with proto3 last-wins and UTF-8 validation.
% -spec grpc_health_decode_req(string()) -> result(string(), string()).
grpc_health_decode_req(Wire) ->
    case (al_len(Wire) =:= 0) of
        true -> ok("");
        false ->
            case acr_proto:proto_decode_message(Wire) of
                _ -> err(("invalid HealthCheckRequest: " ++ e));
                _ -> F = find_last_field(fields, 1, nil),
                case (F =:= nil orelse F =:= []) of
                    true -> ok("");
                    false ->
                        case acr_proto:protofield_val(F) of
                            _ -> case al_truthy(utf8_valid_loop(s, 0, al_len(s))) of
                                true -> ok(s);
                                false -> err("HealthCheckRequest.service is not valid UTF-8")
                            end;
                            _ -> err("HealthCheckRequest.service must be length-delimited string")
                        end
                end;
                _ -> nil
            end
    end.

%% Encode HealthCheckResponse { ServingStatus status = 1; } (proto3 omits default 0 = UNKNOWN).
% -spec grpc_health_encode_resp(integer()) -> string().
grpc_health_encode_resp(Status) ->
    case (Status =:= 0) of
        true -> "";
        false ->
            case acr_proto:proto_field_varint(1, Status) of
                _ -> w;
                _ -> error(("grpc-health-encode-resp: " ++ e));
                _ -> nil
            end
    end.

%% Decode HealthCheckResponse { ServingStatus status = 1; } with proto3 last-wins semantics.
% -spec grpc_health_decode_resp(string()) -> result(integer(), string()).
grpc_health_decode_resp(Wire) ->
    case (al_len(Wire) =:= 0) of
        true -> ok(0);
        false ->
            case acr_proto:proto_decode_message(Wire) of
                _ -> err(("invalid HealthCheckResponse: " ++ e));
                _ -> F = find_last_field(fields, 1, nil),
                case (F =:= nil orelse F =:= []) of
                    true -> ok(0);
                    false ->
                        case acr_proto:protofield_val(F) of
                            _ -> acr_proto:proto_u64_to_i64(u);
                            _ -> err("HealthCheckResponse.status must be varint")
                        end
                end;
                _ -> nil
            end
    end.

make_grpchealth(Pid, TokGen) -> #grpchealth{pid = Pid, tok_gen = TokGen}.
grpchealth_p(X) -> is_record(X, grpchealth).
grpchealth_pid(#grpchealth{pid = Val}) -> Val.
grpchealth_with_pid(Rec, Val) -> Rec#grpchealth{pid = Val}.
grpchealth_tok_gen(#grpchealth{tok_gen = Val}) -> Val.
grpchealth_with_tok_gen(Rec, Val) -> Rec#grpchealth{tok_gen = Val}.

make_grpchealthcheckres(GrpcStatus, ServingStatus, Message) -> #grpchealthcheckres{grpc_status = GrpcStatus, serving_status = ServingStatus, message = Message}.
grpchealthcheckres_p(X) -> is_record(X, grpchealthcheckres).
grpchealthcheckres_grpc_status(#grpchealthcheckres{grpc_status = Val}) -> Val.
grpchealthcheckres_with_grpc_status(Rec, Val) -> Rec#grpchealthcheckres{grpc_status = Val}.
grpchealthcheckres_serving_status(#grpchealthcheckres{serving_status = Val}) -> Val.
grpchealthcheckres_with_serving_status(Rec, Val) -> Rec#grpchealthcheckres{serving_status = Val}.
grpchealthcheckres_message(#grpchealthcheckres{message = Val}) -> Val.
grpchealthcheckres_with_message(Rec, Val) -> Rec#grpchealthcheckres{message = Val}.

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

%% Monotonic token counter loop; exits when the registry actor stops or HTokStop arrives.
% local
% !caps: !actors
% -spec htok_loop(integer(), pid()) -> atom().
htok_loop(Seq, Hp) ->
    receive
        {htoknext, ReplyTo} -> (ReplyTo ! {htokval, Seq}),
        htok_loop(al_wrap((Seq + 1)), Hp);
        {htokstop} -> stopped;
        [down, P, _] when (P =:= Hp) -> stopped
    end.

%% Wait up to rem-ms for an HTokVal reply, checking tok-gen liveness on short slices so a stopped registry never stalls.
% local
% !caps: !actors
% -spec await_htok(pid(), integer(), integer()) -> integer().
await_htok(Tg, Slice, Rem) ->
    W = case (Rem < Slice) of
        true -> Rem;
        false -> Slice
    end,
    Got = receive
        {htokval, T0} -> T0
    after W ->
        -1
    end,
    case (Got >= 0) of
        true -> Got;
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> -1;
            false -> case al_truthy(a___acr_rt_pid_alive(Tg)) of
                true -> await_htok(
                    Tg,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 500
                    end,
                    al_wrap((Rem - W))
                );
                false -> receive
                    {htokval, T0_1} -> T0_1
                after 0 ->
                    -1
                end
            end
        end
    end.

%% Allocate the next monotonic correlation token for health registry h, or -1 immediately if stopped.
% local
% !caps: !actors
% -spec next_health_tok(grpchealth()) -> integer().
next_health_tok(H) ->
    Tg = grpchealth_tok_gen(H),
    case (not al_truthy(a___acr_rt_pid_alive(Tg))) of
        true -> -1;
        false ->
            Me = self(),
            (Tg ! {htoknext, Me}),
            await_htok(Tg, 25, 2000)
    end.

%% Wait up to rem-ms for HealthAck(tok), fast-failing if hp dies mid-request (zero leaked monitors).
% local
% !caps: !actors
% -spec await_health_ack(pid(), integer(), integer(), integer()) -> boolean().
await_health_ack(Hp, Tok, Slice, Rem) ->
    W = case (Rem < Slice) of
        true -> Rem;
        false -> Slice
    end,
    Got = receive
        {healthack, T0, Ok} when (T0 =:= Tok) -> al_cons(true, Ok)
    after W ->
        [nil]
    end,
    case al_truthy(al_car(Got)) of
        true -> al_cdr(Got);
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> nil;
            false -> case al_truthy(a___acr_rt_pid_alive(Hp)) of
                true -> await_health_ack(
                    Hp,
                    Tok,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 500
                    end,
                    al_wrap((Rem - W))
                );
                false -> receive
                    {healthack, T0_1, Ok_1} when (T0_1 =:= Tok) -> Ok_1
                after 0 ->
                    nil
                end
            end
        end
    end.

%% Wait up to rem-ms for HealthVal(tok), fast-failing if hp dies mid-request (zero leaked monitors).
% local
% !caps: !actors
% -spec await_health_val(pid(), integer(), integer(), integer()) -> healthlookupres().
await_health_val(Hp, Tok, Slice, Rem) ->
    W = case (Rem < Slice) of
        true -> Rem;
        false -> Slice
    end,
    Got = receive
        {healthval, T0, Found, St} when (T0 =:= Tok) -> al_cons(true, case al_truthy(Found) of
    true -> {healthfound, St};
    false -> {healthnotfound}
end)
    after W ->
        al_cons(nil, {healthunavailable})
    end,
    case al_truthy(al_car(Got)) of
        true -> al_cdr(Got);
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> {healthunavailable};
            false -> case al_truthy(a___acr_rt_pid_alive(Hp)) of
                true -> await_health_val(
                    Hp,
                    Tok,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 500
                    end,
                    al_wrap((Rem - W))
                );
                false -> receive
                    {healthval, T0_1, Found_1, St_1} when (T0_1 =:= Tok) -> case al_truthy(Found_1) of
                        true -> {healthfound, St_1};
                        false -> {healthnotfound}
                    end
                after 0 ->
                    {healthunavailable}
                end
            end
        end
    end.

%% Registry actor loop owning the service -> ServingStatus map.
% local
% !caps: !actors
% -spec health_actor_loop(#{string() => integer()}) -> atom().
health_actor_loop(Tab) ->
    receive
        {healthset, Tok, Svc, St, ReplyTo} -> (ReplyTo ! {healthack, Tok, true}),
        health_actor_loop(al_put(Tab, Svc, St));
        {healthdel, Tok_1, Svc_1, ReplyTo_1} -> (ReplyTo_1 ! {healthack, Tok_1, true}),
        health_actor_loop(maps:remove(Svc_1, Tab));
        {healthlookup, Tok_2, Svc_2, ReplyTo_2} -> case maps:is_key(Svc_2, Tab) of
            true -> (ReplyTo_2 ! {healthval, Tok_2, true, maps:get(Svc_2, Tab, nil)});
            false -> (ReplyTo_2 ! {healthval, Tok_2, nil, 3})
        end,
        health_actor_loop(Tab);
        {healthstop, Tok_3, ReplyTo_3} -> (ReplyTo_3 ! {healthack, Tok_3, true}),
        stopped
    end.

%% Create a new actor-backed health registry with overall server health ("") set to SERVING.
% !caps: !actors
% -spec grpc_health_new() -> grpchealth().
grpc_health_new() ->
    P = spawn(fun() -> health_actor_loop(al_put(#{}, "", 1)) end),
    Tg = spawn(fun() -> al_apply(fun() -> erlang:monitor(process, P),
    htok_loop(1, P) end, nil) end),
    make_grpchealth(P, Tg).

%% Set the serving status for service ("" for overall server health); returns t on acknowledgement.
% !caps: !actors
% -spec grpc_health_set(grpchealth(), string(), integer()) -> boolean().
grpc_health_set(H, Service, Status) ->
    Hp = grpchealth_pid(H),
    case (not al_truthy(a___acr_rt_pid_alive(Hp))) of
        true -> nil;
        false ->
            Me = self(),
            Tok = next_health_tok(H),
            case (Tok < 0) of
                true -> nil;
                false ->
                    (Hp ! {healthset, Tok, Service, Status, Me}),
                    await_health_ack(Hp, Tok, 25, 5000)
            end
    end.

%% Remove service from the health registry (subsequent checks report unknown service).
% !caps: !actors
% -spec grpc_health_del(grpchealth(), string()) -> boolean().
grpc_health_del(H, Service) ->
    Hp = grpchealth_pid(H),
    case (not al_truthy(a___acr_rt_pid_alive(Hp))) of
        true -> nil;
        false ->
            Me = self(),
            Tok = next_health_tok(H),
            case (Tok < 0) of
                true -> nil;
                false ->
                    (Hp ! {healthdel, Tok, Service, Me}),
                    await_health_ack(Hp, Tok, 25, 5000)
            end
    end.

%% Look up service status with correlation token, distinguishing absent from timeout/unavailable.
% local
% !caps: !actors
% -spec health_lookup(grpchealth(), string()) -> healthlookupres().
health_lookup(H, Service) ->
    Hp = grpchealth_pid(H),
    case (not al_truthy(a___acr_rt_pid_alive(Hp))) of
        true -> {healthunavailable};
        false ->
            Me = self(),
            Tok = next_health_tok(H),
            case (Tok < 0) of
                true -> {healthunavailable};
                false ->
                    (Hp ! {healthlookup, Tok, Service, Me}),
                    await_health_val(Hp, Tok, 25, 5000)
            end
    end.

%% Query the current ServingStatus for service (returns SERVICE_UNKNOWN if absent, UNKNOWN if unavailable).
% !caps: !actors
% -spec grpc_health_get(grpchealth(), string()) -> integer().
grpc_health_get(H, Service) ->
    case health_lookup(H, Service) of
        {healthfound, St} -> St;
        {healthnotfound} -> 3;
        {healthunavailable} -> 0;
        _ -> nil
    end.

%% Stop the token generator actor synchronously if still alive, consuming its DOWN notice.
% local
% !caps: !actors
% -spec stop_htok(pid()) -> boolean().
stop_htok(Tg) ->
    case (not al_truthy(a___acr_rt_pid_alive(Tg))) of
        true -> true;
        false ->
            erlang:monitor(process, Tg),
            (Tg ! {htokstop}),
            receive
                [down, P, _] when (P =:= Tg) -> true
            after 2000 ->
                nil
            end
    end.

%% Stop the health registry actor cleanly and idempotently, consuming all DOWN notices with zero stale mail.
% !caps: !actors
% -spec grpc_health_stop(grpchealth()) -> boolean().
grpc_health_stop(H) ->
    Me = self(),
    Hp = grpchealth_pid(H),
    Tg = grpchealth_tok_gen(H),
    case (not al_truthy(a___acr_rt_pid_alive(Hp))) of
        true ->
            stop_htok(Tg),
            true;
        false ->
            Tok0 = next_health_tok(H),
            Tok = case (Tok0 < 0) of
                true -> 0;
                false -> Tok0
            end,
            erlang:monitor(process, Hp),
            (Hp ! {healthstop, Tok, Me}),
            Ok = receive
                {healthack, T0, Ok0} when (T0 =:= Tok) -> receive
                    [down, P, _] when (P =:= Hp) -> true
                after 5000 ->
                    nil
                end,
                Ok0;
                [down, P_1, _] when (P_1 =:= Hp) -> true
            after 5000 ->
                nil
            end,
            stop_htok(Tg),
            Ok
    end.

%% Mount /grpc.health.v1.Health/Check onto routes backed by health registry h.
% !caps: (!actors !e)
% -spec grpc_health_mount(acr_grpc:grpcroutesof(), grpchealth()) -> acr_grpc:grpcroutesof().
grpc_health_mount(Routes, H) ->
    Result_1 = acr_grpc:grpc_route_unary(
        Routes,
        "grpc.health.v1.Health",
        "Check",
        fun(Req, _Md) -> case grpc_health_decode_req(Req) of
                _ -> acr_grpc:grpc_error(acr_grpc:grpc_invalid_argument(), e);
                _ -> case health_lookup(H, svc) of
                    {healthfound, St} -> acr_grpc:grpc_ok(grpc_health_encode_resp(St));
                    {healthnotfound} -> acr_grpc:grpc_error(acr_grpc:grpc_not_found(), ("unknown service: " ++ safe_echo_service(svc)));
                    {healthunavailable} -> acr_grpc:grpc_error(acr_grpc:grpc_unavailable(), "health registry unavailable");
                    _ -> nil
                end;
                _ -> nil
            end end
    ),
    al_assert(al_truthy(a__bangactors('!e')), "ensures"),
    Result_1.

%% Call /grpc.health.v1.Health/Check for service on client c with timeout-ms.
%% Maps GRPC-NOT-FOUND cleanly to GRPC-HEALTH-SERVICE-UNKNOWN in serving-status.
% !caps: (!io !actors)
% -spec grpc_health_check(acr_grpc:grpcclient(), string(), integer()) -> grpchealthcheckres().
grpc_health_check(C, Service, TimeoutMs) ->
    Resp = acr_grpc:grpc_call(
        C,
        "grpc.health.v1.Health",
        "Check",
        grpc_health_encode_req(Service),
        #{},
        TimeoutMs
    ),
    Gst = acr_grpc:grpcresponse_status(Resp),
    Gmsg = acr_grpc:grpcresponse_message(Resp),
    case (Gst =:= acr_grpc:grpc_not_found()) of
        true -> make_grpchealthcheckres(Gst, 3, Gmsg);
        false -> case (not (Gst =:= 0)) of
            true -> make_grpchealthcheckres(Gst, 0, Gmsg);
            false -> case grpc_health_decode_resp(acr_grpc:grpcresponse_payload(Resp)) of
                _ -> make_grpchealthcheckres(0, st, "");
                _ -> make_grpchealthcheckres(acr_grpc:grpc_internal(), 0, e);
                _ -> nil
            end
        end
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

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

