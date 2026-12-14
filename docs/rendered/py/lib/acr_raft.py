# [Alien pure view (python) | 157 fns, 15 structs | 90 effectful]
# effects: spawn=11
from __future__ import annotations
from dataclasses import dataclass
from typing import Literal
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_raft

# export: raftcommand, raftlogentry, raftnodestate, raftcluster, raftrole, make-raftlogentry, make-raftnodestate, raftlogentry-term, raftlogentry-index, raftlogentry-cmd, raftnodestate-id, raftnodestate-term, raftnodestate-role, raftnodestate-voted-for, raftnodestate-log, raftnodestate-last-index, raftnodestate-last-term, raftnodestate-commit-index, raftnodestate-last-applied, raftnodestate-snapshot-index, raftnodestate-snapshot-term, raftnodestate-snapshot-kv, raftnodestate-kv, raftnodestate-next-index, raftnodestate-match-index, raftnodestate-alive, raft-role-of, raft-majority, raft-log-up-to-date, raft-term-at, raft-log-length, raft-log-entries, raft-make-node, raft-request-vote, raft-handle-vote-reply, raft-become-leader, raft-client-append, raft-append-entries, raft-handle-append-reply, raft-advance-commit, raft-install-snapshot, raft-handle-snapshot-reply, raft-compact-log, raft-apply-committed, raft-read-ready, raft-cluster-start, raft-start-persistent, raft-kv-put, raft-kv-get, raft-kv-del, raft-kv-cas, raft-kv-put-on, raft-kv-get-on, raft-kv-del-on, raft-kv-cas-on, raft-add-voter, raft-add-voter-on, raft-remove-voter, raft-remove-voter-on, raft-voters, raft-node-voters, raft-partition, raft-heal, raft-kill-node, raft-restart-node, raft-set-chaos, raft-chaos-stats, raft-leader, raft-await-leader, raft-node-state, raft-snapshot, raft-cluster-stop

import acr_ref as ref

import acr_raft_store as rs

import acr_raft_wire as rw

import result

# Raft server role (section 5.1); a closed union so role dispatch is exhaustive and typo-proof.
type AcrRaft__RaftRole = Literal["follower", "candidate", "leader"]

# Fixed-shape command tuple storing tag, key, expected/current value, and replacement value.
type AcrRaft__RaftCommand = tuple[str, str, str, str]

# A Raft log record carrying its originating term, absolute index, and state-machine command.
@dataclass(frozen=True)
class AcrRaft__RaftLogEntry:
    term: int
    index: int
    cmd: AcrRaft__RaftCommand

# Complete persistent and volatile state for one Raft replica. The log is an absolute-index
# map holding entries in (snapshot-index, last-index], with the tail term cached for O(1) access.
@dataclass(frozen=True)
class AcrRaft__RaftNodeState:
    id: int
    term: int
    role: AcrRaft__RaftRole
    voted_for: int | None
    log: dict[int, AcrRaft__RaftLogEntry]
    last_index: int
    last_term: int
    commit_index: int
    last_applied: int
    snapshot_index: int
    snapshot_term: int
    snapshot_kv: dict[str, str]
    kv: dict[str, str]
    next_index: dict[int, int]
    match_index: dict[int, int]
    alive: bool

# Typed result payload for one correlated request (ResNotReady: a leader whose current-term no-op is uncommitted).
@dataclass(frozen=True)
class AcrRaft__ResBool:
    ok: bool

@dataclass(frozen=True)
class AcrRaft__ResVal:
    val: str | None

@dataclass(frozen=True)
class AcrRaft__ResNotLeader:
    hint: int

@dataclass(frozen=True)
class AcrRaft__ResNotReady:
    pass

@dataclass(frozen=True)
class AcrRaft__ResLeader:
    leader_id: int

@dataclass(frozen=True)
class AcrRaft__ResState:
    st: AcrRaft__RaftNodeState | None

@dataclass(frozen=True)
class AcrRaft__ResVoters:
    voters: list[int]

@dataclass(frozen=True)
class AcrRaft__ResStats:
    forwarded: int
    dropped: int
    duplicated: int
    reordered: int

AcrRaft__RaftResult = AcrRaft__ResBool | AcrRaft__ResVal | AcrRaft__ResNotLeader | AcrRaft__ResNotReady | AcrRaft__ResLeader | AcrRaft__ResState | AcrRaft__ResVoters | AcrRaft__ResStats

# Reply messages delivered to client actors; every RaftReply carries its request reference.
@dataclass(frozen=True)
class AcrRaft__RaftRefReply:
    ref: int

@dataclass(frozen=True)
class AcrRaft__RaftReply:
    ref: int
    res: AcrRaft__RaftResult

AcrRaft__RaftReplyControl = AcrRaft__RaftRefReply | AcrRaft__RaftReply

type AcrRaft__RaftReplyMsg = AcrRaft__RaftReplyControl | tuple[Literal["raft-write-ok"], int]

# Raft peer-to-peer RPCs and replies; rounds let a leader confirm ReadIndex heartbeat quorums.
@dataclass(frozen=True)
class AcrRaft__RpcVoteReq:
    term: int
    last_index: int
    last_term: int

@dataclass(frozen=True)
class AcrRaft__RpcVoteResp:
    term: int
    granted: bool

@dataclass(frozen=True)
class AcrRaft__RpcAppendReq:
    term: int
    prev_index: int
    prev_term: int
    entries: list[AcrRaft__RaftLogEntry]
    leader_commit: int
    round: int

@dataclass(frozen=True)
class AcrRaft__RpcAppendResp:
    term: int
    success: bool
    match_idx: int
    round: int

@dataclass(frozen=True)
class AcrRaft__RpcSnapReq:
    term: int
    last_index: int
    last_term: int
    kv: dict[str, str]
    voters: list[int]
    round: int

@dataclass(frozen=True)
class AcrRaft__RpcSnapResp:
    term: int
    success: bool
    last_index: int
    round: int

AcrRaft__RaftRpc = AcrRaft__RpcVoteReq | AcrRaft__RpcVoteResp | AcrRaft__RpcAppendReq | AcrRaft__RpcAppendResp | AcrRaft__RpcSnapReq | AcrRaft__RpcSnapResp

# Client commands accepted by a leader replica.
@dataclass(frozen=True)
class AcrRaft__ClientWrite:
    cmd: AcrRaft__RaftCommand

@dataclass(frozen=True)
class AcrRaft__ClientRead:
    key: str

AcrRaft__RaftClientReq = AcrRaft__ClientWrite | AcrRaft__ClientRead

# Messages accepted by each autonomous replica actor.
@dataclass(frozen=True)
class AcrRaft__NodeRpc:
    from_: int
    rpc: AcrRaft__RaftRpc

@dataclass(frozen=True)
class AcrRaft__NodeClient:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int
    req: AcrRaft__RaftClientReq

@dataclass(frozen=True)
class AcrRaft__NodeInspect:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int

@dataclass(frozen=True)
class AcrRaft__NodeVoters:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int

@dataclass(frozen=True)
class AcrRaft__NodeCompact:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int

@dataclass(frozen=True)
class AcrRaft__NodeStoreDone:
    tok: int
    rep: rs.Raftstorereply

@dataclass(frozen=True)
class AcrRaft__NodeTick:
    pass

@dataclass(frozen=True)
class AcrRaft__NodeCrash:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int

@dataclass(frozen=True)
class AcrRaft__NodeRestart:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int

@dataclass(frozen=True)
class AcrRaft__NodeStop:
    pass

AcrRaft__RaftNodeControl = AcrRaft__NodeRpc | AcrRaft__NodeClient | AcrRaft__NodeInspect | AcrRaft__NodeVoters | AcrRaft__NodeCompact | AcrRaft__NodeStoreDone | AcrRaft__NodeTick | AcrRaft__NodeCrash | AcrRaft__NodeRestart | AcrRaft__NodeStop

# Both mailbox hops can carry an inline AppendEntries reply unchanged.
type AcrRaft__RaftNodeMsg = AcrRaft__RaftNodeControl | rw.Packedappend

# The router holds either format during reordering; this wrapper never goes on the wire.
@dataclass(frozen=True)
class AcrRaft__TransportRpc:
    rpc: AcrRaft__RaftRpc

@dataclass(frozen=True)
class AcrRaft__TransportPacked:
    packed: rw.Packedappend

AcrRaft__RaftTransport = AcrRaft__TransportRpc | AcrRaft__TransportPacked

# Messages accepted by a replica's private heartbeat ticker actor.
@dataclass(frozen=True)
class AcrRaft__TickStop:
    pass

AcrRaft__RaftTickMsg = AcrRaft__TickStop

# Messages accepted by the transport router (peer RPC forwarding, discovery, and test controls).
@dataclass(frozen=True)
class AcrRaft__RouterAttach:
    nodes: dict[int, Pid[AcrRaft__RaftNodeMsg]]

@dataclass(frozen=True)
class AcrRaft__RouterRpc:
    from_: int
    to: int
    rpc: AcrRaft__RaftRpc

@dataclass(frozen=True)
class AcrRaft__RouterRole:
    id: int
    term: int
    role: AcrRaft__RaftRole

@dataclass(frozen=True)
class AcrRaft__RouterVoters:
    voters: list[int]

@dataclass(frozen=True)
class AcrRaft__RouterNewRef:
    reply_to: Pid[AcrRaft__RaftReplyMsg]

@dataclass(frozen=True)
class AcrRaft__RouterClient:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int
    target: int
    req: AcrRaft__RaftClientReq

@dataclass(frozen=True)
class AcrRaft__RouterInspect:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int
    id: int

@dataclass(frozen=True)
class AcrRaft__RouterNodeVoters:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int
    id: int

@dataclass(frozen=True)
class AcrRaft__RouterGetVoters:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int

@dataclass(frozen=True)
class AcrRaft__RouterSpawnNode:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int
    id: int

@dataclass(frozen=True)
class AcrRaft__RouterLeader:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int

@dataclass(frozen=True)
class AcrRaft__RouterPartition:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int
    group_a: list[int]
    group_b: list[int]

@dataclass(frozen=True)
class AcrRaft__RouterHeal:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int

@dataclass(frozen=True)
class AcrRaft__RouterAlive:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int
    id: int
    alive: bool

@dataclass(frozen=True)
class AcrRaft__RouterSnapshot:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int

@dataclass(frozen=True)
class AcrRaft__RouterChaos:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int
    drop_every: int
    dup_every: int
    reorder_every: int

@dataclass(frozen=True)
class AcrRaft__RouterStats:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int

@dataclass(frozen=True)
class AcrRaft__RouterStoreDone:
    tok: int
    ok: bool

@dataclass(frozen=True)
class AcrRaft__RouterStop:
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int

AcrRaft__RaftRouterControl = AcrRaft__RouterAttach | AcrRaft__RouterRpc | AcrRaft__RouterRole | AcrRaft__RouterVoters | AcrRaft__RouterNewRef | AcrRaft__RouterClient | AcrRaft__RouterInspect | AcrRaft__RouterNodeVoters | AcrRaft__RouterGetVoters | AcrRaft__RouterSpawnNode | AcrRaft__RouterLeader | AcrRaft__RouterPartition | AcrRaft__RouterHeal | AcrRaft__RouterAlive | AcrRaft__RouterSnapshot | AcrRaft__RouterChaos | AcrRaft__RouterStats | AcrRaft__RouterStoreDone | AcrRaft__RouterStop

# Packed replies carry the two routing ids alongside the reply itself.
type AcrRaft__RaftRouterMsg = AcrRaft__RaftRouterControl | rw.Packedappend

# Opaque handle to a running Raft transport router and its replica actors.
@dataclass(frozen=True)
class AcrRaft__RaftCluster:
    size: int
    router: Pid[AcrRaft__RaftRouterMsg]

# A leader-side client write waiting for its log index to commit in the recorded term.
@dataclass(frozen=True)
class AcrRaft__RaftPendWrite:
    term: int
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int

# A leader-side ReadIndex read waiting for a heartbeat quorum acknowledging round or later.
@dataclass(frozen=True)
class AcrRaft__RaftPendRead:
    round: int
    reply_to: Pid[AcrRaft__RaftReplyMsg]
    ref: int
    key: str

# Actor-private runtime of one replica: Raft state, dynamic voters, storage handle, and pending calls.
@dataclass(frozen=True)
class AcrRaft__RaftNodeRt:
    st: AcrRaft__RaftNodeState
    n: int
    router: Pid[AcrRaft__RaftRouterMsg]
    votes: dict[int, bool]
    leader_hint: int
    round: int
    acked: dict[int, int]
    pend_w: dict[int, AcrRaft__RaftPendWrite]
    pend_r: list[AcrRaft__RaftPendRead]
    down: bool
    idle: int
    leader_idle: int
    ticker: Pid[AcrRaft__RaftTickMsg] | None
    voters: list[int]
    snap_voters: list[int]
    config_index: int
    store: Pid[rs.Raftstoremsg] | None
    store_seq: int

# Transport router state: replica pids, dynamic voters, immutable init-voters, liveness, discovery, storage, chaos.
@dataclass(frozen=True)
class AcrRaft__RaftRouterSt:
    n: int
    nodes: dict[int, Pid[AcrRaft__RaftNodeMsg]]
    voters: list[int]
    init_voters: list[int]
    store: Pid[rs.Raftstoremsg] | None
    groups: dict[int, int]
    alive: dict[int, bool]
    terms: dict[int, int]
    roles: dict[int, AcrRaft__RaftRole]
    cached_leader: int
    next_ref: int
    drop_every: int
    dup_every: int
    reorder_every: int
    counter_offset: int
    held_from: int
    held_to: int
    held: AcrRaft__RaftTransport | None
    stat_fwd: int
    stat_drop: int
    stat_dup: int
    stat_reord: int

# Thread a struct through a sequence of (setter-fn value) updates in left-to-right order.
# macro
def acr_raft__set_st(st, *updates):
    go = (lambda self, acc, us: (acc if (us is None) else self(self, [head(head(us)), acc, head(tail(head(us)))], tail(us))))
    return go(go, st, updates)

# Emit a correlated router control RPC allocating ref via new-ref and awaiting reply up to 2000 ms.
# macro
def acr_raft__rcall(cluster, msg_ctor, *args):
    return [
        sym("let"),
        [[sym("__ref"), [sym("new-ref"), cluster]]],
        [
            sym("router-call"),
            cluster,
            sym("__ref"),
            cons(msg_ctor, cons([sym("self")], cons(sym("__ref"), args))),
            2000
        ]
    ]

# Emit a correlated router RPC and extract one RaftResult variant, returning default on nil or mismatch.
# macro
def acr_raft__rcall_as(cluster, msg_ctor, args, default, pat, expr):
    return [
        sym("let"),
        [[sym("__res"), cons(sym("rcall"), cons(cluster, cons(msg_ctor, args)))]],
        [
            sym("if"),
            [sym("null"), sym("__res")],
            default,
            [sym("match"), sym("__res"), [pat, expr], [sym("_"), default]]
        ]
    ]

# Deterministic staggered election timeout in ticks (6..6+2(n-1) in-memory, 10..10+4(n-1) persistent), rotated by term.
# so replicas rarely split votes.
# local
def acr_raft__election_ticks(st: AcrRaft__RaftNodeState, n: int, has_store: bool) -> int:
    slots = (n if (n > 0) else 1)
    r0 = ((acr_raft__raftnodestate_id(st) & 1152921504606846975) % slots)
    r1 = ((acr_raft__raftnodestate_term(st) & 1152921504606846975) % slots)
    return al_wrap((rw.min_election_ticks_for(has_store) + al_wrap((rw.election_stagger_for(has_store) * (al_wrap((r0 + al_wrap((3 * r1)))) % slots)))))

# Return true when votes form a strict majority of total replicas without 61-bit multiply overflow.
def acr_raft__raft_majority(votes: int, total: int) -> bool:
    return (al_bool((total > 0)) and al_bool((votes > al_wrap((total // 2)))))

# Compare candidate and voter log tails using Raft's term-first ordering.
def acr_raft__raft_log_up_to_date(candidate_term: int, candidate_index: int, voter_term: int, voter_index: int) -> bool:
    return (
        al_bool((candidate_term > voter_term)) or
        (al_bool(al_num_eq(candidate_term, voter_term)) and al_bool((candidate_index >= voter_index)))
    )

# Return the term at an absolute index honoring the snapshot boundary, or -1 when absent.
def acr_raft__raft_term_at(st: AcrRaft__RaftNodeState, index: int) -> int:
    snap = acr_raft__raftnodestate_snapshot_index(st)
    if (index < snap):
        return -1
    elif al_num_eq(index, snap):
        return acr_raft__raftnodestate_snapshot_term(st)
    elif (index > acr_raft__raftnodestate_last_index(st)):
        return -1
    elif al_num_eq(index, acr_raft__raftnodestate_last_index(st)):
        return acr_raft__raftnodestate_last_term(st)
    else:
        entry = al_map_get_or(acr_raft__raftnodestate_log(st), index, None)
        if (entry is None):
            return -1
        else:
            return acr_raft__raftlogentry_term(entry)

# Count entries retained after the snapshot boundary.
def acr_raft__raft_log_length(st: AcrRaft__RaftNodeState) -> int:
    return al_wrap((acr_raft__raftnodestate_last_index(st) - acr_raft__raftnodestate_snapshot_index(st)))

# Collect retained entries with indices in [from, to] into a chronological list (wrap-safe).
# local
def acr_raft__log_range(m: dict[int, AcrRaft__RaftLogEntry], from_: int, to: int, acc: list[AcrRaft__RaftLogEntry]) -> list[AcrRaft__RaftLogEntry]:
    if (to < from_):
        return acc
    else:
        e = al_map_get_or(m, to, None)
        acc1 = (acc if (e is None) else cons(e, acc))
        if al_num_eq(to, from_):
            return acc1
        else:
            return acr_raft__log_range(m, from_, al_wrap((to - 1)), acc1)

# Return every retained entry of a replica as a chronological list (tests and inspection).
def acr_raft__raft_log_entries(st: AcrRaft__RaftNodeState) -> list[AcrRaft__RaftLogEntry]:
    snap = acr_raft__raftnodestate_snapshot_index(st)
    last = acr_raft__raftnodestate_last_index(st)
    if (last <= snap):
        return None
    else:
        return acr_raft__log_range(acr_raft__raftnodestate_log(st), al_wrap((snap + 1)), last, None)

# Copy retained entries in [from, to] into a fresh indexed map (wrap-safe at 2^60 - 1).
# local
def acr_raft__log_copy_range(src: dict[int, AcrRaft__RaftLogEntry], from_: int, to: int, acc: dict[int, AcrRaft__RaftLogEntry]) -> dict[int, AcrRaft__RaftLogEntry]:
    if (from_ > to):
        return acc
    else:
        acc1 = (map_put(acc, from_, src.get(from_)) if (from_ in src) else acc)
        if al_num_eq(from_, to):
            return acc1
        else:
            return acr_raft__log_copy_range(src, al_wrap((from_ + 1)), to, acc1)

# Remove every entry with index in [from, to] from the indexed log (wrap-safe at 2^60 - 1).
# local
def acr_raft__log_drop_range(m: dict[int, AcrRaft__RaftLogEntry], from_: int, to: int) -> dict[int, AcrRaft__RaftLogEntry]:
    if (from_ > to):
        return m
    else:
        m1 = (map_del(m, from_) if (from_ in m) else m)
        if al_num_eq(from_, to):
            return m1
        else:
            return acr_raft__log_drop_range(m1, al_wrap((from_ + 1)), to)

# Change the indexed log and its cached tail together, allocating just one state record.
# local
def acr_raft__st_with_log_tail(st: AcrRaft__RaftNodeState, log: dict[int, AcrRaft__RaftLogEntry], idx: int, term: int) -> AcrRaft__RaftNodeState:
    return acr_raft__make_raftnodestate(
        acr_raft__raftnodestate_id(st),
        acr_raft__raftnodestate_term(st),
        acr_raft__raftnodestate_role(st),
        acr_raft__raftnodestate_voted_for(st),
        log,
        idx,
        term,
        acr_raft__raftnodestate_commit_index(st),
        acr_raft__raftnodestate_last_applied(st),
        acr_raft__raftnodestate_snapshot_index(st),
        acr_raft__raftnodestate_snapshot_term(st),
        acr_raft__raftnodestate_snapshot_kv(st),
        acr_raft__raftnodestate_kv(st),
        acr_raft__raftnodestate_next_index(st),
        acr_raft__raftnodestate_match_index(st),
        acr_raft__raftnodestate_alive(st)
    )

# Append one entry at last-index + 1 in O(log n), updating the cached tail index and term.
# local
def acr_raft__st_append(st: AcrRaft__RaftNodeState, e: AcrRaft__RaftLogEntry) -> AcrRaft__RaftNodeState:
    idx = acr_raft__raftlogentry_index(e)
    return acr_raft__st_with_log_tail(st, map_put(acr_raft__raftnodestate_log(st), idx, e), idx, acr_raft__raftlogentry_term(e))

# Drop every entry after keep-index (conflict truncation), recomputing the cached tail.
# local
def acr_raft__st_truncate_after(st: AcrRaft__RaftNodeState, keep_index: int) -> AcrRaft__RaftNodeState:
    return acr_raft__st_with_log_tail(st, acr_raft__log_drop_range(acr_raft__raftnodestate_log(st), al_wrap((keep_index + 1)), acr_raft__raftnodestate_last_index(st)), keep_index, acr_raft__raft_term_at(st, keep_index))

# Insert chronological entries into an indexed log map.
# local
def acr_raft__log_index_list(entries: list[AcrRaft__RaftLogEntry], acc: dict[int, AcrRaft__RaftLogEntry]) -> dict[int, AcrRaft__RaftLogEntry]:
    if (entries is None):
        return acc
    else:
        return acr_raft__log_index_list(tail(entries), map_put(acc, acr_raft__raftlogentry_index(head(entries)), head(entries)))

# Return the last entry of a chronological list, or nil when empty.
# local
def acr_raft__list_last_entry(entries: list[AcrRaft__RaftLogEntry]) -> AcrRaft__RaftLogEntry | None:
    if (entries is None):
        return None
    elif (tail(entries) is None):
        return head(entries)
    else:
        return acr_raft__list_last_entry(tail(entries))

# Narrow a caller-supplied role symbol for the typed API, aborting on unknown roles.
def acr_raft__raft_role_of(role: str) -> AcrRaft__RaftRole:
    __xar_case_k = role
    if al_equal(__xar_case_k, sym("follower")):
        return sym("follower")
    elif al_equal(__xar_case_k, sym("candidate")):
        return sym("candidate")
    elif al_equal(__xar_case_k, sym("leader")):
        return sym("leader")
    else:
        raise RuntimeError(("raft: unknown role: " + str(role)))

# Build a replica from a chronological entry list and validate the caller's role symbol.
def acr_raft__raft_make_node(id: int, term: int, role0: str, voted_for: int | None, entries: list[AcrRaft__RaftLogEntry], commit_index: int, snap_idx: int, snap_term: int) -> AcrRaft__RaftNodeState:
    role = acr_raft__raft_role_of(role0)
    last = acr_raft__list_last_entry(entries)
    last_index = (snap_idx if (last is None) else acr_raft__raftlogentry_index(last))
    last_term = (snap_term if (last is None) else acr_raft__raftlogentry_term(last))
    return acr_raft__make_raftnodestate(
        id,
        term,
        role,
        voted_for,
        acr_raft__log_index_list(entries, {}),
        last_index,
        last_term,
        commit_index,
        snap_idx,
        snap_idx,
        snap_term,
        {},
        {},
        {},
        {},
        True
    )

# Update term, step down to follower, and clear voted-for when rpc-term exceeds current term.
# local
def acr_raft__step_down_if_higher(st: AcrRaft__RaftNodeState, rpc_term: int) -> AcrRaft__RaftNodeState:
    if (rpc_term > acr_raft__raftnodestate_term(st)):
        return acr_raft__set_st(st, acr_raft__raftnodestate_with_term(rpc_term), acr_raft__raftnodestate_with_role(sym("follower")), acr_raft__raftnodestate_with_voted_for(None))
    else:
        return st

# Transition a replica to follower in its current term without clearing voted-for.
# local
def acr_raft__become_follower(st: AcrRaft__RaftNodeState) -> AcrRaft__RaftNodeState:
    if al_eq(acr_raft__raftnodestate_role(st), sym("follower")):
        return st
    else:
        return acr_raft__raftnodestate_with_role(st, sym("follower"))

# Apply one replicated key/value command atomically, returning updated map and CAS status.
# local
def acr_raft__apply_command_res(kv: dict[str, str], cmd: AcrRaft__RaftCommand) -> tuple[dict[str, str], bool]:
    tag = al_at(cmd, 0)
    key = al_at(cmd, 1)
    if al_eq(tag, sym("put")):
        return cons(map_put(kv, key, al_at(cmd, 2)), True)
    elif al_eq(tag, sym("del")):
        return cons((map_del(kv, key) if (key in kv) else kv), True)
    elif al_eq(tag, sym("cas")):
        if ((key in kv) and al_equal(kv.get(key), al_at(cmd, 2))):
            return cons(map_put(kv, key, al_at(cmd, 3)), True)
        else:
            return cons(kv, None)
    else:
        return cons(kv, True)

# Advance the application cursor and its KV image in one state allocation.
# local
def acr_raft__st_with_applied(st: AcrRaft__RaftNodeState, idx: int, kv: dict[str, str]) -> AcrRaft__RaftNodeState:
    return acr_raft__make_raftnodestate(
        acr_raft__raftnodestate_id(st),
        acr_raft__raftnodestate_term(st),
        acr_raft__raftnodestate_role(st),
        acr_raft__raftnodestate_voted_for(st),
        acr_raft__raftnodestate_log(st),
        acr_raft__raftnodestate_last_index(st),
        acr_raft__raftnodestate_last_term(st),
        acr_raft__raftnodestate_commit_index(st),
        idx,
        acr_raft__raftnodestate_snapshot_index(st),
        acr_raft__raftnodestate_snapshot_term(st),
        acr_raft__raftnodestate_snapshot_kv(st),
        kv,
        acr_raft__raftnodestate_next_index(st),
        acr_raft__raftnodestate_match_index(st),
        acr_raft__raftnodestate_alive(st)
    )

# Apply entries in (last-applied, commit-index] one at a time, collecting (index . result) pairs if needed.
# local
def acr_raft__apply_collect(st: AcrRaft__RaftNodeState, collect: bool, results: list[tuple[int, bool]]) -> tuple[AcrRaft__RaftNodeState, list[tuple[int, bool]]]:
    idx = al_wrap((acr_raft__raftnodestate_last_applied(st) + 1))
    e = (
        acr_raft__raftnodestate_log(st).get(idx)
        if (idx <= acr_raft__raftnodestate_commit_index(st))
        else None
    )
    if (e is None):
        return cons(st, results)
    else:
        res = acr_raft__apply_command_res(acr_raft__raftnodestate_kv(st), acr_raft__raftlogentry_cmd(e))
        return acr_raft__apply_collect(acr_raft__st_with_applied(st, idx, head(res)), collect, (cons(cons(idx, tail(res)), results) if al_truthy(collect) else results))

# Advance last-applied up to commit-index, applying newly committed entries to kv.
def acr_raft__raft_apply_committed(st: AcrRaft__RaftNodeState) -> AcrRaft__RaftNodeState:
    return head(acr_raft__apply_collect(st, None, None))

# Evaluate RequestVote without effects, enforcing term, single-vote, bounds, and log freshness rules.
def acr_raft__raft_request_vote(st: AcrRaft__RaftNodeState, candidate: int, term: int, last_term: int, last_index: int) -> tuple[AcrRaft__RaftNodeState, bool]:
    if ((term < acr_raft__raftnodestate_term(st)) or
        (term < 0) or
        (term >= 1152921504606846974) or
        (candidate < 0) or
        (last_term < 0) or
        (last_term > term) or
        (last_index < 0) or
        (last_index >= 1152921504606846974)):
        return cons(st, None)
    else:
        st1 = acr_raft__step_down_if_higher(st, term)
        vf = acr_raft__raftnodestate_voted_for(st1)
        vote_ok = (al_bool((vf is None)) or al_bool(al_num_eq(vf, candidate)))
        log_ok = acr_raft__raft_log_up_to_date(last_term, last_index, acr_raft__raftnodestate_last_term(st1), acr_raft__raftnodestate_last_index(st1))
        grant = (log_ok if al_truthy(vote_ok) else None)
        if al_truthy(grant):
            voted = acr_raft__raftnodestate_with_voted_for(st1, candidate)
            return cons(
                (
                    voted
                    if al_num_eq(candidate, acr_raft__raftnodestate_id(st1))
                    else acr_raft__become_follower(voted)
                ),
                True
            )
        else:
            return cons(st1, None)

# Process RequestVoteReply: ignore out-of-range terms, step down on higher term, else count vote.
def acr_raft__raft_handle_vote_reply(st: AcrRaft__RaftNodeState, reply_term: int, granted: bool) -> tuple[AcrRaft__RaftNodeState, bool]:
    if (reply_term >= 1152921504606846974):
        return cons(st, None)
    elif (reply_term > acr_raft__raftnodestate_term(st)):
        return cons(acr_raft__step_down_if_higher(st, reply_term), None)
    else:
        return cons(
            st,
            (
                (
                    al_eq(acr_raft__raftnodestate_role(st), sym("candidate")) and
                    al_bool(al_num_eq(reply_term, acr_raft__raftnodestate_term(st)))
                )
                if al_truthy(granted)
                else None
            )
        )

# Append a client command at last-index + 1 in the leader's current term (O(log n), wrap-safe).
def acr_raft__raft_client_append(st: AcrRaft__RaftNodeState, cmd: AcrRaft__RaftCommand) -> AcrRaft__RaftNodeState:
    if (acr_raft__raftnodestate_last_index(st) >= 1152921504606846973):
        return st
    else:
        idx = al_wrap((acr_raft__raftnodestate_last_index(st) + 1))
        id = acr_raft__raftnodestate_id(st)
        st1 = acr_raft__st_append(st, acr_raft__make_raftlogentry(acr_raft__raftnodestate_term(st), idx, cmd))
        return acr_raft__raftnodestate_with_match_index(
            acr_raft__raftnodestate_with_next_index(
                st1,
                map_put(acr_raft__raftnodestate_next_index(st1), id, al_wrap((idx + 1)))
            ),
            map_put(acr_raft__raftnodestate_match_index(st1), id, idx)
        )

# Promote a candidate: reset peer progress and append the current-term no-op entry so the
# new leader commits an entry of its own term (Raft section 8; required by ReadIndex).
def acr_raft__raft_become_leader(st: AcrRaft__RaftNodeState, n: int) -> AcrRaft__RaftNodeState:
    return acr_raft__become_leader_voters(st, rs.voters_init(n))

# Single-pass contiguity check + conflict-only merge + entry count; returns (cons merged last-new)
# or nil if entries are non-contiguous, carry non-monotonic or invalid terms, or conflict with committed/snapshot state.
# local
def acr_raft__merge_contiguous(st: AcrRaft__RaftNodeState, entries: list[AcrRaft__RaftLogEntry], expected_index: int, rpc_term: int, prev_term: int) -> tuple[AcrRaft__RaftNodeState, int] | None:
    if (entries is None):
        return cons(st, al_wrap((expected_index - 1)))
    else:
        e = head(entries)
        i = acr_raft__raftlogentry_index(e)
        et = acr_raft__raftlogentry_term(e)
        if ((not al_num_eq(i, expected_index)) or (et < 0) or (expected_index >= 1152921504606846974)):
            return None
        else:
            snap = acr_raft__raftnodestate_snapshot_index(st)
            last = acr_raft__raftnodestate_last_index(st)
            next_exp = al_wrap((expected_index + 1))
            if (i < snap):
                return acr_raft__merge_contiguous(st, tail(entries), next_exp, rpc_term, prev_term)
            elif ((et > rpc_term) or (et < prev_term)):
                return None
            elif al_num_eq(i, snap):
                if al_num_eq(et, acr_raft__raftnodestate_snapshot_term(st)):
                    return acr_raft__merge_contiguous(st, tail(entries), next_exp, rpc_term, et)
                else:
                    return None
            elif (i > al_wrap((last + 1))):
                return None
            elif al_num_eq(i, al_wrap((last + 1))):
                return acr_raft__merge_contiguous(acr_raft__st_append(st, e), tail(entries), next_exp, rpc_term, et)
            elif al_num_eq(acr_raft__raft_term_at(st, i), et):
                return acr_raft__merge_contiguous(st, tail(entries), next_exp, rpc_term, et)
            elif (i <= acr_raft__raftnodestate_commit_index(st)):
                return None
            else:
                return acr_raft__merge_contiguous(acr_raft__st_append(acr_raft__st_truncate_after(st, al_wrap((i - 1))), e), tail(entries), next_exp, rpc_term, et)

# Evaluate AppendEntries: term monotonicity, prev-index/prev-term match, conflict-only
# truncation, and a monotonic commit-index bounded by the last new entry, then apply.
def acr_raft__raft_append_entries(st: AcrRaft__RaftNodeState, term: int, prev_index: int, prev_term: int, entries: list[AcrRaft__RaftLogEntry], leader_commit: int) -> tuple[AcrRaft__RaftNodeState, bool]:
    if ((term < acr_raft__raftnodestate_term(st)) or (term >= 1152921504606846974)):
        return cons(st, None)
    else:
        st1 = acr_raft__become_follower(acr_raft__step_down_if_higher(st, term))
        if ((prev_index < 0) or
            (prev_index >= 1152921504606846974) or
            (prev_term < 0) or
            (prev_term > term) or
            (prev_index > acr_raft__raftnodestate_last_index(st1))):
            return cons(st1, None)
        elif ((prev_index >= acr_raft__raftnodestate_snapshot_index(st1)) and
            (not al_num_eq(acr_raft__raft_term_at(st1, prev_index), prev_term))):
            return cons(st1, None)
        else:
            res = acr_raft__merge_contiguous(st1, entries, al_wrap((prev_index + 1)), term, prev_term)
            if (res is None):
                return cons(st1, None)
            else:
                merged = head(res)
                last_new = tail(res)
                old_commit = acr_raft__raftnodestate_commit_index(merged)
                cand = (leader_commit if (leader_commit < last_new) else last_new)
                new_commit = (cand if (cand > old_commit) else old_commit)
                st2 = (
                    acr_raft__raftnodestate_with_commit_index(merged, new_commit)
                    if (new_commit > old_commit)
                    else merged
                )
                return cons(
                    (
                        acr_raft__raft_apply_committed(st2)
                        if (new_commit > acr_raft__raftnodestate_last_applied(st2))
                        else st2
                    ),
                    True
                )

# Advance leader commit-index strictly under Raft's Figure 8 rule and apply committed entries.
def acr_raft__raft_advance_commit(st: AcrRaft__RaftNodeState, n: int) -> AcrRaft__RaftNodeState:
    return acr_raft__raft_apply_committed(acr_raft__advance_commit_voters(st, rs.voters_init(n), acr_raft__raftnodestate_last_index(st)))

# Handle AppendEntriesReply on a leader and apply any newly committed entries.
def acr_raft__raft_handle_append_reply(st: AcrRaft__RaftNodeState, peer: int, reply_term: int, success: bool, match_idx: int, cluster_size: int) -> AcrRaft__RaftNodeState:
    return acr_raft__raft_apply_committed(acr_raft__append_reply_voters(st, peer, reply_term, success, match_idx, rs.voters_init(cluster_size)))

# Evaluate InstallSnapshot: enforce term monotonicity and bounds, ignore stale snapshots, and
# retain the log suffix only when the snapshot's last entry matches the local log.
def acr_raft__raft_install_snapshot(st: AcrRaft__RaftNodeState, term: int, last_included_index: int, last_included_term: int, snap_kv: dict[str, str]) -> tuple[AcrRaft__RaftNodeState, bool]:
    if ((term < acr_raft__raftnodestate_term(st)) or
        (term >= 1152921504606846974) or
        (last_included_index <= 0) or
        (last_included_index >= 1152921504606846974) or
        (last_included_term < 0) or
        (last_included_term > term)):
        return cons(st, None)
    else:
        st1 = acr_raft__become_follower(acr_raft__step_down_if_higher(st, term))
        if ((last_included_index <= acr_raft__raftnodestate_commit_index(st1)) or
            (last_included_index <= acr_raft__raftnodestate_snapshot_index(st1))):
            return cons(st1, True)
        else:
            same_entry = al_bool(al_num_eq(acr_raft__raft_term_at(st1, last_included_index), last_included_term))
            new_log = (
                (
                    {}
                    if al_num_eq(last_included_index, acr_raft__raftnodestate_last_index(st1))
                    else acr_raft__log_drop_range(acr_raft__raftnodestate_log(st1), al_wrap((acr_raft__raftnodestate_snapshot_index(st1) + 1)), last_included_index)
                )
                if al_truthy(same_entry)
                else {}
            )
            last_index = (acr_raft__raftnodestate_last_index(st1) if al_truthy(same_entry) else last_included_index)
            last_term = (acr_raft__raftnodestate_last_term(st1) if al_truthy(same_entry) else last_included_term)
            return cons(
                acr_raft__make_raftnodestate(
                    acr_raft__raftnodestate_id(st1),
                    acr_raft__raftnodestate_term(st1),
                    sym("follower"),
                    acr_raft__raftnodestate_voted_for(st1),
                    new_log,
                    last_index,
                    last_term,
                    last_included_index,
                    last_included_index,
                    last_included_index,
                    last_included_term,
                    snap_kv,
                    snap_kv,
                    acr_raft__raftnodestate_next_index(st1),
                    acr_raft__raftnodestate_match_index(st1),
                    acr_raft__raftnodestate_alive(st1)
                ),
                True
            )

# Handle InstallSnapshotReply on a leader, ignoring failed installs, and apply commits.
def acr_raft__raft_handle_snapshot_reply(st: AcrRaft__RaftNodeState, peer: int, reply_term: int, success: bool, snap_index: int, cluster_size: int) -> AcrRaft__RaftNodeState:
    return acr_raft__raft_apply_committed(acr_raft__snapshot_reply_voters(st, peer, reply_term, success, snap_index, rs.voters_init(cluster_size)))

# Compact applied entries up to last-applied into a snapshot, preserving the unapplied suffix.
# O(1) when all retained entries are compacted, or O(min(prefix, suffix)) otherwise.
def acr_raft__raft_compact_log(st: AcrRaft__RaftNodeState) -> AcrRaft__RaftNodeState:
    st1 = (
        acr_raft__raft_apply_committed(st)
        if (acr_raft__raftnodestate_commit_index(st) > acr_raft__raftnodestate_last_applied(st))
        else st
    )
    idx = acr_raft__raftnodestate_last_applied(st1)
    snap = acr_raft__raftnodestate_snapshot_index(st1)
    tm = acr_raft__raft_term_at(st1, idx)
    if ((idx <= snap) or (tm < 0)):
        return st1
    else:
        last = acr_raft__raftnodestate_last_index(st1)
        new_log = ({} if al_num_eq(idx, last) else (acr_raft__log_copy_range(acr_raft__raftnodestate_log(st1), al_wrap((idx + 1)), last, {}) if (al_wrap((last - idx)) < al_wrap((idx - snap))) else acr_raft__log_drop_range(acr_raft__raftnodestate_log(st1), al_wrap((snap + 1)), idx)))
        return acr_raft__raftnodestate_with_snapshot_kv(
            acr_raft__raftnodestate_with_snapshot_term(
                acr_raft__raftnodestate_with_snapshot_index(acr_raft__raftnodestate_with_log(st1, new_log), idx),
                tm
            ),
            acr_raft__raftnodestate_kv(st1)
        )

# ReadIndex gate (Raft section 6.4): a leader may serve reads only after committing an entry
# from its current term, so its commit-index covers every previously committed write.
def acr_raft__raft_read_ready(st: AcrRaft__RaftNodeState) -> bool:
    return (
        al_eq(acr_raft__raftnodestate_role(st), sym("leader")) and
        al_bool(al_num_eq(acr_raft__raft_term_at(st, acr_raft__raftnodestate_commit_index(st)), acr_raft__raftnodestate_term(st)))
    )

# True when command cmd is a Raft §6 membership configuration entry.
# local
def acr_raft__config_cmd_p(cmd: AcrRaft__RaftCommand) -> bool:
    tag = al_at(cmd, 0)
    return (al_eq(tag, sym("cfg-add")) or al_eq(tag, sym("cfg-rem")))

# Apply one config entry to voter list vs.
# local
def acr_raft__apply_cfg_cmd(vs: list[int], cmd: AcrRaft__RaftCommand) -> list[int]:
    tag = al_at(cmd, 0)
    nid = rs.parse_node_id(al_at(cmd, 1))
    if (nid < 0):
        return vs
    elif al_eq(tag, sym("cfg-add")):
        return rs.voters_add(vs, nid)
    elif al_eq(tag, sym("cfg-rem")):
        return rs.voters_rem(vs, nid)
    else:
        return vs

# Replay configuration changes in chronological order, retaining the latest config index.
# local
def acr_raft__replay_config(es: list[AcrRaft__RaftLogEntry], vs: list[int], cidx: int) -> tuple[list[int], int]:
    if (es is None):
        return cons(vs, cidx)
    else:
        e = head(es)
        cmd = acr_raft__raftlogentry_cmd(e)
        if al_truthy(acr_raft__config_cmd_p(cmd)):
            return acr_raft__replay_config(tail(es), acr_raft__apply_cfg_cmd(vs, cmd), acr_raft__raftlogentry_index(e))
        else:
            return acr_raft__replay_config(tail(es), vs, cidx)

# Recompute active voters and latest config index from snapshot voters and retained log.
# local
def acr_raft__recompute_config(snap_voters: list[int], st: AcrRaft__RaftNodeState) -> tuple[list[int], int]:
    return acr_raft__replay_config(acr_raft__raft_log_entries(st), snap_voters, 0)

# Convert RaftLogEntry list into WalEntry list for disk persistence.
# local
def acr_raft__entries_to_wal(es: list[AcrRaft__RaftLogEntry], acc: list[rs.Walentry]) -> list[rs.Walentry]:
    if (es is None):
        return reverse(acc)
    else:
        e = head(es)
        c = acr_raft__raftlogentry_cmd(e)
        return acr_raft__entries_to_wal(tail(es), cons(
            rs.make_walentry(
                acr_raft__raftlogentry_term(e),
                acr_raft__raftlogentry_index(e),
                al_at(c, 0),
                al_at(c, 1),
                al_at(c, 2),
                al_at(c, 3)
            ),
            acc
        ))

# Convert recovered WalEntry list into RaftLogEntry list.
# local
def acr_raft__wal_to_entries(es: list[rs.Walentry], acc: list[AcrRaft__RaftLogEntry]) -> list[AcrRaft__RaftLogEntry]:
    if (es is None):
        return reverse(acc)
    else:
        e = head(es)
        return acr_raft__wal_to_entries(tail(es), cons(
            acr_raft__make_raftlogentry(
                rs.walentry_term(e),
                rs.walentry_index(e),
                [rs.walentry_tag(e), rs.walentry_key(e), rs.walentry_v1(e), rs.walentry_v2(e)]
            ),
            acc
        ))

# One-shot proxy awaiting one RaftStoreReply and delivering it to a replica actor mailbox.
# local
# !caps: !actors
def acr_raft__store_await_forward(back: Pid[AcrRaft__RaftNodeMsg], tok: int) -> str:
    rep = (
        lambda __xar_msg:
            (
                rs.storeack(None, "store timeout")
                if (__xar_msg is None)
                else (lambda __xar_m: (lambda r: r)(__xar_m))(__xar_msg[1])
            )
    )(recv_timeout(10000))
    send(back, AcrRaft__NodeStoreDone(tok, rep))
    return sym("done")

# One-shot proxy for StoreInitNode.
# local
# !caps: !actors
def acr_raft__proxy_init(store: Pid[rs.Raftstoremsg], nid: int, vs: list[int], back: Pid[AcrRaft__RaftNodeMsg], tok: int) -> str:
    send(store, rs.storeinitnode(nid, vs, self()))
    return acr_raft__store_await_forward(back, tok)

# One-shot proxy for StoreSaveMeta.
# local
# !caps: !actors
def acr_raft__proxy_meta(store: Pid[rs.Raftstoremsg], nid: int, term: int, vf: int | None, vs: list[int], base_vs: list[int], back: Pid[AcrRaft__RaftNodeMsg], tok: int) -> str:
    send(store, rs.storesavemeta(nid, term, vf, vs, base_vs, self()))
    return acr_raft__store_await_forward(back, tok)

# One-shot proxy for StoreAppend.
# local
# !caps: !actors
def acr_raft__proxy_append(store: Pid[rs.Raftstoremsg], nid: int, es: list[rs.Walentry], back: Pid[AcrRaft__RaftNodeMsg], tok: int) -> str:
    send(store, rs.storeappend(nid, es, self()))
    return acr_raft__store_await_forward(back, tok)

# One-shot proxy for StoreTruncate.
# local
# !caps: !actors
def acr_raft__proxy_trunc(store: Pid[rs.Raftstoremsg], nid: int, keep: int, back: Pid[AcrRaft__RaftNodeMsg], tok: int) -> str:
    send(store, rs.storetruncate(nid, keep, self()))
    return acr_raft__store_await_forward(back, tok)

# One-shot proxy for StoreSaveSnap.
# local
# !caps: !actors
def acr_raft__proxy_snap(store: Pid[rs.Raftstoremsg], nid: int, term: int, vf: int | None, vs: list[int], sidx: int, sterm: int, svs: list[int], skv: dict[str, str], rem: list[rs.Walentry], back: Pid[AcrRaft__RaftNodeMsg], tok: int) -> str:
    send(store, rs.storesavesnap(nid, term, vf, vs, sidx, sterm, svs, skv, rem, self()))
    return acr_raft__store_await_forward(back, tok)

# One-shot proxy for StoreCloseNode.
# local
# !caps: !actors
def acr_raft__proxy_close(store: Pid[rs.Raftstoremsg], nid: int, back: Pid[AcrRaft__RaftNodeMsg], tok: int) -> str:
    send(store, rs.storeclosenode(nid, self()))
    return acr_raft__store_await_forward(back, tok)

# One-shot proxy for StoreShutdown used by the router on cluster stop.
# local
# !caps: !actors
def acr_raft__proxy_shutdown(store: Pid[rs.Raftstoremsg], back: Pid[AcrRaft__RaftRouterMsg], tok: int) -> str:
    send(store, rs.storeshutdown(self()))
    ok = (
        lambda __xar_msg:
            (None if (__xar_msg is None) else (lambda __xar_m: (b if False else None))(__xar_msg[1]))
    )(recv_timeout(5000))
    send(back, AcrRaft__RouterStoreDone(tok, ok))
    return sym("done")

# Discard stale NodeTick messages queued while a replica was blocked on synchronous disk I/O
# so a slow fsync cannot trigger an immediate burst of election ticks right after returning.
# local
# !caps: !actors
def acr_raft__drain_stale_ticks(rem: int) -> bool:
    if (rem <= 0):
        return True
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return True
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrRaft__NodeTick():
                    return acr_raft__drain_stale_ticks(al_wrap((rem - 1)))

# Selectively await the NodeStoreDone reply matching tok without disturbing other mailbox messages.
# local
# !caps: !actors
def acr_raft__await_node_store(tok: int) -> rs.Raftstorereply:
    rep = (
        lambda __xar_msg:
            (
                rs.storeack(None, "store reply timeout")
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda t0, rep: rep)(__xar_m.tok, __xar_m.rep)
                            if (isinstance(__xar_m, AcrRaft__NodeStoreDone) and (lambda t0, rep: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.rep))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(10000))
    acr_raft__drain_stale_ticks(256)
    return rep

# Extract boolean acknowledgement from a RaftStoreReply (nil on failure or timeout).
# local
def acr_raft__store_ack_ok(rep: rs.Raftstorereply) -> bool:
    __xar_m = rep
    if False:
        return ok
    else:
        return None

# Persist hard state (term, voted-for, voters, immutable base-voters) synchronously; returns (cons rt ok).
# local
# !caps: !actors
def acr_raft__persist_meta(rt: AcrRaft__RaftNodeRt) -> tuple[AcrRaft__RaftNodeRt, bool]:
    store = acr_raft__raftnodert_store(rt)
    if (store is None):
        return cons(rt, True)
    else:
        st = acr_raft__raftnodert_st(rt)
        tok = al_wrap((acr_raft__raftnodert_store_seq(rt) + 1))
        spawn(
            acr_raft__proxy_meta,
            [
                store,
                acr_raft__raftnodestate_id(st),
                acr_raft__raftnodestate_term(st),
                acr_raft__raftnodestate_voted_for(st),
                acr_raft__raftnodert_voters(rt),
                acr_raft__raftnodert_snap_voters(rt),
                self(),
                tok
            ]
        )
        return cons(
            acr_raft__raftnodert_with_store_seq(rt, tok),
            acr_raft__store_ack_ok(acr_raft__await_node_store(tok))
        )

# Persist appended log entries synchronously; returns (cons rt ok).
# local
# !caps: !actors
def acr_raft__persist_append(rt: AcrRaft__RaftNodeRt, es: list[AcrRaft__RaftLogEntry]) -> tuple[AcrRaft__RaftNodeRt, bool]:
    store = acr_raft__raftnodert_store(rt)
    if ((store is None) or (es is None)):
        return cons(rt, True)
    else:
        tok = al_wrap((acr_raft__raftnodert_store_seq(rt) + 1))
        spawn(
            acr_raft__proxy_append,
            [
                store,
                acr_raft__raftnodestate_id(acr_raft__raftnodert_st(rt)),
                acr_raft__entries_to_wal(es, None),
                self(),
                tok
            ]
        )
        return cons(
            acr_raft__raftnodert_with_store_seq(rt, tok),
            acr_raft__store_ack_ok(acr_raft__await_node_store(tok))
        )

# Persist a conflict truncation record synchronously; returns (cons rt ok).
# local
# !caps: !actors
def acr_raft__persist_truncate(rt: AcrRaft__RaftNodeRt, keep_idx: int) -> tuple[AcrRaft__RaftNodeRt, bool]:
    store = acr_raft__raftnodert_store(rt)
    if (store is None):
        return cons(rt, True)
    else:
        tok = al_wrap((acr_raft__raftnodert_store_seq(rt) + 1))
        spawn(
            acr_raft__proxy_trunc,
            [store, acr_raft__raftnodestate_id(acr_raft__raftnodert_st(rt)), keep_idx, self(), tok]
        )
        return cons(
            acr_raft__raftnodert_with_store_seq(rt, tok),
            acr_raft__store_ack_ok(acr_raft__await_node_store(tok))
        )

# Persist snapshot + compacted WAL atomically; returns (cons rt ok).
# local
# !caps: !actors
def acr_raft__persist_snap(rt: AcrRaft__RaftNodeRt) -> tuple[AcrRaft__RaftNodeRt, bool]:
    store = acr_raft__raftnodert_store(rt)
    if (store is None):
        return cons(rt, True)
    else:
        st = acr_raft__raftnodert_st(rt)
        tok = al_wrap((acr_raft__raftnodert_store_seq(rt) + 1))
        rem = acr_raft__entries_to_wal(acr_raft__raft_log_entries(st), None)
        spawn(
            acr_raft__proxy_snap,
            [
                store,
                acr_raft__raftnodestate_id(st),
                acr_raft__raftnodestate_term(st),
                acr_raft__raftnodestate_voted_for(st),
                acr_raft__raftnodert_voters(rt),
                acr_raft__raftnodestate_snapshot_index(st),
                acr_raft__raftnodestate_snapshot_term(st),
                acr_raft__raftnodert_snap_voters(rt),
                acr_raft__raftnodestate_snapshot_kv(st),
                rem,
                self(),
                tok
            ]
        )
        return cons(
            acr_raft__raftnodert_with_store_seq(rt, tok),
            acr_raft__store_ack_ok(acr_raft__await_node_store(tok))
        )

# Close a replica's WAL descriptor cleanly on crash simulation.
# local
# !caps: !actors
def acr_raft__persist_close(rt: AcrRaft__RaftNodeRt) -> AcrRaft__RaftNodeRt:
    store = acr_raft__raftnodert_store(rt)
    if (store is None):
        return rt
    else:
        tok = al_wrap((acr_raft__raftnodert_store_seq(rt) + 1))
        spawn(
            acr_raft__proxy_close,
            [store, acr_raft__raftnodestate_id(acr_raft__raftnodert_st(rt)), self(), tok]
        )
        acr_raft__await_node_store(tok)
        return acr_raft__raftnodert_with_store_seq(rt, tok)

# Recover a persistent replica's state from disk via StoreInitNode; uses immutable snap-voters as fallback base.
# local
# !caps: !actors
def acr_raft__persist_recover(rt: AcrRaft__RaftNodeRt) -> tuple[AcrRaft__RaftNodeRt, bool]:
    store = acr_raft__raftnodert_store(rt)
    if (store is None):
        return cons(rt, True)
    else:
        st0 = acr_raft__raftnodert_st(rt)
        nid = acr_raft__raftnodestate_id(st0)
        tok = al_wrap((acr_raft__raftnodert_store_seq(rt) + 1))
        rt0 = acr_raft__raftnodert_with_store_seq(rt, tok)
        spawn(acr_raft__proxy_init, [store, nid, acr_raft__raftnodert_snap_voters(rt0), self(), tok])
        __xar_m = acr_raft__await_node_store(tok)
        if False:
            entries = acr_raft__wal_to_entries(rs.raftrecovered_entries(rec), None)
            sidx = rs.raftrecovered_snap_index(rec)
            sterm = rs.raftrecovered_snap_term(rec)
            skv = rs.raftrecovered_snap_kv(rec)
            svs = rs.raftrecovered_snap_voters(rec)
            last = acr_raft__list_last_entry(entries)
            lidx = (sidx if (last is None) else acr_raft__raftlogentry_index(last))
            lterm = (sterm if (last is None) else acr_raft__raftlogentry_term(last))
            st1 = acr_raft__make_raftnodestate(
                nid,
                rs.raftrecovered_term(rec),
                sym("follower"),
                rs.raftrecovered_voted_for(rec),
                acr_raft__log_index_list(entries, {}),
                lidx,
                lterm,
                sidx,
                sidx,
                sidx,
                sterm,
                skv,
                skv,
                {},
                {},
                True
            )
            cfg = acr_raft__recompute_config(svs, st1)
            vs = (rs.raftrecovered_voters(rec) if (head(cfg) is None) else head(cfg))
            rt1 = acr_raft__set_st(rt0, acr_raft__raftnodert_with_st(st1), acr_raft__raftnodert_with_voters(vs), acr_raft__raftnodert_with_snap_voters(svs), acr_raft__raftnodert_with_config_index(tail(cfg)), acr_raft__raftnodert_with_n(al_len(vs)))
            return cons(rt1, True)
        else:
            return cons(rt0, None)

# Count voters in vs whose match-index is at least idx (leader counts itself only if in vs).
# local
def acr_raft__count_replicated_voters(vs: list[int], idx: int, leader_id: int, leader_last: int, match_map: dict[int, int], acc: int) -> int:
    if (vs is None):
        return acc
    else:
        id = head(vs)
        mi = (leader_last if al_num_eq(id, leader_id) else al_map_get_or(match_map, id, 0))
        return acr_raft__count_replicated_voters(tail(vs), idx, leader_id, leader_last, match_map, (al_wrap((acc + 1)) if (mi >= idx) else acc))

# Scan current-term entries downward from start-idx for the highest majority-replicated index over vs.
# local
def acr_raft__find_figure8_commit_voters(st: AcrRaft__RaftNodeState, vs: list[int], cur_term: int, cur_commit: int, idx: int) -> int:
    if (idx <= cur_commit):
        return cur_commit
    elif (not al_num_eq(acr_raft__raft_term_at(st, idx), cur_term)):
        return cur_commit
    elif al_truthy(acr_raft__raft_majority(acr_raft__count_replicated_voters(vs, idx, acr_raft__raftnodestate_id(st), acr_raft__raftnodestate_last_index(st), acr_raft__raftnodestate_match_index(st), 0), al_len(vs))):
        return idx
    else:
        return acr_raft__find_figure8_commit_voters(st, vs, cur_term, cur_commit, al_wrap((idx - 1)))

# Raise a leader's commit-index under Figure 8 using dynamic voter set vs.
# local
def acr_raft__advance_commit_voters(st: AcrRaft__RaftNodeState, vs: list[int], start_idx: int) -> AcrRaft__RaftNodeState:
    cur_commit = acr_raft__raftnodestate_commit_index(st)
    if ((not al_eq(acr_raft__raftnodestate_role(st), sym("leader"))) or (start_idx <= cur_commit)):
        return st
    else:
        best = acr_raft__find_figure8_commit_voters(st, vs, acr_raft__raftnodestate_term(st), cur_commit, start_idx)
        if (best > cur_commit):
            return acr_raft__raftnodestate_with_commit_index(st, best)
        else:
            return st

# Initialize leader next-index and match-index maps for every voter in vs.
# local
def acr_raft__init_leader_maps_voters(vs: list[int], next_val: int, ni: dict[int, int], mi: dict[int, int]) -> tuple[dict[int, int], dict[int, int]]:
    if (vs is None):
        return cons(ni, mi)
    else:
        return acr_raft__init_leader_maps_voters(tail(vs), next_val, map_put(ni, head(vs), next_val), map_put(mi, head(vs), 0))

# Promote candidate to leader over dynamic voter set vs and append current-term no-op.
# local
def acr_raft__become_leader_voters(st: AcrRaft__RaftNodeState, vs: list[int]) -> AcrRaft__RaftNodeState:
    maps = acr_raft__init_leader_maps_voters(vs, al_wrap((acr_raft__raftnodestate_last_index(st) + 1)), {}, {})
    st1 = acr_raft__raftnodestate_with_match_index(
        acr_raft__raftnodestate_with_next_index(
            acr_raft__raftnodestate_with_role(st, sym("leader")),
            head(maps)
        ),
        tail(maps)
    )
    return acr_raft__raft_client_append(st1, [sym("noop"), "", "", ""])

# AppendEntriesReply core using dynamic voter set vs.
# local
def acr_raft__append_reply_voters(st: AcrRaft__RaftNodeState, peer: int, reply_term: int, success: bool, match_idx: int, vs: list[int]) -> AcrRaft__RaftNodeState:
    if (reply_term >= 1152921504606846974):
        return st
    elif (reply_term > acr_raft__raftnodestate_term(st)):
        return acr_raft__step_down_if_higher(st, reply_term)
    elif ((not al_eq(acr_raft__raftnodestate_role(st), sym("leader"))) or
        (reply_term < acr_raft__raftnodestate_term(st))):
        return st
    elif al_truthy(success):
        old_match = al_map_get_or(acr_raft__raftnodestate_match_index(st), peer, 0)
        new_match = (match_idx if (match_idx > old_match) else old_match)
        capped = (
            acr_raft__raftnodestate_last_index(st)
            if (new_match > acr_raft__raftnodestate_last_index(st))
            else new_match
        )
        st1 = acr_raft__raftnodestate_with_match_index(
            acr_raft__raftnodestate_with_next_index(
                st,
                map_put(acr_raft__raftnodestate_next_index(st), peer, al_wrap((capped + 1)))
            ),
            map_put(acr_raft__raftnodestate_match_index(st), peer, capped)
        )
        if ((capped > old_match) and (capped > acr_raft__raftnodestate_commit_index(st1))):
            return acr_raft__advance_commit_voters(st1, vs, capped)
        else:
            return st1
    else:
        old_next = al_map_get_or(acr_raft__raftnodestate_next_index(st), peer, al_wrap((acr_raft__raftnodestate_last_index(st) + 1)))
        floor = al_wrap((al_map_get_or(acr_raft__raftnodestate_match_index(st), peer, 0) + 1))
        hinted = (1 if (match_idx < 0) else (1152921504606846975 if (match_idx >= 1152921504606846974) else al_wrap((match_idx + 1))))
        dec = (hinted if (hinted < al_wrap((old_next - 1))) else al_wrap((old_next - 1)))
        next = (dec if (dec > floor) else floor)
        return acr_raft__raftnodestate_with_next_index(
            st,
            map_put(acr_raft__raftnodestate_next_index(st), peer, (next if (next > 1) else 1))
        )

# InstallSnapshotReply core using dynamic voter set vs.
# local
def acr_raft__snapshot_reply_voters(st: AcrRaft__RaftNodeState, peer: int, reply_term: int, success: bool, snap_index: int, vs: list[int]) -> AcrRaft__RaftNodeState:
    if (reply_term >= 1152921504606846974):
        return st
    elif (reply_term > acr_raft__raftnodestate_term(st)):
        return acr_raft__step_down_if_higher(st, reply_term)
    elif ((not al_eq(acr_raft__raftnodestate_role(st), sym("leader"))) or
        (reply_term < acr_raft__raftnodestate_term(st)) or
        (not al_truthy(success))):
        return st
    else:
        old_match = al_map_get_or(acr_raft__raftnodestate_match_index(st), peer, 0)
        last_idx = acr_raft__raftnodestate_last_index(st)
        raw_match = (snap_index if (snap_index > old_match) else old_match)
        capped = (raw_match if (raw_match < last_idx) else last_idx)
        st1 = acr_raft__raftnodestate_with_match_index(
            acr_raft__raftnodestate_with_next_index(
                st,
                map_put(acr_raft__raftnodestate_next_index(st), peer, al_wrap((capped + 1)))
            ),
            map_put(acr_raft__raftnodestate_match_index(st), peer, capped)
        )
        if ((capped > old_match) and (capped > acr_raft__raftnodestate_commit_index(st1))):
            return acr_raft__advance_commit_voters(st1, vs, capped)
        else:
            return st1

# Count votes granted by members of vs.
# local
def acr_raft__count_votes_voters(vs: list[int], votes: dict[int, bool], acc: int) -> int:
    if (vs is None):
        return acc
    else:
        return acr_raft__count_votes_voters(tail(vs), votes, (al_wrap((acc + 1)) if al_truthy(al_map_get_or(votes, head(vs), None)) else acc))

# Build the initial follower state for one replica.
# local
def acr_raft__initial_state(id: int) -> AcrRaft__RaftNodeState:
    return acr_raft__make_raftnodestate(
        id,
        0,
        sym("follower"),
        None,
        {},
        0,
        0,
        0,
        0,
        0,
        0,
        {},
        {},
        {},
        {},
        True
    )

# Send one peer RPC through the transport router.
# local
# !caps: !actors
def acr_raft__rt_send(rt: AcrRaft__RaftNodeRt, to: int, rpc: AcrRaft__RaftRpc) -> bool:
    send(
        acr_raft__raftnodert_router(rt),
        AcrRaft__RouterRpc(acr_raft__raftnodestate_id(acr_raft__raftnodert_st(rt)), to, rpc)
    )
    return True

# Build the AppendEntries (or InstallSnapshot when behind the snapshot) a leader owes a peer.
# local
def acr_raft__replicate_rpc(rt: AcrRaft__RaftNodeRt, peer: int, round: int) -> AcrRaft__RaftRpc:
    st = acr_raft__raftnodert_st(rt)
    last = acr_raft__raftnodestate_last_index(st)
    raw_ni = al_map_get_or(acr_raft__raftnodestate_next_index(st), peer, al_wrap((last + 1)))
    ni = (al_wrap((last + 1)) if (raw_ni > al_wrap((last + 1))) else raw_ni)
    snap = acr_raft__raftnodestate_snapshot_index(st)
    if (ni <= snap):
        return AcrRaft__RpcSnapReq(
            acr_raft__raftnodestate_term(st),
            snap,
            acr_raft__raftnodestate_snapshot_term(st),
            acr_raft__raftnodestate_snapshot_kv(st),
            acr_raft__raftnodert_snap_voters(rt),
            round
        )
    else:
        prev = al_wrap((ni - 1))
        hi = (al_wrap((prev + rw.max_batch())) if (al_wrap((last - prev)) > rw.max_batch()) else last)
        return AcrRaft__RpcAppendReq(
            acr_raft__raftnodestate_term(st),
            prev,
            acr_raft__raft_term_at(st, prev),
            acr_raft__log_range(acr_raft__raftnodestate_log(st), ni, hi, None),
            acr_raft__raftnodestate_commit_index(st),
            round
        )

# Use the shared tail RPC for caught-up peers. On a new write, lagging peers continue from
# their own replies or the next heartbeat instead of getting an overlapping batch per write.
# local
# !caps: !actors
def acr_raft__broadcast_append_fast(rt: AcrRaft__RaftNodeRt, peers: list[int], fast_ni: int, fast_rpc: AcrRaft__RaftRpc, tail_only: bool) -> bool:
    if (peers is None):
        return True
    else:
        peer = head(peers)
        st = acr_raft__raftnodert_st(rt)
        if al_num_eq(peer, acr_raft__raftnodestate_id(st)):
            return acr_raft__broadcast_append_fast(rt, tail(peers), fast_ni, fast_rpc, tail_only)
        else:
            last = acr_raft__raftnodestate_last_index(st)
            raw_ni = al_map_get_or(acr_raft__raftnodestate_next_index(st), peer, al_wrap((last + 1)))
            ni = (al_wrap((last + 1)) if (raw_ni > al_wrap((last + 1))) else raw_ni)
            if al_num_eq(ni, fast_ni):
                acr_raft__rt_send(rt, peer, fast_rpc)
            elif al_truthy(tail_only):
                True
            else:
                acr_raft__rt_send(rt, peer, acr_raft__replicate_rpc(rt, peer, acr_raft__raftnodert_round(rt)))
            return acr_raft__broadcast_append_fast(rt, tail(peers), fast_ni, fast_rpc, tail_only)

# Replicate the new tail, or on a heartbeat send each voter its own outstanding suffix.
# local
# !caps: !actors
def acr_raft__broadcast_append(rt: AcrRaft__RaftNodeRt, tail_only: bool) -> bool:
    st = acr_raft__raftnodert_st(rt)
    last = acr_raft__raftnodestate_last_index(st)
    snap = acr_raft__raftnodestate_snapshot_index(st)
    round = acr_raft__raftnodert_round(rt)
    fast_ni = (last if (last > snap) else al_wrap((last + 1)))
    fast_rpc = (
        (
            lambda prev:
                AcrRaft__RpcAppendReq(
                    acr_raft__raftnodestate_term(st),
                    prev,
                    acr_raft__raft_term_at(st, prev),
                    (
                        lambda entry:
                            (None if (entry is None) else [entry])
                    )(acr_raft__raftnodestate_log(st).get(last)),
                    acr_raft__raftnodestate_commit_index(st),
                    round
                )
        )(al_wrap((last - 1)))
        if (last > snap)
        else AcrRaft__RpcAppendReq(
            acr_raft__raftnodestate_term(st),
            last,
            acr_raft__raftnodestate_last_term(st),
            None,
            acr_raft__raftnodestate_commit_index(st),
            round
        )
    )
    return acr_raft__broadcast_append_fast(rt, acr_raft__raftnodert_voters(rt), fast_ni, fast_rpc, tail_only)

# Send RequestVote for the candidate's current term to every voter in peers (excluding self).
# local
# !caps: !actors
def acr_raft__broadcast_vote(rt: AcrRaft__RaftNodeRt, peers: list[int]) -> bool:
    if (peers is None):
        return True
    else:
        peer = head(peers)
        st = acr_raft__raftnodert_st(rt)
        if al_num_eq(peer, acr_raft__raftnodestate_id(st)):
            return acr_raft__broadcast_vote(rt, tail(peers))
        else:
            acr_raft__rt_send(rt, peer, AcrRaft__RpcVoteReq(
                acr_raft__raftnodestate_term(st),
                acr_raft__raftnodestate_last_index(st),
                acr_raft__raftnodestate_last_term(st)
            ))
            return acr_raft__broadcast_vote(rt, tail(peers))

# Start a new heartbeat/replication round (used by ticks and ReadIndex confirmation).
# local
# !caps: !actors
def acr_raft__leader_round(rt: AcrRaft__RaftNodeRt) -> AcrRaft__RaftNodeRt:
    rt1 = acr_raft__raftnodert_with_round(rt, al_wrap((acr_raft__raftnodert_round(rt) + 1)))
    acr_raft__broadcast_append(rt1, None)
    return rt1

# Become leader once a strict majority of voters granted votes: append no-op, persist durably, replicate.
# local
# !caps: !actors
def acr_raft__maybe_win(rt: AcrRaft__RaftNodeRt) -> AcrRaft__RaftNodeRt:
    st = acr_raft__raftnodert_st(rt)
    vs = acr_raft__raftnodert_voters(rt)
    if (al_eq(acr_raft__raftnodestate_role(st), sym("candidate")) and
        al_truthy(acr_raft__raft_majority(acr_raft__count_votes_voters(vs, acr_raft__raftnodert_votes(rt), 0), al_len(vs)))):
        st1 = acr_raft__become_leader_voters(st, vs)
        noop_entries = (
            [acr_raft__raftnodestate_log(st1).get(acr_raft__raftnodestate_last_index(st1))]
            if (acr_raft__raftnodestate_last_index(st1) > acr_raft__raftnodestate_last_index(st))
            else None
        )
        rt1 = acr_raft__set_st(rt, acr_raft__raftnodert_with_st(st1), acr_raft__raftnodert_with_leader_hint(acr_raft__raftnodestate_id(st)), acr_raft__raftnodert_with_leader_idle(0), acr_raft__raftnodert_with_acked({}))
        pr = acr_raft__persist_append(rt1, noop_entries)
        if (not al_truthy(tail(pr))):
            return acr_raft__raftnodert_with_store_seq(rt, acr_raft__raftnodert_store_seq(head(pr)))
        else:
            rt2 = head(pr)
            send(acr_raft__raftnodert_router(rt2), AcrRaft__RouterVoters(acr_raft__raftnodert_voters(rt2)))
            return acr_raft__leader_round(rt2)
    else:
        return rt

# Election timeout: increment term, vote for self, persist hard state durably, and request votes.
# local
# !caps: !actors
def acr_raft__start_election(rt: AcrRaft__RaftNodeRt) -> AcrRaft__RaftNodeRt:
    st = acr_raft__raftnodert_st(rt)
    if (acr_raft__raftnodestate_term(st) >= 1152921504606846973):
        return rt
    else:
        id = acr_raft__raftnodestate_id(st)
        st1 = acr_raft__raftnodestate_with_voted_for(
            acr_raft__raftnodestate_with_role(
                acr_raft__raftnodestate_with_term(st, al_wrap((acr_raft__raftnodestate_term(st) + 1))),
                sym("candidate")
            ),
            id
        )
        pr = acr_raft__persist_meta(acr_raft__raftnodert_with_leader_hint(
            acr_raft__raftnodert_with_votes(acr_raft__raftnodert_with_st(rt, st1), map_put({}, id, True)),
            -1
        ))
        if (not al_truthy(tail(pr))):
            return acr_raft__raftnodert_with_store_seq(rt, acr_raft__raftnodert_store_seq(head(pr)))
        else:
            rt1 = head(pr)
            acr_raft__broadcast_vote(rt1, acr_raft__raftnodert_voters(rt1))
            return acr_raft__maybe_win(rt1)

# Record that a peer acknowledged leadership for a heartbeat round and refresh leader-idle on quorum.
# local
def acr_raft__note_ack(rt: AcrRaft__RaftNodeRt, peer: int, round: int) -> AcrRaft__RaftNodeRt:
    acked = acr_raft__raftnodert_acked(rt)
    rt1 = (
        acr_raft__raftnodert_with_acked(rt, map_put(acked, peer, round))
        if (round > al_map_get_or(acked, peer, 0))
        else rt
    )
    if al_num_eq(acr_raft__raftnodert_leader_idle(rt1), 0):
        return rt1
    else:
        vs = acr_raft__raftnodert_voters(rt1)
        cnt = acr_raft__count_acked_voters(vs, acr_raft__raftnodestate_id(acr_raft__raftnodert_st(rt1)), acr_raft__raftnodert_acked(rt1), round, 0)
        if al_truthy(acr_raft__raft_majority(cnt, al_len(vs))):
            return acr_raft__raftnodert_with_leader_idle(rt1, 0)
        else:
            return rt1

# Send a compact AppendEntries reply through the ordinary router, with a full-width fallback.
# local
# !caps: !actors
def acr_raft__send_append_reply(rt: AcrRaft__RaftNodeRt, to: int, ok: bool, idx: int, round: int) -> bool:
    st = acr_raft__raftnodert_st(rt)
    term = acr_raft__raftnodestate_term(st)
    packed = rw.pack_append(acr_raft__raftnodestate_id(st), to, term, ok, idx, round)
    if (packed is None):
        return acr_raft__rt_send(rt, to, AcrRaft__RpcAppendResp(term, ok, idx, round))
    else:
        send(acr_raft__raftnodert_router(rt), packed)
        return True

# Maintain the active configuration incrementally for a tail extension. Overwritten log
# suffixes can roll back membership and are recomputed from the snapshot instead.
# local
def acr_raft__config_after_append(rt: AcrRaft__RaftNodeRt, old: AcrRaft__RaftNodeState, st: AcrRaft__RaftNodeState, prev_index: int, entries: list[AcrRaft__RaftLogEntry]) -> tuple[list[int], int]:
    old_last = acr_raft__raftnodestate_last_index(old)
    log = acr_raft__raftnodestate_log(st)
    vs = acr_raft__raftnodert_voters(rt)
    ci = acr_raft__raftnodert_config_index(rt)
    if al_eq(log, acr_raft__raftnodestate_log(old)):
        return cons(vs, ci)
    elif al_num_eq(prev_index, old_last):
        return acr_raft__replay_config(entries, vs, ci)
    else:
        return acr_raft__recompute_config(acr_raft__raftnodert_snap_voters(rt), st)

# Locate the first overwritten retained index in an accepted batch; 0 means no truncation.
# local
def acr_raft__first_conflict(old: AcrRaft__RaftNodeState, entries: list[AcrRaft__RaftLogEntry]) -> int:
    if (entries is None):
        return 0
    else:
        e = head(entries)
        i = acr_raft__raftlogentry_index(e)
        if (i > acr_raft__raftnodestate_last_index(old)):
            return 0
        elif ((i > acr_raft__raftnodestate_snapshot_index(old)) and
            (not al_num_eq(acr_raft__raft_term_at(old, i), acr_raft__raftlogentry_term(e)))):
            return i
        else:
            return acr_raft__first_conflict(old, tail(entries))

# Persist hard state and accepted log changes; report success only after every WAL write succeeds.
# local
# !caps: !actors
def acr_raft__persist_after_append(rt: AcrRaft__RaftNodeRt, old: AcrRaft__RaftNodeState, st1: AcrRaft__RaftNodeState, prev_index: int, entries: list[AcrRaft__RaftLogEntry], ok: bool) -> tuple[AcrRaft__RaftNodeRt, bool]:
    cfg = acr_raft__config_after_append(rt, old, st1, prev_index, entries)
    vs1 = head(cfg)
    store = acr_raft__raftnodert_store(rt)
    meta_chg = (
        al_bool((not (store is None))) and
        (
            al_bool((not al_num_eq(acr_raft__raftnodestate_term(old), acr_raft__raftnodestate_term(st1)))) or
            (
                al_bool((not al_equal(acr_raft__raftnodestate_voted_for(old), acr_raft__raftnodestate_voted_for(st1)))) or
                al_bool((not al_equal(acr_raft__raftnodert_voters(rt), vs1)))
            )
        )
    )
    rt0 = (rt if al_eq(old, st1) else acr_raft__raftnodert_with_st(rt, st1))
    rt1 = (
        rt0
        if (al_eq(vs1, acr_raft__raftnodert_voters(rt)) and
            al_num_eq(tail(cfg), acr_raft__raftnodert_config_index(rt)))
        else acr_raft__set_st(rt0, acr_raft__raftnodert_with_voters(vs1), acr_raft__raftnodert_with_config_index(tail(cfg)), acr_raft__raftnodert_with_n(al_len(vs1)))
    )
    mpr = (acr_raft__persist_meta(rt1) if al_truthy(meta_chg) else cons(rt1, True))
    if (not al_truthy(tail(mpr))):
        return cons(acr_raft__raftnodert_with_store_seq(rt, acr_raft__raftnodert_store_seq(head(mpr))), None)
    elif ((store is None) or (not al_truthy(ok)) or (entries is None)):
        return mpr
    else:
        rt2 = head(mpr)
        fail_rt = (
            acr_raft__raftnodert_with_st(
                rt,
                acr_raft__become_follower(acr_raft__step_down_if_higher(old, acr_raft__raftnodestate_term(st1)))
            )
            if al_truthy(meta_chg)
            else rt
        )
        old_last = acr_raft__raftnodestate_last_index(old)
        new_last = acr_raft__raftnodestate_last_index(st1)
        conflict = (acr_raft__first_conflict(old, entries) if (prev_index < old_last) else 0)
        tpr = (
            acr_raft__persist_truncate(rt2, al_wrap((conflict - 1)))
            if (conflict > 0)
            else cons(rt2, True)
        )
        if (not al_truthy(tail(tpr))):
            return cons(acr_raft__raftnodert_with_store_seq(fail_rt, acr_raft__raftnodert_store_seq(head(tpr))), None)
        else:
            rt3 = head(tpr)
            append_from = (conflict if (conflict > 0) else al_wrap((old_last + 1)))
            to_write = (
                acr_raft__log_range(acr_raft__raftnodestate_log(st1), append_from, new_last, None)
                if (append_from <= new_last)
                else None
            )
            apr = acr_raft__persist_append(rt3, to_write)
            if (not al_truthy(tail(apr))):
                return cons(acr_raft__raftnodert_with_store_seq(fail_rt, acr_raft__raftnodert_store_seq(head(apr))), None)
            else:
                return apr

# Persist a higher-term step-down meta change; on storage failure, drop leadership without faking persistence.
# local
# !caps: !actors
def acr_raft__persist_stepdown(rt: AcrRaft__RaftNodeRt, st: AcrRaft__RaftNodeState, st1: AcrRaft__RaftNodeState) -> AcrRaft__RaftNodeRt:
    if al_num_eq(acr_raft__raftnodestate_term(st), acr_raft__raftnodestate_term(st1)):
        if al_eq(st, st1):
            return rt
        else:
            return acr_raft__raftnodert_with_st(rt, st1)
    else:
        pr = acr_raft__persist_meta(acr_raft__raftnodert_with_st(rt, st1))
        if al_truthy(tail(pr)):
            return head(pr)
        else:
            return acr_raft__raftnodert_with_store_seq(
                acr_raft__raftnodert_with_st(rt, acr_raft__become_follower(st)),
                acr_raft__raftnodert_store_seq(head(pr))
            )

# Reset election clocks on leader contact, avoiding allocations when nothing changed.
# local
def acr_raft__reset_leader_contact(rt: AcrRaft__RaftNodeRt, from_: int) -> AcrRaft__RaftNodeRt:
    if (al_num_eq(from_, acr_raft__raftnodert_leader_hint(rt)) and
        al_num_eq(acr_raft__raftnodert_idle(rt), 0) and
        al_num_eq(acr_raft__raftnodert_leader_idle(rt), 0)):
        return rt
    else:
        return acr_raft__set_st(rt, acr_raft__raftnodert_with_leader_hint(from_), acr_raft__raftnodert_with_idle(0), acr_raft__raftnodert_with_leader_idle(0))

# Only replies that make progress or back the cursor up may trigger another send.
# A duplicate/no-progress reply must not echo an outstanding batch indefinitely.
# local
def acr_raft__append_retry_p(old: AcrRaft__RaftNodeState, st: AcrRaft__RaftNodeState, peer: int, ok: bool) -> bool:
    last = acr_raft__raftnodestate_last_index(st)
    if al_truthy(ok):
        mi = al_map_get_or(acr_raft__raftnodestate_match_index(st), peer, 0)
        return (
            al_bool((mi < last)) and
            al_bool((mi > al_map_get_or(acr_raft__raftnodestate_match_index(old), peer, 0)))
        )
    else:
        default_next = al_wrap((last + 1))
        return al_bool((al_map_get_or(acr_raft__raftnodestate_next_index(st), peer, default_next) < al_map_get_or(acr_raft__raftnodestate_next_index(old), peer, default_next)))

# Share the exact same replication, retry and leader-contact logic across both reply formats.
# local
# !caps: !actors
def acr_raft__on_append_reply(rt: AcrRaft__RaftNodeRt, from_: int, term: int, ok: bool, idx: int, round: int) -> AcrRaft__RaftNodeRt:
    st = acr_raft__raftnodert_st(rt)
    st1 = acr_raft__append_reply_voters(st, from_, term, ok, idx, acr_raft__raftnodert_voters(rt))
    rt1 = acr_raft__persist_stepdown(rt, st, st1)
    st2 = acr_raft__raftnodert_st(rt1)
    if (al_num_eq(term, acr_raft__raftnodestate_term(st)) and
        al_eq(acr_raft__raftnodestate_role(st2), sym("leader"))):
        rt2 = acr_raft__note_ack(rt1, from_, round)
        if (((not al_truthy(ok)) or (idx < acr_raft__raftnodestate_last_index(st2))) and
            al_truthy(acr_raft__append_retry_p(st, st2, from_, ok))):
            acr_raft__rt_send(rt2, from_, acr_raft__replicate_rpc(rt2, from_, acr_raft__raftnodert_round(rt2)))
        else:
            True
        return rt2
    else:
        return rt1

# Handle one peer RPC or reply asynchronously, enforcing §4.2.3 leader-lease and durable persistence before reply.
# local
# !caps: !actors
def acr_raft__node_handle_rpc(rt: AcrRaft__RaftNodeRt, from_: int, rpc: AcrRaft__RaftRpc) -> AcrRaft__RaftNodeRt:
    st = acr_raft__raftnodert_st(rt)
    cur = acr_raft__raftnodestate_term(st)
    vs = acr_raft__raftnodert_voters(rt)
    match rpc:
        case AcrRaft__RpcVoteReq(term, last_index, last_term):
            if (acr_raft__raftnodert_leader_idle(rt) < rw.min_election_ticks_for(al_bool((not (acr_raft__raftnodert_store(rt) is None))))):
                return rt
            else:
                r = acr_raft__raft_request_vote(st, from_, term, last_term, last_index)
                st1 = head(r)
                need_m = (
                    al_bool((not al_num_eq(acr_raft__raftnodestate_term(st), acr_raft__raftnodestate_term(st1)))) or
                    al_bool((not al_equal(acr_raft__raftnodestate_voted_for(st), acr_raft__raftnodestate_voted_for(st1))))
                )
                pr = (
                    acr_raft__persist_meta(acr_raft__raftnodert_with_st(rt, st1))
                    if al_truthy(need_m)
                    else cons(acr_raft__raftnodert_with_st(rt, st1), True)
                )
                if (not al_truthy(tail(pr))):
                    return acr_raft__raftnodert_with_store_seq(rt, acr_raft__raftnodert_store_seq(head(pr)))
                else:
                    rt1 = head(pr)
                    acr_raft__rt_send(rt1, from_, AcrRaft__RpcVoteResp(acr_raft__raftnodestate_term(st1), tail(r)))
                    if al_truthy(tail(r)):
                        return acr_raft__raftnodert_with_idle(rt1, 0)
                    else:
                        return rt1
        case AcrRaft__RpcVoteResp(term, granted):
            r = acr_raft__raft_handle_vote_reply(st, term, granted)
            rt1 = acr_raft__persist_stepdown(rt, st, head(r))
            if (al_truthy(tail(r)) and
                al_eq(acr_raft__raftnodestate_role(acr_raft__raftnodert_st(rt1)), sym("candidate"))):
                return acr_raft__maybe_win(acr_raft__raftnodert_with_votes(rt1, map_put(acr_raft__raftnodert_votes(rt1), from_, True)))
            else:
                return rt1
        case AcrRaft__RpcAppendReq(term, prev_index, prev_term, entries, leader_commit, round):
            r = acr_raft__raft_append_entries(st, term, prev_index, prev_term, entries, leader_commit)
            st1 = head(r)
            ok = tail(r)
            match_idx = (
                al_wrap((prev_index + al_len(entries)))
                if al_truthy(ok)
                else acr_raft__raftnodestate_last_index(st1)
            )
            pr = acr_raft__persist_after_append(rt, st, st1, prev_index, entries, ok)
            if (not al_truthy(tail(pr))):
                return head(pr)
            else:
                rt1 = head(pr)
                acr_raft__send_append_reply(rt1, from_, ok, match_idx, round)
                if (term >= cur):
                    return acr_raft__reset_leader_contact(rt1, from_)
                else:
                    return rt1
        case AcrRaft__RpcAppendResp(term, success, match_idx, round):
            return acr_raft__on_append_reply(rt, from_, term, success, match_idx, round)
        case AcrRaft__RpcSnapReq(term, last_index, last_term, kv, snap_vs, round):
            r = acr_raft__raft_install_snapshot(st, term, last_index, last_term, kv)
            st1 = head(r)
            installed = (
                al_bool((acr_raft__raftnodestate_snapshot_index(st1) > acr_raft__raftnodestate_snapshot_index(st)))
                if al_truthy(tail(r))
                else None
            )
            svs1 = (snap_vs if al_truthy(installed) else acr_raft__raftnodert_snap_voters(rt))
            cfg = acr_raft__recompute_config(svs1, st1)
            rt0 = acr_raft__set_st(rt, acr_raft__raftnodert_with_st(st1), acr_raft__raftnodert_with_snap_voters(svs1), acr_raft__raftnodert_with_voters(head(cfg)), acr_raft__raftnodert_with_config_index(tail(cfg)), acr_raft__raftnodert_with_n(al_len(head(cfg))))
            pr = (acr_raft__persist_snap(rt0) if al_truthy(installed) else (acr_raft__persist_meta(rt0) if (not al_num_eq(acr_raft__raftnodestate_term(st), acr_raft__raftnodestate_term(st1))) else cons(rt0, True)))
            if (not al_truthy(tail(pr))):
                return acr_raft__raftnodert_with_store_seq(rt, acr_raft__raftnodert_store_seq(head(pr)))
            else:
                rt1 = head(pr)
                acr_raft__rt_send(rt1, from_, AcrRaft__RpcSnapResp(acr_raft__raftnodestate_term(st1), tail(r), last_index, round))
                if (term >= cur):
                    return acr_raft__reset_leader_contact(rt1, from_)
                else:
                    return rt1
        case AcrRaft__RpcSnapResp(term, success, last_index, round):
            st1 = acr_raft__snapshot_reply_voters(st, from_, term, success, last_index, vs)
            rt1 = acr_raft__persist_stepdown(rt, st, st1)
            st2 = acr_raft__raftnodert_st(rt1)
            current = (al_bool(al_num_eq(term, cur)) and al_eq(acr_raft__raftnodestate_role(st2), sym("leader")))
            if (not al_truthy(current)):
                return rt1
            else:
                rt2 = acr_raft__note_ack(rt1, from_, round)
                if (al_map_get_or(acr_raft__raftnodestate_match_index(st2), from_, 0) < acr_raft__raftnodestate_last_index(st2)):
                    acr_raft__rt_send(rt2, from_, acr_raft__replicate_rpc(rt2, from_, acr_raft__raftnodert_round(rt2)))
                else:
                    True
                return rt2

# Handle a Raft §6 single-server dynamic membership change ('cfg-add or 'cfg-rem) on the leader.
# local
# !caps: !actors
def acr_raft__handle_config_write(rt: AcrRaft__RaftNodeRt, reply_to: Pid[AcrRaft__RaftReplyMsg], ref: int, cmd: AcrRaft__RaftCommand) -> AcrRaft__RaftNodeRt:
    st = acr_raft__raftnodert_st(rt)
    tag = al_at(cmd, 0)
    nid = rs.parse_node_id(al_at(cmd, 1))
    vs = acr_raft__raftnodert_voters(rt)
    if ((acr_raft__raftnodert_config_index(rt) > acr_raft__raftnodestate_commit_index(st)) or
        (acr_raft__raftnodestate_last_index(st) >= 1152921504606846973) or
        (nid < 0) or
        (al_eq(tag, sym("cfg-add")) and al_truthy(rs.voters_has(vs, nid))) or
        (al_eq(tag, sym("cfg-rem")) and ((not al_truthy(rs.voters_has(vs, nid))) or (al_len(vs) <= 1)))):
        send(reply_to, AcrRaft__RaftReply(ref, AcrRaft__ResBool(None)))
        return rt
    else:
        st0 = acr_raft__raft_client_append(st, cmd)
        idx = acr_raft__raftnodestate_last_index(st0)
        st1 = (
            acr_raft__raftnodestate_with_match_index(
                acr_raft__raftnodestate_with_next_index(
                    st0,
                    map_put(acr_raft__raftnodestate_next_index(st0), nid, al_wrap((idx + 1)))
                ),
                map_put(acr_raft__raftnodestate_match_index(st0), nid, 0)
            )
            if al_eq(tag, sym("cfg-add"))
            else st0
        )
        vs1 = acr_raft__apply_cfg_cmd(vs, cmd)
        entry = acr_raft__raftnodestate_log(st1).get(idx)
        pw = acr_raft__make_raftpendwrite(acr_raft__raftnodestate_term(st1), reply_to, ref)
        rt1 = acr_raft__set_st(rt, acr_raft__raftnodert_with_st(st1), acr_raft__raftnodert_with_voters(vs1), acr_raft__raftnodert_with_config_index(idx), acr_raft__raftnodert_with_n(al_len(vs1)), acr_raft__raftnodert_with_pend_w(map_put(acr_raft__raftnodert_pend_w(rt), idx, pw)))
        _hb = (
            acr_raft__broadcast_append(rt, None)
            if (not (acr_raft__raftnodert_store(rt) is None))
            else True
        )
        mpr = acr_raft__persist_meta(rt1)
        apr = (acr_raft__persist_append(head(mpr), [entry]) if al_truthy(tail(mpr)) else mpr)
        if (not al_truthy(tail(apr))):
            send(reply_to, AcrRaft__RaftReply(ref, AcrRaft__ResBool(None)))
            return acr_raft__raftnodert_with_store_seq(rt, acr_raft__raftnodert_store_seq(head(apr)))
        else:
            rt2 = head(apr)
            send(acr_raft__raftnodert_router(rt2), AcrRaft__RouterVoters(vs1))
            acr_raft__broadcast_append(rt2, None)
            return rt2

# Accept a client write, membership change, or ReadIndex read on the leader, or redirect.
# local
# !caps: !actors
def acr_raft__node_handle_client(rt: AcrRaft__RaftNodeRt, reply_to: Pid[AcrRaft__RaftReplyMsg], ref: int, req: AcrRaft__RaftClientReq) -> AcrRaft__RaftNodeRt:
    st = acr_raft__raftnodert_st(rt)
    if (not al_eq(acr_raft__raftnodestate_role(st), sym("leader"))):
        send(reply_to, AcrRaft__RaftReply(ref, AcrRaft__ResNotLeader(acr_raft__raftnodert_leader_hint(rt))))
        return rt
    else:
        match req:
            case AcrRaft__ClientWrite(cmd):
                if (not al_truthy(acr_raft__raft_read_ready(st))):
                    send(reply_to, AcrRaft__RaftReply(ref, AcrRaft__ResNotReady()))
                    return rt
                elif (acr_raft__raftnodestate_last_index(st) >= 1152921504606846973):
                    send(reply_to, AcrRaft__RaftReply(ref, AcrRaft__ResBool(None)))
                    return rt
                elif al_truthy(acr_raft__config_cmd_p(cmd)):
                    return acr_raft__handle_config_write(rt, reply_to, ref, cmd)
                else:
                    st1 = acr_raft__raft_client_append(st, cmd)
                    idx = acr_raft__raftnodestate_last_index(st1)
                    entry = acr_raft__raftnodestate_log(st1).get(idx)
                    pw = acr_raft__make_raftpendwrite(acr_raft__raftnodestate_term(st1), reply_to, ref)
                    pr = acr_raft__persist_append(acr_raft__raftnodert_with_pend_w(
                        acr_raft__raftnodert_with_st(rt, st1),
                        map_put(acr_raft__raftnodert_pend_w(rt), idx, pw)
                    ), [entry])
                    if (not al_truthy(tail(pr))):
                        send(reply_to, AcrRaft__RaftReply(ref, AcrRaft__ResBool(None)))
                        return acr_raft__raftnodert_with_store_seq(rt, acr_raft__raftnodert_store_seq(head(pr)))
                    else:
                        rt1 = head(pr)
                        acr_raft__broadcast_append(rt1, True)
                        return rt1
            case AcrRaft__ClientRead(key):
                round = al_wrap((acr_raft__raftnodert_round(rt) + 1))
                pr = acr_raft__make_raftpendread(round, reply_to, ref, key)
                return acr_raft__leader_round(acr_raft__raftnodert_with_pend_r(rt, cons(pr, acr_raft__raftnodert_pend_r(rt))))

# Reply to pending writes whose indices were just applied, confirming only entries whose
# committed term matches the term in which the client's command was appended.
# local
# !caps: !actors
def acr_raft__answer_writes(rt: AcrRaft__RaftNodeRt, results: list[tuple[int, bool]]) -> AcrRaft__RaftNodeRt:
    if (results is None):
        return rt
    else:
        idx = head(head(results))
        ok = tail(head(results))
        pend = acr_raft__raftnodert_pend_w(rt)
        pw = pend.get(idx)
        if (pw is None):
            return acr_raft__answer_writes(rt, tail(results))
        else:
            send(
                acr_raft__raftpendwrite_reply_to(pw),
                (
                    cons(sym("raft-write-ok"), acr_raft__raftpendwrite_ref(pw))
                    if (al_truthy(ok) and
                        al_num_eq(acr_raft__raft_term_at(acr_raft__raftnodert_st(rt), idx), acr_raft__raftpendwrite_term(pw)))
                    else AcrRaft__RaftReply(acr_raft__raftpendwrite_ref(pw), AcrRaft__ResBool(None))
                )
            )
            return acr_raft__answer_writes(acr_raft__raftnodert_with_pend_w(rt, map_del(pend, idx)), tail(results))

# Report every pending write in keys as not acknowledged (leadership lost or replica crashed).
# local
# !caps: !actors
def acr_raft__fail_writes(keys: list[int], pend: dict[int, AcrRaft__RaftPendWrite]) -> bool:
    if (keys is None):
        return True
    else:
        pw = pend.get(head(keys))
        send(
            acr_raft__raftpendwrite_reply_to(pw),
            AcrRaft__RaftReply(acr_raft__raftpendwrite_ref(pw), AcrRaft__ResBool(None))
        )
        return acr_raft__fail_writes(tail(keys), pend)

# Report every pending read as unavailable after leadership loss.
# local
# !caps: !actors
def acr_raft__fail_reads(reads: list[AcrRaft__RaftPendRead]) -> bool:
    if (reads is None):
        return True
    else:
        pr = head(reads)
        send(
            acr_raft__raftpendread_reply_to(pr),
            AcrRaft__RaftReply(acr_raft__raftpendread_ref(pr), AcrRaft__ResVal(None))
        )
        return acr_raft__fail_reads(tail(reads))

# Count voters in vs (self included if in vs) that acknowledged a heartbeat round >= round.
# local
def acr_raft__count_acked_voters(vs: list[int], self_id: int, acked: dict[int, int], round: int, acc: int) -> int:
    if (vs is None):
        return acc
    else:
        id = head(vs)
        return acr_raft__count_acked_voters(tail(vs), self_id, acked, round, (
            al_wrap((acc + 1))
            if (al_num_eq(id, self_id) or (al_map_get_or(acked, id, 0) >= round))
            else acc
        ))

# Serve every pending read whose heartbeat round reached a quorum once the ReadIndex gate holds.
# local
# !caps: !actors
def acr_raft__answer_reads(rt: AcrRaft__RaftNodeRt, reads: list[AcrRaft__RaftPendRead], keep: list[AcrRaft__RaftPendRead]) -> AcrRaft__RaftNodeRt:
    if (reads is None):
        return acr_raft__raftnodert_with_pend_r(rt, keep)
    else:
        pr = head(reads)
        st = acr_raft__raftnodert_st(rt)
        vs = acr_raft__raftnodert_voters(rt)
        ready = (
            acr_raft__raft_majority(acr_raft__count_acked_voters(vs, acr_raft__raftnodestate_id(st), acr_raft__raftnodert_acked(rt), acr_raft__raftpendread_round(pr), 0), al_len(vs))
            if al_truthy(acr_raft__raft_read_ready(st))
            else None
        )
        if al_truthy(ready):
            kv = acr_raft__raftnodestate_kv(st)
            key = acr_raft__raftpendread_key(pr)
            send(
                acr_raft__raftpendread_reply_to(pr),
                AcrRaft__RaftReply(
                    acr_raft__raftpendread_ref(pr),
                    AcrRaft__ResVal((kv.get(key) if (key in kv) else None))
                )
            )
            return acr_raft__answer_reads(rt, tail(reads), keep)
        else:
            return acr_raft__answer_reads(rt, tail(reads), cons(pr, keep))

# Announce a term or role change to the router's discovery table.
# local
# !caps: !actors
def acr_raft__announce(rt: AcrRaft__RaftNodeRt) -> bool:
    st = acr_raft__raftnodert_st(rt)
    send(
        acr_raft__raftnodert_router(rt),
        AcrRaft__RouterRole(
            acr_raft__raftnodestate_id(st),
            acr_raft__raftnodestate_term(st),
            acr_raft__raftnodestate_role(st)
        )
    )
    return True

# Compact applied log entries into a snapshot, updating snap-voters and persisting durably; returns (cons rt ok).
# local
# !caps: !actors
def acr_raft__node_compact_now(rt: AcrRaft__RaftNodeRt) -> tuple[AcrRaft__RaftNodeRt, bool]:
    st0 = acr_raft__raftnodert_st(rt)
    old_snap = acr_raft__raftnodestate_snapshot_index(st0)
    st1 = acr_raft__raft_compact_log(st0)
    new_snap = acr_raft__raftnodestate_snapshot_index(st1)
    if (new_snap <= old_snap):
        return cons(rt, al_bool((old_snap > 0)))
    else:
        prefix = acr_raft__log_range(acr_raft__raftnodestate_log(st0), al_wrap((old_snap + 1)), new_snap, None)
        svs1 = head(acr_raft__replay_config(prefix, acr_raft__raftnodert_snap_voters(rt), 0))
        rt1 = acr_raft__raftnodert_with_snap_voters(acr_raft__raftnodert_with_st(rt, st1), svs1)
        rt2 = (
            acr_raft__raftnodert_with_config_index(rt1, 0)
            if (acr_raft__raftnodert_config_index(rt1) <= new_snap)
            else rt1
        )
        pr = acr_raft__persist_snap(rt2)
        if al_truthy(tail(pr)):
            return pr
        else:
            return cons(acr_raft__raftnodert_with_store_seq(rt, acr_raft__raftnodert_store_seq(head(pr))), None)

# After each event: commit (for 1-voter clusters), apply commits, step down on self-removal,
# answer/fail pending calls, auto-compact, and announce term/role changes.
# local
# !caps: !actors
def acr_raft__node_progress(old: AcrRaft__RaftNodeState, rt: AcrRaft__RaftNodeRt) -> AcrRaft__RaftNodeRt:
    st0 = acr_raft__raftnodert_st(rt)
    vs = acr_raft__raftnodert_voters(rt)
    st = (
        acr_raft__advance_commit_voters(st0, vs, acr_raft__raftnodestate_last_index(st0))
        if (al_num_eq(al_len(vs), 1) and al_truthy(rs.voters_has(vs, acr_raft__raftnodestate_id(st0))))
        else st0
    )
    rt1 = ((
        lambda ap:
            acr_raft__answer_writes(acr_raft__raftnodert_with_st(rt, head(ap)), tail(ap))
    )(acr_raft__apply_collect(st, al_bool((al_len(acr_raft__raftnodert_pend_w(rt)) > 0)), None)) if (acr_raft__raftnodestate_commit_index(st) > acr_raft__raftnodestate_last_applied(st)) else (rt if al_eq(st, st0) else acr_raft__raftnodert_with_st(rt, st)))
    st1 = acr_raft__raftnodert_st(rt1)
    self_removed = (
        al_eq(acr_raft__raftnodestate_role(st1), sym("leader")) and
        (
            al_bool((not al_truthy(rs.voters_has(acr_raft__raftnodert_voters(rt1), acr_raft__raftnodestate_id(st1))))) and
            al_bool((acr_raft__raftnodestate_commit_index(st1) >= acr_raft__raftnodert_config_index(rt1)))
        )
    )
    rt1b = (
        acr_raft__raftnodert_with_st(rt1, acr_raft__raftnodestate_with_role(st1, sym("follower")))
        if al_truthy(self_removed)
        else rt1
    )
    leader = al_eq(acr_raft__raftnodestate_role(acr_raft__raftnodert_st(rt1b)), sym("leader"))
    rt2 = ((
        rt1b
        if (acr_raft__raftnodert_pend_r(rt1b) is None)
        else acr_raft__answer_reads(rt1b, acr_raft__raftnodert_pend_r(rt1b), None)
    ) if al_truthy(leader) else (rt1b if (al_num_eq(al_len(acr_raft__raftnodert_pend_w(rt1b)), 0) and
        (acr_raft__raftnodert_pend_r(rt1b) is None)) else (acr_raft__fail_writes(map_keys(acr_raft__raftnodert_pend_w(rt1b)), acr_raft__raftnodert_pend_w(rt1b)), acr_raft__fail_reads(acr_raft__raftnodert_pend_r(rt1b)), acr_raft__raftnodert_with_pend_r(acr_raft__raftnodert_with_pend_w(rt1b, {}), None))[-1]))
    st2 = acr_raft__raftnodert_st(rt2)
    rt3 = (
        head(acr_raft__node_compact_now(rt2))
        if (al_wrap((acr_raft__raftnodestate_last_applied(st2) - acr_raft__raftnodestate_snapshot_index(st2))) >= rw.compact_threshold())
        else rt2
    )
    if ((not al_num_eq(acr_raft__raftnodestate_term(old), acr_raft__raftnodestate_term(st2))) or
        (not al_eq(acr_raft__raftnodestate_role(old), acr_raft__raftnodestate_role(st2)))):
        acr_raft__announce(rt3)
    else:
        True
    return rt3

# Crash: drop volatile state, close WAL fd if persistent, and announce follower/down.
# local
# !caps: !actors
def acr_raft__node_crash(rt: AcrRaft__RaftNodeRt) -> AcrRaft__RaftNodeRt:
    st = acr_raft__raftnodert_st(rt)
    st1 = acr_raft__raftnodestate_with_alive(acr_raft__raftnodestate_with_role(st, sym("follower")), None)
    rt1 = acr_raft__persist_close(acr_raft__raftnodert_with_down(
        acr_raft__raftnodert_with_pend_r(
            acr_raft__raftnodert_with_pend_w(
                acr_raft__raftnodert_with_votes(acr_raft__raftnodert_with_st(rt, st1), {}),
                {}
            ),
            None
        ),
        True
    ))
    acr_raft__announce(rt1)
    return rt1

# Restart: replay from disk WAL+snapshot if persistent (or recover in-memory persistent fields).
# Returns (cons updated-rt ok); ok is nil if disk replay failed due to corruption.
# local
# !caps: !actors
def acr_raft__node_restart(rt: AcrRaft__RaftNodeRt) -> tuple[AcrRaft__RaftNodeRt, bool]:
    if (not (acr_raft__raftnodert_store(rt) is None)):
        rr = acr_raft__persist_recover(rt)
        if (not al_truthy(tail(rr))):
            return cons(head(rr), None)
        else:
            rt1 = acr_raft__set_st(head(rr), acr_raft__raftnodert_with_down(None), acr_raft__raftnodert_with_acked({}), acr_raft__raftnodert_with_leader_hint(-1), acr_raft__raftnodert_with_idle(0), acr_raft__raftnodert_with_leader_idle(rw.min_election_ticks_for(True)))
            acr_raft__announce(rt1)
            return cons(rt1, True)
    else:
        st = acr_raft__raftnodert_st(rt)
        snap = acr_raft__raftnodestate_snapshot_index(st)
        st1 = acr_raft__make_raftnodestate(
            acr_raft__raftnodestate_id(st),
            acr_raft__raftnodestate_term(st),
            sym("follower"),
            acr_raft__raftnodestate_voted_for(st),
            acr_raft__raftnodestate_log(st),
            acr_raft__raftnodestate_last_index(st),
            acr_raft__raftnodestate_last_term(st),
            snap,
            snap,
            snap,
            acr_raft__raftnodestate_snapshot_term(st),
            acr_raft__raftnodestate_snapshot_kv(st),
            acr_raft__raftnodestate_snapshot_kv(st),
            {},
            {},
            True
        )
        rt1 = acr_raft__set_st(rt, acr_raft__raftnodert_with_st(st1), acr_raft__raftnodert_with_down(None), acr_raft__raftnodert_with_acked({}), acr_raft__raftnodert_with_leader_hint(-1), acr_raft__raftnodert_with_idle(0), acr_raft__raftnodert_with_leader_idle(rw.min_election_ticks()))
        acr_raft__announce(rt1)
        return cons(rt1, True)

# Logical clock tick: leaders heartbeat; voters count ticks and elect; removed nodes stay silent.
# local
# !caps: !actors
def acr_raft__node_tick(rt: AcrRaft__RaftNodeRt) -> AcrRaft__RaftNodeRt:
    st = acr_raft__raftnodert_st(rt)
    vs = acr_raft__raftnodert_voters(rt)
    idle = al_wrap((acr_raft__raftnodert_idle(rt) + 1))
    lidle0 = acr_raft__raftnodert_leader_idle(rt)
    lidle = (al_wrap((lidle0 + 1)) if (lidle0 < 100) else 100)
    __xar_case_k = acr_raft__raftnodestate_role(st)
    if al_equal(__xar_case_k, sym("leader")):
        rt0 = acr_raft__raftnodert_with_leader_idle(
            rt,
            (
                0
                if (al_num_eq(al_len(vs), 1) and al_truthy(rs.voters_has(vs, acr_raft__raftnodestate_id(st))))
                else lidle
            )
        )
        return acr_raft__leader_round(rt0)
    elif al_equal(__xar_case_k, sym("follower")) or al_equal(__xar_case_k, sym("candidate")):
        rt0 = acr_raft__raftnodert_with_leader_idle(rt, lidle)
        if (not al_truthy(rs.voters_has(vs, acr_raft__raftnodestate_id(st)))):
            return rt0
        elif (idle >= acr_raft__election_ticks(st, al_len(vs), al_bool((not (acr_raft__raftnodert_store(rt) is None))))):
            return acr_raft__start_election(acr_raft__raftnodert_with_idle(rt0, 0))
        else:
            return acr_raft__raftnodert_with_idle(rt0, idle)
    else:
        return None

# Stop the private ticker actor, if one was started.
# local
# !caps: !actors
def acr_raft__stop_ticker(rt: AcrRaft__RaftNodeRt) -> str:
    tk = acr_raft__raftnodert_ticker(rt)
    if (tk is None):
        return sym("stopped")
    else:
        send(tk, AcrRaft__TickStop())
        return sym("stopped")

# Private ticker actor: sends one NodeTick per period until told to stop.
# local
# !caps: !actors
def acr_raft__tick_loop(node: Pid[AcrRaft__RaftNodeMsg]) -> str:
    __xar_msg = recv_timeout(rw.tick_ms())  # recv-match
    if __xar_msg is None:
        send(node, AcrRaft__NodeTick())
        return acr_raft__tick_loop(node)
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrRaft__TickStop():
                return sym("stopped")

# Crashed replica loop: no timers; drops RPCs and client calls until restarted or stopped.
# local
# !caps: !actors
def acr_raft__node_down_loop(rt: AcrRaft__RaftNodeRt) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrRaft__NodeRestart(reply_to, ref_2):
            rr = acr_raft__node_restart(rt)
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(tail(rr))))
            if al_truthy(tail(rr)):
                return acr_raft__node_loop(head(rr))
            else:
                return acr_raft__node_down_loop(head(rr))
        case AcrRaft__NodeInspect(reply_to, ref_2):
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResState(acr_raft__raftnodert_st(rt))))
            return acr_raft__node_down_loop(rt)
        case AcrRaft__NodeVoters(reply_to, ref_2):
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResVoters(acr_raft__raftnodert_voters(rt))))
            return acr_raft__node_down_loop(rt)
        case AcrRaft__NodeCompact(reply_to, ref_2):
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(None)))
            return acr_raft__node_down_loop(rt)
        case AcrRaft__NodeRpc(_, _):
            return acr_raft__node_down_loop(rt)
        case [_, *_]:
            return acr_raft__node_down_loop(rt)
        case AcrRaft__NodeClient(_, _, _):
            return acr_raft__node_down_loop(rt)
        case AcrRaft__NodeStoreDone(_, _):
            return acr_raft__node_down_loop(rt)
        case AcrRaft__NodeTick():
            return acr_raft__node_down_loop(rt)
        case AcrRaft__NodeCrash(reply_to, ref_2):
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(True)))
            return acr_raft__node_down_loop(rt)
        case AcrRaft__NodeStop():
            return acr_raft__stop_ticker(rt)

# Autonomous replica actor loop handling RPCs, client calls, timers, and fault injection.
# local
# !caps: !actors
def acr_raft__node_loop(rt: AcrRaft__RaftNodeRt) -> str:
    old = acr_raft__raftnodert_st(rt)
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrRaft__NodeRpc(from_, rpc):
            return acr_raft__node_loop(acr_raft__node_progress(old, acr_raft__node_handle_rpc(rt, from_, rpc)))
        case [a, *b]:
            b = b or None
            if (al_truthy(fixnump(a)) and
                al_truthy(fixnump(b)) and
                al_num_eq(rw.packed_to(a), acr_raft__raftnodestate_id(old))):
                return acr_raft__node_loop(acr_raft__node_progress(old, acr_raft__on_append_reply(rt, rw.packed_from(a), rw.packed_term(a), rw.packed_ok(a), rw.packed_match(b), rw.packed_round(b))))
            else:
                return acr_raft__node_loop(rt)
        case AcrRaft__NodeClient(reply_to, ref_2, req):
            return acr_raft__node_loop(acr_raft__node_progress(old, acr_raft__node_handle_client(rt, reply_to, ref_2, req)))
        case AcrRaft__NodeInspect(reply_to, ref_2):
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResState(acr_raft__raftnodert_st(rt))))
            return acr_raft__node_loop(rt)
        case AcrRaft__NodeVoters(reply_to, ref_2):
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResVoters(acr_raft__raftnodert_voters(rt))))
            return acr_raft__node_loop(rt)
        case AcrRaft__NodeCompact(reply_to, ref_2):
            cr = acr_raft__node_compact_now(rt)
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(tail(cr))))
            return acr_raft__node_loop(head(cr))
        case AcrRaft__NodeCrash(reply_to, ref_2):
            rt1 = acr_raft__node_crash(rt)
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(True)))
            return acr_raft__node_down_loop(rt1)
        case AcrRaft__NodeRestart(reply_to, ref_2):
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(True)))
            return acr_raft__node_loop(rt)
        case AcrRaft__NodeStoreDone(_, _):
            return acr_raft__node_loop(rt)
        case AcrRaft__NodeTick():
            return acr_raft__node_loop(acr_raft__node_progress(old, acr_raft__node_tick(rt)))
        case AcrRaft__NodeStop():
            acr_raft__persist_close(rt)
            return acr_raft__stop_ticker(rt)

# Replica actor entry: recover from disk if persistent, start ticker, then enter event loop.
# local
# !caps: !actors
def acr_raft__node_start(rt: AcrRaft__RaftNodeRt) -> str:
    rr = acr_raft__persist_recover(rt)
    rt1 = acr_raft__raftnodert_with_ticker(head(rr), spawn(acr_raft__tick_loop, [self()]))
    if al_truthy(tail(rr)):
        acr_raft__announce(rt1)
        return acr_raft__node_loop(rt1)
    else:
        return acr_raft__node_down_loop(acr_raft__raftnodert_with_down(rt1, True))

# Spawn one replica actor bound to router with immutable initial config vs and optional storage.
# local
# !caps: !actors
def acr_raft__spawn_one_node(id: int, vs: list[int], router: Pid[AcrRaft__RaftRouterMsg], store: Pid[rs.Raftstoremsg] | None) -> Pid:
    rt = acr_raft__make_raftnodert(
        acr_raft__initial_state(id),
        al_len(vs),
        router,
        {},
        -1,
        0,
        {},
        {},
        None,
        None,
        0,
        rw.min_election_ticks_for(al_bool((not (store is None)))),
        None,
        vs,
        vs,
        0,
        store,
        0
    )
    result = spawn(acr_raft__node_start, [rt])
    assert (al_truthy(acr_raft__raftnodecontrol) or al_truthy(rw.packedappend)), "ensures"
    return result

# Spawn every initial replica actor bound to the router and return the id -> pid map.
# local
# !caps: !actors
def acr_raft__spawn_nodes(id: int, n: int, vs: list[int], router: Pid[AcrRaft__RaftRouterMsg], store: Pid[rs.Raftstoremsg] | None, nodes: dict[int, Pid[AcrRaft__RaftNodeMsg]]) -> dict[int, Pid[AcrRaft__RaftNodeMsg]]:
    if (id >= n):
        return nodes
    else:
        return acr_raft__spawn_nodes(al_wrap((id + 1)), n, vs, router, store, map_put(nodes, id, acr_raft__spawn_one_node(id, vs, router, store)))

# Return true when node id exists in the router and is currently alive.
# local
def acr_raft__router_alive_p(rs: AcrRaft__RaftRouterSt, id: int) -> bool:
    return (
        al_bool((id in acr_raft__raftrouterst_nodes(rs)))
        if al_truthy(acr_raft__raftrouterst_alive(rs).get(id))
        else None
    )

# Find the destination of a live link; an empty group map means the cluster is not partitioned.
# local
def acr_raft__router_destination(rs: AcrRaft__RaftRouterSt, a: int, b: int) -> Pid[AcrRaft__RaftNodeMsg] | None:
    if (al_truthy(acr_raft__router_alive_p(rs, a)) and
        al_truthy(acr_raft__raftrouterst_alive(rs).get(b)) and
        al_truthy((
            lambda groups:
                (
                    al_bool(al_num_eq(al_len(groups), 0)) or
                    al_bool(al_num_eq(rw.node_group(groups, a), rw.node_group(groups, b)))
                )
        )(acr_raft__raftrouterst_groups(rs)))):
        return acr_raft__raftrouterst_nodes(rs).get(b)
    else:
        return None

# Count live voters in vs carrying one partition label.
# local
def acr_raft__live_in_group_voters(rs: AcrRaft__RaftRouterSt, vs: list[int], group: int, acc: int) -> int:
    if (vs is None):
        return acc
    else:
        id = head(vs)
        return acr_raft__live_in_group_voters(rs, tail(vs), group, (
            al_wrap((acc + 1))
            if (al_truthy(acr_raft__router_alive_p(rs, id)) and
                al_num_eq(rw.node_group(acr_raft__raftrouterst_groups(rs), id), group))
            else acc
        ))

# Discovery: the highest-term live self-announced leader in voters whose component holds a majority.
# local
def acr_raft__router_best_leader_voters(rs: AcrRaft__RaftRouterSt, vs: list[int], best: int, best_term: int) -> int:
    if (vs is None):
        return best
    else:
        id = head(vs)
        term = al_map_get_or(acr_raft__raftrouterst_terms(rs), id, 0)
        if (al_truthy(acr_raft__router_alive_p(rs, id)) and
            al_eq(al_map_get_or(acr_raft__raftrouterst_roles(rs), id, sym("follower")), sym("leader")) and
            al_truthy(acr_raft__raft_majority(acr_raft__live_in_group_voters(rs, acr_raft__raftrouterst_voters(rs), rw.node_group(acr_raft__raftrouterst_groups(rs), id), 0), al_len(acr_raft__raftrouterst_voters(rs)))) and
            (term > best_term)):
            return acr_raft__router_best_leader_voters(rs, tail(vs), id, term)
        else:
            return acr_raft__router_best_leader_voters(rs, tail(vs), best, best_term)

# Recompute and cache the discovered majority-backed leader id after topology/role/voter changes.
# local
def acr_raft__router_refresh_leader(rs: AcrRaft__RaftRouterSt) -> AcrRaft__RaftRouterSt:
    return acr_raft__raftrouterst_with_cached_leader(
        rs,
        acr_raft__router_best_leader_voters(rs, acr_raft__raftrouterst_voters(rs), -1, -1)
    )

# Send an RPC on a link already checked by the router.
# local
# !caps: !actors
def acr_raft__deliver_rpc(p: Pid[AcrRaft__RaftNodeMsg], from_: int, rpc: AcrRaft__RaftTransport) -> bool:
    match rpc:
        case AcrRaft__TransportPacked(packed):
            send(p, packed)
        case AcrRaft__TransportRpc(full):
            send(p, AcrRaft__NodeRpc(from_, full))
    return True

# Deliver one RPC to a node when the link is currently up.
# local
# !caps: !actors
def acr_raft__router_deliver(rs: AcrRaft__RaftRouterSt, from_: int, to: int, rpc: AcrRaft__RaftTransport) -> bool:
    p = acr_raft__router_destination(rs, from_, to)
    if (p is None):
        return None
    else:
        return acr_raft__deliver_rpc(p, from_, rpc)

# Release a message held back for reordering (it is now delivered after a later message).
# local
# !caps: !actors
def acr_raft__release_held(rs: AcrRaft__RaftRouterSt) -> AcrRaft__RaftRouterSt:
    held = acr_raft__raftrouterst_held(rs)
    if (held is None):
        return rs
    else:
        acr_raft__router_deliver(rs, acr_raft__raftrouterst_held_from(rs), acr_raft__raftrouterst_held_to(rs), held)
        return acr_raft__raftrouterst_with_held(rs, None)

# Forward one peer RPC, applying partitions, liveness, and deterministic drop/dup/reorder chaos.
# Fast-paths the common zero-chaos case without modulo arithmetic or HAMT stat updates.
# local
# !caps: !actors
def acr_raft__router_forward(rs: AcrRaft__RaftRouterSt, from_: int, to: int, rpc: AcrRaft__RaftTransport) -> AcrRaft__RaftRouterSt:
    p = acr_raft__router_destination(rs, from_, to)
    if (p is None):
        return acr_raft__raftrouterst_with_stat_drop(rs, al_wrap((acr_raft__raftrouterst_stat_drop(rs) + 1)))
    elif (al_num_eq(acr_raft__raftrouterst_drop_every(rs), 0) and
        al_num_eq(acr_raft__raftrouterst_dup_every(rs), 0) and
        al_num_eq(acr_raft__raftrouterst_reorder_every(rs), 0) and
        (acr_raft__raftrouterst_held(rs) is None)):
        acr_raft__deliver_rpc(p, from_, rpc)
        return acr_raft__raftrouterst_with_stat_fwd(rs, al_wrap((acr_raft__raftrouterst_stat_fwd(rs) + 1)))
    else:
        fwd = al_wrap((acr_raft__raftrouterst_stat_fwd(rs) + 1))
        offset = acr_raft__raftrouterst_counter_offset(rs)
        c = al_wrap((offset + fwd))
        if al_truthy(rw.chaos_hit(acr_raft__raftrouterst_drop_every(rs), c)):
            return acr_raft__set_st(rs, acr_raft__raftrouterst_with_counter_offset(al_wrap((offset + 1))), acr_raft__raftrouterst_with_stat_drop(al_wrap((acr_raft__raftrouterst_stat_drop(rs) + 1))))
        elif al_truthy(rw.chaos_hit(acr_raft__raftrouterst_dup_every(rs), c)):
            acr_raft__router_deliver(rs, from_, to, rpc)
            acr_raft__router_deliver(rs, from_, to, rpc)
            return acr_raft__release_held(acr_raft__set_st(rs, acr_raft__raftrouterst_with_stat_fwd(fwd), acr_raft__raftrouterst_with_stat_dup(al_wrap((acr_raft__raftrouterst_stat_dup(rs) + 1)))))
        elif (al_truthy(rw.chaos_hit(acr_raft__raftrouterst_reorder_every(rs), c)) and
            (acr_raft__raftrouterst_held(rs) is None)):
            return acr_raft__set_st(rs, acr_raft__raftrouterst_with_counter_offset(al_wrap((offset + 1))), acr_raft__raftrouterst_with_stat_reord(al_wrap((acr_raft__raftrouterst_stat_reord(rs) + 1))), acr_raft__raftrouterst_with_held_from(from_), acr_raft__raftrouterst_with_held_to(to), acr_raft__raftrouterst_with_held(rpc))
        else:
            acr_raft__router_deliver(rs, from_, to, rpc)
            return acr_raft__release_held(acr_raft__raftrouterst_with_stat_fwd(rs, fwd))

# Replace each listed known node's partition label.
# local
def acr_raft__label_group(ids: list[int], label: int, groups: dict[int, int], nodes: dict[int, Pid[AcrRaft__RaftNodeMsg]]) -> dict[int, int]:
    if (ids is None):
        return groups
    else:
        id = head(ids)
        return acr_raft__label_group(tail(ids), label, (map_put(groups, id, label) if (id in nodes) else groups), nodes)

# Stop every replica actor in an id list.
# local
# !caps: !actors
def acr_raft__stop_nodes(ids: list[int], nodes: dict[int, Pid[AcrRaft__RaftNodeMsg]]) -> bool:
    if (ids is None):
        return True
    else:
        send(nodes.get(head(ids)), AcrRaft__NodeStop())
        return acr_raft__stop_nodes(tail(ids), nodes)

# Forward a request to a node actor, or reply with the fallback result when it is absent.
# local
# !caps: !actors
def acr_raft__router_to_node(rs: AcrRaft__RaftRouterSt, id: int, msg: AcrRaft__RaftNodeMsg, reply_to: Pid[AcrRaft__RaftReplyMsg], ref: int, fallback: AcrRaft__RaftResult) -> bool:
    if (id in acr_raft__raftrouterst_nodes(rs)):
        send(acr_raft__raftrouterst_nodes(rs).get(id), msg)
    else:
        send(reply_to, AcrRaft__RaftReply(ref, fallback))
    return True

# Spawn a new dynamic replica node id inside the router using immutable init-voters as its base config.
# local
# !caps: !actors
def acr_raft__router_spawn_node(rs: AcrRaft__RaftRouterSt, id: int) -> AcrRaft__RaftRouterSt:
    if ((id < 0) or (id in acr_raft__raftrouterst_nodes(rs))):
        return rs
    else:
        p = acr_raft__spawn_one_node(id, acr_raft__raftrouterst_init_voters(rs), self(), acr_raft__raftrouterst_store(rs))
        return acr_raft__set_st(rs, acr_raft__raftrouterst_with_nodes(map_put(acr_raft__raftrouterst_nodes(rs), id, p)), acr_raft__raftrouterst_with_alive(map_put(acr_raft__raftrouterst_alive(rs), id, True)))

# Shut down the cluster's storage actor if one is attached.
# local
# !caps: !actors
def acr_raft__shutdown_store(store: Pid[rs.Raftstoremsg] | None) -> bool:
    if (store is None):
        return True
    else:
        spawn(acr_raft__proxy_shutdown, [store, self(), 1])
        __xar_msg = recv_timeout(5000)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrRaft__RouterStoreDone(_, ok):
                    return ok

# Transport router loop: blocks without timers, forwarding peer RPCs and serving controls.
# local
# !caps: !actors
def acr_raft__router_loop(rs: AcrRaft__RaftRouterSt) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrRaft__RouterRpc(from_, to, rpc):
            return acr_raft__router_loop(acr_raft__router_forward(rs, from_, to, AcrRaft__TransportRpc(rpc)))
        case [a, *b]:
            b = b or None
            if (al_truthy(fixnump(a)) and al_truthy(fixnump(b))):
                return acr_raft__router_loop(acr_raft__router_forward(rs, rw.packed_from(a), rw.packed_to(a), AcrRaft__TransportPacked(cons(a, b))))
            else:
                return acr_raft__router_loop(rs)
        case AcrRaft__RouterRole(id, term, role):
            return acr_raft__router_loop(acr_raft__router_refresh_leader(acr_raft__raftrouterst_with_roles(
                acr_raft__raftrouterst_with_terms(rs, map_put(acr_raft__raftrouterst_terms(rs), id, term)),
                map_put(acr_raft__raftrouterst_roles(rs), id, role)
            )))
        case AcrRaft__RouterVoters(vs):
            return acr_raft__router_loop(acr_raft__router_refresh_leader(acr_raft__raftrouterst_with_voters(rs, vs)))
        case AcrRaft__RouterAttach(nodes):
            return acr_raft__router_loop(acr_raft__raftrouterst_with_nodes(rs, nodes))
        case AcrRaft__RouterNewRef(reply_to):
            send(reply_to, AcrRaft__RaftRefReply(acr_raft__raftrouterst_next_ref(rs)))
            return acr_raft__router_loop(acr_raft__raftrouterst_with_next_ref(rs, al_wrap((acr_raft__raftrouterst_next_ref(rs) + 1))))
        case AcrRaft__RouterClient(reply_to, ref_2, target, req):
            tgt = (target if (target >= 0) else acr_raft__raftrouterst_cached_leader(rs))
            if al_truthy(acr_raft__router_alive_p(rs, tgt)):
                acr_raft__router_to_node(rs, tgt, AcrRaft__NodeClient(reply_to, ref_2, req), reply_to, ref_2, AcrRaft__ResNotLeader(-1))
            else:
                send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResNotLeader(-1)))
                True
            return acr_raft__router_loop(rs)
        case AcrRaft__RouterInspect(reply_to, ref_2, id):
            acr_raft__router_to_node(rs, id, AcrRaft__NodeInspect(reply_to, ref_2), reply_to, ref_2, AcrRaft__ResState(None))
            return acr_raft__router_loop(rs)
        case AcrRaft__RouterNodeVoters(reply_to, ref_2, id):
            acr_raft__router_to_node(rs, id, AcrRaft__NodeVoters(reply_to, ref_2), reply_to, ref_2, AcrRaft__ResVoters(None))
            return acr_raft__router_loop(rs)
        case AcrRaft__RouterGetVoters(reply_to, ref_2):
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResVoters(acr_raft__raftrouterst_voters(rs))))
            return acr_raft__router_loop(rs)
        case AcrRaft__RouterSpawnNode(reply_to, ref_2, id):
            rs1 = acr_raft__router_spawn_node(rs, id)
            send(
                reply_to,
                AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(al_bool((id in acr_raft__raftrouterst_nodes(rs1)))))
            )
            return acr_raft__router_loop(rs1)
        case AcrRaft__RouterLeader(reply_to, ref_2):
            send(
                reply_to,
                AcrRaft__RaftReply(ref_2, AcrRaft__ResLeader(acr_raft__raftrouterst_cached_leader(rs)))
            )
            return acr_raft__router_loop(rs)
        case AcrRaft__RouterPartition(reply_to, ref_2, a, b):
            nodes = acr_raft__raftrouterst_nodes(rs)
            g = acr_raft__label_group(b, 1, acr_raft__label_group(a, 0, rw.fill_groups_ids(map_keys(nodes), 2, {}), nodes), nodes)
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(True)))
            return acr_raft__router_loop(acr_raft__router_refresh_leader(acr_raft__raftrouterst_with_groups(rs, g)))
        case AcrRaft__RouterHeal(reply_to, ref_2):
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(True)))
            return acr_raft__router_loop(acr_raft__router_refresh_leader(acr_raft__raftrouterst_with_groups(rs, {})))
        case AcrRaft__RouterAlive(reply_to, ref_2, id, alive):
            if (id in acr_raft__raftrouterst_nodes(rs)):
                rs1 = acr_raft__router_refresh_leader(acr_raft__raftrouterst_with_alive(rs, map_put(acr_raft__raftrouterst_alive(rs), id, alive)))
                send(
                    acr_raft__raftrouterst_nodes(rs1).get(id),
                    (
                        AcrRaft__NodeRestart(reply_to, ref_2)
                        if al_truthy(alive)
                        else AcrRaft__NodeCrash(reply_to, ref_2)
                    )
                )
                return acr_raft__router_loop(rs1)
            else:
                send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(None)))
                return acr_raft__router_loop(rs)
        case AcrRaft__RouterSnapshot(reply_to, ref_2):
            lid = acr_raft__raftrouterst_cached_leader(rs)
            acr_raft__router_to_node(rs, lid, AcrRaft__NodeCompact(reply_to, ref_2), reply_to, ref_2, AcrRaft__ResBool(None))
            return acr_raft__router_loop(rs)
        case AcrRaft__RouterChaos(reply_to, ref_2, drop_every, dup_every, reorder_every):
            rs1 = acr_raft__set_st(rs, acr_raft__raftrouterst_with_drop_every(drop_every), acr_raft__raftrouterst_with_dup_every(dup_every), acr_raft__raftrouterst_with_reorder_every(reorder_every))
            rs2 = (rs1 if (reorder_every > 0) else acr_raft__release_held(rs1))
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(True)))
            return acr_raft__router_loop(rs2)
        case AcrRaft__RouterStats(reply_to, ref_2):
            send(
                reply_to,
                AcrRaft__RaftReply(
                    ref_2,
                    AcrRaft__ResStats(
                        acr_raft__raftrouterst_stat_fwd(rs),
                        acr_raft__raftrouterst_stat_drop(rs),
                        acr_raft__raftrouterst_stat_dup(rs),
                        acr_raft__raftrouterst_stat_reord(rs)
                    )
                )
            )
            return acr_raft__router_loop(rs)
        case AcrRaft__RouterStop(reply_to, ref_2):
            acr_raft__stop_nodes(map_keys(acr_raft__raftrouterst_nodes(rs)), acr_raft__raftrouterst_nodes(rs))
            acr_raft__sleep_ms(25)
            acr_raft__shutdown_store(acr_raft__raftrouterst_store(rs))
            send(reply_to, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(True)))
            return sym("stopped")

# Build the initial router state with every node alive in one component.
# local
def acr_raft__initial_router_st(n: int, store: Pid[rs.Raftstoremsg] | None) -> AcrRaft__RaftRouterSt:
    vs = rs.voters_init(n)
    return acr_raft__make_raftrouterst(
        n,
        {},
        vs,
        vs,
        store,
        {},
        acr_raft__alive_all(0, n, {}),
        {},
        {},
        -1,
        1,
        0,
        0,
        0,
        0,
        -1,
        -1,
        None,
        0,
        0,
        0,
        0
    )

# Mark node ids [id, n) alive.
# local
def acr_raft__alive_all(id: int, n: int, acc: dict[int, bool]) -> dict[int, bool]:
    if (id >= n):
        return acc
    else:
        return acr_raft__alive_all(al_wrap((id + 1)), n, map_put(acc, id, True))

# Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
# local
# !caps: !actors
def acr_raft____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Use a process-local reference on ACR; stock retains the router allocation protocol.
# local
# !caps: !actors
def acr_raft__new_ref(cluster: AcrRaft__RaftCluster) -> int:
    r = ref.acr_make_ref()
    if (not (r is None)):
        return r
    else:
        rt = acr_raft__raftcluster_router(cluster)
        if (not al_truthy(acr_raft____acr_rt_pid_alive(rt))):
            return -1
        else:
            send(rt, AcrRaft__RouterNewRef(self()))
            __xar_msg = recv_timeout(2000)  # recv-match
            if __xar_msg is None:
                return -1
            else:
                __xar_m = __xar_msg[1]
                match __xar_m:
                    case AcrRaft__RaftRefReply(fallback):
                        return fallback

# Discard queued replies to older (timed-out) requests so they never answer a later call.
# local
# !caps: !actors
def acr_raft__drain_stale(ref: int) -> bool:
    __xar_msg = recv_timeout(0)  # recv-match
    if __xar_msg is None:
        return True
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrRaft__RaftReply(r, _) if (r < ref):
                return acr_raft__drain_stale(ref)
            case [_xa_m0, *r] if (_xa_m0 == sym("raft-write-ok") and
                (lambda r: (al_truthy(fixnump(r)) and (r < ref)))((r or None))):
                r = r or None
                return acr_raft__drain_stale(ref)

# Wait at most rem-ms for the reply carrying ref, probing router liveness on short slices (zero leaked monitors).
# local
# !caps: !actors
def acr_raft__await_reply(router: Pid[AcrRaft__RaftRouterMsg], ref: int, slice: int, rem: int) -> AcrRaft__RaftResult | None:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda r: AcrRaft__ResBool(True))(tail(__xar_m))
                            if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("raft-write-ok")) and True) and (lambda r: (al_truthy(fixnump(r)) and al_num_eq(r, ref)))(tail(__xar_m)))
                            else (
                                (lambda r, res: res)(__xar_m.ref, __xar_m.res)
                                if (isinstance(__xar_m, AcrRaft__RaftReply) and (lambda r, res: al_num_eq(r, ref))(__xar_m.ref, __xar_m.res))
                                else None
                            )
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if (not (got is None)):
        return got
    elif (al_wrap((rem - w)) <= 0):
        return None
    elif al_truthy(acr_raft____acr_rt_pid_alive(router)):
        return acr_raft__await_reply(router, ref, (al_wrap((slice * 2)) if (slice < 250) else 500), al_wrap((rem - w)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case [_xa_m0, *r] if (_xa_m0 == sym("raft-write-ok") and
                    (lambda r: (al_truthy(fixnump(r)) and al_num_eq(r, ref)))((r or None))):
                    r = r or None
                    return AcrRaft__ResBool(True)
                case AcrRaft__RaftReply(r, res) if al_num_eq(r, ref):
                    return res

# Send one correlated control request to the router and await its typed result; fast-fails if router is dead.
# local
# !caps: !actors
def acr_raft__router_call(cluster: AcrRaft__RaftCluster, ref: int, msg: AcrRaft__RaftRouterMsg, timeout_ms: int) -> AcrRaft__RaftResult | None:
    rt = acr_raft__raftcluster_router(cluster)
    if ((ref < 0) or (not al_truthy(acr_raft____acr_rt_pid_alive(rt)))):
        return None
    else:
        acr_raft__drain_stale(ref)
        send(rt, msg)
        return acr_raft__await_reply(rt, ref, 25, (timeout_ms if (timeout_ms > 0) else 0))

# Sleep for ms milliseconds without consuming any mailbox message.
# local
# !caps: !actors
def acr_raft__sleep_ms(ms: int) -> bool:
    __xar_msg = recv_timeout(ms)  # recv-match
    if __xar_msg is None:
        return True
    else:
        return None

# Route one client request (target -1 = discovered leader) with a strict per-attempt deadline; fast-fails if router died.
# local
# !caps: !actors
def acr_raft__client_call(cluster: AcrRaft__RaftCluster, target: int, req: AcrRaft__RaftClientReq, budget: int) -> AcrRaft__RaftResult | None:
    rt = acr_raft__raftcluster_router(cluster)
    if (not al_truthy(acr_raft____acr_rt_pid_alive(rt))):
        return None
    else:
        ref_2 = acr_raft__new_ref(cluster)
        if (ref_2 < 0):
            return None
        else:
            acr_raft__drain_stale(ref_2)
            send(rt, AcrRaft__RouterClient(self(), ref_2, target, req))
            res = acr_raft__await_reply(rt, ref_2, 25, (budget if (budget > 0) else 0))
            if (res is None):
                return None
            elif ((budget > 20) and
                al_truthy((lambda __xar_m: (
                    al_bool((target < 0))
                    if isinstance(__xar_m, AcrRaft__ResNotLeader)
                    else (True if isinstance(__xar_m, AcrRaft__ResNotReady) else None)
                ))(res))):
                acr_raft__sleep_ms(15)
                return acr_raft__client_call(cluster, target, req, al_wrap((budget - 20)))
            else:
                return res

# Extract a boolean outcome; any other result or a timeout is nil (not acknowledged).
# local
def acr_raft__result_bool(res: AcrRaft__RaftResult | None) -> bool:
    if (res is None):
        return None
    else:
        match res:
            case AcrRaft__ResBool(ok):
                return ok
            case _:
                return None

# Extract a read value; redirects, timeouts and other results are nil.
# local
def acr_raft__result_val(res: AcrRaft__RaftResult | None) -> str | None:
    if (res is None):
        return None
    else:
        match res:
            case AcrRaft__ResVal(v):
                return v
            case _:
                return None

# Start n autonomous replicas plus the router (in-memory) and wait (up to 3 s) for an elected leader.
# !caps: !actors
def acr_raft__raft_cluster_start(n: int) -> AcrRaft__RaftCluster:
    if (n <= 0):
        raise RuntimeError("raft-cluster-start: n must be positive")
    else:
        vs = rs.voters_init(n)
        router = spawn(acr_raft__router_loop, [acr_raft__initial_router_st(n, None)])
        nodes = acr_raft__spawn_nodes(0, n, vs, router, None, {})
        cluster = acr_raft__make_raftcluster(n, router)
        send(router, AcrRaft__RouterAttach(nodes))
        acr_raft__raft_await_leader(cluster, 3000)
        return cluster

# Start n autonomous replicas backed by durable CRC32C WAL & disk snapshots in data-dir.
# Recovers term, vote, snapshot, log, and membership when restarted from an existing data-dir.
# !caps: (!fs !actors !try)
def acr_raft__raft_start_persistent(n: int, data_dir: str) -> AcrRaft__RaftCluster:
    if (n <= 0):
        raise RuntimeError("raft-start-persistent: n must be positive")
    else:
        vs = rs.voters_init(n)
        store = rs.raft_store_actor_start(data_dir)
        router = spawn(acr_raft__router_loop, [acr_raft__initial_router_st(n, store)])
        nodes = acr_raft__spawn_nodes(0, n, vs, router, store, {})
        cluster = acr_raft__make_raftcluster(n, router)
        send(router, AcrRaft__RouterAttach(nodes))
        acr_raft__raft_await_leader(cluster, 3000)
        return cluster

# Add voter node-id via Raft §6 single-server dynamic membership change (spawning node-id if needed).
# !caps: !actors
def acr_raft__raft_add_voter(cluster: AcrRaft__RaftCluster, node_id: int, timeout_ms: int) -> bool:
    if (not al_truthy(acr_raft__result_bool(acr_raft__rcall(cluster, acr_raft__routerspawnnode, node_id)))):
        return None
    else:
        return acr_raft__result_bool(acr_raft__client_call(cluster, -1, AcrRaft__ClientWrite([sym("cfg-add"), str(node_id), "", ""]), timeout_ms))

# Submit an AddVoter config change directly to target-id (rejects overlapping uncommitted config changes).
# !caps: !actors
def acr_raft__raft_add_voter_on(cluster: AcrRaft__RaftCluster, target_id: int, node_id: int, timeout_ms: int) -> bool:
    if (not al_truthy(acr_raft__result_bool(acr_raft__rcall(cluster, acr_raft__routerspawnnode, node_id)))):
        return None
    else:
        return acr_raft__result_bool(acr_raft__client_call(cluster, target_id, AcrRaft__ClientWrite([sym("cfg-add"), str(node_id), "", ""]), timeout_ms))

# Remove voter node-id via Raft §6 single-server dynamic membership change (leader steps down on self-removal).
# !caps: !actors
def acr_raft__raft_remove_voter(cluster: AcrRaft__RaftCluster, node_id: int, timeout_ms: int) -> bool:
    return acr_raft__result_bool(acr_raft__client_call(cluster, -1, AcrRaft__ClientWrite([sym("cfg-rem"), str(node_id), "", ""]), timeout_ms))

# Submit a RemoveVoter config change directly to target-id.
# !caps: !actors
def acr_raft__raft_remove_voter_on(cluster: AcrRaft__RaftCluster, target_id: int, node_id: int, timeout_ms: int) -> bool:
    return acr_raft__result_bool(acr_raft__client_call(cluster, target_id, AcrRaft__ClientWrite([sym("cfg-rem"), str(node_id), "", ""]), timeout_ms))

# Return the cluster's current active voter ID list.
# !caps: !actors
def acr_raft__raft_voters(cluster: AcrRaft__RaftCluster) -> list[int]:
    return acr_raft__rcall_as(cluster, acr_raft__routergetvoters, None, None, AcrRaft__ResVoters(vs), vs)

# Return one replica's current active voter ID list.
# !caps: !actors
def acr_raft__raft_node_voters(cluster: AcrRaft__RaftCluster, node_id: int) -> list[int]:
    return acr_raft__rcall_as(cluster, acr_raft__routernodevoters, node_id(), None, AcrRaft__ResVoters(vs), vs)

# Linearizable put via the discovered leader; nil means not acknowledged within timeout-ms.
# !caps: !actors
def acr_raft__raft_kv_put(cluster: AcrRaft__RaftCluster, key: str, val: str, timeout_ms: int) -> bool:
    return acr_raft__result_bool(acr_raft__client_call(cluster, -1, AcrRaft__ClientWrite([sym("put"), key, val, ""]), timeout_ms))

# Put submitted directly to one replica (fails on followers, stale or minority leaders).
# !caps: !actors
def acr_raft__raft_kv_put_on(cluster: AcrRaft__RaftCluster, node_id: int, key: str, val: str, timeout_ms: int) -> bool:
    return acr_raft__result_bool(acr_raft__client_call(cluster, node_id, AcrRaft__ClientWrite([sym("put"), key, val, ""]), timeout_ms))

# Linearizable ReadIndex get via the discovered leader (nil when absent or unavailable).
# !caps: !actors
def acr_raft__raft_kv_get(cluster: AcrRaft__RaftCluster, key: str, timeout_ms: int) -> str | None:
    return acr_raft__result_val(acr_raft__client_call(cluster, -1, AcrRaft__ClientRead(key), timeout_ms))

# ReadIndex get on one replica (nil on followers, partitioned or not-yet-ready leaders).
# !caps: !actors
def acr_raft__raft_kv_get_on(cluster: AcrRaft__RaftCluster, node_id: int, key: str, timeout_ms: int) -> str | None:
    return acr_raft__result_val(acr_raft__client_call(cluster, node_id, AcrRaft__ClientRead(key), timeout_ms))

# Replicated delete via the discovered leader.
# !caps: !actors
def acr_raft__raft_kv_del(cluster: AcrRaft__RaftCluster, key: str, timeout_ms: int) -> bool:
    return acr_raft__result_bool(acr_raft__client_call(cluster, -1, AcrRaft__ClientWrite([sym("del"), key, "", ""]), timeout_ms))

# Replicated delete submitted directly to one replica.
# !caps: !actors
def acr_raft__raft_kv_del_on(cluster: AcrRaft__RaftCluster, node_id: int, key: str, timeout_ms: int) -> bool:
    return acr_raft__result_bool(acr_raft__client_call(cluster, node_id, AcrRaft__ClientWrite([sym("del"), key, "", ""]), timeout_ms))

# Atomic compare-and-set through the replicated log (t only when committed and matched).
# !caps: !actors
def acr_raft__raft_kv_cas(cluster: AcrRaft__RaftCluster, key: str, expected: str, new_val: str, timeout_ms: int) -> bool:
    return acr_raft__result_bool(acr_raft__client_call(cluster, -1, AcrRaft__ClientWrite([sym("cas"), key, expected, new_val]), timeout_ms))

# Atomic compare-and-set submitted directly to one replica.
# !caps: !actors
def acr_raft__raft_kv_cas_on(cluster: AcrRaft__RaftCluster, node_id: int, key: str, expected: str, new_val: str, timeout_ms: int) -> bool:
    return acr_raft__result_bool(acr_raft__client_call(cluster, node_id, AcrRaft__ClientWrite([sym("cas"), key, expected, new_val]), timeout_ms))

# Split the transport into group-a, group-b, and a third group of all unlisted nodes.
# !caps: !actors
def acr_raft__raft_partition(cluster: AcrRaft__RaftCluster, group_a: list[int], group_b: list[int]) -> bool:
    return acr_raft__result_bool(acr_raft__rcall(cluster, acr_raft__routerpartition, group_a, group_b))

# Restore full transport connectivity.
# !caps: !actors
def acr_raft__raft_heal(cluster: AcrRaft__RaftCluster) -> bool:
    return acr_raft__result_bool(acr_raft__rcall(cluster, acr_raft__routerheal))

# Crash one replica: it stops participating but keeps persistent state for restart.
# !caps: !actors
def acr_raft__raft_kill_node(cluster: AcrRaft__RaftCluster, id: int) -> bool:
    return acr_raft__result_bool(acr_raft__rcall(cluster, acr_raft__routeralive, id, None))

# Restart one replica; it catches up from AppendEntries or an InstallSnapshot.
# !caps: !actors
def acr_raft__raft_restart_node(cluster: AcrRaft__RaftCluster, id: int) -> bool:
    return acr_raft__result_bool(acr_raft__rcall(cluster, acr_raft__routeralive, id, True))

# Enable deterministic transport chaos: drop, duplicate, or reorder every k-th peer RPC (0 = off).
# !caps: !actors
def acr_raft__raft_set_chaos(cluster: AcrRaft__RaftCluster, drop_every: int, dup_every: int, reorder_every: int) -> bool:
    return acr_raft__result_bool(acr_raft__rcall(cluster, acr_raft__routerchaos, drop_every, dup_every, reorder_every))

# Return #(forwarded dropped duplicated reordered) peer RPC counters, or nil on timeout.
# !caps: !actors
def acr_raft__raft_chaos_stats(cluster: AcrRaft__RaftCluster) -> tuple[int, int, int, int] | None:
    return acr_raft__rcall_as(cluster, acr_raft__routerstats, None, None, AcrRaft__ResStats(f, d, u, r), [f, d, u, r])

# Return the discovered majority-backed leader id, or -1 while none is known.
# !caps: !actors
def acr_raft__raft_leader(cluster: AcrRaft__RaftCluster) -> int:
    return acr_raft__rcall_as(cluster, acr_raft__routerleader, None, -1, AcrRaft__ResLeader(id), id)

# Poll for a majority-backed leader for up to timeout-ms, returning -1 immediately if the router stopped.
# !caps: !actors
def acr_raft__raft_await_leader(cluster: AcrRaft__RaftCluster, timeout_ms: int) -> int:
    if (not al_truthy(acr_raft____acr_rt_pid_alive(acr_raft__raftcluster_router(cluster)))):
        return -1
    else:
        lid = acr_raft__raft_leader(cluster)
        if ((lid >= 0) or
            (timeout_ms <= 0) or
            (not al_truthy(acr_raft____acr_rt_pid_alive(acr_raft__raftcluster_router(cluster))))):
            return lid
        else:
            acr_raft__sleep_ms(10)
            return acr_raft__raft_await_leader(cluster, al_wrap((timeout_ms - 10)))

# Return a snapshot of one replica's Raft state (alive is nil while crashed), or nil.
# !caps: !actors
def acr_raft__raft_node_state(cluster: AcrRaft__RaftCluster, id: int) -> AcrRaft__RaftNodeState | None:
    return acr_raft__rcall_as(cluster, acr_raft__routerinspect, id(), None, AcrRaft__ResState(st), st)

# Compact the discovered leader at lastApplied; lagging peers then receive InstallSnapshot.
# !caps: !actors
def acr_raft__raft_snapshot(cluster: AcrRaft__RaftCluster) -> bool:
    return acr_raft__result_bool(acr_raft__rcall(cluster, acr_raft__routersnapshot))

# Stop the router and every replica actor, consuming router's DOWN notice so follow-up calls see it dead at once.
# !caps: !actors
def acr_raft__raft_cluster_stop(cluster: AcrRaft__RaftCluster) -> bool:
    rt = acr_raft__raftcluster_router(cluster)
    if (not al_truthy(acr_raft____acr_rt_pid_alive(rt))):
        return None
    else:
        ref_2 = acr_raft__new_ref(cluster)
        if (ref_2 < 0):
            return None
        else:
            acr_raft__drain_stale(ref_2)
            monitor(rt)
            send(rt, AcrRaft__RouterStop(self(), ref_2))
            __xar_msg = recv_timeout(2000)  # recv-match
            if __xar_msg is None:
                return None
            else:
                __xar_m = __xar_msg[1]
                match __xar_m:
                    case AcrRaft__RaftReply(r, res) if al_num_eq(r, ref_2):
                        __xar_msg_2 = recv_timeout(2000)  # recv-match
                        if __xar_msg_2 is None:
                            None
                        else:
                            __xar_m_2 = __xar_msg_2[1]
                            match __xar_m_2:
                                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, rt)):
                                    True
                        return acr_raft__result_bool(res)
                    case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, rt)):
                        return None

