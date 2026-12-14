% [Alien pure view (erlang) | 157 fns, 15 structs | 90 effectful]
% effects: spawn=11
-module(acr_raft).
-export([raft_majority/2, raft_log_up_to_date/4, raft_term_at/2, raft_log_length/1, raft_log_entries/1, raft_role_of/1, raft_make_node/8, raft_apply_committed/1, raft_request_vote/5, raft_handle_vote_reply/3, raft_client_append/2, raft_become_leader/2, raft_append_entries/6, raft_advance_commit/2, raft_handle_append_reply/6, raft_install_snapshot/5, raft_handle_snapshot_reply/6, raft_compact_log/1, raft_read_ready/1, raft_cluster_start/1, raft_start_persistent/2, raft_add_voter/3, raft_add_voter_on/4, raft_remove_voter/3, raft_remove_voter_on/4, raft_voters/1, raft_node_voters/2, raft_kv_put/4, raft_kv_put_on/5, raft_kv_get/3, raft_kv_get_on/4, raft_kv_del/3, raft_kv_del_on/4, raft_kv_cas/5, raft_kv_cas_on/6, raft_partition/3, raft_heal/1, raft_kill_node/2, raft_restart_node/2, raft_set_chaos/4, raft_chaos_stats/1, raft_leader/1, raft_await_leader/2, raft_node_state/2, raft_snapshot/1, raft_cluster_stop/1]).
-export_type([raftcommand/0]).

%% A Raft log record carrying its originating term, absolute index, and state-machine command.
-record(raftlogentry, {term, index, cmd}).

%% Complete persistent and volatile state for one Raft replica. The log is an absolute-index
%% map holding entries in (snapshot-index, last-index], with the tail term cached for O(1) access.
-record(raftnodestate, {id, term, role, voted_for, log, last_index, last_term, commit_index, last_applied, snapshot_index, snapshot_term, snapshot_kv, kv, next_index, match_index, alive}).

%% Opaque handle to a running Raft transport router and its replica actors.
-record(raftcluster, {size, router}).

%% A leader-side client write waiting for its log index to commit in the recorded term.
-record(raftpendwrite, {term, reply_to, ref}).

%% A leader-side ReadIndex read waiting for a heartbeat quorum acknowledging round or later.
-record(raftpendread, {round, reply_to, ref, key}).

%% Actor-private runtime of one replica: Raft state, dynamic voters, storage handle, and pending calls.
-record(raftnodert, {st, n, router, votes, leader_hint, round, acked, pend_w, pend_r, down, idle, leader_idle, ticker, voters, snap_voters, config_index, store, store_seq}).

%% Transport router state: replica pids, dynamic voters, immutable init-voters, liveness, discovery, storage, chaos.
-record(raftrouterst, {n, nodes, voters, init_voters, store, groups, alive, terms, roles, cached_leader, next_ref, drop_every, dup_every, reorder_every, counter_offset, held_from, held_to, held, stat_fwd, stat_drop, stat_dup, stat_reord}).

%% Raft server role (section 5.1); a closed union so role dispatch is exhaustive and typo-proof.
%% -type raftrole() :: follower | candidate | leader.

%% Fixed-shape command tuple storing tag, key, expected/current value, and replacement value.
-type raftcommand() :: {atom(), string(), string(), string()}.

%% Typed result payload for one correlated request (ResNotReady: a leader whose current-term no-op is uncommitted).
%% -type raftresult() :: {resbool, boolean()} | {resval, string() | nil} | {resnotleader, integer()} | {resnotready} | {resleader, integer()} | {resstate, raftnodestate() | nil} | {resvoters, list(integer())} | {resstats, integer(), integer(), integer(), integer()}.

%% Reply messages delivered to client actors; every RaftReply carries its request reference.
%% -type raftreplycontrol() :: {raftrefreply, integer()} | {raftreply, integer(), raftresult()}.

%% -type raftreplymsg() :: raftreplycontrol() | {raft_write_ok, integer()}.

%% Raft peer-to-peer RPCs and replies; rounds let a leader confirm ReadIndex heartbeat quorums.
%% -type raftrpc() :: {rpcvotereq, integer(), integer(), integer()} | {rpcvoteresp, integer(), boolean()} | {rpcappendreq, integer(), integer(), integer(), list(raftlogentry()), integer(), integer()} | {rpcappendresp, integer(), boolean(), integer(), integer()} | {rpcsnapreq, integer(), integer(), integer(), #{string() => string()}, list(integer()), integer()} | {rpcsnapresp, integer(), boolean(), integer(), integer()}.

%% Client commands accepted by a leader replica.
%% -type raftclientreq() :: {clientwrite, raftcommand()} | {clientread, string()}.

%% Messages accepted by each autonomous replica actor.
%% -type raftnodecontrol() :: {noderpc, integer(), raftrpc()} | {nodeclient, pid(), integer(), raftclientreq()} | {nodeinspect, pid(), integer()} | {nodevoters, pid(), integer()} | {nodecompact, pid(), integer()} | {nodestoredone, integer(), acr_raft_store:raftstorereply()} | {nodetick} | {nodecrash, pid(), integer()} | {noderestart, pid(), integer()} | {nodestop}.

%% Both mailbox hops can carry an inline AppendEntries reply unchanged.
%% -type raftnodemsg() :: raftnodecontrol() | acr_raft_wire:packedappend().

%% The router holds either format during reordering; this wrapper never goes on the wire.
%% -type rafttransport() :: {transportrpc, raftrpc()} | {transportpacked, acr_raft_wire:packedappend()}.

%% Messages accepted by a replica's private heartbeat ticker actor.
%% -type rafttickmsg() :: {tickstop}.

%% Messages accepted by the transport router (peer RPC forwarding, discovery, and test controls).
%% -type raftroutercontrol() :: {routerattach, #{integer() => pid()}} | {routerrpc, integer(), integer(), raftrpc()} | {routerrole, integer(), integer(), raftrole()} | {routervoters, list(integer())} | {routernewref, pid()} | {routerclient, pid(), integer(), integer(), raftclientreq()} | {routerinspect, pid(), integer(), integer()} | {routernodevoters, pid(), integer(), integer()} | {routergetvoters, pid(), integer()} | {routerspawnnode, pid(), integer(), integer()} | {routerleader, pid(), integer()} | {routerpartition, pid(), integer(), list(integer()), list(integer())} | {routerheal, pid(), integer()} | {routeralive, pid(), integer(), integer(), boolean()} | {routersnapshot, pid(), integer()} | {routerchaos, pid(), integer(), integer(), integer(), integer()} | {routerstats, pid(), integer()} | {routerstoredone, integer(), boolean()} | {routerstop, pid(), integer()}.

%% Packed replies carry the two routing ids alongside the reply itself.
%% -type raftroutermsg() :: raftroutercontrol() | acr_raft_wire:packedappend().

% module acr_raft

make_raftlogentry(Term, Index, Cmd) -> #raftlogentry{term = Term, index = Index, cmd = Cmd}.
raftlogentry_p(X) -> is_record(X, raftlogentry).
raftlogentry_term(#raftlogentry{term = Val}) -> Val.
raftlogentry_with_term(Rec, Val) -> Rec#raftlogentry{term = Val}.
raftlogentry_index(#raftlogentry{index = Val}) -> Val.
raftlogentry_with_index(Rec, Val) -> Rec#raftlogentry{index = Val}.
raftlogentry_cmd(#raftlogentry{cmd = Val}) -> Val.
raftlogentry_with_cmd(Rec, Val) -> Rec#raftlogentry{cmd = Val}.

make_raftnodestate(Id, Term, Role, VotedFor, Log, LastIndex, LastTerm, CommitIndex, LastApplied, SnapshotIndex, SnapshotTerm, SnapshotKv, Kv, NextIndex, MatchIndex, Alive) -> #raftnodestate{id = Id, term = Term, role = Role, voted_for = VotedFor, log = Log, last_index = LastIndex, last_term = LastTerm, commit_index = CommitIndex, last_applied = LastApplied, snapshot_index = SnapshotIndex, snapshot_term = SnapshotTerm, snapshot_kv = SnapshotKv, kv = Kv, next_index = NextIndex, match_index = MatchIndex, alive = Alive}.
raftnodestate_p(X) -> is_record(X, raftnodestate).
raftnodestate_id(#raftnodestate{id = Val}) -> Val.
raftnodestate_with_id(Rec, Val) -> Rec#raftnodestate{id = Val}.
raftnodestate_term(#raftnodestate{term = Val}) -> Val.
raftnodestate_with_term(Rec, Val) -> Rec#raftnodestate{term = Val}.
raftnodestate_role(#raftnodestate{role = Val}) -> Val.
raftnodestate_with_role(Rec, Val) -> Rec#raftnodestate{role = Val}.
raftnodestate_voted_for(#raftnodestate{voted_for = Val}) -> Val.
raftnodestate_with_voted_for(Rec, Val) -> Rec#raftnodestate{voted_for = Val}.
raftnodestate_log(#raftnodestate{log = Val}) -> Val.
raftnodestate_with_log(Rec, Val) -> Rec#raftnodestate{log = Val}.
raftnodestate_last_index(#raftnodestate{last_index = Val}) -> Val.
raftnodestate_with_last_index(Rec, Val) -> Rec#raftnodestate{last_index = Val}.
raftnodestate_last_term(#raftnodestate{last_term = Val}) -> Val.
raftnodestate_with_last_term(Rec, Val) -> Rec#raftnodestate{last_term = Val}.
raftnodestate_commit_index(#raftnodestate{commit_index = Val}) -> Val.
raftnodestate_with_commit_index(Rec, Val) -> Rec#raftnodestate{commit_index = Val}.
raftnodestate_last_applied(#raftnodestate{last_applied = Val}) -> Val.
raftnodestate_with_last_applied(Rec, Val) -> Rec#raftnodestate{last_applied = Val}.
raftnodestate_snapshot_index(#raftnodestate{snapshot_index = Val}) -> Val.
raftnodestate_with_snapshot_index(Rec, Val) -> Rec#raftnodestate{snapshot_index = Val}.
raftnodestate_snapshot_term(#raftnodestate{snapshot_term = Val}) -> Val.
raftnodestate_with_snapshot_term(Rec, Val) -> Rec#raftnodestate{snapshot_term = Val}.
raftnodestate_snapshot_kv(#raftnodestate{snapshot_kv = Val}) -> Val.
raftnodestate_with_snapshot_kv(Rec, Val) -> Rec#raftnodestate{snapshot_kv = Val}.
raftnodestate_kv(#raftnodestate{kv = Val}) -> Val.
raftnodestate_with_kv(Rec, Val) -> Rec#raftnodestate{kv = Val}.
raftnodestate_next_index(#raftnodestate{next_index = Val}) -> Val.
raftnodestate_with_next_index(Rec, Val) -> Rec#raftnodestate{next_index = Val}.
raftnodestate_match_index(#raftnodestate{match_index = Val}) -> Val.
raftnodestate_with_match_index(Rec, Val) -> Rec#raftnodestate{match_index = Val}.
raftnodestate_alive(#raftnodestate{alive = Val}) -> Val.
raftnodestate_with_alive(Rec, Val) -> Rec#raftnodestate{alive = Val}.

make_raftcluster(Size, Router) -> #raftcluster{size = Size, router = Router}.
raftcluster_p(X) -> is_record(X, raftcluster).
raftcluster_size(#raftcluster{size = Val}) -> Val.
raftcluster_with_size(Rec, Val) -> Rec#raftcluster{size = Val}.
raftcluster_router(#raftcluster{router = Val}) -> Val.
raftcluster_with_router(Rec, Val) -> Rec#raftcluster{router = Val}.

make_raftpendwrite(Term, ReplyTo, Ref) -> #raftpendwrite{term = Term, reply_to = ReplyTo, ref = Ref}.
raftpendwrite_p(X) -> is_record(X, raftpendwrite).
raftpendwrite_term(#raftpendwrite{term = Val}) -> Val.
raftpendwrite_with_term(Rec, Val) -> Rec#raftpendwrite{term = Val}.
raftpendwrite_reply_to(#raftpendwrite{reply_to = Val}) -> Val.
raftpendwrite_with_reply_to(Rec, Val) -> Rec#raftpendwrite{reply_to = Val}.
raftpendwrite_ref(#raftpendwrite{ref = Val}) -> Val.
raftpendwrite_with_ref(Rec, Val) -> Rec#raftpendwrite{ref = Val}.

make_raftpendread(Round, ReplyTo, Ref, Key) -> #raftpendread{round = Round, reply_to = ReplyTo, ref = Ref, key = Key}.
raftpendread_p(X) -> is_record(X, raftpendread).
raftpendread_round(#raftpendread{round = Val}) -> Val.
raftpendread_with_round(Rec, Val) -> Rec#raftpendread{round = Val}.
raftpendread_reply_to(#raftpendread{reply_to = Val}) -> Val.
raftpendread_with_reply_to(Rec, Val) -> Rec#raftpendread{reply_to = Val}.
raftpendread_ref(#raftpendread{ref = Val}) -> Val.
raftpendread_with_ref(Rec, Val) -> Rec#raftpendread{ref = Val}.
raftpendread_key(#raftpendread{key = Val}) -> Val.
raftpendread_with_key(Rec, Val) -> Rec#raftpendread{key = Val}.

make_raftnodert(St, N, Router, Votes, LeaderHint, Round, Acked, PendW, PendR, Down, Idle, LeaderIdle, Ticker, Voters, SnapVoters, ConfigIndex, Store, StoreSeq) -> #raftnodert{st = St, n = N, router = Router, votes = Votes, leader_hint = LeaderHint, round = Round, acked = Acked, pend_w = PendW, pend_r = PendR, down = Down, idle = Idle, leader_idle = LeaderIdle, ticker = Ticker, voters = Voters, snap_voters = SnapVoters, config_index = ConfigIndex, store = Store, store_seq = StoreSeq}.
raftnodert_p(X) -> is_record(X, raftnodert).
raftnodert_st(#raftnodert{st = Val}) -> Val.
raftnodert_with_st(Rec, Val) -> Rec#raftnodert{st = Val}.
raftnodert_n(#raftnodert{n = Val}) -> Val.
raftnodert_with_n(Rec, Val) -> Rec#raftnodert{n = Val}.
raftnodert_router(#raftnodert{router = Val}) -> Val.
raftnodert_with_router(Rec, Val) -> Rec#raftnodert{router = Val}.
raftnodert_votes(#raftnodert{votes = Val}) -> Val.
raftnodert_with_votes(Rec, Val) -> Rec#raftnodert{votes = Val}.
raftnodert_leader_hint(#raftnodert{leader_hint = Val}) -> Val.
raftnodert_with_leader_hint(Rec, Val) -> Rec#raftnodert{leader_hint = Val}.
raftnodert_round(#raftnodert{round = Val}) -> Val.
raftnodert_with_round(Rec, Val) -> Rec#raftnodert{round = Val}.
raftnodert_acked(#raftnodert{acked = Val}) -> Val.
raftnodert_with_acked(Rec, Val) -> Rec#raftnodert{acked = Val}.
raftnodert_pend_w(#raftnodert{pend_w = Val}) -> Val.
raftnodert_with_pend_w(Rec, Val) -> Rec#raftnodert{pend_w = Val}.
raftnodert_pend_r(#raftnodert{pend_r = Val}) -> Val.
raftnodert_with_pend_r(Rec, Val) -> Rec#raftnodert{pend_r = Val}.
raftnodert_down(#raftnodert{down = Val}) -> Val.
raftnodert_with_down(Rec, Val) -> Rec#raftnodert{down = Val}.
raftnodert_idle(#raftnodert{idle = Val}) -> Val.
raftnodert_with_idle(Rec, Val) -> Rec#raftnodert{idle = Val}.
raftnodert_leader_idle(#raftnodert{leader_idle = Val}) -> Val.
raftnodert_with_leader_idle(Rec, Val) -> Rec#raftnodert{leader_idle = Val}.
raftnodert_ticker(#raftnodert{ticker = Val}) -> Val.
raftnodert_with_ticker(Rec, Val) -> Rec#raftnodert{ticker = Val}.
raftnodert_voters(#raftnodert{voters = Val}) -> Val.
raftnodert_with_voters(Rec, Val) -> Rec#raftnodert{voters = Val}.
raftnodert_snap_voters(#raftnodert{snap_voters = Val}) -> Val.
raftnodert_with_snap_voters(Rec, Val) -> Rec#raftnodert{snap_voters = Val}.
raftnodert_config_index(#raftnodert{config_index = Val}) -> Val.
raftnodert_with_config_index(Rec, Val) -> Rec#raftnodert{config_index = Val}.
raftnodert_store(#raftnodert{store = Val}) -> Val.
raftnodert_with_store(Rec, Val) -> Rec#raftnodert{store = Val}.
raftnodert_store_seq(#raftnodert{store_seq = Val}) -> Val.
raftnodert_with_store_seq(Rec, Val) -> Rec#raftnodert{store_seq = Val}.

make_raftrouterst(N, Nodes, Voters, InitVoters, Store, Groups, Alive, Terms, Roles, CachedLeader, NextRef, DropEvery, DupEvery, ReorderEvery, CounterOffset, HeldFrom, HeldTo, Held, StatFwd, StatDrop, StatDup, StatReord) -> #raftrouterst{n = N, nodes = Nodes, voters = Voters, init_voters = InitVoters, store = Store, groups = Groups, alive = Alive, terms = Terms, roles = Roles, cached_leader = CachedLeader, next_ref = NextRef, drop_every = DropEvery, dup_every = DupEvery, reorder_every = ReorderEvery, counter_offset = CounterOffset, held_from = HeldFrom, held_to = HeldTo, held = Held, stat_fwd = StatFwd, stat_drop = StatDrop, stat_dup = StatDup, stat_reord = StatReord}.
raftrouterst_p(X) -> is_record(X, raftrouterst).
raftrouterst_n(#raftrouterst{n = Val}) -> Val.
raftrouterst_with_n(Rec, Val) -> Rec#raftrouterst{n = Val}.
raftrouterst_nodes(#raftrouterst{nodes = Val}) -> Val.
raftrouterst_with_nodes(Rec, Val) -> Rec#raftrouterst{nodes = Val}.
raftrouterst_voters(#raftrouterst{voters = Val}) -> Val.
raftrouterst_with_voters(Rec, Val) -> Rec#raftrouterst{voters = Val}.
raftrouterst_init_voters(#raftrouterst{init_voters = Val}) -> Val.
raftrouterst_with_init_voters(Rec, Val) -> Rec#raftrouterst{init_voters = Val}.
raftrouterst_store(#raftrouterst{store = Val}) -> Val.
raftrouterst_with_store(Rec, Val) -> Rec#raftrouterst{store = Val}.
raftrouterst_groups(#raftrouterst{groups = Val}) -> Val.
raftrouterst_with_groups(Rec, Val) -> Rec#raftrouterst{groups = Val}.
raftrouterst_alive(#raftrouterst{alive = Val}) -> Val.
raftrouterst_with_alive(Rec, Val) -> Rec#raftrouterst{alive = Val}.
raftrouterst_terms(#raftrouterst{terms = Val}) -> Val.
raftrouterst_with_terms(Rec, Val) -> Rec#raftrouterst{terms = Val}.
raftrouterst_roles(#raftrouterst{roles = Val}) -> Val.
raftrouterst_with_roles(Rec, Val) -> Rec#raftrouterst{roles = Val}.
raftrouterst_cached_leader(#raftrouterst{cached_leader = Val}) -> Val.
raftrouterst_with_cached_leader(Rec, Val) -> Rec#raftrouterst{cached_leader = Val}.
raftrouterst_next_ref(#raftrouterst{next_ref = Val}) -> Val.
raftrouterst_with_next_ref(Rec, Val) -> Rec#raftrouterst{next_ref = Val}.
raftrouterst_drop_every(#raftrouterst{drop_every = Val}) -> Val.
raftrouterst_with_drop_every(Rec, Val) -> Rec#raftrouterst{drop_every = Val}.
raftrouterst_dup_every(#raftrouterst{dup_every = Val}) -> Val.
raftrouterst_with_dup_every(Rec, Val) -> Rec#raftrouterst{dup_every = Val}.
raftrouterst_reorder_every(#raftrouterst{reorder_every = Val}) -> Val.
raftrouterst_with_reorder_every(Rec, Val) -> Rec#raftrouterst{reorder_every = Val}.
raftrouterst_counter_offset(#raftrouterst{counter_offset = Val}) -> Val.
raftrouterst_with_counter_offset(Rec, Val) -> Rec#raftrouterst{counter_offset = Val}.
raftrouterst_held_from(#raftrouterst{held_from = Val}) -> Val.
raftrouterst_with_held_from(Rec, Val) -> Rec#raftrouterst{held_from = Val}.
raftrouterst_held_to(#raftrouterst{held_to = Val}) -> Val.
raftrouterst_with_held_to(Rec, Val) -> Rec#raftrouterst{held_to = Val}.
raftrouterst_held(#raftrouterst{held = Val}) -> Val.
raftrouterst_with_held(Rec, Val) -> Rec#raftrouterst{held = Val}.
raftrouterst_stat_fwd(#raftrouterst{stat_fwd = Val}) -> Val.
raftrouterst_with_stat_fwd(Rec, Val) -> Rec#raftrouterst{stat_fwd = Val}.
raftrouterst_stat_drop(#raftrouterst{stat_drop = Val}) -> Val.
raftrouterst_with_stat_drop(Rec, Val) -> Rec#raftrouterst{stat_drop = Val}.
raftrouterst_stat_dup(#raftrouterst{stat_dup = Val}) -> Val.
raftrouterst_with_stat_dup(Rec, Val) -> Rec#raftrouterst{stat_dup = Val}.
raftrouterst_stat_reord(#raftrouterst{stat_reord = Val}) -> Val.
raftrouterst_with_stat_reord(Rec, Val) -> Rec#raftrouterst{stat_reord = Val}.

%% Thread a struct through a sequence of (setter-fn value) updates in left-to-right order.
% @macro
set_st(St, Updates) ->
    Go = fun(Self, Acc, Us) -> case (Us =:= nil orelse Us =:= []) of
            true -> Acc;
            false -> Self(Self, [al_car(al_car(Us)), Acc, al_car(al_cdr(al_car(Us)))], al_cdr(Us))
        end end,
    Go(Go, St, Updates).

%% Emit a correlated router control RPC allocating ref via new-ref and awaiting reply up to 2000 ms.
% @macro
rcall(Cluster, MsgCtor, Args) ->
    [
        'let',
        [['__ref', ['new-ref', Cluster]]],
        ['router-call', Cluster, '__ref', [MsgCtor | [[self] | al_cons('__ref', Args)]], 2000]
    ].

%% Emit a correlated router RPC and extract one RaftResult variant, returning default on nil or mismatch.
% @macro
rcall_as(Cluster, MsgCtor, Args, Default, Pat, Expr) ->
    [
        'let',
        [['__res', [rcall | [Cluster | al_cons(MsgCtor, Args)]]]],
        ['if', [null, '__res'], Default, [match, '__res', [Pat, Expr], ['_', Default]]]
    ].

%% Deterministic staggered election timeout in ticks (6..6+2(n-1) in-memory, 10..10+4(n-1) persistent), rotated by term.
%% so replicas rarely split votes.
% local
% -spec election_ticks(raftnodestate(), integer(), boolean()) -> integer().
election_ticks(St, N, HasStore) ->
    Slots = case (N > 0) of
        true -> N;
        false -> 1
    end,
    R0 = al_mod((raftnodestate_id(St) band 1152921504606846975), Slots),
    R1 = al_mod((raftnodestate_term(St) band 1152921504606846975), Slots),
    al_wrap((acr_raft_wire:min_election_ticks_for(HasStore) + al_wrap((acr_raft_wire:election_stagger_for(HasStore) * al_mod(al_wrap((R0 + al_wrap((3 * R1)))), Slots))))).

%% Return true when votes form a strict majority of total replicas without 61-bit multiply overflow.
% -spec raft_majority(integer(), integer()) -> boolean().
raft_majority(Votes, Total) ->
    ((Total > 0) andalso (Votes > al_wrap(al_div(Total, 2)))).

%% Compare candidate and voter log tails using Raft's term-first ordering.
% -spec raft_log_up_to_date(integer(), integer(), integer(), integer()) -> boolean().
raft_log_up_to_date(CandidateTerm, CandidateIndex, VoterTerm, VoterIndex) ->
    ((CandidateTerm > VoterTerm) orelse
        ((CandidateTerm =:= VoterTerm) andalso (CandidateIndex >= VoterIndex))).

%% Return the term at an absolute index honoring the snapshot boundary, or -1 when absent.
% -spec raft_term_at(raftnodestate(), integer()) -> integer().
raft_term_at(St, Index) ->
    Snap = raftnodestate_snapshot_index(St),
    case (Index < Snap) of
        true -> -1;
        false -> case (Index =:= Snap) of
            true -> raftnodestate_snapshot_term(St);
            false -> case (Index > raftnodestate_last_index(St)) of
                true -> -1;
                false -> case (Index =:= raftnodestate_last_index(St)) of
                    true -> raftnodestate_last_term(St);
                    false -> Entry = al_map_get_or(raftnodestate_log(St), Index, nil),
                    case (Entry =:= nil orelse Entry =:= []) of
                        true -> -1;
                        false -> raftlogentry_term(Entry)
                    end
                end
            end
        end
    end.

%% Count entries retained after the snapshot boundary.
% -spec raft_log_length(raftnodestate()) -> integer().
raft_log_length(St) ->
    al_wrap((raftnodestate_last_index(St) - raftnodestate_snapshot_index(St))).

%% Collect retained entries with indices in [from, to] into a chronological list (wrap-safe).
% local
% -spec log_range(#{integer() => raftlogentry()}, integer(), integer(), list(raftlogentry())) -> list(raftlogentry()).
log_range(M, From, To, Acc) ->
    case (To < From) of
        true -> Acc;
        false ->
            E = al_map_get_or(M, To, nil),
            Acc1 = case (E =:= nil orelse E =:= []) of
                true -> Acc;
                false -> al_cons(E, Acc)
            end,
            case (To =:= From) of
                true -> Acc1;
                false -> log_range(M, From, al_wrap((To - 1)), Acc1)
            end
    end.

%% Return every retained entry of a replica as a chronological list (tests and inspection).
% -spec raft_log_entries(raftnodestate()) -> list(raftlogentry()).
raft_log_entries(St) ->
    Snap = raftnodestate_snapshot_index(St),
    Last = raftnodestate_last_index(St),
    case (Last =< Snap) of
        true -> nil;
        false -> log_range(raftnodestate_log(St), al_wrap((Snap + 1)), Last, nil)
    end.

%% Copy retained entries in [from, to] into a fresh indexed map (wrap-safe at 2^60 - 1).
% local
% -spec log_copy_range(#{integer() => raftlogentry()}, integer(), integer(), #{integer() => raftlogentry()}) -> #{integer() => raftlogentry()}.
log_copy_range(Src, From, To, Acc) ->
    case (From > To) of
        true -> Acc;
        false ->
            Acc1 = case maps:is_key(From, Src) of
                true -> al_put(Acc, From, maps:get(From, Src, nil));
                false -> Acc
            end,
            case (From =:= To) of
                true -> Acc1;
                false -> log_copy_range(Src, al_wrap((From + 1)), To, Acc1)
            end
    end.

%% Remove every entry with index in [from, to] from the indexed log (wrap-safe at 2^60 - 1).
% local
% -spec log_drop_range(#{integer() => raftlogentry()}, integer(), integer()) -> #{integer() => raftlogentry()}.
log_drop_range(M, From, To) ->
    case (From > To) of
        true -> M;
        false ->
            M1 = case maps:is_key(From, M) of
                true -> maps:remove(From, M);
                false -> M
            end,
            case (From =:= To) of
                true -> M1;
                false -> log_drop_range(M1, al_wrap((From + 1)), To)
            end
    end.

%% Change the indexed log and its cached tail together, allocating just one state record.
% local
% -spec st_with_log_tail(raftnodestate(), #{integer() => raftlogentry()}, integer(), integer()) -> raftnodestate().
st_with_log_tail(St, Log, Idx, Term) ->
    make_raftnodestate(
        raftnodestate_id(St),
        raftnodestate_term(St),
        raftnodestate_role(St),
        raftnodestate_voted_for(St),
        Log,
        Idx,
        Term,
        raftnodestate_commit_index(St),
        raftnodestate_last_applied(St),
        raftnodestate_snapshot_index(St),
        raftnodestate_snapshot_term(St),
        raftnodestate_snapshot_kv(St),
        raftnodestate_kv(St),
        raftnodestate_next_index(St),
        raftnodestate_match_index(St),
        raftnodestate_alive(St)
    ).

%% Append one entry at last-index + 1 in O(log n), updating the cached tail index and term.
% local
% -spec st_append(raftnodestate(), raftlogentry()) -> raftnodestate().
st_append(St, E) ->
    Idx = raftlogentry_index(E),
    st_with_log_tail(St, al_put(raftnodestate_log(St), Idx, E), Idx, raftlogentry_term(E)).

%% Drop every entry after keep-index (conflict truncation), recomputing the cached tail.
% local
% -spec st_truncate_after(raftnodestate(), integer()) -> raftnodestate().
st_truncate_after(St, KeepIndex) ->
    st_with_log_tail(
        St,
        log_drop_range(raftnodestate_log(St), al_wrap((KeepIndex + 1)), raftnodestate_last_index(St)),
        KeepIndex,
        raft_term_at(St, KeepIndex)
    ).

%% Insert chronological entries into an indexed log map.
% local
% -spec log_index_list(list(raftlogentry()), #{integer() => raftlogentry()}) -> #{integer() => raftlogentry()}.
log_index_list(Entries, Acc) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> Acc;
        false -> log_index_list(al_cdr(Entries), al_put(Acc, raftlogentry_index(al_car(Entries)), al_car(Entries)))
    end.

%% Return the last entry of a chronological list, or nil when empty.
% local
% -spec list_last_entry(list(raftlogentry())) -> raftlogentry() | nil.
list_last_entry(Entries) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Entries)) of
            true -> al_car(Entries);
            false -> list_last_entry(al_cdr(Entries))
        end
    end.

%% Narrow a caller-supplied role symbol for the typed API, aborting on unknown roles.
% -spec raft_role_of(atom()) -> raftrole().
raft_role_of(Role) ->
    case Role of
        follower -> follower;
        candidate -> candidate;
        leader -> leader;
        _ -> error(("raft: unknown role: " ++ al_str(Role)))
    end.

%% Build a replica from a chronological entry list and validate the caller's role symbol.
% -spec raft_make_node(integer(), integer(), atom(), integer() | nil, list(raftlogentry()), integer(), integer(), integer()) -> raftnodestate().
raft_make_node(Id, Term, Role0, VotedFor, Entries, CommitIndex, SnapIdx, SnapTerm) ->
    Role = raft_role_of(Role0),
    Last = list_last_entry(Entries),
    LastIndex = case (Last =:= nil orelse Last =:= []) of
        true -> SnapIdx;
        false -> raftlogentry_index(Last)
    end,
    LastTerm = case (Last =:= nil orelse Last =:= []) of
        true -> SnapTerm;
        false -> raftlogentry_term(Last)
    end,
    make_raftnodestate(
        Id,
        Term,
        Role,
        VotedFor,
        log_index_list(Entries, #{}),
        LastIndex,
        LastTerm,
        CommitIndex,
        SnapIdx,
        SnapIdx,
        SnapTerm,
        #{},
        #{},
        #{},
        #{},
        true
    ).

%% Update term, step down to follower, and clear voted-for when rpc-term exceeds current term.
% local
% -spec step_down_if_higher(raftnodestate(), integer()) -> raftnodestate().
step_down_if_higher(St, RpcTerm) ->
    case (RpcTerm > raftnodestate_term(St)) of
        true ->
            set_st(
                St,
                [raftnodestate_with_term(RpcTerm), raftnodestate_with_role(follower), raftnodestate_with_voted_for(nil)]
            );
        false -> St
    end.

%% Transition a replica to follower in its current term without clearing voted-for.
% local
% -spec become_follower(raftnodestate()) -> raftnodestate().
become_follower(St) ->
    case (raftnodestate_role(St) =:= follower) of
        true -> St;
        false -> raftnodestate_with_role(St, follower)
    end.

%% Apply one replicated key/value command atomically, returning updated map and CAS status.
% local
% -spec apply_command_res(#{string() => string()}, raftcommand()) -> {#{string() => string()}, boolean()}.
apply_command_res(Kv, Cmd) ->
    Tag = al_at(Cmd, 0),
    Key = al_at(Cmd, 1),
    case (Tag =:= put) of
        true -> al_cons(al_put(Kv, Key, al_at(Cmd, 2)), true);
        false -> case (Tag =:= del) of
            true -> al_cons(case maps:is_key(Key, Kv) of
    true -> maps:remove(Key, Kv);
    false -> Kv
end, true);
            false -> case (Tag =:= cas) of
                true -> case (maps:is_key(Key, Kv) andalso (maps:get(Key, Kv, nil) =:= al_at(Cmd, 2))) of
                    true -> al_cons(al_put(Kv, Key, al_at(Cmd, 3)), true);
                    false -> [Kv]
                end;
                false -> al_cons(Kv, true)
            end
        end
    end.

%% Advance the application cursor and its KV image in one state allocation.
% local
% -spec st_with_applied(raftnodestate(), integer(), #{string() => string()}) -> raftnodestate().
st_with_applied(St, Idx, Kv) ->
    make_raftnodestate(
        raftnodestate_id(St),
        raftnodestate_term(St),
        raftnodestate_role(St),
        raftnodestate_voted_for(St),
        raftnodestate_log(St),
        raftnodestate_last_index(St),
        raftnodestate_last_term(St),
        raftnodestate_commit_index(St),
        Idx,
        raftnodestate_snapshot_index(St),
        raftnodestate_snapshot_term(St),
        raftnodestate_snapshot_kv(St),
        Kv,
        raftnodestate_next_index(St),
        raftnodestate_match_index(St),
        raftnodestate_alive(St)
    ).

%% Apply entries in (last-applied, commit-index] one at a time, collecting (index . result) pairs if needed.
% local
% -spec apply_collect(raftnodestate(), boolean(), list({integer(), boolean()})) -> {raftnodestate(), list({integer(), boolean()})}.
apply_collect(St, Collect, Results) ->
    Idx = al_wrap((raftnodestate_last_applied(St) + 1)),
    E = case (Idx =< raftnodestate_commit_index(St)) of
        true -> maps:get(Idx, raftnodestate_log(St), nil);
        false -> nil
    end,
    case (E =:= nil orelse E =:= []) of
        true -> al_cons(St, Results);
        false ->
            Res = apply_command_res(raftnodestate_kv(St), raftlogentry_cmd(E)),
            apply_collect(
                st_with_applied(St, Idx, al_car(Res)),
                Collect,
                case al_truthy(Collect) of
                    true -> al_cons(al_cons(Idx, al_cdr(Res)), Results);
                    false -> Results
                end
            )
    end.

%% Advance last-applied up to commit-index, applying newly committed entries to kv.
% -spec raft_apply_committed(raftnodestate()) -> raftnodestate().
raft_apply_committed(St) ->
    al_car(apply_collect(St, nil, nil)).

%% Evaluate RequestVote without effects, enforcing term, single-vote, bounds, and log freshness rules.
% -spec raft_request_vote(raftnodestate(), integer(), integer(), integer(), integer()) -> {raftnodestate(), boolean()}.
raft_request_vote(St, Candidate, Term, LastTerm, LastIndex) ->
    case ((Term < raftnodestate_term(St)) orelse
        (Term < 0) orelse
        (Term >= 1152921504606846974) orelse
        (Candidate < 0) orelse
        (LastTerm < 0) orelse
        (LastTerm > Term) orelse
        (LastIndex < 0) orelse
        (LastIndex >= 1152921504606846974)) of
        true -> [St];
        false ->
            St1 = step_down_if_higher(St, Term),
            Vf = raftnodestate_voted_for(St1),
            VoteOk = ((Vf =:= nil orelse Vf =:= []) orelse (Vf =:= Candidate)),
            LogOk = raft_log_up_to_date(
                LastTerm,
                LastIndex,
                raftnodestate_last_term(St1),
                raftnodestate_last_index(St1)
            ),
            Grant = case al_truthy(VoteOk) of true -> LogOk; false -> nil end,
            case al_truthy(Grant) of
                true ->
                    Voted = raftnodestate_with_voted_for(St1, Candidate),
                    al_cons(case (Candidate =:= raftnodestate_id(St1)) of
    true -> Voted;
    false -> become_follower(Voted)
end, true);
                false -> [St1]
            end
    end.

%% Process RequestVoteReply: ignore out-of-range terms, step down on higher term, else count vote.
% -spec raft_handle_vote_reply(raftnodestate(), integer(), boolean()) -> {raftnodestate(), boolean()}.
raft_handle_vote_reply(St, ReplyTerm, Granted) ->
    case (ReplyTerm >= 1152921504606846974) of
        true -> [St];
        false -> case (ReplyTerm > raftnodestate_term(St)) of
            true -> [step_down_if_higher(St, ReplyTerm)];
            false -> al_cons(St, case al_truthy(Granted) of
    true ->
        ((raftnodestate_role(St) =:= candidate) andalso (ReplyTerm =:= raftnodestate_term(St)));
    false -> nil
end)
        end
    end.

%% Append a client command at last-index + 1 in the leader's current term (O(log n), wrap-safe).
% -spec raft_client_append(raftnodestate(), raftcommand()) -> raftnodestate().
raft_client_append(St, Cmd) ->
    case (raftnodestate_last_index(St) >= 1152921504606846973) of
        true -> St;
        false ->
            Idx = al_wrap((raftnodestate_last_index(St) + 1)),
            Id = raftnodestate_id(St),
            St1 = st_append(St, make_raftlogentry(raftnodestate_term(St), Idx, Cmd)),
            raftnodestate_with_match_index(
                raftnodestate_with_next_index(St1, al_put(raftnodestate_next_index(St1), Id, al_wrap((Idx + 1)))),
                al_put(raftnodestate_match_index(St1), Id, Idx)
            )
    end.

%% Promote a candidate: reset peer progress and append the current-term no-op entry so the
%% new leader commits an entry of its own term (Raft section 8; required by ReadIndex).
% -spec raft_become_leader(raftnodestate(), integer()) -> raftnodestate().
raft_become_leader(St, N) ->
    become_leader_voters(St, acr_raft_store:voters_init(N)).

%% Single-pass contiguity check + conflict-only merge + entry count; returns (cons merged last-new)
%% or nil if entries are non-contiguous, carry non-monotonic or invalid terms, or conflict with committed/snapshot state.
% local
% -spec merge_contiguous(raftnodestate(), list(raftlogentry()), integer(), integer(), integer()) -> {raftnodestate(), integer()} | nil.
merge_contiguous(St, Entries, ExpectedIndex, RpcTerm, PrevTerm) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> al_cons(St, al_wrap((ExpectedIndex - 1)));
        false ->
            E = al_car(Entries),
            I = raftlogentry_index(E),
            Et = raftlogentry_term(E),
            case ((not (I =:= ExpectedIndex)) orelse (Et < 0) orelse (ExpectedIndex >= 1152921504606846974)) of
                true -> nil;
                false ->
                    Snap = raftnodestate_snapshot_index(St),
                    Last = raftnodestate_last_index(St),
                    NextExp = al_wrap((ExpectedIndex + 1)),
                    case (I < Snap) of
                        true -> merge_contiguous(St, al_cdr(Entries), NextExp, RpcTerm, PrevTerm);
                        false -> case ((Et > RpcTerm) orelse (Et < PrevTerm)) of
                            true -> nil;
                            false -> case (I =:= Snap) of
                                true -> case (Et =:= raftnodestate_snapshot_term(St)) of
                                    true -> merge_contiguous(St, al_cdr(Entries), NextExp, RpcTerm, Et);
                                    false -> nil
                                end;
                                false -> case (I > al_wrap((Last + 1))) of
                                    true -> nil;
                                    false -> case (I =:= al_wrap((Last + 1))) of
                                        true -> merge_contiguous(st_append(St, E), al_cdr(Entries), NextExp, RpcTerm, Et);
                                        false -> case (raft_term_at(St, I) =:= Et) of
                                            true -> merge_contiguous(St, al_cdr(Entries), NextExp, RpcTerm, Et);
                                            false -> case (I =< raftnodestate_commit_index(St)) of
                                                true -> nil;
                                                false -> merge_contiguous(
                                                    st_append(st_truncate_after(St, al_wrap((I - 1))), E),
                                                    al_cdr(Entries),
                                                    NextExp,
                                                    RpcTerm,
                                                    Et
                                                )
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Evaluate AppendEntries: term monotonicity, prev-index/prev-term match, conflict-only
%% truncation, and a monotonic commit-index bounded by the last new entry, then apply.
% -spec raft_append_entries(raftnodestate(), integer(), integer(), integer(), list(raftlogentry()), integer()) -> {raftnodestate(), boolean()}.
raft_append_entries(St, Term, PrevIndex, PrevTerm, Entries, LeaderCommit) ->
    case ((Term < raftnodestate_term(St)) orelse (Term >= 1152921504606846974)) of
        true -> [St];
        false ->
            St1 = become_follower(step_down_if_higher(St, Term)),
            case ((PrevIndex < 0) orelse
                (PrevIndex >= 1152921504606846974) orelse
                (PrevTerm < 0) orelse
                (PrevTerm > Term) orelse
                (PrevIndex > raftnodestate_last_index(St1))) of
                true -> [St1];
                false -> case ((PrevIndex >= raftnodestate_snapshot_index(St1)) andalso
                    (not (raft_term_at(St1, PrevIndex) =:= PrevTerm))) of
                    true -> [St1];
                    false -> Res = merge_contiguous(St1, Entries, al_wrap((PrevIndex + 1)), Term, PrevTerm),
                    case (Res =:= nil orelse Res =:= []) of
                        true -> [St1];
                        false ->
                            Merged = al_car(Res),
                            LastNew = al_cdr(Res),
                            OldCommit = raftnodestate_commit_index(Merged),
                            Cand = case (LeaderCommit < LastNew) of
                                true -> LeaderCommit;
                                false -> LastNew
                            end,
                            NewCommit = case (Cand > OldCommit) of
                                true -> Cand;
                                false -> OldCommit
                            end,
                            St2 = case (NewCommit > OldCommit) of
                                true -> raftnodestate_with_commit_index(Merged, NewCommit);
                                false -> Merged
                            end,
                            al_cons(case (NewCommit > raftnodestate_last_applied(St2)) of
    true -> raft_apply_committed(St2);
    false -> St2
end, true)
                    end
                end
            end
    end.

%% Advance leader commit-index strictly under Raft's Figure 8 rule and apply committed entries.
% -spec raft_advance_commit(raftnodestate(), integer()) -> raftnodestate().
raft_advance_commit(St, N) ->
    raft_apply_committed(advance_commit_voters(St, acr_raft_store:voters_init(N), raftnodestate_last_index(St))).

%% Handle AppendEntriesReply on a leader and apply any newly committed entries.
% -spec raft_handle_append_reply(raftnodestate(), integer(), integer(), boolean(), integer(), integer()) -> raftnodestate().
raft_handle_append_reply(St, Peer, ReplyTerm, Success, MatchIdx, ClusterSize) ->
    raft_apply_committed(append_reply_voters(St, Peer, ReplyTerm, Success, MatchIdx, acr_raft_store:voters_init(ClusterSize))).

%% Evaluate InstallSnapshot: enforce term monotonicity and bounds, ignore stale snapshots, and
%% retain the log suffix only when the snapshot's last entry matches the local log.
% -spec raft_install_snapshot(raftnodestate(), integer(), integer(), integer(), #{string() => string()}) -> {raftnodestate(), boolean()}.
raft_install_snapshot(St, Term, LastIncludedIndex, LastIncludedTerm, SnapKv) ->
    case ((Term < raftnodestate_term(St)) orelse
        (Term >= 1152921504606846974) orelse
        (LastIncludedIndex =< 0) orelse
        (LastIncludedIndex >= 1152921504606846974) orelse
        (LastIncludedTerm < 0) orelse
        (LastIncludedTerm > Term)) of
        true -> [St];
        false ->
            St1 = become_follower(step_down_if_higher(St, Term)),
            case ((LastIncludedIndex =< raftnodestate_commit_index(St1)) orelse
                (LastIncludedIndex =< raftnodestate_snapshot_index(St1))) of
                true -> al_cons(St1, true);
                false ->
                    SameEntry = (raft_term_at(St1, LastIncludedIndex) =:= LastIncludedTerm),
                    NewLog = case al_truthy(SameEntry) of
                        true ->
                            case (LastIncludedIndex =:= raftnodestate_last_index(St1)) of
                                true -> #{};
                                false ->
                                    log_drop_range(
                                        raftnodestate_log(St1),
                                        al_wrap((raftnodestate_snapshot_index(St1) + 1)),
                                        LastIncludedIndex
                                    )
                            end;
                        false -> #{}
                    end,
                    LastIndex = case al_truthy(SameEntry) of
                        true -> raftnodestate_last_index(St1);
                        false -> LastIncludedIndex
                    end,
                    LastTerm = case al_truthy(SameEntry) of
                        true -> raftnodestate_last_term(St1);
                        false -> LastIncludedTerm
                    end,
                    al_cons(make_raftnodestate(
    raftnodestate_id(St1),
    raftnodestate_term(St1),
    follower,
    raftnodestate_voted_for(St1),
    NewLog,
    LastIndex,
    LastTerm,
    LastIncludedIndex,
    LastIncludedIndex,
    LastIncludedIndex,
    LastIncludedTerm,
    SnapKv,
    SnapKv,
    raftnodestate_next_index(St1),
    raftnodestate_match_index(St1),
    raftnodestate_alive(St1)
), true)
            end
    end.

%% Handle InstallSnapshotReply on a leader, ignoring failed installs, and apply commits.
% -spec raft_handle_snapshot_reply(raftnodestate(), integer(), integer(), boolean(), integer(), integer()) -> raftnodestate().
raft_handle_snapshot_reply(St, Peer, ReplyTerm, Success, SnapIndex, ClusterSize) ->
    raft_apply_committed(
        snapshot_reply_voters(
            St,
            Peer,
            ReplyTerm,
            Success,
            SnapIndex,
            acr_raft_store:voters_init(ClusterSize)
        )
    ).

%% Compact applied entries up to last-applied into a snapshot, preserving the unapplied suffix.
%% O(1) when all retained entries are compacted, or O(min(prefix, suffix)) otherwise.
% -spec raft_compact_log(raftnodestate()) -> raftnodestate().
raft_compact_log(St) ->
    St1 = case (raftnodestate_commit_index(St) > raftnodestate_last_applied(St)) of
        true -> raft_apply_committed(St);
        false -> St
    end,
    Idx = raftnodestate_last_applied(St1),
    Snap = raftnodestate_snapshot_index(St1),
    Tm = raft_term_at(St1, Idx),
    case ((Idx =< Snap) orelse (Tm < 0)) of
        true -> St1;
        false ->
            Last = raftnodestate_last_index(St1),
            NewLog = case (Idx =:= Last) of
                true -> #{};
                false -> case (al_wrap((Last - Idx)) < al_wrap((Idx - Snap))) of
                    true -> log_copy_range(raftnodestate_log(St1), al_wrap((Idx + 1)), Last, #{});
                    false -> log_drop_range(raftnodestate_log(St1), al_wrap((Snap + 1)), Idx)
                end
            end,
            raftnodestate_with_snapshot_kv(
                raftnodestate_with_snapshot_term(
                    raftnodestate_with_snapshot_index(raftnodestate_with_log(St1, NewLog), Idx),
                    Tm
                ),
                raftnodestate_kv(St1)
            )
    end.

%% ReadIndex gate (Raft section 6.4): a leader may serve reads only after committing an entry
%% from its current term, so its commit-index covers every previously committed write.
% -spec raft_read_ready(raftnodestate()) -> boolean().
raft_read_ready(St) ->
    ((raftnodestate_role(St) =:= leader) andalso
        (raft_term_at(St, raftnodestate_commit_index(St)) =:= raftnodestate_term(St))).

%% True when command cmd is a Raft §6 membership configuration entry.
% local
% -spec config_cmd_p(raftcommand()) -> boolean().
config_cmd_p(Cmd) ->
    Tag = al_at(Cmd, 0),
    ((Tag =:= 'cfg-add') orelse (Tag =:= 'cfg-rem')).

%% Apply one config entry to voter list vs.
% local
% -spec apply_cfg_cmd(list(integer()), raftcommand()) -> list(integer()).
apply_cfg_cmd(Vs, Cmd) ->
    Tag = al_at(Cmd, 0),
    Nid = acr_raft_store:parse_node_id(al_at(Cmd, 1)),
    case (Nid < 0) of
        true -> Vs;
        false -> case (Tag =:= 'cfg-add') of
            true -> acr_raft_store:voters_add(Vs, Nid);
            false -> case (Tag =:= 'cfg-rem') of
                true -> acr_raft_store:voters_rem(Vs, Nid);
                false -> Vs
            end
        end
    end.

%% Replay configuration changes in chronological order, retaining the latest config index.
% local
% -spec replay_config(list(raftlogentry()), list(integer()), integer()) -> {list(integer()), integer()}.
replay_config(Es, Vs, Cidx) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(Vs, Cidx);
        false ->
            E = al_car(Es),
            Cmd = raftlogentry_cmd(E),
            case al_truthy(config_cmd_p(Cmd)) of
                true -> replay_config(al_cdr(Es), apply_cfg_cmd(Vs, Cmd), raftlogentry_index(E));
                false -> replay_config(al_cdr(Es), Vs, Cidx)
            end
    end.

%% Recompute active voters and latest config index from snapshot voters and retained log.
% local
% -spec recompute_config(list(integer()), raftnodestate()) -> {list(integer()), integer()}.
recompute_config(SnapVoters, St) ->
    replay_config(raft_log_entries(St), SnapVoters, 0).

%% Convert RaftLogEntry list into WalEntry list for disk persistence.
% local
% -spec entries_to_wal(list(raftlogentry()), list(acr_raft_store:walentry())) -> list(acr_raft_store:walentry()).
entries_to_wal(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Es),
            C = raftlogentry_cmd(E),
            entries_to_wal(
                al_cdr(Es),
                al_cons(acr_raft_store:make_walentry(
                    raftlogentry_term(E),
                    raftlogentry_index(E),
                    al_at(C, 0),
                    al_at(C, 1),
                    al_at(C, 2),
                    al_at(C, 3)
                ), Acc)
            )
    end.

%% Convert recovered WalEntry list into RaftLogEntry list.
% local
% -spec wal_to_entries(list(acr_raft_store:walentry()), list(raftlogentry())) -> list(raftlogentry()).
wal_to_entries(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Es),
            wal_to_entries(
                al_cdr(Es),
                al_cons(make_raftlogentry(
                    acr_raft_store:walentry_term(E),
                    acr_raft_store:walentry_index(E),
                    al_vec([
                        acr_raft_store:walentry_tag(E),
                        acr_raft_store:walentry_key(E),
                        acr_raft_store:walentry_v1(E),
                        acr_raft_store:walentry_v2(E)
                    ])
                ), Acc)
            )
    end.

%% One-shot proxy awaiting one RaftStoreReply and delivering it to a replica actor mailbox.
% local
% !caps: !actors
% -spec store_await_forward(pid(), integer()) -> atom().
store_await_forward(Back, Tok) ->
    Rep = receive
        R -> R
    after 10000 ->
        acr_raft_store:storeack(nil, "store timeout")
    end,
    (Back ! {nodestoredone, Tok, Rep}),
    done.

%% One-shot proxy for StoreInitNode.
% local
% !caps: !actors
% -spec proxy_init(pid(), integer(), list(integer()), pid(), integer()) -> atom().
proxy_init(Store, Nid, Vs, Back, Tok) ->
    (Store ! acr_raft_store:storeinitnode(Nid, Vs, self())),
    store_await_forward(Back, Tok).

%% One-shot proxy for StoreSaveMeta.
% local
% !caps: !actors
% -spec proxy_meta(pid(), integer(), integer(), integer() | nil, list(integer()), list(integer()), pid(), integer()) -> atom().
proxy_meta(Store, Nid, Term, Vf, Vs, BaseVs, Back, Tok) ->
    (Store ! acr_raft_store:storesavemeta(Nid, Term, Vf, Vs, BaseVs, self())),
    store_await_forward(Back, Tok).

%% One-shot proxy for StoreAppend.
% local
% !caps: !actors
% -spec proxy_append(pid(), integer(), list(acr_raft_store:walentry()), pid(), integer()) -> atom().
proxy_append(Store, Nid, Es, Back, Tok) ->
    (Store ! acr_raft_store:storeappend(Nid, Es, self())),
    store_await_forward(Back, Tok).

%% One-shot proxy for StoreTruncate.
% local
% !caps: !actors
% -spec proxy_trunc(pid(), integer(), integer(), pid(), integer()) -> atom().
proxy_trunc(Store, Nid, Keep, Back, Tok) ->
    (Store ! acr_raft_store:storetruncate(Nid, Keep, self())),
    store_await_forward(Back, Tok).

%% One-shot proxy for StoreSaveSnap.
% local
% !caps: !actors
% -spec proxy_snap(pid(), integer(), integer(), integer() | nil, list(integer()), integer(), integer(), list(integer()), #{string() => string()}, list(acr_raft_store:walentry()), pid(), integer()) -> atom().
proxy_snap(Store, Nid, Term, Vf, Vs, Sidx, Sterm, Svs, Skv, Rem, Back, Tok) ->
    (Store ! acr_raft_store:storesavesnap(Nid, Term, Vf, Vs, Sidx, Sterm, Svs, Skv, Rem, self())),
    store_await_forward(Back, Tok).

%% One-shot proxy for StoreCloseNode.
% local
% !caps: !actors
% -spec proxy_close(pid(), integer(), pid(), integer()) -> atom().
proxy_close(Store, Nid, Back, Tok) ->
    (Store ! acr_raft_store:storeclosenode(Nid, self())),
    store_await_forward(Back, Tok).

%% One-shot proxy for StoreShutdown used by the router on cluster stop.
% local
% !caps: !actors
% -spec proxy_shutdown(pid(), pid(), integer()) -> atom().
proxy_shutdown(Store, Back, Tok) ->
    (Store ! acr_raft_store:storeshutdown(self())),
    Ok = receive
        _ -> b
    after 5000 ->
        nil
    end,
    (Back ! {routerstoredone, Tok, Ok}),
    done.

%% Discard stale NodeTick messages queued while a replica was blocked on synchronous disk I/O
%% so a slow fsync cannot trigger an immediate burst of election ticks right after returning.
% local
% !caps: !actors
% -spec drain_stale_ticks(integer()) -> boolean().
drain_stale_ticks(Rem) ->
    case (Rem =< 0) of
        true -> true;
        false ->
            receive
                {nodetick} -> drain_stale_ticks(al_wrap((Rem - 1)))
            after 0 ->
                true
            end
    end.

%% Selectively await the NodeStoreDone reply matching tok without disturbing other mailbox messages.
% local
% !caps: !actors
% -spec await_node_store(integer()) -> acr_raft_store:raftstorereply().
await_node_store(Tok) ->
    Rep_1 = receive
        {nodestoredone, T0, Rep} when (T0 =:= Tok) -> Rep
    after 10000 ->
        acr_raft_store:storeack(nil, "store reply timeout")
    end,
    drain_stale_ticks(256),
    Rep_1.

%% Extract boolean acknowledgement from a RaftStoreReply (nil on failure or timeout).
% local
% -spec store_ack_ok(acr_raft_store:raftstorereply()) -> boolean().
store_ack_ok(Rep) ->
    case Rep of
        _ -> ok;
        _ -> nil
    end.

%% Persist hard state (term, voted-for, voters, immutable base-voters) synchronously; returns (cons rt ok).
% local
% !caps: !actors
% -spec persist_meta(raftnodert()) -> {raftnodert(), boolean()}.
persist_meta(Rt) ->
    Store = raftnodert_store(Rt),
    case (Store =:= nil orelse Store =:= []) of
        true -> al_cons(Rt, true);
        false ->
            St = raftnodert_st(Rt),
            Tok = al_wrap((raftnodert_store_seq(Rt) + 1)),
            spawn(fun() -> proxy_meta(Store, raftnodestate_id(St), raftnodestate_term(St), raftnodestate_voted_for(St), raftnodert_voters(Rt), raftnodert_snap_voters(Rt), self(), Tok) end),
            al_cons(raftnodert_with_store_seq(Rt, Tok), store_ack_ok(await_node_store(Tok)))
    end.

%% Persist appended log entries synchronously; returns (cons rt ok).
% local
% !caps: !actors
% -spec persist_append(raftnodert(), list(raftlogentry())) -> {raftnodert(), boolean()}.
persist_append(Rt, Es) ->
    Store = raftnodert_store(Rt),
    case ((Store =:= nil orelse Store =:= []) orelse (Es =:= nil orelse Es =:= [])) of
        true -> al_cons(Rt, true);
        false ->
            Tok = al_wrap((raftnodert_store_seq(Rt) + 1)),
            spawn(fun() -> proxy_append(Store, raftnodestate_id(raftnodert_st(Rt)), entries_to_wal(Es, nil), self(), Tok) end),
            al_cons(raftnodert_with_store_seq(Rt, Tok), store_ack_ok(await_node_store(Tok)))
    end.

%% Persist a conflict truncation record synchronously; returns (cons rt ok).
% local
% !caps: !actors
% -spec persist_truncate(raftnodert(), integer()) -> {raftnodert(), boolean()}.
persist_truncate(Rt, KeepIdx) ->
    Store = raftnodert_store(Rt),
    case (Store =:= nil orelse Store =:= []) of
        true -> al_cons(Rt, true);
        false ->
            Tok = al_wrap((raftnodert_store_seq(Rt) + 1)),
            spawn(fun() -> proxy_trunc(Store, raftnodestate_id(raftnodert_st(Rt)), KeepIdx, self(), Tok) end),
            al_cons(raftnodert_with_store_seq(Rt, Tok), store_ack_ok(await_node_store(Tok)))
    end.

%% Persist snapshot + compacted WAL atomically; returns (cons rt ok).
% local
% !caps: !actors
% -spec persist_snap(raftnodert()) -> {raftnodert(), boolean()}.
persist_snap(Rt) ->
    Store = raftnodert_store(Rt),
    case (Store =:= nil orelse Store =:= []) of
        true -> al_cons(Rt, true);
        false ->
            St = raftnodert_st(Rt),
            Tok = al_wrap((raftnodert_store_seq(Rt) + 1)),
            Rem = entries_to_wal(raft_log_entries(St), nil),
            spawn(fun() -> proxy_snap(Store, raftnodestate_id(St), raftnodestate_term(St), raftnodestate_voted_for(St), raftnodert_voters(Rt), raftnodestate_snapshot_index(St), raftnodestate_snapshot_term(St), raftnodert_snap_voters(Rt), raftnodestate_snapshot_kv(St), Rem, self(), Tok) end),
            al_cons(raftnodert_with_store_seq(Rt, Tok), store_ack_ok(await_node_store(Tok)))
    end.

%% Close a replica's WAL descriptor cleanly on crash simulation.
% local
% !caps: !actors
% -spec persist_close(raftnodert()) -> raftnodert().
persist_close(Rt) ->
    Store = raftnodert_store(Rt),
    case (Store =:= nil orelse Store =:= []) of
        true -> Rt;
        false ->
            Tok = al_wrap((raftnodert_store_seq(Rt) + 1)),
            spawn(fun() -> proxy_close(Store, raftnodestate_id(raftnodert_st(Rt)), self(), Tok) end),
            await_node_store(Tok),
            raftnodert_with_store_seq(Rt, Tok)
    end.

%% Recover a persistent replica's state from disk via StoreInitNode; uses immutable snap-voters as fallback base.
% local
% !caps: !actors
% -spec persist_recover(raftnodert()) -> {raftnodert(), boolean()}.
persist_recover(Rt) ->
    Store = raftnodert_store(Rt),
    case (Store =:= nil orelse Store =:= []) of
        true -> al_cons(Rt, true);
        false ->
            St0 = raftnodert_st(Rt),
            Nid = raftnodestate_id(St0),
            Tok = al_wrap((raftnodert_store_seq(Rt) + 1)),
            Rt0 = raftnodert_with_store_seq(Rt, Tok),
            spawn(fun() -> proxy_init(Store, Nid, raftnodert_snap_voters(Rt0), self(), Tok) end),
            case await_node_store(Tok) of
                _ -> Entries = wal_to_entries(acr_raft_store:raftrecovered_entries(rec), nil),
                Sidx = acr_raft_store:raftrecovered_snap_index(rec),
                Sterm = acr_raft_store:raftrecovered_snap_term(rec),
                Skv = acr_raft_store:raftrecovered_snap_kv(rec),
                Svs = acr_raft_store:raftrecovered_snap_voters(rec),
                Last = list_last_entry(Entries),
                Lidx = case (Last =:= nil orelse Last =:= []) of
                    true -> Sidx;
                    false -> raftlogentry_index(Last)
                end,
                Lterm = case (Last =:= nil orelse Last =:= []) of
                    true -> Sterm;
                    false -> raftlogentry_term(Last)
                end,
                St1 = make_raftnodestate(
                    Nid,
                    acr_raft_store:raftrecovered_term(rec),
                    follower,
                    acr_raft_store:raftrecovered_voted_for(rec),
                    log_index_list(Entries, #{}),
                    Lidx,
                    Lterm,
                    Sidx,
                    Sidx,
                    Sidx,
                    Sterm,
                    Skv,
                    Skv,
                    #{},
                    #{},
                    true
                ),
                Cfg = recompute_config(Svs, St1),
                Vs = case al_null(al_car(Cfg)) of
                    true -> acr_raft_store:raftrecovered_voters(rec);
                    false -> al_car(Cfg)
                end,
                Rt1 = set_st(
                    Rt0,
                    [raftnodert_with_st(St1), raftnodert_with_voters(Vs), raftnodert_with_snap_voters(Svs), raftnodert_with_config_index(al_cdr(Cfg)), raftnodert_with_n(al_len(Vs))]
                ),
                al_cons(Rt1, true);
                _ -> [Rt0]
            end
    end.

%% Count voters in vs whose match-index is at least idx (leader counts itself only if in vs).
% local
% -spec count_replicated_voters(list(integer()), integer(), integer(), integer(), #{integer() => integer()}, integer()) -> integer().
count_replicated_voters(Vs, Idx, LeaderId, LeaderLast, MatchMap, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            Id = al_car(Vs),
            Mi = case (Id =:= LeaderId) of
                true -> LeaderLast;
                false -> al_map_get_or(MatchMap, Id, 0)
            end,
            count_replicated_voters(
                al_cdr(Vs),
                Idx,
                LeaderId,
                LeaderLast,
                MatchMap,
                case (Mi >= Idx) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Scan current-term entries downward from start-idx for the highest majority-replicated index over vs.
% local
% -spec find_figure8_commit_voters(raftnodestate(), list(integer()), integer(), integer(), integer()) -> integer().
find_figure8_commit_voters(St, Vs, CurTerm, CurCommit, Idx) ->
    case (Idx =< CurCommit) of
        true -> CurCommit;
        false -> case (not (raft_term_at(St, Idx) =:= CurTerm)) of
            true -> CurCommit;
            false -> case al_truthy(raft_majority(
                count_replicated_voters(
                    Vs,
                    Idx,
                    raftnodestate_id(St),
                    raftnodestate_last_index(St),
                    raftnodestate_match_index(St),
                    0
                ),
                al_len(Vs)
            )) of
                true -> Idx;
                false -> find_figure8_commit_voters(St, Vs, CurTerm, CurCommit, al_wrap((Idx - 1)))
            end
        end
    end.

%% Raise a leader's commit-index under Figure 8 using dynamic voter set vs.
% local
% -spec advance_commit_voters(raftnodestate(), list(integer()), integer()) -> raftnodestate().
advance_commit_voters(St, Vs, StartIdx) ->
    CurCommit = raftnodestate_commit_index(St),
    case ((not (raftnodestate_role(St) =:= leader)) orelse (StartIdx =< CurCommit)) of
        true -> St;
        false ->
            Best = find_figure8_commit_voters(St, Vs, raftnodestate_term(St), CurCommit, StartIdx),
            case (Best > CurCommit) of
                true -> raftnodestate_with_commit_index(St, Best);
                false -> St
            end
    end.

%% Initialize leader next-index and match-index maps for every voter in vs.
% local
% -spec init_leader_maps_voters(list(integer()), integer(), #{integer() => integer()}, #{integer() => integer()}) -> {#{integer() => integer()}, #{integer() => integer()}}.
init_leader_maps_voters(Vs, NextVal, Ni, Mi) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(Ni, Mi);
        false ->
            init_leader_maps_voters(
                al_cdr(Vs),
                NextVal,
                al_put(Ni, al_car(Vs), NextVal),
                al_put(Mi, al_car(Vs), 0)
            )
    end.

%% Promote candidate to leader over dynamic voter set vs and append current-term no-op.
% local
% -spec become_leader_voters(raftnodestate(), list(integer())) -> raftnodestate().
become_leader_voters(St, Vs) ->
    Maps = init_leader_maps_voters(Vs, al_wrap((raftnodestate_last_index(St) + 1)), #{}, #{}),
    St1 = raftnodestate_with_match_index(
        raftnodestate_with_next_index(raftnodestate_with_role(St, leader), al_car(Maps)),
        al_cdr(Maps)
    ),
    raft_client_append(St1, al_vec([noop, "", "", ""])).

%% AppendEntriesReply core using dynamic voter set vs.
% local
% -spec append_reply_voters(raftnodestate(), integer(), integer(), boolean(), integer(), list(integer())) -> raftnodestate().
append_reply_voters(St, Peer, ReplyTerm, Success, MatchIdx, Vs) ->
    case (ReplyTerm >= 1152921504606846974) of
        true -> St;
        false -> case (ReplyTerm > raftnodestate_term(St)) of
            true -> step_down_if_higher(St, ReplyTerm);
            false -> case ((not (raftnodestate_role(St) =:= leader)) orelse (ReplyTerm < raftnodestate_term(St))) of
                true -> St;
                false -> case al_truthy(Success) of
                    true -> OldMatch = al_map_get_or(raftnodestate_match_index(St), Peer, 0),
                    NewMatch = case (MatchIdx > OldMatch) of
                        true -> MatchIdx;
                        false -> OldMatch
                    end,
                    Capped = case (NewMatch > raftnodestate_last_index(St)) of
                        true -> raftnodestate_last_index(St);
                        false -> NewMatch
                    end,
                    St1 = raftnodestate_with_match_index(
                        raftnodestate_with_next_index(St, al_put(raftnodestate_next_index(St), Peer, al_wrap((Capped + 1)))),
                        al_put(raftnodestate_match_index(St), Peer, Capped)
                    ),
                    case ((Capped > OldMatch) andalso (Capped > raftnodestate_commit_index(St1))) of
                        true -> advance_commit_voters(St1, Vs, Capped);
                        false -> St1
                    end;
                    false -> OldNext = al_map_get_or(raftnodestate_next_index(St), Peer, al_wrap((raftnodestate_last_index(St) + 1))),
                    Floor = al_wrap((al_map_get_or(raftnodestate_match_index(St), Peer, 0) + 1)),
                    Hinted = case (MatchIdx < 0) of
                        true -> 1;
                        false -> case (MatchIdx >= 1152921504606846974) of
                            true -> 1152921504606846975;
                            false -> al_wrap((MatchIdx + 1))
                        end
                    end,
                    Dec = case (Hinted < al_wrap((OldNext - 1))) of
                        true -> Hinted;
                        false -> al_wrap((OldNext - 1))
                    end,
                    Next = case (Dec > Floor) of
                        true -> Dec;
                        false -> Floor
                    end,
                    raftnodestate_with_next_index(
                        St,
                        al_put(raftnodestate_next_index(St), Peer, case (Next > 1) of
                            true -> Next;
                            false -> 1
                        end)
                    )
                end
            end
        end
    end.

%% InstallSnapshotReply core using dynamic voter set vs.
% local
% -spec snapshot_reply_voters(raftnodestate(), integer(), integer(), boolean(), integer(), list(integer())) -> raftnodestate().
snapshot_reply_voters(St, Peer, ReplyTerm, Success, SnapIndex, Vs) ->
    case (ReplyTerm >= 1152921504606846974) of
        true -> St;
        false -> case (ReplyTerm > raftnodestate_term(St)) of
            true -> step_down_if_higher(St, ReplyTerm);
            false -> case ((not (raftnodestate_role(St) =:= leader)) orelse
                (ReplyTerm < raftnodestate_term(St)) orelse
                (not al_truthy(Success))) of
                true -> St;
                false -> OldMatch = al_map_get_or(raftnodestate_match_index(St), Peer, 0),
                LastIdx = raftnodestate_last_index(St),
                RawMatch = case (SnapIndex > OldMatch) of
                    true -> SnapIndex;
                    false -> OldMatch
                end,
                Capped = case (RawMatch < LastIdx) of
                    true -> RawMatch;
                    false -> LastIdx
                end,
                St1 = raftnodestate_with_match_index(
                    raftnodestate_with_next_index(St, al_put(raftnodestate_next_index(St), Peer, al_wrap((Capped + 1)))),
                    al_put(raftnodestate_match_index(St), Peer, Capped)
                ),
                case ((Capped > OldMatch) andalso (Capped > raftnodestate_commit_index(St1))) of
                    true -> advance_commit_voters(St1, Vs, Capped);
                    false -> St1
                end
            end
        end
    end.

%% Count votes granted by members of vs.
% local
% -spec count_votes_voters(list(integer()), #{integer() => boolean()}, integer()) -> integer().
count_votes_voters(Vs, Votes, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            count_votes_voters(
                al_cdr(Vs),
                Votes,
                case al_truthy(al_map_get_or(Votes, al_car(Vs), nil)) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Build the initial follower state for one replica.
% local
% -spec initial_state(integer()) -> raftnodestate().
initial_state(Id) ->
    make_raftnodestate(Id, 0, follower, nil, #{}, 0, 0, 0, 0, 0, 0, #{}, #{}, #{}, #{}, true).

%% Send one peer RPC through the transport router.
% local
% !caps: !actors
% -spec rt_send(raftnodert(), integer(), raftrpc()) -> boolean().
rt_send(Rt, To, Rpc) ->
    (raftnodert_router(Rt) ! {routerrpc, raftnodestate_id(raftnodert_st(Rt)), To, Rpc}),
    true.

%% Build the AppendEntries (or InstallSnapshot when behind the snapshot) a leader owes a peer.
% local
% -spec replicate_rpc(raftnodert(), integer(), integer()) -> raftrpc().
replicate_rpc(Rt, Peer, Round) ->
    St = raftnodert_st(Rt),
    Last = raftnodestate_last_index(St),
    RawNi = al_map_get_or(raftnodestate_next_index(St), Peer, al_wrap((Last + 1))),
    Ni = case (RawNi > al_wrap((Last + 1))) of
        true -> al_wrap((Last + 1));
        false -> RawNi
    end,
    Snap = raftnodestate_snapshot_index(St),
    case (Ni =< Snap) of
        true -> {rpcsnapreq, raftnodestate_term(St), Snap, raftnodestate_snapshot_term(St), raftnodestate_snapshot_kv(St), raftnodert_snap_voters(Rt), Round};
        false ->
            Prev = al_wrap((Ni - 1)),
            Hi = case (al_wrap((Last - Prev)) > acr_raft_wire:max_batch()) of
                true -> al_wrap((Prev + acr_raft_wire:max_batch()));
                false -> Last
            end,
            {rpcappendreq, raftnodestate_term(St), Prev, raft_term_at(St, Prev), log_range(raftnodestate_log(St), Ni, Hi, nil), raftnodestate_commit_index(St), Round}
    end.

%% Use the shared tail RPC for caught-up peers. On a new write, lagging peers continue from
%% their own replies or the next heartbeat instead of getting an overlapping batch per write.
% local
% !caps: !actors
% -spec broadcast_append_fast(raftnodert(), list(integer()), integer(), raftrpc(), boolean()) -> boolean().
broadcast_append_fast(Rt, Peers, FastNi, FastRpc, TailOnly) ->
    case (Peers =:= nil orelse Peers =:= []) of
        true -> true;
        false ->
            Peer = al_car(Peers),
            St = raftnodert_st(Rt),
            case (Peer =:= raftnodestate_id(St)) of
                true -> broadcast_append_fast(Rt, al_cdr(Peers), FastNi, FastRpc, TailOnly);
                false ->
                    Last = raftnodestate_last_index(St),
                    RawNi = al_map_get_or(raftnodestate_next_index(St), Peer, al_wrap((Last + 1))),
                    Ni = case (RawNi > al_wrap((Last + 1))) of
                        true -> al_wrap((Last + 1));
                        false -> RawNi
                    end,
                    case (Ni =:= FastNi) of
                        true -> rt_send(Rt, Peer, FastRpc);
                        false -> case al_truthy(TailOnly) of
                            true -> true;
                            false -> rt_send(Rt, Peer, replicate_rpc(Rt, Peer, raftnodert_round(Rt)))
                        end
                    end,
                    broadcast_append_fast(Rt, al_cdr(Peers), FastNi, FastRpc, TailOnly)
            end
    end.

%% Replicate the new tail, or on a heartbeat send each voter its own outstanding suffix.
% local
% !caps: !actors
% -spec broadcast_append(raftnodert(), boolean()) -> boolean().
broadcast_append(Rt, TailOnly) ->
    St = raftnodert_st(Rt),
    Last = raftnodestate_last_index(St),
    Snap = raftnodestate_snapshot_index(St),
    Round = raftnodert_round(Rt),
    FastNi = case (Last > Snap) of
        true -> Last;
        false -> al_wrap((Last + 1))
    end,
    FastRpc = case (Last > Snap) of
        true ->
            Prev = al_wrap((Last - 1)),
            {rpcappendreq, raftnodestate_term(St), Prev, raft_term_at(St, Prev), begin
    Entry = maps:get(Last, raftnodestate_log(St), nil),
    case (Entry =:= nil orelse Entry =:= []) of
        true -> nil;
        false -> [Entry]
    end
end, raftnodestate_commit_index(St), Round};
        false -> {rpcappendreq, raftnodestate_term(St), Last, raftnodestate_last_term(St), nil, raftnodestate_commit_index(St), Round}
    end,
    broadcast_append_fast(Rt, raftnodert_voters(Rt), FastNi, FastRpc, TailOnly).

%% Send RequestVote for the candidate's current term to every voter in peers (excluding self).
% local
% !caps: !actors
% -spec broadcast_vote(raftnodert(), list(integer())) -> boolean().
broadcast_vote(Rt, Peers) ->
    case (Peers =:= nil orelse Peers =:= []) of
        true -> true;
        false ->
            Peer = al_car(Peers),
            St = raftnodert_st(Rt),
            case (Peer =:= raftnodestate_id(St)) of
                true -> broadcast_vote(Rt, al_cdr(Peers));
                false ->
                    rt_send(
                        Rt,
                        Peer,
                        {rpcvotereq, raftnodestate_term(St), raftnodestate_last_index(St), raftnodestate_last_term(St)}
                    ),
                    broadcast_vote(Rt, al_cdr(Peers))
            end
    end.

%% Start a new heartbeat/replication round (used by ticks and ReadIndex confirmation).
% local
% !caps: !actors
% -spec leader_round(raftnodert()) -> raftnodert().
leader_round(Rt) ->
    Rt1 = raftnodert_with_round(Rt, al_wrap((raftnodert_round(Rt) + 1))),
    broadcast_append(Rt1, nil),
    Rt1.

%% Become leader once a strict majority of voters granted votes: append no-op, persist durably, replicate.
% local
% !caps: !actors
% -spec maybe_win(raftnodert()) -> raftnodert().
maybe_win(Rt) ->
    St = raftnodert_st(Rt),
    Vs = raftnodert_voters(Rt),
    case ((raftnodestate_role(St) =:= candidate) andalso
        al_truthy(raft_majority(count_votes_voters(Vs, raftnodert_votes(Rt), 0), al_len(Vs)))) of
        true ->
            St1 = become_leader_voters(St, Vs),
            NoopEntries = case (raftnodestate_last_index(St1) > raftnodestate_last_index(St)) of
                true -> [maps:get(raftnodestate_last_index(St1), raftnodestate_log(St1), nil)];
                false -> nil
            end,
            Rt1 = set_st(
                Rt,
                [raftnodert_with_st(St1), raftnodert_with_leader_hint(raftnodestate_id(St)), raftnodert_with_leader_idle(0), raftnodert_with_acked(#{})]
            ),
            Pr = persist_append(Rt1, NoopEntries),
            case (not al_truthy(al_cdr(Pr))) of
                true -> raftnodert_with_store_seq(Rt, raftnodert_store_seq(al_car(Pr)));
                false ->
                    Rt2 = al_car(Pr),
                    (raftnodert_router(Rt2) ! {routervoters, raftnodert_voters(Rt2)}),
                    leader_round(Rt2)
            end;
        false -> Rt
    end.

%% Election timeout: increment term, vote for self, persist hard state durably, and request votes.
% local
% !caps: !actors
% -spec start_election(raftnodert()) -> raftnodert().
start_election(Rt) ->
    St = raftnodert_st(Rt),
    case (raftnodestate_term(St) >= 1152921504606846973) of
        true -> Rt;
        false ->
            Id = raftnodestate_id(St),
            St1 = raftnodestate_with_voted_for(
                raftnodestate_with_role(
                    raftnodestate_with_term(St, al_wrap((raftnodestate_term(St) + 1))),
                    candidate
                ),
                Id
            ),
            Pr = persist_meta(
                raftnodert_with_leader_hint(
                    raftnodert_with_votes(raftnodert_with_st(Rt, St1), al_put(#{}, Id, true)),
                    -1
                )
            ),
            case (not al_truthy(al_cdr(Pr))) of
                true -> raftnodert_with_store_seq(Rt, raftnodert_store_seq(al_car(Pr)));
                false ->
                    Rt1 = al_car(Pr),
                    broadcast_vote(Rt1, raftnodert_voters(Rt1)),
                    maybe_win(Rt1)
            end
    end.

%% Record that a peer acknowledged leadership for a heartbeat round and refresh leader-idle on quorum.
% local
% -spec note_ack(raftnodert(), integer(), integer()) -> raftnodert().
note_ack(Rt, Peer, Round) ->
    Acked = raftnodert_acked(Rt),
    Rt1 = case (Round > al_map_get_or(Acked, Peer, 0)) of
        true -> raftnodert_with_acked(Rt, al_put(Acked, Peer, Round));
        false -> Rt
    end,
    case (raftnodert_leader_idle(Rt1) =:= 0) of
        true -> Rt1;
        false ->
            Vs = raftnodert_voters(Rt1),
            Cnt = count_acked_voters(Vs, raftnodestate_id(raftnodert_st(Rt1)), raftnodert_acked(Rt1), Round, 0),
            case al_truthy(raft_majority(Cnt, al_len(Vs))) of
                true -> raftnodert_with_leader_idle(Rt1, 0);
                false -> Rt1
            end
    end.

%% Send a compact AppendEntries reply through the ordinary router, with a full-width fallback.
% local
% !caps: !actors
% -spec send_append_reply(raftnodert(), integer(), boolean(), integer(), integer()) -> boolean().
send_append_reply(Rt, To, Ok, Idx, Round) ->
    St = raftnodert_st(Rt),
    Term = raftnodestate_term(St),
    Packed = acr_raft_wire:pack_append(raftnodestate_id(St), To, Term, Ok, Idx, Round),
    case (Packed =:= nil orelse Packed =:= []) of
        true -> rt_send(Rt, To, {rpcappendresp, Term, Ok, Idx, Round});
        false ->
            (raftnodert_router(Rt) ! Packed),
            true
    end.

%% Maintain the active configuration incrementally for a tail extension. Overwritten log
%% suffixes can roll back membership and are recomputed from the snapshot instead.
% local
% -spec config_after_append(raftnodert(), raftnodestate(), raftnodestate(), integer(), list(raftlogentry())) -> {list(integer()), integer()}.
config_after_append(Rt, Old, St, PrevIndex, Entries) ->
    OldLast = raftnodestate_last_index(Old),
    Log = raftnodestate_log(St),
    Vs = raftnodert_voters(Rt),
    Ci = raftnodert_config_index(Rt),
    case (Log =:= raftnodestate_log(Old)) of
        true -> al_cons(Vs, Ci);
        false -> case (PrevIndex =:= OldLast) of
            true -> replay_config(Entries, Vs, Ci);
            false -> recompute_config(raftnodert_snap_voters(Rt), St)
        end
    end.

%% Locate the first overwritten retained index in an accepted batch; 0 means no truncation.
% local
% -spec first_conflict(raftnodestate(), list(raftlogentry())) -> integer().
first_conflict(Old, Entries) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> 0;
        false ->
            E = al_car(Entries),
            I = raftlogentry_index(E),
            case (I > raftnodestate_last_index(Old)) of
                true -> 0;
                false -> case ((I > raftnodestate_snapshot_index(Old)) andalso
                    (not (raft_term_at(Old, I) =:= raftlogentry_term(E)))) of
                    true -> I;
                    false -> first_conflict(Old, al_cdr(Entries))
                end
            end
    end.

%% Persist hard state and accepted log changes; report success only after every WAL write succeeds.
% local
% !caps: !actors
% -spec persist_after_append(raftnodert(), raftnodestate(), raftnodestate(), integer(), list(raftlogentry()), boolean()) -> {raftnodert(), boolean()}.
persist_after_append(Rt, Old, St1, PrevIndex, Entries, Ok) ->
    Cfg = config_after_append(Rt, Old, St1, PrevIndex, Entries),
    Vs1 = al_car(Cfg),
    Store = raftnodert_store(Rt),
    MetaChg = ((not (Store =:= nil orelse Store =:= [])) andalso
        ((not (raftnodestate_term(Old) =:= raftnodestate_term(St1))) orelse
            (not (raftnodestate_voted_for(Old) =:= raftnodestate_voted_for(St1))) orelse
            (not (raftnodert_voters(Rt) =:= Vs1)))),
    Rt0 = case (Old =:= St1) of
        true -> Rt;
        false -> raftnodert_with_st(Rt, St1)
    end,
    Rt1 = case ((Vs1 =:= raftnodert_voters(Rt)) andalso (al_cdr(Cfg) =:= raftnodert_config_index(Rt))) of
        true -> Rt0;
        false ->
            set_st(
                Rt0,
                [raftnodert_with_voters(Vs1), raftnodert_with_config_index(al_cdr(Cfg)), raftnodert_with_n(al_len(Vs1))]
            )
    end,
    Mpr = case al_truthy(MetaChg) of
        true -> persist_meta(Rt1);
        false -> al_cons(Rt1, true)
    end,
    case (not al_truthy(al_cdr(Mpr))) of
        true -> [raftnodert_with_store_seq(Rt, raftnodert_store_seq(al_car(Mpr)))];
        false -> case ((Store =:= nil orelse Store =:= []) orelse
            (not al_truthy(Ok)) orelse
            (Entries =:= nil orelse Entries =:= [])) of
            true -> Mpr;
            false -> Rt2 = al_car(Mpr),
            FailRt = case al_truthy(MetaChg) of
                true -> raftnodert_with_st(Rt, become_follower(step_down_if_higher(Old, raftnodestate_term(St1))));
                false -> Rt
            end,
            OldLast = raftnodestate_last_index(Old),
            NewLast = raftnodestate_last_index(St1),
            Conflict = case (PrevIndex < OldLast) of
                true -> first_conflict(Old, Entries);
                false -> 0
            end,
            Tpr = case (Conflict > 0) of
                true -> persist_truncate(Rt2, al_wrap((Conflict - 1)));
                false -> al_cons(Rt2, true)
            end,
            case (not al_truthy(al_cdr(Tpr))) of
                true -> [raftnodert_with_store_seq(FailRt, raftnodert_store_seq(al_car(Tpr)))];
                false ->
                    Rt3 = al_car(Tpr),
                    AppendFrom = case (Conflict > 0) of
                        true -> Conflict;
                        false -> al_wrap((OldLast + 1))
                    end,
                    ToWrite = case (AppendFrom =< NewLast) of
                        true -> log_range(raftnodestate_log(St1), AppendFrom, NewLast, nil);
                        false -> nil
                    end,
                    Apr = persist_append(Rt3, ToWrite),
                    case (not al_truthy(al_cdr(Apr))) of
                        true -> [raftnodert_with_store_seq(FailRt, raftnodert_store_seq(al_car(Apr)))];
                        false -> Apr
                    end
            end
        end
    end.

%% Persist a higher-term step-down meta change; on storage failure, drop leadership without faking persistence.
% local
% !caps: !actors
% -spec persist_stepdown(raftnodert(), raftnodestate(), raftnodestate()) -> raftnodert().
persist_stepdown(Rt, St, St1) ->
    case (raftnodestate_term(St) =:= raftnodestate_term(St1)) of
        true ->
            case (St =:= St1) of
                true -> Rt;
                false -> raftnodert_with_st(Rt, St1)
            end;
        false ->
            Pr = persist_meta(raftnodert_with_st(Rt, St1)),
            case al_truthy(al_cdr(Pr)) of
                true -> al_car(Pr);
                false ->
                    raftnodert_with_store_seq(
                        raftnodert_with_st(Rt, become_follower(St)),
                        raftnodert_store_seq(al_car(Pr))
                    )
            end
    end.

%% Reset election clocks on leader contact, avoiding allocations when nothing changed.
% local
% -spec reset_leader_contact(raftnodert(), integer()) -> raftnodert().
reset_leader_contact(Rt, From) ->
    case ((From =:= raftnodert_leader_hint(Rt)) andalso
        (raftnodert_idle(Rt) =:= 0) andalso
        (raftnodert_leader_idle(Rt) =:= 0)) of
        true -> Rt;
        false ->
            set_st(
                Rt,
                [raftnodert_with_leader_hint(From), raftnodert_with_idle(0), raftnodert_with_leader_idle(0)]
            )
    end.

%% Only replies that make progress or back the cursor up may trigger another send.
%% A duplicate/no-progress reply must not echo an outstanding batch indefinitely.
% local
% -spec append_retry_p(raftnodestate(), raftnodestate(), integer(), boolean()) -> boolean().
append_retry_p(Old, St, Peer, Ok) ->
    Last = raftnodestate_last_index(St),
    case al_truthy(Ok) of
        true ->
            Mi = al_map_get_or(raftnodestate_match_index(St), Peer, 0),
            ((Mi < Last) andalso (Mi > al_map_get_or(raftnodestate_match_index(Old), Peer, 0)));
        false ->
            DefaultNext = al_wrap((Last + 1)),
            (al_map_get_or(raftnodestate_next_index(St), Peer, DefaultNext) < al_map_get_or(raftnodestate_next_index(Old), Peer, DefaultNext))
    end.

%% Share the exact same replication, retry and leader-contact logic across both reply formats.
% local
% !caps: !actors
% -spec on_append_reply(raftnodert(), integer(), integer(), boolean(), integer(), integer()) -> raftnodert().
on_append_reply(Rt, From, Term, Ok, Idx, Round) ->
    St = raftnodert_st(Rt),
    St1 = append_reply_voters(St, From, Term, Ok, Idx, raftnodert_voters(Rt)),
    Rt1 = persist_stepdown(Rt, St, St1),
    St2 = raftnodert_st(Rt1),
    case ((Term =:= raftnodestate_term(St)) andalso (raftnodestate_role(St2) =:= leader)) of
        true ->
            Rt2 = note_ack(Rt1, From, Round),
            case (((not al_truthy(Ok)) orelse (Idx < raftnodestate_last_index(St2))) andalso
                al_truthy(append_retry_p(St, St2, From, Ok))) of
                true -> rt_send(Rt2, From, replicate_rpc(Rt2, From, raftnodert_round(Rt2)));
                false -> true
            end,
            Rt2;
        false -> Rt1
    end.

%% Handle one peer RPC or reply asynchronously, enforcing §4.2.3 leader-lease and durable persistence before reply.
% local
% !caps: !actors
% -spec node_handle_rpc(raftnodert(), integer(), raftrpc()) -> raftnodert().
node_handle_rpc(Rt, From, Rpc) ->
    St = raftnodert_st(Rt),
    Cur = raftnodestate_term(St),
    Vs = raftnodert_voters(Rt),
    case Rpc of
        {rpcvotereq, Term, LastIndex, LastTerm} -> case (raftnodert_leader_idle(Rt) < acr_raft_wire:min_election_ticks_for((not al_null(raftnodert_store(Rt))))) of
            true -> Rt;
            false ->
                R = raft_request_vote(St, From, Term, LastTerm, LastIndex),
                St1 = al_car(R),
                NeedM = ((not (raftnodestate_term(St) =:= raftnodestate_term(St1))) orelse
                    (not (raftnodestate_voted_for(St) =:= raftnodestate_voted_for(St1)))),
                Pr = case al_truthy(NeedM) of
                    true -> persist_meta(raftnodert_with_st(Rt, St1));
                    false -> al_cons(raftnodert_with_st(Rt, St1), true)
                end,
                case (not al_truthy(al_cdr(Pr))) of
                    true -> raftnodert_with_store_seq(Rt, raftnodert_store_seq(al_car(Pr)));
                    false ->
                        Rt1 = al_car(Pr),
                        rt_send(Rt1, From, {rpcvoteresp, raftnodestate_term(St1), al_cdr(R)}),
                        case al_truthy(al_cdr(R)) of
                            true -> raftnodert_with_idle(Rt1, 0);
                            false -> Rt1
                        end
                end
        end;
        {rpcvoteresp, Term_1, Granted} -> R_1 = raft_handle_vote_reply(St, Term_1, Granted),
        Rt1_1 = persist_stepdown(Rt, St, al_car(R_1)),
        case (al_truthy(al_cdr(R_1)) andalso (raftnodestate_role(raftnodert_st(Rt1_1)) =:= candidate)) of
            true -> maybe_win(raftnodert_with_votes(Rt1_1, al_put(raftnodert_votes(Rt1_1), From, true)));
            false -> Rt1_1
        end;
        {rpcappendreq, Term_2, PrevIndex, PrevTerm, Entries, LeaderCommit, Round} -> R_2 = raft_append_entries(St, Term_2, PrevIndex, PrevTerm, Entries, LeaderCommit),
        St1_1 = al_car(R_2),
        Ok = al_cdr(R_2),
        MatchIdx = case al_truthy(Ok) of
            true -> al_wrap((PrevIndex + al_len(Entries)));
            false -> raftnodestate_last_index(St1_1)
        end,
        Pr_1 = persist_after_append(Rt, St, St1_1, PrevIndex, Entries, Ok),
        case (not al_truthy(al_cdr(Pr_1))) of
            true -> al_car(Pr_1);
            false ->
                Rt1_2 = al_car(Pr_1),
                send_append_reply(Rt1_2, From, Ok, MatchIdx, Round),
                case (Term_2 >= Cur) of
                    true -> reset_leader_contact(Rt1_2, From);
                    false -> Rt1_2
                end
        end;
        {rpcappendresp, Term_3, Success, MatchIdx_1, Round_1} -> on_append_reply(Rt, From, Term_3, Success, MatchIdx_1, Round_1);
        {rpcsnapreq, Term_4, LastIndex_1, LastTerm_1, Kv, SnapVs, Round_2} -> R_3 = raft_install_snapshot(St, Term_4, LastIndex_1, LastTerm_1, Kv),
        St1_2 = al_car(R_3),
        Installed = case al_truthy(al_cdr(R_3)) of
            true ->
                (raftnodestate_snapshot_index(St1_2) > raftnodestate_snapshot_index(St));
            false -> nil
        end,
        Svs1 = case al_truthy(Installed) of
            true -> SnapVs;
            false -> raftnodert_snap_voters(Rt)
        end,
        Cfg = recompute_config(Svs1, St1_2),
        Rt0 = set_st(
            Rt,
            [raftnodert_with_st(St1_2), raftnodert_with_snap_voters(Svs1), raftnodert_with_voters(al_car(Cfg)), raftnodert_with_config_index(al_cdr(Cfg)), raftnodert_with_n(al_len(al_car(Cfg)))]
        ),
        Pr_2 = case al_truthy(Installed) of
            true -> persist_snap(Rt0);
            false -> case (not (raftnodestate_term(St) =:= raftnodestate_term(St1_2))) of
                true -> persist_meta(Rt0);
                false -> al_cons(Rt0, true)
            end
        end,
        case (not al_truthy(al_cdr(Pr_2))) of
            true -> raftnodert_with_store_seq(Rt, raftnodert_store_seq(al_car(Pr_2)));
            false ->
                Rt1_3 = al_car(Pr_2),
                rt_send(Rt1_3, From, {rpcsnapresp, raftnodestate_term(St1_2), al_cdr(R_3), LastIndex_1, Round_2}),
                case (Term_4 >= Cur) of
                    true -> reset_leader_contact(Rt1_3, From);
                    false -> Rt1_3
                end
        end;
        {rpcsnapresp, Term_5, Success_1, LastIndex_2, Round_3} -> St1_3 = snapshot_reply_voters(St, From, Term_5, Success_1, LastIndex_2, Vs),
        Rt1_4 = persist_stepdown(Rt, St, St1_3),
        St2 = raftnodert_st(Rt1_4),
        Current = ((Term_5 =:= Cur) andalso (raftnodestate_role(St2) =:= leader)),
        case (not al_truthy(Current)) of
            true -> Rt1_4;
            false ->
                Rt2 = note_ack(Rt1_4, From, Round_3),
                case (al_map_get_or(raftnodestate_match_index(St2), From, 0) < raftnodestate_last_index(St2)) of
                    true -> rt_send(Rt2, From, replicate_rpc(Rt2, From, raftnodert_round(Rt2)));
                    false -> true
                end,
                Rt2
        end;
        _ -> nil
    end.

%% Handle a Raft §6 single-server dynamic membership change ('cfg-add or 'cfg-rem) on the leader.
% local
% !caps: !actors
% -spec handle_config_write(raftnodert(), pid(), integer(), raftcommand()) -> raftnodert().
handle_config_write(Rt, ReplyTo, Ref, Cmd) ->
    St = raftnodert_st(Rt),
    Tag = al_at(Cmd, 0),
    Nid = acr_raft_store:parse_node_id(al_at(Cmd, 1)),
    Vs = raftnodert_voters(Rt),
    case ((raftnodert_config_index(Rt) > raftnodestate_commit_index(St)) orelse
        (raftnodestate_last_index(St) >= 1152921504606846973) orelse
        (Nid < 0) orelse
        ((Tag =:= 'cfg-add') andalso al_truthy(acr_raft_store:voters_has(Vs, Nid))) orelse
        ((Tag =:= 'cfg-rem') andalso
            ((not al_truthy(acr_raft_store:voters_has(Vs, Nid))) orelse (al_len(Vs) =< 1)))) of
        true -> (ReplyTo ! {raftreply, Ref, {resbool, nil}}),
        Rt;
        false -> St0 = raft_client_append(St, Cmd),
        Idx = raftnodestate_last_index(St0),
        St1 = case (Tag =:= 'cfg-add') of
            true ->
                raftnodestate_with_match_index(
                    raftnodestate_with_next_index(St0, al_put(raftnodestate_next_index(St0), Nid, al_wrap((Idx + 1)))),
                    al_put(raftnodestate_match_index(St0), Nid, 0)
                );
            false -> St0
        end,
        Vs1 = apply_cfg_cmd(Vs, Cmd),
        Entry = maps:get(Idx, raftnodestate_log(St1), nil),
        Pw = make_raftpendwrite(raftnodestate_term(St1), ReplyTo, Ref),
        Rt1 = set_st(
            Rt,
            [raftnodert_with_st(St1), raftnodert_with_voters(Vs1), raftnodert_with_config_index(Idx), raftnodert_with_n(al_len(Vs1)), raftnodert_with_pend_w(al_put(raftnodert_pend_w(Rt), Idx, Pw))]
        ),
        _Hb = case (not al_null(raftnodert_store(Rt))) of
            true -> broadcast_append(Rt, nil);
            false -> true
        end,
        Mpr = persist_meta(Rt1),
        Apr = case al_truthy(al_cdr(Mpr)) of
            true -> persist_append(al_car(Mpr), [Entry]);
            false -> Mpr
        end,
        case (not al_truthy(al_cdr(Apr))) of
            true ->
                (ReplyTo ! {raftreply, Ref, {resbool, nil}}),
                raftnodert_with_store_seq(Rt, raftnodert_store_seq(al_car(Apr)));
            false ->
                Rt2 = al_car(Apr),
                (raftnodert_router(Rt2) ! {routervoters, Vs1}),
                broadcast_append(Rt2, nil),
                Rt2
        end
    end.

%% Accept a client write, membership change, or ReadIndex read on the leader, or redirect.
% local
% !caps: !actors
% -spec node_handle_client(raftnodert(), pid(), integer(), raftclientreq()) -> raftnodert().
node_handle_client(Rt, ReplyTo, Ref, Req) ->
    St = raftnodert_st(Rt),
    case (not (raftnodestate_role(St) =:= leader)) of
        true ->
            (ReplyTo ! {raftreply, Ref, {resnotleader, raftnodert_leader_hint(Rt)}}),
            Rt;
        false ->
            case Req of
                {clientwrite, Cmd} -> case (not al_truthy(raft_read_ready(St))) of
                    true -> (ReplyTo ! {raftreply, Ref, {resnotready}}),
                    Rt;
                    false -> case (raftnodestate_last_index(St) >= 1152921504606846973) of
                        true -> (ReplyTo ! {raftreply, Ref, {resbool, nil}}),
                        Rt;
                        false -> case al_truthy(config_cmd_p(Cmd)) of
                            true -> handle_config_write(Rt, ReplyTo, Ref, Cmd);
                            false -> St1 = raft_client_append(St, Cmd),
                            Idx = raftnodestate_last_index(St1),
                            Entry = maps:get(Idx, raftnodestate_log(St1), nil),
                            Pw = make_raftpendwrite(raftnodestate_term(St1), ReplyTo, Ref),
                            Pr = persist_append(
                                raftnodert_with_pend_w(raftnodert_with_st(Rt, St1), al_put(raftnodert_pend_w(Rt), Idx, Pw)),
                                [Entry]
                            ),
                            case (not al_truthy(al_cdr(Pr))) of
                                true ->
                                    (ReplyTo ! {raftreply, Ref, {resbool, nil}}),
                                    raftnodert_with_store_seq(Rt, raftnodert_store_seq(al_car(Pr)));
                                false ->
                                    Rt1 = al_car(Pr),
                                    broadcast_append(Rt1, true),
                                    Rt1
                            end
                        end
                    end
                end;
                {clientread, Key} -> Round = al_wrap((raftnodert_round(Rt) + 1)),
                Pr_1 = make_raftpendread(Round, ReplyTo, Ref, Key),
                leader_round(raftnodert_with_pend_r(Rt, al_cons(Pr_1, raftnodert_pend_r(Rt))));
                _ -> nil
            end
    end.

%% Reply to pending writes whose indices were just applied, confirming only entries whose
%% committed term matches the term in which the client's command was appended.
% local
% !caps: !actors
% -spec answer_writes(raftnodert(), list({integer(), boolean()})) -> raftnodert().
answer_writes(Rt, Results) ->
    case (Results =:= nil orelse Results =:= []) of
        true -> Rt;
        false ->
            Idx = al_car(al_car(Results)),
            Ok = al_cdr(al_car(Results)),
            Pend = raftnodert_pend_w(Rt),
            Pw = maps:get(Idx, Pend, nil),
            case (Pw =:= nil orelse Pw =:= []) of
                true -> answer_writes(Rt, al_cdr(Results));
                false ->
                    (raftpendwrite_reply_to(Pw) ! case (al_truthy(Ok) andalso (raft_term_at(raftnodert_st(Rt), Idx) =:= raftpendwrite_term(Pw))) of
    true -> al_cons('raft-write-ok', raftpendwrite_ref(Pw));
    false -> {raftreply, raftpendwrite_ref(Pw), {resbool, nil}}
end),
                    answer_writes(raftnodert_with_pend_w(Rt, maps:remove(Idx, Pend)), al_cdr(Results))
            end
    end.

%% Report every pending write in keys as not acknowledged (leadership lost or replica crashed).
% local
% !caps: !actors
% -spec fail_writes(list(integer()), #{integer() => raftpendwrite()}) -> boolean().
fail_writes(Keys, Pend) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> true;
        false ->
            Pw = maps:get(al_car(Keys), Pend, nil),
            (raftpendwrite_reply_to(Pw) ! {raftreply, raftpendwrite_ref(Pw), {resbool, nil}}),
            fail_writes(al_cdr(Keys), Pend)
    end.

%% Report every pending read as unavailable after leadership loss.
% local
% !caps: !actors
% -spec fail_reads(list(raftpendread())) -> boolean().
fail_reads(Reads) ->
    case (Reads =:= nil orelse Reads =:= []) of
        true -> true;
        false ->
            Pr = al_car(Reads),
            (raftpendread_reply_to(Pr) ! {raftreply, raftpendread_ref(Pr), {resval, nil}}),
            fail_reads(al_cdr(Reads))
    end.

%% Count voters in vs (self included if in vs) that acknowledged a heartbeat round >= round.
% local
% -spec count_acked_voters(list(integer()), integer(), #{integer() => integer()}, integer(), integer()) -> integer().
count_acked_voters(Vs, SelfId, Acked, Round, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            Id = al_car(Vs),
            count_acked_voters(
                al_cdr(Vs),
                SelfId,
                Acked,
                Round,
                case ((Id =:= SelfId) orelse (al_map_get_or(Acked, Id, 0) >= Round)) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Serve every pending read whose heartbeat round reached a quorum once the ReadIndex gate holds.
% local
% !caps: !actors
% -spec answer_reads(raftnodert(), list(raftpendread()), list(raftpendread())) -> raftnodert().
answer_reads(Rt, Reads, Keep) ->
    case (Reads =:= nil orelse Reads =:= []) of
        true -> raftnodert_with_pend_r(Rt, Keep);
        false ->
            Pr = al_car(Reads),
            St = raftnodert_st(Rt),
            Vs = raftnodert_voters(Rt),
            Ready = case al_truthy(raft_read_ready(St)) of
                true ->
                    raft_majority(
                        count_acked_voters(Vs, raftnodestate_id(St), raftnodert_acked(Rt), raftpendread_round(Pr), 0),
                        al_len(Vs)
                    );
                false -> nil
            end,
            case al_truthy(Ready) of
                true ->
                    Kv = raftnodestate_kv(St),
                    Key = raftpendread_key(Pr),
                    (raftpendread_reply_to(Pr) ! {raftreply, raftpendread_ref(Pr), {resval, case maps:is_key(Key, Kv) of
    true -> maps:get(Key, Kv, nil);
    false -> nil
end}}),
                    answer_reads(Rt, al_cdr(Reads), Keep);
                false -> answer_reads(Rt, al_cdr(Reads), al_cons(Pr, Keep))
            end
    end.

%% Announce a term or role change to the router's discovery table.
% local
% !caps: !actors
% -spec announce(raftnodert()) -> boolean().
announce(Rt) ->
    St = raftnodert_st(Rt),
    (raftnodert_router(Rt) ! {routerrole, raftnodestate_id(St), raftnodestate_term(St), raftnodestate_role(St)}),
    true.

%% Compact applied log entries into a snapshot, updating snap-voters and persisting durably; returns (cons rt ok).
% local
% !caps: !actors
% -spec node_compact_now(raftnodert()) -> {raftnodert(), boolean()}.
node_compact_now(Rt) ->
    St0 = raftnodert_st(Rt),
    OldSnap = raftnodestate_snapshot_index(St0),
    St1 = raft_compact_log(St0),
    NewSnap = raftnodestate_snapshot_index(St1),
    case (NewSnap =< OldSnap) of
        true -> al_cons(Rt, (OldSnap > 0));
        false ->
            Prefix = log_range(raftnodestate_log(St0), al_wrap((OldSnap + 1)), NewSnap, nil),
            Svs1 = al_car(replay_config(Prefix, raftnodert_snap_voters(Rt), 0)),
            Rt1 = raftnodert_with_snap_voters(raftnodert_with_st(Rt, St1), Svs1),
            Rt2 = case (raftnodert_config_index(Rt1) =< NewSnap) of
                true -> raftnodert_with_config_index(Rt1, 0);
                false -> Rt1
            end,
            Pr = persist_snap(Rt2),
            case al_truthy(al_cdr(Pr)) of
                true -> Pr;
                false -> [raftnodert_with_store_seq(Rt, raftnodert_store_seq(al_car(Pr)))]
            end
    end.

%% After each event: commit (for 1-voter clusters), apply commits, step down on self-removal,
%% answer/fail pending calls, auto-compact, and announce term/role changes.
% local
% !caps: !actors
% -spec node_progress(raftnodestate(), raftnodert()) -> raftnodert().
node_progress(Old, Rt) ->
    St0 = raftnodert_st(Rt),
    Vs = raftnodert_voters(Rt),
    St = case ((al_len(Vs) =:= 1) andalso al_truthy(acr_raft_store:voters_has(Vs, raftnodestate_id(St0)))) of
        true -> advance_commit_voters(St0, Vs, raftnodestate_last_index(St0));
        false -> St0
    end,
    Rt1 = case (raftnodestate_commit_index(St) > raftnodestate_last_applied(St)) of
        true -> Ap = apply_collect(St, (al_len(raftnodert_pend_w(Rt)) > 0), nil),
        answer_writes(raftnodert_with_st(Rt, al_car(Ap)), al_cdr(Ap));
        false -> case (St =:= St0) of
            true -> Rt;
            false -> raftnodert_with_st(Rt, St)
        end
    end,
    St1 = raftnodert_st(Rt1),
    SelfRemoved = ((raftnodestate_role(St1) =:= leader) andalso
        (not al_truthy(acr_raft_store:voters_has(raftnodert_voters(Rt1), raftnodestate_id(St1)))) andalso
        (raftnodestate_commit_index(St1) >= raftnodert_config_index(Rt1))),
    Rt1b = case al_truthy(SelfRemoved) of
        true -> raftnodert_with_st(Rt1, raftnodestate_with_role(St1, follower));
        false -> Rt1
    end,
    Leader = (raftnodestate_role(raftnodert_st(Rt1b)) =:= leader),
    Rt2 = case al_truthy(Leader) of
        true -> case al_null(raftnodert_pend_r(Rt1b)) of
            true -> Rt1b;
            false -> answer_reads(Rt1b, raftnodert_pend_r(Rt1b), nil)
        end;
        false -> case ((al_len(raftnodert_pend_w(Rt1b)) =:= 0) andalso al_null(raftnodert_pend_r(Rt1b))) of
            true -> Rt1b;
            false -> fail_writes(maps:keys(raftnodert_pend_w(Rt1b)), raftnodert_pend_w(Rt1b)),
            fail_reads(raftnodert_pend_r(Rt1b)),
            raftnodert_with_pend_r(raftnodert_with_pend_w(Rt1b, #{}), nil)
        end
    end,
    St2 = raftnodert_st(Rt2),
    Rt3 = case (al_wrap((raftnodestate_last_applied(St2) - raftnodestate_snapshot_index(St2))) >= acr_raft_wire:compact_threshold()) of
        true -> al_car(node_compact_now(Rt2));
        false -> Rt2
    end,
    case ((not (raftnodestate_term(Old) =:= raftnodestate_term(St2))) orelse
        (not (raftnodestate_role(Old) =:= raftnodestate_role(St2)))) of
        true -> announce(Rt3);
        false -> true
    end,
    Rt3.

%% Crash: drop volatile state, close WAL fd if persistent, and announce follower/down.
% local
% !caps: !actors
% -spec node_crash(raftnodert()) -> raftnodert().
node_crash(Rt) ->
    St = raftnodert_st(Rt),
    St1 = raftnodestate_with_alive(raftnodestate_with_role(St, follower), nil),
    Rt1 = persist_close(
        raftnodert_with_down(
            raftnodert_with_pend_r(
                raftnodert_with_pend_w(raftnodert_with_votes(raftnodert_with_st(Rt, St1), #{}), #{}),
                nil
            ),
            true
        )
    ),
    announce(Rt1),
    Rt1.

%% Restart: replay from disk WAL+snapshot if persistent (or recover in-memory persistent fields).
%% Returns (cons updated-rt ok); ok is nil if disk replay failed due to corruption.
% local
% !caps: !actors
% -spec node_restart(raftnodert()) -> {raftnodert(), boolean()}.
node_restart(Rt) ->
    case (not al_null(raftnodert_store(Rt))) of
        true ->
            Rr = persist_recover(Rt),
            case (not al_truthy(al_cdr(Rr))) of
                true -> [al_car(Rr)];
                false ->
                    Rt1 = set_st(
                        al_car(Rr),
                        [raftnodert_with_down(nil), raftnodert_with_acked(#{}), raftnodert_with_leader_hint(-1), raftnodert_with_idle(0), raftnodert_with_leader_idle(acr_raft_wire:min_election_ticks_for(true))]
                    ),
                    announce(Rt1),
                    al_cons(Rt1, true)
            end;
        false ->
            St = raftnodert_st(Rt),
            Snap = raftnodestate_snapshot_index(St),
            St1 = make_raftnodestate(
                raftnodestate_id(St),
                raftnodestate_term(St),
                follower,
                raftnodestate_voted_for(St),
                raftnodestate_log(St),
                raftnodestate_last_index(St),
                raftnodestate_last_term(St),
                Snap,
                Snap,
                Snap,
                raftnodestate_snapshot_term(St),
                raftnodestate_snapshot_kv(St),
                raftnodestate_snapshot_kv(St),
                #{},
                #{},
                true
            ),
            Rt1_1 = set_st(
                Rt,
                [raftnodert_with_st(St1), raftnodert_with_down(nil), raftnodert_with_acked(#{}), raftnodert_with_leader_hint(-1), raftnodert_with_idle(0), raftnodert_with_leader_idle(acr_raft_wire:min_election_ticks())]
            ),
            announce(Rt1_1),
            al_cons(Rt1_1, true)
    end.

%% Logical clock tick: leaders heartbeat; voters count ticks and elect; removed nodes stay silent.
% local
% !caps: !actors
% -spec node_tick(raftnodert()) -> raftnodert().
node_tick(Rt) ->
    St = raftnodert_st(Rt),
    Vs = raftnodert_voters(Rt),
    Idle = al_wrap((raftnodert_idle(Rt) + 1)),
    Lidle0 = raftnodert_leader_idle(Rt),
    Lidle = case (Lidle0 < 100) of
        true -> al_wrap((Lidle0 + 1));
        false -> 100
    end,
    case raftnodestate_role(St) of
        leader -> Rt0 = raftnodert_with_leader_idle(
            Rt,
            case ((al_len(Vs) =:= 1) andalso al_truthy(acr_raft_store:voters_has(Vs, raftnodestate_id(St)))) of
                true -> 0;
                false -> Lidle
            end
        ),
        leader_round(Rt0);
        AlCase_1 when AlCase_1 =:= follower; AlCase_1 =:= candidate -> Rt0_1 = raftnodert_with_leader_idle(Rt, Lidle),
        case (not al_truthy(acr_raft_store:voters_has(Vs, raftnodestate_id(St)))) of
            true -> Rt0_1;
            false -> case (Idle >= election_ticks(St, al_len(Vs), (not al_null(raftnodert_store(Rt))))) of
                true -> start_election(raftnodert_with_idle(Rt0_1, 0));
                false -> raftnodert_with_idle(Rt0_1, Idle)
            end
        end;
        _ -> nil
    end.

%% Stop the private ticker actor, if one was started.
% local
% !caps: !actors
% -spec stop_ticker(raftnodert()) -> atom().
stop_ticker(Rt) ->
    Tk = raftnodert_ticker(Rt),
    case (Tk =:= nil orelse Tk =:= []) of
        true -> stopped;
        false ->
            (Tk ! {tickstop}),
            stopped
    end.

%% Private ticker actor: sends one NodeTick per period until told to stop.
% local
% !caps: !actors
% -spec tick_loop(pid()) -> atom().
tick_loop(Node) ->
    receive
        {tickstop} -> stopped
    after acr_raft_wire:tick_ms() ->
        (Node ! {nodetick}),
        tick_loop(Node)
    end.

%% Crashed replica loop: no timers; drops RPCs and client calls until restarted or stopped.
% local
% !caps: !actors
% -spec node_down_loop(raftnodert()) -> atom().
node_down_loop(Rt) ->
    receive
        {noderestart, ReplyTo, Ref} -> Rr = node_restart(Rt),
        (ReplyTo ! {raftreply, Ref, {resbool, al_cdr(Rr)}}),
        case al_truthy(al_cdr(Rr)) of
            true -> node_loop(al_car(Rr));
            false -> node_down_loop(al_car(Rr))
        end;
        {nodeinspect, ReplyTo_1, Ref_1} -> (ReplyTo_1 ! {raftreply, Ref_1, {resstate, raftnodert_st(Rt)}}),
        node_down_loop(Rt);
        {nodevoters, ReplyTo_2, Ref_2} -> (ReplyTo_2 ! {raftreply, Ref_2, {resvoters, raftnodert_voters(Rt)}}),
        node_down_loop(Rt);
        {nodecompact, ReplyTo_3, Ref_3} -> (ReplyTo_3 ! {raftreply, Ref_3, {resbool, nil}}),
        node_down_loop(Rt);
        {noderpc, _, _} -> node_down_loop(Rt);
        [_ | _] -> node_down_loop(Rt);
        {nodeclient, _, _, _} -> node_down_loop(Rt);
        {nodestoredone, _, _} -> node_down_loop(Rt);
        {nodetick} -> node_down_loop(Rt);
        {nodecrash, ReplyTo_4, Ref_4} -> (ReplyTo_4 ! {raftreply, Ref_4, {resbool, true}}),
        node_down_loop(Rt);
        {nodestop} -> stop_ticker(Rt)
    end.

%% Autonomous replica actor loop handling RPCs, client calls, timers, and fault injection.
% local
% !caps: !actors
% -spec node_loop(raftnodert()) -> atom().
node_loop(Rt) ->
    Old = raftnodert_st(Rt),
    receive
        {noderpc, From, Rpc} -> node_loop(node_progress(Old, node_handle_rpc(Rt, From, Rpc)));
        [A | B] -> case (al_truthy(fixnump(A)) andalso
            al_truthy(fixnump(B)) andalso
            (acr_raft_wire:packed_to(A) =:= raftnodestate_id(Old))) of
            true ->
                node_loop(
                    node_progress(
                        Old,
                        on_append_reply(
                            Rt,
                            acr_raft_wire:packed_from(A),
                            acr_raft_wire:packed_term(A),
                            acr_raft_wire:packed_ok(A),
                            acr_raft_wire:packed_match(B),
                            acr_raft_wire:packed_round(B)
                        )
                    )
                );
            false -> node_loop(Rt)
        end;
        {nodeclient, ReplyTo, Ref, Req} -> node_loop(node_progress(Old, node_handle_client(Rt, ReplyTo, Ref, Req)));
        {nodeinspect, ReplyTo_1, Ref_1} -> (ReplyTo_1 ! {raftreply, Ref_1, {resstate, raftnodert_st(Rt)}}),
        node_loop(Rt);
        {nodevoters, ReplyTo_2, Ref_2} -> (ReplyTo_2 ! {raftreply, Ref_2, {resvoters, raftnodert_voters(Rt)}}),
        node_loop(Rt);
        {nodecompact, ReplyTo_3, Ref_3} -> Cr = node_compact_now(Rt),
        (ReplyTo_3 ! {raftreply, Ref_3, {resbool, al_cdr(Cr)}}),
        node_loop(al_car(Cr));
        {nodecrash, ReplyTo_4, Ref_4} -> Rt1 = node_crash(Rt),
        (ReplyTo_4 ! {raftreply, Ref_4, {resbool, true}}),
        node_down_loop(Rt1);
        {noderestart, ReplyTo_5, Ref_5} -> (ReplyTo_5 ! {raftreply, Ref_5, {resbool, true}}),
        node_loop(Rt);
        {nodestoredone, _, _} -> node_loop(Rt);
        {nodetick} -> node_loop(node_progress(Old, node_tick(Rt)));
        {nodestop} -> persist_close(Rt),
        stop_ticker(Rt)
    end.

%% Replica actor entry: recover from disk if persistent, start ticker, then enter event loop.
% local
% !caps: !actors
% -spec node_start(raftnodert()) -> atom().
node_start(Rt) ->
    Rr = persist_recover(Rt),
    Rt1 = raftnodert_with_ticker(al_car(Rr), spawn(fun() -> tick_loop(self()) end)),
    case al_truthy(al_cdr(Rr)) of
        true ->
            announce(Rt1),
            node_loop(Rt1);
        false -> node_down_loop(raftnodert_with_down(Rt1, true))
    end.

%% Spawn one replica actor bound to router with immutable initial config vs and optional storage.
% local
% !caps: !actors
% -spec spawn_one_node(integer(), list(integer()), pid(), pid() | nil) -> pid().
spawn_one_node(Id, Vs, Router, Store) ->
    Result_1 = begin
        Rt = make_raftnodert(
            initial_state(Id),
            al_len(Vs),
            Router,
            #{},
            -1,
            0,
            #{},
            #{},
            nil,
            nil,
            0,
            acr_raft_wire:min_election_ticks_for((not (Store =:= nil orelse Store =:= []))),
            nil,
            Vs,
            Vs,
            0,
            Store,
            0
        ),
        spawn(fun() -> node_start(Rt) end)
    end,
    al_assert((al_truthy(raftnodecontrol) orelse al_truthy('rw/packedappend')), "ensures"),
    Result_1.

%% Spawn every initial replica actor bound to the router and return the id -> pid map.
% local
% !caps: !actors
% -spec spawn_nodes(integer(), integer(), list(integer()), pid(), pid() | nil, #{integer() => pid()}) -> #{integer() => pid()}.
spawn_nodes(Id, N, Vs, Router, Store, Nodes) ->
    case (Id >= N) of
        true -> Nodes;
        false ->
            spawn_nodes(
                al_wrap((Id + 1)),
                N,
                Vs,
                Router,
                Store,
                al_put(Nodes, Id, spawn_one_node(Id, Vs, Router, Store))
            )
    end.

%% Return true when node id exists in the router and is currently alive.
% local
% -spec router_alive_p(raftrouterst(), integer()) -> boolean().
router_alive_p(Rs, Id) ->
    case al_truthy(maps:get(Id, raftrouterst_alive(Rs), nil)) of
        true ->
            maps:is_key(Id, raftrouterst_nodes(Rs));
        false -> nil
    end.

%% Find the destination of a live link; an empty group map means the cluster is not partitioned.
% local
% -spec router_destination(raftrouterst(), integer(), integer()) -> pid() | nil.
router_destination(Rs, A, B) ->
    case (al_truthy(router_alive_p(Rs, A)) andalso
        al_truthy(maps:get(B, raftrouterst_alive(Rs), nil)) andalso
        al_truthy(begin
            Groups = raftrouterst_groups(Rs),
            ((al_len(Groups) =:= 0) orelse
                (acr_raft_wire:node_group(Groups, A) =:= acr_raft_wire:node_group(Groups, B)))
        end)) of
        true -> maps:get(B, raftrouterst_nodes(Rs), nil);
        false -> nil
    end.

%% Count live voters in vs carrying one partition label.
% local
% -spec live_in_group_voters(raftrouterst(), list(integer()), integer(), integer()) -> integer().
live_in_group_voters(Rs, Vs, Group, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            Id = al_car(Vs),
            live_in_group_voters(
                Rs,
                al_cdr(Vs),
                Group,
                case (al_truthy(router_alive_p(Rs, Id)) andalso
                    (acr_raft_wire:node_group(raftrouterst_groups(Rs), Id) =:= Group)) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Discovery: the highest-term live self-announced leader in voters whose component holds a majority.
% local
% -spec router_best_leader_voters(raftrouterst(), list(integer()), integer(), integer()) -> integer().
router_best_leader_voters(Rs, Vs, Best, BestTerm) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Best;
        false ->
            Id = al_car(Vs),
            Term = al_map_get_or(raftrouterst_terms(Rs), Id, 0),
            case (al_truthy(router_alive_p(Rs, Id)) andalso
                (al_map_get_or(raftrouterst_roles(Rs), Id, follower) =:= leader) andalso
                al_truthy(raft_majority(
                    live_in_group_voters(
                        Rs,
                        raftrouterst_voters(Rs),
                        acr_raft_wire:node_group(raftrouterst_groups(Rs), Id),
                        0
                    ),
                    al_len(raftrouterst_voters(Rs))
                )) andalso
                (Term > BestTerm)) of
                true -> router_best_leader_voters(Rs, al_cdr(Vs), Id, Term);
                false -> router_best_leader_voters(Rs, al_cdr(Vs), Best, BestTerm)
            end
    end.

%% Recompute and cache the discovered majority-backed leader id after topology/role/voter changes.
% local
% -spec router_refresh_leader(raftrouterst()) -> raftrouterst().
router_refresh_leader(Rs) ->
    raftrouterst_with_cached_leader(Rs, router_best_leader_voters(Rs, raftrouterst_voters(Rs), -1, -1)).

%% Send an RPC on a link already checked by the router.
% local
% !caps: !actors
% -spec deliver_rpc(pid(), integer(), rafttransport()) -> boolean().
deliver_rpc(P, From, Rpc) ->
    case Rpc of
        {transportpacked, Packed} -> (P ! Packed);
        {transportrpc, Full} -> (P ! {noderpc, From, Full});
        _ -> nil
    end,
    true.

%% Deliver one RPC to a node when the link is currently up.
% local
% !caps: !actors
% -spec router_deliver(raftrouterst(), integer(), integer(), rafttransport()) -> boolean().
router_deliver(Rs, From, To, Rpc) ->
    P = router_destination(Rs, From, To),
    case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> deliver_rpc(P, From, Rpc)
    end.

%% Release a message held back for reordering (it is now delivered after a later message).
% local
% !caps: !actors
% -spec release_held(raftrouterst()) -> raftrouterst().
release_held(Rs) ->
    Held = raftrouterst_held(Rs),
    case (Held =:= nil orelse Held =:= []) of
        true -> Rs;
        false ->
            router_deliver(Rs, raftrouterst_held_from(Rs), raftrouterst_held_to(Rs), Held),
            raftrouterst_with_held(Rs, nil)
    end.

%% Forward one peer RPC, applying partitions, liveness, and deterministic drop/dup/reorder chaos.
%% Fast-paths the common zero-chaos case without modulo arithmetic or HAMT stat updates.
% local
% !caps: !actors
% -spec router_forward(raftrouterst(), integer(), integer(), rafttransport()) -> raftrouterst().
router_forward(Rs, From, To, Rpc) ->
    P = router_destination(Rs, From, To),
    case (P =:= nil orelse P =:= []) of
        true -> raftrouterst_with_stat_drop(Rs, al_wrap((raftrouterst_stat_drop(Rs) + 1)));
        false -> case ((raftrouterst_drop_every(Rs) =:= 0) andalso
            (raftrouterst_dup_every(Rs) =:= 0) andalso
            (raftrouterst_reorder_every(Rs) =:= 0) andalso
            al_null(raftrouterst_held(Rs))) of
            true -> deliver_rpc(P, From, Rpc),
            raftrouterst_with_stat_fwd(Rs, al_wrap((raftrouterst_stat_fwd(Rs) + 1)));
            false -> Fwd = al_wrap((raftrouterst_stat_fwd(Rs) + 1)),
            Offset = raftrouterst_counter_offset(Rs),
            C = al_wrap((Offset + Fwd)),
            case al_truthy(acr_raft_wire:chaos_hit(raftrouterst_drop_every(Rs), C)) of
                true -> set_st(
                    Rs,
                    [raftrouterst_with_counter_offset(al_wrap((Offset + 1))), raftrouterst_with_stat_drop(al_wrap((raftrouterst_stat_drop(Rs) + 1)))]
                );
                false -> case al_truthy(acr_raft_wire:chaos_hit(raftrouterst_dup_every(Rs), C)) of
                    true -> router_deliver(Rs, From, To, Rpc),
                    router_deliver(Rs, From, To, Rpc),
                    release_held(
                        set_st(
                            Rs,
                            [raftrouterst_with_stat_fwd(Fwd), raftrouterst_with_stat_dup(al_wrap((raftrouterst_stat_dup(Rs) + 1)))]
                        )
                    );
                    false -> case (al_truthy(acr_raft_wire:chaos_hit(raftrouterst_reorder_every(Rs), C)) andalso
                        al_null(raftrouterst_held(Rs))) of
                        true -> set_st(
                            Rs,
                            [raftrouterst_with_counter_offset(al_wrap((Offset + 1))), raftrouterst_with_stat_reord(al_wrap((raftrouterst_stat_reord(Rs) + 1))), raftrouterst_with_held_from(From), raftrouterst_with_held_to(To), raftrouterst_with_held(Rpc)]
                        );
                        false -> router_deliver(Rs, From, To, Rpc),
                        release_held(raftrouterst_with_stat_fwd(Rs, Fwd))
                    end
                end
            end
        end
    end.

%% Replace each listed known node's partition label.
% local
% -spec label_group(list(integer()), integer(), #{integer() => integer()}, #{integer() => pid()}) -> #{integer() => integer()}.
label_group(Ids, Label, Groups, Nodes) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> Groups;
        false ->
            Id = al_car(Ids),
            label_group(
                al_cdr(Ids),
                Label,
                case maps:is_key(Id, Nodes) of
                    true -> al_put(Groups, Id, Label);
                    false -> Groups
                end,
                Nodes
            )
    end.

%% Stop every replica actor in an id list.
% local
% !caps: !actors
% -spec stop_nodes(list(integer()), #{integer() => pid()}) -> boolean().
stop_nodes(Ids, Nodes) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> true;
        false ->
            (maps:get(al_car(Ids), Nodes, nil) ! {nodestop}),
            stop_nodes(al_cdr(Ids), Nodes)
    end.

%% Forward a request to a node actor, or reply with the fallback result when it is absent.
% local
% !caps: !actors
% -spec router_to_node(raftrouterst(), integer(), raftnodemsg(), pid(), integer(), raftresult()) -> boolean().
router_to_node(Rs, Id, Msg, ReplyTo, Ref, Fallback) ->
    case maps:is_key(Id, raftrouterst_nodes(Rs)) of
        true -> (maps:get(Id, raftrouterst_nodes(Rs), nil) ! Msg);
        false -> (ReplyTo ! {raftreply, Ref, Fallback})
    end,
    true.

%% Spawn a new dynamic replica node id inside the router using immutable init-voters as its base config.
% local
% !caps: !actors
% -spec router_spawn_node(raftrouterst(), integer()) -> raftrouterst().
router_spawn_node(Rs, Id) ->
    case ((Id < 0) orelse maps:is_key(Id, raftrouterst_nodes(Rs))) of
        true -> Rs;
        false ->
            P = spawn_one_node(Id, raftrouterst_init_voters(Rs), self(), raftrouterst_store(Rs)),
            set_st(
                Rs,
                [raftrouterst_with_nodes(al_put(raftrouterst_nodes(Rs), Id, P)), raftrouterst_with_alive(al_put(raftrouterst_alive(Rs), Id, true))]
            )
    end.

%% Shut down the cluster's storage actor if one is attached.
% local
% !caps: !actors
% -spec shutdown_store(pid() | nil) -> boolean().
shutdown_store(Store) ->
    case (Store =:= nil orelse Store =:= []) of
        true -> true;
        false ->
            spawn(fun() -> proxy_shutdown(Store, self(), 1) end),
            receive
                {routerstoredone, _, Ok} -> Ok
            after 5000 ->
                nil
            end
    end.

%% Transport router loop: blocks without timers, forwarding peer RPCs and serving controls.
% local
% !caps: !actors
% -spec router_loop(raftrouterst()) -> atom().
router_loop(Rs) ->
    receive
        {routerrpc, From, To, Rpc} -> router_loop(router_forward(Rs, From, To, {transportrpc, Rpc}));
        [A | B] -> case (al_truthy(fixnump(A)) andalso al_truthy(fixnump(B))) of
            true ->
                router_loop(
                    router_forward(
                        Rs,
                        acr_raft_wire:packed_from(A),
                        acr_raft_wire:packed_to(A),
                        {transportpacked, al_cons(A, B)}
                    )
                );
            false -> router_loop(Rs)
        end;
        {routerrole, Id, Term, Role} -> router_loop(
            router_refresh_leader(
                raftrouterst_with_roles(
                    raftrouterst_with_terms(Rs, al_put(raftrouterst_terms(Rs), Id, Term)),
                    al_put(raftrouterst_roles(Rs), Id, Role)
                )
            )
        );
        {routervoters, Vs} -> router_loop(router_refresh_leader(raftrouterst_with_voters(Rs, Vs)));
        {routerattach, Nodes} -> router_loop(raftrouterst_with_nodes(Rs, Nodes));
        {routernewref, ReplyTo} -> (ReplyTo ! {raftrefreply, raftrouterst_next_ref(Rs)}),
        router_loop(raftrouterst_with_next_ref(Rs, al_wrap((raftrouterst_next_ref(Rs) + 1))));
        {routerclient, ReplyTo_1, Ref, Target, Req} -> Tgt = case (Target >= 0) of
            true -> Target;
            false -> raftrouterst_cached_leader(Rs)
        end,
        case al_truthy(router_alive_p(Rs, Tgt)) of
            true -> router_to_node(Rs, Tgt, {nodeclient, ReplyTo_1, Ref, Req}, ReplyTo_1, Ref, {resnotleader, -1});
            false ->
                (ReplyTo_1 ! {raftreply, Ref, {resnotleader, -1}}),
                true
        end,
        router_loop(Rs);
        {routerinspect, ReplyTo_2, Ref_1, Id_1} -> router_to_node(Rs, Id_1, {nodeinspect, ReplyTo_2, Ref_1}, ReplyTo_2, Ref_1, {resstate, nil}),
        router_loop(Rs);
        {routernodevoters, ReplyTo_3, Ref_2, Id_2} -> router_to_node(Rs, Id_2, {nodevoters, ReplyTo_3, Ref_2}, ReplyTo_3, Ref_2, {resvoters, nil}),
        router_loop(Rs);
        {routergetvoters, ReplyTo_4, Ref_3} -> (ReplyTo_4 ! {raftreply, Ref_3, {resvoters, raftrouterst_voters(Rs)}}),
        router_loop(Rs);
        {routerspawnnode, ReplyTo_5, Ref_4, Id_3} -> Rs1 = router_spawn_node(Rs, Id_3),
        (ReplyTo_5 ! {raftreply, Ref_4, {resbool, maps:is_key(Id_3, raftrouterst_nodes(Rs1))}}),
        router_loop(Rs1);
        {routerleader, ReplyTo_6, Ref_5} -> (ReplyTo_6 ! {raftreply, Ref_5, {resleader, raftrouterst_cached_leader(Rs)}}),
        router_loop(Rs);
        {routerpartition, ReplyTo_7, Ref_6, A_1, B_1} -> Nodes_1 = raftrouterst_nodes(Rs),
        G = label_group(
            B_1,
            1,
            label_group(A_1, 0, acr_raft_wire:fill_groups_ids(maps:keys(Nodes_1), 2, #{}), Nodes_1),
            Nodes_1
        ),
        (ReplyTo_7 ! {raftreply, Ref_6, {resbool, true}}),
        router_loop(router_refresh_leader(raftrouterst_with_groups(Rs, G)));
        {routerheal, ReplyTo_8, Ref_7} -> (ReplyTo_8 ! {raftreply, Ref_7, {resbool, true}}),
        router_loop(router_refresh_leader(raftrouterst_with_groups(Rs, #{})));
        {routeralive, ReplyTo_9, Ref_8, Id_4, Alive} -> case maps:is_key(Id_4, raftrouterst_nodes(Rs)) of
            true ->
                Rs1_1 = router_refresh_leader(raftrouterst_with_alive(Rs, al_put(raftrouterst_alive(Rs), Id_4, Alive))),
                (maps:get(Id_4, raftrouterst_nodes(Rs1_1), nil) ! case al_truthy(Alive) of
    true -> {noderestart, ReplyTo_9, Ref_8};
    false -> {nodecrash, ReplyTo_9, Ref_8}
end),
                router_loop(Rs1_1);
            false ->
                (ReplyTo_9 ! {raftreply, Ref_8, {resbool, nil}}),
                router_loop(Rs)
        end;
        {routersnapshot, ReplyTo_10, Ref_9} -> Lid = raftrouterst_cached_leader(Rs),
        router_to_node(Rs, Lid, {nodecompact, ReplyTo_10, Ref_9}, ReplyTo_10, Ref_9, {resbool, nil}),
        router_loop(Rs);
        {routerchaos, ReplyTo_11, Ref_10, DropEvery, DupEvery, ReorderEvery} -> Rs1_2 = set_st(
            Rs,
            [raftrouterst_with_drop_every(DropEvery), raftrouterst_with_dup_every(DupEvery), raftrouterst_with_reorder_every(ReorderEvery)]
        ),
        Rs2 = case (ReorderEvery > 0) of
            true -> Rs1_2;
            false -> release_held(Rs1_2)
        end,
        (ReplyTo_11 ! {raftreply, Ref_10, {resbool, true}}),
        router_loop(Rs2);
        {routerstats, ReplyTo_12, Ref_11} -> (ReplyTo_12 ! {raftreply, Ref_11, {resstats, raftrouterst_stat_fwd(Rs), raftrouterst_stat_drop(Rs), raftrouterst_stat_dup(Rs), raftrouterst_stat_reord(Rs)}}),
        router_loop(Rs);
        {routerstop, ReplyTo_13, Ref_12} -> stop_nodes(maps:keys(raftrouterst_nodes(Rs)), raftrouterst_nodes(Rs)),
        sleep_ms(25),
        shutdown_store(raftrouterst_store(Rs)),
        (ReplyTo_13 ! {raftreply, Ref_12, {resbool, true}}),
        stopped
    end.

%% Build the initial router state with every node alive in one component.
% local
% -spec initial_router_st(integer(), pid() | nil) -> raftrouterst().
initial_router_st(N, Store) ->
    Vs = acr_raft_store:voters_init(N),
    make_raftrouterst(
        N,
        #{},
        Vs,
        Vs,
        Store,
        #{},
        alive_all(0, N, #{}),
        #{},
        #{},
        -1,
        1,
        0,
        0,
        0,
        0,
        -1,
        -1,
        nil,
        0,
        0,
        0,
        0
    ).

%% Mark node ids [id, n) alive.
% local
% -spec alive_all(integer(), integer(), #{integer() => boolean()}) -> #{integer() => boolean()}.
alive_all(Id, N, Acc) ->
    case (Id >= N) of
        true -> Acc;
        false -> alive_all(al_wrap((Id + 1)), N, al_put(Acc, Id, true))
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

%% Use a process-local reference on ACR; stock retains the router allocation protocol.
% local
% !caps: !actors
% -spec new_ref(raftcluster()) -> integer().
new_ref(Cluster) ->
    R = acr_ref:acr_make_ref(),
    case (not (R =:= nil orelse R =:= [])) of
        true -> R;
        false ->
            Rt = raftcluster_router(Cluster),
            case (not al_truthy(a___acr_rt_pid_alive(Rt))) of
                true -> -1;
                false ->
                    (Rt ! {routernewref, self()}),
                    receive
                        {raftrefreply, Fallback} -> Fallback
                    after 2000 ->
                        -1
                    end
            end
    end.

%% Discard queued replies to older (timed-out) requests so they never answer a later call.
% local
% !caps: !actors
% -spec drain_stale(integer()) -> boolean().
drain_stale(Ref) ->
    receive
        {raftreply, R, _} when (R < Ref) -> drain_stale(Ref);
        ['raft-write-ok' | R_1] ->
            case (al_truthy(fixnump(R_1)) andalso (R_1 < Ref)) of
                true -> drain_stale(Ref);
                false -> error(invalid_message)
            end
    after 0 ->
        true
    end.

%% Wait at most rem-ms for the reply carrying ref, probing router liveness on short slices (zero leaked monitors).
% local
% !caps: !actors
% -spec await_reply(pid(), integer(), integer(), integer()) -> raftresult() | nil.
await_reply(Router, Ref, Slice, Rem) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = receive
        ['raft-write-ok' | R] ->
            case (al_truthy(fixnump(R)) andalso (R =:= Ref)) of
                true -> {resbool, true};
                false -> error(invalid_message)
            end;
        {raftreply, R_1, Res} when (R_1 =:= Ref) -> Res
    after W ->
        nil
    end,
    case (not (Got =:= nil orelse Got =:= [])) of
        true -> Got;
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> nil;
            false -> case al_truthy(a___acr_rt_pid_alive(Router)) of
                true -> await_reply(
                    Router,
                    Ref,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 500
                    end,
                    al_wrap((Rem - W))
                );
                false -> receive
                    ['raft-write-ok' | R_2] ->
                        case (al_truthy(fixnump(R_2)) andalso (R_2 =:= Ref)) of
                            true -> {resbool, true};
                            false -> error(invalid_message)
                        end;
                    {raftreply, R_3, Res_1} when (R_3 =:= Ref) -> Res_1
                after 0 ->
                    nil
                end
            end
        end
    end.

%% Send one correlated control request to the router and await its typed result; fast-fails if router is dead.
% local
% !caps: !actors
% -spec router_call(raftcluster(), integer(), raftroutermsg(), integer()) -> raftresult() | nil.
router_call(Cluster, Ref, Msg, TimeoutMs) ->
    Rt = raftcluster_router(Cluster),
    case ((Ref < 0) orelse (not al_truthy(a___acr_rt_pid_alive(Rt)))) of
        true -> nil;
        false ->
            drain_stale(Ref),
            (Rt ! Msg),
            await_reply(
                Rt,
                Ref,
                25,
                case (TimeoutMs > 0) of
                    true -> TimeoutMs;
                    false -> 0
                end
            )
    end.

%% Sleep for ms milliseconds without consuming any mailbox message.
% local
% !caps: !actors
% -spec sleep_ms(integer()) -> boolean().
sleep_ms(Ms) ->
    receive
    after Ms ->
        true
    end.

%% Route one client request (target -1 = discovered leader) with a strict per-attempt deadline; fast-fails if router died.
% local
% !caps: !actors
% -spec client_call(raftcluster(), integer(), raftclientreq(), integer()) -> raftresult() | nil.
client_call(Cluster, Target, Req, Budget) ->
    Rt = raftcluster_router(Cluster),
    case (not al_truthy(a___acr_rt_pid_alive(Rt))) of
        true -> nil;
        false ->
            Ref = new_ref(Cluster),
            case (Ref < 0) of
                true -> nil;
                false ->
                    drain_stale(Ref),
                    (Rt ! {routerclient, self(), Ref, Target, Req}),
                    Res = await_reply(
                        Rt,
                        Ref,
                        25,
                        case (Budget > 0) of
                            true -> Budget;
                            false -> 0
                        end
                    ),
                    case (Res =:= nil orelse Res =:= []) of
                        true -> nil;
                        false -> case ((Budget > 20) andalso
                            al_truthy(case Res of
                                {resnotleader, _} -> (Target < 0);
                                {resnotready} -> true;
                                _ -> nil
                            end)) of
                            true -> sleep_ms(15),
                            client_call(Cluster, Target, Req, al_wrap((Budget - 20)));
                            false -> Res
                        end
                    end
            end
    end.

%% Extract a boolean outcome; any other result or a timeout is nil (not acknowledged).
% local
% -spec result_bool(raftresult() | nil) -> boolean().
result_bool(Res) ->
    case (Res =:= nil orelse Res =:= []) of
        true -> nil;
        false ->
            case Res of
                {resbool, Ok} -> Ok;
                _ -> nil
            end
    end.

%% Extract a read value; redirects, timeouts and other results are nil.
% local
% -spec result_val(raftresult() | nil) -> string() | nil.
result_val(Res) ->
    case (Res =:= nil orelse Res =:= []) of
        true -> nil;
        false ->
            case Res of
                {resval, V} -> V;
                _ -> nil
            end
    end.

%% Start n autonomous replicas plus the router (in-memory) and wait (up to 3 s) for an elected leader.
% !caps: !actors
% -spec raft_cluster_start(integer()) -> raftcluster().
raft_cluster_start(N) ->
    case (N =< 0) of
        true -> error("raft-cluster-start: n must be positive");
        false ->
            Vs = acr_raft_store:voters_init(N),
            Router = spawn(fun() -> router_loop(initial_router_st(N, nil)) end),
            Nodes = spawn_nodes(0, N, Vs, Router, nil, #{}),
            Cluster = make_raftcluster(N, Router),
            (Router ! {routerattach, Nodes}),
            raft_await_leader(Cluster, 3000),
            Cluster
    end.

%% Start n autonomous replicas backed by durable CRC32C WAL & disk snapshots in data-dir.
%% Recovers term, vote, snapshot, log, and membership when restarted from an existing data-dir.
% !caps: (!fs !actors !try)
% -spec raft_start_persistent(integer(), string()) -> raftcluster().
raft_start_persistent(N, DataDir) ->
    case (N =< 0) of
        true -> error("raft-start-persistent: n must be positive");
        false ->
            Vs = acr_raft_store:voters_init(N),
            Store = acr_raft_store:raft_store_actor_start(DataDir),
            Router = spawn(fun() -> router_loop(initial_router_st(N, Store)) end),
            Nodes = spawn_nodes(0, N, Vs, Router, Store, #{}),
            Cluster = make_raftcluster(N, Router),
            (Router ! {routerattach, Nodes}),
            raft_await_leader(Cluster, 3000),
            Cluster
    end.

%% Add voter node-id via Raft §6 single-server dynamic membership change (spawning node-id if needed).
% !caps: !actors
% -spec raft_add_voter(raftcluster(), integer(), integer()) -> boolean().
raft_add_voter(Cluster, NodeId, TimeoutMs) ->
    case (not al_truthy(result_bool(rcall(Cluster, routerspawnnode, [NodeId])))) of
        true -> nil;
        false -> result_bool(client_call(Cluster, -1, {clientwrite, al_vec(['cfg-add', al_str(NodeId), "", ""])}, TimeoutMs))
    end.

%% Submit an AddVoter config change directly to target-id (rejects overlapping uncommitted config changes).
% !caps: !actors
% -spec raft_add_voter_on(raftcluster(), integer(), integer(), integer()) -> boolean().
raft_add_voter_on(Cluster, TargetId, NodeId, TimeoutMs) ->
    case (not al_truthy(result_bool(rcall(Cluster, routerspawnnode, [NodeId])))) of
        true -> nil;
        false ->
            result_bool(
                client_call(
                    Cluster,
                    TargetId,
                    {clientwrite, al_vec(['cfg-add', al_str(NodeId), "", ""])},
                    TimeoutMs
                )
            )
    end.

%% Remove voter node-id via Raft §6 single-server dynamic membership change (leader steps down on self-removal).
% !caps: !actors
% -spec raft_remove_voter(raftcluster(), integer(), integer()) -> boolean().
raft_remove_voter(Cluster, NodeId, TimeoutMs) ->
    result_bool(client_call(Cluster, -1, {clientwrite, al_vec(['cfg-rem', al_str(NodeId), "", ""])}, TimeoutMs)).

%% Submit a RemoveVoter config change directly to target-id.
% !caps: !actors
% -spec raft_remove_voter_on(raftcluster(), integer(), integer(), integer()) -> boolean().
raft_remove_voter_on(Cluster, TargetId, NodeId, TimeoutMs) ->
    result_bool(
        client_call(
            Cluster,
            TargetId,
            {clientwrite, al_vec(['cfg-rem', al_str(NodeId), "", ""])},
            TimeoutMs
        )
    ).

%% Return the cluster's current active voter ID list.
% !caps: !actors
% -spec raft_voters(raftcluster()) -> list(integer()).
raft_voters(Cluster) ->
    rcall_as(Cluster, routergetvoters, nil, nil, {resvoters, vs}, vs).

%% Return one replica's current active voter ID list.
% !caps: !actors
% -spec raft_node_voters(raftcluster(), integer()) -> list(integer()).
raft_node_voters(Cluster, NodeId) ->
    rcall_as(Cluster, routernodevoters, NodeId(), nil, {resvoters, vs}, vs).

%% Linearizable put via the discovered leader; nil means not acknowledged within timeout-ms.
% !caps: !actors
% -spec raft_kv_put(raftcluster(), string(), string(), integer()) -> boolean().
raft_kv_put(Cluster, Key, Val, TimeoutMs) ->
    result_bool(client_call(Cluster, -1, {clientwrite, al_vec([put, Key, Val, ""])}, TimeoutMs)).

%% Put submitted directly to one replica (fails on followers, stale or minority leaders).
% !caps: !actors
% -spec raft_kv_put_on(raftcluster(), integer(), string(), string(), integer()) -> boolean().
raft_kv_put_on(Cluster, NodeId, Key, Val, TimeoutMs) ->
    result_bool(client_call(Cluster, NodeId, {clientwrite, al_vec([put, Key, Val, ""])}, TimeoutMs)).

%% Linearizable ReadIndex get via the discovered leader (nil when absent or unavailable).
% !caps: !actors
% -spec raft_kv_get(raftcluster(), string(), integer()) -> string() | nil.
raft_kv_get(Cluster, Key, TimeoutMs) ->
    result_val(client_call(Cluster, -1, {clientread, Key}, TimeoutMs)).

%% ReadIndex get on one replica (nil on followers, partitioned or not-yet-ready leaders).
% !caps: !actors
% -spec raft_kv_get_on(raftcluster(), integer(), string(), integer()) -> string() | nil.
raft_kv_get_on(Cluster, NodeId, Key, TimeoutMs) ->
    result_val(client_call(Cluster, NodeId, {clientread, Key}, TimeoutMs)).

%% Replicated delete via the discovered leader.
% !caps: !actors
% -spec raft_kv_del(raftcluster(), string(), integer()) -> boolean().
raft_kv_del(Cluster, Key, TimeoutMs) ->
    result_bool(client_call(Cluster, -1, {clientwrite, al_vec([del, Key, "", ""])}, TimeoutMs)).

%% Replicated delete submitted directly to one replica.
% !caps: !actors
% -spec raft_kv_del_on(raftcluster(), integer(), string(), integer()) -> boolean().
raft_kv_del_on(Cluster, NodeId, Key, TimeoutMs) ->
    result_bool(client_call(Cluster, NodeId, {clientwrite, al_vec([del, Key, "", ""])}, TimeoutMs)).

%% Atomic compare-and-set through the replicated log (t only when committed and matched).
% !caps: !actors
% -spec raft_kv_cas(raftcluster(), string(), string(), string(), integer()) -> boolean().
raft_kv_cas(Cluster, Key, Expected, NewVal, TimeoutMs) ->
    result_bool(client_call(Cluster, -1, {clientwrite, al_vec([cas, Key, Expected, NewVal])}, TimeoutMs)).

%% Atomic compare-and-set submitted directly to one replica.
% !caps: !actors
% -spec raft_kv_cas_on(raftcluster(), integer(), string(), string(), string(), integer()) -> boolean().
raft_kv_cas_on(Cluster, NodeId, Key, Expected, NewVal, TimeoutMs) ->
    result_bool(client_call(Cluster, NodeId, {clientwrite, al_vec([cas, Key, Expected, NewVal])}, TimeoutMs)).

%% Split the transport into group-a, group-b, and a third group of all unlisted nodes.
% !caps: !actors
% -spec raft_partition(raftcluster(), list(integer()), list(integer())) -> boolean().
raft_partition(Cluster, GroupA, GroupB) ->
    result_bool(rcall(Cluster, routerpartition, [GroupA, GroupB])).

%% Restore full transport connectivity.
% !caps: !actors
% -spec raft_heal(raftcluster()) -> boolean().
raft_heal(Cluster) ->
    result_bool(rcall(Cluster, routerheal, [])).

%% Crash one replica: it stops participating but keeps persistent state for restart.
% !caps: !actors
% -spec raft_kill_node(raftcluster(), integer()) -> boolean().
raft_kill_node(Cluster, Id) ->
    result_bool(rcall(Cluster, routeralive, [Id, nil])).

%% Restart one replica; it catches up from AppendEntries or an InstallSnapshot.
% !caps: !actors
% -spec raft_restart_node(raftcluster(), integer()) -> boolean().
raft_restart_node(Cluster, Id) ->
    result_bool(rcall(Cluster, routeralive, [Id, true])).

%% Enable deterministic transport chaos: drop, duplicate, or reorder every k-th peer RPC (0 = off).
% !caps: !actors
% -spec raft_set_chaos(raftcluster(), integer(), integer(), integer()) -> boolean().
raft_set_chaos(Cluster, DropEvery, DupEvery, ReorderEvery) ->
    result_bool(rcall(Cluster, routerchaos, [DropEvery, DupEvery, ReorderEvery])).

%% Return #(forwarded dropped duplicated reordered) peer RPC counters, or nil on timeout.
% !caps: !actors
% -spec raft_chaos_stats(raftcluster()) -> {integer(), integer(), integer(), integer()} | nil.
raft_chaos_stats(Cluster) ->
    rcall_as(Cluster, routerstats, nil, nil, {resstats, f, d, u, r}, al_vec([f, d, u, r])).

%% Return the discovered majority-backed leader id, or -1 while none is known.
% !caps: !actors
% -spec raft_leader(raftcluster()) -> integer().
raft_leader(Cluster) ->
    rcall_as(Cluster, routerleader, nil, -1, {resleader, id}, id).

%% Poll for a majority-backed leader for up to timeout-ms, returning -1 immediately if the router stopped.
% !caps: !actors
% -spec raft_await_leader(raftcluster(), integer()) -> integer().
raft_await_leader(Cluster, TimeoutMs) ->
    case (not al_truthy(a___acr_rt_pid_alive(raftcluster_router(Cluster)))) of
        true -> -1;
        false ->
            Lid = raft_leader(Cluster),
            case ((Lid >= 0) orelse
                (TimeoutMs =< 0) orelse
                (not al_truthy(a___acr_rt_pid_alive(raftcluster_router(Cluster))))) of
                true -> Lid;
                false ->
                    sleep_ms(10),
                    raft_await_leader(Cluster, al_wrap((TimeoutMs - 10)))
            end
    end.

%% Return a snapshot of one replica's Raft state (alive is nil while crashed), or nil.
% !caps: !actors
% -spec raft_node_state(raftcluster(), integer()) -> raftnodestate() | nil.
raft_node_state(Cluster, Id) ->
    rcall_as(Cluster, routerinspect, Id(), nil, {resstate, st}, st).

%% Compact the discovered leader at lastApplied; lagging peers then receive InstallSnapshot.
% !caps: !actors
% -spec raft_snapshot(raftcluster()) -> boolean().
raft_snapshot(Cluster) ->
    result_bool(rcall(Cluster, routersnapshot, [])).

%% Stop the router and every replica actor, consuming router's DOWN notice so follow-up calls see it dead at once.
% !caps: !actors
% -spec raft_cluster_stop(raftcluster()) -> boolean().
raft_cluster_stop(Cluster) ->
    Rt = raftcluster_router(Cluster),
    case (not al_truthy(a___acr_rt_pid_alive(Rt))) of
        true -> nil;
        false ->
            Ref = new_ref(Cluster),
            case (Ref < 0) of
                true -> nil;
                false ->
                    drain_stale(Ref),
                    erlang:monitor(process, Rt),
                    (Rt ! {routerstop, self(), Ref}),
                    receive
                        {raftreply, R, Res} when (R =:= Ref) -> receive
                            [down, P, _] when (P =:= Rt) -> true
                        after 2000 ->
                            nil
                        end,
                        result_bool(Res);
                        [down, P_1, _] when (P_1 =:= Rt) -> nil
                    after 2000 ->
                        nil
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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

