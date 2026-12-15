% [Alien pure view (erlang) | 112 fns, 16 structs | 64 effectful]
% effects: spawn=3
-module(acr_observer).
-export([obs_json_escape/1, obs_html_escape/1, observer_default_opts/0, observer_port/1, observer_ws_port/1, observer_kill_token/1, observer_pid/1, observer_start_opts_with_token/3, observer_start_opts/2, observer_start/1, observer_stop/1, observer_register/5, observer_unregister/2, observer_record_metric/4, observer_record_event/6, observer_processes/1, observer_process_info/2, observer_summary/1, observer_internals/1, observer_register_supervisor/8, observer_unregister_supervisor/2, observer_record_restart/3, observer_tree/1, observer_events/1]).
-export_type([obspidkey/0]).

%% Configuration options for an ACR observer instance.
%% allow-kill defaults to nil (fail-closed) so POST /api/kill is disabled unless explicitly opted in.
-record(obsopts, {event_cap, allow_kill, node_name, ws_enabled, read_timeout_ms}).

%% Snapshot record for a tracked actor in the observer registry.
-record(obsprocess, {id, pid, name, status, role, tags, msg_count, latency_us, registered_ms, exited_ms, exit_reason}).

%% Single trace or lifecycle event stored in the bounded ring buffer.
-record(obsevent, {seq, ts_ms, kind, pid_id, name, detail, latency_us}).

%% Aggregate runtime telemetry returned by observer-summary and GET /api/summary.
-record(obssummary, {live, dead, crashes, total_registered, total_messages, total_events, event_count, event_cap, uptime_ms, throughput_per_sec, supervisors, ws_clients}).

%% Tracked supervisor node in the application topology tree.
-record(obssupnode, {id, pid, name, strategy, parent_id, children, restarts, health}).

%% Internal queue and monitor-table telemetry for verifying bounded memory invariants.
-record(obsinternals, {dead_queue_len, sup_dead_count, sup_dead_queue_len, monitored_count}).

%% Running observer instance handle returned by observer-start / observer-start-opts. router is the
%% stable, crash-free forwarder that owns the engine supervisor and always targets the live engine.
-record(observer, {router, http_port, ws_port, http_srv, ws_srv, opts, kill_token}).

%% Fixed-capacity ring buffer storing at most cap latest events keyed by (seq - 1) mod cap.
-record(eventring, {cap, next_seq, slots}).

%% Result of evicting or compacting dead process records from the bounded dead-actor FIFO queue.
-record(deadqueue, {procs, p2id, head, tail, count, q_len}).

%% Result of evicting or compacting dead supervisor records from the bounded supervisor FIFO queue.
-record(supdeadqueue, {sups, sp2id, head, tail, count, q_len}).

%% Internal mutable-by-recursion state owned exclusively by the observer engine actor.
-record(obsstate, {start_ns, opts, http_port, my_node, next_id, next_sup_id, procs, pid_to_id, monitored, dead_head, dead_tail, dead_count, dead_q_len, max_dead, sups, sup_pid_to_id, sup_dead_head, sup_dead_tail, sup_dead_count, sup_dead_q_len, max_dead_sups, ring, total_messages, crashes, ws_subs}).

%% Canonical string identity "#<pid:<node>.<local>>" for observed actors and supervisors.
-type obspidkey() :: string().

%% Control messages sent from the observer engine to a typed per-target watch/kill proxy actor.
%% -type obsproxycmd() :: {obsproxyarm, pid()} | {obsproxykill} | {obsproxystop}.

%% One-shot readiness ack sent by a newly spawned proxy once its monitor on target is installed.
%% -type obsproxyack() :: {obsproxyready, pid()}.

%% Messages sent from the observer engine to a per-client WebSocket pusher actor.
%% -type wssubcmd() :: {wspushjson, string()} | {wssubstop}.

%% Messages accepted by the observer engine actor through its router (each RPC carries a unique
%% correlation ref). ObsEngineUp, ObsGetEngine and ObsRouterStop are answered by the router itself.
%% -type obscmd() :: {obssethttpport, pid(), integer(), integer()} | {obsgethttpport, pid(), integer()} | {obsreg, pid(), integer(), obspidkey(), pid(), string(), string(), list(string())} | {obsunreg, pid(), integer(), obspidkey()} | {obsmetric, pid(), integer(), obspidkey(), integer(), integer()} | {obsrecordevent, pid(), integer(), string(), integer(), string(), string(), integer()} | {obsgetprocesses, pid(), integer()} | {obsgetprocessinfo, pid(), integer(), obspidkey()} | {obsgetsummary, pid(), integer()} | {obsgetinternals, pid(), integer()} | {obsregsup, pid(), integer(), obspidkey(), pid(), string(), string(), integer(), list(integer()), integer(), string()} | {obsunregsup, pid(), integer(), obspidkey()} | {obsrecordrestart, pid(), integer(), integer(), string()} | {obsgettree, pid(), integer()} | {obsgetevents, pid(), integer()} | {obsgetsnapshotjson, pid(), integer()} | {obsgetsummaryjson, pid(), integer()} | {obsgetprocessesjson, pid(), integer()} | {obsgettreejson, pid(), integer()} | {obsgeteventsjson, pid(), integer()} | {obskillbyid, pid(), integer(), integer(), string()} | {obswsattach, pid(), integer(), pid()} | {obswsack, pid()} | {obswsdetach, pid()} | {obsshutdown, pid(), integer()} | {obsengineup, pid()} | {obspushhttpport, integer()} | {obstargetdown, obspidkey(), atom()} | {obsgetengine, pid(), integer()} | {obsrouterstop, pid(), integer()}.

%% Correlated replies sent back from the observer engine actor to callers.
%% -type obsreply() :: {obsack, integer(), boolean()} | {obsidreply, integer(), integer()} | {obsprocessesreply, integer(), list(obsprocess())} | {obsprocinforeply, integer(), obsprocess() | nil} | {obssummaryreply, integer(), obssummary()} | {obsinternalsreply, integer(), obsinternals()} | {obstreereply, integer(), list(obssupnode())} | {obseventsreply, integer(), list(obsevent())} | {obsjsonreply, integer(), string()} | {obskillreply, integer(), integer(), string()} | {obsenginereply, integer(), pid()}.

% module acr_observer

make_obsopts(EventCap, AllowKill, NodeName, WsEnabled, ReadTimeoutMs) -> #obsopts{event_cap = EventCap, allow_kill = AllowKill, node_name = NodeName, ws_enabled = WsEnabled, read_timeout_ms = ReadTimeoutMs}.
obsopts_p(X) -> is_record(X, obsopts).
obsopts_event_cap(#obsopts{event_cap = Val}) -> Val.
obsopts_with_event_cap(Rec, Val) -> Rec#obsopts{event_cap = Val}.
obsopts_allow_kill(#obsopts{allow_kill = Val}) -> Val.
obsopts_with_allow_kill(Rec, Val) -> Rec#obsopts{allow_kill = Val}.
obsopts_node_name(#obsopts{node_name = Val}) -> Val.
obsopts_with_node_name(Rec, Val) -> Rec#obsopts{node_name = Val}.
obsopts_ws_enabled(#obsopts{ws_enabled = Val}) -> Val.
obsopts_with_ws_enabled(Rec, Val) -> Rec#obsopts{ws_enabled = Val}.
obsopts_read_timeout_ms(#obsopts{read_timeout_ms = Val}) -> Val.
obsopts_with_read_timeout_ms(Rec, Val) -> Rec#obsopts{read_timeout_ms = Val}.

make_obsprocess(Id, Pid, Name, Status, Role, Tags, MsgCount, LatencyUs, RegisteredMs, ExitedMs, ExitReason) -> #obsprocess{id = Id, pid = Pid, name = Name, status = Status, role = Role, tags = Tags, msg_count = MsgCount, latency_us = LatencyUs, registered_ms = RegisteredMs, exited_ms = ExitedMs, exit_reason = ExitReason}.
obsprocess_p(X) -> is_record(X, obsprocess).
obsprocess_id(#obsprocess{id = Val}) -> Val.
obsprocess_with_id(Rec, Val) -> Rec#obsprocess{id = Val}.
obsprocess_pid(#obsprocess{pid = Val}) -> Val.
obsprocess_with_pid(Rec, Val) -> Rec#obsprocess{pid = Val}.
obsprocess_name(#obsprocess{name = Val}) -> Val.
obsprocess_with_name(Rec, Val) -> Rec#obsprocess{name = Val}.
obsprocess_status(#obsprocess{status = Val}) -> Val.
obsprocess_with_status(Rec, Val) -> Rec#obsprocess{status = Val}.
obsprocess_role(#obsprocess{role = Val}) -> Val.
obsprocess_with_role(Rec, Val) -> Rec#obsprocess{role = Val}.
obsprocess_tags(#obsprocess{tags = Val}) -> Val.
obsprocess_with_tags(Rec, Val) -> Rec#obsprocess{tags = Val}.
obsprocess_msg_count(#obsprocess{msg_count = Val}) -> Val.
obsprocess_with_msg_count(Rec, Val) -> Rec#obsprocess{msg_count = Val}.
obsprocess_latency_us(#obsprocess{latency_us = Val}) -> Val.
obsprocess_with_latency_us(Rec, Val) -> Rec#obsprocess{latency_us = Val}.
obsprocess_registered_ms(#obsprocess{registered_ms = Val}) -> Val.
obsprocess_with_registered_ms(Rec, Val) -> Rec#obsprocess{registered_ms = Val}.
obsprocess_exited_ms(#obsprocess{exited_ms = Val}) -> Val.
obsprocess_with_exited_ms(Rec, Val) -> Rec#obsprocess{exited_ms = Val}.
obsprocess_exit_reason(#obsprocess{exit_reason = Val}) -> Val.
obsprocess_with_exit_reason(Rec, Val) -> Rec#obsprocess{exit_reason = Val}.

make_obsevent(Seq, TsMs, Kind, PidId, Name, Detail, LatencyUs) -> #obsevent{seq = Seq, ts_ms = TsMs, kind = Kind, pid_id = PidId, name = Name, detail = Detail, latency_us = LatencyUs}.
obsevent_p(X) -> is_record(X, obsevent).
obsevent_seq(#obsevent{seq = Val}) -> Val.
obsevent_with_seq(Rec, Val) -> Rec#obsevent{seq = Val}.
obsevent_ts_ms(#obsevent{ts_ms = Val}) -> Val.
obsevent_with_ts_ms(Rec, Val) -> Rec#obsevent{ts_ms = Val}.
obsevent_kind(#obsevent{kind = Val}) -> Val.
obsevent_with_kind(Rec, Val) -> Rec#obsevent{kind = Val}.
obsevent_pid_id(#obsevent{pid_id = Val}) -> Val.
obsevent_with_pid_id(Rec, Val) -> Rec#obsevent{pid_id = Val}.
obsevent_name(#obsevent{name = Val}) -> Val.
obsevent_with_name(Rec, Val) -> Rec#obsevent{name = Val}.
obsevent_detail(#obsevent{detail = Val}) -> Val.
obsevent_with_detail(Rec, Val) -> Rec#obsevent{detail = Val}.
obsevent_latency_us(#obsevent{latency_us = Val}) -> Val.
obsevent_with_latency_us(Rec, Val) -> Rec#obsevent{latency_us = Val}.

make_obssummary(Live, Dead, Crashes, TotalRegistered, TotalMessages, TotalEvents, EventCount, EventCap, UptimeMs, ThroughputPerSec, Supervisors, WsClients) -> #obssummary{live = Live, dead = Dead, crashes = Crashes, total_registered = TotalRegistered, total_messages = TotalMessages, total_events = TotalEvents, event_count = EventCount, event_cap = EventCap, uptime_ms = UptimeMs, throughput_per_sec = ThroughputPerSec, supervisors = Supervisors, ws_clients = WsClients}.
obssummary_p(X) -> is_record(X, obssummary).
obssummary_live(#obssummary{live = Val}) -> Val.
obssummary_with_live(Rec, Val) -> Rec#obssummary{live = Val}.
obssummary_dead(#obssummary{dead = Val}) -> Val.
obssummary_with_dead(Rec, Val) -> Rec#obssummary{dead = Val}.
obssummary_crashes(#obssummary{crashes = Val}) -> Val.
obssummary_with_crashes(Rec, Val) -> Rec#obssummary{crashes = Val}.
obssummary_total_registered(#obssummary{total_registered = Val}) -> Val.
obssummary_with_total_registered(Rec, Val) -> Rec#obssummary{total_registered = Val}.
obssummary_total_messages(#obssummary{total_messages = Val}) -> Val.
obssummary_with_total_messages(Rec, Val) -> Rec#obssummary{total_messages = Val}.
obssummary_total_events(#obssummary{total_events = Val}) -> Val.
obssummary_with_total_events(Rec, Val) -> Rec#obssummary{total_events = Val}.
obssummary_event_count(#obssummary{event_count = Val}) -> Val.
obssummary_with_event_count(Rec, Val) -> Rec#obssummary{event_count = Val}.
obssummary_event_cap(#obssummary{event_cap = Val}) -> Val.
obssummary_with_event_cap(Rec, Val) -> Rec#obssummary{event_cap = Val}.
obssummary_uptime_ms(#obssummary{uptime_ms = Val}) -> Val.
obssummary_with_uptime_ms(Rec, Val) -> Rec#obssummary{uptime_ms = Val}.
obssummary_throughput_per_sec(#obssummary{throughput_per_sec = Val}) -> Val.
obssummary_with_throughput_per_sec(Rec, Val) -> Rec#obssummary{throughput_per_sec = Val}.
obssummary_supervisors(#obssummary{supervisors = Val}) -> Val.
obssummary_with_supervisors(Rec, Val) -> Rec#obssummary{supervisors = Val}.
obssummary_ws_clients(#obssummary{ws_clients = Val}) -> Val.
obssummary_with_ws_clients(Rec, Val) -> Rec#obssummary{ws_clients = Val}.

make_obssupnode(Id, Pid, Name, Strategy, ParentId, Children, Restarts, Health) -> #obssupnode{id = Id, pid = Pid, name = Name, strategy = Strategy, parent_id = ParentId, children = Children, restarts = Restarts, health = Health}.
obssupnode_p(X) -> is_record(X, obssupnode).
obssupnode_id(#obssupnode{id = Val}) -> Val.
obssupnode_with_id(Rec, Val) -> Rec#obssupnode{id = Val}.
obssupnode_pid(#obssupnode{pid = Val}) -> Val.
obssupnode_with_pid(Rec, Val) -> Rec#obssupnode{pid = Val}.
obssupnode_name(#obssupnode{name = Val}) -> Val.
obssupnode_with_name(Rec, Val) -> Rec#obssupnode{name = Val}.
obssupnode_strategy(#obssupnode{strategy = Val}) -> Val.
obssupnode_with_strategy(Rec, Val) -> Rec#obssupnode{strategy = Val}.
obssupnode_parent_id(#obssupnode{parent_id = Val}) -> Val.
obssupnode_with_parent_id(Rec, Val) -> Rec#obssupnode{parent_id = Val}.
obssupnode_children(#obssupnode{children = Val}) -> Val.
obssupnode_with_children(Rec, Val) -> Rec#obssupnode{children = Val}.
obssupnode_restarts(#obssupnode{restarts = Val}) -> Val.
obssupnode_with_restarts(Rec, Val) -> Rec#obssupnode{restarts = Val}.
obssupnode_health(#obssupnode{health = Val}) -> Val.
obssupnode_with_health(Rec, Val) -> Rec#obssupnode{health = Val}.

make_obsinternals(DeadQueueLen, SupDeadCount, SupDeadQueueLen, MonitoredCount) -> #obsinternals{dead_queue_len = DeadQueueLen, sup_dead_count = SupDeadCount, sup_dead_queue_len = SupDeadQueueLen, monitored_count = MonitoredCount}.
obsinternals_p(X) -> is_record(X, obsinternals).
obsinternals_dead_queue_len(#obsinternals{dead_queue_len = Val}) -> Val.
obsinternals_with_dead_queue_len(Rec, Val) -> Rec#obsinternals{dead_queue_len = Val}.
obsinternals_sup_dead_count(#obsinternals{sup_dead_count = Val}) -> Val.
obsinternals_with_sup_dead_count(Rec, Val) -> Rec#obsinternals{sup_dead_count = Val}.
obsinternals_sup_dead_queue_len(#obsinternals{sup_dead_queue_len = Val}) -> Val.
obsinternals_with_sup_dead_queue_len(Rec, Val) -> Rec#obsinternals{sup_dead_queue_len = Val}.
obsinternals_monitored_count(#obsinternals{monitored_count = Val}) -> Val.
obsinternals_with_monitored_count(Rec, Val) -> Rec#obsinternals{monitored_count = Val}.

make_observer(Router, HttpPort, WsPort, HttpSrv, WsSrv, Opts, KillToken) -> #observer{router = Router, http_port = HttpPort, ws_port = WsPort, http_srv = HttpSrv, ws_srv = WsSrv, opts = Opts, kill_token = KillToken}.
observer_p(X) -> is_record(X, observer).
observer_router(#observer{router = Val}) -> Val.
observer_with_router(Rec, Val) -> Rec#observer{router = Val}.
observer_http_port(#observer{http_port = Val}) -> Val.
observer_with_http_port(Rec, Val) -> Rec#observer{http_port = Val}.
observer_with_ws_port(Rec, Val) -> Rec#observer{ws_port = Val}.
observer_http_srv(#observer{http_srv = Val}) -> Val.
observer_with_http_srv(Rec, Val) -> Rec#observer{http_srv = Val}.
observer_ws_srv(#observer{ws_srv = Val}) -> Val.
observer_with_ws_srv(Rec, Val) -> Rec#observer{ws_srv = Val}.
observer_opts(#observer{opts = Val}) -> Val.
observer_with_opts(Rec, Val) -> Rec#observer{opts = Val}.
observer_with_kill_token(Rec, Val) -> Rec#observer{kill_token = Val}.

make_eventring(Cap, NextSeq, Slots) -> #eventring{cap = Cap, next_seq = NextSeq, slots = Slots}.
eventring_p(X) -> is_record(X, eventring).
eventring_cap(#eventring{cap = Val}) -> Val.
eventring_with_cap(Rec, Val) -> Rec#eventring{cap = Val}.
eventring_next_seq(#eventring{next_seq = Val}) -> Val.
eventring_with_next_seq(Rec, Val) -> Rec#eventring{next_seq = Val}.
eventring_slots(#eventring{slots = Val}) -> Val.
eventring_with_slots(Rec, Val) -> Rec#eventring{slots = Val}.

make_deadqueue(Procs, P2id, Head, Tail, Count, QLen) -> #deadqueue{procs = Procs, p2id = P2id, head = Head, tail = Tail, count = Count, q_len = QLen}.
deadqueue_p(X) -> is_record(X, deadqueue).
deadqueue_procs(#deadqueue{procs = Val}) -> Val.
deadqueue_with_procs(Rec, Val) -> Rec#deadqueue{procs = Val}.
deadqueue_p2id(#deadqueue{p2id = Val}) -> Val.
deadqueue_with_p2id(Rec, Val) -> Rec#deadqueue{p2id = Val}.
deadqueue_head(#deadqueue{head = Val}) -> Val.
deadqueue_with_head(Rec, Val) -> Rec#deadqueue{head = Val}.
deadqueue_tail(#deadqueue{tail = Val}) -> Val.
deadqueue_with_tail(Rec, Val) -> Rec#deadqueue{tail = Val}.
deadqueue_count(#deadqueue{count = Val}) -> Val.
deadqueue_with_count(Rec, Val) -> Rec#deadqueue{count = Val}.
deadqueue_q_len(#deadqueue{q_len = Val}) -> Val.
deadqueue_with_q_len(Rec, Val) -> Rec#deadqueue{q_len = Val}.

make_supdeadqueue(Sups, Sp2id, Head, Tail, Count, QLen) -> #supdeadqueue{sups = Sups, sp2id = Sp2id, head = Head, tail = Tail, count = Count, q_len = QLen}.
supdeadqueue_p(X) -> is_record(X, supdeadqueue).
supdeadqueue_sups(#supdeadqueue{sups = Val}) -> Val.
supdeadqueue_with_sups(Rec, Val) -> Rec#supdeadqueue{sups = Val}.
supdeadqueue_sp2id(#supdeadqueue{sp2id = Val}) -> Val.
supdeadqueue_with_sp2id(Rec, Val) -> Rec#supdeadqueue{sp2id = Val}.
supdeadqueue_head(#supdeadqueue{head = Val}) -> Val.
supdeadqueue_with_head(Rec, Val) -> Rec#supdeadqueue{head = Val}.
supdeadqueue_tail(#supdeadqueue{tail = Val}) -> Val.
supdeadqueue_with_tail(Rec, Val) -> Rec#supdeadqueue{tail = Val}.
supdeadqueue_count(#supdeadqueue{count = Val}) -> Val.
supdeadqueue_with_count(Rec, Val) -> Rec#supdeadqueue{count = Val}.
supdeadqueue_q_len(#supdeadqueue{q_len = Val}) -> Val.
supdeadqueue_with_q_len(Rec, Val) -> Rec#supdeadqueue{q_len = Val}.

make_obsstate(StartNs, Opts, HttpPort, MyNode, NextId, NextSupId, Procs, PidToId, Monitored, DeadHead, DeadTail, DeadCount, DeadQLen, MaxDead, Sups, SupPidToId, SupDeadHead, SupDeadTail, SupDeadCount, SupDeadQLen, MaxDeadSups, Ring, TotalMessages, Crashes, WsSubs) -> #obsstate{start_ns = StartNs, opts = Opts, http_port = HttpPort, my_node = MyNode, next_id = NextId, next_sup_id = NextSupId, procs = Procs, pid_to_id = PidToId, monitored = Monitored, dead_head = DeadHead, dead_tail = DeadTail, dead_count = DeadCount, dead_q_len = DeadQLen, max_dead = MaxDead, sups = Sups, sup_pid_to_id = SupPidToId, sup_dead_head = SupDeadHead, sup_dead_tail = SupDeadTail, sup_dead_count = SupDeadCount, sup_dead_q_len = SupDeadQLen, max_dead_sups = MaxDeadSups, ring = Ring, total_messages = TotalMessages, crashes = Crashes, ws_subs = WsSubs}.
obsstate_p(X) -> is_record(X, obsstate).
obsstate_start_ns(#obsstate{start_ns = Val}) -> Val.
obsstate_with_start_ns(Rec, Val) -> Rec#obsstate{start_ns = Val}.
obsstate_opts(#obsstate{opts = Val}) -> Val.
obsstate_with_opts(Rec, Val) -> Rec#obsstate{opts = Val}.
obsstate_http_port(#obsstate{http_port = Val}) -> Val.
obsstate_with_http_port(Rec, Val) -> Rec#obsstate{http_port = Val}.
obsstate_my_node(#obsstate{my_node = Val}) -> Val.
obsstate_with_my_node(Rec, Val) -> Rec#obsstate{my_node = Val}.
obsstate_next_id(#obsstate{next_id = Val}) -> Val.
obsstate_with_next_id(Rec, Val) -> Rec#obsstate{next_id = Val}.
obsstate_next_sup_id(#obsstate{next_sup_id = Val}) -> Val.
obsstate_with_next_sup_id(Rec, Val) -> Rec#obsstate{next_sup_id = Val}.
obsstate_procs(#obsstate{procs = Val}) -> Val.
obsstate_with_procs(Rec, Val) -> Rec#obsstate{procs = Val}.
obsstate_pid_to_id(#obsstate{pid_to_id = Val}) -> Val.
obsstate_with_pid_to_id(Rec, Val) -> Rec#obsstate{pid_to_id = Val}.
obsstate_monitored(#obsstate{monitored = Val}) -> Val.
obsstate_with_monitored(Rec, Val) -> Rec#obsstate{monitored = Val}.
obsstate_dead_head(#obsstate{dead_head = Val}) -> Val.
obsstate_with_dead_head(Rec, Val) -> Rec#obsstate{dead_head = Val}.
obsstate_dead_tail(#obsstate{dead_tail = Val}) -> Val.
obsstate_with_dead_tail(Rec, Val) -> Rec#obsstate{dead_tail = Val}.
obsstate_dead_count(#obsstate{dead_count = Val}) -> Val.
obsstate_with_dead_count(Rec, Val) -> Rec#obsstate{dead_count = Val}.
obsstate_dead_q_len(#obsstate{dead_q_len = Val}) -> Val.
obsstate_with_dead_q_len(Rec, Val) -> Rec#obsstate{dead_q_len = Val}.
obsstate_max_dead(#obsstate{max_dead = Val}) -> Val.
obsstate_with_max_dead(Rec, Val) -> Rec#obsstate{max_dead = Val}.
obsstate_sups(#obsstate{sups = Val}) -> Val.
obsstate_with_sups(Rec, Val) -> Rec#obsstate{sups = Val}.
obsstate_sup_pid_to_id(#obsstate{sup_pid_to_id = Val}) -> Val.
obsstate_with_sup_pid_to_id(Rec, Val) -> Rec#obsstate{sup_pid_to_id = Val}.
obsstate_sup_dead_head(#obsstate{sup_dead_head = Val}) -> Val.
obsstate_with_sup_dead_head(Rec, Val) -> Rec#obsstate{sup_dead_head = Val}.
obsstate_sup_dead_tail(#obsstate{sup_dead_tail = Val}) -> Val.
obsstate_with_sup_dead_tail(Rec, Val) -> Rec#obsstate{sup_dead_tail = Val}.
obsstate_sup_dead_count(#obsstate{sup_dead_count = Val}) -> Val.
obsstate_with_sup_dead_count(Rec, Val) -> Rec#obsstate{sup_dead_count = Val}.
obsstate_sup_dead_q_len(#obsstate{sup_dead_q_len = Val}) -> Val.
obsstate_with_sup_dead_q_len(Rec, Val) -> Rec#obsstate{sup_dead_q_len = Val}.
obsstate_max_dead_sups(#obsstate{max_dead_sups = Val}) -> Val.
obsstate_with_max_dead_sups(Rec, Val) -> Rec#obsstate{max_dead_sups = Val}.
obsstate_ring(#obsstate{ring = Val}) -> Val.
obsstate_with_ring(Rec, Val) -> Rec#obsstate{ring = Val}.
obsstate_total_messages(#obsstate{total_messages = Val}) -> Val.
obsstate_with_total_messages(Rec, Val) -> Rec#obsstate{total_messages = Val}.
obsstate_crashes(#obsstate{crashes = Val}) -> Val.
obsstate_with_crashes(Rec, Val) -> Rec#obsstate{crashes = Val}.
obsstate_ws_subs(#obsstate{ws_subs = Val}) -> Val.
obsstate_with_ws_subs(Rec, Val) -> Rec#obsstate{ws_subs = Val}.

%% Escape string s for safe embedding inside double-quoted RFC 8259 JSON strings.
% -spec obs_json_escape(string()) -> string().
obs_json_escape(S) ->
    json_escape_str(S).

%% Escape HTML metacharacters (&, <, >, ", ') to prevent XSS injection.
% -spec obs_html_escape(string()) -> string().
obs_html_escape(S) ->
    html_escape_str(S).

%% Join a list of strings with separator sep using O(n) tail recursion.
% local
% -spec join_str_loop(list(string()), string(), boolean(), list(string())) -> string().
join_str_loop(Xs, Sep, First, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            NextAcc = case al_truthy(First) of
                true -> al_cons(al_car(Xs), Acc);
                false -> [al_car(Xs) | al_cons(Sep, Acc)]
            end,
            join_str_loop(al_cdr(Xs), Sep, nil, NextAcc)
    end.

%% Join string list xs with separator sep.
% local
% -spec join_str(list(string()), string()) -> string().
join_str(Xs, Sep) ->
    join_str_loop(Xs, Sep, true, nil).

%% Format a symbol or fallback exit reason as a lowercase string.
% local
% -spec reason_to_str(atom()) -> string().
reason_to_str(R) ->
    case (R =:= normal) of
        true -> "normal";
        false -> case (R =:= error) of
            true -> "error";
            false -> case (R =:= noproc) of
                true -> "noproc";
                false -> case (R =:= kill) of
                    true -> "kill";
                    false -> case (R =:= killed) of
                        true -> "killed";
                        false -> case (R =:= shutdown) of
                            true -> "shutdown";
                            false -> al_str(R)
                        end
                    end
                end
            end
        end
    end.

%% Return non-negative elapsed milliseconds since start-ns using monotonic clock.
% local
% !caps: !io
% -spec elapsed_ms(integer()) -> integer().
elapsed_ms(StartNs) ->
    D = al_div((sys_time_ns() - StartNs), 1000000),
    case (D < 0) of
        true -> 0;
        false -> D
    end.

%% Generate a 32-character lowercase hexadecimal CSPRNG token (128 bits of entropy).
% local
% !caps: !fs-ro
% -spec generate_kill_token() -> string().
generate_kill_token() ->
    Raw = acr_ws:acr_ws_rand_bytes(16),
    bytes_to_hex(Raw).

%% Parse "#<pid:<node>.<local>>" into (node . local), or (-1 . -1) on unexpected format.
% local
% -spec parse_pid_parts(obspidkey()) -> {integer(), integer()}.
parse_pid_parts(S) ->
    N = al_len(S),
    case ((N < 10) orelse
        (not (al_sub(S, 0, 6) =:= "#<pid:")) orelse
        (not (al_at(S, al_wrap((N - 1))) =:= 62))) of
        true -> al_cons(-1, -1);
        false ->
            Dot = string_find(S, ".", 6),
            case ((Dot =< 6) orelse (Dot >= al_wrap((N - 1)))) of
                true -> al_cons(-1, -1);
                false ->
                    NodeId = parse_nonneg_i64(al_sub(S, 6, Dot)),
                    LocalId = parse_nonneg_i64(al_sub(S, al_wrap((Dot + 1)), al_wrap((N - 1)))),
                    case ((NodeId < 0) orelse (LocalId < 0)) of
                        true -> al_cons(-1, -1);
                        false -> al_cons(NodeId, LocalId)
                    end
            end
    end.

%% Create an empty bounded EventRing with capacity clamped to at least 1.
% local
% -spec make_empty_ring(integer()) -> eventring().
make_empty_ring(Cap) ->
    make_eventring(
        case (Cap < 1) of
            true -> 1;
            false -> Cap
        end,
        1,
        #{}
    ).

%% Push a new event into ring, overwriting the oldest slot once capacity is reached.
% local
% -spec ring_push(eventring(), integer(), string(), integer(), string(), string(), integer()) -> {eventring(), obsevent()}.
ring_push(Ring, TsMs, Kind, PidId, Name, Detail, LatencyUs) ->
    Cap = eventring_cap(Ring),
    Seq = eventring_next_seq(Ring),
    Slot = al_mod(al_wrap((Seq - 1)), Cap),
    Ev = make_obsevent(Seq, TsMs, Kind, PidId, Name, Detail, LatencyUs),
    NewSlots = al_put(eventring_slots(Ring), Slot, Ev),
    al_cons(make_eventring(Cap, al_wrap((Seq + 1)), NewSlots), Ev).

%% Collect retained ring events from seq cur up to end-seq in chronological order.
% local
% -spec ring_collect_loop(#{integer() => obsevent()}, integer(), integer(), integer(), list(obsevent())) -> list(obsevent()).
ring_collect_loop(Slots, Cap, Cur, EndSeq, Acc) ->
    case (Cur > EndSeq) of
        true -> lists:reverse(Acc);
        false ->
            Slot = al_mod(al_wrap((Cur - 1)), Cap),
            case maps:is_key(Slot, Slots) of
                true -> ring_collect_loop(Slots, Cap, al_wrap((Cur + 1)), EndSeq, al_cons(maps:get(Slot, Slots, nil), Acc));
                false -> ring_collect_loop(Slots, Cap, al_wrap((Cur + 1)), EndSeq, Acc)
            end
    end.

%% Return all retained events in chronological order (oldest retained to newest).
% local
% -spec ring_to_list(eventring()) -> list(obsevent()).
ring_to_list(Ring) ->
    Cap = eventring_cap(Ring),
    Total = al_wrap((eventring_next_seq(Ring) - 1)),
    Cnt = case (Total < Cap) of
        true -> Total;
        false -> Cap
    end,
    StartSeq = al_wrap((al_wrap((Total - Cnt)) + 1)),
    case (Cnt =< 0) of
        true -> nil;
        false -> ring_collect_loop(eventring_slots(Ring), Cap, StartSeq, Total, nil)
    end.

%% Return the current number of events stored in ring (<= cap).
% local
% -spec ring_count(eventring()) -> integer().
ring_count(Ring) ->
    Total = al_wrap((eventring_next_seq(Ring) - 1)),
    Cap = eventring_cap(Ring),
    case (Total < Cap) of
        true -> Total;
        false -> Cap
    end.

%% Filter dead-queue IDs to only those still retained as non-alive in procs, preserving FIFO order.
% local
% -spec filter_live_dead_ids(#{integer() => obsprocess()}, list(integer()), list(integer()), integer()) -> {list(integer()), integer()}.
filter_live_dead_ids(Procs, Xs, Acc, Cnt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Cnt);
        false -> Id = al_car(Xs),
        case (maps:is_key(Id, Procs) andalso (not (obsprocess_status(maps:get(Id, Procs, nil)) =:= alive))) of
            true -> filter_live_dead_ids(Procs, al_cdr(Xs), al_cons(Id, Acc), al_wrap((Cnt + 1)));
            false -> filter_live_dead_ids(Procs, al_cdr(Xs), Acc, Cnt)
        end
    end.

%% Compact dead-queue FIFO lists when stale unregistered IDs exceed 2 * max-dead or dead-count reaches 0.
% local
% -spec compact_dead_queue(#{integer() => obsprocess()}, #{obspidkey() => integer()}, list(integer()), list(integer()), integer(), integer(), integer()) -> deadqueue().
compact_dead_queue(Procs, P2id, Head, Tail, Cnt, QLen, MaxDead) ->
    case (Cnt =< 0) of
        true -> make_deadqueue(Procs, P2id, nil, nil, 0, 0);
        false -> case (QLen =< al_wrap((2 * MaxDead))) of
            true -> make_deadqueue(Procs, P2id, Head, Tail, Cnt, QLen);
            false -> Ordered = (Head ++ lists:reverse(Tail)),
            Kept = filter_live_dead_ids(Procs, Ordered, nil, 0),
            make_deadqueue(Procs, P2id, al_car(Kept), nil, al_cdr(Kept), al_cdr(Kept))
        end
    end.

%% Evict oldest dead process records from the FIFO dead queue until dead-count <= max-dead, then compact.
% local
% -spec evict_dead_loop(#{integer() => obsprocess()}, #{obspidkey() => integer()}, list(integer()), list(integer()), integer(), integer(), integer()) -> deadqueue().
evict_dead_loop(Procs, P2id, Head, Tail, Cnt, QLen, MaxDead) ->
    case (Cnt =< MaxDead) of
        true -> compact_dead_queue(Procs, P2id, Head, Tail, Cnt, QLen, MaxDead);
        false -> case (not (Head =:= nil orelse Head =:= [])) of
            true -> Id = al_car(Head),
            Rest = al_cdr(Head),
            Q1 = case (QLen > 0) of
                true -> al_wrap((QLen - 1));
                false -> 0
            end,
            case (maps:is_key(Id, Procs) andalso (not (obsprocess_status(maps:get(Id, Procs, nil)) =:= alive))) of
                true ->
                    P = maps:get(Id, Procs, nil),
                    Pid = obsprocess_pid(P),
                    Procs1 = maps:remove(Id, Procs),
                    P2id1 = case (maps:is_key(Pid, P2id) andalso (maps:get(Pid, P2id, nil) =:= Id)) of
                        true -> maps:remove(Pid, P2id);
                        false -> P2id
                    end,
                    evict_dead_loop(Procs1, P2id1, Rest, Tail, al_wrap((Cnt - 1)), Q1, MaxDead);
                false -> evict_dead_loop(Procs, P2id, Rest, Tail, Cnt, Q1, MaxDead)
            end;
            false -> case (not (Tail =:= nil orelse Tail =:= [])) of
                true -> evict_dead_loop(Procs, P2id, lists:reverse(Tail), nil, Cnt, QLen, MaxDead);
                false -> make_deadqueue(Procs, P2id, nil, nil, 0, 0)
            end
        end
    end.

%% Filter supervisor dead-queue IDs to only those still retained as "dead" in sups, preserving FIFO order.
% local
% -spec filter_live_dead_sup_ids(#{integer() => obssupnode()}, list(integer()), list(integer()), integer()) -> {list(integer()), integer()}.
filter_live_dead_sup_ids(Sups, Xs, Acc, Cnt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Cnt);
        false -> Sid = al_car(Xs),
        case (maps:is_key(Sid, Sups) andalso (obssupnode_health(maps:get(Sid, Sups, nil)) =:= "dead")) of
            true -> filter_live_dead_sup_ids(Sups, al_cdr(Xs), al_cons(Sid, Acc), al_wrap((Cnt + 1)));
            false -> filter_live_dead_sup_ids(Sups, al_cdr(Xs), Acc, Cnt)
        end
    end.

%% Compact dead-supervisor FIFO lists when stale unregistered IDs exceed 2 * max-dead-sups or count reaches 0.
% local
% -spec compact_dead_sup_queue(#{integer() => obssupnode()}, #{obspidkey() => integer()}, list(integer()), list(integer()), integer(), integer(), integer()) -> supdeadqueue().
compact_dead_sup_queue(Sups, Sp2id, Head, Tail, Cnt, QLen, MaxDead) ->
    case (Cnt =< 0) of
        true -> make_supdeadqueue(Sups, Sp2id, nil, nil, 0, 0);
        false -> case (QLen =< al_wrap((2 * MaxDead))) of
            true -> make_supdeadqueue(Sups, Sp2id, Head, Tail, Cnt, QLen);
            false -> Ordered = (Head ++ lists:reverse(Tail)),
            Kept = filter_live_dead_sup_ids(Sups, Ordered, nil, 0),
            make_supdeadqueue(Sups, Sp2id, al_car(Kept), nil, al_cdr(Kept), al_cdr(Kept))
        end
    end.

%% Evict oldest dead supervisor records from the FIFO dead queue until sup-dead-count <= max-dead-sups.
% local
% -spec evict_dead_sups_loop(#{integer() => obssupnode()}, #{obspidkey() => integer()}, list(integer()), list(integer()), integer(), integer(), integer()) -> supdeadqueue().
evict_dead_sups_loop(Sups, Sp2id, Head, Tail, Cnt, QLen, MaxDead) ->
    case (Cnt =< MaxDead) of
        true -> compact_dead_sup_queue(Sups, Sp2id, Head, Tail, Cnt, QLen, MaxDead);
        false -> case (not (Head =:= nil orelse Head =:= [])) of
            true -> Sid = al_car(Head),
            Rest = al_cdr(Head),
            Q1 = case (QLen > 0) of
                true -> al_wrap((QLen - 1));
                false -> 0
            end,
            case (maps:is_key(Sid, Sups) andalso (obssupnode_health(maps:get(Sid, Sups, nil)) =:= "dead")) of
                true ->
                    Sn = maps:get(Sid, Sups, nil),
                    Spid = obssupnode_pid(Sn),
                    Sups1 = maps:remove(Sid, Sups),
                    Sp2id1 = case (maps:is_key(Spid, Sp2id) andalso (maps:get(Spid, Sp2id, nil) =:= Sid)) of
                        true -> maps:remove(Spid, Sp2id);
                        false -> Sp2id
                    end,
                    evict_dead_sups_loop(Sups1, Sp2id1, Rest, Tail, al_wrap((Cnt - 1)), Q1, MaxDead);
                false -> evict_dead_sups_loop(Sups, Sp2id, Rest, Tail, Cnt, Q1, MaxDead)
            end;
            false -> case (not (Tail =:= nil orelse Tail =:= [])) of
                true -> evict_dead_sups_loop(Sups, Sp2id, lists:reverse(Tail), nil, Cnt, QLen, MaxDead);
                false -> make_supdeadqueue(Sups, Sp2id, nil, nil, 0, 0)
            end
        end
    end.

%% Split a list of i64 keys into two halves for tail-recursive merge sort.
% local
% -spec split_i64_list(list(integer()), list(integer()), list(integer())) -> {list(integer()), list(integer())}.
split_i64_list(Xs, A, B) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(A, B);
        false -> split_i64_list(al_cdr(Xs), B, al_cons(al_car(Xs), A))
    end.

%% Merge two ascending lists of i64 into ascending order using tail recursion.
% local
% -spec merge_i64_lists(list(integer()), list(integer()), list(integer())) -> list(integer()).
merge_i64_lists(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> (lists:reverse(Acc) ++ B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> (lists:reverse(Acc) ++ A);
            false -> case (al_car(A) =< al_car(B)) of
                true -> merge_i64_lists(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> merge_i64_lists(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% Sort a list of i64 IDs in ascending order in O(k log k) time independent of historical ID churn.
% local
% -spec sort_i64_list(list(integer())) -> list(integer()).
sort_i64_list(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false ->
            Halves = split_i64_list(Xs, nil, nil),
            merge_i64_lists(sort_i64_list(al_car(Halves)), sort_i64_list(al_cdr(Halves)), nil)
    end.

%% Collect processes for sorted ascending IDs from procs map.
% local
% -spec collect_procs_by_ids(#{integer() => obsprocess()}, list(integer()), list(obsprocess())) -> list(obsprocess()).
collect_procs_by_ids(Procs, Ids, Acc) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Ids), Procs) of
            true -> collect_procs_by_ids(Procs, al_cdr(Ids), al_cons(maps:get(al_car(Ids), Procs, nil), Acc));
            false -> collect_procs_by_ids(Procs, al_cdr(Ids), Acc)
        end
    end.

%% Return all tracked processes ordered by registration ID.
% local
% -spec state_processes(obsstate()) -> list(obsprocess()).
state_processes(St) ->
    Procs = obsstate_procs(St),
    collect_procs_by_ids(Procs, sort_i64_list(maps:keys(Procs)), nil).

%% Collect supervisor nodes for sorted ascending IDs from sups map.
% local
% -spec collect_sups_by_ids(#{integer() => obssupnode()}, list(integer()), list(obssupnode())) -> list(obssupnode()).
collect_sups_by_ids(Sups, Ids, Acc) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Ids), Sups) of
            true -> collect_sups_by_ids(Sups, al_cdr(Ids), al_cons(maps:get(al_car(Ids), Sups, nil), Acc));
            false -> collect_sups_by_ids(Sups, al_cdr(Ids), Acc)
        end
    end.

%% Return all tracked supervisor nodes ordered by registration ID.
% local
% -spec state_supervisors(obsstate()) -> list(obssupnode()).
state_supervisors(St) ->
    Sups = obsstate_sups(St),
    collect_sups_by_ids(Sups, sort_i64_list(maps:keys(Sups)), nil).

%% Count live and dead processes in procs list as (live . dead).
% local
% -spec count_status_loop(list(obsprocess()), integer(), integer()) -> {integer(), integer()}.
count_status_loop(Ps, Live, Dead) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Live, Dead);
        false -> case (obsprocess_status(al_car(Ps)) =:= alive) of
            true -> count_status_loop(al_cdr(Ps), al_wrap((Live + 1)), Dead);
            false -> count_status_loop(al_cdr(Ps), Live, al_wrap((Dead + 1)))
        end
    end.

%% Compute an ObsSummary snapshot from current engine state and monotonic elapsed time.
% local
% -spec compute_summary(obsstate(), integer()) -> obssummary().
compute_summary(St, NowMs) ->
    Ps = state_processes(St),
    Ld = count_status_loop(Ps, 0, 0),
    Live = al_car(Ld),
    Dead = al_cdr(Ld),
    Ring = obsstate_ring(St),
    TotalEv = al_wrap((eventring_next_seq(Ring) - 1)),
    EvCnt = ring_count(Ring),
    EvCap = eventring_cap(Ring),
    TotalMsgs = obsstate_total_messages(St),
    Tput = case (NowMs > 0) of
        true -> al_div((TotalMsgs * 1000), NowMs);
        false -> 0
    end,
    SupCnt = al_len(obsstate_sups(St)),
    WsCnt = al_len(obsstate_ws_subs(St)),
    make_obssummary(
        Live,
        Dead,
        obsstate_crashes(St),
        al_wrap((Live + Dead)),
        TotalMsgs,
        TotalEv,
        EvCnt,
        EvCap,
        NowMs,
        Tput,
        SupCnt,
        WsCnt
    ).

%% Serialize a list of strings as a JSON string array.
% local
% -spec json_str_list_loop(list(string()), list(string())) -> string().
json_str_list_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> ("[" ++ join_str(lists:reverse(Acc), ",") ++ "]");
        false -> json_str_list_loop(al_cdr(Xs), al_cons(json_str(al_car(Xs)), Acc))
    end.

%% Build static JSON field prefixes; values must already be JSON-encoded expressions.
% @macro
obs_json_object(Fields) ->
    Parts = fun(Loop, Remaining, Prefix, Acc) -> case (Remaining =:= nil orelse Remaining =:= []) of
            true -> lists:reverse(al_cons("}", Acc));
            false ->
                Field = al_car(Remaining),
                Loop(Loop, al_cdr(Remaining), ",", [al_car(al_cdr(Field)) | al_cons((Prefix ++ "\"" ++ al_car(Field) ++ "\":"), Acc)])
        end end,
    case (Fields =:= nil orelse Fields =:= []) of
        true -> "{}";
        false -> ['bytes-concat', ([list] ++ Parts(Parts, Fields, "{", nil))]
    end.

%% Serialize an ObsSummary record into a JSON object string.
% local
% -spec summary_to_json(obssummary(), string(), boolean()) -> string().
summary_to_json(S, NodeName, AllowKill) ->
    obs_json_object(
        [("node")(json_str(NodeName)), ("live")(al_str(obssummary_live(S))), ("dead")(al_str(obssummary_dead(S))), ("crashes")(al_str(obssummary_crashes(S))), ("total_registered")(al_str(obssummary_total_registered(S))), ("total_messages")(al_str(obssummary_total_messages(S))), ("total_events")(al_str(obssummary_total_events(S))), ("event_count")(al_str(obssummary_event_count(S))), ("event_cap")(al_str(obssummary_event_cap(S))), ("uptime_ms")(al_str(obssummary_uptime_ms(S))), ("throughput_per_sec")(al_str(obssummary_throughput_per_sec(S))), ("supervisors")(al_str(obssummary_supervisors(S))), ("ws_clients")(al_str(obssummary_ws_clients(S))), ("allow_kill")(case al_truthy(AllowKill) of
            true -> "true";
            false -> "false"
        end)]
    ).

%% Serialize one ObsProcess record into a JSON object string with live uptime calculation.
% local
% -spec process_to_json(obsprocess(), integer()) -> string().
process_to_json(P, NowMs) ->
    AliveP = (obsprocess_status(P) =:= alive),
    EndMs = case al_truthy(AliveP) of
        true -> NowMs;
        false -> obsprocess_exited_ms(P)
    end,
    Up0 = al_wrap((EndMs - obsprocess_registered_ms(P))),
    UpMs = case (Up0 < 0) of
        true -> 0;
        false -> Up0
    end,
    obs_json_object(
        [("id")(al_str(obsprocess_id(P))), ("pid")(json_str(("pid#" ++ al_str(obsprocess_id(P))))), ("name")(json_str(obsprocess_name(P))), ("status")(json_str(
            case al_truthy(AliveP) of
                true -> "alive";
                false -> "dead"
            end
        )), ("role")(json_str(obsprocess_role(P))), ("tags")(json_str_list_loop(obsprocess_tags(P), nil)), ("msg_count")(al_str(obsprocess_msg_count(P))), ("latency_us")(al_str(obsprocess_latency_us(P))), ("uptime_ms")(al_str(UpMs)), ("registered_ms")(al_str(obsprocess_registered_ms(P))), ("exited_ms")(al_str(obsprocess_exited_ms(P))), ("exit_reason")(json_str(obsprocess_exit_reason(P)))]
    ).

%% Serialize a list of ObsProcess records into a JSON array string.
% local
% -spec processes_to_json_loop(list(obsprocess()), integer(), list(string())) -> string().
processes_to_json_loop(Ps, NowMs, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> ("[" ++ join_str(lists:reverse(Acc), ",") ++ "]");
        false -> processes_to_json_loop(al_cdr(Ps), NowMs, al_cons(process_to_json(al_car(Ps), NowMs), Acc))
    end.

%% Serialize one ObsEvent record into a JSON object string.
% local
% -spec event_to_json(obsevent()) -> string().
event_to_json(Ev) ->
    obs_json_object([("seq")(al_str(obsevent_seq(Ev))), ("ts_ms")(al_str(obsevent_ts_ms(Ev))), ("kind")(json_str(obsevent_kind(Ev))), ("pid_id")(al_str(obsevent_pid_id(Ev))), ("name")(json_str(obsevent_name(Ev))), ("detail")(json_str(obsevent_detail(Ev))), ("latency_us")(al_str(obsevent_latency_us(Ev)))]).

%% Serialize a list of ObsEvent records into a JSON array string.
% local
% -spec events_to_json_loop(list(obsevent()), list(string())) -> string().
events_to_json_loop(Evs, Acc) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> ("[" ++ join_str(lists:reverse(Acc), ",") ++ "]");
        false -> events_to_json_loop(al_cdr(Evs), al_cons(event_to_json(al_car(Evs)), Acc))
    end.

%% Serialize child process references for a supervisor node as JSON objects.
% local
% -spec sup_child_procs_json(list(integer()), #{integer() => obsprocess()}, list(string())) -> string().
sup_child_procs_json(ChildIds, Procs, Acc) ->
    case (ChildIds =:= nil orelse ChildIds =:= []) of
        true -> ("[" ++ join_str(lists:reverse(Acc), ",") ++ "]");
        false ->
            Cid = al_car(ChildIds),
            Item = case maps:is_key(Cid, Procs) of
                true ->
                    P = maps:get(Cid, Procs, nil),
                    bytes_concat(
                        [
                            "{\"id\":",
                            al_str(Cid),
                            ",\"name\":",
                            json_str(obsprocess_name(P)),
                            ",\"status\":",
                            json_str(
                                case (obsprocess_status(P) =:= alive) of
                                    true -> "alive";
                                    false -> "dead"
                                end
                            ),
                            ",\"role\":",
                            json_str(obsprocess_role(P)),
                            "}"
                        ]
                    );
                false ->
                    bytes_concat(
                        [
                            "{\"id\":",
                            al_str(Cid),
                            ",\"name\":",
                            json_str(("actor#" ++ al_str(Cid))),
                            ",\"status\":\"unknown\",\"role\":\"actor\"}"
                        ]
                    )
            end,
            sup_child_procs_json(al_cdr(ChildIds), Procs, al_cons(Item, Acc))
    end.

%% Filter supervisor nodes whose parent-id equals target-parent.
% local
% -spec filter_child_sups(list(obssupnode()), integer(), list(obssupnode())) -> list(obssupnode()).
filter_child_sups(Nodes, TargetParent, Acc) ->
    case (Nodes =:= nil orelse Nodes =:= []) of
        true -> lists:reverse(Acc);
        false ->
            N = al_car(Nodes),
            case (obssupnode_parent_id(N) =:= TargetParent) of
                true -> filter_child_sups(al_cdr(Nodes), TargetParent, al_cons(N, Acc));
                false -> filter_child_sups(al_cdr(Nodes), TargetParent, Acc)
            end
    end.

%% Serialize one supervisor node and its nested sub-supervisors (bounded depth for cycle safety).
% local
% -spec sup_node_to_json(obssupnode(), list(obssupnode()), #{integer() => obsprocess()}, integer()) -> string().
sup_node_to_json(Node, AllSups, Procs, Depth) ->
    SubSups = case (Depth =< 0) of
        true -> nil;
        false -> filter_child_sups(AllSups, obssupnode_id(Node), nil)
    end,
    SubJson = sup_list_to_json(SubSups, AllSups, Procs, al_wrap((Depth - 1)), nil),
    bytes_concat(
        [
            "{\"id\":",
            al_str(obssupnode_id(Node)),
            ",\"pid\":",
            json_str(("sup#" ++ al_str(obssupnode_id(Node)))),
            ",\"name\":",
            json_str(obssupnode_name(Node)),
            ",\"strategy\":",
            json_str(obssupnode_strategy(Node)),
            ",\"parent_id\":",
            al_str(obssupnode_parent_id(Node)),
            ",\"restarts\":",
            al_str(obssupnode_restarts(Node)),
            ",\"health\":",
            json_str(obssupnode_health(Node)),
            ",\"children\":",
            sup_child_procs_json(obssupnode_children(Node), Procs, nil),
            ",\"sub_supervisors\":",
            SubJson,
            "}"
        ]
    ).

%% Serialize a list of supervisor nodes into a JSON array string.
% local
% -spec sup_list_to_json(list(obssupnode()), list(obssupnode()), #{integer() => obsprocess()}, integer(), list(string())) -> string().
sup_list_to_json(Nodes, AllSups, Procs, Depth, Acc) ->
    case (Nodes =:= nil orelse Nodes =:= []) of
        true -> ("[" ++ join_str(lists:reverse(Acc), ",") ++ "]");
        false ->
            sup_list_to_json(
                al_cdr(Nodes),
                AllSups,
                Procs,
                Depth,
                al_cons(sup_node_to_json(al_car(Nodes), AllSups, Procs, Depth), Acc)
            )
    end.

%% Serialize the full supervisor topology starting from root supervisors (parent-id == 0).
% local
% -spec tree_to_json(obsstate()) -> string().
tree_to_json(St) ->
    AllSups = state_supervisors(St),
    Roots = filter_child_sups(AllSups, 0, nil),
    sup_list_to_json(Roots, AllSups, obsstate_procs(St), 16, nil).

%% Serialize a full live snapshot JSON object for WebSocket initial sync and dashboard refresh.
% local
% -spec snapshot_to_json(obsstate(), integer()) -> string().
snapshot_to_json(St, NowMs) ->
    Opts = obsstate_opts(St),
    Sum = compute_summary(St, NowMs),
    Ps = state_processes(St),
    Evs = ring_to_list(obsstate_ring(St)),
    bytes_concat(
        [
            "{\"type\":\"snapshot\",\"summary\":",
            summary_to_json(Sum, obsopts_node_name(Opts), obsopts_allow_kill(Opts)),
            ",\"processes\":",
            processes_to_json_loop(Ps, NowMs, nil),
            ",\"tree\":",
            tree_to_json(St),
            ",\"events\":",
            events_to_json_loop(Evs, nil),
            "}"
        ]
    ).

%% Safely send a command to a WS pusher actor, catching mailbox-full errors without crashing engine.
% local
% !caps: (!actors !try)
% -spec try_send_ws(pid(), wssubcmd()) -> boolean().
try_send_ws(Sub, Msg) ->
    R = al_try(fun() -> (Sub ! Msg),
    true end),
    ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)).

%% Safely send a reply to an RPC caller without letting a full caller mailbox crash the engine.
% local
% !caps: (!actors !try)
% -spec try_send_reply(pid(), obsreply()) -> boolean().
try_send_reply(ReplyTo, Rep) ->
    R = al_try(fun() -> (ReplyTo ! Rep),
    true end),
    ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)).

%% Safely send a command to the observer engine actor, returning nil if send raises.
% local
% !caps: (!actors !try)
% -spec try_send_engine(pid(), obscmd()) -> boolean().
try_send_engine(Engine, Cmd) ->
    R = al_try(fun() -> (Engine ! Cmd),
    true end),
    ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)).

%% Non-blocking bounded broadcast to WS subscribers: drops past 64 in-flight and auto-detaches failed sends.
% local
% !caps: (!actors !try)
% -spec ws_broadcast_loop(list(obspidkey()), #{obspidkey() => {pid(), integer()}}, string()) -> #{obspidkey() => {pid(), integer()}}.
ws_broadcast_loop(Keys, Subs, Payload) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Subs;
        false ->
            K = al_car(Keys),
            case (not maps:is_key(K, Subs)) of
                true -> ws_broadcast_loop(al_cdr(Keys), Subs, Payload);
                false ->
                    Ent = maps:get(K, Subs, nil),
                    Sub = al_car(Ent),
                    Inflight = al_cdr(Ent),
                    case (Inflight >= 64) of
                        true -> ws_broadcast_loop(al_cdr(Keys), Subs, Payload);
                        false -> case al_truthy(try_send_ws(Sub, {wspushjson, Payload})) of
                            true -> ws_broadcast_loop(al_cdr(Keys), al_put(Subs, K, al_cons(Sub, al_wrap((Inflight + 1)))), Payload);
                            false -> ws_broadcast_loop(al_cdr(Keys), maps:remove(K, Subs), Payload)
                        end
                    end
            end
    end.

%% Broadcast a newly recorded event to all WS clients, returning the updated subscriber map.
% local
% !caps: (!actors !try)
% -spec broadcast_event(obsstate(), obsevent()) -> obsstate().
broadcast_event(St, Ev) ->
    Subs = obsstate_ws_subs(St),
    case (al_len(Subs) =:= 0) of
        true -> St;
        false ->
            Subs1 = ws_broadcast_loop(
                maps:keys(Subs),
                Subs,
                ("{\"type\":\"event\",\"event\":" ++ event_to_json(Ev) ++ "}")
            ),
            obsstate_with_ws_subs(St, Subs1)
    end.

%% Send WsSubStop to all attached WebSocket subscriber actors during observer shutdown.
% local
% !caps: (!actors !try)
% -spec ws_stop_all_loop(list(obspidkey()), #{obspidkey() => {pid(), integer()}}) -> boolean().
ws_stop_all_loop(Keys, Subs) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> true;
        false ->
            case maps:is_key(al_car(Keys), Subs) of
                true -> try_send_ws(al_car(maps:get(al_car(Keys), Subs, nil)), {wssubstop});
                false -> nil
            end,
            ws_stop_all_loop(al_cdr(Keys), Subs)
    end.

%% Safely send a control message to a per-target watch/kill proxy actor without crashing the engine.
% local
% !caps: (!actors !try)
% -spec try_send_proxy(pid(), obsproxycmd()) -> boolean().
try_send_proxy(Px, Cmd) ->
    R = al_try(fun() -> (Px ! Cmd),
    true end),
    ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)).

%% Active typed watcher/kill proxy loop: relays target DOWN/exit notices to engine and 'kill on request.
% local
% !caps: !actors
% -spec obs_proxy_armed(pid(), pid(), obspidkey(), integer()) -> atom().
obs_proxy_armed(Target, Engine, Key, Mref) ->
    receive
        {obsproxykill} -> acr_supervisor:exit_actor(Target, kill),
        obs_proxy_armed(Target, Engine, Key, Mref);
        {obsproxystop} -> case (Mref > 0) of
            true -> a___acr_rt_demonitor(Mref);
            false -> nil
        end,
        stopped;
        [down, P, Reason] when ((P =:= Target) andalso is_atom(Reason)) -> (Engine ! {obstargetdown, Key, Reason}),
        'target-down';
        [exit, P_1, Reason_1] when ((P_1 =:= Target) andalso is_atom(Reason_1)) -> (Engine ! {obstargetdown, Key, Reason_1}),
        'target-down';
        [':down', _Ref, P_2, Reason_2] when ((P_2 =:= Target) andalso is_atom(Reason_2)) -> (Engine ! {obstargetdown, Key, Reason_2}),
        'target-down';
        [down, P_3, _] when (P_3 =:= Engine) -> case (Mref > 0) of
            true -> a___acr_rt_demonitor(Mref);
            false -> nil
        end,
        'engine-down'
    end.

%% Spawn a typed watcher/kill proxy for caller actor target: installs (monitor target) synchronously before
%% returning (preventing 'noproc races on fast exits), then waits selectively for ObsProxyArm/ObsProxyStop so
%% any early 'down notice stays queued in the proxy until the engine commits registration.
% local
% !caps: !actors
% -spec spawn_target_proxy(pid(), pid(), obspidkey()) -> pid().
spawn_target_proxy(Target, Router, Key) ->
    Caller = self(),
    Px = spawn(fun() -> al_apply(fun() -> Mr = erlang:monitor(process, Target),
    erlang:monitor(process, Router),
    (Caller ! {obsproxyready, self()}),
    Mref = case is_number(Mr) of
        true -> al_wrap((Mr + 0));
        false -> 0
    end,
    receive
        {obsproxyarm, Engine} -> erlang:monitor(process, Engine),
        obs_proxy_armed(Target, Engine, Key, Mref);
        {obsproxystop} -> case (Mref > 0) of
            true -> a___acr_rt_demonitor(Mref);
            false -> nil
        end,
        stopped;
        [down, P, _] when (P =:= Router) -> case (Mref > 0) of
            true -> a___acr_rt_demonitor(Mref);
            false -> nil
        end,
        'router-down'
    end end, nil) end),
    receive
        {obsproxyready, P_1} when (P_1 =:= Px) -> Px
    after 5000 ->
        Px
    end.

%% Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_demonitor) ref).
%% Calls (self) so stock -O2 leaf inlining never eliminates the direct call site.
% local
% !caps: !actors
% -spec a___acr_rt_demonitor(integer()) -> boolean().
a___acr_rt_demonitor(Ref) ->
    _S = self(),
    case is_pid(_S) of
        true -> (Ref >= 0);
        false -> nil
    end.

%% Return t iff target is still referenced by processes, supervisors, or active WS subscribers.
% local
% -spec target_still_tracked_p(obsstate(), obspidkey()) -> boolean().
target_still_tracked_p(St, Target) ->
    (maps:is_key(Target, obsstate_pid_to_id(St)) orelse
        maps:is_key(Target, obsstate_sup_pid_to_id(St)) orelse
        maps:is_key(Target, obsstate_ws_subs(St))).

%% Install at most one active watch proxy for target; duplicate proxies are stopped immediately without monitoring.
% local
% !caps: (!actors !try)
% -spec ensure_monitored(#{obspidkey() => pid()}, obspidkey(), pid(), pid()) -> #{obspidkey() => pid()}.
ensure_monitored(Mon, Target, Proxy, Engine) ->
    case maps:is_key(Target, Mon) of
        true ->
            try_send_proxy(Proxy, {obsproxystop}),
            Mon;
        false ->
            try_send_proxy(Proxy, {obsproxyarm, Engine}),
            al_put(Mon, Target, Proxy)
    end.

%% Release the watch proxy for target cleanly (stops the proxy and removes its map entry).
% local
% !caps: (!actors !try)
% -spec unwatch_target(#{obspidkey() => pid()}, obspidkey()) -> #{obspidkey() => pid()}.
unwatch_target(Mon, Target) ->
    case (not maps:is_key(Target, Mon)) of
        true -> Mon;
        false ->
            try_send_proxy(maps:get(Target, Mon, nil), {obsproxystop}),
            maps:remove(Target, Mon)
    end.

%% Stop all active watch proxies on observer engine shutdown.
% local
% !caps: (!actors !try)
% -spec unwatch_all_loop(list(obspidkey()), #{obspidkey() => pid()}) -> boolean().
unwatch_all_loop(Ks, Mon) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            case maps:is_key(al_car(Ks), Mon) of
                true -> try_send_proxy(maps:get(al_car(Ks), Mon, nil), {obsproxystop});
                false -> nil
            end,
            unwatch_all_loop(al_cdr(Ks), Mon)
    end.

%% Handle a local/proxy/remote DOWN or exit notice for actors, supervisors, or WS subs.
% local
% !caps: (!io !actors !try)
% -spec handle_down_notice(obsstate(), obspidkey(), atom()) -> obsstate().
handle_down_notice(St, DeadPid, Reason) ->
    NowMs = elapsed_ms(obsstate_start_ns(St)),
    Rstr = reason_to_str(Reason),
    IsCrash = ((not (Reason =:= normal)) andalso (not (Reason =:= shutdown))),
    Mon0 = obsstate_monitored(St),
    Mon1 = unwatch_target(Mon0, DeadPid),
    Subs0 = obsstate_ws_subs(St),
    Subs1 = case maps:is_key(DeadPid, Subs0) of
        true -> maps:remove(DeadPid, Subs0);
        false -> Subs0
    end,
    St0 = obsstate_with_monitored(obsstate_with_ws_subs(St, Subs1), Mon1),
    P2id = obsstate_pid_to_id(St0),
    Procs0 = obsstate_procs(St0),
    St1 = case maps:is_key(DeadPid, P2id) of
        true ->
            Id = maps:get(DeadPid, P2id, nil),
            case maps:is_key(Id, Procs0) of
                true ->
                    P = maps:get(Id, Procs0, nil),
                    WasAlive = (obsprocess_status(P) =:= alive),
                    case (not al_truthy(WasAlive)) of
                        true -> St0;
                        false ->
                            P2 = make_obsprocess(
                                obsprocess_id(P),
                                obsprocess_pid(P),
                                obsprocess_name(P),
                                dead,
                                obsprocess_role(P),
                                obsprocess_tags(P),
                                obsprocess_msg_count(P),
                                obsprocess_latency_us(P),
                                obsprocess_registered_ms(P),
                                NowMs,
                                Rstr
                            ),
                            Dq = evict_dead_loop(
                                al_put(Procs0, Id, P2),
                                P2id,
                                obsstate_dead_head(St0),
                                al_cons(Id, obsstate_dead_tail(St0)),
                                al_wrap((obsstate_dead_count(St0) + 1)),
                                al_wrap((obsstate_dead_q_len(St0) + 1)),
                                obsstate_max_dead(St0)
                            ),
                            EvKind = case al_truthy(IsCrash) of
                                true -> "crash";
                                false -> "exit"
                            end,
                            Pr = ring_push(obsstate_ring(St0), NowMs, EvKind, Id, obsprocess_name(P), Rstr, 0),
                            NewCrashes = case al_truthy(IsCrash) of
                                true -> al_wrap((obsstate_crashes(St0) + 1));
                                false -> obsstate_crashes(St0)
                            end,
                            NextSt = make_obsstate(
                                obsstate_start_ns(St0),
                                obsstate_opts(St0),
                                obsstate_http_port(St0),
                                obsstate_my_node(St0),
                                obsstate_next_id(St0),
                                obsstate_next_sup_id(St0),
                                deadqueue_procs(Dq),
                                deadqueue_p2id(Dq),
                                Mon1,
                                deadqueue_head(Dq),
                                deadqueue_tail(Dq),
                                deadqueue_count(Dq),
                                deadqueue_q_len(Dq),
                                obsstate_max_dead(St0),
                                obsstate_sups(St0),
                                obsstate_sup_pid_to_id(St0),
                                obsstate_sup_dead_head(St0),
                                obsstate_sup_dead_tail(St0),
                                obsstate_sup_dead_count(St0),
                                obsstate_sup_dead_q_len(St0),
                                obsstate_max_dead_sups(St0),
                                al_car(Pr),
                                obsstate_total_messages(St0),
                                NewCrashes,
                                Subs1
                            ),
                            broadcast_event(NextSt, al_cdr(Pr))
                    end;
                false -> St0
            end;
        false -> St0
    end,
    Sp2id = obsstate_sup_pid_to_id(St1),
    Sups0 = obsstate_sups(St1),
    case maps:is_key(DeadPid, Sp2id) of
        true ->
            Sid = maps:get(DeadPid, Sp2id, nil),
            case maps:is_key(Sid, Sups0) of
                true ->
                    Sn = maps:get(Sid, Sups0, nil),
                    case (obssupnode_health(Sn) =:= "dead") of
                        true -> St1;
                        false ->
                            Sn2 = obssupnode_with_health(Sn, "dead"),
                            Sdq = evict_dead_sups_loop(
                                al_put(Sups0, Sid, Sn2),
                                Sp2id,
                                obsstate_sup_dead_head(St1),
                                al_cons(Sid, obsstate_sup_dead_tail(St1)),
                                al_wrap((obsstate_sup_dead_count(St1) + 1)),
                                al_wrap((obsstate_sup_dead_q_len(St1) + 1)),
                                obsstate_max_dead_sups(St1)
                            ),
                            Pr_1 = ring_push(
                                obsstate_ring(St1),
                                NowMs,
                                case al_truthy(IsCrash) of
                                    true -> "crash";
                                    false -> "exit"
                                end,
                                Sid,
                                obssupnode_name(Sn),
                                ("supervisor:" ++ Rstr),
                                0
                            ),
                            NextSt_1 = make_obsstate(
                                obsstate_start_ns(St1),
                                obsstate_opts(St1),
                                obsstate_http_port(St1),
                                obsstate_my_node(St1),
                                obsstate_next_id(St1),
                                obsstate_next_sup_id(St1),
                                obsstate_procs(St1),
                                obsstate_pid_to_id(St1),
                                obsstate_monitored(St1),
                                obsstate_dead_head(St1),
                                obsstate_dead_tail(St1),
                                obsstate_dead_count(St1),
                                obsstate_dead_q_len(St1),
                                obsstate_max_dead(St1),
                                supdeadqueue_sups(Sdq),
                                supdeadqueue_sp2id(Sdq),
                                supdeadqueue_head(Sdq),
                                supdeadqueue_tail(Sdq),
                                supdeadqueue_count(Sdq),
                                supdeadqueue_q_len(Sdq),
                                obsstate_max_dead_sups(St1),
                                al_car(Pr_1),
                                obsstate_total_messages(St1),
                                obsstate_crashes(St1),
                                obsstate_ws_subs(St1)
                            ),
                            broadcast_event(NextSt_1, al_cdr(Pr_1))
                    end;
                false -> St1
            end;
        false -> St1
    end.

%% Handle ObsReg: assign/update process entry, deduplicate watches, preserve dead status on re-reg.
% local
% !caps: (!io !actors !try)
% -spec handle_reg(obsstate(), pid(), integer(), obspidkey(), pid(), string(), string(), list(string())) -> obsstate().
handle_reg(St, ReplyTo, Ref, Target, Proxy, Name, Role, Tags) ->
    NowMs = elapsed_ms(obsstate_start_ns(St)),
    P2id = obsstate_pid_to_id(St),
    Procs0 = obsstate_procs(St),
    Existing = maps:is_key(Target, P2id),
    Id = case al_truthy(Existing) of
        true -> maps:get(Target, P2id, nil);
        false -> obsstate_next_id(St)
    end,
    NextId = case al_truthy(Existing) of
        true -> obsstate_next_id(St);
        false -> al_wrap((Id + 1))
    end,
    OldP = case (al_truthy(Existing) andalso maps:is_key(Id, Procs0)) of
        true -> maps:get(Id, Procs0, nil);
        false -> nil
    end,
    WasDead = ((not (OldP =:= nil orelse OldP =:= [])) andalso (not (obsprocess_status(OldP) =:= alive))),
    Proc = case al_truthy(WasDead) of
        true ->
            make_obsprocess(
                Id,
                Target,
                Name,
                dead,
                Role,
                Tags,
                obsprocess_msg_count(OldP),
                obsprocess_latency_us(OldP),
                obsprocess_registered_ms(OldP),
                obsprocess_exited_ms(OldP),
                obsprocess_exit_reason(OldP)
            );
        false -> make_obsprocess(Id, Target, Name, alive, Role, Tags, 0, 0, NowMs, 0, "")
    end,
    Mon1 = case al_truthy(WasDead) of
        true ->
            try_send_proxy(Proxy, {obsproxystop}),
            obsstate_monitored(St);
        false -> ensure_monitored(obsstate_monitored(St), Target, Proxy, self())
    end,
    Pr = ring_push(obsstate_ring(St), NowMs, "register", Id, Name, Role, 0),
    St1 = make_obsstate(
        obsstate_start_ns(St),
        obsstate_opts(St),
        obsstate_http_port(St),
        obsstate_my_node(St),
        NextId,
        obsstate_next_sup_id(St),
        al_put(Procs0, Id, Proc),
        al_put(P2id, Target, Id),
        Mon1,
        obsstate_dead_head(St),
        obsstate_dead_tail(St),
        obsstate_dead_count(St),
        obsstate_dead_q_len(St),
        obsstate_max_dead(St),
        obsstate_sups(St),
        obsstate_sup_pid_to_id(St),
        obsstate_sup_dead_head(St),
        obsstate_sup_dead_tail(St),
        obsstate_sup_dead_count(St),
        obsstate_sup_dead_q_len(St),
        obsstate_max_dead_sups(St),
        al_car(Pr),
        obsstate_total_messages(St),
        obsstate_crashes(St),
        obsstate_ws_subs(St)
    ),
    NextSt = broadcast_event(St1, al_cdr(Pr)),
    try_send_reply(ReplyTo, {obsidreply, Ref, Id}),
    NextSt.

%% Handle ObsUnreg: remove target from registry, compact dead queue, and release runtime watch if unused.
% local
% !caps: (!io !actors !try)
% -spec handle_unreg(obsstate(), pid(), integer(), obspidkey()) -> obsstate().
handle_unreg(St, ReplyTo, Ref, Target) ->
    P2id = obsstate_pid_to_id(St),
    case (not maps:is_key(Target, P2id)) of
        true ->
            try_send_reply(ReplyTo, {obsack, Ref, nil}),
            St;
        false ->
            NowMs = elapsed_ms(obsstate_start_ns(St)),
            Id = maps:get(Target, P2id, nil),
            Procs0 = obsstate_procs(St),
            HasP = maps:is_key(Id, Procs0),
            OldP = case al_truthy(HasP) of
                true -> maps:get(Id, Procs0, nil);
                false -> nil
            end,
            Pname = case (OldP =:= nil orelse OldP =:= []) of
                true -> "";
                false -> obsprocess_name(OldP)
            end,
            WasDead = ((not (OldP =:= nil orelse OldP =:= [])) andalso (not (obsprocess_status(OldP) =:= alive))),
            Dc1 = case (al_truthy(WasDead) andalso (obsstate_dead_count(St) > 0)) of
                true -> al_wrap((obsstate_dead_count(St) - 1));
                false -> obsstate_dead_count(St)
            end,
            Procs1 = case al_truthy(HasP) of
                true -> maps:remove(Id, Procs0);
                false -> Procs0
            end,
            P2id1 = maps:remove(Target, P2id),
            Dq = compact_dead_queue(
                Procs1,
                P2id1,
                obsstate_dead_head(St),
                obsstate_dead_tail(St),
                Dc1,
                obsstate_dead_q_len(St),
                obsstate_max_dead(St)
            ),
            StillTracked = (maps:is_key(Target, obsstate_sup_pid_to_id(St)) orelse
                maps:is_key(Target, obsstate_ws_subs(St))),
            Mon1 = case al_truthy(StillTracked) of
                true -> obsstate_monitored(St);
                false -> unwatch_target(obsstate_monitored(St), Target)
            end,
            Pr = ring_push(obsstate_ring(St), NowMs, "unregister", Id, Pname, "unregistered", 0),
            St1 = make_obsstate(
                obsstate_start_ns(St),
                obsstate_opts(St),
                obsstate_http_port(St),
                obsstate_my_node(St),
                obsstate_next_id(St),
                obsstate_next_sup_id(St),
                deadqueue_procs(Dq),
                deadqueue_p2id(Dq),
                Mon1,
                deadqueue_head(Dq),
                deadqueue_tail(Dq),
                deadqueue_count(Dq),
                deadqueue_q_len(Dq),
                obsstate_max_dead(St),
                obsstate_sups(St),
                obsstate_sup_pid_to_id(St),
                obsstate_sup_dead_head(St),
                obsstate_sup_dead_tail(St),
                obsstate_sup_dead_count(St),
                obsstate_sup_dead_q_len(St),
                obsstate_max_dead_sups(St),
                al_car(Pr),
                obsstate_total_messages(St),
                obsstate_crashes(St),
                obsstate_ws_subs(St)
            ),
            NextSt = broadcast_event(St1, al_cdr(Pr)),
            try_send_reply(ReplyTo, {obsack, Ref, true}),
            NextSt
    end.

%% Handle ObsMetric: update message count and latency sample for target actor and global counter.
% local
% !caps: (!io !actors !try)
% -spec handle_metric(obsstate(), pid(), integer(), obspidkey(), integer(), integer()) -> obsstate().
handle_metric(St, ReplyTo, Ref, Target, MsgDelta, LatencyUs) ->
    P2id = obsstate_pid_to_id(St),
    case (not maps:is_key(Target, P2id)) of
        true ->
            try_send_reply(ReplyTo, {obsack, Ref, nil}),
            St;
        false ->
            Id = maps:get(Target, P2id, nil),
            Procs0 = obsstate_procs(St),
            case (not maps:is_key(Id, Procs0)) of
                true ->
                    try_send_reply(ReplyTo, {obsack, Ref, nil}),
                    St;
                false ->
                    P = maps:get(Id, Procs0, nil),
                    Delta = case (MsgDelta < 0) of
                        true -> 0;
                        false -> MsgDelta
                    end,
                    Lat = case (LatencyUs < 0) of
                        true -> 0;
                        false -> LatencyUs
                    end,
                    P2 = make_obsprocess(
                        obsprocess_id(P),
                        obsprocess_pid(P),
                        obsprocess_name(P),
                        obsprocess_status(P),
                        obsprocess_role(P),
                        obsprocess_tags(P),
                        al_wrap((obsprocess_msg_count(P) + Delta)),
                        case (Lat > 0) of
                            true -> Lat;
                            false -> obsprocess_latency_us(P)
                        end,
                        obsprocess_registered_ms(P),
                        obsprocess_exited_ms(P),
                        obsprocess_exit_reason(P)
                    ),
                    NextSt = obsstate_with_total_messages(
                        obsstate_with_procs(St, al_put(Procs0, Id, P2)),
                        al_wrap((obsstate_total_messages(St) + Delta))
                    ),
                    try_send_reply(ReplyTo, {obsack, Ref, true}),
                    NextSt
            end
    end.

%% Handle ObsRecordEvent: append a custom trace or latency event to the bounded ring buffer.
% local
% !caps: (!io !actors !try)
% -spec handle_record_event(obsstate(), pid(), integer(), string(), integer(), string(), string(), integer()) -> obsstate().
handle_record_event(St, ReplyTo, Ref, Kind, PidId, Name, Detail, LatencyUs) ->
    NowMs = elapsed_ms(obsstate_start_ns(St)),
    Pr = ring_push(obsstate_ring(St), NowMs, Kind, PidId, Name, Detail, LatencyUs),
    NextSt = broadcast_event(obsstate_with_ring(St, al_car(Pr)), al_cdr(Pr)),
    try_send_reply(ReplyTo, {obsidreply, Ref, obsevent_seq(al_cdr(Pr))}),
    NextSt.

%% Handle ObsRegSup: register or update a supervisor node, deduplicate watches, preserve dead status on re-reg.
% local
% !caps: (!io !actors !try)
% -spec handle_reg_sup(obsstate(), pid(), integer(), obspidkey(), pid(), string(), string(), integer(), list(integer()), integer(), string()) -> obsstate().
handle_reg_sup(St, ReplyTo, Ref, SupPid, Proxy, Name, Strategy, ParentId, Children, Restarts, Health) ->
    NowMs = elapsed_ms(obsstate_start_ns(St)),
    Sp2id = obsstate_sup_pid_to_id(St),
    Sups0 = obsstate_sups(St),
    Existing = maps:is_key(SupPid, Sp2id),
    Sid = case al_truthy(Existing) of
        true -> maps:get(SupPid, Sp2id, nil);
        false -> obsstate_next_sup_id(St)
    end,
    NextSid = case al_truthy(Existing) of
        true -> obsstate_next_sup_id(St);
        false -> al_wrap((Sid + 1))
    end,
    OldSn = case (al_truthy(Existing) andalso maps:is_key(Sid, Sups0)) of
        true -> maps:get(Sid, Sups0, nil);
        false -> nil
    end,
    WasDead = ((not (OldSn =:= nil orelse OldSn =:= [])) andalso (obssupnode_health(OldSn) =:= "dead")),
    Node = make_obssupnode(
        Sid,
        SupPid,
        Name,
        Strategy,
        ParentId,
        Children,
        Restarts,
        case al_truthy(WasDead) of
            true -> "dead";
            false -> Health
        end
    ),
    Mon1 = case al_truthy(WasDead) of
        true ->
            try_send_proxy(Proxy, {obsproxystop}),
            obsstate_monitored(St);
        false -> ensure_monitored(obsstate_monitored(St), SupPid, Proxy, self())
    end,
    Pr = ring_push(obsstate_ring(St), NowMs, "supervisor", Sid, Name, Strategy, 0),
    St1 = make_obsstate(
        obsstate_start_ns(St),
        obsstate_opts(St),
        obsstate_http_port(St),
        obsstate_my_node(St),
        obsstate_next_id(St),
        NextSid,
        obsstate_procs(St),
        obsstate_pid_to_id(St),
        Mon1,
        obsstate_dead_head(St),
        obsstate_dead_tail(St),
        obsstate_dead_count(St),
        obsstate_dead_q_len(St),
        obsstate_max_dead(St),
        al_put(Sups0, Sid, Node),
        al_put(Sp2id, SupPid, Sid),
        obsstate_sup_dead_head(St),
        obsstate_sup_dead_tail(St),
        obsstate_sup_dead_count(St),
        obsstate_sup_dead_q_len(St),
        obsstate_max_dead_sups(St),
        al_car(Pr),
        obsstate_total_messages(St),
        obsstate_crashes(St),
        obsstate_ws_subs(St)
    ),
    NextSt = broadcast_event(St1, al_cdr(Pr)),
    try_send_reply(ReplyTo, {obsidreply, Ref, Sid}),
    NextSt.

%% Handle ObsUnregSup: remove a supervisor node, compact dead-sup queue, and release runtime watch if unused.
% local
% !caps: (!io !actors !try)
% -spec handle_unreg_sup(obsstate(), pid(), integer(), obspidkey()) -> obsstate().
handle_unreg_sup(St, ReplyTo, Ref, SupPid) ->
    Sp2id = obsstate_sup_pid_to_id(St),
    case (not maps:is_key(SupPid, Sp2id)) of
        true ->
            try_send_reply(ReplyTo, {obsack, Ref, nil}),
            St;
        false ->
            NowMs = elapsed_ms(obsstate_start_ns(St)),
            Sid = maps:get(SupPid, Sp2id, nil),
            Sups0 = obsstate_sups(St),
            HasSn = maps:is_key(Sid, Sups0),
            OldSn = case al_truthy(HasSn) of
                true -> maps:get(Sid, Sups0, nil);
                false -> nil
            end,
            Sname = case (OldSn =:= nil orelse OldSn =:= []) of
                true -> "";
                false -> obssupnode_name(OldSn)
            end,
            WasDead = ((not (OldSn =:= nil orelse OldSn =:= [])) andalso (obssupnode_health(OldSn) =:= "dead")),
            Sdc1 = case (al_truthy(WasDead) andalso (obsstate_sup_dead_count(St) > 0)) of
                true -> al_wrap((obsstate_sup_dead_count(St) - 1));
                false -> obsstate_sup_dead_count(St)
            end,
            Sups1 = case al_truthy(HasSn) of
                true -> maps:remove(Sid, Sups0);
                false -> Sups0
            end,
            Sp2id1 = maps:remove(SupPid, Sp2id),
            Sdq = compact_dead_sup_queue(
                Sups1,
                Sp2id1,
                obsstate_sup_dead_head(St),
                obsstate_sup_dead_tail(St),
                Sdc1,
                obsstate_sup_dead_q_len(St),
                obsstate_max_dead_sups(St)
            ),
            StillTracked = (maps:is_key(SupPid, obsstate_pid_to_id(St)) orelse maps:is_key(SupPid, obsstate_ws_subs(St))),
            Mon1 = case al_truthy(StillTracked) of
                true -> obsstate_monitored(St);
                false -> unwatch_target(obsstate_monitored(St), SupPid)
            end,
            Pr = ring_push(obsstate_ring(St), NowMs, "unregister-supervisor", Sid, Sname, "unregistered", 0),
            St1 = make_obsstate(
                obsstate_start_ns(St),
                obsstate_opts(St),
                obsstate_http_port(St),
                obsstate_my_node(St),
                obsstate_next_id(St),
                obsstate_next_sup_id(St),
                obsstate_procs(St),
                obsstate_pid_to_id(St),
                Mon1,
                obsstate_dead_head(St),
                obsstate_dead_tail(St),
                obsstate_dead_count(St),
                obsstate_dead_q_len(St),
                obsstate_max_dead(St),
                supdeadqueue_sups(Sdq),
                supdeadqueue_sp2id(Sdq),
                supdeadqueue_head(Sdq),
                supdeadqueue_tail(Sdq),
                supdeadqueue_count(Sdq),
                supdeadqueue_q_len(Sdq),
                obsstate_max_dead_sups(St),
                al_car(Pr),
                obsstate_total_messages(St),
                obsstate_crashes(St),
                obsstate_ws_subs(St)
            ),
            NextSt = broadcast_event(St1, al_cdr(Pr)),
            try_send_reply(ReplyTo, {obsack, Ref, true}),
            NextSt
    end.

%% Handle ObsRecordRestart: increment supervisor restart counter and append a restart event.
% local
% !caps: (!io !actors !try)
% -spec handle_record_restart(obsstate(), pid(), integer(), integer(), string()) -> obsstate().
handle_record_restart(St, ReplyTo, Ref, SupId, Detail) ->
    Sups0 = obsstate_sups(St),
    case (not maps:is_key(SupId, Sups0)) of
        true ->
            try_send_reply(ReplyTo, {obsack, Ref, nil}),
            St;
        false ->
            NowMs = elapsed_ms(obsstate_start_ns(St)),
            Sn = maps:get(SupId, Sups0, nil),
            Sn2 = obssupnode_with_restarts(Sn, al_wrap((obssupnode_restarts(Sn) + 1))),
            Pr = ring_push(obsstate_ring(St), NowMs, "restart", SupId, obssupnode_name(Sn), Detail, 0),
            St1 = obsstate_with_ring(obsstate_with_sups(St, al_put(Sups0, SupId, Sn2)), al_car(Pr)),
            NextSt = broadcast_event(St1, al_cdr(Pr)),
            try_send_reply(ReplyTo, {obsack, Ref, true}),
            NextSt
    end.

%% Handle ObsKillById: enforce allow-kill, Origin match, and forbid killing main/remote/engine PIDs.
% local
% !caps: (!io !actors !try)
% -spec handle_kill_by_id(obsstate(), pid(), integer(), integer(), string()) -> obsstate().
handle_kill_by_id(St, ReplyTo, Ref, Id, Origin) ->
    case (not al_truthy(obsopts_allow_kill(obsstate_opts(St)))) of
        true -> try_send_reply(ReplyTo, {obskillreply, Ref, 403, "{\"ok\":false,\"error\":\"kill_disabled\"}"}),
        St;
        false -> case (not al_truthy(allowed_origin_p(Origin, obsstate_http_port(St)))) of
            true -> try_send_reply(ReplyTo, {obskillreply, Ref, 403, "{\"ok\":false,\"error\":\"forbidden_origin\"}"}),
            St;
            false -> case (not maps:is_key(Id, obsstate_procs(St))) of
                true -> try_send_reply(ReplyTo, {obskillreply, Ref, 404, "{\"ok\":false,\"error\":\"not_found\"}"}),
                St;
                false -> P = maps:get(Id, obsstate_procs(St), nil),
                Target = obsprocess_pid(P),
                Parts = parse_pid_parts(Target),
                DstNode = al_car(Parts),
                DstLocal = al_cdr(Parts),
                MyNode = obsstate_my_node(St),
                case (not (obsprocess_status(P) =:= alive)) of
                    true -> try_send_reply(ReplyTo, {obskillreply, Ref, 409, "{\"ok\":false,\"error\":\"already_dead\"}"}),
                    St;
                    false -> case ((DstNode > 0) andalso (not (DstNode =:= MyNode))) of
                        true -> try_send_reply(ReplyTo, {obskillreply, Ref, 400, "{\"ok\":false,\"error\":\"cannot_kill_remote\"}"}),
                        St;
                        false -> case (DstLocal =:= 1) of
                            true -> try_send_reply(ReplyTo, {obskillreply, Ref, 403, "{\"ok\":false,\"error\":\"cannot_kill_main\"}"}),
                            St;
                            false -> case (Target =:= al_str(self())) of
                                true -> try_send_reply(
                                    ReplyTo,
                                    {obskillreply, Ref, 403, "{\"ok\":false,\"error\":\"cannot_kill_observer\"}"}
                                ),
                                St;
                                false -> NowMs = elapsed_ms(obsstate_start_ns(St)),
                                Mon = obsstate_monitored(St),
                                _K = case maps:is_key(Target, Mon) of
                                    true -> try_send_proxy(maps:get(Target, Mon, nil), {obsproxykill});
                                    false -> nil
                                end,
                                Pr = ring_push(obsstate_ring(St), NowMs, "kill", Id, obsprocess_name(P), "api_kill", 0),
                                NextSt = broadcast_event(obsstate_with_ring(St, al_car(Pr)), al_cdr(Pr)),
                                try_send_reply(
                                    ReplyTo,
                                    {obskillreply, Ref, 200, ("{\"ok\":true,\"killed_id\":" ++ al_str(Id) ++ ",\"name\":" ++ json_str(obsprocess_name(P)) ++ "}")}
                                ),
                                NextSt
                            end
                        end
                    end
                end
            end
        end
    end.

%% Main tail-recursive observer engine actor loop using recv-match TCO for O(1) stack.
% local
% !caps: (!io !actors !try)
% -spec obs_engine_loop(obsstate()) -> atom().
obs_engine_loop(St) ->
    receive
        [down, P, Reason] -> case (is_pid(P) andalso is_atom(Reason)) of
            true -> obs_engine_loop(handle_down_notice(St, al_str(P), Reason));
            false -> obs_engine_loop(St)
        end;
        [exit, P_1, Reason_1] -> case (is_pid(P_1) andalso is_atom(Reason_1)) of
            true -> obs_engine_loop(handle_down_notice(St, al_str(P_1), Reason_1));
            false -> obs_engine_loop(St)
        end;
        [':down', _Ref, P_2, Reason_2] -> case (is_pid(P_2) andalso is_atom(Reason_2)) of
            true -> obs_engine_loop(handle_down_notice(St, al_str(P_2), Reason_2));
            false -> obs_engine_loop(St)
        end;
        {obstargetdown, Target, Reason_3} -> obs_engine_loop(handle_down_notice(St, Target, Reason_3));
        {obssethttpport, ReplyTo, Ref, Port} -> try_send_reply(ReplyTo, {obsack, Ref, true}),
        obs_engine_loop(obsstate_with_http_port(St, Port));
        {obsgethttpport, ReplyTo_1, Ref_1} -> try_send_reply(ReplyTo_1, {obsidreply, Ref_1, obsstate_http_port(St)}),
        obs_engine_loop(St);
        {obsreg, ReplyTo_2, Ref_2, Target_1, Proxy, Name, Role, Tags} -> obs_engine_loop(handle_reg(St, ReplyTo_2, Ref_2, Target_1, Proxy, Name, Role, Tags));
        {obsunreg, ReplyTo_3, Ref_3, Target_2} -> obs_engine_loop(handle_unreg(St, ReplyTo_3, Ref_3, Target_2));
        {obsmetric, ReplyTo_4, Ref_4, Target_3, MsgDelta, LatencyUs} -> obs_engine_loop(handle_metric(St, ReplyTo_4, Ref_4, Target_3, MsgDelta, LatencyUs));
        {obsrecordevent, ReplyTo_5, Ref_5, Kind, PidId, Name_1, Detail, LatencyUs_1} -> obs_engine_loop(handle_record_event(St, ReplyTo_5, Ref_5, Kind, PidId, Name_1, Detail, LatencyUs_1));
        {obsgetprocesses, ReplyTo_6, Ref_6} -> try_send_reply(ReplyTo_6, {obsprocessesreply, Ref_6, state_processes(St)}),
        obs_engine_loop(St);
        {obsgetprocessinfo, ReplyTo_7, Ref_7, Target_4} -> begin
            P2id = obsstate_pid_to_id(St),
            case maps:is_key(Target_4, P2id) of
                true ->
                    Id = maps:get(Target_4, P2id, nil),
                    try_send_reply(
                        ReplyTo_7,
                        {obsprocinforeply, Ref_7, case maps:is_key(Id, obsstate_procs(St)) of
                            true -> maps:get(Id, obsstate_procs(St), nil);
                            false -> nil
                        end}
                    );
                false -> try_send_reply(ReplyTo_7, {obsprocinforeply, Ref_7, nil})
            end
        end,
        obs_engine_loop(St);
        {obsgetsummary, ReplyTo_8, Ref_8} -> begin
            NowMs = elapsed_ms(obsstate_start_ns(St)),
            try_send_reply(ReplyTo_8, {obssummaryreply, Ref_8, compute_summary(St, NowMs)})
        end,
        obs_engine_loop(St);
        {obsgetinternals, ReplyTo_9, Ref_9} -> try_send_reply(
            ReplyTo_9,
            {obsinternalsreply, Ref_9, make_obsinternals(
                obsstate_dead_q_len(St),
                obsstate_sup_dead_count(St),
                obsstate_sup_dead_q_len(St),
                al_len(obsstate_monitored(St))
            )}
        ),
        obs_engine_loop(St);
        {obsregsup, ReplyTo_10, Ref_10, SupPid, Proxy_1, Name_2, Strategy, ParentId, Children, Restarts, Health} -> obs_engine_loop(
            handle_reg_sup(
                St,
                ReplyTo_10,
                Ref_10,
                SupPid,
                Proxy_1,
                Name_2,
                Strategy,
                ParentId,
                Children,
                Restarts,
                Health
            )
        );
        {obsunregsup, ReplyTo_11, Ref_11, SupPid_1} -> obs_engine_loop(handle_unreg_sup(St, ReplyTo_11, Ref_11, SupPid_1));
        {obsrecordrestart, ReplyTo_12, Ref_12, SupId, Detail_1} -> obs_engine_loop(handle_record_restart(St, ReplyTo_12, Ref_12, SupId, Detail_1));
        {obsgettree, ReplyTo_13, Ref_13} -> try_send_reply(ReplyTo_13, {obstreereply, Ref_13, state_supervisors(St)}),
        obs_engine_loop(St);
        {obsgetevents, ReplyTo_14, Ref_14} -> try_send_reply(ReplyTo_14, {obseventsreply, Ref_14, ring_to_list(obsstate_ring(St))}),
        obs_engine_loop(St);
        {obsgetsnapshotjson, ReplyTo_15, Ref_15} -> begin
            NowMs_1 = elapsed_ms(obsstate_start_ns(St)),
            try_send_reply(ReplyTo_15, {obsjsonreply, Ref_15, snapshot_to_json(St, NowMs_1)})
        end,
        obs_engine_loop(St);
        {obsgetsummaryjson, ReplyTo_16, Ref_16} -> begin
            NowMs_2 = elapsed_ms(obsstate_start_ns(St)),
            Opts = obsstate_opts(St),
            try_send_reply(
                ReplyTo_16,
                {obsjsonreply, Ref_16, summary_to_json(compute_summary(St, NowMs_2), obsopts_node_name(Opts), obsopts_allow_kill(Opts))}
            )
        end,
        obs_engine_loop(St);
        {obsgetprocessesjson, ReplyTo_17, Ref_17} -> begin
            NowMs_3 = elapsed_ms(obsstate_start_ns(St)),
            try_send_reply(
                ReplyTo_17,
                {obsjsonreply, Ref_17, processes_to_json_loop(state_processes(St), NowMs_3, nil)}
            )
        end,
        obs_engine_loop(St);
        {obsgettreejson, ReplyTo_18, Ref_18} -> try_send_reply(ReplyTo_18, {obsjsonreply, Ref_18, tree_to_json(St)}),
        obs_engine_loop(St);
        {obsgeteventsjson, ReplyTo_19, Ref_19} -> try_send_reply(
            ReplyTo_19,
            {obsjsonreply, Ref_19, events_to_json_loop(ring_to_list(obsstate_ring(St)), nil)}
        ),
        obs_engine_loop(St);
        {obskillbyid, ReplyTo_20, Ref_20, Id_1, Origin} -> obs_engine_loop(handle_kill_by_id(St, ReplyTo_20, Ref_20, Id_1, Origin));
        {obswsattach, ReplyTo_21, Ref_21, Sub} -> Subs0 = obsstate_ws_subs(St),
        Sk = al_str(Sub),
        Already = maps:is_key(Sk, Subs0),
        Mon1 = case al_truthy(Already) of
            true -> obsstate_monitored(St);
            false -> ensure_monitored(obsstate_monitored(St), Sk, spawn_target_proxy(Sub, self(), Sk), self())
        end,
        Subs1 = case al_truthy(Already) of
            true -> Subs0;
            false -> al_put(Subs0, Sk, al_cons(Sub, 0))
        end,
        NextSt = obsstate_with_monitored(obsstate_with_ws_subs(St, Subs1), Mon1),
        try_send_reply(ReplyTo_21, {obsack, Ref_21, true}),
        obs_engine_loop(NextSt);
        {obswsack, Sub_1} -> Subs0_1 = obsstate_ws_subs(St),
        Sk_1 = al_str(Sub_1),
        case maps:is_key(Sk_1, Subs0_1) of
            true ->
                Ent = maps:get(Sk_1, Subs0_1, nil),
                N = al_cdr(Ent),
                obs_engine_loop(
                    obsstate_with_ws_subs(
                        St,
                        al_put(Subs0_1, Sk_1, al_cons(al_car(Ent), case (N > 0) of
                            true -> al_wrap((N - 1));
                            false -> 0
                        end))
                    )
                );
            false -> obs_engine_loop(St)
        end;
        {obswsdetach, Sub_2} -> Subs0_2 = obsstate_ws_subs(St),
        Sk_2 = al_str(Sub_2),
        Subs1_1 = case maps:is_key(Sk_2, Subs0_2) of
            true -> maps:remove(Sk_2, Subs0_2);
            false -> Subs0_2
        end,
        St1 = obsstate_with_ws_subs(St, Subs1_1),
        Mon1_1 = case al_truthy(target_still_tracked_p(St1, Sk_2)) of
            true -> obsstate_monitored(St1);
            false -> unwatch_target(obsstate_monitored(St1), Sk_2)
        end,
        obs_engine_loop(obsstate_with_monitored(St1, Mon1_1));
        {obspushhttpport, Port_1} -> obs_engine_loop(obsstate_with_http_port(St, Port_1));
        {obsgetengine, ReplyTo_22, Ref_22} -> try_send_reply(ReplyTo_22, {obsenginereply, Ref_22, self()}),
        obs_engine_loop(St);
        {obsrouterstop, ReplyTo_23, Ref_23} -> try_send_reply(ReplyTo_23, {obsack, Ref_23, nil}),
        obs_engine_loop(St);
        {obsengineup, _} -> obs_engine_loop(St);
        {obsshutdown, ReplyTo_24, Ref_24} -> ws_stop_all_loop(maps:keys(obsstate_ws_subs(St)), obsstate_ws_subs(St)),
        unwatch_all_loop(maps:keys(obsstate_monitored(St)), obsstate_monitored(St)),
        try_send_reply(ReplyTo_24, {obsack, Ref_24, true}),
        shutdown
    end.

%% Supervised entry point for the observer engine actor; traps its supervisor's exit signals and announces
%% itself to the router on every (re)start, so only the router ever sees restart handshakes.
% local
% !caps: (!io !actors !try)
% -spec obs_engine_entry(pid(), integer(), obsopts()) -> atom().
obs_engine_entry(Router, StartNs, Opts) ->
    _Trap = acr_supervisor:trap_exit(true),
    Parts = parse_pid_parts(al_str(self())),
    MyNode = case (al_car(Parts) >= 0) of
        true -> al_car(Parts);
        false -> 0
    end,
    (Router ! {obsengineup, self()}),
    obs_engine_loop(
        make_obsstate(
            StartNs,
            Opts,
            0,
            MyNode,
            1,
            1,
            #{},
            #{},
            #{},
            nil,
            nil,
            0,
            0,
            512,
            #{},
            #{},
            nil,
            nil,
            0,
            0,
            256,
            make_empty_ring(obsopts_event_cap(Opts)),
            0,
            0,
            #{}
        )
    ).

%% Stop the engine supervisor (killing any live engine), acknowledge the caller, and end the router.
% local
% !caps: (!io !actors !try)
% -spec router_stop(pid(), pid(), integer()) -> atom().
router_stop(EngSup, ReplyTo, Ref) ->
    (EngSup ! [stop | [self()]]),
    Ok = receive
        ['sup-stopped', P] when (P =:= EngSup) -> true
    after 5000 ->
        nil
    end,
    try_send_reply(ReplyTo, {obsack, Ref, Ok}),
    stopped.

%% Adopt a newly (re)started engine: monitor it, replay the bound HTTP port, and resume forwarding.
% local
% !caps: (!io !actors !try)
% -spec router_adopt(pid(), integer(), pid()) -> atom().
router_adopt(EngSup, Port, Engine) ->
    erlang:monitor(process, Engine),
    case (Port > 0) of
        true -> try_send_engine(Engine, {obspushhttpport, Port});
        false -> nil
    end,
    router_loop(EngSup, Port, Engine).

%% No live engine (startup or restart in progress): answer stop, adopt the next engine, and drop notices,
%% leaving every client command queued so it reaches the restarted engine instead of a dead pid.
% local
% !caps: (!io !actors !try)
% -spec router_wait(pid(), integer()) -> atom().
router_wait(EngSup, Port) ->
    receive
        {obsengineup, P} -> router_adopt(EngSup, Port, P);
        {obsrouterstop, ReplyTo, Ref} -> router_stop(EngSup, ReplyTo, Ref);
        ['sup-max-restarts', _, _, _] -> 'engine-gone';
        [down, _, _] -> router_wait(EngSup, Port);
        ['sup-ready', _, _] -> router_wait(EngSup, Port);
        ['child-done', _, _] -> router_wait(EngSup, Port);
        ['child-restarted', _, _, _, _] -> router_wait(EngSup, Port)
    end.

%% Live engine: answer router-level requests, track the bound HTTP port, fall back to waiting when the
%% engine dies, and forward every client ObsCmd with full static type safety (replies flow straight to caller).
% local
% !caps: (!io !actors !try)
% -spec router_loop(pid(), integer(), pid()) -> atom().
router_loop(EngSup, Port, Engine) ->
    receive
        {obsengineup, P} -> router_adopt(EngSup, Port, P);
        {obsrouterstop, ReplyTo, Ref} -> router_stop(EngSup, ReplyTo, Ref);
        {obsgetengine, ReplyTo_1, Ref_1} -> try_send_reply(ReplyTo_1, {obsenginereply, Ref_1, Engine}),
        router_loop(EngSup, Port, Engine);
        {obssethttpport, ReplyTo_2, Ref_2, P_1} -> try_send_engine(Engine, {obssethttpport, ReplyTo_2, Ref_2, P_1}),
        router_loop(EngSup, P_1, Engine);
        [down, P_2, _] when (P_2 =:= Engine) -> router_wait(EngSup, Port);
        ['sup-max-restarts', _, _, _] -> 'engine-gone';
        [down, _, _] -> router_loop(EngSup, Port, Engine);
        ['sup-ready', _, _] -> router_loop(EngSup, Port, Engine);
        ['child-done', _, _] -> router_loop(EngSup, Port, Engine);
        ['child-restarted', _, _, _, _] -> router_loop(EngSup, Port, Engine);
        {obsgethttpport, Rt, R} -> try_send_engine(Engine, {obsgethttpport, Rt, R}),
        router_loop(EngSup, Port, Engine);
        {obsreg, Rt_1, R_1, Pk, Px, Nm, Ro, Tg} -> try_send_engine(Engine, {obsreg, Rt_1, R_1, Pk, Px, Nm, Ro, Tg}),
        router_loop(EngSup, Port, Engine);
        {obsunreg, Rt_2, R_2, Pk_1} -> try_send_engine(Engine, {obsunreg, Rt_2, R_2, Pk_1}),
        router_loop(EngSup, Port, Engine);
        {obsmetric, Rt_3, R_3, Pk_2, D, L} -> try_send_engine(Engine, {obsmetric, Rt_3, R_3, Pk_2, D, L}),
        router_loop(EngSup, Port, Engine);
        {obsrecordevent, Rt_4, R_4, K, Pid, Nm_1, Det, L_1} -> try_send_engine(Engine, {obsrecordevent, Rt_4, R_4, K, Pid, Nm_1, Det, L_1}),
        router_loop(EngSup, Port, Engine);
        {obsgetprocesses, Rt_5, R_5} -> try_send_engine(Engine, {obsgetprocesses, Rt_5, R_5}),
        router_loop(EngSup, Port, Engine);
        {obsgetprocessinfo, Rt_6, R_6, Pk_3} -> try_send_engine(Engine, {obsgetprocessinfo, Rt_6, R_6, Pk_3}),
        router_loop(EngSup, Port, Engine);
        {obsgetsummary, Rt_7, R_7} -> try_send_engine(Engine, {obsgetsummary, Rt_7, R_7}),
        router_loop(EngSup, Port, Engine);
        {obsgetinternals, Rt_8, R_8} -> try_send_engine(Engine, {obsgetinternals, Rt_8, R_8}),
        router_loop(EngSup, Port, Engine);
        {obsregsup, Rt_9, R_9, Pk_4, Px_1, Nm_2, St, Pid_1, Ch, Rs, Hl} -> try_send_engine(Engine, {obsregsup, Rt_9, R_9, Pk_4, Px_1, Nm_2, St, Pid_1, Ch, Rs, Hl}),
        router_loop(EngSup, Port, Engine);
        {obsunregsup, Rt_10, R_10, Pk_5} -> try_send_engine(Engine, {obsunregsup, Rt_10, R_10, Pk_5}),
        router_loop(EngSup, Port, Engine);
        {obsrecordrestart, Rt_11, R_11, Sid, Det_1} -> try_send_engine(Engine, {obsrecordrestart, Rt_11, R_11, Sid, Det_1}),
        router_loop(EngSup, Port, Engine);
        {obsgettree, Rt_12, R_12} -> try_send_engine(Engine, {obsgettree, Rt_12, R_12}),
        router_loop(EngSup, Port, Engine);
        {obsgetevents, Rt_13, R_13} -> try_send_engine(Engine, {obsgetevents, Rt_13, R_13}),
        router_loop(EngSup, Port, Engine);
        {obsgetsnapshotjson, Rt_14, R_14} -> try_send_engine(Engine, {obsgetsnapshotjson, Rt_14, R_14}),
        router_loop(EngSup, Port, Engine);
        {obsgetsummaryjson, Rt_15, R_15} -> try_send_engine(Engine, {obsgetsummaryjson, Rt_15, R_15}),
        router_loop(EngSup, Port, Engine);
        {obsgetprocessesjson, Rt_16, R_16} -> try_send_engine(Engine, {obsgetprocessesjson, Rt_16, R_16}),
        router_loop(EngSup, Port, Engine);
        {obsgettreejson, Rt_17, R_17} -> try_send_engine(Engine, {obsgettreejson, Rt_17, R_17}),
        router_loop(EngSup, Port, Engine);
        {obsgeteventsjson, Rt_18, R_18} -> try_send_engine(Engine, {obsgeteventsjson, Rt_18, R_18}),
        router_loop(EngSup, Port, Engine);
        {obskillbyid, Rt_19, R_19, Id, Orig} -> try_send_engine(Engine, {obskillbyid, Rt_19, R_19, Id, Orig}),
        router_loop(EngSup, Port, Engine);
        {obswsattach, Rt_20, R_20, Sub} -> try_send_engine(Engine, {obswsattach, Rt_20, R_20, Sub}),
        router_loop(EngSup, Port, Engine);
        {obswsack, Sub_1} -> try_send_engine(Engine, {obswsack, Sub_1}),
        router_loop(EngSup, Port, Engine);
        {obswsdetach, Sub_2} -> try_send_engine(Engine, {obswsdetach, Sub_2}),
        router_loop(EngSup, Port, Engine);
        {obsshutdown, Rt_21, R_21} -> try_send_engine(Engine, {obsshutdown, Rt_21, R_21}),
        router_loop(EngSup, Port, Engine);
        {obspushhttpport, P_3} -> try_send_engine(Engine, {obspushhttpport, P_3}),
        router_loop(EngSup, Port, Engine);
        {obstargetdown, Pk_6, Why} -> try_send_engine(Engine, {obstargetdown, Pk_6, Why}),
        router_loop(EngSup, Port, Engine)
    end.

%% Router actor entry: owns the engine supervisor, so its ready/restart notices and every engine restart
%% announcement reach only the router and never the mailbox of the actor that started the observer.
% local
% !caps: (!io !actors !try)
% -spec obs_router_entry(integer(), obsopts()) -> atom().
obs_router_entry(StartNs, Opts) ->
    Me = self(),
    Specs = [acr_supervisor:acr_child_spec('obs-engine', fun() -> obs_engine_entry(Me, StartNs, Opts) end)],
    EngSup = acr_supervisor:start_supervisor_typed_opts('one-for-one', Specs, 5, 60),
    router_wait(EngSup, 0).

%% Generate a fresh positive 61-bit fixnum correlation reference for an engine RPC.
% local
% !caps: !io
% -spec next_rpc_ref() -> integer().
next_rpc_ref() ->
    Ns = al_mod(sys_time_ns(), 1000000000000000),
    al_wrap((1 + case (Ns < 0) of
    true -> al_wrap((0 - Ns));
    false -> Ns
end)).

%% Await the ObsReply matching correlation ref within timeout-ms, returning nil on timeout.
% local
% !caps: !actors
% -spec await_obs_reply_opt(integer(), integer()) -> obsreply() | nil.
await_obs_reply_opt(Ref, TimeoutMs) ->
    receive
        {obsack, R, Ok} when (R =:= Ref) -> {obsack, R, Ok};
        {obsidreply, R_1, Id} when (R_1 =:= Ref) -> {obsidreply, R_1, Id};
        {obsprocessesreply, R_2, Ps} when (R_2 =:= Ref) -> {obsprocessesreply, R_2, Ps};
        {obsprocinforeply, R_3, P} when (R_3 =:= Ref) -> {obsprocinforeply, R_3, P};
        {obssummaryreply, R_4, S} when (R_4 =:= Ref) -> {obssummaryreply, R_4, S};
        {obsinternalsreply, R_5, Iv} when (R_5 =:= Ref) -> {obsinternalsreply, R_5, Iv};
        {obstreereply, R_6, Ns} when (R_6 =:= Ref) -> {obstreereply, R_6, Ns};
        {obseventsreply, R_7, Evs} when (R_7 =:= Ref) -> {obseventsreply, R_7, Evs};
        {obsjsonreply, R_8, J} when (R_8 =:= Ref) -> {obsjsonreply, R_8, J};
        {obskillreply, R_9, St, J_1} when (R_9 =:= Ref) -> {obskillreply, R_9, St, J_1};
        {obsenginereply, R_10, E} when (R_10 =:= Ref) -> {obsenginereply, R_10, E}
    after TimeoutMs ->
        nil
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

%% Await ObsReply matching ref from target up to rem ms, fast-failing if target exits (zero leaked monitors).
% local
% !caps: !actors
% -spec await_obs_reply_on(pid(), integer(), integer(), integer()) -> obsreply() | nil.
await_obs_reply_on(Target, Ref, Slice, Rem) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = await_obs_reply_opt(Ref, W),
    case (not (Got =:= nil orelse Got =:= [])) of
        true -> Got;
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> nil;
            false -> case al_truthy(a___acr_rt_pid_alive(Target)) of
                true -> await_obs_reply_on(
                    Target,
                    Ref,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 250
                    end,
                    al_wrap((Rem - W))
                );
                false -> await_obs_reply_opt(Ref, 0)
            end
        end
    end.

%% Await the ObsReply matching correlation ref from target with a 5s safety timeout, raising on timeout/dead target.
% local
% !caps: !actors
% -spec await_obs_reply(pid(), integer()) -> obsreply().
await_obs_reply(Target, Ref) ->
    _XarT18Tmp762 = await_obs_reply_on(Target, Ref, 25, 5000),
    case (_XarT18Tmp762 =:= nil orelse _XarT18Tmp762 =:= false) of
        true -> error("acr_observer: engine rpc timeout");
        false ->
            Rep = _XarT18Tmp762,
            Rep
    end.

%% Fetch a JSON string reply from engine with correlated ref, returning nil if engine is unavailable.
% local
% !caps: (!actors !try)
% -spec rpc_json_opt(pid(), integer(), obscmd(), integer()) -> string() | nil.
rpc_json_opt(Engine, Ref, Cmd, TimeoutMs) ->
    case ((not al_truthy(a___acr_rt_pid_alive(Engine))) orelse
        (not al_truthy(try_send_engine(Engine, Cmd)))) of
        true -> nil;
        false ->
            _XarT18Tmp762 = await_obs_reply_on(Engine, Ref, 25, TimeoutMs),
            case (_XarT18Tmp762 =:= nil orelse _XarT18Tmp762 =:= false) of
                true -> nil;
                false ->
                    Rep = _XarT18Tmp762,
                    case Rep of
                        {obsjsonreply, _, J} -> J;
                        _ -> nil
                    end
            end
    end.

%% Pre-render the fixed table skeleton from trusted literal column labels and a body id.
% @macro
obs_dashboard_table(BodyId, Labels) ->
    Cells = fun(Loop, Remaining, Acc) -> case (Remaining =:= nil orelse Remaining =:= []) of
            true -> Acc;
            false -> Loop(Loop, al_cdr(Remaining), (Acc ++ "<th>" ++ al_car(Remaining) ++ "</th>"))
        end end,
    (Cells(Cells, Labels, "<table><thead><tr>") ++ "</tr></thead><tbody id=\"" ++ BodyId ++ "\"></tbody></table>").

%% Render the self-contained HTML+CSS+JS Erlang :observer-style dashboard with XSS-safe node name.
% local
% -spec render_dashboard_html(obsopts(), integer(), string()) -> string().
render_dashboard_html(Opts, WsPort, KillToken) ->
    SafeNode = obs_html_escape(obsopts_node_name(Opts)),
    KillFlag = case al_truthy(obsopts_allow_kill(Opts)) of
        true -> "true";
        false -> "false"
    end,
    JsToken = json_str(
        case al_truthy(obsopts_allow_kill(Opts)) of
            true -> KillToken;
            false -> ""
        end
    ),
    bytes_concat(
        [
            "<!DOCTYPE html><html lang=\"en\"><head><meta charset=\"utf-8\">",
            "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">",
            "<title>Alien ACR Observer - ",
            SafeNode,
            "</title>",
            "<style>",
            "body{margin:0;font-family:ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;",
            "background:#0f172a;color:#e2e8f0;padding:18px;}",
            "h1{margin:0 0 6px;font-size:20px;color:#38bdf8;}",
            "h2{margin:20px 0 8px;font-size:15px;color:#94a3b8;text-transform:uppercase;letter-spacing:.06em;}",
            ".bar{display:flex;justify-content:space-between;align-items:center;margin-bottom:14px;}",
            ".badge{padding:3px 9px;border-radius:999px;font-size:12px;background:#1e293b;border:1px solid #334155;}",
            ".ok{color:#4ade80;border-color:#166534;background:#052e16;}",
            ".bad{color:#f87171;border-color:#991b1b;background:#450a0a;}",
            ".cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(145px,1fr));gap:10px;}",
            ".card{background:#1e293b;border:1px solid #334155;border-radius:8px;padding:10px 12px;}",
            ".card .k{font-size:11px;color:#94a3b8;text-transform:uppercase;}",
            ".card .v{font-size:22px;font-weight:700;margin-top:4px;color:#f8fafc;}",
            "table{width:100%;border-collapse:collapse;background:#1e293b;border-radius:8px;overflow:hidden;font-size:13px;}",
            "th,td{text-align:left;padding:7px 10px;border-bottom:1px solid #334155;}",
            "th{background:#0b1220;color:#94a3b8;font-weight:600;}",
            ".tree{background:#1e293b;border:1px solid #334155;border-radius:8px;padding:10px 14px;font-size:13px;}",
            ".node{margin:4px 0 4px 14px;padding-left:8px;border-left:2px solid #334155;}",
            "button{background:#0284c7;color:#fff;border:0;border-radius:6px;padding:5px 10px;cursor:pointer;font-family:inherit;}",
            "button.kill{background:#dc2626;padding:3px 8px;font-size:12px;}",
            "</style></head><body>",
            "<div class=\"bar\"><div><h1>Alien ACR Observer: ",
            SafeNode,
            "</h1></div>",
            "<div><span id=\"conn\" class=\"badge\">Polling</span> ",
            "<button onclick=\"refreshAll()\">Refresh</button></div></div>",
            "<div class=\"cards\" id=\"cards\"></div>",
            "<h2>Processes / Actors</h2>",
            obs_dashboard_table(
                "procs",
                ["ID", "Name", "Role", "Status", "Tags", "Msgs", "Lat(us)", "Uptime(ms)", "Exit", "Action"]
            ),
            "<h2>Supervisor Tree</h2><div class=\"tree\" id=\"tree\"></div>",
            "<h2>Recent Events</h2>",
            obs_dashboard_table("events", ["Seq", "Time(ms)", "Kind", "Actor", "Detail", "Lat(us)"]),
            "<script>",
            "const WS_PORT=",
            al_str(WsPort),
            ";const ALLOW_KILL=",
            KillFlag,
            ";const KILL_TOKEN=",
            JsToken,
            ";",
            "function escHtml(s){return String(s==null?'':s).replace(/&/g,'&amp;').replace(/</g,'&lt;')",
            ".replace(/>/g,'&gt;').replace(/\"/g,'&quot;').replace(/'/g,'&#39;');}",
            "function renderSummary(s){",
            "const items=[['Live',s.live],['Dead',s.dead],['Crashes',s.crashes],['Messages',s.total_messages],",
            "['Throughput/s',s.throughput_per_sec],['Uptime(ms)',s.uptime_ms],['Supervisors',s.supervisors],",
            "['Events',s.event_count+'/'+s.event_cap]];",
            "document.getElementById('cards').innerHTML=items.map(([k,v])=>",
            "'<div class=\"card\"><div class=\"k\">'+escHtml(k)+'</div><div class=\"v\">'+escHtml(v)+'</div></div>').join('');}",
            "function renderProcs(ps){",
            "document.getElementById('procs').innerHTML=ps.map(p=>{",
            "const st=p.status==='alive'?'<span class=\"badge ok\">alive</span>':'<span class=\"badge bad\">dead</span>';",
            "const act=(ALLOW_KILL&&p.status==='alive')?",
            "'<button class=\"kill\" onclick=\"killPid('+Number(p.id)+')\">Kill</button>':'-';",
            "return '<tr><td>'+escHtml(p.pid)+'</td><td>'+escHtml(p.name)+'</td><td>'+escHtml(p.role)+'</td>'",
            "+'<td>'+st+'</td><td>'+escHtml((p.tags||[]).join(', '))+'</td><td>'+escHtml(p.msg_count)+'</td>'",
            "+'<td>'+escHtml(p.latency_us)+'</td><td>'+escHtml(p.uptime_ms)+'</td><td>'+escHtml(p.exit_reason)+'</td>'",
            "+'<td>'+act+'</td></tr>';}).join('');}",
            "function renderNode(n){",
            "const kids=(n.children||[]).map(c=>'<div class=\"node\">['+escHtml(c.status)+'] '+escHtml(c.name)",
            "+' ('+escHtml(c.role)+', #'+escHtml(c.id)+')</div>').join('');",
            "const subs=(n.sub_supervisors||[]).map(renderNode).join('');",
            "return '<div class=\"node\"><b>'+escHtml(n.name)+'</b> ('+escHtml(n.strategy)+', restarts='",
            "+escHtml(n.restarts)+', health='+escHtml(n.health)+')'+kids+subs+'</div>';}",
            "function renderTree(t){document.getElementById('tree').innerHTML=t.length?t.map(renderNode).join(''):'<i>No supervisors registered</i>';}",
            "function renderEvents(evs){",
            "document.getElementById('events').innerHTML=evs.slice().reverse().map(e=>",
            "'<tr><td>'+escHtml(e.seq)+'</td><td>'+escHtml(e.ts_ms)+'</td><td>'+escHtml(e.kind)+'</td>'",
            "+'<td>'+escHtml(e.name)+'</td><td>'+escHtml(e.detail)+'</td><td>'+escHtml(e.latency_us)+'</td></tr>').join('');}",
            "async function killPid(id){await fetch('/api/kill?pid='+encodeURIComponent(id),{method:'POST',headers:{'X-Observer-Token':KILL_TOKEN}});refreshAll();}",
            "async function refreshAll(){",
            "const [s,p,t,e]=await Promise.all(['/api/summary','/api/processes','/api/tree','/api/events'].map(u=>fetch(u).then(r=>r.json())));",
            "renderSummary(s);renderProcs(p);renderTree(t);renderEvents(e);}",
            "function connectWs(){if(!WS_PORT)return;try{",
            "const ws=new WebSocket('ws://'+location.hostname+':'+WS_PORT+'/ws');",
            "ws.onopen=()=>{const b=document.getElementById('conn');b.textContent='Live WS';b.className='badge ok';};",
            "ws.onmessage=(m)=>{try{const d=JSON.parse(m.data);if(d.type==='snapshot'){",
            "renderSummary(d.summary);renderProcs(d.processes);renderTree(d.tree);renderEvents(d.events);",
            "}else{refreshAll();}}catch(_){}};",
            "ws.onclose=()=>{const b=document.getElementById('conn');b.textContent='Polling';b.className='badge';};",
            "}catch(_){}}",
            "refreshAll();connectWs();setInterval(refreshAll,2000);",
            "</script></body></html>"
        ]
    ).

%% Build an HTTP response record with standard security headers and JSON content-type.
% local
% -spec http_json_resp(integer(), string()) -> acr_http:httpresp().
http_json_resp(Status, Body) ->
    acr_http:acr_http_response(
        Status,
        #{"content-type" => "application/json; charset=utf-8", "cache-control" => "no-store"},
        Body
    ).

%% Build an HTML HTTP response record with XSS-safe headers.
% local
% -spec http_html_resp(integer(), string()) -> acr_http:httpresp().
http_html_resp(Status, Body) ->
    acr_http:acr_http_response(
        Status,
        #{"content-type" => "text/html; charset=utf-8", "cache-control" => "no-store"},
        Body
    ).

%% Extract lowercase HTTP header hname from request record req, returning "" if absent.
% local
% -spec req_header(acr_http:httpreq(), string()) -> string().
req_header(Req, Hname) ->
    _XarT18Tmp762 = Req,
    _XarT18Tmp763 = is_map(_XarT18Tmp762),
    _XarT18Tmp764 = case al_truthy(_XarT18Tmp763) of
        true -> maps:get(':headers', _XarT18Tmp762, nil);
        false -> nil
    end,
    _XarT18Tmp765 = case al_truthy(_XarT18Tmp763) of
        true ->
            case (_XarT18Tmp764 =:= nil orelse _XarT18Tmp764 =:= false) of
                true -> is_map_key(':headers', _XarT18Tmp762);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp763) andalso al_truthy(_XarT18Tmp765)) of
        true ->
            Hdrs = _XarT18Tmp764,
            _XarT18Tmp762_1 = maps:get(Hname, Hdrs, nil),
            case (_XarT18Tmp762_1 =:= nil orelse _XarT18Tmp762_1 =:= false) of
                true -> "";
                false ->
                    Val = _XarT18Tmp762_1,
                    case is_list(Val) of
                        true -> Val;
                        false -> ""
                    end
            end;
        false -> erlang:error(match_failure)
    end.

%% Report whether request record req carries header hname at all, so an empty value is told apart from absence.
% local
% -spec req_has_header(acr_http:httpreq(), string()) -> boolean().
req_has_header(Req, Hname) ->
    _XarT18Tmp762 = Req,
    _XarT18Tmp763 = is_map(_XarT18Tmp762),
    _XarT18Tmp764 = case al_truthy(_XarT18Tmp763) of
        true -> maps:get(':headers', _XarT18Tmp762, nil);
        false -> nil
    end,
    _XarT18Tmp765 = case al_truthy(_XarT18Tmp763) of
        true ->
            case (_XarT18Tmp764 =:= nil orelse _XarT18Tmp764 =:= false) of
                true -> is_map_key(':headers', _XarT18Tmp762);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp763) andalso al_truthy(_XarT18Tmp765)) of
        true ->
            Hdrs = _XarT18Tmp764,
            maps:is_key(Hname, Hdrs);
        false -> erlang:error(match_failure)
    end.

%% Dispatch a read-only JSON RPC to engine, returning 503 cleanly if the engine is stopped/unavailable.
% local
% !caps: (!actors !try)
% -spec http_json_rpc_resp(pid(), integer(), obscmd()) -> acr_http:httpresp().
http_json_rpc_resp(Engine, Ref, Cmd) ->
    _XarT18Tmp762 = rpc_json_opt(Engine, Ref, Cmd, 1500),
    case (_XarT18Tmp762 =:= nil orelse _XarT18Tmp762 =:= false) of
        true -> http_json_resp(503, "{\"ok\":false,\"error\":\"engine_unavailable\"}");
        false ->
            Body = _XarT18Tmp762,
            http_json_resp(200, Body)
    end.

%% Handle POST /api/kill?pid=<id> enforcing allow-kill, Origin check, constant-time token, and safe PID parsing.
% local
% !caps: (!io !actors !try)
% -spec handle_http_kill(pid(), obsopts(), string(), string(), string(), string()) -> acr_http:httpresp().
handle_http_kill(Engine, Opts, KillToken, Query, Origin, ReqTok) ->
    case (not al_truthy(obsopts_allow_kill(Opts))) of
        true -> http_json_resp(403, "{\"ok\":false,\"error\":\"kill_disabled\"}");
        false -> case (not al_truthy(origin_loopback_syntax_p(Origin))) of
            true -> http_json_resp(403, "{\"ok\":false,\"error\":\"forbidden_origin\"}");
            false -> case (not al_truthy(const_time_eq_p(ReqTok, KillToken))) of
                true -> http_json_resp(403, "{\"ok\":false,\"error\":\"invalid_token\"}");
                false -> case parse_unique_query_param(Query, "pid") of
                    _ -> http_json_resp(400, "{\"ok\":false,\"error\":\"missing_pid\"}");
                    _ -> http_json_resp(400, "{\"ok\":false,\"error\":\"duplicate_pid\"}");
                    _ -> Id = parse_pos_i64('raw-id'),
                    case (Id =< 0) of
                        true -> http_json_resp(400, "{\"ok\":false,\"error\":\"invalid_pid\"}");
                        false ->
                            Ref = next_rpc_ref(),
                            case ((not al_truthy(a___acr_rt_pid_alive(Engine))) orelse
                                (not al_truthy(try_send_engine(Engine, {obskillbyid, self(), Ref, Id, Origin})))) of
                                true -> http_json_resp(503, "{\"ok\":false,\"error\":\"engine_unavailable\"}");
                                false ->
                                    _XarT18Tmp762 = await_obs_reply_on(Engine, Ref, 25, 1500),
                                    case (_XarT18Tmp762 =:= nil orelse _XarT18Tmp762 =:= false) of
                                        true -> http_json_resp(503, "{\"ok\":false,\"error\":\"engine_unavailable\"}");
                                        false ->
                                            Rep = _XarT18Tmp762,
                                            case Rep of
                                                {obskillreply, _, St, Body} -> http_json_resp(St, Body);
                                                _ -> http_json_resp(500, "{\"ok\":false,\"error\":\"internal_error\"}")
                                            end
                                    end
                            end
                    end;
                    _ -> nil
                end
            end
        end
    end.

%% Dispatch one observer HTTP request to the dashboard HTML, a JSON API, or the opt-in /api/kill.
%% A top-level dispatcher keeps the server's handler a statically effect-checked call, not a dynamic one.
% local
% !caps: (!io !actors !try)
% -spec obs_http_dispatch(pid(), obsopts(), string(), string(), acr_http:httpreq()) -> acr_http:httpresp().
obs_http_dispatch(Engine, Opts, KillToken, HtmlBody, Req) ->
    case (not al_truthy(host_header_ok_p(req_has_header(Req, "host"), req_header(Req, "host")))) of
        true -> http_json_resp(403, "{\"ok\":false,\"error\":\"forbidden_host\"}");
        false ->
            _XarT18Tmp762 = Req,
            _XarT18Tmp763 = is_map(_XarT18Tmp762),
            _XarT18Tmp764 = case al_truthy(_XarT18Tmp763) of
                true -> maps:get(':method', _XarT18Tmp762, nil);
                false -> nil
            end,
            _XarT18Tmp765 = case al_truthy(_XarT18Tmp763) of
                true ->
                    case (_XarT18Tmp764 =:= nil orelse _XarT18Tmp764 =:= false) of
                        true -> is_map_key(':method', _XarT18Tmp762);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp766 = case (al_truthy(_XarT18Tmp763) andalso al_truthy(_XarT18Tmp765)) of
                true ->
                    (_XarT18Tmp764 =:= "GET");
                false -> nil
            end,
            _XarT18Tmp767 = case al_truthy(_XarT18Tmp766) of
                true -> maps:get(':path', _XarT18Tmp762, nil);
                false -> nil
            end,
            _XarT18Tmp768 = case al_truthy(_XarT18Tmp766) of
                true ->
                    case (_XarT18Tmp767 =:= nil orelse _XarT18Tmp767 =:= false) of
                        true -> is_map_key(':path', _XarT18Tmp762);
                        false -> true
                    end;
                false -> nil
            end,
            case ((al_truthy(_XarT18Tmp766) andalso al_truthy(_XarT18Tmp768)) andalso (_XarT18Tmp767 =:= "/")) of
                true -> http_html_resp(200, HtmlBody);
                false ->
                    _XarT18Tmp763_1 = is_map(_XarT18Tmp762),
                    _XarT18Tmp764_1 = case al_truthy(_XarT18Tmp763_1) of
                        true -> maps:get(':method', _XarT18Tmp762, nil);
                        false -> nil
                    end,
                    _XarT18Tmp765_1 = case al_truthy(_XarT18Tmp763_1) of
                        true ->
                            case (_XarT18Tmp764_1 =:= nil orelse _XarT18Tmp764_1 =:= false) of
                                true -> is_map_key(':method', _XarT18Tmp762);
                                false -> true
                            end;
                        false -> nil
                    end,
                    _XarT18Tmp766_1 = case (al_truthy(_XarT18Tmp763_1) andalso al_truthy(_XarT18Tmp765_1)) of
                        true ->
                            (_XarT18Tmp764_1 =:= "GET");
                        false -> nil
                    end,
                    _XarT18Tmp767_1 = case al_truthy(_XarT18Tmp766_1) of
                        true -> maps:get(':path', _XarT18Tmp762, nil);
                        false -> nil
                    end,
                    _XarT18Tmp768_1 = case al_truthy(_XarT18Tmp766_1) of
                        true ->
                            case (_XarT18Tmp767_1 =:= nil orelse _XarT18Tmp767_1 =:= false) of
                                true -> is_map_key(':path', _XarT18Tmp762);
                                false -> true
                            end;
                        false -> nil
                    end,
                    case ((al_truthy(_XarT18Tmp766_1) andalso al_truthy(_XarT18Tmp768_1)) andalso
                        (_XarT18Tmp767_1 =:= "/api/summary")) of
                        true ->
                            Ref = next_rpc_ref(),
                            http_json_rpc_resp(Engine, Ref, {obsgetsummaryjson, self(), Ref});
                        false ->
                            _XarT18Tmp763_2 = is_map(_XarT18Tmp762),
                            _XarT18Tmp764_2 = case al_truthy(_XarT18Tmp763_2) of
                                true -> maps:get(':method', _XarT18Tmp762, nil);
                                false -> nil
                            end,
                            _XarT18Tmp765_2 = case al_truthy(_XarT18Tmp763_2) of
                                true ->
                                    case (_XarT18Tmp764_2 =:= nil orelse _XarT18Tmp764_2 =:= false) of
                                        true -> is_map_key(':method', _XarT18Tmp762);
                                        false -> true
                                    end;
                                false -> nil
                            end,
                            _XarT18Tmp766_2 = case (al_truthy(_XarT18Tmp763_2) andalso al_truthy(_XarT18Tmp765_2)) of
                                true ->
                                    (_XarT18Tmp764_2 =:= "GET");
                                false -> nil
                            end,
                            _XarT18Tmp767_2 = case al_truthy(_XarT18Tmp766_2) of
                                true -> maps:get(':path', _XarT18Tmp762, nil);
                                false -> nil
                            end,
                            _XarT18Tmp768_2 = case al_truthy(_XarT18Tmp766_2) of
                                true ->
                                    case (_XarT18Tmp767_2 =:= nil orelse _XarT18Tmp767_2 =:= false) of
                                        true -> is_map_key(':path', _XarT18Tmp762);
                                        false -> true
                                    end;
                                false -> nil
                            end,
                            case ((al_truthy(_XarT18Tmp766_2) andalso al_truthy(_XarT18Tmp768_2)) andalso
                                (_XarT18Tmp767_2 =:= "/api/processes")) of
                                true ->
                                    Ref_1 = next_rpc_ref(),
                                    http_json_rpc_resp(Engine, Ref_1, {obsgetprocessesjson, self(), Ref_1});
                                false ->
                                    _XarT18Tmp763_3 = is_map(_XarT18Tmp762),
                                    _XarT18Tmp764_3 = case al_truthy(_XarT18Tmp763_3) of
                                        true -> maps:get(':method', _XarT18Tmp762, nil);
                                        false -> nil
                                    end,
                                    _XarT18Tmp765_3 = case al_truthy(_XarT18Tmp763_3) of
                                        true ->
                                            case (_XarT18Tmp764_3 =:= nil orelse _XarT18Tmp764_3 =:= false) of
                                                true -> is_map_key(':method', _XarT18Tmp762);
                                                false -> true
                                            end;
                                        false -> nil
                                    end,
                                    _XarT18Tmp766_3 = case (al_truthy(_XarT18Tmp763_3) andalso al_truthy(_XarT18Tmp765_3)) of
                                        true ->
                                            (_XarT18Tmp764_3 =:= "GET");
                                        false -> nil
                                    end,
                                    _XarT18Tmp767_3 = case al_truthy(_XarT18Tmp766_3) of
                                        true -> maps:get(':path', _XarT18Tmp762, nil);
                                        false -> nil
                                    end,
                                    _XarT18Tmp768_3 = case al_truthy(_XarT18Tmp766_3) of
                                        true ->
                                            case (_XarT18Tmp767_3 =:= nil orelse _XarT18Tmp767_3 =:= false) of
                                                true -> is_map_key(':path', _XarT18Tmp762);
                                                false -> true
                                            end;
                                        false -> nil
                                    end,
                                    case ((al_truthy(_XarT18Tmp766_3) andalso al_truthy(_XarT18Tmp768_3)) andalso
                                        (_XarT18Tmp767_3 =:= "/api/tree")) of
                                        true ->
                                            Ref_2 = next_rpc_ref(),
                                            http_json_rpc_resp(Engine, Ref_2, {obsgettreejson, self(), Ref_2});
                                        false ->
                                            _XarT18Tmp763_4 = is_map(_XarT18Tmp762),
                                            _XarT18Tmp764_4 = case al_truthy(_XarT18Tmp763_4) of
                                                true -> maps:get(':method', _XarT18Tmp762, nil);
                                                false -> nil
                                            end,
                                            _XarT18Tmp765_4 = case al_truthy(_XarT18Tmp763_4) of
                                                true ->
                                                    case (_XarT18Tmp764_4 =:= nil orelse _XarT18Tmp764_4 =:= false) of
                                                        true -> is_map_key(':method', _XarT18Tmp762);
                                                        false -> true
                                                    end;
                                                false -> nil
                                            end,
                                            _XarT18Tmp766_4 = case (al_truthy(_XarT18Tmp763_4) andalso al_truthy(_XarT18Tmp765_4)) of
                                                true ->
                                                    (_XarT18Tmp764_4 =:= "GET");
                                                false -> nil
                                            end,
                                            _XarT18Tmp767_4 = case al_truthy(_XarT18Tmp766_4) of
                                                true -> maps:get(':path', _XarT18Tmp762, nil);
                                                false -> nil
                                            end,
                                            _XarT18Tmp768_4 = case al_truthy(_XarT18Tmp766_4) of
                                                true ->
                                                    case (_XarT18Tmp767_4 =:= nil orelse _XarT18Tmp767_4 =:= false) of
                                                        true -> is_map_key(':path', _XarT18Tmp762);
                                                        false -> true
                                                    end;
                                                false -> nil
                                            end,
                                            case ((al_truthy(_XarT18Tmp766_4) andalso al_truthy(_XarT18Tmp768_4)) andalso
                                                (_XarT18Tmp767_4 =:= "/api/events")) of
                                                true ->
                                                    Ref_3 = next_rpc_ref(),
                                                    http_json_rpc_resp(Engine, Ref_3, {obsgeteventsjson, self(), Ref_3});
                                                false ->
                                                    _XarT18Tmp763_5 = is_map(_XarT18Tmp762),
                                                    _XarT18Tmp764_5 = case al_truthy(_XarT18Tmp763_5) of
                                                        true -> maps:get(':method', _XarT18Tmp762, nil);
                                                        false -> nil
                                                    end,
                                                    _XarT18Tmp765_5 = case al_truthy(_XarT18Tmp763_5) of
                                                        true ->
                                                            case (_XarT18Tmp764_5 =:= nil orelse _XarT18Tmp764_5 =:= false) of
                                                                true -> is_map_key(':method', _XarT18Tmp762);
                                                                false -> true
                                                            end;
                                                        false -> nil
                                                    end,
                                                    _XarT18Tmp766_5 = case (al_truthy(_XarT18Tmp763_5) andalso al_truthy(_XarT18Tmp765_5)) of
                                                        true ->
                                                            (_XarT18Tmp764_5 =:= "POST");
                                                        false -> nil
                                                    end,
                                                    _XarT18Tmp767_5 = case al_truthy(_XarT18Tmp766_5) of
                                                        true -> maps:get(':path', _XarT18Tmp762, nil);
                                                        false -> nil
                                                    end,
                                                    _XarT18Tmp768_5 = case al_truthy(_XarT18Tmp766_5) of
                                                        true ->
                                                            case (_XarT18Tmp767_5 =:= nil orelse _XarT18Tmp767_5 =:= false) of
                                                                true -> is_map_key(':path', _XarT18Tmp762);
                                                                false -> true
                                                            end;
                                                        false -> nil
                                                    end,
                                                    _XarT18Tmp769 = case (al_truthy(_XarT18Tmp766_5) andalso al_truthy(_XarT18Tmp768_5)) of
                                                        true ->
                                                            (_XarT18Tmp767_5 =:= "/api/kill");
                                                        false -> nil
                                                    end,
                                                    _XarT18Tmp770 = case al_truthy(_XarT18Tmp769) of
                                                        true -> maps:get(':query', _XarT18Tmp762, nil);
                                                        false -> nil
                                                    end,
                                                    _XarT18Tmp771 = case al_truthy(_XarT18Tmp769) of
                                                        true ->
                                                            case (_XarT18Tmp770 =:= nil orelse _XarT18Tmp770 =:= false) of
                                                                true -> is_map_key(':query', _XarT18Tmp762);
                                                                false -> true
                                                            end;
                                                        false -> nil
                                                    end,
                                                    case (al_truthy(_XarT18Tmp769) andalso al_truthy(_XarT18Tmp771)) of
                                                        true ->
                                                            Query = _XarT18Tmp770,
                                                            handle_http_kill(
                                                                Engine,
                                                                Opts,
                                                                KillToken,
                                                                Query,
                                                                req_header(Req, "origin"),
                                                                req_header(Req, "x-observer-token")
                                                            );
                                                        false -> http_json_resp(404, "{\"error\":\"not_found\"}")
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Dedicated per-client WebSocket pusher actor receiving WsPushJson frames and acking backpressure.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec ws_pusher_loop(acr_ws:wsconn(), pid()) -> atom().
ws_pusher_loop(Conn, Engine) ->
    receive
        {wspushjson, Payload} -> case al_truthy(acr_ws:acr_ws_send_text(Conn, Payload)) of
            true ->
                try_send_engine(Engine, {obswsack, self()}),
                ws_pusher_loop(Conn, Engine);
            false -> closed
        end;
        {wssubstop} -> stopped
    end.

%% Handle one decoded incoming WebSocket message from a client, returning t to continue reading.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec ws_handle_incoming(acr_ws:wsconn(), pid(), acr_ws:wsmessage()) -> boolean().
ws_handle_incoming(Conn, Engine, Msg) ->
    K = acr_ws:wsmessage_kind(Msg),
    case ((K =:= close) orelse (K =:= error)) of
        true -> nil;
        false -> case (K =:= text) of
            true -> case ((acr_ws:wsmessage_data(Msg) =:= "snapshot") orelse (acr_ws:wsmessage_data(Msg) =:= "refresh")) of
                true ->
                    Ref = next_rpc_ref(),
                    _XarT18Tmp762 = rpc_json_opt(Engine, Ref, {obsgetsnapshotjson, self(), Ref}, 1500),
                    case (_XarT18Tmp762 =:= nil orelse _XarT18Tmp762 =:= false) of
                        true -> nil;
                        false ->
                            Snap = _XarT18Tmp762,
                            acr_ws:acr_ws_send_text(Conn, Snap)
                    end;
                false -> true
            end;
            false -> true
        end
    end.

%% Tail-recursive WebSocket client read loop detecting abrupt TCP EOF and pusher exit without spinning.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec ws_recv_loop(acr_ws:wsconn(), pid(), pid()) -> atom().
ws_recv_loop(Conn, Engine, Pusher) ->
    PusherDead = receive
        [down, P, _] when (P =:= Pusher) -> true
    after 0 ->
        nil
    end,
    case al_truthy(PusherDead) of
        true -> 'pusher-dead';
        false ->
            _XarT18Tmp762 = acr_ws:acr_ws_recv_timeout(Conn, 2000),
            case (_XarT18Tmp762 =:= nil orelse _XarT18Tmp762 =:= false) of
                true ->
                    T0 = sys_time_ns(),
                    Probe = acr_ws:acr_ws_recv_timeout(Conn, 60),
                    DtMs = al_div((sys_time_ns() - T0), 1000000),
                    _XarT18Tmp762_1 = Probe,
                    case (_XarT18Tmp762_1 =:= nil orelse _XarT18Tmp762_1 =:= false) of
                        true ->
                            case (DtMs < 25) of
                                true -> eof;
                                false -> ws_recv_loop(Conn, Engine, Pusher)
                            end;
                        false ->
                            Pmsg = _XarT18Tmp762_1,
                            case al_truthy(ws_handle_incoming(Conn, Engine, Pmsg)) of
                                true -> ws_recv_loop(Conn, Engine, Pusher);
                                false -> done
                            end
                    end;
                false ->
                    Msg = _XarT18Tmp762,
                    case al_truthy(ws_handle_incoming(Conn, Engine, Msg)) of
                        true -> ws_recv_loop(Conn, Engine, Pusher);
                        false -> done
                    end
            end
    end.

%% Query the observer engine for its bound HTTP port, returning -1 if the engine is unavailable.
% local
% !caps: (!io !actors !try)
% -spec query_engine_http_port(pid()) -> integer().
query_engine_http_port(Engine) ->
    Ref = next_rpc_ref(),
    case ((not al_truthy(a___acr_rt_pid_alive(Engine))) orelse
        (not al_truthy(try_send_engine(Engine, {obsgethttpport, self(), Ref})))) of
        true -> -1;
        false ->
            _XarT18Tmp762 = await_obs_reply_on(Engine, Ref, 25, 1500),
            case (_XarT18Tmp762 =:= nil orelse _XarT18Tmp762 =:= false) of
                true -> -1;
                false ->
                    Rep = _XarT18Tmp762,
                    case Rep of
                        {obsidreply, _, P} -> P;
                        _ -> -1
                    end
            end
    end.

%% Serve one WebSocket connection, validating path, loopback Host & Origin before attaching and streaming,
%% so a non-browser client omitting Origin still cannot stream through a rebinding (non-loopback) Host.
%% A top-level handler keeps the server's callback a statically effect-checked call, not a dynamic one.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec obs_ws_dispatch(pid(), acr_ws:wsconn()) -> atom().
obs_ws_dispatch(Engine, Conn) ->
    Path = acr_ws:wsconn_path(Conn),
    Hdrs = acr_ws:wsconn_headers(Conn),
    Origin = al_map_get_or(Hdrs, "origin", ""),
    HttpPort = query_engine_http_port(Engine),
    case (HttpPort < 0) of
        true -> acr_ws:acr_ws_close(Conn, 1011, "engine unavailable"),
        unavailable;
        false -> case ((not (Path =:= "/ws")) orelse
            (not al_truthy(host_header_ok_p(maps:is_key("host", Hdrs), al_map_get_or(Hdrs, "host", "")))) orelse
            (not al_truthy(allowed_origin_p(Origin, HttpPort)))) of
            true -> acr_ws:acr_ws_close(Conn, 1008, "forbidden host, origin or path"),
            forbidden;
            false -> Pusher = spawn(fun() -> al_apply(fun() -> ws_pusher_loop(Conn, Engine) end, nil) end),
            _Mon = erlang:monitor(process, Pusher),
            Aref = next_rpc_ref(),
            case (al_truthy(a___acr_rt_pid_alive(Engine)) andalso
                al_truthy(try_send_engine(Engine, {obswsattach, self(), Aref, Pusher})) andalso
                (not al_null(await_obs_reply_on(Engine, Aref, 25, 1500)))) of
                true ->
                    Sref = next_rpc_ref(),
                    _XarT18Tmp762 = rpc_json_opt(Engine, Sref, {obsgetsnapshotjson, self(), Sref}, 1500),
                    case (_XarT18Tmp762 =:= nil orelse _XarT18Tmp762 =:= false) of
                        true -> nil;
                        false ->
                            Snap = _XarT18Tmp762,
                            case al_truthy(acr_ws:acr_ws_send_text(Conn, Snap)) of
                                true -> ws_recv_loop(Conn, Engine, Pusher);
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            try_send_engine(Engine, {obswsdetach, Pusher}),
            try_send_ws(Pusher, {wssubstop}),
            acr_ws:acr_ws_close(Conn, 1000, "bye"),
            ok
        end
    end.

%% Return default observer options: 256-event ring buffer, kill disabled (fail-closed), WS enabled.
% -spec observer_default_opts() -> obsopts().
observer_default_opts() ->
    make_obsopts(256, nil, "alien-acr", true, 5000).

%% Return the bound HTTP TCP port of a running observer.
% -spec observer_port(observer()) -> integer().
observer_port(O) ->
    observer_http_port(O).

%% Return the bound WebSocket TCP port of a running observer (0 if WebSocket stream is disabled).
% -spec observer_ws_port(observer()) -> integer().
observer_ws_port(O) ->
    case O of
        #observer{ws_port = Wp} -> Wp;
        _ -> nil
    end.

%% Return the active X-Observer-Token secret (empty string when allow-kill is disabled).
% -spec observer_kill_token(observer()) -> string().
observer_kill_token(O) ->
    case O of
        #observer{kill_token = Tok} -> Tok;
        _ -> nil
    end.

%% Return the typed handle of the live (possibly restarted) engine as reported by the router, or the
%% stable router handle itself when no engine answers within 2 s (both reach the current engine).
% !caps: (!io !actors)
% -spec observer_pid(observer()) -> pid().
observer_pid(O) ->
    Router = observer_router(O),
    case (not al_truthy(a___acr_rt_pid_alive(Router))) of
        true -> Router;
        false ->
            Ref = next_rpc_ref(),
            (Router ! {obsgetengine, self(), Ref}),
            _XarT18Tmp762 = await_obs_reply_on(Router, Ref, 25, 2000),
            case (_XarT18Tmp762 =:= nil orelse _XarT18Tmp762 =:= false) of
                true -> Router;
                false ->
                    Rep = _XarT18Tmp762,
                    case Rep of
                        {obsenginereply, _, E} -> E;
                        _ -> Router
                    end
            end
    end.

%% Stop the router (which stops the engine supervisor and any live engine), returning t once it confirms.
% local
% !caps: (!io !actors !try)
% -spec stop_router(pid()) -> boolean().
stop_router(Router) ->
    case (not al_truthy(a___acr_rt_pid_alive(Router))) of
        true -> nil;
        false ->
            Ref = next_rpc_ref(),
            case (not al_truthy(try_send_engine(Router, {obsrouterstop, self(), Ref}))) of
                true -> nil;
                false ->
                    _XarT18Tmp762 = await_obs_reply_on(Router, Ref, 25, 6000),
                    case (_XarT18Tmp762 =:= nil orelse _XarT18Tmp762 =:= false) of
                        true -> nil;
                        false ->
                            Rep = _XarT18Tmp762,
                            case Rep of
                                {obsack, _, Ok} -> Ok;
                                _ -> nil
                            end
                    end
            end
    end.

%% Start a supervised observer with explicit kill-token; fails closed on invalid port or empty token when allow-kill is t.
%% The HTTP/WS handlers and the handle hold the stable router, so they keep working across engine restarts.
% !caps: (!io !fs-ro !actors !try)
% -spec observer_start_opts_with_token(integer(), obsopts(), string()) -> observer() | nil.
observer_start_opts_with_token(Port, Opts, KillToken) ->
    case ((Port < 0) orelse (Port > 65535)) of
        true -> nil;
        false -> case (al_truthy(obsopts_allow_kill(Opts)) andalso (al_len(KillToken) =< 0)) of
            true -> nil;
            false -> ActiveToken = case al_truthy(obsopts_allow_kill(Opts)) of
                true -> KillToken;
                false -> ""
            end,
            StartNs = sys_time_ns(),
            Me = self(),
            Router = spawn(fun() -> al_apply(fun() -> obs_router_entry(StartNs, Opts) end, nil) end),
            Eref = next_rpc_ref(),
            _Ask = try_send_engine(Router, {obsgetengine, Me, Eref}),
            Eng = await_obs_reply_opt(Eref, 5000),
            case (Eng =:= nil orelse Eng =:= []) of
                true ->
                    stop_router(Router),
                    nil;
                false ->
                    WsSrv = case al_truthy(obsopts_ws_enabled(Opts)) of
                        true ->
                            acr_ws:acr_ws_serve_opts(
                                0,
                                fun(Conn) -> obs_ws_dispatch(Router, Conn) end,
                                acr_ws:acr_ws_default_opts()
                            );
                        false -> nil
                    end,
                    Wport = begin
                        _XarT18Tmp762 = WsSrv,
                        case (_XarT18Tmp762 =:= nil orelse _XarT18Tmp762 =:= false) of
                            true -> 0;
                            false ->
                                W = _XarT18Tmp762,
                                acr_ws:acr_ws_port(W)
                        end
                    end,
                    HtmlBody = render_dashboard_html(Opts, Wport, ActiveToken),
                    HttpSrv = acr_http:acr_http_start(
                        Port,
                        fun(Req) -> obs_http_dispatch(Router, Opts, ActiveToken, HtmlBody, Req) end,
                        begin
                            Hopts = #{':read-timeout-ms' => obsopts_read_timeout_ms(Opts)},
                            Hopts
                        end
                    ),
                    _XarT18Tmp762_1 = HttpSrv,
                    case (_XarT18Tmp762_1 =:= nil orelse _XarT18Tmp762_1 =:= false) of
                        true ->
                            Sref = next_rpc_ref(),
                            begin
                                _XarT18Tmp762_2 = WsSrv,
                                case (_XarT18Tmp762_2 =:= nil orelse _XarT18Tmp762_2 =:= false) of
                                    true -> nil;
                                    false ->
                                        W_1 = _XarT18Tmp762_2,
                                        acr_ws:acr_ws_stop(W_1)
                                end
                            end,
                            try_send_engine(Router, {obsshutdown, Me, Sref}),
                            await_obs_reply_opt(Sref, 1500),
                            stop_router(Router),
                            nil;
                        false ->
                            Srv = _XarT18Tmp762_1,
                            BoundPort = acr_http:acr_http_port(Srv),
                            Pref = next_rpc_ref(),
                            (Router ! {obssethttpport, Me, Pref, BoundPort}),
                            await_obs_reply_opt(Pref, 2000),
                            make_observer(Router, BoundPort, Wport, Srv, WsSrv, Opts, ActiveToken)
                    end
            end
        end
    end.

%% Start a supervised observer on port (0 = ephemeral), auto-generating a CSPRNG kill-token when allow-kill is t.
% !caps: (!io !fs-ro !actors !try)
% -spec observer_start_opts(integer(), obsopts()) -> observer() | nil.
observer_start_opts(Port, Opts) ->
    case ((Port < 0) orelse (Port > 65535)) of
        true -> nil;
        false ->
            Tok = case al_truthy(obsopts_allow_kill(Opts)) of
                true -> generate_kill_token();
                false -> ""
            end,
            observer_start_opts_with_token(Port, Opts, Tok)
    end.

%% Start a supervised observer on port (0 for ephemeral) with default fail-closed options.
% !caps: (!io !fs-ro !actors !try)
% -spec observer_start(integer()) -> observer() | nil.
observer_start(Port) ->
    observer_start_opts(Port, observer_default_opts()).

%% Cleanly stop the observer HTTP server, WebSocket server, engine actor, engine supervisor, and router.
% !caps: (!io !actors !try)
% -spec observer_stop(observer()) -> boolean().
observer_stop(O) ->
    Me = self(),
    WsSrv = observer_ws_srv(O),
    Router = observer_router(O),
    Sref = next_rpc_ref(),
    acr_http:acr_http_stop(observer_http_srv(O)),
    begin
        _XarT18Tmp762 = WsSrv,
        case (_XarT18Tmp762 =:= nil orelse _XarT18Tmp762 =:= false) of
            true -> nil;
            false ->
                W = _XarT18Tmp762,
                acr_ws:acr_ws_stop(W)
        end
    end,
    case (not al_truthy(a___acr_rt_pid_alive(Router))) of
        true -> nil;
        false ->
            try_send_engine(Router, {obsshutdown, Me, Sref}),
            await_obs_reply_on(Router, Sref, 25, 1500),
            stop_router(Router)
    end.

%% Send a typed observer request and extract its reply payload, with a per-call fallback.
% @macro
obs_call(Engine, Command, Args, Reply, Fallback) ->
    [
        'let',
        [['eng#', Engine], ['ref#', ['next-rpc-ref']]],
        [
            'if',
            ['not', ['__acr_rt_pid_alive', 'eng#']],
            [error, "acr_observer: engine rpc timeout"],
            [
                progn,
                [send, 'eng#', [Command | [[self] | al_cons('ref#', Args)]]],
                [match, ['await-obs-reply', 'eng#', 'ref#'], [[Reply, '_', 'value#'], 'value#'], ['_', Fallback]]
            ]
        ]
    ].

%% Register actor target with name, role, and tags; automatically monitors target for DOWN notices.
%% Returns the assigned stable integer process ID.
% !caps: (!io !actors)
% -spec observer_register(observer(), pid(), string(), string(), list(string())) -> integer().
observer_register(O, Target, Name, Role, Tags) ->
    Router = observer_router(O),
    case (not al_truthy(a___acr_rt_pid_alive(Router))) of
        true -> error("acr_observer: engine rpc timeout");
        false ->
            Key = al_str(Target),
            Proxy = spawn_target_proxy(Target, Router, Key),
            obs_call(Router, obsreg, Key(Proxy, Name, Role, Tags), obsidreply, 0)
    end.

%% Remove actor target from the observer registry and log an unregister event.
% !caps: (!io !actors)
% -spec observer_unregister(observer(), pid()) -> boolean().
observer_unregister(O, Target) ->
    obs_call(observer_router(O), obsunreg, (al_str(Target))(), obsack, nil).

%% Record message count delta and optional latency sample (microseconds) for target actor.
% !caps: (!io !actors)
% -spec observer_record_metric(observer(), pid(), integer(), integer()) -> boolean().
observer_record_metric(O, Target, MsgDelta, LatencyUs) ->
    obs_call(observer_router(O), obsmetric, (al_str(Target))(MsgDelta, LatencyUs), obsack, nil).

%% Append a custom trace or latency event to the bounded ring buffer, returning its sequence number.
% !caps: (!io !actors)
% -spec observer_record_event(observer(), string(), integer(), string(), string(), integer()) -> integer().
observer_record_event(O, Kind, PidId, Name, Detail, LatencyUs) ->
    obs_call(observer_router(O), obsrecordevent, Kind(PidId, Name, Detail, LatencyUs), obsidreply, 0).

%% Return all currently tracked process records ordered by registration ID.
% !caps: (!io !actors)
% -spec observer_processes(observer()) -> list(obsprocess()).
observer_processes(O) ->
    obs_call(observer_router(O), obsgetprocesses, nil, obsprocessesreply, nil).

%% Return the tracked ObsProcess record for target actor, or nil if not registered.
% !caps: (!io !actors)
% -spec observer_process_info(observer(), pid()) -> obsprocess() | nil.
observer_process_info(O, Target) ->
    obs_call(observer_router(O), obsgetprocessinfo, (al_str(Target))(), obsprocinforeply, nil).

%% Return aggregate live/dead/crash/throughput/ring-buffer summary metrics.
% !caps: (!io !actors)
% -spec observer_summary(observer()) -> obssummary().
observer_summary(O) ->
    obs_call(
        observer_router(O),
        obsgetsummary,
        nil,
        obssummaryreply,
        make_obssummary(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ).

%% Return internal dead-queue and monitor-table telemetry for verifying bounded memory invariants.
% !caps: (!io !actors)
% -spec observer_internals(observer()) -> obsinternals().
observer_internals(O) ->
    obs_call(observer_router(O), obsgetinternals, nil, obsinternalsreply, make_obsinternals(0, 0, 0, 0)).

%% Register or update a supervisor node in the topology tree and monitor its pid.
%% Returns the assigned supervisor ID.
% !caps: (!io !actors)
% -spec observer_register_supervisor(observer(), pid(), string(), string(), integer(), list(integer()), integer(), string()) -> integer().
observer_register_supervisor(O, SupPid, Name, Strategy, ParentId, Children, Restarts, Health) ->
    Router = observer_router(O),
    case (not al_truthy(a___acr_rt_pid_alive(Router))) of
        true -> error("acr_observer: engine rpc timeout");
        false ->
            Key = al_str(SupPid),
            Proxy = spawn_target_proxy(SupPid, Router, Key),
            obs_call(
                Router,
                obsregsup,
                Key(Proxy, Name, Strategy, ParentId, Children, Restarts, Health),
                obsidreply,
                0
            )
    end.

%% Remove supervisor node sup-pid from the observer topology registry.
% !caps: (!io !actors)
% -spec observer_unregister_supervisor(observer(), pid()) -> boolean().
observer_unregister_supervisor(O, SupPid) ->
    obs_call(observer_router(O), obsunregsup, (al_str(SupPid))(), obsack, nil).

%% Increment the restart counter of supervisor sup-id and record a restart event in the ring buffer.
% !caps: (!io !actors)
% -spec observer_record_restart(observer(), integer(), string()) -> boolean().
observer_record_restart(O, SupId, Detail) ->
    obs_call(observer_router(O), obsrecordrestart, SupId(Detail), obsack, nil).

%% Return all registered supervisor nodes ordered by supervisor ID.
% !caps: (!io !actors)
% -spec observer_tree(observer()) -> list(obssupnode()).
observer_tree(O) ->
    obs_call(observer_router(O), obsgettree, nil, obstreereply, nil).

%% Return the latest retained events from the bounded ring buffer in chronological order.
% !caps: (!io !actors)
% -spec observer_events(observer()) -> list(obsevent()).
observer_events(O) ->
    obs_call(observer_router(O), obsgetevents, nil, obseventsreply, nil).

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

