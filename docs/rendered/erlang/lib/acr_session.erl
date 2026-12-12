% [Alien pure view (erlang) | 40 fns, 13 structs | 30 effectful]
% effects: spawn=5
-module(acr_session).
-export([session_spawn_bounded/2, session_spawn/1, session_call/2, session_send/2, session_recv/1, session_select/2, session_offer/1, session_close/1, bounded_chan_new/2, bounded_chan_send/2, bounded_chan_recv/1, bounded_chan_close/1, protocol_dual/1, protocol_compatible_p/2, protocol_deadlock_free_p/3]).
-export_type([replychan/1]).

%% In-band terminal result for an abandoned, crashed or closed session.
-record(sessionclosed, {reason}).

%% A success wrapper distinguishes even a nil payload from abandonment.
-record(sessionreply, {value}).

%% The accepted arm of an external choice.
-record(offer, {right}).

%% The two wire types are fixed together so data receives infer the payload
%% from the endpoint, not from an unrelated caller-chosen return annotation.
%% gate is an endpoint-local sentinel actor retired synchronously the instant
%% this endpoint consumes its peer's terminal DOWN, cleanly separating an
%% already-consumed DOWN from one still in flight in rt_acr_reap_actor.
-record(sessionpeer, {local, remote, remote_id, capacity, gate}).

%% An actor-local SPSC writer backed by a monitored credit and handoff coordinator.
-record(boundedchan, {owner, ctrl, capacity}).

%% The read capability belongs to the private consumer worker.
-record(boundedreceiver, {reader, ctrl, batch}).

%% Result of a reply or receive, including peer failure.
%% -type sessionresult(A) :: sessionreply(A) | sessionclosed().

%% Per-call wire envelope. The fresh worker pid is the correlation key.
%% -type replyframe(A) :: {sessionanswer, pid(), sessionresult(A)}.

%% A private-to-the-call, typed destination for the worker's single reply.
-type replychan(_A) :: pid().

%% Wire protocol for a credited binary conversation (excluding runtime DOWN notices).
%% -type sessionwire(A) :: {sessiondata, pid(), A} | {select, pid(), boolean()} | {sessionack, pid(), integer()} | {sessionpending, pid(), integer()} | {sessionpeerdown, pid(), atom()}.

%% The private consumer inbox holds only credited data, EOF, producer abort, and local batch count.
%% -type boundedframe(A) :: {boundeditem, A} | {boundedend} | {boundedabort, atom()} | {boundedpending, integer()}.

%% Single-shot acknowledgement from the coordinator to the producer, also used once as its start-up notice.
%% -type chanreply() :: {chanack, pid(), boolean() | sessionclosed()}.

%% Pending producer payload parked at the coordinator while credits == 0 (supports nil payloads).
%% -type pendingsend(A) :: {nopendingsend} | {haspendingsend, A}.

%% Messages delivered to the per-channel credit and atomic handoff coordinator.
%% -type chanctrlmsg(A) :: {chansendreq, pid(), A} | {chanclosereq, pid()} | {chancredit, pid(), integer()} | {chandrained, pid()}.

%% Finite graph node. Payload labels are application-level type names;
%% choice edge order is significant (left then right).
%% -type protocolstep() :: {protocolend} | {protocolsend, atom(), integer()} | {protocolrecv, atom(), integer()} | {protocoloffer, integer(), integer()} | {protocolselect, integer(), integer()}.

%% Node zero is the initial state; edges are zero-based indices, including back edges.
%% -type protocol() :: list(protocolstep()).

% module acr_session

make_sessionclosed(Reason) -> #sessionclosed{reason = Reason}.
sessionclosed_p(X) -> is_record(X, sessionclosed).
sessionclosed_reason(#sessionclosed{reason = Val}) -> Val.
sessionclosed_with_reason(Rec, Val) -> Rec#sessionclosed{reason = Val}.

make_sessionreply(Value) -> #sessionreply{value = Value}.
sessionreply_p(X) -> is_record(X, sessionreply).
sessionreply_value(#sessionreply{value = Val}) -> Val.
sessionreply_with_value(Rec, Val) -> Rec#sessionreply{value = Val}.

make_offer(Right) -> #offer{right = Right}.
offer_p(X) -> is_record(X, offer).
offer_right(#offer{right = Val}) -> Val.
offer_with_right(Rec, Val) -> Rec#offer{right = Val}.

make_sessionpeer(Local, Remote, RemoteId, Capacity, Gate) -> #sessionpeer{local = Local, remote = Remote, remote_id = RemoteId, capacity = Capacity, gate = Gate}.
sessionpeer_p(X) -> is_record(X, sessionpeer).
sessionpeer_local(#sessionpeer{local = Val}) -> Val.
sessionpeer_with_local(Rec, Val) -> Rec#sessionpeer{local = Val}.
sessionpeer_remote(#sessionpeer{remote = Val}) -> Val.
sessionpeer_with_remote(Rec, Val) -> Rec#sessionpeer{remote = Val}.
sessionpeer_remote_id(#sessionpeer{remote_id = Val}) -> Val.
sessionpeer_with_remote_id(Rec, Val) -> Rec#sessionpeer{remote_id = Val}.
sessionpeer_capacity(#sessionpeer{capacity = Val}) -> Val.
sessionpeer_with_capacity(Rec, Val) -> Rec#sessionpeer{capacity = Val}.
sessionpeer_gate(#sessionpeer{gate = Val}) -> Val.
sessionpeer_with_gate(Rec, Val) -> Rec#sessionpeer{gate = Val}.

%% Endpoint-local sentinel actor: exits on 'close (when its owning endpoint consumes
%% peer DOWN) or when its owner exits, leaving zero leaked actors or stale mail.
% local
% !caps: !actors
% -spec session_gate_loop(pid()) -> boolean().
session_gate_loop(Owner) ->
    receive
        close -> true;
        [down, From, _] when (From =:= Owner) -> true
    end.

%% Spawn a sentinel gate actor bound to owner's lifetime.
% local
% !caps: !actors
% -spec session_spawn_gate(pid()) -> pid().
session_spawn_gate(Owner) ->
    spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Owner),
    session_gate_loop(Owner) end, nil) end).

%% Discard any unread mail in an exiting worker's private mailbox before retiring its gate
%% so ALIEN_ACR_MAX_MBOX=4 always has headroom for the gate's DOWN notice.
% local
% !caps: !actors
% -spec session_drain_all() -> boolean().
session_drain_all() ->
    receive
        _ -> session_drain_all()
    after 0 ->
        true
    end.

%% Synchronously retire gate and consume its DOWN so (__acr_rt_pid_alive gate) is guaranteed
%% nil before returning and zero stale notices or live-actor slots remain.
% local
% !caps: !actors
% -spec session_retire_gate(pid()) -> boolean().
session_retire_gate(Gate) ->
    case (not al_truthy(a___acr_rt_pid_alive(Gate))) of
        true -> true;
        false ->
            erlang:monitor(process, Gate),
            (Gate ! close),
            await_down(Gate),
            true
    end.

%% Start a local typed worker with an explicit per-lane credit window.
%% Each endpoint monitors its peer; call session-close or receive DOWN to finish cleanly.
% !caps: (!actors !e)
% -spec session_spawn_bounded(integer(), fun((sessionpeer(Outgoing, Incoming)) -> Ignored)) -> sessionpeer(Incoming, Outgoing).
session_spawn_bounded(Capacity, Worker) ->
    case (Capacity =< 0) of
        true -> error("session-spawn-bounded: capacity must be positive");
        false ->
            OwnerId = self(),
            Owner = self(),
            OwnerGate = session_spawn_gate(OwnerId),
            RawPeer = spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Owner),
    Local = self(),
    LocalId = self(),
    PeerGate = session_spawn_gate(LocalId),
    (Local ! {sessionack, OwnerId, Capacity}),
    Worker(make_sessionpeer(Local, Owner, OwnerId, Capacity, PeerGate)),
    session_drain_all(),
    session_retire_gate(PeerGate) end, nil) end),
            PeerId = RawPeer,
            Peer = RawPeer,
            erlang:monitor(process, Peer),
            (Owner ! {sessionack, PeerId, Capacity}),
            make_sessionpeer(Owner, Peer, PeerId, Capacity, OwnerGate)
    end.

%% Start a local typed worker with a default credit window of 2 per lane
%% (safe under ALIEN_ACR_MAX_MBOX=4).
% !caps: (!actors !e)
% -spec session_spawn(fun((sessionpeer(Outgoing, Incoming)) -> Ignored)) -> sessionpeer(Incoming, Outgoing).
session_spawn(Worker) ->
    session_spawn_bounded(2, Worker).

%% Consume the worker's terminal notification so successful calls leave no DOWN behind.
% local
% !caps: !actors
% -spec await_down(pid()) -> atom().
await_down(Peer) ->
    receive
        [down, From, Reason] when (From =:= Peer) -> Reason
    end.

%% Run a call in a fresh, gated worker. Returning nil abandons the reply;
%% returning a result publishes it once, before the worker exits. Crashes
%% and normal abandonment need no timeout or cooperation from the worker.
% !caps: (!actors !e)
% -spec session_call(fun((Req) -> sessionresult(Res) | nil), Req) -> sessionresult(Res).
session_call(Handler, Request) ->
    ReplyTo = self(),
    Worker = spawn(fun() -> al_apply(fun() -> erlang:monitor(process, ReplyTo),
    receive
        start -> Result = Handler(Request),
        case (Result =:= nil orelse Result =:= []) of
            true -> nil;
            false -> (ReplyTo ! {sessionanswer, self(), Result})
        end;
        [down, From, _] when (From =:= ReplyTo) -> nil
    end end, nil) end),
    erlang:monitor(process, Worker),
    (Worker ! start),
    receive
        {sessionanswer, From_1, Result_1} when (From_1 =:= Worker) -> await_down(Worker),
        Result_1;
        [down, From_2, Reason] when (From_2 =:= Worker) -> make_sessionclosed(Reason)
    end.

%% Drain any queued credit acks and local pending credit counters from peer without blocking.
% local
% !caps: !actors
% -spec session_drain_acks(pid()) -> boolean().
session_drain_acks(Peer) ->
    receive
        {sessionack, From, _} when (From =:= Peer) -> session_drain_acks(Peer);
        {sessionpending, From_1, _} when (From_1 =:= Peer) -> session_drain_acks(Peer)
    after 0 ->
        true
    end.

%% Pop any local unacknowledged receive count for peer without blocking.
% local
% !caps: !actors
% -spec session_pop_pending(pid()) -> integer().
session_pop_pending(Peer) ->
    receive
        {sessionpending, From, Count} when (From =:= Peer) -> Count
    after 0 ->
        0
    end.

%% Batch returned credits by the lane capacity so at most one SessionAck is ever in flight per lane
%% and endpoint mailbox occupancy never exceeds capacity + 2 (so capacity 2 fits ALIEN_ACR_MAX_MBOX=4).
% local
% !caps: !actors
% -spec session_return_credit(pid(), pid(), pid(), integer()) -> boolean().
session_return_credit(Owner, Peer, PeerId, Cap) ->
    case (Cap =< 1) of
        true ->
            (Peer ! {sessionack, self(), 1}),
            true;
        false ->
            N = al_wrap((session_pop_pending(Peer) + 1)),
            case (N >= Cap) of
                true ->
                    (Peer ! {sessionack, self(), N}),
                    true;
                false ->
                    (Owner ! {sessionpending, PeerId, N}),
                    true
            end
    end.

%% Spend one outgoing credit before sending a frame; record peer DOWN if observed, and fail
%% immediately if this endpoint's gate is already retired (peer DOWN already consumed).
% local
% !caps: !actors
% -spec session_spend(sessionpeer(A, B)) -> boolean().
session_spend(Endpoint) ->
    Owner = sessionpeer_local(Endpoint),
    Peer = sessionpeer_remote(Endpoint),
    Gate = sessionpeer_gate(Endpoint),
    case ((not (self() =:= Owner)) orelse (not al_truthy(a___acr_rt_pid_alive(Gate)))) of
        true -> nil;
        false ->
            Dead = receive
                {sessionpeerdown, From, Reason} when (From =:= Peer) -> (Owner ! {sessionpeerdown, From, Reason}),
                true;
                [down, From_1, Reason_1] when (From_1 =:= Peer) -> session_drain_acks(Peer),
                (Owner ! {sessionpeerdown, From_1, Reason_1}),
                true
            after 0 ->
                nil
            end,
            case al_truthy(Dead) of
                true -> nil;
                false ->
                    receive
                        {sessionack, From_2, Count} when (From_2 =:= Peer) -> case (Count > 1) of
                            true -> (Owner ! {sessionack, From_2, al_wrap((Count - 1))});
                            false -> nil
                        end,
                        true;
                        {sessionpeerdown, From_3, Reason_2} when (From_3 =:= Peer) -> (Owner ! {sessionpeerdown, From_3, Reason_2}),
                        nil;
                        [down, From_4, Reason_3] when (From_4 =:= Peer) -> session_drain_acks(Peer),
                        (Owner ! {sessionpeerdown, From_4, Reason_3}),
                        nil
                    end
            end
    end.

%% Send a credited typed data step to the peer in a local session.
% !caps: !actors
% -spec session_send(sessionpeer(A, B), B) -> boolean().
session_send(Endpoint, Value) ->
    case al_truthy(session_spend(Endpoint)) of
        true ->
            (sessionpeer_remote(Endpoint) ! {sessiondata, self(), Value}),
            true;
        false -> nil
    end.

%% Receive the next frame from a monitored peer, returning batched credit. A choice
%% in a data step is an error, rather than a message to skip past.
% !caps: !actors
% -spec session_recv(sessionpeer(A, B)) -> sessionresult(A).
session_recv(Endpoint) ->
    Owner = sessionpeer_local(Endpoint),
    Peer = sessionpeer_remote(Endpoint),
    PeerId = sessionpeer_remote_id(Endpoint),
    Cap = sessionpeer_capacity(Endpoint),
    Gate = sessionpeer_gate(Endpoint),
    case (not (self() =:= Owner)) of
        true -> make_sessionclosed('not-owner');
        false -> case (not al_truthy(a___acr_rt_pid_alive(Gate))) of
            true -> make_sessionclosed(closed);
            false -> receive
                {sessiondata, From, Value} when (From =:= Peer) -> session_return_credit(Owner, Peer, PeerId, Cap),
                make_sessionreply(Value);
                {select, From_1, _} when (From_1 =:= Peer) -> session_return_credit(Owner, Peer, PeerId, Cap),
                make_sessionclosed(protocol);
                {sessionpeerdown, From_2, Reason} when (From_2 =:= Peer) -> session_drain_acks(Peer),
                session_retire_gate(Gate),
                make_sessionclosed(Reason);
                [down, From_3, Reason_1] when (From_3 =:= Peer) -> session_drain_acks(Peer),
                session_retire_gate(Gate),
                make_sessionclosed(Reason_1)
            end
        end
    end.

%% Choose the next branch (nil left, t right) for both session participants.
% !caps: !actors
% -spec session_select(sessionpeer(A, B), boolean()) -> boolean().
session_select(Endpoint, Right) ->
    case al_truthy(session_spend(Endpoint)) of
        true ->
            (sessionpeer_remote(Endpoint) ! {select, self(), Right}),
            true;
        false -> nil
    end.

%% Accept the peer's choice, returning batched credit, or report a wrong step or peer exit.
% !caps: !actors
% -spec session_offer(sessionpeer(A, B)) -> offer() | sessionclosed().
session_offer(Endpoint) ->
    Owner = sessionpeer_local(Endpoint),
    Peer = sessionpeer_remote(Endpoint),
    PeerId = sessionpeer_remote_id(Endpoint),
    Cap = sessionpeer_capacity(Endpoint),
    Gate = sessionpeer_gate(Endpoint),
    case (not (self() =:= Owner)) of
        true -> make_sessionclosed('not-owner');
        false -> case (not al_truthy(a___acr_rt_pid_alive(Gate))) of
            true -> make_sessionclosed(closed);
            false -> receive
                {select, From, Right} when (From =:= Peer) -> session_return_credit(Owner, Peer, PeerId, Cap),
                make_offer(Right);
                {sessiondata, From_1, _} when (From_1 =:= Peer) -> session_return_credit(Owner, Peer, PeerId, Cap),
                make_sessionclosed(protocol);
                {sessionpeerdown, From_2, Reason} when (From_2 =:= Peer) -> session_drain_acks(Peer),
                session_retire_gate(Gate),
                make_sessionclosed(Reason);
                [down, From_3, Reason_1] when (From_3 =:= Peer) -> session_drain_acks(Peer),
                session_retire_gate(Gate),
                make_sessionclosed(Reason_1)
            end
        end
    end.

%% Drain remaining peer frames and credits until the peer's terminal DOWN arrives,
%% then retire the endpoint gate so subsequent calls return SessionClosed 'closed immediately.
% local
% !caps: !actors
% -spec session_join_peer(pid(), pid()) -> boolean() | sessionclosed().
session_join_peer(Peer, Gate) ->
    receive
        {sessionpeerdown, From, Reason} when (From =:= Peer) -> session_drain_acks(Peer),
        session_retire_gate(Gate),
        case (Reason =:= normal) of
            true -> true;
            false -> make_sessionclosed(Reason)
        end;
        [down, From_1, Reason_1] when (From_1 =:= Peer) -> session_drain_acks(Peer),
        session_retire_gate(Gate),
        case (Reason_1 =:= normal) of
            true -> true;
            false -> make_sessionclosed(Reason_1)
        end;
        {sessionack, From_2, _} when (From_2 =:= Peer) -> session_join_peer(Peer, Gate);
        {sessionpending, From_3, _} when (From_3 =:= Peer) -> session_join_peer(Peer, Gate);
        {sessiondata, From_4, _} when (From_4 =:= Peer) -> session_join_peer(Peer, Gate);
        {select, From_5, _} when (From_5 =:= Peer) -> session_join_peer(Peer, Gate)
    end.

%% Finish a local session cleanly when the owner ends on send/select, draining
%% remaining credits and consuming the peer's DOWN notice with zero stale messages.
% !caps: !actors
% -spec session_close(sessionpeer(A, B)) -> boolean() | sessionclosed().
session_close(Endpoint) ->
    Peer = sessionpeer_remote(Endpoint),
    Gate = sessionpeer_gate(Endpoint),
    case (not (self() =:= sessionpeer_local(Endpoint))) of
        true -> make_sessionclosed('not-owner');
        false -> case (not al_truthy(a___acr_rt_pid_alive(Gate))) of
            true -> make_sessionclosed(closed);
            false -> session_join_peer(Peer, Gate)
        end
    end.

make_boundedchan(Owner, Ctrl, Capacity) -> #boundedchan{owner = Owner, ctrl = Ctrl, capacity = Capacity}.
boundedchan_p(X) -> is_record(X, boundedchan).
boundedchan_owner(#boundedchan{owner = Val}) -> Val.
boundedchan_with_owner(Rec, Val) -> Rec#boundedchan{owner = Val}.
boundedchan_ctrl(#boundedchan{ctrl = Val}) -> Val.
boundedchan_with_ctrl(Rec, Val) -> Rec#boundedchan{ctrl = Val}.
boundedchan_capacity(#boundedchan{capacity = Val}) -> Val.
boundedchan_with_capacity(Rec, Val) -> Rec#boundedchan{capacity = Val}.

make_boundedreceiver(Reader, Ctrl, Batch) -> #boundedreceiver{reader = Reader, ctrl = Ctrl, batch = Batch}.
boundedreceiver_p(X) -> is_record(X, boundedreceiver).
boundedreceiver_reader(#boundedreceiver{reader = Val}) -> Val.
boundedreceiver_with_reader(Rec, Val) -> Rec#boundedreceiver{reader = Val}.
boundedreceiver_ctrl(#boundedreceiver{ctrl = Val}) -> Val.
boundedreceiver_with_ctrl(Rec, Val) -> Rec#boundedreceiver{ctrl = Val}.
boundedreceiver_batch(#boundedreceiver{batch = Val}) -> Val.
boundedreceiver_with_batch(Rec, Val) -> Rec#boundedreceiver{batch = Val}.

%% Return t iff the coordinator holds an unacknowledged producer send waiting for credit.
% local
% -spec pending_send_p(pendingsend(A)) -> boolean().
pending_send_p(Ps) ->
    case Ps of
        {haspendingsend, _} -> true;
        {nopendingsend} -> nil;
        _ -> nil
    end.

%% After the producer exits without completing EOF, wait until a free slot is guaranteed (via credit
%% return if sent is nil), deliver BoundedAbort once, and exit once the consumer exits.
% local
% !caps: !actors
% -spec chan_ctrl_owner_dead(pid(), atom(), boolean()) -> boolean().
chan_ctrl_owner_dead(Worker, Reason, Sent) ->
    receive
        {chancredit, From, _} when (From =:= Worker) -> case al_truthy(Sent) of
            true -> chan_ctrl_owner_dead(Worker, Reason, true);
            false ->
                (Worker ! {boundedabort, Reason}),
                chan_ctrl_owner_dead(Worker, Reason, true)
        end;
        {chandrained, From_1} when (From_1 =:= Worker) -> chan_ctrl_owner_dead(Worker, Reason, true);
        [down, From_2, _] when (From_2 =:= Worker) -> true
    end.

%% After the consumer dies before close, answer further sends immediately with SessionClosed;
%% answer the producer's close the same way and exit, or exit once the producer terminates.
% local
% !caps: !actors
% -spec chan_ctrl_dead(pid(), atom()) -> boolean().
chan_ctrl_dead(Owner, Reason) ->
    receive
        {chansendreq, Reply, _} -> (Reply ! {chanack, self(), make_sessionclosed(Reason)}),
        chan_ctrl_dead(Owner, Reason);
        {chanclosereq, Reply_1} -> (Reply_1 ! {chanack, self(), make_sessionclosed(Reason)}),
        true;
        {chancredit, _, _} -> chan_ctrl_dead(Owner, Reason);
        {chandrained, _} -> chan_ctrl_dead(Owner, Reason);
        [down, From, _] when (From =:= Owner) -> true
    end.

%% Wait for consumer exit after BoundedEnd has already been delivered atomically by the coordinator, then
%% answer the close and exit. If the producer dies first, the consumer already has BoundedEnd and exits cleanly.
% local
% !caps: !actors
% -spec chan_ctrl_joining(pid(), pid(), boolean()) -> boolean().
chan_ctrl_joining(Owner, Worker, Drained) ->
    receive
        {chancredit, From, _} when (From =:= Worker) -> chan_ctrl_joining(Owner, Worker, Drained);
        {chandrained, From_1} when (From_1 =:= Worker) -> chan_ctrl_joining(Owner, Worker, true);
        [down, From_2, Reason] when (From_2 =:= Worker) -> case (al_truthy(Drained) andalso (Reason =:= normal)) of
            true -> (Owner ! {chanack, self(), true});
            false -> (Owner ! {chanack, self(), make_sessionclosed(Reason)})
        end,
        true;
        [down, From_3, _] when (From_3 =:= Owner) -> true
    end.

%% Receive the next control or lifecycle event for the bounded channel coordinator.
% local
% !caps: !actors
% -spec chan_ctrl_recv(pid(), pid(), integer(), pendingsend(A), boolean()) -> boolean().
chan_ctrl_recv(Owner, Worker, Credits, PendingSend, WaitingClose) ->
    receive
        {chansendreq, Reply, Value} -> case (Credits > 0) of
            true ->
                (Worker ! {boundeditem, Value}),
                (Reply ! {chanack, self(), true}),
                chan_ctrl_loop(Owner, Worker, al_wrap((Credits - 1)), {nopendingsend}, nil);
            false -> chan_ctrl_loop(Owner, Worker, Credits, {haspendingsend, Value}, nil)
        end;
        {chanclosereq, _Reply} -> case (Credits > 0) of
            true ->
                (Worker ! {boundedend}),
                chan_ctrl_joining(Owner, Worker, nil);
            false -> chan_ctrl_loop(Owner, Worker, Credits, {nopendingsend}, true)
        end;
        {chancredit, From, Count} when (From =:= Worker) -> chan_ctrl_loop(Owner, Worker, al_wrap((Credits + Count)), PendingSend, WaitingClose);
        [down, From_1, Reason] when (From_1 =:= Worker) -> case al_truthy(WaitingClose) of
            true -> (Owner ! {chanack, self(), make_sessionclosed(Reason)}),
            true;
            false -> case al_truthy(pending_send_p(PendingSend)) of
                true -> (Owner ! {chanack, self(), make_sessionclosed(Reason)}),
                chan_ctrl_dead(Owner, Reason);
                false -> chan_ctrl_dead(Owner, Reason)
            end
        end;
        [down, From_2, Reason_1] when (From_2 =:= Owner) -> case (Credits > 0) of
            true ->
                (Worker ! {boundedabort, Reason_1}),
                chan_ctrl_owner_dead(Worker, Reason_1, true);
            false -> chan_ctrl_owner_dead(Worker, Reason_1, nil)
        end
    end.

%% Coordinate bounded channel credits and atomic frame/EOF handoff so credits never leak when a
%% producer raises or dies, consumer mailboxes never exceed capacity, and neither side is orphaned.
% local
% !caps: !actors
% -spec chan_ctrl_loop(pid(), pid(), integer(), pendingsend(A), boolean()) -> boolean().
chan_ctrl_loop(Owner, Worker, Credits, PendingSend, WaitingClose) ->
    case PendingSend of
        {haspendingsend, Value} -> case (Credits > 0) of
            true ->
                (Worker ! {boundeditem, Value}),
                (Owner ! {chanack, self(), true}),
                chan_ctrl_loop(Owner, Worker, al_wrap((Credits - 1)), {nopendingsend}, nil);
            false -> chan_ctrl_recv(Owner, Worker, Credits, PendingSend, nil)
        end;
        {nopendingsend} -> case (al_truthy(WaitingClose) andalso (Credits > 0)) of
            true ->
                (Worker ! {boundedend}),
                chan_ctrl_joining(Owner, Worker, nil);
            false -> chan_ctrl_recv(Owner, Worker, Credits, PendingSend, WaitingClose)
        end;
        _ -> nil
    end.

%% Start a credit coordinator that spawns and monitors the private consumer itself and then reports ready, so
%% neither actor can be orphaned: a producer that dies at any point leaves the coordinator to abort the consumer,
%% and a failed consumer spawn ends the coordinator, which this call raises as an error. Consumer credit returns
%% are batched at ceil(capacity/2) so at most 2 credit messages can be in flight, preserving mailbox headroom
%% for DOWN even when capacity == ALIEN_ACR_MAX_MBOX.
% !caps: (!actors !e)
% -spec bounded_chan_new(integer(), fun((boundedreceiver(A)) -> Ignored)) -> boundedchan(A).
bounded_chan_new(Capacity, Consume) ->
    case (Capacity =< 0) of
        true -> error("bounded-chan-new: capacity must be positive");
        false ->
            Owner = self(),
            Batch = al_wrap((al_wrap(al_div(Capacity, 2)) + (Capacity band 1))),
            Ctrl = spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Owner),
    Me = self(),
    RawWorker = spawn(fun() -> al_apply(fun() -> Reader = self(),
    Consume(make_boundedreceiver(Reader, Me, Batch)) end, nil) end),
    Worker = RawWorker,
    erlang:monitor(process, Worker),
    (Owner ! {chanack, self(), true}),
    chan_ctrl_loop(Owner, Worker, Capacity, {nopendingsend}, nil) end, nil) end),
            erlang:monitor(process, Ctrl),
            receive
                {chanack, From, _} when (From =:= Ctrl) -> make_boundedchan(Owner, Ctrl, Capacity);
                [down, From_1, Reason] when (From_1 =:= Ctrl) -> error(("bounded-chan-new: coordinator exited before start: " ++ al_str(Reason)))
            end
    end.

%% Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p).
%% Calls (self) so stock -O2 leaf inlining never eliminates the direct call site.
% local
% !caps: !actors
% -spec a___acr_rt_pid_alive(pid()) -> boolean().
a___acr_rt_pid_alive(P) ->
    _S = self(),
    case (P =:= _S) of
        true -> true;
        false -> is_pid(P)
    end.

%% Answer an operation on a coordinator that has exited. A finished close already consumed its DOWN; the DOWN
%% of a coordinator that crashed or was killed is consumed here once it has arrived, reporting its reason.
% local
% !caps: !actors
% -spec chan_exited_result(pid()) -> sessionclosed().
chan_exited_result(Ctrl) ->
    receive
        [down, From, Reason] when (From =:= Ctrl) -> make_sessionclosed(Reason)
    after 0 ->
        make_sessionclosed(closed)
    end.

%% Atomically enqueue an item through the coordinator, blocking only when no credit is available.
%% Sends after SessionClosed or after close return SessionClosed immediately without blocking.
% !caps: !actors
% -spec bounded_chan_send(boundedchan(A), A) -> boolean() | sessionclosed().
bounded_chan_send(Ch, Value) ->
    Owner = boundedchan_owner(Ch),
    Ctrl = boundedchan_ctrl(Ch),
    case (not (self() =:= Owner)) of
        true -> make_sessionclosed('not-owner');
        false -> case (not al_truthy(a___acr_rt_pid_alive(Ctrl))) of
            true -> chan_exited_result(Ctrl);
            false -> (Ctrl ! {chansendreq, Owner, Value}),
            receive
                {chanack, From, Result} when (From =:= Ctrl) -> Result;
                [down, From_1, Reason] when (From_1 =:= Ctrl) -> make_sessionclosed(Reason)
            end
        end
    end.

%% Pop any local batched credit count without blocking.
% local
% !caps: !actors
% -spec bounded_pop_pending() -> integer().
bounded_pop_pending() ->
    receive
        {boundedpending, Count} -> Count
    after 0 ->
        0
    end.

%% Consume the next item in FIFO order, batching credit returns so at most
%% two credit messages can be in flight at once. EOF and producer abort are final.
% !caps: !actors
% -spec bounded_chan_recv(boundedreceiver(A)) -> sessionresult(A).
bounded_chan_recv(Receiver) ->
    Reader = boundedreceiver_reader(Receiver),
    Ctrl = boundedreceiver_ctrl(Receiver),
    Batch = boundedreceiver_batch(Receiver),
    case (not (self() =:= Reader)) of
        true -> make_sessionclosed('not-owner');
        false ->
            receive
                {boundeditem, Value} -> case (Batch =< 1) of
                    true -> (Ctrl ! {chancredit, self(), 1});
                    false ->
                        N = al_wrap((bounded_pop_pending() + 1)),
                        case (N >= Batch) of
                            true -> (Ctrl ! {chancredit, self(), N});
                            false -> (Reader ! {boundedpending, N})
                        end
                end,
                make_sessionreply(Value);
                {boundedend} -> bounded_pop_pending(),
                (Ctrl ! {chandrained, self()}),
                make_sessionclosed(closed);
                {boundedabort, Reason} -> bounded_pop_pending(),
                make_sessionclosed(Reason)
            end
    end.

%% Atomically send credited EOF through the coordinator, join the consumer, and consume the coordinator's
%% DOWN, so a finished close leaves no actor behind even in a long-lived producer. Closes or sends after
%% close or SessionClosed return SessionClosed immediately without blocking.
% !caps: !actors
% -spec bounded_chan_close(boundedchan(A)) -> boolean() | sessionclosed().
bounded_chan_close(Ch) ->
    Owner = boundedchan_owner(Ch),
    Ctrl = boundedchan_ctrl(Ch),
    case (not (self() =:= Owner)) of
        true -> make_sessionclosed('not-owner');
        false -> case (not al_truthy(a___acr_rt_pid_alive(Ctrl))) of
            true -> chan_exited_result(Ctrl);
            false -> (Ctrl ! {chanclosereq, Owner}),
            receive
                {chanack, From, Res} when (From =:= Ctrl) -> await_down(Ctrl),
                Res;
                [down, From_1, Reason] when (From_1 =:= Ctrl) -> make_sessionclosed(Reason)
            end
        end
    end.

%% Swap node directions without changing the graph topology or labels.
% local
% -spec dual_step(protocolstep()) -> protocolstep().
dual_step(Step) ->
    case Step of
        {protocolend} -> Step;
        {protocolsend, Label, Next} -> {protocolrecv, Label, Next};
        {protocolrecv, Label_1, Next_1} -> {protocolsend, Label_1, Next_1};
        {protocoloffer, Left, Right} -> {protocolselect, Left, Right};
        {protocolselect, Left_1, Right_1} -> {protocoloffer, Left_1, Right_1};
        _ -> nil
    end.

%% Build the vector of dual nodes in original index order without apply-arity limits.
% local
% -spec dual_nodes(protocol(), integer(), integer(), protocol()) -> protocol().
dual_nodes(P, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> dual_nodes(P, al_wrap((I + 1)), N, al_put(Acc, I, dual_step(al_at(P, I))))
    end.

%% Construct the dual finite automaton, leaving malformed edges for validation.
% -spec protocol_dual(protocol()) -> protocol().
protocol_dual(P) ->
    dual_nodes(P, 0, al_len(P), P).

%% Check that a state reference is valid before indexing.
% local
% -spec valid_index(integer(), integer()) -> boolean().
valid_index(I, N) ->
    ((I >= 0) andalso (I < N)).

%% Reject malformed edges, even in unreachable states.
% local
% -spec valid_nodes(protocol(), integer(), integer()) -> boolean().
valid_nodes(P, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            case al_truthy(case al_at(P, I) of
                {protocolend} -> true;
                {protocolsend, _, Next} -> valid_index(Next, N);
                {protocolrecv, _, Next_1} -> valid_index(Next_1, N);
                {protocoloffer, L, R} -> case al_truthy(valid_index(L, N)) of true -> valid_index(R, N); false -> nil end;
                {protocolselect, L_1, R_1} -> case al_truthy(valid_index(L_1, N)) of true -> valid_index(R_1, N); false -> nil end;
                _ -> nil
            end) of
                true ->
                    valid_nodes(P, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Compare one pair of node heads and enqueue their continuations.
%% Nil is an empty worklist, not a mismatch, so mismatch uses a symbol.
% local
% -spec dual_edges(protocolstep(), protocolstep(), list({integer(), integer()})) -> atom() | list({integer(), integer()}).
dual_edges(A, B, Todo) ->
    case al_cons(A, B) of
        [{protocolend} | {protocolend}] -> Todo;
        [{protocolsend, L, N} | {protocolrecv, R, M}] -> case (L =:= R) of
            true -> al_cons(al_cons(N, M), Todo);
            false -> mismatch
        end;
        [{protocolrecv, L_1, N_1} | {protocolsend, R_1, M_1}] -> case (L_1 =:= R_1) of
            true -> al_cons(al_cons(N_1, M_1), Todo);
            false -> mismatch
        end;
        [{protocoloffer, L_2, R_2} | {protocolselect, M_2, N_2}] -> [al_cons(L_2, M_2) | al_cons(al_cons(R_2, N_2), Todo)];
        [{protocolselect, L_3, R_3} | {protocoloffer, M_3, N_3}] -> [al_cons(L_3, M_3) | al_cons(al_cons(R_3, N_3), Todo)];
        _ -> mismatch
    end.

%% Explore the product only once per pair; cycles and different node numbering are allowed.
% local
% -spec dual_work(protocol(), protocol(), list({integer(), integer()}), #{integer() => #{integer() => boolean()}}) -> boolean().
dual_work(A, B, Todo, Seen) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> true;
        false ->
            Edge = al_car(Todo),
            I = al_car(Edge),
            J = al_cdr(Edge),
            Row = al_map_get_or(Seen, I, #{}),
            case maps:is_key(J, Row) of
                true -> dual_work(A, B, al_cdr(Todo), Seen);
                false ->
                    Next = dual_edges(al_at(A, I), al_at(B, J), al_cdr(Todo)),
                    case is_atom(Next) of
                        true -> nil;
                        false -> dual_work(A, B, Next, al_put(Seen, I, al_put(Row, J, true)))
                    end
            end
    end.

%% Validate both graphs and check exact duality at their initial states.
% -spec protocol_compatible_p(protocol(), protocol()) -> boolean().
protocol_compatible_p(A, B) ->
    Na = al_len(A),
    Nb = al_len(B),
    case (Na > 0) of
        true ->
            case (Nb > 0) of
                true ->
                    case al_truthy(valid_nodes(A, 0, Na)) of
                        true ->
                            case al_truthy(valid_nodes(B, 0, Nb)) of
                                true ->
                                    dual_work(A, B, [al_cons(0, 0)], #{});
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Exact duals with positive credit capacity can step until end under credited
%% session lanes (session-spawn-bounded). This checks descriptors, not callbacks.
% -spec protocol_deadlock_free_p(protocol(), protocol(), integer()) -> boolean().
protocol_deadlock_free_p(A, B, Capacity) ->
    case (Capacity > 0) of true -> protocol_compatible_p(A, B); false -> nil end.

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

