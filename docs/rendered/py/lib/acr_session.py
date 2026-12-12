# [Alien pure view (python) | 40 fns, 13 structs | 30 effectful]
# effects: spawn=5
from __future__ import annotations
from dataclasses import dataclass
from typing import Generic, TypeVar
A = TypeVar("A")
Incoming = TypeVar("Incoming")
Outgoing = TypeVar("Outgoing")
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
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

# module acr_session

# export: sessionclosed, make-sessionclosed, sessionclosed-p, sessionclosed-reason, sessionreply, make-sessionreply, sessionreply-p, sessionreply-value, sessionresult, replychan, session-spawn, session-spawn-bounded, session-close, session-call, sessionwire, sessionpeer, session-send, session-recv, select, offer, offer-p, offer-right, session-select, session-offer, boundedchan, boundedreceiver, bounded-chan-new, bounded-chan-send, bounded-chan-recv, bounded-chan-close, protocol, protocolstep, protocolend, protocolsend, protocolrecv, protocoloffer, protocolselect, protocol-dual, protocol-compatible-p, protocol-deadlock-free-p

# In-band terminal result for an abandoned, crashed or closed session.
@dataclass(frozen=True)
class AcrSession__SessionClosed:
    reason: str

# A success wrapper distinguishes even a nil payload from abandonment.
@dataclass(frozen=True)
class AcrSession__SessionReply(Generic[A]):
    value: A

# Result of a reply or receive, including peer failure.
type AcrSession__SessionResult[A] = AcrSession__SessionReply[A] | AcrSession__SessionClosed

# Per-call wire envelope. The fresh worker pid is the correlation key.
@dataclass(frozen=True)
class AcrSession__SessionAnswer(Generic[A]):
    from_: Pid[str]
    result: AcrSession__SessionResult[A]

AcrSession__ReplyFrame = AcrSession__SessionAnswer[A]

# A private-to-the-call, typed destination for the worker's single reply.
type AcrSession__ReplyChan[A] = Pid[AcrSession__ReplyFrame[A]]

# Wire protocol for a credited binary conversation (excluding runtime DOWN notices).
@dataclass(frozen=True)
class AcrSession__SessionData(Generic[A]):
    from_: Pid[str]
    value: A

@dataclass(frozen=True)
class AcrSession__Select(Generic[A]):
    from_: Pid[str]
    right: bool

@dataclass(frozen=True)
class AcrSession__SessionAck(Generic[A]):
    from_: Pid[str]
    count: int

@dataclass(frozen=True)
class AcrSession__SessionPending(Generic[A]):
    from_: Pid[str]
    count: int

@dataclass(frozen=True)
class AcrSession__SessionPeerDown(Generic[A]):
    from_: Pid[str]
    reason: str

AcrSession__SessionWire = AcrSession__SessionData[A] | AcrSession__Select[A] | AcrSession__SessionAck[A] | AcrSession__SessionPending[A] | AcrSession__SessionPeerDown[A]

# The accepted arm of an external choice.
@dataclass(frozen=True)
class AcrSession__Offer:
    right: bool

# The two wire types are fixed together so data receives infer the payload
# from the endpoint, not from an unrelated caller-chosen return annotation.
# gate is an endpoint-local sentinel actor retired synchronously the instant
# this endpoint consumes its peer's terminal DOWN, cleanly separating an
# already-consumed DOWN from one still in flight in rt_acr_reap_actor.
@dataclass(frozen=True)
class AcrSession__SessionPeer(Generic[Incoming, Outgoing]):
    local: Pid[AcrSession__SessionWire[Incoming]]
    remote: Pid[AcrSession__SessionWire[Outgoing]]
    remote_id: Pid[str]
    capacity: int
    gate: Pid[str]

# Endpoint-local sentinel actor: exits on 'close (when its owning endpoint consumes
# peer DOWN) or when its owner exits, leaving zero leaked actors or stale mail.
# local
# !caps: !actors
def acr_session__session_gate_loop(owner: Pid[str]) -> bool:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case _xa_m0 if _xa_m0 == sym("close"):
            return True
        case [_xa_m0, from_, _] if (_xa_m0 == sym("down") and al_equal(from_, owner)):
            return True

# Spawn a sentinel gate actor bound to owner's lifetime.
# local
# !caps: !actors
def acr_session__session_spawn_gate(owner: Pid[str]) -> Pid[str]:
    return spawn((lambda : (monitor(owner), acr_session__session_gate_loop(owner))[-1]), None)

# Discard any unread mail in an exiting worker's private mailbox before retiring its gate
# so ALIEN_ACR_MAX_MBOX=4 always has headroom for the gate's DOWN notice.
# local
# !caps: !actors
def acr_session__session_drain_all() -> bool:
    __xar_msg = recv_timeout(0)  # recv-match
    if __xar_msg is None:
        return True
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case _:
                return acr_session__session_drain_all()

# Synchronously retire gate and consume its DOWN so (__acr_rt_pid_alive gate) is guaranteed
# nil before returning and zero stale notices or live-actor slots remain.
# local
# !caps: !actors
def acr_session__session_retire_gate(gate: Pid[str]) -> bool:
    if (not al_truthy(acr_session____acr_rt_pid_alive(gate))):
        return True
    else:
        monitor(gate)
        send(gate, sym("close"))
        acr_session__await_down(gate)
        return True

# Start a local typed worker with an explicit per-lane credit window.
# Each endpoint monitors its peer; call session-close or receive DOWN to finish cleanly.
# !caps: (!actors !e)
def acr_session__session_spawn_bounded[Incoming, Outgoing, Ignored](capacity: int, worker: Callable[[AcrSession__SessionPeer[Outgoing, Incoming]], Ignored]) -> AcrSession__SessionPeer[Incoming, Outgoing]:
    if (capacity <= 0):
        raise RuntimeError("session-spawn-bounded: capacity must be positive")
    else:
        owner_id: Pid[str] = self()
        owner: Pid[AcrSession__SessionWire[Incoming]] = self()
        owner_gate = acr_session__session_spawn_gate(owner_id)
        raw_peer = spawn(
            (lambda : (monitor(owner), (
                lambda local:
                    (
                        lambda local_id:
                            (
                                lambda peer_gate:
                                    (send(local, AcrSession__SessionAck(owner_id, capacity)), worker(acr_session__make_sessionpeer(local, owner, owner_id, capacity, peer_gate)), acr_session__session_drain_all(), acr_session__session_retire_gate(peer_gate))[-1]
                            )(acr_session__session_spawn_gate(local_id))
                    )(self())
            )(self()))[-1]),
            None
        )
        peer_id: Pid[str] = raw_peer
        peer: Pid[AcrSession__SessionWire[Outgoing]] = raw_peer
        monitor(peer)
        send(owner, AcrSession__SessionAck(peer_id, capacity))
        return acr_session__make_sessionpeer(owner, peer, peer_id, capacity, owner_gate)

# Start a local typed worker with a default credit window of 2 per lane
# (safe under ALIEN_ACR_MAX_MBOX=4).
# !caps: (!actors !e)
def acr_session__session_spawn[Incoming, Outgoing, Ignored](worker: Callable[[AcrSession__SessionPeer[Outgoing, Incoming]], Ignored]) -> AcrSession__SessionPeer[Incoming, Outgoing]:
    return acr_session__session_spawn_bounded(2, worker)

# Consume the worker's terminal notification so successful calls leave no DOWN behind.
# local
# !caps: !actors
def acr_session__await_down[M](peer: Pid[M]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, peer)):
            return reason

# Run a call in a fresh, gated worker. Returning nil abandons the reply;
# returning a result publishes it once, before the worker exits. Crashes
# and normal abandonment need no timeout or cooperation from the worker.
# !caps: (!actors !e)
def acr_session__session_call[Req, Res](handler: Callable[[Req], AcrSession__SessionResult[Res] | None], request: Req) -> AcrSession__SessionResult[Res]:
    reply_to: AcrSession__ReplyChan[Res] = self()
    worker: Pid[str] = spawn(
        (lambda : (monitor(reply_to), (
            lambda __xar_m:
                (
                    (
                        lambda result:
                            (None if (result is None) else send(reply_to, AcrSession__SessionAnswer(self(), result)))
                    )(handler(request))
                    if al_equal(__xar_m, sym("start"))
                    else (
                        (lambda from_: None)(head(tail(__xar_m)))
                        if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda from_: al_equal(from_, reply_to))(head(tail(__xar_m))))
                        else None
                    )
                )
        )(recv()))[-1]),
        None
    )
    monitor(worker)
    send(worker, sym("start"))
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrSession__SessionAnswer(from_, result) if al_equal(from_, worker):
            acr_session__await_down(worker)
            return result
        case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, worker)):
            return acr_session__make_sessionclosed(reason)

# Drain any queued credit acks and local pending credit counters from peer without blocking.
# local
# !caps: !actors
def acr_session__session_drain_acks[M](peer: Pid[M]) -> bool:
    __xar_msg = recv_timeout(0)  # recv-match
    if __xar_msg is None:
        return True
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrSession__SessionAck(from_, _) if al_equal(from_, peer):
                return acr_session__session_drain_acks(peer)
            case AcrSession__SessionPending(from_, _) if al_equal(from_, peer):
                return acr_session__session_drain_acks(peer)

# Pop any local unacknowledged receive count for peer without blocking.
# local
# !caps: !actors
def acr_session__session_pop_pending[M](peer: Pid[M]) -> int:
    __xar_msg = recv_timeout(0)  # recv-match
    if __xar_msg is None:
        return 0
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrSession__SessionPending(from_, count) if al_equal(from_, peer):
                return count

# Batch returned credits by the lane capacity so at most one SessionAck is ever in flight per lane
# and endpoint mailbox occupancy never exceeds capacity + 2 (so capacity 2 fits ALIEN_ACR_MAX_MBOX=4).
# local
# !caps: !actors
def acr_session__session_return_credit[A, B](owner: Pid[AcrSession__SessionWire[A]], peer: Pid[AcrSession__SessionWire[B]], peer_id: Pid[str], cap: int) -> bool:
    if (cap <= 1):
        send(peer, AcrSession__SessionAck(self(), 1))
        return True
    else:
        n = al_wrap((acr_session__session_pop_pending(peer) + 1))
        if (n >= cap):
            send(peer, AcrSession__SessionAck(self(), n))
            return True
        else:
            send(owner, AcrSession__SessionPending(peer_id, n))
            return True

# Spend one outgoing credit before sending a frame; record peer DOWN if observed, and fail
# immediately if this endpoint's gate is already retired (peer DOWN already consumed).
# local
# !caps: !actors
def acr_session__session_spend[A, B](endpoint: AcrSession__SessionPeer[A, B]) -> bool:
    owner = acr_session__sessionpeer_local(endpoint)
    peer = acr_session__sessionpeer_remote(endpoint)
    gate = acr_session__sessionpeer_gate(endpoint)
    if ((not al_equal(self(), owner)) or (not al_truthy(acr_session____acr_rt_pid_alive(gate)))):
        return None
    else:
        dead = (
            lambda __xar_msg:
                (
                    None
                    if (__xar_msg is None)
                    else (
                        lambda __xar_m:
                            (
                                (lambda from_, reason: (send(owner, AcrSession__SessionPeerDown(from_, reason)), True)[-1])(__xar_m.from_, __xar_m.reason)
                                if (isinstance(__xar_m, AcrSession__SessionPeerDown) and (lambda from_, reason: al_equal(from_, peer))(__xar_m.from_, __xar_m.reason))
                                else (
                                    (lambda from_, reason: (acr_session__session_drain_acks(peer), send(owner, AcrSession__SessionPeerDown(from_, reason)), True)[-1])(head(tail(__xar_m)), head(tail(tail(__xar_m))))
                                    if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda from_, reason: al_equal(from_, peer))(head(tail(__xar_m)), head(tail(tail(__xar_m)))))
                                    else None
                                )
                            )
                    )(__xar_msg[1])
                )
        )(recv_timeout(0))
        if al_truthy(dead):
            return None
        else:
            __xar_msg = recv()  # recv-match
            match __xar_msg:
                case AcrSession__SessionAck(from_, count) if al_equal(from_, peer):
                    if (count > 1):
                        send(owner, AcrSession__SessionAck(from_, al_wrap((count - 1))))
                    return True
                case AcrSession__SessionPeerDown(from_, reason) if al_equal(from_, peer):
                    send(owner, AcrSession__SessionPeerDown(from_, reason))
                    return None
                case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, peer)):
                    acr_session__session_drain_acks(peer)
                    send(owner, AcrSession__SessionPeerDown(from_, reason))
                    return None

# Send a credited typed data step to the peer in a local session.
# !caps: !actors
def acr_session__session_send[A, B](endpoint: AcrSession__SessionPeer[A, B], value: B) -> bool:
    if al_truthy(acr_session__session_spend(endpoint)):
        send(acr_session__sessionpeer_remote(endpoint), AcrSession__SessionData(self(), value))
        return True
    else:
        return None

# Receive the next frame from a monitored peer, returning batched credit. A choice
# in a data step is an error, rather than a message to skip past.
# !caps: !actors
def acr_session__session_recv[A, B](endpoint: AcrSession__SessionPeer[A, B]) -> AcrSession__SessionResult[A]:
    owner = acr_session__sessionpeer_local(endpoint)
    peer = acr_session__sessionpeer_remote(endpoint)
    peer_id = acr_session__sessionpeer_remote_id(endpoint)
    cap = acr_session__sessionpeer_capacity(endpoint)
    gate = acr_session__sessionpeer_gate(endpoint)
    if (not al_equal(self(), owner)):
        return acr_session__make_sessionclosed(sym("not-owner"))
    elif (not al_truthy(acr_session____acr_rt_pid_alive(gate))):
        return acr_session__make_sessionclosed(sym("closed"))
    else:
        __xar_msg = recv()  # recv-match
        match __xar_msg:
            case AcrSession__SessionData(from_, value) if al_equal(from_, peer):
                acr_session__session_return_credit(owner, peer, peer_id, cap)
                return acr_session__make_sessionreply(value)
            case AcrSession__Select(from_, _) if al_equal(from_, peer):
                acr_session__session_return_credit(owner, peer, peer_id, cap)
                return acr_session__make_sessionclosed(sym("protocol"))
            case AcrSession__SessionPeerDown(from_, reason) if al_equal(from_, peer):
                acr_session__session_drain_acks(peer)
                acr_session__session_retire_gate(gate)
                return acr_session__make_sessionclosed(reason)
            case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, peer)):
                acr_session__session_drain_acks(peer)
                acr_session__session_retire_gate(gate)
                return acr_session__make_sessionclosed(reason)

# Choose the next branch (nil left, t right) for both session participants.
# !caps: !actors
def acr_session__session_select[A, B](endpoint: AcrSession__SessionPeer[A, B], right: bool) -> bool:
    if al_truthy(acr_session__session_spend(endpoint)):
        send(acr_session__sessionpeer_remote(endpoint), AcrSession__Select(self(), right))
        return True
    else:
        return None

# Accept the peer's choice, returning batched credit, or report a wrong step or peer exit.
# !caps: !actors
def acr_session__session_offer[A, B](endpoint: AcrSession__SessionPeer[A, B]) -> AcrSession__Offer | AcrSession__SessionClosed:
    owner = acr_session__sessionpeer_local(endpoint)
    peer = acr_session__sessionpeer_remote(endpoint)
    peer_id = acr_session__sessionpeer_remote_id(endpoint)
    cap = acr_session__sessionpeer_capacity(endpoint)
    gate = acr_session__sessionpeer_gate(endpoint)
    if (not al_equal(self(), owner)):
        return acr_session__make_sessionclosed(sym("not-owner"))
    elif (not al_truthy(acr_session____acr_rt_pid_alive(gate))):
        return acr_session__make_sessionclosed(sym("closed"))
    else:
        __xar_msg = recv()  # recv-match
        match __xar_msg:
            case AcrSession__Select(from_, right) if al_equal(from_, peer):
                acr_session__session_return_credit(owner, peer, peer_id, cap)
                return acr_session__make_offer(right)
            case AcrSession__SessionData(from_, _) if al_equal(from_, peer):
                acr_session__session_return_credit(owner, peer, peer_id, cap)
                return acr_session__make_sessionclosed(sym("protocol"))
            case AcrSession__SessionPeerDown(from_, reason) if al_equal(from_, peer):
                acr_session__session_drain_acks(peer)
                acr_session__session_retire_gate(gate)
                return acr_session__make_sessionclosed(reason)
            case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, peer)):
                acr_session__session_drain_acks(peer)
                acr_session__session_retire_gate(gate)
                return acr_session__make_sessionclosed(reason)

# Drain remaining peer frames and credits until the peer's terminal DOWN arrives,
# then retire the endpoint gate so subsequent calls return SessionClosed 'closed immediately.
# local
# !caps: !actors
def acr_session__session_join_peer[M](peer: Pid[M], gate: Pid[str]) -> bool | AcrSession__SessionClosed:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrSession__SessionPeerDown(from_, reason) if al_equal(from_, peer):
            acr_session__session_drain_acks(peer)
            acr_session__session_retire_gate(gate)
            if al_eq(reason, sym("normal")):
                return True
            else:
                return acr_session__make_sessionclosed(reason)
        case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, peer)):
            acr_session__session_drain_acks(peer)
            acr_session__session_retire_gate(gate)
            if al_eq(reason, sym("normal")):
                return True
            else:
                return acr_session__make_sessionclosed(reason)
        case AcrSession__SessionAck(from_, _) if al_equal(from_, peer):
            return acr_session__session_join_peer(peer, gate)
        case AcrSession__SessionPending(from_, _) if al_equal(from_, peer):
            return acr_session__session_join_peer(peer, gate)
        case AcrSession__SessionData(from_, _) if al_equal(from_, peer):
            return acr_session__session_join_peer(peer, gate)
        case AcrSession__Select(from_, _) if al_equal(from_, peer):
            return acr_session__session_join_peer(peer, gate)

# Finish a local session cleanly when the owner ends on send/select, draining
# remaining credits and consuming the peer's DOWN notice with zero stale messages.
# !caps: !actors
def acr_session__session_close[A, B](endpoint: AcrSession__SessionPeer[A, B]) -> bool | AcrSession__SessionClosed:
    peer = acr_session__sessionpeer_remote(endpoint)
    gate = acr_session__sessionpeer_gate(endpoint)
    if (not al_equal(self(), acr_session__sessionpeer_local(endpoint))):
        return acr_session__make_sessionclosed(sym("not-owner"))
    elif (not al_truthy(acr_session____acr_rt_pid_alive(gate))):
        return acr_session__make_sessionclosed(sym("closed"))
    else:
        return acr_session__session_join_peer(peer, gate)

# The private consumer inbox holds only credited data, EOF, producer abort, and local batch count.
@dataclass(frozen=True)
class AcrSession__BoundedItem(Generic[A]):
    value: A

@dataclass(frozen=True)
class AcrSession__BoundedEnd(Generic[A]):
    pass

@dataclass(frozen=True)
class AcrSession__BoundedAbort(Generic[A]):
    reason: str

@dataclass(frozen=True)
class AcrSession__BoundedPending(Generic[A]):
    count: int

AcrSession__BoundedFrame = AcrSession__BoundedItem[A] | AcrSession__BoundedEnd[A] | AcrSession__BoundedAbort[A] | AcrSession__BoundedPending[A]

# Single-shot acknowledgement from the coordinator to the producer, also used once as its start-up notice.
@dataclass(frozen=True)
class AcrSession__ChanAck:
    from_: Pid[str]
    result: bool | AcrSession__SessionClosed

AcrSession__ChanReply = AcrSession__ChanAck

# Pending producer payload parked at the coordinator while credits == 0 (supports nil payloads).
@dataclass(frozen=True)
class AcrSession__NoPendingSend(Generic[A]):
    pass

@dataclass(frozen=True)
class AcrSession__HasPendingSend(Generic[A]):
    value: A

AcrSession__PendingSend = AcrSession__NoPendingSend[A] | AcrSession__HasPendingSend[A]

# Messages delivered to the per-channel credit and atomic handoff coordinator.
@dataclass(frozen=True)
class AcrSession__ChanSendReq(Generic[A]):
    reply: Pid[AcrSession__ChanReply]
    value: A

@dataclass(frozen=True)
class AcrSession__ChanCloseReq(Generic[A]):
    reply: Pid[AcrSession__ChanReply]

@dataclass(frozen=True)
class AcrSession__ChanCredit(Generic[A]):
    from_: Pid[str]
    count: int

@dataclass(frozen=True)
class AcrSession__ChanDrained(Generic[A]):
    from_: Pid[str]

AcrSession__ChanCtrlMsg = AcrSession__ChanSendReq[A] | AcrSession__ChanCloseReq[A] | AcrSession__ChanCredit[A] | AcrSession__ChanDrained[A]

# An actor-local SPSC writer backed by a monitored credit and handoff coordinator.
@dataclass(frozen=True)
class AcrSession__BoundedChan(Generic[A]):
    owner: Pid[AcrSession__ChanReply]
    ctrl: Pid[AcrSession__ChanCtrlMsg[A]]
    capacity: int

# The read capability belongs to the private consumer worker.
@dataclass(frozen=True)
class AcrSession__BoundedReceiver(Generic[A]):
    reader: Pid[AcrSession__BoundedFrame[A]]
    ctrl: Pid[AcrSession__ChanCtrlMsg[A]]
    batch: int

# Return t iff the coordinator holds an unacknowledged producer send waiting for credit.
# local
def acr_session__pending_send_p[A](ps: AcrSession__PendingSend[A]) -> bool:
    match ps:
        case AcrSession__HasPendingSend(_):
            return True
        case AcrSession__NoPendingSend():
            return None

# After the producer exits without completing EOF, wait until a free slot is guaranteed (via credit
# return if sent is nil), deliver BoundedAbort once, and exit once the consumer exits.
# local
# !caps: !actors
def acr_session__chan_ctrl_owner_dead[A](worker: Pid[AcrSession__BoundedFrame[A]], reason: str, sent: bool) -> bool:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrSession__ChanCredit(from_, _) if al_equal(from_, worker):
            if al_truthy(sent):
                return acr_session__chan_ctrl_owner_dead(worker, reason, True)
            else:
                send(worker, AcrSession__BoundedAbort(reason))
                return acr_session__chan_ctrl_owner_dead(worker, reason, True)
        case AcrSession__ChanDrained(from_) if al_equal(from_, worker):
            return acr_session__chan_ctrl_owner_dead(worker, reason, True)
        case [_xa_m0, from_, _] if (_xa_m0 == sym("down") and al_equal(from_, worker)):
            return True

# After the consumer dies before close, answer further sends immediately with SessionClosed;
# answer the producer's close the same way and exit, or exit once the producer terminates.
# local
# !caps: !actors
def acr_session__chan_ctrl_dead(owner: Pid[AcrSession__ChanReply], reason: str) -> bool:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrSession__ChanSendReq(reply, _):
            send(reply, AcrSession__ChanAck(self(), acr_session__make_sessionclosed(reason)))
            return acr_session__chan_ctrl_dead(owner, reason)
        case AcrSession__ChanCloseReq(reply):
            send(reply, AcrSession__ChanAck(self(), acr_session__make_sessionclosed(reason)))
            return True
        case AcrSession__ChanCredit(_, _):
            return acr_session__chan_ctrl_dead(owner, reason)
        case AcrSession__ChanDrained(_):
            return acr_session__chan_ctrl_dead(owner, reason)
        case [_xa_m0, from_, _] if (_xa_m0 == sym("down") and al_equal(from_, owner)):
            return True

# Wait for consumer exit after BoundedEnd has already been delivered atomically by the coordinator, then
# answer the close and exit. If the producer dies first, the consumer already has BoundedEnd and exits cleanly.
# local
# !caps: !actors
def acr_session__chan_ctrl_joining[A](owner: Pid[AcrSession__ChanReply], worker: Pid[AcrSession__BoundedFrame[A]], drained: bool) -> bool:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrSession__ChanCredit(from_, _) if al_equal(from_, worker):
            return acr_session__chan_ctrl_joining(owner, worker, drained)
        case AcrSession__ChanDrained(from_) if al_equal(from_, worker):
            return acr_session__chan_ctrl_joining(owner, worker, True)
        case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, worker)):
            if (al_truthy(drained) and al_eq(reason, sym("normal"))):
                send(owner, AcrSession__ChanAck(self(), True))
            else:
                send(owner, AcrSession__ChanAck(self(), acr_session__make_sessionclosed(reason)))
            return True
        case [_xa_m0, from_, _] if (_xa_m0 == sym("down") and al_equal(from_, owner)):
            return True

# Receive the next control or lifecycle event for the bounded channel coordinator.
# local
# !caps: !actors
def acr_session__chan_ctrl_recv[A](owner: Pid[AcrSession__ChanReply], worker: Pid[AcrSession__BoundedFrame[A]], credits: int, pending_send: AcrSession__PendingSend[A], waiting_close: bool) -> bool:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrSession__ChanSendReq(reply, value):
            if (credits > 0):
                send(worker, AcrSession__BoundedItem(value))
                send(reply, AcrSession__ChanAck(self(), True))
                return acr_session__chan_ctrl_loop(owner, worker, al_wrap((credits - 1)), AcrSession__NoPendingSend(), None)
            else:
                return acr_session__chan_ctrl_loop(owner, worker, credits, AcrSession__HasPendingSend(value), None)
        case AcrSession__ChanCloseReq(_reply):
            if (credits > 0):
                send(worker, AcrSession__BoundedEnd())
                return acr_session__chan_ctrl_joining(owner, worker, None)
            else:
                return acr_session__chan_ctrl_loop(owner, worker, credits, AcrSession__NoPendingSend(), True)
        case AcrSession__ChanCredit(from_, count) if al_equal(from_, worker):
            return acr_session__chan_ctrl_loop(owner, worker, al_wrap((credits + count)), pending_send, waiting_close)
        case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, worker)):
            if al_truthy(waiting_close):
                send(owner, AcrSession__ChanAck(self(), acr_session__make_sessionclosed(reason)))
                return True
            elif al_truthy(acr_session__pending_send_p(pending_send)):
                send(owner, AcrSession__ChanAck(self(), acr_session__make_sessionclosed(reason)))
                return acr_session__chan_ctrl_dead(owner, reason)
            else:
                return acr_session__chan_ctrl_dead(owner, reason)
        case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, owner)):
            if (credits > 0):
                send(worker, AcrSession__BoundedAbort(reason))
                return acr_session__chan_ctrl_owner_dead(worker, reason, True)
            else:
                return acr_session__chan_ctrl_owner_dead(worker, reason, None)

# Coordinate bounded channel credits and atomic frame/EOF handoff so credits never leak when a
# producer raises or dies, consumer mailboxes never exceed capacity, and neither side is orphaned.
# local
# !caps: !actors
def acr_session__chan_ctrl_loop[A](owner: Pid[AcrSession__ChanReply], worker: Pid[AcrSession__BoundedFrame[A]], credits: int, pending_send: AcrSession__PendingSend[A], waiting_close: bool) -> bool:
    match pending_send:
        case AcrSession__HasPendingSend(value):
            if (credits > 0):
                send(worker, AcrSession__BoundedItem(value))
                send(owner, AcrSession__ChanAck(self(), True))
                return acr_session__chan_ctrl_loop(owner, worker, al_wrap((credits - 1)), AcrSession__NoPendingSend(), None)
            else:
                return acr_session__chan_ctrl_recv(owner, worker, credits, pending_send, None)
        case AcrSession__NoPendingSend():
            if (al_truthy(waiting_close) and (credits > 0)):
                send(worker, AcrSession__BoundedEnd())
                return acr_session__chan_ctrl_joining(owner, worker, None)
            else:
                return acr_session__chan_ctrl_recv(owner, worker, credits, pending_send, waiting_close)

# Start a credit coordinator that spawns and monitors the private consumer itself and then reports ready, so
# neither actor can be orphaned: a producer that dies at any point leaves the coordinator to abort the consumer,
# and a failed consumer spawn ends the coordinator, which this call raises as an error. Consumer credit returns
# are batched at ceil(capacity/2) so at most 2 credit messages can be in flight, preserving mailbox headroom
# for DOWN even when capacity == ALIEN_ACR_MAX_MBOX.
# !caps: (!actors !e)
def acr_session__bounded_chan_new[A, Ignored](capacity: int, consume: Callable[[AcrSession__BoundedReceiver[A]], Ignored]) -> AcrSession__BoundedChan[A]:
    if (capacity <= 0):
        raise RuntimeError("bounded-chan-new: capacity must be positive")
    else:
        owner: Pid[AcrSession__ChanReply] = self()
        batch = al_wrap((al_wrap((capacity // 2)) + (capacity & 1)))
        ctrl: Pid[AcrSession__ChanCtrlMsg[A]] = spawn(
            (lambda : (monitor(owner), (
                lambda me:
                    (
                        lambda raw_worker:
                            (
                                lambda worker:
                                    (monitor(worker), send(owner, AcrSession__ChanAck(self(), True)), acr_session__chan_ctrl_loop(owner, worker, capacity, AcrSession__NoPendingSend(), None))[-1]
                            )(raw_worker)
                    )(spawn(
                            (lambda : (lambda reader: consume(acr_session__make_boundedreceiver(reader, me, batch)))(self())),
                            None
                        ))
            )(self()))[-1]),
            None
        )
        monitor(ctrl)
        __xar_msg = recv()  # recv-match
        match __xar_msg:
            case AcrSession__ChanAck(from_, _) if al_equal(from_, ctrl):
                return acr_session__make_boundedchan(owner, ctrl, capacity)
            case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, ctrl)):
                raise RuntimeError(("bounded-chan-new: coordinator exited before start: " + str(reason)))

# Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p).
# Calls (self) so stock -O2 leaf inlining never eliminates the direct call site.
# local
# !caps: !actors
def acr_session____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Answer an operation on a coordinator that has exited. A finished close already consumed its DOWN; the DOWN
# of a coordinator that crashed or was killed is consumed here once it has arrived, reporting its reason.
# local
# !caps: !actors
def acr_session__chan_exited_result[M](ctrl: Pid[M]) -> AcrSession__SessionClosed:
    __xar_msg = recv_timeout(0)  # recv-match
    if __xar_msg is None:
        return acr_session__make_sessionclosed(sym("closed"))
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, ctrl)):
                return acr_session__make_sessionclosed(reason)

# Atomically enqueue an item through the coordinator, blocking only when no credit is available.
# Sends after SessionClosed or after close return SessionClosed immediately without blocking.
# !caps: !actors
def acr_session__bounded_chan_send[A](ch: AcrSession__BoundedChan[A], value: A) -> bool | AcrSession__SessionClosed:
    owner = acr_session__boundedchan_owner(ch)
    ctrl = acr_session__boundedchan_ctrl(ch)
    if (not al_equal(self(), owner)):
        return acr_session__make_sessionclosed(sym("not-owner"))
    elif (not al_truthy(acr_session____acr_rt_pid_alive(ctrl))):
        return acr_session__chan_exited_result(ctrl)
    else:
        send(ctrl, AcrSession__ChanSendReq(owner, value))
        __xar_msg = recv()  # recv-match
        match __xar_msg:
            case AcrSession__ChanAck(from_, result) if al_equal(from_, ctrl):
                return result
            case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, ctrl)):
                return acr_session__make_sessionclosed(reason)

# Pop any local batched credit count without blocking.
# local
# !caps: !actors
def acr_session__bounded_pop_pending() -> int:
    __xar_msg = recv_timeout(0)  # recv-match
    if __xar_msg is None:
        return 0
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrSession__BoundedPending(count):
                return count

# Consume the next item in FIFO order, batching credit returns so at most
# two credit messages can be in flight at once. EOF and producer abort are final.
# !caps: !actors
def acr_session__bounded_chan_recv[A](receiver: AcrSession__BoundedReceiver[A]) -> AcrSession__SessionResult[A]:
    reader = acr_session__boundedreceiver_reader(receiver)
    ctrl = acr_session__boundedreceiver_ctrl(receiver)
    batch = acr_session__boundedreceiver_batch(receiver)
    if (not al_equal(self(), reader)):
        return acr_session__make_sessionclosed(sym("not-owner"))
    else:
        __xar_msg = recv()  # recv-match
        match __xar_msg:
            case AcrSession__BoundedItem(value):
                if (batch <= 1):
                    send(ctrl, AcrSession__ChanCredit(self(), 1))
                else:
                    n = al_wrap((acr_session__bounded_pop_pending() + 1))
                    if (n >= batch):
                        send(ctrl, AcrSession__ChanCredit(self(), n))
                    else:
                        send(reader, AcrSession__BoundedPending(n))
                return acr_session__make_sessionreply(value)
            case AcrSession__BoundedEnd():
                acr_session__bounded_pop_pending()
                send(ctrl, AcrSession__ChanDrained(self()))
                return acr_session__make_sessionclosed(sym("closed"))
            case AcrSession__BoundedAbort(reason):
                acr_session__bounded_pop_pending()
                return acr_session__make_sessionclosed(reason)

# Atomically send credited EOF through the coordinator, join the consumer, and consume the coordinator's
# DOWN, so a finished close leaves no actor behind even in a long-lived producer. Closes or sends after
# close or SessionClosed return SessionClosed immediately without blocking.
# !caps: !actors
def acr_session__bounded_chan_close[A](ch: AcrSession__BoundedChan[A]) -> bool | AcrSession__SessionClosed:
    owner = acr_session__boundedchan_owner(ch)
    ctrl = acr_session__boundedchan_ctrl(ch)
    if (not al_equal(self(), owner)):
        return acr_session__make_sessionclosed(sym("not-owner"))
    elif (not al_truthy(acr_session____acr_rt_pid_alive(ctrl))):
        return acr_session__chan_exited_result(ctrl)
    else:
        send(ctrl, AcrSession__ChanCloseReq(owner))
        __xar_msg = recv()  # recv-match
        match __xar_msg:
            case AcrSession__ChanAck(from_, res) if al_equal(from_, ctrl):
                acr_session__await_down(ctrl)
                return res
            case [_xa_m0, from_, reason] if (_xa_m0 == sym("down") and al_equal(from_, ctrl)):
                return acr_session__make_sessionclosed(reason)

# Finite graph node. Payload labels are application-level type names;
# choice edge order is significant (left then right).
@dataclass(frozen=True)
class AcrSession__ProtocolEnd:
    pass

@dataclass(frozen=True)
class AcrSession__ProtocolSend:
    label: str
    next: int

@dataclass(frozen=True)
class AcrSession__ProtocolRecv:
    label: str
    next: int

@dataclass(frozen=True)
class AcrSession__ProtocolOffer:
    left: int
    right: int

@dataclass(frozen=True)
class AcrSession__ProtocolSelect:
    left: int
    right: int

AcrSession__ProtocolStep = AcrSession__ProtocolEnd | AcrSession__ProtocolSend | AcrSession__ProtocolRecv | AcrSession__ProtocolOffer | AcrSession__ProtocolSelect

# Node zero is the initial state; edges are zero-based indices, including back edges.
type AcrSession__Protocol = list[AcrSession__ProtocolStep]

# Swap node directions without changing the graph topology or labels.
# local
def acr_session__dual_step(step: AcrSession__ProtocolStep) -> AcrSession__ProtocolStep:
    match step:
        case AcrSession__ProtocolEnd():
            return step
        case AcrSession__ProtocolSend(label, next):
            return AcrSession__ProtocolRecv(label, next)
        case AcrSession__ProtocolRecv(label, next):
            return AcrSession__ProtocolSend(label, next)
        case AcrSession__ProtocolOffer(left, right):
            return AcrSession__ProtocolSelect(left, right)
        case AcrSession__ProtocolSelect(left, right):
            return AcrSession__ProtocolOffer(left, right)

# Build the vector of dual nodes in original index order without apply-arity limits.
# local
def acr_session__dual_nodes(p: AcrSession__Protocol, i: int, n: int, acc: AcrSession__Protocol) -> AcrSession__Protocol:
    if (i >= n):
        return acc
    else:
        return acr_session__dual_nodes(p, al_wrap((i + 1)), n, map_put(acc, i, acr_session__dual_step(al_at(p, i))))

# Construct the dual finite automaton, leaving malformed edges for validation.
def acr_session__protocol_dual(p: AcrSession__Protocol) -> AcrSession__Protocol:
    return acr_session__dual_nodes(p, 0, al_len(p), p)

# Check that a state reference is valid before indexing.
# local
def acr_session__valid_index(i: int, n: int) -> bool:
    return (al_bool((i >= 0)) and al_bool((i < n)))

# Reject malformed edges, even in unreachable states.
# local
def acr_session__valid_nodes(p: AcrSession__Protocol, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        return (
            acr_session__valid_nodes(p, al_wrap((i + 1)), n)
            if al_truthy((lambda __xar_m: (
                True
                if isinstance(__xar_m, AcrSession__ProtocolEnd)
                else (
                    (lambda next: acr_session__valid_index(next, n))(__xar_m.next)
                    if isinstance(__xar_m, AcrSession__ProtocolSend)
                    else (
                        (lambda next: acr_session__valid_index(next, n))(__xar_m.next)
                        if isinstance(__xar_m, AcrSession__ProtocolRecv)
                        else (
                            (lambda l, r: (acr_session__valid_index(r, n) if al_truthy(acr_session__valid_index(l, n)) else None))(__xar_m.left, __xar_m.right)
                            if isinstance(__xar_m, AcrSession__ProtocolOffer)
                            else (
                                (lambda l, r: (acr_session__valid_index(r, n) if al_truthy(acr_session__valid_index(l, n)) else None))(__xar_m.left, __xar_m.right)
                                if isinstance(__xar_m, AcrSession__ProtocolSelect)
                                else None
                            )
                        )
                    )
                )
            ))(al_at(p, i)))
            else None
        )

# Compare one pair of node heads and enqueue their continuations.
# Nil is an empty worklist, not a mismatch, so mismatch uses a symbol.
# local
def acr_session__dual_edges(a: AcrSession__ProtocolStep, b: AcrSession__ProtocolStep, todo: list[tuple[int, int]]) -> str | list[tuple[int, int]]:
    __xar_m = cons(a, b)
    if (is_pair(__xar_m) and isinstance(head(__xar_m), AcrSession__ProtocolEnd) and isinstance(tail(__xar_m), AcrSession__ProtocolEnd)):
        return todo
    elif (is_pair(__xar_m) and isinstance(head(__xar_m), AcrSession__ProtocolSend) and isinstance(tail(__xar_m), AcrSession__ProtocolRecv)):
        l = head(__xar_m).label
        n = head(__xar_m).next
        r = tail(__xar_m).label
        m = tail(__xar_m).next
        if al_eq(l, r):
            return cons(cons(n, m), todo)
        else:
            return sym("mismatch")
    elif (is_pair(__xar_m) and isinstance(head(__xar_m), AcrSession__ProtocolRecv) and isinstance(tail(__xar_m), AcrSession__ProtocolSend)):
        l = head(__xar_m).label
        n = head(__xar_m).next
        r = tail(__xar_m).label
        m = tail(__xar_m).next
        if al_eq(l, r):
            return cons(cons(n, m), todo)
        else:
            return sym("mismatch")
    elif (is_pair(__xar_m) and isinstance(head(__xar_m), AcrSession__ProtocolOffer) and isinstance(tail(__xar_m), AcrSession__ProtocolSelect)):
        l = head(__xar_m).left
        r = head(__xar_m).right
        m = tail(__xar_m).left
        n = tail(__xar_m).right
        return cons(cons(l, m), cons(cons(r, n), todo))
    elif (is_pair(__xar_m) and isinstance(head(__xar_m), AcrSession__ProtocolSelect) and isinstance(tail(__xar_m), AcrSession__ProtocolOffer)):
        l = head(__xar_m).left
        r = head(__xar_m).right
        m = tail(__xar_m).left
        n = tail(__xar_m).right
        return cons(cons(l, m), cons(cons(r, n), todo))
    else:
        return sym("mismatch")

# Explore the product only once per pair; cycles and different node numbering are allowed.
# local
def acr_session__dual_work(a: AcrSession__Protocol, b: AcrSession__Protocol, todo: list[tuple[int, int]], seen: dict[int, dict[int, bool]]) -> bool:
    if (todo is None):
        return True
    else:
        edge = head(todo)
        i = head(edge)
        j = tail(edge)
        row: dict[int, bool] = al_map_get_or(seen, i, {})
        if (j in row):
            return acr_session__dual_work(a, b, tail(todo), seen)
        else:
            next = acr_session__dual_edges(al_at(a, i), al_at(b, j), tail(todo))
            if symbolp(next):
                return None
            else:
                return acr_session__dual_work(a, b, next, map_put(seen, i, map_put(row, j, True)))

# Validate both graphs and check exact duality at their initial states.
def acr_session__protocol_compatible_p(a: AcrSession__Protocol, b: AcrSession__Protocol) -> bool:
    na = al_len(a)
    nb = al_len(b)
    return (
        (
            (
                (
                    acr_session__dual_work(a, b, [cons(0, 0)], {})
                    if al_truthy(acr_session__valid_nodes(b, 0, nb))
                    else None
                )
                if al_truthy(acr_session__valid_nodes(a, 0, na))
                else None
            )
            if (nb > 0)
            else None
        )
        if (na > 0)
        else None
    )

# Exact duals with positive credit capacity can step until end under credited
# session lanes (session-spawn-bounded). This checks descriptors, not callbacks.
def acr_session__protocol_deadlock_free_p(a: AcrSession__Protocol, b: AcrSession__Protocol, capacity: int) -> bool:
    return (acr_session__protocol_compatible_p(a, b) if (capacity > 0) else None)

